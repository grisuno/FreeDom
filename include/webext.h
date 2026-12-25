#ifndef FREEDOM_WEBEXT_H
#define FREEDOM_WEBEXT_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * webext -- WebExtension (Firefox / Chrome / Brave) content scripts, pure and I/O-free:
 * manifest.json reading, match patterns and globs, the per-load bundle codec that crosses
 * the parent -> worker pipe, and the JS wrapper the worker evaluates. The disk side lives in
 * webext_store.h. Every input here is hostile and bounded. See spec/webext.md.
 */

#define WX_MAX_MANIFEST   ((size_t)(1u * 1024u * 1024u))
#define WX_MAX_SCRIPTS    256u
#define WX_MAX_PATTERNS   4096u  /* per list: ClearURLs lists 193 sites */
#define WX_MAX_FILES      32u
#define WX_MAX_REGISTERED 256u   /* scripts registered at run time, per extension */
#define WX_MAX_RULESETS   50u   /* enabled static rulesets per extension (Chrome's limit) */
#define WX_MAX_DECLARED_RULESETS 100u   /* declared static rulesets per extension (Chrome's limit) */
#define WX_MAX_FILE_BYTES ((size_t)(16u * 1024u * 1024u))  /* Return YouTube Dislike: one of 5 MiB */
#define WX_MAX_BUNDLE     ((size_t)(64u * 1024u * 1024u))
#define WX_MAX_ITEMS      4096u
#define WX_MAX_EXTS       64u
#define WX_MAX_TEXT_FIELD 4096u
#define WX_URL_MAX        8192u
#define WX_LOCALE_MAX     32u

typedef enum {
    WX_OK = 0, WX_ERR_NULL, WX_ERR_JSON, WX_ERR_VERSION, WX_ERR_SHAPE, WX_ERR_OOM
} wx_status;

/* WX_RUN_BG: a background script (spec/ext_background.md), run in the extension's own worker. */
/* WX_RUN_PAGE: the extension's own page (popup, options; spec/ext_pages.md), before its scripts. */
typedef enum { WX_RUN_START = 0, WX_RUN_END = 1, WX_RUN_IDLE = 2, WX_RUN_BG = 3, WX_RUN_PAGE = 4 } wx_run_at;

/* WX_ITEM_JS runs in the extension's isolated world. WX_ITEM_JS_MAIN in the page's. WX_ITEM_USER opens
 * a world of its own for one user script (its data: the script's metadata, JSON), and the
 * WX_ITEM_USER_JS that follow it run there, with no extension API (spec/webext.md 6b). */
typedef enum { WX_ITEM_CSS = 1, WX_ITEM_JS = 2, WX_ITEM_META = 3,
               WX_ITEM_JS_MAIN = 4, WX_ITEM_USER = 5, WX_ITEM_USER_JS = 6 } wx_item_kind;

typedef enum { WX_WORLD_ISOLATED = 0, WX_WORLD_MAIN = 1, WX_WORLD_USER = 2 } wx_world;

typedef struct wx_list {
    char  **v;
    size_t  n;
} wx_list;

/* One content_scripts entry. */
typedef struct wx_cscript {
    wx_list   matches, exclude_matches, include_globs, exclude_globs;
    wx_list   css, js;       /* safe relative paths (wx_path_ok) */
    uint32_t  css_code, js_code;   /* bit i: entry i is source text, not a path (wx_cscripts_parse only) */
    wx_world  world;
    char     *metadata;      /* WX_WORLD_USER: JSON for the extension's api script, or NULL */
    wx_run_at run_at;        /* default WX_RUN_IDLE */
    int       all_frames;
} wx_cscript;

typedef struct wx_manifest {
    int         manifest_version;   /* 2 or 3 */
    char       *id;                 /* gecko id, or the sanitized fallback */
    char       *name, *version, *description, *default_locale;   /* raw (may hold __MSG_x__) */
    wx_cscript *scripts;
    size_t      n_scripts;
    wx_list     dnr_paths;          /* declared declarative_net_request rule files (spec/dnr.md) */
    wx_list     dnr_ids;            /* their ruleset ids, parallel */
    unsigned char *dnr_on;          /* parallel: enabled in the manifest (at most WX_MAX_RULESETS) */
    int         dnr_perm;           /* the manifest asks for declarativeNetRequest* */
    wx_list     bg_scripts;         /* background.scripts or a service_worker, in order */
    int         bg_module;          /* background type "module": the scripts are ES modules */
    char       *bg_page;            /* background.page (MV2): the document whose scripts are the background */
    int         injects;            /* it may run code in a page on demand (MV2 tabs.executeScript, MV3 scripting) */
    char       *user_api;           /* user_scripts.api_script (MV2): runs before the extension's user scripts */
    int         action;             /* the manifest declares a toolbar button */
    char       *popup;              /* action/browser_action/page_action default_popup (spec/ext_pages.md) */
    char       *options;            /* options_ui.page, else options_page */
    char       *json;               /* canonical manifest text (runtime.getManifest) */
    size_t      json_len;
} wx_manifest;

/* Parses manifest.json (comments allowed). fallback_id (the directory name) is sanitized to
 * [A-Za-z0-9._@-] and used when the manifest has no gecko id. A content_scripts entry with
 * no valid match pattern, an unsafe file path or over-bound lists is DROPPED whole; the rest
 * of the manifest still loads. On WX_OK *out owns its memory (wx_manifest_free). */
wx_status wx_manifest_parse(const char *text, size_t len, const char *fallback_id, wx_manifest *out);

/* Scripts registered at run time: a JSON array in the content_scripts shape where a js/css entry may
 * also be {"code":"..."}, "world" may be "USER_SCRIPT" and "metadata" is any JSON. Fills
 * out->scripts alone; an invalid entry is dropped. WX_OK or an error (*out zeroed). */
wx_status wx_cscripts_parse(const char *arr, size_t len, wx_manifest *out);

/* Idempotent; leaves *m zeroed. */
void wx_manifest_free(wx_manifest *m);

/* Splits moz-extension://<id>/<path>[?q][#f] (or chrome-extension://) into id and path; the id
 * uses only the characters of a sanitized id, the path passes wx_path_ok. 0, or -1 (nothing
 * written that the caller may use) when malformed or a buffer is too small. */
int wx_ext_url(const char *url, char *id, size_t id_cap, char *path, size_t path_cap);

/* The one spelling of an extension address: moz-extension://<id>/<path> with its query and fragment
 * kept, where an extension passes its page what to show. 0, or -1 (out empty) when wx_ext_url refuses
 * it, the tail holds a control character or a space, or out is too small. */
int wx_ext_canonical(const char *url, char *out, size_t cap);

/* 1 when s can name a directory of _locales/: letters, digits, '_' and '-', at most WX_LOCALE_MAX. */
int wx_locale_ok(const char *s);

/* 1 when rel is a safe relative path inside the extension: non-empty, <= 255 bytes, no NUL,
 * no leading '/', no '\\', no empty / "." / ".." component. A leading "./" is allowed. */
int wx_path_ok(const char *rel);

/* 1 when url matches the match pattern (spec/webext.md section 4); a malformed pattern
 * matches nothing. The URL's fragment is ignored. */
int wx_match_pattern(const char *pattern, const char *url);

/* 1 when the whole url matches glob ('*' any run, '?' one byte). Bounded work. */
int wx_glob(const char *glob, const char *url);

/* 1 when entry cs injects into url (matches AND include_globs AND NOT excludes), and
 * is_frame is 0 or the entry has all_frames. */
int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame);

/* Replaces every __MSG_name__ in text with the message of that name from a messages.json
 * document (name compared ASCII case-insensitively, as Chrome; unknown => ""). Returns a
 * malloc'd string, or NULL on OOM / over WX_MAX_TEXT_FIELD. messages may be NULL. */
char *wx_i18n_expand(const char *text, const char *messages, size_t mlen);

/* --- Bundle codec (parent -> worker) --- */

typedef struct wx_buf {
    uint8_t *p;
    size_t   n, cap;
    uint32_t count;
} wx_buf;

/* Starts an empty bundle. */
void wx_buf_init(wx_buf *b);

/* Appends one item. -1 (bundle unchanged) when it would exceed WX_MAX_BUNDLE/WX_MAX_ITEMS,
 * kind/run_at are invalid, or on OOM. */
int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext,
               const char *data, size_t len);

/* Size of the bundle as it stands (to roll back a partly added extension). */
size_t wx_buf_mark(const wx_buf *b, uint32_t *count);
void   wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count);

/* Finalizes the header and hands out the bytes (malloc'd; *len their size). NULL for an
 * empty bundle or OOM. The buffer is reset either way. */
uint8_t *wx_buf_take(wx_buf *b, size_t *len);

void wx_buf_free(wx_buf *b);

typedef struct wx_item {
    wx_item_kind kind;
    wx_run_at    run_at;
    uint16_t     ext;
    const char  *data;   /* points into the decoded buffer */
    size_t       len;
} wx_item;

/* A bundle with no item: nothing runs, but the page prepares for an injection later
 * (js_world_prepare, spec/ext_inject.md). malloc'd; NULL on OOM. */
uint8_t *wx_empty_bundle(size_t *len);

/* The extensions (bit = ext index < 64) a bundle carries a META for; 0 for anything malformed. */
uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n);

/* Decodes a whole bundle into items (pointing into p). 0 and *count, or -1 for ANY
 * inconsistency (the bundle is then ignored whole). Every JS/CSS item's ext must have a
 * META item with the same ext. */
int wx_bundle_decode(const uint8_t *p, size_t n, wx_item *items, size_t cap, size_t *count);

/* The program that turns a fresh realm (js_world_open: the page's global is its __page) into the
 * isolated world of the extension whose META item is meta: browser/chrome as globals, the page's
 * platform names, none of the page's script (spec/webext.md 6). chan: the messaging channel offered
 * under that global of the page (js_ext.h: an identifier, taken and deleted); NULL = none, the API
 * then answers like Firefox with no receiver. NULL on a bad argument or OOM. */
char *wx_js_world(const wx_item *meta, const char *chan, size_t *len);

/* The program that turns a fresh realm into the world of one user script: the page's platform names
 * and unsafe access through wrappedJSObject, no browser/chrome. NULL on OOM. */
char *wx_js_user_world(size_t *len);

/* The program, run in the extension's isolated world, that tells userScripts.onBeforeScript about
 * the user world whose global is offered there as WX_USER_GLOBAL (taken and deleted). metadata:
 * JSON. NULL on OOM. */
#define WX_USER_GLOBAL "__freedomUser"
char *wx_js_user_begin(const char *metadata, size_t mlen, size_t *len);

/* The program that runs one world:'MAIN' injection in the page's own world and answers through the
 * channel offered as chan (taken and deleted first). json: the object of the wire message "i"
 * (spec/ext_inject.md), parent-made. NULL on a bad argument or OOM. */
char *wx_js_inject_main(const char *chan, uint64_t id, const char *json, size_t jlen, size_t *len);

/* The program that opens a background (WX_RUN_BG) or the extension's own page (WX_RUN_PAGE):
 * browser/chrome as globals. The JS items of ext at run_at run after it, each a script of its own:
 * joined, a "use strict" was no directive and `this` was the window inside every function. NULL for
 * any other phase, when there is no such item, no META, or on OOM. chan as above. */
char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at,
                       const char *chan, size_t *len);

#endif /* FREEDOM_WEBEXT_H */
