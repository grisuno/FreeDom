/*
 * media_probe_audio -- the length of a sound file from its headers (spec/media_probe.md "Audio").
 */
#include "media_probe_audio.h"

#include <string.h>

static uint32_t le32(const uint8_t *p) { return p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24); }
static uint32_t be32(const uint8_t *p) { return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3]; }
static uint64_t le64(const uint8_t *p) { return le32(p) | ((uint64_t)le32(p + 4) << 32); }

/* --- RIFF WAVE --- */

static double wav(const uint8_t *d, size_t n) {
    uint32_t rate = 0;
    for (size_t at = 12; n - at >= 8;) {
        uint32_t size = le32(d + at + 4);
        const uint8_t *b = d + at + 8;
        size_t left = n - at - 8;
        if (memcmp(d + at, "fmt ", 4) == 0 && left >= 16) rate = le32(b + 8);         /* bytes a second */
        if (memcmp(d + at, "data", 4) == 0) return rate > 0 ? (double)(size < left ? size : left) / rate : 0.0;
        size_t step = (size_t)size + (size & 1u);
        if (step > left) break;
        at += 8 + step;
    }
    return 0.0;
}

/* --- FLAC --- */

/* p: the body of a STREAMINFO block, 18 bytes at least. */
static double flac_info(const uint8_t *p) {
    uint32_t rate = ((uint32_t)p[10] << 12) | ((uint32_t)p[11] << 4) | (p[12] >> 4);
    uint64_t total = ((uint64_t)(p[13] & 15u) << 32) | be32(p + 14);
    return rate > 0 ? (double)total / rate : 0.0;
}

/* --- Ogg --- */

#define OGG_PAGE 27
#define OGG_TAIL (128u * 1024u)       /* the last page starts within its 64 KiB maximum of the end */

static double ogg(const uint8_t *d, size_t n) {
    if (n < OGG_PAGE) return 0.0;
    size_t body = OGG_PAGE + (size_t)d[26];
    if (body > n || n - body < 19) return 0.0;
    const uint8_t *p = d + body;
    size_t left = n - body;
    double rate = 0.0;
    uint64_t skip = 0;
    if (memcmp(p, "OpusHead", 8) == 0) { rate = 48000.0; skip = p[10] | ((unsigned)p[11] << 8); }
    else if (memcmp(p, "\x01vorbis", 7) == 0) rate = le32(p + 12);
    else if (memcmp(p, "\x7f" "FLAC", 5) == 0 && left >= 17 + 18)
        rate = ((uint32_t)p[27] << 12) | ((uint32_t)p[28] << 4) | (p[29] >> 4);
    if (!(rate > 0.0)) return 0.0;
    size_t floor = n > OGG_TAIL ? n - OGG_TAIL : 0;
    for (size_t at = n - OGG_PAGE + 1; at-- > floor;) {
        if (d[at] != 'O' || memcmp(d + at, "OggS", 4) != 0 || memcmp(d + at + 14, d + 14, 4) != 0) continue;
        uint64_t g = le64(d + at + 6);
        if (g == UINT64_MAX) continue;                                                /* no packet ends here */
        return g > skip ? (double)(g - skip) / rate : 0.0;
    }
    return 0.0;
}

/* --- MPEG audio and ADTS --- */

typedef struct frame { uint32_t rate, kbps, samples; size_t size, side; } frame;

/* A frame header at p (4 bytes): 1 and *f, or 0. */
static int mpeg_frame(const uint8_t *p, frame *f) {
    static const uint16_t KBPS[5][15] = {
        { 0, 32, 64, 96, 128, 160, 192, 224, 256, 288, 320, 352, 384, 416, 448 },     /* 1, layer I */
        { 0, 32, 48, 56, 64, 80, 96, 112, 128, 160, 192, 224, 256, 320, 384 },        /* 1, layer II */
        { 0, 32, 40, 48, 56, 64, 80, 96, 112, 128, 160, 192, 224, 256, 320 },         /* 1, layer III */
        { 0, 32, 48, 56, 64, 80, 96, 112, 128, 144, 160, 176, 192, 224, 256 },        /* 2, layer I */
        { 0, 8, 16, 24, 32, 40, 48, 56, 64, 80, 96, 112, 128, 144, 160 },             /* 2, layers II, III */
    };
    static const uint16_t RATE[3] = { 44100, 48000, 32000 };
    if (p[0] != 0xFF || (p[1] & 0xE0) != 0xE0) return 0;
    int ver = (p[1] >> 3) & 3, layer = 4 - ((p[1] >> 1) & 3), br = p[2] >> 4, sr = (p[2] >> 2) & 3;
    if (ver == 1 || layer == 4 || br == 0 || br == 15 || sr == 3) return 0;
    int one = ver == 3;
    f->kbps = KBPS[one ? layer - 1 : layer == 1 ? 3 : 4][br];
    f->rate = RATE[sr] >> (one ? 0 : ver == 2 ? 1 : 2);
    f->samples = layer == 1 ? 384 : layer == 3 && !one ? 576 : 1152;
    uint32_t pad = (p[2] >> 1) & 1u;
    f->size = layer == 1 ? (12000u * f->kbps / f->rate + pad) * 4u : f->samples / 8u * 1000u * f->kbps / f->rate + pad;
    int mono = (p[3] >> 6) == 3;
    f->side = one ? (mono ? 17 : 32) : (mono ? 9 : 17);
    return f->size > 4;
}

/* 0 = not that; -1 = it is, of unknown length. */
static double mpeg(const uint8_t *d, size_t n) {
    size_t scan = n < 4096 ? n : 4096;                    /* padding after a tag */
    frame f, g;
    for (size_t at = 0; at + 4 <= scan; ++at) {
        if (!mpeg_frame(d + at, &f)) continue;
        if (n - at < f.size + 4 ? at != 0 : !mpeg_frame(d + at + f.size, &g) || g.rate != f.rate) continue;
        const uint8_t *x = d + at + 4 + f.side;
        size_t left = n - at;
        if (left >= 4 + f.side + 12 && (memcmp(x, "Xing", 4) == 0 || memcmp(x, "Info", 4) == 0) && (x[7] & 1))
            return (double)be32(x + 8) * f.samples / f.rate;
        if (left >= 36 + 18 && memcmp(d + at + 36, "VBRI", 4) == 0)
            return (double)be32(d + at + 36 + 14) * f.samples / f.rate;
        if (left > 128 && memcmp(d + n - 128, "TAG", 3) == 0) left -= 128;
        return (double)left * 8.0 / (f.kbps * 1000.0);
    }
    return 0.0;
}

static double adts(const uint8_t *d, size_t n) {
    static const uint32_t RATE[13] = { 96000, 88200, 64000, 48000, 44100, 32000, 24000, 22050, 16000, 12000, 11025, 8000, 7350 };
    double s = 0.0;
    size_t at = 0;
    unsigned frames = 0;
    while (n - at >= 7 && d[at] == 0xFF && (d[at + 1] & 0xF6) == 0xF0) {
        unsigned sr = (d[at + 2] >> 2) & 15u;
        size_t size = ((size_t)(d[at + 3] & 3u) << 11) | ((size_t)d[at + 4] << 3) | (d[at + 5] >> 5);
        if (sr >= 13 || size < 7) break;
        s += 1024.0 * ((d[at + 6] & 3u) + 1u) / RATE[sr];
        frames++;
        if (size > n - at) break;
        at += size;
    }
    return frames >= 2 || (frames == 1 && at == n) ? s : 0.0;
}

int mpra_probe(const uint8_t *d, size_t n, double *seconds) {
    if (d == NULL || seconds == NULL) return 0;
    *seconds = 0.0;
    if (n >= 12 && memcmp(d, "RIFF", 4) == 0 && memcmp(d + 8, "WAVE", 4) == 0) { *seconds = wav(d, n); return 1; }
    if (n >= 4 && memcmp(d, "OggS", 4) == 0) { *seconds = ogg(d, n); return 1; }
    int tagged = n >= 10 && memcmp(d, "ID3", 3) == 0;
    if (tagged) {
        size_t skip = 10 + (((size_t)(d[6] & 127u) << 21) | ((size_t)(d[7] & 127u) << 14) | ((size_t)(d[8] & 127u) << 7) | (d[9] & 127u));
        if (d[5] & 0x10) skip += 10;                      /* a footer */
        if (skip >= n) return 1;
        d += skip;
        n -= skip;
    }
    if (n >= 8 + 18 && memcmp(d, "fLaC", 4) == 0 && (d[4] & 127u) == 0) { *seconds = flac_info(d + 8); return 1; }
    *seconds = adts(d, n);
    if (!(*seconds > 0.0)) *seconds = mpeg(d, n);
    return tagged || *seconds > 0.0;
}
