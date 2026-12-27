/* req_meta -- see include/req_meta.h and spec/req_meta.md. */
#define _GNU_SOURCE
#include "req_meta.h"
#include "request_policy.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#define ACCEPT_DOC   "text/html,application/xhtml+xml,application/xml;q=0.9,*/*;q=0.8"
#define ACCEPT_IMAGE "image/avif,image/webp,image/png,image/svg+xml,image/*;q=0.8,*/*;q=0.5"
#define ACCEPT_FONT  "application/font-woff2;q=1.0,application/font-woff;q=0.9,*/*;q=0.8"
#define ACCEPT_MEDIA "video/webm,video/ogg,video/*;q=0.9,application/ogg;q=0.7,audio/*;q=0.6,*/*;q=0.5"

static const struct dest_row {
    const char *accept, *token, *mode, *priority, *line;
} ROWS[RQM_DEST_COUNT] = {
    [RQM_DOCUMENT]  = { ACCEPT_DOC,         "document", "navigate",  "u=0, i", ":document\n" },
    [RQM_IFRAME]    = { ACCEPT_DOC,         "iframe",   "navigate",  "u=4",    ":iframe\n" },
    [RQM_STYLE]     = { "text/css,*/*;q=0.1", "style",  "no-cors",   "u=2",    ":style\n" },
    [RQM_SCRIPT]    = { "*/*",              "script",   "no-cors",   NULL,     ":script\n" },
    [RQM_MODULE]    = { "*/*",              "script",   "cors",      NULL,     ":module\n" },
    [RQM_IMAGE]     = { ACCEPT_IMAGE,       "image",    "no-cors",   "u=5, i", ":image\n" },
    [RQM_FONT]      = { ACCEPT_FONT,        "font",     "cors",      NULL,     ":font\n" },
    [RQM_MEDIA]     = { ACCEPT_MEDIA,       "video",    "no-cors",   NULL,     ":media\n" },
    [RQM_WORKER]    = { "*/*",              "worker",   "same-origin", NULL,   ":worker\n" },
    [RQM_FETCH]     = { "*/*",              "empty",    "cors",      "u=4",    ":fetch\n" },
    [RQM_XHR]       = { "*/*",              "empty",    "cors",      NULL,     ":xhr\n" },
    [RQM_BEACON]    = { "*/*",              "empty",    "no-cors",   "u=6",    ":beacon\n" },
    [RQM_WEBSOCKET] = { "*/*",              "empty",    "websocket", NULL,     ":websocket\n" },
};

static const struct dest_row *row_of(rqm_dest d) {
    return &ROWS[((unsigned)d < (unsigned)RQM_DEST_COUNT) ? d : RQM_FETCH];
}

const char *rqm_accept(rqm_dest d)     { return row_of(d)->accept; }
const char *rqm_dest_token(rqm_dest d) { return row_of(d)->token; }
const char *rqm_mode(rqm_dest d)       { return row_of(d)->mode; }
const char *rqm_priority(rqm_dest d)   { return row_of(d)->priority; }
const char *rqm_dest_line(rqm_dest d)  { return row_of(d)->line; }
int rqm_is_navigation(rqm_dest d)      { return d == RQM_DOCUMENT || d == RQM_IFRAME; }

/* Splits url into its canonical scheme and the [a, b) authority without user info. */
static int authority_of(const char *url, const char **scheme, const char **a, const char **b) {
    static const struct { const char *text, *scheme; } S[] = {
        { "https://", "https" }, { "http://", "http" }, { "wss://", "https" }, { "ws://", "http" },
    };
    if (url == NULL) return -1;
    for (size_t i = 0; i < sizeof S / sizeof S[0]; ++i) {
        size_t n = strlen(S[i].text);
        if (strncasecmp(url, S[i].text, n) != 0) continue;
        const char *p = url + n, *e = p + strcspn(p, "/?#\\");
        for (const char *q = p; q < e; ++q) if (*q == '@') p = q + 1;
        if (p == e) return -1;
        *scheme = S[i].scheme; *a = p; *b = e;
        return 0;
    }
    return -1;
}

int rqm_origin_of(const char *url, char *out, size_t cap) {
    const char *scheme, *a, *b;
    if (out == NULL || cap == 0) return -1;
    out[0] = '\0';
    if (authority_of(url, &scheme, &a, &b) != 0) return -1;
    const char *dflt = (scheme[4] == 's') ? ":443" : ":80";
    size_t n = (size_t)(b - a), dn = strlen(dflt);
    for (size_t k = 0; k < n; ++k)
        if ((unsigned char)a[k] <= ' ' || (unsigned char)a[k] >= 0x7f) return -1;
    /* host [":" digits], an IPv6 host in brackets: anything else names no origin. */
    const char *close = (n > 0 && a[0] == '[') ? memchr(a, ']', n) : NULL;
    size_t h = (close != NULL) ? (size_t)(close - a) + 1 : 0;
    while (h < n && a[h] != ':') ++h;
    for (size_t k = h + 1; k < n; ++k) if (a[k] < '0' || a[k] > '9') return -1;
    if (n - h <= 1 || (n - h == dn && memcmp(a + h, dflt, dn) == 0)) n = h;   /* none or the default */
    size_t sn = strlen(scheme);
    if (n == 0 || a[0] == ':' || n >= cap || sn + 3 >= cap - n) return -1;
    memcpy(out, scheme, sn);
    memcpy(out + sn, "://", 3);
    for (size_t i = 0; i < n; ++i)
        out[sn + 3 + i] = (char)((a[i] >= 'A' && a[i] <= 'Z') ? a[i] + ('a' - 'A') : a[i]);
    out[sn + 3 + n] = '\0';
    return 0;
}

rqm_site rqm_site_of(const char *initiator, const char *target) {
    char oi[RQM_ORIGIN_MAX], ot[RQM_ORIGIN_MAX];
    if (initiator == NULL || initiator[0] == '\0') return RQM_SITE_NONE;
    if (rqm_origin_of(initiator, oi, sizeof oi) != 0 || rqm_origin_of(target, ot, sizeof ot) != 0)
        return RQM_SITE_CROSS;
    if (strcmp(oi, ot) == 0) return RQM_SITE_ORIGIN;
    size_t s = strcspn(oi, ":");
    if (strcspn(ot, ":") != s) return RQM_SITE_CROSS;         /* schemeful same-site */
    return rp_same_site(oi, ot) ? RQM_SITE_SITE : RQM_SITE_CROSS;
}

const char *rqm_site_token(rqm_site s) {
    switch (s) {
        case RQM_SITE_NONE:   return "none";
        case RQM_SITE_ORIGIN: return "same-origin";
        case RQM_SITE_SITE:   return "same-site";
        case RQM_SITE_CROSS:  break;
    }
    return "cross-site";
}

/* An overlay service never tells another origin that the user came from it. */
static int origin_is_overlay(const char *origin) {
    const char *h = strstr(origin, "://");
    h = (h != NULL) ? h + 3 : origin;
    size_t n = strcspn(h, ":");
    return (n > 6 && memcmp(h + n - 6, ".onion", 6) == 0)
        || (n > 4 && memcmp(h + n - 4, ".i2p", 4) == 0);
}

/* "origin/" (stripped) into out. */
static int origin_only(const char *oi, char *out, size_t cap) {
    size_t on = strlen(oi);
    if (on + 2 > cap) return 0;
    memcpy(out, oi, on);
    memcpy(out + on, "/", 2);
    return 1;
}

/* The initiator's URL without credentials or fragment (Referrer Policy 8.4); a path that is not
 * plain ASCII or does not fit is dropped to the origin. */
static int full_url(const char *initiator, const char *oi, char *out, size_t cap) {
    const char *scheme, *a, *b;
    if (authority_of(initiator, &scheme, &a, &b) != 0) return 0;
    size_t on = strlen(oi);
    size_t pn = strcspn(b, "#");
    for (size_t i = 0; i < pn; ++i)
        if ((unsigned char)b[i] <= ' ' || (unsigned char)b[i] >= 0x7f) { pn = 0; break; }
    int slash = (pn == 0 || b[0] != '/');
    if (pn >= cap || on + 2 > cap - pn) { pn = 0; slash = 1; if (on + 2 > cap) return 0; }
    memcpy(out, oi, on);
    if (slash) out[on++] = '/';
    memcpy(out + on, b, pn);
    out[on + pn] = '\0';
    return 1;
}

int rqm_referer_policy(const char *initiator, const char *target, int share, rqm_rpolicy p,
                       char *out, size_t cap) {
    char oi[RQM_ORIGIN_MAX], ot[RQM_ORIGIN_MAX];
    if (out == NULL || cap == 0) return 0;
    out[0] = '\0';
    if (rqm_origin_of(initiator, oi, sizeof oi) != 0 || rqm_origin_of(target, ot, sizeof ot) != 0)
        return 0;
    int same = (strcmp(oi, ot) == 0);
    int downgrade = (oi[4] == 's' && ot[4] != 's');
    if (!same && (!share || origin_is_overlay(oi) || downgrade)) return 0;   /* the doctrine's cap */
    int full;
    switch (p) {
        case RQM_RP_NO_REFERRER:               return 0;
        case RQM_RP_SAME_ORIGIN:               if (!same) return 0; full = 1; break;
        case RQM_RP_ORIGIN:
        case RQM_RP_STRICT_ORIGIN:             full = 0; break;
        case RQM_RP_NO_REFERRER_WHEN_DOWNGRADE:
        case RQM_RP_UNSAFE_URL:                full = 1; break;
        case RQM_RP_ORIGIN_WHEN_CROSS_ORIGIN:
        case RQM_RP_UNSET:
        case RQM_RP_STRICT_ORIGIN_WHEN_CROSS_ORIGIN:
        case RQM_RP_COUNT:
        default:                               full = same; break;
    }
    return full ? full_url(initiator, oi, out, cap) : origin_only(oi, out, cap);
}

int rqm_referer(const char *initiator, const char *target, int share, char *out, size_t cap) {
    return rqm_referer_policy(initiator, target, share, RQM_RP_DEFAULT, out, cap);
}

static const char *const RP_TOKENS[RQM_RP_COUNT] = {
    "", "no-referrer", "no-referrer-when-downgrade", "same-origin", "origin", "strict-origin",
    "origin-when-cross-origin", "strict-origin-when-cross-origin", "unsafe-url"
};

static int ws_char(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f'; }

/* One token, blanks trimmed, ASCII case-insensitive. */
static rqm_rpolicy rp_token(const char *s, size_t n) {
    while (n > 0 && ws_char(s[0])) { s++; n--; }
    while (n > 0 && ws_char(s[n - 1])) n--;
    for (int i = 1; i < RQM_RP_COUNT; ++i)
        if (strlen(RP_TOKENS[i]) == n && strncasecmp(s, RP_TOKENS[i], n) == 0) return (rqm_rpolicy)i;
    return RQM_RP_UNSET;
}

rqm_rpolicy rqm_rp_parse(const char *s, size_t n) {
    rqm_rpolicy last = RQM_RP_UNSET;
    if (s == NULL) return last;
    size_t i = 0;
    while (i <= n) {
        size_t j = i;
        while (j < n && s[j] != ',') j++;
        rqm_rpolicy t = rp_token(s + i, j - i);
        if (t != RQM_RP_UNSET) last = t;
        i = j + 1;
    }
    return last;
}

rqm_rpolicy rqm_rp_meta(const char *s, size_t n) {
    if (s == NULL) return RQM_RP_UNSET;
    for (size_t i = 0; i < n; ++i) if (s[i] == ',') return RQM_RP_UNSET;
    static const struct { const char *k; rqm_rpolicy p; } legacy[] = {
        { "never", RQM_RP_NO_REFERRER }, { "default", RQM_RP_STRICT_ORIGIN_WHEN_CROSS_ORIGIN },
        { "always", RQM_RP_UNSAFE_URL }, { "origin-when-crossorigin", RQM_RP_ORIGIN_WHEN_CROSS_ORIGIN },
    };
    size_t a = 0, b = n;
    while (a < b && ws_char(s[a])) a++;
    while (b > a && ws_char(s[b - 1])) b--;
    for (size_t i = 0; i < sizeof legacy / sizeof legacy[0]; ++i)
        if (strlen(legacy[i].k) == b - a && strncasecmp(s + a, legacy[i].k, b - a) == 0) return legacy[i].p;
    return rp_token(s + a, b - a);
}

/* An attribute's value inside the tag [p, e): name=value, quoted or not. 1 when found. */
static int attr_of(const char *p, const char *e, const char *name, const char **v, size_t *vn) {
    size_t nl = strlen(name);
    while (p < e) {
        while (p < e && (ws_char(*p) || *p == '/')) p++;
        const char *k = p;
        while (p < e && !ws_char(*p) && *p != '=' && *p != '/' && *p != '>') p++;
        size_t kn = (size_t)(p - k);
        while (p < e && ws_char(*p)) p++;
        const char *val = p;
        size_t valn = 0;
        if (p < e && *p == '=') {
            p++;
            while (p < e && ws_char(*p)) p++;
            if (p < e && (*p == '"' || *p == '\'')) {
                char q = *p++;
                val = p;
                while (p < e && *p != q) p++;
                valn = (size_t)(p - val);
                if (p < e) p++;
            } else {
                val = p;
                while (p < e && !ws_char(*p) && *p != '>') p++;
                valn = (size_t)(p - val);
            }
        }
        if (kn == nl && strncasecmp(k, name, nl) == 0) { *v = val; *vn = valn; return 1; }
        if (kn == 0 && p < e) p++;   /* always advance */
    }
    return 0;
}

rqm_rpolicy rqm_rp_from_html(const char *html, size_t n) {
    rqm_rpolicy last = RQM_RP_UNSET;
    if (html == NULL) return last;
    if (n > RQM_RP_SCAN_MAX) n = RQM_RP_SCAN_MAX;
    const char *p = html, *end = html + n;
    while (p < end) {
        const char *lt = memchr(p, '<', (size_t)(end - p));
        if (lt == NULL) break;
        if (end - lt >= 4 && memcmp(lt, "<!--", 4) == 0) {         /* a comment hides its markup */
            const char *c = lt + 4;
            while (c + 3 <= end && memcmp(c, "-->", 3) != 0) c++;
            if (c + 3 > end) break;
            p = c + 3;
            continue;
        }
        const char *gt = memchr(lt, '>', (size_t)(end - lt));
        if (gt == NULL) break;
        if (gt - lt > 5 && strncasecmp(lt + 1, "meta", 4) == 0 && (ws_char(lt[5]) || lt[5] == '/')) {
            const char *v, *c;
            size_t vn, cn;
            if (attr_of(lt + 5, gt, "name", &v, &vn) && vn == 8 && strncasecmp(v, "referrer", 8) == 0
                && attr_of(lt + 5, gt, "content", &c, &cn)) {
                rqm_rpolicy r = rqm_rp_meta(c, cn);
                if (r != RQM_RP_UNSET) last = r;
            }
        }
        p = gt + 1;
    }
    return last;
}

rqm_rpolicy rqm_rp_from_headers(const char *lines) {
    static const char name[] = "referrer-policy:";
    rqm_rpolicy last = RQM_RP_UNSET;
    while (lines != NULL && *lines != '\0') {
        const size_t n = strcspn(lines, "\n");
        if (n >= sizeof name - 1 && strncasecmp(lines, name, sizeof name - 1) == 0) {
            rqm_rpolicy p = rqm_rp_parse(lines + sizeof name - 1, n - (sizeof name - 1));
            if (p != RQM_RP_UNSET) last = p;
        }
        lines += n + (lines[n] == '\n');
    }
    return last;
}

rqm_rpolicy rqm_rp_document(rqm_rpolicy header, const char *html, size_t n) {
    rqm_rpolicy own = rqm_rp_from_html(html, n);
    return own != RQM_RP_UNSET ? own : header;
}

int rqm_origin(const char *initiator, const char *target, rqm_dest d, const char *method,
               int share, char *out, size_t cap) {
    if (out == NULL || cap < sizeof "null") return 0;
    out[0] = '\0';
    if (initiator == NULL || initiator[0] == '\0') return 0;
    int get = (method == NULL || strcasecmp(method, "GET") == 0 || strcasecmp(method, "HEAD") == 0);
    rqm_site site = rqm_site_of(initiator, target);
    int cors = (strcmp(rqm_mode(d), "cors") == 0);
    if (get && d != RQM_WEBSOCKET && !(cors && site != RQM_SITE_ORIGIN)) return 0;
    char oi[RQM_ORIGIN_MAX];
    if (rqm_origin_of(initiator, oi, sizeof oi) != 0
        || (site != RQM_SITE_ORIGIN && (!share || origin_is_overlay(oi)))
        || strlen(oi) >= cap) {
        memcpy(out, "null", sizeof "null");
        return 1;
    }
    memcpy(out, oi, strlen(oi) + 1);
    return 1;
}

static int nonce_ch(char c) { return c > ' ' && c < 0x7f; }

const char *rqm_take_ask(const char *block, rqm_ask *a) {
    a->dest = RQM_FETCH;
    a->inserted = 0;
    a->own_rp = RQM_RP_UNSET;
    a->nonce[0] = '\0';
    if (block == NULL || block[0] != ':') return block;
    const size_t n = strcspn(block, "\n"), name = strcspn(block, "+~=\n");
    for (int i = 0; i < RQM_DEST_COUNT; ++i) {
        if (i == RQM_DOCUMENT || i == RQM_IFRAME || i == RQM_WEBSOCKET) continue;
        if (strlen(ROWS[i].line) - 1 == name && memcmp(block, ROWS[i].line, name) == 0) a->dest = (rqm_dest)i;
    }
    size_t at = name;
    if (at < n && block[at] == '+') { a->inserted = 1; ++at; }
    if (at + 1 < n && block[at] == '~' && block[at + 1] > '0' && block[at + 1] < '0' + RQM_RP_COUNT) {
        a->own_rp = block[at + 1] - '0';
        at += 2;
    }
    if (at < n && block[at] == '=' && n - at - 1 < sizeof a->nonce) {
        memcpy(a->nonce, block + at + 1, n - at - 1);
        a->nonce[n - at - 1] = '\0';
        for (const char *c = a->nonce; *c != '\0'; ++c)
            if (!nonce_ch(*c)) { a->nonce[0] = '\0'; break; }
    }
    return block + n + (block[n] == '\n');
}

const char *rqm_take_dest(const char *block, rqm_dest *d) {
    rqm_ask a = { .dest = RQM_FETCH };
    const char *rest = rqm_take_ask(block, &a);
    *d = a.dest;
    return rest;
}

const char *rqm_ask_line(rqm_dest d, const char *nonce, int inserted, int own_rp, char out[RQM_NONCE_MAX + 16]) {
    const char *line = rqm_dest_line(d);
    size_t at = strlen(line) - 1, n = nonce != NULL ? strlen(nonce) : 0;
    memcpy(out, line, at);
    if (inserted) out[at++] = '+';
    if (own_rp > RQM_RP_UNSET && own_rp < RQM_RP_COUNT) { out[at++] = '~'; out[at++] = (char)('0' + own_rp); }
    int ok = n > 0 && n < RQM_NONCE_MAX;
    for (size_t i = 0; ok && i < n; ++i) ok = nonce_ch(nonce[i]);
    if (ok) {
        out[at++] = '=';
        memcpy(out + at, nonce, n);
        at += n;
    }
    out[at++] = '\n';
    out[at] = '\0';
    return out;
}

int rqm_after_redirect(const char *initiator, const char *asked, int share, const char *headers, int *rpolicy,
                       char said[RQM_REFERER_MAX]) {
    if (!rqm_referer_policy(initiator, asked, share, (rqm_rpolicy)*rpolicy, said, RQM_REFERER_MAX)) {
        *rpolicy = RQM_RP_NO_REFERRER;
        return 0;
    }
    const rqm_rpolicy own = headers != NULL ? rqm_rp_from_headers(headers) : RQM_RP_UNSET;
    if (own != RQM_RP_UNSET) *rpolicy = (int)own;
    return 1;
}

int rqm_ask_rpolicy(const rqm_ask *a, int document) { return a->own_rp != RQM_RP_UNSET ? a->own_rp : document; }

rqm_rpolicy rqm_rp_attr(const char *s, size_t n) { return s != NULL ? rp_token(s, n) : RQM_RP_UNSET; }

int rqm_ask_own(rqm_ask *out, const rqm_ask *a) {
    *out = *a;
    out->initiator = a->initiator != NULL ? strdup(a->initiator) : NULL;
    out->csp = a->csp != NULL ? strdup(a->csp) : NULL;
    out->csp_self = a->csp_self != NULL ? strdup(a->csp_self) : NULL;
    if ((a->initiator == NULL || out->initiator != NULL) && (a->csp == NULL || out->csp != NULL)
        && (a->csp_self == NULL || out->csp_self != NULL)) return 0;
    rqm_ask_free(out);
    return -1;
}

void rqm_ask_free(rqm_ask *a) {
    free((char *)(uintptr_t)a->initiator);
    free((char *)(uintptr_t)a->csp);
    free((char *)(uintptr_t)a->csp_self);
    a->initiator = a->csp = a->csp_self = NULL;
}

static _Thread_local rqm_ask g_ask = { .dest = RQM_FETCH };

rqm_ask rqm_set_ask(rqm_ask a) { rqm_ask old = g_ask; g_ask = a; return old; }
rqm_ask rqm_get_ask(void)      { return g_ask; }
