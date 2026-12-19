#ifndef FREEDOM_UTF8_STEP_H
#define FREEDOM_UTF8_STEP_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * utf8_step (u8_) -- one caret step over UTF-8 text: every editable line of the browser (page
 * fields, omnibox, settings) moves and deletes by whole characters, never through the middle of
 * one. Pure. Malformed text steps at most U8_MAX bytes and always makes progress.
 */

#include <stddef.h>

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

#endif
