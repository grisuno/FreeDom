/* bui_caption -- a <caption> is outside its table's borders and background (CSS 2.1 17.4).
 *
 * The caption is laid out where the source has it, as the first box inside the table's; when the table
 * closes, the caption moves to the edge of the table's border box and the table's own box gives up that
 * height. The pair keeps the height the flow already counted. */

#include "bui_shared.h"

void caption_note(const rc_layout *L, rc_state *s, const rc_open_box *cap, double bottom) {
    if (s->box_depth < 2 || cap->box_idx >= L->nbox) return;
    rc_open_box *tbl = &s->box_stack[s->box_depth - 2];
    if (tbl->cap_h > 0.0) return;                 /* a table renders one caption (HTML 4.9.2) */
    tbl->cap_box0 = cap->box_idx;
    tbl->cap_box1 = L->nbox;
    tbl->cap_row0 = cap->col_row0;
    tbl->cap_row1 = L->nrow;
    tbl->cap_h = bottom + cap->margin_bottom - tbl->col_content_top;
}

void caption_place(rc_layout *L, const rc_open_box *tbl) {
    if (!(tbl->cap_h > 0.0) || tbl->box_idx >= L->nbox || tbl->cap_box0 >= L->nbox) return;
    rc_box *bx = &L->boxes[tbl->box_idx];
    const int below = L->boxes[tbl->cap_box0].legend == PV_CAPTION_BOTTOM;
    const double lead = tbl->bt + tbl->pt;
    const double table_h = (bx->h > tbl->cap_h) ? bx->h - tbl->cap_h : 0.0;
    const double cap_dy = below ? table_h - lead : -lead;
    const double rest_dy = below ? -tbl->cap_h : 0.0;
    const double left = tbl->inner_left - bx->x;
    for (size_t r = tbl->col_row0; r < L->nrow; ++r) {
        rc_row *row = &L->rows[r];
        const int in_cap = r >= tbl->cap_row0 && r < tbl->cap_row1;
        row->top += in_cap ? cap_dy : rest_dy;
        if (in_cap && row->align != CSS_ALIGN_CENTER)
            row->x_off += (row->align == CSS_ALIGN_RIGHT) ? bx->w - tbl->inner_w - left : -left;
    }
    for (size_t b = tbl->col_box0; b < L->nbox; ++b)
        L->boxes[b].top += (b >= tbl->cap_box0 && b < tbl->cap_box1) ? cap_dy : rest_dy;
    L->boxes[tbl->cap_box0].x -= left;
    L->boxes[tbl->cap_box0].w += bx->w - tbl->inner_w;
    if (!below) bx->top += tbl->cap_h;
    bx->h = table_h;
}
