#if OPT_ECRAN_OLED  // GB02
#include "EcranLED.h"
LGFXoled oled;
LGFX_Sprite sprite(&oled);  // HP EVSE, ESP_ARD MC
#endif  // GB02

void Init_LED_OLED(void) {
  //LEDs et OLRD
  //LEDgroupe = 0;   //0:pas de LED,1à 9 LEDs, 10 et 11 écran OLED SSD1306 , 12 et  13 OLED SH1106
  if (LEDgroupe > 0 && LEDgroupe < 10) {  //Simples LEDs
    pinMode(LEDyellow[LEDgroupe], OUTPUT);
    pinMode(LEDgreen[LEDgroupe], OUTPUT);
  }
#if OPT_ECRAN_OLED  // GB02
  if (LEDgroupe >= 10) {
    bool SD = true;                                                     //SSD1306
    if (LEDgroupe > 11) SD = false;                                     //SH1106
    oled.LGFXoled_init(LEDyellow[LEDgroupe], LEDgreen[LEDgroupe], SD);  //SDA , SCL et SSD1306 ou SH1106
    // put your setup code here, to run once:
    oled.begin();
    oled.setRotation(ecran_type > 0 && rotationOLED % 2 ? 2 : rotationOLED);  // GB02 l'écran de la borne est prévu en paysage
    oled.setBrightness(255);
    oled.setTextFont(1);
    oled.setTextColor(TFT_WHITE, TFT_BLACK);
    sprite.createSprite(128, 64);  // ESP_ARD MC HP EVSE create a full screen sprite even if it will not be used
    sprite.setColorDepth(1);       // HP EVSE 1-bit monochrome OLED sprite
    if (ecran_type == 0) {         // HP EVSE there is no screen selected for the EVSE - use the RMS screen as normal
      PrintCentreO("F1ATB", -1, 0, 2);
      oled.setScrollRect(0, 16, oled.width(), oled.height() - 16);
      oled.setTextScroll(true);
      delay(100);
    } else {  //MC - HP EVSE - there is an EVSE screen - show BORNE VE message instead of RMS standard
      String iVersion = String(Version);
      String iCh = "RMS v" + iVersion.substring(0, iVersion.indexOf("_"));
      PrintCentreO("F1ATB", -1, 0, 2);
      PrintCentreO(iCh, -1, 17, 1);
      PrintCentreO("BORNE VE", -1, 28, 2);
      iCh = "ESP32 v";
      iCh += iVersion.substring(iVersion.lastIndexOf("_") + 1);
      PrintCentreO(iCh, -1, 45, 1);  //PrintCentreO(iCh, -1, 54, 1);
      PrintCentreO(String(IP2String(RMS_IP[0])), -1, 55, 1);
    }  // ESP_ARD MC ARDUINO_Uno
  }
#endif  // GB02
}

//****************
//* Gestion LEDs *
//****************
void Gestion_LEDs() {

  int retard_min = 100;
  int retardI;
  cptLEDyellow++;
  if ((WiFi.status() != WL_CONNECTED && (ESP32_Type < 10 || ESP32_Type == 101)) || (EthernetBug > 0 && ESP32_Type == 10)) {  // Attente connexion au Wifi ou ethernet
    if (WiFi.getMode() == WIFI_STA) {                                                                                        // en  Station mode
      cptLEDyellow = (cptLEDyellow + 6) % 10;
      cptLEDgreen = cptLEDyellow;
    } else {  //AP Mode
      cptLEDyellow = cptLEDyellow % 10;
      cptLEDgreen = (cptLEDyellow + 5) % 10;
    }
  } else {
    for (int i = 0; i < NbActions; i++) {
      retardI = Retard[i];
      retard_min = min(retard_min, retardI);
    }
    if (retard_min < 100) {
      cptLEDgreen = int((cptLEDgreen + 1 + 8 / (1 + retard_min / 10))) % 10;
    } else {
      cptLEDgreen = 10;
    }
  }


  if (LEDgroupe > 0 && LEDgroupe < 10) {
    int L = 0, H = 1;                        //LED classique
    if (LEDgroupe == 2 || LEDgroupe == 4) {  //Inversé pour LED sur carte graphique GPIOs 4,16,17
      L = 1;
      H = 0;
    }
    if (cptLEDyellow > 5) {
      digitalWrite(LEDyellow[LEDgroupe], L);
    } else {
      digitalWrite(LEDyellow[LEDgroupe], H);
    }
    if (cptLEDgreen > 5) {
      digitalWrite(LEDgreen[LEDgroupe], L);
    } else {
      digitalWrite(LEDgreen[LEDgroupe], H);
    }
  }
#if OPT_ECRAN_OLED  // GB02
  if (LEDgroupe >= 10) {                                                        // HP26 il y a un écran LED pour le RMS
    if (ecran_type > 0) {                                                       // HP26 Il y a un écran dédié à l'EVSE
      static int OLED_loop = 0;                                                 // HP26 compteur réducteur de vitesse afficahge
      OLED_loop++;                                                              // HP26 incrémente le compteur
      if (OLED_loop > 5) {                                                      // HP26 affiche seulement chaque 5 fois
        MakeOLED();                                                             // HP26 afficher l'écran OLED (sinon figé au cas ou on ne reçoit plus la puissance)
        OLED_loop = 0;                                                          // HP26 RAZ compteur
      }                                                                         // HP26
    } else {                                                                    // HP26 Pas d'écran EVSE, info du RMS
      if (cptLEDyellow == 5) {                                                  // HP26 New puissance dispo
        oled.fillRect(0, 0, oled.width(), 16, TFT_BLACK);                       // HP26 Efface message précédent
        int Puissance = PuissanceS_M - PuissanceI_M;                            // HP26 Calcule valeur à afficher
        if (rotationOLED % 2 == 0) {                                            // V18 écran en paysage
        PrintCentreO(String(Puissance) + "W", -1, 0, 2);                        // HP26 Affiche Puissance
        int teta = 360 * Puissance / 5000;                                      // HP26 Calcul angle du camembert
        if (Puissance >= 0) {                                                   // HP26 si P>=0
          oled.fillArc(8, 8, 0, 7, -90, teta - 90, TFT_WHITE);                  // HP26 Camembert positif
        } else {                                                                // HP26 Si P<0
          oled.fillArc(8, 8, 0, 7, teta - 90, -90, TFT_WHITE);                  // HP26 Camembert négatif
        }                                                                       // HP26
        } else {                                                                // V18 écran en portrait
          PrintGaucheO(String(Puissance) + "W", 0, 0, 1);
        }
        PrintDroiteO(String(int(100 - retard_min)) + "%", oled.width(), 8, 1);  // HP26 Ligne de séparation
      }
      if (cptLEDyellow > 200) {                            //HP26 Puissance non reçue
        oled.fillRect(0, 0, oled.width(), 16, TFT_BLACK);  //HP26 Efface ligne puissance
        PrintCentreO("Puissance Inconnue", -1, 0, 2);      // HP26 Message P Inconnue
      }                                                    // HP26
    }                                                      // HP26
  }                                                        // HP26
#endif  // GB02
}

void PrintScroll(String m) {
  TelnetPrintln(m);
#if OPT_ECRAN_OLED  // GB02
  if (LEDgroupe >= 10 && ecran_type == 0) {  // ESP_ARD MC HP EVSE there is no EVSE screen - scroll RMS message otherwise do nothing
    oled.setTextSize(1);
    oled.setTextScroll(true);
    oled.println(Ascii(m));
    oled.setTextScroll(false);
  }
#endif  // GB02
}
#if OPT_ECRAN_OLED  // GB02
void PrintCentreO(String S, int X, int Y, float Sz) {
  if (X < 0) X = oled.width() / 2;
  oled.setTextSize(Sz);
  int W = oled.textWidth(S);
  oled.drawString(S, X - W / 2, Y);
}
void PrintDroiteO(String S, int X, int Y, float Sz) {
  oled.setTextSize(Sz);
  int W = oled.textWidth(S);
  oled.drawString(S, X - W - 4, Y);
}
void PrintGaucheO(String S, int X, int Y, float Sz) {  // V18
  oled.setTextSize(Sz);
  oled.drawString(S, X, Y);
}
// ESP_ARD MC ARDUINO_Uno et ESP32
void Clignote(String p, int x, int y) {
  size_t w = sprite.textWidth(p);
  if (blinkScreen == true) {
    sprite.fillRect(x - 1, y - 1, w, 9, TFT_BLACK);
    sprite.setTextColor(TFT_WHITE, TFT_BLACK);
    sprite.drawString(p, x, y);
  } else {
    sprite.fillRect(x - 1, y - 1, w, 9, TFT_BLACK);
    sprite.setTextColor(TFT_WHITE, TFT_BLACK);
    //sprite.drawString(p, x, y);
  }
  blinkScreen = !blinkScreen;
}
void EffetJaugePixel(const String &txt, int x, int y, int lieuAppel) {
  static String lastTxt = "";
  static int jauge = 0;
  static bool efface = false;
  if (lieuAppel == 2 || txt != lastTxt) {
    lastTxt = txt;
    jauge = 0;
    efface = false;
  }
  int w = sprite.textWidth(txt);
  //const int h = 10;
  int h = sprite.fontHeight();
  // fond
  sprite.fillRect(x - 1, y - 1, w + 2, h + 2, TFT_BLACK);
  if (!efface) {
    // texte normal
    sprite.setTextColor(TFT_WHITE, TFT_BLACK);
    sprite.drawString(txt, x, y - 1);
    // partie blanche
    sprite.fillRect(x - 1, y - 1, jauge, h + 2, TFT_WHITE);//MC
    sprite.setClipRect(x - 1, y - 1, jauge, h + 2);//MC
    sprite.setTextColor(TFT_BLACK, TFT_WHITE);
    sprite.drawString(txt, x, y - 1);
    sprite.clearClipRect();
  } else {
    // fond entièrement blanc
    sprite.fillRect(x - 1, y - 1, w + 2, h + 2, TFT_WHITE);
    // texte noir
    sprite.setTextColor(TFT_BLACK, TFT_WHITE);
    sprite.drawString(txt, x, y - 1);
    // la jauge noire remplace progressivement le blanc
    sprite.fillRect(x - 1, y - 1, jauge, h + 2, TFT_BLACK);//MC
    sprite.setClipRect(x - 1, y - 1, jauge, h + 2);//MC
    sprite.setTextColor(TFT_WHITE, TFT_BLACK);
    sprite.drawString(txt, x, y - 1);
    sprite.clearClipRect();
  }
  jauge += 4;
  if (jauge > w) {
    jauge = 0;
    if (!efface)
      efface = true;
    else
      efface = false;
  }
}
String formatJourHeure(uint64_t ms) {
  if (ms == 0) return "--:--";
  uint32_t totalMin = ms / 60000;
  uint16_t jours = totalMin / (24 * 60);
  uint8_t h = (totalMin % (24 * 60)) / 60;
  uint8_t m = totalMin % 60;
  char buf[12];
  if (jours > 0)
    sprintf(buf, "J%d-%02d:%02d", jours, h, m);
  else
    sprintf(buf, "%02d:%02d", h, m);
  return String(buf);
}
String formatReste(uint64_t ms) {
  if (ms == 0) return "00:00:00";
  uint64_t totalSec = ms / 1000;
  uint32_t totalH = totalSec / 3600;
  // Cas > 99 heures
  if (totalH > 99) {
    return ">99h";
  }
  uint8_t h = totalH;
  uint8_t m = (totalSec % 3600) / 60;
  uint8_t s = totalSec % 60;
  char buf[9];  // "hh:mm:ss"
  sprintf(buf, "%02u:%02u:%02u", h, m, s);
  return String(buf);
}
uint64_t millisDepuisMinuit(uint64_t ts) {
  if (ts == 0) return 0;
  time_t t = time(nullptr);
  struct tm tmNow;
  localtime_r(&t, &tmNow);
  tmNow.tm_hour = 0;
  tmNow.tm_min = 0;
  tmNow.tm_sec = 0;
  uint64_t debutJour = (uint64_t)mktime(&tmNow) * 1000ULL;
  return (ts >= debutJour) ? (ts - debutJour) : 0;
}
void MakeOLED() {  // HP EVSE new procedure for EVSE OLED screen
  // block HP7 vérifie les conditions d'affichage  des targets
  AUT_target = (modeAuto == 0);
  SOL_target = (enab == 1 && modeAuto == 0);  // (enab == 1 && modeAuto < 2) || (enab == 0 && modeAuto == 1);
  SMI_target = (modeAuto == 1);
  MAN_target = (modeAuto == 2);
  //HOR_target = (modeAuto == 0) && (enabIntHC == 2 || (enabIntHC == 1 && enab == 0));
  ON_target = (modeAuto == 2 || (modeAuto == 0 && enabIntHC == 2));  // (modeAuto == 1 || modeAuto == 2 || (modeAuto == 0 && enabIntHC == 2));
  OFF_target = (modeAuto == 3 || (modeAuto == 0 && enabIntHC == 1 && enab == 0));
  // fin block HP7

  // HP EVSE build the screen in background as sprite and then load up in one go
  sprite.fillScreen(TFT_BLACK);  // clear screen
  sprite.setTextColor(TFT_WHITE);
  sprite.setTextSize(1);
  sprite.drawFastHLine(0, 9, 128, TFT_WHITE);    // separation horizontal line top
  sprite.drawFastHLine(0, 30, 104, TFT_WHITE);   // separation horizontal line middle
  sprite.drawFastVLine(104, 10, 54, TFT_WHITE);  // vertical separation line
  sprite.drawFastVLine(47, 53, 11, TFT_WHITE);   // vertical line Etat box
  sprite.drawFastHLine(0, 53, 47, TFT_WHITE);    // horizontal line Etat box
  //int Puissance = PuissanceS_M - PuissanceI_M;
  int Puissance = PuissanceI_M - PuissanceS_M;  // MC Valeur inversée si positif production et négatif je consomme
  String ToPrint;
  if (PuissanceRecue) {                                       //HP26 puissance reçue
    sprite.drawString("P:" + String(Puissance) + "W", 2, 0);  // HP26 affiche la puissance reçue
  } else {                                                    // HP26 puissance non reçue
    sprite.drawString("P:Inconnue", 2, 0);                    // HP26 affiche message P:Inconnue
  }                                                           // HP26
  ToPrint = "PWM:" + String(duty1, 1) + "%";
  sprite.drawString(ToPrint, 127 - ToPrint.length() * 6, 0);        // show pwm
  sprite.drawString("Charge:", 0, 17);                              // show charge
  sprite.setTextSize(2);                                            // show value in size 2
  ToPrint = (RelaisChargeOn ? String(I_charge, 1) + "A" : "0.0A");  // MC pour afficher suivant état du relais, ESP32 & Arduino Uno //if relay not closed value = 0A
  //ToPrint = String(I_charge,1) + "A"; // MC pour afficher suivant état du relais, ESP32 & Arduino Uno //if relay not closed value = 0A
  sprite.drawString(ToPrint, 103 - ToPrint.length() * 12, 13);

  String titreLimite;
  if (maxWhInput > 0 && DateHoraireDeFin > 0) {
    ToPrint = "Wh&DHeure  limite";
  } else if (maxWhInput > 0) {
    ToPrint = "Energie Wh Limite";
  } else if (DateHoraireDeFin > 0) {
    ToPrint = "Date Heure - Fin";
  } else {
    ToPrint = "Energie Wh- Temps";
  }
  sprite.setTextSize(1);
  sprite.drawString(ToPrint, 0, 35);
  String left, right;
  uint64_t now = (uint64_t)time(nullptr) * 1000ULL;
  uint64_t reste = 0;
  if (DateHoraireDeFin > now) {
    reste = DateHoraireDeFin - now;
  }
  // calcul minuit aujourd’hui
  auto afficherEnergie = [&]() {
    left = String(EnergieCharge_Wh);
    right = (maxWhInput > 0) ? String(maxWhInput) : "..";
  };
  auto afficherDate = [&]() {
    left = formatReste(reste);
    right = formatJourHeure(millisDepuisMinuit(DateHoraireDeFin));
  };
  if (maxWhInput == 0 && DateHoraireDeFin == 0) {
    afficherEnergie();
    right = formatJourHeure(TempsCharge_ms);  // MC Affiche le temps de charge en ms
  } else if (maxWhInput > 0 && DateHoraireDeFin == 0) {
    afficherEnergie();
  } else if (maxWhInput == 0 && DateHoraireDeFin > 0) {
    afficherDate();
  } else {  // énergie + date → alternance
    if (blinkEnergieDateH) {
      afficherEnergie();
    } else {
      afficherDate();
    }
    blinkEnergieDateH = !blinkEnergieDateH;
  }
  int iPos = left.length() * 6;  // MC Calcule la longueur du texte left
  sprite.drawString(left, (iPos > 42 ? 0 : 42 - iPos), 44);
  sprite.drawString(right, 102 - right.length() * 6, 44);

  // modif targets HP7
  if (AUT_target) {  // AUT display
    sprite.fillRect(108, 12, 19, 9, TFT_WHITE);
    sprite.setTextColor(TFT_BLACK, TFT_WHITE);
    sprite.drawString("AUT", 109, 13);
  } else if (SMI_target) {  // mode SEMI AUTO montre SM noir sur blanc
    sprite.fillRect(108, 12, 13, 9, TFT_WHITE);
    //sprite.setClipRect(108,12,10,9);
    sprite.setTextColor(TFT_BLACK, TFT_WHITE);
    sprite.drawString("SM", 109, 13);
    //sprite.setClipRect(118,12,9,9);
    sprite.setTextColor(TFT_WHITE, TFT_BLACK);
    sprite.drawString("I", 121, 13);
    //sprite.clearClipRect();
  } else if (MAN_target) {  // mode MANUEL
    sprite.fillRect(108, 12, 7, 9, TFT_WHITE);
    sprite.setTextColor(TFT_BLACK, TFT_WHITE);
    sprite.drawString("M", 109, 13);
    sprite.setTextColor(TFT_WHITE, TFT_BLACK);
    sprite.drawString("AN", 115, 13);
  } else {  // mode ARRET
    sprite.setTextColor(TFT_WHITE, TFT_BLACK);
    sprite.drawString("ARR", 109, 13);
  }
  if (SOL_target) {  // SOL target
    sprite.fillRect(108, 26, 19, 9, TFT_WHITE);
    sprite.setTextColor(TFT_BLACK, TFT_WHITE);
    sprite.drawString("SOL", 109, 27);
  } else {
    sprite.setTextColor(TFT_WHITE, TFT_BLACK);
    sprite.drawString("SOL", 109, 27);
  }
  if (ON_target) {  // ON target
    sprite.fillRect(108, 40, 19, 9, TFT_WHITE);
    sprite.setTextColor(TFT_BLACK, TFT_WHITE);
    sprite.drawString("ON ", 109, 41);
  } else {
    sprite.setTextColor(TFT_WHITE, TFT_BLACK);
    sprite.drawString("ON ", 109, 41);
  }
  if (OFF_target) {  // OFF target
    sprite.fillRect(108, 54, 19, 9, TFT_WHITE);
    sprite.setTextColor(TFT_BLACK, TFT_WHITE);
    sprite.drawString("OFF", 109, 55);
  } else {
    sprite.setTextColor(TFT_WHITE, TFT_BLACK);
    sprite.drawString("OFF", 109, 55);
  }
  // fin block targets HP7
  sprite.setTextColor(TFT_WHITE, TFT_BLACK);
  sprite.drawString("Etat: " + String(state), 2, 57);  // State
  //ToPrint = (modeAuto == 0) ? "~~~~~~~" : (modeAuto == 1) ? ">=" + String(I_charge_manual, 1) + "~~" : (modeAuto == 2 ? "=manuel" : "x Arrêt");  // MC affichage caractère suivant modeAuto
  if (modeAuto == 0)        // MC003
    ToPrint = "~~~~~~~";
  else if (modeAuto == 1) {
      ToPrint = ">=" + String(I_charge_manual, 1);
      ToPrint += (I_charge_manual < 10.0f) ? "~~" : "~";
  }
  else if (modeAuto == 2)
      ToPrint = "=manuel";
  else
      ToPrint = "x Arrêt";
  if (nuitActive && hcUneFois) ToPrint = "HC x1~~";  // GB03
  sprite.setTextSize(1);
  // MC pour géré la version Arduino Uno
  //if (RelaisChargeOn && blinkState){ // MC pour géré version ESP32 & Arduino uno  HP EVSE blink charging sign if relay closed
  if (RelaisChargeOn) {  // MC pour géré version ESP32 & Arduino uno  HP EVSE blink charging sign if relay closed
    //Clignote(ToPrint, 56, 57);
    EffetJaugePixel(ToPrint, 56, 57, 1);
    //sprite.drawString(ToPrint, 56, 57);                                                            // MC affichage caractère suivant le modeAuto
  } else {
    if (demandeNuit) {  // GB03 à la place de "....", dans tous les modes. Le mode reste visible à droite
      sprite.drawString("HC x1", 56, 57);
    } else if (!hcUneFois && enabIntHC == 1) {
      sprite.drawString("....", 56, 57);
    } else {
      sprite.drawString(ToPrint, 56, 57);
    }  // MC affichage caractère suivant le modeAuto
  }
  if (maxWhAtteinte == true) {          // MC modif pour afficher la fin de charge atteinte Charged at the limit
    sprite.drawString("....", 56, 57);  // MC Supprime l'affichage état en cours
    sprite.fillRect(82, 55, 19, 9, TFT_WHITE);
    sprite.setTextColor(TFT_BLACK, TFT_WHITE);
    sprite.drawString("FIN", 83, 56);
  }
  sprite.pushSprite(0, 0);  // push the design to the screen
}
// ESP_ARD MC ARDUINO_Uno et ESP32
#endif  // GB02
