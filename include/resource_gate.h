#ifndef FREEDOM_RESOURCE_GATE_H
#define FREEDOM_RESOURCE_GATE_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/* resource_gate (rsg_) -- X-Content-Type-Options and the Cross-Origin-*-Policy headers (spec/resource_gate.md). Pure. */

#include "req_meta.h"

/* 1 when the answer from url (after redirects) may be used for dest by the document initiator (NULL = the user).
 * ctype and headers ("Name: value" lines) may be NULL. */
int rsg_admits(rqm_dest dest, const char *initiator, const char *url, const char *ctype, const char *headers);

typedef enum {
    RSG_COOP_NONE = 0, RSG_COOP_SAME_ORIGIN, RSG_COOP_ALLOW_POPUPS, RSG_COOP_NOOPENER
} rsg_coop_policy;

/* Cross-Origin-Opener-Policy of a document's response. */
rsg_coop_policy rsg_coop(const char *headers);

/* 1 when a window stays linked to its opener and its popups as its document changes from prev to next (origins as
 * rqm_origin_of writes them, "" = opaque). fresh: prev is the blank document a script just opened the window with. */
int rsg_coop_keeps(rsg_coop_policy prev, const char *prev_origin, int fresh, rsg_coop_policy next, const char *next_origin);

/* The first redirect on the way to a document that carried a policy; via NONE = none did. */
typedef struct { rsg_coop_policy via; char origin[RQM_ORIGIN_MAX]; } rsg_coop_hops;

/* Notes a redirect answered by the url from. headers may be NULL. */
void rsg_coop_hop(rsg_coop_hops *h, const char *from, const char *headers);

/* rsg_coop_keeps through the redirects of h: each document in turn must keep the link. */
int rsg_coop_keeps_via(rsg_coop_policy prev, const char *prev_origin, int fresh, const rsg_coop_hops *h,
                       rsg_coop_policy next, const char *next_origin);

#endif /* FREEDOM_RESOURCE_GATE_H */
