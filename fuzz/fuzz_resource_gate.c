/* resource_gate: no crash; without the two headers everything is admitted; the user is never refused by CORP. */
#define _GNU_SOURCE
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "cookie.h"
#include "resource_gate.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size);
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size < 2 || size > 4096) return 0;
    char *s = (char *)calloc(size, 1);
    if (s == NULL) return 0;
    memcpy(s, data + 1, size - 1);
    const rqm_dest d = (rqm_dest)(data[0] % RQM_DEST_COUNT);
    char *ct = strchr(s, '\n');
    if (ct != NULL) *ct++ = '\0';
    const int r = rsg_admits(d, "https://a.test/", "https://b.test/x", s, ct);
    if (!r && (ct == NULL || (strcasestr(ct, "nosniff") == NULL && strcasestr(ct, "same-") == NULL))) abort();
    if (d == RQM_IMAGE && !rsg_admits(d, NULL, "https://b.test/x", s, ct)) abort();
    if (rsg_coop(ct) != RSG_COOP_NONE && strcasestr(ct, "opener-policy") == NULL) abort();
    if (ck_clears(ct) != 0 && strcasestr(ct, "clear-site-data") == NULL) abort();
    free(s);
    return 0;
}
