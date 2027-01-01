// ***********************************************************
// * OPTIONS DE COMPILATION                         (GB02)   *
// ***********************************************************
// Mettre 1 pour compiler une fonction, 0 pour la laisser de côté.
// Seul ce qui est à 1 occupe de la place dans la mémoire de l'ESP32.
//
// Après modification : recompiler (Partition Scheme : Custom) puis envoyer le nouveau fichier .bin à la borne.
// Une source absente est masquée dans la page Paramètres.
// Attention : garder à 1 la source réellement utilisée, sinon la borne ne reçoit plus la mesure de puissance.

#ifndef OPTIONS_COMPILATION_H
#define OPTIONS_COMPILATION_H

// ----- Sources de mesure de la puissance -----
#ifndef OPT_TOUT               // OPT_TOUT : version complète, tout est compilé
#define OPT_SRC_SHELLYPRO  1   // Shelly Pro Em
#define OPT_SRC_SHELLYEM   0   // Shelly Em, Em Gen3, 3EM-63 Gen3
#define OPT_SRC_LINKY      0   // Linky (prise TIC)
#define OPT_SRC_ENPHASE    0   // Enphase Envoy
#define OPT_SRC_UXI        0   // Transformateur de tension et sonde de courant
#define OPT_SRC_UXIX2      0   // JSY-MK-194T
#define OPT_SRC_UXIX3      0   // JSY-MK-333 (triphasé)
#define OPT_SRC_SMARTG     0   // SmartGateways
#define OPT_SRC_HOMEW      0   // HomeWizard
#define OPT_SRC_EXT        0   // Un autre ESP32 du routeur F1ATB
#define OPT_SRC_MQTT       0   // Puissance reçue par MQTT (l'envoi des mesures par MQTT reste toujours disponible)

// ----- Écrans -----
#define OPT_ECRAN_LCD      0   // Ecran couleur tactile. Laisser 0 : il utilise le gpio 13, celui du relais de charge
#define OPT_ECRAN_OLED     1   // Petit écran OLED SSD1306, SSD1309 ou SH1106

// ----- Page Terminal de la V18 -----
#define OPT_TERMINAL       1   // Page Paramètres > Terminal (port 81)

// ----- Envoi du programme par le WiFi depuis l'IDE Arduino -----
#define OPT_OTA_IDE        0   // Donne aussi l'adresse en .local. Prend environ 9 ko de RAM. La page web OTA marche toujours, même à 0
#else
#define OPT_SRC_SHELLYPRO  1
#define OPT_SRC_SHELLYEM   1
#define OPT_SRC_LINKY      1
#define OPT_SRC_ENPHASE    1
#define OPT_SRC_UXI        1
#define OPT_SRC_UXIX2      1
#define OPT_SRC_UXIX3      1
#define OPT_SRC_SMARTG     1
#define OPT_SRC_HOMEW      1
#define OPT_SRC_EXT        1
#define OPT_SRC_MQTT       1
#define OPT_ECRAN_LCD      0   // Jamais sur la borne : cet écran utilise le gpio 13, celui du relais de charge
#define OPT_ECRAN_OLED     1
#define OPT_TERMINAL       1
#define OPT_OTA_IDE        0   // Comme ci-dessus : mettre 1 pour l'envoi depuis l'IDE Arduino et l'adresse en .local
#endif

// ***********************************************************
// * Ne rien modifier au-dessous                             *
// ***********************************************************
#if !(OPT_SRC_SHELLYPRO || OPT_SRC_SHELLYEM || OPT_SRC_LINKY || OPT_SRC_ENPHASE || OPT_SRC_UXI || OPT_SRC_UXIX2 || OPT_SRC_UXIX3 || OPT_SRC_SMARTG || OPT_SRC_HOMEW || OPT_SRC_EXT || OPT_SRC_MQTT)
#error "Options_compilation.h : mettre au moins une source de mesure a 1"
#endif

#if OPT_ECRAN_LCD && !defined(OPT_LCD_SANS_BORNE)
#error "Options_compilation.h : l'ecran tactile utilise le gpio 13, qui commande le relais de charge. Laisser OPT_ECRAN_LCD a 0"
#endif

// GB05 Nom du fichier .bin du dépôt fait avec les mêmes options, pour la page de mise à jour. Vide si aucun
#define NB_AUTRES_SOURCES (OPT_SRC_SHELLYEM + OPT_SRC_LINKY + OPT_SRC_ENPHASE + OPT_SRC_UXI + OPT_SRC_UXIX2 + OPT_SRC_UXIX3 + OPT_SRC_SMARTG + OPT_SRC_HOMEW + OPT_SRC_EXT + OPT_SRC_MQTT)
#if OPT_SRC_SHELLYPRO && OPT_ECRAN_OLED && !OPT_ECRAN_LCD && OPT_TERMINAL && !OPT_OTA_IDE && NB_AUTRES_SOURCES == 10
#define OPT_VARIANTE "total"
#elif OPT_SRC_SHELLYPRO && OPT_ECRAN_OLED && !OPT_ECRAN_LCD && OPT_TERMINAL && !OPT_OTA_IDE && NB_AUTRES_SOURCES == 0
#define OPT_VARIANTE "ShellyPro_OLED"
#else
#define OPT_VARIANTE ""
#endif

// Liste des sources absentes, transmise à la page Paramètres
#if OPT_SRC_SHELLYPRO
#define ABS_1 ""
#else
#define ABS_1 "ShellyPro,"
#endif
#if OPT_SRC_SHELLYEM
#define ABS_2 ""
#else
#define ABS_2 "ShellyEm,"
#endif
#if OPT_SRC_LINKY
#define ABS_3 ""
#else
#define ABS_3 "Linky,"
#endif
#if OPT_SRC_ENPHASE
#define ABS_4 ""
#else
#define ABS_4 "Enphase,"
#endif
#if OPT_SRC_UXI
#define ABS_5 ""
#else
#define ABS_5 "UxI,"
#endif
#if OPT_SRC_UXIX2
#define ABS_6 ""
#else
#define ABS_6 "UxIx2,"
#endif
#if OPT_SRC_UXIX3
#define ABS_7 ""
#else
#define ABS_7 "UxIx3,"
#endif
#if OPT_SRC_SMARTG
#define ABS_8 ""
#else
#define ABS_8 "SmartG,"
#endif
#if OPT_SRC_HOMEW
#define ABS_9 ""
#else
#define ABS_9 "HomeW,"
#endif
#if OPT_SRC_EXT
#define ABS_10 ""
#else
#define ABS_10 "Ext,"
#endif
#if OPT_SRC_MQTT
#define ABS_11 ""
#else
#define ABS_11 "Pmqtt,"
#endif
#define SOURCES_ABSENTES ABS_1 ABS_2 ABS_3 ABS_4 ABS_5 ABS_6 ABS_7 ABS_8 ABS_9 ABS_10 ABS_11

#if OPT_ECRAN_LCD
#define CARTES_ABSENTES ""
#else
#define CARTES_ABSENTES "4,5,6,7,8,9,101,"
#endif
#if OPT_ECRAN_OLED
#define LEDS_ABSENTES ""
#else
#define LEDS_ABSENTES "10,11,12,13,"
#endif
#if OPT_TERMINAL
#define TERMINAL_HTML "+\"<div class='Bonglet2 Bterminal'><a href='/Terminal'>Terminal</a></div>\""
#else
#define TERMINAL_HTML ""
#endif

#endif
