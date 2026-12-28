#ifdef bridage     // JCM - ce fichier contient les fonctions utiles au bridage auto - sans utilité si pas d'option bridage

/*
 * ============================================================================
 *  Gestion du bridage d'injection PV (Enphase, entrée TOR) en fonction :
 *   - d'un flag "bridage" (0/1) récupéré via une API JSON toutes les 15 min
 *   - de l'état d'une borne de charge VE (pilote IEC 61851 : A/B/C/D/E/F)
 *
 *  Règle métier :
 *   - Etat B ou C  => débridage forcé (override), quel que soit le flag API
 *   - B débride IMMEDIATEMENT, mais si on ne passe pas en C dans les
 *     5 minutes qui suivent l'entrée en B, on revient au pilotage API
 *     (donc rebridage si le flag API = 1)
 *   - Si on passe de C à B, même règle : 5 min de tolérance en B, sinon
 *     retour au pilotage API
 *   - re-bridage immédiat si passage de B à C ou C à B avec pwm présent
 *	(demande VE ou batterie pleine)
 *   - Etat C stable => débridage tant que C est maintenu (pas de limite)
 *   - Autres états (A, D, E/F, inconnu) => pas d'override, on suit l'API
 *   - On rebride immédiatement si passage à arret et si flag API = 1
 *     (évite de débrancher la prise)
 *
 *  L'état EVSE (char 'A'..'F') est fourni par le code existant via la
 *  variable globale etatPiloteVE, mise à jour ailleurs dans le programme.
 *   v2.2 JCM 20260730
 * ============================================================================
 */
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>


//#define API_BRIDAGE_URL        "https://3erl.fr/api.json" // url api prod
#define API_BRIDAGE_URL        "https://api.npoint.io/ee4d9524665c21370e60"  // url api test

//#define BRIDAGE_API_INTERVAL_MS 900000UL   // 15 min (prod)
#define BRIDAGE_API_INTERVAL_MS 20000UL   // 20 s (tests)

#define EVSE_TIMEOUT_MS         300000UL   // 5 min (timeout B -> C et C -> B) prod
//#define EVSE_TIMEOUT_MS         120000UL   // 2 min (timeout B -> C et C -> B) tests

// ESP32 B distant (sorties physiques)
//#define IP_ESP32_B          "10.0.0.205"   // ip rms distant prod
#define IP_ESP32_B          "10.0.0.219"   // ip rms distant test

#define GPIO_RELAIS_BRIDAGE     5
#define GPIO_LED_BRIDAGE_EFFECTIF 17
#define GPIO_LED_BRIDAGE_API     16


// ---------- Variables d'état (RAM minimale) ----------
//bool          apiBridageFlag       = true;   // valeur "sûre" par défaut avant 1ère lecture API > Solar_Router
unsigned long lastApiPollMillis    = 0;
bool          evseDebride          = false;
bool          inBStreak            = false;
unsigned long bStreakStartMillis   = 0;
//bool          bridageEffectif      = true;   // "état relais" = bridage effectif > Solar_Router

// Mémorisation des dernières valeurs envoyées à l'ESP32 B (pour n'envoyer que sur changement)
bool          lastSentRelais       = true;
bool          lastSentLedEffectif  = true;
bool          lastSentLedApi       = true;
bool          firstSyncDone        = false;  // force un envoi initial au démarrage



// ============================================================
// Fonction : setup du bridage
// ============================================================
void setupBridagePV() {
  // Rien à initialiser côté GPIO local : tout est déporté sur ESP32 B
  lastApiPollMillis = millis() - BRIDAGE_API_INTERVAL_MS; // force un 1er appel API dès le loop()
  bStreakStartMillis = millis();
}
// ============================================================
// Fonction : interrogation de l'API
// ============================================================

/*
// ============= fonction de debug ===============
void pollBridageAPI() {
  unsigned long now = millis();
  if (now - lastApiPollMillis < BRIDAGE_API_INTERVAL_MS) return;
  lastApiPollMillis = now;

  Serial.println("[Bridage] --- Nouveau poll ---");

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("[Bridage] Pas de WiFi, on garde la derniere valeur");
    return;
  }

  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  if (!http.begin(client, API_BRIDAGE_URL)) {
    Serial.println("[Bridage] http.begin() a echoue");
    return;
  }
  http.setTimeout(5000);

  int httpCode = http.GET();
  Serial.printf("[Bridage] Code HTTP recu : %d\n", httpCode);

  if (httpCode == HTTP_CODE_OK) {

    // --- LOG TEMPORAIRE : voir la reponse brute AVANT filtrage ---
    String raw = http.getString();
    Serial.println("[Bridage] Reponse brute :");
    Serial.println(raw);
    // ---------------------------------------------------------

    StaticJsonDocument<32> filter;
    filter["Bridage"] = true;
    StaticJsonDocument<64> doc;

    // Attention : http.getString() a deja consomme le stream,
    // il faut donc parser depuis "raw" et non plus http.getStream()
    DeserializationError err = deserializeJson(
        doc, raw, DeserializationOption::Filter(filter));

    Serial.printf("[Bridage] Erreur parsing : %s\n", err.c_str());
    Serial.print("[Bridage] Doc apres filtre : ");
    serializeJson(doc, Serial);
    Serial.println();

    if (!err && doc.containsKey("Bridage")) {
      int v = doc["Bridage"];
      bool newFlag = (v != 0);
      Serial.printf("[Bridage] Valeur brute=%d -> flag=%d (ancien=%d)\n",
                    v, newFlag, apiBridageFlag);
      apiBridageFlag = newFlag;
    } else {
      Serial.println("[Bridage] Cle absente ou erreur -> flag inchange");
    }
  } else {
    Serial.println("[Bridage] Code HTTP != 200 -> flag inchange");
  }

  http.end();
}
// ============= fin fonction de debug ===============
*/

// ============= fonction de prod ===============
void pollBridageAPI() {
  unsigned long now = millis();
  if (now - lastApiPollMillis < BRIDAGE_API_INTERVAL_MS) return; // rien à faire, retour immédiat
  lastApiPollMillis = now;

  if (WiFi.status() != WL_CONNECTED) {
    return; // pas de wifi : on conserve la dernière valeur connue de apiBridageFlag
  }

  WiFiClientSecure client;
  client.setInsecure(); // simplification ; remplacez par client.setCACert(...) si vous voulez vérifier le certificat

  HTTPClient http;
  if (!http.begin(client, API_BRIDAGE_URL)) return;
  http.setTimeout(5000); // évite un blocage long en cas de souci réseau

  int httpCode = http.GET();
  if (httpCode == HTTP_CODE_OK) {
    // Filtre ArduinoJson : ne parse QUE le champ "Bridage" -> empreinte RAM minimale
    StaticJsonDocument<32> filter;
    filter["Bridage"] = true;

    StaticJsonDocument<64> doc;
    DeserializationError err = deserializeJson(
        doc, http.getStream(), DeserializationOption::Filter(filter));

    if (!err && doc.containsKey("Bridage")) {
      int v = doc["Bridage"];
      apiBridageFlag = (v != 0);
    }
    // erreur de parsing -> on garde la dernière valeur connue
  }
  // code HTTP différent de 200 -> on garde la dernière valeur connue

  http.end();
}
// ============= fin fonction de prod ===============

// ============================================================
// Fonction - Logique EVSE + calcul du bridage effectif
// ============================================================

void updateEvseAndBridage() {
  unsigned long now = millis();

  // Mémorise l'état précédent pour détecter les transitions B<->C
  static char previousState = state;
  // Reste vrai tant qu'on oscille entre B et C après une transition "PWM présent"
  static bool immediateOverride = false;

  bool pwmPresent = (duty1 < 100 && duty1 > 0); // PWM actif
  bool enteringB  = (state == 'B' && previousState == 'C');
  bool enteringC  = (state == 'C' && previousState == 'B');

  // Détection des transitions qui déclenchent l'exception
  if ((enteringB || enteringC) && pwmPresent) {
    immediateOverride = true;
  }

  if (state == 'C') {
    evseDebride = immediateOverride ? false : true;
    inBStreak = false;
  }
  else if (state == 'B') {
    if (immediateOverride) {
      evseDebride = false;
    } else if (!inBStreak) {
      inBStreak = true;
      bStreakStartMillis = now;
      evseDebride = true;
    } else if (now - bStreakStartMillis > EVSE_TIMEOUT_MS) {
      evseDebride = false;
    } else {
      evseDebride = true; // dans le délai, tempo non expirée : on réaffirme
    }
}
  else { // A, D, E, F
    evseDebride = false;
    inBStreak = false;
    immediateOverride = false; // sortie de session : on repart sur la temporisation classique
  }

  // --- Nouveau : ModeAuto == 3 court-circuite la temporisation EVSE ---
  // apiBridageFlag reste seul décisionnaire pour bridageEffectif
  if (modeAuto == 3) {
    evseDebride = false;
  }

  bridageEffectif = apiBridageFlag && !evseDebride;

  previousState = state; // mémorisation pour le prochain appel
}

// ============================================================
// Envoi des commandes GPIO à l'ESP32 distant (uniquement sur changement d'état)
// ============================================================

void sendRemoteGPIO(int gpio, bool out) {
  if (WiFi.status() != WL_CONNECTED) return; // échec silencieux, on retentera au prochain changement détecté

  HTTPClient http;
  String url = String("http://") + IP_ESP32_B + "/SetGPIO?gpio=" + gpio + "&out=" + (out ? "1" : "0");

  if (http.begin(url)) {
    http.setTimeout(2000); // court, pour ne pas bloquer le loop() en cas de souci réseau local
    http.GET();            // réponse non exploitée, la commande est "fire and forget"
    http.end();
  }
}

//====================

void syncRemoteOutputs() {
  // Envoi initial forcé au démarrage pour être sûr que l'ESP32 B est bien synchronisé
  bool forceAll = !firstSyncDone;

  if (forceAll || bridageEffectif != lastSentRelais) {
    sendRemoteGPIO(GPIO_RELAIS_BRIDAGE, bridageEffectif);
    lastSentRelais = bridageEffectif;
  }

  if (forceAll || bridageEffectif != lastSentLedEffectif) {
    sendRemoteGPIO(GPIO_LED_BRIDAGE_EFFECTIF, bridageEffectif);
    lastSentLedEffectif = bridageEffectif;
  }

  if (forceAll || apiBridageFlag != lastSentLedApi) {
    sendRemoteGPIO(GPIO_LED_BRIDAGE_API, apiBridageFlag);
    lastSentLedApi = apiBridageFlag;
  }

  firstSyncDone = true;
}

//====================

// A insérer dans Solar_Router
// setupBridagePV();

// pollBridageAPI();
// updateEvseAndBridage();
// syncRemoteOutputs();

#endif

