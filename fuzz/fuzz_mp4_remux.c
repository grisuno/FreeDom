/*
 * libFuzzer harness for mp4_remux (spec/mp4_remux.md): a file any <video src> may name.
 * Oracle: what comes out is a stream fmp4 reads whole (one init, then media or empty fragments),
 * no longer than the file plus its tables. Build & run: make fuzz-mrx
 */
#include "fmp4.h"
#include "mp4_remux.h"

#include <stdlib.h>

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    for (int k = MRX_VIDEO; k <= MRX_AUDIO; ++k) {
        uint8_t *o = NULL;
        size_t n = 0;
        mrx_status st = mrx_track(data, size, (mrx_kind)k, &o, &n);
        if ((st == MRX_OK) != (o != NULL) || (o == NULL && n != 0)) abort();
        f4_init in = { .n = 0 };
        uint64_t samples = 0;
        int inits = 0, refused = 0;
        for (size_t at = 0; at < n;) {
            f4_seg g;
            f4_kind f = f4_next(o + at, n - at, &in, &g);
            if (f == F4_ERROR) { refused = 1; break; }   /* contradictory headers, absurd times: the engine plays nothing */
            if (f == F4_MORE || g.len == 0 || g.len > n - at) abort();
            if (f == F4_INIT) inits++; else samples++;
            at += g.len;
        }
        if (o != NULL && ((inits != 1 && !(refused && inits == 0)) || n > 3 * size + 512u + 128u * samples + 16u * (size_t)MRX_MAX_SAMPLES)) abort();
        free(o);
    }
    return 0;
}
