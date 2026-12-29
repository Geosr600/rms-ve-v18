# Compiler sa version

1. Ouvrez `RMS_VE_V18/RMS_VE_V18.ino` dans l'IDE Arduino.
2. Dans `Options_compilation.h`, mettez 1 pour garder une fonction, 0 pour la laisser de côté.
3. Carte : **ESP32 Dev Module**. Partition Scheme : **Custom** (`partitions.csv` est fourni).
4. Croquis > Exporter les binaires compilés. Envoyez `RMS_VE_V18.ino.bin` à la borne.

Le fichier doit rester sous **1 945 600 octets**.

## Options

| Option | Fonction | Fourni |
|---|---|---|
| `OPT_SRC_SHELLYPRO` | Shelly Pro Em | 1 |
| `OPT_SRC_SHELLYEM` | Shelly Em, Em Gen3, 3EM-63 Gen3 | 0 |
| `OPT_SRC_LINKY` | Linky (prise TIC) | 0 |
| `OPT_SRC_ENPHASE` | Enphase Envoy | 0 |
| `OPT_SRC_UXI` | Transformateur de tension et sonde de courant | 0 |
| `OPT_SRC_UXIX2` | JSY-MK-194T | 0 |
| `OPT_SRC_UXIX3` | JSY-MK-333 (triphasé) | 0 |
| `OPT_SRC_SMARTG` | SmartGateways | 0 |
| `OPT_SRC_HOMEW` | HomeWizard | 0 |
| `OPT_SRC_EXT` | Autre ESP32 du routeur F1ATB | 0 |
| `OPT_SRC_MQTT` | Puissance reçue par MQTT | 0 |
| `OPT_ECRAN_OLED` | Petit écran SSD1306, SSD1309 ou SH1106 | 1 |
| `OPT_ECRAN_LCD` | Écran tactile : **toujours 0**, il utilise le GPIO du relais | 0 |
| `OPT_TERMINAL` | Page Terminal (port 81) | 1 |
| `OPT_OTA_IDE` | Envoi du programme par WiFi depuis l'IDE Arduino, et adresse en `.local`. Prend environ 9 Ko de RAM. La page web OTA marche même à 0 | 0 |

Gardez à 1 la source que vous utilisez vraiment. Pour tout compiler, comme le fichier « total », définissez `OPT_TOUT` (par exemple `#define OPT_TOUT` au début de `Options_compilation.h`). `OPT_OTA_IDE` se règle alors dans la deuxième liste du fichier. Elle est aussi à 0.

## Versions utilisées

Cartes ESP32 3.3.12, ArduinoJson 7.4.3, LovyanGFX 1.3.2, PubSubClient 2.8, WebSockets 2.7.2, EthernetESP32 1.1.0, DallasTemperature 4.0.6, UrlEncode.
