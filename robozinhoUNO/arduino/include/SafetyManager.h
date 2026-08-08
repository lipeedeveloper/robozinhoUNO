#pragma once

#include <Arduino.h>

struct SafetyManager {
  bool isSafeToMoveHead() {
    return true;
  }
};
