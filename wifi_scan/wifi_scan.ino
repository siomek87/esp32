/**
 * wifi_scan.ino — ESP32 WiFi Scanner / Skaner sieci WiFi dla ESP32
 *
 * Scans nearby WiFi networks and prints them to Serial Monitor.
 * Skanuje dostępne sieci WiFi w okolicy i wypisuje je na Serial Monitor.
 *
 * Shows / Wyświetla: RSSI, channel / kanał, encryption type / szyfrowanie, SSID / nazwę.
 */

#include <WiFi.h>

void setup() {
  Serial.begin(115200);

  // Wait for Serial Monitor to open / Opóźnienie na otwarcie Serial Monitor
  delay(1000);

  Serial.println("\n==================================");
  Serial.println("  ESP32 WiFi Scanner");
  Serial.println("==================================");
  Serial.println();

  // Set WiFi to station mode / Ustaw WiFi w tryb stacji (do skanowania)
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
}

void loop() {
  scanWiFi();
  Serial.println("\n--- Next scan in 10s / Następne skanowanie za 10s ---\n");
  delay(10000);
}

void scanWiFi() {
  int networks = WiFi.scanNetworks();

  Serial.print("Found / Znaleziono: ");
  Serial.print(networks);
  Serial.println(" networks / sieci WiFi:");
  Serial.println();

  if (networks == 0) {
    Serial.println("No networks in range / Brak sieci w zasiegu.");
    return;
  }

  // Sort by RSSI (strongest first) / Sortuj według RSSI (od najsilniejszej)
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

  // Table header / Nagłówek tabeli
  Serial.println(" # | RSSI  | Signal | Ch | Encrypt  | SSID");
  Serial.println("---+-------+--------+----+----------+------------------");

  for (int i = 0; i < networks; i++) {
    int idx = indices[i];

    // RSSI — signal strength / siła sygnału
    int rssi = WiFi.RSSI(idx);
    const char* signal;
    if (rssi > -50)       signal = "EXCLNT";  // Excellent
    else if (rssi > -70)  signal = "GOOD  ";  // Good
    else if (rssi > -80)  signal = "WEAK  ";  // Weak
    else                  signal = "VWEAK ";  // Very weak

    // Encryption / Szyfrowanie
    String enc;
    switch (WiFi.encryptionType(idx)) {
      case WIFI_AUTH_OPEN:            enc = "Open";      break;
      case WIFI_AUTH_WEP:             enc = "WEP";       break;
      case WIFI_AUTH_WPA_PSK:         enc = "WPA";       break;
      case WIFI_AUTH_WPA2_PSK:        enc = "WPA2";      break;
      case WIFI_AUTH_WPA_WPA2_PSK:    enc = "WPA/WPA2";  break;
      case WIFI_AUTH_WPA2_ENTERPRISE: enc = "WPA2-Ent";  break;
      case WIFI_AUTH_WPA3_PSK:        enc = "WPA3";      break;
      case WIFI_AUTH_WPA2_WPA3_PSK:   enc = "WPA2/WPA3"; break;
      default:                        enc = "Other";     break;
    }

    char buf[96];
    snprintf(buf, sizeof(buf), "%2d | %4d  | %-6s | %2d | %-8s | %s",
             i + 1, rssi, signal, WiFi.channel(idx), enc.c_str(), WiFi.SSID(idx).c_str());
    Serial.println(buf);
  }

  Serial.println();

  // Free scan results / Zwolnij pamięć po skanowaniu
  WiFi.scanDelete();
}
