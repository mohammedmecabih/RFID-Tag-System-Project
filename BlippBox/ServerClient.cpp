#include "ServerClient.h"
#include <WiFi.h>
#include <HTTPClient.h>
//inloggnings uppgifter till WIFI måste matcha med din wifi
const char* WIFI_SSID = "Hamed";
const char* WIFI_PASS = "12345678";
const char* SERVER_URL = "http://172.20.10.4:8080/rfid"; // lokal ip och port

namespace ServerClient {
//ansluta ESP32 till WIFI
void begin() {
  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true);
  delay(1000);

  Serial.println("Ansluter WiFi...");
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");

    if (millis() - start > 20000) {
      Serial.println("\n Kunde inte ansluta WiFi");
      Serial.println(WiFi.status());
      return;
    }
  }

  Serial.println("\n WiFi ansluten!");
  Serial.print("ESP32 IP: ");
  Serial.println(WiFi.localIP());
}

//skickar RFID UID till server
bool postUID(const String& uid) {
  if (WiFi.status() != WL_CONNECTED) return false;

  HTTPClient http;
  http.begin(SERVER_URL);
  http.addHeader("Content-Type", "application/json");

  String json = "{\"uid\":\"" + uid + "\"}";
  int httpCode = http.POST(json);

  http.end();
  return httpCode == 200;
}

}