# ESP32

A collection of projects, scripts and examples for **ESP32** microcontroller — from WiFi scanning to IoT.  
Zbiór projektów, skryptów i przykładów dla mikrokontrolera **ESP32** — od skanowania WiFi po IoT.

## Projects / Projekty

| Project / Projekt | Description / Opis |
|---------|------|
| [wifi_scan](wifi_scan/) | WiFi network scanner — lists nearby networks with RSSI, channel, encryption type, SSID / Skaner sieci WiFi — wyświetla dostępne sieci z RSSI, kanałem i typem szyfrowania |

## Requirements / Wymagania

- ESP32 (any version — DevKit, NodeMCU, etc.)
- Arduino IDE with [ESP32 Board Package](https://github.com/espressif/arduino-esp32) installed
- USB cable for programming

## How to run / Jak uruchomić

1. Open the `.ino` file in Arduino IDE / Otwórz plik `.ino` w Arduino IDE
2. Select board: *Tools → Board → ESP32 Dev Module*
3. Select port: *Tools → Port → COM* (or `/dev/ttyUSB0`)
4. Click **Upload** (→)
5. Open **Serial Monitor** (115200 baud)

## License / Licencja

MIT
