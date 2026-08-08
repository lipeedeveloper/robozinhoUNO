#pragma once

#include <Arduino.h>
#include <ArduinoJson.h>

struct SerialProtocol {
  static const uint8_t STX = 0x02;
  static const uint8_t ETX = 0x03;
  String rxBuffer;
  HardwareSerial *serial = nullptr;

  void begin(HardwareSerial &hwSerial, unsigned long baud) {
    serial = &hwSerial;
    serial->begin(baud, SERIAL_8N1, 16, 17);
  }

  void send(const JsonDocument &doc) {
    String out;
    serializeJson(doc, out);
    serial->write(STX);
    serial->print(out);
    serial->write(ETX);
  }

  bool readMessage(JsonDocument &doc) {
    while (serial->available()) {
      int c = serial->read();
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
