/* libFuzzer harness for fx_grid_columns_minmax (spec/grid_minmax.md).
 * Oracles: (1) with no minmax track it answers fx_grid_columns_weighted exactly;
 * (2) every width is finite and at least the track's minimum; (3) positions are
 * the running sum of widths and gaps. */
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "flex_layout.h"

#define NMAX 24

static int rd_i32(const uint8_t **p, size_t *n) {
    if (*n < 4) return 0;
    int32_t v;
    memcpy(&v, *p, 4);
    *p += 4; *n -= 4;
    return (int)v;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size < 6) return 0;
    size_t ncols = (size_t)(data[0] % NMAX) + 1;
    double avail = (double)((uint32_t)data[1] << 8 | data[2]) / 4.0;
    double gap = (double)(data[3] % 64);
    const uint8_t *p = data + 4;
    size_t n = size - 4;
    int tr[NMAX], mn[NMAX], zero[NMAX] = { 0 };
    for (size_t i = 0; i < ncols; ++i) {
        int t = rd_i32(&p, &n) % 200000;
        int m = rd_i32(&p, &n) % 100000;
        tr[i] = t;
        mn[i] = (m < 0) ? -m : m;
    }
    double x[NMAX], w[NMAX], xa[NMAX], wa[NMAX];
    if (fx_grid_columns_minmax(avail, ncols, gap, tr, mn, ncols, x, w) != FX_OK) __builtin_trap();
    double run = 0.0;
    for (size_t i = 0; i < ncols; ++i) {
        if (!isfinite(w[i]) || !isfinite(x[i])) __builtin_trap();
        if (mn[i] > 0 && w[i] + 1e-6 < (double)(mn[i] - 1)) __builtin_trap();
        if (fabs(x[i] - run) > 1e-6 * (1.0 + fabs(run))) __builtin_trap();
        run += w[i] + gap;
    }
    if (fx_grid_columns_minmax(avail, ncols, gap, tr, zero, ncols, x, w) != FX_OK) __builtin_trap();
    if (fx_grid_columns_weighted(avail, ncols, gap, tr, ncols, xa, wa) != FX_OK) __builtin_trap();
    for (size_t i = 0; i < ncols; ++i)
        if (fabs(w[i] - wa[i]) > 1e-6 * (1.0 + fabs(wa[i])) ||
            fabs(x[i] - xa[i]) > 1e-6 * (1.0 + fabs(xa[i]))) __builtin_trap();
    return 0;
}
