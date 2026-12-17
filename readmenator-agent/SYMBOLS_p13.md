# Symbols (page 13 of 27)
Previous: [SYMBOLS_p12.md](SYMBOLS_p12.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `dnr_type_from_name` | function | `src/dnr.c:63` | `int dnr_type_from_name(const char *name)` |
| `dnr_url_filter_match` | function | `src/dnr.c:482` | `int dnr_url_filter_match(const char *filter, int case_sensitive, const char *url)` |
| `eval_rule` | function | `src/dnr.c:554` | `static void eval_rule(const dnr_engine *e, uint32_t i, const ctx *c, best *per_ext, int only_allo...` |
| `filter_match` | function | `src/dnr.c:468` | `static int filter_match(const char *body, int left, int domain, int right, int cs, const char *u)` |
| `fnv` | function | `src/dnr.c:335` | `static uint64_t fnv(const char *s, size_t n)` |
| `fold` | function | `src/dnr.c:425` | `static unsigned char fold(unsigned char c, int cs)` |
| `glob_at` | function | `src/dnr.c:429` | `static int glob_at(const char *body, size_t m, const char *u, size_t s0, size_t n, int lead, int ...` |
| `grow` | function | `src/dnr.c:80` | `static int grow(void **p, size_t *cap, size_t need, size_t elem, size_t max)` |
| `h` | type_alias | `src/dnr.c:37` | `typedef struct hkey { uint64_t h;` |
| `hindex` | struct | `src/dnr.c:40` | `` |
| `hindex_free` | function | `src/dnr.c:110` | `static void hindex_free(hindex *x)` |
| `hkey` | struct | `src/dnr.c:38` | `` |
| `hkey_cmp` | function | `src/dnr.c:351` | `static int hkey_cmp(const void *a, const void *b)` |
| `hlower` | function | `src/dnr.c:357` | `static size_t hlower(const hindex *x, uint64_t h)` |
| `host_of` | function | `src/dnr.c:597` | `static int host_of(const char *url, char *out)` |
| `host_range` | function | `src/dnr.c:448` | `static int host_range(const char *u, size_t n, size_t *hs, size_t *he)` |
| `host_suffixes` | function | `src/dnr.c:564` | `static void host_suffixes(const dnr_engine *e, const hindex *x, const char *host, const ctx *c, b...` |
| `hput` | function | `src/dnr.c:343` | `static int hput(hindex *x, uint64_t h, uint32_t rule_i)` |
| `int_field` | function | `src/dnr.c:214` | `static int int_field(const jsl_doc *d, int obj, const char *key, int dflt, int *out)` |
| `is_sep` | function | `src/dnr.c:420` | `static int is_sep(unsigned char c)` |
| `is_tok` | function | `src/dnr.c:341` | `static int is_tok(char c)` |
| `list_has` | function | `src/dnr.c:507` | `static int list_has(const dnr_engine *e, const dlist *l, const char *host)` |
| `lookup` | function | `src/dnr.c:560` | `static void lookup(const dnr_engine *e, const hindex *x, uint64_t h, const ctx *c, best *pe, int ...` |
| `method_bit` | function | `src/dnr.c:69` | `static unsigned method_bit(const char *m)` |
| `n` | type_alias | `src/dnr.c:24` | `typedef struct dlist { size_t off, n;` |
| `parse_domains` | function | `src/dnr.c:136` | `static int parse_domains(dnr_engine *e, const jsl_doc *d, int obj, const char *key, dlist *out, i...` |
| `parse_methods` | function | `src/dnr.c:195` | `static int parse_methods(const jsl_doc *d, int obj, const char *key, uint32_t *mask)` |
| `parse_rule` | function | `src/dnr.c:225` | `static int parse_rule(dnr_engine *e, int ext, const jsl_doc *d, int obj, rule *r)` |
| `parse_types` | function | `src/dnr.c:175` | `static int parse_types(const jsl_doc *d, int obj, const char *key, uint32_t *mask, int *present)` |
| `priority` | type_alias | `src/dnr.c:26` | `typedef struct rule { int id, ext, priority;` |
| `rank` | type_alias | `src/dnr.c:540` | `typedef struct best { int set, prio, rank;` |
| `rule` | struct | `src/dnr.c:27` | `` |
| `rule_matches` | function | `src/dnr.c:524` | `static int rule_matches(const dnr_engine *e, const rule *r, const ctx *c)` |
| `str_cmp` | function | `src/dnr.c:133` | `static int str_cmp(const void *a, const void *b)` |
| `DRX_LITS` | macro | `src/dnr_regex.c:19` | `#define DRX_LITS` |
| `DRX_STACK_PROG` | macro | `src/dnr_regex.c:493` | `#define DRX_STACK_PROG` |
| `REP_INF` | macro | `src/dnr_regex.c:18` | `#define REP_INF` |
| `add` | function | `src/dnr_regex.c:458` | `static int add(vm *v, int *l, size_t *ln, int pc, size_t pos, uint32_t g)` |
| `arg` | type_alias | `src/dnr_regex.c:26` | `typedef struct instr { uint8_t op, arg;` |
| `assert_holds` | function | `src/dnr_regex.c:437` | `static int assert_holds(int k, const unsigned char *t, size_t len, size_t pos)` |
| `bits` | type_alias | `src/dnr_regex.c:28` | `typedef struct cls { uint8_t bits[32];` |
| `bt` | struct | `src/dnr_regex.c:537` | `` |
| `bt_cont` | function | `src/dnr_regex.c:574` | `static int bt_cont(bt *b, size_t pos, const kont *k)` |
| `bt_node` | function | `src/dnr_regex.c:541` | `static int bt_node(bt *b, int ni, size_t pos, const kont *k)` |
| `bt_rep` | function | `src/dnr_regex.c:565` | `static int bt_rep(bt *b, const node *x, int ni, int count, size_t pos, const kont *next)` |
| `byte_escape` | function | `src/dnr_regex.c:97` | `static int byte_escape(parser *ps)` |
| `cls` | struct | `src/dnr_regex.c:29` | `` |
| `count` | type_alias | `src/dnr_regex.c:535` | `typedef struct kont { int node, count;` |
| `drx` | struct | `src/dnr_regex.c:31` | `` |
| `drx_compile` | function | `src/dnr_regex.c:408` | `drx_status drx_compile(const char *pat, size_t len, int case_sensitive, drx **out)` |
| `drx_free` | function | `src/dnr_regex.c:400` | `void drx_free(drx *r)` |
| `drx_search` | function | `src/dnr_regex.c:495` | `int drx_search(const drx *r, const char *text, size_t len)` |
| `drx_search_slow` | function | `src/dnr_regex.c:584` | `int drx_search_slow(const drx *r, const char *text, size_t len)` |
| `emit` | function | `src/dnr_regex.c:344` | `static int emit(drx *r, uint8_t op, uint8_t arg, int x, int y)` |
| `find_literal` | function | `src/dnr_regex.c:322` | `static void find_literal(drx *r)` |
| `fold_class` | function | `src/dnr_regex.c:121` | `static void fold_class(cls *c)` |
| `gen` | function | `src/dnr_regex.c:350` | `static int gen(drx *r, int ni)` |
| `greedy` | type_alias | `src/dnr_regex.c:20` | `typedef struct node { uint8_t type, c, greedy;` |
| `has_bit` | function | `src/dnr_regex.c:74` | `static int has_bit(const cls *c, int b)` |
| `has_literal` | function | `src/dnr_regex.c:487` | `static int has_literal(const drx *r, const unsigned char *t, size_t len)` |
| `has_run` | function | `src/dnr_regex.c:478` | `static int has_run(const drx *r, const char *lit, size_t ln, const unsigned char *t, size_t len)` |
| `hexv` | function | `src/dnr_regex.c:90` | `static int hexv(char c)` |
| `instr` | struct | `src/dnr_regex.c:27` | `` |
| `is_word` | function | `src/dnr_regex.c:52` | `static int is_word(int c)` |
| `kont` | struct | `src/dnr_regex.c:536` | `` |
| `leaf_assert` | function | `src/dnr_regex.c:180` | `static int leaf_assert(parser *ps, int k)` |
| `leaf_byte` | function | `src/dnr_regex.c:174` | `static int leaf_byte(parser *ps, int b)` |
| `leaf_class` | function | `src/dnr_regex.c:164` | `static int leaf_class(parser *ps, char e)` |
| `lower` | function | `src/dnr_regex.c:51` | `static int lower(int c)` |
| `new_class` | function | `src/dnr_regex.c:66` | `static int new_class(parser *ps)` |
| `new_node` | function | `src/dnr_regex.c:56` | `static int new_node(parser *ps, uint8_t type)` |
| `node` | struct | `src/dnr_regex.c:21` | `` |
| `pair` | function | `src/dnr_regex.c:186` | `static int pair(parser *ps, uint8_t type, int a, int b)` |
| `parse_alt` | function | `src/dnr_regex.c:303` | `static int parse_alt(parser *ps, unsigned depth)` |
| `parse_atom` | function | `src/dnr_regex.c:194` | `static int parse_atom(parser *ps, unsigned depth)` |
| `parse_cat` | function | `src/dnr_regex.c:292` | `static int parse_cat(parser *ps, unsigned depth)` |
| `parse_class` | function | `src/dnr_regex.c:126` | `static int parse_class(parser *ps)` |
| `parse_count` | function | `src/dnr_regex.c:239` | `static int parse_count(parser *ps, unsigned *mn, unsigned *mx)` |
| `parse_rep` | function | `src/dnr_regex.c:261` | `static int parse_rep(parser *ps, unsigned depth)` |
| `parser` | struct | `src/dnr_regex.c:44` | `` |
| `perl_class` | function | `src/dnr_regex.c:77` | `static int perl_class(cls *c, char e)` |
| `set_bit` | function | `src/dnr_regex.c:73` | `static void set_bit(cls *c, int b)` |
| `top_items` | function | `src/dnr_regex.c:316` | `static void top_items(const drx *r, int ni, int *out, size_t *n, size_t cap)` |
| `vm` | struct | `src/dnr_regex.c:448` | `` |
| `DT_MAX_CP` | macro | `src/doc_title.c:9` | `#define DT_MAX_CP` |
| `DT_REF_DIGITS` | macro | `src/doc_title.c:10` | `#define DT_REF_DIGITS` |
| `DT_REPLACEMENT` | macro | `src/doc_title.c:8` | `#define DT_REPLACEMENT` |
| `at_end_tag` | function | `src/doc_title.c:116` | `static int at_end_tag(const unsigned char *s, size_t i, size_t n, const char *name)` |
| `char_ref` | function | `src/doc_title.c:83` | `static size_t char_ref(const unsigned char *s, size_t n, uint32_t *cp)` |
| `dt_scan` | function | `src/doc_title.c:131` | `int dt_scan(const char *html, size_t len, char *out, size_t cap)` |
| `dt_writer` | struct | `src/doc_title.c:12` | `` |
| `find_end_tag` | function | `src/doc_title.c:125` | `static size_t find_end_tag(const unsigned char *s, size_t i, size_t n, const char *name)` |
| `is_ascii_space` | function | `src/doc_title.c:19` | `static int is_ascii_space(unsigned c)` |
| `is_bidi_control` | function | `src/doc_title.c:23` | `static int is_bidi_control(uint32_t cp)` |
| `lower` | function | `src/doc_title.c:28` | `static unsigned lower(unsigned c)` |
| `utf8_next` | function | `src/doc_title.c:62` | `static size_t utf8_next(const unsigned char *s, size_t n, uint32_t *cp)` |
| `DOM_QS_MAX_SELECTORS` | macro | `src/dom.c:448` | `#define DOM_QS_MAX_SELECTORS` |
| `IH_BLOCK_SIZE` | macro | `src/dom.c:916` | `#define IH_BLOCK_SIZE` |
| `_POSIX_C_SOURCE` | macro | `src/dom.c:11` | `#define _POSIX_C_SOURCE` |
| `char_kind` | function | `src/dom.c:1081` | `static int char_kind(const lxb_dom_node_t *n)` |
| `copy_ids` | function | `src/dom.c:404` | `static size_t copy_ids(const sm_entry *e, dom_node_id *out, size_t cap)` |
| `count` | function | `src/dom.c:512` | `* count (may exceed cap), and returns DOM_NODE_NONE. */ static dom_node_id qs_walk(const dom_inde...` |
| `dom_append_child` | function | `src/dom.c:803` | `dom_status dom_append_child(dom_index *idx, dom_node_id parent, dom_node_id child)` |
| `dom_attribute_names` | function | `src/dom.c:661` | `size_t dom_attribute_names(const dom_index *idx, dom_node_id node,                            con...` |
| `dom_build` | function | `src/dom.c:295` | `dom_status dom_build(const hp_document *doc, dom_index **out)` |
| `dom_child_node` | function | `src/dom.c:1104` | `dom_node_id dom_child_node(dom_index *idx, dom_node_id node, int last)` |
| `dom_clone_node` | function | `src/dom.c:1033` | `dom_status dom_clone_node(dom_index *idx, dom_node_id node, int deep, dom_node_id *out_id)` |
| `dom_closest` | function | `src/dom.c:571` | `dom_node_id dom_closest(const dom_index *idx, dom_node_id node,                         const cha...` |
| `dom_create_char_node` | function | `src/dom.c:1118` | `dom_status dom_create_char_node(dom_index *idx, int kind, const char *text, size_t len,          ...` |
| `dom_create_element` | function | `src/dom.c:783` | `dom_status dom_create_element(dom_index *idx, const char *tag, dom_node_id *out_id)` |
| `dom_document_position` | function | `src/dom.c:587` | `size_t dom_document_position(const dom_index *idx, dom_node_id node)` |
| `dom_document_title` | function | `src/dom.c:705` | `const char *dom_document_title(const dom_index *idx, size_t *len)` |
| `dom_first_child` | function | `src/dom.c:612` | `dom_node_id dom_first_child(const dom_index *idx, dom_node_id node)` |
| `dom_free` | function | `src/dom.c:337` | `void dom_free(dom_index *idx)` |
| `dom_get_attribute` | function | `src/dom.c:639` | `const char *dom_get_attribute(const dom_index *idx, dom_node_id node,                            ...` |
| `dom_get_by_class` | function | `src/dom.c:438` | `size_t dom_get_by_class(const dom_index *idx, const char *cls,                         dom_node_i...` |
| `dom_get_by_tag` | function | `src/dom.c:429` | `size_t dom_get_by_tag(const dom_index *idx, const char *tag,                       dom_node_id *o...` |
| `dom_get_connected_by_id` | function | `src/dom.c:381` | `dom_node_id dom_get_connected_by_id(const dom_index *idx, const char *id)` |
| `dom_get_element_by_id` | function | `src/dom.c:371` | `dom_node_id dom_get_element_by_id(const dom_index *idx, const char *id)` |
| `dom_get_inner_html` | function | `src/dom.c:985` | `dom_status dom_get_inner_html(const dom_index *idx, dom_node_id node,                            ...` |
| `dom_handle_of_native` | function | `src/dom.c:1132` | `dom_node_id dom_handle_of_native(dom_index *idx, const void *native)` |
| `dom_index` | struct | `src/dom.c:220` | `` |
| `dom_insert_before` | function | `src/dom.c:1015` | `dom_status dom_insert_before(dom_index *idx, dom_node_id parent, dom_node_id child,              ...` |
| `dom_is_connected` | function | `src/dom.c:377` | `int dom_is_connected(const dom_index *idx, dom_node_id node)` |
| `dom_live_by_tag` | function | `src/dom.c:411` | `size_t dom_live_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap)` |
| `dom_matches` | function | `src/dom.c:562` | `int dom_matches(const dom_index *idx, dom_node_id node, const char *selector)` |
| `dom_move_children` | function | `src/dom.c:1047` | `dom_status dom_move_children(dom_index *idx, dom_node_id src, dom_node_id parent,                ...` |
| `dom_mutation_count` | function | `src/dom.c:349` | `uint64_t dom_mutation_count(const dom_index *idx)` |
| `dom_native_node` | function | `src/dom.c:1138` | `const void *dom_native_node(const dom_index *idx, dom_node_id node)` |
| `dom_next_sibling` | function | `src/dom.c:620` | `dom_node_id dom_next_sibling(const dom_index *idx, dom_node_id node)` |
| `dom_node_at` | function | `src/dom.c:597` | `dom_node_id dom_node_at(const dom_index *idx, size_t position)` |
| `dom_node_count` | function | `src/dom.c:357` | `size_t dom_node_count(const dom_index *idx)` |
| `dom_node_kind` | function | `src/dom.c:1100` | `int dom_node_kind(const dom_index *idx, dom_node_id node)` |
| `dom_note_repaint` | function | `src/dom.c:353` | `void dom_note_repaint(dom_index *idx)` |
| `dom_parent` | function | `src/dom.c:602` | `dom_node_id dom_parent(const dom_index *idx, dom_node_id node)` |
| `dom_precedes` | function | `src/dom.c:592` | `int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b)` |
| `dom_query_selector` | function | `src/dom.c:542` | `dom_node_id dom_query_selector(const dom_index *idx, dom_node_id root,                           ...` |
| `dom_query_selector_all` | function | `src/dom.c:551` | `size_t dom_query_selector_all(const dom_index *idx, dom_node_id root,                            ...` |
| `dom_remove_attribute` | function | `src/dom.c:857` | `dom_status dom_remove_attribute(dom_index *idx, dom_node_id node, const char *name)` |
| `dom_remove_child` | function | `src/dom.c:818` | `dom_status dom_remove_child(dom_index *idx, dom_node_id parent, dom_node_id child)` |
| `dom_set_attribute` | function | `src/dom.c:827` | `dom_status dom_set_attribute(dom_index *idx, dom_node_id node,                              const...` |
| `dom_set_custom_defined` | function | `src/dom.c:1160` | `dom_status dom_set_custom_defined(dom_index *idx, dom_node_id node)` |
| `dom_set_document_title` | function | `src/dom.c:753` | `dom_status dom_set_document_title(dom_index *idx, const char *text, size_t len)` |
| `dom_set_inner_html` | function | `src/dom.c:877` | `dom_status dom_set_inner_html(dom_index *idx, dom_node_id node,                               con...` |
| `dom_set_text_content` | function | `src/dom.c:718` | `dom_status dom_set_text_content(dom_index *idx, dom_node_id node,                                ...` |
| `dom_sibling_node` | function | `src/dom.c:1111` | `dom_node_id dom_sibling_node(dom_index *idx, dom_node_id node, int prev)` |
| `dom_tag_name` | function | `src/dom.c:628` | `const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len)` |
| `dom_take_template_content` | function | `src/dom.c:1142` | `dom_status dom_take_template_content(dom_index *idx, dom_node_id tmpl, dom_node_id holder)` |
| `dom_text_content` | function | `src/dom.c:679` | `const char *dom_text_content(dom_index *idx, dom_node_id node, size_t *len)` |
| `handle_of` | function | `src/dom.c:1092` | `static dom_node_id handle_of(dom_index *idx, lxb_dom_node_t *n)` |
| `id_of` | function | `src/dom.c:451` | `static dom_node_id id_of(const dom_index *idx, const lxb_dom_node_t *node)` |
| `idx_push` | function | `src/dom.c:765` | `static dom_status idx_push(dom_index *idx, lxb_dom_node_t *node, dom_node_id *out_id)` |
| `ih_acc` | struct | `src/dom.c:923` | `` |
| `ih_append` | function | `src/dom.c:931` | `static lxb_status_t ih_append(const lxb_char_t *data, size_t len, void *ctx)` |
| `ih_block` | struct | `src/dom.c:918` | `` |
| `ih_free` | function | `src/dom.c:958` | `static void ih_free(ih_acc *a)` |
| `index_element` | function | `src/dom.c:258` | `static int index_element(dom_index *idx, lxb_dom_element_t *el, dom_node_id id)` |
| `index_subtree` | function | `src/dom.c:867` | `static dom_status index_subtree(dom_index *idx, lxb_dom_node_t *sub)` |
| `node_in_document` | function | `src/dom.c:365` | `static int node_in_document(const lxb_dom_node_t *node)` |
| `node_matches_any` | function | `src/dom.c:503` | `static int node_matches_any(const lxb_dom_node_t *cn, const css_sel *sels, size_t nsel,          ...` |
| `node_next` | function | `src/dom.c:236` | `static lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` |
| `parse_selector_list` | function | `src/dom.c:461` | `static size_t parse_selector_list(const char *sel, css_sel *out, size_t cap)` |
| `pm_entry` | struct | `src/dom.c:154` | `` |
| `pm_free` | function | `src/dom.c:211` | `static void pm_free(ptrmap *m)` |
| `pm_get` | function | `src/dom.c:200` | `static int pm_get(const ptrmap *m, const void *key, dom_node_id *out)` |
| `pm_grow` | function | `src/dom.c:166` | `static int pm_grow(ptrmap *m)` |
| `pm_put` | function | `src/dom.c:183` | `static int pm_put(ptrmap *m, const void *key, dom_node_id id)` |
| `ptr_hash` | function | `src/dom.c:45` | `static size_t ptr_hash(const void *p)` |
| `ptrmap` | struct | `src/dom.c:160` | `` |
| `sm_entry` | struct | `src/dom.c:55` | `` |
| `sm_entry_append` | function | `src/dom.c:70` | `static int sm_entry_append(sm_entry *e, dom_node_id id)` |
| `sm_find` | function | `src/dom.c:127` | `static const sm_entry *sm_find(const strmap *m, const char *key, size_t klen)` |
| `sm_free` | function | `src/dom.c:139` | `static void sm_free(strmap *m)` |
| `sm_grow` | function | `src/dom.c:82` | `static int sm_grow(strmap *m)` |
| `sm_put` | function | `src/dom.c:99` | `static int sm_put(strmap *m, const char *key, size_t klen, dom_node_id id)` |
| `strmap` | struct | `src/dom.c:64` | `` |
| `to_lower_buf` | function | `src/dom.c:33` | `static int to_lower_buf(const char *s, size_t n, char *out, size_t outcap)` |
| `valid` | function | `src/dom.c:246` | `static int valid(const dom_index *idx, dom_node_id n)` |
| `dd_align_name` | function | `src/dom_debug.c:108` | `static const char *dd_align_name(int a)` |
| `dd_block_line` | function | `src/dom_debug.c:323` | `static void dd_block_line(dd_cursor *c, size_t i, const rd_block *b)` |
| `dd_border_style_name` | function | `src/dom_debug.c:228` | `static const char *dd_border_style_name(int s)` |
| `dd_box_line` | function | `src/dom_debug.c:261` | `static void dd_box_line(dd_cursor *c, size_t id, const pv_box_def *b)` |
| `dd_color` | function | `src/dom_debug.c:83` | `static void dd_color(dd_cursor *c, int rgb)` |
| `dd_cursor` | struct | `src/dom_debug.c:24` | `` |
| `dd_cursor_name` | function | `src/dom_debug.c:166` | `static const char *dd_cursor_name(int c)` |
| `dd_display_name` | function | `src/dom_debug.c:88` | `static const char *dd_display_name(int d)` |
| `dd_emit` | function | `src/dom_debug.c:36` | `static void dd_emit(dd_cursor *c, const char *s, size_t len)` |
| `dd_format` | function | `src/dom_debug.c:400` | `size_t dd_format(const rd_doc *doc, char *out, size_t cap)` |
| `dd_format_css` | function | `src/dom_debug.c:432` | `size_t dd_format_css(const rd_doc *doc, char *out, size_t cap)` |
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
| `ci_find` | function | `src/download.c:19` | `static const char *ci_find(const char *hay, const char *needle)` |
| `copy_span` | function | `src/download.c:85` | `static void copy_span(const char *src, const char *end, char *buf, size_t bufsz)` |
| `dl_build_path` | function | `src/download.c:195` | `dl_status dl_build_path(const char *dir, const char *name, char *out, size_t outsz)` |
| `dl_check_size` | function | `src/download.c:213` | `dl_status dl_check_size(size_t len)` |
| `dl_ext_for_type` | function | `src/download.c:58` | `const char *dl_ext_for_type(const char *content_type)` |
| `dl_pick_name` | function | `src/download.c:153` | `dl_status dl_pick_name(const char *url, const char *content_disposition,                        c...` |
| `dl_should_download` | function | `src/download.c:47` | `int dl_should_download(const char *content_type, const char *content_disposition)` |
| `extract_disposition_name` | function | `src/download.c:96` | `static int extract_disposition_name(const char *cd, char *buf, size_t bufsz)` |
| `extract_url_name` | function | `src/download.c:134` | `static int extract_url_name(const char *url, char *buf, size_t bufsz)` |
| `has_extension` | function | `src/download.c:148` | `static int has_extension(const char *name)` |
| `lc` | function | `src/download.c:13` | `static int lc(int c)` |
| `media_type` | function | `src/download.c:33` | `static void media_type(const char *content_type, char *buf, size_t bufsz)` |
| `ek_equal` | function | `src/exact_key.c:36` | `int ek_equal(const ek_key *a, const ek_key *b)` |
| `ek_free` | function | `src/exact_key.c:48` | `void ek_free(ek_key *k)` |
| `ek_init` | function | `src/exact_key.c:6` | `void ek_init(ek_key *k)` |
| `ek_put` | function | `src/exact_key.c:19` | `void ek_put(ek_key *k, const void *p, size_t len)` |
| `ek_reset` | function | `src/exact_key.c:13` | `void ek_reset(ek_key *k)` |
| `ek_swap` | function | `src/exact_key.c:41` | `void ek_swap(ek_key *a, ek_key *b)` |
| `XA_IMG_MAGIC` | macro | `src/ext_api.c:1159` | `#define XA_IMG_MAGIC` |
| `answer` | function | `src/ext_api.c:233` | `static int answer(xa_result *o, const char *json)` |
| `answer_b` | function | `src/ext_api.c:241` | `static int answer_b(xa_result *o, xb *b)` |
| `area_drop` | function | `src/ext_api.c:360` | `static void area_drop(xa_area *a, long i)` |
| `area_find` | function | `src/ext_api.c:249` | `static long area_find(const xa_area *a, const char *k, size_t kl)` |
| `area_free` | function | `src/ext_api.c:130` | `static void area_free(xa_area *a)` |
| `covers` | function | `src/ext_api.c:435` | `static int covers(const xa_sl *origins, const char *want)` |
| `cs_find` | function | `src/ext_api.c:617` | `static long cs_find(const xa_ext *x, const char *id)` |
| `cs_free` | function | `src/ext_api.c:136` | `static void cs_free(xa_cs *c)` |
| `cs_register` | function | `src/ext_api.c:673` | `static int cs_register(xa_ext *x, const jsl_doc *d, int list, int update, xa_result *o)` |
| `cs_take` | function | `src/ext_api.c:623` | `static int cs_take(const jsl_doc *d, int c, xa_cs *cs, const char **why)` |
| `dnr` | function | `src/ext_api.c:560` | `static int dnr(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)` |
| `dupn` | function | `src/ext_api.c:82` | `static char *dupn(const char *s, size_t n)` |
| `ext_clear` | function | `src/ext_api.c:152` | `static void ext_clear(xa_ext *x)` |
| `fail` | function | `src/ext_api.c:224` | `static int fail(xa_result *o, const char *msg)` |
| `get_u32` | function | `src/ext_api.c:1166` | `static uint32_t get_u32(const uint8_t *p)` |
| `id` | type_alias | `src/ext_api.c:61` | `typedef struct xa_rule { long id;` |
| `id` | type_alias | `src/ext_api.c:77` | `typedef struct xa_tabrec { uint32_t id;` |
| `inject` | function | `src/ext_api.c:737` | `static int inject(const jsl_doc *d, int det, int css, xa_result *o)` |
| `is_origin` | function | `src/ext_api.c:176` | `static int is_origin(const char *p)` |
| `is_regex_rule` | function | `src/ext_api.c:495` | `static int is_regex_rule(const char *json)` |
| `ok_json` | function | `src/ext_api.c:218` | `static void ok_json(xa_result *o, xb *b)` |
| `on` | type_alias | `src/ext_api.c:64` | `typedef struct xa_ext { int on;` |
| `permissions` | function | `src/ext_api.c:453` | `static int permissions(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)` |
| `props_url` | function | `src/ext_api.c:909` | `static int props_url(const jsl_doc *d, int props, char **out)` |
| `put` | function | `src/ext_api.c:19` | `static void put(xb *b, const char *s, size_t l)` |
| `put_change` | function | `src/ext_api.c:301` | `static void put_change(xb *ch, const char *k, size_t kl, const char *ov, size_t ol, const char *n...` |
| `put_cs` | function | `src/ext_api.c:650` | `static void put_cs(xb *b, const xa_cs *c, int manifest)` |
| `put_kv` | function | `src/ext_api.c:255` | `static void put_kv(xb *b, int *first, const char *k, size_t kl, const char *v, size_t vl)` |
| `put_sl` | function | `src/ext_api.c:124` | `static void put_sl(xb *b, const xa_sl *l)` |
| `put_str` | function | `src/ext_api.c:37` | `static void put_str(xb *b, const char *s, size_t l)` |
| `put_tab` | function | `src/ext_api.c:833` | `static void put_tab(xb *b, const xa_ext *x, const xa_tabrec *t)` |
| `put_u32` | function | `src/ext_api.c:1161` | `static void put_u32(xb *b, size_t v)` |
| `puts_` | function | `src/ext_api.c:35` | `static void puts_(xb *b, const char *s)` |
| `rules_free` | function | `src/ext_api.c:145` | `static void rules_free(xa_rules *r)` |
| `rules_get` | function | `src/ext_api.c:477` | `static int rules_get(const xa_rules *r, const jsl_doc *d, int filter, xa_result *o)` |
| `rules_has` | function | `src/ext_api.c:472` | `static int rules_has(const xa_rules *r, long id)` |
| `rules_update` | function | `src/ext_api.c:498` | `static int rules_update(xa_rules *r, const xa_rules *other, const jsl_doc *d, int opt, xa_result *o)` |
| `scripting` | function | `src/ext_api.c:783` | `static int scripting(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)` |
| `sl_add` | function | `src/ext_api.c:98` | `static int sl_add(xa_sl *l, const char *s, size_t n)` |
| `sl_free` | function | `src/ext_api.c:91` | `static void sl_free(xa_sl *l)` |
| `sl_from` | function | `src/ext_api.c:113` | `static int sl_from(const jsl_doc *d, int node, xa_sl *l)` |
| `sl_has` | function | `src/ext_api.c:107` | `static int sl_has(const xa_sl *l, const char *s)` |
| `st_get` | function | `src/ext_api.c:263` | `static int st_get(xa_area *a, const jsl_doc *d, int arg, xa_result *o)` |
| `st_op` | function | `src/ext_api.c:383` | `static int st_op(xa_area *a, const char *what, const jsl_doc *d, int a0, xa_result *o, xb *ch)` |
| `st_remove` | function | `src/ext_api.c:368` | `static int st_remove(xa_area *a, const jsl_doc *d, int arg, xa_result *o, xb *ch)` |
| `st_set` | function | `src/ext_api.c:311` | `static int st_set(xa_area *a, const jsl_doc *d, int arg, xa_result *o, xb *ch)` |
| `storage` | function | `src/ext_api.c:391` | `static int storage(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)` |
| `tab_arg` | function | `src/ext_api.c:876` | `static const xa_tabrec *tab_arg(const xa_state *s, const jsl_doc *d, int a)` |
| `tab_passes` | function | `src/ext_api.c:849` | `static int tab_passes(const xa_ext *x, const xa_tabrec *t, const jsl_doc *d, int q)` |
| `tab_url` | function | `src/ext_api.c:888` | `static int tab_url(const char *u, size_t n, char **out)` |
| `tab_visible` | function | `src/ext_api.c:823` | `static int tab_visible(const xa_ext *x, const xa_tabrec *t)` |
| `tabs` | function | `src/ext_api.c:918` | `static int tabs(const xa_state *s, const xa_ext *x, const char *what, const jsl_doc *d, int args,...` |
| `wanted` | function | `src/ext_api.c:725` | `static int wanted(const jsl_doc *d, int filter, const char *id)` |
| `xa_add_ext` | function | `src/ext_api.c:180` | `int xa_add_ext(xa_state *s, uint16_t ext, const char *manifest, size_t len)` |
| `xa_area` | struct | `src/ext_api.c:52` | `` |
| `xa_call` | function | `src/ext_api.c:1010` | `int xa_call(xa_state *s, uint16_t ext, const char *call, size_t len, xa_result *out)` |
| `xa_cs` | struct | `src/ext_api.c:55` | `` |
| `xa_ext` | struct | `src/ext_api.c:65` | `` |
| `xa_free` | function | `src/ext_api.c:168` | `void xa_free(xa_state *s)` |
| `xa_grant_active_tab` | function | `src/ext_api.c:994` | `int xa_grant_active_tab(xa_state *s, uint16_t ext, uint32_t id)` |
| `xa_inject_message` | function | `src/ext_api.c:1090` | `char *xa_inject_message(int css, const char *text, size_t len, size_t *out_len)` |
| `xa_kv` | struct | `src/ext_api.c:51` | `` |
| `xa_net_state` | function | `src/ext_api.c:1125` | `int xa_net_state(const xa_state *s, uint16_t ext, char **ids, size_t *ids_len, char **rules, size...` |
| `xa_new` | function | `src/ext_api.c:166` | `xa_state *xa_new(void)` |
| `xa_result_free` | function | `src/ext_api.c:1102` | `void xa_result_free(xa_result *r)` |
| `xa_rule` | struct | `src/ext_api.c:62` | `` |
| `xa_rules` | struct | `src/ext_api.c:63` | `` |
| `xa_scripts_manifest` | function | `src/ext_api.c:1112` | `char *xa_scripts_manifest(const xa_state *s, uint16_t ext, size_t *len)` |
| `xa_set_tabs` | function | `src/ext_api.c:974` | `int xa_set_tabs(xa_state *s, const xa_tab *t, size_t n)` |
| `xa_sl` | struct | `src/ext_api.c:53` | `` |
| `xa_state` | struct | `src/ext_api.c:80` | `` |
| `xa_storage_dump` | function | `src/ext_api.c:1170` | `uint8_t *xa_storage_dump(const xa_state *s, uint16_t ext, size_t *len)` |
| `xa_storage_restore` | function | `src/ext_api.c:1193` | `int xa_storage_restore(xa_state *s, uint16_t ext, const uint8_t *img, size_t len)` |
| `xa_tabrec` | struct | `src/ext_api.c:78` | `` |
| `xa_wire` | function | `src/ext_api.c:1046` | `int xa_wire(xa_state *s, uint16_t ext, const char *d, size_t len, char **reply, size_t *rlen,    ...` |
| `xb` | struct | `src/ext_api.c:17` | `` |
| `_GNU_SOURCE` | macro | `src/ext_host.c:6` | `#define _GNU_SOURCE` |
| `emit_locked` | function | `src/ext_host.c:66` | `static void emit_locked(xh_group *g, uint16_t ext, const char *data, size_t len)` |
| `host_main` | function | `src/ext_host.c:138` | `static void *host_main(void *arg)` |
| `host_of` | function | `src/ext_host.c:257` | `static xh_host *host_of(const xh_group *g, uint16_t ext)` |
| `now_ms` | function | `src/ext_host.c:59` | `static uint64_t now_ms(void)` |
| `xh_group` | struct | `src/ext_host.c:47` | `` |
| `xh_group_fd` | function | `src/ext_host.c:255` | `int xh_group_fd(const xh_group *g)` |
| `xh_group_free` | function | `src/ext_host.c:302` | `void xh_group_free(xh_group *g)` |
| `xh_group_has` | function | `src/ext_host.c:263` | `int xh_group_has(const xh_group *g, uint16_t ext)` |
| `xh_group_post` | function | `src/ext_host.c:272` | `int xh_group_post(xh_group *g, uint16_t ext, const char *data, size_t len)` |
| `xh_group_start` | function | `src/ext_host.c:221` | `xh_group *xh_group_start(const wxs_store *s, int verbose)` |
| `xh_group_take` | function | `src/ext_host.c:287` | `size_t xh_group_take(xh_group *g, xh_out *out, size_t cap)` |
| `xh_host` | struct | `src/ext_host.c:29` | `` |
| `xh_msg` | struct | `src/ext_host.c:27` | `` |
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
| `dup_n` | function | `src/fb_cmdline.c:10` | `static char *dup_n(const char *s, size_t n)` |
| `fbc_complete_pick` | function | `src/fb_cmdline.c:118` | `size_t fbc_complete_pick(const char *names, const char *prefix, size_t plen,                     ...` |
| `fbc_complete_split` | function | `src/fb_cmdline.c:74` | `long fbc_complete_split(const char *text, size_t n, char *base, size_t cap, size_t *prefix_off)` |
| `fbc_filter_label` | function | `src/fb_cmdline.c:173` | `const char *fbc_filter_label(int filter)` |
| `fbc_filter_next` | function | `src/fb_cmdline.c:168` | `int fbc_filter_next(int filter)` |
| `fbc_filter_passes` | function | `src/fb_cmdline.c:159` | `int fbc_filter_passes(int filter, int level)` |
| `fbc_history_free` | function | `src/fb_cmdline.c:23` | `void fbc_history_free(fbc_history *h)` |
| `fbc_history_init` | function | `src/fb_cmdline.c:19` | `void fbc_history_init(fbc_history *h)` |
| `fbc_history_next` | function | `src/fb_cmdline.c:63` | `const char *fbc_history_next(fbc_history *h)` |
| `fbc_history_prev` | function | `src/fb_cmdline.c:53` | `const char *fbc_history_prev(fbc_history *h, const char *cur, size_t curlen)` |
| `fbc_history_push` | function | `src/fb_cmdline.c:32` | `int fbc_history_push(fbc_history *h, const char *text, size_t len)` |
| `fbc_names_expr` | function | `src/fb_cmdline.c:95` | `size_t fbc_names_expr(const char *base, char *out, size_t cap)` |
| `path_char` | function | `src/fb_cmdline.c:70` | `static int path_char(char c)` |
| `fbp_expr` | function | `src/fb_panes.c:186` | `size_t fbp_expr(int tab, const char *sel, size_t n, char *out, size_t cap)` |
| `fbp_is_pane` | function | `src/fb_panes.c:155` | `int fbp_is_pane(int tab)` |
| `fbp_js_quote` | function | `src/fb_panes.c:157` | `size_t fbp_js_quote(const char *s, size_t n, char *out, size_t cap)` |
| `fbp_tab_at` | function | `src/fb_panes.c:145` | `int fbp_tab_at(double px, double cell_w, double pad_cells)` |
| `fbp_tab_from_name` | function | `src/fb_panes.c:123` | `int fbp_tab_from_name(const char *name)` |
| `fbp_tab_label` | function | `src/fb_panes.c:112` | `const char *fbp_tab_label(int tab)` |
| `fbp_tab_span` | function | `src/fb_panes.c:136` | `void fbp_tab_span(int tab, double cell_w, double pad_cells, double *x, double *w)` |
| `fbp_tab_wrap` | function | `src/fb_panes.c:130` | `int fbp_tab_wrap(int tab, int dir)` |
| `ieq` | function | `src/fb_panes.c:114` | `static int ieq(const char *a, const char *b)` |
| `tab_ok` | function | `src/fb_panes.c:110` | `static int tab_ok(int tab)` |
| `FT_INVALID` | macro | `src/find_text.c:4` | `#define FT_INVALID` |
| `decode` | function | `src/find_text.c:40` | `static size_t decode(const unsigned char *s, size_t n, uint32_t *cp)` |
| `ft_compile` | function | `src/find_text.c:59` | `size_t ft_compile(const char *q, size_t qlen, uint32_t *out, size_t cap)` |
| `ft_fold` | function | `src/find_text.c:13` | `uint32_t ft_fold(uint32_t cp)` |
| `ft_search` | function | `src/find_text.c:127` | `ft_status ft_search(const ft_piece *pieces, size_t n, const uint32_t *q, size_t qn,              ...` |
| `ft_spans` | function | `src/find_text.c:158` | `size_t ft_spans(const ft_piece *pieces, size_t n, const ft_match *m, size_t nm,                 f...` |
| `ft_step` | function | `src/find_text.c:180` | `long ft_step(long cur, size_t n, int dir)` |
| `is_ws` | function | `src/find_text.c:33` | `static int is_ws(uint32_t cp)` |
| `match_at` | function | `src/find_text.c:100` | `static int match_at(const ft_piece *p, size_t n, ft_pos s, const uint32_t *q, size_t qn,         ...` |
| `peek` | function | `src/find_text.c:92` | `static uint32_t peek(const ft_piece *p, ft_pos pos, size_t *adv)` |
| `piece_len` | function | `src/find_text.c:78` | `static size_t piece_len(const ft_piece *p)` |
| `settle` | function | `src/find_text.c:81` | `static int settle(const ft_piece *p, size_t n, ft_pos *pos)` |
| `FX_EPS` | macro | `src/flex_layout.c:17` | `#define FX_EPS` |
| `FX_MAX_ITEMS` | function | `src/flex_layout.c:5` | `* bounded by FX_MAX_ITEMS (no VLAs). The flex algorithm follows the CSS single-line * model (9.7): grow distributes...` |
| `area_token_is_null_cell` | function | `src/flex_layout.c:430` | `static int area_token_is_null_cell(const char *tok, size_t len)` |
| `float_pack_impl` | function | `src/flex_layout.c:553` | `static fx_status float_pack_impl(const double *width, const int *side, size_t n,                 ...` |
| `fx_abspos_static` | function | `src/flex_layout.c:1059` | `void fx_abspos_static(int justify, int align, int direction, double cw, double ch,               ...` |
| `fx_auto_margins` | function | `src/flex_layout.c:704` | `fx_status fx_auto_margins(fx_result *res, size_t n, const unsigned char *auto_l,                 ...` |
| `fx_auto_min_size` | function | `src/flex_layout.c:727` | `double fx_auto_min_size(double min_content, double basis, double author_min,                     ...` |
| `fx_autofill_count` | function | `src/flex_layout.c:150` | `size_t fx_autofill_count(double avail, double gap, double minw)` |
| `fx_col_free_split` | function | `src/flex_layout.c:1029` | `fx_status fx_col_free_split(double free_px, const int *grow, const int *mauto, size_t n,         ...` |
| `fx_column_place` | function | `src/flex_layout.c:824` | `fx_status fx_column_place(const double *h, const double *grow, size_t n, double gap,             ...` |
| `fx_column_place_m` | function | `src/flex_layout.c:831` | `fx_status fx_column_place_m(const double *h, const double *grow, const int *mauto,               ...` |
| `fx_cross_offset` | function | `src/flex_layout.c:892` | `double fx_cross_offset(double avail, double w, int align, int mauto_l, int mauto_r)` |
| `fx_flex_line` | function | `src/flex_layout.c:88` | `fx_status fx_flex_line(const fx_item *items, size_t n, double avail, double gap,                 ...` |
| `fx_float_insets` | function | `src/flex_layout.c:598` | `fx_status fx_float_insets(const fx_float_rect *r, size_t n, double y, double h,                  ...` |
| `fx_float_pack` | function | `src/flex_layout.c:638` | `fx_status fx_float_pack(const double *width, const int *side, size_t n,                         d...` |
| `fx_float_pack_mq` | function | `src/flex_layout.c:660` | `fx_status fx_float_pack_mq(const double *width, const int *side,                            const...` |
| `fx_float_pack_wrap` | function | `src/flex_layout.c:643` | `fx_status fx_float_pack_wrap(const double *width, const int *side, size_t n,                     ...` |
| `fx_grid_area_hash` | function | `src/flex_layout.c:406` | `unsigned fx_grid_area_hash(const char *name)` |
| `fx_grid_area_rect` | function | `src/flex_layout.c:511` | `fx_status fx_grid_area_rect(const fx_area_map *m, unsigned name,                             int ...` |
| `fx_grid_areas_parse` | function | `src/flex_layout.c:436` | `fx_status fx_grid_areas_parse(const char *tmpl, fx_area_map *out)` |
| `fx_grid_cell` | function | `src/flex_layout.c:692` | `void fx_grid_cell(size_t index, size_t ncols, size_t *row, size_t *col)` |
| `fx_grid_column_count` | function | `src/flex_layout.c:142` | `int fx_grid_column_count(int flow, int cols, int rows, size_t items)` |
| `fx_grid_columns` | function | `src/flex_layout.c:137` | `fx_status fx_grid_columns(double avail, size_t ncols, double gap,                           doubl...` |
| `fx_grid_columns_minmax` | function | `src/flex_layout.c:194` | `fx_status fx_grid_columns_minmax(double avail, size_t ncols, double gap,                         ...` |
| `fx_grid_columns_weighted` | function | `src/flex_layout.c:160` | `fx_status fx_grid_columns_weighted(double avail, size_t ncols, double gap,                       ...` |
| `fx_grid_line_parse` | function | `src/flex_layout.c:967` | `int fx_grid_line_parse(const char *v, int *start, int *end)` |
| `fx_grid_line_resolve` | function | `src/flex_layout.c:987` | `void fx_grid_line_resolve(int start, int end, int ntracks, int *pos0, int *span)` |
| `fx_grid_line_side` | function | `src/flex_layout.c:959` | `int fx_grid_line_side(const char *s, int *out)` |
| `fx_grid_place_span` | function | `src/flex_layout.c:264` | `fx_status fx_grid_place_span(size_t nitems, size_t ncols, const int *span,                       ...` |
| `fx_hypothetical` | function | `src/flex_layout.c:24` | `double fx_hypothetical(double basis, double min, double max)` |
| `fx_justify_name` | function | `src/flex_layout.c:812` | `const char *fx_justify_name(fx_justify j)` |
| `fx_multicol_balance` | function | `src/flex_layout.c:781` | `fx_status fx_multicol_balance(const double *heights, size_t n, int ncol,                         ...` |
| `fx_multicol_used` | function | `src/flex_layout.c:744` | `fx_status fx_multicol_used(double avail_w, int column_count, double column_width,                ...` |
| `gl_int` | function | `src/flex_layout.c:921` | `static int gl_int(const char *p, const char *end, long cap, long *out)` |
| `gl_is_line` | function | `src/flex_layout.c:985` | `static int gl_is_line(int v)` |
| `gl_is_span` | function | `src/flex_layout.c:984` | `static int gl_is_span(int v)` |
| `gl_kw` | function | `src/flex_layout.c:911` | `static int gl_kw(const char *p, const char *end, const char *kw)` |
| `gl_lower` | function | `src/flex_layout.c:908` | `static int gl_lower(char c)` |
| `gl_side_range` | function | `src/flex_layout.c:936` | `static int gl_side_range(const char *p, const char *end, int *out)` |
| `gl_ws` | function | `src/flex_layout.c:904` | `static int gl_ws(char c)` |
| `nn` | function | `src/flex_layout.c:20` | `static double nn(double v)` |
| `resolve_flexible` | function | `src/flex_layout.c:32` | `static void resolve_flexible(const fx_item *items, size_t n, double inner, fx_result *out)` |
| `TFHD_BASE_OFFSET` | macro | `src/fmp4.c:15` | `#define TFHD_BASE_OFFSET` |
| `TFHD_DESC_INDEX` | macro | `src/fmp4.c:16` | `#define TFHD_DESC_INDEX` |
| `TFHD_DURATION` | macro | `src/fmp4.c:17` | `#define TFHD_DURATION` |
| `TRUN_CTS` | macro | `src/fmp4.c:14` | `#define TRUN_CTS` |
| `TRUN_DATA_OFFSET` | macro | `src/fmp4.c:9` | `#define TRUN_DATA_OFFSET` |
| `TRUN_DURATION` | macro | `src/fmp4.c:11` | `#define TRUN_DURATION` |
| `TRUN_FIRST_FLAGS` | macro | `src/fmp4.c:10` | `#define TRUN_FIRST_FLAGS` |
| `TRUN_FLAGS` | macro | `src/fmp4.c:13` | `#define TRUN_FLAGS` |
| `TRUN_SIZE` | macro | `src/fmp4.c:12` | `#define TRUN_SIZE` |
| `US_PER_S` | macro | `src/fmp4.c:8` | `#define US_PER_S` |
| `add_ok` | function | `src/fmp4.c:151` | `static int add_ok(int64_t a, int64_t b, int64_t *out)` |
| `be32` | function | `src/fmp4.c:19` | `static uint32_t be32(const uint8_t *p)` |
| `be64` | function | `src/fmp4.c:22` | `static uint64_t be64(const uint8_t *p)` |
| `box` | struct | `src/fmp4.c:25` | `` |
| `box_at` | function | `src/fmp4.c:29` | `static int box_at(const uint8_t *p, size_t n, box *b)` |
| `boxes` | type_alias | `src/fmp4.c:56` | `typedef struct walk { int boxes;` |
| `elst` | function | `src/fmp4.c:92` | `static void elst(f4_track *t, const box *b)` |
| `f4_next` | function | `src/fmp4.c:244` | `f4_kind f4_next(const uint8_t *d, size_t n, f4_init *init, f4_seg *seg)` |
| `flags24` | function | `src/fmp4.c:23` | `static uint32_t flags24(const uint8_t *p)` |
| `hi` | type_alias | `src/fmp4.c:149` | `typedef struct span { int64_t dts, lo, hi;` |
| `is` | function | `src/fmp4.c:46` | `static int is(const box *b, const char *t)` |
| `mdhd` | function | `src/fmp4.c:85` | `static void mdhd(f4_track *t, const box *b)` |
| `media` | function | `src/fmp4.c:231` | `static f4_kind media(const box *moof, f4_init *in, f4_seg *seg)` |
| `mehd` | function | `src/fmp4.c:69` | `static void mehd(walk *wk, const box *b)` |
| `moov_walk` | function | `src/fmp4.c:108` | `static void moov_walk(walk *wk, const uint8_t *p, size_t n, int depth, f4_track *t, uint32_t *w, ...` |
| `mvhd` | function | `src/fmp4.c:59` | `static void mvhd(walk *wk, const box *b)` |
| `span` | struct | `src/fmp4.c:149` | `` |
| `tkhd` | function | `src/fmp4.c:77` | `static void tkhd(f4_track *t, const box *b, uint32_t *w, uint32_t *h)` |
| `to_us` | function | `src/fmp4.c:49` | `static int to_us(int64_t v, uint32_t timescale, int64_t *out)` |
| `track_by_id` | function | `src/fmp4.c:102` | `static f4_track *track_by_id(f4_init *in, uint32_t id)` |
| `traf` | function | `src/fmp4.c:194` | `static int traf(const uint8_t *p, size_t n, f4_init *in, f4_seg *seg, int *any)` |
| `trun` | function | `src/fmp4.c:157` | `static int trun(span *s, const box *b, uint32_t dflt)` |
| `walk` | struct | `src/fmp4.c:57` | `` |
| `clean_action` | function | `src/form.c:75` | `static int clean_action(const char *action, char *out, size_t outsz)` |
| `copy_fit` | function | `src/form.c:66` | `static int copy_fit(char *dst, size_t dstsz, const char *src)` |
| `enc_component` | function | `src/form.c:25` | `static int enc_component(const char *s, char *out, size_t outsz, size_t *pos)` |
| `fm_build` | function | `src/form.c:120` | `fm_status fm_build(const char *base, const char *action, fm_method method,                    con...` |
| `fm_encode` | function | `src/form.c:43` | `fm_status fm_encode(const fm_field *fields, size_t n,                     char *out, size_t outsz...` |
| `put_char` | function | `src/form.c:17` | `static int put_char(char *out, size_t outsz, size_t *pos, char c)` |
| `resolve_target` | function | `src/form.c:101` | `static fm_block_reason resolve_target(const char *base, const char *act,                         ...` |
| `strip_query` | function | `src/form.c:93` | `static void strip_query(char *url)` |
| `fbk_add` | function | `src/frame_broker.c:67` | `int fbk_add(fbk_table *t, int parent, const char *url, int *out_id)` |
| `fbk_init` | function | `src/frame_broker.c:54` | `int fbk_init(fbk_table *t, const char *top_url)` |
| `fbk_origin` | function | `src/frame_broker.c:108` | `const char *fbk_origin(const fbk_table *t, int id)` |
| `fbk_origin_of` | function | `src/frame_broker.c:15` | `int fbk_origin_of(const char *url, char *out, size_t cap)` |
| `fbk_remove` | function | `src/frame_broker.c:92` | `void fbk_remove(fbk_table *t, int id)` |
| `fbk_route` | function | `src/frame_broker.c:122` | `fbk_verdict fbk_route(const fbk_table *t, int from, fbk_rel rel, int child,                      ...` |
| `fbk_serial` | function | `src/frame_broker.c:104` | `int fbk_serial(const fbk_table *t, int id)` |
| `fbk_set_url` | function | `src/frame_broker.c:87` | `int fbk_set_url(fbk_table *t, int id, const char *url)` |
| `fbk_target_admits` | function | `src/frame_broker.c:112` | `int fbk_target_admits(const char *target, const char *snd, const char *recv)` |
| `host_char_ok` | function | `src/frame_broker.c:11` | `static int host_char_ok(char c)` |
| `lc` | function | `src/frame_broker.c:9` | `static char lc(char c)` |
| `live` | function | `src/frame_broker.c:63` | `static int live(const fbk_table *t, int id)` |
| `FC_DEFAULT_INTERVAL_MS` | macro | `src/frame_clock.c:8` | `#define FC_DEFAULT_INTERVAL_MS` |
| `fc_interval_ms` | function | `src/frame_clock.c:26` | `int fc_interval_ms(const fc_clock *c)` |
| `fc_needs_tick` | function | `src/frame_clock.c:21` | `int fc_needs_tick(const fc_clock *c)` |
| `fc_set_active` | function | `src/frame_clock.c:16` | `void fc_set_active(fc_clock *c, int active)` |
| `FH_SERIAL_BASE` | macro | `src/frame_host.c:88` | `#define FH_SERIAL_BASE` |
| `_POSIX_C_SOURCE` | macro | `src/frame_host.c:1` | `#define _POSIX_C_SOURCE` |
| `apply_ops` | function | `src/frame_host.c:554` | `static void apply_ops(fh_host *h, int from, const tab_ws_op *ops, size_t n)` |
| `collect_jobs` | function | `src/frame_host.c:441` | `static int collect_jobs(fh_host *h)` |
| `deliver_to` | function | `src/frame_host.c:309` | `static void deliver_to(fh_host *h, int dest, const char *msg, size_t ml);` |
| `fh_apply_top` | function | `src/frame_host.c:585` | `void fh_apply_top(fh_host *h, const tab_page *page)` |
| `fh_console` | function | `src/frame_host.c:673` | `const fb_buffer *fh_console(const fh_host *h)` |
| `fh_count` | function | `src/frame_host.c:294` | `int fh_count(const fh_host *h)` |
| `fh_engine_at` | function | `src/frame_host.c:689` | `void *fh_engine_at(const fh_host *h, int i)` |
| `fh_frame_engine` | function | `src/frame_host.c:693` | `void *fh_frame_engine(const fh_host *h, const char *url)` |
| `fh_frame_uid` | function | `src/frame_host.c:727` | `uint32_t fh_frame_uid(const fh_host *h, const char *url)` |
| `fh_frame_video` | function | `src/frame_host.c:701` | `const char *fh_frame_video(const fh_host *h, const char *url)` |
| `fh_frame_view` | function | `src/frame_host.c:675` | `const pv_view *fh_frame_view(const fh_host *h, const char *url, tab **t_out)` |
| `fh_free` | function | `src/frame_host.c:278` | `void fh_free(fh_host *h)` |
| `fh_generation` | function | `src/frame_host.c:671` | `unsigned fh_generation(const fh_host *h)` |
| `fh_host` | struct | `src/frame_host.c:65` | `` |
| `fh_job` | struct | `src/frame_host.c:24` | `` |
| `fh_new` | function | `src/frame_host.c:135` | `fh_host *fh_new(const char *top_url, tab_fetch_fn fetch, void *fetch_ctx,                 fh_top_...` |
| `fh_set_async` | function | `src/frame_host.c:457` | `void fh_set_async(fh_host *h, int on)` |
| `fh_set_extensions` | function | `src/frame_host.c:148` | `void fh_set_extensions(fh_host *h, const struct wxs_store *s)` |

Next: [SYMBOLS_p14.md](SYMBOLS_p14.md)
