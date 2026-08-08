# Voice

Flow suggested:
- Wake-word / VAD (optional local)
- Record audio chunk
- Send to STT service (cloud or local)
- Receive transcript -> send to Groq
- Receive text -> TTS (cloud or local) -> Play via I2S/DAC

Support interruption by stopping playback and setting `VoiceState` to `LISTENING`.
