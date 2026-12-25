#ifndef FREEDOM_CSP_INTERNAL_H
#define FREEDOM_CSP_INTERNAL_H

/* The tokens of a serialized policy, shared by csp.c and csp_match.c. */
#include <stddef.h>
#include <string.h>

typedef struct span { const char *p; size_t n; } span;

static inline int is_ws(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f'; }

static inline char lower(char c) { return (c >= 'A' && c <= 'Z') ? (char)(c + ('a' - 'A')) : c; }

static inline int starts(span s, const char *lit) {
    size_t l = strlen(lit);
    if (s.n < l) return 0;
    for (size_t i = 0; i < l; ++i)
        if (lower(s.p[i]) != lit[i]) return 0;
    return 1;
}

static inline int is(span s, const char *lit) { return s.n == strlen(lit) && starts(s, lit); }

/* The next piece of *rest up to sep; 0 when nothing is left. */
static inline int next_part(span *rest, char sep, span *out) {
    if (rest->p == NULL) return 0;
    const char *e = rest->n > 0 ? (const char *)memchr(rest->p, sep, rest->n) : NULL;
    out->p = rest->p;
    out->n = e != NULL ? (size_t)(e - rest->p) : rest->n;
    if (e == NULL) { rest->p = NULL; rest->n = 0; }
    else { rest->n -= out->n + 1; rest->p = e + 1; }
    return 1;
}

static inline int next_token(span *rest, span *out) {
    while (rest->n > 0 && is_ws(rest->p[0])) { ++rest->p; --rest->n; }
    out->p = rest->p;
    out->n = 0;
    while (rest->n > 0 && !is_ws(rest->p[0])) { ++rest->p; --rest->n; ++out->n; }
    return out->n > 0;
}

/* The first of names (NULL ended, most specific first) that policy declares; its sources in *out. 0 = none. */
static inline int find_directive(span policy, const char *const *names, span *out) {
    size_t best = (size_t)-1;
    span d, name;
    while (next_part(&policy, ';', &d)) {
        if (!next_token(&d, &name)) continue;
        for (size_t i = 0; names[i] != NULL && i < best; ++i)      /* the first of a repeated directive counts */
            if (is(name, names[i])) { best = i; *out = d; }
    }
    return best != (size_t)-1;
}

#endif /* FREEDOM_CSP_INTERNAL_H */
