/*
 * libFuzzer harness for mse_wire (spec/mse.md): the parent reads requests a compromised worker wrote.
 *
 * Oracle: an accepted request obeys every bound (mw_req_ok) and re-encodes to bytes that read back
 * equal; an accepted reply re-encodes and reads back too.
 *
 * Build & run: make fuzz-mw
 */
#include "mse_wire.h"

#include <stdlib.h>
#include <string.h>

typedef struct io { const uint8_t *in; size_t n, at; uint8_t *out; size_t on, ocap; } io;

static int rd(void *c, void *b, size_t n) {
    io *p = (io *)c;
    if (n > p->n - p->at) return -1;
    memcpy(b, p->in + p->at, n);
    p->at += n;
    return 0;
}
static int wr(void *c, void *b, size_t n) {
    io *p = (io *)c;
    if (n > p->ocap - p->on) return -1;
    if (n != 0) memcpy(p->out + p->on, b, n);
    p->on += n;
    return 0;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    size_t cap = size + 4096;
    uint8_t *buf = (uint8_t *)malloc(cap);
    if (buf == NULL) return 0;
    io a = { .in = data, .n = size };
    mw_req q;
    if (mw_read_req(rd, &a, &q) == 0) {
        if (!mw_req_ok(&q) || (q.len > 0) != (q.bytes != NULL)) abort();
        io w = { .out = buf, .ocap = cap };
        if (mw_write_req(wr, &w, &q) != 0) abort();
        io b = { .in = buf, .n = w.on };
        mw_req g;
        if (mw_read_req(rd, &b, &g) != 0) abort();
        if (g.op != q.op || g.player != q.player || g.sb != q.sb || g.a != q.a || g.b != q.b
            || g.c != q.c || g.len != q.len
            || (q.len > 0 && memcmp(g.bytes, q.bytes, q.len) != 0)) abort();
        free(g.bytes);
        free(q.bytes);
    }
    io c = { .in = data, .n = size };
    mw_rep p;
    if (mw_read_rep(rd, &c, &p) == 0) {
        if (p.n > MW_MAX_RANGES) abort();
        io w = { .out = buf, .ocap = cap };
        if (mw_write_rep(wr, &w, &p) != 0) abort();
        io b = { .in = buf, .n = w.on };
        mw_rep g;
        if (mw_read_rep(rd, &b, &g) != 0 || g.n != p.n || g.pos_us != p.pos_us) abort();
    }
    free(buf);
    return 0;
}
