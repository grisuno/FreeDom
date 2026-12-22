/*
 * bui_select -- the open list of a <select>, of the page or of an extension's popup: its place, its
 * paint, the pointer and the keyboard (spec/select_menu.md). The rules live in select_menu; here
 * only the window's side of them.
 */
#define _GNU_SOURCE
#include "bui_shared.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define SEL_ROW_H   24.0
#define SEL_FONT    13.0
#define SEL_PAD     10.0
#define SEL_INDENT  14.0
#define SEL_MARGIN  4.0        /* kept free under the list */
#define SEL_TYPE_MS 1000u      /* letters typed closer than this look for one word */

struct sel_menu {
    char       *opts;          /* the control's, kept: the document may be rebuilt meanwhile */
    sm_opt     *rows;
    size_t      n, first;
    int         hot, current;
    int         panel;         /* the control is in the extension's popup */
    dom_node_id node;
    int         input;         /* index in w->inputs of a page's control */
    double      ax, ay, aw, ah;
    double      want_w;
    char        typed[32];
    size_t      typed_n;
    uint64_t    typed_ms;
};

size_t select_rows(const char *opts, sm_opt **out) {
    size_t n = sm_parse(opts, 1, NULL, 0);
    *out = n > 0 ? (sm_opt *)calloc(n, sizeof **out) : NULL;
    return *out != NULL ? sm_parse(opts, 1, *out, n) : 0;
}

void select_close(browser_window *w) {
    struct sel_menu *m = w->sel;
    w->sel = NULL;
    if (m == NULL) return;
    free(m->rows);
    free(m->opts);
    free(m);
}

static int box_of(const browser_window *w, const struct sel_menu *m, sm_box *b) {
    double top = toolbar_top(w) + UI_TOOLBAR_H;
    return sm_place(m->ax, m->ay, m->aw, m->ah, m->want_w, m->n, SEL_ROW_H,
                    0.0, top, (double)w->width, (double)w->height - top - SEL_MARGIN, b);
}

static void show_row(browser_window *w, int row) {
    struct sel_menu *m = w->sel;
    sm_box b;
    m->hot = row;
    if (box_of(w, m, &b) == 0) m->first = sm_scroll(&b, m->n, m->first, row);
    redraw(w);
}

/* Where the control of node is on the window; the pointer's place when the layout does not say. */
static void anchor_of(browser_window *w, dom_node_id node, double *x, double *y, double *bw, double *bh) {
    *x = w->ptr_x;
    *y = w->ptr_y;
    *bw = 0.0;
    *bh = 0.0;
    if (node == DOM_NODE_NONE || w->doc == NULL || w->cairo_surface == NULL) return;
    double top, h, cw = content_width(w);
    content_geometry(w, &top, &h);
    cairo_t *cr = cairo_create(w->cairo_surface);
    rc_layout own;
    int owned = 0;
    const rc_layout *L = hit_layout(cr, w, cw, h, &own, &owned);
    double scroll = hit_scroll(w, L, h);
    jg_table g;
    jg_init(&g);
    geom_from_layout(w, L, content_left(w), page_gutter(w), cw, scroll, &g);
    const jg_rect *r = jg_find(&g, node);
    if (r != NULL && r->w > 0 && r->h > 0) {
        *x = r->x;
        *y = top + r->y - scroll;
        *bw = r->w;
        *bh = r->h;
    }
    jg_free(&g);
    hit_layout_done(&own, owned);
    cairo_destroy(cr);
}

static void open_list(browser_window *w, const rd_block *b, int choice, int panel, double ax, double ay, double aw, double ah) {
    select_close(w);
    struct sel_menu *m = (struct sel_menu *)calloc(1, sizeof *m);
    if (m == NULL) return;
    m->opts = strdup(b->select_opts != NULL ? b->select_opts : "");
    m->n = m->opts != NULL ? select_rows(m->opts, &m->rows) : 0;
    m->hot = m->current = -1;
    m->panel = panel;
    m->node = b->node_id;
    m->input = -1;
    m->ax = ax; m->ay = ay; m->aw = aw; m->ah = ah;
    w->sel = m;
    sm_opt cur;
    if (sm_step(m->rows, m->n, -1, 1, 1) < 0 || w->cairo_surface == NULL) { select_close(w); return; }
    if (sm_current(m->opts, choice, &cur))
        for (size_t i = 0; i < m->n; ++i) if (m->rows[i].index == cur.index) m->current = (int)i;
    cairo_t *cr = cairo_create(w->cairo_surface);
    content_font(cr, SEL_FONT, 0, 0, CSS_FF_UNSET, 0);
    for (size_t i = 0; i < m->n; ++i) {
        double lw = measure_slice(cr, m->rows[i].label, m->rows[i].llen) + ((m->rows[i].flags & SM_IN_GROUP) ? SEL_INDENT : 0.0);
        m->want_w = fmax(m->want_w, lw + 2.0 * SEL_PAD);
    }
    cairo_destroy(cr);
    sm_box box;
    if (box_of(w, m, &box) != 0) { select_close(w); return; }
    show_row(w, m->current);
}

void select_open(browser_window *w, const rd_block *b) {
    double x, y, bw, bh;
    anchor_of(w, b->node_id, &x, &y, &bw, &bh);
    int input = -1;
    for (size_t i = 0; i < w->input_count; ++i) if (w->inputs[i].blk == b) input = (int)i;
    open_list(w, b, input >= 0 ? w->inputs[input].choice : -1, 0, x, y, bw, bh);
    if (w->sel != NULL) w->sel->input = input;
}

void select_open_panel(browser_window *w, const rd_block *b, double x, double y, double bw, double bh) {
    open_list(w, b, -1, 1, x, y, bw, bh);
}

int select_open_focused(browser_window *w, xkb_keysym_t sym) {
    if (w->live.focus_seen == 0 || w->sel != NULL
        || (sym != XKB_KEY_space && sym != XKB_KEY_Return && sym != XKB_KEY_Down && sym != XKB_KEY_Up)) return 0;
    for (size_t i = 0; i < w->input_count; ++i) {
        const rd_block *b = w->inputs[i].blk;
        if (b == NULL || b->input_type != PV_IN_SELECT || b->node_id + 1u != w->live.focus_seen) continue;
        select_open(w, b);
        return w->sel != NULL;
    }
    return 0;
}

/* The user took row: the page's own script changes the control and hears about it; without script
 * the window remembers the choice, and the form's submission reads it. */
static void pick(browser_window *w, int row) {
    struct sel_menu *m = w->sel;
    if (row < 0 || (size_t)row >= m->n || !sm_pickable(&m->rows[row])) return;
    int option = m->rows[row].index, panel = m->panel, input = m->input;
    dom_node_id node = m->node;
    select_close(w);
    redraw(w);
    if (panel) { ext_panel_select(w, node, option); return; }
    if (input >= 0 && (size_t)input < w->input_count && w->inputs[input].blk != NULL
        && w->inputs[input].blk->node_id == node && w->inputs[input].blk->input_type == PV_IN_SELECT)
        w->inputs[input].choice = option;
    if (node == DOM_NODE_NONE) return;
    iq_item it;
    iq_item_init(&it, IQ_EVENT, (int)node);
    (void)snprintf(it.type, sizeof it.type, "hostselect");
    it.key_code = option;
    input_post(w, &it);
}

int select_press(browser_window *w, double x, double y) {
    sm_box b;
    if (w->sel == NULL) return 0;
    w->sel_release = 1;                      /* the release that ends this press is the list's too */
    if (box_of(w, w->sel, &b) != 0 || x < b.x || x >= b.x + b.w || y < b.y || y >= b.y + b.h) {
        select_close(w);
        redraw(w);
        return 1;
    }
    pick(w, sm_row_at(&b, w->sel->n, w->sel->first, x, y));
    return 1;
}

int select_release(browser_window *w) {
    int mine = w->sel_release;
    w->sel_release = 0;
    return mine;
}

int select_motion(browser_window *w, double x, double y) {
    sm_box b;
    if (w->sel == NULL) return 0;
    if (box_of(w, w->sel, &b) != 0) return 1;
    int row = sm_row_at(&b, w->sel->n, w->sel->first, x, y);
    if (row >= 0 && row != w->sel->hot && sm_pickable(&w->sel->rows[row])) {
        w->sel->hot = row;
        redraw(w);
    }
    return 1;
}

int select_wheel(browser_window *w, double delta) {
    sm_box b;
    if (w->sel == NULL) return 0;
    if (box_of(w, w->sel, &b) != 0) return 1;
    double rows = delta / SEL_ROW_H;
    long step = lround(fabs(rows) < 1.0 ? copysign(1.0, rows) : rows);
    long first = (long)w->sel->first + step;
    w->sel->first = sm_scroll(&b, w->sel->n, first < 0 ? 0 : (size_t)first, -1);
    redraw(w);
    return 1;
}

static void type_ahead(browser_window *w, const char *utf8, size_t n) {
    struct sel_menu *m = w->sel;
    uint64_t now = now_ms();
    if (now - m->typed_ms > SEL_TYPE_MS) m->typed_n = 0;
    m->typed_ms = now;
    if (n >= sizeof m->typed - m->typed_n) return;
    int from = m->hot + (m->typed_n == 0 ? 1 : 0);        /* a new word looks past where it is */
    memcpy(m->typed + m->typed_n, utf8, n);
    m->typed_n += n;
    int row = sm_type(m->rows, m->n, from, m->typed, m->typed_n);
    if (row >= 0) show_row(w, row);
}

int select_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n) {
    struct sel_menu *m = w->sel;
    sm_box b;
    if (m == NULL) return 0;
    size_t page = (box_of(w, m, &b) == 0 && b.rows > 1) ? b.rows - 1 : 1;
    int end = (int)m->n;
    switch (sym) {
    case XKB_KEY_Escape:
    case XKB_KEY_Tab:
    case XKB_KEY_ISO_Left_Tab: select_close(w); redraw(w); break;
    case XKB_KEY_Return:
    case XKB_KEY_KP_Enter:     if (m->hot >= 0) pick(w, m->hot); else { select_close(w); redraw(w); } break;
    case XKB_KEY_Down:         show_row(w, sm_step(m->rows, m->n, m->hot, 1, 1)); break;
    case XKB_KEY_Up:           if (m->hot >= 0) show_row(w, sm_step(m->rows, m->n, m->hot, -1, 1)); break;
    case XKB_KEY_Page_Down:    show_row(w, sm_step(m->rows, m->n, m->hot, 1, page)); break;
    case XKB_KEY_Page_Up:      if (m->hot >= 0) show_row(w, sm_step(m->rows, m->n, m->hot, -1, page)); break;
    case XKB_KEY_Home:         show_row(w, sm_step(m->rows, m->n, -1, 1, 1)); break;
    case XKB_KEY_End:          show_row(w, sm_step(m->rows, m->n, end, -1, 1)); break;
    default:
        if (n > 0 && (unsigned char)utf8[0] >= 0x20 && utf8[0] != 0x7f) type_ahead(w, utf8, (size_t)n);
        break;
    }
    return 1;
}

void select_paint(cairo_t *cr, browser_window *w) {
    const struct sel_menu *m = w->sel;
    sm_box b;
    if (m == NULL || box_of(w, m, &b) != 0) return;
    const ui_theme *th = &w->theme;
    size_t first = sm_scroll(&b, m->n, m->first, -1);
    cairo_save(cr);
    cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, 0.18);
    cairo_rectangle(cr, b.x + 1.0, b.y + 2.0, b.w + 1.0, b.h + 1.0);
    cairo_fill(cr);
    cairo_rectangle(cr, b.x, b.y, b.w, b.h);
    cairo_clip(cr);
    set_rgb(cr, th->content_bg);
    cairo_paint(cr);
    content_font(cr, SEL_FONT, 0, 0, CSS_FF_UNSET, 0);
    cairo_font_extents_t fe;
    cairo_font_extents(cr, &fe);
    for (size_t i = first; i < first + b.rows && i < m->n; ++i) {
        const sm_opt *o = &m->rows[i];
        double y = b.y + b.row_h * (double)(i - first);
        ui_rgb ink = th->text;
        if ((int)i == m->hot) {
            cairo_set_source_rgb(cr, 0.0, 0.376, 0.875);
            cairo_rectangle(cr, b.x, y, b.w, b.row_h);
            cairo_fill(cr);
            ink = (ui_rgb){ 1.0, 1.0, 1.0 };
        }
        cairo_set_source_rgba(cr, ink.r, ink.g, ink.b, (o->flags & (SM_DISABLED | SM_GROUP)) ? 0.55 : 1.0);
        draw_slice(cr, b.x + SEL_PAD + ((o->flags & SM_IN_GROUP) ? SEL_INDENT : 0.0),
                   y + (b.row_h + fe.ascent - fe.descent) / 2.0, o->label, o->llen);
    }
    double ty, thumb;
    if (m->n > b.rows
        && isc_thumb(b.h, b.h, b.row_h * (double)(m->n - b.rows), b.row_h * (double)first, &ty, &thumb)) {
        set_rgb(cr, th->scrollbar_thumb);
        cairo_rectangle(cr, b.x + b.w - 7.0, b.y + ty, 5.0, thumb);
        cairo_fill(cr);
    }
    set_rgb(cr, th->input_border);
    cairo_set_line_width(cr, 1.0);
    cairo_rectangle(cr, b.x + 0.5, b.y + 0.5, b.w - 1.0, b.h - 1.0);
    cairo_stroke(cr);
    cairo_restore(cr);
}
