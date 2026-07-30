#pragma once
#include <Arduino.h>
#include <functional>

// =====================================================================
// deepgram_client.h — WiFi connect + WebSocket streaming session to
// Deepgram's live transcription API.
// Uses the "WebSockets" library by Markus Sattler (Links2004) —
// install via Library Manager as "WebSockets by Markus Sattler".
// Remove/uninstall "ArduinoWebsockets" by Gil Maimon if you had it
// installed, to avoid any class-name conflicts.
// =====================================================================

void deepgramConnect();

// Call every loop() — services the WebSocket (reads incoming
// messages, keeps the connection alive) and invokes the transcript
// callback for each finalized transcript Deepgram returns.s
void deepgramPoll();

// Send one chunk of raw PCM16 audio to Deepgram.
void deepgramSendAudio(const int16_t* samples, size_t numSamples);

bool deepgramIsConnected();

typedef std::function<void(const String&)> TranscriptCallback;
void deepgramOnTranscript(TranscriptCallback cb);

