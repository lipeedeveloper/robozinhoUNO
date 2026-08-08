#pragma once

#include <Arduino.h>
#include <ArduinoJson.h>

struct VoiceManager {
  enum VoiceState { IDLE, LISTENING, PROCESSING, SPEAKING, INTERRUPTED, ERROR_STATE };
  VoiceState state = IDLE;

  const char* stateName() {
    switch (state) {
      case IDLE: return "IDLE";
      case LISTENING: return "LISTENING";
      case PROCESSING: return "PROCESSING";
      case SPEAKING: return "SPEAKING";
      case INTERRUPTED: return "INTERRUPTED";
      case ERROR_STATE: return "ERROR";
    }
    return "UNKNOWN";
  }

  void setState(VoiceState nextState) {
    state = nextState;
  }

  void toJson(JsonObject &obj) {
    obj["state"] = stateName();
  }
};
