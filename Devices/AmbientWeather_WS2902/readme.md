# Ambient Weather WS-2902 (Fine Offset WH24/WH65/WS69)

Receives the outdoor unit of the Ambient Weather WS-2902 with an ESP32-C3 and a
CC1101 and sends the values to Home Assistant via WiFi. The outdoor unit is made
by Fine Offset. Other stations with a WH24, WH65 or WS69 outdoor unit should
work as well.

**Sensors:** temperature, humidity, wind speed, wind gust, wind direction, rain
total, UV index, illuminance, battery, RSSI, frequency offset

## Usage

1. Create a new device in the ESPHome Device Builder and replace its YAML with
   [`AmbientWeather_WS2902.yml`](AmbientWeather_WS2902.yml). The decoder is
   downloaded from this repository automatically.
2. Make sure `wifi_ssid` and `wifi_password` are set in your ESPHome secrets.
3. Flash the ESP32-C3 and open the log. The station sends about every 16 seconds.
4. Enter the ID from the log as `station_id` to ignore neighbouring stations.
   The ID changes when the batteries are replaced.

## Troubleshooting

| Problem | What to do |
|---------|------------|
| No packets | Check wiring and `frequency` |
| `offset` in the log far from 0 kHz | Add the offset to `frequency` |
| Many `Checksum mismatch` lines | Improve antenna or position |
| Wind and rain do not match the console | Set `model` to `WH24` |

A few `Noise or other device` lines are normal. Rain is a running total, and the
outdoor unit does not send air pressure.

## Test status

- [x] Packets received and decoded from a real station (868 MHz)
- [ ] Values match the console, including wind and rain
- [ ] Runs for 24 hours without interruption

## License

The decoder in `components/ws2902_decoder` is ported from
[rtl_433](https://github.com/merbanan/rtl_433) and licensed under
GPL-2.0-or-later, see the `COPYING` file in that folder.
