/*
 * text_select (txs_) -- selecting and copying the text of a page (spec/text_select.md).
 * Pure: no I/O, no global state. The text is hostile UTF-8, never read outside [text, text + len).
 */
#ifndef FREEDOM_TEXT_SELECT_H
#define FREEDOM_TEXT_SELECT_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

#include <stddef.h>

#define TXS_NONE       ((size_t)-1)
#define TXS_REBASE_MAX 32u          /* places tried for a selection of a re-derived document */

/* One text run of the document, in document order. */
typedef struct txs_block {
    const char *text;
    size_t      len;
    long        node;       /* the element it comes from */
    int         brk;        /* a line starts here */
    int         pre;        /* its white space counts */
    int         skip;       /* never selected (user-select: none, hidden) */
} txs_block;

typedef struct txs_pos { size_t block, off; } txs_pos;
typedef struct txs_sel { txs_pos anchor, focus; } txs_sel;

/* One painted fragment: its rectangle, the horizontal extent of the line that holds it and the
 * bytes of the document it draws. */
typedef struct txs_piece {
    double x, y, w, h;
    double cx0, cx1;
    int    layer;           /* what paints later has the higher one */
    size_t block, off, len;
} txs_piece;

int txs_cmp(txs_pos a, txs_pos b);

/* The ends in document order. 1 when something lies between them. */
int txs_order(const txs_sel *sel, txs_pos *s, txs_pos *e);

/* The piece a press at (x, y) means, or TXS_NONE. */
size_t txs_nearest(const txs_piece *p, size_t n, double x, double y);

/* The word / the paragraph around pos. 0 when there is none. */
int txs_word(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e);
int txs_para(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e);
int txs_all(const txs_block *b, size_t n, txs_pos *s, txs_pos *e);

/* The plain text of [s, e) into out (at most cap bytes, no NUL). Returns the bytes it needs. */
size_t txs_text(const txs_block *b, size_t n, txs_pos s, txs_pos e, char *out, size_t cap);

/* Moves [*s, *e) to where the same text (want, wlen) is in these blocks; node is the element the
 * selection started in. 1, or 0 with the ends untouched. */
int txs_rebase(const txs_block *b, size_t n, const char *want, size_t wlen, long node,
               txs_pos *s, txs_pos *e);

#endif /* FREEDOM_TEXT_SELECT_H */
