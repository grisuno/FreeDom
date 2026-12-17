#include "webext.h"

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
 * 0 ok (absent key = empty list), -1 the entry must be dropped. */
static int read_list(const jsl_doc *d, int obj, const char *key, int path_mode, wx_list *l) {
    int a = jsl_get(d, obj, key);
    if (a < 0) return 0;
    if (jsl_type_of(d, a) != JSL_ARRAY) return -1;
    size_t n = jsl_len(d, a);
    if (n > (path_mode ? WX_MAX_FILES : WX_MAX_PATTERNS)) return -1;
    if (n == 0) return 0;
    l->v = (char **)calloc(n, sizeof *l->v);
    if (l->v == NULL) return -1;
    for (size_t i = 0; i < n; ++i) {
        size_t sl = 0;
        const char *s = jsl_str(d, jsl_at(d, a, i), &sl);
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
}

static int read_cscript(const jsl_doc *d, int o, wx_cscript *c) {
    memset(c, 0, sizeof *c);
    c->run_at = WX_RUN_IDLE;
    if (jsl_type_of(d, o) != JSL_OBJECT) return -1;
    if (read_list(d, o, "matches", 0, &c->matches) != 0 || c->matches.n == 0
     || read_list(d, o, "exclude_matches", 0, &c->exclude_matches) != 0
     || read_list(d, o, "include_globs", 0, &c->include_globs) != 0
     || read_list(d, o, "exclude_globs", 0, &c->exclude_globs) != 0
     || read_list(d, o, "css", 1, &c->css) != 0
     || read_list(d, o, "js", 1, &c->js) != 0
     || (c->css.n == 0 && c->js.n == 0)) { cscript_free(c); return -1; }
    const char *ra = jsl_get_str(d, o, "run_at");
    if (ra != NULL) {
        if (strcmp(ra, "document_start") == 0) c->run_at = WX_RUN_START;
        else if (strcmp(ra, "document_end") == 0) c->run_at = WX_RUN_END;
        else if (strcmp(ra, "document_idle") == 0) c->run_at = WX_RUN_IDLE;
        else { cscript_free(c); return -1; }
    }
    c->all_frames = jsl_type_of(d, jsl_get(d, o, "all_frames")) == JSL_TRUE;
    return 0;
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
    free(m->popup);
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
static int read_bg(const jsl_doc *d, int root, wx_list *l, int *module) {
    int b = jsl_get(d, root, "background");
    if (jsl_type_of(d, b) != JSL_OBJECT) return 0;
    const char *type = jsl_get_str(d, b, "type");
    *module = type != NULL && strcmp(type, "module") == 0;
    if (type != NULL && strcmp(type, "classic") != 0 && !*module) return 0;
    if (jsl_get(d, b, "scripts") >= 0) {
        if (read_list(d, b, "scripts", 1, l) != 0) list_free(l);
        return 0;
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

static int read_pages(const jsl_doc *d, int root, wx_manifest *m) {
    static const char *const actions[] = { "action", "browser_action", "page_action" };
    int oom = 0;
    for (size_t i = 0; i < 3 && m->popup == NULL && !oom; ++i) {
        int a = jsl_get(d, root, actions[i]);
        if (jsl_type_of(d, a) == JSL_OBJECT) m->popup = page_path(d, a, "default_popup", &oom);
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
    out->name = text_field(d, r, "name");
    out->version = text_field(d, r, "version");
    if (out->name == NULL || out->version == NULL) { st = WX_ERR_SHAPE; goto done; }
    out->description = text_field(d, r, "description");
    out->default_locale = text_field(d, r, "default_locale");
    const char *gid = gecko_id(d, r);
    out->id = gid ? sanitized_id(gid, 1) : sanitized_id(fallback_id, 0);
    if (out->id == NULL) { st = WX_ERR_SHAPE; goto done; }
    int cs = jsl_get(d, r, "content_scripts");
    size_t n = jsl_type_of(d, cs) == JSL_ARRAY ? jsl_len(d, cs) : 0;
    if (n > WX_MAX_SCRIPTS) n = WX_MAX_SCRIPTS;
    if (n > 0) {
        out->scripts = (wx_cscript *)calloc(n, sizeof *out->scripts);
        if (out->scripts == NULL) { st = WX_ERR_OOM; goto done; }
        for (size_t i = 0; i < n; ++i)
            if (read_cscript(d, jsl_at(d, cs, i), &out->scripts[out->n_scripts]) == 0) out->n_scripts++;
    }
    if (read_dnr(d, r, out) != 0 || read_bg(d, r, &out->bg_scripts, &out->bg_module) != 0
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
    if (kind < WX_ITEM_CSS || kind > WX_ITEM_META || run_at > WX_RUN_PAGE) return -1;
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
    if (c == 0 || c > WX_MAX_ITEMS || c > cap) return -1;
    size_t off = WX_HDR;
    for (uint32_t i = 0; i < c; ++i) {
        if (n - off < WX_ITEM_HDR) return -1;
        const uint8_t *h = p + off;
        uint32_t len = rd32(h + 4);
        if (h[0] < WX_ITEM_CSS || h[0] > WX_ITEM_META || h[1] > WX_RUN_PAGE) return -1;
        if (len > n - off - WX_ITEM_HDR) return -1;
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
    }
    if (count) *count = c;
    return 0;
}

/* --- the worker's program --- */

/* The browser/chrome object of one extension, from its META (spec/webext.md section 6). */
static const char WX_FACTORY[] =
"function(m,ch,bg){var page=bg===2;if(page)bg=0;"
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
"var evs=[];"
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
"if(r===true)keep=true;else if(r&&typeof r.then==='function'){keep=true;r.then(reply,function(){if(!done){done=true;ch(no+'\\t'+n+'\\t1');}});}});"
"if(!done&&!keep){done=true;ch(no+'\\t'+n+'\\t1');}}"
"if(ch)ch(function(s){s=String(s);var a=s.indexOf('\\t',2),k=s.charAt(0),n=+s.slice(2,a),rest=s.slice(a+1);"
"if(a<0||!(n>=0))return false;"
"if(k==='e'&&!bg){var o;try{o=JSON.parse(rest);}catch(e){return false;}var code=String(o&&o.code);"
"if(o&&o.css===2)return true;if(o&&o.css){try{var sh=new CSSStyleSheet();sh.replaceSync(code);document.adoptedStyleSheets=document.adoptedStyleSheets.concat([sh]);}catch(e){Promise.reject(e);}}"
"else{try{(new Function('browser','chrome',code))(api,api);}catch(e){Promise.reject(e);}}return true;}"
"if(k==='c'){var co;try{co=JSON.parse(rest);}catch(e){return false;}var st=api.storage,ar=co&&st[co.area];"
"if(!ar||typeof co.changes!=='object')return false;fire(st.onChanged,co.changes,co.area);fire(ar.onChanged,co.changes);return true;}"
"if(k==='p'){var pp=ports[n];if(!pp)return false;var pm;try{pm=JSON.parse(rest);}catch(e){return false;}fire(pp.onMessage,pm,pp);return true;}"
"if(k==='d'){var pd=ports[n];if(!pd)return false;delete ports[n];pclosed(pd,null);return true;}"
"if(k==='o'){var t2=rest.indexOf('\\t'),so,nm;if(t2<0)return false;try{so=JSON.parse(rest.slice(0,t2));nm=JSON.parse(rest.slice(t2+1));}catch(e){return false;}"
"if(ports[n])return false;var sd={id:id};if(bg){sd.url=so.url;sd.tab=so.tab;sd.frameId=so.frameId;try{sd.origin=xorig(so.url);}catch(e){}}"
"var po=mkport(n,String(nm),sd);if(!rt.onConnect.hasListeners()){po.disconnect();return true;}fire(rt.onConnect,po);return true;}"
"if(k==='b'||k==='B'){var c=pend[n];if(!c)return false;delete pend[n];var w;try{w=JSON.parse(rest);}catch(e){w=null;}"
"if(k==='B')c.rej(new Error(String(w)));else c.res(w===null?undefined:w);return true;}"
"if(k==='r'||k==='x'){var q=pend[n];if(!q)return false;delete pend[n];"
"if(k==='x'){if(rest==='1')q.res(undefined);else q.rej(new Error(NOCONN));return true;}"
"var v;try{v=JSON.parse(rest);}catch(e){v=undefined;}q.res(v);return true;}"
"if((bg&&k==='m')||(!bg&&k==='t')){if(lis.length===0)return false;var snd={id:id},msg;"
"try{if(bg){var t=rest.indexOf('\\t');var o=JSON.parse(rest.slice(0,t));snd.url=o.url;snd.tab=o.tab;snd.frameId=o.frameId;"
"try{snd.origin=xorig(o.url);}catch(e){}msg=JSON.parse(rest.slice(t+1));}else msg=JSON.parse(rest);}catch(e){return false;}"
"dispatch(k,n,msg,snd);return true;}"
"return false;});"
"function cbp(p,cb){if(typeof cb==='function'){p.then(function(v){cb(v);},function(e){rt.lastError={message:String(e&&e.message||e)};try{cb(undefined);}finally{rt.lastError=undefined;}});return undefined;}return p;}"
"function call(name,args,cb){var j;try{j=JSON.stringify([name,args]);}catch(e){return cbp(Promise.reject(e),cb);}"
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
"onMessage:onMsg,onConnect:ev(),onInstalled:ev(),onStartup:ev(),reload:function(){},openOptionsPage:fn('runtime.openOptionsPage'),setUninstallURL:nop(undefined),"
"getPlatformInfo:function(cb){return done({os:'linux',arch:'x86-64'},cb);}};"
"var api={runtime:rt,"
"i18n:{getMessage:gm,getUILanguage:function(){return 'en-US';},getAcceptLanguages:function(cb){return done(['en-US','en'],cb);}},"
"storage:{local:sarea('local'),sync:sarea('sync'),session:sarea('session'),managed:{get:nop({}),onChanged:ev()},onChanged:ev()},"
"permissions:ns('permissions',['getAll','contains','request','remove'],{onAdded:ev(),onRemoved:ev()}),"
"extension:{getURL:url,inIncognitoContext:false}};"
"if(bg||page){api.tabs={sendMessage:function(tab,msg){var a=Array.prototype.slice.call(arguments,2),cb;if(typeof a[a.length-1]==='function')cb=a.pop();"
"return ask('t',(Number(tab)>>>0)+'\\t',msg,cb);},"
"connect:function(tab,info){var nm=String(info&&info.name!==undefined?info.name:''),key=4503599627370496+ch(),p=mkport(key,nm);"
"if(!ch('o\\t'+key+'\\t'+(Number(tab)>>>0)+'\\t'+JSON.stringify(nm))){delete ports[key];pclosed(p,NOCONN);}return p;},onUpdated:ev(),onRemoved:ev(),onActivated:ev(),onCreated:ev(),"
"query:fn('tabs.query'),get:fn('tabs.get'),update:fn('tabs.update'),reload:fn('tabs.reload'),create:fn('tabs.create'),remove:fn('tabs.remove'),TAB_ID_NONE:-1};"
"api.scripting=ns('scripting',['registerContentScripts','getRegisteredContentScripts','unregisterContentScripts','updateContentScripts'],"
"{removeCSS:nop(undefined),"
"executeScript:function(det,cb){var o={};try{o=Object.assign({},det);if(typeof o.func==='function'){var a=Array.isArray(o.args)?o.args:[];"
"o.code='('+String(o.func)+').apply(null,'+JSON.stringify(a)+');';}delete o.func;delete o.args;}catch(e){return cbp(Promise.reject(e),cb);}"
"return call('scripting.executeScript',[o],cb);},insertCSS:fn('scripting.insertCSS')});"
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
"api.action={setIcon:nop(undefined),setBadgeText:nop(undefined),getBadgeText:nop(''),setBadgeBackgroundColor:nop(undefined),"
"setBadgeTextColor:nop(undefined),setTitle:nop(undefined),getTitle:nop(''),setPopup:nop(undefined),enable:nop(undefined),disable:nop(undefined),onClicked:ev()};"
"api.browserAction=api.action;"
"api.commands={getAll:nop([]),onCommand:ev()};"
"api.windows={create:nop(undefined),getAll:nop([]),getCurrent:nop({id:1,focused:true}),update:nop(undefined),WINDOW_ID_CURRENT:-2,onFocusChanged:ev(),onRemoved:ev()};"
"api.contextMenus=api.menus={create:nop(undefined),removeAll:nop(undefined),remove:nop(undefined),update:nop(undefined),onClicked:ev()};"
"api.webNavigation={onCommitted:ev(),onBeforeNavigate:ev(),onCompleted:ev(),onDOMContentLoaded:ev()};"
"Promise.resolve().then(function(){});}"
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

char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at,
                       const char *chan, size_t *len) {
    if (len) *len = 0;
    if (items == NULL || (chan != NULL && !ident_ok(chan))) return NULL;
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
    else if (run_at == WX_RUN_PAGE) SLIT(&s, ",__freedomCh,2);");
    else SLIT(&s, ",__freedomCh,0);");
    SLIT(&s, "__freedomCh=null;(function(browser,chrome){\n");
    for (size_t i = 0; i < n; ++i) {
        if (items[i].ext != ext || items[i].kind != WX_ITEM_JS || items[i].run_at != run_at) continue;
        sput(&s, items[i].data, items[i].len);
        SLIT(&s, "\n;\n");
    }
    SLIT(&s, "}).call(window,__freedomWx,__freedomWx);})();\n");
    if (s.bad) { free(s.p); return NULL; }
    if (len) *len = s.n;
    return s.p;
}

char *wx_js_program(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at, size_t *len) {
    return wx_js_program_ch(items, n, ext, run_at, NULL, len);
}
