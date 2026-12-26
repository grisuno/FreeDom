/*
 * bui_load — page loading: fetch preparation, the persisted profile, host lists and the
 * network context the load threads read under g_net_mu (spec/page_load.md).
 */

#define _GNU_SOURCE

#include "bui_shared.h"
#include "header_ops.h"


/* --- page loading --- */

char *read_file(const char *path, size_t *out_len) {
    FILE *f = fopen(path, "rb");
    if (f == NULL) return NULL;
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return NULL; }
    long sz = ftell(f);
    if (sz < 0) { fclose(f); return NULL; }
    rewind(f);
    char *buf = (char *)malloc((size_t)sz + 1);
    if (buf == NULL) { fclose(f); return NULL; }
    size_t n = fread(buf, 1, (size_t)sz, f);
    fclose(f);
    buf[n] = '\0';
    if (out_len != NULL) *out_len = n;
    return buf;
}

/* Reads up to cap bytes of a local file; fails closed (NULL) if the file is larger
 * than cap or unreadable. Used for local images, so a giant local file cannot be
 * read whole into memory (anti-DoS, like the network image cap). */
uint8_t *read_file_bounded(const char *path, size_t cap, size_t *out_len) {
    FILE *f = fopen(path, "rb");
    if (f == NULL) return NULL;
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return NULL; }
    long sz = ftell(f);
    if (sz < 0 || (size_t)sz > cap) { fclose(f); return NULL; }
    rewind(f);
    uint8_t *buf = (uint8_t *)malloc((size_t)sz > 0 ? (size_t)sz : 1);
    if (buf == NULL) { fclose(f); return NULL; }
    size_t n = fread(buf, 1, (size_t)sz, f);
    fclose(f);
    if (out_len != NULL) *out_len = n;
    return buf;
}

/* Builds a "file:///<canonical absolute path>" origin from a local path (or passes
 * through a file:// URL's path). realpath canonicalizes; on failure (file gone, too
 * long) returns 0 and the caller proceeds with no origin (local images then simply
 * do not resolve). This origin makes a local page "act like https": relative
 * references and images resolve against it, confined to its own directory. */
int build_file_origin(const char *path_or_url, char *out, size_t outsz) {
    const char *path = url_is_file(path_or_url) ? url_file_path(path_or_url) : path_or_url;
    char abs[PATH_MAX];
    if (path == NULL || realpath(path, abs) == NULL) return 0;
    int n = snprintf(out, outsz, "file://%s", abs);
    return n > 0 && (size_t)n < outsz;
}

/* Builds the host filter from the user's .conf lists. Privacy by Default: block.conf
 * (a /etc/hosts-format blocklist) blocks trackers/ads and their subdomains; allow.conf
 * re-enables specific (sub)domains and wins over the blocklist. Directories are tried
 * in order -- $FREEDOM_HOSTS_DIR, then ~/.config/freedom, then the lists shipped with the binary (host_conf) --
 * and each that exists is loaded cumulatively. Returns NULL only on OOM (hb_check
 * then treats every host as allowed). */
hb_set *build_host_filter(void) {
    hcf_dirs dirs;
    hcf_search_dirs_from_env(&dirs);
    return hcf_load_filter(&dirs);
}

/* Builds the per-host JS allowlist from js.conf (same /etc/hosts format and search
 * order as the host filter). Loaded as HB_LIST_ALLOW so hb_is_allowlisted reports
 * membership (subdomains covered). Returns NULL on OOM (then no host is allowlisted,
 * so under JSP_ALLOWLIST no page runs JS -- fail closed). */
static hb_set *build_conf_allowlist(const char *fname) {
    hcf_dirs dirs;
    hcf_search_dirs_from_env(&dirs);
    return hcf_load_allowlist(&dirs, fname);
}

hb_set *build_js_filter(void)          { return build_conf_allowlist("js.conf"); }
/* No impersonate.conf: third signal is the user flag (FREEDOM_IMPERSONATE=1).
 * allow.conf AND js.conf AND this flag => TLS blend. Default 0 = hardened fallback. */
int build_impersonate_optin(void) {
    const char *e = getenv("FREEDOM_IMPERSONATE");
    if (e != NULL && e[0] != '\0' && !(e[0] == '0' && e[1] == '\0')) return 1;
    return 0;
}

/* The writable Freedom config dir: $FREEDOM_HOSTS_DIR if set, else ~/.config/freedom
 * (created if absent). Returns 0 on success. Mirrors the read search path so an edit
 * lands where build_host_filter/build_js_filter will read it back. */
int freedom_write_dir(char *out, size_t cap) {
    const char *env = getenv("FREEDOM_HOSTS_DIR");
    if (env != NULL && env[0] != '\0') {
        int n = snprintf(out, cap, "%s", env);
        return (n > 0 && (size_t)n < cap) ? 0 : -1;
    }
    const char *home = getenv("HOME");
    if (home == NULL || home[0] == '\0') return -1;
    char cfg[PATH_MAX];
    int n = snprintf(cfg, sizeof cfg, "%s/.config", home);
    if (n <= 0 || (size_t)n >= sizeof cfg) return -1;
    mkdir(cfg, 0700);                            /* ignore EEXIST */
    n = snprintf(out, cap, "%s/.config/freedom", home);
    if (n <= 0 || (size_t)n >= cap) return -1;
    mkdir(out, 0700);
    return 0;
}

/* Appends `host` to one of the user's .conf lists in the writable config dir, skipping a
 * duplicate. The host is hostile data with provenance: the pure hostedit validates it
 * fail-closed and builds the line. Touches the file only; reloading the in-memory filter is
 * the caller's job (the one place that knows when it is safe). */
static int list_append_host(const char *filename, const char *host) {
    char line[HE_MAX_HOST + 2];
    if (he_make_line(host, line, sizeof line) != HE_OK) return LIST_ERR_HOST;
    char dir[PATH_MAX], path[PATH_MAX];
    if (freedom_write_dir(dir, sizeof dir) != 0) return LIST_ERR_DIR;
    int pn = snprintf(path, sizeof path, "%s/%s", dir, filename);
    if (pn <= 0 || (size_t)pn >= sizeof path) return LIST_ERR_PATH;
    size_t cur_len = 0;
    uint8_t *cur = read_file_bounded(path, 1u << 20, &cur_len);
    if (cur != NULL) {
        char *txt = (cur_len <= (1u << 20)) ? (char *)malloc(cur_len + 1) : NULL;
        int dup = 0;
        if (txt != NULL) {
            memcpy(txt, cur, cur_len);
            txt[cur_len] = '\0';
            dup = he_text_has_host(txt, host);
            free(txt);
        }
        free(cur);
        if (dup) return LIST_DUPLICATE;
    }
    int fd = open(path, O_WRONLY | O_CREAT | O_APPEND, 0600);
    if (fd < 0 || write(fd, line, strlen(line)) != (ssize_t)strlen(line)) {
        if (fd >= 0) close(fd);
        return LIST_ERR_WRITE;
    }
    close(fd);
    return LIST_APPENDED;
}

/* The whole of one of the user's lists, NUL-terminated ("" when there is none). NULL: unreadable or OOM. */
static char *list_text(const char *path) {
    size_t len = 0;
    uint8_t *raw = read_file_bounded(path, HCF_MAX_FILE_BYTES, &len);
    if (raw == NULL && access(path, F_OK) == 0) return NULL;   /* there, but not readable: never replaced */
    char *txt = (len <= HCF_MAX_FILE_BYTES) ? (char *)malloc(len + 1) : NULL;
    if (txt != NULL) {
        if (raw != NULL) memcpy(txt, raw, len);
        txt[raw != NULL ? len : 0] = '\0';
    }
    free(raw);
    return txt;
}

/* Replaces path with txt: a temporary beside it, then rename. */
static int list_replace(const char *path, const char *txt) {
    char tmp[PATH_MAX + 8];
    int n = snprintf(tmp, sizeof tmp, "%s.XXXXXX", path);
    if (n <= 0 || (size_t)n >= sizeof tmp) return LIST_ERR_PATH;
    int fd = mkostemp(tmp, O_CLOEXEC);                /* 0600 */
    if (fd < 0) return LIST_ERR_WRITE;
    size_t left = strlen(txt);
    const char *p = txt;
    while (left > 0) {
        ssize_t w = write(fd, p, left);
        if (w < 0 && errno == EINTR) continue;
        if (w <= 0) break;
        p += w;
        left -= (size_t)w;
    }
    int ok = (left == 0 && fsync(fd) == 0);
    ok = (close(fd) == 0) && ok;
    if (ok && rename(tmp, path) == 0) return LIST_APPENDED;
    unlink(tmp);
    return LIST_ERR_WRITE;
}

static void reload_host_list(browser_window *w, int sel) {
    net_ctx_lock(w);   /* the live page's deferred requests read the lists (gui_async_fetch) */
    if (sel == HOSTLIST_JS) {
        hb_free(w->js_hosts);
        w->js_hosts = build_js_filter();
    } else {
        hb_free(w->hosts);
        w->hosts = build_host_filter();
        hb_refuse_google(w->hosts, w->prefs.refuse_google);
    }
    net_ctx_unlock(w);
    if (sel == HOSTLIST_ALLOW) load_favorites(w);  /* refresh omnibox favorites */
}

static int rewrite_list(const char *file, const char *host, he_edit op) {
    char real[PATH_MAX];                              /* a linked list keeps its link */
    const char *path = realpath(file, real) != NULL ? real : file;
    char *old = list_text(path);
    if (old == NULL) return LIST_ERR_WRITE;
    size_t cap = strlen(old) + strlen(host) + 4;
    char *now = (char *)malloc(cap);
    int r = LIST_ERR_WRITE;
    if (now != NULL) {
        he_status st = he_rewrite(old, host, op, now, cap);
        r = st == HE_OK ? list_replace(path, now) : st == HE_ERR_INVALID_HOST ? LIST_ERR_HOST : LIST_ERR_WRITE;
    }
    free(now);
    free(old);
    return r;
}

/* Adds host to one of the lists, or takes it out of it, and reloads the filter. A host a
 * read-only list still carries after that is taken out with "!host" (spec/hostblock.md). */
int host_list_edit(browser_window *w, int sel, const char *host, int add) {
    const char *file = (sel == HOSTLIST_BLOCK) ? "block.conf" : (sel == HOSTLIST_ALLOW) ? "allow.conf" : "js.conf";
    hb_list side = (sel == HOSTLIST_BLOCK) ? HB_LIST_BLOCK : HB_LIST_ALLOW;
    char line[HE_MAX_HOST + 2], dir[PATH_MAX], path[PATH_MAX];
    if (he_make_line(host, line, sizeof line) != HE_OK) return LIST_ERR_HOST;
    if (add && hb_lists(sel == HOSTLIST_JS ? w->js_hosts : w->hosts, side, host)) return LIST_DUPLICATE;
    if (freedom_write_dir(dir, sizeof dir) != 0) return LIST_ERR_DIR;
    int n = snprintf(path, sizeof path, "%s/%s", dir, file);
    if (n <= 0 || (size_t)n >= sizeof path) return LIST_ERR_PATH;
    int r = rewrite_list(path, host, add ? HE_EDIT_ADD : HE_EDIT_DROP);
    if (r != LIST_APPENDED) return r;
    reload_host_list(w, sel);
    if (!add && hb_lists(sel == HOSTLIST_JS ? w->js_hosts : w->hosts, side, host)) {
        r = rewrite_list(path, host, HE_EDIT_OFF);
        reload_host_list(w, sel);
    }
    return r;
}

int host_list_ensure(browser_window *w, int sel, const char *host, int *added) {
    if (hb_is_allowlisted(sel == HOSTLIST_JS ? w->js_hosts : w->hosts, host)) return 0;
    int r = host_list_edit(w, sel, host, 1);
    if (r == LIST_APPENDED) *added = 1;
    return (r == LIST_APPENDED || r == LIST_DUPLICATE) ? 0 : -1;
}

int site_trusted(const browser_window *w, const char *host) {
    return hb_is_allowlisted(w->hosts, host) && hb_is_allowlisted(w->js_hosts, host);
}

/* Takes off a list the entry that covers host: itself or a domain above it. */
static int host_list_uncover(browser_window *w, int sel, const char *host) {
    for (const char *d = host; d != NULL && hb_is_allowlisted(sel == HOSTLIST_JS ? w->js_hosts : w->hosts, host);) {
        if (hb_lists(sel == HOSTLIST_JS ? w->js_hosts : w->hosts, HB_LIST_ALLOW, d) && host_list_edit(w, sel, d, 0) != LIST_APPENDED)
            return -1;
        d = strchr(d, '.');
        if (d != NULL) ++d;
    }
    return hb_is_allowlisted(sel == HOSTLIST_JS ? w->js_hosts : w->hosts, host) ? -1 : 0;
}

int site_trust(browser_window *w, const char *host, int on) {
    char msg[HE_MAX_HOST + 96];
    int ok, allow_new = 0, js_new = 0;
    if (on) {
        ok = host_list_ensure(w, HOSTLIST_ALLOW, host, &allow_new) == 0 && host_list_ensure(w, HOSTLIST_JS, host, &js_new) == 0;
        if (!ok && allow_new) (void)host_list_edit(w, HOSTLIST_ALLOW, host, 0);
    } else {                                     /* JavaScript first: what is left if the other fails is the lesser grant */
        ok = host_list_uncover(w, HOSTLIST_JS, host) == 0;
        ok = host_list_uncover(w, HOSTLIST_ALLOW, host) == 0 && ok;
    }
    snprintf(msg, sizeof msg, !ok ? "%s: the site lists could not be written." : on ? "%s is a trusted site now."
                                                                                    : "%s is no longer a trusted site.", host);
    browser_set_status(&w->bs, msg, now_ms());
    return ok;
}

int page_listable_host(const browser_window *w, char *host, size_t cap) {
    char line[HE_MAX_HOST + 2];
    return rp_host_of(browser_current_url(&w->bs), host, cap) == 0 && he_make_line(host, line, sizeof line) == HE_OK;
}

/* Commits the queued auto-allow hosts to allow.conf and reloads the filter. GUI thread only, and
 * only where no fetch thread is alive (after the page's image pass). */
void aa_commit(browser_window *w) {
    pthread_mutex_lock(&w->aa_lock);
    size_t n = w->aa_n;
    char batch[AA_QUEUE_MAX][HE_MAX_HOST + 1];
    memcpy(batch, w->aa_host, n * sizeof batch[0]);
    w->aa_n = 0;
    pthread_mutex_unlock(&w->aa_lock);
    if (getenv("FREEDOM_TRACE_FETCH") != NULL && n != 0)
        fprintf(stderr, "aa[commit] %zu queued\n", n);
    if (n == 0) return;
    size_t added = 0;
    char names[200];
    names[0] = '\0';
    for (size_t i = 0; i < n; ++i) {
        if (list_append_host("allow.conf", batch[i]) != LIST_APPENDED) continue;
        if (added < 3) {
            size_t used = strlen(names);
            size_t space = sizeof names - used;
            int r = snprintf(names + used, space, "%s%.*s", added ? ", " : "",
                             (int)(HE_MAX_HOST), batch[i]);
            if (r < 0 || (size_t)r >= space) names[used] = '\0';   /* does not fit: leave it out */
        }
        ++added;
    }
    if (added == 0) return;
    reload_host_list(w, HOSTLIST_ALLOW);
    char msg[300];
    snprintf(msg, sizeof msg, "Auto-allowed %zu host%s: %s%s", added, added == 1 ? "" : "s",
             names, added > 3 ? ", ..." : "");
    browser_set_status(&w->bs, msg, now_ms());
}

/* Appends the current page's host to one of the user's .conf lists (block/allow/js),
 * then reloads the in-memory filter so it applies. Feedback goes through the status toast. */
int add_current_host_to_list(browser_window *w, int sel) {
    const char *filename = (sel == HOSTLIST_BLOCK) ? "block.conf"
                         : (sel == HOSTLIST_ALLOW) ? "allow.conf" : "js.conf";
    w->menu_open = 0;
    char host[HE_MAX_HOST + 1];
    if (rp_host_of(browser_current_url(&w->bs), host, sizeof host) != 0) {
        browser_set_status(&w->bs, "Cannot edit lists: this page has no host.", now_ms());
        return 0;
    }
    char msg[HE_MAX_HOST + 80];
    int r = host_list_edit(w, sel, host, 1);
    if (r == LIST_DUPLICATE) {
        snprintf(msg, sizeof msg, "%s is already in %s.", host, filename);
        browser_set_status(&w->bs, msg, now_ms());
        return 0;
    }
    if (r != LIST_APPENDED) {
        browser_set_status(&w->bs,
            r == LIST_ERR_HOST ? "Cannot edit lists: invalid host."
          : r == LIST_ERR_DIR  ? "Cannot edit lists: no writable config dir."
          : r == LIST_ERR_PATH ? "Cannot edit lists: path too long."
                               : "Cannot edit lists: write failed.", now_ms());
        return 0;
    }
    snprintf(msg, sizeof msg, "Added %s to %s. Reload to apply.", host, filename);
    browser_set_status(&w->bs, msg, now_ms());
    render_current(w);
    return 1;
}

/* Concatenates the allow.conf bodies along the same search path build_host_filter
 * uses into one string: the omnibox "favorites". Frees any previous value. Best-effort
 * (a missing/oversized file is skipped); on OOM favorites stays NULL (no suggestions). */
void load_favorites(browser_window *w) {
    free(w->favorites);
    w->favorites = NULL;
    char *acc = (char *)malloc(1);
    if (acc == NULL) return;
    acc[0] = '\0';
    size_t len = 0;

    hcf_dirs hd;
    hcf_search_dirs_from_env(&hd);
    const int nd = (int)hd.n;
    for (int i = 0; i < nd; ++i) {
        char path[PATH_MAX];
        int n = snprintf(path, sizeof path, "%s/allow.conf", hd.path[i]);
        if (n <= 0 || (size_t)n >= sizeof path) continue;
        size_t flen = 0;
        char *txt = read_file(path, &flen);
        if (txt == NULL) continue;
        if (len + flen + 2 > len && len + flen + 2 <= (1u << 20)) {
            char *na = (char *)realloc(acc, len + flen + 2);
            if (na != NULL) {
                acc = na;
                memcpy(acc + len, txt, flen);
                len += flen;
                acc[len++] = '\n';
                acc[len] = '\0';
            }
        }
        free(txt);
    }
    w->favorites = acc;
}

/* Recomputes the omnibox autocomplete suggestions for the current URL-bar text. Shown
 * only while the URL bar is focused and something is typed; otherwise cleared. Pure
 * matching: the user's own bookmarks/history first (prefs_suggest), then the
 * allow.conf favorites (he_suggest), deduplicated; no I/O. */
void omni_refresh(browser_window *w) {
    if (!w->url_bar_focused || w->bs.url_bar_len == 0) {
        w->omni_sugg_n = 0;
        w->omni_sel = -1;
        return;
    }
    bm_id hit[256];
    prefs_entry marks[256];
    size_t nm = 0, hits = bm_search(w->bookmarks, w->bs.url_bar, hit, sizeof hit / sizeof hit[0]);
    for (size_t i = 0; i < hits; ++i) {
        bm_info x;
        if (bm_get(w->bookmarks, hit[i], &x) == 0) marks[nm++] = (prefs_entry){ (char *)x.url, (char *)x.title };
    }
    int n = prefs_suggest(&w->prefs, marks, nm, w->bs.url_bar, (char *)w->omni_sugg,
                          sizeof w->omni_sugg[0], OMNI_MAX_SUGG);
    if (n < OMNI_MAX_SUGG && w->favorites != NULL) {
        char more[OMNI_MAX_SUGG][HE_MAX_HOST + 1];
        int m = he_suggest(w->favorites, w->bs.url_bar, more, OMNI_MAX_SUGG);
        for (int i = 0; i < m && n < OMNI_MAX_SUGG; ++i) {
            int dup = 0;
            for (int j = 0; j < n; ++j)
                if (strcmp(w->omni_sugg[j], more[i]) == 0) { dup = 1; break; }
            if (!dup) {
                memcpy(w->omni_sugg[n], more[i], sizeof more[i]);
                n++;
            }
        }
    }
    w->omni_sugg_n = n;
    if (n == 0) w->omni_sel = -1;
    else if (w->omni_sel >= n) w->omni_sel = n - 1;
}

/* --- persisted profile (Hito 10) --- */

/* Mirrors the session's persistable choices into w->prefs and seals them to disk.
 * Called after any preference change; with a read-only profile (absent config dir,
 * foreign/corrupt prefs.bin) it is memory-only, so the session still works. */
void profile_sync(browser_window *w) {
    w->prefs.theme_mode  = w->theme_mode;
    w->prefs.force_theme = w->force_theme;
    w->prefs.images      = w->caps.images ? 1 : 0;
    w->prefs.css         = w->caps.css ? 1 : 0;
    w->prefs.reader      = w->reader;
    w->prefs.js_mode     = (int)w->js_mode;
    w->prefs.tor         = w->net_cfg.tor_enabled;
    w->prefs.i2p         = w->net_cfg.i2p_enabled;
    w->prefs.torify      = w->net_cfg.torify_clearnet;
    w->prefs.zoom_pct    = w->zoom_pct;
    if (w->profile_rw) profile_save(&w->profile, &w->prefs);
}

/* Records a committed navigation in the persistent history (dedup + cap live in
 * prefs). Opt-out via the "Remember history" toggle; internal pages are never
 * recorded. Only URLs that already passed the pre-fetch gates reach this. */
void remember_visit(browser_window *w, const char *url) {
    if (!w->prefs.remember_history || url == NULL) return;
    if (strncmp(url, "about:", 6) == 0) return;
    if (prefs_history_add(&w->prefs, url) == PREFS_OK && w->profile_rw)
        profile_save(&w->profile, &w->prefs);
}

/* The pill's bookmark star: 0 hidden (nothing to bookmark: start page, about:), 1 the
 * page is not bookmarked, 2 it is (spec/chrome_layout.md, tanda 102). */
int bookmark_star_state(const browser_window *w) {
    const char *url = browser_current_url(&w->bs);
    if (!bm_url_ok(url)) return 0;
    return bm_find_url(w->bookmarks, url) != BM_NONE ? 2 : 1;
}

/* Copies a proxy "host:port" into dst: if the env value is unset/empty the default is
 * used; the literal "1" also means "use the default" (a convenient on-switch). Returns
 * 1 if the env var was set non-empty (the proxy should be enabled), else 0. */
static int proxy_addr_from_env(const char *envname, const char *deflt,
                               char *dst, size_t dstsz) {
    const char *v = getenv(envname);
    int enabled = (v != NULL && v[0] != '\0');
    const char *addr = (!enabled || strcmp(v, "1") == 0) ? deflt : v;
    snprintf(dst, dstsz, "%s", addr);
    return enabled;
}

/* Builds the Tor/I2P routing config from the environment (Privacy by Default: opt-in,
 * everything off unless explicitly enabled). FREEDOM_TOR_PROXY / FREEDOM_I2P_PROXY set
 * and enable each proxy ("1" => the default port); FREEDOM_TORIFY_CLEARNET=1 routes
 * ordinary clearnet through Tor too. The addresses are always seeded with the defaults
 * so the menu toggles work even when the env vars are absent. */
void init_net_config(browser_window *w) {
    memset(&w->net_cfg, 0, sizeof w->net_cfg);
    w->net_cfg.tor_enabled = proxy_addr_from_env("FREEDOM_TOR_PROXY", "127.0.0.1:9050",
                                                 w->tor_addr, sizeof w->tor_addr);
    w->net_cfg.i2p_enabled = proxy_addr_from_env("FREEDOM_I2P_PROXY", "127.0.0.1:4444",
                                                 w->i2p_addr, sizeof w->i2p_addr);
    const char *t = getenv("FREEDOM_TORIFY_CLEARNET");
    w->net_cfg.torify_clearnet = (t != NULL && strcmp(t, "1") == 0 && w->net_cfg.tor_enabled);
}

int is_https_url(const char *s) {
    return strncmp(s, "https://", 8) == 0;
}

static int is_http_url(const char *s) {
    return strncmp(s, "http://", 7) == 0;
}

/* A plain-http URL whose realm self-authenticates (an i2p eepsite today): it is
 * fetched over the network (through the overlay proxy), not read as a local file. */
int is_overlay_http_url(const char *s) {
    return is_http_url(s) && nr_realm_allows_http(nr_classify_url(s));
}

/* Extract hostname from https://host[:port][/path]. Returns 0 on parse failure. */
int host_from_url(const char *url, char *out, size_t outsz) {
    if (!is_https_url(url)) return 0;
    const char *p = url + 8; /* skip https:// */
    /* Optional userinfo (not expected). */
    const char *at = strchr(p, '@');
    if (at != NULL) p = at + 1;
    const char *slash = strchr(p, '/');
    const char *end = slash != NULL ? slash : p + strlen(p);
    const char *colon = memchr(p, ':', (size_t)(end - p));
    const char *host_end = colon != NULL ? colon : end;
    size_t len = (size_t)(host_end - p);
    if (len == 0 || len >= outsz) return 0;
    memcpy(out, p, len);
    out[len] = '\0';
    return 1;
}
/* An editable control gets a live text field; submit/button/hidden do not.
 * Checkboxes, radios, and selects are interactive (click toggles/opens) but
 * are not text-editable -- they are tracked via rebuild_inputs so clicks
 * dispatch to them, but they have no tf_field. */
static int input_is_interactive(int input_type) {
    return input_type == PV_IN_TEXT || input_type == PV_IN_PASSWORD
        || input_type == PV_IN_TEXTAREA || input_type == PV_IN_CHECKBOX
        || input_type == PV_IN_RADIO || input_type == PV_IN_SELECT
        || input_type == PV_IN_FILE;
}

int input_is_editable(int input_type) {
    return input_type == PV_IN_TEXT || input_type == PV_IN_PASSWORD
        || input_type == PV_IN_TEXTAREA;
}

/* Releases the live form-control states (the array; fields are inline). */
static void free_inputs(browser_window *w) {
    field_states_free(w->inputs, w->input_count);
    w->inputs = NULL;
    w->input_count = 0;
    w->focused_input = -1;
}

/* Releases the decoded image surfaces of the current page and the array. */
void free_images(browser_window *w) {
    for (size_t i = 0; i < w->image_count; ++i) {
        if (w->images[i].surface != NULL) cairo_surface_destroy(w->images[i].surface);
        free(w->images[i].href);
    }
    free(w->images);
    w->images = NULL;
    w->image_count = 0;
}

/* The decoded image for href (a doc block's URL), or NULL when it has none
 * (blocked / failed / never fetched). Matches by URL content, not block
 * identity: a worker result applied outside a fresh navigation (click, JS
 * timer) rebuilds w->doc from scratch, so the block pointer a slot was loaded
 * against no longer exists -- see the ui_image comment. */
const ui_image *find_image(const browser_window *w, const char *href) {
    if (href == NULL) return NULL;
    for (size_t i = 0; i < w->image_count; ++i) {
        if (w->images[i].href != NULL && strcmp(w->images[i].href, href) == 0)
            return &w->images[i];
    }
    return NULL;
}

/* Releases the decoded background-image surfaces of the current page and the
 * array (2026-07-16, mirrors free_images). */
void free_bg_images(browser_window *w) {
    for (size_t i = 0; i < w->bg_image_count; ++i) {
        if (w->bg_images[i].surface != NULL) cairo_surface_destroy(w->bg_images[i].surface);
        free(w->bg_images[i].url);
    }
    free(w->bg_images);
    w->bg_images = NULL;
    w->bg_image_count = 0;
}

/* The decoded background-image for url (a box's bg_image_url), or NULL when it
 * has none (unset / blocked / failed -- the caller paints as if there were no
 * background-image). Matches by URL content, not box identity; see find_image. */
const ui_bg_image *find_bg_image(const browser_window *w, const char *url) {
    if (url == NULL || url[0] == '\0') return NULL;
    const ui_bg_image *first = NULL;
    for (size_t i = 0; i < w->bg_image_count; ++i) {
        if (w->bg_images[i].url == NULL || strcmp(w->bg_images[i].url, url) != 0) continue;
        if (w->bg_images[i].surface != NULL) return &w->bg_images[i];   /* one that is loaded wins */
        if (first == NULL) first = &w->bg_images[i];
    }
    return first;
}

/* Sets a packed author color whose bits 24..30 carry its transparency (cv_parse_color_t7):
 * an opaque color is exactly set_rgb. */
void set_packed_rgba(cairo_t *cr, int col) {
    ui_rgb c = rgb_from_packed(col & 0xffffff);
    double a = 1.0 - (double)((col >> 24) & 0x7f) / 127.0;
    cairo_set_source_rgba(cr, c.r, c.g, c.b, a);
}

/* An <iframe> has no natural ratio (HTML 4.8.5): its height is the declared one, or what its
 * aspect-ratio gives the used width when none is declared. */
static double frame_auto_height(const rd_doc *doc, const rd_block *blk, double used_w, double decl_h) {
    const pv_box_def *d = (blk->own_box_id >= 0 && doc != NULL) ? rd_box_at(doc, (size_t)blk->own_box_id) : NULL;
    if (d != NULL && d->aspect_num > 0 && d->aspect_den > 0 && blk->video_h == PV_FRAME_DEF_H && !blk->img_h_css)
        return used_w * (double)d->aspect_den / (double)d->aspect_num;
    return decl_h;
}

double image_min_width(const rd_doc *doc, const rd_block *blk) {
    const pv_box_def *d = (blk->own_box_id >= 0 && doc != NULL) ? rd_box_at(doc, (size_t)blk->own_box_id) : NULL;
    return (d != NULL && d->box_min_w > 0) ? (double)d->box_min_w : 0.0;
}

/* min-height over a used size (CSS 2.1 10.4, 10.7): an automatic width keeps the ratio. */
static void image_floor_height(const rd_doc *doc, const rd_block *blk, double *dw, double *dh) {
    const pv_box_def *d = (blk->own_box_id >= 0 && doc != NULL) ? rd_box_at(doc, (size_t)blk->own_box_id) : NULL;
    if (d == NULL || d->box_min_h <= 0 || *dh >= (double)d->box_min_h || *dh <= 0.0) return;
    if (blk->video_w <= 0 && blk->box_w_pct == 0) *dw = *dw * (double)d->box_min_h / *dh;
    *dh = (double)d->box_min_h;
}

int image_display_size(const browser_window *w, const rd_block *blk,
                              double box_w, double *dw, double *dh) {
    const ui_image *im = find_image(w, blk->href);
    if (im == NULL || im->surface == NULL || im->nat_w <= 0 || im->nat_h <= 0) return 0;
    /* A specified % width IS the used width (CSS 2.1 §10.3.2), winning over the
     * intrinsic bitmap; a declared px height stays, else the ratio gives it (spec/box_engine.md
     * tanda 42). A % height needs a definite container height this flat layout
     * does not model, so it stays fail-closed. */
    if (blk->box_w_pct != 0 && box_w > 0.0) {
        double pw = box_w * (double)blk->box_w_pct / 1000.0, least = image_min_width(w->doc, blk);
        if (pw < least) pw = least;             /* CSS 2.1 10.4: min-width wins over width */
        if (!(pw >= 1.0)) return 0;
        *dw = pw;
        *dh = is_frame_href(blk->href) ? frame_auto_height(w->doc, blk, pw, (double)im->nat_h)
             : (blk->img_h_css && blk->video_h > 0) ? (double)blk->video_h
                                       : pw * (double)im->nat_h / (double)im->nat_w;
        const pv_box_def *pd = (blk->own_box_id >= 0 && w->doc != NULL)
                             ? rd_box_at(w->doc, (size_t)blk->own_box_id) : NULL;
        if (pd != NULL && pd->box_max_h > 0 && *dh > (double)pd->box_max_h) *dh = (double)pd->box_max_h;
        image_floor_height(w->doc, blk, dw, dh);
        return 1;
    }
    if (box_w < 1.0) box_w = 1.0;
    /* The markup's declared size wins over the decoded bitmap's: <img width="180">
     * asks for 180px, whatever the file happens to contain. One declared axis
     * scales the other so the aspect ratio survives. */
    double base_w = (double)im->nat_w, base_h = (double)im->nat_h;
    if (blk->video_w > 0 && blk->video_h > 0) {
        base_w = (double)blk->video_w;
        base_h = (double)blk->video_h;
    } else if (blk->video_w > 0) {
        base_h = base_h * ((double)blk->video_w / base_w);
        base_w = (double)blk->video_w;
    } else if (blk->video_h > 0) {
        base_w = base_w * ((double)blk->video_h / base_h);
        base_h = (double)blk->video_h;
    }
    double scale = (base_w > box_w) ? box_w / base_w : 1.0;
    *dw = base_w * scale;
    /* The line of a flex container shrinks an item's width alone (Flexbox 9.7): a height the author
     * set stays, and object-fit places the picture in what is left. */
    *dh = (blk->cont_id >= 0 && blk->img_h_css && blk->video_h > 0) ? base_h : base_h * scale;
    /* max-height caps the used height (CSS 2.1 10.7). With an auto width the ratio is
     * kept (the constraint table of 10.4): go.dev's `img{height:auto;max-height:2rem}`
     * logos are 32px tall at their own aspect, not 51px. */
    const pv_box_def *od = (blk->own_box_id >= 0 && w->doc != NULL)
                         ? rd_box_at(w->doc, (size_t)blk->own_box_id) : NULL;
    if (od != NULL && od->box_max_h > 0 && *dh > (double)od->box_max_h) {
        double mh = (double)od->box_max_h;
        if (blk->video_w <= 0) *dw = *dw * mh / *dh;
        *dh = mh;
    }
    double least = image_min_width(w->doc, blk);
    if (*dw < least) {                          /* an automatic height keeps the ratio (10.4) */
        if (blk->video_h <= 0) *dh = *dh * least / *dw;
        *dw = least;
    }
    image_floor_height(w->doc, blk, dw, dh);
    return 1;
}

/* Box a placeholder should reserve when the image itself is unavailable (blocked by
 * policy, images off, fetch/decode failed) BUT the markup declared both intrinsic
 * axes (<img width=64 height=64>). A sized replaced element reserves its box whether
 * or not the resource loads -- that is what a browser does for a broken image, and it
 * keeps a small icon a small icon instead of a full-width bar. Returns 1 with dw/dh
 * fit to box_w (aspect preserved, never upscaled). Returns 0 when a size cannot be
 * known (no declared dimensions, or only one axis): the caller then draws the
 * informative full-width labelled bar as before. Privacy by Default makes this the
 * common path -- images are off unless opted in -- so most pages depend on it to keep
 * their layout intact. */
/* An image that HAS a source which is not available (blocked, failed, offline)
 * and a non-empty `alt` is rendered as its alt text, an inline non-replaced box:
 * its declared size does not apply (HTML Rendering 15.4.2, measured on Firefox:
 * andreagrandi's 2160x720 + `height:250px` cover is one 18px line of alt). An image
 * with NO source keeps the box it declares (tanda 30, jkanime-tile, also measured). */
int image_is_alt_text(const rd_block *blk) {
    /* Inline-level only: Gecko keeps a block-level broken image's box (the
     * `display:block; aspect-ratio` card cover of broken-img-card, measured). */
    return blk->kind == RD_IMAGE && blk->img_inline
        && blk->href != NULL && blk->href[0] != '\0'
        && blk->text != NULL && blk->text[0] != '\0';
}

/* True when blk is an inline image whose source is unavailable and which shows
 * its alt text instead (image_is_alt_text): the layout flows that text. */
int image_alt_flows(const browser_window *w, const rd_block *blk, double box_w) {
    double dw, dh;
    return image_is_alt_text(blk) && !image_display_size(w, blk, box_w, &dw, &dh);
}

int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w,
                                    double *dw, double *dh) {
    if (image_is_alt_text(blk)) return 0;
    /* No source yet (a lazy loader fills it in when the box is seen) and no height of its own:
     * the box is its percentage width by its min-height. */
    if (blk->video_h <= 0 && blk->box_w_pct > 0 && (blk->href == NULL || blk->href[0] == '\0') &&
        box_w >= 1.0) {
        const pv_box_def *od = (blk->own_box_id >= 0) ? rd_box_at(doc, (size_t)blk->own_box_id) : NULL;
        *dw = box_w * (double)blk->box_w_pct / 1000.0;
        *dh = (od != NULL && od->box_min_h > 0) ? (double)od->box_min_h : 1.0;
        return *dw >= 1.0;
    }
    if (blk->video_w <= 0 || blk->video_h <= 0) return 0;
    if (box_w < 1.0) box_w = 1.0;
    /* A percentage width is the used width (CSS 2.1 10.3.2); a CSS px height is
     * kept as is -- both are definite, so the aspect ratio does not apply (the
     * card cover `img{width:100%;height:150px}`); an attribute height scales. */
    if (blk->box_w_pct > 0) {
        *dw = fmax(box_w * (double)blk->box_w_pct / 1000.0, image_min_width(doc, blk));
        *dh = blk->img_h_css ? (double)blk->video_h
                             : *dw * (double)blk->video_h / (double)blk->video_w;
        image_floor_height(doc, blk, dw, dh);
        return *dw >= 1.0 && *dh >= 1.0;
    }
    double base_w = (double)blk->video_w, base_h = (double)blk->video_h;
    double scale = (base_w > box_w) ? box_w / base_w : 1.0;
    *dw = base_w * scale;
    *dh = base_h * scale;
    image_floor_height(doc, blk, dw, dh);
    return 1;
}

/* Builds the live editable state for the current doc: one entry per editable
 * control, seeded with its declared value. Aliases the doc blocks (not owned). */
void rebuild_inputs(browser_window *w) {
    free_inputs(w);
    if (w->doc == NULL) return;
    size_t n = rd_count(w->doc);
    size_t editable = 0;
    for (size_t i = 0; i < n; ++i) {
        const rd_block *b = rd_at(w->doc, i);
        if (b->kind == RD_INPUT && input_is_interactive(b->input_type)) editable++;
    }
    if (editable == 0) return;
    w->inputs = (ui_input_state *)calloc(editable, sizeof *w->inputs);
    if (w->inputs == NULL) return; /* fail closed: no editable fields, page still shows */
    size_t k = 0;
    for (size_t i = 0; i < n; ++i) {
        const rd_block *b = rd_at(w->doc, i);
        if (b->kind != RD_INPUT || !input_is_interactive(b->input_type)) continue;
        ui_input_state *st = &w->inputs[k++];
        st->blk = b;
        st->goal = -1.0;
        st->field.multiline = b->input_type == PV_IN_TEXTAREA;
        if (b->value != NULL) tf_set(&st->field, b->value);
        st->checked = (b->checked >= 1);
        st->choice = -1;
    }
    w->input_count = k;
}

static const char *select_opts_of(const rd_block *b) { return b->select_opts != NULL ? b->select_opts : ""; }

/* The controls of a document a script rebuilt. A text field is the user's while an event carrying
 * its text is still on the way, or while the page left its value alone; otherwise the page's value
 * stands. Focus and caret stay where they were (spec/input_queue.md). */
void refresh_inputs(browser_window *w, const rd_doc *old_doc) {
    ui_input_state *was = w->inputs;
    size_t nwas = w->input_count;
    int focus = w->focused_input;
    w->inputs = NULL;
    w->input_count = 0;
    w->focused_input = -1;
    rebuild_inputs(w);
    size_t at = 0;
    for (size_t i = 0; i < w->input_count && old_doc != NULL; ++i) {
        ui_input_state *st = &w->inputs[i];
        dom_node_id id = st->blk->node_id;
        if (id == DOM_NODE_NONE) continue;
        size_t k = 0;                               /* document order: usually the next one */
        while (k < nwas && was[(at + k) % nwas].blk->node_id != id) ++k;
        if (k == nwas) continue;
        size_t o = (at + k) % nwas;
        at = o + 1;
        const char *v0 = was[o].blk->value, *v1 = st->blk->value;
        int same = strcmp(v0 != NULL ? v0 : "", v1 != NULL ? v1 : "") == 0;
        if (same || iq_has_text(&w->live.inputs, (int)id)
            || strcmp(tf_text(&was[o].field), tf_text(&st->field)) == 0)
            tf_take(&st->field, &was[o].field);     /* caret, selection and history included */
        st->at = was[o].at;
        st->sx = was[o].sx;
        st->sy = was[o].sy;
        st->goal = was[o].goal;
        st->seen = was[o].seen;
        st->seen_gen = st->field.gen;
        if (strcmp(select_opts_of(was[o].blk), select_opts_of(st->blk)) == 0) st->choice = was[o].choice;
        if (st->blk->input_type == PV_IN_FILE) files_move(st, &was[o]);
        if (was[o].blk->checked == st->blk->checked) st->checked = was[o].checked;
        if (focus >= 0 && (size_t)focus == o) w->focused_input = (int)i;
    }
    field_states_free(was, nwas);
}

/* The live state for a given doc block, or NULL when it has none. */
ui_input_state *find_input_state(browser_window *w, const rd_block *blk) {
    for (size_t i = 0; i < w->input_count; ++i)
        if (w->inputs[i].blk == blk) return &w->inputs[i];
    return NULL;
}

/* The ONE way the window's document changes: every reassignment advances doc_serial, which
 * the retained layout's key holds (spec/exact_key.md). */
void set_doc(browser_window *w, rd_doc *d) {
    w->doc = d;
    ++w->doc_serial;
    motion_document(w);
}

/* Releases the structured render of the previous page (text mode resumes). The
 * hovered link and the live form controls alias the doc, so they are cleared too. */
void clear_doc(browser_window *w) {
    select_close(w);
    pagemenu_close(w);
    textsel_free(w);
    free_inputs(w);
    free_images(w);
    free_bg_images(w);
    if (w->doc != NULL) { rd_free(w->doc); set_doc(w, NULL); }
    motion_forget(w);
    w->hover_href = NULL;
    w->hover_cursor = CSS_CUR_UNSET;
}

/* Drops what a load script asked for that the window has not applied yet. */
void load_requests_reset(browser_window *w) {
    free(w->load_scroll_h);
    w->load_scroll_h = NULL;
    memset(&w->load_scroll, 0, sizeof w->load_scroll);
    w->load_js_frag_set = 0;
}

/* Replaces the cached page source. Takes ownership of html; copies top. */
void set_cache(browser_window *w, char *html, size_t len, const char *top) {
    load_requests_reset(w);   /* a previous document's pending script scroll/hash */
    free(w->cur_html);
    free(w->cur_top);
    w->cur_html = html;
    w->cur_html_len = len;
    w->cur_top = (top != NULL) ? strdup(top) : NULL;
    w->cur_rpolicy = (int)rqm_rp_from_html(html, len);
    w->cur_inline = 0;
    free(w->cur_csp);
    w->cur_csp = NULL;
    w->conn_known = 0;
    w->conn_downgrade = SF_DOWNGRADE_NONE;
    w->conn_tls[0] = w->conn_group[0] = '\0';
}

/* Wraps decoded ARGB32 pixels in a Cairo surface the painter can blit. Copies row
 * by row because Cairo may use a wider stride than the tightly packed worker buffer.
 * Returns NULL on failure. */
/* A decoded image's size in CSS px: its pixel size over its density. */
uint32_t img_css_w(const tab_image *img) { return img->scale > 1u ? img->width / img->scale : img->width; }
uint32_t img_css_h(const tab_image *img) { return img->scale > 1u ? img->height / img->scale : img->height; }

/* Marks the surface of an image with proportions but no size of its own (tab_image.ratio_only). */
static const cairo_user_data_key_t K_RATIO_ONLY;

cairo_surface_t *surface_from_pixels(const tab_image *img) {
    if (img->data == NULL || img->width == 0 || img->height == 0) return NULL;
    cairo_surface_t *s = cairo_image_surface_create(
        CAIRO_FORMAT_ARGB32, (int)img->width, (int)img->height);
    if (cairo_surface_status(s) != CAIRO_STATUS_SUCCESS) {
        cairo_surface_destroy(s);
        return NULL;
    }
    cairo_surface_flush(s);
    unsigned char *dst = cairo_image_surface_get_data(s);
    int dstride = cairo_image_surface_get_stride(s);
    size_t rowbytes = (size_t)img->width * 4u;
    if (dstride < 0 || (size_t)dstride < rowbytes) { cairo_surface_destroy(s); return NULL; }
    for (uint32_t y = 0; y < img->height; ++y) {
        memcpy(dst + (size_t)y * (size_t)dstride,
               img->data + (size_t)y * (size_t)img->stride, rowbytes);
    }
    cairo_surface_mark_dirty(s);
    /* An oversampled vector image (svg_raster): Cairo then measures and draws it at its
     * CSS size, so every consumer keeps working in CSS px. */
    if (img->scale > 1u)
        cairo_surface_set_device_scale(s, (double)img->scale, (double)img->scale);
    if (img->ratio_only)
        (void)cairo_surface_set_user_data(s, &K_RATIO_ONLY, s, NULL);
    return s;
}

int bui_picture_ratio_only(cairo_surface_t *s) { return cairo_surface_get_user_data(s, &K_RATIO_ONLY) != NULL; }

/* Applies the realm route for url to cfg (proxy type + address). Returns the route;
 * NR_ROUTE_BLOCKED means the caller must NOT fetch (fail closed). */
nr_route apply_route(const browser_window *w, const char *url, sf_config *cfg) {
    nr_route r = nr_route_for(url, w->net_cfg);
    if (r == NR_ROUTE_TOR) {
        cfg->proxy_type = SF_PROXY_SOCKS5H;
        cfg->proxy_address = w->tor_addr;
    } else if (r == NR_ROUTE_I2P) {
        cfg->proxy_type = SF_PROXY_HTTP;
        cfg->proxy_address = w->i2p_addr;
    }
    cfg->doh = w->prefs.doh;
    /* An overlay realm routed through its proxy may use plain http (the overlay
     * authenticates + encrypts by address). Only i2p opts in today; onion stays https. */
    if (r == NR_ROUTE_TOR || r == NR_ROUTE_I2P)
        cfg->allow_overlay_http = nr_realm_allows_http(nr_classify_url(url));
    /* The user's identity (spec/identity.md): the same value navigator reports; "" => default. */
    cfg->user_agent = (w->identity.user_agent[0] != '\0') ? w->identity.user_agent : NULL;
    cfg->accept_language = (w->identity.languages[0] != '\0') ? w->accept_lang : NULL;
    return r;
}

/* Injects HTTP Basic Auth credentials from the window into cfg, but ONLY when the
 * request's host matches the host from which the credentials were originally
 * extracted (auth_host). This prevents credential leakage across origins when a
 * page fetches a cross-origin subresource or a redirect crosses hosts. */
void apply_auth(const browser_window *w, const char *url, sf_config *cfg) {
    if (w->auth_host == NULL || w->auth_user == NULL || url == NULL) return;
    char host[256];
    if (rp_host_of(url, host, sizeof host) != 0) return;
    if (strcmp(host, w->auth_host) != 0) return;
    cfg->username = w->auth_user;
    cfg->password = w->auth_pass;
}

sf_status fetch_follow_navigable(const char *url, sf_config *cfg,
                                        sf_response *out, int *downgraded,
                                        int allowlisted) {
    return sf_get_follow_navigable(url, cfg, out, downgraded, allowlisted);
}

sf_status fetch_post_navigable(const char *url, sf_config *cfg,
                                       const void *body, size_t body_len,
                                       const char *content_type, sf_response *out,
                                       int *downgraded, int allowlisted) {
    return sf_post_navigable(url, cfg, body, body_len, content_type, out, downgraded,
                             allowlisted);
}

/* Host of the current page is on allow.conf (sovereign list). Used to gate page-JS
 * network access (XHR/fetch): allowed only for allow.conf AND js.conf hosts. */
/* The host the lists are asked about: FREEDOM_AS_HOST (a corpus file standing in for a site)
 * or the page URL's own host. */
int page_policy_host(const browser_window *w, char *out, size_t cap) {
    if (w == NULL) return 0;
    if (w->as_host[0] != '\0') {
        size_t n = strlen(w->as_host);
        if (n >= cap) return 0;
        memcpy(out, w->as_host, n + 1);
        return 1;
    }
    if (w->cur_top == NULL) return 0;
    return rp_host_of(w->cur_top, out, cap) == 0;
}

int page_host_allowlisted(const browser_window *w) {
    char host[256];
    if (!page_policy_host(w, host, sizeof host)) return 0;
    return hb_is_allowlisted(w->hosts, host);
}

/* The operator's --insecure (ui_set_operator_insecure): written once before the window exists.
 * One helper so every GUI fetch -- document, subresource, image, video -- honours it alike. */
int g_operator_insecure;
void ui_set_operator_insecure(int on) { g_operator_insecure = on != 0; }
void apply_operator_override(sf_config *cfg) {
    if (!g_operator_insecure) return;
    cfg->policy = SF_POLICY_PERMISSIVE;
    cfg->insecure = 1;
}

/* A fetch thread asks: should `host` (pulled by the page at `abs`) be auto-allowed? The answer is
 * only QUEUED. It applies when the matching switch is on, the PAGE itself is on allow.conf (the
 * user trusts it), the host is a real third-party name not already allowed, and the user's
 * block.conf does not block it -- an explicit block stays the user's last word. */
static void aa_note(browser_window *w, const char *abs, const char *host) {
    unsigned bits = w->identity.auto_allow;
    if (getenv("FREEDOM_TRACE_FETCH") != NULL)
        fprintf(stderr, "aa[note] %s bits=%u page_allow=%d\n", host != NULL ? host : "?", bits,
                page_host_allowlisted(w));
    if (bits == 0 || host == NULL || strchr(host, '.') == NULL) return;
    he_cdn_kind_t k = he_cdn_kind(abs);
    unsigned need = (k == HE_CDN_CSS) ? IDN_AA_CSS : (k == HE_CDN_JS) ? IDN_AA_JS : IDN_AA_RES;
    if ((bits & need) == 0 || !page_host_allowlisted(w)) return;
    if (hb_is_allowlisted(w->hosts, host) || hb_check(w->hosts, host) == HB_BLOCK) return;
    char line[HE_MAX_HOST + 2];
    if (he_make_line(host, line, sizeof line) != HE_OK) return;
    int numeric = 1;                       /* an IP literal is not a CDN name */
    for (const char *c = host; *c != '\0'; ++c)
        if (!((*c >= '0' && *c <= '9') || *c == '.')) { numeric = 0; break; }
    if (numeric) return;
    pthread_mutex_lock(&w->aa_lock);
    int have = 0;
    for (size_t i = 0; i < w->aa_n && !have; ++i)
        have = strcasecmp(w->aa_host[i], host) == 0;
    if (!have && w->aa_n < AA_QUEUE_MAX) {
        snprintf(w->aa_host[w->aa_n], sizeof w->aa_host[0], "%s", host);
        ++w->aa_n;
    }
    pthread_mutex_unlock(&w->aa_lock);
}

/* Everything a subresource fetch decides from the window, taken BEFORE the network: the
 * resolved URL, its policy and the cache partition. The page it is asked for (top, trust) is
 * an input, so a request that outlives its page is still judged as that page's. */
static pthread_mutex_t g_net_mu = PTHREAD_MUTEX_INITIALIZER;   /* lists, identity, routes vs. fetch threads */
int g_net_closed;                                       /* the window is gone (under g_net_mu) */
void net_ctx_lock(browser_window *w)   { (void)w; pthread_mutex_lock(&g_net_mu); }
void net_ctx_unlock(browser_window *w) { (void)w; pthread_mutex_unlock(&g_net_mu); }

int net_host_refused(browser_window *w, const int *alive, const char *url, int page_trusted) {
    char host[256];
    if (rp_host_of(url, host, sizeof host) != 0) return 1;
    pthread_mutex_lock(&g_net_mu);
    int no = g_net_closed || (alive != NULL && !*alive)
          || (page_trusted < 0 ? hb_check(w->hosts, host) : hb_check_subresource(w->hosts, host, page_trusted)) == HB_BLOCK;
    pthread_mutex_unlock(&g_net_mu);
    return no;
}

/* Repoints cfg's strings at copies the request owns. Nonzero when one does not fit (refused). */
static int gui_sub_own(gui_sub_prep *p) {
    const char **f[5] = { &p->cfg.user_agent, &p->cfg.accept_language, &p->cfg.username,
                          &p->cfg.password, &p->cfg.proxy_address };
    for (size_t i = 0; i < 5; ++i) {
        if (*f[i] == NULL) continue;
        size_t n = strlen(*f[i]);
        if (n >= sizeof p->own[i]) return -1;
        memcpy(p->own[i], *f[i], n + 1);
        *f[i] = p->own[i];
    }
    return 0;
}

/* Who asks: the document the caller published (an iframe's, spec/req_meta.md) or the page itself.
 * One that does not fit is asked as its origin, never left out: net_guard needs an initiator. */
static void gui_sub_from(gui_sub_prep *p, const char *top, int trusted, int top_rpolicy) {
    rqm_ask ask = rqm_get_ask();
    int own = (ask.initiator != NULL && ask.initiator[0] != '\0');
    const char *from = own ? ask.initiator : top;
    p->cfg.dest = ask.dest;
    p->cfg.share_referrer = trusted;
    p->cfg.referrer_policy = own ? ask.rpolicy : top_rpolicy;
    size_t n = strlen(from);
    if (n < sizeof p->from) memcpy(p->from, from, n + 1);
    else if (rqm_origin_of(from, p->from, sizeof p->from) != 0) p->from[0] = '\0';
    p->cfg.referrer_url = p->from;
    if (rqm_origin_of(top, p->top, sizeof p->top) != 0) p->top[0] = '\0';
    p->cfg.top_url = p->top;
}

/* An extension's own page asks (spec/ext_pages.md): gui_sub_perform serves its package, never
 * the network. */
static int ext_page_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p) {
    size_t tl = strlen(top), ul = strlen(url);
    if (tl >= sizeof p->ext_top || ul >= sizeof p->ext_url) return -1;
    memcpy(p->ext_top, top, tl + 1);
    memcpy(p->ext_url, url, ul + 1);
    p->wx = w->webext;
    return 0;
}

/* The initiator of an extension's own requests: a name that is never local nor anyone's site, so
 * the private network stays closed, and no server learns which extension asks. */
#define EXT_INITIATOR "https://extension.invalid/"

/* An extension's background or page asks the network (spec/ext_background.md "Red"): only the hosts
 * its manifest declares, under the user's block list, without the session's cookies. */
static int ext_net_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p) {
    char host[256];
    size_t ext = ext_page_index(w, top);
    if (ext == (size_t)-1
        || ln_resolve(EXT_INITIATOR, url, &p->ln) != LN_OK || p->ln.action != LN_NAVIGATE
        || p->ln.kind != LN_TARGET_HTTPS || rp_host_of(p->ln.target, host, sizeof host) != 0
        || hb_check_subresource(w->hosts, host, 0) == HB_BLOCK) return -1;
    sf_config cfg = sf_config_default();
    apply_operator_override(&cfg);
    cfg.timeout_ms = SF_SUBRESOURCE_TIMEOUT_MS;
    if (apply_route(w, p->ln.target, &cfg) == NR_ROUTE_BLOCKED) return -1;
    cfg.no_cookies = 1;
    cfg.dest = RQM_FETCH;
    /* The user's own extension asks: the same sovereignty as a page on allow.conf, so an RSA-2048
     * leaf is accepted. The certificate is verified either way. */
    p->relaxed = 1;
    p->cfg = cfg;
    memcpy(p->from, EXT_INITIATOR, sizeof EXT_INITIATOR);
    p->cfg.referrer_url = p->from;
    p->wx = w->webext;
    p->ext = 1 + (int)ext;
    p->cors = !wxs_host_allowed(w->webext, ext, p->ln.target);
    const char *id = wxs_ext_id(w->webext, ext);
    int on = snprintf(p->ext_origin, sizeof p->ext_origin, "moz-extension://%s", id != NULL ? id : "");
    if (on < 0 || (size_t)on >= sizeof p->ext_origin) return -1;
    return gui_sub_own(p);
}

static int gui_sub_prepare(browser_window *w, const char *top, int trusted, int top_allowed,
                           const char *url, gui_sub_prep *p) {
    if (w == NULL || url == NULL || top == NULL) return -1;
    if (url_is_extension(top))
        return strncmp(url, "https://", 8) == 0 ? ext_net_prepare(w, top, url, p)
                                                : ext_page_prepare(w, top, url, p);
    if (ln_resolve(top, url, &p->ln) != LN_OK
        || p->ln.action != LN_NAVIGATE || p->ln.kind != LN_TARGET_HTTPS) return -1;
    const char *abs = p->ln.target;

    char host[256];
    if (rp_host_of(abs, host, sizeof host) != 0) return -1;
    /* tracker/host blocklist -- except for a trusted page (allow.conf AND js.conf): its
     * third parties (CDN, captcha, API) load; owner decision 2026-10-26. */
    if (hb_check_subresource(w->hosts, host, trusted) == HB_BLOCK) return -1;
    p->trusted = trusted;
    aa_note(w, abs, host);

    sf_config cfg = sf_config_default();
    apply_operator_override(&cfg);
    /* A subresource is optional by construction: the page renders without it.
     * Letting one stalled stylesheet or script hold the document's full 30 s
     * budget is a guaranteed delay bought for a possible improvement, and a
     * page names many of them. */
    cfg.timeout_ms = SF_SUBRESOURCE_TIMEOUT_MS;
    apply_auth(w, abs, &cfg);
    if (apply_route(w, abs, &cfg) == NR_ROUTE_BLOCKED) return -1;  /* realm fail-closed */
    int allowlisted = hb_is_allowlisted(w->hosts, host);
    /* A subresource a TRUSTED page (allow.conf AND js.conf) asks for -- its CDN, API,
     * fonts -- gets the allowlist's relaxed strength (owner decision 2026-09-30:
     * third parties of a trusted host load, hostblock still applies). Authenticity is
     * never relaxed: the certificate is verified either way. */
    /* A page the user put on allow.conf also gets its own subresources (a CSS CDN with an
     * RSA-2048 leaf) at the relaxed strength: without it the page loads unstyled while
     * the user's explicit sovereignty choice says to show it. Authenticity is untouched. */
    p->relaxed = allowlisted || trusted || top_allowed;
    /* Subrequests to a double-trust + user-flag host share the page's TLS-blend identity. */
    cfg.impersonate = ti_should_impersonate(allowlisted,
        hb_is_allowlisted(w->js_hosts, host), w->impersonate_optin);
    p->cfg = cfg;
    gui_sub_from(p, top, trusted, w->cur_rpolicy);
    p->wx = w->webext;
    if (rp_host_of(top, p->part, sizeof p->part) != 0) p->part[0] = '\0';
    return gui_sub_own(p);
}

/* Hands a response over to the fetcher's caller; frees it. */
static int gui_sub_deliver(sf_response *resp, int *out_status, char **out_body, size_t *out_body_len, char **out_ctype) {
    char *rb = resp->body_len == (size_t)-1 ? NULL : (char *)malloc(resp->body_len + 1);
    if (rb == NULL) { sf_response_free(resp); return -1; }
    if (resp->body_len != 0) memcpy(rb, resp->body, resp->body_len);
    rb[resp->body_len] = '\0';
    *out_status = (int)resp->http_code;
    *out_body = rb;
    *out_body_len = resp->body_len;
    *out_ctype = (resp->content_type != NULL) ? strdup(resp->content_type) : NULL;
    tab_report_response_headers(resp->headers);   /* what the page's XHR/fetch may read */
    tab_report_final_url(resp->final_url);
    sf_response_free(resp);
    return 0;
}

/* No other extension judges it: a background that waits for one could be the one that asks. */
static int ext_net_perform(gui_sub_prep *p, const char *method, const void *body, size_t body_len,
                           int *out_status, char **out_body, size_t *out_body_len, char **out_ctype) {
    int dg = 0, get = method == NULL || strcmp(method, "GET") == 0 || strcmp(method, "HEAD") == 0;
    /* What a host it was not given would take from any page of the web: no preflight is sent, so no
     * other method (Fetch 2.2.1). */
    if (p->cors && !get && strcmp(method, "POST") != 0) return -1;
    if (p->cors || !get) p->cfg.origin = p->ext_origin;
    sf_response resp;
    memset(&resp, 0, sizeof resp);
    p->cfg.extra_headers = tab_inflight_request_headers();
    ext_hdr_ask hk = { .w = p->w, .alive = p->alive };
    p->cfg.hop_cb = ext_hop;
    p->cfg.hop_ctx = &hk;
    sf_status s = sf_request_navigable(p->ln.target, &p->cfg, method, body, body_len, &resp, &dg, p->relaxed);
    /* A redirect may end on a host the extension was not given: that one has to agree. */
    int ok = s == SF_OK && (p->nocors || wxs_host_allowed(p->wx, (size_t)(p->ext - 1), resp.final_url)
                            || ho_cors_admits(resp.headers, p->ext_origin));
    if (getenv("FREEDOM_TRACE_FETCH") != NULL)
        fprintf(stderr, "fetch[ext %d] %s %s -> %s (%d)\n", p->ext - 1, method != NULL ? method : "GET",
                p->ln.target, ok ? "ok" : "FAIL", s == SF_OK ? (int)resp.http_code : (int)s);
    if (!ok) { sf_response_free(&resp); return -1; }
    return gui_sub_deliver(&resp, out_status, out_body, out_body_len, out_ctype);
}

#define SUB_REDIRECT 1   /* gui_sub_perform: an extension sends the request to `to` instead */

/* An extension's webRequest sends a subresource elsewhere: a file of its own package, served here, or an
 * https address, a new request judged from the start. Anything else stops it. */
static int ext_sub_redirected(const gui_sub_prep *p, uint16_t by, ext_req *q, const char *to,
                              int *out_status, char **out_body, size_t *out_body_len, char **out_ctype) {
    const char *mime = NULL;
    size_t n = 0;
    if (strncmp(to, "https://", 8) == 0) return SUB_REDIRECT;
    char *b = ext_request_file(p->wx, by, to, &n, &mime);
    char *ct = b != NULL ? strdup(mime) : NULL;
    ext_request_done(q, ct != NULL ? 200 : 0);
    if (ct == NULL) { free(b); return -1; }
    *out_status = 200;
    *out_body = b;
    *out_body_len = n;
    *out_ctype = ct;
    return 0;
}

/* The network half: touches no window state (the cache is module-level and locked). id links the
 * webRequest events of one request across redirects. */
static int gui_sub_perform(gui_sub_prep *p, const char *top, uint64_t *id, char *to, size_t to_cap,
                           const char *method, const void *body, size_t body_len,
                           int *out_status, char **out_body, size_t *out_body_len,
                           char **out_ctype) {
    if (p->ext_top[0] != '\0') {
        const char *mime = NULL;
        size_t n = 0;
        char *b = (method == NULL || strcmp(method, "GET") == 0)
                ? wxs_page_read(p->wx, p->ext_top, p->ext_url, &n, &mime) : NULL;
        char *ct = b != NULL ? strdup(mime) : NULL;
        if (getenv("FREEDOM_TRACE_FETCH") != NULL)
            fprintf(stderr, "fetch[ext-page] %s -> %s\n", p->ext_url, ct != NULL ? "package" : "refused");
        if (ct == NULL) { free(b); return -1; }
        *out_status = 200;
        *out_body = b;
        *out_body_len = n;
        *out_ctype = ct;
        return 0;
    }
    const char *abs = p->ln.target;
    if (p->ext != 0) return ext_net_perform(p, method, body, body_len, out_status, out_body, out_body_len, out_ctype);
    int dg = 0;
    /* The extensions' declarativeNetRequest rules (spec/dnr.md): a blocked request never leaves;
     * a redirect is served from the extension's own file, still without the network. */
    dnr_result dr = wxs_net_route(p->wx, abs, p->from[0] ? p->from : NULL, (int)p->cfg.dest, method, to, to_cap);
    if (dr.verdict != DNR_PASS && getenv("FREEDOM_TRACE_FETCH") != NULL)
        fprintf(stderr, "fetch[gui] %s -> %s by extension rule %d\n", abs,
                dr.verdict == DNR_BLOCK ? "blocked" : "redirected", dr.rule_id);
    if (dr.verdict == DNR_BLOCK) return -1;
    if (dr.verdict == DNR_REDIRECT_URL) {
        if (strncmp(to, "https://", 8) == 0) return SUB_REDIRECT;   /* a new request, judged from the start */
        const char *mime = NULL;
        size_t n = 0;
        char *b = ext_request_file(p->wx, (uint16_t)dr.ext, to, &n, &mime);
        char *ct = b != NULL ? strdup(mime) : NULL;
        if (ct == NULL) { free(b); return -1; }
        *out_status = 200;
        *out_body = b;
        *out_body_len = n;
        *out_ctype = ct;
        return 0;
    }
    if (dr.verdict == DNR_REDIRECT) {
        size_t n = 0;
        const char *b = wxs_redirect_body(p->wx, dr.ext, dr.path, &n);
        char *rb = b ? (char *)malloc(n + 1) : NULL;
        if (rb == NULL) return -1;
        memcpy(rb, b, n);
        rb[n] = '\0';
        *out_status = 200;
        *out_body = rb;
        *out_body_len = n;
        *out_ctype = strdup(wxs_mime_of(dr.path));
        return 0;
    }
    ext_req q = { abs, p->from[0] ? p->from : NULL, top, method, (int)p->cfg.dest, p->tab, *id };
    uint16_t by = 0;
    wr_verdict wv = ext_request_ask(&q, &by, to, to_cap);
    *id = q.id;
    if (wv != WR_PASS && getenv("FREEDOM_TRACE_FETCH") != NULL)
        fprintf(stderr, "fetch[gui] %s -> %s by webRequest of extension %u %s\n", abs,
                wv == WR_CANCEL ? "blocked" : "redirected", (unsigned)by, to);
    if (wv == WR_REDIRECT) return ext_sub_redirected(p, by, &q, to, out_status, out_body, out_body_len, out_ctype);
    if (wv == WR_CANCEL) { ext_request_done(&q, 0); return -1; }
    p->cfg.extra_headers = tab_inflight_request_headers();   /* the page's own XHR/fetch headers */
    wxs_hdr_ask hq = { p->wx, p->from[0] ? p->from : NULL, (int)p->cfg.dest };
    ext_hdr_ask hk = { .q = &q, .a = p->wx != NULL ? &hq : NULL, .w = p->w, .alive = p->alive, .page_trusted = p->trusted,
                       .to = to, .cap = to_cap };
    p->cfg.hop_cb = ext_hop;
    p->cfg.hop_ctx = &hk;
    if (p->wx != NULL) { p->cfg.hdr_cb = ext_request_headers; p->cfg.hdr_ctx = &hk; }
    sf_response resp; memset(&resp, 0, sizeof resp);
    int get = (method == NULL || strcmp(method, "GET") == 0);
    sf_status s = !get
        ? sf_request_navigable(abs, &p->cfg, method, body, body_len, &resp, &dg, p->relaxed)
        : (p->part[0] != '\0' ? cf_get(p->part, abs, &p->cfg, &resp, &dg, p->relaxed)
                              : fetch_follow_navigable(abs, &p->cfg, &resp, &dg, p->relaxed));
    if (getenv("FREEDOM_TRACE_FETCH") != NULL)
        fprintf(stderr, "fetch[gui] %s -> %s\n", abs, s == SF_OK ? "ok" : "FAIL");
    /* A cached answer that came through a redirect: its lists may have changed since. */
    if (s == SF_OK && hk.hops == 0 && resp.final_url != NULL && strcmp(resp.final_url, abs) != 0
        && ext_hop(&hk, abs, resp.final_url, "GET", 0, NULL) != 0) s = SF_ERR_CANCELLED;
    if (hk.away) {
        sf_response_free(&resp);
        p->to_get = hk.to_get;
        return ext_sub_redirected(p, hk.by, &q, to, out_status, out_body, out_body_len, out_ctype);
    }
    if (s == SF_OK && resp.final_url != NULL) q.url = resp.final_url;
    if (s == SF_OK && p->wx != NULL) wv = ext_response_judge(&hk, &resp, to, to_cap);   /* the cache keeps the server's own */
    if (s == SF_OK && wv == WR_REDIRECT) {
        q.url = abs;                 /* final_url goes with the response */
        sf_response_free(&resp);
        return ext_sub_redirected(p, hk.by, &q, to, out_status, out_body, out_body_len, out_ctype);
    }
    if (s == SF_OK && wv == WR_CANCEL) s = SF_ERR_CANCELLED;
    ext_request_done(&q, s == SF_OK ? (int)resp.http_code : 0);
    if (s != SF_OK) { sf_response_free(&resp); return -1; }
    if (!rsg_admits(p->cfg.dest, p->from[0] ? p->from : NULL, resp.final_url != NULL ? resp.final_url : abs,
                    resp.content_type, resp.headers)) {
        if (getenv("FREEDOM_TRACE_FETCH") != NULL) fprintf(stderr, "fetch[gui] %s -> refused by its own headers\n", abs);
        sf_response_free(&resp);
        return -1;
    }
    return gui_sub_deliver(&resp, out_status, out_body, out_body_len, out_ctype);
}

static int gui_image_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p);

/* One subresource, prepared and performed, following the redirects of extensions: each hop goes
 * through the whole policy again. image: an <img> or background. c: the page a network thread asks
 * for (the window is read under the lock); NULL: the page on screen, on the window's thread. */
static int gui_sub_fetch(browser_window *w, gui_net_ctx *c, int image, const char *method, const char *url,
                         const char *body, size_t body_len, int *out_status, char **out_body,
                         size_t *out_body_len, char **out_ctype) {
    char to[SF_MAX_URL];
    uint64_t id = 0;
    const char *top = c != NULL ? c->top : w->cur_top;
    for (int hop = 0; hop <= WR_MAX_REDIRECTS; ++hop) {
        gui_sub_prep p;
        memset(&p, 0, sizeof p);
        int rc = 0;
        if (c != NULL) {
            pthread_mutex_lock(&g_net_mu);
            if (!c->alive || g_net_closed) rc = -1;
        }
        if (rc == 0) {
            browser_window *bw = c != NULL ? c->w : w;
            p.tab = c != NULL ? c->uid : w->live.uid;
            p.w = bw;
            p.alive = c != NULL ? &c->alive : NULL;
            rc = image ? gui_image_prepare(bw, top, url, &p)
                       : gui_sub_prepare(bw, top, c != NULL ? c->trusted : page_trusted(w),
                                         c != NULL ? c->top_allowed : page_host_allowlisted(w), url, &p);
        }
        if (c != NULL) pthread_mutex_unlock(&g_net_mu);
        if (rc != 0) return -1;
        if (c != NULL && c->stop != NULL) { p.cfg.cancel_cb = c->stop; p.cfg.cancel_ctx = c->stop_ctx; }
        rc = gui_sub_perform(&p, top, &id, to, sizeof to, method, body, body_len, out_status, out_body, out_body_len, out_ctype);
        if (rc != SUB_REDIRECT) return rc;
        if (p.to_get) { method = "GET"; body = NULL; body_len = 0; }
        url = to;
        to[sizeof to - 1] = '\0';
    }
    return -1;
}

int gui_subresource_fetch(void *vctx, const char *method, const char *url,
                                 const char *body, size_t body_len,
                                 int *out_status, char **out_body, size_t *out_body_len,
                                 char **out_ctype) {
    browser_window *w = (browser_window *)vctx;
    *out_status = 0; *out_body = NULL; *out_body_len = 0; *out_ctype = NULL;
    if (w == NULL || w->cur_top == NULL) return -1;
    return gui_sub_fetch(w, NULL, 0, method, url, body, body_len, out_status, out_body, out_body_len, out_ctype);
}

/* xh_net.fetch: a background asks, on its own thread. */
int gui_ext_fetch(void *vw, const char *page, int (*stop)(void *), void *stop_ctx, const char *method,
                  const char *url, const char *body, size_t body_len, int *out_status, char **out_body,
                  size_t *out_body_len, char **out_ctype) {
    char top[2048];
    size_t n = strlen(page);
    *out_status = 0; *out_body = NULL; *out_body_len = 0; *out_ctype = NULL;
    if (n >= sizeof top) return -1;
    memcpy(top, page, n + 1);
    gui_net_ctx c = { .w = (browser_window *)vw, .top = top, .alive = 1, .stop = stop, .stop_ctx = stop_ctx };
    return gui_sub_fetch(NULL, &c, 0, method, url, body, body_len, out_status, out_body, out_body_len, out_ctype);
}

void gui_net_ctx_free(void *p) {
    gui_net_ctx *c = (gui_net_ctx *)p;
    if (c == NULL) return;
    free(c->top);
    free(c);
}

gui_net_ctx *gui_net_ctx_new(browser_window *w) {
    if (w == NULL || w->cur_top == NULL) return NULL;
    gui_net_ctx *c = (gui_net_ctx *)calloc(1, sizeof *c);
    if (c == NULL) return NULL;
    c->top = strdup(w->cur_top);
    if (c->top == NULL) { free(c); return NULL; }
    c->w = w;
    c->uid = w->live.uid;
    c->trusted = page_trusted(w);
    c->top_allowed = page_host_allowlisted(w);
    c->alive = 1;
    return c;
}

/* GUI thread: the page is leaving; requests still in flight are on their own from now on. */
void gui_net_ctx_retire(gui_net_ctx *c) {
    if (c == NULL) return;
    pthread_mutex_lock(&g_net_mu);
    c->alive = 0;
    pthread_mutex_unlock(&g_net_mu);
}

int gui_async_fetch(void *vctx, const char *method, const char *url,
                           const char *body, size_t body_len,
                           int *out_status, char **out_body, size_t *out_body_len,
                           char **out_ctype) {
    gui_net_ctx *c = (gui_net_ctx *)vctx;
    *out_status = 0; *out_body = NULL; *out_body_len = 0; *out_ctype = NULL;
    if (c == NULL) return -1;
    return gui_sub_fetch(NULL, c, 0, method, url, body, body_len, out_status, out_body, out_body_len, out_ctype);
}

/* pf_fetch_fn for page images (Hito 29): resolves the raw src against the page
 * origin and fetches it under the SAME gates as the serial image loop always
 * applied (auth, realm routing fail-closed, body cap, per-host allowlist
 * override). Runs on prefetch-pool threads too: it only READS window state,
 * which is stable while the image pass runs on the GUI thread. */
static int gui_image_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p) {
    if (w == NULL || url == NULL || top == NULL) return -1;
    if (url_is_extension(top)) {
        int net = strncmp(url, "https://", 8) == 0;
        int rc = net ? ext_net_prepare(w, top, url, p) : ext_page_prepare(w, top, url, p);
        if (net) { p->cfg.max_body_bytes = UI_IMAGE_MAX_BODY; p->nocors = 1; p->cors = 0; }
        return rc;
    }
    if (url_resolve_https(top, url, p->ln.target, sizeof p->ln.target) != URL_OK) return -1;
    const char *abs = p->ln.target;
    p->cfg = sf_config_default();
    apply_operator_override(&p->cfg);
    p->cfg.max_body_bytes = UI_IMAGE_MAX_BODY;
    /* Same reasoning as gui_sub_prepare, and it matters most here: a page names dozens of images. */
    p->cfg.timeout_ms = SF_SUBRESOURCE_TIMEOUT_MS;
    apply_auth(w, abs, &p->cfg);
    /* Route the image like the page: a .onion/.i2p image with its proxy off is
     * skipped, never leaked over clearnet (fail closed). */
    if (apply_route(w, abs, &p->cfg) == NR_ROUTE_BLOCKED) return -1;
    char host[256], phost[256];
    if (!host_from_url(abs, host, sizeof host)) host[0] = '\0';
    p->trusted = rp_host_of(top, phost, sizeof phost) == 0
              && hb_is_allowlisted(w->hosts, phost) && hb_is_allowlisted(w->js_hosts, phost);
    if (host[0] == '\0' || hb_check_subresource(w->hosts, host, p->trusted) == HB_BLOCK) return -1;
    aa_note(w, abs, host);
    /* An image of a page the user put on allow.conf gets the page's own relaxed strength (a CDN
     * the user never named); authenticity is never relaxed. */
    p->relaxed = hb_is_allowlisted(w->hosts, host)
              || (rp_host_of(top, phost, sizeof phost) == 0 && hb_is_allowlisted(w->hosts, phost));
    p->cfg.impersonate = ti_should_impersonate(p->relaxed, hb_is_allowlisted(w->js_hosts, host),
                                               w->impersonate_optin);
    gui_sub_from(p, top, p->trusted, w->cur_rpolicy);
    p->cfg.dest = RQM_IMAGE;
    p->wx = w->webext;
    if (rp_host_of(top, p->part, sizeof p->part) != 0) p->part[0] = '\0';
    return gui_sub_own(p);
}

int gui_image_fetch(void *vctx, const char *method, const char *url,
                           const char *body, size_t body_len,
                           int *out_status, char **out_body, size_t *out_len,
                           char **out_ctype) {
    browser_window *w = (browser_window *)vctx;
    (void)method; (void)body; (void)body_len;
    *out_status = 0; *out_body = NULL; *out_len = 0; *out_ctype = NULL;
    if (w == NULL || w->cur_top == NULL) return -1;
    return gui_sub_fetch(w, NULL, 1, "GET", url, NULL, 0, out_status, out_body, out_len, out_ctype);
}

/* The same fetch for the page's image_loader threads: a gui_net_ctx names the page. A local page's
 * images are files, confined to its directory by rd_build. */
int gui_image_fetch_bg(void *vctx, const char *method, const char *url,
                              const char *body, size_t body_len,
                              int *out_status, char **out_body, size_t *out_len,
                              char **out_ctype) {
    gui_net_ctx *c = (gui_net_ctx *)vctx;
    (void)method; (void)body; (void)body_len;
    *out_status = 0; *out_body = NULL; *out_len = 0; *out_ctype = NULL;
    if (c == NULL) return -1;
    if (url_is_file(c->top)) {
        const char *path = url_file_path(url);
        if (path != NULL) *out_body = (char *)read_file_bounded(path, UI_IMAGE_MAX_BODY, out_len);
        return (*out_body != NULL) ? 0 : -1;
    }
    return gui_sub_fetch(NULL, c, 1, "GET", url, NULL, 0, out_status, out_body, out_len, out_ctype);
}

/* Builds cfg for url and applies the pre-fetch gates. Returns nonzero when the fetch
 * may proceed (cfg and pr->allowlisted are then set); returns 0 when the request is
 * blocked, with pr->err holding the user-facing reason (host filter or realm fail-
 * closed). Pure orchestration over already-tested validators (hostblock, net_realm). */
int prepare_fetch(browser_window *w, const char *url, sf_config *cfg,
                         fetch_prep *pr) {
    memset(pr, 0, sizeof *pr);
    *cfg = sf_config_default();

    char host[256];
    int have_host = host_from_url(url, host, sizeof host);

    /* Privacy by Default: consult the host filter before opening any socket. The
     * allowlist wins, so a re-enabled subdomain of a blocked domain still loads. */
    if (have_host && w->prefs.refuse_google && hb_is_google(host)) {
        snprintf(pr->err, sizeof pr->err, "Freedom refuses Google.\n\n'%s' is one of its servers, and Settings, Privacy, "
                 "\"Refuse every Google server\" is on.", host);
        return 0;
    }
    if (have_host && hb_check(w->hosts, host) == HB_BLOCK) {
        snprintf(pr->err, sizeof pr->err,
            "Blocked '%s' by the host filter.\n\n"
            "This domain (or a parent of it) is on your blocklist (block.conf).\n"
            "To see a specific subdomain, add it to allow.conf -- the allowlist\n"
            "wins over the blocklist and covers its subdomains -- then reload.\n\n"
            "Lists are read from $FREEDOM_HOSTS_DIR, ~/.config/freedom, and the lists shipped with the binary\n"
            "in /etc/hosts format (one domain per line, or '0.0.0.0 domain').",
            host);
        return 0;
    }

    /* An extension's declarativeNetRequest rule for the document itself (spec/dnr.md): a
     * main_frame block -- or a redirect, whose extension page Freedom does not serve yet --
     * stops the navigation and says who asked for it. */
    dnr_result dr = wxs_net_decide(w->webext, url, NULL, RQM_DOCUMENT, "GET");
    if (dr.verdict != DNR_PASS) {   /* one that sends it elsewhere is asked in fetch_thread */
        const char *who = wxs_name(w->webext, (size_t)dr.ext);
        snprintf(pr->err, sizeof pr->err,
            "Blocked '%s' by the extension '%s' (rule %d).\n\n"
            "An extension you installed lists this page in its network rules.\n"
            "To load it anyway, remove or disable that extension and reload.",
            have_host ? host : url, who ? who : "?", dr.rule_id);
        return 0;
    }

    /* Ctrl+Shift+E session exception: tolerate a weak certificate (PERMISSIVE chain
     * check), but it must still be a VALID one for this host -- verification stays
     * on, or the exception would accept an impostor's certificate too. */
    if (have_host && browser_is_exception(&w->bs, host)) {
        cfg->policy = SF_POLICY_PERMISSIVE;
    }
    apply_operator_override(cfg);

    /* The user's sovereign override: a host explicitly on allow.conf may be navigated
     * below Freedom's standard (TLS 1.2, classical KE, weak cert) if strict fails. */
    pr->allowlisted = have_host && hb_is_allowlisted(w->hosts, host);

    /* Double trust + user-flag TLS-ClientHello blend: allow.conf AND js.conf AND opt-in.
     * Drops the X25519MLKEM768 tell and matches the browser cipher order we advertise
     * (spec/tls_impersonate.md). Only shapes the handshake; authenticity is untouched.
     * Default 0 = hardened PQ-hybrid fallback (Zero Trust). */
    cfg->impersonate = ti_should_impersonate(
        pr->allowlisted,
        have_host && hb_is_allowlisted(w->js_hosts, host),
        w->impersonate_optin);

    /* Socket-level anonymity routing (Tor/I2P). A .onion/.i2p host with its proxy
     * disabled is BLOCKED, never leaked over clearnet (fail closed). */
    /* HTTP Basic Auth: inject credentials scoped to the request's origin host. */
    apply_auth(w, url, cfg);

    nr_route route = apply_route(w, url, cfg);
    if (route == NR_ROUTE_BLOCKED) {
        nr_realm realm = nr_classify_url(url);
        snprintf(pr->err, sizeof pr->err,
            "Blocked '%s': it is a %s address but %s routing is not enabled.\n\n"
            "Freedom never leaks a %s lookup over the clearnet (fail closed). Enable\n"
            "%s in the menu (or set %s) and make sure a local %s proxy is running,\n"
            "then reload.",
            url, nr_realm_name(realm),
            (realm == NR_I2P) ? "I2P" : "Tor",
            nr_realm_name(realm),
            (realm == NR_I2P) ? "I2P routing" : "Tor routing",
            (realm == NR_I2P) ? "FREEDOM_I2P_PROXY" : "FREEDOM_TOR_PROXY",
            (realm == NR_I2P) ? "I2P (e.g. i2pd)" : "Tor");
        return 0;
    }
    return 1;
}
