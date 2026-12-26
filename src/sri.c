/*
 * sri -- see include/sri.h and spec/sri.md.
 */
#include "sri.h"

#include <stdint.h>
#include <string.h>

#include "csp_internal.h"
#include "sha2.h"

#define PREFIX (sizeof "sha256-" - 1)

/* The algorithm a token names, SHA_1 for none of ours. */
static sha_alg alg_of(span t) {
    return starts(t, "sha256-") ? SHA_256 : starts(t, "sha384-") ? SHA_384 : starts(t, "sha512-") ? SHA_512 : SHA_1;
}

/* The value of a base64 or base64url letter, -1 for anything else. */
static int b64(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    return c == '+' || c == '-' ? 62 : c == '/' || c == '_' ? 63 : -1;
}

int sri_hash_ok(const char *tok, size_t n, const void *data, size_t len) {
    const span t = { tok, n };
    if (tok == NULL || alg_of(t) == SHA_1) return 0;
    const sha_alg alg = alg_of(t);
    const size_t want_len = sha_digest_len(alg);
    uint8_t want[SHA_MAX_DIGEST], got[SHA_MAX_DIGEST];
    size_t o = 0;
    unsigned acc = 0, bits = 0;
    while (n > PREFIX && tok[n - 1] == '=') --n;
    for (size_t i = PREFIX; i < n; ++i) {
        const int v = b64(tok[i]);
        if (v < 0) return 0;
        acc = (acc << 6 | (unsigned)v) & 0xffffu;
        bits += 6;
        if (bits < 8) continue;
        bits -= 8;
        if (o == want_len) return 0;
        want[o++] = (uint8_t)(acc >> bits);
    }
    return o == want_len && sha_digest(alg, data != NULL ? data : "", data != NULL ? len : 0, got) == 0
        && memcmp(want, got, want_len) == 0;
}

int sri_ok(const char *integrity, const void *data, size_t len) {
    if (integrity == NULL) return 1;
    const span all = { integrity, strlen(integrity) };
    sha_alg best = SHA_1;
    span rest = all, t;
    while (next_token(&rest, &t))
        if (alg_of(t) > best) best = alg_of(t);
    if (best == SHA_1) return 1;
    rest = all;
    while (next_token(&rest, &t)) {
        if (alg_of(t) != best) continue;
        const char *opt = (const char *)memchr(t.p, '?', t.n);
        if (sri_hash_ok(t.p, opt != NULL ? (size_t)(opt - t.p) : t.n, data, len)) return 1;
    }
    return 0;
}
