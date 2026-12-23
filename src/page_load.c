/*
 * page_load -- see include/page_load.h and spec/page_load.md.
 */
#define _GNU_SOURCE

#include "page_load.h"

#include "link_nav.h"
#include "prefetch.h"
#include "url.h"
#include "webfont.h"
#include "webfont_load.h"

#include <stdlib.h>
#include <string.h>

/* @font-face stash bounds (spec/webfont.md b3b, anti-DoS). Beyond them the pass runs on what fit. */
#define PGL_CSS_MAX_SHEETS 16u
#define PGL_CSS_MAX_BYTES  ((size_t)(2u * 1024u * 1024u))
#define PGL_FONTS_MAX      64u

static char *dup_n(const char *s, size_t n) {
    if (n == (size_t)-1) return NULL;
    char *c = (char *)malloc(n + 1);
    if (c == NULL) return NULL;
    if (n != 0) memcpy(c, s, n);
    c[n] = '\0';
    return c;
}

void pgl_css_free(pgl_css *c) {
    if (c == NULL) return;
    for (size_t i = 0; i < c->n; ++i) { free(c->url[i]); free(c->text[i]); }
    free(c->url);
    free(c->text);
    free(c->len);
    memset(c, 0, sizeof *c);
}

/* tab_css_sink_fn: retains a served sheet with the absolute URL its fonts resolve against. */
static void css_sink(void *ctx, const char *url, const char *body, size_t len, const char *ctype) {
    pgl_load *l = (pgl_load *)ctx;
    (void)ctype;
    if (url == NULL || body == NULL || len == 0 || l->url == NULL) return;
    if (!wf_declares_face(body, len)) return;
    if (l->css.n >= PGL_CSS_MAX_SHEETS || len > PGL_CSS_MAX_BYTES - l->css.bytes) return;
    ln_result ln;
    const char *abs = "";
    char own[URL_MAX_LEN];
    if (url_is_extension(l->url)) {   /* an extension's page: a sheet of its own package */
        if (url_resolve_extension(l->url, url, own, sizeof own) != URL_OK) return;
        abs = own;
    } else if (strncmp(url, "data:", 5) != 0) {
        if (ln_resolve(l->url, url, &ln) != LN_OK || ln.action != LN_NAVIGATE
            || ln.kind != LN_TARGET_HTTPS) return;
        abs = ln.target;
    }
    pgl_css *c = &l->css;
    if (c->url == NULL) {
        c->url = (char **)calloc(PGL_CSS_MAX_SHEETS, sizeof *c->url);
        c->text = (char **)calloc(PGL_CSS_MAX_SHEETS, sizeof *c->text);
        c->len = (size_t *)calloc(PGL_CSS_MAX_SHEETS, sizeof *c->len);
    }
    char *u = dup_n(abs, strlen(abs)), *b = dup_n(body, len);
    if (c->url == NULL || c->text == NULL || c->len == NULL || u == NULL || b == NULL) {
        free(u);
        free(b);
        return;
    }
    c->url[c->n] = u;
    c->text[c->n] = b;
    c->len[c->n++] = len;
    c->bytes += len;
}

void pgl_run(pgl_load *l) {
    memset(&l->page, 0, sizeof l->page);
    memset(&l->css, 0, sizeof l->css);
    /* Lookahead prefetch: the external sheets/scripts the worker will ask for, downloaded in
     * parallel through the SAME gated fetcher while it parses. */
    pf_pool pool;
    pf_gated_fetch gated = { l->fetch, l->fetch_ctx, NULL };
    if (pf_pool_start_page(&pool, l->html, l->html_len, l->url, l->css_grant, l->js_grant,
                           l->fetch, l->fetch_ctx) == 0)
        gated.pool = &pool;
    tab_set_fetcher(l->t, pf_pooled_fetch, &gated);
    if (l->keep_css) tab_set_css_sink(l->t, css_sink, l);
    tab_set_cancel(l->t, l->cancelled, l->cancel_ctx);
    tab_set_preview(l->t, l->preview, l->preview_ctx);
    l->status = tab_load_full(l->t, l->html, l->html_len, l->url, l->run_js, l->reader, l->dark,
                              &l->page);
    /* The tab outlives this frame: nothing of it stays installed. */
    tab_set_cancel(l->t, NULL, NULL);
    tab_set_preview(l->t, NULL, NULL);
    tab_set_css_sink(l->t, NULL, NULL);
    tab_set_fetcher(l->t, l->fetch, l->fetch_ctx);
    if (gated.pool != NULL) pf_pool_finish(&pool);
}

/* --- fonts --- */

struct pgl_fonts {
    pgl_css      css;
    wf_sheet     sheets[PGL_CSS_MAX_SHEETS];
    char        *html, *url;
    size_t       html_len;
    tab_fetch_fn fetch;
    void        *fetch_ctx;
    void       (*free_ctx)(void *);
    struct { char *url, *body, *ctype; size_t len; int status; } got[PGL_FONTS_MAX];
    size_t       n;
};

pgl_fonts *pgl_fonts_new(pgl_css *css, const char *html, size_t html_len, const char *url,
                         tab_fetch_fn fetch, void *fetch_ctx, void (*free_ctx)(void *)) {
    pgl_fonts *f = (fetch != NULL) ? (pgl_fonts *)calloc(1, sizeof *f) : NULL;
    if (f == NULL) {
        pgl_css_free(css);
        if (free_ctx != NULL) free_ctx(fetch_ctx);
        return NULL;
    }
    if (css != NULL) { f->css = *css; memset(css, 0, sizeof *css); }
    f->fetch = fetch;
    f->fetch_ctx = fetch_ctx;
    f->free_ctx = free_ctx;
    f->html = dup_n(html != NULL ? html : "", html != NULL ? html_len : 0);
    f->url = (url != NULL) ? dup_n(url, strlen(url)) : NULL;
    if (f->html == NULL || (url != NULL && f->url == NULL)) { pgl_fonts_free(f); return NULL; }
    f->html_len = (html != NULL) ? html_len : 0;
    for (size_t i = 0; i < f->css.n; ++i)
        f->sheets[i] = (wf_sheet){ .text = f->css.text[i], .len = f->css.len[i], .url = f->css.url[i] };
    return f;
}

/* wf_fetch_fn of the download half: fetches and remembers. */
static int fetch_keep(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype) {
    pgl_fonts *f = (pgl_fonts *)ctx;
    if (f->n >= PGL_FONTS_MAX) return -1;
    int rc = f->fetch(f->fetch_ctx, "GET", url, NULL, 0, st, body, len, ctype);
    if (rc != 0 || *body == NULL) return -1;
    f->got[f->n].url = dup_n(url, strlen(url));
    f->got[f->n].body = dup_n(*body, *len);
    f->got[f->n].ctype = (*ctype != NULL) ? dup_n(*ctype, strlen(*ctype)) : NULL;
    f->got[f->n].len = *len;
    f->got[f->n++].status = *st;
    return 0;
}

/* wf_fetch_fn of the registering half: only what was downloaded; a miss skips the face. */
static int fetch_kept(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype) {
    const pgl_fonts *f = (const pgl_fonts *)ctx;
    for (size_t i = 0; i < f->n; ++i) {
        if (f->got[i].url == NULL || f->got[i].body == NULL || strcmp(f->got[i].url, url) != 0) continue;
        *body = dup_n(f->got[i].body, f->got[i].len);
        *ctype = (f->got[i].ctype != NULL) ? dup_n(f->got[i].ctype, strlen(f->got[i].ctype)) : NULL;
        *len = f->got[i].len;
        *st = f->got[i].status;
        return (*body != NULL) ? 0 : -1;
    }
    return -1;
}

void pgl_fonts_run(pgl_fonts *f) {
    if (f != NULL)
        (void)wf_prefetch_document(fetch_keep, f, f->url, f->sheets, f->css.n, f->html, f->html_len);
}

int pgl_fonts_apply(pgl_fonts *f) {
    if (f == NULL) return 0;
    return wf_load_document(fetch_kept, f, f->url, f->sheets, f->css.n, f->html, f->html_len);
}

const char *pgl_fonts_url(const pgl_fonts *f) { return (f != NULL) ? f->url : NULL; }

void pgl_fonts_free(pgl_fonts *f) {
    if (f == NULL) return;
    for (size_t i = 0; i < f->n; ++i) { free(f->got[i].url); free(f->got[i].body); free(f->got[i].ctype); }
    pgl_css_free(&f->css);
    free(f->html);
    free(f->url);
    if (f->free_ctx != NULL) f->free_ctx(f->fetch_ctx);
    free(f);
}
