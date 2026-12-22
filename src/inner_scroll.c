/* inner_scroll — offsets of the scroll containers inside a page (spec/inner_scroll.md). Pure. */
#include "inner_scroll.h"

#include <math.h>
#include <string.h>

static double finite_or_zero(double v) { return isfinite(v) ? v : 0.0; }

void isc_clear(isc_table *t) {
    if (t != NULL) memset(t, 0, sizeof *t);
}

double isc_get(const isc_table *t, uint32_t node) {
    if (t == NULL) return 0.0;
    for (size_t i = 0; i < t->n && i < ISC_MAX; ++i)
        if (t->e[i].node == node) return t->e[i].top;
    return 0.0;
}

void isc_set(isc_table *t, uint32_t node, double top) {
    if (t == NULL) return;
    top = fmax(0.0, finite_or_zero(top));
    size_t at = 0;
    while (at < t->n && t->e[at].node != node) ++at;
    if (at == t->n) {
        if (t->n < ISC_MAX) ++t->n;
        else
            for (size_t i = at = 0; i < ISC_MAX; ++i)
                if (t->clock - t->e[i].used > t->clock - t->e[at].used) at = i;
    }
    t->e[at] = (isc_entry){ node, ++t->clock, top };
}

double isc_clamp(double top, double max) {
    max = fmax(0.0, finite_or_zero(max));
    return fmin(fmax(0.0, finite_or_zero(top)), max);
}

int isc_can_move(double top, double max, double delta) {
    top = isc_clamp(top, max);
    return delta > 0.0 ? top < finite_or_zero(max) - 0.5 : delta < 0.0 && top > 0.5;
}

int isc_thumb(double track_h, double view_h, double max, double top, double *y, double *h) {
    track_h = finite_or_zero(track_h);
    view_h = finite_or_zero(view_h);
    max = finite_or_zero(max);
    if (y == NULL || h == NULL || !(track_h > 0.0) || !(view_h > 0.0) || !(max > 0.0)) return 0;
    double th = fmin(track_h, fmax(ISC_THUMB_MIN, track_h * (view_h / (view_h + max))));
    *h = th;
    *y = (track_h - th) * (isc_clamp(top, max) / max);
    return 1;
}

double isc_from_thumb(double track_h, double thumb_h, double max, double y) {
    double travel = finite_or_zero(track_h) - finite_or_zero(thumb_h);
    if (!(travel > 0.0)) return 0.0;
    return isc_clamp(isc_clamp(y, travel) / travel * finite_or_zero(max), max);
}

double isc_stick(double top, double h, double view_top, double view_bottom, double inset_top,
                 double inset_bottom, double cb_top, double cb_bottom) {
    double d = 0.0;
    if (!isfinite(top) || !isfinite(h) || !isfinite(view_top) || !isfinite(view_bottom) ||
        !isfinite(cb_top) || !isfinite(cb_bottom)) return 0.0;
    if (isfinite(inset_bottom)) {
        double over = top + h - (view_bottom - inset_bottom);
        if (over > 0.0) d = -fmin(over, fmax(0.0, top - cb_top));
    }
    if (isfinite(inset_top)) {
        double short_of = view_top + inset_top - (top + d);
        if (short_of > 0.0) d = fmax(d, fmin(d + short_of, fmax(0.0, cb_bottom - h - top)));
    }
    return finite_or_zero(d);
}
