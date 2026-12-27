/*
 * bui_settings -- about:preferences: the native settings panel (spec/settings_page.md). Every
 * rectangle comes from settings_page (pure); this file paints it, routes the pointer and the
 * keyboard to it, and applies what the user chose to the window, the sealed profile and the
 * host lists. No page, no worker and no network take part: there is nothing here to fail to load.
 */

#define _GNU_SOURCE

#include "bui_shared.h"
#include "freedom_build.h"
#include "cert_log.h"

#define SET_NOTE_MAX 200

struct settings_panel {
    char aged[256];                   /* logs_note */
    stp_cat   cat;
    stp_list  list;
    tf_field  field[STP_F_COUNT];
    panel_ui  ui;
    char    **hosts;                 /* the open list, filtered and sorted */
    size_t    n_hosts;
    char      more[64], zoom[16], saved[160], list_note[HE_MAX_HOST + 96], id_note[SET_NOTE_MAX];
    char      lang_now[IDN_LANG_MAX];
    char      engine_note[SET_NOTE_MAX];
    char      ext_note[2 * PATH_MAX + 2 * XI_NAME_MAX + 160];
    const char *engine_name[URL_SE_COUNT];
    ext_entry exts[STP_MAX_EXTS];
    const char *ext_name[STP_MAX_EXTS];
    unsigned char ext_on[STP_MAX_EXTS];
    size_t    n_exts;
    const char *opt_name[STP_MAX_EXTS];   /* loaded extensions with an options page */
    size_t    opt_ext[STP_MAX_EXTS], n_opts;
    char      pw_note[SET_NOTE_MAX];
    char      lists_note[SET_NOTE_MAX];
    stp_lock  lock;
    stp_layout layout;
};

_Static_assert((int)STP_THEME_LIGHT == (int)UI_THEME_LIGHT && (int)STP_THEME_DARK == (int)UI_THEME_DARK
               && (int)STP_THEME_SEPIA == (int)UI_THEME_SEPIA, "settings theme values mirror ui_theme_mode");
_Static_assert((int)STP_JS_OFF == (int)JSP_OFF && (int)STP_JS_ALLOWLIST == (int)JSP_ALLOWLIST
               && (int)STP_JS_ON == (int)JSP_ON, "settings JS values mirror jsp_mode");

/* --- snapshot --- */

static hb_set *list_set(const browser_window *w, stp_list l) { return l == STP_LIST_JS ? w->js_hosts : w->hosts; }
static hb_list list_side(stp_list l) { return l == STP_LIST_BLOCK ? HB_LIST_BLOCK : HB_LIST_ALLOW; }
static int list_window_id(stp_list l) {
    return l == STP_LIST_JS ? HOSTLIST_JS : l == STP_LIST_BLOCK ? HOSTLIST_BLOCK : HOSTLIST_ALLOW;
}

static void hosts_free(struct settings_panel *p) {
    for (size_t i = 0; i < p->n_hosts; ++i) free(p->hosts[i]);
    free(p->hosts);
    p->hosts = NULL;
    p->n_hosts = 0;
}

typedef struct host_pick { const char *want; const char **v; size_t n, cap; } host_pick;

static int pick_host(void *ctx, const char *domain) {
    host_pick *k = (host_pick *)ctx;
    if (k->want[0] != '\0' && strcasestr(domain, k->want) == NULL) return 0;
    if (k->n < k->cap) k->v[k->n++] = domain;
    return 0;
}

static int by_name(const void *a, const void *b) { return strcmp(*(const char *const *)a, *(const char *const *)b); }

/* The open list again: after an edit, another list or another filter. */
static void hosts_refresh(browser_window *w) {
    struct settings_panel *p = w->settings;
    hosts_free(p);
    p->more[0] = '\0';
    const hb_set *s = list_set(w, p->list);
    size_t total = hb_count(s, list_side(p->list));
    if (total == 0) return;
    host_pick k = { tf_text(&p->field[STP_F_HOST]), (const char **)calloc(total, sizeof(char *)), 0, total };
    if (k.v == NULL) return;
    hb_each(s, list_side(p->list), pick_host, &k);
    if (k.n > 1) qsort(k.v, k.n, sizeof *k.v, by_name);
    size_t show = k.n < STP_MAX_HOSTS ? k.n : STP_MAX_HOSTS;
    p->hosts = (char **)calloc(show ? show : 1, sizeof *p->hosts);
    for (size_t i = 0; p->hosts != NULL && i < show; ++i) {
        p->hosts[p->n_hosts] = strdup(k.v[i]);
        if (p->hosts[p->n_hosts] != NULL) ++p->n_hosts;
    }
    if (k.n > show) snprintf(p->more, sizeof p->more, "And %zu more: type to narrow the list.", k.n - show);
    free(k.v);
}

/* What is installed, switched off or not. */
static void exts_refresh(browser_window *w) {
    struct settings_panel *p = w->settings;
    p->n_opts = 0;
    p->n_exts = addons_list(w, p->exts, STP_MAX_EXTS);
    for (size_t i = 0; i < p->n_exts; ++i) {
        p->ext_name[i] = p->exts[i].shown;
        p->ext_on[i] = (unsigned char)p->exts[i].on;
    }
    for (size_t i = 0; i < wxs_count(w->webext) && p->n_opts < STP_MAX_EXTS; ++i)
        if (wxs_options(w->webext, i) != NULL && wxs_name(w->webext, i) != NULL) {
            p->opt_name[p->n_opts] = wxs_name(w->webext, i);
            p->opt_ext[p->n_opts++] = i;
        }
}

void settings_exts_changed(browser_window *w) {
    if (w->settings != NULL) exts_refresh(w);
}

static void identity_to_fields(browser_window *w) {
    struct settings_panel *p = w->settings;
    const idn_config *id = &w->identity;
    char num[32];
    (void)tf_set(&p->field[STP_F_UA], id->user_agent);
    (void)tf_set(&p->field[STP_F_LANG], id->languages);
    tf_clear(&p->field[STP_F_LAT]); tf_clear(&p->field[STP_F_LON]); tf_clear(&p->field[STP_F_ACC]);
    if (id->geo_mode != IDN_GEO_FIXED) return;
    snprintf(num, sizeof num, "%.6f", id->geo_lat);        (void)tf_set(&p->field[STP_F_LAT], num);
    snprintf(num, sizeof num, "%.6f", id->geo_lon);        (void)tf_set(&p->field[STP_F_LON], num);
    snprintf(num, sizeof num, "%.0f", id->geo_accuracy_m); (void)tf_set(&p->field[STP_F_ACC], num);
}

static unsigned bit(stp_opt o, int on) { return on ? 1u << (unsigned)o : 0u; }

const char *logs_note(char *out, size_t cap) {
    const int days = clg_days_left(clg_known(), time(NULL));
    if (days > CLG_WARN_DAYS) return NULL;
    if (days > 0) snprintf(out, cap, "This version is getting old: in %d day%s it stops noticing certificates issued in secret. Install a newer one.",
                           days, days == 1 ? "" : "s");
    else snprintf(out, cap, "This version is too old to notice certificates issued in secret. Everything else is still verified. Install a newer one.");
    return out;
}

/* Lays the panel out from the window's state as it is now. */
static stp_layout *panel_layout(browser_window *w, cairo_t *cr) {
    struct settings_panel *p = w->settings;
    const idn_config *id = &w->identity;
    size_t links = 0;
    bm_count(w->bookmarks, &links, NULL);
    snprintf(p->zoom, sizeof p->zoom, "%d%%", w->zoom_pct);
    snprintf(p->saved, sizeof p->saved, "%zu history entries and %zu bookmarks, encrypted with a key of this device.",
             w->prefs.history_len, links);
    (void)idn_primary_language(id, p->lang_now, sizeof p->lang_now);
    stp_state s;
    memset(&s, 0, sizeof s);
    s.cat = p->cat;
    s.search = tf_text(&p->field[STP_F_SEARCH]);
    s.on = bit(STP_OPT_FORCE_COLORS, w->force_theme) | bit(STP_OPT_IMAGES, w->caps.images)
         | bit(STP_OPT_CSS, w->caps.css) | bit(STP_OPT_READER, w->reader) | bit(STP_OPT_SMOOTH, !w->smooth_off)
         | bit(STP_OPT_HISTORY, w->prefs.remember_history) | bit(STP_OPT_CACHE, w->prefs.disk_cache)
         | bit(STP_OPT_AA_CSS, (id->auto_allow & IDN_AA_CSS) != 0) | bit(STP_OPT_AA_JS, (id->auto_allow & IDN_AA_JS) != 0)
         | bit(STP_OPT_AA_RES, (id->auto_allow & IDN_AA_RES) != 0) | bit(STP_OPT_TOR, w->net_cfg.tor_enabled)
         | bit(STP_OPT_I2P, w->net_cfg.i2p_enabled) | bit(STP_OPT_IMPERSONATE, w->impersonate_optin)
         | bit(STP_OPT_NO_GOOGLE, w->prefs.refuse_google) | bit(STP_OPT_DOH, w->prefs.doh)
         | bit(STP_OPT_LOCK_DROP, w->prefs.lock_drop);
    s.theme = (stp_theme)w->theme_mode;
    s.js = (stp_js)w->js_mode;
    s.zoom = p->zoom;
    s.saved = p->saved;
    s.list = p->list;
    s.hosts = (const char *const *)p->hosts;
    s.n_hosts = p->n_hosts;
    s.hosts_more = p->more[0] != '\0' ? p->more : NULL;
    s.build = freedom_build;
    s.logs_note = logs_note(p->aged, sizeof p->aged);
    s.exts = p->ext_name; s.ext_on = p->ext_on; s.n_exts = p->n_exts;
    s.ext_opts = p->opt_name; s.n_ext_opts = p->n_opts;
    s.ua_now = idn_user_agent(id);
    s.lang_now = p->lang_now;
    s.geo_on = id->geo_mode == IDN_GEO_FIXED;
    s.id_note = p->id_note[0] != '\0' ? p->id_note : NULL;
    s.list_note = p->list_note[0] != '\0' ? p->list_note : NULL;
    for (int e = 0; e < URL_SE_COUNT; ++e) p->engine_name[e] = url_search_engine_name((url_search_engine)e);
    s.engines = p->engine_name;
    s.n_engines = URL_SE_COUNT;
    s.engine = w->prefs.search_engine;
    s.engine_note = p->engine_note[0] != '\0' ? p->engine_note : NULL;
    s.ext_note = p->ext_note[0] != '\0' ? p->ext_note : NULL;
    s.lock = p->lock;
    s.pw_note = p->pw_note[0] != '\0' ? p->pw_note : NULL;
    s.lock_minutes = w->prefs.lock_minutes;
    s.lists_home = w->sites.home == SLT_SEALED ? STP_LISTS_SEALED : w->sites.home == SLT_FILES ? STP_LISTS_FILES : STP_LISTS_SESSION;
    if (s.lists_home == STP_LISTS_FILES && !w->profile_rw) s.lists_home = STP_LISTS_SESSION;   /* nowhere to encrypt them */
    s.lists_files = slt_has_files(&w->sites);
    s.lists_note = p->lists_note[0] != '\0' ? p->lists_note : NULL;
    stp_build(&s, (double)w->width, w->scroll, panel_measure, cr, &p->layout);
    w->content_total_h = p->layout.total_h;
    return &p->layout;
}

/* The layout for an input event: the state may have changed since the last paint. */
static stp_layout *panel_layout_now(browser_window *w) {
    if (w->cairo_surface == NULL) return &w->settings->layout;
    cairo_t *cr = cairo_create(w->cairo_surface);
    stp_layout *l = panel_layout(w, cr);
    cairo_destroy(cr);
    return l;
}

/* --- applying --- */

/* Forgets the persistent history (the bookmarks stay). */
static void forget_history(browser_window *w) {
    for (size_t h = 0; h < w->prefs.history_len; ++h) free(w->prefs.history[h]);
    free(w->prefs.history);
    w->prefs.history = NULL;
    w->prefs.history_len = 0;
}

static void toggle_option(browser_window *w, stp_opt o) {
    unsigned aa = o == STP_OPT_AA_CSS ? IDN_AA_CSS : o == STP_OPT_AA_JS ? IDN_AA_JS : o == STP_OPT_AA_RES ? IDN_AA_RES : 0u;
    switch (o) {
        case STP_OPT_FORCE_COLORS: w->force_theme = !w->force_theme; break;
        case STP_OPT_IMAGES:       w->caps.images = !w->caps.images; break;
        case STP_OPT_CSS:          w->caps.css = !w->caps.css; break;
        case STP_OPT_READER:       w->reader = !w->reader; break;
        case STP_OPT_SMOOTH:       w->smooth_off = !w->smooth_off; w->prefs.smooth = !w->smooth_off; break;
        case STP_OPT_HISTORY:
            w->prefs.remember_history = !w->prefs.remember_history;
            if (!w->prefs.remember_history) forget_history(w);   /* Zero Knowledge: off also forgets */
            break;
        case STP_OPT_CACHE:
            w->prefs.disk_cache = !w->prefs.disk_cache;
            http_cache_enable(w, w->prefs.disk_cache);
            break;
        case STP_OPT_TOR:          /* one switch: Tor for .onion and for the clearnet */
            w->net_cfg.tor_enabled = !w->net_cfg.tor_enabled;
            w->net_cfg.torify_clearnet = w->net_cfg.tor_enabled;
            break;
        case STP_OPT_I2P:          w->net_cfg.i2p_enabled = !w->net_cfg.i2p_enabled; break;
        case STP_OPT_DOH:          w->prefs.doh = !w->prefs.doh; break;
        case STP_OPT_LOCK_DROP:    w->prefs.lock_drop = !w->prefs.lock_drop; break;
        case STP_OPT_NO_GOOGLE:
            w->prefs.refuse_google = !w->prefs.refuse_google;
            net_ctx_lock(w);
            hb_refuse_google(w->hosts, w->prefs.refuse_google);
            net_ctx_unlock(w);
            break;
        case STP_OPT_IMPERSONATE:
            w->impersonate_optin = !w->impersonate_optin;
            w->prefs.impersonate = w->impersonate_optin;
            break;
        default:                   w->identity.auto_allow ^= aa; identity_commit(w); return;
    }
    apply_theme(w);
    profile_sync(w);
}

static void edit_host(browser_window *w, const char *host, int add) {
    struct settings_panel *p = w->settings;
    const char *file = stp_list_file(p->list);
    int r = host_list_edit(w, list_window_id(p->list), host, add);
    if (r == LIST_APPENDED)
        snprintf(p->list_note, sizeof p->list_note, "%s %s. Open pages change when they are reloaded.", host,
                 add ? "added" : "removed");
    else
        snprintf(p->list_note, sizeof p->list_note, "%s",
                 r == LIST_DUPLICATE ? "That site is already on this list."
               : r == LIST_ERR_HOST  ? "That is not a site name. Write it like example.com."
                                     : "The list could not be saved.");
    if (r == LIST_APPENDED && add) tf_clear(&p->field[STP_F_HOST]);
    if (r != LIST_APPENDED && getenv("FREEDOM_TRACE_FETCH") != NULL) fprintf(stderr, "settings: %s: edit %d\n", file, r);
    hosts_refresh(w);
}

/* The engine the address bar searches. Its host goes on the trusted and JavaScript lists first:
 * without them it fails the strict TLS policy or cannot run its scripts. Fails closed: if a list
 * cannot be written, the engine does not change (spec/settings_page.md "Buscador"). */
static void choose_engine(browser_window *w, int e) {
    struct settings_panel *p = w->settings;
    if (e < 0 || e >= (int)URL_SE_COUNT) return;
    const char *host = url_search_engine_host((url_search_engine)e);
    int added = 0;
    if (host_list_ensure(w, HOSTLIST_ALLOW, host, &added) != 0 || host_list_ensure(w, HOSTLIST_JS, host, &added) != 0) {
        snprintf(p->engine_note, sizeof p->engine_note,
                 "Not changed: %s could not be added to the site lists (the configuration directory is not writable).", host);
        return;
    }
    w->prefs.search_engine = e;
    profile_sync(w);
    if (added)
        snprintf(p->engine_note, sizeof p->engine_note, "%s was added to the trusted and JavaScript sites.", host);
    else
        p->engine_note[0] = '\0';
    hosts_refresh(w);
}

/* "https://www.example.com/path" pasted into the field is the host example page has. */
static void add_typed_host(browser_window *w) {
    struct settings_panel *p = w->settings;
    const char *t = tf_text(&p->field[STP_F_HOST]);
    char host[HE_MAX_HOST + 1];
    while (*t == ' ') ++t;
    const char *s = strstr(t, "://");
    if (s != NULL) t = s + 3;
    size_t n = strcspn(t, "/:?# ");
    if (n > HE_MAX_HOST) n = HE_MAX_HOST;
    memcpy(host, t, n);
    host[n] = '\0';
    edit_host(w, host, 1);
}

/* Number in a field; 0 and *v on success. Empty or trailing text fails. */
static int field_number(const tf_field *f, double *v) {
    const char *t = tf_text(f);
    char *end = NULL;
    *v = strtod(t, &end);
    if (end == t) return -1;
    while (*end == ' ') ++end;
    return (*end == '\0' && isfinite(*v)) ? 0 : -1;
}

static void save_identity(browser_window *w) {
    struct settings_panel *p = w->settings;
    idn_config id = w->identity;             /* all or nothing */
    const char *bad = NULL;
    if (idn_set_user_agent(&id, tf_text(&p->field[STP_F_UA])) != 0) bad = "The User-Agent is too long or has characters a header cannot carry.";
    else if (idn_set_languages(&id, tf_text(&p->field[STP_F_LANG])) != 0) bad = "Write the languages like: es-CL, es, en";
    else if (tf_len(&p->field[STP_F_LAT]) + tf_len(&p->field[STP_F_LON]) + tf_len(&p->field[STP_F_ACC]) == 0) idn_clear_geo(&id);
    else {
        double lat, lon, acc = 1000.0;
        int acc_ok = tf_len(&p->field[STP_F_ACC]) == 0 || field_number(&p->field[STP_F_ACC], &acc) == 0;
        if (!acc_ok || field_number(&p->field[STP_F_LAT], &lat) != 0 || field_number(&p->field[STP_F_LON], &lon) != 0
            || idn_set_geo(&id, lat, lon, acc) != 0)
            bad = "The location needs a latitude from -90 to 90, a longitude from -180 to 180 and an accuracy of at least 1 meter.";
    }
    if (bad != NULL) {
        snprintf(p->id_note, sizeof p->id_note, "Not saved. %s", bad);
        return;
    }
    w->identity = id;
    identity_commit(w);
    identity_to_fields(w);
    snprintf(p->id_note, sizeof p->id_note, "Saved. Sites see it from the next page load.");
}

static void passwords_forget(struct settings_panel *p) {
    for (int f = STP_F_PW; f <= STP_F_PW_AGAIN; ++f) {
        p->field[f].secret = 1;
        tf_clear(&p->field[f]);
    }
}

static void lock_refresh(browser_window *w) {
    int has = w->profile_rw ? profile_has_password(w->profile.dir) : -1;
    w->settings->lock = has < 0 ? STP_LOCK_NA : has ? STP_LOCK_SET : STP_LOCK_NONE;
}

/* Sets or changes the master password, or takes it away (spec/profile.md 6). */
static void save_password(browser_window *w, int take_away) {
    struct settings_panel *p = w->settings;
    const tf_field *old = &p->field[STP_F_PW], *pw = &p->field[STP_F_PW_NEW], *again = &p->field[STP_F_PW_AGAIN];
    const char *say;
    if (!take_away && tf_len(pw) < PROFILE_PW_MIN) {
        say = "Not changed. The password needs at least 8 characters.";
    } else if (!take_away && strcmp(tf_text(pw), tf_text(again)) != 0) {
        say = "Not changed. The two passwords are different.";
    } else {
        switch (profile_set_password(w->profile.dir, tf_text(old), tf_len(old), take_away ? "" : tf_text(pw), take_away ? 0 : tf_len(pw))) {
            case PROFILE_OK:
                say = take_away ? "The master password was removed: Freedom starts without asking."
                                : "Saved. Freedom asks for it the next time it starts.";
                break;
            case PROFILE_ERR_AUTH: say = "Not changed. The current password is not that one."; break;
            default:               say = "Not changed. The key of the profile could not be written."; break;
        }
        passwords_forget(p);
    }
    snprintf(p->pw_note, sizeof p->pw_note, "%s", say);
    lock_refresh(w);
}

/* The site lists into the profile, or back to files (spec/site_lists.md). */
static void move_lists(browser_window *w, int seal) {
    struct settings_panel *p = w->settings;
    const char *say;
    switch ((slt_status)sites_move(w, seal)) {
        case SLT_OK:
            say = seal ? "Done: your site lists are encrypted and the text files are gone. Copies you made of them are still where you left them."
                       : "Done: your site lists are text files again.";
            break;
        case SLT_ERR_LINK: say = "Not changed. One of the files is a link to a file kept somewhere else."; break;
        case SLT_ERR_LEFT: say = "Moved, but the old copy could not be deleted: delete it by hand."; break;
        default:           say = "Not changed. The lists could not be written."; break;
    }
    snprintf(p->lists_note, sizeof p->lists_note, "%s", say);
    hosts_refresh(w);
}

static void toggle_ext(browser_window *w, size_t i) {
    struct settings_panel *p = w->settings;
    if (i >= p->n_exts) return;
    if (addons_enable(w, &p->exts[i], !p->exts[i].on) != 0)
        browser_set_status(&w->bs, "The extension could not be changed: its directory is not writable.", now_ms());
    exts_refresh(w);
}

static void remove_ext(browser_window *w, size_t i) {
    struct settings_panel *p = w->settings;
    if (i >= p->n_exts) return;
    const ext_entry *e = &p->exts[i];
    switch (addons_remove(w, e)) {
        case ADDONS_REMOVED:
            snprintf(p->ext_note, sizeof p->ext_note, "%s was removed.", e->shown);
            break;
        case ADDONS_IS_FOLDER:
            snprintf(p->ext_note, sizeof p->ext_note, "%s is a folder: delete it yourself from %s.", e->name, e->dir);
            break;
        case ADDONS_NOT_REMOVED:
        default:
            snprintf(p->ext_note, sizeof p->ext_note, "%s could not be removed: its directory is not writable.", e->shown);
            break;
    }
    exts_refresh(w);
}

static void open_ext_options(browser_window *w, size_t i) {
    struct settings_panel *p = w->settings;
    if (i >= p->n_opts) return;
    const char *id = wxs_id(w->webext, p->opt_ext[i]), *page = wxs_options(w->webext, p->opt_ext[i]);
    char url[700];
    if (id == NULL || page == NULL) return;
    int n = snprintf(url, sizeof url, "moz-extension://%s/%s", id, page + (page[0] == '/'));
    if (n > 0 && (size_t)n < sizeof url) tab_new(w, url);
}

/* The package the user chose, asked about in the same panel as one of a store. */
static void install_picked(browser_window *w, const picker_for *who, char **paths, size_t n) {
    (void)who;
    struct settings_panel *p = w->settings;
    const char *why = NULL;
    if (n == 0 || p == NULL) return;
    p->ext_note[0] = '\0';
    if (addons_offer_file(w, paths[0], &why)) return;
    char name[FPK_LABEL_MAX];
    (void)fpk_label(strrchr(paths[0], '/') + 1, name, sizeof name);
    snprintf(p->ext_note, sizeof p->ext_note, "%s was not installed: %s", name, why);
}

static void activate(browser_window *w, stp_act act, int arg) {
    struct settings_panel *p = w->settings;
    switch (act) {
        case STP_ACT_CAT:
            p->cat = (stp_cat)arg;
            passwords_forget(p);
            tf_clear(&p->field[STP_F_SEARCH]);
            w->scroll = 0.0;
            break;
        case STP_ACT_OPT:    toggle_option(w, (stp_opt)arg); break;
        case STP_ACT_LOCK_AFTER: w->prefs.lock_minutes = arg; profile_sync(w); break;
        case STP_ACT_THEME:  w->theme_mode = arg; apply_theme(w); profile_sync(w); break;
        case STP_ACT_JS:     w->js_mode = (jsp_mode)arg; profile_sync(w); break;
        case STP_ACT_ZOOM:
            w->zoom_pct = arg < 0 ? zm_zoom_out(w->zoom_pct) : arg > 0 ? zm_zoom_in(w->zoom_pct) : zm_reset();
            apply_theme(w);
            profile_sync(w);
            break;
        case STP_ACT_LIST:
            p->list = (stp_list)arg;
            p->list_note[0] = '\0';
            hosts_refresh(w);
            break;
        case STP_ACT_HOST_ADD: add_typed_host(w); break;
        case STP_ACT_HOST_DEL:
            if (arg >= 0 && (size_t)arg < p->n_hosts) {
                char host[HE_MAX_HOST + 1];
                snprintf(host, sizeof host, "%s", p->hosts[arg]);   /* the list is rebuilt by the edit */
                edit_host(w, host, 0);
            }
            break;
        case STP_ACT_CLEAR_HISTORY: forget_history(w); profile_sync(w); break;
        case STP_ACT_CLEAR_CACHE:
            if (w->http_cache != NULL) hc_clear(w->http_cache);
            browser_set_status(&w->bs, "Cache emptied.", now_ms());
            break;
        case STP_ACT_ID_SAVE:  save_identity(w); break;
        case STP_ACT_PW_SAVE:   save_password(w, 0); break;
        case STP_ACT_PW_REMOVE: save_password(w, 1); break;
        case STP_ACT_LISTS_SEAL:  move_lists(w, 1); break;
        case STP_ACT_LISTS_FILES: move_lists(w, 0); break;
        case STP_ACT_ID_RESET: {
            unsigned aa = w->identity.auto_allow;    /* a site setting, not part of the identity */
            idn_defaults(&w->identity);
            w->identity.auto_allow = aa;
            identity_commit(w);
            identity_to_fields(w);
            snprintf(p->id_note, sizeof p->id_note, "The default identity is back.");
            break;
        }
        case STP_ACT_EXT:         toggle_ext(w, (size_t)arg); break;
        case STP_ACT_EXT_OPTIONS: open_ext_options(w, (size_t)arg); break;
        case STP_ACT_ENGINE:      choose_engine(w, arg); break;
        case STP_ACT_EXT_FILE:
            picker_open(w, "Install an extension", "Install", ".xpi,.crx,.zip", 0, install_picked, NULL);
            break;
        case STP_ACT_EXT_STORE:   if (stp_store_url(arg) != NULL) tab_new(w, stp_store_url(arg)); break;
        case STP_ACT_EXT_REMOVE:  remove_ext(w, (size_t)arg); break;
        default: break;
    }
}

/* --- window entry points --- */

void settings_free(browser_window *w) {
    if (w->settings == NULL) return;
    hosts_free(w->settings);
    for (int i = 0; i < STP_F_COUNT; ++i) tf_free(&w->settings->field[i]);
    free(w->settings);
    w->settings = NULL;
}

int settings_open(browser_window *w, const char *query) {
    if (w->settings == NULL) w->settings = (struct settings_panel *)calloc(1, sizeof *w->settings);
    if (w->settings == NULL) return -1;
    struct settings_panel *p = w->settings;
    if (query != NULL) p->cat = stp_cat_from_query(query);
    p->list_note[0] = p->id_note[0] = p->engine_note[0] = '\0';
    p->ext_note[0] = p->pw_note[0] = p->lists_note[0] = '\0';
    passwords_forget(p);
    lock_refresh(w);
    tf_clear(&p->field[STP_F_SEARCH]);
    tf_clear(&p->field[STP_F_HOST]);
    panel_focus(&p->ui, STP_ACT_NONE, 0, 0);
    p->ui.hot = STP_ACT_NONE;
    p->ui.field = p->field;
    hosts_refresh(w);
    exts_refresh(w);
    identity_to_fields(w);
    return 0;
}

tf_field *settings_field(browser_window *w) {
    if (w->settings->ui.focus != STP_ACT_FIELD) return NULL;
    return &w->settings->field[w->settings->ui.focus_arg];
}

void settings_field_changed(browser_window *w) {
    struct settings_panel *p = w->settings;
    if (p->ui.focus != STP_ACT_FIELD) return;
    if (p->ui.focus_arg == STP_F_SEARCH) w->scroll = 0.0;
    if (p->ui.focus_arg == STP_F_HOST) { p->list_note[0] = '\0'; hosts_refresh(w); }
}

void settings_press(browser_window *w, double x, double y) {
    struct settings_panel *p = w->settings;
    double top, h;
    content_geometry(w, &top, &h);
    const stp_item *it = stp_hit(panel_layout_now(w), x, y - top);
    if (it == NULL) { panel_focus(&p->ui, STP_ACT_NONE, 0, 0); return; }
    stp_item hit = *it;
    if (hit.kind == STP_K_FIELD) { panel_caret(w, &p->ui, &hit, x); return; }
    panel_focus(&p->ui, hit.act, hit.arg, 0);
    activate(w, (stp_act)hit.act, hit.arg);
}

int settings_hover(browser_window *w, double x, double y) {
    struct settings_panel *p = w->settings;
    double top, h;
    content_geometry(w, &top, &h);
    return panel_point(w, &p->ui, y >= top ? stp_hit(&p->layout, x, y - top) : NULL);
}

void settings_focus_search(browser_window *w) {
    w->url_bar_focused = 0;
    panel_focus(&w->settings->ui, STP_ACT_FIELD, STP_F_SEARCH, 0);
    tf_end(&w->settings->field[STP_F_SEARCH]);
    redraw(w);
}

int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl) {
    struct settings_panel *p = w->settings;
    if (ctrl) return 0;
    if (sym == XKB_KEY_Tab || sym == XKB_KEY_ISO_Left_Tab) {
        const stp_layout *l = panel_layout_now(w);
        int i = stp_step(l, stp_find(l, p->ui.focus, p->ui.focus_arg), sym == XKB_KEY_Tab ? 1 : -1);
        if (i >= 0) panel_focus(&p->ui, l->it[i].act, l->it[i].arg, 1);
        panel_reveal(w, &p->ui, panel_layout_now(w));
        return 1;
    }
    int enter = (sym == XKB_KEY_Return || sym == XKB_KEY_KP_Enter);
    tf_field *f = settings_field(w);
    if (f == NULL) {
        if (!enter && sym != XKB_KEY_space) return 0;          /* the arrows scroll */
        if (stp_find(panel_layout_now(w), p->ui.focus, p->ui.focus_arg) >= 0) activate(w, (stp_act)p->ui.focus, p->ui.focus_arg);
        return 1;
    }
    if (sym == XKB_KEY_Escape) {
        if (p->ui.focus_arg == STP_F_SEARCH && tf_len(f) > 0) { tf_clear(f); settings_field_changed(w); }
        else panel_focus(&p->ui, STP_ACT_NONE, 0, 0);
    } else if (enter) {
        if (p->ui.focus_arg == STP_F_HOST) add_typed_host(w);
        else if (p->ui.focus_arg >= STP_F_PW && p->ui.focus_arg <= STP_F_PW_AGAIN) save_password(w, 0);
        else if (p->ui.focus_arg != STP_F_SEARCH) save_identity(w);
    } else {
        int did = panel_edit(f, sym, utf8, n);
        if (did == 2) settings_field_changed(w);
        return did != 0;
    }
    return 1;
}

void settings_paint(cairo_t *cr, browser_window *w, double top, double h) {
    stp_layout *l = panel_layout(w, cr);
    double most = l->total_h > h ? l->total_h - h : 0.0;
    if (w->scroll > most) {                          /* the content got shorter */
        w->scroll = most;
        l = panel_layout(w, cr);
    }
    panel_page(cr, w, &w->settings->ui, l, top, h);
}
