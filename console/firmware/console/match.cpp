#include "match.h"
#include "config.h"

uint32_t Match::dureePeriode(uint8_t p) { return p <= NB_QT ? DUREE_QT_MS : DUREE_PROLONG_MS; }

void Match::nomPeriode(uint8_t p, char *buf, size_t n) {
  if (p <= NB_QT) snprintf(buf, n, "Q%u", (unsigned)p);
  else snprintf(buf, n, "P%u", (unsigned)(p - NB_QT));
}

void Match::reinitialiser() {
  score_[0] = score_[1] = 0;
  fautes_[0] = fautes_[1] = 0;
  periode_ = 1;
  enMarche_ = fin_ = false;
  restantArret_ = dureePeriode(1);
  nHisto_ = 0;
  version_++;
}

uint32_t Match::restantMs(uint32_t now) const {
  if (!enMarche_) return restantArret_;
  uint32_t ecoule = now - tDepart_;
  return ecoule >= restantArret_ ? 0 : restantArret_ - ecoule;
}

bool Match::mettreAJour(uint32_t now) {
  if (!enMarche_ || restantMs(now) > 0) return false;
  enMarche_ = false;
  restantArret_ = 0;
  fin_ = true;
  version_++;
  return true;
}

void Match::basculerChrono(uint32_t now) {
  if (enMarche_) {
    restantArret_ = restantMs(now);
    enMarche_ = false;
  } else if (restantArret_ > 0) {
    tDepart_ = now;
    enMarche_ = true;
  } else {
    return;                                   // période terminée : passer à la suivante (QT+1)
  }
  version_++;
}

void Match::empiler(Type t, uint8_t equipe, uint8_t valeur, uint32_t restant) {
  histo_[tete_] = {t, equipe, valeur, periode_, {fautes_[0], fautes_[1]}, restant};
  tete_ = (tete_ + 1) % HISTO;
  if (nHisto_ < HISTO) nHisto_++;             // historique plein : la plus ancienne action est écrasée
}

void Match::marquer(Equipe e, uint8_t points) {
  empiler(ACT_POINTS, e, points, 0);
  score_[e] += points;
  version_++;
}

void Match::faute(Equipe e) {
  empiler(ACT_FAUTE, e, 1, 0);
  if (fautes_[e] < 99) fautes_[e]++;
  version_++;
}

bool Match::changerPeriode(int8_t sens) {
  int p = periode_ + sens;
  if (enMarche_ || p < 1 || p > 9) return false;
  empiler(ACT_PERIODE, 0, 0, restantArret_);
  if (p <= NB_QT) fautes_[0] = fautes_[1] = 0;   // FIBA : remises à zéro à chaque quart-temps, les prolongations comptent comme le 4e
  periode_ = p;
  restantArret_ = dureePeriode(p);
  fin_ = false;
  version_++;
  return true;
}

void Match::resetChrono(uint32_t now) {
  empiler(ACT_CHRONO, 0, 0, restantMs(now));
  enMarche_ = fin_ = false;
  restantArret_ = dureePeriode(periode_);
  version_++;
}

bool Match::annuler(char *quoi, size_t n) {
  if (!nHisto_) return false;
  tete_ = (tete_ + HISTO - 1) % HISTO;
  nHisto_--;
  const Action &a = histo_[tete_];
  char eq = a.equipe == EQ_A ? 'A' : 'B';
  switch (a.type) {
    case ACT_POINTS:
      score_[a.equipe] -= a.valeur;
      snprintf(quoi, n, "%c +%u", eq, (unsigned)a.valeur);
      break;
    case ACT_FAUTE:
      fautes_[a.equipe] = a.fautesAvant[a.equipe];
      snprintf(quoi, n, "%c faute", eq);
      break;
    case ACT_PERIODE:
    case ACT_CHRONO:                          // retour exact à l'état d'avant, chrono arrêté
      enMarche_ = false;
      periode_ = a.periodeAvant;
      restantArret_ = a.restantAvant;
      fautes_[0] = a.fautesAvant[0];
      fautes_[1] = a.fautesAvant[1];
      fin_ = restantArret_ == 0;
      snprintf(quoi, n, a.type == ACT_PERIODE ? "periode" : "reset chrono");
      break;
  }
  version_++;
  return true;
}
