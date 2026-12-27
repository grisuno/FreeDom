#ifndef FREEDOM_CSP_REQUEST_H
#define FREEDOM_CSP_REQUEST_H
#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif
/* csp_request (cspr_) -- whether the policies of the document that asks admit a request (spec/csp.md).
 * Pure. */
#include "csp_match.h"
#include "req_meta.h"

/* The directive that rules a destination, or -1: none does (a document of the tab itself). */
int cspr_kind(rqm_dest d);

/* a->csp admits url. redirected: url is where a redirect leads. 1 when the asker has no policy. */
int cspr_admits(const rqm_ask *a, const char *url, int redirected);

#endif
