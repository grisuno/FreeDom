/*
 * bookmarks (bm_) -- the tree of bookmarks and its text codec. Contract: spec/bookmarks.md.
 *
 * Nodes live in one array and an id is an index into it; a removed slot goes to a free list. Two
 * hash indexes answer "is this address bookmarked" and "does this folder have it" without a walk.
 */
#define _DEFAULT_SOURCE

#define _POSIX_C_SOURCE 200809L   /* strdup */

#include "bookmarks.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utf8_step.h"

#define BM_MAGIC   "freedom-bookmarks "
#define BM_VERSION 1u
#define BUCKETS    16384u        /* power of two */

typedef struct node {
    char    *title, *url;        /* url NULL: a folder */
    int64_t  added;
    bm_id    parent, first, last, prev, next;
    bm_id    by_url, by_place;   /* chains of the two indexes */
    int      used;
} node;

struct bm_tree {
    node  *n;                    /* [0] unused, [1] the root */
    size_t len, cap;
    bm_id  spare;                /* removed slots, chained by next */
    size_t links, folders;
    bm_id  url_at[BUCKETS], place_at[BUCKETS];
};

/* --- text --- */

int bm_url_ok(const char *url) {
    static const char *const SCHEME[] = { "https://", "http://", "file:///" };
    if (url == NULL) return 0;
    size_t n = 0;
    for (const unsigned char *c = (const unsigned char *)url; *c != '\0'; ++c)
        if (*c < 0x20u || *c == 0x7fu || ++n >= BM_MAX_URL) return 0;
    for (size_t i = 0; i < sizeof SCHEME / sizeof SCHEME[0]; ++i) {
        size_t k = 0;
        while (SCHEME[i][k] != '\0' && (url[k] | 0x20) == (SCHEME[i][k] | 0x20)) ++k;
        if (SCHEME[i][k] == '\0') return url[k] != '\0';
    }
    return 0;
}

/* src without control characters, bidi marks, broken UTF-8 or outer spaces, cut at a character. */
static char *clean_title(const char *src) {
    char *dst = (char *)malloc(BM_MAX_TITLE);
    if (dst == NULL) return NULL;
    size_t len = src != NULL ? strlen(src) : 0, n = 0;
    for (size_t i = 0; i < len;) {
        uint32_t cp = 0;
        size_t k = u8_decode(src + i, len - i, &cp);
        if (k == 0) { ++i; continue; }
        int blank = cp <= 0x20u || (cp >= 0x7fu && cp < 0xa0u);
        if (blank ? n > 0 : !u8_is_bidi(cp)) {
            if (n + k >= BM_MAX_TITLE) break;
            if (blank) dst[n++] = ' ';
            else { memcpy(dst + n, src + i, k); n += k; }
        }
        i += k;
    }
    while (n > 0 && dst[n - 1] == ' ') --n;
    dst[n] = '\0';
    char *fit = (char *)realloc(dst, n + 1);
    return fit != NULL ? fit : dst;
}

static char low(char c) { return (c >= 'A' && c <= 'Z') ? (char)(c - 'A' + 'a') : c; }

/* --- indexes --- */

static uint32_t hash(const char *s, bm_id seed) {
    uint32_t h = 2166136261u ^ (seed * 2654435761u);
    for (; *s != '\0'; ++s) h = (h ^ (unsigned char)*s) * 16777619u;
    return (h ^ (h >> 15)) & (BUCKETS - 1u);
}

static const char *key_of(const node *x) { return x->url != NULL ? x->url : x->title; }

static void index_add(bm_tree *t, bm_id id) {
    node *x = &t->n[id];
    bm_id *p = &t->place_at[hash(key_of(x), x->parent)];
    x->by_place = *p;
    *p = id;
    if (x->url == NULL) return;
    bm_id *u = &t->url_at[hash(x->url, 0)];
    x->by_url = *u;
    *u = id;
}

static void index_drop(bm_tree *t, bm_id id) {
    node *x = &t->n[id];
    for (bm_id *p = &t->place_at[hash(key_of(x), x->parent)]; *p != BM_NONE; p = &t->n[*p].by_place)
        if (*p == id) { *p = x->by_place; break; }
    if (x->url == NULL) return;
    for (bm_id *p = &t->url_at[hash(x->url, 0)]; *p != BM_NONE; p = &t->n[*p].by_url)
        if (*p == id) { *p = x->by_url; break; }
}

/* The child of a folder with this key, of this kind. */
static bm_id child_with(const bm_tree *t, bm_id folder, const char *key, int is_folder) {
    for (bm_id i = t->place_at[hash(key, folder)]; i != BM_NONE; i = t->n[i].by_place) {
        const node *x = &t->n[i];
        if (x->parent == folder && (x->url == NULL) == (is_folder != 0) && strcmp(key_of(x), key) == 0) return i;
    }
    return BM_NONE;
}

/* --- tree --- */

static node *at(const bm_tree *t, bm_id id) {
    return (t != NULL && id != BM_NONE && id < t->len && t->n[id].used) ? &t->n[id] : NULL;
}

static node *folder_at(const bm_tree *t, bm_id id) {
    node *x = at(t, id);
    return (x != NULL && x->url == NULL) ? x : NULL;
}

bm_tree *bm_new(void) {
    bm_tree *t = (bm_tree *)calloc(1, sizeof *t);
    if (t == NULL) return NULL;
    t->cap = 64;
    t->n = (node *)calloc(t->cap, sizeof *t->n);
    char *title = clean_title("");
    if (t->n == NULL || title == NULL) { free(title); free(t->n); free(t); return NULL; }
    t->n[BM_ROOT].title = title;
    t->n[BM_ROOT].used = 1;
    t->len = BM_ROOT + 1u;
    return t;
}

static void wiped(char *s) {
    if (s != NULL) explicit_bzero(s, strlen(s));
    free(s);
}

void bm_free(bm_tree *t) {
    if (t == NULL) return;
    for (size_t i = 0; i < t->len; ++i) {
        if (!t->n[i].used) continue;
        wiped(t->n[i].title);
        wiped(t->n[i].url);
    }
    free(t->n);
    free(t);
}

bm_tree *bm_clone(const bm_tree *t) {
    bm_tree *c = t != NULL ? (bm_tree *)malloc(sizeof *c) : NULL;
    if (c == NULL) return NULL;
    *c = *t;
    c->n = (node *)calloc(t->cap, sizeof *c->n);
    if (c->n == NULL) { free(c); return NULL; }
    memcpy(c->n, t->n, t->len * sizeof *c->n);
    int ok = 1;
    for (size_t i = 0; i < c->len; ++i) {
        node *x = &c->n[i];
        if (!x->used) continue;
        x->title = strdup(t->n[i].title);
        x->url = t->n[i].url != NULL ? strdup(t->n[i].url) : NULL;
        ok &= x->title != NULL && (x->url != NULL) == (t->n[i].url != NULL);
    }
    if (ok) return c;
    bm_free(c);
    return NULL;
}

void bm_count(const bm_tree *t, size_t *links, size_t *folders) {
    if (links != NULL) *links = t != NULL ? t->links : 0;
    if (folders != NULL) *folders = t != NULL ? t->folders : 0;
}

int bm_get(const bm_tree *t, bm_id id, bm_info *out) {
    const node *x = at(t, id);
    if (x == NULL || out == NULL) return -1;
    *out = (bm_info){ .parent = x->parent, .folder = x->url == NULL, .title = x->title, .url = x->url, .added = x->added };
    return 0;
}

bm_id bm_first(const bm_tree *t, bm_id folder) { const node *x = at(t, folder); return x != NULL ? x->first : BM_NONE; }
bm_id bm_next(const bm_tree *t, bm_id id)      { const node *x = at(t, id);     return x != NULL ? x->next : BM_NONE; }
bm_id bm_prev(const bm_tree *t, bm_id id)      { const node *x = at(t, id);     return x != NULL ? x->prev : BM_NONE; }

static void link_in(bm_tree *t, bm_id id, bm_id folder, bm_id before) {
    node *x = &t->n[id], *f = &t->n[folder];
    x->parent = folder;
    x->next = before;
    x->prev = before != BM_NONE ? t->n[before].prev : f->last;
    if (x->prev != BM_NONE) t->n[x->prev].next = id; else f->first = id;
    if (before != BM_NONE) t->n[before].prev = id; else f->last = id;
}

static void link_out(bm_tree *t, bm_id id) {
    node *x = &t->n[id], *f = &t->n[x->parent];
    if (x->prev != BM_NONE) t->n[x->prev].next = x->next; else f->first = x->next;
    if (x->next != BM_NONE) t->n[x->next].prev = x->prev; else f->last = x->prev;
}

/* Folders above id, itself included; the root is 0. */
static int depth_of(const bm_tree *t, bm_id id) {
    int d = 0;
    for (; id != BM_ROOT; id = t->n[id].parent) ++d;
    return d;
}

/* The next node of the subtree of top after id, parents before children; BM_NONE at the end. *d,
 * when given, follows the depth. */
static bm_id walk(const bm_tree *t, bm_id top, bm_id id, int *d) {
    if (t->n[id].first != BM_NONE) { if (d != NULL) ++*d; return t->n[id].first; }
    while (id != top) {
        if (t->n[id].next != BM_NONE) return t->n[id].next;
        id = t->n[id].parent;
        if (d != NULL) --*d;
    }
    return BM_NONE;
}

static bm_id take_slot(bm_tree *t) {
    if (t->spare != BM_NONE) {
        bm_id id = t->spare;
        t->spare = t->n[id].next;
        return id;
    }
    if (t->len == t->cap) {
        size_t cap = t->cap * 2;                 /* bounded by BM_MAX_NODES */
        node *g = (node *)realloc(t->n, cap * sizeof *g);
        if (g == NULL) return BM_NONE;
        memset(g + t->cap, 0, (cap - t->cap) * sizeof *g);
        t->n = g;
        t->cap = cap;
    }
    return (bm_id)t->len++;
}

bm_status bm_add(bm_tree *t, bm_id folder, const char *title, const char *url, int64_t added, bm_id *out) {
    if (out != NULL) *out = BM_NONE;
    if (folder_at(t, folder) == NULL) return BM_ERR_ARG;
    if (url != NULL && !bm_url_ok(url)) return BM_ERR_URL;
    if (t->links + t->folders >= BM_MAX_NODES) return BM_ERR_FULL;
    if (url == NULL && depth_of(t, folder) >= BM_MAX_DEPTH) return BM_ERR_DEPTH;
    char *ti = clean_title(title), *u = url != NULL ? strdup(url) : NULL;
    bm_id id = (ti != NULL && (url == NULL || u != NULL)) ? take_slot(t) : BM_NONE;
    if (id == BM_NONE) { free(ti); free(u); return BM_ERR_OOM; }
    node *x = &t->n[id];
    memset(x, 0, sizeof *x);
    x->title = ti;
    x->url = u;
    x->added = added > 0 ? added : 0;
    x->used = 1;
    link_in(t, id, folder, BM_NONE);
    index_add(t, id);
    if (url != NULL) ++t->links; else ++t->folders;
    if (out != NULL) *out = id;
    return BM_OK;
}

bm_status bm_set(bm_tree *t, bm_id id, const char *title, const char *url) {
    node *x = at(t, id);
    if (x == NULL || id == BM_ROOT || (url != NULL && x->url == NULL)) return BM_ERR_ARG;
    if (url != NULL && !bm_url_ok(url)) return BM_ERR_URL;
    char *ti = title != NULL ? clean_title(title) : NULL, *u = url != NULL ? strdup(url) : NULL;
    if ((title != NULL && ti == NULL) || (url != NULL && u == NULL)) { free(ti); free(u); return BM_ERR_OOM; }
    index_drop(t, id);
    if (ti != NULL) { free(x->title); x->title = ti; }
    if (u != NULL) { free(x->url); x->url = u; }
    index_add(t, id);
    return BM_OK;
}

static void drop_one(bm_tree *t, bm_id id) {
    node *x = &t->n[id];
    index_drop(t, id);
    if (x->url != NULL) --t->links; else --t->folders;
    free(x->title);
    free(x->url);
    memset(x, 0, sizeof *x);
    x->next = t->spare;
    t->spare = id;
}

bm_status bm_remove(bm_tree *t, bm_id id) {
    if (at(t, id) == NULL || id == BM_ROOT) return BM_ERR_ARG;
    for (;;) {                                   /* leaves first */
        bm_id leaf = id;
        while (t->n[leaf].first != BM_NONE) leaf = t->n[leaf].first;
        link_out(t, leaf);
        drop_one(t, leaf);
        if (leaf == id) return BM_OK;
    }
}

bm_status bm_move(bm_tree *t, bm_id id, bm_id folder, bm_id before) {
    const node *x = at(t, id);
    if (x == NULL || id == BM_ROOT || folder_at(t, folder) == NULL) return BM_ERR_ARG;
    if (before != BM_NONE && (at(t, before) == NULL || t->n[before].parent != folder)) return BM_ERR_ARG;
    if (before == id) return BM_OK;
    if (x->url == NULL) {
        for (bm_id p = folder; p != BM_ROOT; p = t->n[p].parent) if (p == id) return BM_ERR_DEPTH;
        int deep = 1, d = 1;
        for (bm_id i = id; i != BM_NONE; i = walk(t, id, i, &d))
            if (t->n[i].url == NULL && d > deep) deep = d;
        if (depth_of(t, folder) + deep > BM_MAX_DEPTH) return BM_ERR_DEPTH;
    }
    index_drop(t, id);
    link_out(t, id);
    link_in(t, id, folder, before);
    index_add(t, id);
    return BM_OK;
}

typedef struct sort_key { const char *title; int link; size_t i; bm_id id; } sort_key;

static int by_title(const void *pa, const void *pb) {
    const sort_key *a = (const sort_key *)pa, *b = (const sort_key *)pb;
    if (a->link != b->link) return a->link - b->link;
    const char *x = a->title, *y = b->title;
    while (*x != '\0' && low(*x) == low(*y)) { ++x; ++y; }
    int c = (int)(unsigned char)low(*x) - (int)(unsigned char)low(*y);
    return c != 0 ? c : (a->i > b->i) - (a->i < b->i);
}

bm_status bm_sort(bm_tree *t, bm_id folder) {
    node *f = folder_at(t, folder);
    if (f == NULL) return BM_ERR_ARG;
    size_t n = 0, k = 0;
    for (bm_id i = f->first; i != BM_NONE; i = t->n[i].next) ++n;
    if (n < 2) return BM_OK;
    sort_key *v = (sort_key *)calloc(n, sizeof *v);
    if (v == NULL) return BM_ERR_OOM;
    for (bm_id i = f->first; i != BM_NONE; i = t->n[i].next, ++k)
        v[k] = (sort_key){ t->n[i].title, t->n[i].url != NULL, k, i };
    qsort(v, n, sizeof *v, by_title);
    f->first = f->last = BM_NONE;
    for (k = 0; k < n; ++k) link_in(t, v[k].id, folder, BM_NONE);
    free(v);
    return BM_OK;
}

/* --- finding --- */

bm_id bm_find_url(const bm_tree *t, const char *url) {
    if (t == NULL || url == NULL) return BM_NONE;
    for (bm_id i = t->url_at[hash(url, 0)]; i != BM_NONE; i = t->n[i].by_url)
        if (strcmp(t->n[i].url, url) == 0) return i;
    return BM_NONE;
}

static int holds(const char *s, const char *word, size_t n) {
    for (; *s != '\0'; ++s) {
        size_t k = 0;
        while (k < n && low(s[k]) == low(word[k])) ++k;
        if (k == n) return 1;
    }
    return 0;
}

size_t bm_search(const bm_tree *t, const char *query, bm_id *out, size_t cap) {
    size_t n = 0;
    if (t == NULL || query == NULL || out == NULL || query[strspn(query, " ")] == '\0') return 0;
    for (bm_id i = BM_ROOT; i != BM_NONE && n < cap; i = walk(t, BM_ROOT, i, NULL)) {
        if (t->n[i].url == NULL) continue;
        int all = 1;
        for (const char *q = query + strspn(query, " "); all && *q != '\0';) {
            size_t k = strcspn(q, " ");
            all = holds(t->n[i].title, q, k) || holds(t->n[i].url, q, k);
            q += k;
            q += strspn(q, " ");
        }
        if (all) out[n++] = i;
    }
    return n;
}

/* --- merging --- */

bm_status bm_merge(bm_tree *dst, bm_id folder, const bm_tree *src, bm_merged *what) {
    bm_merged m = { 0, 0, 0 };
    if (what != NULL) *what = m;
    if (folder_at(dst, folder) == NULL || src == NULL || dst == src) return BM_ERR_ARG;
    if (dst->links + dst->folders + src->links + src->folders > BM_MAX_NODES) return BM_ERR_FULL;
    /* Where each folder of src goes: written when it is met, before its children. */
    bm_id *to = (bm_id *)calloc(src->len, sizeof *to), *made = (bm_id *)calloc(src->len, sizeof *made);
    if (to == NULL || made == NULL) { free(to); free(made); return BM_ERR_OOM; }
    to[BM_ROOT] = folder;
    size_t n_made = 0;
    bm_status st = BM_OK;
    for (bm_id i = walk(src, BM_ROOT, BM_ROOT, NULL); i != BM_NONE; i = walk(src, BM_ROOT, i, NULL)) {
        const node *x = &src->n[i];
        bm_id into = to[x->parent], have = child_with(dst, into, key_of(x), x->url == NULL);
        if (have == BM_NONE) {
            st = bm_add(dst, into, x->title, x->url, x->added, &have);
            if (st != BM_OK) break;
            made[n_made++] = have;
            if (x->url != NULL) ++m.links; else ++m.folders;
        } else if (x->url != NULL) {
            ++m.dups;
        }
        to[i] = have;
    }
    if (st != BM_OK) while (n_made > 0) (void)bm_remove(dst, made[--n_made]);   /* children were made after parents */
    else if (what != NULL) *what = m;
    free(to);
    free(made);
    return st;
}

/* --- codec --- */

/* Writes into buf, or only measures when buf is NULL. */
typedef struct sink { char *buf; size_t n; } sink;

static void put(sink *s, const char *p, size_t n) {
    if (s->buf != NULL) memcpy(s->buf + s->n, p, n);
    s->n += n;
}

static void put_node(sink *s, const node *x) {
    char head[32];
    int n = snprintf(head, sizeof head, "%c%lld\t", x->url != NULL ? 'b' : '+', (long long)x->added);
    if (n <= 0 || (size_t)n >= sizeof head) return;
    put(s, head, (size_t)n);
    if (x->url != NULL) { put(s, x->url, strlen(x->url)); put(s, "\t", 1); }
    put(s, x->title, strlen(x->title));
    put(s, "\n", 1);
}

static void put_tree(sink *s, const bm_tree *t) {
    char head[48];
    int n = snprintf(head, sizeof head, BM_MAGIC "%u\n", BM_VERSION);
    if (n <= 0 || (size_t)n >= sizeof head) return;
    put(s, head, (size_t)n);
    int was = 0, d = 0;                          /* folders open: before this node, at it */
    for (bm_id i = walk(t, BM_ROOT, BM_ROOT, NULL); i != BM_NONE; i = walk(t, BM_ROOT, i, &d)) {
        for (; was > d; --was) put(s, "-\n", 2);
        put_node(s, &t->n[i]);
        was = d + (t->n[i].url == NULL);
    }
}

char *bm_format(const bm_tree *t, size_t *len) {
    if (len != NULL) *len = 0;
    if (t == NULL) return NULL;
    sink s = { NULL, 0 };
    put_tree(&s, t);
    if (s.n > BM_MAX_TEXT) return NULL;
    char *buf = (char *)malloc(s.n + 1);
    if (buf == NULL) return NULL;
    s = (sink){ buf, 0 };
    put_tree(&s, t);
    buf[s.n] = '\0';
    if (len != NULL) *len = s.n;
    return buf;
}

/* "<seconds>\t": the number, and *rest after the tab; -1 when it is not there. */
static int64_t stamp(char *s, char **rest) {
    char *end = NULL;
    long long v = strtoll(s, &end, 10);
    if (end == s || *end != '\t') return -1;
    *rest = end + 1;
    return v;
}

bm_tree *bm_parse(const char *text, size_t len, bm_status *st) {
    bm_status ig;
    if (st == NULL) st = &ig;
    *st = BM_ERR_FORMAT;
    static const char HEAD[] = BM_MAGIC;
    if (text == NULL || len > BM_MAX_TEXT || len < sizeof HEAD || memcmp(text, HEAD, sizeof HEAD - 1) != 0) return NULL;
    const char *end = text + len, *p = (const char *)memchr(text, '\n', len);
    if (text[sizeof HEAD - 1] != '0' + (char)BM_VERSION || p != text + sizeof HEAD) return NULL;
    bm_tree *t = bm_new();
    char *line = (char *)malloc(BM_MAX_URL + BM_MAX_TITLE + 64);
    *st = (t != NULL && line != NULL) ? BM_OK : BM_ERR_OOM;
    bm_id in = BM_ROOT;
    size_t lost = 0;                             /* folders open that could not be made */
    for (++p; *st == BM_OK && p < end;) {
        const char *nl = (const char *)memchr(p, '\n', (size_t)(end - p));
        size_t n = nl != NULL ? (size_t)(nl - p) : (size_t)(end - p);
        if (n > 0 && n < BM_MAX_URL + BM_MAX_TITLE + 64) {
            memcpy(line, p, n);
            line[n] = '\0';
            char *rest = NULL;
            if (line[0] == '-') {
                if (lost > 0) --lost;
                else if (in != BM_ROOT) in = t->n[in].parent;
            } else if (line[0] == '+') {
                int64_t added = stamp(line + 1, &rest);
                bm_id f = BM_NONE;
                bm_status r = (lost > 0 || added < 0) ? BM_ERR_FORMAT : bm_add(t, in, rest, NULL, added, &f);
                if (r == BM_OK) in = f; else ++lost;
                if (r == BM_ERR_OOM) *st = r;
            } else if (line[0] == 'b' && lost == 0) {
                int64_t added = stamp(line + 1, &rest);
                char *tab = added >= 0 ? strchr(rest, '\t') : NULL;
                if (tab != NULL) {
                    *tab = '\0';
                    if (bm_add(t, in, tab + 1, rest, added, NULL) == BM_ERR_OOM) *st = BM_ERR_OOM;
                }
            }
        }
        p = nl != NULL ? nl + 1 : end;
    }
    free(line);
    if (*st != BM_OK) { bm_free(t); return NULL; }
    return t;
}
