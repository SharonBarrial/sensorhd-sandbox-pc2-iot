#ifndef MY_WIFI_H
#define MY_WIFI_H

#include <WiFi.h>

class MyWiFi {
private:
  const char* ssid;
  const char* password;

public:
  MyWiFi(const char* ssid, const char* password);
  void connect();
};

#endif
