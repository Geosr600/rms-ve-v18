// Ce code pilote la station de charge pour EV à partir des informations transmises par le routeur solaire RMS F1ATB.
// Il est destiné à être intégré au code original du RMS
// Il est conçu pour ESP32 + carte Station_VE instrumentée (voir documentation)
// D'après le code original de Pedro Neves (PowerCircuits) adapté pour ce matériel et pour le code RMS F1ATB

// GNU Affero General Public License (AGPL) / AGPL-3.0-or-later
// Copie, diffusion, modifications, redistributions sous la même licence

// Version 2.0 du 20251017 d'après base Arduino Solar_Charger_2.0.ino
// MC 26/04/2026 version gestion triphasé et PAbonneReseau et re-démarrage esp32
// JCM 18/07/26 ajout fonction de bridage auto du surplus v3.0.2.brid
#ifndef bridage
  #define VersionSCharger "Solar_Charger_esp32_3.0.6"
#else
  #define VersionSCharger "Solar_Charger_esp32_3.0.6.brid"
#endif
//################ DEBUT declarations specifiques à la station de charge VE ###############
#define CP_OUT 27        // Setting pin 27 as output - Control Pilot signal generator
#define PWM_CHANNEL 0    // Canal PWM (0 à 15)
#define PWM_FREQ 1000    // Fréquence : 1 kHz
#define PWM_RES 10       // HP7 changement à 10 bits - Résolution : 8 bits (0-255)
//#define CP_IN 36       // HP8 pas utilisé - Setting pin 36 as input - Control Pilot signal reader
#define ADC_CHAN ADC1_CHANNEL_0 // HP8  = Pin 36 entrée ADC
//################ FIN declarations specifiques à la station de charge VE ###############

//################ DEBUT Variables specifiques à la station de charge VE ###############
int counter2 = 0; // Initialize counter2 for LED blinking when charging
int counter3 = 0; // Initialize counter3 for charging overpower delay
unsigned long timer_relance = 0;            // MC Pour gérer la relance de puissance
const unsigned long tempoRelance = 20000;   // Tempo avant redémarrage de la charge sur interruption P>>
unsigned long timer_depassement_reseau = 0; // MC Pour gérer le temps de dépassement réseau
bool depassement_en_cours = false;          // MC On est en cours de dépassement
//float I_charge_relance = 0.0;             // HP16 maintenant appelé I_relance //MC Pour gérer suite à un dépassement la charge de relance
#define DEPASSEMENT_SOFT_START  1.10        // HP16, passage à 110% (car pas d'ouverture disjonteur EDF à 110%) //MC 100 %
#define DEPASSEMENT_HARD_STOP   1.40        // HP16, passage à 140% (ouverture disjoncteur EDF a 140% = 100 secondes) //MC 120 %
#define DEPASSEMENT_TEMPS_MS    20000       // HP16, passé à 20s avant arrêt (avant:4s) // MC tolérance max
float REDUCTION_PAS_A =         0.5;        // HP16 changement à variable  0.5 A/s -> 2A en 4s
float REDUCTION_PAS_B =         1.25;       // HP16 ajout réduction en dépassement hard 1.25 A/s -> 5A en 4s
enum LimitState { NORMAL, SOFT_LIMIT, HARD_LIMIT, SUSPENDED, RELANCE }; // HP16 Liste de états possibles pour protection abonnement
static LimitState Limstate = NORMAL;        // HP16 commence en normal
static float I_limited = 0;                 // HP16 valeur limitée pour I_charge
static float I_relance = 0;                 // HP16 valeur de relance pour I_charge
float I_dispo = 0;                          // HP16 changement de lieu pour déclaration (passage a TelnetPrint)
float seuil_soft = 0;                       // HP16 changement de lieu pour déclaration (passage a TelnetPrint)
float seuil_hard = 0;                       // HP16 changement de lieu pour déclaration (passage a TelnetPrint)
float reduction_Linky = 0;                  // HP16 pour modifier la puissance envoyée si dépassement P

bool AutoriseRelais = false;                // HP18 permission pour fermer le relais
unsigned long timer_pwm_off;                // HP18 timer montrant le temps sans pwm
unsigned long limite_pwm_off = 6000;        // HP18 limite pour temps sans pwm avant ouverture relais (6sec = 5sec norme pour réagir à 0 pwm + 1sec de marge)

// cp pwm values
int cp_pwm_suspend = (1 << PWM_RES) - 1; // HP7 ajuste valeur de suspension en fonction de la résolution
float pwm_c; // pseudo pid output - sets the charging current by pwm

// voltage detection
int peak_voltage = 0;     // Initialize the peak voltage read by pin 36
int current_voltage = 0;  // Initialize the current voltage read by pin 36
int A_voltage = 2400;     // HP17 carte de tests 2200 au lieu de 2400;    // HP8 nouvelle valeur en mV
int B_voltage = 2050;     // HP17 carte de test 1950 au lieu de 2050;     // HP8 nouvelle valeur en mV
int C_voltage = 1700;     // HP8 nouvelle valeur en mV

// charge driving
int charging = 0; // Initialize the charging state (0 = not charging, 1 = charging)

// Electrical values
float P_excedent; // Available power W (instant)
float P_excedent_avg; // Available power W (running average)
float I_excedent; // Available current (instant) - charging current target - A

// Initializing averaging available power values (running average)
const int N_SAMPLES = 2; // number of samples in running average
float buffer_s[N_SAMPLES];
int index_s = 0;
int count_s = 0; // Number of stored samples
float somme_s = 0.0;   // HP EVSE added decimal point
float moyenne_s = 0.0; // HP EVSE added decimal point
// ====== AJOUT GESTION TRIPHASE RESEAU ======
// float Tension_M1 = 230.0;
// float Tension_M2 = 230.0;
// float Tension_M3 = 230.0;
// float Intensite_M1 = 0.0;
// float Intensite_M2 = 0.0;
// float Intensite_M3 = 0.0;
// bool mode_triphase = false;  // Ce paramètre devra être géré pour activer le triphasé
// abonnement
float Imax_phase = 13.0;   // Calculé dans le setup à partir de PAbonneReseau, exemple 9000 VA tri = 13 A/phase, sera calculé suivant l'abonnement donné en paramètre en VA
float marge_phase = 1.0;   // sécurité anti-disjonction
// courant borne max paramétrable

// ######### Setup functions ###########
// function - setup solar charger
void setup_solar_charger() {
 //initialize buffer for averaging available power values (P_excedent_avg)
  for (int k = 0; k < N_SAMPLES; k++) {
    buffer_s[k] = 0;
  }
  // Set up the PWM output (CP signal value)
  bool success = ledcAttachChannel(CP_OUT, PWM_FREQ, PWM_RES, PWM_CHANNEL); // HP7 change à gpio 27, freq 1000, res. 10, ch.0
  if(success) {
    ledcWrite(CP_OUT, cp_pwm_suspend); // HP7 change 255 par cp_pwm_suspend - continous +12V on CP
  }
  // Set up the LED pins as output
  pinMode(PIN1, OUTPUT); // top led
  pinMode(PIN2, OUTPUT); // middle u
  pinMode(PIN3, OUTPUT); // middle d
  pinMode(PIN4, OUTPUT); // bottom led
  // Set the relay pin as output
  pinMode(PIN5, OUTPUT); // relay
  // Initialize relay and LEDs states
  digitalWrite(PIN5, LOW); // Relays open
  AutoriseRelais = false;  // HP18 fermeture relais non authorisée avant fin de tempo 5s
  digitalWrite(PIN1, HIGH); // Top LED on
  digitalWrite(PIN4, LOW); // Bottom LED off
  // set running timer
  timer_depassement = millis();
  // set I_charge_manual
  //TelnetPrint(F("Setup Solar Charger "));TelnetPrint(String(I_charge_manual)); // MC TESTER
  I_charge_manual = I_min_c;
  modeAuto = modeChargeDefaut;// MC remet le mode par défaut
  if (I_charge_manualDef > 0) {
      I_charge_manual = I_charge_manualDef; // MC Remet la valeur I_charge_ManualDef si >0
  }
  // HP8 initialise ADC
  adc1_config_width(ADC_WIDTH_BIT_12);
  adc1_config_channel_atten(ADC_CHAN, ADC_ATTEN_DB_11);
  // HP8 recupere la methode de calibration de l'ESP32 - attention parametres hard coded
  cal_type = esp_adc_cal_characterize(
    ADC_UNIT_1,
    ADC_ATTEN_DB_11,
    ADC_WIDTH_BIT_12,
    1100, // Default Vref in mV
    &adc_chars
  );
  // HP10 mise en mémoire des valeurs initiales
  I_min_c0 = I_min_c;
  I_max0 = I_max;
  I_charge_manual0 = I_charge_manual;
  if (Tension_M2 > 200) {   //MC active le mode triphasé
    mode_triphase = true;
  }
}
// ######### END SETUP ###########

// ######### LOOP FUNCTIONS ###########
//****************
// function - Finds the peak voltage read by pin 27
int findPeakVoltage() {
  int i = 0;
  current_voltage = 0;
  peak_voltage = 0;
  while (i < 1000) {
    current_voltage = adc1_get_raw(ADC_CHAN); // HP8 ESP32 ADC Espressif
    if (current_voltage > peak_voltage) {
      peak_voltage = current_voltage;
    }
    i++;
  }
  peak_voltage = esp_adc_cal_raw_to_voltage(peak_voltage, &adc_chars); // HP8 conversion en mV avec les parametres de calibration ESP32 Espressif
  return peak_voltage;
}

//****************
// function - Current control main loop
void current_control_main_loop() {
  // === Step 1 : Compute electrical values ===
  P_excedent = PuissanceI_M - PuissanceS_M - P_seuil_regul;  // Available power - signed - W
  TelnetPrint("P_excedent: ");TelnetPrintln(String(P_excedent));

  // ===== CALCUL COURANT DISPONIBLE =====
  //float I_dispo = 0; // HP17 changé de place, pour envoi Telnet
  if (mode_triphase) {
    // recalcul abonnement
    Imax_phase = PAbonneReseau / (3.0 * 230.0);
    float I1_dispo = Imax_phase - Intensite_M1;
    float I2_dispo = Imax_phase - Intensite_M2;
    float I3_dispo = Imax_phase - Intensite_M3;

    I_dispo = min(I1_dispo, min(I2_dispo, I3_dispo));
    if (I_dispo = I1_dispo) TensionMaison = Tension_M1;
    if (I_dispo = I2_dispo) TensionMaison = Tension_M2;
    if (I_dispo = I3_dispo) TensionMaison = Tension_M3;
    I_dispo -= marge_phase;
    if (I_dispo < 0) I_dispo = 0;
  } else {
    // mono
    I_dispo = P_excedent / U_reseau;
  }
  // ===== REGULATION MULTI-ZONES =====
  static float I_filtre = 0;
  const float HYSTERESIS_W = 150.0;     // zone neutre
  const float PETIT_SOUTIRAGE_W = -150.0;
  const float GROS_SOUTIRAGE_W  = -600.0;
  if (P_excedent > HYSTERESIS_W) {
    // Injection franche → montée immédiate
    I_excedent = I_dispo;
    I_filtre = I_dispo;
  }
  else if (P_excedent <= HYSTERESIS_W && P_excedent > PETIT_SOUTIRAGE_W) {
    // Zone neutre autour de 0W → on fige
    I_excedent = I_filtre;
  }
  else if (P_excedent <= PETIT_SOUTIRAGE_W && P_excedent > GROS_SOUTIRAGE_W) {
    // Petit soutirage → filtre doux
    I_filtre = 0.8 * I_filtre + 0.2 * I_dispo;
    I_excedent = I_filtre;
  }
  else {
    // Gros soutirage → descente rapide
    I_filtre = 0.4 * I_filtre + 0.6 * I_dispo;
    I_excedent = I_filtre;
  }

  // limites IEC61851 + borne
  if (I_excedent < P_charge_min / U_reseau) I_excedent = 0; // HP17 correction, sinon pas possible de démarrer la charge en auto si pas réglé à plus de 1410W (6A*235V)
  //if (I_excedent < 6.0) I_excedent = 0;
  if (I_excedent > I_max) I_excedent = I_max;

  // Available current - A
  // === Step 2 : Current control loop ===
  if (enab == 1){
    if (I_charge == 0 && P_excedent >= P_charge_min) {
      I_charge = I_excedent;
      timer_depassement = millis();
      delay(10);
    }
    if (charging == 1) {
      if  (P_excedent_avg >= 230) {
        I_charge = I_charge +0.3;
        timer_depassement = millis();
        delay(10);
      } else if (P_excedent_avg < 230 && P_excedent_avg >= bandeMorte) { //HP19 bande morte variable, 0 par défaut //modif limite >= 0 en >= 60
        I_charge = I_charge +0.05;
        timer_depassement = millis();
        delay(10);
      } else if (P_excedent_avg < bandeMorte && P_excedent_avg >= -bandeMorte) { //HP19 bande morte variable, 0 par défaut //ajout bande morte entre 60 et -60
        I_charge = I_charge +0;
        timer_depassement = millis();
        delay(10);
      } else if (P_excedent_avg < -bandeMorte && P_excedent_avg >= -230) { //HP19 bande morte variable, 0 par défaut //modif limite < 0 en < -60
        I_charge = I_charge -0.05;
        timer_depassement = millis();
        delay(10);
      } else if (P_excedent_avg < -230 && P_excedent_avg >= P_charge_max) {
        I_charge = I_charge -0.3;
        timer_depassement = millis();
        delay(10);
      } else if (P_excedent_avg < P_charge_max) {
        if (PAbonneReseau > 0 && P_excedent < -PAbonneReseau * DEPASSEMENT_HARD_STOP){ // HP16 on s'occupe de la limite hard
          I_charge = I_charge - REDUCTION_PAS_B * t_delay_boucle / 1000; // HP16 reduction drastique 5A/4s
          if (I_charge < I_min_c) I_charge = I_min_c; // HP16 jusqu'au minimum si nécessaire
          if (millis() - timer_depassement > DEPASSEMENT_TEMPS_MS) I_charge = 0; // HP16 si on a dépassé le temps, on passe à 0 (même timer)
        } else if (PAbonneReseau > 0 && P_excedent < -PAbonneReseau * DEPASSEMENT_SOFT_START){ // HP16 on s'occupe de la limite soft
          I_charge = I_charge - REDUCTION_PAS_A * t_delay_boucle / 1000; // HP16 reduction moins rapide 2A/4s (pareil que ci-dessous, inséré au cas où)
          if (I_charge < I_min_c) I_charge = I_min_c; // HP16 jusqu'au minimum si nécessaire
          // HP16 pas de trip en soft
        } else {
          I_charge = I_charge -0.5;
          if (millis() - timer_depassement > (t_depassement * 1000)) I_charge = 0;
        }
      }
    }
    if (enabIntHC == 2 && I_charge < I_charge_manual) I_charge = I_charge_manual;  // HP3 si charge auto et charge programmée en meme temps, continuer au moins en programmé
  } else {
    I_charge = 0;
    if (enabIntHC == 1) {  // Gestion HP/HC active, mais HP
      I_charge = 0;
    } else if (enabIntHC == 2) {  // Je passe en heure creuse
      I_charge = I_charge_manual;
    }
  }

  if (modeAuto == 1) {  // MC force le mode Semi-auto, permet de forcer I_charge à la valeur I_charge_manuel
    if (I_charge < I_charge_manual) I_charge = I_charge_manual;
    TelnetPrintln ("Passage mise à I_manual1 - semi auto");
  }
  if (modeAuto == 2) {  // MC force le mode manuel
    I_charge = I_charge_manual;
    TelnetPrintln ("Passage mise à I_manual2 - manuel");
  }
  if (modeAuto == 3) {  // MC force le mode arrêt
    I_charge = 0;
    RAZ_surconso(); // HP16 remet à 0 les variables de vérification dépasement Linky

  }

  protection_Linky(); // HP16 Appel fonction vérification puissance abonné

  maxWhAtteinte = false;
  if (maxWhInput > 0) {  // MC vérifie si Energie de charge a atteint la valeur maxWhInput, si oui on arrête la charge
    if (EnergieCharge_Wh >= maxWhInput) {
      I_charge = 0;
      maxWhAtteinte = true;
    }
  }
  if (DateHoraireDeFin > 0) { // MC vérifie si DateHoraireDeFin a atteint l'heure, si oui on arrête la charge
    uint64_t now = (uint64_t)time(nullptr) * 1000ULL;
    if (now >= DateHoraireDeFin) {
      I_charge = 0;
      maxWhAtteinte = true;
    }
  }

  // Clamp
  if (I_charge > I_max) {
    I_charge = I_max;
  }
  if (I_charge > 0 && I_charge < I_min_c) {
    I_charge = I_min_c;
  }

  // === step 3 : EVSE PWM computing ===
  if (I_charge <= 0) { // HP EVSE changed to <= from ==, prevents negative values
    I_charge = 0;
    if (peak_voltage < A_voltage) {
      ledcWrite(CP_OUT, cp_pwm_suspend); // on suspend la charge
      duty1 = 100.0; // HP EVSE for display
    } else if (peak_voltage >= A_voltage) {
      duty1 = 100.0;              // HP EVSE for display
      digitalWrite(PIN5, LOW);    // Relays open
      AutoriseRelais = false;     // HP18 fermeture relais non authorisée avant fin de tempo 5s
      digitalWrite(PIN4, LOW);    // Bottom LED off
      digitalWrite(PIN2, LOW);    // Middle led off
      digitalWrite(PIN3, LOW);    // Middle led off
      state = 'A';
      charging = 0;
      EnergieCharge_Wh2 = 0.0;    // Remise à zéro du cumul de charge
      EnergieCharge_Wh = 0;
      TempsCharge_ms = 0;         // Remise à zéro du cumul de temps
      maxWhInput = 0;             // Remise à zéro de maxWhInput
      DateHoraireDeFin = 0;       // Remise à zéro de DateHoraireDeFin
      nb_depassement_soft = 0;
      nb_depassement_hard = 0;
    }
  } else {
    if (fact_Icharge != 0) {
      duty1 = ((I_charge * fact_Icharge) / 0.6);        // standard EVSE // HP EVSE declared duty1 in main as used in display
    } else {
      duty1 = (I_charge / 0.6);
    }
    float pwm_c = duty1 * cp_pwm_suspend / 100.0;   // HP7 changement de float pwm_c = duty1 * 255.0 / 100.0;Convert % to 8-bit PWM (0-255)
    cp_pwm_charging = pwm_c;              // convert pwm_c to int
    ledcWrite(CP_OUT, cp_pwm_charging);  // write pwm to the output //AR
  }
}

 //****************
// function - Drives the charger state
void setChargingState() {
  // HP18 Vérifie la permission de fermeture du relais, ouvre si pas permis
  if (duty1 < 100 && duty1 > 0){ // HP18 il y a un pwm actif
    timer_pwm_off = millis(); // HP18 remet le compteur de temps sans pwm à 0
    AutoriseRelais = true;  // HP18 on autorise la fermeture du relais
  } else {
    if (millis() - timer_pwm_off > limite_pwm_off){ // HP18 si il n'y a pas de demande pwm pendant plus de temps que la limite
      AutoriseRelais = false; // HP18 on empêche la fermeture du relais (même en état C)
      digitalWrite(PIN5, LOW); // HP18 on ouvre le relais
      AutoriseRelais = false;  // HP18 fermeture relais non authorisée avant fin de tempo 5s
    }
  }

  // Set the charging state based on the peak voltage
  if (peak_voltage > A_voltage) {
    //state A - disconnected
    state = 'A';
    charging = 0;
    I_charge = 0;
    duty1 = 100.0;              // HP EVSE for display
    ledcWrite(CP_OUT, cp_pwm_suspend);     // HP7 change à cp_pwm_suspend - +12V;  // CP set to fixed +12V //AR // HP EVSE - reinstated, necessary otherwise stays at previous value
    digitalWrite(PIN5, LOW);    // Relays open
    AutoriseRelais = false;     // HP18 fermeture relais non authorisée avant fin de tempo 5s
    digitalWrite(PIN4, LOW);    // Bottom LED off
    digitalWrite(PIN2, LOW);    // Middle u led off
    digitalWrite(PIN3, LOW);    // Middle d led off
    if (!Deja_Etat_A){          // HP24 pour stockage de la charge à la déconnection seulement au changement d'état et avant remise à zéro des compteurs
      Deja_Etat_A = true;       // HP24 mise a 1 de l'indicateur
      RecordChargeVE();  // HP24 enregistre la charge au décrochage de la prise
    }
    EnergieCharge_Wh2 = 0.0;    // Remise à zéro du cumul de charge
    TempsCharge_ms = 0;         // Remise à zéro du cumul de temps
    EnergieCharge_Wh = 0;
    maxWhInput = 0;             // Remise à zéro de maxWhInput
    DateHoraireDeFin = 0;       // Remise à zéro de DateHoraireDeFin
    nb_depassement_soft = 0;
    nb_depassement_hard = 0;
    RAZ_surconso();             // HP16 remet à 0 les variables de vérification dépasement Linky
  } else if (peak_voltage > B_voltage) {
    //state B - connected (ready)
    state = 'B';
    charging = 0;
    digitalWrite(PIN5, LOW); // Relays open
    AutoriseRelais = false;  // HP18 fermeture relais non authorisée avant fin de tempo 5s
    digitalWrite(PIN4, LOW); // HP EVSE reset alarm led
    Deja_Etat_A = false;     // HP24 RAZ du flag etat A
  } else if (peak_voltage > C_voltage) {
    //state C - charge
    state = 'C';
    charging = 1;
    if (AutoriseRelais){ // HP18 ferme le relais seulement si il y a une demande de pwm
      digitalWrite(PIN5, HIGH); // Relays closed
      digitalWrite(PIN4, LOW); // HP EVSE reset alarm led
    }
    Deja_Etat_A = false;     // HP24 RAZ du flag etat A
  } else {
    //state F - unknown/error
    state = 'F'; // CP set to fixed -12V
    charging = 0;
    ledcWrite(CP_OUT, 0);       //AR // HP EVSE only possibility to get out of this state is to reset
    duty1 = 0;                  // HP8 met le pwm à 0 pour affichage
    modeAuto = 3;               // HP8 force le mode arrêt
    digitalWrite(PIN5, LOW);    // Relays open
    AutoriseRelais = false;     // HP18 fermeture relais non authorisée avant fin de tempo 5s
    digitalWrite(PIN4, HIGH);   // Bottom LED off // HP EVSE set alarm
    digitalWrite(PIN3, LOW);    // Middle d LED off
    digitalWrite(PIN2, LOW);    // Middle u LED off
    Deja_Etat_A = false;        // HP24 RAZ du flag etat A
  }
}


//****************
// function - led status display (charging state)
void display_charging_state() {
  if (charging == 1) {
    digitalWrite(PIN3, blinkState);   // HP EVSE use blinking signal
    digitalWrite(PIN2, !blinkState);  // HP EVSE alternating
  }
}

//****************
// function - led status display (pause state)
void display_pause_state() {
  if (charging == 0 && state == 'B') {  // HP EVSE changed to B from b
    digitalWrite(PIN3, blinkState);     // HP EVSE use blinking signal
    digitalWrite(PIN2, blinkState);     // HP EVSE at the same time
  }
}

//****************
// function - Running average of the available power value
void average_available_power() {
  // Cancels older value from the sum
    somme_s -= buffer_s[index_s];
    // Stores new value in buffer
    buffer_s[index_s] = P_excedent;
    // Add new value to the sum
    somme_s += P_excedent;
    // Updates circular index
    index_s = (index_s + 1) % N_SAMPLES;
    // Increments counter if the buffer is not full
    if (count_s < N_SAMPLES) {
    count_s++;
    }

    // Computes average value
    moyenne_s = somme_s / count_s;
    P_excedent_avg = moyenne_s;
    delay(1);  // Short delay between readings
}

//****************
// function - Calcul de l'énergie délivrée // MC pour gérer le cumul de recharge
void calc_deliv_energy () {
  unsigned long nowVe = millis(); // HP1 - changé en dehors du test if {}
  if (state == 'C') { // HP EVSE change to C from c
    unsigned long delta = nowVe - lastUpdateVe; // MC pour gérer le temps de charge
    float laTension = (TensionMaison > 0.0f ? TensionMaison : U_reseau);
    EnergieCharge_Wh2 += (I_charge * laTension * delta) / 3600000.0; // HP1 - calcul en float
    EnergieCharge_Wh = (int)(EnergieCharge_Wh2 + 0.5f); // MC passage en int pour l'affichage
    TempsCharge_ms += delta;    // MC ⏱ cumul du temps de charge
  }
  lastUpdateVe = nowVe; // HP1 - changé en dehors du test if {}
}

//****************
// Debug

void telnet_values() {
  TelnetPrint(F("Router enable : "));  TelnetPrint(String(enab));
  TelnetPrint(F("  Mode Auto  : "));  TelnetPrint(String(modeAuto));
  TelnetPrint(F("  HC / HP enable : "));  TelnetPrintln(String(enabIntHC));
  TelnetPrint(F("Power surplus : "));  TelnetPrint(String(PuissanceI_M));
  TelnetPrint(F("   Power consumption : "));  TelnetPrint(String(PuissanceS_M));
  TelnetPrint(F("   P_excedent : "));  TelnetPrint(String(P_excedent));
  TelnetPrint(F("   P_excedent (avg) : "));  TelnetPrintln(String(P_excedent_avg));
  TelnetPrint(F("I_excedent : "));  TelnetPrint(String(I_excedent));
  TelnetPrint(F("   I_charge : "));  TelnetPrint(String(I_charge));
  TelnetPrint(F("   PWM : "));  TelnetPrint(String(duty1));
  TelnetPrint(F("   Registre pwm : "));  TelnetPrintln(String(cp_pwm_charging)); // HP7
  TelnetPrint(F("Peak voltage : "));  TelnetPrint(String(peak_voltage));
  TelnetPrint(F("   Charging state : "));  TelnetPrint(String(state));
  TelnetPrint(F("   Relay state : "));  TelnetPrintln(String(digitalRead(PIN5)));
  TelnetPrint(F("I_charge_manuel corrigé : "));  TelnetPrintln(String(I_charge_manual * fact_Icharge));
  TelnetPrint(F("I_charge_manuel : "));  TelnetPrint(String(I_charge_manual));
  TelnetPrint(F("   enabIntHC : "));  TelnetPrint(String(enabIntHC));
  TelnetPrint(F("   Timer: ")); TelnetPrintln (String(millis() - timer_depassement));
  TelnetPrint(F("I_min_c : "));  TelnetPrint(String(I_min_c));
  TelnetPrint(F("    I_max : "));  TelnetPrintln(String(I_max));
  TelnetPrint(F("AUT : "));  TelnetPrint(String(AUT_target));
  TelnetPrint(F("   SMI : "));  TelnetPrint(String(SMI_target));
  TelnetPrint(F("   SOL : "));  TelnetPrint(String(SOL_target));
  TelnetPrint(F("   ON : "));  TelnetPrint(String(ON_target));
  TelnetPrint(F("   OFF : "));  TelnetPrintln(String(OFF_target));
  TelnetPrint(F("Tension_M: "));  TelnetPrint(String(Tension_M));TelnetPrint(F("   Tension_T: "));  TelnetPrint(String(Tension_T));TelnetPrint(F("   TensionMaison: "));  TelnetPrint(String(TensionMaison));TelnetPrint(F("   Tension réseau: "));  TelnetPrintln(String(U_reseau));
  TelnetPrint(F("Delais boucle: "));  TelnetPrint(String(t_delay_boucle));
  TelnetPrint(F("   P abonné : "));  TelnetPrintln(String(PAbonneReseau));
  #ifdef bridage //JCM debug variables si option bridage auto
  TelnetPrint(F("   Flag bridage : "));  TelnetPrint(String(apiBridageFlag)); // JCM état bridage donné par l'api
  TelnetPrint(F("   etat Bridage : "));  TelnetPrintln(String(bridageEffectif)); //JCM état réel bridage sur passerelle (état relais)
  #endif
}


// ######### END LOOP ###########

// HP16 Nouvelle fonction de vérification de dépassement puissance abonné - Pour manuel et semi auto. En auto vérifiaction faite dans la boucle de contrôle
void protection_Linky() {
  // Calcul des seuils
  seuil_soft = PAbonneReseau * DEPASSEMENT_SOFT_START;
  seuil_hard = PAbonneReseau * DEPASSEMENT_HARD_STOP;

  // Point d'entrée:
  // On ne rentre pas dans la boucle de limitation si:
  //  -PAbonneReseau n'est pas > 0
  //  -en Auto solaire uniquement (ModeAuto = 0 et (enabIntHC =1 ou =0))
  //  -I_charge = 0 (donc si: Mode arrêt, Mode Auto en heure pleine, Mode Auto si depassement de l'import pendant x secondes)
  //  -en mode semi-auto ET au dessus de I_manual (modeAuto = 1 & I_charge > I_manual), la réduction se fait dans le control auto pour la partie solaire
  //  -en Auto ET et enabIntHC =2 ET au dessus de I_manual (modeAuto = 0 & enabIntHC = 2 & I_charge > I_manual), la réduction se fait dans le control auto pour la partie solaire
  //  -il y a des excédents
  //-> on remet tout à 0 et on ne fait pas de limitation

  if (PAbonneReseau <= 0 || I_charge <= 0 || P_excedent > 0 || (modeAuto == 0 && enabIntHC != 2) || (modeAuto == 1 && I_charge > I_charge_manual) || (modeAuto == 0 && enabIntHC == 2 && I_charge > I_charge_manual)) {
      // On remet les valeurs des limites à 0
      Limstate = NORMAL;
      reduction_Linky = 0;
      I_relance = 0;
      I_limited = 0;
      return; // on retourne sans changer I_charge
  }

  // *********************************************************
  // Definition des états machine
  switch (Limstate) {
    case NORMAL:
      if (PuissanceS_M > seuil_hard) { // Passage de normal à hard limit
        Limstate = HARD_LIMIT;
        timer_depassement_reseau = millis(); // on remet le décompte de dépassement à 0
        reduction_Linky = 0;
      }
      else if (PuissanceS_M > seuil_soft) { // Passage de normal à soft limit
        Limstate = SOFT_LIMIT;
        timer_depassement_reseau = millis(); // on remet le décompte de dépassement à 0
        reduction_Linky = 0;
      }
      break;

    case SOFT_LIMIT:
      if (PuissanceS_M > seuil_hard) { // passage de soft a hard limit
        Limstate = HARD_LIMIT;
        timer_depassement_reseau = millis(); // on remet le décompte de dépassement à 0
        reduction_Linky = 0;
      }
      else if (PuissanceS_M <= seuil_soft) {
        // smooth recovery
        Limstate = RELANCE;
        I_relance = I_limited;     // on prépare la valeur de relance
        timer_relance = millis(); // on remet le décompte de relance à 0
      }
      break;

    case HARD_LIMIT:
      if (millis() - timer_depassement_reseau > DEPASSEMENT_TEMPS_MS) { // hard limit et dépassement du temps, on suspend la charge
        Limstate = SUSPENDED;
        timer_relance = millis(); // on remet le décompte de relance à 0
        reduction_Linky = 0;
      }
      else if (PuissanceS_M <= seuil_soft) { // retour sous soft limit, on peut remonter à partir d'où on était
        Limstate = RELANCE;
        I_relance = I_limited;     // on prépare la valeur de relance
        timer_relance = millis();
      }
      break;

    case SUSPENDED: // suspension de la charge (hard limit pendant trop longtemps)
      I_limited = 0;
      if ((PAbonneReseau - PuissanceS_M) > (I_min_c * U_reseau) && millis() - timer_relance > tempoRelance) { // on ne peut reprendre la charge qu'après la tempo
        Limstate = RELANCE;
        I_relance = I_min_c; // on redémarre à I_min_c
        reduction_Linky = 0;
      }
      break;

    case RELANCE:
      // rien, voir dans les action
      break;
  }

  // ********************************************************
  // Actions d'après les états machine

  switch (Limstate) {
    case NORMAL:
      // Si on change la charge manuelle, on s'assure de changer la limite aussi
      if (I_charge_manual <= I_limited) {
          I_limited = I_charge_manual;
          reduction_Linky = 0;
          I_relance = 0;
          break;
      }
      // Pas de changement si on ne vient pas après  d'une limite
      if (reduction_Linky == 0 && I_relance == 0) {
          I_limited = I_charge; // on met à la valeur courante
      }
      // Les autres cas: on revient de la la relance, I_limited est déjà à la bonne valeur
      break;

    case SOFT_LIMIT:
      reduction_Linky = REDUCTION_PAS_A * t_delay_boucle / 1000; // on réduit de 2A/4s (ajustement d'après la tempo de boucle)
      I_limited -= reduction_Linky;
      // Si on change la charge manuelle, on s'assure de changer la limite aussi
      if (I_charge_manual <= I_limited) {
        I_limited = I_charge_manual;
      }
      if (I_limited < I_min_c) I_limited = I_min_c;
      break;

    case HARD_LIMIT:
      reduction_Linky = REDUCTION_PAS_B * t_delay_boucle / 1000; // on réduit de 5A/4s (ajustement d'après la tempo de boucle)
      I_limited -= reduction_Linky;
      // Si on change la charge manuelle, on s'assure de changer la limite aussi
      if (I_charge_manual <= I_limited) {
          I_limited = I_charge_manual;
      }
      if (I_limited < I_min_c) I_limited = I_min_c;
      break;

    case SUSPENDED:
      I_limited = 0; // La charge est arrêtée
      break;

    case RELANCE:
      float target = I_charge_manual; // on met la valeur à avoir en mémoire

      // On vérifie les surpassements même pendant la relance
      if (PuissanceS_M > seuil_hard) {
          Limstate = HARD_LIMIT;
          reduction_Linky = 0;
          timer_depassement_reseau = millis();
          break;
      }
      if (PuissanceS_M > seuil_soft) {
          Limstate = SOFT_LIMIT;
          reduction_Linky = 0;
          timer_depassement_reseau = millis();
          break;
      }

      // Si on change la charge manuelle, on s'assure de changer la limite aussi
      // Et si c'est inférieur à I_relance, on a atteint le retour à la normale
      if (target <= I_relance) {
          I_relance = target;
          I_limited = target;
          reduction_Linky = 0;
          Limstate = NORMAL;
          break;
      }

      // Si on a de la marge, on monte doucement (+0.3A a chaque passage)
      if ((PAbonneReseau - PuissanceS_M) > 0.3 * U_reseau) {
          I_relance += 0.3;
      }

      // On a atteint le retour à la normale
      if (I_relance >= target) {
          I_relance = target;
          I_limited = target;
          Limstate = NORMAL;
          break;
      }

      // Si normal pas atteint, on place la limitation
      I_limited = I_relance;
      break;
  }

  // On met la limitation, si il y en a une,  sur la sortie
  I_charge = I_limited;
}


void RAZ_surconso() {
    // remet à 0 les variables de vérification dépasement Linky
    Limstate = NORMAL;
    //I_limited = I_charge_manual;
    I_limited = I_min_c;
    I_relance = 0;
    reduction_Linky = 0;
}







