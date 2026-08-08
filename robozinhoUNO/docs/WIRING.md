# Wiring (Resumo)

- Servos: alimentação externa 5V -> GND comum com ESP32/Arduino. Sinais nos pinos PWM.
- HC-SR04: TRIG -> D11, ECHO -> D12 (usar resistor divider para ECHO se necessário).
- DHT22: data -> A1 (ou digital configurado).
- PIR: D2 digital input.
- I2S mic and amplifier conectados ao ESP32 I2S pins.
