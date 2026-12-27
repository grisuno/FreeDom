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
    /* The parent judges the redirects and the images: it is told before anything is asked for. */
    const char *own = all + had;
    const size_t len = strlen(own);
    const uint8_t tag = TAG_POLICY;
    return tab_write_full(cs->wfd, &tag, 1) == 0 && tab_write_full(cs->wfd, &len, sizeof len) == 0
           && tab_write_full(cs->wfd, own, len) == 0 ? 0 : -1;
}

int child_csp_styles(child_state *cs) {
    if (cs->csp == NULL || cs->idx == NULL || cspm_inline_ok(cs->csp, CSPM_STYLE, "", 0, NULL)) return 0;
    const uint64_t gen = dom_mutation_count(cs->idx);
    if (cs->style_seen != NULL && gen == cs->style_gen) return 0;
    const size_t want = dom_node_count(cs->idx);
    if (want > cs->style_seen_n || cs->style_seen == NULL) {
        uint8_t *g = want < SIZE_MAX / 2 ? (uint8_t *)realloc(cs->style_seen, want * 2 + 1) : NULL;
        if (g == NULL) return -1;
        memset(g + cs->style_seen_n, 0, want * 2 + 1 - cs->style_seen_n);
        cs->style_seen = g;
        cs->style_seen_n = want * 2 + 1;
    }
    size_t n = dom_get_by_tag(cs->idx, "style", NULL, 0);
    dom_node_id *ids = n > 0 ? (dom_node_id *)calloc(n, sizeof *ids) : NULL;
    if (n > 0 && ids == NULL) return -1;
    if (n > 0) n = dom_get_by_tag(cs->idx, "style", ids, n);
    for (size_t i = 0; i < n; ++i) {
        if (ids[i] >= cs->style_seen_n) continue;
        uint8_t *seen = &cs->style_seen[ids[i]];
        size_t len = 0;
        const char *text = *seen == 0 ? dom_text_content(cs->idx, ids[i], &len) : NULL;
        if (*seen == 0 && text != NULL && len > 0) {
            const cspm_asker who = { dom_get_attribute(cs->idx, ids[i], "nonce", NULL), 0 };
            *seen = cspm_inline_ok(cs->csp, CSPM_STYLE, text, len, &who) ? 1 : 2;
            if (*seen == 2) refused(cs, "an inline style", CSPM_STYLE, NULL);
        }
        if (*seen == 2) dom_set_sheet_off(cs->idx, ids[i], 1);
    }
    free(ids);
    cs->style_gen = dom_mutation_count(cs->idx);
    return 0;
}

static int style_attr_ok(void *ctx, const char *text, size_t len) {
    child_state *cs = (child_state *)ctx;
    if (cs->csp == NULL || cspm_style_attr_ok(cs->csp, text, len)) return 1;
    if (len > 0 && !cs->style_told) { cs->style_told = 1; refused(cs, "a style attribute that a script wrote", CSPM_STYLE, NULL); }
    return 0;
}

int child_csp_style_attrs(child_state *cs) {
    cs->style_told = 0;
    dom_set_style_gate(cs->idx, NULL, NULL);
    if (cs->csp == NULL || cs->idx == NULL || cspm_style_attr_ok(cs->csp, "", 0)) return 0;
    dom_set_style_gate(cs->idx, style_attr_ok, cs);
    const size_t n = dom_node_count(cs->idx);
    int told = 0;
    for (size_t i = 0; i < n; ++i) {
        const char *s = dom_get_attribute(cs->idx, (dom_node_id)i, "style", NULL);
        if (s == NULL || cspm_style_attr_ok(cs->csp, s, strlen(s))) continue;
        if (!told++) refused(cs, "the style attribute of an element", CSPM_STYLE, NULL);
        if (dom_remove_attribute(cs->idx, (dom_node_id)i, "style") != DOM_OK) return -1;
    }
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

int child_csp_request_ok(child_state *cs, const char *url, const rqm_ask *ask) {
    if (cs->csp == NULL || ask->dest == RQM_SCRIPT) return 1;   /* judged with its element: child_csp_script_ok, js_dynscript */
    rqm_ask a = *ask;
    a.csp = cs->csp;
    a.initiator = cs->page_url;
    if (cspr_admits(&a, url, 0)) return 1;
    refused(cs, "the loading of a resource", (cspm_kind)cspr_kind(a.dest), url);
    return 0;
}
