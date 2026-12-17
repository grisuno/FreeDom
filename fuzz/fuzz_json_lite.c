/*
 * libFuzzer harness for json_lite (spec/webext.md). Oracle: the canonical writer is a fixed
 * point -- parse(write(d)) writes the same bytes -- and every accessor stays in bounds.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "json_lite.h"

static void walk(const jsl_doc *d) {
    size_t n = 0;
    while (jsl_type_of(d, (int)n) != JSL_NULL || n < 4) {
        int node = (int)n;
        size_t l = 0;
        (void)jsl_str(d, node, &l);
        (void)jsl_num(d, node);
        for (size_t i = 0; i < jsl_len(d, node) && i < 8; ++i) {
            (void)jsl_at(d, node, i);
            (void)jsl_key_at(d, node, i, &l);
        }
        (void)jsl_get(d, node, "a");
        if (++n > JSL_MAX_NODES) break;
    }
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size == 0) return 0;
    unsigned flags = (data[0] & 1u) ? JSL_COMMENTS : 0u;
    jsl_doc *d = jsl_parse((const char *)data + 1, size - 1, flags);
    if (d == NULL) return 0;
    walk(d);
    size_t n1 = 0;
    char *w1 = jsl_write(d, jsl_root(d), &n1);
    jsl_free(d);
    if (w1 == NULL) return 0;
    jsl_doc *e = jsl_parse(w1, n1, 0);
    if (e == NULL) abort();                       /* canonical output must parse */
    size_t n2 = 0;
    char *w2 = jsl_write(e, jsl_root(e), &n2);
    if (w2 == NULL || n1 != n2 || memcmp(w1, w2, n1) != 0) abort();
    free(w1);
    free(w2);
    jsl_free(e);
    return 0;
}
