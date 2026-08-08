#pragma once

#include <Arduino.h>
#include <Servo.h>

struct HardwareManager {
  Servo headServo;
  int headPin;
  int pirPin;
  int buzzerPin;

  void begin(int headPin_, int pirPin_, int buzzerPin_) {
    headPin = headPin_;
    pirPin = pirPin_;
    buzzerPin = buzzerPin_;
    headServo.attach(headPin);
    pinMode(pirPin, INPUT);
    pinMode(buzzerPin, OUTPUT);
    headServo.write(90);
  }

  void moveHead(const char *position) {
    if (strcmp(position, "left") == 0) headServo.write(30);
    else if (strcmp(position, "right") == 0) headServo.write(150);
    else headServo.write(90);
  }

  void beep() {
    tone(buzzerPin, 1000, 150);
  }
};
