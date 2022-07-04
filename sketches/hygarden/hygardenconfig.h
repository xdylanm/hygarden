#ifndef hygarden_config_h_
#define hygarden_config_h_

#include <Arduino.h>
#include <ArduinoJson.h>

#define MAX_CONFIG_LEN 2048

struct HyGardenConfig 
{

  HyGardenConfig();
  HyGardenConfig(HyGardenConfig const& o);
  HyGardenConfig& operator=(HyGardenConfig const& rhs);
  
  static int8_t solenoidStateFromText(char const* mode);
  static String solenoidStateToText(int8_t const mode);

  static void uuidFromText(char const* txt, uint8_t* uuid);
  static String uuidToText(uint8_t const* uuid);
  static bool compare_uuid(uint8_t const* a, uint8_t const* b) {
    for (int i = 0; i < 16; ++i) {
      if (a[i] != b[i]) {
        return false;
      }
    }
    return true;
  }

  void serialize(JsonObject& obj, bool include_state=false);
  void unserialize(JsonObject const& obj);

  uint8_t uuid[16];
  bool active;
  int8_t solenoid;  // on or off
  
  struct IntervalConfig {
    IntervalConfig() : sample(5), report(20) {}
    uint32_t sample;
    uint32_t report;
  } interval;

  
};

#endif // hygarden_config_h_
