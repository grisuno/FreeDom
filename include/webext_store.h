#ifndef FREEDOM_WEBEXT_STORE_H
#define FREEDOM_WEBEXT_STORE_H

#include <stddef.h>
#include <stdint.h>

#include "dnr.h"
#include "host_conf.h"

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * webext_store -- the trusted side of WebExtensions: loads the user's unpacked extensions
 * from <dir>/extensions/<name>/ once, and picks the per-load bundle (webext.h) for a URL.
 * Reads only regular files inside each extension directory (O_NOFOLLOW, no "..", bounded).
 * Read-only after load, so one store may serve several threads. See spec/webext.md.
 */

typedef struct wxs_store wxs_store;

/* Loads every extension under root (a directory whose subdirectories are extensions), in
 * name order. A broken extension is skipped (a line on stderr), never fatal. NULL only on
 * OOM or root == NULL; a missing root gives an empty store. */
wxs_store *wxs_load_root(const char *root);

/* An entry of the extensions directory with this suffix is installed but switched off
 * (about:preferences renames it): it is not loaded. */
#define WXS_DISABLED_EXT ".disabled"
int wxs_is_disabled(const char *name);

/* Loads <d>/extensions for every directory of dirs (first wins on a repeated id). */
wxs_store *wxs_load_dirs(const hcf_dirs *dirs);

size_t      wxs_count(const wxs_store *s);
const char *wxs_id(const wxs_store *s, size_t i);
const char *wxs_name(const wxs_store *s, size_t i);   /* __MSG_x__ resolved */

/* The bundle for a load of url (is_frame: an iframe document). NULL (*len 0) when no
 * extension applies. malloc'd. */
uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len);

/* 1 when some extension has CSS for a load of url (wc_input.ext_styles): the user's own styles open
 * the page's presentation, never its network (spec/webext.md section 6). */
int wxs_styles(const wxs_store *s, const char *url, int is_frame);

/* The network verdict of the extensions' declarativeNetRequest rules for a request the
 * parent is about to make (spec/dnr.md): dest is an rqm_dest, initiator the asking document
 * (NULL = the user), method NULL = GET. A NULL store passes. */
dnr_result wxs_net_decide(const wxs_store *s, const char *url, const char *initiator, int dest, const char *method);

/* The same for a caller that can send the request to another address: DNR_REDIRECT_URL writes it to `to`. */
dnr_result wxs_net_route(const wxs_store *s, const char *url, const char *initiator, int dest, const char *method,
                         char *to, size_t to_cap);

/* Who asks for a request whose headers the extensions may change (spec/dnr.md 2b). Borrowed; the
 * url and method come with each hop. */
typedef struct wxs_hdr_ask { const wxs_store *s; const char *initiator; int dest; } wxs_hdr_ask;

/* sf_config.hdr_cb: the header_ops block of a request about to leave. ctx is a wxs_hdr_ask. Any thread. */
size_t wxs_request_headers(void *ctx, const char *url, const char *method, const char *lines, char *out, size_t cap);

/* The response header lines as the extensions leave them: a new string, or NULL when they change nothing. */
char *wxs_response_headers(const wxs_hdr_ask *a, const char *url, const char *method, const char *lines);

/* The bytes of a DNR redirect target (r->ext, r->path), preloaded at startup: borrowed, NULL
 * when the extension does not ship that file. */
const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len);

/* The Content-Type a redirect target is served with, by its file extension. */
const char *wxs_mime_of(const char *path);

/* Replaces extension ext's network rules at run time (spec/dnr.md 1b): the declared rulesets
 * whose ids are in enabled_ids (a JSON array of strings) plus rules (a JSON array of dynamic and
 * session rules). Rebuilds the engine and swaps it in; concurrent wxs_net_decide calls see the
 * old or the new engine, never a partial one. An extension without the DNR permission keeps no
 * rules. Returns 0, or -1 (unknown ruleset id, bad JSON, OOM) with nothing changed. */
int wxs_set_net(wxs_store *s, size_t ext, const char *enabled_ids, size_t ids_len,
                const char *rules, size_t rules_len);

struct xa_state;
struct xa_result;
/* Applies what an ext_api call changed to the store: registered content scripts (later loads
 * carry them) and network rules (the next request sees them). 0, or -1 if a part failed. */
int wxs_apply_api(wxs_store *s, const struct xa_state *api, size_t ext, const struct xa_result *res);

/* Number of network rules the extensions brought. */
size_t wxs_net_rule_count(const wxs_store *s);

/* Idempotent on NULL. */
void wxs_free(wxs_store *s);

/* Reads a file of extension ext's package by its path from the package root (a leading '/' is
 * allowed; wx_path_ok decides the rest: no "..", no absolute escape, no symlink followed).
 * Owned, NUL-terminated; NULL when absent, unsafe or over WX_MAX_FILE_BYTES. Thread-safe: the
 * store is read-only after loading. */
/* Replaces extension ext's run-time content scripts (scripting.registerContentScripts) with
 * scripts, a JSON array in the manifest's content_scripts shape; their files are read now from
 * the package. Later wxs_bundle_for/wxs_styles include them. 0, or -1 (nothing changed).
 * Thread-safe against bundle building. */
int wxs_set_dynamic(wxs_store *s, size_t ext, const char *scripts, size_t len);

/* 1 when extension ext injects at least one content script (manifest or registered) into a
 * document at url: the parent's own test of who may speak for ext from that window. */
int wxs_ext_applies(const wxs_store *s, size_t ext, const char *url, int is_frame);

/* ext's manifest as canonical JSON (borrowed), or NULL. */
const char *wxs_manifest_json(const wxs_store *s, size_t ext, size_t *len);

/* ext's WX_ITEM_META text ({"id","manifest","messages"}, borrowed), or NULL. */
const char *wxs_meta(const wxs_store *s, size_t ext, size_t *len);

char *wxs_read(const wxs_store *s, size_t ext, const char *path, size_t *len);

/* The package path of extension ext's background document (background.page, or the name of the
 * generated one), or NULL on a bad index. */
const char *wxs_bg_path(const wxs_store *s, size_t ext);

/* The background page of extension ext: its background.page file, or a generated blank document,
 * plus one module script per background file when the background is an ES module (loaded from
 * moz-extension://<id>/...).
 * Owned; NULL on OOM or a bad index. */
char *wxs_bg_doc(const wxs_store *s, size_t ext, size_t *len);

/* 1 when the manifest of ext names url's host among its host permissions (MV2 `permissions`, MV3
 * `host_permissions`): what the user accepted when installing it. The only hosts its background and
 * its own pages reach (spec/ext_background.md "Red"). */
int wxs_host_allowed(const wxs_store *s, size_t ext, const char *url);

/* The id of extension ext, or NULL. */
const char *wxs_ext_id(const wxs_store *s, size_t ext);

/* The bundle that runs extension ext's background (META + its scripts at WX_RUN_BG), or NULL
 * when it has none (spec/ext_background.md). Free with free(). */
uint8_t *wxs_bg_bundle(const wxs_store *s, size_t ext, size_t *len);

/* Extension pages (spec/ext_pages.md). The index of the extension with that id, or (size_t)-1. */
size_t wxs_ext_index(const wxs_store *s, const char *id);

/* The extension's popup / options page path, or NULL. */
int wxs_has_action(const wxs_store *s, size_t ext);   /* a toolbar button, with a popup or without */
const char *wxs_popup(const wxs_store *s, size_t ext);
const char *wxs_options(const wxs_store *s, size_t ext);

/* The worker bundle of one of ext's own pages: META + the API as globals at WX_RUN_PAGE.
 * popup: it is shown in the action's panel, not in a tab (extension.getViews tells it). */
uint8_t *wxs_page_bundle(const wxs_store *s, size_t ext, int popup, size_t *len);

/* What the parent serves to the page at page_url when it asks for url: a file of the page's
 * OWN extension package, and only when page_url is itself that extension's page. Anything else
 * (network, another extension, a web page asking) is NULL. *mime is a static string. */
char *wxs_page_read(const wxs_store *s, const char *page_url, const char *url, size_t *len, const char **mime);

#endif /* FREEDOM_WEBEXT_STORE_H */
