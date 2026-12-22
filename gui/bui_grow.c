/* A nested flex container is laid out before the line it sits on has a height. When that line
 * stretches it, the free space reaches its content here: the container's items, recorded as they
 * were placed, are moved or grown in place (Flexbox 9.4 steps 8, 9 and 11; Box Alignment 5). */
#include "bui_shared.h"

#include <math.h>

static int grow_reserve(void **p, size_t *cap, size_t need, size_t size) {
    if (need <= *cap) return 1;
    size_t nc = (*cap != 0) ? *cap * 2 : 32;
    while (nc < need) nc *= 2;
    if (nc > (size_t)-1 / size) return 0;
    void *g = realloc(*p, nc * size);
    if (g == NULL) return 0;
    *p = g;
    *cap = nc;
    return 1;
}

void grow_record(rc_layout *L, const rc_grow_cont *c, const rc_grow_item *items) {
    if (c->cont_id < 0 || c->nitem == 0) return;
    if (!grow_reserve((void **)&L->grow_conts, &L->capgrow_cont, L->ngrow_cont + 1, sizeof *c) ||
        !grow_reserve((void **)&L->grow_items, &L->capgrow_item, L->ngrow_item + c->nitem, sizeof *items))
        return;
    rc_grow_cont *e = &L->grow_conts[L->ngrow_cont++];
    *e = *c;
    e->item0 = L->ngrow_item;
    memcpy(&L->grow_items[L->ngrow_item], items, c->nitem * sizeof *items);
    L->ngrow_item += c->nitem;
}

static void shift_content(rc_layout *L, const rc_grow_item *it, double dy) {
    for (size_t r = it->row0; r < it->row0 + it->nrow && r < L->nrow; ++r) L->rows[r].top += dy;
    for (size_t b = it->box0; b < it->box0 + it->nbox && b < L->nbox; ++b) L->boxes[b].top += dy;
    for (size_t q = it->oof0; q < it->oof0 + it->noof && q < L->noof_log; ++q)
        L->oof_sy[L->oof_log[q]] += dy;
}

static void shift_item(rc_layout *L, const rc_grow_item *it, double dy) {
    shift_content(L, it, dy);
    if (it->root < L->nbox) L->boxes[it->root].top += dy;
}

/* The newest record: a container laid out twice (a band retried beside a float) kept the last. */
static rc_grow_cont *record_of(rc_layout *L, int cont_id) {
    for (size_t i = L->ngrow_cont; cont_id >= 0 && i-- > 0;)
        if (L->grow_conts[i].cont_id == cont_id) return &L->grow_conts[i];
    return NULL;
}

int grow_container(rc_layout *L, int cont_id, double extra, unsigned depth) {
    rc_grow_cont *c = record_of(L, cont_id);
    if (c == NULL || !(extra > 0.0) || depth >= BT_MAX_DEPTH) return c != NULL;
    c->extent += extra;
    double all = 0.0;
    int lines_grow = 0;
    if (c->is_col) {
        all = (c->pack == CSS_AK_CENTER) ? extra / 2.0 : (c->pack == CSS_AK_END) ? extra : 0.0;
    } else if (c->wraps && (c->pack == CSS_AK_CENTER || c->pack == CSS_AK_SPACE_AROUND ||
                            c->pack == CSS_AK_SPACE_EVENLY)) {
        all = extra / 2.0;      /* exact for the middle; space-* keeps its lines together */
    } else if (c->wraps && c->pack == CSS_AK_END) {
        all = extra;
    } else {
        lines_grow = !c->wraps || (c->nlines == 1 && (c->pack == CSS_AK_UNSET || c->pack == CSS_AK_AUTO ||
                                                     c->pack == CSS_AK_STRETCH));
    }
    for (size_t k = c->item0; k < c->item0 + c->nitem; ++k) {
        rc_grow_item *it = &L->grow_items[k];
        if (!lines_grow) {
            if (all > 0.0) shift_item(L, it, all);
        } else if (it->align == BT_ALIGN_CENTER) {
            shift_item(L, it, extra / 2.0);
        } else if (it->align == BT_ALIGN_END) {
            shift_item(L, it, extra);
        } else if (it->align == BT_ALIGN_STRETCH) {
            it->h += extra;
            if (it->root < L->nbox) L->boxes[it->root].h += extra;
            if (!grow_container(L, it->cont_id, extra, depth + 1) && it->vcenter)
                shift_content(L, it, extra / 2.0);
        }
    }
    return 1;
}

/* Item k of the records ends up h tall. */
static void item_resize(rc_layout *L, size_t k, double h, unsigned depth) {
    rc_grow_item *it = &L->grow_items[k];
    double extra = h - it->h, content = it->content;
    int cont_id = it->cont_id;
    it->h = h;
    if (it->root < L->nbox) L->boxes[it->root].h = h;
    if (record_of(L, cont_id) != NULL)
        content = fit_container(L, cont_id, h - it->edge, depth + 1) + it->edge;
    else if (it->vcenter && extra != 0.0)
        shift_content(L, it, extra / 2.0);
    if (it->scrolls && it->root < L->nbox) L->boxes[it->root].scroll_max = fmax(0.0, content - h);
}

static double least_h(const rc_grow_item *it) {
    return (it->min >= 0.0) ? fmax(it->min, it->edge) : it->clips ? it->edge : it->nat;
}

static void fit_column(rc_layout *L, rc_grow_cont *c, double H, unsigned depth) {
    fx_item in[BT_MAX_CHILDREN];
    fx_result out[BT_MAX_CHILDREN];
    double taken = 0.0, grow = 0.0, now = 0.0, moved = 0.0;
    const size_t n = c->nitem, i0 = c->item0;
    if (n == 0 || n > BT_MAX_CHILDREN) return;
    for (size_t k = 0; k < n; ++k) {
        const rc_grow_item *it = &L->grow_items[i0 + k];
        double max = (it->max > 0.0) ? fmax(it->max, it->edge) : 0.0;
        in[k] = (fx_item){ .basis = fmax(it->basis >= 0.0 ? it->basis : it->nat, it->edge),
                           .grow = it->grow, .shrink = it->shrink, .min = least_h(it), .max = max };
        taken += it->margins;
        grow += it->grow;
        now += it->h;
    }
    taken += c->gap * (double)(n - 1);
    if (now + taken <= H + 0.5 && grow <= 0.0) return;   /* free space is justify-content's: placed */
    if (fx_flex_line(in, n, fmax(0.0, H - taken), 0.0, FX_JUSTIFY_START, out) != FX_OK) return;
    now = taken;
    for (size_t i = 0; i < n; ++i) {
        size_t k = c->reverse ? n - 1 - i : i;
        rc_grow_item *it = &L->grow_items[i0 + k];
        double was = it->h;
        if (moved != 0.0) shift_item(L, it, moved);
        if (fabs(out[k].size - was) > 0.01) item_resize(L, i0 + k, out[k].size, depth);
        moved += it->h - was;
        now += it->h;
    }
    c->extent = now;
}

static void fit_row(rc_layout *L, rc_grow_cont *c, double H, unsigned depth) {
    double extra = H - c->extent;
    double tallest = 0.0;
    if (c->wraps || extra > -0.01) return;
    for (size_t k = c->item0; k < c->item0 + c->nitem; ++k) {
        rc_grow_item *it = &L->grow_items[k];
        if (it->align == BT_ALIGN_CENTER) shift_item(L, it, extra / 2.0);
        else if (it->align == BT_ALIGN_END) shift_item(L, it, extra);
        else if (it->align == BT_ALIGN_STRETCH)
            item_resize(L, k, fmax(fmax(it->min, it->edge), it->h + extra), depth);
        double below = it->h + it->margins;
        if (!it->clips) below = fmax(below, it->nat + it->margins);
        tallest = fmax(tallest, below);
    }
    c->extent = fmax(H, tallest);
}

double fit_container(rc_layout *L, int cont_id, double H, unsigned depth) {
    rc_grow_cont *c = record_of(L, cont_id);
    if (c == NULL || !(H >= 0.0)) return H;
    if (depth >= BT_MAX_DEPTH) return c->extent;
    if (c->is_col) fit_column(L, c, H, depth);
    else fit_row(L, c, H, depth);
    c = record_of(L, cont_id);
    double extra = H - c->extent;
    if (extra > 0.01 && depth > 0) (void)grow_container(L, cont_id, extra, depth);
    return c->extent;
}
