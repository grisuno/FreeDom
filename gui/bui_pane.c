/*
 * bui_pane -- a document shown beside the page (an extension's popup, spec/ext_pages.md 7): its
 * layout is kept, so painting, hit-testing, scrolling and geometry all read the same one.
 */
#define _GNU_SOURCE
#include "bui_shared.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

struct doc_pane {
    browser_window fw;         /* painter scratch: document, controls, images, inner offsets, layout */
    imc_cache     *memo;       /* decoded images, across the page's updates */
    tsh_webset    *faces;      /* its web fonts */
    pgl_fonts     *fonts;      /* what faces were registered from */
    int            view_w, view_h;
    double         left, content_w;
    dom_node_id    focus;
};

doc_pane *pane_new(int view_w, int view_h) {
    doc_pane *p = (doc_pane *)calloc(1, sizeof *p);
    if (p == NULL) return NULL;
    p->faces = tsh_webset_new();
    p->memo = imc_new(FC_FRAME_IMG_MEMO_ENTRIES, FC_FRAME_IMG_MEMO_BYTES, memo_surface_free);
    if (p->faces == NULL || p->memo == NULL) { pane_free(p); return NULL; }
    p->fw.theme = ui_theme_for(UI_THEME_LIGHT);
    p->fw.focused_input = -1;
    p->fw.img_memo = p->memo;
    p->view_w = view_w;
    p->view_h = view_h;
    p->focus = DOM_NODE_NONE;
    return p;
}

static void drop_layout(doc_pane *p) {
    if (p->fw.lc_layout == NULL) return;
    rc_free(p->fw.lc_layout);
    free(p->fw.lc_layout);
    p->fw.lc_layout = NULL;
}

void pane_free(doc_pane *p) {
    if (p == NULL) return;
    drop_layout(p);
    clear_doc(&p->fw);
    free(p->fw.cur_top);
    imc_free(p->memo);
    tsh_webset_free(p->faces);
    pgl_fonts_free(p->fonts);
    free(p);
}

void pane_set_fonts(doc_pane *p, pgl_fonts *f) {
    tsh_webset *was = tsh_webset_use(p->faces);
    tsh_webfont_clear();
    (void)pgl_fonts_apply(f);
    (void)tsh_webset_use(was);
    pgl_fonts_free(p->fonts);
    p->fonts = f;
}

int pane_ready(const doc_pane *p) { return p != NULL && p->fw.lc_layout != NULL; }

static void lay_out(doc_pane *p) {
    drop_layout(p);
    rc_layout *L = (rc_layout *)calloc(1, sizeof *L);
    if (L == NULL || p->fw.doc == NULL) { free(L); return; }
    tsh_webset *was = tsh_webset_use(p->faces);
    cairo_surface_t *meas = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 1, 1);
    cairo_t *cr = cairo_create(meas);
    png_content_box(&p->fw, (double)p->view_w, 0.0, &p->left, &p->content_w);
    layout_doc(cr, &p->fw, p->content_w, L);
    position_doc(cr, &p->fw, p->content_w, (double)p->view_h, L);
    cairo_destroy(cr);
    cairo_surface_destroy(meas);
    (void)tsh_webset_use(was);
    p->fw.lc_layout = L;
    iscroll_settle(&p->fw, L);
    p->fw.scroll = hit_scroll(&p->fw, L, (double)p->view_h);
    (void)sticky_apply(&p->fw, L, p->fw.scroll, (double)p->view_h);
}

/* The control of the focused element; its caret keeps its distance to the end of the text, which is
 * what typing and deleting before it leave unchanged. */
static void follow_focus(doc_pane *p, dom_node_id focus, size_t tail) {
    p->fw.focused_input = -1;
    for (size_t i = 0; focus != DOM_NODE_NONE && i < p->fw.input_count; ++i) {
        const rd_block *b = p->fw.inputs[i].blk;
        if (b == NULL || b->node_id != focus || !input_is_editable(b->input_type)) continue;
        tf_field *f = &p->fw.inputs[i].field;
        tf_to(f, (focus == p->focus && tail <= f->len) ? f->len - tail : f->len, 0);
        p->fw.focused_input = (int)i;
        break;
    }
    p->focus = focus;
}

static tf_field *focused_field(doc_pane *p) {
    int i = p->fw.focused_input;
    return (i >= 0 && (size_t)i < p->fw.input_count) ? &p->fw.inputs[i].field : NULL;
}

int pane_set(doc_pane *p, const pv_view *view, const char *url, tab *t, tab_fetch_fn fetch, void *ctx,
             dom_node_id focus) {
    rdp_caps caps = rdp_caps_safe();
    caps.images = true;
    caps.css = true;
    rd_doc *doc = NULL;
    if (rd_build(view, caps, url, &doc) != RD_OK) return -1;
    const tf_field *f = focused_field(p);
    size_t tail = (f != NULL) ? f->len - f->cursor : 0;
    drop_layout(p);
    clear_doc(&p->fw);
    if (p->fw.cur_top == NULL) p->fw.cur_top = strdup(url);
    set_doc(&p->fw, doc);
    rebuild_inputs(&p->fw);
    follow_focus(p, focus, tail);
    load_images(&p->fw, t, fetch, ctx, 0);
    load_bg_images(&p->fw, t, fetch, ctx, 0);
    lay_out(p);
    return 0;
}

void pane_focus(doc_pane *p, dom_node_id focus) { follow_focus(p, focus, 0); }
dom_node_id pane_focused(const doc_pane *p) { return p->focus; }

void pane_caret(doc_pane *p, int delta, int edge) {
    tf_field *f = focused_field(p);
    if (f == NULL) return;
    if (edge < 0) tf_home(f);
    else if (edge > 0) tf_end(f);
    else tf_move(f, delta);
}

int pane_height(const doc_pane *p) {
    double h = pane_ready(p) ? ceil(p->fw.lc_layout->total_h) : 0.0;
    return (h < (double)p->view_h) ? (int)h : p->view_h;
}

/* Overlay thumb of the document itself; it takes no room from the content. */
static void paint_thumb(cairo_t *cr, const doc_pane *p) {
    double total = p->fw.lc_layout->total_h, h = (double)p->view_h, y, th;
    if (total <= h || !isc_thumb(h, h, total - h, p->fw.scroll, &y, &th)) return;
    set_rgb(cr, p->fw.theme.scrollbar_thumb);
    cairo_rectangle(cr, p->view_w - UI_ISCROLL_W + UI_SCROLLBAR_PAD, y, UI_ISCROLL_W - 2.0 * UI_SCROLLBAR_PAD, th);
    cairo_fill(cr);
}

cairo_surface_t *pane_paint(doc_pane *p) {
    int h = pane_height(p);
    if (h <= 0) return NULL;
    cairo_surface_t *s = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, p->view_w, h);
    if (cairo_surface_status(s) != CAIRO_STATUS_SUCCESS) { cairo_surface_destroy(s); return NULL; }
    tsh_webset *was = tsh_webset_use(p->faces);
    cairo_t *cr = cairo_create(s);
    p->fw.pin_dy = p->fw.scroll;
    paint_doc_layout(cr, &p->fw, p->fw.lc_layout, p->left, -p->fw.scroll, p->content_w, (double)p->view_w);
    p->fw.pin_dy = 0.0;
    for (size_t i = 0; i < p->fw.lc_layout->nbox; ++i) p->fw.lc_layout->boxes[i].canvas_done = 0;
    paint_thumb(cr, p);
    cairo_destroy(cr);
    (void)tsh_webset_use(was);
    return s;
}

void pane_hit(doc_pane *p, double x, double y, doc_hit *out) {
    *out = (doc_hit){ DOM_NODE_NONE, -1, NULL, CSS_CUR_UNSET };
    if (!pane_ready(p)) return;
    tsh_webset *was = tsh_webset_use(p->faces);
    cairo_surface_t *meas = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 1, 1);
    cairo_t *cr = cairo_create(meas);
    doc_hit_at(cr, &p->fw, p->fw.lc_layout, x, y, -p->fw.scroll, p->left, p->content_w, p->fw.scroll, out);
    cairo_destroy(cr);
    cairo_surface_destroy(meas);
    (void)tsh_webset_use(was);
}

const rd_block *pane_select(const doc_pane *p, dom_node_id node, double *x, double *y, double *bw, double *bh) {
    if (!pane_ready(p) || node == DOM_NODE_NONE) return NULL;
    const rd_block *b = NULL;
    for (size_t i = 0; b == NULL && i < p->fw.input_count; ++i)
        if (p->fw.inputs[i].blk->node_id == node && p->fw.inputs[i].blk->input_type == PV_IN_SELECT) b = p->fw.inputs[i].blk;
    if (b == NULL) return NULL;
    jg_table g;
    jg_init(&g);
    pane_geometry(p, &g);
    const jg_rect *r = jg_find(&g, node);
    if (r != NULL) { *x = r->x; *y = r->y - p->fw.scroll; *bw = r->w; *bh = r->h; }
    jg_free(&g);
    return r != NULL ? b : NULL;
}

int pane_wheel(doc_pane *p, double x, double y, double delta) {
    if (!pane_ready(p) || delta == 0.0) return 0;
    doc_hit at;
    pane_hit(p, x, y, &at);
    if (iscroll_move(&p->fw, p->fw.lc_layout, at.box, delta)) {
        (void)iscroll_apply(&p->fw, p->fw.lc_layout, 0);
        (void)sticky_apply(&p->fw, p->fw.lc_layout, p->fw.scroll, (double)p->view_h);
        return 1;
    }
    double was = p->fw.scroll;
    p->fw.scroll += delta;
    p->fw.scroll = hit_scroll(&p->fw, p->fw.lc_layout, (double)p->view_h);
    if (p->fw.scroll == was) return 0;
    (void)sticky_apply(&p->fw, p->fw.lc_layout, p->fw.scroll, (double)p->view_h);
    return 1;
}

void pane_geometry(const doc_pane *p, jg_table *g) {
    if (!pane_ready(p)) return;
    g->scroll_y = (int32_t)lround(p->fw.scroll);
    g->view_w = p->view_w;
    g->view_h = p->view_h;
    g->doc_w = p->view_w;
    g->doc_h = (int32_t)lround(p->fw.lc_layout->total_h);
    geom_from_layout(&p->fw, p->fw.lc_layout, p->left, 0.0, p->content_w, p->fw.scroll, g);
}
