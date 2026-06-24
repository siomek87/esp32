# ESP32

A collection of ESP32 mini-projects, each on its own branch.
Zbiór mini-projektów na ESP32 — każdy w osobnym branchu.

## Projects / Projekty

| Project / Projekt | Branch | Description / Opis |
|---|---|---|
| **WiFi Scanner** | [`wifi_scan`](https://github.com/siomek87/esp32/tree/wifi_scan) | Scans nearby WiFi networks — RSSI, channel, encryption, SSID / Skanuje sieci WiFi — RSSI, kanał, typ szyfrowania, SSID |

## How to use / Jak używać

```bash
# List branches / Wyświetl wszystkie branch-e
git branch -a

# Switch to a project / Przełącz na projekt
git checkout wifi_scan
```

Each branch contains its own `.ino` file — open in Arduino IDE and upload to ESP32.
Każdy branch zawiera własny plik `.ino` — otwórz w Arduino IDE i wgraj na ESP32.

## Requirements / Wymagania

- ESP32 (DevKit, NodeMCU, etc.)
- Arduino IDE with [ESP32 Board Package](https://github.com/espressif/arduino-esp32)
- USB cable

## License / Licencja

MIT
