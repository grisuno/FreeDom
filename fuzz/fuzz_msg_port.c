/* fuzz_msg_port -- random transfer/route/close/gone against a naive model, plus mp_parse. */
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "msg_port.h"

typedef struct { uint64_t g; uint32_t h[2]; } mch;

int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n) {
    if (n > 0 && d[0] == 'P') {   /* parser: must never read past n, counts bounded */
        mp_ref r[MP_MAX_PER_MSG];
        int k = mp_parse((const char *)d + 1, n - 1, r, MP_MAX_PER_MSG);
        if (k > MP_MAX_PER_MSG) abort();
        for (int i = 0; i < k; ++i) if (r[i].gid == 0 || r[i].gid > MP_GID_MAX || (r[i].side >> 1)) abort();
        return 0;
    }
    mp_table t;
    mp_init(&t);
    mch m[MP_MAX_CHANNELS];
    size_t mn = 0;
    for (size_t i = 0; i + 3 < n; i += 4) {
        uint32_t a = d[i + 1] % 6, b = d[i + 2] % 6;
        uint64_t g = (uint64_t)(d[i + 3] % 5);
        int side = d[i] >> 7;
        size_t j = 0;
        while (j < mn && m[j].g != g) ++j;
        switch (d[i] % 4) {
        case 0: {
            int want;
            if (a == 0 || b == 0 || a == b || g == 0) want = -1;
            else if (j < mn) want = (m[j].h[side] == a) ? 0 : -1;
            else want = (mn < MP_MAX_CHANNELS) ? 0 : -1;
            if (mp_transfer(&t, a, b, g, side) != want) abort();
            if (want == 0) {
                if (j == mn) { m[mn].g = g; m[mn].h[side] = b; m[mn].h[1 - side] = a; mn++; }
                else m[j].h[side] = b;
            }
            break;
        }
        case 1: {
            uint32_t dst = 0;
            int want = (a != 0 && g != 0 && j < mn && m[j].h[side] == a) ? 0 : -1;
            int r = mp_route(&t, a, g, side, &dst);
            if (r != want || (r == 0 && dst != m[j].h[1 - side])) abort();
            break;
        }
        case 2:
            mp_close(&t, a, g, side);
            if (a != 0 && g != 0 && j < mn && m[j].h[side] == a) m[j] = m[--mn];
            break;
        default:
            mp_gone(&t, a);
            for (size_t k = 0; a != 0 && k < mn; )
                if (m[k].h[0] == a || m[k].h[1] == a) m[k] = m[--mn]; else ++k;
            break;
        }
    }
    return 0;
}
