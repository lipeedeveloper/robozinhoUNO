#pragma once

#include <Arduino.h>

struct HardwareState {
  bool hasHeadServo = true;
  bool hasLeftArm = true;
  bool hasRightArm = true;
  bool hasBuzzer = true;
  bool hasPir = true;
  bool hasDistanceSensor = false;
  bool hasTemperatureSensor = true;
  bool hasLightSensor = true;
};
