#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <SPIFFS.h>
#include <ArduinoJson.h>
#include "ConfigManager.h"
#include "WebServerManager.h"
#include "SerialProtocol.h"
#include "AIManager.h"
#include "ToolManager.h"
#include "ModeManager.h"
#include "VoiceManager.h"

WebServer server(80);
HardwareSerial serialToUno(2); // UART2: RX2=16, TX2=17
ConfigManager config;
WebServerManager webServer;
SerialProtocol serialProto;
AIManager ai;
ToolManager toolManager;
ModeManager modeManager;
VoiceManager voiceManager;

void handleUnoIncoming(const String &message) {
  Serial.printf("UNO -> %s\n", message.c_str());
}

String buildHardwareState() {
  StaticJsonDocument<256> state;
  state["head_servo"] = toolManager.hasHeadServo;
  state["left_arm"] = toolManager.hasLeftArm;
  state["right_arm"] = toolManager.hasRightArm;
  state["buzzer"] = toolManager.hasBuzzer;
  String out;
  serializeJson(state, out);
  return out;
}

void setup() {
  Serial.begin(115200);

  if (!SPIFFS.begin(true)) {
    Serial.println("SPIFFS mount failed");
  }

  if (!config.begin()) {
    Serial.println("Failed to load config, using defaults");
  }

  const char *ssid = config.getWifiSsid();
  const char *password = config.getWifiPass();
  const char *robotName = config.config["robot"]["name"] | "Robo";
  const char *systemPrompt = config.config["groq"]["system_prompt"] | "Você é Robo, um robô físico inteligente.";

  if (!ai.begin(config.config["groq"].as<JsonObject>())) {
    Serial.println("Falha ao iniciar AIManager (Groq)");
  }
  ai.setSystemPrompt(systemPrompt);
  modeManager.begin(config.config["robot"].as<JsonObject>());
  toolManager.hasHeadServo = true;
  toolManager.hasLeftArm = true;
  toolManager.hasRightArm = true;
  toolManager.hasBuzzer = true;

  serialProto.begin(serialToUno, 115200);

  if (strlen(ssid) > 0) {
    WiFi.begin(ssid, password);
    Serial.print("Connecting WiFi");
    int tries = 0;
    while (WiFi.status() != WL_CONNECTED && tries++ < 30) {
      delay(500);
      Serial.print(".");
    }
    Serial.println();
    if (WiFi.status() == WL_CONNECTED) {
      Serial.print("WiFi connected: ");
      Serial.println(WiFi.localIP());
    } else {
      Serial.println("WiFi failed");
    }
  } else {
    Serial.println("WiFi credential missing in config");
  }

  webServer.begin(server, serialProto, toolManager, modeManager, voiceManager);
  webServer.setRobotName(robotName);
  server.serveStatic("/web", SPIFFS, "/web");
  server.on("/", HTTP_GET, []() {
    server.send(SPIFFS, "/web/index.html", "text/html");
  });
  server.on("/api/ai", HTTP_POST, [&](){
    voiceManager.setState(VoiceManager::PROCESSING);
    String body = server.arg("plain");
    StaticJsonDocument<512> req;
    DeserializationError err = deserializeJson(req, body);
    if (err) {
      voiceManager.setState(VoiceManager::ERROR_STATE);
      server.send(400, "application/json", "{\"error\":\"invalid_json\"}");
      return;
    }
    const char *userText = req["text"] | "";
    String hardwareState = req["hardware"] | "";
    if (hardwareState.length() == 0) {
      hardwareState = buildHardwareState();
    }
    String response = ai.requestResponse(userText, hardwareState.c_str());
    voiceManager.setState(VoiceManager::IDLE);
    StaticJsonDocument<256> payload;
    payload["status"] = "ok";
    payload["response"] = response;
    String out;
    serializeJson(payload, out);
    server.send(200, "application/json", out);
  });
  server.onNotFound([]() {
    server.send(404, "text/plain", "Not Found");
  });

  Serial.println("ESP32 ready");
  Serial.printf("Robot name: %s\n", robotName);
}

void loop() {
  server.handleClient();

  StaticJsonDocument<512> doc;
  if (serialProto.readMessage(doc)) {
    String message;
    serializeJson(doc, message);
    handleUnoIncoming(message);
  }
}
