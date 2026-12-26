#pragma once
#include "match.h"

struct InfosStatut {
  float tension;
  uint8_t pourcent;
  bool battFaible;
  bool liaison;
  const char *message;     // "" si aucun
  const char *maintien;    // appui long en cours (reset), nullptr sinon
  uint8_t progression;     // 0-100
};

bool ecransDemarrer();     // false si un écran ne répond pas
void ecranJeuDessiner(const Match &m, uint32_t now);
void ecranStatutDessiner(const InfosStatut &s, uint32_t now);
void ecransTest(const char *entrees, float tension);
