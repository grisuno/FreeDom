#ifndef FREEDOM_ADDON_API_H
#define FREEDOM_ADDON_API_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * addon_api (aap_) -- what addons.mozilla.org may ask of the browser through
 * navigator.mozAddonManager: who may ask, and one request parsed and bounded. Pure; the window
 * acts, and nothing is installed without the user's click. Contract: spec/ext_prompt.md.
 */

#include <stddef.h>

#define AAP_ORIGIN    "https://addons.mozilla.org"
#define AAP_ID_MAX    256u
#define AAP_URL_MAX   2048u
#define AAP_HASH_HEX  64u

typedef enum aap_verb { AAP_NONE = 0, AAP_GET, AAP_INSTALL, AAP_ENABLE, AAP_UNINSTALL } aap_verb;

typedef struct aap_req {
    aap_verb verb;
    char     id[AAP_ID_MAX];               /* GET, ENABLE, UNINSTALL */
    int      on;                           /* ENABLE */
    char     url[AAP_URL_MAX];             /* INSTALL: under AAP_ORIGIN */
    char     sha256[AAP_HASH_HEX + 1];     /* INSTALL: lower-case hex, or "" when none was given */
} aap_req;

/* 1 when a top-level document at url may use the API. */
int aap_origin_ok(const char *url);

/* One request. 0 on success; -1 (*out zeroed) for anything that is not exactly one. */
int aap_parse(const char *data, size_t len, aap_req *out);

#endif /* FREEDOM_ADDON_API_H */
