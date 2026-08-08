#pragma once

#include <Arduino.h>
#include <ArduinoJson.h>

struct ToolManager {
  bool hasHeadServo = true;
  bool hasLeftArm = true;
  bool hasRightArm = true;
  bool hasBuzzer = true;

  String listTools() {
    StaticJsonDocument<256> doc;
    JsonArray tools = doc.createNestedArray("tools");
    if (hasHeadServo) {
      JsonObject tool = tools.createNestedObject();
      tool["id"] = "move_head_left";
      tool["action"] = "head";
      tool["value"] = "left";
      tool["label"] = "Girar cabeça para esquerda";
      tool = tools.createNestedObject();
      tool["id"] = "move_head_right";
      tool["action"] = "head";
      tool["value"] = "right";
      tool["label"] = "Girar cabeça para direita";
      tool = tools.createNestedObject();
      tool["id"] = "move_head_center";
      tool["action"] = "head";
      tool["value"] = "center";
      tool["label"] = "Centralizar cabeça";
    }
    if (hasLeftArm) {
      JsonObject tool = tools.createNestedObject();
      tool["id"] = "wave_left_arm";
      tool["action"] = "arm_left";
      tool["value"] = "wave";
      tool["label"] = "Acenar braço esquerdo";
    }
    if (hasRightArm) {
      JsonObject tool = tools.createNestedObject();
      tool["id"] = "wave_right_arm";
      tool["action"] = "arm_right";
      tool["value"] = "wave";
      tool["label"] = "Acenar braço direito";
    }
    if (hasBuzzer) {
      JsonObject tool = tools.createNestedObject();
      tool["id"] = "beep";
      tool["action"] = "beep";
      tool["value"] = "";
      tool["label"] = "Emitir beep";
    }
    String out;
    serializeJson(doc, out);
    return out;
  }

  bool buildCommand(const char *toolId, StaticJsonDocument<256> &doc) {
    doc.clear();
    doc["type"] = "command";
    doc["id"] = millis();
    if (strcmp(toolId, "move_head_left") == 0) {
      doc["action"] = "head";
      doc["value"] = "left";
      return true;
    }
    if (strcmp(toolId, "move_head_right") == 0) {
      doc["action"] = "head";
      doc["value"] = "right";
      return true;
    }
    if (strcmp(toolId, "move_head_center") == 0) {
      doc["action"] = "head";
      doc["value"] = "center";
      return true;
    }
    if (strcmp(toolId, "wave_left_arm") == 0 && hasLeftArm) {
      doc["action"] = "arm_left";
      doc["value"] = "wave";
      return true;
    }
    if (strcmp(toolId, "wave_right_arm") == 0 && hasRightArm) {
      doc["action"] = "arm_right";
      doc["value"] = "wave";
      return true;
    }
    if (strcmp(toolId, "beep") == 0 && hasBuzzer) {
      doc["action"] = "beep";
      doc["value"] = "";
      return true;
    }
    return false;
  }
};
