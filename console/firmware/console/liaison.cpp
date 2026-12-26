#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include "liaison.h"
#include "config.h"
#include "protocole.h"

static const uint8_t DIFFUSION[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
static uint32_t seq_ = 0, versionEnvoyee_ = UINT32_MAX, tEnvoi_ = 0;
static volatile uint32_t tAccuse_ = 0;   // écrit par la tâche Wi-Fi
static volatile bool accuseRecu_ = false;

static void reception(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  if (len != sizeof(MsgAccuse)) return;
  MsgAccuse a;
  memcpy(&a, data, sizeof a);
  if (a.magique != PROTO_MAGIQUE || a.version != PROTO_VERSION || a.type != MSG_ACCUSE) return;
  if (crc16((const uint8_t *)&a, offsetof(MsgAccuse, crc)) != a.crc) return;
  tAccuse_ = millis();
  accuseRecu_ = true;
}

bool liaisonDemarrer() {
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  esp_wifi_set_channel(CANAL_ESPNOW, WIFI_SECOND_CHAN_NONE);
  if (esp_now_init() != ESP_OK) return false;
  esp_now_register_recv_cb(reception);
  esp_now_peer_info_t pair = {};
  memcpy(pair.peer_addr, DIFFUSION, 6);
  pair.channel = CANAL_ESPNOW;
  pair.ifidx = WIFI_IF_STA;
  pair.encrypt = false;
  return esp_now_add_peer(&pair) == ESP_OK;
}

void liaisonMettreAJour(const Match &m, bool battFaible, uint32_t now) {
  if (m.version() == versionEnvoyee_ && now - tEnvoi_ < PERIODE_ENVOI_MS) return;
  MsgEtat e = {};
  e.magique = PROTO_MAGIQUE;
  e.version = PROTO_VERSION;
  e.type = MSG_ETAT;
  e.seq = ++seq_;
  e.score[0] = m.score(EQ_A);
  e.score[1] = m.score(EQ_B);
  e.fautes[0] = m.fautes(EQ_A);
  e.fautes[1] = m.fautes(EQ_B);
  e.periode = m.periode();
  e.drapeaux = (m.enMarche() ? ETAT_CHRONO_EN_MARCHE : 0) | (m.finPeriode() ? ETAT_FIN_PERIODE : 0) |
               (battFaible ? ETAT_BATTERIE_FAIBLE : 0);
  e.chrono_ms = m.restantMs(now);
  e.crc = crc16((const uint8_t *)&e, offsetof(MsgEtat, crc));
  esp_now_send(DIFFUSION, (const uint8_t *)&e, sizeof e);
  versionEnvoyee_ = m.version();
  tEnvoi_ = now;
}

bool liaisonPanneauOk(uint32_t now) {
  uint32_t t = tAccuse_;
  return accuseRecu_ && (int32_t)(now - t) < (int32_t)DELAI_LIAISON_MS;
}
