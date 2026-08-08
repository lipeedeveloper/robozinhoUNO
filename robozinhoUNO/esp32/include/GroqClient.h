#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

struct GroqClient {
  String apiKey;
  String model;
  String baseUrl;
  int timeoutMs = 10000;
  float temperature = 0.7;
  int maxTokens = 512;

  bool begin(const JsonObject &cfg) {
    apiKey = cfg["api_key"] | "";
    model = cfg["model"] | "groq-small";
    baseUrl = cfg["base_url"] | "https://api.groq.ai/v1/llms";
    timeoutMs = cfg["timeout_ms"] | 10000;
    temperature = cfg["temperature"] | 0.7;
    maxTokens = cfg["max_tokens"] | 512;
    return apiKey.length() > 0;
  }

  String buildPayload(const String &prompt, float temperatureOverride, int maxTokensOverride) {
    StaticJsonDocument<768> body;
    body["model"] = model;
    body["input"] = prompt;
    body["temperature"] = temperatureOverride;
    body["max_tokens"] = maxTokensOverride;
    String out;
    serializeJson(body, out);
    return out;
  }

  String post(const String &payload) {
    if (WiFi.status() != WL_CONNECTED) {
      return "{\"error\":\"WiFi not connected\"}";
    }

    WiFiClientSecure client;
    client.setInsecure();
    HTTPClient https;
    String url = baseUrl + "/" + model + "/predict";
    if (!https.begin(client, url)) {
      return "{\"error\":\"http_begin_failed\"}";
    }

    https.setTimeout(timeoutMs);
    https.addHeader("Authorization", "Bearer " + apiKey);
    https.addHeader("Content-Type", "application/json");

    int code = https.POST(payload);
    String response = "";
    if (code > 0) {
      response = https.getString();
    } else {
      response = String("{\"error\":\"http_post_failed\",\"code\":") + code + "}";
    }
    https.end();
    return response;
  }

  String extractText(const String &responseBody) {
    StaticJsonDocument<1536> doc;
    DeserializationError err = deserializeJson(doc, responseBody);
    if (err) {
      return "";
    }

    if (doc.containsKey("output")) {
      if (doc["output"].is<const char*>()) {
        return String(doc["output"].as<const char*>());
      }
      if (doc["output"].is<JsonArray>()) {
        String out;
        for (JsonVariant item : doc["output"].as<JsonArray>()) {
          if (item.is<const char*>()) {
            if (out.length() > 0) out += "\n";
            out += String(item.as<const char*>());
          }
        }
        return out;
      }
      if (doc["output"].is<JsonObject>() && doc["output"]["text"].is<const char*>()) {
        return String(doc["output"]["text"].as<const char*>());
      }
    }

    if (doc.containsKey("predictions") && doc["predictions"].is<JsonArray>()) {
      String out;
      for (JsonVariant item : doc["predictions"].as<JsonArray>()) {
        if (item.is<const char*>()) {
          if (out.length() > 0) out += "\n";
          out += String(item.as<const char*>());
        } else if (item.is<JsonObject>() && item["content"].is<const char*>()) {
          if (out.length() > 0) out += "\n";
          out += String(item["content"].as<const char*>());
        }
      }
      return out;
    }

    return "";
  }
};
