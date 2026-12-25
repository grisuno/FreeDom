#include "grid_tracks.h"

#include "css.h"

#define GTK_INF 1e12
#define GTK_EPS 1e-9

typedef enum size_kind { SK_PX, SK_AUTO, SK_MIN, SK_MAX, SK_FR } size_kind;

typedef struct gtk_track {
    size_kind lo, hi;
    double    lo_px, hi_px, flex;
} gtk_track;

static gtk_track track_of(gtk_mode mode, double avail, const int *track, const int *minv,
                          size_t ntrack, size_t i) {
    int t = (track != NULL && i < ntrack) ? track[i] : 0;
    int m = (minv != NULL && i < ntrack) ? minv[i] : 0;
    gtk_track r = { SK_AUTO, SK_AUTO, 0.0, 0.0, 0.0 };
    if (t < 0) {
        r.hi = SK_FR;
        r.flex = (double)t / -100.0;
    } else if (t >= CSS_TRACK_PCT && t <= CSS_TRACK_PCT + CSS_TRACK_PCT_MAX) {
        if (mode == GTK_FIT) {
            r.lo = r.hi = SK_PX;
            r.lo_px = avail * (double)(t - CSS_TRACK_PCT) / 1000.0;
            if (m >= CSS_TMIN_CALC - CSS_LEN_MAX && m <= CSS_TMIN_MAX) r.lo_px += (double)(m - CSS_TMIN_CALC);
            if (r.lo_px < 0.0) r.lo_px = 0.0;
            r.hi_px = r.lo_px;
        }
    } else if (t == CSS_TRACK_MIN_CONTENT) {
        r.lo = r.hi = SK_MIN;
    } else if (t == CSS_TRACK_MAX_CONTENT) {
        r.lo = r.hi = SK_MAX;
    } else if (t == CSS_TRACK_ZERO) {
        r.lo = r.hi = SK_PX;
    } else if (t > 0 && t <= CSS_LEN_MAX) {
        r.lo = r.hi = SK_PX;
        r.lo_px = r.hi_px = (double)t;
    }
    if (m == CSS_TMIN_AUTO) r.lo = SK_AUTO;
    else if (m == CSS_TMIN_MIN_CONTENT) r.lo = SK_MIN;
    else if (m == CSS_TMIN_MAX_CONTENT) r.lo = SK_MAX;
    else if (m > 0 && m <= CSS_LEN_MAX) { r.lo = SK_PX; r.lo_px = (double)(m - 1); }
    return r;
}

/* Which contributions of an item the two sizes of one track read. */
static unsigned track_reads(gtk_mode mode, gtk_track t) {
    unsigned need = 0;
    if (t.lo == SK_AUTO || t.lo == SK_MIN || t.hi == SK_MIN) need |= 1u;
    if (t.lo == SK_MAX || t.hi == SK_MAX || t.hi == SK_AUTO) need |= 2u;
    if (t.hi == SK_FR && mode == GTK_MAX_CONTENT) need |= 2u;
    return need;
}

unsigned gtk_needs(gtk_mode mode, const int *track, const int *minv, size_t ntrack, size_t ncols,
                   size_t col, size_t span) {
    unsigned need = 0;
    for (size_t i = col; i < ncols && i - col < span; ++i)
        need |= track_reads(mode, track_of(mode, 0.0, track, minv, ntrack, i));
    return need;
}

/* The space an item asks of the minimum of a track: its automatic minimum, or what the keyword says. */
static double min_ask(const gtk_item *it, size_kind lo) {
    if (lo == SK_MAX) return it->max_w;
    if (lo == SK_AUTO && it->scrolls) return 0.0;
    return it->min_w;
}

static size_t span_of(const gtk_item *it, size_t ncols) {
    size_t sp = (it->span > 0) ? it->span : 1;
    return (sp > ncols - it->col) ? ncols - it->col : sp;
}

/* An item across several tracks (11.5 steps 3 and 4): what its tracks do not already hold goes to the
 * intrinsic ones, in equal parts, or to the flexible ones by their factor when it crosses any that
 * asks for content by keyword. */
static void spanning_item(const gtk_track *t, const gtk_item *it, size_t sp, double gap,
                          double *base, double *limit) {
    double have = gap * (double)(sp - 1), have_hi = have, flex = 0.0;
    size_t nlo = 0, nhi = 0;
    size_kind lo = SK_AUTO;
    for (size_t i = it->col; i < it->col + sp; ++i) {
        have += base[i];
        have_hi += (limit[i] < GTK_INF) ? limit[i] : base[i];
        if (t[i].hi == SK_FR && t[i].lo != SK_PX) flex += t[i].flex;
        if (t[i].hi == SK_FR) nhi = (size_t)-1;
        if (t[i].lo != SK_PX) { ++nlo; if (t[i].lo != SK_AUTO) lo = t[i].lo; }
    }
    /* Grid 1 6.6: the automatic minimum of an item across several tracks, one of them flexible, is 0. */
    double extra = (lo == SK_AUTO && nhi == (size_t)-1) ? 0.0 : min_ask(it, lo) - have;
    if (extra > 0.0 && nlo > 0) {
        for (size_t i = it->col; i < it->col + sp; ++i) {
            if (t[i].lo == SK_PX) continue;
            if (flex > 0.0) { if (t[i].hi == SK_FR) base[i] += extra * t[i].flex / flex; }
            else if (nhi != (size_t)-1) base[i] += extra / (double)nlo;
            if (limit[i] < base[i]) limit[i] = base[i];
        }
    }
    if (nhi != 0) return;                        /* a flexible track takes the rest by itself */
    for (size_t i = it->col; i < it->col + sp; ++i) nhi += t[i].hi != SK_PX;
    extra = it->max_w - have_hi;
    for (size_t i = it->col; nhi > 0 && i < it->col + sp; ++i) {
        if (t[i].hi == SK_PX) continue;
        if (limit[i] >= GTK_INF) limit[i] = base[i];
        if (extra > 0.0 && t[i].hi != SK_MIN) limit[i] += extra / (double)nhi;
    }
}

/* 11.7.1: the size of 1fr when the flexible tracks and what they may not shrink below fill `space`. */
static double fr_size(const gtk_track *t, const double *base, size_t n, double space) {
    unsigned char rigid[FX_MAX_ITEMS] = { 0 };
    for (size_t pass = 0; pass <= n; ++pass) {
        double sum = 0.0, left = space;
        for (size_t i = 0; i < n; ++i) {
            if (t[i].hi != SK_FR || rigid[i]) left -= base[i];
            else sum += t[i].flex;
        }
        if (left < 0.0) left = 0.0;
        double fr = (sum > 0.0) ? left / ((sum < 1.0) ? 1.0 : sum) : 0.0;
        int changed = 0;
        for (size_t i = 0; i < n; ++i)
            if (t[i].hi == SK_FR && !rigid[i] && base[i] > t[i].flex * fr + GTK_EPS) rigid[i] = 1, changed = 1;
        if (!changed) return fr;
    }
    return 0.0;
}

static void grow_to_limits(double *base, const double *limit, size_t n, double free_px) {
    for (size_t pass = 0; pass < n && free_px > GTK_EPS; ++pass) {
        size_t k = 0;
        for (size_t i = 0; i < n; ++i) k += base[i] < limit[i];
        if (k == 0) return;
        double share = free_px / (double)k;
        for (size_t i = 0; i < n; ++i) {
            double room = limit[i] - base[i];
            if (room <= 0.0) continue;
            double add = (share < room) ? share : room;
            base[i] += add;
            free_px -= add;
        }
    }
}

double gtk_columns(gtk_mode mode, double avail, size_t ncols, double gap,
                   const int *track, const int *minv, size_t ntrack,
                   const gtk_item *items, size_t nitems, int stretch, fx_justify justify,
                   double *col_x, double *col_w) {
    if (ncols == 0 || ncols > FX_MAX_ITEMS || !(gap >= 0.0) || col_x == NULL || col_w == NULL ||
        (items == NULL && nitems > 0)) return -1.0;
    if (!(avail > 0.0)) avail = 0.0;
    gtk_track t[FX_MAX_ITEMS];
    double limit[FX_MAX_ITEMS], *base = col_w, gaps = gap * (double)(ncols - 1);
    for (size_t i = 0; i < ncols; ++i) {
        t[i] = track_of(mode, avail, track, minv, ntrack, i);
        base[i] = (t[i].lo == SK_PX) ? t[i].lo_px : 0.0;
        limit[i] = (t[i].hi != SK_PX) ? GTK_INF : (t[i].hi_px > base[i]) ? t[i].hi_px : base[i];
    }
    /* 11.5 step 2: the items inside one track. */
    double asked[FX_MAX_ITEMS] = { 0.0 };
    for (size_t k = 0; k < nitems; ++k) {
        const gtk_item *it = &items[k];
        if (it->col >= ncols || span_of(it, ncols) != 1) continue;
        size_t i = it->col;
        if (t[i].lo != SK_PX) {
            double v = min_ask(it, t[i].lo);
            if (t[i].hi == SK_PX && t[i].lo == SK_AUTO && v > t[i].hi_px) v = t[i].hi_px;
            if (v > base[i]) base[i] = v;
        }
        double hi = (t[i].hi == SK_MIN) ? it->min_w : it->max_w;
        if (t[i].hi != SK_PX && t[i].hi != SK_FR && hi > asked[i]) asked[i] = hi;
    }
    for (size_t i = 0; i < ncols; ++i) {
        if (asked[i] > 0.0) limit[i] = asked[i];
        if (limit[i] < base[i]) limit[i] = base[i];
    }
    for (size_t sp = 2; sp <= ncols; ++sp) {
        int wider = 0;
        for (size_t k = 0; k < nitems; ++k) {
            if (items[k].col >= ncols) continue;
            size_t own = span_of(&items[k], ncols);
            if (own == sp) spanning_item(t, &items[k], sp, gap, base, limit);
            wider |= own > sp;
        }
        if (!wider) break;
    }
    double sum = gaps;
    for (size_t i = 0; i < ncols; ++i) {
        if (limit[i] >= GTK_INF) limit[i] = base[i];
        if (mode == GTK_MAX_CONTENT && t[i].hi != SK_FR) base[i] = limit[i];
        sum += base[i];
    }
    if (mode == GTK_FIT) {
        grow_to_limits(base, limit, ncols, avail - sum);
        double fr = fr_size(t, base, ncols, avail - gaps), used = gaps;
        size_t autos = 0;
        for (size_t i = 0; i < ncols; ++i) {
            if (t[i].hi == SK_FR && t[i].flex * fr > base[i]) base[i] = t[i].flex * fr;
            used += base[i];
            autos += t[i].hi == SK_AUTO;
        }
        for (size_t i = 0; stretch && autos > 0 && avail > used && i < ncols; ++i)
            if (t[i].hi == SK_AUTO) base[i] += (avail - used) / (double)autos;
    } else if (mode == GTK_MAX_CONTENT) {
        double fr = 0.0;
        for (size_t i = 0; i < ncols; ++i) {
            double v = (t[i].hi == SK_FR) ? base[i] / ((t[i].flex > 1.0) ? t[i].flex : 1.0) : 0.0;
            if (v > fr) fr = v;
        }
        for (size_t k = 0; k < nitems; ++k) {
            if (items[k].col >= ncols) continue;
            size_t sp = span_of(&items[k], ncols);
            double flex = 0.0, left = items[k].max_w - gap * (double)(sp - 1);
            for (size_t i = items[k].col; i < items[k].col + sp; ++i) {
                if (t[i].hi == SK_FR) flex += t[i].flex;
                else left -= base[i];
            }
            if (flex > 0.0 && left / ((flex > 1.0) ? flex : 1.0) > fr) fr = left / ((flex > 1.0) ? flex : 1.0);
        }
        for (size_t i = 0; i < ncols; ++i)
            if (t[i].hi == SK_FR && t[i].flex * fr > base[i]) base[i] = t[i].flex * fr;
    }
    sum = gaps;
    for (size_t i = 0; i < ncols; ++i) sum += base[i];
    double left = avail - sum, lead = 0.0, between = 0.0, n = (double)ncols;
    if (mode == GTK_FIT) {
        if (justify == FX_JUSTIFY_CENTER) lead = left / 2.0;     /* unsafe: it may overflow both ways */
        else if (justify == FX_JUSTIFY_END) lead = left;
        else if (left > 0.0 && justify == FX_JUSTIFY_SPACE_BETWEEN && ncols > 1) between = left / (n - 1.0);
        else if (left > 0.0 && justify == FX_JUSTIFY_SPACE_AROUND) between = left / n, lead = between / 2.0;
        else if (left > 0.0 && justify == FX_JUSTIFY_SPACE_EVENLY) between = lead = left / (n + 1.0);
    }
    for (size_t i = 0; i < ncols; ++i) {
        col_x[i] = lead;
        lead += base[i] + gap + between;
    }
    return sum;
}
