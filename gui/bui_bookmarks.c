/*
 * bui_bookmarks -- the bookmarks of the profile, their manager (about:bookmarks) and the panel under
 * the star (spec/bookmarks.md). The tree, the file formats and every rectangle are pure modules;
 * here they meet the disk, the pointer and the keyboard.
 */

#define _GNU_SOURCE

#include "bui_shared.h"

#include <glob.h>

#define MARKS_FILE    "bookmarks.bin"
#define MARKS_SOURCES 12

typedef struct marks_source { const char *name; char path[PATH_MAX]; } marks_source;

struct marks_panel {
    tf_field     field[BKP_F_COUNT];
    panel_ui     ui;
    stp_layout   layout;
    bkp_view     view;
    bm_id        folder, editing, moving;
    bm_id        last;                 /* where the star kept the last page */
    int          importing;
    char         note[PATH_MAX + 160];
    bm_tree     *undo;                 /* the tree before the last change */
    bm_id       *hits;
    const char **hist;
    size_t       n_hits, n_hist;
    marks_source src[MARKS_SOURCES];
    const char  *src_name[MARKS_SOURCES];
    size_t       n_src;
    /* the star panel */
    int          star;                 /* open */
    panel_ui     sui;
    stp_layout   slayout;
    bm_id        star_id;
    int          star_picking;
    char        *star_url;             /* the page it was opened on */
};

static struct marks_panel *panel(browser_window *w) {
    if (w->marks == NULL && (w->marks = (struct marks_panel *)calloc(1, sizeof *w->marks)) != NULL) {
        w->marks->ui.field = w->marks->sui.field = w->marks->field;
        w->marks->folder = w->marks->last = BM_ROOT;
    }
    return w->marks;
}

/* --- disk --- */

/* 0 when bookmarks.bin holds the tree. */
static int save(browser_window *w) {
    size_t n = 0;
    char *text = w->bookmarks_rw ? bm_format(w->bookmarks, &n) : NULL;
    int ok = text != NULL && profile_write(&w->profile, MARKS_FILE, text, n) == PROFILE_OK;
    if (text != NULL) ls_free((uint8_t *)text, n);
    return ok ? 0 : -1;
}

void bookmarks_load(browser_window *w) {
    uint8_t *text = NULL;
    size_t n = 0;
    profile_status st = profile_read(&w->profile, MARKS_FILE, &text, &n);
    w->bookmarks = text != NULL ? bm_parse((const char *)text, n, NULL) : NULL;
    w->bookmarks_rw = st == PROFILE_OK && (text == NULL || w->bookmarks != NULL);   /* never over one it cannot read */
    if (text != NULL) ls_free(text, n);
    if (w->bookmarks == NULL) w->bookmarks = bm_new();
    if (w->bookmarks == NULL) { w->bookmarks_rw = 0; return; }
    if (!w->bookmarks_rw || w->prefs.bookmarks_len == 0) return;
    for (size_t i = 0; i < w->prefs.bookmarks_len; ++i)          /* they lived in prefs.bin */
        if (bm_find_url(w->bookmarks, w->prefs.bookmarks[i].url) == BM_NONE)
            (void)bm_add(w->bookmarks, BM_ROOT, w->prefs.bookmarks[i].title, w->prefs.bookmarks[i].url, 0, NULL);
    if (save(w) != 0) return;
    prefs_bookmarks_clear(&w->prefs);
    if (w->profile_rw) (void)profile_save(&w->profile, &w->prefs);
}

void bookmarks_free(browser_window *w) {
    star_close(w);
    struct marks_panel *p = w->marks;
    if (p != NULL) {
        for (int i = 0; i < BKP_F_COUNT; ++i) tf_free(&p->field[i]);
        bm_free(p->undo);
        free(p->hits);
        free(p->hist);
        free(p);
    }
    w->marks = NULL;
    bm_free(w->bookmarks);
    w->bookmarks = NULL;
}

/* --- changing --- */

static void say(struct marks_panel *p, const char *s) { snprintf(p->note, sizeof p->note, "%s", s); }

/* Keeps the tree as it is now for Undo. */
static void remember(browser_window *w) {
    bm_free(w->marks->undo);
    w->marks->undo = bm_clone(w->bookmarks);
}

/* Ends a change: writes it and says what happened (note NULL: nothing to say). */
static void commit(browser_window *w, bm_status st, const char *note) {
    struct marks_panel *p = w->marks;
    static const char *const WHY[] = {
        [BM_ERR_ARG] = "That is not there any more.",
        [BM_ERR_URL] = "That address cannot be kept: only https, http and file addresses can.",
        [BM_ERR_FULL] = "There is no room for more bookmarks.",
        [BM_ERR_DEPTH] = "A folder cannot go inside itself, nor that deep.",
        [BM_ERR_FORMAT] = "That file could not be read.",
        [BM_ERR_OOM] = "Out of memory.",
    };
    if (st != BM_OK) { say(p, WHY[st]); return; }
    say(p, note != NULL ? note : "");
    if (save(w) != 0) say(p, "The change is kept only until you close Freedom: the profile could not be written.");
}

static void forget_edit(struct marks_panel *p) {
    p->editing = p->moving = BM_NONE;
    p->importing = 0;
    panel_focus(&p->ui, 0, 0, 0);
}

/* The window locks: the tree leaves memory, once the disk has it. bookmarks_load brings it back. */
int bookmarks_forget(browser_window *w) {
    star_close(w);                                /* the name being typed in it is kept */
    bm_tree *none = bm_new();
    if (none == NULL || save(w) != 0) { bm_free(none); return 0; }
    bm_free(w->bookmarks);
    w->bookmarks = none;
    w->bookmarks_rw = 0;                          /* nothing is written over the file meanwhile */
    struct marks_panel *p = w->marks;
    if (p != NULL) {                              /* what named the old tree's entries */
        forget_edit(p);
        bm_free(p->undo);
        p->undo = NULL;
        p->folder = p->last = BM_ROOT;
        p->moving = BM_NONE;
        p->n_hits = 0;
    }
    return 1;
}

static void edit(browser_window *w, bm_id id) {
    struct marks_panel *p = w->marks;
    bm_info x;
    if (bm_get(w->bookmarks, id, &x) != 0) return;
    forget_edit(p);
    p->editing = id;
    (void)tf_set(&p->field[BKP_F_TITLE], x.title);
    (void)tf_set(&p->field[BKP_F_URL], x.url != NULL ? x.url : "");
    panel_focus(&p->ui, BKP_ACT_FIELD, BKP_F_TITLE, 0);
}

static void save_edit(browser_window *w) {
    struct marks_panel *p = w->marks;
    bm_info x;
    if (bm_get(w->bookmarks, p->editing, &x) != 0) { forget_edit(p); return; }
    char url[BM_MAX_URL + 16];
    const char *typed = tf_text(&p->field[BKP_F_URL]);
    snprintf(url, sizeof url, "%s%s", strstr(typed, "://") == NULL ? "https://" : "", typed);
    remember(w);
    bm_status st = bm_set(w->bookmarks, p->editing, tf_text(&p->field[BKP_F_TITLE]), x.folder ? NULL : url);
    commit(w, st, NULL);
    if (st == BM_OK) forget_edit(p);
}

/* Moves what is being edited past its neighbour. */
static void shift(browser_window *w, int up) {
    struct marks_panel *p = w->marks;
    const bm_tree *t = w->bookmarks;
    bm_info x;
    bm_id by = up ? bm_prev(t, p->editing) : bm_next(t, p->editing);
    if (by == BM_NONE || bm_get(t, p->editing, &x) != 0) return;
    remember(w);
    commit(w, bm_move(w->bookmarks, p->editing, x.parent, up ? by : bm_next(t, by)), NULL);
}

static void erase(browser_window *w, bm_id id) {
    struct marks_panel *p = w->marks;
    char note[BM_MAX_TITLE + 32];
    bm_info x;
    if (bm_get(w->bookmarks, id, &x) != 0) return;
    snprintf(note, sizeof note, "Deleted: %s", x.title[0] != '\0' || x.url == NULL ? x.title : "one bookmark");
    remember(w);
    forget_edit(p);
    commit(w, bm_remove(w->bookmarks, id), note);
}

static void undo(browser_window *w) {
    struct marks_panel *p = w->marks;
    if (p->undo == NULL) return;
    bm_free(w->bookmarks);
    w->bookmarks = p->undo;
    p->undo = NULL;
    forget_edit(p);
    commit(w, BM_OK, "The last change was undone.");
}

/* --- importing and exporting --- */

static void import_path(browser_window *w, const char *path) {
    struct marks_panel *p = w->marks;
    size_t n = 0;
    uint8_t *data = read_file_bounded(path, BIO_MAX_FILE, &n);
    p->importing = 0;
    if (data == NULL) { say(p, "The file could not be read, or it is too large."); return; }
    bm_tree *got = NULL;
    bio_stats bs;
    bm_merged m = { 0, 0, 0 };
    bio_status st = bio_import(data, n, &got, &bs);
    free(data);
    if (st != BIO_OK) {
        say(p, st == BIO_ERR_FORMAT ? "That is not a bookmarks file Freedom knows. Export your bookmarks as HTML from the other browser and import that."
             : st == BIO_ERR_LARGE  ? "There are too many bookmarks in that file."
             : st == BIO_ERR_EMPTY  ? "There is no bookmark in that file." : "Out of memory.");
        return;
    }
    bm_info x;
    remember(w);
    bm_status r = bm_merge(w->bookmarks, bm_get(w->bookmarks, p->folder, &x) == 0 ? p->folder : BM_ROOT, got, &m);
    bm_free(got);
    char note[256];
    int k = snprintf(note, sizeof note, "Imported %zu bookmark%s (%s).", m.links, m.links == 1 ? "" : "s", bio_format_name(bs.format));
    if (m.dups > 0 && k > 0 && (size_t)k < sizeof note)
        k += snprintf(note + k, sizeof note - (size_t)k, " %zu %s already here.", m.dups, m.dups == 1 ? "was" : "were");
    if (bs.skipped > 0 && k > 0 && (size_t)k < sizeof note)
        (void)snprintf(note + k, sizeof note - (size_t)k, " %zu left out: not a web page.", bs.skipped);
    commit(w, r, note);
}

static void import_picked(browser_window *w, const picker_for *who, char **paths, size_t n) {
    (void)who;
    if (n > 0 && panel(w) != NULL) import_path(w, paths[0]);
    redraw(w);
}

/* The newest file that matches home + pattern becomes a source called name. */
static void find_source(struct marks_panel *p, const char *home, const char *name, const char *pattern) {
    char pat[PATH_MAX];
    glob_t g;
    if (p->n_src >= MARKS_SOURCES || (size_t)snprintf(pat, sizeof pat, "%s/%s", home, pattern) >= sizeof pat) return;
    if (glob(pat, GLOB_NOSORT, NULL, &g) != 0) return;
    const char *best = NULL;
    struct timespec when = { 0, 0 };
    for (size_t i = 0; i < g.gl_pathc; ++i) {
        struct stat st;
        if (stat(g.gl_pathv[i], &st) != 0 || !S_ISREG(st.st_mode)) continue;
        if (best != NULL && (st.st_mtim.tv_sec < when.tv_sec || (st.st_mtim.tv_sec == when.tv_sec && st.st_mtim.tv_nsec <= when.tv_nsec)))
            continue;
        best = g.gl_pathv[i];
        when = st.st_mtim;
    }
    marks_source *s = &p->src[p->n_src];
    if (best != NULL && (size_t)snprintf(s->path, sizeof s->path, "%s", best) < sizeof s->path) {
        s->name = name;
        p->src_name[p->n_src++] = name;
    }
    globfree(&g);
}

/* The browsers of this computer that keep bookmarks where Freedom can read them. Looked for only
 * when the user presses Import. */
static void find_sources(struct marks_panel *p) {
    static const struct { const char *name, *pattern; } WHERE[] = {
        { "Firefox",  ".mozilla/firefox/*/bookmarkbackups/*.jsonlz4" },
        { "Firefox",  ".config/mozilla/firefox/*/bookmarkbackups/*.jsonlz4" },
        { "Firefox (Snap)",    "snap/firefox/common/.mozilla/firefox/*/bookmarkbackups/*.jsonlz4" },
        { "Firefox (Flatpak)", ".var/app/org.mozilla.firefox/.mozilla/firefox/*/bookmarkbackups/*.jsonlz4" },
        { "Brave",    ".config/BraveSoftware/Brave-Browser/*/Bookmarks" },
        { "Chrome",   ".config/google-chrome/*/Bookmarks" },
        { "Chromium", ".config/chromium/*/Bookmarks" },
        { "Edge",     ".config/microsoft-edge/*/Bookmarks" },
        { "Vivaldi",  ".config/vivaldi/*/Bookmarks" },
        { "Opera",    ".config/opera/Bookmarks" },
        { "Opera",    ".config/opera/*/Bookmarks" },
    };
    const char *home = getenv("HOME");
    p->n_src = 0;
    if (home == NULL || home[0] != '/') return;
    for (size_t i = 0; i < sizeof WHERE / sizeof WHERE[0]; ++i) find_source(p, home, WHERE[i].name, WHERE[i].pattern);
}

static void export_html(browser_window *w) {
    struct marks_panel *p = w->marks;
    size_t n = 0, links = 0;
    char *html = bio_export_html(w->bookmarks, &n), name[64];
    time_t now = time(NULL);
    struct tm tm;
    if (html == NULL || localtime_r(&now, &tm) == NULL || strftime(name, sizeof name, "bookmarks-%Y-%m-%d.html", &tm) == 0) {
        free(html);
        say(p, "The bookmarks could not be exported.");
        return;
    }
    save_download(w, name, html, n, "text/html", NULL);           /* the status line says where, or why not */
    free(html);
    bm_count(w->bookmarks, &links, NULL);
    snprintf(p->note, sizeof p->note, "%zu bookmark%s written as HTML, which every browser imports. That file is not encrypted.",
             links, links == 1 ? "" : "s");
}

/* --- manager --- */

static void refresh(browser_window *w) {
    struct marks_panel *p = w->marks;
    const char *q = tf_text(&p->field[BKP_F_SEARCH]);
    size_t links = 0;
    p->n_hits = p->n_hist = 0;
    if (p->view == BKP_VIEW_HISTORY) {
        free(p->hist);
        p->hist = (const char **)calloc(w->prefs.history_len + 1, sizeof *p->hist);
        q += strspn(q, " ");
        for (size_t i = 0; p->hist != NULL && i < w->prefs.history_len; ++i)
            if (q[0] == '\0' || strcasestr(w->prefs.history[i], q) != NULL) p->hist[p->n_hist++] = w->prefs.history[i];
        return;
    }
    if (q[strspn(q, " ")] == '\0') return;
    bm_count(w->bookmarks, &links, NULL);
    free(p->hits);
    p->hits = (bm_id *)calloc(links + 1, sizeof *p->hits);
    if (p->hits != NULL) p->n_hits = bm_search(w->bookmarks, q, p->hits, links);
}

/* The visits it lists went away, or came back (gui/bui_unlock.c). */
void marks_refresh(browser_window *w) { if (w->marks != NULL) refresh(w); }

static stp_layout *lay(browser_window *w, cairo_t *cr) {
    struct marks_panel *p = w->marks;
    double top, h;
    content_geometry(w, &top, &h);
    refresh(w);
    bkp_state s = {
        .t = w->bookmarks, .view = p->view, .folder = p->folder, .search = tf_text(&p->field[BKP_F_SEARCH]),
        .hits = p->hits, .n_hits = p->n_hits, .editing = p->editing, .moving = p->moving,
        .hist = p->hist, .n_hist = p->n_hist, .importing = p->importing, .sources = p->src_name, .n_sources = p->n_src,
        .can_undo = p->undo != NULL, .note = p->note[0] != '\0' ? p->note : NULL,
    };
    bkp_build(&s, (double)w->width, h, w->scroll, panel_measure, cr, &p->layout);
    w->content_total_h = p->layout.total_h;
    return &p->layout;
}

/* The layout for an input event: the state may have changed since the last paint. */
static stp_layout *lay_now(browser_window *w) {
    if (w->cairo_surface == NULL) return &w->marks->layout;
    cairo_t *cr = cairo_create(w->cairo_surface);
    stp_layout *l = lay(w, cr);
    cairo_destroy(cr);
    return l;
}

/* Follows the address of an entry, in this tab. */
static void go(browser_window *w, const char *url) {
    char *own = url != NULL ? strdup(url) : NULL;       /* the tree or the history may change under it */
    if (own != NULL) open_internal(w, own);
    free(own);
}

static void forget_visit(browser_window *w, int i) {
    const struct marks_panel *p = w->marks;
    if (i < 0 || (size_t)i >= p->n_hist) return;
    for (size_t k = 0; k < w->prefs.history_len; ++k)
        if (w->prefs.history[k] == p->hist[i]) { prefs_history_remove(&w->prefs, k); break; }
    profile_sync(w);
}

static void act(browser_window *w, bkp_act a, int arg) {
    struct marks_panel *p = w->marks;
    bm_id id = (bm_id)arg;
    bm_info x;
    if (a != BKP_ACT_IMPORT && a != BKP_ACT_SOURCE && a != BKP_ACT_FILE) p->importing = 0;
    p->note[0] = '\0';
    switch (a) {
        case BKP_ACT_VIEW:
        case BKP_ACT_FOLDER:
            p->view = a == BKP_ACT_VIEW ? (bkp_view)arg : BKP_VIEW_MARKS;
            if (a == BKP_ACT_FOLDER) p->folder = id;
            p->editing = BM_NONE;
            if (a == BKP_ACT_VIEW) p->moving = BM_NONE;
            tf_clear(&p->field[BKP_F_SEARCH]);
            w->scroll = 0.0;
            break;
        case BKP_ACT_OPEN:   if (bm_get(w->bookmarks, id, &x) == 0) go(w, x.url); break;
        case BKP_ACT_EDIT:   edit(w, id); break;
        case BKP_ACT_REMOVE: erase(w, id); break;
        case BKP_ACT_SAVE:   save_edit(w); break;
        case BKP_ACT_CANCEL: forget_edit(p); break;
        case BKP_ACT_UP:     shift(w, 1); break;
        case BKP_ACT_DOWN:   shift(w, 0); break;
        case BKP_ACT_MOVE:   p->moving = p->editing; p->editing = BM_NONE; break;
        case BKP_ACT_MOVE_HERE:
            remember(w);
            commit(w, bm_move(w->bookmarks, p->moving, id, BM_NONE), "Moved here.");
            p->moving = BM_NONE;
            break;
        case BKP_ACT_NEW_FOLDER: {
            bm_id made = BM_NONE;
            remember(w);
            commit(w, bm_add(w->bookmarks, id, "New folder", NULL, (int64_t)time(NULL), &made), NULL);
            if (made != BM_NONE) edit(w, made);
            break;
        }
        case BKP_ACT_IMPORT: find_sources(p); p->importing = 1; break;
        case BKP_ACT_SOURCE: if (arg >= 0 && (size_t)arg < p->n_src) import_path(w, p->src[arg].path); break;
        case BKP_ACT_FILE:   picker_open(w, "Import bookmarks", "Import", NULL, 0, import_picked, NULL); break;
        case BKP_ACT_EXPORT: export_html(w); break;
        case BKP_ACT_SORT:   remember(w); commit(w, bm_sort(w->bookmarks, id), NULL); break;
        case BKP_ACT_UNDO:   undo(w); break;
        case BKP_ACT_VISIT:  if (arg >= 0 && (size_t)arg < p->n_hist) go(w, p->hist[arg]); break;
        case BKP_ACT_FORGET: forget_visit(w, arg); break;
        case BKP_ACT_FORGET_ALL:
            while (w->prefs.history_len > 0) prefs_history_remove(&w->prefs, w->prefs.history_len - 1);
            profile_sync(w);
            break;
        default: break;
    }
}

int bookmarks_open(browser_window *w, int history) {
    struct marks_panel *p = panel(w);
    if (p == NULL) return -1;
    forget_edit(p);
    p->view = history ? BKP_VIEW_HISTORY : BKP_VIEW_MARKS;
    p->folder = BM_ROOT;
    p->note[0] = '\0';
    p->ui.hot = 0;
    tf_clear(&p->field[BKP_F_SEARCH]);
    if (!w->bookmarks_rw)
        say(p, "The saved bookmarks could not be opened, so they are left untouched. What you do here lasts until you close Freedom.");
    return 0;
}

void bookmarks_paint(cairo_t *cr, browser_window *w, double top, double h) {
    stp_layout *l = lay(w, cr);
    double most = l->total_h > h ? l->total_h - h : 0.0;
    if (w->scroll > most) {                          /* the content got shorter */
        w->scroll = most;
        l = lay(w, cr);
    }
    panel_page(cr, w, &w->marks->ui, l, top, h);
}

void bookmarks_press(browser_window *w, double x, double y) {
    struct marks_panel *p = w->marks;
    double top, h;
    content_geometry(w, &top, &h);
    const stp_item *it = stp_hit(lay_now(w), x, y - top);
    if (it == NULL) { panel_focus(&p->ui, 0, 0, 0); return; }
    stp_item hit = *it;
    if (hit.kind == STP_K_FIELD) { panel_caret(w, &p->ui, &hit, x); return; }
    panel_focus(&p->ui, hit.act, hit.arg, 0);
    act(w, (bkp_act)hit.act, hit.arg);
}

int bookmarks_open_background(browser_window *w, double x, double y) {
    double top, h;
    content_geometry(w, &top, &h);
    const stp_item *it = stp_hit(lay_now(w), x, y - top);
    bm_info b;
    const char *url = NULL;
    if (it != NULL && it->act == BKP_ACT_OPEN && bm_get(w->bookmarks, (bm_id)it->arg, &b) == 0) url = b.url;
    if (it != NULL && it->act == BKP_ACT_VISIT) url = w->marks->hist[it->arg];
    char *own = url != NULL ? strdup(url) : NULL;
    if (own == NULL) return 0;
    open_link_background(w, own);
    free(own);
    redraw(w);
    return 1;
}

int bookmarks_hover(browser_window *w, double x, double y) {
    double top, h;
    content_geometry(w, &top, &h);
    return panel_point(w, &w->marks->ui, y >= top ? stp_hit(&w->marks->layout, x, y - top) : NULL);
}

tf_field *bookmarks_field(browser_window *w) {
    struct marks_panel *p = w->marks;
    return p->ui.focus == BKP_ACT_FIELD ? &p->field[p->ui.focus_arg] : NULL;
}

void bookmarks_field_changed(browser_window *w) {
    if (w->marks->ui.focus_arg == BKP_F_SEARCH) { w->scroll = 0.0; w->marks->editing = BM_NONE; }
}

void bookmarks_focus_search(browser_window *w) {
    w->url_bar_focused = 0;
    panel_focus(&w->marks->ui, BKP_ACT_FIELD, BKP_F_SEARCH, 0);
    tf_end(&w->marks->field[BKP_F_SEARCH]);
    redraw(w);
}

/* Tab, Enter and Space, the same in both panels. 1 used. */
static int walk_key(panel_ui *ui, const stp_layout *l, xkb_keysym_t sym) {
    if (sym != XKB_KEY_Tab && sym != XKB_KEY_ISO_Left_Tab) return 0;
    int i = stp_step(l, stp_find(l, ui->focus, ui->focus_arg), sym == XKB_KEY_Tab ? 1 : -1);
    if (i >= 0) panel_focus(ui, l->it[i].act, l->it[i].arg, 1);
    return 1;
}

int bookmarks_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl) {
    struct marks_panel *p = w->marks;
    if (ctrl) return 0;
    if (walk_key(&p->ui, lay_now(w), sym)) { panel_reveal(w, &p->ui, lay_now(w)); return 1; }
    int enter = sym == XKB_KEY_Return || sym == XKB_KEY_KP_Enter;
    tf_field *f = bookmarks_field(w);
    if (sym == XKB_KEY_Escape) {
        if (f == &p->field[BKP_F_SEARCH] && tf_len(f) > 0) { tf_clear(f); bookmarks_field_changed(w); }
        else forget_edit(p);
        return 1;
    }
    if (f == NULL) {
        if (sym == XKB_KEY_Delete && p->ui.focus_ring && (p->ui.focus == BKP_ACT_OPEN || p->ui.focus == BKP_ACT_FOLDER)
            && p->ui.focus_arg != (int)BM_ROOT) { act(w, BKP_ACT_REMOVE, p->ui.focus_arg); return 1; }
        if (!enter && sym != XKB_KEY_space) return 0;            /* the arrows scroll */
        if (stp_find(lay_now(w), p->ui.focus, p->ui.focus_arg) >= 0) act(w, (bkp_act)p->ui.focus, p->ui.focus_arg);
        return 1;
    }
    if (enter) {
        if (p->ui.focus_arg != BKP_F_SEARCH) save_edit(w);
        return 1;
    }
    int did = panel_edit(f, sym, utf8, n);
    if (did == 2) bookmarks_field_changed(w);
    return did != 0;
}

/* --- the star panel --- */

/* What the star keeps is not for the manager's Undo to throw away. */
static int star_save(browser_window *w) {
    bm_free(w->marks->undo);
    w->marks->undo = NULL;
    return save(w);
}

/* Open, and still over the page it was opened on: a page that navigated is not the one the user
 * is looking at the details of, and must not receive its trust. */
int star_shown(const browser_window *w) {
    const struct marks_panel *p = w->marks;
    if (p == NULL || !p->star || p->star_url == NULL) return 0;
    const char *now = browser_current_url(&w->bs);
    return now != NULL && strcmp(now, p->star_url) == 0;
}

void star_close(browser_window *w) {
    struct marks_panel *p = w->marks;
    bm_info x;
    if (p == NULL || !p->star) return;
    p->star = 0;
    free(p->star_url);
    p->star_url = NULL;
    const char *name = tf_text(&p->field[BKP_F_STAR]);
    if (bm_get(w->bookmarks, p->star_id, &x) == 0 && strcmp(x.title, name) != 0 && bm_set(w->bookmarks, p->star_id, name, NULL) == BM_OK)
        (void)star_save(w);
}

void star_open(browser_window *w) {
    const char *url = browser_current_url(&w->bs);
    struct marks_panel *p = panel(w);
    bm_info x;
    star_close(w);
    if (p == NULL || !bm_url_ok(url)) {
        browser_set_status(&w->bs, "Nothing to bookmark here.", now_ms());
        redraw(w);
        return;
    }
    p->star_id = bm_find_url(w->bookmarks, url);
    if (p->star_id == BM_NONE) {
        if (bm_get(w->bookmarks, p->last, &x) != 0 || !x.folder) p->last = BM_ROOT;
        bm_status st = bm_add(w->bookmarks, p->last, w->bs.page_title, url, (int64_t)time(NULL), &p->star_id);
        if (st != BM_OK) {
            browser_set_status(&w->bs, st == BM_ERR_FULL ? "There is no room for more bookmarks." : "The page could not be bookmarked.", now_ms());
            redraw(w);
            return;
        }
        if (star_save(w) != 0) browser_set_status(&w->bs, "Bookmarked until you close Freedom: the profile could not be written.", now_ms());
    }
    p->star_url = strdup(url);
    p->star = p->star_url != NULL;
    p->star_picking = 0;
    if (bm_get(w->bookmarks, p->star_id, &x) == 0) (void)tf_set(&p->field[BKP_F_STAR], x.title);
    panel_focus(&p->sui, BKP_ACT_FIELD, BKP_F_STAR, 0);
    p->sui.hot = 0;
    w->menu_open = w->site_panel_open = 0;
    w->url_bar_focused = 0;
    ext_panel_close(w);
    fip_close_bar(w);
    redraw(w);
}

static stp_layout *star_lay(browser_window *w, cairo_t *cr, stp_rect *box) {
    struct marks_panel *p = w->marks;
    char host[HE_MAX_HOST + 1];
    chl_layout cl = chrome_of(w);
    chl_rect at = cl.star.w > 0.0 ? cl.star : cl.url;
    bkp_star s = { .t = w->bookmarks, .id = p->star_id, .picking = p->star_picking };
    if (page_listable_host(w, host, sizeof host)) { s.host = host; s.trusted = site_trusted(w, host); }
    bkp_star_build(&s, (stp_rect){ at.x, at.y, at.w, at.h }, (double)w->width, (double)w->height, panel_measure, cr, box, &p->slayout);
    return &p->slayout;
}

static stp_layout *star_lay_now(browser_window *w, stp_rect *box) {
    cairo_t *cr = cairo_create(w->cairo_surface);
    stp_layout *l = star_lay(w, cr, box);
    cairo_destroy(cr);
    return l;
}

static void star_act(browser_window *w, bkp_act a, int arg) {
    struct marks_panel *p = w->marks;
    char host[HE_MAX_HOST + 1];
    switch (a) {
        case BKP_ACT_PICK: p->star_picking = !p->star_picking; break;
        case BKP_ACT_PUT:
            if (bm_move(w->bookmarks, p->star_id, (bm_id)arg, BM_NONE) == BM_OK) { p->last = (bm_id)arg; (void)star_save(w); }
            break;
        case BKP_ACT_TRUST:
            if (page_listable_host(w, host, sizeof host) && site_trust(w, host, !site_trusted(w, host))) load_current(w);
            break;
        case BKP_ACT_DROP:
            star_close(w);
            if (bm_remove(w->bookmarks, p->star_id) == BM_OK) (void)star_save(w);
            break;
        case BKP_ACT_DONE:   star_close(w); break;
        case BKP_ACT_MANAGE: star_close(w); open_internal(w, "about:bookmarks"); break;
        default: break;
    }
}

int star_press(browser_window *w, double x, double y) {
    struct marks_panel *p = w->marks;
    stp_rect b;
    if (p == NULL || !p->star) return 0;
    if (!star_shown(w)) { star_close(w); return 0; }
    const stp_item *it = stp_hit(star_lay_now(w, &b), x, y);
    if (x < b.x || x >= b.x + b.w || y < b.y || y >= b.y + b.h) {
        star_close(w);
    } else if (it != NULL && it->kind == STP_K_FIELD) {
        panel_caret(w, &p->sui, it, x);
    } else if (it != NULL) {
        stp_item hit = *it;                                      /* acting lays the panel out again */
        panel_focus(&p->sui, hit.act, hit.arg, 0);
        star_act(w, (bkp_act)hit.act, hit.arg);
    }
    redraw(w);
    return 1;
}

int star_hover(browser_window *w, double x, double y) {
    stp_rect b;
    if (!star_shown(w)) return -1;
    const stp_item *it = stp_hit(star_lay_now(w, &b), x, y);
    int cur = panel_point(w, &w->marks->sui, it);
    return (x < b.x || x >= b.x + b.w || y < b.y || y >= b.y + b.h) ? -1 : cur;
}

tf_field *star_field(browser_window *w) {
    return w->marks->sui.focus == BKP_ACT_FIELD ? &w->marks->field[BKP_F_STAR] : NULL;
}

void star_field_changed(browser_window *w) { redraw(w); }        /* kept when the panel closes */

int star_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl) {
    if (ctrl || w->url_bar_focused || !star_shown(w)) return 0;
    struct marks_panel *p = w->marks;
    stp_rect b;
    const stp_layout *l = star_lay_now(w, &b);
    tf_field *f = star_field(w);
    int enter = sym == XKB_KEY_Return || sym == XKB_KEY_KP_Enter;
    if (walk_key(&p->sui, l, sym)) { }
    else if (sym == XKB_KEY_Escape || (enter && f != NULL)) star_close(w);
    else if (f != NULL) (void)panel_edit(f, sym, utf8, n);
    else if ((enter || sym == XKB_KEY_space) && stp_find(l, p->sui.focus, p->sui.focus_arg) >= 0)
        star_act(w, (bkp_act)p->sui.focus, p->sui.focus_arg);
    redraw(w);
    return 1;
}

void star_paint(cairo_t *cr, browser_window *w) {
    stp_rect b;
    if (!star_shown(w)) return;
    const stp_layout *l = star_lay(w, cr, &b);
    cairo_save(cr);
    bui_paint_popup_box(cr, &w->theme, (chl_rect){ b.x, b.y, b.w, b.h });
    panel_items(cr, w, &w->marks->sui, l);
    cairo_restore(cr);
}
