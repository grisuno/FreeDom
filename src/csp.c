/*
 * csp -- see include/csp.h and spec/csp.md.
 */
#include "csp.h"

#include "csp_internal.h"

static int sources_ok(span list) {
    int inline_ok = 0;
    span t;
    while (next_token(&list, &t)) {
        if (is(t, "'unsafe-inline'")) inline_ok = 1;
        else if (is(t, "'strict-dynamic'") || starts(t, "'nonce-") || starts(t, "'sha256-")
                 || starts(t, "'sha384-") || starts(t, "'sha512-")) return 0;
    }
    return inline_ok;
}

static int policy_ok(span policy) {
    static const char *const NAMES[] = { "script-src-attr", "script-src", "default-src", NULL };
    span sources;
    return !find_directive(policy, NAMES, &sources) || sources_ok(sources);
}

int csp_inline_attr_ok(const char *list, size_t n) {
    if (list == NULL) return 0;
    span rest = { list, n }, one;
    while (next_part(&rest, ',', &one))
        if (!policy_ok(one)) return 0;
    return 1;
}

int csp_headers_inline_attr_ok(const char *lines) {
    static const char H[] = "content-security-policy:";
    if (lines == NULL) return 0;
    span rest = { lines, strlen(lines) }, line;
    while (next_part(&rest, '\n', &line))
        if (starts(line, H) && !csp_inline_attr_ok(line.p + (sizeof H - 1), line.n - (sizeof H - 1))) return 0;
    return 1;
}
