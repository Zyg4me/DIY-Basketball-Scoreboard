#pragma once
#include <Arduino.h>

// Mesure LiPo 1S sur GPIO35 (pont ÷2).
// - Une mesure par seconde : 64 lectures, on écarte les 8 plus basses et les 8 plus hautes (pics du Wi-Fi, des écrans).
// - Lissage lent (constante de temps BATT_TAU_S) : la tension suit la décharge, pas les à-coups de consommation.
// - % estimé par la table LiPo au repos, après compensation de la chute sous charge (BATT_CHUTE_V).
// - % affiché : fixé au démarrage, puis il ne fait que descendre, d'un point à la fois et au plus un point par
//   BATT_PAS_MS. Il ne remonte que si l'estimation le dépasse nettement et durablement (chargeur branché console allumée).
class Batterie {
public:
  void begin();
  void mettreAJour(uint32_t now);
  float tension() const { return v_; }              // tension mesurée (lissée, sous charge)
  float tensionInstantanee() const { return vInst_; }
  uint8_t pourcent() const { return pct_; }         // valeur affichée, régulière
  bool faible() const { return faible_; }

private:
  float mesurer();
  float v_ = 0, vInst_ = 0, vDemarrage_ = 0;
  uint8_t pct_ = 0;
  uint8_t nDemarrage_ = 0;
  bool faible_ = false, init_ = false, affiche_ = false;
  uint32_t tMesure_ = 0, tPas_ = 0, tRemontee_ = 0;
};
