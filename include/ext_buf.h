/*
 * ext_buf (xb) -- the growable text the extension modules build their JSON in. Internal to them.
 * A failed append leaves bad set and everything after it a no-op: check it once, at the end.
 */
#ifndef FREEDOM_EXT_BUF_H
#define FREEDOM_EXT_BUF_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define XB_MAX ((size_t)64u << 20)

typedef struct xb { char *p; size_t n, cap; int bad; } xb;

static inline void xb_put(xb *b, const char *s, size_t l) {
    if (b->bad) return;
    if (l > XB_MAX || b->n > XB_MAX - l) { b->bad = 1; return; }
    if (b->n + l + 1 > b->cap) {
        size_t c = b->cap ? b->cap : 256;
        while (c < b->n + l + 1) c *= 2;
        char *g = (char *)realloc(b->p, c);
        if (g == NULL) { b->bad = 1; return; }
        b->p = g;
        b->cap = c;
    }
    memcpy(b->p + b->n, s, l);
    b->n += l;
    b->p[b->n] = '\0';
}

static inline void xb_puts(xb *b, const char *s) { xb_put(b, s, strlen(s)); }

/* A JSON string, safe inside a script too. */
static inline void xb_str(xb *b, const char *s, size_t l) {
    xb_put(b, "\"", 1);
    for (size_t i = 0; i < l; ++i) {
        unsigned char c = (unsigned char)s[i];
        char e[8];
        if (c == '"' || c == '\\') { e[0] = '\\'; e[1] = (char)c; xb_put(b, e, 2); }
        else if (c < 0x20 || c == '<') { snprintf(e, sizeof e, "\\u%04x", c); xb_put(b, e, 6); }
        else xb_put(b, (const char *)&s[i], 1);
    }
    xb_put(b, "\"", 1);
}

#endif /* FREEDOM_EXT_BUF_H */
