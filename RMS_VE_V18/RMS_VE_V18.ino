// ########### ajouts station VE ##########
//#define bridage             // JCM pour gérer la version avec ou sans bridage automatique de  l'injection
// modif ESP_ARD MC - ajout des variables station VE
#include "Options_compilation.h"  // GB02 choix des sources de mesure et des écrans
#define VersionCompileMC 17 // MC pour gérer la mise à jour du fichier paramètres de la borneVE dans le fichier "parborneve.json"
#ifndef bridage
 #define Version "18.00_station_VE_h3rv3_3.0.6.hc10" // sans option bridage
#else
 #define Version "18.00_station_VE_h3rv3_3.0.6.brid" //avec ajouts bridage JCM (versions 3.0.brid)
#endif
#define CarteVersion "Esp32 H3rv3"
#define PIN1 21          // top led      // HP EVSE moved from solar_charger
#define PIN2 22          // middle up    // HP EVSE moved from solar_charger
#define PIN3 23          // middle down  // HP EVSE moved from solar_charger
#define PIN4 25          // bottom led   // HP EVSE moved from solar_charger
#define PIN5 13          // relay
#define HOSTNAME "RMS-ESP32-"
#define DateVersion "01/01/2027"  // ESP_ARD MC gérer la date de version du firmware

/*
  PV Router / Routeur Photovoltaïque
  VERSION STATION DE CHARGE VE RMS pour ESP32 & Arduino Uno
  ****************************************
  =======================================
  ATTENTION : Cette version est MODIFIEE pour fonctionner avec la station de charge solaire VE RMS version esp32 (carte dédiée)!
  Version du 20250930 - Ajout sur page principale HTML d'une fenêtre d'information de charge VE - MC - modif sur server.ino et pageHtmlmain.h
  Version du 20251001 - Ajout gestion mode auto/manuel - MC - modif sur server.ino et pageHtmlmain.h
  Version du 20251002 - Ajout gestion mode auto/manuel/arrêt - MC - modif sur server.ino et pageHtmlmain.h
  Version du 20251017 - Ajout gestion de la puissance de charge cumulée et d'un quota maximum de charge et gestion de la pageHtmlPara.h des paramètres
  Version du 20251106 - Ajout gestion mode Auto/Semi-auto/Manuel/Arrêt et gestion des 2 systemes par le define ou de ARDUINO_UNO en ligne 4 de ce fichier. MC
  Version du 20251121 - V2.3.1 correction du calcul energie chargée, ajout telnet data, correction titre page manquant - changements marqués HP1
  Version du 20251129 - V2.3.2 gestion des paramètres borne VE dans import/export et modification zone de stockage, remise à zéro de EnergieCharge_Wh2 dans state 'A'
                               correction defaut affichage courant si pas d'écran oled
                               remplacement courbe VA par courbe intensité de charge
  Version du 20251203 - V2.3.3 ajout mode auto solaire; ne s'arrete pas si enab programmé et qu'en même temps on a une charge par programme horaire (I_manual)
                               correction texte couleurs pour courbe VA/I_charge
  Version du 20251209 - V2.4 mise en place avec version RMS 16.09 pages web et Solar_Charger pour ESP32 et Arduino Uno
  Version du 20251212 - V2.4.1 modifications marquées HP7
                              correction passage de enabIntHC à la page web, L1209-1210 Server.ino
                              enlève clignotement des états et changement de texte L515, L518, L520 PageAccueil.h
                              ajout cp_pwm_charging dans data telnet L421 solar_charger.ino
                              creation conditions pour les targets sur oled dans EcranLED.ino , ajout dans Telnet
                              ajuste resolution pwm a 10 bits
                              nettoyage vieux code dans solar_charger (non marqué)
  Version du 20251214 - V2.4.2 modifications marquées HP7 de la version 2.4.1 et MC
                              Page web dimension dynamique suivant texte, affichage borne VE
                              Modifier message dans la page web, gestion HP/HC
                              Mise en Rouge de l'intensité de charge si enab=0 donc pas de régulation, si Noir la régulation est active
                              Correction partie Arduino uno et carte Pedro
  Version du 20251215 - V2.5  Page WEB rajout du temps de charge
                              Message dans la page web de la borne VE
                        V2.5.1 Added initialisation of I_charge_manual during setup
                              Changed voltage detection levels
  Version du xxxxxxxx - V2.6.4 par MC
  Version du 20260212 - V2.6.5 modifs marquées HP8
                              Modification mode de lecture ADC (necessite de changer du code dans Source_UxI, les deux modes ne peuvent pas cohabiter) - Solar_Router.ino, Solar_Charger.ino, Source_UxI.ino
                              Modification de peak_voltage en mV avec constantes de calibratin ESP32 Espressif et nouvelles constantes de seuil des états- Solar_Charger.ino
                              Ajout mise à 0 de duty1 et mode_auto sur arrêt en état F - Solar_Charger.ino
                              Enlevé la fonction display_values(), telnet envoie aussi sur la liaison série - Solar_Router.ino, Solar_Charger.ino
                              Mise en place de la régulation même si le delay de boucle est égal à 0 (n'était pas défini) - Solar_Router.ino
                              Courbe I_charge en A et sur échelle différente adaptée à la charge - JS_Acceuil.h
                              Modification des textes HP/HC et enlèvement clignotement - PageAcceuil.h
  Version du 20260217 - V2.6.6 Correction sauvegarde du paramètre PAbonneReseau, changé VersionCompileMC=13 pour assurer reload
                              PageHtmlBorneVE, L-387
                              Server.ino, ajout L-1104
                              Stockage.ino, ajout L-1049 et L-1079
                              Ajout dans TelnetPrint()
                              Pas de texte additionel pour la case mode si enabIntHC est à 0 (pas de programmation HP/HC) PageAcceuil.h, L-960+
                              Changement de titre dans la page Paramètres VE (il était fixe a Router RMS) JS_Commun.h, L-77 [changer à titre routeur dynamique?]
                              Introduit update de enabIntHC à la sauvergarde des actions (à cause de l'élimination d'un InitGPIO() dans la V17), marqué HP9 dans Server.ino
  Version du 20260217 - V2.6.7 Correction sauvegarde du paramètre t_delay_boucle qui revenat à 1000 après sauvegarde à 0, marqué HP9 dans PageHtmlBorneVE.h
  Version du 2026028 - V2.6.8 PageHtmlBorne.h avec une affichage d'information à la sauvegarde des paramètres et sur PageAccueil.h une 2ème boite de configBox pour
                              modifier maxWhInput et DateHoraireDeFin
                              Complément Hervé (V 7A) Ajout d'un deuxième niveau de charge, modifs HP10 dans Solar_Router, Server.ino (667, 672,1067-1069, 1117-1119,1124-1128),
                              Stockage.ino (1050-1052, 1083-1085, 1092-1095), PageHtmlBorneVE.h (128-130, 381-383, 404-406, 433-435)
                              Programmé comme actif sur niveau haut de gpio14 - Revu de la version basée en V17.05 dû à une erreur qui empêchait l'ajustement de I_charge_manual
                              Mise à jour de UxI pour utilisation de adc1_get_raw() - Solar_router (2089-2099). Source_UxI.ino (5-18, 33, 44, 45). Marqué HP12
  Version du 2026038 - V2.7   Basculement de la 2.6.8 intermédiaire vers la définitive 2.7 et la 17.16 et supression de toute la partie gestion pour la carte Pedro et Arduino uno
  Version du 20260501 - V2.8  Rajout pour mémoriser le modeChargeDefaut et I_charge_manualDef, dans les paramètres de la borne pour si redémarrage de l'ESP32 il prend en compte ces
                              paramètres pour relancer la charge dans cet état mémorisé et si le paramètre I_charge_manualDef est >0 à il active I_charge_manual avec cette valeur.
                              Modifications dans Solar_Router ajout des 2 variables, dans PageHTMLBorneVE.h, Server.ino, Stockage.ino et Solar_Charger
  Version du 20260520 - V2.9  Rajouter gestion dans Server.ino HP14 pour I_min_c0 et I_max0 pour envoyer les bons paramètres dans la page paramètres VE et dans Solar_Router
                              I_charge_manual0 = I_charge_manual
  Version du 20260530- V2.9.1 Revue delestage HP16. Ajout d'un pas de 5A si zone 'hard' atteinte, modification logique de la boucle de relance, mise en place relance douce après un depassement soft
                        2.9.2 HP17 pour essais delestage dans source UxI, entrée intensité avec potentiomètre sur gpio 33 sur carte de test , voltage fixe, point milieu fixe
                        2.9.3 HP16 Revue complete de la fonction de protection puissance aboné
                        2.9.4 HP18 Ajout prévention fermeture relais sans pwm actif et ouverture relais après 5s sans pwm actif
                        2.9.5 HP19 Enlève bande morte, avec une variable bandeMorte = 0 à cause des interférence avec le contrôleur de la batterie maison
                        2.9.6 MC Rajouter paramètre bandeMorte pour gérer la bande morte
  Version du 20260622- V3.0.0 MC version gérant le traiphasé avec Tension_M1, Tension_M2, Tension_M3 et Intensite_M1, Intensite_M2, Intensite_M3 et la variable mode_triphase
  Version du 20260723- V3.0.3 JCM Ajouts pour bridage export sur connection site externe - compiler avec //#define bridage décommenté
  Version du 20260723- V3.0.4 HP24 Ajout log des charges par mois ChargesEV_aaaamm.csv- efface le plus vieux fichier du log de charge avant écriture si occupation >80% mémoire.
                              HP25 Sauvegarde de I_charge_manual/0/1 pour le premier ou deuxième jeu de constantes au changement - dans Solar_Charger
  Version du 20260729- V3.0.5 HP26 Pas de reboot sur puissance non reçue en mode manuel ou charge HC  - Solar_Router, EcranLED.ino, Server.ino, commonFx.ino
  Version du 20260802- V3.0.6 MC mise en place des évolutions Enphase, corrections et améliorations avec l'affichage EcranLED
  Version du 20261228 - GB01 bouton et LED J7 ; GB02 portage de la station VE 3.0.6 sur le routeur 18.00 et choix à la compilation (Options_compilation.h)
  =======================================
*/
// Détail Historique des versions dans About.h

//Librairies
#include <Arduino.h>
#include <WiFi.h>
#include <esp_wifi.h> // SR19 2026 / accès couche IDF Espressif (bas niveau) pour WPS depuis gestionnaire ESP32 en 3.3.6+
#include <WiFiClientSecure.h>
#include <WebServer.h>
#if OPT_OTA_IDE || OPT_SRC_ENPHASE  // GB04 Enphase cherche sa passerelle par mDNS
#include <ESPmDNS.h>
#endif
#if OPT_OTA_IDE  // GB04
#include <ArduinoOTA.h>    //Modification On The Air
#endif  // GB04
#include <PubSubClient.h>  //Librairie pour la gestion Mqtt
#include <esp_sntp.h>
#include "OneWire.h"  // V2.3.8 depuis .zip github (pas bib arduino : même N° de version mais different !!)
// + modif OneWire.cpp : #undef interrupts et #undef noInterrupts
// + modif OneWire_direct_gpio.h : remplacement 2x digitalPinIsValid(pin) par pin < SOC_GPIO_PIN_COUNT
#include "DallasTemperature.h"
#include "UrlEncode.h"
#include <HardwareSerial.h>
#include <Update.h>
#include <esp_task_wdt.h>  //Pour deinitialiser le watchdog. Nécessaire pour les gros program en ROM. Mystère non élucidé
#include <EthernetESP32.h>
#include <esp_wps.h>  //Librairie WPS pour appairage automatique connexion WiFi //SR19
#include "Actions.h"
#include "FS.h"
#include "LittleFS.h"
#include <ArduinoJson.h>
#include "esp_partition.h"
#include "esp_flash.h"
#include "CST820.h"
#include "initGT911.h"
#include <rom/rtc.h>
#include "esp_adc_cal.h" // HP8 ADC ESP32 Espressif
#include "driver/adc.h" // HP8 ADC ESP32 Espressif
#include "esp_system.h"
#if OPT_TERMINAL  // GB02
#include <WebSocketsServer.h>
#endif  // GB02


// Pages WEB
#include "PageAccueil.h"
#include "JS_Accueil.h"
#include "PageActions.h"
#include "JS_Actions.h"
#include "PagePara.h"
#include "JS_Para.h"
#include "PageBrute.h"
#include "JS_Brute.h"
#include "PageCommun.h"
#include "JS_Commun.h"
#include "PageHtmlJS_OTA.h"
#include "PageHtmlJS_Heure.h"
#include "PageHtmlJS_Couleurs.h"
#include "PageHtmlJS_Export.h"
#include "PageHtmlJS_Connect.h"
#include "PageHtmlBorneVE.h"    // ESP_ARD MC gestion des paramètres Borne de recharge VE, UART
#if OPT_TERMINAL  // GB02
#include "PageHtmlJS_Terminal.h"
#endif  // GB02

//Watchdog de 180 secondes. Le systeme se Reset si pas de dialoque avec le LINKY ou JSY-MK-194T/333 ou Enphase-Envoy pendant 180s
//Watchdog for 180 seconds. The system resets if no dialogue with the Linky or  JSY-MK-194T/333 or Enphase-Envoy for 180s
#define WDT_TIMEOUT 180


#define SER_BUF_SIZE 4096
#define TEMPERATURE_PRECISION 12

#define MODE_INACTIF 0
#define MODE_DECOUPE_ONOFF 1  //Découpe pour Triac,OnOff pour SSR
#define MODE_MULTISINUS 2
#define MODE_TRAINSINUS 3
#define MODE_PWM 4
#define MODE_DEMISINUS 5



//Nombre Actions Max
#define LES_ACTIONS_LENGTH 10  //Ne pas toucher -Javascript connais pas
//Nombre Routeurs réseau Max
#define LES_ROUTEURS_MAX 8  //Ne pas toucher -Javascript connais pas

//VARIABLES
const char *ap_default_ssid;        // Mode Access point  IP: 192.168.4.1
const char *ap_default_psk = NULL;  // Pas de mot de passe en AP,

//Paramètres pour le stockage en ROM apres les données du RMS
unsigned long Cle_ROM;

String ssid = "";
String password = "";
String CleAcces = "";
String CleAccesRef = "";
String Source = "NotDef";
String Source_data = "NotDef";
String SerialIn = "";
String hostname = "";
byte dhcpOn = 1;
byte ModePara = 0;    //0 = Minimal, 1= Expert
byte ModeReseau = 0;  //0 = Internet, 1= LAN only, 2 =AP pas de réseau
byte ESP32_Type = 0;  //0=Inconnu,1=Wroom seul,2=Wroom 1 relais,3=Wroom 4 relais,
                      //4 = Ecran 320*240 ILI9341/BL21 2.8pouces
                      //5 = Ecran 320*240 ST7789/BL21  2.8pouces
                      //6 = Ecran 320*240 ILI9341/BL27 2.4pouces
                      //7 = Ecran 320*240 ST7789/BL27  2.4pouces
                      //8 = Ecran 320*240 ST7789/BL27  2.4pouces capacitif
                      //9 = Ecran 320*240 ST7789/BL27  2.8pouces capacitif
                      //10 = ESP32-ETH01
byte LEDgroupe = 0;   //0:pas de LED,1à9 pour les LED. 10 et 11 pour les écrans  OLED
byte rotationOLED = 2;
byte LEDyellow[] = { 0, 18, 4, 2, 4, 0, 0, 0, 0, 0, 18, 4, 18, 4 };     //Ou SDA pour OLED
byte LEDgreen[] = { 0, 19, 16, 4, 17, 0, 0, 0, 0, 0, 19, 32, 19, 32 };  //ou SCL pour OLED
unsigned long Gateway = 0;
unsigned long masque = 4294967040;
unsigned long dns = 0;
unsigned long RMSextIP = 0;
unsigned int MQTTRepet = 0;
unsigned long MQTTIP = 0;
unsigned int MQTTPort = 1883;
String MQTTUser = "User";
String MQTTPwd = "password";
String MQTTPrefix = "homeassistant";  // prefix obligatoire pour l'auto-discovery entre HA et Core-Mosquitto (par défaut c'est homeassistant)
String MQTTPrefixEtat = "homeassistant";
String MQTTdeviceName = "routeur_rms";
String TopicP = "PuissanceMaison";
byte subMQTT = 0;
String nomRouteur = "Routeur - RMS";
String nomSondeMobile = "Données Maison";
String nomSondeFixe = "Données seconde sonde";
String nomSfixePpos = "Conso.";    //Puissance positive
String nomSfixePneg = "Produite";  //Puissance négative
String Couleurs = "";              // Couleurs pages web
byte WifiSleep = 1;
bool wifi_connectedIPV6G = false;
String STX = String((char)2);  // Start transmission
String ETX = String((char)3);  // End   transmission
String ES = String((char)27);  //ESC Separator
String FS = String((char)28);  //File Separator
String GS = String((char)29);  //Group Separator
String RS = String((char)30);  //Record Separator
String US = String((char)31);  //Unit Separator
String MessageH[10];
int idxMessage = 0;
int cptLEDyellow = 0;
int cptLEDgreen = 0;

//**************
//   Horloge
//**************
String DATE = "";
String DateCeJour = "";  //Plus utilisé depuis V13
String DateAMJ;
String oldDateAMJ = "";
bool HeureValide = false;
int16_t HeureCouranteDeci = 0;
int16_t idxPromDuJour = 0;
int16_t Int_Heure = 0;  //Heure interne
int16_t Int_Minute = 0;
int16_t Int_Seconde = 0;
int16_t old_Heure = 0;
int16_t old_Minute = 0;
byte Horloge = 0;  //0=Internet, 1=Linky, 2=Interne, 3=IT 10ms/triac, 4=IT 20ms, 5=externe
byte idxFuseau = 0;
String ntpServer = "";
const char *ntpServer1 = "fr.pool.ntp.org";
bool LastRecordConf = false;

// ***************************
// Stockage des données en ROM
// ***************************
//Plan stockage

#define adr_HistoAn 0          //taille 2* 370*4=1480
#define adr_E_T_soutire0 1480  // 1 long. Taille 4 Triac
#define adr_E_T_injecte0 1484
#define adr_E_M_soutire0 1488    // 1 long. Taille 4 Maison
#define adr_E_M_injecte0 1492    // 1 long. Taille 4
#define adr_DateCeJour 1496      // String 8+1
#define adr_lastStockConso 1505  // Short taille 2
#define adr_ParaActions 1507     //Clé + ensemble parametres peu souvent modifiés
#define NbJour 370               //Nb jour historique stocké

//Paramètres écran
byte rotation = 3;
uint16_t Calibre[] = { 0, 0, 0, 0, 0, 0, 0, 0 };
unsigned long DurEcran = 30000;
byte clickPresence = 0;
int8_t NumPageBoot = 0;


//Paramètres électriques
bool EnergieActiveValide = false;
long EAS_T_J0 = 0;
long EAI_T_J0 = 0;
long EAS_M_J0 = 0;  //Debut du jour energie totale active
long EAI_M_J0 = 0;
float Tension_T, Intensite_T, PowerFactor_T, Frequence;
float Tension_M, Intensite_M, PowerFactor_M;
long Energie_T_Soutiree = 0;
long Energie_T_Injectee = 0;
long Energie_M_Soutiree = 0;
long Energie_M_Injectee = 0;
long EnergieJour_T_Injectee = 0;
long EnergieJour_M_Injectee = 0;
long EnergieJour_T_Soutiree = 0;
long EnergieJour_M_Soutiree = 0;
int PuissanceS_T, PuissanceS_M, PuissanceI_T, PuissanceI_M;
int PuisMaxS_T = 0, PuisMaxS_M = 0, PuisMaxI_T = 0, PuisMaxI_M = 0;
int PVAS_T, PVAS_M, PVAI_T, PVAI_M;
float PuissanceS_T_inst, PuissanceS_M_inst, PuissanceI_T_inst, PuissanceI_M_inst;
float PVAS_T_inst, PVAS_M_inst, PVAI_T_inst, PVAI_M_inst;
float Puissance_T_moy, Puissance_M_moy;
float PVA_T_moy, PVA_M_moy;

// PhDV61   float ne suffit pas lorsque la valeur totale devient très grande, et les incréments très petits (pendant le routage par exemple)
double EASfloat = 0;
double EAIfloat = 0;

int PactConso_M, PactProd;
int16_t tabPw_Maison_5mn[600];  //Puissance Active:Soutiré-Injecté toutes les 5mn
int16_t tabPw_Triac_5mn[600];
int16_t *tabTemperature_5mn[4] = {};  // GB04 réservé seulement pour les sondes présentes (PrepareHistoriques)
int16_t tabPw_Maison_2s[300];   //Puissance Active: toutes les 2s
int16_t tabPw_Triac_2s[300];    //Puissance Triac: toutes les 2s
int16_t tabPva_Maison_2s[300];  //Puissance Active: toutes les 2s
int16_t tabPva_Triac_2s[300];
int8_t *tab_histo_ouverture[LES_ACTIONS_LENGTH] = {};     // GB04 réservé seulement pour les actions actives
int8_t *tab_histo_2s_ouverture[LES_ACTIONS_LENGTH] = {};  // GB04
int16_t IdxStock2s = 0;
int16_t IdxStockPW = 0;
float PmaxReseau = 36000;  //Puissance Max pour eviter des débordements
bool LissageLong = false;
bool Pva_valide = false;
int OffsetP = 0; //Decalage puissance pour essais

// ########### ajouts station VE ##########
// modif ESP_ARD MC - ajout des variables station VE
unsigned long previousBlinkMillis = 0;// HP EVSE added for blinking leds
unsigned long blinkInterval = 1000;   // HP EVSE added for blinking leds
bool blinkState = false;              // HP EVSE added for blinking leds
bool blinkScreen = false;             // MC pour faire clignoter du texte sur écran
bool blinkEnergieDateH = false;       // MC pour alterner texte Energie et dateheure

#define gpioEnabHC 5                  // MC gpio de la carte ESP32 pour gérer l'activation de la charge sur les périodes HC/HP
#define gpioEnabVE 4                  // MC activation On/Off de la charge par une action suivant la production/consommation
bool enab = digitalRead(gpioEnabVE);
bool ON_target, OFF_target, SMI_target, SOL_target, AUT_target, MAN_target; // HP7 booleans pour les targets oled
int enabIntHC = 0;                    // act. charge sur les périodes HC/HP, 0= Action non créée ou inactive, 1= Action sur HP, 2= Action sur HC
float I_charge;
float fact_Icharge = 0;               // pour gérer un décalage entre I_charge programmé et le I réel envoyé à la voiture VE
char state = 'A';                     //HP EVSE added 'A' and changed to capital letters
int16_t cp_pwm_charging;
int EnergieCharge_Wh = 0;             // cumul en Wh
float EnergieCharge_Wh2 = 0;          // HP1 - cumul en Wh float
unsigned long TempsCharge_ms = 0;     // MC temps cumulé en millisecondes
int maxWhInput = 0;          	        // MC Gérer la charge jusqu'à maxWhInput, si = 0 pas de limite géré //RMS
bool maxWhAtteinte = false;           // MC gérér atteinte de la charge demandé maxWhInput //RMS
float PAbonneReseau = 0.0;            // MC gérér la puissance abonnement sur le réseau de l'utilisateur en watt
bool PuissanceDepassee = false;       // MC gérér le dépassement de puissance par rapport à la PAbonneReseau si définie
uint32_t nb_depassement_soft = 0;     // MC dépassement géré en soft-limit
uint32_t nb_depassement_hard = 0;     // MC dépassement ayant conduit à un arrêt
bool depassement_soft_actif = false;
bool depassement_hard_actif = false;
uint64_t DateHoraireDeFin = 0;        // MC ms depuis epoch pour gérer une date et horaire de fin
unsigned long lastUpdateVe = 0;       // pour mesurer le temps écoulé
int ecran_type = 0;                   // 0=Pas d'écran, 1=SSD1306, 2=SH110x
// MC Mode auto / manuel
int modeAuto = 0;                     // pour gérer le mode Auto/Manuel/Arrêt
float I_charge_manual = 0.0;          // pour gérer le mode manuel et l'intensité de réglage // HP EVSE added decimal point
// MC Gérer la partie para
float I_min_c = 6.0;                  // I charge minimum en A. En principe 6A, 5A permet d'étendre la plage de charge (défaut = 6)
float I_max = 14.0;                   // courant de charge maximum en A ; 10 < I_max < 32 ; selon installation et protections !!
float U_reseau = 235.0;               // Tension efficace réelle du réseau en V
float TensionMaison = 0.0;            // Gérer la tension extraite de Enphase ou mesurée depuis UxIx2 dans la PageAccueil
float P_charge_min = 1300.0;          // Puissance mini (surplus) en W pour le démarrage de la charge ; 1200 < P_charge_min < 1500 (défaut = 1300) // HP EVSE added decimal point
float P_charge_max = -500.0;          // Puissance maxi (soutirée) en W à ne pas dépasser ; -500 < P_charge_max < -300 (défaut = -500) // HP EVSE added decimal point
int t_depassement = 100;              // temps autorisé de dépassement de la puissance P_charge_max (approx. s)
unsigned long t_delay_boucle = 1000;  // délai d'attente entre le traitement de production/consommation ; 0 <= t_delay_boucle < nnnn avec nnnn en ms, (défaut = 1000 = 1s)
float P_seuil_regul = 0.0;            // gérer un seuil auquel la régulation peut se faire, pour laisser de la production par exemple pour charger une batterie
bool demandeNuit = false;             // GB01 charge de nuit demandée par le bouton ou par Home Assistant (/setNuit), valable une plage ou jusqu'au débranchement
bool RelaisChargeOn = false;          // Etat du relais de charge false = Off, true = On pour affichage dans l'écran
float duty1 = 100.0;                  // HP EVSE, moved declaration
unsigned long timer_depassement;      // HP EVSE running timer for t_depassement
unsigned long previousVEMillis = 0;   // HP EVSE moved definition from solar_charger
bool mode_triphase = false;           // MC Ce paramètre devra être géré pour activer le triphasé
// HP8 nouvelle mesure ADC
esp_adc_cal_characteristics_t adc_chars; // HP8 ADC ESP32 Espressif
esp_adc_cal_value_t cal_type;         // HP8 ADC ESP32 Espressif
// HP10 deuxième jeu de seuils
float I_min_c1 = 10.0;                 // HP10 deuxième set I charge minimum en A.
float I_max1 = 16.0;                   // HP10 deuxième set courant de charge maximum en A
float I_charge_manual1 = 12.0;         // HP10 deuxième set I manuel
float I_min_c0 = 6.0;                  // HP10 valeur en mémoire I charge minimum en A.
float I_max0 = 14.0;                   // HP10 valeur en mémoire courant de charge maximum en A
float I_charge_manual0 = 0.0;          // HP10 valeur en mémoire I manuel
int enabIntDeux;                       // HP10 0= Action non créée ou inactive, 1= OFF, 2= ON
bool DejaChangeADeux = false;          // HP10 drapeaux pour eviter écriture constante de I_charge _manual
bool DejaChangeAZero = true;           // HP10 drapeaux pour eviter écriture constante de I_charge _manual
bool Deja_Etat_A = true;               // HP24 flag indication déjà en état A (pour enregistement des charges) true empêche un enregistrement au démarrage
#define gpioEnabDeux 14                // HP10 gpio pour valider le deuxième jeu de paramètres
int modeChargeDefaut = 0;              // MC 0=Auto,1=SemiAuto,2=Manuel
float I_charge_manualDef;              // MC valeur de charge manual sauvegarder
float bandeMorte = 60;                 // MC HP19 passage de la bande morte à 0 pour désactiver, valeur par défaut = 60

#ifdef bridage // ## ajouts JCM pour bridage ##
bool apiBridageFlag       = true;   // valeur "sûre" par défaut avant 1ère lecture API
bool bridageEffectif      = true;   // "état relais" = bridage effectif
#endif // ## fin ajouts JCM pour bridage ##

// ########### fin ajouts station VE ##########

//Tableaux pour Multi-sinus. (optimisation Michy)
uint8_t tabPulseSinusTotal[101] = { 2,
                                    61, 43, 33, 25, 40, 33, 57, 37, 11, 20, 55, 25, 23, 57, 40, 25, 53, 61, 21, 5,
                                    19, 59, 61, 25, 8, 23, 37, 25, 31, 20, 29, 47, 61, 59, 40, 25, 27, 29, 59, 5,
                                    61, 19, 51, 59, 40, 37, 17, 25, 51, 4, 51, 25, 17, 37, 40, 59, 51, 19, 61, 5,
                                    59, 29, 27, 25, 40, 59, 61, 47, 29, 20, 31, 25, 37, 23, 8, 25, 61, 59, 19, 5,
                                    21, 61, 53, 25, 40, 57, 23, 25, 55, 20, 11, 37, 57, 33, 40, 25, 33, 43, 61, 2 };
uint8_t tabPulseSinusOn[101] = { 0,
                                 1, 1, 1, 1, 2, 2, 4, 3, 1, 2, 6, 3, 3, 8, 6, 4, 9, 11, 4, 1,
                                 4, 13, 14, 6, 2, 6, 10, 7, 9, 6, 9, 15, 20, 20, 14, 9, 10, 11, 23, 2,
                                 25, 8, 22, 26, 18, 17, 8, 12, 25, 2, 26, 13, 9, 20, 22, 33, 29, 11, 36, 3,
                                 36, 18, 17, 16, 26, 39, 41, 32, 20, 14, 22, 18, 27, 17, 6, 19, 47, 46, 15, 4,
                                 17, 50, 44, 21, 34, 49, 20, 22, 49, 18, 10, 34, 53, 31, 38, 24, 32, 42, 60, 2 };
//Triac
bool erreurTriac = false;
byte pTriac = 0;  //index table choix Pins pour Gachette Triac & ZC
int8_t pulseTriac = 0, zeroCross = -1;
int8_t PulseT[] = { 0, 4, 22, 21, 12 };
int8_t ZeroT[] = { -1, 5, 23, 22, 14 };

//Parameters for UxI
byte AnalogIn0 = 35;
byte AnalogIn1 = 32;
byte AnalogIn2 = 33;
unsigned int CalibU = 1000;  //Calibration Routeur UxI
unsigned int CalibI = 1000;
byte pUxI = 0;
byte Analog0[] = { 0, 35, 35, 34, 35 };
byte Analog1[] = { 0, 32, 32, 32, 36 };
byte Analog2[] = { 0, 33, 34, 33, 39 };
int value0;
int volt[100];
int amp[100];
float KV = 0.2083;  //Calibration coefficient for the voltage. Value for CalibU=1000 at startup
float KI = 0.0642;  //Calibration coefficient for the current. Value for CalibI=1000 at startup
float kV = 0.2083;  //Calibration coefficient for the voltage. Corrected value
float kI = 0.0642;  //Calibration coefficient for the current. Corrected value
float voltM[100];   //Voltage Mean value
float ampM[100];

//Parameters for JSY-MK-194T module
byte ByteArray[130];
long LesDatas[14];
int Sens_1, Sens_2;
bool RAZ_JSY = false;

//Paramètres pour triphasé
float Tension_M1 = 0, Tension_M2 = 0, Tension_M3 = 0;
float Intensite_M1 = 0, Intensite_M2 = 0, Intensite_M3 = 0;

//Parameters for JSY-MK-333 module triphasé
String MK333_dataBrute = "";

//  ajout PhDV61 compteurs d'énergie quotidienne et totale soutirée et injectée JSY Mk 333
float Energie_Minuit_JSY_Soutiree = 0.0;  // Le contenu sera initialisé au premier appel UxIx3 après Reset
float Energie_Minuit_JSY_Injectee = 0.0;  // Le contenu sera initialisé au premier appel UxIx3 après Reset
float Energie_Jour_JSY_Soutiree = 0.0;    // Le contenu sera initialisé au premier appel UxIx3 après Reset
float Energie_Jour_JSY_Injectee = 0.0;    // Le contenu sera initialisé au premier appel UxIx3 après Reset
double Energie_M_Soutiree_double = 0.0;
double Energie_M_Injectee_double = 0.0;

long Temps_precedent = 0;  // mesure précise du temps entre deux appels au JSY-MK-333
float PW_M1, PW_M2, PW_M3;

//Parameters for Linky
bool LFon = false;
bool EASTvalid = false;
bool EAITvalid = false;
volatile int IdxDataRawLinky = 0;
volatile int IdxBufDecodLinky = 0;
#define LINKY_BUFFER_SIZE	4000
char* pDataRawLinky = nullptr;  //pointeur sur Buffer entrée données Linky (null si jamais utilisé)
float moyPWS = 0;
float moyPWI = 0;
float moyPVAS = 0;
float moyPVAI = 0;
float COSphiS = 1;
float COSphiI = 1;
long TlastEASTvalide = 0;
long TlastEAITvalide = 0;
String LTARF = "";  //Option tarifaire RTE
String STGE = "";   //Status Linky
String STGEt = "";  //Status Tempo uniquement RTE
String NGTF = "";   //Calendrier tarifaire
String RTE_Jour = "NON_DEFINI";
String RTE_Demain = "NON_DEFINI";
long EASF01 = 0;
long EASF02 = 0;
long EASF03 = 0;
long EASF04 = 0;
long EASF05 = 0;
long EASF06 = 0;
long EASF07 = 0;
long EASF08 = 0;
long EASF09 = 0;
long EASF10 = 0;

//Paramètres for Enphase-Envoy-Smetered
String TokenEnphase = "";
String EnphaseUser = "";
String EnphasePwd = "";
String EnphaseSerial = "0";  //Sert égalemnet au Shelly comme numéro de voie
String JsonToken = "";
String Session_id = "";
long LastwhDlvdCum = 0;             //Dernière valeur cumul Wh Soutire.
long LastwhRcvdCum = 0;             //Dernière valeur cumul Wh injecté
float EMI_Wh = 0;                   //Energie entrée Maison Injecté Wh
float EMS_Wh = 0;                   //Energie entrée Maison Soutirée Wh
unsigned long lastTokenUpdate = 0;  //interval de temps depuis dernier Token Enphase //SR19
#define ENPHASE_READING_PERIOD 2000
void Setup_Enphase(bool NewToken = false);  // MC001 pour gérer Load/Save token Source_Enphase pb déclaration avec paramètre optionnel

//Paramètres for SmartGateways
String SG_dataBrute = "";

//Paramètres for HomeWizard
String HW_dataBrute = "";

//Paramètres for Shelly Em
String ShEm_dataBrute = "";
int ShEm_comptage_appels = 0;
float PwMoy2 = 0;  //Moyenne voie secondsaire
float pfMoy2 = 1;  //pf Voie secondaire
String Shelly_Name = "";
String Shelly_Profile = "";

//Paramètres pour puissance via MQTT
String P_MQTT_Brute = "";
float PwMQTT = 0;
float PvaMQTT = 0;
float PfMQTT = 1;

//Paramètres pour RTE
byte TempoRTEon = 0;
int LastHeureRTE = -1;
int LTARFbin = 0;  //Code binaire  des tarifs

//Paramètres pour Source Externe
int8_t RMSextIdx = 0;
bool RMSextIPauto = true;

//Actions
Action LesActions[LES_ACTIONS_LENGTH];  //Liste des actions
volatile int NbActions = 0;
byte ReacCACSI = 1;
unsigned int Fpwm = 500;  // Frequence signaux PWM en Hz



//Internal Timers
unsigned long startMillis;
unsigned long previousWifiMillis;
unsigned long previousHistoryMillis;
unsigned long previousWsMillis;
unsigned long previousWiMillis;
unsigned long LastRMS_Millis;
unsigned long previousTimer2sMillis;
unsigned long previousOverProdMillis;
unsigned long previousLEDsMillis;
unsigned long previousActionMillis;
unsigned long previousTempMillis;
unsigned long previousLoop;
unsigned long previousETX;
unsigned long PeriodeProgMillis = 1000;
uint64_t T_On_seconde = 0;
float previousLoopMin = 1000;
float previousLoopMax = 0;
float previousLoopMoy = 0;
unsigned long previousTimeRMS;
float previousTimeRMSMin = 1000;
float previousTimeRMSMax = 0;
float previousTimeRMSMoy = 0;
unsigned long previousMQTTenvoiMillis;
unsigned long previousMQTTMillis;
unsigned long LastPwMQTTMillis = 0;
unsigned long PeriodeMQTTMillis = 500;
unsigned long LastShowActionMillis = 0;

//Actions et Triac(action 0)
float RetardF[LES_ACTIONS_LENGTH];        //Floating value of retard
float LastErrorPw[LES_ACTIONS_LENGTH];    //Floating value of previous Pw error
float IntegrErrorPw[LES_ACTIONS_LENGTH];  //Integral de l'erreur
float Propor[LES_ACTIONS_LENGTH];         // correction proportionnelle
float DeriveF[LES_ACTIONS_LENGTH];        // Derive erreur filtrée

//Variables in RAM for interruptions
volatile unsigned long lastIT = 0;
volatile int16_t IT10ms = 0;        //Interruption avant deglitch
volatile int16_t IT10ms_in = 0;     //Interruption apres deglitch
volatile int16_t ITmode = 0;        //IT externe Triac ou interne
volatile unsigned short CptIT = 0;  //Compeur IT Triac ou 20ms;
volatile unsigned short StepIT = 1;
volatile bool Phase230V = false;
hw_timer_t *timer = NULL;
hw_timer_t *timer10ms = NULL;

volatile int16_t testPulse = 0;
volatile int16_t testTrame = 0;

volatile int Retard[LES_ACTIONS_LENGTH];
volatile int Actif[LES_ACTIONS_LENGTH];
volatile int PulseOn[LES_ACTIONS_LENGTH];
volatile int PulseTotal[LES_ACTIONS_LENGTH];
volatile int PulseComptage[LES_ACTIONS_LENGTH];
volatile int Gpio[LES_ACTIONS_LENGTH];
volatile int OutOn[LES_ACTIONS_LENGTH];
volatile int OutOff[LES_ACTIONS_LENGTH];



//Port Serie 2 - Remplace Serial2 qui bug
HardwareSerial MySerial(2);
byte pSerial = 0;             //Choix Pin port serie
int8_t RXD2 = -1, TXD2 = -1;  //Port serie
int8_t RX2_[] = { -1, 16, 26, 18, 5, 21, 22 };
int8_t TX2_[] = { -1, 17, 27, 19, 17, 22, 17 };
unsigned int Serial2V = 0;  //Vitesse en bauds




//Température Capteur DS18B20
byte pTemp = 0;
byte pinTemp[] = { 0, 13, 27, 33, 21, 5, 18, 19, 22, 23, 4, 16, 17 };
OneWire oneWire;  //Numero de pin sera affecté  au debut du setup
DallasTemperature ds18b20(&oneWire);
float temperature[4];  // 4 canaux max de températurre
int offsetTemp[4];     //erreur *100
int TemperatureValide[4];
byte canalTempExterne[4];
byte refTempIP[4];
int Nbr_DS18B20 = 0;
String Source_Temp[4];
String nomTemperature[4];
String TopicT[4];
String AllTemp = "";

//MQTT
WiFiClient MqttClient;
PubSubClient clientMQTT(MqttClient);
bool Discovered = false;

//WIFI
int16_t WIFIbug = 0;
int16_t ComSurv = 6;  //Timeout sans Wifi par pas de 30s
#if OPT_SRC_ENPHASE  // GB04 Ne sert qu'à Enphase : créé à la première utilisation
WiFiClientSecure &ClientEnphase() {
  static WiFiClientSecure *client = new WiFiClientSecure;
  return *client;
}
#define clientSecu ClientEnphase()
#endif
String Liste_AP = "";
uint8_t bestBSSID[6];  //Meilleur en dBm adresse MAC

//Ethernet
int16_t EthernetBug = 0;
EMACDriver driver(ETH_PHY_LAN8720, 23, 18, 16);  //

WebServer server(80);  // Simple Web Server on port 80
#if OPT_TERMINAL  // GB02
WebSocketsServer wsTerminal(81); //Websocket pour un Terminal
#endif  // GB02

// === Serveur Telnet ===
WiFiServer telnetServer(23);  //Port Telnet 23
WiFiClient telnetClient;
bool TelnetOn = false;
bool dispPw = false;   //Affiche  Power sur serial et Telnet
bool dispAct = false;  //Affiche  Ouverture Actions sur serial et Telnet
int RetardVx = -1;     // Affiche calcul retard voie X

// Routeurs du réseau
unsigned long RMS_IP[LES_ROUTEURS_MAX];  //RMS_IP[0] = adresse IP de cet ESP32
String RMS_NomEtat[LES_ROUTEURS_MAX];
int8_t RMS_Note[LES_ROUTEURS_MAX];
int8_t RMS_NbCx[LES_ROUTEURS_MAX];
int RMS_Noms_idx = 0;
int RMS_Datas_idx = 0;

//Adressage IP coeur0 et coeur1
byte arrIP[4];


//Multicoeur - Processeur 0 - Collecte données RMS local ou distant
TaskHandle_t Task1;
esp_err_t ESP32_ERROR;
bool PuissanceRecue = false;
int PuissanceValide = 5;

//Gestion Interruption sur pulse interne ou du Triac
//****************************************************
void IRAM_ATTR GestionIT_10ms() {
  CptIT = CptIT + StepIT;
  Phase230V = !Phase230V;
  for (int i = 0; i < NbActions; i++) {
    switch (Actif[i]) {   //valeur en RAM
      case MODE_INACTIF:  //Inactif

        break;
      case MODE_DECOUPE_ONOFF:  //Decoupe Sinus uniquement pour Triac
        if (i == 0) {
          PulseComptage[0] = 0;
          digitalWrite(pulseTriac, LOW);  //Stop Découpe Triac
        }
        break;
      case MODE_PWM:  //PWM ne depend pas IT 10ms

        break;
      case MODE_DEMISINUS:                                                                                           //Demi-Sinus
        PulseComptage[i] = PulseComptage[i] + PulseOn[i];                                                            //Augmente la phase
        if (((Phase230V && PulseTotal[i] == 0) || (!Phase230V && PulseTotal[i] == 1)) && PulseComptage[i] >= 100) {  //Phase differente
          PulseTotal[i] = 0;
          if (Phase230V) PulseTotal[i] = 1;  //Enregistrement de la phase positive ou negative du ON
          digitalWrite(Gpio[i], OutOn[i]);
          PulseComptage[i] = PulseComptage[i] - 100;
        } else {
          digitalWrite(Gpio[i], OutOff[i]);  //Stop
        }

        break;
      default:              // Multi Sinus ou Train de sinus
        if (Gpio[i] > 0) {  //Gpio valide
          if (PulseComptage[i] >= PulseTotal[i]) PulseComptage[i] = 0;
          if (PulseComptage[i] < PulseOn[i]) {
            digitalWrite(Gpio[i], OutOn[i]);
          } else {
            digitalWrite(Gpio[i], OutOff[i]);  //Stop
          }
          PulseComptage[i] = PulseComptage[i] + 1;
          if (PulseComptage[i] >= PulseTotal[i]) {
            PulseComptage[i] = 0;
          }
        }
        break;
    }
  }
}

//Interruptions, Current Zero Crossing from Triac device and Internal Timer
//*************************************************************************
void IRAM_ATTR onTimer10ms() {  //Interruption interne toutes 10ms
  ITmode = ITmode - 1;
  if (ITmode < -5) ITmode = -5;
  if (ITmode < 0) GestionIT_10ms();  //IT non synchrone avec le secteur . Horloge interne
}


// Interruption du Triac Signal Zc, toutes les 10ms si Triac, toutes les 20ms si systeme redressement secteur
void IRAM_ATTR currentNull() {
  IT10ms = IT10ms + 1;

  if ((millis() - lastIT) > 2) {  // to avoid glitch detection during 2ms
    ITmode = ITmode + 3;
    if (ITmode > 5) ITmode = 5;
    IT10ms_in = IT10ms_in + 1;
    lastIT = millis();
    if (ITmode > 0) GestionIT_10ms();  //IT synchrone avec le secteur signal Zc toutes les 10ms
  }
}




// Interruption Timer interne toutes les 100 micro secondes
void IRAM_ATTR onTimer() {               //Interruption every 100 micro second
  if (Actif[0] == MODE_DECOUPE_ONOFF) {  // Découpe Sinus
    PulseComptage[0] = PulseComptage[0] + 1;
    if (PulseComptage[0] > Retard[0] && Retard[0] < 98 && ITmode > 0) {  //100 steps in 10 ms
      digitalWrite(pulseTriac, HIGH);                                    //Activate Triac
    } else {
      digitalWrite(pulseTriac, LOW);  //Stop Triac
    }
  }
}

/*** WPS Configurations ***/                                          //SR19 3.3.6+
esp_wps_config_t wps_config = WPS_CONFIG_INIT_DEFAULT(WPS_TYPE_PBC);  //SR19
bool isGOT_IP = false;                                                //true si IP reçue                                                      //SR19

void wpsStop() {                                                                                //SR19
  esp_err_t err = esp_wifi_wps_disable();                                                       //SR19
  if (err != ESP_OK) {                                                                          //SR19
    TelnetPrintln("WPS Disable Failed: " + String(err, HEX) + "h -> " + esp_err_to_name(err));  //SR19
  }                                                                                             //SR19
}  //SR19

//Gestionnaire évènements WPS/WiFi                                                              //SR19 3.3.6+
void WiFiEvent(WiFiEvent_t event, arduino_event_info_t info) {  //SR19 3.3.6+
  switch (event) {                                              //SR19

    case ARDUINO_EVENT_WIFI_STA_GOT_IP:                                                        //SR19
                                                                                               // password déjà capturé en clair dans WPS_ER_SUCCESS                                       //SR19
      ssid = WiFi.SSID();                                                                      // met à jour le SSID global                                          //SR19
      password = WiFi.psk();                                                                   // met à jour le mot de passe global                               //SR19
      password.trim();                                                                         // supprime espaces et caractères indésirables (dont \n, \r, \t)         //SR19
      TelnetPrintln("WiFi : " + ssid + " connecté via WPS!");                                  //SR19
      TelnetPrintln("Récupération IP de " + hostname + " -> " + (WiFi.localIP().toString()));  //SR19
      TelnetPrintln("Récupération password -> " + password);                                   //SR19
      EcritureEnROM();                                                                         //SR19
      isGOT_IP = true;                                                                         //SR19
      break;                                                                                   //SR19

    case ARDUINO_EVENT_WPS_ER_SUCCESS:                                                  //SR19
      TelnetPrintln("WPS réussi! Stop WPS et connexion vers: " + String(WiFi.SSID()));  //SR19
      wpsStop();                                                                        //Must disable WPS before connecting                                           //SR19
      delay(10);                                                                        //SR19
      //WiFi.begin();     // Connect using credentials from WPS --> H.S. depuis 3.3.6+          //SR19
      esp_wifi_connect();  // la config WPS est déjà chargée dans l'IDF - bibli <esp_wifi.h>     //SR19 3.3.6+
      break;               //SR19

    case ARDUINO_EVENT_WIFI_STA_DISCONNECTED:            //SR19
      TelnetPrintln("Déconnecté. Redémarrage WiFi...");  //SR19
      WiFi.reconnect();                                  //SR19
      delay(10);                                         //SR19
      isGOT_IP = false;                                  //Réinitialiser l'événement si déconnecté                               //SR19
      break;                                             //SR19

    default:  //SR19
      break;  //SR19
  }           //SR19
}

// GB04 Lien vers l'adresse en .local, seulement si elle existe
String LienLocal(const char *avant) {
#if OPT_OTA_IDE
  return avant + ("<a href='http://" + hostname + ".local' >" + hostname + ".local</a>");
#else
  return "";
#endif
}

// SETUP
//*******
void setup() {
  startMillis = millis();
  previousLEDsMillis = startMillis;


  //Ports Série ESP
  Serial.begin(115200);
  delay(500);
  Serial.println();
  StockMessage("Booting Routeur F1ATB");
  Serial.println(Version);

  //Reset Reason
  Serial.println("\n--- ANALSE DU DERNIER BOOT ---");

  print_reset_reason();

  Serial.println("--------------------------------\n");

  //Watchdog initialisation
  esp_task_wdt_deinit();
  // Initialisation de la structure de configuration pour la WDT
  esp_task_wdt_config_t wdt_config = {
    .timeout_ms = WDT_TIMEOUT * 1000,                 // Convertir le temps en millisecondes
    .idle_core_mask = (1 << portNUM_PROCESSORS) - 1,  // Bitmask of all cores, https://github.com/espressif/esp-idf/blob/v5.2.2/examples/system/task_watchdog/main/task_watchdog_example_main.c
    .trigger_panic = true                             // Enable panic to restart ESP32
  };
  // Initialisation de la WDT avec la structure de configuration
  ESP32_ERROR = esp_task_wdt_init(&wdt_config);
  StockMessage("Dernier Reset : " + String(esp_err_to_name(ESP32_ERROR)));
  esp_task_wdt_add(NULL);  //add current thread to WDT watch
  esp_task_wdt_reset();
  delay(1);  //VERY VERY IMPORTANT for Watchdog Reset

  if (!LittleFS.begin(true)) {  // `true` = format si erreur
    Serial.println("Erreur de montage fichiers LittleFS");
    StockMessage("Erreur de montage fichiers LittleFS");  //Permet d'avoir le statut par Telnet plus tard
  } else {
    Serial.println("Système fichiers LittleFS monté");
  }
  delay(1000);

  //Hostname par defaut
  hostname = String(HOSTNAME);
  uint32_t chipId = 0;
  for (int i = 0; i < 17; i = i + 8) {
    chipId |= ((ESP.getEfuseMac() >> (40 - i)) & 0xff) << i;
  }
  hostname += String(chipId);  //Add chip ID to hostname


  for (int i = 0; i < LES_ACTIONS_LENGTH; i++) {
    LesActions[i] = Action(i);  //Creation objets
    PulseOn[i] = 0;             //1/2 sinus
    PulseTotal[i] = 100;
    PulseComptage[i] = 0;
    Retard[i] = 100;
    RetardF[i] = 100.0;
    LastErrorPw[i] = 0;
    IntegrErrorPw[i] = 100.0;
    Propor[i] = 0;
    DeriveF[i] = 0;
    OutOn[i] = 1;
    OutOff[i] = 0;
    Gpio[i] = -1;
  }



  //Tableau Longueur Pulse et Longueur Trame pour Multi-Sinus de 0 à 100%
  float erreur;
  float vrai;
  float target;
  for (int I = 0; I < 101; I++) {
    tabPulseSinusTotal[I] = -1;
    tabPulseSinusOn[I] = -1;
    target = float(I) / 100.0;
    for (int T = 20; T < 101; T++) {
      for (int N = 0; N <= T; N++) {
        if (T % 2 == 1 || N % 2 == 0) {  // Valeurs impaires du total ou pulses pairs pour éviter courant continu
          vrai = float(N) / float(T);
          erreur = abs(vrai - target);
          if (erreur < 0.004) {
            tabPulseSinusTotal[I] = T;
            tabPulseSinusOn[I] = N;
            N = 101;
            T = 101;
          }
        }
      }
    }
  }
  for (int i = 0; i < LES_ROUTEURS_MAX; i++) {
    RMS_IP[i] = 0;  //IP du reseau
    RMS_NomEtat[LES_ROUTEURS_MAX] = "";
    RMS_Note[i] = 0;
    RMS_NbCx[i] = 0;
  }
  init_puissance();
  InitTemperature();

  ReadFichierParametresBorneVE();                        // ESP_ARD MC Chargement des paramètres Borne VE
  ReadFichierParametres();  //On remplace par les paramètres du fichier  qui sera éventuellement crée avec les données en ROM

  LectureConsoMatinJour();

  TelnetPrintln("Chip Model: " + String(ESP.getChipModel()));
  delay(100);
  MessageCommandes();
  LireSerial();
  Ethernet.init(driver);
  if (String(ESP.getChipModel()) == "ESP32-D0WD") {  //certains ESP32U et WT32-ETH01
    TelnetPrintln("\nAncien modèle d'ESP32 que l'on trouve sur les cartes Ethernet WT32-ETH01 (branchez le câble) et certains ESP32U");
    if (Ethernet.begin() != 0) {  //C'est une carte WT-ETH01
      TelnetPrintln("Carte WT32-ETH01 qui Crash en Wifi. On force Ethernet.\n");
      ESP32_Type = 10;  //On force Ethernet
    }
  }
  TelnetPrintln("InitGPIO");
  delay(500);
  LireSerial();
  InitGPIOs();
  TelnetPrintln("ESP32_Type:" + String(ESP32_Type));
  delay(500);
#if OPT_ECRAN_LCD  // GB02
  if ((ESP32_Type >= 4 && ESP32_Type <= 9) || ESP32_Type == 101) Ecran_Init(ESP32_Type);
#endif  // GB02

  IP2String(RMS_IP[0]);
  // Set youRMS_IP[0]c IP address
  IPAddress local_IP(arrIP[3], arrIP[2], arrIP[1], arrIP[0]);
  TelnetPrint("Adresse IP en mémoire : ");
  TelnetPrintln(local_IP.toString());
  // Set your Gateway IP address
  IP2String(Gateway);
  IPAddress gateway(arrIP[3], arrIP[2], arrIP[1], arrIP[0]);
  // Set your masque/subnet IP address
  IP2String(masque);
  IPAddress subnet(arrIP[3], arrIP[2], arrIP[1], arrIP[0]);
  // Set your DNS IP address
  IP2String(dns);
  IPAddress primaryDNS(arrIP[3], arrIP[2], arrIP[1], arrIP[0]);  //optional
  IPAddress secondaryDNS(8, 8, 4, 4);

  TelnetPrintln(hostname);  //optional
  bool bestWifi = false;
  if (ESP32_Type == 10) {  //Ethernet (avant Horloge)
    PrintScroll("Lancement de la liaison Ethernet");
    if (Ethernet.linkStatus() == LinkOFF) {
      //   PrintScroll("Câble Ethernet non connecté.");  //Fonctionne pas sur WT32
    }
    //Ethernet.hostname(hostname);
    if (dhcpOn == 0) {  //Static IP
                        //optional
                        //Adresse IP eventuelles
                        //optional
      Ethernet.begin(local_IP, primaryDNS, gateway, subnet);
      delay(100);
      Ethernet.begin(local_IP, primaryDNS, gateway, subnet);  //On s'y prend 2 fois. Parfois ne reussi pas au premier coup
      delay(100);
      StockMessage("Adresse IP Ethernet fixe : : " + Ethernet.localIP().toString());
      RMS_IP[0] = String2IP(Ethernet.localIP().toString());
    } else {
      TelnetPrintln("Initialisation Ethernet par DHCP:");
      if (Ethernet.begin()) {
        StockMessage("Adresse IP Ethernet assignée par DHCP : " + Ethernet.localIP().toString());
        RMS_IP[0] = String2IP(Ethernet.localIP().toString());
      } else {
        TelnetPrintln("Failed to configure Ethernet using DHCP");
        delay(1);
      }
    }

  } else {  //ESP32 en WIFI
    TelnetPrintln("Lancement du Wifi");
    delay(500);
    //Liste Wifi à faire avant connexion à un AP. Necessaire depuis biblio ESP32 3.0.1
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    WiFi.setSortMethod(WIFI_CONNECT_AP_BY_SIGNAL);
    WiFi.setScanMethod(WIFI_ALL_CHANNEL_SCAN);
    TelnetPrintln("Scan du Wifi");
    delay(500);
    bestWifi = Liste_WIFI();
    TelnetPrint("Version : ");
    TelnetPrintln(Version);
    delay(200);
    LireSerial();
    // Configure WIFI
    // **************

    WiFi.hostname(hostname);
    ap_default_ssid = (const char *)hostname.c_str();
    // Check WiFi connection
    // ... check mode
    if (WiFi.getMode() != WIFI_STA) {
      WiFi.mode(WIFI_STA);
      delay(10);
    }
  }

  LireSerial();
  InitHeure();



  //WIFI
  if (ESP32_Type < 10 || ESP32_Type == 101) {
    if (ModeReseau < 2) {
      TelnetPrintln("ssid:" + ssid);
      TelnetPrintln("password:" + password);
      if (ssid.length() > 0) {
        if (dhcpOn == 0) {  //Static IP
                            //Adresse IP eventuelles
                            //optional
          if (!WiFi.config(local_IP, gateway, subnet, primaryDNS, secondaryDNS)) {
            TelnetPrintln("WIFI STA Failed to configure");
          }
        }
        StockMessage("Wifi Begin : " + ssid);
        WiFi.enableIPv6();  //++  Acces depuis internet !!! voir pour ajout https://randomnerdtutorials.com/esp32-esp8266-web-server-http-authentication/
        if (bestWifi) {
          WiFi.begin(ssid.c_str(), password.c_str(), 0, bestBSSID);  // Connexion forcée au BSSID choisi
        } else {
          WiFi.begin(ssid.c_str(), password.c_str());
        }

        WiFi.setSleep(WifiSleep);
        while (WiFi.status() != WL_CONNECTED && (millis() - startMillis < 20000)) {  // Attente connexion au Wifi
          TelnetPrint(".");
          Gestion_LEDs();
          TelnetPrint(String(WiFi.status()));
          LireSerial();
          delay(300);
        }
        TelnetPrintln("");
      }
    }

    if (WiFi.status() == WL_CONNECTED && ModeReseau < 2) {
      RMS_IP[0] = String2IP(WiFi.localIP().toString());
      StockMessage("Connecté par WiFi, addresse IP : " + WiFi.localIP().toString() + LienLocal(" or "));
    } else {
      /*** WPS SETUP ***/      //SR19
      WiFi.mode(WIFI_AP_STA);  //SR19 3.3.6+
      delay(10);               //SR19

      if (WiFi.scanNetworks() != 0 && WiFi.RSSI(0) > -83) {      //WPS inutile si aucun signal WiFi > -83dBm  //SR19
        WiFi.disconnect(false, true);                            //RAZ config.                     //SR19
        delay(100);                                              //SR19
        TelnetPrintln("Tentative de connexion via WPS...");      //SR19
        WiFi.onEvent(WiFiEvent);                                 //appel évènements WPS/WiFi depuis WiFiEvent(WiFiEvent_t event, arduino_event_info_t info) //SR19
        delay(10);                                               //SR19
        esp_wifi_wps_enable(&wps_config);                        //SR19
        esp_wifi_wps_start(0);                                   //SR19
        startMillis = millis();                                  //SR19
        while (!isGOT_IP && (millis() - startMillis < 20000)) {  //Attente évènement "GOT_IP" pour récupération: ssid, password et IP //SR19
          Gestion_LEDs();                                        //SR19
          delay(300);                                            //SR19
        }                                                        //SR19
        if (WiFi.status() == WL_CONNECTED && ModeReseau < 2) {   //SR19
          RMS_IP[0] = String2IP(WiFi.localIP().toString());      //SR19
          // Go into software AP and STA modes.                         //SR19
          StockMessage("Connecté par WiFi via WPS, IP : " + WiFi.localIP().toString() + LienLocal(" nom d'hôte : ") + " Copiez/collez l'adresse dans votre navigateur. ESP32 en mode AP et STA.");  //SR19
          LireSerial();                                                                                                                                                                                                                          //SR19
          WiFi.softAP(ap_default_ssid, ap_default_psk);                                                                                                                                                                                          //on entre en mode AP pour enregistrer et lancer le RMS  //SR19
        } else {                                                                                                                                                                                                                                 //SR19
          StockMessage("Echec de connexion WiFi via WPS. ESP32 en mode AP et STA.");                                                                                                                                                             //SR19
          // Go into software AP and STA modes.                         //SR19
          LireSerial();                                  //SR19
          WiFi.softAP(ap_default_ssid, ap_default_psk);  //SR19
          infoSerieAP();                                 //SR19
        }                                                //SR19
      } else {
        StockMessage("Pas de connexion WIFI. ESP32 en mode AP et STA.");
        // Go into software AP and STA modes.
        delay(100);
        //WiFi.mode(WIFI_AP_STA);                                       //SR19 3.3.6+
        //delay(10);                                                    //SR19 3.3.6+
        LireSerial();
        WiFi.softAP(ap_default_ssid, ap_default_psk);
        infoSerieAP();
      }
      WiFi.scanDelete();
    }
  }

  if ((ESP32_Type >= 4 && ESP32_Type <= 9) || ESP32_Type == 101) {
#if OPT_ECRAN_LCD  // GB02
    TraceMessages();  //Ecran
#endif  // GB02
    delay(2000);
  }


  // Lancer serveur Telnet
  telnetServer.begin();
  telnetServer.setNoDelay(true);
  TelnetOn = true;  //Evite caractères dans buffer à l'init.
  TelnetPrintln("Serveur Telnet actif sur le port 23");

  LireSerial();
  Init_Server();
#if OPT_TERMINAL  // GB02
  InitWsServer();
#endif  // GB02
  Liste_des_Noms();

  // Modification du programme par le Wifi  - OTA(On The Air)
  //***************************************************
#if OPT_OTA_IDE  // GB04
  ArduinoOTA.setHostname((const char *)hostname.c_str());
  ArduinoOTA.begin();  //Mandatory
#endif  // GB04

  //Adaptation à la Source
  TelnetPrintln("Source : " + Source);
  if (!SourceCompilee()) StockMessage("Source " + Source + " absente de cette version. Aucune mesure de puissance");  // GB02

#if OPT_SRC_UXI  // GB02
  if (Source == "UxI") {
    Setup_UxI();
  }
#endif  // GB02

#if OPT_SRC_ENPHASE  // GB02
  if (Source == "Enphase") {
    Setup_Enphase();
  }
#endif  // GB02


  if (Source == "Pmqtt") {
    GestionMQTT();
  }

  //Port Série si besoin
  if (pSerial > 0) {

#if OPT_SRC_UXIX2  // GB02
    if (Source == "UxIx2") {
      Setup_UxIx2();
    }
#endif  // GB02

    if (Source == "Linky") {
#if OPT_SRC_LINKY  // GB02
      Setup_Linky();
#endif  // GB02
    }
	else
	{
		if(pDataRawLinky)	//si mémoire déjà allouée mais qu'on utilise plus Linky, alors on libère la mémoire.
			free(pDataRawLinky);
	}
  }

  if (Source == "Ext") {
    IndexSource();
  } else {
    Source_data = Source;
  }
  LireSerial();



  LanceLectureRMS(Source == "ShellyPro");  // GB04


  if (pTriac > 0) {
    //Interruptions du Triac et Timer interne
    attachInterrupt(zeroCross, currentNull, RISING);
  }

  //Hardware timer 100uS
  timer = timerBegin(1000000);  //Clock 1MHz
  timerAttachInterrupt(timer, &onTimer);
  timerAlarm(timer, 100, true, 0);  //Interrupt every 100  microsecond

  //Hardware timer 10ms
  timer10ms = timerBegin(1000000);  //Clock 1MHz
  timerAttachInterrupt(timer10ms, &onTimer10ms);
  timerAlarm(timer10ms, 10000, true, 0);  //Interrupt every 10ms


  //Timers
  previousWifiMillis = millis() - 25000;
  previousHistoryMillis = millis() - 280000;
  previousTimer2sMillis = millis();
  previousLoop = millis();
  previousTimeRMS = millis();
  previousMQTTenvoiMillis = millis();
  previousMQTTMillis = millis();
  previousETX = millis();
  previousOverProdMillis = millis();
  LastRMS_Millis = millis();
  previousActionMillis = millis();
  previousTempMillis = millis() - 110000;
  if (Nbr_DS18B20 > 0) LectureTemperature();

  // EVSE initialisation
  setup_solar_charger(); // HP EVSE added to start EVSE
  Init_Bouton_LED();     // GB01 après InitGPIOs() qui règle le gpio 33 en entrée analogique
  #ifdef bridage
  setupBridagePV(); // JCM ajout bridage
  #endif

  esp_task_wdt_reset();
  delay(1);  //VERY VERY IMPORTANT for Watchdog Reset
}  // end of setup

/* **********************
   * ****************** *
   * * Tâches Coeur 0 * *
   * ****************** *
   **********************
*/
bool SourceCompilee() {  // GB02 false si la source choisie n'a pas été compilée (voir Options_compilation.h)
  return String("," SOURCES_ABSENTES).indexOf("," + Source + ",") < 0;
}

// GB04 Réserve l'historique d'une action active ou d'une sonde présente, à la première utilisation.
// Sans place libre, la courbe reste à zéro et la réservation est retentée au tour suivant.
void PrepareHistoriques() {
  static unsigned long essai = 0;
  if (millis() - essai < 1000) return;
  essai = millis();
  for (int i = 0; i < NbActions; i++) {
    if (Actif[i] == MODE_INACTIF) continue;
    if (tab_histo_ouverture[i] == NULL) tab_histo_ouverture[i] = (int8_t *)calloc(600, sizeof(int8_t));
    if (tab_histo_2s_ouverture[i] == NULL) tab_histo_2s_ouverture[i] = (int8_t *)calloc(300, sizeof(int8_t));
  }
  for (int c = 0; c < 4; c++) {
    if (temperature[c] > -50 && tabTemperature_5mn[c] == NULL) tabTemperature_5mn[c] = (int16_t *)calloc(600, sizeof(int16_t));
  }
}

// GB04 Le Shelly Pro utilise environ 2 ko de pile : 6000 octets lui suffisent. Les autres sources gardent la taille d'origine.
void Task_LectureRMS(void *pvParameters);
bool LanceLectureRMS(bool petitePile) {
  return xTaskCreatePinnedToCore(       //Préparation Tâche Multi Coeur
           Task_LectureRMS,             /* Task function. */
           "Task_LectureRMS",           /* name of task. */
           petitePile ? 6000 : 10000,   /* Stack size of task */
           petitePile ? (void *)1 : NULL, /* parameter of the task */
           10,                          /* priority of the task */
           &Task1,                      /* Task handle to keep track of created task */
           0) == pdPASS;                /* pin task to core 0 */
}

void Task_LectureRMS(void *pvParameters) {
  const bool petitePile = pvParameters != NULL;  // GB04

#if OPT_SRC_UXIX3  // GB02
  if (Source == "UxIx3") {
    Setup_JSY333();           // init port série
    delay(100);               // pour s'assurer que l'init du port série est ok coté module
    PeriodeProgMillis = 800;  // la première lecture aura lieu 800ms plus tard
    Requete_JSY333();         // requête initiale au module. La première lecture aura lieu PeriodeProgMillis =1000ms plus tard.
                              // et les données seront déjà toutes dans le buffer de réception
  }
#endif  // GB02
  for (;;) {
    const String Source = ::Source;  // GB04 la source ne change pas au milieu d'un tour
    if (petitePile && Source != "ShellyPro") {  // GB04 source changée dans les Paramètres : la tâche est relancée avec la pile d'origine
      if (LanceLectureRMS(false)) vTaskDelete(NULL);
      delay(1000);  // Pas assez de mémoire : nouvel essai
      continue;
    }
    unsigned long tps = millis();
    float deltaT = float(tps - previousTimeRMS);
    previousTimeRMS = tps;
    previousTimeRMSMin = min(previousTimeRMSMin, deltaT);
    previousTimeRMSMin = previousTimeRMSMin + 0.002;
    previousTimeRMSMax = max(previousTimeRMSMax, deltaT);
    previousTimeRMSMax = previousTimeRMSMax * 0.999;
    previousTimeRMSMoy = deltaT * 0.01 + previousTimeRMSMoy * 0.99;
    previousTimeRMSMin = min(previousTimeRMSMin, previousTimeRMSMoy);
    previousTimeRMSMax = max(previousTimeRMSMax, previousTimeRMSMoy);


    //Recupération des données RMS
    //******************************
    if ((tps - LastRMS_Millis) > PeriodeProgMillis) {  //Attention delicat pour eviter pb overflow
      LastRMS_Millis = tps;
      unsigned long ralenti = long(PuissanceS_M / 10);  // On peut ralentir échange sur Wifi si grosse puissance soutirée en cours
      if (Source == "NotDef") {
        LectureNotDef();
        PeriodeProgMillis = 600;
      }
#if OPT_SRC_UXI  // GB02
      if (Source == "UxI") {
        LectureUxI();
        PeriodeProgMillis = 40;
      }
#endif  // GB02
      if (pSerial > 0) {
#if OPT_SRC_UXIX2  // GB02
        if (Source == "UxIx2") {
          LectureUxIx2();
          PeriodeProgMillis = 400;
        }
#endif  // GB02
#if OPT_SRC_UXIX3  // GB02
        if (Source == "UxIx3") {
          Lecture_JSY333();
          PeriodeProgMillis = 800;
          if (Serial2V == 19200) PeriodeProgMillis = 500;
        }
#endif  // GB02
#if OPT_SRC_LINKY  // GB02
        if (Source == "Linky") {
          LectureLinky();
          PeriodeProgMillis = 2;
        }
#endif  // GB02
      }
#if OPT_SRC_ENPHASE  // GB02
      if (Source == "Enphase") {
        uint32_t nReadingDuration = LectureEnphase();
        if (nReadingDuration > ENPHASE_READING_PERIOD)  // si la lecture de l'Enphase a durée plus de temps que la période de lecture //On s'adapte à la vitesse réponse Envoy-S metered
          PeriodeProgMillis = nReadingDuration + 500;
        else
          PeriodeProgMillis = ENPHASE_READING_PERIOD;
      }
#endif  // GB02
#if OPT_SRC_SMARTG  // GB02
      if (Source == "SmartG") {
        LectureSmartG();
        LastRMS_Millis = millis();
        PeriodeProgMillis = 300 + ralenti;  //On s'adapte à la vitesse réponse SmartGateways
      }
#endif  // GB02
#if OPT_SRC_HOMEW  // GB02
      if (Source == "HomeW") {
        LectureHomeW();
        LastRMS_Millis = millis();
        PeriodeProgMillis = 300 + ralenti;  //On s'adapte à la vitesse réponse HomeWizard
      }
#endif  // GB02
#if OPT_SRC_SHELLYEM  // GB02
      if (Source == "ShellyEm") {
        LectureShellyEm();
        LastRMS_Millis = millis();
        PeriodeProgMillis = 300 + ralenti;  //On adapte la vitesse pour ne pas surchargé Wifi.La gestion overproduction est toujours à 200ms
      }
#endif  // GB02
#if OPT_SRC_SHELLYPRO  // GB02
      if (Source == "ShellyPro") {
        LectureShellyProEm();
        LastRMS_Millis = millis();
        PeriodeProgMillis = 300 + ralenti;  //On adapte  la vitesse pour ne pas surchargé Wifi
      }
#endif  // GB02

#if OPT_SRC_EXT  // GB02
      if (Source == "Ext") {
        CallESP32_Externe();
        LastRMS_Millis = millis();
        PeriodeProgMillis = 800 + ralenti;  //Après pour ne pas surchargé Wifi
      }
#endif  // GB02
#if OPT_SRC_MQTT  // GB02
      if (Source == "Pmqtt") {
        PeriodeProgMillis = 600;
        LastRMS_Millis = millis();
        UpdatePmqtt();
      }
#endif  // GB02
    }
    delay(2);
  }
}


/* **********************
   * ****************** *
   * * Tâches Coeur 1 * *
   * ****************** *
   **********************
*/
void loop() {

  //Estimation charge coeur
  unsigned long tps = millis();
  float deltaT = float(tps - previousLoop);
  previousLoop = tps;
  previousLoopMin = min(previousLoopMin, deltaT);
  previousLoopMin = previousLoopMin + 0.002;
  previousLoopMax = max(previousLoopMax, deltaT);
  previousLoopMax = previousLoopMax * 0.999;
  previousLoopMoy = deltaT * 0.01 + previousLoopMoy * 0.99;
  previousLoopMin = min(previousLoopMin, previousLoopMoy);
  previousLoopMax = max(previousLoopMax, previousLoopMoy);

  //Gestion des serveurs
  //********************
#if OPT_OTA_IDE  // GB04
  ArduinoOTA.handle();
#endif  // GB04
  server.handleClient();
#if OPT_TERMINAL  // GB02
  TerminalLoop();
#endif  // GB02
  LireSerial();
  // Vérifie si un nouveau client Telnet
  if (telnetServer.hasClient()) {
    if (telnetClient && telnetClient.connected()) {
      telnetClient.stop();  // Déconnecter ancien client
    }
    telnetClient = telnetServer.accept();  //.available(); // deprecié
    TelnetPrintln("Nouveau client : " + nomRouteur + " connecté !");
    telnetClient.println("Bienvenue !");
    int j = idxMessage;
    for (int i = 0; i < 10; i++) {
      TelnetPrintln(MessageH[j]);
      j = (j + 1) % 10;
    }
    MessageCommandes();
  }

  //Archivage et envois des mesures périodiquement
  //**********************************************
  //if (EnergieActiveValide) { // HP26 enlève ce test, sauve les données des graphes même mauvaises, continuité du courant de charge

    PrepareHistoriques();  // GB04
    if (tps - previousHistoryMillis > 300000) {  //Historique consommation par pas de 5mn
      previousHistoryMillis += 300000;
      tabPw_Maison_5mn[IdxStockPW] = PuissanceS_M - PuissanceI_M;
      tabPw_Triac_5mn[IdxStockPW] = PuissanceS_T - PuissanceI_T;
      for (int c = 0; c < 4; c++) {
        if (tabTemperature_5mn[c] == NULL) continue;  // GB04
        if (temperature[c] > -50) {
          tabTemperature_5mn[c][IdxStockPW] = int(temperature[c] * 10.0);
        } else {
          tabTemperature_5mn[c][IdxStockPW] = 0;
        }
      }


      for (int i = 0; i < NbActions; i++) {
        if (tab_histo_ouverture[i] == NULL) continue;  // GB04
        if (Actif[i] != MODE_INACTIF) {
          tab_histo_ouverture[i][IdxStockPW] = 100 - Retard[i];
        } else {
          tab_histo_ouverture[i][IdxStockPW] = 0;
        }
      }
      IdxStockPW = (IdxStockPW + 1) % 600;

      //Discovery message pour MQTT (if HA restart)
      Discovered = false;
      //Info Serial et Telnet
      MessageCommandes();
    }


    if (tps - previousTimer2sMillis > 2000) {
      unsigned long dt = tps - previousTimer2sMillis;
      previousTimer2sMillis += 2000;  //Pour caler exactement à 2s
      tabPw_Maison_2s[IdxStock2s] = PuissanceS_M - PuissanceI_M;
      tabPw_Triac_2s[IdxStock2s] = PuissanceS_T - PuissanceI_T;
      tabPva_Maison_2s[IdxStock2s] = (RelaisChargeOn? (int)(I_charge*100): 0); // HP8 mise en place I_charge sur 2eme courbe en A second curve, stockage en 1/100A, vue normale
      //tabPva_Maison_2s[IdxStock2s] = PVAS_M - PVAI_M; // HP2 old line
      tabPva_Triac_2s[IdxStock2s] = PVAS_T - PVAI_T;
      for (int i = 0; i < NbActions; i++) {
        if (tab_histo_2s_ouverture[i] == NULL) continue;  // GB04
        if (Actif[i] != MODE_INACTIF) {
          tab_histo_2s_ouverture[i][IdxStock2s] = 100 - Retard[i];
        } else {
          tab_histo_2s_ouverture[i][IdxStock2s] = 0;
        }
      }

      IdxStock2s = (IdxStock2s + 1) % 300;
      PuisMaxS_T = max(PuisMaxS_T, PuissanceS_T);
      PuisMaxS_M = max(PuisMaxS_M, PuissanceS_M);
      PuisMaxI_T = max(PuisMaxI_T, PuissanceI_T);
      PuisMaxI_M = max(PuisMaxI_M, PuissanceI_M);

      JourHeureChange();
      EnergieQuotidienne();
      H_Ouvre_Equivalent(dt);
    }

    if (tps - previousOverProdMillis >= 200) {
      previousOverProdMillis = tps;
      GestionOverproduction();
    }
  //} // HP26
  LireSerial();
  if (tps - previousMQTTMillis > PeriodeMQTTMillis) {

    previousMQTTMillis = tps;
    GestionMQTT();
  }
  if (tps - previousLEDsMillis >= 50) {
    previousLEDsMillis = tps;
    Gestion_LEDs();
  }

  //Actions forcées et température
  if (tps - previousActionMillis > 60000) {
    previousActionMillis = tps;
    for (int i = 0; i < NbActions; i++) {
      if (LesActions[i].tOnOff > 0) LesActions[i].tOnOff -= 1;
      if (LesActions[i].tOnOff < 0) LesActions[i].tOnOff += 1;
    }
  }
  if (tps - previousTempMillis > 15001) {
    previousTempMillis = tps;

    //Temperature
    LectureTemperature();
    //Rafraichissement des noms et des états des actions externes
    for (int i = 0; i < LES_ROUTEURS_MAX; i++) {
      RMS_Noms_idx = (RMS_Noms_idx + 1) % LES_ROUTEURS_MAX;
      if (RMS_IP[RMS_Noms_idx] > 0) {
        Liste_NomsEtats(RMS_Noms_idx);
        i = LES_ROUTEURS_MAX;
      }
    }
    InfoActionExterne();
  }
  if (LastShowActionMillis != 0) {
    if (millis() - LastShowActionMillis > 6000) {  //Pas prendre tps en retard
      ReadFichierParametres();                     //On remet les coefficint du PID aux valeurs stockés après des essais.
      LastShowActionMillis = 0;
    }
  }
  //Vérification Ethernet, WIFI et de la puissance
  //*********************************************
  if (tps - previousWifiMillis > 30000) {  //Test présence WIFI toutes les 30s et autres
    if (!wifi_connectedIPV6G && WiFi.globalIPv6().toString().length() > 4) {
      StockMessage("IPv6 globale: [" + WiFi.globalIPv6().toString() + "]");
      wifi_connectedIPV6G = true;
    }
    previousWifiMillis = tps;

    JourHeureChange();

    TelnetPrintln("\nDate : " + DATE);
    if (!RelaisChargeOn && ModeReseau == 0 && WiFi.status() == WL_CONNECTED && WiFi.dnsIP(0).toString().indexOf(':') >= 0) {
      IPAddress ipTest;
      // GB02 pas pendant une charge : la recherche DNS bloque la boucle qui surveille la voiture
      if (WiFi.hostByName(ntpServer1, ipTest) != 1) {  // le DNS IPv6 ne résout pas
        WiFi.setDNS(WiFi.gatewayIP(), IPAddress(8, 8, 8, 8));
        StockMessage("DNS IPv6 inopérant : bascule sur un DNS IPv4");
        if (Horloge == 0 && !HeureValide) InitHeure();  // relance la synchro NTP
      }
    }
    if (ESP32_Type < 10 || ESP32_Type == 101) {  //ESP32 en WIFI
      if (WiFi.getMode() == WIFI_STA) {
        if (WiFi.waitForConnectResult(10000) != WL_CONNECTED) {
          StockMessage("WIFI Connection Failed! #" + String(WIFIbug));
          WIFIbug++;
          WiFi.begin(ssid.c_str(), password.c_str());  //WIFI auto restart
        } else {
          WIFIbug = 0;
        }

        PrintScroll("Signal WiFi: " + String(WiFi.RSSI()) + "dBm");
        String msg = "";
        msg = "IPV4 : " + WiFi.localIP().toString();
        if (WiFi.globalIPv6().toString().length() > 4) msg += "  *  IPV6 : " + WiFi.globalIPv6().toString();  // voir selon place dispo sur écran
        PrintScroll(msg);
        if (WIFIbug > 0) PrintScroll("WiFi Bug # :" + String(WIFIbug));
        if (WIFIbug > ComSurv) {  //Timeout sans WIFI =Reset
          TelnetPrintln("Timeout sans WIFI ==> Reset");
          delay(5000);
          ReseT("Timeout sans WIFI ==> Reset");
        }
      }
      if (ModeReseau < 2 && WiFi.getMode() == WIFI_AP_STA) {
        if (millis() > 300000) {  //Ne doit pas rester en WIFI_AP_STA plus de 5mn
          ReseT("TimeOut en mode AP_STA ==> Reset");
        }
        infoSerieAP();
      }

    } else {  //ESP32 Ethernet
      PrintScroll("IP :" + Ethernet.localIP().toString());
      if (Ethernet.linkStatus() == LinkOFF) {

        PrintScroll("Câble Ethernet non connecté.");
        EthernetBug++;
      } else {
        EthernetBug = 0;
      }
      if (EthernetBug > ComSurv) {  // TimeOut sans réseau
        TelnetPrintln("TimeOut sans réseau Ethernet => Reset ");
        delay(5000);
        ReseT("TimeOut sans réseau Ethernet => Reset ");
      }
    }
    //Verification puissance reçue
    String OK = "Non";
    if (PuissanceRecue) {
      OK = "Oui";
      PuissanceValide = 4;
      PuissanceRecue = false;
      esp_task_wdt_reset();
      delay(1);  //VERY VERY IMPORTANT for Watchdog Reset to apply.
    }
    if (PuissanceValide > 0) {
      PuissanceValide = PuissanceValide - 1;
    } else {
      // HP26, pas de reboot sur puissance non reçue si en mode manuel ou charge HC
      if (!SourceCompilee()) {  // GB02 redémarrer en boucle ne servirait à rien
        StockMessage("Source " + Source + " absente de cette version. Choisir une autre source ou recompiler (Options_compilation.h)");
        esp_task_wdt_reset();
        delay(1);
      } else if (modeAuto == 2 || (enabIntHC == 2 && modeAuto == 0 && enab == 0)) {  // HP26 en (mode manuel) ou (charge programmée et Auto et gpio 4 off)
        TelnetPrintln("Puissance non reçue - Pas de reset en manuel");        // HP26 on garde le message sur Telnet
        StockMessage ("Puissance non reçue - Pas de reset en manuel");        // HP26 notification sur écran
        PuissanceValide = 0;                                                  // HP26 on repart pour un seul cycle avant prochain message
        Pva_valide = true;                                                    // HP26 Pour affichage courant de charge
        esp_task_wdt_reset();                                                 // HP26 RAZ watchdog
        delay(1);                                                             // HP26 Nécessaire pour reset du watchdog
      } else {                                                                // HP26 dans les autres modes on fait le reset normal
        TelnetPrintln("Puissance non reçue => Reset ");
        // HP26 delais de 5s bloquant, on n'a plus le contrôle du chargeur pendant ce temps -> enlevé: delay(5000);
        ReseT("Puissance non reçue => Reset ");
      }
    }
    TelnetPrintln("Puissance reçue : " + OK);
    TelnetPrintln("Charge Lecture RMS (coeur 0) en ms - Min : " + String(int(previousTimeRMSMin)) + " Moy : " + String(int(previousTimeRMSMoy)) + "  Max : " + String(int(previousTimeRMSMax)));
    TelnetPrintln("Charge Boucle générale (coeur 1) en ms - Min : " + String(int(previousLoopMin)) + " Moy : " + String(int(previousLoopMoy)) + "  Max : " + String(int(previousLoopMax)));
    TelnetPrintln("Mémoire RAM libre actuellement: " + String(esp_get_free_internal_heap_size()) + " byte");
    TelnetPrintln("Mémoire RAM libre minimum: " + String(esp_get_minimum_free_heap_size()) + " byte");
    float DureeOn = float(T_On_seconde) / 3600.0;
    TelnetPrintln("ESP32 ON depuis : " + String(DureeOn) + " heures");
    //RTE
    if (ModeReseau == 0) {  //Valabe pour Ethernet également
      Call_RTE_data();
      int Ltarf = 0;  //Code binaire Tarif
      if (LTARF.indexOf("PLEINE") >= 0) Ltarf += 1;
      if (LTARF.indexOf("CREUSE") >= 0) Ltarf += 2;
      if (LTARF.indexOf("BLEU") >= 0) Ltarf += 4;
      if (LTARF.indexOf("BLANC") >= 0) Ltarf += 8;
      if (LTARF.indexOf("ROUGE") >= 0) Ltarf += 16;
      LTARFbin = Ltarf;
      if (LTARF != "") PrintScroll(LTARF);
    }
    //Test pulse Zc Triac
    if (ITmode < 0 && pTriac > 0) {
      if (!erreurTriac) {  //Pour ne pas répéter sans cesse
        StockMessage("Erreur : pas de signal ZC sur gpio " + String(ZeroT[pTriac]));
      }
      erreurTriac = true;
    } else {
      erreurTriac = false;
    }
    if (ESP32_Type == 0) StockMessage("! Carte ESP32 non définie !");
    if (pSerial == 0 && (Source == "UxIx2" || Source == "UxIx3" || Source == "Linky")) StockMessage("! Port série non défini !");
  }


  //Ecran
#if OPT_ECRAN_LCD  // GB02
  if ((ESP32_Type >= 4 && ESP32_Type <= 9) || ESP32_Type == 101) Ecran_Loop();
#endif  // GB02
  //Port Série
  LireSerial();
  //Oscilloscope
  handleOscillo();
  delay(1);
  yield();

  // ************
  // Station de charge VE RMS solar_charger ESP_ARD MC
  // ************
  enab = digitalRead(gpioEnabVE);                               // HP EVSE added to get status, read status if pin 4  = status of enab
  bool chargeNuit = GestionNuit(enabIntHC > 0 && digitalRead(gpioEnabHC));  // GB03 plage HC/HP (gpio 5), et demande en HC une fois
  if (enabIntHC > 0) enabIntHC = chargeNuit ? 2 : 1;            // HP EVSE read pin 5 (programmed in actions for HP/HC) // GB03
  unsigned long currentVEMillis = millis();
  if (currentVEMillis - previousBlinkMillis >= blinkInterval) { // HP added for LED blinking
    previousBlinkMillis = currentVEMillis;
    blinkState = !blinkState;
  }
  RelaisChargeOn = digitalRead(PIN5);
  // HP10 gestion du deuxième jeu de paramètre
  if (enabIntDeux > 0) enabIntDeux = digitalRead(gpioEnabDeux) + 1;   // HP10 lit pin 14 si action valide et ajuste enabIntDeux pour deuxième jeu de paramètres
  if (enabIntDeux == 2) { // HP10 action active pour deuxieme jeu de parametres
    if (!DejaChangeADeux) { // HP10 changer les paramètres seulement si ce n'est pas déjà fait
      I_charge_manual0 = I_charge_manual; // HP25 Mémorisation de I_charge_manual pour le retour (HP14 stockait I_charge_manual1), pas sauvegardé en eeprom
      if (I_min_c1 != 0)  I_min_c = I_min_c1; //HP10 change de paramètre si valide
      if (I_max1 != 0) I_max = I_max1; //HP10 change de paramètre si valide
      if (I_charge_manual1 != 0) I_charge_manual = I_charge_manual1; //HP10 change de paramètre si valide
      if (I_charge_manual < I_min_c) I_charge_manual = I_min_c; // HP10 vérifie niveau de I_charge_manual
      DejaChangeADeux = true; // HP10 pour éviter de les changer à nouveau
      DejaChangeAZero = false; // HP10 pour authoriser changement de nouveau sur le premier jeu
      //HP25 mauvaise place // I_charge_manual0 = I_charge_manual; // HP14 met en mémoire la valeur courante de I_charge_manual pour le retour
    }
  } else { // HP10 action non active ou à off, on utilise les parametres originaux
    if (!DejaChangeAZero) { // HP10 changer les paramètres seulement si ce n'est pas déjà fait
      I_charge_manual1 = I_charge_manual; // HP25 Ajout mise en mémoire la valeur courante de I_charge_manual dans I_charge_manual1 pour le prochain changement (pas sauvegardé en eeprom)
      I_min_c = I_min_c0; //HP10 retourne les paramètres gardés en mémoire
      I_max = I_max0; //HP10 retourne les paramètres gardés en mémoire
      I_charge_manual = I_charge_manual0; //HP10 retourne les paramètres gardés en mémoire
      DejaChangeADeux = false; // HP10 pour authoriser changement de nouveau sur le deuxième jeu
      DejaChangeAZero = true; // HP10 pour éviter de les changer à nouveau
    }
  }

  // Read the CP voltage peaks
  findPeakVoltage(); // HP EVSE moved here, out of delayed control loop

  // HP EVSE added processind delay in loop
  // adjustable processing loop delay
  //if (t_delay_boucle > 0) { // HP8 enlevé pour que ça fonctionne même si le delais est mis à 0
    if (currentVEMillis - previousVEMillis >= t_delay_boucle) {
      previousVEMillis = currentVEMillis;
      // Main current control
      if (state == 'B' || state== 'C') current_control_main_loop(); // HP EVSE added condition otherwise PWM present in state A if enab=1
      // Running average for available power
      average_available_power();  // HP EVSE keep in delayed loop
      // Compputes delivered energy
      calc_deliv_energy ();       // HP EVSE keep in delayed loop
      // Display key values
      //display_values();           // HP8 pas necessaire - Telnet envoie aussi sur la liason serie
      telnet_values();            // HP1 - ajout telnet data
    }
  //} HP8 fin de la condition
  // Set the charging state
  setChargingState();       // HP EVSE moved here, out of delayed control loop
  // led status display (charging state)
  display_charging_state(); // HP EVSE moved here, out of delayed control loop
  // led status display (pause state)
  display_pause_state();   // HP EVSE moved here, out of delayed control loop
  Gestion_Bouton_LED();    // GB01

  #ifdef bridage   // JCM option bridage
  pollBridageAPI(); // JCM
  updateEvseAndBridage(); // JCM
  syncRemoteOutputs(); // JCM
  #endif
}
  // Fin du loop core 1

// ************
// *  ACTIONS *
// ************

void GestionOverproduction() {  // chaque 200ms (adaptation 5 fois par seconde)
  float SeuilPw, ErrorPw = 0, Derive = 0;
  float MaxTriacPw;
  float Kp, Ki, Kd;
  float GainCACSI = float(ReacCACSI);
  int LeCanalTemp;
  bool forceOff;
  bool lissage = false;
  int Vout;
  int pos = 0;
  //Puissance est la puissance en entrée de maison. >0 si soutire. <0 si injecte
  //Cas du Triac. Action 0


  float Puissance = float(PuissanceS_M - PuissanceI_M);
  if (NbActions == 0) LissageLong = true;  //Cas d'un capteur seul et actions déporté sur autre ESP
  for (int i = 0; i < NbActions; i++) {
    Actif[i] = LesActions[i].Actif;                                                                                //0=Inactif,1=Decoupe ou On/Off, 2=Multi, 3= Train , 4=PWM, 5=Demi-Sinus
    if (Actif[i] == MODE_MULTISINUS || Actif[i] == MODE_TRAINSINUS || Actif[i] == MODE_DEMISINUS) lissage = true;  //En RAM
    forceOff = false;

    LeCanalTemp = LesActions[i].CanalTempEnCours(HeureCouranteDeci);
    float laTemperature = -120;
    if (LeCanalTemp >= 0) {
      if (TemperatureValide[LeCanalTemp] > 0) {  //La température de ce canal est valide
        laTemperature = temperature[LeCanalTemp];
      } else {
        forceOff = true;
      }
    }
    Action::ParaPeriode P = LesActions[i].ParaEnCours(HeureCouranteDeci, laTemperature, LTARFbin, Retard[i]);  //Type: 0=NO,1=OFF,2=ON,3=PW,4=Triac
    if (forceOff) {
      P.Type = 1;  //  on arrete
    }
    if (Actif[i] != MODE_INACTIF && P.Type > 1) {  // On ne traite plus le NO
      SeuilPw = float(P.Vmin);
      MaxTriacPw = float(P.Vmax);
      if (P.Type == 2) {                  //ON
        RetardF[i] = 100.0 - MaxTriacPw;  //On avec ouverture limitée en forcé prioritaire ou suivant la période
      } else {                            // régulation 3 (PW) ou 4 (Triac)

        //Coef Integral ou réactivité
        Ki = float(LesActions[i].Ki) / 10000.0;
        if (Puissance < SeuilPw && ReacCACSI > 1 && ReacCACSI < 100) Ki = Ki * GainCACSI;  //On boost si besoin l'écart (*2, 4 ou 8)
        if (Actif[i] == MODE_DECOUPE_ONOFF && i > 0) {                                     //Les relais en On/Off
          if (Puissance > MaxTriacPw) { RetardF[i] = 100; }                                //OFF
          if (Puissance < SeuilPw) { RetardF[i] = 0; }                                     //On
        } else {
          ErrorPw = Puissance - SeuilPw;
          //Integration de l'erreur
          IntegrErrorPw[i] += 0.0001;  //On ferme très légèrement si pas de message reçu. Sécurité
          IntegrErrorPw[i] += ErrorPw * Ki;
          IntegrErrorPw[i] = constrain(IntegrErrorPw[i], 0.0, 100.0);  //Ne pas accumuler des valeurs enormes
          if (LesActions[i].PID && ModePara == 1) {
            Kp = float(LesActions[i].Kp) / 1000.0;  //Coef proportionnel
            Kd = float(LesActions[i].Kd) / 1000.0;  //Coef/derivé
            Propor[i] = Kp * ErrorPw;
            if (LesActions[i].Ki == 0 && LesActions[i].Kp > 0) IntegrErrorPw[i] = 50.0;  //Cas particulier avec régulation uniquement de P
            Derive = Kd * (ErrorPw - LastErrorPw[i]);
            DeriveF[i] = 0.2 * Derive + 0.8 * DeriveF[i];            // Filtrage car manque de mesure donne Derive=0
            RetardF[i] = Propor[i] + IntegrErrorPw[i] + DeriveF[i];  //Mode PID
          } else {
            // le Triac ou les relais en sinus
            RetardF[i] = IntegrErrorPw[i];  // Gain de boucle de l'asservissement en mode Integral only
            Propor[i] = 0;
            DeriveF[i] = 0;
          }
          LastErrorPw[i] = ErrorPw;
          if (RetardF[i] < 100 - MaxTriacPw) { RetardF[i] = 100 - MaxTriacPw; }
          if (ITmode < 0 && i == 0) RetardF[i] = 100;  //Triac pas possible sur synchro interne
        }

        RetardF[i] = constrain(RetardF[i], 0.0, 100.0);
      }
    } else {
      RetardF[i] = 100.0;
      IntegrErrorPw[i] = 100.0;
    }
    Retard[i] = round(RetardF[i]);         //Valeure entiere pour piloter le Triac et les relais
    if (RetardVx == i && Actif[i] != 0) {  //Affiche calcul retards port série ou Telnet
      char buffer[50];
      snprintf(buffer, sizeof(buffer), "Ecart= %4.0fW Retard= %3u P= %4.1f I= %4.1f D= %4.1f", ErrorPw, Retard[i], Propor[i], IntegrErrorPw[i], DeriveF[i]);
      TelnetPrintln(String(buffer));
    }
    if (Retard[i] == 100) {  // Force en cas d'arret des IT
      LesActions[i].Arreter();
      PulseOn[i] = 0;  //Stop Triac ou relais
    } else {

      switch (Actif[i]) {         //valeur en RAM du Mode de regulation
        case MODE_DECOUPE_ONOFF:  //Decoupe Sinus pour Triac ou On/Off pour relais
          if (i > 0) LesActions[i].RelaisOn();
          break;
        case MODE_MULTISINUS:  // Multi Sinus
          PulseOn[i] = tabPulseSinusOn[100 - Retard[i]];
          PulseTotal[i] = tabPulseSinusTotal[100 - Retard[i]];
          pos = PulseComptage[i];
          if (pos >= PulseTotal[i]) {
            PulseComptage[i] = 0;
          }
          break;
        case MODE_TRAINSINUS:  // Train de Sinus
          PulseOn[i] = 100 - Retard[i];
          PulseTotal[i] = 99;  //Nombre impair pour éviter courant continu
          if (testTrame > 0) {
            PulseOn[i] = testPulse;     //mode Test mesure de Puissance
            PulseTotal[i] = testTrame;  //
          }
          break;
        case MODE_PWM:  //PWM
          Vout = int(RetardF[i] * 2.55);
          if (OutOn[i] == 1) Vout = 255 - Vout;
          ledcWrite(Gpio[i], Vout);
          break;
        case MODE_DEMISINUS:                         // Demi-Sinus
          PulseOn[i] = 100 - Retard[i];              //Avance de phase
          if (PulseTotal[i] > 1) PulseTotal[i] = 0;  //0 ou 1 pour mémoriser phase230V dernier pulse
          break;
      }
    }
  }
  LissageLong = lissage;
  //Sortie vers port Série ou Telnet
  if (dispPw || dispAct) {
    String dispOut = "";
    if (dispPw) {
      dispOut += "Pw : " + String(PuissanceS_M - PuissanceI_M) + "W";
    }
    if (dispAct) {
      dispOut += " | ";
      for (int i = 0; i < NbActions; i++) {
        if (Actif[i] != MODE_INACTIF) dispOut += String(100 - Retard[i]) + "% | ";
      }
    }
    TelnetPrintln(dispOut);
  }
}

void InitGPIOs() {
  if (ESP32_Type > 0) {
    //En premier pour affecter le GPIO au constructeur OneWire
    enabIntHC = 0;                      // ESP_ARD MC enabIntHC pour gérer les HC de charge
    for (int i = 1; i < NbActions; i++) {
      LesActions[i].InitGpio(Fpwm);
      Gpio[i] = LesActions[i].Gpio;
      OutOn[i] = LesActions[i].OutOn;
      OutOff[i] = LesActions[i].OutOff;
      // ESP_ARD MC gestion de l'action pour gérer les HC
      if (Gpio[i] == gpioEnabHC) {     // enabIntHC pour gérer les heures creuses de charge, on vient vérifier si le gpioEnabHC (gpio 5) est utilisé
        enabIntHC = LesActions[i].Actif; // 0= pas d'action de crée ou c'est Inactif, 1= Action activée, sera mis à jour dans la boucle pour 1 ou 2
      }
      // ESP_ARD MC gestion de l'action pour gérer les HC
      // HP10 pour gestion du deuxième jeu de paramètres
      if (Gpio[i] == gpioEnabDeux) {     // HP10 enab pour gérer le deuxième jeu de paramètres (gpio 14) est utilisé
        enabIntDeux = LesActions[i].Actif; // HP10 0= pas d'action de crée ou c'est Inactif, 1= Action activée, sera mis à jour dans la boucle pour 1 ou 2
      }
      // HP10 fin gestion du deuxième jeu de paramètres
    }
  }
  //Triac init
  if (pTriac > 0) {
    if (ESP32_Type == 2 || ESP32_Type == 3) pTriac = 1;  //Obligatoire carte avec relais)
    if (ESP32_Type == 10) pTriac = 4;                    //Obligatoire carte ETH01)
    pulseTriac = PulseT[pTriac];
    zeroCross = ZeroT[pTriac];
    pinMode(zeroCross, INPUT_PULLUP);
    pinMode(pulseTriac, OUTPUT);
    digitalWrite(pulseTriac, LOW);  //Stop Triac
  } else {
    Actif[0] = MODE_INACTIF;
    LesActions[0].Actif = MODE_INACTIF;
  }
  Gpio[0] = pulseTriac;
  LesActions[0].Gpio = pulseTriac;

  Init_LED_OLED();

  if (pSerial > 0) {
    if (ESP32_Type == 2) pSerial = 2;  //Obligatoire carte 1 relais
    RXD2 = RX2_[pSerial];              //Port serie
    TXD2 = TX2_[pSerial];
  }
  if (((ESP32_Type >= 4 && ESP32_Type <= 9) || ESP32_Type == 101) && clickPresence == 1) pinMode(35, INPUT);  //Motion detector en 35
  if (pTemp > 0) {
    TelnetPrint("Init Temp:");
    TelnetPrintln(String(pinTemp[pTemp]));
    oneWire.begin(pinTemp[pTemp]);
    ds18b20.begin();
    Nbr_DS18B20 = ds18b20.getDeviceCount();
  }
  //Entree Analogique UxI
  if (Source == "UxI" && pUxI == 0) pUxI = 1;
  // HP 17 remplace par entrée fixe pour U et point milieu
  //AnalogIn0 = gpioToAdc1Channel(Analog0[pUxI]); // HP12 change le gpio à canal ADC pour utilisation adc1_get_raw()
  //if (AnalogIn0 == 8) AnalogIn0 = 7; // HP12 gpio par défaut 35
  //adc1_config_channel_atten((adc1_channel_t)AnalogIn0, ADC_ATTEN_DB_11);
  //AnalogIn1 = gpioToAdc1Channel(Analog1[pUxI]); // HP12 change le gpio à canal ADC pour utilisation adc1_get_raw()
  //if (AnalogIn1 == 8) AnalogIn1 = 4; // HP12 gpio par défaut 32
  //adc1_config_channel_atten((adc1_channel_t)AnalogIn1, ADC_ATTEN_DB_11);
  //AnalogIn2 = gpioToAdc1Channel(Analog2[pUxI]); // HP12 change le gpio à canal ADC pour utilisation adc1_get_raw()
  //if (AnalogIn2 == 8) AnalogIn2 = 5; // HP12 gpio par défaut 33
#if OPT_SRC_UXI  // GB02 laisse le gpio 33 libre sans la source UxI
  AnalogIn2 = 5; // HP17 fixe sur pin 33
  adc1_config_channel_atten((adc1_channel_t)AnalogIn2, ADC_ATTEN_DB_11);
#endif  // GB02
}

void infoSerieAP() {
  TelnetPrintln("Access Point Mode : " + hostname);
  TelnetPrint("IP address AP: ");
  TelnetPrintln(WiFi.softAPIP().toString());
  TelnetPrintln("\nPar le port série vous pouvez définir le WIFI à utiliser par l'ESP32 en tapant les 3 commandes ci-dessous en remplaçant xxx par la bonne valeur :");
  TelnetPrintln("ssid:xxx");
  TelnetPrintln("password:xxx");
  TelnetPrintln("restart");
  TelnetPrintln("\nSi vous utilisez la carte ESP32-ETH01, forcez le mode Ethernet en tapant les 2 commandes ci dessous via le port série :");
  TelnetPrintln("ETH01");
  TelnetPrintln("restart\n");
}
// ***********************************
// * Calage Zéro Energie quotidienne * -
// ***********************************

void EnergieQuotidienne() {

  if (HeureValide && Source != "Ext") {

    if (Energie_M_Soutiree < EAS_M_J0 || EAS_M_J0 == 0) {
      EAS_M_J0 = Energie_M_Soutiree;
    }

    EnergieJour_M_Soutiree = Energie_M_Soutiree - EAS_M_J0;  // Energie soutirée totale - valeur soutirée à minuit

    if (Energie_M_Injectee < EAI_M_J0 || EAI_M_J0 == 0) {
      EAI_M_J0 = Energie_M_Injectee;
    }

    EnergieJour_M_Injectee = Energie_M_Injectee - EAI_M_J0;

    if (Energie_T_Soutiree < EAS_T_J0 || EAS_T_J0 == 0) {
      EAS_T_J0 = Energie_T_Soutiree;
    }

    EnergieJour_T_Soutiree = Energie_T_Soutiree - EAS_T_J0;

    if (Energie_T_Injectee < EAI_T_J0 || EAI_T_J0 == 0) {
      EAI_T_J0 = Energie_T_Injectee;
    }

    EnergieJour_T_Injectee = Energie_T_Injectee - EAI_T_J0;
  }
}

void H_Ouvre_Equivalent(unsigned long dt) {
  float Dheure = float(dt) / 3600000.0;
  for (int i = 0; i < NbActions; i++) {
    if (Actif[i] != MODE_INACTIF) {                           //valeur en RAM du Mode de regulation
      if (i == 0 && Actif[i] == MODE_DECOUPE_ONOFF) {         //Decoupe pour Triac
        float teta = 6.28318 * (100.0 - RetardF[i]) / 100.0;  //2*PI integral sin²
        LesActions[i].H_Ouvre += Dheure * (teta - sin(2.0 * teta) / 2.0) / 6.28318;
      } else {
        LesActions[i].H_Ouvre += Dheure * (100 - RetardF[i]) / 100.0;
      }
    }
  }
}

void print_reset_reason() {
  esp_reset_reason_t reason = esp_reset_reason();
  String S = "";
  switch (reason) {
    case ESP_RST_POWERON:
      S = "Power ON";
      break;
    case ESP_RST_SW:
      S = "Software reset";
      break;
    case ESP_RST_PANIC:
      S = "Panic / crash";
      break;
    case ESP_RST_INT_WDT:
      S = "Interrupt Watchdog";
      break;
    case ESP_RST_TASK_WDT:
      S = "Task Watchdog";
      break;
    case ESP_RST_WDT:
      S = "Watchdog";
      break;
    case ESP_RST_DEEPSLEEP:
      S = "Deep Sleep";
      break;
    case ESP_RST_BROWNOUT:
      S = "Brownout";
      break;
    default:
      S = "Autre cause";
      break;
  }
  StockMessage("Dernier reset " + S);
}
