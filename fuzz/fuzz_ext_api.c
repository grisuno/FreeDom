/*
 * fuzz_ext_api -- libFuzzer harness for ext_api (spec/ext_background.md 4b) and the user-origin
 * defang (spec/js_adopt.md 6). Three oracles:
 *   1. raw bytes as a wire message: never crashes; a call is answered "b"/"B" with its own id;
 *   2. a byte-driven sequence of storage calls against a shadow model (insertion order kept,
 *      overwrite in place, remove, clear): get(null) must equal the model's JSON exactly, and
 *      registered content scripts must come back as a JSON array of the registered count;
 *   3. css_defang_origin leaves no U+FFFF behind and changes nothing else.
 */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "css.h"
#include "ext_api.h"
#include "json_lite.h"

static const char MANIFEST[] =
    "{\"manifest_version\":3,\"name\":\"F\",\"version\":\"1\",\"permissions\":[\"storage\",\"contextMenus\"],"
    "\"background\":{\"service_worker\":\"b.js\"},"
    "\"declarative_net_request\":{\"rule_resources\":[{\"id\":\"r\",\"enabled\":true,\"path\":\"r.json\"}]}}";

typedef struct { char k; int v; int on; } kv;

static int last_changed;   /* the last call produced a storage.onChanged message */

static char *run(xa_state *s, const char *c) {
    xa_result r;
    if (xa_call(s, 0, c, strlen(c), &r) != 0) return NULL;
    assert(r.json != NULL);
    last_changed = r.changes != NULL;
    if (r.changes != NULL) {
        assert(memcmp(r.changes, "c\t0\t{\"area\":\"", 13) == 0);
        jsl_doc *cd = jsl_parse(r.changes + 4, r.changes_len - 4, 0);
        assert(cd != NULL && jsl_type_of(cd, jsl_get(cd, jsl_root(cd), "changes")) == JSL_OBJECT);
        jsl_free(cd);
    }
    char *j = r.json;
    r.json = NULL;
    xa_result_free(&r);
    return j;
}

int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n) {
    xa_state *s = xa_new();
    if (s == NULL || xa_add_ext(s, 0, MANIFEST, sizeof MANIFEST - 1) != 0) { xa_free(s); return 0; }

    /* 0: the persistence image -- a restored image dumps to one that restores to itself */
    {
        uint8_t *img = (uint8_t *)malloc(n + 4);
        if (img != NULL) {
            memcpy(img, "FXS1", 4);
            memcpy(img + 4, d, n);
            if (xa_storage_restore(s, 0, img, n + 4) == 0) {
                size_t want[3] = { 0, 0, 0 };   /* records per area in the accepted image */
                for (size_t q = 4; q + 9 <= n + 4; ) {
                    size_t kl = img[q + 1] | (size_t)img[q + 2] << 8 | (size_t)img[q + 3] << 16 | (size_t)img[q + 4] << 24;
                    size_t vl = img[q + 5] | (size_t)img[q + 6] << 8 | (size_t)img[q + 7] << 16 | (size_t)img[q + 8] << 24;
                    if (img[q] < 3) want[img[q]]++;
                    q += 9 + kl + vl;
                }
                static const char *const gk[3] = { "[\"storage.local.getKeys\",[]]", NULL, "[\"storage.sync.getKeys\",[]]" };
                for (int ar = 0; ar < 3; ar += 2) {
                    char *keys = run(s, gk[ar]);
                    jsl_doc *kd = keys ? jsl_parse(keys, strlen(keys), JSL_LARGE) : NULL;
                    assert(kd != NULL && jsl_len(kd, jsl_root(kd)) == want[ar]);
                    jsl_free(kd);
                    free(keys);
                }
                size_t l1 = 0, l2 = 0;
                uint8_t *a = xa_storage_dump(s, 0, &l1);
                assert(a != NULL && xa_storage_restore(s, 0, a, l1) == 0);
                uint8_t *b = xa_storage_dump(s, 0, &l2);
                assert(b != NULL && l1 == l2 && memcmp(a, b, l1) == 0);
                free(a);
                free(b);
            }
            free(img);
        }
    }

    /* 1 */
    char *rep = NULL;
    size_t rl = 0;
    xa_result f;
    int w = xa_wire(s, 0, (const char *)d, n, &rep, &rl, &f);
    if (w == 0) assert(rep == NULL);
    if (rep != NULL) {
        assert(rl >= 4 && (rep[0] == 'b' || rep[0] == 'B') && rep[1] == '\t');
        assert(strlen(rep) == rl || memchr(rep, '\0', rl) != NULL);
        const char *t = memchr(d + 2, '\t', n - 2);
        assert(t != NULL && memcmp(rep + 2, d + 2, (size_t)((const uint8_t *)t - d - 2)) == 0);
    }
    free(rep);
    xa_result_free(&f);

    /* 2 */
    xa_free(s);
    s = xa_new();
    assert(s != NULL && xa_add_ext(s, 0, MANIFEST, sizeof MANIFEST - 1) == 0);
    kv m[8];
    size_t nm = 0, regs = 0;
    for (size_t i = 0; i + 1 < n && i < 256; i += 2) {
        char k = (char)('a' + d[i] % 6), c[160];
        int v = d[i + 1];
        switch (d[i] >> 6) {
        case 0: {   /* set */
            snprintf(c, sizeof c, "[\"storage.local.set\",[{\"%c\":%d}]]", k, v);
            free(run(s, c));
            size_t j = 0;
            while (j < nm && m[j].k != k) ++j;
            assert(last_changed == (j == nm || m[j].v != v));
            if (j == nm) m[nm++] = (kv){ k, v, 1 };
            else m[j].v = v;
            break;
        }
        case 1: {   /* remove */
            snprintf(c, sizeof c, "[\"storage.local.remove\",[\"%c\"]]", k);
            free(run(s, c));
            int had = 0;
            for (size_t j = 0; j < nm; ++j)
                if (m[j].k == k) { memmove(&m[j], &m[j + 1], (nm - j - 1) * sizeof m[0]); --nm; had = 1; break; }
            assert(last_changed == had);
            break;
        }
        case 2:
            if ((v & 7) == 0) { free(run(s, "[\"storage.local.clear\",[]]")); assert(last_changed == (nm > 0)); nm = 0; }
            else {
                snprintf(c, sizeof c, "[\"scripting.registerContentScripts\",[[{\"id\":\"s%zu\",\"js\":[\"a.js\"],"
                         "\"matches\":[\"<all_urls>\"]}]]]", regs);
                char *a = run(s, c);
                assert(a != NULL && strcmp(a, "null") == 0);
                free(a);
                ++regs;
            }
            break;
        default: {  /* compare */
            char want[256];
            size_t o = 0;
            want[o++] = '{';
            for (size_t j = 0; j < nm; ++j)
                o += (size_t)snprintf(want + o, sizeof want - o, "%s\"%c\":%d", j ? "," : "", m[j].k, m[j].v);
            want[o++] = '}';
            want[o] = '\0';
            char *got = run(s, "[\"storage.local.get\",[null]]");
            assert(got != NULL && strcmp(got, want) == 0);
            free(got);
            break;
        }
        }
    }
    /* tabs: any tab list and any queryInfo answer a JSON array */
    xa_tab tb[4];
    static const char *const urls[] = { "https://a.test/x", "about:blank", "http://b.test/", "" };
    size_t ntb = n % 5;
    for (size_t i = 0; i < ntb && i < 4; ++i)
        tb[i] = (xa_tab){ .id = (uint32_t)(i + 1), .index = (int)i, .active = i == 0, .url = urls[(n + i) % 4], .title = n > i ? "T\"<" : "" };
    assert(xa_set_tabs(s, tb, ntb < 4 ? ntb : 4) >= 0);
    if (n > 2 && d[0] == '{') {
        char *q = (char *)malloc(n + 32);
        if (q != NULL) {
            memcpy(q, "[\"tabs.query\",[", 15);
            memcpy(q + 15, d, n);
            memcpy(q + 15 + n, "]]", 3);
            xa_result tr;
            if (xa_call(s, 0, q, n + 17, &tr) == 0 && !tr.error) {
                jsl_doc *td = jsl_parse(tr.json, tr.len, 0);
                assert(td != NULL && jsl_type_of(td, jsl_root(td)) == JSL_ARRAY && jsl_len(td, jsl_root(td)) <= 4);
                jsl_free(td);
            }
            xa_result_free(&tr);
            free(q);
        }
    }
    size_t ml = 0;
    char *mj = xa_scripts_manifest(s, 0, &ml);
    assert(mj != NULL);
    jsl_doc *jd = jsl_parse(mj, ml, 0);
    assert(jd != NULL && jsl_type_of(jd, jsl_root(jd)) == JSL_ARRAY && jsl_len(jd, jsl_root(jd)) == regs);
    jsl_free(jd);
    free(mj);
    xa_free(s);

    /* 3 */
    char *c = (char *)malloc(n + 1);
    if (c == NULL) return 0;
    memcpy(c, d, n);
    size_t k = css_defang_origin(c, n);
    size_t diff = 0;
    for (size_t i = 0; i < n; ++i) if (c[i] != (char)d[i]) { assert((unsigned char)d[i] == 0xBF && (unsigned char)c[i] == 0xBD); ++diff; }
    assert(diff == k);
    for (size_t i = 0; i + 2 < n; ++i)
        assert(!((unsigned char)c[i] == 0xEF && (unsigned char)c[i + 1] == 0xBF && (unsigned char)c[i + 2] == 0xBF));
    free(c);
    return 0;
}
