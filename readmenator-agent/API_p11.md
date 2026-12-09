# API (page 11 of 17)
Previous: [API_p10.md](API_p10.md)

## src/css_vars.c
Depends on: `include/css_select.h`, `include/css_vars.h`
- `name_hash` (function) `src/css_vars.c:12` `static size_t name_hash(const char *s, size_t n)`
- `dup_n` (function) `src/css_vars.c:21` `static char *dup_n(const char *s, size_t n)`
- `find_slot` (function) `src/css_vars.c:32` `static size_t find_slot(const cvr_table *t, const char *name, size_t nlen)` -- Index into t->slot where name lives, or the empty slot where it would go. * Requires t->nslot > t->n (the index is...
- `grow` (function) `src/css_vars.c:45` `static int grow(cvr_table *t)` -- Requires t->nslot > t->n (the index is never full). static size_t find_slot(const cvr_table *t, const char *name...
- `cvr_set` (function) `src/css_vars.c:67` `int cvr_set(cvr_table *t, const char *name, size_t nlen, const char *value, size_t vlen)`
- `cvr_get` (function) `src/css_vars.c:94` `const char *cvr_get(const cvr_table *t, const char *name, size_t nlen)`
- `cvr_count` (function) `src/css_vars.c:100` `size_t cvr_count(const cvr_table *t)`
- `cvr_reset` (function) `src/css_vars.c:102` `void cvr_reset(cvr_table *t)`
- `cvr_free` (function) `src/css_vars.c:112` `void cvr_free(cvr_table *t)`
- `is_ws` (function) `src/css_vars.c:120` `static int is_ws(char c)`
- `without_important` (function) `src/css_vars.c:124` `static size_t without_important(const char *val, size_t n)` -- Length of val[0,n) once a trailing !important (optional blanks around the '!') * is removed, trailing blanks included.
- `cvr_collect_decls` (function) `src/css_vars.c:139` `void cvr_collect_decls(cvr_table *t, const char *s, size_t a, size_t b)`
- `wide_keyword` (function) `src/css_vars.c:168` `static int wide_keyword(const char *v)` -- A stored value that is a CSS-wide keyword (Cascade 5 §7.3), compared whole and case-insensitively: 1 = initial /...
- `scope_get` (function) `src/css_vars.c:179` `static const char *scope_get(const cvr_scope *sc, const char *name, size_t nlen)`
- `env_value` (function) `src/css_vars.c:204` `static const char *env_value(const char *name, size_t n)` -- The value an env() name resolves to on this device class (CSS Environment Variables 1): a desktop window has no...
- `resolve_rec` (function) `src/css_vars.c:214` `static int resolve_rec(const char *val, size_t vlen, char *out, size_t outcap,
                  ...`
- `cvr_resolve` (function) `src/css_vars.c:303` `int cvr_resolve(const char *val, char *out, size_t outcap, const cvr_scope *sc)`
- `cvr_lookup` (function) `src/css_vars.c:312` `const char *cvr_lookup(const cvr_scope *sc, const char *name, size_t nlen)`

## src/data_url.c
Depends on: `include/data_url.h`
- `lower` (function) `src/data_url.c:16` `static int lower(char c)`
- `ci_starts_with` (function) `src/data_url.c:20` `static int ci_starts_with(const char *s, const char *prefix)`
- `du_is_data_url` (function) `src/data_url.c:28` `int du_is_data_url(const char *url)`
- `du_base64_payload` (function) `src/data_url.c:32` `du_status du_base64_payload(const char *url, const char **payload, size_t *payload_len)`
- `du_shape_ok` (function) `src/data_url.c:59` `du_status du_shape_ok(const char *url)`
- `b64_val` (function) `src/data_url.c:70` `static int b64_val(unsigned char c)` -- 0-63 for a base64 alphabet character, -1 otherwise.
- `du_base64_decode` (function) `src/data_url.c:79` `du_status du_base64_decode(const char *b64, size_t b64_len, uint8_t **out, size_t *out_len)`
- `hexval` (function) `src/data_url.c:117` `static int hexval(char c)`
- `ascii_ws` (function) `src/data_url.c:124` `static int ascii_ws(char c)`
- `ends_ci` (function) `src/data_url.c:129` `static int ends_ci(const char *s, size_t n, const char *suf)` -- } static int hexval(char c) { if (c >= '0' && c <= '9') return c - '0'; if (c >= 'a' && c <= 'f') return c - 'a' +...
- `du_decode` (function) `src/data_url.c:140` `du_status du_decode(const char *url, char *mime, size_t mime_cap, uint8_t **out, size_t *out_len)`

## src/disk_store.c
Depends on: `include/disk_store.h`, `include/local_store.h`, `include/util.h`
- `fsync_dir` (function) `src/disk_store.c:32` `static void fsync_dir(const char *path)` -- Best-effort fsync of the directory holding path, for crash durability of the * rename.
- `map_ls` (function) `src/disk_store.c:50` `static ds_status map_ls(ls_status s)`
- `ds_write` (function) `src/disk_store.c:66` `ds_status ds_write(const char *path, const uint8_t key[LS_KEY_LEN], ls_aead aead,
               ...`
- `ds_read` (function) `src/disk_store.c:103` `ds_status ds_read(const char *path, const uint8_t key[LS_KEY_LEN],
                  uint8_t **ou...`
- `ds_free` (function) `src/disk_store.c:136` `void ds_free(uint8_t *buf, size_t len)`

## src/doc_title.c
Depends on: `include/doc_title.h`
- `is_ascii_space` (function) `src/doc_title.c:19` `static int is_ascii_space(unsigned c)`
- `is_bidi_control` (function) `src/doc_title.c:23` `static int is_bidi_control(uint32_t cp)`
- `lower` (function) `src/doc_title.c:28` `static unsigned lower(unsigned c)`
- `utf8_next` (function) `src/doc_title.c:62` `static size_t utf8_next(const unsigned char *s, size_t n, uint32_t *cp)` -- } else { b[0] = (unsigned char)(0xF0u | (cp >> 18)); b[1] = (unsigned char)(0x80u | ((cp >> 12) & 0x3Fu)); b[2] =...
- `char_ref` (function) `src/doc_title.c:83` `static size_t char_ref(const unsigned char *s, size_t n, uint32_t *cp)` -- A character reference at s[0] == '&'.
- `at_end_tag` (function) `src/doc_title.c:116` `static int at_end_tag(const unsigned char *s, size_t i, size_t n, const char *name)` -- } if (i == d0) return 0; if (i < n && s[i] == ';') ++i; cp = v; return i; } for (size_t k = 0; k < sizeof named /...
- `find_end_tag` (function) `src/doc_title.c:125` `static size_t find_end_tag(const unsigned char *s, size_t i, size_t n, const char *name)`
- `dt_scan` (function) `src/doc_title.c:131` `int dt_scan(const char *html, size_t len, char *out, size_t cap)`

## src/dom.c
Depends on: `include/css_chain.h`, `include/css_select.h`, `include/dom.h`, `include/html_parse.h`, `include/util.h`
- `to_lower_buf` (function) `src/dom.c:33` `static int to_lower_buf(const char *s, size_t n, char *out, size_t outcap)` -- #include <stdint.h> #include <stdlib.h> #include <string.h> #include <lexbor/dom/dom.h> #include...
- `ptr_hash` (function) `src/dom.c:45` `static size_t ptr_hash(const void *p)`
- `sm_entry_append` (function) `src/dom.c:70` `static int sm_entry_append(sm_entry *e, dom_node_id id)`
- `sm_grow` (function) `src/dom.c:82` `static int sm_grow(strmap *m)`
- `sm_put` (function) `src/dom.c:99` `static int sm_put(strmap *m, const char *key, size_t klen, dom_node_id id)`
- `sm_find` (function) `src/dom.c:127` `static const sm_entry *sm_find(const strmap *m, const char *key, size_t klen)`
- `sm_free` (function) `src/dom.c:139` `static void sm_free(strmap *m)`
- `pm_grow` (function) `src/dom.c:166` `static int pm_grow(ptrmap *m)`
- `pm_put` (function) `src/dom.c:183` `static int pm_put(ptrmap *m, const void *key, dom_node_id id)`
- `pm_get` (function) `src/dom.c:200` `static int pm_get(const ptrmap *m, const void *key, dom_node_id *out)`
- `pm_free` (function) `src/dom.c:211` `static void pm_free(ptrmap *m)`
- `node_next` (function) `src/dom.c:234` `static lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` -- struct dom_index { lxb_dom_node_t      **nodes;    /* arena: id -> element node, in document order size_t...
- `valid` (function) `src/dom.c:244` `static int valid(const dom_index *idx, dom_node_id n)`
- `index_element` (function) `src/dom.c:256` `static int index_element(dom_index *idx, lxb_dom_element_t *el, dom_node_id id)` -- A handle that is an ELEMENT: every element-only operation (tag, attributes, selectors, innerHTML, being a parent)...
- `dom_build` (function) `src/dom.c:293` `dom_status dom_build(const hp_document *doc, dom_index **out)`
- `dom_free` (function) `src/dom.c:335` `void dom_free(dom_index *idx)`
- `dom_mutation_count` (function) `src/dom.c:347` `uint64_t dom_mutation_count(const dom_index *idx)`
- `dom_note_repaint` (function) `src/dom.c:351` `void dom_note_repaint(dom_index *idx)`
- `dom_node_count` (function) `src/dom.c:355` `size_t dom_node_count(const dom_index *idx)`
- `node_in_document` (function) `src/dom.c:363` `static int node_in_document(const lxb_dom_node_t *node)` -- 1 when `node` is in the document tree (its topmost ancestor is the document node).
- `dom_get_element_by_id` (function) `src/dom.c:369` `dom_node_id dom_get_element_by_id(const dom_index *idx, const char *id)`
- `dom_is_connected` (function) `src/dom.c:375` `int dom_is_connected(const dom_index *idx, dom_node_id node)`
- `dom_get_connected_by_id` (function) `src/dom.c:379` `dom_node_id dom_get_connected_by_id(const dom_index *idx, const char *id)`
- `copy_ids` (function) `src/dom.c:402` `static size_t copy_ids(const sm_entry *e, dom_node_id *out, size_t cap)`
- `dom_live_by_tag` (function) `src/dom.c:409` `size_t dom_live_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap)`
- `dom_get_by_tag` (function) `src/dom.c:427` `size_t dom_get_by_tag(const dom_index *idx, const char *tag,
                      dom_node_id *o...`
- `dom_get_by_class` (function) `src/dom.c:436` `size_t dom_get_by_class(const dom_index *idx, const char *cls,
                        dom_node_i...`
- `id_of` (function) `src/dom.c:449` `static dom_node_id id_of(const dom_index *idx, const lxb_dom_node_t *node)` -- Max complex selectors in one comma-separated list.
- `parse_selector_list` (function) `src/dom.c:459` `static size_t parse_selector_list(const char *sel, css_sel *out, size_t cap)` -- Parses a selector list "a, b, c" into up to cap css_sel.
- `node_matches_any` (function) `src/dom.c:501` `static int node_matches_any(const lxb_dom_node_t *cn, const css_sel *sels, size_t nsel,
         ...` -- s.order = (int)n; s.rule = 0; out[n++] = s; } } start = i + 1; } break; default: break; } } return n; } /* Nonzero...
- `count` (function) `src/dom.c:510` `* count (may exceed cap), and returns DOM_NODE_NONE. */
static dom_node_id qs_walk(const dom_inde...`
- `dom_query_selector` (function) `src/dom.c:540` `dom_node_id dom_query_selector(const dom_index *idx, dom_node_id root,
                          ...`
- `dom_query_selector_all` (function) `src/dom.c:549` `size_t dom_query_selector_all(const dom_index *idx, dom_node_id root,
                           ...`
- `dom_matches` (function) `src/dom.c:560` `int dom_matches(const dom_index *idx, dom_node_id node, const char *selector)`
- `dom_closest` (function) `src/dom.c:569` `dom_node_id dom_closest(const dom_index *idx, dom_node_id node,
                        const cha...`
- `dom_document_position` (function) `src/dom.c:585` `size_t dom_document_position(const dom_index *idx, dom_node_id node)`
- `dom_precedes` (function) `src/dom.c:590` `int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b)`
- `dom_node_at` (function) `src/dom.c:595` `dom_node_id dom_node_at(const dom_index *idx, size_t position)`
- `dom_parent` (function) `src/dom.c:600` `dom_node_id dom_parent(const dom_index *idx, dom_node_id node)`
- `dom_first_child` (function) `src/dom.c:610` `dom_node_id dom_first_child(const dom_index *idx, dom_node_id node)`
- `dom_next_sibling` (function) `src/dom.c:618` `dom_node_id dom_next_sibling(const dom_index *idx, dom_node_id node)`
- `dom_tag_name` (function) `src/dom.c:626` `const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len)`
- `dom_get_attribute` (function) `src/dom.c:637` `const char *dom_get_attribute(const dom_index *idx, dom_node_id node,
                           ...`
- `dom_attribute_names` (function) `src/dom.c:659` `size_t dom_attribute_names(const dom_index *idx, dom_node_id node,
                           con...`
- `dom_text_content` (function) `src/dom.c:677` `const char *dom_text_content(const dom_index *idx, dom_node_id node, size_t *len)`
- `dom_document_title` (function) `src/dom.c:687` `const char *dom_document_title(const dom_index *idx, size_t *len)`
- `dom_set_text_content` (function) `src/dom.c:700` `dom_status dom_set_text_content(dom_index *idx, dom_node_id node,
                               ...`
- `dom_set_document_title` (function) `src/dom.c:735` `dom_status dom_set_document_title(dom_index *idx, const char *text, size_t len)`
- `idx_push` (function) `src/dom.c:747` `static dom_status idx_push(dom_index *idx, lxb_dom_node_t *node, dom_node_id *out_id)` -- } dom_status dom_set_document_title(dom_index *idx, const char *text, size_t len) { if (idx != NULL)...
- `dom_create_element` (function) `src/dom.c:765` `dom_status dom_create_element(dom_index *idx, const char *tag, dom_node_id *out_id)`
- `dom_append_child` (function) `src/dom.c:785` `dom_status dom_append_child(dom_index *idx, dom_node_id parent, dom_node_id child)`
- `dom_remove_child` (function) `src/dom.c:800` `dom_status dom_remove_child(dom_index *idx, dom_node_id parent, dom_node_id child)`
- `dom_set_attribute` (function) `src/dom.c:809` `dom_status dom_set_attribute(dom_index *idx, dom_node_id node,
                             const...`
- `dom_remove_attribute` (function) `src/dom.c:839` `dom_status dom_remove_attribute(dom_index *idx, dom_node_id node, const char *name)`
- `index_subtree` (function) `src/dom.c:849` `static dom_status index_subtree(dom_index *idx, lxb_dom_node_t *sub)` -- } return DOM_OK; } dom_status dom_remove_attribute(dom_index *idx, dom_node_id node, const char *name) { if (idx !=...
- `dom_set_inner_html` (function) `src/dom.c:859` `dom_status dom_set_inner_html(dom_index *idx, dom_node_id node,
                              con...`
- `ih_append` (function) `src/dom.c:913` `static lxb_status_t ih_append(const lxb_char_t *data, size_t len, void *ctx)`
- `ih_free` (function) `src/dom.c:940` `static void ih_free(ih_acc *a)`
- `dom_get_inner_html` (function) `src/dom.c:967` `dom_status dom_get_inner_html(const dom_index *idx, dom_node_id node,
                           ...`
- `dom_insert_before` (function) `src/dom.c:997` `dom_status dom_insert_before(dom_index *idx, dom_node_id parent, dom_node_id child,
             ...`
- `dom_clone_node` (function) `src/dom.c:1015` `dom_status dom_clone_node(dom_index *idx, dom_node_id node, int deep, dom_node_id *out_id)`
- `dom_move_children` (function) `src/dom.c:1029` `dom_status dom_move_children(dom_index *idx, dom_node_id src, dom_node_id parent,
               ...`
- `char_kind` (function) `src/dom.c:1063` `static int char_kind(const lxb_dom_node_t *n)`
- `handle_of` (function) `src/dom.c:1074` `static dom_node_id handle_of(dom_index *idx, lxb_dom_node_t *n)` -- /* --- text and comment nodes (spec/dom.md 9) --- static int char_kind(const lxb_dom_node_t *n) { switch (n->type) {...
- `dom_node_kind` (function) `src/dom.c:1082` `int dom_node_kind(const dom_index *idx, dom_node_id node)`
- `dom_child_node` (function) `src/dom.c:1086` `dom_node_id dom_child_node(dom_index *idx, dom_node_id node, int last)`
- `dom_sibling_node` (function) `src/dom.c:1093` `dom_node_id dom_sibling_node(dom_index *idx, dom_node_id node, int prev)`
- `dom_create_char_node` (function) `src/dom.c:1100` `dom_status dom_create_char_node(dom_index *idx, int kind, const char *text, size_t len,
         ...`
- `dom_handle_of_native` (function) `src/dom.c:1114` `dom_node_id dom_handle_of_native(dom_index *idx, const void *native)`
- `dom_native_node` (function) `src/dom.c:1120` `const void *dom_native_node(const dom_index *idx, dom_node_id node)`

## src/dom_debug.c
Depends on: `include/box_style.h`, `include/css.h`, `include/dom_debug.h`, `include/flex_layout.h`, `include/page_view.h`
- `dd_putc` (function) `src/dom_debug.c:31` `static void dd_putc(dd_cursor *c, char ch)`
- `dd_emit` (function) `src/dom_debug.c:36` `static void dd_emit(dd_cursor *c, const char *s, size_t len)`
- `dd_puts` (function) `src/dom_debug.c:40` `static void dd_puts(dd_cursor *c, const char *s)`
- `dd_printf` (function) `src/dom_debug.c:48` `static void dd_printf(dd_cursor *c, const char *fmt, ...)` -- Formats short fixed fields (ints, hex colours, fixed tokens) only; the variable hostile fields go through dd_field.
- `dd_w` (function) `src/dom_debug.c:80` `static int dd_w(int v)` -- A border/outline width or radius that is unset (PV_LEN_UNSET) or negative reads as * 0 ("no border"); otherwise the...
- `dd_color` (function) `src/dom_debug.c:83` `static void dd_color(dd_cursor *c, int rgb)` -- A border/outline width or radius that is unset (PV_LEN_UNSET) or negative reads as * 0 ("no border"); otherwise the...
- `dd_display_name` (function) `src/dom_debug.c:88` `static const char *dd_display_name(int d)`
- `dd_justify_name` (function) `src/dom_debug.c:96` `static const char *dd_justify_name(int j)`
- `dd_align_name` (function) `src/dom_debug.c:108` `static const char *dd_align_name(int a)`
- `dd_position_name` (function) `src/dom_debug.c:118` `static const char *dd_position_name(int p)`
- `dd_visibility_name` (function) `src/dom_debug.c:129` `static const char *dd_visibility_name(int v)`
- `dd_mix_blend_name` (function) `src/dom_debug.c:137` `static const char *dd_mix_blend_name(int m)`
- `dd_overflow_name` (function) `src/dom_debug.c:157` `static const char *dd_overflow_name(int o)`
- `dd_cursor_name` (function) `src/dom_debug.c:166` `static const char *dd_cursor_name(int c)`
- `dd_text_overflow_name` (function) `src/dom_debug.c:199` `static const char *dd_text_overflow_name(int t)`
- `dd_inset` (function) `src/dom_debug.c:204` `static int dd_inset(int v)` -- case CSS_CUR_PROGRESS:    return "progress"; case CSS_CUR_NO_DROP:     return "no-drop"; case CSS_CUR_VERTICAL_TEXT...
- `dd_object_fit_name` (function) `src/dom_debug.c:208` `static const char *dd_object_fit_name(int o)`
- `dd_image_rendering_name` (function) `src/dom_debug.c:219` `static const char *dd_image_rendering_name(int r)`
- `dd_border_style_name` (function) `src/dom_debug.c:228` `static const char *dd_border_style_name(int s)`
- `dd_box_line` (function) `src/dom_debug.c:261` `static void dd_box_line(dd_cursor *c, size_t id, const pv_box_def *b)`
- `dd_block_line` (function) `src/dom_debug.c:323` `static void dd_block_line(dd_cursor *c, size_t i, const rd_block *b)`
- `dd_format` (function) `src/dom_debug.c:400` `size_t dd_format(const rd_doc *doc, char *out, size_t cap)`
- `dd_format_css` (function) `src/dom_debug.c:432` `size_t dd_format_css(const rd_doc *doc, char *out, size_t cap)` -- } dd_puts(&c, "[blocks]\n"); for (size_t i = 0; i < nblocks; ++i) { const rd_block *b = rd_at(doc, i); if (b !=...

## src/download.c
Depends on: `include/download.h`, `include/pdf_export.h`
- `lc` (function) `src/download.c:13` `static int lc(int c)` -- download — pure helpers for "save this resource to disk".
- `ci_find` (function) `src/download.c:19` `static const char *ci_find(const char *hay, const char *needle)` -- #include "download.h" #include "pdf_export.h"   /* pe_safe_basename: the single audited sanitizer #include <ctype.h>...
- `media_type` (function) `src/download.c:33` `static void media_type(const char *content_type, char *buf, size_t bufsz)` -- Writes the lowercased media type of content_type (the part before ';', with * surrounding spaces trimmed) into buf.
- `dl_should_download` (function) `src/download.c:47` `int dl_should_download(const char *content_type, const char *content_disposition)`
- `dl_ext_for_type` (function) `src/download.c:58` `const char *dl_ext_for_type(const char *content_type)`
- `copy_span` (function) `src/download.c:85` `static void copy_span(const char *src, const char *end, char *buf, size_t bufsz)` -- { "application/xhtml+xml",  ".html" }, { "text/plain",            ".txt"  }, { "image/png",             ".png"  }, {...
- `extract_disposition_name` (function) `src/download.c:96` `static int extract_disposition_name(const char *cd, char *buf, size_t bufsz)` -- Extracts a filename candidate from a Content-Disposition value into buf.
- `extract_url_name` (function) `src/download.c:134` `static int extract_url_name(const char *url, char *buf, size_t bufsz)` -- Extracts the last path segment of url (without ?query or #fragment) into buf. * Returns 1 if a non-empty candidate...
- `has_extension` (function) `src/download.c:148` `static int has_extension(const char *name)` -- Does name already carry an extension (a '.' past the first byte with at least * one character after it)?
- `dl_pick_name` (function) `src/download.c:153` `dl_status dl_pick_name(const char *url, const char *content_disposition,
                       c...`
- `dl_build_path` (function) `src/download.c:195` `dl_status dl_build_path(const char *dir, const char *name, char *out, size_t outsz)`
- `dl_check_size` (function) `src/download.c:213` `dl_status dl_check_size(size_t len)`

## src/exact_key.c
Depends on: `include/exact_key.h`
- `ek_init` (function) `src/exact_key.c:6` `void ek_init(ek_key *k)`
- `ek_reset` (function) `src/exact_key.c:13` `void ek_reset(ek_key *k)`
- `ek_put` (function) `src/exact_key.c:19` `void ek_put(ek_key *k, const void *p, size_t len)`
- `ek_equal` (function) `src/exact_key.c:36` `int ek_equal(const ek_key *a, const ek_key *b)`
- `ek_swap` (function) `src/exact_key.c:41` `void ek_swap(ek_key *a, ek_key *b)`
- `ek_free` (function) `src/exact_key.c:48` `void ek_free(ek_key *k)`

## src/fb_cmdline.c
Depends on: `include/fb_cmdline.h`, `include/fb_panes.h`, `include/freebug.h`
- `dup_n` (function) `src/fb_cmdline.c:10` `static char *dup_n(const char *s, size_t n)`
- `fbc_history_init` (function) `src/fb_cmdline.c:19` `void fbc_history_init(fbc_history *h)`
- `fbc_history_free` (function) `src/fb_cmdline.c:23` `void fbc_history_free(fbc_history *h)`
- `fbc_history_push` (function) `src/fb_cmdline.c:32` `int fbc_history_push(fbc_history *h, const char *text, size_t len)`
- `fbc_history_prev` (function) `src/fb_cmdline.c:53` `const char *fbc_history_prev(fbc_history *h, const char *cur, size_t curlen)`
- `fbc_history_next` (function) `src/fb_cmdline.c:63` `const char *fbc_history_next(fbc_history *h)`
- `path_char` (function) `src/fb_cmdline.c:70` `static int path_char(char c)`
- `fbc_complete_split` (function) `src/fb_cmdline.c:74` `long fbc_complete_split(const char *text, size_t n, char *base, size_t cap, size_t *prefix_off)`
- `fbc_names_expr` (function) `src/fb_cmdline.c:95` `size_t fbc_names_expr(const char *base, char *out, size_t cap)`
- `fbc_complete_pick` (function) `src/fb_cmdline.c:118` `size_t fbc_complete_pick(const char *names, const char *prefix, size_t plen,
                    ...`
- `fbc_filter_passes` (function) `src/fb_cmdline.c:159` `int fbc_filter_passes(int filter, int level)`
- `fbc_filter_next` (function) `src/fb_cmdline.c:168` `int fbc_filter_next(int filter)`
- `fbc_filter_label` (function) `src/fb_cmdline.c:173` `const char *fbc_filter_label(int filter)`

## src/fb_panes.c
Depends on: `include/fb_panes.h`
- `tab_ok` (function) `src/fb_panes.c:110` `static int tab_ok(int tab)`
- `fbp_tab_label` (function) `src/fb_panes.c:112` `const char *fbp_tab_label(int tab)`
- `ieq` (function) `src/fb_panes.c:114` `static int ieq(const char *a, const char *b)`
- `fbp_tab_from_name` (function) `src/fb_panes.c:123` `int fbp_tab_from_name(const char *name)`
- `fbp_tab_wrap` (function) `src/fb_panes.c:130` `int fbp_tab_wrap(int tab, int dir)`
- `fbp_tab_span` (function) `src/fb_panes.c:136` `void fbp_tab_span(int tab, double cell_w, double pad_cells, double *x, double *w)`
- `fbp_tab_at` (function) `src/fb_panes.c:145` `int fbp_tab_at(double px, double cell_w, double pad_cells)`
- `fbp_is_pane` (function) `src/fb_panes.c:155` `int fbp_is_pane(int tab)`
- `fbp_js_quote` (function) `src/fb_panes.c:157` `size_t fbp_js_quote(const char *s, size_t n, char *out, size_t cap)`
- `fbp_expr` (function) `src/fb_panes.c:186` `size_t fbp_expr(int tab, const char *sel, size_t n, char *out, size_t cap)`

## src/find_text.c
Depends on: `include/find_text.h`
- `ft_fold` (function) `src/find_text.c:13` `uint32_t ft_fold(uint32_t cp)`
- `is_ws` (function) `src/find_text.c:33` `static int is_ws(uint32_t cp)`
- `decode` (function) `src/find_text.c:40` `static size_t decode(const unsigned char *s, size_t n, uint32_t *cp)` -- if (cp >= 0x391u && cp <= 0x3A9u && cp != 0x3A2u) return cp + 0x20u; if (cp == 0x3C2u) return 0x3C3u...
- `ft_compile` (function) `src/find_text.c:59` `size_t ft_compile(const char *q, size_t qlen, uint32_t *out, size_t cap)`
- `piece_len` (function) `src/find_text.c:78` `static size_t piece_len(const ft_piece *p)`
- `settle` (function) `src/find_text.c:81` `static int settle(const ft_piece *p, size_t n, ft_pos *pos)` -- if (is_ws(cp)) { pending_space = (n > 0); continue; } if (pending_space) { if (n + 1 >= cap) break; out[n++] = ' '...
- `peek` (function) `src/find_text.c:92` `static uint32_t peek(const ft_piece *p, ft_pos pos, size_t *adv)` -- static size_t piece_len(const ft_piece *p) { return p->text != NULL ? p->len : 0; } /* Moves pos onto a readable byte.
- `match_at` (function) `src/find_text.c:100` `static int match_at(const ft_piece *p, size_t n, ft_pos s, const uint32_t *q, size_t qn,
        ...` -- if (pos->piece < n && p[pos->piece].gap_before) gap = 1; } return pos->piece < n ? gap : -1; } /* Reads the code...
- `ft_search` (function) `src/find_text.c:127` `ft_status ft_search(const ft_piece *pieces, size_t n, const uint32_t *q, size_t qn,
             ...`
- `ft_spans` (function) `src/find_text.c:158` `size_t ft_spans(const ft_piece *pieces, size_t n, const ft_match *m, size_t nm,
                f...`
- `ft_step` (function) `src/find_text.c:180` `long ft_step(long cur, size_t n, int dir)`

## src/flex_layout.c
Depends on: `include/flex_layout.h`
- `nn` (function) `src/flex_layout.c:19` `static double nn(double v)` -- bounded by FX_MAX_ITEMS (no VLAs).
- `fx_flex_line` (function) `src/flex_layout.c:23` `fx_status fx_flex_line(const fx_item *items, size_t n, double avail, double gap,
                ...`
- `fx_grid_columns` (function) `src/flex_layout.c:128` `fx_status fx_grid_columns(double avail, size_t ncols, double gap,
                          doubl...`
- `fx_grid_column_count` (function) `src/flex_layout.c:133` `int fx_grid_column_count(int flow, int cols, int rows, size_t items)`
- `fx_autofill_count` (function) `src/flex_layout.c:141` `size_t fx_autofill_count(double avail, double gap, double minw)`
- `fx_grid_columns_weighted` (function) `src/flex_layout.c:151` `fx_status fx_grid_columns_weighted(double avail, size_t ncols, double gap,
                      ...`
- `fx_grid_columns_minmax` (function) `src/flex_layout.c:185` `fx_status fx_grid_columns_minmax(double avail, size_t ncols, double gap,
                        ...`
- `fx_grid_place_span` (function) `src/flex_layout.c:255` `fx_status fx_grid_place_span(size_t nitems, size_t ncols, const int *span,
                      ...`
- `fx_grid_area_hash` (function) `src/flex_layout.c:397` `unsigned fx_grid_area_hash(const char *name)`
- `area_token_is_null_cell` (function) `src/flex_layout.c:421` `static int area_token_is_null_cell(const char *tok, size_t len)` -- 0 is reserved for "no name" (the null cell token), so a name that hashes to * it is nudged; the alternative is a...
- `fx_grid_areas_parse` (function) `src/flex_layout.c:427` `fx_status fx_grid_areas_parse(const char *tmpl, fx_area_map *out)`
- `fx_grid_area_rect` (function) `src/flex_layout.c:502` `fx_status fx_grid_area_rect(const fx_area_map *m, unsigned name,
                            int ...`
- `float_pack_impl` (function) `src/flex_layout.c:544` `static fx_status float_pack_impl(const double *width, const int *side, size_t n,
                ...` -- Shared packer: wrap == 0 is the single-row v1 contract (overflow clamps in place); wrap != 0 starts a new row...
- `fx_float_insets` (function) `src/flex_layout.c:589` `fx_status fx_float_insets(const fx_float_rect *r, size_t n, double y, double h,
                 ...`
- `fx_float_pack` (function) `src/flex_layout.c:629` `fx_status fx_float_pack(const double *width, const int *side, size_t n,
                        d...`
- `fx_float_pack_wrap` (function) `src/flex_layout.c:634` `fx_status fx_float_pack_wrap(const double *width, const int *side, size_t n,
                    ...`
- `fx_float_pack_mq` (function) `src/flex_layout.c:651` `fx_status fx_float_pack_mq(const double *width, const int *side,
                           const...`
- `fx_grid_cell` (function) `src/flex_layout.c:683` `void fx_grid_cell(size_t index, size_t ncols, size_t *row, size_t *col)`
- `fx_auto_margins` (function) `src/flex_layout.c:695` `fx_status fx_auto_margins(fx_result *res, size_t n, const unsigned char *auto_l,
                ...` -- } void fx_grid_cell(size_t index, size_t ncols, size_t *row, size_t *col) { if (row == NULL || col == NULL) return...
- `fx_auto_min_size` (function) `src/flex_layout.c:718` `double fx_auto_min_size(double min_content, double basis, double author_min,
                    ...`
- `fx_multicol_used` (function) `src/flex_layout.c:735` `fx_status fx_multicol_used(double avail_w, int column_count, double column_width,
               ...`
- `fx_multicol_balance` (function) `src/flex_layout.c:772` `fx_status fx_multicol_balance(const double *heights, size_t n, int ncol,
                        ...`
- `fx_justify_name` (function) `src/flex_layout.c:803` `const char *fx_justify_name(fx_justify j)`
- `fx_column_place` (function) `src/flex_layout.c:815` `fx_status fx_column_place(const double *h, const double *grow, size_t n, double gap,
            ...`
- `fx_column_place_m` (function) `src/flex_layout.c:822` `fx_status fx_column_place_m(const double *h, const double *grow, const int *mauto,
              ...`
- `fx_cross_offset` (function) `src/flex_layout.c:883` `double fx_cross_offset(double avail, double w, int align, int mauto_l, int mauto_r)`
- `gl_ws` (function) `src/flex_layout.c:895` `static int gl_ws(char c)` -- } double fx_cross_offset(double avail, double w, int align, int mauto_l, int mauto_r) { double room = avail - w; if...
- `gl_lower` (function) `src/flex_layout.c:899` `static int gl_lower(char c)`
- `gl_kw` (function) `src/flex_layout.c:902` `static int gl_kw(const char *p, const char *end, const char *kw)` -- if (mauto_r) return 0.0; if (align == 1) return room / 2.0; if (align == 2) return room; return 0.0; } /* ASCII...
- `gl_int` (function) `src/flex_layout.c:912` `static int gl_int(const char *p, const char *end, long cap, long *out)` -- A CSS <integer> (optional sign, digits only) filling exactly [p, end).
- `gl_side_range` (function) `src/flex_layout.c:927` `static int gl_side_range(const char *p, const char *end, int *out)` -- int neg = 0; if (p < end && (*p == '+' || *p == '-')) { neg = (*p == '-'); ++p; } if (p >= end) return 0; long v =...
- `fx_grid_line_side` (function) `src/flex_layout.c:950` `int fx_grid_line_side(const char *s, int *out)`
- `fx_grid_line_parse` (function) `src/flex_layout.c:958` `int fx_grid_line_parse(const char *v, int *start, int *end)`
- `gl_is_span` (function) `src/flex_layout.c:975` `static int gl_is_span(int v)`
- `gl_is_line` (function) `src/flex_layout.c:976` `static int gl_is_line(int v)`
- `fx_grid_line_resolve` (function) `src/flex_layout.c:978` `void fx_grid_line_resolve(int start, int end, int ntracks, int *pos0, int *span)`
- `fx_col_free_split` (function) `src/flex_layout.c:1020` `fx_status fx_col_free_split(double free_px, const int *grow, const int *mauto, size_t n,
        ...`

## src/form.c
Depends on: `include/form.h`
- `put_char` (function) `src/form.c:17` `static int put_char(char *out, size_t outsz, size_t *pos, char c)` -- No I/O, no global state.
- `enc_component` (function) `src/form.c:25` `static int enc_component(const char *s, char *out, size_t outsz, size_t *pos)` -- Encodes one component per the WHATWG application/x-www-form-urlencoded byte * serialiser.
- `fm_encode` (function) `src/form.c:43` `fm_status fm_encode(const fm_field *fields, size_t n,
                    char *out, size_t outsz...`
- `copy_fit` (function) `src/form.c:66` `static int copy_fit(char *dst, size_t dstsz, const char *src)` -- if (fields[i].name == NULL) continue; /* a nameless control is not submitted if (!first && put_char(out, outsz...
- `clean_action` (function) `src/form.c:75` `static int clean_action(const char *action, char *out, size_t outsz)` -- Removes TAB/LF/CR and trims leading/trailing ASCII spaces (WHATWG cleaning of a * URL-bearing attribute).
- `strip_query` (function) `src/form.c:93` `static void strip_query(char *url)` -- if (c == '\t' || c == '\n' || c == '\r') continue; if (o + 1 >= outsz) return -1; out[o++] = c; } out[o] = '\0'...
- `resolve_target` (function) `src/form.c:101` `static fm_block_reason resolve_target(const char *base, const char *act,
                        ...` -- Resolves the cleaned action into a validated absolute https URL R, or returns a * block reason.
- `fm_build` (function) `src/form.c:120` `fm_status fm_build(const char *base, const char *action, fm_method method,
                   con...`

## src/frame_broker.c
Depends on: `include/frame_broker.h`
- `lc` (function) `src/frame_broker.c:9` `static char lc(char c)`
- `host_char_ok` (function) `src/frame_broker.c:11` `static int host_char_ok(char c)`
- `fbk_origin_of` (function) `src/frame_broker.c:15` `int fbk_origin_of(const char *url, char *out, size_t cap)`
- `fbk_init` (function) `src/frame_broker.c:54` `int fbk_init(fbk_table *t, const char *top_url)`
- `live` (function) `src/frame_broker.c:63` `static int live(const fbk_table *t, int id)`
- `fbk_add` (function) `src/frame_broker.c:67` `int fbk_add(fbk_table *t, int parent, const char *url, int *out_id)`
- `fbk_set_url` (function) `src/frame_broker.c:87` `int fbk_set_url(fbk_table *t, int id, const char *url)`
- `fbk_remove` (function) `src/frame_broker.c:92` `void fbk_remove(fbk_table *t, int id)`
- `fbk_serial` (function) `src/frame_broker.c:104` `int fbk_serial(const fbk_table *t, int id)`
- `fbk_origin` (function) `src/frame_broker.c:108` `const char *fbk_origin(const fbk_table *t, int id)`
- `fbk_target_admits` (function) `src/frame_broker.c:112` `int fbk_target_admits(const char *target, const char *snd, const char *recv)`
- `fbk_route` (function) `src/frame_broker.c:122` `fbk_verdict fbk_route(const fbk_table *t, int from, fbk_rel rel, int child,
                     ...`

## src/frame_clock.c
Depends on: `include/frame_clock.h`
- `fc_set_active` (function) `src/frame_clock.c:16` `void fc_set_active(fc_clock *c, int active)`
- `fc_needs_tick` (function) `src/frame_clock.c:21` `int fc_needs_tick(const fc_clock *c)`
- `fc_interval_ms` (function) `src/frame_clock.c:26` `int fc_interval_ms(const fc_clock *c)`

## src/frame_host.c
Depends on: `include/frame_broker.h`, `include/frame_host.h`, `include/freebug.h`
- `thread` (function) `src/frame_host.c:19` `* thread (fh_set_async);`
- `frame_result` (function) `src/frame_host.c:94` `static void frame_result(fh_host *h, int id, tab_page *pg)`
- `settle_frame` (function) `src/frame_host.c:111` `static void settle_frame(fh_host *h, int id)` -- Claims a frame's in-flight async tick before another operation uses its worker: the worker pipe * is one channel and...
- `fh_new` (function) `src/frame_host.c:122` `fh_host *fh_new(const char *top_url, tab_fetch_fn fetch, void *fetch_ctx,
                fh_top_...`
- `fh_set_media_decoder` (function) `src/frame_host.c:135` `void fh_set_media_decoder(fh_host *h, tab_media_fn fn)`
- `slot_release_view` (function) `src/frame_host.c:139` `static void slot_release_view(fh_slot *sl)`
- `job_destroy` (function) `src/frame_host.c:153` `static void job_destroy(fh_job *j)`
- `job_run` (function) `src/frame_host.c:165` `static void job_run(fh_job *j)` -- } static void job_destroy(fh_job *j) { if (j == NULL) return; if (j->t != NULL) tab_close(j->t)...
- `job_main` (function) `src/frame_host.c:193` `static void *job_main(void *arg)`
- `job_abandon` (function) `src/frame_host.c:205` `static void job_abandon(fh_job *j)` -- } static void *job_main(void *arg) { fh_job *j = (fh_job *)arg; job_run(j); pthread_mutex_lock(&j->mu); j->done = 1...
- `reap` (function) `src/frame_host.c:217` `static void reap(fh_host *h)` -- /* Owner thread: forget a job; a running one finishes and frees itself. static void job_abandon(fh_job *j) { if (j...
- `fh_free` (function) `src/frame_host.c:236` `void fh_free(fh_host *h)`
- `fh_count` (function) `src/frame_host.c:251` `int fh_count(const fh_host *h)`
- `deliver_to` (function) `src/frame_host.c:258` `static void deliver_to(fh_host *h, int dest, const char *msg, size_t ml);`
- `integrate` (function) `src/frame_host.c:274` `static void integrate(fh_host *h, fh_job *j)` -- Installs a finished load into slot `id` and processes the ops of its load.
- `frame_names` (function) `src/frame_host.c:305` `static char *frame_names(const fh_host *h, int id)` -- if (h->slot[id].url == NULL || fbk_set_url(&h->tbl, id, h->slot[id].url) != 0) { fbk_remove(&h->tbl, id)...
- `names_changed` (function) `src/frame_host.c:332` `static void names_changed(fh_host *h)` -- if (best < 0) break; last = fbk_serial(&h->tbl, best); for (int top = 0; top < 2; ++top) { if (h->tbl.f[best].parent...
- `sync_names` (function) `src/frame_host.c:336` `static void sync_names(fh_host *h, int id)`
- `collect_jobs` (function) `src/frame_host.c:383` `static int collect_jobs(fh_host *h)` -- j->media = h->media; j->fetch_ctx = h->fetch_ctx; j->id = id; j->names = frame_names(h, id); if (h->async) {...
- `fh_set_async` (function) `src/frame_host.c:399` `void fh_set_async(fh_host *h, int on)`
- `find_child` (function) `src/frame_host.c:403` `static int find_child(const fh_host *h, int parent, int token)`
- `token_seen_by` (function) `src/frame_host.c:411` `static int token_seen_by(const fh_host *h, int dest, int from)` -- Token a receiving frame knows `from` by: from's own token when it is a direct child, otherwise * that of the...
- `uid_of` (function) `src/frame_host.c:417` `static uint32_t uid_of(const fh_host *h, int id)`
- `post_op` (function) `src/frame_host.c:438` `static void post_op(fh_host *h, int from, const tab_ws_op *op)`
- `apply_ops` (function) `src/frame_host.c:496` `static void apply_ops(fh_host *h, int from, const tab_ws_op *ops, size_t n)`
- `fh_apply_top` (function) `src/frame_host.c:527` `void fh_apply_top(fh_host *h, const tab_page *page)`
- `tick_frame` (function) `src/frame_host.c:535` `static int tick_frame(fh_host *h, int i, int elapsed_ms)` -- One frame's timers.
- `fh_set_geometry` (function) `src/frame_host.c:570` `int fh_set_geometry(fh_host *h, const char *url, const jg_table *g)`
- `fh_tick` (function) `src/frame_host.c:593` `int fh_tick(fh_host *h, int elapsed_ms)`
- `fh_generation` (function) `src/frame_host.c:613` `unsigned fh_generation(const fh_host *h)`
- `fh_console` (function) `src/frame_host.c:615` `const fb_buffer *fh_console(const fh_host *h)`
- `fh_frame_view` (function) `src/frame_host.c:617` `const pv_view *fh_frame_view(const fh_host *h, const char *url, tab **t_out)`
- `fh_set_window_hooks` (function) `src/frame_host.c:633` `void fh_set_window_hooks(fh_host *h, fh_uid_fn uid, fh_win_fn sink, void *ctx)`
- `slot_of_uid` (function) `src/frame_host.c:640` `static int slot_of_uid(const fh_host *h, uint32_t uid)`
- `fh_frame_uid` (function) `src/frame_host.c:647` `uint32_t fh_frame_uid(const fh_host *h, const char *url)`
- `fh_window_url` (function) `src/frame_host.c:655` `const char *fh_window_url(const fh_host *h, uint32_t uid)`
- `fh_window_click` (function) `src/frame_host.c:660` `int fh_window_click(fh_host *h, uint32_t uid, dom_node_id node)`
- `fh_window_click_at` (function) `src/frame_host.c:664` `int fh_window_click_at(fh_host *h, uint32_t uid, dom_node_id node, int client_x, int client_y)`
- `fh_window_mouse` (function) `src/frame_host.c:677` `int fh_window_mouse(fh_host *h, uint32_t uid, dom_node_id node, const char *types,
              ...`
- `fh_window_key` (function) `src/frame_host.c:691` `int fh_window_key(fh_host *h, uint32_t uid, const char *key, int key_code, const char *text)`
- `fh_set_port_hook` (function) `src/frame_host.c:705` `void fh_set_port_hook(fh_host *h, fh_port_fn fn, void *ctx, uint32_t top_uid)`
- `fh_window_event` (function) `src/frame_host.c:712` `int fh_window_event(fh_host *h, uint32_t uid, int kind, int id, const char *data, size_t len)`

## src/freebug.c
Depends on: `include/freebug.h`
- `whole` (function) `src/freebug.c:5` `* FB_MAX_TOTAL_BYTES is dropped whole (overflow flag raised, prior entries kept);`
- `fb_buffer_init` (function) `src/freebug.c:15` `void fb_buffer_init(fb_buffer *b)`
- `fb_buffer_push` (function) `src/freebug.c:19` `int fb_buffer_push(fb_buffer *b, int level, const char *text, size_t len)`
- `fb_buffer_push_loc` (function) `src/freebug.c:23` `int fb_buffer_push_loc(fb_buffer *b, int level, const char *text, size_t len,
                   ...`
- `fb_buffer_reset` (function) `src/freebug.c:78` `void fb_buffer_reset(fb_buffer *b)`
- `fb_buffer_free` (function) `src/freebug.c:91` `void fb_buffer_free(fb_buffer *b)`
- `fb_buffer_count` (function) `src/freebug.c:101` `size_t fb_buffer_count(const fb_buffer *b)`
- `fb_buffer_at` (function) `src/freebug.c:105` `const fb_entry *fb_buffer_at(const fb_buffer *b, size_t i)`
- `fb_level_name` (function) `src/freebug.c:110` `const char *fb_level_name(int level)`

## src/freedom.c
Depends on: `include/dom_debug.h`, `include/fb_panes.h`, `include/frame_host.h`, `include/freebug.h`, `include/gpu_proc.h`, `include/hls.h`, `include/host_conf.h`, `include/hostblock.h`, `include/html_parse.h`, `include/identity.h`, `include/js_policy.h`, `include/link_nav.h`, `include/media_decoder.h`, `include/net_realm.h`, `include/page_view.h`, `include/perf_trace.h`, `include/prefetch.h`, `include/render_doc.h`, `include/render_policy.h`, `include/request_policy.h`, `include/secure_fetch.h`, `include/tab.h`, `include/text_shape.h`, `include/tls_impersonate.h`, `include/ui.h`, `include/url.h`, `include/webcaps.h`, `include/webfont.h`, `include/webfont_load.h`, `include/wl_display.h`
- `print_usage` (function) `src/freedom.c:56` `static void print_usage(FILE *fp, const char *prog)`
- `is_https_url` (function) `src/freedom.c:85` `static int is_https_url(const char *s)`
- `is_http_url` (function) `src/freedom.c:89` `static int is_http_url(const char *s)`
- `is_overlay_http` (function) `src/freedom.c:94` `static int is_overlay_http(const char *s)` -- fprintf(fp, "  --dump-video-url: headless, print the first detected video source URL to stdout (no truncation)\n")...
- `now_us` (function) `src/freedom.c:150` `static uint64_t now_us(void)`
- `timings_ensure_init` (function) `src/freedom.c:156` `static void timings_ensure_init(void)`
- `timings_enabled` (function) `src/freedom.c:160` `static int timings_enabled(void)`
- `timings_dump` (function) `src/freedom.c:164` `static void timings_dump(void)`
- `hl_frame_top_msg` (function) `src/freedom.c:216` `static void hl_frame_top_msg(void *ctx, const char *data, size_t len)`
- `user_impersonate_enabled` (function) `src/freedom.c:237` `static int user_impersonate_enabled(void)`
- `read_file` (function) `src/freedom.c:244` `static char *read_file(const char *path, size_t *out_len)` -- User opt-in for TLS-impersonation blend: --impersonate or FREEDOM_IMPERSONATE=1.
- `headless_load_hosts` (function) `src/freedom.c:262` `static void headless_load_hosts(void)`
- `apply_identity` (function) `src/freedom.c:282` `static void apply_identity(sf_config *cfg)`
- `apply_as_gui` (function) `src/freedom.c:287` `static void apply_as_gui(const char *top_url, int flag_js, int flag_css, int flag_images)`
- `is_blank_text` (function) `src/freedom.c:325` `static int is_blank_text(const char *s)` -- .js_mode       = mode, .host_in_js    = host[0] != '\0' && g_js_hosts != NULL && hb_is_allowlisted(g_js_hosts...
- `print_doc` (function) `src/freedom.c:338` `static void print_doc(const rd_doc *doc)` -- Writes the render document as deterministic, flowing plain text for a terminal and for an AI agent (content as data...
- `print_console` (function) `src/freedom.c:431` `static void print_console(const fb_buffer *log)` -- Prints the captured Freebug console (the developer-visible JS transcript) to stdout, one entry per line, prefixed...
- `print_dom` (function) `src/freedom.c:448` `static void print_dom(const rd_doc *doc)` -- Prints the paint-ready render tree (dom_debug) to stdout.
- `print_dom_css` (function) `src/freedom.c:463` `static void print_dom_css(const rd_doc *doc)` -- Prints the CSS property inspector (dd_format_css) to stdout.
- `gets` (function) `src/freedom.c:483` `* gate a click gets (https-only, no downgrade, no foreign scheme), so relative * subresources work. Realm-routed...`
- `headless_fetch` (function) `src/freedom.c:487` `static int headless_fetch(void *ctx, const char *method, const char *url,
                       ...` -- tab_fetch_fn for the headless renderer: a policy-checked subresource fetch for page XHR/fetch and external <script...
- `foldback_cookies` (function) `src/freedom.c:577` `static void foldback_cookies(const char *url, const char *jar)` -- Folds a page's document.cookie jar ("a=1; b=2") back into the ephemeral network * jar, one pair at a time, so JS-set...
- `print_css_drops` (function) `src/freedom.c:601` `static void print_css_drops(const char *html, size_t len)` -- Prints the author-CSS drop report for `html`, sorted by occurrence count.
- `hl_font_stash_free` (function) `src/freedom.c:646` `static void hl_font_stash_free(hl_font_stash *s)`
- `hl_css_sink` (function) `src/freedom.c:659` `static void hl_css_sink(void *vctx, const char *url,
                        const char *body, si...` -- tab_css_sink_fn for headless: retains served 2xx CSS bodies (serial and pool paths alike) with an absolute https...
- `hl_font_fetch` (function) `src/freedom.c:696` `static int hl_font_fetch(void *vctx, const char *url,
                         int *out_status, c...` -- wf_fetch_fn around the headless policy gate (font bytes download like any * other subresource of this page). data...
- `render_page` (function) `src/freedom.c:724` `static int render_page(const char *html, size_t len, const char *top_url,
                       ...`
- `pool` (function) `src/freedom.c:792` `* the pool (unconsumed results freed, in-flight fetches joined). */ tab_set_fetcher(t, headless_fetch, (void...`
- `first` (function) `src/freedom.c:806` `* always cleared first (fetch_and_render may paint several pages per
     * process). A NULL top_...`
- `only` (function) `src/freedom.c:878` `* styling for the local render only (no network). --images enables image loading * AND rendering, including remote...`
- `sf_reason` (function) `src/freedom.c:1004` `static const char *sf_reason(sf_status ss)`
- `fetch_and_render_one` (function) `src/freedom.c:1026` `static int fetch_and_render_one(const char *url, char **out_nav)` -- Fetches one url with secure_fetch and renders the result.
- `BLOCKED` (function) `src/freedom.c:1054` `* is BLOCKED (fail closed), never leaked over the clearnet. */ nr_route route = nr_route_for(url, global_net);`
- `elsewhere` (function) `src/freedom.c:1094` `* page whose script immediately forwards elsewhere (e.g. a search engine's
 * JS-capability inter...`
- `parent` (function) `src/freedom.c:1120` `* gated by the parent (ln_resolve: a local target stays under the document's
 * directory, a remo...`
- `run_headless` (function) `src/freedom.c:1157` `static int run_headless(const char *target)`
- `video_fetch_with_fallback` (function) `src/freedom.c:1194` `static sf_status video_fetch_with_fallback(const char *url, sf_config *cfg,
                     ...` -- Fetches a URL with TLS fallbacks (PQ-hybrid -> classical KE -> allowlisted insecure), same chain as...
- `run_dump_video` (function) `src/freedom.c:1305` `static int run_dump_video(const char *url)` -- -dump-video handler: fetches a video URL and writes the stream to a file * or stdout.
- `main` (function) `src/freedom.c:1324` `int main(int argc, char **argv)`

## src/gl_wire.c
Depends on: `include/gl_wire.h`
- `any_of` (function) `src/gl_wire.c:105` `static int any_of(uint32_t v, const uint32_t *set, size_t n)`
- `in_set` (function) `src/gl_wire.c:112` `static int in_set(char k, uint32_t v)`
- `feedback` (function) `src/gl_wire.c:115` `* transform feedback (out of scope) */ case 'T': return ANY(v, 0x8892, 0x8893, 0x8F36, 0x8F37, 0x8A11);`
- `arg_ok` (function) `src/gl_wire.c:155` `static glw_status arg_ok(char k, uint32_t v)`
- `rd32` (function) `src/gl_wire.c:174` `static uint32_t rd32(const uint8_t *p)`
- `wr32` (function) `src/gl_wire.c:177` `static void wr32(uint8_t *p, uint32_t v)`
- `glw_image_bytes` (function) `src/gl_wire.c:181` `size_t glw_image_bytes(uint32_t w, uint32_t h, uint32_t format, uint32_t type)`
- `glw_uniform_comps` (function) `src/gl_wire.c:206` `uint32_t glw_uniform_comps(uint32_t kind)`
- `glw_is_query` (function) `src/gl_wire.c:211` `int glw_is_query(uint16_t op)`
- `has_nul` (function) `src/gl_wire.c:213` `static int has_nul(const uint8_t *b, uint32_t n)`
- `blob_ok` (function) `src/gl_wire.c:219` `static glw_status blob_ok(const glw_cmd *c)` -- uint32_t glw_uniform_comps(uint32_t kind) { static const uint8_t C[GLW_UKIND_COUNT] = { 1, 2, 3, 4, 1, 2, 3, 4, 4...
- `glw_next` (function) `src/gl_wire.c:245` `int glw_next(const uint8_t *buf, size_t len, size_t *pos, glw_cmd *out)`
- `glw_read_hdr` (function) `src/gl_wire.c:280` `glw_status glw_read_hdr(const uint8_t *buf, size_t len, glw_hdr *out)`
- `glw_write_hdr` (function) `src/gl_wire.c:291` `void glw_write_hdr(uint8_t out[GLW_HDR_BYTES], const glw_hdr *h)`
- `glw_check` (function) `src/gl_wire.c:295` `glw_status glw_check(const uint8_t *buf, size_t len, uint32_t *queries)`
- `grow` (function) `src/gl_wire.c:311` `static int grow(uint8_t **buf, size_t *cap, size_t need)`
- `glw_append` (function) `src/gl_wire.c:322` `glw_status glw_append(uint8_t **buf, size_t *len, size_t *cap, uint16_t op,
                     ...`
- `glw_reply_next` (function) `src/gl_wire.c:343` `int glw_reply_next(const uint8_t *buf, size_t len, size_t *pos, glw_reply *out)`
- `glw_reply_append` (function) `src/gl_wire.c:359` `glw_status glw_reply_append(uint8_t **buf, size_t *len, size_t *cap, uint32_t seq, int32_t value,...`

## src/gpu_exec.c
Depends on: `include/gl_wire.h`, `include/gpu_proc.h`
- `process` (function) `src/gpu_exec.c:3` `* the GPU process (or in-process in its test). Page ids are never GL names: each context maps * them through its own...`
- `has_ext` (function) `src/gpu_exec.c:49` `static int has_ext(const char *list, const char *name)`
- `gpu_exec_open` (function) `src/gpu_exec.c:57` `gpu_exec *gpu_exec_open(void)`
- `ctx_free` (function) `src/gpu_exec.c:76` `static void ctx_free(gpu_exec *x, gctx *c)`
- `gpu_exec_close` (function) `src/gpu_exec.c:88` `void gpu_exec_close(gpu_exec *x)`
- `canvas_storage` (function) `src/gpu_exec.c:96` `static int canvas_storage(gctx *c, uint32_t w, uint32_t h)` -- } eglMakeCurrent(x->dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT); if (c->live) eglDestroyContext(x->dpy...
- `ctx_get` (function) `src/gpu_exec.c:123` `static gctx *ctx_get(gpu_exec *x, const glw_hdr *h)`
- `raise_err` (function) `src/gpu_exec.c:154` `static void raise_err(gctx *c, GLenum e)`
- `obj` (function) `src/gpu_exec.c:157` `static GLuint obj(gctx *c, int k, uint32_t id)` -- return c; } if (!eglMakeCurrent(x->dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, c->egl)) return NULL; if (c->w != (h->w ?...
- `fbits` (function) `src/gpu_exec.c:163` `static float fbits(uint32_t v)`
- `reply` (function) `src/gpu_exec.c:165` `static int reply(uint8_t **r, size_t *n, size_t *cap, uint32_t seq, int32_t v, const void *b, uin...`
- `attribs_backed` (function) `src/gpu_exec.c:182` `static int attribs_backed(gctx *c)`
- `elements_backed` (function) `src/gpu_exec.c:193` `static int elements_backed(gctx *c)`
- `do_uniform` (function) `src/gpu_exec.c:200` `static void do_uniform(gctx *c, const glw_cmd *m)`
- `name_of` (function) `src/gpu_exec.c:233` `static void name_of(const glw_cmd *m, char out[GLW_MAX_NAME + 1])` -- case GLW_U4I: glUniform4iv(u->loc, n, i); break; case GLW_UM2: glUniformMatrix2fv(u->loc, n, tr, f); break; case...
- `read_rgba` (function) `src/gpu_exec.c:239` `static int read_rgba(gctx *c, GLint x0, GLint y0, uint32_t w, uint32_t h, int canvas, uint8_t **out)` -- case GLW_U3UI: glUniform3uiv(u->loc, n, ui); break; case GLW_U4UI: glUniform4uiv(u->loc, n, ui); break; default...
- `present` (function) `src/gpu_exec.c:252` `static int present(gctx *c, uint8_t **r, size_t *rn, size_t *rcap, uint32_t seq)`
- `fbo_target_bind` (function) `src/gpu_exec.c:275` `static GLenum fbo_target_bind(gctx *c, uint32_t target, uint32_t id)`
- `take_error` (function) `src/gpu_exec.c:286` `static GLenum take_error(gctx *c)` -- return rc; } static GLenum fbo_target_bind(gctx *c, uint32_t target, uint32_t id) { GLuint n = id ? obj(c, K_FBO...
- `gpu_exec_run` (function) `src/gpu_exec.c:293` `int gpu_exec_run(gpu_exec *x, const uint8_t *s, size_t len, uint8_t **r, size_t *rn, size_t *rcap)`


Next: [API_p12.md](API_p12.md)
