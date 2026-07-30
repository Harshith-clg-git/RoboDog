#include "deepgram_client.h"
#include "config.h"

#include <WiFi.h>
#include <WebSocketsClient.h>   // "WebSockets" by Markus Sattler (Links2004)
#include <ArduinoJson.h>

static WebSocketsClient s_webSocket;
static bool s_connected = false;
static unsigned long s_lastSendMs = 0;
static TranscriptCallback s_callback = nullptr;

static void handleTextMessage(uint8_t* payload, size_t length) {
    // Deepgram sends JSON like:
    // {"type":"Results","is_final":true,"speech_final":true,
    //  "channel":{"alternatives":[{"transcript":"walk","confidence":0.9}]}}
    JsonDocument doc; // ArduinoJson v7; use DynamicJsonDocument<512> doc; on v6
    DeserializationError err = deserializeJson(doc, payload, length);
    if (err) {
        Serial.printf("[deepgram] JSON parse error: %s\n", err.c_str());
        return;
    }

    const char* type = doc["type"] | "";
    if (strcmp(type, "Results") != 0) return; // ignore Metadata/UtteranceEnd etc.

    bool speechFinal = doc["speech_final"] | false;
    const char* transcript = doc["channel"]["alternatives"][0]["transcript"] | "";

#ifdef DEBUG_PRINT_TRANSCRIPTS
    Serial.printf("[deepgram] final=%d transcript='%s'\n", speechFinal, transcript);
#endif

    if (speechFinal && strlen(transcript) > 0 && s_callback) {
        s_callback(String(transcript));
    }
}

static void onWsEvent(WStype_t type, uint8_t* payload, size_t length) {
    switch (type) {
        case WStype_CONNECTED:
            Serial.println("[deepgram] WebSocket connected");
            s_connected = true;
            break;

        case WStype_DISCONNECTED:
            Serial.println("[deepgram] WebSocket disconnected");
            s_connected = false;
            break;

        case WStype_TEXT:
            handleTextMessage(payload, length);
            break;

        case WStype_ERROR:
            Serial.printf("[deepgram] WebSocket error (len=%d)\n", (int)length);
            break;

        case WStype_PING:
        case WStype_PONG:
        case WStype_BIN:
        case WStype_FRAGMENT_TEXT_START:
        case WStype_FRAGMENT_BIN_START:
        case WStype_FRAGMENT:
        case WStype_FRAGMENT_FIN:
            // Not used for this protocol — ignore.
            break;
    }
}

void deepgramConnect() {
    Serial.printf("[wifi] Connecting to %s", WIFI_SSID);
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    while (WiFi.status() != WL_CONNECTED) {
        delay(300);
        Serial.print(".");
    }
    Serial.printf("\n[wifi] Connected, IP: %s\n", WiFi.localIP().toString().c_str());

    s_webSocket.onEvent(onWsEvent);

    // Auth header — must be set before beginSSL().
    String authHeader = String("Authorization: Token ") + DEEPGRAM_API_KEY;
    s_webSocket.setExtraHeaders(authHeader.c_str());

    // Auto-retry built into the library; also helps survive brief drops.
    s_webSocket.setReconnectInterval(3000);

    Serial.printf("[deepgram] Connecting to wss://%s%s\n", DEEPGRAM_HOST, DEEPGRAM_PATH);
    s_webSocket.beginSSL(DEEPGRAM_HOST, 443, DEEPGRAM_PATH);

    s_lastSendMs = millis();

    // NOTE: beginSSL() here does not verify the server certificate by
    // default in this library (no CA pinned), which is fine for
    // getting things working. For a hardened long-term deployment,
    // look at webSocket.setCACert(...) / beginSslWithCA() with
    // Deepgram's current root CA.
}

void deepgramPoll() {
    s_webSocket.loop(); // must be called frequently; handles reconnects too

    // Deepgram closes the stream after ~10s with no audio. If our
    // main loop stalls for any reason, send a KeepAlive so the
    // session doesn't die silently.
    if (s_connected && millis() - s_lastSendMs > KEEPALIVE_INTERVAL_MS) {
        s_webSocket.sendTXT("{\"type\":\"KeepAlive\"}");
        s_lastSendMs = millis();
    }
}

void deepgramSendAudio(const int16_t* samples, size_t numSamples) {
    if (!s_connected || numSamples == 0) return;
    s_webSocket.sendBIN((uint8_t*)samples, numSamples * sizeof(int16_t));
    s_lastSendMs = millis();
}

bool deepgramIsConnected() {
    return s_connected;
}

void deepgramOnTranscript(TranscriptCallback cb) {
    s_callback = cb;
}
