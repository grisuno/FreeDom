/*
 * ext_inject -- one answer out of many windows (include/ext_inject.h, spec/ext_inject.md). Pure.
 */
#include "ext_inject.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "json_lite.h"

enum { ST_WAIT = 0, ST_VALUE, ST_ERROR, ST_GONE };

typedef struct xj_target {
    uint32_t uid, frame;
    int      st;
    char    *json;
    size_t   len;
} xj_target;

typedef struct xj_slot {
    uint64_t  id, call;      /* id 0: free */
    uint32_t  caller;
    uint16_t  ext;
    size_t    n, bytes;
    xj_target t[XJ_MAX_TARGETS];
} xj_slot;

struct xj_table {
    xj_slot  s[XJ_MAX_OPEN];
    uint64_t next;
};

xj_table *xj_new(void) { return (xj_table *)calloc(1, sizeof(xj_table)); }

static void slot_clear(xj_slot *s) {
    for (size_t i = 0; i < s->n; ++i) free(s->t[i].json);
    memset(s, 0, sizeof *s);
}

void xj_free(xj_table *t) {
    if (t == NULL) return;
    for (size_t i = 0; i < XJ_MAX_OPEN; ++i) slot_clear(&t->s[i]);
    free(t);
}

void xj_done_free(xj_done *d) {
    if (d == NULL) return;
    free(d->data);
    memset(d, 0, sizeof *d);
}

size_t xj_live(const xj_table *t) {
    size_t n = 0;
    for (size_t i = 0; t != NULL && i < XJ_MAX_OPEN; ++i) n += t->s[i].id != 0;
    return n;
}

uint64_t xj_open(xj_table *t, uint32_t caller, uint16_t ext, uint64_t call, const uint32_t *uids,
                 const uint32_t *frames, size_t n) {
    if (t == NULL || uids == NULL || frames == NULL || n == 0 || n > XJ_MAX_TARGETS || call > XJ_MAX_ID
        || t->next >= XJ_MAX_ID)
        return 0;
    for (size_t i = 0; i < n; ++i) if (uids[i] == 0) return 0;
    for (size_t k = 0; k < XJ_MAX_OPEN; ++k) {
        xj_slot *s = &t->s[k];
        if (s->id != 0) continue;
        s->id = ++t->next;
        s->call = call;
        s->caller = caller;
        s->ext = ext;
        s->n = n;
        for (size_t i = 0; i < n; ++i) { s->t[i].uid = uids[i]; s->t[i].frame = frames[i]; }
        return s->id;
    }
    return 0;
}

int xj_parse(const char *d, size_t len, uint64_t *id, const char **body, size_t *blen) {
    if (d == NULL || id == NULL || body == NULL || blen == NULL || len < 5 || d[0] != 'I' || d[1] != '\t') return 0;
    size_t i = 2;
    uint64_t n = 0;
    for (; i < len && i < 18 && d[i] >= '0' && d[i] <= '9'; ++i) n = n * 10u + (uint64_t)(d[i] - '0');
    if (i == 2 || d[2] == '0' || n > XJ_MAX_ID || i >= len || d[i] != '\t') return 0;
    ++i;
    if (len - i < 2 || (d[i] != '0' && d[i] != '1')) return 0;
    *id = n;
    *body = d + i;
    *blen = len - i;
    return 1;
}

/* Builds the caller's answer when nobody is awaited any more. 1 done (the slot is freed), 0 not
 * yet. OOM: data is NULL and the slot is freed; the caller of the API still learns who asked. */
static int finish(xj_slot *s, xj_done *out) {
    size_t cap = 96, got = 0;
    for (size_t i = 0; i < s->n; ++i) {
        if (s->t[i].st == ST_WAIT) return 0;
        got += s->t[i].st != ST_GONE;
        cap += s->t[i].len + 48;
    }
    memset(out, 0, sizeof *out);
    out->caller = s->caller;
    out->ext = s->ext;
    char *p = (char *)malloc(cap);
    if (p != NULL) {
        size_t n = 0;
        if (got == 0) {
            n = (size_t)snprintf(p, cap, "B\t%llu\t\"The tab was closed.\"", (unsigned long long)s->call);
        } else {
            n = (size_t)snprintf(p, cap, "b\t%llu\t[", (unsigned long long)s->call);
            for (size_t i = 0, first = 1; i < s->n; ++i) {
                const xj_target *t = &s->t[i];
                if (t->st == ST_GONE) continue;
                /* cap holds 48 bytes per entry: the fixed text is at most 36 */
                n += (size_t)snprintf(p + n, cap - n, "%s{\"frameId\":%u,\"%s\":", first ? "" : ",", (unsigned)t->frame,
                                      t->st == ST_VALUE ? "result" : "error");
                memcpy(p + n, t->json, t->len);
                n += t->len;
                p[n++] = '}';
                first = 0;
            }
            p[n++] = ']';
            p[n] = '\0';
        }
        out->data = p;
        out->len = n;
    }
    slot_clear(s);
    return 1;
}

static int json_ok(const char *j, size_t n, int must_string) {
    jsl_doc *d = jsl_parse(j, n, JSL_LARGE);
    int ok = d != NULL && (!must_string || jsl_type_of(d, jsl_root(d)) == JSL_STRING);
    jsl_free(d);
    return ok;
}

static int put_text(xj_target *t, int st, const char *j, size_t n) {
    if (n == (size_t)-1 || (t->json = (char *)malloc(n + 1)) == NULL) return -1;
    memcpy(t->json, j, n);
    t->json[n] = '\0';
    t->len = n;
    t->st = st;
    return 0;
}

int xj_answer(xj_table *t, uint64_t id, uint32_t uid, uint16_t ext, const char *body, size_t blen, xj_done *out) {
    if (t == NULL || id == 0 || uid == 0 || body == NULL || out == NULL || blen < 2) return -1;
    for (size_t k = 0; k < XJ_MAX_OPEN; ++k) {
        xj_slot *s = &t->s[k];
        if (s->id != id) continue;
        if (s->ext != ext) return -1;
        for (size_t i = 0; i < s->n; ++i) {
            xj_target *g = &s->t[i];
            if (g->uid != uid || g->st != ST_WAIT) continue;
            static const char bad[] = "\"the result is not serializable or too large\"";
            size_t n = blen - 1;
            int ok = n <= XJ_MAX_BYTES - s->bytes && json_ok(body + 1, n, body[0] == '0');
            if (ok) s->bytes += n;
            if ((ok ? put_text(g, body[0] == '1' ? ST_VALUE : ST_ERROR, body + 1, n)
                    : put_text(g, ST_ERROR, bad, sizeof bad - 1)) != 0)
                g->st = ST_GONE;
            return finish(s, out);
        }
        return -1;
    }
    return -1;
}

size_t xj_gone(xj_table *t, uint32_t uid, uint64_t id, xj_done *out, size_t cap) {
    size_t c = 0;
    if (t == NULL || uid == 0 || out == NULL) return 0;
    for (size_t k = 0; k < XJ_MAX_OPEN && c < cap; ++k) {
        xj_slot *s = &t->s[k];
        if (s->id == 0 || (id != 0 && s->id != id)) continue;
        if (id == 0 && s->caller == uid) { slot_clear(s); continue; }
        int hit = 0;
        for (size_t i = 0; i < s->n; ++i)
            if (s->t[i].uid == uid && s->t[i].st == ST_WAIT) { s->t[i].st = ST_GONE; hit = 1; }
        if (hit) c += (size_t)finish(s, &out[c]);
    }
    return c;
}

void xj_bg_gone(xj_table *t, uint16_t ext) {
    for (size_t k = 0; t != NULL && k < XJ_MAX_OPEN; ++k)
        if (t->s[k].id != 0 && t->s[k].caller == XJ_BG && t->s[k].ext == ext) slot_clear(&t->s[k]);
}
