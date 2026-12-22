/*
 * fuzz_ext_action -- the toolbar button (spec/ext_action.md): a manifest line, then one call per
 * line ("name args"). Oracles: a refused call changes no view, a tab's call changes no other tab,
 * paths stay inside the package, texts are bounded and printable, a reset tab shows the global one.
 */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "ext_action.h"
#include "webext.h"

#define FUZZ_TABS 4u

typedef struct snap { uint64_t h[FUZZ_TABS + 1]; } snap;

static uint64_t mix(uint64_t h, const void *p, size_t n) {
    const uint8_t *b = (const uint8_t *)p;
    for (size_t i = 0; i < n; ++i) h = (h ^ b[i]) * 1099511628211u;
    return h * 31u + n;
}

static uint64_t hash_of(const xc_view *v) {
    uint64_t h = 1469598103934665603u;
    h = mix(h, v->title ? v->title : "", v->title ? strlen(v->title) : 0);
    h = mix(h, v->popup ? v->popup : "", v->popup ? strlen(v->popup) : 0);
    h = mix(h, v->badge, strlen(v->badge));
    h = mix(h, v->icon ? v->icon : "", v->icon ? strlen(v->icon) : 0);
    if (v->rgba) h = mix(h, v->rgba, (size_t)v->icon_w * (size_t)v->icon_h * 4u);
    h = mix(h, &v->badge_bg, sizeof v->badge_bg);
    h = mix(h, &v->badge_fg, sizeof v->badge_fg);
    return mix(h, &v->enabled, sizeof v->enabled);
}

static void text_ok(const char *s, size_t max) {
    if (s == NULL) return;
    if (strlen(s) > max) abort();
    for (; *s; ++s) if ((unsigned char)*s < 0x20 || *s == 0x7f) abort();
}

static snap look(const xc_action *a) {
    snap s;
    for (uint32_t t = 0; t <= FUZZ_TABS; ++t) {
        xc_view v;
        xc_view_of(a, t, &v);
        text_ok(v.title, XC_TITLE_MAX);
        text_ok(v.badge, XC_BADGE_MAX);
        if (v.icon != NULL && (v.rgba != NULL || !wx_path_ok(v.icon))) abort();
        if (v.popup != NULL) {
            char p[2048];
            size_t n = strcspn(v.popup, "?#");
            if (n >= sizeof p) abort();
            memcpy(p, v.popup, n);
            p[n] = '\0';
            if (!wx_path_ok(p)) abort();
        }
        s.h[t] = hash_of(&v);
    }
    return s;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    const char *p = (const char *)data, *end = p + size;
    const char *nl = size ? memchr(p, '\n', size) : NULL;
    if (nl == NULL) return 0;
    jsl_doc *m = jsl_parse(p, (size_t)(nl - p), JSL_COMMENTS);
    if (m == NULL) m = jsl_parse("{}", 2, 0);
    xc_action *a = xc_new(m, jsl_root(m));
    jsl_free(m);
    if (a == NULL) return 0;
    snap was = look(a);
    for (p = nl + 1; p < end; p = nl + 1) {
        nl = memchr(p, '\n', (size_t)(end - p));
        if (nl == NULL) nl = end;
        const char *sp = memchr(p, ' ', (size_t)(nl - p));
        char what[64];
        if (*p == 'L' || *p == 'R') {        /* tab 1 loads / has its document */
            if (*p == 'L') xc_tab_load(a, 1);
            else (void)xc_tab_reset(a, 1, 0);
            snap is = look(a);
            for (uint32_t t = 0; t <= FUZZ_TABS; ++t) if (is.h[t] != was.h[t] && (*p == 'L' || t != 1)) abort();
            was = is;
            continue;
        }
        if (sp == NULL || (size_t)(sp - p) >= sizeof what) continue;
        memcpy(what, p, (size_t)(sp - p));
        what[sp - p] = '\0';
        jsl_doc *d = jsl_parse(sp + 1, (size_t)(nl - sp - 1), 0);
        if (d == NULL) continue;
        char *json = NULL;
        const char *why = NULL;
        int changed = 0;
        uint32_t tab = xc_call_tab(what, d, jsl_root(d));
        int rc = xc_call(a, what, d, jsl_root(d), &json, &changed, &why);
        jsl_free(d);
        if ((rc == 0) != (json != NULL)) abort();
        if (json != NULL) {
            jsl_doc *r = jsl_parse(json, strlen(json), 0);
            if (r == NULL) abort();
            jsl_free(r);
        }
        free(json);
        snap is = look(a);
        for (uint32_t t = 0; t <= FUZZ_TABS; ++t)
            if (is.h[t] != was.h[t] && (!changed || (tab != 0 && tab != t))) abort();
        was = is;
    }
    for (uint32_t t = 1; t <= FUZZ_TABS; ++t) (void)xc_tab_reset(a, t, 1);
    was = look(a);
    for (uint32_t t = 1; t <= FUZZ_TABS; ++t) if (was.h[t] != was.h[0]) abort();
    xc_free(a);
    return 0;
}
