/* sel_syntax (sx_) -- is a selectors string well formed? (spec/sel_syntax.md)
 * A recursive-descent recognizer over Selectors 4's grammar, structural only: names of
 * pseudo-classes/elements are not checked, functional arguments other than :not()/:has() are
 * only required to be balanced and non-empty (:is()/:where() are forgiving: anything goes). */
#include "sel_syntax.h"

#include <stdbool.h>

#define FAIL ((size_t)-1)

typedef struct { const unsigned char *s; size_t n; int depth; } sx_in;

static bool is_ws(unsigned char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f'; }
static bool is_hex(unsigned char c) {
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
}
static bool name_start(unsigned char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_' || c >= 0x80;
}
static bool name_ch(unsigned char c) { return name_start(c) || (c >= '0' && c <= '9') || c == '-'; }

/* Blanks and comments; an unterminated comment runs to the end (CSS Syntax 4.3.2). */
static size_t skip_ws(const sx_in *in, size_t p) {
    for (;;) {
        while (p < in->n && is_ws(in->s[p])) p++;
        if (p + 1 < in->n && in->s[p] == '/' && in->s[p + 1] == '*') {
            p += 2;
            while (p + 1 < in->n && !(in->s[p] == '*' && in->s[p + 1] == '/')) p++;
            p = (p + 1 < in->n) ? p + 2 : in->n;
            continue;
        }
        return p;
    }
}

/* A valid escape starts at p ('\\' not followed by a newline); returns the position after it. */
static size_t escape(const sx_in *in, size_t p) {
    if (p >= in->n || in->s[p] != '\\') return FAIL;
    p++;
    if (p >= in->n) return p;                      /* EOF: U+FFFD */
    if (in->s[p] == '\n' || in->s[p] == '\r' || in->s[p] == '\f') return FAIL;
    if (is_hex(in->s[p])) {
        size_t k = 0;
        while (p < in->n && k < 6 && is_hex(in->s[p])) { p++; k++; }
        if (p < in->n && is_ws(in->s[p])) p++;
        return p;
    }
    return p + 1;
}

static bool starts_escape(const sx_in *in, size_t p) {
    return p < in->n && in->s[p] == '\\' && (p + 1 >= in->n || (in->s[p + 1] != '\n' && in->s[p + 1] != '\r'
                                                                 && in->s[p + 1] != '\f'));
}

static size_t ident(const sx_in *in, size_t p) {
    size_t q = p;
    if (q < in->n && in->s[q] == '-') {
        q++;
        if (!(q < in->n && (in->s[q] == '-' || name_start(in->s[q]) || starts_escape(in, q)))) return FAIL;
    } else if (!(q < in->n && (name_start(in->s[q]) || starts_escape(in, q)))) {
        return FAIL;
    }
    while (q < in->n) {
        if (name_ch(in->s[q])) q++;
        else if (starts_escape(in, q)) q = escape(in, q);
        else break;
    }
    return q;
}

/* A quoted string; a raw newline is a bad string, EOF closes it. */
static size_t string(const sx_in *in, size_t p) {
    unsigned char quote = in->s[p++];
    while (p < in->n) {
        unsigned char c = in->s[p];
        if (c == quote) return p + 1;
        if (c == '\n' || c == '\r' || c == '\f') return FAIL;
        if (c == '\\') { p += (p + 1 < in->n) ? 2 : 1; continue; }
        p++;
    }
    return p;
}

/* Balanced content up to the ')' that closes it (EOF closes); *nonempty = any non-blank. */
static size_t balanced(sx_in *in, size_t p, bool *nonempty) {
    int open = 1;
    *nonempty = false;
    while (p < in->n) {
        unsigned char c = in->s[p];
        if (c == '"' || c == '\'') { p = string(in, p); if (p == FAIL) return FAIL; *nonempty = true; continue; }
        if (c == '\\') { p = escape(in, p); if (p == FAIL) return FAIL; *nonempty = true; continue; }
        if (c == '(' || c == '[') {
            if (++open > SX_MAX_DEPTH) return FAIL;
        } else if (c == ')' || c == ']') {
            if (--open == 0) return (c == ')') ? p + 1 : FAIL;
        }
        if (!is_ws(c)) *nonempty = true;
        p++;
    }
    return p;
}

static size_t list(sx_in *in, size_t p, bool nested, bool relative);

static bool name_is(const sx_in *in, size_t a, size_t b, const char *w) {
    size_t i = 0;
    for (; a < b && w[i]; a++, i++) {
        unsigned char c = in->s[a];
        if (c >= 'A' && c <= 'Z') c = (unsigned char)(c - 'A' + 'a');
        if (c != (unsigned char)w[i]) return false;
    }
    return a == b && w[i] == '\0';
}

static size_t pseudo(sx_in *in, size_t p) {
    bool element = false;
    p++;                                            /* ':' */
    if (p < in->n && in->s[p] == ':') { element = true; p++; }
    size_t a = p;
    p = ident(in, p);
    if (p == FAIL) return FAIL;
    if (p >= in->n || in->s[p] != '(') return p;
    size_t b = p++;
    if (in->depth >= SX_MAX_DEPTH) return FAIL;
    bool nonempty;
    if (!element && (name_is(in, a, b, "is") || name_is(in, a, b, "where")))
        return balanced(in, p, &nonempty);
    if (!element && (name_is(in, a, b, "not") || name_is(in, a, b, "has"))) {
        in->depth++;
        size_t q = list(in, p, true, name_is(in, a, b, "has"));
        in->depth--;
        return q;
    }
    p = balanced(in, p, &nonempty);
    return (p == FAIL || !nonempty) ? FAIL : p;
}

static size_t attribute(const sx_in *in, size_t p) {
    p = skip_ws(in, p + 1);
    /* [ns|name], [*|name], [|name] */
    size_t q = p;
    if (q < in->n && in->s[q] == '*') q++;
    else if (q < in->n && in->s[q] != '|') { q = ident(in, q); if (q == FAIL) return FAIL; }
    if (q < in->n && in->s[q] == '|' && !(q + 1 < in->n && in->s[q + 1] == '=')) {
        p = ident(in, q + 1);
    } else {
        if (q < in->n && in->s[p] == '*') return FAIL;   /* `*` alone is not a name */
        p = ident(in, p);
    }
    if (p == FAIL) return FAIL;
    p = skip_ws(in, p);
    if (p >= in->n) return p;
    if (in->s[p] == ']') return p + 1;
    unsigned char c = in->s[p];
    if (c == '=') p++;
    else if ((c == '~' || c == '|' || c == '^' || c == '$' || c == '*') && p + 1 < in->n && in->s[p + 1] == '=') p += 2;
    else return FAIL;
    p = skip_ws(in, p);
    if (p >= in->n) return FAIL;
    if (in->s[p] == '"' || in->s[p] == '\'') p = string(in, p);
    else p = ident(in, p);
    if (p == FAIL) return FAIL;
    p = skip_ws(in, p);
    if (p < in->n && in->s[p] != ']') {             /* a case flag: i or s (Selectors 4 6.3) */
        size_t a = p;
        p = ident(in, p);
        if (p == FAIL || !(name_is(in, a, p, "i") || name_is(in, a, p, "s"))) return FAIL;
        p = skip_ws(in, p);
    }
    if (p >= in->n) return p;
    return in->s[p] == ']' ? p + 1 : FAIL;
}

static bool ends_compound(const sx_in *in, size_t p) {
    if (p >= in->n) return true;
    unsigned char c = in->s[p];
    return is_ws(c) || c == '>' || c == '+' || c == '~' || c == ',' || c == ')'
        || (c == '/' && p + 1 < in->n && in->s[p + 1] == '*');
}

static size_t compound(sx_in *in, size_t p) {
    size_t start = p;
    /* type selector with an optional namespace prefix */
    if (p < in->n && (in->s[p] == '*' || in->s[p] == '|' || name_start(in->s[p]) || in->s[p] == '-'
                      || starts_escape(in, p))) {
        if (in->s[p] == '*') p++;
        else if (in->s[p] != '|') { p = ident(in, p); if (p == FAIL) return FAIL; }
        if (p < in->n && in->s[p] == '|') {
            p++;
            if (p < in->n && in->s[p] == '*') p++;
            else { p = ident(in, p); if (p == FAIL) return FAIL; }
        }
    }
    while (!ends_compound(in, p)) {
        unsigned char c = in->s[p];
        if (c == '#' || c == '.') p = ident(in, p + 1);
        else if (c == '[') p = attribute(in, p);
        else if (c == ':') p = pseudo(in, p);
        else return FAIL;
        if (p == FAIL) return FAIL;
    }
    return p > start ? p : FAIL;
}

/* One complex selector up to ',' / ')' / EOF; `relative` admits a leading combinator. */
static size_t complex_sel(sx_in *in, size_t p, bool relative) {
    bool any = false, comb = false;
    for (;;) {
        p = skip_ws(in, p);
        if (p >= in->n || in->s[p] == ',' || in->s[p] == ')')
            return (any && !comb) ? p : FAIL;
        unsigned char c = in->s[p];
        if (c == '>' || c == '+' || c == '~') {
            if (comb || (!any && !relative)) return FAIL;
            comb = true;
            p++;
            continue;
        }
        p = compound(in, p);
        if (p == FAIL) return FAIL;
        any = true;
        comb = false;
    }
}

static size_t list(sx_in *in, size_t p, bool nested, bool relative) {
    for (;;) {
        p = complex_sel(in, p, relative);
        if (p == FAIL) return FAIL;
        if (p >= in->n) return p;                   /* EOF closes an open ( */
        if (in->s[p] == ')') return nested ? p + 1 : FAIL;
        p++;                                        /* ',' */
    }
}

int sx_valid(const char *s, size_t n) {
    if (s == NULL) return 0;
    sx_in in = { (const unsigned char *)s, n, 0 };
    size_t p = list(&in, 0, false, false);
    return p != FAIL && p == n;
}
