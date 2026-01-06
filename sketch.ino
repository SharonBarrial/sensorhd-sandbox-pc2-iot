/*
    Case: GreenWave Irrigation Device
    
    Author: Sharon Barrial
    Date: June 26, 2025
    Version: 0.2
*/


#include <DHTesp.h>
#include <WiFi.h>
#include <HTTPClient.h>

// === DEFINITIONS ===
#define DHTPIN 14
#define RELAY_PIN 22

// === Company Info ===
void showCompanyInfo() {
  Serial.println("GreenWave Inc. - Smart Irrigation Solutions");
  Serial.println("Developer: Sharon Barrial");
  Serial.println("Device: GreenWave Irrigation System");
  Serial.println("------------------------------------------");
}

// === SENSOR CLASS ===
class Sensor {
  public:
    virtual float readTemperature() = 0;
    virtual float readHumidity() = 0;
};

// === DHT SENSOR === (usando DHTesp)
class DHTSensor : public Sensor {
  private:
    DHTesp dht;
    uint8_t pin;
  public:
    DHTSensor(uint8_t pin) : pin(pin) {}
    void begin() {
      dht.setup(pin, DHTesp::DHT22);
    }
    float readTemperature() override {
      TempAndHumidity data = dht.getTempAndHumidity();
      return data.temperature;
    }
    float readHumidity() override {
      TempAndHumidity data = dht.getTempAndHumidity();
      return data.humidity;
    }
};

// === ACTUATOR CLASS ===
class Actuator {
  public:
    virtual void activate() = 0;
    virtual void deactivate() = 0;
    virtual bool isActive() = 0;
};

// === RELAY ACTUATOR ===
class RelayValve : public Actuator {
  private:
    uint8_t pin;
    bool state;
  public:
    RelayValve(uint8_t pin) : pin(pin), state(false) {}
    void begin() {
      pinMode(pin, OUTPUT);
      deactivate();
    }
    void activate() override {
      digitalWrite(pin, HIGH);
      state = true;
    }
    void deactivate() override {
      digitalWrite(pin, LOW);
      state = false;
    }
    bool isActive() override {
      return state;
    }
};

// === DEVICE CLASS ===
class Device {
  private:
    DHTSensor sensor;
    RelayValve valve;
    float tempThreshold;
    float humidityThreshold;
  public:
    Device() : sensor(DHTPIN), valve(RELAY_PIN), tempThreshold(30.0), humidityThreshold(40.0) {}

    void begin() {
      Serial.begin(115200);
      showCompanyInfo();
      sensor.begin();
      valve.begin();
      connectToWiFi();
    }

    void loop() {
      float temp = sensor.readTemperature();
      float hum = sensor.readHumidity();

      Serial.printf("Temperature: %.2f °C, Humidity: %.2f %%\n", temp, hum);

      if (temp > tempThreshold || hum < humidityThreshold) {
        if (!valve.isActive()) {
          valve.activate();
          Serial.println("Irrigation Activated Automatically.");
        }
      } else {
        if (valve.isActive()) {
          valve.deactivate();
          Serial.println("Irrigation Deactivated.");
        }
      }

      sendDataToServer(temp, hum, valve.isActive());
      delay(5000); // Polling every 5 seconds
    }

    void connectToWiFi() {
      WiFi.begin("Wokwi-GUEST", "", 6);
      Serial.print("Connecting to WiFi");
      while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
      }
      Serial.println(" Connected!");
    }

    void sendDataToServer(float temp, float hum, bool irrigationState) {
      if (WiFi.status() == WL_CONNECTED) {
        HTTPClient http;
        http.begin("https://webhook.site/4dda24b4-c6ae-482c-9a72-32fa75a91cd4");
        http.addHeader("Content-Type", "application/json");

        String payload = "{\"temperature\": " + String(temp) +
                         ", \"humidity\": " + String(hum) +
                         ", \"irrigation\": " + (irrigationState ? "true" : "false") + "}";

        int httpResponseCode = http.POST(payload);
        Serial.printf("POST response: %d\n", httpResponseCode);
        http.end();
      }
    }
};

// === INSTANCE ===
Device device;

void setup() {
  device.begin();
}

void loop() {
  device.loop();
}
