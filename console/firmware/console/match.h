#pragma once
#include <Arduino.h>

enum Equipe : uint8_t { EQ_A = 0, EQ_B = 1 };

// État du match, chrono décompté et historique : CORR annule la dernière action (points, faute, période, reset chrono).
class Match {
public:
  void reinitialiser();
  void marquer(Equipe e, uint8_t points);
  void faute(Equipe e);
  bool annuler(char *quoi, size_t n);       // false si rien à annuler ; quoi = description de l'action annulée
  bool changerPeriode(int8_t sens);         // refusé chrono en marche
  void resetChrono(uint32_t now);
  void basculerChrono(uint32_t now);        // START / PAUSE
  bool mettreAJour(uint32_t now);           // true au moment où la période se termine

  uint16_t score(Equipe e) const { return score_[e]; }
  uint8_t fautes(Equipe e) const { return fautes_[e]; }
  uint8_t periode() const { return periode_; }
  bool enMarche() const { return enMarche_; }
  bool finPeriode() const { return fin_; }
  uint32_t restantMs(uint32_t now) const;
  uint32_t version() const { return version_; }   // change à chaque modification (envoi et affichage immédiats)

  static uint32_t dureePeriode(uint8_t p);
  static void nomPeriode(uint8_t p, char *buf, size_t n);   // « Q1 »… « Q4 », puis « P1 »…

private:
  enum Type : uint8_t { ACT_POINTS, ACT_FAUTE, ACT_PERIODE, ACT_CHRONO };
  struct Action {
    Type type;
    uint8_t equipe, valeur, periodeAvant;
    uint8_t fautesAvant[2];
    uint32_t restantAvant;
  };
  static constexpr uint8_t HISTO = 64;
  Action histo_[HISTO];
  uint8_t nHisto_ = 0, tete_ = 0;
  void empiler(Type t, uint8_t equipe, uint8_t valeur, uint32_t restant);

  uint16_t score_[2] = {0, 0};
  uint8_t fautes_[2] = {0, 0};
  uint8_t periode_ = 1;
  bool enMarche_ = false, fin_ = false;
  uint32_t restantArret_ = 0;   // temps restant chrono arrêté (ou au dernier départ) ; fixé par reinitialiser()
  uint32_t tDepart_ = 0;
  uint32_t version_ = 0;
};
