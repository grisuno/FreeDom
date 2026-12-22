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
    size_t at = 0, cap[DRX_CAPS];
    int slow = drx_search_slow(r, t, tl, &at);
    if (slow >= 0) assert(fast == slow);
    drx *g = NULL;
    if (drx_compile_groups(p, pl, d[0] & 1, &g) == DRX_OK) {   /* the groups change nothing else */
        assert(drx_search(g, t, tl) == fast);
        int m = drx_match(g, t, tl, cap);
        assert(m < 0 || m == fast);
        if (m == 1) {
            if (slow == 1) assert(cap[0] == at);
            assert(cap[0] <= cap[1] && cap[1] <= tl);
            for (int k = 1; k <= 9; ++k) {
                if (cap[2 * k] == DRX_NONE || cap[2 * k + 1] == DRX_NONE) continue;
                assert(k <= drx_groups(g));
                assert(cap[0] <= cap[2 * k] && cap[2 * k] <= cap[2 * k + 1] && cap[2 * k + 1] <= cap[1]);
            }
        }
        drx_free(g);
    }
    drx_free(r);
    return 0;
}
