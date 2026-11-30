/*
 * bui_menu -- the application (hamburger) menu painter. Every rectangle comes
 * from app_menu (pure), the same geometry the pointer and keyboard use, so this
 * file decides only how the menu looks. Contract: spec/app_menu.md.
 */

#include <stdio.h>
#include <string.h>

#include "browser_ui_internal.h"

#define BUI_MENU_RADIUS     8.0
#define BUI_MENU_ROW_RADIUS 5.0
#define BUI_MENU_CHECK_W    26.0   /* the check-mark column at the left of a row */
#define BUI_MENU_TEXT_PAD   8.0
#define BUI_MENU_SHADOW     4      /* layers of the soft drop shadow */
#define BUI_MENU_SHADOW_A   0.06
#define BUI_MENU_DIM        0.62   /* alpha of a shortcut hint */
#define BUI_MENU_GLYPH      5.0    /* half-size of the zoom +/- glyphs */

static void check_mark(cairo_t *cr, double x, double cy) {
    cairo_set_line_width(cr, 1.8);
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
    cairo_set_line_join(cr, CAIRO_LINE_JOIN_ROUND);
    cairo_move_to(cr, x + 1.0, cy);
    cairo_line_to(cr, x + 4.5, cy + 3.5);
    cairo_line_to(cr, x + 11.0, cy - 4.0);
    cairo_stroke(cr);
}

static void text_baseline(cairo_t *cr, const am_rect *r, double *base) {
    cairo_font_extents_t fe;
    cairo_font_extents(cr, &fe);
    *base = r->y + (r->h + fe.ascent - fe.descent) / 2.0;
}

static void zoom_button(cairo_t *cr, const ui_theme *th, const am_rect *b, int hot) {
    cairo_set_source_rgba(cr, th->menu_text.r, th->menu_text.g, th->menu_text.b, hot ? 0.14 : 0.06);
    bui_round_rect(cr, b->x, b->y, b->w, b->h, BUI_MENU_ROW_RADIUS);
    cairo_fill(cr);
}

static void paint_zoom_row(cairo_t *cr, const ui_theme *th, const bui_menu_view *v, const am_rect *r,
                           int hot) {
    const am_layout *l = v->layout;
    double base;
    text_baseline(cr, r, &base);
    set_rgb(cr, th->menu_text);
    cairo_move_to(cr, r->x + BUI_MENU_CHECK_W, base);
    cairo_show_text(cr, "Zoom");

    zoom_button(cr, th, &l->zoom_out, hot && v->hot_part == AM_PART_ZOOM_OUT);
    zoom_button(cr, th, &l->zoom_reset, hot && v->hot_part == AM_PART_ZOOM_RESET);
    zoom_button(cr, th, &l->zoom_in, hot && v->hot_part == AM_PART_ZOOM_IN);

    set_rgb(cr, th->menu_text);
    cairo_set_line_width(cr, 1.6);
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
    double ocx = l->zoom_out.x + l->zoom_out.w / 2.0, ocy = l->zoom_out.y + l->zoom_out.h / 2.0;
    cairo_move_to(cr, ocx - BUI_MENU_GLYPH, ocy);
    cairo_line_to(cr, ocx + BUI_MENU_GLYPH, ocy);
    double icx = l->zoom_in.x + l->zoom_in.w / 2.0, icy = l->zoom_in.y + l->zoom_in.h / 2.0;
    cairo_move_to(cr, icx - BUI_MENU_GLYPH, icy);
    cairo_line_to(cr, icx + BUI_MENU_GLYPH, icy);
    cairo_move_to(cr, icx, icy - BUI_MENU_GLYPH);
    cairo_line_to(cr, icx, icy + BUI_MENU_GLYPH);
    cairo_stroke(cr);

    char pct[16];
    snprintf(pct, sizeof pct, "%d%%", v->zoom_pct);
    cairo_text_extents_t te;
    cairo_text_extents(cr, pct, &te);
    double zb;
    text_baseline(cr, &l->zoom_reset, &zb);
    cairo_move_to(cr, l->zoom_reset.x + (l->zoom_reset.w - te.x_advance) / 2.0, zb);
    cairo_show_text(cr, pct);
}

void bui_paint_menu(cairo_t *cr, const ui_theme *th, const bui_menu_view *v) {
    if (cr == NULL || th == NULL || v == NULL || v->layout == NULL) return;
    const am_layout *l = v->layout;
    const am_rect *p = &l->panel;

    cairo_save(cr);
    for (int k = BUI_MENU_SHADOW; k >= 1; --k) {
        cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, BUI_MENU_SHADOW_A);
        bui_round_rect(cr, p->x - (double)k, p->y - (double)k + 2.0, p->w + 2.0 * (double)k,
                       p->h + 2.0 * (double)k, BUI_MENU_RADIUS + (double)k);
        cairo_fill(cr);
    }
    set_rgb(cr, th->menu_bg);
    bui_round_rect(cr, p->x, p->y, p->w, p->h, BUI_MENU_RADIUS);
    cairo_fill(cr);
    cairo_set_source_rgba(cr, th->menu_border.r, th->menu_border.g, th->menu_border.b, 0.45);
    cairo_set_line_width(cr, 1.0);
    bui_round_rect(cr, p->x + 0.5, p->y + 0.5, p->w - 1.0, p->h - 1.0, BUI_MENU_RADIUS);
    cairo_stroke(cr);

    bui_chrome_font(cr, BUI_URL_FONT_SIZE);
    int n = l->n < am_count() ? l->n : am_count();
    for (int i = 0; i < n; ++i) {
        const am_item *it = am_item_at(i);
        const am_rect *r = &l->row[i];
        int hot = (v->hot_row == i);
        if (it->action == AM_SEPARATOR) {
            cairo_set_source_rgba(cr, th->menu_border.r, th->menu_border.g, th->menu_border.b, 0.35);
            cairo_rectangle(cr, r->x + 4.0, r->y + r->h / 2.0, r->w - 8.0, 1.0);
            cairo_fill(cr);
            continue;
        }
        if (it->action == AM_ZOOM) {
            paint_zoom_row(cr, th, v, r, hot);
            continue;
        }
        if (hot) {
            cairo_set_source_rgba(cr, th->menu_text.r, th->menu_text.g, th->menu_text.b, 0.09);
            bui_round_rect(cr, r->x, r->y + 1.0, r->w, r->h - 2.0, BUI_MENU_ROW_RADIUS);
            cairo_fill(cr);
        }
        double base;
        text_baseline(cr, r, &base);
        if (it->checkable && (v->checked & (1u << (unsigned)i)) != 0) {
            set_rgb(cr, th->accent);
            check_mark(cr, r->x + 8.0, r->y + r->h / 2.0);
        }
        const char *label = it->label;
        if (it->action == AM_BOOKMARK_PAGE && v->bookmarked) label = "Remove bookmark";
        set_rgb(cr, th->menu_text);
        cairo_move_to(cr, r->x + BUI_MENU_CHECK_W, base);
        cairo_show_text(cr, label);
        if (it->shortcut[0] != '\0') {
            cairo_text_extents_t te;
            cairo_text_extents(cr, it->shortcut, &te);
            cairo_set_source_rgba(cr, th->menu_text.r, th->menu_text.g, th->menu_text.b, BUI_MENU_DIM);
            cairo_move_to(cr, r->x + r->w - BUI_MENU_TEXT_PAD - te.x_advance, base);
            cairo_show_text(cr, it->shortcut);
        }
    }
    cairo_restore(cr);
}
