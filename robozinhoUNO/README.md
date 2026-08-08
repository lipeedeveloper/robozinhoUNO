Robo — Conversational AI Robot

Projeto: Robô físico conversacional com Arduino Uno + ESP32 + Groq Cloud.

Estrutura criada: firmware Arduino, firmware ESP32, painel web servido pelo ESP32, docs e configuração.

Configuração ativa do ESP32:
- `esp32/data/default.json` — WiFi, Groq e prompt do robô
- `esp32/data/web/index.html` — painel web carregado via SPIFFS

Use `platformio.ini` para compilar ambos os firmwares.

Próximos passos:
- ajustar `esp32/data/default.json` com `wifi.ssid` e `wifi.password`
- testar comunicação serial entre ESP32 e Arduino
- carregar assets SPIFFS para o ESP32 com `pio run -e esp32dev --target uploadfs`
- conectar microfone e alto-falante
