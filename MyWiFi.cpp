#include "MyWiFi.h"

MyWiFi::MyWiFi(const char* ssid, const char* password) : ssid(ssid), password(password) {}

void MyWiFi::connect() {
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.println("WiFi connected!");
}
