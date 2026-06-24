# ESP32

Zbiór projektów, skryptów i przykładów dla mikrokontrolera **ESP32** — od skanowania WiFi po IoT.

## Projekty

| Projekt | Opis |
|---------|------|
| [wifi_scan](wifi_scan/) | Skaner sieci WiFi — wyświetla dostępne sieci z RSSI, kanałem i typem szyfrowania |

## Wymagania

- ESP32 (dowolna wersja — DevKit, NodeMCU,它)
- Arduino IDE z zainstalowanym [ESP32 Board Package](https://github.com/espressif/arduino-esp32)
- Kabel USB do programowania

## Jak uruchomić

1. Otwórz plik `.ino` w Arduino IDE
2. Wybierz płytkę: *Tools → Board → ESP32 Dev Module*
3. Wybierz port: *Tools → Port → COM* (lub `/dev/ttyUSB0`)
4. Kliknij **Upload** (→)
5. Po wgraniu otwórz **Serial Monitor** (115200 baud)

## Licencja

MIT
