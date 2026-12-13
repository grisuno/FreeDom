/* Hostile URLs and setter values. Oracle: a serialized URL parses back to itself, components and all. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "url_whatwg.h"

static void stable(const uw_url *u) {
    uw_url v;
    if (uw_parse(u->part[UW_HREF].s, u->part[UW_HREF].n, NULL, 0, &v) != UW_OK) {
        fprintf(stderr, "does not reparse: %s\n", u->part[UW_HREF].s); abort();
    }
    for (int i = 0; i < UW_N; ++i)
        if (strcmp(u->part[i].s, v.part[i].s) != 0) {
            fprintf(stderr, "part %d: '%s' -> '%s'\n", i, u->part[i].s, v.part[i].s); abort();
        }
    uw_free(&v);
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size < 3) return 0;
    uint8_t op = data[0];
    size_t cut = (size_t)data[1] % (size - 1);
    const char *a = (const char *)data + 2, *b = a + cut;
    size_t bn = size - 2 - cut;
    uw_url u;
    if (uw_parse(a, cut, (op & 0x80) ? "https://h.example/d/p?q#f" : NULL, 25, &u) != UW_OK) return 0;
    stable(&u);
    (void)uw_set(&u, (uw_part)(op % UW_N), b, bn);
    stable(&u);
    uw_free(&u);
    return 0;
}
