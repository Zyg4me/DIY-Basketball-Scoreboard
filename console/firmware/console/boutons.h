#pragma once
#include <Arduino.h>

// Bouton vers GND avec anti-rebond. Un bouton maintenu à la mise sous tension est ignoré jusqu'à son relâchement.
class Bouton {
public:
  Bouton(uint8_t pin, bool pullupInterne = true, uint32_t dureeLong = 0);
  void begin();
  void scruter(uint32_t now);
  bool appui();                               // front d'appui (consommé à la lecture)
  bool appuiLong();                           // maintenu dureeLong (consommé à la lecture)
  bool enfonce() const { return stable_; }
  uint32_t dureeMaintien(uint32_t now) const; // depuis l'appui, 0 si relâché
  uint32_t dureeLong() const { return dureeLong_; }

private:
  uint8_t pin_;
  bool pullup_;
  uint32_t dureeLong_;
  bool brut_ = false, stable_ = false, bloque_ = false, longFait_ = false;
  bool evtAppui_ = false, evtLong_ = false;
  uint32_t tChange_ = 0, tAppui_ = 0;
};
