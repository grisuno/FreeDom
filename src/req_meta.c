/* req_meta -- see include/req_meta.h and spec/req_meta.md. */
#include "req_meta.h"
#include "request_policy.h"

#include <stdio.h>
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

int rqm_referer(const char *initiator, const char *target, int share, char *out, size_t cap) {
    char oi[RQM_ORIGIN_MAX], ot[RQM_ORIGIN_MAX];
    if (out == NULL || cap == 0) return 0;
    out[0] = '\0';
    if (rqm_origin_of(initiator, oi, sizeof oi) != 0 || rqm_origin_of(target, ot, sizeof ot) != 0)
        return 0;
    size_t on = strlen(oi);
    if (strcmp(oi, ot) != 0) {
        if (!share || origin_is_overlay(oi)) return 0;
        if (oi[4] == 's' && ot[4] != 's') return 0;           /* never https -> http */
        if (on + 2 > cap) return 0;
        memcpy(out, oi, on);
        memcpy(out + on, "/", 2);
        return 1;
    }
    const char *scheme, *a, *b;
    if (authority_of(initiator, &scheme, &a, &b) != 0) return 0;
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

const char *rqm_take_dest(const char *block, rqm_dest *d) {
    *d = RQM_FETCH;
    if (block == NULL || block[0] != ':') return block;
    const char *eol = strchr(block, '\n');
    size_t n = (eol != NULL) ? (size_t)(eol - block) + 1 : strlen(block);
    for (int i = 0; i < RQM_DEST_COUNT; ++i) {
        if (i == RQM_DOCUMENT || i == RQM_IFRAME || i == RQM_WEBSOCKET) continue;
        if (strlen(ROWS[i].line) == n && memcmp(block, ROWS[i].line, n) == 0) *d = (rqm_dest)i;
    }
    return block + n;
}

static _Thread_local rqm_ask g_ask = { RQM_FETCH, NULL };

rqm_ask rqm_set_ask(rqm_ask a) { rqm_ask old = g_ask; g_ask = a; return old; }
rqm_ask rqm_get_ask(void)      { return g_ask; }
