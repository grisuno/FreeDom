/*
 * frame_policy -- see include/frame_policy.h and spec/frame_policy.md.
 */
#include "frame_policy.h"

#include "csp_internal.h"
#include "csp_match.h"

static span trim(span s) {
    while (s.n > 0 && is_ws(s.p[0])) { ++s.p; --s.n; }
    while (s.n > 0 && is_ws(s.p[s.n - 1])) --s.n;
    return s;
}

static int same_text(span a, span b) {
    if (a.n != b.n) return 0;
    for (size_t i = 0; i < a.n; ++i)
        if (lower(a.p[i]) != lower(b.p[i])) return 0;
    return 1;
}

/* X-Frame-Options (HTML 7.4.3): all its values are one set. */
static int xfo_ok(const char *hdrs, const char *self, const char *const *up, size_t n) {
    static const char H[] = "x-frame-options:";
    if (hdrs == NULL) return 1;
    span rest = { hdrs, strlen(hdrs) }, line, v, first = { NULL, 0 };
    int known = 0, mixed = 0;
    while (next_part(&rest, '\n', &line)) {
        if (!starts(line, H)) continue;
        span vals = { line.p + (sizeof H - 1), line.n - (sizeof H - 1) };
        while (next_part(&vals, ',', &v)) {
            v = trim(v);
            if (is(v, "deny") || is(v, "sameorigin") || is(v, "allowall")) known = 1;
            if (first.p == NULL) first = v;
            else if (!same_text(first, v)) mixed = 1;
        }
    }
    if (first.p == NULL) return 1;
    if (mixed) return !known;
    if (is(first, "deny")) return 0;
    if (!is(first, "sameorigin")) return 1;
    for (size_t i = 0; i < n; ++i)
        if (strcmp(up[i], self) != 0 || strcmp(self, "null") == 0) return 0;
    return 1;
}

int frp_embed_ok(const char *hdrs, const char *csp, const char *self, const char *const *ancestors, size_t n) {
    if (self == NULL || (ancestors == NULL && n > 0)) return 0;
    if (!cspm_has_ancestors(csp)) return xfo_ok(hdrs, self, ancestors, n);
    for (size_t i = 0; i < n; ++i)
        if (!cspm_ancestor_ok(csp, ancestors[i], self)) return 0;
    return 1;
}

unsigned frp_sandbox(const char *tokens, size_t n) {
    static const struct { const char *name; unsigned bit; } KEEP[] = {
        { "allow-scripts", FRP_SCRIPTS }, { "allow-same-origin", FRP_SAME_ORIGIN }, { "allow-popups", FRP_POPUPS },
        { "allow-forms", FRP_FORMS }, { "allow-top-navigation", FRP_TOP_NAV },
        { "allow-top-navigation-by-user-activation", FRP_TOP_NAV },
    };
    if (tokens == NULL) return FRP_ALL;
    unsigned out = 0;
    span rest = { tokens, n }, t;
    while (next_token(&rest, &t))
        for (size_t i = 0; i < sizeof KEEP / sizeof KEEP[0]; ++i)
            if (is(t, KEEP[i].name)) out |= KEEP[i].bit;
    return out;
}

unsigned frp_sandbox_csp(const char *csp) {
    static const char *const NAME[] = { "sandbox", NULL };
    unsigned out = FRP_ALL;
    if (csp == NULL) return out;
    span rest = { csp, strlen(csp) }, one, d;
    while (next_part(&rest, ',', &one))
        if (find_directive(one, NAME, &d)) out &= frp_sandbox(d.p, d.n);
    return out;
}
