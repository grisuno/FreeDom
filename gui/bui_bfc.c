/*
 * bui_bfc — a subtree laid out as the block formatting context it is (CSS 2.1 9.4.1), by layout_doc
 * itself over a view of the document rooted at its box, and merged into the page's layout: a float
 * (spec/float.md §10) and an inline-block whose content takes several lines (spec/box_engine.md).
 */

#define _GNU_SOURCE

#include "bui_shared.h"

/* One run of the view: the founder's float is gone (it is the root), and a run whose founder sits
 * inside another float of the view names that one as its outermost. */
static void reroot_run(rd_block *b, int key, int fbx) {
    if (b->float_id == key) {
        b->float_id = -1; b->float_side = 0; b->float_box = -1;
        b->float_w = b->float_w_pct = 0;
        b->float_ml = b->float_ml_pct = b->float_mr = b->float_mr_pct = 0;
    }
    b->float_oid = -1; b->float_oside = 0; b->float_obox = -1;
    b->float_ow = b->float_ow_pct = 0;
    b->float_oml = b->float_oml_pct = b->float_omr = b->float_omr_pct = 0;
    if (b->block_id == fbx) {   /* the root's width and insets are the column's */
        b->box_l = b->box_r = b->box_l_pct = b->box_r_pct = 0;
        /* A replaced element's width is its own, whatever box holds it. */
        if (b->kind != RD_IMAGE && b->kind != RD_SVG && b->kind != RD_VIDEO)
            b->box_w = b->box_w_pct = b->box_mw = b->box_mw_pct = 0;
        b->box_center = 0;
    }
}

/* Names every nested run's outermost founder inside the view, from the box tree: the wire carries
 * only the innermost and the page's outermost one. */
static void name_outer_founders(const rd_doc *vd, rd_block *blk, size_t n, int *run_of_box) {
    for (size_t i = 0; i < vd->nbox; ++i) run_of_box[i] = -1;
    for (size_t i = 0; i < n; ++i)
        if (blk[i].float_id >= 0 && blk[i].float_box >= 0 && (size_t)blk[i].float_box < vd->nbox &&
            run_of_box[blk[i].float_box] < 0)
            run_of_box[blk[i].float_box] = (int)i;
    for (size_t i = 0; i < n; ++i) {
        rd_block *b = &blk[i];
        if (b->float_id < 0 || b->float_box < 0 || (size_t)b->float_box >= vd->nbox) continue;
        int top = -1, cur = vd->boxes[b->float_box].parent_id;
        for (size_t steps = 0; cur >= 0 && (size_t)cur < vd->nbox && steps <= vd->nbox; ++steps) {
            int r = run_of_box[cur];
            if (r >= 0 && blk[r].float_id != b->float_id) top = r;
            cur = vd->boxes[cur].parent_id;
        }
        if (top < 0) continue;
        const rd_block *o = &blk[top];
        b->float_oid = o->float_id; b->float_oside = o->float_side; b->float_obox = o->float_box;
        b->float_ow = o->float_w; b->float_ow_pct = o->float_w_pct;
        b->float_oml = o->float_ml; b->float_oml_pct = o->float_ml_pct;
        b->float_omr = o->float_mr; b->float_omr_pct = o->float_mr_pct;
    }
}

/* page_view stamps an element's `clear` on every run below it: one that all the founder's own runs
 * share is the founder's, spent placing it. */
static void drop_founder_clear(rd_block *blk, size_t n) {
    int clear = -1;
    for (size_t i = 0; i < n; ++i) {
        if (blk[i].float_id >= 0) continue;
        if (clear < 0) clear = blk[i].float_clear;
        else if (clear != blk[i].float_clear) return;
    }
    for (size_t i = 0; i < n && clear > 0; ++i)
        if (blk[i].float_id < 0) blk[i].float_clear = 0;
}

/* vertical-align places the atom on ITS line, not its text inside it: page_view stamps it on the
 * atom's own runs, which in the atom's own layout would raise them. The same runs carry the margins
 * of the paragraph around the atom. */
static void settle_atom_runs(const rd_doc *vd, rd_block *blk, size_t n, int atom, int valign) {
    for (size_t k = 0; k < n; ++k) {
        int id = blk[k].block_id;
        if (id == atom && blk[k].valign == valign) blk[k].valign = 0;
        for (size_t steps = 0; id != atom && steps < vd->nbox; ++steps) {
            const pv_box_def *d = rd_box_at(vd, (size_t)id);
            if (d == NULL || d->display != CSS_DISP_INLINE_BOX) break;
            id = d->parent_id;
        }
        if (id != atom) continue;
        blk[k].box_mt = blk[k].box_mb = 0;
        blk[k].box_mt_pct = blk[k].box_mb_pct = 0;
    }
}

static const rd_block *original_run(const rd_block *p, const rd_block *copy, size_t n,
                                    const rd_block *orig) {
    return (p != NULL && p >= copy && p < copy + n) ? orig + (p - copy) : p;
}

/* Moves Ls into L, shifted down by dy. A row as wide as its page (bg_w 0) is as wide as the view. */
static void absorb(rc_layout *L, rc_layout *Ls, double view_w, double dy, const rd_block *copy,
                   size_t n, const rd_block *orig) {
    size_t frag0 = L->nfrag, row0 = L->nrow;
    for (size_t i = 0; i < Ls->nfrag; ++i) {
        rc_frag *f = rc_add_frag(L);
        if (f == NULL) return;
        *f = Ls->frags[i];
        f->repl = original_run(f->repl, copy, n, orig);
    }
    for (size_t i = 0; i < Ls->nrow; ++i) {
        rc_row *r = rc_add_row(L);
        if (r == NULL) return;
        *r = Ls->rows[i];
        r->first += frag0;
        r->top += dy;
        r->blk = original_run(r->blk, copy, n, orig);
        if (r->atom_row > 0) r->atom_row += (int)row0;
        if (r->bg_w <= 0.0) r->bg_w = view_w;
    }
    for (size_t i = 0; i < Ls->nbox; ++i) {
        rc_box *b = rc_add_box(L);
        if (b == NULL) return;
        *b = Ls->boxes[i];
        b->top += dy;
        if (b->ibox_row > 0) b->ibox_row += (int)row0;
    }
    for (size_t k = 0; k < BT_MAX_POSITIONED; ++k) L->cut_off[k] |= Ls->cut_off[k];
    for (size_t k = 0; k < Ls->noof_log; ++k) {
        size_t bid = Ls->oof_log[k];
        oof_static_note(L, bid, Ls->oof_sx[bid], Ls->oof_sy[bid] + dy);
    }
    L->defer_placed += Ls->defer_placed;
}

/* Takes over the text buffers the fragments of Ls point into. 0 on allocation failure, with Ls
 * still owning them. */
static int adopt_text_bufs(rc_layout *L, rc_layout *Ls) {
    if (Ls->n_text_bufs == 0) return 1;
    size_t need = L->n_text_bufs + Ls->n_text_bufs;
    if (need > L->cap_text_bufs) {
        char **g = (char **)realloc(L->text_bufs, need * sizeof *g);
        if (g == NULL) return 0;
        L->text_bufs = g;
        L->cap_text_bufs = need;
    }
    memcpy(L->text_bufs + L->n_text_bufs, Ls->text_bufs, Ls->n_text_bufs * sizeof *Ls->text_bufs);
    L->n_text_bufs = need;
    Ls->n_text_bufs = 0;
    return 1;
}

int blank_gap_run(const rd_block *b) {
    if (b->kind != RD_PARAGRAPH || b->float_id >= 0 || b->cont_id >= 0 || b->text == NULL ||
        b->text[0] == '\0' || (b->br_line & PV_BR_EMPTY) ||
        b->white_space == CSS_WS_PRE || b->white_space == CSS_WS_PRE_WRAP ||
        b->white_space == CSS_WS_PRE_LINE)
        return 0;
    return b->text[strspn(b->text, " ")] == '\0';
}

size_t float_gap_end(const rd_doc *doc, size_t k) {
    const rd_block *gap = rd_at(doc, k);
    for (size_t e = k; e < rd_count(doc); ++e) {
        const rd_block *b = rd_at(doc, e);
        if (block_leaves_flow(doc, b)) continue;
        if (blank_gap_run(b) && b->block_id == gap->block_id) continue;
        int same = b->float_id >= 0 && (gap->block_id < 0 || box_path_has(doc, b->block_id, gap->block_id));
        return same ? e : k;
    }
    return k;
}

int float_founder_box(const rd_doc *doc, size_t start, size_t end, int key) {
    int box = -1;
    for (size_t k = start; k < end && box < 0; ++k) {
        const rd_block *b = rd_at(doc, k);
        if (block_leaves_flow(doc, b)) continue;
        box = (b->float_id == key) ? b->float_box : (b->float_oid == key) ? b->float_obox : -1;
        if (box < 0) return -1;
    }
    for (size_t k = start; k < end; ++k) {
        const rd_block *b = rd_at(doc, k);
        if (block_leaves_flow(doc, b)) continue;
        /* A control without a box of its own still names its float's. */
        if (!box_path_has(doc, b->block_id >= 0 ? b->block_id : b->float_box, box)) return -1;
    }
    return (box >= 0 && (size_t)box < rd_box_count(doc)) ? box : -1;
}

browser_window *window_view(const browser_window *w) {
    browser_window *v = (browser_window *)malloc(sizeof *v);
    if (v != NULL) memcpy(v, w, sizeof *v);
    return v;
}

void window_view_free(browser_window *v) {
    if (v != NULL) explicit_bzero(v, sizeof *v);
    free(v);
}

double layout_bfc(cairo_t *cr, const browser_window *w, rc_layout *L, const rd_doc *doc,
                        size_t start, size_t end, int key, int fbx, double col_w, double top, int valign) {
    size_t n = end - start, nbox = rd_box_count(doc);
    rd_block *blk = (rd_block *)calloc(n, sizeof *blk);
    pv_box_def *boxes = (pv_box_def *)calloc(nbox, sizeof *boxes);
    int *run_of_box = (int *)calloc(nbox, sizeof *run_of_box);
    browser_window *vw = window_view(w);
    rc_layout *Ls = (rc_layout *)malloc(sizeof *Ls);
    double h = -1.0;
    if (blk != NULL && boxes != NULL && run_of_box != NULL && vw != NULL && Ls != NULL) {
        memcpy(blk, doc->blocks + start, n * sizeof *blk);
        memcpy(boxes, doc->boxes, nbox * sizeof *boxes);
        rd_doc vd = *doc;
        vd.blocks = blk;
        vd.count = n;
        vd.boxes = boxes;
        vd.html_max_width = -1;
        vd.html_margin_top = 0;
        vd.html_center = 0;
        for (int k = 0; k < 4; ++k) vd.root_m[k] = 0;
        vd.oof_view_root = fbx + 1;
        vd.float_view = 1;
        boxes[fbx].parent_id = -1;
        vw->doc = &vd;
        for (size_t i = 0; i < n; ++i) reroot_run(&blk[i], key, fbx);
        name_outer_founders(&vd, blk, n, run_of_box);
        drop_founder_clear(blk, n);
        if (valign >= 0) settle_atom_runs(&vd, blk, n, fbx, valign);
        layout_doc(cr, vw, col_w, Ls);
        if (adopt_text_bufs(L, Ls)) {
            absorb(L, Ls, col_w, top, blk, n, doc->blocks + start);
            const pv_box_def *fd = rd_box_at(doc, (size_t)fbx);
            double mb = (fd->box_mb != PV_LEN_UNSET && fd->box_mb != PV_LEN_AUTO)
                        ? bx_lp_px(fd->box_mb, fd->box_mb_pct, col_w) : 0.0;
            h = Ls->total_h + mb;
            if (h < 0.0) h = 0.0;
        }
        rc_free(Ls);
    }
    free(blk); free(boxes); free(run_of_box); window_view_free(vw); free(Ls);
    return h;
}

/* The fragments of a line are contiguous: what is laid out while one is open goes before them.
 * Takes the open line's out of L (caller frees nothing: lower_line does); NULL on failure. */
static rc_frag *lift_line(rc_layout *L, const rc_state *s, size_t *held) {
    *held = L->nfrag - s->line_first;
    rc_frag *line = (rc_frag *)calloc(*held + 1, sizeof *line);
    if (line == NULL) return NULL;
    memcpy(line, L->frags + s->line_first, *held * sizeof *line);
    L->nfrag = s->line_first;
    return line;
}

static void lower_line(rc_layout *L, rc_state *s, rc_frag *line, size_t held) {
    size_t by = L->nfrag - s->line_first;
    for (size_t k = 0; k < held; ++k) {
        rc_frag *f = rc_add_frag(L);
        if (f != NULL) *f = line[k];
    }
    free(line);
    for (int k = 0; k < s->n_ibx; ++k) {
        s->ibx[k].frag0 += by;
        if (s->ibx[k].frag1 != (size_t)-1) s->ibx[k].frag1 += by;
    }
    s->line_first += by;
}

int float_beside_line(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
                      const ui_theme *th, double content_w, const rd_doc *doc, size_t start, size_t end,
                      int band_box) {
    const rd_block *b = rd_at(doc, start);
    if (!s->line_open || L->nfrag <= s->line_first || s->ibx_open > 0 || b->float_clear != 0) return 0;
    for (size_t k = start; k < end; ++k)
        if (rd_at(doc, k)->float_id != b->float_id || rd_at(doc, k)->float_oid >= 0) return 0;
    if (s->nfloats >= RC_FLOAT_MAX) return 0;
    double held_l = s->nfloats > s->float_base ? s->float_l : 0.0;     /* what the floats already there take */
    double held_r = s->nfloats > s->float_base ? s->float_r : 0.0;

    size_t held;
    rc_frag *line = lift_line(L, s, &held);
    if (line == NULL) return 0;
    size_t row0 = L->nrow, box0 = L->nbox, oof0 = L->noof_log;

    rc_state t = *s;
    t.line_open = 0;
    t.n_ibx = 0;
    t.nfloats = t.float_base = 0;
    t.pending_gap = 0.0;
    layout_float_band(cr, w, L, &t, th, content_w, doc, start, end,
                      band_box, -1, 0, 0, 0, 0);

    double ctx_left, ctx_w;
    rc_box_context(s, content_w, &ctx_left, &ctx_w);
    int fits = 0, right = 0;
    double stolen = 0.0;
    if (t.nfloats == 1) {
        const fx_float_rect *fr = &t.floats[0];
        right = fr->side == 1;
        stolen = right ? ctx_left + ctx_w - fr->edge : fr->edge - ctx_left;
        fits = s->pen_x + held_r + stolen <= ctx_w + 0.01;
    }
    if (!fits) {
        L->nrow = row0;
        L->nbox = box0;
        while (L->noof_log > oof0) L->oof_static_set[L->oof_log[--L->noof_log]] = 0;
        L->nfrag = s->line_first;
    }
    lower_line(L, s, line, held);
    if (!fits) return 0;

    double dx = right ? -held_r : held_l;
    for (size_t r = row0; r < L->nrow; ++r) L->rows[r].x_off += dx;
    for (size_t k = box0; k < L->nbox; ++k) L->boxes[k].x += dx;
    oof_static_shift(L, oof0, dx, 0.0);
    t.floats[0].edge += dx;

    double push = right ? 0.0 : stolen;
    for (size_t k = s->line_first; k < L->nfrag; ++k) L->frags[k].x += push;
    for (int k = 0; k < s->n_ibx; ++k) s->ibx[k].pen0 += push;
    s->pen_x += push;
    s->floats[s->nfloats++] = t.floats[0];
    s->float_depth = t.float_depth;
    s->float_avail = t.float_avail;
    s->float_l = held_l + (right ? 0.0 : stolen);
    s->float_r = held_r + (right ? stolen : 0.0);
    s->float_line_avail = ctx_w - s->float_l - s->float_r;
    return 1;
}

size_t float_place_whole(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
                         const ui_theme *th, double content_w, const rd_doc *doc, size_t i, size_t j) {
    const rd_block *b = rd_at(doc, i);
    int key = defer_key_block(b), holds = 0;
    size_t e = i;
    for (; e < j; ++e) {
        const rd_block *bk = rd_at(doc, e);
        if (block_leaves_flow(doc, bk) || blank_gap_run(bk)) continue;
        if (defer_key_block(bk) != key) break;
        if (bk->float_oid == key) holds = 1;
    }
    /* A band with more than one outer founder (a float holding floats beside a sibling
     * float) is laid out as ONE band: consuming only the first key left the sibling in a
     * new band, which cleared the first float and dropped the sibling below it. */
    if (e != j) return i;
    int fbox = holds ? float_founder_box(doc, i, e, key) : -1;
    if (fbox < 0 || s->ibx_open > 0 || s->nfloats >= RC_FLOAT_MAX) return i;
    size_t before = i;
    while (before > 0 && block_leaves_flow(doc, rd_at(doc, before - 1))) --before;
    if (!b->block_break && s->line_open && L->nfrag > s->line_first && before > 0 &&
        rd_at(doc, before - 1)->block_id == rd_box_at(doc, (size_t)fbox)->parent_id) return i;   /* met in the middle of a line */
    for (size_t k = 0; k < rd_count(doc); ++k) {     /* a float that goes on elsewhere is a pulled column */
        if (k == i) k = e;
        if (k < rd_count(doc) && rd_at(doc, k)->float_id >= 0 && defer_key_block(rd_at(doc, k)) == key) return i;
    }
    for (size_t k = i; k < j; ++k) {                 /* nor one that a later float is pulled over */
        const rd_block *bk = rd_at(doc, k);
        if (bk->float_id < 0 || block_leaves_flow(doc, bk)) continue;
        int nest = bk->float_oid >= 0;
        if ((nest ? bk->float_oml : bk->float_ml) < 0 || (nest ? bk->float_omr : bk->float_mr) < 0 ||
            (nest ? bk->float_oml_pct : bk->float_ml_pct) < 0 || (nest ? bk->float_omr_pct : bk->float_mr_pct) < 0) return i;
    }
    const pv_box_def *d = rd_box_at(doc, (size_t)fbox);
    rc_defer_col col;
    memset(&col, 0, sizeof col);
    col.key = key;
    col.nr = 1;
    col.rs[0] = i;
    col.re[0] = e;
    const rd_block *in = b;
    for (size_t k = i; k < e && in->float_oid != key; ++k) in = rd_at(doc, k);
    if (in->float_oid != key) return i;

    flush_line(L, s, th);
    reconcile_boxes(cr, w, L, s, th, doc, content_w, d->parent_id, i);
    double ctx_left, ctx_w;
    rc_box_context(s, content_w, &ctx_left, &ctx_w);
    double grown = table_grown_w(cr, w, th, NULL, doc, fbox, ctx_w);
    double cw = grown > 0.0 ? grown + float_founder_edges(doc, fbox, ctx_w)
                            : float_declared_w(doc, fbox, in->float_ow, in->float_ow_pct, ctx_w);
    double ml = bx_lp_px(in->float_oml, in->float_oml_pct, ctx_w), mr = bx_lp_px(in->float_omr, in->float_omr_pct, ctx_w);
    if (cw <= 0.0) {
        cw = defer_col_shrink_w(cr, w, th, doc, &col, ctx_w);
        if (cw <= 0.0) return i;
        if (cw > ctx_w - ml - mr) cw = ctx_w - ml - mr;
    }
    if (cw < 1.0) cw = 1.0;
    double mt = (d->box_mt != PV_LEN_UNSET && d->box_mt != PV_LEN_AUTO) ? bx_lp_px(d->box_mt, d->box_mt_pct, ctx_w) : 0.0;

    /* CSS 2.1 9.5.1: no higher than the flow it is met in or an earlier float, below those it clears,
     * and at the first height where it fits beside the others. */
    double y = s->cur_top + s->prev_bottom, fl, fr;
    int right = in->float_oside == CSS_FLOAT_RIGHT, clear = d->clear;
    for (size_t k = i; k < e && clear == 0; ++k)     /* its own runs carry it when its box does not */
        if (rd_at(doc, k)->float_id == key && !block_leaves_flow(doc, rd_at(doc, k))) clear = rd_at(doc, k)->float_clear;
    for (int f = s->float_base; f < s->nfloats; ++f) {
        if (s->floats[f].top > y) y = s->floats[f].top;
        if (clear == CSS_CLEAR_BOTH || clear == (s->floats[f].side == 1 ? CSS_CLEAR_RIGHT : CSS_CLEAR_LEFT))
            if (s->floats[f].bottom > y) y = s->floats[f].bottom;
    }
    for (int guard = 0; ; ++guard) {
        rc_float_band(s, y, RC_FLOAT_STRUT, ctx_left, ctx_w, &fl, &fr);
        if (fl + fr <= 0.0 || fl + fr + ml + cw + mr <= ctx_w + 0.01 || guard > RC_FLOAT_MAX) break;
        double next = rc_float_next(s, y);
        if (next <= y) break;
        y = next;
    }
    double x = right ? ctx_left + ctx_w - fr - mr - cw : ctx_left + fl + ml;
    size_t row0 = L->nrow, box0 = L->nbox, oof0 = L->noof_log;
    double h = layout_bfc(cr, w, L, doc, i, e, key, fbox, cw, y + mt, -1);
    if (h < 0.0) return i;
    for (size_t r = row0; r < L->nrow; ++r) L->rows[r].x_off += x;
    for (size_t r = box0; r < L->nbox; ++r) L->boxes[r].x += x;
    oof_static_shift(L, oof0, x, 0.0);
    fx_float_rect *fe = &s->floats[s->nfloats++];
    fe->top = y;
    fe->bottom = y + mt + h;
    fe->side = right;
    fe->edge = right ? x - ml : x + cw + mr;
    s->float_depth = s->box_depth;
    s->float_avail = content_w;
    return e;
}

/* The outermost inline-block around run i that the open boxes do not hold yet, or -1. */
static int unopened_atom(const rc_state *s, const rd_doc *doc, const rd_block *b) {
    int atom = -1, id = b->block_id;
    for (size_t steps = 0; id >= 0 && steps <= rd_box_count(doc); ++steps) {
        if (rc_box_is_open(s, id)) return atom;
        const pv_box_def *d = rd_box_at(doc, (size_t)id);
        if (d == NULL) return -1;
        if (d->display == CSS_DISP_INLINE_BLOCK) atom = id;
        else if (atom >= 0 && d->display == CSS_DISP_INLINE_BOX) return -1;
        id = d->parent_id;
    }
    return atom;
}

/* One past the runs of `atom` from i on, with whether a line or a block ends inside it; 0 when it
 * holds what its own layout cannot take (a float, a container that starts outside). */
static size_t atom_runs_end(const rd_doc *doc, size_t i, int atom, int *breaks) {
    const rd_block *b = rd_at(doc, i);
    size_t j = i;
    *breaks = 0;
    for (; j < rd_count(doc) && box_path_has(doc, rd_at(doc, j)->block_id, atom); ++j) {
        const rd_block *r = rd_at(doc, j);
        if (block_leaves_flow(doc, r)) continue;
        if (r->float_id != b->float_id || r->cont_id >= 0) return 0;
        if (j > i && r->block_break) *breaks = 1;
    }
    return j;
}

/* Baseline of rows [r0, r1): the last line's (CSS 2.1 10.8.1), -1 without one. */
static double last_baseline(const rc_layout *L, size_t r0, size_t r1) {
    double base = -1.0;
    for (size_t r = r0; r < r1; ++r)
        if (L->rows[r].kind == RC_TEXT && L->rows[r].count > 0 && L->rows[r].top + L->rows[r].ascent > base)
            base = L->rows[r].top + L->rows[r].ascent;
    return base;
}

size_t flow_line_atom(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
                      const ui_theme *th, double content_w, const rd_doc *doc, size_t i) {
    const rd_block *b = rd_at(doc, i);
    if (s->ibx_open > 0 || s->n_ibx >= RC_IBOX_MAX || b->block_id < 0) return i;
    int atom = unopened_atom(s, doc, b);
    if (atom < 0) return i;
    const pv_box_def *d = rd_box_at(doc, (size_t)atom);
    int breaks;
    size_t j = atom_runs_end(doc, i, atom, &breaks);
    if (j <= i || (d->box_h_set && d->box_h > 0)) return i;

    /* Alone on its line it is laid out as a block: only one that shares it is an atom of it. */
    int joins = s->line_open && !b->block_break && (L->nfrag > s->line_first || s->line_atoms > 0);
    if (!joins) {
        size_t nx = j;
        while (nx < rd_count(doc) && block_leaves_flow(doc, rd_at(doc, nx))) ++nx;
        if (nx >= rd_count(doc) || rd_at(doc, nx)->block_break ||
            !box_path_has(doc, rd_at(doc, nx)->block_id, d->parent_id) ||
            rd_at(doc, nx)->float_id != b->float_id || rd_at(doc, nx)->cont_id >= 0 ||
            (rd_at(doc, nx)->kind != RD_PARAGRAPH && rd_at(doc, nx)->kind != RD_LINK))
            return i;
    } else if (!rc_box_is_open(s, d->parent_id) && d->parent_id >= 0) {
        return i;
    }

    double ctx_left, ctx_w;
    if (joins) {
        rc_box_context(s, content_w, &ctx_left, &ctx_w);
    } else {
        ctx_w = content_w;   /* settled below, once its parent is open */
    }
    double widest = box_shrink_width(cr, w, th, doc, i, atom) + atom_edges(d, ctx_w);
    double aw = atom_outer_width(cr, w, th, doc, i, atom, ctx_w);
    if (!joins) {
        if (!breaks && b->white_space == CSS_WS_NOWRAP) return i;
        flush_line(L, s, th);
        reconcile_boxes(cr, w, L, s, th, doc, content_w, d->parent_id, i);
        flush_line(L, s, th);
        s->pending_gap = s->prev_bottom;
        s->prev_bottom = 0.0;
        rc_box_context(s, content_w, &ctx_left, &ctx_w);
        widest = box_shrink_width(cr, w, th, doc, i, atom) + atom_edges(d, ctx_w);
        aw = atom_outer_width(cr, w, th, doc, i, atom, ctx_w);
        s->align = d->line_align;
    }
    double ml = bx_lp_px(d->box_l, d->box_l_pct, ctx_w) - box_pad_px(d->pad_l, d->pad_l_pct, ctx_w);
    double mr = bx_lp_px(d->box_r, d->box_r_pct, ctx_w) - box_pad_px(d->pad_r, d->pad_r_pct, ctx_w);
    if (def_declared_width(d, ctx_w) <= 0.0 && aw > ctx_w - ml - mr) aw = ctx_w - ml - mr;
    if (aw < 1.0) aw = 1.0;
    if (joins && !breaks && (widest <= aw + 0.5 || b->white_space == CSS_WS_NOWRAP)) return i;

    if (!s->line_open) open_line(L, s);
    if (L->nfrag > s->line_first || s->line_atoms > 0) {
        double space = s->prev_ended_ws ? s->prev_space_w : 0.0;
        if (!s->nowrap && s->pen_x + space + ml + aw + mr > line_limit(s, ctx_w) + 0.01) {
            flush_line(L, s, th);
            open_line(L, s);
        } else {
            s->pen_x += space;
        }
    }
    s->prev_ended_ws = 0;

    size_t held;
    rc_frag *line = lift_line(L, s, &held);
    if (line == NULL) return i;
    rc_ibox *ib = &s->ibx[s->n_ibx];
    memset(ib, 0, sizeof *ib);
    ib->sub_row0 = L->nrow; ib->sub_box0 = L->nbox; ib->sub_oof0 = L->noof_log;
    ib->valign = d->valign;
    double h = layout_bfc(cr, w, L, doc, i, j, b->float_id, atom, aw, 0.0,
                          (b->block_id == atom) ? b->valign : 0);
    ib->sub_row1 = L->nrow; ib->sub_box1 = L->nbox; ib->sub_oof1 = L->noof_log;
    for (size_t r = ib->sub_row0; r < ib->sub_row1; ++r) L->rows[r].x_local = 1;
    lower_line(L, s, line, held);
    if (h < 0.0) return i;

    ib->sub = 1;
    ib->def = d;
    ib->id = atom;
    ib->pen0 = s->pen_x + ml;
    ib->frag0 = L->nfrag;
    ib->sub_h = h;
    ib->sub_base = (d->overflow_x > CSS_OF_VISIBLE || d->overflow_y > CSS_OF_VISIBLE)
                   ? -1.0 : last_baseline(L, ib->sub_row0, ib->sub_row1);
    if (ib->sub_base < 0.0) ib->sub_base = h;
    /* A fragment without text holds its place in the line for wrapping and text-align. */
    rc_frag *hole = rc_add_frag(L);
    if (hole != NULL) {
        hole->x = s->pen_x;
        hole->width = ml + aw + mr;
        hole->block_id = d->parent_id;
        hole->bg_rgb = hole->shadow_color = hole->opacity = -1;
        hole->hidden = s->hidden_from != 0;
    }
    ib->frag1 = L->nfrag;
    s->line_bg_mixed = 1;
    s->n_ibx++;
    s->line_atoms++;
    s->pen_x += ml + aw + mr;
    return j;
}

void place_line_atom(rc_layout *L, const rc_ibox *ib, double x, double baseline_y, int host_row) {
    double y = baseline_y - ib->up;
    for (size_t r = ib->sub_row0; r < ib->sub_row1 && r < L->nrow; ++r) {
        L->rows[r].x_off += x;
        L->rows[r].top += y;
        if (L->rows[r].atom_row == 0) L->rows[r].atom_row = host_row;
    }
    for (size_t k = ib->sub_box0; k < ib->sub_box1 && k < L->nbox; ++k) {
        L->boxes[k].x += x;
        L->boxes[k].top += y;
        if (L->boxes[k].ibox_row == 0) L->boxes[k].ibox_row = host_row;
    }
    for (size_t k = ib->sub_oof0; k < ib->sub_oof1 && k < L->noof_log; ++k) {
        L->oof_sx[L->oof_log[k]] += x;
        L->oof_sy[L->oof_log[k]] += y;
    }
}
