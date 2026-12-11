#include "style_set.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t fnv1a(const char *s, size_t n) {
    uint64_t h = 1469598103934665603ULL;
    for (size_t i = 0; i < n; ++i) h = (h ^ (uint8_t)s[i]) * 1099511628211ULL;
    return h;
}

static int lower_ascii(int c) {
    return (c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c;
}

/* "@layer" anywhere, ASCII case-insensitive: its first declaration ranks the layer. */
static int has_layer(const char *s, size_t n) {
    static const char kw[] = "@layer";
    const size_t kl = sizeof kw - 1;
    for (size_t i = 0; i + kl <= n; ++i) {
        if (s[i] != '@') continue;
        size_t k = 1;
        while (k < kl && lower_ascii((unsigned char)s[i + k]) == kw[k]) ++k;
        if (k == kl) return 1;
    }
    return 0;
}

size_t sts_keep_mask(const char *const *txt, const size_t *len, size_t n, unsigned char *keep) {
    if (txt == NULL || len == NULL || keep == NULL || n == 0) return 0;
    for (size_t i = 0; i < n; ++i) keep[i] = 1;
    if (n > SIZE_MAX / 4 / sizeof(size_t)) return n;
    size_t cap = 16;
    while (cap < n * 2) cap *= 2;
    size_t *slot = (size_t *)calloc(cap, sizeof *slot);   /* index + 1; 0 = empty */
    uint64_t *hash = (uint64_t *)calloc(n, sizeof *hash);
    if (slot == NULL || hash == NULL) {
        free(slot);
        free(hash);
        return n;
    }
    size_t kept = n;
    /* From the last text back: a text equal to one already seen has a LATER twin. */
    for (size_t r = n; r-- > 0;) {
        if (txt[r] == NULL || len[r] == 0) continue;
        hash[r] = fnv1a(txt[r], len[r]);
        size_t at = (size_t)hash[r] & (cap - 1);
        int dup = 0;
        while (slot[at] != 0) {
            size_t j = slot[at] - 1;
            if (hash[j] == hash[r] && len[j] == len[r] && memcmp(txt[j], txt[r], len[r]) == 0) {
                dup = 1;
                break;
            }
            at = (at + 1) & (cap - 1);
        }
        if (!dup) {
            slot[at] = r + 1;
            continue;
        }
        if (has_layer(txt[r], len[r])) continue;
        keep[r] = 0;
        --kept;
    }
    free(slot);
    free(hash);
    return kept;
}
