/*
 * fuzz_media_probe -- hostile container headers (spec/media_probe.md). Oracles: no crash/UB, the
 * result is always bounded (duration finite in [0, MPR_MAX_DURATION_S], dims <= MPR_MAX_DIM,
 * width and height both set or both 0), and a prefix never reads past its length (ASan).
 */
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "media_probe.h"

static void check(const uint8_t *d, size_t n) {
    uint8_t *copy = (uint8_t *)malloc(n ? n : 1);
    if (copy == NULL) return;
    memcpy(copy, d, n);   /* exact-size heap copy: any over-read is an ASan report */
    mpr_info in;
    mpr_status st = mpr_probe(copy, n, &in);
    if (st == MPR_OK) {
        if (!isfinite(in.duration_s) || in.duration_s < 0 || in.duration_s > MPR_MAX_DURATION_S) abort();
        if (in.width > MPR_MAX_DIM || in.height > MPR_MAX_DIM) abort();
        if ((in.width == 0) != (in.height == 0)) abort();
        if ((in.has_video | in.has_audio) > 1) abort();
    }
    free(copy);
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    check(data, size);
    if (size > 8) check(data, size / 2);
    return 0;
}
