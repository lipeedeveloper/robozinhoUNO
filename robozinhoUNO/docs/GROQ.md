# Groq Integration

`AIManager` deve encapsular autenticação e requests para Groq Cloud.

Use `esp32/data/default.json` para configurar `wifi`, `groq.api_key`, `groq.model`, `groq.base_url`, `groq.timeout_ms` e `groq.system_prompt`.

Requests: enviar `system_prompt`, `hardware_state`, `user_text` e manter a resposta curta e clara.
