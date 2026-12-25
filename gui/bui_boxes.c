/*
 * bui_boxes — the block box stack: opening/closing boxes, used margins, multi-column
 * fragmentation and reconciling the open boxes with a block's box path.
 */

#define _GNU_SOURCE

#include "bui_shared.h"

static double multicol_fragment(rc_layout *L, const rc_open_box *ob, double content_bottom);


int box_line_visible(int style) {
    return style >= CSS_BST_SOLID && style <= CSS_BST_OUTSET;
}
static void col_spend_free_space(rc_layout *L, const rc_open_box *ob, double free_px) {
    size_t idx[RC_COL_FREE_MAX];
    int grow[RC_COL_FREE_MAX], ma[RC_COL_FREE_MAX];
    size_t n = 0;
    for (size_t bi = ob->col_box0; bi < L->nbox; ++bi) {
        rc_box *b = &L->boxes[bi];
        if ((b->col_grow > 0 || b->col_mauto != 0) && n < RC_COL_FREE_MAX) {
            idx[n] = bi;
            grow[n] = b->col_grow;
            ma[n] = ((b->col_mauto & PV_MAUTO_TOP) ? FX_MAUTO_TOP : 0)
                  | ((b->col_mauto & PV_MAUTO_BOTTOM) ? FX_MAUTO_BOTTOM : 0);
            ++n;
        }
        b->col_grow = 0;
        b->col_mauto = 0;
    }
    if (n == 0 || !(free_px > 0.5)) return;
    double before[RC_COL_FREE_MAX], gpx[RC_COL_FREE_MAX], after[RC_COL_FREE_MAX];
    if (fx_col_free_split(free_px, grow, ma, n, before, gpx, after) != FX_OK) return;
    /* Thresholds in ORIGINAL coordinates: a shift applies to what starts at or
     * below the child's top (before) or bottom (grow + after). */
    double t_top[RC_COL_FREE_MAX], t_bot[RC_COL_FREE_MAX];
    for (size_t k = 0; k < n; ++k) {
        t_top[k] = L->boxes[idx[k]].top;
        t_bot[k] = L->boxes[idx[k]].top + L->boxes[idx[k]].h;
    }
    /* What a grown child's own justify-content gives the content INSIDE it. */
    double inner[RC_COL_FREE_MAX];
    for (size_t k = 0; k < n; ++k) {
        int j = L->boxes[idx[k]].col_justify;
        inner[k] = (j == 1) ? gpx[k] / 2.0 : (j == 2) ? gpx[k] : 0.0;
    }
    for (size_t r = ob->col_row0; r < L->nrow; ++r) {
        double top = L->rows[r].top, d = 0.0;
        for (size_t k = 0; k < n; ++k) {
            if (top >= t_top[k]) d += before[k];
            if (top >= t_bot[k]) d += gpx[k] + after[k];
            else if (top >= t_top[k]) d += inner[k];
        }
        L->rows[r].top += d;
    }
    for (size_t bi = ob->col_box0; bi < L->nbox; ++bi) {
        double top = L->boxes[bi].top, d = 0.0;
        for (size_t k = 0; k < n; ++k) {
            if (top >= t_top[k]) d += before[k];
            if (top >= t_bot[k]) d += gpx[k] + after[k];
            else if (top >= t_top[k] && bi != idx[k]) d += inner[k];
        }
        L->boxes[bi].top += d;
    }
    for (size_t k = 0; k < n; ++k) L->boxes[idx[k]].h += gpx[k];
}

/* The bottom margin of the last child, kept inside by a formatting context, border or padding: room
 * under it, or, when negative, a content that ends above it (CSS 2.1 10.6.3, 10.6.7), never above top. */
void spend_last_margin(rc_state *s, double top) {
    if (s->prev_bottom > 0.0) s->cur_top += s->prev_bottom;
    else if (s->prev_bottom < 0.0 && s->cur_top > top)
        s->cur_top = (s->cur_top + s->prev_bottom > top) ? s->cur_top + s->prev_bottom : top;
}

void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th) {
    if (s->box_depth <= 0) return;
    flush_line(L, s, th);
    rc_open_box *ob = &s->box_stack[s->box_depth - 1];
    clamp_lines(L, s, ob->col_row0, ob->col_box0, ob->clamp_lines, ob->inner_left + ob->inner_w);
    /* Multi-column: the content flowed as one tall column, so cut it into the
     * used number of columns BEFORE the box height is finalized -- the box is
     * as tall as its tallest column, not as the whole flow. That height drop is
     * the whole visible effect of the feature. */
    if (ob->col_n > 1) {
        double tallest = multicol_fragment(L, ob, s->cur_top);
        if (tallest > 0.0) s->cur_top = ob->col_content_top + tallest;
    }
    /* The last child's bottom margin escapes this box only if nothing separates the
     * two (CSS 2.1 8.3.1). With a bottom border or padding it CANNOT escape, so it
     * is real space inside the content box and the box is that much taller. It was
     * never added to cur_top -- a margin-bottom is only spent when the next block
     * arrives -- so a padded card ended exactly its last paragraph's margin short,
     * which is every card, panel and hero section on the web. */
    int keeps_mb = ob->bfc || !bf_margins_adjoin(ob->bb, ob->pb);
    if (keeps_mb) spend_last_margin(s, (ob->box_idx < L->nbox ? L->boxes[ob->box_idx].top - ob->rel_dy : 0.0) + ob->bt + ob->pt);
    if (ob->holds_floats && s->float_depth >= s->box_depth) rc_float_clear(s);
    s->cur_top += ob->pb + ob->bb;   /* bottom padding + border close the border box */
    if (ob->box_idx < L->nbox) {
        rc_box *bx = &L->boxes[ob->box_idx];
        /* The flow position of the box, before any position:relative inset moved its rect:
         * its height and the cursor are measured from there. */
        const double flow_top = bx->top - ob->rel_dy;
        double h = s->cur_top - flow_top;
        int capped = 0;                  /* max-height cut it short */
        /* 2026-07-10: author box_h / box_min_h / box_max_h clamp the painted
         * height. box_h wins when set (the box is the declared size); min_h is
         * a floor, max_h a cap. The v1 model is intentionally simple: the box
         * is the larger of content vs min_h, smaller of result vs max_h, and
         * the fixed box_h when set overrides both. */
        /* A declared height/min-height/max-height is a CONTENT height unless the
         * box is border-box (CSS 2.1 10.6.3): the vertical padding and border
         * sit outside it. Reading the declared value straight into the border
         * box made every sized-and-padded box exactly its own padding too
         * short -- and since `height` + `padding` is how every card, banner and
         * hero section is written, that shortfall accumulated down the page. */
        if (bx->box_h > 0 || bx->box_h_set)
            h = bx_border_box_h((double)bx->box_h, ob->border_box,
                                ob->pt, ob->pb, ob->bt, ob->bb) + ob->cap_h;
        /* aspect-ratio sizes an auto-height box from its used width (CSS Sizing 4 5.1):
         * the ratio is of the content box, or of the border box under border-box. A box
         * whose only children are out-of-flow (a media frame holding an absolute
         * <video>) has no content to give it a height, which is exactly when it matters;
         * content taller than the ratio still wins (min-height:auto). */
        if (bx->aspect_num > 0 && bx->aspect_den > 0 && !bx->box_h_set && bx->box_h <= 0) {
            double ah = ob->border_box
                ? bx->w * (double)bx->aspect_den / (double)bx->aspect_num
                : ob->inner_w * (double)bx->aspect_den / (double)bx->aspect_num +
                  ob->pt + ob->pb + ob->bt + ob->bb;
            if (ah > h) h = ah;
        }
        if (bx->box_min_h > 0) {
            double mn = bx_border_box_h((double)bx->box_min_h, ob->border_box,
                                        ob->pt, ob->pb, ob->bt, ob->bb);
            if (h < mn) h = mn;
        }
        if (bx->box_max_h > 0 || bx->box_max_h_zero) {
            double mx = bx_border_box_h((double)bx->box_max_h, ob->border_box,
                                        ob->pt, ob->pb, ob->bt, ob->bb);
            if (h > mx) { h = mx; capped = 1; }
        }
        col_spend_free_space(L, ob, h - (s->cur_top - flow_top));
        double vfree = bx->vcenter ? (h - (s->cur_top - flow_top)) / 2.0 : 0.0;
        if (vfree > 0.0) {
            for (size_t r = ob->col_row0; r < L->nrow; ++r) L->rows[r].top += vfree;
            for (size_t bi = ob->col_box0; bi < L->nbox; ++bi) L->boxes[bi].top += vfree;
        }
        bx->h = h;
        if (bx->legend >= PV_CAPTION_TOP) caption_note(L, s, ob, flow_top + h);
        else if (bx->legend && s->box_depth >= 2) {
            const rc_open_box *fs = &s->box_stack[s->box_depth - 2];
            if (fs->bt > 0.0 && h > fs->bt && fs->box_idx < L->nbox)
                L->boxes[fs->box_idx].legend_dy = (h - fs->bt) / 2.0;
        }
        const int definite = h > 0.0 || (bx->box_h_set && bx->box_h == 0) || bx->box_max_h_zero;   /* 0 is a height */
        if (h > 0.0 && s->cur_top - flow_top < h) s->cur_top = flow_top + h;
        /* A DECLARED height, or a max-height the content passes, ends the box there (CSS 2.1 10.6.3): content that overflows it
         * (visible overflow) spills over what follows instead of pushing the flow down -- the
         * bar of a `height:40px` wrapper whose floats are taller than it. Only the cursor:
         * the rows stay where they were laid. */
        else if (definite && (bx->box_h > 0 || bx->box_h_set || capped) && !ob->clip_content &&
                 ob->col_n <= 1 && ob->defer_mark == L->defer_placed &&
                 s->cur_top - flow_top > h) {
            s->cur_top = flow_top + h;
        }
        /* A height-capped scroll container clips (CSS 2.1 section 10.7 + 11.1.1):
         * the painted height above is already the used (capped) one, but cur_top
         * still stands at the full content height, so the page grew by the
         * scrolled-out part (jkanime's 1200px sidebar flowed ~7000px). The rows
         * past the cap belong to the scrolled-out region at scrollpos 0: drop
         * them like line-clamp does and rewind the cursor to the border-box
         * bottom. With visible overflow (or no cap) nothing changes. Only the
         * flat path: a multicol box already rewrote its rows above. */
        if (definite && ob->clip_content && ob->col_n <= 1 &&
            s->cur_top > flow_top + h) {
            double clip_bottom = flow_top + h;
            if (ob->scrolls) bx->scroll_max = s->cur_top - clip_bottom;
            else drop_rows_past(L, ob->col_row0, ob->col_box0, clip_bottom);
            /* Descendant boxes that straddle the cap keep their full height
             * otherwise (they closed before this box did, LIFO): the canvas
             * sizes to the tallest box, so one 5773px inner box re-extends the
             * page the rows just left. Truncate straddlers to the cap; boxes
             * past it are gone with the rows above. Only shrinks, never grows,
             * so an already-clipped inner scroll container is untouched. */
            for (size_t bi = ob->col_box0; !ob->scrolls && bi < L->nbox; ++bi) {
                double bbot = L->boxes[bi].top + L->boxes[bi].h;
                if (bbot > clip_bottom && L->boxes[bi].top < clip_bottom)
                    L->boxes[bi].h = clip_bottom - L->boxes[bi].top;
            }
            s->cur_top = clip_bottom;
        }
    }
    caption_place(L, ob);
    /* position:relative: the inset moved the box's own rect when it opened; the content
     * it encloses moves with it (CSS 2.1 9.4.3), the flow around it does not. Only the
     * rows and the boxes opened INSIDE are translated -- the cursor stays put. */
    if (ob->rel_dx != 0.0 || ob->rel_dy != 0.0) {
        for (size_t r = ob->col_row0; r < L->nrow; ++r) {
            L->rows[r].x_off += ob->rel_dx;
            L->rows[r].top += ob->rel_dy;
        }
        for (size_t bi = ob->col_box0; bi < L->nbox; ++bi) {
            L->boxes[bi].x += ob->rel_dx;
            L->boxes[bi].top += ob->rel_dy;
        }
    }
    /* Hand this box's own margin-bottom to the next block so the two can collapse
     * (CSS 2.1 8.3.1). Without it a box's bottom margin was simply lost: the box
     * closed, prev_bottom stayed at whatever the last text run left, and the next
     * sibling sat flush against the border box.
     *
     * The LAST child's bottom margin collapses out of this box the same way the
     * first child's top margin did, when nothing separates them (no bottom border,
     * no bottom padding). s->prev_bottom holds exactly that margin at this point --
     * the box's content ends at its last child's border edge, and that child's
     * margin was never added to cur_top -- so the two simply collapse into the one
     * value the next sibling sees. With a bottom border or padding they do not
     * adjoin and only this box's own margin escapes. */
    s->prev_bottom = keeps_mb ? ob->margin_bottom : bf_collapse(ob->margin_bottom, s->prev_bottom);
    /* An empty box of no height: its top and bottom margins adjoin too (CSS 2.1 8.3.1), so the
     * whole set goes to the next block instead of being spent twice. */
    const int empty = !ob->bfc && ob->box_idx < L->nbox && L->boxes[ob->box_idx].h <= 0.0 &&
        L->nrow == ob->col_row0 && L->nbox == ob->empty_box0 &&
        ob->pt + ob->pb + ob->bt + ob->bb <= 0.0 && s->float_depth < s->box_depth;
    if (empty && ob->box_idx == ob->chain_first_box) {
        double pos = (ob->margin_bottom > ob->chain_pos) ? ob->margin_bottom : ob->chain_pos;
        double neg = (ob->margin_bottom < ob->chain_neg) ? ob->margin_bottom : ob->chain_neg;
        s->cur_top -= ob->chain_margin;
        s->prev_bottom = pos + neg;
    }
    if (ob->atom) {                          /* the margin box is what its line holds */
        s->cur_top += s->prev_bottom;
        s->prev_bottom = 0.0;
    }
    s->box_depth--;
    /* One whose top margin already met its parent's: the bottom one joins them, and the parent still
     * has nothing in it for the next block's margin to stop at. */
    if (empty && ob->box_idx > ob->chain_first_box && s->box_depth > 0) {
        rc_open_box *par = &s->box_stack[s->box_depth - 1];
        double left = s->prev_bottom;
        if (ob->chain_pos > par->chain_pos) par->chain_pos = ob->chain_pos;
        if (ob->chain_neg < par->chain_neg) par->chain_neg = ob->chain_neg;
        par->chain_margin = ob->chain_margin;
        par->empty_box0 = L->nbox;
        if (collapse_into_parent(L, s, left)) s->prev_bottom = 0.0;
    }
    s->float_base = ob->float_base;
    if (s->float_depth > s->box_depth) s->float_depth = s->box_depth;
    if (s->hidden_from > s->box_depth) s->hidden_from = 0;
}

/* Closes every open box (innermost first). Used at document end and when a flex/grid
 * container interrupts the box flow (a box broken by a container is not composed). */
void close_all_boxes(rc_layout *L, rc_state *s, const ui_theme *th) {
    while (s->box_depth > 0) close_top_box(L, s, th);
}

/* Content rect (left, width) the current run/box is laid out in: the innermost open
 * box's, or the page content box when no box is open (default flat flow). */
void rc_box_context(const rc_state *s, double content_w,
                           double *ctx_left, double *ctx_w) {
    if (s->box_depth > 0) {
        const rc_open_box *ob = &s->box_stack[s->box_depth - 1];
        *ctx_left = ob->inner_left;
        *ctx_w = ob->inner_w;
    } else {
        *ctx_left = 0.0;
        *ctx_w = content_w;
    }
}

/* The USED vertical margins of a box, in px, resolved the same way a text block's
 * are (block_margins): the author value when declared -- either half of the
 * <length-percentage>, the percentage measured against the containing block WIDTH
 * even on the vertical axis (CSS 2.1 8.3) -- otherwise the user-agent sheet's
 * margin for that element, which is stated in em and so is scaled by the element's
 * OWN computed font-size, not by a constant.
 *
 * cb_w is the containing block's content width. font_px == 0 (an element whose
 * size the style cache could not answer for) falls back to the theme's body size,
 * which is the same number the UA sheet's `1em` means at the document root. */
static double box_ua_margin_em(const pv_box_def *def, int bottom) {
    bx_box uab = bx_block_ua_box(0, 0, (bx_ua_tag)def->ua_tag);
    return bottom ? uab.margin.bottom : uab.margin.top;
}

static double box_margin_top(const ui_theme *th, const pv_box_def *def, double cb_w) {
    if (def->box_mt != PV_LEN_UNSET || def->box_mt_pct != 0)
        return bx_lp_px(def->box_mt, def->box_mt_pct, cb_w);
    double fs = (def->font_px > 0) ? (double)def->font_px : th->body_font;
    return box_ua_margin_em(def, 0) * fs;
}

static double box_margin_bottom(const ui_theme *th, const pv_box_def *def, double cb_w) {
    if (def->box_mb != PV_LEN_UNSET || def->box_mb_pct != 0)
        return bx_lp_px(def->box_mb, def->box_mb_pct, cb_w);
    double fs = (def->font_px > 0) ? (double)def->font_px : th->body_font;
    return box_ua_margin_em(def, 1) * fs;
}

/* The content height of an open box when it does not depend on its content (CSS 2.1 10.5): a fixed
 * one -- declared, or an absolute box's between its insets -- or the one its aspect-ratio gives the
 * width it has. 0 when it is auto. */
static double open_box_definite_h(const rc_layout *L, const rc_open_box *ob) {
    if (ob->box_idx >= L->nbox) return 0.0;
    const rc_box *bx = &L->boxes[ob->box_idx];
    double edges = ob->border_box ? ob->pt + ob->pb + ob->bt + ob->bb : 0.0;
    if (bx->box_h_set) return (double)bx->box_h - edges;
    if (bx->aspect_num <= 0 || bx->aspect_den <= 0 || bx->box_h > 0) return 0.0;
    return (ob->border_box ? bx->w : ob->inner_w) * (double)bx->aspect_den / (double)bx->aspect_num
           - edges;
}

/* The top margin `mt` of a block meets the box it is the first thing in (CSS 2.1 8.3.1): with no
 * border or padding between them, and no formatting context of the box's own, the two are one
 * margin ABOVE the box, so the box and the ancestors it collapsed through slide down by what the
 * new one adds. Returns 1 when it did, and the child then starts at the box's content edge. */
int collapse_into_parent(rc_layout *L, rc_state *s, double mt) {
    if (s->box_depth <= 0 || s->line_open) return 0;
    rc_open_box *par = &s->box_stack[s->box_depth - 1];
    /* "Still the first child": nothing at all has been placed inside the parent since it opened.
     * Deeper ancestors need no separate test -- the parent's own chain_first_box already points at
     * the outermost box it collapsed through, so shifting [chain_first_box, nbox) moves them all. */
    if (L->nrow != par->col_row0 || L->nbox != par->empty_box0 || par->bfc
        || !bf_margins_adjoin(par->bt, par->pt)) return 0;
    /* max(0,positives) + min(0,negatives) over the whole set, so both ends are kept. */
    if (mt > par->chain_pos) par->chain_pos = mt;
    if (mt < par->chain_neg) par->chain_neg = mt;
    double combined = par->chain_pos + par->chain_neg;
    double extra = combined - par->chain_margin;
    for (size_t ci = par->chain_first_box; ci < L->nbox; ++ci) L->boxes[ci].top += extra;
    s->cur_top += extra;
    par->chain_margin = combined;
    return 1;
}

/* Opens a block box (block_id, decoration from def) INSIDE the content rect
 * [ctx_left, ctx_left+ctx_w): flushes the line, applies the gap before the box,
 * records the border-box rect, reserves the top border+padding, and pushes the box's
 * own content rect onto the stack so its children (text or nested boxes) place inside
 * it. At top level (ctx_left 0, ctx_w content_w) this reproduces the Step B/C single-
 * box geometry exactly, so single boxes and the default path stay byte-identical. */
static void open_box(rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc,
                     int block_id, const pv_box_def *def,
                     double ctx_left, double ctx_w,
                     double shrink_w, double grown_w, int align) {
    flush_line(L, s, th);
    /* The space before this box is its OWN margin-top collapsed with whatever the
     * previous block left behind (CSS 2.1 8.3.1) -- read from the element's cascade,
     * never a theme constant. The old code used th->paragraph_gap as a floor here,
     * which gave a <div> the vertical rhythm of a <p> and, worse, gated the whole
     * thing on "a text row has been emitted": a page whose content is decorated
     * boxes (a spacer, a separator, an icon tile, an empty card) never emits one, so
     * no box on it ever got a margin at all. */
    double my_mt = box_margin_top(th, def, ctx_w);
    /* PARENT-CHILD collapsing (CSS 2.1 8.3.1, second half): when this box is the
     * FIRST in-flow thing inside its parent and nothing separates the two margins
     * (the parent has no top border and no top padding), the two margins are one.
     * The space then belongs ABOVE the parent, not inside it -- so the parent (and
     * every ancestor it in turn collapsed through) slides down and this box sits
     * flush against it. Adding the margin inside instead is what made every
     * undecorated wrapper exactly its first child's margin too tall, on every level
     * of every page. */
    if (def->clear != 0 && !(s->col_founder_set && block_id == s->col_founder_box))
        (void)rc_float_clear_side(s, def->clear, bf_collapse(s->prev_bottom, my_mt));
    double chain_margin = 0.0, chain_pos = 0.0, chain_neg = 0.0;
    size_t chain_first = L->nbox;   /* the index rc_add_box will give this box */
    int collapsed_out = 0;
    const int atom = def->display == CSS_DISP_INLINE_BLOCK;   /* alone on its line: its margins meet no other */
    if (!atom && collapse_into_parent(L, s, my_mt)) {
        const rc_open_box *par = &s->box_stack[s->box_depth - 1];
        chain_margin = par->chain_margin;
        chain_pos = par->chain_pos;
        chain_neg = par->chain_neg;
        chain_first = par->chain_first_box;
        collapsed_out = 1;
    }
    if (!collapsed_out) {
        /* An adjacent-sibling margin: collapsed with whatever the previous block
         * left behind, and read from the element's cascade rather than a theme
         * constant. The old code used th->paragraph_gap as a floor here, which gave
         * a <div> the vertical rhythm of a <p> and, worse, gated the whole thing on
         * "a text row has been emitted" -- so on a page whose content is decorated
         * boxes (a spacer, a separator, an icon tile, an empty card) no box ever got
         * a margin at all. */
        /* The first box of the page keeps its margin too: the root is a block
         * formatting context and nothing collapses with the canvas (CSS 2.1
         * 8.3.1), so `body{margin:8px}` puts the page 8px down, as in Firefox. */
        int in_column = s->box_depth > 0 && s->box_stack[s->box_depth - 1].holds_floats == 3;
        double gap = (in_column || atom) ? s->prev_bottom + my_mt : bf_collapse(s->prev_bottom, my_mt);
        s->cur_top += gap;
        chain_margin = gap;
        chain_pos = (s->prev_bottom > my_mt) ? s->prev_bottom : my_mt;
        chain_neg = (s->prev_bottom < my_mt) ? s->prev_bottom : my_mt;
        if (chain_pos < 0.0) chain_pos = 0.0;
        if (chain_neg > 0.0) chain_neg = 0.0;
    }
    /* The gap is spent. A run inside this box must not re-apply the same element's
     * margin: page_view already zeroes the run's copy when the box owns it, and any
     * gap accumulated for an enclosing block was consumed by the outermost box. */
    s->pending_gap = 0;
    s->prev_bottom = 0;

    double bl = box_edge_px(def->bord_lw), br = box_edge_px(def->bord_rw);
    double bt = box_edge_px(def->bord_tw), bb = box_edge_px(def->bord_bw);

    double avail_w = ctx_w;
    if (avail_w < 1.0) avail_w = 1.0;
    /* ctx_w IS this box's containing block content width, so it is the basis
     * every percentage edge resolves against -- vertical padding included
     * (CSS 2.1 8.4). */
    double pl = box_pad_px(def->pad_l, def->pad_l_pct, avail_w);
    double pr = box_pad_px(def->pad_r, def->pad_r_pct, avail_w);
    double pt = box_pad_px(def->pad_t, def->pad_t_pct, avail_w);
    double pb = box_pad_px(def->pad_b, def->pad_b_pct, avail_w);
    /* hp.content_w below is the border-inclusive span (inner_w takes the borders
     * back out), so a declared width converts to THAT span per box-sizing:
     * content-box W + borders, border-box W - padding (bx_border_span). */
    int founder = (s->col_founder_set && block_id == s->col_founder_box) ||
                  (s->col_outer_set && block_id == s->col_outer_box);
    double wcap = founder ? avail_w - pl - pr
                : bx_border_span(def_width_cap(def, avail_w),
                                 def->box_sizing == CSS_BOXS_BORDER, pl, pr, bl, br);
    /* An inline-level box with `width:auto` SHRINK-WRAPS to its content instead of
     * filling the line (CSS 2.2 §10.3.9): shrink_w is that measured content width,
     * passed in by the caller. Without it a centred `display:inline-block` button
     * painted as a full-page-width bar. */
    /* A max-width alone does not size the box: it is the CEILING of the shrink-to-fit
     * width (CSS 2.1 10.4). Taking it as the width made an icon button with
     * `max-width:28em` 448px wide. */
    int only_max_w = !founder && wcap > 0.0 &&
                     bx_width_cap(def->box_w, def->box_w_pct, avail_w) <= 0.0;
    if (shrink_w > 0.0 && (wcap <= 0.0 || only_max_w)) {
        double ceiling = only_max_w ? wcap : 0.0;
        /* shrink_w is the CONTENT width; the span carries the borders too. */
        wcap = shrink_w + bl + br;
        double room = avail_w - pl - pr;
        if (wcap > room) wcap = room;
        if (ceiling > 0.0 && wcap > ceiling) wcap = ceiling;
        if (wcap < 1.0) wcap = 1.0;
    }
    /* A declared width overflows its containing block rather than being squeezed
     * into it (CSS 2.1 10.3.3; bx_place_ex). Only `width`, never max-width, and
     * never the shrink-to-fit measurement above. */
    int decl_w = !founder &&
                 (shrink_w <= 0.0 || def_declared_width(def, avail_w) > 0.0) &&
                 bx_width_cap(def->box_w, def->box_w_pct, avail_w) > 0.0;
    /* min-width floors the used width before the content is placed (CSS 2.1 10.4): enlarging only
     * the painted box left its rows laid out, and clipped, at the narrow width. It wins over the
     * containing block too, so it overflows like a declared width. */
    double min_w = box_min_width(def, avail_w);
    if (!founder && min_w > 0.0) {
        double least = bx_border_span(min_w, def->box_sizing == CSS_BOXS_BORDER,
                                      pl, pr, bl, br);
        double used = (wcap > 0.0) ? wcap : avail_w - bx_lp_px(def->box_l, def->box_l_pct, avail_w)
                                                    - bx_lp_px(def->box_r, def->box_r_pct, avail_w);
        if (used < least) { wcap = least; decl_w = 1; }
    }
    if (!founder && grown_w > 0.0) { wcap = grown_w + bl + br; decl_w = 1; }
    /* The founder's margins were already spent placing its column: its insets
     * (packed as padding + margin) keep only the padding. */
    bx_hplace hp = bx_place_ex(founder ? pl : bx_lp_px(def->box_l, def->box_l_pct, avail_w),
                               founder ? pr : bx_lp_px(def->box_r, def->box_r_pct, avail_w),
                               wcap, founder ? 0 : def->box_center, avail_w, decl_w);
    /* A shrink-wrapped box with no author margin is placed by the parent's
     * text-align, exactly like the inline box it is. page_view packs the box's
     * horizontal inset as padding + margin, so the author margin is what is left
     * once the padding is taken back out (same unpacking as item_sides_of). */
    double auth_ml = bx_lp_px(def->box_l, def->box_l_pct, avail_w) - pl;
    double auth_mr = bx_lp_px(def->box_r, def->box_r_pct, avail_w) - pr;
    if (shrink_w > 0.0 && !def->box_center && auth_ml <= 0.0 && auth_mr <= 0.0
        && (align == CSS_ALIGN_CENTER || align == CSS_ALIGN_RIGHT)) {
        double slack = avail_w - (hp.content_w + pl + pr + bl + br);
        if (slack > 0.0) hp.x_off += (align == CSS_ALIGN_CENTER) ? slack / 2.0 : slack;
    }
    /* A box that is a formatting context of its own does not overlap the floats beside it (CSS 2.1
     * 9.5): it narrows to the room they leave, or goes down when its width does not fit there. */
    if (def->holds_floats >= 2 && !founder && s->nfloats > s->float_base &&
        def->position != BT_POS_ABSOLUTE && def->position != BT_POS_FIXED) {
        double left = ctx_left + hp.x_off - pl, wide = hp.content_w + pl + pr;
        for (int guard = 0; guard <= RC_FLOAT_MAX; ++guard) {
            double fl, fr;
            rc_float_band(s, s->cur_top, RC_FLOAT_STRUT, ctx_left, ctx_w, &fl, &fr);
            double x0 = (ctx_left + fl > left) ? ctx_left + fl : left;
            double x1 = (fr > 0.0 && ctx_left + ctx_w - fr < left + wide) ? ctx_left + ctx_w - fr : left + wide;
            double need = (decl_w || shrink_w > 0.0) ? wide : pl + pr + RC_FLOAT_FIT_MIN;
            if ((fl <= 0.0 && fr <= 0.0) || (fr > 0.0 ? x1 : ctx_left + ctx_w) - x0 >= need - 0.01) {
                hp.x_off += x0 - left;
                if (!decl_w && shrink_w <= 0.0) hp.content_w = x1 - x0 - pl - pr;
                break;
            }
            double next = rc_float_next(s, s->cur_top);
            if (next <= s->cur_top) break;
            s->cur_top = next;
        }
    }
    double box_left = ctx_left + hp.x_off - pl;
    double box_width = hp.content_w + pl + pr;

    /* visibility:hidden on this box or an inherited hidden ancestor: geometry
     * (x/top/w, and h once close_top_box finalizes it) is still resolved so layout
     * space is reserved; only decoration/content painting is skipped. */
    double rel_dx = 0.0, rel_dy = 0.0;   /* position:relative offset taken by the box rect */
    int inherited_hidden = (s->hidden_from != 0);
    int this_hidden = (def->visibility == CSS_VIS_HIDDEN || def->visibility == CSS_VIS_COLLAPSE);

    rc_box *bx = rc_add_box(L);
    size_t idx = (bx != NULL) ? (L->nbox - 1) : (size_t)-1;
    if (bx != NULL) {
        bx->x = box_left; bx->top = s->cur_top; bx->w = box_width; bx->h = 0.0;
        bx->block_id = block_id;
        /* 2026-07-10 author vertical dimensions + aspect-ratio (in the shared
         * decoration copy below). box_min_w enlarges box_width when the layout was
         * smaller; box_h sets a fixed height (the content still flows; the painted
         * box keeps the larger of content vs box_h). aspect-ratio is honoured below. */
        rc_box_copy_decoration(bx, def);
        /* `height:%` the style pass could not resolve: the parent's height is known only here. */
        if (def->box_h_pct != 0 && def->box_h <= 0 && !def->box_h_set &&
            def->position != BT_POS_ABSOLUTE && s->box_depth > 0) {
            double ph = open_box_definite_h(L, &s->box_stack[s->box_depth - 1]);
            if (ph > 0.0) {
                bx->box_h = (int)(ph * (double)def->box_h_pct / 1000.0 + 0.5);
                bx->box_h_set = 1;
            }
        }
        bx->hidden = bt_box_hidden(doc->boxes, rd_box_count(doc), (size_t)block_id);
        if (def->box_min_w > 0 && box_width < min_w) {
            box_width = min_w;
            bx->w = box_width;
        }
        if (bx->aspect_num > 0 && bx->aspect_den > 0) {
            /* aspect-ratio (num/den x1000) sizes the height from width or vice
             * versa. With a fixed width, the height is width * den / num. */
            if (box_width > 0.0) {
                double h = box_width * (double)bx->aspect_den / (double)bx->aspect_num;
                if (!bx->box_h_set && h > bx->h) bx->h = h;
            }
        }

        /* Stage 2: position:relative (sticky moves later, sticky_apply) offsets
         * the box's own rect by its insets. Siblings are unaffected — the box's
         * own rows (and child boxes) move with it. Inset UNSET/AUTO → 0 offset
         * on that axis (the box anchors at its in-flow position). */
        if (def->position == BT_POS_RELATIVE) {
            double cb_h = 0.0;                       /* containing block height, 0 = indefinite */
            if (s->box_depth > 0) {
                cb_h = open_box_definite_h(L, &s->box_stack[s->box_depth - 1]);
            } else if (def->parent_id >= 0) {    /* the first box of an item: its parent was opened outside */
                const pv_box_def *pd = rd_box_at(doc, (size_t)def->parent_id);
                if (pd != NULL && pd->box_h_set && pd->box_h > 0)
                    cb_h = (double)pd->box_h - ((pd->box_sizing == CSS_BOXS_BORDER)
                         ? box_pad_px(pd->pad_t, pd->pad_t_pct, 0.0) + box_pad_px(pd->pad_b, pd->pad_b_pct, 0.0)
                           + box_edge_px(pd->bord_tw) + box_edge_px(pd->bord_bw) : 0.0);
            }
            /* R8: right pushes ← (negative x) and bottom pushes ↑ (negative top),
             * same semantics as box_tree.c R8. left beats right, top beats bottom. */
            rel_dx = bx_rel_shift(def->inset_left, def->inset_left_pct, def->inset_right, def->inset_right_pct, ctx_w);
            rel_dy = bx_rel_shift(def->inset_top, def->inset_top_pct, def->inset_bottom, def->inset_bottom_pct, cb_h);
            bx->x += rel_dx;
            bx->top += rel_dy;
        }
    }
    s->cur_top += bt + pt;       /* inner content starts below the top border + padding */
    if (s->box_depth < RC_BOX_STACK_MAX) {
        rc_open_box *ob = &s->box_stack[s->box_depth++];
        memset(ob, 0, sizeof *ob);
        ob->block_id = block_id;
        ob->box_idx = idx;
        ob->bl = bl; ob->br = br; ob->pb = pb; ob->bb = bb;
        ob->pt = pt; ob->bt = bt;
        ob->border_box = (def->box_sizing == CSS_BOXS_BORDER);
        ob->inner_left = ctx_left + hp.x_off + bl;
        ob->inner_w = hp.content_w - bl - br;
        if (ob->inner_w < 1.0) ob->inner_w = 1.0;
        /* Multi-column: the content flows at ONE column's width; close_top_box
         * then slices the rows it produced into the columns. Doing it this way
         * round -- lay out once narrow, fragment after -- is what lets the
         * existing flow code stay untouched, and it is also how column-fill:
         * balance is defined (the content is a single flow, cut into equal
         * pieces). The used gap is `column-gap`, whose initial value is 1em
         * (CSS Box Alignment 8.1), which is the theme's font size here. */
        ob->col_n = 1;
        ob->col_w = ob->inner_w;
        ob->col_gap = 0.0;
        ob->rel_dx = rel_dx;
        ob->rel_dy = rel_dy;
        ob->defer_mark = L->defer_placed;
        ob->col_row0 = L->nrow;
        ob->col_box0 = ob->empty_box0 = L->nbox;
        ob->col_content_top = s->cur_top;
        ob->clip_content = bx_content_clipped(def->overflow_x, def->overflow_y);
        ob->scrolls = iscroll_container(def);
        int region_root = doc->oof_view_root == block_id + 1;
        ob->holds_floats = (region_root && def->holds_floats == 0) ? 2 : def->holds_floats;
        ob->cap_h = 0.0;
        ob->float_base = s->float_base;
        if (ob->holds_floats >= 2) s->float_base = s->nfloats;
        /* A generated `display:table` (the clearfix ::before) keeps the margins around it apart. */
        ob->bfc = founder || def->holds_floats >= 2 || region_root || def->display == CSS_DISP_TABLE || atom;
        ob->atom = atom;
        ob->clamp_lines = (def->line_clamp > 0) ? def->line_clamp : 0;
        /* Resolved here because ctx_w -- the containing block width the percentage
         * half measures against -- is only in hand at open time. */
        ob->margin_bottom = box_margin_bottom(th, def, ctx_w);
        ob->chain_margin = chain_margin;
        ob->chain_pos = chain_pos;
        ob->chain_neg = chain_neg;
        ob->chain_first_box = chain_first;
        if (def->col_count > 0 || def->col_width > 0) {
            double cgap = (def->col_gap >= 0) ? (double)def->col_gap : th->body_font;
            int cn = 1;
            double cw = ob->inner_w;
            if (fx_multicol_used(ob->inner_w, def->col_count, (double)def->col_width,
                                 cgap, &cn, &cw) == FX_OK && cn > 1) {
                ob->col_n = cn;
                ob->col_w = cw;
                ob->col_gap = cgap;
                ob->inner_w = cw;
            }
        }
        if (!inherited_hidden && this_hidden) s->hidden_from = s->box_depth;
    }
}

/* Fragments a multi-column box's content: the rows in [row0, nrow) were flowed
 * one under the other at a single column's width, so they are redistributed over
 * ob->col_n columns of that width and the box shrinks to the tallest column.
 *
 * A row is never split. The smallest fragmentation unit this engine has is the
 * line box, which is exactly what CSS Fragmentation calls a class A break point,
 * so this is a restriction of the model, not an approximation of the rule.
 *
 * Returns the height of the tallest column (0 when there is nothing to fragment). */
static double multicol_fragment(rc_layout *L, const rc_open_box *ob, double content_bottom) {
    if (ob->col_n <= 1 || L->nrow <= ob->col_row0) return 0.0;
    size_t n = L->nrow - ob->col_row0;
    if (n > FX_MAX_ITEMS) return 0.0;

    /* A row's extent is the distance to the next row's top, not its own height:
     * that is what carries the margins between blocks into the balance. */
    double heights[FX_MAX_ITEMS];
    for (size_t i = 0; i < n; ++i) {
        const rc_row *r = &L->rows[ob->col_row0 + i];
        double next = (i + 1 < n) ? L->rows[ob->col_row0 + i + 1].top : content_bottom;
        double h = next - r->top;
        heights[i] = (h > 0.0) ? h : ((r->height > 0.0) ? r->height : 0.0);
    }

    int col[FX_MAX_ITEMS];
    double colh[FX_MAX_COLUMNS];
    if (fx_multicol_balance(heights, n, ob->col_n, col, colh) != FX_OK) return 0.0;

    /* Where each column's content starts in the ORIGINAL single flow, so a row
     * can be lifted by exactly that much. */
    double col_origin[FX_MAX_COLUMNS];
    int seen[FX_MAX_COLUMNS];
    for (int c = 0; c < ob->col_n; ++c) { col_origin[c] = ob->col_content_top; seen[c] = 0; }
    for (size_t i = 0; i < n; ++i) {
        int c = col[i];
        if (c >= 0 && c < ob->col_n && !seen[c]) {
            col_origin[c] = L->rows[ob->col_row0 + i].top;
            seen[c] = 1;
        }
    }

    /* Which column a nested BOX belongs to is decided by where its top falls in the
     * ORIGINAL single flow, so the row tops have to be read before they are moved.
     * Snapshot them: the box pass used to run after the row pass and compare a
     * pre-shift box top against post-shift row tops, which put boxes in the wrong
     * column (and, for the last column, far below the content -- the PNG canvas is
     * sized by the lowest box, so the page grew by the whole length of the flow). */
    double orig_top[FX_MAX_ITEMS];
    for (size_t i = 0; i < n; ++i) orig_top[i] = L->rows[ob->col_row0 + i].top;

    double step = ob->col_w + ob->col_gap;

    /* Boxes nested inside the multi-column content ride with the column their top
     * falls in, so a child with a border or a background does not stay behind at
     * the original single-flow position. */
    for (size_t bi = ob->col_box0; bi < L->nbox; ++bi) {
        rc_box *bx = &L->boxes[bi];
        int c = 0;
        for (size_t i = 0; i < n; ++i) {
            if (orig_top[i] > bx->top) break;
            c = col[i];
        }
        if (c < 0 || c >= ob->col_n) continue;
        bx->top -= (col_origin[c] - ob->col_content_top);
        bx->x += step * (double)c;
        if (bx->w > ob->col_w) bx->w = ob->col_w;
        /* A box that enclosed the WHOLE flow (the <ol> inside a columnised
         * reference list is the everyday case) was measured before the flow was
         * cut into columns, so it kept the full single-column height -- and then
         * painted its border and background that far down the page, past the end
         * of the content, with the export canvas sized to it. v1 cannot fragment a
         * box across columns, so the honest degrade is to end it where its column
         * ends. */
        double col_bottom = ob->col_content_top + colh[c];
        if (bx->top + bx->h > col_bottom) {
            bx->h = col_bottom - bx->top;
            if (bx->h < 0.0) bx->h = 0.0;
        }
    }

    for (size_t i = 0; i < n; ++i) {
        int c = col[i];
        if (c < 0 || c >= ob->col_n) continue;
        rc_row *r = &L->rows[ob->col_row0 + i];
        r->top -= (col_origin[c] - ob->col_content_top);
        r->x_off += step * (double)c;
        /* The row's line box is now the COLUMN, not the container: without this
         * a centred or right-aligned row would align against the full container
         * width and drift out of its own column. */
        if (!(r->bg_w > 0.0)) r->bg_w = ob->col_w;
    }

    double tallest = 0.0;
    for (int c = 0; c < ob->col_n; ++c) if (colh[c] > tallest) tallest = colh[c];
    return tallest;
}

/* Reconciles the open-box stack so it equals block b's box path (root..b->block_id),
 * derived from the box-def parent_id chain. Closes any open box not on the path
 * (innermost first), then opens any path box not yet open (outermost first), nesting
 * each inside its parent's content rect. Bounded by RC_BOX_STACK_MAX. */
/* True iff box `want` is on the box path of block_id (self or ancestor). */
int box_path_has(const rd_doc *doc, int block_id, int want) {
    int guard = 0;
    for (int id = block_id; id >= 0 && guard < RC_BOX_STACK_MAX; ++guard) {
        if (id == want) return 1;
        const pv_box_def *d = rd_box_at(doc, (size_t)id);
        id = (d != NULL) ? d->parent_id : -1;
    }
    return 0;
}

/* The deepest box on block_id's path that is ALREADY OPEN in the enclosing layout
 * state `outer` (-1 when none). A nested flow (a flex item, a float column) runs on
 * a fresh state, and every box the enclosing flow has open is its context, never
 * something to open again inside it -- re-opening `body{min-height:100vh}` inside
 * each card made 1080px columns (huggingface, github). */
int deepest_open_on_path(const rc_state *outer, const rd_doc *doc, int block_id) {
    int guard = 0;
    for (int id = block_id; id >= 0 && guard < RC_BOX_STACK_MAX; ++guard) {
        for (int k = outer->box_depth - 1; k >= 0; --k)
            if (outer->box_stack[k].block_id == id) return id;
        const pv_box_def *d = rd_box_at(doc, (size_t)id);
        id = (d != NULL) ? d->parent_id : -1;
    }
    return -1;
}

/* True for a float nested in the column being laid out when that column's founder pulled itself
 * beside its siblings with a negative margin (a -320px rail), already spent placing the column. */
int float_in_pulled_column(const rd_block *bk, int founder_key) {
    return founder_key >= 0 && bk->float_oid == founder_key && bk->float_id != founder_key &&
           bk->float_obox >= 0 && (bk->float_oml < 0 || bk->float_oml_pct < 0 ||
                                   bk->float_omr < 0 || bk->float_omr_pct < 0);
}

/* The cut for a NESTED float's column inside a multi-float band: the outermost founder's
 * box (and everything above it) is the context the band already placed this column in, so
 * it is not reopened inside the column at the column's own width -- `.nav-user{float:right;
 * width:30%}` holding `ul{float:right;width:50%}` opened the 30% box again inside the 50%
 * column and laid the list out 44px wide. The caller's stop wins when it is deeper. */
int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop) {
    int cut = -1;
    /* ...the column's own founder included when this run is a float NESTED in it: the column was
     * placed by that founder, whose margins (a rail's -320px) would be spent a second time. */
    int in_pulled = float_in_pulled_column(bk, founder_key);
    if (bk->float_oid >= 0 && bk->float_obox >= 0 && (bk->float_oid != founder_key || in_pulled)) {
        cut = bk->float_obox;
        /* Deferred by that founder: its box is not open yet; it opens here, filling the column. */
        if (in_pulled && (size_t)bk->float_obox < rd_box_count(doc)) {
            const pv_box_def *od = rd_box_at(doc, (size_t)bk->float_obox);
            cut = (od != NULL && od->parent_id >= 0) ? od->parent_id : cut;
        }
    } else if (founder_key >= 0 && bk->float_oid < 0 && bk->float_id == founder_key &&
               bk->float_box >= 0 && (size_t)bk->float_box < rd_box_count(doc)) {
        /* The column's OWN founder: its box opens in the column (it fills it) but the wrapper
         * chain above it is the page's, already placed -- reopening it inside the column laid
         * every panel of Slashdot's rail 13px (the body padding) too far right. */
        const pv_box_def *fd = rd_box_at(doc, (size_t)bk->float_box);
        cut = (fd != NULL) ? fd->parent_id : -1;
    }
    if (cut < 0) return base_stop;
    if (base_stop >= 0 && base_stop != cut && box_path_has(doc, base_stop, cut)) return base_stop;
    return cut;
}

/* The cut for a nested flow's reconcile: the caller's stop box, or -- when the
 * enclosing state already holds a DEEPER box of this run's path -- that one. */
int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at) {
    int open = deepest_open_on_path(outer, doc, block_id);
    if (open < 0) return stop_at;
    if (stop_at < 0 || (open != stop_at && box_path_has(doc, open, stop_at))) return open;
    return stop_at;
}

/* The used width of an auto-width table whose own box is `box`: its solved columns, the
 * spacing between them and the border-spacing at both edges (CSS 2.1 17.5.2.2 / 17.6.1),
 * rounded per column exactly as layout_table rounds its tracks. 0.0 when `box` is not the
 * box of a table container. A table's box is shrink-to-fit, never the line's width. */
static double table_box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
                                     rc_layout *L, const rd_doc *doc, int box,
                                     const pv_box_def *d, double avail) {
    if (d == NULL || d->node_id == DOM_NODE_NONE || avail <= 0.0) return 0.0;
    size_t nc = rd_cont_count(doc);
    for (size_t c = 0; c < nc; ++c) {
        const pv_cont_def *cd = rd_cont_at(doc, c);
        if (cd == NULL || !cd->is_table || cd->node_id != d->node_id) continue;
        size_t ncols = (cd->cols > 0) ? (size_t)cd->cols : 1;
        if (ncols > TL_MAX_COLS) ncols = TL_MAX_COLS;
        double gap = (cd->gap > 0) ? (double)cd->gap : 0.0;
        double inner = avail - 2.0 * gap;
        if (inner < 1.0) return 0.0;
        double colw[TL_MAX_COLS];
        for (size_t t = 0; t < TL_MAX_COLS; ++t) colw[t] = 0.0;
        (void)table_solve(cr, w, th, doc, 0, rd_count(doc), (int)c,
                          (cd->box_id >= 0) ? cd->box_id : box, inner, -1.0, colw,
                          NULL, NULL, 0);
        rc_table_ctx ctx;
        memset(&ctx, 0, sizeof ctx);
        ctx.cid = (int)c;
        ctx.ncols = ncols;
        double sum = gap * (double)(ncols - 1);
        for (size_t t = 0; t < ncols; ++t) {
            double px = ceil(colw[t] - 0.001);
            if (px < 1.0) px = 1.0;
            if (px > (double)FC_TABLE_TRACK_MAX_PX) px = (double)FC_TABLE_TRACK_MAX_PX;
            ctx.track[t] = (int)px;
            sum += px;
        }
        /* The same tracks are the answer for the box this width produces: layout_table
         * finds them in the pass cache instead of measuring every cell a second time. */
        if (L != NULL) {
            unsigned slot = L->tbl_solved_next++ % RC_TABLE_SOLVED_N;
            L->tbl_solved[slot].ctx = ctx;
            L->tbl_solved[slot].w = sum;
            L->tbl_solved[slot].sized = 0;
            L->tbl_ok[slot] = 1;
        }
        return sum + 2.0 * gap;
    }
    return 0.0;
}

/* Max-content width (px) of the box `box_id` opening at run `start`: the widest
 * line produced by the maximal run of blocks that box encloses, measured through
 * the real flow so it cannot drift from the width the content lays out at. Returns
 * 0.0 when the box encloses no measurable run. Only meaningful for a shrink-wrapped
 * (inline-level) box; block boxes fill their containing block and never call it. */
/* Whether run box `id` sits inside an out-of-flow (absolute/fixed) box below `box_id`: such
 * content sizes its own box, never the shrink-to-fit width of box_id (CSS 2.1 10.3.7). */
static int run_out_of_flow_below(const rd_doc *doc, int id, int box_id) {
    size_t nbox = rd_box_count(doc);
    for (size_t steps = 0; id >= 0 && id != box_id && (size_t)id < nbox && steps <= nbox; ++steps) {
        const pv_box_def *d = rd_box_at(doc, (size_t)id);
        if (d->position == CSS_POS_ABSOLUTE || d->position == CSS_POS_FIXED) return 1;
        id = d->parent_id;
    }
    return 0;
}

/* The outermost block-level flex/grid container run bk belongs to whose box lies strictly inside
 * box_id, or -1: such a container is sized by its items (nested_cont_basis), never by its runs
 * strung into one line, which drops icons, gaps and the margins of every item. */
static int outer_cont_below(const rd_doc *doc, const rd_block *bk, int box_id) {
    int top = -1;
    size_t nc = rd_cont_count(doc), nbox = rd_box_count(doc);
    if (run_out_of_flow_below(doc, bk->block_id, box_id)) return -1;
    for (int c = bk->cont_id, n = 0; c >= 0 && (size_t)c < nc && n <= PV_CONT_DEPTH; ++n) {
        const pv_cont_def *cd = rd_cont_at(doc, (size_t)c);
        if (cd == NULL || cd->box_id == box_id) break;
        int id = cd->box_id;
        for (size_t steps = 0; id >= 0 && id != box_id && (size_t)id < nbox && steps <= nbox; ++steps)
            id = rd_box_at(doc, (size_t)id)->parent_id;
        if (cd->box_id >= 0 && id != box_id) break;
        if (cd->box_id >= 0 && cd->box_own && !cd->anon_row && !cd->is_table) top = c;
        c = cd->parent_id;
    }
    return top;
}

/* The max-content width of runs [start, j) of box_id flowed as text (measure_inner_w); 0 when every run sits under a box with a declared width. */
static double shrink_text_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
                            const rd_doc *doc, size_t start, size_t j, int box_id) {
    size_t nbox = rd_box_count(doc);
    /* Text wraps inside a descendant with a declared width, so it can never make this box wider
     * than that descendant (Sizing 3 5.1): when every run sits under such a box, the text measure
     * does not count (a `width:300px` panel inside an absolute shrink-to-fit box measured its
     * unwrapped title, 26 px too wide). */
    int all_sized = 1;
    for (size_t k = start; k < j; ++k) {
        int id = rd_at(doc, k)->block_id, sized = 0;
        if (run_out_of_flow_below(doc, id, box_id)) continue;
        for (size_t steps = 0; id >= 0 && id != box_id && (size_t)id < nbox && steps <= nbox; ++steps) {
            const pv_box_def *d = rd_box_at(doc, (size_t)id);
            if (d->box_w > 0) sized = 1;
            id = d->parent_id;
        }
        if (!sized) all_sized = 0;
    }
    return all_sized ? 0.0 : measure_inner_w(cr, w, th, doc, start, j, FLEX_MEASURE_W, box_id);
}

double box_shrink_width(cairo_t *cr, const browser_window *w,
                               const ui_theme *th, const rd_doc *doc,
                               size_t start, int box_id) {
    size_t j = start;
    while (j < rd_count(doc) && box_path_has(doc, rd_at(doc, j)->block_id, box_id)) ++j;
    if (j <= start) return 0.0;
    /* A grid container is as wide as its columns and a flex one as its items side by side, plus
     * the gaps (CSS Sizing 3 5.1), which is what nested_cont_basis measures: the text measure below strings
     * the runs into one line and drops every gap (an icon+label button came out one
     * gap too narrow). */
    for (size_t c = 0; c < rd_cont_count(doc); ++c) {
        const pv_cont_def *cd = rd_cont_at(doc, c);
        if (cd == NULL || cd->box_id != box_id || !cd->box_own || cd->anon_row || cd->is_table ||
            (cd->display != BX_DISPLAY_FLEX && cd->display != BX_DISPLAY_GRID))
            continue;
        double nb = nested_cont_basis(cr, w, th, doc, start, j, (int)c, 0.0, 0, 1);
        if (nb > 0.0) return nb;
        break;
    }
    double tw = 0.0;
    for (size_t k = start; k < j; ) {
        int sc = outer_cont_below(doc, rd_at(doc, k), box_id);
        size_t e = k + 1;
        while (e < j && outer_cont_below(doc, rd_at(doc, e), box_id) == sc) ++e;
        double v = (sc >= 0)
            ? nested_wrap_outer(doc, sc, box_id, box_id,
                                nested_cont_basis(cr, w, th, doc, k, e, sc, 0.0, 0, 1))
            : shrink_text_w(cr, w, th, doc, k, e, box_id);
        if (v > tw) tw = v;
        k = e;
    }
    /* Boxes contribute too (CSS Sizing 3 5.1): a descendant with a declared px
     * width adds that width plus the horizontal padding/border/margin of every box
     * between it and this one. Without it a max-content wrapper around a sized
     * tile measured 0 and filled the page. */
    double bw = 0.0;
    size_t nbox = rd_box_count(doc);
    for (size_t k = start; k < j; ++k) {
        double acc = 0.0;
        int seen_w = 0;
        int id = rd_at(doc, k)->block_id;
        if (run_out_of_flow_below(doc, id, box_id)) continue;
        for (size_t steps = 0; id >= 0 && id != box_id && (size_t)id < nbox && steps <= nbox;
             ++steps) {
            const pv_box_def *d = rd_box_at(doc, (size_t)id);
            double pl = box_pad_px(d->pad_l, d->pad_l_pct, 0.0);
            double pr = box_pad_px(d->pad_r, d->pad_r_pct, 0.0);
            double bl = box_edge_px(d->bord_lw), br = box_edge_px(d->bord_rw);
            double ml = bx_lp_px(d->box_l, 0, 0.0) - pl;
            double mr = bx_lp_px(d->box_r, 0, 0.0) - pr;
            if (!seen_w && d->box_w > 0) {
                acc = bx_border_span((double)d->box_w, d->box_sizing == CSS_BOXS_BORDER,
                                     pl, pr, bl, br) + pl + pr;
                seen_w = 1;
            } else if (seen_w) {
                acc += pl + pr + bl + br;
            }
            if (seen_w) acc += (ml > 0.0 ? ml : 0.0) + (mr > 0.0 ? mr : 0.0);
            id = d->parent_id;
        }
        if (seen_w && acc > bw) bw = acc;
    }
    return (bw > tw) ? bw : tw;
}

double atom_edges(const pv_box_def *d, double cb_w) {
    return box_pad_px(d->pad_l, d->pad_l_pct, cb_w) + box_pad_px(d->pad_r, d->pad_r_pct, cb_w) +
           box_edge_px(d->bord_lw) + box_edge_px(d->bord_rw);
}

double atom_outer_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
                               const rd_doc *doc, size_t run_i, int box_id, double cb_w) {
    const pv_box_def *d = rd_box_at(doc, (size_t)box_id);
    double edge = atom_edges(d, cb_w);
    int border_box = d->box_sizing == CSS_BOXS_BORDER;
    double decl = def_declared_width(d, cb_w);
    double wd = (decl > 0.0) ? decl + (border_box ? 0.0 : edge)
                             : box_shrink_width(cr, w, th, doc, run_i, box_id) + edge;
    double cap = bx_width_cap(d->box_mw, d->box_mw_pct, cb_w);
    if (cap > 0.0 && wd > cap + (border_box ? 0.0 : edge)) wd = cap + (border_box ? 0.0 : edge);
    double floor_w = box_min_width(d, cb_w);
    if (floor_w > 0.0 && !border_box) floor_w += edge;
    return (wd < floor_w) ? floor_w : wd;
}

/* An inline-block is among the open inline-level boxes: what comes next is inside that atom. */
static int inside_atom(const rc_state *s) {
    for (int o = s->ibx_open, guard = 0; o > 0 && guard < RC_IBOX_MAX; o = s->ibx[o - 1].parent, ++guard)
        if (s->ibx[o - 1].def == NULL || s->ibx[o - 1].def->display != CSS_DISP_INLINE_BOX) return 1;
    return 0;
}

void reconcile_boxes_below(cairo_t *cr, const browser_window *w,
                                  rc_layout *L, rc_state *s, const ui_theme *th,
                                  const rd_doc *doc, double content_w, int block_id,
                                  size_t run_i, int stop_at) {
    int path[RC_BOX_STACK_MAX];
    /* An inline image's OWN box (margin/border/padding of the <img>) is drawn by the replaced
     * painter around the picture (paint_replaced_frame): opening it here too as an inline box
     * left two empty fragments of its border, a dot after the previous line and a bar under
     * the image. */
    /* The caller may name that box from a neighbouring run (a shared box of a range), so the
     * runs around run_i are asked, bounded. */
    for (size_t q = (run_i > 2 ? run_i - 2 : 0); q < rd_count(doc) && q <= run_i + 4; ++q) {
        const rd_block *rb = rd_at(doc, q);
        if ((rb->kind != RD_IMAGE && rb->kind != RD_VIDEO && rb->kind != RD_SVG) || rb->own_box_id < 0 || rb->own_box_id != block_id) continue;
        const pv_box_def *od = rd_box_at(doc, (size_t)block_id);
        if (od != NULL && od->display == CSS_DISP_INLINE_BOX) block_id = od->parent_id;
        break;
    }
    int n = box_path_of(doc, block_id, path);   /* root..innermost */

    /* stop_at (>= 0) is a box the CALLER has already established as the layout
     * context -- a flex/grid item's root box, whose rect the item flow is already
     * relative to. Everything at or above it is dropped from the path so only the
     * boxes strictly INSIDE the item are opened here. */
    if (stop_at >= 0) {
        int cut = -1;
        for (int k = 0; k < n; ++k) if (path[k] == stop_at) { cut = k; break; }
        if (cut < 0) { n = 0; }
        else {
            int m = 0;
            for (int k = cut + 1; k < n; ++k) path[m++] = path[k];
            n = m;
        }
    }

    /* Keep the common prefix; close the divergent tail of the open stack. */
    int common = 0;
    while (common < s->box_depth && common < n &&
           s->box_stack[common].block_id == path[common]) ++common;
    while (s->box_depth > common) close_top_box(L, s, th);

    /* Open the remaining path boxes, each inside the current innermost box's rect. */
    for (int k = common; k < n; ++k) {
        const pv_box_def *d = rd_box_at(doc, (size_t)path[k]);
        if (d == NULL) break;
        /* An empty block with a size (an icon `<button><div class=ico>`) is the whole content
         * of its atom: placed like an inline icon, from the left. */
        int ib_block = (s->ibx_open > 0 && k == n - 1 && d->display == CSS_DISP_BLOCK &&
                        d->box_w > 0 && d->box_h > 0 && run_i < rd_count(doc) &&
                        rd_at(doc, run_i)->kind == RD_PARAGRAPH &&
                        (rd_at(doc, run_i)->text == NULL || rd_at(doc, run_i)->text[0] == '\0'));
        /* The open inline-level box lives OFF the stack, so the common-prefix walk
         * cannot see it: a later run of the same box must continue it, not reopen it
         * as a block (which flushed the line after the first of two tags). */
        if (s->ibx_open > 0) {
            int is_open = 0;
            for (int o = s->ibx_open, guard = 0; o > 0 && guard < RC_IBOX_MAX;
                 o = s->ibx[o - 1].parent, ++guard)
                if (s->ibx[o - 1].id == path[k] && s->ibx[o - 1].frag1 == (size_t)-1) is_open = 1;
            if (is_open) continue;
            /* Inside an open inline-level box only another inline-level box may open
             * (a pill in a tag list); a block box there is internal to the atom. */
            if (d->display != CSS_DISP_INLINE_BOX && d->display != CSS_DISP_INLINE_BLOCK && !ib_block) break;
        }
        /* An INLINE-LEVEL box sitting on a line that already has text (a badge, a
         * pill, a chip inside a sentence) must flow INSIDE that line: opening it as
         * a block box flushes the line and insets the content rect, which broke the
         * sentence into three -- text, badge on its own line, rest of the text. It
         * is tracked off the box stack and materialised at flush_line from the
         * fragments it produces. An inline-block that OPENS a line keeps the old
         * block treatment (shrink-wrapped and placed by text-align), which is what a
         * standalone centred call-to-action button needs. A display:inline element
         * is inline-level wherever it sits: it never opens a block, it opens the line
         * it will flow on.
         * spec/page_view.md "Cajas de nivel inline". */
        /* Boxes INSIDE such an inline-block (a <summary> in lobste.rs' inline
         * `details.caches`) are internal to the atom and are not opened: opening
         * one as a block would flush the very line the atom sits on. */
        int ib_inline = (d->display == CSS_DISP_INLINE_BOX);
        int ib_atom = (d->display == CSS_DISP_INLINE_BLOCK &&
                       s->line_open && (L->nfrag > s->line_first || s->ibx_open > 0));
        int ib_empty = (!ib_atom && d->display == CSS_DISP_INLINE_BLOCK && k == n - 1 &&
                        (empty_atom_continues_line(doc, run_i, path[k]) ||
                         (run_i < rd_count(doc) && rd_at(doc, run_i)->kind == RD_PARAGRAPH && rd_at(doc, run_i)->img_strut == 1)));
        int ib_lead = (!ib_atom && !ib_empty && d->display == CSS_DISP_INLINE_BLOCK &&
                       s->ibx_open == 0 &&
                       (s->icon_lead ||
                        (k == n - 1 && text_atom_continues_line(doc, run_i, path[k]))));
        if (ib_lead) { ib_atom = 1; open_line(L, s); }
        if (ib_block) { ib_atom = 1; s->ibx[s->ibx_open - 1].talign = CSS_ALIGN_UNSET; }
        if (s->ibx_open > 0 && !((ib_inline || ib_atom || ib_empty) && s->n_ibx < RC_IBOX_MAX))
            break;
        if ((ib_inline || ib_atom || ib_empty) && s->n_ibx < RC_IBOX_MAX) {
            if (ib_inline || ib_empty) open_line(L, s);
            double ictx_l, ictx_w;
            rc_box_context(s, content_w, &ictx_l, &ictx_w);
            double ipl = box_pad_px(d->pad_l, d->pad_l_pct, ictx_w);
            double ipr = box_pad_px(d->pad_r, d->pad_r_pct, ictx_w);
            /* page_view packs the horizontal inset as padding + margin, so the
             * author margin is what is left once the padding is taken back out. */
            double iml = bx_lp_px(d->box_l, d->box_l_pct, ictx_w) - ipl;
            double imr = bx_lp_px(d->box_r, d->box_r_pct, ictx_w) - ipr;
            /* An atom that does not fit what is left of the line goes whole to the next one. */
            if (ib_atom && !ib_block && !inside_atom(s) && !s->nowrap && cr != NULL &&
                (L->nfrag > s->line_first || s->line_atoms > 0)) {
                double space = s->prev_ended_ws ? s->prev_space_w : 0.0;
                double aw = atom_outer_width(cr, w, th, doc, run_i, path[k], ictx_w);
                if (s->pen_x + space + iml + aw > line_limit(s, ictx_w) + 0.01) {
                    break_line(L, s, th);
                    s->prev_ended_ws = 0;
                }
            }
            /* The collapsible space the previous run ended with separates the atom from
             * it (`dot <i class=ico></i>`): an atom is not a word, so no later word
             * would spend it -- the box itself has to. */
            if ((ib_atom || ib_empty) && s->prev_ended_ws &&
                (L->nfrag > s->line_first || s->line_atoms > 0)) {
                s->pen_x += s->prev_space_w;
                s->prev_ended_ws = 0;
            }
            s->pen_x += iml;
            rc_ibox *ib = &s->ibx[s->n_ibx++];
            memset(ib, 0, sizeof *ib);
            ib->def = d;
            ib->id = path[k];
            ib->hidden = bt_box_hidden(doc->boxes, rd_box_count(doc), (size_t)path[k]);
            ib->frag0 = L->nfrag;
            ib->frag1 = (size_t)-1;
            ib->pen0 = s->pen_x;
            ib->pad_l = ipl + box_edge_px(d->bord_lw);
            ib->pad_r = ipr + box_edge_px(d->bord_rw);
            ib->mar_l = iml;
            ib->mar_r = imr;
            ib->parent = s->ibx_open;
            ib->inner_block = ib_block;
            /* An atom that opens the line is placed by the line's text-align, not its own. */
            if (ib->parent == 0 && d->display == CSS_DISP_INLINE_BLOCK &&
                L->nfrag == s->line_first && s->line_atoms == 0)
                s->align = d->line_align;
            ib->valign = d->valign;
            /* text-align inherits: the first run inside has the atom's own. */
            if (run_i < rd_count(doc)) ib->talign = rd_at(doc, run_i)->text_align;
            /* A declared width/height is the atom's content size whether it is empty
             * (an icon) or wraps text (a fixed-size badge/button): CSS 2.1 10.3.9/10.6.6. */
            if (ib_empty || ib_atom) {
                int bb2 = (d->box_sizing == CSS_BOXS_BORDER);
                double edge_w = ib->pad_l + ib->pad_r;
                double edge_h = box_pad_px(d->pad_t, d->pad_t_pct, ictx_w) + box_edge_px(d->bord_tw) +
                                box_pad_px(d->pad_b, d->pad_b_pct, ictx_w) + box_edge_px(d->bord_bw);
                double decl_w = (d->box_w > 0) ? (double)d->box_w
                              : bx_lp_px(0, d->box_w_pct, ictx_w);
                double cap_w = bx_width_cap(d->box_mw, d->box_mw_pct, ictx_w);
                if (cap_w > 0.0 && decl_w > cap_w) decl_w = cap_w;
                ib->min_w = (decl_w > 0.0) ? decl_w - (bb2 ? edge_w : 0.0) : 0.0;
                ib->min_h = (d->box_h > 0) ? (double)d->box_h - (bb2 ? edge_h : 0.0) : 0.0;
                double floor_w = box_min_width(d, ictx_w) - (bb2 ? edge_w : 0.0);
                if (ib->min_w < floor_w) ib->min_w = floor_w;
                if (ib->min_w < 0.0) ib->min_w = 0.0;
                if (ib->min_h < 0.0) ib->min_h = 0.0;
                if (k == n - 1) line_note_strut(cr, s, th, rd_at(doc, run_i));
            }
            s->ibx_open = s->n_ibx;
            /* Its content flows from the left padding edge; only an EMPTY atom has no
             * content to do the advancing, so it spends its declared width now. A
             * sized atom with text reaches it when the flow leaves it (leave_inline_box). */
            s->pen_x += ib->pad_l + (ib_empty ? ib->min_w : 0.0);
            continue;   /* an inline-level box nested in this one opens next */
        }
        double ctx_left, ctx_w;
        rc_box_context(s, content_w, &ctx_left, &ctx_w);
        double shrink = 0.0;
        int align = CSS_ALIGN_UNSET;
        if ((d->display == CSS_DISP_INLINE_BLOCK || d->box_w_intrinsic == 1)
            && cr != NULL && run_i < rd_count(doc)) {
            /* A table's columns are its content; measured as text its cells are one line. */
            shrink = table_box_shrink_width(cr, w, th, L, doc, path[k], d, ctx_w - atom_edges(d, ctx_w));
            if (shrink <= 0.0) shrink = box_shrink_width(cr, w, th, doc, run_i, path[k]);
            /* Placed by the LINE's text-align (its parent's), not by its own: a
             * button's UA text-align:center centres its label, not the button. */
            align = d->line_align;
        } else if (cr != NULL && d->display != CSS_DISP_BLOCK && def_declared_width(d, ctx_w) <= 0.0) {
            double ins = atom_edges(d, ctx_w);
            double fl = 0.0, fr = 0.0;
            if (s->nfloats > s->float_base)
                rc_float_band(s, s->cur_top + s->prev_bottom, RC_FLOAT_STRUT, ctx_left, ctx_w, &fl, &fr);
            /* Beside a float when its columns can be narrow enough, below it otherwise. */
            if (fl + fr > 0.0) {
                double room = ctx_w - fl - fr - ins;
                shrink = table_box_shrink_width(cr, w, th, L, doc, path[k], d, room);
                if (shrink > room) shrink = 0.0;
            }
            if (shrink <= 0.0)
                shrink = table_box_shrink_width(cr, w, th, L, doc, path[k], d, ctx_w - ins);
        }
        open_box(L, s, th, doc, path[k], d, ctx_left, ctx_w, shrink, table_grown_w(cr, w, th, L, doc, path[k], ctx_w), align);
    }
}

/* reconcile_boxes_below for run k of a nested flow ending at `end`: an icon that opens the line
 * inside an inline-block (`<span class=ico><img></span> label`) opens that atom on the line. */
void reconcile_nested_run(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
                          const ui_theme *th, const rd_doc *doc, double content_w,
                          size_t k, size_t end, int stop_at) {
    size_t mate = (s->ibx_open == 0) ? replaced_opens_inline_line(doc, k, end) : 0;
    int icon = (mate > 0) ? icon_atom_box(doc, k, mate) : -1;
    int ctl = (s->ibx_open == 0) ? control_on_line(s, doc, k, end) : -1;
    if (ctl >= 0 && ctl != stop_at) {
        icon = ctl;
        double in_l, in_w;
        rc_box_context(s, content_w, &in_l, &in_w);
        if (s->line_open && L->nfrag > s->line_first &&
            s->pen_x + control_atom_width(cr, w, rd_at(doc, k), in_w) > in_l + in_w)
            flush_line(L, s, th);
        if (!s->line_open) s->align = rd_box_at(doc, (size_t)ctl)->line_align;
    }
    s->icon_lead = (icon >= 0 && icon != stop_at);
    reconcile_boxes_below(cr, w, L, s, th, doc, content_w,
                          s->icon_lead ? icon : rd_at(doc, k)->block_id, k, stop_at);
    s->icon_lead = 0;
}

void reconcile_boxes(cairo_t *cr, const browser_window *w,
                            rc_layout *L, rc_state *s, const ui_theme *th,
                            const rd_doc *doc, double content_w, int block_id,
                            size_t run_i) {
    /* "No box" means the run sits in no box BELOW the ones its own chain already
     * has open -- never "close the ancestors too": closing <body> under the first
     * box-less container ended its box (and any min-height:100%) halfway down the
     * page, with the rest flowing outside it. */
    if (block_id < 0 && run_i < rd_count(doc)) {
        const rd_block *rb = rd_at(doc, run_i);
        /* A replaced element names the box around it, not its own; one that names none on the
         * line that is open sits in whatever is open. One that opens a line of its own is outside
         * every box: the picture after a list is not in its last item. */
        if (rb->block_id < 0 && !rb->block_break &&
            (rb->kind == RD_IMAGE || rb->kind == RD_SVG || rb->kind == RD_VIDEO))
            return;
        block_id = deepest_open_on_path(s, doc, rb->block_id);
    }
    reconcile_boxes_below(cr, w, L, s, th, doc, content_w, block_id, run_i, -1);
}
