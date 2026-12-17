# API (page 12 of 20)
Previous: [API_p11.md](API_p11.md)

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

## src/dnr.c
Depends on: `include/dnr.h`, `include/json_lite.h`, `include/request_policy.h`
- `act_rank` (function) `src/dnr.c:17` `static int act_rank(int a)`
- `dnr_type_from_name` (function) `src/dnr.c:58` `int dnr_type_from_name(const char *name)`
- `method_bit` (function) `src/dnr.c:64` `static unsigned method_bit(const char *m)`
- `grow` (function) `src/dnr.c:75` `static int grow(void **p, size_t *cap, size_t need, size_t elem, size_t max)`
- `arena_put` (function) `src/dnr.c:88` `static size_t arena_put(dnr_engine *e, const char *s, size_t len, int lower)`
- `dnr_new` (function) `src/dnr.c:101` `dnr_engine *dnr_new(void)`
- `dnr_rule_count` (function) `src/dnr.c:103` `size_t dnr_rule_count(const dnr_engine *e)`
- `hindex_free` (function) `src/dnr.c:105` `static void hindex_free(hindex *x)`
- `dnr_free` (function) `src/dnr.c:107` `void dnr_free(dnr_engine *e)`
- `ascii_printable` (function) `src/dnr.c:121` `static int ascii_printable(const char *s, size_t n)`
- `str_cmp` (function) `src/dnr.c:126` `static int str_cmp(const void *a, const void *b)`
- `parse_domains` (function) `src/dnr.c:129` `static int parse_domains(dnr_engine *e, const jsl_doc *d, int obj, const char *key, dlist *out, i...` -- free(e->generic); free(e); } /* --- parsing --- static int ascii_printable(const char *s, size_t n) { for (size_t i...
- `parse_types` (function) `src/dnr.c:168` `static int parse_types(const jsl_doc *d, int obj, const char *key, uint32_t *mask, int *present)`
- `parse_methods` (function) `src/dnr.c:188` `static int parse_methods(const jsl_doc *d, int obj, const char *key, uint32_t *mask)`
- `int_field` (function) `src/dnr.c:207` `static int int_field(const jsl_doc *d, int obj, const char *key, int dflt, int *out)`
- `parse_rule` (function) `src/dnr.c:218` `static int parse_rule(dnr_engine *e, int ext, const jsl_doc *d, int obj, rule *r)` -- return 0; } static int int_field(const jsl_doc *d, int obj, const char *key, int dflt, int *out) { int node =...
- `dnr_add_rules` (function) `src/dnr.c:289` `long dnr_add_rules(dnr_engine *e, int ext, const char *json, size_t len)`
- `fnv` (function) `src/dnr.c:312` `static uint64_t fnv(const char *s, size_t n)`
- `is_tok` (function) `src/dnr.c:318` `static int is_tok(char c)`
- `hput` (function) `src/dnr.c:320` `static int hput(hindex *x, uint64_t h, uint32_t rule_i)`
- `hkey_cmp` (function) `src/dnr.c:328` `static int hkey_cmp(const void *a, const void *b)`
- `hlower` (function) `src/dnr.c:334` `static size_t hlower(const hindex *x, uint64_t h)`
- `best_token` (function) `src/dnr.c:344` `static int best_token(const rule *r, const char *body, size_t *ts, size_t *tl)` -- if (x->h != y->h) return x->h < y->h ? -1 : 1; return (x->rule > y->rule) - (x->rule < y->rule); } static size_t...
- `dnr_finish` (function) `src/dnr.c:360` `int dnr_finish(dnr_engine *e)`
- `is_sep` (function) `src/dnr.c:397` `static int is_sep(unsigned char c)`
- `fold` (function) `src/dnr.c:402` `static unsigned char fold(unsigned char c, int cs)`
- `glob_at` (function) `src/dnr.c:406` `static int glob_at(const char *body, size_t m, const char *u, size_t s0, size_t n, int lead, int ...` -- Wildcard match of body (`*`, `^`, literals) against u[s0..n): single-star backtracking, * O(n*m) at worst. lead: an...
- `host_range` (function) `src/dnr.c:425` `static int host_range(const char *u, size_t n, size_t *hs, size_t *he)` -- if (trail || s == n) return 1; } else { unsigned char c = (unsigned char)body[p]; if (c == '*') { sp = ++p; ss = s...
- `filter_match` (function) `src/dnr.c:445` `static int filter_match(const char *body, int left, int domain, int right, int cs, const char *u)`
- `dnr_url_filter_match` (function) `src/dnr.c:459` `int dnr_url_filter_match(const char *filter, int case_sensitive, const char *url)`
- `list_has` (function) `src/dnr.c:484` `static int list_has(const dnr_engine *e, const dlist *l, const char *host)`
- `rule_matches` (function) `src/dnr.c:501` `static int rule_matches(const dnr_engine *e, const rule *r, const ctx *c)`
- `consider` (function) `src/dnr.c:519` `static void consider(best *b, const rule *r)`
- `eval_rule` (function) `src/dnr.c:530` `static void eval_rule(const dnr_engine *e, uint32_t i, const ctx *c, best *per_ext, int only_allo...` -- Ties go to the earliest rule: the indexed and the brute-force passes visit rules in * different orders and must give...
- `lookup` (function) `src/dnr.c:536` `static void lookup(const dnr_engine *e, const hindex *x, uint64_t h, const ctx *c, best *pe, int ...`
- `host_suffixes` (function) `src/dnr.c:540` `static void host_suffixes(const dnr_engine *e, const hindex *x, const char *host, const ctx *c, b...`
- `collect` (function) `src/dnr.c:549` `static void collect(const dnr_engine *e, const ctx *c, best *pe, int oaa, int slow)`
- `host_of` (function) `src/dnr.c:573` `static int host_of(const char *url, char *out)`
- `ctx_init` (function) `src/dnr.c:581` `static int ctx_init(ctx *c, const char *url, const char *init, dnr_type type, const char *method)`
- `decide` (function) `src/dnr.c:597` `static dnr_result decide(const dnr_engine *e, const dnr_request *req, int slow)`
- `dnr_decide` (function) `src/dnr.c:639` `dnr_result dnr_decide(const dnr_engine *e, const dnr_request *req)`
- `dnr_decide_slow` (function) `src/dnr.c:641` `dnr_result dnr_decide_slow(const dnr_engine *e, const dnr_request *req)`
- `dnr_redirect_paths` (function) `src/dnr.c:643` `size_t dnr_redirect_paths(const dnr_engine *e, int ext, const char **out, size_t cap)`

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
- `node_next` (function) `src/dom.c:236` `static lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` -- size_t                count; size_t                cap;      /* capacity of nodes[] (grows when JS creates nodes)...
- `valid` (function) `src/dom.c:246` `static int valid(const dom_index *idx, dom_node_id n)`
- `index_element` (function) `src/dom.c:258` `static int index_element(dom_index *idx, lxb_dom_element_t *el, dom_node_id id)` -- A handle that is an ELEMENT: every element-only operation (tag, attributes, selectors, innerHTML, being a parent)...
- `dom_build` (function) `src/dom.c:295` `dom_status dom_build(const hp_document *doc, dom_index **out)`
- `dom_free` (function) `src/dom.c:337` `void dom_free(dom_index *idx)`
- `dom_mutation_count` (function) `src/dom.c:349` `uint64_t dom_mutation_count(const dom_index *idx)`
- `dom_note_repaint` (function) `src/dom.c:353` `void dom_note_repaint(dom_index *idx)`
- `dom_node_count` (function) `src/dom.c:357` `size_t dom_node_count(const dom_index *idx)`
- `node_in_document` (function) `src/dom.c:365` `static int node_in_document(const lxb_dom_node_t *node)` -- 1 when `node` is in the document tree (its topmost ancestor is the document node).
- `dom_get_element_by_id` (function) `src/dom.c:371` `dom_node_id dom_get_element_by_id(const dom_index *idx, const char *id)`
- `dom_is_connected` (function) `src/dom.c:377` `int dom_is_connected(const dom_index *idx, dom_node_id node)`
- `dom_get_connected_by_id` (function) `src/dom.c:381` `dom_node_id dom_get_connected_by_id(const dom_index *idx, const char *id)`
- `copy_ids` (function) `src/dom.c:404` `static size_t copy_ids(const sm_entry *e, dom_node_id *out, size_t cap)`
- `dom_live_by_tag` (function) `src/dom.c:411` `size_t dom_live_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap)`
- `dom_get_by_tag` (function) `src/dom.c:429` `size_t dom_get_by_tag(const dom_index *idx, const char *tag,
                      dom_node_id *o...`
- `dom_get_by_class` (function) `src/dom.c:438` `size_t dom_get_by_class(const dom_index *idx, const char *cls,
                        dom_node_i...`
- `id_of` (function) `src/dom.c:451` `static dom_node_id id_of(const dom_index *idx, const lxb_dom_node_t *node)` -- Max complex selectors in one comma-separated list.
- `parse_selector_list` (function) `src/dom.c:461` `static size_t parse_selector_list(const char *sel, css_sel *out, size_t cap)` -- Parses a selector list "a, b, c" into up to cap css_sel.
- `node_matches_any` (function) `src/dom.c:503` `static int node_matches_any(const lxb_dom_node_t *cn, const css_sel *sels, size_t nsel,
         ...` -- s.order = (int)n; s.rule = 0; out[n++] = s; } } start = i + 1; } break; default: break; } } return n; } /* Nonzero...
- `count` (function) `src/dom.c:512` `* count (may exceed cap), and returns DOM_NODE_NONE. */
static dom_node_id qs_walk(const dom_inde...`
- `dom_query_selector` (function) `src/dom.c:542` `dom_node_id dom_query_selector(const dom_index *idx, dom_node_id root,
                          ...`
- `dom_query_selector_all` (function) `src/dom.c:551` `size_t dom_query_selector_all(const dom_index *idx, dom_node_id root,
                           ...`
- `dom_matches` (function) `src/dom.c:562` `int dom_matches(const dom_index *idx, dom_node_id node, const char *selector)`
- `dom_closest` (function) `src/dom.c:571` `dom_node_id dom_closest(const dom_index *idx, dom_node_id node,
                        const cha...`
- `dom_document_position` (function) `src/dom.c:587` `size_t dom_document_position(const dom_index *idx, dom_node_id node)`
- `dom_precedes` (function) `src/dom.c:592` `int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b)`
- `dom_node_at` (function) `src/dom.c:597` `dom_node_id dom_node_at(const dom_index *idx, size_t position)`
- `dom_parent` (function) `src/dom.c:602` `dom_node_id dom_parent(const dom_index *idx, dom_node_id node)`
- `dom_first_child` (function) `src/dom.c:612` `dom_node_id dom_first_child(const dom_index *idx, dom_node_id node)`
- `dom_next_sibling` (function) `src/dom.c:620` `dom_node_id dom_next_sibling(const dom_index *idx, dom_node_id node)`
- `dom_tag_name` (function) `src/dom.c:628` `const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len)`
- `dom_get_attribute` (function) `src/dom.c:639` `const char *dom_get_attribute(const dom_index *idx, dom_node_id node,
                           ...`
- `dom_attribute_names` (function) `src/dom.c:661` `size_t dom_attribute_names(const dom_index *idx, dom_node_id node,
                           con...`
- `dom_text_content` (function) `src/dom.c:679` `const char *dom_text_content(dom_index *idx, dom_node_id node, size_t *len)`
- `dom_document_title` (function) `src/dom.c:705` `const char *dom_document_title(const dom_index *idx, size_t *len)`
- `dom_set_text_content` (function) `src/dom.c:718` `dom_status dom_set_text_content(dom_index *idx, dom_node_id node,
                               ...`
- `dom_set_document_title` (function) `src/dom.c:753` `dom_status dom_set_document_title(dom_index *idx, const char *text, size_t len)`
- `idx_push` (function) `src/dom.c:765` `static dom_status idx_push(dom_index *idx, lxb_dom_node_t *node, dom_node_id *out_id)` -- } dom_status dom_set_document_title(dom_index *idx, const char *text, size_t len) { if (idx != NULL)...
- `dom_create_element` (function) `src/dom.c:783` `dom_status dom_create_element(dom_index *idx, const char *tag, dom_node_id *out_id)`
- `dom_append_child` (function) `src/dom.c:803` `dom_status dom_append_child(dom_index *idx, dom_node_id parent, dom_node_id child)`
- `dom_remove_child` (function) `src/dom.c:818` `dom_status dom_remove_child(dom_index *idx, dom_node_id parent, dom_node_id child)`
- `dom_set_attribute` (function) `src/dom.c:827` `dom_status dom_set_attribute(dom_index *idx, dom_node_id node,
                             const...`
- `dom_remove_attribute` (function) `src/dom.c:857` `dom_status dom_remove_attribute(dom_index *idx, dom_node_id node, const char *name)`
- `index_subtree` (function) `src/dom.c:867` `static dom_status index_subtree(dom_index *idx, lxb_dom_node_t *sub)` -- } return DOM_OK; } dom_status dom_remove_attribute(dom_index *idx, dom_node_id node, const char *name) { if (idx !=...
- `dom_set_inner_html` (function) `src/dom.c:877` `dom_status dom_set_inner_html(dom_index *idx, dom_node_id node,
                              con...`
- `ih_append` (function) `src/dom.c:931` `static lxb_status_t ih_append(const lxb_char_t *data, size_t len, void *ctx)`
- `ih_free` (function) `src/dom.c:958` `static void ih_free(ih_acc *a)`
- `dom_get_inner_html` (function) `src/dom.c:985` `dom_status dom_get_inner_html(const dom_index *idx, dom_node_id node,
                           ...`
- `dom_insert_before` (function) `src/dom.c:1015` `dom_status dom_insert_before(dom_index *idx, dom_node_id parent, dom_node_id child,
             ...`
- `dom_clone_node` (function) `src/dom.c:1033` `dom_status dom_clone_node(dom_index *idx, dom_node_id node, int deep, dom_node_id *out_id)`
- `dom_move_children` (function) `src/dom.c:1047` `dom_status dom_move_children(dom_index *idx, dom_node_id src, dom_node_id parent,
               ...`
- `char_kind` (function) `src/dom.c:1081` `static int char_kind(const lxb_dom_node_t *n)`
- `handle_of` (function) `src/dom.c:1092` `static dom_node_id handle_of(dom_index *idx, lxb_dom_node_t *n)` -- /* --- text and comment nodes (spec/dom.md 9) --- static int char_kind(const lxb_dom_node_t *n) { switch (n->type) {...
- `dom_node_kind` (function) `src/dom.c:1100` `int dom_node_kind(const dom_index *idx, dom_node_id node)`
- `dom_child_node` (function) `src/dom.c:1104` `dom_node_id dom_child_node(dom_index *idx, dom_node_id node, int last)`
- `dom_sibling_node` (function) `src/dom.c:1111` `dom_node_id dom_sibling_node(dom_index *idx, dom_node_id node, int prev)`
- `dom_create_char_node` (function) `src/dom.c:1118` `dom_status dom_create_char_node(dom_index *idx, int kind, const char *text, size_t len,
         ...`
- `dom_handle_of_native` (function) `src/dom.c:1132` `dom_node_id dom_handle_of_native(dom_index *idx, const void *native)`
- `dom_native_node` (function) `src/dom.c:1138` `const void *dom_native_node(const dom_index *idx, dom_node_id node)`
- `dom_take_template_content` (function) `src/dom.c:1142` `dom_status dom_take_template_content(dom_index *idx, dom_node_id tmpl, dom_node_id holder)`
- `dom_set_custom_defined` (function) `src/dom.c:1160` `dom_status dom_set_custom_defined(dom_index *idx, dom_node_id node)`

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
- `FX_MAX_ITEMS` (function) `src/flex_layout.c:5` `* bounded by FX_MAX_ITEMS (no VLAs). The flex algorithm follows the CSS single-line * model (9.7): grow distributes...`
- `nn` (function) `src/flex_layout.c:20` `static double nn(double v)` -- model (9.7): grow distributes positive free space by grow factor and shrink distributes negative free space by...
- `fx_hypothetical` (function) `src/flex_layout.c:24` `double fx_hypothetical(double basis, double min, double max)`
- `resolve_flexible` (function) `src/flex_layout.c:32` `static void resolve_flexible(const fx_item *items, size_t n, double inner, fx_result *out)` -- Resolving flexible lengths, CSS Flexbox 9.7 steps 1-5: sizes go to out[i].size.
- `fx_flex_line` (function) `src/flex_layout.c:88` `fx_status fx_flex_line(const fx_item *items, size_t n, double avail, double gap,
                ...`
- `fx_grid_columns` (function) `src/flex_layout.c:137` `fx_status fx_grid_columns(double avail, size_t ncols, double gap,
                          doubl...`
- `fx_grid_column_count` (function) `src/flex_layout.c:142` `int fx_grid_column_count(int flow, int cols, int rows, size_t items)`
- `fx_autofill_count` (function) `src/flex_layout.c:150` `size_t fx_autofill_count(double avail, double gap, double minw)`
- `fx_grid_columns_weighted` (function) `src/flex_layout.c:160` `fx_status fx_grid_columns_weighted(double avail, size_t ncols, double gap,
                      ...`
- `fx_grid_columns_minmax` (function) `src/flex_layout.c:194` `fx_status fx_grid_columns_minmax(double avail, size_t ncols, double gap,
                        ...`
- `fx_grid_place_span` (function) `src/flex_layout.c:264` `fx_status fx_grid_place_span(size_t nitems, size_t ncols, const int *span,
                      ...`
- `fx_grid_area_hash` (function) `src/flex_layout.c:406` `unsigned fx_grid_area_hash(const char *name)`
- `area_token_is_null_cell` (function) `src/flex_layout.c:430` `static int area_token_is_null_cell(const char *tok, size_t len)` -- 0 is reserved for "no name" (the null cell token), so a name that hashes to * it is nudged; the alternative is a...
- `fx_grid_areas_parse` (function) `src/flex_layout.c:436` `fx_status fx_grid_areas_parse(const char *tmpl, fx_area_map *out)`
- `fx_grid_area_rect` (function) `src/flex_layout.c:511` `fx_status fx_grid_area_rect(const fx_area_map *m, unsigned name,
                            int ...`
- `float_pack_impl` (function) `src/flex_layout.c:553` `static fx_status float_pack_impl(const double *width, const int *side, size_t n,
                ...` -- Shared packer: wrap == 0 is the single-row v1 contract (overflow clamps in place); wrap != 0 starts a new row...
- `fx_float_insets` (function) `src/flex_layout.c:598` `fx_status fx_float_insets(const fx_float_rect *r, size_t n, double y, double h,
                 ...`
- `fx_float_pack` (function) `src/flex_layout.c:638` `fx_status fx_float_pack(const double *width, const int *side, size_t n,
                        d...`
- `fx_float_pack_wrap` (function) `src/flex_layout.c:643` `fx_status fx_float_pack_wrap(const double *width, const int *side, size_t n,
                    ...`
- `fx_float_pack_mq` (function) `src/flex_layout.c:660` `fx_status fx_float_pack_mq(const double *width, const int *side,
                           const...`
- `fx_grid_cell` (function) `src/flex_layout.c:692` `void fx_grid_cell(size_t index, size_t ncols, size_t *row, size_t *col)`
- `fx_auto_margins` (function) `src/flex_layout.c:704` `fx_status fx_auto_margins(fx_result *res, size_t n, const unsigned char *auto_l,
                ...` -- } void fx_grid_cell(size_t index, size_t ncols, size_t *row, size_t *col) { if (row == NULL || col == NULL) return...
- `fx_auto_min_size` (function) `src/flex_layout.c:727` `double fx_auto_min_size(double min_content, double basis, double author_min,
                    ...`
- `fx_multicol_used` (function) `src/flex_layout.c:744` `fx_status fx_multicol_used(double avail_w, int column_count, double column_width,
               ...`
- `fx_multicol_balance` (function) `src/flex_layout.c:781` `fx_status fx_multicol_balance(const double *heights, size_t n, int ncol,
                        ...`
- `fx_justify_name` (function) `src/flex_layout.c:812` `const char *fx_justify_name(fx_justify j)`
- `fx_column_place` (function) `src/flex_layout.c:824` `fx_status fx_column_place(const double *h, const double *grow, size_t n, double gap,
            ...`
- `fx_column_place_m` (function) `src/flex_layout.c:831` `fx_status fx_column_place_m(const double *h, const double *grow, const int *mauto,
              ...`
- `fx_cross_offset` (function) `src/flex_layout.c:892` `double fx_cross_offset(double avail, double w, int align, int mauto_l, int mauto_r)`
- `gl_ws` (function) `src/flex_layout.c:904` `static int gl_ws(char c)` -- } double fx_cross_offset(double avail, double w, int align, int mauto_l, int mauto_r) { double room = avail - w; if...
- `gl_lower` (function) `src/flex_layout.c:908` `static int gl_lower(char c)`
- `gl_kw` (function) `src/flex_layout.c:911` `static int gl_kw(const char *p, const char *end, const char *kw)` -- if (mauto_r) return 0.0; if (align == 1) return room / 2.0; if (align == 2) return room; return 0.0; } /* ASCII...
- `gl_int` (function) `src/flex_layout.c:921` `static int gl_int(const char *p, const char *end, long cap, long *out)` -- A CSS <integer> (optional sign, digits only) filling exactly [p, end).
- `gl_side_range` (function) `src/flex_layout.c:936` `static int gl_side_range(const char *p, const char *end, int *out)` -- int neg = 0; if (p < end && (*p == '+' || *p == '-')) { neg = (*p == '-'); ++p; } if (p >= end) return 0; long v =...
- `fx_grid_line_side` (function) `src/flex_layout.c:959` `int fx_grid_line_side(const char *s, int *out)`
- `fx_grid_line_parse` (function) `src/flex_layout.c:967` `int fx_grid_line_parse(const char *v, int *start, int *end)`
- `gl_is_span` (function) `src/flex_layout.c:984` `static int gl_is_span(int v)`
- `gl_is_line` (function) `src/flex_layout.c:985` `static int gl_is_line(int v)`
- `fx_grid_line_resolve` (function) `src/flex_layout.c:987` `void fx_grid_line_resolve(int start, int end, int ntracks, int *pos0, int *span)`
- `fx_col_free_split` (function) `src/flex_layout.c:1029` `fx_status fx_col_free_split(double free_px, const int *grow, const int *mauto, size_t n,
        ...`

## src/fmp4.c
Depends on: `include/fmp4.h`
- `be32` (function) `src/fmp4.c:19` `static uint32_t be32(const uint8_t *p)`
- `be64` (function) `src/fmp4.c:22` `static uint64_t be64(const uint8_t *p)`
- `flags24` (function) `src/fmp4.c:23` `static uint32_t flags24(const uint8_t *p)`
- `box_at` (function) `src/fmp4.c:29` `static int box_at(const uint8_t *p, size_t n, box *b)` -- The box at the front of p[0..n): 1 complete, 0 needs more bytes, -1 impossible.
- `is` (function) `src/fmp4.c:46` `static int is(const box *b, const char *t)`
- `to_us` (function) `src/fmp4.c:49` `static int to_us(int64_t v, uint32_t timescale, int64_t *out)` -- if (n < 16) return 0; size = be64(p + 8); hdr = 16; } if (size < hdr || size > F4_MAX_SEGMENT) return -1;   /* size...
- `mvhd` (function) `src/fmp4.c:59` `static void mvhd(walk *wk, const box *b)`
- `mehd` (function) `src/fmp4.c:69` `static void mehd(walk *wk, const box *b)`
- `tkhd` (function) `src/fmp4.c:77` `static void tkhd(f4_track *t, const box *b, uint32_t *w, uint32_t *h)`
- `mdhd` (function) `src/fmp4.c:85` `static void mdhd(f4_track *t, const box *b)`
- `elst` (function) `src/fmp4.c:92` `static void elst(f4_track *t, const box *b)` -- const uint8_t *p = b->body; if (b->body_len < 4) return; size_t id_at = p[0] == 1 ?
- `track_by_id` (function) `src/fmp4.c:102` `static f4_track *track_by_id(f4_init *in, uint32_t id)`
- `moov_walk` (function) `src/fmp4.c:108` `static void moov_walk(walk *wk, const uint8_t *p, size_t n, int depth, f4_track *t, uint32_t *w, ...` -- if (b->body_len < 8) return; size_t entry = p[0] == 1 ?
- `add_ok` (function) `src/fmp4.c:151` `static int add_ok(int64_t a, int64_t b, int64_t *out)`
- `trun` (function) `src/fmp4.c:157` `static int trun(span *s, const box *b, uint32_t dflt)`
- `traf` (function) `src/fmp4.c:194` `static int traf(const uint8_t *p, size_t n, f4_init *in, f4_seg *seg, int *any)`
- `media` (function) `src/fmp4.c:231` `static f4_kind media(const box *moof, f4_init *in, f4_seg *seg)`
- `f4_next` (function) `src/fmp4.c:244` `f4_kind f4_next(const uint8_t *d, size_t n, f4_init *init, f4_seg *seg)`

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
Depends on: `include/frame_broker.h`, `include/frame_host.h`, `include/freebug.h`, `include/req_meta.h`, `include/video_scan.h`, `include/webext_store.h`
- `thread` (function) `src/frame_host.c:22` `* thread (fh_set_async);`
- `frame_result` (function) `src/frame_host.c:107` `static void frame_result(fh_host *h, int id, tab_page *pg)`
- `settle_frame` (function) `src/frame_host.c:124` `static void settle_frame(fh_host *h, int id)` -- Claims a frame's in-flight async tick before another operation uses its worker: the worker pipe * is one channel and...
- `fh_new` (function) `src/frame_host.c:135` `fh_host *fh_new(const char *top_url, tab_fetch_fn fetch, void *fetch_ctx,
                fh_top_...`
- `fh_set_extensions` (function) `src/frame_host.c:148` `void fh_set_extensions(fh_host *h, const struct wxs_store *s)`
- `fh_set_media_decoder` (function) `src/frame_host.c:152` `void fh_set_media_decoder(fh_host *h, tab_media_fn fn)`
- `fh_set_media_engine` (function) `src/frame_host.c:156` `void fh_set_media_engine(fh_host *h, fh_engine_open open, fh_engine_close close)`
- `slot_close_engine` (function) `src/frame_host.c:163` `static void slot_close_engine(fh_host *h, fh_slot *sl)` -- if (h != NULL) h->wx = s; } void fh_set_media_decoder(fh_host *h, tab_media_fn fn) { if (h != NULL) h->media = fn; }...
- `slot_release_view` (function) `src/frame_host.c:168` `static void slot_release_view(fh_slot *sl)`
- `job_destroy` (function) `src/frame_host.c:182` `static void job_destroy(fh_job *j)`
- `job_run` (function) `src/frame_host.c:195` `static void job_run(fh_job *j)` -- static void job_destroy(fh_job *j) { if (j == NULL) return; if (j->engine != NULL) j->engine_close(j->engine); if...
- `job_main` (function) `src/frame_host.c:234` `static void *job_main(void *arg)`
- `job_abandon` (function) `src/frame_host.c:246` `static void job_abandon(fh_job *j)` -- } static void *job_main(void *arg) { fh_job *j = (fh_job *)arg; job_run(j); pthread_mutex_lock(&j->mu); j->done = 1...
- `reap` (function) `src/frame_host.c:258` `static void reap(fh_host *h)` -- /* Owner thread: forget a job; a running one finishes and frees itself. static void job_abandon(fh_job *j) { if (j...
- `fh_free` (function) `src/frame_host.c:278` `void fh_free(fh_host *h)`
- `fh_count` (function) `src/frame_host.c:294` `int fh_count(const fh_host *h)`
- `deliver_to` (function) `src/frame_host.c:301` `static void deliver_to(fh_host *h, int dest, const char *msg, size_t ml);`
- `integrate` (function) `src/frame_host.c:317` `static void integrate(fh_host *h, fh_job *j)` -- Installs a finished load into slot `id` and processes the ops of its load.
- `frame_names` (function) `src/frame_host.c:352` `static char *frame_names(const fh_host *h, int id)` -- if (h->slot[id].url == NULL || fbk_set_url(&h->tbl, id, h->slot[id].url) != 0) { fbk_remove(&h->tbl, id)...
- `names_changed` (function) `src/frame_host.c:379` `static void names_changed(fh_host *h)` -- if (best < 0) break; last = fbk_serial(&h->tbl, best); for (int top = 0; top < 2; ++top) { if (h->tbl.f[best].parent...
- `sync_names` (function) `src/frame_host.c:383` `static void sync_names(fh_host *h, int id)`
- `collect_jobs` (function) `src/frame_host.c:433` `static int collect_jobs(fh_host *h)` -- j->engine_close = h->engine_close; j->fetch_ctx = h->fetch_ctx; j->id = id; j->names = frame_names(h, id); if...
- `fh_set_async` (function) `src/frame_host.c:449` `void fh_set_async(fh_host *h, int on)`
- `find_child` (function) `src/frame_host.c:453` `static int find_child(const fh_host *h, int parent, int token)`
- `token_seen_by` (function) `src/frame_host.c:461` `static int token_seen_by(const fh_host *h, int dest, int from)` -- Token a receiving frame knows `from` by: from's own token when it is a direct child, otherwise * that of the...
- `uid_of` (function) `src/frame_host.c:467` `static uint32_t uid_of(const fh_host *h, int id)`
- `post_op` (function) `src/frame_host.c:488` `static void post_op(fh_host *h, int from, const tab_ws_op *op)`
- `apply_ops` (function) `src/frame_host.c:546` `static void apply_ops(fh_host *h, int from, const tab_ws_op *ops, size_t n)`
- `fh_apply_top` (function) `src/frame_host.c:577` `void fh_apply_top(fh_host *h, const tab_page *page)`
- `tick_frame` (function) `src/frame_host.c:585` `static int tick_frame(fh_host *h, int i, int elapsed_ms)` -- One frame's timers.
- `fh_set_geometry` (function) `src/frame_host.c:620` `int fh_set_geometry(fh_host *h, const char *url, const jg_table *g)`
- `fh_tick` (function) `src/frame_host.c:643` `int fh_tick(fh_host *h, int elapsed_ms)`
- `fh_generation` (function) `src/frame_host.c:663` `unsigned fh_generation(const fh_host *h)`
- `fh_console` (function) `src/frame_host.c:665` `const fb_buffer *fh_console(const fh_host *h)`
- `fh_frame_view` (function) `src/frame_host.c:667` `const pv_view *fh_frame_view(const fh_host *h, const char *url, tab **t_out)`
- `fh_engine_at` (function) `src/frame_host.c:681` `void *fh_engine_at(const fh_host *h, int i)`
- `fh_frame_engine` (function) `src/frame_host.c:685` `void *fh_frame_engine(const fh_host *h, const char *url)`
- `fh_frame_video` (function) `src/frame_host.c:693` `const char *fh_frame_video(const fh_host *h, const char *url)`
- `fh_set_window_hooks` (function) `src/frame_host.c:705` `void fh_set_window_hooks(fh_host *h, fh_uid_fn uid, fh_win_fn sink, void *ctx)`
- `slot_of_uid` (function) `src/frame_host.c:712` `static int slot_of_uid(const fh_host *h, uint32_t uid)`
- `fh_frame_uid` (function) `src/frame_host.c:719` `uint32_t fh_frame_uid(const fh_host *h, const char *url)`
- `fh_window_url` (function) `src/frame_host.c:727` `const char *fh_window_url(const fh_host *h, uint32_t uid)`
- `fh_window_click` (function) `src/frame_host.c:732` `int fh_window_click(fh_host *h, uint32_t uid, dom_node_id node)`
- `fh_window_click_at` (function) `src/frame_host.c:736` `int fh_window_click_at(fh_host *h, uint32_t uid, dom_node_id node, int client_x, int client_y)`
- `fh_window_mouse` (function) `src/frame_host.c:749` `int fh_window_mouse(fh_host *h, uint32_t uid, dom_node_id node, const char *types,
              ...`
- `fh_window_key` (function) `src/frame_host.c:763` `int fh_window_key(fh_host *h, uint32_t uid, const char *key, int key_code, const char *text)`
- `fh_set_port_hook` (function) `src/frame_host.c:778` `void fh_set_port_hook(fh_host *h, fh_port_fn fn, void *ctx, uint32_t top_uid)`
- `fh_window_event` (function) `src/frame_host.c:785` `int fh_window_event(fh_host *h, uint32_t uid, int kind, int id, const char *data, size_t len)`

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


Next: [API_p13.md](API_p13.md)
