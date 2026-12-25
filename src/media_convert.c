/* media_convert -- decoded AVFrame to wire bytes. Contract: spec/media_convert.md. */
#include "media_convert.h"

#include <string.h>

#include <libavutil/pixfmt.h>
#include <libavutil/samplefmt.h>

/* libswscale's SIMD writers store whole blocks: rows are aligned to the widest one and the last
 * row is followed by a block they may scribble on. */
#define MCV_ALIGN 64u
#define MCV_BGRA_BYTES 4u
#define MCV_S16_MAX 32767.0f

static int dim_ok(int v) { return v >= 1 && v <= MCV_MAX_DIM; }

static size_t row_stride(int w) {
    return ((size_t)w * MCV_BGRA_BYTES + (MCV_ALIGN - 1u)) & ~(size_t)(MCV_ALIGN - 1u);
}

size_t mcv_video_bytes(int w, int h) {
    if (!dim_ok(w) || !dim_ok(h)) return 0;
    return row_stride(w) * (size_t)h + MCV_ALIGN;
}

int mcv_video(struct SwsContext **sws, const AVFrame *f, uint8_t *dst, int w, int h) {
    if (sws == NULL || f == NULL || dst == NULL || !dim_ok(w) || !dim_ok(h)) return -1;
    if (f->data[0] == NULL || !dim_ok(f->width) || !dim_ok(f->height) || f->format < 0) return -1;
    /* The converter follows the FRAME: a stream may change size or pixel format at any packet. */
    *sws = sws_getCachedContext(*sws, f->width, f->height, (enum AVPixelFormat)f->format,
                                w, h, AV_PIX_FMT_BGRA, SWS_BILINEAR, NULL, NULL, NULL);
    if (*sws == NULL) return -1;
    size_t stride = row_stride(w), packed = (size_t)w * MCV_BGRA_BYTES;
    uint8_t *planes[4] = { dst, NULL, NULL, NULL };
    int lines[4] = { (int)stride, 0, 0, 0 };
    if (sws_scale(*sws, (const uint8_t *const *)f->data, f->linesize, 0, f->height, planes, lines) != h)
        return -1;
    for (int y = 1; stride != packed && y < h; ++y)
        memmove(dst + (size_t)y * packed, dst + (size_t)y * stride, packed);
    return 0;
}

size_t mcv_pcm_bytes(int samples, int channels) {
    if (samples < 1 || samples > MCV_MAX_SAMPLES || channels < 1 || channels > MCV_MAX_CHANNELS) return 0;
    return (size_t)samples * (size_t)channels * sizeof(int16_t);
}

static int16_t to_s16(float v) {
    if (v != v) return 0;
    if (v > 1.0f) v = 1.0f;
    if (v < -1.0f) v = -1.0f;
    return (int16_t)(v * MCV_S16_MAX);
}

/* Sample i of a packed run in fmt; an unknown format is silence. */
static int16_t sample(const uint8_t *in, int fmt, size_t i) {
    float f;
    double d;
    int32_t w;
    int16_t h;
    switch (fmt) {
    case AV_SAMPLE_FMT_FLT: memcpy(&f, in + i * sizeof f, sizeof f); return to_s16(f);
    case AV_SAMPLE_FMT_DBL: memcpy(&d, in + i * sizeof d, sizeof d); return to_s16((float)d);
    case AV_SAMPLE_FMT_S16: memcpy(&h, in + i * sizeof h, sizeof h); return h;
    case AV_SAMPLE_FMT_S32: memcpy(&w, in + i * sizeof w, sizeof w); return (int16_t)(w / 65536);
    case AV_SAMPLE_FMT_U8:  return (int16_t)((in[i] - 128) * 256);
    default: return 0;
    }
}

void mcv_audio(const AVFrame *f, uint8_t *dst, int channels) {
    if (f == NULL || dst == NULL) return;
    size_t bytes = mcv_pcm_bytes(f->nb_samples, channels);
    memset(dst, 0, bytes);
    int fmt = av_get_packed_sample_fmt((enum AVSampleFormat)f->format), planar = av_sample_fmt_is_planar((enum AVSampleFormat)f->format);
    if (bytes == 0 || f->extended_data == NULL || fmt == AV_SAMPLE_FMT_NONE) return;
    int have = f->ch_layout.nb_channels;
    for (int c = 0; c < channels && c < have; ++c) {
        const uint8_t *in = f->extended_data[planar ? c : 0];
        if (in == NULL) continue;
        for (int s = 0; s < f->nb_samples; ++s) {
            uint16_t u = (uint16_t)sample(in, fmt, planar ? (size_t)s : (size_t)s * (size_t)have + (size_t)c);
            size_t at = ((size_t)s * (size_t)channels + (size_t)c) * sizeof u;
            dst[at] = (uint8_t)(u & 0xffu);
            dst[at + 1u] = (uint8_t)(u >> 8);
        }
    }
}
