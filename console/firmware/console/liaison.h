#pragma once
#include "match.h"

// ESP-NOW en diffusion vers le panneau : état complet à chaque changement et toutes les PERIODE_ENVOI_MS.
bool liaisonDemarrer();
void liaisonMettreAJour(const Match &m, bool battFaible, uint32_t now);
bool liaisonPanneauOk(uint32_t now);   // accusé reçu du panneau depuis moins de DELAI_LIAISON_MS
