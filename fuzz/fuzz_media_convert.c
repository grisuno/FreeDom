/* fuzz_media_convert -- one converter across frames of hostile geometry and pixel format
 * (spec/media_convert.md): the canary after mcv_video_bytes never changes. libswscale itself is not
 * instrumented, so the canary is the oracle, not ASan. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "media_convert.h"

#define FMZ_CANARY 128u
#define FMZ_MAX 300

static const int k_fmts[] = { AV_PIX_FMT_YUV420P, AV_PIX_FMT_YUV422P, AV_PIX_FMT_YUV444P,
                              AV_PIX_FMT_NV12, AV_PIX_FMT_YUV420P10LE, AV_PIX_FMT_GRAY8, AV_PIX_FMT_RGB24 };

int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n) {
    if (n < 7) return 0;
    int w = 1 + (d[0] | (d[1] & 1) << 8) % FMZ_MAX, h = 1 + d[2] % 64;
    size_t bytes = mcv_video_bytes(w, h);
    uint8_t *out = malloc(bytes + FMZ_CANARY);
    struct SwsContext *sws = NULL;
    if (out == NULL) return 0;
    memset(out + bytes, 0x5A, FMZ_CANARY);
    for (size_t at = 3; at + 4 <= n && at < 35; at += 4) {
        AVFrame *f = av_frame_alloc();
        if (f == NULL) break;
        f->width = 1 + (d[at] | (d[at + 1] & 1) << 8) % FMZ_MAX;
        f->height = 1 + d[at + 2] % 64;
        f->format = k_fmts[d[at + 3] % (sizeof k_fmts / sizeof k_fmts[0])];
        if (av_frame_get_buffer(f, 0) == 0) {
            memset(f->data[0], d[at], (size_t)f->linesize[0] * (size_t)f->height);
            (void)mcv_video(&sws, f, out, w, h);
            for (unsigned i = 0; i < FMZ_CANARY; ++i) if (out[bytes + i] != 0x5A) abort();
        }
        av_frame_free(&f);
    }
    AVFrame *a = av_frame_alloc();
    if (a != NULL) {
        a->format = (d[0] & 1) ? AV_SAMPLE_FMT_FLTP : AV_SAMPLE_FMT_S16;
        a->nb_samples = 1 + d[1];
        av_channel_layout_default(&a->ch_layout, 1 + d[2] % 12);
        int ch = 1 + d[3] % 12;
        size_t pb = mcv_pcm_bytes(a->nb_samples, ch);
        uint8_t *pcm = malloc(pb);
        if (pcm != NULL && av_frame_get_buffer(a, 0) == 0) {
            memset(a->extended_data[0], d[4], (size_t)a->linesize[0]);
            mcv_audio(a, pcm, ch);
        }
        free(pcm);
        av_frame_free(&a);
    }
    sws_freeContext(sws);
    free(out);
    return 0;
}
