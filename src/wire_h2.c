/* Firefox 153's HTTP/2 shape under libcurl (spec/wire_identity.md section 2.2).
 *
 * libcurl offers no option for SETTINGS, the connection window or the header order, so the
 * executable defines the three nghttp2 entry points libcurl imports (default visibility: the
 * dynamic linker binds libcurl's references to the executable first) and forwards to the real
 * ones found with dlsym(RTLD_NEXT). Only what curl is about to SEND is touched; nghttp2 keeps its
 * flow-control accounting from what was really sent. */
#define _GNU_SOURCE
#include "wire_identity.h"

#include <dlfcn.h>
#include <nghttp2/nghttp2.h>
#include <stdlib.h>

#define WH2_EXPORT __attribute__((visibility("default")))

_Static_assert(sizeof(wid_h2_setting) == sizeof(nghttp2_settings_entry), "settings layout");
_Static_assert(sizeof(wid_h2_hdr) == sizeof(nghttp2_nv), "nv layout");
_Static_assert(offsetof(wid_h2_hdr, value) == offsetof(nghttp2_nv, value), "nv value");
_Static_assert(offsetof(wid_h2_hdr, namelen) == offsetof(nghttp2_nv, namelen), "nv namelen");
_Static_assert(offsetof(wid_h2_hdr, valuelen) == offsetof(nghttp2_nv, valuelen), "nv valuelen");
_Static_assert(offsetof(wid_h2_hdr, flags) == offsetof(nghttp2_nv, flags), "nv flags");

typedef int (*settings_fn)(nghttp2_session *, uint8_t, const nghttp2_settings_entry *, size_t);
typedef int (*window_fn)(nghttp2_session *, uint8_t, int32_t, int32_t);
typedef int32_t (*request_fn)(nghttp2_session *, const nghttp2_priority_spec *, const nghttp2_nv *,
                              size_t, const nghttp2_data_provider *, void *);

/* dlsym on every call: no cached global, and the cost is nothing next to a request. */
static void *real_of(const char *name) { return dlsym(RTLD_NEXT, name); }

WH2_EXPORT int nghttp2_submit_settings(nghttp2_session *session, uint8_t flags,
                                       const nghttp2_settings_entry *iv, size_t niv) {
    (void)iv; (void)niv;
    settings_fn real = (settings_fn)real_of("nghttp2_submit_settings");
    if (real == NULL) return NGHTTP2_ERR_INVALID_STATE;
    wid_h2_setting s[WID_H2_SETTINGS];
    size_t n = wid_h2_settings(s, WID_H2_SETTINGS);
    return real(session, flags, (const nghttp2_settings_entry *)s, n);
}

WH2_EXPORT int nghttp2_session_set_local_window_size(nghttp2_session *session, uint8_t flags,
                                                     int32_t stream_id, int32_t window_size) {
    window_fn real = (window_fn)real_of("nghttp2_session_set_local_window_size");
    if (real == NULL) return NGHTTP2_ERR_INVALID_STATE;
    if (stream_id == 0) window_size = WID_H2_CONN_WINDOW;
    return real(session, flags, stream_id, window_size);
}

WH2_EXPORT int32_t nghttp2_submit_request(nghttp2_session *session,
                                          const nghttp2_priority_spec *pri_spec,
                                          const nghttp2_nv *nva, size_t nvlen,
                                          const nghttp2_data_provider *data_prd,
                                          void *stream_user_data) {
    request_fn real = (request_fn)real_of("nghttp2_submit_request");
    if (real == NULL) return NGHTTP2_ERR_INVALID_STATE;
    if (nvlen > WID_H2_MAX_HDRS) return NGHTTP2_ERR_NOMEM;
    wid_h2_hdr *out = calloc(nvlen + 1, sizeof *out);
    if (out == NULL) return NGHTTP2_ERR_NOMEM;
    size_t n = wid_h2_order((const wid_h2_hdr *)nva, nvlen, out, nvlen + 1);
    int32_t rc = (n == 0) ? NGHTTP2_ERR_NOMEM
               : real(session, pri_spec, (const nghttp2_nv *)out, n, data_prd, stream_user_data);
    free(out);   /* nghttp2 copied the header block */
    return rc;
}
