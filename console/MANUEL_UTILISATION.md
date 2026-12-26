# Console de la table de marque — manuel d'utilisation

Firmware `console/firmware/console` (v1). Règles FIBA par défaut, réglables dans `config.h`.

---

## 1. Les commandes

| Bouton | Appui court | À savoir |
|---|---|---|
| **A +1 / +2 / +3** | Ajoute les points à l'équipe A (à gauche) | Pas de limite de score |
| **B +1 / +2 / +3** | Ajoute les points à l'équipe B (à droite) | |
| **A faute / B faute** | +1 faute d'équipe | Plafond 99 |
| **CORR** | Annule la **dernière** action | Voir §4 : tout ne s'annule pas |
| **START** | Lance ou arrête le chrono | Refusé quand la période est finie |
| **QT+** (clavier) | Période suivante | Refusé si le chrono tourne |
| **QT−** (clavier) | Période précédente | Refusé si le chrono tourne ou en Q1 |
| **Reset chrono** (clavier) | **Maintenir 2 s** | Remet le temps plein de la période |
| **Reset match** (clavier) | **Maintenir 2 s** | Remet tout à zéro, **irréversible** |

- Un appui = une action. Maintenir un bouton de points ne répète rien.
- Pas de combinaison de touches pendant le match : chaque bouton agit seul.
- Chaque bouton affiche un message sur l'écran de statut pendant 4 s, **même quand l'action est refusée**. Une touche qui n'affiche strictement rien a un problème de câblage (voir §7).

---

## 2. Mise en marche

1. Basculer l'interrupteur. L'écran de statut affiche « Pret ».
2. Le match démarre en **Q1, 10:00, chrono arrêté**, scores et fautes à zéro.
3. **Un bouton enfoncé à la mise sous tension est ignoré** jusqu'à ce qu'on le relâche : rien ne part tout seul si on appuie en allumant.
4. **Exception : CORR enfoncé à l'allumage** fait démarrer en mode test (§7). Dans ce mode, la liaison avec le panneau est coupée. Éteindre et rallumer sans rien toucher pour revenir au mode normal.

> Le match n'est pas mémorisé : couper l'interrupteur efface tout. Ne pas éteindre pendant un match.

---

## 3. Le chrono et les périodes

### Durées
| Période | Affichage | Durée |
|---|---|---|
| Quart-temps 1 à 4 | Q1 … Q4 | 10 min |
| Prolongations | P1 … P5 | 5 min |

Neuf périodes au total : QT+ ne va pas au-delà de P5.

### Affichage du temps
- Au-dessus d'une minute : `MM:SS`, arrondi à la seconde **supérieure** (09:59.3 s'affiche `10:00`).
- Sous une minute : secondes et dixièmes, `42.7`.
- Chrono arrêté : `Q2  PAUSE` clignote sous le temps.

### Fin de période
- À 0, le chrono s'arrête seul. Le temps et `FIN Q2` clignotent, et le statut affiche « Fin Q2 ».
- START est alors refusé (« QT+ d'abord ») : il faut passer à la période suivante avec **QT+**.

### Changer de période (QT+ / QT−)
- **Arrêter le chrono d'abord**, sinon « Pause avant ».
- Le chrono repart **plein** pour la nouvelle période : 10:00, ou 5:00 en prolongation.
- **Les fautes d'équipe sont remises à zéro** à chaque arrivée sur Q1 à Q4. Elles **ne le sont pas** en prolongation, qui compte comme la suite du 4e quart-temps (règle FIBA).
- ⚠️ **QT− n'est pas un « annuler ».** Il recalcule une période neuve : chrono plein et fautes à zéro. Pour revenir sur un QT+ appuyé par erreur, utiliser **CORR**, qui restitue exactement le temps et les fautes d'avant.

### Reset chrono (maintenir 2 s)
- Une barre de progression « Reset chrono... » se remplit. Relâcher avant la fin annule l'opération.
- Le chrono revient au temps plein de la période en cours, **arrêté**. Score, fautes et période ne bougent pas.
- Annulable par CORR, qui remet le temps exact d'avant.

---

## 4. CORR : annuler

CORR remonte l'historique **une action à la fois, de la plus récente à la plus ancienne**, sur les **64 dernières**.

| S'annule avec CORR | Effet de l'annulation |
|---|---|
| Points | Retire les points (« Annule A +3 ») |
| Faute | Remet le compteur d'avant (« Annule B faute ») |
| Changement de période (QT+ / QT−) | Retour à la période, au temps et aux fautes **exacts** d'avant, chrono **arrêté** |
| Reset chrono | Retour au temps exact d'avant, chrono **arrêté** |

| Ne s'annule PAS | |
|---|---|
| START / PAUSE | Ce n'est pas une action de l'historique. Réappuyer sur START. |
| Reset match | Il **vide aussi l'historique** : rien à récupérer. |

Subtilités :
- Un CORR sur une période ou un reset chrono **arrête le chrono** s'il tournait. Penser à relancer START.
- Pour corriger un panier marqué à la mauvaise équipe : CORR, puis le bon bouton.
- Historique vide : « Rien a annuler ».
- Au-delà de 64 actions, les plus anciennes sont oubliées. Les corrections portent toujours sur les dernières, donc ce n'est pas gênant en pratique.

---

## 5. Les fautes d'équipe

- Le compteur s'affiche `F3` sous le score de chaque équipe.
- **À partir de 4 fautes**, il s'affiche **en inversé** (blanc sur fond noir → noir sur fond blanc) : l'équipe est en pénalité, et les fautes suivantes donnent des lancers francs.
- Remise à zéro automatique au changement de quart-temps, pas en prolongation (§3).

---

## 6. Les deux écrans

### Écran de jeu
```
        07:42          ← chrono (clignote en fin de période)
A     Q2  PAUSE     B  ← période ; PAUSE clignote chrono arrêté
12        -        9   ← scores
F2                F4   ← fautes (inversées dès 4)
```

### Écran de statut
- **Ligne 1** : batterie en icône, en % et en volts.
- **Ligne 2** : `Panneau : OK` si le panneau a répondu dans les 1,5 dernières secondes, sinon `Panneau : --`.
  - La console marche sans le panneau : tout est compté normalement, le panneau se recale au premier message reçu.
  - L'état complet est renvoyé au moins 4 fois par seconde. Un panneau allumé en cours de match affiche donc tout de suite le bon score.
- **Au centre** : le dernier message, pendant 4 s.
- **En bas** : la barre de progression d'un reset maintenu.
- **BATTERIE FAIBLE** clignote sous 3,50 V et disparaît au-dessus de 3,60 V. Il reste encore un peu d'autonomie, mais il faut recharger après le match. Le panneau reçoit la même alerte.

### Tous les messages
| Message | Signification |
|---|---|
| Pret | Démarrage normal |
| A +2, B faute 3… | Action prise en compte |
| Annule A +3 / Annule periode / Annule reset chrono | CORR a annulé cette action |
| Rien a annuler | Historique vide (début de match ou après reset match) |
| GO / PAUSE | Chrono lancé / arrêté |
| QT+ d'abord | START appuyé alors que la période est finie |
| Periode Q3 | Changement de période effectué |
| Pause avant | QT± appuyé chrono en marche |
| Impossible | QT− en Q1, ou QT+ en P5 |
| Fin Q2 | La période vient de se terminer |
| Maintenir 2 s | Appui trop court sur un reset |
| Chrono remis / Nouveau match | Reset effectué |
| Mode test | Démarrage avec CORR enfoncé |

---

## 7. Mode test du câblage

1. Éteindre, puis rallumer **en gardant CORR enfoncé**.
2. L'écran de jeu affiche `TEST CABLAGE` et le **nom** de chaque bouton enfoncé : `A-P1 A-P2 A-P3 A-F B-P1 B-P2 B-P3 B-F CORR START QT+ QT- RST-M RST-C`. On peut en appuyer plusieurs à la fois.
3. L'écran de statut affiche la tension de la batterie au millivolt près.
4. Éteindre et rallumer normalement pour sortir.

Diagnostic :
- **Un bouton n'affiche rien** : soudure, fil ou connecteur. Repères : B-P3 = GPIO32 ; clavier : QT+ GPIO23, QT− GPIO5, reset match GPIO19, reset chrono GPIO15, via J5 et le câble entre les deux cartes.
- **Un autre nom que prévu s'affiche** : fils inversés, à corriger dans `config.h` sans toucher au matériel.
- **Batterie** : comparer avec un multimètre et corriger `BATT_CALIBRATION` dans `config.h` (tension mesurée ÷ tension affichée).

---

## 8. Batterie et charge

- LiPo 1S 4000 mAh, chargée par la prise USB-C du boîtier (module TP4056).
- Le pourcentage suit la courbe de décharge d'une LiPo, pas une droite. Il reste stable vers 3,7-3,8 V puis chute vite sous 3,6 V : à « BATTERIE FAIBLE », ne pas commencer un nouveau match.
- Le % ne varie que par pas de 2 points minimum, pour éviter qu'il oscille.

---

## 9. Réglages (dans `config.h`, puis recompiler)

| Constante | Défaut | Rôle |
|---|---|---|
| `DUREE_QT_MS` | 10 min | Durée d'un quart-temps (8 min pour les règles NBA jeunes, etc.) |
| `DUREE_PROLONG_MS` | 5 min | Durée d'une prolongation |
| `NB_QT` | 4 | Nombre de quart-temps avant les prolongations |
| `SEUIL_FAUTES` | 4 | Fautes à partir desquelles l'affichage s'inverse |
| `APPUI_LONG_RESET_MS` | 2 s | Maintien des deux resets |
| `DUREE_MESSAGE_MS` | 4 s | Durée d'affichage des messages |
| `BATT_ALERTE_V` / `_FIN_V` | 3,50 / 3,60 V | Seuils de l'alerte batterie |
| `CANAL_ESPNOW` | 1 | Doit être identique sur le panneau |

---

## 10. Connu / à faire

- B +3 (GPIO32) et touches du clavier : à vérifier en mode test (04/12/2026).
- Écrans collés légèrement de travers : prévoir un décalage X/Y par écran dans le firmware.
