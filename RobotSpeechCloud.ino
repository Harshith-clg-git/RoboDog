// =====================================================================
// RobotSpeechCloud.ino
//
// Milestone 1 (cloud version): ESP32-S3 SuperMini + INMP441 streams
// audio to Deepgram over WiFi for live transcription, then matches
// the transcript against a fixed 9-word command vocabulary and
// prints the recognized command.
//
// No servos / OLED / touch / behaviors yet — see speech.h for the
// stable VoiceCommand API that future modules will consume.
// =====================================================================

#include "config.h"
#include "audio.h"
#include "deepgram_client.h"
#include "speech.h"

static int16_t s_chunkBuf[I2S_DMA_BUF_LEN];

void onTranscript(const String& transcript) {
    Serial.printf("[transcript] \"%s\"\n", transcript.c_str());

    VoiceCommand cmd = matchCommand(transcript);
    if (cmd != VoiceCommand::NONE) {
        Serial.print("Recognized: ");
        Serial.println(voiceCommandToString(cmd));
    }
}

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("=== Robot PET Speech Recognition (cloud) ===");

    audioInit();
    deepgramOnTranscript(onTranscript);
    deepgramConnect();

    Serial.println("Listening...");
}

void loop() {
    deepgramPoll();

    if (deepgramIsConnected()) {
        size_t n = audioReadChunk(s_chunkBuf);
        if (n > 0) {
            deepgramSendAudio(s_chunkBuf, n);
        }
    }
}
