// --- hygarden v3 ---
// Stateless ESP8266 firmware. All scheduling and state are managed by Node-RED.

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <ArduinoJson.h>

#include "config.h"

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------

WiFiClient      wifiClient;
PubSubClient    mqttClient(wifiClient);
Adafruit_BME280 bme;

bool          solenoidState = false;
unsigned long lastPublishMs = 0;

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

void publishEnvironment() {
  StaticJsonDocument<128> doc;
  doc["temperature"] = bme.readTemperature();
  doc["pressure"]    = bme.readPressure() / 100.0F;  // Pa -> hPa
  doc["humidity"]    = bme.readHumidity();
  doc["solenoid"]    = solenoidState ? 1 : 0;

  char buf[128];
  serializeJson(doc, buf);
  mqttClient.publish(TOPIC_ENVIRONMENT, buf);
}

void setSolenoid(bool on) {
  solenoidState = on;
  digitalWrite(SOLENOID_PIN, on ? HIGH : LOW);
  Serial.print(F("Solenoid: "));
  Serial.println(on ? F("ON") : F("OFF"));
}

// ---------------------------------------------------------------------------
// MQTT callback
// ---------------------------------------------------------------------------

void mqttCallback(char* topic, byte* payload, unsigned int length) {
  char msg[64];
  unsigned int len = length < sizeof(msg) - 1 ? length : sizeof(msg) - 1;
  memcpy(msg, payload, len);
  msg[len] = '\0';

  if (strcmp(topic, TOPIC_SOLENOID_SET) == 0) {
    if (strcmp(msg, "on") == 0 || strcmp(msg, "1") == 0) {
      setSolenoid(true);
    } else if (strcmp(msg, "off") == 0 || strcmp(msg, "0") == 0) {
      setSolenoid(false);
    }
  } else if (strcmp(topic, TOPIC_SENSORS_GET) == 0) {
    publishEnvironment();
  }
}

// ---------------------------------------------------------------------------
// WiFi + MQTT connection management
// ---------------------------------------------------------------------------

void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;

  Serial.print(F("Connecting to "));
  Serial.print(WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print('.');
  }
  Serial.println();
  Serial.print(F("WiFi connected, IP: "));
  Serial.println(WiFi.localIP());
}

void connectMQTT() {
  while (!mqttClient.connected()) {
    Serial.print(F("Connecting to MQTT broker..."));
    if (mqttClient.connect(MQTT_CLIENT_ID)) {
      Serial.println(F(" connected"));
      mqttClient.subscribe(TOPIC_SOLENOID_SET);
      mqttClient.subscribe(TOPIC_SENSORS_GET);
    } else {
      Serial.print(F(" failed, rc="));
      Serial.println(mqttClient.state());
      delay(RECONNECT_DELAY_MS);
    }
  }
}

// ---------------------------------------------------------------------------
// Setup / Loop
// ---------------------------------------------------------------------------

void setup() {
  Serial.begin(115200);
  delay(10);
  Serial.println(F("\nHyGarden v3"));

  pinMode(SOLENOID_PIN, OUTPUT);
  setSolenoid(false);

  Wire.begin();
  if (!bme.begin(BME280_ADDR)) {
    Serial.println(F("ERROR: BME280 not found -- check wiring and I2C address"));
  }

  connectWiFi();

  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setCallback(mqttCallback);
  connectMQTT();

  lastPublishMs = millis();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  if (!mqttClient.connected()) {
    connectMQTT();
  }
  mqttClient.loop();

  if (millis() - lastPublishMs >= PUBLISH_INTERVAL_MS) {
    publishEnvironment();
    lastPublishMs = millis();
  }
}
