/*
 * bui_addons -- installing and managing extensions from the window (spec/ext_prompt.md): the packages
 * on disk, the panel that asks, and the requests of addons.mozilla.org. What is asked, shown and
 * accepted is decided by ext_install, ext_prompt and addon_api (pure); this file does the I/O.
 */
#define _GNU_SOURCE

#include "bui_shared.h"

#include <dirent.h>

#include <openssl/crypto.h>
#include <openssl/evp.h>

#include "addon_api.h"
#include "ext_persist.h"
#include "ext_pin.h"
#include "ext_prompt.h"
#include "web_store.h"
#include "zip_read.h"

#define PKG_MAX       ZR_MAX_ARCHIVE
#define ADDON_STEP_MS 100          /* how often a download tells the page and the panel its progress */
#define ADDON_MSG_MAX 1024u

struct addons_ui {
    xpr_stage stage;
    int       update;
    int       hot;                 /* button under the pointer, -1 none */
    uint64_t  shown_ms, step_ms;
    char      from[256];           /* host the package came from */
    const char *why;
    uint8_t  *pkg;                 /* the package waiting for the user */
    size_t    len;
    xi_info   xi;
    nt_token *nav;                 /* its download, NULL when none is running */
    char      sha256[AAP_HASH_HEX + 1];  /* what the site announced, or "" */
    char      hash[AAP_HASH_HEX + 1];    /* of the package waiting */
    char      warn[XPN_SAY_MAX];         /* why it is not an ordinary update, or "" */
    char      store[CWS_ID_LEN + 1]; /* the extension of the store page it was asked on, or "" */
    uint32_t  uid;                 /* who asked through mozAddonManager, 0 = a plain link */
    uint64_t  doc;                 /* the document it was: its ids mean nothing to the next one */
    int       req;
};

/* --- what is installed --- */

static int ext_cmp(const void *a, const void *b) {
    return strcasecmp(((const ext_entry *)a)->name, ((const ext_entry *)b)->name);
}

/* The id webext_store gives a package file: its name without the suffix. */
static void entry_stem(const ext_entry *e, char *out, size_t cap) {
    snprintf(out, cap, "%s", e->name);
    size_t n = strlen(out);
    if (n > 4 && (strcmp(out + n - 4, ".xpi") == 0 || strcmp(out + n - 4, ".crx") == 0 || strcmp(out + n - 4, ".zip") == 0))
        out[n - 4] = '\0';
}

size_t addons_list(browser_window *w, ext_entry *out, size_t cap) {
    hcf_dirs hd;
    size_t n = 0;
    hcf_search_dirs_from_env(&hd);
    for (size_t d = 0; d < hd.n; ++d) {
        char dir[PATH_MAX];
        int r = snprintf(dir, sizeof dir, "%s/extensions", hd.path[d]);
        DIR *dp = (r > 0 && (size_t)r < sizeof dir) ? opendir(dir) : NULL;
        if (dp == NULL) continue;
        for (struct dirent *de; (de = readdir(dp)) != NULL && n < cap;) {
            if (de->d_name[0] == '.' || strlen(de->d_name) >= sizeof out[0].file) continue;
            ext_entry *e = &out[n++];
            snprintf(e->dir, sizeof e->dir, "%s", dir);
            snprintf(e->file, sizeof e->file, "%s", de->d_name);
            snprintf(e->name, sizeof e->name, "%s", de->d_name);
            e->on = !wxs_is_disabled(e->file);
            if (!e->on) e->name[strlen(e->name) - (sizeof WXS_DISABLED_EXT - 1)] = '\0';
        }
        closedir(dp);
    }
    if (n > 1) qsort(out, n, sizeof *out, ext_cmp);
    for (size_t i = 0; i < n; ++i) {
        char stem[sizeof out[0].name];
        entry_stem(&out[i], stem, sizeof stem);
        size_t k = wxs_ext_index(w->webext, stem);
        const char *nm = k != (size_t)-1 ? wxs_name(w->webext, k) : NULL;
        snprintf(out[i].shown, sizeof out[i].shown, "%s", (nm != NULL && nm[0] != '\0') ? nm : stem);
    }
    return n;
}

static int entry_path(const ext_entry *e, char *out, size_t cap) {
    int r = snprintf(out, cap, "%s/%s", e->dir, e->file);
    return r > 0 && (size_t)r < cap;
}

/* The one check every package passes: readable, and a CRX3 signed by the key its id names -- its id is
 * then that one, as in Chrome. want: the only id accepted, or "". NULL, or why it was refused. */
static const char *package_refused(const uint8_t *b, size_t n, const char *want, xi_info *in) {
    char id[CWS_ID_LEN + 1];
    xi_status st = xi_check(b, n, in);
    if (st != XI_OK) return xi_status_text(st);
    switch (cws_crx_verify(b, n, id)) {
        case CWS_ERR_SIGNATURE: return "The signature of its package is not valid.";
        case CWS_ERR_FORMAT:    return want[0] == '\0' ? NULL : "The store sent something that is not its package.";
        case CWS_OK:
        default: break;
    }
    if (want[0] != '\0' && strcmp(want, id) != 0) return "The package that arrived is another extension's.";
    snprintf(in->id, sizeof in->id, "%s", id);
    snprintf(in->file, sizeof in->file, "%s.crx", id);
    return NULL;
}

/* The manifest of an installed package. 0 for a folder or an unreadable one. */
static int entry_info(const ext_entry *e, xi_info *in) {
    char path[PATH_MAX + 300];
    size_t n = 0;
    struct stat st;
    if (!entry_path(e, path, sizeof path) || lstat(path, &st) != 0 || !S_ISREG(st.st_mode)) return 0;
    uint8_t *b = read_file_bounded(path, PKG_MAX, &n);
    char id[CWS_ID_LEN + 1];
    int ok = b != NULL && xi_check(b, n, in) == XI_OK;
    if (ok && cws_crx_id(b, n, id)) snprintf(in->id, sizeof in->id, "%s", id);   /* verified when it was installed */
    free(b);
    return ok;
}

/* The installed package whose manifest says id. */
static int find_id(browser_window *w, const char *id, ext_entry *out, xi_info *in) {
    char stem[XI_STEM_MAX + 1], have[sizeof out->name];
    int found = 0;
    ext_entry *v = (ext_entry *)calloc(ADDONS_MAX, sizeof *v);
    if (v == NULL || !xi_stem(id, stem, sizeof stem)) { free(v); return 0; }
    size_t n = addons_list(w, v, ADDONS_MAX);
    for (size_t i = 0; i < n && !found; ++i) {
        entry_stem(&v[i], have, sizeof have);
        if (strcmp(have, stem) != 0 || !entry_info(&v[i], in) || strcmp(in->id, id) != 0) continue;
        *out = v[i];
        found = 1;
    }
    free(v);
    return found;
}

/* --- what was installed under each id --- */

#define PINS_ID "freedom:pins"     /* ':' is outside the alphabet of an extension's id */

static int hash_hex(const uint8_t *b, size_t n, char hex[AAP_HASH_HEX + 1]) {
    unsigned char d[EVP_MAX_MD_SIZE];
    unsigned int dl = 0;
    hex[0] = '\0';
    if (EVP_Digest(b, n, d, &dl, EVP_sha256(), NULL) != 1 || dl * 2u != AAP_HASH_HEX) return 0;
    for (unsigned int i = 0; i < dl; ++i) snprintf(hex + 2u * i, 3, "%02x", d[i]);
    return 1;
}

static xpn_list *pins(browser_window *w) {
    if (w->ext_pins != NULL) return w->ext_pins;
    w->ext_pins = (xpn_list *)calloc(1, sizeof *w->ext_pins);
    if (w->ext_pins == NULL || !w->profile_rw) return w->ext_pins;
    if (!w->profile.ready) { w->ext_pins_ro = 1; return w->ext_pins; }
    uint8_t *b = NULL;
    size_t n = 0;
    xp_status st = xp_load(w->profile.dir, w->profile.key, PINS_ID, &b, &n);
    w->ext_pins_ro = st != XP_ABSENT && (st != XP_OK || xpn_read((const char *)b, n, w->ext_pins) != 0);
    if (b != NULL) xp_free(b, n);
    return w->ext_pins;
}

static void pins_save(browser_window *w) {
    if (w->ext_pins == NULL || w->ext_pins_ro || !w->profile_rw || !w->profile.ready) return;
    char *t = (char *)malloc(XPN_TEXT_MAX);
    size_t n = t != NULL ? xpn_write(w->ext_pins, t, XPN_TEXT_MAX) : (size_t)-1;
    if (n == (size_t)-1 || xp_save(w->profile.dir, w->profile.key, PINS_ID, (const uint8_t *)t, n) != XP_OK)
        fprintf(stderr, "freedom: the record of installed extensions was not saved\n");
    free(t);
}

static xpn_rec rec_of(const xi_info *in, const char *hash, const char *from) {
    xpn_rec r;
    memset(&r, 0, sizeof r);
    snprintf(r.id, sizeof r.id, "%s", in->id);
    snprintf(r.version, sizeof r.version, "%s", in->version);
    snprintf(r.sha256, sizeof r.sha256, "%s", hash);
    snprintf(r.from, sizeof r.from, "%s", from);
    return r;
}

/* What is installed as e: what its file is now, and where it came from if that was recorded. */
static xpn_rec installed_rec(browser_window *w, const ext_entry *e, const xi_info *in) {
    char path[PATH_MAX + 300], hash[AAP_HASH_HEX + 1] = "";
    size_t n = 0;
    uint8_t *b = entry_path(e, path, sizeof path) ? read_file_bounded(path, PKG_MAX, &n) : NULL;
    if (b != NULL) (void)hash_hex(b, n, hash);
    free(b);
    const xpn_rec *p = xpn_find(pins(w), in->id);
    return rec_of(in, hash, p != NULL ? p->from : "");
}

/* --- telling addons.mozilla.org --- */

static const page_live *tab_live(const browser_window *w, int i, const char **top) {
    int here = i == w->active_tab;
    *top = here ? w->cur_top : w->tab_slots[i].cur_top;
    return here ? &w->live : &w->tab_slots[i].live;
}

static void tell(browser_window *w, uint32_t uid, int req, const char *msg) {
    win_enqueue(w, WIN_ACT_EVENT, uid, TAB_WSE_ADDONS, req, msg, strlen(msg));
}

/* The answer to the page that started this install, while it is still that page. */
static void tell_asker(browser_window *w, const char *msg) {
    struct addons_ui *u = w->addons;
    const char *top;
    for (int i = 0; u->uid != 0 && i < w->tab_count; ++i) {
        const page_live *lv = tab_live(w, i, &top);
        if (lv->uid == u->uid && lv->doc_gen == u->doc && aap_origin_ok(top)) tell(w, u->uid, u->req, msg);
    }
}

static void tell_changed(browser_window *w, const char *what, const char *id) {
    char m[ADDON_MSG_MAX];
    const char *top;
    int r = snprintf(m, sizeof m, "changed\n%s\n%s", what, id);
    if (r < 0 || (size_t)r >= sizeof m) return;
    for (int i = 0; i < w->tab_count; ++i) {
        const page_live *lv = tab_live(w, i, &top);
        if (lv->uid != 0 && aap_origin_ok(top)) tell(w, lv->uid, 0, m);
    }
}

/* --- changing what is installed --- */

int addons_enable(browser_window *w, const ext_entry *e, int on) {
    char from[PATH_MAX + 300], to[PATH_MAX + 300];
    xi_info in;
    int known = entry_info(e, &in);
    if (e->on == on) return 0;
    int b = snprintf(to, sizeof to, "%s/%s%s", e->dir, e->name, on ? "" : WXS_DISABLED_EXT);
    if (!entry_path(e, from, sizeof from) || b <= 0 || (size_t)b >= sizeof to) return -1;
    if (renameat2(AT_FDCWD, from, AT_FDCWD, to, RENAME_NOREPLACE) != 0) return -1;
    (void)ext_reload(w);
    if (known) tell_changed(w, on ? "onEnabled" : "onDisabled", in.id);
    return 0;
}

addons_removed addons_remove(browser_window *w, const ext_entry *e) {
    char path[PATH_MAX + 300];
    struct stat st;
    xi_info in;
    int known = entry_info(e, &in);
    if (!entry_path(e, path, sizeof path) || lstat(path, &st) != 0) return ADDONS_NOT_REMOVED;
    if (S_ISDIR(st.st_mode)) return ADDONS_IS_FOLDER;   /* the user's own development copy */
    if (!S_ISREG(st.st_mode) || unlink(path) != 0) return ADDONS_NOT_REMOVED;
    (void)ext_reload(w);
    if (known) {
        xpn_drop(pins(w), in.id);      /* what the user removed leaves no trace */
        pins_save(w);
        tell_changed(w, "onUninstalled", in.id);
    }
    return ADDONS_REMOVED;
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
    return mkdir(out, 0700) == 0 || errno == EEXIST;
}

/* Writes the package beside its final name (0600, exclusive) and renames it in; one of the same file
 * name is the same extension, so the new one replaces it. */
static int write_package(const struct addons_ui *u) {
    char dir[PATH_MAX], tmp[PATH_MAX + 32], dst[PATH_MAX + XI_FILE_MAX + 2], off_name[PATH_MAX + XI_FILE_MAX + 16];
    if (!install_dir(dir, sizeof dir)) return -1;
    int a = snprintf(tmp, sizeof tmp, "%s/.install-XXXXXX", dir), b = snprintf(dst, sizeof dst, "%s/%s", dir, u->xi.file);
    int c = snprintf(off_name, sizeof off_name, "%s/%s%s", dir, u->xi.file, WXS_DISABLED_EXT);
    if (a <= 0 || (size_t)a >= sizeof tmp || b <= 0 || (size_t)b >= sizeof dst || c <= 0 || (size_t)c >= sizeof off_name) return -1;
    int fd = mkostemp(tmp, O_CLOEXEC), ok = 1;
    if (fd < 0) return -1;
    (void)fchmod(fd, 0600);
    for (size_t off = 0; ok && off < u->len;) {
        ssize_t n = write(fd, u->pkg + off, u->len - off);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) ok = 0; else off += (size_t)n;
    }
    if (fsync(fd) != 0) ok = 0;
    if (close(fd) != 0) ok = 0;
    if (ok && rename(tmp, dst) != 0) ok = 0;
    if (!ok) { unlink(tmp); return -1; }
    (void)unlink(off_name);        /* a switched-off copy of it: this one is on */
    return 0;
}

/* --- the panel --- */

static struct addons_ui *ui(browser_window *w) {
    if (w->addons == NULL && (w->addons = (struct addons_ui *)calloc(1, sizeof *w->addons)) != NULL) w->addons->hot = -1;
    return w->addons;
}

static void drop(browser_window *w) {
    struct addons_ui *u = w->addons;
    if (u == NULL) return;
    nt_cancel(u->nav);
    nt_unref(&u->nav);
    free(u->pkg);
    memset(u, 0, sizeof *u);
    u->hot = -1;
}

void addons_free(browser_window *w) {
    drop(w);
    free(w->addons);
    w->addons = NULL;
    free(w->ext_pins);
    w->ext_pins = NULL;
}

static void show(browser_window *w, xpr_stage s) {
    w->addons->stage = s;
    w->addons->shown_ms = now_ms();
    w->addons->hot = -1;
    redraw(w);
}

static void fail(browser_window *w, const char *code, const char *why) {
    char m[64];
    snprintf(m, sizeof m, "failed\n%s", code);
    tell_asker(w, m);
    w->addons->why = why;
    show(w, XPR_FAILED);
}

static void host_of(const char *url, char *out, size_t cap) {
    if (url == NULL || rp_host_of(url, out, cap) != 0) out[0] = '\0';
}

/* Shows the package bytes (taken), fetched from url or from the place named from, for the user to decide. */
static void ask(browser_window *w, const char *url, const char *from, char *bytes, size_t len, const xi_info *in) {
    struct addons_ui *u = w->addons;
    ext_entry e;
    xi_info old;
    u->pkg = (uint8_t *)bytes;
    u->len = len;
    u->xi = *in;
    u->update = find_id(w, in->id, &e, &old);
    if (u->store[0] != '\0') from = "the Chrome Web Store";
    if (from != NULL) snprintf(u->from, sizeof u->from, "%s", from);
    else host_of(url, u->from, sizeof u->from);
    (void)hash_hex(u->pkg, len, u->hash);
    u->warn[0] = '\0';
    if (u->update) {
        char id[CWS_ID_LEN + 1];
        xpn_rec had = installed_rec(w, &e, &old), next = rec_of(in, u->hash, u->from);
        int proven = cws_crx_verify(u->pkg, len, id) == CWS_OK && strcmp(id, in->id) == 0;
        (void)xpn_say(xpn_judge(&had, &next, proven, old.perms, in->perms), &had, &next, u->warn);
    }
    if (u->warn[0] == '\0' && in->holds_requests)
        snprintf(u->warn, sizeof u->warn, "It asks to run its own code on every request before it leaves: pages wait for "
                 "it, up to a limit. Extensions that hand over rules instead do not slow them down.");
    show(w, XPR_ASK);
}

static int offer(browser_window *w, const char *url, const char *from, char *bytes, size_t len, const char **why) {
    xi_info in;
    *why = package_refused((const uint8_t *)bytes, len, "", &in);
    if (*why == NULL && ui(w) == NULL) *why = "Out of memory.";
    if (*why != NULL) return 0;
    if (w->addons->stage == XPR_ASK || w->addons->stage == XPR_DOWNLOADING) tell_asker(w, "cancelled");
    drop(w);
    ask(w, url, from, bytes, len, &in);
    return 1;
}

int addons_offer(browser_window *w, const char *url, char *bytes, size_t len, const char **why) {
    return offer(w, url, NULL, bytes, len, why);
}

int addons_offer_file(browser_window *w, const char *path, const char **why) {
    size_t len = 0;
    char *b = (char *)read_file_bounded(path, PKG_MAX, &len);
    *why = "It could not be read.";
    if (b != NULL && offer(w, NULL, "a file on this computer", b, len, why)) return 1;
    free(b);
    return 0;
}

static void install(browser_window *w) {
    struct addons_ui *u = w->addons;
    char m[ADDON_MSG_MAX];
    if (u->pkg == NULL || write_package(u) != 0) {
        fail(w, "ERROR_FILE_ACCESS", "Its file could not be written: the extensions directory is not writable.");
        return;
    }
    xpn_rec now = rec_of(&u->xi, u->hash, u->from);
    if (pins(w) != NULL && xpn_put(w->ext_pins, &now) == 0) pins_save(w);
    (void)ext_reload(w);
    int r = snprintf(m, sizeof m, "installed\n%s", u->xi.id);
    if (r > 0 && (size_t)r < sizeof m) tell_asker(w, m);
    tell_changed(w, "onInstalled", u->xi.id);
    free(u->pkg);
    u->pkg = NULL;
    settings_exts_changed(w);
    show(w, XPR_DONE);
}

static double measure(void *ctx, const char *s, size_t n, xpr_font f);

static int panel_now(browser_window *w, cairo_t *cr, xpr_panel *p) {
    const struct addons_ui *u = w->addons;
    if (u == NULL || u->stage == XPR_NONE) return 0;
    xpr_in in = { .stage = u->stage, .update = u->update, .name = u->xi.name[0] != '\0' ? u->xi.name : u->xi.id,
                  .version = u->xi.version, .perms = u->xi.perms, .perms_more = u->xi.perms_more, .sha256 = u->hash,
                  .warn = u->warn, .from = u->from, .why = u->why };
    (void)nt_progress(u->nav, &in.now, &in.total);
    chl_layout l = chrome_of(w);
    return xpr_build(&in, (double)w->width, (double)w->height, l.url.x, l.content_top, measure, cr, p) == 0;
}

static int panel_event(browser_window *w, xpr_panel *p) {
    if (w->addons == NULL || w->addons->stage == XPR_NONE || w->cairo_surface == NULL) return 0;
    cairo_t *cr = cairo_create(w->cairo_surface);
    int ok = panel_now(w, cr, p);
    cairo_destroy(cr);
    return ok;
}

static void act(browser_window *w, xpr_act a) {
    if (a == XPR_ACT_ADD) {
        if (xpr_armed(w->addons->shown_ms, now_ms())) install(w);
        return;
    }
    if (a == XPR_ACT_CANCEL) tell_asker(w, "cancelled");
    drop(w);
    redraw(w);
}

int addons_press(browser_window *w, double x, double y) {
    xpr_panel p;
    if (!panel_event(w, &p)) return 0;
    int h = xpr_hit(&p, x, y);
    if (h == XPR_HIT_OUTSIDE) {     /* a question stays until it is answered; a notice goes */
        if (w->addons->stage == XPR_DONE || w->addons->stage == XPR_FAILED) { drop(w); redraw(w); }
        return 0;
    }
    if (h >= 0) act(w, p.buttons[h].act);
    return 1;
}

int addons_hover(browser_window *w, double x, double y) {
    xpr_panel p;
    if (!panel_event(w, &p)) return -1;
    int h = xpr_hit(&p, x, y), b = h >= 0 ? h : -1;
    if (b != w->addons->hot) { w->addons->hot = b; redraw(w); }
    return h == XPR_HIT_OUTSIDE ? -1 : b >= 0 ? CSS_CUR_POINTER : CSS_CUR_DEFAULT;
}

int addons_escape(browser_window *w) {
    if (w->addons == NULL || w->addons->stage == XPR_NONE) return 0;
    act(w, w->addons->stage == XPR_ASK || w->addons->stage == XPR_DOWNLOADING ? XPR_ACT_CANCEL : XPR_ACT_OK);
    return 1;
}

/* --- requests of the page --- */

static int digest_is(const uint8_t *b, size_t n, const char *want) {
    char hex[AAP_HASH_HEX + 1];
    return want[0] == '\0' || (hash_hex(b, n, hex) && CRYPTO_memcmp(hex, want, AAP_HASH_HEX) == 0);
}

int addons_deliver(browser_window *w, fetch_job *j) {
    struct addons_ui *u = w->addons;
    if (!j->addon) return 0;
    if (u == NULL || u->nav == NULL || nt_id(u->nav) != nt_id(j->nav)) return 1;   /* cancelled meanwhile */
    nt_unref(&u->nav);
    xi_info in;
    if (j->status != SF_OK || j->http_code >= 400 || j->html == NULL) {
        fail(w, "ERROR_NETWORK_FAILURE", j->ext_block != NULL ? "Another extension blocked its download." : "Its download failed. Try again.");
    } else if (!digest_is((const uint8_t *)j->html, j->html_len, u->sha256)) {
        fail(w, "ERROR_INCORRECT_HASH", "The file that arrived is not the one the site announced.");
    } else {
        const char *why = package_refused((const uint8_t *)j->html, j->html_len, u->store, &in);
        if (why != NULL) {
            fail(w, "ERROR_CORRUPT_FILE", why);
        } else {
            tell_asker(w, "downloaded");
            char *bytes = j->html;
            j->html = NULL;
            ask(w, j->url, NULL, bytes, j->html_len, &in);
        }
    }
    return 1;
}

static void answer_get(browser_window *w, uint32_t uid, int req, const char *id) {
    ext_entry e;
    xi_info in;
    char m[ADDON_MSG_MAX];
    int r = find_id(w, id, &e, &in) ? snprintf(m, sizeof m, "addon\n%s\n%s\n%d\n%s", in.id, in.version, e.on, in.name) : -1;
    tell(w, uid, req, r > 0 && (size_t)r < sizeof m ? m : "none");
}

static void start_install(browser_window *w, uint32_t uid, uint64_t doc, int req, const aap_req *q) {
    struct addons_ui *u = ui(w);
    if (u == NULL || u->stage == XPR_ASK || u->stage == XPR_DOWNLOADING) { tell(w, uid, req, "failed\nERROR_BUSY"); return; }
    drop(w);
    u->uid = uid;
    u->doc = doc;
    u->req = req;
    memcpy(u->sha256, q->sha256, sizeof u->sha256);
    u->nav = addon_launch(w, q->url);
    if (u->nav == NULL) { fail(w, "ERROR_NETWORK_FAILURE", "Its download could not start."); return; }
    show(w, XPR_DOWNLOADING);
}

/* --- the Chrome Web Store (spec/web_store.md) --- */

int addons_store_state(const browser_window *w) {
    char id[CWS_ID_LEN + 1];
    if (!cws_item_id(w->cur_top, id)) return 0;
    return w->webext != NULL && wxs_ext_index(w->webext, id) != (size_t)-1 ? 2 : 1;
}

void addons_store_click(browser_window *w) {
    char id[CWS_ID_LEN + 1], url[CWS_URL_MAX];
    ext_entry e;
    xi_info in;
    if (!cws_item_id(w->cur_top, id) || cws_crx_url(id, url, sizeof url) != 0) return;
    if (addons_store_state(w) == 2) {
        if (!find_id(w, id, &e, &in) || addons_remove(w, &e) != ADDONS_REMOVED)
            browser_set_status(&w->bs, "This extension could not be removed.", now_ms());
        settings_exts_changed(w);
        redraw(w);
        return;
    }
    struct addons_ui *u = ui(w);
    if (u == NULL || u->stage == XPR_ASK || u->stage == XPR_DOWNLOADING) return;
    drop(w);
    memcpy(u->store, id, sizeof u->store);
    u->nav = addon_launch(w, url);
    if (u->nav == NULL) { fail(w, "ERROR_NETWORK_FAILURE", "Its download could not start."); return; }
    show(w, XPR_DOWNLOADING);
}

void addons_from_page(browser_window *w, uint32_t uid, const char *url, const tab_page *page) {
    const char *top;
    const page_live *lv = NULL;
    for (int i = 0; i < w->tab_count && lv == NULL; ++i) {
        const page_live *t = tab_live(w, i, &top);
        if (uid != 0 && t->uid == uid && aap_origin_ok(top) && aap_origin_ok(url)) lv = t;
    }
    if (lv == NULL) return;        /* a frame, or another site: whatever its worker says */
    uint64_t doc = lv->doc_gen;
    for (size_t i = 0; i < page->nws; ++i) {
        const tab_ws_op *op = &page->ws[i];
        aap_req q;
        ext_entry e;
        xi_info in;
        if (op->kind != TAB_WS_ADDONS || op->id <= 0 || aap_parse(op->data, op->len, &q) != 0) continue;
        switch (q.verb) {
            case AAP_GET:     answer_get(w, uid, op->id, q.id); break;
            case AAP_INSTALL: start_install(w, uid, doc, op->id, &q); break;
            case AAP_ENABLE:
                tell(w, uid, op->id, find_id(w, q.id, &e, &in) && addons_enable(w, &e, q.on) == 0 ? "ok" : "no");
                settings_exts_changed(w);
                break;
            case AAP_UNINSTALL:
                tell(w, uid, op->id, find_id(w, q.id, &e, &in) && addons_remove(w, &e) == ADDONS_REMOVED ? "ok" : "no");
                settings_exts_changed(w);
                break;
            case AAP_NONE:
            default: break;
        }
    }
}

int addons_step(browser_window *w, uint64_t now) {
    struct addons_ui *u = w->addons;
    if (u == NULL || u->stage != XPR_DOWNLOADING) return -1;
    if (now - u->step_ms >= ADDON_STEP_MS) {
        int64_t got = 0, total = 0;
        char m[64];
        u->step_ms = now;
        if (nt_progress(u->nav, &got, &total) == LDS_RECEIVE) {
            snprintf(m, sizeof m, "progress\n%lld\n%lld", (long long)got, (long long)total);
            tell_asker(w, m);
        }
        redraw(w);
    }
    return ADDON_STEP_MS;
}

/* --- painting --- */

static void use_font(cairo_t *cr, xpr_font f) {
    bui_chrome_font(cr, f == XPR_FONT_TITLE ? 15.0 : 13.0);
    if (f == XPR_FONT_TITLE) cairo_select_font_face(cr, BUI_CHROME_FONT, CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
}

static double measure(void *ctx, const char *s, size_t n, xpr_font f) {
    char buf[XPR_ROW_MAX];
    cairo_text_extents_t te;
    if (n >= sizeof buf) return 1e6;
    memcpy(buf, s, n);
    buf[n] = '\0';
    use_font((cairo_t *)ctx, f);
    cairo_text_extents((cairo_t *)ctx, buf, &te);
    return te.x_advance;
}

static void paint_button(cairo_t *cr, const ui_theme *th, const xpr_button *b, int hot, int armed) {
    double dim = b->act == XPR_ACT_ADD && !armed ? 0.45 : 1.0;
    cairo_text_extents_t te;
    cairo_font_extents_t fe;
    if (b->primary) cairo_set_source_rgba(cr, 0.0, 0.38, 0.88, dim * (hot ? 0.85 : 1.0));   /* white on it stays readable in every theme */
    else cairo_set_source_rgba(cr, th->menu_text.r, th->menu_text.g, th->menu_text.b, hot ? 0.20 : 0.11);
    bui_round_rect(cr, b->r.x, b->r.y, b->r.w, b->r.h, 5.0);
    cairo_fill(cr);
    use_font(cr, XPR_FONT_BODY);
    cairo_font_extents(cr, &fe);
    cairo_text_extents(cr, b->label, &te);
    if (b->primary) cairo_set_source_rgba(cr, 1.0, 1.0, 1.0, dim);
    else set_rgb(cr, th->menu_text);
    cairo_move_to(cr, b->r.x + (b->r.w - te.x_advance) / 2.0, b->r.y + (b->r.h + fe.ascent - fe.descent) / 2.0);
    cairo_show_text(cr, b->label);
}

void addons_paint(cairo_t *cr, browser_window *w) {
    static xpr_panel p;            /* the window paints on one thread */
    if (!panel_now(w, cr, &p)) return;
    const ui_theme *th = &w->theme;
    const struct addons_ui *u = w->addons;
    cairo_save(cr);
    bui_paint_popup_box(cr, th, p.panel);
    for (int i = 0; i < p.n_rows; ++i) {
        const xpr_row *r = &p.rows[i];
        cairo_font_extents_t fe;
        use_font(cr, r->font);
        cairo_font_extents(cr, &fe);
        cairo_set_source_rgba(cr, th->menu_text.r, th->menu_text.g, th->menu_text.b, r->font == XPR_FONT_DIM ? 0.65 : 1.0);
        if (r->font == XPR_FONT_WARN) {      /* amber that reads on the light and the dark menu */
            int light = th->menu_text.r + th->menu_text.g + th->menu_text.b > 1.5;
            cairo_set_source_rgb(cr, light ? 1.0 : 0.62, light ? 0.76 : 0.30, light ? 0.29 : 0.0);
        }
        if (r->bullet) {
            cairo_new_sub_path(cr);
            cairo_arc(cr, r->x - 10.0, r->y + r->h / 2.0, 2.2, 0.0, 6.283185307179586);
            cairo_fill(cr);
        }
        cairo_move_to(cr, r->x, r->y + (r->h + fe.ascent - fe.descent) / 2.0);
        cairo_show_text(cr, r->text);
    }
    if (p.bar.w > 0.0) {
        double at = p.frac >= 0.0 ? 0.0 : (double)(now_ms() % 1400u) / 1400.0 * 0.75;
        cairo_set_source_rgba(cr, th->menu_text.r, th->menu_text.g, th->menu_text.b, 0.18);
        bui_round_rect(cr, p.bar.x, p.bar.y, p.bar.w, p.bar.h, p.bar.h / 2.0);
        cairo_fill(cr);
        set_rgb(cr, th->accent);
        cairo_rectangle(cr, p.bar.x + p.bar.w * at, p.bar.y, p.bar.w * (p.frac >= 0.0 ? p.frac : 0.25), p.bar.h);
        cairo_fill(cr);
    }
    int armed = xpr_armed(u->shown_ms, now_ms());
    for (int i = 0; i < p.n_buttons; ++i) paint_button(cr, th, &p.buttons[i], u->hot == i, armed);
    cairo_restore(cr);
}

/* Ms until Add starts to answer (one repaint shows it), or -1. */
int addons_arm_wait(const browser_window *w, uint64_t now) {
    const struct addons_ui *u = w->addons;
    if (u == NULL || u->stage != XPR_ASK || now - u->shown_ms > XPR_ARM_MS + 200u) return -1;
    return xpr_armed(u->shown_ms, now) ? 50 : (int)(XPR_ARM_MS - (now - u->shown_ms));
}
