# Subsystem: src (page 5 of 16)
Previous: [KB_src_p4.md](KB_src_p4.md)

## src/dom.c
- Doc: top_slot: Shadow content mirrored under a host (flat_tree.h) is another tree: a host's text and...
- Layer: utility
- Language: c
- Symbols:
  - `sm_entry` (struct, line 56)
  - `strmap` (struct, line 65)
  - `pm_entry` (struct, line 155)
  - `ptrmap` (struct, line 161)
  - `dom_index` (struct, line 221)
  - `ih_block` (struct, line 1050)
  - `ih_acc` (struct, line 1055)
  - `top_slot` (struct, line 757)
  - `to_lower_buf` (function, line 34) `static int to_lower_buf(const char *s, size_t n, char *out, size_t outcap)`
  - `ptr_hash` (function, line 46) `static size_t ptr_hash(const void *p)`
  - `sm_entry_append` (function, line 71) `static int sm_entry_append(sm_entry *e, dom_node_id id)`
  - `sm_grow` (function, line 83) `static int sm_grow(strmap *m)`
  - `sm_put` (function, line 100) `static int sm_put(strmap *m, const char *key, size_t klen, dom_node_id id)`
  - `sm_find` (function, line 128) `static const sm_entry *sm_find(const strmap *m, const char *key, size_t klen)`
  - `sm_free` (function, line 140) `static void sm_free(strmap *m)`
  - `pm_grow` (function, line 167) `static int pm_grow(ptrmap *m)`
  - `pm_put` (function, line 184) `static int pm_put(ptrmap *m, const void *key, dom_node_id id)`
  - `pm_get` (function, line 201) `static int pm_get(const ptrmap *m, const void *key, dom_node_id *out)`
  - `pm_free` (function, line 212) `static void pm_free(ptrmap *m)`
  - `node_next` (function, line 237) `static lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)`
  - `valid` (function, line 247) `static int valid(const dom_index *idx, dom_node_id n)`
  - `index_element` (function, line 259) `static int index_element(dom_index *idx, lxb_dom_element_t *el, dom_node_id id)`
  - `dom_build` (function, line 296) `dom_status dom_build(const hp_document *doc, dom_index **out)`
  - `dom_free` (function, line 338) `void dom_free(dom_index *idx)`
  - `dom_mutation_count` (function, line 350) `uint64_t dom_mutation_count(const dom_index *idx)`
  - `dom_set_focus` (function, line 354) `void dom_set_focus(dom_index *idx, dom_node_id node, int visible)`
  - `dom_set_shadow_top` (function, line 363) `void dom_set_shadow_top(dom_index *idx, dom_node_id node, int on)`
  - `dom_note_repaint` (function, line 369) `void dom_note_repaint(dom_index *idx)`
  - `dom_node_count` (function, line 373) `size_t dom_node_count(const dom_index *idx)`
  - `node_in_document` (function, line 381) `static int node_in_document(const lxb_dom_node_t *node)`
  - `dom_get_element_by_id` (function, line 387) `dom_node_id dom_get_element_by_id(const dom_index *idx, const char *id)`
  - `dom_is_connected` (function, line 393) `int dom_is_connected(const dom_index *idx, dom_node_id node)`
  - `dom_get_connected_by_id` (function, line 399) `dom_node_id dom_get_connected_by_id(const dom_index *idx, const char *id)`
  - `dom_get_tree_by_id` (function, line 403) `dom_node_id dom_get_tree_by_id(const dom_index *idx, const char *id)`
  - `connected_by_id` (function, line 407) `static dom_node_id connected_by_id(const dom_index *idx, const char *id, int tree_only)`
  - `copy_ids` (function, line 431) `static size_t copy_ids(const sm_entry *e, dom_node_id *out, size_t cap)`
  - `dom_live_by_tag` (function, line 438) `size_t dom_live_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap)`
  - `dom_get_by_tag` (function, line 456) `size_t dom_get_by_tag(const dom_index *idx, const char *tag,
                      dom_node_id *o...`
  - `dom_get_by_class` (function, line 465) `size_t dom_get_by_class(const dom_index *idx, const char *cls,
                        dom_node_i...`
  - `id_of` (function, line 478) `static dom_node_id id_of(const dom_index *idx, const lxb_dom_node_t *node)`
  - `parse_selector_list` (function, line 488) `static size_t parse_selector_list(const char *sel, css_sel *out, size_t cap)`
  - `node_matches_any` (function, line 530) `static int node_matches_any(const lxb_dom_node_t *cn, const css_sel *sels, size_t nsel,
         ...`
  - `count` (function, line 539) `* count (may exceed cap), and returns DOM_NODE_NONE. */
/* node_next, without entering a shadow r...`
  - `qs_walk` (function, line 559) `static dom_node_id qs_walk(const dom_index *idx, dom_node_id root,
                           con...`
  - `dom_query_selector` (function, line 590) `dom_node_id dom_query_selector(const dom_index *idx, dom_node_id root,
                          ...`
  - `dom_tree_query_selector` (function, line 599) `dom_node_id dom_tree_query_selector(const dom_index *idx, dom_node_id root, const char *selector)`
  - `dom_tree_query_selector_all` (function, line 607) `size_t dom_tree_query_selector_all(const dom_index *idx, dom_node_id root,
                      ...`
  - `dom_in_shadow_tree` (function, line 618) `int dom_in_shadow_tree(const dom_index *idx, dom_node_id node)`
  - `dom_query_selector_all` (function, line 625) `size_t dom_query_selector_all(const dom_index *idx, dom_node_id root,
                           ...`
  - `dom_matches` (function, line 636) `int dom_matches(const dom_index *idx, dom_node_id node, const char *selector)`
  - `dom_closest` (function, line 645) `dom_node_id dom_closest(const dom_index *idx, dom_node_id node,
                        const cha...`
  - `dom_document_position` (function, line 661) `size_t dom_document_position(const dom_index *idx, dom_node_id node)`
  - `dom_precedes` (function, line 666) `int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b)`
  - `dom_node_at` (function, line 671) `dom_node_id dom_node_at(const dom_index *idx, size_t position)`
  - `dom_parent` (function, line 676) `dom_node_id dom_parent(const dom_index *idx, dom_node_id node)`
  - `dom_first_child` (function, line 686) `dom_node_id dom_first_child(const dom_index *idx, dom_node_id node)`
  - `dom_next_sibling` (function, line 694) `dom_node_id dom_next_sibling(const dom_index *idx, dom_node_id node)`
  - `dom_tag_name` (function, line 702) `const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len)`
  - `dom_get_attribute` (function, line 713) `const char *dom_get_attribute(const dom_index *idx, dom_node_id node,
                           ...`
  - `dom_attribute_names` (function, line 735) `size_t dom_attribute_names(const dom_index *idx, dom_node_id node,
                           con...`
  - `tops_take` (function, line 759) `static int tops_take(lxb_dom_node_t *root, top_slot **out, size_t *count)`
  - `tops_restore` (function, line 787) `static void tops_restore(top_slot *t, size_t count)`
  - `dom_tree_text_content` (function, line 795) `const char *dom_tree_text_content(dom_index *idx, dom_node_id node, size_t *len)`
  - `dom_text_content` (function, line 808) `const char *dom_text_content(dom_index *idx, dom_node_id node, size_t *len)`
  - `dom_document_title` (function, line 834) `const char *dom_document_title(const dom_index *idx, size_t *len)`
  - `dom_set_text_content` (function, line 847) `dom_status dom_set_text_content(dom_index *idx, dom_node_id node,
                               ...`
  - `dom_set_document_title` (function, line 885) `dom_status dom_set_document_title(dom_index *idx, const char *text, size_t len)`
  - `idx_push` (function, line 897) `static dom_status idx_push(dom_index *idx, lxb_dom_node_t *node, dom_node_id *out_id)`
  - `dom_create_element` (function, line 915) `dom_status dom_create_element(dom_index *idx, const char *tag, dom_node_id *out_id)`
  - `dom_append_child` (function, line 935) `dom_status dom_append_child(dom_index *idx, dom_node_id parent, dom_node_id child)`
  - `dom_remove_child` (function, line 950) `dom_status dom_remove_child(dom_index *idx, dom_node_id parent, dom_node_id child)`
  - `dom_set_attribute` (function, line 959) `dom_status dom_set_attribute(dom_index *idx, dom_node_id node,
                             const...`
  - `dom_remove_attribute` (function, line 989) `dom_status dom_remove_attribute(dom_index *idx, dom_node_id node, const char *name)`
  - `index_subtree` (function, line 999) `static dom_status index_subtree(dom_index *idx, lxb_dom_node_t *sub)`
  - `dom_set_inner_html` (function, line 1009) `dom_status dom_set_inner_html(dom_index *idx, dom_node_id node,
                              con...`
  - `ih_append` (function, line 1063) `static lxb_status_t ih_append(const lxb_char_t *data, size_t len, void *ctx)`
  - `ih_free` (function, line 1090) `static void ih_free(ih_acc *a)`
  - `dom_get_inner_html` (function, line 1117) `dom_status dom_get_inner_html(const dom_index *idx, dom_node_id node,
                           ...`
  - `dom_insert_before` (function, line 1151) `dom_status dom_insert_before(dom_index *idx, dom_node_id parent, dom_node_id child,
             ...`
  - `dom_clone_node` (function, line 1169) `dom_status dom_clone_node(dom_index *idx, dom_node_id node, int deep, dom_node_id *out_id)`
  - `dom_move_children` (function, line 1189) `dom_status dom_move_children(dom_index *idx, dom_node_id src, dom_node_id parent,
               ...`
  - `char_kind` (function, line 1223) `static int char_kind(const lxb_dom_node_t *n)`
  - `handle_of` (function, line 1234) `static dom_node_id handle_of(dom_index *idx, lxb_dom_node_t *n)`
  - `dom_node_kind` (function, line 1242) `int dom_node_kind(const dom_index *idx, dom_node_id node)`
  - `dom_child_node` (function, line 1246) `dom_node_id dom_child_node(dom_index *idx, dom_node_id node, int last)`
  - `dom_sibling_node` (function, line 1253) `dom_node_id dom_sibling_node(dom_index *idx, dom_node_id node, int prev)`
  - `same_tree` (function, line 1263) `static int same_tree(const lxb_dom_node_t *a, const lxb_dom_node_t *b)`
  - `tree_step` (function, line 1268) `static lxb_dom_node_t *tree_step(lxb_dom_node_t *c, int back, int elements)`
  - `dom_tree_child_node` (function, line 1275) `dom_node_id dom_tree_child_node(dom_index *idx, dom_node_id node, int last, int elements)`
  - `dom_tree_sibling_node` (function, line 1281) `dom_node_id dom_tree_sibling_node(dom_index *idx, dom_node_id node, int prev, int elements)`
  - `dom_create_char_node` (function, line 1294) `dom_status dom_create_char_node(dom_index *idx, int kind, const char *text, size_t len,
         ...`
  - `dom_handle_of_native` (function, line 1308) `dom_node_id dom_handle_of_native(dom_index *idx, const void *native)`
  - `dom_native_node` (function, line 1314) `const void *dom_native_node(const dom_index *idx, dom_node_id node)`
  - `dom_take_template_content` (function, line 1318) `dom_status dom_take_template_content(dom_index *idx, dom_node_id tmpl, dom_node_id holder)`
  - `dom_set_custom_defined` (function, line 1336) `dom_status dom_set_custom_defined(dom_index *idx, dom_node_id node)`
  - `_POSIX_C_SOURCE` (macro, line 11) `#define _POSIX_C_SOURCE`
  - `DOM_QS_MAX_SELECTORS` (macro, line 475) `#define DOM_QS_MAX_SELECTORS`
  - `IH_BLOCK_SIZE` (macro, line 1048) `#define IH_BLOCK_SIZE`
- Depends on: `include/css_chain.h`, `include/css_select.h`, `include/dom.h`, `include/flat_tree.h`, `include/html_parse.h`, `include/util.h`

## src/dom_debug.c
- Doc: dd_cursor: Bounded write cursor: `pos` bytes are committed to `out` (always leaving room for the...
- Layer: utility
- Language: c
- Symbols:
  - `dd_cursor` (struct, line 24)
  - `dd_putc` (function, line 31) `static void dd_putc(dd_cursor *c, char ch)`
  - `dd_emit` (function, line 36) `static void dd_emit(dd_cursor *c, const char *s, size_t len)`
  - `dd_puts` (function, line 40) `static void dd_puts(dd_cursor *c, const char *s)`
  - `dd_printf` (function, line 48) `static void dd_printf(dd_cursor *c, const char *fmt, ...)`
  - `dd_w` (function, line 80) `static int dd_w(int v)`
  - `dd_color` (function, line 83) `static void dd_color(dd_cursor *c, int rgb)`
  - `dd_display_name` (function, line 88) `static const char *dd_display_name(int d)`
  - `dd_justify_name` (function, line 96) `static const char *dd_justify_name(int j)`
  - `dd_align_name` (function, line 108) `static const char *dd_align_name(int a)`
  - `dd_position_name` (function, line 118) `static const char *dd_position_name(int p)`
  - `dd_visibility_name` (function, line 129) `static const char *dd_visibility_name(int v)`
  - `dd_mix_blend_name` (function, line 137) `static const char *dd_mix_blend_name(int m)`
  - `dd_overflow_name` (function, line 157) `static const char *dd_overflow_name(int o)`
  - `dd_cursor_name` (function, line 166) `static const char *dd_cursor_name(int c)`
  - `dd_text_overflow_name` (function, line 199) `static const char *dd_text_overflow_name(int t)`
  - `dd_inset` (function, line 204) `static int dd_inset(int v)`
  - `dd_object_fit_name` (function, line 208) `static const char *dd_object_fit_name(int o)`
  - `dd_image_rendering_name` (function, line 219) `static const char *dd_image_rendering_name(int r)`
  - `dd_border_style_name` (function, line 228) `static const char *dd_border_style_name(int s)`
  - `dd_box_line` (function, line 261) `static void dd_box_line(dd_cursor *c, size_t id, const pv_box_def *b)`
  - `dd_block_line` (function, line 323) `static void dd_block_line(dd_cursor *c, size_t i, const rd_block *b)`
  - `dd_format` (function, line 400) `size_t dd_format(const rd_doc *doc, char *out, size_t cap)`
  - `dd_format_css` (function, line 432) `size_t dd_format_css(const rd_doc *doc, char *out, size_t cap)`
- Depends on: `include/box_style.h`, `include/css.h`, `include/dom_debug.h`, `include/flex_layout.h`, `include/page_view.h`

## src/download.c
- Doc: lc: download — pure helpers for "save this resource to disk".
- Layer: utility
- Language: c
- Symbols:
  - `lc` (function, line 13) `static int lc(int c)`
  - `ci_find` (function, line 19) `static const char *ci_find(const char *hay, const char *needle)`
  - `media_type` (function, line 33) `static void media_type(const char *content_type, char *buf, size_t bufsz)`
  - `dl_should_download` (function, line 47) `int dl_should_download(const char *content_type, const char *content_disposition)`
  - `dl_ext_for_type` (function, line 58) `const char *dl_ext_for_type(const char *content_type)`
  - `copy_span` (function, line 85) `static void copy_span(const char *src, const char *end, char *buf, size_t bufsz)`
  - `extract_disposition_name` (function, line 96) `static int extract_disposition_name(const char *cd, char *buf, size_t bufsz)`
  - `extract_url_name` (function, line 134) `static int extract_url_name(const char *url, char *buf, size_t bufsz)`
  - `has_extension` (function, line 148) `static int has_extension(const char *name)`
  - `dl_pick_name` (function, line 153) `dl_status dl_pick_name(const char *url, const char *content_disposition,
                       c...`
  - `dl_build_path` (function, line 195) `dl_status dl_build_path(const char *dir, const char *name, char *out, size_t outsz)`
  - `dl_check_size` (function, line 213) `dl_status dl_check_size(size_t len)`
- Depends on: `include/download.h`, `include/pdf_export.h`

## src/exact_key.c
- Layer: utility
- Language: c
- Symbols:
  - `ek_init` (function, line 6) `void ek_init(ek_key *k)`
  - `ek_reset` (function, line 13) `void ek_reset(ek_key *k)`
  - `ek_put` (function, line 19) `void ek_put(ek_key *k, const void *p, size_t len)`
  - `ek_equal` (function, line 36) `int ek_equal(const ek_key *a, const ek_key *b)`
  - `ek_swap` (function, line 41) `void ek_swap(ek_key *a, ek_key *b)`
  - `ek_free` (function, line 48) `void ek_free(ek_key *k)`
- Depends on: `include/exact_key.h`

## src/ext_api.c
- Doc: sl_from: char **g = (char **)realloc(l->v, (l->n + 1) * sizeof *g); if (g == NULL) return -1...
- Layer: presentation
- Language: c
- Symbols:
  - `xb` (struct, line 17)
  - `xa_kv` (struct, line 51)
  - `xa_area` (struct, line 52)
  - `xa_sl` (struct, line 53)
  - `xa_cs` (struct, line 55)
  - `xa_rule` (struct, line 62)
  - `xa_rules` (struct, line 63)
  - `xa_ext` (struct, line 65)
  - `xa_tabrec` (struct, line 78)
  - `xa_state` (struct, line 80)
  - `id` (type_alias, line 61) `typedef struct xa_rule { long id;`
  - `on` (type_alias, line 64) `typedef struct xa_ext { int on;`
  - `id` (type_alias, line 77) `typedef struct xa_tabrec { uint32_t id;`
  - `put` (function, line 19) `static void put(xb *b, const char *s, size_t l)`
  - `puts_` (function, line 35) `static void puts_(xb *b, const char *s)`
  - `put_str` (function, line 37) `static void put_str(xb *b, const char *s, size_t l)`
  - `dupn` (function, line 82) `static char *dupn(const char *s, size_t n)`
  - `sl_free` (function, line 91) `static void sl_free(xa_sl *l)`
  - `sl_add` (function, line 98) `static int sl_add(xa_sl *l, const char *s, size_t n)`
  - `sl_has` (function, line 107) `static int sl_has(const xa_sl *l, const char *s)`
  - `sl_from` (function, line 113) `static int sl_from(const jsl_doc *d, int node, xa_sl *l)`
  - `put_sl` (function, line 124) `static void put_sl(xb *b, const xa_sl *l)`
  - `area_free` (function, line 130) `static void area_free(xa_area *a)`
  - `cs_free` (function, line 136) `static void cs_free(xa_cs *c)`
  - `rules_free` (function, line 145) `static void rules_free(xa_rules *r)`
  - `ext_clear` (function, line 152) `static void ext_clear(xa_ext *x)`
  - `xa_new` (function, line 166) `xa_state *xa_new(void)`
  - `xa_free` (function, line 168) `void xa_free(xa_state *s)`
  - `is_origin` (function, line 176) `static int is_origin(const char *p)`
  - `xa_add_ext` (function, line 180) `int xa_add_ext(xa_state *s, uint16_t ext, const char *manifest, size_t len)`
  - `ok_json` (function, line 218) `static void ok_json(xa_result *o, xb *b)`
  - `fail` (function, line 224) `static int fail(xa_result *o, const char *msg)`
  - `answer` (function, line 233) `static int answer(xa_result *o, const char *json)`
  - `answer_b` (function, line 241) `static int answer_b(xa_result *o, xb *b)`
  - `area_find` (function, line 249) `static long area_find(const xa_area *a, const char *k, size_t kl)`
  - `put_kv` (function, line 255) `static void put_kv(xb *b, int *first, const char *k, size_t kl, const char *v, size_t vl)`
  - `st_get` (function, line 263) `static int st_get(xa_area *a, const jsl_doc *d, int arg, xa_result *o)`
  - `put_change` (function, line 301) `static void put_change(xb *ch, const char *k, size_t kl, const char *ov, size_t ol, const char *n...`
  - `st_set` (function, line 311) `static int st_set(xa_area *a, const jsl_doc *d, int arg, xa_result *o, xb *ch)`
  - `area_drop` (function, line 360) `static void area_drop(xa_area *a, long i)`
  - `st_remove` (function, line 368) `static int st_remove(xa_area *a, const jsl_doc *d, int arg, xa_result *o, xb *ch)`
  - `st_op` (function, line 383) `static int st_op(xa_area *a, const char *what, const jsl_doc *d, int a0, xa_result *o, xb *ch)`
  - `storage` (function, line 391) `static int storage(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)`
  - `covers` (function, line 435) `static int covers(const xa_sl *origins, const char *want)`
  - `permissions` (function, line 453) `static int permissions(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)`
  - `rules_has` (function, line 472) `static int rules_has(const xa_rules *r, long id)`
  - `rules_get` (function, line 477) `static int rules_get(const xa_rules *r, const jsl_doc *d, int filter, xa_result *o)`
  - `is_regex_rule` (function, line 495) `static int is_regex_rule(const char *json)`
  - `rules_update` (function, line 498) `static int rules_update(xa_rules *r, const xa_rules *other, const jsl_doc *d, int opt, xa_result *o)`
  - `dnr` (function, line 560) `static int dnr(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)`
  - `cs_find` (function, line 617) `static long cs_find(const xa_ext *x, const char *id)`
  - `cs_take` (function, line 623) `static int cs_take(const jsl_doc *d, int c, xa_cs *cs, const char **why)`
  - `put_cs` (function, line 650) `static void put_cs(xb *b, const xa_cs *c, int manifest)`
  - `cs_register` (function, line 673) `static int cs_register(xa_ext *x, const jsl_doc *d, int list, int update, xa_result *o)`
  - `wanted` (function, line 725) `static int wanted(const jsl_doc *d, int filter, const char *id)`
  - `inject` (function, line 737) `static int inject(const jsl_doc *d, int det, int css, xa_result *o)`
  - `scripting` (function, line 783) `static int scripting(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)`
  - `tab_visible` (function, line 823) `static int tab_visible(const xa_ext *x, const xa_tabrec *t)`
  - `put_tab` (function, line 833) `static void put_tab(xb *b, const xa_ext *x, const xa_tabrec *t)`
  - `tab_passes` (function, line 849) `static int tab_passes(const xa_ext *x, const xa_tabrec *t, const jsl_doc *d, int q)`
  - `tab_arg` (function, line 876) `static const xa_tabrec *tab_arg(const xa_state *s, const jsl_doc *d, int a)`
  - `tab_url` (function, line 888) `static int tab_url(const char *u, size_t n, char **out)`
  - `props_url` (function, line 909) `static int props_url(const jsl_doc *d, int props, char **out)`
  - `tabs` (function, line 918) `static int tabs(const xa_state *s, const xa_ext *x, const char *what, const jsl_doc *d, int args,...`
  - `xa_set_tabs` (function, line 974) `int xa_set_tabs(xa_state *s, const xa_tab *t, size_t n)`
  - `xa_grant_active_tab` (function, line 994) `int xa_grant_active_tab(xa_state *s, uint16_t ext, uint32_t id)`
  - `xa_call` (function, line 1010) `int xa_call(xa_state *s, uint16_t ext, const char *call, size_t len, xa_result *out)`
  - `xa_wire` (function, line 1046) `int xa_wire(xa_state *s, uint16_t ext, const char *d, size_t len, char **reply, size_t *rlen,
   ...`
  - `xa_inject_message` (function, line 1090) `char *xa_inject_message(int css, const char *text, size_t len, size_t *out_len)`
  - `xa_result_free` (function, line 1102) `void xa_result_free(xa_result *r)`
  - `xa_scripts_manifest` (function, line 1112) `char *xa_scripts_manifest(const xa_state *s, uint16_t ext, size_t *len)`
  - `xa_net_state` (function, line 1125) `int xa_net_state(const xa_state *s, uint16_t ext, char **ids, size_t *ids_len, char **rules, size...`
  - `put_u32` (function, line 1161) `static void put_u32(xb *b, size_t v)`
  - `get_u32` (function, line 1166) `static uint32_t get_u32(const uint8_t *p)`
  - `xa_storage_dump` (function, line 1170) `uint8_t *xa_storage_dump(const xa_state *s, uint16_t ext, size_t *len)`
  - `xa_storage_restore` (function, line 1193) `int xa_storage_restore(xa_state *s, uint16_t ext, const uint8_t *img, size_t len)`
  - `XA_IMG_MAGIC` (macro, line 1159) `#define XA_IMG_MAGIC`
- Depends on: `include/dnr_regex.h`, `include/ext_api.h`, `include/json_lite.h`, `include/webext.h`

## src/ext_host.c
- Doc: emit_locked: int             efd; xh_host        *h[WX_MAX_EXTS]; size_t          n; xh_out...
- Layer: utility
- Language: c
- Symbols:
  - `xh_msg` (struct, line 27)
  - `xh_host` (struct, line 29)
  - `xh_group` (struct, line 47)
  - `now_ms` (function, line 59) `static uint64_t now_ms(void)`
  - `emit_locked` (function, line 66) `static void emit_locked(xh_group *g, uint16_t ext, const char *data, size_t len)`
  - `host_main` (function, line 138) `static void *host_main(void *arg)`
  - `xh_group_start` (function, line 221) `xh_group *xh_group_start(const wxs_store *s, int verbose)`
  - `xh_group_fd` (function, line 255) `int xh_group_fd(const xh_group *g)`
  - `host_of` (function, line 257) `static xh_host *host_of(const xh_group *g, uint16_t ext)`
  - `xh_group_has` (function, line 263) `int xh_group_has(const xh_group *g, uint16_t ext)`
  - `xh_group_post` (function, line 272) `int xh_group_post(xh_group *g, uint16_t ext, const char *data, size_t len)`
  - `xh_group_take` (function, line 287) `size_t xh_group_take(xh_group *g, xh_out *out, size_t cap)`
  - `xh_group_free` (function, line 302) `void xh_group_free(xh_group *g)`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/ext_host.h`, `include/js_ext.h`, `include/tab.h`, `include/webext.h`, `include/webext_store.h`

## src/ext_msg.c
- Doc: tab_prefix: } static xm_port *port_of_bg(xm_router *x, uint16_t ext, uint64_t key) { for (size_t...
- Layer: utility
- Language: c
- Symbols:
  - `kind_ok` (function, line 11) `static int kind_ok(char k)`
  - `xm_parse` (function, line 13) `int xm_parse(const char *d, size_t len, xm_parsed *out)`
  - `xm_format` (function, line 36) `size_t xm_format(char kind, uint64_t n, const char *json, size_t jl, char *out, size_t cap)`
  - `xm_init` (function, line 47) `void xm_init(xm_router *x)`
  - `xm_open` (function, line 51) `uint64_t xm_open(xm_router *x, xm_dir dir, uint32_t from_uid, uint32_t to_uid, uint64_t local,
  ...`
  - `xm_close` (function, line 72) `int xm_close(xm_router *x, uint64_t id, uint32_t replier_uid, uint16_t ext, xm_req *out)`
  - `drop_where` (function, line 85) `static size_t drop_where(xm_router *x, int bg, uint32_t uid, uint16_t ext, xm_req *out, size_t cap)`
  - `xm_gone` (function, line 107) `size_t xm_gone(xm_router *x, uint32_t uid, xm_req *out, size_t cap)`
  - `xm_bg_gone` (function, line 112) `size_t xm_bg_gone(xm_router *x, uint16_t ext, xm_req *out, size_t cap)`
  - `xm_ports_live` (function, line 116) `size_t xm_ports_live(const xm_router *x)`
  - `port_of_window` (function, line 123) `static xm_port *port_of_window(xm_router *x, uint32_t uid, uint16_t ext, uint64_t local)`
  - `port_of_bg` (function, line 129) `static xm_port *port_of_bg(xm_router *x, uint16_t ext, uint64_t key)`
  - `free_port` (function, line 135) `static xm_port *free_port(xm_router *x)`
  - `tab_prefix` (function, line 141) `static uint64_t tab_prefix(const char *j, size_t jl, size_t *rest)`
  - `xm_live` (function, line 150) `size_t xm_live(const xm_router *x)`
  - `deliver` (function, line 159) `static int deliver(xm_delivery *o, int to_bg, uint32_t uid, uint16_t ext, char kind, uint64_t n,
...`
  - `json_str` (function, line 178) `static size_t json_str(const char *s, char *out, size_t cap)`
  - `sender_json` (function, line 199) `static size_t sender_json(const xm_sender *s, char *out, size_t cap)`
  - `xm_from_window` (function, line 212) `int xm_from_window(xm_router *x, const xm_sender *s, uint16_t ext, const char *d, size_t len,
   ...`
  - `xm_from_bg` (function, line 255) `int xm_from_bg(xm_router *x, uint16_t ext, const char *d, size_t len, xm_delivery *out)`
  - `xm_notice` (function, line 297) `int xm_notice(const xm_req *q, xm_delivery *out)`
  - `xm_delivery_free` (function, line 306) `void xm_delivery_free(xm_delivery *d)`
  - `XM_URL_JSON` (macro, line 196) `#define XM_URL_JSON`
- Depends on: `include/ext_msg.h`

## src/ext_persist.c
- Layer: utility
- Language: c
- Symbols:
  - `xp_file_name` (function, line 16) `int xp_file_name(const uint8_t key[LS_KEY_LEN], const char *ext_id, char out[XP_NAME_LEN + 1])`
  - `path_of` (function, line 33) `static int path_of(const char *dir, const uint8_t key[LS_KEY_LEN], const char *id, char *p, size_...`
  - `xp_load` (function, line 43) `xp_status xp_load(const char *profile_dir, const uint8_t key[LS_KEY_LEN], const char *ext_id,
   ...`
  - `xp_save` (function, line 59) `xp_status xp_save(const char *profile_dir, const uint8_t key[LS_KEY_LEN], const char *ext_id,
   ...`
  - `xp_free` (function, line 66) `void xp_free(uint8_t *buf, size_t len)`
- Depends on: `include/disk_store.h`, `include/ext_persist.h`

## src/fb_cmdline.c
- Layer: utility
- Language: c
- Symbols:
  - `dup_n` (function, line 10) `static char *dup_n(const char *s, size_t n)`
  - `fbc_history_init` (function, line 19) `void fbc_history_init(fbc_history *h)`
  - `fbc_history_free` (function, line 23) `void fbc_history_free(fbc_history *h)`
  - `fbc_history_push` (function, line 32) `int fbc_history_push(fbc_history *h, const char *text, size_t len)`
  - `fbc_history_prev` (function, line 53) `const char *fbc_history_prev(fbc_history *h, const char *cur, size_t curlen)`
  - `fbc_history_next` (function, line 63) `const char *fbc_history_next(fbc_history *h)`
  - `path_char` (function, line 70) `static int path_char(char c)`
  - `fbc_complete_split` (function, line 74) `long fbc_complete_split(const char *text, size_t n, char *base, size_t cap, size_t *prefix_off)`
  - `fbc_names_expr` (function, line 95) `size_t fbc_names_expr(const char *base, char *out, size_t cap)`
  - `fbc_complete_pick` (function, line 118) `size_t fbc_complete_pick(const char *names, const char *prefix, size_t plen,
                    ...`
  - `fbc_filter_passes` (function, line 159) `int fbc_filter_passes(int filter, int level)`
  - `fbc_filter_next` (function, line 168) `int fbc_filter_next(int filter)`
  - `fbc_filter_label` (function, line 173) `const char *fbc_filter_label(int filter)`
- Depends on: `include/fb_cmdline.h`, `include/fb_panes.h`, `include/freebug.h`

## src/fb_panes.c
- Layer: utility
- Language: c
- Symbols:
  - `tab_ok` (function, line 110) `static int tab_ok(int tab)`
  - `fbp_tab_label` (function, line 112) `const char *fbp_tab_label(int tab)`
  - `ieq` (function, line 114) `static int ieq(const char *a, const char *b)`
  - `fbp_tab_from_name` (function, line 123) `int fbp_tab_from_name(const char *name)`
  - `fbp_tab_wrap` (function, line 130) `int fbp_tab_wrap(int tab, int dir)`
  - `fbp_tab_span` (function, line 136) `void fbp_tab_span(int tab, double cell_w, double pad_cells, double *x, double *w)`
  - `fbp_tab_at` (function, line 145) `int fbp_tab_at(double px, double cell_w, double pad_cells)`
  - `fbp_is_pane` (function, line 155) `int fbp_is_pane(int tab)`
  - `fbp_js_quote` (function, line 157) `size_t fbp_js_quote(const char *s, size_t n, char *out, size_t cap)`
  - `fbp_expr` (function, line 186) `size_t fbp_expr(int tab, const char *sel, size_t n, char *out, size_t cap)`
- Depends on: `include/fb_panes.h`

## src/find_text.c
- Doc: find_text (ft_) -- find in page over the rendered text. spec/find_text.md.
- Layer: utility
- Language: c
- Symbols:
  - `ft_fold` (function, line 13) `uint32_t ft_fold(uint32_t cp)`
  - `is_ws` (function, line 33) `static int is_ws(uint32_t cp)`
  - `decode` (function, line 40) `static size_t decode(const unsigned char *s, size_t n, uint32_t *cp)`
  - `ft_compile` (function, line 59) `size_t ft_compile(const char *q, size_t qlen, uint32_t *out, size_t cap)`
  - `piece_len` (function, line 78) `static size_t piece_len(const ft_piece *p)`
  - `settle` (function, line 81) `static int settle(const ft_piece *p, size_t n, ft_pos *pos)`
  - `peek` (function, line 92) `static uint32_t peek(const ft_piece *p, ft_pos pos, size_t *adv)`
  - `match_at` (function, line 100) `static int match_at(const ft_piece *p, size_t n, ft_pos s, const uint32_t *q, size_t qn,
        ...`
  - `ft_search` (function, line 127) `ft_status ft_search(const ft_piece *pieces, size_t n, const uint32_t *q, size_t qn,
             ...`
  - `ft_spans` (function, line 158) `size_t ft_spans(const ft_piece *pieces, size_t n, const ft_match *m, size_t nm,
                f...`
  - `ft_step` (function, line 180) `long ft_step(long cur, size_t n, int dir)`
  - `FT_INVALID` (macro, line 4) `#define FT_INVALID`
- Depends on: `include/find_text.h`

## src/flat_tree.c
- Doc: move_node: return (n == NULL || n == root) ?
- Layer: utility
- Language: c
- Symbols:
  - `ft_move` (struct, line 9)
  - `ft_moves` (struct, line 13)
  - `walk_next` (function, line 20) `static lxb_dom_node_t *walk_next(lxb_dom_node_t *n, const lxb_dom_node_t *root, int descend)`
  - `grow` (function, line 26) `static int grow(void **p, size_t *cap, size_t need, size_t item)`
  - `move_node` (function, line 37) `static int move_node(ft_moves *r, lxb_dom_node_t *n, lxb_dom_node_t *to)`
  - `is_slot` (function, line 45) `static int is_slot(const lxb_dom_node_t *n)`
  - `attr_of` (function, line 49) `static const char *attr_of(lxb_dom_node_t *n, const char *name, size_t nl, size_t *len)`
  - `slot_named` (function, line 60) `static lxb_dom_node_t *slot_named(const ft_moves *r, size_t s0, const char *name, size_t nl)`
  - `collect_slots` (function, line 69) `static int collect_slots(ft_moves *r, lxb_dom_node_t *host)`
  - `project_host` (function, line 84) `static int project_host(ft_moves *r, lxb_dom_node_t *host)`
  - `ft_project` (function, line 109) `ft_moves *ft_project(lxb_dom_node_t *root)`
  - `ft_restore` (function, line 124) `void ft_restore(ft_moves *r)`
- Depends on: `include/flat_tree.h`

## src/flex_layout.c
- Doc: nn: model (9.7): grow distributes positive free space by grow factor and shrink distributes...
- Layer: presentation
- Language: c
- Symbols:
  - `nn` (function, line 20) `static double nn(double v)`
  - `fx_hypothetical` (function, line 24) `double fx_hypothetical(double basis, double min, double max)`
  - `resolve_flexible` (function, line 33) `static void resolve_flexible(const fx_item *items, size_t n, double inner, fx_result *out)`
  - `fx_flex_line` (function, line 89) `fx_status fx_flex_line(const fx_item *items, size_t n, double avail, double gap,
                ...`
  - `fx_grid_columns` (function, line 138) `fx_status fx_grid_columns(double avail, size_t ncols, double gap,
                          doubl...`
  - `fx_grid_column_count` (function, line 143) `int fx_grid_column_count(int flow, int cols, int rows, size_t items)`
  - `fx_autofill_count` (function, line 151) `size_t fx_autofill_count(double avail, double gap, double minw)`
  - `fx_grid_columns_weighted` (function, line 161) `fx_status fx_grid_columns_weighted(double avail, size_t ncols, double gap,
                      ...`
  - `fx_grid_columns_minmax` (function, line 195) `fx_status fx_grid_columns_minmax(double avail, size_t ncols, double gap,
                        ...`
  - `fx_grid_place_span` (function, line 265) `fx_status fx_grid_place_span(size_t nitems, size_t ncols, const int *span,
                      ...`
  - `fx_grid_area_hash` (function, line 407) `unsigned fx_grid_area_hash(const char *name)`
  - `area_token_is_null_cell` (function, line 431) `static int area_token_is_null_cell(const char *tok, size_t len)`
  - `fx_grid_areas_parse` (function, line 437) `fx_status fx_grid_areas_parse(const char *tmpl, fx_area_map *out)`
  - `fx_grid_area_rect` (function, line 512) `fx_status fx_grid_area_rect(const fx_area_map *m, unsigned name,
                            int ...`
  - `float_pack_impl` (function, line 554) `static fx_status float_pack_impl(const double *width, const int *side, size_t n,
                ...`
  - `fx_float_insets` (function, line 599) `fx_status fx_float_insets(const fx_float_rect *r, size_t n, double y, double h,
                 ...`
  - `fx_float_pack` (function, line 639) `fx_status fx_float_pack(const double *width, const int *side, size_t n,
                        d...`
  - `fx_float_pack_wrap` (function, line 644) `fx_status fx_float_pack_wrap(const double *width, const int *side, size_t n,
                    ...`
  - `fx_float_pack_mq` (function, line 661) `fx_status fx_float_pack_mq(const double *width, const int *side,
                           const...`
  - `fx_grid_cell` (function, line 693) `void fx_grid_cell(size_t index, size_t ncols, size_t *row, size_t *col)`
  - `fx_auto_margins` (function, line 705) `fx_status fx_auto_margins(fx_result *res, size_t n, const unsigned char *auto_l,
                ...`
  - `fx_auto_min_size` (function, line 728) `double fx_auto_min_size(double min_content, double basis, double author_min,
                    ...`
  - `fx_multicol_used` (function, line 745) `fx_status fx_multicol_used(double avail_w, int column_count, double column_width,
               ...`
  - `fx_multicol_balance` (function, line 782) `fx_status fx_multicol_balance(const double *heights, size_t n, int ncol,
                        ...`
  - `fx_justify_name` (function, line 813) `const char *fx_justify_name(fx_justify j)`
  - `fx_column_place` (function, line 826) `fx_status fx_column_place(const double *h, const double *grow, size_t n, double gap,
            ...`
  - `fx_column_place_m` (function, line 833) `fx_status fx_column_place_m(const double *h, const double *grow, const int *mauto,
              ...`
  - `fx_cross_offset` (function, line 894) `double fx_cross_offset(double avail, double w, int align, int mauto_l, int mauto_r)`
  - `gl_ws` (function, line 906) `static int gl_ws(char c)`
  - `gl_lower` (function, line 910) `static int gl_lower(char c)`
  - `gl_kw` (function, line 913) `static int gl_kw(const char *p, const char *end, const char *kw)`
  - `gl_int` (function, line 923) `static int gl_int(const char *p, const char *end, long cap, long *out)`
  - `gl_side_range` (function, line 938) `static int gl_side_range(const char *p, const char *end, int *out)`
  - `fx_grid_line_side` (function, line 961) `int fx_grid_line_side(const char *s, int *out)`
  - `fx_grid_line_parse` (function, line 969) `int fx_grid_line_parse(const char *v, int *start, int *end)`
  - `gl_is_span` (function, line 986) `static int gl_is_span(int v)`
  - `gl_is_line` (function, line 987) `static int gl_is_line(int v)`
  - `fx_grid_line_resolve` (function, line 989) `void fx_grid_line_resolve(int start, int end, int ntracks, int *pos0, int *span)`
  - `fx_col_free_split` (function, line 1031) `fx_status fx_col_free_split(double free_px, const int *grow, const int *mauto, size_t n,
        ...`
  - `fx_abspos_static` (function, line 1061) `void fx_abspos_static(int justify, int align, int direction, double cw, double ch,
              ...`
  - `FX_MAX_ITEMS` (function, line 5) `* bounded by FX_MAX_ITEMS (no VLAs). The flex algorithm follows the CSS single-line * model (9.7): grow distributes...`
  - `FX_EPS` (macro, line 17) `#define FX_EPS`
- Depends on: `include/flex_layout.h`


Next: [KB_src_p6.md](KB_src_p6.md)
