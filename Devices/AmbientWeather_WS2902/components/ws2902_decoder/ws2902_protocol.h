#pragma once
// SPDX-License-Identifier: GPL-2.0-or-later
// Fine Offset WH24 / WH65 / WS69 protocol, used by the Ambient Weather WS-2902.
// Ported from rtl_433, src/devices/fineoffset.c. No ESPHome dependencies.
//
// Payload after the sync word 2D D4:
//   FF II DD VT TT HH WW GG RR RR UU UU LL LL LL CC BB

#include <cmath>
#include <cstdint>

namespace esphome {
namespace ws2902_decoder {

static constexpr int FRAME_BYTES = 17;
static constexpr uint8_t FAMILY_CODE = 0x24;

enum class Result { OK, OTHER_FAMILY, BAD_CHECKSUM };

// Invalid values are NAN.
struct Reading {
  uint8_t station_id{0};
  bool battery_low{false};
  float temperature{NAN};     // °C
  float humidity{NAN};        // %
  float wind_direction{NAN};  // °
  float wind_speed{NAN};      // m/s
  float wind_gust{NAN};       // m/s
  float rain{NAN};            // mm, running total
  float uv_index{NAN};
  float illuminance{NAN};  // lx
};

// CRC-8, polynomial 0x31, initial value 0x00
inline uint8_t crc8(const uint8_t *data, int len) {
  uint8_t crc = 0;
  for (int i = 0; i < len; i++) {
    crc ^= data[i];
    for (int bit = 0; bit < 8; bit++)
      crc = (crc & 0x80) ? (uint8_t) ((crc << 1) ^ 0x31) : (uint8_t) (crc << 1);
  }
  return crc;
}

inline Result decode(const uint8_t *b, float wind_factor, float rain_per_tip, Reading &r) {
  if (b[0] != FAMILY_CODE)
    return Result::OTHER_FAMILY;

  uint8_t sum = 0;
  for (int i = 0; i < 16; i++)
    sum += b[i];
  if (crc8(b, 15) != b[15] || sum != b[16])
    return Result::BAD_CHECKSUM;

  const int direction = b[2] | (b[3] & 0x80) << 1;
  const int temperature = (b[3] & 0x07) << 8 | b[4];
  const int wind = b[6] | (b[3] & 0x10) << 4;
  const int rain = b[8] << 8 | b[9];
  const int uv = b[10] << 8 | b[11];
  const int32_t light = (int32_t) b[12] << 16 | b[13] << 8 | b[14];

  r.station_id = b[1];
  r.battery_low = (b[3] & 0x08) != 0;
  if (temperature != 0x7FF)
    r.temperature = (temperature - 400) * 0.1f;
  if (b[5] != 0xFF)
    r.humidity = b[5];
  if (direction != 0x1FF)
    r.wind_direction = direction;
  if (wind != 0x1FF)
    r.wind_speed = wind * 0.125f * wind_factor;
  if (b[7] != 0xFF)
    r.wind_gust = b[7] * wind_factor;
  r.rain = rain * rain_per_tip;
  if (uv != 0xFFFF) {
    static const int LIMITS[] = {432, 851, 1210, 1570, 2017, 2450, 2761, 3100, 3512, 3918, 4277, 4650, 5029};
    int index = 0;
    while (index < 13 && LIMITS[index] < uv)
      index++;
    r.uv_index = index;
  }
  if (light != 0xFFFFFF)
    r.illuminance = light * 0.1f;
  return Result::OK;
}

}  // namespace ws2902_decoder
}  // namespace esphome
