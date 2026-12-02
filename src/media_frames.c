/*
 * media_frames -- bounded decoded video frames (spec/media_frames.md). Pure: no I/O of its own;
 * the wire goes through the caller's read/write callbacks.
 */
#include "media_frames.h"

#include <stdlib.h>
#include <string.h>

void mf_init(mf_set *s) {
    if (s != NULL) memset(s, 0, sizeof *s);
}

void mf_free(mf_set *s) {
    if (s == NULL) return;
    for (uint32_t i = 0; i < s->n && i < MF_MAX_FRAMES; ++i) free(s->f[i].argb);
    memset(s, 0, sizeof *s);
}

static size_t frame_bytes(uint32_t w, uint32_t h) { return (size_t)w * (size_t)h * 4u; }

int mf_admit(const mf_set *s, int64_t pts_us, uint32_t w, uint32_t h) {
    if (s == NULL || w == 0 || h == 0 || w > MF_MAX_SIDE || h > MF_MAX_SIDE) return -1;
    if (pts_us < 0 || pts_us > MF_MAX_PTS_US) return -1;
    if (s->n > MF_MAX_FRAMES || s->bytes > MF_MAX_TOTAL_BYTES) return -1;
    if (frame_bytes(w, h) > MF_MAX_TOTAL_BYTES - s->bytes) return -1;
    if (s->n == MF_MAX_FRAMES) return 0;
    if (s->n > 0 && pts_us - s->f[s->n - 1].pts_us < MF_STEP_US) return 0;
    return 1;
}

int mf_push(mf_set *s, int64_t pts_us, uint32_t w, uint32_t h, uint8_t *argb) {
    if (argb == NULL || mf_admit(s, pts_us, w, h) != 1) return -1;
    mf_frame *f = &s->f[s->n++];
    f->pts_us = pts_us; f->w = w; f->h = h; f->argb = argb;
    s->bytes += frame_bytes(w, h);
    return 0;
}

int mf_at(const mf_set *s, int64_t t_us) {
    if (s == NULL || s->n == 0) return -1;
    int best = 0;
    for (uint32_t i = 1; i < s->n && i < MF_MAX_FRAMES; ++i)
        if (s->f[i].pts_us <= t_us) best = (int)i;
    return best;
}

int mf_write(mf_io_fn wr, void *ctx, const mf_set *s) {
    if (wr == NULL || s == NULL || s->n > MF_MAX_FRAMES) return -1;
    uint32_t n = s->n;
    if (wr(ctx, &n, sizeof n) != 0) return -1;
    for (uint32_t i = 0; i < n; ++i) {
        const mf_frame *f = &s->f[i];
        int64_t p = f->pts_us;
        uint32_t w = f->w, h = f->h;
        if (wr(ctx, &p, sizeof p) != 0 || wr(ctx, &w, sizeof w) != 0 || wr(ctx, &h, sizeof h) != 0
            || wr(ctx, f->argb, frame_bytes(w, h)) != 0)
            return -1;
    }
    return 0;
}

int mf_read(mf_io_fn rd, void *ctx, mf_set *out) {
    if (out == NULL) return -1;
    mf_init(out);
    if (rd == NULL) return -1;
    uint32_t n = 0;
    if (rd(ctx, &n, sizeof n) != 0 || n > MF_MAX_FRAMES) return -1;
    for (uint32_t i = 0; i < n; ++i) {
        int64_t p = 0;
        uint32_t w = 0, h = 0;
        if (rd(ctx, &p, sizeof p) != 0 || rd(ctx, &w, sizeof w) != 0 || rd(ctx, &h, sizeof h) != 0
            || mf_admit(out, p, w, h) != 1) {
            mf_free(out);
            return -1;
        }
        uint8_t *px = (uint8_t *)malloc(frame_bytes(w, h));
        if (px == NULL || rd(ctx, px, frame_bytes(w, h)) != 0 || mf_push(out, p, w, h, px) != 0) {
            free(px);
            mf_free(out);
            return -1;
        }
    }
    return 0;
}
