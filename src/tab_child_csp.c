/*
 * tab_child_csp -- the page's Content-Security-Policy in the worker (spec/csp.md): the scripts of its source, what its
 * subrequests ask for, and the functions its own script meets (js_csp).
 */
#define _GNU_SOURCE

#include "tab_internal.h"

#include "js_csp.h"

#define SHUT "default-src 'none'"

/* What the policy refused, as Firefox words it. */
static void refused(child_state *cs, const char *what, cspm_kind k, const char *url) {
    char m[512];
    int n = snprintf(m, sizeof m, "Content-Security-Policy: The page\xe2\x80\x99s settings blocked %s (%s)%s%.300s",
                     what, cspm_directive(k), url != NULL ? " at " : "", url != NULL ? url : "");
    if (n > 0) fb_buffer_push(&cs->log, FB_ERROR, m, (size_t)n < sizeof m ? (size_t)n : sizeof m - 1);
}

int child_csp_metas(child_state *cs) {
    int bad = 0;
    char *metas = hp_meta_csp(cs->doc, &bad);
    if (metas == NULL && !bad) return 0;
    size_t n = metas != NULL ? strlen(metas) : 0, had = cs->csp != NULL ? strlen(cs->csp) : 0;
    if (n > CSPM_LIST_MAX) { bad = 1; n = 0; }           /* one that cannot be judged shuts the page */
    char *all = (char *)calloc(had + n + sizeof "," SHUT, 1);
    if (all == NULL) { free(metas); return -1; }
    if (had > 0) { memcpy(all, cs->csp, had); all[had++] = ','; }
    if (bad) memcpy(all + had, SHUT, sizeof SHUT);
    else memcpy(all + had, metas, n);
    free(metas);
    free(cs->csp);
    cs->csp = all;
    return 0;
}

int child_csp_install(child_state *cs) { return jcsp_install(cs->js, cs->csp, cs->page_url); }

int child_csp_script_ok(child_state *cs, const hp_script *s) {
    if (cs->csp == NULL || s->importmap) return 1;
    const cspm_asker who = { s->nonce, 0 };
    if (s->src == NULL) {
        if (cspm_inline_ok(cs->csp, CSPM_SCRIPT, s->text, s->len, &who)) return 1;
        refused(cs, "an inline script", CSPM_SCRIPT, NULL);
        return 0;
    }
    char abs[URL_MAX_LEN];
    const char *url = child_abs(cs, s->src, abs, sizeof abs);
    if (cspm_url_ok(cs->csp, CSPM_SCRIPT, url, cs->page_url, &who, 0)) return 1;
    refused(cs, "a script", CSPM_SCRIPT, url);
    return 0;
}

int child_csp_request_ok(child_state *cs, const char *url, const char *req_headers) {
    if (cs->csp == NULL) return 1;
    rqm_dest d = RQM_FETCH;
    (void)rqm_take_dest(req_headers, &d);
    cspm_kind k = CSPM_CONNECT;
    cspm_asker who = cs->csp_who;
    switch (d) {
        case RQM_SCRIPT: return 1;                       /* judged with its element: child_csp_script_ok, js_dynscript */
        case RQM_MODULE: k = CSPM_SCRIPT; who.inserted = 1; break;      /* the graph of a script already admitted */
        case RQM_STYLE:  k = CSPM_STYLE; break;
        case RQM_IMAGE:  k = CSPM_IMG; break;
        case RQM_FONT:   k = CSPM_FONT; break;
        case RQM_MEDIA:  k = CSPM_MEDIA; break;
        case RQM_WORKER: k = CSPM_WORKER; break;
        default: break;
    }
    if (cspm_url_ok(cs->csp, k, url, cs->page_url, &who, 0)) return 1;
    refused(cs, "the loading of a resource", k, url);
    return 0;
}
