#pragma once

#include <Arduino.h>
#include <ArduinoJson.h>
#include <FS.h>
#include <SPIFFS.h>

struct ConfigManager {
  StaticJsonDocument<512> config;

  bool begin() {
    if (!SPIFFS.exists("/default.json")) {
      Serial.println("Config not found");
      return false;
    }
    File file = SPIFFS.open("/default.json", "r");
    if (!file) return false;
    DeserializationError err = deserializeJson(config, file);
    file.close();
    return !err;
  }

  const char* getWifiSsid() {
    return config["wifi"]["ssid"] | "";
  }

  const char* getWifiPass() {
    return config["wifi"]["password"] | "";
  }
};
