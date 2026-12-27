#ifndef FREEDOM_CSP_MATCH_H
#define FREEDOM_CSP_MATCH_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * csp_match (cspm_) -- what a document's Content-Security-Policy lets it load and run (spec/csp.md).
 * Pure. A list is one or more serialized policies separated by commas; every one must admit. NULL or an empty
 * list admits everything: the document set no policy. What cannot be parsed matches nothing.
 */

#include <stddef.h>

typedef enum cspm_kind {
    CSPM_SCRIPT = 0, CSPM_STYLE, CSPM_IMG, CSPM_FONT, CSPM_CONNECT, CSPM_MEDIA, CSPM_FRAME, CSPM_WORKER, CSPM_OBJECT,
    CSPM_MANIFEST, CSPM_FORM, CSPM_BASE, CSPM_KIND_COUNT
} cspm_kind;

#define CSPM_LIST_MAX 65536u      /* bytes of policy kept; a longer one is refused whole: nothing is admitted */

/* The element that asks. nonce: its nonce, "" or NULL when none. inserted: a script put it there, the parser did not
 * (what 'strict-dynamic' trusts). */
typedef struct cspm_asker { const char *nonce; int inserted; } cspm_asker;

/* A request for url by the page at self. redirected: a path in a source no longer counts (CSP 3 7.6). */
int cspm_url_ok(const char *list, cspm_kind k, const char *url, const char *self, const cspm_asker *who, int redirected);

/* An inline <script> or <style> (kind CSPM_SCRIPT or CSPM_STYLE) whose text is s[0..n). */
int cspm_inline_ok(const char *list, cspm_kind k, const char *s, size_t n, const cspm_asker *who);

/* The style="..." of an element, s[0..n). */
int cspm_style_attr_ok(const char *list, const char *s, size_t n);

/* eval, new Function, a timer given a string. / WebAssembly compilation. */
int cspm_eval_ok(const char *list);
int cspm_wasm_ok(const char *list);

/* frame-ancestors: whether a policy of list declares it, and whether every one that does admits a document whose
 * origin is ancestor ("null" = opaque: only a list that declares none) above the document at self. */
int cspm_has_ancestors(const char *list);
int cspm_ancestor_ok(const char *list, const char *ancestor, const char *self);

/* The directive that refuses k in list, for a message: "script-src", ... */
const char *cspm_directive(cspm_kind k);

/* The policies of response header lines ("name: value\n") as one list, owned by the caller. NULL: none, or no
 * memory (*bad = 1). A set longer than CSPM_LIST_MAX becomes one that shuts everything. */
char *cspm_from_headers(const char *lines, int *bad);

#endif /* FREEDOM_CSP_MATCH_H */
