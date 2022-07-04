#include "hygardenconfig.h"
#include <stdlib.h>

HyGardenConfig::HyGardenConfig() 
  : active(false), solenoid(LOW)
{
  for (int i = 0; i < 16; ++i) {
    uuid[i] = 0x00;
  }
}


HyGardenConfig::HyGardenConfig(HyGardenConfig const& o) 
  : active(o.active), solenoid(o.solenoid), interval(o.interval)
{
  for (int i = 0; i < 16; ++i) {
    uuid[i] = o.uuid[i];
  }
}


HyGardenConfig& HyGardenConfig::operator=(HyGardenConfig const& o) 
{
  if (this == &o) {
    return *this;
  }
  for (int i = 0; i < 16; ++i) {
    uuid[i] = o.uuid[i];
  }
  active = o.active;
  solenoid = o.solenoid;
  interval = o.interval;
}

int8_t HyGardenConfig::solenoidStateFromText(char const* mode) 
{
  if (strcmp(mode, "off") == 0) {
    return LOW;
  } else if (strcmp(mode, "on") == 0) {
    return HIGH;
  }
  return -1;
}

String HyGardenConfig::solenoidStateToText(int8_t const mode) 
{
  if (mode == 0) {
    return String("off");
  } else if (mode == 1) {
    return String("on");
  }
  return String("off");
}

namespace {
uint8_t charPairToByte(char const* ch)
{
  static char byte_buf[3];
  byte_buf[0] = *ch++;
  byte_buf[1] = *ch;
  byte_buf[2] = '\0';
  return strtoul(byte_buf,nullptr,16);
}
}

void HyGardenConfig::uuidFromText(char const* txt, uint8_t* uuid) 
{
  int ich = 0;
  int range[] = {0,4,6,8,10,16};
  for (int iblk = 0; iblk < 5; ++iblk) {
    for (int ibyte = range[iblk]; ibyte < range[iblk+1]; ++ibyte) {
      uuid[ibyte] = charPairToByte(&txt[ich]);
      ich += 2;
    }
    ich++; // skip -
  }
}

String HyGardenConfig::uuidToText(uint8_t const* uuid) 
{
  int ich = 0;
  char msg[37];
  int range[] = {0,4,6,8,10,16};
  for (int iblk = 0; iblk < 5; ++iblk) {
    for (int ibyte = range[iblk]; ibyte < range[iblk+1]; ++ibyte) {
      uint8_t nibble = (uuid[ibyte] & 0xF0) >> 4;
      msg[ich++] = nibble < 0x0A ? '0'+nibble : nibble - 0x0A + 'a';
      nibble = (uuid[ibyte] & 0x0F);
      msg[ich++] = nibble < 0x0A ? '0'+nibble : nibble - 0x0A + 'a';
    }
    msg[ich++] = '-'; 
  }
  msg[36] = '\0';
  return String(msg);
}

void HyGardenConfig::serialize(JsonObject& obj, bool const include_state /*=false*/) 
{
  auto uuidTxt = uuidToText(uuid);
  obj["uuid"] = uuidTxt;
  obj["active"] = active;

  // solenoid
  if (include_state) {
    auto const solenoidState = solenoidStateToText(solenoid);
    obj["solenoid"] = solenoidState;
  }

  // interval
  auto interval_obj = obj.createNestedObject("interval");
  interval_obj["sample"] = interval.sample;
  interval_obj["report"] = interval.report;
  
}

void HyGardenConfig::unserialize(JsonObject const& obj) 
{
  if (auto in_id = obj["uuid"].as<char const*>()) {
    uuidFromText(in_id, uuid);
  }
  if (obj.containsKey("active")) {
    active = obj["active"].as<bool>();
  }

  if (auto solenoidState = obj["solenoid"].as<char const*>()) {
    solenoid = solenoidStateFromText(solenoidState);
  }

  // Intervals
  JsonObject iobj = obj["interval"];
  if (!iobj.isNull()) {
    if (iobj.containsKey("sample")) {
      interval.sample = iobj["sample"].as<uint32_t>();
    }
    if (iobj.containsKey("report")) {
      interval.report = iobj["report"].as<uint32_t>();
    }
  }
  
}
