/* ext_menu (xu_) -- contextMenus items of an extension. spec/ext_menu.md. */
#include "ext_menu.h"

#include <stdlib.h>
#include <string.h>

#include "ext_buf.h"
#include "webext.h"

typedef struct xu_list { char **v; size_t n; } xu_list;

typedef struct xu_item {
    char    *id, *parent;       /* JSON text of the id: "\"a\"" or "3"; parent NULL = top */
    char    *title;
    xu_type  type;
    unsigned contexts;
    xu_list  doc, target;
    int      checked, enabled, visible;
} xu_item;

struct xu_menu { xu_item *v; size_t n, cap; };

static const struct { const char *name; unsigned bit; } CONTEXTS[] = {
    { "all", XU_ALL }, { "page", XU_PAGE }, { "selection", XU_SELECTION }, { "link", XU_LINK },
    { "editable", XU_EDITABLE }, { "image", XU_IMAGE }, { "video", XU_VIDEO }, { "audio", XU_AUDIO },
    { "frame", XU_FRAME }, { "action", XU_ACTION }, { "browser_action", XU_ACTION },
    { "page_action", XU_ACTION }, { "password", XU_PASSWORD }, { "launcher", XU_OTHER },
    { "tab", XU_OTHER }, { "bookmark", XU_OTHER }, { "tools_menu", XU_OTHER },
};
static const char *const TYPES[] = { "normal", "checkbox", "radio", "separator" };

static char *dup_n(const char *s, size_t n) {
    if (n == (size_t)-1) return NULL;
    char *c = (char *)malloc(n + 1);
    if (c != NULL) { memcpy(c, s, n); c[n] = '\0'; }
    return c;
}

static void list_free(xu_list *l) {
    for (size_t i = 0; i < l->n; ++i) free(l->v[i]);
    free(l->v);
    memset(l, 0, sizeof *l);
}

static void item_free(xu_item *t) {
    free(t->id);
    free(t->parent);
    free(t->title);
    list_free(&t->doc);
    list_free(&t->target);
    memset(t, 0, sizeof *t);
}

xu_menu *xu_new(void) { return (xu_menu *)calloc(1, sizeof(xu_menu)); }

void xu_clear(xu_menu *m) {
    if (m == NULL) return;
    for (size_t i = 0; i < m->n; ++i) item_free(&m->v[i]);
    m->n = 0;
}

void xu_free(xu_menu *m) {
    if (m == NULL) return;
    xu_clear(m);
    free(m->v);
    free(m);
}

static size_t find(const xu_menu *m, const char *id) {
    for (size_t i = 0; m != NULL && id != NULL && i < m->n; ++i)
        if (strcmp(m->v[i].id, id) == 0) return i;
    return (size_t)-1;
}

/* An id as JSON text; NULL when it is neither text nor a number that fits. */
static char *id_of(const jsl_doc *d, int node) {
    jsl_type t = jsl_type_of(d, node);
    if (t != JSL_STRING && t != JSL_NUMBER) return NULL;
    size_t n = 0;
    char *s = jsl_write(d, node, &n);
    /* A number past a double is written as null, which would name every such item. */
    if (s != NULL && (strcmp(s, "null") == 0 || n == 0 || n >= XU_ID_MAX || strlen(s) != n)) { free(s); s = NULL; }
    return s;
}

static int patterns(const jsl_doc *d, int node, xu_list *out) {
    size_t n = jsl_len(d, node);
    if (jsl_type_of(d, node) != JSL_ARRAY || n > XU_MAX_PATTERNS) return -1;
    if (n == 0) return 0;
    out->v = (char **)calloc(n, sizeof *out->v);
    if (out->v == NULL) return -1;
    for (int c = jsl_first(d, node); c >= 0; c = jsl_next(d, c)) {
        size_t l = 0;
        const char *s = jsl_str(d, c, &l);
        if (s == NULL || strlen(s) != l || (out->v[out->n] = dup_n(s, l)) == NULL) return -1;
        ++out->n;
    }
    return 0;
}

static int given(const jsl_doc *d, int node) {
    return node >= 0 && jsl_type_of(d, node) != JSL_NULL;
}

static int truth(const jsl_doc *d, int node, int *out) {
    if (!given(d, node)) return 0;
    jsl_type t = jsl_type_of(d, node);
    if (t != JSL_TRUE && t != JSL_FALSE) return -1;
    *out = t == JSL_TRUE;
    return 0;
}

/* The properties given in props, over what t already says. The menu is only read. */
static const char *fill(const xu_menu *m, xu_item *t, const jsl_doc *d, int props) {
    int k = jsl_get(d, props, "type");
    if (given(d, k)) {
        const char *s = jsl_str(d, k, NULL);
        size_t i = 0;
        while (s != NULL && i < 4 && strcmp(s, TYPES[i]) != 0) ++i;
        if (s == NULL || i == 4) return "contextMenus: unknown type";
        t->type = (xu_type)i;
    }
    if (given(d, k = jsl_get(d, props, "title"))) {
        size_t l = 0;
        const char *s = jsl_str(d, k, &l);
        if (s == NULL) return "contextMenus: title must be a string";
        l = strlen(s);
        if (l > XU_TITLE_MAX) for (l = XU_TITLE_MAX; l > 0 && ((unsigned char)s[l] & 0xC0u) == 0x80u;) --l;
        free(t->title);
        if ((t->title = dup_n(s, l)) == NULL) return "contextMenus: out of memory";
    }
    if (given(d, k = jsl_get(d, props, "contexts"))) {
        t->contexts = 0;
        if (jsl_type_of(d, k) != JSL_ARRAY || jsl_len(d, k) == 0) return "contextMenus: contexts must be a list";
        for (int c = jsl_first(d, k); c >= 0; c = jsl_next(d, c)) {
            const char *s = jsl_str(d, c, NULL);
            size_t i = 0, n = sizeof CONTEXTS / sizeof *CONTEXTS;
            while (s != NULL && i < n && strcmp(s, CONTEXTS[i].name) != 0) ++i;
            if (s == NULL || i == n) return "contextMenus: unknown context";
            t->contexts |= CONTEXTS[i].bit;
        }
    }
    if (given(d, k = jsl_get(d, props, "documentUrlPatterns"))) {
        list_free(&t->doc);
        if (patterns(d, k, &t->doc) != 0) return "contextMenus: bad documentUrlPatterns";
    }
    if (given(d, k = jsl_get(d, props, "targetUrlPatterns"))) {
        list_free(&t->target);
        if (patterns(d, k, &t->target) != 0) return "contextMenus: bad targetUrlPatterns";
    }
    if (truth(d, jsl_get(d, props, "checked"), &t->checked) != 0 || truth(d, jsl_get(d, props, "enabled"), &t->enabled) != 0
        || truth(d, jsl_get(d, props, "visible"), &t->visible) != 0) return "contextMenus: a flag must be true or false";
    if (given(d, k = jsl_get(d, props, "parentId"))) {
        char *p = id_of(d, k);
        size_t at = find(m, p), depth = 1;
        const char *bad = NULL;
        if (at == (size_t)-1 || m->v[at].type == XU_SEPARATOR) bad = "contextMenus: cannot find the parent item";
        for (size_t up = at; bad == NULL && up != (size_t)-1; up = find(m, m->v[up].parent), ++depth)
            if (depth >= XU_MAX_DEPTH || strcmp(m->v[up].id, t->id) == 0) bad = "contextMenus: the parent cannot hold it";
        if (bad != NULL) { free(p); return bad; }
        free(t->parent);
        t->parent = p;
    }
    if (t->type != XU_SEPARATOR && (t->title == NULL || t->title[0] == '\0')) return "contextMenus: title is required";
    return NULL;
}

static int same_parent(const xu_item *a, const xu_item *b) {
    if (a->parent == NULL || b->parent == NULL) return a->parent == b->parent;
    return strcmp(a->parent, b->parent) == 0;
}

/* The radio items around at that are one choice: siblings with no other kind of sibling between. */
static void uncheck_group(xu_menu *m, size_t at) {
    for (int dir = -1; dir <= 1; dir += 2)
        for (size_t i = at + (size_t)dir; i < m->n; i += (size_t)dir) {
            if (!same_parent(&m->v[i], &m->v[at])) continue;
            if (m->v[i].type != XU_RADIO) break;
            m->v[i].checked = 0;
        }
}

int xu_create(xu_menu *m, const jsl_doc *d, int props, const char **why) {
    if (jsl_type_of(d, props) != JSL_OBJECT) { *why = "contextMenus: the item must be an object"; return -1; }
    if (m->n >= XU_MAX_ITEMS) { *why = "contextMenus: too many items"; return -1; }
    xu_item t = { .contexts = XU_PAGE, .enabled = 1, .visible = 1 };
    t.id = id_of(d, jsl_get(d, props, "id"));
    *why = t.id == NULL ? "contextMenus: the item needs an id"
         : find(m, t.id) != (size_t)-1 ? "Cannot create item with duplicate id" : fill(m, &t, d, props);
    if (*why == NULL && m->n == m->cap) {
        size_t c = m->cap ? m->cap * 2 : 8;
        xu_item *g = (xu_item *)realloc(m->v, c * sizeof *g);
        if (g != NULL) { m->v = g; m->cap = c; }
        else *why = "contextMenus: out of memory";
    }
    if (*why != NULL) { item_free(&t); return -1; }
    m->v[m->n++] = t;
    if (t.type == XU_RADIO && t.checked) uncheck_group(m, m->n - 1);
    return 0;
}

static int copy_list(const xu_list *a, xu_list *b) {
    if (a->n == 0) return 0;
    b->v = (char **)calloc(a->n, sizeof *b->v);
    for (; b->v != NULL && b->n < a->n; ++b->n)
        if ((b->v[b->n] = dup_n(a->v[b->n], strlen(a->v[b->n]))) == NULL) return -1;
    return b->v != NULL ? 0 : -1;
}

int xu_update(xu_menu *m, const jsl_doc *d, int id, int props, const char **why) {
    char *key = id_of(d, id);
    size_t at = find(m, key);
    free(key);
    if (at == (size_t)-1) { *why = "contextMenus: cannot find the item"; return -1; }
    if (jsl_type_of(d, props) != JSL_OBJECT) { *why = "contextMenus: the properties must be an object"; return -1; }
    const xu_item *o = &m->v[at];
    xu_item t = { .type = o->type, .contexts = o->contexts, .checked = o->checked, .enabled = o->enabled, .visible = o->visible };
    t.id = dup_n(o->id, strlen(o->id));
    t.parent = o->parent != NULL ? dup_n(o->parent, strlen(o->parent)) : NULL;
    t.title = o->title != NULL ? dup_n(o->title, strlen(o->title)) : NULL;
    int bad = t.id == NULL || (o->parent != NULL && t.parent == NULL) || (o->title != NULL && t.title == NULL)
           || copy_list(&o->doc, &t.doc) != 0 || copy_list(&o->target, &t.target) != 0;
    *why = bad ? "contextMenus: out of memory" : fill(m, &t, d, props);
    if (*why != NULL) { item_free(&t); return -1; }
    item_free(&m->v[at]);
    m->v[at] = t;
    if (t.type == XU_RADIO && t.checked) uncheck_group(m, at);
    return 0;
}

int xu_remove(xu_menu *m, const jsl_doc *d, int id, const char **why) {
    char *key = id_of(d, id);
    size_t at = find(m, key);
    free(key);
    if (at == (size_t)-1) { *why = "contextMenus: cannot find the item"; return -1; }
    unsigned char *gone = (unsigned char *)calloc(m->n, 1);
    if (gone == NULL) { *why = "contextMenus: out of memory"; return -1; }
    gone[at] = 1;
    for (int again = 1; again;) {       /* an update may have put a parent after its child */
        again = 0;
        for (size_t i = 0; i < m->n; ++i) {
            size_t up = gone[i] ? (size_t)-1 : find(m, m->v[i].parent);
            if (up != (size_t)-1 && gone[up]) gone[i] = 1, again = 1;
        }
    }
    size_t k = 0;
    for (size_t i = 0; i < m->n; ++i) {
        if (gone[i]) item_free(&m->v[i]);
        else m->v[k++] = m->v[i];
    }
    m->n = k;
    free(gone);
    return 0;
}

/* --- what a click shows --- */

static int any_match(const xu_list *l, const char *url) {
    if (l->n == 0) return 1;
    for (size_t i = 0; url != NULL && i < l->n; ++i)
        if (wx_match_pattern(l->v[i], url)) return 1;
    return 0;
}

static int shows(const xu_menu *m, const xu_item *t, const xu_ctx *c, unsigned depth) {
    unsigned on = c->on;
    if ((on & (XU_SELECTION | XU_LINK | XU_EDITABLE | XU_IMAGE | XU_VIDEO | XU_AUDIO | XU_ACTION)) == 0) on |= XU_PAGE;
    if (!t->visible || depth > XU_MAX_DEPTH) return 0;
    if (!(t->contexts & on) && !((t->contexts & XU_ALL) && !(on & XU_ACTION))) return 0;
    if (!any_match(&t->doc, c->page_url)) return 0;
    if (t->target.n > 0 && !(c->link_url != NULL && any_match(&t->target, c->link_url))
        && !(c->src_url != NULL && any_match(&t->target, c->src_url))) return 0;
    if (t->parent == NULL) return 1;
    size_t up = find(m, t->parent);
    return up != (size_t)-1 && shows(m, &m->v[up], c, depth + 1);
}

/* The title as it is painted: %s is the selection, a lone & marks a key and goes. */
static void label_of(const char *title, const char *sel, char *out, size_t cap) {
    size_t n = 0;
    for (const char *p = title != NULL ? title : ""; *p != '\0' && n + 1 < cap; ++p) {
        if (*p == '&' && *++p == '\0') break;
        if (*p == '%' && p[1] == 's' && sel != NULL) {
            for (const char *q = sel; *q != '\0' && n + 1 < cap; ++q) out[n++] = (unsigned char)*q < 0x20 ? ' ' : *q;
            ++p;
        } else {
            out[n++] = (unsigned char)*p < 0x20 ? ' ' : *p;
        }
    }
    if (n + 1 >= cap) {         /* full: the last character may be cut */
        while (n > 0 && ((unsigned char)out[n - 1] & 0xC0u) == 0x80u) --n;
        if (n > 0 && (unsigned char)out[n - 1] >= 0xC0u) --n;
    }
    out[n] = '\0';
}

typedef struct walk { const xu_menu *m; const xu_ctx *c; xu_row *rows; size_t cap, n; } walk;

static void add_level(walk *w, const char *parent, unsigned depth) {
    size_t first = w->n;
    int line = 0;               /* a separator waits for something to separate */
    for (size_t i = 0; i < w->m->n && depth <= XU_MAX_DEPTH; ++i) {
        const xu_item *t = &w->m->v[i];
        if (parent == NULL ? t->parent != NULL : t->parent == NULL || strcmp(t->parent, parent) != 0) continue;
        if (!shows(w->m, t, w->c, 0)) continue;
        if (t->type == XU_SEPARATOR) { line = w->n > first; continue; }
        if (w->n + (size_t)line >= w->cap) return;
        if (line) {
            w->rows[w->n] = (xu_row){ .type = XU_SEPARATOR, .depth = (int)depth };
            ++w->n;
            line = 0;
        }
        xu_row *r = &w->rows[w->n++];
        size_t me = w->n;
        *r = (xu_row){ .type = t->type, .depth = (int)depth, .checked = t->checked && (t->type == XU_CHECKBOX || t->type == XU_RADIO), .enabled = t->enabled };
        label_of(t->title, w->c->selection, r->label, sizeof r->label);
        (void)snprintf(r->id, sizeof r->id, "%s", t->id);
        add_level(w, t->id, depth + 1);
        r->group = w->n > me;
    }
}

size_t xu_rows(const xu_menu *m, const xu_ctx *c, xu_row *rows, size_t cap) {
    walk w = { m, c, rows, cap, 0 };
    if (m == NULL || c == NULL || rows == NULL) return 0;
    add_level(&w, NULL, 0);
    return w.n;
}

static void put_text(xb *b, const char *key, const char *s) {
    if (s == NULL || s[0] == '\0') return;
    xb_puts(b, ",\"");
    xb_puts(b, key);
    xb_puts(b, "\":");
    xb_str(b, s, strlen(s));
}

static int is_group(const xu_menu *m, const xu_item *t, const xu_ctx *c) {
    for (size_t i = 0; i < m->n; ++i) {
        const xu_item *k = &m->v[i];
        if (k->parent != NULL && k->type != XU_SEPARATOR && strcmp(k->parent, t->id) == 0 && shows(m, k, c, 0)) return 1;
    }
    return 0;
}

char *xu_click(xu_menu *m, const char *id, const xu_ctx *c) {
    size_t at = c != NULL ? find(m, id) : (size_t)-1;
    if (at == (size_t)-1) return NULL;
    xu_item *t = &m->v[at];
    if (t->type == XU_SEPARATOR || !t->enabled || !shows(m, t, c, 0) || is_group(m, t, c)) return NULL;
    int was = t->checked, box = t->type == XU_CHECKBOX || t->type == XU_RADIO;
    if (box) t->checked = t->type == XU_RADIO ? 1 : !was;
    if (t->type == XU_RADIO) uncheck_group(m, at);
    xb b = { 0 };
    xb_puts(&b, "{\"menuItemId\":");
    xb_puts(&b, t->id);
    if (t->parent != NULL) { xb_puts(&b, ",\"parentMenuItemId\":"); xb_puts(&b, t->parent); }
    xb_puts(&b, c->on & XU_EDITABLE ? ",\"editable\":true,\"frameId\":0" : ",\"editable\":false,\"frameId\":0");
    put_text(&b, "pageUrl", c->page_url);
    put_text(&b, "linkUrl", c->link_url);
    put_text(&b, "linkText", c->link_text);
    put_text(&b, "srcUrl", c->src_url);
    put_text(&b, "mediaType", c->on & XU_IMAGE ? "image" : c->on & XU_VIDEO ? "video" : c->on & XU_AUDIO ? "audio" : NULL);
    put_text(&b, "selectionText", c->selection);
    if (box) {
        xb_puts(&b, t->checked ? ",\"checked\":true" : ",\"checked\":false");
        xb_puts(&b, was ? ",\"wasChecked\":true" : ",\"wasChecked\":false");
    }
    xb_puts(&b, "}");
    if (b.bad) { free(b.p); return NULL; }
    return b.p;
}

/* --- the stored image --- */

static void put_list(xb *b, const char *key, const xu_list *l) {
    if (l->n == 0) return;
    xb_puts(b, ",\"");
    xb_puts(b, key);
    xb_puts(b, "\":[");
    for (size_t i = 0; i < l->n; ++i) {
        if (i) xb_puts(b, ",");
        xb_str(b, l->v[i], strlen(l->v[i]));
    }
    xb_puts(b, "]");
}

static size_t depth_of(const xu_menu *m, const xu_item *t) {
    size_t n = 0;
    for (size_t up = find(m, t->parent); up != (size_t)-1 && n < XU_MAX_DEPTH; up = find(m, m->v[up].parent)) ++n;
    return n;
}

static void dump_item(xb *b, const xu_item *t) {
    xb_puts(b, b->n ? ",{\"id\":" : "[{\"id\":");
    xb_puts(b, t->id);
    put_text(b, "type", TYPES[t->type]);
    put_text(b, "title", t->title);
    if (t->parent != NULL) { xb_puts(b, ",\"parentId\":"); xb_puts(b, t->parent); }
    xb_puts(b, ",\"contexts\":[");
    unsigned left = t->contexts;
    for (size_t k = 0; k < sizeof CONTEXTS / sizeof *CONTEXTS; ++k) {
        if (!(left & CONTEXTS[k].bit)) continue;
        if (left != t->contexts) xb_puts(b, ",");
        xb_str(b, CONTEXTS[k].name, strlen(CONTEXTS[k].name));
        left &= ~CONTEXTS[k].bit;
    }
    xb_puts(b, "]");
    put_list(b, "documentUrlPatterns", &t->doc);
    put_list(b, "targetUrlPatterns", &t->target);
    xb_puts(b, t->checked ? ",\"checked\":true" : ",\"checked\":false");
    xb_puts(b, t->enabled ? ",\"enabled\":true" : ",\"enabled\":false");
    xb_puts(b, t->visible ? ",\"visible\":true}" : ",\"visible\":false}");
    }

char *xu_dump(const xu_menu *m) {
    if (m == NULL || m->n == 0) return NULL;
    xb b = { 0 };
    /* A parent before its children, whatever an update did: xu_restore creates them in order. */
    for (size_t depth = 0; depth <= XU_MAX_DEPTH; ++depth)
        for (size_t i = 0; i < m->n; ++i)
            if (depth_of(m, &m->v[i]) == depth) dump_item(&b, &m->v[i]);
    xb_puts(&b, "]");
    if (b.bad) { free(b.p); return NULL; }
    return b.p;
}

xu_menu *xu_restore(const char *json, size_t len) {
    jsl_doc *d = jsl_parse(json, len, JSL_LARGE);
    xu_menu *m = xu_new();
    const char *why = NULL;
    int r = d != NULL ? jsl_root(d) : -1;
    int ok = d != NULL && m != NULL && jsl_type_of(d, r) == JSL_ARRAY;
    for (int c = ok ? jsl_first(d, r) : -1; ok && c >= 0; c = jsl_next(d, c)) ok = xu_create(m, d, c, &why) == 0;
    jsl_free(d);
    if (!ok) { xu_free(m); return NULL; }
    return m;
}
