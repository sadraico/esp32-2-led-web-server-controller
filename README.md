# ESP32 2-LEDs Web Server Controller  | 2026 | ArduinoDroid

A simple ESP32 project that lets you control 2 LEDs from a browser using a built-in web server.

![](https://github.com/sadraico/esp32-2-led-web-server-controller/blob/main/images/Screenshot_20260724-003419%20(1).png). 

## Overview

This project turns the ESP32 into a Wi‑Fi access point and hosts a small web page with buttons to switch two LEDs ON and OFF.

It is designed for the **ESP32 DevKit V1** and uses:
- GPIO 18 for LED 1
- GPIO 19 for LED 2

These are safe output pins on the DevKit V1.

## Features

- Control 2 LEDs from a web browser
- Runs in Access Point mode
- No router needed
- Simple and lightweight code
- Works well with ESP32 DevKit V1

## Hardware Required

- ESP32 DevKit V1
- 2 LEDs
- 2 resistors (220Ω to 330Ω)
- Breadboard
- Jumper wires

## Wiring

- GPIO 18 → resistor → LED 1 anode (+)
- LED 1 cathode (–) → breadboard negative rail (–)
- GPIO 19 → resistor → LED 2 anode (+)
- LED 2 cathode (–) → breadboard negative rail (–)
- ESP32 GND → breadboard negative rail (–)

## Power

The ESP32 is powered through the micro USB port using a 5V supply.  
That power is used by the board itself, and the LEDs share the same ground through the ESP32 GND pin.

## Important Pin Notes

Use GPIO 18 and GPIO 19 because they are suitable output pins on the ESP32 DevKit V1.

Avoid:
- **GPIO 34–39**: input-only pins
- **GPIO 0, 2, 12, 15**: boot-related pins

## Wi‑Fi Access Point

- **SSID:** `ESP32_Rede`
- **Password:** `12345678`
- **IP:** `192.168.4.1`

## How to Use

1. Upload the code to the ESP32.
2. Open Serial Monitor.
3. Connect your phone or computer to `ESP32_Rede`.
4. Open the IP address shown in Serial Monitor.
5. Use the buttons on the web page to control the LEDs.

## How It Works

- The ESP32 creates its own Wi‑Fi network.
- A web server runs on port 80.
- The browser sends requests like:
  - `/led1/on`
  - `/led1/off`
  - `/led2/on`
  - `/led2/off`
- The ESP32 reads the request and switches the correct GPIO pin HIGH or LOW.

## License

MIT
