/* csp_request -- see include/csp_request.h and spec/csp.md. */
#include "csp_request.h"

int cspr_kind(rqm_dest d) {
    switch (d) {
        case RQM_DOCUMENT: return -1;
        case RQM_IFRAME:   return CSPM_FRAME;
        case RQM_SCRIPT:
        case RQM_MODULE:   return CSPM_SCRIPT;
        case RQM_STYLE:    return CSPM_STYLE;
        case RQM_IMAGE:    return CSPM_IMG;
        case RQM_FONT:     return CSPM_FONT;
        case RQM_MEDIA:    return CSPM_MEDIA;
        case RQM_WORKER:   return CSPM_WORKER;
        default:           return CSPM_CONNECT;
    }
}

int cspr_admits(const rqm_ask *a, const char *url, int redirected) {
    const int k = cspr_kind(a->dest);
    if (a->csp == NULL || k < 0) return 1;
    /* A module's graph belongs to a script already admitted: what 'strict-dynamic' trusts. */
    const cspm_asker who = { a->nonce, a->inserted || a->dest == RQM_MODULE };
    return cspm_url_ok(a->csp, (cspm_kind)k, url, a->csp_self != NULL ? a->csp_self : a->initiator, &who, redirected);
}
