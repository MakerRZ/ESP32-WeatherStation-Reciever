# A custom weather station receiver based on an ESP32 chip

## Introduction
Having a own weather station outside is great. The current weather readings are shown neatly on an indoor display. So far, so good!
But isn’t that a bit boring?   

Wouldn't it be great to 
- integrate weather data into your own smart home (e.g., Home Assistant)?
- Or to use the weather data as an MQTT payload?
- Or even to send the weather data to your own Zigbee or Thread network?

And all of that without a third-party cloud service — and at no extra cost? That would be so awesome!

This project was launched to address this challenge.

## Project Overview
Many, if not all, weather stations transmit weather data via radio waves. These signals are broadcast, and any compatible receiver can pick them up. This allows the data to be displayed, for example, on an indoor screen. 

To use the weather data in a different way, you’ll need to build your own receiver. There are various approaches to this, but this project aims to use the data in a smart home setup. To make this accessible even to less experienced hobbyists, the project is designed to be as simple and inexpensive as possible.   

<img width="1242" height="589" alt="Project01" src="https://github.com/user-attachments/assets/a9864d89-8fa9-4f1a-88d0-481c7845dbb2" />

By the end of 2026, a custom receiver can be built for a few specific weather stations:

- Bresser 6-in-1 ([info](https://www.bresser.com/p/bresser-wi-fi-colour-weather-station-with-5-in-1-professional-sensor-7002580))
- Vevor 7-in-1 ([info](https://www.vevor.com/weather-station-c_12074/vevor-7-in-1-wi-fi-weather-station-7-5-in-color-display-home-weather-station-indoor-outdoor-with-solar-wireless-outdoor-sensor-alarm-alerts-for-temperature-humidity-wind-speed-direction-rain-p_010918829979))
- Infactory Wireless Sensor Wetterstation (sold in Germany by [Pearl](https://www.pearl.de/a-NC3982-3041.shtml))
- Ambient Weather WS-2902 (Fine Offset WH24/WH65/WS69) ([info](Devices/AmbientWeather_WS2902/readme.md))

(More may follow)

## Basic Requirements
- Your own weather station (see above)
- A basic understanding of how to use ESPhome ([more info](https://esphome.io/))
- A desire to tinker and solder

# Shopping list
- ESP32 - Chip  
(Any ESP32 should work. We've had good results with a Lolin ESP32-C3. If you plan to use Zigbee or Thread, you'll need an ESP32-C6.) 
- CC1101 - Radio-Chip
- bme280









## Credits & Acknowledgements

This project builds upon the excellent work and contributions of other developers and open-source projects.

Special thanks to:

- **[Martin-Laclaustra](https://github.com/Martin-Laclaustra)** – For developing the original BresserWeatherSensorReceiver library.
- **[RTL_433 - project](https://github.com/merbanan/rtl_433)** - without them, this project would not have been possible
- **[Parrel](https://github.com/parrel/esphome-vevor-7in1)** – For further development and adaptation of the receiver library for ESP32 and ESPHome.

Thank you to all developers and contributors who make their work available to the open-source community. Their contributions provide a valuable foundation for projects like this one.
