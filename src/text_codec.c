/* text_codec -- Encoding Standard decoders (spec/text_codec.md). */
#include "text_codec.h"

#include <stdlib.h>
#include <string.h>

typedef struct { const char *label; uint8_t enc; } label_row;

static const label_row LABELS[] = {
    { "utf-8", TCD_UTF8 }, { "utf8", TCD_UTF8 }, { "unicode-1-1-utf-8", TCD_UTF8 }, { "unicode11utf8", TCD_UTF8 },
    { "unicode20utf8", TCD_UTF8 }, { "x-unicode20utf8", TCD_UTF8 },
    { "utf-16le", TCD_UTF16LE }, { "utf-16", TCD_UTF16LE }, { "ucs-2", TCD_UTF16LE }, { "unicode", TCD_UTF16LE },
    { "unicodefeff", TCD_UTF16LE }, { "csunicode", TCD_UTF16LE }, { "iso-10646-ucs-2", TCD_UTF16LE },
    { "utf-16be", TCD_UTF16BE }, { "unicodefffe", TCD_UTF16BE },
    { "windows-1252", TCD_WINDOWS_1252 }, { "latin1", TCD_WINDOWS_1252 }, { "ascii", TCD_WINDOWS_1252 },
    { "us-ascii", TCD_WINDOWS_1252 }, { "iso-8859-1", TCD_WINDOWS_1252 }, { "iso8859-1", TCD_WINDOWS_1252 },
    { "iso88591", TCD_WINDOWS_1252 }, { "iso_8859-1", TCD_WINDOWS_1252 }, { "iso_8859-1:1987", TCD_WINDOWS_1252 },
    { "iso-ir-100", TCD_WINDOWS_1252 }, { "ansi_x3.4-1968", TCD_WINDOWS_1252 }, { "cp1252", TCD_WINDOWS_1252 },
    { "x-cp1252", TCD_WINDOWS_1252 }, { "cp819", TCD_WINDOWS_1252 }, { "ibm819", TCD_WINDOWS_1252 },
    { "l1", TCD_WINDOWS_1252 }, { "csisolatin1", TCD_WINDOWS_1252 },
};

/* windows-1252 at 0x80..0x9F; the rest of the byte range is Latin-1. */
static const uint16_t C1[32] = {
    0x20AC, 0x81, 0x201A, 0x0192, 0x201E, 0x2026, 0x2020, 0x2021, 0x02C6, 0x2030, 0x0160, 0x2039, 0x0152, 0x8D, 0x017D, 0x8F,
    0x90, 0x2018, 0x2019, 0x201C, 0x201D, 0x2022, 0x2013, 0x2014, 0x02DC, 0x2122, 0x0161, 0x203A, 0x0153, 0x9D, 0x017E, 0x0178
};

static int is_space(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\f' || c == '\r'; }

tcd_encoding tcd_label(const char *s, size_t n) {
    if (s == NULL) return TCD_NONE;
    while (n > 0 && is_space(s[0])) { ++s; --n; }
    while (n > 0 && is_space(s[n - 1])) --n;
    for (size_t i = 0; i < sizeof LABELS / sizeof LABELS[0]; ++i) {
        const char *l = LABELS[i].label;
        size_t k = 0;
        while (k < n && l[k] != '\0' && (s[k] >= 'A' && s[k] <= 'Z' ? s[k] + 32 : s[k]) == l[k]) ++k;
        if (k == n && l[k] == '\0') return (tcd_encoding)LABELS[i].enc;
    }
    return TCD_NONE;
}

const char *tcd_name(tcd_encoding e) {
    static const char *const N[] = { "", "utf-8", "utf-16le", "utf-16be", "windows-1252" };
    return (unsigned)e < sizeof N / sizeof N[0] ? N[e] : "";
}

static size_t put_cp(char *o, uint32_t c) {
    if (c < 0x80) { o[0] = (char)c; return 1; }
    if (c < 0x800) { o[0] = (char)(0xC0 | c >> 6); o[1] = (char)(0x80 | (c & 63)); return 2; }
    if (c < 0x10000) {
        o[0] = (char)(0xE0 | c >> 12); o[1] = (char)(0x80 | (c >> 6 & 63)); o[2] = (char)(0x80 | (c & 63));
        return 3;
    }
    o[0] = (char)(0xF0 | c >> 18); o[1] = (char)(0x80 | (c >> 12 & 63));
    o[2] = (char)(0x80 | (c >> 6 & 63)); o[3] = (char)(0x80 | (c & 63));
    return 4;
}

/* The character at p: *len bytes. 1 = well formed, 0 = *len bytes are one error, -1 = cut by the end. */
static int utf8_at(const uint8_t *p, size_t n, size_t *len) {
    uint8_t c = p[0], lo = 0x80, hi = 0xBF;
    size_t need = c < 0x80 ? 0 : c >= 0xC2 && c <= 0xDF ? 1 : c >= 0xE0 && c <= 0xEF ? 2 : c >= 0xF0 && c <= 0xF4 ? 3 : 9;
    *len = 1;
    if (need == 9) return 0;
    if (c == 0xE0) lo = 0xA0; else if (c == 0xED) hi = 0x9F; else if (c == 0xF0) lo = 0x90; else if (c == 0xF4) hi = 0x8F;
    for (size_t k = 1; k <= need; ++k) {
        if (k >= n) return -1;
        if (p[k] < lo || p[k] > hi) return 0;
        lo = 0x80; hi = 0xBF;
        *len = k + 1;
    }
    return 1;
}

static uint32_t unit_at(const uint8_t *p, int be) { return be ? (uint32_t)p[0] << 8 | p[1] : (uint32_t)p[1] << 8 | p[0]; }

/* The same for UTF-16; *cp is the character of a 1. */
static int utf16_at(const uint8_t *p, size_t n, int be, size_t *len, uint32_t *cp) {
    *len = n < 2 ? n : 2;
    if (n < 2) return -1;
    uint32_t u = unit_at(p, be);
    *cp = u;
    if (u < 0xD800 || u > 0xDFFF) return 1;
    if (u > 0xDBFF) return 0;
    if (n < 4) { *len = n; return -1; }
    uint32_t v = unit_at(p + 2, be);
    if (v < 0xDC00 || v > 0xDFFF) return 0;
    *cp = 0x10000 + ((u - 0xD800) << 10) + (v - 0xDC00);
    *len = 4;
    return 1;
}

static void restart(tcd_state *st) { st->started = 0; st->npend = 0; }

tcd_status tcd_decode(tcd_state *st, const uint8_t *in, size_t n, int stream, char **out, size_t *out_len) {
    if (out != NULL) *out = NULL;
    if (out_len != NULL) *out_len = 0;
    if (st == NULL || out == NULL || out_len == NULL || (in == NULL && n > 0) || st->npend > 3 ||
        st->enc < TCD_UTF8 || st->enc > TCD_WINDOWS_1252) return TCD_ERR_NULL_ARG;
    if (n > ((size_t)-1) / 3 - 8) return TCD_ERR_NOMEM;
    size_t total = n + st->npend;
    uint8_t *joined = NULL;
    if (st->npend > 0) {          /* rare: only when a chunk cut a character */
        joined = (uint8_t *)malloc(total);
        if (joined == NULL) return TCD_ERR_NOMEM;
        memcpy(joined, st->pend, st->npend);
        if (n > 0) memcpy(joined + st->npend, in, n);
        in = joined;
    }
    char *o = (char *)malloc(total * 3 + 4);   /* an error byte grows to the 3 of U+FFFD */
    if (o == NULL) { free(joined); return TCD_ERR_NOMEM; }
    size_t i = 0, w = 0;
    int bad = 0;
    st->npend = 0;
    while (i < total && !bad) {
        size_t len = 1;
        uint32_t cp = 0;
        int r = 1;
        if (st->enc == TCD_UTF8) {
            if (in[i] < 0x80) {
                size_t j = i + 1;
                while (j < total && in[j] < 0x80) ++j;
                memcpy(o + w, in + i, j - i);
                w += j - i;
                i = j;
                st->started = 1;
                continue;
            }
            r = utf8_at(in + i, total - i, &len);
        } else if (st->enc == TCD_WINDOWS_1252) {
            cp = in[i] >= 0x80 && in[i] < 0xA0 ? C1[in[i] - 0x80] : in[i];
        } else {
            r = utf16_at(in + i, total - i, st->enc == TCD_UTF16BE, &len, &cp);
        }
        if (r < 0 && stream) {
            st->npend = (uint8_t)(total - i);   /* at most 3: neither reader calls more than that cut */
            memcpy(st->pend, in + i, st->npend);
            break;
        }
        if (r < 0) len = total - i;
        int bom = !st->started && !st->ignore_bom && r > 0 && st->enc != TCD_WINDOWS_1252 &&
                  (st->enc == TCD_UTF8 ? len == 3 && memcmp(in + i, "\xEF\xBB\xBF", 3) == 0 : cp == 0xFEFF);
        st->started = 1;
        if (bom) { i += len; continue; }
        if (r <= 0) {
            if (st->fatal) { bad = 1; break; }
            w += put_cp(o + w, 0xFFFD);
        } else if (st->enc == TCD_UTF8) {
            memcpy(o + w, in + i, len);
            w += len;
        } else {
            w += put_cp(o + w, cp);
        }
        i += len;
    }
    free(joined);
    if (bad || !stream) restart(st);
    if (bad) { free(o); return TCD_ERR_INVALID; }
    o[w] = '\0';
    *out = o;
    *out_len = w;
    return TCD_OK;
}

void tcd_scrub(char *s, size_t n) {
    for (size_t i = 0; s != NULL && n >= 3 && i <= n - 3; ++i)
        if ((unsigned char)s[i] == 0xED && (unsigned char)s[i + 1] >= 0xA0 && (unsigned char)s[i + 1] <= 0xBF) {
            memcpy(s + i, "\xEF\xBF\xBD", 3);
            i += 2;
        }
}
