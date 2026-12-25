/*
 * mse_wire -- TAG_MSE framing (spec/mse.md). See include/mse_wire.h.
 */
#include "mse_wire.h"

#include <stdlib.h>
#include <string.h>

static int time_ok(int64_t t) { return t >= 0 && t <= MW_MAX_TIME_US; }

int mw_req_ok(const mw_req *q) {
    if (q == NULL || q->op == 0 || q->op >= MW_OP_END || q->player >= MW_MAX_PLAYERS || q->sb >= MW_MAX_SB) return 0;
    int carries = q->op == MW_INIT || q->op == MW_MEDIA || q->op == MW_PCM || q->op == MW_FILE;
    if (carries != (q->len > 0) || q->len > MW_MAX_PAYLOAD) return 0;
    switch (q->op) {
        case MW_OPEN:   return q->a >= 0 && q->a <= INT32_MAX;
        case MW_ADD_SB:
        case MW_EOS:    return q->a == 0 || q->a == 1;
        case MW_INIT:   return q->len <= MST_MAX_INIT_BYTES;
        case MW_MEDIA:  return time_ok(q->a) && time_ok(q->b) && q->b > q->a
                            && q->c >= -MW_MAX_TIME_US && q->c <= MW_MAX_TIME_US;
        case MW_FILE:   return q->a > 0 && q->a <= MW_MAX_TIME_US && q->len <= MW_MAX_FILE;
        case MW_PCM:    return q->a >= 8000 && q->a <= 192000 && q->b >= 1 && q->b <= 2
                            && q->len <= MW_MAX_PCM && q->len % (2 * (uint32_t)q->b) == 0;
        case MW_REMOVE: return time_ok(q->a) && time_ok(q->b);
        case MW_SEEK:   return time_ok(q->a);
        case MW_LEVEL:  return q->a >= 0 && q->a <= MW_RATE_ONE && q->b > 0 && q->b <= MW_MAX_RATE;
        default:        return 1;
    }
}

#define MOVE(io, ctx, f) ((io)((ctx), &(f), sizeof (f)) == 0)

static int head(mw_io io, void *ctx, mw_req *q) {
    return MOVE(io, ctx, q->op) && MOVE(io, ctx, q->player) && MOVE(io, ctx, q->sb) && MOVE(io, ctx, q->a)
        && MOVE(io, ctx, q->b) && MOVE(io, ctx, q->c) && MOVE(io, ctx, q->len);
}

int mw_write_req(mw_io w, void *ctx, const mw_req *q) {
    if (w == NULL || !mw_req_ok(q) || (q->len > 0 && q->bytes == NULL)) return -1;
    mw_req c = *q;
    if (!head(w, ctx, &c)) return -1;
    return c.len == 0 || w(ctx, c.bytes, c.len) == 0 ? 0 : -1;
}

int mw_read_req(mw_io r, void *ctx, mw_req *q) {
    if (q == NULL) return -1;
    memset(q, 0, sizeof *q);
    if (r == NULL || !head(r, ctx, q) || !mw_req_ok(q)) return -1;
    if (q->len == 0) return 0;
    q->bytes = (uint8_t *)malloc(q->len);
    if (q->bytes != NULL && r(ctx, q->bytes, q->len) == 0) return 0;
    free(q->bytes);
    q->bytes = NULL;
    return -1;
}

static int rep_ok(const mw_rep *p) {
    if (p->n > MW_MAX_RANGES || p->status < -1 || !time_ok(p->pos_us)
        || (p->flags & ~(MW_F_PLAYING | MW_F_WAITING | MW_F_ENDED | MW_F_SEEKING)) != 0) return 0;
    return 1;
}

static int rep_head(mw_io io, void *ctx, mw_rep *p) {
    return MOVE(io, ctx, p->status) && MOVE(io, ctx, p->flags) && MOVE(io, ctx, p->pos_us)
        && MOVE(io, ctx, p->bytes) && MOVE(io, ctx, p->n);
}

int mw_write_rep(mw_io w, void *ctx, const mw_rep *p) {
    if (w == NULL || p == NULL || !rep_ok(p)) return -1;
    mw_rep c = *p;
    if (!rep_head(w, ctx, &c)) return -1;
    return c.n == 0 || w(ctx, c.r, c.n * sizeof c.r[0]) == 0 ? 0 : -1;
}

int mw_read_rep(mw_io r, void *ctx, mw_rep *p) {
    if (p == NULL) return -1;
    memset(p, 0, sizeof *p);
    if (r == NULL || !rep_head(r, ctx, p) || !rep_ok(p)) return -1;
    if (p->n > 0 && r(ctx, p->r, p->n * sizeof p->r[0]) != 0) return -1;
    for (uint32_t i = 0; i < p->n; ++i)
        if (!time_ok(p->r[i].start_us) || !time_ok(p->r[i].end_us) || p->r[i].end_us <= p->r[i].start_us
            || (i > 0 && p->r[i].start_us <= p->r[i - 1].end_us)) return -1;
    return 0;
}
