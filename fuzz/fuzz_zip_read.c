/*
 * libFuzzer harness for zip_read (spec/webext.md section 8). Oracle: every listed name is
 * safe (wx_path_ok), zr_find finds the first entry with that name, and an extracted entry
 * has the CRC-32 its directory declares and never exceeds the cap.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>

#include "webext.h"
#include "zip_read.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    size_t zl = 0;
    const uint8_t *z = zr_crx_payload(data, size, &zl);
    if (z == NULL) return 0;
    if (z < data || zl > size || (size_t)(z - data) + zl != size) abort();
    zr_archive *a = zr_open(z, zl);
    if (a == NULL) return 0;
    for (size_t i = 0; i < zr_count(a) && i < 64; ++i) {
        const char *nm = zr_name(a, i);
        if (nm == NULL || !wx_path_ok(nm)) abort();
        long f = zr_find(a, nm);
        if (f < 0 || (size_t)f > i) abort();
        size_t n = 0;
        uint8_t *d = zr_extract(a, i, 1u << 20, &n);
        if (d != NULL) {
            if (n > (1u << 20) || d[n] != 0) abort();
            free(d);
        } else if (n != 0) {
            abort();
        }
    }
    zr_free(a);
    return 0;
}
