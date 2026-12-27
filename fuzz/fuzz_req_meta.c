/* Request metadata (spec/req_meta.md) over two hostile URLs. Oracle: what is written is one header
 * line's worth of a printable http(s) URL, with no fragment and no credentials, and nothing secure
 * is told to an insecure target. */
#include "csp_request.h"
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
        || (unsigned)rqm_rp_from_headers(a) >= RQM_RP_COUNT
        || (unsigned)rqm_rp_from_html((const char *)data, size) >= RQM_RP_COUNT) abort();
    rqm_dest got = RQM_WORKER;
    const char *rest = rqm_take_dest(b, &got);
    if (rest < b || rest > b + strlen(b) || (unsigned)got >= RQM_DEST_COUNT) abort();
    /* The ask line: what it carries comes back whole, never reaches the headers, and an ask judged twice agrees. */
    rqm_ask ask = { .initiator = "https://a.test/d/p" }, back;
    const char *after = rqm_take_ask(b, &ask);
    if (after < b || after > b + strlen(b) || strlen(ask.nonce) >= RQM_NONCE_MAX || (unsigned)ask.dest >= RQM_DEST_COUNT) abort();
    for (const char *c = ask.nonce; *c != '\0'; ++c) if (*c <= ' ' || *c > '~') abort();
    char line[RQM_NONCE_MAX + 16];
    if (rqm_take_ask(b, &back) != rest) abort();
    if (*rqm_take_ask(rqm_ask_line(ask.dest, ask.nonce, ask.inserted, ask.own_rp, line), &back) != '\0' || back.dest != ask.dest
        || back.inserted != ask.inserted || back.own_rp != ask.own_rp || (unsigned)ask.own_rp >= RQM_RP_COUNT || strcmp(back.nonce, ask.nonce) != 0) abort();
    (void)rqm_ask_line(RQM_SCRIPT, b, data[0] & 1, data[0] % 11, line);
    if (strlen(line) >= sizeof line || strchr(line, '\n') != line + strlen(line) - 1) abort();
    ask.dest = (rqm_dest)(data[0] % RQM_DEST_COUNT);
    ask.csp = a;
    const int direct = cspr_admits(&ask, b, 0), hop = cspr_admits(&ask, b, 1);
    if (direct && !hop) abort();                       /* a redirect only forgets the path */
    if (ask.dest == RQM_DOCUMENT && !direct) abort();
    if (cspm_style_attr_ok(a, b, strlen(b)) && !cspm_style_attr_ok(NULL, b, strlen(b))) abort();
    free(a);
    free(b);
    return 0;
}
