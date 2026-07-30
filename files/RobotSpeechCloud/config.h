#pragma once

// =====================================================================
// config.h — fill in WIFI_SSID / WIFI_PASSWORD / DEEPGRAM_API_KEY
// below before flashing. Get a free Deepgram API key (with $200 free
// credit) at https://console.deepgram.com
// =====================================================================

// ---------------- WiFi ----------------
#define WIFI_SSID          "Neelima Bhupatiraju 2.4G"
#define WIFI_PASSWORD      "8790762635"

// ---------------- Deepgram ----------------
#define DEEPGRAM_API_KEY   "20a04dcd79fcb306f823c862ea3093ab7ed69dc6"
#define DEEPGRAM_HOST      "api.deepgram.com"
// encoding=linear16 -> raw PCM16, matches what we send from I2S.
// endpointing=300 -> Deepgram finalizes an utterance after 300ms silence.
#define DEEPGRAM_PATH "/v1/listen?encoding=linear16&sample_rate=16000&channels=1&punctuate=false&interim_results=true&endpointing=300"
//#define DEBUG_PRINT_TRANSCRIPTS

// ---------------- I2S / Microphone pins (verified working) ----------
#define I2S_SCK_PIN         11   // BCLK
#define I2S_WS_PIN          12   // WS / LRCL
#define I2S_SD_PIN          13   // SD / DOUT
#define I2S_PORT_NUM        I2S_NUM_0

// ---------------- Audio ----------------
#define SAMPLE_RATE          16000        // must match DEEPGRAM_PATH sample_rate
#define I2S_DMA_BUF_COUNT     4
#define I2S_DMA_BUF_LEN       512         // samples per DMA read/send chunk

// Send a WebSocket "KeepAlive" if we haven't sent audio in this long
// (Deepgram closes the connection after ~10s of silence otherwise).
#define KEEPALIVE_INTERVAL_MS  5000

// ---------------- Debug ----------------
// #define DEBUG_PRINT_TRANSCRIPTS   // print every transcript Deepgram returns
