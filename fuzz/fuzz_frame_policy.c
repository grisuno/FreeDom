/* frame_policy: no crash; one more policy, header or ancestor never turns a refusal into a grant, and
 * frame-ancestors 'none' always refuses. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "frame_policy.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size);
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    static const char NONE[] = ",frame-ancestors 'none'", DENY[] = "\nx-frame-options: deny\n";
    static const char *const UP[2] = { "https://a.test", "https://b.test:8443" };
    if (size < 1 || size > 8192) return 0;
    const size_t cut = 1 + data[0] % size, hn = cut - 1, cn = size - cut;
    char *h = (char *)calloc(hn + sizeof DENY, 1), *c = (char *)calloc(cn + sizeof NONE, 1);
    if (h != NULL && c != NULL) {
        memcpy(h, data + 1, hn);
        memcpy(c, data + cut, cn);
        const int one = frp_embed_ok(h, c, "https://a.test", UP, 1), two = frp_embed_ok(h, c, "https://a.test", UP, 2);
        if (two && !one) abort();
        if (frp_sandbox(c, cn) & ~FRP_ALL || frp_sandbox_csp(c) & ~FRP_ALL) abort();
        const int headers_rule = frp_embed_ok("x-frame-options: deny\n", c, "https://a.test", UP, 1) == 0
                              && frp_embed_ok(NULL, c, "https://a.test", UP, 1) == 1;
        memcpy(h + strlen(h), DENY, sizeof DENY);
        if (headers_rule && frp_embed_ok(h, c, "https://a.test", UP, 1)) abort();
        memcpy(c + strlen(c), NONE, sizeof NONE);
        if (frp_embed_ok(h, c, "https://a.test", UP, 1)) abort();
    }
    free(h);
    free(c);
    return 0;
}
