/*
 * compositor (cx_) -- pure CSS stacking-context + paint-order logic.
 * See include/compositor.h and spec/compositor.md. No I/O, no Cairo, no allocation.
 */

#include "compositor.h"

#include <math.h>
#include <string.h>
#include "css.h" /* css_position / css_mix_blend / css_isolation constants */

/* A box is "positioned" for stacking purposes when position is anything but static
 * (and set). unset (0) behaves like static: in-flow. */
static int is_positioned(int position) {
    return position == CSS_POS_RELATIVE || position == CSS_POS_ABSOLUTE
        || position == CSS_POS_FIXED    || position == CSS_POS_STICKY;
}

int cx_forms_stacking_context(const cx_style *s) {
    if (s == NULL) return 0;
    /* opacity < 1 (a set percentage below 100). */
    if (s->opacity >= 0 && s->opacity < 100) return 1;
    /* mix-blend-mode other than normal (any real blend). */
    if (s->mix_blend > CSS_MB_NORMAL) return 1;
    /* isolation: isolate. */
    if (s->isolation == CSS_ISO_ISOLATE) return 1;
    /* transform other than none (M1.2). */
    if (s->has_transform) return 1;
    /* relative/absolute WITH a real z-index. */
    if ((s->position == CSS_POS_RELATIVE || s->position == CSS_POS_ABSOLUTE)
        && !s->z_auto) return 1;
    /* fixed / sticky always establish a stacking context. */
    if (s->position == CSS_POS_FIXED || s->position == CSS_POS_STICKY) return 1;
    return 0;
}

cx_layer cx_box_layer(const cx_style *s) {
    if (s == NULL) return CX_LAYER_BLOCK;
    if (cx_forms_stacking_context(s)) {
        if (!s->z_auto && s->z_index < 0) return CX_LAYER_NEG_Z;
        if (!s->z_auto && s->z_index > 0) return CX_LAYER_POS_Z;
        return CX_LAYER_ZERO_Z; /* z-index 0 or auto */
    }
    /* Not a stacking context: a positioned box with z:auto still paints in the
     * positioned/zero layer (CSS 2.1 App E point 8). */
    if (is_positioned(s->position)) return CX_LAYER_ZERO_Z;
    if (s->is_float) return CX_LAYER_FLOAT;
    if (s->is_inline) return CX_LAYER_INLINE;
    return CX_LAYER_BLOCK;
}

/* Effective z used to order within a layer: auto collapses to 0 (the ZERO_Z layer). */
static int eff_z(const cx_item *it) {
    return it->z_auto ? 0 : it->z_index;
}

int cx_item_compare(const cx_item *a, const cx_item *b) {
    if (a == NULL || b == NULL) {
        if (a == b) return 0;
        return (a == NULL) ? -1 : 1; /* NULL sorts first, defensively */
    }
    if (a->layer != b->layer) return (a->layer < b->layer) ? -1 : 1;
    int za = eff_z(a), zb = eff_z(b);
    if (za != zb) return (za < zb) ? -1 : 1;
    if (a->doc_order != b->doc_order) return (a->doc_order < b->doc_order) ? -1 : 1;
    return 0;
}

/* Stable: equal keys keep their relative order. Runs of CX_RUN by insertion, then bottom-up
 * merges through a fixed buffer in blocks -- no allocation -- so a page with hundreds of
 * positioned boxes, sorted once per sub-layout, is not quadratic. A run longer than the buffer
 * falls back to insertion (correct, only slower). */
#define CX_RUN 16u
#define CX_BUF 1024u

static void insertion(cx_item *items, size_t lo, size_t hi) {
    for (size_t i = lo + 1; i < hi; ++i) {
        cx_item key = items[i];
        size_t j = i;
        while (j > lo && cx_item_compare(&items[j - 1], &key) > 0) {
            items[j] = items[j - 1];
            --j;
        }
        items[j] = key;
    }
}

void cx_sort(cx_item *items, size_t n) {
    if (items == NULL || n < 2) return;
    if (n <= CX_RUN || n > CX_BUF) { insertion(items, 0, n); return; }
    for (size_t lo = 0; lo < n; lo += CX_RUN) insertion(items, lo, (lo + CX_RUN < n) ? lo + CX_RUN : n);
    cx_item left[CX_BUF];
    for (size_t width = CX_RUN; width < n; width *= 2) {
        for (size_t lo = 0; lo + width < n; lo += 2 * width) {
            size_t mid = lo + width, hi = (mid + width < n) ? mid + width : n;
            if (cx_item_compare(&items[mid - 1], &items[mid]) <= 0) continue;   /* in order */
            memcpy(left, items + lo, width * sizeof *left);
            size_t a = 0, b = mid, o = lo;
            while (a < width && b < hi)
                items[o++] = (cx_item_compare(&items[b], &left[a]) < 0) ? items[b++] : left[a++];
            while (a < width) items[o++] = left[a++];
        }
    }
}

double cx_ink_reach(const int (*layers)[6], int n, int outline_w, int outline_offset) {
    double reach = 0.0;
    for (int k = 0; layers != NULL && k < n; ++k) {
        const int *l = layers[k];
        if (l[4] == -1 || l[5] == 1) continue;
        double off = fabs((double)l[0]) > fabs((double)l[1]) ? fabs((double)l[0]) : fabs((double)l[1]);
        double blur = (l[2] > 0) ? (double)l[2] : 0.0;
        double r = off + ((l[3] > 0) ? (double)l[3] : 0.0) + ceil(blur * 1.5) + 1.0;
        if (r > reach) reach = r;
    }
    if (outline_w > 0) {
        double r = (double)outline_w + ((outline_offset > 0) ? (double)outline_offset : 0.0);
        if (r > reach) reach = r;
    }
    return reach;
}

int cx_span_visible(double top, double h, double reach, double view_top, double view_h) {
    if (!isfinite(top) || !isfinite(h) || !isfinite(reach) || !isfinite(view_top) ||
        !isfinite(view_h))
        return 1;
    return (top + h + reach >= view_top) && (top - reach <= view_top + view_h);
}
