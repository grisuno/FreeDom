/* ext_inject: random opens, answers and departures against a shadow count; every finished
 * answer must be one well-formed JSON value (a window cannot splice text into it). */
#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "ext_inject.h"
#include "json_lite.h"

static void check(xj_done *d) {
    if (d->data == NULL) return;
    assert(d->len == strlen(d->data) && (d->data[0] == 'b' || d->data[0] == 'B') && d->data[1] == '\t');
    const char *j = strchr(d->data + 2, '\t');
    assert(j != NULL);
    jsl_doc *p = jsl_parse(j + 1, d->len - (size_t)(j + 1 - d->data), JSL_LARGE);
    assert(p != NULL && jsl_type_of(p, jsl_root(p)) == (d->data[0] == 'b' ? JSL_ARRAY : JSL_STRING));
    for (int c = d->data[0] == 'b' ? jsl_first(p, jsl_root(p)) : -1; c >= 0; c = jsl_next(p, c)) {
        assert(jsl_type_of(p, jsl_get(p, c, "frameId")) == JSL_NUMBER);
        assert((jsl_get(p, c, "result") >= 0) != (jsl_get(p, c, "error") >= 0));
    }
    jsl_free(p);
    xj_done_free(d);
}

int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n) {
    xj_table *t = xj_new();
    if (t == NULL) return 0;
    size_t i = 0, open = 0;
    while (n - i >= 5) {
        const uint8_t *o = d + i;
        i += 5;
        uint32_t uid = 1u + (o[1] & 7u);
        uint16_t ext = o[2] & 1u;
        xj_done r[XJ_MAX_OPEN];
        if (o[0] % 4 == 0) {
            uint32_t u[8], f[8];
            size_t k = 1u + (o[3] & 7u);
            for (size_t j = 0; j < k; ++j) { u[j] = 1u + ((o[4] + (uint32_t)j) & 7u); f[j] = j ? u[j] : 0; }
            open += xj_open(t, o[1] & 7u, ext, o[3], u, f, k) != 0;
        } else if (o[0] % 4 == 1) {
            size_t l = o[4] < n - i ? o[4] : n - i;
            int done = xj_answer(t, o[3], uid, ext, (const char *)d + i, l, r);
            if (done == 1) { check(&r[0]); --open; }
            i += l;
        } else if (o[0] % 4 == 2) {
            size_t k = xj_gone(t, uid, o[3] & 15u, r, XJ_MAX_OPEN);
            for (size_t j = 0; j < k; ++j) check(&r[j]);
            assert(k <= open);
            open = xj_live(t);
        } else {
            uint64_t id;
            const char *b;
            size_t bl;
            if (xj_parse((const char *)d + i, n - i, &id, &b, &bl)) assert(id > 0 && bl >= 2);
            xj_bg_gone(t, ext);
            open = xj_live(t);
        }
        assert(xj_live(t) == open);
    }
    xj_free(t);
    return 0;
}
