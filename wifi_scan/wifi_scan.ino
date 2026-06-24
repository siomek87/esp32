/**
 * wifi_scan.ino — Skaner sieci WiFi dla ESP32
 *
 * Skanuje dostępne sieci WiFi w okolicy i wypisuje je na Serial Monitor.
 * Wyświetla: RSSI, kanał, typ szyfrowania, nazwę (SSID).
 *
 * ESP32 WiFi scanner — lists all nearby networks on Serial Monitor.
 * Shows: RSSI, channel, encryption type, SSID.
 */

#include <WiFi.h>

void setup() {
  Serial.begin(115200);

  // Opóźnienie na otwarcie Serial Monitor
  delay(1000);

  Serial.println("\n==================================");
  Serial.println("  ESP32 WiFi Scanner");
  Serial.println("==================================");
  Serial.println();

  // Ustaw WiFi w tryb stacji (do skanowania)
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
}

void loop() {
  scanWiFi();
  Serial.println("\n--- Następne skanowanie za 10 sekund ---\n");
  delay(10000);
}

void scanWiFi() {
  int networks = WiFi.scanNetworks();

  Serial.print("Znaleziono ");
  Serial.print(networks);
  Serial.println(" sieci WiFi:");
  Serial.println();

  if (networks == 0) {
    Serial.println("Brak sieci w zasięgu.");
    return;
  }

  // Sortuj według RSSI (od najsilniejszej)
  int indices[networks];
  for (int i = 0; i < networks; i++) indices[i] = i;

  for (int i = 0; i < networks - 1; i++) {
    for (int j = i + 1; j < networks; j++) {
      if (WiFi.RSSI(indices[j]) > WiFi.RSSI(indices[i])) {
        int temp = indices[i];
        indices[i] = indices[j];
        indices[j] = temp;
      }
    }
  }

  // Nagłówek tabeli
  Serial.println(" # | RSSI  | Sygnal | Kanał | Zabezp. | SSID");
  Serial.println("---+-------+--------+-------+---------+------------------");

  for (int i = 0; i < networks; i++) {
    int idx = indices[i];

    // RSSI — siła sygnału
    int rssi = WiFi.RSSI(idx);
    const char* signal;
    if (rssi > -50)       signal = "BARDZO";
    else if (rssi > -70)  signal = "DOBRY ";
    else if (rssi > -80)  signal = "SLABY ";
    else                  signal = "B.SLAB";

    // Szyfrowanie
    String enc;
    switch (WiFi.encryptionType(idx)) {
      case WIFI_AUTH_OPEN:         enc = "Otwarta";  break;
      case WIFI_AUTH_WEP:          enc = "WEP";      break;
      case WIFI_AUTH_WPA_PSK:      enc = "WPA";      break;
      case WIFI_AUTH_WPA2_PSK:     enc = "WPA2";     break;
      case WIFI_AUTH_WPA_WPA2_PSK: enc = "WPA/WPA2"; break;
      case WIFI_AUTH_WPA2_ENTERPRISE: enc = "WPA2-Ent"; break;
      case WIFI_AUTH_WPA3_PSK:     enc = "WPA3";     break;
      case WIFI_AUTH_WPA2_WPA3_PSK: enc = "WPA2/WPA3"; break;
      default:                     enc = "Inne";     break;
    }

    char buf[80];
    snprintf(buf, sizeof(buf), "%2d | %4d  | %-6s |  %2d   | %-7s | %s",
             i + 1, rssi, signal, WiFi.channel(idx), enc.c_str(), WiFi.SSID(idx).c_str());
    Serial.println(buf);
  }

  Serial.println();

  // Cleanup
  WiFi.scanDelete();
}
