# Câbler un bouton et une LED sur J7

Pour la carte H3rv3 **v2.2**. Coupez l'alimentation avant de câbler.

## Le connecteur J7

| Broche | Signal |
|---|---|
| 1 | +5 V |
| 2 | GND |
| 3 | GPIO 33 |
| 4 | GPIO 32 |
| 5 | GPIO 4 (non utilisé ici) |

> **Les GPIO de l'ESP32 ne supportent pas le 5 V.** Ne reliez jamais la broche 1 de J7 à un GPIO, et n'alimentez pas le bouton par cette broche.

Le 3,3 V se prend sur la **broche 1 de J4 ou de J12**.

Pour le bouton, choisissez **un** des deux types ci-dessous.

## Bouton poussoir

Un bouton ordinaire à deux fils, qui ferme le contact pendant l'appui (normalement ouvert).

| Bouton | Où le relier |
|---|---|
| Un fil | GPIO 33 (J7 broche 3) |
| L'autre fil | GND (J7 broche 2) |

Le sens est sans importance. Il ne faut ni 3,3 V ni résistance.

> Ne choisissez jamais une fonction LED sur le GPIO du bouton poussoir : un appui mettrait la sortie en court-circuit. Une résistance de 1000 ohms en série sur le fil du GPIO protège de cette erreur, sans gêner le bouton.

Fonction à choisir : **Bouton poussoir (contact au GND)**. Elle existe à partir de la version `.hc6`. Pour la choisir depuis Home Assistant, il faut l'intégration 0.18.0 ou plus récente.

## Bouton tactile TTP223

| TTP223 | Où le relier |
|---|---|
| VCC | 3,3 V (broche 1 de J4 ou J12) |
| GND | J7 broche 2 |
| I/O | Résistance de 1000 ohms, puis GPIO 33 (J7 broche 3) |

La résistance protège la carte si une fonction LED est choisie par erreur sur ce GPIO.

Fonction à choisir : **Bouton tactile TTP223**.

## LED

GPIO 32 (J7 broche 4), puis résistance de 330 à 1000 ohms, puis anode (+). La cathode (-) va au GND.

Les deux GPIO sont interchangeables : c'est le réglage qui compte.

## Régler

Câblez d'abord, puis choisissez la fonction dans **Paramètres > Borne VE** et sauvegardez. Tout est sur « Rien » au départ.

| Valeur `f` | Fonction |
|---|---|
| 0 | Rien |
| 1 | Bouton tactile TTP223 |
| 2 | LED HC : clignote quand HC une fois est demandé et attend la plage, fixe pendant toute la plage, éteinte sans demande |
| 3 | LED : voiture en charge |
| 4 | LED : voiture branchée |
| 5 | LED : erreur |
| 6 | Bouton poussoir (contact au GND) |

La LED HC clignote à partir de la version `.hc9`. Avant, elle restait fixe dès la demande.

| Valeur `court` ou `long` | Action du bouton |
|---|---|
| 0 | Aucune dans la borne, l'appui est seulement compté pour Home Assistant |
| 1 | Couper la charge si une voiture est branchée (appui court par défaut) |
| 2 | Passer au mode suivant |
| 3 | Demander ou annuler HC une fois (appui long de 2 s par défaut) |

## Si les réglages n'apparaissent pas

Les GPIO 32 et 33 sont déjà pris avec la source UxI, et avec certains réglages de sonde de température ou d'écran. J7 est alors indisponible.
