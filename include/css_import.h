#ifndef FREEDOM_CSS_IMPORT_H
#define FREEDOM_CSS_IMPORT_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

#include <stddef.h>

/*
 * css_import -- pure reader of a stylesheet's @import prelude (spec/css_import.md).
 *
 * No I/O, no allocation, no global state. It only says WHAT a sheet imports and
 * under which condition; the caller fetches each URL through the same gated
 * fetcher as a <link rel=stylesheet> and wraps the imported text with ci_wrap so
 * the existing parser applies its layer/supports/media gate.
 */

#define CI_URL_MAX      2048   /* longest import URL kept (raw, unresolved) */
#define CI_COND_MAX      512   /* longest layer name / supports() / media list */
#define CI_MAX_DEPTH       4   /* caller: nesting bound (breaks a -> b -> a) */
#define CI_MAX_PER_PAGE   64   /* caller: imports followed per load */
#define CI_MAX_PER_SHEET  32   /* caller: imports read from one sheet */

typedef struct ci_import {
    char url[CI_URL_MAX];
    int  has_layer;               /* 1: `layer` or `layer(name)` was given */
    char layer[CI_COND_MAX];      /* "" = anonymous layer */
    char supports[CI_COND_MAX];   /* condition without outer parens, "" = none */
    char media[CI_COND_MAX];      /* media query list, "" = all */
} ci_import;

/* Reads the leading @import rules of css[0,len) into out (at most cap). Skips
 * whitespace, comments, @charset and @layer statements; stops at the first other
 * rule. A malformed or oversized import is ignored. NULL/0 args => 0. */
size_t ci_scan(const char *css, size_t len, ci_import *out, size_t cap);

/* Builds the wrapper for one import: open = "@layer N {@supports (S) {@media M {"
 * (only the parts present) and close = the matching braces. No condition => both
 * empty. Returns 0, or -1 when an argument is NULL or a buffer is too small. */
int ci_wrap(const ci_import *im, char *open, size_t ocap, char *close, size_t ccap);

/* ci_link_media verdicts (spec/css_import.md "<link media>"). */
#define CI_LM_ALL    0   /* no condition: the sheet applies unwrapped */
#define CI_LM_WRAP   1   /* out holds the trimmed list for "@media <out> {" */
#define CI_LM_SKIP (-1)  /* not wrappable without changing its meaning: drop */

/* Classifies a <link media> attribute m[0,len) and, for CI_LM_WRAP, copies the
 * whitespace-trimmed list into out (NUL-terminated). Any brace, semicolon,
 * backslash, quote, comment opener/closer, '@', NUL or control byte, or a list
 * that does not fit out / CI_COND_MAX, is CI_LM_SKIP. out is "" on every other
 * verdict. NULL out or cap 0 => CI_LM_SKIP. */
int ci_link_media(const char *m, size_t len, char *out, size_t cap);

/* 1 iff every comment and string in css[0,len) terminates and the braces outside
 * them never go negative and end at zero; else 0. NULL => 0 (empty text => 1). */
int ci_balanced(const char *css, size_t len);

/* Recovers css[0,len) in place the way CSS Syntax 5.4 does, so it can be wrapped: every '}'
 * outside comments and strings that would take the depth below zero (a stray closer, which
 * the parser folds into the NEXT rule's prelude, dropping that one rule) becomes '!' (an
 * invalid prelude byte: same rule dropped, no wrapper closed early), and *missing receives
 * the closers an unterminated block needs at EOF (the parser auto-closes them). Returns 0,
 * or -1 on NULL css/missing or an unterminated comment or string (then nothing is safe). */
int ci_repair_braces(char *css, size_t len, size_t *missing);

/* Resolver of a relative reference against a base URL: 0 and a NUL-terminated out,
 * or -1 (the reference is then left as written). */
typedef int (*ci_resolve_fn)(void *ctx, const char *base, const char *ref,
                             char *out, size_t outsz);
/* Output sink: appends s[0,n). Returns 0, or -1 to abort the rewrite. */
typedef int (*ci_emit_fn)(void *ctx, const char *s, size_t n);

/* Emits css[0,len) with every relative url() token outside comments and strings
 * rewritten to url("ABS"), ABS = resolve(base, ref) (spec/css_import.md, "Rebase").
 * Fragment-only, schemed, empty, escaped, unterminated or unresolvable references
 * are emitted unchanged. Returns 0, or -1 when an argument is NULL or emit failed. */
int ci_rebase_urls(const char *css, size_t len, const char *base,
                   ci_resolve_fn resolve, void *rctx, ci_emit_fn emit, void *ectx);

#endif /* FREEDOM_CSS_IMPORT_H */
