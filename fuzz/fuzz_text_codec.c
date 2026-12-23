/*
 * fuzz_text_codec -- three oracles over tcd_decode: the output is well-formed UTF-8; cutting the input
 * anywhere gives the same text; a fatal decoder fails exactly when the lenient one put a U+FFFD the
 * input did not hold.
 */
#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "text_codec.h"

static void well_formed(const uint8_t *p, size_t n) {
    for (size_t i = 0; i < n;) {
        uint8_t c = p[i];
        size_t k = c < 0x80 ? 1 : c < 0xE0 ? 2 : c < 0xF0 ? 3 : 4;
        assert(c < 0x80 || (c >= 0xC2 && c <= 0xF4));
        assert(k <= n - i);
        for (size_t j = 1; j < k; ++j) assert((p[i + j] & 0xC0) == 0x80);
        if (c == 0xE0) assert(p[i + 1] >= 0xA0);
        if (c == 0xED) assert(p[i + 1] <= 0x9F);
        if (c == 0xF0) assert(p[i + 1] >= 0x90);
        if (c == 0xF4) assert(p[i + 1] <= 0x8F);
        i += k;
    }
}

int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n) {
    if (n < 2) return 0;
    uint8_t enc = (uint8_t)(1 + (d[0] & 3)), bom = d[0] >> 2 & 1, cut = d[1];
    d += 2; n -= 2;
    tcd_state st = { .enc = enc, .ignore_bom = bom }, ft = { .enc = enc, .ignore_bom = bom, .fatal = 1 };
    char *a = NULL, *b = NULL, *f = NULL;
    size_t an = 0, bn = 0, fn = 0, w = 0;
    assert(tcd_decode(&st, d, n, 0, &a, &an) == TCD_OK && strlen(a) <= an);
    well_formed((const uint8_t *)a, an);
    char *all = (char *)malloc(an + 1);
    assert(all != NULL);
    for (size_t i = 0; ; ) {
        size_t k = cut % 7 + 1;
        if (k > n - i) k = n - i;
        int last = i + k == n;
        assert(tcd_decode(&st, d + i, k, !last, &b, &bn) == TCD_OK && w + bn <= an);
        memcpy(all + w, b, bn);
        w += bn;
        free(b);
        i += k;
        cut = (uint8_t)(cut * 5 + 3);
        if (last) break;
    }
    assert(w == an && memcmp(all, a, an) == 0);
    tcd_status r = tcd_decode(&ft, d, n, 0, &f, &fn);
    if (r == TCD_OK) assert(fn == an && memcmp(f, a, an) == 0);
    else { int hit = 0; for (size_t i = 0; i + 2 < an; ++i) hit |= memcmp(a + i, "\xEF\xBF\xBD", 3) == 0; assert(hit && f == NULL); }
    tcd_scrub(all, an);
    assert(memcmp(all, a, an) == 0);      /* nothing to scrub in well-formed text */
    free(a); free(all); free(f);
    return 0;
}
