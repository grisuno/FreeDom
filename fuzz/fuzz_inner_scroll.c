/* libFuzzer harness for inner_scroll (spec/inner_scroll.md): arbitrary doubles, contract checked after
 * every step; the table against a plain list that never forgets. */
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "inner_scroll.h"

static double take(const uint8_t **d, size_t *n) {
    double v = 0.0;
    if (*n >= sizeof v) { memcpy(&v, *d, sizeof v); *d += sizeof v; *n -= sizeof v; }
    else *n = 0;
    return v;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    isc_table t;
    isc_clear(&t);
    double shadow[256] = { 0 };
    int written[256] = { 0 }, distinct = 0;
    while (size > 1) {
        uint8_t op = data[0], node = data[1];
        data += 2; size -= 2;
        double a = take(&data, &size), b = take(&data, &size), c = take(&data, &size);
        if (op % 3 == 0) {
            isc_set(&t, node, a);
            if (!written[node]) { written[node] = 1; ++distinct; }
            shadow[node] = isfinite(a) && a > 0.0 ? a : 0.0;
            if (isc_get(&t, node) != shadow[node] || t.n > ISC_MAX) abort();
            for (int i = 0; distinct <= ISC_MAX && i < 256; ++i)
                if (isc_get(&t, (uint32_t)i) != shadow[i]) abort();
        } else if (op % 3 == 1) {
            double v = isc_clamp(a, b);
            if (!isfinite(v) || v < 0.0 || (v > 0.0 && v > b)) abort();
            if (isc_can_move(a, b, c) && !(isfinite(b) && b > 0.0)) abort();
        } else if (op & 0x80) {
            double top = take(&data, &size), h = fabs(take(&data, &size)), cb = take(&data, &size);
            double d = isc_stick(top, h, a, b, c, take(&data, &size), top - fabs(cb), top + h + fabs(cb));
            if (!isfinite(d)) abort();
            if (isfinite(cb) && isfinite(top) && isfinite(h) && fabs(d) > fabs(cb) + 1e-9 * (fabs(top) + h + fabs(cb))) abort();
        } else {
            double y = 0.0, h = 0.0;
            if (isc_thumb(a, b, c, take(&data, &size), &y, &h)) {
                if (!(h > 0.0) || h > a || !(y >= 0.0) || y > a - h) abort();
                double back = isc_from_thumb(a, h, c, y);
                if (!isfinite(back) || back < 0.0 || back > c) abort();
            }
        }
    }
    return 0;
}
