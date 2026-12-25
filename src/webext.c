#include "webext.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "json_lite.h"

#define WX_MAX_PATTERN_LEN 2048u
#define WX_MAX_PATH_LEN    255u
#define WX_ID_MAX          128u
#define WX_HDR             8u
#define WX_ITEM_HDR        8u

/* --- small helpers --- */

static char *dup_n(const char *s, size_t n) {
    if (n == (size_t)-1) return NULL;
    char *d = (char *)malloc(n + 1);
    if (d == NULL) return NULL;
    memcpy(d, s, n);
    d[n] = '\0';
    return d;
}

static char lower(char c) { return (c >= 'A' && c <= 'Z') ? (char)(c - 'A' + 'a') : c; }

static int eq_ci(const char *a, size_t al, const char *b, size_t bl) {
    if (al != bl) return 0;
    for (size_t i = 0; i < al; ++i) if (lower(a[i]) != lower(b[i])) return 0;
    return 1;
}

static void list_free(wx_list *l) {
    for (size_t i = 0; i < l->n; ++i) free(l->v[i]);
    free(l->v);
    l->v = NULL;
    l->n = 0;
}

/* '*' matches any run; '?' one byte when qmark. Greedy with one backtrack point: O(n*m). */
static int star_match(const char *p, size_t pl, const char *s, size_t sl, int qmark) {
    size_t i = 0, j = 0, star = (size_t)-1, mark = 0;
    while (j < sl) {
        if (i < pl && p[i] == '*') { star = i++; mark = j; }
        else if (i < pl && (p[i] == s[j] || (qmark && p[i] == '?'))) { ++i; ++j; }
        else if (star != (size_t)-1) { i = star + 1; j = ++mark; }
        else return 0;
    }
    while (i < pl && p[i] == '*') ++i;
    return i == pl;
}

/* --- paths --- */

int wx_locale_ok(const char *s) {
    size_t n = 0;
    for (; s != NULL && s[n] != '\0'; ++n) {
        unsigned char c = (unsigned char)s[n];
        int ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '-';
        if (!ok || n >= WX_LOCALE_MAX) return 0;
    }
    return n > 0;
}

int wx_path_ok(const char *rel) {
    if (rel == NULL) return 0;
    if (rel[0] == '.' && rel[1] == '/') rel += 2;
    size_t n = strlen(rel);
    if (n == 0 || n > WX_MAX_PATH_LEN || rel[0] == '/') return 0;
    const char *c = rel;
    for (;;) {
        const char *e = strchr(c, '/');
        size_t cl = e ? (size_t)(e - c) : strlen(c);
        if (cl == 0 || (cl == 1 && c[0] == '.') || (cl == 2 && c[0] == '.' && c[1] == '.')) return 0;
        for (size_t i = 0; i < cl; ++i)
            if (c[i] == '\\' || (unsigned char)c[i] < 0x20) return 0;
        if (e == NULL) return 1;
        c = e + 1;
    }
}

/* --- URLs and match patterns --- */

typedef struct url_parts {
    const char *scheme; size_t scheme_len;
    const char *host;   size_t host_len;
    const char *path;   size_t path_len;   /* path + query, never the fragment; "/" when absent */
} url_parts;

static int split_url(const char *url, url_parts *u) {
    const char *sep = strstr(url, "://");
    if (sep == NULL || sep == url) return -1;
    u->scheme = url;
    u->scheme_len = (size_t)(sep - url);
    const char *a = sep + 3;
    size_t al = strcspn(a, "/?#");
    const char *at = NULL;
    for (size_t i = 0; i < al; ++i) if (a[i] == '@') at = a + i;
    const char *h = at ? at + 1 : a;
    size_t hl = (size_t)((a + al) - h);
    if (hl > 0 && h[0] == '[') {
        const char *rb = memchr(h, ']', hl);
        if (rb == NULL) return -1;
        hl = (size_t)(rb - h) + 1;
    } else {
        const char *colon = memchr(h, ':', hl);
        if (colon != NULL) hl = (size_t)(colon - h);
    }
    u->host = h;
    u->host_len = hl;
    const char *p = a + al;
    size_t pl = strcspn(p, "#");
    if (pl == 0 || p[0] != '/') { u->path = "/"; u->path_len = 1; }
    else { u->path = p; u->path_len = pl; }
    return 0;
}

static int scheme_is(const url_parts *u, const char *s) { return eq_ci(u->scheme, u->scheme_len, s, strlen(s)); }

static int web_scheme(const url_parts *u) {
    return scheme_is(u, "http") || scheme_is(u, "https") || scheme_is(u, "ws") || scheme_is(u, "wss");
}

int wx_match_pattern(const char *pattern, const char *url) {
    if (pattern == NULL || url == NULL || strlen(pattern) > WX_MAX_PATTERN_LEN || strlen(url) > WX_URL_MAX) return 0;
    url_parts u;
    if (split_url(url, &u) != 0) return 0;
    if (strcmp(pattern, "<all_urls>") == 0) return web_scheme(&u) || scheme_is(&u, "file");
    const char *sep = strstr(pattern, "://");
    if (sep == NULL) return 0;
    size_t sl = (size_t)(sep - pattern);
    const char *hp = sep + 3;
    const char *slash = strchr(hp, '/');
    if (slash == NULL) return 0;                         /* the path is mandatory */
    size_t hl = (size_t)(slash - hp);
    const char *path = slash;
    /* scheme */
    if (sl == 1 && pattern[0] == '*') {
        if (!web_scheme(&u)) return 0;
    } else {
        static const char *const ok[] = { "http", "https", "ws", "wss", "file" };
        int known = 0;
        for (size_t i = 0; i < sizeof ok / sizeof ok[0]; ++i)
            if (eq_ci(pattern, sl, ok[i], strlen(ok[i]))) known = 1;
        if (!known || !eq_ci(pattern, sl, u.scheme, u.scheme_len)) return 0;
    }
    int is_file = eq_ci(pattern, sl, "file", 4);
    /* host */
    if (is_file) {
        if (hl != 0) return 0;
    } else {
        if (hl == 0 || memchr(hp, ':', hl) != NULL) return 0;
        if (hl == 1 && hp[0] == '*') {
            if (u.host_len == 0) return 0;
        } else if (hl > 2 && hp[0] == '*' && hp[1] == '.') {
            const char *dom = hp + 2;
            size_t dl = hl - 2;
            if (memchr(dom, '*', dl) != NULL) return 0;
            int exact = eq_ci(u.host, u.host_len, dom, dl);
            int sub = u.host_len > dl + 1 && u.host[u.host_len - dl - 1] == '.'
                   && eq_ci(u.host + u.host_len - dl, dl, dom, dl);
            if (!exact && !sub) return 0;
        } else {
            if (memchr(hp, '*', hl) != NULL) return 0;
            if (!eq_ci(u.host, u.host_len, hp, hl)) return 0;
        }
    }
    return star_match(path, strlen(path), u.path, u.path_len, 0);
}

int wx_glob(const char *glob, const char *url) {
    if (glob == NULL || url == NULL || strlen(glob) > WX_MAX_PATTERN_LEN || strlen(url) > WX_URL_MAX) return 0;
    return star_match(glob, strlen(glob), url, strlen(url), 1);
}

static size_t url_no_fragment(const char *url) { return strcspn(url, "#"); }

static int any_pattern(const wx_list *l, const char *url) {
    for (size_t i = 0; i < l->n; ++i) if (wx_match_pattern(l->v[i], url)) return 1;
    return 0;
}

static int any_glob(const wx_list *l, const char *url) {
    char *u = dup_n(url, url_no_fragment(url));
    if (u == NULL) return 0;
    int r = 0;
    for (size_t i = 0; i < l->n && !r; ++i) r = wx_glob(l->v[i], u);
    free(u);
    return r;
}

int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame) {
    if (cs == NULL || url == NULL) return 0;
    if (is_frame && !cs->all_frames) return 0;
    if (!any_pattern(&cs->matches, url)) return 0;
    if (cs->include_globs.n > 0 && !any_glob(&cs->include_globs, url)) return 0;
    if (any_pattern(&cs->exclude_matches, url)) return 0;
    if (any_glob(&cs->exclude_globs, url)) return 0;
    return 1;
}

/* --- manifest --- */

/* A JSON array of strings into l. path_mode: strip one leading '/', require wx_path_ok.
 * code != NULL: an element may be {"code":"..."}; its bit is set (WX_MAX_FILES fits the mask).
 * 0 ok (absent key = empty list), -1 the entry must be dropped. */
_Static_assert(WX_MAX_FILES <= 32u, "one bit per file");
static int read_list(const jsl_doc *d, int obj, const char *key, int path_mode, wx_list *l, uint32_t *code) {
    int a = jsl_get(d, obj, key);
    if (a < 0) return 0;
    if (jsl_type_of(d, a) != JSL_ARRAY) return -1;
    size_t n = jsl_len(d, a);
    if (n > (path_mode ? WX_MAX_FILES : WX_MAX_PATTERNS)) return -1;
    if (n == 0) return 0;
    l->v = (char **)calloc(n, sizeof *l->v);
    if (l->v == NULL) return -1;
    int el = jsl_first(d, a);
    for (size_t i = 0; i < n; ++i, el = jsl_next(d, el)) {
        size_t sl = 0;
        const char *s = jsl_str(d, el, &sl);
        if (s == NULL && code != NULL && (s = jsl_str(d, jsl_get(d, el, "code"), &sl)) != NULL) {
            if (sl > WX_MAX_FILE_BYTES || strlen(s) != sl || (l->v[i] = dup_n(s, sl)) == NULL) return -1;
            l->n = i + 1;
            *code |= 1u << i;
            continue;
        }
        if (s == NULL || strlen(s) != sl || sl > WX_MAX_PATTERN_LEN) return -1;
        if (path_mode) {
            if (s[0] == '/') { ++s; --sl; }
            if (!wx_path_ok(s)) return -1;
            if (s[0] == '.' && s[1] == '/') { s += 2; sl -= 2; }
        }
        if ((l->v[i] = dup_n(s, sl)) == NULL) return -1;
        l->n = i + 1;
    }
    return 0;
}

static void cscript_free(wx_cscript *c) {
    list_free(&c->matches); list_free(&c->exclude_matches);
    list_free(&c->include_globs); list_free(&c->exclude_globs);
    list_free(&c->css); list_free(&c->js);
    free(c->metadata);
    c->metadata = NULL;
}

static int read_cscript(const jsl_doc *d, int o, int registered, wx_cscript *c) {
    memset(c, 0, sizeof *c);
    c->run_at = WX_RUN_IDLE;
    if (jsl_type_of(d, o) != JSL_OBJECT) return -1;
    if (read_list(d, o, "matches", 0, &c->matches, NULL) != 0 || c->matches.n == 0
     || read_list(d, o, "exclude_matches", 0, &c->exclude_matches, NULL) != 0
     || read_list(d, o, "include_globs", 0, &c->include_globs, NULL) != 0
     || read_list(d, o, "exclude_globs", 0, &c->exclude_globs, NULL) != 0
     || read_list(d, o, "css", 1, &c->css, registered ? &c->css_code : NULL) != 0
     || read_list(d, o, "js", 1, &c->js, registered ? &c->js_code : NULL) != 0
     || (c->css.n == 0 && c->js.n == 0)) { cscript_free(c); return -1; }
    const char *ra = jsl_get_str(d, o, "run_at");
    if (ra != NULL) {
        if (strcmp(ra, "document_start") == 0) c->run_at = WX_RUN_START;
        else if (strcmp(ra, "document_end") == 0) c->run_at = WX_RUN_END;
        else if (strcmp(ra, "document_idle") == 0) c->run_at = WX_RUN_IDLE;
        else { cscript_free(c); return -1; }
    }
    const char *w = jsl_get_str(d, o, "world");
    if (w != NULL && strcmp(w, "MAIN") == 0) c->world = WX_WORLD_MAIN;
    else if (w != NULL && registered && strcmp(w, "USER_SCRIPT") == 0) c->world = WX_WORLD_USER;
    int meta = registered ? jsl_get(d, o, "metadata") : -1;
    if (meta >= 0 && (c->metadata = jsl_write(d, meta, NULL)) == NULL) { cscript_free(c); return -1; }
    c->all_frames = jsl_type_of(d, jsl_get(d, o, "all_frames")) == JSL_TRUE;
    return 0;
}

/* The entries of array node cs into out->scripts, at most cap. 0 or -1 (OOM). */
static int read_cscripts(const jsl_doc *d, int cs, size_t cap, int registered, wx_manifest *out) {
    size_t n = jsl_type_of(d, cs) == JSL_ARRAY ? jsl_len(d, cs) : 0;
    if (n > cap) n = cap;
    if (n == 0) return 0;
    if ((out->scripts = (wx_cscript *)calloc(n, sizeof *out->scripts)) == NULL) return -1;
    int c = jsl_first(d, cs);
    for (size_t i = 0; i < n; ++i, c = jsl_next(d, c))
        if (read_cscript(d, c, registered, &out->scripts[out->n_scripts]) == 0) out->n_scripts++;
    return 0;
}

wx_status wx_cscripts_parse(const char *arr, size_t len, wx_manifest *out) {
    if (out == NULL) return WX_ERR_NULL;
    memset(out, 0, sizeof *out);
    if (arr == NULL) return WX_ERR_NULL;
    jsl_doc *d = jsl_parse(arr, len, 0);
    if (d == NULL) return WX_ERR_JSON;
    wx_status st = jsl_type_of(d, jsl_root(d)) != JSL_ARRAY ? WX_ERR_SHAPE
                 : read_cscripts(d, jsl_root(d), WX_MAX_REGISTERED, 1, out) != 0 ? WX_ERR_OOM : WX_OK;
    jsl_free(d);
    if (st != WX_OK) wx_manifest_free(out);
    return st;
}

static char *sanitized_id(const char *s, int braces) {
    size_t n = s ? strlen(s) : 0;
    if (n == 0 || n > WX_ID_MAX) return NULL;
    char *o = dup_n(s, n);
    if (o == NULL) return NULL;
    for (size_t i = 0; i < n; ++i) {
        char c = o[i];
        int ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')
              || c == '.' || c == '_' || c == '@' || c == '-' || (braces && (c == '{' || c == '}'));
        if (!ok) o[i] = '_';
    }
    return o;
}

static char *text_field(const jsl_doc *d, int root, const char *key) {
    const char *s = jsl_get_str(d, root, key);
    if (s == NULL) return NULL;
    size_t n = strlen(s);
    return dup_n(s, n > WX_MAX_TEXT_FIELD ? WX_MAX_TEXT_FIELD : n);
}

static const char *gecko_id(const jsl_doc *d, int root) {
    static const char *const keys[] = { "browser_specific_settings", "applications" };
    for (size_t i = 0; i < 2; ++i) {
        int g = jsl_get(d, jsl_get(d, root, keys[i]), "gecko");
        const char *id = jsl_get_str(d, g, "id");
        if (id != NULL && id[0] != '\0') return id;
    }
    return NULL;
}

void wx_manifest_free(wx_manifest *m) {
    if (m == NULL) return;
    for (size_t i = 0; i < m->n_scripts; ++i) cscript_free(&m->scripts[i]);
    free(m->scripts);
    free(m->id); free(m->name); free(m->version); free(m->description); free(m->default_locale);
    list_free(&m->dnr_paths);
    list_free(&m->dnr_ids);
    free(m->dnr_on);
    list_free(&m->bg_scripts);
    free(m->bg_page);
    free(m->popup);
    free(m->user_api);
    free(m->options);
    free(m->json);
    memset(m, 0, sizeof *m);
}

static int has_permission(const jsl_doc *d, int root, const char *a, const char *b) {
    int p = jsl_get(d, root, "permissions");
    for (int c = jsl_first(d, p); c >= 0; c = jsl_next(d, c)) {
        size_t l = 0;
        const char *s = jsl_str(d, c, &l);
        if (s != NULL && strlen(s) == l && (strcmp(s, a) == 0 || strcmp(s, b) == 0)) return 1;
    }
    return 0;
}

/* The declared static rulesets of declarative_net_request, with their ids and which are enabled
 * (the first WX_MAX_RULESETS of them): a bad entry (no id, unsafe path, repeated id) is skipped. */
static int read_dnr(const jsl_doc *d, int root, wx_manifest *m) {
    wx_list *l = &m->dnr_paths;
    m->dnr_perm = has_permission(d, root, "declarativeNetRequest", "declarativeNetRequestWithHostAccess");
    if (!m->dnr_perm) return 0;
    int rr = jsl_get(d, jsl_get(d, root, "declarative_net_request"), "rule_resources");
    if (jsl_type_of(d, rr) != JSL_ARRAY) return 0;
    l->v = (char **)calloc(WX_MAX_DECLARED_RULESETS, sizeof *l->v);
    m->dnr_ids.v = (char **)calloc(WX_MAX_DECLARED_RULESETS, sizeof *m->dnr_ids.v);
    m->dnr_on = (unsigned char *)calloc(WX_MAX_DECLARED_RULESETS, 1);
    if (l->v == NULL || m->dnr_ids.v == NULL || m->dnr_on == NULL) return -1;
    size_t on = 0;
    for (int c = jsl_first(d, rr); c >= 0 && l->n < WX_MAX_DECLARED_RULESETS; c = jsl_next(d, c)) {
        size_t il = 0;
        const char *id = jsl_str(d, jsl_get(d, c, "id"), &il);
        if (id == NULL || il == 0 || strlen(id) != il) continue;
        int dup = 0;
        for (size_t k = 0; k < l->n && !dup; ++k) dup = strcmp(m->dnr_ids.v[k], id) == 0;
        if (dup) continue;
        size_t sl = 0;
        const char *s = jsl_str(d, jsl_get(d, c, "path"), &sl);
        if (s == NULL || strlen(s) != sl) continue;
        if (s[0] == '/') { ++s; --sl; }
        if (!wx_path_ok(s)) continue;
        if (s[0] == '.' && s[1] == '/') { s += 2; sl -= 2; }
        if ((l->v[l->n] = dup_n(s, sl)) == NULL) return -1;
        if ((m->dnr_ids.v[l->n] = dup_n(id, il)) == NULL) { free(l->v[l->n]); l->v[l->n] = NULL; return -1; }
        m->dnr_ids.n = l->n + 1;
        if (jsl_type_of(d, jsl_get(d, c, "enabled")) == JSL_TRUE && on < WX_MAX_RULESETS) { m->dnr_on[l->n] = 1; ++on; }
        l->n++;
    }
    return 0;
}

/* background.scripts, or a classic background.service_worker; a module worker or any unsafe
 * path leaves the extension without background (fail closed). */
/* A page of the package named at obj.key: a copy without a leading '/' or "./", or NULL when
 * absent or unsafe. *oom on allocation failure. */
static char *page_path(const jsl_doc *d, int obj, const char *key, int *oom) {
    size_t sl = 0;
    const char *s = jsl_str(d, jsl_get(d, obj, key), &sl);
    if (s == NULL || strlen(s) != sl) return NULL;
    if (s[0] == '/') { ++s; --sl; }
    if (!wx_path_ok(s)) return NULL;
    if (s[0] == '.' && s[1] == '/') { s += 2; sl -= 2; }
    char *c = dup_n(s, sl);
    if (c == NULL) *oom = 1;
    return c;
}

static int read_bg(const jsl_doc *d, int root, wx_manifest *m) {
    wx_list *l = &m->bg_scripts;
    int *module = &m->bg_module;
    int b = jsl_get(d, root, "background");
    if (jsl_type_of(d, b) != JSL_OBJECT) return 0;
    const char *type = jsl_get_str(d, b, "type");
    *module = type != NULL && strcmp(type, "module") == 0;
    if (type != NULL && strcmp(type, "classic") != 0 && !*module) return 0;
    if (jsl_get(d, b, "scripts") >= 0) {
        if (read_list(d, b, "scripts", 1, l, NULL) != 0) list_free(l);
        return 0;
    }
    if (jsl_get(d, b, "page") >= 0) {
        int oom = 0;
        m->bg_page = page_path(d, b, "page", &oom);
        *module = 0;
        return oom ? -1 : 0;
    }
    size_t sl = 0;
    const char *s = jsl_str(d, jsl_get(d, b, "service_worker"), &sl);
    if (s == NULL || strlen(s) != sl) return 0;
    if (s[0] == '/') { ++s; --sl; }
    if (!wx_path_ok(s)) return 0;
    if (s[0] == '.' && s[1] == '/') { s += 2; sl -= 2; }
    l->v = (char **)calloc(1, sizeof *l->v);
    if (l->v == NULL || (l->v[0] = dup_n(s, sl)) == NULL) return -1;
    l->n = 1;
    return 0;
}

static int read_pages(const jsl_doc *d, int root, wx_manifest *m) {
    static const char *const actions[] = { "action", "browser_action", "page_action" };
    int oom = 0;
    for (size_t i = 0; i < 3 && m->popup == NULL && !oom; ++i) {
        int a = jsl_get(d, root, actions[i]);
        if (jsl_type_of(d, a) != JSL_OBJECT) continue;
        m->action = 1;
        m->popup = page_path(d, a, "default_popup", &oom);
    }
    int o = jsl_get(d, root, "options_ui");
    if (!oom && jsl_type_of(d, o) == JSL_OBJECT) m->options = page_path(d, o, "page", &oom);
    if (!oom && m->options == NULL) m->options = page_path(d, root, "options_page", &oom);
    return oom ? -1 : 0;
}

int wx_ext_url(const char *url, char *id, size_t id_cap, char *path, size_t path_cap) {
    static const char *const schemes[] = { "moz-extension://", "chrome-extension://" };
    if (url == NULL || id == NULL || path == NULL || id_cap == 0 || path_cap == 0) return -1;
    const char *p = NULL;
    for (size_t i = 0; i < 2 && p == NULL; ++i)
        if (strncmp(url, schemes[i], strlen(schemes[i])) == 0) p = url + strlen(schemes[i]);
    if (p == NULL) return -1;
    size_t il = 0;
    while (p[il] != '\0' && p[il] != '/') {
        char c = p[il];
        int ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')
              || c == '.' || c == '_' || c == '@' || c == '-' || c == '{' || c == '}';
        if (!ok) return -1;
        ++il;
    }
    if (il == 0 || il > WX_ID_MAX || p[il] != '/' || il >= id_cap) return -1;
    const char *r = p + il + 1;
    size_t rl = strcspn(r, "?#");
    if (rl == 0 || rl >= path_cap) return -1;
    memcpy(path, r, rl);
    path[rl] = '\0';
    if (!wx_path_ok(path)) return -1;
    memcpy(id, p, il);
    id[il] = '\0';
    return 0;
}

int wx_ext_canonical(const char *url, char *out, size_t cap) {
    char id[WX_ID_MAX + 1], path[1024];
    if (out == NULL || cap == 0) return -1;
    out[0] = '\0';
    if (wx_ext_url(url, id, sizeof id, path, sizeof path) != 0) return -1;
    const char *tail = url + strcspn(url, "?#");
    for (const char *t = tail; *t != '\0'; ++t)
        if ((unsigned char)*t <= 0x20 || *t == 0x7f) return -1;
    int n = snprintf(out, cap, "moz-extension://%s/%s%s", id, path, tail);
    if (n > 0 && (size_t)n < cap) return 0;
    out[0] = '\0';
    return -1;
}

wx_status wx_manifest_parse(const char *text, size_t len, const char *fallback_id, wx_manifest *out) {
    if (out == NULL) return WX_ERR_NULL;
    memset(out, 0, sizeof *out);
    if (text == NULL || len == 0) return WX_ERR_NULL;
    if (len > WX_MAX_MANIFEST) return WX_ERR_JSON;
    jsl_doc *d = jsl_parse(text, len, JSL_COMMENTS);
    if (d == NULL) return WX_ERR_JSON;
    int r = jsl_root(d);
    wx_status st = WX_OK;
    if (jsl_type_of(d, r) != JSL_OBJECT) { st = WX_ERR_SHAPE; goto done; }
    int mv = jsl_get(d, r, "manifest_version");
    double v = jsl_num(d, mv);
    if (jsl_type_of(d, mv) != JSL_NUMBER || (v != 2.0 && v != 3.0)) { st = WX_ERR_VERSION; goto done; }
    out->manifest_version = (int)v;
    out->injects = v == 2 || has_permission(d, r, "scripting", "userScripts");
    out->name = text_field(d, r, "name");
    out->version = text_field(d, r, "version");
    if (out->name == NULL || out->version == NULL) { st = WX_ERR_SHAPE; goto done; }
    out->description = text_field(d, r, "description");
    out->default_locale = text_field(d, r, "default_locale");
    const char *gid = gecko_id(d, r);
    out->id = gid ? sanitized_id(gid, 1) : sanitized_id(fallback_id, 0);
    if (out->id == NULL) { st = WX_ERR_SHAPE; goto done; }
    if (read_cscripts(d, jsl_get(d, r, "content_scripts"), WX_MAX_SCRIPTS, 0, out) != 0) { st = WX_ERR_OOM; goto done; }
    const char *ua = jsl_get_str(d, jsl_get(d, r, "user_scripts"), "api_script");
    while (ua != NULL && *ua == '/') ++ua;
    if (ua != NULL && wx_path_ok(ua) && (out->user_api = dup_n(ua, strlen(ua))) == NULL) { st = WX_ERR_OOM; goto done; }
    if (read_dnr(d, r, out) != 0 || read_bg(d, r, out) != 0
        || read_pages(d, r, out) != 0) { st = WX_ERR_OOM; goto done; }
    out->json = jsl_write(d, r, &out->json_len);
    if (out->json == NULL) st = WX_ERR_OOM;
done:
    jsl_free(d);
    if (st != WX_OK) wx_manifest_free(out);
    return st;
}

/* --- i18n --- */

static int name_char(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '@';
}

static const char *message_of(const jsl_doc *d, const char *name, size_t nl) {
    int r = jsl_root(d);
    for (size_t i = 0; i < jsl_len(d, r); ++i) {
        size_t kl = 0;
        const char *k = jsl_key_at(d, r, i, &kl);
        if (k != NULL && eq_ci(k, kl, name, nl)) return jsl_get_str(d, jsl_at(d, r, i), "message");
    }
    return NULL;
}

char *wx_i18n_expand(const char *text, const char *messages, size_t mlen) {
    if (text == NULL) return NULL;
    jsl_doc *d = (messages != NULL && mlen > 0) ? jsl_parse(messages, mlen, JSL_COMMENTS) : NULL;
    size_t cap = WX_MAX_TEXT_FIELD + 1, n = 0;
    char *o = (char *)malloc(cap);
    if (o == NULL) { jsl_free(d); return NULL; }
    for (size_t i = 0; text[i] != '\0';) {
        const char *put = text + i;
        size_t pl = 1, adv = 1;
        if (strncmp(text + i, "__MSG_", 6) == 0) {
            size_t j = i + 6;
            while (name_char(text[j]) && !(text[j] == '_' && text[j + 1] == '_')) ++j;
            if (j > i + 6 && text[j] == '_' && text[j + 1] == '_') {
                const char *msg = message_of(d, text + i + 6, j - i - 6);
                put = msg ? msg : "";
                pl = strlen(put);
                adv = j + 2 - i;
            }
        }
        if (pl > cap - 1 - n) { free(o); jsl_free(d); return NULL; }
        memcpy(o + n, put, pl);
        n += pl;
        i += adv;
    }
    o[n] = '\0';
    jsl_free(d);
    return o;
}

/* --- bundle codec --- */

static void le32(uint8_t *p, uint32_t v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); p[2] = (uint8_t)(v >> 16); p[3] = (uint8_t)(v >> 24); }
static uint32_t rd32(const uint8_t *p) { return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24); }

void wx_buf_init(wx_buf *b) { if (b) memset(b, 0, sizeof *b); }

void wx_buf_free(wx_buf *b) { if (b) { free(b->p); memset(b, 0, sizeof *b); } }

int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext, const char *data, size_t len) {
    if (b == NULL || (data == NULL && len != 0)) return -1;
    if (kind < WX_ITEM_CSS || kind > WX_ITEM_USER_JS || run_at > WX_RUN_PAGE) return -1;
    if (b->count >= WX_MAX_ITEMS) return -1;
    size_t base = b->n ? b->n : WX_HDR;
    if (len > WX_MAX_BUNDLE || base + WX_ITEM_HDR > WX_MAX_BUNDLE - len) return -1;
    size_t need = base + WX_ITEM_HDR + len;
    if (need > b->cap) {
        size_t nc = b->cap ? b->cap : 4096;
        while (nc < need) nc = nc > WX_MAX_BUNDLE / 2 ? WX_MAX_BUNDLE : nc * 2;
        uint8_t *q = (uint8_t *)realloc(b->p, nc);
        if (q == NULL) return -1;
        b->p = q;
        b->cap = nc;
    }
    if (b->n == 0) { memcpy(b->p, "WXB1", 4); b->n = WX_HDR; }
    uint8_t *h = b->p + b->n;
    h[0] = (uint8_t)kind;
    h[1] = (uint8_t)run_at;
    h[2] = (uint8_t)ext;
    h[3] = (uint8_t)(ext >> 8);
    le32(h + 4, (uint32_t)len);
    if (len) memcpy(h + WX_ITEM_HDR, data, len);
    b->n = need;
    b->count++;
    return 0;
}

size_t wx_buf_mark(const wx_buf *b, uint32_t *count) {
    if (count) *count = b ? b->count : 0;
    return b ? b->n : 0;
}

void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count) {
    if (b == NULL || mark > b->n || count > b->count) return;
    b->n = mark;
    b->count = count;
}

uint8_t *wx_buf_take(wx_buf *b, size_t *len) {
    if (len) *len = 0;
    if (b == NULL) return NULL;
    if (b->count == 0 || b->n < WX_HDR) { wx_buf_free(b); return NULL; }
    le32(b->p + 4, b->count);
    uint8_t *p = b->p;
    if (len) *len = b->n;
    memset(b, 0, sizeof *b);
    return p;
}

uint8_t *wx_empty_bundle(size_t *len) {
    if (len) *len = 0;
    uint8_t *p = (uint8_t *)calloc(1, WX_HDR);
    if (p == NULL) return NULL;
    memcpy(p, "WXB1", 4);
    if (len) *len = WX_HDR;
    return p;
}

uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n) {
    if (p == NULL || n < WX_HDR || n > WX_MAX_BUNDLE || memcmp(p, "WXB1", 4) != 0) return 0;
    uint32_t c = rd32(p + 4);
    uint64_t m = 0;
    size_t off = WX_HDR;
    for (uint32_t i = 0; i < c && i < WX_MAX_ITEMS; ++i) {
        if (n - off < WX_ITEM_HDR) return 0;
        const uint8_t *h = p + off;
        uint32_t len = rd32(h + 4);
        if (len > n - off - WX_ITEM_HDR) return 0;
        unsigned ext = (unsigned)(h[2] | (h[3] << 8));
        if (h[0] == WX_ITEM_META && ext < 64) m |= (uint64_t)1 << ext;
        off += WX_ITEM_HDR + len;
    }
    return off == n ? m : 0;
}

int wx_bundle_decode(const uint8_t *p, size_t n, wx_item *items, size_t cap, size_t *count) {
    if (count) *count = 0;
    if (p == NULL || items == NULL || n < WX_HDR || n > WX_MAX_BUNDLE || memcmp(p, "WXB1", 4) != 0) return -1;
    uint32_t c = rd32(p + 4);
    if (c > WX_MAX_ITEMS || c > cap) return -1;
    size_t off = WX_HDR;
    for (uint32_t i = 0; i < c; ++i) {
        if (n - off < WX_ITEM_HDR) return -1;
        const uint8_t *h = p + off;
        uint32_t len = rd32(h + 4);
        if (h[0] < WX_ITEM_CSS || h[0] > WX_ITEM_USER_JS || h[1] > WX_RUN_PAGE) return -1;
        if (len > n - off - WX_ITEM_HDR) return -1;
        if (h[0] == WX_ITEM_META && len != 0 && memchr(h + WX_ITEM_HDR, 0, len) != NULL) return -1;   /* JSON: spliced into a program */
        items[i].kind = (wx_item_kind)h[0];
        items[i].run_at = (wx_run_at)h[1];
        items[i].ext = (uint16_t)(h[2] | (h[3] << 8));
        items[i].data = (const char *)(h + WX_ITEM_HDR);
        items[i].len = len;
        off += WX_ITEM_HDR + len;
    }
    if (off != n) return -1;
    for (uint32_t i = 0; i < c; ++i) {
        size_t metas = 0;
        for (uint32_t k = 0; k < c; ++k)
            if (items[k].kind == WX_ITEM_META && items[k].ext == items[i].ext) ++metas;
        if (metas != 1) return -1;
        if (items[i].kind == WX_ITEM_USER_JS
            && (i == 0 || (items[i - 1].kind != WX_ITEM_USER && items[i - 1].kind != WX_ITEM_USER_JS)
                || items[i - 1].ext != items[i].ext || items[i - 1].run_at != items[i].run_at)) return -1;
    }
    if (count) *count = c;
    return 0;
}

/* --- the worker's program --- */

/* The browser/chrome object of one extension, from its META (spec/webext.md section 6). */
/* Runs one injection and answers "I" (spec/ext_inject.md). The channel stays in the closure: in the
 * page's own world the page sees the code, never ch. */
#define WX_RUN_INJECTION "function(ch,n,code){" \
"function out(ok,v){var j;try{j=JSON.stringify(v===undefined?null:v);}catch(e){ok=0;j=JSON.stringify(String(e));}if(j===undefined)j='null';" \
"if(n&&!ch('I\\t'+n+'\\t'+ok+j))ch('I\\t'+n+'\\t0\"the result is too large\"');}" \
"function bad(e){Promise.reject(e);out(0,String(e&&e.message||e));}" \
"var v,p;try{v=(0,eval)(code);p=v&&typeof v.then==='function';}catch(e){bad(e);return;}" \
"if(p)Promise.resolve(v).then(function(r){out(1,r);},bad);else out(1,v);}"

static const char WX_FACTORY[] =
"function(m,ch,bg){var W0=globalThis,page=bg===2;if(page)bg=0;"
"var own=Object.prototype.hasOwnProperty,id=String(m.id),base='moz-extension://'+id+'/',low={},msgs=m.messages||{};"
"for(var k in msgs)if(own.call(msgs,k))low[k.toLowerCase()]=msgs[k];"
"function gm(name,subs){var e=low[String(name).toLowerCase()];if(!e||typeof e.message!=='string')return '';"
"if(subs===undefined||subs===null)subs=[];else if(!Array.isArray(subs))subs=[subs];subs=subs.slice(0,9).map(String);"
"var ph={};if(e.placeholders&&typeof e.placeholders==='object')for(var p in e.placeholders)if(own.call(e.placeholders,p))"
"ph[p.toLowerCase()]=String((e.placeholders[p]||{}).content||'');"
"function num(t){return t.replace(/\\$(\\d)/g,function(a,d){var i=+d-1;return i>=0&&i<subs.length?subs[i]:'';});}"
"return e.message.replace(/\\$([A-Za-z0-9_@]+)\\$|\\$(\\d)|\\$\\$/g,function(a,n,d){"
"if(n!==undefined){var c=ph[n.toLowerCase()];return c===undefined?a:num(c);}"
"if(d!==undefined){var i=+d-1;return i>=0&&i<subs.length?subs[i]:'';}return '$';});}"
"var evs=[],sheets=[],runi=" WX_RUN_INJECTION ";"
"function ev(){var l=[];var o={addListener:function(f){if(typeof f==='function'&&l.indexOf(f)<0)l.push(f);},"
"removeListener:function(f){var i=l.indexOf(f);if(i>=0)l.splice(i,1);},"
"hasListener:function(f){return l.indexOf(f)>=0;},hasListeners:function(){return l.length>0;}};evs.push([o,l]);return o;}"
"function fire(o){var a=Array.prototype.slice.call(arguments,1);for(var i=0;i<evs.length;i++)if(evs[i][0]===o)"
"evs[i][1].slice().forEach(function(f){try{f.apply(null,a);}catch(e){Promise.reject(e);}});}"
"function unev(o){for(var i=0;i<evs.length;i++)if(evs[i][0]===o){evs.splice(i,1);return;}}"
"var ports=Object.create(null);"
"function mkport(n,name,sender){var p={name:name,onMessage:ev(),onDisconnect:ev(),"
"postMessage:function(v){if(ports[n]!==p)throw new Error('Attempting to use a disconnected port object');"
"var j=JSON.stringify(v===undefined?null:v);ch('p\\t'+n+'\\t'+(j===undefined?'null':j));},"
"disconnect:function(){if(ports[n]!==p)return;delete ports[n];ch('d\\t'+n+'\\t0');unev(p.onMessage);unev(p.onDisconnect);}};"
"if(sender)p.sender=sender;ports[n]=p;return p;}"
"function pclosed(p,err){Promise.resolve().then(function(){if(err)rt.lastError={message:err};"
"try{fire(p.onDisconnect,p);}finally{rt.lastError=undefined;unev(p.onMessage);unev(p.onDisconnect);}});}"
"function done(v,cb){if(typeof cb==='function'){Promise.resolve().then(function(){cb(v);});return undefined;}return Promise.resolve(v);}"
"function clone(v){return v===undefined?v:JSON.parse(JSON.stringify(v));}"
"function area(){var d=Object.create(null);"
"function pick(keys){var r={},k;if(keys===null||keys===undefined){for(k in d)r[k]=clone(d[k]);}"
"else if(typeof keys==='string'){if(keys in d)r[keys]=clone(d[keys]);}"
"else if(Array.isArray(keys)){keys.forEach(function(x){x=String(x);if(x in d)r[x]=clone(d[x]);});}"
"else if(typeof keys==='object'){for(k in keys)if(own.call(keys,k))r[k]=(k in d)?clone(d[k]):keys[k];}return r;}"
"return{get:function(k,cb){if(typeof k==='function'){cb=k;k=null;}return done(pick(k),cb);},"
"set:function(o,cb){if(o&&typeof o==='object')for(var x in o)if(own.call(o,x))d[x]=clone(o[x]);return done(undefined,cb);},"
"remove:function(k,cb){(Array.isArray(k)?k:[k]).forEach(function(x){delete d[String(x)];});return done(undefined,cb);},"
"clear:function(cb){d=Object.create(null);return done(undefined,cb);},"
"getBytesInUse:function(k,cb){if(typeof k==='function')cb=k;return done(JSON.stringify(pick(null)).length,cb);}};}"
"function locv(v){if(typeof v==='string')return v.replace(/__MSG_([A-Za-z0-9_@]+?)__/g,function(a,n){return gm(n);});"
"if(Array.isArray(v))return v.map(locv);if(v&&typeof v==='object'){var o={};for(var k in v)if(own.call(v,k))o[k]=locv(v[k]);return o;}return v;}"
"function url(p){p=String(p);return base+(p.charAt(0)==='/'?p.slice(1):p);}"
"var NOCONN='Could not establish connection. Receiving end does not exist.';"
"var pend=Object.create(null),onMsg=ev(),lis=[];"
"var rawAdd=onMsg.addListener,rawRm=onMsg.removeListener;"
"onMsg.addListener=function(f){rawAdd(f);if(typeof f==='function'&&lis.indexOf(f)<0)lis.push(f);};"
"onMsg.removeListener=function(f){rawRm(f);var i=lis.indexOf(f);if(i>=0)lis.splice(i,1);};"
"function nocb(cb,err){Promise.resolve().then(function(){rt.lastError={message:err};try{cb(undefined);}finally{rt.lastError=undefined;}});return undefined;}"
"function ask(kind,pre,msg,cb){var j;try{j=JSON.stringify(msg===undefined?null:msg);}catch(e){if(typeof cb==='function')return nocb(cb,String(e&&e.message||e));return Promise.reject(e);}"
"if(j===undefined)j='null';"
"if(!ch){if(typeof cb==='function')return nocb(cb,NOCONN);return Promise.reject(new Error(NOCONN));}"
"var id=ch(),p=new Promise(function(res,rej){pend[id]={res:res,rej:rej};});"
"if(!ch(kind+'\\t'+id+'\\t'+pre+j)){delete pend[id];p=Promise.reject(new Error(NOCONN));}"
"if(typeof cb==='function'){p.then(function(v){cb(v);},function(e){rt.lastError={message:String(e&&e.message||e)};try{cb(undefined);}finally{rt.lastError=undefined;}});return undefined;}"
"return p;}"
"function xorig(u){var m=/^(moz|chrome)-extension:\\/\\/[^\\/?#]+/i.exec(u);return m?m[0]:new URL(u).origin;}"
"function dispatch(k,n,msg,sender){var yes=bg?'r':'R',no=bg?'x':'X',done=false,keep=false;"
"function reply(v){if(done)return;done=true;var j;try{j=JSON.stringify(v===undefined?null:v);}catch(e){j='null';}ch(yes+'\\t'+n+'\\t'+(j===undefined?'null':j));}"
"lis.slice().forEach(function(f){var r;try{r=f(msg,sender,reply);}catch(e){Promise.reject(e);return;}"
"if(r===true)keep=true;else if(r&&typeof r.then==='function'){keep=true;r.then(reply,function(e){if(!done){done=true;ch(no+'\\t'+n+'\\t'+JSON.stringify(String(e&&e.message!==undefined?e.message:e)));}});}});"
"if(!done&&!keep){done=true;ch(no+'\\t'+n+'\\t1');}}"
"if(ch)ch(function(s){s=String(s);var a=s.indexOf('\\t',2),k=s.charAt(0),n=+s.slice(2,a),rest=s.slice(a+1);"
"if(a<0||!(n>=0))return false;"
"if(k==='i'&&!bg&&!page){var o;try{o=JSON.parse(rest);}catch(e){return false;}var code=String(o&&o.code);"
"if(!o||o.main||o.css===2)return false;if(!o.css){runi(ch,n,code);return true;}"
"var had=document.adoptedStyleSheets;if(o.remove){for(var z=sheets.length-1;z>=0;z--)if(sheets[z][0]===code){var gone=sheets[z][1];sheets.splice(z,1);"
"document.adoptedStyleSheets=had.filter(function(x){return x!==gone;});break;}return true;}"
"try{var sh=new CSSStyleSheet();sh.replaceSync(code);document.adoptedStyleSheets=had.concat([sh]);sheets.push([code,sh]);}catch(e){Promise.reject(e);}return true;}"
"if(k==='c'){var co;try{co=parse(rest);}catch(e){return false;}var st=api.storage,ar=co&&st[co.area];"
"if(!ar||typeof co.changes!=='object')return false;fire(st.onChanged,co.changes,co.area);fire(ar.onChanged,co.changes);return true;}"
"if(k==='p'){var pp=ports[n];if(!pp)return false;var pm;try{pm=JSON.parse(rest);}catch(e){return false;}fire(pp.onMessage,pm,pp);return true;}"
"if(k==='d'){var pd=ports[n];if(!pd)return false;delete ports[n];pclosed(pd,null);return true;}"
"if(k==='o'){var t2=rest.indexOf('\\t'),so,nm;if(t2<0)return false;try{so=JSON.parse(rest.slice(0,t2));nm=JSON.parse(rest.slice(t2+1));}catch(e){return false;}"
"if(ports[n])return false;var sd={id:id};if(bg){sd.url=so.url;if(so.tab){sd.tab=so.tab;sd.frameId=so.frameId;}try{sd.origin=xorig(so.url);}catch(e){}}"
"var po=mkport(n,String(nm),sd);if(!rt.onConnect.hasListeners()){po.disconnect();return true;}fire(rt.onConnect,po);return true;}"
"if(k==='w'){webreq(n,rest);return true;}if(k==='f'){wfilt(n,rest);return true;}"
"if(k==='n'){if(!bg&&!page)return false;var el;try{el=JSON.parse(rest);}catch(e){return false;}el.forEach(function(e){var q=String(e[0]).split('.'),g=api[q[0]],o=g&&g[q[1]],a=e[1];"
"if(!o)return;if(q[0]==='webNavigation')a[0].timeStamp=Date.now();fire.apply(null,[o].concat(a));});return true;}"
"if(k==='b'||k==='B'){var c=pend[n];if(!c)return false;delete pend[n];var w;try{w=parse(rest);}catch(e){w=null;}"
"if(k==='B')c.rej(new Error(String(w)));else c.res(w===null?undefined:w);return true;}"
"if(k==='r'||k==='x'){var q=pend[n];if(!q)return false;delete pend[n];"
"if(k==='x'){if(rest==='1')q.res(undefined);else{var why=NOCONN;try{var er=JSON.parse(rest);if(typeof er==='string')why=er;}catch(e){}q.rej(new Error(why));}return true;}"
"var v;try{v=JSON.parse(rest);}catch(e){v=undefined;}q.res(v);return true;}"
"if((bg&&k==='m')||(!bg&&k==='t')){if(lis.length===0)return false;var snd={id:id},msg;"
"try{if(bg){var t=rest.indexOf('\\t');var o=JSON.parse(rest.slice(0,t));snd.url=o.url;if(o.tab){snd.tab=o.tab;snd.frameId=o.frameId;}"
"try{snd.origin=xorig(o.url);}catch(e){}msg=JSON.parse(rest.slice(t+1));}else msg=JSON.parse(rest);}catch(e){return false;}"
"dispatch(k,n,msg,snd);return true;}"
"return false;});"
"var wreq=Object.create(null);"
"function wev(name){var l=[],o={addListener:function(f,flt,ex){"
"if(typeof f!=='function')throw new TypeError('webRequest.'+name+'.addListener needs a function');if(o.hasListener(f))return;flt=flt||{};"
"var id=ch(),q={ev:name,block:Array.isArray(ex)&&ex.indexOf('blocking')>=0};if(flt.urls)q.urls=Array.from(flt.urls,String);if(flt.types)q.types=Array.from(flt.types,String);"
"q.headers=Array.isArray(ex)&&(ex.indexOf('requestHeaders')>=0||ex.indexOf('responseHeaders')>=0);"
"l.push({f:f,id:id});wreq[id]={f:f,h:q.headers};ch('l\\t'+id+'\\t'+JSON.stringify(q));},"
"removeListener:function(f){for(var i=0;i<l.length;i++)if(l[i].f===f){delete wreq[l[i].id];ch('u\\t'+l[i].id+'\\t0');l.splice(i,1);return;}},"
"hasListener:function(f){return l.some(function(e){return e.f===f;});},hasListeners:function(){return l.length>0;}};return o;}"
"function webreq(n,rest){var q=JSON.parse(rest),rs=[],hs=[],wait=false,H,K=q.d.statusCode===undefined?'requestHeaders':'responseHeaders';"
/* each listener sees the headers as the one before it left them */
"q.ids.forEach(function(id){var e=wreq[id],r,d;if(!e)return;d=JSON.parse(rest).d;if(!e.h)delete d[K];else if(H)d[K]=JSON.parse(JSON.stringify(H));"
"try{r=(0,e.f)(d);}catch(e){Promise.reject(e);return;}"
"if(r&&typeof r==='object'){rs.push(r);hs.push(e.h);if(typeof r.then==='function')wait=true;else if(e.h&&Array.isArray(r[K]))H=r[K];}});"
"if(!n)return;function end(a){var o={};a.forEach(function(r,i){if(!r)return;if(r.cancel===true)o.cancel=true;"
"if(r.redirectUrl!==undefined&&o.redirectUrl===undefined)o.redirectUrl=String(r.redirectUrl);if(hs[i]&&Array.isArray(r[K]))o.headers=r[K];});"
"if(o.headers)o.headers=o.headers.map(function(x){return{name:String(x.name),value:x.value===undefined||x.value===null?(x.binaryValue?null:''):String(x.value)};});ch('W\\t'+n+'\\t'+JSON.stringify(o));}"
"if(!wait){end(rs);return;}Promise.all(rs.map(function(r){return Promise.resolve(r).catch(function(e){Promise.reject(e);return null;});})).then(end);}"
/* filterResponseData (spec/web_request.md 2b): the filters of one request run one after another over its body. */
"var wfl=Object.create(null);"
"function wcat(l){var n=0,o;l.forEach(function(b){n+=b.length;});o=new Uint8Array(n);n=0;l.forEach(function(b){o.set(b,n);n+=b.length;});return o;}"
"function wfilter(rid){rid=String(rid);if(!/^\\d+$/.test(rid))throw new Error('Invalid request ID');"
"var st='uninitialized',held=false,out=[],body=null,todo=[],then=null,o={onstart:null,ondata:null,onstop:null,onerror:null,error:''};"
"function say(n,d){var f=o['on'+n];if(typeof f!=='function')return;d=d||{};d.type=n;d.target=o;try{f.call(o,d);}catch(e){Promise.reject(e);}}"
"function live(){if(st!=='transferringdata'&&st!=='finishedtransferringdata'&&st!=='suspended')throw new Error('StreamFilter is '+st);}"
"function end(s,rest){st=s;todo=[];var f=then;then=null;if(rest)out.push(rest);if(f)f(wcat(out));}"
"function pump(){while(!held&&todo.length)todo.shift()();}"
"o.write=function(d){live();if(d instanceof ArrayBuffer)out.push(new Uint8Array(d.slice(0)));"
"else if(ArrayBuffer.isView(d))out.push(new Uint8Array(d.buffer.slice(d.byteOffset,d.byteOffset+d.byteLength)));else throw new TypeError('write needs an ArrayBuffer or a Uint8Array');};"
"o.close=function(){if(st==='closed'||st==='disconnected')return;live();end('closed');};"
"o.disconnect=function(){if(st==='closed'||st==='disconnected')return;live();end('disconnected',body);};"
"o.suspend=function(){live();held=true;st='suspended';};o.resume=function(){if(!held)return;held=false;st=body||todo.length?'transferringdata':'finishedtransferringdata';Promise.resolve().then(pump);};"
"Object.defineProperty(o,'status',{get:function(){return st;},enumerable:true});"
"o.addEventListener=function(n,f){o['on'+n]=f;};"
"var q=wfl[rid];if(!q){q=wfl[rid]=[];ch('F\\t'+rid+'\\t0');}"
"q.push({fail:function(m){st='failed';o.error=m;say('error');},run:function(b,f){then=f;body=b;st='transferringdata';"
"todo=[function(){say('start');},function(){if(body&&body.length){var d=body;body=null;say('data',{data:d.buffer});}else body=null;},"
"function(){st='finishedtransferringdata';say('stop');}];pump();}});return o;}"
"function wfilt(n,rest){var i=rest.indexOf('\\t'),rid=rest.slice(0,i),q=wfl[rid]||[],b=rest.slice(i+1);delete wfl[rid];"
"if(b==='!'){q.forEach(function(x){x.fail('Channel redirected or cancelled');});return;}"
"(function next(d){if(q.length){q.shift().run(d,next);return;}var at=0,M=3<<20;do{var p=d.subarray(at,at+M);at+=M;ch('G\\t'+n+'\\t'+(at<d.length?'0':'1')+p.toBase64());}while(at<d.length);})(Uint8Array.fromBase64(b));}"
"function cbp(p,cb){if(typeof cb==='function'){p.then(function(v){cb(v);},function(e){rt.lastError={message:String(e&&e.message||e)};try{cb(undefined);}finally{rt.lastError=undefined;}});return undefined;}return p;}"
/* Values cross as JSON; what structured clone keeps and JSON does not (Firefox's storage) travels
 * tagged: {"$fxc":"<type>","v":...}, an own "$fxc" of the caller included. */
"var U8=Uint8Array,TAG='$fxc';"
"function tag(k,v){v=this[k];if(typeof v==='bigint'){var b={v:String(v)};b[TAG]='BigInt';return b;}"
"if(v===null||typeof v!=='object')return v;var t,x;"
"if(v instanceof Date){t='Date';x=+v;}else if(v instanceof Map){t='Map';x=Array.from(v);}else if(v instanceof Set){t='Set';x=Array.from(v);}"
"else if(v instanceof ArrayBuffer){t='ArrayBuffer';x=new U8(v).toBase64();}"
"else if(ArrayBuffer.isView(v)){t=v instanceof DataView?'DataView':v[Symbol.toStringTag];x=new U8(v.buffer,v.byteOffset,v.byteLength).toBase64();}"
"else if(v instanceof RegExp){t='RegExp';x=[v.source,v.flags];}"
"else if(own.call(v,TAG)&&!raw.has(v)){t='Object';x=Object.keys(v).map(function(q){return[q,v[q]];});}else return v;"
"var o={v:x};o[TAG]=t;raw.add(o);return o;}"
"var raw=new WeakSet();"
"function untag(k,v){if(v===null||typeof v!=='object'||!own.call(v,TAG))return v;var x=v.v;switch(v[TAG]){"
"case 'BigInt':return BigInt(x);case 'Date':return new Date(x);case 'Map':return new Map(x);case 'Set':return new Set(x);"
"case 'RegExp':return new RegExp(x[0],x[1]);case 'ArrayBuffer':return U8.fromBase64(x).buffer;case 'DataView':return new DataView(U8.fromBase64(x).buffer);"
"case 'Object':var o={};x.forEach(function(e){o[e[0]]=e[1];});return o;"
"default:var C=/^(Big)?(Uint|Int|Float)\\d+(Clamped)?Array$/.test(v[TAG])&&globalThis[v[TAG]];return C?new C(U8.fromBase64(x).buffer):v;}}"
"function parse(s){return s.indexOf(TAG)<0?JSON.parse(s):JSON.parse(s,untag);}"
"function call(name,args,cb){var j;try{j=JSON.stringify([name,args],name.slice(0,8)==='storage.'?tag:undefined);}catch(e){return cbp(Promise.reject(e),cb);}"
"if(!ch)return cbp(Promise.reject(new Error(name+' is not available')),cb);"
"var n=ch(),p=new Promise(function(res,rej){pend[n]={res:res,rej:rej};});"
"if(!ch('a\\t'+n+'\\t'+j)){delete pend[n];p=Promise.reject(new Error(NOCONN));}return cbp(p,cb);}"
"function fn(name){return function(){var a=Array.prototype.slice.call(arguments),cb;if(typeof a[a.length-1]==='function')cb=a.pop();return call(name,a,cb);};}"
"function ns(pre,list,o){o=o||{};list.forEach(function(x){o[x]=fn(pre+'.'+x);});return o;}"
"function nop(v){return function(){var a=Array.prototype.slice.call(arguments);return done(v,typeof a[a.length-1]==='function'?a.pop():undefined);};}"
"function sarea(name){var a=ch?ns('storage.'+name,['get','set','remove','clear','getKeys','getBytesInUse','setAccessLevel']):area();a.onChanged=ev();return a;}"
"var rt={id:id,lastError:undefined,getManifest:function(){return locv(clone(m.manifest));},getURL:url,"
"sendMessage:function(){var a=Array.prototype.slice.call(arguments),cb;if(typeof a[a.length-1]==='function')cb=a.pop();"
"var msg=a.length>=3?a[1]:a[0];return ask('m','',msg,cb);},"
"connect:function(a,b){var info=(typeof a==='object'&&a!==null)?a:b;var nm=String(info&&info.name!==undefined?info.name:'');"
"if(!ch||bg){var z=mkport(-1,nm);delete ports[-1];pclosed(z,NOCONN);return z;}"
"var n=ch(),p=mkport(n,nm);if(!ch('o\\t'+n+'\\t'+JSON.stringify(nm))){delete ports[n];pclosed(p,NOCONN);}return p;},"
"onMessage:onMsg,onConnect:ev(),onInstalled:ev(),onStartup:ev(),onUpdateAvailable:ev(),onSuspend:ev(),reload:function(){},openOptionsPage:fn('runtime.openOptionsPage'),setUninstallURL:nop(undefined),"
"getBrowserInfo:nop({name:'Firefox',vendor:'Mozilla',version:'153.0',buildID:'20181001000000'}),getPlatformInfo:function(cb){return done({os:'linux',arch:'x86-64'},cb);}};"
"var api={runtime:rt,"
"i18n:{getMessage:gm,getUILanguage:function(){return 'en-US';},getAcceptLanguages:function(cb){return done(['en-US','en'],cb);}},"
"storage:{local:sarea('local'),sync:sarea('sync'),session:sarea('session'),managed:{get:nop({}),onChanged:ev()},onChanged:ev()},"
"permissions:ns('permissions',['getAll','contains','request','remove'],{onAdded:ev(),onRemoved:ev()}),"
"extension:{getURL:url,inIncognitoContext:false}};"
"if(bg||page){api.tabs={sendMessage:function(tab,msg){var a=Array.prototype.slice.call(arguments,2),cb;if(typeof a[a.length-1]==='function')cb=a.pop();"
"return ask('t',(Number(tab)>>>0)+'\\t',msg,cb);},"
"connect:function(tab,info){var nm=String(info&&info.name!==undefined?info.name:''),key=4503599627370496+ch(),p=mkport(key,nm);"
"if(!ch('o\\t'+key+'\\t'+(Number(tab)>>>0)+'\\t'+JSON.stringify(nm))){delete ports[key];pclosed(p,NOCONN);}return p;},onUpdated:ev(),onRemoved:ev(),onActivated:ev(),onCreated:ev(),onReplaced:ev(),onMoved:ev(),"
"query:fn('tabs.query'),get:fn('tabs.get'),update:fn('tabs.update'),reload:fn('tabs.reload'),create:fn('tabs.create'),goBack:fn('tabs.goBack'),goForward:fn('tabs.goForward'),TAB_ID_NONE:-1,"
"remove:function(t,cb){var l=Array.isArray(t)?t:[t];return cbp(Promise.all(l.map(function(i){return call('tabs.remove',[i]);})).then(function(){}),cb);},"
"duplicate:function(t,o,cb){if(typeof o==='function')cb=o;return cbp(call('tabs.get',[t]).then(function(x){return call('tabs.create',[{url:x.url}]);}),cb);},"
"highlight:function(q,cb){var l=[].concat(q&&q.tabs);return cbp(call('tabs.query',[{index:l[0]}]).then(function(r){if(!r.length)throw new Error('No tab at index: '+l[0]);return call('tabs.update',[r[0].id,{active:true}]);}).then(win),cb);},"
"move:function(t,p,cb){return cbp(Array.isArray(t)?Promise.all(t.map(function(i){return call('tabs.get',[i]);})):call('tabs.get',[t]),cb);},"
"getZoom:function(t,cb){return cbp(Promise.resolve(1),typeof t==='function'?t:cb);},setZoom:nop(undefined),discard:nop(undefined),"
"warmup:nop(undefined),hide:nop([]),show:nop(undefined),onHighlighted:ev(),onAttached:ev(),onDetached:ev(),onZoomChange:ev()};"
"api.scripting=ns('scripting',['registerContentScripts','getRegisteredContentScripts','unregisterContentScripts','updateContentScripts'],"
"{removeCSS:fn('scripting.removeCSS'),"
"executeScript:function(det,cb){var o={};try{o=Object.assign({},det);if(typeof o.func==='function'){var a=Array.isArray(o.args)?o.args:[];"
"o.code='('+String(o.func)+').apply(null,'+JSON.stringify(a)+');';}delete o.func;delete o.args;}catch(e){return cbp(Promise.reject(e),cb);}"
"return call('scripting.executeScript',[o],cb);},insertCSS:fn('scripting.insertCSS')});"
"function inj(css,rm){return function(tab,det,cb){if(typeof tab==='object'&&tab!==null){cb=det;det=tab;tab=undefined;}det=det||{};"
"function go(id){var t={tabId:id},o={target:t};if(det.allFrames)t.allFrames=true;else if(det.frameId)t.frameIds=[det.frameId];"
"if(css){if(det.code!==undefined)o.css=String(det.code);if(det.cssOrigin)o.origin=String(det.cssOrigin).toUpperCase();}else if(det.code!==undefined)o.code=String(det.code);"
"if(det.file!==undefined)o.files=[String(det.file)];return call(rm?'scripting.removeCSS':css?'scripting.insertCSS':'scripting.executeScript',[o]).then(function(r){if(!css&&r&&r[0]&&r[0].error!==undefined)throw new Error(r[0].error);"
"return css?undefined:(Array.isArray(r)?r.map(function(x){return x&&x.result;}):[]);});}"
"return cbp(typeof tab==='number'?go(tab):call('tabs.query',[{active:true}]).then(function(l){if(!l.length)throw new Error('No active tab');return go(l[0].id);}),cb);};}"
"if((m.manifest||{}).manifest_version===2){api.tabs.executeScript=inj(0);api.tabs.insertCSS=inj(1);api.tabs.removeCSS=inj(1,1);}"
"api.declarativeNetRequest=ns('declarativeNetRequest',['getEnabledRulesets','updateEnabledRulesets','getDynamicRules','updateDynamicRules',"
"'getSessionRules','updateSessionRules','getAvailableStaticRuleCount','getMatchedRules','setExtensionActionOptions','isRegexSupported'],"
"{DYNAMIC_RULESET_ID:'_dynamic',SESSION_RULESET_ID:'_session',MAX_NUMBER_OF_REGEX_RULES:1000,MAX_NUMBER_OF_ENABLED_STATIC_RULESETS:50,"
"MAX_NUMBER_OF_STATIC_RULESETS:100,MAX_NUMBER_OF_DYNAMIC_RULES:30000,MAX_NUMBER_OF_SESSION_RULES:5000,GUARANTEED_MINIMUM_STATIC_RULES:30000,"
"onRuleMatchedDebug:ev()});"
"var alarms=Object.create(null),onAlarm=ev(),aadd=onAlarm.addListener,al=[];"
"onAlarm.addListener=function(f){aadd(f);if(typeof f==='function'&&al.indexOf(f)<0)al.push(f);};"
"function aclear(n){var a=alarms[n];if(!a)return false;clearTimeout(a.t);delete alarms[n];return true;}"
"function arm(a){var d=Math.max(0,a.scheduledTime-Date.now());a.t=setTimeout(function(){"
"var info={name:a.name,scheduledTime:a.scheduledTime};if(a.periodInMinutes){info.periodInMinutes=a.periodInMinutes;a.scheduledTime=Date.now()+a.periodInMinutes*60000;arm(a);}else delete alarms[a.name];"
"al.slice().forEach(function(f){try{f(info);}catch(e){Promise.reject(e);}});},d);}"
"function aview(a){var o={name:a.name,scheduledTime:a.scheduledTime};if(a.periodInMinutes)o.periodInMinutes=a.periodInMinutes;return o;}"
"api.alarms={create:function(n,i,cb){if(typeof n==='object'&&n!==null){cb=i;i=n;n='';}n=String(n===undefined?'':n);i=i||{};aclear(n);"
"var p=+i.periodInMinutes||0,w=i.when!==undefined?+i.when:Date.now()+(i.delayInMinutes!==undefined?+i.delayInMinutes:p)*60000;"
"var a={name:n,scheduledTime:w,periodInMinutes:p>0?p:undefined};alarms[n]=a;arm(a);return done(undefined,cb);},"
"clear:function(n,cb){if(typeof n==='function'){cb=n;n='';}return done(aclear(String(n===undefined?'':n)),cb);},"
"clearAll:function(cb){Object.keys(alarms).forEach(aclear);return done(true,cb);},"
"get:function(n,cb){if(typeof n==='function'){cb=n;n='';}var a=alarms[String(n===undefined?'':n)];return done(a?aview(a):undefined,cb);},"
"getAll:function(cb){return done(Object.keys(alarms).map(function(k){return aview(alarms[k]);}),cb);},onAlarm:onAlarm};"
/* The button lives in the parent (spec/ext_action.md); an ImageData crosses as raw pixels. */
/* Paths are relative to the document that names them (Firefox: context.uri.resolve). */
"function rel(p){if(typeof p!=='string'||p==='')return p;try{return new URL(p,location.href).href;}catch(e){return p;}}"
"api.action=ns('action',['setTitle','getTitle','getPopup','setBadgeText','getBadgeText','setBadgeBackgroundColor','getBadgeBackgroundColor',"
"'setBadgeTextColor','getBadgeTextColor','enable','disable','isEnabled','show','hide'],{setPopup:function(det,cb){var o=Object.assign({},det);o.popup=rel(o.popup);return call('action.setPopup',[o],cb);},setIcon:function(det,cb){var o={},im,k;det=det||{};"
"try{if(det.tabId!==undefined&&det.tabId!==null)o.tabId=det.tabId;im=det.imageData;"
"if(im&&!im.data){k=Object.keys(im).map(Number).filter(function(n){return n>0;}).sort(function(a,b){return a-b;});im=im[k.filter(function(n){return n>=32;})[0]||k[k.length-1]];}"
"if(im&&im.data)o.rgba={w:im.width,h:im.height,data:new U8(im.data.buffer,im.data.byteOffset,im.data.byteLength).toBase64()};"
"else if(det.path){if(typeof det.path==='object'){o.path={};Object.keys(det.path).forEach(function(z){o.path[z]=rel(det.path[z]);});}else o.path=rel(det.path);}}catch(e){return cbp(Promise.reject(e),cb);}return call('action.setIcon',[o],cb);},"
"getUserSettings:nop({isOnToolbar:true}),openPopup:nop(undefined),onClicked:ev()});"
"api.browserAction=api.pageAction=api.action;"
"api.commands={getAll:nop([]),update:nop(undefined),reset:nop(undefined),onCommand:ev(),onChanged:ev()};"
"function has(p){var l=((m.manifest||{}).permissions||[]).concat((m.manifest||{}).optional_permissions||[]);return l.indexOf(p)>=0;}"
"function no(what){return function(){var a=Array.prototype.slice.call(arguments);return cbp(Promise.reject(new Error(what)),typeof a[a.length-1]==='function'?a.pop():undefined);};}"
"function enm(s){var o={};s.split(' ').forEach(function(v){o[v.toUpperCase().replace(/-/g,'_')]=v;});return o;}"
"function win(){return{id:1,focused:true,incognito:false,type:'normal',state:'normal',alwaysOnTop:false};}"
"function wq(){var a=Array.prototype.slice.call(arguments),cb=typeof a[a.length-1]==='function'?a.pop():undefined,q=a.pop();"
"return cbp(q&&q.populate?api.tabs.query({}).then(function(l){var w=win();w.tabs=l;return w;}):Promise.resolve(win()),cb);}"
"api.windows={get:wq,getCurrent:wq,getLastFocused:wq,getAll:function(q,cb){if(typeof q==='function'){cb=q;q=null;}return cbp(wq(q||{}).then(function(w){return[w];}),cb);},"
"create:function(p,cb){p=p||{};var u=Array.isArray(p.url)?p.url:[p.url];return cbp(Promise.all(u.map(function(x){return api.tabs.create(x===undefined?{}:{url:String(x)});})).then(win),cb);},"
"update:function(a,b,cb){return done(win(),cb);},remove:nop(undefined),WINDOW_ID_CURRENT:-2,WINDOW_ID_NONE:-1,onFocusChanged:ev(),onRemoved:ev(),onCreated:ev(),"
"WindowType:enm('normal popup panel app devtools'),WindowState:enm('normal minimized maximized fullscreen docked')};"
/* contextMenus (spec/ext_menu.md): the items live in the parent; only MV2's per-item onclick stays here. */
"var menuId=0,mclk={};function mprop(p,i){var q={},k;for(k in p)if(own.call(p,k)&&k!=='onclick')q[k]=p[k];if(typeof p.onclick==='function')mclk[i]=p.onclick;return q;}"
"if(has('contextMenus')||has('menus')){api.contextMenus=api.menus={create:function(p,cb){p=p||{};var i=p.id===undefined||p.id===null?++menuId:p.id,q=mprop(p,i);q.id=i;"
"call('menus.create',[q]).then(function(){if(typeof cb==='function')cb();},function(e){if(typeof cb!=='function'){console.error(String(e&&e.message||e));return;}"
"cbp(Promise.reject(e),cb);});return i;},"
"update:function(i,p,cb){return cbp(call('menus.update',[i,mprop(p||{},i)]),cb);},remove:function(i,cb){delete mclk[i];return cbp(call('menus.remove',[i]),cb);},"
"removeAll:function(cb){mclk={};return cbp(call('menus.removeAll',[]),cb);},refresh:nop(undefined),onClicked:ev(),onShown:ev(),onHidden:ev(),"
"ContextType:enm('all page frame selection link editable password image video audio launcher browser_action page_action action tab bookmark tools_menu'),"
"ItemType:enm('normal checkbox radio separator'),ACTION_MENU_TOP_LEVEL_LIMIT:6};"
"api.menus.onClicked.addListener(function(i,t){var f=mclk[i.menuItemId];if(f)f.call(null,i,t);});}"
"rt.PlatformOs=enm('mac win android cros linux openbsd');rt.PlatformArch={ARM:'arm',X86_32:'x86-32',X86_64:'x86-64'};rt.OnInstalledReason=enm('install update browser_update');"
"rt.PlatformNaclArch=enm('arm x86-32 x86-64');rt.RequestUpdateCheckStatus=enm('throttled no_update update_available');rt.requestUpdateCheck=nop({status:'no_update'});"
"rt.onMessageExternal=ev();rt.onConnectExternal=ev();rt.onUpdateAvailable=ev();rt.onSuspendCanceled=ev();rt.getContexts=nop([]);"
"rt.sendNativeMessage=no('No such native application');rt.connectNative=function(n){var z=mkport(-2,String(n));delete ports[-2];pclosed(z,'No such native application');return z;};"
"rt.getBackgroundPage=nop(bg?W0:null);api.extension.getBackgroundPage=function(){return bg?W0:null;};api.extension.getViews=function(q){var t=q&&q.type;return !t||(page&&t==='tab')?[W0]:[];};"
"api.extension.isAllowedIncognitoAccess=nop(false);api.extension.isAllowedFileSchemeAccess=nop(false);"
"api.tabs.getCurrent=function(cb){return cbp(call('tabs.getCurrent',[]).then(function(t){return t||undefined;}),cb);};api.tabs.getZoom=nop(1);api.tabs.setZoom=nop(undefined);api.tabs.detectLanguage=nop('und');api.tabs.captureVisibleTab=no('Missing activeTab permission');"
"api.tabs.highlight=api.tabs.move=api.tabs.duplicate=api.tabs.discard=nop(undefined);api.tabs.onZoomChange=ev();api.tabs.onHighlighted=ev();api.tabs.onAttached=ev();api.tabs.onDetached=ev();"
"api.tabs.TabStatus=enm('unloaded loading complete');api.scripting.ExecutionWorld={ISOLATED:'ISOLATED',MAIN:'MAIN',USER_SCRIPT:'USER_SCRIPT'};api.scripting.StyleOrigin={AUTHOR:'AUTHOR',USER:'USER'};"
"api.management={getSelf:nop({id:id,name:gm('extName')||String((m.manifest||{}).name||''),version:String((m.manifest||{}).version||''),type:'extension',enabled:true,installType:'normal',mayDisable:true}),"
"getAll:nop([]),uninstallSelf:no('not available'),onInstalled:ev(),onUninstalled:ev(),onEnabled:ev(),onDisabled:ev()};"
"api.idle={queryState:nop('active'),setDetectionInterval:nop(undefined),onStateChanged:ev(),IdleState:enm('active idle locked')};"
"api.theme={getCurrent:nop({colors:null,images:null,properties:null}),update:nop(undefined),reset:nop(undefined),onUpdated:ev()};"
"if(has('notifications')){var nn=0;api.notifications={create:function(i,o,cb){if(typeof i==='object'){cb=o;o=i;i='';}i=i?String(i):'n'+(++nn);o=o||{};"
"return cbp(call('notifications.create',[String(o.title||''),String(o.message||'')]).then(function(){return i;}),cb);},"
"clear:nop(true),getAll:nop({}),update:nop(false),getPermissionLevel:nop('granted'),onClicked:ev(),onButtonClicked:ev(),onClosed:ev(),onShown:ev(),"
"TemplateType:enm('basic image list progress'),PermissionLevel:enm('granted denied')};}"
/* A setting of the browser: its value is told, it is not the extension's to change. */
"function setting(v){return{get:function(d,cb){return done({value:v,levelOfControl:'not_controllable'},cb);},set:nop(false),clear:nop(false),onChange:ev()};}"
"if(has('privacy'))api.privacy={network:{networkPredictionEnabled:setting(false),peerConnectionEnabled:setting(false),webRTCIPHandlingPolicy:setting('disable_non_proxied_udp'),"
"httpsOnlyMode:setting('always'),globalPrivacyControl:setting(false),tlsVersionRestriction:setting({minimum:'TLSv1.3',maximum:'TLSv1.3'})},"
"services:{passwordSavingEnabled:setting(false),autofillEnabled:setting(false),autofillAddressEnabled:setting(false),autofillCreditCardEnabled:setting(false)},"
"websites:{thirdPartyCookiesAllowed:setting(false),hyperlinkAuditingEnabled:setting(false),referrersEnabled:setting(true),protectedContentEnabled:setting(false),"
"cookieConfig:setting({behavior:'reject_third_party',nonPersistentCookies:true}),firstPartyIsolate:setting(false),resistFingerprinting:setting(true),trackingProtectionMode:setting('always')},"
"IPHandlingPolicy:{DEFAULT:'default',DEFAULT_PUBLIC_AND_PRIVATE_INTERFACES:'default_public_and_private_interfaces',DEFAULT_PUBLIC_INTERFACE_ONLY:'default_public_interface_only',DISABLE_NON_PROXIED_UDP:'disable_non_proxied_udp',PROXY_ONLY:'proxy_only'}};"
"if(has('proxy'))api.proxy={settings:setting({proxyType:'none'}),onRequest:ev(),onError:ev()};"
"if(has('dns'))api.dns={resolve:no('dns.resolve is not available')};"
"if(has('downloads'))api.downloads={download:no('downloads.download is not available'),search:nop([]),erase:nop([]),cancel:nop(undefined),onCreated:ev(),onChanged:ev(),onErased:ev()};"
/* cookies live in memory per trusted host and are never handed out: an extension sees an empty jar */
"if(has('cookies'))api.cookies={get:nop(null),getAll:nop([]),set:nop(null),remove:nop(null),getAllCookieStores:nop([{id:'firefox-default',incognito:false,tabIds:[]}]),onChanged:ev(),"
"SameSiteStatus:enm('no_restriction lax strict unspecified'),OnChangedCause:enm('evicted expired explicit expired_overwrite overwrite')};"
"if((m.manifest||{}).omnibox)api.omnibox={setDefaultSuggestion:nop(undefined),onInputStarted:ev(),onInputChanged:ev(),onInputEntered:ev(),onInputCancelled:ev()};"
"function reg(user){return function(o,cb){var i='r-'+Date.now()+'-'+(++menuId),q=Object.assign({},o,{id:i});if(user)q.world='USER_SCRIPT';else delete q.world;"
"return cbp(call('contentScripts.register',[[q]]).then(function(){return{unregister:function(){return call('contentScripts.unregister',[{ids:[i]}]);}};}),cb);};}"
"var mf=m.manifest||{};if(mf.manifest_version===2){api.contentScripts={register:reg(0)};if(mf.user_scripts)api.userScripts={register:reg(1)};}"
"else if(has('userScripts'))api.userScripts=ns('userScripts',['register','update','unregister','getScripts'],{configureWorld:nop(undefined),"
"getWorldConfigurations:nop([]),resetWorldConfiguration:nop(undefined),ExecutionWorld:{MAIN:'MAIN',USER_SCRIPT:'USER_SCRIPT'}});"
"if(bg)setTimeout(function(){call('runtime.started',[]).then(function(r){"
"if(r)fire(rt.onInstalled,r);if(!r||r.reason!=='install')fire(rt.onStartup);},function(){});},0);"
"if((bg||page)&&ch&&((m.manifest||{}).permissions||[]).indexOf('webRequest')>=0){var wr={handlerBehaviorChanged:nop(undefined),"
"MAX_HANDLER_BEHAVIOR_CHANGED_CALLS_PER_10_MINUTES:20,ResourceType:{}};"
"['onBeforeRequest','onBeforeSendHeaders','onSendHeaders','onHeadersReceived','onBeforeRedirect','onResponseStarted','onCompleted','onErrorOccurred'].forEach(function(e){wr[e]=bg?wev(e):ev();});"
"wr.onAuthRequired=ev();if(m.manifest.permissions.indexOf('webRequestBlocking')>=0)wr.filterResponseData=wfilter;"
"['main_frame','sub_frame','stylesheet','script','image','imageset','font','object','xmlhttprequest','ping','beacon','csp_report','media','websocket','other']"
".forEach(function(t){wr.ResourceType[t.toUpperCase()]=t;});"
/* the names an extension tests for before it asks for a capability (Firefox's own set) */
"function opt(e,l){var o={};l.forEach(function(x){o[x.replace(/([A-Z])/g,'_$1').toUpperCase()]=x;});wr[e]=o;}"
"opt('OnBeforeRequestOptions',['blocking','requestBody']);opt('OnBeforeSendHeadersOptions',['blocking','requestHeaders']);opt('OnSendHeadersOptions',['requestHeaders']);"
"opt('OnHeadersReceivedOptions',['blocking','responseHeaders']);opt('OnAuthRequiredOptions',['responseHeaders','blocking','asyncBlocking']);opt('OnResponseStartedOptions',['responseHeaders']);"
"opt('OnBeforeRedirectOptions',['responseHeaders']);opt('OnCompletedOptions',['responseHeaders']);api.webRequest=wr;}"
"if(has('webNavigation'))api.webNavigation={onCommitted:ev(),onBeforeNavigate:ev(),onCompleted:ev(),onDOMContentLoaded:ev(),onCreatedNavigationTarget:ev(),onErrorOccurred:ev(),onHistoryStateUpdated:ev(),onReferenceFragmentUpdated:ev(),"
"onTabReplaced:ev(),getFrame:fn('webNavigation.getFrame'),getAllFrames:fn('webNavigation.getAllFrames'),"
"TransitionType:enm('link typed auto_bookmark auto_subframe manual_subframe generated start_page form_submit reload keyword keyword_generated')};"
"Promise.resolve().then(function(){});}"
"if(!bg&&!page&&(m.manifest||{}).user_scripts){var ob=ev();api.userScripts={onBeforeScript:ob};"
"Object.defineProperty(ob,'__begin',{value:function(g,md){fire(ob,{metadata:md,global:g,export:function(v){return v;},"
"defineGlobals:function(o){Object.defineProperties(g,Object.getOwnPropertyDescriptors(o));}});}});}"
"return api;}";

typedef struct sbuf { char *p; size_t n, cap; int bad; } sbuf;

static void sput(sbuf *s, const char *t, size_t l) {
    if (s->bad) return;
    if (l > WX_MAX_BUNDLE * 2 || s->n > WX_MAX_BUNDLE * 2 - l) { s->bad = 1; return; }
    if (s->n + l + 1 > s->cap) {
        size_t nc = s->cap ? s->cap : 4096;
        while (nc < s->n + l + 1) nc *= 2;
        char *q = (char *)realloc(s->p, nc);
        if (q == NULL) { s->bad = 1; return; }
        s->p = q;
        s->cap = nc;
    }
    memcpy(s->p + s->n, t, l);
    s->n += l;
    s->p[s->n] = '\0';
}

#define SLIT(s, lit) sput((s), (lit), sizeof(lit) - 1)

static int ident_ok(const char *c) {
    if (c == NULL || *c == '\0' || strlen(c) > 64) return 0;
    for (const char *p = c; *p; ++p)
        if (!((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z') || *p == '_'
              || (p != c && *p >= '0' && *p <= '9')))
            return 0;
    return 1;
}

/* The isolated world of a content script, run in its own realm (js_world_open) with the page's global
 * as __page: the world's built-ins are its own, the platform's names are taken from the page before
 * any page script ran, and what the extension defines stays here. A function of this realm handed to
 * page code leads (through .constructor) to the PAGE's Function, never to this global. */
static const char WX_WORLD[] =
"function(P){var W=globalThis,Q=W.__clean||P,D=Object.getOwnPropertyDescriptor,def=Object.defineProperty,own=Object.prototype.hasOwnProperty,"
"ord=Function.prototype[Symbol.hasInstance],bind=Function.prototype.bind,PF=Q.Function,OP=Q.Object.prototype,co=Q.console,err=co.error;"
"delete W.__page;delete W.__clean;"
"function put(k,v){def(W,k,{value:v,writable:true,configurable:true,enumerable:true});}"
"function live(k,g,s){def(W,k,{configurable:true,enumerable:true,get:g,set:s||function(v){put(k,v);}});}"
"for(var o=P;o&&o!==OP;o=Object.getPrototypeOf(o))(function(o){Object.getOwnPropertyNames(o).forEach(function(k){"
"if(k.slice(0,2)==='__'||k==='constructor'||own.call(W,k))return;var d=D(o,k);if(!d)return;"
"var shared=k.slice(0,2)==='on'||k==='name'||k==='location'||k==='status';"
"if(d.get)live(k,function(){return d.get.call(P);},shared&&function(v){P[k]=v;});"
"else if(shared)live(k,function(){return P[k];},function(v){P[k]=v;});"
"else if(typeof d.value==='function')put(k,/^[A-Z]/.test(k)?d.value:bind.call(d.value,P));"
"else if(typeof d.value==='object'&&d.value!==null)put(k,d.value);"
"else live(k,function(){return P[k];});});})(o===P?Q:o);"
/* Firefox's names for the page's side of the fence: the realm is shared by reference here */
"put('wrappedJSObject',P);put('cloneInto',function cloneInto(v){return v;});"
"put('exportFunction',function exportFunction(f,t,o){if(o&&o.defineAs!==undefined)t[o.defineAs]=f;return f;});"
"['window','self','frames'].forEach(function(k){def(W,k,{configurable:true,enumerable:true,get:function(){return W;},set:function(){}});});"
"['top','parent'].forEach(function(k){def(W,k,{configurable:true,enumerable:true,get:function(){return P[k]===P?W:P[k];},set:function(){}});});"
/* objects of the page's realm are what the extension expects them to be */
"['Object','Function','Array','Promise','Error','TypeError','Date','RegExp','Map','Set','ArrayBuffer','Uint8Array'].forEach(function(k){"
"var c=W[k],pc=Q[k];def(c,Symbol.hasInstance,{value:function(v){if(this!==c)return ord.call(this,v);"
"return ord.call(c,v)||ord.call(pc,v)||(k==='Object'&&v!==null&&(typeof v==='object'||typeof v==='function'));}});});"
"[function(){},function*(){},async function(){},async function*(){}].forEach(function(f){"
"def(Object.getPrototypeOf(f),'constructor',{value:PF,configurable:true});});"
"def(Date,'now',{value:Q.Date.now,writable:true,configurable:true});"
/* a message the page (or this world) posted to its own window comes from `window` */
"var add=W.addEventListener,rem=W.removeEventListener,ME=Q.MessageEvent,wrap=new WeakMap();"
"function mine(f){var w=wrap.get(f);if(!w){w=function(e){var e0=e;if(e.source===P){var n=new ME('message',{data:e.data,origin:e.origin,ports:e.ports});"
"def(n,'source',{value:W});e=new Proxy(n,{get:function(t,k){if(k==='isTrusted')return e0.isTrusted;var v=t[k];return typeof v==='function'?bind.call(v,t):v;}});}"
"return typeof f==='function'?f.call(W,e):f.handleEvent(e);};wrap.set(f,w);}return w;}"
"function m(t,f){return String(t)==='message'&&f!==null&&(typeof f==='object'||typeof f==='function');}"
"put('addEventListener',function addEventListener(t,f,o){return add(t,m(t,f)?mine(f):f,o);});"
"put('removeEventListener',function removeEventListener(t,f,o){return rem(t,m(t,f)?mine(f):f,o);});"
"def(W,'__onUnhandledRejection',{value:function(p,r){var s=r&&r.stack?String(r.stack):'';"
"if(r&&r.message!==undefined&&s.indexOf(String(r.message))<0)s=String(r.name||'Error')+': '+r.message+'\\n'+s;"
"err.call(co,'Uncaught (in promise) '+(s||String(r)));}});}";

char *wx_js_world(const wx_item *meta, const char *chan, size_t *len) {
    if (len) *len = 0;
    if (meta == NULL || meta->kind != WX_ITEM_META || (chan != NULL && !ident_ok(chan))) return NULL;
    sbuf s = { NULL, 0, 0, 0 };
    SLIT(&s, "(function(){var P=__page,ch=null;");
    if (chan != NULL) {   /* taken and deleted: the page never sees the channel */
        SLIT(&s, "ch=P.");
        sput(&s, chan, strlen(chan));
        SLIT(&s, ";delete P.");
        sput(&s, chan, strlen(chan));
        SLIT(&s, ";");
    }
    SLIT(&s, "(");
    sput(&s, WX_WORLD, sizeof WX_WORLD - 1);
    SLIT(&s, ")(P);var api=(");
    sput(&s, WX_FACTORY, sizeof WX_FACTORY - 1);
    SLIT(&s, ")(");
    sput(&s, meta->data, meta->len);
    SLIT(&s, ",ch,0);['browser','chrome'].forEach(function(k){Object.defineProperty(globalThis,k,"
             "{value:api,writable:true,configurable:true,enumerable:true});});})();");
    if (s.bad) { free(s.p); return NULL; }
    if (len) *len = s.n;
    return s.p;
}

char *wx_js_user_world(size_t *len) {
    if (len) *len = 0;
    sbuf s = { NULL, 0, 0, 0 };
    SLIT(&s, "(function(){var P=__page;(");
    sput(&s, WX_WORLD, sizeof WX_WORLD - 1);
    SLIT(&s, ")(P);})();");
    if (s.bad) { free(s.p); return NULL; }
    if (len) *len = s.n;
    return s.p;
}

char *wx_js_user_begin(const char *metadata, size_t mlen, size_t *len) {
    if (len) *len = 0;
    if (metadata == NULL || mlen == 0) return NULL;
    sbuf s = { NULL, 0, 0, 0 };
    SLIT(&s, "(function(){var g=globalThis." WX_USER_GLOBAL ";delete globalThis." WX_USER_GLOBAL ";"
             "var u=browser.userScripts,e=u&&u.onBeforeScript;if(e)e.__begin(g,(");
    sput(&s, metadata, mlen);
    SLIT(&s, "));})();");
    if (s.bad) { free(s.p); return NULL; }
    if (len) *len = s.n;
    return s.p;
}

char *wx_js_inject_main(const char *chan, uint64_t id, const char *json, size_t jlen, size_t *len) {
    if (len) *len = 0;
    if (chan == NULL || !ident_ok(chan) || json == NULL || jlen == 0) return NULL;
    char n[32];
    int nl = snprintf(n, sizeof n, ",%llu,(", (unsigned long long)id);
    if (nl < 0 || (size_t)nl >= sizeof n) return NULL;
    sbuf s = { NULL, 0, 0, 0 };
    SLIT(&s, "(function(){var ch=globalThis.");
    sput(&s, chan, strlen(chan));
    SLIT(&s, ";delete globalThis.");
    sput(&s, chan, strlen(chan));
    SLIT(&s, ";(" WX_RUN_INJECTION ")(ch");
    sput(&s, n, (size_t)nl);
    sput(&s, json, jlen);
    SLIT(&s, ").code);})();");
    if (s.bad) { free(s.p); return NULL; }
    if (len) *len = s.n;
    return s.p;
}

char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at,
                       const char *chan, size_t *len) {
    if (len) *len = 0;
    if (items == NULL || (chan != NULL && !ident_ok(chan))) return NULL;
    if (run_at != WX_RUN_BG && run_at != WX_RUN_PAGE) return NULL;   /* a content script: wx_js_world */
    const wx_item *meta = NULL;
    size_t js = 0;
    for (size_t i = 0; i < n; ++i) {
        if (items[i].ext != ext) continue;
        if (items[i].kind == WX_ITEM_META) meta = &items[i];
        else if (items[i].kind == WX_ITEM_JS && items[i].run_at == run_at) ++js;
    }
    if (meta == NULL || js == 0) return NULL;
    sbuf s = { NULL, 0, 0, 0 };
    SLIT(&s, "(function(){var __freedomCh=");
    if (chan != NULL) {
        /* captured and deleted before anything else runs: the page never sees the channel */
        sput(&s, chan, strlen(chan));
        SLIT(&s, ";delete ");
        sput(&s, chan, strlen(chan));
        SLIT(&s, ";");
    } else {
        SLIT(&s, "null;");
    }
    SLIT(&s, "var __freedomWx=(");
    sput(&s, WX_FACTORY, sizeof WX_FACTORY - 1);
    SLIT(&s, ")(");
    sput(&s, meta->data, meta->len);
    if (run_at == WX_RUN_BG) SLIT(&s, ",__freedomCh,1);");
    else SLIT(&s, ",__freedomCh,2);");
    SLIT(&s, "__freedomCh=null;['browser','chrome'].forEach(function(k){Object.defineProperty(globalThis,k,"
             "{value:__freedomWx,writable:true,configurable:true,enumerable:true});});})();\n");
    if (s.bad) { free(s.p); return NULL; }
    if (len) *len = s.n;
    return s.p;
}
