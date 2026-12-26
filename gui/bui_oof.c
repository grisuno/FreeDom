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

/* Box path root..block_id via the box-def parent_id chain (root first), written into out[RC_BOX_STACK_MAX].
 * Of a chain deeper than that the innermost boxes are the ones left out: losing the outer ones closed them
 * and opened them again, with their min-height, at every step down. Returns the length; block_id < 0 gives 0. */
int box_path_of(const rd_doc *doc, int block_id, int *out) {
    size_t depth = 0, seen = 0, nb = rd_box_count(doc);
    const pv_box_def *d;
    for (int id = block_id; id >= 0 && depth <= nb; id = d->parent_id) {
        ++depth;
        if ((d = rd_box_at(doc, (size_t)id)) == NULL) break;
    }
    int n = depth < RC_BOX_STACK_MAX ? (int)depth : RC_BOX_STACK_MAX;
    for (int id = block_id; id >= 0 && seen < depth; id = d->parent_id) {
        size_t at = depth - 1 - seen++;
        if (at < RC_BOX_STACK_MAX) out[at] = id;
        if ((d = rd_box_at(doc, (size_t)id)) == NULL) break;
    }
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
void oof_static_xy(const rd_doc *doc, const rc_state *s, const ui_theme *th, double content_w,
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
        if (root != NULL && s->box_depth > 0 && s->box_stack[0].block_id != root->parent_id &&
            box_under(doc, s->box_stack[0].block_id, root->parent_id))
            in_l = 0.0;             /* its parent is the flex/grid item laid out here: never on the stack */
        for (int k = s->box_depth - 1; root != NULL && k >= 0; --k) {
            if (s->box_stack[k].block_id == root->parent_id) {
                in_l = s->box_stack[k].inner_left;
                break;
            }
        }
        *x = in_l;
        /* Below the previous sibling's bottom margin, which waits in prev_bottom until the next
         * in-flow block spends it. */
        double gap = (s->pending_gap > 0.0 || s->prev_bottom < 0.0) ? s->pending_gap : s->prev_bottom;
        *y = s->cur_top + gap + open_line_height(s, th);
    }
}

/* True when box `bid` is open on the flow's box stack. */
int rc_box_is_open(const rc_state *s, int bid) {
    for (int k = s->box_depth - 1; k >= 0; --k)
        if (s->box_stack[k].block_id == bid) return 1;
    return 0;
}

/* The same for an inline-level box of the open line. */
int inline_box_is_open(const rc_state *s, int bid) {
    for (int o = s->ibx_open; o > 0; o = s->ibx[o - 1].parent)
        if (s->ibx[o - 1].id == bid) return 1;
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

/* A block-level out-of-flow box follows every box still open below its parent: they are siblings
 * that ended (document order). Closing them gives them their bottom edge -- padding, border, min-height --
 * so the static position is below it: a suggestions panel after a search box opened over the box.
 * One that shares a line with what follows (an atom, an inline box) stays open. */
static void close_ended_siblings(rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc,
                                 const pv_box_def *root) {
    if (root == NULL || root->oof_inline) return;
    int keep = s->box_depth;
    while (keep > 0 && s->box_stack[keep - 1].block_id != root->parent_id) {
        const pv_box_def *d = rd_box_at(doc, (size_t)s->box_stack[keep - 1].block_id);
        if (d == NULL || d->display == CSS_DISP_INLINE_BLOCK || d->display == CSS_DISP_INLINE_BOX) return;
        --keep;
    }
    if (keep == 0 && root->parent_id >= 0) return;
    while (s->box_depth > keep) close_top_box(L, s, th);
}

/* The end of container `cont`'s run range [i, j) without the out-of-flow boxes that come after it:
 * they are outside its box, so their static position is below it, not its row's top. */
static size_t trim_trailing_oof(const rd_doc *doc, size_t i, size_t j, int cont) {
    const pv_cont_def *c = (cont >= 0) ? rd_cont_at(doc, (size_t)cont) : NULL;
    if (c == NULL || !c->box_own || c->box_id < 0) return j;
    while (j > i + 1 && block_leaves_flow(doc, rd_at(doc, j - 1))) {
        int root = bt_oof_root(doc->boxes, rd_box_count(doc), rd_at(doc, j - 1)->block_id);
        const pv_box_def *od = (root >= 0) ? rd_box_at(doc, (size_t)root) : NULL;
        if (od == NULL || box_under(doc, od->parent_id, c->box_id)) break;
        --j;
    }
    return j;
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

/* The box around table cd, which has none of its own and spans runs [start, end). Asked of the runs, a
 * table of ONE cell answers with that cell's box. */
int table_outer_box(const rd_doc *doc, const pv_cont_def *cd, size_t start, size_t end) {
    if (cd->outer_box == 1) return -1;
    if (cd->outer_box > 1 && (size_t)cd->outer_box - 2 < rd_box_count(doc)) return cd->outer_box - 2;
    return band_common_box(doc, start, end);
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
    int oid = rd_at(doc, start)->float_oid;
    int whole = float_founder_box(doc, start, end, (oid >= 0) ? oid : first);
    if (whole >= 0) return rd_box_at(doc, (size_t)whole)->parent_id;
    for (size_t k = start + 1; k < end; ++k) {
        if (rd_at(doc, k)->float_id != first) {
            int cb = band_common_box_ex(doc, start, end, 1);
            /* Runs of one float beside a picture with no box: its own box is not shared (sqlite.org). */
            for (size_t i = start; i < end && cb >= 0; ++i)
                if (rd_at(doc, i)->float_box == cb && rd_at(doc, i)->float_oid < 0) {
                    cb = rd_box_at(doc, (size_t)cb)->parent_id;
                    i = start;
                }
            return cb;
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
/* The float's first run belongs to a block INSIDE the float: a float is a block formatting
 * context, so that block's margin stays in the column (CSS 2.1 8.3.1) instead of placing the band. */
static int float_leads_with_child(const rd_doc *doc, const rd_block *b) {
    const pv_box_def *fd = (b->float_box >= 0) ? rd_box_at(doc, (size_t)b->float_box) : NULL;
    return fd != NULL && b->block_break && b->block_node != DOM_NODE_NONE && fd->node_id != DOM_NODE_NONE &&
           b->block_node != fd->node_id;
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
            if (block_leaves_flow(doc, bk) || blank_gap_run(bk)) continue;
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
        double founder_cap = 0.0, founder_quant = 0.0;   /* the floated element's OWN declared width */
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
                double ow = float_content_w(doc, bb->float_obox, bb->float_ow, bb->float_ow_pct, ctx_w);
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
            double fc = float_declared_w(doc, bb->float_box, bb->float_w, bb->float_w_pct, wbasis);
            if (fc > founder_cap) {
                founder_cap = fc;
                founder_quant = (bb->float_w_pct != 0) ? 0.0005 * wbasis : 0.0;
            }
            if (c > capw) {
                capw = c;
                quant[j] = (bb->box_w_pct != 0) ? 0.0005 * wbasis : 0.0;
            }
        }
        /* What the float itself declares is its width, however wide its content asks to be. */
        if (founder_cap > 0.0) {
            int fb = rd_at(doc, gstart[j])->float_box;
            double grown = table_grown_w(cr, w, th, NULL, doc, fb, ctx_w);
            if (grown > 0.0) founder_cap = grown + float_founder_edges(doc, fb, ctx_w);
            capw = founder_cap;
            quant[j] = founder_quant;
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
                double least = box_min_width(fd, ctx_w);
                if (least > 0.0 && fd->box_sizing != CSS_BOXS_BORDER) least += edges;
                if (pref < least) pref = least;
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
                double least = box_min_width(fd, ctx_w);
                if (least > 0.0 && fd->box_sizing != CSS_BOXS_BORDER) least += edges;
                if (wj < least) wj = least;
            }
            /* An empty auto float shrinks to zero (CSS 2.1 10.3.5), not to a 1px floor. */
            if (wj < 0.0) wj = 0.0;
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
    double itop[BT_MAX_CHILDREN], ih[BT_MAX_CHILDREN];
    size_t cur_row = 0;
    for (size_t j = 0; j < g; ++j) {
        if (outrow[j] != cur_row) {
            row_top += row_h;
            row_h = 0.0;
            cur_row = outrow[j];
        }
        rc_state si;
        rc_state_reset(&si);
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
        size_t k0 = gstart[j];
        size_t k1 = gstart[j + 1];
        while (k1 > k0 + 1 && blank_gap_run(rd_at(doc, k1 - 1))) --k1;
        int whole = float_founder_box(doc, k0, k1, rd_at(doc, k0)->float_id);
        if (whole >= 0 && nested_stop(s, doc, whole, -1) == rd_box_at(doc, (size_t)whole)->parent_id) {
            double h = layout_bfc(cr, w, L, doc, k0, k1, rd_at(doc, k0)->float_id, whole, cw,
                                  0.0, -1);
            if (h >= 0.0) {
                si.cur_top = h;
                k0 = gstart[j + 1];
            }
        }
        for (size_t k = k0; k < gstart[j + 1]; ++k) {
            const rd_block *bk = rd_at(doc, k);
            if (blank_gap_run(bk)) continue;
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
                    const pv_box_def *od = rd_box_at(doc, sbid);
                    if (od != NULL && od->oof_inline) leave_inline_box(L, &si, doc, od->parent_id);
                    oof_static_xy(doc, &si, th, cw, od, &ox, &oy);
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
            if (k > gstart[j] && bk->block_break) end_line_before(L, &si, th, doc, bk);
            /* Open the decorated boxes that live INSIDE this column (a story <h2>
             * whose padding turns its teal background into a box) in column-local
             * coordinates, exactly as the flex per-item pass does. stop_at is the
             * band's common box so ancestors shared by every column are not reopened
             * per column. Without this the header box is never created, so its bar
             * never paints and its white-on-teal title reads white-on-white. */
            leave_inline_box(L, &si, doc, bk->block_id);
            reconcile_nested_run(cr, w, L, &si, th, doc, cw, k, gstart[j + 1],
                                  float_item_stop(doc, bk, founder_key,
                                                  nested_stop(s, doc, bk->block_id, band_box)));
            /* A float is a block formatting context: the blocks inside its column
             * collapse their vertical margins as in the main flow (CSS 2.1 8.3.1);
             * a first run of the founder itself carries the founder's own, placed by the band. */
            if (((k > gstart[j] && bk->block_break) || (k == gstart[j] && float_leads_with_child(doc, bk)))
                && !(bk->br_line & PV_BR_CONT)) {
                double bmt, bmb;
                block_margins(th, bk, cw, &bmt, &bmb);
                si.pending_gap = collapse_into_parent(L, &si, bmt) ? 0.0 : bf_collapse(si.prev_bottom, bmt);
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
                                               fills_column ? 0.0 : run_cap_in_box(s, doc, bk, avail_in),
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
        spend_last_margin(&si, 0.0);
        if (si.cur_top > row_h) row_h = si.cur_top;
        itop[j] = row_top;
        ih[j] = si.cur_top;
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
    /* Floats must NOT push the following content down: they shorten the line boxes beside them
     * (CSS 2.1 9.5). Register each exclusion and leave cur_top at the band's top, so the next
     * paragraph flows alongside and widens again below. Where the caller cannot flow beside
     * several (float_many 0), a band of more than one keeps advancing. spec/float.md 6b.3. */
    if (((g == 1 && cur_row == 0) || s->float_many) && row_top + row_h > 0.0 &&
        g <= (size_t)(RC_FLOAT_MAX - s->nfloats)) {
        for (size_t j = 0; j < g; ++j) {
            if (ih[j] <= 0.0) continue;
            double omt = 0.0, omb = 0.0;
            if (g > 1) block_margins(th, rd_at(doc, gstart[j]), ctx_w, &omt, &omb);
            if (g > 1 && float_leads_with_child(doc, rd_at(doc, gstart[j]))) omb = 0.0;
            fx_float_rect *fr = &s->floats[s->nfloats++];
            fr->top    = base_top + itop[j];
            fr->bottom = fr->top + ih[j] + omb;
            /* The INNER edge the float steals, in the band context's coordinates: past
             * its right side for a left float, its left side for a right float. Those
             * are OUTER (margin) edges (fx_float_rect contract): outx is the border x,
             * so the right outer edge adds the right margin and the left outer edge
             * takes back the left one. Zero margins answer exactly the old formula. */
            fr->edge   = ctx_left + ((side[j] == 1) ? outx[j] - fmls[j]
                                                    : outx[j] + width[j] + fmrs[j]);
            fr->side   = side[j];
        }
        s->float_depth = s->box_depth;
        s->float_avail = content_w;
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
int runs_share_float(const rd_doc *doc, size_t i, size_t j, int fid) {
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

/* The container cid of runs [i, j) lies inside ONE outer float, which also holds floats of its own (an
 * infobox table with a floated edit icon in a cell). */
static int cont_in_outer_float(const rd_doc *doc, size_t i, size_t j, int cid) {
    int key = defer_key_block(rd_at(doc, i)), fbox = -1, cbox = container_box_of(doc, i, j, cid);
    const pv_cont_def *cd = rd_cont_at(doc, (size_t)cid);
    if (cbox < 0 && cd != NULL && cd->is_table) cbox = table_outer_box(doc, cd, i, j);
    for (size_t k = i; k < j; ++k) {
        const rd_block *bk = rd_at(doc, k);
        if (block_leaves_flow(doc, bk)) continue;
        if (bk->float_id < 0 || defer_key_block(bk) != key) return 0;
        if (fbox < 0) fbox = bk->float_oid == key ? bk->float_obox : bk->float_box;
    }
    return fbox >= 0 && cbox >= 0 && box_path_has(doc, cbox, fbox);
}

/* One floated element makes up the whole band [i, j). */
static int band_is_one_float(const rd_doc *doc, size_t i, size_t j) {
    int fid = rd_at(doc, i)->float_id;
    for (size_t k = i; k < j; ++k) {
        const rd_block *bk = rd_at(doc, k);
        if (bk->float_id != fid && !block_leaves_flow(doc, bk) && !blank_gap_run(bk)) return 0;
    }
    return 1;
}

/* The float of block b goes under every live one, which keep shortening the lines beside them. */
static int float_goes_under(const rc_state *s, const rd_block *b) {
    int right = b->float_side == CSS_FLOAT_RIGHT;
    if (s->nfloats <= s->float_base || s->nfloats >= RC_FLOAT_MAX) return 0;
    if (b->float_clear == CSS_CLEAR_BOTH) return 1;
    for (int f = s->float_base; f < s->nfloats; ++f)
        if ((s->floats[f].side == 1) != right) return 0;
    return 1;
}

/* A band [i, j) is about to be placed: the live floats end unless it goes under them (returns 1). */
int float_band_begin(rc_state *s, const rd_doc *doc, size_t i, size_t j) {
    int under = band_is_one_float(doc, i, j) && float_goes_under(s, rd_at(doc, i));
    if (!under) rc_float_clear(s);
    return under;
}

/* Lays band [i, j) out where the flow stands, its shared box open. */
void float_band_place(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th,
                      double content_w, const rd_doc *doc, size_t i, size_t j, int band_box, int under) {
    const rd_block *b = rd_at(doc, i);
    int lone = band_is_one_float(doc, i, j);
    double mt, mb;
    block_margins(th, b, content_w, &mt, &mb);
    if (float_leads_with_child(doc, b)) mt = mb = 0.0;
    /* A float's margins never collapse, and the flow it is met in stays where it was. */
    double flow_top = s->cur_top;
    int nf = s->nfloats;
    s->pending_gap = lone ? s->prev_bottom + mt : bf_collapse(s->prev_bottom, mt);
    if (under) {
        double low = rc_float_bottom(s);
        if (low > s->cur_top + s->prev_bottom) { s->cur_top = low; s->pending_gap = mt; }
    }
    const double band_top = s->cur_top + s->pending_gap;
    layout_float_band(cr, w, L, s, th, content_w, doc, i, j, band_box, -1, 0, 0, 0, 0);
    if (lone && s->nfloats == nf && s->cur_top <= band_top) {
        s->cur_top = flow_top;      /* pulled up by its whole height: it shortens no line */
    } else if (lone && s->nfloats == nf + 1) {
        s->floats[nf].bottom += mb;
        s->cur_top = flow_top;
    } else if (s->nfloats > nf) {
        s->cur_top = flow_top;
    } else {
        rc_float_clear(s);
        s->prev_bottom = mb;
        s->band_flow = flow_top;
        s->band_end = s->cur_top + mb;
    }
}

/* Box `id` or one it is in, not open yet, is a formatting context of its own. */
static int opens_bfc(const rd_doc *doc, const rc_state *s, int id) {
    int open = (s->box_depth > 0) ? s->box_stack[s->box_depth - 1].block_id : -1;
    for (int guard = 0; id >= 0 && id != open && guard < RC_BOX_STACK_MAX; ++guard) {
        const pv_box_def *d = rd_box_at(doc, (size_t)id);
        if (d == NULL) return 0;
        if (d->holds_floats >= 2) return 1;
        id = d->parent_id;
    }
    return 0;
}

/* The rect of container cid (runs [i, j)), which has no box of its own, beside the live floats: a
 * formatting context does not overlap them (CSS 2.1 9.5), so it takes the room they leave, or goes
 * below when a table cannot be that narrow. */
static void float_room(cairo_t *cr, const browser_window *w, rc_state *s, const ui_theme *th,
                       const rd_doc *doc, size_t i, size_t j, int cid, double *left, double *wide) {
    const pv_cont_def *cd = rd_cont_at(doc, (size_t)cid);
    double need = RC_FLOAT_FIT_MIN;
    if (cd != NULL && cd->is_table && cr != NULL)
        (void)table_solve(cr, w, th, doc, i, j, cid, -1, *wide, -1.0, NULL, &need, NULL, 0);
    for (int guard = 0; guard <= RC_FLOAT_MAX; ++guard) {
        double fl, fr, y = s->cur_top + s->pending_gap;
        rc_float_band(s, y, RC_FLOAT_STRUT, *left, *wide, &fl, &fr);
        if (fl + fr <= 0.0) return;
        if (*wide - fl - fr >= need) {
            *left += fl;
            *wide -= fl + fr;
            return;
        }
        double next = rc_float_next(s, y);
        if (next <= y) return;
        s->cur_top = next - s->pending_gap;
    }
}

/* The innermost block-level box around (or that is) box `id`, past its inline-level ones; -1 none. */
static int block_box_around(const rd_doc *doc, int id) {
    for (int guard = 0; id >= 0 && guard < RC_BOX_STACK_MAX; ++guard) {
        const pv_box_def *d = rd_box_at(doc, (size_t)id);
        if (d == NULL) return -1;
        if (d->display != CSS_DISP_INLINE_BOX && d->display != CSS_DISP_INLINE_BLOCK) return id;
        id = d->parent_id;
    }
    return -1;
}

void layout_doc(cairo_t *cr, const browser_window *w, double content_w,
                       rc_layout *L) {
    const rd_doc *doc = w->doc;
    const ui_theme *th = &w->theme;
    rc_layout_reset(L, 0);
    rc_state s;
    rc_state_reset(&s);
    s.bg_rgb = -1;  /* 0 is opaque black; no background until a block sets one */
    /* s.box_depth starts 0 (memset): no open box -> default flat flow. */
    s.col_founder_set = doc->float_view;
    s.float_many = 1;
    s.col_founder_box = doc->oof_view_root - 1;
    /* The root top inset (UA body margin, rd_doc.root_m) is a margin left behind
     * above the first block: it collapses with that block's own margin-top
     * (CSS 2.1 8.3.1; the body has no border or padding of its own here). */
    s.prev_bottom = (double)doc->root_m[0];
    /* The root element's own margin never collapses with what is inside it. */
    if (doc->html_margin_top > 0) s.cur_top = (double)doc->html_margin_top;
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

        if (b->clear_before != 0) {
            flush_line(L, &s, th);
            defer_flush(cr, w, L, &s, th, content_w, doc, &df);
            rc_clear_before(L, &s, th, doc, b, -1);
        }

        /* White space where a line would start, in a block already open: nothing. */
        if (!s.line_open && !b->block_break && blank_gap_run(b) && b->block_id >= 0 &&
            rc_box_is_open(&s, b->block_id))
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
                    } else if (od != NULL && od->parent_id >= 0 && !rc_box_is_open(&s, od->parent_id)
                               && !inline_box_is_open(&s, od->parent_id)) {
                        if (noof_pend < RC_OOF_PENDING) oof_pend[noof_pend++] = oroot;
                    } else {
                        double ox, oy;
                        if (od != NULL && od->oof_inline) leave_inline_box(L, &s, doc, od->parent_id);
                        close_ended_siblings(L, &s, th, doc, od);
                        oof_static_xy(doc, &s, th, content_w, od, &ox, &oy);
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
            j = trim_trailing_oof(doc, i, j, rootc);
            /* A container whose every run lives in ONE float sits inside that float
             * (a float that is itself a flex item has siblings outside it): the float
             * band below owns it and recurses into it within the float's column. */
            if (b->float_id >= 0 && (runs_share_float(doc, i, j, b->float_id) || cont_in_outer_float(doc, i, j, rootc)))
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
                if (rcd != NULL && rcd->node_id != DOM_NODE_NONE && b->block_node != rcd->node_id
                    && (b->block_node != DOM_NODE_NONE || rcd->box_id >= 0)) {
                    mt = 0.0;
                    mb = 0.0;
                }
                /* A container with its own box: the box spends them, outside its border. Leaving them
                 * to the flow as well put the bottom one inside the box too. */
                const pv_box_def *own = rcd != NULL && rcd->box_id >= 0 ? rd_box_at(doc, (size_t)rcd->box_id) : NULL;
                if (own != NULL && rcd->node_id != DOM_NODE_NONE && own->node_id == rcd->node_id) {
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
            /* A source-later container goes below pulled columns: flush first (no-op when
             * nothing is deferred). The live floats stay: it sits beside them (float_room). */
            flush_line(L, &s, th);
            defer_flush(cr, w, L, &s, th, content_w, doc, &df);
            int cbox = container_box_of(doc, i, j, rootc);
            /* A synthesised table grid stamps no container box, so container_box_of
             * finds none and every open box would be closed -- the table then starts
             * at x = 0 and loses the <body> padding Firefox keeps. The box every cell
             * shares IS the table's enclosing box, exactly as layout_container derives
             * it for the cells' item boxes. */
            if (cbox < 0) {
                const pv_cont_def *tcd = rd_cont_at(doc, (size_t)rootc);
                if (tcd != NULL && tcd->is_table) cbox = table_outer_box(doc, tcd, i, j);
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
            if (s.nfloats > s.float_base) float_room(cr, w, &s, th, doc, i, j, rootc, &in_l, &in_w);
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
        if (b->float_clear != 0 && b->float_id < 0 && b->block_break) {
            flush_line(L, &s, th);
            defer_flush(cr, w, L, &s, th, content_w, doc, &df);
            /* The boxes it is outside of end above it: the clearance is not their height. */
            while (b->block_id >= 0 && s.box_depth > 0 &&
                   !box_path_has(doc, b->block_id, s.box_stack[s.box_depth - 1].block_id))
                close_top_box(L, &s, th);
            const pv_box_def *own = b->block_id >= 0 ? rd_box_at(doc, (size_t)b->block_id) : NULL;
            /* Else its box clears, when it opens; and the floats outside a formatting context about
             * to open are not those its content clears (CSS 2.1 9.5.2). */
            if ((own == NULL || own->clear == 0) && !opens_bfc(doc, &s, b->block_id)) {
                double cmt, cmb;
                block_margins(th, b, content_w, &cmt, &cmb);
                (void)rc_float_clear_side(&s, b->float_clear, bf_collapse(s.prev_bottom, cmt));
            }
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
            int outer_key = defer_key_block(b);
            size_t joined = i + 1;           /* past the last float taken: white space and out-of-flow
                                              * blocks before a float of another wrapper are not the band's */
            const int aside = !b->block_break || (b->br_line & PV_BR_FLOAT) != 0;
            int mid_line = aside && s.line_open && L->nfrag > s.line_first;
            while (j < rd_count(doc)) {
                const rd_block *bj = rd_at(doc, j);
                /* An out-of-flow block never flows (Stage 2d places it), so it
                 * must not end the band either: an absolute bubble riding its
                 * box inside a rail list item cut the band on every item
                 * (spec/float.md §7c.5). Same predicate the main loop, the
                 * container branch and the per-item loop below all use. */
                if (block_leaves_flow(doc, bj)) { ++j; continue; }
                if (blank_gap_run(bj) && (bj->block_id < 0 || box_path_has(doc, b->block_id, bj->block_id))) {
                    size_t past = float_gap_end(doc, j);
                    if (past > j) { j = past; continue; }
                }
                if (bj->float_id < 0) break;
                /* A float met in mid-line shares nothing with those of the next block. */
                if (mid_line && bj->block_break && bj->float_id != b->float_id) break;
                /* The rest of a float that holds floats: never cut by what is inside it. */
                if (outer_key == defer_key_block(bj)) { joined = ++j; continue; }
                outer_key = defer_key_block(bj);
                if (bj->clear_before != 0) break;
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
                    if (pa != -2 && pb2 != -2 && pa != pb2) { j = joined; break; }
                }
                joined = ++j;
            }
            if (aside && float_beside_line(cr, w, L, &s, th, content_w, doc, i, j, band_shared_box(doc, &s, i, j))) {
                i = j - 1;
                continue;
            }
            if (df.n == 0) {
                size_t past = float_place_whole(cr, w, L, &s, th, content_w, doc, i, j);
                if (past > i) {
                    i = past - 1;
                    continue;
                }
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
                /* The columns waiting belong to the boxes open now: a band outside them comes after. */
                if (df.n > 0 && s.box_depth > 0 &&
                    !box_path_has(doc, band_shared_box(doc, &s, i, j), s.box_stack[s.box_depth - 1].block_id)) {
                    flush_line(L, &s, th);
                    defer_flush(cr, w, L, &s, th, content_w, doc, &df);
                }
                int waiting = df.n;
                int nkeys = defer_split(&df, doc, i, j, douter, dnouter);
                if (nkeys > 0) {
                    /* A left float met after a line starts below it: at the line's own top it would cover
                     * the text (a pulled column, of negative margins, is meant to). */
                    if (b->block_break && s.line_open && b->float_oid >= 0 && b->float_oside == CSS_FLOAT_LEFT &&
                        b->float_oml >= 0 && b->float_omr >= 0 && b->float_oml_pct >= 0 && b->float_omr_pct >= 0) {
                        flush_line(L, &s, th);
                        if (df.anchor_set && df.anchor_top < s.cur_top) df.anchor_top = s.cur_top;
                    }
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
                    if (waiting == 0) defer_anchor_floor(&df, L, &s, doc, band_shared_box(doc, &s, i, j));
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
            int under = float_band_begin(&s, doc, i, j);
            int shared = band_shared_box(doc, &s, i, j);
            reconcile_boxes(cr, w, L, &s, th, doc, content_w, shared, i);
            float_band_place(cr, w, L, &s, th, content_w, doc, i, j, shared, under);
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
        size_t past_atom = (b->kind == RD_PARAGRAPH || b->kind == RD_LINK || b->kind == RD_HEADING)
                           ? flow_line_atom(cr, w, L, &s, th, content_w, doc, i) : i;
        if (past_atom > i) {
            i = past_atom - 1;
            continue;
        }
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
        int ctl_run = (b->kind == RD_INPUT);
        int atom_first = (icon_box >= 0 && (b->block_break || (i == 0 && doc->oof_view_root != 0)));
        if (icon_box < 0 && s.ibx_open == 0 && atom_opens_line(doc, i)) atom_first = 1;
        double atom_mb = 0.0;
        /* A <br> ends its line before the boxes of the run after it open: a pill opened first was
         * closed, empty, with the line it does not belong to. One it cuts continues on the next. */
        int after_br = (!standalone || b->kind == RD_HEADING) && b->block_break && (b->br_line & PV_BR_CONT);
        if (after_br) {
            end_line_before(L, &s, th, doc, b);
        } else if (atom_first) {
            flush_line(L, &s, th);
            /* The boxes this run is outside of end here, so their bottom margins take part
             * in the gap the atom's line opens with. */
            while (s.box_depth > 0 &&
                   !box_path_has(doc, b->block_id, s.box_stack[s.box_depth - 1].block_id))
                close_top_box(L, &s, th);
            /* prev_bottom stays for a block box the reconcile opens: it collapses with it there. */
            double amt = 0.0;
            if (b->block_break) block_margins(th, b, content_w, &amt, &atom_mb);
            /* A block box this run opens around the atom (<body> under the page's first heading) opens
             * here: the margin collapses with it, and spent before it would be lost with the gap. */
            int around = block_box_around(doc, (icon_box >= 0) ? icon_box : b->block_id);
            if (around >= 0 && !rc_box_is_open(&s, around))
                reconcile_boxes(cr, w, L, &s, th, doc, content_w, around, i);
            s.pending_gap = collapse_into_parent(L, &s, amt) ? 0.0 : bf_collapse(s.prev_bottom, amt);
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
        if (atom_first && !after_br) s.prev_bottom = atom_mb;
        if (after_br) {
            /* A forced line break inside the same block: a new line, not a new
             * block -- its margins were collapsed where the block began. */
        } else if (atom_first) {
            /* settled above, before the icon's line opened */
        } else if (standalone || b->block_break || (i == 0 && doc->oof_view_root != 0)) {
            /* (an out-of-flow region opens no line of the flow, so its first block carries no break) */
            flush_line(L, &s, th);
            /* Space before this block = its top margin collapsed with the previous
             * block's bottom margin (CSS adjacent-margin collapsing, basic). */
            double mt = 0.0, mb = 0.0;
            /* A run that starts no block has no block margins: a control inside a `<p>` that is its
             * own out-of-flow region was lowered by the paragraph's. */
            if (b->block_break || !ctl_run) block_margins(th, b, content_w, &mt, &mb);
            s.pending_gap = collapse_into_parent(L, &s, mt) ? 0.0 : bf_collapse(s.prev_bottom, mt);
            s.prev_bottom = mb;
        }
        /* The in-flow run after out-of-flow boxes whose parent had not opened: when it
         * opened that parent, their static position is the start of its first line. */
        for (int k = 0; k < noof_pend; ++k) {
            size_t pb = (size_t)oof_pend[k];
            const pv_box_def *od = rd_box_at(doc, pb);
            if (od != NULL && rc_box_is_open(&s, od->parent_id)) {
                double ox, oy;
                oof_static_xy(doc, &s, th, content_w, od, &ox, &oy);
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
                                       run_cap_in_box(&s, doc, b, avail_in),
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
    if (doc->float_view) return;   /* the page's own pass does both over the merged rows */
    align_inline_boxes(L, content_w);
    shift_relative_images(L, doc, content_w);
}
