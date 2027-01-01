# RMS VE sur base V18

Programme modifié pour la station de charge solaire **RMS VE** (carte H3rv3, ESP32).
Il reprend la station VE 3.0.6 et la porte sur le routeur solaire **F1ATB V18.00**.

Version : `18.00_station_VE_h3rv3_3.0.6.hc10` (01/01/2027)

> **Version non officielle, en cours d'essai.**
> - La `.hc10` a été vérifiée en simulation, pas encore sur une vraie borne. Le fichier total de la `.hc9` est installé sur ma borne.
> - Le fichier Shelly Pro seul n'a été vérifié qu'en simulation.
> - Une borne de recharge travaille sur le 230 V. Vous l'utilisez sous votre responsabilité.

## Ce qui est ajouté

- **HC une fois** : la borne ne charge en heures creuses que si vous l'avez demandé, pour une seule plage ou jusqu'au débranchement de la voiture.
- **Bouton et LED sur J7** : fonction au choix pour les GPIO 32 et 33. Le bouton peut être un simple **bouton poussoir** (contact au GND) ou un bouton tactile TTP223. Voir [docs/cablage-J7.md](docs/cablage-J7.md).
- **Mise à jour en un clic** : la borne montre les versions de ce dépôt et installe celle que vous choisissez. Voir [Installer](#installer).
- **Choix à la compilation** : seules les sources de mesure et les écrans utiles sont compilés. Voir [docs/compilation.md](docs/compilation.md).
- **Moins de RAM utilisée** : voir [ce qui a été retiré et les gains](#ce-qui-a-été-retiré-et-les-gains).

Tout se règle dans la page **Paramètres > Borne VE**.

### Pourquoi « HC une fois » ?

Dans le fonctionnement d'origine, une borne en Auto avec une plage HC/HP charge **à chaque plage**, donc toutes les nuits où la voiture est branchée.

Ce n'est pas toujours ce que l'on veut. Exemple : la voiture reste branchée trois jours et la météo annonce du soleil.

| | HC/HP standard | HC une fois, sans demande |
|---|---|---|
| Première nuit | Charge sur le réseau | Ne charge pas |
| Journées de soleil | Il reste peu ou rien à charger, le surplus solaire est perdu pour la voiture | Charge avec le surplus solaire |
| Nuits suivantes | Charge encore si la batterie n'est pas pleine | Ne charge pas |

Avec « HC une fois », la voiture peut donc rester branchée plusieurs jours et ne se charger qu'au soleil, sans avoir à changer de mode ni à supprimer la plage chaque soir.

Et si un long trajet est prévu le lendemain, ou s'il n'y a pas assez de soleil, on demande une charge pour la prochaine plage : depuis Home Assistant, depuis la page d'accueil de la borne, ou par un appui long sur le bouton si vous en avez câblé un. La borne charge pendant cette plage, puis la demande s'efface (réglage par défaut). Le lendemain matin, elle est toujours en Auto et reprend la charge solaire.

### Dans Home Assistant

Tout remonte dans Home Assistant avec l'intégration [ha-rms-ve](https://github.com/Geosr600/ha-rms-ve), version **0.17.0** ou plus récente. Pour choisir le bouton poussoir depuis Home Assistant, il faut la **0.18.0**.

**Le bouton physique n'est pas obligatoire.** Même si rien n'est câblé sur J7, « HC une fois » se demande et s'annule depuis Home Assistant.

| Dans Home Assistant | À quoi ça sert | Bouton câblé nécessaire ? |
|---|---|---|
| Interrupteur « HC une fois demandé » | Demander ou annuler la charge pour la prochaine plage | Non |
| « Charge HC en cours » | Savoir si la charge en heures creuses est active | Non |
| « Charge en heures creuses » | Choisir HC une fois ou HC/HP standard | Non |
| Fonction des GPIO 32 et 33 | Choisir bouton, LED ou rien, et l'action de chaque appui | Non, mais n'a d'effet que si un bouton ou une LED est câblé |
| « Bouton GPIO 32 » et « Bouton GPIO 33 » | Lancer vos automatisations sur un appui court ou long | Oui |

La demande est la même partout : faite sur le bouton, elle apparaît dans Home Assistant et sur la page de la borne, et inversement. L'interrupteur « HC une fois demandé » n'est disponible qu'en mode HC une fois.

Après l'installation de ce programme, rechargez l'intégration pour voir apparaître les nouvelles entités.

### Heures creuses

La plage horaire est celle de l'action HC/HP (GPIO 5), à régler dans la page **Actions**. Sans elle, aucune charge en heures creuses.

| Mode | Comportement en Auto |
|---|---|
| HC une fois (par défaut) | La plage ne sert que si elle a été demandée. La durée de la demande se règle, voir ci-dessous. |
| HC/HP standard | Fonctionnement d'origine : la borne charge à chaque plage. |

La **durée de la demande** se choisit dans **Paramètres > Borne VE** :

| Durée | Effet |
|---|---|
| Une seule plage (par défaut) | La demande s'efface à la fin de la plage. |
| Jusqu'au débranchement | La borne charge à chaque plage, par exemple 14h-16h puis 22h-4h. Entre deux plages, elle reste en Auto, donc en solaire. La demande s'efface 10 secondes après le débranchement. Faite avant de brancher, elle attend la voiture. |

Pour « HC une fois » :

- au début de la plage, la borne passe en mode Auto et charge au courant réglé pour le mode Manuel ;
- passer la borne en Arrêt pendant cette charge annule la demande ;
- la demande est conservée après une coupure de courant.

## Ce qui a été retiré et les gains

Le but est de laisser plus de RAM libre à l'ESP32.

### Retiré

| Retiré | Conséquence | Pour le remettre |
|---|---|---|
| Envoi du programme par WiFi depuis l'IDE Arduino | La mise à jour se fait par la page web **Paramètres > OTA**, toujours présente | `OPT_OTA_IDE` à 1 |
| Adresse de la borne en `.local`, et son lien dans la page des données brutes | On ouvre la borne par son adresse IP | `OPT_OTA_IDE` à 1 |
| Écran tactile | Il utilise le GPIO du relais de charge. Le petit écran OLED reste | Impossible sur cette carte |
| Autres sources de mesure, dans le fichier **Shelly Pro seulement** | Seul le Shelly Pro Em fonctionne | Prendre le fichier **total**, qui les a toutes |

Les options se règlent à la compilation : voir [docs/compilation.md](docs/compilation.md).

### Allégé, sans rien perdre

- **Graphique 48 h de l'accueil** : envoyé par petits blocs, au lieu d'être préparé en entier en mémoire. Les données sont identiques.
- **Historiques** : la mémoire n'est réservée que pour les actions actives et les sondes de température présentes.
- **Lecture de la mesure** : 6 000 octets réservés au lieu de 10 000 avec le Shelly Pro. Les autres sources gardent 10 000 octets.
- **Enphase** : la connexion sécurisée n'est créée que si cette source est utilisée.

### Gains mesurés

Relevés sur ma borne (source Shelly Pro Em), dans la page des données brutes :

| RAM, en octets | Avant allègement | Version `.hc8` (totale) | Gain |
|---|---|---|---|
| Libre | 87 368 | 118 820 | + 31 452 |
| Libre au plus bas | 7 004 | 40 664 | + 33 660 |
| Plus grand bloc libre | 69 620 | 110 580 | + 40 960 |

Relevés faits après plus de 24 h de fonctionnement sans redémarrage : environ 28 h avant, environ 24 h après. Les valeurs dépendent de vos réglages et de votre source.

Le gain porte sur la mémoire. Aucun gain de vitesse n'a été mesuré.

## Installer

| Fichier | Contenu |
|---|---|
| `firmware/RMS_VE_V18_HC-une-fois-10_ShellyPro_OLED.bin` | Source Shelly Pro Em seule, écran OLED |
| `firmware/RMS_VE_V18_HC-une-fois-10_total.bin` | Toutes les sources, écran OLED |

1. Prenez le fichier qui contient **votre** source de mesure. Sinon, la borne ne reçoit plus la puissance.
2. Exportez vos paramètres et gardez le `.bin` de votre version actuelle, pour pouvoir revenir en arrière.
3. Débranchez la voiture.
4. Envoyez le fichier par la page **Paramètres > Mise à jour par OTA** de la borne. Cette page existe dans les deux versions.

Ces fichiers sont prévus pour une borne qui a déjà le programme RMS VE. Les sommes de contrôle sont dans `firmware/SHA256SUMS.txt`.

### Mises à jour suivantes, en un clic

À partir de la `.hc10`, la page **Mise à jour par OTA** montre les versions de ce dépôt, avec un bouton **Installer**. Le fichier qui correspond à votre programme est proposé en premier. C'est votre navigateur qui télécharge le fichier et l'envoie à la borne : le téléphone ou l'ordinateur doit avoir accès à Internet. Vous pouvez toujours choisir un fichier à la main.

### Revenir à une version précédente

Les versions précédentes restent dans le dossier [firmware](firmware), en version totale et Shelly Pro :

| Version | Date | Ce qu'elle apporte | Installation en un clic |
|---|---|---|---|
| `.hc10` | 01/01/2027 | Mise à jour depuis ce dépôt | Oui |
| `.hc9` | 01/01/2027 | Durée de la demande au choix, LED HC clignotante | Non |
| `.hc8` | 30/12/2026 | Version totale allégée en RAM | Non |

Depuis la `.hc10`, ouvrez **Mise à jour par OTA**, puis **Autres fichiers du dépôt**, et cliquez sur **Installer** à côté de la version voulue.

La `.hc9` et la `.hc8` n'ont pas encore le bouton. Pour quitter l'une d'elles, téléchargez le `.bin` voulu et envoyez-le à la main par la page OTA de la borne.

## À savoir avant d'installer

- **Écran tactile exclu.** Il utilise le GPIO 13, qui commande le relais de charge. La compilation est refusée si on l'active.
- **Page Terminal sans mot de passe (port 81).** Sa commande `configuration` affiche les réglages, dont le mot de passe WiFi. N'exposez jamais la borne sur Internet. Pour retirer cette page, mettez `OPT_TERMINAL` à 0 et recompilez.

## Commandes HTTP ajoutées

| Adresse | Effet |
|---|---|
| `/setNuit?on=1` ou `on=0` | Demande ou annule « HC une fois » |
| `/setNuit?mode=1` ou `mode=0` | HC une fois, ou HC/HP standard |
| `/setNuit?duree=0` ou `duree=1` | Demande pour une seule plage, ou jusqu'au débranchement |
| `/setJ7?gpio=33&f=6&court=1&long=3` | Règle un GPIO de J7 (ici, un bouton poussoir). Valeurs dans [docs/cablage-J7.md](docs/cablage-J7.md) |

Sans argument, ces adresses renvoient les réglages. Les mêmes valeurs figurent dans `/data`.

## Auteurs et licence

- Routeur solaire RMS : **F1ATB**, <https://f1atb.fr>
- Station VE et carte : **H3rv3** et les contributeurs cités dans le code (MC, HP, JCM, etc.)
- Code de charge d'origine : **Pedro Neves (PowerCircuits)**
- Portage sur la V18, « HC une fois », bouton et LED J7 : **Geosr600**, décembre 2026 et janvier 2027

Les modifications sont marquées dans le code : `GB01` (bouton et LED), `GB02` (portage et options), `GB03` (heures creuses), `GB04` (RAM), `GB05` (mise à jour depuis ce dépôt). L'historique complet est dans `RMS_VE_V18/About.h` et `RMS_VE_V18/RMS_VE_V18.ino`.

Licence : **GNU AGPL v3 ou ultérieure**, comme le programme d'origine. Voir [LICENSE](LICENSE). Les fichiers `OneWire` gardent leur propre licence, indiquée en tête de `OneWire.cpp`.
