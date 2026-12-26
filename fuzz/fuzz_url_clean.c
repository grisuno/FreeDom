/* url_clean: no crash; the result is shorter, stable, and has the same path and fragment. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "url_clean.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size);
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size > 8192) return 0;
    char *u = (char *)calloc(size + 1, 1), *o = (char *)malloc(size + 1), *again = (char *)malloc(size + 1);
    if (u != NULL && o != NULL && again != NULL) {
        if (size > 0) memcpy(u, data, size);
        if (ucl_strip(u, o, size + 1)) {
            const char *f = strchr(u, '#'), *g = strchr(o, '#');
            if (strlen(o) >= strlen(u) || ucl_strip(o, again, size + 1)) abort();
            if (strcspn(u, "?#") != strcspn(o, "?#") || strncmp(u, o, strcspn(u, "?#")) != 0) abort();
            if ((f == NULL) != (g == NULL) || (f != NULL && strcmp(f, g) != 0)) abort();
        }
    }
    free(u); free(o); free(again);
    return 0;
}
