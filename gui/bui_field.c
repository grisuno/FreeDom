/*
 * bui_field -- the text fields of the page: painting, the pointer and the keys (spec/textfield.md 4).
 * The text, its caret, selection and history live in textfield; here what needs a font: visual
 * lines, the scroll that keeps the caret in sight, and which character is under the pointer.
 */
#define _GNU_SOURCE
#include "bui_shared.h"
#include "inner_scroll.h"
#include "utf8_step.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FLD_CARET_W    1.5
#define FLD_SLOP       4.0               /* px between two presses of one double click */
#define FLD_GUESS      64u               /* first bytes tried for one line */
#define FLD_MASK       "\xE2\x97\x8F"    /* the bullet Firefox shows for a password's character */
#define FLD_MASK_LEN   3u
#define FLD_SEL_ALPHA  0.45

void field_state_free(ui_input_state *st) {
    tf_free(&st->field);
    free(st->rows);
    files_forget(st);
    st->rows = NULL;
    st->nrows = 0;
}

void field_states_free(ui_input_state *st, size_t n) {
    for (size_t i = 0; st != NULL && i < n; ++i) field_state_free(&st[i]);
    free(st);
}

ui_input_state *field_focused(const browser_window *w) {
    if (w->focused_input < 0 || (size_t)w->focused_input >= w->input_count) return NULL;
    ui_input_state *st = &w->inputs[w->focused_input];
    return st->blk != NULL && input_is_editable(st->blk->input_type) ? st : NULL;
}

/* The bytes of t[0, n) that fit in maxw: the last whole character that does. */
static size_t fit(cairo_t *cr, const char *t, size_t n, double maxw) {
    size_t lo = 0, hi = n < FLD_GUESS ? n : FLD_GUESS;
    for (;;) {
        while (hi < n && u8_cont(t[hi])) ++hi;
        if (measure_slice(cr, t, hi) > maxw) break;
        if (hi == n) return n;
        lo = hi;
        hi = hi > n / 2u ? n : hi * 2u;
    }
    while (hi - lo > 1) {                       /* t[0, lo) fits, t[0, hi) does not */
        size_t mid = lo + (hi - lo) / 2u;
        while (mid > lo && u8_cont(t[mid])) --mid;
        if (mid == lo) {                        /* one character left in the middle */
            mid = u8_next(t, n, lo);
            if (mid >= hi) break;
        }
        if (measure_slice(cr, t, mid) > maxw) hi = mid;
        else lo = mid;
    }
    return lo;
}

/* Where the visual line that starts at `off` ends and the next one starts (len: no next). */
static size_t next_row(cairo_t *cr, const char *t, size_t len, size_t off, double maxw) {
    const char *nl = memchr(t + off, '\n', len - off);
    size_t hard = nl != NULL ? (size_t)(nl - t) : len;
    size_t end = off + fit(cr, t + off, hard - off, maxw);
    if (end >= hard) return nl != NULL ? hard + 1 : len;
    size_t cut = end;
    if (t[cut] != ' ') while (cut > off && t[cut - 1] != ' ') --cut;
    if (cut == off) cut = end > off ? end : u8_next(t, len, off);       /* a word wider than the line */
    while (cut < hard && t[cut] == ' ') ++cut;                          /* spaces hang past the edge */
    if (cut == hard) return nl != NULL ? hard + 1 : len;
    return cut;
}

/* The starts of the visual lines of t, malloc'd; an empty text has one. NULL without memory. */
static size_t *break_rows(cairo_t *cr, const char *t, size_t len, double maxw, size_t *n) {
    size_t cap = 16, k = 0, off = 0;
    size_t *r = (size_t *)malloc(cap * sizeof *r);
    while (r != NULL) {
        if (k == cap) {
            size_t *nr = (size_t *)realloc(r, 2 * cap * sizeof *r);
            if (nr == NULL) { free(r); return NULL; }
            r = nr;
            cap *= 2;
        }
        r[k++] = off;
        if (off >= len) break;
        size_t next = next_row(cr, t, len, off, maxw);
        if (next >= len && t[len - 1] != '\n') break;
        off = next;
    }
    *n = r != NULL ? k : 0;
    return r;
}

static double em_of(cairo_t *cr) {
    cairo_matrix_t m;
    cairo_get_font_matrix(cr, &m);
    return m.xx;
}

static int rows_ready(cairo_t *cr, ui_input_state *st, double maxw) {
    double em = em_of(cr);
    if (st->rows != NULL && st->rows_gen == st->field.gen && st->rows_w == maxw && st->rows_em == em) return 1;
    free(st->rows);
    st->rows = break_rows(cr, tf_text(&st->field), tf_len(&st->field), maxw, &st->nrows);
    st->rows_gen = st->field.gen;
    st->rows_w = maxw;
    st->rows_em = em;
    return st->rows != NULL;
}

static size_t row_of(const ui_input_state *st, size_t pos) {
    size_t lo = 0, hi = st->nrows;
    while (hi - lo > 1) {
        size_t mid = lo + (hi - lo) / 2u;
        if (st->rows[mid] <= pos) lo = mid;
        else hi = mid;
    }
    return lo;
}

/* The end of row i as the caret sees it: before its newline, or before the space it broke at. */
static size_t row_end(const ui_input_state *st, size_t i) {
    const char *t = tf_text(&st->field);
    if (i + 1 >= st->nrows) return tf_len(&st->field);
    size_t e = st->rows[i + 1];
    return e > st->rows[i] && (t[e - 1] == '\n' || t[e - 1] == ' ') ? e - 1 : e;
}

/* The byte of t[0, n) nearest to x. */
static size_t byte_at(cairo_t *cr, const char *t, size_t n, double x) {
    if (x <= 0.0 || n == 0) return 0;
    size_t a = fit(cr, t, n, x);
    if (a >= n) return n;
    size_t b = u8_next(t, n, a);
    double xa = a > 0 ? measure_slice(cr, t, a) : 0.0;
    return x - xa > measure_slice(cr, t, b) - xa - (x - xa) ? b : a;
}

/* What a one-line field shows, and one of its positions there: itself, or a password's bullets. */
static char *mask_of(const char *t, size_t len) {
    size_t n = 0;
    for (size_t p = 0; p < len; p = u8_next(t, len, p)) ++n;
    char *m = (char *)malloc(n * FLD_MASK_LEN + 1);           /* n <= TF_MAX */
    if (m == NULL) return NULL;
    for (size_t i = 0; i < n; ++i) memcpy(m + i * FLD_MASK_LEN, FLD_MASK, FLD_MASK_LEN);
    m[n * FLD_MASK_LEN] = '\0';
    return m;
}

static size_t mask_pos(const char *t, size_t len, size_t pos) {
    size_t n = 0;
    for (size_t p = 0; p < pos && p < len; p = u8_next(t, len, p)) ++n;
    return n * FLD_MASK_LEN;
}

static size_t unmask_pos(const char *t, size_t len, size_t shown) {
    size_t p = 0;
    for (size_t n = shown / FLD_MASK_LEN; n > 0 && p < len; --n) p = u8_next(t, len, p);
    return p;
}

/* Text colour with its alpha (7-bit transparency in the top byte): `color: transparent` paints
 * nothing (Brave Search hides its box's text so and draws a mirror over it). */
void set_fg_packed(cairo_t *cr, int fg) {
    ui_rgb c = rgb_from_packed(fg & 0xffffff);
    cairo_set_source_rgba(cr, c.r, c.g, c.b, 1.0 - (double)((fg >> 24) & 0x7f) / 127.0);
}

/* Black is the UA's own colour: on a native field it stays the theme's. */
static void set_text_color(cairo_t *cr, const browser_window *w, const rd_block *b, int author_face) {
    if ((b->fg_rgb > 0 || (author_face && b->fg_rgb == 0)) && !w->force_theme) set_fg_packed(cr, b->fg_rgb);
    else set_rgb(cr, w->theme.input_text);
}

/* ::placeholder: the author's colour, or Firefox's currentcolor at 54 %, or the theme's. */
static void set_placeholder_color(cairo_t *cr, const browser_window *w, const rd_block *b, int author_face) {
    if (b->ph_color >= 0 && !w->force_theme) set_rgb(cr, rgb_from_packed(b->ph_color));
    else if (author_face && b->fg_rgb >= 0 && !w->force_theme)
        set_rgb_alpha(cr, rgb_from_packed(b->fg_rgb), UI_PLACEHOLDER_OPACITY);
    else set_rgb(cr, w->theme.input_placeholder);
}

static void paint_selection(cairo_t *cr, const browser_window *w, double x0, double x1, double y, double h) {
    ui_rgb c = w->theme.select_bg;
    cairo_set_source_rgba(cr, c.r, c.g, c.b, FLD_SEL_ALPHA);
    cairo_rectangle(cr, x0, y, x1 - x0, h);
    cairo_fill(cr);
}

static void paint_caret(cairo_t *cr, const browser_window *w, const rd_block *b, double x, double y, double h) {
    int author = b->caret_color >= 0 ? b->caret_color : b->fg_rgb > 0 ? b->fg_rgb & 0xffffff : -1;   /* auto is currentColor */
    set_rgb(cr, author >= 0 && !w->force_theme ? rgb_from_packed(author) : w->theme.caret);
    cairo_rectangle(cr, x, y, FLD_CARET_W, h);
    cairo_fill(cr);
}

/* The scroll that shows [at, at + size) in a view of `view` px over `total` px of content. */
static double in_view(double scroll, double at, double size, double view, double total) {
    if (at + size - scroll > view) scroll = at + size - view;
    if (at < scroll) scroll = at;
    double max = total > view ? total - view : 0.0;
    return scroll < 0.0 ? 0.0 : scroll > max ? max : scroll;
}

static void paint_area(cairo_t *cr, browser_window *w, const rd_block *b, ui_input_state *st, int author_face,
                       int focused, const field_box *f) {
    const char *t = tf_text(&st->field);
    size_t len = tf_len(&st->field), a = 0, z = 0;
    if (!rows_ready(cr, st, f->w)) return;
    double total = (double)st->nrows * f->lh;
    size_t cur = row_of(st, tf_cursor(&st->field));
    if (focused && (st->seen != tf_cursor(&st->field) || st->seen_gen != st->field.gen))
        st->sy = in_view(st->sy, (double)cur * f->lh, f->lh, f->h, total);
    st->sy = fmin(st->sy, total > f->h ? total - f->h : 0.0);
    int sel = focused && tf_selection(&st->field, &a, &z);
    for (size_t i = (size_t)(st->sy / f->lh); i < st->nrows; ++i) {
        double y = f->y + (double)i * f->lh - st->sy;
        if (y > f->y + f->h + f->lh) break;
        size_t r0 = st->rows[i], r1 = i + 1 < st->nrows ? st->rows[i + 1] : len;
        size_t vis = r1 > r0 && t[r1 - 1] == '\n' ? r1 - 1 : r1;
        if (sel && a < r1 && z > r0) {
            size_t s0 = a > r0 ? a : r0, s1 = z < vis ? z : vis;
            double x0 = measure_slice(cr, t + r0, s0 - r0);
            double x1 = s1 > r0 ? measure_slice(cr, t + r0, s1 - r0) : 0.0;
            if (z > vis && vis < r1) x1 += f->lh / 4.0;               /* the newline is selected too */
            paint_selection(cr, w, f->x + x0, f->x + x1, y, f->lh);
        }
        set_text_color(cr, w, b, author_face);
        if (vis > r0) draw_slice(cr, f->x, y + f->asc, t + r0, vis - r0);
        if (focused && !sel && i == cur)
            paint_caret(cr, w, b, f->x + measure_slice(cr, t + r0, tf_cursor(&st->field) - r0), y, f->lh);
    }
    double ty, th;
    if (total > f->h && isc_thumb(f->h, f->h, total - f->h, st->sy, &ty, &th)) {
        set_rgb(cr, w->theme.scrollbar_thumb);
        cairo_rectangle(cr, f->x + f->w - UI_ISCROLL_W + UI_SCROLLBAR_PAD, f->y + ty,
                        UI_ISCROLL_W - 2.0 * UI_SCROLLBAR_PAD, th);
        cairo_fill(cr);
    }
}

static void paint_line(cairo_t *cr, browser_window *w, const rd_block *b, ui_input_state *st, int author_face,
                       int focused, field_box *f) {
    const char *val = tf_text(&st->field);
    size_t len = tf_len(&st->field), a = 0, z = 0, cur = tf_cursor(&st->field);
    int sel = focused && tf_selection(&st->field, &a, &z);
    char *mask = b->input_type == PV_IN_PASSWORD ? mask_of(val, len) : NULL;
    if (b->input_type == PV_IN_PASSWORD) {
        if (mask == NULL) return;
        a = mask_pos(val, len, a);
        z = mask_pos(val, len, z);
        cur = mask_pos(val, len, cur);
        val = mask;
        len = strlen(mask);
    }
    double total = measure_slice(cr, val, len), slack = f->w - total;
    if (slack > 0.0 && b->text_align == CSS_ALIGN_CENTER)     f->x += slack / 2.0;
    else if (slack > 0.0 && b->text_align == CSS_ALIGN_RIGHT) f->x += slack;
    double cx = focused ? measure_slice(cr, val, cur) : 0.0;
    st->sx = focused ? in_view(st->sx, cx, FLD_CARET_W, f->w, total + FLD_CARET_W) : 0.0;
    double x = f->x - st->sx;
    if (sel) paint_selection(cr, w, x + measure_slice(cr, val, a), x + measure_slice(cr, val, z), f->y, f->lh);
    set_text_color(cr, w, b, author_face);
    draw_slice(cr, x, f->y + f->asc, val, len);
    if (focused && !sel) paint_caret(cr, w, b, x + cx, f->y, f->lh);
    free(mask);
}

static void paint_placeholder(cairo_t *cr, const browser_window *w, const rd_block *b, int author_face,
                              const field_box *f) {
    if (b->text == NULL || b->text[0] == '\0' || (b->ph_color == PV_PH_HIDDEN && !w->force_theme)) return;
    set_placeholder_color(cr, w, b, author_face);
    size_t len = strlen(b->text), n = 0;
    if (b->input_type != PV_IN_TEXTAREA) {
        double x = f->x, slack = f->w - measure_slice(cr, b->text, len);
        if (slack > 0.0 && b->text_align == CSS_ALIGN_CENTER)     x += slack / 2.0;
        else if (slack > 0.0 && b->text_align == CSS_ALIGN_RIGHT) x += slack;
        draw_slice(cr, x, f->y + f->asc, b->text, len);
        return;
    }
    size_t *rows = break_rows(cr, b->text, len, f->w, &n);
    for (size_t i = 0; i < n && (double)i * f->lh < f->h; ++i) {
        size_t end = i + 1 < n ? rows[i + 1] : len;
        if (end > rows[i] && b->text[end - 1] == '\n') --end;
        if (end > rows[i]) draw_slice(cr, f->x, f->y + (double)i * f->lh + f->asc, b->text + rows[i], end - rows[i]);
    }
    free(rows);
}

/* cr carries the control's font; f is its text area, one line high for a one-line field. */
void field_paint(cairo_t *cr, browser_window *w, const rd_block *b, int focused, int author_face, field_box f) {
    ui_input_state *st = find_input_state(w, b), tmp;
    memset(&tmp, 0, sizeof tmp);
    if (st == NULL) {                                    /* a document painted without live fields */
        st = &tmp;
        if (b->value != NULL) (void)tf_set(&tmp.field, b->value);
        focused = 0;
    }
    if (tf_len(&st->field) == 0) {
        paint_placeholder(cr, w, b, author_face, &f);
        if (focused && b->input_type == PV_IN_TEXTAREA) paint_caret(cr, w, b, f.x, f.y, f.lh);
    }
    if (tf_len(&st->field) > 0 || b->input_type != PV_IN_TEXTAREA) {
        if (b->input_type == PV_IN_TEXTAREA) paint_area(cr, w, b, st, author_face, focused, &f);
        else if (tf_len(&st->field) > 0 || focused) paint_line(cr, w, b, st, author_face, focused, &f);
    }
    st->seen = tf_cursor(&st->field);
    st->seen_gen = st->field.gen;
    st->at = f;
    cairo_user_to_device(cr, &st->at.x, &st->at.y);      /* where the pointer finds it */
    field_state_free(&tmp);
}

/* The byte of the field under (x, y) in window pixels. */
static size_t pos_under(browser_window *w, ui_input_state *st, double x, double y) {
    cairo_surface_t *s = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 1, 1);
    cairo_t *cr = cairo_create(s);
    const char *t = tf_text(&st->field);
    size_t len = tf_len(&st->field), pos = tf_cursor(&st->field);
    control_font(cr, &w->theme, st->blk);
    if (st->blk->input_type == PV_IN_TEXTAREA) {
        if (st->at.lh > 0.0 && rows_ready(cr, st, st->at.w)) {
            double k = floor((y - st->at.y + st->sy) / st->at.lh);
            size_t i = k <= 0.0 ? 0 : k >= (double)st->nrows ? st->nrows - 1 : (size_t)k;
            pos = st->rows[i] + byte_at(cr, t + st->rows[i], row_end(st, i) - st->rows[i], x - st->at.x);
        }
    } else if (st->blk->input_type == PV_IN_PASSWORD) {
        char *m = mask_of(t, len);
        if (m != NULL) pos = unmask_pos(t, len, byte_at(cr, m, strlen(m), x - st->at.x + st->sx));
        free(m);
    } else {
        pos = byte_at(cr, t, len, x - st->at.x + st->sx);
    }
    cairo_destroy(cr);
    cairo_surface_destroy(s);
    return pos;
}

/* UTF-16 units of the first n bytes of UTF-8 s: how a page counts a position. */
static int utf16_units(const char *s, size_t n) {
    int u = 0;
    for (size_t i = 0; i < n && s[i] != '\0'; ++i) {
        unsigned char c = (unsigned char)s[i];
        if ((c & 0xC0u) != 0x80u) u += (c >= 0xF0u) ? 2 : 1;
    }
    return u;
}

/* Tells the page of a key in a field the window edits, with the caret it left; edited: with the
 * text too. An empty key is a selection made with the pointer. */
static void tell(browser_window *w, const ui_input_state *st, const char *key, int code, int edited) {
    size_t a = tf_cursor(&st->field), b = a;
    (void)tf_selection(&st->field, &a, &b);
    const char *t = tf_text(&st->field);
    char k[32];
    int r = snprintf(k, sizeof k, "%s\t%d\t%d", key, utf16_units(t, a), utf16_units(t, b));
    if (r < 0 || (size_t)r >= sizeof k) (void)snprintf(k, sizeof k, "%.15s", key);
    dispatch_key(w, st->blk->node_id, k, code, edited ? t : NULL);
}

/* An edit of the focused field that no single key names. */
static void edited(browser_window *w, ui_input_state *st, const char *what) {
    st->goal = -1.0;
    tell(w, st, what, 0, 1);
    redraw(w);
}

int field_paste(browser_window *w, const char *text, size_t len) {
    ui_input_state *st = field_focused(w);
    if (st == NULL) return 0;
    unsigned gen = st->field.gen;
    if (st->blk->ctl_lock == 0 && tf_insert_text(&st->field, text, len) == TF_OK && st->field.gen != gen)
        edited(w, st, "Paste");
    return 1;
}

char *field_selected(const browser_window *w) {
    const ui_input_state *st = field_focused(w);
    size_t a, b;
    if (st == NULL || st->blk->input_type == PV_IN_PASSWORD || !tf_selection(&st->field, &a, &b)) return NULL;
    return strndup(tf_text(&st->field) + a, b - a);
}

void field_cut(browser_window *w) {
    ui_input_state *st = field_focused(w);
    char *t = field_selected(w);
    if (t != NULL && st->blk->ctl_lock == 0) {
        clipboard_set(w, t);
        tf_backspace(&st->field);
        edited(w, st, "Cut");
    }
    free(t);
}

void field_select_all(browser_window *w) {
    ui_input_state *st = field_focused(w);
    if (st == NULL) return;
    tf_select_all(&st->field);
    tell(w, st, "", 0, 0);
    redraw(w);
}

/* Up and Down by visual lines, at the x the run of them started from. */
static void vertical(browser_window *w, ui_input_state *st, long lines, int extend) {
    cairo_surface_t *s = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 1, 1);
    cairo_t *cr = cairo_create(s);
    control_font(cr, &w->theme, st->blk);
    if (st->at.w > 0.0 && rows_ready(cr, st, st->at.w)) {
        const char *t = tf_text(&st->field);
        size_t cur = tf_cursor(&st->field), i = row_of(st, cur);
        if (st->goal < 0.0) st->goal = measure_slice(cr, t + st->rows[i], cur - st->rows[i]);
        long to = (long)i + lines;
        if (to < 0) tf_to(&st->field, 0, extend);
        else if (to >= (long)st->nrows) tf_to(&st->field, tf_len(&st->field), extend);
        else {
            size_t r = st->rows[to];
            tf_to(&st->field, r + byte_at(cr, t + r, row_end(st, (size_t)to) - r, st->goal), extend);
        }
    }
    cairo_destroy(cr);
    cairo_surface_destroy(s);
}

/* Home and End of a visual line. */
static void row_edge(ui_input_state *st, int dir, int extend) {
    if (st->blk->input_type != PV_IN_TEXTAREA || st->rows == NULL || st->rows_gen != st->field.gen) {
        tf_edge(&st->field, dir, extend);
        return;
    }
    size_t i = row_of(st, tf_cursor(&st->field));
    tf_to(&st->field, dir < 0 ? st->rows[i] : row_end(st, i), extend);
}

int field_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift) {
    ui_input_state *st = field_focused(w);
    if (st == NULL || w->url_bar_focused || w->fip_focused || w->menu_open || settings_field(w) != NULL
        || ext_panel_action(w) >= 0) return 0;
    if (xkb_state_mod_name_is_active(w->xkb_state, XKB_MOD_NAME_ALT, XKB_STATE_MODS_EFFECTIVE) > 0) return 0;
    tf_field *f = &st->field;
    int area = st->blk->input_type == PV_IN_TEXTAREA, locked = st->blk->ctl_lock != 0;
    unsigned gen = f->gen;
    const char *name = key_sym_to_js_key(sym);
    double goal = -1.0;
    if (ctrl && (sym == XKB_KEY_a || sym == XKB_KEY_A) && !shift) { field_select_all(w); return 1; }
    if (ctrl && (sym == XKB_KEY_z || sym == XKB_KEY_Z || sym == XKB_KEY_y || sym == XKB_KEY_Y)) {
        int redo = shift || sym == XKB_KEY_y || sym == XKB_KEY_Y;
        if (!locked && (redo ? tf_redo(f) : tf_undo(f))) edited(w, st, redo ? "Redo" : "Undo");
        return 1;
    }
    switch (sym) {
    case XKB_KEY_BackSpace: case XKB_KEY_Delete: case XKB_KEY_KP_Delete: {
        int back = sym == XKB_KEY_BackSpace;
        if (locked) break;
        if (ctrl && !tf_selection(f, NULL, NULL)) tf_word(f, back ? -1 : 1, 1);
        if (back) tf_backspace(f);
        else tf_delete(f);
        break;
    }
    case XKB_KEY_Left: case XKB_KEY_Right:
        if (ctrl) tf_word(f, sym == XKB_KEY_Left ? -1 : 1, shift);
        else tf_step(f, sym == XKB_KEY_Left ? -1 : 1, shift);
        break;
    case XKB_KEY_Home: case XKB_KEY_End: {
        int dir = sym == XKB_KEY_Home ? -1 : 1;
        if (ctrl) tf_to(f, dir < 0 ? 0 : tf_len(f), shift);
        else row_edge(st, dir, shift);
        break;
    }
    case XKB_KEY_Up: case XKB_KEY_Down: case XKB_KEY_Page_Up: case XKB_KEY_Page_Down: {
        int up = sym == XKB_KEY_Up || sym == XKB_KEY_Page_Up;
        long page = (sym == XKB_KEY_Up || sym == XKB_KEY_Down || st->at.lh <= 0.0) ? 1 : (long)(st->at.h / st->at.lh);
        if (area) vertical(w, st, up ? -(page > 1 ? page : 1) : (page > 1 ? page : 1), shift);
        else tf_to(f, up ? 0 : tf_len(f), shift);
        goal = st->goal;
        break;
    }
    case XKB_KEY_Return: case XKB_KEY_KP_Enter:
        if (!area || ctrl) return 0;                     /* a one-line field submits its form */
        if (!locked) (void)tf_insert_text(f, "\n", 1);
        break;
    default:
        if (ctrl || n <= 0 || (unsigned char)utf8[0] < 0x20 || utf8[0] == 0x7f) return 0;
        if (!locked) for (int i = 0; i < n; ++i) (void)tf_insert(f, utf8[i]);
        name = utf8;
        break;
    }
    st->goal = goal;
    if (name != NULL) tell(w, st, name, key_sym_to_keycode(sym), f->gen != gen);
    redraw(w);
    return 1;
}

/* Selects the unit around pos: 2 its word, 3 its line. */
static void pick(tf_field *f, int unit, size_t pos) {
    if (unit == 2) { tf_pick_word(f, pos); return; }
    tf_to(f, pos, 0);
    tf_edge(f, -1, 0);
    tf_edge(f, 1, 1);
}

/* Extends the selection from what the press took to what is at pos now, in the same unit. */
static void drag_to(browser_window *w, ui_input_state *st, size_t pos) {
    tf_field *f = &st->field;
    size_t a = pos, b = pos;
    if (w->fld.unit > 1) {
        pick(f, w->fld.unit, pos);
        (void)tf_selection(f, &a, &b);
    }
    if (a < w->fld.a) { tf_to(f, w->fld.b, 0); tf_to(f, a, 1); }
    else { tf_to(f, w->fld.a, 0); tf_to(f, b > w->fld.b ? b : w->fld.b, 1); }
}

void field_press(browser_window *w, double x, double y, int shift) {
    ui_input_state *st = field_focused(w);
    if (st == NULL) return;
    uint64_t now = now_ms();
    int again = w->fld.clicks > 0 && now - w->fld.ms < UI_DBLCLICK_MS && fabs(x - w->fld.x) <= FLD_SLOP
             && fabs(y - w->fld.y) <= FLD_SLOP;
    w->fld.clicks = again ? w->fld.clicks % 3 + 1 : 1;
    w->fld.ms = now;
    w->fld.x = x;
    w->fld.y = y;
    w->fld.down = 1;
    w->fld.unit = w->fld.clicks;
    size_t pos = pos_under(w, st, x, y);
    if (shift && !again) {
        w->fld.a = w->fld.b = st->field.anchor;
        tf_to(&st->field, pos, 1);
    } else {
        tf_to(&st->field, pos, 0);
        w->fld.a = w->fld.b = tf_cursor(&st->field);
        if (w->fld.unit > 1) {
            pick(&st->field, w->fld.unit, pos);
            (void)tf_selection(&st->field, &w->fld.a, &w->fld.b);
        }
    }
    st->goal = -1.0;
    tell(w, st, "", 0, 0);
}

int field_motion(browser_window *w, double x, double y) {
    ui_input_state *st = field_focused(w);
    if (!w->fld.down || st == NULL) return 0;
    if (fabs(x - w->fld.x) <= FLD_SLOP && fabs(y - w->fld.y) <= FLD_SLOP) return 1;
    size_t cur = st->field.cursor, anc = st->field.anchor;
    drag_to(w, st, pos_under(w, st, x, y));
    if (cur != st->field.cursor || anc != st->field.anchor) redraw(w);
    return 1;
}

void field_release(browser_window *w) {
    ui_input_state *st = field_focused(w);
    if (w->fld.down && st != NULL && tf_selection(&st->field, NULL, NULL)) tell(w, st, "", 0, 0);
    w->fld.down = 0;
}

int field_wheel(browser_window *w, double x, double y, double dy) {
    const rd_block *b = input_at_point(w, x, y);
    ui_input_state *st = b != NULL && b->input_type == PV_IN_TEXTAREA ? find_input_state(w, b) : NULL;
    if (st == NULL || st->rows == NULL || st->at.lh <= 0.0) return 0;
    double max = (double)st->nrows * st->at.lh - st->at.h, to = fmin(fmax(st->sy + dy, 0.0), max > 0.0 ? max : 0.0);
    if (to == st->sy) return 0;                          /* at its end the page scrolls */
    st->sy = to;
    redraw(w);
    return 1;
}
