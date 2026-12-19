/* A nested flex container is laid out before the line it sits on has a height. When that line
 * stretches it, the free space reaches its content here: the container's items, recorded as they
 * were placed, are moved or grown in place (Flexbox 9.4 steps 8, 9 and 11; Box Alignment 5). */
#include "bui_shared.h"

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

int grow_container(rc_layout *L, int cont_id, double extra, unsigned depth) {
    const rc_grow_cont *c = NULL;
    /* The newest record: a container laid out twice (a band retried beside a float) kept the last. */
    for (size_t i = L->ngrow_cont; c == NULL && i-- > 0;)
        if (L->grow_conts[i].cont_id == cont_id) c = &L->grow_conts[i];
    if (c == NULL || !(extra > 0.0) || depth >= BT_MAX_DEPTH) return c != NULL;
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
        const rc_grow_item *it = &L->grow_items[k];
        if (!lines_grow) {
            if (all > 0.0) shift_item(L, it, all);
        } else if (it->align == BT_ALIGN_CENTER) {
            shift_item(L, it, extra / 2.0);
        } else if (it->align == BT_ALIGN_END) {
            shift_item(L, it, extra);
        } else if (it->align == BT_ALIGN_STRETCH) {
            if (it->root < L->nbox) L->boxes[it->root].h += extra;
            if (!grow_container(L, it->cont_id, extra, depth + 1) && it->vcenter)
                shift_content(L, it, extra / 2.0);
        }
    }
    return 1;
}
