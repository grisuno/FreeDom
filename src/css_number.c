/*
 * css_number — math functions whose arguments are plain numbers (CSS Values 4 10): `line-height:
 * calc((13 + 4) / 13)`, `rgb(0 0 0 / calc(.5 * 1))`. css_fold_numbers rewrites each one as the
 * <number> it stands for, so a grammar that takes a number needs no arithmetic of its own.
 */

#include "css_internal.h"

#include <math.h>

#define CNUM_DEPTH_MAX 16          /* nested parentheses and functions */

typedef struct cnum { const char *p; int depth; } cnum;

static int sum(cnum *c, double *out);

static void blanks(cnum *c) { while (*c->p == ' ' || *c->p == '\t' || *c->p == '\n' || *c->p == '\r' || *c->p == '\f') ++c->p; }

/* The arguments after a function's '(', through its ')'. n = 0 for one sum. */
static int arguments(cnum *c, double *v, int cap, int *n) {
    *n = 0;
    for (;;) {
        if (*n == cap || !sum(c, &v[*n])) return 0;
        ++*n;
        blanks(c);
        if (*c->p == ',') { ++c->p; continue; }
        if (*c->p != ')') return 0;
        ++c->p;
        return 1;
    }
}

/* A number, a parenthesis or a math function; c->p is left after it. */
static int value(cnum *c, double *out) {
    enum { ARG_MAX_N = 8 };
    static const char *const NAME[] = { "(", "calc(", "min(", "max(", "clamp(" };
    blanks(c);
    for (size_t k = 0; k < sizeof NAME / sizeof *NAME; ++k) {
        size_t len = strlen(NAME[k]);
        size_t i = 0;
        while (i < len && csel_lower_ch(c->p[i]) == NAME[k][i]) ++i;
        if (i < len) continue;
        double v[ARG_MAX_N];
        int n = 0;
        if (c->depth >= CNUM_DEPTH_MAX) return 0;
        c->p += len;
        ++c->depth;
        int ok = arguments(c, v, ARG_MAX_N, &n);
        --c->depth;
        if (!ok || (k < 2 && n != 1) || (k == 4 && n != 3)) return 0;
        *out = v[0];
        if (k == 4) *out = fmax(v[0], fmin(v[1], v[2]));
        for (int j = 1; j < n && k < 4; ++j) *out = (k == 2) ? fmin(*out, v[j]) : fmax(*out, v[j]);
        return isfinite(*out);
    }
    const char *end = NULL;
    if (!cl_number(c->p, out, &end) || end == NULL || end <= c->p || !isfinite(*out)) return 0;
    c->p = end;                     /* a unit or a '%' behind it stops the caller */
    return 1;
}

static int product(cnum *c, double *out) {
    if (!value(c, out)) return 0;
    for (;;) {
        blanks(c);
        char op = *c->p;
        if (op != '*' && op != '/') return isfinite(*out);
        ++c->p;
        double r;
        if (!value(c, &r) || (op == '/' && r == 0.0)) return 0;
        *out = (op == '*') ? *out * r : *out / r;
    }
}

static int sum(cnum *c, double *out) {
    if (!product(c, out)) return 0;
    for (;;) {
        const char *before = c->p;
        blanks(c);
        char op = *c->p;
        if (op != '+' && op != '-') return isfinite(*out);
        /* `+` and `-` take white space on both sides, or they are the sign of a number. */
        if ((before == c->p && before[-1] != ' ') || c->p[1] != ' ') return 0;
        ++c->p;
        double r;
        if (!product(c, &r)) return 0;
        *out += (op == '+') ? r : -r;
    }
}

int css_fold_numbers(const char *val, char *out, size_t cap) {
    static const char *const FN[] = { "calc(", "min(", "max(", "clamp(" };
    size_t n = 0;
    int folded = 0;
    if (val == NULL || out == NULL || cap == 0) return 0;
    for (const char *p = val; *p != '\0'; ) {
        int starts = 0;
        if (p == val || strchr(" \t\n\r\f(,/*+-", p[-1]) != NULL)
            for (size_t k = 0; k < sizeof FN / sizeof *FN && !starts; ++k) {
                size_t i = 0;
                while (FN[k][i] != '\0' && csel_lower_ch(p[i]) == FN[k][i]) ++i;
                starts = FN[k][i] == '\0';
            }
        cnum c = { p, 0 };
        double v;
        if (starts && value(&c, &v) && fabs(v) < 1e9) {
            int r = snprintf(out + n, cap - n, "%.6f", v);
            if (r < 0 || (size_t)r >= cap - n) return 0;
            n += (size_t)r;
            while (out[n - 1] == '0') --n;          /* there is a '.' to stop at */
            if (out[n - 1] == '.') --n;
            p = c.p;
            folded = 1;
            continue;
        }
        if (n + 1 >= cap) return 0;
        out[n++] = *p++;
    }
    out[n] = '\0';
    return folded;
}
