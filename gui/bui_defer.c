/*
 * bui_defer — deferred float columns: which runs of a band wait for their column, how wide the
 * column is, and where it lands (spec/float.md).
 */

#define _GNU_SOURCE

#include "bui_shared.h"

static int defer_append(rc_defer *d, int key, int side, int ml, int mlpct, int mr, int mrpct,
                        size_t start, size_t end);

/* True when a block sits inside a `display: table-caption` box. The walk goes up
 * the box tree because the caption's text runs carry the caption's box only when
 * they have no nearer box of their own. Bounded like every other box walk here. */
static int block_in_table_caption(const rd_doc *doc, const rd_block *b) {
    if (b == NULL) return 0;
    int id = b->block_id;
    for (int guard = 0; id >= 0 && guard < RC_BOX_STACK_MAX; ++guard) {
        const pv_box_def *d = rd_box_at(doc, (size_t)id);
        if (d == NULL) return 0;
        if (d->display == CSS_DISP_TABLE_CAPTION) return 1;
        id = d->parent_id;
    }
    return 0;
}

/* The defer key of one block: its outermost founder id, else its own id (a
 * single-level float is its own column). Callers only pass non-OOF blocks of
 * a float band, so float_id >= 0 always holds here. */
int defer_key_block(const rd_block *bk) {
    if (bk->float_oid >= 0) return bk->float_oid;
    return bk->float_id;
}

/* The outer founder's side+margins for one key: prefer a block naming it via
 * float_oid (same element's style either way — an oid carrier and an
 * id==key carrier describe the same founder), else the founder's own direct
 * content. */
static void defer_founder_style(const rd_doc *doc, size_t start, size_t end,
                                int key, int *side,
                                int *ml, int *mlpct, int *mr, int *mrpct) {
    *side = 0; *ml = 0; *mlpct = 0; *mr = 0; *mrpct = 0;
    for (int pass = 0; pass < 2 && *side == 0; ++pass) {
        for (size_t k = start; k < end; ++k) {
            const rd_block *bk = rd_at(doc, k);
            if (block_leaves_flow(doc, bk)) continue;
            if (pass == 0 && bk->float_oid == key) {
                *side = bk->float_oside;
                *ml = bk->float_oml; *mlpct = bk->float_oml_pct;
                *mr = bk->float_omr; *mrpct = bk->float_omr_pct;
                return;
            }
            if (pass == 1 && bk->float_oid < 0 && bk->float_id == key) {
                *side = bk->float_side;
                *ml = bk->float_ml; *mlpct = bk->float_ml_pct;
                *mr = bk->float_mr; *mrpct = bk->float_mr_pct;
                return;
            }
        }
    }
}
int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end,
                       const int *outer, int nouter) {
    struct { int key; size_t rs, re; } runs[RC_DEFER_BAND_RUNS];
    int nruns = 0;
    d->flush_now = 0;
    int cur = -2;
    size_t rstart = 0;
    int nested = 0;
    for (size_t k = start; k < end; ++k) {
        const rd_block *bk = rd_at(doc, k);
        if (block_leaves_flow(doc, bk)) continue;
        if (bk->float_oid >= 0) nested = 1;
        else {
            for (int o = 0; o < nouter; ++o) {
                if (outer[o] == bk->float_id) { nested = 1; break; }
            }
        }
        int key = defer_key_block(bk);
        if (cur == -2) { cur = key; rstart = k; }
        else if (key != cur) {
            if (nruns >= RC_DEFER_BAND_RUNS) {
                if (getenv("FREEDOM_DEFER_DEBUG") != NULL)
                    fprintf(stderr, "[defer] band [%zu,%zu) runs overflow\n",
                            start, end);
                return -1;
            }
            runs[nruns].key = cur; runs[nruns].rs = rstart; runs[nruns].re = k;
            ++nruns;
            cur = key; rstart = k;
        }
    }
    if (cur == -2) return 0;
    if (nruns >= RC_DEFER_BAND_RUNS) return -1;
    runs[nruns].key = cur; runs[nruns].rs = rstart; runs[nruns].re = end;
    ++nruns;
    /* No nesting anywhere in the band: ordinary floats take the old inline
     * path byte-identically (a single-level float is its own column only
     * once pull-up is already engaged). */
    if (!nested) return -1;
    /* Nothing is pulled up when every outer founder in the band is COMPLETE here (its own
     * runs and the floats nested in it share the band) AND the band opens the page: there
     * is no earlier content for its column to sit beside, and deferring would reopen the
     * page's own wrapper boxes inside each column at the float's width (a `.nav-user`
     * float holding a `.nav-social` one, beside a `.nav-primary`). Pull-up stays for the
     * holy-grail case: columns that must sit beside content that came before them. */
    {
        int fkeys[RC_DEFER_COLS];
        int fdirect[RC_DEFER_COLS], fnested[RC_DEFER_COLS];
        int nf = 0, overflow = 0;
        for (size_t k = start; k < end && !overflow; ++k) {
            const rd_block *bk = rd_at(doc, k);
            if (block_leaves_flow(doc, bk)) continue;
            int is_nested = (bk->float_oid >= 0);
            int is_outer = 0;
            for (int o = 0; o < nouter; ++o)
                if (outer[o] == bk->float_id && !is_nested) { is_outer = 1; break; }
            if (!is_nested && !is_outer) continue;
            int key = defer_key_block(bk);
            int q = 0;
            while (q < nf && fkeys[q] != key) ++q;
            if (q == nf) {
                if (nf >= RC_DEFER_COLS) { overflow = 1; break; }
                fkeys[nf] = key; fdirect[nf] = 0; fnested[nf] = 0; ++nf;
            }
            if (is_nested) fnested[q] = 1; else fdirect[q] = 1;
        }
        int all_complete = (nf > 0 && !overflow);
        int nested_only = 0;
        /* Complete = the founder owns no run outside this band. A founder holding ONLY
         * floats (a `ul{float:right}` of `li{float:left}`) has no direct run at all, yet is
         * whole here: pulling it up placed a navbar beside the paragraph above it. */
        for (int q = 0; q < nf && all_complete; ++q) {
            if (fdirect[q] && fnested[q]) continue;
            nested_only = 1;
            for (size_t k = 0; k < rd_count(doc) && all_complete; ++k) {
                if (k == start) { k = end - 1; continue; }
                const rd_block *bk = rd_at(doc, k);
                if (bk->float_id == fkeys[q] || bk->float_oid == fkeys[q]) all_complete = 0;
            }
        }
        /* Pull-up needs earlier in-flow content to sit beside. A band that opens the page
         * (a header whose nav floats hold their own nested floats) has none. */
        int earlier = 0;
        for (size_t k = 0; k < start && !earlier; ++k) {
            const rd_block *bk = rd_at(doc, k);
            if (bk->float_id < 0 && !block_leaves_flow(doc, bk)) earlier = 1;
        }
        /* A founder whose own margin is negative on its leading side (the holy-grail
         * rail, `margin-left:-320px` on a float that follows the main column in the same
         * band) is built to sit beside content that came before it, even when that content
         * is a float of the same band rather than earlier in-flow text. */
        int neg_lead = 0;   /* any founder (direct or outer) with a negative margin */
        if (all_complete) {
            for (size_t k = start; k < end; ++k) {
                const rd_block *bk = rd_at(doc, k);
                if (block_leaves_flow(doc, bk)) continue;
                if (bk->float_oid >= 0) {
                    if ((bk->float_oml < 0 && bk->float_oml > -100000) ||
                        (bk->float_omr < 0 && bk->float_omr > -100000)) neg_lead = 1;
                    continue;
                }
                if ((bk->float_ml < 0 && bk->float_ml > -100000) ||
                    (bk->float_mr < 0 && bk->float_mr > -100000)) {
                    neg_lead = 1;
                    earlier = 1;
                }
            }
        }
        /* Founders made only of floats, all whole in this band, with no negative leading
         * margin: nothing to pull up beside (CSS 2.1 9.5.1 rule 5 -- a float's top is never
         * above an earlier block). They still lay out as columns -- the inline band path
         * does not nest -- but at the pen. */
        d->flush_now = (all_complete && (nested_only || !earlier) && !neg_lead && d->n == 0);
    }
    /* Bounds before touching the map (atomic: all or inline). */
    int keys[RC_DEFER_COLS];
    int nkeys = 0;
    for (int r = 0; r < nruns; ++r) {
        int seen = 0;
        for (int q = 0; q < nkeys; ++q) {
            if (keys[q] == runs[r].key) { seen = 1; break; }
        }
        if (!seen) {
            if (nkeys >= RC_DEFER_COLS) return -1;
            keys[nkeys++] = runs[r].key;
        }
    }
    if (d->n + nkeys > RC_DEFER_COLS) return -1;
    for (int q = 0; q < nkeys; ++q) {
        int have = 0;
        for (int r = 0; r < nruns; ++r) {
            if (runs[r].key == keys[q]) ++have;
        }
        int live = 0;
        for (int c = 0; c < d->n; ++c) {
            if (d->col[c].key == keys[q]) live = d->col[c].nr;
        }
        if (live + have > RC_DEFER_RANGES) return -1;
    }
    for (int r = 0; r < nruns; ++r) {
        int side = 0, ml = 0, mlpct = 0, mr = 0, mrpct = 0;
        defer_founder_style(doc, start, end, runs[r].key,
                            &side, &ml, &mlpct, &mr, &mrpct);
        if (defer_append(d, runs[r].key, side, ml, mlpct, mr, mrpct,
                         runs[r].rs, runs[r].re) != 0)
            return -1;
    }
    if (getenv("FREEDOM_DEFER_DEBUG") != NULL) {
        fprintf(stderr, "[defer] band [%zu,%zu) keys=", start, end);
        for (int q = 0; q < nkeys; ++q)
            fprintf(stderr, "%d%s", keys[q], (q + 1 < nkeys) ? "," : "\n");
    }
    return nkeys;
}

static int defer_append(rc_defer *d, int key, int side,
                        int ml, int mlpct, int mr, int mrpct,
                        size_t start, size_t end) {
    if (d == NULL) return -1;
    rc_defer_col *dc = NULL;
    for (int c = 0; c < d->n; ++c) {
        if (d->col[c].key == key) { dc = &d->col[c]; break; }
    }
    if (dc == NULL) {
        if (d->n >= RC_DEFER_COLS) return -1;
        dc = &d->col[d->n++];
        dc->key = key; dc->side = side;
        dc->ml = ml; dc->mlpct = mlpct; dc->mr = mr; dc->mrpct = mrpct;
        dc->nr = 0;
    }
    if (dc->nr >= RC_DEFER_RANGES) return -1;
    dc->rs[dc->nr] = start;
    dc->re[dc->nr] = end;
    dc->nr++;
    return 0;
}

/* Preferred (max-content) width of one floated element's runs [g0, g1): the widest segment,
 * where a flex/grid container is ONE line of its items and a table-caption is not part of
 * the width (CSS 2.1 17.4). The shrink-to-fit input of CSS 2.1 10.3.5. */
double float_group_pref_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
                                 const rd_doc *doc, size_t g0, size_t g1, double ctx_w) {
    double pref = 0.0;
    size_t k = g0;
    while (k < g1) {
        const rd_block *bk0 = rd_at(doc, k);
        if (block_in_table_caption(doc, bk0)) { ++k; continue; }
        /* An out-of-flow run (a visually-hidden `sr-only` label) is no part of the float's
         * content width, anchor or not: counted as text it also cut the container's run into
         * pieces, so a row of icons measured as its widest label (88px, not 204). */
        if (block_leaves_flow(doc, bk0)) { ++k; continue; }
        int is_cont = (bk0->cont_id >= 0 && (bk0->cont_display == BX_DISPLAY_FLEX ||
                                             bk0->cont_display == BX_DISPLAY_GRID));
        int fbx0 = rd_at(doc, g0)->float_box;
        int rootc = is_cont ? root_cont_in(doc, bk0->cont_id, fbx0) : -1;
        size_t e = k + 1;
        while (e < g1) {
            const rd_block *be = rd_at(doc, e);
            if (block_in_table_caption(doc, be)) break;
            if (block_leaves_flow(doc, be)) { ++e; continue; }
            int ec = (be->cont_id >= 0) ? root_cont_in(doc, be->cont_id, fbx0) : -1;
            if (ec != rootc) break;
            ++e;
        }
        /* The boxes BETWEEN the text and the founder (a padded `a{display:block}` in
         * a `li{float:left}`) wrap the measured text too: shrink-to-fit is the
         * founder's content box, and that holds those boxes whole. */
        double seg = (rootc >= 0)
                   ? nested_cont_basis(cr, w, th, doc, k, e, rootc, ctx_w, 0, 0)
                   : measure_inner_w(cr, w, th, doc, k, e, FLEX_MEASURE_W, fbx0);
        if (seg > pref) pref = seg;
        k = e;
    }
    return pref;
}

/* The border+padding a floated founder's box adds around its content: the shrink-to-fit
 * width is the founder's BORDER box (CSS 2.1 10.3.5), so these sit outside the measured
 * content. 0 when the founder has no box of its own. */
double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w) {
    if (float_box < 0 || (size_t)float_box >= rd_box_count(doc)) return 0.0;
    const pv_box_def *fd = rd_box_at(doc, (size_t)float_box);
    if (fd == NULL) return 0.0;
    return box_pad_px(fd->pad_l, fd->pad_l_pct, ctx_w)
         + box_pad_px(fd->pad_r, fd->pad_r_pct, ctx_w)
         + box_edge_px(fd->bord_lw) + box_edge_px(fd->bord_rw);
}

/* The border-box width a floated element declares, 0 when it declares none: a content-box width leaves
 * its own padding and borders out (CSS UI 4 10.1). px/pct are the halves its runs carry. */
double float_declared_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w) {
    double w = bx_width_cap(px, pct, ctx_w);
    if (w <= 0.0) return 0.0;
    const pv_box_def *d = fbox >= 0 ? rd_box_at(doc, (size_t)fbox) : NULL;
    double edges = float_founder_edges(doc, fbox, ctx_w);
    if (d == NULL || d->box_sizing != CSS_BOXS_BORDER) return w + edges;
    return w > edges ? w : edges;
}

/* What a float's own percentages are a share of: its content width, 0 when it declares no width. */
double float_content_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w) {
    double w = float_declared_w(doc, fbox, px, pct, ctx_w);
    return w > 0.0 ? w - float_founder_edges(doc, fbox, ctx_w) : 0.0;
}

/* Whether runs [k, e) hold anything that takes room on a line (a clearfix `::before` of
 * `content:" "` does not). */
static int runs_take_room(const rd_doc *doc, size_t k, size_t e) {
    for (; k < e; ++k) {
        const rd_block *b = rd_at(doc, k);
        if (b->kind != RD_PARAGRAPH && b->kind != RD_LINK) return 1;
        if (b->text != NULL && b->text[strspn(b->text, " \t\r\n")] != '\0') return 1;
    }
    return 0;
}

/* Shrink-to-fit width of an outer float that holds floats (a `ul{float:right}` of
 * `li{float:left}` items, `Login <ul float>`): its edges + its max-content (CSS 2.1 10.3.5), the
 * widest of its lines, where a line is its own content plus the floats beside it. 0 = not known
 * (a `%` width that would resolve against the answer itself, an unknown founder): the caller keeps
 * the full-width column. */
double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
                                 const rd_doc *doc, const rc_defer_col *dc, double ctx_w) {
    double line = 0.0, widest = 0.0;
    int line_has_text = 0;
    int obox = -1, nfloats = 0;
    for (int r = 0; r < dc->nr; ++r) {
        size_t k = dc->rs[r];
        while (k < dc->re[r]) {
            const rd_block *bk = rd_at(doc, k);
            if (block_leaves_flow(doc, bk)) { ++k; continue; }
            int is_direct = (bk->float_id == dc->key);
            if (!is_direct && bk->float_oid != dc->key) return 0.0;
            if (bk->float_w_pct != 0 || bk->float_ml_pct != 0 || bk->float_mr_pct != 0) return 0.0;
            if (obox < 0) obox = is_direct ? bk->float_box : bk->float_obox;
            size_t e = k + 1;
            while (e < dc->re[r] && (block_leaves_flow(doc, rd_at(doc, e)) ||
                                     rd_at(doc, e)->float_id == bk->float_id))
                ++e;
            if (is_direct) {
                if (runs_take_room(doc, k, e)) {
                    if (line_has_text && bk->block_break) line = 0.0;
                    line += float_group_pref_w(cr, w, th, doc, k, e, ctx_w);
                    line_has_text = 1;
                }
            } else {
                double gw = (bk->float_w > 0)
                          ? float_declared_w(doc, bk->float_box, bk->float_w, 0, ctx_w)
                          : float_group_pref_w(cr, w, th, doc, k, e, ctx_w)
                            + float_founder_edges(doc, bk->float_box, ctx_w);
                if (getenv("FREEDOM_DEFER_DEBUG") != NULL)
                    fprintf(stderr, "[stf] key=%d group k=[%zu,%zu) w=%.1f\n", dc->key, k, e, gw);
                line += gw + (double)bk->float_ml + (double)bk->float_mr;
                ++nfloats;
            }
            if (line > widest) widest = line;
            k = e;
        }
    }
    if (nfloats == 0 || widest <= 0.0) return 0.0;
    /* Rounded up: a float exactly as wide as its content must not wrap its last item to a
     * new band row over a sub-pixel of text measurement. */
    return ceil(widest + float_founder_edges(doc, obox, ctx_w));
}

/* Whether the declared width a float's run carries was declared inside the float: the run inherits
 * the nearest one, and the width of a block AROUND the float (`.bar{width:300px}` holding
 * `.x{float:right}`) is its available width, not its own. */
int run_width_in_float(const rd_doc *doc, const rd_block *b) {
    /* A founder nobody recorded, or one outside the box table: as before. */
    const pv_box_def *fb = b->float_box >= 0 ? rd_box_at(doc, (size_t)b->float_box) : NULL;
    if (fb == NULL) return 1;
    int above = fb->parent_id;
    size_t guard = rd_box_count(doc);
    for (int p = above; p >= 0 && guard > 0; --guard) {
        const pv_box_def *d = rd_box_at(doc, (size_t)p);
        if (d == NULL) break;
        p = d->parent_id;
        if (d->box_w <= 0 && d->box_w_pct <= 0) continue;
        if (d->box_w != b->box_w || d->box_w_pct != b->box_w_pct) return 1;
        break;
    }
    if (guard == 0) return 1;
    for (int q = b->block_id; q >= 0 && q != above && guard > 0; --guard) {
        const pv_box_def *d = rd_box_at(doc, (size_t)q);
        if (d == NULL) break;
        if (d->box_w > 0 || d->box_w_pct > 0) return 1;
        q = d->parent_id;
    }
    return above < 0;
}


static int box_floats(const rd_doc *doc, int bid) {
    for (size_t k = 0; k < rd_count(doc); ++k) {
        const rd_block *b = rd_at(doc, k);
        if (b->float_box == bid || b->float_obox == bid) return 1;
    }
    return 0;
}

/* The pull-up anchor is the last in-flow TEXT, but a float is never above the top of its containing
 * block (CSS 2.1 9.5.1 rule 4) nor above an earlier block box (rule 5): a closed bar of declared
 * height that holds only floats has a bottom and no text. shared: the band's box, already open. */
void defer_anchor_floor(rc_defer *d, const rc_layout *L, const rc_state *s, const rd_doc *doc, int shared) {
    if (!d->anchor_set) return;
    for (int i = 0; i < s->box_depth; ++i) {
        const rc_open_box *o = &s->box_stack[i];
        if (o->block_id == shared && o->box_idx < L->nbox && L->boxes[o->box_idx].top > d->anchor_top)
            d->anchor_top = L->boxes[o->box_idx].top;
    }
    for (size_t i = 0; i < L->nbox; ++i) {
        const rc_box *b = &L->boxes[i];
        if (b->block_id < 0 || b->top + b->h <= d->anchor_top || rc_box_is_open(s, b->block_id)) continue;
        const pv_box_def *def = rd_box_at(doc, (size_t)b->block_id);
        if (def == NULL || !def->box_h_set || def->position == CSS_POS_ABSOLUTE || def->position == CSS_POS_FIXED) continue;
        if (def->parent_id >= 0 && !rc_box_is_open(s, def->parent_id)) continue;   /* its outer box answers */
        if (!box_floats(doc, b->block_id)) d->anchor_top = b->top + b->h;
    }
}

/* Places every deferred column: each lays its inner bands (reused, not forked)
 * at the column's border width, stacked in document order, then shifts into
 * place beside the earlier content at the anchor. Sibling columns share ONE
 * synthetic pack row with a full-width proxy standing in for the earlier
 * content: a zero-outer rail fits on the proxy row beside a full-width
 * article, while a column that wraps to a later pack row stacks below the
 * earlier pack row instead of overlapping it. cur_top becomes the max so page
 * flow never rewinds; each column rect registers as a float exclusion so
 * following content wraps below it. Pack failure falls back to sequential
 * placement (fail-open). Clears the pending map, keeps the placed table; the
 * anchor advances to the new bottom so source-later columns stack, never
 * overlap. */
void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L,
                        rc_state *s, const ui_theme *th, double content_w,
                        const rd_doc *doc, rc_defer *d) {
    if (d == NULL || d->n == 0) return;
    ++L->defer_placed;
    double ctx_left, ctx_w;
    rc_box_context(s, content_w, &ctx_left, &ctx_w);
    if (ctx_w < 1.0) ctx_w = 1.0;
    int n = d->n;
    /* Pass 1: every column's border width and resolved outer margins. The
     * width is the FOUNDER's own, read off its direct-content blocks
     * (float_id == key, no oid — their nearest hbox IS the founder), % //
     * resolved against this context. A founder with no direct content keeps
     * the old rules: a single-group column shrinks to its widest px cap
     * (the §7c lone-float doctrine), a multi-group one goes full width
     * (== the inline even-split it replaces). Content px caps never size a
     * multi-group column, or a %-child would resolve against its own width
     * and a footer would squeeze to one nav link. */
    double border[RC_DEFER_COLS], oml[RC_DEFER_COLS], omr[RC_DEFER_COLS];
    for (int c = 0; c < n; ++c) {
        rc_defer_col *dc = &d->col[c];
        double fw = 0.0, pxw = 0.0;
        int ngroups = 0;
        int gids[RC_DEFER_RANGES * 2];
        for (int r = 0; r < dc->nr; ++r) {
            for (size_t k = dc->rs[r]; k < dc->re[r]; ++k) {
                const rd_block *bb = rd_at(doc, k);
                if (block_leaves_flow(doc, bb)) continue;
                if (bb->float_oid < 0 && bb->float_id == dc->key) {
                    /* The FOUNDER's own declared width, carried on its runs: a run's own
                     * box width (an inline-block icon `width:12px` inside the float) is
                     * not the float's. */
                    double t = float_declared_w(doc, bb->float_box, bb->float_w, bb->float_w_pct, ctx_w);
                    if (t > fw) fw = t;
                } else if (bb->float_oid == dc->key) {
                    /* A founder with no run of its own (a `nav{float:right;width:30%}`
                     * holding only floated children) still declares its width: the
                     * nested runs carry it. Without it the column took the whole
                     * context and its children resolved their `%` against the page. */
                    double t = float_declared_w(doc, bb->float_obox, bb->float_ow, bb->float_ow_pct, ctx_w);
                    if (t > fw) fw = t;
                }
                if (bb->box_w > 0 || bb->box_mw > 0) {
                    double t = bx_width_cap2(bb->box_w, 0, bb->box_mw, 0, ctx_w);
                    if (t > pxw) pxw = t;
                }
                int seen = 0;
                for (int q = 0; q < ngroups; ++q) {
                    if (gids[q] == bb->float_id) { seen = 1; break; }
                }
                if (!seen && ngroups < (int)(sizeof gids / sizeof gids[0]))
                    gids[ngroups++] = bb->float_id;
            }
        }
        if (fw > 0.0) {
            const rd_block *f0 = rd_at(doc, dc->rs[0]);
            int fb = f0->float_oid == dc->key ? f0->float_obox : f0->float_box;
            double grown = table_grown_w(cr, w, th, NULL, doc, fb, ctx_w);
            border[c] = grown > 0.0 ? grown + float_founder_edges(doc, fb, ctx_w) : fw;
        } else if (ngroups <= 1) {
            /* A single-group column with no declared width is `width:auto`: it shrinks to
             * its content (CSS 2.1 10.3.5), border box included, never to an inner px cap. */
            double pref = 0.0;
            int fbox = -1;
            for (int r = 0; r < dc->nr; ++r) {
                double pr = float_group_pref_w(cr, w, th, doc, dc->rs[r], dc->re[r], ctx_w);
                if (pr > pref) pref = pr;
                const rd_block *f0 = rd_at(doc, dc->rs[r]);
                if (fbox < 0 && f0->float_box >= 0) fbox = f0->float_box;
            }
            double wj = pref + float_founder_edges(doc, fbox, ctx_w);
            border[c] = (wj > 0.0) ? wj : ((pxw > 0.0) ? pxw : ctx_w);
        } else {
            double stf = defer_col_shrink_w(cr, w, th, doc, dc, ctx_w);
            if (getenv("FREEDOM_DEFER_DEBUG") != NULL)
                fprintf(stderr, "[defer] col key=%d shrink-to-fit=%.1f\n", dc->key, stf);
            border[c] = (stf > 0.0 && stf < ctx_w) ? stf : ctx_w;
        }
        if (border[c] > ctx_w) border[c] = ctx_w;
        if (border[c] < 1.0) border[c] = 1.0;
        oml[c] = bx_lp_px(dc->ml, dc->mlpct, ctx_w);
        omr[c] = bx_lp_px(dc->mr, dc->mrpct, ctx_w);
    }
    /* One synthetic row: the proxy (earlier content) plus every column's
     * border with its outer margins, through the margin-aware packer. The
     * reported x is already the BORDER x (the §7c.2 rule); the pack row tells
     * which columns sit side by side and which stack. */
    double wrow[RC_DEFER_COLS + 1], mrow[RC_DEFER_COLS + 1];
    double rrow[RC_DEFER_COLS + 1], xrow[RC_DEFER_COLS + 1];
    int srow[RC_DEFER_COLS + 1];
    size_t prow[RC_DEFER_COLS + 1];
    wrow[0] = ctx_w; mrow[0] = 0.0; rrow[0] = 0.0; srow[0] = 0;
    for (int c = 0; c < n; ++c) {
        wrow[c + 1] = border[c];
        mrow[c + 1] = oml[c];
        rrow[c + 1] = omr[c];
        srow[c + 1] = (d->col[c].side == CSS_FLOAT_RIGHT) ? 1 : 0;
    }
    size_t maxrow = 0;
    int pack_ok = (fx_float_pack_m(wrow, srow, mrow, rrow, (size_t)n + 1, ctx_w,
                                   0.0, xrow, prow) == FX_OK);
    if (pack_ok) {
        for (int c = 0; c < n; ++c) {
            if (prow[c + 1] > maxrow) maxrow = prow[c + 1];
        }
    }
    double base = (d->anchor_set ? d->anchor_top : s->cur_top);
    if (getenv("FREEDOM_DEFER_DEBUG") != NULL) {
        fprintf(stderr, "[defer] flush n=%d anchor=%s%.1f cur=%.1f ctxl=%.1f ctxw=%.1f keys=",
                n, d->anchor_set ? "" : "(unset)", base, s->cur_top,
                ctx_left, ctx_w);
        for (int c = 0; c < n; ++c) fprintf(stderr, "%d%s", d->col[c].key,
                                            (c + 1 < n) ? "," : "\n");
    }
    /* Pass 2: lay columns pack-row by pack-row, first-seen order within a
     * row. A later pack row starts below the earlier pack row's bottom. */
    double rowtop = base;
    for (size_t prr = 0; prr <= maxrow; ++prr) {
        double rowbot = rowtop;
        /* Within one pack row, narrow columns lay first: a pulled rail must
         * exist (as a float exclusion) before the stories flow beside it —
         * that is what shortens the story lines to the rail's edge exactly
         * like a sequential lone float would. Stable by first-seen order. */
        int order[RC_DEFER_COLS];
        int norder = 0;
        for (int pass = 0; pass < 2; ++pass) {
            for (int c = 0; c < n; ++c) {
                if (pack_ok && prow[c + 1] != prr) continue;
                int narrow = (border[c] < ctx_w) ? 1 : 0;
                if ((pass == 0) != (narrow != 0)) continue;
                order[norder++] = c;
            }
        }
        for (int oi = 0; oi < norder; ++oi) {
            int c = order[oi];
            rc_defer_col *dc = &d->col[c];
            double colx = pack_ok ? xrow[c + 1] : 0.0;
            double colw = border[c];
            if (colw < 1.0) colw = 1.0;
            /* Later fragments of an already-placed key stack beneath it. */
            double top = rowtop;
            for (int p = 0; p < d->np; ++p) {
                if (d->pkey[p] == dc->key && d->pbot[p] > top) top = d->pbot[p];
            }
            rc_state si;
            rc_state_reset(&si);
            si.bg_rgb = -1;
            /* The column's text wraps around floats the page already placed
             * (the rail beside the stories and vice versa): inherit the live
             * exclusions. Column-local lone floats stay inside (discarded
             * with si below — same as nested floats anywhere). */
            for (int fi = s->float_base; fi < s->nfloats; ++fi) {
                si.floats[si.nfloats] = s->floats[fi];
                si.floats[si.nfloats++].edge -= ctx_left + colx;
            }
            si.float_avail = colw;
            size_t sr = L->nrow, sbx = L->nbox;
            /* OOF static positions born inside this column are column-local
             * (the per-item shift above translated them that far); shift the
             * newly set ones into place with the column's rows and boxes. */
            const size_t coof0 = L->noof_log;
            int col_fbx = -1;
            for (int r = 0; r < dc->nr; ++r) {
                /* The range's common box (not _shared: si starts empty, so
                 * there is no open stack to keep — _shared would answer -1
                 * for single-group ranges and drop the wrapper context). */
                int whole = float_founder_box(doc, dc->rs[r], dc->re[r], dc->key);
                if (whole >= 0 && nested_stop(s, doc, whole, -1) == rd_box_at(doc, (size_t)whole)->parent_id) {
                    double gap = (r == 0 && s->prev_bottom > 0.0) ? s->prev_bottom : 0.0;
                    double h = layout_bfc(cr, w, L, doc, dc->rs[r], dc->re[r], dc->key, whole, colw,
                                          si.cur_top + gap, -1);
                    if (h >= 0.0) {
                        si.cur_top += gap + h;
                        continue;
                    }
                }
                int bbox = band_common_box(doc, dc->rs[r], dc->re[r]);
                if (r == 0) {
                    /* The band's top margin collapses with whatever flowed
                     * before (mirrors the main loop): without it the column
                     * starts gap-less where the inline band would not. */
                    double mt, mb;
                    block_margins(th, rd_at(doc, dc->rs[r]), colw, &mt, &mb);
                    si.pending_gap = bf_collapse(s->prev_bottom, mt);
                    (void)mb;
                }
                /* Open the band's shared context in the column (mirrors the
                 * main loop's reconcile before layout_float_band): that is
                 * what brings in wrapper boxes like the `.main-content`
                 * margin box, without which the column flows at full page
                 * width. Items open their own boxes below bbox inside. */
                /* The column IS the outermost founder's border box: its box (carried on
                 * the runs as float_obox, since the founder often owns no run of its own)
                 * fills the column instead of re-resolving its width and margins inside it
                 * -- `aside{float:left;width:320px;margin-left:-320px}` was pushed another
                 * 320px left and `width:30%` became 30% of its own column. */
                {
                    int fbx = -1;
                    for (size_t fk = dc->rs[r]; fk < dc->re[r] && fbx < 0; ++fk) {
                        const rd_block *fb = rd_at(doc, fk);
                        if (block_leaves_flow(doc, fb)) continue;
                        if (fb->float_oid == dc->key) fbx = fb->float_obox;
                        else if (fb->float_oid < 0 && fb->float_id == dc->key) fbx = fb->float_box;
                    }
                    if (fbx >= 0 && (size_t)fbx < rd_box_count(doc)) {
                        si.col_founder_set = 1;
                        si.col_founder_box = fbx;
                        col_fbx = fbx;
                    }
                }
                /* The shared context of a column is never INSIDE its founder: for a range of
                 * one run the common box is that run's own (a padded `a` in a `li`), and
                 * opening it here made the inner band apply its padding a second time. */
                {
                    const rd_block *f0 = rd_at(doc, dc->rs[r]);
                    int inner = f0->float_box;
                    if (col_fbx >= 0 && bbox >= 0 && inner >= 0 && inner != col_fbx &&
                        (bbox == inner ||
                         bt_in_subtree(doc->boxes, rd_box_count(doc), (size_t)inner, (size_t)bbox)))
                        bbox = col_fbx;
                    /* The same for the founder's own single run: the button alone in its float. */
                    else if (col_fbx >= 0 && inner == col_fbx && bbox >= 0 && bbox != col_fbx &&
                             dc->re[r] == dc->rs[r] + 1 && bbox == f0->block_id)
                        bbox = col_fbx;
                }
                if (bbox >= 0)
                    /* Boxes ALREADY OPEN on the parent state are what ctx_left/ctx_w (the
                     * column's context) were measured from: reopening them inside the column
                     * applied the page wrapper's padding twice (the story column came out 26px
                     * narrower than Firefox's). */
                    reconcile_boxes_below(cr, w, L, &si, th, doc, colw, bbox, dc->rs[r],
                                          nested_stop(s, doc, bbox, -1));
                else
                    reconcile_boxes(cr, w, L, &si, th, doc, colw, bbox, dc->rs[r]);
                /* Inner % resolves against the COLUMN width: it is the
                 * containing block, exactly as a nested flex container's
                 * would. */
                layout_float_band(cr, w, L, &si, th, colw, doc,
                                  dc->rs[r], dc->re[r], bbox, dc->key,
                                  dc->ml, dc->mlpct, dc->mr, dc->mrpct);
            }
            double col_h = si.cur_top;
            if (col_h < 0.0) col_h = 0.0;
            /* The lone-float path rewinds si.cur_top to the band top BY DESIGN
             * (following content flows BESIDE the float, not below it) — but
             * the column's content rows ARE in L. Measure the real bottom
             * from what was emitted, or every pulled column reads height 0
             * and the following content overlaps it. */
            for (size_t rr = sr; rr < L->nrow; ++rr) {
                double rb = L->rows[rr].top + L->rows[rr].height;
                if (rb > col_h) col_h = rb;
            }
            for (size_t bb = sbx; bb < L->nbox; ++bb) {
                double bx2 = L->boxes[bb].top + L->boxes[bb].h;
                if (bx2 > col_h) col_h = bx2;
            }
            /* A float is a block formatting context: its own box contains the floats
             * nested in it, so a founder box (`overflow:hidden` clips to it) reaches
             * the column's real bottom, not the zero its in-flow content left. */
            if (col_fbx >= 0 && (size_t)col_fbx < rd_box_count(doc) &&
                ov_box_clips(rd_box_at(doc, (size_t)col_fbx))) {
                for (size_t bb = sbx; bb < L->nbox; ++bb) {
                    if (L->boxes[bb].block_id != col_fbx) continue;
                    double need = col_h - L->boxes[bb].top;
                    if (L->boxes[bb].h < 1.0 && need > L->boxes[bb].h) L->boxes[bb].h = need;
                }
            }
            for (size_t rr = sr; rr < L->nrow; ++rr) {
                L->rows[rr].top += top;
                L->rows[rr].x_off += ctx_left + colx;
            }
            for (size_t bb = sbx; bb < L->nbox; ++bb) {
                L->boxes[bb].x += ctx_left + colx;
                L->boxes[bb].top += top;
            }
            oof_static_shift(L, coof0, ctx_left + colx, top);
            double bottom = top + col_h;
            if (getenv("FREEDOM_DEFER_DEBUG") != NULL)
                fprintf(stderr, "[defer] col key=%d row=%zu x=%.1f w=%.1f top=%.1f h=%.1f nr=%d\n",
                        dc->key, prr, colx, colw, top, col_h, dc->nr);
            if (d->np < RC_DEFER_COLS) {
                d->pkey[d->np] = dc->key;
                d->pbot[d->np] = bottom;
                d->np++;
            }
            if (bottom > s->cur_top) s->cur_top = bottom;
            if (bottom > rowbot) rowbot = bottom;
            /* Following content wraps below/around the pulled column (the
             * lone-float exclusion discipline, §7c: edges are OUTER/margin
             * edges, in the band context's coordinates). */
            if (s->nfloats < RC_FLOAT_MAX) {
                fx_float_rect *fr = &s->floats[s->nfloats++];
                fr->top = top;
                fr->bottom = bottom;
                fr->side = (dc->side == CSS_FLOAT_RIGHT) ? 1 : 0;
                fr->edge = ctx_left + ((fr->side == 1) ? (colx - oml[c])
                                                       : (colx + colw + omr[c]));
                s->float_depth = s->box_depth;
                s->float_avail = content_w;
            }
        }
        rowtop = rowbot;
    }
    /* Advance the anchor past what this flush placed: source-later columns
     * flushed separately (a footer float in its own band) belong below
     * full-width content, not at the container top. Columns OF this flush
     * already used the pre-advance anchor, so a rail sharing the flush with
     * its stories still lands beside story one. */
    if (d->anchor_set && s->cur_top > d->anchor_top) d->anchor_top = s->cur_top;
    d->n = 0;
}
