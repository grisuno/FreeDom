/*
 * bui_panel -- what the browser's own panels share (settings, bookmarks, the panel under the star):
 * painting the items their pure layouts emit, the caret and keys of their fields, and which of them
 * the window's pointer and keyboard go to.
 */

#define _GNU_SOURCE

#include "bui_shared.h"

#include <math.h>

#include "utf8_step.h"

#define SET_RADIUS   9.0
#define SET_CTL_R    6.0
#define SET_DIM      0.62
#define SET_CARET_W  1.4
#define SET_FIELD_PAD 10.0
#define SET_PI       3.14159265358979323846

/* --- text --- */

static const double FONT_PX[STP_FONT_COUNT] = { 14.0, 12.5, 24.0, 15.5 };

static void use_font(cairo_t *cr, stp_font f) {
    bui_chrome_font(cr, FONT_PX[f]);
    if (f == STP_FONT_H1 || f == STP_FONT_H2)
        cairo_select_font_face(cr, BUI_CHROME_FONT, CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
}

static double advance(cairo_t *cr, const char *s, size_t n) {
    char buf[512];
    if (n >= sizeof buf) n = sizeof buf - 1;
    while (n > 0 && u8_cont(s[n])) --n;      /* never measure half a character */
    memcpy(buf, s, n);
    buf[n] = '\0';
    cairo_text_extents_t te;
    cairo_text_extents(cr, buf, &te);
    return te.x_advance;
}

double panel_measure(void *ctx, const char *s, size_t n, stp_font f) {
    cairo_t *cr = (cairo_t *)ctx;
    use_font(cr, f);
    return advance(cr, s, n);
}

/* --- fields and pointer --- */

#define DOT "\xE2\x80\xA2"             /* what a secret field shows for each character */

/* Width of the first n bytes of f's text, as it is shown. */
static double field_advance(cairo_t *cr, const tf_field *f, size_t n) {
    if (!f->secret) return advance(cr, tf_text(f), n);
    size_t chars = 0;
    for (size_t i = 0; i < n; ++i) chars += !u8_cont(tf_text(f)[i]);
    return (double)chars * advance(cr, DOT, sizeof DOT - 1);
}

static void show_field_text(cairo_t *cr, const tf_field *f) {
    if (!f->secret) { cairo_show_text(cr, tf_text(f)); return; }
    char dots[TF_SECRET_MAX * (sizeof DOT - 1) + 1];
    size_t k = 0;
    for (size_t i = 0; i < tf_len(f) && i < TF_SECRET_MAX; ++i)
        if (!u8_cont(tf_text(f)[i])) { memcpy(dots + k, DOT, sizeof DOT - 1); k += sizeof DOT - 1; }
    dots[k] = '\0';
    cairo_show_text(cr, dots);
}

/* Offset of field f's text so that its caret is inside room px. */
static double field_shift(cairo_t *cr, const tf_field *f, double room) {
    double at = field_advance(cr, f, tf_cursor(f));
    return at > room ? at - room : 0.0;
}

void panel_focus(panel_ui *p, int act, int arg, int ring) {
    p->focus = act;
    p->focus_arg = arg;
    p->focus_ring = ring;
}

void panel_caret(browser_window *w, panel_ui *p, const stp_item *it, double x) {
    tf_field *f = &p->field[it->arg];
    int had = p->focus == it->act && p->focus_arg == it->arg;
    cairo_t *cr = cairo_create(w->cairo_surface);
    use_font(cr, STP_FONT_BODY);
    double px = x - it->r.x - SET_FIELD_PAD + (had ? field_shift(cr, f, it->r.w - 2.0 * SET_FIELD_PAD) : 0.0);
    size_t len = tf_len(f), at = 0;
    while (at < len) {
        size_t nx = u8_next(tf_text(f), len, at);
        double mid = (field_advance(cr, f, at) + field_advance(cr, f, nx)) / 2.0;
        if (px < mid) break;
        at = nx;
    }
    cairo_destroy(cr);
    f->cursor = f->anchor = at;
    panel_focus(p, it->act, it->arg, 0);
}

int panel_point(browser_window *w, panel_ui *p, const stp_item *it) {
    int act = it != NULL ? it->act : 0, arg = it != NULL ? it->arg : 0;
    if (act != p->hot || arg != p->hot_arg) { p->hot = act; p->hot_arg = arg; redraw(w); }
    return act == 0 ? CSS_CUR_DEFAULT : it->kind == STP_K_FIELD ? CSS_CUR_TEXT : CSS_CUR_POINTER;
}

int panel_edit(tf_field *f, xkb_keysym_t sym, const char *utf8, int n) {
    switch (sym) {
        case XKB_KEY_BackSpace: tf_backspace(f); return 2;
        case XKB_KEY_Delete: case XKB_KEY_KP_Delete: tf_delete(f); return 2;
        case XKB_KEY_Left:  tf_move(f, -1); return 1;
        case XKB_KEY_Right: tf_move(f, 1); return 1;
        case XKB_KEY_Home:  tf_home(f); return 1;
        case XKB_KEY_End:   tf_end(f); return 1;
        default: break;
    }
    if (n <= 0 || (unsigned char)utf8[0] < 0x20 || utf8[0] == 0x7f) return 0;
    for (int i = 0; i < n; ++i) (void)tf_insert(f, utf8[i]);
    return 2;
}

void panel_reveal(browser_window *w, const panel_ui *p, const stp_layout *l) {
    double top, h;
    content_geometry(w, &top, &h);
    int i = stp_find(l, p->focus, p->focus_arg);
    if (i < 0 || l->it[i].fixed) return;
    const stp_rect *r = &l->it[i].r;
    if (r->y < 16.0) w->scroll += r->y - 16.0;
    else if (r->y + r->h > h - 16.0) w->scroll += r->y + r->h - (h - 16.0);
    if (w->scroll < 0.0) w->scroll = 0.0;
}

/* --- painting --- */

static void ink(cairo_t *cr, ui_rgb c, double a) { cairo_set_source_rgba(cr, c.r, c.g, c.b, a); }

/* Wrapped text from the top of a row; returns the y after its last line. */
static double draw_text(cairo_t *cr, const char *s, double x, double y, double w, stp_font f) {
    size_t len;
    while (s != NULL && *s != '\0') {
        size_t adv = stp_wrap(s, w, f, panel_measure, cr, &len);
        char line[512];
        if (len >= sizeof line) len = sizeof line - 1;
        memcpy(line, s, len);
        line[len] = '\0';
        use_font(cr, f);
        cairo_font_extents_t fe;
        cairo_font_extents(cr, &fe);
        cairo_move_to(cr, x, y + (stp_line_h(f) + fe.ascent - fe.descent) / 2.0);
        cairo_show_text(cr, line);
        y += stp_line_h(f);
        s += adv;
    }
    return y;
}

/* One line, vertically centred in r; `align` 0 left, 1 centre, 2 right. */
static void draw_label(cairo_t *cr, const char *s, stp_rect r, stp_font f, int align) {
    if (s == NULL) return;
    use_font(cr, f);
    cairo_font_extents_t fe;
    cairo_font_extents(cr, &fe);
    double tw = align != 0 ? advance(cr, s, strlen(s)) : 0.0;
    double x = r.x + (align == 1 ? (r.w - tw) / 2.0 : align == 2 ? r.w - tw : 0.0);
    cairo_save(cr);
    cairo_rectangle(cr, r.x, r.y, r.w, r.h);
    cairo_clip(cr);
    cairo_move_to(cr, x, r.y + (r.h + fe.ascent - fe.descent) / 2.0);
    cairo_show_text(cr, s);
    cairo_restore(cr);
}

static void check_mark(cairo_t *cr, double x, double cy) {
    cairo_new_path(cr);
    cairo_set_line_width(cr, 2.0);
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
    cairo_set_line_join(cr, CAIRO_LINE_JOIN_ROUND);
    cairo_move_to(cr, x, cy);
    cairo_line_to(cr, x + 4.0, cy + 4.0);
    cairo_line_to(cr, x + 12.0, cy - 5.0);
    cairo_stroke(cr);
}

/* An 18 px line icon, centred at (x, y). */
static void line_icon(cairo_t *cr, int c, double x, double y) {
    cairo_set_line_width(cr, 1.5);
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
    cairo_set_line_join(cr, CAIRO_LINE_JOIN_ROUND);
    cairo_new_path(cr);
    switch (c) {
        case STP_CAT_GENERAL:                                    /* sliders */
            for (int i = -1; i <= 1; ++i) {
                double ly = y + 5.5 * (double)i, kx = x + (i == 0 ? 3.5 : -3.0);
                cairo_move_to(cr, x - 8.0, ly); cairo_line_to(cr, kx - 2.0, ly);
                cairo_move_to(cr, kx + 2.0, ly); cairo_line_to(cr, x + 8.0, ly);
                cairo_new_sub_path(cr); cairo_arc(cr, kx, ly, 2.0, 0, 2.0 * SET_PI);
            }
            break;
        case STP_CAT_SITES:                                      /* globe */
            cairo_arc(cr, x, y, 8.0, 0, 2.0 * SET_PI);
            cairo_move_to(cr, x - 8.0, y); cairo_line_to(cr, x + 8.0, y);
            cairo_move_to(cr, x, y - 8.0); cairo_curve_to(cr, x + 5.0, y - 3.0, x + 5.0, y + 3.0, x, y + 8.0);
            cairo_curve_to(cr, x - 5.0, y + 3.0, x - 5.0, y - 3.0, x, y - 8.0);
            break;
        case STP_CAT_PRIVACY:                                    /* shield */
            cairo_move_to(cr, x, y - 8.5);
            cairo_line_to(cr, x + 7.0, y - 6.0);
            cairo_curve_to(cr, x + 7.0, y + 2.0, x + 5.0, y + 6.0, x, y + 8.5);
            cairo_curve_to(cr, x - 5.0, y + 6.0, x - 7.0, y + 2.0, x - 7.0, y - 6.0);
            cairo_close_path(cr);
            break;
        case STP_CAT_NETWORK:                                    /* linked nodes */
            cairo_arc(cr, x, y - 5.5, 2.5, 0, 2.0 * SET_PI);
            cairo_new_sub_path(cr); cairo_arc(cr, x - 5.5, y + 5.0, 2.5, 0, 2.0 * SET_PI);
            cairo_new_sub_path(cr); cairo_arc(cr, x + 5.5, y + 5.0, 2.5, 0, 2.0 * SET_PI);
            cairo_move_to(cr, x - 1.3, y - 3.2); cairo_line_to(cr, x - 4.2, y + 2.8);
            cairo_move_to(cr, x + 1.3, y - 3.2); cairo_line_to(cr, x + 4.2, y + 2.8);
            break;
        case STP_CAT_IDENTITY:                                   /* person */
            cairo_arc(cr, x, y - 4.0, 3.8, 0, 2.0 * SET_PI);
            cairo_new_sub_path(cr);
            cairo_arc(cr, x, y + 9.0, 7.5, SET_PI * 1.08, SET_PI * 1.92);
            break;
        case STP_CAT_EXTENSIONS:                                 /* blocks */
            for (int i = 0; i < 3; ++i) cairo_rectangle(cr, x - 7.5 + (i == 1 ? 8.5 : 0.0), y - 7.5 + (i > 0 ? 8.5 : 0.0), 6.5, 6.5);
            cairo_move_to(cr, x + 4.2, y - 7.5); cairo_line_to(cr, x + 4.2, y - 1.0);
            cairo_move_to(cr, x + 1.0, y - 4.2); cairo_line_to(cr, x + 7.5, y - 4.2);
            break;
        case STP_ICON_STAR:
            for (int i = 0; i < 10; ++i) {
                double a = SET_PI * ((double)i / 5.0 - 0.5), d = i % 2 ? 3.6 : 8.5;
                cairo_line_to(cr, x + d * cos(a), y + d * sin(a));
            }
            cairo_close_path(cr);
            break;
        case STP_ICON_CLOCK:
            cairo_arc(cr, x, y, 8.0, 0, 2.0 * SET_PI);
            cairo_move_to(cr, x, y - 4.5); cairo_line_to(cr, x, y); cairo_line_to(cr, x + 3.5, y + 2.0);
            break;
        case STP_ICON_FOLDER:
            cairo_move_to(cr, x - 8.0, y + 6.0); cairo_line_to(cr, x - 8.0, y - 6.0); cairo_line_to(cr, x - 2.5, y - 6.0);
            cairo_line_to(cr, x - 0.5, y - 3.5); cairo_line_to(cr, x + 8.0, y - 3.5); cairo_line_to(cr, x + 8.0, y + 6.0);
            cairo_close_path(cr);
            break;
        case STP_ICON_PAGE:
            cairo_move_to(cr, x - 5.5, y - 7.5); cairo_line_to(cr, x + 1.5, y - 7.5); cairo_line_to(cr, x + 5.5, y - 3.5);
            cairo_line_to(cr, x + 5.5, y + 7.5); cairo_line_to(cr, x - 5.5, y + 7.5);
            cairo_close_path(cr);
            break;
        case STP_ICON_EDIT:                                      /* pencil */
            cairo_move_to(cr, x - 6.5, y + 6.5); cairo_line_to(cr, x - 5.5, y + 2.5); cairo_line_to(cr, x + 3.5, y - 6.5);
            cairo_line_to(cr, x + 6.5, y - 3.5); cairo_line_to(cr, x - 2.5, y + 5.5);
            cairo_close_path(cr);
            break;
        case STP_ICON_UP:
            cairo_move_to(cr, x, y + 6.0); cairo_line_to(cr, x, y - 6.0);
            cairo_move_to(cr, x - 4.5, y - 1.5); cairo_line_to(cr, x, y - 6.0); cairo_line_to(cr, x + 4.5, y - 1.5);
            break;
        default:                                                 /* information */
            cairo_arc(cr, x, y, 8.0, 0, 2.0 * SET_PI);
            cairo_move_to(cr, x, y - 0.5); cairo_line_to(cr, x, y + 4.0);
            cairo_move_to(cr, x, y - 4.0); cairo_line_to(cr, x, y - 3.9);
            break;
    }
    cairo_stroke(cr);
}

static void paint_field(cairo_t *cr, const browser_window *w, const panel_ui *p, const stp_item *it) {
    const ui_theme *th = &w->theme;
    const tf_field *f = &p->field[it->arg];
    int focused = !w->url_bar_focused && p->focus == it->act && p->focus_arg == it->arg;
    set_rgb(cr, focused ? th->input_bg_focused : th->input_bg);
    bui_round_rect(cr, it->r.x, it->r.y, it->r.w, it->r.h, SET_CTL_R);
    cairo_fill(cr);
    if (focused) set_rgb(cr, th->accent); else ink(cr, th->text, 0.28);
    cairo_set_line_width(cr, focused ? 2.0 : 1.0);
    bui_round_rect(cr, it->r.x + 0.5, it->r.y + 0.5, it->r.w - 1.0, it->r.h - 1.0, SET_CTL_R);
    cairo_stroke(cr);
    stp_rect in = { it->r.x + SET_FIELD_PAD, it->r.y, it->r.w - 2.0 * SET_FIELD_PAD, it->r.h };
    use_font(cr, STP_FONT_BODY);
    double shift = focused ? field_shift(cr, f, in.w) : 0.0;
    if (tf_len(f) == 0) {
        set_rgb(cr, th->input_placeholder);
        draw_label(cr, it->sub, in, STP_FONT_BODY, 0);
    } else {
        cairo_font_extents_t fe;
        cairo_font_extents(cr, &fe);
        cairo_save(cr);
        cairo_rectangle(cr, in.x - 1.0, in.y, in.w + 2.0, in.h);
        cairo_clip(cr);
        set_rgb(cr, th->input_text);
        cairo_move_to(cr, in.x - shift, in.y + (in.h + fe.ascent - fe.descent) / 2.0);
        show_field_text(cr, f);
        cairo_restore(cr);
    }
    if (focused) {
        set_rgb(cr, th->input_text);
        cairo_rectangle(cr, in.x + field_advance(cr, f, tf_cursor(f)) - shift, in.y + 7.0, SET_CARET_W, in.h - 14.0);
        cairo_fill(cr);
    }
}

static void paint_item(cairo_t *cr, const browser_window *w, const panel_ui *p, const stp_item *it) {
    const ui_theme *th = &w->theme;
    const stp_rect r = it->r;
    int hot = it->act != STP_ACT_NONE && p->hot == it->act && p->hot_arg == it->arg;
    int ring = p->focus_ring && it->act != STP_ACT_NONE && it->kind != STP_K_FIELD && p->focus == it->act && p->focus_arg == it->arg;
    double cy = r.y + r.h / 2.0, body = stp_line_h(STP_FONT_BODY);
    switch (it->kind) {
        case STP_K_CARD:
            ink(cr, th->text, 0.035);
            bui_round_rect(cr, r.x, r.y, r.w, r.h, SET_RADIUS);
            cairo_fill(cr);
            ink(cr, th->text, 0.13);
            cairo_set_line_width(cr, 1.0);
            bui_round_rect(cr, r.x + 0.5, r.y + 0.5, r.w - 1.0, r.h - 1.0, SET_RADIUS);
            cairo_stroke(cr);
            break;
        case STP_K_NAV:
            if (it->on || hot) {
                if (it->on) ink(cr, th->accent, 0.16); else ink(cr, th->text, 0.07);
                bui_round_rect(cr, r.x, r.y, r.w, r.h, SET_CTL_R);
                cairo_fill(cr);
            }
            if (it->on) set_rgb(cr, th->accent); else set_rgb(cr, th->text);
            line_icon(cr, it->icon, r.x + (it->label != NULL ? 20.0 : r.w / 2.0), cy);
            set_rgb(cr, th->text);
            draw_label(cr, it->label, (stp_rect){ r.x + 40.0, r.y, r.w - 44.0, r.h }, STP_FONT_BODY, 0);
            break;
        case STP_K_H1:   set_rgb(cr, th->heading); (void)draw_text(cr, it->label, r.x, r.y, r.w, STP_FONT_H1); break;
        case STP_K_H2:   set_rgb(cr, th->heading); (void)draw_text(cr, it->label, r.x, r.y, r.w, STP_FONT_H2); break;
        case STP_K_TEXT: set_rgb(cr, th->text);    (void)draw_text(cr, it->label, r.x, r.y, r.w, STP_FONT_BODY); break;
        case STP_K_HINT: ink(cr, th->text, SET_DIM); (void)draw_text(cr, it->label, r.x, r.y, r.w, STP_FONT_SMALL); break;
        case STP_K_SWITCH:
        case STP_K_RADIO: {
            double tx = it->kind == STP_K_RADIO ? r.x + (r.w - it->text_w) : r.x;
            set_rgb(cr, th->text);
            double y = draw_text(cr, it->label, tx, r.y + 7.0, it->text_w, STP_FONT_BODY);
            ink(cr, th->text, SET_DIM);
            (void)draw_text(cr, it->sub, tx, y, it->text_w, STP_FONT_SMALL);
            if (it->kind == STP_K_SWITCH) {
                double sw = 36.0, sh = 20.0, sx = r.x + r.w - sw, sy = cy - sh / 2.0;
                if (it->on) set_rgb(cr, th->accent); else ink(cr, th->text, hot ? 0.45 : 0.32);
                bui_round_rect(cr, sx, sy, sw, sh, sh / 2.0);
                cairo_fill(cr);
                set_rgb(cr, th->content_bg);
                cairo_new_path(cr);              /* the text left a current point */
                cairo_arc(cr, sx + (it->on ? sw - sh / 2.0 : sh / 2.0), cy, sh / 2.0 - 3.0, 0, 2.0 * SET_PI);
                cairo_fill(cr);
            } else {
                double rx = r.x + 8.5, ry = r.y + 7.0 + body / 2.0;
                if (it->on) set_rgb(cr, th->accent); else ink(cr, th->text, hot ? 0.8 : 0.5);
                cairo_set_line_width(cr, it->on ? 2.0 : 1.4);
                cairo_new_path(cr);              /* the text left a current point */
                cairo_arc(cr, rx, ry, 7.5, 0, 2.0 * SET_PI);
                cairo_stroke(cr);
                if (it->on) { cairo_arc(cr, rx, ry, 4.0, 0, 2.0 * SET_PI); cairo_fill(cr); }
            }
            break;
        }
        case STP_K_SEGMENT:
        case STP_K_BUTTON: {
            int strong = it->kind == STP_K_BUTTON && it->on;
            if (strong) ink(cr, (ui_rgb){ 0.0, 0.38, 0.88 }, hot ? 0.85 : 1.0);   /* white on it stays readable in every theme */
            else if (it->on) ink(cr, th->accent, 0.18);
            else ink(cr, th->text, hot ? 0.16 : 0.08);
            bui_round_rect(cr, r.x, r.y, r.w, r.h, SET_CTL_R);
            cairo_fill(cr);
            set_rgb(cr, strong ? (ui_rgb){ 1.0, 1.0, 1.0 } : th->text);
            draw_label(cr, it->label, r, STP_FONT_BODY, 1);
            break;
        }
        case STP_K_FIELD: paint_field(cr, w, p, it); break;
        case STP_K_HOST:
            ink(cr, th->text, 0.10);
            cairo_rectangle(cr, r.x, r.y + r.h - 1.0, r.w, 1.0);
            cairo_fill(cr);
            set_rgb(cr, th->text);
            draw_label(cr, it->label, (stp_rect){ r.x + 2.0, r.y, it->text_w - 4.0, r.h }, STP_FONT_BODY, 0);
            break;
        case STP_K_ROW: {
            double tx = r.x + 38.0, room = r.x + r.w - 8.0 - tx, sub = 0.0;
            if (it->on || hot) {
                if (it->on) ink(cr, th->accent, 0.16); else ink(cr, th->text, 0.07);
                bui_round_rect(cr, r.x, r.y, r.w, r.h, SET_CTL_R);
                cairo_fill(cr);
            }
            ink(cr, th->text, SET_DIM);
            line_icon(cr, it->icon, r.x + 20.0, cy);
            if (it->sub != NULL && room > 240.0) {               /* at most half of the row */
                use_font(cr, STP_FONT_SMALL);
                sub = advance(cr, it->sub, strlen(it->sub)) + 16.0;
                if (sub > room / 2.0) sub = room / 2.0;
                ink(cr, th->text, SET_DIM);
                draw_label(cr, it->sub, (stp_rect){ tx + room - sub + 16.0, r.y, sub - 16.0, r.h }, STP_FONT_SMALL, 0);
            }
            set_rgb(cr, th->text);
            draw_label(cr, it->label, (stp_rect){ tx, r.y, room - sub, r.h }, STP_FONT_BODY, 0);
            break;
        }
        case STP_K_ICON:
            if (hot) {
                ink(cr, th->text, 0.12);
                bui_round_rect(cr, r.x + 2.0, r.y + 3.0, r.w - 4.0, r.h - 6.0, SET_CTL_R);
                cairo_fill(cr);
            }
            ink(cr, th->text, hot ? 1.0 : SET_DIM);
            line_icon(cr, it->icon, r.x + r.w / 2.0, cy);
            break;
        case STP_K_REMOVE: {
            double cx = r.x + r.w / 2.0;
            if (hot) {
                ink(cr, th->text, 0.12);
                bui_round_rect(cr, r.x + 4.0, r.y + 4.0, r.w - 8.0, r.h - 8.0, SET_CTL_R);
                cairo_fill(cr);
            }
            ink(cr, th->text, hot ? 1.0 : SET_DIM);
            cairo_set_line_width(cr, 1.6);
            cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
            cairo_move_to(cr, cx - 4.0, cy - 4.0); cairo_line_to(cr, cx + 4.0, cy + 4.0);
            cairo_move_to(cr, cx + 4.0, cy - 4.0); cairo_line_to(cr, cx - 4.0, cy + 4.0);
            cairo_stroke(cr);
            break;
        }
        case STP_K_FACT:
            set_rgb(cr, th->id_good);
            check_mark(cr, r.x + 2.0, r.y + 3.0 + body / 2.0);
            set_rgb(cr, th->text);
            (void)draw_text(cr, it->label, r.x + (r.w - it->text_w), r.y + 3.0, it->text_w, STP_FONT_BODY);
            break;
        case STP_K_KEY: {
            double kw = r.w * 0.45;
            set_rgb(cr, th->text);
            draw_label(cr, it->label, (stp_rect){ r.x, r.y, r.w - kw, r.h }, STP_FONT_BODY, 0);
            ink(cr, th->text, SET_DIM);
            draw_label(cr, it->sub, (stp_rect){ r.x + r.w - kw, r.y, kw, r.h }, STP_FONT_BODY, 2);
            break;
        }
    }
    if (ring) {
        set_rgb(cr, th->accent);
        cairo_set_line_width(cr, 2.0);
        bui_round_rect(cr, r.x - 3.0, r.y + 1.0, r.w + 6.0, r.h - 2.0, SET_CTL_R);
        cairo_stroke(cr);
    }
}

void panel_items(cairo_t *cr, const browser_window *w, const panel_ui *p, const stp_layout *l) {
    for (int i = 0; i < l->n; ++i) paint_item(cr, w, p, &l->it[i]);
}

void panel_page(cairo_t *cr, const browser_window *w, const panel_ui *p, const stp_layout *l, double top, double h) {
    cairo_save(cr);
    cairo_translate(cr, 0.0, top);
    ink(cr, w->theme.text, 0.04);
    cairo_rectangle(cr, 0.0, 0.0, l->side_w, h);
    cairo_fill(cr);
    for (int pass = 0; pass < 2; ++pass) {
        cairo_save(cr);
        cairo_rectangle(cr, pass ? 0.0 : l->side_w, 0.0, pass ? l->side_w : (double)w->width - l->side_w, h);
        cairo_clip(cr);
        for (int i = 0; i < l->n; ++i) {
            const stp_item *it = &l->it[i];
            if (it->fixed != pass || it->r.y > h || it->r.y + it->r.h < 0.0) continue;
            paint_item(cr, w, p, it);
        }
        cairo_restore(cr);
    }
    cairo_restore(cr);
}

/* --- which panel the window shows --- */

int panel_shown(const browser_window *w) {
    return w->config_page == PANEL_SETTINGS ? w->settings != NULL : w->config_page == PANEL_BOOKMARKS && w->marks != NULL;
}

void panel_paint(cairo_t *cr, browser_window *w, double top, double h) {
    if (w->config_page == PANEL_BOOKMARKS) bookmarks_paint(cr, w, top, h); else settings_paint(cr, w, top, h);
}

void panel_press(browser_window *w, double x, double y) {
    if (w->config_page == PANEL_BOOKMARKS) bookmarks_press(w, x, y); else settings_press(w, x, y);
}

int panel_hover(browser_window *w, double x, double y) {
    return w->config_page == PANEL_BOOKMARKS ? bookmarks_hover(w, x, y) : settings_hover(w, x, y);
}

int panel_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl) {
    return w->config_page == PANEL_BOOKMARKS ? bookmarks_key(w, sym, utf8, n, ctrl) : settings_key(w, sym, utf8, n, ctrl);
}

void panel_focus_search(browser_window *w) {
    if (w->config_page == PANEL_BOOKMARKS) bookmarks_focus_search(w); else settings_focus_search(w);
}

tf_field *panel_field(browser_window *w) {
    if (w->unlock != NULL) return unlock_field(w);
    if (w->url_bar_focused) return NULL;
    if (star_shown(w)) return star_field(w);
    if (!panel_shown(w)) return NULL;
    return w->config_page == PANEL_BOOKMARKS ? bookmarks_field(w) : settings_field(w);
}

void panel_field_changed(browser_window *w) {
    if (w->unlock != NULL) return;
    if (star_shown(w)) star_field_changed(w);
    else if (w->config_page == PANEL_BOOKMARKS) bookmarks_field_changed(w);
    else settings_field_changed(w);
}
