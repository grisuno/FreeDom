/* test_media_convert -- spec/media_convert.md. */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <cmocka.h>

#include "media_convert.h"

#define CANARY 256

static AVFrame *gray_frame(int w, int h, int fmt, int luma) {
    AVFrame *f = av_frame_alloc();
    assert_non_null(f);
    f->width = w; f->height = h; f->format = fmt;
    assert_int_equal(av_frame_get_buffer(f, 0), 0);
    int ch = fmt == AV_PIX_FMT_YUV444P ? h : (h + 1) / 2;
    memset(f->data[0], luma, (size_t)f->linesize[0] * (size_t)h);
    memset(f->data[1], 128, (size_t)f->linesize[1] * (size_t)ch);
    memset(f->data[2], 128, (size_t)f->linesize[2] * (size_t)ch);
    return f;
}

static uint8_t *canary_buf(size_t n) {
    uint8_t *b = malloc(n + CANARY);
    assert_non_null(b);
    memset(b, 0x5A, n + CANARY);
    return b;
}

static void assert_canary(const uint8_t *b, size_t n) {
    for (size_t i = 0; i < CANARY; ++i) assert_int_equal(b[n + i], 0x5A);
}

/* Every width, the SIMD tails included: nothing is written past the declared size. */
static void test_no_write_past_buffer(void **state) {
    (void)state;
    for (int w = 1; w <= 200; ++w) {
        struct SwsContext *sws = NULL;
        AVFrame *f = gray_frame(w, 6, AV_PIX_FMT_YUV420P, 235);
        size_t n = mcv_video_bytes(w, 6);
        uint8_t *b = canary_buf(n);
        assert_int_equal(mcv_video(&sws, f, b, w, 6), 0);
        assert_canary(b, n);
        for (int i = 0; i < w * 6; ++i) {            /* packed: no row padding on the wire */
            assert_true(b[i * 4] >= 250);
            assert_int_equal(b[i * 4 + 3], 255);
        }
        free(b); av_frame_free(&f); sws_freeContext(sws);
    }
}

/* A stream that shrinks, grows or changes pixel format half way. */
static void test_frame_geometry_change(void **state) {
    (void)state;
    static const struct { int w, h, fmt; } g[] = {
        { 128, 64, AV_PIX_FMT_YUV420P }, { 16, 8, AV_PIX_FMT_YUV420P },
        { 300, 200, AV_PIX_FMT_YUV420P }, { 128, 64, AV_PIX_FMT_YUV444P },
    };
    struct SwsContext *sws = NULL;
    size_t n = mcv_video_bytes(128, 64);
    for (size_t k = 0; k < sizeof g / sizeof g[0]; ++k) {
        AVFrame *f = gray_frame(g[k].w, g[k].h, g[k].fmt, 235);
        uint8_t *b = canary_buf(n);
        assert_int_equal(mcv_video(&sws, f, b, 128, 64), 0);
        assert_canary(b, n);
        for (int i = 0; i < 128 * 64; ++i) assert_true(b[i * 4 + 1] >= 250);
        free(b); av_frame_free(&f);
    }
    sws_freeContext(sws);
}

static void test_video_rejects(void **state) {
    (void)state;
    struct SwsContext *sws = NULL;
    uint8_t b[64];
    AVFrame *f = av_frame_alloc();
    assert_int_equal(mcv_video_bytes(0, 4), 0);
    assert_int_equal(mcv_video_bytes(4, -1), 0);
    assert_int_equal(mcv_video_bytes(MCV_MAX_DIM + 1, 4), 0);
    assert_int_equal(mcv_video(&sws, f, b, 2, 2), -1);          /* no planes, no format */
    assert_int_equal(mcv_video(NULL, f, b, 2, 2), -1);
    av_frame_free(&f);
}

static AVFrame *pcm_frame(int ch, int n, float v) {
    AVFrame *f = av_frame_alloc();
    assert_non_null(f);
    f->format = AV_SAMPLE_FMT_FLTP; f->nb_samples = n; f->sample_rate = 48000;
    av_channel_layout_default(&f->ch_layout, ch);
    assert_int_equal(av_frame_get_buffer(f, 0), 0);
    for (int c = 0; c < ch; ++c)
        for (int i = 0; i < n; ++i) ((float *)(void *)f->extended_data[c])[i] = v;
    return f;
}

static int16_t s16(const uint8_t *b, int i) {
    return (int16_t)(uint16_t)(b[i * 2] | (b[i * 2 + 1] << 8));
}

static void test_audio_fewer_channels_is_silence(void **state) {
    (void)state;
    uint8_t b[32];
    AVFrame *f = pcm_frame(1, 8, 0.5f);
    assert_int_equal(mcv_pcm_bytes(8, 2), sizeof b);
    memset(b, 0x77, sizeof b);
    mcv_audio(f, b, 2);
    for (int i = 0; i < 8; ++i) {
        assert_int_equal(s16(b, i * 2), 16383);
        assert_int_equal(s16(b, i * 2 + 1), 0);
    }
    av_frame_free(&f);
}

static void test_audio_hostile_samples(void **state) {
    (void)state;
    uint8_t b[16];
    static const struct { float v; int want; } k[] = {
        { 9.0f, 32767 }, { -9.0f, -32767 }, { (float)INFINITY, 32767 }, { (float)NAN, 0 },
    };
    for (size_t i = 0; i < sizeof k / sizeof k[0]; ++i) {
        AVFrame *f = pcm_frame(1, 8, k[i].v);
        mcv_audio(f, b, 1);
        assert_int_equal(s16(b, 3), k[i].want);
        av_frame_free(&f);
    }
    assert_int_equal(mcv_pcm_bytes(0, 2), 0);
    assert_int_equal(mcv_pcm_bytes(-5, 2), 0);
    assert_int_equal(mcv_pcm_bytes(8, MCV_MAX_CHANNELS + 1), 0);
    assert_int_equal(mcv_pcm_bytes(MCV_MAX_SAMPLES + 1, 1), 0);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_no_write_past_buffer),
        cmocka_unit_test(test_frame_geometry_change),
        cmocka_unit_test(test_video_rejects),
        cmocka_unit_test(test_audio_fewer_channels_is_silence),
        cmocka_unit_test(test_audio_hostile_samples),
    };
    return cmocka_run_group_tests_name("media_convert", tests, NULL, NULL);
}
