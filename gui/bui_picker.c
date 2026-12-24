/*
 * bui_picker -- the window's file panel (spec/file_picker.md): reads the directory, paints it and
 * routes the pointer and the keyboard. The rules and the geometry live in file_picker (pure).
 */
#define _GNU_SOURCE
#include "bui_shared.h"

#include <dirent.h>
#include <errno.h>


#define PK_MAX_ENTRIES 20000u     /* of one directory: more are not listed, and it is said */
#define PK_MAX_PICKED  PICKER_MAX_FILES
#define PK_MAX_PLACES  8
#define PK_FONT        13.0
#define PK_TYPE_MS     1000u
#define PK_TWICE_MS    400u

typedef struct pk_place { char label[64]; char path[PATH_MAX]; } pk_place;

struct picker_ui {
    char        title[96], ok[24], accept[1025];
    int         multi, show_all;
    picker_done done;
    picker_for  who;
    char        dir[PATH_MAX];
    char        note[96];
    fpk_entry  *e;                /* names owned */
    uint8_t    *sel;
    size_t      n, first, nsel;
    long        cur, hot;
    fpk_part    hot_part;
    size_t      hot_place;
    pk_place    place[PK_MAX_PLACES];
    size_t      n_places;
    char        typed[64];
    size_t      typed_n;
    uint64_t    typed_ms, click_ms;
    long        click_row;
};

static int layout_of(const browser_window *w, fpk_layout *l) {
    const struct picker_ui *p = w->picker;
    return fpk_build((double)w->width, (double)w->height, toolbar_top(w) + UI_TOOLBAR_H, p->n_places, p->n, l);
}

static void drop_entries(struct picker_ui *p) {
    for (size_t i = 0; i < p->n; ++i) free((void *)(uintptr_t)p->e[i].name);
    free(p->e);
    free(p->sel);
    p->e = NULL;
    p->sel = NULL;
    p->n = p->first = p->nsel = 0;
    p->cur = p->hot = p->click_row = -1;
    p->typed_n = 0;
}

static int by_order(const void *a, const void *b) { return fpk_cmp((const fpk_entry *)a, (const fpk_entry *)b); }

/* Lists dir in place of the current one. A directory that cannot be read leaves the panel as it was. */
static int go(browser_window *w, const char *dir) {
    struct picker_ui *p = w->picker;
    char path[PATH_MAX], abs[PATH_MAX];
    if (realpath(dir, abs) == NULL) { snprintf(p->note, sizeof p->note, "This folder cannot be opened."); return -1; }
    DIR *d = opendir(abs);
    if (d == NULL) { snprintf(p->note, sizeof p->note, "This folder cannot be opened."); return -1; }
    fpk_entry *e = NULL;
    size_t n = 0, cap = 0;
    int more = 0;
    for (struct dirent *de; (de = readdir(d)) != NULL;) {
        struct stat st;
        if (de->d_name[0] == '.') continue;                       /* ".", ".." and what the system hides */
        if (fpk_join(abs, de->d_name, path, sizeof path) != 0 || stat(path, &st) != 0) continue;
        int isdir = S_ISDIR(st.st_mode);
        if (!isdir && (!S_ISREG(st.st_mode) || (!p->show_all && !fpk_accepts(p->accept, de->d_name)))) continue;
        if (n == PK_MAX_ENTRIES) { more = 1; break; }
        if (n == cap) {
            size_t c = cap == 0 ? 128 : cap * 2;
            fpk_entry *g = (fpk_entry *)realloc(e, c * sizeof *g);
            if (g == NULL) break;
            e = g;
            cap = c;
        }
        char *nm = strdup(de->d_name);
        if (nm == NULL) break;
        e[n++] = (fpk_entry){ nm, isdir, st.st_size > 0 ? (uint64_t)st.st_size : 0, (int64_t)st.st_mtim.tv_sec };
    }
    closedir(d);
    if (n > 1) qsort(e, n, sizeof *e, by_order);
    drop_entries(p);
    p->e = e;
    p->n = n;
    p->sel = (uint8_t *)calloc(n + 1, 1);
    if (p->sel == NULL) drop_entries(p);
    snprintf(p->dir, sizeof p->dir, "%s", abs);
    snprintf(p->note, sizeof p->note, "%s", more ? "Only part of this folder is shown." : n == 0 ? "Nothing to choose here." : "");
    return 0;
}

static void add_place(struct picker_ui *p, const char *label, const char *path) {
    struct stat st;
    if (p->n_places >= PK_MAX_PLACES || path == NULL || path[0] != '/' || strlen(path) >= PATH_MAX) return;
    if (stat(path, &st) != 0 || !S_ISDIR(st.st_mode)) return;
    for (size_t i = 0; i < p->n_places; ++i) if (strcmp(p->place[i].path, path) == 0) return;
    pk_place *pl = &p->place[p->n_places++];
    snprintf(pl->label, sizeof pl->label, "%s", label);
    snprintf(pl->path, sizeof pl->path, "%s", path);
}

/* The user's folders as xdg-user-dirs names them (their language, their place), then the disk. */
static void find_places(struct picker_ui *p) {
    static const char *const KEYS[] = { "XDG_DOWNLOAD_DIR", "XDG_DOCUMENTS_DIR", "XDG_PICTURES_DIR", "XDG_VIDEOS_DIR", "XDG_DESKTOP_DIR" };
    const char *home = getenv("HOME"), *conf = getenv("XDG_CONFIG_HOME");
    char path[PATH_MAX];
    size_t n = 0;
    if (home != NULL && home[0] == '/') {
        add_place(p, "Home", home);
        int r = (conf != NULL && conf[0] == '/') ? snprintf(path, sizeof path, "%s/user-dirs.dirs", conf)
                                                 : snprintf(path, sizeof path, "%s/.config/user-dirs.dirs", home);
        char *t = (r > 0 && (size_t)r < sizeof path) ? (char *)read_file_bounded(path, 65536, &n) : NULL;
        char *s = t != NULL ? strndup(t, n) : NULL;
        for (size_t k = 0; s != NULL && k < sizeof KEYS / sizeof KEYS[0]; ++k) {
            const char *at = strstr(s, KEYS[k]);
            if (at == NULL || strncmp(at + strlen(KEYS[k]), "=\"$HOME/", 8) != 0) continue;
            const char *v = at + strlen(KEYS[k]) + 8, *q = strchr(v, '"');
            if (q == NULL || q == v || memchr(v, '\n', (size_t)(q - v)) != NULL) continue;
            r = snprintf(path, sizeof path, "%s/%.*s", home, (int)(q - v), v);
            if (r <= 0 || (size_t)r >= sizeof path) continue;
            const char *base = strrchr(path, '/') + 1;
            add_place(p, base[0] != '\0' ? base : "Folder", path);
        }
        free(s);
        free(t);
        r = snprintf(path, sizeof path, "%s/Downloads", home);
        if (p->n_places == 1 && r > 0 && (size_t)r < sizeof path) add_place(p, "Downloads", path);
    }
    add_place(p, "Computer", "/");
}

static void free_picker(browser_window *w) {
    struct picker_ui *p = w->picker;
    w->picker = NULL;
    if (p == NULL) return;
    drop_entries(p);
    free(p);
}

void picker_free(browser_window *w) { free_picker(w); free(w->picker_dir); w->picker_dir = NULL; }

int picker_shown(const browser_window *w) { return w->picker != NULL; }

/* Ends the panel and says what was chosen: n = 0, cancelled. */
static void finish(browser_window *w, char **paths, size_t n) {
    struct picker_ui *p = w->picker;
    picker_done done = p->done;
    picker_for who = p->who;
    if (n > 0) {
        free(w->picker_dir);
        w->picker_dir = strdup(p->dir);
    }
    free_picker(w);
    done(w, &who, paths, n);
    redraw(w);
}

void picker_cancel(browser_window *w) { if (w->picker != NULL) finish(w, NULL, 0); }

void picker_open(browser_window *w, const char *title, const char *ok, const char *accept, int multi,
                 picker_done done, const picker_for *who) {
    picker_cancel(w);
    select_close(w);
    w->menu_open = 0;
    struct picker_ui *p = (struct picker_ui *)calloc(1, sizeof *p);
    if (p == NULL) return;
    snprintf(p->title, sizeof p->title, "%s", title);
    snprintf(p->ok, sizeof p->ok, "%s", ok);
    snprintf(p->accept, sizeof p->accept, "%s", accept != NULL ? accept : "");
    p->multi = multi;
    p->done = done;
    if (who != NULL) p->who = *who;
    p->cur = p->hot = p->click_row = -1;
    w->picker = p;
    find_places(p);
    if (w->picker_dir == NULL || go(w, w->picker_dir) != 0) {
        int at = -1;
        for (size_t i = 0; at != 0 && i < p->n_places; ++i) at = go(w, p->place[i].path);
        if (at != 0) { free_picker(w); return; }
    }
    redraw(w);
}

static void accept_selection(browser_window *w) {
    struct picker_ui *p = w->picker;
    char *paths[PK_MAX_PICKED], one[PATH_MAX];
    size_t n = 0;
    for (size_t i = 0; i < p->n && n < PK_MAX_PICKED; ++i) {
        if (!p->sel[i]) continue;
        if (fpk_join(p->dir, p->e[i].name, one, sizeof one) != 0) continue;
        if (p->e[i].dir) {
            for (size_t k = 0; k < n; ++k) free(paths[k]);
            (void)go(w, one);
            redraw(w);
            return;
        }
        if ((paths[n] = strdup(one)) != NULL) ++n;
    }
    if (n == 0) return;
    finish(w, paths, n);
    for (size_t k = 0; k < n; ++k) free(paths[k]);
}

static void go_up(browser_window *w) {
    char up[PATH_MAX], from[PATH_MAX];
    struct picker_ui *p = w->picker;
    snprintf(from, sizeof from, "%s", p->dir);
    if (fpk_parent(p->dir, up, sizeof up) != 0 || go(w, up) != 0) return;
    const char *base = strrchr(from, '/');                        /* where the user came from stays marked */
    for (size_t i = 0; base != NULL && i < p->n; ++i)
        if (strcmp(p->e[i].name, base + 1) == 0) p->cur = (long)i;
    fpk_layout l;
    if (p->cur >= 0 && layout_of(w, &l) == 0) p->first = fpk_scroll(&l, 0, p->cur);
}

/* Moves the cursor to row and selects it: alone, added (ctrl) or the run up to it (shift). */
static void take(browser_window *w, long row, int ctrl, int shift) {
    struct picker_ui *p = w->picker;
    fpk_layout l;
    if (p->n == 0) return;
    if (row < 0) row = 0;
    if ((size_t)row >= p->n) row = (long)p->n - 1;
    int many = p->multi && !p->e[row].dir;
    long from = (shift && many && p->cur >= 0) ? p->cur : row;
    if (!(ctrl && many)) memset(p->sel, 0, p->n);
    if (ctrl && many) p->sel[row] = !p->sel[row];
    else for (long i = from < row ? from : row; i <= (from < row ? row : from); ++i) p->sel[i] = (uint8_t)(i == row || !p->e[i].dir);
    if (ctrl) for (size_t i = 0; i < p->n; ++i) if (p->e[i].dir) p->sel[i] = 0;
    if (!shift || p->cur < 0) p->cur = row;
    p->nsel = 0;
    for (size_t i = 0; i < p->n; ++i) p->nsel += p->sel[i] != 0;
    if (layout_of(w, &l) == 0) p->first = fpk_scroll(&l, p->first, row);
}

int picker_press(browser_window *w, double x, double y, int ctrl, int shift) {
    struct picker_ui *p = w->picker;
    fpk_layout l;
    size_t at = 0;
    if (p == NULL) return 0;
    if (layout_of(w, &l) != 0) { picker_cancel(w); return 1; }
    uint64_t now = now_ms();
    switch (fpk_hit(&l, p->first, x, y, &at)) {
    case FPK_UP:     go_up(w); break;
    case FPK_PLACE:  if (at < p->n_places) (void)go(w, p->place[at].path); break;
    case FPK_ALL: {
        char dir[PATH_MAX];
        if (p->accept[0] == '\0') break;
        snprintf(dir, sizeof dir, "%s", p->dir);
        p->show_all = !p->show_all;
        (void)go(w, dir);
        break;
    }
    case FPK_CANCEL: picker_cancel(w); return 1;
    case FPK_OPEN:   accept_selection(w); return 1;
    case FPK_ROW: {
        int twice = p->click_row == (long)at && now - p->click_ms < PK_TWICE_MS && !ctrl && !shift;
        take(w, (long)at, ctrl, shift);
        p->click_row = (long)at;
        p->click_ms = now;
        if (twice) { accept_selection(w); return 1; }
        break;
    }
    case FPK_OUTSIDE: case FPK_PANEL: case FPK_PATH: default: break;   /* a stray press loses nothing */
    }
    redraw(w);
    return 1;
}

int picker_hover(browser_window *w, double x, double y) {
    struct picker_ui *p = w->picker;
    fpk_layout l;
    size_t at = 0;
    if (p == NULL || layout_of(w, &l) != 0) return -1;
    fpk_part part = fpk_hit(&l, p->first, x, y, &at);
    long hot = part == FPK_ROW ? (long)at : -1;
    if (part != p->hot_part || hot != p->hot || at != p->hot_place) {
        p->hot_part = part;
        p->hot = hot;
        p->hot_place = at;
        redraw(w);
    }
    int press = part == FPK_UP || part == FPK_PLACE || part == FPK_CANCEL || part == FPK_ROW
             || (part == FPK_OPEN && p->nsel > 0) || (part == FPK_ALL && p->accept[0] != '\0');
    return press ? CSS_CUR_POINTER : CSS_CUR_DEFAULT;
}

int picker_wheel(browser_window *w, double delta) {
    struct picker_ui *p = w->picker;
    fpk_layout l;
    if (p == NULL) return 0;
    if (layout_of(w, &l) != 0) return 1;
    double rows = delta / FPK_ROW_H;
    long first = (long)p->first + lround(fabs(rows) < 1.0 ? copysign(1.0, rows) : rows);
    p->first = fpk_scroll(&l, first < 0 ? 0 : (size_t)first, -1);
    redraw(w);
    return 1;
}

int picker_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift) {
    struct picker_ui *p = w->picker;
    fpk_layout l;
    if (p == NULL) return 0;
    long page = layout_of(w, &l) == 0 && l.rows > 1 ? (long)l.rows - 1 : 1;
    switch (sym) {
    case XKB_KEY_Escape:    picker_cancel(w); return 1;
    case XKB_KEY_Return:
    case XKB_KEY_KP_Enter:  accept_selection(w); return 1;
    case XKB_KEY_BackSpace: go_up(w); break;
    case XKB_KEY_Down:      take(w, p->cur + 1, 0, shift); break;
    case XKB_KEY_Up:        take(w, p->cur - 1, 0, shift); break;
    case XKB_KEY_Page_Down: take(w, p->cur + page, 0, shift); break;
    case XKB_KEY_Page_Up:   take(w, p->cur - page, 0, shift); break;
    case XKB_KEY_Home:      take(w, 0, 0, shift); break;
    case XKB_KEY_End:       take(w, (long)p->n - 1, 0, shift); break;
    default:
        if (ctrl && p->multi && (sym == XKB_KEY_a || sym == XKB_KEY_A)) {
            p->nsel = 0;
            for (size_t i = 0; i < p->n; ++i) p->nsel += (p->sel[i] = (uint8_t)!p->e[i].dir);
        } else if (!ctrl && n > 0 && (unsigned char)utf8[0] >= 0x20 && utf8[0] != 0x7f) {
            uint64_t now = now_ms();
            if (now - p->typed_ms > PK_TYPE_MS) p->typed_n = 0;
            p->typed_ms = now;
            if ((size_t)n > sizeof p->typed - p->typed_n) return 1;
            memcpy(p->typed + p->typed_n, utf8, (size_t)n);
            size_t from = p->cur < 0 ? 0 : (size_t)p->cur + (p->typed_n == 0);
            p->typed_n += (size_t)n;
            long row = p->n > 0 ? fpk_type(p->e, p->n, from % p->n, p->typed, p->typed_n) : -1;
            if (row >= 0) take(w, row, 0, 0);
        }
        break;
    }
    redraw(w);
    return 1;
}

/* --- painting --- */

static void ink(cairo_t *cr, const ui_theme *th, double a) {
    cairo_set_source_rgba(cr, th->menu_text.r, th->menu_text.g, th->menu_text.b, a);
}

/* s inside r, cut with an ellipsis at its end (at_start: at its start, for a path). */
static void put(cairo_t *cr, chl_rect r, const char *s, int at_start) {
    char t[PATH_MAX + 8];
    cairo_font_extents_t fe;
    size_t n = strlen(s), k = n;
    if (r.w <= 0.0) return;
    if (n >= sizeof t - 4) return;
    snprintf(t, sizeof t, "%s", s);
    if (measure_slice(cr, s, n) > r.w) {
        size_t lo = 0, hi = n;                                    /* longest piece that fits */
        while (lo < hi) {
            k = (lo + hi + 1) / 2;
            size_t c = at_start ? n - k : k;
            while (c < n && ((unsigned char)s[c] & 0xC0) == 0x80) ++c;
            if (at_start) snprintf(t, sizeof t, "\xE2\x80\xA6%s", s + c);
            else snprintf(t, sizeof t, "%.*s\xE2\x80\xA6", (int)(c < n ? c : n), s);
            if (measure_slice(cr, t, strlen(t)) <= r.w) lo = k; else hi = k - 1;
        }
        size_t c = at_start ? n - lo : lo;
        if (at_start) { while (c < n && ((unsigned char)s[c] & 0xC0) == 0x80) ++c; snprintf(t, sizeof t, "\xE2\x80\xA6%s", s + c); }
        else { while (c > 0 && ((unsigned char)s[c] & 0xC0) == 0x80) --c; snprintf(t, sizeof t, "%.*s\xE2\x80\xA6", (int)c, s); }
    }
    cairo_font_extents(cr, &fe);
    draw_slice(cr, r.x, r.y + (r.h + fe.ascent - fe.descent) / 2.0, t, strlen(t));
}

static void icon(cairo_t *cr, const ui_theme *th, double x, double cy, int dir) {
    if (dir) {
        cairo_set_source_rgba(cr, 0.95, 0.70, 0.22, 1.0);
        bui_round_rect(cr, x, cy - 6.5, 7.0, 4.0, 1.5);
        cairo_fill(cr);
        bui_round_rect(cr, x, cy - 4.5, 16.0, 11.0, 2.0);
        cairo_fill(cr);
        return;
    }
    ink(cr, th, 0.55);
    cairo_set_line_width(cr, 1.2);
    cairo_move_to(cr, x + 10.0, cy - 7.0);
    cairo_line_to(cr, x + 2.0, cy - 7.0);
    cairo_line_to(cr, x + 2.0, cy + 7.0);
    cairo_line_to(cr, x + 14.0, cy + 7.0);
    cairo_line_to(cr, x + 14.0, cy - 3.0);
    cairo_line_to(cr, x + 10.0, cy - 7.0);
    cairo_line_to(cr, x + 10.0, cy - 3.0);
    cairo_line_to(cr, x + 14.0, cy - 3.0);
    cairo_stroke(cr);
}

static void push_button(cairo_t *cr, const ui_theme *th, chl_rect r, const char *s, int primary, int on, int hot) {
    double dim = on ? 1.0 : 0.45;
    if (primary) cairo_set_source_rgba(cr, 0.0, 0.38, 0.88, dim * (hot && on ? 0.85 : 1.0));
    else ink(cr, th, hot ? 0.20 : 0.11);
    bui_round_rect(cr, r.x, r.y, r.w, r.h, 5.0);
    cairo_fill(cr);
    if (primary) cairo_set_source_rgba(cr, 1.0, 1.0, 1.0, dim);
    else ink(cr, th, 1.0);
    double tw = measure_slice(cr, s, strlen(s));
    double pad = tw < r.w ? (r.w - tw) / 2.0 : 4.0;
    put(cr, (chl_rect){ r.x + pad, r.y, r.w - pad, r.h }, s, 0);
}

static void paint_rows(cairo_t *cr, const ui_theme *th, const struct picker_ui *p, const fpk_layout *l) {
    size_t first = fpk_scroll(l, p->first, -1);
    char name[FPK_LABEL_MAX], size[32], when[32];
    int detail = l->list.w > 380.0;
    for (size_t i = first; i < p->n && i < first + l->rows; ++i) {
        const fpk_entry *e = &p->e[i];
        chl_rect r = { l->list.x, l->list.y + FPK_ROW_H * (double)(i - first), l->list.w, FPK_ROW_H };
        int on = p->sel[i];
        if (on) cairo_set_source_rgba(cr, 0.0, 0.38, 0.88, 1.0);
        else ink(cr, th, (long)i == p->hot ? 0.10 : 0.0);
        cairo_rectangle(cr, r.x, r.y, r.w, r.h);
        cairo_fill(cr);
        icon(cr, th, r.x + 10.0, r.y + r.h / 2.0, e->dir);
        (void)fpk_label(e->name, name, sizeof name);
        double right = r.x + r.w - 14.0;
        if (on) cairo_set_source_rgba(cr, 1.0, 1.0, 1.0, 1.0); else ink(cr, th, 1.0);
        put(cr, (chl_rect){ r.x + 36.0, r.y, (detail ? right - 206.0 : right) - (r.x + 36.0), r.h }, name, 0);
        if (!detail) continue;
        if (on) cairo_set_source_rgba(cr, 1.0, 1.0, 1.0, 0.85); else ink(cr, th, 0.62);
        if (!e->dir) {
            fpk_size_text(e->size, size, sizeof size);
            put(cr, (chl_rect){ right - 194.0, r.y, 84.0, r.h }, size, 0);
        }
        time_t t = (time_t)e->mtime;
        struct tm tm;
        if (localtime_r(&t, &tm) != NULL && strftime(when, sizeof when, "%Y-%m-%d", &tm) > 0)
            put(cr, (chl_rect){ right - 100.0, r.y, 100.0, r.h }, when, 0);
    }
    if (p->n > l->rows && l->rows > 0) {
        double h = l->list.h * (double)l->rows / (double)p->n;
        if (h < 24.0) h = 24.0;
        double y = l->list.y + (l->list.h - h) * (double)first / (double)(p->n - l->rows);
        ink(cr, th, 0.35);
        bui_round_rect(cr, l->list.x + l->list.w - 7.0, y, 5.0, h, 2.5);
        cairo_fill(cr);
    }
}

void picker_paint(cairo_t *cr, browser_window *w) {
    struct picker_ui *p = w->picker;
    fpk_layout l;
    char t[FPK_LABEL_MAX];
    if (p == NULL || layout_of(w, &l) != 0) return;
    const ui_theme *th = &w->theme;
    double top = toolbar_top(w) + UI_TOOLBAR_H;
    cairo_save(cr);
    cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, 0.35);               /* the page waits */
    cairo_rectangle(cr, 0.0, top, (double)w->width, (double)w->height - top);
    cairo_fill(cr);
    bui_paint_popup_box(cr, th, l.panel);
    bui_chrome_font(cr, 15.0);
    ink(cr, th, 1.0);
    put(cr, l.title, p->title, 0);
    bui_chrome_font(cr, PK_FONT);
    push_button(cr, th, l.up, "", 0, 1, p->hot_part == FPK_UP);
    double ux = l.up.x + l.up.w / 2.0, uy = l.up.y + l.up.h / 2.0;
    cairo_set_line_width(cr, 1.8);
    cairo_move_to(cr, ux, uy + 6.0);
    cairo_line_to(cr, ux, uy - 5.0);
    cairo_move_to(cr, ux - 5.0, uy);
    cairo_line_to(cr, ux, uy - 5.5);
    cairo_line_to(cr, ux + 5.0, uy);
    cairo_stroke(cr);
    (void)fpk_label(p->dir, t, sizeof t);
    ink(cr, th, 0.75);
    put(cr, l.path, t, 1);
    for (size_t i = 0; i < l.n_places && i < p->n_places; ++i) {
        chl_rect r = { l.places.x, l.places.y + FPK_ROW_H * (double)i, l.places.w, FPK_ROW_H };
        int here = strcmp(p->place[i].path, p->dir) == 0;
        ink(cr, th, here ? 0.16 : p->hot_part == FPK_PLACE && p->hot_place == i ? 0.09 : 0.0);
        bui_round_rect(cr, r.x, r.y + 1.0, r.w, r.h - 2.0, 4.0);
        cairo_fill(cr);
        (void)fpk_label(p->place[i].label, t, sizeof t);
        ink(cr, th, 1.0);
        put(cr, (chl_rect){ r.x + 10.0, r.y, r.w - 14.0, r.h }, t, 0);
    }
    cairo_save(cr);
    cairo_rectangle(cr, l.list.x, l.list.y, l.list.w, l.list.h);
    cairo_clip(cr);
    set_rgb(cr, th->content_bg);
    cairo_paint(cr);
    if (p->note[0] != '\0' && p->n == 0) {
        cairo_set_source_rgba(cr, th->text.r, th->text.g, th->text.b, 0.65);
        put(cr, (chl_rect){ l.list.x + 14.0, l.list.y, l.list.w - 28.0, FPK_ROW_H }, p->note, 0);
    }
    ui_theme rows = *th;
    rows.menu_text = th->text;                                    /* the list sits on the content colour */
    paint_rows(cr, &rows, p, &l);
    cairo_restore(cr);
    ink(cr, th, 0.25);
    cairo_set_line_width(cr, 1.0);
    cairo_rectangle(cr, l.list.x + 0.5, l.list.y + 0.5, l.list.w - 1.0, l.list.h - 1.0);
    cairo_stroke(cr);
    if (p->accept[0] != '\0') {
        chl_rect box = { l.all.x, l.all.y + (l.all.h - 15.0) / 2.0, 15.0, 15.0 };
        ink(cr, th, 0.6);
        bui_round_rect(cr, box.x + 0.5, box.y + 0.5, 14.0, 14.0, 3.0);
        cairo_stroke(cr);
        if (p->show_all) {
            ink(cr, th, 1.0);
            cairo_set_line_width(cr, 2.0);
            cairo_move_to(cr, box.x + 3.5, box.y + 7.5);
            cairo_line_to(cr, box.x + 6.5, box.y + 10.5);
            cairo_line_to(cr, box.x + 11.5, box.y + 4.5);
            cairo_stroke(cr);
        }
        ink(cr, th, 1.0);
        put(cr, (chl_rect){ box.x + 22.0, l.all.y, l.all.w - 22.0, l.all.h }, "Show all files", 0);
    } else if (p->n > 0 && p->note[0] != '\0') {
        ink(cr, th, 0.7);
        put(cr, l.all, p->note, 0);
    }
    push_button(cr, th, l.cancel, "Cancel", 0, 1, p->hot_part == FPK_CANCEL);
    push_button(cr, th, l.open, p->ok, 1, p->nsel > 0, p->hot_part == FPK_OPEN);
    cairo_restore(cr);
}

/* --- Open file (Ctrl+O) --- */

static void open_picked(browser_window *w, const picker_for *who, char **paths, size_t n) {
    (void)who;
    const char *why = NULL, *dot = n > 0 ? strrchr(paths[0], '.') : NULL;
    if (n == 0) return;
    if (dot != NULL && (strcasecmp(dot, ".xpi") == 0 || strcasecmp(dot, ".crx") == 0)) {
        if (!addons_offer_file(w, paths[0], &why)) browser_set_status(&w->bs, why, now_ms());
        return;
    }
    if (gui_navigate(w, paths[0]) == BROWSER_OK) load_current(w);
}

void open_file_dialog(browser_window *w) {
    picker_open(w, "Open a file", "Open", ".html,.htm,.xhtml,.svg,.txt,.json,.xml,.md,.png,.jpg,.jpeg,.gif,.webp,.xpi,.crx",
                0, open_picked, NULL);
}
