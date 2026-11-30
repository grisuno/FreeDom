/* libFuzzer harness for app_menu (spec/app_menu.md): hostile geometry (window sizes,
 * pointer positions, NaN/inf). Invariants: every rectangle is finite, rows stay inside
 * the panel and never overlap, a hit lands on a row that contains the point, and the
 * keyboard never focuses a separator. */
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "app_menu.h"

static double take(const uint8_t **p, size_t *n) {
    double d = 0.0;
    if (*n >= sizeof d) { memcpy(&d, *p, sizeof d); *p += sizeof d; *n -= sizeof d; }
    return d;
}

static void finite_rect(am_rect r) {
    if (!isfinite(r.x) || !isfinite(r.y) || !isfinite(r.w) || !isfinite(r.h) || r.w < 0 || r.h < 0) abort();
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    const uint8_t *p = data;
    size_t n = size;
    double right = take(&p, &n), top = take(&p, &n), maxh = take(&p, &n);
    if (fabs(right) > 1e9 || fabs(top) > 1e9 || fabs(maxh) > 1e9) return 0;
    am_layout l;
    am_compute(right, top, maxh, &l);
    finite_rect(l.panel);
    if (l.n != am_count()) abort();
    for (int i = 0; i < l.n; ++i) {
        finite_rect(l.row[i]);
        if (l.row[i].y < l.panel.y - 1e-6 || l.row[i].y + l.row[i].h > l.panel.y + l.panel.h + 1e-6) abort();
        if (i > 0 && l.row[i].y < l.row[i - 1].y + l.row[i - 1].h - 1e-6) abort();
    }
    finite_rect(l.zoom_in); finite_rect(l.zoom_out); finite_rect(l.zoom_reset);
    while (n >= 2 * sizeof(double)) {
        double x = take(&p, &n), y = take(&p, &n);
        am_part part;
        int r = am_hit(&l, x, y, &part);
        if (r >= 0) {
            if (r >= l.n) abort();
            if (y < l.row[r].y || y >= l.row[r].y + l.row[r].h) abort();
            if (part == AM_PART_ROW && am_item_at(r)->action == AM_SEPARATOR) abort();
        }
    }
    int f = -1;
    for (size_t k = 0; k < size % 64; ++k) {
        f = am_step(f, (data[k % (size ? size : 1)] & 1) ? 1 : -1);
        if (f < 0 || f >= am_count() || am_item_at(f)->action == AM_SEPARATOR) abort();
    }
    return 0;
}
