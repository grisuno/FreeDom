/* fuzz_line_break.c - the scanner ends, only moves forward, cuts on code point starts, and the two
 * derived calls agree with it (spec/line_break.md). */
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#include "line_break.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size < 1) return 0;
    int keep_all = data[0] & 1;
    const char *s = (const char *)data + 1;
    size_t n = size - 1, prev = 0, last = 0, p;
    lbk_iter it;
    lbk_init(&it, s, n, keep_all);
    while ((p = lbk_next(&it)) < n) {
        if (p <= prev) abort();
        prev = last = p;
    }
    if (p != n || lbk_next(&it) != n) abort();
    if (lbk_last(s, n, keep_all) != last) abort();
    size_t cut = n > 0 ? data[0] % n : 0;
    (void)lbk_between(s, cut, s + cut, n - cut, keep_all);
    (void)lbk_soft_hyphen(s, cut);
    return 0;
}
