#pragma once

// WiFi credentials
#define WIFI_SSID "unwirehome_IoT"
#define WIFI_PASS "watermellonbrigade"

// MQTT broker (plain, no TLS)
#define MQTT_HOST "192.168.1.11"
#define MQTT_PORT 1883
#define MQTT_CLIENT_ID "hygarden"

// MQTT topics
#define TOPIC_ENVIRONMENT   "hygarden/environment"
#define TOPIC_SOLENOID_SET  "hygarden/solenoid"
#define TOPIC_SENSORS_GET   "hygarden/sensors/get"

// Hardware
#define SOLENOID_PIN  0     // GPIO 0 (D3 on Wemos D1 Mini)
#define BME280_ADDR   0x76  // I2C address

// Timing
#define PUBLISH_INTERVAL_MS  60000UL  // auto-publish sensor data every 60 s
#define RECONNECT_DELAY_MS    5000UL  // delay between reconnect attempts
