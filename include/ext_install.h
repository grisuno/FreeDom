#ifndef FREEDOM_EXT_INSTALL_H
#define FREEDOM_EXT_INSTALL_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * ext_install -- decide whether a network response is a WebExtension package the user can
 * be offered, validate it whole in memory and describe it (spec/ext_install.md). Pure: no
 * network, no file system, no global state. The bytes are hostile.
 */

#include <stddef.h>
#include <stdint.h>

#define XI_STEM_MAX   100u
#define XI_ID_MAX     128u
#define XI_NAME_MAX   128u
#define XI_VER_MAX    64u
#define XI_FILE_MAX   (XI_STEM_MAX + 8u)
#define XI_PERMS_MAX  4096u

typedef enum xi_status {
    XI_OK = 0,
    XI_ERR_NULL,
    XI_ERR_SIZE,
    XI_ERR_PACKAGE,
    XI_ERR_MANIFEST,
    XI_ERR_NAME
} xi_status;

typedef struct xi_info {
    char id[XI_ID_MAX];          /* gecko id, or the sanitized name */
    char name[XI_NAME_MAX];      /* display name, __MSG_x__ resolved, no hidden characters (u8_is_hidden) */
    char version[XI_VER_MAX];
    char file[XI_FILE_MAX];      /* <stem>.xpi or <stem>.crx, stem in [A-Za-z0-9._@-] */
    char perms[XI_PERMS_MAX];    /* "storage, tabs, <all_urls>", the content scripts' sites included; whole entries only */
    size_t perms_more;           /* entries perms has no room for */
    int  holds_requests;         /* it asks to decide on requests while they wait (webRequestBlocking) */
    int  manifest_version;
} xi_info;

/* 1 when the response is a package to offer: a package Content-Type, or a URL path ending in
 * .xpi/.crx (query and fragment ignored). NULL-safe. */
int xi_offer(const char *url, const char *content_type);

/* Validates data[0..len) as a .xpi/.crx/.zip package and fills *out. On error *out is zeroed. */
xi_status xi_check(const uint8_t *data, size_t len, xi_info *out);

/* id as the stem of the file its package is kept in (the id of the installed extension): 1, or 0 when
 * nothing usable is left. out holds at least XI_STEM_MAX + 1 bytes. */
int xi_stem(const char *id, char *out, size_t cap);

/* A fixed English sentence for st (never NULL). */
const char *xi_status_text(xi_status st);

#endif
