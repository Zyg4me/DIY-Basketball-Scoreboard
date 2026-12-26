#include "boutons.h"
#include "config.h"

Bouton::Bouton(uint8_t pin, bool pullupInterne, uint32_t dureeLong)
  : pin_(pin), pullup_(pullupInterne), dureeLong_(dureeLong) {}

void Bouton::begin() {
  pinMode(pin_, pullup_ ? INPUT_PULLUP : INPUT);
  delay(1);
  brut_ = stable_ = digitalRead(pin_) == LOW;
  bloque_ = stable_;
}

void Bouton::scruter(uint32_t now) {
  bool b = digitalRead(pin_) == LOW;
  if (b != brut_) {
    brut_ = b;
    tChange_ = now;
  }
  if (b != stable_ && now - tChange_ >= ANTI_REBOND_MS) {
    stable_ = b;
    if (stable_) {
      tAppui_ = now;
      longFait_ = false;
      if (!bloque_) evtAppui_ = true;
    } else {
      bloque_ = false;
    }
  }
  if (stable_ && !bloque_ && dureeLong_ && !longFait_ && now - tAppui_ >= dureeLong_) {
    longFait_ = true;
    evtLong_ = true;
  }
}

bool Bouton::appui() {
  bool e = evtAppui_;
  evtAppui_ = false;
  return e;
}

bool Bouton::appuiLong() {
  bool e = evtLong_;
  evtLong_ = false;
  return e;
}

uint32_t Bouton::dureeMaintien(uint32_t now) const {
  return (stable_ && !bloque_ && !longFait_) ? now - tAppui_ : 0;
}
