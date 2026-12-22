/* line_break.h - soft wrap opportunities inside a word (UAX 14, as Firefox takes them).
 *
 * Contract: spec/line_break.md. Pure: no allocation, no I/O, no locale. The text is
 * hostile UTF-8; malformed bytes count as letters and never stop the scan. */
#ifndef LINE_BREAK_H
#define LINE_BREAK_H

#ifdef __cplusplus
#error "Freedom is C only"
#endif

#include <stddef.h>
#include <stdint.h>

typedef struct lbk_iter {
    const char *s;
    size_t      n, pos;      /* text, and where the next code point is read */
    int         keep_all;    /* word-break: keep-all */
    int         cls;         /* resolved class of the last code point, -1 at the start */
    int         before;      /* the class before it */
    int         flags;       /* context carried over combining marks (line_break.c) */
} lbk_iter;

/* Starts at s[0, n), which holds no space. */
void lbk_init(lbk_iter *it, const char *s, size_t n, int keep_all);

/* Byte offset of the next opportunity: strictly growing, on a code point boundary, n at the
 * end of the text and ever after. */
size_t lbk_next(lbk_iter *it);

/* 1 when a line may break between the end of a and the start of b, two pieces of one word that
 * different inline elements hold. An empty piece never breaks. */
int lbk_between(const char *a, size_t na, const char *b, size_t nb, int keep_all);

/* Offset of the last opportunity inside s[0, n), 0 when there is none. */
size_t lbk_last(const char *s, size_t n, int keep_all);

/* 1 when s[0, cut) ends with a soft hyphen, which shows a hyphen when the line breaks there. */
int lbk_soft_hyphen(const char *s, size_t cut);

#endif
