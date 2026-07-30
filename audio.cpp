#include "audio.h"
#include "config.h"
#include <driver/i2s.h>

// NOTE on ESP32 Arduino core versions: this uses the legacy
// `driver/i2s.h` API, which works on Arduino-ESP32 core 2.x. On core
// 3.x it's deprecated in favor of `driver/i2s_std.h` — say so if you
// hit compile errors here and I'll port it.

static int32_t s_rawBuf[I2S_DMA_BUF_LEN];

void audioInit() {
    i2s_config_t i2s_config = {
        .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
        .sample_rate = SAMPLE_RATE,
        .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT,
        .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
        .communication_format = I2S_COMM_FORMAT_STAND_I2S,
        .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
        .dma_buf_count = I2S_DMA_BUF_COUNT,
        .dma_buf_len = I2S_DMA_BUF_LEN,
        .use_apll = false,
        .tx_desc_auto_clear = false,
        .fixed_mclk = 0
    };

    i2s_pin_config_t pin_config = {
        .bck_io_num = I2S_SCK_PIN,
        .ws_io_num = I2S_WS_PIN,
        .data_out_num = I2S_PIN_NO_CHANGE,
        .data_in_num = I2S_SD_PIN
    };

    esp_err_t err = i2s_driver_install(I2S_PORT_NUM, &i2s_config, 0, NULL);
    if (err != ESP_OK) Serial.printf("[audio] i2s_driver_install failed: %d\n", err);

    err = i2s_set_pin(I2S_PORT_NUM, &pin_config);
    if (err != ESP_OK) Serial.printf("[audio] i2s_set_pin failed: %d\n", err);

    Serial.println("[audio] I2S initialized");
}

size_t audioReadChunk(int16_t* outBuf) {
    size_t bytesRead = 0;
    i2s_read(I2S_PORT_NUM, s_rawBuf, sizeof(s_rawBuf), &bytesRead, pdMS_TO_TICKS(30));
    int samplesRead = bytesRead / sizeof(int32_t);

    for (int i = 0; i < samplesRead; i++) {
        // INMP441 gives 24-bit data left-justified in a 32-bit frame.
        int32_t s32 = s_rawBuf[i] >> 14;
        if (s32 > 32767) s32 = 32767;
        if (s32 < -32768) s32 = -32768;
        outBuf[i] = (int16_t)s32;
    }
    return (size_t)samplesRead;
}
