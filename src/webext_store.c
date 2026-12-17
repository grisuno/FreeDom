#define _GNU_SOURCE
#include "webext_store.h"

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "json_lite.h"
#include "req_meta.h"
#include "webext.h"
#include "zip_read.h"

typedef struct wxs_file {
    char  *data;
    size_t len;
} wxs_file;

typedef struct wxs_entry {
    wxs_file *css, *js;    /* parallel to the manifest entry's css/js lists */
} wxs_entry;

typedef struct wxs_ext {
    wx_manifest m;
    char       *display_name;
    char       *meta;
    size_t      meta_len;
    wxs_entry  *entries;   /* parallel to m.scripts */
    char      **war;       /* DNR redirect targets, preloaded (spec/dnr.md) */
    wxs_file   *war_body;
    size_t      nwar;
    wxs_file   *bg;        /* parallel to m.bg_scripts; NULL: no background */
} wxs_ext;

#define WXS_MAX_RULES_FILE ((size_t)(16u * 1024u * 1024u))
#define WXS_MAX_REDIRECTS  256u

struct wxs_store {
    wxs_ext    *e;
    size_t      n;
    dnr_engine *dnr;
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

/* Where an extension's files come from: its directory, or the ZIP of a .xpi/.crx/.zip
 * package (spec/webext.md section 8). Every read goes through src_read. */
typedef struct wxs_src {
    int         dfd;   /* -1 for a package */
    zr_archive *zip;
} wxs_src;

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

static void ext_free(wxs_ext *x) {
    for (size_t i = 0; x->entries != NULL && i < x->m.n_scripts; ++i) {
        files_free(x->entries[i].css, x->m.scripts[i].css.n);
        files_free(x->entries[i].js, x->m.scripts[i].js.n);
    }
    free(x->entries);
    for (size_t i = 0; i < x->nwar; ++i) { free(x->war[i]); free(x->war_body[i].data); }
    free(x->war);
    free(x->war_body);
    files_free(x->bg, x->m.bg_scripts.n);
    wx_manifest_free(&x->m);
    free(x->display_name);
    free(x->meta);
    memset(x, 0, sizeof *x);
}

static wxs_file *read_list(const wxs_src *src, const wx_list *l) {
    if (l->n == 0) return NULL;
    wxs_file *f = (wxs_file *)calloc(l->n, sizeof *f);
    if (f == NULL) return NULL;
    for (size_t i = 0; i < l->n; ++i)
        if ((f[i].data = src_read(src, l->v[i], WX_MAX_FILE_BYTES, &f[i].len)) == NULL) {
            files_free(f, l->n);
            return NULL;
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

/* The extension's enabled rulesets into the store's engine as extension ext, and the files
 * its redirects name. Runs last in load_one: nothing after it can fail. */
static void load_dnr(wxs_store *s, const wxs_src *src, const char *name, int ext, wxs_ext *x) {
    if (x->m.dnr_paths.n == 0 || s->dnr == NULL) return;
    size_t kept = 0;
    for (size_t i = 0; i < x->m.dnr_paths.n; ++i) {
        size_t n = 0;
        char *t = src_read(src, x->m.dnr_paths.v[i], WXS_MAX_RULES_FILE, &n);
        long k = t ? dnr_add_rules(s->dnr, ext, t, n) : -1;
        if (k < 0) fprintf(stderr, "freedom: extension '%s': ruleset %s unreadable, skipped\n", name, x->m.dnr_paths.v[i]);
        else kept += (size_t)k;
        free(t);
    }
    const char *paths[WXS_MAX_REDIRECTS];
    size_t np = dnr_redirect_paths(s->dnr, ext, paths, WXS_MAX_REDIRECTS);
    x->war = (char **)calloc(np ? np : 1, sizeof *x->war);
    x->war_body = (wxs_file *)calloc(np ? np : 1, sizeof *x->war_body);
    for (size_t i = 0; x->war != NULL && x->war_body != NULL && i < np; ++i) {
        size_t n = 0;
        char *b = src_read(src, paths[i], WX_MAX_FILE_BYTES, &n);
        char *p = b ? strdup(paths[i]) : NULL;
        if (p == NULL) { free(b); continue; }
        x->war[x->nwar] = p;
        x->war_body[x->nwar].data = b;
        x->war_body[x->nwar].len = n;
        x->nwar++;
    }
    fprintf(stderr, "freedom: extension '%s': %zu network rules\n", name, kept);
}

static int load_one(wxs_store *s, int rootfd, const char *name, wxs_ext *x) {
    memset(x, 0, sizeof *x);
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
        x->entries[i].css = read_list(&src, &c->css);
        x->entries[i].js = read_list(&src, &c->js);
        if ((c->css.n > 0 && x->entries[i].css == NULL) || (c->js.n > 0 && x->entries[i].js == NULL)) {
            fprintf(stderr, "freedom: extension '%s': content script %zu has an unreadable file, disabled\n", name, i);
            files_free(x->entries[i].css, c->css.n);
            files_free(x->entries[i].js, c->js.n);
            x->entries[i].css = x->entries[i].js = NULL;
        }
    }
    x->bg = read_list(&src, &x->m.bg_scripts);
    if (x->m.bg_scripts.n > 0 && x->bg == NULL)
        fprintf(stderr, "freedom: extension '%s': a background script is unreadable, no background\n", name);
    load_dnr(s, &src, name, (int)s->n, x);
    src_close(&src, pkg);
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
        if (de->d_name[0] == '.') continue;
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

static wxs_store *store_new(void) {
    wxs_store *s = (wxs_store *)calloc(1, sizeof *s);
    if (s == NULL) return NULL;
    s->e = (wxs_ext *)calloc(WX_MAX_EXTS, sizeof *s->e);
    s->dnr = dnr_new();
    if (s->e == NULL || s->dnr == NULL) { free(s->e); dnr_free(s->dnr); free(s); return NULL; }
    return s;
}

wxs_store *wxs_load_root(const char *root) {
    if (root == NULL) return NULL;
    wxs_store *s = store_new();
    if (s != NULL) load_into(s, root);
    if (s != NULL) (void)dnr_finish(s->dnr);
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
    (void)dnr_finish(s->dnr);
    return s;
}

size_t wxs_count(const wxs_store *s) { return s ? s->n : 0; }
const char *wxs_id(const wxs_store *s, size_t i) { return (s && i < s->n) ? s->e[i].m.id : NULL; }
const char *wxs_name(const wxs_store *s, size_t i) { return (s && i < s->n) ? s->e[i].display_name : NULL; }

uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len) {
    if (len) *len = 0;
    if (s == NULL || url == NULL || s->n == 0) return NULL;
    wx_buf b;
    wx_buf_init(&b);
    for (size_t i = 0; i < s->n; ++i) {
        const wxs_ext *x = &s->e[i];
        uint32_t c0;
        size_t mark = wx_buf_mark(&b, &c0);
        uint16_t ext = (uint16_t)i;
        int any = 0, ok = wx_buf_add(&b, WX_ITEM_META, WX_RUN_IDLE, ext, x->meta, x->meta_len) == 0;
        for (size_t k = 0; ok && k < x->m.n_scripts; ++k) {
            const wx_cscript *c = &x->m.scripts[k];
            const wxs_entry *en = &x->entries[k];
            if ((c->css.n > 0 && en->css == NULL) || (c->js.n > 0 && en->js == NULL)) continue;
            if (!wx_cscript_applies(c, url, is_frame)) continue;
            for (size_t f = 0; ok && f < c->css.n; ++f, any = 1)
                ok = wx_buf_add(&b, WX_ITEM_CSS, WX_RUN_START, ext, en->css[f].data, en->css[f].len) == 0;
            for (size_t f = 0; ok && f < c->js.n; ++f, any = 1)
                ok = wx_buf_add(&b, WX_ITEM_JS, c->run_at, ext, en->js[f].data, en->js[f].len) == 0;
        }
        if (!ok || !any) wx_buf_rollback(&b, mark, c0);
    }
    return wx_buf_take(&b, len);
}

int wxs_styles(const wxs_store *s, const char *url, int is_frame) {
    if (s == NULL || url == NULL) return 0;
    for (size_t i = 0; i < s->n; ++i)
        for (size_t k = 0; k < s->e[i].m.n_scripts; ++k) {
            const wx_cscript *c = &s->e[i].m.scripts[k];
            if (c->css.n > 0 && s->e[i].entries[k].css != NULL && wx_cscript_applies(c, url, is_frame)) return 1;
        }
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

dnr_result wxs_net_decide(const wxs_store *s, const char *url, const char *initiator, int dest, const char *method) {
    dnr_request q = { url, initiator, dnr_type_of(dest), method };
    return dnr_decide(s ? s->dnr : NULL, &q);
}

const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len) {
    if (len) *len = 0;
    if (s == NULL || path == NULL || ext < 0 || (size_t)ext >= s->n) return NULL;
    const wxs_ext *x = &s->e[ext];
    for (size_t i = 0; i < x->nwar; ++i)
        if (strcmp(x->war[i], path) == 0) { if (len) *len = x->war_body[i].len; return x->war_body[i].data; }
    return NULL;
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

size_t wxs_net_rule_count(const wxs_store *s) { return s ? dnr_rule_count(s->dnr) : 0; }

void wxs_free(wxs_store *s) {
    if (s == NULL) return;
    for (size_t i = 0; i < s->n; ++i) ext_free(&s->e[i]);
    free(s->e);
    dnr_free(s->dnr);
    free(s);
}


const char *wxs_ext_id(const wxs_store *s, size_t ext) {
    return (s != NULL && ext < s->n) ? s->e[ext].m.id : NULL;
}

uint8_t *wxs_bg_bundle(const wxs_store *s, size_t ext, size_t *len) {
    if (len) *len = 0;
    if (s == NULL || ext >= s->n || ext > 0xffff) return NULL;
    const wxs_ext *x = &s->e[ext];
    if (x->bg == NULL || x->m.bg_scripts.n == 0) return NULL;
    wx_buf b;
    wx_buf_init(&b);
    int ok = wx_buf_add(&b, WX_ITEM_META, WX_RUN_IDLE, (uint16_t)ext, x->meta, x->meta_len) == 0;
    for (size_t i = 0; ok && i < x->m.bg_scripts.n; ++i)
        ok = wx_buf_add(&b, WX_ITEM_JS, WX_RUN_BG, (uint16_t)ext, x->bg[i].data, x->bg[i].len) == 0;
    if (!ok) { wx_buf_free(&b); return NULL; }
    return wx_buf_take(&b, len);
}
