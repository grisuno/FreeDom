/* data_refs -- see include/data_refs.h and spec/data_refs.md. */
#include "data_refs.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char IMG[] = "data:image/";
#define IMG_LEN (sizeof IMG - 1)

static int is_ws(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f'; }
static int lower(char c) { return (c >= 'A' && c <= 'Z') ? c + 32 : c; }

static int is_image_url(const char *s, size_t n) {
    if (n < IMG_LEN) return 0;
    for (size_t i = 0; i < IMG_LEN; ++i) if (lower(s[i]) != IMG[i]) return 0;
    return 1;
}

static uint64_t fnv(const char *s, size_t n, uint64_t h) {
    for (size_t i = 0; i < n; ++i) h = (h ^ (unsigned char)s[i]) * UINT64_C(0x100000001b3);
    return h;
}

int dr_is_ref(const char *s) { return s != NULL && strncmp(s, DR_SCHEME, sizeof DR_SCHEME - 1) == 0; }

const char *dr_find(const dr_table *t, const char *ref) {
    if (t == NULL || !dr_is_ref(ref)) return NULL;
    for (size_t i = 0; i < t->n; ++i) if (strcmp(t->v[i].key, ref) == 0) return t->v[i].url;
    return NULL;
}

const char *dr_add(dr_table *t, const char *url, size_t len) {
    if (t == NULL || url == NULL || !is_image_url(url, len) || memchr(url, '\0', len) != NULL) return NULL;
    char key[DR_KEY_MAX];
    int r = snprintf(key, sizeof key, DR_SCHEME "%016llx%016llx-%zu",
                     (unsigned long long)fnv(url, len, UINT64_C(0xcbf29ce484222325)),
                     (unsigned long long)fnv(url, len, UINT64_C(0x9e3779b97f4a7c15)), len);
    if (r < 0 || (size_t)r >= sizeof key) return NULL;
    for (size_t i = 0; i < t->n; ++i)
        if (strcmp(t->v[i].key, key) == 0)
            return (t->v[i].len == len && memcmp(t->v[i].url, url, len) == 0) ? t->v[i].key : NULL;
    if (t->n >= DR_MAX_ENTRIES || len > DR_MAX_BYTES - t->bytes) return NULL;
    if (t->v == NULL) {      /* fixed: a borrowed reference stays valid while the table grows */
        t->v = (dr_entry *)calloc(DR_MAX_ENTRIES, sizeof *t->v);
        if (t->v == NULL) return NULL;
        t->cap = DR_MAX_ENTRIES;
    }
    char *own = (char *)malloc(len + 1);      /* len <= DR_MAX_BYTES */
    if (own == NULL) return NULL;
    memcpy(own, url, len);
    own[len] = '\0';
    dr_entry *e = &t->v[t->n++];
    memcpy(e->key, key, sizeof key);
    e->url = own;
    e->len = len;
    t->bytes += len;
    return e->key;
}

void dr_clear(dr_table *t) {
    if (t == NULL) return;
    for (size_t i = 0; i < t->n; ++i) free(t->v[i].url);
    free(t->v);
    memset(t, 0, sizeof *t);
}

static int hex(char c) {
    int l = lower(c);
    return (l >= '0' && l <= '9') ? l - '0' : (l >= 'a' && l <= 'f') ? l - 'a' + 10 : -1;
}

/* Decodes the escape whose backslash is s[i] into out, never more bytes than it reads.
 * Index past it. */
static size_t escape(const char *s, size_t i, size_t e, char *out, size_t *n) {
    size_t j = i + 1;
    if (j >= e) return e;
    if (s[j] == '\r' && j + 1 < e && s[j + 1] == '\n') return j + 2;
    if (s[j] == '\n' || s[j] == '\r' || s[j] == '\f') return j + 1;      /* a continued line */
    uint32_t cp = 0;
    size_t k = j;
    while (k < e && k - j < 6 && hex(s[k]) >= 0) cp = cp * 16 + (uint32_t)hex(s[k++]);
    if (k == j) { out[(*n)++] = s[j]; return j + 1; }
    if (k < e && is_ws(s[k])) k += (s[k] == '\r' && k + 1 < e && s[k + 1] == '\n') ? 2 : 1;
    if (cp == 0 || cp > 0x7f) cp = '?';       /* a data: URL is ASCII: anything else breaks it anyway */
    out[(*n)++] = (char)cp;
    return k;
}

/* Reads the url() argument that starts at s[a]: its unescaped content into buf (room for e - a) and
 * the index past ')' into *end. -1 for a bad or unterminated token. */
static int argument(const char *s, size_t a, size_t e, char *buf, size_t *n, size_t *end) {
    size_t j = a;
    *n = 0;
    while (j < e && is_ws(s[j])) ++j;
    if (j >= e) return -1;
    char q = (s[j] == '"' || s[j] == '\'') ? s[j++] : '\0';
    for (;;) {
        if (j >= e) return -1;
        char c = s[j];
        if (q != '\0' ? c == q : (c == ')' || is_ws(c))) break;
        if (q != '\0' ? (c == '\n' || c == '\r' || c == '\f') : (c == '"' || c == '\'' || c == '(')) return -1;
        if (c == '\\') j = escape(s, j, e, buf, n);
        else { buf[(*n)++] = c; ++j; }
    }
    if (q != '\0') ++j;
    while (j < e && is_ws(s[j])) ++j;
    if (j >= e || s[j] != ')') return -1;
    *end = j + 1;
    return 0;
}

static int ident_ch(char c) {
    int l = lower(c);
    return (l >= 'a' && l <= 'z') || (c >= '0' && c <= '9') || c == '-' || c == '_' || (unsigned char)c >= 0x80;
}

/* Index past the comment or string that starts at i; i itself when none does. */
static size_t skip_token(const char *s, size_t i, size_t e) {
    if (s[i] == '/' && i + 1 < e && s[i + 1] == '*') {
        for (size_t j = i + 2; j + 1 < e; ++j) if (s[j] == '*' && s[j + 1] == '/') return j + 2;
        return e;
    }
    if (s[i] != '"' && s[i] != '\'') return i;
    for (size_t j = i + 1; j < e; ++j) {
        if (s[j] == '\\') { ++j; continue; }
        if (s[j] == s[i] || s[j] == '\n' || s[j] == '\r' || s[j] == '\f') return j + 1;
    }
    return e;
}

/* The start of the argument of a url( token at i, 0 when there is none. */
static size_t url_open(const char *s, size_t i, size_t e) {
    if (e - i < 4 || lower(s[i]) != 'u' || lower(s[i + 1]) != 'r' || lower(s[i + 2]) != 'l' || s[i + 3] != '(')
        return 0;
    return (i > 0 && ident_ch(s[i - 1])) ? 0 : i + 4;
}

/* A cheap no: most sheets hold no data:image/ at all. */
static int may_hold(const char *s, size_t n) {
    for (const char *p = s, *e = s + n; (p = memchr(p, ':', (size_t)(e - p))) != NULL; ++p)
        if (p - s >= 4 && is_image_url(p - 4, (size_t)(e - p) + 4)) return 1;
    return 0;
}

char *dr_lift(dr_table *t, const char *css, size_t len, size_t *outlen) {
    if (t == NULL || css == NULL || outlen == NULL || len < DR_MIN_LEN || len == (size_t)-1 || !may_hold(css, len))
        return NULL;
    char *out = (char *)malloc(len + 1), *buf = (char *)malloc(len + 1);
    size_t from = 0, i = 0, o = 0, lifted = 0;
    while (out != NULL && buf != NULL && i < len) {
        size_t j = skip_token(css, i, len);
        if (j != i) { i = j; continue; }
        size_t a = url_open(css, i, len), n = 0, end = 0;
        if (a == 0) { ++i; continue; }
        if (argument(css, a, len, buf, &n, &end) != 0) { i = a; continue; }
        const char *key = (n >= DR_MIN_LEN) ? dr_add(t, buf, n) : NULL;
        if (key != NULL) {       /* a reference is shorter than what it replaces: out never outgrows css */
            size_t kn = strlen(key);
            memcpy(out + o, css + from, i - from);
            o += i - from;
            memcpy(out + o, "url(\"", 5);
            memcpy(out + o + 5, key, kn);
            memcpy(out + o + 5 + kn, "\")", 2);
            o += kn + 7;
            from = end;
            ++lifted;
        }
        i = end;
    }
    free(buf);
    if (out == NULL || lifted == 0) { free(out); return NULL; }
    memcpy(out + o, css + from, len - from);
    o += len - from;
    out[o] = '\0';
    *outlen = o;
    return out;
}

int dr_expand(const dr_table *t, const char *text, char *out, size_t cap) {
    size_t o = 0;
    if (cap == 0) return -1;
    while (*text != '\0') {
        const dr_entry *e = NULL;
        for (size_t i = 0; e == NULL && dr_is_ref(text) && i < t->n; ++i)
            if (strncmp(text, t->v[i].key, strlen(t->v[i].key)) == 0) e = &t->v[i];
        const char *put = (e != NULL) ? e->url : text;
        for (size_t n = (e != NULL) ? e->len : 1; n > 0; --n, ++put) {
            unsigned char c = (unsigned char)*put;
            if (cap - o < 5) { out[0] = '\0'; return -1; }
            if (e != NULL && (c < 0x20 || c == 0x7f)) {      /* back inside url("..."): CSS escapes */
                o += (size_t)snprintf(out + o, 5, "\\%x ", c);
                continue;
            }
            if (e != NULL && (c == '"' || c == '\\')) out[o++] = '\\';
            out[o++] = *put;
        }
        text += (e != NULL) ? strlen(e->key) : 1;
    }
    out[o] = '\0';
    return (int)o;
}
