#include "json_lite.h"

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct jsl_node {
    jsl_type type;
    int      parent;
    int      first, last, next;     /* children (array elements / object member values) */
    size_t   nchild;
    size_t   soff, slen;            /* string value in the arena */
    size_t   koff, klen;            /* member key in the arena (object members only) */
    int      has_key;
    double   num;
} jsl_node;

struct jsl_doc {
    jsl_node *nodes;
    size_t    n, cap;
    char     *arena;
    size_t    an, acap;
    size_t    max_nodes;
};

typedef struct parser {
    const char *s;
    size_t      n, i;
    unsigned    flags;
    jsl_doc    *d;
} parser;

static int grow(void **p, size_t *cap, size_t need, size_t elem, size_t max) {
    if (need <= *cap) return 0;
    if (need > max) return -1;
    size_t nc = *cap ? *cap : 64;
    while (nc < need) nc = (nc > max / 2) ? max : nc * 2;
    if (nc > SIZE_MAX / elem) return -1;
    void *q = realloc(*p, nc * elem);
    if (q == NULL) return -1;
    *p = q;
    *cap = nc;
    return 0;
}

static int arena_put(jsl_doc *d, const char *b, size_t len) {
    if (len > JSL_MAX_TEXT || d->an > JSL_MAX_TEXT * 2 - len) return -1;
    if (grow((void **)&d->arena, &d->acap, d->an + len, 1, JSL_MAX_TEXT * 2 + 1) != 0) return -1;
    memcpy(d->arena + d->an, b, len);
    d->an += len;
    return 0;
}

static int new_node(jsl_doc *d, jsl_type t, int parent) {
    if (d->n >= d->max_nodes) return -1;
    if (grow((void **)&d->nodes, &d->cap, d->n + 1, sizeof(jsl_node), d->max_nodes) != 0) return -1;
    jsl_node *x = &d->nodes[d->n];
    memset(x, 0, sizeof *x);
    x->type = t;
    x->parent = parent;
    x->first = x->last = x->next = -1;
    if (parent >= 0) {
        jsl_node *p = &d->nodes[parent];
        if (p->last >= 0) d->nodes[p->last].next = (int)d->n; else p->first = (int)d->n;
        p->last = (int)d->n;
        p->nchild++;
    }
    return (int)d->n++;
}

static void skip_ws(parser *p) {
    for (;;) {
        while (p->i < p->n && (p->s[p->i] == ' ' || p->s[p->i] == '\t' || p->s[p->i] == '\n' || p->s[p->i] == '\r'))
            p->i++;
        if (!(p->flags & JSL_COMMENTS) || p->i + 1 >= p->n || p->s[p->i] != '/') return;
        if (p->s[p->i + 1] == '/') {
            while (p->i < p->n && p->s[p->i] != '\n') p->i++;
        } else if (p->s[p->i + 1] == '*') {
            size_t j = p->i + 2;
            while (j + 1 < p->n && !(p->s[j] == '*' && p->s[j + 1] == '/')) j++;
            if (j + 1 >= p->n) { p->i = p->n + 1; return; }   /* unterminated: poison */
            p->i = j + 2;
        } else {
            return;
        }
    }
}

static int put_utf8(jsl_doc *d, uint32_t cp) {
    char b[4];
    size_t n;
    if (cp < 0x80) { b[0] = (char)cp; n = 1; }
    else if (cp < 0x800) { b[0] = (char)(0xC0 | (cp >> 6)); b[1] = (char)(0x80 | (cp & 0x3F)); n = 2; }
    else if (cp < 0x10000) {
        b[0] = (char)(0xE0 | (cp >> 12)); b[1] = (char)(0x80 | ((cp >> 6) & 0x3F));
        b[2] = (char)(0x80 | (cp & 0x3F)); n = 3;
    } else {
        b[0] = (char)(0xF0 | (cp >> 18)); b[1] = (char)(0x80 | ((cp >> 12) & 0x3F));
        b[2] = (char)(0x80 | ((cp >> 6) & 0x3F)); b[3] = (char)(0x80 | (cp & 0x3F)); n = 4;
    }
    return arena_put(d, b, n);
}

static int hex4(parser *p, uint32_t *out) {
    if (p->i + 4 > p->n) return -1;
    uint32_t v = 0;
    for (int k = 0; k < 4; ++k) {
        char c = p->s[p->i + (size_t)k];
        v <<= 4;
        if (c >= '0' && c <= '9') v |= (uint32_t)(c - '0');
        else if (c >= 'a' && c <= 'f') v |= (uint32_t)(c - 'a' + 10);
        else if (c >= 'A' && c <= 'F') v |= (uint32_t)(c - 'A' + 10);
        else return -1;
    }
    p->i += 4;
    *out = v;
    return 0;
}

/* Parses a string at p->i (on the quote) into the arena; off and len locate it (NUL appended). */
static int parse_string(parser *p, size_t *off, size_t *len) {
    jsl_doc *d = p->d;
    p->i++;
    *off = d->an;
    for (;;) {
        if (p->i >= p->n) return -1;
        unsigned char c = (unsigned char)p->s[p->i];
        if (c == '"') { p->i++; break; }
        if (c < 0x20) return -1;
        if (c != '\\') {
            size_t j = p->i;
            while (j < p->n && p->s[j] != '"' && p->s[j] != '\\' && (unsigned char)p->s[j] >= 0x20) j++;
            if (arena_put(d, p->s + p->i, j - p->i) != 0) return -1;
            p->i = j;
            continue;
        }
        if (++p->i >= p->n) return -1;
        char e = p->s[p->i++];
        char lit;
        switch (e) {
        case '"': lit = '"'; break;
        case '\\': lit = '\\'; break;
        case '/': lit = '/'; break;
        case 'b': lit = '\b'; break;
        case 'f': lit = '\f'; break;
        case 'n': lit = '\n'; break;
        case 'r': lit = '\r'; break;
        case 't': lit = '\t'; break;
        case 'u': {
            uint32_t cp;
            if (hex4(p, &cp) != 0) return -1;
            if (cp >= 0xD800 && cp <= 0xDBFF) {
                uint32_t lo;
                if (p->i + 6 <= p->n && p->s[p->i] == '\\' && p->s[p->i + 1] == 'u') {
                    size_t save = p->i;
                    p->i += 2;
                    if (hex4(p, &lo) != 0) return -1;
                    if (lo >= 0xDC00 && lo <= 0xDFFF) cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
                    else { p->i = save; cp = 0xFFFD; }
                } else {
                    cp = 0xFFFD;
                }
            } else if (cp >= 0xDC00 && cp <= 0xDFFF) {
                cp = 0xFFFD;
            }
            if (put_utf8(d, cp) != 0) return -1;
            continue;
        }
        default: return -1;
        }
        if (arena_put(d, &lit, 1) != 0) return -1;
    }
    *len = d->an - *off;
    return arena_put(d, "", 1);
}

static int parse_number(parser *p, double *out) {
    size_t st = p->i;
    if (p->i < p->n && p->s[p->i] == '-') p->i++;
    if (p->i >= p->n) return -1;
    if (p->s[p->i] == '0') p->i++;
    else if (p->s[p->i] >= '1' && p->s[p->i] <= '9') { while (p->i < p->n && p->s[p->i] >= '0' && p->s[p->i] <= '9') p->i++; }
    else return -1;
    if (p->i < p->n && p->s[p->i] == '.') {
        p->i++;
        size_t ds = p->i;
        while (p->i < p->n && p->s[p->i] >= '0' && p->s[p->i] <= '9') p->i++;
        if (p->i == ds) return -1;
    }
    if (p->i < p->n && (p->s[p->i] == 'e' || p->s[p->i] == 'E')) {
        p->i++;
        if (p->i < p->n && (p->s[p->i] == '+' || p->s[p->i] == '-')) p->i++;
        size_t ds = p->i;
        while (p->i < p->n && p->s[p->i] >= '0' && p->s[p->i] <= '9') p->i++;
        if (p->i == ds) return -1;
    }
    char buf[64];
    size_t len = p->i - st;
    if (len >= sizeof buf) {
        *out = (p->s[st] == '-') ? -HUGE_VAL : HUGE_VAL;   /* too long to be useful; still JSON */
        return 0;
    }
    memcpy(buf, p->s + st, len);
    buf[len] = '\0';
    *out = strtod(buf, NULL);
    return 0;
}

static int lit(parser *p, const char *w) {
    size_t l = strlen(w);
    if (p->i + l > p->n || memcmp(p->s + p->i, w, l) != 0) return -1;
    p->i += l;
    return 0;
}

/* Iterative value parser: an explicit stack of open containers bounds depth without recursion. */
static int parse_value(parser *p) {
    int stack[JSL_MAX_DEPTH + 1];
    unsigned depth = 0;
    int cur = -1;                 /* the open container */
    int need_value = 1;
    for (;;) {
        skip_ws(p);
        if (p->i > p->n) return -1;
        if (need_value) {
            if (p->i >= p->n) return -1;
            int parent = cur;
            size_t koff = 0, klen = 0;
            int has_key = 0;
            if (cur >= 0 && p->d->nodes[cur].type == JSL_OBJECT) {
                if (p->s[p->i] != '"') return -1;
                if (parse_string(p, &koff, &klen) != 0) return -1;
                has_key = 1;
                skip_ws(p);
                if (p->i >= p->n || p->s[p->i] != ':') return -1;
                p->i++;
                skip_ws(p);
                if (p->i >= p->n) return -1;
            }
            char c = p->s[p->i];
            int node;
            if (c == '{' || c == '[') {
                if (depth >= JSL_MAX_DEPTH) return -1;
                node = new_node(p->d, c == '{' ? JSL_OBJECT : JSL_ARRAY, parent);
                if (node < 0) return -1;
                p->i++;
                stack[depth++] = node;
                cur = node;
                skip_ws(p);
                if (p->i < p->n && p->s[p->i] == (c == '{' ? '}' : ']')) {
                    p->i++;
                    cur = (--depth > 0) ? stack[depth - 1] : -1;
                    need_value = 0;
                } else {
                    need_value = 1;
                }
            } else {
                jsl_type t;
                double num = 0;
                size_t soff = 0, slen = 0;
                if (c == '"') { t = JSL_STRING; if (parse_string(p, &soff, &slen) != 0) return -1; }
                else if (c == 't') { t = JSL_TRUE; if (lit(p, "true") != 0) return -1; }
                else if (c == 'f') { t = JSL_FALSE; if (lit(p, "false") != 0) return -1; }
                else if (c == 'n') { t = JSL_NULL; if (lit(p, "null") != 0) return -1; }
                else { t = JSL_NUMBER; if (parse_number(p, &num) != 0) return -1; }
                node = new_node(p->d, t, parent);
                if (node < 0) return -1;
                p->d->nodes[node].num = num;
                p->d->nodes[node].soff = soff;
                p->d->nodes[node].slen = slen;
                need_value = 0;
            }
            if (has_key) {
                p->d->nodes[node].has_key = 1;
                p->d->nodes[node].koff = koff;
                p->d->nodes[node].klen = klen;
            }
            if (cur < 0 && !need_value) return 0;          /* a complete top-level value */
            continue;
        }
        /* after a value inside a container: ',' or the closer */
        if (cur < 0) return 0;
        if (p->i >= p->n) return -1;
        char close = p->d->nodes[cur].type == JSL_OBJECT ? '}' : ']';
        if (p->s[p->i] == ',') {
            p->i++;
            skip_ws(p);
            if (p->i < p->n && p->s[p->i] == close) return -1;   /* trailing comma */
            need_value = 1;
        } else if (p->s[p->i] == close) {
            p->i++;
            cur = (--depth > 0) ? stack[depth - 1] : -1;
            if (cur < 0) return 0;
        } else {
            return -1;
        }
    }
}

jsl_doc *jsl_parse(const char *text, size_t len, unsigned flags) {
    if (text == NULL || len == 0 || len > JSL_MAX_TEXT) return NULL;
    jsl_doc *d = (jsl_doc *)calloc(1, sizeof *d);
    if (d == NULL) return NULL;
    d->max_nodes = (flags & JSL_LARGE) ? JSL_MAX_NODES_LARGE : JSL_MAX_NODES;
    parser p = { text, len, 0, flags, d };
    if (parse_value(&p) != 0) { jsl_free(d); return NULL; }
    skip_ws(&p);
    if (p.i != p.n || d->n == 0) { jsl_free(d); return NULL; }
    return d;
}

static const jsl_node *at(const jsl_doc *d, int node) {
    if (d == NULL || node < 0 || (size_t)node >= d->n) return NULL;
    return &d->nodes[node];
}

int jsl_root(const jsl_doc *d) { return (d != NULL && d->n > 0) ? 0 : -1; }

jsl_type jsl_type_of(const jsl_doc *d, int node) {
    const jsl_node *x = at(d, node);
    return x ? x->type : JSL_NULL;
}

const char *jsl_str(const jsl_doc *d, int node, size_t *len) {
    const jsl_node *x = at(d, node);
    if (x == NULL || x->type != JSL_STRING) return NULL;
    if (len) *len = x->slen;
    return d->arena + x->soff;
}

double jsl_num(const jsl_doc *d, int node) {
    const jsl_node *x = at(d, node);
    return (x && x->type == JSL_NUMBER) ? x->num : 0.0;
}

size_t jsl_len(const jsl_doc *d, int node) {
    const jsl_node *x = at(d, node);
    return (x && (x->type == JSL_ARRAY || x->type == JSL_OBJECT)) ? x->nchild : 0;
}

int jsl_at(const jsl_doc *d, int node, size_t i) {
    const jsl_node *x = at(d, node);
    if (x == NULL || (x->type != JSL_ARRAY && x->type != JSL_OBJECT) || i >= x->nchild) return -1;
    int c = x->first;
    while (i-- > 0 && c >= 0) c = d->nodes[c].next;
    return c;
}

int jsl_first(const jsl_doc *d, int node) {
    const jsl_node *x = at(d, node);
    if (x == NULL || (x->type != JSL_ARRAY && x->type != JSL_OBJECT)) return -1;
    return x->first;
}

int jsl_next(const jsl_doc *d, int child) {
    const jsl_node *x = at(d, child);
    return x == NULL ? -1 : x->next;
}

const char *jsl_key_of(const jsl_doc *d, int child, size_t *len) {
    const jsl_node *c = at(d, child);
    if (c == NULL || !c->has_key) return NULL;
    if (len) *len = c->klen;
    return d->arena + c->koff;
}

const char *jsl_key_at(const jsl_doc *d, int node, size_t i, size_t *len) {
    if (jsl_type_of(d, node) != JSL_OBJECT) return NULL;
    const jsl_node *c = at(d, jsl_at(d, node, i));
    if (c == NULL || !c->has_key) return NULL;
    if (len) *len = c->klen;
    return d->arena + c->koff;
}

int jsl_get(const jsl_doc *d, int node, const char *key) {
    const jsl_node *x = at(d, node);
    if (x == NULL || x->type != JSL_OBJECT || key == NULL) return -1;
    size_t kl = strlen(key);
    int found = -1;
    for (int c = x->first; c >= 0; c = d->nodes[c].next) {
        const jsl_node *m = &d->nodes[c];
        if (m->klen == kl && memcmp(d->arena + m->koff, key, kl) == 0) found = c;
    }
    return found;
}

const char *jsl_get_str(const jsl_doc *d, int node, const char *key) {
    size_t n = 0;
    const char *s = jsl_str(d, jsl_get(d, node, key), &n);
    return (s != NULL && strlen(s) == n) ? s : NULL;
}

/* --- writer --- */

typedef struct wbuf { char *p; size_t n, cap; int bad; } wbuf;

static void wput(wbuf *w, const char *s, size_t len) {
    if (w->bad) return;
    if (len > JSL_MAX_TEXT || w->n > JSL_MAX_TEXT - len) { w->bad = 1; return; }
    if (grow((void **)&w->p, &w->cap, w->n + len + 1, 1, JSL_MAX_TEXT + 1) != 0) { w->bad = 1; return; }
    memcpy(w->p + w->n, s, len);
    w->n += len;
    w->p[w->n] = '\0';
}

static void wstr(wbuf *w, const char *s, size_t len) {
    wput(w, "\"", 1);
    for (size_t i = 0; i < len && !w->bad; ++i) {
        unsigned char c = (unsigned char)s[i];
        char e[8];
        if (c == '"') wput(w, "\\\"", 2);
        else if (c == '\\') wput(w, "\\\\", 2);
        else if (c == '\n') wput(w, "\\n", 2);
        else if (c == '\r') wput(w, "\\r", 2);
        else if (c == '\t') wput(w, "\\t", 2);
        else if (c < 0x20 || c == '<') { snprintf(e, sizeof e, "\\u%04x", c); wput(w, e, 6); }
        else if (c == 0xE2 && i + 2 < len && (unsigned char)s[i + 1] == 0x80
                 && ((unsigned char)s[i + 2] == 0xA8 || (unsigned char)s[i + 2] == 0xA9)) {
            wput(w, (unsigned char)s[i + 2] == 0xA8 ? "\\u2028" : "\\u2029", 6);
            i += 2;
        } else {
            wput(w, (const char *)&s[i], 1);
        }
    }
    wput(w, "\"", 1);
}

static void wnum(wbuf *w, double v) {
    char b[40];
    if (!isfinite(v)) { wput(w, "null", 4); return; }
    if (v == floor(v) && fabs(v) < 1e15) snprintf(b, sizeof b, "%.0f", v);
    else snprintf(b, sizeof b, "%.17g", v);
    wput(w, b, strlen(b));
}

char *jsl_write(const jsl_doc *d, int node, size_t *len) {
    if (at(d, node) == NULL) return NULL;
    wbuf w = { NULL, 0, 0, 0 };
    /* iterative pre-order walk with explicit close emission */
    int c = node;
    for (;;) {
        const jsl_node *x = &d->nodes[c];
        if (c != node && x->has_key) {
            wstr(&w, d->arena + x->koff, x->klen);
            wput(&w, ":", 1);
        }
        int descend = 0;
        switch (x->type) {
        case JSL_NULL: wput(&w, "null", 4); break;
        case JSL_TRUE: wput(&w, "true", 4); break;
        case JSL_FALSE: wput(&w, "false", 5); break;
        case JSL_NUMBER: wnum(&w, x->num); break;
        case JSL_STRING: wstr(&w, d->arena + x->soff, x->slen); break;
        case JSL_ARRAY: case JSL_OBJECT:
            wput(&w, x->type == JSL_ARRAY ? "[" : "{", 1);
            if (x->first >= 0) { c = x->first; descend = 1; }
            else wput(&w, x->type == JSL_ARRAY ? "]" : "}", 1);
            break;
        }
        if (w.bad) { free(w.p); return NULL; }
        if (descend) continue;
        /* climb: emit ',' to the next sibling or close containers */
        for (;;) {
            if (c == node) {
                if (len) *len = w.n;
                return w.p;
            }
            const jsl_node *y = &d->nodes[c];
            if (y->next >= 0) { wput(&w, ",", 1); c = y->next; break; }
            c = y->parent;
            wput(&w, d->nodes[c].type == JSL_ARRAY ? "]" : "}", 1);
            if (w.bad) { free(w.p); return NULL; }
        }
    }
}

char *jsl_quote(const char *s, size_t n, size_t *len) {
    if (len) *len = 0;
    if (s == NULL) return NULL;
    wbuf w = { 0 };
    wstr(&w, s, n);
    if (w.bad) { free(w.p); return NULL; }
    if (len) *len = w.n;
    return w.p;
}

void jsl_free(jsl_doc *d) {
    if (d == NULL) return;
    free(d->nodes);
    free(d->arena);
    free(d);
}
