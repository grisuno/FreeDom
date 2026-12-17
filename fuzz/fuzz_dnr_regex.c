/*
 * fuzz_dnr_regex -- the Pike VM (drx_search) must agree with a backtracking matcher over the
 * same tree (drx_search_slow) on every pattern it accepts (spec/dnr_regex.md 4).
 * Input: [flags][pattern bytes] 0x00 [text bytes].
 */
#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "dnr_regex.h"

int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n) {
    if (n < 2) return 0;
    const char *p = (const char *)d + 1;
    const uint8_t *z = memchr(d + 1, 0, n - 1);
    size_t pl = z ? (size_t)(z - (d + 1)) : n - 1;
    const char *t = z ? (const char *)z + 1 : "";
    size_t tl = z ? n - (size_t)(z - d) - 1 : 0;
    if (tl > 64) tl = 64;   /* the oracle is exponential */
    drx *r = NULL;
    if (drx_compile(p, pl, d[0] & 1, &r) != DRX_OK) { assert(r == NULL); return 0; }
    int fast = drx_search(r, t, tl);
    int slow = drx_search_slow(r, t, tl);
    if (slow >= 0) assert(fast == slow);
    drx_free(r);
    return 0;
}
