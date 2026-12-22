/*
 * libFuzzer harness for dnr (spec/dnr.md). Input: rules JSON, '\n', URL, '\n', initiator,
 * '\n', type byte. Oracles: the indexed decision equals brute force over every rule, and
 * dnr_url_filter_match equals a dynamic-programming reference matcher.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "dnr.h"
#include "header_ops.h"

static int sep(unsigned char c) {
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) return 0;
    return !(c == '_' || c == '-' || c == '.' || c == '%');
}
static unsigned char lo(unsigned char c) { return (c >= 'A' && c <= 'Z') ? (unsigned char)(c + 32) : c; }

/* t[i][j]: body[i..] matches u[j..] (with trail: a prefix of u[j..] suffices). */
static int ref_glob(const char *b, size_t m, const char *u, size_t s0, size_t n, int lead, int trail) {
    if (m > 40 || n > 120) return -1;
    static unsigned char t[42][122];
    for (size_t i = m + 1; i-- > 0;)
        for (size_t j = n + 1; j-- > s0;) {
            if (i == m) { t[i][j] = (unsigned char)(trail || j == n); continue; }
            unsigned char c = (unsigned char)b[i];
            int r = 0;
            if (c == '*') r = t[i + 1][j] || (j < n && t[i][j + 1]);
            else if (c == '^') r = (j < n && sep((unsigned char)u[j]) && t[i + 1][j + 1]) || (j == n && t[i + 1][j]);
            else r = j < n && lo((unsigned char)u[j]) == lo(c) && t[i + 1][j + 1];
            t[i][j] = (unsigned char)r;
        }
    if (!lead) return t[0][s0];
    for (size_t j = s0; j <= n; ++j) if (t[0][j]) return 1;
    return 0;
}

static int ref_match(const char *f, const char *u) {
    size_t fl = strlen(f), b = 0, end = fl, n = strlen(u);
    int left = 0, dom = 0, right = 0;
    if (fl >= 2 && f[0] == '|' && f[1] == '|') { dom = 1; b = 2; }
    else if (fl && f[0] == '|') { left = 1; b = 1; }
    if (end > b && f[end - 1] == '|') { right = 1; --end; }
    if (!dom) return ref_glob(f + b, end - b, u, 0, n, !left, !right);
    const char *sch = strstr(u, "://");
    if (sch == NULL) return 0;
    size_t a = (size_t)(sch - u) + 3, e = a;
    while (e < n && u[e] != '/' && u[e] != '?' && u[e] != '#') ++e;
    size_t h = a;
    for (size_t i = a; i < e; ++i) if (u[i] == '@') h = i + 1;
    size_t he = e;
    if (h < e && u[h] == '[') { size_t k = h; while (k < e && u[k] != ']') ++k; he = k < e ? k + 1 : e; }
    else for (size_t k = h; k < e; ++k) if (u[k] == ':') { he = k; break; }
    for (size_t s = h; s < he; ++s) {
        if (s != h && u[s - 1] != '.') continue;
        int r = ref_glob(f + b, end - b, u, s, n, 0, !right);
        if (r != 0) return r;
    }
    return 0;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    char *s = (char *)malloc(size + 1);
    if (s == NULL) return 0;
    memcpy(s, data, size);
    s[size] = '\0';
    for (size_t i = 0; i < size; ++i) if (s[i] == '\0') s[i] = ' ';
    char *parts[4] = { s, "", "", "" };
    for (int k = 1; k < 4; ++k) {
        char *nl = strchr(parts[k - 1], '\n');
        if (nl == NULL) break;
        *nl = '\0';
        parts[k] = nl + 1;
    }
    /* filter oracle: the first part as a filter, the URL part as the URL */
    if (strlen(parts[0]) > 0) {
        int r = ref_match(parts[0], parts[1]);
        if (r >= 0 && dnr_url_filter_match(parts[0], 0, parts[1]) != r) abort();
    }
    dnr_engine *e = dnr_new();
    if (e != NULL && dnr_add_rules(e, 0, parts[0], strlen(parts[0])) > 0 && dnr_finish(e) == 0) {
        static char to[DRD_MAX_URL], to2[DRD_MAX_URL];
        dnr_request q = { .url = parts[1], .initiator = parts[2][0] ? parts[2] : NULL,
                          .type = (dnr_type)((unsigned char)parts[3][0] % DNR_T_COUNT),
                          .method = parts[3][0] ? "POST" : NULL, .to = to, .to_cap = sizeof to };
        dnr_result a = dnr_decide(e, &q);
        q.to = to2;
        dnr_result b = dnr_decide_slow(e, &q);
        if (strcmp(to, to2) != 0 || (a.verdict == DNR_REDIRECT_URL) != (to[0] != '\0')) abort();
        for (const char *c = to; *c; ++c) if ((unsigned char)*c <= 0x20 || (unsigned char)*c >= 0x7f) abort();
        if (to[0] != '\0' && (strcmp(to, q.url) == 0 || strstr(to, "://") == NULL)) abort();
        if (a.verdict != b.verdict || a.rule_id != b.rule_id || a.ext != b.ext || strcmp(a.path, b.path) != 0) abort();
        for (int side = 0; side < 2; ++side) {
            static char x[HO_BLOCK_MAX], y[HO_BLOCK_MAX];
            size_t n = dnr_header_ops(e, &q, side, NULL, NULL, x, sizeof x);
            dnr_header_ops_slow(e, &q, side, NULL, NULL, y, sizeof y);
            if (strcmp(x, y) != 0 || strlen(x) != n) abort();
            const char *p = x;
            ho_op o;
            while (ho_next(&p, &o)) {
                if (!ho_allowed((ho_side)side, o.op, o.name, o.name_len)) abort();
                if (memchr(o.value, '\r', o.value_len) != NULL || (o.op != '-' && o.value_len == 0)) abort();
            }
            char *r = ho_apply(parts[2], x);
            if (r == NULL || strstr(r, "\n\n") != NULL) abort();
            free(r);
        }
    }
    dnr_free(e);
    free(s);
    return 0;
}
