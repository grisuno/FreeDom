/*
 * libFuzzer harness for fmp4 + mse_store (spec/mse.md). The bytes are what a page hands to
 * SourceBuffer.appendBuffer: hostile by definition.
 *
 * Oracle: the cutter never names more bytes than it was given, always advances, a media segment has
 * start < end inside the declared range, and the store keeps its segments sorted, disjoint and
 * within its quota.
 *
 * Build & run: make fuzz-f4
 */
#include "fmp4.h"
#include "mse_store.h"

#include <stdlib.h>

#define QUOTA 4096u

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    f4_init init = { .n = 0 };
    mst_store st;
    mst_open(&st, QUOTA);
    size_t at = 0;
    while (at < size) {
        f4_seg sg;
        f4_kind k = f4_next(data + at, size - at, &init, &sg);
        if (k == F4_MORE || k == F4_ERROR) break;
        if (sg.len == 0 || sg.len > size - at) abort();
        if (k == F4_INIT) {
            if (init.n < 1 || init.n > F4_MAX_TRACKS) abort();
            (void)mst_set_init(&st, data + at, sg.len);
        } else if (k == F4_MEDIA) {
            if (sg.start_us >= sg.end_us) abort();
            (void)mst_add(&st, sg.start_us, sg.end_us, 0, data + at, sg.len);
            if ((sg.len & 3u) == 0) mst_remove(&st, sg.start_us, sg.start_us + 500000);
        }
        at += sg.len;
    }
    size_t held = 0;
    for (size_t i = 0; i < st.n; ++i) {
        if (st.seg[i].start_us >= st.seg[i].end_us) abort();
        if (i > 0 && st.seg[i].start_us < st.seg[i - 1].end_us) abort();
        held += st.seg[i].len;
    }
    if (held > QUOTA || held > st.bytes) abort();
    mst_range r[8];
    if (mst_ranges(&st, r, 8) > 8) abort();
    (void)mst_find(&st, 0);
    mst_close(&st);
    return 0;
}
