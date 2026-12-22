/* bui_clamp -- line-clamp (CSS Overflow 4 "line-clamp"): a block keeps its first N line boxes
 * and the last one ends in an ellipsis.
 *
 * The extra rows are cut from the layout, not clipped at paint time: the box, and everything
 * after it, takes the height the author asked for. Both places a block's content closes -- the
 * box stack (close_top_box) and a flex/grid item (layout_container) -- come through here. */

#include "bui_shared.h"

#include <stdlib.h>
#include <string.h>

/* Ends row r, whose fragments are the last of the list, with an ellipsis inside `right`. */
static void end_with_ellipsis(rc_layout *L, rc_row *r, double right) {
    if (L->cr == NULL || r->kind != RC_TEXT || r->count == 0 ||
        r->first + r->count != L->nfrag)
        return;
    rc_frag e = L->frags[L->nfrag - 1];
    e.repl = NULL;
    e.text = FLOW_ELLIPSIS;
    e.len = sizeof FLOW_ELLIPSIS - 1;
    e.width = styled_advance(L->cr, &e);
    while (r->count > 0) {
        rc_frag *f = &L->frags[L->nfrag - 1];
        double room = right - e.width - f->x;
        if (f->width <= room) break;
        double acc = 0.0;
        size_t keep = 0;
        while (f->repl == NULL && keep < f->len) {
            rc_frag c = *f;
            c.text = f->text + keep;
            c.len = utf8_clen(f->text + keep, f->len - keep);
            double cw = styled_advance(L->cr, &c);
            if (acc + cw > room) break;
            acc += cw;
            keep += c.len;
        }
        if (keep > 0) {
            f->len = keep;
            f->width = acc;
            break;
        }
        if (r->count == 1) break;   /* a line always keeps something before its ellipsis */
        --L->nfrag;
        --r->count;
    }
    const rc_frag *last = &L->frags[L->nfrag - 1];
    e.x = last->x + last->width;
    rc_frag *slot = rc_add_frag(L);
    if (slot == NULL) return;
    *slot = e;
    ++r->count;
}

void clamp_lines(rc_layout *L, rc_state *s, size_t row0, size_t box0, int lines, double right) {
    if (lines <= 0 || L->nrow <= row0 || L->nrow - row0 <= (size_t)lines) return;
    size_t cut = row0 + (size_t)lines;
    double bottom = L->rows[cut - 1].top + L->rows[cut - 1].height;
    /* Boxes opened by the discarded rows go with them, or they would paint decoration around
     * content that is no longer there. */
    for (size_t bi = L->nbox; bi > box0; --bi) {
        if (L->boxes[bi - 1].top < bottom) break;
        L->nbox = bi - 1;
    }
    /* Only a text row owns a fragment range: a picture's row says 0, which is everybody's. */
    for (size_t ri = cut; ri < L->nrow; ++ri)
        if (L->rows[ri].kind == RC_TEXT && L->rows[ri].count > 0) {
            L->nfrag = L->rows[ri].first;
            break;
        }
    L->nrow = cut;
    if (s->cur_top > bottom) s->cur_top = bottom;
    end_with_ellipsis(L, &L->rows[cut - 1], right);
}

/* Drops the rows from row0 and the boxes from box0 that start at or past `bottom`: the scrolled-out
 * part of a height-capped scroll container. Each row is asked on its own -- the items of a nested
 * container are not in top order -- and only a text row owns a fragment range: the `first` of a
 * picture's row is 0, and cutting there erased every word of the list (YouTube's suggestions). */
void drop_rows_past(rc_layout *L, size_t row0, size_t box0, double bottom) {
    size_t out = row0, fout = (size_t)-1, n = L->nrow - row0;
    if (L->nrow <= row0) return;
    int *moved = (int *)calloc(n, sizeof *moved);      /* new 1-based row of each old one, 0 = dropped */
    if (moved == NULL) return;                         /* fail open: painted past the cap, never lost */
    for (size_t ri = row0; ri < L->nrow; ++ri) {
        rc_row r = L->rows[ri];
        int owns = (r.kind == RC_TEXT && r.count > 0);
        if (owns && fout == (size_t)-1) fout = r.first;
        if (r.top >= bottom) continue;
        if (owns && r.first >= fout) {
            if (r.first != fout) memmove(&L->frags[fout], &L->frags[r.first], r.count * sizeof *L->frags);
            r.first = fout;
            fout += r.count;
        }
        L->rows[out++] = r;
        moved[ri - row0] = (int)out;
    }
    for (size_t b = box0; b < L->nbox; ++b) {
        size_t at = (L->boxes[b].ibox_row > 0) ? (size_t)L->boxes[b].ibox_row - 1 : 0;
        if (L->boxes[b].ibox_row > 0 && at >= row0 && at - row0 < n) L->boxes[b].ibox_row = moved[at - row0];
    }
    for (size_t r = row0; r < out; ++r) {
        size_t at = (L->rows[r].atom_row > 0) ? (size_t)L->rows[r].atom_row - 1 : 0;
        if (L->rows[r].atom_row > 0 && at >= row0 && at - row0 < n) L->rows[r].atom_row = moved[at - row0];
    }
    free(moved);
    if (fout != (size_t)-1 && fout < L->nfrag) L->nfrag = fout;
    L->nrow = out;
    for (; L->nbox > box0 && L->boxes[L->nbox - 1].top >= bottom; --L->nbox) {
        int bid = L->boxes[L->nbox - 1].block_id;
        if (bid >= 0 && (size_t)bid < BT_MAX_POSITIONED) L->cut_off[bid] = 1;
    }
}
