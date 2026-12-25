#ifndef FREEDOM_UTF8_STEP_H
#define FREEDOM_UTF8_STEP_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * utf8_step (u8_) -- one caret step over UTF-8 text: every editable line of the browser (page
 * fields, omnibox, settings) moves and deletes by whole characters, never through the middle of
 * one. Pure. Malformed text steps at most U8_MAX bytes and always makes progress.
 * It also owns which characters may not reach a security-relevant label (a page title, a file
 * name, the name of an extension): one table, so no dialog forgets one.
 */

#include <stddef.h>
#include <stdint.h>

#define U8_MAX 4u   /* longest UTF-8 sequence */

static inline int u8_cont(char c) { return ((unsigned char)c & 0xC0u) == 0x80u; }

/* Start of the character that ends at pos (0 stays 0). */
static inline size_t u8_prev(const char *s, size_t pos) {
    if (pos == 0) return 0;
    size_t p = pos - 1;
    while (p > 0 && pos - p < U8_MAX && u8_cont(s[p])) --p;
    return u8_cont(s[p]) ? pos - 1 : p;   /* stray continuation bytes: one at a time */
}

/* End of the character that starts at pos (len stays len). */
static inline size_t u8_next(const char *s, size_t len, size_t pos) {
    if (pos >= len) return len;
    size_t p = pos + 1;
    if (((unsigned char)s[pos] & 0xC0u) != 0xC0u) return p;   /* ASCII or a stray byte */
    while (p < len && p - pos < U8_MAX && u8_cont(s[p])) ++p;
    return p;
}

/* Decodes the well-formed character at s[0..n): its bytes, or 0 (overlong, surrogate, truncated,
 * stray byte) with *cp untouched. */
static inline size_t u8_decode(const char *s, size_t n, uint32_t *cp) {
    static const uint32_t least[U8_MAX + 1] = { 0, 0, 0x80u, 0x800u, 0x10000u };
    if (n == 0) return 0;
    unsigned c = (unsigned char)s[0];
    if (c < 0x80u) { *cp = c; return 1; }
    size_t k = c >= 0xC2u && c <= 0xDFu ? 2 : c >= 0xE0u && c <= 0xEFu ? 3 : c >= 0xF0u && c <= 0xF4u ? 4 : 0;
    if (k == 0 || k > n) return 0;
    uint32_t v = c & (0x7Fu >> k);
    for (size_t i = 1; i < k; ++i) {
        if (!u8_cont(s[i])) return 0;
        v = (v << 6) | ((unsigned char)s[i] & 0x3Fu);
    }
    if (v < least[k] || v > 0x10FFFFu || (v >= 0xD800u && v <= 0xDFFFu)) return 0;
    *cp = v;
    return k;
}

/* Marks that reorder the text around them. */
static inline int u8_is_bidi(uint32_t c) {
    return c == 0x061Cu || c == 0x200Eu || c == 0x200Fu || (c >= 0x202Au && c <= 0x202Eu) ||
           (c >= 0x2066u && c <= 0x2069u);
}

/* Characters a reader cannot see or that change what is read: controls, bidi marks, zero-width and
 * other default-ignorable format characters, line and paragraph separators, tags. */
static inline int u8_is_hidden(uint32_t c) {
    return c < 0x20u || (c >= 0x7Fu && c < 0xA0u) || u8_is_bidi(c) || c == 0xADu || c == 0x034Fu ||
           c == 0x115Fu || c == 0x1160u || c == 0x17B4u || c == 0x17B5u || (c >= 0x180Bu && c <= 0x180Fu) ||
           (c >= 0x200Bu && c <= 0x200Du) || c == 0x2028u || c == 0x2029u || (c >= 0x2060u && c <= 0x206Fu) ||
           c == 0x3164u || c == 0xFEFFu || c == 0xFFA0u || (c >= 0xFFF0u && c <= 0xFFFBu) ||
           (c >= 0x1BCA0u && c <= 0x1BCA3u) || (c >= 0x1D173u && c <= 0x1D17Au) || (c >= 0xE0000u && c <= 0xE0FFFu);
}

/* src without hidden characters or broken bytes, whole characters only. Returns its length; *cut
 * (may be NULL) says that some of it did not fit. */
static inline size_t u8_label(const char *src, char *dst, size_t cap, int *cut) {
    size_t n = 0, l = 0;
    if (cut != NULL) *cut = 0;
    if (cap == 0) return 0;
    while (src != NULL && src[l] != '\0') ++l;
    for (size_t i = 0; i < l;) {
        uint32_t cp = 0;
        size_t k = u8_decode(src + i, l - i, &cp);
        if (k == 0 || u8_is_hidden(cp)) { i += k ? k : 1; continue; }
        if (n + k >= cap) {
            if (cut != NULL) *cut = 1;
            break;
        }
        for (size_t j = 0; j < k; ++j) dst[n++] = src[i + j];
        i += k;
    }
    dst[n] = '\0';
    return n;
}

#endif
