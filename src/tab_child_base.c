/*
 * tab_child_base -- the document base URL (HTML 2.4.3) in the worker: the first connected <base href>
 * resolved against the page's address, or that address (spec/tab.md "URL base").
 *
 * The parent resolves a relative address against the page of the TAB, which is neither the page of an
 * iframe nor aware of <base>: what leaves the worker is absolute whenever this worker can say so. It
 * widens nothing -- the parent judges the absolute address like any other.
 */
#define _GNU_SOURCE

#include "tab_internal.h"

const char *child_base(child_state *cs) {
    if (cs->page_url == NULL || cs->idx == NULL) return cs->page_url;
    uint64_t gen = dom_mutation_count(cs->idx) + 1;
    if (gen == cs->base_gen) return cs->base_url != NULL ? cs->base_url : cs->page_url;
    cs->base_gen = gen;
    free(cs->base_url);
    cs->base_url = NULL;
    dom_node_id n[BASE_SCAN_MAX];
    size_t k = dom_live_by_tag(cs->idx, "base", n, BASE_SCAN_MAX);
    for (size_t i = 0; i < k && i < BASE_SCAN_MAX; ++i) {
        const char *href = dom_get_attribute(cs->idx, n[i], "href", NULL);
        if (href == NULL) continue;
        char abs[URL_MAX_LEN];
        if (tab_url_resolve(NULL, cs->page_url, href, abs, sizeof abs) == 0 && cspm_url_ok(cs->csp, CSPM_BASE, abs, cs->page_url, NULL, 0) && strcmp(abs, cs->page_url) != 0)
            cs->base_url = strdup(abs);
        break;                                  /* only the first one with an href counts */
    }
    return cs->base_url != NULL ? cs->base_url : cs->page_url;
}

void child_base_forget(child_state *cs) {
    free(cs->base_url);
    cs->base_url = NULL;
    cs->base_gen = 0;
}

const char *child_abs(child_state *cs, const char *url, char *out, size_t cap) {
    if (url == NULL || url_has_scheme(url)) return url;
    return tab_url_resolve(NULL, child_base(cs), url, out, cap) == 0 ? out : url;
}

int child_write_view(int wfd, child_state *cs, pv_view *v) {
    const char *base = child_base(cs);
    if (base != NULL && base != cs->page_url) pv_rebase(v, base, tab_url_resolve, NULL);
    return write_view(wfd, v);
}
