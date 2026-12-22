#ifndef FREEDOM_INNER_SCROLL_H
#define FREEDOM_INNER_SCROLL_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * inner_scroll (isc_) -- the scroll offsets of the scroll containers inside a page, and their
 * arithmetic. Pure: no I/O, no allocation, no global state. Contract: spec/inner_scroll.md.
 *
 * Guarantees: every offset returned is finite and in [0, max]; the table holds ISC_MAX entries and
 * forgets the one untouched for longest; a non-finite input is 0; NULL is a no-op.
 */

#include <stddef.h>
#include <stdint.h>

#define ISC_MAX 64          /* containers of one page that remember an offset */
#define ISC_THUMB_MIN 24.0  /* px: shortest thumb that can still be grabbed */

typedef struct isc_entry { uint32_t node; unsigned used; double top; } isc_entry;

typedef struct isc_table {
    isc_entry e[ISC_MAX];
    size_t    n;
    unsigned  clock;   /* moves with every write */
} isc_table;

void   isc_clear(isc_table *t);
double isc_get(const isc_table *t, uint32_t node);
void   isc_set(isc_table *t, uint32_t node, double top);

/* top brought into [0, max]. */
double isc_clamp(double top, double max);

/* 1 when a container at top can still move in the direction of delta. */
int    isc_can_move(double top, double max, double delta);

/* The thumb of a track of track_h px that shows view_h of content: 0 when nothing scrolls. *y is
 * relative to the track. */
int    isc_thumb(double track_h, double view_h, double max, double top, double *y, double *h);

/* The offset a thumb of height thumb_h whose top is dragged to y stands for. */
double isc_from_thumb(double track_h, double thumb_h, double max, double y);

/* How far a sticky box of height h whose flow place is top moves (CSS Positioned 3 3.4): inset_top below
 * the top of the scrollport [view_top, view_bottom), inset_bottom above its bottom (NAN: auto), and never
 * out of its containing block [cb_top, cb_bottom). The top edge wins. */
double isc_stick(double top, double h, double view_top, double view_bottom, double inset_top,
                 double inset_bottom, double cb_top, double cb_bottom);

#endif
