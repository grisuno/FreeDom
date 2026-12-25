/*
 * media_probe -- container metadata without decoding (spec/media_probe.md).
 */
#include "media_probe.h"
#include "media_probe_audio.h"

#include <math.h>
#include <string.h>

static uint32_t be32(const uint8_t *p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3];
}
static uint64_t be64(const uint8_t *p) { return ((uint64_t)be32(p) << 32) | be32(p + 4); }

typedef struct walk { int boxes; mpr_info *out; int have_meta; } walk;

static void set_duration(mpr_info *o, double d) {
    if (isfinite(d) && d > 0.0 && d <= MPR_MAX_DURATION_S) o->duration_s = d;
}
static void set_dims(mpr_info *o, uint32_t w, uint32_t h) {
    if (o->width != 0 || w == 0 || h == 0 || w > MPR_MAX_DIM || h > MPR_MAX_DIM) return;
    o->width = w;
    o->height = h;
}

/* --- ISO BMFF --- */

/* Walks the boxes in [p, p+n); a trak's handler and tkhd size are matched when the trak ends. */
static void mp4_walk(walk *wk, const uint8_t *p, size_t n, int depth, uint32_t *tw, uint32_t *th,
                     char *hdlr) {
    size_t off = 0;
    while (off + 8 <= n && wk->boxes < MPR_MAX_BOXES) {
        wk->boxes++;
        uint64_t size = be32(p + off);
        const uint8_t *type = p + off + 4;
        size_t hdr = 8;
        if (size == 1) {
            if (off + 16 > n) return;
            size = be64(p + off + 8);
            hdr = 16;
        } else if (size == 0) {
            size = n - off;
        }
        if (size < hdr || size > n - off) {
            if (size < hdr) return;
            size = n - off;   /* a box claiming more than its parent: read what is there */
        }
        const uint8_t *body = p + off + hdr;
        size_t blen = (size_t)size - hdr;
        if (memcmp(type, "moov", 4) == 0 && depth < MPR_MAX_DEPTH) {
            mp4_walk(wk, body, blen, depth + 1, tw, th, hdlr);
        } else if (memcmp(type, "trak", 4) == 0 && depth < MPR_MAX_DEPTH) {
            uint32_t w = 0, h = 0;
            char hd[5] = "";
            mp4_walk(wk, body, blen, depth + 1, &w, &h, hd);
            if (memcmp(hd, "vide", 4) == 0) { wk->out->has_video = 1; set_dims(wk->out, w, h); }
            else if (memcmp(hd, "soun", 4) == 0) wk->out->has_audio = 1;
        } else if ((memcmp(type, "mdia", 4) == 0) && depth < MPR_MAX_DEPTH) {
            mp4_walk(wk, body, blen, depth + 1, tw, th, hdlr);
        } else if (memcmp(type, "mvhd", 4) == 0 && blen >= 4) {
            uint32_t ts = 0;
            uint64_t dur = 0;
            if (body[0] == 1 && blen >= 32) { ts = be32(body + 20); dur = be64(body + 24); }
            else if (body[0] == 0 && blen >= 20) { ts = be32(body + 12); dur = be32(body + 16); }
            if (ts > 0 && dur != UINT64_MAX && dur != 0xFFFFFFFFu) set_duration(wk->out, (double)dur / ts);
            wk->have_meta = 1;
        } else if (memcmp(type, "tkhd", 4) == 0 && blen >= 4 && tw != NULL) {
            size_t at = (body[0] == 1) ? 88 : 76;
            if (blen >= at + 8) { *tw = be32(body + at) >> 16; *th = be32(body + at + 4) >> 16; }
        } else if (memcmp(type, "hdlr", 4) == 0 && blen >= 12 && hdlr != NULL) {
            memcpy(hdlr, body + 8, 4);
            hdlr[4] = '\0';
        }
        off += (size_t)size;
    }
}

static int is_mp4(const uint8_t *d, size_t n) {
    if (n < 8) return 0;
    const uint8_t *t = d + 4;
    return memcmp(t, "ftyp", 4) == 0 || memcmp(t, "moov", 4) == 0 || memcmp(t, "mdat", 4) == 0
        || memcmp(t, "free", 4) == 0 || memcmp(t, "wide", 4) == 0 || memcmp(t, "skip", 4) == 0;
}

/* --- EBML / Matroska --- */

/* A variable-length integer: returns its length (1..8) or 0. For an id the marker bit is kept. */
static size_t vint(const uint8_t *p, size_t n, uint64_t *v, int keep_marker, int *unknown) {
    if (n == 0 || p[0] == 0) return 0;
    size_t len = 1;
    uint8_t mask = 0x80;
    while (!(p[0] & mask)) { mask >>= 1; len++; }
    if (len > 8 || len > n) return 0;
    uint64_t x = keep_marker ? p[0] : (uint64_t)(p[0] & (mask - 1));
    int all_ones = ((p[0] & (mask - 1)) == (uint8_t)(mask - 1));
    for (size_t i = 1; i < len; ++i) { x = (x << 8) | p[i]; if (p[i] != 0xFF) all_ones = 0; }
    if (unknown != NULL) *unknown = all_ones;
    *v = x;
    return len;
}

static uint64_t ebml_uint(const uint8_t *p, size_t n) {
    uint64_t x = 0;
    for (size_t i = 0; i < n && i < 8; ++i) x = (x << 8) | p[i];
    return x;
}

static double ebml_float(const uint8_t *p, size_t n) {
    if (n == 4) { uint32_t b = be32(p); float f; memcpy(&f, &b, 4); return (double)f; }
    if (n == 8) { uint64_t b = be64(p); double d; memcpy(&d, &b, 8); return d; }
    return 0.0;
}

typedef struct mkv { uint64_t scale; double dur; int got_info; } mkv;

static void mkv_walk(walk *wk, mkv *m, const uint8_t *p, size_t n, int depth,
                     int *ttype, uint32_t *pw, uint32_t *ph) {
    size_t off = 0;
    while (off < n && wk->boxes < MPR_MAX_BOXES) {
        wk->boxes++;
        uint64_t id = 0, size = 0;
        int unk = 0;
        size_t il = vint(p + off, n - off, &id, 1, NULL);
        if (il == 0) return;
        size_t sl = vint(p + off + il, n - off - il, &size, 0, &unk);
        if (sl == 0) return;
        size_t start = off + il + sl;
        size_t avail = n - start;
        if (unk || size > avail) size = avail;
        const uint8_t *b = p + start;
        size_t bl = (size_t)size;
        switch (id) {
            case 0x18538067: case 0x1654AE6B:   /* Segment, Tracks */
                if (depth < MPR_MAX_DEPTH) mkv_walk(wk, m, b, bl, depth + 1, ttype, pw, ph);
                break;
            case 0x1549A966:                     /* Info */
                if (depth < MPR_MAX_DEPTH) mkv_walk(wk, m, b, bl, depth + 1, ttype, pw, ph);
                m->got_info = 1;
                break;
            case 0x2AD7B1: if (bl >= 1 && bl <= 8) m->scale = ebml_uint(b, bl); break;
            case 0x4489:   m->dur = ebml_float(b, bl); break;
            case 0xAE:                           /* TrackEntry */
                if (depth < MPR_MAX_DEPTH) {
                    int tt = 0;
                    uint32_t w = 0, h = 0;
                    mkv_walk(wk, m, b, bl, depth + 1, &tt, &w, &h);
                    if (tt == 1) { wk->out->has_video = 1; set_dims(wk->out, w, h); }
                    else if (tt == 2) wk->out->has_audio = 1;
                }
                break;
            case 0x83: if (ttype != NULL && bl >= 1 && bl <= 8) *ttype = (int)ebml_uint(b, bl); break;
            case 0xE0: if (depth < MPR_MAX_DEPTH) mkv_walk(wk, m, b, bl, depth + 1, ttype, pw, ph); break;
            case 0xB0: if (pw != NULL && bl >= 1 && bl <= 8) { uint64_t v = ebml_uint(b, bl); *pw = v > MPR_MAX_DIM ? 0 : (uint32_t)v; } break;
            case 0xBA: if (ph != NULL && bl >= 1 && bl <= 8) { uint64_t v = ebml_uint(b, bl); *ph = v > MPR_MAX_DIM ? 0 : (uint32_t)v; } break;
            case 0x1F43B675: return;             /* Cluster: the media data, metadata is done */
            default: break;
        }
        off = start + bl;
    }
}

mpr_status mpr_probe(const uint8_t *data, size_t len, mpr_info *out) {
    if (data == NULL || out == NULL) return MPR_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);
    walk wk = { 0, out, 0 };
    if (len >= 4 && be32(data) == 0x1A45DFA3u) {
        out->container = MPR_WEBM;
        mkv m = { 1000000u, 0.0, 0 };
        mkv_walk(&wk, &m, data, len, 0, NULL, NULL, NULL);
        if (!m.got_info) return MPR_ERR_TRUNCATED;
        if (m.scale > 0) set_duration(out, m.dur * (double)m.scale / 1e9);
        return MPR_OK;
    }
    if (is_mp4(data, len)) {
        out->container = MPR_MP4;
        mp4_walk(&wk, data, len, 0, NULL, NULL, NULL);
        return wk.have_meta ? MPR_OK : MPR_ERR_TRUNCATED;
    }
    double s = 0.0;
    if (!mpra_probe(data, len, &s)) return MPR_ERR_FORMAT;
    out->container = MPR_AUDIO;
    out->has_audio = 1;
    set_duration(out, s);
    return MPR_OK;
}
