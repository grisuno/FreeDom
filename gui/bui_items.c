/*
 * bui_items — flex/grid item measurement: root boxes, item sides, max-content and
 * min-content widths, flex base sizes (CSS Flexbox 9, Sizing 3 5).
 */

#define _GNU_SOURCE

#include "bui_shared.h"
#include "grid_tracks.h"

static item_sides item_sides_at_level_raw(const rd_doc *doc, size_t b0, size_t b1,
                                          int cid, int cont_box, double cb_w);


/* Flows block i of a nested flow (a flex/grid item, a float column; its blocks
 * end before `end`) the way the top-level loop does: an inline-level replaced element is an atomic inline of
 * its line (CSS 2.1 9.2.2 -- `<a><svg/> join</a>` is one line in an item too),
 * another replaced element gets its own row, and text flows. */
void flow_nested_block(cairo_t *cr, const browser_window *w, rc_layout *L,
                              rc_state *s, const ui_theme *th, const rd_doc *doc,
                              size_t i, size_t end, double width) {
    const rd_block *bk = rd_at(doc, i);
    if (image_alt_flows(w, bk, width)) {
        flow_text_block(cr, w, L, s, th, bk, width);
        return;
    }
    if (replaced_is_inline_level(s, bk) || replaced_opens_inline_line(doc, i, end) > 0 ||
        (s->ibx_open > 0 && s->ibx[s->ibx_open - 1].id == bk->own_box_id && bk->own_box_id >= 0 &&
         control_atom_box(doc, bk) >= 0)) {
        if (place_inline_replaced(cr, L, s, th, w, bk, width)) return;
        flush_line(L, s, th);
    }
    if (!emit_replaced_row(cr, w, L, s, th, bk, width, doc))
        flow_text_block(cr, w, L, s, th, bk, width);
}

/* Whether a run is real content, as opposed to the empty or whitespace-only
 * placeholder a decorated box with nothing in it emits: only content makes a box
 * that does not enclose it a poor candidate for the item's own box. */
static int run_is_content(const rd_block *bk) {
    if (bk->kind != RD_PARAGRAPH && bk->kind != RD_LINK && bk->kind != RD_HEADING &&
        bk->kind != RD_NOTICE)
        return 1;                               /* image, svg, control, video ... */
    if (bk->text == NULL) return 0;
    for (const char *c = bk->text; *c != '\0'; ++c)
        if (*c != ' ' && *c != '\t' && *c != '\n' && *c != '\r') return 1;
    return 0;
}

static int item_root_box_pass(const rd_doc *doc, size_t b0, size_t b1, int cbox,
                              int skip_oof, int *any) {
    int best = -1;
    int best_depth = 1 << 30;
    int distinct = 0;   /* two different candidates at the shallowest depth */
    int unboxed = 0;    /* an in-flow run that no candidate box encloses */
    *any = 0;
    for (size_t k = b0; k < b1; ++k) {
        int bid = rd_at(doc, k)->block_id;
        if (skip_oof && block_leaves_flow(doc, rd_at(doc, k))) continue;
        const int content = run_is_content(rd_at(doc, k));
        if (bid < 0) { if (content) unboxed = 1; continue; }
        /* Walk out to the box that is a CHILD of the container box (or, with no
         * container box, to the outermost box). Any box at or above the container
         * belongs to the container, not to this item. */
        int cur = -1;
        int guard = 0;
        int found = 0;
        for (int id = bid; id >= 0 && guard < 256; ++guard) {
            if (id == cbox) { cur = -1; break; }   /* reached the container itself */
            const pv_box_def *d = rd_box_at(doc, (size_t)id);
            int parent = (d != NULL) ? d->parent_id : -1;
            cur = id;
            if (parent == cbox) { found = 1; break; }   /* child of the container box */
            id = parent;
        }
        /* With a known container box, a run whose chain never passes through it is
         * not inside any item box: the walk ran out to the ROOT, and taking <html>
         * as the item's box re-opened it (min-height:100vh) inside the card. */
        if (cbox >= 0 && !found) cur = -1;
        if (cur < 0) { if (content) unboxed = 1; continue; }
        int depth = 0;
        for (int id = cur; id >= 0 && depth < 256; ++depth) {
            const pv_box_def *d = rd_box_at(doc, (size_t)id);
            id = (d != NULL) ? d->parent_id : -1;
        }
        *any = 1;
        if (depth < best_depth) { best_depth = depth; best = cur; distinct = 0; }
        else if (depth == best_depth && cur != best) distinct = 1;
    }
    /* The item's root box is the ONE box that encloses all of its runs. An item
     * with no box of its own whose children are SIBLING boxes (a `.txt` wrapper
     * holding two decorated bars) has none: taking the first child as "the item's
     * box" made it the stop for every later child, which then never opened. */
    /* A box only is the item's box when it encloses EVERY in-flow run: a paragraph
     * before a decorated <pre> is outside that box, and taking the <pre>'s as the
     * item's own opened it at the item's top, over the paragraph. */
    return (distinct || unboxed) ? -1 : best;
}

/* The in-flow runs decide the item's box: an out-of-flow run inside the item (an
 * absolute ::before, a corner badge) is not it, and taking it measured the item as
 * that generated box. Only an item whose every boxed run is out of flow falls back
 * to them (jkanime's badge-only tiles keep their box). */
static int item_root_box_in(const rd_doc *doc, size_t b0, size_t b1, int cbox) {
    int any = 0;
    int r = item_root_box_pass(doc, b0, b1, cbox, 1, &any);
    if (any) return r;
    /* Falling back to the out-of-flow runs is for an item that has NOTHING else (a
     * badge-only tile). An item with an in-flow run -- even the container's own empty
     * placeholder -- already has its content; adopting an absolute child's box as the
     * item's root painted that box in flow at the item's size (a `position:absolute`
     * <video> inside a flex frame came out as a zero-height bar). */
    for (size_t k = b0; k < b1; ++k)
        if (!block_leaves_flow(doc, rd_at(doc, k))) return r;
    return item_root_box_pass(doc, b0, b1, cbox, 0, &any);
}

/* Root box of a flex/grid item, bounded by the container box page_view stamped on
 * the item's runs (pv_run.cont_box_id). The container's own box is an ANCESTOR of
 * the items, never an item box: without the bound, items whose elements carry no box
 * of their own all resolved to the CONTAINER's box and each painted the container's
 * background over its own column -- a `justify-content:space-between` header drew its
 * band twice with the page showing through the middle. */
static int item_root_box(const rd_doc *doc, size_t b0, size_t b1) {
    return item_root_box_in(doc, b0, b1,
                            (b0 < rd_count(doc)) ? rd_at(doc, b0)->cont_box_id : -1);
}

/* Maps a css_align_kw (align-items/align-self) to the box_tree cross-axis
 * alignment it drives. BASELINE/AUTO/UNSET/space-* (align-content only, never
 * seen here) fall back to START here; the flex caller maps the initial value to
 * STRETCH itself (box_tree fills the line with it). */
int css_align_to_bt(int align_kw) {
    switch (align_kw) {
        case CSS_AK_CENTER:  return BT_ALIGN_CENTER;
        case CSS_AK_END:     return BT_ALIGN_END;
        case CSS_AK_STRETCH: return BT_ALIGN_STRETCH;
        default:              return BT_ALIGN_START;
    }
}

/* A border/outline width in px, or 0 when unset/non-positive. */
double box_edge_px(int wpx) {
    return (wpx != PV_LEN_UNSET && wpx > 0) ? (double)wpx : 0.0;
}

/* One padding edge in px: the <length-percentage> resolved against the
 * containing block WIDTH (cb_w) and floored at 0 -- padding is never negative
 * (CSS 2.1 8.4), whichever half of the value tried to make it so. Every site
 * that reads a pad_* field goes through here so the px and % halves can never
 * be honoured in one place and dropped in another. */
double box_pad_px(int px_val, int pct_pm, double cb_w) {
    double v = bx_lp_px(px_val, pct_pm, cb_w);
    return (v > 0.0) ? v : 0.0;
}

/* The declared min-width against a containing block cb_w wide (0: unknown, a percentage is then
 * cyclic and counts as none), in the box's own box-sizing units. */
double box_min_width(const pv_box_def *d, double cb_w) {
    double v = bx_lp_px(d->box_min_w > 0 ? d->box_min_w : 0, d->box_min_w_pct, cb_w);
    return (v > 0.0) ? v : 0.0;
}

/* Copies a box def's paint-time decoration (borders, radius, shadow, outline,
 * background, gradient, background-image params, generated content, and author
 * vertical dimensions) into an rc_box. Geometry (x/top/w/h), block_id, hidden
 * state and the position:relative inset offset are the caller's to set -- this is
 * only the appearance, shared by open_box (flat flow) and layout_container
 * (flex/grid items) so the two paths cannot drift into painting boxes differently. */
void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def) {
    bx->bord_tw = def->bord_tw; bx->bord_rw = def->bord_rw;
    bx->bord_bw = def->bord_bw; bx->bord_lw = def->bord_lw;
    bx->bord_ts = def->bord_ts; bx->bord_rs = def->bord_rs;
    bx->bord_bs = def->bord_bs; bx->bord_ls = def->bord_ls;
    bx->bord_tc = def->bord_tc; bx->bord_rc = def->bord_rc;
    bx->bord_bc = def->bord_bc; bx->bord_lc = def->bord_lc;
    /* Corners are resolved by the caller (they need the box's own size for the
     * percentage half); default to the px halves so a caller that has no size
     * yet still gets the author's absolute radii. */
    bx->radius_c[0] = box_edge_px(def->border_radius);
    bx->radius_c[1] = box_edge_px(def->border_radius_tr);
    bx->radius_c[2] = box_edge_px(def->border_radius_br);
    bx->radius_c[3] = box_edge_px(def->border_radius_bl);
    bx->radius_pct[0] = def->radius_tl_pct;
    bx->radius_pct[1] = def->radius_tr_pct;
    bx->radius_pct[2] = def->radius_br_pct;
    bx->radius_pct[3] = def->radius_bl_pct;
    bx->bsh_dx = def->bsh_dx; bx->bsh_dy = def->bsh_dy; bx->bsh_blur = def->bsh_blur;
    bx->bsh_spread = def->bsh_spread; bx->bsh_color = def->bsh_color;
    bx->bsh_inset = def->bsh_inset;
    bx->bsh_n = def->bsh_n;
    memcpy(bx->bsh_x, def->bsh_x, sizeof bx->bsh_x);
    bx->outline_w = def->outline_w; bx->outline_style = def->outline_style;
    bx->outline_color = def->outline_color;
    bx->outline_offset = (def->outline_offset != PV_LEN_UNSET) ? def->outline_offset : 0;
    bx->bg_rgb = def->bg_rgb;
    bx->bg_alpha = def->bg_alpha;
    bx->bg_clip = def->bg_clip;
    bx->pad_px[0] = def->pad_t; bx->pad_px[1] = def->pad_r; bx->pad_px[2] = def->pad_b; bx->pad_px[3] = def->pad_l;
    bx->pad_pct[0] = def->pad_t_pct; bx->pad_pct[1] = def->pad_r_pct;
    bx->pad_pct[2] = def->pad_b_pct; bx->pad_pct[3] = def->pad_l_pct;
    bx->grad_n = def->grad_n; bx->grad_angle = def->grad_angle;
    bx->grad_c[0] = def->grad_c0; bx->grad_c[1] = def->grad_c1;
    bx->grad_c[2] = def->grad_c2; bx->grad_c[3] = def->grad_c3;
    memcpy(bx->grad_pos, def->bg_grad_pos, sizeof bx->grad_pos);
    memcpy(bx->grad_c + 4, def->grad_more, sizeof def->grad_more);
    bx->grad_radial = def->bg_grad_radial;
    bx->rad_size = def->bg_rad_size; bx->rad_cx = def->bg_rad_cx; bx->rad_cy = def->bg_rad_cy;
    bx->rad_rx = def->bg_rad_rx; bx->rad_ry = def->bg_rad_ry;
    bx->canvas_bg = def->canvas_bg;
    bx->bg_size = def->bg_size; bx->bg_repeat = def->bg_repeat;
    memcpy(bx->bg2_geo, def->bg2_geo, sizeof bx->bg2_geo);
    bx->grad_behind = def->bg_image_url[0] != '\0';
    bx->bg_pos_x = def->bg_pos_x; bx->bg_pos_y = def->bg_pos_y;
    bx->bg_pos_x_pct = def->bg_pos_x_pct; bx->bg_pos_y_pct = def->bg_pos_y_pct;
    bx->bg_size_w = def->bg_size_w; bx->bg_size_h = def->bg_size_h;
    bx->vcenter = def->vcenter;
    bx->bg_size_w_pct = def->bg_size_w_pct; bx->bg_size_h_pct = def->bg_size_h_pct;
    bx->box_h = def->box_h; bx->box_min_h = def->box_min_h;
    bx->box_max_h = def->box_max_h; bx->box_min_w = def->box_min_w;
    bx->box_h_set = def->box_h_set;
    bx->box_max_h_zero = def->box_max_h_zero;
    bx->legend = def->legend;
    bx->col_grow = def->col_grow; bx->col_mauto = def->col_mauto;
    bx->aspect_num = def->aspect_num; bx->aspect_den = def->aspect_den;
}

/* Fills an item_sides from an already-chosen root box, resolving each edge's
 * <length-percentage> against `cb_w` -- the containing block WIDTH, which is
 * the basis for all four padding and margin percentages (CSS 2.1 8.3/8.4). */
static item_sides item_sides_from_box(const rd_doc *doc, int box, double cb_w) {
    item_sides sd;
    memset(&sd, 0, sizeof sd);
    sd.box = box;
    const pv_box_def *d = (sd.box >= 0) ? rd_box_at(doc, (size_t)sd.box) : NULL;
    if (d == NULL) return sd;
    sd.pl = box_pad_px(d->pad_l, d->pad_l_pct, cb_w);
    sd.pr = box_pad_px(d->pad_r, d->pad_r_pct, cb_w);
    sd.pt = box_pad_px(d->pad_t, d->pad_t_pct, cb_w);
    sd.pb = box_pad_px(d->pad_b, d->pad_b_pct, cb_w);
    sd.bl = box_edge_px(d->bord_lw); sd.br = box_edge_px(d->bord_rw);
    sd.bt = box_edge_px(d->bord_tw); sd.bb = box_edge_px(d->bord_bw);
    /* box_l/box_r are margin + padding; a negative margin is legitimate (Flexbox 9.7 sizes the
     * item by its outer box), so only an edge the cascade never wrote is forced to 0. */
    if (d->box_l != PV_LEN_UNSET || d->box_l_pct != 0)
        sd.ml = bx_lp_px(d->box_l, d->box_l_pct, cb_w) - sd.pl;
    if (d->box_r != PV_LEN_UNSET || d->box_r_pct != 0)
        sd.mr = bx_lp_px(d->box_r, d->box_r_pct, cb_w) - sd.pr;
    return sd;
}

/* True iff box `id` is a STRICT descendant of `anc` in the box tree (or anc < 0,
 * which means "no container box", where any box qualifies). Bounded walk. */
static int box_is_strict_descendant(const rd_doc *doc, int id, int anc) {
    if (id < 0) return 0;
    if (anc < 0) return 1;
    if (id == anc) return 0;
    for (int guard = 0; id >= 0 && guard < 256; ++guard) {
        const pv_box_def *d = rd_box_at(doc, (size_t)id);
        int parent = (d != NULL) ? d->parent_id : -1;
        if (parent == anc) return 1;
        id = parent;
    }
    return 0;
}

/* The horizontal edges (padding + border + margin) of the boxes that sit BETWEEN a flex
 * item's own box and the nested container it holds: the nested container's box and every
 * wrapper up to, not including, the item box. item_sides_at_level_raw climbs from the
 * container's box to the item box and reports only the item box's sides, and
 * nested_cont_basis measures only the container's items, so the padding of a container
 * wrapped in an undecorated item was counted by nobody: Vue's `div.vt-flyout >
 * button{display:flex;padding:0 12px} > span{display:flex}` measured 24px short and its
 * nowrap label broke one letter per line. 0 when the item box IS the container's box or
 * the chain does not reach it. Each wrapper also applies its own used width
 * (nested_wrap_outer): `inner` in, the contribution through every wrapper out. */
double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box,
                                int outer_box, double inner) {
    const pv_cont_def *ccd = (child_cid >= 0) ? rd_cont_at(doc, (size_t)child_cid) : NULL;
    /* An item with no box of its own (an undecorated <form>) still has its wrappers:
     * they end at the OUTER container's box. */
    int stop = (item_box >= 0) ? item_box : outer_box;
    if (ccd == NULL || stop < 0 || ccd->box_id < 0 || ccd->box_id == stop) return inner;
    double acc = inner;
    int id = ccd->box_id;
    for (int guard = 0; id >= 0 && guard < 256; ++guard) {
        if (id == stop) return acc;
        const pv_box_def *d = rd_box_at(doc, (size_t)id);
        if (d == NULL) return inner;
        item_sides es = item_sides_from_box(doc, id, 0.0);
        double edges = es.pl + es.pr + es.bl + es.br;
        /* A wrapper is a block: its max-content contribution is its USED width (CSS
         * Sizing 3 5.1) -- a declared px width, then capped by a px max-width and floored
         * by a px min-width, in its box-sizing units. A percentage is cyclic here (auto).
         * Facebook's login form `div{width:calc(100vw - 104px);max-width:546px}` between a
         * centred column item and its fields measured as the fields alone (180px). */
        int bb = (d->box_sizing == CSS_BOXS_BORDER);
        double used = bb ? acc + edges : acc;
        if (d->box_w > 0 && d->box_w_pct == 0) used = (double)d->box_w;
        if (d->box_mw > 0 && d->box_mw_pct == 0 && used > (double)d->box_mw) used = (double)d->box_mw;
        if (d->box_min_w > 0 && used < (double)d->box_min_w) used = (double)d->box_min_w;
        acc = (bb ? used : used + edges)
            + (es.ml > 0.0 ? es.ml : 0.0) + (es.mr > 0.0 ? es.mr : 0.0);
        id = d->parent_id;
    }
    return inner;
}

/* The advance of one collapsed word space in the font of block `b`: what separates two
 * inline-level atoms written with white space between them (the worker has no fonts, so
 * the space travels as a marker). The caller's font state is preserved. */
static double block_space_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
                             const rd_doc *doc, const rd_block *b) {
    if (cr == NULL || b == NULL) return 0.0;
    double size; int bold, italic, underline; ui_rgb color;
    block_text_style(w, th, b, &size, &bold, &italic, &underline, &color);
    int family = b->font_family;
    if (family == CSS_FF_UNSET && doc->author_css && !w->force_theme) family = CSS_FF_SERIF;
    cairo_save(cr);
    content_font_ex(cr, size, bold, italic, family, b->fontface, tsh_local_handle(b->font_list));
    double sp = measure_slice(cr, " ", 1);
    cairo_restore(cr);
    return (sp > 0.0) ? sp : 0.0;
}

/* item_sides for one item of container `cid`, plus the word space that precedes an atom
 * of a MIXED anonymous inline-block row (PV_BR_ATOM_SPACE, spec/page_view.md "El espacio
 * entre atomos"): it is space outside the atom, so it joins the item's left margin. */
item_sides item_sides_at_level(cairo_t *cr, const browser_window *w, const ui_theme *th,
                                      const rd_doc *doc, size_t b0, size_t b1,
                                      int cid, int cont_box, double cb_w) {
    item_sides sd = item_sides_at_level_raw(doc, b0, b1, cid, cont_box, cb_w);
    const rd_block *b = rd_at(doc, b0);
    if (b != NULL && (b->br_line & PV_BR_ATOM_SPACE) && b->cont_id == cid) {
        const pv_cont_def *cd = rd_cont_at(doc, (size_t)cid);
        if (cd != NULL && cd->anon_row) sd.ml += block_space_px(cr, w, th, doc, b);
    }
    return sd;
}

/* The sides proper. A NESTED container item takes the
 * child container's OWN box, not item_root_box's answer: item_root_box derives the
 * box from the run's cont_box_id, which for a nested run names the INNER container's
 * rect -- so it returned one of the inner ITEMS' boxes (a single <span>'s pill) and
 * the nested item inherited that box's padding and, worse, painted its decoration at
 * the inner item's size. The child's box must still be a strict descendant of this
 * container's box, the same rule item_root_box applies, or it is not an item box. */
static item_sides item_sides_at_level_raw(const rd_doc *doc, size_t b0, size_t b1,
                                          int cid, int cont_box, double cb_w) {
    int child = child_cont_at_level(doc, rd_at(doc, b0), cid);
    /* The nested container IS the item only when it holds the whole item: an
     * item whose content continues after it (a loader box, then a paragraph)
     * is some ancestor of the container, and taking the container's box -- its
     * declared height -- cut the rest of the item off. */
    for (size_t k = b0 + 1; child >= 0 && k < b1; ++k) {
        /* An out-of-flow run (an overlay link, a badge) is not part of the item's
         * flow: it forms no item and sits in no container, so it must not veto
         * the "the nested container holds the whole item" answer. */
        if (block_leaves_flow(doc, rd_at(doc, k))) continue;
        if (child_cont_at_level(doc, rd_at(doc, k), cid) != child) child = -1;
    }
    if (child >= 0) {
        const pv_cont_def *ccd = rd_cont_at(doc, (size_t)child);
        int cbox = (ccd != NULL) ? ccd->box_id : -1;
        if (!box_is_strict_descendant(doc, cbox, cont_box)) cbox = -1;
        /* The ITEM is the child of this container's box: a wrapper between the two (a
         * `width:65%;margin-right:-10%` block around a nested flex frame) owns the item's
         * size, margins and padding, not the nested container (CSS Flexbox 4: the items are
         * the container's in-flow children). With no wrapper the container's box already is
         * that child and the climb does not move. */
        for (int guard = 0; cbox >= 0 && guard < 256; ++guard) {
            const pv_box_def *wd = rd_box_at(doc, (size_t)cbox);
            if (wd == NULL || wd->parent_id < 0 || wd->parent_id == cont_box) break;
            cbox = wd->parent_id;
        }
        return item_sides_from_box(doc, cbox, cb_w);
    }
    /* An explicit container box wins over the run's stamp: a synthesised table has
     * no stamp, and the caller computed the box every cell shares. */
    int root = (cont_box >= 0) ? item_root_box_in(doc, b0, b1, cont_box)
                               : item_root_box(doc, b0, b1);
    /* A box that is the OWN box of a container nested DEEPER in this item (below the
     * container that is the item itself) belongs to that container, which lays itself
     * out inside it and is adopted one level down: adopting it here as well
     * applied its padding twice (an undecorated <li> > flex <div> > padded flex
     * <div>, plus an overlay link the nested container cannot hold, is the
     * Webflow navbar). */
    if (root >= 0) {
        int c = rd_at(doc, b0)->cont_id;
        for (int guard = 0; c >= 0 && c != cid && guard < PV_CONT_DEPTH + 2; ++guard) {
            const pv_cont_def *cd = rd_cont_at(doc, (size_t)c);
            if (cd == NULL || cd->parent_id == cid) break;   /* the item's own container */
            if (cd->box_id == root) { root = -1; break; }
            c = cd->parent_id;
        }
    }
    return item_sides_from_box(doc, root, cb_w);
}

int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid) {
    /* The box to resolve is the one enclosing the container LEVEL being laid out, so
     * ask that level's descriptor first. The per-run `cont_box_id` stamp answers for
     * the run's INNERMOST container, which is a different question as soon as
     * containers nest -- and it answers with the first ITEM's own box, so the parent
     * was laid out inside its own child. Measured: a `.row{display:flex}` of
     * `.cell{width:25%;display:flex}` cards was given a 200px containing block (the
     * first cell's width) instead of the row's 936, so nothing could fit beside
     * anything and a four-across grid became one card per line.
     *
     * page_view stamps pv_cont_def.box_id with the container element's OWN box when
     * it has one, else its nearest ancestor wrapper -- exactly the containing block
     * this needs. */
    if (cid >= 0) {
        const pv_cont_def *cd = rd_cont_at(doc, (size_t)cid);
        if (cd != NULL && cd->box_id >= 0) return cd->box_id;
        /* A descriptor with no box (undecorated container) must NOT fall through
         * to one run's stamp below: that stamp answers for the run's INNERMOST
         * container, and when the run sits in a nested item it IS an item box --
         * so the parent laid out inside its own child (a .row of 25% cards got
         * the first card's 200px as containing block: one card per line).
         * The items' common parent is computed by the agreement loop; only a
         * synthesised table (no descriptors to disagree) keeps the stamp. */
        if (cd != NULL && !cd->is_table) {
            int parent = -1;
            int seen = 0;
            for (size_t k = start; k < end; ) {
                size_t j = k + 1;
                /* Items OF THIS LEVEL: a run's cont_item answers for its innermost
                 * container, so buttons of an anonymous row nested in this
                 * container's single item looked like two items whose common parent
                 * was that item's own box -- which then opened full-width as if it
                 * were the container (github's tab pill). */
                int item = item_at_level(doc, rd_at(doc, k), cid);
                /* A dropdown hanging out of flow from an item is none: its own boxes say nothing here. */
                if (item < 0 && block_leaves_flow(doc, rd_at(doc, k))) { k = j; continue; }
                while (j < end && item >= 0 && item_at_level(doc, rd_at(doc, j), cid) == item) ++j;
                int rb = item_root_box(doc, k, j);
                if (rb >= 0) {
                    const pv_box_def *d = rd_box_at(doc, (size_t)rb);
                    int p = (d != NULL) ? d->parent_id : -1;
                    if (!seen) { parent = p; seen = 1; }
                    else if (p != parent) return -1;
                }
                k = j;
            }
            return seen ? parent : -1;
        }
    }
    /* Fallback for runs whose container carries no descriptor box (a collected table
     * grid is synthesised and stamps none) or no descriptor at all (older views). */
    if (start < rd_count(doc)) {
        int stamped = rd_at(doc, start)->cont_box_id;
        if (stamped >= 0) return stamped;
    }
    int parent = -1;
    int seen = 0;
    for (size_t k = start; k < end; ) {
        size_t j = k + 1;
        int item = rd_at(doc, k)->cont_item;
        while (j < end && rd_at(doc, j)->cont_item == item && item >= 0) ++j;
        int rb = item_root_box(doc, k, j);
        if (rb >= 0) {
            const pv_box_def *d = rd_box_at(doc, (size_t)rb);
            int p = (d != NULL) ? d->parent_id : -1;
            if (!seen) { parent = p; seen = 1; }
            else if (p != parent) return -1;
        }
        k = j;
    }
    return seen ? parent : -1;
}

/* Intrinsic main-axis width (px) of a REPLACED block (image/svg/video/form control)
 * for flex-basis measurement. Returns < 0 for a non-replaced block, telling the
 * caller to flow it as text instead. This mirrors the box emit_replaced_row lays out,
 * but yields the ELEMENT's own size, not the column width the row records in bg_w --
 * measuring the raw SVG markup or an <img>'s alt text as prose inflated a 24px icon's
 * flex-basis to hundreds of px, so a nav's icons spread across the whole line and the
 * label beside them shrank to one word per row (spec/page_view.md, jkanime/slashdot). */
static double replaced_item_width(cairo_t *cr, const browser_window *w, const rd_block *b) {
    if (b->kind == RD_SVG) {
        double sw, sh;
        svg_intrinsic_size(b, &sw, &sh);
        repl_edges ed = replaced_edges(w->doc, b, FLEX_MEASURE_W);
        return sw + repl_edges_x(&ed);
    }
    if (b->kind == RD_IMAGE) {
        double dw, dh;
        repl_edges ed = replaced_edges(w->doc, b, FLEX_MEASURE_W);
        if (b->box_w_pct > 0) {
            /* A percentage width is cyclic here and counts as auto: the picture's own width, or the
             * one its height gives (CSS Sizing 3 5.2.1). Its min-content is what is zero (5.2.2). */
            rd_block own = *b;
            double least = image_min_width(w->doc, b);
            own.box_w_pct = 0;
            own.video_w = -1;
            if (!b->img_h_css) own.video_h = -1;   /* followed from the width that is not there */
            dw = 0.0;
            if (!image_display_size(w, &own, FLEX_MEASURE_W, &dw, &dh)) dw = 0.0;
            if (dw < least) dw = least;
            return dw > 0.0 ? dw + repl_edges_x(&ed) : 0.0;
        }
        if (image_display_size(w, b, FLEX_MEASURE_W, &dw, &dh))
            return dw + repl_edges_x(&ed);
        /* An unavailable image with declared dimensions still reserves that box
         * (HTML broken-image parity) -- and the painter already draws it at that
         * size. Measuring the alt text instead made the measure and the paint
         * disagree about the same element: a wikipedia thumbnail measured 0 (its
         * alt is empty) while painting 250px, so the float that contained it was
         * never shrink-wrapped. Same helper as emit_replaced_row, so they cannot
         * drift again. */
        if (placeholder_display_size(w->doc, b, FLEX_MEASURE_W, &dw, &dh))
            return dw + repl_edges_x(&ed);
        return -1.0;   /* nothing declared either: measure the alt text instead */
    }
    if (b->kind == RD_VIDEO) {
        repl_edges ed = replaced_edges(w->doc, b, FLEX_MEASURE_W);
        double dw, dh;
        video_display_size(w, b, FLEX_MEASURE_W, &dw, &dh);
        return dw + repl_edges_x(&ed);
    }
    if (b->kind == RD_INPUT)
        return (cr != NULL) ? control_content_width(cr, w, b, FLEX_MEASURE_W) : UI_INPUT_WIDTH;
    return -1.0;
}

/* Outer width of a run that is an EMPTY inline-block with a declared width (an icon
 * atom), 0 otherwise -- the same edges reconcile_boxes_below spends placing it. */
/* The outer width of the px-sized inline-block box d (its border box plus positive
 * margins), or 0 when d is not one. */
static double sized_atom_outer_w(const pv_box_def *d) {
    if (d == NULL || d->display != CSS_DISP_INLINE_BLOCK || d->box_w <= 0 || d->box_w_pct != 0)
        return 0.0;
    double pl = box_pad_px(d->pad_l, d->pad_l_pct, 0.0) + box_edge_px(d->bord_lw);
    double pr = box_pad_px(d->pad_r, d->pad_r_pct, 0.0) + box_edge_px(d->bord_rw);
    double ml = bx_lp_px(d->box_l, 0, 0.0) - box_pad_px(d->pad_l, d->pad_l_pct, 0.0);
    double mr = bx_lp_px(d->box_r, 0, 0.0) - box_pad_px(d->pad_r, d->pad_r_pct, 0.0);
    double bw = (double)d->box_w;
    if (d->box_sizing != CSS_BOXS_BORDER) bw += pl + pr;
    else if (bw < pl + pr) bw = pl + pr;   /* the content box is never negative */
    return bw + (ml > 0.0 ? ml : 0.0) + (mr > 0.0 ? mr : 0.0);
}

double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk) {
    if (bk->kind != RD_PARAGRAPH || bk->block_id < 0 ||
        (bk->text != NULL && bk->text[0] != '\0'))
        return 0.0;
    return sized_atom_outer_w(rd_box_at(doc, (size_t)bk->block_id));
}

/* The content width a run's OWN block-level box declares in px (CSS 2.1 10.2), or 0
 * when it declares none, declares a percentage (cyclic inside a max-content measure:
 * auto, Sizing 3 section 5.2.1) or is not a block. Only the run that opens the box
 * answers, so a box with several runs is counted once. */
static double sized_block_content_w(const rd_doc *doc, const rd_block *bk) {
    if (bk->block_id < 0 || !bk->block_break) return 0.0;
    /* An item without a box sits in its container's: that width is the container's. */
    const pv_cont_def *cd = (bk->cont_id >= 0) ? rd_cont_at(doc, (size_t)bk->cont_id) : NULL;
    if (cd != NULL && cd->box_id == bk->block_id) return 0.0;
    return box_declared_content_w(rd_box_at(doc, (size_t)bk->block_id));
}

/* The px `min-width` of the box a run opens, a floor of what it contributes (Sizing 3 5.1): an empty
 * `width:100%; min-width:600px` picture frame measured as nothing. Content px, 0 when there is none. */
static double block_floor_w(const rd_doc *doc, const rd_block *bk) {
    const pv_box_def *d = (bk->block_id >= 0 && bk->block_break) ? rd_box_at(doc, (size_t)bk->block_id) : NULL;
    const pv_cont_def *cd = (bk->cont_id >= 0) ? rd_cont_at(doc, (size_t)bk->cont_id) : NULL;
    if (d == NULL || d->box_min_w <= 0 || (cd != NULL && cd->box_id == bk->block_id) ||
        (d->display != CSS_DISP_UNSET && d->display != CSS_DISP_BLOCK && d->display != CSS_DISP_LIST_ITEM)) return 0.0;
    double v = (double)d->box_min_w;
    if (d->box_sizing == CSS_BOXS_BORDER)
        v -= box_pad_px(d->pad_l, d->pad_l_pct, 0.0) + box_pad_px(d->pad_r, d->pad_r_pct, 0.0)
           + box_edge_px(d->bord_lw) + box_edge_px(d->bord_rw);
    return (v > 0.0) ? v : 0.0;
}

/* The content width a block-level box declares in px, 0 when it declares none. */
double box_declared_content_w(const pv_box_def *d) {
    /* UNSET is the element's own UA display: a box that opens a block break is a block. */
    if (d == NULL || d->box_w <= 0 || d->box_w_pct != 0) return 0.0;
    if (d->display != CSS_DISP_UNSET && d->display != CSS_DISP_BLOCK &&
        d->display != CSS_DISP_LIST_ITEM) return 0.0;
    double cw = (double)d->box_w;
    /* The USED width: a px max-width caps it and a px min-width floors it (CSS 2.1
     * 10.4), in the same box-sizing units. Facebook's login form is `width:calc(100vw -
     * 104px); max-width:546px` and measured 908, so its centred column took the line. */
    if (d->box_mw > 0 && d->box_mw_pct == 0 && (double)d->box_mw < cw) cw = (double)d->box_mw;
    if (d->box_min_w > 0 && (double)d->box_min_w > cw) cw = (double)d->box_min_w;
    if (d->box_sizing == CSS_BOXS_BORDER)
        cw -= box_pad_px(d->pad_l, d->pad_l_pct, 0.0) + box_pad_px(d->pad_r, d->pad_r_pct, 0.0)
            + box_edge_px(d->bord_lw) + box_edge_px(d->bord_rw);
    return (cw > 0.0) ? cw : 0.0;
}

/* The outermost flex/grid container run bk belongs to, when that container is
 * block-level (not an anonymous inline-block row), or -1. Two runs under DIFFERENT such
 * containers sit on different lines of their block flow: each container is a block box,
 * whatever its own items do inside (jkanime's fixed nav: one `<a display:flex>` per
 * entry, measured as one line "Inicio Directorio Comunidad" and three times too wide). */
static int top_block_cont(const rd_doc *doc, const rd_block *bk) {
    int top = -1;
    size_t nc = rd_cont_count(doc);
    for (int c = bk->cont_id, n = 0; c >= 0 && (size_t)c < nc && n <= PV_CONT_DEPTH; ++n) {
        const pv_cont_def *cd = rd_cont_at(doc, (size_t)c);
        if (cd == NULL) break;
        top = c;
        c = cd->parent_id;
    }
    if (top < 0) return -1;
    const pv_cont_def *td = rd_cont_at(doc, (size_t)top);
    return (td != NULL && !td->anon_row) ? top : -1;
}

/* A line of nothing but collapsible white space does not exist (CSS 2.1 16.6.1). */
static int blank_row(const rc_layout *M, const rc_row *r) {
    for (size_t k = r->first; k < r->first + r->count; ++k) {
        const rc_frag *f = &M->frags[k];
        if (f->repl != NULL || f->text == NULL) return 0;
        if (f->len > 1 || (f->len == 1 && f->text[0] != ' ')) return 0;
    }
    return 1;
}

enum { ICHAIN_MAX = 8, ATOM_RUNS_MAX = 64 };

/* The runs around k that sit in inline-block `id` are one line: no break inside it. */
static int atom_is_one_line(const rd_doc *doc, size_t b0, size_t b1, size_t k, int id) {
    size_t first = k, seen = 0;
    while (first > b0 && box_path_has(doc, rd_at(doc, first - 1)->block_id, id))
        if (++seen > ATOM_RUNS_MAX) return 0; else --first;
    for (size_t j = first + 1; j < b1 && box_path_has(doc, rd_at(doc, j)->block_id, id); ++j)
        if (rd_at(doc, j)->block_break || ++seen > ATOM_RUNS_MAX) return 0;
    return 1;
}

/* The inline-level boxes around run k, innermost first and below `root`, whose sides the text measure
 * spends on the line. `atoms`: one-line inline-blocks too (a min-content measure breaks inside them, so
 * there item_inner_inset answers). *above = the first box left out. A px-sized atom of the run's own is
 * already whole in the measure. */
static int inline_chain(const rd_doc *doc, size_t b0, size_t b1, size_t k, int root, int atoms,
                        int out[ICHAIN_MAX], int *above) {
    const rd_block *bk = rd_at(doc, k);
    int n = 0, id = bk->block_id;
    const pv_box_def *d = (id >= 0 && id != root) ? rd_box_at(doc, (size_t)id) : NULL;
    if (d != NULL && bk->kind == RD_PARAGRAPH && sized_atom_outer_w(d) > 0.0) id = d->parent_id;
    while (id >= 0 && id != root && n < ICHAIN_MAX) {
        d = rd_box_at(doc, (size_t)id);
        if (d == NULL) break;
        if (d->display != CSS_DISP_INLINE_BOX &&
            !(atoms && d->display == CSS_DISP_INLINE_BLOCK && d->box_w <= 0 &&
              atom_is_one_line(doc, b0, b1, k, id))) break;
        out[n++] = id;
        id = d->parent_id;
    }
    *above = id;
    return n;
}

static int chain_has(const int *chain, int n, int id) {
    for (int i = 0; i < n; ++i) if (chain[i] == id) return 1;
    return 0;
}

/* Margin, border and padding of one side of an inline-level box (a negative margin counts as none). */
static double inline_side_w(const pv_box_def *d, int right) {
    double p = right ? box_pad_px(d->pad_r, d->pad_r_pct, 0.0) : box_pad_px(d->pad_l, d->pad_l_pct, 0.0);
    double m = bx_lp_px(right ? d->box_r : d->box_l, 0, 0.0) - p;
    return p + box_edge_px(right ? d->bord_rw : d->bord_lw) + (m > 0.0 ? m : 0.0);
}

/* What an inline-block's `min-width` adds after content that is `used` wide. */
static double inline_floor_slack(const pv_box_def *d, double used) {
    if (d->display != CSS_DISP_INLINE_BLOCK || d->box_min_w <= 0) return 0.0;
    double edges = (d->box_sizing != CSS_BOXS_BORDER) ? 0.0
                 : box_pad_px(d->pad_l, d->pad_l_pct, 0.0) + box_pad_px(d->pad_r, d->pad_r_pct, 0.0)
                   + box_edge_px(d->bord_lw) + box_edge_px(d->bord_rw);
    double slack = (double)d->box_min_w - edges - used;
    return (slack > 0.0) ? slack : 0.0;
}

/* Where the chain of a run without a root box ends: its container's own box. */
static int measure_root(const rd_doc *doc, size_t k, int root) {
    if (root >= 0) return root;
    int c = rd_at(doc, k)->cont_id;
    const pv_cont_def *cd = (c >= 0) ? rd_cont_at(doc, (size_t)c) : NULL;
    return (cd != NULL) ? cd->box_id : -1;
}

/* The out-of-flow box whose content [b0, b1) is: the root's, or the first run's (-1: normal flow). */
int measure_flow(const rd_doc *doc, size_t b0, size_t b1, int root) {
    if (b0 >= b1) return -1;
    return bt_oof_anchor(doc->boxes, rd_box_count(doc), root >= 0 ? root : rd_at(doc, b0)->block_id);
}

/* The horizontal padding, border and margin of the boxes between run k and `root` that inline_chain leaves
 * out (a padded `<a style=display:block>` inside an inline-block `<li>`). */
static double run_inner_inset(const rd_doc *doc, size_t b0, size_t b1, size_t k, int root, int atoms) {
    size_t nbox = rd_box_count(doc);
    int stop = measure_root(doc, k, root);
    if (stop < 0) return 0.0;
    int chain[ICHAIN_MAX], id;
    (void)inline_chain(doc, b0, b1, k, stop, atoms, chain, &id);
    double acc = 0.0;
    for (size_t steps = 0; id >= 0 && id != stop && (size_t)id < nbox && steps <= nbox; ++steps) {
        item_sides sd = item_sides_from_box(doc, id, 0.0);
        acc += sd.pl + sd.pr + sd.bl + sd.br + sd.ml + sd.mr;
        id = rd_box_at(doc, (size_t)id)->parent_id;
    }
    return id == stop ? acc : 0.0;
}

/* The widest of them over [b0, b1). */
static double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root, int atoms, int flow) {
    double best = 0.0;
    for (size_t k = b0; k < b1; ++k) {
        const rd_block *bk = rd_at(doc, k);
        if (block_leaves_flow(doc, bk) && bt_oof_anchor(doc->boxes, rd_box_count(doc), bk->block_id) != flow) continue;
        double in = run_inner_inset(doc, b0, b1, k, root, atoms);
        if (in > best) best = in;
    }
    return best;
}

/* The run at or after `from` whose text the fragment shows, or b1. */
static size_t run_of_frag(const rd_doc *doc, size_t from, size_t b1, const rc_frag *f) {
    const char *t = f->src != NULL ? f->src : f->text;
    for (size_t k = from; k < b1 && t != NULL; ++k) {
        const rd_block *bk = rd_at(doc, k);
        if (bk->text != NULL && (uintptr_t)t >= (uintptr_t)bk->text &&
            (uintptr_t)t <= (uintptr_t)bk->text + strlen(bk->text)) return k;
    }
    return b1;
}

/* The widest line of the runs, with the boxes between it and `root`: each line has its own, so the 40px of
 * a nested list are not added to the long line above it. */
static double measure_runs_w(cairo_t *cr, const browser_window *w,
                                const ui_theme *th, const rd_doc *doc,
                                size_t b0, size_t b1, double measure_w, int root, int atoms, int cell) {
    rc_layout M;
    rc_state  si;
    rc_layout_reset(&M, 1);
    rc_state_reset(&si);
    double repl_max = 0.0;
    double atom_line_max = 0.0;
    size_t nbx = rd_box_count(doc);
    int anchor0 = measure_flow(doc, b0, b1, root);
    int prev[ICHAIN_MAX], nprev = 0;
    double from[ICHAIN_MAX] = {0};               /* where the content of prev[i] begins on its line */
    for (size_t k = b0; k < b1; ++k) {
        const rd_block *bk = rd_at(doc, k);
        /* What is not in this flow takes no width in it: an absolutely positioned
         * badge or a faceless control inside an item never sizes the item. */
        if (bk->kind == RD_INPUT && rd_input_invisible(bk->input_type)) continue;
        if (block_leaves_flow(doc, bk)
            && bt_oof_anchor(doc->boxes, nbx, bk->block_id) != anchor0) continue;
        if (k > b0) {
            int tc = top_block_cont(doc, bk), pc = top_block_cont(doc, rd_at(doc, k - 1));
            if (bk->block_break || (tc != pc && (tc >= 0 || pc >= 0))) flush_line(&M, &si, th);
        }
        si.bg_rgb = -1;
        /* The sides of an inline-level box are spent on its line where it opens and closes, as the
         * layout does (reconcile_boxes_below, leave_inline_box): a label measured without them
         * wrapped inside its own pill. */
        int chain[ICHAIN_MAX], next[ICHAIN_MAX], above, nnext = 0;
        int nchain = inline_chain(doc, b0, b1, k, measure_root(doc, k, root), atoms, chain, &above);
        double el = 0.0;
        for (int i = 0; i < nchain; ++i)
            if (!chain_has(prev, nprev, chain[i])) el += inline_side_w(rd_box_at(doc, (size_t)chain[i]), 0);
        double kept[ICHAIN_MAX];
        for (int i = 0; i < nchain; ++i) {
            kept[i] = -1.0;
            for (int j = 0; j < nprev; ++j) if (prev[j] == chain[i]) kept[i] = from[j];
        }
        memcpy(prev, chain, sizeof prev);
        nprev = nchain;
        if (el > 0.0) {
            open_line(&M, &si);
            if (si.prev_ended_ws && (M.nfrag > si.line_first || si.line_atoms > 0)) {
                si.pen_x += si.prev_space_w;
                si.prev_ended_ws = 0;
            }
            si.pen_x += el;
        }
        for (int i = 0; i < nchain; ++i)
            from[i] = (kept[i] >= 0.0) ? kept[i]
                    : si.pen_x + ((si.line_open && si.prev_ended_ws) ? si.prev_space_w : 0.0);
        /* A replaced element contributes its own intrinsic box, not the width of its
         * markup/alt flowed as text. An inline-level one is an atom of its line, so
         * it adds to that line's width exactly as the layout places it
         * (flow_nested_block); one on its own row counts as max, not sum. */
        /* A px-sized inline-block is an atom of its line WITH its text too (an icon
         * font's `:before{display:inline-block;width:1em}` glyph): the layout spends its
         * box, never the glyph's advance, so the measure spends the box once, at the run
         * that opens it. */
        const pv_box_def *abd = (bk->kind == RD_PARAGRAPH && bk->block_id >= 0)
                              ? rd_box_at(doc, (size_t)bk->block_id) : NULL;
        double sized_ib = (abd != NULL && bk->text != NULL && bk->text[0] != '\0')
                        ? sized_atom_outer_w(abd) : 0.0;
        int again = sized_ib > 0.0 && k > b0 && rd_at(doc, k - 1)->block_id == bk->block_id;
        double rw = replaced_item_width(cr, w, bk);
        double aw = (sized_ib > 0.0) ? sized_ib : empty_atom_outer_w(doc, bk);
        double dw = (cell >= 0 && bk->block_id == cell) ? 0.0 : sized_block_content_w(doc, bk);
        double floor_w = (cell >= 0 && bk->block_id == cell) ? 0.0 : block_floor_w(doc, bk);
        if (floor_w > repl_max) repl_max = floor_w;
        if (again) {
            /* spent by the run that opened it */
        } else if (dw > 0.0) {
            /* A block with a definite width contributes that width to its container's
             * max-content size (CSS Sizing 3 section 5.1), whatever its text measures:
             * the 16px logo link inside lobste.rs' flex `<h1>` measured as empty. Its
             * padding and border are item_inner_inset's to add. */
            if (dw > repl_max) repl_max = dw;
        } else if (aw > 0.0) {
            /* A sized empty inline-block (an icon `<i>` before a label) is an atom of
             * the line: the layout spends its width (reconcile_boxes_below), so the
             * measure must too, or the label wraps inside a float sized without it. */
            open_line(&M, &si);
            if (si.prev_ended_ws && (M.nfrag > si.line_first || si.line_atoms > 0)) {
                si.pen_x += si.prev_space_w;
                si.prev_ended_ws = 0;
            }
            si.pen_x += aw;
            ++si.line_atoms;
            if (si.pen_x > atom_line_max) atom_line_max = si.pen_x;
        } else if (rw >= 0.0) {
            /* Asked at a narrow width the placed picture shrinks to it, but the min-content of one with
             * a definite size is that size: a `td{width:18px}` around a bordered 18px logo is 20px. */
            const pv_box_def *od = (bk->own_box_id >= 0) ? rd_box_at(doc, (size_t)bk->own_box_id) : NULL;
            if (bk->kind != RD_INPUT && od != NULL && bk->box_w_pct == 0 && od->box_w_pct == 0
                && od->box_mw_pct == 0 && rw > repl_max)
                repl_max = rw;
            if ((replaced_is_inline_level(&si, bk) || replaced_opens_inline_line(doc, k, b1) > 0
                 || control_atom_box(doc, bk) >= 0)
                && place_inline_replaced(cr, &M, &si, th, w, bk, measure_w)) {
                /* placed on the line as an atom */
            } else if (rw > repl_max) {
                repl_max = rw;
            }
        } else {
            flow_text_block(cr, w, &M, &si, th, bk, measure_w);
        }
        if (nchain > 0 && k + 1 < b1)
            nnext = inline_chain(doc, b0, b1, k + 1, measure_root(doc, k + 1, root), atoms, next, &above);
        double er = 0.0;
        for (int i = 0; i < nchain; ++i)
            if (!chain_has(next, nnext, chain[i])) {
                const pv_box_def *cd = rd_box_at(doc, (size_t)chain[i]);
                er += inline_side_w(cd, 1) +
                      inline_floor_slack(cd, si.pen_x > from[i] ? si.pen_x - from[i] : si.pen_x);
            }
        if (er > 0.0 && si.line_open) {
            si.pen_x += er;
            if (si.pen_x > atom_line_max) atom_line_max = si.pen_x;
        }
    }
    flush_line(&M, &si, th);
    const double inset = item_inner_inset(doc, b0, b1, root, atoms, anchor0);
    double maxw = ((repl_max > atom_line_max) ? repl_max : atom_line_max) + inset;
    size_t run = b0;
    for (size_t r = 0; r < M.nrow; ++r) {
        const rc_row *rr = &M.rows[r];
        if (rr->count == 0 || rr->first + rr->count > M.nfrag) continue;
        if (blank_row(&M, rr)) continue;
        const rc_frag *last = &M.frags[rr->first + rr->count - 1];
        /* `position: relative` only moves the painted fragment (valign_offset_line); the
         * line still holds it where it was laid out, so the measure must too: slashdot's
         * `left:-5px` arrow made its "Firehose" label 5px short and pushed it to a 2nd line. */
        double lw = last->x - last->rel_dx + last->width;
        if (inset > 0.0) {
            size_t at = run_of_frag(doc, run, b1, last);
            if (at < b1) run = at;
            lw += at < b1 ? run_inner_inset(doc, b0, b1, at, root, atoms) : inset;
        }
        if (lw > maxw) maxw = lw;
    }
    rc_free(&M);
    return maxw;
}

double measure_inner_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc,
                       size_t b0, size_t b1, double measure_w, int root) {
    int atoms = measure_w >= FLEX_MEASURE_W;
    if (atoms) {
        double fl = measure_float_lines_w(cr, w, th, doc, b0, b1, root);
        if (fl >= 0.0) return fl;
    }
    return measure_runs_w(cr, w, th, doc, b0, b1, measure_w, root, atoms, -1);
}

/* What a table cell holds, its own declared width left out: the column algorithm weighs that one
 * apart, against this content as its floor (CSS 2.1 17.5.2.2). */
double measure_cell_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc,
                      size_t b0, size_t b1, double measure_w, int cell) {
    int atoms = measure_w >= FLEX_MEASURE_W;
    return measure_runs_w(cr, w, th, doc, b0, b1, measure_w, cell, atoms, cell);
}

/* Lines block b takes when flowed alone at width W (scratch layout, the real
 * flow_text_block -- so the count cannot drift from the layout). */
static size_t lines_at(cairo_t *cr, const browser_window *w, const ui_theme *th,
                       const rd_block *b, double W) {
    rc_layout M;
    rc_state si;
    rc_layout_reset(&M, 1);
    rc_state_reset(&si);
    si.bg_rgb = -1;
    flow_text_block(cr, w, &M, &si, th, b, W);
    flush_line(&M, &si, th);
    size_t n = M.nrow;
    rc_free(&M);
    return n;
}
double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
                                  const rd_block *b, double W) {
    if (cr == NULL || W <= 1.0) return 0.0;
    size_t n = lines_at(cr, w, th, b, W);
    if (n < 2 || n > BALANCE_MAX_LINES) return 0.0;
    double lo = W / (double)n, hi = W;
    if (lines_at(cr, w, th, b, lo) == n) return lo;
    for (int it = 0; it < 16 && hi - lo > 1.0; ++it) {
        double mid = (lo + hi) / 2.0;
        if (lines_at(cr, w, th, b, mid) == n) hi = mid; else lo = mid;
    }
    return hi;
}

/* The flex base size a DEFINITE width gives an item, or 0 when it has none.
 *
 * CSS Flexbox 1 section 7.2.3: with `flex-basis: auto` (the default), the flex base
 * size IS the item's `width`. flex_item_basis has always applied that -- but only on
 * the path where the item is a plain block. An item that is ITSELF a flex/grid
 * container skipped it and measured the container's content instead, and that
 * measurement resolves the content's own percentages against the OUTER width: a
 * `.cell{width:25%;display:flex}` holding a `.card{width:100%}` measured 100% of the
 * whole row, so every cell asked for the full line and the four-across grid became
 * one card per line. Measured on jkanime: 9800px against Firefox's 2398.
 *
 * Same helper for both paths, so the two cannot answer differently again. */
/* The used width cap of a run / a box: the tighter of its `width` and its
 * `max-width`, each its own <length-percentage> (bx_width_cap2). */
double run_cap_in_box(const rc_state *s, const rd_doc *doc, const rd_block *b, double avail_w) {
    if (s->box_depth > 0 && b->block_node != DOM_NODE_NONE && (b->box_w_pct != 0 || b->box_mw_pct != 0)) {
        int id = s->box_stack[s->box_depth - 1].block_id;
        const pv_box_def *d = (id >= 0) ? rd_box_at(doc, (size_t)id) : NULL;
        /* A blockified inline (an absolute <span>) is its own box below the block it names. */
        if (d != NULL && id == b->block_id && d->node_id != DOM_NODE_NONE && b->block_node <= d->node_id) return 0.0;
    }
    return run_width_cap(b, avail_w);
}

double run_width_cap(const rd_block *b, double avail_w) {
    return bx_width_cap2(b->box_w, b->box_w_pct, b->box_mw, b->box_mw_pct, avail_w);
}

double def_width_cap(const pv_box_def *d, double avail_w) {
    return bx_width_cap2(d->box_w, d->box_w_pct, d->box_mw, d->box_mw_pct, avail_w);
}

/* A DECLARED width (not a max-width alone), clamped by max-width: what an item's
 * flex base size is when the author sized it. 0 = no declared width. */
double def_declared_width(const pv_box_def *d, double avail_w) {
    if (bx_width_cap(d->box_w, d->box_w_pct, avail_w) <= 0.0) return 0.0;
    return def_width_cap(d, avail_w);
}

/* The column gap of a container in px. An anonymous inline-block row whose atoms are
 * separated by white space carries PV_GAP_WORD_SPACE instead of a length: the gap is the
 * collapsed word space of its line, measured here in the font of the row's first run
 * (the worker has no fonts). spec/page_view.md "El espacio entre atomos". */
double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
                          const rd_doc *doc, const pv_cont_def *cd, size_t first_run) {
    if (cd->gap >= 0) return (double)cd->gap;
    if (!cd->anon_row || cd->gap != PV_GAP_WORD_SPACE || cr == NULL) return 0.0;
    return block_space_px(cr, w, th, doc, rd_at(doc, first_run));
}

/* The least outer width of an item: an empty one with a negative margin pulls the next over it. */
double item_least_w(const item_sides *sd) {
    double m = sd->ml + sd->mr;
    return (m < 0.0) ? m : 1.0;
}

double item_declared_basis(const rd_doc *doc, const item_sides *sd,
                                  double content_w) {
    if (sd->box < 0) return 0.0;
    const pv_box_def *d = rd_box_at(doc, (size_t)sd->box);
    if (d == NULL) return 0.0;
    double decl = def_declared_width(d, content_w);
    /* Every caller adds only the margins: the answer is the BORDER box. A content-box
     * `width:546px; padding:20px` item is 588px wide in a row and in a column alike; read
     * as 546 the padding was eaten (Facebook's login card, every padded flex card). */
    if (decl > 0.0 && d->box_sizing != CSS_BOXS_BORDER)
        decl += sd->pl + sd->pr + sd->bl + sd->br;
    return decl;
}

/* The flex base size of an item in a row that declares its width: its max-width bounds the
 * resolution, never the base (Flexbox 9.2, 9.7), or `width:100%; max-width:276px` beside a
 * `width:100%` sibling shrank below the 276px it keeps. */
double item_row_base(const rd_doc *doc, const item_sides *sd, double content_w) {
    double decl = item_declared_basis(doc, sd, content_w);
    if (decl <= 0.0) return decl;
    const pv_box_def *d = rd_box_at(doc, (size_t)sd->box);
    double own = bx_width_cap(d->box_w, d->box_w_pct, content_w);
    if (d->box_sizing != CSS_BOXS_BORDER) own += sd->pl + sd->pr + sd->bl + sd->br;
    return own > decl ? own : decl;
}

/* The box that bounds the items of container cd over runs [b0, b1): its own, or for a table (whose
 * synthesised grid may carry none) the one its cells share. Unbounded, the item-box walk climbs to the
 * page and an item answers with some ancestor's width. */
int cont_bound_box(const rd_doc *doc, const pv_cont_def *cd, size_t b0, size_t b1) {
    return (cd->box_id >= 0 || !cd->is_table) ? cd->box_id : table_outer_box(doc, cd, b0, b1);
}

/* Outer size v of an item whose box d declares a px max-width: the author's ceiling holds for what
 * its content asks for too (Sizing 3 5.2, Flexbox 4.5). A percentage is cyclic here: no ceiling. */
double cap_outer_w(double v, const pv_box_def *d, double edges, double margins) {
    if (d == NULL || d->box_mw <= 0 || d->box_mw_pct != 0) return v;
    double cap = (double)d->box_mw + (d->box_sizing == CSS_BOXS_BORDER ? 0.0 : edges);
    if (cap < edges) cap = edges;
    return (v > cap + margins) ? cap + margins : v;
}

/* What item [k, e) adds to the width of container cid: its max-content contribution when
 * `cyclic`, else its flex base size. Outer px. */
static double item_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,
                                const rd_doc *doc, size_t k, size_t e, int cid, int bound,
                                double content_w, int depth, int cyclic, int is_column) {
    item_sides isd = item_sides_at_level(cr, w, th, doc, k, e, cid, bound, content_w);
    /* The item holds a nested container if ANY of its runs is in one, not only its
     * first: the white space before slashdot's `<li><ul class=filter-firehose>` is a
     * run of the item itself, and reading only it measured the inline-block row
     * inside as flat text (one link's padding instead of three), so the float was
     * 16px short and its last link wrapped out of the bar. */
    int child = item_child_cont(doc, k, e, cid);
    double base;
    /* This container's width is what is being measured, so an item's
     * PERCENTAGE width is cyclic here and behaves as auto (CSS Sizing 3
     * 5.2.1): resolving it against the page made a `width:100%` wrapper
     * inside a shrink-to-fit pill measure the whole page. Only a px width
     * (resolved against a zero basis) counts. */
    const pv_box_def *ibd = (isd.box >= 0) ? rd_box_at(doc, (size_t)isd.box) : NULL;
    if (ibd != NULL && ibd->box_w_intrinsic == PV_W_MIN_CONTENT)
        return item_min_contribution(cr, w, th, doc, k, e, cid, bound, content_w, depth);
    /* Only a max-content measurement (cyclic != 0) makes the percentage cyclic. */
    int pct_only = cyclic && ibd != NULL && ibd->box_w_pct != 0 && ibd->box_w <= 0;
    if (child >= 0) {
        double decl = item_declared_basis(doc, &isd, cyclic ? 0.0 : content_w);
        base = (decl > 0.0)
             ? decl + isd.ml + isd.mr
             : item_segments_basis(cr, w, th, doc, k, e, cid, isd.box, bound,
                                   content_w, depth + 1, cyclic)
               + isd.pl + isd.pr + isd.bl + isd.br + isd.ml + isd.mr;
    } else if (cyclic) {
        /* An intrinsic size contribution is the item's max-content, not its
         * flex-basis (Flexbox 9.9.1): a `flex:1 1 0` link contributes its
         * text. A px width still is the item's width. */
        double decl = item_declared_basis(doc, &isd, 0.0);
        base = (decl > 0.0 && !pct_only)
             ? decl + isd.ml + isd.mr
             : measure_inner_w(cr, w, th, doc, k, e, FLEX_MEASURE_W, isd.box)
               + isd.pl + isd.pr + isd.bl + isd.br + isd.ml + isd.mr;
    } else {
        base = flex_item_basis(cr, w, th, doc, k, e, &isd, content_w, !is_column);
    }
    base = cap_outer_w(base, ibd, isd.pl + isd.pr + isd.bl + isd.br, isd.ml + isd.mr);
    /* The item's min-width floors its contribution exactly as it floors its
     * hypothetical size in the real layout (Flexbox 9.2.3). */
    if (ibd != NULL && box_min_width(ibd, content_w) > 0.0)
        base = bx_flex_min_clamp(base, box_min_width(ibd, content_w),
                                 ibd->box_sizing == CSS_BOXS_BORDER,
                                 isd.pl + isd.pr + isd.bl + isd.br, isd.ml + isd.mr);
    if (ibd != NULL && ibd->box_min_w_set == PV_MINW_MAX_CONTENT) {
        double mx = item_max_content_outer(cr, w, th, doc, k, e, cid, bound, &isd, content_w, depth);
        if (mx > base) base = mx;
    }
    return base;
}

double item_max_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,
                             const rd_doc *doc, size_t k, size_t e, int cid, int bound,
                             double content_w, int depth) {
    return item_contribution(cr, w, th, doc, k, e, cid, bound, content_w, depth, 1, 0);
}

/* Run b sits in a float of its item, whose width is not the item's. */
static int item_run_floats(const rd_doc *doc, const rd_block *b) {
    const pv_cont_def *c = (b->cont_id >= 0) ? rd_cont_at(doc, (size_t)b->cont_id) : NULL;
    return c != NULL && c->box_id >= 0 && b->float_id >= 0 && b->float_box >= 0 &&
           b->float_box != c->box_id && box_under(doc, b->float_box, c->box_id);
}

/* The flow runs [b0, b1) are laid out in: the outermost out-of-flow box among those that hold them,
 * -1 for the normal flow. What hangs from it out of flow in its turn (a badge) is not of it. */
static int runs_flow(const rd_doc *doc, size_t b0, size_t b1) {
    int flow = -1;
    for (size_t k = b0; k < b1; ++k) {
        int a = bt_oof_anchor(doc->boxes, rd_box_count(doc), rd_at(doc, k)->block_id);
        if (a < 0) return -1;
        if (flow < 0 || (a != flow && box_under(doc, flow, a))) flow = a;
    }
    return flow;
}

double nested_cont_basis(cairo_t *cr, const browser_window *w,
                                const ui_theme *th, const rd_doc *doc,
                                size_t b0, size_t b1, int cid, double content_w,
                                int depth, int cyclic) {
    const pv_cont_def *cd = rd_cont_at(doc, (size_t)cid);
    if (cd == NULL || depth > PV_CONT_DEPTH) return 0.0;
    /* A table is as wide as its columns, not as the sum of all of its cells. */
    if (cd->is_table) {
        double tmax = 0.0;
        (void)table_solve(cr, w, th, doc, b0, b1, cid, cont_bound_box(doc, cd, b0, b1), content_w, -1.0, NULL,
                          NULL, &tmax, depth + 1);
        return tmax;
    }
    if (cyclic && cd->display == BX_DISPLAY_GRID) {
        double gw = grid_intrinsic_w(cr, w, th, doc, b0, b1, cid, cd->box_id, content_w,
                                     GTK_MAX_CONTENT, depth);
        if (gw >= 0.0) return gw;
    }
    /* CSS Sizing 3 5.1-5.2: a COLUMN container stacks its items, so its
     * max-content width is the LARGEST item contribution, not their sum (the
     * sum is the row-direction rule, where items sit side by side). Summing a
     * column made every card with alt+title+badge as wide as all three added
     * up, capped to the full row (spec/box_engine.md). A gap between stacked
     * rows adds no width either. Row containers keep the sum. */
    int is_column = (cd->direction == CSS_FD_COLUMN
                     || cd->direction == CSS_FD_COLUMN_REVERSE);
    double total = 0.0;
    size_t n_items = 0;
    int flow = runs_flow(doc, b0, b1);
    size_t k = b0;
    while (k < b1) {
        /* An out-of-flow run (a visually-hidden `sr-only` label, a corner badge) is
         * not an item of this container and takes no width in it: counting it as an
         * item added its text to the container's max-content, so a nav of links
         * each carrying a hidden "1 of 9" measured 150px too wide and squeezed
         * its neighbours. */
        const rd_block *bk = rd_at(doc, k);
        if (block_leaves_flow(doc, bk) && (item_at_level(doc, bk, cid) < 0 ||
            bt_oof_anchor(doc->boxes, rd_box_count(doc), bk->block_id) != flow)) { ++k; continue; }
        int it = item_at_level(doc, bk, cid);
        size_t e = k + 1;
        while (e < b1 && it >= 0 && item_at_level(doc, rd_at(doc, e), cid) == it) ++e;
        double base = item_contribution(cr, w, th, doc, k, e, cid, cd->box_id, content_w, depth,
                                        cyclic, is_column);
        total = is_column ? ((base > total) ? base : total) : total + base;
        ++n_items;
        k = e;
    }
    if (!is_column && n_items > 1)
        total += cont_gap_px(cr, w, th, doc, cd, b0) * (double)(n_items - 1);
    return total;
}

double flex_item_basis(cairo_t *cr, const browser_window *w,
                              const ui_theme *th, const rd_doc *doc,
                              size_t b0, size_t b1, const item_sides *sd,
                              double content_w, int row_axis) {
    const rd_block *bk = rd_at(doc, b0);
    double edges = sd->ml + sd->mr;
    /* A flex-basis sizes the CONTENT box unless the item is border-box (Flexbox 9.2
     * 3.E): its outer base size adds the padding and border. Without this a Bootstrap
     * `.col-9 + .col-3` pair (75% + 25%, 30px padding each, no border-box reset)
     * fitted one line where every browser wraps it. */
    const pv_box_def *fbd = (sd->box >= 0) ? rd_box_at(doc, (size_t)sd->box) : NULL;
    double fb_edges = edges;
    if (fbd == NULL || fbd->box_sizing != CSS_BOXS_BORDER)
        fb_edges += sd->pl + sd->pr + sd->bl + sd->br;
    /* flex-basis sizes the MAIN axis (Flexbox 7.2.3): in a column it is a height, and this
     * function answers a width. Read as a width, the `flex-basis:0` of a row nested in a
     * centring column shrank that row to 1px (Facebook's login shell). */
    if (row_axis && bk->flex_basis >= 0) return (double)bk->flex_basis + fb_edges;
    /* Percentage flex-basis encoded as -(1000000 + per_mille) in the int
     * field (same per-mille convention as box_w_pct / emit_pct). */
    if (row_axis && bk->flex_basis <= -1000000 && bk->flex_basis > -2000000) {
        double pm = (double)(-bk->flex_basis - 1000000);
        return (content_w * pm / 1000.0) + fb_edges;
    }
    /* The ITEM's declared width is its base size. When the item has a box of its
     * own, that box answers; the first run's width is some DESCENDANT's (a
     * `.thumb{width:100%}` inside a `.item{width:calc(50% - 16px)}` made every
     * card claim the whole line). Only a box-less item reads its run. */
    double explicit_w;
    if (sd->box >= 0)
        explicit_w = row_axis ? item_row_base(doc, sd, content_w) : item_declared_basis(doc, sd, content_w);
    else
        explicit_w = (bx_width_cap(bk->box_w, bk->box_w_pct, content_w) > 0.0 && !item_run_floats(doc, bk))
                     ? run_width_cap(bk, content_w) : 0.0;
    if (explicit_w > 0.0) return explicit_w + edges;
    double basis = measure_inner_w(cr, w, th, doc, b0, b1, FLEX_MEASURE_W, sd->box)
                 + sd->pl + sd->pr + sd->bl + sd->br + edges;
    if (basis > content_w) basis = content_w;
    if (basis < item_least_w(sd)) basis = item_least_w(sd);
    return basis;
}

/* An empty placeholder run of an inline-block box whose line CONTINUES with the next
 * run (no block boundary between them): the icon in `<a><i class=ico></i> label</a>`.
 * Opened as a block it flushed the line, stacking the icon above its own label. */
int empty_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id) {
    if (run_i >= rd_count(doc)) return 0;
    const rd_block *r = rd_at(doc, run_i);
    if (!(r->kind == RD_PARAGRAPH && r->block_id == box_id &&
          (r->text == NULL || r->text[0] == '\0')))
        return 0;
    /* The line continues with the next run that is IN flow: an absolutely positioned byline
     * beside the icon takes no part in the line, whatever block break it carries. */
    for (size_t k = run_i + 1; k < rd_count(doc); ++k) {
        const rd_block *nx = rd_at(doc, k);
        if (block_leaves_flow(doc, nx)) continue;
        return nx->block_break == 0 && !is_picture(nx);
    }
    return 0;
}
/* The innermost inline-block that holds a line-opening icon (`<button><svg></button> label`)
 * and not the run sharing its line, or -1: the icon is that atom's content, so the atom is
 * what opens the line. Taking the mate's box instead lost the button altogether. */
int icon_atom_box(const rd_doc *doc, size_t run_i, size_t mate) {
    const rd_block *b = rd_at(doc, run_i);
    if (!is_picture(b)) return -1;
    int mate_id = rd_at(doc, mate)->block_id;
    int id = b->block_id;
    for (int guard = 0; id >= 0 && guard < 256; ++guard) {
        const pv_box_def *d = rd_box_at(doc, (size_t)id);
        if (d == NULL || id == mate_id || (mate_id >= 0 && box_path_has(doc, mate_id, id)))
            return -1;
        if (d->display == CSS_DISP_INLINE_BLOCK && id != b->own_box_id) return id;
        id = d->parent_id;
    }
    return -1;
}
/* Text the line can carry on with: plain, a link's or a heading's own. */
static int flows_as_text(const rd_block *b) {
    return b->kind == RD_PARAGRAPH || b->kind == RD_LINK || b->kind == RD_HEADING;
}

int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id) {
    size_t n = rd_count(doc);
    if (run_i >= n) return 0;
    const rd_block *r = rd_at(doc, run_i);
    if (!flows_as_text(r) || r->block_id != box_id || r->text == NULL ||
        r->text[0] == '\0')
        return 0;
    size_t k = run_i + 1;
    for (; k < n && rd_at(doc, k)->block_id == box_id; ++k) {
        const rd_block *in = rd_at(doc, k);
        if (k - run_i >= RC_ATOM_SCAN || !flows_as_text(in) || in->block_break) return 0;
    }
    for (; k < n && k - run_i < 2 * RC_ATOM_SCAN; ++k) {
        const rd_block *nx = rd_at(doc, k);
        if (block_leaves_flow(doc, nx)) continue;
        if (nx->kind == RD_INPUT && rd_input_invisible(nx->input_type)) continue;
        return nx->block_break == 0 && (flows_as_text(nx) || nx->kind == RD_INPUT || is_picture(nx));
    }
    return 0;
}

/* Whether run i starts a block whose own box is an inline atom that opens the line: an
 * inline-block with more of the line after it, or a display:inline box (`<p><kbd>Esc</kbd>
 * closes`, a heading's `::before` section number). Its line opens inside the reconcile, so the
 * caller settles the previous line and the gap first; settled after, its border box
 * materialised on the PREVIOUS line. */
int atom_opens_line(const rd_doc *doc, size_t i) {
    const rd_block *b = rd_at(doc, i);
    if (b == NULL || b->block_id < 0) return 0;
    const pv_box_def *d = rd_box_at(doc, (size_t)b->block_id);
    if (d == NULL) return 0;
    if (d->display == CSS_DISP_INLINE_BLOCK)
        return b->block_break && (empty_atom_continues_line(doc, i, b->block_id) || text_atom_continues_line(doc, i, b->block_id));
    /* The first run of an out-of-flow region starts its block without carrying a break. */
    return (b->block_break || (i == 0 && doc->oof_view_root != 0)) && d->display == CSS_DISP_INLINE_BOX &&
           (b->kind == RD_PARAGRAPH || b->kind == RD_LINK || b->kind == RD_HEADING);
}

/* Item index of run `bk` at container level `cid`: the run's own cont_item when it
 * sits directly in cid, otherwise the parent_item of whichever container on its
 * ancestor chain is a direct child of cid. -1 when the run does not belong to cid's
 * subtree at all. Bounded by the chain depth, so a hostile parent cycle that survived
 * read_view's range check still terminates. */
int item_at_level(const rd_doc *doc, const rd_block *bk, int cid) {
    if (bk->cont_id == cid) return bk->cont_item;
    int c = bk->cont_id;
    for (int guard = 0; c >= 0 && guard < PV_CONT_DEPTH + 2; ++guard) {
        const pv_cont_def *cd = rd_cont_at(doc, (size_t)c);
        if (cd == NULL) return -1;
        if (cd->parent_id == cid) return cd->parent_item;
        c = cd->parent_id;
    }
    return -1;
}

/* The container on `bk`'s ancestor chain that is a DIRECT child of cid, or -1 when
 * the run sits directly in cid. That child is the nested container the item's
 * content must be laid out by. */
int item_child_cont(const rd_doc *doc, size_t b0, size_t b1, int cid) {
    int child = -1;
    /* An out-of-flow run forms no item: the one that opens the NEXT item (its absolute `::before`)
     * trails this span, and reading its container gave this item the next one's auto margins. */
    for (size_t j = b0; j < b1 && child < 0; ++j)
        if (!block_leaves_flow(doc, rd_at(doc, j))) child = child_cont_at_level(doc, rd_at(doc, j), cid);
    return child;
}

int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid) {
    if (bk->cont_id == cid) return -1;
    int c = bk->cont_id;
    for (int guard = 0; c >= 0 && guard < PV_CONT_DEPTH + 2; ++guard) {
        const pv_cont_def *cd = rd_cont_at(doc, (size_t)c);
        if (cd == NULL) return -1;
        if (cd->parent_id == cid) return c;
        c = cd->parent_id;
    }
    return -1;
}

/* Root of a run's container chain: the outermost container that encloses it. That is
 * the container the main layout loop groups and lays out; the nested ones are reached
 * by recursion from inside it. */
/* Whether container cid belongs to the layout being built: always on the page; in a
 * Stage-2f sub-view only when its box is inside the out-of-flow subtree (the view
 * cuts the anchor's parent link, so the walk reaches the anchor or runs out). A
 * box-less container is kept (fail-open: its items still lay out). */
int cont_in_view(const rd_doc *doc, int cid) {
    if (doc->oof_view_root <= 0) return 1;
    const pv_cont_def *cd = rd_cont_at(doc, (size_t)cid);
    if (cd == NULL || cd->box_id < 0) return 1;
    size_t nbox = rd_box_count(doc);
    int root = doc->oof_view_root - 1;
    int cur = cd->box_id;
    for (size_t steps = 0; cur >= 0 && (size_t)cur < nbox && steps <= nbox; ++steps) {
        if (cur == root) return 1;
        cur = rd_box_at(doc, (size_t)cur)->parent_id;
    }
    return 0;
}

int root_cont_of(const rd_doc *doc, int cid) {
    int c = cid;
    for (int guard = 0; c >= 0 && guard < PV_CONT_DEPTH + 2; ++guard) {
        const pv_cont_def *cd = rd_cont_at(doc, (size_t)c);
        if (cd == NULL || cd->parent_id < 0) return c;
        /* A sub-view (a float, an out-of-flow box) never climbs to the container it hangs from. */
        if (doc->oof_view_root > 0 && !cont_in_view(doc, cd->parent_id)) return c;
        c = cd->parent_id;
    }
    return cid;
}

/* Whether box `child` is `anc` or lies under it (parent chain, bounded). */
int box_under(const rd_doc *doc, int child, int anc) {
    size_t nb = rd_box_count(doc);
    for (size_t guard = 0; child >= 0 && guard <= nb; ++guard) {
        if (child == anc) return 1;
        const pv_box_def *d = rd_box_at(doc, (size_t)child);
        if (d == NULL) return 0;
        child = d->parent_id;
    }
    return 0;
}

int box_inside_item(const rd_doc *doc, int bid, int cbox) {
    return bid >= 0 && bid != cbox && (cbox < 0 || box_under(doc, bid, cbox));
}

/* The box of container cd: its own, or for a table (whose synthesised grid names none) the box its
 * <table> element registered. -1 when it has none. */
static int cont_element_box(const rd_doc *doc, const pv_cont_def *cd) {
    if (cd->box_id >= 0 || !cd->is_table || cd->node_id == DOM_NODE_NONE) return cd->box_id;
    for (size_t b = 0; b < rd_box_count(doc); ++b)
        if (rd_box_at(doc, b)->node_id == cd->node_id) return (int)b;
    return -1;
}

/* root_cont_of, but never climbing OUT of the float founder whose box is
 * float_box: a container laid out inside a float column has its root at the
 * outermost container still inside that float. Climbing past it handed the
 * column the page's own flex shell, which re-banded the float without end.
 * float_box < 0 (no founder box) answers exactly root_cont_of; -1 when even
 * the run's own container is outside the float. */
int root_cont_in(const rd_doc *doc, int cid, int float_box) {
    if (float_box < 0) return root_cont_of(doc, cid);
    /* The run's nearest container lies OUTSIDE the float (a plain block in the
     * float whose closest container is the page shell): nothing to lay out here. */
    const pv_cont_def *c0 = rd_cont_at(doc, (size_t)cid);
    int home = (c0 != NULL) ? cont_element_box(doc, c0) : -1;
    if (home < 0 || !box_under(doc, home, float_box)) return -1;
    int c = cid;
    for (int guard = 0; c >= 0 && guard < PV_CONT_DEPTH + 2; ++guard) {
        const pv_cont_def *cd = rd_cont_at(doc, (size_t)c);
        if (cd == NULL || cd->parent_id < 0) return c;
        const pv_cont_def *pd = rd_cont_at(doc, (size_t)cd->parent_id);
        home = (pd != NULL) ? cont_element_box(doc, pd) : -1;
        if (home < 0 || !box_under(doc, home, float_box)) return c;
        c = cd->parent_id;
    }
    return cid;
}

/* CSS `order` of the item whose first run is b0, for container cid. A nested
 * container reads it from its own descriptor (item_order) -- the wrapper element that
 * is the item carries no run -- and a plain item from its run. CSS_LEN_UNSET when
 * unset either way. */
int item_order_at(const rd_doc *doc, size_t b0, int cid) {
    const rd_block *bk = rd_at(doc, b0);
    int child = child_cont_at_level(doc, bk, cid);
    if (child >= 0) {
        const pv_cont_def *ncd = rd_cont_at(doc, (size_t)child);
        if (ncd != NULL && ncd->item_order != CSS_LEN_UNSET) return ncd->item_order;
    }
    return bk->flex_order;
}
