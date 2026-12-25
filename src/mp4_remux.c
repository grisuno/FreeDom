/*
 * mp4_remux -- progressive MP4 to fragments. See include/mp4_remux.h and spec/mp4_remux.md.
 */
#include "mp4_remux.h"

#include <stdlib.h>
#include <string.h>

#define KEY_FLAGS   0x02000000u    /* sample_depends_on = 2 */
#define DELTA_FLAGS 0x01010000u    /* depends on others, not a sync sample */
#define TRUN_FLAGS  0x000F01u      /* data offset; per sample: duration, size, flags, cts */
#define TRUN_REC    16u
#define TFHD_BASE_IS_MOOF 0x020000u

static uint32_t be32(const uint8_t *p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3];
}
static uint64_t be64(const uint8_t *p) { return ((uint64_t)be32(p) << 32) | be32(p + 4); }

typedef struct span { const uint8_t *p; size_t n; } span;
typedef struct box { const uint8_t *type; span body; size_t len; } box;

static int is(const box *b, const char *t) { return memcmp(b->type, t, 4) == 0; }

/* The box at the front of s: 1, or 0 when none fits. Size 0 runs to the end. */
static int box_at(span s, box *b) {
    if (s.n < 8) return 0;
    uint64_t size = be32(s.p);
    size_t hdr = 8;
    if (size == 1) {
        if (s.n < 16) return 0;
        size = be64(s.p + 8);
        hdr = 16;
    } else if (size == 0) {
        size = s.n;
    }
    if (size < hdr || size > s.n) return 0;
    b->type = s.p + 4;
    b->body = (span){ s.p + hdr, (size_t)size - hdr };
    b->len = (size_t)size;
    return 1;
}

static int find(span s, const char *t, box *b) {
    for (int i = 0; i < MRX_MAX_BOXES && box_at(s, b); ++i) {
        if (is(b, t)) return 1;
        s.p += b->len;
        s.n -= b->len;
    }
    return 0;
}

/* A full box's table: count entries of `rec` bytes after `head` bytes. 0 = absent or cut short. */
static int table(span stbl, const char *t, size_t head, size_t rec, const uint8_t **at, uint32_t *count) {
    box b;
    *at = NULL;
    *count = 0;
    if (!find(stbl, t, &b) || b.body.n < head) return 0;
    *count = be32(b.body.p + head - 4);
    *at = b.body.p + head;
    return rec == 0 || *count <= (b.body.n - head) / rec;
}

typedef struct sample { size_t off; uint32_t size, dur; int64_t dts, cts; int key; } sample;

typedef struct track {
    box      trak;
    span     stbl;
    uint32_t id, timescale;
    int64_t  shift;          /* media time presented at 0 (edit list) */
    sample  *s;
    uint32_t n;
} track;

static int64_t edit_shift(span trak) {
    box e, l;
    if (!find(trak, "edts", &e) || !find(e.body, "elst", &l) || l.body.n < 8) return 0;
    const uint8_t *p = l.body.p;
    size_t rec = p[0] == 1 ? 20 : 12, at = 8;
    for (uint32_t i = 0, n = be32(p + 4); i < n && l.body.n - at >= rec; ++i, at += rec) {
        int64_t mt = p[0] == 1 ? (int64_t)be64(p + at + 8) : (int64_t)(int32_t)be32(p + at + 4);
        if (mt >= 0 && mt <= INT32_MAX) return mt;      /* a leading empty edit is -1 */
    }
    return 0;
}

static int track_open(const box *trak, mrx_kind kind, track *t) {
    box mdia, b, minf;
    memset(t, 0, sizeof *t);
    if (!find(trak->body, "mdia", &mdia) || !find(mdia.body, "hdlr", &b) || b.body.n < 12
        || memcmp(b.body.p + 8, kind == MRX_VIDEO ? "vide" : "soun", 4) != 0) return 0;
    if (!find(mdia.body, "mdhd", &b) || b.body.n < 4) return 0;
    size_t at = b.body.p[0] == 1 ? 20 : 12;
    if (b.body.n < at + 4) return 0;
    t->timescale = be32(b.body.p + at);
    if (!find(trak->body, "tkhd", &b) || b.body.n < 4) return 0;
    at = b.body.p[0] == 1 ? 20 : 12;
    if (b.body.n < at + 4) return 0;
    t->id = be32(b.body.p + at);
    if (!find(mdia.body, "minf", &minf) || !find(minf.body, "stbl", &b)) return 0;
    t->stbl = b.body;
    t->trak = *trak;
    t->shift = edit_shift(trak->body);
    return t->timescale > 0 && t->id > 0;
}

/* Durations, decode times and composition offsets, run by run. */
static int times(track *t) {
    const uint8_t *tab;
    uint32_t runs, i = 0;
    int64_t dts = 0;
    if (!table(t->stbl, "stts", 8, 8, &tab, &runs)) return 0;
    for (uint32_t r = 0; r < runs && i < t->n; ++r) {
        uint32_t c = be32(tab + 8u * r), d = be32(tab + 8u * r + 4);
        for (; c > 0 && i < t->n; --c, ++i) { t->s[i].dts = dts; t->s[i].dur = d; dts += d; }
    }
    if (i < t->n) return 0;
    box b;
    if (!find(t->stbl, "ctts", &b)) return 1;
    if (!table(t->stbl, "ctts", 8, 8, &tab, &runs)) return 0;
    i = 0;
    for (uint32_t r = 0; r < runs && i < t->n; ++r) {
        uint32_t c = be32(tab + 8u * r);
        int64_t o = (int64_t)(int32_t)be32(tab + 8u * r + 4);
        for (; c > 0 && i < t->n; --c, ++i) t->s[i].cts = o;
    }
    return 1;
}

static int keys(track *t) {
    const uint8_t *tab;
    uint32_t n;
    box b;
    if (!find(t->stbl, "stss", &b)) {
        for (uint32_t i = 0; i < t->n; ++i) t->s[i].key = 1;
        return 1;
    }
    if (!table(t->stbl, "stss", 8, 4, &tab, &n)) return 0;
    for (uint32_t i = 0; i < n; ++i) {
        uint32_t k = be32(tab + 4u * i);
        if (k >= 1 && k <= t->n) t->s[k - 1].key = 1;
    }
    return 1;
}

/* Sizes, then where each chunk lays its samples. Everything stays inside the file, and the sum of
 * the sizes too: overlapping samples would make a small file write a huge stream. */
static int places(track *t, size_t file) {
    const uint8_t *sz, *sc, *co;
    uint32_t nsz, nsc, nco;
    box b;
    if (!find(t->stbl, "stsz", &b) || b.body.n < 12) return 0;
    uint32_t fixed = be32(b.body.p + 4);
    if (!table(t->stbl, "stsz", 12, fixed ? 0 : 4, &sz, &nsz) || nsz != t->n) return 0;
    if (!table(t->stbl, "stsc", 8, 12, &sc, &nsc) || nsc == 0) return 0;
    int wide = !table(t->stbl, "stco", 8, 4, &co, &nco);
    if (wide && !table(t->stbl, "co64", 8, 8, &co, &nco)) return 0;
    uint64_t total = 0;
    uint32_t i = 0, run = 0;
    for (uint32_t c = 0; c < nco && i < t->n; ++c) {
        while (run + 1 < nsc && be32(sc + 12u * (run + 1)) <= c + 1) run++;
        uint64_t off = wide ? be64(co + 8u * c) : be32(co + 4u * c);
        for (uint32_t k = be32(sc + 12u * run + 4); k > 0 && i < t->n; --k, ++i) {
            uint32_t size = fixed ? fixed : be32(sz + 4u * i);
            total += size;
            if (off > file || size > file - off || total > file) return 0;
            t->s[i].off = (size_t)off;
            t->s[i].size = size;
            off += size;
        }
    }
    return i == t->n;
}

typedef struct sink { uint8_t *b; size_t n, cap; int bad; } sink;

static uint8_t *room(sink *o, size_t n) {
    if (o->bad || n > SIZE_MAX / 4 - o->n) { o->bad = 1; return NULL; }
    if (o->n + n > o->cap) {
        size_t cap = (o->n + n) * 2;
        uint8_t *b = (uint8_t *)realloc(o->b, cap);
        if (b == NULL) { o->bad = 1; return NULL; }
        o->b = b;
        o->cap = cap;
    }
    uint8_t *p = o->b + o->n;
    o->n += n;
    return p;
}

static void put(sink *o, const void *src, size_t n) {
    uint8_t *p = room(o, n);
    if (p != NULL && n > 0) memcpy(p, src, n);
}
static void set32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v >> 24); p[1] = (uint8_t)(v >> 16); p[2] = (uint8_t)(v >> 8); p[3] = (uint8_t)v;
}
static void put32(sink *o, uint32_t v) { uint8_t b[4]; set32(b, v); put(o, b, 4); }

static size_t open_box(sink *o, const char *t) {
    size_t at = o->n;
    put32(o, 0);
    put(o, t, 4);
    return at;
}
static void close_box(sink *o, size_t at) {
    if (o->bad) return;
    if (o->n - at > UINT32_MAX) o->bad = 1;
    else set32(o->b + at, (uint32_t)(o->n - at));
}
/* A box of 32-bit words. */
static void words(sink *o, const char *t, const uint32_t *w, size_t n) {
    size_t at = open_box(o, t);
    for (size_t i = 0; i < n; ++i) put32(o, w[i]);
    close_box(o, at);
}

/* The track header without what moves elsewhere: its sample tables come out empty (the fragments
 * carry them) and its edit list is already applied to the times. */
static void copy_trak(sink *o, span s, int depth) {
    static const uint32_t zero[3] = { 0, 0, 0 };
    box b;
    for (int i = 0; i < MRX_MAX_BOXES && box_at(s, &b); ++i, s.p += b.len, s.n -= b.len) {
        if (is(&b, "edts") || is(&b, "udta") || is(&b, "meta") || is(&b, "tref")) continue;
        if (is(&b, "stbl")) {
            size_t at = open_box(o, "stbl");
            box d;
            if (find(b.body, "stsd", &d)) { size_t k = open_box(o, "stsd"); put(o, d.body.p, d.body.n); close_box(o, k); }
            words(o, "stts", zero, 2);
            words(o, "stsc", zero, 2);
            words(o, "stsz", zero, 3);
            words(o, "stco", zero, 2);
            close_box(o, at);
            continue;
        }
        char name[5] = { 0 };
        memcpy(name, b.type, 4);
        size_t at = open_box(o, name);
        if ((is(&b, "mdia") || is(&b, "minf")) && depth < MRX_MAX_DEPTH) copy_trak(o, b.body, depth + 1);
        else put(o, b.body.p, b.body.n);
        close_box(o, at);
    }
}

static void header(sink *o, span moov, const track *t) {
    static const char brands[] = "iso5\0\0\0\1iso5iso6mp41";
    size_t f = open_box(o, "ftyp");
    put(o, brands, sizeof brands - 1);
    close_box(o, f);
    size_t m = open_box(o, "moov");
    box b;
    if (find(moov, "mvhd", &b)) { size_t k = open_box(o, "mvhd"); put(o, b.body.p, b.body.n); close_box(o, k); }
    size_t k = open_box(o, "trak");
    copy_trak(o, t->trak.body, 0);
    close_box(o, k);
    k = open_box(o, "mvex");
    const uint32_t trex[6] = { 0, t->id, 1, 0, 0, 0 };
    words(o, "trex", trex, 6);
    close_box(o, k);
    close_box(o, m);
}

static void fragment(sink *o, const uint8_t *d, const track *t, uint32_t from, uint32_t to, uint32_t seq) {
    size_t moof = open_box(o, "moof");
    const uint32_t mfhd[2] = { 0, seq }, tfhd[2] = { TFHD_BASE_IS_MOOF, t->id };
    words(o, "mfhd", mfhd, 2);
    size_t traf = open_box(o, "traf");
    words(o, "tfhd", tfhd, 2);
    const uint32_t tfdt[3] = { 0x01000000u, (uint32_t)((uint64_t)t->s[from].dts >> 32), (uint32_t)t->s[from].dts };
    words(o, "tfdt", tfdt, 3);
    size_t trun = open_box(o, "trun");
    put32(o, 0x01000000u | TRUN_FLAGS);
    put32(o, to - from);
    size_t where = o->n;
    put32(o, 0);
    uint8_t *r = room(o, (size_t)(to - from) * TRUN_REC);
    for (uint32_t i = from; r != NULL && i < to; ++i, r += TRUN_REC) {
        const sample *s = &t->s[i];
        int64_t c = s->cts - t->shift;
        set32(r, s->dur);
        set32(r + 4, s->size);
        set32(r + 8, s->key ? KEY_FLAGS : DELTA_FLAGS);
        set32(r + 12, (uint32_t)(int32_t)(c < INT32_MIN ? INT32_MIN : c));
    }
    close_box(o, trun);
    close_box(o, traf);
    close_box(o, moof);
    if (!o->bad) set32(o->b + where, (uint32_t)(o->n - moof + 8));
    size_t mdat = open_box(o, "mdat");
    for (uint32_t i = from; i < to; ++i) put(o, d + t->s[i].off, t->s[i].size);
    close_box(o, mdat);
}

static mrx_status sample_table(track *t, size_t file) {
    box b;
    if (!find(t->stbl, "stsz", &b) || b.body.n < 12) return MRX_ERR_FORMAT;
    t->n = be32(b.body.p + 8);
    if (t->n == 0) return MRX_NONE;                 /* fragmented: the engine takes it as it is */
    if (t->n > MRX_MAX_SAMPLES) return MRX_ERR_FORMAT;
    t->s = (sample *)calloc(t->n, sizeof *t->s);
    if (t->s == NULL) return MRX_ERR_OOM;
    return places(t, file) && times(t) && keys(t) ? MRX_OK : MRX_ERR_FORMAT;
}

mrx_status mrx_track(const uint8_t *d, size_t n, mrx_kind kind, uint8_t **out, size_t *out_len) {
    if (out != NULL) *out = NULL;
    if (out_len != NULL) *out_len = 0;
    if (d == NULL || out == NULL || out_len == NULL) return MRX_ERR_FORMAT;
    box moov, b;
    if (!find((span){ d, n }, "moov", &moov)) return MRX_ERR_FORMAT;
    track t;
    int found = 0;
    span s = moov.body;
    for (int i = 0; i < MRX_MAX_BOXES && !found && box_at(s, &b); ++i, s.p += b.len, s.n -= b.len)
        found = is(&b, "trak") && track_open(&b, kind, &t);
    if (!found) return MRX_NONE;
    mrx_status st = sample_table(&t, n);
    sink o = { NULL, 0, 0, 0 };
    if (st == MRX_OK) {
        header(&o, moov.body, &t);
        const int64_t gap = (int64_t)t.timescale * MRX_FRAG_MS / 1000;
        uint32_t from = 0, seq = 1;
        for (uint32_t i = 1; i <= t.n && !o.bad; ++i)
            if (i == t.n || (t.s[i].key && t.s[i].dts - t.s[from].dts >= gap)) {
                fragment(&o, d, &t, from, i, seq++);
                from = i;
            }
        if (o.bad) st = MRX_ERR_OOM;
    }
    free(t.s);
    if (st != MRX_OK) { free(o.b); return st; }
    *out = o.b;
    *out_len = o.n;
    return MRX_OK;
}
