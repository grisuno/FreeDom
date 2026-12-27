# Symbols (page 20 of 42)
Previous: [SYMBOLS_p19.md](SYMBOLS_p19.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `walk` | struct | `src/dnr_regex.c:565` | `` |
| `walk_from` | function | `src/dnr_regex.c:580` | `static int walk_from(const drx *r, const unsigned char *t, size_t len, size_t start, unsigned cha...` |
| `DT_MAX_CP` | macro | `src/doc_title.c:11` | `#define DT_MAX_CP` |
| `DT_REF_DIGITS` | macro | `src/doc_title.c:12` | `#define DT_REF_DIGITS` |
| `DT_REPLACEMENT` | macro | `src/doc_title.c:10` | `#define DT_REPLACEMENT` |
| `at_end_tag` | function | `src/doc_title.c:101` | `static int at_end_tag(const unsigned char *s, size_t i, size_t n, const char *name)` |
| `char_ref` | function | `src/doc_title.c:68` | `static size_t char_ref(const unsigned char *s, size_t n, uint32_t *cp)` |
| `dt_scan` | function | `src/doc_title.c:116` | `int dt_scan(const char *html, size_t len, char *out, size_t cap)` |
| `dt_writer` | struct | `src/doc_title.c:14` | `` |
| `find_end_tag` | function | `src/doc_title.c:110` | `static size_t find_end_tag(const unsigned char *s, size_t i, size_t n, const char *name)` |
| `is_ascii_space` | function | `src/doc_title.c:21` | `static int is_ascii_space(unsigned c)` |
| `lower` | function | `src/doc_title.c:25` | `static unsigned lower(unsigned c)` |
| `utf8_next` | function | `src/doc_title.c:59` | `static size_t utf8_next(const unsigned char *s, size_t n, uint32_t *cp)` |
| `DOM_QS_INLINE_SELECTORS` | macro | `src/dom.c:497` | `#define DOM_QS_INLINE_SELECTORS` |
| `DOM_QS_MAX_SELECTORS` | macro | `src/dom.c:498` | `#define DOM_QS_MAX_SELECTORS` |
| `IH_BLOCK_SIZE` | macro | `src/dom.c:1159` | `#define IH_BLOCK_SIZE` |
| `_POSIX_C_SOURCE` | macro | `src/dom.c:11` | `#define _POSIX_C_SOURCE` |
| `char_kind` | function | `src/dom.c:1334` | `static int char_kind(const lxb_dom_node_t *n)` |
| `connected_by_id` | function | `src/dom.c:429` | `static dom_node_id connected_by_id(const dom_index *idx, const char *id, int tree_only)` |
| `copy_ids` | function | `src/dom.c:453` | `static size_t copy_ids(const sm_entry *e, dom_node_id *out, size_t cap)` |
| `count` | function | `src/dom.c:562` | `* count (may exceed cap), and returns DOM_NODE_NONE. */ /* node_next, without entering a shadow r...` |
| `created` | function | `src/dom.c:983` | `static dom_status created(dom_index *idx, lxb_dom_element_t *el, const char *lower, size_t tlen, ...` |
| `dom_append_child` | function | `src/dom.c:1020` | `dom_status dom_append_child(dom_index *idx, dom_node_id parent, dom_node_id child)` |
| `dom_attribute_names` | function | `src/dom.c:802` | `size_t dom_attribute_names(const dom_index *idx, dom_node_id node,                            con...` |
| `dom_build` | function | `src/dom.c:299` | `dom_status dom_build(const hp_document *doc, dom_index **out)` |
| `dom_child_node` | function | `src/dom.c:1357` | `dom_node_id dom_child_node(dom_index *idx, dom_node_id node, int last)` |
| `dom_clone_node` | function | `src/dom.c:1280` | `dom_status dom_clone_node(dom_index *idx, dom_node_id node, int deep, dom_node_id *out_id)` |
| `dom_closest` | function | `src/dom.c:695` | `dom_node_id dom_closest(const dom_index *idx, dom_node_id node,                         const cha...` |
| `dom_create_char_node` | function | `src/dom.c:1412` | `dom_status dom_create_char_node(dom_index *idx, int kind, const char *text, size_t len,          ...` |
| `dom_create_element` | function | `src/dom.c:993` | `dom_status dom_create_element(dom_index *idx, const char *tag, dom_node_id *out_id)` |
| `dom_create_element_ns` | function | `src/dom.c:997` | `dom_status dom_create_element_ns(dom_index *idx, dom_ns ns, const char *tag, dom_node_id *out_id)` |
| `dom_document_position` | function | `src/dom.c:709` | `size_t dom_document_position(const dom_index *idx, dom_node_id node)` |
| `dom_document_title` | function | `src/dom.c:902` | `const char *dom_document_title(const dom_index *idx, size_t *len)` |
| `dom_first_child` | function | `src/dom.c:734` | `dom_node_id dom_first_child(const dom_index *idx, dom_node_id node)` |
| `dom_free` | function | `src/dom.c:341` | `void dom_free(dom_index *idx)` |
| `dom_get_attribute` | function | `src/dom.c:761` | `const char *dom_get_attribute(const dom_index *idx, dom_node_id node,                            ...` |
| `dom_get_by_class` | function | `src/dom.c:487` | `size_t dom_get_by_class(const dom_index *idx, const char *cls,                         dom_node_i...` |
| `dom_get_by_tag` | function | `src/dom.c:478` | `size_t dom_get_by_tag(const dom_index *idx, const char *tag,                       dom_node_id *o...` |
| `dom_get_connected_by_id` | function | `src/dom.c:421` | `dom_node_id dom_get_connected_by_id(const dom_index *idx, const char *id)` |
| `dom_get_element_by_id` | function | `src/dom.c:409` | `dom_node_id dom_get_element_by_id(const dom_index *idx, const char *id)` |
| `dom_get_inner_html` | function | `src/dom.c:1228` | `dom_status dom_get_inner_html(const dom_index *idx, dom_node_id node,                            ...` |
| `dom_get_tree_by_id` | function | `src/dom.c:425` | `dom_node_id dom_get_tree_by_id(const dom_index *idx, const char *id)` |
| `dom_handle_of_native` | function | `src/dom.c:1426` | `dom_node_id dom_handle_of_native(dom_index *idx, const void *native)` |
| `dom_in_shadow_tree` | function | `src/dom.c:666` | `int dom_in_shadow_tree(const dom_index *idx, dom_node_id node)` |
| `dom_index` | struct | `src/dom.c:222` | `` |
| `dom_insert_before` | function | `src/dom.c:1262` | `dom_status dom_insert_before(dom_index *idx, dom_node_id parent, dom_node_id child,              ...` |
| `dom_is_connected` | function | `src/dom.c:415` | `int dom_is_connected(const dom_index *idx, dom_node_id node)` |
| `dom_is_shadow_top` | function | `src/dom.c:370` | `int dom_is_shadow_top(const dom_index *idx, dom_node_id node)` |
| `dom_live_by_tag` | function | `src/dom.c:460` | `size_t dom_live_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap)` |
| `dom_matches` | function | `src/dom.c:684` | `int dom_matches(const dom_index *idx, dom_node_id node, const char *selector)` |
| `dom_move_children` | function | `src/dom.c:1300` | `dom_status dom_move_children(dom_index *idx, dom_node_id src, dom_node_id parent,                ...` |
| `dom_mutation_count` | function | `src/dom.c:357` | `uint64_t dom_mutation_count(const dom_index *idx)` |
| `dom_namespace` | function | `src/dom.c:1014` | `dom_ns dom_namespace(const dom_index *idx, dom_node_id node)` |
| `dom_native_node` | function | `src/dom.c:1432` | `const void *dom_native_node(const dom_index *idx, dom_node_id node)` |
| `dom_next_sibling` | function | `src/dom.c:742` | `dom_node_id dom_next_sibling(const dom_index *idx, dom_node_id node)` |
| `dom_node_at` | function | `src/dom.c:719` | `dom_node_id dom_node_at(const dom_index *idx, size_t position)` |
| `dom_node_count` | function | `src/dom.c:395` | `size_t dom_node_count(const dom_index *idx)` |
| `dom_node_kind` | function | `src/dom.c:1353` | `int dom_node_kind(const dom_index *idx, dom_node_id node)` |
| `dom_note_repaint` | function | `src/dom.c:378` | `void dom_note_repaint(dom_index *idx)` |
| `dom_parent` | function | `src/dom.c:724` | `dom_node_id dom_parent(const dom_index *idx, dom_node_id node)` |
| `dom_precedes` | function | `src/dom.c:714` | `int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b)` |
| `dom_query_selector` | function | `src/dom.c:636` | `dom_node_id dom_query_selector(const dom_index *idx, dom_node_id root,                           ...` |
| `dom_query_selector_all` | function | `src/dom.c:673` | `size_t dom_query_selector_all(const dom_index *idx, dom_node_id root,                            ...` |
| `dom_quirks` | function | `src/dom.c:353` | `int dom_quirks(const dom_index *idx)` |
| `dom_remove_attribute` | function | `src/dom.c:1074` | `dom_status dom_remove_attribute(dom_index *idx, dom_node_id node, const char *name)` |
| `dom_remove_child` | function | `src/dom.c:1035` | `dom_status dom_remove_child(dom_index *idx, dom_node_id parent, dom_node_id child)` |
| `dom_set_attribute` | function | `src/dom.c:1044` | `dom_status dom_set_attribute(dom_index *idx, dom_node_id node,                              const...` |
| `dom_set_custom_defined` | function | `src/dom.c:1454` | `dom_status dom_set_custom_defined(dom_index *idx, dom_node_id node)` |
| `dom_set_document_title` | function | `src/dom.c:953` | `dom_status dom_set_document_title(dom_index *idx, const char *text, size_t len)` |
| `dom_set_focus` | function | `src/dom.c:361` | `void dom_set_focus(dom_index *idx, dom_node_id node, int visible)` |
| `dom_set_inner_html` | function | `src/dom.c:1120` | `dom_status dom_set_inner_html(dom_index *idx, dom_node_id node,                               con...` |
| `dom_set_shadow_top` | function | `src/dom.c:372` | `void dom_set_shadow_top(dom_index *idx, dom_node_id node, int on)` |
| `dom_set_sheet_off` | function | `src/dom.c:382` | `void dom_set_sheet_off(dom_index *idx, dom_node_id node, int off)` |
| `dom_set_style_gate` | function | `src/dom.c:1094` | `void dom_set_style_gate(dom_index *idx, dom_style_ok_fn ok, void *ctx)` |
| `dom_set_text_content` | function | `src/dom.c:915` | `dom_status dom_set_text_content(dom_index *idx, dom_node_id node,                                ...` |
| `dom_sheet_off` | function | `src/dom.c:391` | `int dom_sheet_off(const dom_index *idx, dom_node_id node)` |
| `dom_sibling_node` | function | `src/dom.c:1364` | `dom_node_id dom_sibling_node(dom_index *idx, dom_node_id node, int prev)` |
| `dom_tag_name` | function | `src/dom.c:750` | `const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len)` |
| `dom_take_template_content` | function | `src/dom.c:1436` | `dom_status dom_take_template_content(dom_index *idx, dom_node_id tmpl, dom_node_id holder)` |
| `dom_text_content` | function | `src/dom.c:876` | `const char *dom_text_content(dom_index *idx, dom_node_id node, size_t *len)` |
| `dom_tree_child_count` | function | `src/dom.c:1392` | `uint32_t dom_tree_child_count(dom_index *idx, dom_node_id node, int elements)` |
| `dom_tree_child_node` | function | `src/dom.c:1386` | `dom_node_id dom_tree_child_node(dom_index *idx, dom_node_id node, int last, int elements)` |
| `dom_tree_query_selector` | function | `src/dom.c:646` | `dom_node_id dom_tree_query_selector(const dom_index *idx, dom_node_id root, const char *selector)` |
| `dom_tree_query_selector_all` | function | `src/dom.c:655` | `size_t dom_tree_query_selector_all(const dom_index *idx, dom_node_id root,                       ...` |
| `dom_tree_sibling_node` | function | `src/dom.c:1399` | `dom_node_id dom_tree_sibling_node(dom_index *idx, dom_node_id node, int prev, int elements)` |
| `dom_tree_text_content` | function | `src/dom.c:863` | `const char *dom_tree_text_content(dom_index *idx, dom_node_id node, size_t *len)` |
| `dom_write_attribute` | function | `src/dom.c:1100` | `dom_status dom_write_attribute(dom_index *idx, dom_node_id node, const char *name, const char *va...` |
| `drop_host_marks` | function | `src/dom.c:788` | `static size_t drop_host_marks(char *s, size_t n)` |
| `gate_styles` | function | `src/dom.c:1107` | `static int gate_styles(const dom_index *idx, lxb_dom_node_t *root)` |
| `handle_of` | function | `src/dom.c:1345` | `static dom_node_id handle_of(dom_index *idx, lxb_dom_node_t *n)` |
| `id_of` | function | `src/dom.c:501` | `static dom_node_id id_of(const dom_index *idx, const lxb_dom_node_t *node)` |
| `idx_push` | function | `src/dom.c:965` | `static dom_status idx_push(dom_index *idx, lxb_dom_node_t *node, dom_node_id *out_id)` |
| `ih_acc` | struct | `src/dom.c:1166` | `` |
| `ih_append` | function | `src/dom.c:1174` | `static lxb_status_t ih_append(const lxb_char_t *data, size_t len, void *ctx)` |
| `ih_block` | struct | `src/dom.c:1161` | `` |
| `ih_free` | function | `src/dom.c:1201` | `static void ih_free(ih_acc *a)` |
| `index_element` | function | `src/dom.c:262` | `static int index_element(dom_index *idx, lxb_dom_element_t *el, dom_node_id id)` |
| `index_subtree` | function | `src/dom.c:1084` | `static dom_status index_subtree(dom_index *idx, lxb_dom_node_t *sub)` |
| `node_in_document` | function | `src/dom.c:403` | `static int node_in_document(const lxb_dom_node_t *node)` |
| `node_matches_any` | function | `src/dom.c:553` | `static int node_matches_any(const lxb_dom_node_t *cn, const css_sel *sels, size_t nsel,          ...` |
| `node_next` | function | `src/dom.c:240` | `static lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` |
| `parse_selector_list` | function | `src/dom.c:511` | `static size_t parse_selector_list(const char *sel, css_sel *out, size_t cap)` |
| `pm_entry` | struct | `src/dom.c:156` | `` |
| `pm_free` | function | `src/dom.c:213` | `static void pm_free(ptrmap *m)` |
| `pm_get` | function | `src/dom.c:202` | `static int pm_get(const ptrmap *m, const void *key, dom_node_id *out)` |
| `pm_grow` | function | `src/dom.c:168` | `static int pm_grow(ptrmap *m)` |
| `pm_put` | function | `src/dom.c:185` | `static int pm_put(ptrmap *m, const void *key, dom_node_id id)` |
| `ptr_hash` | function | `src/dom.c:47` | `static size_t ptr_hash(const void *p)` |
| `ptrmap` | struct | `src/dom.c:162` | `` |
| `qs_list` | struct | `src/dom.c:613` | `` |
| `qs_list_done` | function | `src/dom.c:632` | `static void qs_list_done(qs_list *q)` |
| `qs_list_parse` | function | `src/dom.c:619` | `static void qs_list_parse(qs_list *q, const char *selector)` |
| `qs_walk` | function | `src/dom.c:582` | `static dom_node_id qs_walk(const dom_index *idx, dom_node_id root,                            con...` |
| `same_tree` | function | `src/dom.c:1374` | `static int same_tree(const lxb_dom_node_t *a, const lxb_dom_node_t *b)` |
| `sm_entry` | struct | `src/dom.c:57` | `` |
| `sm_entry_append` | function | `src/dom.c:72` | `static int sm_entry_append(sm_entry *e, dom_node_id id)` |
| `sm_find` | function | `src/dom.c:129` | `static const sm_entry *sm_find(const strmap *m, const char *key, size_t klen)` |
| `sm_free` | function | `src/dom.c:141` | `static void sm_free(strmap *m)` |
| `sm_grow` | function | `src/dom.c:84` | `static int sm_grow(strmap *m)` |
| `sm_put` | function | `src/dom.c:101` | `static int sm_put(strmap *m, const char *key, size_t klen, dom_node_id id)` |
| `strmap` | struct | `src/dom.c:66` | `` |
| `to_lower_buf` | function | `src/dom.c:35` | `static int to_lower_buf(const char *s, size_t n, char *out, size_t outcap)` |
| `top_slot` | struct | `src/dom.c:825` | `` |
| `tops_restore` | function | `src/dom.c:855` | `static void tops_restore(top_slot *t, size_t count)` |
| `tops_take` | function | `src/dom.c:827` | `static int tops_take(lxb_dom_node_t *root, top_slot **out, size_t *count)` |
| `tree_step` | function | `src/dom.c:1379` | `static lxb_dom_node_t *tree_step(lxb_dom_node_t *c, int back, int elements)` |
| `valid` | function | `src/dom.c:250` | `static int valid(const dom_index *idx, dom_node_id n)` |
| `dd_align_name` | function | `src/dom_debug.c:108` | `static const char *dd_align_name(int a)` |
| `dd_block_line` | function | `src/dom_debug.c:323` | `static void dd_block_line(dd_cursor *c, size_t i, const rd_block *b)` |
| `dd_border_style_name` | function | `src/dom_debug.c:228` | `static const char *dd_border_style_name(int s)` |
| `dd_box_line` | function | `src/dom_debug.c:261` | `static void dd_box_line(dd_cursor *c, size_t id, const pv_box_def *b)` |
| `dd_color` | function | `src/dom_debug.c:83` | `static void dd_color(dd_cursor *c, int rgb)` |
| `dd_cursor` | struct | `src/dom_debug.c:24` | `` |
| `dd_cursor_name` | function | `src/dom_debug.c:166` | `static const char *dd_cursor_name(int c)` |
| `dd_display_name` | function | `src/dom_debug.c:88` | `static const char *dd_display_name(int d)` |
| `dd_emit` | function | `src/dom_debug.c:36` | `static void dd_emit(dd_cursor *c, const char *s, size_t len)` |
| `dd_format` | function | `src/dom_debug.c:402` | `size_t dd_format(const rd_doc *doc, char *out, size_t cap)` |
| `dd_format_css` | function | `src/dom_debug.c:434` | `size_t dd_format_css(const rd_doc *doc, char *out, size_t cap)` |
| `dd_image_rendering_name` | function | `src/dom_debug.c:219` | `static const char *dd_image_rendering_name(int r)` |
| `dd_inset` | function | `src/dom_debug.c:204` | `static int dd_inset(int v)` |
| `dd_justify_name` | function | `src/dom_debug.c:96` | `static const char *dd_justify_name(int j)` |
| `dd_mix_blend_name` | function | `src/dom_debug.c:137` | `static const char *dd_mix_blend_name(int m)` |
| `dd_object_fit_name` | function | `src/dom_debug.c:208` | `static const char *dd_object_fit_name(int o)` |
| `dd_overflow_name` | function | `src/dom_debug.c:157` | `static const char *dd_overflow_name(int o)` |
| `dd_position_name` | function | `src/dom_debug.c:118` | `static const char *dd_position_name(int p)` |
| `dd_printf` | function | `src/dom_debug.c:48` | `static void dd_printf(dd_cursor *c, const char *fmt, ...)` |
| `dd_putc` | function | `src/dom_debug.c:31` | `static void dd_putc(dd_cursor *c, char ch)` |
| `dd_puts` | function | `src/dom_debug.c:40` | `static void dd_puts(dd_cursor *c, const char *s)` |
| `dd_text_overflow_name` | function | `src/dom_debug.c:199` | `static const char *dd_text_overflow_name(int t)` |
| `dd_visibility_name` | function | `src/dom_debug.c:129` | `static const char *dd_visibility_name(int v)` |
| `dd_w` | function | `src/dom_debug.c:80` | `static int dd_w(int v)` |
| `DL_ESC_MAX` | macro | `src/download.c:81` | `#define DL_ESC_MAX` |
| `DL_IMAGE_MAX_BYTES` | macro | `src/download.c:122` | `#define DL_IMAGE_MAX_BYTES` |
| `b64_value` | function | `src/download.c:170` | `static int b64_value(char c)` |
| `ci_find` | function | `src/download.c:21` | `static const char *ci_find(const char *hay, const char *needle)` |
| `copy_span` | function | `src/download.c:264` | `static void copy_span(const char *src, const char *end, char *buf, size_t bufsz)` |
| `dl_build_path` | function | `src/download.c:374` | `dl_status dl_build_path(const char *dir, const char *name, char *out, size_t outsz)` |
| `dl_check_size` | function | `src/download.c:392` | `dl_status dl_check_size(size_t len)` |
| `dl_ext_for_type` | function | `src/download.c:237` | `const char *dl_ext_for_type(const char *content_type)` |
| `dl_image_page` | function | `src/download.c:124` | `char *dl_image_page(const char *body, size_t len, const char *content_type, const char *path, siz...` |
| `dl_is_image_page` | function | `src/download.c:164` | `int dl_is_image_page(const char *html, size_t len)` |
| `dl_is_text` | function | `src/download.c:54` | `int dl_is_text(const char *content_type)` |
| `dl_is_text_path` | function | `src/download.c:65` | `int dl_is_text_path(const char *path)` |
| `dl_original` | function | `src/download.c:177` | `char *dl_original(const char *html, size_t len, char *type, size_t type_cap, size_t *out_len)` |
| `dl_pick_name` | function | `src/download.c:332` | `dl_status dl_pick_name(const char *url, const char *content_disposition,                        c...` |
| `dl_should_download` | function | `src/download.c:226` | `int dl_should_download(const char *content_type, const char *content_disposition)` |
| `dl_text_page` | function | `src/download.c:97` | `char *dl_text_page(const char *body, size_t len, const char *title, size_t *out_len)` |
| `ends_with` | function | `src/download.c:49` | `static int ends_with(const char *s, const char *tail)` |
| `escape_to` | function | `src/download.c:83` | `static size_t escape_to(char *o, const char *s, size_t n)` |
| `extract_disposition_name` | function | `src/download.c:275` | `static int extract_disposition_name(const char *cd, char *buf, size_t bufsz)` |
| `extract_url_name` | function | `src/download.c:313` | `static int extract_url_name(const char *url, char *buf, size_t bufsz)` |
| `has_extension` | function | `src/download.c:327` | `static int has_extension(const char *name)` |
| `lc` | function | `src/download.c:15` | `static int lc(int c)` |
| `media_type` | function | `src/download.c:35` | `static void media_type(const char *content_type, char *buf, size_t bufsz)` |
| `ek_equal` | function | `src/exact_key.c:36` | `int ek_equal(const ek_key *a, const ek_key *b)` |
| `ek_free` | function | `src/exact_key.c:48` | `void ek_free(ek_key *k)` |
| `ek_init` | function | `src/exact_key.c:6` | `void ek_init(ek_key *k)` |
| `ek_put` | function | `src/exact_key.c:19` | `void ek_put(ek_key *k, const void *p, size_t len)` |
| `ek_reset` | function | `src/exact_key.c:13` | `void ek_reset(ek_key *k)` |
| `ek_swap` | function | `src/exact_key.c:41` | `void ek_swap(ek_key *a, ek_key *b)` |
| `DEFAULT_BG` | macro | `src/ext_action.c:14` | `#define DEFAULT_BG` |
| `color_of` | function | `src/ext_action.c:262` | `static int color_of(const jsl_doc *d, int node, uint32_t *out)` |
| `contrast` | function | `src/ext_action.c:219` | `static uint32_t contrast(uint32_t bg)` |
| `declare` | function | `src/ext_action.c:213` | `static void declare(rec *r, unsigned what, int on)` |
| `done` | function | `src/ext_action.c:354` | `static int done(char **json, xb *b)` |
| `dup_n` | function | `src/ext_action.c:36` | `static char *dup_n(const char *s, size_t n)` |
| `icon_drop` | function | `src/ext_action.c:106` | `static void icon_drop(rec *r)` |
| `label` | function | `src/ext_action.c:44` | `static char *label(const char *s, size_t max)` |
| `level` | function | `src/ext_action.c:161` | `static const rec *level(const xc_action *a, uint32_t tab, unsigned what)` |
| `manifest_rec` | function | `src/ext_action.c:123` | `static int manifest_rec(rec *r, const jsl_doc *d, int root)` |
| `own_rec` | function | `src/ext_action.c:169` | `static rec *own_rec(xc_action *a, uint32_t tab)` |
| `package_path` | function | `src/ext_action.c:58` | `static char *package_path(const char *s, int query, int *oom)` |
| `pick_icon` | function | `src/ext_action.c:89` | `static const char *pick_icon(const jsl_doc *d, int node)` |
| `pixels_of` | function | `src/ext_action.c:317` | `static uint8_t *pixels_of(const jsl_doc *d, int node, int *w, int *h)` |
| `rec` | struct | `src/ext_action.c:16` | `` |
| `rec_clear` | function | `src/ext_action.c:115` | `static void rec_clear(rec *r)` |
| `say` | function | `src/ext_action.c:360` | `static int say(char **json, const char *text, int quoted)` |
| `say_color` | function | `src/ext_action.c:367` | `static int say_color(char **json, uint32_t c)` |
| `set_color` | function | `src/ext_action.c:305` | `static int set_color(xc_action *a, uint32_t tab, unsigned what, const jsl_doc *d, int v, const ch...` |
| `set_icon` | function | `src/ext_action.c:330` | `static int set_icon(xc_action *a, uint32_t tab, const jsl_doc *d, int det, const char **why)` |
| `set_text` | function | `src/ext_action.c:286` | `static int set_text(xc_action *a, uint32_t tab, unsigned what, const jsl_doc *d, int v, const cha...` |
| `tab` | type_alias | `src/ext_action.c:15` | `typedef struct rec { uint32_t tab;` |
| `tab_rec` | function | `src/ext_action.c:155` | `static const rec *tab_rec(const xc_action *a, uint32_t tab)` |
| `takes_id` | function | `src/ext_action.c:247` | `static int takes_id(const char *what)` |
| `text_of` | function | `src/ext_action.c:82` | `static const char *text_of(const jsl_doc *d, int node)` |
| `xc_action` | struct | `src/ext_action.c:29` | `` |
| `xc_call` | function | `src/ext_action.c:373` | `int xc_call(xc_action *a, const char *what, const jsl_doc *d, int args, char **json, int *changed...` |
| `xc_call_tab` | function | `src/ext_action.c:253` | `uint32_t xc_call_tab(const char *what, const jsl_doc *d, int args)` |
| `xc_free` | function | `src/ext_action.c:146` | `void xc_free(xc_action *a)` |
| `xc_new` | function | `src/ext_action.c:140` | `xc_action *xc_new(const jsl_doc *d, int root)` |
| `xc_tab_load` | function | `src/ext_action.c:187` | `void xc_tab_load(xc_action *a, uint32_t tab)` |
| `xc_tab_reset` | function | `src/ext_action.c:194` | `int xc_tab_reset(xc_action *a, uint32_t tab, int gone)` |
| `xc_view_of` | function | `src/ext_action.c:224` | `void xc_view_of(const xc_action *a, uint32_t tab, xc_view *out)` |
| `XA_IMG_MAGIC` | macro | `src/ext_api.c:1668` | `#define XA_IMG_MAGIC` |
| `XA_IMG_MENUS` | macro | `src/ext_api.c:1670` | `#define XA_IMG_MENUS` |
| `XA_IMG_VERSION` | macro | `src/ext_api.c:1669` | `#define XA_IMG_VERSION` |
| `XA_NO_ACCESS` | macro | `src/ext_api.c:862` | `#define XA_NO_ACCESS` |
| `action` | function | `src/ext_api.c:1453` | `static int action(const xa_state *s, xa_ext *x, const char *what, const jsl_doc *d, int args, xa_...` |
| `actions_follow` | function | `src/ext_api.c:1469` | `static void actions_follow(xa_state *s, const xa_tabrec *o, const xa_tabrec *t)` |
| `add_target` | function | `src/ext_api.c:856` | `static void add_target(xa_result *o, uint32_t uid, uint32_t frame)` |
| `answer` | function | `src/ext_api.c:263` | `static int answer(xa_result *o, const char *json)` |
| `answer_b` | function | `src/ext_api.c:271` | `static int answer_b(xa_result *o, xb *b)` |
| `area_drop` | function | `src/ext_api.c:390` | `static void area_drop(xa_area *a, long i)` |
| `area_find` | function | `src/ext_api.c:279` | `static long area_find(const xa_area *a, const char *k, size_t kl)` |
| `area_free` | function | `src/ext_api.c:138` | `static void area_free(xa_area *a)` |
| `b` | type_alias | `src/ext_api.c:1228` | `typedef struct evs { xb b;` |
| `covers` | function | `src/ext_api.c:465` | `static int covers(const xa_sl *origins, const char *want)` |
| `cs_find` | function | `src/ext_api.c:647` | `static long cs_find(const xa_ext *x, int ns, const char *id)` |
| `cs_free` | function | `src/ext_api.c:144` | `static void cs_free(xa_cs *c)` |
| `cs_list` | function | `src/ext_api.c:920` | `static int cs_list(const xa_ext *x, const jsl_doc *d, int a0, int ns, xa_result *o)` |
| `cs_register` | function | `src/ext_api.c:759` | `static int cs_register(xa_ext *x, const jsl_doc *d, int list, int update, int ns, xa_result *o)` |
| `cs_take` | function | `src/ext_api.c:672` | `static int cs_take(const jsl_doc *d, int c, xa_cs *cs, const char **why)` |
| `cs_unregister` | function | `src/ext_api.c:934` | `static int cs_unregister(xa_ext *x, const jsl_doc *d, int a0, int ns, xa_result *o)` |
| `dnr` | function | `src/ext_api.c:590` | `static int dnr(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)` |
| `dupn` | function | `src/ext_api.c:73` | `static char *dupn(const char *s, size_t n)` |
| `dups` | function | `src/ext_api.c:1184` | `static char *dups(const char *t)` |
| `ev_close` | function | `src/ext_api.c:1236` | `static void ev_close(evs *e)` |
| `ev_nav` | function | `src/ext_api.c:1245` | `static void ev_nav(evs *e, const char *name, uint32_t tab, uint32_t frame, const char *url)` |
| `ev_open` | function | `src/ext_api.c:1231` | `static void ev_open(evs *e, const char *name)` |
| `ev_tab` | function | `src/ext_api.c:1270` | `static void ev_tab(evs *e, const xa_tabrec *o, const xa_tabrec *t)` |
| `ev_updated` | function | `src/ext_api.c:1255` | `static void ev_updated(evs *e, const xa_tabrec *t, const char *status, int url, int title)` |
| `evs` | struct | `src/ext_api.c:1229` | `` |
| `ext_clear` | function | `src/ext_api.c:163` | `static void ext_clear(xa_ext *x)` |
| `fail` | function | `src/ext_api.c:254` | `static int fail(xa_result *o, const char *msg)` |
| `frame_url` | function | `src/ext_api.c:841` | `static const char *frame_url(const xa_tabrec *t, const xa_framerec *f)` |
| `get_u32` | function | `src/ext_api.c:1677` | `static uint32_t get_u32(const uint8_t *p)` |
| `id` | type_alias | `src/ext_api.c:35` | `typedef struct xa_rule { long id;` |
| `id` | type_alias | `src/ext_api.c:57` | `typedef struct xa_framerec { uint32_t id;` |
| `id` | type_alias | `src/ext_api.c:59` | `typedef struct xa_tabrec { uint32_t id;` |
| `inject` | function | `src/ext_api.c:866` | `static int inject(const xa_state *s, const xa_ext *x, const jsl_doc *d, int det, int css, xa_resu...` |
| `is_origin` | function | `src/ext_api.c:191` | `static int is_origin(const char *p)` |
| `is_regex_rule` | function | `src/ext_api.c:525` | `static int is_regex_rule(const char *json)` |
| `may_run` | function | `src/ext_api.c:829` | `static int may_run(const xa_ext *x, const xa_tabrec *t, const char *url)` |
| `menus` | function | `src/ext_api.c:1437` | `static int menus(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)` |
| `notify` | function | `src/ext_api.c:1359` | `static int notify(const xa_ext *x, const jsl_doc *d, int args, xa_result *o)` |
| `ok_json` | function | `src/ext_api.c:248` | `static void ok_json(xa_result *o, xb *b)` |
| `on` | type_alias | `src/ext_api.c:38` | `typedef struct xa_ext { int on;` |
| `permissions` | function | `src/ext_api.c:483` | `static int permissions(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)` |
| `props_url` | function | `src/ext_api.c:1061` | `static int props_url(const jsl_doc *d, int props, char **out)` |
| `put_change` | function | `src/ext_api.c:331` | `static void put_change(xb *ch, const char *k, size_t kl, const char *ov, size_t ol, const char *n...` |
| `put_cs` | function | `src/ext_api.c:728` | `static void put_cs(xb *b, const xa_cs *c, int manifest)` |
| `put_kv` | function | `src/ext_api.c:285` | `static void put_kv(xb *b, int *first, const char *k, size_t kl, const char *v, size_t vl)` |
| `put_nav` | function | `src/ext_api.c:1238` | `static void put_nav(xb *b, uint32_t tab, uint32_t frame, const char *url)` |
| `put_new_tab` | function | `src/ext_api.c:1072` | `static void put_new_tab(xb *b, const xa_state *s, const xa_ext *x, const char *url, int front)` |
| `put_sl` | function | `src/ext_api.c:132` | `static void put_sl(xb *b, const xa_sl *l)` |
| `put_sources` | function | `src/ext_api.c:716` | `static void put_sources(xb *b, const xa_sl *l, uint32_t code, int objs)` |
| `put_tab` | function | `src/ext_api.c:984` | `static void put_tab(xb *b, const xa_ext *x, const xa_tabrec *t)` |
| `put_u32` | function | `src/ext_api.c:1672` | `static void put_u32(xb *b, size_t v)` |
| `registered` | function | `src/ext_api.c:958` | `static int registered(xa_ext *x, const char *what, int ns, const jsl_doc *d, int args, xa_result *o)` |
| `rules_free` | function | `src/ext_api.c:156` | `static void rules_free(xa_rules *r)` |
| `rules_get` | function | `src/ext_api.c:507` | `static int rules_get(const xa_rules *r, const jsl_doc *d, int filter, xa_result *o)` |
| `rules_has` | function | `src/ext_api.c:502` | `static int rules_has(const xa_rules *r, long id)` |
| `rules_update` | function | `src/ext_api.c:528` | `static int rules_update(xa_rules *r, const xa_rules *other, const jsl_doc *d, int opt, xa_result *o)` |
| `scripting` | function | `src/ext_api.c:945` | `static int scripting(const xa_state *s, xa_ext *x, const char *what, const jsl_doc *d, int args, ...` |
| `sl_add` | function | `src/ext_api.c:106` | `static int sl_add(xa_sl *l, const char *s, size_t n)` |
| `sl_free` | function | `src/ext_api.c:99` | `static void sl_free(xa_sl *l)` |
| `sl_from` | function | `src/ext_api.c:121` | `static int sl_from(const jsl_doc *d, int node, xa_sl *l)` |
| `sl_has` | function | `src/ext_api.c:115` | `static int sl_has(const xa_sl *l, const char *s)` |
| `sources_from` | function | `src/ext_api.c:654` | `static int sources_from(const jsl_doc *d, int a, xa_sl *l, uint32_t *code)` |
| `st_get` | function | `src/ext_api.c:293` | `static int st_get(xa_area *a, const jsl_doc *d, int arg, xa_result *o)` |
| `st_op` | function | `src/ext_api.c:413` | `static int st_op(xa_area *a, const char *what, const jsl_doc *d, int a0, xa_result *o, xb *ch)` |
| `st_remove` | function | `src/ext_api.c:398` | `static int st_remove(xa_area *a, const jsl_doc *d, int arg, xa_result *o, xb *ch)` |
| `st_set` | function | `src/ext_api.c:341` | `static int st_set(xa_area *a, const jsl_doc *d, int arg, xa_result *o, xb *ch)` |
| `started` | function | `src/ext_api.c:1423` | `static int started(const xa_state *s, xa_ext *x, xa_result *o)` |
| `storage` | function | `src/ext_api.c:421` | `static int storage(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)` |
| `tab_arg` | function | `src/ext_api.c:1028` | `static const xa_tabrec *tab_arg(const xa_state *s, const jsl_doc *d, int a)` |
| `tab_of` | function | `src/ext_api.c:82` | `static const xa_tabrec *tab_of(const xa_tabrec *v, size_t n, uint32_t id)` |
| `tab_passes` | function | `src/ext_api.c:1001` | `static int tab_passes(const xa_ext *x, const xa_tabrec *t, const jsl_doc *d, int q)` |
| `tab_same` | function | `src/ext_api.c:1175` | `static int tab_same(const xa_tabrec *a, const xa_tab *b)` |
| `tab_url` | function | `src/ext_api.c:1040` | `static int tab_url(const char *u, size_t n, char **out)` |
| `tab_visible` | function | `src/ext_api.c:974` | `static int tab_visible(const xa_ext *x, const xa_tabrec *t)` |
| `tabs` | function | `src/ext_api.c:1093` | `static int tabs(const xa_state *s, const xa_ext *x, const char *what, const jsl_doc *d, int args,...` |
| `tabs_free` | function | `src/ext_api.c:87` | `static void tabs_free(xa_tablist *l)` |
| `version_ok` | function | `src/ext_api.c:196` | `static int version_ok(const char *v, size_t n)` |
| `wanted` | function | `src/ext_api.c:817` | `static int wanted(const jsl_doc *d, int filter, const char *id)` |
| `web_navigation` | function | `src/ext_api.c:1374` | `static int web_navigation(const xa_state *s, const xa_ext *x, const char *what, const jsl_doc *d,...` |
| `xa_action_clicked` | function | `src/ext_api.c:1345` | `char *xa_action_clicked(const xa_state *s, uint16_t ext, uint32_t id, size_t *len)` |
| `xa_action_view` | function | `src/ext_api.c:1464` | `void xa_action_view(const xa_state *s, uint16_t ext, uint32_t tab, xc_view *out)` |
| `xa_add_ext` | function | `src/ext_api.c:204` | `int xa_add_ext(xa_state *s, uint16_t ext, const char *manifest, size_t len)` |
| `xa_area` | struct | `src/ext_api.c:20` | `` |
| `xa_call` | function | `src/ext_api.c:1503` | `int xa_call(xa_state *s, uint16_t ext, const char *call, size_t len, xa_result *out)` |
| `xa_cs` | struct | `src/ext_api.c:23` | `` |
| `xa_ext` | struct | `src/ext_api.c:39` | `` |
| `xa_framerec` | struct | `src/ext_api.c:58` | `` |
| `xa_free` | function | `src/ext_api.c:181` | `void xa_free(xa_state *s)` |
| `xa_grant_active_tab` | function | `src/ext_api.c:1398` | `int xa_grant_active_tab(xa_state *s, uint16_t ext, uint32_t id)` |
| `xa_inject_message` | function | `src/ext_api.c:1591` | `char *xa_inject_message(const xa_result *r, uint64_t id, const char *text, size_t len, const char...` |
| `xa_kv` | struct | `src/ext_api.c:19` | `` |
| `xa_may_inject` | function | `src/ext_api.c:845` | `int xa_may_inject(const xa_state *s, uint16_t ext, uint32_t uid)` |
| `xa_menu_clicked` | function | `src/ext_api.c:1482` | `char *xa_menu_clicked(xa_state *s, uint16_t ext, const char *id, const xu_ctx *c, uint32_t tab, i...` |
| `xa_menu_rows` | function | `src/ext_api.c:1478` | `size_t xa_menu_rows(const xa_state *s, uint16_t ext, const xu_ctx *c, xu_row *rows, size_t cap)` |
| `xa_net_state` | function | `src/ext_api.c:1634` | `int xa_net_state(const xa_state *s, uint16_t ext, char **ids, size_t *ids_len, char **rules, size...` |
| `xa_new` | function | `src/ext_api.c:179` | `xa_state *xa_new(void)` |
| `xa_result_free` | function | `src/ext_api.c:1610` | `void xa_result_free(xa_result *r)` |
| `xa_rule` | struct | `src/ext_api.c:36` | `` |
| `xa_rules` | struct | `src/ext_api.c:37` | `` |
| `xa_scripts_manifest` | function | `src/ext_api.c:1621` | `char *xa_scripts_manifest(const xa_state *s, uint16_t ext, size_t *len)` |
| `xa_set_caller` | function | `src/ext_api.c:1418` | `void xa_set_caller(xa_state *s, uint32_t tab)` |
| `xa_set_next_tab` | function | `src/ext_api.c:1414` | `void xa_set_next_tab(xa_state *s, uint32_t id)` |
| `xa_set_tabs` | function | `src/ext_api.c:1186` | `int xa_set_tabs(xa_state *s, const xa_tab *t, size_t n)` |
| `xa_sl` | struct | `src/ext_api.c:21` | `` |
| `xa_state` | struct | `src/ext_api.c:70` | `` |
| `xa_storage_dump` | function | `src/ext_api.c:1681` | `uint8_t *xa_storage_dump(const xa_state *s, uint16_t ext, size_t *len)` |
| `xa_storage_restore` | function | `src/ext_api.c:1721` | `int xa_storage_restore(xa_state *s, uint16_t ext, const uint8_t *img, size_t len)` |
| `xa_tab_events` | function | `src/ext_api.c:1312` | `char *xa_tab_events(const xa_state *s, uint16_t ext, size_t *len)` |
| `xa_tablist` | struct | `src/ext_api.c:68` | `` |
| `xa_tabrec` | struct | `src/ext_api.c:59` | `` |
| `xa_wire` | function | `src/ext_api.c:1546` | `int xa_wire(xa_state *s, uint16_t ext, const char *d, size_t len, char **reply, size_t *rlen,    ...` |
| `_GNU_SOURCE` | macro | `src/ext_host.c:6` | `#define _GNU_SOURCE` |
| `answered_locked` | function | `src/ext_host.c:443` | `static wr_verdict answered_locked(xh_host *h, xh_wait *w, uint64_t dl)` |
| `ask_locked` | function | `src/ext_host.c:467` | `static wr_verdict ask_locked(xh_host *h, wr_event ev, const wr_request *r, unsigned wait_ms, char...` |
| `emit_locked` | function | `src/ext_host.c:94` | `static void emit_locked(xh_group *g, uint16_t ext, const char *data, size_t len)` |
| `filter_locked` | function | `src/ext_host.c:486` | `static int filter_locked(xh_host *h, const wr_request *r, unsigned wait_ms, uint8_t **body, size_...` |
| `filter_none` | function | `src/ext_host.c:460` | `static void filter_none(xh_host *h, uint64_t id)` |
| `gate_in` | function | `src/ext_host.c:565` | `static xh_group *gate_in(xh_gate *t)` |
| `gate_out` | function | `src/ext_host.c:573` | `static void gate_out(xh_gate *t)` |
| `group_stopping` | function | `src/ext_host.c:221` | `static int group_stopping(void *g)` |
| `host_main` | function | `src/ext_host.c:258` | `static void *host_main(void *arg)` |
| `host_of` | function | `src/ext_host.c:399` | `static xh_host *host_of(const xh_group *g, uint16_t ext)` |
| `id` | type_alias | `src/ext_host.c:54` | `typedef struct xh_wait { uint64_t id;` |
| `now_ms` | function | `src/ext_host.c:87` | `static uint64_t now_ms(void)` |
| `package_path` | function | `src/ext_host.c:193` | `static int package_path(const char *doc, const char *ref, char *out, size_t cap)` |
| `piece_add` | function | `src/ext_host.c:119` | `static int piece_add(xh_wait *w, const char *b64, size_t n)` |
| `post_locked` | function | `src/ext_host.c:414` | `static int post_locked(xh_host *h, const char *data, size_t len)` |
| `serve_background` | function | `src/ext_host.c:232` | `static int serve_background(void *ctx, const char *method, const char *url, const char *body, siz...` |
| `wait_answer` | function | `src/ext_host.c:435` | `static int wait_answer(xh_group *g, uint64_t dl)` |
| `wait_of` | function | `src/ext_host.c:112` | `static xh_wait *wait_of(xh_group *g, uint64_t id, uint16_t ext)` |
| `web_request_locked` | function | `src/ext_host.c:136` | `static int web_request_locked(xh_group *g, uint16_t ext, const char *d, size_t len)` |
| `xh_filter_body` | function | `src/ext_host.c:507` | `int xh_filter_body(xh_group *g, const wr_request *r, unsigned wait_ms, uint16_t *ext, uint8_t **b...` |
| `xh_gate_filter` | function | `src/ext_host.c:590` | `int xh_gate_filter(xh_gate *t, const wr_request *r, unsigned wait_ms, uint16_t *ext, uint8_t **bo...` |
| `xh_gate_request` | function | `src/ext_host.c:579` | `wr_verdict xh_gate_request(xh_gate *t, wr_event ev, wr_request *r, unsigned wait_ms, uint16_t *ex...` |
| `xh_gate_set` | function | `src/ext_host.c:548` | `void xh_gate_set(xh_gate *t, xh_group *g)` |
| `xh_group` | struct | `src/ext_host.c:70` | `` |
| `xh_group_fd` | function | `src/ext_host.c:397` | `int xh_group_fd(const xh_group *g)` |
| `xh_group_free` | function | `src/ext_host.c:613` | `void xh_group_free(xh_group *g)` |
| `xh_group_has` | function | `src/ext_host.c:405` | `int xh_group_has(const xh_group *g, uint16_t ext)` |
| `xh_group_post` | function | `src/ext_host.c:425` | `int xh_group_post(xh_group *g, uint16_t ext, const char *data, size_t len)` |
| `xh_group_start` | function | `src/ext_host.c:345` | `xh_group *xh_group_start(const wxs_store *s, const xh_net *net, int verbose)` |
| `xh_group_take` | function | `src/ext_host.c:598` | `size_t xh_group_take(xh_group *g, xh_out *out, size_t cap)` |
| `xh_host` | struct | `src/ext_host.c:32` | `` |
| `xh_msg` | struct | `src/ext_host.c:30` | `` |
| `xh_wait` | struct | `src/ext_host.c:54` | `` |
| `xh_web_request` | function | `src/ext_host.c:519` | `wr_verdict xh_web_request(xh_group *g, wr_event ev, wr_request *r, unsigned wait_ms, uint16_t *ex...` |
| `call` | type_alias | `src/ext_inject.c:20` | `typedef struct xj_slot { uint64_t id, call;` |
| `finish` | function | `src/ext_inject.c:95` | `static int finish(xj_slot *s, xj_done *out)` |
| `frame` | type_alias | `src/ext_inject.c:13` | `typedef struct xj_target { uint32_t uid, frame;` |
| `json_ok` | function | `src/ext_inject.c:133` | `static int json_ok(const char *j, size_t n, int must_string)` |
| `put_text` | function | `src/ext_inject.c:140` | `static int put_text(xj_target *t, int st, const char *j, size_t n)` |
| `slot_clear` | function | `src/ext_inject.c:36` | `static void slot_clear(xj_slot *s)` |
| `xj_answer` | function | `src/ext_inject.c:149` | `int xj_answer(xj_table *t, uint64_t id, uint32_t uid, uint16_t ext, const char *body, size_t blen...` |
| `xj_bg_gone` | function | `src/ext_inject.c:187` | `void xj_bg_gone(xj_table *t, uint16_t ext)` |
| `xj_done_free` | function | `src/ext_inject.c:47` | `void xj_done_free(xj_done *d)` |
| `xj_free` | function | `src/ext_inject.c:41` | `void xj_free(xj_table *t)` |
| `xj_gone` | function | `src/ext_inject.c:172` | `size_t xj_gone(xj_table *t, uint32_t uid, uint64_t id, xj_done *out, size_t cap)` |
| `xj_live` | function | `src/ext_inject.c:53` | `size_t xj_live(const xj_table *t)` |
| `xj_new` | function | `src/ext_inject.c:34` | `xj_table *xj_new(void)` |
| `xj_open` | function | `src/ext_inject.c:59` | `uint64_t xj_open(xj_table *t, uint32_t caller, uint16_t ext, uint64_t call, const uint32_t *uids,...` |
| `xj_parse` | function | `src/ext_inject.c:79` | `int xj_parse(const char *d, size_t len, uint64_t *id, const char **body, size_t *blen)` |
| `xj_slot` | struct | `src/ext_inject.c:21` | `` |
| `xj_table` | struct | `src/ext_inject.c:29` | `` |
| `xj_target` | struct | `src/ext_inject.c:14` | `` |
| `_POSIX_C_SOURCE` | macro | `src/ext_install.c:7` | `#define _POSIX_C_SOURCE` |
| `essence_is` | function | `src/ext_install.c:27` | `static int essence_is(const char *ct, const char *want)` |
| `ieq_n` | function | `src/ext_install.c:20` | `static int ieq_n(const char *a, const char *b, size_t n)` |
| `messages_of` | function | `src/ext_install.c:117` | `static char *messages_of(const zr_archive *z, const jsl_doc *d, size_t *len)` |
| `perms_add` | function | `src/ext_install.c:82` | `static void perms_add(xi_info *o, size_t *n, const char *s, size_t len)` |
| `perms_array` | function | `src/ext_install.c:94` | `static void perms_array(const jsl_doc *d, int arr, xi_info *o, size_t *n)` |
| `perms_has` | function | `src/ext_install.c:70` | `static int perms_has(const char *out, const char *s, size_t len)` |
| `perms_of` | function | `src/ext_install.c:105` | `static void perms_of(const jsl_doc *d, xi_info *o)` |
| `stem_char` | function | `src/ext_install.c:44` | `static int stem_char(unsigned char c)` |
| `xi_check` | function | `src/ext_install.c:152` | `xi_status xi_check(const uint8_t *data, size_t len, xi_info *out)` |
| `xi_offer` | function | `src/ext_install.c:34` | `int xi_offer(const char *url, const char *content_type)` |
| `xi_status_text` | function | `src/ext_install.c:140` | `const char *xi_status_text(xi_status st)` |
| `xi_stem` | function | `src/ext_install.c:51` | `int xi_stem(const char *src, char *out, size_t cap)` |
| `add_level` | function | `src/ext_menu.c:299` | `static void add_level(walk *w, const char *parent, unsigned depth)` |
| `any_match` | function | `src/ext_menu.c:258` | `static int any_match(const xu_list *l, const char *url)` |
| `copy_list` | function | `src/ext_menu.c:202` | `static int copy_list(const xu_list *a, xu_list *b)` |
| `depth_of` | function | `src/ext_menu.c:388` | `static size_t depth_of(const xu_menu *m, const xu_item *t)` |
| `dump_item` | function | `src/ext_menu.c:394` | `static void dump_item(xb *b, const xu_item *t)` |
| `dup_n` | function | `src/ext_menu.c:32` | `static char *dup_n(const char *s, size_t n)` |
| `fill` | function | `src/ext_menu.c:114` | `static const char *fill(const xu_menu *m, xu_item *t, const jsl_doc *d, int props)` |
| `find` | function | `src/ext_menu.c:69` | `static size_t find(const xu_menu *m, const char *id)` |
| `given` | function | `src/ext_menu.c:101` | `static int given(const jsl_doc *d, int node)` |
| `id_of` | function | `src/ext_menu.c:76` | `static char *id_of(const jsl_doc *d, int node)` |
| `is_group` | function | `src/ext_menu.c:338` | `static int is_group(const xu_menu *m, const xu_item *t, const xu_ctx *c)` |
| `item_free` | function | `src/ext_menu.c:45` | `static void item_free(xu_item *t)` |
| `label_of` | function | `src/ext_menu.c:279` | `static void label_of(const char *title, const char *sel, char *out, size_t cap)` |
| `list_free` | function | `src/ext_menu.c:39` | `static void list_free(xu_list *l)` |
| `patterns` | function | `src/ext_menu.c:86` | `static int patterns(const jsl_doc *d, int node, xu_list *out)` |
| `put_list` | function | `src/ext_menu.c:376` | `static void put_list(xb *b, const char *key, const xu_list *l)` |
| `put_text` | function | `src/ext_menu.c:330` | `static void put_text(xb *b, const char *key, const char *s)` |
| `same_parent` | function | `src/ext_menu.c:168` | `static int same_parent(const xu_item *a, const xu_item *b)` |
| `shows` | function | `src/ext_menu.c:265` | `static int shows(const xu_menu *m, const xu_item *t, const xu_ctx *c, unsigned depth)` |
| `truth` | function | `src/ext_menu.c:105` | `static int truth(const jsl_doc *d, int node, int *out)` |
| `uncheck_group` | function | `src/ext_menu.c:174` | `static void uncheck_group(xu_menu *m, size_t at)` |
| `walk` | struct | `src/ext_menu.c:297` | `` |
| `xu_clear` | function | `src/ext_menu.c:56` | `void xu_clear(xu_menu *m)` |
| `xu_click` | function | `src/ext_menu.c:346` | `char *xu_click(xu_menu *m, const char *id, const xu_ctx *c)` |
| `xu_create` | function | `src/ext_menu.c:183` | `int xu_create(xu_menu *m, const jsl_doc *d, int props, const char **why)` |
| `xu_dump` | function | `src/ext_menu.c:416` | `char *xu_dump(const xu_menu *m)` |
| `xu_free` | function | `src/ext_menu.c:62` | `void xu_free(xu_menu *m)` |
| `xu_item` | struct | `src/ext_menu.c:12` | `` |
| `xu_list` | struct | `src/ext_menu.c:10` | `` |
| `xu_menu` | struct | `src/ext_menu.c:21` | `` |
| `xu_new` | function | `src/ext_menu.c:54` | `xu_menu *xu_new(void)` |
| `xu_remove` | function | `src/ext_menu.c:231` | `int xu_remove(xu_menu *m, const jsl_doc *d, int id, const char **why)` |
| `xu_restore` | function | `src/ext_menu.c:428` | `xu_menu *xu_restore(const char *json, size_t len)` |
| `xu_rows` | function | `src/ext_menu.c:323` | `size_t xu_rows(const xu_menu *m, const xu_ctx *c, xu_row *rows, size_t cap)` |
| `xu_update` | function | `src/ext_menu.c:210` | `int xu_update(xu_menu *m, const jsl_doc *d, int id, int props, const char **why)` |
| `XM_URL_JSON` | macro | `src/ext_msg.c:196` | `#define XM_URL_JSON` |
| `deliver` | function | `src/ext_msg.c:159` | `static int deliver(xm_delivery *o, int to_bg, uint32_t uid, uint16_t ext, char kind, uint64_t n, ...` |
| `drop_where` | function | `src/ext_msg.c:85` | `static size_t drop_where(xm_router *x, int bg, uint32_t uid, uint16_t ext, xm_req *out, size_t cap)` |
| `free_port` | function | `src/ext_msg.c:135` | `static xm_port *free_port(xm_router *x)` |
| `json_str` | function | `src/ext_msg.c:178` | `static size_t json_str(const char *s, char *out, size_t cap)` |
| `kind_ok` | function | `src/ext_msg.c:11` | `static int kind_ok(char k)` |
| `port_of_bg` | function | `src/ext_msg.c:129` | `static xm_port *port_of_bg(xm_router *x, uint16_t ext, uint64_t key)` |
| `port_of_window` | function | `src/ext_msg.c:123` | `static xm_port *port_of_window(xm_router *x, uint32_t uid, uint16_t ext, uint64_t local)` |
| `sender_json` | function | `src/ext_msg.c:199` | `static size_t sender_json(const xm_sender *s, char *out, size_t cap)` |
| `tab_prefix` | function | `src/ext_msg.c:141` | `static uint64_t tab_prefix(const char *j, size_t jl, size_t *rest)` |
| `xm_bg_gone` | function | `src/ext_msg.c:112` | `size_t xm_bg_gone(xm_router *x, uint16_t ext, xm_req *out, size_t cap)` |
| `xm_close` | function | `src/ext_msg.c:72` | `int xm_close(xm_router *x, uint64_t id, uint32_t replier_uid, uint16_t ext, xm_req *out)` |
| `xm_delivery_free` | function | `src/ext_msg.c:306` | `void xm_delivery_free(xm_delivery *d)` |
| `xm_format` | function | `src/ext_msg.c:36` | `size_t xm_format(char kind, uint64_t n, const char *json, size_t jl, char *out, size_t cap)` |
| `xm_from_bg` | function | `src/ext_msg.c:255` | `int xm_from_bg(xm_router *x, uint16_t ext, const char *d, size_t len, xm_delivery *out)` |
| `xm_from_window` | function | `src/ext_msg.c:212` | `int xm_from_window(xm_router *x, const xm_sender *s, uint16_t ext, const char *d, size_t len,    ...` |
| `xm_gone` | function | `src/ext_msg.c:107` | `size_t xm_gone(xm_router *x, uint32_t uid, xm_req *out, size_t cap)` |
| `xm_init` | function | `src/ext_msg.c:47` | `void xm_init(xm_router *x)` |
| `xm_live` | function | `src/ext_msg.c:150` | `size_t xm_live(const xm_router *x)` |
| `xm_notice` | function | `src/ext_msg.c:297` | `int xm_notice(const xm_req *q, xm_delivery *out)` |
| `xm_open` | function | `src/ext_msg.c:51` | `uint64_t xm_open(xm_router *x, xm_dir dir, uint32_t from_uid, uint32_t to_uid, uint64_t local,   ...` |
| `xm_parse` | function | `src/ext_msg.c:13` | `int xm_parse(const char *d, size_t len, xm_parsed *out)` |
| `xm_ports_live` | function | `src/ext_msg.c:116` | `size_t xm_ports_live(const xm_router *x)` |
| `path_of` | function | `src/ext_persist.c:33` | `static int path_of(const char *dir, const uint8_t key[LS_KEY_LEN], const char *id, char *p, size_...` |
| `xp_file_name` | function | `src/ext_persist.c:16` | `int xp_file_name(const uint8_t key[LS_KEY_LEN], const char *ext_id, char out[XP_NAME_LEN + 1])` |
| `xp_free` | function | `src/ext_persist.c:66` | `void xp_free(uint8_t *buf, size_t len)` |
| `xp_load` | function | `src/ext_persist.c:43` | `xp_status xp_load(const char *profile_dir, const uint8_t key[LS_KEY_LEN], const char *ext_id,    ...` |
| `xp_save` | function | `src/ext_persist.c:59` | `xp_status xp_save(const char *profile_dir, const uint8_t key[LS_KEY_LEN], const char *ext_id,    ...` |
| `asks_more` | function | `src/ext_pin.c:42` | `static int asks_more(const char *had, const char *next)` |
| `field` | function | `src/ext_pin.c:155` | `static int field(const char **p, const char *end, char stop, char *out, size_t cap)` |
| `index_of` | function | `src/ext_pin.c:93` | `static size_t index_of(const xpn_list *l, const char *id)` |
| `is_hex` | function | `src/ext_pin.c:120` | `static int is_hex(const char *s)` |
| `part` | function | `src/ext_pin.c:8` | `static size_t part(const char **p, const char **digits)` |
| `plain` | function | `src/ext_pin.c:113` | `static int plain(const char *s, size_t cap)` |
| `put` | function | `src/ext_pin.c:65` | `static void put(char *out, size_t *n, const char *s)` |
| `storable` | function | `src/ext_pin.c:126` | `static int storable(const xpn_rec *r)` |
| `token` | function | `src/ext_pin.c:33` | `static size_t token(const char **p, const char **t)` |
| `xpn_drop` | function | `src/ext_pin.c:105` | `void xpn_drop(xpn_list *l, const char *id)` |
| `xpn_find` | function | `src/ext_pin.c:99` | `const xpn_rec *xpn_find(const xpn_list *l, const char *id)` |
| `xpn_judge` | function | `src/ext_pin.c:53` | `unsigned xpn_judge(const xpn_rec *had, const xpn_rec *next, int proven, const char *had_perms, co...` |
| `xpn_put` | function | `src/ext_pin.c:131` | `int xpn_put(xpn_list *l, const xpn_rec *r)` |
| `xpn_read` | function | `src/ext_pin.c:164` | `int xpn_read(const char *s, size_t n, xpn_list *l)` |
| `xpn_say` | function | `src/ext_pin.c:73` | `size_t xpn_say(unsigned flags, const xpn_rec *had, const xpn_rec *next, char out[XPN_SAY_MAX])` |
| `xpn_version_cmp` | function | `src/ext_pin.c:20` | `int xpn_version_cmp(const char *a, const char *b)` |
| `xpn_write` | function | `src/ext_pin.c:142` | `size_t xpn_write(const xpn_list *l, char *out, size_t cap)` |
| `BAR_H` | macro | `src/ext_prompt.c:20` | `#define BAR_H` |
| `BTN_GAP` | macro | `src/ext_prompt.c:19` | `#define BTN_GAP` |
| `BTN_H` | macro | `src/ext_prompt.c:17` | `#define BTN_H` |
| `BTN_W` | macro | `src/ext_prompt.c:18` | `#define BTN_W` |
| `BULLET_W` | macro | `src/ext_prompt.c:16` | `#define BULLET_W` |
| `GAP` | macro | `src/ext_prompt.c:12` | `#define GAP` |
| `LINE_H` | macro | `src/ext_prompt.c:14` | `#define LINE_H` |
| `MARGIN` | macro | `src/ext_prompt.c:11` | `#define MARGIN` |
| `MAX_PERMS` | macro | `src/ext_prompt.c:22` | `#define MAX_PERMS` |
| `MAX_SIZE` | macro | `src/ext_prompt.c:21` | `#define MAX_SIZE` |
| `PAD` | macro | `src/ext_prompt.c:10` | `#define PAD` |
| `ROW_GAP` | macro | `src/ext_prompt.c:15` | `#define ROW_GAP` |
| `SITE_DATA` | macro | `src/ext_prompt.c:52` | `#define SITE_DATA` |
| `TITLE_H` | macro | `src/ext_prompt.c:13` | `#define TITLE_H` |
| `build` | struct | `src/ext_prompt.c:111` | `` |
| `button` | function | `src/ext_prompt.c:245` | `static void button(xpr_panel *o, xpr_act a, const char *label, int primary)` |
| `clampd` | function | `src/ext_prompt.c:240` | `static double clampd(double v, double lo, double hi)` |
| `clean` | function | `src/ext_prompt.c:67` | `static void clean(const char *s, char *out, size_t cap)` |
| `fit` | function | `src/ext_prompt.c:133` | `static size_t fit(const build *b, xpr_font f, const char *s, size_t n, double w)` |

Next: [SYMBOLS_p21.md](SYMBOLS_p21.md)
