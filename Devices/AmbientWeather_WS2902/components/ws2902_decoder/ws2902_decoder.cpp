// SPDX-License-Identifier: GPL-2.0-or-later
#include "ws2902_decoder.h"

#include <cmath>
#include <cstdio>
#include <string>

#include "esphome/core/helpers.h"
#include "esphome/core/log.h"

// format_hex_pretty moved to this header in newer ESPHome versions
#if __has_include("esphome/core/alloc_helpers.h")
#include "esphome/core/alloc_helpers.h"
#endif

namespace esphome {
namespace ws2902_decoder {

static const char *const TAG = "ws2902";

static void publish_value(sensor::Sensor *s, float value) {
  if (s != nullptr && !std::isnan(value))
    s->publish_state(value);
}

static void add_json(std::string &line, const char *key, float value, int decimals) {
  char buf[48];
  if (std::isnan(value)) {
    snprintf(buf, sizeof(buf), ",\"%s\":null", key);
  } else {
    snprintf(buf, sizeof(buf), ",\"%s\":%.*f", key, decimals, value);
  }
  line += buf;
}

void WS2902Decoder::print_json_(const Reading &r, float rssi) {
  std::string line = "{\"model\":\"ws2902\"";
  add_json(line, "id", r.station_id, 0);
  add_json(line, "temperature", r.temperature, 1);
  add_json(line, "humidity", r.humidity, 0);
  add_json(line, "rain", r.rain, 1);
  add_json(line, "wind_speed", r.wind_speed, 1);
  add_json(line, "wind_gust", r.wind_gust, 1);
  add_json(line, "wind_direction", r.wind_direction, 0);
  add_json(line, "uv_index", r.uv_index, 1);
  add_json(line, "illuminance", r.illuminance, 0);
  line += r.battery_low ? ",\"battery_low\":true" : ",\"battery_low\":false";
  add_json(line, "rssi", rssi, 1);
  line += "}";
  printf("%s\n", line.c_str());
  fflush(stdout);
}

void WS2902Decoder::dump_config() {
  ESP_LOGCONFIG(TAG, "WS-2902 decoder:");
  if (this->station_id_ == 0) {
    ESP_LOGCONFIG(TAG, "  Station ID: any");
  } else {
    ESP_LOGCONFIG(TAG, "  Station ID: %u", this->station_id_);
  }
  ESP_LOGCONFIG(TAG, "  Wind factor: %.2f", this->wind_factor_);
  ESP_LOGCONFIG(TAG, "  Rain per tip: %.3f mm", this->rain_per_tip_);
  ESP_LOGCONFIG(TAG, "  JSON output: %s", YESNO(this->json_output_));
}

void WS2902Decoder::on_packet(const std::vector<uint8_t> &packet, float freq_offset, float rssi, uint8_t lqi) {
  if (packet.size() < FRAME_BYTES)
    return;

  ESP_LOGD(TAG, "Raw: %s, %.0f dBm, offset %.1f kHz", format_hex_pretty(packet.data(), FRAME_BYTES).c_str(), rssi,
           freq_offset / 1000.0f);

  Reading r;
  switch (decode(packet.data(), this->wind_factor_, this->rain_per_tip_, r)) {
    case Result::OTHER_FAMILY:
      ESP_LOGD(TAG, "Noise or other device (family 0x%02X), ignored", packet[0]);
      return;
    case Result::BAD_CHECKSUM:
      ESP_LOGD(TAG, "Checksum mismatch, packet dropped");
      return;
    case Result::OK:
      break;
  }

  if (this->station_id_ != 0 && r.station_id != this->station_id_) {
    ESP_LOGI(TAG, "Station ID %u, other station, ignored", r.station_id);
    return;
  }
  ESP_LOGI(TAG, "Station ID %u, %.0f dBm, LQI %u", r.station_id, rssi, lqi);

  if (this->json_output_)
    this->print_json_(r, rssi);

  publish_value(this->temperature_, r.temperature);
  publish_value(this->humidity_, r.humidity);
  publish_value(this->rain_, r.rain);
  publish_value(this->wind_speed_, r.wind_speed);
  publish_value(this->wind_gust_, r.wind_gust);
  publish_value(this->wind_direction_, r.wind_direction);
  publish_value(this->uv_index_, r.uv_index);
  publish_value(this->illuminance_, r.illuminance);
  publish_value(this->rssi_, rssi);
  publish_value(this->frequency_offset_, freq_offset / 1000.0f);
  if (this->battery_low_ != nullptr)
    this->battery_low_->publish_state(r.battery_low);
}

}  // namespace ws2902_decoder
}  // namespace esphome
