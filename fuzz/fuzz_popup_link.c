/* fuzz_popup_link -- random link/route/gone sequences against a naive model (spec/popup_link.md). */
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "popup_link.h"
#include "frame_broker.h"

typedef struct { uint32_t o, p; int k; } mlink;

int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n) {
    pl_table t;
    pl_init(&t);
    mlink m[PL_MAX_LINKS];
    size_t mn = 0;
    for (size_t i = 0; i + 3 < n; i += 4) {
        uint32_t a = d[i + 1] % 8, b = d[i + 2] % 8;
        int k = (int)(d[i + 3] % 6) - 1;
        switch (d[i] % 4) {
        case 0: {
            int ok = (a != 0 && b != 0 && a != b && k > 0 && mn < PL_MAX_LINKS);
            for (size_t j = 0; ok && j < mn; ++j)
                if (m[j].p == b || (m[j].o == a && m[j].k == k)) ok = 0;
            int r = pl_link(&t, a, b, k);
            if ((r == 0) != ok) abort();
            if (ok) { m[mn].o = a; m[mn].p = b; m[mn].k = k; mn++; }
            break;
        }
        case 1: {
            uint32_t dest = 0, want = 0;
            char rel[PL_REL_MAX];
            for (size_t j = 0; j < mn; ++j) {
                if (k == 0 && m[j].p == a) want = m[j].o;
                if (k > 0 && m[j].o == a && m[j].k == k) want = m[j].p;
            }
            int r = pl_route(&t, a, k, &dest, rel, sizeof rel);
            if (want == 0 ? (r != -1) : (r != 0 || dest != want)) abort();
            if (r == 0 && strlen(rel) >= sizeof rel) abort();
            break;
        }
        case 2: {
            pl_note out[PL_MAX_LINKS];
            size_t want = 0;
            for (size_t j = 0; j < mn; ) {
                if (a != 0 && (m[j].o == a || m[j].p == a)) { want++; m[j] = m[--mn]; } else ++j;
            }
            if (pl_gone(&t, a, out, PL_MAX_LINKS) != want) abort();
            break;
        }
        default: {
            char tgt[16];
            size_t tl = (size_t)(d[i + 3] % sizeof tgt);
            if (i + 4 + tl > n) tl = 0;
            memcpy(tgt, d + i + 4 > d + n ? d : d + i + 4, tl);
            tgt[tl] = '\0';
            (void)fbk_target_admits(tgt, "https://a.com", (a & 1) ? "null" : "https://a.com");
            break;
        }
        }
    }
    return 0;
}
