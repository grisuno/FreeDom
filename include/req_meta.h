/* req_meta -- the request headers that say what a request is for and who asks (spec/req_meta.md).
 * Pure: no I/O; only rqm_ask_own allocates. */
#ifndef FREEDOM_REQ_META_H
#define FREEDOM_REQ_META_H
#ifdef __cplusplus
#error "Freedom is C-only"
#endif
#include <stddef.h>

typedef enum {
    RQM_DOCUMENT = 0, RQM_IFRAME, RQM_STYLE, RQM_SCRIPT, RQM_MODULE, RQM_IMAGE, RQM_FONT,
    RQM_MEDIA, RQM_WORKER, RQM_FETCH, RQM_XHR, RQM_BEACON, RQM_WEBSOCKET, RQM_DEST_COUNT
} rqm_dest;

typedef enum { RQM_SITE_NONE = 0, RQM_SITE_ORIGIN, RQM_SITE_SITE, RQM_SITE_CROSS } rqm_site;

#define RQM_REFERER_MAX 4096u
#define RQM_ORIGIN_MAX  300u

/* Header values for a destination; never NULL except rqm_priority (NULL = header not sent). An
 * out-of-range destination answers as RQM_FETCH. */
const char *rqm_accept(rqm_dest d);
const char *rqm_dest_token(rqm_dest d);
const char *rqm_mode(rqm_dest d);
const char *rqm_priority(rqm_dest d);
int         rqm_is_navigation(rqm_dest d);

/* Relation of target to initiator (NULL or "" = the user: none). Doubt is cross-site. */
rqm_site    rqm_site_of(const char *initiator, const char *target);
const char *rqm_site_token(rqm_site s);

/* "scheme://host[:port]" of url, lower case, default port dropped; wss reads as https. Returns 0,
 * or -1 when url has no such origin (nothing usable is written). */
int rqm_origin_of(const char *url, char *out, size_t cap);

/* Referer for a request: 1 = written, 0 = none is sent. share: the initiator may tell another
 * origin where it is (a trusted page). */
int rqm_referer(const char *initiator, const char *target, int share, char *out, size_t cap);

/* Referrer Policy (W3C Referrer Policy 3). UNSET = the document named none: DEFAULT applies. */
typedef enum {
    RQM_RP_UNSET = 0, RQM_RP_NO_REFERRER, RQM_RP_NO_REFERRER_WHEN_DOWNGRADE, RQM_RP_SAME_ORIGIN,
    RQM_RP_ORIGIN, RQM_RP_STRICT_ORIGIN, RQM_RP_ORIGIN_WHEN_CROSS_ORIGIN,
    RQM_RP_STRICT_ORIGIN_WHEN_CROSS_ORIGIN, RQM_RP_UNSAFE_URL, RQM_RP_COUNT
} rqm_rpolicy;
#define RQM_RP_DEFAULT RQM_RP_STRICT_ORIGIN_WHEN_CROSS_ORIGIN
#define RQM_RP_SCAN_MAX 65536u   /* bytes of a document searched for <meta name=referrer> */

/* rqm_referer under the initiator's policy (8.3), capped by the doctrine: across origins only when
 * share, never from an overlay, never https -> http. rqm_referer == policy DEFAULT. */
int rqm_referer_policy(const char *initiator, const char *target, int share, rqm_rpolicy p,
                       char *out, size_t cap);
/* A Referrer-Policy header value: the last token this browser knows (8.1), else UNSET. */
rqm_rpolicy rqm_rp_parse(const char *s, size_t n);
/* A <meta name=referrer> content: one token, legacy keywords included (HTML 4.2.5.3). */
rqm_rpolicy rqm_rp_meta(const char *s, size_t n);
/* The last valid <meta name=referrer> of a document's first RQM_RP_SCAN_MAX bytes, else UNSET. */
rqm_rpolicy rqm_rp_from_html(const char *html, size_t n);
/* The Referrer-Policy headers of a response ("name: value\n" lines; NULL = none), as one list. */
rqm_rpolicy rqm_rp_from_headers(const char *lines);
/* The Referer after a redirect (Fetch 4.1, 4.4). asked was requested for initiator under *rpolicy and answered
 * with those header lines (NULL: a remembered redirect). The next hop goes in the name of what was said to
 * this one, whole or cut: 1, and it is in said. 0: nothing was, and nothing will be. *rpolicy is then the
 * answer's own policy if it has one. So no hop tells more than the one before. */
int rqm_after_redirect(const char *initiator, const char *asked, int share, const char *headers, int *rpolicy,
                       char said[RQM_REFERER_MAX]);
/* What rules a document that arrived with that header policy: its own <meta> has the last word. */
rqm_rpolicy rqm_rp_document(rqm_rpolicy header, const char *html, size_t n);

/* Origin header for a request: 1 = written ("null" when it must be sent but may not be told),
 * 0 = none is sent. */
int rqm_origin(const char *initiator, const char *target, rqm_dest d, const char *method,
               int share, char *out, size_t cap);

/* The worker's header block may start with one line ":token" naming the destination. Stores it
 * (RQM_FETCH when absent, unknown or not the worker's to claim) and returns the rest of the block;
 * NULL in, NULL out. */
const char *rqm_take_dest(const char *block, rqm_dest *d);
/* That line for a destination (":image\n"). */
const char *rqm_dest_line(rqm_dest d);

/* Who asks and what for, published by whoever calls a page fetcher and read by the fetcher on the
 * same thread (the fetcher signature is shared by every caller). initiator NULL = the page the
 * fetcher was made for, whose policies then rule. The default is { .dest = RQM_FETCH }. */
#define RQM_NONCE_MAX 128u
typedef struct {
    rqm_dest    dest;
    const char *initiator;
    int         rpolicy;                /* rqm_rpolicy of initiator */
    int         own_rp;                 /* the element's own referrerpolicy (rqm_rpolicy), UNSET = initiator's */
    const char *csp;                    /* its policies (csp_match.h), NULL = none */
    const char *csp_self;               /* the page whose policies they are, NULL = initiator: a frame that
                                         * navigates itself is still held by its embedder's frame-src */
    int         opaque;                 /* initiator is sandboxed out of its origin: it asks as nobody */
    int         apart;                  /* a stranger stands between initiator and the address bar */
    int         inserted;               /* a script put the element there, not the parser */
    char        nonce[RQM_NONCE_MAX];   /* the element's, "" = none */
} rqm_ask;
/* rqm_take_dest, and what the line says of the element (spec/csp.md): ":script+~4=NONCE\n". */
const char *rqm_take_ask(const char *block, rqm_ask *a);
/* That line. A nonce that is not visible ASCII or does not fit is left out. Returns out. */
const char *rqm_ask_line(rqm_dest d, const char *nonce, int inserted, int own_rp, char out[RQM_NONCE_MAX + 16]);
/* The policy the request goes under: the element's, else document's. */
int  rqm_ask_rpolicy(const rqm_ask *a, int document);
/* A referrerpolicy attribute: one whole keyword, any case, else UNSET. */
rqm_rpolicy rqm_rp_attr(const char *s, size_t n);
/* A copy that outlives the asker (initiator and csp owned by it). 0, or -1: no memory, nothing owned. */
int  rqm_ask_own(rqm_ask *out, const rqm_ask *a);
void rqm_ask_free(rqm_ask *a);
/* Returns the previous value, to restore. */
rqm_ask rqm_set_ask(rqm_ask a);
rqm_ask rqm_get_ask(void);

#endif
