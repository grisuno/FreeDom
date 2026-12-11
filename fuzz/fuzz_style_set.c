/* libFuzzer: sts_keep_mask over hostile texts (spec/style_set.md). The input is split on 0x00
 * into up to 64 texts; the mask must equal a naive quadratic oracle and the count must match. */
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "style_set.h"

enum { MAX_TEXTS = 64 };

static int lower_ascii(int c) { return (c >= 'A' && c <= 'Z') ? c + 32 : c; }

static int oracle_layer(const char *s, size_t n) {
    for (size_t i = 0; i + 6 <= n; ++i) {
        if (s[i] != '@') continue;
        if (lower_ascii((unsigned char)s[i + 1]) == 'l' && lower_ascii((unsigned char)s[i + 2]) == 'a'
            && lower_ascii((unsigned char)s[i + 3]) == 'y' && lower_ascii((unsigned char)s[i + 4]) == 'e'
            && lower_ascii((unsigned char)s[i + 5]) == 'r')
            return 1;
    }
    return 0;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    const char *txt[MAX_TEXTS];
    size_t len[MAX_TEXTS];
    unsigned char keep[MAX_TEXTS];
    size_t n = 0, start = 0;
    for (size_t i = 0; i <= size && n < MAX_TEXTS; ++i) {
        if (i == size || data[i] == 0) {
            size_t l = i - start;
            txt[n] = (l == 0 && (n % 3) == 2) ? NULL : (const char *)data + start;
            len[n] = l;
            ++n;
            start = i + 1;
        }
    }
    size_t kept = sts_keep_mask(txt, len, n, keep);
    size_t count = 0;
    for (size_t i = 0; i < n; ++i) {
        int expect = 1;
        if (txt[i] != NULL && len[i] > 0 && !oracle_layer(txt[i], len[i])) {
            for (size_t j = i + 1; j < n; ++j)
                if (txt[j] != NULL && len[j] == len[i] && memcmp(txt[j], txt[i], len[i]) == 0) {
                    expect = 0;
                    break;
                }
        }
        if (keep[i] != expect) abort();
        count += keep[i];
    }
    if (n > 0 && count != kept) abort();
    return 0;
}
