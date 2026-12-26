/*
 * resource_gate -- see include/resource_gate.h and spec/resource_gate.md.
 */
#include "resource_gate.h"

#include <string.h>
#include <strings.h>

typedef struct { const char *p; size_t n; } span;

static span trim(const char *p, size_t n) {
    while (n > 0 && strchr(" \t\r", p[0]) != NULL && p[0] != '\0') { ++p; --n; }
    while (n > 0 && strchr(" \t\r", p[n - 1]) != NULL && p[n - 1] != '\0') --n;
    return (span){ p, n };
}

static int is(span s, const char *word) {
    return strlen(word) == s.n && strncasecmp(s.p, word, s.n) == 0;
}

/* The value of the first header called name; *count = how many there are. */
static span header(const char *lines, const char *name, int *count) {
    const size_t nn = strlen(name);
    span v = { NULL, 0 };
    *count = 0;
    while (lines != NULL && *lines != '\0') {
        const size_t n = strcspn(lines, "\n");
        if (n > nn && lines[nn] == ':' && strncasecmp(lines, name, nn) == 0 && (*count)++ == 0)
            v = trim(lines + nn + 1, n - nn - 1);
        lines += n + (lines[n] == '\n');
    }
    return v;
}

static int is_js(span t) {
    static const char *const JS[] = {
        "text/javascript", "application/javascript", "application/ecmascript", "application/x-ecmascript",
        "application/x-javascript", "text/ecmascript", "text/javascript1.0", "text/javascript1.1", "text/javascript1.2",
        "text/javascript1.3", "text/javascript1.4", "text/javascript1.5", "text/jscript", "text/livescript",
        "text/x-ecmascript", "text/x-javascript",
    };
    for (size_t i = 0; i < sizeof JS / sizeof JS[0]; ++i)
        if (is(t, JS[i])) return 1;
    return 0;
}

static int type_ok(rqm_dest dest, const char *ctype, const char *headers) {
    int count = 0;
    const span h = header(headers, "x-content-type-options", &count);
    if (count == 0) return 1;
    size_t first = 0;
    while (first < h.n && h.p[first] != ',') ++first;
    if (!is(trim(h.p, first), "nosniff")) return 1;
    const span t = ctype != NULL ? trim(ctype, strcspn(ctype, ";")) : (span){ "", 0 };
    if (dest == RQM_STYLE) return is(t, "text/css");
    if (dest == RQM_SCRIPT || dest == RQM_MODULE || dest == RQM_WORKER) return is_js(t);
    return 1;
}

static int policy_ok(rqm_dest dest, const char *initiator, const char *url, const char *headers) {
    int count = 0;
    if (initiator == NULL || initiator[0] == '\0' || strcmp(rqm_mode(dest), "no-cors") != 0) return 1;
    const span v = header(headers, "cross-origin-resource-policy", &count);
    if (count != 1) return 1;
    const rqm_site s = rqm_site_of(initiator, url);
    if (is(v, "same-origin")) return s == RQM_SITE_ORIGIN;
    if (is(v, "same-site")) return s == RQM_SITE_ORIGIN || s == RQM_SITE_SITE;
    return 1;
}

int rsg_admits(rqm_dest dest, const char *initiator, const char *url, const char *ctype, const char *headers) {
    return type_ok(dest, ctype, headers) && policy_ok(dest, initiator, url, headers);
}

rsg_coop_policy rsg_coop(const char *headers) {
    int count = 0;
    span v = header(headers, "cross-origin-opener-policy", &count);
    if (count != 1) return RSG_COOP_NONE;
    size_t n = 0;
    while (n < v.n && v.p[n] != ';') ++n;
    v = trim(v.p, n);
    if (is(v, "same-origin")) return RSG_COOP_SAME_ORIGIN;
    if (is(v, "same-origin-allow-popups")) return RSG_COOP_ALLOW_POPUPS;
    if (is(v, "noopener-allow-popups")) return RSG_COOP_NOOPENER;
    return RSG_COOP_NONE;
}

int rsg_coop_keeps(rsg_coop_policy prev, const char *prev_origin, int fresh, rsg_coop_policy next, const char *next_origin) {
    if (next == RSG_COOP_NOOPENER) return 0;
    if (next == RSG_COOP_NONE)
        return prev == RSG_COOP_NONE || (fresh && (prev == RSG_COOP_ALLOW_POPUPS || prev == RSG_COOP_NOOPENER));
    return prev == next && prev_origin != NULL && next_origin != NULL && prev_origin[0] != '\0'
        && strcmp(prev_origin, next_origin) == 0;
}

void rsg_coop_hop(rsg_coop_hops *h, const char *from, const char *headers) {
    if (h == NULL || h->via != RSG_COOP_NONE) return;
    h->via = rsg_coop(headers);
    if (h->via != RSG_COOP_NONE && rqm_origin_of(from, h->origin, sizeof h->origin) != 0) h->origin[0] = '\0';
}

int rsg_coop_keeps_via(rsg_coop_policy prev, const char *prev_origin, int fresh, const rsg_coop_hops *h,
                       rsg_coop_policy next, const char *next_origin) {
    if (h == NULL || h->via == RSG_COOP_NONE) return rsg_coop_keeps(prev, prev_origin, fresh, next, next_origin);
    return rsg_coop_keeps(prev, prev_origin, fresh, h->via, h->origin) && rsg_coop_keeps(h->via, h->origin, 0, next, next_origin);
}
