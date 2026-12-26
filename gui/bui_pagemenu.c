/*
 * bui_pagemenu -- the right-click menu: what is under the pointer, the page's say in it, its paint
 * and what each row does (spec/page_menu.md). The rows and their geometry live in page_menu.
 */
#define _GNU_SOURCE
#include "bui_shared.h"
#include "data_url.h"
#include "page_menu.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define PMU_FONT      13.0
#define PMU_PAD       12.0
#define PMU_CHECK_W   20.0
#define PMU_INDENT    14.0
#define PMU_MIN_W     220.0
#define PMU_MAX_W     440.0
#define PMU_EXT_ROWS  32u

struct page_menu {
    dom_node_id node;                  /* the element under the pointer (Inspect Element) */
    int      open;              /* 0: the page has not answered its contextmenu yet */
    uint64_t due;               /* ...and at this time it opens anyway */
    double   x, y, w;
    pm_row   rows[PM_MAX_ROWS];
    size_t   n;
    int      hot;
    int      field;             /* the page's text control under the pointer has the keyboard */
    char    *link, *image, *selection, *page;       /* copies: the document may change under the menu */
    cairo_surface_t *pixels;    /* the picture under the pointer, decoded, or NULL */
    unsigned on;                /* XU_* */
};

void pagemenu_close(browser_window *w) {
    struct page_menu *m = w->pmenu;
    w->pmenu = NULL;
    if (m == NULL) return;
    free(m->link);
    free(m->image);
    free(m->selection);
    free(m->page);
    if (m->pixels != NULL) cairo_surface_destroy(m->pixels);
    free(m);
}

static xu_ctx click_of(const struct page_menu *m) {
    return (xu_ctx){ .on = m->on, .page_url = m->page, .link_url = m->link, .src_url = m->image, .selection = m->selection };
}

/* The rows of m, those of the extensions included (only: that one's alone, for its button). */
static void fill(browser_window *w, struct page_menu *m, pm_ctx *c, size_t only) {
    size_t nx = 0, count = w->webext != NULL ? wxs_count(w->webext) : 0;
    if (count > XA_MAX_EXTS) count = XA_MAX_EXTS;
    pm_ext *x = (pm_ext *)calloc(count + 1, sizeof *x);
    xu_row *r = (xu_row *)calloc((count + 1) * PMU_EXT_ROWS, sizeof *r);
    xu_ctx on = click_of(m);
    for (size_t e = 0; x != NULL && r != NULL && w->xapi != NULL && e < count; ++e) {
        if (only != (size_t)-1 && e != only) continue;
        xu_row *mine = r + e * PMU_EXT_ROWS;
        size_t n = xa_menu_rows(w->xapi, (uint16_t)e, &on, mine, PMU_EXT_ROWS);
        if (n > 0) x[nx++] = (pm_ext){ (int)e, wxs_name(w->webext, e), mine, n };
    }
    double top = toolbar_top(w);
    m->n = pm_build(c, x, nx, (double)w->height - top, m->rows, PM_MAX_ROWS);
    free(r);
    free(x);
    m->hot = -1;
    m->w = PMU_MIN_W;
    if (w->cairo_surface == NULL) return;
    cairo_t *cr = cairo_create(w->cairo_surface);
    content_font(cr, PMU_FONT, 0, 0, CSS_FF_UNSET, 0);
    for (size_t i = 0; i < m->n; ++i) {
        const pm_row *p = &m->rows[i];
        double kw = p->keys[0] != '\0' ? measure_slice(cr, p->keys, strlen(p->keys)) + 24.0 : 0.0;
        m->w = fmax(m->w, 2.0 * PMU_PAD + PMU_CHECK_W + PMU_INDENT * p->depth + measure_slice(cr, p->label, strlen(p->label)) + kw);
    }
    m->w = fmin(m->w, PMU_MAX_W);
    cairo_destroy(cr);
}

static void place(const browser_window *w, const struct page_menu *m, pm_box *b) {
    double top = toolbar_top(w);
    pm_place(m->x, m->y, m->w, m->rows, m->n, 0.0, top, (double)w->width, (double)w->height - top, b);
}

/* Where a click on href would go, or href itself when that is nowhere. */
static char *link_address(const browser_window *w, const char *href) {
    ln_result r;
    if (href == NULL) return NULL;
    if (ln_resolve(browser_current_url(&w->bs), href, &r) != LN_OK || r.action != LN_NAVIGATE) return strdup(href);
    char to[LN_MAX_TARGET + LN_MAX_FRAGMENT + 1];
    int n = snprintf(to, sizeof to, r.fragment[0] != '\0' ? "%s#%s" : "%s%s", r.target, r.fragment);
    return n > 0 && (size_t)n < sizeof to ? strdup(to) : NULL;
}

static char *image_address(const browser_window *w, const char *src) {
    char to[URL_MAX_LEN + 1];
    if (src == NULL || du_is_data_url(src)) return src != NULL ? strdup(src) : NULL;
    int ok = url_resolve_page(w->cur_top, src, to, sizeof to) == URL_OK || url_resolve_file(w->cur_top, src, to, sizeof to) == URL_OK;
    return ok ? strdup(to) : NULL;
}

static int fetchable(const char *url) { return url != NULL && strncmp(url, "https://", 8) == 0; }

void field_focus(browser_window *w, const rd_block *ctl, dom_node_id was) {
    for (size_t i = 0; i < w->input_count; ++i) {
        if (w->inputs[i].blk != ctl) continue;
        if (was != ctl->node_id && was != DOM_NODE_NONE) dispatch_js_event(w, was, "blur", NULL, 0, NULL);
        w->focused_input = (int)i;
        dispatch_js_event(w, ctl->node_id, "focus", NULL, 0, NULL);
        return;
    }
}

/* A right-button event for the page; the point is in window pixels. */
static void tell_page(browser_window *w, dom_node_id node, const char *type, double x, double y) {
    double top, h;
    content_geometry(w, &top, &h);
    iq_item it;
    iq_item_init(&it, IQ_MOUSE, (int)node);
    (void)snprintf(it.type, sizeof it.type, "%s", type);
    it.x = (int)x;
    it.y = (int)y - (int)lround(top);
    it.button = 2;
    input_post(w, &it);
}

static int page_hears(const browser_window *w) { return w->caps.js && w->live.tab_worker != NULL; }

/* The menu of the toolbar: an extension's button, or the address bar. */
static void open_chrome(browser_window *w, struct page_menu *m) {
    chl_layout cl = chrome_of(w);
    int k = -1;
    chl_part part = chl_hit(&cl, m->x, m->y, &k);
    pm_ctx c = { 0 };
    size_t only = (size_t)-1;
    if (part == CHL_PART_ACTION && k >= 0) {
        only = action_ext(w, k);
        c.action = 1;
        m->on = XU_ACTION;
    } else if (part == CHL_PART_URL) {
        if (!w->url_bar_focused) browser_url_bar_select_all(&w->bs);
        w->url_bar_focused = 1;
        w->focused_input = -1;
        c.editable = c.can_select_all = 1;
        c.can_cut = browser_url_bar_selection(&w->bs, NULL, NULL);
        c.can_copy = w->bs.url_bar_len > 0;
    }
    if (c.editable || (c.action && only != (size_t)-1)) {
        fill(w, m, &c, c.editable ? (size_t)XA_MAX_EXTS : only);
        m->open = 1;
    } else {
        pagemenu_close(w);
    }
}

void pagemenu_open(browser_window *w, double x, double y, int force) {
    pagemenu_close(w);
    select_close(w);
    w->menu_open = 0;
    if (w->site_panel_open || star_shown(w) || ext_panel_action(w) >= 0) return;     /* they have the pointer */
    struct page_menu *m = (struct page_menu *)calloc(1, sizeof *m);
    if (m == NULL) return;
    w->pmenu = m;
    m->x = x;
    m->y = y;
    const char *at = w->cur_top != NULL ? w->cur_top : browser_current_url(&w->bs);
    m->page = at != NULL ? strdup(at) : NULL;
    redraw(w);
    if (y < toolbar_top(w) + UI_TOOLBAR_H) { open_chrome(w, m); return; }
    if (panel_shown(w) || fip_hot_at(w, x, y) != CHL_FIND_NONE) { pagemenu_close(w); return; }

    const rd_block *ctl = input_at_point(w, x, y), *img = image_at_point(w, x, y);
    dom_node_id node = ctl != NULL ? ctl->node_id : event_node_at(w, x, y);
    pm_ctx c = { 0 };
    m->link = link_address(w, link_at_point(w, x, y));
    m->image = img != NULL ? image_address(w, img->href) : NULL;
    if (ctl != NULL && input_is_editable(ctl->input_type)) {
        dom_node_id was = DOM_NODE_NONE;
        if (w->focused_input >= 0 && (size_t)w->focused_input < w->input_count && w->inputs[w->focused_input].blk != NULL)
            was = w->inputs[w->focused_input].blk->node_id;
        w->url_bar_focused = 0;
        field_focus(w, ctl, was);
        m->field = w->focused_input >= 0;
        c.editable = m->field;
        char *picked = m->field ? field_selected(w) : NULL;
        c.can_copy = picked != NULL;
        c.can_cut = picked != NULL && ctl->ctl_lock == 0;
        c.can_select_all = m->field;
        free(picked);
    }
    const char *sel = c.editable ? NULL : textsel_text(w, NULL);
    m->selection = sel != NULL ? strdup(sel) : NULL;
    m->on = (m->link != NULL ? (unsigned)XU_LINK : 0u) | (m->image != NULL ? (unsigned)XU_IMAGE : 0u)
          | (m->selection != NULL ? (unsigned)XU_SELECTION : 0u) | (c.editable ? (unsigned)XU_EDITABLE : 0u);
    c.link = m->link != NULL;
    c.image = m->image != NULL;
    c.link_fetchable = fetchable(m->link);
    c.image_fetchable = fetchable(m->image);
    const ui_image *shown = img != NULL ? find_image(w, img->href) : NULL;
    if (shown != NULL && shown->surface != NULL) m->pixels = cairo_surface_reference(shown->surface);
    c.image_pixels = m->pixels != NULL;
    c.selection = m->selection;
    c.engine = url_search_engine_name((url_search_engine)w->prefs.search_engine);
    c.can_back = browser_can_back(&w->bs);
    c.can_forward = browser_can_forward(&w->bs);
    int star = bookmark_star_state(w);
    c.bookmarkable = star != 0;
    c.bookmarked = star == 2;
    m->node = node;
    c.element = node != DOM_NODE_NONE && node != DOM_NODE_PAGE;
    fill(w, m, &c, (size_t)-1);

    if (!page_hears(w) || node == DOM_NODE_NONE) { m->open = 1; return; }
    m->open = force;
    m->due = now_ms() + FC_KEY_RESPONSE_MS;
    w->pm_node = node;
    tell_page(w, node, IQ_T_DOWN, x, y);
    if (!force) tell_page(w, node, "contextmenu", x, y);
}

void pagemenu_release(browser_window *w, double x, double y) {
    dom_node_id node = w->pm_node;
    w->pm_node = DOM_NODE_NONE;
    if (node == DOM_NODE_NONE || !page_hears(w)) return;
    if (y >= toolbar_top(w) + UI_TOOLBAR_H) tell_page(w, node, IQ_T_UP ",auxclick", x, y);
}

void pagemenu_allowed(browser_window *w, int prevented) {
    if (w->pmenu == NULL || w->pmenu->open) return;
    if (prevented) pagemenu_close(w);
    else w->pmenu->open = 1;
    redraw(w);
}

int pagemenu_step(browser_window *w, uint64_t now) {
    if (w->pmenu == NULL || w->pmenu->open) return -1;
    if (now < w->pmenu->due) return (int)(w->pmenu->due - now);
    pagemenu_allowed(w, 0);
    return -1;
}

static void search_for(browser_window *w, const char *text) {
    char q[1024], to[URL_MAX_LEN + 1];
    size_t n = 0;
    for (; text[n] != '\0' && n + 1 < sizeof q; ++n) q[n] = (unsigned char)text[n] < 0x20 ? ' ' : text[n];
    while (text[n] != '\0' && n > 0 && ((unsigned char)text[n] & 0xC0u) == 0x80u) --n;
    q[n] = '\0';
    if (url_search_url(q, (url_search_engine)w->prefs.search_engine, to, sizeof to) == URL_OK) tab_new(w, to);
}

static void take(browser_window *w, int row) {
    struct page_menu *m = w->pmenu;
    if (row < 0 || (size_t)row >= m->n || !pm_takes(&m->rows[row])) return;
    pm_row r = m->rows[row];
    w->pmenu = NULL;                   /* an action may replace the document, which closes the menu */
    xu_ctx c = click_of(m);
    switch (r.action) {
    case PM_OPEN_LINK:   open_link_background(w, m->link); break;
    case PM_SAVE_LINK:   save_url_as(w, m->link); break;
    case PM_COPY_LINK:   clipboard_set(w, m->link); break;
    case PM_OPEN_IMAGE:  open_link_background(w, m->image); break;
    case PM_SAVE_IMAGE:
        if (fetchable(m->image)) save_url_as(w, m->image);
        else image_save_png(w, m->pixels);
        break;
    case PM_COPY_PIXELS: clipboard_set_image(w, m->pixels); break;
    case PM_COPY_IMAGE:  clipboard_set(w, m->image); break;
    case PM_COPY:        clipboard_copy(w); break;
    case PM_CUT:         clipboard_cut(w); break;
    case PM_PASTE:       clipboard_paste(w); break;
    case PM_SEARCH:      search_for(w, m->selection); break;
    case PM_SELECT_ALL:  if (w->url_bar_focused) browser_url_bar_select_all(&w->bs);
                         else if (field_focused(w) != NULL) field_select_all(w);
                         else textsel_all(w);
                         break;
    case PM_BACK:        history_step(w, -1); break;
    case PM_FORWARD:     history_step(w, 1); break;
    case PM_RELOAD:      load_current(w); break;
    case PM_BOOKMARK:    star_open(w); break;
    case PM_SAVE_PAGE:   save_current_page(w); break;
    case PM_SAVE_PDF:    export_pdf(w); break;
    case PM_EXTENSION:   ext_menu_clicked(w, (size_t)r.ext, r.id, &c); break;
    case PM_MANAGE_EXTENSIONS: open_internal(w, "about:addons"); break;
    case PM_CONSOLE:     freebug_show(w); break;
    case PM_INSPECT:     freebug_inspect(w, m->node, m->x, m->y); break;
    case PM_SEPARATOR: case PM_HEADING: default: break;
    }
    struct page_menu *other = w->pmenu;
    w->pmenu = m;
    pagemenu_close(w);
    w->pmenu = other;
    redraw(w);
}

int pagemenu_shown(const browser_window *w) { return w->pmenu != NULL && w->pmenu->open; }

int pagemenu_press(browser_window *w, double x, double y) {
    struct page_menu *m = w->pmenu;
    if (m == NULL) return 0;
    if (!m->open) { pagemenu_close(w); return 0; }
    w->sel_release = 1;                /* the release that ends this press is the menu's too */
    pm_box b;
    place(w, m, &b);
    if (x < b.x || x >= b.x + b.w || y < b.y || y >= b.y + b.h) pagemenu_close(w);
    else take(w, pm_row_at(&b, m->rows, m->n, x, y));
    redraw(w);
    return 1;
}

int pagemenu_motion(browser_window *w, double x, double y) {
    struct page_menu *m = w->pmenu;
    if (m == NULL || !m->open) return 0;
    pm_box b;
    place(w, m, &b);
    int row = pm_row_at(&b, m->rows, m->n, x, y);
    if (row >= 0 && row != m->hot) { m->hot = row; redraw(w); }
    return 1;
}

int pagemenu_key(browser_window *w, xkb_keysym_t sym) {
    struct page_menu *m = w->pmenu;
    if (m == NULL || !m->open) return 0;
    switch (sym) {
    case XKB_KEY_Down:     m->hot = pm_step(m->rows, m->n, m->hot, 1); break;
    case XKB_KEY_Up:       m->hot = pm_step(m->rows, m->n, m->hot, -1); break;
    case XKB_KEY_Home:     m->hot = pm_step(m->rows, m->n, -1, 1); break;
    case XKB_KEY_End:      m->hot = pm_step(m->rows, m->n, -1, -1); break;
    case XKB_KEY_Return:
    case XKB_KEY_KP_Enter: take(w, m->hot); break;
    case XKB_KEY_Shift_L: case XKB_KEY_Shift_R: case XKB_KEY_Control_L: case XKB_KEY_Control_R:
    case XKB_KEY_Alt_L:   case XKB_KEY_Alt_R:   case XKB_KEY_Super_L:   case XKB_KEY_Super_R: return 1;
    default:               pagemenu_close(w); break;
    }
    redraw(w);
    return 1;
}

void pagemenu_paint(cairo_t *cr, browser_window *w) {
    const struct page_menu *m = w->pmenu;
    if (m == NULL || !m->open || m->n == 0) return;
    const ui_theme *th = &w->theme;
    pm_box b;
    place(w, m, &b);
    cairo_save(cr);
    cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, 0.20);
    cairo_rectangle(cr, b.x + 2.0, b.y + 3.0, b.w, b.h);
    cairo_fill(cr);
    cairo_rectangle(cr, b.x, b.y, b.w, b.h);
    cairo_clip(cr);
    set_rgb(cr, th->content_bg);
    cairo_paint(cr);
    content_font(cr, PMU_FONT, 0, 0, CSS_FF_UNSET, 0);
    cairo_font_extents_t fe;
    cairo_font_extents(cr, &fe);
    for (size_t i = 0; i < m->n; ++i) {
        const pm_row *r = &m->rows[i];
        double y = pm_row_y(&b, m->rows, m->n, i), base = y + (b.row_h + fe.ascent - fe.descent) / 2.0;
        if (r->action == PM_SEPARATOR) {
            set_rgb(cr, th->input_border);
            cairo_rectangle(cr, b.x + 8.0, y + floor(PM_SEP_H / 2.0), b.w - 16.0, 1.0);
            cairo_fill(cr);
            continue;
        }
        ui_rgb ink = th->text;
        if ((int)i == m->hot) {
            cairo_set_source_rgb(cr, 0.0, 0.376, 0.875);
            cairo_rectangle(cr, b.x + 4.0, y, b.w - 8.0, b.row_h);
            cairo_fill(cr);
            ink = (ui_rgb){ 1.0, 1.0, 1.0 };
        }
        cairo_set_source_rgba(cr, ink.r, ink.g, ink.b, pm_takes(r) ? 1.0 : 0.5);
        if (r->checked) {
            double cx = b.x + PMU_PAD, cy = y + b.row_h / 2.0;
            cairo_set_line_width(cr, 1.6);
            cairo_move_to(cr, cx, cy);
            cairo_line_to(cr, cx + 3.5, cy + 3.5);
            cairo_line_to(cr, cx + 10.0, cy - 4.0);
            cairo_stroke(cr);
        }
        double kw = r->keys[0] != '\0' ? measure_slice(cr, r->keys, strlen(r->keys)) : 0.0;
        double lx = b.x + PMU_PAD + PMU_CHECK_W + PMU_INDENT * r->depth, right = b.x + b.w - PMU_PAD;
        cairo_save(cr);
        cairo_rectangle(cr, lx, y, right - lx - (kw > 0.0 ? kw + 12.0 : 0.0), b.row_h);
        cairo_clip(cr);
        draw_slice(cr, lx, base, r->label, strlen(r->label));
        cairo_restore(cr);
        if (kw > 0.0) {
            cairo_set_source_rgba(cr, ink.r, ink.g, ink.b, (int)i == m->hot ? 0.85 : 0.5);
            draw_slice(cr, right - kw, base, r->keys, strlen(r->keys));
        }
    }
    set_rgb(cr, th->input_border);
    cairo_set_line_width(cr, 1.0);
    cairo_rectangle(cr, b.x + 0.5, b.y + 0.5, b.w - 1.0, b.h - 1.0);
    cairo_stroke(cr);
    cairo_restore(cr);
}
