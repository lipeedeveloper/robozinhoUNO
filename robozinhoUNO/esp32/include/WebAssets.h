#pragma once

#include <FS.h>
#include <SPIFFS.h>

struct WebAssets {
  static bool begin() {
    return SPIFFS.begin(true);
  }
};
