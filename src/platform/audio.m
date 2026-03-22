#import <AudioToolbox/AudioToolbox.h>
#include "audio.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/*
 * 8-bit style procedural sound generation using AudioQueue.
 * All sounds are synthesized from sine/square/noise waves.
 * No external files needed - pure math.
 */

#define SAMPLE_RATE   22050
#define MAX_SOUND_LEN (SAMPLE_RATE / 2)  /* max 0.5 seconds */

typedef struct {
    int16_t *samples;
    int32_t  length;     /* in samples */
} SoundBuffer;

static AudioQueueRef g_queue = NULL;
static bool g_audio_ready = false;

/* Generate a square wave tone (8-bit style) */
static void gen_square(int16_t *buf, int32_t len, float freq, float volume, float decay) {
    for (int32_t i = 0; i < len; i++) {
        float t = (float)i / SAMPLE_RATE;
        float env = volume * (1.0f - decay * t);
        if (env < 0) env = 0;
        float wave = (fmodf(t * freq, 1.0f) < 0.5f) ? 1.0f : -1.0f;
        buf[i] += (int16_t)(wave * env * 8000);
    }
}

/* Generate a sine wave */
static void gen_sine(int16_t *buf, int32_t len, float freq, float volume, float decay) {
    for (int32_t i = 0; i < len; i++) {
        float t = (float)i / SAMPLE_RATE;
        float env = volume * (1.0f - decay * t);
        if (env < 0) env = 0;
        float wave = sinf(2.0f * M_PI * freq * t);
        buf[i] += (int16_t)(wave * env * 8000);
    }
}

/* Generate noise burst */
static void gen_noise(int16_t *buf, int32_t len, float volume, float decay) {
    for (int32_t i = 0; i < len; i++) {
        float t = (float)i / SAMPLE_RATE;
        float env = volume * (1.0f - decay * t);
        if (env < 0) env = 0;
        float noise = ((float)(rand() % 2000 - 1000)) / 1000.0f;
        buf[i] += (int16_t)(noise * env * 4000);
    }
}

/* Pitch slide */
static void gen_slide(int16_t *buf, int32_t len, float freq_start, float freq_end,
                      float volume, float decay) {
    for (int32_t i = 0; i < len; i++) {
        float t = (float)i / SAMPLE_RATE;
        float progress = (float)i / (float)len;
        float freq = freq_start + (freq_end - freq_start) * progress;
        float env = volume * (1.0f - decay * t);
        if (env < 0) env = 0;
        float wave = (fmodf(t * freq, 1.0f) < 0.5f) ? 1.0f : -1.0f;
        buf[i] += (int16_t)(wave * env * 6000);
    }
}

/* Play a buffer through AudioQueue */
static void audio_callback(void *userData, AudioQueueRef queue, AudioQueueBufferRef buffer) {
    (void)userData;
    (void)queue;
    (void)buffer;
    /* One-shot: do nothing on completion */
}

static void play_buffer(const int16_t *samples, int32_t length) {
    if (!g_audio_ready || length <= 0) return;

    AudioStreamBasicDescription fmt = {0};
    fmt.mSampleRate       = SAMPLE_RATE;
    fmt.mFormatID         = kAudioFormatLinearPCM;
    fmt.mFormatFlags      = kLinearPCMFormatFlagIsSignedInteger | kLinearPCMFormatFlagIsPacked;
    fmt.mBytesPerPacket   = 2;
    fmt.mFramesPerPacket  = 1;
    fmt.mBytesPerFrame    = 2;
    fmt.mChannelsPerFrame = 1;
    fmt.mBitsPerChannel   = 16;

    AudioQueueRef queue;
    OSStatus status = AudioQueueNewOutput(&fmt, audio_callback, NULL,
                                          NULL, NULL, 0, &queue);
    if (status != noErr) return;

    AudioQueueBufferRef buf;
    uint32_t buf_size = (uint32_t)(length * 2);
    AudioQueueAllocateBuffer(queue, buf_size, &buf);
    memcpy(buf->mAudioData, samples, buf_size);
    buf->mAudioDataByteSize = buf_size;

    AudioQueueEnqueueBuffer(queue, buf, 0, NULL);
    AudioQueueSetParameter(queue, kAudioQueueParam_Volume, 0.5f);
    AudioQueueStart(queue, NULL);

    /* Auto-dispose after playing (async, ~length/SAMPLE_RATE seconds) */
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,
                   (int64_t)((double)length / SAMPLE_RATE * 1.5 * NSEC_PER_SEC)),
                   dispatch_get_global_queue(DISPATCH_QUEUE_PRIORITY_LOW, 0),
                   ^{
                       AudioQueueStop(queue, true);
                       AudioQueueDispose(queue, true);
                   });
}

/* ============ Public API ============ */

void audio_init(void) {
    g_audio_ready = true;
}

void audio_shutdown(void) {
    g_audio_ready = false;
}

void audio_play_hit(void) {
    int32_t len = SAMPLE_RATE / 8;  /* 0.125s */
    int16_t buf[SAMPLE_RATE / 8];
    memset(buf, 0, sizeof(buf));
    gen_noise(buf, len, 0.8f, 6.0f);
    gen_square(buf, len / 2, 200, 0.6f, 8.0f);
    play_buffer(buf, len);
}

void audio_play_heal(void) {
    int32_t len = SAMPLE_RATE / 4;
    int16_t buf[SAMPLE_RATE / 4];
    memset(buf, 0, sizeof(buf));
    gen_slide(buf, len, 400, 800, 0.7f, 3.0f);
    gen_sine(buf + len/3, len*2/3, 800, 0.4f, 3.0f);
    play_buffer(buf, len);
}

void audio_play_menu(void) {
    int32_t len = SAMPLE_RATE / 15;
    int16_t buf[SAMPLE_RATE / 15];
    memset(buf, 0, sizeof(buf));
    gen_square(buf, len, 600, 0.4f, 10.0f);
    play_buffer(buf, len);
}

void audio_play_harvest(void) {
    int32_t len = SAMPLE_RATE / 5;
    int16_t buf[SAMPLE_RATE / 5];
    memset(buf, 0, sizeof(buf));
    gen_slide(buf, len, 300, 600, 0.6f, 3.0f);
    gen_sine(buf, len, 600, 0.3f, 4.0f);
    play_buffer(buf, len);
}

void audio_play_plant(void) {
    int32_t len = SAMPLE_RATE / 8;
    int16_t buf[SAMPLE_RATE / 8];
    memset(buf, 0, sizeof(buf));
    gen_sine(buf, len, 350, 0.5f, 6.0f);
    gen_sine(buf + len/3, len*2/3, 500, 0.4f, 6.0f);
    play_buffer(buf, len);
}

void audio_play_water(void) {
    int32_t len = SAMPLE_RATE / 6;
    int16_t buf[SAMPLE_RATE / 6];
    memset(buf, 0, sizeof(buf));
    gen_noise(buf, len, 0.3f, 4.0f);
    gen_slide(buf, len, 800, 200, 0.3f, 4.0f);
    play_buffer(buf, len);
}

void audio_play_encounter(void) {
    int32_t len = SAMPLE_RATE / 3;
    int16_t buf[SAMPLE_RATE / 3];
    memset(buf, 0, sizeof(buf));
    gen_square(buf, len/4, 200, 0.7f, 4.0f);
    gen_square(buf + len/4, len/4, 250, 0.7f, 4.0f);
    gen_square(buf + len/2, len/2, 150, 0.8f, 2.0f);
    play_buffer(buf, len);
}

void audio_play_victory(void) {
    int32_t len = SAMPLE_RATE / 2;
    int16_t buf[SAMPLE_RATE / 2];
    memset(buf, 0, sizeof(buf));
    int32_t note_len = len / 4;
    gen_square(buf, note_len, 523, 0.6f, 3.0f);               /* C5 */
    gen_square(buf + note_len, note_len, 659, 0.6f, 3.0f);     /* E5 */
    gen_square(buf + note_len*2, note_len, 784, 0.6f, 3.0f);   /* G5 */
    gen_square(buf + note_len*3, note_len, 1047, 0.7f, 2.0f);  /* C6 */
    play_buffer(buf, len);
}

void audio_play_damage(void) {
    int32_t len = SAMPLE_RATE / 6;
    int16_t buf[SAMPLE_RATE / 6];
    memset(buf, 0, sizeof(buf));
    gen_slide(buf, len, 400, 100, 0.8f, 4.0f);
    gen_noise(buf, len / 2, 0.4f, 6.0f);
    play_buffer(buf, len);
}
