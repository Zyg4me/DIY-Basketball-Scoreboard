#pragma once
#include <stdint.h>
#include <stddef.h>

// Messages ESP-NOW console ↔ panneau. À copier tel quel dans le firmware du panneau.
// La console diffuse l'état complet (à chaque changement + toutes les 250 ms) ; le panneau répond par un accusé.
constexpr uint16_t PROTO_MAGIQUE = 0xBA5C;
constexpr uint8_t PROTO_VERSION = 1;
enum : uint8_t { MSG_ETAT = 1, MSG_ACCUSE = 2 };
enum : uint8_t { ETAT_CHRONO_EN_MARCHE = 1 << 0, ETAT_FIN_PERIODE = 1 << 1, ETAT_BATTERIE_FAIBLE = 1 << 2 };

struct __attribute__((packed)) MsgEtat {
  uint16_t magique;
  uint8_t version;
  uint8_t type;             // MSG_ETAT
  uint32_t seq;
  uint16_t score[2];        // 0 = équipe A (gauche), 1 = équipe B
  uint8_t fautes[2];        // fautes d'équipe de la période
  uint8_t periode;          // 1-4, puis 5 = 1re prolongation…
  uint8_t drapeaux;         // ETAT_*
  uint32_t chrono_ms;       // temps restant au moment de l'envoi
  uint16_t crc;             // CRC-16/CCITT de tout ce qui précède
};

struct __attribute__((packed)) MsgAccuse {
  uint16_t magique;
  uint8_t version;
  uint8_t type;             // MSG_ACCUSE
  uint32_t seq;             // numéro du dernier état reçu
  uint16_t crc;
};

inline uint16_t crc16(const uint8_t *d, size_t n) {
  uint16_t c = 0xFFFF;
  while (n--) {
    c ^= (uint16_t)(*d++) << 8;
    for (int i = 0; i < 8; i++) c = (c & 0x8000) ? (c << 1) ^ 0x1021 : c << 1;
  }
  return c;
}
