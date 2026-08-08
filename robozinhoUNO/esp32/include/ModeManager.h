#pragma once

#include <ArduinoJson.h>

struct ModeManager {
  const char* mode = "COMPANION";

  void begin(const JsonObject &robotConfig) {
    mode = robotConfig["mode"] | "COMPANION";
  }

  bool setMode(const char *newMode) {
    if (strcmp(newMode, "COMPANION") == 0 || strcmp(newMode, "INTERACTIVE") == 0 || strcmp(newMode, "GUARD") == 0 || strcmp(newMode, "DEMO") == 0 || strcmp(newMode, "MANUAL") == 0 || strcmp(newMode, "SLEEP") == 0 || strcmp(newMode, "OFFLINE") == 0) {
      mode = newMode;
      return true;
    }
    return false;
  }
};
