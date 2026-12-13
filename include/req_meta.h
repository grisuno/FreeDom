/* req_meta -- the request headers that say what a request is for and who asks (spec/req_meta.md).
 * Pure: no I/O, no allocation. */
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
 * fetcher was made for. The default is { RQM_FETCH, NULL }. Returns the previous value, to restore. */
typedef struct { rqm_dest dest; const char *initiator; } rqm_ask;
rqm_ask rqm_set_ask(rqm_ask a);
rqm_ask rqm_get_ask(void);

#endif
