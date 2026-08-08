#pragma once

#include <Arduino.h>
#include <ArduinoJson.h>
#include "GroqClient.h"

struct AIManager {
  GroqClient client;
  const char* systemPrompt = "";
  float temperature = 0.7;
  int maxTokens = 512;

  bool begin(const JsonObject &groqConfig) {
    temperature = groqConfig["temperature"] | 0.7;
    maxTokens = groqConfig["max_tokens"] | 512;
    return client.begin(groqConfig);
  }

  void setSystemPrompt(const char *prompt) {
    systemPrompt = prompt;
  }

  String buildPrompt(const char *userText, const char *hardwareState) {
    String prompt = "SYSTEM:\n";
    prompt += systemPrompt;
    prompt += "\n\nHARDWARE:\n";
    prompt += hardwareState;
    prompt += "\n\nINSTRUCAO:\n";
    prompt += "Use apenas as ferramentas disponiveis para realizar acoes fisicas. Retorne uma resposta curta e clara.";
    prompt += "\n\nUSER:\n";
    prompt += userText;
    return prompt;
  }

  String requestResponse(const char *userText, const char *hardwareState) {
    String prompt = buildPrompt(userText, hardwareState);
    String payload = client.buildPayload(prompt, temperature, maxTokens);
    String response = client.post(payload);
    String extracted = client.extractText(response);
    if (extracted.length() > 0) {
      return extracted;
    }
    return response;
  }
};
