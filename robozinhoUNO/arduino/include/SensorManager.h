#pragma once

#include <Arduino.h>

struct SensorManager {
  int pirPin;
  int ldrPin;
  int dhtPin;

  void begin(int pir, int ldr, int dht) {
    pirPin = pir;
    ldrPin = ldr;
    dhtPin = dht;
    pinMode(pirPin, INPUT);
    pinMode(ldrPin, INPUT);
  }

  bool motionDetected() {
    return digitalRead(pirPin) == HIGH;
  }

  int lightLevel() {
    return analogRead(ldrPin);
  }
};
