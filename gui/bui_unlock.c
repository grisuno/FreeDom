/*
 * bui_unlock -- the screen that asks for the master password: before the browser starts (spec/profile.md
 * 6), where it has its own small loop and until it ends there is no page, no extension and no network;
 * and over a running window that was locked (7), where the window's loop goes on behind it. Every key
 * and press of the window is its own. Its geometry is settings_page's.
 */
#define _GNU_SOURCE

#include "bui_shared.h"
#include "idle_lock.h"
#include "local_store.h"
#include "xfer_loop.h"

#include <malloc.h>

struct unlock_ui {
    const char *dir;                  /* the profile's directory */
    tf_field    field[STP_F_COUNT];   /* only STP_F_PW is used: panel_ui finds a field by its id */
    panel_ui    ui;
    const char *note;
    int         done, ok;
    int         midway;               /* the browser is running behind it; 2: its pages were closed */
    int         no_marks;             /* and its bookmarks */
    int         forgot;               /* its history was wiped: the disk has it */
    stp_layout  layout;
};

static const stp_layout *lay(browser_window *w, cairo_t *cr) {
    struct unlock_ui *u = w->unlock;
    stp_build_unlock(u->note, u->midway, (double)w->width, (double)w->height, panel_measure, cr, &u->layout);
    return &u->layout;
}

tf_field *unlock_field(browser_window *w) {
    return w->unlock->ui.focus == STP_ACT_FIELD ? &w->unlock->field[STP_F_PW] : NULL;
}

/* An address under the profile's key, in hexadecimal, and back. */
static char *under_key(const char *text, int seal, void *ctx) {
    static const char HEX[] = "0123456789abcdef";
    const browser_window *w = (const browser_window *)ctx;
    const size_t len = strlen(text);
    uint8_t *got = NULL;
    size_t n = 0;
    char *out = NULL;
    if (seal) {
        if (ls_seal(w->profile.key, LS_AEAD_AES256_GCM, (const uint8_t *)text, len, &got, &n) != LS_OK) return NULL;
        out = n < (size_t)-1 / 2 ? (char *)calloc(n + 1, 2) : NULL;
        for (size_t i = 0; out != NULL && i < n; ++i) {
            out[2 * i] = HEX[got[i] >> 4];
            out[2 * i + 1] = HEX[got[i] & 15];
        }
    } else {
        uint8_t *blob = (uint8_t *)calloc(len / 2 + 1, 1);
        if (blob == NULL) return NULL;
        for (size_t i = 0; i < len / 2 * 2; ++i) {
            const char *d = strchr(HEX, text[i]);
            blob[i / 2] = (uint8_t)(blob[i / 2] << 4 | (d != NULL ? d - HEX : 0));
        }
        if (ls_open(w->profile.key, blob, len / 2, &got, &n) == LS_OK && n < (size_t)-1 && (out = (char *)calloc(n + 1, 1)) != NULL)
            memcpy(out, got, n);
        free(blob);
    }
    if (got != NULL) ls_free(got, n);
    return out;
}

/* Addresses past their use: behind a shorter one in the bar, and in the places of tabs no longer there. */
static void wipe_leftovers(browser_window *w) {
    const size_t used = w->bs.url_bar_len + 1;
    if (used < sizeof w->bs.url_bar) explicit_bzero(w->bs.url_bar + used, sizeof w->bs.url_bar - used);
    explicit_bzero(w->tab_labels, sizeof w->tab_labels);      /* the next paint writes them again */
    explicit_bzero(w->omni_sugg, sizeof w->omni_sugg);
    w->omni_sugg_n = 0;
    w->omni_sel = -1;
    for (int i = 0; i < UI_MAX_TABS; ++i) {
        if (i < w->tab_count && i != w->active_tab) continue;
        explicit_bzero(w->tab_slots[i].bs.url_bar, sizeof w->tab_slots[i].bs.url_bar);
        explicit_bzero(w->tab_slots[i].ready_title, sizeof w->tab_slots[i].ready_title);
    }
    (void)malloc_trim(0);                                     /* whole freed pages go back to the system */
}

/* Where each tab has been, and the closed ones. */
static void seal_trails(browser_window *w, int seal) {
    browser_seal(&w->bs, seal, under_key, w);
    for (int i = 0; i < w->tab_count; ++i)
        if (i != w->active_tab) browser_seal(&w->tab_slots[i].bs, seal, under_key, w);
    browser_closed_seal(&w->closed_tabs, seal, under_key, w);
    if (seal) wipe_leftovers(w);
}

/* The visits left memory with the key. A file that cannot be read now is never written over. */
static void history_back(browser_window *w) {
    prefs_state saved;
    prefs_init(&saved);
    if (!w->unlock->forgot) (void)profile_save(&w->profile, &w->prefs);
    else if (profile_load(&w->profile, &saved) == PROFILE_OK && prefs_history_join(&w->prefs, &saved) == PREFS_OK)
        (void)profile_save(&w->profile, &w->prefs);
    else {
        w->profile_rw = 0;
        browser_set_status(&w->bs, "Your saved history could not be read: nothing more is saved until you restart Freedom.", now_ms());
    }
    prefs_history_forget(&saved);
    prefs_free(&saved);
    if (w->unlock->no_marks) {
        bm_free(w->bookmarks);
        bookmarks_load(w);
    }
    marks_refresh(w);
}

static void try_password(browser_window *w) {
    struct unlock_ui *u = w->unlock;
    tf_field *f = &u->field[STP_F_PW];
    profile_status st = u->midway ? profile_resume(&w->profile, tf_text(f), tf_len(f))
                                  : profile_unlock(&w->profile, u->dir, tf_text(f), tf_len(f));
    tf_clear(f);
    if (u->midway && st == PROFILE_OK) {                 /* what waited for the key */
        (void)hc_resume(w->http_cache, w->profile.key);  /* without it the cache only misses */
        history_back(w);
        seal_trails(w, 0);
        (void)ext_storage_flush(w, now_ms(), 1);
    }
    panel_focus(&u->ui, STP_ACT_FIELD, STP_F_PW, 0);
    u->ok = u->done = st == PROFILE_OK;
    u->note = st == PROFILE_OK ? NULL : st == PROFILE_ERR_AUTH ? "That is not the password."
            : "The key of the profile could not be read. Its file is damaged or not accessible.";
}

static void act_on(browser_window *w, int act) {
    if (act == STP_ACT_UNLOCK) try_password(w);
    else if (act == STP_ACT_UNLOCK_SKIP) w->unlock->done = 1;
    else if (act == STP_ACT_QUIT) w->running = 0;
}

void unlock_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl) {
    struct unlock_ui *u = w->unlock;
    if (ctrl) {
        if (sym == XKB_KEY_v || sym == XKB_KEY_V) clipboard_paste(w);
        else if (sym == XKB_KEY_q || sym == XKB_KEY_Q) w->running = 0;
    } else if (sym == XKB_KEY_Tab || sym == XKB_KEY_ISO_Left_Tab) {
        const stp_layout *l = &u->layout;
        int i = stp_step(l, stp_find(l, u->ui.focus, u->ui.focus_arg), sym == XKB_KEY_Tab ? 1 : -1);
        if (i >= 0) panel_focus(&u->ui, l->it[i].act, l->it[i].arg, 1);
    } else if (sym == XKB_KEY_Return || sym == XKB_KEY_KP_Enter) {
        act_on(w, u->ui.focus == STP_ACT_FIELD ? STP_ACT_UNLOCK : u->ui.focus);
    } else if (unlock_field(w) != NULL) {
        if (panel_edit(unlock_field(w), sym, utf8, n) == 2) u->note = NULL;
    } else if (sym == XKB_KEY_space) {
        act_on(w, u->ui.focus);
    }
    redraw(w);
}

void unlock_press(browser_window *w, uint32_t serial) {
    struct unlock_ui *u = w->unlock;
    const stp_item *it = stp_hit(&u->layout, w->ptr_x, w->ptr_y);
    if (it == NULL) {                                /* the window has no title bar yet */
        if (w->seat != NULL) xdg_toplevel_move(w->xdg_toplevel, w->seat, serial);
        return;
    }
    if (it->kind == STP_K_FIELD) panel_caret(w, &u->ui, it, w->ptr_x);
    else act_on(w, it->act);
    redraw(w);
}

void unlock_hover(browser_window *w) {
    int c = panel_point(w, &w->unlock->ui, stp_hit(&w->unlock->layout, w->ptr_x, w->ptr_y));
    set_cursor(w, c);
}

void unlock_paint(cairo_t *cr, browser_window *w) {
    const ui_theme *th = &w->theme;
    cairo_set_source_rgb(cr, th->content_bg.r, th->content_bg.g, th->content_bg.b);
    cairo_paint(cr);
    panel_items(cr, w, &w->unlock->ui, lay(w, cr));
}

static struct unlock_ui *screen_new(browser_window *w, const char *dir) {
    struct unlock_ui *u = (struct unlock_ui *)calloc(1, sizeof *u);
    if (u == NULL) return NULL;
    u->dir = dir;
    u->field[STP_F_PW].secret = 1;
    u->ui.field = u->field;
    panel_focus(&u->ui, STP_ACT_FIELD, STP_F_PW, 0);
    w->unlock = u;
    return u;
}

static void screen_free(browser_window *w) {
    struct unlock_ui *u = w->unlock;
    w->unlock = NULL;
    for (int i = 0; i < STP_F_COUNT; ++i) tf_free(&u->field[i]);
    free(u);
}

int unlock_run(browser_window *w, const char *dir) {
    struct unlock_ui *u = screen_new(w, dir);
    if (u == NULL) return 0;
    while (w->running && !u->done) {
        while (wl_display_prepare_read(w->display) != 0) wl_display_dispatch_pending(w->display);
        wl_display_flush(w->display);
        if (u->done || !w->running) { wl_display_cancel_read(w->display); break; }
        struct pollfd p[2] = { { .fd = wl_display_get_fd(w->display), .events = POLLIN },
                               { .fd = w->repeat_timer_fd, .events = POLLIN } };
        int r = poll(p, 2, -1);
        if (r > 0 && (p[0].revents & POLLIN)) {
            if (wl_display_read_events(w->display) == -1 || wl_display_dispatch_pending(w->display) == -1) w->running = 0;
        } else {
            wl_display_cancel_read(w->display);
            if ((r < 0 && errno != EINTR) || (r > 0 && (p[0].revents & (POLLHUP | POLLERR)))) w->running = 0;
        }
        uint64_t times;
        if (r > 0 && (p[1].revents & POLLIN) && read(w->repeat_timer_fd, &times, sizeof times) > 0 && !u->done)
            key_repeat_fire(w);
    }
    int ok = u->ok;
    screen_free(w);
    return ok;
}

/* --- locking a running window (spec/profile.md 7) --- */

/* Counts the time the machine slept, unlike now_ms. */
static uint64_t lock_clock(void) {
    struct timespec ts;
    clock_gettime(CLOCK_BOOTTIME, &ts);
    return (uint64_t)ts.tv_sec * 1000u + (uint64_t)ts.tv_nsec / 1000000u;
}

static int can_lock(const browser_window *w) { return w->profile_rw && profile_has_password(w->profile.dir) == 1; }

static void cover(browser_window *w) {
    if (w->prefs.lock_drop) tabs_sleep(w);
    xl_forget();
    tsh_forget_text();
    (void)ext_storage_flush(w, now_ms(), 1);
    const int no_marks = bookmarks_forget(w);
    const int saved = profile_save(&w->profile, &w->prefs) == PROFILE_OK;
    seal_trails(w, 1);
    if (profile_suspend(&w->profile) != 0) { w->running = 0; return; }
    hc_suspend(w->http_cache);
    struct unlock_ui *u = screen_new(w, w->profile.dir);
    if (u == NULL) { w->running = 0; return; }       /* a window that cannot lock does not stay open */
    u->midway = w->prefs.lock_drop ? 2 : 1;
    u->forgot = saved;
    u->no_marks = no_marks;
    if (saved) prefs_history_forget(&w->prefs);
    marks_refresh(w);
    if (w->freebug != NULL && w->freebug->visible) freebug_toggle(w);   /* a second window, with the page's insides */
    w->menu_open = 0;
    w->dragging_scroll = w->iscroll_drag = 0;
    key_repeat_stop(w);
    memset(w->keys_sent, 0, sizeof w->keys_sent);    /* no page hears a key let go from here on */
    set_cursor(w, 0);
    redraw(w);
}

void lock_now(browser_window *w) {
    if (w->unlock != NULL) return;
    if (can_lock(w)) { cover(w); return; }
    open_internal(w, "about:preferences?cat=privacy");
    browser_set_status(&w->bs, w->profile_rw ? "Set a master password first: it is what unlocks Freedom."
                                             : "This session saves nothing, so there is no password to lock it with.", now_ms());
    redraw(w);
}

int lock_used(browser_window *w) {
    uint64_t now = lock_clock();
    if (w->unlock == NULL && w->used_ms != 0 && ilk_wait_ms(now, w->used_ms, w->prefs.lock_minutes) == 0 && can_lock(w)) {
        cover(w);
        return 1;
    }
    w->used_ms = now;
    return 0;
}

int lock_step(browser_window *w) {
    if (w->unlock != NULL) {
        if (!w->unlock->done) return -1;
        screen_free(w);
        w->used_ms = lock_clock();
        tab_wake(w);
        redraw(w);
    }
    uint64_t now = lock_clock();
    /* Only what the user chose to watch: an advertisement in a loop must not keep the window open. */
    int watching = (w->video_active && !w->video_paused) || (w->fullscreen && mse_timeout(w, now_ms()) >= 0);
    if (w->used_ms == 0 || watching) w->used_ms = now;
    int wait = ilk_wait_ms(now, w->used_ms, w->prefs.lock_minutes);
    if (wait != 0) return wait;
    if (can_lock(w)) { cover(w); return -1; }
    w->used_ms = now;                                /* no password: ask again in a while */
    return ilk_wait_ms(now, now, w->prefs.lock_minutes);
}
