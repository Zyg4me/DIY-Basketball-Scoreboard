#include "batterie.h"
#include "config.h"

// Tension LiPo au repos tous les 5 % : TABLE_V[i] ↔ i × 5 %
static const float TABLE_V[] = {3.27f, 3.61f, 3.69f, 3.71f, 3.73f, 3.75f, 3.77f, 3.79f, 3.80f, 3.82f, 3.84f,
                                3.85f, 3.87f, 3.91f, 3.95f, 3.98f, 4.02f, 4.08f, 4.11f, 4.15f, 4.20f};
static constexpr int N_TABLE = sizeof(TABLE_V) / sizeof(TABLE_V[0]);

static float pourcentLiPo(float v) {
  if (v <= TABLE_V[0]) return 0;
  for (int i = 1; i < N_TABLE; i++)
    if (v < TABLE_V[i]) return (i - 1) * 5 + 5 * (v - TABLE_V[i - 1]) / (TABLE_V[i] - TABLE_V[i - 1]);
  return 100;
}

void Batterie::begin() { analogSetPinAttenuation(PIN_BATTERIE, ADC_11db); }

// Moyenne tronquée de 64 lectures (les 8 plus basses et les 8 plus hautes écartées)
float Batterie::mesurer() {
  constexpr int N = 64, ECART = 8;
  uint16_t l[N];
  for (int i = 0; i < N; i++) l[i] = analogReadMilliVolts(PIN_BATTERIE);
  for (int i = 1; i < N; i++) {                    // tri par insertion : 64 valeurs, négligeable
    uint16_t x = l[i];
    int j = i - 1;
    while (j >= 0 && l[j] > x) { l[j + 1] = l[j]; j--; }
    l[j + 1] = x;
  }
  uint32_t somme = 0;
  for (int i = ECART; i < N - ECART; i++) somme += l[i];
  return somme / float(N - 2 * ECART) / 1000.0f * 2.0f * BATT_CALIBRATION;
}

void Batterie::mettreAJour(uint32_t now) {
  if (init_ && now - tMesure_ < 1000) return;
  tMesure_ = now;
  vInst_ = mesurer();

  // Démarrage : moyenne simple des premières secondes (écrans et liaison viennent de démarrer)
  if (nDemarrage_ < BATT_DEMARRAGE_S) {
    vDemarrage_ += vInst_;
    nDemarrage_++;
    v_ = vDemarrage_ / nDemarrage_;
  } else {
    v_ += (vInst_ - v_) / BATT_TAU_S;              // filtre du 1er ordre, pas de 1 s
  }
  init_ = true;

  float estime = pourcentLiPo(v_ + BATT_CHUTE_V);
  if (!affiche_) {                                 // pendant le démarrage, l'affichage suit l'estimation
    pct_ = (uint8_t)(estime + 0.5f);
    if (nDemarrage_ >= BATT_DEMARRAGE_S) { affiche_ = true; tPas_ = tRemontee_ = now; }
  } else {
    // Descente : un point à la fois, au plus un par BATT_PAS_MS, et seulement si l'estimation est franchement en dessous
    if (estime < pct_ - 0.5f && pct_ > 0 && now - tPas_ >= BATT_PAS_MS) { pct_--; tPas_ = now; }
    // Remontée (chargeur branché console allumée) : seulement si l'écart dure
    if (estime >= pct_ + BATT_REMONTEE_PTS) {
      if (now - tRemontee_ >= BATT_REMONTEE_MS) { pct_ = (uint8_t)(estime + 0.5f); tPas_ = tRemontee_ = now; }
    } else {
      tRemontee_ = now;
    }
  }

  if (!faible_ && v_ < BATT_ALERTE_V) faible_ = true;
  else if (faible_ && v_ > BATT_ALERTE_FIN_V) faible_ = false;
}
