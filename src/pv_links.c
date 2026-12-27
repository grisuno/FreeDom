/*
 * pv_links -- the element -> hyperlink table a view carries (spec/page_view.md "Enlaces por
 * elemento"); contract in include/page_view.h.
 *
 * A text run names its own href. A picture, or the box of an element, does not: the click on an
 * <a><img></a>, on the padding of a button-like link or on an ::after stretched over a card has to
 * ask which hyperlink the element under it belongs to.
 */
#define _POSIX_C_SOURCE 200809L

#include "page_view.h"

#include <stdlib.h>
#include <string.h>

#include "freedom_config.h"
#include "req_meta.h"

void pv_links_clear(pv_links *l) {
    if (l == NULL) return;
    for (size_t i = 0; i < l->nhref; ++i) free(l->href[i]);
    free(l->href);
    free(l->entry);
    free(l->blank);
    free(l->policy);
    memset(l, 0, sizeof *l);
}

int pv_links_href(pv_links *l, const char *href, size_t len) {
    if (l == NULL || href == NULL || len == 0 || len > FC_LINK_HREF_MAX || l->nhref >= FC_LINKS_MAX) return -1;
    if (l->nhref == l->caphref) {
        size_t cap = l->caphref != 0 ? l->caphref * 2 : 16;
        char **g = (char **)realloc(l->href, cap * sizeof *g);
        if (g == NULL) return -1;
        l->href = g;
        l->caphref = cap;
    }
    char *s = (char *)malloc(len + 1);
    if (s == NULL) return -1;
    memcpy(s, href, len);
    s[len] = '\0';
    l->href[l->nhref] = s;
    return (int)l->nhref++;
}

int pv_links_add(pv_links *l, dom_node_id node, int32_t href) {
    if (l == NULL || node == DOM_NODE_NONE || href < 0 || (size_t)href >= l->nhref || l->n >= FC_LINKS_MAX) return -1;
    if (l->n == l->cap) {
        size_t cap = l->cap != 0 ? l->cap * 2 : 32;
        pv_link_entry *g = (pv_link_entry *)realloc(l->entry, cap * sizeof *g);
        if (g == NULL) return -1;
        l->entry = g;
        l->cap = cap;
    }
    l->entry[l->n++] = (pv_link_entry){ node, href };
    return 0;
}

const char *pv_links_find(const pv_links *l, dom_node_id node) {
    for (size_t i = 0; l != NULL && node != DOM_NODE_NONE && i < l->n; ++i)
        if (l->entry[i].node == node) return l->href[l->entry[i].href];
    return NULL;
}

/* Appends to one of the table's lists. */
static int list_add(int32_t **list, size_t *n, size_t *cap, int32_t v) {
    if (*n >= FC_LINKS_MAX) return -1;
    if (*n == *cap) {
        size_t more = *cap != 0 ? *cap * 2 : 16;
        int32_t *g = (int32_t *)realloc(*list, more * sizeof *g);
        if (g == NULL) return -1;
        *list = g;
        *cap = more;
    }
    (*list)[(*n)++] = v;
    return 0;
}

static int list_has(const pv_links *l, const int32_t *list, size_t n, const char *href) {
    for (size_t i = 0; href != NULL && i < n; ++i)
        if (strcmp(l->href[list[i]], href) == 0) return 1;
    return 0;
}

int pv_links_blank_add(pv_links *l, int32_t href) {
    return l != NULL && href >= 0 && (size_t)href < l->nhref ? list_add(&l->blank, &l->nblank, &l->capblank, href) : -1;
}

int pv_links_is_blank(const pv_links *l, const char *href) {
    return l != NULL && list_has(l, l->blank, l->nblank, href);
}

int pv_links_policy_add(pv_links *l, int32_t word) {
    const int rp = word % 16;
    if (l == NULL || word < 0 || rp <= RQM_RP_UNSET || rp >= RQM_RP_COUNT || (size_t)(word / 32) >= l->nhref) return -1;
    return list_add(&l->policy, &l->npolicy, &l->cappolicy, word);
}

int pv_links_policy(const pv_links *l, int image, const char *href) {
    int rp = RQM_RP_UNSET;
    for (size_t i = 0; l != NULL && href != NULL && i < l->npolicy; ++i) {
        const int32_t w = l->policy[i];
        if ((w / 16) % 2 != (image != 0) || strcmp(l->href[w / 32], href) != 0) continue;
        if (w % 16 == RQM_RP_NO_REFERRER) return RQM_RP_NO_REFERRER;
        if (rp == RQM_RP_UNSET) rp = w % 16;
    }
    return rp;
}

int pv_links_copy(pv_links *dst, const pv_links *src) {
    for (size_t i = 0; i < src->nhref; ++i)
        if (pv_links_href(dst, src->href[i], strlen(src->href[i])) < 0) return -1;
    for (size_t i = 0; i < src->n; ++i)
        if (pv_links_add(dst, src->entry[i].node, src->entry[i].href) != 0) return -1;
    for (size_t i = 0; i < src->nblank; ++i)
        if (pv_links_blank_add(dst, src->blank[i]) != 0) return -1;
    for (size_t i = 0; i < src->npolicy; ++i)
        if (pv_links_policy_add(dst, src->policy[i]) != 0) return -1;
    return 0;
}

/* The absolute form of ref in out, or NULL when it stays as written. */
static const char *rebased(const char *ref, const char *base, pv_resolve_fn f, void *ctx, char *out, size_t cap) {
    return ref != NULL && ref[0] != '\0' && f(ctx, base, ref, out, cap) == 0 ? out : NULL;
}

static void rebase_dup(char **s, const char *base, pv_resolve_fn f, void *ctx) {
    char abs[FC_LINK_HREF_MAX + 1];
    const char *a = rebased(*s, base, f, ctx, abs, sizeof abs);
    char *d = a != NULL ? strdup(a) : NULL;
    if (d == NULL) return;
    free(*s);
    *s = d;
}

void pv_rebase(pv_view *v, const char *base, pv_resolve_fn resolve, void *ctx) {
    if (v == NULL || base == NULL || resolve == NULL) return;
    for (size_t i = 0; i < v->count; ++i) {
        pv_run *r = &v->runs[i];
        rebase_dup(&r->href, base, resolve, ctx);
        rebase_dup(&r->src, base, resolve, ctx);
        rebase_dup(&r->poster_src, base, resolve, ctx);
    }
    for (size_t i = 0; i < v->links.nhref; ++i) rebase_dup(&v->links.href[i], base, resolve, ctx);
    for (size_t i = 0; i < v->nbox; ++i) {
        char *u[3] = { v->boxes[i].bg_image_url, v->boxes[i].bg_image_url2, v->boxes[i].mask_url };
        char abs[PV_BG_URL_MAX];
        for (size_t k = 0; k < 3; ++k) {
            const char *a = rebased(u[k], base, resolve, ctx, abs, sizeof abs);
            if (a != NULL) memcpy(u[k], a, strlen(a) + 1);
        }
    }
}
