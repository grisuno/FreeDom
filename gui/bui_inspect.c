/*
 * bui_inspect — the element Freebug looks at: picked on the page or on a line of its tree, and outlined
 * on the page while the tools are open (spec/fb_panes.md, "Elemento elegido").
 */

#define _GNU_SOURCE

#include "bui_shared.h"

#define INSP_FONT 11.0
#define INSP_TAG_H 18.0

void inspect_reset(browser_window *w) {
    w->insp_node = DOM_NODE_NONE;
    w->insp_hover = DOM_NODE_NONE;
    w->insp_label[0] = '\0';
    w->insp_picking = 0;
}

void inspect_node(browser_window *w, dom_node_id node, const int box[4], const char *label) {
    memcpy(w->insp_box, box, sizeof w->insp_box);
    w->insp_node = node;
    w->insp_hover = DOM_NODE_NONE;
    (void)snprintf(w->insp_label, sizeof w->insp_label, "%s", label != NULL ? label : "");
    redraw(w);
}

void inspect_pick_mode(browser_window *w, int on) {
    if (w->doc == NULL || settings_shown(w)) on = 0;
    w->insp_picking = on;
    w->insp_hover = DOM_NODE_NONE;
    if (on) freebug_show(w);
    set_cursor(w, on ? CSS_CUR_CROSSHAIR : CSS_CUR_DEFAULT);
    w->hover_cursor = on ? CSS_CUR_CROSSHAIR : CSS_CUR_DEFAULT;
    redraw(w);
}

int inspect_motion(browser_window *w, double x, double y) {
    if (!w->insp_picking || y < toolbar_top(w) + UI_TOOLBAR_H) return 0;
    w->hover_href = NULL;
    if (w->cursor_shown != CSS_CUR_CROSSHAIR) set_cursor(w, CSS_CUR_CROSSHAIR);
    dom_node_id n = event_node_at(w, x, y);
    if (n == DOM_NODE_NONE || n == DOM_NODE_PAGE || freebug_peek(w, n, x, y) != 0) {
        if (w->insp_hover != DOM_NODE_NONE) redraw(w);
        w->insp_hover = DOM_NODE_NONE;
    }
    return 1;
}

void inspect_over(browser_window *w, dom_node_id node, const int box[4], const char *label) {
    if (node == w->insp_hover) return;
    inspect_node(w, node, box, label);
    w->insp_hover = node;
}

int inspect_press(browser_window *w, double x, double y) {
    if (!w->insp_picking || y < toolbar_top(w) + UI_TOOLBAR_H) return 0;
    dom_node_id n = event_node_at(w, x, y);
    w->sel_release = 1;                 /* the page never saw the press: nor its release */
    inspect_pick_mode(w, 0);
    if (n != DOM_NODE_NONE && n != DOM_NODE_PAGE) freebug_inspect(w, n, x, y);
    return 1;
}

/* Where node is on the window. 0 when the layout has no box for it. */
static int box_on_window(browser_window *w, dom_node_id node, double *x, double *y, double *bw, double *bh) {
    double top, h, cw = content_width(w);
    content_geometry(w, &top, &h);
    cairo_t *cr = cairo_create(w->cairo_surface);
    rc_layout own;
    int owned = 0, found = 0;
    const rc_layout *L = hit_layout(cr, w, cw, h, &own, &owned);
    double scroll = hit_scroll(w, L, h);
    jg_table g;
    jg_init(&g);
    geom_from_layout(w, L, content_left(w), page_gutter(w), cw, scroll, &g);
    const jg_rect *r = jg_find(&g, node);
    if (r != NULL) {
        *x = r->x;
        *y = top + r->y - scroll;
        *bw = r->w;
        *bh = r->h;
        found = 1;
    } else if (node == w->insp_node && (w->insp_box[2] > 0 || w->insp_box[3] > 0)) {
        *x = w->insp_box[0];
        *y = top + w->insp_box[1] - scroll;
        *bw = w->insp_box[2];
        *bh = w->insp_box[3];
        found = 1;
    }
    jg_free(&g);
    hit_layout_done(&own, owned);
    cairo_destroy(cr);
    return found;
}

void inspect_paint(cairo_t *cr, browser_window *w) {
    dom_node_id node = w->insp_picking ? w->insp_hover : w->insp_node;
    double x, y, bw, bh, top, h;
    if (node == DOM_NODE_NONE || w->doc == NULL || !freebug_is_open(w)) return;
    if (!box_on_window(w, node, &x, &y, &bw, &bh)) return;
    content_geometry(w, &top, &h);
    cairo_save(cr);
    cairo_rectangle(cr, 0.0, top, w->width, h);
    cairo_clip(cr);
    cairo_set_source_rgba(cr, 0.25, 0.56, 0.96, 0.28);
    cairo_rectangle(cr, x, y, bw, bh);
    cairo_fill(cr);
    cairo_set_source_rgb(cr, 0.16, 0.45, 0.90);
    cairo_set_line_width(cr, 1.0);
    cairo_rectangle(cr, x + 0.5, y + 0.5, fmax(0.0, bw - 1.0), fmax(0.0, bh - 1.0));
    cairo_stroke(cr);

    char tag[160];
    (void)snprintf(tag, sizeof tag, "%s%s%.0f \xC3\x97 %.0f", w->insp_label,
                   w->insp_label[0] == '\0' ? "" : "  ", bw, bh);
    cairo_select_font_face(cr, "monospace", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size(cr, INSP_FONT);
    cairo_text_extents_t te;
    cairo_text_extents(cr, tag, &te);
    double tw = te.x_advance + 12.0;
    /* Above the box, under it when there is no room, inside when it fills the window. */
    double ty = y - INSP_TAG_H - 2.0;
    if (ty < top) ty = y + bh + 2.0;
    if (ty + INSP_TAG_H > top + h) ty = fmax(top, y) + 2.0;
    double tx = fmax(2.0, fmin(x, w->width - tw - 14.0));
    cairo_set_source_rgb(cr, 0.12, 0.13, 0.16);
    cairo_rectangle(cr, tx, ty, tw, INSP_TAG_H);
    cairo_fill(cr);
    cairo_set_source_rgb(cr, 0.93, 0.95, 0.98);
    cairo_move_to(cr, tx + 6.0, ty + 13.0);
    cairo_show_text(cr, tag);
    cairo_restore(cr);
}
