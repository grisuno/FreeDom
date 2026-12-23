#ifndef FREEDOM_WEB_REQUEST_H
#define FREEDOM_WEB_REQUEST_H
/*
 * web_request (wr_) -- the parent's side of webRequest (spec/web_request.md): which extension
 * listens to which requests, the question sent to its background and what an answer means.
 * Pure: no I/O, no locks (the caller serialises access to one wr_state).
 */
#ifdef __cplusplus
#error "Freedom is C11 only"
#endif

#include <stddef.h>
#include <stdint.h>

#include "header_ops.h"

#define WR_MAX_EXTS      64u
#define WR_MAX_LISTENERS 64u    /* per extension */
#define WR_MAX_URLS      1024u  /* match patterns per listener */
#define WR_MAX_HEADERS   512u   /* headers of one answer */
#define WR_MAX_URL       65536u /* longest URL asked about (data: excluded: never a request) */
#define WR_MAX_FILTERS   256u   /* bodies awaited by filterResponseData, all extensions; the oldest gives way */
#define WR_MAX_REDIRECTS 20   /* as Chrome: a list removes one tracking parameter per hop */

typedef enum { WR_BEFORE_REQUEST = 0, WR_BEFORE_HEADERS, WR_SEND_HEADERS, WR_HEADERS_RECEIVED, WR_BEFORE_REDIRECT,
               WR_RESPONSE_STARTED,               WR_COMPLETED, WR_ERROR, WR_EVENTS } wr_event;

typedef enum { WR_PASS = 0, WR_CANCEL, WR_REDIRECT } wr_verdict;

typedef struct wr_state wr_state;

typedef struct wr_request {
    const char *url;
    const char *initiator;  /* the document asking; NULL or "": the user */
    const char *method;     /* NULL = GET */
    int         dest;       /* rqm_dest */
    long        tab;        /* tab id, -1 none */
    int         frame;      /* 0 the tab's document */
    int         status;     /* the HTTP status, from WR_HEADERS_RECEIVED on */
    double      now_ms;     /* wall clock, ms since the epoch */
    uint64_t    id;         /* requestId: the same for every event of one request */
    const char *redirect;   /* WR_BEFORE_REDIRECT: where it goes on to */
    const char *headers;    /* the event's header lines ("Name: value\n"), the request's or the response's; or NULL */
    char       *ops;        /* WR_BEFORE_HEADERS, WR_HEADERS_RECEIVED: takes the header_ops block of what the */
    size_t      ops_cap;    /* extensions change; NULL: they can only watch */
} wr_request;

wr_state *wr_new(void);
void wr_free(wr_state *s);

/* Declares extension ext from its manifest: webRequest, webRequestBlocking and the host
 * permissions. Drops what it had. 0, or -1 (bad index, bad JSON, OOM: nothing may listen). */
int wr_set_ext(wr_state *s, uint16_t ext, const char *manifest, size_t len);

/* 1 when ext may hold requests back (both permissions): its start-up is worth waiting for. */
int wr_may_block(const wr_state *s, uint16_t ext);

/* A message of ext's background. 1 when it was a listener's or a filter's ("l\t", "u\t", "F\t"), applied or refused;
 * 0 otherwise. */
int wr_message(wr_state *s, uint16_t ext, const char *data, size_t len);

/* The background is gone: so are its listeners. */
void wr_ext_gone(wr_state *s, uint16_t ext);

/* The message that asks ext about r, "w\t<ask>\t{...}", malloc'd; NULL when none of its
 * listeners wants it (or OOM). *blocking: an answer must be awaited; else ask is sent as 0. */
char *wr_question(const wr_state *s, uint16_t ext, wr_event ev, const wr_request *r, uint64_t ask,
                  int *blocking, size_t *len);

/* "W\t<ask>\t<json>": 1 with the id and the borrowed JSON; 0 when data is not an answer. */
int wr_answer_id(const char *data, size_t len, uint64_t *ask, const char **json, size_t *jlen);

/* What an answer means: cancel wins over redirectUrl; anything else passes. The redirect target
 * goes to url (cap bytes); one that does not fit cancels. */
wr_verdict wr_answer(const char *json, size_t len, char *url, size_t cap);

/* What an answer's header list ({"headers":[{"name","value"}]}) changes of lines, as a header_ops
 * block: a header it leaves out is removed, a new or different one set. What ho_allowed refuses, a
 * null value and an ill-formed one stay as they were. 0 (block "" when nothing changes), or -1 when
 * the change does not fit: the request must not go on as if the extension had agreed. */
int wr_answer_headers(const char *json, size_t len, ho_side side, const char *lines, char *block, size_t cap);

/* 1 when ext asked for the body of request r->id (filterResponseData, "F\t<id>\t0") and its host
 * permissions cover where it came from (r->url) and who asked. Forgets the request either way. */
int wr_filter_take(wr_state *s, uint16_t ext, const wr_request *r);

/* "G\t<n>\t<last><base64>": 1 with the id, whether it is the last piece and the borrowed base64. */
int wr_filter_piece(const char *data, size_t len, uint64_t *ask, int *last, const char **b64, size_t *blen);

/* The webRequest.ResourceType of a destination. */
const char *wr_type_name(int dest);

#endif
