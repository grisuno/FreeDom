/* libFuzzer harness for gtk_columns (spec/grid_tracks.md). Oracles: every width is finite and not
 * negative, a px minimum holds, the sum is the widths plus the gaps, min-content <= max-content. */
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "css.h"
#include "grid_tracks.h"

#define NMAX 24

typedef struct rd { const uint8_t *p; size_t n; } rd;

static unsigned u16(rd *r) {
    if (r->n < 2) return 0;
    unsigned v = (unsigned)r->p[0] | (unsigned)r->p[1] << 8;
    r->p += 2;
    r->n -= 2;
    return v;
}

static int track_code(rd *r) {
    unsigned k = u16(r), v = u16(r);
    switch (k % 7) {
        case 0: return 0;
        case 1: return -(int)v - 1;
        case 2: return CSS_TRACK_MIN_CONTENT;
        case 3: return CSS_TRACK_MAX_CONTENT;
        case 4: return CSS_TRACK_PCT + (int)(v % (CSS_TRACK_PCT_MAX + 1));
        case 5: return (int)(v << 16 | k);          /* whatever a hostile worker sends */
        default: return (int)v + 1;
    }
}

static int min_code(rd *r) {
    unsigned k = u16(r), v = u16(r);
    switch (k % 6) {
        case 0: return 0;
        case 1: return (int)v + 1;
        case 2: return CSS_TMIN_MIN_CONTENT;
        case 3: return CSS_TMIN_MAX_CONTENT;
        case 4: return CSS_TMIN_AUTO;
        default: return CSS_TMIN_CALC + (int)v - 30000;
    }
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    rd r = { data, size };
    size_t ncols = u16(&r) % NMAX + 1, nitems = u16(&r) % NMAX;
    double avail = u16(&r) / 8.0, gap = u16(&r) % 64;
    unsigned mode = u16(&r), opt = u16(&r);
    int track[NMAX], minv[NMAX];
    gtk_item it[NMAX];
    for (size_t i = 0; i < ncols; ++i) { track[i] = track_code(&r); minv[i] = min_code(&r); }
    for (size_t i = 0; i < nitems; ++i) {
        double a = u16(&r) / 16.0, b = u16(&r) / 16.0;
        it[i] = (gtk_item){ u16(&r) % (NMAX + 2), u16(&r) % (NMAX + 2), a < b ? a : b, a < b ? b : a, a > 2000 };
    }
    double x[NMAX], w[NMAX], sum = gap * (double)(ncols - 1);
    double got = gtk_columns((gtk_mode)(mode % 3), avail, ncols, gap, track, minv, ncols, it, nitems,
                             opt & 1, (fx_justify)((opt >> 1) % 7), x, w);
    if (!isfinite(got) || got < 0.0) __builtin_trap();
    for (size_t i = 0; i < ncols; ++i) {
        if (!isfinite(w[i]) || !isfinite(x[i]) || w[i] < 0.0) __builtin_trap();
        if (minv[i] > 0 && minv[i] <= CSS_LEN_MAX && w[i] + 1e-6 < minv[i] - 1) __builtin_trap();
        sum += w[i];
    }
    if (fabs(sum - got) > 1e-6 * (1.0 + sum)) __builtin_trap();
    double lo = gtk_columns(GTK_MIN_CONTENT, 0, ncols, gap, track, minv, ncols, it, nitems, 1, FX_JUSTIFY_NORMAL, x, w);
    double hi = gtk_columns(GTK_MAX_CONTENT, 0, ncols, gap, track, minv, ncols, it, nitems, 1, FX_JUSTIFY_NORMAL, x, w);
    if (lo > hi + 1e-6 * (1.0 + hi)) __builtin_trap();
    return 0;
}
