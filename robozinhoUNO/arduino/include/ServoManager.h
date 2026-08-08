#pragma once

#include <Arduino.h>
#include <Servo.h>

struct ServoManager {
  Servo headServo;
  Servo leftArmServo;
  Servo rightArmServo;
  int headPin;
  int leftArmPin;
  int rightArmPin;

  enum MotionAction { NONE, WAVE_LEFT, WAVE_RIGHT };
  MotionAction currentAction = NONE;
  unsigned long actionTimestamp = 0;
  int actionPhase = 0;
  int actionCycles = 0;

  void begin(int headPin_, int leftArmPin_, int rightArmPin_) {
    headPin = headPin_;
    leftArmPin = leftArmPin_;
    rightArmPin = rightArmPin_;
    headServo.attach(headPin);
    leftArmServo.attach(leftArmPin);
    rightArmServo.attach(rightArmPin);
    lookCenter();
  }

  void lookLeft() { headServo.write(30); }
  void lookRight() { headServo.write(150); }
  void lookCenter() { headServo.write(90); }

  void waveLeft() {
    currentAction = WAVE_LEFT;
    actionPhase = 0;
    actionCycles = 0;
    actionTimestamp = millis();
    leftArmServo.write(120);
  }

  void waveRight() {
    currentAction = WAVE_RIGHT;
    actionPhase = 0;
    actionCycles = 0;
    actionTimestamp = millis();
    rightArmServo.write(120);
  }

  void update() {
    if (currentAction == NONE) {
      return;
    }

    unsigned long now = millis();
    if (now - actionTimestamp < 300) {
      return;
    }

    actionTimestamp = now;
    if (currentAction == WAVE_LEFT) {
      if (actionPhase % 2 == 0) {
        leftArmServo.write(60);
      } else {
        leftArmServo.write(120);
      }
    } else if (currentAction == WAVE_RIGHT) {
      if (actionPhase % 2 == 0) {
        rightArmServo.write(60);
      } else {
        rightArmServo.write(120);
      }
    }

    actionPhase++;
    if (actionPhase >= 6) {
      MotionAction finished = currentAction;
      currentAction = NONE;
      actionPhase = 0;
      if (finished == WAVE_LEFT) {
        leftArmServo.write(90);
      } else if (finished == WAVE_RIGHT) {
        rightArmServo.write(90);
      }
    }
  }
};
