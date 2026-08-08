#pragma once

#include <WebServer.h>
#include <ArduinoJson.h>
#include "SerialProtocol.h"
#include "ToolManager.h"
#include "ModeManager.h"
#include "VoiceManager.h"

struct WebServerManager {
  WebServer *server = nullptr;
  SerialProtocol *serial = nullptr;
  ToolManager *toolManager = nullptr;
  ModeManager *modeManager = nullptr;
  VoiceManager *voiceManager = nullptr;
  const char *robotName = "Robo";

  void begin(WebServer &srv, SerialProtocol &proto, ToolManager &tools, ModeManager &mode, VoiceManager &voice) {
    server = &srv;
    serial = &proto;
    toolManager = &tools;
    modeManager = &mode;
    voiceManager = &voice;
    server->on("/api/status", HTTP_GET, [this](){ sendStatus(); });
    server->on("/api/hardware", HTTP_GET, [this](){ sendHardware(); });
    server->on("/api/tools", HTTP_GET, [this](){ sendTools(); });
    server->on("/api/exec", HTTP_POST, [this](){ execCommand(); });
  }

  void setRobotName(const char *name) {
    robotName = name;
  }

  void sendStatus() {
    StaticJsonDocument<256> resp;
    resp["robot"]["name"] = robotName;
    resp["status"] = "online";
    resp["mode"] = modeManager ? modeManager->mode : "UNKNOWN";
    resp["voice_state"] = voiceManager ? voiceManager->stateName() : "UNKNOWN";
    String out;
    serializeJson(resp, out);
    server->send(200, "application/json", out);
  }

  void sendHardware() {
    if (toolManager == nullptr) {
      server->send(500, "application/json", "{\"error\":\"tool_manager_missing\"}");
      return;
    }
    StaticJsonDocument<512> resp;
    resp["hardware"]["head_servo"] = toolManager->hasHeadServo;
    resp["hardware"]["left_arm"] = toolManager->hasLeftArm;
    resp["hardware"]["right_arm"] = toolManager->hasRightArm;
    resp["hardware"]["buzzer"] = toolManager->hasBuzzer;
    JsonArray tools = resp["hardware"].createNestedArray("tools");

    StaticJsonDocument<256> toolJson;
    DeserializationError err = deserializeJson(toolJson, toolManager->listTools());
    if (!err && toolJson.containsKey("tools")) {
      for (JsonVariant item : toolJson["tools"].as<JsonArray>()) {
        tools.add(item);
      }
    }

    String out;
    serializeJson(resp, out);
    server->send(200, "application/json", out);
  }

  void sendTools() {
    if (toolManager == nullptr) {
      server->send(500, "application/json", "{\"error\":\"tool_manager_missing\"}");
      return;
    }
    String out = toolManager->listTools();
    server->send(200, "application/json", out);
  }

  void execCommand() {
    if (server->method() != HTTP_POST) {
      server->send(405);
      return;
    }
    String body = server->arg("plain");
    StaticJsonDocument<512> req;
    DeserializationError err = deserializeJson(req, body);
    if (err) {
      server->send(400, "application/json", "{\"error\":\"invalid_json\"}");
      return;
    }

    if (serial == nullptr) {
      server->send(500, "application/json", "{\"error\":\"serial_not_initialized\"}");
      return;
    }

    const char *toolId = req["tool_id"] | "";
    if (strlen(toolId) > 0) {
      StaticJsonDocument<256> command;
      if (!toolManager || !toolManager->buildCommand(toolId, command)) {
        server->send(400, "application/json", "{\"error\":\"invalid_tool_id\"}");
        return;
      }
      serial->send(command);
      server->send(200, "application/json", "{\"status\":\"sent\"}");
      return;
    }

    if (req["type"] == "command") {
      serial->send(req);
      server->send(200, "application/json", "{\"status\":\"sent\"}");
      return;
    }

    server->send(400, "application/json", "{\"error\":\"command_missing\"}");
  }
};
