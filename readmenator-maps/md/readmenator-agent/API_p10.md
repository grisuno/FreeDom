# API (page 10 of 28)
Previous: [API_p9.md](API_p9.md)

## include/hostedit.h
Imported by: `fuzz/fuzz_identity.c`, `gui/bui_window.h`, `src/hostedit.c`, `tests/test_hostedit.c`
- `he_text_has_host` (function) `include/hostedit.h:46` `int he_text_has_host(const char *text, const char *host);` -- Returns 1 if text (the body of a hosts-format file) already lists host as a domain token on a non-comment line...
- `he_suggest` (function) `include/hostedit.h:62` `int he_suggest(const char *text, const char *query, char results[][HE_MAX_HOST + 1], int max);` -- Omnibar autocomplete: treats allow.conf (a hosts-format text) as a favorites list.
- `he_cdn_kind` (function) `include/hostedit.h:69` `he_cdn_kind_t he_cdn_kind(const char *url);`

## include/html_parse.h
Imported by: `fuzz/fuzz_anchor.c`, `fuzz/fuzz_dom.c`, `fuzz/fuzz_dom_debug.c`, `fuzz/fuzz_html_parse.c`, `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_page_view.c`, `gui/freedom_view.c`, `include/dom.h`, `include/page_view.h`, `src/dom.c`, `src/freedom.c`, `src/html_parse.c`, `src/js_dom.c`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`, `src/page_view_internal.h`, `src/renderer.c`, `src/tab_internal.h`, `tests/test_anchor.c`, `tests/test_dom.c`, `tests/test_html_parse.c`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_event_target.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`, `tests/test_page_view.c`
- `dropped` (function) `include/html_parse.h:50` `* dropped (not executed). */ #define HP_MAX_SCRIPTS ((size_t)4096) /* Returns a configuration with the secure...`
- `cfg` (function) `include/html_parse.h:60` `* policy in cfg (cfg == NULL => secure defaults). No script is ever executed. * html == NULL or out == NULL =>...`
- `hp_element_count` (function) `include/html_parse.h:66` `size_t hp_element_count(const hp_document *doc);` -- Parses untrusted HTML into an inert document and applies the sanitisation policy in cfg (cfg == NULL => secure...
- `hp_script_count` (function) `include/html_parse.h:67` `size_t hp_script_count(const hp_document *doc);`
- `hp_event_handler_count` (function) `include/html_parse.h:68` `size_t hp_event_handler_count(const hp_document *doc);`
- `hp_extract_text` (function) `include/html_parse.h:72` `char *hp_extract_text(const hp_document *doc, size_t *out_len);` -- Owned, NUL-terminated buffers; release with hp_free. *out_len (optional) * excludes the trailing NUL.
- `hp_get_title` (function) `include/html_parse.h:73` `char *hp_get_title(const hp_document *doc, size_t *out_len);`
- `hp_line_of` (function) `include/html_parse.h:94` `size_t hp_line_of(const char *html, size_t hlen, const char *needle, size_t nlen, size_t *from);` -- Line (1-based) of the first occurrence of `needle` in `html` at or after byte *from, and *from moves past it, so...
- `src` (function) `include/html_parse.h:98` `* carry their raw src (a <script src> with an inline body lists ONLY the src -- * browser rule: when src is present...`
- `modules` (function) `include/html_parse.h:102` `* ES modules (import/export cannot run as a classic script), and template blocks * (text/x-jquery-tmpl, text/html...`
- `hp_free_scripts` (function) `include/html_parse.h:119` `void hp_free_scripts(hp_script *scripts, size_t count);` -- Releases an array returned by hp_extract_script_list (each text/src and the * array).
- `NULL` (function) `include/html_parse.h:137` `* NULL (with *out_count == 0) when there are none or on allocation failure. * Release with hp_free_stylesheets. */...`
- `hp_free_stylesheets` (function) `include/html_parse.h:142` `void hp_free_stylesheets(hp_stylesheet *sheets, size_t count);` -- Returns every <link rel=stylesheet> in document order (rel carries the token "stylesheet", ASCII case-insensitive...
- `hp_free` (function) `include/html_parse.h:145` `void hp_free(char *buf);` -- Returns every <link rel=stylesheet> in document order (rel carries the token "stylesheet", ASCII case-insensitive...
- `hp_document_free` (function) `include/html_parse.h:148` `void hp_document_free(hp_document *doc);` -- with its RAW href and RAW media list.
- `hp_document_root` (function) `include/html_parse.h:154` `const void *hp_document_root(const hp_document *doc);` -- Internal seam for the dom layer: returns the document's root node as an opaque handle (so html_parse.h stays free of...

## include/http_cache.h
Depends on: `include/local_store.h`
Imported by: `include/cached_fetch.h`, `src/http_cache.c`, `tests/test_http_cache.c`
- `hc_parse_http_date` (function) `include/http_cache.h:56` `time_t hc_parse_http_date(const char *s);` -- } hc_class; typedef struct hc_meta { char   final_url[HC_URL_MAX]; char   content_type[HC_TYPE_MAX]; char...
- `by` (function) `include/http_cache.h:59` `* something to reuse it by (validator, max-age or Expires). */ int hc_storable(long http_code, const hc_meta *m...`
- `hc_lifetime` (function) `include/http_cache.h:63` `long hc_lifetime(const hc_meta *m);` -- True when a response may be stored: 200, no `no-store`, body within HC_MAX_ENTRY, and * something to reuse it by...
- `hc_close` (function) `include/http_cache.h:72` `void hc_close(hc_store *s);`
- `hc_body_free` (function) `include/http_cache.h:78` `void hc_body_free(uint8_t *body, size_t len);`
- `hc_clear` (function) `include/http_cache.h:84` `void hc_clear(hc_store *s);` -- ML-KEM keys and empties the directory when the sealed key cannot be opened. hc_status hc_open(hc_store **out, const...

## include/identity.h
Imported by: `fuzz/fuzz_identity.c`, `gui/bui_window.h`, `src/freedom.c`, `src/identity.c`, `src/tab_internal.h`, `tests/test_identity.c`
- `idn_defaults` (function) `include/identity.h:49` `void idn_defaults(idn_config *c);` -- typedef struct idn_config { char   user_agent[IDN_UA_MAX];  /* "" = FP_USER_AGENT char   languages[IDN_LANG_MAX]; /*...
- `idn_is_default` (function) `include/identity.h:52` `int idn_is_default(const idn_config *c);` -- char   languages[IDN_LANG_MAX]; /* "" = the anti_fp default; comma-separated tags int    geo_mode;                /*...
- `idn_set_user_agent` (function) `include/identity.h:55` `int idn_set_user_agent(idn_config *c, const char *ua);` -- unsigned auto_allow;            /* IDN_AA_* switches: hosts a page on allow.conf pulls CSS/JS/ resources from are...
- `idn_set_languages` (function) `include/identity.h:56` `int idn_set_languages(idn_config *c, const char *list);`
- `idn_set_geo` (function) `include/identity.h:57` `int idn_set_geo(idn_config *c, double lat, double lon, double accuracy_m);`
- `idn_clear_geo` (function) `include/identity.h:58` `void idn_clear_geo(idn_config *c);`
- `idn_user_agent` (function) `include/identity.h:61` `const char *idn_user_agent(const idn_config *c);` -- /* The anti_fp identity, geolocation off.
- `idn_accept_language` (function) `include/identity.h:62` `size_t idn_accept_language(const idn_config *c, char *out, size_t cap);`
- `idn_primary_language` (function) `include/identity.h:63` `size_t idn_primary_language(const idn_config *c, char *out, size_t cap);`
- `idn_serialize` (function) `include/identity.h:67` `size_t idn_serialize(const idn_config *c, char *out, size_t cap);` -- One-line text form for prefs and the worker IPC.
- `idn_parse` (function) `include/identity.h:71` `void idn_parse(idn_config *c, const char *text);` -- Parses idn_serialize output field by field; an invalid field keeps its default.
- `idn_apply_query` (function) `include/identity.h:74` `unsigned idn_apply_query(idn_config *c, const char *query);` -- Parses idn_serialize output field by field; an invalid field keeps its default.

## include/image_decode.h
Imported by: `fuzz/fuzz_image_decode.c`, `gui/bui_window.h`, `include/svg_raster.h`, `src/image_decode.c`, `src/js_canvas.c`, `src/tab_internal.h`, `tests/test_freedom.c`, `tests/test_image_decode.c`
- `guards` (function) `include/image_decode.h:25` `* guards (in-memory source only, longjmp error manager so a bad stream never * calls exit(), dimension caps before...`
- `img_dimensions_ok` (function) `include/image_decode.h:84` `int img_dimensions_ok(uint32_t w, uint32_t h);` -- 1 iff (w,h) is non-zero and fits the anti-DoS caps (per-side and area, no * overflow of width*height*4); 0 otherwise.
- `inputs` (function) `include/image_decode.h:87` `* Degenerate inputs (<= 0) yield (0,0). Pure. */ void img_fit(uint32_t iw, uint32_t ih, double box_w, double box_h...`
- `decode` (function) `include/image_decode.h:98` `* the declared dimensions BEFORE the full decode (anti-bomb), decodes to RGB and * expands to BGRA. Rejects non-JPEG...`
- `img_pixels_free` (function) `include/image_decode.h:127` `void img_pixels_free(img_pixels *p);` -- Releases data and zeroes the struct.
- `img_format_name` (function) `include/image_decode.h:130` `const char *img_format_name(img_format f);` -- Releases data and zeroes the struct.

## include/image_loader.h
Depends on: `include/tab.h`
Imported by: `gui/bui_window.h`, `src/image_loader.c`, `tests/test_page_load.c`
- `il_new` (function) `include/image_loader.h:30` `il_loader *il_new(tab_fetch_fn fetch, void *fetch_ctx, void (*free_ctx)(void *), int write_fd);` -- fetch (policy-gated) answers every non-data: href; free_ctx releases its ctx when the last thread * ends. write_fd...
- `il_request` (function) `include/image_loader.h:33` `int il_request(il_loader *l, const char *href, const char *data);` -- fetch (policy-gated) answers every non-data: href; free_ctx releases its ctx when the last thread * ends. write_fd...
- `il_uid` (function) `include/image_loader.h:34` `uint64_t il_uid(const il_loader *l);`
- `il_close` (function) `include/image_loader.h:37` `void il_close(il_loader *l);` -- fetch (policy-gated) answers every non-data: href; free_ctx releases its ctx when the last thread * ends. write_fd...
- `il_result_free` (function) `include/image_loader.h:38` `void il_result_free(il_result *r);`

## include/img_memo.h
Imported by: `fuzz/fuzz_img_memo.c`, `gui/bui_window.h`, `src/img_memo.c`, `tests/test_img_memo.c`
- `imc_new` (function) `include/img_memo.h:21` `imc_cache *imc_new(size_t max_entries, size_t max_bytes, imc_free_fn free_fn);` -- img_memo -- a bounded LRU of decoded images by URL, reused across repaints of one page (spec/img_memo.md).
- `imc_free` (function) `include/img_memo.h:22` `void imc_free(imc_cache *c);`
- `imc_clear` (function) `include/img_memo.h:23` `void imc_clear(imc_cache *c);`
- `imc_get` (function) `include/img_memo.h:26` `void *imc_get(imc_cache *c, const char *key, int *w, int *h);` -- #include <stddef.h> #define IMC_KEY_MAX 8192u typedef void (*imc_free_fn)(void *value); typedef struct imc_cache...
- `imc_put` (function) `include/img_memo.h:29` `int imc_put(imc_cache *c, const char *key, void *value, int w, int h, size_t bytes);` -- #define IMC_KEY_MAX 8192u typedef void (*imc_free_fn)(void *value); typedef struct imc_cache imc_cache; /* NULL on...
- `imc_count` (function) `include/img_memo.h:31` `size_t imc_count(const imc_cache *c);`
- `imc_bytes` (function) `include/img_memo.h:32` `size_t imc_bytes(const imc_cache *c);`

## include/import_map.h
Imported by: `fuzz/fuzz_import_map.c`, `src/import_map.c`, `src/prefetch.c`, `src/tab_internal.h`, `tests/test_import_map.c`
- `algorithm` (function) `include/import_map.h:13` `* resolution algorithm (scopes, exact and prefix matches). URL resolution is the * caller's (the same resolver the...`
- `map` (function) `include/import_map.h:28` `* map (fail closed = no mapping). NULL only on OOM. */ im_map *im_parse(const char *json, size_t len, const char...`
- `im_resolve` (function) `include/import_map.h:33` `int im_resolve(const im_map *m, const char *base, const char *specifier, im_url_fn resolve, void *ctx, char *out...` -- Resolves specifier as imported from base (the importing module's URL).
- `im_count` (function) `include/import_map.h:37` `size_t im_count(const im_map *m);` -- Resolves specifier as imported from base (the importing module's URL).
- `im_free` (function) `include/import_map.h:40` `void im_free(im_map *m);` -- Resolves specifier as imported from base (the importing module's URL).

## include/inner_scroll.h
Imported by: `fuzz/fuzz_inner_scroll.c`, `gui/bui_field.c`, `gui/bui_window.h`, `src/inner_scroll.c`, `tests/test_inner_scroll.c`
- `isc_clear` (function) `include/inner_scroll.h:30` `void isc_clear(isc_table *t);`
- `isc_get` (function) `include/inner_scroll.h:31` `double isc_get(const isc_table *t, uint32_t node);`
- `isc_set` (function) `include/inner_scroll.h:32` `void isc_set(isc_table *t, uint32_t node, double top);`
- `isc_clamp` (function) `include/inner_scroll.h:35` `double isc_clamp(double top, double max);` -- typedef struct isc_entry { uint32_t node; unsigned used; double top; } isc_entry; typedef struct isc_table {...
- `isc_can_move` (function) `include/inner_scroll.h:38` `int isc_can_move(double top, double max, double delta);` -- typedef struct isc_table { isc_entry e[ISC_MAX]; size_t    n; unsigned  clock;   /* moves with every write }...
- `isc_thumb` (function) `include/inner_scroll.h:42` `int isc_thumb(double track_h, double view_h, double max, double top, double *y, double *h);` -- The thumb of a track of track_h px that shows view_h of content: 0 when nothing scrolls. *y is * relative to the track.
- `isc_from_thumb` (function) `include/inner_scroll.h:45` `double isc_from_thumb(double track_h, double thumb_h, double max, double y);` -- The thumb of a track of track_h px that shows view_h of content: 0 when nothing scrolls. *y is * relative to the...
- `isc_stick` (function) `include/inner_scroll.h:50` `double isc_stick(double top, double h, double view_top, double view_bottom, double inset_top, double inset_bottom...` -- How far a sticky box of height h whose flow place is top moves (CSS Positioned 3 3.4): inset_top below the top of...

## include/input_queue.h
Imported by: `fuzz/fuzz_input_queue.c`, `include/tab.h`, `src/input_queue.c`, `tests/test_input_queue.c`
- `iq_item_init` (function) `include/input_queue.h:51` `void iq_item_init(iq_item *it, iq_kind kind, int node);`
- `iq_item_free` (function) `include/input_queue.h:52` `void iq_item_free(iq_item *it);`
- `iq_push` (function) `include/input_queue.h:55` `int iq_push(iq_queue *q, iq_item *it);` -- } iq_item; typedef struct iq_queue { iq_item *v;             /* IQ_MAX slots, allocated by the first push size_t...
- `iq_pop` (function) `include/input_queue.h:57` `int iq_pop(iq_queue *q, iq_item *out);` -- typedef struct iq_queue { iq_item *v;             /* IQ_MAX slots, allocated by the first push size_t   head, n...
- `iq_has_text` (function) `include/input_queue.h:59` `int iq_has_text(const iq_queue *q, int node);` -- size_t   head, n, bytes; int      held;          /* a press is down: clicks wait in kept[] iq_item...
- `iq_take_key` (function) `include/input_queue.h:61` `unsigned iq_take_key(iq_queue *q);` -- iq_item  kept[IQ_KEPT_MAX]; size_t   nkept; } iq_queue; void iq_item_init(iq_item *it, iq_kind kind, int node); void...
- `iq_clear` (function) `include/input_queue.h:62` `void iq_clear(iq_queue *q);`
- `iq_hold` (function) `include/input_queue.h:65` `void iq_hold(iq_queue *q);` -- A press went down: an IQ_CLICK pushed from now on waits (past IQ_KEPT_MAX the oldest kept * ones queue first, in order).
- `iq_release` (function) `include/input_queue.h:68` `int iq_release(iq_queue *q, iq_item *up);` -- The press ended: queues `up` (taken; NULL = none), then the clicks it held, in order.

## include/js_addons.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_addons.c`, `src/tab_internal.h`
- `jam_install` (function) `include/js_addons.h:14` `int jam_install(js_context *ctx, const char *page_url);` -- Installs it in a top-level document of page_url when that is the add-ons site (addon_api); nothing for any other page.

## include/js_adopt.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_adopt.c`, `src/js_dom.c`, `src/tab_child_css.c`
- `jad_install` (function) `include/js_adopt.h:19` `int jad_install(js_context *ctx);` -- document or on a shadow root.
- `text` (function) `include/js_adopt.h:22` `* composed text (owned, NUL-terminated, possibly empty: *out may be NULL with *len 0);`
- `change` (function) `include/js_adopt.h:23` `* change (nothing allocated). Shadow-root sheets come out rewritten to their scope. */ int jad_take(js_context *ctx...`

## include/js_blob.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_blob.c`, `src/js_dom.c`
- `jbl_install` (function) `include/js_blob.h:26` `int jbl_install(js_context *ctx);` -- #error "Freedom is pure C (C11).
- `jbl_install_input` (function) `include/js_blob.h:28` `int jbl_install_input(js_context *ctx);` -- #include <stddef.h> #include "js_sandbox.h" /* The address the worker asks the parent for a picked file's bytes...

## include/js_canvas.h
Depends on: `include/canvas_text.h`, `include/js_dom.h`
Imported by: `src/js_canvas.c`, `src/tab_internal.h`
- `jc_take_dirty` (function) `include/js_canvas.h:28` `int jc_take_dirty(js_context *ctx);` -- Installs the 2D context for every scripted page; with load_images != 0 (a trusted page, where fetch exists) <img>...
- `jc_canvas_pixels` (function) `include/js_canvas.h:33` `const uint8_t *jc_canvas_pixels(js_context *ctx, int32_t node, uint32_t *w, uint32_t *h);` -- The pixels of the canvas whose element is live handle `node`: premultiplied ARGB32 with stride == width*4, valid...

## include/js_clipboard.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_clipboard.c`, `src/tab_internal.h`
- `jcb_install` (function) `include/js_clipboard.h:10` `int jcb_install(js_context *ctx);` -- navigator.clipboard.write/writeText, ClipboardItem and execCommand('copy'|'cut') for a page with the network...

## include/js_collection.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_collection.c`, `src/js_dom.c`
- `jcl_install` (function) `include/js_collection.h:9` `int jcl_install(js_context *ctx);` -- Defines __liveColl(read), a collection over what read() returns now, and the members of * HTMLCollection.prototype.

## include/js_console.h
Imported by: `src/js_console.c`, `src/js_dom.c`
- `code` (function) `include/js_console.h:13` `* * What a page logs is formatted without running its code (no getter, no toString, no proxy trap) and stored with *...`
- `jcn_page_frame` (function) `include/js_console.h:22` `int jcn_page_frame(const char *stack, char *file, size_t cap, int *line, int *col);` -- js_console -- the page's `console` (Console Standard) writing into Freebug.

## include/js_crypto.h
Imported by: `src/js_crypto.c`, `src/js_env.c`
- `digest` (function) `include/js_crypto.h:10` `* digest_fn is the native digest(algorithm, data). 0 on success, -1 on failure. */ int jcr_install(JSContext *ctx...`

## include/js_cssom.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_cssom.c`, `src/js_dom.c`
- `jcso_install` (function) `include/js_cssom.h:14` `int jcso_install(js_context *ctx);` -- Installs getComputedStyle and the factory behind every element's `style` (__cssInline), and rebuilds...

## include/js_cssrule.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_cssrule.c`, `src/js_dom.c`
- `jcu_install` (function) `include/js_cssrule.h:15` `int jcu_install(js_context *ctx);` -- js_cssrule -- the CSSOM rule tree behind every sheet script can read (spec/js_cssrule.md).

## include/js_doc_all.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_doc_all.c`, `src/js_dom.c`
- `prototypes` (function) `include/js_doc_all.h:8` `* prototypes (jrf_install). 0 or -1. */ int jda_install(js_context *ctx);`

## include/js_doc_write.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_doc_write.c`, `src/js_dom.c`
- `jdw_install` (function) `include/js_doc_write.h:15` `int jdw_install(js_context *jc);` -- js_doc_write -- document.write, writeln, open and close (spec/js_doc_write.md).  #include "js_sandbox.h" /* After...

## include/js_dom.h
Depends on: `include/dom.h`, `include/freebug.h`, `include/js_geom.h`, `include/js_location.h`, `include/js_sandbox.h`, `include/url.h`
Imported by: `fuzz/fuzz_js_dom.c`, `include/js_canvas.h`, `include/js_cookie.h`, `include/js_link.h`, `include/js_location.h`, `include/js_media.h`, `include/js_mse.h`, `include/js_trusted.h`, `include/js_wasm.h`, `include/js_webgl.h`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_dom_internal.h`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_location.c`, `src/js_named.c`, `src/tab_internal.h`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_event_target.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`
- `opaque` (function) `include/js_dom.h:83` `* the engine runtime opaque (unreachable from script);`
- `global` (function) `include/js_dom.h:90` `* globals: page scripts never see them and an existing page global (jQuery's `$`) is * never replaced. Read-only...`
- `jd_install_repl_api` (function) `include/js_dom.h:99` `* jd_install_repl_api (the shim reads and deletes the carrier global, so a page script never * sees it). css == NULL...`
- `place` (function) `include/js_dom.h:104` `* configured place (spec/identity.md), no sensor, no network. Call it ONLY for a trusted host * with geolocation set...`
- `getComputedStyle` (function) `include/js_dom.h:125` `* getComputedStyle (spec/js_computed_style.md). fn writes the computed value of the * kebab-case `prop` of element h...`
- `jd_click_state_free` (function) `include/js_dom.h:152` `* jd_click_state_free(). Bound to one context via jd_install_events(). */ jd_click_state *jd_click_state_new(void);`
- `run` (function) `include/js_dom.h:161` `* run (no handler registered, or handlers ran without calling preventDefault()), * and 0 if a handler called...`
- `is` (function) `include/js_dom.h:166` `* point is (client_x, client_y). The caller zeroes it for an untrusted page (spec/js_geom.md). */ int...`
- `preventDefault` (function) `include/js_dom.h:171` `* preventDefault() was called, 1 if the default (form submission) should proceed. * ctx == NULL or no form found =>...`
- `jd_fire_submit_from` (function) `include/js_dom.h:178` `int jd_fire_submit_from(js_context *ctx, dom_node_id form_node_id, dom_node_id from);` -- A submission the user started on control `from` (Enter in a field, a press on a submit input): the form's button...
- `jd_fire_motion` (function) `include/js_dom.h:182` `void jd_fire_motion(js_context *ctx, dom_node_id node, int after, int ev, int anim, uint32_t what, double after_ms...` -- An event of a CSS animation or transition of node will happen after_ms from now (spec/motion.md 5): ev and * what as...
- `jd_wants_motion` (function) `include/js_dom.h:184` `int jd_wants_motion(js_context *ctx);` -- An event of a CSS animation or transition of node will happen after_ms from now (spec/motion.md 5): ev and * what as...
- `jd_fire_mouse_event` (function) `include/js_dom.h:207` `int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id, const char *event_type, int client_x, int client_y...`
- `out_status` (function) `include/js_dom.h:218` `* On success returns 0 and sets *out_status (HTTP status, 0 if unknown), *out_body / * *out_body_len (response...`
- `jd_process_iframes` (function) `include/js_dom.h:260` `* BEFORE jd_process_iframes() (so iframes are in the DOM for it to process). * ctx == NULL => JD_ERR_NULL_ARG. */...`
- `URLs` (function) `include/js_dom.h:267` `* video URLs (.m3u8 then .mp4 patterns), and creates <video> elements in the document for * any found. Does NOT...`
- `jd_video_from_scripts` (function) `include/js_dom.h:281` `size_t jd_video_from_scripts(dom_index *idx, const char *const *script_texts, const size_t *script_lens, size_t...` -- Creates <iframe> elements in the DOM from video data (`video[N]` / `video_data`) found in inline script text...
- `jd_flush_custom_elements` (function) `include/js_dom.h:292` `void jd_flush_custom_elements(js_context *ctx);` -- Reconciles Custom Elements (spec/js_custom_elements.md): upgrades the elements whose tag was just defined and fires...

## include/js_dynscript.h
Imported by: `src/js_dom_ext.c`, `src/js_dynscript.c`
- `own` (function) `include/js_dynscript.h:12` `* Each one runs as a program of its own (its let/const are global, its errors carry its address), from the *...`

## include/js_env.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_env.c`, `src/tab_internal.h`, `tests/test_js_env.c`, `tests/test_js_native.c`
- `poisoned` (function) `include/js_env.h:49` `* readback is poisoned (deterministic within an origin, unlinkable across * sessions and across origins) to defeat...`

## include/js_event_model.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_dom.c`, `src/js_event_model.c`
- `jev_install` (function) `include/js_event_model.h:10` `int jev_install(js_context *ctx);` -- Defines Event and its subclasses, document-independent, and the host's side of them: __mkEvent, __hostEvent...

## include/js_event_target.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_dom.c`, `src/js_event_target.c`
- `AbortController` (function) `include/js_event_target.h:10` `* AbortController (spec/js_event_target.md). */ #include "js_sandbox.h" /* After jev_install, before the DOM shims...`

## include/js_ext.h
Depends on: `include/js_sandbox.h`
Imported by: `src/ext_host.c`, `src/js_ext.c`, `src/tab_internal.h`, `tests/test_webext.c`
- `jx_port_new` (function) `include/js_ext.h:36` `jx_port *jx_port_new(js_context *ctx);` -- #define JX_MAX_DELIVER ((size_t)72u << 20)   /* one message INTO a worker: storage.get(null) of a full area #define...
- `jx_port_seq` (function) `include/js_ext.h:40` `int32_t jx_port_seq(const jx_port *p);` -- The last id ch() handed out, and seeding it: a worker carries it from one document's port to * the next so a late...
- `jx_port_set_seq` (function) `include/js_ext.h:41` `void jx_port_set_seq(jx_port *p, int32_t seq);`
- `jx_port_free` (function) `include/js_ext.h:42` `void jx_port_free(jx_port *p);`
- `ch` (function) `include/js_ext.h:47` `* ch(string) queues one message (false past the bounds);`
- `jx_port_push` (function) `include/js_ext.h:54` `int jx_port_push(jx_port *p, uint16_t ext, const char *data, size_t len);` -- Defines a global with a fresh random name (written to name, JX_NAME_LEN + 1 bytes) holding the channel of extension ext.
- `jx_port_take` (function) `include/js_ext.h:58` `size_t jx_port_take(jx_port *p, jx_msg *out, size_t cap);` -- Moves out up to cap queued messages and at most JX_MAX_QUEUE_BYTES of them (release with * jx_msgs_free); the rest...
- `jx_msgs_free` (function) `include/js_ext.h:59` `void jx_msgs_free(jx_msg *m, size_t n);`
- `jx_port_deliver` (function) `include/js_ext.h:63` `int jx_port_deliver(jx_port *p, uint16_t ext, const char *data, size_t len);` -- Calls every receiver of ext with data (a JS string VALUE, never source) and runs the * microtasks.

## include/js_geom.h
Depends on: `include/dom.h`
Imported by: `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_js_geom.c`, `include/anchor.h`, `include/frame_host.h`, `include/js_dom.h`, `include/tab.h`, `src/js_geom.c`, `src/tab_child_point.c`, `tests/test_anchor.c`, `tests/test_js_dom.c`, `tests/test_js_geom.c`, `tests/test_tab.c`
- `jg_init` (function) `include/js_geom.h:52` `void jg_init(jg_table *t);` -- int32_t     ex, ey, ew, eh;   /* the rect and everything below it (scrollWidth/Height) int32_t     scroll_top...
- `jg_free` (function) `include/js_geom.h:55` `void jg_free(jg_table *t);` -- } jg_rect; typedef struct jg_table { jg_rect *r; size_t   n, cap; int32_t  scroll_x, scroll_y;  /* document scroll...
- `jg_add` (function) `include/js_geom.h:60` `int jg_add(jg_table *t, dom_node_id node, double x, double y, double w, double h);` -- Appends one rect.
- `jg_add_box` (function) `include/js_geom.h:63` `int jg_add_box(jg_table *t, dom_node_id node, double x, double y, double w, double h, int oof);` -- Appends one rect.
- `jg_scroller` (function) `include/js_geom.h:67` `void jg_scroller(jg_table *t, size_t i, double top, double max);` -- Makes rect i a scroll container at offset top of max (> 0).
- `jg_finish` (function) `include/js_geom.h:71` `int jg_finish(jg_table *t);` -- Sorts by node and merges rects of the same node into their bounding box; a JG_BOX rect * stands for the node...
- `jg_find` (function) `include/js_geom.h:74` `const jg_rect *jg_find(const jg_table *t, dom_node_id node);` -- Sorts by node and merges rects of the same node into their bounding box; a JG_BOX rect * stands for the node...
- `jg_aggregate` (function) `include/js_geom.h:82` `int jg_aggregate(jg_table *t, dom_node_id (*parent)(void *ctx, dom_node_id node), void *ctx);` -- Carries every rect to its ancestors (parent(ctx, n) until DOM_NODE_NONE, at most JG_MAX_DEPTH steps, so a cyclic...
- `jg_wire_len` (function) `include/js_geom.h:85` `size_t jg_wire_len(const jg_table *t);` -- Carries every rect to its ancestors (parent(ctx, n) until DOM_NODE_NONE, at most JG_MAX_DEPTH steps, so a cyclic...
- `jg_encode` (function) `include/js_geom.h:88` `int jg_encode(const jg_table *t, int32_t *out, size_t cap);` -- Carries every rect to its ancestors (parent(ctx, n) until DOM_NODE_NONE, at most JG_MAX_DEPTH steps, so a cyclic...
- `jg_decode` (function) `include/js_geom.h:94` `int jg_decode(const int32_t *in, size_t n, jg_table *out);` -- Parses a wire array into out (which must be jg_init'ed or empty; previous contents are freed).
- `jg_hash` (function) `include/js_geom.h:97` `uint64_t jg_hash(const jg_table *t);` -- Parses a wire array into out (which must be jg_init'ed or empty; previous contents are freed).

## include/js_idl.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_dom.c`, `src/js_idl.c`, `src/js_native.c`
- `jid_install` (function) `include/js_idl.h:9` `int jid_install(js_context *ctx);` -- Host helper for the shims, defined before them: __idlNew(interface, fields) builds an object whose * fields the...
- `jid_finish` (function) `include/js_idl.h:13` `int jid_finish(js_context *ctx);` -- After every other shim: prototype accessors for the members the instances already carry, and the * window members...

## include/js_inner_text.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_dom.c`, `src/js_inner_text.c`
- `jit_install` (function) `include/js_inner_text.h:8` `int jit_install(js_context *ctx);` -- /* js_inner_text -- HTMLElement.innerText as rendered (HTML 3.2.7, spec/js_inner_text.md). #ifndef...

## include/js_intl.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_dom.c`, `src/js_intl.c`, `tests/test_js_intl.c`
- `ji_install` (function) `include/js_intl.h:16` `int ji_install(js_context *ctx);` -- Installs `Intl` and the Number/BigInt/Date toLocale* methods that delegate to it. * Returns 0, or -1 on a NULL...

## include/js_link.h
Depends on: `include/js_dom.h`
Imported by: `src/js_link.c`, `src/tab_child_css.c`
- `accepted` (function) `include/js_link.h:20` `* resource was accepted (load), 0 when refused (error), -1 when the link is gone (no event). */ typedef int...`
- `jl_start` (function) `include/js_link.h:29` `int jl_start(js_context *ctx, uint32_t id, dom_node_id h, const char *url, const char *dest);` -- Starts the request of link id on element h. dest is "style" or "script"; a data: url is the * caller's to answer...
- `jl_fire` (function) `include/js_link.h:32` `int jl_fire(js_context *ctx, dom_node_id h, int ok);` -- Starts the request of link id on element h. dest is "style" or "script"; a data: url is the * caller's to answer...

## include/js_location.h
Depends on: `include/js_dom.h`, `include/js_sandbox.h`, `include/url.h`
Imported by: `include/js_dom.h`, `tests/test_js_dom.c`
- `reads` (function) `include/js_location.h:25` `* reads (NULL => only href is known, the rest fall back to stub defaults). Call after * jd_install, on the page's...`
- `jd_take_history` (function) `include/js_location.h:38` `char *jd_take_history(js_context *ctx, int *go);` -- Drains the history operations page JS performed since the last call: an owned string of lines "P <url>\n"...
- `jd_pop_state` (function) `include/js_location.h:44` `int jd_pop_state(js_context *ctx, int index);` -- Moves the page's history to entry index (the parent went Back/Forward within the same document): updates location...
- `kind` (function) `include/js_location.h:48` `* kind (srq_kind), y, behavior (srq_behavior), block (srq_block), element handle. Returns * 1 when one was pending...`
- `jd_take_inner_scroll` (function) `include/js_location.h:59` `size_t jd_take_inner_scroll(js_context *ctx, int32_t *out, size_t cap);` -- Takes and clears the offsets the page asked for its inner scroll containers (spec/inner_scroll.md): (handle...
- `url` (function) `include/js_location.h:62` `* pushes url (resolved by the page's own same-origin check, dom.histTarget) as a new * entry of the page's history...`
- `acting` (function) `include/js_location.h:73` `* The caller MUST gate the raw target with ln_resolve before acting (Zero Trust). */ int...`

## include/js_media.h
Depends on: `include/js_dom.h`, `include/media_frames.h`
Imported by: `src/js_media.c`, `src/tab_internal.h`
- `NULL` (function) `include/js_media.h:25` `* be NULL (drawImage(video) then draws nothing). Call before jn_seal. */ jd_status jm_install(js_context *ctx...`

## include/js_mse.h
Depends on: `include/js_dom.h`, `include/mse_wire.h`
Imported by: `src/js_mse.c`, `src/tab_internal.h`
- `here` (function) `include/js_mse.h:10` `* into segments here (fmp4) and stored, timed and played by the parent. js_media drives a <video> * whose source is...`
- `jme_state_new` (function) `include/js_mse.h:22` `jme_state *jme_state_new(jme_request_fn fn, void *ctx);`
- `jme_state_free` (function) `include/js_mse.h:23` `void jme_state_free(jme_state *s);`

## include/js_named.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_named.c`, `src/tab_internal.h`
- `jnm_install` (function) `include/js_named.h:14` `int jnm_install(js_context *ctx);` -- js_named -- named access on the Window object (HTML 7.2.2.3, spec/js_named.md).

## include/js_native.h
Depends on: `include/js_sandbox.h`
Imported by: `fuzz/fuzz_js_dom.c`, `src/js_native.c`, `src/js_web.c`, `src/tab_internal.h`, `tests/test_js_dom.c`, `tests/test_js_event_target.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`
- `failure` (function) `include/js_native.h:22` `* engine failure (the page then simply runs with the unsealed surface). */ int jn_seal(js_context *ctx);`

## include/js_policy.h
Imported by: `gui/bui_window.h`, `include/webcaps.h`, `src/freedom.c`, `src/js_policy.c`, `tests/test_js_policy.c`
- `membership` (function) `include/js_policy.h:16` `* membership (the allowlist itself is matched by the hostblock module, which * already covers subdomains). No I/O...`
- `allowlist` (function) `include/js_policy.h:34` `* allowlist (e.g. hb_is_allowlisted over js.conf). Fails closed: an unknown mode * yields false. */ bool...`
- `jsp_trusted` (function) `include/js_policy.h:45` `bool jsp_trusted(bool js_enabled, int host_allowlisted);` -- Trusted-host doctrine (Hito 28): a host the user declared trustworthy TWICE -- its JS is enabled (js_enabled, e.g....
- `jsp_present_trusted` (function) `include/js_policy.h:54` `bool jsp_present_trusted(int host_allowlisted);` -- Presentation-trust (2026-07-11): a host EXPLICITLY on allow.conf (host_allowlisted, e.g. hb_is_allowlisted over...
- `jsp_mode_str` (function) `include/js_policy.h:64` `const char *jsp_mode_str(jsp_mode mode);` -- Stable lowercase name of a mode ("off"/"allowlist"/"on"); an unknown value * yields "off" (fail closed).

## include/js_range.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_dom.c`, `src/js_range.c`
- `jrg_install` (function) `include/js_range.h:13` `int jrg_install(js_context *ctx);` -- Installs the interfaces, document.createRange/getSelection, and the host-private __ceKey (a key * typed in an...

## include/js_reflect.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_dom.c`, `src/js_reflect.c`, `src/tab_internal.h`, `tests/test_js_dom.c`, `tests/test_js_event_target.c`, `tests/test_js_reflect.c`
- `jrf_install` (function) `include/js_reflect.h:13` `int jrf_install(js_context *ctx);` -- js_reflect -- the DOM surface every browser has and pages call unguarded: namespaced attributes, reflected...
- `jrf_install_navigator` (function) `include/js_reflect.h:17` `int jrf_install_navigator(js_context *ctx);` -- navigator's permission-gated APIs, which exist and answer "denied".

## include/js_sandbox.h
Imported by: `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_js_sandbox.c`, `include/js_addons.h`, `include/js_adopt.h`, `include/js_blob.h`, `include/js_clipboard.h`, `include/js_collection.h`, `include/js_cssom.h`, `include/js_cssrule.h`, `include/js_doc_all.h`, `include/js_doc_write.h`, `include/js_dom.h`, `include/js_env.h`, `include/js_event_model.h`, `include/js_event_target.h`, `include/js_ext.h`, `include/js_idl.h`, `include/js_inner_text.h`, `include/js_intl.h`, `include/js_location.h`, `include/js_named.h`, `include/js_native.h`, `include/js_range.h`, `include/js_reflect.h`, `include/js_text.h`, `include/js_trusted.h`, `include/js_url.h`, `include/js_web.h`, `include/js_webauthn.h`, `src/js_canvas.c`, `src/js_console.c`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_embed.c`, `src/js_env.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_link.c`, `src/js_media.c`, `src/js_mse.c`, `src/js_sandbox.c`, `src/tab_internal.h`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_event_target.c`, `tests/test_js_intl.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`, `tests/test_js_sandbox.c`
- `js_stack_limit_for` (function) `include/js_sandbox.h:75` `size_t js_stack_limit_for(size_t soft_stack);` -- Engine stack cap for a process whose soft stack limit is `soft_stack` bytes (0 = unknown): * 75 % of it (the rest is...
- `js_prime_stack_limit` (function) `include/js_sandbox.h:79` `void js_prime_stack_limit(void);` -- Reads the process stack limit now.
- `js_context_free` (function) `include/js_sandbox.h:96` `void js_context_free(js_context *ctx);` -- Creates an isolated, hardened sandbox (memory/stack/time limits armed; no I/O modules). lim == NULL =>...
- `loaded` (function) `include/js_sandbox.h:134` `* NULL when it cannot be loaded (policy refusal, network error, not JavaScript). */ typedef char...`
- `js_set_module_host` (function) `include/js_sandbox.h:139` `void js_set_module_host(js_context *ctx, js_module_resolve_fn resolve, js_module_fetch_fn fetch, void *host);` -- Installs the host every static import and dynamic import() goes through. host must * outlive ctx.
- `js_loc_from_stack` (function) `include/js_sandbox.h:161` `int js_loc_from_stack(const char *stack, char *file_out, size_t file_cap, int *line, int *col);` -- Pure parser: extracts the throw site (file, line, column) from the FIRST frame of a QuickJS .stack string.
- `js_task_begin` (function) `include/js_sandbox.h:167` `void js_task_begin(js_context *ctx);` -- Starts one host task (an event, a message, a tick): JS the host enters without a deadline of its own -- a listener...
- `js_set_time_budget` (function) `include/js_sandbox.h:174` `void js_set_time_budget(js_context *ctx, uint64_t budget_ms);` -- Adjusts the wall-clock budget armed on each subsequent js_eval.
- `out` (function) `include/js_sandbox.h:179` `* into out (NUL-terminated, truncated at cap);`
- `js_profile_enable` (function) `include/js_sandbox.h:182` `void js_profile_enable(js_context *ctx);` -- Sampling profiler (FREEDOM_JS_PROFILE=2).
- `js_profile_report` (function) `include/js_sandbox.h:183` `size_t js_profile_report(js_context *ctx, char *out, size_t cap, size_t top_n);`
- `silently` (function) `include/js_sandbox.h:187` `* fails silently (an exception swallowed by a try/catch, a rejected promise nobody awaits) shows * its real first...`
- `js_throws_report` (function) `include/js_sandbox.h:192` `size_t js_throws_report(js_context *ctx, char *out, size_t cap, size_t top_n);`
- `global` (function) `include/js_sandbox.h:197` `* Freebug REPL installs: its shim takes them once and deletes them from the global (like * __netLog), because the...`
- `js_result_free` (function) `include/js_sandbox.h:203` `void js_result_free(js_result *res);` -- Devtools for a TRUSTED page. js_devtools_enable turns the profiler and the throw tracer on when the page loads...
- `js_pump_jobs` (function) `include/js_sandbox.h:211` `int js_pump_jobs(js_context *ctx, int max_jobs);` -- Runs up to max_jobs pending microtasks/jobs (promise reactions queued by the last eval), under the context's current...
- `handle` (function) `include/js_sandbox.h:214` `* as an opaque handle (so this header stays free of backend types), or NULL. * Valid only while ctx is alive....`
- `js_set_current_script` (function) `include/js_sandbox.h:223` `void js_set_current_script(js_context *ctx, const char *src, const char *type);` -- Sets document.currentScript on the global object so external scripts can read their own src / type / data-*...
- `js_world_prepare` (function) `include/js_sandbox.h:244` `int js_world_prepare(js_context *ctx);` -- -- isolated worlds (spec/webext.md 6) --- A world is a realm of this runtime for host code that must not share a...
- `js_world_open` (function) `include/js_sandbox.h:245` `int js_world_open(js_context *ctx, uint32_t key);`
- `js_world_share` (function) `include/js_sandbox.h:248` `int js_world_share(js_context *ctx, uint32_t from, uint32_t to, const char *name);` -- js_world_share: defines, on the global of world `to`, a configurable property `name` holding the * global of world...

## include/js_text.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_dom.c`, `src/js_text.c`
- `jtx_install` (function) `include/js_text.h:8` `int jtx_install(js_context *ctx);` -- /* js_text -- the page-visible TextDecoder and TextEncoder classes (spec/text_codec.md). #ifndef FREEDOM_JS_TEXT_H...

## include/js_trusted.h
Depends on: `include/js_dom.h`, `include/js_sandbox.h`
Imported by: `fuzz/fuzz_js_dom.c`, `src/js_trusted.c`, `src/tab_internal.h`, `tests/test_js_dom.c`
- `null` (function) `include/js_trusted.h:24` `* noopener semantics: it returns null (no cross-window reference, so no same-origin * channel) and only records up...`
- `scripts` (function) `include/js_trusted.h:42` `* scripts (the first geometry table only exists after them). Trusted page only. */ jd_status...`
- `jt_take_opens` (function) `include/js_trusted.h:47` `char *jt_take_opens(js_context *ctx);` -- Drains the recorded window.open targets as "token\turl\n" lines (token 0 = noopener, url * "" = about:blank), or...
- `parent` (function) `include/js_trusted.h:111` `* socket: the object records operations for the parent (jt_take_ws). */ jd_status jt_enable_ws(js_context *ctx);`
- `jt_take_ws` (function) `include/js_trusted.h:117` `size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap);` -- Drains up to cap recorded operations into ops (each data owned; release with jt_ws_ops_free).
- `jt_ws_ops_free` (function) `include/js_trusted.h:118` `void jt_ws_ops_free(jt_ws_op *ops, size_t n);`
- `jt_ws_event` (function) `include/js_trusted.h:123` `int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len);` -- Delivers a socket event from the parent: data enters JS as a VALUE (a string for text, an ArrayBuffer for binary...
- `jt_take_storage` (function) `include/js_trusted.h:135` `int jt_take_storage(js_context *ctx, char **out, size_t *len);` -- When the store changed since the last call, returns 1 with an owned snapshot of * the whole store in *out (length...
- `realm` (function) `include/js_trusted.h:138` `* runs in its own realm (js_install_realms) of this context's runtime, inside the * same confined process and...`

## include/js_url.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_dom.c`, `src/js_url.c`
- `ju_install` (function) `include/js_url.h:8` `int ju_install(js_context *ctx);` -- /* js_url -- the page-visible URL and URLSearchParams classes (spec/url_whatwg.md). #ifndef FREEDOM_JS_URL_H #define...

## include/js_wasm.h
Depends on: `include/js_dom.h`
Imported by: `src/js_wasm.c`, `src/tab_internal.h`
- `page` (function) `include/js_wasm.h:12` `* Installed for a trusted page (allow.conf AND js.conf) only, before the page's scripts. */ /* Installs...`

## include/js_web.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_dom.c`, `src/js_trusted.c`, `src/js_web.c`, `src/tab_internal.h`
- `jwb_install` (function) `include/js_web.h:22` `int jwb_install(js_context *ctx);` -- #ifndef FREEDOM_JS_WEB_H #define FREEDOM_JS_WEB_H #ifdef __cplusplus #error "C only" #endif #include "js_sandbox.h"...
- `jwb_install_page` (function) `include/js_web.h:24` `int jwb_install_page(js_context *ctx);` -- #define FREEDOM_JS_WEB_H #ifdef __cplusplus #error "C only" #endif #include "js_sandbox.h" /* Most bytes one chunk...
- `jwb_install_workers` (function) `include/js_web.h:26` `int jwb_install_workers(js_context *ctx);` -- #ifdef __cplusplus #error "C only" #endif #include "js_sandbox.h" /* Most bytes one chunk may inflate to before the...
- `jwb_no_network` (function) `include/js_web.h:28` `int jwb_no_network(js_context *ctx);` -- #endif #include "js_sandbox.h" /* Most bytes one chunk may inflate to before the stream errors. #define...

## include/js_webauthn.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_webauthn.c`, `src/tab_child.c`, `tests/test_js_dom.c`
- `jwa_install` (function) `include/js_webauthn.h:13` `int jwa_install(js_context *ctx);` -- Defines Credential, PublicKeyCredential and the authenticator responses, and replaces the * CredentialsContainer...

## include/json_lite.h
Imported by: `fuzz/fuzz_ext_api.c`, `fuzz/fuzz_ext_inject.c`, `fuzz/fuzz_json_lite.c`, `fuzz/fuzz_web_request.c`, `include/dnr_redirect.h`, `include/ext_action.h`, `include/ext_menu.h`, `src/dnr.c`, `src/ext_api.c`, `src/ext_inject.c`, `src/ext_install.c`, `src/json_lite.c`, `src/tab_child_css.c`, `src/tab_child_js.c`, `src/web_request.c`, `src/webext.c`, `src/webext_store.c`, `tests/test_json_lite.c`, `tests/test_web_request.c`
- `jsl_parse` (function) `include/json_lite.h:35` `jsl_doc *jsl_parse(const char *text, size_t len, unsigned flags);` -- Parses one JSON value (surrounding whitespace allowed, nothing else).
- `jsl_root` (function) `include/json_lite.h:38` `int jsl_root(const jsl_doc *d);` -- Parses one JSON value (surrounding whitespace allowed, nothing else).
- `jsl_str` (function) `include/json_lite.h:44` `const char *jsl_str(const jsl_doc *d, int node, size_t *len);` -- Parses one JSON value (surrounding whitespace allowed, nothing else).
- `jsl_num` (function) `include/json_lite.h:47` `double jsl_num(const jsl_doc *d, int node);` -- Parses one JSON value (surrounding whitespace allowed, nothing else).
- `jsl_len` (function) `include/json_lite.h:50` `size_t jsl_len(const jsl_doc *d, int node);` -- /* The root node (always 0 for a parsed document); -1 for NULL. int jsl_root(const jsl_doc *d); /* Type of node...
- `jsl_at` (function) `include/json_lite.h:53` `int jsl_at(const jsl_doc *d, int node, size_t i);` -- /* Type of node; JSL_NULL for an invalid node. jsl_type jsl_type_of(const jsl_doc *d, int node); /* String value...
- `jsl_first` (function) `include/json_lite.h:57` `int jsl_first(const jsl_doc *d, int node);` -- O(1) iteration over an array's elements / an object's member values: the first child of * node and the sibling after...
- `jsl_next` (function) `include/json_lite.h:58` `int jsl_next(const jsl_doc *d, int child);`
- `jsl_key_at` (function) `include/json_lite.h:61` `const char *jsl_key_at(const jsl_doc *d, int node, size_t i, size_t *len);` -- O(1) iteration over an array's elements / an object's member values: the first child of * node and the sibling after...
- `jsl_key_of` (function) `include/json_lite.h:65` `const char *jsl_key_of(const jsl_doc *d, int child, size_t *len);` -- The member KEY of child (an object member value from jsl_first/jsl_next), O(1); NULL if child * is not an object member.
- `jsl_get` (function) `include/json_lite.h:68` `int jsl_get(const jsl_doc *d, int node, const char *key);` -- The member KEY of child (an object member value from jsl_first/jsl_next), O(1); NULL if child * is not an object...
- `jsl_get_str` (function) `include/json_lite.h:71` `const char *jsl_get_str(const jsl_doc *d, int node, const char *key);` -- The member KEY of child (an object member value from jsl_first/jsl_next), O(1); NULL if child * is not an object...
- `expression` (function) `include/json_lite.h:74` `* escaped so the text is also a valid JavaScript expression (U+2028/2029 escaped, '<' * escaped as <). NULL on OOM...`
- `jsl_quote` (function) `include/json_lite.h:80` `char *jsl_quote(const char *s, size_t n, size_t *len);` -- s[0..n) as one JSON string literal, quotes included, with jsl_write's escaping (malloc'd, * NUL-terminated).
- `jsl_free` (function) `include/json_lite.h:83` `void jsl_free(jsl_doc *d);` -- s[0..n) as one JSON string literal, quotes included, with jsl_write's escaping (malloc'd, * NUL-terminated).

## include/line_break.h
Imported by: `fuzz/fuzz_line_break.c`, `gui/bui_window.h`, `src/line_break.c`, `tests/test_line_break.c`
- `lbk_init` (function) `include/line_break.h:25` `void lbk_init(lbk_iter *it, const char *s, size_t n, int keep_all);` -- #include <stddef.h> #include <stdint.h> typedef struct lbk_iter { const char *s; size_t      n, pos;      /* text...
- `lbk_next` (function) `include/line_break.h:29` `size_t lbk_next(lbk_iter *it);` -- Byte offset of the next opportunity: strictly growing, on a code point boundary, n at the * end of the text and ever...
- `lbk_between` (function) `include/line_break.h:33` `int lbk_between(const char *a, size_t na, const char *b, size_t nb, int keep_all);` -- 1 when a line may break between the end of a and the start of b, two pieces of one word that * different inline...
- `lbk_last` (function) `include/line_break.h:36` `size_t lbk_last(const char *s, size_t n, int keep_all);` -- 1 when a line may break between the end of a and the start of b, two pieces of one word that * different inline...
- `lbk_soft_hyphen` (function) `include/line_break.h:39` `int lbk_soft_hyphen(const char *s, size_t cut);` -- 1 when a line may break between the end of a and the start of b, two pieces of one word that * different inline...

## include/link_nav.h
Imported by: `fuzz/fuzz_link_preview.c`, `fuzz/fuzz_url.c`, `gui/bui_window.h`, `src/frame_host.c`, `src/freedom.c`, `src/link_nav.c`, `src/link_preview.c`, `src/page_load.c`, `src/tab_internal.h`, `tests/test_link_nav.c`
- `dropped` (function) `include/link_nav.h:36` `* A longer fragment is dropped (stored as "");`
- `ln_block_reason_text` (function) `include/link_nav.h:85` `const char *ln_block_reason_text(ln_block_reason reason);` -- Stable, short English notice for a block reason (e.g. for a UI toast or agent * output).

## include/link_sheets.h
Imported by: `src/link_sheets.c`, `src/tab_child_css.c`, `src/tab_internal.h`, `tests/test_link_sheets.c`
- `lks_new` (function) `include/link_sheets.h:49` `lks_set *lks_new(void);`
- `lks_free` (function) `include/link_sheets.h:50` `void lks_free(lks_set *s);`
- `lks_sync` (function) `include/link_sheets.h:55` `int lks_sync(lks_set *s, const lks_item *items, size_t n);` -- Makes the set describe exactly items[0,n), in that order: an entry with the same node, url and kind keeps its id...
- `lks_count` (function) `include/link_sheets.h:58` `size_t lks_count(const lks_set *s);` -- Makes the set describe exactly items[0,n), in that order: an entry with the same node, url and kind keeps its id...
- `lks_at` (function) `include/link_sheets.h:59` `const lks_entry *lks_at(const lks_set *s, size_t i);`
- `lks_take_new` (function) `include/link_sheets.h:62` `const lks_entry *lks_take_new(lks_set *s);` -- Makes the set describe exactly items[0,n), in that order: an entry with the same node, url and kind keeps its id...
- `lks_deliver` (function) `include/link_sheets.h:66` `int lks_deliver(lks_set *s, uint32_t id, const char *text, size_t len);` -- The reply of entry id: text[0,len) copied and READY, or FAILED when text is NULL.
- `lks_keep_source` (function) `include/link_sheets.h:69` `int lks_keep_source(lks_set *s, uint32_t id, const char *src, size_t len);` -- The reply of entry id: text[0,len) copied and READY, or FAILED when text is NULL.
- `lks_replace` (function) `include/link_sheets.h:72` `int lks_replace(lks_set *s, uint32_t id, const char *text, size_t len);` -- The reply of entry id: text[0,len) copied and READY, or FAILED when text is NULL.
- `lks_applies` (function) `include/link_sheets.h:75` `int lks_applies(const lks_entry *e);` -- The reply of entry id: text[0,len) copied and READY, or FAILED when text is NULL.

## include/load_status.h
Imported by: `fuzz/fuzz_ext_prompt.c`, `gui/bui_window.h`, `src/load_status.c`, `tests/test_load_status.c`
- `lds_step` (function) `include/load_status.h:34` `double lds_step(lds_state *st, uint64_t nav, lds_phase phase, int64_t now, int64_t total, uint64_t t_ms);` -- Advances st to what navigation nav (0: none is loading) shows at t_ms; returns the fraction in * [0, 1]. now/total...
- `lds_alpha` (function) `include/load_status.h:37` `double lds_alpha(const lds_state *st, uint64_t t_ms);` -- Advances st to what navigation nav (0: none is loading) shows at t_ms; returns the fraction in * [0, 1]. now/total...
- `lds_text` (function) `include/load_status.h:40` `size_t lds_text(lds_phase phase, const char *url, int64_t now, char *out, size_t cap);` -- Advances st to what navigation nav (0: none is loading) shows at t_ms; returns the fraction in * [0, 1]. now/total...

## include/local_store.h
Imported by: `include/disk_store.h`, `include/ext_persist.h`, `include/http_cache.h`, `include/pq_seal.h`, `include/profile.h`, `src/disk_store.c`, `src/local_store.c`, `tests/test_disk_store.c`, `tests/test_local_store.c`
- `ls_free` (function) `include/local_store.h:80` `void ls_free(uint8_t *buf, size_t len);` -- Passphrase variant: generates a random salt, derives the key with Argon2id, * and stores the salt in the container...

## include/mask_cache.h
Imported by: `fuzz/fuzz_mask_cache.c`, `gui/bui_window.h`, `src/mask_cache.c`, `tests/test_mask_cache.c`
- `mkc_new` (function) `include/mask_cache.h:29` `mkc_cache *mkc_new(size_t byte_budget, size_t max_entries);` -- A cache holding at most byte_budget bytes of mask buffers in at most max_entries masks. * NULL when either bound is...
- `mkc_free` (function) `include/mask_cache.h:32` `void mkc_free(mkc_cache *c);` -- A cache holding at most byte_budget bytes of mask buffers in at most max_entries masks. * NULL when either bound is...
- `mkc_clear` (function) `include/mask_cache.h:35` `void mkc_clear(mkc_cache *c);` -- A cache holding at most byte_budget bytes of mask buffers in at most max_entries masks. * NULL when either bound is...
- `mkc_get` (function) `include/mask_cache.h:39` `const unsigned char *mkc_get(mkc_cache *c, const mkc_key *k, int *stride);` -- The buffer retained for k (stride bytes per row) and makes it the most recent, or NULL. * Valid until the next...
- `mkc_put` (function) `include/mask_cache.h:45` `unsigned char *mkc_put(mkc_cache *c, const mkc_key *k, int stride);` -- Reserves a zeroed buffer of stride * k->h bytes owned by the cache for k (replacing any entry for k), evicting...
- `mkc_bytes` (function) `include/mask_cache.h:48` `size_t mkc_bytes(const mkc_cache *c);` -- Reserves a zeroed buffer of stride * k->h bytes owned by the cache for k (replacing any entry for k), evicting...
- `mkc_count` (function) `include/mask_cache.h:49` `size_t mkc_count(const mkc_cache *c);`

## include/media_convert.h
Imported by: `fuzz/fuzz_media_convert.c`, `src/media_convert.c`, `src/media_decoder.c`, `tests/test_media_convert.c`
- `mcv_video_bytes` (function) `include/media_convert.h:22` `size_t mcv_video_bytes(int w, int h);` -- Bytes `dst` must hold for mcv_video: aligned rows plus a tail libswscale may scribble on. * 0 when a dimension is...
- `mcv_video` (function) `include/media_convert.h:26` `int mcv_video(struct SwsContext **sws, const AVFrame *f, uint8_t *dst, int w, int h);` -- Writes `f` scaled to w x h as tightly packed BGRA at the start of `dst` (mcv_video_bytes(w,h) * bytes). *sws is the...
- `mcv_pcm_bytes` (function) `include/media_convert.h:29` `size_t mcv_pcm_bytes(int samples, int channels);` -- Writes `f` scaled to w x h as tightly packed BGRA at the start of `dst` (mcv_video_bytes(w,h) * bytes). *sws is the...
- `mcv_audio` (function) `include/media_convert.h:33` `void mcv_audio(const AVFrame *f, uint8_t *dst, int channels);` -- Fills mcv_pcm_bytes(f->nb_samples, channels) bytes.

## include/media_decoder.h
Imported by: `gui/bui_window.h`, `src/freedom.c`, `src/media_decoder.c`, `src/media_frames_run.c`, `src/mse_player.c`, `tests/test_media_decoder.c`, `tests/test_media_frames.c`
- `md_pace_due_ms` (function) `include/media_decoder.h:82` `static inline uint64_t md_pace_due_ms(md_pacer *p, uint64_t now_ms,
                             ...` -- Returns the wall-clock instant (ms) at which the frame carrying pts_us is due for display.
- `media_decoder_run` (function) `include/media_decoder.h:102` `void media_decoder_run(int out_fd, int cmd_fd);` -- Entry point for the decoder child process.
- `media_decoder_spawn` (function) `include/media_decoder.h:107` `int media_decoder_spawn(pid_t *pid, int *out_fd, int *cmd_fd);` -- Spawns a media decoder child via fork+exec.

## include/media_frames.h
Imported by: `fuzz/fuzz_media_frames.c`, `gui/bui_window.h`, `include/js_media.h`, `src/media_frames.c`, `src/media_frames_run.c`, `src/tab_internal.h`, `tests/test_frame_host.c`, `tests/test_media_frames.c`, `tests/test_tab.c`
- `mf_init` (function) `include/media_frames.h:38` `void mf_init(mf_set *s);`
- `mf_free` (function) `include/media_frames.h:40` `void mf_free(mf_set *s);` -- typedef struct mf_frame { int64_t  pts_us; uint32_t w, h; uint8_t *argb; } mf_frame; typedef struct mf_set {...
- `mf_admit` (function) `include/media_frames.h:45` `int mf_admit(const mf_set *s, int64_t pts_us, uint32_t w, uint32_t h);` -- 1 = keep a w x h frame at pts_us, 0 = skip it (too soon after the last kept frame, or the set is full), -1 = invalid...
- `mf_push` (function) `include/media_frames.h:49` `int mf_push(mf_set *s, int64_t pts_us, uint32_t w, uint32_t h, uint8_t *argb);` -- Appends a frame mf_admit returned 1 for, taking ownership of argb (w*h*4 bytes).
- `mf_at` (function) `include/media_frames.h:53` `int mf_at(const mf_set *s, int64_t t_us);` -- The frame to show at t_us: the last one with pts <= t_us, the first when t_us precedes all; * -1 when empty.
- `mf_write` (function) `include/media_frames.h:57` `int mf_write(mf_io_fn wr, void *ctx, const mf_set *s);`
- `mf_read` (function) `include/media_frames.h:60` `int mf_read(mf_io_fn rd, void *ctx, mf_set *out);` -- Reads and validates (every frame must pass mf_admit against the frames before it).
- `mf_decode_media` (function) `include/media_frames.h:64` `int mf_decode_media(const uint8_t *bytes, size_t len, mf_set *out);` -- Decodes the media bytes in a fresh isolated decoder process (media_decoder_spawn), keeping * frames by mf_admit...

## include/motion.h
Depends on: `include/css_motion.h`
Imported by: `fuzz/fuzz_motion.c`, `include/render_doc.h`, `src/motion.c`, `src/tab_internal.h`, `tests/test_motion.c`
- `mo_new` (function) `include/motion.h:22` `mo_state *mo_new(void);`
- `mo_free` (function) `include/motion.h:23` `void mo_free(mo_state *s);`
- `mo_reset` (function) `include/motion.h:25` `void mo_reset(mo_state *s);` -- #endif #include "css_motion.h" typedef struct mo_state mo_state; /* Events to fire after_ms from now.
- `mo_update` (function) `include/motion.h:29` `int mo_update(mo_state *s, const cmo_table *t, double now, mo_event_fn fn, void *user);` -- The document as derived now.
- `mo_frame` (function) `include/motion.h:31` `int mo_frame(mo_state *s, double now);` -- The document as derived now.
- `mo_get` (function) `include/motion.h:33` `const cmo_vals *mo_get(const mo_state *s, int32_t node);` -- The document as derived now.


Next: [API_p11.md](API_p11.md)
