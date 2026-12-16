/* Request metadata (spec/req_meta.md) over two hostile URLs. Oracle: what is written is one header
 * line's worth of a printable http(s) URL, with no fragment and no credentials, and nothing secure
 * is told to an insecure target. */
#include "req_meta.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static void check_value(const char *v) {
    if (strncmp(v, "http://", 7) != 0 && strncmp(v, "https://", 8) != 0) abort();
    const char *auth = strstr(v, "://") + 3;
    size_t alen = strcspn(auth, "/?");
    if (alen == 0 || memchr(auth, '@', alen) != NULL) abort();
    for (const char *p = v; *p != '\0'; ++p)
        if ((unsigned char)*p <= 0x20 || *p == 0x7f || *p == '#') abort();
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size < 4 || size > 8192) return 0;
    rqm_dest d = (rqm_dest)(data[0] % RQM_DEST_COUNT);
    int share = data[1] & 1;
    static const char *const methods[] = { "GET", "HEAD", "POST", "PUT" };
    const char *method = methods[(data[1] >> 1) & 3];
    size_t cut = 3 + (size_t)data[2] * (size - 3) / 256;
    char *a = (char *)malloc(cut - 3 + 1), *b = (char *)malloc(size - cut + 1);
    if (a == NULL || b == NULL) { free(a); free(b); return 0; }
    memcpy(a, data + 3, cut - 3);
    a[cut - 3] = '\0';
    memcpy(b, data + cut, size - cut);
    b[size - cut] = '\0';

    char out[RQM_REFERER_MAX], org[RQM_ORIGIN_MAX];
    if (rqm_referer(a, b, share, out, sizeof out)) {
        check_value(out);
        if (strncmp(out, "https:", 6) == 0 && strncmp(b, "http:", 5) == 0) abort();
    }
    if (rqm_origin(a, b, d, method, share, org, sizeof org) && strcmp(org, "null") != 0) {
        check_value(org);
        if (strpbrk(strstr(org, "://") + 3, "/?") != NULL) abort();
    }
    if (rqm_origin_of(a, org, sizeof org) == 0) {
        check_value(org);
        char again[RQM_ORIGIN_MAX];
        if (rqm_origin_of(org, again, sizeof again) != 0 || strcmp(org, again) != 0) abort();
        if (rqm_site_of(a, a) != RQM_SITE_ORIGIN) abort();
    }
    if (rqm_site_token(rqm_site_of(a, b)) == NULL) abort();
    /* Referrer Policy: no policy says more than the doctrine allows; the parsers stay in range. */
    rqm_rpolicy pol = (rqm_rpolicy)(data[0] % RQM_RP_COUNT);
    char pv[RQM_REFERER_MAX];
    int got_p = rqm_referer_policy(a, b, share, pol, pv, sizeof pv);
    if (got_p) {
        check_value(pv);
        if (pol == RQM_RP_NO_REFERRER) abort();
        char oa[RQM_ORIGIN_MAX], ob[RQM_ORIGIN_MAX];
        int same = rqm_origin_of(a, oa, sizeof oa) == 0 && rqm_origin_of(b, ob, sizeof ob) == 0 && strcmp(oa, ob) == 0;
        if (!same && !share) abort();
        if (strncmp(pv, "https:", 6) == 0 && strncmp(b, "http:", 5) == 0) abort();
    }
    if (pol == RQM_RP_DEFAULT && got_p != rqm_referer(a, b, share, out, sizeof out)) abort();
    if ((unsigned)rqm_rp_parse(a, strlen(a)) >= RQM_RP_COUNT || (unsigned)rqm_rp_meta(b, strlen(b)) >= RQM_RP_COUNT
        || (unsigned)rqm_rp_from_html((const char *)data, size) >= RQM_RP_COUNT) abort();
    rqm_dest got = RQM_WORKER;
    const char *rest = rqm_take_dest(b, &got);
    if (rest < b || rest > b + strlen(b) || (unsigned)got >= RQM_DEST_COUNT) abort();
    free(a);
    free(b);
    return 0;
}
