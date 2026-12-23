#include "blur_cache.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "box_blur.h"

/* One retained blur: buf holds the input pixels, then the output, both without padding. */
typedef struct bbc_entry {
    unsigned char *buf;
    size_t         side;    /* bytes of each half */
    int            w, h;
    double         sigma;
    uint64_t       tick;
} bbc_entry;

struct bbc_cache {
    bbc_entry *e;
    size_t     cap, bytes, budget, hits;
    uint64_t   clock;
};

bbc_cache *bbc_new(size_t byte_budget, size_t max_entries) {
    if (byte_budget == 0 || max_entries == 0) return NULL;
    bbc_cache *c = (bbc_cache *)calloc(1, sizeof *c);
    if (c == NULL) return NULL;
    c->e = (bbc_entry *)calloc(max_entries, sizeof *c->e);
    if (c->e == NULL) { free(c); return NULL; }
    c->cap = max_entries;
    c->budget = byte_budget;
    return c;
}

static void drop(bbc_cache *c, bbc_entry *e) {
    if (e->buf == NULL) return;
    c->bytes -= 2u * e->side;
    free(e->buf);
    e->buf = NULL;
}

void bbc_free(bbc_cache *c) {
    if (c == NULL) return;
    for (size_t i = 0; i < c->cap; ++i) drop(c, &c->e[i]);
    free(c->e);
    free(c);
}

static int same_pixels(const bbc_entry *e, const unsigned char *px, int stride) {
    size_t row = (size_t)e->w * 4u;
    for (int y = 0; y < e->h; ++y)
        if (memcmp(e->buf + (size_t)y * row, px + (size_t)y * (size_t)stride, row) != 0) return 0;
    return 1;
}

static void copy_rows(unsigned char *to, size_t to_stride, const unsigned char *from, size_t from_stride,
                      size_t row, int h) {
    for (int y = 0; y < h; ++y) memcpy(to + (size_t)y * to_stride, from + (size_t)y * from_stride, row);
}

/* A slot for `need` bytes, evicting the least recently used until they fit. */
static bbc_entry *make_room(bbc_cache *c, size_t need) {
    for (;;) {
        bbc_entry *free_slot = NULL, *old = NULL;
        for (size_t i = 0; i < c->cap; ++i) {
            bbc_entry *e = &c->e[i];
            if (e->buf == NULL) free_slot = e;
            else if (old == NULL || e->tick < old->tick) old = e;
        }
        if (free_slot != NULL && c->bytes + need <= c->budget) return free_slot;
        if (old == NULL) return NULL;
        drop(c, old);
    }
}

/* Each channel goes through the box approximation on its own: premultiplied channels blur linearly. */
static int blur_argb(unsigned char *px, int w, int h, int stride, double sigma) {
    unsigned char *plane = (unsigned char *)malloc((size_t)w * (size_t)h);
    if (plane == NULL) return -1;
    for (int ch = 0; ch < 4; ++ch) {
        for (int y = 0; y < h; ++y) {
            const unsigned char *row = px + (size_t)y * (size_t)stride;
            for (int x = 0; x < w; ++x) plane[(size_t)y * (size_t)w + (size_t)x] = row[x * 4 + ch];
        }
        int r = bb_blur_a8(plane, w, h, w, sigma);
        if (r < 1) { free(plane); return r; }   /* the arguments decide: always on the first channel */
        for (int y = 0; y < h; ++y) {
            unsigned char *row = px + (size_t)y * (size_t)stride;
            for (int x = 0; x < w; ++x) row[x * 4 + ch] = plane[(size_t)y * (size_t)w + (size_t)x];
        }
    }
    free(plane);
    return 1;
}

int bbc_blur(bbc_cache *c, unsigned char *px, int w, int h, int stride, double sigma) {
    if (px == NULL || w <= 0 || h <= 0 || stride / 4 < w) return -1;
    if ((long long)w * h > (long long)BB_MAX_PIXELS) return -1;
    size_t row = (size_t)w * 4u, side = row * (size_t)h;
    if (c == NULL || side > c->budget / 2u) return blur_argb(px, w, h, stride, sigma);
    for (size_t i = 0; i < c->cap; ++i) {
        bbc_entry *e = &c->e[i];
        if (e->buf == NULL || e->w != w || e->h != h || e->sigma != sigma || !same_pixels(e, px, stride)) continue;
        copy_rows(px, (size_t)stride, e->buf + side, row, row, h);
        e->tick = ++c->clock;
        ++c->hits;
        return 1;
    }
    unsigned char *buf = (unsigned char *)malloc(2u * side);
    if (buf == NULL) return blur_argb(px, w, h, stride, sigma);
    copy_rows(buf, row, px, (size_t)stride, row, h);
    int r = blur_argb(px, w, h, stride, sigma);
    bbc_entry *slot = (r == 1) ? make_room(c, 2u * side) : NULL;
    if (slot == NULL) { free(buf); return r; }
    copy_rows(buf + side, row, px, (size_t)stride, row, h);
    *slot = (bbc_entry){ .buf = buf, .side = side, .w = w, .h = h, .sigma = sigma, .tick = ++c->clock };
    c->bytes += 2u * side;
    return 1;
}

size_t bbc_bytes(const bbc_cache *c) { return c != NULL ? c->bytes : 0; }
size_t bbc_hits(const bbc_cache *c) { return c != NULL ? c->hits : 0; }
