#include "DHTSensor.h"

DHTSensor::DHTSensor(uint8_t pin) : pin(pin) {}

void DHTSensor::begin() {
  dht.setup(pin, DHTesp::DHT22);
}

float DHTSensor::readTemperature() {
  TempAndHumidity data = dht.getTempAndHumidity();
  return data.temperature;
}

float DHTSensor::readHumidity() {
  TempAndHumidity data = dht.getTempAndHumidity();
  return data.humidity;
}
