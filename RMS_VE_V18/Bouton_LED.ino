// ***************************************************
// * Fonctions au choix sur les gpio 32 et 33 (J7)   *
// ***************************************************
// GB01 - Ajout pour la station de charge VE, carte H3rv3 v2.2
// GNU Affero General Public License (AGPL) / AGPL-3.0-or-later
//
// Chaque gpio reçoit une fonction, réglée dans la page Paramètres, depuis Home Assistant ou par /setJ7?gpio=32&f=1,
// et gardée en mémoire (NVS) :
//   0 = rien (réglage d'origine)
//   1 = bouton tactile TTP223 (sortie à 3,3V pendant l'appui)
//   2 = LED « HC une fois » : clignote en attendant la plage, fixe pendant la plage, éteinte sans demande
//   3 = LED allumée quand la voiture charge
//   4 = LED allumée quand une voiture est branchée
//   5 = LED allumée quand la borne est en erreur
//   6 = bouton poussoir, simple contact entre le gpio et GND (gpio à 0V pendant l'appui)
//
// Câblage, à faire avant de choisir la fonction :
//   TTP223 : VCC -> 3,3V (J4 ou J12 broche 1, PAS le 5V de J7), GND -> J7 broche 2,
//            I/O -> résistance 1000 ohms -> gpio (protège si une fonction LED est choisie par erreur)
//   Poussoir : un fil sur le gpio, l'autre sur GND, sans résistance ni 3,3V. Le sens est sans importance.
//   LED    : gpio -> résistance 330 à 1000 ohms -> anode (+), cathode (-) -> GND
//   J7     : broche 3 = gpio 33, broche 4 = gpio 32
//
// Bouton : une action au choix pour l'appui court et une pour l'appui long (2 s), /setJ7?gpio=33&court=1&long=3
//   0 = aucune action dans la borne, l'appui est seulement compté pour Home Assistant
//   1 = coupe la charge (mode Arrêt) si une voiture est branchée                (défaut de l'appui court)
//   2 = passe au mode suivant : Auto, Semi-auto, Manuel, Arrêt
//   3 = demande « HC une fois », ou annule la demande                           (défaut de l'appui long)
//   Tous les appuis sont comptés dans /data depuis le démarrage : J7_33_nc (courts) et J7_33_nl (longs).
//
// Heures creuses : la plage est celle de l'action HC/HP (gpio 5), réglée dans la page Actions. Deux modes, page Paramètres
// ou /setNuit?mode=0|1 :
//   0 = HC/HP standard : fonctionnement d'origine, la borne en Auto charge à chaque plage ON. Il n'y a pas de demande.
//   1 = HC une fois (défaut) : la plage n'agit que si elle a été demandée (variable demandeNuit, /setNuit?on=1).
//       Au début de la plage, la borne passe en Auto et charge au courant manuel. A la fin, la demande s'efface.
//       Passer la borne en Arrêt pendant cette charge annule la demande. La demande est gardée après une coupure de courant.
//       Durée de la demande, /setNuit?duree=0|1 :
//         0 = une seule plage (défaut)
//         1 = toutes les plages jusqu'au débranchement de la voiture. Une demande faite avant de brancher attend la voiture.
//
// Les 4 LEDs de la carte ne sont pas modifiées.

#include <Preferences.h>
#include <esp_timer.h>

const int J7_RIEN = 0;
const int J7_BOUTON = 1;
const int J7_LED_NUIT = 2;
const int J7_LED_CHARGE = 3;
const int J7_LED_BRANCHEE = 4;
const int J7_LED_ERREUR = 5;
const int J7_POUSSOIR = 6;
const int J7_FONCTION_MAX = 6;

const int APPUI_HA_SEUL = 0;
const int APPUI_COUPER = 1;
const int APPUI_MODE = 2;
const int APPUI_NUIT = 3;
const int APPUI_MAX = 3;

const unsigned long BTN_ANTI_REBOND = 50;     // ms
const unsigned long BTN_APPUI_LONG = 2000;    // ms
const uint64_t BTN_PERIODE = 10000;           // µs : boutons et LED « HC une fois », à part de la boucle
const unsigned long NUIT_FIN = 30000;         // ms : la plage doit rester OFF ce temps pour que la nuit soit finie
const unsigned long DEBRANCHE_FIN = 10000;    // ms : la voiture doit rester débranchée ce temps pour que la demande s'efface
const unsigned long LED_CLIGNOTE = 500;       // ms allumée, puis ms éteinte
const unsigned long HC_ATTENTE_HEURE = 20000;  // attente après la mise à l'heure avant de croire la plage HC/HP

bool hcUneFois = true;           // true : HC une fois, false : HC/HP standard
bool hcDebranche = false;        // true : la demande vaut jusqu'au débranchement, false : pour une seule plage
bool voitureVue = false;         // la voiture a été branchée depuis la demande (sert avec hcDebranche)
bool nuitCommencee = false;      // la plage a déjà commencé pour la demande en cours
bool nuitActive = false;         // heures creuses en cours : plage ON, et demandée en HC une fois
bool plageNuit = false;          // état de l'action HC/HP (gpio 5)
unsigned long nuitPlageOn = 0;   // dernière fois où la plage était ON, ou l'heure inconnue

struct BrocheJ7 {
  int gpio;
  const char *cle;          // clé en mémoire NVS
  volatile int fonction;
  bool brut;                // dernière lecture
  bool stable;              // état après anti-rebond
  bool traite;              // l'appui en cours a déjà été traité ou doit être ignoré
  unsigned long change;     // dernier changement de la lecture
  unsigned long debut;      // début de l'appui
  const char *cleCourt;     // clés en mémoire NVS des actions du bouton
  const char *cleLong;
  int actionCourt;
  int actionLong;
  uint32_t nbCourt;         // appuis comptés depuis le démarrage
  uint32_t nbLong;
  volatile uint32_t vuCourt;  // appuis vus par la lecture, avant que la boucle les traite
  volatile uint32_t vuLong;
};
BrocheJ7 brochesJ7[2] = {
  { 32, "g32", 0, false, true, true, 0, 0, "c32", "l32", APPUI_COUPER, APPUI_NUIT, 0, 0, 0, 0 },
  { 33, "g33", 0, false, true, true, 0, 0, "c33", "l33", APPUI_COUPER, APPUI_NUIT, 0, 0, 0, 0 }
};
bool j7Disponible = false;
volatile int ledNuit = 0;  // LED « HC une fois » : 0 éteinte, 1 fixe, 2 clignote
esp_timer_handle_t minuterieJ7 = NULL;
portMUX_TYPE verrouJ7 = portMUX_INITIALIZER_UNLOCKED;

bool EcritJ7(const char *cle, int valeur) {
  Preferences memoire;
  bool ok = memoire.begin("j7", false) && memoire.putInt(cle, valeur) > 0;
  memoire.end();
  return ok;
}

void SetDemandeNuit(bool on) {
  if (on == demandeNuit || (on && !hcUneFois)) return;  // En HC/HP standard, il n'y a pas de demande
  demandeNuit = on;
  nuitCommencee = false;
  if (voitureVue) {
    voitureVue = false;
    EcritJ7("nuitvu", 0);
  }
  EcritJ7("nuit", on ? 1 : 0);
}

// Demande valable jusqu'au débranchement : l'efface quand la voiture, vue branchée depuis la demande, est débranchée
void SuiviDebranchement() {
  static unsigned long dernierBranchement = millis();
  if (state != 'A') dernierBranchement = millis();  // En erreur, on ne sait pas si la voiture est branchée
  if (!hcDebranche || !demandeNuit) return;
  if (state == 'B' || state == 'C') {
    if (voitureVue) return;
    voitureVue = true;
    EcritJ7("nuitvu", 1);
  } else if (voitureVue && millis() - dernierBranchement > DEBRANCHE_FIN) {
    SetDemandeNuit(false);
    StockMessage("HC une fois : voiture débranchée, demande effacée");
  }
}

// Appelée à chaque tour de boucle avec l'état de l'action HC/HP. Retourne true si la borne doit charger en heures creuses
bool GestionNuit(bool plage) {
  // Tant que l'heure n'est pas connue, le routeur se croit à minuit : une plage 22h-6h est alors ON en plein jour.
  // La plage est donc ignorée jusqu'à ce que l'heure soit connue et que l'action ait eu le temps de se recaler.
  static bool premier = true;
  static unsigned long sansHeure = 0;
  if (premier || !HeureValide) sansHeure = millis();
  premier = false;
  unsigned long attente = HC_ATTENTE_HEURE;
  for (int i = 1; i < NbActions; i++) {
    if (LesActions[i].Gpio == gpioEnabHC && LesActions[i].Tempo > 0) attente += LesActions[i].Tempo * 1000UL;
  }
  bool plageConnue = HeureValide && millis() - sansHeure > attente;
  if (!plageConnue) plage = false;
  plageNuit = plage;
  if (!hcUneFois) {
    nuitActive = plage;
    return plage;
  }
  SuiviDebranchement();
  if (plage || !plageConnue) nuitPlageOn = millis();  // Ne pas conclure que la plage est finie avant de la connaître
  if (demandeNuit && nuitCommencee && millis() - nuitPlageOn > NUIT_FIN) {
    if (hcDebranche) {  // La demande reste valable pour les plages suivantes
      nuitCommencee = false;
      EcritJ7("nuit", 1);
      StockMessage("HC une fois : fin de la plage, demande gardée jusqu'au débranchement");
    } else {
      SetDemandeNuit(false);
      StockMessage("HC une fois : terminé");
    }
  }
  bool active = demandeNuit && plage;
  if (active && !nuitActive) {
    modeAuto = 0;
    if (!nuitCommencee) {
      nuitCommencee = true;
      EcritJ7("nuit", 2);
    }
    StockMessage("HC une fois : début de la charge");
  } else if (active && modeAuto == 3) {  // Arrêt demandé, ou erreur de la borne
    active = false;
    SetDemandeNuit(false);
    StockMessage("HC une fois : annulé");
  }
  nuitActive = active;
  return active;
}

bool EstBoutonJ7(int f) {
  return f == J7_BOUTON || f == J7_POUSSOIR;
}

// Appelée toutes les 10 ms. Compte les appuis ; leurs actions sont faites par la boucle, dans Gestion_Bouton_LED
void LireBouton(int i, unsigned long t) {
  BrocheJ7 &b = brochesJ7[i];
  bool lu = digitalRead(b.gpio) == (b.fonction == J7_POUSSOIR ? LOW : HIGH);  // true = appuyé
  if (lu != b.brut) {
    b.brut = lu;
    b.change = t;
  }
  if (b.brut != b.stable && t - b.change >= BTN_ANTI_REBOND) {
    b.stable = b.brut;
    if (b.stable) {
      b.debut = b.change;
      b.traite = false;
    } else if (!b.traite) {
      b.traite = true;
      b.vuCourt = b.vuCourt + 1;
    }
  }
  if (b.stable && b.brut && !b.traite && t - b.debut >= BTN_APPUI_LONG) {
    b.traite = true;
    b.vuLong = b.vuLong + 1;
  }
}

// Minuterie de 10 ms : boutons, et LED « HC une fois » pour un clignotement régulier même quand la boucle est occupée
void MinuterieJ7(void *) {
  portENTER_CRITICAL(&verrouJ7);
  for (int i = 0; i < 2; i++) {
    BrocheJ7 &b = brochesJ7[i];
    if (EstBoutonJ7(b.fonction)) LireBouton(i, millis());
    if (b.fonction == J7_LED_NUIT) digitalWrite(b.gpio, ledNuit == 1 || (ledNuit == 2 && millis() / LED_CLIGNOTE % 2 == 0));
  }
  portEXIT_CRITICAL(&verrouJ7);
}

void AppliqueFonctionJ7(int i, int f) {
  BrocheJ7 &b = brochesJ7[i];
  portENTER_CRITICAL(&verrouJ7);
  b.fonction = J7_RIEN;  // Pas de lecture pendant le changement
  portEXIT_CRITICAL(&verrouJ7);
  if (EstBoutonJ7(f)) {
    pinMode(b.gpio, f == J7_POUSSOIR ? INPUT_PULLUP : INPUT_PULLDOWN);  // Reste au repos si le bouton est débranché
    b.brut = false;
    b.stable = true;  // Il faut un relâchement avant le premier appui
    b.traite = true;
    b.change = millis();
    b.vuCourt = b.nbCourt;
    b.vuLong = b.nbLong;
  } else if (f >= J7_LED_NUIT) {
    pinMode(b.gpio, OUTPUT);
    digitalWrite(b.gpio, LOW);
  } else {
    pinMode(b.gpio, INPUT);
  }
  if ((EstBoutonJ7(f) || f == J7_LED_NUIT) && minuterieJ7 == NULL) {
    esp_timer_create_args_t reglage = {};
    reglage.callback = MinuterieJ7;
    reglage.name = "J7";
    reglage.skip_unhandled_events = true;
    if (esp_timer_create(&reglage, &minuterieJ7) == ESP_OK) esp_timer_start_periodic(minuterieJ7, BTN_PERIODE);
  }
  portENTER_CRITICAL(&verrouJ7);
  b.fonction = f;
  portEXIT_CRITICAL(&verrouJ7);
}

void Init_Bouton_LED() {
  Preferences memoire;
  bool ouverte = memoire.begin("j7", true);  // Absente tant que rien n'a été réglé
  int nuit = ouverte ? memoire.getInt("nuit", 0) : 0;
  hcUneFois = !ouverte || memoire.getInt("hcmode", 1) != 0;
  demandeNuit = (hcUneFois && nuit > 0);
  nuitCommencee = (nuit == 2);
  hcDebranche = ouverte && memoire.getInt("hcduree", 0) == 1;
  voitureVue = ouverte && memoire.getInt("nuitvu", 0) == 1;
  // Les gpio 32 et 33 servent aussi à la source UxI, à un DS18B20, à certains OLED et aux cartes avec écran ou relais
  j7Disponible = (ESP32_Type == 1 && Source != "UxI" && pTemp != 3 && LEDgroupe != 11 && LEDgroupe != 13);
  for (int i = 0; i < 2 && ouverte && j7Disponible; i++) {
    BrocheJ7 &b = brochesJ7[i];
    b.actionCourt = constrain(memoire.getInt(b.cleCourt, APPUI_COUPER), 0, APPUI_MAX);
    b.actionLong = constrain(memoire.getInt(b.cleLong, APPUI_NUIT), 0, APPUI_MAX);
    int f = memoire.getInt(b.cle, J7_RIEN);
    if (f > J7_RIEN && f <= J7_FONCTION_MAX) AppliqueFonctionJ7(i, f);
  }
  if (ouverte) memoire.end();
}

void ActionBouton(int action) {
  if (action == APPUI_COUPER && (state == 'B' || state == 'C')) {  // Sans voiture branchée ou en erreur, aucun effet
    modeAuto = 3;
    StockMessage("Bouton : charge coupée");
  } else if (action == APPUI_MODE) {
    modeAuto = (modeAuto + 1) % 4;
    StockMessage(modeAuto == 0 ? "Bouton : mode Auto" : modeAuto == 1 ? "Bouton : mode Semi-auto" : modeAuto == 2 ? "Bouton : mode Manuel" : "Bouton : mode Arrêt");
  } else if (action == APPUI_NUIT && !hcUneFois) {
    StockMessage("Bouton : sans effet en HC/HP standard");
  } else if (action == APPUI_NUIT) {
    SetDemandeNuit(!demandeNuit);
    StockMessage(demandeNuit ? "Bouton : HC une fois demandé" : "Bouton : HC une fois annulé");
  }
}

void Gestion_Bouton_LED() {
  if (!j7Disponible) return;
  ledNuit = !demandeNuit ? 0 : nuitCommencee ? 1 : 2;
  for (int i = 0; i < 2; i++) {
    BrocheJ7 &b = brochesJ7[i];
    if (EstBoutonJ7(b.fonction)) {
      while (b.nbCourt != b.vuCourt) {
        b.nbCourt++;
        ActionBouton(b.actionCourt);
      }
      while (b.nbLong != b.vuLong) {
        b.nbLong++;
        ActionBouton(b.actionLong);
      }
    }
    if (b.fonction == J7_LED_CHARGE) digitalWrite(b.gpio, RelaisChargeOn);
    if (b.fonction == J7_LED_BRANCHEE) digitalWrite(b.gpio, state == 'B' || state == 'C');
    if (b.fonction == J7_LED_ERREUR) digitalWrite(b.gpio, state == 'F');
  }
}

// Champs ajoutés à /data. J7_max = dernière fonction connue de ce programme. -1 = gpio déjà utilisé par le RMS (source UxI, sonde, écran...)
String JsonJ7() {
  String json = "\"demandeNuit\":" + String(demandeNuit ? 1 : 0)
                + ",\"modeHC\":" + String(hcUneFois ? 1 : 0)
                + ",\"hcDuree\":" + String(hcDebranche ? 1 : 0)
                + ",\"nuitEnCours\":" + String(nuitActive ? 1 : 0)
                + ",\"plageNuit\":" + String(plageNuit ? 1 : 0)
                + ",\"J7_max\":" + String(J7_FONCTION_MAX);
  for (int i = 0; i < 2; i++) {
    BrocheJ7 &b = brochesJ7[i];
    String nom = ",\"J7_" + String(b.gpio);
    json += nom + "\":" + String(j7Disponible ? b.fonction : -1);
    json += nom + "_court\":" + String(b.actionCourt) + nom + "_long\":" + String(b.actionLong);
    json += nom + "_nc\":" + String(b.nbCourt) + nom + "_nl\":" + String(b.nbLong);
  }
  return json;
}

// /setNuit?on=1 ou /setNuit?on=0 : demande ou annule « HC une fois ». Sans argument : lecture
// /setNuit?mode=0 : HC/HP standard, /setNuit?mode=1 : HC une fois. Gardé en mémoire
// /setNuit?duree=0 : demande valable une seule plage, /setNuit?duree=1 : jusqu'au débranchement. Gardé en mémoire
void handleSetNuit() {
  String d = server.arg("duree");
  if (server.hasArg("duree") && d != "0" && d != "1") {
    server.send(400, "text/plain", "Refus : duree 0 (une seule plage) ou 1 (jusqu'au débranchement)");
    return;
  }
  if (server.hasArg("mode")) {
    String m = server.arg("mode");
    if (m != "0" && m != "1") {
      server.send(400, "text/plain", "Refus : mode 0 (HC/HP standard) ou 1 (HC une fois)");
      return;
    }
    bool uneFois = (m == "1");
    if (uneFois != hcUneFois) {
      if (!EcritJ7("hcmode", uneFois ? 1 : 0)) {
        server.send(500, "text/plain", "Erreur : réglage non enregistré");
        return;
      }
      SetDemandeNuit(false);
      nuitActive = false;
      hcUneFois = uneFois;
    }
  }
  if (server.hasArg("duree") && (d == "1") != hcDebranche) {
    if (!EcritJ7("hcduree", d.toInt())) {
      server.send(500, "text/plain", "Erreur : réglage non enregistré");
      return;
    }
    hcDebranche = (d == "1");
  }
  if (server.hasArg("on")) SetDemandeNuit(server.arg("on").toInt() == 1);
  server.send(200, "application/json", "{" + JsonJ7() + "}");
}

// /setJ7?gpio=33&f=1&court=1&long=3 : règle un gpio et garde le réglage en mémoire. Sans argument : lecture
//   f = fonction du gpio, court et long = actions du bouton. Un argument absent ne change rien.
void handleSetJ7() {
  if (server.args() > 0) {
    int gpio = server.arg("gpio").toInt();
    int i = (gpio == 32) ? 0 : (gpio == 33) ? 1 : -1;
    const char *noms[3] = { "f", "court", "long" };
    const int maxi[3] = { J7_FONCTION_MAX, APPUI_MAX, APPUI_MAX };
    int valeurs[3] = { -1, -1, -1 };
    bool valide = j7Disponible && i >= 0;
    bool present = false;
    for (int k = 0; k < 3; k++) {
      if (!server.hasArg(noms[k])) continue;
      String s = server.arg(noms[k]);
      valeurs[k] = s.toInt();
      present = true;
      if (s != String(valeurs[k]) || valeurs[k] < 0 || valeurs[k] > maxi[k]) valide = false;
    }
    if (!valide || !present) {
      server.send(400, "text/plain", "Refus : gpio, fonction ou action invalide, ou gpio déjà utilisé");
      return;
    }
    BrocheJ7 &b = brochesJ7[i];
    bool ok = true;
    if (valeurs[1] >= 0 && valeurs[1] != b.actionCourt) {
      if (EcritJ7(b.cleCourt, valeurs[1])) b.actionCourt = valeurs[1];
      else ok = false;
    }
    if (valeurs[2] >= 0 && valeurs[2] != b.actionLong) {
      if (EcritJ7(b.cleLong, valeurs[2])) b.actionLong = valeurs[2];
      else ok = false;
    }
    if (valeurs[0] >= 0 && valeurs[0] != b.fonction) {
      if (EcritJ7(b.cle, valeurs[0])) AppliqueFonctionJ7(i, valeurs[0]);
      else ok = false;
    }
    if (!ok) {
      server.send(500, "text/plain", "Erreur : réglage non enregistré");
      return;
    }
  }
  server.send(200, "application/json", "{" + JsonJ7() + "}");
}
