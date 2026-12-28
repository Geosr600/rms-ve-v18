#if OPT_TERMINAL  // GB02
// ***************
// *  WEBSOCKET SERVER *
// ***************
#include <Arduino.h>
void InitWsServer() {
  wsTerminal.begin();
  wsTerminal.onEvent(WebSocketEvent);
}

// GB02 Les messages viennent des deux coeurs, or la bibliothèque WebSockets n'est pas prévue pour ça.
// On les met en attente et c'est la boucle principale (coeur 1) qui les envoie.
portMUX_TYPE muxTerminal = portMUX_INITIALIZER_UNLOCKED;
char attenteTerminal[1500];
size_t lgTerminal = 0;
volatile bool terminalOuvert = false;

void TerminalPrint(const String &message) {
  if (!terminalOuvert) return;
  if (xPortGetCoreID() == 1) {  // Boucle principale : envoi direct, dans l'ordre
    TerminalVider();
    wsTerminal.broadcastTXT(message.c_str());
    return;
  }
  portENTER_CRITICAL(&muxTerminal);
  size_t n = message.length();
  if (n <= sizeof(attenteTerminal) - lgTerminal) {  // Sinon le message est perdu, plutôt que coupé au milieu d'un accent
    memcpy(attenteTerminal + lgTerminal, message.c_str(), n);
    lgTerminal += n;
  }
  portEXIT_CRITICAL(&muxTerminal);
}

void TerminalVider() {
  static char copie[sizeof(attenteTerminal)];
  portENTER_CRITICAL(&muxTerminal);
  size_t n = lgTerminal;
  memcpy(copie, attenteTerminal, n);
  lgTerminal = 0;
  portEXIT_CRITICAL(&muxTerminal);
  if (n > 0) wsTerminal.broadcastTXT((uint8_t *)copie, n);
}

void TerminalLoop() {
  wsTerminal.loop();
  terminalOuvert = wsTerminal.connectedClients() > 0;
  TerminalVider();
}

void WebSocketEvent(uint8_t num,
                    WStype_t type,
                    uint8_t *payload,
                    size_t length) {


  switch (type) {

    case WStype_CONNECTED:
      Serial.printf("Client %u connecté\n", num);
      terminalOuvert = true;
      TerminalPrint("Terminal ESP32 connecté\n");
      MessageCommandes();
      break;

    case WStype_DISCONNECTED:
      Serial.printf("Client %u déconnecté\n", num);
      break;

    case WStype_TEXT:{
      //Serial.printf("Reçu : %s\n", payload);

      String m((char*)payload, length);
      WebSocketSerial(m);
      // Exemple : renvoyer le message
      //wsTerminal.sendTXT(num, payload, length);
      break;
      }
    default:
      break;
  }
}
#endif  // GB02
