/*
 * page_load (pgl_) -- one page load, run on any thread, and its web fonts.
 * Contract: spec/page_load.md. No window state, no globals.
 */
#ifndef FREEDOM_PAGE_LOAD_H
#define FREEDOM_PAGE_LOAD_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

#include <stddef.h>

#include "tab.h"

/* The stylesheets a load was served: text plus the absolute URL it came from ("" = no base). */
typedef struct pgl_css {
    char  **url;
    char  **text;
    size_t *len;
    size_t  n, bytes;
    unsigned weights;   /* wf_weights_used of every sheet, kept or not */
} pgl_css;

void pgl_css_free(pgl_css *c);

typedef struct pgl_load {
    /* In. t is configured (grants, identity, cookies, viewport) by the caller; strings are
     * borrowed for the duration of pgl_run. */
    tab         *t;
    const char  *html;
    size_t       html_len;
    const char  *url;                    /* top-level URL, or NULL */
    int          run_js, reader, dark;
    int          css_grant, js_grant;    /* what the lookahead prefetch may request */
    int          keep_css;               /* retain served sheets for the @font-face pass */
    tab_fetch_fn fetch;                  /* policy-gated; outlives the tab */
    void        *fetch_ctx;
    int        (*cancelled)(void *ctx);  /* may be NULL */
    void        *cancel_ctx;
    tab_preview_fn preview;              /* the page before its scripts, on this thread; may be NULL */
    void        *preview_ctx;
    /* Out. */
    tab_status   status;
    tab_page     page;                   /* tab_page_free when status == TAB_OK */
    pgl_css      css;                    /* pgl_css_free */
} pgl_load;

void pgl_run(pgl_load *l);

/* The @font-face pass of one document in two halves (swap): run downloads, apply registers. */
typedef struct pgl_fonts pgl_fonts;

/* Takes *css (emptied) and copies html and url. free_ctx releases fetch_ctx. NULL on OOM or when
 * there is nothing to scan (css and fetch_ctx are then released too). */
pgl_fonts *pgl_fonts_new(pgl_css *css, const char *html, size_t html_len, const char *url,
                         tab_fetch_fn fetch, void *fetch_ctx, void (*free_ctx)(void *));
/* prev (may be NULL) plus css, @font-face text a script brought into the document at url: everything
 * already downloaded is copied, so only the new faces travel. NULL, with fetch_ctx released, when css
 * asks for nothing new (or on OOM). prev is untouched. */
pgl_fonts *pgl_fonts_more(const pgl_fonts *prev, const char *css, size_t len, const char *url,
                          tab_fetch_fn fetch, void *fetch_ctx, void (*free_ctx)(void *));
void pgl_fonts_run(pgl_fonts *f);        /* any thread: network */
int  pgl_fonts_apply(pgl_fonts *f);      /* window thread: never network; faces registered */
const char *pgl_fonts_url(const pgl_fonts *f);   /* the document they belong to; NULL = none */
void pgl_fonts_free(pgl_fonts *f);

#endif /* FREEDOM_PAGE_LOAD_H */
