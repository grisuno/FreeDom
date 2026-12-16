/* sel_syntax (sx_) -- is a selectors string well formed? (spec/sel_syntax.md)
 * Pure, no I/O, no allocation. Conservative: 0 only for a structural error Firefox 153 also
 * rejects; an unknown pseudo-class/element name is not an error here. */
#ifndef FREEDOM_SEL_SYNTAX_H
#define FREEDOM_SEL_SYNTAX_H
#ifdef __cplusplus
#error "Freedom is C-only"
#endif
#include <stddef.h>

#define SX_MAX_DEPTH 32

/* 1 when s[0,n) is a syntactically valid selector list, 0 when not. */
int sx_valid(const char *s, size_t n);

#endif
