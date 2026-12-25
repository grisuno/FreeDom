/*
 * fuzz_media_frames -- hostile parent replies against the worker's frame reader (spec/media_frames.md).
 * Oracles: no crash/UB/leak; an accepted set obeys every bound (count, sides, bytes, spacing); a
 * re-encoded accepted set reads back identical; mf_at stays in range.
 */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "media_frames.h"
#include "media_pcm.h"

typedef struct src { const uint8_t *d; size_t len, pos; } src;
static int rd(void *c, void *buf, size_t n) {
    src *s = (src *)c;
    if (s->len - s->pos < n) return -1;
    memcpy(buf, s->d + s->pos, n);
    s->pos += n;
    return 0;
}
typedef struct sink { uint8_t *b; size_t len, cap; } sink;
static int wr(void *c, void *buf, size_t n) {
    sink *k = (sink *)c;
    if (k->len + n > k->cap) {
        size_t nc = (k->len + n) * 2;
        uint8_t *nb = (uint8_t *)realloc(k->b, nc);
        if (nb == NULL) return -1;
        k->b = nb; k->cap = nc;
    }
    memcpy(k->b + k->len, buf, n);
    k->len += n;
    return 0;
}

static void sound(const uint8_t *data, size_t size) {
    src s = { data, size, 0 };
    mpc_set a, b;
    if (mpc_read(rd, &s, &a) != 0) { if (a.pcm != NULL || a.bytes != 0) abort(); return; }
    if (a.bytes > MPC_MAX_BYTES || (a.bytes > 0 && (a.ch == 0 || a.ch > MPC_MAX_CH || a.bytes % (2 * a.ch) != 0))) abort();
    sink k = { 0 };
    if (mpc_write(wr, &k, &a) != 0) abort();
    src s2 = { k.b, k.len, 0 };
    if (mpc_read(rd, &s2, &b) != 0 || b.bytes != a.bytes || (a.bytes > 0 && memcmp(a.pcm, b.pcm, a.bytes) != 0)) abort();
    free(k.b);
    mpc_free(&a);
    mpc_free(&b);
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    sound(data, size);
    src s = { data, size, 0 };
    mf_set a;
    if (mf_read(rd, &s, &a) != 0) {
        if (a.n != 0 || a.bytes != 0) abort();
        return 0;
    }
    if (a.n > MF_MAX_FRAMES || a.bytes > MF_MAX_TOTAL_BYTES) abort();
    for (uint32_t i = 0; i < a.n; ++i) {
        if (a.f[i].w == 0 || a.f[i].h == 0 || a.f[i].w > MF_MAX_SIDE || a.f[i].h > MF_MAX_SIDE) abort();
        if (i > 0 && a.f[i].pts_us - a.f[i - 1].pts_us < MF_STEP_US) abort();
    }
    int64_t t = 0;
    if (size >= 8) memcpy(&t, data, 8);
    int at = mf_at(&a, t);
    if ((a.n == 0) != (at == -1) || at >= (int)a.n) abort();
    sink k = { 0 };
    if (mf_write(wr, &k, &a) != 0) abort();
    src s2 = { k.b, k.len, 0 };
    mf_set b;
    if (mf_read(rd, &s2, &b) != 0 || b.n != a.n || s2.pos != k.len) abort();
    for (uint32_t i = 0; i < a.n; ++i)
        if (memcmp(a.f[i].argb, b.f[i].argb, (size_t)a.f[i].w * a.f[i].h * 4) != 0) abort();
    free(k.b);
    mf_free(&a);
    mf_free(&b);
    return 0;
}
