# Robot PET — Speech Recognition (Cloud / Deepgram version)

Streams audio from the INMP441 over WiFi to Deepgram's live
transcription API, matches the returned text against a fixed 9-word
command vocabulary, and prints the recognized command to Serial.

This is the internet-connected alternative to the fully offline
TFLite Micro version — much less setup (no model training required),
at the cost of needing WiFi + a Deepgram account.

## Hardware

Same wiring as before:

| INMP441   | ESP32-S3 SuperMini |
|-----------|---------------------|
| BCLK/SCK  | GPIO 11             |
| WS/LRCL   | GPIO 12             |
| SD/DOUT   | GPIO 13             |
| VCC       | 3.3V                |
| GND       | GND                 |
| L/R       | GND (left channel)  |

## Required libraries (Arduino Library Manager)

- **ArduinoWebsockets** by Gil Maimon
- **ArduinoJson** (v6 or v7 — v7's `JsonDocument` is used in
  `deepgram_client.cpp`; if you're on v6, swap it for
  `DynamicJsonDocument doc(512);`)
- **WiFi** — bundled with the ESP32 board package, no separate install

Board package: **esp32 by Espressif Systems**, 2.x recommended (I2S
code uses the legacy `driver/i2s.h` API — see the note in
`audio.cpp` if you're on core 3.x).

## Setup

1. Get a free Deepgram API key at https://console.deepgram.com
   (new accounts get $200 in free credit).
2. Open `config.h` and fill in:
   - `WIFI_SSID` / `WIFI_PASSWORD`
   - `DEEPGRAM_API_KEY`
3. Install the libraries above via Library Manager.
4. Open `RobotSpeechCloud.ino`, select your board + port, upload.

## Using it

1. Open Serial Monitor at **115200 baud**.
2. You should see:
   ```
   === Robot PET Speech Recognition (cloud) ===
   [audio] I2S initialized
   [wifi] Connecting to YOUR_SSID.....
   [wifi] Connected, IP: 192.168.x.x
   [deepgram] Connecting to wss://api.deepgram.com/v1/listen?...
   [deepgram] WebSocket connected
   Listening...
   ```
3. Speak one of the 9 commands (walk, stop, sit, stand, dance, sleep,
   left, right, come). After Deepgram finalizes the utterance
   (~300ms of silence after you stop talking):
   ```
   [transcript] "walk"
   Recognized: WALK
   ```

## How matching works

`speech.cpp` does simple substring matching — "please walk now" still
matches WALK. Add synonyms by adding entries to the `kCommands[]`
table (e.g. `{"go", VoiceCommand::WALK}`).

## Notes / things to tune

- **TLS**: this uses `setInsecure()` for a fast first bring-up (skips
  certificate validation). That's fine for prototyping on your own
  WiFi; see the comment in `deepgram_client.cpp` for how to pin
  Deepgram's CA cert for anything longer-term.
- **Cost**: Deepgram bills per audio-minute streamed. Since this
  streams continuously while running (not push-to-talk), leaving it
  running all day will use credit faster than short test sessions.
  A push-to-talk button (only stream while held) is a straightforward
  addition if you want to control usage — say the word and I'll add it.
- **Latency**: expect roughly 300-800ms from when you finish speaking
  to when `Recognized:` prints (network round-trip + Deepgram's
  endpointing delay).
- **`endpointing=300`** in `config.h`'s `DEEPGRAM_PATH`: lower = faster
  response but more risk of cutting off slower speech; raise if commands
  are getting split into fragments.

## What's NOT included yet

Servo control, OLED display, touch sensor, robot behavior state
machine, wake word. `speech.h`'s `VoiceCommand` enum and
`matchCommand()` are the stable interface those modules will consume
later — this mirrors the offline version's API on purpose, so
switching between them later doesn't require rewriting anything
downstream.
