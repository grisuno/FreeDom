/*
 * bui_oof — out-of-flow and floats: positioned blocks (Stage 2), static positions,
 * float bands and deferred subtrees (spec/float.md, spec/box_engine.md).
 */

#define _GNU_SOURCE

#include "bui_shared.h"

/* The horizontal inset of a run that sits in no box. A negative margin belongs to a box, and the
 * one thing that places itself without opening one is a float, which already spent it. */
static double run_inset(int px, int pct, double avail_w) {
    double v = bx_lp_px(px, pct, avail_w);
    return (v > 0.0) ? v : 0.0;
}

static int defer_append(rc_defer *d, int key, int side,
                        int ml, int mlpct, int mr, int mrpct,
                        size_t start, size_t end);


/* Box path root..block_id via the box-def parent_id chain (root first), written into
 * out (bounded by RC_BOX_STACK_MAX). Returns the path length; block_id < 0 gives 0. */
static int box_path_of(const rd_doc *doc, int block_id, int *out) {
    int tmp[RC_BOX_STACK_MAX];
    int n = 0;
    for (int id = block_id; id >= 0 && n < RC_BOX_STACK_MAX; ) {
        tmp[n++] = id;
        const pv_box_def *d = rd_box_at(doc, (size_t)id);
        id = (d != NULL) ? d->parent_id : -1;
    }
    for (int a = 0; a < n; ++a) out[a] = tmp[n - 1 - a];  /* reverse to root..id */
    return n;
}

/* The innermost box that is an ancestor (or self) of EVERY block in [start, end), via
 * the longest common prefix of their box paths — the box a float band nests inside, so
 * a wrapping position:relative/background panel is opened in flow and paints its
 * background behind the columns. -1 when the blocks share no box (top-level band). */
/* Static position of an out-of-flow run met in the flow (CSS 2.1 10.3.7, 10.6.4): where a
 * `position:static` box would have started. Met on an OPEN line it sits on that line at the
 * pen (an inline-level `display:inline;position:absolute` byline beside its icon); met
 * between lines it sits below the content so far, at the context's left edge. */
void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w,
                          const pv_box_def *root, double *x, double *y) {
    double in_l, in_w;
    rc_box_context(s, content_w, &in_l, &in_w);
    (void)in_w;
    /* A block-level box met mid-line starts BELOW the open line, at the left edge: its
     * hypothetical static box is a block (CSS 2.1 10.3.7). gnu.org's `p.button` donate
     * row (absolute, after a centred headline) started at the headline's last pen x. */
    if (s->line_open && (root == NULL || root->oof_inline)) {
        *x = in_l + s->pen_x;
        *y = s->cur_top;
    } else {
        /* A block starts at its PARENT's content edge: a box still open on the stack
         * (the padded heading the text before it belongs to) is a sibling, not its
         * container. */
        for (int k = s->box_depth - 1; root != NULL && k >= 0; --k) {
            if (s->box_stack[k].block_id == root->parent_id) {
                in_l = s->box_stack[k].inner_left;
                break;
            }
        }
        *x = in_l;
        *y = s->cur_top + s->pending_gap + open_line_height(s, th);
    }
}

/* True when box `bid` is open on the flow's box stack. */
static int rc_box_is_open(const rc_state *s, int bid) {
    for (int k = s->box_depth - 1; k >= 0; --k)
        if (s->box_stack[k].block_id == bid) return 1;
    return 0;
}

const pv_cont_def *flex_container_of(const rd_doc *doc, int box) {
    for (size_t i = 0; box >= 0 && i < rd_cont_count(doc); ++i) {
        const pv_cont_def *c = rd_cont_at(doc, i);
        if (c != NULL && c->box_own && c->box_id == box && c->display == BX_DISPLAY_FLEX) return c;
    }
    return NULL;
}

void oof_static_note(rc_layout *L, size_t bid, double x, double y) {
    if (bid >= BT_MAX_POSITIONED || L->oof_static_set[bid]) return;
    L->oof_sx[bid] = x;
    L->oof_sy[bid] = y;
    L->oof_static_set[bid] = 1;
    if (L->noof_log < BT_MAX_POSITIONED) L->oof_log[L->noof_log++] = (unsigned short)bid;
}

void oof_static_shift(rc_layout *L, size_t from, double dx, double dy) {
    for (size_t i = from; i < L->noof_log; ++i) {
        L->oof_sx[L->oof_log[i]] += dx;
        L->oof_sy[L->oof_log[i]] += dy;
    }
}

/* An inline-block on `bid`'s chain is not open yet. */
static int opens_inline_block(const rc_state *s, const rd_doc *doc, int bid) {
    for (size_t guard = 0; bid >= 0 && guard <= rd_box_count(doc); ++guard) {
        const pv_box_def *d = rd_box_at(doc, (size_t)bid);
        if (d == NULL || rc_box_is_open(s, bid)) return 0;
        if (d->display == CSS_DISP_INLINE_BLOCK) return 1;
        bid = d->parent_id;
    }
    return 0;
}

/* The box a run's OUTERMOST float founder sits in (its parent box), or -2 when the
 * founder carries no box of its own and so says nothing about its wrapper. */
static int band_parent_box(const rd_doc *doc, const rd_block *bk) {
    int fb = (bk->float_oid >= 0) ? bk->float_obox : bk->float_box;
    if (fb < 0 || (size_t)fb >= rd_box_count(doc)) return -2;
    const pv_box_def *d = rd_box_at(doc, (size_t)fb);
    return (d != NULL) ? d->parent_id : -2;
}

static int band_common_box_ex(const rd_doc *doc, size_t start, size_t end, int skip_boxless) {
    /* A run that carries no box (a replaced element -- an icon <svg>/<img> -- has no
     * block_id of its own: it sits inside whatever is open) says nothing about the band's
     * shared context; counting it as an empty path erased the common box of the whole
     * band, and every column then re-opened the page's own wrapper (a body with padding)
     * inside itself at the float's width. */
    int common[RC_BOX_STACK_MAX];
    int ncommon = -1;
    for (size_t k = start; k < end; ++k) {
        const rd_block *bk = rd_at(doc, k);
        if (skip_boxless && bk->block_id < 0 &&
            (bk->kind == RD_IMAGE || bk->kind == RD_SVG || bk->kind == RD_VIDEO ||
             bk->kind == RD_INPUT))
            continue;
        if (ncommon < 0) { ncommon = box_path_of(doc, bk->block_id, common); continue; }
        int path[RC_BOX_STACK_MAX];
        int n = box_path_of(doc, bk->block_id, path);
        int m = 0;
        while (m < ncommon && m < n && common[m] == path[m]) ++m;
        ncommon = m;
        if (ncommon == 0) break;
    }
    return (ncommon > 0) ? common[ncommon - 1] : -1;
}

int band_common_box(const rd_doc *doc, size_t start, size_t end) {
    return band_common_box_ex(doc, start, end, 0);
}

/* The box a float band nests inside — the band's SHARED context, opened on the parent
 * state before the columns are flowed (spec/float.md §6b.1).
 *
 * band_common_box alone is wrong for a band of exactly ONE float: the innermost box
 * an ancestor-OR-SELF of a single block is that block's own box, so the float's own
 * background/padding was opened in the PARENT's coordinates -- a lone `float:right`
 * sidebar painted its box at the parent's left edge while its text packed right.
 *
 * With >= 2 distinct float_ids the common box is shared by two different floats, so it
 * is a genuine wrapper and stays on the parent state (that is what keeps a wrapping
 * position:relative panel painting behind the columns). With exactly one, every box
 * below the parent's already-open stack belongs to that float and must be opened
 * inside its column, so the shared context is the deepest box ALREADY OPEN on the
 * band's common path. A wrapper that also holds later non-floated content is still
 * opened -- by that content's own reconcile, like any other block's box. */
int band_shared_box(const rd_doc *doc, const rc_state *s,
                           size_t start, size_t end) {
    int first = rd_at(doc, start)->float_id;
    for (size_t k = start + 1; k < end; ++k) {
        if (rd_at(doc, k)->float_id != first) {
            return band_common_box_ex(doc, start, end, 1);
        }
    }
    int common[RC_BOX_STACK_MAX];
    int ncommon = box_path_of(doc, rd_at(doc, start)->block_id, common);
    for (size_t k = start + 1; k < end && ncommon > 0; ++k) {
        int path[RC_BOX_STACK_MAX];
        int n = box_path_of(doc, rd_at(doc, k)->block_id, path);
        int m = 0;
        while (m < ncommon && m < n && common[m] == path[m]) ++m;
        ncommon = m;
    }
    /* A float that owns a box of its own sits INSIDE its wrapper: the boxes above the
     * founder's are the float's containing block chain (CSS 2.1 10.1), so they are the
     * band's shared context and are opened at the band level, before the column. Opened
     * inside the column instead, a `div{width:600px}` holding one `float:right` box was
     * measured against the page: the float landed at the page's right edge, outside its
     * parent, and the parent's box took the column's width (lobste.rs' 30px vote column
     * came out 20px with its story wrappers opened twice). Only when the founder has no
     * box to mark where the float begins does the old rule (the deepest box already
     * open) apply. */
    int fb = rd_at(doc, start)->float_box;
    if (fb >= 0) {
        for (int i = 1; i < ncommon; ++i)
            if (common[i] == fb) return common[i - 1];
    }
    int keep = -1;
    for (int i = 0; i < ncommon && i < s->box_depth; ++i) {
        if (s->box_stack[i].block_id != common[i]) break;
        keep = common[i];
    }
    return keep;
}

/* Lays a float band [start, end) — a maximal run of blocks each with float_id >= 0 —
 * side by side inside the current box context (spec/float.md). Blocks are grouped by
 * float_id into items (document order); each item's width is its author box_w (px or
 * % via bx_width_cap, Hito 32), and width-less items split the leftover evenly;
 * left/right sides pack via fx_float_pack_wrap: an item that no longer fits opens a
 * NEW band row (spec/float.md §7b), so consecutive full-width floats stack. Each
 * item's blocks flow into its column (a fresh sub-state, like the flex per-item
 * pass); the band height is the sum over rows of each row's tallest column.
 * Structure, applied by default. */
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
static int defer_key_block(const rd_block *bk) {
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
static int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end,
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
        if (all_complete && !earlier && !nested_only) return -1;
        /* Founders made only of floats, all whole in this band, with no negative leading
         * margin: nothing to pull up beside (CSS 2.1 9.5.1 rule 5 -- a float's top is never
         * above an earlier block). They still lay out as columns -- the inline band path
         * does not nest -- but at the pen. */
        d->flush_now = (all_complete && nested_only && !neg_lead && d->n == 0);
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
static double float_group_pref_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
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
                   : measure_item_content_w(cr, w, th, doc, k, e)
                     + ((fbx0 >= 0) ? item_inner_inset(doc, k, e, fbx0) : 0.0);
        if (seg > pref) pref = seg;
        k = e;
    }
    return pref;
}

/* The border+padding a floated founder's box adds around its content: the shrink-to-fit
 * width is the founder's BORDER box (CSS 2.1 10.3.5), so these sit outside the measured
 * content. 0 when the founder has no box of its own. */
static double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w) {
    if (float_box < 0 || (size_t)float_box >= rd_box_count(doc)) return 0.0;
    const pv_box_def *fd = rd_box_at(doc, (size_t)float_box);
    if (fd == NULL) return 0.0;
    return box_pad_px(fd->pad_l, fd->pad_l_pct, ctx_w)
         + box_pad_px(fd->pad_r, fd->pad_r_pct, ctx_w)
         + box_edge_px(fd->bord_lw) + box_edge_px(fd->bord_rw);
}

/* Shrink-to-fit width of an outer float whose content is ONLY floats (a `ul{float:right}`
 * holding `li{float:left}` items -- every Bootstrap 3 navbar): CSS 2.1 10.3.5 gives the
 * founder's border box = its edges + the max-content of the floats it holds, which sit side
 * by side, so their outer widths add up. 0 = not that shape (direct in-flow content, a `%`
 * width that would resolve against the answer itself, a founder that is not known): the
 * caller keeps the full-width column. */
static double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
                                 const rd_doc *doc, const rc_defer_col *dc, double ctx_w) {
    double sum = 0.0, direct = 0.0;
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
                /* The founder's own in-flow content (often only a clearfix `::before`
                 * of `content:" "`) shares its lines with the floats: as wide as the
                 * widest of it, never added to them. */
                double dw = float_group_pref_w(cr, w, th, doc, k, e, ctx_w);
                if (dw > direct) direct = dw;
            } else {
                double gw = (bk->float_w > 0)
                          ? (double)bk->float_w
                          : float_group_pref_w(cr, w, th, doc, k, e, ctx_w)
                            + float_founder_edges(doc, bk->float_box, ctx_w);
                if (getenv("FREEDOM_DEFER_DEBUG") != NULL)
                    fprintf(stderr, "[stf] key=%d group k=[%zu,%zu) w=%.1f\n", dc->key, k, e, gw);
                sum += gw + (double)bk->float_ml + (double)bk->float_mr;
                ++nfloats;
            }
            k = e;
        }
    }
    if (nfloats == 0 || sum <= 0.0) return 0.0;
    if (direct > sum) sum = direct;
    /* Rounded up: a float exactly as wide as its content must not wrap its last item to a
     * new band row over a sub-pixel of text measurement. */
    return ceil(sum + float_founder_edges(doc, obox, ctx_w));
}

/* Whether the declared width a float's run carries was declared inside the float: the run inherits
 * the nearest one, and the width of a block AROUND the float (`.bar{width:300px}` holding
 * `.x{float:right}`) is its available width, not its own. */
static int run_width_in_float(const rd_doc *doc, const rd_block *b) {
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
static void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L,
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
                    double t = bx_width_cap(bb->float_w, bb->float_w_pct, ctx_w);
                    if (t > fw) fw = t;
                } else if (bb->float_oid == dc->key) {
                    /* A founder with no run of its own (a `nav{float:right;width:30%}`
                     * holding only floated children) still declares its width: the
                     * nested runs carry it. Without it the column took the whole
                     * context and its children resolved their `%` against the page. */
                    double t = bx_width_cap(bb->float_ow, bb->float_ow_pct, ctx_w);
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
            border[c] = fw;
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
            memset(&si, 0, sizeof si);
            si.bg_rgb = -1;
            /* The column's text wraps around floats the page already placed
             * (the rail beside the stories and vice versa): inherit the live
             * exclusions. Column-local lone floats stay inside (discarded
             * with si below — same as nested floats anywhere). */
            si.nfloats = s->nfloats;
            for (int fi = 0; fi < s->nfloats; ++fi) si.floats[fi] = s->floats[fi];
            si.float_depth = s->float_depth;
            si.float_avail = s->float_avail;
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
                fr->edge = (fr->side == 1) ? (colx - oml[c])
                                           : (colx + colw + omr[c]);
                s->float_depth = s->box_depth;
                s->float_avail = ctx_w;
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
void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L,
                              rc_state *s, const ui_theme *th, double content_w,
                              const rd_doc *doc, size_t start, size_t end,
                              int band_box, int founder_key,
                              int fml, int fmlpct, int fmr, int fmrpct) {
    flush_line(L, s, th);
    double ctx_left, ctx_w;
    rc_box_context(s, content_w, &ctx_left, &ctx_w);
    if (ctx_w < 1.0) ctx_w = 1.0;
    /* band_box (from band_shared_box, computed by the caller BEFORE its reconcile
     * opened it) is the band's shared context: boxes at or above it are already open
     * on the parent state, so per-column reconciliation stops there and only boxes
     * strictly inside a column are opened for that column. A lone float's own box is
     * NOT shared and therefore belongs to the column (spec/float.md §6b.1). */

    /* Group consecutive blocks by float_id into items (one floated element = one item). */
    size_t gstart[BT_MAX_CHILDREN + 1];
    size_t g = 0;
    int grp_overflow = 0;
    {
        int prev_fid = -1, have = 0;
        for (size_t k = start; k < end; ++k) {
            const rd_block *bk = rd_at(doc, k);
            /* Out-of-flow blocks ride no column (spec/float.md §7c.5): skip
             * them without touching the grouping state, so flanking same-id
             * groups merge across an absolute bubble instead of splitting. */
            if (block_leaves_flow(doc, bk)) continue;
            if (!have || bk->float_id != prev_fid) {
                if (g >= BT_MAX_CHILDREN) { grp_overflow = 1; break; }
                gstart[g++] = k;
            }
            prev_fid = bk->float_id; have = 1;
        }
        gstart[g] = end;
    }
    if (g == 0 || grp_overflow) {  /* too many items: degrade to plain vertical flow */
        for (size_t k = start; k < end; ++k) {
            const rd_block *bk = rd_at(doc, k);
            if (block_leaves_flow(doc, bk)) continue;
            if (bk->block_break) flush_line(L, s, th);
            s->bg_rgb = (!w->force_theme) ? bk->bg_rgb : -1;
            s->bg_inline = bk->bg_inline;
            flow_text_block(cr, w, L, s, th, bk, ctx_w);
        }
        return;
    }

    double base_top = s->cur_top + s->pending_gap;
    s->pending_gap = 0;

    /* Item widths + sides: explicit author width (px or % of the band context,
     * Hito 32) wins; width-less items split the leftover evenly. */
    double width[BT_MAX_CHILDREN];
    int    side[BT_MAX_CHILDREN];
    double outx[BT_MAX_CHILDREN];
    size_t outrow[BT_MAX_CHILDREN];
    double explicit_sum = 0.0;
    double inner_floor_j[BT_MAX_CHILDREN];
    double quant[BT_MAX_CHILDREN];   /* per-mille storage error of a % width (§7c.2b) */
    size_t nfree = 0;
    for (size_t j = 0; j < g; ++j) {
        const rd_block *bk = rd_at(doc, gstart[j]);
        side[j] = (bk->float_side == CSS_FLOAT_RIGHT) ? 1 : 0;
        quant[j] = 0.0;
        /* The floated element's width may sit on ANY block that inherited its float
         * membership, not the group's first block: a `.grid_24` article carries
         * width:99.8% on its body <p>, while its <header>/<h2> lead the group with no
         * width of their own. Read from only the first block and the whole column is
         * mistaken for width-less and split evenly -- N grid rows collapse into N thin
         * side-by-side columns (the slashdot main-content/rail collapse). Take the
         * WIDEST cap in the group: that is the floated element's own box, since nested
         * blocks resolve to narrower ancestors. */
        double capw = 0.0;
        double founder_cap = 0.0;   /* the floated element's OWN declared width */
        for (size_t k = gstart[j]; k < gstart[j + 1]; ++k) {
            const rd_block *bb = rd_at(doc, k);
            /* Out-of-flow blocks size nothing in flow (spec/float.md §7c.5):
             * a wide abspos badge must not become the column's width. */
            if (block_leaves_flow(doc, bb)) continue;
            /* A NESTED float's `%` is a share of its containing float, which the run
             * carries (float_ow): `nav{float:right;width:30%}` holding `form{float:left;
             * width:50%}` is 150px of a 1000px band, not 500. */
            double wbasis = ctx_w;
            if (bb->float_oid >= 0 && bb->float_oid != bb->float_id &&
                founder_key != bb->float_oid) {   /* inside the outer's own column ctx_w IS it */
                double ow = bx_width_cap(bb->float_ow, bb->float_ow_pct, ctx_w);
                if (ow > 0.0) wbasis = ow;
            }
            /* Only a DECLARED width sizes a float; a max-width alone is a ceiling on
             * its shrink-to-fit width (CSS 2.1 10.4), never a floor: an icon button
             * `float:right; max-width:28em` is as wide as its icon, not 448px. */
            double c = (run_width_in_float(doc, bb) &&
                        bx_width_cap(bb->box_w, bb->box_w_pct, wbasis) > 0.0)
                       ? run_width_cap(bb, wbasis) : 0.0;
            /* The founder's own declared width travels on its runs even when the
             * founder has no text of its own (a `nav{float:left;width:70%}` whose
             * content is a list): without it the float looked width-less and
             * shrink-wrapped, and every ancestor wrapper shrank with it. */
            double fc = bx_width_cap(bb->float_w, bb->float_w_pct, wbasis);
            if (fc > founder_cap) founder_cap = fc;
            if (fc > c) c = fc;
            if (c > capw) {
                capw = c;
                quant[j] = (c == fc ? bb->float_w_pct : bb->box_w_pct) != 0 ? 0.0005 * wbasis : 0.0;
            }
        }
        /* Among SEVERAL floats a founder that declares no width is `width:auto` whatever
         * its descendants declare (an inline-block icon `width:12px` is not the nav's
         * width): it shrinks to fit, and the inner width is only a floor of its content.
         * The lone-float case below applies the same rule. */
        inner_floor_j[j] = 0.0;
        if (g >= 2 && founder_cap <= 0.0 && capw > 0.0) {
            inner_floor_j[j] = capw;
            capw = 0.0;
        }
        width[j] = (capw > 0.0) ? capw : -1.0;
        if (width[j] > 0.0) explicit_sum += width[j]; else ++nfree;
    }
    /* A float with `width: auto` SHRINKS TO FIT its content (CSS 2.1 10.3.5:
     * shrink-to-fit = min(max(preferred minimum, available), preferred)). Only
     * when a LONE auto float would otherwise be handed the whole band -- which
     * is what made a wikipedia thumbnail (a 250px image and its caption, no
     * declared width) span the full column and push the whole article below it
     * instead of letting the text wrap beside.
     *
     * With several items the even split stays: that is the two-column era
     * layout (Slashdot, 960.gs), where the columns DO carry declared widths and
     * the split only catches the leftovers. */
    /* A LONE float whose founder declares no width of its own is `width:auto`
     * whatever its descendants declare: a cap found on its runs belongs to some
     * inner box (`.loc{width:80px}` in a list), never to the float. It shrinks
     * to fit, and that inner width is only a floor of its content. */
    double inner_floor = 0.0;
    int founder_box = -1;
    if (g == 1 && nfree == 0) {
        const rd_block *f0 = rd_at(doc, gstart[0]);
        if (f0 != NULL && f0->float_side != 0 && f0->float_w <= 0 && f0->float_w_pct <= 0) {
            inner_floor = width[0];
            explicit_sum -= width[0];
            width[0] = -1.0;
            nfree = 1;
        }
    }
    if (g == 1 && nfree == 1) {
        /* A `display: table-caption` child is NOT part of the table's width
         * calculation (CSS 2.1 17.4/17.5.2): the caption is laid out AT the
         * table's used width, so measuring it would let a long caption decide
         * how wide the picture is. That is exactly the wikipedia thumbnail --
         * `figure{display:table;float:right}` with
         * `figcaption{display:table-caption}` -- whose caption sentence is far
         * wider than the 250px image it describes. */
        /* A flex/grid container inside the float is ONE line of its items side
         * by side (nested_cont_basis): measuring its runs as flowing text strung
         * every list row of a `li{display:flex}` list into one 400px line. */
        double pref = float_group_pref_w(cr, w, th, doc, gstart[0], gstart[1], ctx_w);
        if (pref < inner_floor) pref = inner_floor;
        /* The column is the founder's BORDER box: its own padding and border
         * wrap the content, and its max-width (resolved against the float's
         * containing block, not the column) caps the result (CSS 2.1 10.4). */
        if (inner_floor > 0.0 || nfree == 1) {
            const rd_block *fb0 = rd_at(doc, gstart[0]);
            founder_box = (fb0 != NULL && fb0->float_box >= 0 &&
                           (size_t)fb0->float_box < rd_box_count(doc)) ? fb0->float_box : -1;
            const pv_box_def *fd = (founder_box >= 0) ? rd_box_at(doc, (size_t)founder_box) : NULL;
            if (fd != NULL && pref > 0.0) {
                double edges = box_pad_px(fd->pad_l, fd->pad_l_pct, ctx_w)
                             + box_pad_px(fd->pad_r, fd->pad_r_pct, ctx_w)
                             + box_edge_px(fd->bord_lw) + box_edge_px(fd->bord_rw);
                pref += edges;
                double cap = bx_width_cap(fd->box_mw, fd->box_mw_pct, ctx_w);
                if (cap > 0.0 && pref > cap) pref = cap;
            }
        }
        if (pref > 0.0 && pref < ctx_w) {
            width[0] = pref;
            explicit_sum += pref;
            nfree = 0;
        }
    }
    /* Several floats: each `width:auto` one shrinks to ITS OWN content (CSS 2.1 10.3.5), border
     * box included; the even split below only catches what has no content to measure. An
     * empty float (a padded spacer) is as wide as its own padding and border, never a share
     * of the band. */
    if (g >= 2) {
        for (size_t j = 0; j < g; ++j) {
            if (width[j] >= 0.0) continue;
            const rd_block *fj = rd_at(doc, gstart[j]);
            double pref = float_group_pref_w(cr, w, th, doc, gstart[j], gstart[j + 1], ctx_w);
            if (pref < inner_floor_j[j]) pref = inner_floor_j[j];
            int fbx = (fj != NULL && fj->float_box >= 0 &&
                       (size_t)fj->float_box < rd_box_count(doc)) ? fj->float_box : -1;
            const pv_box_def *fd = (fbx >= 0) ? rd_box_at(doc, (size_t)fbx) : NULL;
            double edges = float_founder_edges(doc, fbx, ctx_w);
            double wj = pref + edges;
                if (fd != NULL && wj > 0.0) {
                double cap = bx_width_cap(fd->box_mw, fd->box_mw_pct, ctx_w);
                if (cap > 0.0 && wj > cap) wj = cap;
            }
            if (wj < 1.0) wj = 1.0;
            /* The available width is the containing block's, not what the floats before it left: one
             * that no longer fits beside them moves down whole (CSS 2.1 9.5.1). */
            double room = ctx_w - fmax(0.0, bx_lp_px(fj->float_ml, fj->float_ml_pct, ctx_w))
                                - fmax(0.0, bx_lp_px(fj->float_mr, fj->float_mr_pct, ctx_w));
            if (wj > room && room >= 1.0) wj = room;
            width[j] = wj;
            explicit_sum += wj;
            --nfree;
        }
    }
    double leftover = ctx_w - explicit_sum;
    double share = (nfree > 0) ? (leftover / (double)nfree) : 0.0;
    if (share < 1.0) share = 1.0;
    for (size_t j = 0; j < g; ++j) if (width[j] < 0.0) width[j] = share;

    /* The float FOUNDER's own margins (spec/float.md §7c.1), read from each
     * item's first block: the packer positions outer (margin) boxes, so a
     * negative margin narrows the slot (the holy-grail pull-up) and a positive
     * one widens it (CSS 2.1 §9.5). % halves resolve against the band width —
     * the same basis every other horizontal % uses. All zero on pages without
     * float margins, which reduces exactly to the old packing.
     *
     * Inside a deferred column the founder's own item packs margin-free, but
     * only when it is the band's SOLE item: the flush already spent those
     * margins placing the column at its border x, so spending them again
     * would double-count (spec/float.md §7d.6: the rail at 360 instead of
     * 680). With siblings the margins place items relatively and stay.
     * Founder-direct means the item's group id IS the column key; nested
     * items (their own id under the key) keep their own margins for relative
     * placement. */
    double fmls[BT_MAX_CHILDREN];
    double fmrs[BT_MAX_CHILDREN];
    for (size_t j = 0; j < g; ++j) {
        const rd_block *bf = rd_at(doc, gstart[j]);
        /* Founder-direct: the band's sole item IS the founder's own level
         * (its group id is the key), so its margins are the founder's,
         * already spent placing the column. Nested items (their own id
         * under the key's oid) keep their own margins for relative
         * placement. */
        int is_founder = (founder_key >= 0 && bf->float_id == founder_key);
        int eml = bf->float_ml - (is_founder ? fml : 0);
        int emlp = bf->float_ml_pct - (is_founder ? fmlpct : 0);
        int emr = bf->float_mr - (is_founder ? fmr : 0);
        int emrp = bf->float_mr_pct - (is_founder ? fmrpct : 0);
        fmls[j] = bx_lp_px(eml, emlp, ctx_w);
        fmrs[j] = bx_lp_px(emr, emrp, ctx_w);
    }

    /* Greedy row wrap (Hito 32): an item that no longer fits opens a new band
     * row -- consecutive full-width floats (.grid_24) stack instead of cramming.
     * Margin-aware (spec/float.md §7c.2): outx is the BORDER x, already shifted
     * by the signed left margin, so the column translation below needs no change. */
    if (fx_float_pack_mq(width, side, fmls, fmrs, quant, g, ctx_w, 0.0, outx, outrow) != FX_OK) {
        for (size_t k = start; k < end; ++k) {
            if (block_leaves_flow(doc, rd_at(doc, k))) continue;
            flow_text_block(cr, w, L, s, th, rd_at(doc, k), ctx_w);
        }
        return;
    }

    /* Flow each item into its column, then translate its rows to the column rect.
     * Band rows stack: a row's top is the summed height of the rows above it and
     * its height is its tallest column (items arrive in document order, so row
     * indices are non-decreasing). */
    double row_top = 0.0;
    double row_h = 0.0;
    size_t cur_row = 0;
    for (size_t j = 0; j < g; ++j) {
        if (outrow[j] != cur_row) {
            row_top += row_h;
            row_h = 0.0;
            cur_row = outrow[j];
        }
        rc_state si;
        memset(&si, 0, sizeof si);
        double cw = (width[j] < 1.0) ? 1.0 : width[j];
        si.bg_w = cw;
        if (founder_box >= 0 && g == 1) {
            si.col_founder_set = 1;
            si.col_founder_box = founder_box;
        } else {
            /* Every column of a multi-float band is its own float's border box: the
             * float's declared width (`width:70%`) sized the COLUMN, so the box it
             * owns fills that column. Resolving the same percentage again inside it
             * made two side-by-side floats 49% and 9% wide instead of 70% and 30%. */
            const rd_block *fj = rd_at(doc, gstart[j]);
            const pv_box_def *fjd = (fj->float_box >= 0 && (size_t)fj->float_box < rd_box_count(doc))
                                    ? rd_box_at(doc, (size_t)fj->float_box) : NULL;
            /* Declared width or not: the band already sized this column (the declared width,
             * or the shrink-to-fit of its content), so the founder's box fills it. Measuring an
             * inline-block founder's content AGAIN inside the column came out 40px narrower
             * than the column that was sized for it. */
            if (fjd != NULL && fj->float_id >= 0) {
                si.col_founder_set = 1;
                si.col_founder_box = fj->float_box;
            }
        }
        /* A float nested in a deferred column opens that column's founder too (float_item_stop). */
        {
            const rd_block *fj = rd_at(doc, gstart[j]);
            si.col_outer_set = float_in_pulled_column(fj, founder_key);
            si.col_outer_box = si.col_outer_set ? fj->float_obox : -1;
        }
        size_t sr = L->nrow;
        size_t sbx = L->nbox;
        /* OOF static positions recorded while flowing this item (below and
         * inside layout_container) are column-local; the item shift below
         * translates them exactly like rows and boxes. Snapshot which were
         * already set so only this item's are shifted. */
        const size_t oof0 = L->noof_log;
        for (size_t k = gstart[j]; k < gstart[j + 1]; ++k) {
            const rd_block *bk = rd_at(doc, k);
            /* Out-of-flow blocks are placed by the positioner, never in flow
             * (spec/float.md §7c.5): skip them here as the main loop does, or a
             * positioned badge inside a float column paints twice (here and in
             * Stage 2). Mirrors the grouping skip above, same predicate. */
            if (block_leaves_flow(doc, bk)) {
                /* Static position for Stage 2, recorded here at the
                 * column-local pen (mirrors layout_container's grouping):
                 * without it an abspos box inside a float column keeps the
                 * (0,0) default and paints at the page origin (the story
                 * "Posted by" bars lived at 0,0 under the title). */
                int oroot = bt_oof_root(doc->boxes, rd_box_count(doc),
                                        bk->block_id);
                size_t sbid = (size_t)oroot;
                if (sbid < BT_MAX_POSITIONED && !L->oof_static_set[sbid]) {
                    double ox, oy;
                    oof_static_xy(&si, th, cw, rd_box_at(doc, sbid), &ox, &oy);
                    oof_static_note(L, sbid, ox, oy);
                    if (getenv("FREEDOM_DEFER_DEBUG") != NULL)
                        fprintf(stderr, "[oof] band item: box=%d si_top=%.1f k=%zu fid=%d txt='%.30s'\n",
                                (int)sbid, si.cur_top, k, bk->float_id,
                                (bk->text != NULL) ? bk->text : "(null)");
                }
                continue;
            }
            /* A flex/grid container nested INSIDE this float column (e.g. a data
             * table in slashdot's floated story body) is laid out by the grid/flex
             * engine at the COLUMN width, exactly as the top-level loop does. Without
             * it every container run flows as its own text line, so a 2-column table
             * collapses to a 1-column vertical list (CSS 17.5: a table is a block
             * formatting context inside the float, not a stack of anonymous lines).
             * Column-local coordinates: the row/box shift below translates the whole
             * column into place. The run range is bounded by this float item's blocks
             * ([gstart[j], gstart[j+1])), so it never crosses a column boundary. */
            int fbx = rd_at(doc, gstart[j])->float_box;
            int rootc = (bk->cont_id >= 0 &&
                         (bk->cont_display == BX_DISPLAY_FLEX ||
                          bk->cont_display == BX_DISPLAY_GRID))
                      ? root_cont_in(doc, bk->cont_id, fbx) : -1;
            if (rootc >= 0) {
                size_t ce = k + 1;
                while (ce < gstart[j + 1]) {
                    const rd_block *bce = rd_at(doc, ce);
                    if (block_leaves_flow(doc, bce)) { ++ce; continue; }
                    if (bce->cont_id < 0 || root_cont_in(doc, bce->cont_id, fbx) != rootc)
                        break;
                    ++ce;
                }
                if (k > gstart[j]) flush_line(L, &si, th);
                leave_inline_box(L, &si, doc, bk->block_id);
                {
                    int cbx = container_box_of(doc, k, ce, rootc);
                    reconcile_boxes_below(cr, w, L, &si, th, doc, cw, cbx, k,
                                          float_item_stop(doc, bk, founder_key,
                                                          nested_stop(s, doc, cbx, band_box)));
                }
                double cin_l, cin_w;
                rc_box_context(&si, cw, &cin_l, &cin_w);
                si.indent_px = cin_l;
                layout_container(cr, w, L, &si, th, cin_l, cin_w, doc, k, ce, rootc);
                si.indent_px = 0.0;
                k = ce - 1;  /* the loop's ++k moves past the container */
                continue;
            }
            if (k > gstart[j] && bk->block_break) flush_line(L, &si, th);
            /* Open the decorated boxes that live INSIDE this column (a story <h2>
             * whose padding turns its teal background into a box) in column-local
             * coordinates, exactly as the flex per-item pass does. stop_at is the
             * band's common box so ancestors shared by every column are not reopened
             * per column. Without this the header box is never created, so its bar
             * never paints and its white-on-teal title reads white-on-white. */
            leave_inline_box(L, &si, doc, bk->block_id);
            reconcile_boxes_below(cr, w, L, &si, th, doc, cw, bk->block_id, k,
                                  float_item_stop(doc, bk, founder_key,
                                                  nested_stop(s, doc, bk->block_id, band_box)));
            /* A float is a block formatting context: the blocks inside its column
             * collapse their vertical margins as in the main flow (CSS 2.1 8.3.1);
             * the column's first run carries the founder's own, placed by the band. */
            if (k > gstart[j] && bk->block_break && !(bk->br_line & PV_BR_CONT)) {
                double bmt, bmb;
                block_margins(th, bk, cw, &bmt, &bmb);
                si.pending_gap = bf_collapse(si.prev_bottom, bmt);
                si.prev_bottom = bmb;
            }
            si.bg_rgb = (!w->force_theme) ? bk->bg_rgb : -1;
            si.bg_inline = bk->bg_inline;
            /* Column content width (spec/float.md §7c.3): the flat-path rule —
             * inside an open box the box's inner width (the block's own width
             * cap and margin:0 auto centring still apply, insets would
             * double-count the box's), at column top level the block's own
             * bx_place. With no inner boxes and no author caps this answers
             * the raw column width, byte-identical to before. */
            double flow_w = cw;
            /* The founder's own text fills the column: the float's declared width
             * already sized it (see col_founder_set), so it is not a cap again. */
            int fills_column = (si.col_founder_set && bk->block_id == si.col_founder_box);
            {
                double base_l = (double)bk->indent * UI_LIST_INDENT;
                if (si.box_depth > 0) {
                    double in_l, in_w;
                    rc_box_context(&si, cw, &in_l, &in_w);
                    double avail_in = in_w - base_l;
                    if (avail_in < 1.0) avail_in = 1.0;
                    bx_hplace hp_in = bx_place(0.0, 0.0,
                                               fills_column ? 0.0 : run_width_cap(bk, avail_in),
                                               bk->box_center, avail_in);
                    si.indent_px = in_l + base_l + hp_in.x_off;
                    si.bg_w = hp_in.content_w;
                    flow_w = hp_in.content_w;
                } else {
                    double avail_w = cw - base_l;
                    if (avail_w < 1.0) avail_w = 1.0;
                    bx_hplace hp = bx_place(run_inset(bk->box_l, bk->box_l_pct, avail_w),
                                            run_inset(bk->box_r, bk->box_r_pct, avail_w),
                                            fills_column ? 0.0 : run_width_cap(bk, avail_w),
                                            bk->box_center, avail_w);
                    si.indent_px = base_l + hp.x_off;
                    si.bg_w = hp.content_w;
                    flow_w = hp.content_w;
                }
                if (flow_w < 1.0) flow_w = 1.0;
            }
            flow_nested_block(cr, w, L, &si, th, doc, k, gstart[j + 1], flow_w);
        }
        close_all_boxes(L, &si, th);
        flush_line(L, &si, th);
        /* ...and the last block's bottom margin stays inside the float. */
        if (si.prev_bottom > 0.0) si.cur_top += si.prev_bottom;
        if (si.cur_top > row_h) row_h = si.cur_top;
        for (size_t r = sr; r < L->nrow; ++r) {
            L->rows[r].top += base_top + row_top;
            /* ADD, not assign: a plain flowed row is emitted at column-local x_off 0
             * (indent_px is 0 in a column), so += matches the old assignment; a row
             * from a nested flex/grid container carries its per-column x_off (grid
             * column position), which must be preserved and translated, not clobbered.
             * Symmetric with the box shift below (which already uses +=). */
            L->rows[r].x_off += ctx_left + outx[j];
        }
        /* Decorated boxes born in this column (an <h2> whose padding makes its teal
         * background a box, not a row band) carry column-relative coordinates; shift
         * them to the column rect exactly as the flex per-item pass does, or they paint
         * at the page origin / vanish (slashdot story headers). Plain backgrounds ride
         * the row band above and are already placed. */
        for (size_t b = sbx; b < L->nbox; ++b) {
            L->boxes[b].x   += ctx_left + outx[j];
            L->boxes[b].top += base_top + row_top;
        }
        /* OOF static positions born while flowing this item (above and inside
         * layout_container) are column-local: shift the newly set ones by this
         * item's delta, exactly like its rows and boxes. */
        oof_static_shift(L, oof0, ctx_left + outx[j], base_top + row_top);
    }
    /* A single float on a single row must NOT push the following content down: it
     * shortens the line boxes beside it (CSS 2.1 §9.5). Register the exclusion and
     * leave cur_top at the band's top, so the next paragraph flows alongside and
     * widens again below the float. Multi-item / multi-row bands keep advancing
     * exactly as before, which is what keeps the two-column era layout (Slashdot,
     * 960.gs) byte-identical. spec/float.md §6b.3. */
    if (g == 1 && cur_row == 0 && row_h > 0.0 && s->nfloats < RC_FLOAT_MAX) {
        fx_float_rect *fr = &s->floats[s->nfloats++];
        fr->top    = base_top;
        fr->bottom = base_top + row_h;
        /* The INNER edge the float steals, in the band context's coordinates: past
         * its right side for a left float, its left side for a right float. Those
         * are OUTER (margin) edges (fx_float_rect contract): outx is the border x,
         * so the right outer edge adds the right margin and the left outer edge
         * takes back the left one. Zero margins answer exactly the old formula. */
        fr->edge   = (side[0] == 1) ? outx[0] - fmls[0]
                                    : outx[0] + width[0] + fmrs[0];
        fr->side   = side[0];
        s->float_depth = s->box_depth;
        s->float_avail = ctx_w;
        s->cur_top = base_top;
    } else {
        s->cur_top = base_top + row_top + row_h;
    }
}

/* True iff every in-flow run of [i, j) belongs to float `fid` and at least one of
 * them carries text. A container with no in-flow text (a floated flex box whose
 * children are all absolute) keeps the container path: the band would place such
 * floats side by side past a `<br style="clear:both">`, whose clear this engine
 * does not carry yet (WPT flex-abspos-staticpos-*). */
static int runs_share_float(const rd_doc *doc, size_t i, size_t j, int fid) {
    int text = 0;
    for (size_t k = i; k < j; ++k) {
        const rd_block *bk = rd_at(doc, k);
        if (block_leaves_flow(doc, bk)) continue;
        if (bk->float_id != fid) return 0;
        /* Content is text or a sized atom: an icon-and-caret toggle (two empty
         * inline-blocks in a flex `a`) is still the float's whole content. */
        if ((bk->text != NULL && bk->text[0] != '\0') || empty_atom_outer_w(doc, bk) > 0.0)
            text = 1;
    }
    return text;
}

void layout_doc(cairo_t *cr, const browser_window *w, double content_w,
                       rc_layout *L) {
    const rd_doc *doc = w->doc;
    const ui_theme *th = &w->theme;
    memset(L, 0, sizeof *L);
    rc_state s;
    memset(&s, 0, sizeof s);
    s.bg_rgb = -1;  /* 0 is opaque black; no background until a block sets one */
    /* s.box_depth starts 0 (memset): no open box -> default flat flow. */
    /* The root top inset (UA body margin, rd_doc.root_m) is a margin left behind
     * above the first block: it collapses with that block's own margin-top
     * (CSS 2.1 8.3.1; the body has no border or padding of its own here). */
    s.prev_bottom = (double)doc->root_m[0];
    /* Pull-up pre-pass (spec/float.md §7d.2): the set of outermost float
     * founder ids in the whole document. A band whose groups name one of
     * these — directly (its own id) or via float_oid — belongs to that outer
     * column and defers instead of laying out inline. Empty on pages without
     * nested floats: every band takes the old path byte-identically. */
    int douter[RC_DEFER_COLS];
    int dnouter = 0;
    for (size_t oi = 0; oi < rd_count(doc); ++oi) {
        int oid = rd_at(doc, oi)->float_oid;
        if (oid < 0) continue;
        int seen = 0;
        for (int o = 0; o < dnouter; ++o) {
            if (douter[o] == oid) { seen = 1; break; }
        }
        if (!seen && dnouter < RC_DEFER_COLS) douter[dnouter++] = oid;
    }
    rc_defer df;
    memset(&df, 0, sizeof df);
    int oof_pend[RC_OOF_PENDING];
    int noof_pend = 0;

    for (size_t i = 0; i < rd_count(doc); ++i) {
        const rd_block *b = rd_at(doc, i);
        /* Hidden controls are never painted (their value still submits). */
        if (b->kind == RD_INPUT && rd_input_invisible(b->input_type)) continue;

        /* A zero-content placeholder (an empty box-generating leaf, page_view §4)
         * whose box was gated off with author CSS (block_id < 0) carries no box to
         * open and no text to flow: skip it so default (author-CSS-off) layout is
         * byte-identical to before empty boxes existed. With author CSS on its
         * block_id is set, so it falls through and opens/reserves its box below.
         * Container items (cont_id >= 0) are handled by layout_container. */
        if ((b->kind == RD_PARAGRAPH || b->kind == RD_LINK) && b->block_id < 0
            && b->cont_id < 0 && b->text != NULL && b->text[0] == '\0'
            && !(b->br_line & PV_BR_EMPTY))
            continue;

        /* Stage 2d (spec/box_engine.md): a block anywhere inside an out-of-flow
         * (absolute/fixed) SUBTREE leaves the flow -- its own box OR any ancestor
         * box on the parent chain. Classified BEFORE the flex/grid container
         * branch: a flex/grid menu inside an absolute dropdown used to lay out in
         * flow, reserving blank bands (Wikipedia's hidden Vector menus). The
         * static position is recorded for the OUTERMOST out-of-flow box on the
         * chain (the box that left the normal flow at this pen position); first
         * fragment wins. position_doc measures and the positioned pass paints
         * the subtree; nothing is reserved in flow. */
        if (b->block_id >= 0) {
            int oroot = bt_oof_root(doc->boxes, rd_box_count(doc), b->block_id);
            if (oroot >= 0) {
                size_t sbid = (size_t)oroot;
                if (sbid < BT_MAX_POSITIONED && !L->oof_static_set[sbid]) {
                    const pv_box_def *od = rd_box_at(doc, sbid);
                    /* A parent that has not opened yet (the box is its first child): no static
                     * position here, where the parent is not. The next in-flow run that opens it
                     * gives it; a flex/grid container never does, and docflow then places it at
                     * the parent's content box (Flexbox 4.1). */
                    if (od != NULL && flex_container_of(doc, od->parent_id) != NULL) {
                        /* Flexbox 4.1: docflow places it once its container's box is known */
                    } else if (od != NULL && od->parent_id >= 0 && !rc_box_is_open(&s, od->parent_id)) {
                        if (noof_pend < RC_OOF_PENDING) oof_pend[noof_pend++] = oroot;
                    } else {
                        double ox, oy;
                        oof_static_xy(&s, th, content_w, od, &ox, &oy);
                        oof_static_note(L, sbid, ox, oy);
                    }
                }
                continue;
            }
        }

        /* A maximal run of blocks sharing one author flex/grid container (carried
         * by default; layout is structure, not gated by caps.css) is laid out in
         * columns and then skipped. */
        if (b->cont_id >= 0 &&
            (b->cont_display == BX_DISPLAY_FLEX || b->cont_display == BX_DISPLAY_GRID) &&
            cont_in_view(doc, b->cont_id)) {
            /* The group is the OUTERMOST container's subtree, not the innermost:
             * a flex header holding a flex <nav> is ONE container to lay out, and
             * the nested one is reached by recursion from inside it. Grouping by the
             * innermost id split it in two and stacked the halves. */
            int rootc = root_cont_of(doc, b->cont_id);
            size_t j = i + 1;
            while (j < rd_count(doc)) {
                const rd_block *bj = rd_at(doc, j);
                /* An out-of-flow block carries its own (anonymous) container
                 * with a different root, but must not cut the maximal run:
                 * Stage 2 positions it separately and layout_container skips
                 * it for continuity (same rule). Only when Stage 2 can anchor
                 * it; anchorless stays in the run and lays out in flow
                 * (fail-open, see block_leaves_flow). */
                if (block_leaves_flow(doc, bj)) {
                    ++j;
                    continue;
                }
                if (bj->cont_id < 0) break;
                if (root_cont_of(doc, bj->cont_id) != rootc) break;
                ++j;
            }
            /* A container whose every run lives in ONE float sits inside that float
             * (a float that is itself a flex item has siblings outside it): the float
             * band below owns it and recurses into it within the float's column. */
            if (b->float_id >= 0 && runs_share_float(doc, i, j, b->float_id))
                goto float_band;
            double mt, mb;
            block_margins(th, b, content_w, &mt, &mb);
            /* Those are the margins of the first run's BLOCK. When that block is an
             * item (or deeper) and not the container itself, they belong inside the
             * container -- a flex/grid container's margins never collapse with its
             * items' (Flexbox 3) -- and a container without a box of its own has no
             * author margin to give (a margin alone makes a box). */
            {
                const pv_cont_def *rcd = rd_cont_at(doc, (size_t)rootc);
                if (rcd != NULL && rcd->node_id != DOM_NODE_NONE
                    && b->block_node != DOM_NODE_NONE && b->block_node != rcd->node_id) {
                    mt = 0.0;
                    mb = 0.0;
                }
                /* An ANONYMOUS row (inline-blocks gathered into a line) is no element:
                 * the first item's margin is the item's, never the row's. */
                if (rcd != NULL && rcd->anon_row) {
                    mt = 0.0;
                    mb = 0.0;
                }
            }
            /* Reconcile to the innermost box ENCLOSING the container's items, exactly
             * as the float band below does, instead of closing every open box. That
             * box is the container's own (background/border/padding/margin/radius --
             * so a flex toolbar or grid section finally paints its backdrop and insets
             * its items), or, when the container carries no box, the nearest ancestor
             * wrapper -- which is what keeps a flex row inside a `max-width; margin:0
             * auto` container instead of spanning the whole page. Closing all boxes
             * threw both away. The box is left OPEN: the next block's reconcile (or
             * close_all_boxes at the end) finalizes its height, so it wraps the whole
             * container. */
            /* A flex/grid container establishes its own formatting context, so it
             * goes BELOW any live float rather than flowing beside it. A
             * source-later container likewise goes below pulled columns:
             * flush first (no-op when nothing is deferred). */
            /* The open line beside the float is committed where it is BEFORE the
             * float context ends -- clearing first moved it to the float bottom. */
            flush_line(L, &s, th);
            defer_flush(cr, w, L, &s, th, content_w, doc, &df);
            rc_float_clear(&s);
            int cbox = container_box_of(doc, i, j, rootc);
            /* A synthesised table grid stamps no container box, so container_box_of
             * finds none and every open box would be closed -- the table then starts
             * at x = 0 and loses the <body> padding Firefox keeps. The box every cell
             * shares IS the table's enclosing box, exactly as layout_container derives
             * it for the cells' item boxes. */
            if (cbox < 0) {
                const pv_cont_def *tcd = rd_cont_at(doc, (size_t)rootc);
                if (tcd != NULL && tcd->is_table) cbox = band_common_box(doc, i, j);
            }
            /* A box ALREADY open here is an ancestor wrapper the container sits in (it
             * carries no box of its own): nothing will collapse the previous block's
             * bottom margin with the container's top one, so it is applied as the gap.
             * A box opened by the reconcile below is the container's own and handles
             * its margins itself. */
            int cbox_was_open = 0;
            for (int bk = 0; cbox >= 0 && bk < s.box_depth; ++bk)
                if (s.box_stack[bk].block_id == cbox) cbox_was_open = 1;
            reconcile_boxes(cr, w, L, &s, th, doc, content_w, cbox, i);
            double in_l, in_w;
            rc_box_context(&s, content_w, &in_l, &in_w);
            if (cbox < 0 || cbox_was_open) s.pending_gap = bf_collapse(s.prev_bottom, mt);
            s.indent_px = in_l;   /* degrade paths flow through the same rect */
            layout_container(cr, w, L, &s, th, in_l, in_w, doc, i, j, rootc);
            s.indent_px = 0.0;
            s.prev_bottom = mb;
            /* A laid container is in-flow content: it moves the pull-up
             * anchor (spec/float.md §7d.3) exactly like a text block. An
             * empty/hidden one leaves cur_top untouched, so this is a no-op
             * for it. Without this a flex header never anchored and pulled
             * columns teleported above it. */
            if (getenv("FREEDOM_DEFER_DEBUG") != NULL)
                fprintf(stderr, "[anchor] container -> %.1f\n", s.cur_top);
            df.anchor_top = s.cur_top;
            df.anchor_set = 1;
            i = j - 1;  /* the loop's ++i moves past the container */
            continue;
        }

        /* (The old Stage-2 own-box skip lived here; Stage 2d above subsumes it —
         * the subtree walk finds the block's own box first.) */

        /* The block's own `clear` ends the float context: it drops below the tallest
         * live float (spec/float.md §6b.3). This is what puts a clear:both footer
         * under the columns instead of beside them. Deferred columns place first
         * (the footer clears them too). The anchor is NOT reset: it names the
         * containing block's top (§7d.3), and source-later sibling columns (the
         * rail, flushed here) still need it; same-key fragments stack via the
         * placed table regardless. */
        if (b->float_clear != 0 && b->float_id < 0) {
            flush_line(L, &s, th);
            defer_flush(cr, w, L, &s, th, content_w, doc, &df);
            rc_float_clear(&s);
        }

        /* Float band (spec/float.md): a maximal run of blocks each with float_id >= 0
         * lays side by side. Unlike a flex/grid container it does NOT close the open
         * boxes — it reconciles to the band's COMMON box so a wrapping
         * position:relative/background panel stays open and paints behind the columns.
         * A block whose own `clear` is set ends the band (the cleared block flows below).
         * Structure, applied by default (never gated by caps.css). */
    float_band:
        if (b->float_id >= 0) {
            size_t j = i + 1;
            while (j < rd_count(doc)) {
                const rd_block *bj = rd_at(doc, j);
                /* An out-of-flow block never flows (Stage 2d places it), so it
                 * must not end the band either: an absolute bubble riding its
                 * box inside a rail list item cut the band on every item
                 * (spec/float.md §7c.5). Same predicate the main loop, the
                 * container branch and the per-item loop below all use. */
                if (block_leaves_flow(doc, bj)) { ++j; continue; }
                if (bj->float_id < 0) break;
                /* `clear` is a property of the ELEMENT, and page_view stamps it on
                 * every run of that element's subtree. A run that continues the
                 * SAME floated element therefore carries its float's own clear --
                 * and CSS 2.1 9.5.2 defines clear against EARLIER floats, never
                 * against the box's own. Breaking the band on it split a
                 * `figure{float:right;clear:right}` (the wikipedia thumbnail idiom)
                 * into one full-width band per inline run: the caption's five links
                 * each took a row of their own instead of flowing as one sentence. */
                if (bj->float_clear != 0 && bj->float_id != b->float_id) break;
                /* Floats of DIFFERENT wrappers are different bands: `.nav-wrap` and the
                 * `.nav-secondary-wrap` that follows it each own their floats, background and
                 * height. One band over both opened the second wrapper's box inside its first
                 * column only, so its bar painted a fraction of the width. Compared through the
                 * founders' parent boxes; unknown (a founder with no box) joins as before. */
                {
                    int pa = band_parent_box(doc, b), pb2 = band_parent_box(doc, bj);
                    if (pa != -2 && pb2 != -2 && pa != pb2) break;
                }
                ++j;
            }
            /* Pull-up deferral (spec/float.md §7d.2): bands living inside
             * outer founders collect into per-founder columns instead of
             * laying out inline below earlier content. A band with several
             * founders splits by key (stories, rail, footer nav each take
             * their column); a band with inline content, or any overflow,
             * lays out whole inline (fail-open: today's path). */
            if (getenv("FREEDOM_DEFER_DEBUG") != NULL)
                fprintf(stderr, "[band] [%zu,%zu) cur=%.1f\n", i, j, s.cur_top);
            {
                int nkeys = defer_split(&df, doc, i, j, douter, dnouter);
                if (nkeys > 0) {
                    /* The band's wrapper boxes (a white page panel, a padded container)
                     * exist even though its columns lay out later: open them now, or a
                     * page whose first band is the pull-up one loses its background. */
                    {
                        int shared = band_shared_box(doc, &s, i, j);
                        int founder = 0;
                        for (size_t fk = i; fk < j && !founder; ++fk) {
                            const rd_block *fb = rd_at(doc, fk);
                            if (shared >= 0 && (fb->float_box == shared || fb->float_obox == shared))
                                founder = 1;
                        }
                        if (!founder)
                            reconcile_boxes(cr, w, L, &s, th, doc, content_w, shared, i);
                    }
                    if (df.flush_now) {
                        flush_line(L, &s, th);
                        df.anchor_top = s.cur_top;
                        df.anchor_set = 1;
                        defer_flush(cr, w, L, &s, th, content_w, doc, &df);
                        df.flush_now = 0;
                    }
                    i = j - 1;  /* the loop's ++i moves past the band */
                    continue;
                }
            }
            /* An inline band lays out below pulled columns: flush first
             * (no-op when nothing is deferred). */
            defer_flush(cr, w, L, &s, th, content_w, doc, &df);
            /* A new band ends the previous float context: consecutive bands stack,
             * as they always have (spec/float.md §6b.3). The line still open beside
             * the previous float is committed first, at its own top. */
            flush_line(L, &s, th);
            rc_float_clear(&s);
            int shared = band_shared_box(doc, &s, i, j);
            reconcile_boxes(cr, w, L, &s, th, doc, content_w, shared, i);
            double mt, mb;
            block_margins(th, b, content_w, &mt, &mb);
            s.pending_gap = bf_collapse(s.prev_bottom, mt);
            layout_float_band(cr, w, L, &s, th, content_w, doc, i, j, shared,
                              -1, 0, 0, 0, 0);
            s.prev_bottom = mb;
            i = j - 1;  /* the loop's ++i moves past the band */
            continue;
        }

        /* In-flow content after deferred bands flows below the pulled columns:
         * flush first (no-op when nothing is deferred). */
        defer_flush(cr, w, L, &s, th, content_w, doc, &df);

        /* An inline-level replaced element belongs to the line already open, so it
         * must not be treated as standalone (which would flush that line and give
         * the element a row of its own -- R7). */
        size_t line_mate = replaced_opens_inline_line(doc, i, rd_count(doc));
        int ctl_box = control_atom_box(doc, b);
        int inline_replaced = replaced_is_inline_level(&s, b) || line_mate > 0 || ctl_box >= 0;
        /* A heading run is its own row only when it OPENS the block: the rest of the
         * heading's inline content (`<h2>A<b>B</b></h2>`, a ::before marker) continues
         * the line, and flushing there split it in two rows with the heading margins
         * applied twice. */
        int standalone = !inline_replaced
                      && (b->kind == RD_IMAGE || b->kind == RD_NOTICE
                       || (b->kind == RD_HEADING && (b->block_break || i == 0))
                       || b->kind == RD_INPUT
                       || b->kind == RD_VIDEO);
        /* Box engine (Hito 23b-8 Step D): reconcile the open-box stack with this
         * block's box path (root..block_id) from the box-def parent chain, so a child
         * box nests inside its parent instead of splitting it. block_id < 0 (images,
         * inputs, blocks outside any box) closes all open boxes -- EXCEPT for a
         * boxless continuation run (no break): it stays on the current line, so it
         * stays in the current box context too; closing would flush the line and
         * split e.g. a flowed table row at its inter-cell gap runs. */
        leave_inline_box(L, &s, doc, b->block_id);
        /* An empty inline-block icon opens its line INSIDE reconcile below, so the
         * previous block's line and this block's top margin are settled first: the
         * flush that follows reconcile would otherwise close the icon's line empty. */
        int icon_box = (line_mate > 0 && s.ibx_open == 0) ? icon_atom_box(doc, i, line_mate) : -1;
        if (ctl_box >= 0 && s.ibx_open == 0) {
            icon_box = ctl_box;
            /* It wraps like a word when the rest of the line cannot hold it. */
            double in_l, in_w;
            rc_box_context(&s, content_w, &in_l, &in_w);
            if (s.line_open && L->nfrag > s.line_first &&
                s.pen_x + control_atom_width(cr, w, b, in_w) > in_w)
                flush_line(L, &s, th);
            if (!s.line_open) s.align = rd_box_at(doc, (size_t)ctl_box)->line_align;
        }
        /* A block boundary ends the previous line before anything of this run opens: an
         * inline-block among the run's boxes (an empty one holding only positioned boxes, a
         * spinner) would otherwise join it as one more atom. */
        if (b->block_break && !(b->br_line & PV_BR_CONT) && s.ibx_open == 0 &&
            opens_inline_block(&s, doc, b->block_id))
            flush_line(L, &s, th);
        int atom_first = (icon_box >= 0 && b->block_break);
        if (icon_box < 0 && b->block_break && b->block_id >= 0 && s.ibx_open == 0) {
            const pv_box_def *abd = rd_box_at(doc, (size_t)b->block_id);
            /* A display:inline box that opens a line (`<p><kbd>Esc</kbd> closes`, a heading's
             * `::before` section number with its margin) opens it in reconcile too: settled after, its border box materialised on the PREVIOUS
             * line (a dash at the top, a stray box after the last word). */
            atom_first = (abd != NULL &&
                          ((abd->display == CSS_DISP_INLINE_BLOCK &&
                            (empty_atom_continues_line(doc, i, b->block_id) ||
                             text_atom_continues_line(doc, i, b->block_id))) ||
                           (abd->display == CSS_DISP_INLINE_BOX
                            && (b->kind == RD_PARAGRAPH || b->kind == RD_LINK
                                || b->kind == RD_HEADING))));
        }
        double atom_mb = 0.0;
        if (atom_first) {
            flush_line(L, &s, th);
            /* The boxes this run is outside of end here, so their bottom margins take part
             * in the gap the atom's line opens with. */
            while (s.box_depth > 0 &&
                   !box_path_has(doc, b->block_id, s.box_stack[s.box_depth - 1].block_id))
                close_top_box(L, &s, th);
            /* prev_bottom stays for a block box the reconcile opens: it collapses with it there. */
            double amt;
            block_margins(th, b, content_w, &amt, &atom_mb);
            s.pending_gap = bf_collapse(s.prev_bottom, amt);
        }
        /* A line-opening replaced element carries no box of its own on the wire;
         * it lives in the box of the text that shares its line. */
        int mate_align = -1;
        int rec_id = (icon_box >= 0) ? icon_box
                   : (line_mate > 0) ? line_mate_box(doc, b, line_mate, &mate_align) : b->block_id;
        if (standalone || b->block_break || rec_id >= 0)
        {
            s.icon_lead = (icon_box >= 0);
            reconcile_boxes(cr, w, L, &s, th, doc, content_w, rec_id, i);
            s.icon_lead = 0;
        }
        if (atom_first) s.prev_bottom = atom_mb;
        if (!standalone && b->block_break && (b->br_line & PV_BR_CONT)) {
            /* A forced line break inside the same block: a new line, not a new
             * block -- its margins were collapsed where the block began. */
            flush_line(L, &s, th);
        } else if (atom_first) {
            /* settled above, before the icon's line opened */
        } else if (standalone || b->block_break) {
            flush_line(L, &s, th);
            /* Space before this block = its top margin collapsed with the previous
             * block's bottom margin (CSS adjacent-margin collapsing, basic). */
            double mt, mb;
            block_margins(th, b, content_w, &mt, &mb);
            s.pending_gap = bf_collapse(s.prev_bottom, mt);
            s.prev_bottom = mb;
        }
        /* The in-flow run after out-of-flow boxes whose parent had not opened: when it
         * opened that parent, their static position is the start of its first line. */
        for (int k = 0; k < noof_pend; ++k) {
            size_t pb = (size_t)oof_pend[k];
            const pv_box_def *od = rd_box_at(doc, pb);
            if (od != NULL && rc_box_is_open(&s, od->parent_id)) {
                double ox, oy;
                oof_static_xy(&s, th, content_w, od, &ox, &oy);
                oof_static_note(L, pb, ox, oy);
            }
        }
        noof_pend = 0;
        if (mate_align >= 0 && !s.line_open) s.align = mate_align;

        /* An unavailable inline image with an alt IS its alt text: an inline
         * non-replaced box in the line, in the element's font (HTML Rendering
         * 15.4.2), not a row of its own. */
        if (image_alt_flows(w, b, content_w)) {
            flow_text_block(cr, w, L, &s, th, b, content_w);
            continue;
        }
        /* Replaced/atomic blocks (input/svg/image/video) emit their element-sized row
         * through the shared helper -- identical to the flex/grid item flow, so a
         * replaced element paints the same in flow and inside a column. */
        if (inline_replaced) {
            if (place_inline_replaced(cr, L, &s, th, w, b, content_w))
                continue;
            /* Sizable-looking but unsizable (a broken image mid-line): the open
             * line holds earlier frags that must paint FIRST -- emitting the row
             * under an unflushed line swaps their order (tanda 42). Flushing an
             * empty line is a no-op by construction (flush_line returns early
             * when closed; an open-but-empty line keeps prior behaviour). */
            flush_line(L, &s, th);
        }
        if (emit_replaced_row(cr, w, L, &s, th, b, content_w, doc)) {
            /* A replaced row is in-flow content after any pending pulled
             * column: flush first so the column lands above it (source order),
             * then move the anchor — the image bottom is the container top
             * for whatever follows. */
            defer_flush(cr, w, L, &s, th, content_w, doc, &df);
            if (getenv("FREEDOM_DEFER_DEBUG") != NULL)
                fprintf(stderr, "[anchor] replaced -> %.1f\n", s.cur_top);
            df.anchor_top = s.cur_top;
            df.anchor_set = 1;
            continue;
        }

        /* Author background travels on the row (unless the theme is forced); the
         * foreground tints the fragments inside flow_text_block. */
        s.bg_rgb = (!w->force_theme) ? b->bg_rgb : -1;
        s.bg_inline = b->bg_inline;
        /* List items indent the whole block by their nesting depth; the marker text
         * was prepended by page_view. Non-list blocks have indent 0. The author box
         * model (left/right insets, a width cap and margin:0 auto centering, only
         * with caps.css; all zero otherwise -> identical to before) then places the
         * content within the remaining width via the pure bx_place. */
        double base_l = (double)b->indent * UI_LIST_INDENT;
        double inner_w;
        /* A run inside an open inline-level atom (a sized inline-block on this line) flows
         * on the PARENT's line: the atom's width is its box's (close_inline_boxes), not a
         * line width -- taking it as one wrapped `label` out of a 90px badge that started
         * 51px into the line. */
        int in_atom = (s.ibx_open > 0 && s.ibx[s.ibx_open - 1].id == b->block_id &&
                       s.ibx[s.ibx_open - 1].frag1 == (size_t)-1);
        if (in_atom) {
            double ctx_left, ctx_w;
            rc_box_context(&s, content_w, &ctx_left, &ctx_w);
            s.indent_px = ctx_left + base_l;
            inner_w = ctx_w - base_l;
            s.bg_w = inner_w;
        } else if (s.box_depth > 0) {
            /* Inside a box: the box already placed its content rect (consuming its own
             * hbox/padding/border), so the run just flows there plus its list indent.
             * Re-applying the run's bx_place would double-count the box's insets. */
            double ctx_left, ctx_w;
            rc_box_context(&s, content_w, &ctx_left, &ctx_w);
            double avail_in = ctx_w - base_l;
            if (avail_in < 1.0) avail_in = 1.0;
            /* The box already consumed its OWN padding/border/margin, so re-applying
             * the run's insets would double-count them -- but the run's own width cap
             * and `margin:0 auto` centring are its own and still apply. Passing 0/0
             * for the insets takes the cap and the centring without the double count:
             * a `max-width:560px; margin:0 auto` paragraph inside a hero stayed
             * full-bleed before this, so its text never wrapped where Firefox wraps it. */
            bx_hplace hp_in = bx_place(0.0, 0.0,
                                       run_width_cap(b, avail_in),
                                       b->box_center, avail_in);
            s.indent_px = ctx_left + base_l + hp_in.x_off;
            inner_w = hp_in.content_w;
            /* The LINE BOX of a row inside a box is that box's content width, not
             * the page's: `text-align:center` inside a shrink-wrapped button must
             * centre in the button. Without this the row centred against the whole
             * page and drifted right, out of the box that had just been placed --
             * the same rule layout_container already applies to a flex/grid cell. */
            s.bg_w = inner_w;
        } else {
            /* Top level: apply the block's own author box model (insets, width cap,
             * margin:0 auto centering) via the pure bx_place. Byte-identical to before
             * when there is no author box (all zero). */
            double avail_w = content_w - base_l;
            if (avail_w < 1.0) avail_w = 1.0;
            bx_hplace hp = bx_place(run_inset(b->box_l, b->box_l_pct, avail_w),
                                    run_inset(b->box_r, b->box_r_pct, avail_w),
                                    run_width_cap(b, avail_w),
                                    b->box_center, avail_w);
            s.indent_px = base_l + hp.x_off;
            inner_w = hp.content_w;
        }
        if (inner_w < 1.0) inner_w = 1.0;
        /* text-wrap: balance (CSS Text 4 6.4.2) on a block that is one run: the
         * narrowest break width that keeps the same number of lines. */
        if (b->text_balance && (i + 1 >= rd_count(doc) || rd_at(doc, i + 1)->block_break))
            s.wrap_cap = balanced_wrap_width(cr, w, th, b, inner_w);
        flow_text_block(cr, w, L, &s, th, b, inner_w);
        s.wrap_cap = 0.0;
        /* Pull-up anchor (spec/float.md §7d.3): the bottom of the last
         * in-flow, non-whitespace block. Float bands never reach here (they
         * continue above) and OOF blocks never reach here either (Stage 2d),
         * so this is exactly the container top a pulled column aligns to.
         * Whitespace-only runs leave it alone; assigning an unchanged cur_top
         * would be harmless but the guard keeps the invariant legible. */
        /* An empty block that still OCCUPIES space -- a spacer with a declared height (Slashdot's
         * 100px `#top-banner-placeholder`) -- is in-flow content too: its bottom is where the
         * pulled columns start, not the end of the text above it. Its box is still open here, so
         * its used bottom is its top plus its declared border-box height. */
        if ((b->text == NULL || b->text[0] == '\0') && b->block_id >= 0 && s.box_depth > 0 &&
            s.box_stack[s.box_depth - 1].block_id == b->block_id) {
            const pv_box_def *sd = rd_box_at(doc, (size_t)b->block_id);
            const rc_open_box *so = &s.box_stack[s.box_depth - 1];
            if (sd != NULL && (sd->box_h > 0 || sd->box_h_set) && so->box_idx < L->nbox) {
                double sb = L->boxes[so->box_idx].top +
                            bx_border_box_h((double)sd->box_h, so->border_box,
                                            so->pt, so->pb, so->bt, so->bb);
                if (!df.anchor_set || sb > df.anchor_top) df.anchor_top = sb;
                df.anchor_set = 1;
            }
        }
        if (b->text != NULL && b->text[0] != '\0') {
            const char *at = b->text;
            while (*at == ' ' || *at == '\t' || *at == '\n' || *at == '\r') ++at;
            if (*at != '\0') {
                if (getenv("FREEDOM_DEFER_DEBUG") != NULL)
                    fprintf(stderr, "[anchor] text '%.40s' -> %.1f\n",
                            at, s.cur_top);
                df.anchor_top = s.cur_top;
                df.anchor_set = 1;
            }
        }
    }
    /* Trailing deferred columns (the rail with nothing after it but EOF, or a
     * footer without clear): place before the tree closes. */
    defer_flush(cr, w, L, &s, th, content_w, doc, &df);
    close_all_boxes(L, &s, th);
    flush_line(L, &s, th);
    /* A float taller than the text beside it still occupies the page: end the float
     * context so total_h covers it (spec/float.md §6b.3). */
    rc_float_clear(&s);
    L->total_h = s.cur_top;
    align_inline_boxes(L, content_w);
    shift_relative_images(L, doc, content_w);
}
