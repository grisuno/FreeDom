#include "header_ops.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static char low(char c) { return (c >= 'A' && c <= 'Z') ? (char)(c + 32) : c; }

static int same(const char *a, size_t n, const char *b, size_t m) {
    if (n != m) return 0;
    for (size_t i = 0; i < n; ++i) if (low(a[i]) != low(b[i])) return 0;
    return 1;
}

static int in_list(const char *const *l, size_t n, const char *name, size_t len) {
    for (size_t i = 0; i < n; ++i) if (same(l[i], strlen(l[i]), name, len)) return 1;
    return 0;
}

#define IN(l, name, len) in_list(l, sizeof l / sizeof l[0], name, len)

static int name_ok(const char *s, size_t n) {
    if (s == NULL || n == 0 || n >= HO_NAME_MAX) return 0;
    for (size_t i = 0; i < n; ++i) {
        char c = low(s[i]);
        if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) continue;
        if (c == '\0' || strchr("!#$%&'*+-.^_`|~", c) == NULL) return 0;
    }
    return 1;
}

int ho_allowed(ho_side side, char op, const char *name, size_t len) {
    static const char *const framing[] = { "host", "content-length", "transfer-encoding", "connection", "keep-alive",
        "te", "trailer", "upgrade", "expect", "proxy-authorization", "proxy-connection", "proxy-authenticate" };
    static const char *const appendable[] = { "accept", "accept-language",
        "access-control-request-headers", "cache-control", "content-language", "forwarded", "if-match", "if-none-match",
        "via", "want-digest", "x-forwarded-for" };   /* Chrome's, less what libcurl writes by itself */
    if ((op != '-' && op != '=' && op != '+') || !name_ok(name, len) || IN(framing, name, len)) return 0;
    if (side == HO_RESPONSE) return !same(name, len, "set-cookie", 10) && !same(name, len, "location", 8);
    if (same(name, len, "cookie", 6)) return op == '-';
    return op != '+' || IN(appendable, name, len);
}

int ho_add(char *block, size_t cap, ho_side side, char op, const char *name, size_t nl,
           const char *value, size_t vl) {
    if (block == NULL || !ho_allowed(side, op, name, nl)) return -1;
    if (op == '-') vl = 0;
    else if (value == NULL || vl == 0 || vl > HO_VALUE_MAX) return -1;
    for (size_t i = 0; i < vl; ++i)
        if (((unsigned char)value[i] < 0x20 && value[i] != '\t') || value[i] == 0x7f) return -1;
    size_t n = strlen(block), need = 1 + nl + (op == '-' ? 0 : 2 + vl) + 1;
    if (n >= cap || need >= cap - n) return -1;
    char *o = block + n;
    *o++ = op;
    for (size_t i = 0; i < nl; ++i) *o++ = low(name[i]);
    if (op != '-') {
        *o++ = ':';
        *o++ = ' ';
        memcpy(o, value, vl);
        o += vl;
    }
    *o++ = '\n';
    *o = '\0';
    return 0;
}

int ho_next(const char **p, ho_op *out) {
    const char *s = *p;
    while (s != NULL && *s == '\n') ++s;   /* a blank line is no operation */
    if (s == NULL || *s == '\0') { *p = s; return 0; }
    const char *e = strchr(s, '\n');
    if (e == NULL) e = s + strlen(s);
    out->op = *s;
    out->name = s + 1;
    const char *c = (*s != '-') ? memchr(s, ':', (size_t)(e - s)) : NULL;
    out->name_len = (size_t)((c != NULL ? c : e) - out->name);
    out->value = (c != NULL && e - c >= 2) ? c + 2 : e;
    out->value_len = (size_t)(e - out->value);
    *p = (*e == '\n') ? e + 1 : e;
    return 1;
}

int ho_removes(const char *block, const char *name) {
    ho_op o;
    while (ho_next(&block, &o)) if (o.op == '-' && same(o.name, o.name_len, name, strlen(name))) return 1;
    return 0;
}

void ho_merge(char *dst, size_t cap, const char *src, int same_ext) {
    ho_op s;
    const char *before = dst + strlen(dst);   /* another extension's: only what was there counts */
    while (ho_next(&src, &s)) {
        int seen = 0, removed = 0;
        const char *q = dst;
        ho_op d;
        while ((same_ext || q < before) && ho_next(&q, &d)) {
            if (!same(d.name, d.name_len, s.name, s.name_len)) continue;
            seen = 1;
            removed |= d.op == '-';
        }
        if (removed || (seen && (s.op != '+' || !same_ext))) continue;
        size_t n = strlen(dst), len = 1 + s.name_len + (s.op == '-' ? 0 : 2 + s.value_len) + 1;
        if (n >= cap || len >= cap - n) continue;
        memcpy(dst + n, s.name - 1, len);
        dst[n + len] = '\0';
    }
}

/* The line at s: its end, and the length of its name (0 when it has none). */
static const char *line_at(const char *s, size_t *name_len) {
    const char *e = strchr(s, '\n');
    if (e == NULL) e = s + strlen(s);
    const char *c = memchr(s, ':', (size_t)(e - s));
    *name_len = (c != NULL) ? (size_t)(c - s) : 0;
    return e;
}

char *ho_apply(const char *lines, const char *block) {
    if (lines == NULL) lines = "";
    if (block == NULL) block = "";
    size_t a = strlen(lines), b = strlen(block);
    if (a > SIZE_MAX / 4 || b > SIZE_MAX / 4) return NULL;
    size_t room = a + b + 2;
    char *out = (char *)malloc(room);
    if (out == NULL) return NULL;
    size_t n = 0;
    for (const char *s = lines; *s != '\0';) {
        size_t nl = 0;
        const char *e = line_at(s, &nl);
        int drop = 0;
        const char *q = block;
        ho_op o;
        while (nl > 0 && !drop && ho_next(&q, &o)) drop = o.op != '+' && same(o.name, o.name_len, s, nl);
        if (!drop && e > s) {
            if ((size_t)(e - s) + 2 > room - n) { free(out); return NULL; }
            memcpy(out + n, s, (size_t)(e - s));
            n += (size_t)(e - s);
            out[n++] = '\n';
        }
        s = (*e == '\n') ? e + 1 : e;
    }
    ho_op o;
    while (ho_next(&block, &o)) {
        if (o.op == '-') continue;
        if (o.name_len + o.value_len + 4 > room - n) { free(out); return NULL; }
        memcpy(out + n, o.name, o.name_len);
        n += o.name_len;
        out[n++] = ':';
        out[n++] = ' ';
        memcpy(out + n, o.value, o.value_len);
        n += o.value_len;
        out[n++] = '\n';
    }
    out[n] = '\0';
    return out;
}

long ho_value(const char *lines, const char *name, char *out, size_t cap) {
    for (const char *s = lines; s != NULL && *s != '\0';) {
        size_t nl = 0;
        const char *e = line_at(s, &nl);
        if (nl > 0 && same(s, nl, name, strlen(name))) {
            const char *v = s + nl + 1;
            while (v < e && (*v == ' ' || *v == '\t')) ++v;
            if ((size_t)(e - v) >= cap) return -1;
            memcpy(out, v, (size_t)(e - v));
            out[e - v] = '\0';
            return (long)(e - v);
        }
        s = (*e == '\n') ? e + 1 : e;
    }
    return -1;
}

int ho_cors_admits(const char *lines, const char *origin) {
    static const char name[] = "access-control-allow-origin";
    const char *v = NULL;
    size_t vl = 0;
    for (const char *s = lines; s != NULL && *s != '\0';) {
        size_t nl = 0;
        const char *e = line_at(s, &nl);
        if (nl > 0 && same(s, nl, name, sizeof name - 1)) {
            if (v != NULL) return 0;
            v = s + nl + 1;
            while (v < e && (*v == ' ' || *v == '\t')) ++v;
            for (vl = (size_t)(e - v); vl > 0 && (v[vl - 1] == ' ' || v[vl - 1] == '\t' || v[vl - 1] == '\r'); --vl) { }
        }
        s = (*e == '\n') ? e + 1 : e;
    }
    if (v == NULL || origin == NULL || origin[0] == '\0') return 0;
    return (vl == 1 && v[0] == '*') || (vl == strlen(origin) && memcmp(v, origin, vl) == 0);
}
