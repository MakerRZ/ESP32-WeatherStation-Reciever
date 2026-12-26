#pragma once
// SPDX-License-Identifier: GPL-2.0-or-later
// ESPHome component: receives the WS-2902 outdoor unit through one CC1101 in packet mode.

#include <vector>

#include "esphome/core/component.h"
#include "esphome/components/binary_sensor/binary_sensor.h"
#include "esphome/components/cc1101/cc1101.h"
#include "esphome/components/sensor/sensor.h"

#include "ws2902_protocol.h"

namespace esphome {
namespace ws2902_decoder {

class WS2902Decoder : public Component, public cc1101::CC1101Listener {
 public:
  // 0 accepts every station
  void set_station_id(uint8_t id) { this->station_id_ = id; }
  void set_wind_factor(float factor) { this->wind_factor_ = factor; }
  void set_rain_per_tip(float mm) { this->rain_per_tip_ = mm; }
  void set_json_output(bool enabled) { this->json_output_ = enabled; }

  void set_temperature_sensor(sensor::Sensor *s) { this->temperature_ = s; }
  void set_humidity_sensor(sensor::Sensor *s) { this->humidity_ = s; }
  void set_rain_sensor(sensor::Sensor *s) { this->rain_ = s; }
  void set_wind_speed_sensor(sensor::Sensor *s) { this->wind_speed_ = s; }
  void set_wind_gust_sensor(sensor::Sensor *s) { this->wind_gust_ = s; }
  void set_wind_direction_sensor(sensor::Sensor *s) { this->wind_direction_ = s; }
  void set_uv_index_sensor(sensor::Sensor *s) { this->uv_index_ = s; }
  void set_illuminance_sensor(sensor::Sensor *s) { this->illuminance_ = s; }
  void set_rssi_sensor(sensor::Sensor *s) { this->rssi_ = s; }
  void set_frequency_offset_sensor(sensor::Sensor *s) { this->frequency_offset_ = s; }
  void set_battery_low_binary_sensor(binary_sensor::BinarySensor *s) { this->battery_low_ = s; }

  float get_setup_priority() const override { return setup_priority::DATA; }
  void dump_config() override;
  void on_packet(const std::vector<uint8_t> &packet, float freq_offset, float rssi, uint8_t lqi) override;

 protected:
  void print_json_(const Reading &r, float rssi);

  uint8_t station_id_{0};
  float wind_factor_{0.51f};
  float rain_per_tip_{0.254f};
  bool json_output_{false};

  sensor::Sensor *temperature_{nullptr};
  sensor::Sensor *humidity_{nullptr};
  sensor::Sensor *rain_{nullptr};
  sensor::Sensor *wind_speed_{nullptr};
  sensor::Sensor *wind_gust_{nullptr};
  sensor::Sensor *wind_direction_{nullptr};
  sensor::Sensor *uv_index_{nullptr};
  sensor::Sensor *illuminance_{nullptr};
  sensor::Sensor *rssi_{nullptr};
  sensor::Sensor *frequency_offset_{nullptr};
  binary_sensor::BinarySensor *battery_low_{nullptr};
};

}  // namespace ws2902_decoder
}  // namespace esphome
