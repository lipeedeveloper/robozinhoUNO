# Serial Protocol (ESP32 ↔ Arduino)

Framing:
- STX: 0x02
- Payload: JSON UTF-8
- ETX: 0x03

Message example:
`{"type":"command","id":42,"action":"head","value":"left"}`

Responses follow the same framing with `type":"response"` and `status`.

Heartbeat: `{"type":"ping","id":0}` → `{"type":"pong","id":0}`
