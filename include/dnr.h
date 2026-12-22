#ifndef FREEDOM_DNR_H
#define FREEDOM_DNR_H

#include <stddef.h>

#include "dnr_redirect.h"

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * dnr -- the static rules of a WebExtension's declarativeNetRequest (spec/dnr.md), with
 * Chrome's matching semantics. Pure: no I/O. The trusted parent asks dnr_decide for each
 * request it is about to make; the worker never sees the rules.
 */

#define DNR_MAX_RULES          330000u
#define DNR_MAX_FILTER         2048u
#define DNR_MAX_DOMAIN_ENTRIES 4194304u
#define DNR_MAX_EXT_PATH       255u

typedef enum {
    DNR_T_MAIN_FRAME = 0, DNR_T_SUB_FRAME, DNR_T_STYLESHEET, DNR_T_SCRIPT, DNR_T_IMAGE,
    DNR_T_FONT, DNR_T_OBJECT, DNR_T_XHR, DNR_T_PING, DNR_T_CSP_REPORT, DNR_T_MEDIA,
    DNR_T_WEBSOCKET, DNR_T_WEBTRANSPORT, DNR_T_WEBBUNDLE, DNR_T_OTHER, DNR_T_COUNT
} dnr_type;

/* DNR_REDIRECT: serve a file of the package. DNR_REDIRECT_URL: the request goes to another address. */
typedef enum { DNR_PASS = 0, DNR_BLOCK, DNR_REDIRECT, DNR_REDIRECT_URL } dnr_verdict;

typedef struct dnr_engine dnr_engine;

/* Whether extension ext may touch this request (its host permissions). */
typedef int (*dnr_ext_ok)(void *ctx, int ext);

typedef struct dnr_request {
    const char *url;         /* absolute URL of the request */
    const char *initiator;   /* URL of the document asking (page or frame); NULL = none */
    dnr_type    type;
    const char *method;      /* "GET", "POST", ...; NULL = "GET" */
    char       *to;          /* DNR_REDIRECT_URL writes the new address here (to_cap bytes, NUL included); */
    size_t      to_cap;      /* without room such a rule does not redirect */
    dnr_ext_ok  may_send;    /* asked before an extension sends the request elsewhere; NULL = every one may */
    void       *may_ctx;
} dnr_request;

typedef struct dnr_result {
    dnr_verdict verdict;
    int         ext;                            /* extension index of the deciding rule set, or -1 */
    int         rule_id;
    char        path[DNR_MAX_EXT_PATH + 1];     /* DNR_REDIRECT: the extension file to serve */
} dnr_result;

dnr_engine *dnr_new(void);

/* Adds one rule-resource file (a JSON array of rules) of extension ext (0-based, the load
 * order). Rules out of scope and
 * malformed ones are dropped; the rest are kept. Returns the number kept, or -1 when the
 * file is not a JSON array or a bound would be exceeded (nothing of it is kept then). */
long dnr_add_rules(dnr_engine *e, int ext, const char *json, size_t len);

/* Builds the indices; call once after the last dnr_add_rules. Idempotent. 0 or -1 (OOM). */
int dnr_finish(dnr_engine *e);

size_t dnr_rule_count(const dnr_engine *e);

/* The decision for req, combined across extensions (spec/dnr.md section 2). A NULL engine,
 * request or URL passes. */
dnr_result dnr_decide(const dnr_engine *e, const dnr_request *req);

/* What the matching modifyHeaders rules do to the request (response 0) or its response (1), as a
 * header_ops block in out. Returns its length, 0 when nothing changes. Does not say whether the
 * request passes: that is dnr_decide. ok NULL = every extension may. */
size_t dnr_header_ops(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok, void *ok_ctx,
                      char *out, size_t cap);
size_t dnr_header_ops_slow(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok, void *ok_ctx,
                           char *out, size_t cap);   /* brute force: the fuzz oracle */

/* The distinct redirect paths of extension ext, at most cap of them, into out (pointers into
 * the engine, valid until the next dnr_add_rules). Returns how many were written. */
size_t dnr_redirect_paths(const dnr_engine *e, int ext, const char **out, size_t cap);

/* Reference decision without indices (brute force over every rule): the fuzz oracle. */
dnr_result dnr_decide_slow(const dnr_engine *e, const dnr_request *req);

/* Chrome's urlFilter match of filter against url (exposed for tests and the fuzz oracle). */
int dnr_url_filter_match(const char *filter, int case_sensitive, const char *url);

/* Maps a resource type name ("script", "xmlhttprequest", ...) to dnr_type, or -1. */
int dnr_type_from_name(const char *name);

void dnr_free(dnr_engine *e);

#endif /* FREEDOM_DNR_H */
