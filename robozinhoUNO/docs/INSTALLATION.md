# Installation

1. Clone o repositório.
2. Abra `arduino/` no Arduino IDE ou PlatformIO e instale dependências (`ArduinoJson`, `Servo`).
3. Abra `esp32/` no PlatformIO ou Arduino para ESP32. Ajuste `esp32/data/default.json` com `wifi.ssid` e `wifi.password` e carregue o arquivo SPIFFS.
4. Carregue firmware e conecte os pinos conforme `WIRING.md`.
5. No ESP32, carregue os assets SPIFFS com `pio run -e esp32dev --target uploadfs` ou via Arduino IDE SPIFFS upload.
