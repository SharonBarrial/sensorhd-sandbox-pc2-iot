#ifndef DHTSENSOR_H
#define DHTSENSOR_H

#include <DHTesp.h>

class DHTSensor {
  private:
    uint8_t pin;
    DHTesp dht;
  public:
    DHTSensor(uint8_t pin);
    void begin();
    float readTemperature();
    float readHumidity();
};

#endif
