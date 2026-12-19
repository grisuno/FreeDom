#ifndef FREEDOM_GRID_TRACKS_H
#define FREEDOM_GRID_TRACKS_H

#include <stddef.h>

#include "flex_layout.h"

#ifdef __cplusplus
#error "Freedom is pure C11; C++ is not supported."
#endif

/* Column track sizing by content (CSS Grid 1 sections 11.3 to 11.8). Pure. spec/grid_tracks.md.
 *
 * A track is the pair the cascade emits: `track` its maximum (0 auto, > 0 px, < 0 fr x100, or one of
 * the CSS_TRACK_* codes of css.h) and `minv` its minmax() minimum (0 none, N > 0 = N-1 px, or a
 * CSS_TMIN_* code). Tracks past `ntrack` are auto. */

typedef enum gtk_mode {
    GTK_FIT = 0,       /* a definite available width */
    GTK_MIN_CONTENT,   /* the grid's own min-content size is being asked */
    GTK_MAX_CONTENT
} gtk_mode;

typedef struct gtk_item {
    size_t col, span;  /* first track (0-based) and how many, >= 1 */
    double min_w;      /* min-content contribution, outer px */
    double max_w;      /* max-content contribution, outer px */
    int    scrolls;    /* its automatic minimum is zero (a scroll container) */
} gtk_item;

/* Which contributions gtk_columns reads for an item spanning these tracks: bit 0 min, bit 1 max.
 * Measuring is what costs, so the caller asks first. */
unsigned gtk_needs(gtk_mode mode, const int *track, const int *minv, size_t ntrack, size_t ncols,
                   size_t col, size_t span);

/* Widths of `ncols` tracks into col_w and their left edges into col_x. `stretch`: justify-content is
 * normal, so what is left over widens the auto tracks; otherwise `justify` places the tracks in it.
 * Returns the sum of tracks and gaps, or a negative number on a bad argument. */
double gtk_columns(gtk_mode mode, double avail, size_t ncols, double gap,
                   const int *track, const int *minv, size_t ntrack,
                   const gtk_item *items, size_t nitems, int stretch, fx_justify justify,
                   double *col_x, double *col_w);

#endif /* FREEDOM_GRID_TRACKS_H */
