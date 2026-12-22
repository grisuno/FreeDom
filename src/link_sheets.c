/*
 * link_sheets -- see include/link_sheets.h and spec/link_sheets.md.
 */
#define _GNU_SOURCE

#include "link_sheets.h"

#include <stdlib.h>
#include <string.h>

struct lks_set {
    lks_entry e[LKS_MAX];
    size_t    n;
    uint32_t  next_id;
};

static char lower(char c) { return (c >= 'A' && c <= 'Z') ? (char)(c + 32) : c; }

static int is_space(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f';
}

/* Whitespace-separated token test, ASCII case-insensitive; want is lowercase. */
static int has_token(const char *list, const char *want) {
    if (list == NULL) return 0;
    for (const char *p = list; *p != '\0';) {
        while (is_space(*p)) ++p;
        const char *w = want;
        while (*w != '\0' && lower(*p) == *w) { ++p; ++w; }
        if (*w == '\0' && (*p == '\0' || is_space(*p))) return 1;
        while (*p != '\0' && !is_space(*p)) ++p;
    }
    return 0;
}

lks_kind lks_classify(const char *rel, const char *href, const char *as) {
    if (rel == NULL || href == NULL || href[0] == '\0') return LKS_NONE;
    if (has_token(rel, "stylesheet")) return has_token(rel, "alternate") ? LKS_NONE : LKS_SHEET;
    if (has_token(rel, "preload")) {
        if (has_token(as, "style")) return LKS_PRELOAD_STYLE;
        if (has_token(as, "script")) return LKS_PRELOAD_SCRIPT;
    }
    return LKS_NONE;
}

static void entry_clear(lks_entry *e) {
    free(e->url);
    free(e->media);
    free(e->text);
    free(e->src);
    memset(e, 0, sizeof *e);
}

lks_set *lks_new(void) {
    lks_set *s = (lks_set *)calloc(1, sizeof *s);
    if (s != NULL) s->next_id = 1;
    return s;
}

void lks_free(lks_set *s) {
    if (s == NULL) return;
    for (size_t i = 0; i < s->n; ++i) entry_clear(&s->e[i]);
    free(s);
}

static int same_text(const char *a, const char *b) {
    return (a == NULL || b == NULL) ? a == b : strcmp(a, b) == 0;
}

int lks_applies(const lks_entry *e) {
    return e != NULL && e->kind == LKS_SHEET && e->state == LKS_READY && !e->disabled && e->len > 0;
}

static size_t find_entry(const lks_set *s, const lks_item *it, const unsigned char *used, size_t hint) {
    for (size_t k = 0; k < s->n; ++k) {
        size_t i = (hint + k) % s->n;       /* an unchanged list matches at once */
        if (!used[i] && s->e[i].node == it->node && s->e[i].kind == it->kind
            && strcmp(s->e[i].url, it->url) == 0) return i;
    }
    return LKS_MAX;
}

/* The applied entries, in order, with their media: what the composed text is a function of. */
static int composition_differs(const lks_entry *a, size_t na, const lks_entry *b, size_t nb) {
    size_t i = 0, j = 0;
    for (;;) {
        while (i < na && !lks_applies(&a[i])) ++i;
        while (j < nb && !lks_applies(&b[j])) ++j;
        if (i == na || j == nb) return i != na || j != nb;
        if (a[i].id != b[j].id || !same_text(a[i].media, b[j].media)) return 1;
        ++i;
        ++j;
    }
}

int lks_sync(lks_set *s, const lks_item *items, size_t n) {
    if (s == NULL || (items == NULL && n > 0)) return -1;
    if (n > LKS_MAX) n = LKS_MAX;
    unsigned char used[LKS_MAX] = { 0 };
    lks_entry *out = (lks_entry *)calloc(n > 0 ? n : 1, sizeof *out);
    size_t *from = (size_t *)calloc(n > 0 ? n : 1, sizeof *from);
    int ok = out != NULL && from != NULL;
    uint32_t id = s->next_id;
    for (size_t k = 0; ok && k < n; ++k) {
        const lks_item *it = &items[k];
        size_t i = find_entry(s, it, used, k);
        from[k] = i;
        if (i < LKS_MAX) {
            used[i] = 1;
            out[k] = s->e[i];
            out[k].media = NULL;             /* re-read below; the old copy stays the set's */
        } else {
            out[k].id = id++;
            out[k].node = it->node;
            out[k].kind = it->kind;
            if ((out[k].url = strdup(it->url)) == NULL) ok = 0;
        }
        out[k].disabled = it->disabled != 0;
        if (it->media != NULL && (out[k].media = strdup(it->media)) == NULL) ok = 0;
    }
    if (!ok) {
        for (size_t k = 0; out != NULL && from != NULL && k < n; ++k) {
            free(out[k].media);
            if (from[k] >= LKS_MAX) free(out[k].url);
        }
        free(out);
        free(from);
        return -1;
    }
    int changed = composition_differs(s->e, s->n, out, n);
    for (size_t i = 0; i < s->n; ++i) {
        if (used[i]) free(s->e[i].media);    /* the rest of the entry moved to out */
        else entry_clear(&s->e[i]);
    }
    memset(s->e, 0, sizeof s->e);
    memcpy(s->e, out, n * sizeof *out);
    s->n = n;
    s->next_id = id;
    free(out);
    free(from);
    return changed;
}

size_t lks_count(const lks_set *s) { return s != NULL ? s->n : 0; }

const lks_entry *lks_at(const lks_set *s, size_t i) {
    return (s != NULL && i < s->n) ? &s->e[i] : NULL;
}

const lks_entry *lks_take_new(lks_set *s) {
    for (size_t i = 0; s != NULL && i < s->n; ++i)
        if (s->e[i].state == LKS_NEW) {
            s->e[i].state = LKS_PENDING;
            return &s->e[i];
        }
    return NULL;
}

static char *dup_text(const char *text, size_t len) {
    if (text == NULL || len == (size_t)-1) return NULL;
    char *t = (char *)malloc(len + 1);
    if (t == NULL) return NULL;
    memcpy(t, text, len);
    t[len] = '\0';
    return t;
}

int lks_deliver(lks_set *s, uint32_t id, const char *text, size_t len) {
    for (size_t i = 0; s != NULL && i < s->n; ++i) {
        lks_entry *e = &s->e[i];
        if (e->id != id || e->state != LKS_PENDING) continue;
        e->state = LKS_FAILED;
        if (text == NULL) return 0;
        if ((e->text = dup_text(text, len)) == NULL) return -1;
        e->len = len;
        e->state = LKS_READY;
        return 0;
    }
    return -1;
}

static lks_entry *ready_sheet(lks_set *s, uint32_t id) {
    for (size_t i = 0; s != NULL && i < s->n; ++i)
        if (s->e[i].id == id && s->e[i].kind == LKS_SHEET && s->e[i].state == LKS_READY) return &s->e[i];
    return NULL;
}

int lks_keep_source(lks_set *s, uint32_t id, const char *src, size_t len) {
    lks_entry *e = ready_sheet(s, id);
    if (e == NULL) return -1;
    char *t = dup_text(src, len);
    if (src != NULL && t == NULL) return -1;
    free(e->src);
    e->src = t;
    e->src_len = t != NULL ? len : 0;
    return 0;
}

int lks_replace(lks_set *s, uint32_t id, const char *text, size_t len) {
    lks_entry *e = ready_sheet(s, id);
    char *t = e != NULL ? dup_text(text, len) : NULL;
    if (t == NULL) return -1;
    free(e->text);
    e->text = t;
    e->len = len;
    return 0;
}
