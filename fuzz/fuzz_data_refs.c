/* data_refs over hostile sheet text. Oracle: expanding every reference of the result again and lifting
 * it once more gives the same text and the same table. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "data_refs.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size);

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    /* A pad byte in the input stands for a run long enough to reach DR_MIN_LEN. */
    size_t cap = size * (size_t)DR_MIN_LEN + 32, n = 0;
    if (size > 512) return 0;
    char *css = (char *)malloc(cap);
    if (css == NULL) return 0;
    for (size_t i = 0; i < size; ++i) {
        if (data[i] == 0x01) { memset(css + n, 'p', DR_MIN_LEN); n += DR_MIN_LEN; }
        else if (data[i] == 0x02 && cap - n > 20) { memcpy(css + n, "url(data:image/", 15); n += 15; }
        else css[n++] = data[i] != 0 ? (char)data[i] : ' ';     /* dr_expand reads a C string */
        if (cap - n < DR_MIN_LEN + 20) break;
    }
    css[n] = '\0';
    if (strstr(css, DR_SCHEME) != NULL) { free(css); return 0; }      /* a text that forges references */
    dr_table a = { 0 }, b = { 0 };
    size_t na = 0, nb = 0;
    char *x = dr_lift(&a, css, n, &na);
    if (x != NULL) {
        if (na > n || strlen(x) > na || a.n == 0) abort();
        for (size_t i = 0; i < a.n; ++i)
            if (dr_find(&a, a.v[i].key) != a.v[i].url || strlen(a.v[i].url) != a.v[i].len || a.v[i].len < DR_MIN_LEN) abort();
        char *y = dr_lift(&b, css, n, &nb);
        if (y == NULL || nb != na || memcmp(x, y, na) != 0 || a.n != b.n) abort();
        dr_clear(&b);
        if (dr_lift(&b, x, na, &nb) != NULL) abort();       /* idempotent */
        /* Written out again it lifts to the same text and the same contents. */
        char *w = (char *)malloc(4 * n + 64);
        int m = (w != NULL) ? dr_expand(&a, x, w, 4 * n + 64) : -1;
        if (m > 0) {
            char *z = dr_lift(&b, w, (size_t)m, &nb);
            if (z == NULL || nb != na || memcmp(z, x, na) != 0 || b.n != a.n) abort();
            free(z);
        }
        free(w);
        free(y);
    } else if (a.n != 0) {
        abort();
    }
    dr_clear(&a);
    dr_clear(&b);
    free(x);
    free(css);
    return 0;
}
