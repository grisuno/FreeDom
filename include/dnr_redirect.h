#ifndef FREEDOM_DNR_REDIRECT_H
#define FREEDOM_DNR_REDIRECT_H

#include <stddef.h>

#include "dnr_regex.h"
#include "json_lite.h"

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * dnr_redirect (drd_) -- where a declarativeNetRequest redirect sends a request
 * (spec/dnr_redirect.md): a fixed URL, a transform of the requested one, or a substitution of what
 * its regexFilter matched. Pure: the parent judges the new address from the start.
 */

#define DRD_MAX_URL  8192u   /* bytes of a target, NUL included (= SF_MAX_URL) */
#define DRD_MAX_PLAN 8192u   /* bytes of a compiled plan, NUL included */

typedef enum { DRD_PATH = 0, DRD_URL, DRD_TRANSFORM, DRD_REGEX } drd_kind;

/* Compiles the action.redirect object `node` into a NUL-terminated plan (never holding a NUL inside).
 * re: the compiled regexFilter of the rule, or NULL. 0, or -1 when it is malformed (the rule is dropped).
 * DRD_PATH: the plan is the package path without its leading '/'. */
int drd_parse(const jsl_doc *d, int node, const drx *re, drd_kind *kind, char *plan, size_t cap);

/* The address the plan gives for url, NUL-terminated into out. 1, or 0 when it gives none: not a
 * usable address, too long, or the requested one again. Never for DRD_PATH. */
int drd_apply(drd_kind kind, const char *plan, const drx *re, const char *url, char *out, size_t cap);

#endif /* FREEDOM_DNR_REDIRECT_H */
