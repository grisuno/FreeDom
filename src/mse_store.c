/*
 * mse_store -- one SourceBuffer's coded segments (spec/mse.md). See include/mse_store.h.
 */
#include "mse_store.h"

#include <stdlib.h>
#include <string.h>

void mst_open(mst_store *s, size_t max_bytes) {
    if (s == NULL) return;
    memset(s, 0, sizeof *s);
    s->max_bytes = max_bytes;
}

void mst_close(mst_store *s) {
    if (s == NULL) return;
    for (uint32_t i = 0; i < s->ninit; ++i) free(s->init[i].d);
    for (size_t i = 0; i < s->n; ++i) free(s->seg[i].d);
    free(s->seg);
    memset(s, 0, sizeof *s);
}

static uint8_t *copy(const uint8_t *d, size_t len) {
    uint8_t *c = (uint8_t *)malloc(len);
    if (c != NULL) memcpy(c, d, len);
    return c;
}

/* A slot no stored segment refers to, or -1 (a page that switches quality forever reuses them). */
static long free_init_slot(const mst_store *s) {
    if (s->ninit < MST_MAX_INITS) return (long)s->ninit;
    for (uint32_t k = 0; k < s->ninit; ++k) {
        size_t i = 0;
        while (i < s->n && s->seg[i].init != k) ++i;
        if (i == s->n) return (long)k;
    }
    return -1;
}

mst_status mst_set_init(mst_store *s, const uint8_t *d, size_t len) {
    if (s == NULL || d == NULL || len == 0 || len > MST_MAX_INIT_BYTES) return MST_ERR_ARG;
    for (uint32_t i = 0; i < s->ninit; ++i)
        if (s->init[i].len == len && memcmp(s->init[i].d, d, len) == 0) { s->cur_init = i; return MST_OK; }
    long at = free_init_slot(s);
    if (at < 0) return MST_ERR_QUOTA;
    uint8_t *c = copy(d, len);
    if (c == NULL) return MST_ERR_OOM;
    if ((uint32_t)at < s->ninit) free(s->init[at].d);
    else s->ninit++;
    s->init[at] = (mst_init){ c, len };
    s->cur_init = (uint32_t)at;
    return MST_OK;
}

static void drop(mst_store *s, size_t from, size_t to) {
    if (from >= to) return;
    for (size_t i = from; i < to; ++i) { s->bytes -= s->seg[i].len; free(s->seg[i].d); }
    memmove(s->seg + from, s->seg + to, (s->n - to) * sizeof *s->seg);
    s->n -= to - from;
}

/* First segment whose start is >= t. */
static size_t lower(const mst_store *s, int64_t t) {
    size_t lo = 0, hi = s->n;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (s->seg[mid].start_us < t) lo = mid + 1; else hi = mid;
    }
    return lo;
}

mst_status mst_add(mst_store *s, int64_t start_us, int64_t end_us, int64_t offset_us,
                   const uint8_t *d, size_t len) {
    if (s == NULL || d == NULL || len == 0 || start_us < 0 || end_us <= start_us) return MST_ERR_ARG;
    if (s->ninit == 0) return MST_ERR_NO_INIT;
    size_t from = lower(s, start_us), to = lower(s, end_us), freed = 0;
    for (size_t i = from; i < to; ++i) freed += s->seg[i].len;
    if (len > s->max_bytes || s->bytes - freed > s->max_bytes - len) return MST_ERR_QUOTA;
    if (s->n - (to - from) >= MST_MAX_SEGS) return MST_ERR_QUOTA;
    uint8_t *c = copy(d, len);
    if (c == NULL) return MST_ERR_OOM;
    if (s->n == s->cap) {
        size_t nc = s->cap ? s->cap * 2 : 64;
        mst_seg *ns = (mst_seg *)realloc(s->seg, nc * sizeof *ns);
        if (ns == NULL) { free(c); return MST_ERR_OOM; }
        s->seg = ns;
        s->cap = nc;
    }
    drop(s, from, to);
    if (from > 0 && s->seg[from - 1].end_us > start_us) s->seg[from - 1].end_us = start_us;
    memmove(s->seg + from + 1, s->seg + from, (s->n - from) * sizeof *s->seg);
    s->seg[from] = (mst_seg){ start_us, end_us, offset_us, s->cur_init, c, len };
    s->n++;
    s->bytes += len;
    return MST_OK;
}

mst_status mst_set_file(mst_store *s, int64_t end_us, const uint8_t *d, size_t len) {
    if (s == NULL || d == NULL || len == 0 || end_us <= 0) return MST_ERR_ARG;
    if (len > s->max_bytes) return MST_ERR_QUOTA;
    mst_seg *g = (mst_seg *)calloc(1, sizeof *g);
    uint8_t *c = copy(d, len);
    if (g == NULL || c == NULL) { free(g); free(c); return MST_ERR_OOM; }
    size_t max = s->max_bytes;
    mst_close(s);
    mst_open(s, max);
    *g = (mst_seg){ 0, end_us, 0, MST_NO_INIT, c, len };
    s->seg = g;
    s->n = s->cap = 1;
    s->bytes = len;
    return MST_OK;
}

void mst_remove(mst_store *s, int64_t a_us, int64_t b_us) {
    if (s == NULL || b_us <= a_us) return;
    size_t from = lower(s, a_us), to = from;
    while (to < s->n && s->seg[to].end_us <= b_us) ++to;
    drop(s, from, to);
}

long mst_find(const mst_store *s, int64_t t_us) {
    if (s == NULL) return -1;
    size_t i = lower(s, t_us);
    if (i < s->n && s->seg[i].start_us == t_us) return (long)i;
    if (i > 0 && s->seg[i - 1].end_us > t_us) return (long)(i - 1);
    if (i < s->n && s->seg[i].start_us - t_us <= MST_GAP_US) return (long)i;
    return -1;
}

size_t mst_ranges(const mst_store *s, mst_range *out, size_t max) {
    if (s == NULL || out == NULL || max == 0) return 0;
    size_t k = 0;
    for (size_t i = 0; i < s->n; ++i) {
        const mst_seg *g = &s->seg[i];
        if (k > 0 && g->start_us - out[k - 1].end_us <= MST_GAP_US) { out[k - 1].end_us = g->end_us; continue; }
        if (k == max) break;
        out[k++] = (mst_range){ g->start_us, g->end_us };
    }
    return k;
}
