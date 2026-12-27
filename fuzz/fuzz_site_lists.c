/* The sealed site lists (spec/site_lists.md): parsed whole or not at all, and byte-identical back. */
#include "site_lists.h"
#include <stdlib.h>
#include <string.h>

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    char *t[SLT_COUNT] = { NULL, NULL, NULL };
    if (slt_parse(data, size, t) != 0) {
        for (int l = 0; l < SLT_COUNT; ++l) if (t[l] != NULL) abort();
        return 0;
    }
    uint8_t *b = NULL;
    size_t n = 0;
    if (slt_format(t, &b, &n) != 0 || n != size || memcmp(b, data, n) != 0) abort();
    free(b);
    for (int l = 0; l < SLT_COUNT; ++l) free(t[l]);
    return 0;
}
