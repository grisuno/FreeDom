#define _GNU_SOURCE
#include "webext_store.h"

#include <dirent.h>
#include <pthread.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "ext_api.h"
#include "header_ops.h"
#include "json_lite.h"
#include "req_meta.h"
#include "url.h"
#include "webext.h"
#include "zip_read.h"

typedef struct wxs_file {
    char  *data;
    size_t len;
} wxs_file;

typedef struct wxs_entry {
    wxs_file *css, *js;    /* parallel to the manifest entry's css/js lists */
} wxs_entry;

/* Where an extension's files come from: its directory, or the ZIP of a .xpi/.crx/.zip
 * package (spec/webext.md section 8). Every read goes through src_read. */
typedef struct wxs_src {
    int         dfd;   /* -1 for a package */
    zr_archive *zip;
} wxs_src;

typedef struct wxs_ext {
    wx_manifest m;
    char       *display_name;
    char       *meta;
    size_t      meta_len;
    wxs_entry  *entries;   /* parallel to m.scripts */
    char      **war;       /* DNR redirect targets, preloaded (spec/dnr.md) */
    wxs_file   *war_body;  /* WXS_MAX_REDIRECTS slots; append-only (a fetch may be serving one) */
    size_t      nwar;
    unsigned char *net_on; /* parallel to m.dnr_paths: enabled now (spec/dnr.md 1b) */
    char       *net_rules; /* dynamic + session rules, a JSON array; NULL: none */
    size_t      net_rules_len;
    wxs_file   *bg;        /* parallel to m.bg_scripts; NULL: no background */
    wxs_src     src;       /* kept open: a background and its registrations read files later */
    char       *pkg;       /* the package bytes the archive borrows; NULL for a directory */
} wxs_ext;

#define WXS_MAX_RULES_FILE ((size_t)(16u * 1024u * 1024u))
#define WXS_MAX_REDIRECTS  256u
#define WXS_MAX_ASSET      ((size_t)(32u * 1024u * 1024u))   /* a file served on request (a WebAssembly SDK) */
#define WXS_ID_CAP         136u   /* an extension id (<= 128) + NUL */

/* Content scripts an extension registered at run time (scripting.registerContentScripts): a
 * second manifest-shaped layer, replaced whole under dmu (bundles are built on other threads). */
typedef struct wxs_dyn {
    wx_manifest m;
    wxs_entry  *entries;
    wxs_file    api;       /* user_scripts.api_script, read when a user script is registered */
    int         on;
} wxs_dyn;

struct wxs_store {
    wxs_ext        *e;
    size_t          n;
    dnr_engine     *dnr;   /* swapped whole under nlk (spec/dnr.md 1b) */
    pthread_rwlock_t nlk;
    wxs_dyn        *dyn;   /* WX_MAX_EXTS */
    pthread_mutex_t dmu;
};

/* Opens rel (a wx_path_ok path) beneath dirfd without following any symlink, and reads it
 * whole when it is a regular file of at most cap bytes. NULL otherwise. */
static char *read_beneath(int dirfd, const char *rel, size_t cap, size_t *len) {
    *len = 0;
    if (!wx_path_ok(rel)) return NULL;
    char path[300];
    int pr = snprintf(path, sizeof path, "%s", rel);
    if (pr < 0 || (size_t)pr >= sizeof path) return NULL;
    char *comp = path;
    if (comp[0] == '.' && comp[1] == '/') comp += 2;
    int cur = dup(dirfd);
    if (cur < 0) return NULL;
    for (;;) {
        char *slash = strchr(comp, '/');
        if (slash == NULL) break;
        *slash = '\0';
        int nx = openat(cur, comp, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
        close(cur);
        if (nx < 0) return NULL;
        cur = nx;
        comp = slash + 1;
    }
    int fd = openat(cur, comp, O_RDONLY | O_NOFOLLOW | O_CLOEXEC | O_NONBLOCK);
    close(cur);
    if (fd < 0) return NULL;
    struct stat st;
    if (fstat(fd, &st) != 0 || !S_ISREG(st.st_mode) || st.st_size < 0 || (size_t)st.st_size > cap) {
        close(fd);
        return NULL;
    }
    size_t n = (size_t)st.st_size;
    char *buf = (char *)malloc(n + 1);
    if (buf == NULL) { close(fd); return NULL; }
    size_t got = 0;
    while (got < n) {
        ssize_t r = read(fd, buf + got, n - got);
        if (r < 0 && errno == EINTR) continue;
        if (r <= 0) break;
        got += (size_t)r;
    }
    close(fd);
    if (got != n) { free(buf); return NULL; }
    buf[n] = '\0';
    *len = n;
    return buf;
}

static char *src_read(const wxs_src *s, const char *rel, size_t cap, size_t *len) {
    *len = 0;
    if (s->zip == NULL) return read_beneath(s->dfd, rel, cap, len);
    if (!wx_path_ok(rel)) return NULL;
    if (rel[0] == '.' && rel[1] == '/') rel += 2;
    long i = zr_find(s->zip, rel);
    return i < 0 ? NULL : (char *)zr_extract(s->zip, (size_t)i, cap, len);
}

static void files_free(wxs_file *f, size_t n) {
    if (f == NULL) return;
    for (size_t i = 0; i < n; ++i) free(f[i].data);
    free(f);
}

static void src_close(wxs_src *src, char *pkg);

static void entries_free(wxs_entry *en, const wx_manifest *m) {
    for (size_t i = 0; en != NULL && i < m->n_scripts; ++i) {
        files_free(en[i].css, m->scripts[i].css.n);
        files_free(en[i].js, m->scripts[i].js.n);
    }
    free(en);
}

static void dyn_free(wxs_dyn *d) {
    if (!d->on) return;
    entries_free(d->entries, &d->m);
    wx_manifest_free(&d->m);
    free(d->api.data);
    memset(d, 0, sizeof *d);
}

static void ext_free(wxs_ext *x) {
    entries_free(x->entries, &x->m);
    for (size_t i = 0; i < x->nwar; ++i) { free(x->war[i]); free(x->war_body[i].data); }
    free(x->war);
    free(x->war_body);
    free(x->net_on);
    free(x->net_rules);
    files_free(x->bg, x->m.bg_scripts.n);
    wx_manifest_free(&x->m);
    free(x->display_name);
    free(x->meta);
    if (x->src.dfd >= 0 || x->src.zip != NULL) src_close(&x->src, x->pkg);
    memset(x, 0, sizeof *x);
    x->src.dfd = -1;
}

/* code: bit i set when entry i is the text itself (wx_cscripts_parse). */
static wxs_file *read_list(const wxs_src *src, const wx_list *l, uint32_t code) {
    if (l->n == 0) return NULL;
    wxs_file *f = (wxs_file *)calloc(l->n, sizeof *f);
    if (f == NULL) return NULL;
    for (size_t i = 0; i < l->n; ++i) {
        if (i < 32 && (code >> i & 1u)) f[i].data = strdup(l->v[i]), f[i].len = strlen(l->v[i]);
        else f[i].data = src_read(src, l->v[i], WX_MAX_FILE_BYTES, &f[i].len);
        if (f[i].data == NULL) { files_free(f, l->n); return NULL; }
    }
    return f;
}

/* messages.json of the default locale (or "en"), canonical; "{}" when absent or broken. */
static char *messages_of(const wxs_src *src, const wx_manifest *m, size_t *len) {
    const char *loc = (m->default_locale != NULL && m->default_locale[0] != '\0') ? m->default_locale : "en";
    char rel[160];
    int r = snprintf(rel, sizeof rel, "_locales/%s/messages.json", loc);
    char *out = NULL;
    if (r > 0 && (size_t)r < sizeof rel && strchr(loc, '/') == NULL) {
        size_t n = 0;
        char *raw = src_read(src, rel, WX_MAX_MANIFEST, &n);
        jsl_doc *d = raw ? jsl_parse(raw, n, JSL_COMMENTS) : NULL;
        if (d != NULL && jsl_type_of(d, jsl_root(d)) == JSL_OBJECT) out = jsl_write(d, jsl_root(d), len);
        jsl_free(d);
        free(raw);
    }
    if (out == NULL) { out = strdup("{}"); *len = out ? 2 : 0; }
    return out;
}

static const char *package_suffix(const char *name) {
    static const char *const sfx[] = { ".xpi", ".crx", ".zip" };
    size_t n = strlen(name);
    for (size_t i = 0; i < sizeof sfx / sizeof sfx[0]; ++i)
        if (n > 4 && strcmp(name + n - 4, sfx[i]) == 0) return name + n - 4;
    return NULL;
}

/* Opens name beneath rootfd as an extension source: a directory, or a package file whose
 * bytes stay in *pkg (the archive borrows them). The fallback id is the name without suffix. */
static int src_open(int rootfd, const char *name, wxs_src *src, char **pkg, char *stem, size_t stem_cap) {
    src->dfd = -1;
    src->zip = NULL;
    *pkg = NULL;
    const char *sfx = package_suffix(name);
    size_t sl = sfx ? (size_t)(sfx - name) : strlen(name);
    if (sl >= stem_cap) return -1;
    memcpy(stem, name, sl);
    stem[sl] = '\0';
    if (sfx == NULL) {
        src->dfd = openat(rootfd, name, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
        return src->dfd < 0 ? -1 : 0;
    }
    size_t n = 0;
    *pkg = read_beneath(rootfd, name, ZR_MAX_ARCHIVE, &n);
    size_t zl = 0;
    const uint8_t *z = *pkg ? zr_crx_payload((const uint8_t *)*pkg, n, &zl) : NULL;
    src->zip = z ? zr_open(z, zl) : NULL;
    if (src->zip == NULL) {
        free(*pkg);
        *pkg = NULL;
        fprintf(stderr, "freedom: extension '%s': not a readable package, skipped\n", name);
        return -1;
    }
    return 0;
}

static void src_close(wxs_src *src, char *pkg) {
    if (src->dfd >= 0) close(src->dfd);
    zr_free(src->zip);
    free(pkg);
}

/* A new engine from every extension's enabled rulesets and run-time rules (spec/dnr.md 1b),
 * read again from its package. NULL on OOM. verbose: name what cannot be read. */
static dnr_engine *net_build(const wxs_store *s, int verbose) {
    dnr_engine *e = dnr_new();
    if (e == NULL) return NULL;
    for (size_t i = 0; i < s->n; ++i) {
        const wxs_ext *x = &s->e[i];
        if (!x->m.dnr_perm || x->net_on == NULL) continue;
        for (size_t j = 0; j < x->m.dnr_paths.n; ++j) {
            if (!x->net_on[j]) continue;
            size_t n = 0;
            char *t = src_read(&x->src, x->m.dnr_paths.v[j], WXS_MAX_RULES_FILE, &n);
            long k = t ? dnr_add_rules(e, (int)i, t, n) : -1;
            if (k < 0 && verbose)
                fprintf(stderr, "freedom: extension '%s': ruleset %s unreadable, skipped\n", x->m.id, x->m.dnr_paths.v[j]);
            free(t);
        }
        if (x->net_rules != NULL && dnr_add_rules(e, (int)i, x->net_rules, x->net_rules_len) < 0 && verbose)
            fprintf(stderr, "freedom: extension '%s': run-time rules over a bound, skipped\n", x->m.id);
    }
    if (dnr_finish(e) != 0) { dnr_free(e); return NULL; }
    return e;
}

/* The files the engine's redirects name, read from each package and appended to its table.
 * Only this (the writer) appends; readers scan under the read lock. */
static void war_extend(wxs_store *s, const dnr_engine *e) {
    for (size_t i = 0; i < s->n; ++i) {
        wxs_ext *x = &s->e[i];
        if (x->war == NULL || x->war_body == NULL) continue;
        const char *paths[WXS_MAX_REDIRECTS];
        size_t np = dnr_redirect_paths(e, (int)i, paths, WXS_MAX_REDIRECTS);
        for (size_t k = 0; k < np && x->nwar < WXS_MAX_REDIRECTS; ++k) {
            size_t have = 0;
            while (have < x->nwar && strcmp(x->war[have], paths[k]) != 0) ++have;
            if (have < x->nwar) continue;
            size_t n = 0;
            char *b = src_read(&x->src, paths[k], WX_MAX_FILE_BYTES, &n);
            char *p = b ? strdup(paths[k]) : NULL;
            if (p == NULL) { free(b); continue; }
            pthread_rwlock_wrlock(&s->nlk);
            x->war[x->nwar] = p;
            x->war_body[x->nwar].data = b;
            x->war_body[x->nwar].len = n;
            x->nwar++;
            pthread_rwlock_unlock(&s->nlk);
        }
    }
}

/* Builds the engine for the store just loaded. */
static void net_start(wxs_store *s) {
    s->dnr = net_build(s, 1);
    if (s->dnr != NULL) war_extend(s, s->dnr);
}

static int load_one(wxs_store *s, int rootfd, const char *name, wxs_ext *x) {
    memset(x, 0, sizeof *x);
    x->src.dfd = -1;
    wxs_src src;
    char *pkg = NULL;
    char stem[256];
    if (src_open(rootfd, name, &src, &pkg, stem, sizeof stem) != 0) return -1;
    size_t ml = 0;
    char *mt = src_read(&src, "manifest.json", WX_MAX_MANIFEST, &ml);
    if (mt == NULL || wx_manifest_parse(mt, ml, stem, &x->m) != WX_OK) {
        free(mt);
        src_close(&src, pkg);
        fprintf(stderr, "freedom: extension '%s': unreadable manifest.json, skipped\n", name);
        return -1;
    }
    free(mt);
    for (size_t k = 0; k < s->n; ++k)
        if (strcmp(s->e[k].m.id, x->m.id) == 0) { src_close(&src, pkg); ext_free(x); return -1; }
    size_t msl = 0;
    char *msgs = messages_of(&src, &x->m, &msl);
    x->display_name = wx_i18n_expand(x->m.name, msgs, msl);
    if (msgs != NULL && x->m.json != NULL) {
        size_t cap = strlen(x->m.id) + x->m.json_len + msl + 64;
        x->meta = (char *)malloc(cap);
        if (x->meta != NULL) {
            int r = snprintf(x->meta, cap, "{\"id\":\"%s\",\"manifest\":%s,\"messages\":%s}", x->m.id, x->m.json, msgs);
            if (r < 0 || (size_t)r >= cap) { free(x->meta); x->meta = NULL; }
            else x->meta_len = (size_t)r;
        }
    }
    free(msgs);
    if (x->m.n_scripts > 0) x->entries = (wxs_entry *)calloc(x->m.n_scripts, sizeof *x->entries);
    if (x->meta == NULL || x->display_name == NULL || (x->m.n_scripts > 0 && x->entries == NULL)) {
        src_close(&src, pkg);
        ext_free(x);
        return -1;
    }
    for (size_t i = 0; i < x->m.n_scripts; ++i) {
        wx_cscript *c = &x->m.scripts[i];
        x->entries[i].css = read_list(&src, &c->css, 0);
        x->entries[i].js = read_list(&src, &c->js, 0);
        if ((c->css.n > 0 && x->entries[i].css == NULL) || (c->js.n > 0 && x->entries[i].js == NULL)) {
            fprintf(stderr, "freedom: extension '%s': content script %zu has an unreadable file, disabled\n", name, i);
            files_free(x->entries[i].css, c->css.n);
            files_free(x->entries[i].js, c->js.n);
            x->entries[i].css = x->entries[i].js = NULL;
        }
    }
    if (x->m.bg_page != NULL) {
        size_t n = 0;
        char *t = src_read(&src, x->m.bg_page, WX_MAX_FILE_BYTES, &n);
        if (t == NULL) {
            fprintf(stderr, "freedom: extension '%s': background page %s unreadable, no background\n", name, x->m.bg_page);
            free(x->m.bg_page);
            x->m.bg_page = NULL;
        }
        free(t);
    }
    x->bg = x->m.bg_module ? NULL : read_list(&src, &x->m.bg_scripts, 0);
    if (x->m.bg_module) {   /* modules load by URL from the package; check they are there */
        for (size_t i = 0; x->m.bg_module && i < x->m.bg_scripts.n; ++i) {
            size_t n = 0;
            char *t = src_read(&src, x->m.bg_scripts.v[i], WX_MAX_FILE_BYTES, &n);
            if (t == NULL) { fprintf(stderr, "freedom: extension '%s': background module %s unreadable, no background\n", name, x->m.bg_scripts.v[i]); x->m.bg_module = 0; }
            free(t);
        }
    } else if (x->m.bg_scripts.n > 0 && x->bg == NULL)
        fprintf(stderr, "freedom: extension '%s': a background script is unreadable, no background\n", name);
    x->war = (char **)calloc(WXS_MAX_REDIRECTS, sizeof *x->war);
    x->war_body = (wxs_file *)calloc(WXS_MAX_REDIRECTS, sizeof *x->war_body);
    if (x->m.dnr_paths.n > 0) {
        x->net_on = (unsigned char *)calloc(x->m.dnr_paths.n, 1);
        if (x->net_on != NULL) memcpy(x->net_on, x->m.dnr_on, x->m.dnr_paths.n);
    }
    x->src = src;
    x->pkg = pkg;
    return 0;
}

static int name_cmp(const void *a, const void *b) { return strcmp(*(char *const *)a, *(char *const *)b); }

static void load_into(wxs_store *s, const char *root) {
    int rfd = open(root, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    if (rfd < 0) return;
    DIR *dir = fdopendir(dup(rfd));
    if (dir == NULL) { close(rfd); return; }
    char *names[WX_MAX_EXTS] = { NULL };
    size_t nn = 0;
    for (struct dirent *de; (de = readdir(dir)) != NULL && nn < WX_MAX_EXTS;) {
        if (de->d_name[0] == '.' || wxs_is_disabled(de->d_name)) continue;
        if ((names[nn] = strdup(de->d_name)) != NULL) ++nn;
    }
    closedir(dir);
    qsort(names, nn, sizeof names[0], name_cmp);
    for (size_t i = 0; i < nn; ++i) {
        if (s->n >= WX_MAX_EXTS) { free(names[i]); continue; }
        wxs_ext x;
        if (load_one(s, rfd, names[i], &x) == 0) s->e[s->n++] = x;
        free(names[i]);
    }
    close(rfd);
}

int wxs_is_disabled(const char *name) {
    size_t n = (name != NULL) ? strlen(name) : 0, k = sizeof WXS_DISABLED_EXT - 1;
    return n > k && strcmp(name + n - k, WXS_DISABLED_EXT) == 0;
}

static wxs_store *store_new(void) {
    wxs_store *s = (wxs_store *)calloc(1, sizeof *s);
    if (s == NULL) return NULL;
    s->e = (wxs_ext *)calloc(WX_MAX_EXTS, sizeof *s->e);
    s->dyn = (wxs_dyn *)calloc(WX_MAX_EXTS, sizeof *s->dyn);
    if (s->e == NULL || s->dyn == NULL || pthread_mutex_init(&s->dmu, NULL) != 0) {
        free(s->e); free(s->dyn); free(s); return NULL;
    }
    if (pthread_rwlock_init(&s->nlk, NULL) != 0) {
        pthread_mutex_destroy(&s->dmu); free(s->e); free(s->dyn); free(s); return NULL;
    }
    return s;
}

wxs_store *wxs_load_root(const char *root) {
    if (root == NULL) return NULL;
    wxs_store *s = store_new();
    if (s != NULL) load_into(s, root);
    if (s != NULL) net_start(s);
    return s;
}

wxs_store *wxs_load_dirs(const hcf_dirs *dirs) {
    if (dirs == NULL) return NULL;
    wxs_store *s = store_new();
    if (s == NULL) return NULL;
    for (size_t i = 0; i < dirs->n && i < HCF_MAX_DIRS; ++i) {
        char root[HCF_PATH_MAX + 16];
        int r = snprintf(root, sizeof root, "%s/extensions", dirs->path[i]);
        if (r > 0 && (size_t)r < sizeof root) load_into(s, root);
    }
    net_start(s);
    return s;
}

size_t wxs_count(const wxs_store *s) { return s ? s->n : 0; }
const char *wxs_id(const wxs_store *s, size_t i) { return (s && i < s->n) ? s->e[i].m.id : NULL; }
const char *wxs_name(const wxs_store *s, size_t i) { return (s && i < s->n) ? s->e[i].display_name : NULL; }

/* The scripts of one layer (manifest or registered) that apply to url, into b. b NULL: only
 * reports (1) whether any of them applies (css_only: and carries CSS). Returns -1 on OOM. */
static int add_layer(wx_buf *b, uint16_t ext, const wx_manifest *m, const wxs_entry *entries,
                     const wxs_file *api, const char *url, int is_frame, int *any, int css_only) {
    int told = 0;
    for (size_t k = 0; entries != NULL && k < m->n_scripts; ++k) {
        const wx_cscript *c = &m->scripts[k];
        const wxs_entry *en = &entries[k];
        if ((c->css.n > 0 && en->css == NULL) || (c->js.n > 0 && en->js == NULL)) continue;
        if (!wx_cscript_applies(c, url, is_frame)) continue;
        if (b == NULL) { if (!css_only || c->css.n > 0) return 1; continue; }
        for (size_t f = 0; f < c->css.n; ++f, *any = 1)
            if (wx_buf_add(b, WX_ITEM_CSS, WX_RUN_START, ext, en->css[f].data, en->css[f].len) != 0) return -1;
        wx_item_kind kind = c->world == WX_WORLD_MAIN ? WX_ITEM_JS_MAIN : c->world == WX_WORLD_USER ? WX_ITEM_USER_JS : WX_ITEM_JS;
        if (kind == WX_ITEM_USER_JS && c->js.n > 0) {
            if (!told && api != NULL && api->data != NULL
                && wx_buf_add(b, WX_ITEM_JS, WX_RUN_START, ext, api->data, api->len) != 0) return -1;
            told = 1;
            const char *md = c->metadata != NULL ? c->metadata : "null";
            if (wx_buf_add(b, WX_ITEM_USER, c->run_at, ext, md, strlen(md)) != 0) return -1;
        }
        for (size_t f = 0; f < c->js.n; ++f, *any = 1)
            if (wx_buf_add(b, kind, c->run_at, ext, en->js[f].data, en->js[f].len) != 0) return -1;
    }
    return 0;
}

uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len) {
    if (len) *len = 0;
    if (s == NULL || url == NULL || s->n == 0) return NULL;
    wx_buf b;
    int injects = 0;
    wx_buf_init(&b);
    pthread_mutex_lock((pthread_mutex_t *)&s->dmu);
    for (size_t i = 0; i < s->n; ++i) {
        const wxs_ext *x = &s->e[i];
        const wxs_dyn *d = &s->dyn[i];
        uint32_t c0;
        size_t mark = wx_buf_mark(&b, &c0);
        uint16_t ext = (uint16_t)i;
        int any = 0, ok = wx_buf_add(&b, WX_ITEM_META, WX_RUN_IDLE, ext, x->meta, x->meta_len) == 0;
        ok = ok && add_layer(&b, ext, &x->m, x->entries, NULL, url, is_frame, &any, 0) == 0;
        ok = ok && (!d->on || add_layer(&b, ext, &d->m, d->entries, &d->api, url, is_frame, &any, 0) == 0);
        if (!ok || !any) wx_buf_rollback(&b, mark, c0);
        injects |= x->m.injects;
    }
    pthread_mutex_unlock((pthread_mutex_t *)&s->dmu);
    uint8_t *out = wx_buf_take(&b, len);
    return out != NULL || !injects ? out : wx_empty_bundle(len);
}

int wxs_styles(const wxs_store *s, const char *url, int is_frame) {
    if (s == NULL || url == NULL) return 0;
    int yes = 0;
    pthread_mutex_lock((pthread_mutex_t *)&s->dmu);
    for (size_t i = 0; i < s->n && !yes; ++i)
        yes = add_layer(NULL, 0, &s->e[i].m, s->e[i].entries, NULL, url, is_frame, NULL, 1) == 1
              || (s->dyn[i].on && add_layer(NULL, 0, &s->dyn[i].m, s->dyn[i].entries, NULL, url, is_frame, NULL, 1) == 1);
    pthread_mutex_unlock((pthread_mutex_t *)&s->dmu);
    return yes;
}

int wxs_ext_applies(const wxs_store *s, size_t ext, const char *url, int is_frame) {
    if (s == NULL || url == NULL || ext >= s->n || ext > 0xffff) return 0;
    char id[WXS_ID_CAP], path[300];
    if (wx_ext_url(url, id, sizeof id, path, sizeof path) == 0)   /* its own page speaks for it */
        return !is_frame && s->e[ext].m.id != NULL && strcmp(id, s->e[ext].m.id) == 0;
    pthread_mutex_lock((pthread_mutex_t *)&s->dmu);
    int yes = add_layer(NULL, 0, &s->e[ext].m, s->e[ext].entries, NULL, url, is_frame, NULL, 0) == 1
              || (s->dyn[ext].on && add_layer(NULL, 0, &s->dyn[ext].m, s->dyn[ext].entries, NULL, url, is_frame, NULL, 0) == 1);
    pthread_mutex_unlock((pthread_mutex_t *)&s->dmu);
    return yes;
}

const char *wxs_manifest_json(const wxs_store *s, size_t ext, size_t *len) {
    if (len) *len = 0;
    if (s == NULL || ext >= s->n || s->e[ext].m.json == NULL) return NULL;
    if (len) *len = s->e[ext].m.json_len;
    return s->e[ext].m.json;
}

const char *wxs_meta(const wxs_store *s, size_t ext, size_t *len) {
    if (len) *len = 0;
    if (s == NULL || ext >= s->n || s->e[ext].meta == NULL) return NULL;
    if (len) *len = s->e[ext].meta_len;
    return s->e[ext].meta;
}

int wxs_set_dynamic(wxs_store *s, size_t ext, const char *scripts, size_t len) {
    if (s == NULL || ext >= s->n || scripts == NULL) return -1;
    const wxs_ext *x = &s->e[ext];
    wxs_dyn d;
    memset(&d, 0, sizeof d);
    if (wx_cscripts_parse(scripts, len, &d.m) != WX_OK) return -1;
    d.on = 1;
    if (d.m.n_scripts > 0 && (d.entries = (wxs_entry *)calloc(d.m.n_scripts, sizeof *d.entries)) == NULL) {
        dyn_free(&d);
        return -1;
    }
    for (size_t i = 0; i < d.m.n_scripts; ++i) {   /* unreadable files: that script is off */
        const wx_cscript *c = &d.m.scripts[i];
        d.entries[i].css = read_list(&x->src, &c->css, c->css_code);
        d.entries[i].js = read_list(&x->src, &c->js, c->js_code);
    }
    int user = 0;
    for (size_t i = 0; i < d.m.n_scripts; ++i) user |= d.m.scripts[i].world == WX_WORLD_USER;
    if (user && x->m.user_api != NULL) d.api.data = src_read(&x->src, x->m.user_api, WX_MAX_FILE_BYTES, &d.api.len);
    pthread_mutex_lock(&s->dmu);
    wxs_dyn old = s->dyn[ext];
    s->dyn[ext] = d;
    pthread_mutex_unlock(&s->dmu);
    dyn_free(&old);
    return 0;
}

static dnr_type dnr_type_of(int dest) {
    switch (dest) {
    case RQM_DOCUMENT: return DNR_T_MAIN_FRAME;
    case RQM_IFRAME:   return DNR_T_SUB_FRAME;
    case RQM_STYLE:    return DNR_T_STYLESHEET;
    case RQM_SCRIPT: case RQM_MODULE: case RQM_WORKER: return DNR_T_SCRIPT;
    case RQM_IMAGE:    return DNR_T_IMAGE;
    case RQM_FONT:     return DNR_T_FONT;
    case RQM_MEDIA:    return DNR_T_MEDIA;
    case RQM_FETCH: case RQM_XHR: return DNR_T_XHR;
    case RQM_BEACON:   return DNR_T_PING;
    case RQM_WEBSOCKET: return DNR_T_WEBSOCKET;
    default:           return DNR_T_OTHER;
    }
}

typedef struct ext_perm { const wxs_store *s; const char *url, *initiator; } ext_perm;

/* modifyHeaders and a redirect elsewhere need host access to the request and to who asks for it, as in Chrome. */
static int ext_may(void *ctx, int ext) {
    const ext_perm *p = (const ext_perm *)ctx;
    return wxs_host_allowed(p->s, (size_t)ext, p->url)
        && (p->initiator == NULL || p->initiator[0] == '\0' || wxs_host_allowed(p->s, (size_t)ext, p->initiator));
}

dnr_result wxs_net_route(const wxs_store *s, const char *url, const char *initiator, int dest, const char *method,
                         char *to, size_t to_cap) {
    ext_perm p = { s, url, initiator };
    dnr_request q = { .url = url, .initiator = initiator, .type = dnr_type_of(dest), .method = method,
                      .to = to, .to_cap = to_cap, .may_send = ext_may, .may_ctx = &p };
    if (s == NULL) return dnr_decide(NULL, &q);
    pthread_rwlock_t *l = (pthread_rwlock_t *)&s->nlk;
    pthread_rwlock_rdlock(l);
    dnr_result r = dnr_decide(s->dnr, &q);
    pthread_rwlock_unlock(l);
    return r;
}

dnr_result wxs_net_decide(const wxs_store *s, const char *url, const char *initiator, int dest, const char *method) {
    return wxs_net_route(s, url, initiator, dest, method, NULL, 0);
}

static size_t header_block(const wxs_hdr_ask *a, const char *url, const char *method, int response, char *out, size_t cap) {
    if (cap > 0) out[0] = '\0';
    if (a == NULL || a->s == NULL || url == NULL) return 0;
    dnr_request q = { .url = url, .initiator = a->initiator, .type = dnr_type_of(a->dest), .method = method };
    ext_perm perm = { a->s, url, a->initiator };
    pthread_rwlock_t *l = (pthread_rwlock_t *)&a->s->nlk;
    pthread_rwlock_rdlock(l);
    size_t n = dnr_header_ops(a->s->dnr, &q, response, ext_may, &perm, out, cap);
    pthread_rwlock_unlock(l);
    return n;
}

size_t wxs_request_headers(void *ctx, const char *url, const char *method, const char *lines, char *out, size_t cap) {
    (void)lines;
    return header_block((const wxs_hdr_ask *)ctx, url, method, HO_REQUEST, out, cap);
}

char *wxs_response_headers(const wxs_hdr_ask *a, const char *url, const char *method, const char *lines) {
    char *b = (char *)malloc(HO_BLOCK_MAX);
    char *r = (b != NULL && header_block(a, url, method, HO_RESPONSE, b, HO_BLOCK_MAX) > 0) ? ho_apply(lines, b) : NULL;
    free(b);
    return r;
}

const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len) {
    if (len) *len = 0;
    if (s == NULL || path == NULL || ext < 0 || (size_t)ext >= s->n) return NULL;
    const wxs_ext *x = &s->e[ext];
    pthread_rwlock_t *l = (pthread_rwlock_t *)&s->nlk;
    const char *body = NULL;
    pthread_rwlock_rdlock(l);
    for (size_t i = 0; i < x->nwar && body == NULL; ++i)
        if (strcmp(x->war[i], path) == 0) { if (len) *len = x->war_body[i].len; body = x->war_body[i].data; }
    pthread_rwlock_unlock(l);
    return body;   /* never freed before the store: stays valid after the lock */
}

const char *wxs_mime_of(const char *path) {
    static const char *const map[][2] = {
        { ".js", "text/javascript" }, { ".mjs", "text/javascript" }, { ".css", "text/css" },
        { ".html", "text/html" }, { ".json", "application/json" }, { ".txt", "text/plain" },
        { ".png", "image/png" }, { ".gif", "image/gif" }, { ".jpg", "image/jpeg" },
        { ".svg", "image/svg+xml" }, { ".webp", "image/webp" }, { ".mp4", "video/mp4" },
        { ".mp3", "audio/mpeg" }, { ".wav", "audio/wav" }, { ".xml", "application/xml" },
    };
    size_t n = path ? strlen(path) : 0;
    for (size_t i = 0; i < sizeof map / sizeof map[0]; ++i) {
        size_t l = strlen(map[i][0]);
        if (n > l && strcmp(path + n - l, map[i][0]) == 0) return map[i][1];
    }
    return "application/octet-stream";
}

size_t wxs_net_rule_count(const wxs_store *s) {
    if (s == NULL) return 0;
    pthread_rwlock_t *l = (pthread_rwlock_t *)&s->nlk;
    pthread_rwlock_rdlock(l);
    size_t n = dnr_rule_count(s->dnr);
    pthread_rwlock_unlock(l);
    return n;
}

int wxs_set_net(wxs_store *s, size_t ext, const char *enabled_ids, size_t ids_len,
                const char *rules, size_t rules_len) {
    if (s == NULL || ext >= s->n || enabled_ids == NULL || rules == NULL) return -1;
    wxs_ext *x = &s->e[ext];
    jsl_doc *d = jsl_parse(enabled_ids, ids_len, 0);
    jsl_doc *r = jsl_parse(rules, rules_len, JSL_LARGE);
    int ok = d != NULL && r != NULL && jsl_type_of(d, jsl_root(d)) == JSL_ARRAY && jsl_type_of(r, jsl_root(r)) == JSL_ARRAY;
    jsl_free(r);
    size_t nd = x->m.dnr_paths.n;
    unsigned char *on = ok ? (unsigned char *)calloc(nd ? nd : 1, 1) : NULL;
    size_t count = 0;
    for (int c = on ? jsl_first(d, jsl_root(d)) : -1; c >= 0 && ok; c = jsl_next(d, c)) {
        const char *id = jsl_str(d, c, NULL);
        size_t j = 0;
        while (id != NULL && j < nd && strcmp(x->m.dnr_ids.v[j], id) != 0) ++j;
        if (id == NULL || j == nd) ok = 0;
        else if (!on[j]) { on[j] = 1; if (++count > WX_MAX_RULESETS) ok = 0; }
    }
    jsl_free(d);
    char *nr = ok && on != NULL && rules_len != (size_t)-1 ? (char *)malloc(rules_len + 1) : NULL;
    if (nr == NULL) { free(on); return -1; }
    memcpy(nr, rules, rules_len);
    nr[rules_len] = '\0';
    unsigned char *old_on = x->net_on;
    char *old_rules = x->net_rules;
    size_t old_len = x->net_rules_len;
    x->net_on = on;
    x->net_rules = nr;
    x->net_rules_len = rules_len;
    dnr_engine *e = net_build(s, 0);
    if (e == NULL) {
        x->net_on = old_on; x->net_rules = old_rules; x->net_rules_len = old_len;
        free(on); free(nr);
        return -1;
    }
    free(old_on);
    free(old_rules);
    war_extend(s, e);   /* bodies first: a redirect never names a file not yet there */
    pthread_rwlock_wrlock(&s->nlk);
    dnr_engine *old = s->dnr;
    s->dnr = e;
    pthread_rwlock_unlock(&s->nlk);
    dnr_free(old);
    return 0;
}

void wxs_free(wxs_store *s) {
    if (s == NULL) return;
    for (size_t i = 0; i < s->n; ++i) { ext_free(&s->e[i]); dyn_free(&s->dyn[i]); }
    free(s->e);
    free(s->dyn);
    pthread_mutex_destroy(&s->dmu);
    pthread_rwlock_destroy(&s->nlk);
    dnr_free(s->dnr);
    free(s);
}


const char *wxs_ext_id(const wxs_store *s, size_t ext) {
    return (s != NULL && ext < s->n) ? s->e[ext].m.id : NULL;
}

char *wxs_read(const wxs_store *s, size_t ext, const char *path, size_t *len) {
    if (len != NULL) *len = 0;
    if (s == NULL || ext >= s->n || path == NULL || len == NULL) return NULL;
    while (*path == '/') ++path;
    const wxs_ext *x = &s->e[ext];
    if (x->src.dfd < 0 && x->src.zip == NULL) return NULL;
    return src_read(&x->src, path, WXS_MAX_ASSET, len);
}

uint8_t *wxs_bg_bundle(const wxs_store *s, size_t ext, size_t *len) {
    if (len) *len = 0;
    if (s == NULL || ext >= s->n || ext > 0xffff) return NULL;
    const wxs_ext *x = &s->e[ext];
    if (x->m.bg_page == NULL && (x->m.bg_scripts.n == 0 || (x->bg == NULL && !x->m.bg_module))) return NULL;
    /* An extension page's realm is the extension's own: browser and chrome are globals there. */
    static const char globals[] = "window.browser=browser;window.chrome=chrome;";
    wx_buf b;
    wx_buf_init(&b);
    int ok = wx_buf_add(&b, WX_ITEM_META, WX_RUN_IDLE, (uint16_t)ext, x->meta, x->meta_len) == 0
             && wx_buf_add(&b, WX_ITEM_JS, WX_RUN_BG, (uint16_t)ext, globals, sizeof globals - 1) == 0;
    for (size_t i = 0; ok && x->bg != NULL && i < x->m.bg_scripts.n; ++i)
        ok = wx_buf_add(&b, WX_ITEM_JS, WX_RUN_BG, (uint16_t)ext, x->bg[i].data, x->bg[i].len) == 0;
    if (!ok) { wx_buf_free(&b); return NULL; }
    return wx_buf_take(&b, len);
}

size_t wxs_ext_index(const wxs_store *s, const char *id) {
    if (s == NULL || id == NULL) return (size_t)-1;
    for (size_t i = 0; i < s->n; ++i)
        if (s->e[i].m.id != NULL && strcmp(s->e[i].m.id, id) == 0) return i;
    return (size_t)-1;
}

int wxs_has_action(const wxs_store *s, size_t ext) {
    return s != NULL && ext < s->n && s->e[ext].m.action;
}

const char *wxs_popup(const wxs_store *s, size_t ext) {
    return (s != NULL && ext < s->n) ? s->e[ext].m.popup : NULL;
}

const char *wxs_options(const wxs_store *s, size_t ext) {
    return (s != NULL && ext < s->n) ? s->e[ext].m.options : NULL;
}

uint8_t *wxs_page_bundle(const wxs_store *s, size_t ext, int popup, size_t *len) {
    if (len) *len = 0;
    if (s == NULL || ext >= s->n || ext > 0xffff) return NULL;
    const wxs_ext *x = &s->e[ext];
    static const char globals[] = "window.browser=browser;window.chrome=chrome;";
    static const char as_popup[] =   /* a page asks "am I the popup?" to choose its size */
        "browser.extension.getViews=function(q){var t=q&&q.type;return !t||t==='popup'?[window]:[];};";
    wx_buf b;
    wx_buf_init(&b);
    if (wx_buf_add(&b, WX_ITEM_META, WX_RUN_IDLE, (uint16_t)ext, x->meta, x->meta_len) != 0
        || (popup && wx_buf_add(&b, WX_ITEM_JS, WX_RUN_PAGE, (uint16_t)ext, as_popup, sizeof as_popup - 1) != 0)
        || wx_buf_add(&b, WX_ITEM_JS, WX_RUN_PAGE, (uint16_t)ext, globals, sizeof globals - 1) != 0) {
        wx_buf_free(&b);
        return NULL;
    }
    return wx_buf_take(&b, len);
}

char *wxs_page_read(const wxs_store *s, const char *page_url, const char *url, size_t *len, const char **mime) {
    char pid[WXS_ID_CAP], rid[WXS_ID_CAP], pp[300], rp[300], abs[2048];
    if (len) *len = 0;
    if (mime) *mime = NULL;
    if (s == NULL || len == NULL || mime == NULL || page_url == NULL || url == NULL) return NULL;
    if (url_is_extension(page_url) && !url_has_scheme(url)) {   /* "p.js", "/a/b.css", "../x" */
        if (url_resolve_extension(page_url, url, abs, sizeof abs) != URL_OK) return NULL;
        url = abs;
    }
    if (wx_ext_url(page_url, pid, sizeof pid, pp, sizeof pp) != 0
        || wx_ext_url(url, rid, sizeof rid, rp, sizeof rp) != 0 || strcmp(pid, rid) != 0) return NULL;
    size_t ext = wxs_ext_index(s, rid);
    if (ext == (size_t)-1) return NULL;
    char *b = wxs_read(s, ext, rp, len);
    if (b != NULL) *mime = wxs_mime_of(rp);
    return b;
}

const char *wxs_bg_path(const wxs_store *s, size_t ext) {
    if (s == NULL || ext >= s->n) return NULL;
    return s->e[ext].m.bg_page != NULL ? s->e[ext].m.bg_page : "_generated_background_page.html";
}

char *wxs_bg_doc(const wxs_store *s, size_t ext, size_t *len) {
    if (len) *len = 0;
    if (s == NULL || ext >= s->n || len == NULL) return NULL;
    const wxs_ext *x = &s->e[ext];
    if (x->m.bg_page != NULL) return wxs_read(s, ext, x->m.bg_page, len);
    static const char head[] = "<!doctype html><meta charset=utf-8><title>background</title>";
    size_t cap = sizeof head + 1;
    for (size_t i = 0; x->m.bg_module && i < x->m.bg_scripts.n; ++i)
        cap += strlen(x->m.id) + 3 * strlen(x->m.bg_scripts.v[i]) + 80;
    char *d = (char *)malloc(cap);
    if (d == NULL) return NULL;
    size_t n = sizeof head - 1;
    memcpy(d, head, n);
    for (size_t i = 0; x->m.bg_module && i < x->m.bg_scripts.n; ++i) {
        int r = snprintf(d + n, cap - n, "<script type=module src=\"moz-extension://%s/", x->m.id);
        if (r < 0 || (size_t)r >= cap - n) { free(d); return NULL; }
        n += (size_t)r;
        for (const char *p = x->m.bg_scripts.v[i]; *p != '\0'; ++p) {   /* percent-encode outside a safe set */
            unsigned char c = (unsigned char)*p;
            int safe = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || strchr("/._-~", c) != NULL;
            if (cap - n < 4) { free(d); return NULL; }
            if (safe) d[n++] = (char)c;
            else { snprintf(d + n, 4, "%%%02X", c); n += 3; }
        }
        static const char tail[] = "\"></script>";
        if (cap - n < sizeof tail) { free(d); return NULL; }
        memcpy(d + n, tail, sizeof tail - 1);
        n += sizeof tail - 1;
    }
    d[n] = '\0';
    *len = n;
    return d;
}

int wxs_apply_api(wxs_store *s, const xa_state *api, size_t ext, const xa_result *res) {
    if (s == NULL || api == NULL || res == NULL || ext > 0xffff) return -1;
    int rc = 0;
    if (res->scripts_changed) {
        size_t ml = 0;
        char *m = xa_scripts_manifest(api, (uint16_t)ext, &ml);
        if (m == NULL || wxs_set_dynamic(s, ext, m, ml) != 0) rc = -1;
        free(m);
    }
    if (res->rulesets_changed) {
        char *ids = NULL, *rules = NULL;
        size_t il = 0, rl = 0;
        if (xa_net_state(api, (uint16_t)ext, &ids, &il, &rules, &rl) != 0
            || wxs_set_net(s, ext, ids, il, rules, rl) != 0) rc = -1;
        free(ids);
        free(rules);
    }
    return rc;
}

int wxs_host_allowed(const wxs_store *s, size_t ext, const char *url) {
    size_t n = 0;
    const char *mj = wxs_manifest_json(s, ext, &n);
    jsl_doc *d = (mj != NULL && url != NULL) ? jsl_parse(mj, n, 0) : NULL;
    if (d == NULL) return 0;
    int r = jsl_root(d), ok = 0;
    int lists[2] = { jsl_get(d, r, "permissions"), jsl_get(d, r, "host_permissions") };
    for (int k = 0; k < 2 && !ok; ++k) {
        if (jsl_type_of(d, lists[k]) != JSL_ARRAY) continue;
        for (int c = jsl_first(d, lists[k]); c >= 0 && !ok; c = jsl_next(d, c)) {
            const char *p = jsl_str(d, c, NULL);
            ok = p != NULL && wx_match_pattern(p, url);
        }
    }
    jsl_free(d);
    return ok;
}
