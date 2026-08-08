#pragma once

#include <Arduino.h>
#include <ArduinoJson.h>

struct SerialProtocol {
  static const uint8_t STX = 0x02;
  static const uint8_t ETX = 0x03;

  String rxBuffer;

  void begin(unsigned long baud) {
    Serial.begin(baud);
  }

  void send(const JsonDocument &doc) {
    String out;
    serializeJson(doc, out);
    Serial.write(STX);
    Serial.print(out);
    Serial.write(ETX);
  }

  bool available() {
    return Serial.available();
  }

  bool readMessage(JsonDocument &doc) {
    while (Serial.available()) {
      int c = Serial.read();
      if (c == STX) {
        rxBuffer = "";
      } else if (c == ETX) {
        DeserializationError err = deserializeJson(doc, rxBuffer);
        rxBuffer = "";
        return !err;
      } else {
        rxBuffer += (char)c;
      }
    }
    return false;
  }
};
