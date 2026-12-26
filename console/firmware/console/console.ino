// Console de la table de marque basket — ESP32 DevKit 38 broches, carte V4.
// Arduino IDE : carte « ESP32 Dev Module ». Bibliothèques : Adafruit SSD1306 + Adafruit GFX.
// Mise sous tension avec CORR enfoncé : mode test du câblage (nom du bouton appuyé + tension batterie).
#include <stdarg.h>
#include "config.h"
#include "boutons.h"
#include "match.h"
#include "ecrans.h"
#include "batterie.h"
#include "liaison.h"

Bouton bA1(PIN_A_P1), bA2(PIN_A_P2), bA3(PIN_A_P3), bAF(PIN_A_F);
Bouton bB1(PIN_B_P1), bB2(PIN_B_P2), bB3(PIN_B_P3), bBF(PIN_B_F);
Bouton bCorr(PIN_CORR, false), bStart(PIN_START);
Bouton bQtPlus(PIN_QT_PLUS), bQtMoins(PIN_QT_MOINS);
Bouton bResetMatch(PIN_RESET_MATCH, true, APPUI_LONG_RESET_MS), bResetChrono(PIN_RESET_CHRONO, true, APPUI_LONG_RESET_MS);

Bouton *const BOUTONS[] = {&bA1, &bA2, &bA3, &bAF, &bB1, &bB2, &bB3, &bBF,
                           &bCorr, &bStart, &bQtPlus, &bQtMoins, &bResetMatch, &bResetChrono};
const char *const NOMS[] = {"A-P1", "A-P2", "A-P3", "A-F", "B-P1", "B-P2", "B-P3", "B-F",
                            "CORR", "START", "QT+", "QT-", "RST-M", "RST-C"};
constexpr size_t N_BOUTONS = sizeof(BOUTONS) / sizeof(BOUTONS[0]);

Match match;
Batterie batterie;
char message[24] = "";
uint32_t tMessage = 0;
bool modeTest = false, espnowActif = false;

void annoncer(const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(message, sizeof message, fmt, ap);
  va_end(ap);
  tMessage = millis();
  Serial.println(message);
}

static void periode(int8_t sens) {
  char p[6];
  if (match.changerPeriode(sens)) {
    Match::nomPeriode(match.periode(), p, sizeof p);
    annoncer("Periode %s", p);
  } else {
    annoncer(match.enMarche() ? "Pause avant" : "Impossible");
  }
}

static void testCablage(uint32_t now) {
  static uint32_t t = 0;
  if (now - t < 100) return;
  t = now;
  char liste[96] = "";
  for (size_t i = 0; i < N_BOUTONS; i++) {
    if (BOUTONS[i]->enfonce()) {
      strlcat(liste, NOMS[i], sizeof liste);
      strlcat(liste, " ", sizeof liste);
    }
  }
  ecransTest(liste, batterie.tensionInstantanee());   // valeur brute (sans lissage) : pour régler BATT_CALIBRATION
}

// Un seul écran par tour de boucle (~25 ms de transfert I²C chacun) pour garder les boutons réactifs
static void rafraichirEcrans(uint32_t now) {
  static uint32_t tJeu = 0, tStatut = 0, versionAffichee = UINT32_MAX;
  if (match.version() != versionAffichee || now - tJeu >= (match.enMarche() ? 100u : 250u)) {
    ecranJeuDessiner(match, now);
    versionAffichee = match.version();
    tJeu = now;
  } else if (now - tStatut >= 200) {
    InfosStatut s = {batterie.tension(), batterie.pourcent(), batterie.faible(), liaisonPanneauOk(now),
                     now - tMessage < DUREE_MESSAGE_MS ? message : "", nullptr, 0};
    uint32_t hM = bResetMatch.dureeMaintien(now), hC = bResetChrono.dureeMaintien(now);
    if (hM || hC) {
      uint32_t h = hM > hC ? hM : hC;
      s.maintien = hM ? "Reset match..." : "Reset chrono...";
      s.progression = h >= APPUI_LONG_RESET_MS ? 100 : h * 100 / APPUI_LONG_RESET_MS;
    }
    ecranStatutDessiner(s, now);
    tStatut = now;
  }
}

void setup() {
  Serial.begin(115200);
  for (Bouton *b : BOUTONS) b->begin();
  modeTest = bCorr.enfonce();
  batterie.begin();
  delay(300);                                // laisse démarrer les OLED
  if (!ecransDemarrer()) Serial.println("Un ecran OLED ne repond pas");
  match.reinitialiser();
  if (!modeTest) {
    espnowActif = liaisonDemarrer();
    if (!espnowActif) Serial.println("ESP-NOW : echec du demarrage");
  }
  annoncer(modeTest ? "Mode test" : "Pret");
}

void loop() {
  uint32_t now = millis();
  for (Bouton *b : BOUTONS) b->scruter(now);
  batterie.mettreAJour(now);
  if (modeTest) {
    testCablage(now);
    return;
  }

  if (bA1.appui()) { match.marquer(EQ_A, 1); annoncer("A +1"); }
  if (bA2.appui()) { match.marquer(EQ_A, 2); annoncer("A +2"); }
  if (bA3.appui()) { match.marquer(EQ_A, 3); annoncer("A +3"); }
  if (bB1.appui()) { match.marquer(EQ_B, 1); annoncer("B +1"); }
  if (bB2.appui()) { match.marquer(EQ_B, 2); annoncer("B +2"); }
  if (bB3.appui()) { match.marquer(EQ_B, 3); annoncer("B +3"); }
  if (bAF.appui()) { match.faute(EQ_A); annoncer("A faute %u", match.fautes(EQ_A)); }
  if (bBF.appui()) { match.faute(EQ_B); annoncer("B faute %u", match.fautes(EQ_B)); }
  if (bCorr.appui()) {
    char quoi[16];
    if (match.annuler(quoi, sizeof quoi)) annoncer("Annule %s", quoi);
    else annoncer("Rien a annuler");
  }
  if (bStart.appui()) {
    match.basculerChrono(now);
    annoncer(match.enMarche() ? "GO" : match.finPeriode() ? "QT+ d'abord" : "PAUSE");
  }
  if (bQtPlus.appui()) periode(+1);
  if (bQtMoins.appui()) periode(-1);
  if (bResetMatch.appui() || bResetChrono.appui()) annoncer("Maintenir 2 s");
  if (bResetMatch.appuiLong()) { match.reinitialiser(); annoncer("Nouveau match"); }
  if (bResetChrono.appuiLong()) { match.resetChrono(now); annoncer("Chrono remis"); }
  if (match.mettreAJour(now)) {
    char p[6];
    Match::nomPeriode(match.periode(), p, sizeof p);
    annoncer("Fin %s", p);
  }

  if (espnowActif) liaisonMettreAJour(match, batterie.faible(), now);
  rafraichirEcrans(now);
}
