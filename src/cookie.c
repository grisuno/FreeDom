#include "cookie.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "request_policy.h"

static char lower(char c) { return (c >= 'A' && c <= 'Z') ? (char)(c + 32) : c; }

static int ieq(ck_str a, const char *b, size_t n) {
    if (a.n != n) return 0;
    for (size_t i = 0; i < n; ++i) if (lower(a.p[i]) != lower(b[i])) return 0;
    return 1;
}
#define IS(a, lit) ieq((a), (lit), sizeof(lit) - 1)

static int starts(ck_str a, const char *lit, size_t n) { return a.n >= n && ieq((ck_str){ a.p, n }, lit, n); }

static int seq(ck_str a, ck_str b) { return a.n == b.n && (a.n == 0 || memcmp(a.p, b.p, a.n) == 0); }

static ck_str trim(ck_str s) {
    while (s.n > 0 && (s.p[0] == ' ' || s.p[0] == '\t')) { ++s.p; --s.n; }
    while (s.n > 0 && (s.p[s.n - 1] == ' ' || s.p[s.n - 1] == '\t')) --s.n;
    return s;
}

static int clean(ck_str s) {
    for (size_t i = 0; i < s.n; ++i) {
        unsigned char c = (unsigned char)s.p[i];
        if (c < 0x20 || c == 0x7f) return 0;       /* TAB too: it separates the jar's fields */
    }
    return 1;
}

/* host is domain, or below it on a label boundary. */
static int domain_match(const char *host, ck_str domain) {
    size_t h = strlen(host);
    if (domain.n == 0 || h < domain.n || !ieq((ck_str){ host + h - domain.n, domain.n }, domain.p, domain.n)) return 0;
    return h == domain.n || host[h - domain.n - 1] == '.';
}

static int is_ip(const char *host) {
    if (strchr(host, ':') != NULL) return 1;
    return host[0] != '\0' && strspn(host, "0123456789.") == strlen(host);
}

/* A name nobody can own ("com", "co.uk"): its site is a label below it. */
static int public_suffix(ck_str d) {
    char probe[300], site[300];
    if (d.n == 0 || d.n > 253) return 1;
    int n = snprintf(probe, sizeof probe, "x.%.*s", (int)d.n, d.p);
    if (n < 0 || (size_t)n >= sizeof probe || rp_site_of(probe, site, sizeof site) != 0) return 1;
    return strlen(site) == d.n + 2;
}

static ck_str default_path(const char *path) {
    static const char root[] = "/";
    const char *slash = NULL;
    size_t end = path != NULL ? strcspn(path, "?#") : 0;
    for (size_t i = 0; i < end; ++i) if (path[i] == '/') slash = path + i;
    if (path == NULL || path[0] != '/' || slash == path) return (ck_str){ root, 1 };
    return (ck_str){ path, (size_t)(slash - path) };
}

int ck_make(ck_str name, ck_str value, const char *domain, const char *cpath, int secure, int http_only,
            long long expires, const char *host, const char *path, ck_cookie *out) {
    if (out == NULL || host == NULL || host[0] == '\0' || name.n == 0 || expires < 0) return -1;
    if (name.n > CK_MAX_PAIR || value.n > CK_MAX_PAIR - name.n || !clean(name) || !clean(value)) return -1;
    if (memchr(name.p, '=', name.n) != NULL || memchr(name.p, ';', name.n) != NULL
        || (value.n > 0 && memchr(value.p, ';', value.n) != NULL)) return -1;
    ck_cookie c = { .name = name, .value = value, .secure = secure != 0, .http_only = http_only != 0, .expires = expires };
    ck_str d = { domain, domain != NULL ? strlen(domain) : 0 };
    if (d.n > 0 && d.p[0] == '.') { ++d.p; --d.n; }
    c.domain = (ck_str){ host, strlen(host) };
    c.host_only = 1;
    if (d.n > 0) {
        if (!domain_match(host, d)) return -1;
        int own = d.n == c.domain.n;
        if (is_ip(host) || public_suffix(d)) { if (!own) return -1; }
        else { c.domain = (ck_str){ host + c.domain.n - d.n, d.n }; c.host_only = 0; }
    }
    c.path = (cpath != NULL && cpath[0] == '/') ? (ck_str){ cpath, strlen(cpath) } : default_path(path);
    if (c.path.n > CK_MAX_ATTR || c.domain.n > 253 || !clean(c.path) || memchr(c.path.p, ';', c.path.n) != NULL) return -1;
    if (starts(name, "__Secure-", 9) && !c.secure) return -1;
    if (starts(name, "__Host-", 7) && !(c.secure && c.host_only && c.path.n == 1)) return -1;
    *out = c;
    return 0;
}

static int from_set(const char *set, const char *host, const char *path, long long now, int response, ck_cookie *out) {
    if (set == NULL || host == NULL || out == NULL) return -1;
    size_t end = strcspn(set, ";");
    const char *eq = (const char *)memchr(set, '=', end);
    if (eq == NULL) return -1;                      /* a nameless cookie: the jar cannot hold one */
    ck_str name = trim((ck_str){ set, (size_t)(eq - set) }), value = trim((ck_str){ eq + 1, end - (size_t)(eq + 1 - set) });
    char dom[CK_MAX_ATTR + 1] = "";
    ck_str cpath = { NULL, 0 };
    int secure = 0, http_only = 0, same_site = CK_SS_NONE;
    long long expires = 0, age = 0;
    int has_age = 0;
    for (const char *p = set + end; *p == ';';) {
        ++p;
        size_t n = strcspn(p, ";");
        const char *q = (const char *)memchr(p, '=', n);
        ck_str k = trim((ck_str){ p, q != NULL ? (size_t)(q - p) : n });
        ck_str v = q != NULL ? trim((ck_str){ q + 1, n - (size_t)(q + 1 - p) }) : (ck_str){ p + n, 0 };
        p += n;
        if (v.n > CK_MAX_ATTR) continue;            /* 5.6: an over-long attribute is ignored */
        if (IS(k, "secure")) secure = 1;
        else if (IS(k, "httponly")) {
            if (!response) return -1;
            http_only = 1;
        } else if (IS(k, "samesite")) same_site = IS(v, "strict") ? CK_SS_STRICT : IS(v, "lax") ? CK_SS_LAX : CK_SS_NONE;
        else if (IS(k, "path")) cpath = v;
        else if (IS(k, "domain")) {
            memcpy(dom, v.p, v.n);
            dom[v.n] = '\0';
        } else if (IS(k, "expires")) {
            long long t = ck_date(v.p, v.n);
            if (t >= 0) expires = t > now ? t : CK_EXPIRED;
        } else if (IS(k, "max-age") && v.n > 0) {
            size_t i = v.p[0] == '-' ? 1 : 0;
            int ok = i < v.n;
            long long a = 0;
            for (; ok && i < v.n; ++i) {
                ok = v.p[i] >= '0' && v.p[i] <= '9';
                if (ok && a < 100000000000LL) a = a * 10 + (v.p[i] - '0');
            }
            if (ok) { has_age = 1; age = v.p[0] == '-' ? -1 : a; }
        }
    }
    if (has_age) expires = age > 0 ? now + age : CK_EXPIRED;
    if (ck_make(name, value, dom, NULL, secure, http_only, expires, host, path, out) != 0) return -1;
    out->same_site = same_site;
    if (cpath.n > 0 && cpath.p[0] == '/') {
        if (!clean(cpath)) return -1;
        out->path = cpath;
    }
    return starts(name, "__Host-", 7) && !(cpath.n == 1 && cpath.p[0] == '/') ? -1 : 0;
}

int ck_from_script(const char *set, const char *host, const char *path, long long now, ck_cookie *out) {
    return from_set(set, host, path, now, 0, out);
}

int ck_from_response(const char *set, const char *host, const char *path, long long now, ck_cookie *out) {
    return from_set(set, host, path, now, 1, out);
}

int ck_parse_line(const char *line, ck_cookie *out) {
    if (line == NULL || out == NULL) return -1;
    static const char MARK[] = "#HttpOnly_";
    memset(out, 0, sizeof *out);
    if (strncmp(line, MARK, sizeof MARK - 1) == 0) { out->http_only = 1; line += sizeof MARK - 1; }
    if (line[0] == '#') return -1;
    ck_str f[7];
    int nf = 0;
    for (const char *p = line; nf < 7; ++nf) {
        size_t n = nf < 6 ? strcspn(p, "\t") : strcspn(p, "\r\n");
        f[nf] = (ck_str){ p, n };
        if (nf < 6) {
            if (p[n] != '\t') return -1;
            p += n + 1;
        }
    }
    out->domain = f[0];
    if (out->domain.n > 0 && out->domain.p[0] == '.') { ++out->domain.p; --out->domain.n; }
    if (out->domain.n == 0 || f[5].n == 0) return -1;
    out->host_only = !IS(f[1], "TRUE");
    out->path = f[2];
    out->secure = IS(f[3], "TRUE");
    for (size_t i = 0; i < f[4].n; ++i) {
        if (f[4].p[i] < '0' || f[4].p[i] > '9') return -1;
        if (out->expires < 1000000000000000LL) out->expires = out->expires * 10 + (f[4].p[i] - '0');
    }
    out->name = f[5];
    out->value = f[6];
    return 0;
}

size_t ck_line(const ck_cookie *c, char *out, size_t cap) {
    if (out != NULL && cap > 0) out[0] = '\0';
    if (c == NULL || out == NULL || cap == 0 || c->name.n == 0 || c->domain.n == 0 || c->path.n == 0) return 0;
    if (c->domain.n > 253 || c->path.n > CK_MAX_ATTR || c->name.n + c->value.n > CK_MAX_PAIR) return 0;
    int n = snprintf(out, cap, "%s%s%.*s\t%s\t%.*s\t%s\t%lld\t%.*s\t%.*s", c->http_only ? "#HttpOnly_" : "",
                     c->host_only ? "" : ".", (int)c->domain.n, c->domain.p, c->host_only ? "FALSE" : "TRUE",
                     (int)c->path.n, c->path.p, c->secure ? "TRUE" : "FALSE", c->expires,
                     (int)c->name.n, c->name.p, (int)c->value.n, c->value.n ? c->value.p : "");
    if (n < 0 || (size_t)n >= cap) { out[0] = '\0'; return 0; }
    return (size_t)n;
}

int ck_applies(const ck_cookie *c, const char *host, const char *path) {
    if (c == NULL || host == NULL) return 0;
    if (c->host_only ? !ieq(c->domain, host, strlen(host)) : !domain_match(host, c->domain)) return 0;
    const char *p = path != NULL && path[0] == '/' ? path : "/";
    size_t n = strcspn(p, "?#");
    if (c->path.n == 0) return 1;
    if (n < c->path.n || memcmp(p, c->path.p, c->path.n) != 0) return 0;
    return n == c->path.n || c->path.p[c->path.n - 1] == '/' || p[c->path.n] == '/';
}

int ck_expired(const ck_cookie *c, long long now) { return c->expires != 0 && c->expires <= now; }

int ck_same(const ck_cookie *a, const ck_cookie *b) {
    return seq(a->name, b->name) && ieq(a->domain, b->domain.p, b->domain.n) && seq(a->path, b->path);
}

int ck_shadowed(const ck_cookie *c, const ck_cookie *old) { return old->http_only && ck_same(c, old); }

/* --- cookie-date (RFC 6265 5.1.1) --- */

static int delimiter(char c) {
    unsigned char u = (unsigned char)c;
    return u == 0x09 || (u >= 0x20 && u <= 0x2f) || (u >= 0x3b && u <= 0x40) || (u >= 0x5b && u <= 0x60) || (u >= 0x7b && u <= 0x7e);
}

/* lo..hi digits at the start of t, not followed by another digit; the value or -1. */
static int digits(ck_str t, size_t lo, size_t hi, size_t *used) {
    size_t i = 0;
    int v = 0;
    while (i < t.n && i < hi && t.p[i] >= '0' && t.p[i] <= '9') v = v * 10 + (t.p[i++] - '0');
    if (i < lo || (i < t.n && t.p[i] >= '0' && t.p[i] <= '9')) return -1;
    *used = i;
    return v;
}

static int hms(ck_str t, int *h, int *m, int *s) {
    int *v[3] = { h, m, s };
    for (int i = 0; i < 3; ++i) {
        size_t u = 0;
        *v[i] = digits(t, 1, 2, &u);
        if (*v[i] < 0) return 0;
        t.p += u;
        t.n -= u;
        if (i < 2) {
            if (t.n == 0 || t.p[0] != ':') return 0;
            ++t.p;
            --t.n;
        }
    }
    return 1;
}

static long long days_from_civil(long long y, int m, int d) {
    y -= m <= 2;
    long long era = y / 400, yoe = y - era * 400;
    long long doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    return era * 146097 + yoe * 365 + yoe / 4 - yoe / 100 + doy - 719468;
}

long long ck_date(const char *s, size_t n) {
    static const char MON[] = "janfebmaraprmayjunjulaugsepoctnovdec";
    int h = -1, mi = 0, sec = 0, day = -1, mon = -1, year = -1;
    if (s == NULL) return -1;
    for (size_t i = 0; i < n;) {
        while (i < n && delimiter(s[i])) ++i;
        size_t from = i, u = 0;
        while (i < n && !delimiter(s[i])) ++i;
        ck_str t = { s + from, i - from };
        int v, a, b, c;
        if (t.n == 0) break;
        if (h < 0 && hms(t, &a, &b, &c)) { h = a; mi = b; sec = c; continue; }
        if (day < 0 && (v = digits(t, 1, 2, &u)) >= 0) { day = v; continue; }
        if (mon < 0 && t.n >= 3) {
            for (int k = 0; k < 12 && mon < 0; ++k) if (ieq((ck_str){ t.p, 3 }, MON + k * 3, 3)) mon = k + 1;
            if (mon > 0) continue;
        }
        if (year < 0 && (v = digits(t, 2, 4, &u)) >= 0) year = v;
    }
    if (year >= 70 && year <= 99) year += 1900;
    else if (year >= 0 && year <= 69) year += 2000;
    static const int LEN[] = { 31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (h < 0 || h > 23 || mi > 59 || sec > 59 || mon < 1 || day < 1 || year < 1601 || day > LEN[mon - 1]) return -1;
    if (mon == 2 && day == 29 && (year % 4 != 0 || (year % 100 == 0 && year % 400 != 0))) return -1;
    long long t = days_from_civil(year, mon, day) * 86400 + h * 3600 + mi * 60 + sec;
    return t > 0 ? t : CK_EXPIRED;
}

char *ck_document(const char *const *lines, size_t n, const char *host, const char *path, long long now,
                  int http_only) {
    if (n > SIZE_MAX / sizeof(ck_cookie) - 1) return NULL;
    ck_cookie *c = (ck_cookie *)calloc(n + 1, sizeof *c);
    if (c == NULL) return NULL;
    size_t k = 0, need = 1;
    for (size_t i = 0; i < n; ++i) {
        ck_cookie x;
        if (ck_parse_line(lines[i], &x) != 0 || (x.http_only && !http_only) || ck_expired(&x, now) || !ck_applies(&x, host, path)) continue;
        size_t at = k++;
        while (at > 0 && c[at - 1].path.n < x.path.n) { c[at] = c[at - 1]; --at; }
        c[at] = x;
        need += x.name.n + x.value.n + 3;
    }
    char *out = (char *)malloc(need);
    size_t o = 0;
    for (size_t i = 0; out != NULL && i < k; ++i) {
        if (i > 0) { out[o++] = ';'; out[o++] = ' '; }
        memcpy(out + o, c[i].name.p, c[i].name.n);
        o += c[i].name.n;
        out[o++] = '=';
        if (c[i].value.n) memcpy(out + o, c[i].value.p, c[i].value.n);
        o += c[i].value.n;
    }
    if (out != NULL) out[o] = '\0';
    free(c);
    return out;
}

unsigned ck_clears(const char *headers) {
    static const char NAME[] = "clear-site-data:";
    unsigned what = 0;
    for (const char *l = headers; l != NULL && *l != '\0'; ) {
        const char *end = l + strcspn(l, "\n");
        if ((size_t)(end - l) >= sizeof NAME - 1 && strncasecmp(l, NAME, sizeof NAME - 1) == 0) {
            const char *p = l + sizeof NAME - 1;
            while (p < end) {
                const size_t part = strcspn(p, ",\n");
                ck_str t = { p, part };
                while (t.n > 0 && (*t.p == ' ' || *t.p == '\t')) { ++t.p; --t.n; }
                while (t.n > 0 && strchr(" \t\r", t.p[t.n - 1]) != NULL) --t.n;
                if (t.n == 9 && memcmp(t.p, "\"cookies\"", 9) == 0) what |= CK_CLEAR_COOKIES;
                else if (t.n == 9 && memcmp(t.p, "\"storage\"", 9) == 0) what |= CK_CLEAR_STORAGE;
                else if (t.n == 3 && memcmp(t.p, "\"*\"", 3) == 0) what |= CK_CLEAR_COOKIES | CK_CLEAR_STORAGE;
                p += part + 1;
            }
        }
        l = *end == '\n' ? end + 1 : end;
    }
    return what;
}
