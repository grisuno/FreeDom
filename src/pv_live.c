/*
 * pv_live — pv_build_live: the walk that turns the live DOM into a pv_view.
 */

#define _POSIX_C_SOURCE 200809L

#include "page_view_internal.h"

#include "flat_tree.h"


static pv_status build_tree(const hp_document *doc, int js_enabled, int reader,
                            int prefers_dark, const char *extern_css, size_t extern_len,
                            int viewport_w, shc_cache *sheets, pv_cq_src *cq,
                            const pv_node_ids *ids, pv_view **out);

/* The first box of the chain from `box` that is the table's own or further out, -1 when none: what
 * bounds the item boxes of a cell. */
static int box_outside_table(const pv_box_reg *br, int box, const lxb_dom_node_t *table) {
    for (size_t steps = 0; box >= 0 && (size_t)box < br->count && steps <= br->count; ++steps) {
        const lxb_dom_node_t *p = br->node[box]->parent;
        while (p != NULL && p != table) p = p->parent;
        if (p == NULL) return box;
        box = br->def[box].parent_id;
    }
    return -1;
}

/* The view is the flat tree's (spec/flat_tree.md): composed for the walk, taken apart after it. */
/* The nearest thing before text node n in its line is a <wbr>. */
static int after_wbr(const lxb_dom_node_t *n) {
    for (unsigned up = 0; n != NULL && up < BT_MAX_DEPTH; ++up, n = n->parent) {
        const lxb_dom_node_t *p = n->prev;
        while (p != NULL && p->type == LXB_DOM_NODE_TYPE_COMMENT) p = p->prev;
        if (p != NULL) return p->type == LXB_DOM_NODE_TYPE_ELEMENT && p->local_name == LXB_TAG_WBR;
        if (n->parent == NULL || n->parent->type != LXB_DOM_NODE_TYPE_ELEMENT ||
            is_block_like(node_tag(n->parent), CSS_DISP_UNSET)) return 0;
    }
    return 0;
}

static char *prefix_zwsp(const char *s) {
    size_t n = strlen(s);
    if (n > SIZE_MAX - 4) return NULL;
    char *o = (char *)malloc(n + 4);
    if (o == NULL) return NULL;
    memcpy(o, "\xE2\x80\x8B", 3);
    memcpy(o + 3, s, n + 1);
    return o;
}

/* pv_run.img_strut of the replaced element n. */
static int line_strut(const lxb_dom_node_t *n, const css_style *cs, const pv_container_reg *reg,
                      const pv_cont_info *cont) {
    const int block = cs->display == CSS_DISP_BLOCK;
    if (!block && cs->display != CSS_DISP_UNSET && cs->display != CSS_DISP_INLINE && cs->display != CSS_DISP_INLINE_BLOCK) return 0;
    if (is_out_of_flow(cs) || cs->float_side == CSS_FLOAT_LEFT || cs->float_side == CSS_FLOAT_RIGHT) return 0;
    if (cont->id >= 0 && (size_t)cont->id < reg->count && n->parent == reg->node[cont->id]) return 0;
    if (block) return PV_STRUT_BLOCK;
    const lxb_dom_document_t *od = n->owner_document;
    return od != NULL && od->compat_mode != LXB_DOM_DOCUMENT_CMODE_QUIRKS;
}

pv_status pv_build_live(const hp_document *doc, int js_enabled, int reader,
                        int prefers_dark, const char *extern_css, size_t extern_len,
                        int viewport_w, shc_cache *sheets, pv_cq_src *cq,
                        const pv_node_ids *ids, pv_view **out) {
    ft_moves *m = (doc != NULL) ? ft_project((lxb_dom_node_t *)hp_document_root(doc)) : NULL;
    pv_status rc = build_tree(doc, js_enabled, reader, prefers_dark, extern_css, extern_len,
                              viewport_w, sheets, cq, ids, out);
    ft_restore(m);
    return rc;
}

static pv_status build_tree(const hp_document *doc, int js_enabled, int reader,
                            int prefers_dark, const char *extern_css, size_t extern_len,
                            int viewport_w, shc_cache *sheets, pv_cq_src *cq,
                            const pv_node_ids *ids, pv_view **out) {
    if (doc == NULL || out == NULL) return PV_ERR_NULL_ARG;
    *out = NULL;
    if (cq != NULL) cq->n = 0;

    pv_view *v = pv_new();
    if (v == NULL) return PV_ERR_OOM;

    lxb_dom_node_t *root = (lxb_dom_node_t *)hp_document_root(doc);
    if (root == NULL) { *out = v; return PV_OK; } /* empty document */

    lxb_dom_node_t *body = find_body(root);
    lxb_dom_node_t *base = (body != NULL) ? body : root;

    /* Keystone (Stage 0): build a document-order element map from the root so that
     * every emitted run can carry the same element id that dom_build assigns. This
     * makes pv_run.node_id agree with dom_node_id even though page_view walks from
     * `base` (usually body) while the DOM index counts from root. */
    pv_node_map node_map;
    if (pv_node_map_build(&node_map, root, ids) != 0) { pv_free(v); return PV_ERR_OOM; }

    /* Parse the document's <style> blocks once into a bounded sheet (pure: it never
     * fetches and drops url()/@-rules). A NULL sheet is treated as empty by the css
     * module, so OOM here degrades to "no author CSS", not a failure. */
    dr_table refs = { 0 };
    shc_sheet *sheet_ref = acquire_page_sheet(&refs, root, extern_css, extern_len, prefers_dark,
                                              viewport_w, sheets);
    const css_sheet *sheet = shc_css(sheet_ref);

    const lxb_dom_node_t *prev_block = NULL;
    oof_line oofl;
    memset(&oofl, 0, sizeof oofl);
    const lxb_dom_node_t *prev_li = NULL;  /* last <li> seen, to mark each item once */
    int pending_break = 0;
    /* The pending break came from a <br> in br_block (spec/page_view.md "Saltos
     * de linea"): the run that consumes it in that same block continues it. */
    int br_pending = 0;
    const lxb_dom_node_t *br_block = NULL;
    form_table forms = { NULL, 0, 0 };
    pv_status rc = PV_OK;
    pv_container_reg reg;        /* flex/grid containers + defs */
    pv_container_reg float_reg;  /* floated elements */
    pv_item_track items;         /* per-container item ordinals */
    int reg_oom = cont_reg_init(&reg, PV_MAX_CONTAINERS);
    reg_oom |= cont_reg_init(&float_reg, PV_MAX_FLOATS);
    memset(&items, 0, sizeof items);
    items.node = calloc(PV_MAX_CONTAINERS, sizeof *items.node);
    items.ord = calloc(PV_MAX_CONTAINERS, sizeof *items.ord);
    reg.nodes = &node_map;
    pv_box_reg box_reg = { 0 };  /* box-carrying blocks + their defs (heap, grows) */
    int last_was_gap = 0;  /* dedupe for inter-cell separator runs of flowed tables */
    int lone_cell_cont = -1;   /* table whose only cell so far set its box bound (box_outside_table) */
    pv_after_pending after_p;        /* the ::after armed for the element being walked */
    pv_style_cache cache;  /* memoized cch_element_style() per element (see above) */
    pv_ptrmap pseudo_memo = { NULL, NULL, 0, 0 };  /* generated-box verdicts */
    /* Elements whose ::after the entry emission already produced: the element's own text
     * (a blank before its first child) must not arm it a second time at its end. */
    pv_ptrmap after_emitted = { NULL, NULL, 0, 0 };
    memset(&after_p, 0, sizeof after_p);
    after_p.box = -1;
    (void)pv_style_cache_init(&cache);  /* on OOM: cap stays 0, every lookup degrades to uncached */
    cch_path_on_style(cache.path, pv_lift_style, &refs);
    pv_style_cache_reserve(&cache, node_map.count);
    cache.cq_on = css_sheet_uses_containers(sheet);
    cache.cq_src = cq;
    pv_scheme_init(&cache, root, prefers_dark);
    cache.cq_nodes = &node_map;
    box_reg.motion = &v->motion;
    box_reg.ids = &node_map;
    box_reg.sheet = sheet;
    /* Per-table flow-vs-grid decisions, plus the style context the table role
     * resolution needs (a role is a computed `display`, spec/css.md). Declared
     * after `cache` because it borrows it. */
    pv_ptrmap cell_pos = { NULL, NULL, 0, 0 };
    pv_flow_reg flowreg = { sheet, &cache, NULL, 0, &cell_pos };
    pv_clear_gap clear_gap = { 0 };
    pv_gen gen = { v, base, sheet, &cache, &reg, &float_reg, &box_reg, &items, &flowreg, &node_map,
                   &pseudo_memo, &after_emitted, &oofl, &pending_break, &prev_block, NULL, 0, 0, &clear_gap };
    pv_counters_pass(root, sheet, &cache);
    pv_collapse_pass(root, sheet, &cache);
    if (reg_oom || items.node == NULL || items.ord == NULL) { rc = PV_ERR_OOM; goto cleanup; }

    /* CSS 2.1 §14.2: the root <html> element's background-color propagates to the
     * canvas (the full viewport). If <html> itself has no background set, <body>'s
     * background becomes the canvas background instead. Store it in canvas_bg so the
     * presentation layer can paint the full page background. Also extract <html>'s
     * layout properties (max-width, margin) for page-level centering. */
    v->canvas_bg = -1;
    int dark_root = 0;
    v->html_max_width = -1;
    v->html_margin_top = -1;
    v->html_center = 0;
    v->scroll_smooth = 0;
    v->scroll_pad_top = 0;
    v->scroll_pad_bottom = 0;
    /* The document root node is NOT the <html> element — it is a DOCUMENT_NODE.
     * Find the <html> element by scanning from `root`. */
    lxb_dom_node_t *html_node = NULL;
    if (root != NULL) {
        for (lxb_dom_node_t *n = root; n != NULL; n = node_next(n, root)) {
            if (n->type == LXB_DOM_NODE_TYPE_ELEMENT && node_tag(n) == LXB_TAG_HTML)
            { html_node = n; break; }
        }
    }
    if (html_node != NULL) {
        const css_style *html_cs = cached_element_style_ref(lxb_dom_interface_element(html_node),
                                                  sheet, &cache);
        if (html_cs->background >= 0)
            v->canvas_bg = html_cs->background;
        dark_root = html_cs->color_scheme == CSS_CSH_DARK;
        if (html_cs->max_width > 0)
            v->html_max_width = html_cs->max_width;
        if (html_cs->margin_top != CSS_LEN_UNSET)
            v->html_margin_top = html_cs->margin_top;
        if (html_cs->margin_left == CSS_LEN_AUTO && html_cs->margin_right == CSS_LEN_AUTO)
            v->html_center = 1;
        v->scroll_smooth = (html_cs->scroll_behavior == CSS_SB_SMOOTH) ? 1 : 0;
        if (html_cs->scroll_pad_top > 0) v->scroll_pad_top = html_cs->scroll_pad_top;
        if (html_cs->scroll_pad_bottom > 0) v->scroll_pad_bottom = html_cs->scroll_pad_bottom;
    }
    if (body != NULL) {
        const css_style *body_cs = cached_element_style_ref(lxb_dom_interface_element(body),
                                                  sheet, &cache);
        if (v->canvas_bg < 0 && body_cs->background >= 0)
            v->canvas_bg = body_cs->background;
        if (v->canvas_bg < 0 && dark_root) v->canvas_bg = PV_DARK_CANVAS;
        /* The UA `body{margin:8px}` (HTML Rendering 15.3.1), per side. A side the
         * author declared is the author's -- a non-zero one generates the body's
         * box, which applies it like any margin, and `margin:0` means 0. A side
         * left alone is the UA 8px, carried as a ROOT inset the painter lays the
         * page inside (the top one collapses with the first child's margin), so a
         * margin-only body stays box-less. */
        pv_root_insets(body_cs, v->root_m);
    }

    for (lxb_dom_node_t *n = base; n != NULL; n = node_next(n, base)) {
        if (after_p.el != NULL) {
            rc = pv_gen_leave(&gen, n, after_p.el);
            if (rc != PV_OK) goto cleanup;
            int inside = 0;
            for (const lxb_dom_node_t *p = n; p != NULL; p = p->parent) {
                if (p == after_p.el) { inside = 1; break; }
            }
            if (!inside) {
                pv_status st = after_pending_emit(v, &reg, &items, &after_p,
                                                  pv_node_map_id(&node_map, after_p.el),
                                                  &pending_break);
                if (st != PV_OK) { rc = st; goto cleanup; }
            }
        }
        rc = pv_gen_leave(&gen, n, after_p.el);
        if (rc != PV_OK) goto cleanup;
        /* A <br> takes the text path: whether it only ends the current line or
         * also leaves an empty line of its own depends on its block and on what
         * came before it, which that path resolves (see `br_line` below). */
        const int br_line = n->type == LXB_DOM_NODE_TYPE_ELEMENT
                            && node_tag(n) == LXB_TAG_BR;
        pv_clear_gap_leave(&clear_gap, v, n);
        if (n->type == LXB_DOM_NODE_TYPE_ELEMENT)
            pv_clear_gap_enter(&clear_gap, v, n, gap_clear_of(n, sheet, &cache));
        if (n->type == LXB_DOM_NODE_TYPE_ELEMENT && !br_line) {
            lxb_tag_id_t t = node_tag(n);

            if (t == LXB_TAG_FORM) {
                if (forms_add(&forms, n) != 0) { rc = PV_ERR_OOM; goto cleanup; }
                continue;
            }

            /* Skip elements inside a collapsed <details> (no `open` attribute).
             * The <summary> is always visible, but its children are already text
             * nodes that pass through the filter below. */
            if (in_closed_details_subtree(n, base)) continue;

            /* A table cell of a DATA table becomes one collected text run annotated
             * as a grid item: the table is a grid container (cont_id), its column
             * count is the widest row, and each cell is one column. This reuses the
             * flex/grid layout engine (layout_container/box_tree) so cells align
             * across rows. <th> is bold. The cell's inner text nodes are suppressed
             * below (in_collected_cell) so they are not re-emitted. A cell holding a
             * nested table or any structure (links, controls, blocks) is WALKED
             * instead, each of its runs a member of the table's grid with the cell as
             * the item, so a link keeps its own style and target. */
            if (node_table_role(n, &flowreg) == BX_TROLE_CELL
                && !in_skipped_subtree(n, base, js_enabled)
                && !in_collected_cell(n, base, &flowreg)
                && !in_hidden_subtree(n, base, sheet, &cache, js_enabled)
                && !(reader && in_boilerplate_subtree(n, base))) {
                const lxb_dom_node_t *table = nearest_table(n, base, &flowreg);
                /* A rich cell is walked: resolve_context makes each of its runs a
                 * member of the table's grid with this cell as the item. */
                if (cell_is_grid_item(n, base, &flowreg)) continue;
                /* A rich cell with no table around it (a lone `display: table-cell`) flows like any
                 * content: collecting it as well printed it twice (GitHub's cookie banner). */
                if (table == NULL && cell_is_walked(n, &flowreg) && !cell_has_nested_table(n, &flowreg))
                    continue;
                if (cell_has_nested_table(n, &flowreg)) {
                    /* Walked cell. If it continues the row block already open, emit
                     * one inter-cell gap so cell texts do not fuse ("1."+"Title"). */
                    const lxb_dom_node_t *row = nearest_row(n, base, &flowreg);
                    const lxb_dom_node_t *tblk = (row != NULL) ? row : table;
                    if (!pending_break && tblk != NULL && tblk == prev_block
                        && !last_was_gap) {
                        pv_status st = pv_append(v, PV_TEXT, 0, 0, " ", NULL);
                        if (st != PV_OK) { rc = st; goto cleanup; }
                        last_was_gap = 1;
                    }
                    continue;
                }
                int cols = (table != NULL) ? table_columns(table, &flowreg) : 1;
                int cid = (table != NULL) ? container_id(&reg, table) : -1;

                char *raw = collect_text(n);
                if (raw == NULL) { rc = PV_ERR_OOM; goto cleanup; }
                char *cell = collapse_ws(raw, strlen(raw));
                free(raw);
                if (cell == NULL) { rc = PV_ERR_OOM; goto cleanup; }

                /* Each table ROW is one block: the first cell of a row breaks from the
                 * prior row, the rest of the row share it. The grid (cont_id on the
                 * table) still aligns columns when it fits the engine; when a table
                 * overflows the engine it degrades to one row per line, not one blob. */
                const lxb_dom_node_t *row = nearest_row(n, base, &flowreg);
                const lxb_dom_node_t *tblk = (row != NULL) ? row : (table != NULL ? table : n);
                int brk = pending_break || (tblk != prev_block);
                pending_break = 0;
                prev_block = tblk;

                /* The collected run carries the cell's author presentation too:
                 * resolve the context AT the cell element (its own td/th rules,
                 * plus row/table inheritance — zebra tr:nth-child backgrounds,
                 * tr:first-child bold...). Geometry stays the table grid's: the
                 * container annotation below overrides the resolved one, and the
                 * author box/block-decoration are not applied to grid items. */
                const char *cu_href = NULL;
                size_t cu_hl = 0;
                const lxb_dom_node_t *cu_block = NULL;
                const lxb_dom_node_t *cu_li = NULL;
                int cu_heading = 0, cfg = -1, cbg = -1, cbold = 0, citalic = 0;
                int calign = 0, cfs = 0, cfs_abs = 0, clh = 0, cdeco = -1;
                int cu_depth = 0, cu_ordered = 0, cu_bdeco = -1;
                pv_cont_info cu_cont;
                pv_box_info cu_box;
                pv_text_ext cext;
                resolve_context(n, base, sheet, &cu_href, &cu_hl, &cu_block,
                                &cu_heading, &cfg, &cbg, &cbold, &citalic,
                                &calign, &cfs, &cfs_abs, &clh, &cdeco,
                                &cu_li, &cu_depth, &cu_ordered,
                                &reg, &cu_cont, &cu_box, &cext,
                                &box_reg, &float_reg, &cu_bdeco, &cache, &flowreg);

                if (cbg >= 0 && cu_bdeco >= 0 && (size_t)cu_bdeco < box_reg.count &&
                    box_reg.node[cu_bdeco] == n && box_reg.def[cu_bdeco].bg_rgb >= 0) cbg = -1;   /* its box paints it */

                /* An empty cell still occupies its column. */
                pv_status st = pv_append(v, PV_TEXT, 0, brk,
                                         (cell[0] != '\0') ? cell : " ", NULL);
                free(cell);
                if (st != PV_OK) { rc = st; goto cleanup; }
                last_was_gap = 0;
                pv_set_emphasis(v, (t == LXB_TAG_TH) ? 1 : cbold, citalic);
                pv_set_color(v, cfg);
                pv_set_bgcolor(v, cbg);
                /* UA default: a <th> centers its text unless the author says otherwise. */
                pv_set_text_style(v,
                                  (t == LXB_TAG_TH && calign == CSS_ALIGN_UNSET)
                                      ? (int)CSS_ALIGN_CENTER : calign,
                                  cfs, cfs_abs, clh, cdeco);
                pv_set_text_ext(v, &cext);
                pv_set_container(v, cid, BX_DISPLAY_GRID, 0, FX_JUSTIFY_START, cols,
                                 0, -1, CSS_AK_UNSET);
                /* A table's grid container is SYNTHESISED here, not discovered by
                 * resolve_context's display:flex|grid walk, so its descriptor has to
                 * be filled here too -- the presentation layer reads the table, and
                 * an undescribed entry made every table lay out as a single flex row
                 * (all cells on one line) instead of a grid of `cols` columns. */
                if (cid >= 0 && (size_t)cid < reg.count) {
                    /* The only cell so far: the box "all cells share" would be the cell's own, and a
                     * width declared on it would be lost. A second cell makes that answer right again. */
                    if (!reg.def[cid].is_table && reg.def[cid].box_id < 0) {
                        reg.def[cid].box_id = box_outside_table(&box_reg, cu_bdeco, table);
                        lone_cell_cont = cid;
                    } else if (cid == lone_cell_cont) {
                        reg.def[cid].box_id = -1;
                        lone_cell_cont = -1;
                    }
                    reg.def[cid].display = BX_DISPLAY_GRID;
                    reg.def[cid].cols = cols;
                    reg.def[cid].justify = FX_JUSTIFY_START;
                    const css_style *tcs = (table != NULL)
                        ? cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)table), sheet, &cache)
                        : NULL;
                    reg.def[cid].gap = (tcs != NULL) ? pv_table_spacing(tcs) : 0;
                    reg.def[cid].row_gap = reg.def[cid].gap;
                    /* Marks the grid as a TABLE so the layout engine sizes its
                     * columns to their content instead of splitting the width
                     * evenly (spec/page_view.md "Tablas: ancho automatico"). */
                    reg.def[cid].is_table = (tcs != NULL && tcs->table_layout == CSS_TL_FIXED)
                                              ? PV_TABLE_FIXED : PV_TABLE_AUTO;
                    /* The table's box is NOT cu_cont.box_id: that annotation describes
                     * the nearest AUTHOR flex/grid container around the cell, so a table
                     * deeper inside a flex item than the item's root inherited the flex
                     * container's box as its bound, and every cell re-opened the boxes
                     * in between (one padded copy of the wrapper per cell). Left unset,
                     * the layout derives the box the cells really share. */
                }
                pv_slot at = { -1, -1, 1, 1 };
                if (table != NULL) (void)table_cell_slot(&flowreg, table, n, &at);
                if (at.cols > 1) pv_set_grid(v, NULL, 0, at.cols);
                if (at.rows > 1) pv_set_row_span(v, at.rows);
                pv_set_flex(v, -1, -1, CSS_LEN_UNSET, CSS_LEN_UNSET, 0,
                            cell_content_align(n, sheet, &cache));
                /* Every collected cell is its own grid item (the cell node is the
                 * item identity), so item-grouping downstream never merges cells. */
                pv_set_cont_item(v, item_ordinal(&items, cid, n));
                link_table_cont(&reg, &items, cid, &cu_cont);
                pv_set_grid_area(v, at.row, at.col);
                pv_set_float(v, cu_cont.float_side, cu_cont.float_id, cu_cont.float_clear,
                         cu_cont.float_ml, cu_cont.float_ml_pct,
                         cu_cont.float_mr, cu_cont.float_mr_pct,
                         cu_cont.float_oid, cu_cont.float_oside,
                         cu_cont.float_oml, cu_cont.float_oml_pct,
                         cu_cont.float_omr, cu_cont.float_omr_pct);
                pv_set_float_w(v, cu_cont.float_w, cu_cont.float_w_pct, cu_cont.float_box, cu_cont.float_ow, cu_cont.float_ow_pct, cu_cont.float_obox);
                /* The cell's own box (`td { border: 1px solid; padding: 5px }`).
                 * resolve_context registered it, but the id was resolved and then
                 * dropped, so the cell's border/padding/background never reached the
                 * painter -- bordered tables rendered as bare text columns. */
                pv_set_block_id(v, cu_bdeco);
                pv_set_node_id(v, pv_node_map_id(&node_map, n));
                continue;
            }

            if ((t == LXB_TAG_INPUT || t == LXB_TAG_TEXTAREA || t == LXB_TAG_BUTTON
                 || t == LXB_TAG_SELECT)
                && !in_skipped_subtree(n, base, js_enabled)
                && !in_hidden_subtree(n, base, sheet, &cache, js_enabled)
                && !(reader && in_boilerplate_subtree(n, base))) {
                lxb_dom_element_t *el = lxb_dom_interface_element(n);
                pv_input_type itype;
                char *label = NULL, *name = NULL, *value = NULL;

                const char *unused_href = NULL;
                size_t unused_hl = 0;
                const lxb_dom_node_t *block = NULL;
                int heading = 0, unused_fg = -1, unused_bg = -1;
                int unused_bold = 0, unused_italic = 0, unused_align = 0, unused_fs = 0;
                int unused_fs_abs = 0, unused_lh = 0, unused_deco = 0;
                const lxb_dom_node_t *unused_li = NULL;
                int unused_depth = 0, unused_ordered = 0;
                pv_cont_info ictl_cont;
                pv_box_info unused_box;
                pv_text_ext ctl_ext;
                int bdeco;
                resolve_context(n, base, sheet, &unused_href, &unused_hl, &block, &heading,
                                &unused_fg, &unused_bg, &unused_bold, &unused_italic,
                                &unused_align, &unused_fs, &unused_fs_abs, &unused_lh,
                                &unused_deco,
                                &unused_li, &unused_depth, &unused_ordered,
                                &reg, &ictl_cont, &unused_box, &ctl_ext,
                                &box_reg, &float_reg, &bdeco, &cache, &flowreg);
                /* A <button> only ever yields its invisible submit proxy here (its
                 * face is walked as content): the proxy is never laid out, so it
                 * must not consume the pending break or claim the block. */
                int is_btn = (t == LXB_TAG_BUTTON);
                /* Neither does a hidden field (display:none in the UA sheet): its run
                 * exists for submission only. */
                int no_box = is_btn;
                if (t == LXB_TAG_INPUT) {
                    char *ty = attr_dup(el, "type", 4);
                    no_box = (ty != NULL && classify_input(ty) == PV_IN_HIDDEN);
                    free(ty);
                }
                (void)oof_line_step(&oofl, subtree_is_oof(n, sheet, &cache), &pending_break, &prev_block);
                float_line_step(&oofl, v, n, sheet, &cache, &pending_break, &prev_block);
                int brk = !no_box && (pending_break || (block != prev_block));
                if (!no_box) {
                    pending_break = 0;
                    prev_block = block;
                }

                int fidx = form_for(&forms, n, base);
                const char *action = (fidx >= 0) ? forms.recs[fidx].action : NULL;
                int method = (fidx >= 0) ? forms.recs[fidx].method : PV_METHOD_GET;

                /* Extract checked and options too for checkbox/radio/select */
                int ictl_checked = -1;
                char *ictl_opts = NULL;
                if (describe_control(el, t, n, &itype, &label, &name, &value,
                                     &ictl_checked, &ictl_opts) != 0) {
                    free(label); free(name); free(value); free(ictl_opts);
                    rc = PV_ERR_OOM; goto cleanup;
                }
                if (is_btn && (itype != PV_IN_SUBMIT_BOX || fidx < 0)) {
                    free(label); free(name); free(value); free(ictl_opts);
                    goto control_done;
                }
                if (is_btn) bdeco = -1;
                pv_status st = pv_append_input(v, heading, brk, itype, label,
                                               name, value, action, fidx, method);
                free(label); free(name); free(value);
                if (st != PV_OK) { free(ictl_opts); rc = st; goto cleanup; }
                /* The control's own text style: the UA sheet gives it one, so nothing
                 * leaks in from the page unless the author wrote `font: inherit`. */
                pv_set_color(v, unused_fg);
                pv_set_emphasis(v, unused_bold, unused_italic);
                pv_set_text_style(v, unused_align, unused_fs, unused_fs_abs, 0, -1);
                /* Form controls need their own box when the author sets
                 * position/opacity/height etc. resolve_context sets bdeco for box-
                 * generating ancestors but may miss the input itself (got_boxdeco
                 * tracks the innermost block-like ancestor, not the input tag).
                 * So register the input's own box directly if needed. */
                if (bdeco < 0 && !is_btn) {
                    const css_style *cs = cached_element_style_ref(el, sheet, &cache);
                    if (css_has_boxdeco(cs))
                        bdeco = box_reg_id_ex(&box_reg, n, cs, pv_cached_font_px(&cache, n), sheet, &cache);
                }
                if (ictl_checked >= 0) pv_set_input_checked(v, ictl_checked);
                if (ictl_opts != NULL) {
                    pv_set_input_select_opts(v, ictl_opts);
                    free(ictl_opts);
                }
                /* A form control inside a flex/grid container is one of its items:
                 * carry the container annotation exactly as text runs and placeholder
                 * leaves do. Without it the control's run had cont_id -1, which BREAKS
                 * the container's maximal run in the top-level layout loop -- a
                 * <select>/<input> mid-column split the flex row into stacked pieces
                 * (jkanime's player column collapsed to one narrow column). */
                pv_set_container(v, ictl_cont.id, ictl_cont.display, ictl_cont.gap,
                                 ictl_cont.justify, ictl_cont.cols, ictl_cont.wrap,
                                 ictl_cont.row_gap, ictl_cont.align_items);
                pv_set_grid(v, ictl_cont.col_w, PV_GRID_TRACKS, ictl_cont.col_span);
                pv_set_grid_rows(v, ictl_cont.grid_rows);
                pv_set_cont_box(v, ictl_cont.box_id);
                pv_set_row_span(v, ictl_cont.row_span);
                pv_set_grid_area(v, ictl_cont.grid_row_start, ictl_cont.grid_col_start);
                pv_set_flex(v, ictl_cont.grow, ictl_cont.shrink, ictl_cont.basis,
                            ictl_cont.order, ictl_cont.direction, ictl_cont.align_self);
                pv_set_flex_mauto(v, ictl_cont.mauto);
                pv_set_justify_self(v, ictl_cont.justify_self);
                pv_set_cont_item(v, item_ordinal(&items, ictl_cont.id, ictl_cont.item));
                link_cont_chain(&reg, &items, &ictl_cont);
                pv_set_float(v, ictl_cont.float_side, ictl_cont.float_id, ictl_cont.float_clear,
                         ictl_cont.float_ml, ictl_cont.float_ml_pct,
                         ictl_cont.float_mr, ictl_cont.float_mr_pct,
                         ictl_cont.float_oid, ictl_cont.float_oside,
                         ictl_cont.float_oml, ictl_cont.float_oml_pct,
                         ictl_cont.float_omr, ictl_cont.float_omr_pct);
                pv_set_float_w(v, ictl_cont.float_w, ictl_cont.float_w_pct, ictl_cont.float_box, ictl_cont.float_ow, ictl_cont.float_ow_pct, ictl_cont.float_obox);
                /* The resolved inherited text extensions ride the input run too:
                 * caret_color tints the caret of the focused control (2026-07-10). */
                pv_set_text_ext(v, &ctl_ext);
                pv_set_block_id(v, bdeco);
                /* The UA identity of the control's BLOCK (a <p>, an <li>...): when the
                 * control opens that block's first line, the block's UA margin is
                 * the one the line takes -- without it a <p> starting with a field
                 * lost its 1em margins. */
                pv_set_ua_tag(v, (int)unused_box.ua);
                /* The control's OWN box (its author decoration), so the painter can
                 * drop the native chrome the way Firefox does once the author
                 * styles the control's background or border. */
                if (bdeco >= 0 && (size_t)bdeco < box_reg.count && box_reg.node[bdeco] == n)
                    pv_set_own_box(v, bdeco);
                if (itype != PV_IN_SUBMIT && itype != PV_IN_BUTTON && itype != PV_IN_SUBMIT_BOX
                    && itype != PV_IN_CHECKBOX && itype != PV_IN_RADIO) {
                    css_style ph = cch_pseudo_style(el, sheet, CSS_PSEUDO_PLACEHOLDER,
                                                    pv_cached_font_px(&cache, n), NULL, 0);
                    pv_set_input_placeholder(v, pv_placeholder_color(&ph));
                    if (itype == PV_IN_TEXTAREA)
                        pv_set_input_extent(v, control_chars(el, "cols"), control_chars(el, "rows"));
                    else if (itype == PV_IN_TEXT || itype == PV_IN_PASSWORD)
                        pv_set_input_extent(v, control_chars(el, "size"), 0);
                }
                v->runs[v->count - 1].ctl_lock = control_lock(el);
                v->runs[v->count - 1].ctl_dark =
                    cached_element_style_ref(el, sheet, &cache)->color_scheme == CSS_CSH_DARK;
                if (itype != PV_IN_SUBMIT_BOX && itype != PV_IN_CHECKBOX && itype != PV_IN_RADIO) {
                    pv_run *cr = &v->runs[v->count - 1];
                    cr->ctl_bare = pv_control_frame_cleared(cached_element_style_ref(el, sheet, &cache));
                    int field = (itype == PV_IN_TEXT || itype == PV_IN_PASSWORD || itype == PV_IN_TEXTAREA);
                    int button = (itype == PV_IN_SUBMIT || itype == PV_IN_BUTTON || itype == PV_IN_SELECT);
                    if ((field || button) && bdeco >= 0 && cr->own_box_id == bdeco)
                        ua_field_background(&box_reg.def[bdeco], cr->ctl_bare,
                                            cr->ctl_dark ? PV_DARK_FACE : field ? PV_UA_FIELD_BG : PV_UA_BUTTON_FACE);
                }
                pv_set_node_id(v, pv_node_map_id(&node_map, n));
            control_done:
                /* A <button> is an ordinary box whose content is walked: an empty one (an icon
                 * button: a size, a background image, a ::before glyph) still has to reach the
                 * empty-box path below, like any other element. */
                if (!is_btn) continue;
            }

            /* <progress> and <meter> — native bar widgets */
            if ((t == LXB_TAG_PROGRESS || t == LXB_TAG_METER)
                && !in_skipped_subtree(n, base, js_enabled)
                && !in_hidden_subtree(n, base, sheet, &cache, js_enabled)
                && !(reader && in_boilerplate_subtree(n, base))) {
            lxb_dom_element_t *el = lxb_dom_interface_element(n);

            const char *unused_href = NULL;
            size_t unused_hl = 0;
            const lxb_dom_node_t *block = NULL;
                int heading = 0, unused_fg = -1, unused_bg = -1;
                int unused_bold = 0, unused_italic = 0, unused_align = 0, unused_fs = 0;
                int unused_fs_abs = 0, unused_lh = 0, unused_deco = 0;
                const lxb_dom_node_t *unused_li = NULL;
                int unused_depth = 0, unused_ordered = 0;
                pv_cont_info unused_cont;
                pv_box_info unused_box;
                pv_text_ext ctl_ext;
                int unused_bdeco;
                resolve_context(n, base, sheet, &unused_href, &unused_hl, &block, &heading,
                                &unused_fg, &unused_bg, &unused_bold, &unused_italic,
                                &unused_align, &unused_fs, &unused_fs_abs, &unused_lh,
                                &unused_deco,
                                &unused_li, &unused_depth, &unused_ordered,
                                &reg, &unused_cont, &unused_box, &ctl_ext,
                                &box_reg, &float_reg, &unused_bdeco, &cache, &flowreg);
                (void)oof_line_step(&oofl, subtree_is_oof(n, sheet, &cache), &pending_break, &prev_block);
                float_line_step(&oofl, v, n, sheet, &cache, &pending_break, &prev_block);
                int brk = pending_break || (block != prev_block);
                pending_break = 0;
                prev_block = block;

                size_t vl = 0, ml = 0;
                const lxb_char_t *vattr = lxb_dom_element_get_attribute(el,
                    (const lxb_char_t *)"value", 5, &vl);
                const lxb_char_t *mattr = lxb_dom_element_get_attribute(el,
                    (const lxb_char_t *)"max", 3, &ml);

                char *val_str = (vattr != NULL && vl > 0)
                    ? dup_n((const char *)vattr, vl) : dup_n("0", 1);
                char *max_str = (mattr != NULL && ml > 0)
                    ? dup_n((const char *)mattr, ml) : dup_n("1", 1);

                if (t == LXB_TAG_METER) {
                    /* Encode min/max/low/high/optimum as comma-separated */
                    size_t minl = 0, lowl = 0, highl = 0, optl = 0;
                    const lxb_char_t *minattr = lxb_dom_element_get_attribute(el,
                        (const lxb_char_t *)"min", 3, &minl);
                    const lxb_char_t *lowattr = lxb_dom_element_get_attribute(el,
                        (const lxb_char_t *)"low", 3, &lowl);
                    const lxb_char_t *highattr = lxb_dom_element_get_attribute(el,
                        (const lxb_char_t *)"high", 4, &highl);
                    const lxb_char_t *optattr = lxb_dom_element_get_attribute(el,
                        (const lxb_char_t *)"optimum", 7, &optl);
                    char meta[256];
                    int nw = snprintf(meta, sizeof meta, "%s,%s,%s,%s,%s",
                        (minattr && minl > 0) ? (const char *)minattr : "0",
                        max_str,
                        (lowattr && lowl > 0) ? (const char *)lowattr : "",
                        (highattr && highl > 0) ? (const char *)highattr : "",
                        (optattr && optl > 0) ? (const char *)optattr : "");
                    (void)nw;
                    free(max_str);
                    max_str = dup_n(meta, strlen(meta));
                    if (max_str == NULL) { free(val_str); rc = PV_ERR_OOM; goto cleanup; }
                }

                pv_input_type itype = (t == LXB_TAG_METER) ? PV_IN_METER : PV_IN_PROGRESS;
                pv_status st = pv_append_input(v, heading, brk, itype,
                    max_str, NULL, val_str, NULL, -1, 0);
                free(val_str); free(max_str);
                if (st != PV_OK) { rc = st; goto cleanup; }
                pv_set_text_ext(v, &ctl_ext);
                pv_set_node_id(v, pv_node_map_id(&node_map, n));
                continue;
            }

            /* Inline <svg>: emitted WHOLE as one run carrying its serialised
             * markup. Unlike <img> it is not gated by caps.images -- the grammar
             * svg_render accepts has no url form at all, so an inline SVG
             * structurally cannot fetch (spec/svg_render.md §1). Its own subtree
             * is suppressed from the text walk by is_skipped_tag; a NESTED <svg>
             * therefore never reaches here, it travels inside its parent's markup. */
            if (t == LXB_TAG_SVG && !in_skipped_subtree(n, base, js_enabled)
                && !in_hidden_subtree(n, base, sheet, &cache, js_enabled)
                && !(reader && in_boilerplate_subtree(n, base))) {
                size_t mlen = 0;
                char *markup = pv_svg_markup(n, sheet, &cache, &mlen);
                if (markup == NULL) { pending_break = 1; continue; }

                lxb_dom_element_t *el = lxb_dom_interface_element(n);
                size_t wl = 0, hl = 0;
                const lxb_char_t *ws =
                    lxb_dom_element_get_attribute(el, (const lxb_char_t *)"width", 5, &wl);
                const lxb_char_t *hs =
                    lxb_dom_element_get_attribute(el, (const lxb_char_t *)"height", 6, &hl);
                int iw = parse_svg_dim(ws, wl, pv_cached_font_px(&cache, n));
                int ih = parse_svg_dim(hs, hl, pv_cached_font_px(&cache, n));
                int nat_w = iw, nat_h = ih;
                apply_css_replaced_size(el, sheet, &cache, &iw, &ih);
                /* `width: auto; height: auto` undoes the hints, not the natural size: that one IS the
                 * attributes (SVG 2 8.2, CSS Images 3 5.1). */
                if (iw <= 0 && ih <= 0) { iw = nat_w; ih = nat_h; }
                /* width/height of an outer <svg> are presentation hints (SVG 2 8.2): a percentage is
                 * one of the containing block, the height only when that one is definite. */
                const css_style *svg_sz = cached_element_style_ref(el, sheet, &cache);
                int svg_w_pct = svg_sz->pct[CSS_PCT_WIDTH];
                if (svg_w_pct == 0 && iw <= 0 && svg_sz->width <= 0) svg_w_pct = parse_pct_attr(ws, wl);
                if (ih <= 0) {
                    int hpct = svg_sz->pct[CSS_PCT_HEIGHT];
                    if (hpct == 0 && svg_sz->height <= 0) hpct = parse_pct_attr(hs, hl);
                    if (hpct > 0) {
                        int cbh = nearest_ancestor_definite_height(n, base, sheet, &cache);
                        if (cbh > 0) ih = (int)(((long long)cbh * hpct + 500) / 1000);
                        else ih = PV_SVG_H_PCT_BASE - (hpct < PV_SVG_H_PCT_MAX ? hpct : PV_SVG_H_PCT_MAX);
                    }
                }
                {
                    char pa[160];
                    svg_css_paint_attrs(el, sheet, &cache, pa, sizeof pa);
                    /* Without a viewBox the used size is the viewport its percentages and its <use>
                     * of a symbol fill (SVG 2 8.2): the drawing has no other way to know it. */
                    if (!lxb_dom_element_has_attribute(el, (const lxb_char_t *)"viewbox", 7)
                        && !lxb_dom_element_has_attribute(el, (const lxb_char_t *)"viewBox", 7)) {
                        size_t pn = strlen(pa);
                        if (iw > 0) (void)snprintf(pa + pn, sizeof pa - pn, " width=\"%d\"", iw);
                        pn = strlen(pa);
                        if (ih > 0) (void)snprintf(pa + pn, sizeof pa - pn, " height=\"%d\"", ih);
                    }
                    if (pa[0] != '\0') {
                        size_t nl = 0;
                        char *nm = pv_svg_append_root_attrs(markup, mlen, pa, &nl);
                        if (nm != NULL) { free(markup); markup = nm; mlen = nl; }
                    }
                }
                /* A viewBox-only <svg> (no width/height, attr or CSS) has no intrinsic
                 * pixel size: it fills its containing block. Seed the width from the
                 * nearest definite-width ancestor so svg_intrinsic_size derives the
                 * height from the viewBox ratio, instead of the render step mistaking
                 * the viewBox extent for intrinsic px (slashdot social-icon balloon). */
                if (iw <= 0 && ih <= 0) {
                    int cbw = nearest_ancestor_content_width(n, base, sheet, &cache);
                    if (cbw > 0) iw = cbw;
                }

                const char *unused_href = NULL;
                size_t unused_hl2 = 0;
                const lxb_dom_node_t *block = NULL;
                int heading = 0, unused_fg = -1, unused_bg = -1;
                int unused_bold = 0, unused_italic = 0, unused_align = 0;
                int unused_fs = 0, unused_fs_abs = 0, unused_lh = 0, unused_deco = 0;
                const lxb_dom_node_t *unused_li = NULL;
                int unused_depth = 0, unused_ordered = 0;
                pv_cont_info svg_cont;
                pv_box_info svg_box;
                pv_text_ext svg_ext;
                int bdeco;
                resolve_context(n, base, sheet, &unused_href, &unused_hl2, &block, &heading,
                                &unused_fg, &unused_bg, &unused_bold, &unused_italic,
                                &unused_align, &unused_fs, &unused_fs_abs, &unused_lh,
                                &unused_deco,
                                &unused_li, &unused_depth, &unused_ordered,
                                &reg, &svg_cont, &svg_box, &svg_ext,
                                &box_reg, &float_reg, &bdeco, &cache, &flowreg);
                /* An absolutely positioned <svg> (a decorative overlay: github's tab
                 * selection, every icon badge) is out of flow exactly like an
                 * <img> (CSS 2.1 9.7): no line break, its own box as the anchor,
                 * the oof flag. In flow it split the inline-block row it overlays,
                 * stacking every tab on its own line. */
                int svg_oof = subtree_is_oof(n, sheet, &cache);
                int opens_oof = oof_line_step(&oofl, svg_oof, &pending_break, &prev_block);
                float_line_step(&oofl, v, n, sheet, &cache, &pending_break, &prev_block);
                int brk = (pending_break || (block != prev_block)) && !opens_oof;
                pending_break = 0;
                prev_block = block;
                /* In flow its own box is drawn around the picture, like an <img>'s: opened as a box
                 * of the flow it came out empty after the icon, and its padding was lost. */
                int svg_own_box = -1;
                {
                    const css_style *ocs = cached_element_style_ref(el, sheet, &cache);
                    if (css_has_boxdeco(ocs))
                        svg_own_box = box_reg_id_ex(&box_reg, n, ocs, pv_cached_font_px(&cache, n),
                                                    sheet, &cache);
                }
                const css_style *svg_cs = cached_element_style_ref(el, sheet, &cache);
                if (svg_cs->position == CSS_POS_ABSOLUTE || svg_cs->position == CSS_POS_FIXED) {
                    if (svg_own_box >= 0) bdeco = svg_own_box;
                    svg_own_box = -1;
                } else if (svg_own_box >= 0 && bdeco == svg_own_box) {
                    bdeco = box_reg.def[svg_own_box].parent_id;
                }

                pv_status st = pv_append_svg(v, heading, brk, markup, iw, ih);
                free(markup);
                if (st != PV_OK) { rc = st; goto cleanup; }
                /* The run's colour is what `currentColor` means in the markup; the paints the
                 * CSS resolved are already written there (svg_css_paint_attrs). */
                {
                    const css_style *svg_own = cached_element_style_ref(el, sheet, &cache);
                    pv_set_color(v, unused_fg);
                    (void)svg_own;
                    if (svg_w_pct != 0) pv_set_box_pct(v, svg_w_pct, 0, 0, 0, 0);
                }
                /* Every container, float and item property an <img> carries, an <svg> carries too
                 * (a partial copy here lost its flex factors and its auto margins). */
                annotate_replaced_run(v, &reg, &items, &svg_cont, &svg_ext, unused_align,
                                      unused_fs, unused_fs_abs, unused_lh, unused_deco, svg_own_box);
                pv_set_block_id(v, bdeco);
                pv_set_replaced_valign(v, cached_element_style_ref(el, sheet, &cache));
                v->runs[v->count - 1].img_strut =
                    line_strut(n, cached_element_style_ref(el, sheet, &cache), &reg, &svg_cont);
                pv_set_node_id(v, pv_node_map_id(&node_map, n));
                pv_set_oof(v, svg_oof);
                continue;
            }

            const int is_canvas = (t == LXB_TAG_CANVAS && js_enabled);
            if ((t == LXB_TAG_IMG || pv_frame_marked(n) || is_canvas) && !in_skipped_subtree(n, base, js_enabled)
                && !in_hidden_subtree(n, base, sheet, &cache, js_enabled)
                && !(reader && in_boilerplate_subtree(n, base))) {
                /* `in_hidden_subtree` IS checked here (display:none is structural,
                 * spec/page_view.md): a thumbnail inside a display:none tab pane must
                 * not be emitted. It used to be skipped on the theory that JS-driven
                 * tabs set display:none on every pane and reveal one client-side; but
                 * with JS off (the default) the author's own `.active{display:block}`
                 * rule is what marks the visible pane, exactly what Firefox-with-
                 * no-JS does. Emitting the hidden panes' images reserved their
                 * broken-image boxes as alt text and inflated a card grid to several
                 * times its height (jkanime's donghuas/ovas panes). */
                lxb_dom_element_t *el = lxb_dom_interface_element(n);
                size_t al = 0;
                const lxb_char_t *alt =
                    lxb_dom_element_get_attribute(el, (const lxb_char_t *)"alt", 3, &al);
                size_t wl = 0, hl = 0;
                const lxb_char_t *ws =
                    lxb_dom_element_get_attribute(el, (const lxb_char_t *)"width", 5, &wl);
                const lxb_char_t *hs =
                    lxb_dom_element_get_attribute(el, (const lxb_char_t *)"height", 6, &hl);
                int iw = parse_dim(ws, wl);
                int ih = parse_dim(hs, hl);
                const int is_frame = (t == LXB_TAG_IFRAME);
                if (is_frame) {
                    if (iw < 0) iw = PV_FRAME_DEF_W;
                    if (ih < 0) ih = PV_FRAME_DEF_H;
                }
                if (is_canvas) {   /* HTML 4.12.5: 300x150 unless the attributes say otherwise */
                    if (iw < 0) iw = PV_CANVAS_DEF_W;
                    if (ih < 0) ih = PV_CANVAS_DEF_H;
                }
                apply_css_replaced_size(el, sheet, &cache, &iw, &ih);
                if (is_frame) frame_zero_size(el, sheet, &cache, &iw, &ih);
                size_t sl = 0;
                const lxb_char_t *src =
                    lxb_dom_element_get_attribute(el, (const lxb_char_t *)"src", 3, &sl);
                const char *img_src = (const char *)src;
                size_t img_src_len = sl;
                char frame_src[PV_FRAME_URL_MAX + sizeof PV_FRAME_SCHEME + 16];
                char canvas_src[sizeof PV_CANVAS_SCHEME + 16];
                if (is_canvas) {
                    /* The pixels travel with the view (pv_canvas_find): an internal scheme no
                     * <img> can resolve, never fetched (spec/js_canvas.md 4). */
                    int cr = snprintf(canvas_src, sizeof canvas_src, PV_CANVAS_SCHEME "%d",
                                      (int)pv_node_map_id(&node_map, n));
                    if (cr < 0 || (size_t)cr >= sizeof canvas_src) continue;
                    img_src = canvas_src;
                    img_src_len = (size_t)cr;
                    al = 0;
                    alt = NULL;
                } else if (is_frame) {
                    /* The src rides behind an internal scheme no <img> can resolve: the image
                     * pipeline never fetches it (render_doc/the painter look the frame up). */
                    size_t tl = 0;
                    const lxb_char_t *tok = lxb_dom_element_get_attribute(el, (const lxb_char_t *)"data-fzf", 8, &tl);
                    int nth = parse_dim(tok, tl);   /* its token tells it from another frame of the same src */
                    if (pv_frame_srcdoc(n)) { src = (const lxb_char_t *)"#"; sl = 1; }   /* written in the page: its address is the page's */
                    char id[16] = "";
                    if (nth > 0) snprintf(id, sizeof id, "%d:", nth);
                    int fr = snprintf(frame_src, sizeof frame_src, PV_FRAME_SCHEME "%s%.*s", id,
                                      (int)(sl < PV_FRAME_URL_MAX ? sl : PV_FRAME_URL_MAX),
                                      src != NULL ? (const char *)src : "");
                    if (fr < 0 || (size_t)fr >= sizeof frame_src) continue;
                    img_src = frame_src;
                    img_src_len = (size_t)fr;
                    al = 0;
                    alt = NULL;
                }
                if (img_src == NULL || img_src_len == 0) {
                    /* No plain src: select the best srcset candidate for the
                     * viewport width (1000px default for headless/export).
                     * Also parse the sizes attribute for the effective slot
                     * width. Falls back to the first candidate on failure. */
                    size_t ssl = 0;
                    const lxb_char_t *srcset = lxb_dom_element_get_attribute(
                        el, (const lxb_char_t *)"srcset", 6, &ssl);
                    if (srcset != NULL && ssl > 0) {
                        size_t szl = 0;
                        const lxb_char_t *sizes = lxb_dom_element_get_attribute(
                            el, (const lxb_char_t *)"sizes", 5, &szl);
                        int sw = srcset_slot_width(sizes, szl, 1000);
                        srcset_best_url(srcset, ssl, sw, &img_src, &img_src_len);
                    }
                    if (img_src == NULL) {
                        /* Last resort: first candidate. */
                        srcset_first_url(srcset, ssl, &img_src, &img_src_len);
                    }
                    if (img_src == NULL) {
                        /* No usable source: still a broken image (HTML §4.8.3)
                         * when there is something to show -- alt text or a
                         * declared box. The empty src resolves to no fetch
                         * downstream (rp_evaluate rejects it). A bare <img>
                         * with nothing to show keeps the old skip. */
                        const css_style *bcs = cached_element_style_ref(el, sheet, &cache);
                        if (al == 0 && (iw <= 0 || ih <= 0) && bcs->pct[CSS_PCT_WIDTH] <= 0) continue;
                        img_src = "";
                        img_src_len = 0;
                    }
                }

                const char *unused_href = NULL;
                size_t unused_hl = 0;
                const lxb_dom_node_t *block = NULL;
                int heading = 0, unused_fg = -1, unused_bg = -1;
                int unused_bold = 0, unused_italic = 0, unused_align = 0, unused_fs = 0;
                int unused_fs_abs = 0, unused_lh = 0, unused_deco = 0;
                const lxb_dom_node_t *unused_li = NULL;
                int unused_depth = 0, unused_ordered = 0;
                pv_cont_info img_cont;
                pv_box_info unused_box;
                pv_text_ext img_ext;
                int bdeco;
                resolve_context(n, base, sheet, &unused_href, &unused_hl, &block, &heading,
                                &unused_fg, &unused_bg, &unused_bold, &unused_italic,
                                &unused_align, &unused_fs, &unused_fs_abs, &unused_lh,
                                &unused_deco,
                                &unused_li, &unused_depth, &unused_ordered,
                                &reg, &img_cont, &unused_box, &img_ext,
                                &box_reg, &float_reg, &bdeco, &cache, &flowreg);
                int img_oof = subtree_is_oof(n, sheet, &cache);
                int opens_oof = oof_line_step(&oofl, img_oof, &pending_break, &prev_block);
                float_line_step(&oofl, v, n, sheet, &cache, &pending_break, &prev_block);
                int brk = (pending_break || (block != prev_block)) && !opens_oof;
                pending_break = 0;
                prev_block = block;

                char *src_dup = dup_n(img_src, img_src_len);
                if (src_dup == NULL) { rc = PV_ERR_OOM; goto cleanup; }
                char *alt_dup = (alt != NULL) ? collapse_ws((const char *)alt, al) : dup_n("", 0);
                if (alt_dup == NULL) { free(src_dup); rc = PV_ERR_OOM; goto cleanup; }

                pv_status st = pv_append_image(v, heading, brk, alt_dup, src_dup, iw, ih);
                free(src_dup);
                free(alt_dup);
                if (st != PV_OK) { rc = st; goto cleanup; }
                {   /* a height attribute is a declared height too, once the width is a percentage */
                    const css_style *rs = cached_element_style_ref(el, sheet, &cache);
                    v->runs[v->count - 1].img_h_css = css_replaced_h_fixed(el, sheet, &cache) ||
                        (rs->pct[CSS_PCT_WIDTH] != 0 && rs->height == CSS_LEN_UNSET && !rs->height_auto &&
                         rs->pct[CSS_PCT_HEIGHT] == 0 && v->runs[v->count - 1].img_h > 0);
                }
                {
                    size_t ll = 0;
                    const lxb_char_t *lv = lxb_dom_element_get_attribute(
                        el, (const lxb_char_t *)"loading", 7, &ll);
                    v->runs[v->count - 1].img_lazy =
                        (lv != NULL && ll == 4 && strncasecmp((const char *)lv, "lazy", 4) == 0);
                }
                {
                    const css_style *dcs = cached_element_style_ref(el, sheet, &cache);
                    /* A flex/grid item is blockified (CSS Display 3 2.7), so an
                     * <img> that is one keeps its box like a display:block one. */
                    int img_item = img_cont.id >= 0 && (size_t)img_cont.id < reg.count
                                   && n->parent == reg.node[img_cont.id];
                    v->runs[v->count - 1].img_inline =
                        (dcs->display == CSS_DISP_UNSET || dcs->display == CSS_DISP_INLINE)
                        && !is_out_of_flow(dcs) && dcs->float_side != CSS_FLOAT_LEFT
                        && dcs->float_side != CSS_FLOAT_RIGHT && !img_item;
                    /* A float is out of flow (CSS 2.1 9.5): it does not begin the line, so
                     * the break it consumed is still pending for what follows -- white
                     * space after it is at the line's start and generates nothing. */
                    if (brk && (dcs->float_side == CSS_FLOAT_LEFT ||
                                dcs->float_side == CSS_FLOAT_RIGHT))
                        pending_break = 1;
                }
                /* resolve_context tracks the innermost box-generating ANCESTOR, not
                 * the replaced element itself, so an <img> that carries its own box
                 * (a declared width, an aspect-ratio, a border/radius) had no way to
                 * reach the painter with it -- and an unavailable image then lost the
                 * box its author reserved and collapsed to a text-height bar. Same
                 * registration the form-control path above already does, for the same
                 * reason. */
                /* The nearest ANCESTOR box, before the element's own is registered:
                 * an in-flow image is content of that box exactly like a text run,
                 * so the box (a card) opens before the image instead of after it. */
                int img_anc_box = bdeco;
                /* The image's OWN box is its own decoration's (a border, a margin,
                 * a declared width) or none -- never the ancestor's: inside a
                 * decorated <figure> the old fallback handed the image the
                 * figure's box, so its own `border:1px;margin:3px` frame (the
                 * wikipedia thumbnail) was never registered. */
                int img_own_box = -1;
                {
                    const css_style *rcs = cached_element_style_ref(el, sheet, &cache);
                    /* A background shows through a transparent picture, and is all a pending one has. */
                    if (css_has_boxdeco(rcs) || rcs->background != -1 || rcs->bg_grad_n >= 2 ||
                        rcs->bg_image_url[0] != '\0')
                        img_own_box = box_reg_id_ex(&box_reg, n, rcs,
                                                    pv_cached_font_px(&cache, n), sheet, &cache);
                }
                if (bdeco < 0) bdeco = img_own_box;
                /* A block-level picture generates a box, so the walk stopped at itself: its run sits
                 * in the box around it. Opened in the flow too, its own margin counted twice. */
                if (img_own_box >= 0 && img_anc_box == img_own_box)
                    img_anc_box = box_reg.def[img_own_box].parent_id;
                /* The element's OWN width in % is its used width (CSS 2.1
                 * §10.3.2), not a cap: without this half an `img{width:50%}`
                 * keeps its intrinsic bitmap and every responsive thumbnail
                 * mis-sizes (spec/box_engine.md tanda 42). px widths already
                 * ride img_w/img_h via apply_css_replaced_size; only the
                 * symbolic half travels here, like every <length-percentage>.
                 * Memoized by the style cache, so one resolve per element. */
                {
                    const css_style *ics = cached_element_style_ref(el, sheet, &cache);
                    if (ics->pct[CSS_PCT_WIDTH] != 0)
                        pv_set_box_pct(v, ics->pct[CSS_PCT_WIDTH], 0, 0, 0, 0);
                    /* A percentage cap makes the picture compressible (Sizing 3 5.2.2). */
                    if (ics->pct[CSS_PCT_MAX_WIDTH] > 0)
                        pv_set_box_maxw(v, 0, ics->pct[CSS_PCT_MAX_WIDTH]);
                    v->runs[v->count - 1].img_strut = line_strut(n, ics, &reg, &img_cont);
                }
                annotate_replaced_run(v, &reg, &items, &img_cont, &img_ext,
                                      unused_align, unused_fs, unused_fs_abs,
                                      unused_lh, unused_deco, img_own_box);
                /* Its own, which the inherited text extensions just written know nothing of. */
                pv_set_replaced_valign(v, cached_element_style_ref(el, sheet, &cache));
                /* An image inside an out-of-flow subtree carries its nearest
                 * box block_id (spec/float.md §7d, slashdot rail): without an
                 * anchor the layout layer cannot position it and it falls
                 * into flow as a full-width row. Gated on img_oof, so every
                 * in-flow image keeps block_id == -1 byte-identically. */
                if (img_oof) pv_set_block_id(v, bdeco);
                else if (img_anc_box >= 0) pv_set_block_id(v, img_anc_box);
                /* An unavailable image renders its alt as inline text in the
                 * element's colour and emphasis (HTML Rendering 15.4.2). */
                pv_set_color(v, unused_fg);
                pv_set_emphasis(v, unused_bold > 0, unused_italic > 0);
                pv_set_node_id(v, pv_node_map_id(&node_map, n));
                pv_set_oof(v, img_oof);
            } else if ((t == LXB_TAG_VIDEO || t == LXB_TAG_AUDIO) && media_has_source(n)
                       && !in_skipped_subtree(n, base, js_enabled)
                       && !in_hidden_subtree(n, base, sheet, &cache, js_enabled)
                       && !(reader && in_boilerplate_subtree(n, base))) {
                lxb_dom_element_t *el = lxb_dom_interface_element(n);
                size_t sl = 0;
                const lxb_char_t *src =
                    lxb_dom_element_get_attribute(el, (const lxb_char_t *)"src", 3, &sl);
                /* If no direct src, pick a <source> child. Modern pages list
                 * several alternatives; prefer, by the type attribute, the
                 * containers the media pipeline plays natively (HLS playlists
                 * and MPEG-TS/MP4), falling back to the first source found. */
                if ((src == NULL || sl == 0)) {
                    const lxb_char_t *first_src = NULL;
                    size_t first_sl = 0;
                    for (lxb_dom_node_t *ch = n->first_child; ch != NULL; ch = ch->next) {
                        if (ch->type != LXB_DOM_NODE_TYPE_ELEMENT
                            || node_tag(ch) != LXB_TAG_SOURCE)
                            continue;
                        lxb_dom_element_t *sel = lxb_dom_interface_element(ch);
                        size_t ssl = 0;
                        const lxb_char_t *ssrc = lxb_dom_element_get_attribute(sel,
                            (const lxb_char_t *)"src", 3, &ssl);
                        if (ssrc == NULL || ssl == 0) continue;
                        if (first_src == NULL) { first_src = ssrc; first_sl = ssl; }
                        size_t tl = 0;
                        const lxb_char_t *ty = lxb_dom_element_get_attribute(sel,
                            (const lxb_char_t *)"type", 4, &tl);
                        if (ty != NULL && tl > 0
                            && (mem_contains_ci(ty, tl, "mpegurl")
                                || mem_contains_ci(ty, tl, "mp2t")
                                || mem_contains_ci(ty, tl, "mp4"))) {
                            src = ssrc; sl = ssl;
                            break;
                        }
                    }
                    if (src == NULL || sl == 0) { src = first_src; sl = first_sl; }
                }
                if (src == NULL || sl == 0) continue; /* no source: nothing to show */

                size_t al = 0;
                const lxb_char_t *alt =
                    lxb_dom_element_get_attribute(el, (const lxb_char_t *)"alt", 3, &al);
                size_t wl = 0, hl = 0;
                const lxb_char_t *ws =
                    lxb_dom_element_get_attribute(el, (const lxb_char_t *)"width", 5, &wl);
                const lxb_char_t *hs =
                    lxb_dom_element_get_attribute(el, (const lxb_char_t *)"height", 6, &hl);
                int iw = parse_dim(ws, wl);
                int ih = parse_dim(hs, hl);
                apply_css_replaced_size(el, sheet, &cache, &iw, &ih);

                size_t pl = 0;
                const lxb_char_t *poster = NULL;
                if (t == LXB_TAG_VIDEO) {
                    poster = lxb_dom_element_get_attribute(el,
                        (const lxb_char_t *)"poster", 6, &pl);
                }

                const char *unused_href = NULL;
                size_t unused_hl = 0;
                const lxb_dom_node_t *block = NULL;
                int heading = 0, unused_fg = -1, unused_bg = -1;
                int unused_bold = 0, unused_italic = 0, unused_align = 0, unused_fs = 0;
                int unused_fs_abs = 0, unused_lh = 0, unused_deco = 0;
                const lxb_dom_node_t *unused_li = NULL;
                int unused_depth = 0, unused_ordered = 0;
                pv_cont_info vid_cont;
                pv_box_info unused_box;
                pv_text_ext vid_ext;
                int bdeco;
                resolve_context(n, base, sheet, &unused_href, &unused_hl, &block, &heading,
                                &unused_fg, &unused_bg, &unused_bold, &unused_italic,
                                &unused_align, &unused_fs, &unused_fs_abs, &unused_lh,
                                &unused_deco,
                                &unused_li, &unused_depth, &unused_ordered,
                                &reg, &vid_cont, &unused_box, &vid_ext,
                                &box_reg, &float_reg, &bdeco, &cache, &flowreg);
                /* A positioned <video> leaves the flow exactly like an <img>
                 * (CSS 2.1 9.7): a break before it would give it a row of its own. */
                int vid_oof = subtree_is_oof(n, sheet, &cache);
                int opens_oof = oof_line_step(&oofl, vid_oof, &pending_break, &prev_block);
                float_line_step(&oofl, v, n, sheet, &cache, &pending_break, &prev_block);
                int brk = (pending_break || (block != prev_block)) && !opens_oof;
                pending_break = 0;
                prev_block = block;

                char *src_dup = dup_n((const char *)src, sl);
                if (src_dup == NULL) { rc = PV_ERR_OOM; goto cleanup; }
                char *alt_dup = (alt != NULL) ? collapse_ws((const char *)alt, al) : dup_n("", 0);
                if (alt_dup == NULL) { free(src_dup); rc = PV_ERR_OOM; goto cleanup; }
                char *poster_dup = (poster != NULL && pl > 0)
                                   ? dup_n((const char *)poster, pl) : NULL;
                if (poster != NULL && pl > 0 && poster_dup == NULL) {
                    free(src_dup); free(alt_dup); rc = PV_ERR_OOM; goto cleanup;
                }

                pv_status st = pv_append_video(v, heading, brk, alt_dup,
                                                src_dup, poster_dup, iw, ih);
                free(src_dup);
                free(alt_dup);
                free(poster_dup);
                if (st != PV_OK) { rc = st; goto cleanup; }
                /* A <video> is a replaced element like an <img>, so it takes part
                 * in its surroundings the same way: it can be a flex/grid item and
                 * it inherits its ancestor <figure>'s float. Emitting it bare gave
                 * it a full-width band of its own. */
                /* Its own box (inset, margin, border, % size) and the ancestor's, as for <img>. */
                int vid_anc_box = bdeco, vid_own_box = -1;
                v->runs[v->count - 1].media = (t == LXB_TAG_AUDIO ? PV_MEDIA_AUDIO : 0) |
                    (lxb_dom_element_has_attribute(el, (const lxb_char_t *)"controls", 8) ? PV_MEDIA_CONTROLS : 0);
                v->runs[v->count - 1].img_h_css = css_replaced_h_fixed(el, sheet, &cache);
                const css_style *vcs = cached_element_style_ref(el, sheet, &cache);
                if (css_has_boxdeco(vcs))
                    vid_own_box = box_reg_id_ex(&box_reg, n, vcs, pv_cached_font_px(&cache, n), sheet, &cache);
                if (bdeco < 0) bdeco = vid_own_box;
                if (vid_own_box >= 0 && vid_anc_box == vid_own_box)
                    vid_anc_box = box_reg.def[vid_own_box].parent_id;
                if (vcs->pct[CSS_PCT_WIDTH] != 0)
                    pv_set_box_pct(v, vcs->pct[CSS_PCT_WIDTH], 0, 0, 0, 0);
                v->runs[v->count - 1].img_strut = line_strut(n, vcs, &reg, &vid_cont);
                annotate_replaced_run(v, &reg, &items, &vid_cont, &vid_ext,
                                      unused_align, unused_fs, unused_fs_abs,
                                      unused_lh, unused_deco, vid_own_box);
                if (vid_oof) pv_set_block_id(v, bdeco);
                else if (vid_anc_box >= 0) pv_set_block_id(v, vid_anc_box);
                pv_set_node_id(v, pv_node_map_id(&node_map, n));
                pv_set_oof(v, vid_oof);
            } else if (t == LXB_TAG_IFRAME
                       && !in_skipped_subtree(n, base, js_enabled)
                       && !in_hidden_subtree(n, base, sheet, &cache, js_enabled)
                       && !(reader && in_boilerplate_subtree(n, base))) {
                /* Embedded frame as a navigable link (2026-09-29, fase captcha):
                 * display-only, no fetch here (the content fetch stays gated by
                 * net in jd_process_iframes). href carries the raw src; the click
                 * path resolves it against the page URL (ln_resolve). */
                lxb_dom_element_t *el = lxb_dom_interface_element(n);
                size_t sl = 0;
                const lxb_char_t *src =
                    lxb_dom_element_get_attribute(el, (const lxb_char_t *)"src", 3, &sl);
                if (src == NULL || sl == 0) continue; /* a blank frame took the image path */
                /* Label is display text only; truncate a hostile long src (V-004:
                 * snprintf NUL-terminates; truncation keeps a valid prefix). */
                char label[1024];
                int lr = snprintf(label, sizeof label, "Embedded frame: %.*s",
                                  (int)sl, (const char *)src);
                if (lr < 0) continue;
                const char *unused_href = NULL;
                size_t unused_hl = 0;
                const lxb_dom_node_t *block = NULL;
                int heading = 0, unused_fg = -1, unused_bg = -1;
                int unused_bold = 0, unused_italic = 0, unused_align = 0, unused_fs = 0;
                int unused_fs_abs = 0, unused_lh = 0, unused_deco = 0;
                const lxb_dom_node_t *unused_li = NULL;
                int unused_depth = 0, unused_ordered = 0;
                pv_cont_info frame_cont;
                pv_box_info unused_box;
                pv_text_ext frame_ext;
                int bdeco;
                resolve_context(n, base, sheet, &unused_href, &unused_hl, &block, &heading,
                                &unused_fg, &unused_bg, &unused_bold, &unused_italic,
                                &unused_align, &unused_fs, &unused_fs_abs, &unused_lh,
                                &unused_deco,
                                &unused_li, &unused_depth, &unused_ordered,
                                &reg, &frame_cont, &unused_box, &frame_ext,
                                &box_reg, &float_reg, &bdeco, &cache, &flowreg);
                int frame_oof = subtree_is_oof(n, sheet, &cache);
                int opens_oof = oof_line_step(&oofl, frame_oof, &pending_break, &prev_block);
                float_line_step(&oofl, v, n, sheet, &cache, &pending_break, &prev_block);
                int brk = (pending_break || (block != prev_block)) && !opens_oof;
                pending_break = 0;
                prev_block = block;

                char *href_dup = dup_n((const char *)src, sl);
                if (href_dup == NULL) { rc = PV_ERR_OOM; goto cleanup; }
                char *label_dup = dup_n(label, strlen(label));
                if (label_dup == NULL) { free(href_dup); rc = PV_ERR_OOM; goto cleanup; }

                pv_status st = pv_append(v, PV_LINK, heading, brk, label_dup, href_dup);
                free(label_dup);
                free(href_dup);
                if (st != PV_OK) { rc = st; goto cleanup; }
                annotate_replaced_run(v, &reg, &items, &frame_cont, &frame_ext,
                                      unused_align, unused_fs, unused_fs_abs,
                                      unused_lh, unused_deco, bdeco);
                if (frame_oof) pv_set_block_id(v, bdeco);
                pv_set_node_id(v, pv_node_map_id(&node_map, n));
                pv_set_oof(v, frame_oof);
            } else if ((element_is_content_leaf(n, sheet, &cache)
                        || (pv_element_has_before(n, sheet, &cache)
                            && (!subtree_has_own_text(n, base, sheet, &cache,
                                                      js_enabled, reader, 0)
                                || pv_deep_text_oof_before(n, sheet, &cache))))
                       && !in_skipped_subtree(n, base, js_enabled)
                       && !in_hidden_subtree(n, base, sheet, &cache, js_enabled)
                       && !in_closed_details_subtree(n, base)
                       && !(reader && in_boilerplate_subtree(n, base))) {
                /* Empty box-generating leaf (2026-07-26, spec/page_view.md §4
                 * "Cajas vacías"): a decorated element with no content of its own
                 * -- a styled bar, spacer, grid tile, or icon. The text-node walk
                 * never reaches it, so its box would never be registered and it
                 * would vanish, unlike a real browser where an empty <div> with a
                 * background/size paints and reserves space. Emit a zero-content
                 * placeholder run carrying its box block_id and flex/grid
                 * membership so open_box/close_top_box reserve box_h and paint the
                 * decoration through the existing machinery. The box-generation
                 * gate is the SAME as for elements with content (is_block_like +
                 * css_has_boxdeco): whether a box exists is decided by style, not
                 * by content (CSS semantics). */
                const css_style *ecs = cached_element_style_ref(lxb_dom_interface_element(n), sheet, &cache);
                /* An empty, decoration-less flex/grid item that GROWS is a layout
                 * spacer (a nav bar's <span style="flex:1"></span>): it holds no
                 * content of its own yet must reserve the free space so its siblings
                 * distribute correctly (the "Sign in pushed to the far right"
                 * pattern). A flex-grow value only takes effect when the direct
                 * parent is a flex/grid container, so gate on that too -- otherwise a
                 * stray flex-grow on a block-flow element would emit a blank line. */
                int flex_spacer = 0;
                if (ecs->flex_grow > 0 && n->parent != NULL
                    && n->parent->type == LXB_DOM_NODE_TYPE_ELEMENT) {
                    const css_style *pcs = cached_element_style_ref(
                        lxb_dom_interface_element((lxb_dom_node_t *)n->parent), sheet, &cache);
                    if (is_layout_container(n->parent, pcs, sheet, &cache))
                        flex_spacer = 1;
                }
                /* The generated boxes (spec/page_view.md "Cajas generadas"): a
                 * ::before/::after whose `content` generates a box with a style of
                 * its own -- the aspect-ratio spacer, the decorative bar, the icon
                 * tile. Asked only when the cascade said `content` is on. */
                css_style bps, aps;
                memset(&bps, 0, sizeof bps);
                memset(&aps, 0, sizeof aps);
                int bbox_want = 0, abox_want = 0, before_hidden = 0, after_hidden = 0;
                int binline = 0, ainline = 0;   /* generated text with an inline box of its own */
                if (ecs->content_before_on) {
                    bps = cached_pseudo_style(lxb_dom_interface_element(n), sheet, &cache,
                                              CSS_PSEUDO_BEFORE);
                    before_hidden = (bps.display == CSS_DISP_NONE);
                    bbox_want = pseudo_generates_box(&bps);
                    binline = !bbox_want && ecs->content_str[0] != '\0' && pseudo_inline_box(&bps);
                }
                if (ecs->content_after_on) {
                    aps = cached_pseudo_style(lxb_dom_interface_element(n), sheet, &cache,
                                              CSS_PSEUDO_AFTER);
                    after_hidden = (aps.display == CSS_DISP_NONE);
                    abox_want = pseudo_generates_box(&aps);
                    ainline = !abox_want && ecs->content_after_str[0] != '\0' && pseudo_inline_box(&aps);
                }
                /* Visible generated text alone makes the element a line of content. */
                int after_text = ecs->content_after_str[0] != '\0' && !after_hidden
                                 && aps.visibility != CSS_VIS_HIDDEN;
                /* A flex/grid item is blockified, whatever its display (CSS Display 3 2.7): an empty
                 * decorated <b> or <span> there is a box; on a line it is none. */
                if ((css_has_boxdeco(ecs) && (is_block_like_style(node_tag(n), ecs) ||
                                              is_layout_item(n, sheet, &cache)))
                    || flex_spacer
                    || (ecs->content_before_str[0] != '\0' && !before_hidden)
                    || after_text || bbox_want || abox_want) {
                    const char *ehref = NULL; size_t ehl = 0;
                    const lxb_dom_node_t *eblock = NULL;
                    int eheading = 0, efg = -1, ebg = -1, ebold = 0, eitalic = 0;
                    int ealign = 0, efs = 0, efs_abs = 0, elh = 0, edeco = -1;
                    const lxb_dom_node_t *eli = NULL;
                    int edepth = 0, eordered = 0, ebdeco = -1;
                    pv_cont_info econt;
                    pv_box_info ebox;
                    pv_text_ext eext;
                    resolve_context(n, base, sheet, &ehref, &ehl, &eblock, &eheading,
                                    &efg, &ebg, &ebold, &eitalic, &ealign, &efs, &efs_abs,
                                    &elh, &edeco,
                                    &eli, &edepth, &eordered, &reg, &econt, &ebox, &eext,
                                    &box_reg, &float_reg, &ebdeco, &cache, &flowreg);
                    /* The placeholder run IS this element's own line content: its own
                     * vertical-align (not inherited, CSS 2.1 10.8.1) places the atom. */
                    if (ecs->valign != CSS_VA_UNSET) eext.valign = ecs->valign;
                    int host_oof = subtree_is_oof(n, sheet, &cache);
                    /* A host with content of its own owes no line of its own to an out-of-flow
                     * ::before: the run is the generated box's alone (as a run of a flex host it
                     * would be one more item). */
                    int glow_only = bbox_want && pseudo_is_oof(&bps) && has_flow_content(n, base, sheet, &cache, js_enabled, reader, 0);
                    int eleaf_oof = host_oof || glow_only;
                    if (!eleaf_oof) {
                        (void)oof_line_step(&oofl, 0, &pending_break, &prev_block);
                        float_line_step(&oofl, v, n, sheet, &cache, &pending_break, &prev_block);
                    }
                    int ebrk = (pending_break || (eblock != prev_block))
                        && !eleaf_oof;
                    /* Out of flow: the line it sits in, and the break that line owes, are untouched
                     * (Slashdot's absolute search button pushed the Login links a row down). */
                    if (!eleaf_oof) {
                        pending_break = 0;
                        prev_block = eblock;
                    }
                    const char *leaf_text = "";
                    if (ecs->content_str[0] != '\0' && !before_hidden) leaf_text = ecs->content_str;
                    double efpx = pv_cached_font_px(&cache, n);
                    int before_box = bbox_want
                        ? pseudo_box_reg(&box_reg, n, CSS_PSEUDO_BEFORE, &bps, ebdeco, efpx)
                        : binline ? pseudo_inline_reg(&box_reg, n, CSS_PSEUDO_BEFORE, &bps, ebdeco, efpx) : -1;
                    int after_box = abox_want
                        ? pseudo_box_reg(&box_reg, n, CSS_PSEUDO_AFTER, &aps, ebdeco, efpx)
                        : ainline ? pseudo_inline_reg(&box_reg, n, CSS_PSEUDO_AFTER, &aps, ebdeco, efpx) : -1;
                    /* An in-flow ::before box takes the element's run (its parent is
                     * the element's box, so reconciling it opens both). An
                     * out-of-flow one keeps the element's run and adds its own. */
                    int before_in_flow = (before_box >= 0 && !pseudo_is_oof(&bps));
                    /* Entry emission IS the decision for these pseudos: the blank text
                     * node between the host's tags must find the verdict made, or it
                     * would emit the same generated box a second time. */
                    if (ecs->content_before_on)
                        pv_ptrmap_put(&pseudo_memo, pseudo_key(n, CSS_PSEUDO_BEFORE),
                                      before_hidden ? -2 : before_box);
                    if (ecs->content_after_on)
                        pv_ptrmap_put(&pseudo_memo, pseudo_key(n, CSS_PSEUDO_AFTER),
                                      after_hidden ? -2 : after_box);
                    const char *main_text = (before_box >= 0 && !before_in_flow) && !glow_only ? "" : leaf_text;
                    pv_status st = pv_append(v, PV_TEXT, 0, ebrk, main_text, NULL);
                    if (st != PV_OK) { rc = st; goto cleanup; }
                    pv_set_oof(v, eleaf_oof);
                    if (!eleaf_oof) last_was_gap = 0;   /* out of flow: the space before it is still the last thing */
                    pv_set_emphasis(v, ebold, eitalic);
                    pv_set_indent(v, edepth);
                    pv_set_color(v, efg);
                    pv_set_bgcolor(v, ebg);
                    if (leaf_text[0] != '\0') {
                        int lc = ecs->color >= 0 ? ecs->color : efg;
                        int lb = ecs->bold >= 0 ? (ecs->bold > 0) : ebold;
                        int li = ecs->italic >= 0 ? (ecs->italic > 0) : eitalic;
                        if (ecs->content_before_on)
                            pseudo_text_style(&bps, lc, lb, li, &lc, &lb, &li);
                        if (lc >= 0) pv_set_color(v, lc);
                        if (ecs->background >= 0 && !box_reg_has(&box_reg, n)) pv_set_bgcolor(v, ecs->background);
                        pv_set_emphasis(v, lb, li);
                    }
                    pv_set_text_style(v, ealign, efs, efs_abs, elh, edeco);
                    pv_set_container(v, econt.id, econt.display, econt.gap, econt.justify,
                                     econt.cols, econt.wrap, econt.row_gap, econt.align_items);
                    pv_set_grid(v, econt.col_w, PV_GRID_TRACKS, econt.col_span);
                    pv_set_grid_rows(v, econt.grid_rows);
                    pv_set_cont_box(v, econt.box_id);
                    pv_set_row_span(v, econt.row_span);
                    pv_set_grid_area(v, econt.grid_row_start, econt.grid_col_start);
                    pv_set_flex(v, econt.grow, econt.shrink, econt.basis, econt.order,
                                econt.direction, econt.align_self);
                    pv_set_flex_mauto(v, econt.mauto);
                    pv_set_justify_self(v, econt.justify_self);
                    pv_set_cont_item(v, item_ordinal(&items, econt.id, econt.item));
                    link_cont_chain(&reg, &items, &econt);
                    pv_set_float(v, econt.float_side, econt.float_id, econt.float_clear,
                         econt.float_ml, econt.float_ml_pct,
                         econt.float_mr, econt.float_mr_pct,
                         econt.float_oid, econt.float_oside,
                         econt.float_oml, econt.float_oml_pct,
                         econt.float_omr, econt.float_omr_pct);
                    pv_set_float_w(v, econt.float_w, econt.float_w_pct, econt.float_box, econt.float_ow, econt.float_ow_pct, econt.float_obox);
                    pv_set_box(v, ebox.l, ebox.r, ebox.w, ebox.center, ebox.mt, ebox.mb);
                    pv_set_ua_tag(v, ebox.ua);
                    pv_set_box_pct(v, ebox.w_pct, ebox.l_pct, ebox.r_pct,
                                   ebox.mt_pct, ebox.mb_pct);
                    pv_set_box_maxw(v, ebox.mw, ebox.mw_pct);
                    pv_text_ext bext = eext;   /* the generated text's own font (pseudo_text_ext) */
                    if (ecs->content_before_on) pseudo_text_ext(&bext, &bps);
                    pv_set_text_ext(v, main_text[0] != '\0' ? &bext : &eext);
                    pv_set_block_id(v, (before_in_flow || glow_only) ? before_box : ebdeco);
                    if ((before_in_flow || glow_only) && bps.color >= 0) pv_set_color(v, bps.color);
                    if (main_text[0] == '\0' && ecs->display == CSS_DISP_INLINE_BLOCK &&
                        ecs->font_scale == 0 && ecs->line_scale == 0) {   /* so its font is its line's */
                        pv_cont_info line = econt;
                        if (line.anon_row) line.id = -1;      /* the row is a line of its block */
                        v->runs[v->count - 1].img_strut = line_strut(n, ecs, &reg, &line);
                    }
                    pv_set_node_id(v, pv_node_map_id(&node_map, n));
                    if (before_box >= 0 && !before_in_flow && !glow_only) {
                        pv_status sb = pv_append(v, PV_TEXT, 0, 0, leaf_text, NULL);
                        if (sb != PV_OK) { rc = sb; goto cleanup; }
                        annotate_flow_run(v, &reg, &items, &econt, &ebox);
                        pv_set_text_ext(v, &bext);
                        pv_set_oof(v, 1);
                        pv_set_block_id(v, before_box);
                        if (bps.color >= 0) pv_set_color(v, bps.color);
                        pv_set_node_id(v, pv_node_map_id(&node_map, n));
                    }
                    if ((ecs->content_after_str[0] != '\0' || after_box >= 0) && !after_hidden) {
                        int ablock = (aps.display == CSS_DISP_BLOCK || aps.display == CSS_DISP_FLEX
                                      || aps.display == CSS_DISP_GRID
                                      || aps.display == CSS_DISP_LIST_ITEM);
                        pv_status st2 = pv_append(v, PV_TEXT, 0,
                                                  (after_box >= 0 && ablock) ? 1 : 0,
                                                  ecs->content_after_str, NULL);
                        if (st2 != PV_OK) { rc = st2; goto cleanup; }
                        pv_ptrmap_put(&after_emitted, n, 1);
                        pv_set_node_id(v, pv_node_map_id(&node_map, n));
                        int gc, gb, gi;
                        pseudo_text_style(&aps, pv_inherited_color(n, sheet, &cache),
                                          ebold, eitalic, &gc, &gb, &gi);
                        pv_set_color(v, gc);
                        pv_set_emphasis(v, gb, gi);
                        if (ecs->background >= 0 && !box_reg_has(&box_reg, n)) pv_set_bgcolor(v, ecs->background);
                        pv_set_indent(v, edepth);
                        pv_set_text_style(v, ealign, efs, efs_abs, elh, edeco);
                        annotate_flow_run(v, &reg, &items, &econt, &ebox);
                        pv_text_ext aext = eext;
                        pseudo_text_ext(&aext, &aps);
                        pv_set_text_ext(v, &aext);
                        pv_set_oof(v, (after_box >= 0 && pseudo_is_oof(&aps)) || host_oof);
                        pv_set_block_id(v, after_box >= 0 ? after_box : ebdeco);
                    }
                }
            } else if (!in_skipped_subtree(n, base, js_enabled) && !in_collected_cell(n, base, &flowreg)
                       && !in_hidden_subtree(n, base, sheet, &cache, js_enabled)
                       && !(reader && in_boilerplate_subtree(n, base))) {
                rc = pv_gen_enter(&gen, n);
                if (rc != PV_OK) goto cleanup;
            }
            continue;
        }
        if (n->type != LXB_DOM_NODE_TYPE_TEXT && !br_line) continue;
        if (in_skipped_subtree(n, base, js_enabled)) continue;
        if (in_collected_cell(n, base, &flowreg)) continue; /* emitted as a collected cell run */
        if (in_hidden_subtree(n, base, sheet, &cache, js_enabled)) continue; /* display:none */
        if (in_closed_details_subtree(n, base)) continue; /* collapsed <details> */
        if (reader && in_boilerplate_subtree(n, base)) continue; /* distraction-free */

        const char *raw = "";
        size_t raw_len = 0;
        if (!br_line) {
            lxb_dom_text_t *txt = lxb_dom_interface_text(n);
            raw = (const char *)txt->char_data.data.data;
            raw_len = txt->char_data.data.length;
            if (raw == NULL || raw_len == 0) continue;
        }

        const char *href = NULL;
        size_t href_len = 0;
        const lxb_dom_node_t *block = NULL;
        int heading = 0, fg = -1, bg = -1, bold = 0, italic = 0, align = 0, font_scale = 0;
        int font_abs = 0;
        int line_scale = 0, text_decoration = -1;
        const lxb_dom_node_t *li = NULL;
        int list_depth = 0, ordered = 0;
        pv_cont_info cont;
        pv_box_info box;
        pv_text_ext ext;
        int bdeco;
        resolve_context(n, base, sheet, &href, &href_len, &block, &heading, &fg, &bg,
                        &bold, &italic, &align, &font_scale, &font_abs, &line_scale,
                        &text_decoration,
                        &li, &list_depth, &ordered, &reg, &cont, &box, &ext,
                        &box_reg, &float_reg, &bdeco, &cache, &flowreg);

        /* A <br> ends the current line (HTML Rendering 15.3.6). When that line
         * holds nothing yet -- the <br> is its block's first content, follows a
         * block, or follows another <br> -- the line it ends is an EMPTY line box
         * with the height of its strut (CSS 2.1 9.4.2, 10.8), emitted as an empty
         * run that opens a line; the content after it starts a new one either way.
         * A <br> directly in a flex/grid container or out of flow leaves no line. */
        if (br_line) {
            int br_oof = subtree_is_oof(n->parent, sheet, &cache);
            int br_in_cont = cont.id >= 0 && (size_t)cont.id < reg.count &&
                             n->parent == reg.node[cont.id];
            /* A <br> styled display:block is still a line break, not an empty
             * block (Gecko): it never resolves as its own block here. */
            if (!br_oof) {
                (void)oof_line_step(&oofl, 0, &pending_break, &prev_block);
                float_line_step(&oofl, v, n, sheet, &cache, &pending_break, &prev_block);
            }
            int opens_line = block != n && (pending_break || block != prev_block);
            if (!opens_line || br_oof || br_in_cont) {
                pending_break = 1; br_pending = 1;
                br_block = (block == n) ? prev_block : block;
                continue;
            }
        }

        /* Pre-like blocks (white-space: pre / pre-wrap / pre-line) preserve
         * whitespace: the HTML parser keeps the source tabs and newlines, and
         * page_view must NOT collapse them. CSS tab-size then expands the tabs
         * at paint time (flow_text). Other blocks collapse runs of any
         * whitespace to a single space (the spec). A <pre> tag's UA default
         * of white-space:pre is honored too (a pre with no CSS still preserves
         * whitespace; otherwise the parser keeps tabs that we then collapse). */
        /* UA-defaults for <pre>: white-space:pre to preserve whitespace,
         * font-family:monospace as required by the HTML spec. Both INHERIT: a
         * `<div class=line>` inside the <pre> (editor-rendered code) keeps them,
         * unless the author's cascade already decided white-space on the way. */
        if (ext.white_space == CSS_WS_UNSET && pre_ancestor(n->parent)) {
            ext.white_space = CSS_WS_PRE;
            if (ext.font_family == CSS_FF_UNSET)
                ext.font_family = CSS_FF_MONO;
        }
        int is_pre_like = (ext.white_space == CSS_WS_PRE ||
                           ext.white_space == CSS_WS_PRE_WRAP ||
                           ext.white_space == CSS_WS_PRE_LINE);
        char *collapsed = is_pre_like ? dup_n(raw, raw_len) : collapse_ws(raw, raw_len);
        if (collapsed == NULL) { rc = PV_ERR_OOM; goto cleanup; }
        if (after_wbr(n) && collapsed[0] != '\0') {
            /* <wbr> is a ZERO WIDTH SPACE (HTML Rendering 15.3.3); it travels with the text it precedes. */
            char *z = prefix_zwsp(collapsed);
            free(collapsed);
            if (z == NULL) { rc = PV_ERR_OOM; goto cleanup; }
            collapsed = z;
        }
        if (collapsed[0] == '\0' && !br_line) { free(collapsed); continue; }
        mono_generic_size(&ext, &font_scale);

        /* R8: ::before generated content. Emit once per element: check if the
         * text node's parent element has non-empty content_str in its resolved
         * style (the ::before content). We compare directly against the block
         * (most common) and also check the parent inline element. The subtree
         * gate matters: whitespace between block children would otherwise arm
         * markers (and pending ::after) for elements whose only text is gaps --
         * a clearfix `content:"."` firing once per gap shattered float bands.
         * With real text anywhere under the parent the first text node (even a
         * leading gap) still triggers, so position is preserved; fully textless
         * subtrees belong to the entry emission, never here. */
        if (!br_line && n->parent != NULL && n->parent->type == LXB_DOM_NODE_TYPE_ELEMENT) {
            lxb_dom_element_t *pel = lxb_dom_interface_element(n->parent);
            const css_style *pcs = cached_element_style_ref(pel, sheet, &cache);
            /* A ::before / ::after with a generated BOX of its own (spec/page_view.md
             * "Cajas generadas"): decided once per element (pseudo_memo), and the
             * ::before box is emitted at the element's first text, before it. */
            int pbefore_done = 0, pafter_box = -1, pafter_hidden = 0, pafter_blk = 0;
            if (pcs->content_before_on || pcs->content_after_on) {
                for (int which = CSS_PSEUDO_BEFORE; which <= CSS_PSEUDO_AFTER; ++which) {
                    if (which == CSS_PSEUDO_BEFORE ? !pcs->content_before_on
                                                   : !pcs->content_after_on) continue;
                    const void *pk = pseudo_key(n->parent, which);
                    int verdict;
                    int fresh_pseudo = !pv_ptrmap_get(&pseudo_memo, pk, &verdict);
                    css_style pps;
                    memset(&pps, 0, sizeof pps);
                    if (fresh_pseudo) {
                        pps = cached_pseudo_style(pel, sheet, &cache, which);
                        if (pps.display == CSS_DISP_NONE) verdict = -2;
                        else if (pseudo_generates_box(&pps)) {
                            verdict = pseudo_box_reg(&box_reg, n->parent, which, &pps, bdeco,
                                                     pv_cached_font_px(&cache, n->parent));
                            /* The generated text rides the pseudo's own run (below): the
                             * host's box keeping it too painted a second copy (an absolute
                             * list marker drawn twice). */
                            if (verdict >= 0 && which == CSS_PSEUDO_BEFORE) {
                                box_reg.def[verdict].content_str[0] = '\0';
                                box_reg.def[verdict].content_before_str[0] = '\0';
                                for (size_t bi = 0; bi < box_reg.count; ++bi)
                                    if (box_reg.node[bi] == n->parent) {
                                        box_reg.def[bi].content_str[0] = '\0';
                                        box_reg.def[bi].content_before_str[0] = '\0';
                                        break;
                                    }
                            }
                        }
                        else if ((which == CSS_PSEUDO_BEFORE ? pcs->content_str[0]
                                                             : pcs->content_after_str[0]) != '\0'
                                 && pseudo_inline_box(&pps))
                            verdict = pseudo_inline_reg(&box_reg, n->parent, which, &pps, bdeco,
                                                        pv_cached_font_px(&cache, n->parent));
                        else verdict = -1;
                        pv_ptrmap_put(&pseudo_memo, pk, verdict);
                    }
                    if (which == CSS_PSEUDO_AFTER) {
                        pafter_hidden = (verdict == -2) || pv_generates_items(pcs);   /* pv_gen_leave emits an item */
                        pafter_box = verdict;
                        if (fresh_pseudo) pafter_blk = pseudo_is_block(&pps);
                        continue;
                    }
                    if (verdict == -2) { pbefore_done = 1; continue; }
                    if (verdict < 0) continue;
                    pbefore_done = 1;
                    if (!fresh_pseudo) continue;   /* emitted with the first text */
                    int pblk = pseudo_is_block(&pps), poof = pseudo_is_oof(&pps);
                    int pbrk = (pblk || pending_break || block != prev_block) && !poof;
                    pv_status pst = pv_append(v, PV_TEXT, heading, pbrk, pcs->content_str, NULL);
                    if (pst != PV_OK) { free(collapsed); rc = pst; goto cleanup; }
                    pv_set_node_id(v, pv_node_map_id(&node_map, n->parent));
                    pv_set_oof(v, poof || subtree_is_oof(n->parent, sheet, &cache));
                    {
                        int gc, gb, gi;
                        pseudo_text_style(&pps, pv_inherited_color(n->parent, sheet, &cache),
                                          bold, italic, &gc, &gb, &gi);
                        pv_set_color(v, gc);
                        pv_set_emphasis(v, gb, gi);
                    }
                    pv_set_indent(v, list_depth);
                    pv_set_text_style(v, align, font_scale, font_abs, line_scale,
                                      text_decoration);
                    annotate_flow_run(v, &reg, &items, &cont, &box);
                    {
                        pv_text_ext pext = ext;
                        pseudo_text_ext(&pext, &pps);
                        pv_set_text_ext(v, &pext);
                    }
                    pv_set_block_id(v, verdict);
                    if (!poof) {
                        /* A block-level generated box ends its line: the element's
                         * own text starts below it. An inline one shares it. */
                        pending_break = pblk;
                        prev_block = block;
                    }
                }
            }
            /* Cheap content check first: the subtree walk below is linear, so it
             * only runs for elements that actually carry generated content. */
            if (((pcs->content_str[0] != '\0' && !pbefore_done)
                 || (pcs->content_after_str[0] != '\0' && !pafter_hidden)
                 || pafter_box >= 0)
                && subtree_has_own_text(n->parent, base, sheet, &cache,
                                        js_enabled, reader, 0)) {
            if (pcs->content_str[0] != '\0' && !pbefore_done) {
                int fresh = 1;
                for (size_t bi = 0; bi < box_reg.count; ++bi) {
                    if (box_reg.node[bi] == n->parent) {
                        if (box_reg.def[bi].content_str[0] == '\0') fresh = 0;
                        else box_reg.def[bi].content_str[0] = '\0';
                        break;
                    }
                }
                if (fresh) {
                    /* Once: the element's later text nodes, after an inline child, find it done. */
                    pv_ptrmap_put(&pseudo_memo, pseudo_key(n->parent, CSS_PSEUDO_BEFORE), -2);
                    char *content_dup = dup_n(pcs->content_str, strlen(pcs->content_str));
                    if (content_dup == NULL) { free(collapsed); rc = PV_ERR_OOM; goto cleanup; }
                    /* ::before content is the FIRST INLINE CONTENT of its element
                     * (CSS 2.1 12.1), not a block of its own: the marker and the text
                     * it marks share a line. So the generated run takes the block
                     * break -- it is what opens the element's first line -- and the
                     * element's own text must NOT take another, which is what
                     * `prev_block = block` below says. Emitting it as a standalone
                     * block gave every generated marker a row of its own; on
                     * Wikipedia's reference list, where each entry is prefixed by a
                     * `^` backlink marker, that doubled the height of the whole
                     * section. It must also ride the SAME box, indent, container and
                     * text style as the element's text, or the painter reconciles
                     * boxes between the two runs and flushes the line anyway --
                     * splitting them right back apart. */
                    int before_oof = subtree_is_oof(n->parent, sheet, &cache);
                    if (!before_oof) {
                        (void)oof_line_step(&oofl, 0, &pending_break, &prev_block);
                        float_line_step(&oofl, v, n, sheet, &cache, &pending_break, &prev_block);
                    }
                    int before_brk = (pending_break || block != prev_block) ? 1 : 0;
                    before_brk = before_brk && !before_oof;
                    pv_status st = pv_append(v, PV_TEXT, heading, before_brk,
                                             content_dup, NULL);
                    free(content_dup);
                    if (st != PV_OK) { free(collapsed); rc = st; goto cleanup; }
                    pv_set_node_id(v, pv_node_map_id(&node_map, n->parent));
                    pv_set_oof(v, before_oof);
                    pv_text_ext gext;
                    {
                        css_style gps = cached_pseudo_style(pel, sheet, &cache,
                                                            CSS_PSEUDO_BEFORE);
                        int gc, gb, gi;
                        pseudo_text_style(&gps, pv_inherited_color(n->parent, sheet, &cache),
                                          bold, italic, &gc, &gb, &gi);
                        pv_set_color(v, gc);
                        pv_set_emphasis(v, gb, gi);
                        gext = ext;
                        pseudo_text_ext(&gext, &gps);
                    }
                    /* The element's box paints its own background; a run only carries the
                     * one its text would (bg), like the element's own text. */
                    pv_set_bgcolor(v, bg);
                    if (bg >= 0) v->runs[v->count - 1].bg_inline =
                                     bg_from_inline(n->parent, block, sheet, &cache);
                    pv_set_indent(v, list_depth);
                    pv_set_text_style(v, align, font_scale, font_abs, line_scale,
                                      text_decoration);
                    annotate_flow_run(v, &reg, &items, &cont, &box);
                    pv_set_text_ext(v, &gext);
                    pv_set_block_id(v, bdeco);
                    pending_break = 0;
                    prev_block = block;
                }
            }
                int after_seen = 0;
                if (after_p.el == NULL && !pafter_hidden
                    && (pcs->content_after_str[0] != '\0' || pafter_box >= 0)
                    && !pv_ptrmap_get(&after_emitted, n->parent, &after_seen)) {
                    after_p.text = dup_n(pcs->content_after_str,
                                         strlen(pcs->content_after_str));
                    if (after_p.text == NULL) { free(collapsed); rc = PV_ERR_OOM; goto cleanup; }
                    pv_ptrmap_put(&after_emitted, n->parent, 1);
                    after_p.el = n->parent;
                    after_p.heading = heading;
                    after_p.box = pafter_box;
                    after_p.brk = pafter_blk;
                    after_p.bg = bg;
                    after_p.bg_inline = (bg >= 0) ? bg_from_inline(n->parent, block, sheet, &cache) : 0;
                    after_p.bdeco = bdeco;
                    after_p.indent = list_depth;
                    after_p.align = align;
                    after_p.font_scale = font_scale;
                    after_p.font_abs = font_abs;
                    after_p.line_scale = line_scale;
                    after_p.text_decoration = text_decoration;
                    {
                        css_style gps = cached_pseudo_style(pel, sheet, &cache,
                                                            CSS_PSEUDO_AFTER);
                        pseudo_text_style(&gps, pv_inherited_color(n->parent, sheet, &cache),
                                          bold, italic, &after_p.color, &after_p.bold,
                                          &after_p.italic);
                        after_p.ext = ext;
                        pseudo_text_ext(&after_p.ext, &gps);
                    }
                    after_p.cont = cont;
                    after_p.boxinfo = box;
                }
            }
            }

        /* An out-of-flow text run never breaks the line (spec/page_view.md):
         * it is removed from flow (CSS 2.1 9.7), so neither a block change nor
         * a pending break may flush the band through it. Subtree-wide: the run
         * may sit deep inside an undecorated abspos wrapper, where no box
         * marks the out-of-flow region. A block AFTER another run of the region does break:
         * the region is laid out on its own, and two <p> of a dialog shared one line. */
        int own_oof = subtree_is_oof(n->parent, sheet, &cache);
        /* Whether the run STARTS a block, oof or not: the out-of-flow subtree is laid
         * out on its own, and there blank text that opens a block is no box either. */
        int opens_oof = oof_line_step(&oofl, own_oof, &pending_break, &prev_block);
        float_line_step(&oofl, v, n, sheet, &cache, &pending_break, &prev_block);
        int starts_block = pending_break || (block != prev_block);
        int brk = starts_block && !opens_oof;
        int br_cont = brk && pending_break && br_pending
                      && block == br_block && block == prev_block;
        pending_break = 0;
        prev_block = block;

        /* <pre> elements split each source newline into its own run with a
         * block_break, so ASCII art and code blocks render line-by-line.
         * The UA white-space:pre preserves the raw \n chars; here they become
         * structural breaks instead of flowing as one long nowrap line. */
        int is_pre_tag = !br_line && is_pre_like && block != NULL;
        if (is_pre_tag) {
            char *start = collapsed;
            int first = 1;
            while (*start != '\0') {
                char *nl = strchr(start, '\n');
                size_t len = nl ? (size_t)(nl - start) : strlen(start);
                if (len > 0 && start[len - 1] == '\r') --len;

                char *href_dup2 = NULL;
                if (href != NULL) {
                    href_dup2 = dup_n(href, href_len);
                    if (href_dup2 == NULL) { free(collapsed); rc = PV_ERR_OOM; goto cleanup; }
                }
                char *line = dup_n(start, len);
                if (line == NULL) { free(href_dup2); free(collapsed); rc = PV_ERR_OOM; goto cleanup; }

                int line_brk = first ? brk : (brk || !own_oof);
                /* A source newline is a forced break inside the <pre>, not a new block:
                 * only the first line opens it (and collapses its margins). A first
                 * line that follows a newline ending the previous text node of the
                 * same <pre> continues it the same way (br_cont). */
                int line_cont = (!first && line_brk) || (first && br_cont);
                first = 0;
                pv_status st = pv_append(v, href_dup2 != NULL ? PV_LINK : PV_TEXT,
                                         heading, line_brk, line, href_dup2);
                free(line);
                free(href_dup2);
                if (st != PV_OK) { free(collapsed); rc = st; goto cleanup; }

                pv_set_emphasis(v, bold, italic);
                pv_set_indent(v, list_depth);
                pv_set_color(v, fg);
                pv_set_bgcolor(v, bg);
                if (bg >= 0) v->runs[v->count - 1].bg_inline =
                                 bg_from_inline(n->parent, block, sheet, &cache);
                pv_set_text_style(v, align, font_scale, font_abs, line_scale, text_decoration);
                pv_set_container(v, cont.id, cont.display, cont.gap, cont.justify, cont.cols,
                                 cont.wrap, cont.row_gap, cont.align_items);
                pv_set_grid(v, cont.col_w, PV_GRID_TRACKS, cont.col_span);
                pv_set_grid_rows(v, cont.grid_rows);
                pv_set_grid_area(v, cont.grid_row_start, cont.grid_col_start);
                pv_set_cont_box(v, cont.box_id);
                pv_set_flex(v, cont.grow, cont.shrink, cont.basis, cont.order, cont.direction,
                           cont.align_self);
                pv_set_flex_mauto(v, cont.mauto);
                pv_set_justify_self(v, cont.justify_self);
                pv_set_cont_item(v, item_ordinal(&items, cont.id, cont.item));
                link_cont_chain(&reg, &items, &cont);
                pv_set_float(v, cont.float_side, cont.float_id, cont.float_clear,
                         cont.float_ml, cont.float_ml_pct,
                         cont.float_mr, cont.float_mr_pct,
                         cont.float_oid, cont.float_oside,
                         cont.float_oml, cont.float_oml_pct,
                         cont.float_omr, cont.float_omr_pct);
                pv_set_float_w(v, cont.float_w, cont.float_w_pct, cont.float_box, cont.float_ow, cont.float_ow_pct, cont.float_obox);
                pv_set_box(v, box.l, box.r, box.w, box.center, box.mt, box.mb);
                pv_set_ua_tag(v, box.ua);
                pv_set_box_pct(v, box.w_pct, box.l_pct, box.r_pct,
                               box.mt_pct, box.mb_pct);
                pv_set_box_maxw(v, box.mw, box.mw_pct);
                pv_set_block_node(v, box.block_node);
                pv_set_text_ext(v, &ext);
                pv_set_strut(v, n, sheet, &cache);
                pv_set_block_id(v, bdeco);
                pv_set_node_id(v, pv_node_map_id(&node_map, n->parent));
                pv_set_oof(v, own_oof);
                /* A blank source line is an empty line box one strut high (9.4.2); the
                 * empty tail after the last newline is not a line. */
                if (line_cont || len == 0)
                    pv_set_br_line(v, (line_cont ? PV_BR_CONT : 0) |
                                      ((len == 0 && nl != NULL) ? PV_BR_EMPTY : 0));

                if (nl == NULL) break;
                start = nl + 1;
            }
            /* A newline that ENDS the node is still a forced break: the next run of
             * this <pre> (an inline element right after it) starts a new line,
             * exactly like content after a <br>. */
            size_t clen = strlen(collapsed);
            if (clen > 0 && collapsed[clen - 1] == '\n') {
                pending_break = 1; br_pending = 1;
                br_block = block;
            }
            last_was_gap = 0;
            free(collapsed);
            continue;
        }

        /* Prepend the list marker ("* "/"N. ") to the first text run of each <li>,
         * once per item. The marker is plain ASCII text, so it inherits the run's
         * style and needs no special painting; the GUI indents the whole item by
         * list_depth. A run that is only whitespace (e.g. between a nested </ul> and
         * its </li>) carries no content, so it never claims the marker. */
        int has_content = br_line;
        for (const char *c = collapsed; *c != '\0'; ++c) {
            if (*c != ' ') { has_content = 1; break; }
        }
        /* Preserved spaces are not collapsible (CSS Text 3 4.1.1): under pre/pre-wrap
         * a line that opens with indentation keeps it. */
        int ws_kept = (ext.white_space == CSS_WS_PRE || ext.white_space == CSS_WS_PRE_WRAP);
        /* Whitespace-only text inside a heading is source formatting, never content:
         * a heading's visual identity comes from its child elements (links, spans).
         * Emitting an empty heading block for a \n between <h2> and <a> creates
         * a gap equal to the heading's font size + margins that has no text in it,
         * and on article-heavy sites that means dozens of blank lines. */
        if (heading != 0 && !has_content && brk) {
            pending_break = 1;
            free(collapsed);
            continue;
        }
        /* CSS 2.1 §17.2.1: whitespace directly inside table structure (between two
         * cells or two rows -- its parent is <table>/<tbody>/<tr>/...) generates no
         * box. HTML routinely puts a newline between </td> and <td>; emitting it as a
         * run splits the table's synthesised grid container item sequence, so the
         * layout engine (contiguous item gather) drops every cell onto its own row and
         * a 2-column data table collapses to a 1-column vertical list. Non-whitespace
         * text there is rare (foster-parented by real browsers) and left untouched. */
        if (!has_content && parent_is_table_internal(n, &flowreg)) {
            free(collapsed);
            continue;
        }
        /* CSS anonymous-box rules for whitespace-only text: (a) one that would START
         * a block generates no box at all — each source newline between <div>s used
         * to paint an empty line (Wikipedia: 412 such runs = ~11000px of blank page);
         * the break stays pending so the block's first real content still opens it.
         * (b) One directly inside a flex/grid container creates no anonymous item
         * even mid-block (source newlines between items must not become columns).
         * A mid-block separator space between two inlines is content and IS emitted;
         * the flowed-table inter-cell separator is appended elsewhere (no break). */
        if (!has_content) {
            int direct_in_cont = cont.id >= 0 && (size_t)cont.id < reg.count &&
                                  n->parent == reg.node[cont.id];
            if (direct_in_cont || ((brk || (own_oof && starts_block)) && !ws_kept)) {
                if (brk) pending_break = 1;
                free(collapsed);
                continue;
            }
        }
        char *marked = NULL;
        int marker_len = 0;
        if (li != NULL && li != prev_li && has_content && ext.list_style != CSS_LS_NONE
            && li_is_list_item(li, sheet, &cache)) {
            char mk[32];
            list_marker(ordered, li, ext.list_style, mk, sizeof mk);
            size_t ml = strlen(mk), cl = strlen(collapsed);
            if (ml == (size_t)-1 || cl == (size_t)-1) { free(collapsed); rc = PV_ERR_OOM; goto cleanup; }
            marked = (char *)malloc(ml + cl + 1);
            if (marked == NULL) { free(collapsed); rc = PV_ERR_OOM; goto cleanup; }
            if (ext.list_style_pos != CSS_LP_INSIDE) marker_len = (int)ml;
            memcpy(marked, mk, ml);
            memcpy(marked + ml, collapsed, cl + 1);
        }
        if (has_content) prev_li = li;
        const char *text_for_run = (marked != NULL) ? marked : collapsed;

        char *href_dup = NULL;
        if (href != NULL) {
            href_dup = dup_n(href, href_len);
            if (href_dup == NULL) { free(collapsed); free(marked); rc = PV_ERR_OOM; goto cleanup; }
        }

        pv_status st = pv_append(v, href_dup != NULL ? PV_LINK : PV_TEXT,
                                 heading, brk, text_for_run, href_dup);
        free(collapsed);
        free(marked);
        free(href_dup);
        if (st != PV_OK) { rc = st; goto cleanup; }
        last_was_gap = 0;
        /* No block break is suppressed inside a float: float_id names ONE floated
         * element, so the blocks inside it (paragraphs, a quote, a trailing <br>
         * line) keep breaking exactly as in flow -- dropping them folded every
         * paragraph of a floated column into one line. Sibling floats are kept
         * side by side by the band layout, not by erasing breaks. */
        pv_set_emphasis(v, bold, italic);
        pv_set_indent(v, list_depth);
        v->runs[v->count - 1].marker_len = marker_len;
        if (marker_len > 0) v->runs[v->count - 1].marker_rgb = pv_inherited_color(li, sheet, &cache);
        pv_set_color(v, fg);
        pv_set_bgcolor(v, bg);
        if (bg >= 0) v->runs[v->count - 1].bg_inline =
                         bg_from_inline(n->parent, block, sheet, &cache);
        pv_set_text_style(v, align, font_scale, font_abs, line_scale, text_decoration);
        annotate_flow_run(v, &reg, &items, &cont, &box);
                pv_set_text_ext(v, &ext);
                pv_set_strut(v, n, sheet, &cache);
                pv_set_block_id(v, bdeco);
                pv_set_node_id(v, pv_node_map_id(&node_map, n->parent));
                pv_set_oof(v, own_oof);
                pv_set_br_line(v, (br_line ? PV_BR_EMPTY : 0) | (br_cont ? PV_BR_CONT : 0));
                br_pending = 0;
                if (br_line) { pending_break = 1; br_pending = 1; br_block = block; }
            }

    /* Box engine (Step D): publish the box tree. box_reg holds one def per
     * box-carrying block in document order (id == index) with parent links resolved
     * during the ancestor walks; copy them into the view in id order. */
    /* A mask covers its element's whole SUBTREE (CSS Masking 1 3): every box below a masked
     * box that declares none of its own inherits it, remembering which box owns the geometry. */
    for (size_t bi = 0; bi < box_reg.count; ++bi) {
        if (box_reg.def[bi].mask_n > 0) continue;
        int up = box_reg.def[bi].parent_id;
        for (int guard = 0; up >= 0 && (size_t)up < box_reg.count && guard < 64; ++guard) {
            const pv_box_def *ad = &box_reg.def[up];
            if (ad->mask_n > 0 && ad->mask_ref1 == 0) {
                box_reg.def[bi].mask_n = ad->mask_n;
                box_reg.def[bi].mask_comp = ad->mask_comp;
                box_reg.def[bi].mask_clip = ad->mask_clip;
                for (int mk = 0; mk < 6; ++mk) box_reg.def[bi].mask_w[mk] = ad->mask_w[mk];
                memcpy(box_reg.def[bi].mask_url, ad->mask_url, PV_BG_URL_MAX);
                for (int mk = 0; mk < PV_MASK_GEO_N; ++mk) box_reg.def[bi].mask_geo[mk] = ad->mask_geo[mk];
                box_reg.def[bi].mask_ref1 = up + 1;
                break;
            }
            up = ad->parent_id;
        }
    }
    for (size_t bi = 0; bi < box_reg.count; ++bi) {
        box_reg.def[bi].node_id = pv_node_map_id(&node_map, box_reg.node[bi]);
        if (box_reg.def[bi].motion_key == -1) box_reg.def[bi].motion_key = (int)box_reg.def[bi].node_id;
        pv_status st = pv_add_box_def(v, &box_reg.def[bi]);
        if (st != PV_OK) { rc = st; goto cleanup; }
        pv_keep_data(v, &refs, &box_reg.def[bi]);
    }

    pv_link_table(v, base, &box_reg, &node_map);
    pv_motion_elements(v, &cache, &node_map, sheet);

    /* Container table (2026-07-31): one def per flex/grid container in document
     * order (id == index == a run's cont_id), with parent_id/parent_item resolved
     * during the ancestor walks. This is what lets the presentation layer lay a
     * nested container out as one item of its parent. */
    for (size_t ci = 0; ci < reg.count; ++ci) {
        if (reg.def[ci].is_table != 0 && reg.def[ci].box_id < 0) {
            int up = -1;
            for (const lxb_dom_node_t *a = reg.node[ci]; a != NULL && up < 0; a = a->parent) up = box_reg_find(&box_reg, a);
            reg.def[ci].outer_box = up < 0 ? 1 : up + 2;
        }
        pv_status st = pv_add_cont_def(v, &reg.def[ci]);
        if (st != PV_OK) { rc = st; goto cleanup; }
    }

    /* Per-atom word space of MIXED anonymous rows (spec/page_view.md "El espacio entre
     * atomos"): the first run of each recorded item, when its own container is an
     * anonymous row whose gap stayed 0. spaced[] is in emission order, so one forward
     * sweep pairs it with the runs. */
    for (size_t sp = 0, ri = 0; sp < items.nspaced; ++sp) {
        int cid = items.spaced[sp][0], ord = items.spaced[sp][1];
        if (cid < 0 || (size_t)cid >= reg.count || !reg.def[cid].anon_row ||
            reg.def[cid].gap != 0)
            continue;
        size_t k = ri;
        while (k < v->count && !(v->runs[k].cont_id == cid && v->runs[k].cont_item == ord)) ++k;
        if (k == v->count) continue;      /* the item emitted no run of its own level */
        v->runs[k].br_line |= PV_BR_ATOM_SPACE;
        ri = k;
    }

    if (after_p.el != NULL && after_p.text != NULL) {
        rc = pv_gen_leave(&gen, NULL, after_p.el);
        if (rc != PV_OK) goto cleanup;
        pv_status st = after_pending_emit(v, &reg, &items, &after_p,
                                          pv_node_map_id(&node_map, after_p.el), NULL);
        if (st != PV_OK) { rc = st; goto cleanup; }
    }
    rc = pv_gen_leave(&gen, NULL, NULL);
    if (rc != PV_OK) goto cleanup;
    pv_clear_gap_leave(&clear_gap, v, NULL);
    float_line_flag(&oofl, v);

    if (forms.count > 0 && append_hidden_controls(v, base, sheet, &cache, &forms, &node_map, js_enabled) != 0) {
        rc = PV_ERR_OOM;
        goto cleanup;
    }

    if (pv_clear_pass(v, &node_map) != 0) { rc = PV_ERR_OOM; goto cleanup; }
    pv_settle_weights(v);
    *out = v;
    forms_free(&forms);
    shc_release(sheet_ref);
    dr_clear(&refs);
    pv_node_map_free(&node_map);
    pv_style_cache_free(&cache);
    pv_ptrmap_free(&pseudo_memo);
    pv_ptrmap_free(&after_emitted);
    pv_ptrmap_free(&cell_pos);
    box_reg_free(&box_reg);
    cont_reg_free(&reg);
    cont_reg_free(&float_reg);
    free(items.node); free(items.ord); free(items.spaced);
    free(gen.host);
    return PV_OK;

cleanup:
    free(after_p.text);
    forms_free(&forms);
    shc_release(sheet_ref);
    dr_clear(&refs);
    pv_node_map_free(&node_map);
    pv_style_cache_free(&cache);
    pv_ptrmap_free(&pseudo_memo);
    pv_ptrmap_free(&after_emitted);
    pv_ptrmap_free(&cell_pos);
    box_reg_free(&box_reg);
    cont_reg_free(&reg);
    cont_reg_free(&float_reg);
    free(items.node); free(items.ord); free(items.spaced);
    free(gen.host);
    pv_free(v);
    return rc;
}
