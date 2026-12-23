# API (page 9 of 26)
Previous: [API_p8.md](API_p8.md)

## include/dnr_regex.h
Imported by: `fuzz/fuzz_dnr_regex.c`, `include/dnr_redirect.h`, `src/dnr.c`, `src/dnr_regex.c`, `src/ext_api.c`, `tests/test_dnr_regex.c`
- `drx_groups` (function) `include/dnr_regex.h:38` `int drx_groups(const drx *r);` -- DRX_OK = 0, DRX_ERR_SYNTAX,   /* outside the accepted subset (isRegexSupported: syntaxError) DRX_ERR_MEMORY    /*...
- `drx_match` (function) `include/dnr_regex.h:42` `int drx_match(const drx *r, const char *text, size_t len, size_t cap[DRX_CAPS]);` -- The leftmost match and its groups, preferring earlier alternatives as RE2 does.
- `drx_search` (function) `include/dnr_regex.h:45` `int drx_search(const drx *r, const char *text, size_t len);` -- The leftmost match and its groups, preferring earlier alternatives as RE2 does.
- `drx_search_slow` (function) `include/dnr_regex.h:50` `int drx_search_slow(const drx *r, const char *text, size_t len, size_t *at);` -- Reference search by backtracking over the parsed tree (the fuzz oracle): 1, 0, or -1 when its step budget ran out....
- `drx_free` (function) `include/dnr_regex.h:52` `void drx_free(drx *r);`

## include/doc_title.h
Imported by: `fuzz/fuzz_doc_title.c`, `gui/bui_window.h`, `src/doc_title.c`, `tests/test_doc_title.c`
- `dt_scan` (function) `include/doc_title.h:20` `int dt_scan(const char *html, size_t len, char *out, size_t cap);` -- Writes the text of the document's first <title> into out (NUL-terminated, valid UTF-8, whitespace collapsed and...

## include/dom.h
Depends on: `include/html_parse.h`
Imported by: `fuzz/fuzz_anchor.c`, `fuzz/fuzz_dom.c`, `fuzz/fuzz_js_dom.c`, `include/anchor.h`, `include/box_hit.h`, `include/hit_stack.h`, `include/js_dom.h`, `include/js_geom.h`, `include/page_view.h`, `src/dom.c`, `src/html_parse.c`, `src/js_dom.c`, `src/js_dom_internal.h`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_named.c`, `src/page_view_internal.h`, `src/tab_internal.h`, `tests/test_anchor.c`, `tests/test_dom.c`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_event_target.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`, `tests/test_page_view.c`
- `dom_free` (function) `include/dom.h:48` `void dom_free(dom_index *idx);` -- Builds the index over an already-parsed document. doc must outlive *out. doc == NULL / out == NULL =>...
- `dom_node_count` (function) `include/dom.h:51` `size_t dom_node_count(const dom_index *idx);` -- Builds the index over an already-parsed document. doc must outlive *out. doc == NULL / out == NULL =>...
- `tree` (function) `include/dom.h:59` `* tree (the index only grows, so a node a script removed is still registered and must not be * found);`
- `dom_is_connected` (function) `include/dom.h:67` `int dom_is_connected(const dom_index *idx, dom_node_id node);` -- Nonzero iff node is a valid element that is IN the document tree (a node a script * detached stays indexed but is...
- `count` (function) `include/dom.h:70` `* match count (which may exceed cap, so the caller can size a buffer). */ /* getElementsByTagName: the elements IN...`
- `dom_get_by_tag` (function) `include/dom.h:75` `size_t dom_get_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap);`
- `dom_get_by_class` (function) `include/dom.h:77` `size_t dom_get_by_class(const dom_index *idx, const char *cls, dom_node_id *out, size_t cap);`
- `element` (function) `include/dom.h:108` `* every custom element (Reddit's login sent each field twice). The engine's own walks keep the * piercing variants...`
- `dom_tree_query_selector_all` (function) `include/dom.h:111` `size_t dom_tree_query_selector_all(const dom_index *idx, dom_node_id root, const char *selector, dom_node_id *out...`
- `dom_in_shadow_tree` (function) `include/dom.h:115` `int dom_in_shadow_tree(const dom_index *idx, dom_node_id node);` -- The same, within root's own TREE (DOM 4.2.6 "descendant"): never past a shadow root's top-level node below root...
- `dom_matches` (function) `include/dom.h:118` `int dom_matches(const dom_index *idx, dom_node_id node, const char *selector);` -- The same, within root's own TREE (DOM 4.2.6 "descendant"): never past a shadow root's top-level node below root...
- `dom_document_position` (function) `include/dom.h:128` `size_t dom_document_position(const dom_index *idx, dom_node_id node);` -- Nearest element at or above node matching the selector list, or DOM_NODE_NONE * (Element.closest). dom_node_id...
- `dom_precedes` (function) `include/dom.h:131` `int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b);` -- Nearest element at or above node matching the selector list, or DOM_NODE_NONE * (Element.closest). dom_node_id...
- `dom_tag_name` (function) `include/dom.h:145` `const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len);` -- int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b); /* Node at the given document-order position...
- `dom_get_attribute` (function) `include/dom.h:148` `const char *dom_get_attribute(const dom_index *idx, dom_node_id node, const char *name, size_t *len);` -- dom_node_id dom_node_at(const dom_index *idx, size_t position); /* --- navigation (element-only; DOM_NODE_NONE at...
- `dom_attribute_names` (function) `include/dom.h:155` `size_t dom_attribute_names(const dom_index *idx, dom_node_id node, const char **names, size_t *lens, size_t cap);` -- Qualified names of node's attributes, in document order, written to names[] (borrowed, valid while idx/doc are...
- `document` (function) `include/dom.h:161` `* repeated reads never grow the document (spec/dom.md 12). Copy it to keep it. */ const char...`
- `dom_document_title` (function) `include/dom.h:165` `const char *dom_document_title(const dom_index *idx, size_t *len);` -- Concatenated text content of node's subtree, or NULL. *len (optional) excludes the NUL.
- `valid` (function) `include/dom.h:170` `* detached node stays valid (it just becomes unreachable from the root and is no * longer rendered). These never...`
- `DOM` (function) `include/dom.h:181` `* DOM (a <canvas>'s pixels, spec/js_canvas.md 3), so the next derivation must not be skipped. */ void...`
- `dom_set_sheet_off` (function) `include/dom.h:186` `void dom_set_sheet_off(dom_index *idx, dom_node_id node, int off);` -- The sheet of <style>/<link> node is out of the cascade by script (`sheet.disabled`).
- `dom_sheet_off` (function) `include/dom.h:187` `int dom_sheet_off(const dom_index *idx, dom_node_id node);`
- `dom_set_focus` (function) `include/dom.h:191` `void dom_set_focus(dom_index *idx, dom_node_id node, int visible);` -- Records node as the focused element the :focus* pseudo-classes match (DOM_NODE_NONE: none); * visible...
- `dom_set_shadow_top` (function) `include/dom.h:195` `void dom_set_shadow_top(dom_index *idx, dom_node_id node, int on);` -- node is (on) or stops being a direct child of its parent's shadow root (spec/flat_tree.md).
- `cycle` (function) `include/dom.h:217` `* Rejects a cycle (child being an ancestor of parent). Invalid handle / self / cycle * => DOM_ERR_NULL_ARG. */...`
- `parent` (function) `include/dom.h:244` `* child of parent (for the *_REF places) or an invalid handle => DOM_ERR_NULL_ARG. */ dom_status...`
- `dom_node_kind` (function) `include/dom.h:269` `int dom_node_kind(const dom_index *idx, dom_node_id node);` -- -- text and comment nodes (spec/dom.md 9) --- Character-data nodes get LAZY handles in the same arena: registered...
- `dom_tree_child_count` (function) `include/dom.h:284` `uint32_t dom_tree_child_count(dom_index *idx, dom_node_id node, int elements);`
- `dom_tree_text_content` (function) `include/dom.h:286` `const char *dom_tree_text_content(dom_index *idx, dom_node_id node, size_t *len);` -- The same navigation inside the node's own tree (spec/js_dom.md 7k.3): a shadow root's top-level nodes, mirrored...
- `index` (function) `include/dom.h:295` `* stays valid in the index (not freed). Invalid handle / not-a-child => DOM_ERR_NULL_ARG. */ dom_status...`
- `length` (function) `include/dom.h:320` `* length (no children => an owned empty string). Uses a chain of fixed-size * blocks internally so there is no hard...`
- `process` (function) `include/dom.h:327` `* modules in the same process (style resolution). NULL for a bad or non-element * handle. Valid until the next...`
- `sight` (function) `include/dom.h:332` `* first sight (an innerHTML subtree has no handles until something asks). Registration * is not a tree change...`

## include/dom_debug.h
Depends on: `include/render_doc.h`
Imported by: `fuzz/fuzz_dom_debug.c`, `gui/browser_ui.c`, `src/dom_debug.c`, `src/freedom.c`, `tests/test_dom_debug.c`
- `dd_format` (function) `include/dom_debug.h:36` `size_t dd_format(const rd_doc *doc, char *out, size_t cap);` -- Formats doc into out[0..cap) as a NUL-terminated, line-oriented dump (see the spec for the stable format).
- `dd_format_css` (function) `include/dom_debug.h:41` `size_t dd_format_css(const rd_doc *doc, char *out, size_t cap);` -- CSS inspector: dumps every block with its FULL resolved css_style fields as a compact property list.

## include/download.h
Imported by: `fuzz/fuzz_download.c`, `gui/bui_window.h`, `src/download.c`, `src/freedom.c`, `tests/test_download.c`
- `dl_should_download` (function) `include/download.h:43` `int dl_should_download(const char *content_type, const char *content_disposition);` -- 1 if the response should be saved (attachment, or a non-renderable media type), 0 if it should be rendered.
- `dl_is_text` (function) `include/download.h:47` `int dl_is_text(const char *content_type);` -- 1 when a document of this type is text to be read, not markup to be parsed: text/plain, JSON, XML, * scripts, style...
- `dl_is_text_path` (function) `include/download.h:50` `int dl_is_text_path(const char *path);` -- 1 when a document of this type is text to be read, not markup to be parsed: text/plain, JSON, XML, * scripts, style...
- `dl_text_page` (function) `include/download.h:54` `char *dl_text_page(const char *body, size_t len, const char *title, size_t *out_len);` -- The page that shows such a document: body escaped inside a <pre>, titled title (NULL = none), so * nothing in it is...
- `dl_image_page` (function) `include/download.h:59` `char *dl_image_page(const char *body, size_t len, const char *content_type, const char *path, size_t *out_len);` -- The page that shows one image: content_type (or, when it is NULL, the extension of path) names an image Freedom...
- `dl_is_image_page` (function) `include/download.h:64` `int dl_is_image_page(const char *html, size_t len);` -- 1 when html is exactly what dl_image_page makes: a page whose whole content is one image already inside it.
- `dl_original` (function) `include/download.h:68` `char *dl_original(const char *html, size_t len, char *type, size_t type_cap, size_t *out_len);` -- The bytes a page made by dl_text_page or dl_image_page was made from, for saving, with their type in * type.
- `literal` (function) `include/download.h:72` `* a static string literal (never freed). */ const char *dl_ext_for_type(const char *content_type);`
- `DL_ERR_OVERFLOW` (function) `include/download.h:81` `* DL_ERR_OVERFLOW (out left empty). url/content_disposition NULL => absent. */ dl_status dl_pick_name(const char...`
- `basename` (function) `include/download.h:86` `* sanitized basename (a name still containing '/' is rejected => DL_ERR_OVERFLOW, * so the path can never escape...`

## include/exact_key.h
Imported by: `fuzz/fuzz_exact_key.c`, `gui/bui_window.h`, `src/exact_key.c`, `tests/test_exact_key.c`
- `ek_init` (function) `include/exact_key.h:24` `void ek_init(ek_key *k);` -- exact_key (ek_) -- a cache key built by OBSERVING every input of what is cached, compared byte for byte...
- `ek_reset` (function) `include/exact_key.h:27` `void ek_reset(ek_key *k);` -- /* Largest key (anti-DoS); a bigger one is marked bad and never equals anything. #define EK_MAX_BYTES ((size_t)1 <<...
- `ek_put` (function) `include/exact_key.h:31` `void ek_put(ek_key *k, const void *p, size_t len);` -- Appends len bytes of p.
- `ek_equal` (function) `include/exact_key.h:34` `int ek_equal(const ek_key *a, const ek_key *b);` -- Appends len bytes of p.
- `ek_swap` (function) `include/exact_key.h:37` `void ek_swap(ek_key *a, ek_key *b);` -- Appends len bytes of p.
- `ek_free` (function) `include/exact_key.h:40` `void ek_free(ek_key *k);` -- Appends len bytes of p.

## include/ext_action.h
Depends on: `include/json_lite.h`
Imported by: `fuzz/fuzz_ext_action.c`, `include/ext_api.h`, `src/ext_action.c`, `tests/test_ext_action.c`
- `xc_new` (function) `include/ext_action.h:35` `xc_action *xc_new(const jsl_doc *d, int root);` -- /* Borrowed until the next call on the action.
- `xc_free` (function) `include/ext_action.h:36` `void xc_free(xc_action *a);`
- `xc_call_tab` (function) `include/ext_action.h:39` `uint32_t xc_call_tab(const char *what, const jsl_doc *d, int args);` -- const char    *badge;      /* "" none uint32_t       badge_bg, badge_fg; int            enabled; const char...
- `xc_call` (function) `include/ext_action.h:43` `int xc_call(xc_action *a, const char *what, const jsl_doc *d, int args, char **json, int *changed, const char **why);` -- Runs action.<what>(args...).
- `xc_view_of` (function) `include/ext_action.h:46` `void xc_view_of(const xc_action *a, uint32_t tab, xc_view *out);` -- Runs action.<what>(args...).
- `xc_tab_load` (function) `include/ext_action.h:49` `void xc_tab_load(xc_action *a, uint32_t tab);` -- Runs action.<what>(args...).
- `xc_tab_reset` (function) `include/ext_action.h:53` `int xc_tab_reset(xc_action *a, uint32_t tab, int gone);` -- tab has its new document: what belonged to the one before ends, what was set during the load * stays; with gone...

## include/ext_api.h
Depends on: `include/ext_action.h`, `include/ext_menu.h`
Imported by: `fuzz/fuzz_ext_api.c`, `gui/bui_window.h`, `src/ext_api.c`, `src/freedom.c`, `src/webext_store.c`, `tests/test_ext_api.c`, `tests/test_ext_host.c`
- `xa_new` (function) `include/ext_api.h:88` `xa_state *xa_new(void);`
- `xa_free` (function) `include/ext_api.h:89` `void xa_free(xa_state *s);`
- `xa_add_ext` (function) `include/ext_api.h:92` `int xa_add_ext(xa_state *s, uint16_t ext, const char *manifest, size_t len);` -- int             loading; const char     *pending;   /* the address being loaded, NULL = url uint64_t        doc...
- `xa_call` (function) `include/ext_api.h:96` `int xa_call(xa_state *s, uint16_t ext, const char *call, size_t len, xa_result *out);` -- Runs one call.
- `xa_result_free` (function) `include/ext_api.h:97` `void xa_result_free(xa_result *r);`
- `xa_set_caller` (function) `include/ext_api.h:102` `void xa_set_caller(xa_state *s, uint32_t tab);` -- The tab the next calls come from, as the trusted parent knows it (tabs.getCurrent); 0 = none (a * background, the...
- `xa_set_next_tab` (function) `include/ext_api.h:105` `void xa_set_next_tab(xa_state *s, uint32_t id);` -- The tab the next calls come from, as the trusted parent knows it (tabs.getCurrent); 0 = none (a * background, the...
- `res` (function) `include/ext_api.h:109` `* the flags in *res (its json is moved into the reply: nothing to free in res). Anything that is * not a call...`
- `xa_may_inject` (function) `include/ext_api.h:117` `int xa_may_inject(const xa_state *s, uint16_t ext, uint32_t uid);` -- 1 when ext may run code in window uid (a tab or frame of the last xa_set_tabs) as it is now: a * host permission...
- `xa_inject_message` (function) `include/ext_api.h:122` `char *xa_inject_message(const xa_result *r, uint64_t id, const char *text, size_t len, const char *meta, size_t...` -- The wire message that makes a window run injection r (spec/ext_inject.md): "i\t<id>\t{...}"; id 0 when no answer is...
- `xa_scripts_manifest` (function) `include/ext_api.h:127` `char *xa_scripts_manifest(const xa_state *s, uint16_t ext, size_t *len);` -- ext's registered content scripts in the manifest's own shape (snake_case keys), as a JSON * array (owned; "[]" when...
- `rules` (function) `include/ext_api.h:130` `* and *rules its dynamic then session rules (JSON array), both malloc'd. 0, or -1 (none set). */ /* The persistent...`
- `xa_storage_restore` (function) `include/ext_api.h:139` `int xa_storage_restore(xa_state *s, uint16_t ext, const uint8_t *img, size_t len);` -- Replaces ext's local and sync areas with an image from xa_storage_dump, after checking ALL of it * (known area, key...
- `xa_set_tabs` (function) `include/ext_api.h:143` `int xa_set_tabs(xa_state *s, const xa_tab *tabs, size_t n);` -- The window's tabs now, for tabs.query/tabs.get.
- `xa_tab_events` (function) `include/ext_api.h:147` `char *xa_tab_events(const xa_state *s, uint16_t ext, size_t *len);` -- What the last xa_set_tabs that returned 1 changed, as the wire message ext's background gets *...
- `xa_action_view` (function) `include/ext_api.h:150` `void xa_action_view(const xa_state *s, uint16_t ext, uint32_t tab, xc_view *out);` -- What the last xa_set_tabs that returned 1 changed, as the wire message ext's background gets *...
- `xa_action_clicked` (function) `include/ext_api.h:154` `char *xa_action_clicked(const xa_state *s, uint16_t ext, uint32_t id, size_t *len);` -- The user pressed ext's toolbar button, which has no popup: action.onClicked(tab) for tab id, as the * same wire message.
- `xa_menu_rows` (function) `include/ext_api.h:157` `size_t xa_menu_rows(const xa_state *s, uint16_t ext, const xu_ctx *c, xu_row *rows, size_t cap);` -- The user pressed ext's toolbar button, which has no popup: action.onClicked(tab) for tab id, as the * same wire message.
- `NULL` (function) `include/ext_api.h:160` `* NULL (gone, disabled). *kept: the change must be stored (xa_storage_dump). */ char *xa_menu_clicked(xa_state *s...`
- `xa_grant_active_tab` (function) `include/ext_api.h:167` `int xa_grant_active_tab(xa_state *s, uint16_t ext, uint32_t id);` -- activeTab (spec/ext_pages.md 7): the user invoked ext's action on tab `id` (a uid of the last xa_set_tabs).
- `xa_net_state` (function) `include/ext_api.h:169` `int xa_net_state(const xa_state *s, uint16_t ext, char **ids, size_t *ids_len, char **rules, size_t *rules_len);`

## include/ext_buf.h
Imported by: `src/ext_action.c`, `src/ext_api.c`, `src/ext_menu.c`
- `xb_put` (function) `include/ext_buf.h:16` `static inline void xb_put(xb *b, const char *s, size_t l)`
- `xb_puts` (function) `include/ext_buf.h:32` `static inline void xb_puts(xb *b, const char *s)`
- `xb_str` (function) `include/ext_buf.h:35` `static inline void xb_str(xb *b, const char *s, size_t l)` -- while (c < b->n + l + 1) c *= 2; char *g = (char *)realloc(b->p, c); if (g == NULL) { b->bad = 1; return; } b->p =...

## include/ext_host.h
Depends on: `include/web_request.h`, `include/webext_store.h`
Imported by: `gui/bui_window.h`, `src/ext_host.c`, `src/freedom.c`, `tests/test_ext_host.c`
- `xh_group_start` (function) `include/ext_host.h:47` `xh_group *xh_group_start(const wxs_store *s, const xh_net *net, int verbose);` -- Starts a host for every extension of s that has a background.
- `xh_group_fd` (function) `include/ext_host.h:50` `int xh_group_fd(const xh_group *g);` -- Starts a host for every extension of s that has a background.
- `xh_group_has` (function) `include/ext_host.h:53` `int xh_group_has(const xh_group *g, uint16_t ext);` -- Starts a host for every extension of s that has a background.
- `xh_group_post` (function) `include/ext_host.h:57` `int xh_group_post(xh_group *g, uint16_t ext, const char *data, size_t len);` -- Queues one wire message for extension ext's background.
- `xh_group_take` (function) `include/ext_host.h:60` `size_t xh_group_take(xh_group *g, xh_out *out, size_t cap);` -- Queues one wire message for extension ext's background.
- `xh_filter_body` (function) `include/ext_host.h:72` `int xh_filter_body(xh_group *g, const wr_request *r, unsigned wait_ms, uint16_t *ext, uint8_t **body, size_t *len);` -- filterResponseData: hands the body of answered request r to every background that asked for it, in install order...
- `xh_gate_set` (function) `include/ext_host.h:85` `void xh_gate_set(xh_gate *t, xh_group *g);` -- define XH_GATE_INIT { PTHREAD_MUTEX_INITIALIZER, PTHREAD_COND_INITIALIZER, NULL, 0, 0 }
- `xh_gate_filter` (function) `include/ext_host.h:89` `int xh_gate_filter(xh_gate *t, const wr_request *r, unsigned wait_ms, uint16_t *ext, uint8_t **body, size_t *len);`
- `xh_group_free` (function) `include/ext_host.h:92` `void xh_group_free(xh_group *g);` -- pthread_mutex_t mu; pthread_cond_t  cv; xh_group       *g; unsigned        users; uint64_t        seq;      /*...

## include/ext_inject.h
Imported by: `fuzz/fuzz_ext_inject.c`, `gui/bui_window.h`, `src/ext_inject.c`, `tests/test_ext_inject.c`
- `xj_new` (function) `include/ext_inject.h:31` `xj_table *xj_new(void);`
- `xj_free` (function) `include/ext_inject.h:32` `void xj_free(xj_table *t);`
- `id` (function) `include/ext_inject.h:35` `* Returns its id (> 0), or 0 when the table is full, OOM or an argument is invalid. */ uint64_t xj_open(xj_table *t...`
- `xj_parse` (function) `include/ext_inject.h:40` `int xj_parse(const char *d, size_t len, uint64_t *id, const char **body, size_t *blen);` -- Opens an injection into n windows (uids nonzero; frames[i] is the frameId reported for each). * Returns its id (>...
- `xj_answer` (function) `include/ext_inject.h:44` `int xj_answer(xj_table *t, uint64_t id, uint32_t uid, uint16_t ext, const char *body, size_t blen, xj_done *out);` -- Window uid answers for ext.
- `xj_gone` (function) `include/ext_inject.h:48` `size_t xj_gone(xj_table *t, uint32_t uid, uint64_t id, xj_done *out, size_t cap);` -- Window uid cannot answer injection id (id 0: any, the window is gone; what it asked is * forgotten too).
- `xj_bg_gone` (function) `include/ext_inject.h:51` `void xj_bg_gone(xj_table *t, uint16_t ext);` -- Window uid cannot answer injection id (id 0: any, the window is gone; what it asked is * forgotten too).
- `xj_live` (function) `include/ext_inject.h:53` `size_t xj_live(const xj_table *t);`
- `xj_done_free` (function) `include/ext_inject.h:54` `void xj_done_free(xj_done *d);`

## include/ext_install.h
Imported by: `fuzz/fuzz_ext_install.c`, `gui/bui_window.h`, `src/ext_install.c`, `tests/test_ext_install.c`
- `xi_offer` (function) `include/ext_install.h:44` `int xi_offer(const char *url, const char *content_type);` -- 1 when the response is a package to offer: a package Content-Type, or a URL path ending in * .xpi/.crx (query and...
- `xi_stem` (function) `include/ext_install.h:51` `int xi_stem(const char *id, char *out, size_t cap);` -- id as the stem of the file its package is kept in (the id of the installed extension): 1, or 0 when * nothing usable...
- `xi_status_text` (function) `include/ext_install.h:54` `const char *xi_status_text(xi_status st);` -- id as the stem of the file its package is kept in (the id of the installed extension): 1, or 0 when * nothing usable...

## include/ext_menu.h
Depends on: `include/json_lite.h`
Imported by: `fuzz/fuzz_ext_menu.c`, `include/ext_api.h`, `include/page_menu.h`, `src/ext_api.c`, `src/ext_menu.c`, `tests/test_ext_menu.c`
- `xu_new` (function) `include/ext_menu.h:43` `xu_menu *xu_new(void);`
- `xu_free` (function) `include/ext_menu.h:44` `void xu_free(xu_menu *m);`
- `xu_clear` (function) `include/ext_menu.h:45` `void xu_clear(xu_menu *m);`
- `xu_create` (function) `include/ext_menu.h:48` `int xu_create(xu_menu *m, const jsl_doc *d, int props, const char **why);` -- typedef struct xu_row { char    label[XU_LABEL_MAX]; char    id[XU_ID_MAX];      /* for xu_click xu_type type; int...
- `xu_update` (function) `include/ext_menu.h:49` `int xu_update(xu_menu *m, const jsl_doc *d, int id, int props, const char **why);`
- `xu_remove` (function) `include/ext_menu.h:50` `int xu_remove(xu_menu *m, const jsl_doc *d, int id, const char **why);`
- `xu_rows` (function) `include/ext_menu.h:53` `size_t xu_rows(const xu_menu *m, const xu_ctx *c, xu_row *rows, size_t cap);` -- int     depth, checked, enabled; int     group;              /* a parent: it opens nothing and is not chosen }...
- `xu_click` (function) `include/ext_menu.h:57` `char *xu_click(xu_menu *m, const char *id, const xu_ctx *c);` -- The user chose id: its new state, and the `info` object as JSON (owned).
- `xu_dump` (function) `include/ext_menu.h:60` `char *xu_dump(const xu_menu *m);` -- The user chose id: its new state, and the `info` object as JSON (owned).
- `xu_restore` (function) `include/ext_menu.h:61` `xu_menu *xu_restore(const char *json, size_t len);`

## include/ext_msg.h
Imported by: `fuzz/fuzz_ext_msg.c`, `gui/bui_window.h`, `src/ext_msg.c`, `tests/test_ext_msg.c`, `tests/test_webext.c`
- `xm_parse` (function) `include/ext_msg.h:33` `int xm_parse(const char *d, size_t len, xm_parsed *out);` -- 0 and *out for a well-formed message, -1 otherwise (unknown kind, bad or oversized id, * missing separators, empty...
- `xm_format` (function) `include/ext_msg.h:37` `size_t xm_format(char kind, uint64_t n, const char *json, size_t jl, char *out, size_t cap);` -- Writes "<kind>\t<n>\t" + json[0..jl) into out (cap bytes, NUL added). * Returns the length, or 0 when it does not...
- `xm_init` (function) `include/ext_msg.h:69` `void xm_init(xm_router *x);`
- `xm_open` (function) `include/ext_msg.h:73` `uint64_t xm_open(xm_router *x, xm_dir dir, uint32_t from_uid, uint32_t to_uid, uint64_t local, uint16_t ext);` -- Opens a request and returns its parent id (> 0), or 0 when the table is full or an * argument is invalid (a to-tab...
- `xm_close` (function) `include/ext_msg.h:79` `int xm_close(xm_router *x, uint64_t id, uint32_t replier_uid, uint16_t ext, xm_req *out);` -- Closes request id when `replier_uid` (XM_BG_UID for a background) answering for extension `ext` is exactly the one...
- `out` (function) `include/ext_msg.h:82` `* answer is closed and copied to out (up to cap) so the asker can be told, and every port it * held is closed and...`
- `xm_bg_gone` (function) `include/ext_msg.h:87` `size_t xm_bg_gone(xm_router *x, uint16_t ext, xm_req *out, size_t cap);` -- Window uid is gone: every request it asked is closed silently, every request it had to answer is closed and copied...
- `xm_live` (function) `include/ext_msg.h:89` `size_t xm_live(const xm_router *x);`
- `xm_ports_live` (function) `include/ext_msg.h:90` `size_t xm_ports_live(const xm_router *x);`
- `xm_from_window` (function) `include/ext_msg.h:116` `int xm_from_window(xm_router *x, const xm_sender *s, uint16_t ext, const char *d, size_t len, xm_delivery *out);` -- A content script of extension ext in window s spoke (`d`, `len` = one wire message).
- `xm_from_bg` (function) `include/ext_msg.h:120` `int xm_from_bg(xm_router *x, uint16_t ext, const char *d, size_t len, xm_delivery *out);` -- A content script of extension ext in window s spoke (`d`, `len` = one wire message).
- `xm_notice` (function) `include/ext_msg.h:124` `int xm_notice(const xm_req *q, xm_delivery *out);` -- The notice for what xm_gone/xm_bg_gone closed: "x" (no answer) to whoever asked a request, * "d" (disconnect) to the...
- `xm_delivery_free` (function) `include/ext_msg.h:126` `void xm_delivery_free(xm_delivery *d);`

## include/ext_persist.h
Depends on: `include/local_store.h`
Imported by: `gui/bui_ext.c`, `src/ext_persist.c`, `tests/test_ext_persist.c`
- `xp_file_name` (function) `include/ext_persist.h:33` `int xp_file_name(const uint8_t key[LS_KEY_LEN], const char *ext_id, char out[XP_NAME_LEN + 1]);` -- #define XP_DIR        "extdata" #define XP_NAME_LEN   64u                       /* hex of a SHA-256 MAC #define...
- `xp_free` (function) `include/ext_persist.h:43` `void xp_free(uint8_t *buf, size_t len);`

## include/ext_prompt.h
Depends on: `include/chrome_layout.h`
Imported by: `fuzz/fuzz_ext_prompt.c`, `gui/bui_addons.c`, `src/ext_prompt.c`, `tests/test_ext_prompt.c`
- `xpr_build` (function) `include/ext_prompt.h:67` `int xpr_build(const xpr_in *in, double win_w, double win_h, double anchor_x, double top, xpr_measure measure, void...` -- Lays the panel out under y = top, at anchor_x when it fits.
- `xpr_hit` (function) `include/ext_prompt.h:70` `int xpr_hit(const xpr_panel *p, double x, double y);`
- `xpr_armed` (function) `include/ext_prompt.h:73` `int xpr_armed(uint64_t shown_ms, uint64_t now_ms);` -- Lays the panel out under y = top, at anchor_x when it fits.
- `xpr_permission_text` (function) `include/ext_prompt.h:77` `size_t xpr_permission_text(const char *p, size_t n, char *out, size_t cap);` -- What permission p lets an extension do, in Firefox's words, into out.

## include/fb_cmdline.h
Imported by: `fuzz/fuzz_fb_cmdline.c`, `gui/bui_window.h`, `src/fb_cmdline.c`, `tests/test_fb_cmdline.c`, `tests/test_js_dom.c`
- `fbc_history_init` (function) `include/fb_cmdline.h:27` `void fbc_history_init(fbc_history *h);`
- `fbc_history_free` (function) `include/fb_cmdline.h:28` `void fbc_history_free(fbc_history *h);`
- `fbc_history_push` (function) `include/fb_cmdline.h:31` `int fbc_history_push(fbc_history *h, const char *text, size_t len);` -- #define FBC_BASE_MAX   256    /* bytes of a completion base path #define FBC_LIST_NAMES 40     /* candidates shown...
- `fbc_history_prev` (function) `include/fb_cmdline.h:35` `const char *fbc_history_prev(fbc_history *h, const char *cur, size_t curlen);` -- Older entry (saves cur as the draft when leaving the live line), or NULL when there is none. * The pointer is valid...
- `fbc_history_next` (function) `include/fb_cmdline.h:38` `const char *fbc_history_next(fbc_history *h);` -- Older entry (saves cur as the draft when leaving the live line), or NULL when there is none. * The pointer is valid...
- `fbc_complete_split` (function) `include/fb_cmdline.h:42` `long fbc_complete_split(const char *text, size_t n, char *base, size_t cap, size_t *prefix_off);` -- Splits the trailing property path of text[0,n): base ("a.b" of "a.b.c", "" = global) into base[cap], * *prefix_off =...
- `fbc_names_expr` (function) `include/fb_cmdline.h:46` `size_t fbc_names_expr(const char *base, char *out, size_t cap);` -- JS expression returning the newline-joined property names reachable from the path `base` * (no getter is run).
- `fbc_complete_pick` (function) `include/fb_cmdline.h:51` `size_t fbc_complete_pick(const char *names, const char *prefix, size_t plen, char *ins, size_t ins_cap, char *list...` -- From the newline-separated `names`, those starting with prefix[0,plen): `ins` gets the longest common extension...
- `fbc_filter_passes` (function) `include/fb_cmdline.h:62` `int fbc_filter_passes(int filter, int level);`
- `fbc_filter_next` (function) `include/fb_cmdline.h:63` `int fbc_filter_next(int filter);` -- extension beyond the prefix, `list` the candidates space-separated; *count how many matched.
- `fbc_filter_label` (function) `include/fb_cmdline.h:64` `const char *fbc_filter_label(int filter);` -- the length of the insertion. size_t fbc_complete_pick(const char *names, const char *prefix, size_t plen, char *ins...

## include/fb_panes.h
Imported by: `gui/bui_window.h`, `src/fb_cmdline.c`, `src/fb_panes.c`, `src/freedom.c`, `tests/test_fb_panes.c`, `tests/test_js_dom.c`
- `fbp_tab_label` (function) `include/fb_panes.h:34` `const char *fbp_tab_label(int tab);` -- FBP_CSS, FBP_SCRIPT, FBP_NET, FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted)...
- `fbp_tab_from_name` (function) `include/fb_panes.h:37` `int fbp_tab_from_name(const char *name);` -- FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted) FBP_THROWS,    /* every exception...
- `fbp_tab_wrap` (function) `include/fb_panes.h:40` `int fbp_tab_wrap(int tab, int dir);` -- FBP_STORAGE,   /* cookies, localStorage and sessionStorage of the page FBP_COUNT } fbp_tab; #define FBP_SELECTOR_MAX...
- `fbp_tab_span` (function) `include/fb_panes.h:43` `void fbp_tab_span(int tab, double cell_w, double pad_cells, double *x, double *w);` -- #define FBP_SELECTOR_MAX 256   /* bytes of the user's argument (selector / index / filter) #define FBP_EXPR_MAX...
- `fbp_tab_at` (function) `include/fb_panes.h:46` `int fbp_tab_at(double x, double cell_w, double pad_cells);` -- /* Label of a tab; an out-of-range id is the console.
- `fbp_is_pane` (function) `include/fb_panes.h:49` `int fbp_is_pane(int tab);` -- /* Tab named `name` (case-insensitive), or -1 when unknown / NULL. int fbp_tab_from_name(const char *name); /* The...
- `fbp_js_quote` (function) `include/fb_panes.h:53` `size_t fbp_js_quote(const char *s, size_t n, char *out, size_t cap);` -- JS string literal for s[0,n) (double-quoted).
- `fbp_expr` (function) `include/fb_panes.h:57` `size_t fbp_expr(int tab, const char *sel, size_t n, char *out, size_t cap);` -- The expression that fills `tab`'s panel for argument sel[0,n); NUL-terminated in out. * Returns its length, or 0 for...

## include/find_text.h
Imported by: `fuzz/fuzz_find_text.c`, `gui/bui_window.h`, `src/find_text.c`, `tests/test_find_text.c`
- `find_text` (function) `include/find_text.h:2` `* find_text (ft_) -- find in page over the rendered text (spec/find_text.md). * * Pure: no I/O, no global state...`
- `ft_fold` (function) `include/find_text.h:35` `uint32_t ft_fold(uint32_t cp);` -- One laid-out text piece. gap_before = 1: white space separates it from the previous * piece (another line or block...
- `written` (function) `include/find_text.h:38` `* number of code points written (<= cap, <= FT_QUERY_MAX);`
- `ft_compile` (function) `include/find_text.h:39` `size_t ft_compile(const char *q, size_t qlen, uint32_t *out, size_t cap);` -- Folds the query, trims it and collapses white space to one ' ' (U+0020).
- `exist` (function) `include/find_text.h:42` `* cap matches exist (truncated may be NULL). */ ft_status ft_search(const ft_piece *pieces, size_t n, const uint32_t...`
- `ft_spans` (function) `include/find_text.h:48` `size_t ft_spans(const ft_piece *pieces, size_t n, const ft_match *m, size_t nm, ft_span *out, size_t cap);` -- Splits matches into per-piece spans (one per piece a match touches, empty spans * dropped), in order.
- `ft_step` (function) `include/find_text.h:53` `long ft_step(long cur, size_t n, int dir);` -- Next (dir > 0) or previous (dir < 0) match index with wrap-around; -1 when n == 0. * A cur outside [0, n) starts at...

## include/flat_tree.h
Imported by: `src/css_chain.c`, `src/dom.c`, `src/flat_tree.c`, `src/page_view.c`, `src/pv_live.c`, `src/pv_style.c`
- `ft_set_sheet_off` (function) `include/flat_tree.h:23` `static inline void ft_set_sheet_off(lxb_dom_node_t *n, int off)` -- lxb_dom_node_t.user of an ELEMENT or text: bit 0 = the node is a direct child of its parent's shadow root; bit 1 = a...
- `ft_sheet_off` (function) `include/flat_tree.h:27` `static inline int ft_sheet_off(const lxb_dom_node_t *n)`
- `ft_mark_top` (function) `include/flat_tree.h:29` `static inline void ft_mark_top(lxb_dom_node_t *n, int on)`
- `ft_is_top` (function) `include/flat_tree.h:34` `static inline int ft_is_top(const lxb_dom_node_t *n)`
- `ft_logical_parent` (function) `include/flat_tree.h:37` `static inline lxb_dom_node_t *ft_logical_parent(const lxb_dom_node_t *n)` -- static inline void ft_set_sheet_off(lxb_dom_node_t *n, int off) { n->user = (void *)(((uintptr_t)n->user &...
- `ft_project` (function) `include/flat_tree.h:48` `ft_moves *ft_project(lxb_dom_node_t *root);` -- Projects every host under root.
- `ft_restore` (function) `include/flat_tree.h:51` `void ft_restore(ft_moves *m);` -- Projects every host under root.

## include/flex_layout.h
Imported by: `fuzz/fuzz_css.c`, `fuzz/fuzz_grid_minmax.c`, `include/box_tree.h`, `include/grid_tracks.h`, `src/css_internal.h`, `src/dom_debug.c`, `src/flex_layout.c`, `src/page_view_internal.h`, `src/tab_internal.h`, `tests/test_css.c`, `tests/test_dom_debug.c`, `tests/test_flex_layout.c`, `tests/test_page_view.c`, `tests/test_render_doc.c`
- `fx_abspos_static` (function) `include/flex_layout.h:37` `void fx_abspos_static(int justify, int align, int direction, double cw, double ch, double w, double h, double *dx...` -- Flexbox 4.1: the static position of an absolutely positioned child of a flex container, as the offset (*dx, *dy) of...
- `fx_hypothetical` (function) `include/flex_layout.h:62` `double fx_hypothetical(double basis, double min, double max);` -- Hypothetical main size (CSS Flexbox 9.2.3): basis held to its maximum, then to its minimum.
- `size` (function) `include/flex_layout.h:77` `* content size (px);`
- `out` (function) `include/flex_layout.h:79` `* fx_result to out (caller-owned). n == 0 is a no-op (out may be NULL). */ fx_status fx_flex_line(const fx_item...`
- `fx_grid_cell` (function) `include/flex_layout.h:91` `void fx_grid_cell(size_t index, size_t ncols, size_t *row, size_t *col);` -- Row and column of the index-th item placed row-major into ncols columns. * ncols == 0 yields row = col = 0...
- `shrunk` (function) `include/flex_layout.h:110` `* shrunk (the grid overflows). minv NULL = all zero. Same errors otherwise. */ fx_status...`
- `number` (function) `include/flex_layout.h:135` `* line number (negative counts from the end). */ #define FX_GL_AUTO 0 #define FX_GL_SPAN_BASE (1 << 20) #define...`
- `fx_grid_line_parse` (function) `include/flex_layout.h:146` `int fx_grid_line_parse(const char *v, int *start, int *end);` -- The shorthand `<side> [ / <side> ]` (no slash => end is auto).
- `fx_grid_line_resolve` (function) `include/flex_layout.h:151` `void fx_grid_line_resolve(int start, int end, int ntracks, int *pos0, int *span);` -- Resolves a start/end pair against ntracks explicit tracks: *pos0 = 0-based start track or -1 (auto-place), *span >= 1.
- `fx_autofill_count` (function) `include/flex_layout.h:158` `size_t fx_autofill_count(double avail, double gap, double minw);` -- repeat(auto-fill, minmax(min, max)): how many min-wide tracks fit in avail (CSS Grid 1 7.2.3.2; one gap between tracks).
- `fx_grid_column_count` (function) `include/flex_layout.h:168` `int fx_grid_column_count(int flow, int cols, int rows, size_t items);` -- Column count of a grid container (CSS Grid 1 8.5).
- `fx_grid_area_hash` (function) `include/flex_layout.h:192` `unsigned fx_grid_area_hash(const char *name);` -- FNV-1a of a trimmed, case-sensitive CSS identifier; never returns 0 for a non-empty name (0 is reserved for "unnamed").
- `offset` (function) `include/flex_layout.h:210` `* offset (from the content start, clamped to >= 0) to out_x[n]. The band does NOT wrap * (v1): an item that would...`
- `required` (function) `include/flex_layout.h:223` `* out_row is required (NULL with n > 0 yields FX_ERR_NULL_ARG);`
- `widths` (function) `include/flex_layout.h:233` `* the OUTER widths (width + ml + mr, clamped >= 0, so a negative margin narrows * the slot and a positive one widens...`
- `stored` (function) `include/flex_layout.h:247` `* stored (a % width travels as per-mille: half a per-mille of its basis). An item * still fits a row when the...`
- `FX_ERR_NULL_ARG` (function) `include/flex_layout.h:277` `* Returns FX_ERR_NULL_ARG (a required pointer NULL with n > 0), FX_ERR_RANGE * (negative h/avail, or n > FX_MAX_ITEMS);`
- `space` (function) `include/flex_layout.h:283` `* line order: positive free space (avail - sizes - gaps) is split equally among every * auto margin...`
- `fx_auto_min_size` (function) `include/flex_layout.h:314` `double fx_auto_min_size(double min_content, double basis, double author_min, int scroll_container);` -- units as fx_item.basis.
- `fx_justify_name` (function) `include/flex_layout.h:370` `const char *fx_justify_name(fx_justify j);` -- Stable, short English name of a justify mode for structured/agent output.
- `height` (function) `include/flex_layout.h:376` `* used height (h_out);`
- `it` (function) `include/flex_layout.h:393` `* children that claim it (spec/flex_layout.md, tanda 44): proportionally to * grow[i] (x100) when any grows, else...`
- `win` (function) `include/flex_layout.h:401` `* margins win (both = centre, left only = end);`
- `fx_cross_offset` (function) `include/flex_layout.h:403` `double fx_cross_offset(double avail, double w, int align, int mauto_l, int mauto_r);` -- Cross-axis (horizontal) offset of a column item of width w in avail px. auto margins win (both = centre, left only =...

## include/frame_broker.h
Imported by: `fuzz/fuzz_frame_broker.c`, `fuzz/fuzz_popup_link.c`, `gui/bui_window.h`, `src/frame_broker.c`, `src/frame_host.c`, `tests/test_frame_broker.c`, `tests/test_frame_host.c`, `tests/test_popup_link.c`
- `fbk_origin_of` (function) `include/frame_broker.h:45` `int fbk_origin_of(const char *url, char *out, size_t cap);` -- Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0 on success, -1...
- `fbk_init` (function) `include/frame_broker.h:48` `int fbk_init(fbk_table *t, const char *top_url);` -- Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0 on success, -1...
- `fbk_add` (function) `include/frame_broker.h:52` `int fbk_add(fbk_table *t, int parent, const char *url, int *out_id);` -- Adds a child of `parent` for url.
- `fbk_set_url` (function) `include/frame_broker.h:55` `int fbk_set_url(fbk_table *t, int id, const char *url);` -- Adds a child of `parent` for url.
- `fbk_remove` (function) `include/frame_broker.h:58` `void fbk_remove(fbk_table *t, int id);` -- Adds a child of `parent` for url.
- `it` (function) `include/frame_broker.h:61` `* addresses any other live frame of the tree by it (parent.frames[name]). */ int fbk_serial(const fbk_table *t, int id);`
- `fbk_origin` (function) `include/frame_broker.h:65` `const char *fbk_origin(const fbk_table *t, int id);` -- Serial of a live frame (> 0), 0 for the top document, a dead frame or a bad id.
- `to` (function) `include/frame_broker.h:69` `* to (default port, path and query do not matter). An opaque receiver ("null") matches only "*". NULL => 0. Shared *...`

## include/frame_clock.h
Imported by: `gui/bui_window.h`, `src/frame_clock.c`, `tests/test_frame_clock.c`
- `fc_init` (function) `include/frame_clock.h:20` `void fc_init(fc_clock *c);`
- `fc_set_active` (function) `include/frame_clock.h:21` `void fc_set_active(fc_clock *c, int active);`
- `fc_needs_tick` (function) `include/frame_clock.h:22` `int fc_needs_tick(const fc_clock *c);`
- `fc_interval_ms` (function) `include/frame_clock.h:23` `int fc_interval_ms(const fc_clock *c);`

## include/frame_host.h
Depends on: `include/js_geom.h`, `include/page_view.h`, `include/tab.h`
Imported by: `gui/bui_window.h`, `src/frame_host.c`, `src/freedom.c`, `tests/test_frame_host.c`
- `fh_new` (function) `include/frame_host.h:31` `fh_host *fh_new(const char *top_url, tab_fetch_fn fetch, void *fetch_ctx, fh_top_msg_fn top_msg, void *top_ctx);` -- top_url: the trusted top document; fetch/fetch_ctx: the page's policy-gated subresource fetcher (used for the frame...
- `fh_set_async` (function) `include/frame_host.h:37` `void fh_set_async(fh_host *h, int on);` -- on != 0: each FRAME_OPEN loads its frame on a background thread and fh_tick integrates it (spec/frame_broker.md...
- `fh_set_cookie_jar` (function) `include/frame_host.h:40` `void fh_set_cookie_jar(fh_host *h, tab_cookie_fn fn);` -- on != 0: each FRAME_OPEN loads its frame on a background thread and fh_tick integrates it (spec/frame_broker.md...
- `fh_set_media_decoder` (function) `include/frame_host.h:44` `void fh_set_media_decoder(fh_host *h, tab_media_fn fn);` -- Each frame worker's video-frame decoder (tab_set_media_decoder); NULL = none.
- `fh_set_extensions` (function) `include/frame_host.h:49` `void fh_set_extensions(fh_host *h, const struct wxs_store *s);`
- `fh_set_media_engine` (function) `include/frame_host.h:56` `void fh_set_media_engine(fh_host *h, fh_engine_open open, fh_engine_close close);`
- `fh_frame_engine` (function) `include/frame_host.h:60` `void *fh_frame_engine(const fh_host *h, const char *url);` -- The engine of the frame loaded from url, NULL = none; and the i-th live frame's, i in * [0, FBK_MAX_FRAMES).
- `fh_engine_at` (function) `include/frame_host.h:61` `void *fh_engine_at(const fh_host *h, int i);`
- `fh_free` (function) `include/frame_host.h:65` `void fh_free(fh_host *h);` -- Closes every frame worker and frees the host; a frame still loading is abandoned (its thread * closes its own worker...
- `fh_apply_top` (function) `include/frame_host.h:69` `void fh_apply_top(fh_host *h, const tab_page *page);` -- Processes the frame ops (kinds FRAME_OPEN/CLOSE/POST) among page->ws of the TOP document; other * kinds are ignored.
- `fh_tick` (function) `include/frame_host.h:73` `int fh_tick(fh_host *h, int elapsed_ms);` -- Advances every frame's virtual clock by elapsed_ms and processes what they posted.
- `fh_set_geometry` (function) `include/frame_host.h:78` `int fh_set_geometry(fh_host *h, const char *url, const jg_table *g);` -- The painter's layout of the frame at url, as geometry for that frame's JS (spec/frame_broker.md section 9): copied...
- `fh_count` (function) `include/frame_host.h:81` `int fh_count(const fh_host *h);` -- The painter's layout of the frame at url, as geometry for that frame's JS (spec/frame_broker.md section 9): copied...
- `fh_window_uids` (function) `include/frame_host.h:85` `size_t fh_window_uids(const fh_host *h, uint32_t *out, size_t cap);` -- The window uids of the live frames (the top excluded, frames without one skipped), up to cap; * returns how many...
- `it` (function) `include/frame_host.h:88` `* confined worker last built it (NULL when no live frame has that URL);`
- `fh_frame_view` (function) `include/frame_host.h:91` `const pv_view *fh_frame_view(const fh_host *h, const char *url, tab **t_out);` -- Painting (spec/frame_broker.md section 5).
- `fh_frame_video` (function) `include/frame_host.h:94` `const char *fh_frame_video(const fh_host *h, const char *url);` -- Painting (spec/frame_broker.md section 5).
- `fh_set_window_hooks` (function) `include/frame_host.h:105` `void fh_set_window_hooks(fh_host *h, fh_uid_fn uid, fh_win_fn sink, void *ctx);`
- `fh_frame_uid` (function) `include/frame_host.h:108` `uint32_t fh_frame_uid(const fh_host *h, const char *url);` -- Called after every operation of frame `uid` with its result page (WIN_* ops, window.open targets, refused opens)...
- `fh_window_url` (function) `include/frame_host.h:111` `const char *fh_window_url(const fh_host *h, uint32_t uid);` -- Called after every operation of frame `uid` with its result page (WIN_* ops, window.open targets, refused opens)...
- `fh_window_click` (function) `include/frame_host.h:114` `int fh_window_click(fh_host *h, uint32_t uid, dom_node_id node);` -- Called after every operation of frame `uid` with its result page (WIN_* ops, window.open targets, refused opens)...
- `fh_window_click_at` (function) `include/frame_host.h:116` `int fh_window_click_at(fh_host *h, uint32_t uid, dom_node_id node, int client_x, int client_y);` -- the host. url is the frame's URL. typedef void (*fh_win_fn)(void *ctx, uint32_t uid, const char *url, const tab_page...
- `fh_window_mouse` (function) `include/frame_host.h:121` `int fh_window_mouse(fh_host *h, uint32_t uid, dom_node_id node, const char *types, int client_x, int client_y, int...` -- Pointer events on node inside frame uid at frame-local (client_x, client_y): `types` is the comma-separated sequence...
- `fh_window_key` (function) `include/frame_host.h:127` `int fh_window_key(fh_host *h, uint32_t uid, const char *key, int key_code, const char *text);` -- One key typed while frame uid holds the keyboard: to its document.activeElement (keydown, keypress, keyup; a text...
- `fh_window_event` (function) `include/frame_host.h:131` `int fh_window_event(fh_host *h, uint32_t uid, int kind, int id, const char *data, size_t len);` -- Delivers a parent-routed event (TAB_WSE_WIN_MSG / TAB_WSE_WIN_CLOSED / TAB_WSE_PORT_MSG) into * frame uid.
- `fh_window_busy` (function) `include/frame_host.h:134` `int fh_window_busy(fh_host *h, uint32_t uid);` -- Delivers a parent-routed event (TAB_WSE_WIN_MSG / TAB_WSE_WIN_CLOSED / TAB_WSE_PORT_MSG) into * frame uid.
- `written` (function) `include/frame_host.h:138` `* Returns the length written (0 = none). Without a hook every transferred port is dropped. */ typedef size_t...`
- `fh_set_port_hook` (function) `include/frame_host.h:143` `void fh_set_port_hook(fh_host *h, fh_port_fn fn, void *ctx, uint32_t top_uid);` -- Validates the MessagePort ends a message transfers from window `from` to window `to` ("gid:side,..." of len bytes)...
- `fh_generation` (function) `include/frame_host.h:146` `unsigned fh_generation(const fh_host *h);` -- Validates the MessagePort ends a message transfers from window `from` to window `to` ("gid:side,..." of len bytes)...
- `fh_console` (function) `include/frame_host.h:152` `const struct fb_buffer *fh_console(const fh_host *h);`

## include/freebug.h
Imported by: `fuzz/fuzz_freebug.c`, `gui/bui_window.h`, `include/js_dom.h`, `include/tab.h`, `src/fb_cmdline.c`, `src/frame_host.c`, `src/freebug.c`, `src/freedom.c`, `src/js_dom.c`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`, `src/tab_internal.h`, `tests/test_fb_cmdline.c`, `tests/test_freebug.c`
- `fb_buffer_init` (function) `include/freebug.h:65` `void fb_buffer_init(fb_buffer *b);` -- A stored source name is truncated to this many bytes (NUL excluded).
- `truncated` (function) `include/freebug.h:69` `* A message longer than FB_MAX_ENTRY_BYTES is stored truncated (not dropped). A * dropped push raises b->overflow...`
- `copied` (function) `include/freebug.h:75` `* copied (truncated to FB_MAX_FILE_BYTES);`
- `fb_buffer_push_loc` (function) `include/freebug.h:78` `int fb_buffer_push_loc(fb_buffer *b, int level, const char *text, size_t len, const char *file, int line, int col);` -- As fb_buffer_push, but also records a source location. file (may be NULL) is copied (truncated to...
- `fb_buffer_reset` (function) `include/freebug.h:83` `void fb_buffer_reset(fb_buffer *b);` -- Frees every entry's text; resets count/total_bytes/overflow to 0 but KEEPS the * entry array allocation for reuse.
- `fb_buffer_free` (function) `include/freebug.h:86` `void fb_buffer_free(fb_buffer *b);` -- Frees every entry's text; resets count/total_bytes/overflow to 0 but KEEPS the * entry array allocation for reuse.
- `fb_buffer_count` (function) `include/freebug.h:89` `size_t fb_buffer_count(const fb_buffer *b);` -- Frees every entry's text; resets count/total_bytes/overflow to 0 but KEEPS the * entry array allocation for reuse.
- `fb_buffer_at` (function) `include/freebug.h:92` `const fb_entry *fb_buffer_at(const fb_buffer *b, size_t i);` -- Frees every entry's text; resets count/total_bytes/overflow to 0 but KEEPS the * entry array allocation for reuse.
- `fb_level_name` (function) `include/freebug.h:96` `const char *fb_level_name(int level);` -- A stable lowercase level name ("log"/"info"/"warn"/"error"/"debug"); an * out-of-range level clamps to "log".

## include/gl_wire.h
Imported by: `fuzz/fuzz_gl_wire.c`, `fuzz/fuzz_gpu_exec.c`, `src/gl_wire.c`, `src/gpu_exec.c`, `src/gpu_proc.c`, `src/js_webgl.c`, `src/tab_child.c`, `src/tab_parent.c`, `tests/test_gl_wire.c`, `tests/test_gpu_proc.c`
- `glw_write_hdr` (function) `include/gl_wire.h:154` `void glw_write_hdr(uint8_t out[GLW_HDR_BYTES], const glw_hdr *h);` -- /* Stream header of one flush: [u32 ctx][u32 canvas_w][u32 canvas_h][u32 flags] then records. #define GLW_HDR_BYTES...
- `glw_next` (function) `include/gl_wire.h:158` `int glw_next(const uint8_t *buf, size_t len, size_t *pos, glw_cmd *out);` -- Decodes the record at *pos into *out and advances *pos.
- `glw_image_bytes` (function) `include/gl_wire.h:171` `size_t glw_image_bytes(uint32_t w, uint32_t h, uint32_t format, uint32_t type);` -- Appends a record to a growing buffer (*buf, *len, *cap; realloc'd).
- `glw_uniform_comps` (function) `include/gl_wire.h:174` `uint32_t glw_uniform_comps(uint32_t kind);` -- Appends a record to a growing buffer (*buf, *len, *cap; realloc'd).
- `glw_is_query` (function) `include/gl_wire.h:177` `int glw_is_query(uint16_t op);` -- Appends a record to a growing buffer (*buf, *len, *cap; realloc'd).
- `glw_reply_next` (function) `include/gl_wire.h:181` `int glw_reply_next(const uint8_t *buf, size_t len, size_t *pos, glw_reply *out);`

## include/gpu_proc.h
Imported by: `fuzz/fuzz_gpu_exec.c`, `src/freedom.c`, `src/gpu_exec.c`, `src/gpu_proc.c`, `src/tab.c`, `src/tab_parent.c`, `tests/test_gpu_proc.c`
- `gpu_client_new` (function) `include/gpu_proc.h:38` `gpu_client *gpu_client_new(const char *exe);` -- exe: the binary to exec with --gpu-process (NULL = fork only and run gpu_proc_main in the * child: tests).
- `gpu_client_reset` (function) `include/gpu_proc.h:45` `void gpu_client_reset(gpu_client *g);` -- exe: the binary to exec with --gpu-process (NULL = fork only and run gpu_proc_main in the * child: tests).
- `gpu_client_free` (function) `include/gpu_proc.h:46` `void gpu_client_free(gpu_client *g);`
- `gpu_proc_main` (function) `include/gpu_proc.h:49` `void gpu_proc_main(int in_fd, int out_fd);` -- exe: the binary to exec with --gpu-process (NULL = fork only and run gpu_proc_main in the * child: tests).
- `gpu_exec_open` (function) `include/gpu_proc.h:54` `gpu_exec *gpu_exec_open(void);` -- /* Runs one stream.
- `gpu_exec_run` (function) `include/gpu_proc.h:56` `int gpu_exec_run(gpu_exec *x, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen, size_t *rcap);` -- uint8_t **reply, size_t *rlen); /* Kills the process (if any); the next exec starts clean. void...
- `gpu_exec_close` (function) `include/gpu_proc.h:58` `void gpu_exec_close(gpu_exec *x);`

## include/grid_tracks.h
Depends on: `include/flex_layout.h`
Imported by: `fuzz/fuzz_grid_tracks.c`, `gui/bui_container.c`, `gui/bui_items.c`, `gui/bui_minsize.c`, `src/grid_tracks.c`, `tests/test_grid_tracks.c`
- `gtk_needs` (function) `include/grid_tracks.h:33` `unsigned gtk_needs(gtk_mode mode, const int *track, const int *minv, size_t ntrack, size_t ncols, size_t col, size_t...` -- Which contributions gtk_columns reads for an item spanning these tracks: bit 0 min, bit 1 max. * Measuring is what...
- `gtk_columns` (function) `include/grid_tracks.h:39` `double gtk_columns(gtk_mode mode, double avail, size_t ncols, double gap, const int *track, const int *minv, size_t...` -- Widths of `ncols` tracks into col_w and their left edges into col_x.

## include/group_index.h
Imported by: `fuzz/fuzz_group_index.c`, `gui/bui_window.h`, `src/group_index.c`, `tests/test_group_index.c`
- `group_index` (function) `include/group_index.h:9` `* group_index (gi_) -- stable group-by of n items by an integer key, in CSR form, so a * per-group pass visits only...`
- `gi_build` (function) `include/group_index.h:20` `size_t gi_build(const int *keys, size_t n, size_t nkeys, size_t *offs, size_t *items);` -- Groups item i under keys[i] when 0 <= keys[i] < nkeys (other keys are left out).

## include/header_ops.h
Imported by: `fuzz/fuzz_dnr.c`, `gui/bui_load.c`, `include/web_request.h`, `src/dnr.c`, `src/header_ops.c`, `src/secure_fetch.c`, `src/webext_store.c`, `tests/test_dnr.c`
- `ho_allowed` (function) `include/header_ops.h:26` `int ho_allowed(ho_side side, char op, const char *name, size_t name_len);` -- 1 when an extension may apply op ('-', '=', '+') to header name on that side.
- `ho_add` (function) `include/header_ops.h:30` `int ho_add(char *block, size_t cap, ho_side side, char op, const char *name, size_t name_len, const char *value...` -- Appends one operation to block (NUL-terminated, cap bytes). value is ignored for '-'.
- `ho_merge` (function) `include/header_ops.h:35` `void ho_merge(char *dst, size_t cap, const char *src, int same_ext);` -- Merges the operations of src into dst, the lower-priority ones: a header dst already removes is * left alone, and...
- `ho_removes` (function) `include/header_ops.h:38` `int ho_removes(const char *block, const char *name);` -- Merges the operations of src into dst, the lower-priority ones: a header dst already removes is * left alone, and...
- `ho_apply` (function) `include/header_ops.h:41` `char *ho_apply(const char *lines, const char *block);` -- Merges the operations of src into dst, the lower-priority ones: a header dst already removes is * left alone, and...
- `ho_value` (function) `include/header_ops.h:45` `long ho_value(const char *lines, const char *name, char *out, size_t cap);` -- The value of header name (any case) in lines, copied to out.
- `ho_cors_admits` (function) `include/header_ops.h:49` `int ho_cors_admits(const char *lines, const char *origin);` -- 1 when the answer whose header lines these are lets origin read it without credentials (Fetch 4.10): * exactly one...
- `ho_next` (function) `include/header_ops.h:53` `int ho_next(const char **p, ho_op *out);`

## include/hit_stack.h
Depends on: `include/dom.h`
Imported by: `fuzz/fuzz_hit_stack.c`, `src/hit_stack.c`, `src/tab_child_point.c`, `tests/test_hit_stack.c`
- `hs_pick` (function) `include/hit_stack.h:37` `size_t hs_pick(const hs_elem *e, size_t n, double px, double py, dom_node_id *out, size_t cap);` -- e[0,n) in tree order (a parent before its children, siblings in order).

## include/hls.h
Imported by: `fuzz/fuzz_hls.c`, `gui/bui_window.h`, `include/video_controls.h`, `src/freedom.c`, `src/hls.c`, `tests/test_hls.c`
- `hls_select_variant` (function) `include/hls.h:65` `size_t hls_select_variant(const hls_playlist *pl, int max_w, int max_h);` -- Selects the best variant from a multi-variant playlist.
- `resolved` (function) `include/hls.h:68` `* Writes the absolute URL into resolved (bounded by resolved_sz). Returns the * written length, or 0 on failure. */...`
- `hls_playlist_free` (function) `include/hls.h:74` `void hls_playlist_free(hls_playlist *pl);` -- Resolves a (possibly relative) segment URL against the playlist base URL.
- `media` (function) `include/hls.h:77` `* media (non-2xx status, HTML/text error body, empty). Recognises MPEG-TS (also * behind a fake image prefix, probed...`
- `domain` (function) `include/hls.h:87` `* domain (everything after the first label). Writes NUL-terminated into out and * returns the length, or 0 when...`

## include/host_conf.h
Depends on: `include/hostblock.h`
Imported by: `gui/bui_window.h`, `include/webext_store.h`, `src/freedom.c`, `src/host_conf.c`, `tests/test_host_conf.c`
- `hcf_shipped_dir` (function) `include/host_conf.h:29` `int hcf_shipped_dir(const char *exe, char *out, size_t cap);` -- Pure.
- `hcf_search_dirs` (function) `include/host_conf.h:35` `void hcf_search_dirs(const char *env, const char *home, const char *exe, hcf_dirs *out);` -- Pure.
- `hcf_search_dirs_from_env` (function) `include/host_conf.h:38` `void hcf_search_dirs_from_env(hcf_dirs *out);` -- Pure.
- `hcf_load_filter` (function) `include/host_conf.h:42` `hb_set *hcf_load_filter(const hcf_dirs *dirs);` -- block.conf (BLOCK) + allow.conf (ALLOW) from every directory, cumulative.
- `hcf_load_allowlist` (function) `include/host_conf.h:46` `hb_set *hcf_load_allowlist(const hcf_dirs *dirs, const char *fname);` -- One file (js.conf, allow.conf, ...) from every directory as an ALLOW list.

## include/hostblock.h
Imported by: `gui/bui_window.h`, `include/host_conf.h`, `src/freedom.c`, `src/hostblock.c`, `tests/test_hostblock.c`
- `hb_new` (function) `include/hostblock.h:49` `hb_set *hb_new(void);` -- } hb_list; typedef enum hb_decision { HB_ALLOW = 0,  /* the host may be contacted HB_BLOCK       /* the host is on...
- `hb_free` (function) `include/hostblock.h:52` `void hb_free(hb_set *s);` -- HB_ALLOW = 0,  /* the host may be contacted HB_BLOCK       /* the host is on the blocklist (and not re-enabled) }...
- `walked` (function) `include/hostblock.h:66` `* walked (the host, then without its first label, ...): any suffix on the allowlist * => HB_ALLOW (allow wins...`
- `hb_is_allowlisted` (function) `include/hostblock.h:76` `int hb_is_allowlisted(const hb_set *s, const char *host);` -- 1 iff a domain suffix of host is explicitly on the allowlist (covers subdomains), else 0.
- `hb_count` (function) `include/hostblock.h:86` `size_t hb_count(const hb_set *s, hb_list list);` -- Number of unique domains on the given list (for tests/diagnostics).
- `hb_each` (function) `include/hostblock.h:90` `void hb_each(const hb_set *s, hb_list list, hb_visit fn, void *ctx);`
- `hb_lists` (function) `include/hostblock.h:93` `int hb_lists(const hb_set *s, hb_list list, const char *host);` -- Number of unique domains on the given list (for tests/diagnostics).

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


Next: [API_p10.md](API_p10.md)
