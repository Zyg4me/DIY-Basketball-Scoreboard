# Table de marque de basket DIY

Une console de table de marque et un panneau d'affichage à LED, reliés sans fil en ESP-NOW. Tout est à fabriquer soi-même : cartes électroniques, boîtier imprimé en 3D, caisson en contreplaqué découpé au laser.

*English: a DIY basketball scoreboard. An ESP32 scorer's console drives a 530 × 324 mm WS2812B LED panel over ESP-NOW. This repository contains the KiCad boards, FreeCAD models, laser-cutting and 3D-printing files, and the console firmware. Documentation is in French.*

![Panneau, vue du modèle 3D](images/panneau_avant.png)

> **Projet en cours.**
> - **Console :** montée, firmware v1 en cours de vérification.
> - **Panneau :** montage en cours. Il n'a pas encore été testé en entier, et son firmware d'affichage n'est pas écrit : seul un récepteur de test existe.

## Ce que ça affiche

- Chrono `MM:SS`, scores de 0 à 199, fautes d'équipe et quart-temps, soit 224 LED.
- Règles FIBA par défaut : 4 × 10 min, prolongations de 5 min, pénalité signalée à la 4e faute.
- Annulation des 64 dernières actions.
- Console et panneau sur batterie, rechargés en USB-C.

## Contenu du dépôt

```
console/
├── MANUEL_UTILISATION.md      commandes, écrans, réglages
├── firmware/console/          programme de la console (Arduino)
├── cao/                       boîtier : FreeCAD, STEP, STL
├── electronique/
│   ├── carte_principale/      carte V4 (KiCad 10)
│   └── clavier/               mini-carte des 4 touches MX
└── fabrication/               Gerbers des deux cartes
panneau/
├── manuel_montage.html        manuel interactif : étapes, vue 3D, câblage, nomenclature
├── firmware/panneau_test/     récepteur ESP-NOW de test
├── cao/                       modèle FreeCAD, position des 224 LED (leds.json)
├── electronique/carte_panneau/ carte du panneau (KiCad 10)
└── fabrication/
    ├── carte_panneau_gerbers/
    ├── decoupe_laser/         SVG
    └── impression_3d/         STL (la quantité est dans le nom : _x8 = 8 pièces)
```

## Console

![Carte de la console](images/carte_console.png)

| Élément | Détail |
|---|---|
| Microcontrôleur | ESP32 DevKit 38 broches, USB-C |
| Écrans | 2 × OLED SSD1306 128 × 64, I²C |
| Boutons | 10 boutons Ø16 (points, fautes, correction, start) et 4 touches MX |
| Alimentation | LiPo 1S 4000 mAh, chargeur TP4056, élévateur MT3608 réglé à 5,0 V, interrupteur KCD1 |
| Liaison entre les cartes | JST-XH 5 broches, câble droit 1 → 1 |
| Boîtier | impression 3D, inserts M4 (trou Ø5,0) |

**Le schéma de la carte principale n'est pas à jour avec la carte.** Pour la fabriquer, sers-toi des Gerbers ou de `apercu_v4.kicad_pcb`. N'utilise pas « Mettre à jour le PCB depuis le schéma » (F8), tu casserais le routage. Les écarts :
- J2 a ses deux broches inversées : 1 = `Vin+`, 2 = `out+` sur la carte ;
- les 4 touches MX arrivent sur d'autres broches de l'ESP32. Le bon brochage est dans `console/firmware/console/config.h` ;
- plusieurs empreintes de connecteurs ont changé.

**Firmware :** Arduino IDE, carte « ESP32 Dev Module », cœur esp32 3.3.x, bibliothèques Adafruit SSD1306 et Adafruit GFX. Les réglages sont dans `config.h`.

Avant d'enficher l'ESP32, règle le MT3608 à 5,0 V et vérifie la polarité de la prise de la batterie.

## Panneau

![Carte du panneau](images/carte_panneau.png)

Caisson de 530 × 324 × 59 mm, environ 2,4 à 3 kg, avec une anse qui sert aussi de béquille.

![Positions de l'anse](images/panneau_anse.png)

**Pour le monter,** ouvre `panneau/manuel_montage.html` dans un navigateur, il marche hors ligne. Il contient la nomenclature complète.

### Découpe laser

Rouge = découpe, bleu = gravure légère, noir = gravure pleine.

| Matière | Fichiers |
|---|---|
| Contreplaqué 5 mm | `facade`, `flanc_haut`, `flanc_bas`, `flanc_gauche`, `flanc_droit`, `plaque_led`, `fond` |
| Contreplaqué 10 mm | `pied` × 2, `bras_anse_int` × 2 |
| Contreplaqué 3 mm | `bras_anse_ext` × 2 |
| Acrylique opale 3 mm | `diffuseurs_opale` (83 pièces) |

- Il faut un plateau d'au moins 540 × 330 mm.
- Mesure l'épaisseur réelle du bois et découpe d'abord les deux fichiers `essai_serrage_*` : les créneaux et les diffuseurs tiennent serrés.
- **Le flanc droit s'emboîte aussi à l'envers.** Avant de coller, vérifie que son trou de pivot est à **175 mm du bas**, comme sur le flanc gauche.

### Impression 3D

PLA, sans support. Alvéoles en blanc. Disques de pivot avec 100 % de remplissage, car ils portent le verrouillage de l'anse. Inserts M3 : trou Ø4,0.

### À savoir

- Les connecteurs du ruban LED sont séparés sur la dernière version de la carte : J3 pour le 5 V, J7 pour les données. Le manuel parle encore d'un seul bornier J3.
- `protocole.h` existe en deux copies, une dans la console et une dans le panneau. Elles doivent rester identiques.

## Sécurité

**Ce projet utilise des batteries lithium : une LiPo dans la console et trois cellules 18650 en parallèle dans le panneau.** Un mauvais montage peut provoquer un incendie.

- Utilise des cellules neuves, identiques et du même lot, à la même tension avant de les relier en parallèle.
- Garde le fusible de 7,5 A et le BMS, au plus près des cellules.
- Contrôle chaque polarité au multimètre et fais les premiers essais sur une alimentation de laboratoire, sans les cellules.
- Ne laisse pas l'appareil charger sans surveillance.

Ce projet est fourni sans aucune garantie. Tu le construis et tu l'utilises sous ta responsabilité. Il n'est ni certifié ni homologué.

## Licences

| Partie | Licence |
|---|---|
| Cartes, modèles 3D, fichiers de fabrication | CERN-OHL-S-2.0 |
| Firmware | GPL-3.0-or-later |
| Documentation et images | CC BY-SA 4.0 |

Détail dans [LICENSE.md](LICENSE.md).
