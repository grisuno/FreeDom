/* fuzz_blur_cache -- every answer of the cache equals a blur made from scratch (spec/blur_cache.md). */
#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "blur_cache.h"

int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n) {
    if (n < 4) return 0;
    bbc_cache *c = bbc_new(1u + d[0] * 64u, 1u + d[1] % 5u);
    assert(c != NULL);
    d += 2; n -= 2;
    while (n >= 4) {
        int w = 1 + d[0] % 12, h = 1 + d[1] % 8, stride = w * 4 + (d[2] & 3) * 4;
        double sigma = (double)(d[3] % 6) * 0.7;
        unsigned char a[60 * 8], b[60 * 8];
        for (int i = 0; i < stride * h; ++i) a[i] = (unsigned char)(i * 11 + (d[2] >> 2));
        a[d[3] % (stride * h)] ^= (unsigned char)(d[3] >> 6);
        memcpy(b, a, sizeof b);
        int ra = bbc_blur(c, a, w, h, stride, sigma), rb = bbc_blur(NULL, b, w, h, stride, sigma);
        assert(ra == rb && memcmp(a, b, (size_t)(stride * h)) == 0);
        assert(bbc_bytes(c) <= 1u + 255u * 64u);
        d += 4; n -= 4;
    }
    bbc_free(c);
    return 0;
}
