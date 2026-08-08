#include <Arduino.h>
#include <ArduinoJson.h>
#include "SerialProtocol.h"
#include "ServoManager.h"
#include "SensorManager.h"
#include "SafetyManager.h"

// Pins (match config/default.json)
const int PIN_HEAD_SERVO = 3;
const int PIN_LEFT_ARM_SERVO = 5;
const int PIN_RIGHT_ARM_SERVO = 6;
const int PIN_PIR = 2;
const int PIN_BUZZER = 7;
const int PIN_LDR = A0;
const int PIN_DHT = A1;

SerialProtocol serialProto;
ServoManager servos;
SensorManager sensors;
SafetyManager safety;
unsigned long lastHeartbeat = 0;

void sendErrorResponse(uint32_t id, const char *message) {
  StaticJsonDocument<128> resp;
  resp["type"] = "response";
  resp["id"] = id;
  resp["status"] = "error";
  resp["error"] = message;
  serialProto.send(resp);
}

void sendOkResponse(uint32_t id) {
  StaticJsonDocument<128> resp;
  resp["type"] = "response";
  resp["id"] = id;
  resp["status"] = "ok";
  serialProto.send(resp);
}

void handleCommand(JsonObject obj) {
  const char *type = obj["type"] | "";
  uint32_t id = obj["id"] | 0;
  if (strcmp(type, "command") != 0) {
    return;
  }

  const char *action = obj["action"] | "";
  const char *value = obj["value"] | "";

  if (strcmp(action, "head") == 0) {
    if (!safety.isSafeToMoveHead()) {
      sendErrorResponse(id, "head_move_blocked");
      return;
    }
    if (strcmp(value, "left") == 0) servos.lookLeft();
    else if (strcmp(value, "right") == 0) servos.lookRight();
    else servos.lookCenter();
  } else if (strcmp(action, "arm_left") == 0) {
    if (strcmp(value, "wave") == 0) servos.waveLeft();
    else sendErrorResponse(id, "invalid_arm_left");
  } else if (strcmp(action, "arm_right") == 0) {
    if (strcmp(value, "wave") == 0) servos.waveRight();
    else sendErrorResponse(id, "invalid_arm_right");
  } else if (strcmp(action, "beep") == 0) {
    tone(PIN_BUZZER, 1000, 150);
  } else if (strcmp(action, "ping") == 0) {
    StaticJsonDocument<128> resp;
    resp["type"] = "pong";
    resp["id"] = id;
    resp["status"] = "ok";
    serialProto.send(resp);
    return;
  } else {
    sendErrorResponse(id, "unknown_action");
    return;
  }

  sendOkResponse(id);
}

void setup() {
  serialProto.begin(115200);
  servos.begin(PIN_HEAD_SERVO, PIN_LEFT_ARM_SERVO, PIN_RIGHT_ARM_SERVO);
  sensors.begin(PIN_PIR, PIN_LDR, PIN_DHT);
  pinMode(PIN_BUZZER, OUTPUT);
  lastHeartbeat = millis();
}

void loop() {
  servos.update();

  StaticJsonDocument<512> doc;
  if (serialProto.readMessage(doc)) {
    handleCommand(doc.as<JsonObject>());
  }

  if (millis() - lastHeartbeat > 5000) {
    StaticJsonDocument<128> hb;
    hb["type"] = "ping";
    hb["id"] = 0;
    serialProto.send(hb);
    lastHeartbeat = millis();
  }
}
