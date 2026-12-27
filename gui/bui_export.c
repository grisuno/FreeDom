/*
 * bui_export — exports and offscreen renders: PDF, full-page PNG, iframe snapshots and the
 * headless PNG/PDF entry points (include/ui.h).
 */

#define _GNU_SOURCE

#include "bui_shared.h"

static int ensure_image_slots(browser_window *w);
static void ensure_bg_slots(browser_window *w);


/* Saves the current page as a vector PDF (selectable text, infinite zoom): Cairo
 * re-draws the SAME render_doc display list onto a cairo_pdf_surface_t instead of
 * the screen. Pure helpers (pdf_export) choose a safe output path from the hostile
 * page title and paginate the rows; this orchestrator only does the Cairo I/O. The
 * page is laid out in a clean light theme so the print is dark-on-white. */
/* Writes the window's current laid-out document to a vector PDF at `path`,
 * paginated to US Letter. Returns the page count (0 when the document lays out to
 * nothing), or -1 on a Cairo error. The page is laid out and coloured in a forced
 * light theme so the print is dark-on-white; the live theme is restored before
 * return. No window/Wayland state is touched -- only w->doc and w->theme are read,
 * through the same layout_doc / paint_content_row the screen uses -- so the GUI
 * "Save as PDF" and the headless --download-pdf path render identically. */
static long write_doc_pdf(browser_window *w, const char *path) {
    cairo_surface_t *surf = cairo_pdf_surface_create(path, PDF_PAGE_W, PDF_PAGE_H);
    if (cairo_surface_status(surf) != CAIRO_STATUS_SUCCESS) {
        cairo_surface_destroy(surf);
        return -1;
    }
    cairo_t *cr = cairo_create(surf);

    ui_theme saved = w->theme;
    w->theme = ui_theme_for(UI_THEME_LIGHT);
    const ui_theme *th = &w->theme;

    double content_w = PDF_PAGE_W - 2.0 * PDF_MARGIN;
    double page_content_h = PDF_PAGE_H - 2.0 * PDF_MARGIN;

    rc_layout L;
    layout_doc(cr, w, content_w, &L);
    position_doc(cr, w, content_w, 30000.0, &L);

    size_t pages = 0;
    double *tops = NULL, *heights = NULL, *yof = NULL;
    int *pageof = NULL;
    if (L.nrow > 0) {
        tops    = (double *)calloc(L.nrow, sizeof *tops);
        heights = (double *)calloc(L.nrow, sizeof *heights);
        yof     = (double *)calloc(L.nrow, sizeof *yof);
        pageof  = (int *)calloc(L.nrow, sizeof *pageof);
    }
    if (L.nrow > 0 && tops != NULL && heights != NULL && yof != NULL && pageof != NULL) {
        for (size_t i = 0; i < L.nrow; ++i) {
            tops[i] = L.rows[i].top;
            heights[i] = L.rows[i].height;
        }
        pages = pe_paginate(tops, heights, L.nrow, page_content_h, pageof, yof);
        for (size_t p = 0; p < pages; ++p) {
            cairo_set_source_rgb(cr, 1.0, 1.0, 1.0); /* white page */
            cairo_paint(cr);

            /* Stage 2, negative z-index PAINTS FIRST: behind in-flow content
             * (CSS 2.1 Appendix E layer NEG_Z precedes in-flow layers). The
             * compositor (cx_sort) groups L.positioned by layer, so z<0 is a
             * contiguous prefix. Reuses paint_positioned_one's per-page clip
             * stack so overflow:hidden ancestors are reconciled per page. */
            {
                paint_canvas_background(cr, &L);
                int neg_ov_stack[OV_MAX_DEPTH] = {0};
                int neg_ov_depth = 0;
                for (size_t i = 0, behind = behind_count(w, &L); i < behind; ++i) {
                    paint_positioned_one(cr, w, th, &L.positioned[i], PDF_MARGIN, PDF_MARGIN,
                                         -1e9, 2e9, PDF_PAGE_W,
                                         neg_ov_stack, &neg_ov_depth, &L);
                }
                while (neg_ov_depth > 0) { cairo_restore(cr); neg_ov_depth--; }
            }

            /* Box decoration (behind the rows): a box is placed on the page of
             * its first enclosed row, offset to keep its rect aligned with that row. */
            for (size_t bi = 0; bi < L.nbox; ++bi) {
                const rc_box *bx = &L.boxes[bi];
                size_t k = L.nrow;
                for (size_t i = 0; i < L.nrow; ++i) {
                    if (L.rows[i].top >= bx->top && L.rows[i].top < bx->top + bx->h) { k = i; break; }
                }
                if (k == L.nrow || (size_t)pageof[k] != p) continue;
                /* paint_box_decoration adds bx->top to oy, so oy maps the box's layout
                 * top to the same page line as its first enclosed row. */
                double box_oy = PDF_MARGIN + yof[k] - L.rows[k].top;
                flow_fade fade;
                if (!flow_group_open(cr, w, bx->block_id, -1, &fade)) continue;
                paint_box_decoration_grouped(cr, w, bx, PDF_MARGIN, box_oy);
                flow_group_close(cr, w, &fade);
            }
            /* Note: overflow:hidden clipping is NOT applied to the PDF export in v1
             * because PDF pagination uses per-page Y offsets (yof[i]) and per-box
             * first-row anchors (box_oy above), which would need per-box clip-rect
             * recalculation at each page boundary. The on-screen (paint_structured)
             * and PNG (write_doc_png) paths DO honour overflow:hidden. */
            for (int pass = ROW_PAINT_BAND; pass <= ROW_PAINT_CONTENT; ++pass)
                for (size_t i = 0; i < L.nrow; ++i) {
                    flow_fade fade;
                    if ((size_t)pageof[i] != p || !flow_row_open(cr, w, &L.rows[i],
                            row_owner_block_id(&L, &L.rows[i]), -1, PDF_MARGIN + yof[i], &fade)) continue;
                    paint_content_row_ex(cr, w, &L, &L.rows[i], PDF_MARGIN,
                                         PDF_MARGIN + yof[i], content_w, PDF_PAGE_W,
                                         pass);
                    flow_row_close(cr, w, &fade);
                }
            /* Stage 2: non-negative z-index PAINTS ABOVE in-flow content
             * (App E layers ZERO_Z/POS_Z). Reuses paint_positioned_one
             * (same helper as the on-screen/PNG paths), so overflow:hidden
             * ancestor clipping and stacking-context group compositing
             * (opacity/mix-blend) are already honoured. A fresh page starts
             * with a fresh clip stack, so per-page reconciliation is safe. */
            int pdf_pos_ov_stack[OV_MAX_DEPTH] = {0};
            int pdf_pos_ov_depth = 0;
            size_t pdf_neg = 0;
            pdf_neg = behind_count(w, &L);
            for (size_t pi = pdf_neg; pi < L.npositioned; ++pi) {
                const bt_positioned *pb = &L.positioned[pi];
                paint_positioned_one(cr, w, th, pb, PDF_MARGIN, PDF_MARGIN,
                                     -1e9, 2e9, PDF_PAGE_W,
                                     pdf_pos_ov_stack, &pdf_pos_ov_depth, &L);
            }
            while (pdf_pos_ov_depth > 0) { cairo_restore(cr); pdf_pos_ov_depth--; }
            cairo_show_page(cr);
        }
    }

    free(tops); free(heights); free(yof); free(pageof);
    rc_free(&L);
    w->theme = saved;
    cairo_destroy(cr);
    cairo_surface_destroy(surf);
    return (long)pages;
}

void export_pdf(browser_window *w) {
    if (w->doc == NULL || rd_count(w->doc) == 0) {
        browser_set_status(&w->bs, "Nothing to export to PDF.", now_ms());
        redraw(w);
        return;
    }

    /* Output directory: $XDG_DOWNLOAD_DIR, else $HOME, else the current directory. */
    const char *dir = getenv("XDG_DOWNLOAD_DIR");
    if (dir == NULL || dir[0] == '\0') dir = getenv("HOME");
    if (dir == NULL || dir[0] == '\0') dir = ".";

    /* The page title is hostile remote content; pe_build_path sanitises it into a
     * safe basename (no traversal/separators/hidden) -- fail-closed by design. */
    const char *title = (w->bs.page_title != NULL && w->bs.page_title[0] != '\0')
                        ? w->bs.page_title : PE_FALLBACK_NAME;
    char path[PE_NAME_MAX + 4096u];
    if (pe_build_path(dir, title, path, sizeof path) != PE_OK) {
        browser_set_status(&w->bs, "Could not build a safe PDF path.", now_ms());
        redraw(w);
        return;
    }

    long pages = write_doc_pdf(w, path);

    char msg[PE_NAME_MAX + 4096u + 64u];
    if (pages < 0) {
        snprintf(msg, sizeof msg, "Could not create the PDF file.");
    } else if (pages > 0) {
        snprintf(msg, sizeof msg, "Saved PDF (%ld page%s): %s",
                 pages, pages == 1 ? "" : "s", path);
    } else {
        snprintf(msg, sizeof msg, "Nothing to export to PDF.");
    }
    browser_set_status(&w->bs, msg, now_ms());
    redraw(w);
}

int ui_persisted_prefs(prefs_state *out) {
    char dir[PATH_MAX];
    profile_ctx pc;
    prefs_init(out);
    if (freedom_write_dir(dir, sizeof dir) != 0) return -1;
    profile_status st = profile_open(&pc, dir);
    if (st == PROFILE_ERR_LOCKED)
        fprintf(stderr, "freedom: the profile has a master password; using the default settings\n");
    if (st != PROFILE_OK) return -1;
    int rc = (profile_load(&pc, out) == PROFILE_OK) ? 0 : -1;
    profile_close(&pc);
    return rc;
}

void ui_persisted_sites(struct hb_set *hosts, struct hb_set *js_hosts) {
    char dir[PATH_MAX];
    profile_ctx pc;
    slt_store s;
    if (freedom_write_dir(dir, sizeof dir) != 0 || profile_has_password(dir) != 0) return;
    if (profile_open(&pc, dir) != PROFILE_OK) return;
    if (slt_open(&s, dir, &pc) == 0) {
        slt_load(&s, SLT_BLOCK, hosts, HB_LIST_BLOCK);
        slt_load(&s, SLT_ALLOW, hosts, HB_LIST_ALLOW);
        slt_load(&s, SLT_JS, js_hosts, HB_LIST_ALLOW);
        slt_close(&s);
    }
    profile_close(&pc);
}

int ui_render_viewport_w(void) { return (int)PNG_PAGE_W; }

/* Paints the in-flow boxes and rows the pass `only_root` serves (see defer_wants):
 * -1 = everything that is not deferred, else exactly one deferred subtree. Box
 * decoration first (behind the rows), then the rows, at a constant origin (no
 * pagination); row_done marks rows already painted as part of a grouped box. */
static void paint_png_inflow(const png_flow_ctx *c, int only_root) {
    cairo_t *cr = c->cr;
    browser_window *w = c->w;
    rc_layout *L = c->L;
    char *row_done = (L->nrow > 0) ? (char *)calloc(L->nrow, 1) : NULL;
    flow_fade whole;
    if (!flow_root_open(cr, w, only_root, &whole)) { free(row_done); return; }
    struct frag_pass outer_pass = w->frag_pass;
    w->frag_pass = (struct frag_pass){ L, NULL, only_root, -1 };
    int bx_stack[OV_MAX_DEPTH] = {0}, bx_depth = 0;
    for (size_t bi = 0; bi < L->nbox; ++bi) {
        if (!defer_wants(L, L->boxes[bi].block_id, only_root)) continue;
        flow_fade fade;
        ov_reconcile_box(cr, bx_stack, &bx_depth, w, L->boxes[bi].block_id, -1, L, c->margin, c->left);
        if (!flow_group_open(cr, w, L->boxes[bi].block_id, -1, &fade)) continue;
        paint_box_and_direct_rows(cr, w, L, &L->boxes[bi], c->left, c->margin,
                                  c->content_w, c->page_w, c->no_cull_top, c->no_cull_h,
                                  -1, row_done);
        flow_group_close(cr, w, &fade);
    }
    while (bx_depth > 0) { cairo_restore(cr); --bx_depth; }
    for (int pass = ROW_PAINT_BAND; pass <= ROW_PAINT_CONTENT; ++pass) {
        int ov_stack[OV_MAX_DEPTH] = {0};
        int ov_depth = 0;
        for (size_t ii = 0; ii < L->nrow + (pass == ROW_PAINT_CONTENT ? L->nmixed : 0); ++ii) {
            int shared = ii >= L->nrow;    /* another pass's line: only the fragments that are ours */
            size_t i = shared ? L->mixed[ii - L->nrow] : ii;
            if (!shared && row_done != NULL && row_done[i]) continue;
            const rc_row *r = &L->rows[i];
            int row_bid = row_owner_block_id(L, r);
            if (defer_wants(L, row_bid, only_root) == shared || (shared && !row_in_pass(w, L, r))) continue;
            /* (origin, left): the row paints at y = c->margin + top, x = c->left. */
            cairo_matrix_t around;
            if (flow_matrix(w, L, row_bid, -1, c->left, c->margin, &around) == FLOW_NOT_RENDERED) continue;
            ov_reconcile(cr, ov_stack, &ov_depth, w, row_bid, -1, L, c->margin, c->left);
            cairo_save(cr);
            cairo_transform(cr, &around);
            flow_fade fade;
            if (flow_row_open(cr, w, r, row_bid, -1, c->margin + r->top, &fade)) {
                paint_content_row_ex(cr, w, L, r, c->left,
                                     c->margin + r->top, c->content_w, c->page_w, pass);
                flow_row_close(cr, w, &fade);
            }
            cairo_restore(cr);
        }
        while (ov_depth > 0) { cairo_restore(cr); ov_depth--; }
    }
    w->frag_pass = outer_pass;
    flow_group_close(cr, w, &whole);
    free(row_done);
}

static void paint_png_deferred(void *ctx, int root) {
    paint_png_inflow((const png_flow_ctx *)ctx, root);
}

/* Writes the window's current laid-out document to a single full-height PNG at
 * `path` (the same layout/paint path as the screen and the PDF export, in a forced
 * light theme so it is dark-on-white). Returns the image height in px (0 when the
 * document lays out to nothing), or -1 on a Cairo error. No Wayland state is
 * touched -- only w->doc and w->theme are read. */
/* Lays out and paints w->doc, in a forced light theme, onto a new ARGB surface page_w wide and as
 * tall as the content (capped at max_h). The one painter behind the PNG export and the live
 * <iframe> boxes. *out_h is the surface height in px, 0 when the document lays out to nothing, -1
 * on a Cairo error (NULL is returned for both). No Wayland state is touched. */
/* Where an exported page (and a frame box) lays its content: the root insets, then the root's
 * max-width cap. One geometry for the painter and the frame hit-test (spec/frame_broker.md 6). */
void png_content_box(const browser_window *w, double page_w, double png_margin,
                            double *left, double *content_w) {
    double l = png_margin + ((w->doc != NULL) ? (double)w->doc->root_m[3] : 0.0);
    double cw = page_w - 2.0 * png_margin
              - ((w->doc != NULL) ? (double)(w->doc->root_m[1] + w->doc->root_m[3]) : 0.0);
    if (w->doc != NULL && w->doc->html_max_width > 0) {
        double cap = root_cap(w->doc);
        if (cap < cw) {
            if (w->doc->html_center) l += (cw - cap) / 2.0;
            cw = cap;
        }
    }
    *left = l;
    *content_w = cw;
}

/* Paints the laid-out document whole on cr, its content at `left` and its top at `origin`. */
void paint_doc_layout(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin,
                      double content_w, double page_w) {
    const ui_theme *th = &w->theme;
    if (w->doc != NULL && w->doc->canvas_bg >= 0 && !w->force_theme)
        set_rgb(cr, rgb_from_packed(w->doc->canvas_bg));
    else
        cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);   /* white page */
    cairo_paint(cr);

    /* Nothing is culled: a viewport no box can fall outside of. */
    const double no_cull_top = -1e9, no_cull_h = 2e9;

    /* Stage 2, negative z-index PAINTS FIRST -- see paint_structured for the App E
     * rationale; cx_sort groups L->positioned by layer, so z<0 is a prefix. */
    paint_canvas_background(cr, L);
    int neg_ov_stack[OV_MAX_DEPTH] = {0};
    int neg_ov_depth = 0;
    for (size_t i = 0, behind = behind_count(w, L); i < behind; ++i) {
        if (negz_owner_box(w, L, &L->positioned[i]) >= 0) continue;
        paint_positioned_one(cr, w, th, &L->positioned[i], left, origin,
                             no_cull_top, no_cull_h, page_w,
                             neg_ov_stack, &neg_ov_depth, L);
    }
    while (neg_ov_depth > 0) { cairo_restore(cr); neg_ov_depth--; }

    /* The normal in-flow pass, then the positioned layer: out-of-flow boxes and the
     * in-flow positioned subtrees deferred behind them, merged by (z, tree order). */
    png_flow_ctx pfc = { cr, w, L, left, origin, content_w, no_cull_top, no_cull_h, page_w };
    paint_png_inflow(&pfc, -1);
    paint_positioned_layer(cr, w, th, L, left, origin, no_cull_top, no_cull_h,
                           page_w, paint_png_deferred, &pfc);
}

/* max_h 0 = only the geometry asked for in w->paint_geom. */
static cairo_surface_t *paint_doc_surface(browser_window *w, double page_w, double png_margin,
                                          double view_h, long max_h, long *out_h) {
    *out_h = 0;
    ui_theme saved = w->theme;
    w->theme = ui_theme_for(UI_THEME_LIGHT);
    /* The page sits inside the root insets (the UA body margin on undeclared
     * sides); the author's body margin is the body box's own. html_margin_top used
     * to be taken here as a margin on all four sides, which doubled a declared
     * body margin horizontally. */
    double png_left = 0.0, content_w = 0.0;
    png_content_box(w, page_w, png_margin, &png_left, &content_w);

    /* layout_doc needs a live Cairo context to measure text (font extents), but the
     * image height is unknown until after layout. Measure on a scratch 1x1 surface
     * (image-surface font metrics are size-independent), then paint on a surface
     * sized to the result. */
    cairo_surface_t *meas = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 1, 1);
    cairo_t *mcr = cairo_create(meas);
    rc_layout L;
    double t0 = gui_prof_now_ms();
    layout_doc(mcr, w, content_w, &L);
    /* The headless viewport (a fixed box's containing block): the same height
     * window.innerHeight reports and the parity reference renders at. */
    position_doc(mcr, w, content_w, view_h, &L);
    w->layout_ms = gui_prof_now_ms() - t0;
    double content_h = L.total_h;   /* position_doc folded the overflow extent in */
    cairo_destroy(mcr);
    cairo_surface_destroy(meas);
    if (w->paint_geom != NULL) {   /* a live frame measures itself on this very layout (section 9) */
        jg_table *g = w->paint_geom;
        g->scroll_x = 0;
        g->scroll_y = 0;
        g->view_w = (int32_t)page_w;
        g->view_h = (int32_t)view_h;
        g->doc_w = (int32_t)page_w;
        g->doc_h = (int32_t)lround(content_h + 2.0 * png_margin);
        geom_from_layout(w, &L, png_left, png_margin, content_w, 0.0, g);
    }

    if (max_h <= 0 || content_h <= 0.0) { rc_free(&L); w->theme = saved; return NULL; }

    long img_h = (long)(content_h + 2.0 * png_margin + 0.5);
    if (img_h > max_h) img_h = max_h;

    cairo_surface_t *surf =
        cairo_image_surface_create(CAIRO_FORMAT_ARGB32, (int)page_w, (int)img_h);
    if (cairo_surface_status(surf) != CAIRO_STATUS_SUCCESS) {
        cairo_surface_destroy(surf); rc_free(&L); w->theme = saved; *out_h = -1; return NULL;
    }
    cairo_t *cr = cairo_create(surf);
    paint_doc_layout(cr, w, &L, png_left, png_margin, content_w, page_w);
    cairo_destroy(cr);
    rc_free(&L);
    w->theme = saved;
    *out_h = img_h;
    return surf;
}

static long write_doc_png(browser_window *w, const char *path) {
    long img_h = 0;
    cairo_surface_t *surf = paint_doc_surface(w, PNG_PAGE_W, PNG_MARGIN,
                                              (double)FC_HEADLESS_VIEW_H, PNG_MAX_H, &img_h);
    if (surf == NULL) return img_h;   /* 0 = nothing to paint, -1 = Cairo error */
    cairo_status_t st = cairo_surface_write_to_png(surf, path);
    cairo_surface_destroy(surf);
    return (st == CAIRO_STATUS_SUCCESS) ? img_h : -1;
}

/* A frame document's window: its own page, light, nothing focused. */
static void frame_window(browser_window *fw, rd_doc *doc, jg_table *geom) {
    memset(fw, 0, sizeof *fw);
    fw->theme = ui_theme_for(UI_THEME_LIGHT);
    fw->doc = doc;
    fw->focused_input = -1;
    fw->paint_geom = geom;
}

void frame_window_in(browser_window *fw, const browser_window *outer, rd_doc *doc, const char *name) {
    frame_window(fw, doc, NULL);
    const char *url = fh_name_url(name);
    fw->cur_top = strdup(url);
    if (url == name || (size_t)(url - name) > sizeof fw->frame_path) return;
    memcpy(fw->frame_path, name, (size_t)(url - name) - 1);
    fw->live.frames = outer->live.frames;
}

int frame_doc_geometry(rd_doc *doc, int bw, int bh, jg_table *out) {
    browser_window fw;
    long h = 0;
    frame_window(&fw, doc, out);
    (void)paint_doc_surface(&fw, (double)bw, 0.0, (double)bh, 0, &h);
    return out->view_w > 0 ? 0 : -1;
}

/* Brings the frames' next tick forward to due (0 = no need). */
static void frames_soon(browser_window *w, uint64_t due) {
    if (due != 0 && (w->live.frames_due_ms == 0 || w->live.frames_due_ms > due)) w->live.frames_due_ms = due;
}

/* Renders a frame's document at its box size: a white canvas bw x bh with the page laid out at
 * that width from the top-left, clipped to the box (what an <iframe> with no scrolling shows). */
static cairo_surface_t *render_frame_surface(browser_window *w, const pv_view *view, tab *ft, const char *name,
                                             int bw, int bh, tab_fetch_fn img_fetch, void *fetch_ctx,
                                             jg_table *geom) {
    cairo_surface_t *out = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, bw, bh);
    if (cairo_surface_status(out) != CAIRO_STATUS_SUCCESS) {
        cairo_surface_destroy(out);
        return NULL;
    }
    cairo_t *cr = cairo_create(out);
    cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);
    cairo_paint(cr);

    rdp_caps caps = rdp_caps_safe();
    caps.images = true;
    caps.css = true;
    rd_doc *doc = NULL;
    if (rd_build(view, caps, fh_name_url(name), &doc) == RD_OK && rd_count(doc) > 0) {
        if (doc->canvas_bg >= 0) {     /* the root's background covers the canvas, past a short page */
            set_rgb(cr, rgb_from_packed(doc->canvas_bg));
            cairo_paint(cr);
        }
        browser_window fw;
        frame_window_in(&fw, w, doc, name);
        fw.paint_geom = geom;
        fw.img_memo = fw.live.frame_imgs = w->live.frame_imgs;
        fw.painter = (w->display != NULL) ? w : w->painter;
        fw.live.mse = (msp_hub *)fh_frame_engine(w->live.frames, name);   /* borrowed: its MediaSources' pictures */
        fw.frame_fetch = img_fetch;
        fw.frame_fetch_ctx = fetch_ctx;
        /* Its pictures are asked by the frame's document, not by the page around it. */
        fw.cur_rpolicy = tab_referrer_policy(ft);
        rqm_ask outer = rqm_set_ask((rqm_ask){ .dest = RQM_IMAGE, .initiator = fw.cur_top, .rpolicy = fw.cur_rpolicy, .csp = tab_csp(ft), .opaque = tab_is_opaque(ft), .apart = tab_is_apart(ft) });
        if (ft != NULL && img_fetch != NULL) {
            load_images(&fw, ft, img_fetch, fetch_ctx, 0);
            load_bg_images(&fw, ft, img_fetch, fetch_ctx, 0);   /* a frame's CSS backgrounds too */
        }
        long h = 0;
        cairo_surface_t *page = paint_doc_surface(&fw, (double)bw, 0.0, (double)bh, bh, &h);
        (void)rqm_set_ask(outer);
        if (page != NULL) {
            cairo_set_source_surface(cr, page, 0.0, 0.0);
            cairo_paint(cr);
            cairo_surface_destroy(page);
        }
        free_images(&fw);
        free_bg_images(&fw);
        free(fw.cur_top);
        frames_soon(w, fw.live.frames_due_ms);   /* a frame inside it was measured */
    }
    rd_free(doc);
    cairo_destroy(cr);
    return out;
}

/* The live frame document a freedom-frame: block names (NULL when none is loaded): its src
 * resolves against the top document like any subresource. */
const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft,
                                      char abs[URL_MAX_LEN + 1]) {
    return frame_href_abs(w, href, abs) ? fh_frame_view(w->live.frames, abs, ft) : NULL;
}

int frame_href_token(const char *href) {
    if (!is_frame_href(href)) return 0;
    const char *raw = href + sizeof PV_FRAME_SCHEME - 1;
    size_t n = strspn(raw, "0123456789");
    return n > 0 && n < 10 && raw[n] == ':' ? atoi(raw) : 0;
}

int frame_href_abs(const browser_window *w, const char *href, char abs[URL_MAX_LEN + 1]) {
    if (w->live.frames == NULL || w->cur_top == NULL || !is_frame_href(href)) return 0;
    const char *raw = href + sizeof PV_FRAME_SCHEME - 1;
    int token = frame_href_token(href);
    size_t at = 0;
    if (token > 0) {
        int n = snprintf(abs, URL_MAX_LEN + 1, "%s%s%d:", w->frame_path, w->frame_path[0] != '\0' ? "." : "", token);
        if (n < 0 || (size_t)n > URL_MAX_LEN) return 0;
        at = (size_t)n;
        raw = strchr(raw, ':') + 1;
    }
    if (url_resolve_https(w->cur_top, raw, abs + at, URL_MAX_LEN + 1 - at) != URL_OK) {
        /* A local (file://) page has no https base to resolve against: an absolute https src is
         * its own resolution, anything else cannot name a frame. */
        size_t rl = strlen(raw);
        if (strncmp(raw, "https://", 8) != 0 || rl > URL_MAX_LEN - at) return 0;
        memcpy(abs + at, raw, rl + 1);
    }
    return 1;
}

/* The viewport of the live frame in block b: the box it was last painted in, or the size it
 * declares before that. One answer for the picture, the frame's JS and the pointer. */
void frame_view_size(const browser_window *w, const rd_block *b, int *bw, int *bh) {
    const ui_image *slot = find_image(w, b->href);
    int known = slot != NULL && slot->box_w > 0 && slot->box_h > 0;
    *bw = known ? slot->box_w : b->video_w > 0 ? b->video_w : PV_FRAME_DEF_W;
    *bh = known ? slot->box_h : b->video_h > 0 ? b->video_h : PV_FRAME_DEF_H;
    if (*bw > FRAME_BOX_MAX) *bw = FRAME_BOX_MAX;
    if (*bh > FRAME_BOX_MAX) *bh = FRAME_BOX_MAX;
}

/* Blits a live frame over its box dw x dh; a box of another size than its picture asks for a new
 * one at that size on the next loop pass. */
void blit_frame_box(cairo_t *cr, browser_window *w, const rd_block *b, const ui_image *im, double dw, double dh) {
    int sw = cairo_image_surface_get_width(im->surface), sh = cairo_image_surface_get_height(im->surface);
    int bw = (int)lround(fmin(dw, FRAME_BOX_MAX)), bh = (int)lround(fmin(dh, FRAME_BOX_MAX));
    if (w->live.frames != NULL && bw > 0 && bh > 0 && (bw != im->box_w || bh != im->box_h)) {
        ui_image *slot = (ui_image *)im;
        slot->box_w = bw;
        slot->box_h = bh;
        if (w->frame_path[0] != '\0') {   /* nobody paints this window twice: its picture is drawn now */
            fill_frame_slot(w, b, slot, w->frame_fetch, w->frame_fetch_ctx);
            sw = cairo_image_surface_get_width(im->surface);
            sh = cairo_image_surface_get_height(im->surface);
        } else if (bw != sw || bh != sh) {
            w->live.frames_gen = ~fh_generation(w->live.frames);
            w->live.frames_due_ms = now_ms() + 1;
        }
    }
    cairo_scale(cr, dw / (double)sw, dh / (double)sh);
    cairo_set_source_surface(cr, im->surface, 0.0, 0.0);
    cairo_paint(cr);
}

void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot,
                            tab_fetch_fn img_fetch, void *fetch_ctx) {
    tab *ft = NULL;
    char abs[URL_MAX_LEN + 1];
    const pv_view *v = live_frame_view(w, b->href, &ft, abs);
    if (v == NULL) return;
    int bw = 0, bh = 0;
    frame_view_size(w, b, &bw, &bh);
    cairo_surface_t *surf = NULL;
    if (w->frame_path[0] != '\0' && slot->box_w <= 0) {   /* inside a frame: blit_frame_box knows the box */
        surf = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 1, 1);
    } else {
        jg_table g;
        jg_init(&g);
        if (w->live.frames != NULL && w->live.frame_imgs == NULL && w->frame_path[0] == '\0')
            w->live.frame_imgs = imc_new(FC_FRAME_IMG_MEMO_ENTRIES, FC_FRAME_IMG_MEMO_BYTES, memo_surface_free);
        surf = render_frame_surface(w, v, ft, abs, bw, bh, img_fetch, fetch_ctx, &g);
        /* The frame's JS measures itself on the layout just painted (spec/frame_broker.md 9): a new
         * table is delivered on the frames' next tick, which is brought forward. */
        if (fh_set_geometry(w->live.frames, abs, &g) == 1) frames_soon(w, now_ms() + 16);
        jg_free(&g);
    }
    if (surf == NULL) return;
    if (slot->surface != NULL) cairo_surface_destroy(slot->surface);
    slot->surface = surf;
    slot->nat_w = b->video_w > 0 ? b->video_w : PV_FRAME_DEF_W;
    slot->nat_h = b->video_h > 0 ? b->video_h : PV_FRAME_DEF_H;
}
void refresh_canvas_slots(browser_window *w) {
    if (w->doc == NULL) return;
    (void)ensure_image_slots(w);
    ensure_bg_slots(w);
    size_t n = rd_count(w->doc);
    for (size_t i = 0; i < n; ++i) {
        const rd_block *b = rd_at(w->doc, i);
        if (b->kind != RD_IMAGE || !is_canvas_href(b->href)) continue;
        ui_image *slot = (ui_image *)find_image(w, b->href);
        if (slot != NULL) fill_canvas_slot(w->doc, b, slot);
    }
}

/* Repaints every live-frame box from the frames' current documents; called when the frame host's
 * generation moved (a frame loaded, ran a timer, or closed). */
/* The document changed after the load that sized w->images: a script inserted an image, or a live
 * frame was marked by its scan. One slot per block that has none; an image is fetched when its row
 * nears the viewport, like any lazy one. */
static int ensure_image_slots(browser_window *w) {
    size_t n = rd_count(w->doc), need = 0;
    for (size_t i = 0; i < n; ++i) {
        const rd_block *b = rd_at(w->doc, i);
        if (b->kind == RD_IMAGE && b->img_decision == RDP_IMG_ALLOW
            && b->href != NULL && find_image(w, b->href) == NULL) need++;
    }
    if (need == 0) return 0;
    if (w->image_count > SIZE_MAX / sizeof *w->images - need) return 0;
    ui_image *grown = (ui_image *)realloc(w->images, (w->image_count + need) * sizeof *w->images);
    if (grown == NULL) return 0;
    w->images = grown;
    int added = 0;
    for (size_t i = 0; i < n; ++i) {
        const rd_block *b = rd_at(w->doc, i);
        if (b->kind != RD_IMAGE || b->img_decision != RDP_IMG_ALLOW
            || b->href == NULL || find_image(w, b->href) != NULL) continue;
        ui_image *slot = &w->images[w->image_count];
        memset(slot, 0, sizeof *slot);
        slot->href = strdup(b->href);
        if (slot->href == NULL) continue;
        w->image_count++;
        if (!is_frame_href(b->href) && !is_canvas_href(b->href)) slot->deferred = IMG_DEFERRED;
        added = 1;
    }
    return added;
}

/* One more waiting slot of the CSS-background table, unless url has one. Takes url. */
static void bg_slot_add(browser_window *w, char *url) {
    size_t k = w->bg_image_count;
    ui_bg_image *g = NULL;
    if (url != NULL && find_bg_image(w, url) == NULL && k < SIZE_MAX / sizeof *g - 1)
        g = (ui_bg_image *)realloc(w->bg_images, (k + 1) * sizeof *g);
    if (g == NULL) { free(url); return; }
    w->bg_images = g;
    memset(&g[k], 0, sizeof g[k]);
    g[k].url = url;
    g[k].box = -1;
    g[k].deferred = IMG_DEFERRED;
    w->bg_image_count++;
}

void svg_picture_slots(browser_window *w) {
    for (size_t i = 0; i < rd_count(w->doc); ++i) {
        char *url[SVG_EMBEDDED_MAX];
        for (int k = 0, n = svg_embedded(rd_at(w->doc, i), url); k < n; ++k) bg_slot_add(w, url[k]);
    }
}

/* The same for CSS backgrounds: a class a script set can name an image nothing asked for yet. Box
 * ids are the new document's, so the slots still waiting are re-aimed. */
static void ensure_bg_slots(browser_window *w) {
    size_t nb = rd_box_count(w->doc);
    for (size_t k = 0; k < w->bg_image_count; ++k)
        if (w->bg_images[k].deferred == IMG_DEFERRED) w->bg_images[k].box = -1;
    for (size_t i = 0; i < nb; ++i) {
        const pv_box_def *bx = rd_box_at(w->doc, i);
        const char *urls[3] = { bx->bg_image_url, bx->bg_image_url2, bx->mask_url };
        for (int q = 0; q < 3; ++q) {
            const char *u = urls[q];
            if (u[0] == '\0' || rd_image_url(w->doc, u) == NULL || (w->cur_top == NULL && !du_is_data_url(rd_image_url(w->doc, u)))) continue;
            size_t k = 0;
            while (k < w->bg_image_count && strcmp(w->bg_images[k].url != NULL ? w->bg_images[k].url : "", u) != 0) ++k;
            if (k < w->bg_image_count) {
                if (w->bg_images[k].box < 0) w->bg_images[k].box = (int)i;
                continue;
            }
            bg_slot_add(w, strdup(u));
            if (w->bg_image_count > k) w->bg_images[k].box = (int)i;
        }
    }
    svg_picture_slots(w);
}

/* Settles every slot of one page that waits for r. */
static void image_fill(const il_result *r, cairo_surface_t *surf, ui_image *im, size_t nim,
                       ui_bg_image *bg, size_t nbg, const rd_doc *doc) {
    int iw = (int)img_css_w(&r->pixels), ih = (int)img_css_h(&r->pixels);
    for (size_t i = 0; i < nim; ++i) {
        if (im[i].deferred != IMG_ASKED || strcmp(im[i].href, r->href) != 0) continue;
        im[i].deferred = IMG_SETTLED;
        if (surf == NULL) continue;
        im[i].surface = cairo_surface_reference(surf);
        im[i].nat_w = iw;
        im[i].nat_h = ih;
    }
    for (size_t i = 0; i < nbg; ++i) {
        if (bg[i].deferred != IMG_ASKED || strcmp(bg[i].url, r->href) != 0) continue;
        bg[i].deferred = IMG_SETTLED;
        if (surf == NULL) continue;
        bg[i].surface = cairo_surface_reference(surf);
        bg[i].nat_w = iw;
        bg[i].nat_h = ih;
    }
    for (size_t i = 0; surf == NULL && doc != NULL && i < rd_count(doc); ++i) {
        rd_block *b = (rd_block *)rd_at(doc, i);          /* why devtools says it is missing */
        if (b->kind == RD_IMAGE && b->href != NULL && strcmp(b->href, r->href) == 0) b->img_fail = IMG_FAIL_FETCH;
    }
}

/* Keeps an image a frame of this page is waiting for. 1 when its frames must repaint. */
static int frame_image_land(page_live *l, const il_result *r, cairo_surface_t *surf) {
    size_t i = 0;
    while (i < l->frame_wantn && strcmp(l->frame_want[i], r->href) != 0) ++i;
    if (i == l->frame_wantn || surf == NULL || l->frame_imgs == NULL) return 0;
    size_t bytes = (size_t)cairo_image_surface_get_stride(surf) * (size_t)cairo_image_surface_get_height(surf);
    (void)imc_put(l->frame_imgs, r->href, cairo_surface_reference(surf), (int)img_css_w(&r->pixels),
                  (int)img_css_h(&r->pixels), bytes);
    l->frames_gen = ~fh_generation(l->frames);   /* the boxes on screen predate it */
    return 1;
}

/* Images that arrived decoded: each belongs to the page whose loader asked, on screen or parked. */
void images_land(browser_window *w) {
    il_result *r;
    int shown = 0, frames = 0;
    while (read(w->img_pipe[0], &r, sizeof r) == (ssize_t)sizeof r) {
        cairo_surface_t *surf = surface_from_pixels(&r->pixels);
        shown |= ext_icon_land(w, r, surf);
        if (w->live.imgs != NULL && il_uid(w->live.imgs) == r->uid) {
            if (w->live.imgs_pending > 0) w->live.imgs_pending--;
            image_fill(r, surf, w->images, w->image_count, w->bg_images, w->bg_image_count, w->doc);
            frames |= frame_image_land(&w->live, r, surf);
            shown = 1;
        }
        for (int i = 0; i < w->tab_count; ++i) {
            tab_ctx *c = &w->tab_slots[i];
            if (i == w->active_tab || c->live.imgs == NULL || il_uid(c->live.imgs) != r->uid) continue;
            if (c->live.imgs_pending > 0) c->live.imgs_pending--;
            image_fill(r, surf, c->images, c->image_count, c->bg_images, c->bg_image_count, c->doc);
            (void)frame_image_land(&c->live, r, surf);
        }
        if (surf != NULL) cairo_surface_destroy(surf);
        il_result_free(r);
    }
    if (frames) refresh_frame_images(w);
    if (shown) redraw(w);
}

/* Paints the <iframe> boxes of the frame `engine` belongs to again (NULL = every frame's). */
void repaint_frames_of(browser_window *w, const void *engine) {
    size_t n = (w->doc != NULL && w->images != NULL) ? rd_count(w->doc) : 0;
    for (size_t i = 0; i < n; ++i) {
        const rd_block *b = rd_at(w->doc, i);
        if (b->kind != RD_IMAGE || b->img_decision != RDP_IMG_ALLOW || !is_frame_href(b->href)) continue;
        char abs[URL_MAX_LEN + 1];
        if (engine != NULL && (live_frame_view(w, b->href, NULL, abs) == NULL
                               || fh_frame_engine(w->live.frames, abs) != engine)) continue;
        const ui_image *slot = find_image(w, b->href);
        if (slot != NULL) fill_frame_slot(w, b, (ui_image *)slot, gui_image_fetch, w);
    }
}

void refresh_frame_images(browser_window *w) {
    if (w->live.frames == NULL) return;
    size_t fcon = fb_buffer_count(fh_console(w->live.frames));
    if (fcon != w->live.frames_con) {  /* a frame logged: Freebug lists it (spec/frame_broker.md section 7) */
        w->live.frames_con = fcon;
        if (w->freebug != NULL) freebug_redraw(w);
    }
    if (w->doc == NULL) return;
    int fresh = ensure_image_slots(w);
    if (w->images == NULL) return;
    unsigned gen = fh_generation(w->live.frames);
    if (gen == w->live.frames_gen && !fresh) return;
    w->live.frames_gen = gen;
    repaint_frames_of(w, NULL);
    redraw(w);
}

void export_png(browser_window *w) {
    if (w->doc == NULL || rd_count(w->doc) == 0) {
        browser_set_status(&w->bs, "Nothing to export to PNG.", now_ms());
        redraw(w);
        return;
    }

    const char *dir = getenv("XDG_DOWNLOAD_DIR");
    if (dir == NULL || dir[0] == '\0') dir = getenv("HOME");
    if (dir == NULL || dir[0] == '\0') dir = ".";

    /* The page title is hostile remote content; pe_build_path_ext sanitises it into
     * a safe basename (no traversal/separators/hidden) -- fail-closed by design. */
    const char *title = (w->bs.page_title != NULL && w->bs.page_title[0] != '\0')
                        ? w->bs.page_title : PE_FALLBACK_NAME;
    char path[PE_NAME_MAX + 4096u];
    if (pe_build_path_ext(dir, title, PE_EXT_PNG, path, sizeof path) != PE_OK) {
        browser_set_status(&w->bs, "Could not build a safe PNG path.", now_ms());
        redraw(w);
        return;
    }

    long h = write_doc_png(w, path);
    char msg[PE_NAME_MAX + 4096u + 64u];
    if (h < 0)        snprintf(msg, sizeof msg, "Could not create the PNG file.");
    else if (h > 0)   snprintf(msg, sizeof msg, "Saved PNG (%ld px): %s", h, path);
    else              snprintf(msg, sizeof msg, "Nothing to export to PNG.");
    browser_set_status(&w->bs, msg, now_ms());
    redraw(w);
}

/* Headless PDF export (no Wayland; see include/ui.h). Renders an already-built
 * render document to a vector PDF at out_path, reusing the exact on-screen
 * layout/paint path so what the file shows is what the window would paint. The
 * caller (freedom.c --download-pdf) owns the fetch/parse pipeline and supplies the
 * out_path verbatim (a trusted local path, not derived from the hostile title). */
ui_status ui_render_pdf(const rd_doc *doc, const char *out_path, long *out_pages) {
    if (out_pages != NULL) *out_pages = 0;
    if (doc == NULL || out_path == NULL || rd_count(doc) == 0) return UI_ERR_NULL_ARG;

    /* A zeroed window is enough for layout/paint: no images (placeholders drawn),
     * no inputs, no hover, light theme. write_doc_pdf touches no Wayland state. */
    browser_window w;
    memset(&w, 0, sizeof w);
    w.theme = ui_theme_for(UI_THEME_LIGHT);
    w.doc = (rd_doc *)doc;   /* read-only here; write_doc_pdf never mutates the doc */
    w.focused_input = -1;

    long pages = write_doc_pdf(&w, out_path);
    if (pages < 0) return UI_ERR_INTERNAL;
    if (out_pages != NULL) *out_pages = pages;
    return UI_OK;
}

/* Headless PNG export (no Wayland; see include/ui.h). One full-height bitmap of the
 * whole page, the cheapest artifact for visual review (no PDF rasterise step). Same
 * zeroed-window setup as ui_render_pdf. */
ui_status ui_render_png(const rd_doc *doc, const char *out_path, long *out_h) {
    if (out_h != NULL) *out_h = 0;
    if (doc == NULL || out_path == NULL || rd_count(doc) == 0) return UI_ERR_NULL_ARG;

    browser_window w;
    memset(&w, 0, sizeof w);
    w.theme = ui_theme_for(UI_THEME_LIGHT);
    w.doc = (rd_doc *)doc;   /* read-only here; write_doc_png never mutates the doc */
    w.focused_input = -1;

    long h = write_doc_png(&w, out_path);
    if (h < 0) return UI_ERR_INTERNAL;
    if (out_h != NULL) *out_h = h;
    return UI_OK;
}

/* Headless layout geometry (see include/ui.h): the same page geometry write_doc_png
 * lays out (left/top margin, content width), measured on a scratch surface. */
ui_status ui_page_geometry(const rd_doc *doc, jg_table *out) {
    if (doc == NULL || out == NULL || rd_count(doc) == 0) return UI_ERR_NULL_ARG;
    browser_window w;
    memset(&w, 0, sizeof w);
    w.theme = ui_theme_for(UI_THEME_LIGHT);
    w.doc = (rd_doc *)doc;
    w.focused_input = -1;
    double margin = PNG_MARGIN;
    double left = margin + (double)doc->root_m[3];
    double content_w = PNG_PAGE_W - 2.0 * margin - (double)(doc->root_m[1] + doc->root_m[3]);
    if (doc->html_max_width > 0 && root_cap(doc) < content_w) {
        if (doc->html_center) left += (content_w - root_cap(doc)) / 2.0;
        content_w = root_cap(doc);
    }
    cairo_surface_t *meas = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 1, 1);
    cairo_t *mcr = cairo_create(meas);
    rc_layout L;
    layout_doc(mcr, &w, content_w, &L);
    position_doc(mcr, &w, content_w, (double)FC_HEADLESS_VIEW_H, &L);
    out->scroll_x = 0;
    out->scroll_y = 0;
    out->view_w = (int32_t)PNG_PAGE_W;
    out->view_h = FC_HEADLESS_VIEW_H;
    out->doc_w = (int32_t)PNG_PAGE_W;
    out->doc_h = (int32_t)lround(L.total_h + 2.0 * margin);
    geom_from_layout(&w, &L, left, margin, content_w, 0.0, out);
    rc_free(&L);
    cairo_destroy(mcr);
    cairo_surface_destroy(meas);
    return UI_OK;
}

/* Headless PNG/PDF export WITH image decoding (see include/ui.h). Unlike the plain
 * ui_render_png/pdf (which always draw placeholders), these decode the page's allowed
 * images through the still-open confined worker `t` -- the hostile image bytes never
 * touch this process -- exactly as the on-screen window does. Remote image bytes come
 * from `img_fetch` (the caller's policy-applying fetcher, e.g. headless_fetch); local
 * file:// images are read from disk (confined to the document directory by render_doc).
 * top_url is the page origin (https or file://); a NULL origin loads no images. Any
 * image that fails falls back to its placeholder, byte-identical to the window path.
 * The zeroed window mirrors ui_render_png; cur_top drives the local-vs-remote branch in
 * load_images and is released before returning. */
static ui_status render_doc_images(const rd_doc *doc, tab *t, const char *top_url,
                                   tab_fetch_fn img_fetch, void *fetch_ctx, struct fh_host *frames,
                                   const char *out_path, int as_pdf, long *out_metric, double *layout_ms) {
    if (out_metric != NULL) *out_metric = 0;
    if (doc == NULL || out_path == NULL || rd_count(doc) == 0) return UI_ERR_NULL_ARG;

    browser_window w;
    memset(&w, 0, sizeof w);
    w.theme = ui_theme_for(UI_THEME_LIGHT);
    w.doc = (rd_doc *)doc;
    w.focused_input = -1;
    w.cur_top = (top_url != NULL) ? strdup(top_url) : NULL;
    w.live.frames = frames;   /* borrowed: the caller owns and frees the host */

    /* Decode allowed images into w.images (fetch/read + worker decode); a failure per
     * image just leaves surface == NULL and its placeholder is drawn. Background-images
     * (2026-07-16) follow the same path so --download-png/--download-pdf --images can
     * actually verify them headless, not just <img>. */
    if (t != NULL && img_fetch != NULL) {
        load_images(&w, t, img_fetch, fetch_ctx, 0);
        load_bg_images(&w, t, img_fetch, fetch_ctx, 0);
    }

    long metric = as_pdf ? write_doc_pdf(&w, out_path) : write_doc_png(&w, out_path);
    free_images(&w);
    free_bg_images(&w);
    free(w.cur_top);
    w.live.frames = NULL;
    if (layout_ms != NULL) *layout_ms = w.layout_ms;
    if (metric < 0) return UI_ERR_INTERNAL;
    if (out_metric != NULL) *out_metric = metric;
    return UI_OK;
}

ui_status ui_render_png_images(const rd_doc *doc, tab *t, const char *top_url,
                               tab_fetch_fn img_fetch, void *fetch_ctx,
                               const char *out_path, long *out_h) {
    return render_doc_images(doc, t, top_url, img_fetch, fetch_ctx, NULL, out_path, 0, out_h, NULL);
}

ui_status ui_render_png_frames(const rd_doc *doc, tab *t, const char *top_url,
                               tab_fetch_fn img_fetch, void *fetch_ctx, struct fh_host *frames,
                               const char *out_path, long *out_h, double *layout_ms) {
    return render_doc_images(doc, t, top_url, img_fetch, fetch_ctx, frames, out_path, 0, out_h, layout_ms);
}

ui_status ui_render_pdf_images(const rd_doc *doc, tab *t, const char *top_url,
                               tab_fetch_fn img_fetch, void *fetch_ctx,
                               const char *out_path, long *out_pages) {
    return render_doc_images(doc, t, top_url, img_fetch, fetch_ctx, NULL, out_path, 1, out_pages, NULL);
}

/* Headless layout dump: runs the same layout_doc + position_doc pass as the
 * on-screen/PNG renderer and prints the resolved box geometry (in-flow boxes and
 * out-of-flow positioned boxes) to stdout as agent-readable text. This is the
 * layout-side counterpart to --dump-dom (which prints the pre-layout render
 * tree): it makes the EFFECT of the layout engine verifiable without a display or
 * a rasterised image (CI, an AI agent) — the Stacking/positioning bugs that a PNG
 * would reveal are inspectable as plain numbers. See `--dump-layout` in
 * spec/freedom.md. Pure I/O on already-resolved, already-fuzzed data; no socket,
 * no file, no mutation of the doc. */
/* The resolved geometry of one layout, one line per row, box, positioned box and container. */
void print_layout(FILE *fp, const rd_doc *doc, const rc_layout *Lp, double content_w) {
    fprintf(fp, "=== Freedom layout ===\n");
    fprintf(fp, "content_w=%.0f total_h=%.1f nbox=%zu nrow=%zu npositioned=%zu\n",
           content_w, Lp->total_h, Lp->nbox, Lp->nrow, Lp->npositioned);
    /* Rows are the resolved line geometry — x_off/bg_w expose the flex/grid column
     * a line landed in (Stage 3), which no other dump shows. Text stays out (it is
     * --dump-dom's job); geometry only, one line per row, agent-parseable. */
    for (size_t i = 0; i < Lp->nrow; ++i) {
        const rc_row *r = &Lp->rows[i];
        fprintf(fp, "  row[%zu] top=%.1f h=%.1f x_off=%.1f", i, r->top, r->height, r->x_off);
        if (r->bg_w > 0.0) fprintf(fp, " w=%.1f", r->bg_w);
        if (r->kind == RC_IMAGE) fprintf(fp, " image");
        fprintf(fp, "\n");
    }
    for (size_t i = 0; i < Lp->nbox; ++i) {
        const rc_box *b = &Lp->boxes[i];
        fprintf(fp, "  box[%zu] bid=%d x=%.1f top=%.1f w=%.1f h=%.1f\n",
               i, b->block_id, b->x, b->top, b->w, b->h);
    }
    for (size_t i = 0; i < Lp->npositioned; ++i) {
        const bt_positioned *p = &Lp->positioned[i];
        fprintf(fp, "  pos[%zu] box=%zu z=%d x=%.1f y=%.1f w=%.1f h=%.1f\n",
               i, p->box_index, p->z_index, p->x, p->y, p->w, p->h);
        /* Stage 2f: the subtree's own boxes, in page coordinates. */
        const rc_oof_sub *sb = (Lp->oof_sub != NULL && p->box_index < Lp->noof_sub)
                               ? &Lp->oof_sub[p->box_index] : NULL;
        if (sb != NULL && sb->L != NULL) {
            for (size_t k = 0; k < sb->L->nbox; ++k) {
                const rc_box *b = &sb->L->boxes[k];
                fprintf(fp, "    sub box bid=%d x=%.1f top=%.1f w=%.1f h=%.1f\n",
                       b->block_id, b->x + sb->dx, b->top + sb->dy, b->w, b->h);
            }
        }
    }
    /* Container table: the nesting chain is invisible in the row/box dumps, and it
     * is exactly what breaks when a navbar collapses. */
    for (size_t i = 0; i < rd_cont_count(doc); ++i) {
        const pv_cont_def *cd = rd_cont_at(doc, i);
        if (cd == NULL) continue;
        fprintf(fp, "  cont[%zu] disp=%d parent=%d parent_item=%d gap=%d justify=%d cols=%d box=%d%s\n",
               i, cd->display, cd->parent_id, cd->parent_item, cd->gap,
               cd->justify, cd->cols, cd->box_id, cd->anon_row ? " anon" : "");
    }
}

ui_status ui_dump_layout(const rd_doc *doc) {
    if (doc == NULL || rd_count(doc) == 0) return UI_ERR_NULL_ARG;

    browser_window w;
    memset(&w, 0, sizeof w);
    w.theme = ui_theme_for(UI_THEME_LIGHT);
    w.doc = (rd_doc *)doc;   /* read-only; layout_doc/position_doc never mutate it */
    w.focused_input = -1;

    double content_w = PNG_PAGE_W - 2.0 * PNG_MARGIN;
    cairo_surface_t *meas = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 1, 1);
    cairo_t *cr = cairo_create(meas);
    rc_layout L;
    layout_doc(cr, &w, content_w, &L);
    position_doc(cr, &w, content_w, (double)FC_HEADLESS_VIEW_H, &L);
    cairo_destroy(cr);
    cairo_surface_destroy(meas);

    print_layout(stdout, doc, &L, content_w);
    rc_free(&L);
    return UI_OK;
}
