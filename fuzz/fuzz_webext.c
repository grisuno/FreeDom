/*
 * libFuzzer harness for webext (spec/webext.md). Byte 0 picks the surface:
 *   0 manifest (every kept path is safe, lists are bounded),
 *   1 match pattern + URL (the fragment never changes the verdict),
 *   2 glob vs a recursive reference matcher (differential),
 *   3 bundle decode -> re-encode must give the same bytes; the JS program never crashes,
 *   4 __MSG_x__ expansion.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "webext.h"

/* Reference matcher: plain dynamic programming over (pattern, text) suffixes. */
static int ref_glob(const char *p, const char *s) {
    size_t pl = strlen(p), sl = strlen(s);
    unsigned char t[26][50];
    memset(t, 0, sizeof t);
    t[pl][sl] = 1;
    for (size_t i = pl + 1; i-- > 0;)
        for (size_t j = sl + 1; j-- > 0;) {
            if (i == pl) { t[i][j] = (j == sl); continue; }
            if (p[i] == '*') t[i][j] = t[i + 1][j] || (j < sl && t[i][j + 1]);
            else t[i][j] = j < sl && (p[i] == '?' || p[i] == s[j]) && t[i + 1][j + 1];
        }
    return t[0][0];
}

static char *cstr(const uint8_t *d, size_t n) {
    char *s = (char *)malloc(n + 1);
    if (s == NULL) return NULL;
    memcpy(s, d, n);
    s[n] = '\0';
    for (size_t i = 0; i < n; ++i) if (s[i] == '\0') s[i] = 'x';
    return s;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size < 2) return 0;
    uint8_t mode = data[0] % 5;
    const uint8_t *p = data + 1;
    size_t n = size - 1;
    if (mode == 0) {
        wx_manifest m;
        if (wx_manifest_parse((const char *)p, n, "fz", &m) == WX_OK) {
            for (size_t i = 0; i < m.n_scripts; ++i) {
                const wx_cscript *c = &m.scripts[i];
                if (c->matches.n == 0 || c->matches.n > WX_MAX_PATTERNS) abort();
                for (size_t k = 0; k < c->css.n; ++k) if (!wx_path_ok(c->css.v[k])) abort();
                for (size_t k = 0; k < c->js.n; ++k) if (!wx_path_ok(c->js.v[k])) abort();
                (void)wx_cscript_applies(c, "https://a.test/x?y#z", (int)(i & 1));
            }
            if (m.popup != NULL && !wx_path_ok(m.popup)) abort();      /* spec/ext_pages.md */
            if (m.options != NULL && !wx_path_ok(m.options)) abort();
            wx_manifest_free(&m);
        }
        if (wx_cscripts_parse((const char *)p, n, &m) == WX_OK) {   /* scripts registered at run time */
            for (size_t i = 0; i < m.n_scripts; ++i) {
                const wx_cscript *c = &m.scripts[i];
                if (c->matches.n == 0) abort();
                for (size_t k = 0; k < c->js.n; ++k)
                    if (!(c->js_code >> k & 1u) && !wx_path_ok(c->js.v[k])) abort();   /* a path never leaves the package */
                for (size_t k = 0; k < c->css.n; ++k)
                    if (!(c->css_code >> k & 1u) && !wx_path_ok(c->css.v[k])) abort();
            }
            wx_manifest_free(&m);
        }
        return 0;
    }
    char *s = cstr(p, n);
    if (s == NULL) return 0;
    {   /* extension page addresses: a split is a safe path and an id of its alphabet, and the
         * same URL rebuilt splits to the same two parts */
        char id[160], path[300];
        if (wx_ext_url(s, id, sizeof id, path, sizeof path) == 0) {
            if (id[0] == '\0' || strspn(id, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._@-{}") != strlen(id)
                || !wx_path_ok(path)) abort();
            char re[600], id2[160], p2[300];
            snprintf(re, sizeof re, "moz-extension://%s/%s", id, path);
            if (wx_ext_url(re, id2, sizeof id2, p2, sizeof p2) != 0 || strcmp(id, id2) != 0 || strcmp(path, p2) != 0) abort();
        }
    }
    if (mode == 1 || mode == 2) {
        char *nl = strchr(s, '\n');
        const char *a = s, *b = "";
        if (nl != NULL) { *nl = '\0'; b = nl + 1; }
        if (mode == 1) {
            int v = wx_match_pattern(a, b);
            if (strchr(b, '#') == NULL && strlen(b) + 3 < WX_URL_MAX) {
                size_t bl = strlen(b);
                char *f = (char *)malloc(bl + 3);
                if (f != NULL) {
                    memcpy(f, b, bl);
                    memcpy(f + bl, "#q", 3);
                    if (wx_match_pattern(a, f) != v) abort();
                    free(f);
                }
            }
        } else if (strlen(a) <= 24 && strlen(b) <= 48) {
            if (wx_glob(a, b) != ref_glob(a, b)) abort();
        }
    } else if (mode == 3) {
        wx_item *it = (wx_item *)calloc(WX_MAX_ITEMS, sizeof *it);
        size_t c = 0;
        if (it != NULL && wx_bundle_decode(p, n, it, WX_MAX_ITEMS, &c) == 0) {
            wx_buf b;
            wx_buf_init(&b);
            for (size_t i = 0; i < c; ++i)
                if (wx_buf_add(&b, it[i].kind, it[i].run_at, it[i].ext, it[i].data, it[i].len) != 0) abort();
            size_t rl = 0;
            uint8_t *re = c == 0 ? wx_empty_bundle(&rl) : wx_buf_take(&b, &rl);
            if (c == 0) wx_buf_free(&b);
            if (re == NULL || rl != n || memcmp(re, p, n) != 0) abort();
            free(re);
            for (size_t i = 0; i < c && i < 4; ++i) {
                size_t pl = 0;
                free(wx_js_program_ch(it, c, it[i].ext, it[i].run_at, NULL, &pl));
                char *w = wx_js_world(&it[i], (i & 1) ? "__c1" : NULL, &pl);
                if (w != NULL && (it[i].kind != WX_ITEM_META || strlen(w) != pl)) abort();
                free(w);
            }
        }
        free(it);
    } else {
        char *nl = strchr(s, '\n');
        const char *msgs = "";
        if (nl != NULL) { *nl = '\0'; msgs = nl + 1; }
        free(wx_i18n_expand(s, msgs, strlen(msgs)));
    }
    free(s);
    return 0;
}
