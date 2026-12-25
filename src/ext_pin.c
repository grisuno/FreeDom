/* ext_pin -- see include/ext_pin.h and spec/ext_install.md. */
#include "ext_pin.h"

#include <stdio.h>
#include <string.h>

/* One dot-separated part as a number (leading zeros and any length allowed) at *p. */
static size_t part(const char **p, const char **digits) {
    const char *s = *p;
    while (*s == '0') ++s;
    size_t n = 0;
    while (s[n] >= '0' && s[n] <= '9') ++n;
    *digits = s;
    s += n;
    s += strcspn(s, ".");
    *p = *s == '.' ? s + 1 : s;
    return n;
}

int xpn_version_cmp(const char *a, const char *b) {
    if (a == NULL) a = "";
    if (b == NULL) b = "";
    while (*a != '\0' || *b != '\0') {
        const char *x, *y;
        size_t n = part(&a, &x), m = part(&b, &y);
        if (n != m) return n < m ? -1 : 1;
        int c = n > 0 ? memcmp(x, y, n) : 0;
        if (c != 0) return c < 0 ? -1 : 1;
    }
    return 0;
}

static size_t token(const char **p, const char **t) {
    while (**p == ',' || **p == ' ') ++*p;
    *t = *p;
    size_t n = strcspn(*p, ",");
    *p += n;
    while (n > 0 && (*t)[n - 1] == ' ') --n;
    return n;
}

static int asks_more(const char *had, const char *next) {
    const char *t, *h;
    for (size_t n; (n = token(&next, &t)) > 0;) {
        int found = 0;
        const char *p = had;
        for (size_t m; !found && (m = token(&p, &h)) > 0;) found = m == n && memcmp(t, h, n) == 0;
        if (!found) return 1;
    }
    return 0;
}

unsigned xpn_judge(const xpn_rec *had, const xpn_rec *next, int proven, const char *had_perms, const char *next_perms) {
    if (had == NULL || next == NULL) return 0;
    if (had->sha256[0] != '\0' && strcmp(had->sha256, next->sha256) == 0) return XPN_SAME;
    unsigned f = 0;
    if (!proven && had->from[0] != '\0' && strcmp(had->from, next->from) != 0) f |= XPN_OTHER_SOURCE;
    int c = xpn_version_cmp(next->version, had->version);
    if (c == 0) f |= XPN_REWRITTEN;
    if (c < 0) f |= XPN_OLDER;
    if (asks_more(had_perms != NULL ? had_perms : "", next_perms != NULL ? next_perms : "")) f |= XPN_ASKS_MORE;
    return f;
}

static void put(char *out, size_t *n, const char *s) {
    size_t l = strlen(s), sep = *n ? 1u : 0u;
    if (*n + sep + l >= XPN_SAY_MAX) return;      /* cannot happen with the sentences below */
    if (sep) out[(*n)++] = ' ';
    memcpy(out + *n, s, l + 1);
    *n += l;
}

size_t xpn_say(unsigned flags, const xpn_rec *had, const xpn_rec *next, char out[XPN_SAY_MAX]) {
    char b[XPN_SAY_MAX / 2];
    size_t n = 0;
    out[0] = '\0';
    if (had == NULL || next == NULL) return 0;
    if (flags & XPN_SAME) put(out, &n, "This is the package you already have.");
    if (flags & XPN_OTHER_SOURCE) {
        snprintf(b, sizeof b, "Warning: the one you have came from %.100s and this one comes from %.100s.", had->from,
                 next->from[0] != '\0' ? next->from : "somewhere unknown");
        put(out, &n, b);
    }
    if (flags & XPN_REWRITTEN) put(out, &n, "Warning: it has the version number of the one you have, but not its contents.");
    if (flags & XPN_OLDER) {
        snprintf(b, sizeof b, "Warning: it is older than the one you have (%.40s).", had->version);
        put(out, &n, b);
    }
    if (flags & XPN_ASKS_MORE) put(out, &n, "It asks for permissions the one you have does not.");
    return n;
}

static size_t index_of(const xpn_list *l, const char *id) {
    size_t i = 0;
    while (l != NULL && i < l->n && strcmp(l->v[i].id, id) != 0) ++i;
    return i;
}

const xpn_rec *xpn_find(const xpn_list *l, const char *id) {
    if (l == NULL || id == NULL) return NULL;
    size_t i = index_of(l, id);
    return i < l->n ? &l->v[i] : NULL;
}

void xpn_drop(xpn_list *l, const char *id) {
    if (l == NULL || id == NULL) return;
    size_t i = index_of(l, id);
    if (i >= l->n) return;
    memmove(&l->v[i], &l->v[i + 1], (l->n - i - 1) * sizeof l->v[0]);
    --l->n;
}

static int plain(const char *s, size_t cap) {
    size_t n = 0;
    for (; n < cap && s[n] != '\0'; ++n)
        if ((unsigned char)s[n] < 0x20 || s[n] == 0x7f) return 0;
    return n < cap;
}

static int is_hex(const char *s) {
    size_t n = 0;
    while ((s[n] >= '0' && s[n] <= '9') || (s[n] >= 'a' && s[n] <= 'f')) ++n;
    return n == XPN_HEX && s[n] == '\0';
}

static int storable(const xpn_rec *r) {
    return r->id[0] != '\0' && plain(r->id, sizeof r->id) && plain(r->version, sizeof r->version) &&
           plain(r->from, sizeof r->from) && memchr(r->sha256, '\0', sizeof r->sha256) != NULL && is_hex(r->sha256);
}

int xpn_put(xpn_list *l, const xpn_rec *r) {
    if (l == NULL || r == NULL || !storable(r)) return -1;
    const xpn_rec copy = *r;          /* r may be one of the list */
    xpn_drop(l, copy.id);
    if (l->n >= XPN_MAX) xpn_drop(l, l->v[0].id);
    l->v[l->n++] = copy;
    return 0;
}

static const char HEAD[] = "pins 1\n";

size_t xpn_write(const xpn_list *l, char *out, size_t cap) {
    size_t n = sizeof HEAD - 1;
    if (l == NULL || out == NULL || cap <= n) return (size_t)-1;
    memcpy(out, HEAD, sizeof HEAD);
    for (size_t i = 0; i < l->n; ++i) {
        const xpn_rec *r = &l->v[i];
        int k = snprintf(out + n, cap - n, "%s\t%s\t%s\t%s\n", r->id, r->version, r->sha256, r->from);
        if (k < 0 || (size_t)k >= cap - n) return (size_t)-1;
        n += (size_t)k;
    }
    return n;
}

static int field(const char **p, const char *end, char stop, char *out, size_t cap) {
    const char *e = memchr(*p, stop, (size_t)(end - *p));
    if (e == NULL || (size_t)(e - *p) >= cap) return -1;
    memcpy(out, *p, (size_t)(e - *p));
    out[e - *p] = '\0';
    *p = e + 1;
    return 0;
}

int xpn_read(const char *s, size_t n, xpn_list *l) {
    if (l == NULL) return -1;
    memset(l, 0, sizeof *l);
    if (s == NULL || n < sizeof HEAD - 1 || memcmp(s, HEAD, sizeof HEAD - 1) != 0) return -1;
    const char *p = s + sizeof HEAD - 1, *end = s + n;
    while (p < end) {
        xpn_rec r;
        memset(&r, 0, sizeof r);
        if (l->n >= XPN_MAX || field(&p, end, '\t', r.id, sizeof r.id) != 0 ||
            field(&p, end, '\t', r.version, sizeof r.version) != 0 || field(&p, end, '\t', r.sha256, sizeof r.sha256) != 0 ||
            field(&p, end, '\n', r.from, sizeof r.from) != 0 || xpn_find(l, r.id) != NULL || xpn_put(l, &r) != 0) {
            memset(l, 0, sizeof *l);
            return -1;
        }
    }
    return 0;
}
