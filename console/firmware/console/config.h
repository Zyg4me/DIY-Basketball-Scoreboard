#pragma once
#include <Arduino.h>

// ============================== BROCHAGE (carte V4, figé) ==============================
// Boutons : contact vers GND, pull-up interne. Exception : GPIO34 (entrée seule) → pull-up R1 10 k sur la carte.
constexpr uint8_t PIN_A_P1 = 13, PIN_A_P2 = 14, PIN_A_P3 = 27, PIN_A_F = 26;
constexpr uint8_t PIN_B_P1 = 25, PIN_B_P2 = 33, PIN_B_P3 = 32, PIN_B_F = 4;
constexpr uint8_t PIN_CORR = 34;
constexpr uint8_t PIN_START = 17;
// Clavier MX (mini-PCB, J5 retourné en V4)
constexpr uint8_t PIN_QT_PLUS = 23, PIN_QT_MOINS = 5, PIN_RESET_MATCH = 19, PIN_RESET_CHRONO = 15;
// Écrans OLED SSD1306 128 × 64, un bus I²C chacun
constexpr uint8_t PIN_SDA_JEU = 21, PIN_SCL_JEU = 22;
constexpr uint8_t PIN_SDA_STATUT = 18, PIN_SCL_STATUT = 16;
constexpr uint8_t ADR_OLED = 0x3C;
// Batterie : pont 100 k / 100 k sur Vin+ (après l'interrupteur), filtré par C2
constexpr uint8_t PIN_BATTERIE = 35;

// ============================== RÈGLES (FIBA par défaut) ==============================
constexpr uint32_t DUREE_QT_MS = 10UL * 60 * 1000;
constexpr uint32_t DUREE_PROLONG_MS = 5UL * 60 * 1000;
constexpr uint8_t NB_QT = 4;                    // au-delà : prolongations P1, P2…
constexpr uint8_t SEUIL_FAUTES = 4;             // FIBA : marqueur posé à la 4e faute d'équipe, les suivantes donnent des lancers francs (affichage inversé)

// ============================== RÉGLAGES ==============================
constexpr uint32_t ANTI_REBOND_MS = 25;
constexpr uint32_t APPUI_LONG_RESET_MS = 2000;  // reset match / reset chrono : à maintenir
constexpr uint32_t DUREE_MESSAGE_MS = 4000;     // dernier message affiché sur l'écran de statut
constexpr float BATT_CALIBRATION = 1.000f;      // tension au multimètre / tension affichée
// Batterie : console allumée, la tension lue est plus basse qu'au repos (consommation + erreur de l'ADC).
// Réglé le 05/12 : pleine (LED bleue) la console lit 4,06 V, une LiPo pleine au repos est à ≈ 4,18 V.
constexpr float BATT_CHUTE_V = 0.12f;           // ajoutée à la tension lue avant la table des % ; affichage plein ≈ 100 %
constexpr uint8_t BATT_DEMARRAGE_S = 3;         // moyenne simple des 3 premières secondes, puis lissage lent
constexpr float BATT_TAU_S = 30.0f;             // constante de temps du lissage (s)
constexpr uint32_t BATT_PAS_MS = 60UL * 1000;   // le % affiché descend d'un point au plus par minute
constexpr uint8_t BATT_REMONTEE_PTS = 5;        // il ne remonte que si l'estimation le dépasse de 5 points…
constexpr uint32_t BATT_REMONTEE_MS = 60UL * 1000;  // …pendant 1 minute (chargeur branché console allumée)
constexpr float BATT_ALERTE_V = 3.50f, BATT_ALERTE_FIN_V = 3.60f;
constexpr uint8_t CANAL_ESPNOW = 1;             // même canal sur le panneau
constexpr uint32_t PERIODE_ENVOI_MS = 250;      // état renvoyé au moins 4 fois par seconde
constexpr uint32_t DELAI_LIAISON_MS = 1500;     // sans accusé du panneau au-delà : liaison perdue
