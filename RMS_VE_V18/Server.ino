//=======================================
//  ATTENTION : Cette version est MODIFIEE pour fonctionner avec la station de charge solaire PowerCircuits !
//  Version du 20250823 - ESP_ARD MC Ajout réception des données depuis Arduino via i2c et mini page web (server.ino)
//  =======================================
// ***************
// *  WEB SERVER *
// ***************
#include <Arduino.h>
#include <ArduinoJson.h>   // ESP_ARD MC <-- nécessaire pour DynamicJsonDocument
// -------------------------------
bool opened = false;
String ConfImport;
void Init_Server() {
  // Init Web Server on port 80
  server.on("/", handleRoot);
  server.on("/MainJS1", handleMainJS1);
  server.on("/MainJS2", handleMainJS2);
  server.on("/MainJS3", handleMainJS3);
  server.on("/Para", handlePara);
  server.on("/ParaJS1", handleParaJS1);
  server.on("/ParaJS2", handleParaJS2);
  server.on("/ParaCommunJS", handleParaCommunJS);
  server.on("/ParaFixe", handleParaFixe);  //Paramètres fixes en fichier
  server.on("/ParaVar", handleParaVar);    //Paramètres variables
  server.on("/ParaNew", HTTP_POST, handleParaNew);
  server.on("/CleUpdate", handleCleUpdate);
  server.on("/Actions", handleActions);
  server.on("/ActionsJS1", handleActionsJS1);
  server.on("/ActionsJS2", handleActionsJS2);
  server.on("/ActionsJS3", handleActionsJS3);
  server.on("/ActionsJS4", handleActionsJS4);
  server.on("/PinsActionsJS", handlePinsActionsJS);
  server.on("/ShowAction", handleShowAction);
  server.on("/UpdateK", handleUpdateK);
  server.on("/Brute", handleBrute);
  server.on("/BruteJS1", handleBruteJS1);
  server.on("/BruteJS2", handleBruteJS2);
  server.on("/ajax_histo48h", handleAjaxHisto48h);
  server.on("/ajax_histo1an", handleAjaxHisto1an);
  server.on("/ajax_dataRMS", handleAjaxRMS);
  server.on("/ajax_dataESP32", handleAjaxESP32);
  server.on("/ajax_data", handleAjaxData);
  server.on("/ajax_data10mn", handleAjaxData10mn);
  server.on("/ajax_etatActions", handleAjax_etatActions);
  server.on("/ajax_etatActionX", handleAjax_etatActionX);
  server.on("/ForceAction", handleForceAction);
  server.on("/ajax_Temperature", handleAjaxTemperature);
  server.on("/ajax_Noms", handleAjaxNoms);
  server.on("/ajaxRAZhisto", handleajaxRAZhisto);
  server.on("/SetGPIO", handleSetGpio);
#if OPT_TERMINAL  // GB02
  server.on("/Terminal", handleTerminal);
#endif  // GB02
  server.on("/Export", handleExport);
  server.on("/export_file", handleExport_file);
  server.on("/ListeFile", handleListeFile);
  server.on("/restart", handleRestart);
  server.on("/Wifi", handleWifi);
  server.on("/AP_ScanWifi", handleAP_ScanWifi);
  server.on("/AP_SetWifi", handleAP_SetWifi);
  server.on("/Heure", handleHeure);
  server.on("/HourUpdate", handleHourUpdate);
  server.on("/Couleurs", handleCouleurs);
  server.on("/CommunCouleurJS", handleCommunCouleurJS);
  server.on("/CouleursAjax", handleCouleursAjax);
  server.on("/CouleurUpdate", handleCouleurUpdate);
  server.on("/commun.css", handleCommunCSS);
  server.on("/favicon.ico", handleFavicon);
  server.on("/favicon192.ico", handleFavicon192);
  server.on("/manifest.json", handleManifest);
  //===============================
  //Ajout station de charge VE RMS ESP_ARD MC pour gérer la table sur la page d'accueil
  //==============================
  server.on("/data", handleDataVE); // MC pour affichage station de charge VE
  server.on("/setMode", handleSetMode);
  server.on("/setCurrent", handleSetCurrent);
  server.on("/setNuit", handleSetNuit); // GB01
  server.on("/setJ7", handleSetJ7);     // GB01
  server.on("/BorneVE", []() {
    server.send_P(200, "text/html", BorneVEHtml);
  });
  server.on("/getParams", handleGetParams);
  server.on("/saveParams", HTTP_POST, handleSaveParams);
  server.on("/setEnergie", HTTP_GET, handleSetEnergie);
  server.on("/getEnergie", HTTP_GET, handleGetEnergie);
  server.on("/setConfig", HTTP_GET, handleSetConfig);
  //===============================
  //Ajout station de charge VE RMS ESP_ARD MC pour gérer la table sur la page d'accueil
  //==============================
  server.onNotFound(handleNotFound);

  // SERVER OTA

  server.on("/OTA", HTTP_GET, []() {
    lectureCookie(OtaHtml);
  });

  /*handling uploading firmware file */
  server.on(
    "/update", HTTP_POST, []() {
      server.send(200, "text/plain", (Update.hasError()) ? "FAIL" : "OK");
      ReseT((Update.hasError()) ? "Update FAIL" : "Update OK");
    },
    []() {
      HTTPUpload &upload = server.upload();
      if (upload.status == UPLOAD_FILE_START) {
        TelnetPrintln("Update: " + String(upload.filename));
        if (Update.isRunning()) Update.abort();  // GB05 un envoi précédent a été interrompu
        if (!Update.begin(UPDATE_SIZE_UNKNOWN)) {  // start with max available size
          Update.printError(Serial);
        }
      } else if (upload.status == UPLOAD_FILE_WRITE) {
        /* flashing firmware to ESP*/
        if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) {
          Update.printError(Serial);
        }
      } else if (upload.status == UPLOAD_FILE_END) {
        if (Update.end(true)) {  // true to set the size to the current progress
          TelnetPrintln("Update Success: Rebooting..." + String(upload.totalSize));
        } else {
          Update.printError(Serial);
        }
      } else if (upload.status == UPLOAD_FILE_ABORTED) {  // GB05
        Update.abort();
      }
    });

  /*handling uploading file */
  server.on(
    "/import", HTTP_POST, []() {
      server.send(200, "text/plain", "OK");
    },
    []() {
      HTTPUpload &upload = server.upload();

      // La variable pour stocker le nom du fichier (si elle est globale ou statique)
      static String fileName;

      if (upload.status == UPLOAD_FILE_START)  // État de début du téléversement
      {
        // --- C'EST ICI QUE VOUS RÉCUPÉREZ LE NOM DU FICHIER ---
        fileName = upload.filename;

        TelnetPrintln("Début Upload du fichier: " + fileName);
        ConfImport = "";

        // Votre logique existante (ici, pour `opened`)
        if (opened == false) {
          opened = true;
        }
      } else if (upload.status == UPLOAD_FILE_WRITE) {
        for (int i = 0; i < upload.currentSize; i++) {
          ConfImport += String(char(upload.buf[i]));
        }
      } else if (upload.status == UPLOAD_FILE_END) {
        TelnetPrintln("Fin Upload du fichier: " + fileName);
        if (fileName == "parborneve.json") {  // MC Fichier des paramètres de la borne
          int nbOK = 0;
          if (ConfImport.indexOf("BorneVE") != -1) nbOK += 1;
          if (ConfImport.indexOf("VersionStocke") != -1) nbOK += 1;
          if (nbOK == 2) StockFichier(fileName, ConfImport);
        } else if (fileName == "tokenenphase.json") {
          // Vérifie simplement que le token fait 412 caractères
          String token = StringJson("token", ConfImport);
          if (token.length() > 400)
          {
            StockFichier(fileName, ConfImport);
            TelnetPrintln("Token Enphase importé.");
          } else {
            TelnetPrintln("Erreur : longueur du token Enphase invalide (" + String(token.length()) + ")");
          }
        }                                 // MC Fichier des paramètres borne VE et tokenenphase
        if (fileName.indexOf(".json") > 0)
        {
          int nbOK = 0;
          if (ConfImport.indexOf("Version") != -1)
            nbOK += 1;
          if (ConfImport.indexOf("Couleurs") != -1)
            nbOK += 1;
          if (ConfImport.indexOf("Source") != -1)
            nbOK += 1;
          if (ConfImport.indexOf("NbActions") != -1)
            nbOK += 1;
          if (nbOK == 4) ImportParametres(ConfImport);
            //C'est un fichier de paramètres de configuration
        }
        else if (fileName.indexOf("EnergieMinuit.eng") != -1)
          {
            StockFichier(fileName, ConfImport);
            // et relecture,car un reset ou téléchargement OTA entraine une sauvegarde des paramètres et écraserait ce qu'on vient d'écrire ...
            LectureConsoMatinJour(); // PhDV61 pour repartir avec les valeurs maintenant stockées dans "EnergieMinuit.eng"
          }
          else StockFichier(fileName, ConfImport);
      }
    });

  // here the list of headers to be recorded
  const char *headerkeys[] = { "User-Agent", "Cookie" };
  size_t headerkeyssize = sizeof(headerkeys) / sizeof(char *);
  // ask server to track these headers
  server.collectHeaders(headerkeys, headerkeyssize);

  server.begin();
}

void handleRoot() {  // Pages principales

  server.send_P(200, "text/html", MainHtml);
}
void handleWifi() {
  lectureCookie(ConnectAP_Html);
}
void handleMainJS1() {                  // Code Javascript
  String S = "var biSonde=false;\r\n";  // Pour tracer immediatement tableau Mesures
  if (nomSondeFixe != "" && (Source_data == "UxIx2" || ((Source_data == "ShellyEm" || Source_data == "ShellyPro") && EnphaseSerial.toInt() != 3))) {
    S = "var biSonde=true;\r\n";
  }

  server.send(200, "text/javascript", S + MainJS1);  // Javascript code
}
void handleMainJS2() {  // Code Javascript
  CacheEtClose(300);
  server.send_P(200, "text/javascript", MainJS2);  // Javascript code
}
void handleMainJS3() {  // Code Javascript
  CacheEtClose(300);
  server.send_P(200, "text/javascript", MainJS3);  // Javascript code
}
void handleBrute() {  // Page données brutes
  CacheEtClose(300);
  server.send_P(200, "text/html", PageBrute);
}
void handleBruteJS1() {  // Code Javascript
  CacheEtClose(300);
  server.send_P(200, "text/javascript", PageBruteJS1);  // Javascript code
}
void handleBruteJS2() {  // Code Javascript
  CacheEtClose(300);
  server.send_P(200, "text/javascript", PageBruteJS2);  // Javascript code
}
void handleAjaxRMS() {  // Envoi des dernières données  brutes reçues du RMS
  String S = "";
  String RMSExtDataB = "";
  int LastIdx = server.arg(0).toInt();
  if (Source == "Ext") {
    // Use WiFiClient class to create TCP connections
    WiFiClient clientESP_RMS;
    String host = IP2String(RMSextIP);
    if (!clientESP_RMS.connect(host.c_str(), 80, 3000)) {
      delay(500);
      if (!clientESP_RMS.connect(host.c_str(), 80, 3000)) {
        StockMessage("connection to ESP_RMS external failed (call from  handleAjaxRMS)");
        clientESP_RMS.stop();
        delay(100);
        return;
      }
    }
    String url = "/ajax_dataRMS?idx=" + String(LastIdx);
    clientESP_RMS.print(String("GET ") + url + " HTTP/1.1\r\n" + "Host: " + host + "\r\n" + "Connection: close\r\n\r\n");
    unsigned long timeout = millis();
    while (clientESP_RMS.available() == 0) {
      if (millis() - timeout > 5000) {
        StockMessage(">>> clientESP_RMS Timeout !");
        clientESP_RMS.stop();
        return;
      }
    }
    // Lecture des données brutes distantes
    while (clientESP_RMS.available()) {
      RMSExtDataB += clientESP_RMS.readStringUntil('\r');
    }
    S = RMSExtDataB.substring(RMSExtDataB.indexOf("\n\n") + 2);
    clientESP_RMS.stop();
  } else {
    S = DATE + RS + Source_data;
    if (Source_data == "NotDef") {
      S += GS + " ";
    }
    if (Source_data == "UxI") {
      S += RS + String(Tension_M) + RS + String(Intensite_M) + RS + String(PowerFactor_M) + GS;
      int i0 = 0;
      int i1 = 0;
      for (int i = 0; i < 100; i++) {
        i1 = (i + 1) % 100;
        if (voltM[i] <= 0 && voltM[i1] > 0) {
          i0 = i1;  // Point de départ tableau . Phase positive
          i = 100;
        }
      }
      for (int i = 0; i < 100; i++) {
        i1 = (i + i0) % 100;
        S += String(int(10 * voltM[i1])) + RS;  // Voltages*10. Increase dynamic
      }
      S += "0" + GS;
      for (int i = 0; i < 100; i++) {
        i1 = (i + i0) % 100;
        S += String(int(10 * ampM[i1])) + RS;  // Currents*10
      }
      S += "0";
    }
    if (Source_data == "UxIx2") {

      S += GS + String(Tension_M) + RS + String(Intensite_M) + RS + String(PuissanceS_M - PuissanceI_M) + RS + String(PowerFactor_M) + RS + String(Energie_M_Soutiree) + RS + String(Energie_M_Injectee);
      S += RS + String(Tension_T) + RS + String(Intensite_T) + RS + String(PuissanceS_T - PuissanceI_T) + RS + String(PowerFactor_T) + RS + String(Energie_T_Soutiree) + RS + String(Energie_T_Injectee);
      S += RS + String(Frequence);
    }
    if (Source_data == "Linky") {
      S += GS;
      while (LastIdx != IdxDataRawLinky) {
        S += String(pDataRawLinky[LastIdx]);
        LastIdx = (1 + LastIdx) % LINKY_BUFFER_SIZE;
      }
      S += GS + String(IdxDataRawLinky);
    }
    if (Source_data == "Enphase") {
      S += GS + String(Tension_M) + RS + String(Intensite_M) + RS + String(PuissanceS_M - PuissanceI_M) + RS + String(PowerFactor_M) + RS + String(Energie_M_Soutiree) + RS + String(Energie_M_Injectee);
      S += RS + String(PactProd) + RS + String(PactConso_M);
      String SessionId = "Not Received from Enphase";
      if (Session_id != "") {
        SessionId = "Ok Received from Enphase";
      }
      String Token_Enphase = "Not Received from Enphase";
      if (TokenEnphase.length() > 50) {
        Token_Enphase = "Ok Received from Enphase";
      }
      if (EnphaseUser == "") {
        SessionId = "Not Requested";
        Token_Enphase = "Not Requested";
      }
      S += RS + SessionId;

      S += RS + Token_Enphase;
    }
    if (Source_data == "SmartG") {
      S += GS + SG_dataBrute;
    }
    if (Source_data == "HomeW") {
      S += GS + HW_dataBrute;
    }
    if (Source_data == "ShellyEm" || Source_data == "ShellyPro") {
      S += GS + ShEm_dataBrute;
    }
    if (Source_data == "UxIx3") {
      S += GS + MK333_dataBrute;
    }
    if (Source_data == "Pmqtt") {
      S += GS + P_MQTT_Brute;
    }
  }

  server.send(200, "text/html", S);
}
// GB04 Envoi d'une longue réponse par blocs, sans la garder entière en mémoire.
// Le contenu est parcouru deux fois : une fois pour compter sa longueur, une fois pour l'envoyer.
struct EnvoiBlocs {
  bool compte = true;
  bool arrete = false;
  size_t longueur = 0;
  String tampon;
  void Commence(const char *type) {
    compte = false;
    tampon.reserve(1440);
    server.setContentLength(longueur);
    server.send(200, type, "");
  }
  void Ajoute(const String &s) {
    if (compte) {
      longueur += s.length();
      return;
    }
    if (arrete) return;
    if (tampon.length() + s.length() > 1400) Vide();
    tampon += s;
  }
  void Vide() {
    if (tampon.length() == 0 || arrete) return;
    size_t envoye = server.client().write((const uint8_t *)tampon.c_str(), tampon.length());
    if (envoye < tampon.length()) {  // Navigateur parti, ou bloqué 10 s : abandon, pour rendre la main à la boucle qui surveille la charge
      arrete = true;
      server.client().stop();
    }
    tampon.clear();
  }
  void Histo48h() {
    const int debut = IdxStockPW;
    Ajoute(String(PuisMaxS_M) + RS + String(PuisMaxI_M) + RS + String(PuisMaxS_T) + RS + String(PuisMaxI_T) + GS);
    for (int i = 0; i < 600; i++) Ajoute(String(tabPw_Maison_5mn[(debut + i) % 600]) + ",");
    Ajoute(GS);
    for (int i = 0; i < 600; i++) Ajoute(String(tabPw_Triac_5mn[(debut + i) % 600]) + ",");
    Ajoute(GS);
    for (int canal = 0; canal < 4; canal++) {
      const int16_t *tab = tabTemperature_5mn[canal];
      for (int i = 0; i < 600; i++) Ajoute(tab ? String(float(tab[(debut + i) % 600]) * 0.1) + "," : String("0.00,"));
      Ajoute(String(temperature[canal]) + "|");
    }
    for (int a = 0; a < NbActions; a++) {
      if ((LesActions[a].Actif > 0) && (ITmode > 0 || a > 0)) {
        const int8_t *tab = tab_histo_ouverture[a];
        Ajoute(GS);
        for (int i = 0; i < 600; i++) Ajoute(String(tab ? tab[(debut + i) % 600] : 0) + RS);
        Ajoute(LesActions[a].Titre);
      }
    }
  }
};

void handleAjaxHisto48h() {  // Envoi Historique de 50h (600points) toutes les 5mn
  EnvoiBlocs envoi;
  envoi.Histo48h();
  envoi.Commence("text/html");
  envoi.Histo48h();
  envoi.Vide();
}
#if OPT_OTA_IDE  // GB04 sans adresse en .local, la page Brute n'affiche pas la ligne
#define NOM_LOCAL hostname
#else
#define NOM_LOCAL ""
#endif
void handleAjaxESP32() {  // Envoi des dernières infos sur l'ESP32
  IT10ms = 0;
  IT10ms_in = 0;
  String S = "";
  float H = float(T_On_seconde) / 3600.0;
  String coeur0 = String(int(previousTimeRMSMin)) + ", " + String(int(previousTimeRMSMoy)) + ", " + String(int(previousTimeRMSMax));
  String coeur1 = String(int(previousLoopMin)) + ", " + String(int(previousLoopMoy)) + ", " + String(int(previousLoopMax));
  String acces = "";
  String Mac = "";
  String adr = "";
  if (ESP32_Type == 10) {
    acces = " " + RS + " " + RS + " ";
    Mac = Ethernet.macAddress();
    adr = Ethernet.localIP().toString() + US + NOM_LOCAL + US + "" + RS + Ethernet.gatewayIP().toString() + RS + Ethernet.subnetMask().toString();
  } else {
    acces = WiFi.RSSI() + RS + WiFi.BSSIDstr() + RS + WiFi.channel();
    Mac = WiFi.macAddress();
    adr = WiFi.localIP().toString() + US + NOM_LOCAL + US + WiFi.globalIPv6().toString() + RS + WiFi.gatewayIP().toString() + RS + WiFi.subnetMask().toString();
  }
  S += String(H) + RS + String(ESP32_Type) + RS + acces + RS + Mac + RS + ssid + RS + adr;
  S += RS + coeur0 + RS + coeur1 + RS + "inutil" + RS;
  S += String(esp_get_free_internal_heap_size()) + RS + String(esp_get_minimum_free_heap_size()) + RS;
  S += String(heap_caps_get_largest_free_block(MALLOC_CAP_8BIT)) + RS;  // MC003
  delay(15);  // Comptage interruptions
  if (IT10ms_in > 0) {
    S += String(IT10ms_in) + "/" + String(IT10ms);
  } else {
    S += "Pas de Triac";
  }
  if (ITmode > 0) {
    S += RS + "Secteur";
  } else {
    S += RS + "Horloge ESP";
  }
  S += RS + String(Nbr_DS18B20);
  S += RS + AllTemp + GS;
  int j = idxMessage;
  for (int i = 0; i < 10; i++) {
    S += RS + MessageH[j];
    j = (j + 1) % 10;
  }
  S += GS;
  for (int i = 1; i < LES_ROUTEURS_MAX; i++) {
    if (RMS_IP[i] > 0) {
      String nom = "", after;
      SplitS(RMS_NomEtat[i], nom, US, after);
      S += nom + " (" + IP2String(RMS_IP[i]) + ") " + ES + String(RMS_Note[i]) + "/" + String(RMS_NbCx[i]) + RS;
    }
  }

  server.send(200, "text/html", S);
}
void handleAjaxHisto1an() {  // Envoi Historique Energie quotidienne sur 1 an 370 points
  envoyerHistoriqueEnergie(server);  // envoi direct depuis la fonction qui produit les données
}
void handleAjaxData() {  // Données page d'accueil
  String DateLast = "Attente d'une mise à l'heure par internet";
  if (Horloge == 1)
    DateLast = "Attente d'une mise à l'heure par le Linky";
  if (ModeReseau == 0 && WiFi.getMode() != WIFI_STA)
    DateLast = "Sélectionnez un réseau <a href='/Wifi'>Wifi</a>";
  if (Horloge > 1 && Horloge < 5)
    DateLast = "Attente d'une mise à l'heure  <a href='/Heure' >manuellement</a> ";
  if (Horloge == 5)
    DateLast = "Attente d'une mise à l'heure un ESP externe (maître)";
  if (HeureValide) {
    DateLast = DATE;
  }
  String S = LesTemperatures();
  S = "Deb" + RS + DateLast + RS + Source_data + RS + LTARF + RS + STGEt + RS + S + RS  + String(1); // HP26 //String(Pva_valide); //Passage toujours true pour affichage courbe de charge
  S += GS + String(PuissanceS_M) + RS + String(PuissanceI_M) + RS + String(PVAS_M) + RS + String(PVAI_M);
  S += RS + String(EnergieJour_M_Soutiree) + RS + String(EnergieJour_M_Injectee) + RS + String(Energie_M_Soutiree) + RS + String(Energie_M_Injectee);
  S += RS + String(RelaisChargeOn? (int)(I_charge*100): 0) + RS + String((int)(duty1*10)); // HP8 Ajout 2 données dans le groupe 1 - I_charge reste en 1/100A
  if (Source_data == "UxIx2" || ((Source_data == "ShellyEm" || Source_data == "ShellyPro") && EnphaseSerial.toInt() != 3)) {  // UxIx2 ou Shelly monophasé avec 2 sondes
    S += GS + String(PuissanceS_T) + RS + String(PuissanceI_T) + RS + String(PVAS_T) + RS + String(PVAI_T);
    S += RS + String(EnergieJour_T_Soutiree) + RS + String(EnergieJour_T_Injectee) + RS + String(Energie_T_Soutiree) + RS + String(Energie_T_Injectee);
  } else {
    S +=GS +"Fake";
  }
  // --- NOUVEAU GROUPE --- MC gestion du triphasé
	S += GS + FS
    + String(Tension_M) + RS + String(Intensite_M)
    + RS + String(Tension_M1) + RS + String(Intensite_M1)
    + RS + String(Tension_M2) + RS + String(Intensite_M2)
    + RS + String(Tension_M3) + RS + String(Intensite_M3);
	if (Source_data == "UxIx2" || ((Source_data == "ShellyEm" || Source_data == "ShellyPro") && EnphaseSerial.toInt() != 3)) {  // UxIx2 ou Shelly monophasé avec 2 sondes
    S += RS + String(Tension_T) + RS + String(Intensite_T) ;
  }
// --- FIN ---
  S += FS + "Fin\r";

  server.send(200, "text/html", S);
}
void handleAjax_etatActions() {
  int Force = server.arg("Force").toInt();
  int NumAction = server.arg("NumAction").toInt();
  ExtraitCookie();
  if (Force != 0 && NumAction < NbActions && CleAccesRef == CleAcces) {
    if (Force > 0) {
      if (LesActions[NumAction].tOnOff < 0) {
        LesActions[NumAction].tOnOff = 0;
      } else {
        LesActions[NumAction].tOnOff += 30;
      }
    } else {
      if (LesActions[NumAction].tOnOff > 0) {
        LesActions[NumAction].tOnOff = 0;
      } else {
        LesActions[NumAction].tOnOff -= 30;
      }
    }
    LesActions[NumAction].Prioritaire();
  }
  int NbActifs = 0;
  String S = "";
  String On_;
  for (int i = 0; i < NbActions; i++) {
    if ((LesActions[i].Actif > 0) && (ITmode > 0 || i > 0)) {  // Pas de Triac en synchro horloge interne
      S += String(i) + RS + LesActions[i].Titre + RS;
      if (LesActions[i].Actif == 1 && i > 0) {
        if (LesActions[i].On) {
          S += "On" + RS;
        } else {
          S += "Off" + RS;
        }
      } else {
        S += String(100 - Retard[i]) + RS;
      }
      S += String(LesActions[i].tOnOff) + RS;
      S += String(int(LesActions[i].H_Ouvre * 100.0)) + RS;
      S += GS;
      NbActifs++;
    }
  }
  String LesTemp = LesTemperatures();
  S = LesTemp + GS + String(Source_data) + GS + String(RMSextIP) + GS + NbActifs + GS + S;

  server.send(200, "text/html", S);
}
void handleAjax_etatActionX() {
  int NumAction = server.arg("NumAction").toInt();
  byte Actif = 0;
  int Ouvre = 0;
  int Hequiv = 0;
  if (NumAction < NbActions) {
    Actif = LesActions[NumAction].Actif;
    Ouvre = 100 - Retard[NumAction];
    Hequiv = int(100 * LesActions[NumAction].H_Ouvre);
  }
  String S = String(Actif) + GS + String(Ouvre) + GS + String(Hequiv);

  server.send(200, "text/html", S);
}
void handleForceAction() {
  int Force = server.arg("Force").toInt();
  int NumAction = server.arg("NumAction").toInt();
  if (NumAction < NbActions) {
    LesActions[NumAction].tOnOff = Force;
  }

  server.send(200, "text/html", "Force");
}
void handleShowAction() {
  int NumAction = server.arg("NumAction").toInt();

  server.send(200, "text/html", String(round(LastErrorPw[NumAction])) + RS + String(Propor[NumAction]) + RS + String(IntegrErrorPw[NumAction]) + RS + String(DeriveF[NumAction]));
  LastShowActionMillis = millis();
}
void handleUpdateK() {
  int iAct = server.arg("iAct").toInt();
  LesActions[iAct].Kp = server.arg("Kp").toInt();
  LesActions[iAct].Ki = server.arg("Ki").toInt();
  LesActions[iAct].Kd = server.arg("Kd").toInt();

  server.send(200, "text/html", "Ok UpdateK");
}
void handleAjaxTemperature() {
  String LesTemp = LesTemperatures();

  server.send(200, "text/html", GS + LesTemp + RS);
}
void handleRestart() {  // Eventuellement Reseter l'ESP32 à distance

  server.send(200, "text/plain", "OK Reset. Attendez.");
  delay(1000);
  ReseT("Reset Demandé par le Web");
}

void handleAjaxData10mn() {  // Envoi Historique de 10mn (300points)Energie Active Soutiré - Injecté
  String S = "";
  String T = "";
  String Ouverture = "";
  int iS = IdxStock2s;
  for (int i = 0; i < 300; i++) {
    S += String(tabPw_Maison_2s[iS]) + ",";
    S += String(tabPva_Maison_2s[iS]) + ",";
    T += String(tabPw_Triac_2s[iS]) + ",";
    T += String(tabPva_Triac_2s[iS]) + ",";
    iS = (1 + iS) % 300;
  }
  for (int i = 0; i < NbActions; i++) {
    if (LesActions[i].Actif > 0) {
      iS = IdxStock2s;
      Ouverture += GS + String(i) + ES;
      for (int j = 0; j < 300; j++) {
        Ouverture += String(tab_histo_2s_ouverture[i] ? tab_histo_2s_ouverture[i][iS] : 0) + RS;
        iS = (1 + iS) % 300;
      }
    }
  }

  server.send(200, "text/html", Source_data + GS + S + GS + T + Ouverture);
}
void handleAjaxNoms() {
  Liste_NomsEtats(0);  // Les noms de ce routeur
  String S = GS + RMS_NomEtat[0] + "\r";

  server.send(200, "text/html", S);
}

void handleActions() {
  lectureCookie(ActionsHtml);
}
void handleActionsJS1() {
  CacheEtClose(300);
  server.send_P(200, "text/javascript", ActionsJS1);
}
void handleActionsJS2() {
  CacheEtClose(300);
  server.send_P(200, "text/javascript", ActionsJS2);
}
void handleActionsJS3() {
  CacheEtClose(300);
  server.send_P(200, "text/javascript", ActionsJS3);
}
void handleActionsJS4() {
  CacheEtClose(300);
  server.send_P(200, "text/javascript", ActionsJS4);
}



void handlePinsActionsJS() {  // Pins disponibles
  String S = "var Pins=[0,-1];";
  if (ESP32_Type == 1)
    S = "var Pins=[0,4,5,13,14,16,17,21,22,23,25,26,27,-1];";
  if (ESP32_Type == 2 || ESP32_Type == 3)
    S = "var Pins=[0,4,5,13,14,16,17,18,19,21,22,25,26,27,32,33,-1];";
  if (ESP32_Type == 4 || ESP32_Type == 5)
    S = "var Pins=[0,5,18,19,22,23,27,-1];";  //Ecran 2.8
  if (ESP32_Type >= 6 && ESP32_Type <= 8)
    S = "var Pins=[0,5,18,19,21,22,23,-1];";  //Ecran 2.4
  if (ESP32_Type == 9 || ESP32_Type == 101)
    S= "var Pins=[0,4,5,16,17,18,19,21,22,23,-1];"; //Ecran 2.8 capacitif
  if (ESP32_Type == 10)
    S = "var Pins=[0,5,12,14,17,32,33,-1];";

  server.send(200, "text/javascript", S);
}


void handlePara() {
  lectureCookie(ParaHtml);
  Serial.print("Clé accès reçue :" + CleAcces);
  Serial.println("  Attendue :" + CleAccesRef);
  previousTempMillis = millis() - 120000;
}
void handleParaNew() {
  String EtatGpioInitial = String(Fpwm);
  for (int i = 1; i < NbActions; i++) {
    EtatGpioInitial += String(LesActions[i].Gpio) + String(LesActions[i].OutOn) + String(LesActions[i].OutOff);
  }
  DeserializeConfiguration(server.arg("plain"));
  server.send(200, "application/json", "{\"new_config\":\"ok\"}");
  int j = 1;
  for (int i = 1; i < LES_ROUTEURS_MAX; i++) {
    unsigned long ip = RMS_IP[i];
    RMS_IP[i] = 0;
    if (ip > 0 && ModeReseau < 2) {
      RMS_IP[j] = ip;
      j++;
    }
  }
  previousTempMillis = millis() - 60000;
  EcritureEnROM();
  if (Source != "Ext") {
    Source_data = Source;
  }

  LastHeureRTE = -1;
  if ((ESP32_Type >= 4 && ESP32_Type <= 9) || ESP32_Type==101) {
    int R=rotation;
    if (ESP32_Type ==9) R=(R+2)%4;
#if OPT_ECRAN_LCD  // GB02
    lcd->setRotation(R);
    GoPage(NumPage);
#endif  // GB02
  }
  //Test si modifs sur GPIOs
  String EtatGpioFinal = String(Fpwm);
  for (int i = 1; i < NbActions; i++) {
    EtatGpioFinal += String(LesActions[i].Gpio) + String(LesActions[i].OutOn) + String(LesActions[i].OutOff);
  }
  if (EtatGpioFinal != EtatGpioInitial) InitGPIOs();
  // Recherche des Noms (routeurs, températures,actions) des RMS partenaires
  IndexSource();
  Liste_des_Noms();
  // HP9 mise à jour de enabIntHC // HP10 ajout mise à jour de enabIntDeux
  enabIntHC = 0;
  enabIntDeux = 0;
  for (int i = 1; i < NbActions; i++) {
    if (LesActions[i].Gpio == gpioEnabHC) enabIntHC = LesActions[i].Actif; // Il y a une action avec le gpio defini -> 1 (pour passer à 2, il y a vérification de l'état du gpio)
    if (LesActions[i].Gpio == gpioEnabDeux) enabIntDeux = LesActions[i].Actif; // Il y a une action avec le gpio defini -> 1 (pour passer à 2, il y a vérification de l'état du gpio)
  }
  // HP9 fin mise à jour de enabIntHC // HP10 et enabIntDeux
}

void handleCleUpdate() {
  lectureCookie("");

  server.send(200, "text/plain", "OKcle");
}
void handleParaJS1() {
  CacheEtClose(300);
  server.send_P(200, "text/javascript", ParaJS1);
}
void handleParaJS2() {
  CacheEtClose(300);
  server.send_P(200, "text/javascript", ParaJS2);
}
void handleParaCommunJS() {
  CacheEtClose(300);
  server.send_P(200, "text/javascript", ParaCommunJS);
}
void handleParaFixe() {  //Paramètres stockés en fichier
  File file = LittleFS.open("/parametres.json", "r");
  server.send(200, "application/json", file.readString());
  file.close();
}
void handleajaxRAZhisto() {
  RAZ_Histo_Conso();
  for (int i = 0; i < 600; i++) {
    tabPw_Maison_5mn[i] = 0;  // Puissance Active:Soutiré-Injecté toutes les 5mn
    tabPw_Triac_5mn[i] = 0;
    for (int j = 0; j < 4; j++) {
      if (tabTemperature_5mn[j]) tabTemperature_5mn[j][i] = 0;  // GB04
    }
    for (int j = 0; j < LES_ACTIONS_LENGTH; j++) {
      if (tab_histo_ouverture[j]) tab_histo_ouverture[j][i] = 0;
    }
  }
  for (int i = 0; i < 300; i++) {
    tabPw_Maison_2s[i] = 0;   // Puissance Active: toutes les 2s
    tabPw_Triac_2s[i] = 0;    // Puissance Triac: toutes les 2s
    tabPva_Maison_2s[i] = 0;  // Puissance Active: toutes les 2s
    tabPva_Triac_2s[i] = 0;
    for (int j = 0; j < LES_ACTIONS_LENGTH; j++) {
      if (tab_histo_2s_ouverture[j]) tab_histo_2s_ouverture[j][i] = 0;
    }
  }
  RAZ_JSY = true;

  server.send(200, "text/html", "OK");
}
void handleParaVar() {
  String localIP = WiFi.localIP().toString();
  if (ESP32_Type == 10)
    localIP = Ethernet.localIP().toString();
  JsonDocument conf;
  conf["Source_data"] = Source_data;
  conf["localIP"] = localIP;    //Ip explicit x.x.x.x
  conf["IP_Fixe"] = RMS_IP[0];  //Derniere IP connu si DHCP
  conf["LTARF"] = LTARF;        //Tarif
  conf["LTARFbin"] = LTARFbin;
  for (int c = 0; c < 4; c++) {
    conf["temperature"][c] = temperature[c];
  }
  int j = 0;
  for (int i = 0; i < LES_ROUTEURS_MAX; i++) {
    if (RMS_IP[i] > 0 && RMS_NomEtat[i] != "") {
      conf["IP_RMS"][j] = IP2String(RMS_IP[i]);
      conf["RMS_NomEtat"][j] = urlEncode(RMS_NomEtat[i]);  //Les caractères US etc ne passent pas dans le JSON
      j++;
    }
  }
  String Json;
  serializeJson(conf, Json);
  server.send(200, "application/json", Json);
}
void handleSetGpio() {
  int gpio = server.arg("gpio").toInt();
  int out = server.arg("out").toInt();
  String S = "Refut : gpio =" + String(gpio) + " out =" + String(out);
  if (gpio >= 0 && gpio <= 33 && out >= 0 && out <= 1) {
    pinMode(gpio, OUTPUT);
    digitalWrite(gpio, out);
    S = "OK : gpio =" + String(gpio) + " out =" + String(out);
  }

  server.send(200, "text/html", S);
}
#if OPT_TERMINAL  // GB02
void handleTerminal() {
  lectureCookie(TerminalHtml);
}
#endif  // GB02
void handleExport() {
  lectureCookie(ExportHtml);
}
void handleExport_file() {
  String S = "";
  String Fichier = server.arg("Fichier");
  if (server.arg("Delete") == "OK") {
    LittleFS.remove("/" + Fichier);
  } else {
    File file = LittleFS.open("/" + Fichier, "r");
    while (file.available()) {
      char c = file.read();
      S += String(c);
    }
    file.close();

    server.sendHeader("Content-Type", "application/octet-stream");
    server.sendHeader("Content-Disposition", "attachment; filename=\"" + server.arg("download") + "\"");
  }

  server.send(200, "application/json", S);
}
void handleListeFile() {
  String S = "";
  File root = LittleFS.open("/");
  File file = root.openNextFile();
  while (file) {
    S += file.name() + RS + String(file.size()) + GS;
    file = root.openNextFile();
  }
  S += FS + String(LittleFS.totalBytes());  // Espace total
  S += FS + String(LittleFS.usedBytes());   // Espace utilisé

  server.send(200, "text/javascript", S);
}
void handleAP_ScanWifi() {
  server.send(200, "text/html", Liste_AP);
}
bool Liste_WIFI() {  // Doit être fait avant toute connection WIFI depuis biblio ESP32 3.0.1
  int bestNetworkDb = -1000;
  bool bestFound = false;
  WIFIbug = 0;
  esp_task_wdt_reset();
  delay(1);
  int n = 0;
  WiFi.disconnect();
  delay(100);
  TelnetPrintln("Scan start");
  // WiFi.scanNetworks will return the number of networks found.
  n = WiFi.scanNetworks();
  TelnetPrintln("Scan done");
  Liste_AP = "";
  if (n == 0) {
    TelnetPrintln("Pas de réseau Wifi trouvé");
  } else {
    TelnetPrint(String(n));
    TelnetPrintln(" réseaux trouvés");
    TelnetPrintln("Nr | SSID         | RSSI | MAC | Channel");
    for (int i = 0; i < n; ++i) {
      // Print SSID and RSSI for each network found
      TelnetPrint(String(i + 1));
      TelnetPrint(" | ");
      TelnetPrint(String(WiFi.SSID(i)));
      TelnetPrint(" | ");
      TelnetPrint(String(WiFi.RSSI(i)));
      TelnetPrint(" | ");
      TelnetPrint(WiFi.BSSIDstr(i));
      TelnetPrint(" | ");
      TelnetPrintln(String(WiFi.channel(i)));
      Liste_AP += WiFi.SSID(i).c_str() + RS + String(WiFi.RSSI(i)) + RS + WiFi.BSSIDstr(i) + RS + String(WiFi.channel(i)) + GS;
      if (WiFi.SSID(i) == ssid) {
        if (WiFi.RSSI(i) > bestNetworkDb) {
          bestNetworkDb = WiFi.RSSI(i);
          memcpy(bestBSSID, WiFi.BSSID(i), 6);
          bestFound = true;
        }
      }
    }
  }
  WiFi.scanDelete();
  return bestFound;
}

void handleAP_SetWifi() {
  esp_task_wdt_reset();
  delay(1);
  TelnetPrintln("Set Wifi");
  String NewSsid = server.arg("ssid");
  NewSsid.trim();
  String NewPassword = server.arg("passe");
  NewPassword.trim();
  TelnetPrintln(NewSsid);
  TelnetPrintln(NewPassword);
  ssid = NewSsid;
  password = NewPassword;
  ModeReseau = 0;
  EcritureEnROM();
  StockMessage("Wifi Begin : " + ssid);
  WiFi.begin(ssid.c_str(), password.c_str());
  unsigned long newstartMillis = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - newstartMillis < 20000)) {  // Attente connexion au Wifi
    Serial.write('!');
    Gestion_LEDs();
    TelnetPrint(String(WiFi.status()));
    delay(300);
  }
  TelnetPrintln("");
  String S = "";
  if (WiFi.status() == WL_CONNECTED) {
    TelnetPrint("IP address: ");
    String IP = WiFi.localIP().toString();
    TelnetPrintln(IP);
    S = "Ok" + RS;
    S += "ESP 32 connecté avec succès au wifi : " + ssid + " avec l'adresse IP : " + IP;
    S += "<br><br> Connectez vous au wifi : " + ssid;
    S += "<br><br> Cliquez sur l'adresse : <a href='http://" + IP + "' >http://" + IP + "</a>";
    dhcpOn = 1;
    ModeReseau = 0;  // A priori
    EcritureEnROM();
  } else {
    S = "No" + RS + "ESP32 non connecté à :" + ssid + "<br>";
  }

  server.send(200, "text/html", S);
  delay(1000);
  ReseT("Reset suite au changement de WiFi");
}

void handleHeure() {
  lectureCookie(HeureHtml);
}
void handleHourUpdate() {
  String New_H = server.arg("New_H");
  String New_J = server.arg("New_J");
  Horloge = server.arg("Horloge").toInt();
  if (Horloge == 0) {
    idxFuseau = server.arg("idxFuseau").toInt();
    ntpServer = server.arg("ntpServer");
  }
  MiseAheure(New_H, New_J);
  EcritureEnROM();
  server.send(200, "text/plain", "OKheure");
}

void handleCouleurs() {
  lectureCookie(CouleursHtml);
}
void handleCommunCouleurJS() {  // Code Javascript
  CacheEtClose(300);
  server.send_P(200, "text/javascript", CommunCouleurJS);  // Javascript code
}
void handleCouleursAjax() {

  server.send(200, "text/javascript", Couleurs);  // tableau des couleurs
}
void handleCouleurUpdate() {
  Couleurs = server.arg("couleurs");
  if (Couleurs.length()==0) Couleurs=String(CouleurDefaut);
  EcritureEnROM();

  server.send(200, "text/plain", "OK couleurs");
#if OPT_ECRAN_LCD  // GB02
  if ((ESP32_Type >= 4 && ESP32_Type <= 9)||ESP32_Type==101) SetCouleurs();
#endif  // GB02
}
void handleCommunCSS() {
  CacheEtClose(60);
  String S = "* {box-sizing: border-box;}\n";
  S += "body {font-size:150%;text-align:center;width:100%;max-width:1000px;margin:auto;padding:10px;background:linear-gradient(";
  if (Couleurs == "") {
    S += "#000033,#77b5fe,#000033";
  } else {
    S += "#" + Couleurs.substring(12, 18) + ",#" + Couleurs.substring(6, 12) + ",#" + Couleurs.substring(12, 18);
  }
  S += ");background-attachment:fixed;color:";
  if (Couleurs == "") {
    S += "#ffffff";
  } else {
    S += "#" + Couleurs.substring(0, 6);
  }
  S += ";}\n";
  server.send(200, "text/css", S + CommunCSS);
}

void handleFavicon() {
  server.send_P(200, "image/svg+xml", Favicon);
}
void handleFavicon192() {
  server.send_P(200, "image/svg+xml", Favicon192);
}
void handleManifest() {
  server.send_P(200, "application/json", Manifest);
}
void handleNotFound() {  // Page Web pas trouvé
  String message = "Fichier non trouvé\n\n";
  message += "URI: ";
  message += server.uri();
  message += "\nMethod: ";
  message += (server.method() == HTTP_GET) ? "GET" : "POST";
  message += "\nArguments: ";
  message += server.args();
  message += "\n";
  for (uint8_t i = 0; i < server.args(); i++) {
    message += " " + server.argName(i) + ": " + server.arg(i) + "\n";
  }

  server.send(404, "text/plain", message);
}

void CacheEtClose(int16_t seconde) {
  server.sendHeader("Cache-Control", "max-age=" + String(seconde));
}
void lectureCookie(String S) {
  ExtraitCookie();
  if (S != "") {

    if (CleAccesRef == CleAcces) {
      server.send(200, "text/html", S);
    } else {
      server.send(200, "text/html", ParaCleHtml);  // Demande clé d'acces / mot de passe
    }
  }
}

void ExtraitCookie() {
  CleAcces = "";
  if (server.hasHeader("Cookie")) {
    String cookie = server.header("Cookie");
    cookie.trim();
    int p = cookie.indexOf("CleAcces=");
    if (p >= 0) {
      CleAcces = cookie.substring(p + 9);
      CleAcces = urlDecode(CleAcces);
    }
    CleAcces.trim();
  }
}

// class pour découper au format chunked attendu par navigateur
class ChunkedWriter : public Print {
  public:
    ChunkedWriter(WiFiClient& client) : _client(client), _pos(0) {}

    size_t write(uint8_t c) override {  // receptionne les octets un par un
      _buffer[_pos++] = c;
      if (_pos == 512) flushChunk(); // Envoie un chunk dès que le buffer est plein
      return 1;
    }

    size_t write(const uint8_t* buffer, size_t size) override {
      for (size_t i = 0; i < size; i++) write(buffer[i]);
      return size;
    }

    void finalise() {
      flushChunk(); // Envoie le reste du buffer
      _client.print("0\r\n\r\n"); // Marqueur de fin HTTP
    }

  private:
    void flushChunk() {
      if (_pos == 0) return;
      _client.print(_pos, HEX);
      _client.print("\r\n");
      _client.write(_buffer, _pos);
      _client.print("\r\n");
      _pos = 0;
    }

    WiFiClient& _client;
    uint8_t _buffer[512]; // Buffer de 512 octets (bon compromis RAM/Vitesse)
    size_t _pos;
};

void envoyerHistoriqueEnergie(WebServer &serverRef) {
  JsonDocument doc;

  // //Vue par jour/mois Soutiré et Injecté (LittleFS)
  int M0 = DateAMJ.substring(4, 6).toInt();
  int an0 = DateAMJ.substring(0, 4).toInt();
  String ligne;
  ligne.reserve(64);

  for (int M = -2; M <= 0; M++) {
    int M1 = M0 + M;
    int an1 = an0;
    if (M1 < 1) { M1 += 12; an1--; }

    char fileName[32];
    snprintf(fileName, sizeof(fileName), "/Mois_Wh_%04d%02d.csv", an1, M1);

    if (LittleFS.exists(fileName)) {
      File file = LittleFS.open(fileName, "r");
      while (file.available()) {
        ligne = file.readStringUntil('\n');
        ligne.trim();
        if (ligne.length() > 10 && ligne.indexOf("Date,") == -1) {
          doc["EnergieJour"].add(ligne);
        }
      }
      file.close();
    }
  }

  if (doc["EnergieJour"].isNull()) doc["EnergieJour"] = "";

  serverRef.setContentLength(CONTENT_LENGTH_UNKNOWN);
  serverRef.sendHeader("Transfer-Encoding", "chunked");
  serverRef.send(200, "application/json", "");

  NetworkClient client = serverRef.client();
  ChunkedWriter writer(client);

  // Sérialisation directe
  serializeJson(doc, writer);

  //envoie le marqueur "0"
  writer.finalise();
}
// ESP_ARD MC adaptation pour affichage infos VE
void handleDataVE() {     // Vers la page Html Main pour affichage des données
  float iCharge = RelaisChargeOn ? I_charge : 0.0;
  String json = "{";
  //json += "\"I_charge\":" + String(I_charge, 2) + ",";
  json += "\"I_charge\":" + String(iCharge, 2) + ",";
  json += "\"state\":\"" + String(state) + "\",";
  //json += "\"cp_pwm_charging\":" + String(cp_pwm_charging) + ",";
  json += "\"cp_pwm_charging\":" + String(duty1) + ",";         // MC affichage du pwm
  json += "\"PuissanceI_M\":" + String(PuissanceI_M) + ",";
  json += "\"PuissanceS_M\":" + String(PuissanceS_M) + ",";
  json += "\"EnergieCharge_Wh\":" + String(EnergieCharge_Wh) + ",";
  json += "\"mode\":" + String(modeAuto) + ",";
  json += "\"maxWhInput\":" + String(maxWhInput) + ",";
  json += "\"DateHoraireDeFin\":" + String(DateHoraireDeFin) + ",";
  json += "\"P_seuil_regul\":" + String(P_seuil_regul) + ",";
  //json += "\"enabIntHC\":" + String(enabIntHC + (enabIntHC == 0 ? 0 : digitalRead(gpioEnabHC))) + ",";
  json += "\"enabIntHC\":" + String(enabIntHC) + ","; // HP7 - passage de la valeur correcte de enabIntHC
  json += "\"I_min_c\":" + String(I_min_c, 1) + ",";
  json += "\"I_max\":" + String(I_max, 1) + ",";
  json += "\"I_charge_manual\":" + String(I_charge_manual, 1) + ",";
  json += "\"fact_Icharge\":" + String(fact_Icharge, 2) + ",";
  json += "\"TempsCharge_ms\":" + String(TempsCharge_ms) + ",";
  json += "\"enab\":" + String(enab) + ",";
  json += "\"U_reseau\":" + String(U_reseau, 0) + ",";
  json += JsonJ7() + ","; // GB01
  json += "\"variante\":\"" OPT_VARIANTE "\",";  // GB05 fichier du dépôt qui correspond aux options compilées
  json += "\"nb_depassement_soft\":" + String(nb_depassement_soft) + ",";
  json += "\"nb_depassement_hard\":" + String(nb_depassement_hard) + ",";
  json += "\"Version\":\"" + String(Version) + "\",";   // MC chaine #define Version
  json += "\"DateVersion\":\"" + String(DateVersion) + "\",";   // MC chaine #define DateVersion
  json += "\"CarteVersion\":\"" + String(CarteVersion) + "\"";  // MC chaine #define CarteVersion
  json += "}";
  server.send(200, "application/json", json);
}
// MC adaptation pour affichage infos VE
// ================== ROUTE /mode ==================
void handleSetMode() {
  if (server.hasArg("mode")) {
    String modeStr = server.arg("mode");
    modeAuto = modeStr.toInt();
    if (modeAuto < 0 || modeAuto > 3) modeAuto = 0;       // MC Modif modeAuto avec Semi-auto
  }

  String modeTxt = (modeAuto == 0) ? "Auto" : (modeAuto == 1) ? "Semi-auto" : (modeAuto == 2 ? "Manuel" : "Arrêt"); // MC Modif modeAuto avec Semi-auto
  server.send(200, "text/plain", "Mode = " + modeTxt);
}
// ================== ROUTE /setCurrent ==================
void handleSetCurrent() {
  if (server.hasArg("amp")) {
    I_charge_manual = server.arg("amp").toFloat();
    if (I_charge_manual < I_min_c) I_charge_manual = I_min_c;   // HP EVSE changed to I_min_c (removed hard code min 6 as per bellow line)
    if (I_charge_manual > I_max) I_charge_manual = I_max;       // HP EVSE changed to I_max (removed hard code max 16 as per bellow line)
  }
  server.send(200, "text/plain", "I_charge fixé à " + String(I_charge_manual,2) + " A");
}
// MC adaptation pour affichage infos VE
// --- Récupération des paramètres en JSON
void handleGetParams() {    // Vers la page Html BorneVE pour gestion des paramètres de la borne VE
  String json = "{";
  json += "\"I_min_c\":" + String(I_min_c0, 1) + ","; // HP14 - envoi de la valeur initiale, pas de la valeur courante qui peut être affectée par l'état de gpio 14
  json += "\"I_max\":" + String(I_max0, 1) + ","; // HP14 - envoi de la valeur initiale, pas de la valeur courante qui peut être affectée par l'état de gpio 14
  //json += "\"I_min_c\":" + String(I_min_c, 1) + ",";
  //json += "\"I_max\":" + String(I_max, 1) + ",";
  json += "\"U_reseau\":" + String(U_reseau, 0) + ",";
  json += "\"P_charge_min\":" + String(P_charge_min, 0) + ",";
  json += "\"P_charge_max\":" + String(P_charge_max, 0) + ",";
  json += "\"t_depassement\":" + String(t_depassement) + ",";
  json += "\"t_delay_boucle\":" + String(t_delay_boucle) + ",";
  json += "\"ecran_type\":" + String(ecran_type) + ",";
  json += "\"maxWhInput\":" + String(maxWhInput)+ ",";
  json += "\"DateHoraireDeFin\":" + String(DateHoraireDeFin)+ ",";
  json += "\"P_seuil_regul\":" + String(P_seuil_regul, 0)+ ",";
  json += "\"fact_Icharge\":" + String(fact_Icharge, 2)+ ",";
  json += "\"PAbonneReseau\":" + String(PAbonneReseau)+ ",";
  json += "\"I_min_c1\":" + String(I_min_c1, 1) + ","; //HP10 ajout paramètre
  json += "\"I_max1\":" + String(I_max1, 1) + ",";  //HP10 ajout paramètre
  json += "\"I_charge_manual1\":" + String(I_charge_manual1, 1) + ",";  //HP10 ajout paramètre
  json += "\"modeChargeDefaut\":" + String(modeChargeDefaut) + ",";
  json += "\"I_charge_manualDef\":" + String(I_charge_manualDef,1) + ",";
  json += "\"bandeMorte\":" + String(bandeMorte,1);
  json += "}";
  server.send(200, "application/json", json);
}

// --- Sauvegarde des paramètres depuis le POST JSON
void handleSaveParams() {
  if (!server.hasArg("plain")) {
    server.send(400, "text/plain", "Requête invalide");
    return;
  }

  DynamicJsonDocument doc(512);
  DeserializationError error = deserializeJson(doc, server.arg("plain"));
  if (error) {
    server.send(400, "text/plain", "Erreur JSON");
    return;
  }

  I_min_c = doc["I_min_c"] | I_min_c;
  I_max = doc["I_max"] | 16.0;
  U_reseau = doc["U_reseau"] | 230.0;
  P_charge_min = doc["P_charge_min"] | 1300.0;
  P_charge_max = doc["P_charge_max"] | -500.0;
  t_depassement = doc["t_depassement"] | 15;
  t_delay_boucle = doc["t_delay_boucle"] | 1000;
  TelnetPrint ("saved t_delay_boucle:  "); TelnetPrintln(String(t_delay_boucle)); // HP9
  ecran_type = doc["ecran_type"] | 0;
  maxWhInput = doc["maxWhInput"] | 0;
  P_seuil_regul = doc["P_seuil_regul"] | 0.0;
  fact_Icharge = doc["fact_Icharge"] | 0.0;
  DateHoraireDeFin = doc["DateHoraireDeFin"] | DateHoraireDeFin;  // GB03 sur 64 bits : "| 0" (int) effaçait la date
  PAbonneReseau = doc["PAbonneReseau"] | 0.0;
  I_min_c1 = doc["I_min_c1"] | 0.0; //HP10 ajout paramètre
  I_max1 = doc["I_max1"] | 0.0; //HP10 ajout paramètre
  I_charge_manual1 = doc["I_charge_manual1"] | 0.0; //HP10 ajout paramètre
  modeChargeDefaut = doc["modeChargeDefaut"] | 0;
  I_charge_manualDef = doc["I_charge_manualDef"] | I_charge_manualDef;
  bandeMorte = doc["bandeMorte"] | bandeMorte;
  //saveParamsEEPROM();
  RecordFichierParametresBorneVE();
  server.send(200, "text/plain", "Paramètres sauvegardés !");

  // HP10 mise à jour des variables intermédiaires de stockage des paramètres du premier jeu de constantes
  I_min_c0 = I_min_c; // HP10 stockage de I_min_c
  I_max0 = I_max; // HP10 stockage de I_max
  I_charge_manual0 = I_min_c; // HP10 stockage de I_charge_manual0 à la valeur par défaut
  if (DejaChangeAZero){ // HP10 on est sur le premier jeu de paramètres
    if (I_charge_manual < I_min_c) I_charge_manual = I_min_c; // HP10 correction  de I_charge_manual courant si nécessaire
    I_charge_manual0 = I_charge_manual; // HP10 ajustement de I_charge_manual0 à la valeur réelle
  }

}
void handleSetEnergie() {   //Récupère les données des paramètres de la borne de la page HTML
  bool changed = false;
  // --- maxWh ---
  if (server.hasArg("maxWh")) {
    uint32_t v = server.arg("maxWh").toInt();
    if (v != maxWhInput) {
      maxWhInput = v;
      changed = true;
    }
  }
  // --- dateFin ---
  if (server.hasArg("dateFin")) {
    //uint64_t v = server.arg("dateFin").toInt64(); // pas .toInt64()
    String s = server.arg("dateFin"); // max uint64_t
    uint64_t v = strtoull(s.c_str(), nullptr, 10);
    if (v != DateHoraireDeFin) {
      DateHoraireDeFin = v;
      changed = true;
    }
  }
  // --- Réponse JSON propre ---
  String json = "{";
  json += "\"maxWh\":" + String(maxWhInput) + ",";
  json += "\"dateFin\":" + String(DateHoraireDeFin) + ",";
  json += "\"changed\":" + String(changed ? "true" : "false");
  json += "}";
  server.send(200, "application/json", json);
  // --- Trace debug ---
  // Serial.printf(
  //   "[ENERGIE] maxWh=%lu | dateFin=%llu | changed=%d\n",
  //   maxWhInput,
  //   DateHoraireDeFin,
  //   changed
  // );
  // TelnetPrint(F("[ENERGIE] Set: "));TelnetPrint(String(maxWhInput));TelnetPrint(F("  DateFin: "));TelnetPrintln(String(DateHoraireDeFin));
}
void handleGetEnergie() {   // Envoie des données vers la page HTML
  bool actif = (maxWhInput > 0) || (DateHoraireDeFin > 0);
  String json = "{";
  json += "\"maxWh\":" + String(maxWhInput) + ",";
  json += "\"dateFin\":" + String(DateHoraireDeFin) + ",";
  json += "\"actif\":" + String(actif ? "true" : "false");
  json += "}";
  server.send(200, "application/json", json);
  // Serial.printf(
  //   "[ENERGIE] GET maxWh=%lu | dateFin=%llu | actif=%d\n",
  //   maxWhInput,
  //   DateHoraireDeFin,
  //   actif
  // );
  // TelnetPrint(F("[ENERGIE] Get: "));TelnetPrint(String(maxWhInput));TelnetPrint(F("  DateFin: "));TelnetPrintln(String(DateHoraireDeFin));
}
// --- Handler HTTP pour appliquer configuration VE ---
void handleSetConfig() {
  // Vérifie si on a reçu les paramètres
  if (server.hasArg("maxWh")) {
    maxWhInput = server.arg("maxWh").toInt();
  }
  if (server.hasArg("finRecharge")) {
    String fin = server.arg("finRecharge");
    if (fin.length() > 0) {
      DateHoraireDeFin = fin.toInt(); // timestamp en ms
    } else {
      DateHoraireDeFin = 0;
    }
  }

  // Réponse simple pour confirmer la mise à jour
  server.send(200, "text/plain", "OK");

  // Debug optionnel
  Serial.printf("Config appliquée: maxWh=%d, DateHoraireDeFin=%llu\n", maxWhInput, DateHoraireDeFin);
}
// ESP_ARD MC Gestion des paramètres Borne VE

