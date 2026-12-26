#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "ecrans.h"
#include "config.h"

// Écran JEU (centre, rangée arrière) : chrono, période, scores, fautes. Écran STATUT : batterie, liaison, messages.
static Adafruit_SSD1306 jeu(128, 64, &Wire, -1);
static Adafruit_SSD1306 statut(128, 64, &Wire1, -1);
static bool okJeu = false, okStatut = false;

static void centrer(Adafruit_SSD1306 &d, const char *t, int16_t y) {
  int16_t x1, y1;
  uint16_t w, h;
  d.getTextBounds(t, 0, y, &x1, &y1, &w, &h);
  d.setCursor((128 - w) / 2, y);
  d.print(t);
}

static void aDroite(Adafruit_SSD1306 &d, const char *t, int16_t y) {
  int16_t x1, y1;
  uint16_t w, h;
  d.getTextBounds(t, 0, y, &x1, &y1, &w, &h);
  d.setCursor(128 - w, y);
  d.print(t);
}

// MM:SS au-dessus d'une minute (seconde entamée affichée), SS.d en dessous
static void formatChrono(uint32_t ms, char *buf, size_t n) {
  if (ms >= 60000) {
    unsigned s = (ms + 999) / 1000;
    snprintf(buf, n, "%02u:%02u", s / 60, s % 60);
  } else {
    unsigned d = ms / 100;
    snprintf(buf, n, "%u.%u", d / 10, d % 10);
  }
}

bool ecransDemarrer() {
  Wire.begin(PIN_SDA_JEU, PIN_SCL_JEU);
  Wire1.begin(PIN_SDA_STATUT, PIN_SCL_STATUT);
  okJeu = jeu.begin(SSD1306_SWITCHCAPVCC, ADR_OLED, true, false);       // bus déjà démarrés sur nos broches
  okStatut = statut.begin(SSD1306_SWITCHCAPVCC, ADR_OLED, true, false);
  Wire.setClock(400000);
  Wire1.setClock(400000);
  for (Adafruit_SSD1306 *d : {&jeu, &statut}) {
    d->clearDisplay();
    d->setTextColor(SSD1306_WHITE);
    d->display();
  }
  return okJeu && okStatut;
}

void ecranJeuDessiner(const Match &m, uint32_t now) {
  if (!okJeu) return;
  Adafruit_SSD1306 &d = jeu;
  char buf[16], per[6];
  bool cligne = (now / 500) % 2;
  d.clearDisplay();
  // chrono en grand, clignotant en fin de période
  d.setTextSize(3);
  formatChrono(m.restantMs(now), buf, sizeof buf);
  if (!(m.finPeriode() && cligne)) centrer(d, buf, 0);
  // équipes, période, pause
  d.setTextSize(1);
  d.setCursor(0, 28);
  d.print('A');
  aDroite(d, "B", 28);
  Match::nomPeriode(m.periode(), per, sizeof per);
  if (m.finPeriode()) snprintf(buf, sizeof buf, "FIN %s", per);
  else if (!m.enMarche() && cligne) snprintf(buf, sizeof buf, "%s  PAUSE", per);
  else snprintf(buf, sizeof buf, "%s", per);
  centrer(d, buf, 28);
  // scores
  d.setTextSize(2);
  snprintf(buf, sizeof buf, "%u", m.score(EQ_A));
  d.setCursor(0, 39);
  d.print(buf);
  snprintf(buf, sizeof buf, "%u", m.score(EQ_B));
  aDroite(d, buf, 39);
  centrer(d, "-", 39);
  // fautes d'équipe, inversées à partir du seuil de pénalité
  d.setTextSize(1);
  for (uint8_t e = 0; e < 2; e++) {
    uint8_t f = m.fautes((Equipe)e);
    bool penalite = f >= SEUIL_FAUTES;
    d.setTextColor(penalite ? SSD1306_BLACK : SSD1306_WHITE, penalite ? SSD1306_WHITE : SSD1306_BLACK);
    snprintf(buf, sizeof buf, "F%u", f);
    if (e == EQ_A) {
      d.setCursor(0, 57);
      d.print(buf);
    } else {
      aDroite(d, buf, 57);
    }
  }
  d.setTextColor(SSD1306_WHITE);
  d.display();
}

void ecranStatutDessiner(const InfosStatut &s, uint32_t now) {
  if (!okStatut) return;
  Adafruit_SSD1306 &d = statut;
  char buf[24];
  bool cligne = (now / 500) % 2;
  d.clearDisplay();
  // batterie : icône, %, tension
  d.drawRect(0, 0, 22, 10, SSD1306_WHITE);
  d.fillRect(22, 3, 2, 4, SSD1306_WHITE);
  d.fillRect(2, 2, 18 * s.pourcent / 100, 6, SSD1306_WHITE);
  d.setTextSize(1);
  snprintf(buf, sizeof buf, "%3u%%  %.2f V", s.pourcent, s.tension);
  d.setCursor(30, 1);
  d.print(buf);
  // alerte batterie, sinon état de la liaison
  if (s.battFaible && cligne) {
    d.fillRect(0, 12, 128, 10, SSD1306_WHITE);
    d.setTextColor(SSD1306_BLACK);
    centrer(d, "BATTERIE FAIBLE", 13);
    d.setTextColor(SSD1306_WHITE);
  } else {
    d.setCursor(0, 13);
    d.print(s.liaison ? "Panneau : OK" : "Panneau : --");
  }
  // dernier message (grand s'il tient sur la largeur)
  if (*s.message) {
    d.setTextSize(strlen(s.message) <= 10 ? 2 : 1);
    centrer(d, s.message, 28);
    d.setTextSize(1);
  }
  // appui long en cours
  if (s.maintien) {
    centrer(d, s.maintien, 46);
    d.drawRect(0, 56, 128, 8, SSD1306_WHITE);
    d.fillRect(2, 58, 124 * s.progression / 100, 4, SSD1306_WHITE);
  }
  d.display();
}

void ecransTest(const char *entrees, float tension) {
  if (okJeu) {
    jeu.clearDisplay();
    jeu.setTextSize(1);
    jeu.setCursor(0, 0);
    jeu.print("TEST CABLAGE");
    jeu.setCursor(0, 16);
    jeu.print(entrees);
    jeu.display();
  }
  if (okStatut) {
    statut.clearDisplay();
    statut.setTextSize(1);
    statut.setCursor(0, 0);
    statut.print("TEST CABLAGE");
    statut.setCursor(0, 16);
    statut.printf("Batterie %.3f V", tension);
    statut.setCursor(0, 34);
    statut.print("Appuie sur un bouton :");
    statut.setCursor(0, 44);
    statut.print("son nom s'affiche");
    statut.setCursor(0, 54);
    statut.print("sur l'autre ecran");
    statut.display();
  }
}
