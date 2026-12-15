/*
 * fmp4 -- ISO BMFF byte stream segmentation (spec/mse.md). See include/fmp4.h.
 */
#include "fmp4.h"

#include <string.h>

#define US_PER_S 1000000
#define TRUN_DATA_OFFSET 0x001u
#define TRUN_FIRST_FLAGS 0x004u
#define TRUN_DURATION    0x100u
#define TRUN_SIZE        0x200u
#define TRUN_FLAGS       0x400u
#define TRUN_CTS         0x800u
#define TFHD_BASE_OFFSET 0x01u
#define TFHD_DESC_INDEX  0x02u
#define TFHD_DURATION    0x08u

static uint32_t be32(const uint8_t *p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3];
}
static uint64_t be64(const uint8_t *p) { return ((uint64_t)be32(p) << 32) | be32(p + 4); }
static uint32_t flags24(const uint8_t *p) { return be32(p) & 0xFFFFFFu; }

typedef struct box { const uint8_t *type, *body; size_t body_len, len; } box;

/* The box at the front of p[0..n): 1 complete, 0 needs more bytes, -1 impossible. With n >= 8 the
 * type is set whatever the answer. */
static int box_at(const uint8_t *p, size_t n, box *b) {
    if (n < 8) return 0;
    b->type = p + 4;
    uint64_t size = be32(p);
    size_t hdr = 8;
    if (size == 1) {
        if (n < 16) return 0;
        size = be64(p + 8);
        hdr = 16;
    }
    if (size < hdr || size > F4_MAX_SEGMENT) return -1;   /* size 0 (to the end) never ends here */
    b->body = p + hdr;
    b->body_len = (size_t)size - hdr;
    b->len = (size_t)size;
    return (size_t)size <= n ? 1 : 0;
}

static int is(const box *b, const char *t) { return memcmp(b->type, t, 4) == 0; }

/* Rescales a track time to microseconds; -1 when it leaves the representable range. */
static int to_us(int64_t v, uint32_t timescale, int64_t *out) {
    if (timescale == 0) return -1;
    int64_t whole = v / (int64_t)timescale, rest = v % (int64_t)timescale;
    if (whole > F4_MAX_TIME_US / US_PER_S || whole < -(F4_MAX_TIME_US / US_PER_S)) return -1;
    *out = whole * US_PER_S + rest * US_PER_S / (int64_t)timescale;
    return 0;
}

typedef struct walk { int boxes; f4_init *in; uint32_t movie_scale; } walk;

static void mvhd(walk *wk, const box *b) {
    const uint8_t *p = b->body;
    uint64_t dur = 0;
    uint32_t ts = 0;
    if (b->body_len >= 32 && p[0] == 1) { ts = be32(p + 20); dur = be64(p + 24); }
    else if (b->body_len >= 20 && p[0] == 0) { ts = be32(p + 12); dur = be32(p + 16); if (dur == UINT32_MAX) dur = 0; }
    wk->movie_scale = ts;
    if (dur <= INT64_MAX && dur > 0) (void)to_us((int64_t)dur, ts, &wk->in->duration_us);
}

static void mehd(walk *wk, const box *b) {
    const uint8_t *p = b->body;
    uint64_t dur = 0;
    if (b->body_len >= 12 && p[0] == 1) dur = be64(p + 4);
    else if (b->body_len >= 8 && p[0] == 0) dur = be32(p + 4);
    if (dur <= INT64_MAX && dur > 0) (void)to_us((int64_t)dur, wk->movie_scale, &wk->in->duration_us);
}

static void tkhd(f4_track *t, const box *b, uint32_t *w, uint32_t *h) {
    const uint8_t *p = b->body;
    if (b->body_len < 4) return;
    size_t id_at = p[0] == 1 ? 20 : 12, dim_at = p[0] == 1 ? 88 : 76;
    if (b->body_len >= id_at + 4) t->id = be32(p + id_at);
    if (b->body_len >= dim_at + 8) { *w = be32(p + dim_at) >> 16; *h = be32(p + dim_at + 4) >> 16; }
}

static void mdhd(f4_track *t, const box *b) {
    const uint8_t *p = b->body;
    if (b->body_len >= 24 && p[0] == 1) t->timescale = be32(p + 20);
    else if (b->body_len >= 16 && p[0] == 0) t->timescale = be32(p + 12);
}

/* The first entry that presents media gives the shift; leading empty edits are ignored. */
static void elst(f4_track *t, const box *b) {
    const uint8_t *p = b->body;
    if (b->body_len < 8) return;
    size_t entry = p[0] == 1 ? 20 : 12, at = 8;
    for (uint32_t i = 0, n = be32(p + 4); i < n && b->body_len - at >= entry; ++i, at += entry) {
        int64_t mt = p[0] == 1 ? (int64_t)be64(p + at + 8) : (int64_t)(int32_t)be32(p + at + 4);
        if (mt >= 0 && mt <= UINT32_MAX) { t->edit_shift = mt; return; }
    }
}

static f4_track *track_by_id(f4_init *in, uint32_t id) {
    for (int i = 0; i < in->n; ++i) if (in->t[i].id == id) return &in->t[i];
    return NULL;
}

/* Walks moov; a trak fills *t and is kept when it ends. */
static void moov_walk(walk *wk, const uint8_t *p, size_t n, int depth, f4_track *t, uint32_t *w, uint32_t *h) {
    box b;
    for (size_t off = 0; off < n && wk->boxes < F4_MAX_BOXES; off += b.len) {
        wk->boxes++;
        if (box_at(p + off, n - off, &b) != 1) return;
        int deeper = depth < F4_MAX_DEPTH;
        if (t == NULL) {
            if (is(&b, "mvhd")) mvhd(wk, &b);
            else if (is(&b, "mehd")) mehd(wk, &b);
            else if (is(&b, "trex") && b.body_len >= 16) {
                f4_track *k = track_by_id(wk->in, be32(b.body + 4));
                if (k != NULL) k->default_dur = be32(b.body + 12);
            } else if (is(&b, "mvex") && deeper) {
                moov_walk(wk, b.body, b.body_len, depth + 1, NULL, w, h);
            } else if (is(&b, "trak") && deeper && wk->in->n < F4_MAX_TRACKS) {
                f4_track k;
                uint32_t tw = 0, th = 0;
                memset(&k, 0, sizeof k);
                moov_walk(wk, b.body, b.body_len, depth + 1, &k, &tw, &th);
                if (k.timescale == 0 || !(k.video || k.audio)) continue;
                if (k.video && wk->in->width == 0 && tw > 0 && th > 0 && tw <= F4_MAX_DIM && th <= F4_MAX_DIM) {
                    wk->in->width = tw;
                    wk->in->height = th;
                }
                wk->in->t[wk->in->n++] = k;
            }
            continue;
        }
        if (is(&b, "tkhd")) tkhd(t, &b, w, h);
        else if (is(&b, "mdhd")) mdhd(t, &b);
        else if (is(&b, "elst")) elst(t, &b);
        else if (is(&b, "hdlr") && b.body_len >= 12) {
            t->video = memcmp(b.body + 8, "vide", 4) == 0;
            t->audio = memcmp(b.body + 8, "soun", 4) == 0;
        } else if ((is(&b, "mdia") || is(&b, "edts")) && deeper) {
            moov_walk(wk, b.body, b.body_len, depth + 1, t, w, h);
        }
    }
}

/* Presentation span of one track fragment, in track units. */
typedef struct span { int64_t dts, lo, hi; int any; } span;

static int add_ok(int64_t a, int64_t b, int64_t *out) {
    if ((b > 0 && a > INT64_MAX - b) || (b < 0 && a < INT64_MIN - b)) return 0;
    *out = a + b;
    return 1;
}

static int trun(span *s, const box *b, uint32_t dflt) {
    const uint8_t *p = b->body;
    if (b->body_len < 8) return -1;
    uint32_t fl = flags24(p), count = be32(p + 4);
    int v1 = p[0] != 0;
    size_t at = 8;
    if (fl & TRUN_DATA_OFFSET) at += 4;
    if (fl & TRUN_FIRST_FLAGS) at += 4;
    size_t dur_at = 0, cts_at = 0, rec = 0;
    if (fl & TRUN_DURATION) { dur_at = rec; rec += 4; }
    if (fl & TRUN_SIZE)  rec += 4;
    if (fl & TRUN_FLAGS) rec += 4;
    if (fl & TRUN_CTS) { cts_at = rec; rec += 4; }
    if (at > b->body_len || (rec > 0 && count > (b->body_len - at) / rec)) return -1;
    if (count == 0) return 0;
    if (!(fl & (TRUN_DURATION | TRUN_CTS))) {   /* every sample alike: no loop over a hostile count */
        uint64_t total = (uint64_t)count * dflt;
        int64_t end;
        if (total > INT64_MAX || !add_ok(s->dts, (int64_t)total, &end)) return -1;
        if (!s->any || s->dts < s->lo) s->lo = s->dts;
        if (!s->any || end > s->hi) s->hi = end;
        s->any = 1;
        s->dts = end;
        return 0;
    }
    for (uint32_t i = 0; i < count; ++i, at += rec) {
        uint32_t dur = (fl & TRUN_DURATION) ? be32(p + at + dur_at) : dflt;
        uint32_t raw = (fl & TRUN_CTS) ? be32(p + at + cts_at) : 0;
        int64_t cts = v1 ? (int64_t)(int32_t)raw : (int64_t)raw, pts, end;
        if (!add_ok(s->dts, cts, &pts) || !add_ok(pts, dur, &end) || !add_ok(s->dts, dur, &s->dts)) return -1;
        if (!s->any || pts < s->lo) s->lo = pts;
        if (!s->any || end > s->hi) s->hi = end;
        s->any = 1;
    }
    return 0;
}

static int traf(const uint8_t *p, size_t n, f4_init *in, f4_seg *seg, int *any) {
    f4_track *t = NULL;
    uint32_t dflt = 0;
    span s = { 0, 0, 0, 0 };
    box b;
    int boxes = 0;
    for (size_t off = 0; off < n; off += b.len) {
        if (++boxes > F4_MAX_BOXES || box_at(p + off, n - off, &b) != 1) return -1;
        if (is(&b, "tfhd")) {
            if (b.body_len < 8) return -1;
            t = track_by_id(in, be32(b.body + 4));
            if (t == NULL) return 0;             /* a track of no kind we play */
            dflt = t->default_dur;
            uint32_t fl = flags24(b.body);
            size_t at = 8 + ((fl & TFHD_BASE_OFFSET) ? 8u : 0u) + ((fl & TFHD_DESC_INDEX) ? 4u : 0u);
            if ((fl & TFHD_DURATION) && b.body_len >= at + 4) dflt = be32(b.body + at);
        } else if (is(&b, "tfdt")) {
            uint64_t v = 0;
            if (b.body_len >= 12 && b.body[0] == 1) v = be64(b.body + 4);
            else if (b.body_len >= 8 && b.body[0] == 0) v = be32(b.body + 4);
            else return -1;
            if (v > INT64_MAX) return -1;
            s.dts = (int64_t)v;
        } else if (is(&b, "trun") && t != NULL) {
            if (trun(&s, &b, dflt) != 0) return -1;
        }
    }
    if (t == NULL || !s.any) return 0;
    int64_t lo, hi, a, z;
    if (!add_ok(s.lo, -t->edit_shift, &lo) || !add_ok(s.hi, -t->edit_shift, &hi)) return -1;
    if (to_us(lo, t->timescale, &a) != 0 || to_us(hi, t->timescale, &z) != 0) return -1;
    if (!*any || a < seg->start_us) seg->start_us = a;
    if (!*any || z > seg->end_us) seg->end_us = z;
    *any = 1;
    return 0;
}

static f4_kind media(const box *moof, f4_init *in, f4_seg *seg) {
    if (in->n == 0) return F4_ERROR;
    int any = 0, boxes = 0;
    box b;
    for (size_t off = 0; off < moof->body_len; off += b.len) {
        if (++boxes > F4_MAX_BOXES || box_at(moof->body + off, moof->body_len - off, &b) != 1) return F4_ERROR;
        if (is(&b, "traf") && traf(b.body, b.body_len, in, seg, &any) != 0) return F4_ERROR;
    }
    if (!any) return F4_SKIP;
    if (seg->start_us < 0) seg->start_us = 0;      /* priming samples before the presentation */
    return seg->end_us > seg->start_us ? F4_MEDIA : F4_SKIP;
}

f4_kind f4_next(const uint8_t *d, size_t n, f4_init *init, f4_seg *seg) {
    if (seg != NULL) memset(seg, 0, sizeof *seg);
    if (d == NULL || init == NULL || seg == NULL) return F4_ERROR;
    box b, c;
    int r = box_at(d, n, &b);
    if (r < 0 || (n >= 8 && (is(&b, "mdat")))) return F4_ERROR;
    if (r == 0) return F4_MORE;
    if (is(&b, "ftyp") || is(&b, "moov")) {
        c = b;
        size_t at = 0;
        if (is(&b, "ftyp")) {
            at = b.len;
            r = box_at(d + at, n - at, &c);
            if (r < 0) return F4_ERROR;
            if (r == 0) return F4_MORE;
            if (!is(&c, "moov")) { seg->len = at; return F4_SKIP; }
        }
        f4_init in;
        memset(&in, 0, sizeof in);
        walk wk = { 0, &in, 0 };
        uint32_t w = 0, h = 0;
        moov_walk(&wk, c.body, c.body_len, 0, NULL, &w, &h);
        if (in.n == 0) return F4_ERROR;
        *init = in;
        seg->len = at + c.len;
        return F4_INIT;
    }
    if (is(&b, "moof")) {
        size_t at = b.len;                         /* moof [free...] mdat */
        for (int i = 0; i < F4_MAX_BOXES; ++i) {
            r = box_at(d + at, n - at, &c);
            if (r < 0 || at > F4_MAX_SEGMENT) return F4_ERROR;
            if (r == 0) return F4_MORE;
            at += c.len;
            if (is(&c, "mdat")) { seg->len = at; return media(&b, init, seg); }
            if (is(&c, "moof") || is(&c, "moov")) return F4_ERROR;
        }
        return F4_ERROR;
    }
    seg->len = b.len;
    return F4_SKIP;
}
