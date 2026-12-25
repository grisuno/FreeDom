/*
 * media_pcm -- see include/media_pcm.h.
 */
#include "media_pcm.h"

#include <stdlib.h>
#include <string.h>

void mpc_init(mpc_set *s) { if (s != NULL) memset(s, 0, sizeof *s); }

void mpc_free(mpc_set *s) {
    if (s == NULL) return;
    free(s->pcm);
    memset(s, 0, sizeof *s);
}

static int format_ok(uint32_t rate, uint32_t ch, uint64_t bytes) {
    return rate >= MPC_MIN_RATE && rate <= MPC_MAX_RATE && ch >= 1 && ch <= MPC_MAX_CH && bytes > 0
        && bytes <= MPC_MAX_BYTES && bytes % (2u * ch) == 0;
}

int mpc_push(mpc_set *s, uint32_t rate, uint32_t ch, const uint8_t *b, size_t n) {
    if (s == NULL || b == NULL || !format_ok(rate, ch, n) || n > MPC_MAX_BYTES - s->bytes) return -1;
    if (s->bytes > 0 && (s->rate != rate || s->ch != ch)) return -1;
    if (s->bytes + n > s->cap) {
        size_t cap = (s->bytes + n) * 2;
        if (cap > MPC_MAX_BYTES) cap = MPC_MAX_BYTES;
        int16_t *p = (int16_t *)realloc(s->pcm, cap);
        if (p == NULL) return -1;
        s->pcm = p;
        s->cap = cap;
    }
    memcpy((uint8_t *)s->pcm + s->bytes, b, n);
    s->bytes += n;
    s->rate = rate;
    s->ch = ch;
    return 0;
}

int mpc_write(mf_io_fn wr, void *ctx, const mpc_set *s) {
    if (wr == NULL || s == NULL) return -1;
    uint32_t rate = s->bytes > 0 ? s->rate : 0, ch = s->bytes > 0 ? s->ch : 0;
    uint64_t n = s->bytes;
    if (n > 0 && !format_ok(rate, ch, n)) return -1;
    if (wr(ctx, &rate, sizeof rate) != 0 || wr(ctx, &ch, sizeof ch) != 0 || wr(ctx, &n, sizeof n) != 0) return -1;
    return n == 0 ? 0 : wr(ctx, s->pcm, s->bytes);
}

int mpc_read(mf_io_fn rd, void *ctx, mpc_set *out) {
    if (out == NULL) return -1;
    mpc_init(out);
    uint32_t rate = 0, ch = 0;
    uint64_t n = 0;
    if (rd == NULL || rd(ctx, &rate, sizeof rate) != 0 || rd(ctx, &ch, sizeof ch) != 0 || rd(ctx, &n, sizeof n) != 0) return -1;
    if (rate == 0 && ch == 0 && n == 0) return 0;
    if (!format_ok(rate, ch, n)) return -1;
    out->pcm = (int16_t *)malloc((size_t)n);
    if (out->pcm == NULL || rd(ctx, out->pcm, (size_t)n) != 0) { mpc_free(out); return -1; }
    out->bytes = out->cap = (size_t)n;
    out->rate = rate;
    out->ch = ch;
    return 0;
}
