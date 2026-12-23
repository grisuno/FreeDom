# Symbols (page 8 of 34)
Previous: [SYMBOLS_p7.md](SYMBOLS_p7.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `css_attr_match` | struct | `include/css_select.h:97` | `` |
| `css_compound` | struct | `include/css_select.h:147` | `` |
| `css_pseudo_match` | struct | `include/css_select.h:136` | `` |
| `css_sel` | struct | `include/css_select.h:164` | `` |
| `css_sub_sel` | struct | `include/css_select.h:104` | `` |
| `document` | function | `include/css_select.h:232` | `* of the document (css_sel.pierces == 0) does not style it. */ int csel_in_shadow(const css_element *el);` |
| `identifier` | function | `include/css_select.h:272` | `* A selector identifier (tag, .class, #id) is read with CSS escapes decoded * (`.md\:flex` is the class "md:flex")...` |
| `kind` | type_alias | `include/css_select.h:136` | `typedef struct css_pseudo_match { int kind;` |
| `name` | type_alias | `include/css_select.h:97` | `typedef struct css_attr_match { char name[CSS_TOK_MAX];` |
| `tag` | type_alias | `include/css_select.h:103` | `typedef struct css_sub_sel { char tag[CSS_TOK_MAX];` |
| `tag` | type_alias | `include/css_select.h:147` | `typedef struct css_compound { char tag[CSS_TOK_MAX];` |
| `text` | type_alias | `include/css_select.h:221` | `typedef struct csel_is_alt { char text[CSEL_IS_TEXT_MAX];` |
| `FREEDOM_CSS_TEXT_H` | macro | `include/css_text.h:2` | `#define FREEDOM_CSS_TEXT_H` |
| `ct_emit_spacing` | function | `include/css_text.h:24` | `int ct_emit_spacing(css_decl *dst, int cap, int slot, const char *val);` |
| `ct_expand_shadow` | function | `include/css_text.h:25` | `int ct_expand_shadow(const char *val, css_decl *dst, int cap);` |
| `ct_expand_valign` | function | `include/css_text.h:14` | `int ct_expand_valign(const char *val, css_decl *dst, int cap);` |
| `ct_interp_aspect_ratio` | function | `include/css_text.h:20` | `int ct_interp_aspect_ratio(const char *v, int *num, int *den);` |
| `ct_interp_direction` | function | `include/css_text.h:21` | `int ct_interp_direction(const char *v);` |
| `ct_interp_fontfamily` | function | `include/css_text.h:10` | `int ct_interp_fontfamily(const char *v);` |
| `ct_interp_liststyle` | function | `include/css_text.h:22` | `int ct_interp_liststyle(const char *v);` |
| `ct_interp_opacity` | function | `include/css_text.h:12` | `int ct_interp_opacity(const char *v);` |
| `ct_interp_spacing` | function | `include/css_text.h:23` | `int ct_interp_spacing(const char *v, int *out);` |
| `ct_interp_tabsize` | function | `include/css_text.h:17` | `int ct_interp_tabsize(const char *v);` |
| `ct_interp_textdeco_style` | function | `include/css_text.h:18` | `int ct_interp_textdeco_style(const char *v);` |
| `ct_interp_textdeco_thickness` | function | `include/css_text.h:19` | `int ct_interp_textdeco_thickness(const char *v);` |
| `ct_interp_texttransform` | function | `include/css_text.h:11` | `int ct_interp_texttransform(const char *v);` |
| `ct_interp_transition_property` | function | `include/css_text.h:15` | `int ct_interp_transition_property(const char *v);` |
| `ct_interp_valign` | function | `include/css_text.h:13` | `int ct_interp_valign(const char *v);` |
| `ct_interp_whitespace` | function | `include/css_text.h:16` | `int ct_interp_whitespace(const char *v);` |
| `FREEDOM_CSS_VALUES_H` | macro | `include/css_values.h:2` | `#define FREEDOM_CSS_VALUES_H` |
| `black` | function | `include/css_values.h:27` | `* transparent black (127 << 24) -- text that paints nothing, not an absent * value. CC_COLOR_CURRENT and -1...` |
| `cv_bg_alpha_of` | function | `include/css_values.h:15` | `int cv_bg_alpha_of(const char *v);` |
| `cv_color_ok` | function | `include/css_values.h:14` | `int cv_color_ok(int c);` |
| `cv_filter_scale` | function | `include/css_values.h:20` | `double cv_filter_scale(int pct);` |
| `cv_interp_bg` | function | `include/css_values.h:30` | `int cv_interp_bg(const char *v);` |
| `cv_interp_color` | function | `include/css_values.h:13` | `int cv_interp_color(const char *v);` |
| `cv_parse_color` | function | `include/css_values.h:12` | `int cv_parse_color(const char *v);` |
| `cv_parse_color_t7` | function | `include/css_values.h:24` | `int cv_parse_color_t7(const char *v);` |
| `CVR_CHAIN_MAX` | macro | `include/css_vars.h:45` | `#define CVR_CHAIN_MAX` |
| `CVR_MAX_DEPTH` | macro | `include/css_vars.h:22` | `#define CVR_MAX_DEPTH` |
| `CVR_MAX_ENTRIES` | macro | `include/css_vars.h:21` | `#define CVR_MAX_ENTRIES` |
| `CVR_MAX_LOOKUPS` | macro | `include/css_vars.h:26` | `#define CVR_MAX_LOOKUPS` |
| `CVR_NAME_MAX` | macro | `include/css_vars.h:19` | `#define CVR_NAME_MAX` |
| `CVR_VALUE_MAX` | macro | `include/css_vars.h:20` | `#define CVR_VALUE_MAX` |
| `FREEDOM_CSS_VARS_H` | macro | `include/css_vars.h:2` | `#define FREEDOM_CSS_VARS_H` |
| `cvr_chain` | struct | `include/css_vars.h:46` | `` |
| `cvr_collect_decls` | function | `include/css_vars.h:83` | `void cvr_collect_decls(cvr_table *t, const char *s, size_t a, size_t b);` |
| `cvr_count` | function | `include/css_vars.h:71` | `size_t cvr_count(const cvr_table *t);` |
| `cvr_ent` | struct | `include/css_vars.h:28` | `` |
| `cvr_free` | function | `include/css_vars.h:78` | `void cvr_free(cvr_table *t);` |
| `cvr_get` | function | `include/css_vars.h:69` | `const char *cvr_get(const cvr_table *t, const char *name, size_t nlen);` |
| `cvr_lookup` | function | `include/css_vars.h:96` | `const char *cvr_lookup(const cvr_scope *sc, const char *name, size_t nlen);` |
| `cvr_reset` | function | `include/css_vars.h:75` | `void cvr_reset(cvr_table *t);` |
| `cvr_scope` | struct | `include/css_vars.h:54` | `` |
| `cvr_table` | struct | `include/css_vars.h:35` | `` |
| `declaration` | function | `include/css_vars.h:91` | `* then drops the whole declaration (CSS Variables 1: invalid at computed time). */ int cvr_resolve(const char *val...` |
| `name` | function | `include/css_vars.h:62` | `* name (last declaration wins). Returns 1 when stored, 0 when dropped: a name that * is not "--" + at least one...` |
| `DR_KEY_MAX` | macro | `include/data_refs.h:15` | `#define DR_KEY_MAX` |
| `DR_MAX_BYTES` | macro | `include/data_refs.h:18` | `#define DR_MAX_BYTES` |
| `DR_MAX_ENTRIES` | macro | `include/data_refs.h:17` | `#define DR_MAX_ENTRIES` |
| `DR_MIN_LEN` | macro | `include/data_refs.h:16` | `#define DR_MIN_LEN` |
| `DR_SCHEME` | macro | `include/data_refs.h:14` | `#define DR_SCHEME` |
| `FREEDOM_DATA_REFS_H` | macro | `include/data_refs.h:2` | `#define FREEDOM_DATA_REFS_H` |
| `dr_add` | function | `include/data_refs.h:33` | `const char *dr_add(dr_table *t, const char *url, size_t len);` |
| `dr_clear` | function | `include/data_refs.h:38` | `void dr_clear(dr_table *t);` |
| `dr_entry` | struct | `include/data_refs.h:20` | `` |
| `dr_expand` | function | `include/data_refs.h:45` | `int dr_expand(const dr_table *t, const char *text, char *out, size_t cap);` |
| `dr_find` | function | `include/data_refs.h:36` | `const char *dr_find(const dr_table *t, const char *ref);` |
| `dr_is_ref` | function | `include/data_refs.h:37` | `int dr_is_ref(const char *s);` |
| `dr_lift` | function | `include/data_refs.h:42` | `char *dr_lift(dr_table *t, const char *css, size_t len, size_t *outlen);` |
| `dr_table` | struct | `include/data_refs.h:26` | `` |
| `key` | type_alias | `include/data_refs.h:19` | `typedef struct dr_entry { char key[DR_KEY_MAX];` |
| `DU_MAX_ENCODED_LEN` | macro | `include/data_url.h:43` | `#define DU_MAX_ENCODED_LEN` |
| `FREEDOM_DATA_URL_H` | macro | `include/data_url.h:2` | `#define FREEDOM_DATA_URL_H` |
| `allocation` | function | `include/data_url.h:21` | `* * du_base64_payload does no allocation (it only slices the caller's url string);` |
| `closed` | function | `include/data_url.h:65` | `* 4 fails closed (DU_ERR_BAD_BASE64) -- never decodes a partial prefix. * b64/out/out_len == NULL (with b64_len !=...` |
| `du_is_data_url` | function | `include/data_url.h:46` | `int du_is_data_url(const char *url);` |
| `du_status` | enum | `include/data_url.h:27` | `` |
| `worker` | function | `include/data_url.h:59` | `* the confined worker (du_decode). */ du_status du_shape_ok(const char *url);` |
| `FREEDOM_DISK_STORE_H` | macro | `include/disk_store.h:2` | `#define FREEDOM_DISK_STORE_H` |
| `ds_free` | function | `include/disk_store.h:47` | `void ds_free(uint8_t *buf, size_t len);` |
| `ds_status` | enum | `include/disk_store.h:25` | `` |
| `DNR_MAX_DOMAIN_ENTRIES` | macro | `include/dnr.h:20` | `#define DNR_MAX_DOMAIN_ENTRIES` |
| `DNR_MAX_EXT_PATH` | macro | `include/dnr.h:21` | `#define DNR_MAX_EXT_PATH` |
| `DNR_MAX_FILTER` | macro | `include/dnr.h:19` | `#define DNR_MAX_FILTER` |
| `DNR_MAX_RULES` | macro | `include/dnr.h:18` | `#define DNR_MAX_RULES` |
| `FREEDOM_DNR_H` | macro | `include/dnr.h:2` | `#define FREEDOM_DNR_H` |
| `dnr_engine` | type_alias | `include/dnr.h:31` | `typedef struct dnr_engine dnr_engine;` |
| `dnr_finish` | function | `include/dnr.h:64` | `int dnr_finish(dnr_engine *e);` |
| `dnr_free` | function | `include/dnr.h:93` | `void dnr_free(dnr_engine *e);` |
| `dnr_header_ops` | function | `include/dnr.h:75` | `size_t dnr_header_ops(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok, void *ok_ctx, char...` |
| `dnr_header_ops_slow` | function | `include/dnr.h:77` | `size_t dnr_header_ops_slow(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok, void *ok_ctx...` |
| `dnr_new` | function | `include/dnr.h:55` | `dnr_engine *dnr_new(void);` |
| `dnr_redirect_paths` | function | `include/dnr.h:82` | `size_t dnr_redirect_paths(const dnr_engine *e, int ext, const char **out, size_t cap);` |
| `dnr_request` | struct | `include/dnr.h:37` | `` |
| `dnr_result` | struct | `include/dnr.h:48` | `` |
| `dnr_rule_count` | function | `include/dnr.h:66` | `size_t dnr_rule_count(const dnr_engine *e);` |
| `dnr_type_from_name` | function | `include/dnr.h:91` | `int dnr_type_from_name(const char *name);` |
| `dnr_url_filter_match` | function | `include/dnr.h:88` | `int dnr_url_filter_match(const char *filter, int case_sensitive, const char *url);` |
| `exceeded` | function | `include/dnr.h:60` | `* file is not a JSON array or a bound would be exceeded (nothing of it is kept then). */ long...` |
| `verdict` | type_alias | `include/dnr.h:47` | `typedef struct dnr_result { dnr_verdict verdict;` |
| `DRD_MAX_PLAN` | macro | `include/dnr_redirect.h:20` | `#define DRD_MAX_PLAN` |
| `DRD_MAX_URL` | macro | `include/dnr_redirect.h:19` | `#define DRD_MAX_URL` |
| `FREEDOM_DNR_REDIRECT_H` | macro | `include/dnr_redirect.h:2` | `#define FREEDOM_DNR_REDIRECT_H` |
| `drd_apply` | function | `include/dnr_redirect.h:31` | `int drd_apply(drd_kind kind, const char *plan, const drx *re, const char *url, char *out, size_t cap);` |
| `drd_parse` | function | `include/dnr_redirect.h:27` | `int drd_parse(const jsl_doc *d, int node, const drx *re, drd_kind *kind, char *plan, size_t cap);` |
| `DRX_CAPS` | macro | `include/dnr_regex.h:20` | `#define DRX_CAPS` |
| `DRX_MAX_DEPTH` | macro | `include/dnr_regex.h:18` | `#define DRX_MAX_DEPTH` |
| `DRX_MAX_PATTERN` | macro | `include/dnr_regex.h:16` | `#define DRX_MAX_PATTERN` |
| `DRX_MAX_PROG` | macro | `include/dnr_regex.h:17` | `#define DRX_MAX_PROG` |
| `DRX_MAX_REPEAT` | macro | `include/dnr_regex.h:19` | `#define DRX_MAX_REPEAT` |
| `DRX_NONE` | macro | `include/dnr_regex.h:21` | `#define DRX_NONE` |
| `FREEDOM_DNR_REGEX_H` | macro | `include/dnr_regex.h:2` | `#define FREEDOM_DNR_REGEX_H` |
| `drx` | type_alias | `include/dnr_regex.h:28` | `typedef struct drx drx;` |
| `drx_free` | function | `include/dnr_regex.h:52` | `void drx_free(drx *r);` |
| `drx_groups` | function | `include/dnr_regex.h:38` | `int drx_groups(const drx *r);` |
| `drx_match` | function | `include/dnr_regex.h:42` | `int drx_match(const drx *r, const char *text, size_t len, size_t cap[DRX_CAPS]);` |
| `drx_search` | function | `include/dnr_regex.h:45` | `int drx_search(const drx *r, const char *text, size_t len);` |
| `drx_search_slow` | function | `include/dnr_regex.h:50` | `int drx_search_slow(const drx *r, const char *text, size_t len, size_t *at);` |
| `drx_status` | enum | `include/dnr_regex.h:23` | `` |
| `DT_SCAN_MAX` | macro | `include/doc_title.h:14` | `#define DT_SCAN_MAX` |
| `FREEDOM_DOC_TITLE_H` | macro | `include/doc_title.h:5` | `#define FREEDOM_DOC_TITLE_H` |
| `dt_scan` | function | `include/doc_title.h:20` | `int dt_scan(const char *html, size_t len, char *out, size_t cap);` |
| `DOM` | function | `include/dom.h:181` | `* DOM (a <canvas>'s pixels, spec/js_canvas.md 3), so the next derivation must not be skipped. */ void...` |
| `DOM_KIND_COMMENT` | macro | `include/dom.h:263` | `#define DOM_KIND_COMMENT` |
| `DOM_KIND_ELEMENT` | macro | `include/dom.h:261` | `#define DOM_KIND_ELEMENT` |
| `DOM_KIND_NONE` | macro | `include/dom.h:260` | `#define DOM_KIND_NONE` |
| `DOM_KIND_TEXT` | macro | `include/dom.h:262` | `#define DOM_KIND_TEXT` |
| `DOM_MAX_HANDLES` | macro | `include/dom.h:266` | `#define DOM_MAX_HANDLES` |
| `DOM_NODE_NONE` | macro | `include/dom.h:37` | `#define DOM_NODE_NONE` |
| `FREEDOM_DOM_H` | macro | `include/dom.h:2` | `#define FREEDOM_DOM_H` |
| `count` | function | `include/dom.h:70` | `* match count (which may exceed cap, so the caller can size a buffer). */ /* getElementsByTagName: the elements IN...` |
| `cycle` | function | `include/dom.h:217` | `* Rejects a cycle (child being an ancestor of parent). Invalid handle / self / cycle * => DOM_ERR_NULL_ARG. */...` |
| `document` | function | `include/dom.h:161` | `* repeated reads never grow the document (spec/dom.md 12). Copy it to keep it. */ const char...` |
| `dom_attribute_names` | function | `include/dom.h:155` | `size_t dom_attribute_names(const dom_index *idx, dom_node_id node, const char **names, size_t *lens, size_t cap);` |
| `dom_document_position` | function | `include/dom.h:128` | `size_t dom_document_position(const dom_index *idx, dom_node_id node);` |
| `dom_document_title` | function | `include/dom.h:165` | `const char *dom_document_title(const dom_index *idx, size_t *len);` |
| `dom_free` | function | `include/dom.h:48` | `void dom_free(dom_index *idx);` |
| `dom_get_attribute` | function | `include/dom.h:148` | `const char *dom_get_attribute(const dom_index *idx, dom_node_id node, const char *name, size_t *len);` |
| `dom_get_by_class` | function | `include/dom.h:77` | `size_t dom_get_by_class(const dom_index *idx, const char *cls, dom_node_id *out, size_t cap);` |
| `dom_get_by_tag` | function | `include/dom.h:75` | `size_t dom_get_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap);` |
| `dom_in_shadow_tree` | function | `include/dom.h:115` | `int dom_in_shadow_tree(const dom_index *idx, dom_node_id node);` |
| `dom_index` | type_alias | `include/dom.h:40` | `typedef struct dom_index dom_index;` |
| `dom_is_connected` | function | `include/dom.h:67` | `int dom_is_connected(const dom_index *idx, dom_node_id node);` |
| `dom_matches` | function | `include/dom.h:118` | `int dom_matches(const dom_index *idx, dom_node_id node, const char *selector);` |
| `dom_node_count` | function | `include/dom.h:51` | `size_t dom_node_count(const dom_index *idx);` |
| `dom_node_id` | type_alias | `include/dom.h:34` | `typedef uint32_t dom_node_id;` |
| `dom_node_kind` | function | `include/dom.h:269` | `int dom_node_kind(const dom_index *idx, dom_node_id node);` |
| `dom_place` | enum | `include/dom.h:235` | `` |
| `dom_precedes` | function | `include/dom.h:131` | `int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b);` |
| `dom_set_focus` | function | `include/dom.h:191` | `void dom_set_focus(dom_index *idx, dom_node_id node, int visible);` |
| `dom_set_shadow_top` | function | `include/dom.h:195` | `void dom_set_shadow_top(dom_index *idx, dom_node_id node, int on);` |
| `dom_set_sheet_off` | function | `include/dom.h:186` | `void dom_set_sheet_off(dom_index *idx, dom_node_id node, int off);` |
| `dom_sheet_off` | function | `include/dom.h:187` | `int dom_sheet_off(const dom_index *idx, dom_node_id node);` |
| `dom_status` | enum | `include/dom.h:26` | `` |
| `dom_tag_name` | function | `include/dom.h:145` | `const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len);` |
| `dom_tree_child_count` | function | `include/dom.h:284` | `uint32_t dom_tree_child_count(dom_index *idx, dom_node_id node, int elements);` |
| `dom_tree_query_selector_all` | function | `include/dom.h:111` | `size_t dom_tree_query_selector_all(const dom_index *idx, dom_node_id root, const char *selector, dom_node_id *out...` |
| `dom_tree_text_content` | function | `include/dom.h:286` | `const char *dom_tree_text_content(dom_index *idx, dom_node_id node, size_t *len);` |
| `element` | function | `include/dom.h:108` | `* every custom element (Reddit's login sent each field twice). The engine's own walks keep the * piercing variants...` |
| `index` | function | `include/dom.h:295` | `* stays valid in the index (not freed). Invalid handle / not-a-child => DOM_ERR_NULL_ARG. */ dom_status...` |
| `length` | function | `include/dom.h:320` | `* length (no children => an owned empty string). Uses a chain of fixed-size * blocks internally so there is no hard...` |
| `parent` | function | `include/dom.h:244` | `* child of parent (for the *_REF places) or an invalid handle => DOM_ERR_NULL_ARG. */ dom_status...` |
| `process` | function | `include/dom.h:327` | `* modules in the same process (style resolution). NULL for a bad or non-element * handle. Valid until the next...` |
| `sight` | function | `include/dom.h:332` | `* first sight (an innerHTML subtree has no handles until something asks). Registration * is not a tree change...` |
| `tree` | function | `include/dom.h:59` | `* tree (the index only grows, so a node a script removed is still registered and must not be * found);` |
| `valid` | function | `include/dom.h:170` | `* detached node stays valid (it just becomes unreachable from the root and is no * longer rendered). These never...` |
| `DD_FIELD_MAX` | macro | `include/dom_debug.h:28` | `#define DD_FIELD_MAX` |
| `FREEDOM_DOM_DEBUG_H` | macro | `include/dom_debug.h:2` | `#define FREEDOM_DOM_DEBUG_H` |
| `dd_format` | function | `include/dom_debug.h:36` | `size_t dd_format(const rd_doc *doc, char *out, size_t cap);` |
| `dd_format_css` | function | `include/dom_debug.h:41` | `size_t dd_format_css(const rd_doc *doc, char *out, size_t cap);` |
| `DL_ERR_OVERFLOW` | function | `include/download.h:81` | `* DL_ERR_OVERFLOW (out left empty). url/content_disposition NULL => absent. */ dl_status dl_pick_name(const char...` |
| `DL_FALLBACK_NAME` | macro | `include/download.h:30` | `#define DL_FALLBACK_NAME` |
| `DL_MAX_BYTES` | macro | `include/download.h:31` | `#define DL_MAX_BYTES` |
| `DL_NAME_MAX` | macro | `include/download.h:29` | `#define DL_NAME_MAX` |
| `FREEDOM_DOWNLOAD_H` | macro | `include/download.h:2` | `#define FREEDOM_DOWNLOAD_H` |
| `basename` | function | `include/download.h:86` | `* sanitized basename (a name still containing '/' is rejected => DL_ERR_OVERFLOW, * so the path can never escape...` |
| `dl_image_page` | function | `include/download.h:59` | `char *dl_image_page(const char *body, size_t len, const char *content_type, const char *path, size_t *out_len);` |
| `dl_is_image_page` | function | `include/download.h:64` | `int dl_is_image_page(const char *html, size_t len);` |
| `dl_is_text` | function | `include/download.h:47` | `int dl_is_text(const char *content_type);` |
| `dl_is_text_path` | function | `include/download.h:50` | `int dl_is_text_path(const char *path);` |
| `dl_original` | function | `include/download.h:68` | `char *dl_original(const char *html, size_t len, char *type, size_t type_cap, size_t *out_len);` |
| `dl_should_download` | function | `include/download.h:43` | `int dl_should_download(const char *content_type, const char *content_disposition);` |
| `dl_status` | enum | `include/download.h:33` | `` |
| `dl_text_page` | function | `include/download.h:54` | `char *dl_text_page(const char *body, size_t len, const char *title, size_t *out_len);` |
| `literal` | function | `include/download.h:72` | `* a static string literal (never freed). */ const char *dl_ext_for_type(const char *content_type);` |
| `EK_MAX_BYTES` | macro | `include/exact_key.h:15` | `#define EK_MAX_BYTES` |
| `FREEDOM_EXACT_KEY_H` | macro | `include/exact_key.h:2` | `#define FREEDOM_EXACT_KEY_H` |
| `ek_equal` | function | `include/exact_key.h:34` | `int ek_equal(const ek_key *a, const ek_key *b);` |
| `ek_free` | function | `include/exact_key.h:40` | `void ek_free(ek_key *k);` |
| `ek_init` | function | `include/exact_key.h:24` | `void ek_init(ek_key *k);` |
| `ek_key` | struct | `include/exact_key.h:17` | `` |
| `ek_put` | function | `include/exact_key.h:31` | `void ek_put(ek_key *k, const void *p, size_t len);` |
| `ek_reset` | function | `include/exact_key.h:27` | `void ek_reset(ek_key *k);` |
| `ek_swap` | function | `include/exact_key.h:37` | `void ek_swap(ek_key *a, ek_key *b);` |
| `FREEDOM_EXT_ACTION_H` | macro | `include/ext_action.h:6` | `#define FREEDOM_EXT_ACTION_H` |
| `XC_BADGE_MAX` | macro | `include/ext_action.h:16` | `#define XC_BADGE_MAX` |
| `XC_ICON_MAX` | macro | `include/ext_action.h:14` | `#define XC_ICON_MAX` |
| `XC_ICON_PX` | macro | `include/ext_action.h:13` | `#define XC_ICON_PX` |
| `XC_MAX_TABS` | macro | `include/ext_action.h:17` | `#define XC_MAX_TABS` |
| `XC_TITLE_MAX` | macro | `include/ext_action.h:15` | `#define XC_TITLE_MAX` |
| `xc_action` | type_alias | `include/ext_action.h:18` | `typedef struct xc_action xc_action;` |
| `xc_call` | function | `include/ext_action.h:43` | `int xc_call(xc_action *a, const char *what, const jsl_doc *d, int args, char **json, int *changed, const char **why);` |
| `xc_call_tab` | function | `include/ext_action.h:39` | `uint32_t xc_call_tab(const char *what, const jsl_doc *d, int args);` |
| `xc_free` | function | `include/ext_action.h:36` | `void xc_free(xc_action *a);` |
| `xc_new` | function | `include/ext_action.h:35` | `xc_action *xc_new(const jsl_doc *d, int root);` |
| `xc_tab_load` | function | `include/ext_action.h:49` | `void xc_tab_load(xc_action *a, uint32_t tab);` |
| `xc_tab_reset` | function | `include/ext_action.h:53` | `int xc_tab_reset(xc_action *a, uint32_t tab, int gone);` |
| `xc_view` | struct | `include/ext_action.h:22` | `` |
| `xc_view_of` | function | `include/ext_action.h:46` | `void xc_view_of(const xc_action *a, uint32_t tab, xc_view *out);` |
| `FREEDOM_EXT_API_H` | macro | `include/ext_api.h:8` | `#define FREEDOM_EXT_API_H` |
| `NULL` | function | `include/ext_api.h:160` | `* NULL (gone, disabled). *kept: the change must be stored (xa_storage_dump). */ char *xa_menu_clicked(xa_state *s...` |
| `XA_CALLER_BG` | macro | `include/ext_api.h:101` | `#define XA_CALLER_BG` |
| `XA_MAX_AREA` | macro | `include/ext_api.h:17` | `#define XA_MAX_AREA` |
| `XA_MAX_CALL` | macro | `include/ext_api.h:22` | `#define XA_MAX_CALL` |
| `XA_MAX_EXTS` | macro | `include/ext_api.h:16` | `#define XA_MAX_EXTS` |
| `XA_MAX_FILES` | macro | `include/ext_api.h:24` | `#define XA_MAX_FILES` |
| `XA_MAX_FRAMES` | macro | `include/ext_api.h:85` | `#define XA_MAX_FRAMES` |
| `XA_MAX_INJECT` | macro | `include/ext_api.h:25` | `#define XA_MAX_INJECT` |
| `XA_MAX_KEYS` | macro | `include/ext_api.h:18` | `#define XA_MAX_KEYS` |
| `XA_MAX_REGEX_RULES` | macro | `include/ext_api.h:21` | `#define XA_MAX_REGEX_RULES` |
| `XA_MAX_RULES` | macro | `include/ext_api.h:20` | `#define XA_MAX_RULES` |
| `XA_MAX_SCRIPTS` | macro | `include/ext_api.h:19` | `#define XA_MAX_SCRIPTS` |
| `XA_MAX_TABS` | macro | `include/ext_api.h:86` | `#define XA_MAX_TABS` |
| `XA_MAX_TARGETS` | macro | `include/ext_api.h:23` | `#define XA_MAX_TARGETS` |
| `XA_VERSION_MAX` | macro | `include/ext_api.h:84` | `#define XA_VERSION_MAX` |
| `id` | type_alias | `include/ext_api.h:71` | `typedef struct xa_frame { uint32_t id;` |
| `id` | type_alias | `include/ext_api.h:72` | `typedef struct xa_tab { uint32_t id;` |
| `res` | function | `include/ext_api.h:109` | `* the flags in *res (its json is moved into the reply: nothing to free in res). Anything that is * not a call...` |
| `rules` | function | `include/ext_api.h:130` | `* and *rules its dynamic then session rules (JSON array), both malloc'd. 0, or -1 (none set). */ /* The persistent...` |
| `xa_action_clicked` | function | `include/ext_api.h:154` | `char *xa_action_clicked(const xa_state *s, uint16_t ext, uint32_t id, size_t *len);` |
| `xa_action_view` | function | `include/ext_api.h:150` | `void xa_action_view(const xa_state *s, uint16_t ext, uint32_t tab, xc_view *out);` |
| `xa_add_ext` | function | `include/ext_api.h:92` | `int xa_add_ext(xa_state *s, uint16_t ext, const char *manifest, size_t len);` |
| `xa_call` | function | `include/ext_api.h:96` | `int xa_call(xa_state *s, uint16_t ext, const char *call, size_t len, xa_result *out);` |
| `xa_frame` | struct | `include/ext_api.h:71` | `` |
| `xa_free` | function | `include/ext_api.h:89` | `void xa_free(xa_state *s);` |
| `xa_grant_active_tab` | function | `include/ext_api.h:167` | `int xa_grant_active_tab(xa_state *s, uint16_t ext, uint32_t id);` |
| `xa_inject_message` | function | `include/ext_api.h:122` | `char *xa_inject_message(const xa_result *r, uint64_t id, const char *text, size_t len, const char *meta, size_t...` |
| `xa_may_inject` | function | `include/ext_api.h:117` | `int xa_may_inject(const xa_state *s, uint16_t ext, uint32_t uid);` |
| `xa_menu_rows` | function | `include/ext_api.h:157` | `size_t xa_menu_rows(const xa_state *s, uint16_t ext, const xu_ctx *c, xu_row *rows, size_t cap);` |
| `xa_net_state` | function | `include/ext_api.h:169` | `int xa_net_state(const xa_state *s, uint16_t ext, char **ids, size_t *ids_len, char **rules, size_t *rules_len);` |
| `xa_new` | function | `include/ext_api.h:88` | `xa_state *xa_new(void);` |
| `xa_result` | struct | `include/ext_api.h:29` | `` |
| `xa_result_free` | function | `include/ext_api.h:97` | `void xa_result_free(xa_result *r);` |
| `xa_scripts_manifest` | function | `include/ext_api.h:127` | `char *xa_scripts_manifest(const xa_state *s, uint16_t ext, size_t *len);` |
| `xa_set_caller` | function | `include/ext_api.h:102` | `void xa_set_caller(xa_state *s, uint32_t tab);` |
| `xa_set_next_tab` | function | `include/ext_api.h:105` | `void xa_set_next_tab(xa_state *s, uint32_t id);` |
| `xa_set_tabs` | function | `include/ext_api.h:143` | `int xa_set_tabs(xa_state *s, const xa_tab *tabs, size_t n);` |
| `xa_state` | type_alias | `include/ext_api.h:26` | `typedef struct xa_state xa_state;` |
| `xa_storage_restore` | function | `include/ext_api.h:139` | `int xa_storage_restore(xa_state *s, uint16_t ext, const uint8_t *img, size_t len);` |
| `xa_tab` | struct | `include/ext_api.h:72` | `` |
| `xa_tab_events` | function | `include/ext_api.h:147` | `char *xa_tab_events(const xa_state *s, uint16_t ext, size_t *len);` |
| `xa_tab_op` | enum | `include/ext_api.h:65` | `` |
| `FREEDOM_EXT_BUF_H` | macro | `include/ext_buf.h:6` | `#define FREEDOM_EXT_BUF_H` |
| `XB_MAX` | macro | `include/ext_buf.h:12` | `#define XB_MAX` |
| `xb` | struct | `include/ext_buf.h:14` | `` |
| `xb_put` | function | `include/ext_buf.h:16` | `static inline void xb_put(xb *b, const char *s, size_t l)` |
| `xb_puts` | function | `include/ext_buf.h:32` | `static inline void xb_puts(xb *b, const char *s)` |
| `xb_str` | function | `include/ext_buf.h:35` | `static inline void xb_str(xb *b, const char *s, size_t l)` |
| `FREEDOM_EXT_HOST_H` | macro | `include/ext_host.h:2` | `#define FREEDOM_EXT_HOST_H` |
| `XH_GATE_INIT` | macro | `include/ext_host.h:84` | `#define XH_GATE_INIT` |
| `XH_MAX_FILTER` | macro | `include/ext_host.h:22` | `#define XH_MAX_FILTER` |
| `XH_MAX_INBOX` | macro | `include/ext_host.h:19` | `#define XH_MAX_INBOX` |
| `XH_MAX_OUTBOX` | macro | `include/ext_host.h:20` | `#define XH_MAX_OUTBOX` |
| `ext` | type_alias | `include/ext_host.h:28` | `typedef struct xh_out { uint16_t ext;` |
| `mu` | type_alias | `include/ext_host.h:77` | `typedef struct xh_gate { pthread_mutex_t mu;` |
| `xh_filter_body` | function | `include/ext_host.h:72` | `int xh_filter_body(xh_group *g, const wr_request *r, unsigned wait_ms, uint16_t *ext, uint8_t **body, size_t *len);` |
| `xh_gate` | struct | `include/ext_host.h:77` | `` |
| `xh_gate_filter` | function | `include/ext_host.h:89` | `int xh_gate_filter(xh_gate *t, const wr_request *r, unsigned wait_ms, uint16_t *ext, uint8_t **body, size_t *len);` |
| `xh_gate_set` | function | `include/ext_host.h:85` | `void xh_gate_set(xh_gate *t, xh_group *g);` |
| `xh_group` | type_alias | `include/ext_host.h:23` | `typedef struct xh_group xh_group;` |
| `xh_group_fd` | function | `include/ext_host.h:50` | `int xh_group_fd(const xh_group *g);` |
| `xh_group_free` | function | `include/ext_host.h:92` | `void xh_group_free(xh_group *g);` |
| `xh_group_has` | function | `include/ext_host.h:53` | `int xh_group_has(const xh_group *g, uint16_t ext);` |
| `xh_group_post` | function | `include/ext_host.h:57` | `int xh_group_post(xh_group *g, uint16_t ext, const char *data, size_t len);` |
| `xh_group_start` | function | `include/ext_host.h:47` | `xh_group *xh_group_start(const wxs_store *s, const xh_net *net, int verbose);` |
| `xh_group_take` | function | `include/ext_host.h:60` | `size_t xh_group_take(xh_group *g, xh_out *out, size_t cap);` |
| `xh_net` | struct | `include/ext_host.h:37` | `` |
| `xh_out` | struct | `include/ext_host.h:28` | `` |
| `FREEDOM_EXT_INJECT_H` | macro | `include/ext_inject.h:2` | `#define FREEDOM_EXT_INJECT_H` |
| `XJ_BG` | macro | `include/ext_inject.h:18` | `#define XJ_BG` |
| `XJ_MAX_BYTES` | macro | `include/ext_inject.h:16` | `#define XJ_MAX_BYTES` |
| `XJ_MAX_ID` | macro | `include/ext_inject.h:17` | `#define XJ_MAX_ID` |
| `XJ_MAX_OPEN` | macro | `include/ext_inject.h:14` | `#define XJ_MAX_OPEN` |
| `XJ_MAX_TARGETS` | macro | `include/ext_inject.h:15` | `#define XJ_MAX_TARGETS` |
| `caller` | type_alias | `include/ext_inject.h:24` | `typedef struct xj_done { uint32_t caller;` |
| `id` | function | `include/ext_inject.h:35` | `* Returns its id (> 0), or 0 when the table is full, OOM or an argument is invalid. */ uint64_t xj_open(xj_table *t...` |
| `xj_answer` | function | `include/ext_inject.h:44` | `int xj_answer(xj_table *t, uint64_t id, uint32_t uid, uint16_t ext, const char *body, size_t blen, xj_done *out);` |
| `xj_bg_gone` | function | `include/ext_inject.h:51` | `void xj_bg_gone(xj_table *t, uint16_t ext);` |
| `xj_done` | struct | `include/ext_inject.h:24` | `` |
| `xj_done_free` | function | `include/ext_inject.h:54` | `void xj_done_free(xj_done *d);` |
| `xj_free` | function | `include/ext_inject.h:32` | `void xj_free(xj_table *t);` |
| `xj_gone` | function | `include/ext_inject.h:48` | `size_t xj_gone(xj_table *t, uint32_t uid, uint64_t id, xj_done *out, size_t cap);` |
| `xj_live` | function | `include/ext_inject.h:53` | `size_t xj_live(const xj_table *t);` |
| `xj_new` | function | `include/ext_inject.h:31` | `xj_table *xj_new(void);` |
| `xj_parse` | function | `include/ext_inject.h:40` | `int xj_parse(const char *d, size_t len, uint64_t *id, const char **body, size_t *blen);` |
| `xj_table` | type_alias | `include/ext_inject.h:19` | `typedef struct xj_table xj_table;` |
| `FREEDOM_EXT_INSTALL_H` | macro | `include/ext_install.h:2` | `#define FREEDOM_EXT_INSTALL_H` |
| `XI_FILE_MAX` | macro | `include/ext_install.h:21` | `#define XI_FILE_MAX` |
| `XI_ID_MAX` | macro | `include/ext_install.h:18` | `#define XI_ID_MAX` |
| `XI_NAME_MAX` | macro | `include/ext_install.h:19` | `#define XI_NAME_MAX` |
| `XI_PERMS_MAX` | macro | `include/ext_install.h:22` | `#define XI_PERMS_MAX` |
| `XI_STEM_MAX` | macro | `include/ext_install.h:17` | `#define XI_STEM_MAX` |
| `XI_VER_MAX` | macro | `include/ext_install.h:20` | `#define XI_VER_MAX` |
| `id` | type_alias | `include/ext_install.h:32` | `typedef struct xi_info { char id[XI_ID_MAX];` |
| `xi_info` | struct | `include/ext_install.h:33` | `` |
| `xi_offer` | function | `include/ext_install.h:44` | `int xi_offer(const char *url, const char *content_type);` |
| `xi_status` | enum | `include/ext_install.h:24` | `` |
| `xi_status_text` | function | `include/ext_install.h:54` | `const char *xi_status_text(xi_status st);` |
| `xi_stem` | function | `include/ext_install.h:51` | `int xi_stem(const char *id, char *out, size_t cap);` |
| `FREEDOM_EXT_MENU_H` | macro | `include/ext_menu.h:6` | `#define FREEDOM_EXT_MENU_H` |
| `XU_ID_MAX` | macro | `include/ext_menu.h:16` | `#define XU_ID_MAX` |
| `XU_LABEL_MAX` | macro | `include/ext_menu.h:17` | `#define XU_LABEL_MAX` |
| `XU_MAX_DEPTH` | macro | `include/ext_menu.h:14` | `#define XU_MAX_DEPTH` |
| `XU_MAX_ITEMS` | macro | `include/ext_menu.h:12` | `#define XU_MAX_ITEMS` |
| `XU_MAX_PATTERNS` | macro | `include/ext_menu.h:13` | `#define XU_MAX_PATTERNS` |
| `XU_TITLE_MAX` | macro | `include/ext_menu.h:15` | `#define XU_TITLE_MAX` |
| `label` | type_alias | `include/ext_menu.h:34` | `typedef struct xu_row { char label[XU_LABEL_MAX];` |
| `on` | type_alias | `include/ext_menu.h:30` | `typedef struct xu_ctx { unsigned on;` |
| `xu_clear` | function | `include/ext_menu.h:45` | `void xu_clear(xu_menu *m);` |
| `xu_click` | function | `include/ext_menu.h:57` | `char *xu_click(xu_menu *m, const char *id, const xu_ctx *c);` |
| `xu_create` | function | `include/ext_menu.h:48` | `int xu_create(xu_menu *m, const jsl_doc *d, int props, const char **why);` |
| `xu_ctx` | struct | `include/ext_menu.h:30` | `` |
| `xu_dump` | function | `include/ext_menu.h:60` | `char *xu_dump(const xu_menu *m);` |
| `xu_free` | function | `include/ext_menu.h:44` | `void xu_free(xu_menu *m);` |
| `xu_menu` | type_alias | `include/ext_menu.h:26` | `typedef struct xu_menu xu_menu;` |
| `xu_new` | function | `include/ext_menu.h:43` | `xu_menu *xu_new(void);` |
| `xu_remove` | function | `include/ext_menu.h:50` | `int xu_remove(xu_menu *m, const jsl_doc *d, int id, const char **why);` |
| `xu_restore` | function | `include/ext_menu.h:61` | `xu_menu *xu_restore(const char *json, size_t len);` |
| `xu_row` | struct | `include/ext_menu.h:35` | `` |
| `xu_rows` | function | `include/ext_menu.h:53` | `size_t xu_rows(const xu_menu *m, const xu_ctx *c, xu_row *rows, size_t cap);` |
| `xu_type` | enum | `include/ext_menu.h:25` | `` |
| `xu_update` | function | `include/ext_menu.h:49` | `int xu_update(xu_menu *m, const jsl_doc *d, int id, int props, const char **why);` |
| `FREEDOM_EXT_MSG_H` | macro | `include/ext_msg.h:2` | `#define FREEDOM_EXT_MSG_H` |
| `XM_BG_KEY_BASE` | macro | `include/ext_msg.h:21` | `#define XM_BG_KEY_BASE` |
| `XM_BG_UID` | macro | `include/ext_msg.h:18` | `#define XM_BG_UID` |
| `XM_MAX_GONE` | macro | `include/ext_msg.h:20` | `#define XM_MAX_GONE` |
| `XM_MAX_ID` | macro | `include/ext_msg.h:17` | `#define XM_MAX_ID` |
| `XM_MAX_MSG` | macro | `include/ext_msg.h:15` | `#define XM_MAX_MSG` |
| `XM_MAX_PENDING` | macro | `include/ext_msg.h:16` | `#define XM_MAX_PENDING` |
| `XM_MAX_PORTS` | macro | `include/ext_msg.h:19` | `#define XM_MAX_PORTS` |
| `id` | type_alias | `include/ext_msg.h:42` | `typedef struct xm_req { uint64_t id;` |
| `id` | type_alias | `include/ext_msg.h:55` | `typedef struct xm_port { uint64_t id;` |
| `kind` | type_alias | `include/ext_msg.h:24` | `typedef struct xm_parsed { char kind;` |
| `out` | function | `include/ext_msg.h:82` | `* answer is closed and copied to out (up to cap) so the asker can be told, and every port it * held is closed and...` |
| `r` | type_alias | `include/ext_msg.h:62` | `typedef struct xm_router { xm_req r[XM_MAX_PENDING];` |
| `to_bg` | type_alias | `include/ext_msg.h:96` | `typedef struct xm_delivery { int to_bg;` |
| `uid` | type_alias | `include/ext_msg.h:105` | `typedef struct xm_sender { uint32_t uid;` |
| `xm_bg_gone` | function | `include/ext_msg.h:87` | `size_t xm_bg_gone(xm_router *x, uint16_t ext, xm_req *out, size_t cap);` |
| `xm_close` | function | `include/ext_msg.h:79` | `int xm_close(xm_router *x, uint64_t id, uint32_t replier_uid, uint16_t ext, xm_req *out);` |
| `xm_delivery` | struct | `include/ext_msg.h:96` | `` |
| `xm_delivery_free` | function | `include/ext_msg.h:126` | `void xm_delivery_free(xm_delivery *d);` |
| `xm_format` | function | `include/ext_msg.h:37` | `size_t xm_format(char kind, uint64_t n, const char *json, size_t jl, char *out, size_t cap);` |
| `xm_from_bg` | function | `include/ext_msg.h:120` | `int xm_from_bg(xm_router *x, uint16_t ext, const char *d, size_t len, xm_delivery *out);` |
| `xm_from_window` | function | `include/ext_msg.h:116` | `int xm_from_window(xm_router *x, const xm_sender *s, uint16_t ext, const char *d, size_t len, xm_delivery *out);` |
| `xm_init` | function | `include/ext_msg.h:69` | `void xm_init(xm_router *x);` |
| `xm_live` | function | `include/ext_msg.h:89` | `size_t xm_live(const xm_router *x);` |
| `xm_notice` | function | `include/ext_msg.h:124` | `int xm_notice(const xm_req *q, xm_delivery *out);` |
| `xm_open` | function | `include/ext_msg.h:73` | `uint64_t xm_open(xm_router *x, xm_dir dir, uint32_t from_uid, uint32_t to_uid, uint64_t local, uint16_t ext);` |
| `xm_parse` | function | `include/ext_msg.h:33` | `int xm_parse(const char *d, size_t len, xm_parsed *out);` |
| `xm_parsed` | struct | `include/ext_msg.h:24` | `` |
| `xm_port` | struct | `include/ext_msg.h:55` | `` |
| `xm_ports_live` | function | `include/ext_msg.h:90` | `size_t xm_ports_live(const xm_router *x);` |
| `xm_req` | struct | `include/ext_msg.h:43` | `` |
| `xm_router` | struct | `include/ext_msg.h:63` | `` |
| `xm_sender` | struct | `include/ext_msg.h:105` | `` |
| `FREEDOM_EXT_PERSIST_H` | macro | `include/ext_persist.h:2` | `#define FREEDOM_EXT_PERSIST_H` |
| `XP_DIR` | macro | `include/ext_persist.h:20` | `#define XP_DIR` |
| `XP_MAX_BYTES` | macro | `include/ext_persist.h:22` | `#define XP_MAX_BYTES` |
| `XP_NAME_LEN` | macro | `include/ext_persist.h:21` | `#define XP_NAME_LEN` |
| `xp_file_name` | function | `include/ext_persist.h:33` | `int xp_file_name(const uint8_t key[LS_KEY_LEN], const char *ext_id, char out[XP_NAME_LEN + 1]);` |
| `xp_free` | function | `include/ext_persist.h:43` | `void xp_free(uint8_t *buf, size_t len);` |
| `xp_status` | enum | `include/ext_persist.h:24` | `` |
| `FREEDOM_EXT_PROMPT_H` | macro | `include/ext_prompt.h:2` | `#define FREEDOM_EXT_PROMPT_H` |
| `XPR_ARM_MS` | macro | `include/ext_prompt.h:23` | `#define XPR_ARM_MS` |
| `XPR_MAX_ROWS` | macro | `include/ext_prompt.h:19` | `#define XPR_MAX_ROWS` |
| `XPR_NAME_MAX` | macro | `include/ext_prompt.h:21` | `#define XPR_NAME_MAX` |
| `XPR_ROW_MAX` | macro | `include/ext_prompt.h:20` | `#define XPR_ROW_MAX` |
| `XPR_WIDTH` | macro | `include/ext_prompt.h:22` | `#define XPR_WIDTH` |
| `act` | type_alias | `include/ext_prompt.h:47` | `typedef struct xpr_button { xpr_act act;` |
| `panel` | type_alias | `include/ext_prompt.h:49` | `typedef struct xpr_panel { chl_rect panel;` |
| `stage` | type_alias | `include/ext_prompt.h:30` | `typedef struct xpr_in { xpr_stage stage;` |
| `text` | type_alias | `include/ext_prompt.h:40` | `typedef struct xpr_row { char text[XPR_ROW_MAX];` |
| `xpr_act` | enum | `include/ext_prompt.h:27` | `` |
| `xpr_armed` | function | `include/ext_prompt.h:73` | `int xpr_armed(uint64_t shown_ms, uint64_t now_ms);` |
| `xpr_build` | function | `include/ext_prompt.h:67` | `int xpr_build(const xpr_in *in, double win_w, double win_h, double anchor_x, double top, xpr_measure measure, void...` |
| `xpr_button` | struct | `include/ext_prompt.h:48` | `` |
| `xpr_font` | enum | `include/ext_prompt.h:29` | `` |
| `xpr_hit` | function | `include/ext_prompt.h:70` | `int xpr_hit(const xpr_panel *p, double x, double y);` |
| `xpr_in` | struct | `include/ext_prompt.h:31` | `` |
| `xpr_panel` | struct | `include/ext_prompt.h:50` | `` |
| `xpr_permission_text` | function | `include/ext_prompt.h:77` | `size_t xpr_permission_text(const char *p, size_t n, char *out, size_t cap);` |
| `xpr_row` | struct | `include/ext_prompt.h:41` | `` |
| `xpr_stage` | enum | `include/ext_prompt.h:25` | `` |
| `FBC_BASE_MAX` | macro | `include/fb_cmdline.h:17` | `#define FBC_BASE_MAX` |
| `FBC_ENTRY_MAX` | macro | `include/fb_cmdline.h:16` | `#define FBC_ENTRY_MAX` |
| `FBC_HIST_MAX` | macro | `include/fb_cmdline.h:15` | `#define FBC_HIST_MAX` |
| `FBC_LIST_NAMES` | macro | `include/fb_cmdline.h:18` | `#define FBC_LIST_NAMES` |
| `FREEDOM_FB_CMDLINE_H` | macro | `include/fb_cmdline.h:2` | `#define FREEDOM_FB_CMDLINE_H` |
| `fbc_complete_pick` | function | `include/fb_cmdline.h:51` | `size_t fbc_complete_pick(const char *names, const char *prefix, size_t plen, char *ins, size_t ins_cap, char *list...` |
| `fbc_complete_split` | function | `include/fb_cmdline.h:42` | `long fbc_complete_split(const char *text, size_t n, char *base, size_t cap, size_t *prefix_off);` |
| `fbc_filter` | enum | `include/fb_cmdline.h:54` | `` |
| `fbc_filter_label` | function | `include/fb_cmdline.h:64` | `const char *fbc_filter_label(int filter);` |
| `fbc_filter_next` | function | `include/fb_cmdline.h:63` | `int fbc_filter_next(int filter);` |
| `fbc_filter_passes` | function | `include/fb_cmdline.h:62` | `int fbc_filter_passes(int filter, int level);` |
| `fbc_history` | struct | `include/fb_cmdline.h:20` | `` |
| `fbc_history_free` | function | `include/fb_cmdline.h:28` | `void fbc_history_free(fbc_history *h);` |
| `fbc_history_init` | function | `include/fb_cmdline.h:27` | `void fbc_history_init(fbc_history *h);` |
| `fbc_history_next` | function | `include/fb_cmdline.h:38` | `const char *fbc_history_next(fbc_history *h);` |
| `fbc_history_prev` | function | `include/fb_cmdline.h:35` | `const char *fbc_history_prev(fbc_history *h, const char *cur, size_t curlen);` |
| `fbc_history_push` | function | `include/fb_cmdline.h:31` | `int fbc_history_push(fbc_history *h, const char *text, size_t len);` |
| `fbc_names_expr` | function | `include/fb_cmdline.h:46` | `size_t fbc_names_expr(const char *base, char *out, size_t cap);` |
| `FBP_EXPR_MAX` | macro | `include/fb_panes.h:31` | `#define FBP_EXPR_MAX` |
| `FBP_SELECTOR_MAX` | macro | `include/fb_panes.h:30` | `#define FBP_SELECTOR_MAX` |
| `FREEDOM_FB_PANES_H` | macro | `include/fb_panes.h:2` | `#define FREEDOM_FB_PANES_H` |
| `fbp_expr` | function | `include/fb_panes.h:57` | `size_t fbp_expr(int tab, const char *sel, size_t n, char *out, size_t cap);` |
| `fbp_is_pane` | function | `include/fb_panes.h:49` | `int fbp_is_pane(int tab);` |
| `fbp_js_quote` | function | `include/fb_panes.h:53` | `size_t fbp_js_quote(const char *s, size_t n, char *out, size_t cap);` |
| `fbp_tab` | enum | `include/fb_panes.h:17` | `` |
| `fbp_tab_at` | function | `include/fb_panes.h:46` | `int fbp_tab_at(double x, double cell_w, double pad_cells);` |
| `fbp_tab_from_name` | function | `include/fb_panes.h:37` | `int fbp_tab_from_name(const char *name);` |
| `fbp_tab_label` | function | `include/fb_panes.h:34` | `const char *fbp_tab_label(int tab);` |
| `fbp_tab_span` | function | `include/fb_panes.h:43` | `void fbp_tab_span(int tab, double cell_w, double pad_cells, double *x, double *w);` |
| `fbp_tab_wrap` | function | `include/fb_panes.h:40` | `int fbp_tab_wrap(int tab, int dir);` |
| `FREEDOM_FIND_TEXT_H` | macro | `include/find_text.h:8` | `#define FREEDOM_FIND_TEXT_H` |
| `FT_MATCH_MAX` | macro | `include/find_text.h:18` | `#define FT_MATCH_MAX` |
| `FT_QUERY_MAX` | macro | `include/find_text.h:17` | `#define FT_QUERY_MAX` |
| `end` | type_alias | `include/find_text.h:31` | `typedef struct ft_match { ft_pos start, end;` |
| `exist` | function | `include/find_text.h:42` | `* cap matches exist (truncated may be NULL). */ ft_status ft_search(const ft_piece *pieces, size_t n, const uint32_t...` |
| `find_text` | function | `include/find_text.h:2` | `* find_text (ft_) -- find in page over the rendered text (spec/find_text.md). * * Pure: no I/O, no global state...` |
| `ft_compile` | function | `include/find_text.h:39` | `size_t ft_compile(const char *q, size_t qlen, uint32_t *out, size_t cap);` |
| `ft_fold` | function | `include/find_text.h:35` | `uint32_t ft_fold(uint32_t cp);` |
| `ft_match` | struct | `include/find_text.h:31` | `` |
| `ft_piece` | struct | `include/find_text.h:24` | `` |
| `ft_pos` | struct | `include/find_text.h:30` | `` |
| `ft_span` | struct | `include/find_text.h:32` | `` |
| `ft_spans` | function | `include/find_text.h:48` | `size_t ft_spans(const ft_piece *pieces, size_t n, const ft_match *m, size_t nm, ft_span *out, size_t cap);` |
| `ft_status` | enum | `include/find_text.h:20` | `` |
| `ft_step` | function | `include/find_text.h:53` | `long ft_step(long cur, size_t n, int dir);` |
| `match` | type_alias | `include/find_text.h:32` | `typedef struct ft_span { size_t piece, start, end, match;` |
| `piece` | type_alias | `include/find_text.h:29` | `typedef struct ft_pos { size_t piece;` |
| `written` | function | `include/find_text.h:38` | `* number of code points written (<= cap, <= FT_QUERY_MAX);` |
| `FREEDOM_FLAT_TREE_H` | macro | `include/flat_tree.h:10` | `#define FREEDOM_FLAT_TREE_H` |
| `FT_FLAGS` | macro | `include/flat_tree.h:22` | `#define FT_FLAGS` |
| `FT_MAX_MOVES` | macro | `include/flat_tree.h:17` | `#define FT_MAX_MOVES` |
| `ft_is_top` | function | `include/flat_tree.h:34` | `static inline int ft_is_top(const lxb_dom_node_t *n)` |
| `ft_logical_parent` | function | `include/flat_tree.h:37` | `static inline lxb_dom_node_t *ft_logical_parent(const lxb_dom_node_t *n)` |
| `ft_mark_top` | function | `include/flat_tree.h:29` | `static inline void ft_mark_top(lxb_dom_node_t *n, int on)` |
| `ft_moves` | type_alias | `include/flat_tree.h:43` | `typedef struct ft_moves ft_moves;` |
| `ft_project` | function | `include/flat_tree.h:48` | `ft_moves *ft_project(lxb_dom_node_t *root);` |
| `ft_restore` | function | `include/flat_tree.h:51` | `void ft_restore(ft_moves *m);` |
| `ft_set_sheet_off` | function | `include/flat_tree.h:23` | `static inline void ft_set_sheet_off(lxb_dom_node_t *n, int off)` |
| `ft_sheet_off` | function | `include/flat_tree.h:27` | `static inline int ft_sheet_off(const lxb_dom_node_t *n)` |
| `FREEDOM_FLEX_LAYOUT_H` | macro | `include/flex_layout.h:2` | `#define FREEDOM_FLEX_LAYOUT_H` |
| `FX_AREA_MAX_CELLS` | macro | `include/flex_layout.h:177` | `#define FX_AREA_MAX_CELLS` |
| `FX_AREA_MAX_COLS` | macro | `include/flex_layout.h:176` | `#define FX_AREA_MAX_COLS` |
| `FX_AREA_MAX_ROWS` | macro | `include/flex_layout.h:175` | `#define FX_AREA_MAX_ROWS` |
| `FX_AREA_NAME_MAX` | macro | `include/flex_layout.h:178` | `#define FX_AREA_NAME_MAX` |
| `FX_ERR_NULL_ARG` | function | `include/flex_layout.h:277` | `* Returns FX_ERR_NULL_ARG (a required pointer NULL with n > 0), FX_ERR_RANGE * (negative h/avail, or n > FX_MAX_ITEMS);` |
| `FX_FLOAT_MIN_LINE` | macro | `include/flex_layout.h:257` | `#define FX_FLOAT_MIN_LINE` |
| `FX_GL_AUTO` | macro | `include/flex_layout.h:136` | `#define FX_GL_AUTO` |
| `FX_GL_LINE_MAX` | macro | `include/flex_layout.h:139` | `#define FX_GL_LINE_MAX` |
| `FX_GL_SPAN_BASE` | macro | `include/flex_layout.h:137` | `#define FX_GL_SPAN_BASE` |
| `FX_GL_SPAN_MAX` | macro | `include/flex_layout.h:138` | `#define FX_GL_SPAN_MAX` |
| `FX_GRID_COLS_MAX` | macro | `include/flex_layout.h:161` | `#define FX_GRID_COLS_MAX` |
| `FX_MAUTO_BOTTOM` | macro | `include/flex_layout.h:387` | `#define FX_MAUTO_BOTTOM` |
| `FX_MAUTO_TOP` | macro | `include/flex_layout.h:386` | `#define FX_MAUTO_TOP` |
| `FX_MAX_COLUMNS` | macro | `include/flex_layout.h:319` | `#define FX_MAX_COLUMNS` |
| `FX_MAX_ITEMS` | macro | `include/flex_layout.h:28` | `#define FX_MAX_ITEMS` |
| `basis` | type_alias | `include/flex_layout.h:51` | `typedef struct fx_item { double basis;` |
| `bottom` | type_alias | `include/flex_layout.h:263` | `typedef struct fx_float_rect { double top, bottom;` |
| `cols` | type_alias | `include/flex_layout.h:183` | `typedef struct fx_area_map { int rows, cols;` |
| `fx_abspos_static` | function | `include/flex_layout.h:37` | `void fx_abspos_static(int justify, int align, int direction, double cw, double ch, double w, double h, double *dx...` |
| `fx_area_map` | struct | `include/flex_layout.h:183` | `` |
| `fx_auto_min_size` | function | `include/flex_layout.h:314` | `double fx_auto_min_size(double min_content, double basis, double author_min, int scroll_container);` |
| `fx_autofill_count` | function | `include/flex_layout.h:158` | `size_t fx_autofill_count(double avail, double gap, double minw);` |
| `fx_cross_offset` | function | `include/flex_layout.h:403` | `double fx_cross_offset(double avail, double w, int align, int mauto_l, int mauto_r);` |
| `fx_float_rect` | struct | `include/flex_layout.h:263` | `` |
| `fx_grid_area_hash` | function | `include/flex_layout.h:192` | `unsigned fx_grid_area_hash(const char *name);` |
| `fx_grid_cell` | function | `include/flex_layout.h:91` | `void fx_grid_cell(size_t index, size_t ncols, size_t *row, size_t *col);` |
| `fx_grid_column_count` | function | `include/flex_layout.h:168` | `int fx_grid_column_count(int flow, int cols, int rows, size_t items);` |
| `fx_grid_line_parse` | function | `include/flex_layout.h:146` | `int fx_grid_line_parse(const char *v, int *start, int *end);` |
| `fx_grid_line_resolve` | function | `include/flex_layout.h:151` | `void fx_grid_line_resolve(int start, int end, int ntracks, int *pos0, int *span);` |
| `fx_hypothetical` | function | `include/flex_layout.h:62` | `double fx_hypothetical(double basis, double min, double max);` |
| `fx_item` | struct | `include/flex_layout.h:51` | `` |
| `fx_justify` | enum | `include/flex_layout.h:40` | `` |
| `fx_justify_name` | function | `include/flex_layout.h:370` | `const char *fx_justify_name(fx_justify j);` |
| `fx_result` | struct | `include/flex_layout.h:65` | `` |
| `fx_status` | enum | `include/flex_layout.h:70` | `` |
| `height` | function | `include/flex_layout.h:376` | `* used height (h_out);` |
| `it` | function | `include/flex_layout.h:393` | `* children that claim it (spec/flex_layout.md, tanda 44): proportionally to * grow[i] (x100) when any grows, else...` |
| `number` | function | `include/flex_layout.h:135` | `* line number (negative counts from the end). */ #define FX_GL_AUTO 0 #define FX_GL_SPAN_BASE (1 << 20) #define...` |
| `offset` | function | `include/flex_layout.h:210` | `* offset (from the content start, clamped to >= 0) to out_x[n]. The band does NOT wrap * (v1): an item that would...` |

Next: [SYMBOLS_p9.md](SYMBOLS_p9.md)
