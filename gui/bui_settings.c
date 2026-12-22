/*
 * bui_settings -- about:preferences: the native settings panel (spec/settings_page.md). Every
 * rectangle comes from settings_page (pure); this file paints it, routes the pointer and the
 * keyboard to it, and applies what the user chose to the window, the sealed profile and the
 * host lists. No page, no worker and no network take part: there is nothing here to fail to load.
 */

#define _GNU_SOURCE

#include "bui_shared.h"

#include <dirent.h>

#include "utf8_step.h"

#define SET_RADIUS   9.0
#define SET_CTL_R    6.0
#define SET_DIM      0.62
#define SET_CARET_W  1.4
#define SET_FIELD_PAD 10.0
#define SET_NOTE_MAX 200
#define SET_PI       3.14159265358979323846

typedef struct ext_entry { char dir[PATH_MAX]; char file[256]; char name[256]; char shown[256]; } ext_entry;

struct settings_panel {
    stp_cat   cat;
    stp_list  list;
    tf_field  field[STP_F_COUNT];
    stp_act   focus;                 /* what holds the keyboard: (act, arg) survives a relayout */
    int       focus_arg, focus_ring; /* ring: reached with Tab, so the focus is drawn */
    stp_act   hot;
    int       hot_arg;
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
    stp_layout layout;
};

_Static_assert((int)STP_THEME_LIGHT == (int)UI_THEME_LIGHT && (int)STP_THEME_DARK == (int)UI_THEME_DARK
               && (int)STP_THEME_SEPIA == (int)UI_THEME_SEPIA, "settings theme values mirror ui_theme_mode");
_Static_assert((int)STP_JS_OFF == (int)JSP_OFF && (int)STP_JS_ALLOWLIST == (int)JSP_ALLOWLIST
               && (int)STP_JS_ON == (int)JSP_ON, "settings JS values mirror jsp_mode");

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

static double measure(void *ctx, const char *s, size_t n, stp_font f) {
    cairo_t *cr = (cairo_t *)ctx;
    use_font(cr, f);
    return advance(cr, s, n);
}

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

static int ext_cmp(const void *a, const void *b) {
    return strcasecmp(((const ext_entry *)a)->name, ((const ext_entry *)b)->name);
}

/* What is installed in the extensions directories, switched off or not. */
static void exts_refresh(browser_window *w) {
    struct settings_panel *p = w->settings;
    p->n_exts = p->n_opts = 0;
    hcf_dirs hd;
    hcf_search_dirs_from_env(&hd);
    for (size_t d = 0; d < hd.n; ++d) {
        char dir[PATH_MAX];
        int r = snprintf(dir, sizeof dir, "%s/extensions", hd.path[d]);
        DIR *dp = (r > 0 && (size_t)r < sizeof dir) ? opendir(dir) : NULL;
        if (dp == NULL) continue;
        for (struct dirent *de; (de = readdir(dp)) != NULL && p->n_exts < STP_MAX_EXTS;) {
            if (de->d_name[0] == '.' || strlen(de->d_name) >= sizeof p->exts[0].file) continue;
            ext_entry *e = &p->exts[p->n_exts];
            snprintf(e->dir, sizeof e->dir, "%s", dir);
            snprintf(e->file, sizeof e->file, "%s", de->d_name);
            snprintf(e->name, sizeof e->name, "%s", de->d_name);
            if (wxs_is_disabled(e->name)) e->name[strlen(e->name) - (sizeof WXS_DISABLED_EXT - 1)] = '\0';
            ++p->n_exts;
        }
        closedir(dp);
    }
    qsort(p->exts, p->n_exts, sizeof p->exts[0], ext_cmp);
    for (size_t i = 0; i < p->n_exts; ++i) {
        ext_entry *e = &p->exts[i];
        char stem[256];
        snprintf(stem, sizeof stem, "%s", e->name);         /* the id webext_store gives a package */
        size_t sl = strlen(stem);
        if (sl > 4 && (strcmp(stem + sl - 4, ".xpi") == 0 || strcmp(stem + sl - 4, ".crx") == 0
                       || strcmp(stem + sl - 4, ".zip") == 0)) stem[sl - 4] = '\0';
        size_t k = wxs_ext_index(w->webext, stem);
        const char *nm = k != (size_t)-1 ? wxs_name(w->webext, k) : NULL;
        snprintf(e->shown, sizeof e->shown, "%s", (nm != NULL && nm[0] != '\0') ? nm : stem);
        p->ext_name[i] = e->shown;
        p->ext_on[i] = !wxs_is_disabled(p->exts[i].file);
    }
    for (size_t i = 0; i < wxs_count(w->webext) && p->n_opts < STP_MAX_EXTS; ++i)
        if (wxs_options(w->webext, i) != NULL && wxs_name(w->webext, i) != NULL) {
            p->opt_name[p->n_opts] = wxs_name(w->webext, i);
            p->opt_ext[p->n_opts++] = i;
        }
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

/* Lays the panel out from the window's state as it is now. */
static stp_layout *panel_layout(browser_window *w, cairo_t *cr) {
    struct settings_panel *p = w->settings;
    const idn_config *id = &w->identity;
    snprintf(p->zoom, sizeof p->zoom, "%d%%", w->zoom_pct);
    snprintf(p->saved, sizeof p->saved, "%zu history entries and %zu bookmarks, encrypted with a key of this device.",
             w->prefs.history_len, w->prefs.bookmarks_len);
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
         | bit(STP_OPT_I2P, w->net_cfg.i2p_enabled) | bit(STP_OPT_IMPERSONATE, w->impersonate_optin);
    s.theme = (stp_theme)w->theme_mode;
    s.js = (stp_js)w->js_mode;
    s.zoom = p->zoom;
    s.saved = p->saved;
    s.list = p->list;
    s.hosts = (const char *const *)p->hosts;
    s.n_hosts = p->n_hosts;
    s.hosts_more = p->more[0] != '\0' ? p->more : NULL;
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
    if (w->xi_pkg != NULL) {
        s.offer_name = w->xi.name[0] != '\0' ? w->xi.name : w->xi.id;
        s.offer_version = w->xi.version;
        s.offer_perms = w->xi.perms;
    }
    s.ext_note = p->ext_note[0] != '\0' ? p->ext_note : NULL;
    stp_build(&s, (double)w->width - UI_SCROLLBAR_W, w->scroll, measure, cr, &p->layout);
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
                                     : "The list could not be saved: the configuration directory is not writable.");
    if (r == LIST_APPENDED && add) tf_clear(&p->field[STP_F_HOST]);
    if (r != LIST_APPENDED && getenv("FREEDOM_TRACE_FETCH") != NULL) fprintf(stderr, "settings: %s: edit %d\n", file, r);
    hosts_refresh(w);
}

/* Makes host explicit on a list; 0 when it is there now. */
static int ensure_listed(browser_window *w, int sel, const char *host, int *added) {
    const hb_set *set = sel == HOSTLIST_JS ? w->js_hosts : w->hosts;
    if (hb_is_allowlisted(set, host)) return 0;
    int r = host_list_edit(w, sel, host, 1);
    if (r == LIST_APPENDED) *added = 1;
    return (r == LIST_APPENDED || r == LIST_DUPLICATE) ? 0 : -1;
}

/* The engine the address bar searches. Its host goes on the trusted and JavaScript lists first:
 * without them it fails the strict TLS policy or cannot run its scripts. Fails closed: if a list
 * cannot be written, the engine does not change (spec/settings_page.md "Buscador"). */
static void choose_engine(browser_window *w, int e) {
    struct settings_panel *p = w->settings;
    if (e < 0 || e >= (int)URL_SE_COUNT) return;
    const char *host = url_search_engine_host((url_search_engine)e);
    int added = 0;
    if (ensure_listed(w, HOSTLIST_ALLOW, host, &added) != 0 || ensure_listed(w, HOSTLIST_JS, host, &added) != 0) {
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

static void toggle_ext(browser_window *w, size_t i) {
    struct settings_panel *p = w->settings;
    if (i >= p->n_exts) return;
    const ext_entry *e = &p->exts[i];
    char from[PATH_MAX + 300], to[PATH_MAX + 300];
    int a = snprintf(from, sizeof from, "%s/%s", e->dir, e->file);
    int b = snprintf(to, sizeof to, "%s/%s%s", e->dir, e->name, p->ext_on[i] ? WXS_DISABLED_EXT : "");
    if (a <= 0 || b <= 0 || (size_t)a >= sizeof from || (size_t)b >= sizeof to) return;
    if (renameat2(AT_FDCWD, from, AT_FDCWD, to, RENAME_NOREPLACE) != 0)
        browser_set_status(&w->bs, "The extension could not be changed: its directory is not writable.", now_ms());
    else
        (void)ext_reload(w);
    exts_refresh(w);
}

/* The directory installs go to: the first configuration directory (FREEDOM_HOSTS_DIR, else
 * ~/.config/freedom) + "/extensions", created 0700. 0 when there is none. */
static int install_dir(char *out, size_t cap) {
    hcf_dirs hd;
    hcf_search_dirs_from_env(&hd);
    if (hd.n == 0) return 0;
    (void)mkdir(hd.path[0], 0700);
    int r = snprintf(out, cap, "%s/extensions", hd.path[0]);
    if (r <= 0 || (size_t)r >= cap) return 0;
    if (mkdir(out, 0700) != 0 && errno != EEXIST) return 0;
    return 1;
}

static void offer_drop(browser_window *w) {
    free(w->xi_pkg);
    w->xi_pkg = NULL;
    w->xi_len = 0;
    memset(&w->xi, 0, sizeof w->xi);
}

/* Writes the offered package beside its final name (0600, exclusive) and renames it in; a
 * package of the same file name is the same extension, so the new one replaces it. */
static void offer_install(browser_window *w) {
    struct settings_panel *p = w->settings;
    char dir[PATH_MAX], tmp[PATH_MAX + 32], dst[PATH_MAX + XI_FILE_MAX + 2];
    if (w->xi_pkg == NULL) return;
    int ok = install_dir(dir, sizeof dir);
    int a = ok ? snprintf(tmp, sizeof tmp, "%s/.install-XXXXXX", dir) : -1;
    int b = ok ? snprintf(dst, sizeof dst, "%s/%s", dir, w->xi.file) : -1;
    int fd = (a > 0 && (size_t)a < sizeof tmp && b > 0 && (size_t)b < sizeof dst) ? mkostemp(tmp, O_CLOEXEC) : -1;
    if (fd >= 0) {
        size_t off = 0;
        (void)fchmod(fd, 0600);
        while (ok && off < w->xi_len) {
            ssize_t n = write(fd, w->xi_pkg + off, w->xi_len - off);
            if (n < 0 && errno == EINTR) continue;
            if (n <= 0) ok = 0; else off += (size_t)n;
        }
        if (fsync(fd) != 0) ok = 0;
        if (close(fd) != 0) ok = 0;
        if (ok && rename(tmp, dst) != 0) ok = 0;
        if (!ok) unlink(tmp);
    } else {
        ok = 0;
    }
    if (ok && ext_reload(w) == 0)
        snprintf(p->ext_note, sizeof p->ext_note, "%s %s is installed and on. Pages opened from now on use it.",
                 w->xi.name, w->xi.version);
    else if (ok)
        snprintf(p->ext_note, sizeof p->ext_note, "%s %s was installed in %s. Restart Freedom to use it.",
                 w->xi.name, w->xi.version, dir);
    else
        snprintf(p->ext_note, sizeof p->ext_note, "%s could not be installed: the extensions directory is not writable.",
                 w->xi.name);
    offer_drop(w);
    exts_refresh(w);
}

/* Removes an installed package file. A folder is the user's own (a development copy): it is
 * never deleted from here. */
static void remove_ext(browser_window *w, size_t i) {
    struct settings_panel *p = w->settings;
    if (i >= p->n_exts) return;
    const ext_entry *e = &p->exts[i];
    char path[PATH_MAX + 300];
    int r = snprintf(path, sizeof path, "%s/%s", e->dir, e->file);
    struct stat st;
    if (r <= 0 || (size_t)r >= sizeof path || lstat(path, &st) != 0) return;
    if (S_ISDIR(st.st_mode))
        snprintf(p->ext_note, sizeof p->ext_note, "%s is a folder: delete it yourself from %s.", e->name, e->dir);
    else if (!S_ISREG(st.st_mode) || unlink(path) != 0)
        snprintf(p->ext_note, sizeof p->ext_note, "%s could not be removed: its directory is not writable.", e->name);
    else
        snprintf(p->ext_note, sizeof p->ext_note, ext_reload(w) == 0 ? "%s was removed."
                                                  : "%s was removed. Restart Freedom to unload it.", e->name);
    exts_refresh(w);
}

int settings_offer_extension(browser_window *w, const char *url, char *bytes, size_t len, char *why, size_t why_cap) {
    xi_info in;
    xi_status st = xi_check((const uint8_t *)bytes, len, &in);
    if (st != XI_OK) {
        snprintf(why, why_cap, "%s", xi_status_text(st));
        return 0;
    }
    offer_drop(w);
    w->xi_pkg = (uint8_t *)bytes;
    w->xi_len = len;
    w->xi = in;
    (void)url;
    return 1;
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

/* Moves the keyboard to (act, arg). */
static void set_focus(struct settings_panel *p, stp_act act, int arg, int ring) {
    p->focus = act;
    p->focus_arg = arg;
    p->focus_ring = ring;
}

static void activate(browser_window *w, stp_act act, int arg) {
    struct settings_panel *p = w->settings;
    switch (act) {
        case STP_ACT_CAT:
            p->cat = (stp_cat)arg;
            tf_clear(&p->field[STP_F_SEARCH]);
            w->scroll = 0.0;
            break;
        case STP_ACT_OPT:    toggle_option(w, (stp_opt)arg); break;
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
        case STP_ACT_EXT_ADD:     offer_install(w); break;
        case STP_ACT_EXT_CANCEL:
            snprintf(p->ext_note, sizeof p->ext_note, "%s was not installed.", w->xi.name);
            offer_drop(w);
            break;
        case STP_ACT_EXT_REMOVE:  remove_ext(w, (size_t)arg); break;
        default: break;
    }
}

/* --- window entry points --- */

int settings_shown(const browser_window *w) { return w->config_page && w->settings != NULL; }

void settings_free(browser_window *w) {
    offer_drop(w);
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
    if (w->xi_pkg == NULL) p->ext_note[0] = '\0';
    tf_clear(&p->field[STP_F_SEARCH]);
    tf_clear(&p->field[STP_F_HOST]);
    set_focus(p, STP_ACT_NONE, 0, 0);
    p->hot = STP_ACT_NONE;
    hosts_refresh(w);
    exts_refresh(w);
    identity_to_fields(w);
    return 0;
}

tf_field *settings_field(browser_window *w) {
    if (!settings_shown(w) || w->url_bar_focused || w->settings->focus != STP_ACT_FIELD) return NULL;
    return &w->settings->field[w->settings->focus_arg];
}

void settings_field_changed(browser_window *w) {
    struct settings_panel *p = w->settings;
    if (p->focus != STP_ACT_FIELD) return;
    if (p->focus_arg == STP_F_SEARCH) w->scroll = 0.0;
    if (p->focus_arg == STP_F_HOST) { p->list_note[0] = '\0'; hosts_refresh(w); }
}

/* Offset of field f's text so that its caret is inside room px. */
static double field_shift(cairo_t *cr, const tf_field *f, double room) {
    double at = advance(cr, tf_text(f), tf_cursor(f));
    return at > room ? at - room : 0.0;
}

void settings_press(browser_window *w, double x, double y) {
    struct settings_panel *p = w->settings;
    double top, h;
    content_geometry(w, &top, &h);
    const stp_item *it = stp_hit(panel_layout_now(w), x, y - top);
    if (it == NULL) { set_focus(p, STP_ACT_NONE, 0, 0); return; }
    stp_item hit = *it;
    if (hit.act == STP_ACT_FIELD) {                /* the caret goes where the click was */
        tf_field *f = &p->field[hit.arg];
        int had = p->focus == STP_ACT_FIELD && p->focus_arg == hit.arg;
        cairo_t *cr = cairo_create(w->cairo_surface);
        use_font(cr, STP_FONT_BODY);
        double px = x - hit.r.x - SET_FIELD_PAD + (had ? field_shift(cr, f, hit.r.w - 2.0 * SET_FIELD_PAD) : 0.0);
        size_t len = tf_len(f), at = 0;
        while (at < len) {
            size_t nx = u8_next(tf_text(f), len, at);
            double mid = (advance(cr, tf_text(f), at) + advance(cr, tf_text(f), nx)) / 2.0;
            if (px < mid) break;
            at = nx;
        }
        cairo_destroy(cr);
        f->cursor = at;
        set_focus(p, STP_ACT_FIELD, hit.arg, 0);
        return;
    }
    set_focus(p, hit.act, hit.arg, 0);
    activate(w, hit.act, hit.arg);
}

int settings_hover(browser_window *w, double x, double y) {
    struct settings_panel *p = w->settings;
    double top, h;
    content_geometry(w, &top, &h);
    const stp_item *it = y >= top ? stp_hit(&p->layout, x, y - top) : NULL;
    stp_act act = it != NULL ? it->act : STP_ACT_NONE;
    int arg = it != NULL ? it->arg : 0;
    if (act != p->hot || arg != p->hot_arg) { p->hot = act; p->hot_arg = arg; redraw(w); }
    return act == STP_ACT_NONE ? CSS_CUR_DEFAULT : act == STP_ACT_FIELD ? CSS_CUR_TEXT : CSS_CUR_POINTER;
}

/* Scrolls so that the focused control is on screen. */
static void reveal_focus(browser_window *w) {
    struct settings_panel *p = w->settings;
    double top, h;
    content_geometry(w, &top, &h);
    const stp_layout *l = panel_layout_now(w);
    int i = stp_find(l, p->focus, p->focus_arg);
    if (i < 0 || l->it[i].fixed) return;
    const stp_rect *r = &l->it[i].r;
    if (r->y < 16.0) w->scroll += r->y - 16.0;
    else if (r->y + r->h > h - 16.0) w->scroll += r->y + r->h - (h - 16.0);
    if (w->scroll < 0.0) w->scroll = 0.0;
}

void settings_focus_search(browser_window *w) {
    w->url_bar_focused = 0;
    set_focus(w->settings, STP_ACT_FIELD, STP_F_SEARCH, 0);
    tf_end(&w->settings->field[STP_F_SEARCH]);
    redraw(w);
}

int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl) {
    struct settings_panel *p = w->settings;
    if (ctrl) return 0;
    if (sym == XKB_KEY_Tab || sym == XKB_KEY_ISO_Left_Tab) {
        const stp_layout *l = panel_layout_now(w);
        int i = stp_step(l, stp_find(l, p->focus, p->focus_arg), sym == XKB_KEY_Tab ? 1 : -1);
        if (i >= 0) set_focus(p, l->it[i].act, l->it[i].arg, 1);
        reveal_focus(w);
        return 1;
    }
    int enter = (sym == XKB_KEY_Return || sym == XKB_KEY_KP_Enter);
    tf_field *f = settings_field(w);
    if (f == NULL) {
        if (!enter && sym != XKB_KEY_space) return 0;          /* the arrows scroll */
        if (stp_find(panel_layout_now(w), p->focus, p->focus_arg) >= 0) activate(w, p->focus, p->focus_arg);
        return 1;
    }
    if (sym == XKB_KEY_Escape) {
        if (p->focus_arg == STP_F_SEARCH && tf_len(f) > 0) { tf_clear(f); settings_field_changed(w); }
        else set_focus(p, STP_ACT_NONE, 0, 0);
    } else if (enter) {
        if (p->focus_arg == STP_F_HOST) add_typed_host(w);
        else if (p->focus_arg != STP_F_SEARCH) save_identity(w);
    } else if (sym == XKB_KEY_BackSpace) { tf_backspace(f); settings_field_changed(w); }
    else if (sym == XKB_KEY_Delete || sym == XKB_KEY_KP_Delete) { tf_delete(f); settings_field_changed(w); }
    else if (sym == XKB_KEY_Left)  tf_move(f, -1);
    else if (sym == XKB_KEY_Right) tf_move(f, 1);
    else if (sym == XKB_KEY_Home)  tf_home(f);
    else if (sym == XKB_KEY_End)   tf_end(f);
    else if (n > 0 && (unsigned char)utf8[0] >= 0x20 && utf8[0] != 0x7f) {
        for (int i = 0; i < n; ++i) (void)tf_insert(f, utf8[i]);
        settings_field_changed(w);
    } else return 0;
    return 1;
}

/* --- painting --- */

static void ink(cairo_t *cr, ui_rgb c, double a) { cairo_set_source_rgba(cr, c.r, c.g, c.b, a); }

/* Wrapped text from the top of a row; returns the y after its last line. */
static double draw_text(cairo_t *cr, const char *s, double x, double y, double w, stp_font f) {
    size_t len;
    while (s != NULL && *s != '\0') {
        size_t adv = stp_wrap(s, w, f, measure, cr, &len);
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

/* The 18 px line icon of a category, centred at (x, y). */
static void cat_icon(cairo_t *cr, stp_cat c, double x, double y) {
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
        default:                                                 /* information */
            cairo_arc(cr, x, y, 8.0, 0, 2.0 * SET_PI);
            cairo_move_to(cr, x, y - 0.5); cairo_line_to(cr, x, y + 4.0);
            cairo_move_to(cr, x, y - 4.0); cairo_line_to(cr, x, y - 3.9);
            break;
    }
    cairo_stroke(cr);
}

static void paint_field(cairo_t *cr, browser_window *w, const stp_item *it) {
    const ui_theme *th = &w->theme;
    const struct settings_panel *p = w->settings;
    const tf_field *f = &p->field[it->arg];
    int focused = !w->url_bar_focused && p->focus == STP_ACT_FIELD && p->focus_arg == it->arg;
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
        cairo_show_text(cr, tf_text(f));
        cairo_restore(cr);
    }
    if (focused) {
        set_rgb(cr, th->input_text);
        cairo_rectangle(cr, in.x + advance(cr, tf_text(f), tf_cursor(f)) - shift, in.y + 7.0, SET_CARET_W, in.h - 14.0);
        cairo_fill(cr);
    }
}

static void paint_item(cairo_t *cr, browser_window *w, const stp_item *it) {
    const ui_theme *th = &w->theme;
    const struct settings_panel *p = w->settings;
    const stp_rect r = it->r;
    int hot = it->act != STP_ACT_NONE && p->hot == it->act && p->hot_arg == it->arg;
    int ring = p->focus_ring && it->act != STP_ACT_NONE && it->act != STP_ACT_FIELD && p->focus == it->act && p->focus_arg == it->arg;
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
            cat_icon(cr, (stp_cat)it->arg, r.x + (it->label != NULL ? 20.0 : r.w / 2.0), cy);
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
            if (strong) ink(cr, th->accent, hot ? 0.85 : 1.0);
            else if (it->on) ink(cr, th->accent, 0.18);
            else ink(cr, th->text, hot ? 0.16 : 0.08);
            bui_round_rect(cr, r.x, r.y, r.w, r.h, SET_CTL_R);
            cairo_fill(cr);
            set_rgb(cr, strong ? th->content_bg : th->text);
            draw_label(cr, it->label, r, STP_FONT_BODY, 1);
            break;
        }
        case STP_K_FIELD: paint_field(cr, w, it); break;
        case STP_K_HOST:
            ink(cr, th->text, 0.10);
            cairo_rectangle(cr, r.x, r.y + r.h - 1.0, r.w, 1.0);
            cairo_fill(cr);
            set_rgb(cr, th->text);
            draw_label(cr, it->label, (stp_rect){ r.x + 2.0, r.y, it->text_w - 4.0, r.h }, STP_FONT_BODY, 0);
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

void settings_paint(cairo_t *cr, browser_window *w, double top, double h) {
    const ui_theme *th = &w->theme;
    stp_layout *l = panel_layout(w, cr);
    double most = l->total_h > h ? l->total_h - h : 0.0;
    if (w->scroll > most) {                          /* the content got shorter */
        w->scroll = most;
        l = panel_layout(w, cr);
    }
    cairo_save(cr);
    cairo_translate(cr, 0.0, top);
    ink(cr, th->text, 0.04);
    cairo_rectangle(cr, 0.0, 0.0, l->side_w, h);
    cairo_fill(cr);
    for (int pass = 0; pass < 2; ++pass) {
        cairo_save(cr);
        cairo_rectangle(cr, pass ? 0.0 : l->side_w, 0.0, pass ? l->side_w : (double)w->width - l->side_w, h);
        cairo_clip(cr);
        for (int i = 0; i < l->n; ++i) {
            const stp_item *it = &l->it[i];
            if (it->fixed != pass || it->r.y > h || it->r.y + it->r.h < 0.0) continue;
            paint_item(cr, w, it);
        }
        cairo_restore(cr);
    }
    cairo_restore(cr);
}
