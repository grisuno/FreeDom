#ifndef FREEDOM_DNR_REGEX_H
#define FREEDOM_DNR_REGEX_H

#include <stddef.h>

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * dnr_regex (drx_) -- the regexFilter of a declarativeNetRequest rule (spec/dnr_regex.md): an RE2
 * subset compiled to a Pike VM. Matching never backtracks: O(program * text) time, O(program)
 * memory, no recursion over the text. Pure: no I/O.
 */

#define DRX_MAX_PATTERN 2048u   /* bytes of a pattern (= DNR_MAX_FILTER) */
#define DRX_MAX_PROG    4096u   /* instructions after counted repetitions are expanded */
#define DRX_MAX_DEPTH   64u     /* nested groups */
#define DRX_MAX_REPEAT  1000u   /* n and m of {n,m}, as RE2 */
#define DRX_CAPS        20u     /* offsets of a match: [2g, 2g+1) is group g, 0 the whole match */
#define DRX_NONE        ((size_t)-1)   /* a group that took no part */

typedef enum drx_status {
    DRX_OK = 0,
    DRX_ERR_SYNTAX,   /* outside the accepted subset (isRegexSupported: syntaxError) */
    DRX_ERR_MEMORY    /* program too large or out of memory (memoryLimitExceeded) */
} drx_status;

typedef struct drx drx;

/* Compiles pat[0..len). case_sensitive 0 folds ASCII letters of pattern and text. *out on DRX_OK. */
drx_status drx_compile(const char *pat, size_t len, int case_sensitive, drx **out);

/* The same, keeping where groups 1..9 are: only such a program answers drx_match. */
drx_status drx_compile_groups(const char *pat, size_t len, int case_sensitive, drx **out);

/* How many capturing groups the pattern has, at most 9. */
int drx_groups(const drx *r);

/* The leftmost match and its groups, preferring earlier alternatives as RE2 does. 1, 0, or -1 when
 * its memory bound is exceeded. Visits each (instruction, position) once. */
int drx_match(const drx *r, const char *text, size_t len, size_t cap[DRX_CAPS]);

/* 1 when some substring of text[0..len) matches, else 0. */
int drx_search(const drx *r, const char *text, size_t len);

/* Reference search by backtracking over the parsed tree (the fuzz oracle): 1, 0, or -1 when its
 * step budget ran out. *at (may be NULL): where the leftmost match begins. Exponential: never call it
 * on hostile input outside a fuzzer. */
int drx_search_slow(const drx *r, const char *text, size_t len, size_t *at);

void drx_free(drx *r);

#endif /* FREEDOM_DNR_REGEX_H */
