#define MA_NO_DECODING
#define MA_NO_ENCODING
#define MA_NO_GENERATION
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_ENGINE
#define MA_NO_NODE_GRAPH
#define MA_NO_SSE2
#define MA_NO_AVX2
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#include <stdbool.h>
#include <stdint.h>

#define SAMPLE_RATE 44100
#define TONE_HZ 440.0
#define AMPLITUDE 0.12f

static ma_device g_device;
static int g_initialized = 0;
static volatile int g_beep_on = 0;
static double g_phase = 0.0;

static void data_callback(ma_device *device, void *output, const void *input, ma_uint32 frame_count) {
    (void)device;
    (void)input;
    float *out = (float *)output;
    double step = TONE_HZ / (double)SAMPLE_RATE;
    int on = g_beep_on;
    for (ma_uint32 i = 0; i < frame_count; i++) {
        out[i] = on ? (g_phase < 0.5 ? AMPLITUDE : -AMPLITUDE) : 0.0f;
        g_phase += step;
        if (g_phase >= 1.0) {
            g_phase -= 1.0;
        }
    }
}

int64_t audio_init(void) {
    ma_device_config config = ma_device_config_init(ma_device_type_playback);
    config.playback.format = ma_format_f32;
    config.playback.channels = 1;
    config.sampleRate = SAMPLE_RATE;
    config.dataCallback = data_callback;

    if (ma_device_init(NULL, &config, &g_device) != MA_SUCCESS) {
        return 0;
    }
    if (ma_device_start(&g_device) != MA_SUCCESS) {
        ma_device_uninit(&g_device);
        return 0;
    }
    g_initialized = 1;
    return 1;
}

void audio_set_beep(bool on) {
    g_beep_on = on ? 1 : 0;
}

void audio_close(void) {
    if (g_initialized) {
        g_beep_on = 0;
        ma_device_uninit(&g_device);
        g_initialized = 0;
    }
}
