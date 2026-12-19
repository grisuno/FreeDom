# Symbols (page 18 of 28)
Previous: [SYMBOLS_p17.md](SYMBOLS_p17.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `keys_wrap` | function | `src/pq_seal.c:35` | `static pqs_keys *keys_wrap(EVP_PKEY *pkey)` |
| `pqs_buf_free` | function | `src/pq_seal.c:23` | `void pqs_buf_free(uint8_t *buf, size_t len)` |
| `pqs_export` | function | `src/pq_seal.c:55` | `pqs_status pqs_export(const pqs_keys *k, uint8_t **der, size_t *len)` |
| `pqs_free` | function | `src/pq_seal.c:29` | `void pqs_free(pqs_keys *k)` |
| `pqs_generate` | function | `src/pq_seal.c:42` | `pqs_status pqs_generate(pqs_keys **out)` |
| `pqs_import` | function | `src/pq_seal.c:68` | `pqs_status pqs_import(const uint8_t *der, size_t len, pqs_keys **out)` |
| `pqs_keys` | struct | `src/pq_seal.c:19` | `` |
| `pqs_open` | function | `src/pq_seal.c:147` | `pqs_status pqs_open(const pqs_keys *k, const uint8_t wrap[LS_KEY_LEN],                     const ...` |
| `pqs_seal` | function | `src/pq_seal.c:106` | `pqs_status pqs_seal(const pqs_keys *k, const uint8_t wrap[LS_KEY_LEN],                     const ...` |
| `PF_MAX_URL` | macro | `src/prefetch.c:25` | `#define PF_MAX_URL` |
| `_POSIX_C_SOURCE` | macro | `src/prefetch.c:12` | `#define _POSIX_C_SOURCE` |
| `attr_span` | struct | `src/prefetch.c:66` | `` |
| `ci_eq_span` | function | `src/prefetch.c:59` | `static int ci_eq_span(const char *s, size_t n, const char *kw)` |
| `ci_find` | function | `src/prefetch.c:50` | `static const char *ci_find(const char *p, const char *end, const char *kw)` |
| `ci_starts` | function | `src/prefetch.c:41` | `static int ci_starts(const char *p, const char *end, const char *kw)` |
| `emit` | function | `src/prefetch.c:121` | `static void emit(pf_list *out, pf_kind kind, const char *val, size_t vlen)` |
| `is_name_char` | function | `src/prefetch.c:31` | `static int is_name_char(char c)` |
| `is_ws` | function | `src/prefetch.c:27` | `static int is_ws(char c)` |
| `js_ident_ch` | function | `src/prefetch.c:214` | `static int js_ident_ch(char c)` |
| `js_skip_string` | function | `src/prefetch.c:226` | `static size_t js_skip_string(const char *s, size_t i, size_t n)` |
| `js_skip_ws` | function | `src/prefetch.c:219` | `static size_t js_skip_ws(const char *s, size_t i, size_t n)` |
| `js_take_spec` | function | `src/prefetch.c:233` | `static void js_take_spec(const char *s, size_t i, size_t n,                          char (*out)[...` |
| `lower` | function | `src/prefetch.c:36` | `static int lower(int c)` |
| `pf_find_importmap` | function | `src/prefetch.c:494` | `int pf_find_importmap(const char *html, size_t len, size_t *start, size_t *n)` |
| `pf_follow_imports` | function | `src/prefetch.c:341` | `static void pf_follow_imports(pf_pool *p, const char *base, const char *body, size_t len)` |
| `pf_is_js` | function | `src/prefetch.c:319` | `static int pf_is_js(const char *url, const char *ctype)` |
| `pf_list_free` | function | `src/prefetch.c:203` | `void pf_list_free(pf_list *l)` |
| `pf_pool_add` | function | `src/prefetch.c:295` | `int pf_pool_add(pf_pool *p, const char *url)` |
| `pf_pool_finish` | function | `src/prefetch.c:554` | `void pf_pool_finish(pf_pool *p)` |
| `pf_pool_start` | function | `src/prefetch.c:397` | `int pf_pool_start(pf_pool *p, const char *const *urls, size_t nurls,                   pf_fetch_f...` |
| `pf_pool_start_page` | function | `src/prefetch.c:515` | `int pf_pool_start_page(pf_pool *p, const char *html, size_t len, const char *page_url,           ...` |
| `pf_pool_take` | function | `src/prefetch.c:455` | `int pf_pool_take(pf_pool *p, const char *url, int *rc, int *status,                  char **body,...` |
| `pf_pooled_fetch` | function | `src/prefetch.c:575` | `int pf_pooled_fetch(void *vctx, const char *method, const char *url,                     const ch...` |
| `pf_scan` | function | `src/prefetch.c:134` | `int pf_scan(const char *html, size_t len, pf_list *out)` |
| `pf_scan_imports` | function | `src/prefetch.c:248` | `size_t pf_scan_imports(const char *js, size_t len, char (*out)[PF_SPEC_MAX], size_t cap)` |
| `pf_url_cb` | function | `src/prefetch.c:327` | `static int pf_url_cb(void *ctx, const char *base, const char *ref, char *out, size_t outsz)` |
| `pf_url_shaped` | function | `src/prefetch.c:332` | `static int pf_url_shaped(const char *sp)` |
| `pf_worker` | function | `src/prefetch.c:357` | `static void *pf_worker(void *arg)` |
| `pool_start` | function | `src/prefetch.c:404` | `static int pool_start(pf_pool *p, const char *const *urls, const int *dests, size_t nurls,       ...` |
| `PREFS_MAGIC` | macro | `src/prefs.c:20` | `#define PREFS_MAGIC` |
| `_POSIX_C_SOURCE` | macro | `src/prefs.c:11` | `#define _POSIX_C_SOURCE` |
| `apply_kv` | function | `src/prefs.c:235` | `static void apply_kv(prefs_state *out, const char *key, long val)` |
| `bookmark_push` | function | `src/prefs.c:93` | `static prefs_status bookmark_push(prefs_state *p, const char *url, const char *title)` |
| `ci_contains` | function | `src/prefs.c:334` | `static int ci_contains(const char *s, const char *q)` |
| `ci_eq` | function | `src/prefs.c:320` | `static int ci_eq(char a, char b)` |
| `ci_starts` | function | `src/prefs.c:326` | `static int ci_starts(const char *s, const char *q)` |
| `history_push_back` | function | `src/prefs.c:111` | `static prefs_status history_push_back(prefs_state *p, const char *url)` |
| `prefs_bookmark_index` | function | `src/prefs.c:127` | `int prefs_bookmark_index(const prefs_state *p, const char *url)` |
| `prefs_bookmark_toggle` | function | `src/prefs.c:134` | `prefs_status prefs_bookmark_toggle(prefs_state *p, const char *url,                              ...` |
| `prefs_bookmarks_page` | function | `src/prefs.c:428` | `prefs_status prefs_bookmarks_page(const prefs_state *p, char **out, size_t *out_len)` |
| `prefs_format` | function | `src/prefs.c:185` | `prefs_status prefs_format(const prefs_state *p, char **out, size_t *out_len)` |
| `prefs_free` | function | `src/prefs.c:76` | `void prefs_free(prefs_state *p)` |
| `prefs_history_add` | function | `src/prefs.c:154` | `prefs_status prefs_history_add(prefs_state *p, const char *url)` |
| `prefs_init` | function | `src/prefs.c:66` | `void prefs_init(prefs_state *p)` |
| `prefs_parse` | function | `src/prefs.c:254` | `prefs_status prefs_parse(const char *text, size_t len, prefs_state *out)` |
| `prefs_suggest` | function | `src/prefs.c:364` | `int prefs_suggest(const prefs_state *p, const char *query,                   char *out, size_t ro...` |
| `sb_esc` | function | `src/prefs.c:407` | `static void sb_esc(sbuf *b, const char *s)` |
| `sb_link_item` | function | `src/prefs.c:420` | `static void sb_link_item(sbuf *b, const char *url, const char *label)` |
| `sb_put` | function | `src/prefs.c:389` | `static void sb_put(sbuf *b, const char *s, size_t n)` |
| `sb_str` | function | `src/prefs.c:404` | `static void sb_str(sbuf *b, const char *s)` |
| `sbuf` | struct | `src/prefs.c:387` | `` |
| `sugg_push` | function | `src/prefs.c:355` | `static void sugg_push(char *out, size_t row_len, int max_rows, int *n,                       cons...` |
| `title_clean` | function | `src/prefs.c:39` | `static char *title_clean(const char *src)` |
| `url_prefix_match` | function | `src/prefs.c:343` | `static int url_prefix_match(const char *url, const char *q)` |
| `url_valid` | function | `src/prefs.c:26` | `static int url_valid(const char *url)` |
| `PH_PER_MILLE_MAX` | macro | `src/pres_hints.c:8` | `#define PH_PER_MILLE_MAX` |
| `ph_align` | function | `src/pres_hints.c:53` | `static css_align ph_align(ph_attr_fn get, void *ctx)` |
| `ph_apply` | function | `src/pres_hints.c:133` | `void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs)` |
| `ph_bgcolor` | function | `src/pres_hints.c:93` | `static void ph_bgcolor(ph_attr_fn get, void *ctx, css_style *cs)` |
| `ph_cell_padding` | function | `src/pres_hints.c:205` | `void ph_cell_padding(int cellpad, css_style *cs)` |
| `ph_ci_eq` | function | `src/pres_hints.c:42` | `static int ph_ci_eq(const char *s, size_t len, const char *word)` |
| `ph_color` | function | `src/pres_hints.c:81` | `static int ph_color(ph_attr_fn get, void *ctx, const char *name)` |
| `ph_hr` | function | `src/pres_hints.c:100` | `static void ph_hr(ph_attr_fn get, void *ctx, css_style *cs)` |
| `ph_is_heading` | function | `src/pres_hints.c:76` | `static int ph_is_heading(const char *tag)` |
| `ph_is_space` | function | `src/pres_hints.c:10` | `static int ph_is_space(char c)` |
| `ph_parse_dimension` | function | `src/pres_hints.c:14` | `int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille)` |
| `ph_parse_nonneg` | function | `src/pres_hints.c:181` | `int ph_parse_nonneg(const char *s, size_t len, int *out)` |
| `ph_table_cellpadding` | function | `src/pres_hints.c:197` | `int ph_table_cellpadding(ph_attr_fn get, void *ctx)` |
| `ph_width` | function | `src/pres_hints.c:64` | `static void ph_width(ph_attr_fn get, void *ctx, css_style *cs)` |
| `PROFILE_KEYFILE_LEN` | macro | `src/profile.c:27` | `#define PROFILE_KEYFILE_LEN` |
| `_POSIX_C_SOURCE` | macro | `src/profile.c:11` | `#define _POSIX_C_SOURCE` |
| `join_path` | function | `src/profile.c:29` | `static int join_path(const profile_ctx *ctx, const char *name,                      char *out, si...` |
| `keyfile_create` | function | `src/profile.c:36` | `static profile_status keyfile_create(const char *dir, const char *path,                          ...` |
| `map_ds` | function | `src/profile.c:98` | `static profile_status map_ds(ds_status ds)` |
| `profile_close` | function | `src/profile.c:149` | `void profile_close(profile_ctx *ctx)` |
| `profile_load` | function | `src/profile.c:112` | `profile_status profile_load(const profile_ctx *ctx, prefs_state *out)` |
| `profile_open` | function | `src/profile.c:59` | `profile_status profile_open(profile_ctx *ctx, const char *dir)` |
| `profile_save` | function | `src/profile.c:133` | `profile_status profile_save(const profile_ctx *ctx, const prefs_state *p)` |
| `pv_canvas_add` | function | `src/pv_canvas.c:12` | `pv_status pv_canvas_add(pv_view *v, int32_t node, uint32_t w, uint32_t h, const uint8_t *argb)` |
| `pv_canvas_at` | function | `src/pv_canvas.c:45` | `const pv_canvas *pv_canvas_at(const pv_view *v, size_t i)` |
| `pv_canvas_clear` | function | `src/pv_canvas.c:49` | `void pv_canvas_clear(pv_view *v)` |
| `pv_canvas_count` | function | `src/pv_canvas.c:43` | `size_t pv_canvas_count(const pv_view *v)` |
| `pv_canvas_find` | function | `src/pv_canvas.c:37` | `const pv_canvas *pv_canvas_find(const pv_view *v, int32_t node)` |
| `pv_canvas_src_node` | function | `src/pv_canvas.c:58` | `int32_t pv_canvas_src_node(const char *src)` |
| `_POSIX_C_SOURCE` | macro | `src/pv_container.c:6` | `#define _POSIX_C_SOURCE` |
| `after_pending_emit` | function | `src/pv_container.c:821` | `pv_status after_pending_emit(pv_view *v, pv_container_reg *reg, pv_item_track *items,            ...` |
| `annotate_flow_run` | function | `src/pv_container.c:792` | `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items,                  ...` |
| `border_side_cleared` | function | `src/pv_container.c:507` | `static int border_side_cleared(int width, int style)` |
| `border_side_off` | function | `src/pv_container.c:890` | `static int border_side_off(int style)` |
| `box_reg_free` | function | `src/pv_container.c:884` | `void box_reg_free(pv_box_reg *r)` |
| `box_reg_has` | function | `src/pv_container.c:878` | `int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node)` |
| `box_reg_id` | function | `src/pv_container.c:1158` | `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,                   ...` |
| `boxdef_from_style` | function | `src/pv_container.c:897` | `static void boxdef_from_style(pv_box_def *d, const css_style *cs)` |
| `causes_block_break` | function | `src/pv_container.c:113` | `int causes_block_break(lxb_tag_id_t t, css_display display)` |
| `color_attr` | function | `src/pv_container.c:240` | `static int color_attr(lxb_dom_element_t *el, const char *name, size_t name_len)` |
| `cont_def_reset` | function | `src/pv_container.c:664` | `static void cont_def_reset(pv_cont_def *d)` |
| `cont_reg_free` | function | `src/pv_container.c:697` | `void cont_reg_free(pv_container_reg *reg)` |
| `cont_reg_init` | function | `src/pv_container.c:684` | `int cont_reg_init(pv_container_reg *reg, size_t cap)` |
| `container_id` | function | `src/pv_container.c:703` | `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node)` |
| `content` | function | `src/pv_container.c:218` | `* a <noscript> ancestor also suppresses content (the script would run, so the * fallback is hidden);` |
| `css_has_boxdeco` | function | `src/pv_container.c:532` | `int css_has_boxdeco(const css_style *cs)` |
| `css_has_hbox` | function | `src/pv_container.c:413` | `int css_has_hbox(const css_style *cs)` |
| `css_has_position` | function | `src/pv_container.c:500` | `static int css_has_position(const css_style *cs)` |
| `css_hbox_resolve` | function | `src/pv_container.c:434` | `void css_hbox_resolve(const css_style *cs, pv_box_info *out)` |
| `font_color_attr` | function | `src/pv_container.c:257` | `int font_color_attr(lxb_dom_element_t *el)` |
| `generates_box` | function | `src/pv_container.c:94` | `static int generates_box(lxb_tag_id_t t, css_display display)` |
| `generates_box_style` | function | `src/pv_container.c:106` | `int generates_box_style(lxb_tag_id_t t, const css_style *cs)` |
| `glyphs` | function | `src/pv_container.c:1060` | `* glyphs (the runs carry it as their fill source);` |
| `heading_level` | function | `src/pv_container.c:180` | `int heading_level(lxb_tag_id_t t)` |
| `here` | function | `src/pv_container.c:1009` | `* always 0 here (the engine sizes boxes by their content). An intrinsic * keyword on the block axis (CSS Sizing 3...` |
| `in_skipped_subtree` | function | `src/pv_container.c:221` | `int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                      ...` |
| `is_block_like` | function | `src/pv_container.c:49` | `int is_block_like(lxb_tag_id_t t, css_display display)` |
| `is_block_like_style` | function | `src/pv_container.c:90` | `int is_block_like_style(lxb_tag_id_t t, const css_style *cs)` |
| `is_block_tag` | function | `src/pv_container.c:24` | `int is_block_tag(lxb_tag_id_t t)` |
| `is_skipped_tag` | function | `src/pv_container.c:192` | `static int is_skipped_tag(lxb_tag_id_t t)` |
| `it` | function | `src/pv_container.c:298` | `* it (they inherit in CSS). list_style drives the <li> marker (structural);` |
| `item_ordinal` | function | `src/pv_container.c:275` | `int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item)` |
| `item_space_before` | function | `src/pv_container.c:260` | `static int item_space_before(const lxb_dom_node_t *item)` |
| `node_next` | function | `src/pv_container.c:14` | `lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` |
| `node_tag` | function | `src/pv_container.c:213` | `lxb_tag_id_t node_tag(const lxb_dom_node_t *n)` |
| `pre_ancestor` | function | `src/pv_container.c:126` | `int pre_ancestor(const lxb_dom_node_t *n)` |
| `pseudo_box_reg` | function | `src/pv_container.c:1187` | `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,                           ...` |
| `pseudo_generates_box` | function | `src/pv_container.c:1231` | `int pseudo_generates_box(const css_style *ps)` |
| `pseudo_inline_reg` | function | `src/pv_container.c:1205` | `int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,                       c...` |
| `pv_content_hidden` | function | `src/pv_container.c:302` | `int pv_content_hidden(int box_hidden, int run_visibility)` |
| `pv_control_frame_cleared` | function | `src/pv_container.c:513` | `int pv_control_frame_cleared(const css_style *cs)` |
| `pv_link_table` | function | `src/pv_container.c:1244` | `void pv_link_table(pv_view *v, lxb_dom_node_t *root, const pv_box_reg *boxes, const pv_node_map *...` |
| `pv_mauto_of` | function | `src/pv_container.c:427` | `int pv_mauto_of(const css_style *cs)` |
| `pv_text_ext_merge` | function | `src/pv_container.c:340` | `void pv_text_ext_merge(pv_text_ext *e, const css_style *cs)` |
| `pv_text_ext_reset` | function | `src/pv_container.c:308` | `void pv_text_ext_reset(pv_text_ext *e)` |
| `resolves` | function | `src/pv_container.c:78` | `* box_tree already resolves (R4/R8) had nothing to place -- every badge/close  * button/tooltip w...` |
| `text_node_is_blank` | function | `src/pv_container.c:137` | `int text_node_is_blank(const lxb_dom_node_t *c)` |
| `trying` | function | `src/pv_container.c:849` | `* a real page passes without trying (slashdot's front page saturates it), and past  * it box_reg_...` |
| `ua_field_background` | function | `src/pv_container.c:525` | `void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color)` |
| `ua_tag_of` | function | `src/pv_container.c:158` | `bx_ua_tag ua_tag_of(lxb_tag_id_t t)` |
| `_POSIX_C_SOURCE` | macro | `src/pv_inline.c:6` | `#define _POSIX_C_SOURCE` |
| `children_all_inline_block` | function | `src/pv_inline.c:139` | `static int children_all_inline_block(const lxb_dom_node_t *p, const css_sheet *sheet,            ...` |
| `col_has_free_space` | function | `src/pv_inline.c:192` | `static int col_has_free_space(const css_style *cs)` |
| `collapse_ws` | function | `src/pv_inline.c:1518` | `char *collapse_ws(const char *s, size_t n)` |
| `column_gap_candidate` | function | `src/pv_inline.c:299` | `static int column_gap_candidate(const lxb_dom_node_t *el, const css_sheet *sheet,                ...` |
| `container` | function | `src/pv_inline.c:1197` | `* membership in this container (and none in any container further out,                  * since i...` |
| `context` | function | `src/pv_inline.c:1041` | `* context (Flexbox 3, 4): only a box keeps the margins inside. */ want_box = sized \|\| is_flow_column_item(p, sheet...` |
| `css_has_hmargin` | function | `src/pv_inline.c:341` | `static int css_has_hmargin(const css_style *cs)` |
| `css_inline_boxdeco` | function | `src/pv_inline.c:1018` | `css_inline_boxdeco(cs) &&                            !is_layout_item(p, sheet, style_cache))` |
| `element_is_content_leaf` | function | `src/pv_inline.c:591` | `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet,                     ...` |
| `element_is_content_leaf_d` | function | `src/pv_inline.c:551` | `static int element_is_content_leaf_d(const lxb_dom_node_t *n, const css_sheet *sheet,            ...` |
| `flex_column_flows_as_block` | function | `src/pv_inline.c:197` | `int flex_column_flows_as_block(const lxb_dom_node_t *el, const css_style *cs,                    ...` |
| `flex_column_flows_as_block_uncached` | function | `src/pv_inline.c:206` | `static int flex_column_flows_as_block_uncached(const lxb_dom_node_t *el, const css_style *cs,    ...` |
| `float` | function | `src/pv_inline.c:1467` | `* genuinely nested float (oid != id) takes the deferred-column path. */     if (cont->float_oid =...` |
| `fold_column_gap` | function | `src/pv_inline.c:274` | `static void fold_column_gap(const lxb_dom_node_t *el, css_style *cs,                             ...` |
| `has_flow_content` | function | `src/pv_inline.c:494` | `int has_flow_content(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet,...` |
| `in_mixed_line` | function | `src/pv_inline.c:91` | `static int in_mixed_line(const lxb_dom_node_t *p, const css_sheet *sheet,                        ...` |
| `inline_raise` | function | `src/pv_inline.c:56` | `static void inline_raise(const lxb_dom_node_t *p, const css_style *cs,                          c...` |
| `inline_rel_shift` | function | `src/pv_inline.c:82` | `static void inline_rel_shift(const css_style *cs, pv_text_ext *ext)` |
| `is_bold_tag` | function | `src/pv_inline.c:20` | `static int is_bold_tag(lxb_tag_id_t t)` |
| `is_float_container_style` | function | `src/pv_inline.c:112` | `static int is_float_container_style(const css_style *cs)` |
| `is_inline_level_style` | function | `src/pv_inline.c:47` | `static int is_inline_level_style(lxb_tag_id_t t, const css_style *cs)` |
| `is_italic_tag` | function | `src/pv_inline.c:25` | `static int is_italic_tag(lxb_tag_id_t t)` |
| `is_layout_container` | function | `src/pv_inline.c:309` | `int is_layout_container(const lxb_dom_node_t *el, const css_style *cs,                           ...` |
| `is_mono_tag` | function | `src/pv_inline.c:31` | `static int is_mono_tag(lxb_tag_id_t t)` |
| `is_plain_wrapper` | function | `src/pv_inline.c:539` | `static int is_plain_wrapper(const lxb_dom_node_t *c, const css_style *cs)` |
| `it` | function | `src/pv_inline.c:167` | `* without it (minified markup) keeps the row gapless -- the mixed case is a known limit. */ stati...` |
| `item_sizes_itself` | function | `src/pv_inline.c:388` | `static int item_sizes_itself(const lxb_dom_node_t *el, const css_style *cs,                      ...` |
| `li_is_list_item` | function | `src/pv_inline.c:404` | `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet,                            ...` |
| `margins` | function | `src/pv_inline.c:1061` | `* margins (boxdef_from_style) and the painter applies them when                          * it ope...` |
| `media_has_source` | function | `src/pv_inline.c:577` | `int media_has_source(const lxb_dom_node_t *n)` |
| `mono_generic_size` | function | `src/pv_inline.c:38` | `void mono_generic_size(const pv_text_ext *ext, int *font_scale)` |
| `node_tag` | function | `src/pv_inline.c:744` | `&& node_tag(p) != LXB_TAG_TD && node_tag(p) != LXB_TAG_TH && is_inline_level_style(t, cs);` |
| `opens` | function | `src/pv_inline.c:961` | `* painter applies it when the box opens (band/shared context) — seeding              * it onto ru...` |
| `outermost` | function | `src/pv_inline.c:902` | `* nearest IS the outermost (single-level float, old path). */ cont->float_oid = container_id(float_reg, p);` |
| `parse_dim` | function | `src/pv_inline.c:1548` | `int parse_dim(const lxb_char_t *s, size_t len)` |
| `pv_element_has_before` | function | `src/pv_inline.c:481` | `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet,                             ...` |
| `pv_frame_marked` | function | `src/pv_inline.c:1539` | `int pv_frame_marked(const lxb_dom_node_t *n)` |
| `resolve_context` | function | `src/pv_inline.c:596` | `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                        ...` |
| `row_lone_float_side` | function | `src/pv_inline.c:120` | `static int row_lone_float_side(const lxb_dom_node_t *p, const css_sheet *sheet,                  ...` |
| `stops_decoration` | function | `src/pv_inline.c:352` | `static int stops_decoration(const lxb_dom_node_t *p, const css_style *cs,                        ...` |
| `subtree_has_own_text` | function | `src/pv_inline.c:517` | `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                    ...` |
| `walk` | function | `src/pv_inline.c:1321` | `* far on this walk (they are all inside this element). */                          /* The innermo...` |
| `pv_links_add` | function | `src/pv_links.c:41` | `int pv_links_add(pv_links *l, dom_node_id node, int32_t href)` |
| `pv_links_clear` | function | `src/pv_links.c:16` | `void pv_links_clear(pv_links *l)` |
| `pv_links_copy` | function | `src/pv_links.c:60` | `int pv_links_copy(pv_links *dst, const pv_links *src)` |
| `pv_links_find` | function | `src/pv_links.c:54` | `const char *pv_links_find(const pv_links *l, dom_node_id node)` |
| `pv_links_href` | function | `src/pv_links.c:24` | `int pv_links_href(pv_links *l, const char *href, size_t len)` |
| `URL` | function | `src/pv_live.c:1089` | `* path resolves it against the page URL (ln_resolve). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);` |
| `_POSIX_C_SOURCE` | macro | `src/pv_live.c:5` | `#define _POSIX_C_SOURCE` |
| `block` | function | `src/pv_live.c:1392` | `* block (Gecko): it never resolves as its own block here. */ if (!br_oof) (void)oof_line_step(&oofl, 0...` |
| `block_id` | function | `src/pv_live.c:946` | `* box block_id (spec/float.md §7d, slashdot rail): without an * anchor the layout layer cannot position it and it...` |
| `build_tree` | function | `src/pv_live.c:42` | `static pv_status build_tree(const hp_document *doc, int js_enabled, int reader,                  ...` |
| `content` | function | `src/pv_live.c:1159` | `* gate is the SAME as for elements with content (is_block_like + * css_has_boxdeco): whether a box exists is decided...` |
| `control` | function | `src/pv_live.c:479` | `* caret_color tints the caret of the focused control (2026-07-10). */ pv_set_text_ext(v, &ctl_ext);` |
| `downstream` | function | `src/pv_live.c:833` | `* downstream (rp_evaluate rejects it). A bare <img> * with nothing to show keeps the old skip. */ const css_style...` |
| `engine` | function | `src/pv_live.c:1749` | `* layout engine (contiguous item gather) drops every cell onto its own row and          * a 2-col...` |
| `flow` | function | `src/pv_live.c:1616` | `* it is removed from flow (CSS 2.1 9.7), so neither a block change nor * a pending break may flush the band through...` |
| `height` | function | `src/pv_live.c:760` | `* times its height (jkanime's donghuas/ovas panes). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);` |
| `inside` | function | `src/pv_live.c:159` | `* page inside (the top one collapses with the first child's margin), so a * margin-only body stays box-less. */...` |
| `it` | function | `src/pv_live.c:801` | `* pipeline never fetches it (render_doc/the painter look the frame up). */ int fr = snprintf(frame_src, sizeof...` |
| `line` | function | `src/pv_live.c:1758` | `* to paint an empty line (Wikipedia: 412 such runs = ~11000px of blank page);` |
| `oof_line` | struct | `src/pv_live.c:14` | `` |
| `oof_line_step` | function | `src/pv_live.c:17` | `static int oof_line_step(oof_line *o, int oof, int *pending_break, const lxb_dom_node_t **prev_bl...` |
| `pending` | type_alias | `src/pv_live.c:14` | `typedef struct oof_line { int in, pending;` |
| `pv_build_live` | function | `src/pv_live.c:31` | `pv_status pv_build_live(const hp_document *doc, int js_enabled, int reader,                      ...` |
| `px` | function | `src/pv_live.c:674` | `* the viewBox extent for intrinsic px (slashdot social-icon balloon). */                 if (iw <...` |
| `url` | function | `src/pv_live.c:67` | `* fetches and drops url()/@-rules). A NULL sheet is treated as empty by the css * module, so OOM here degrades to...` |
| `would` | function | `src/pv_live.c:1569` | `* one its text would (bg), like the element's own text. */ pv_set_bgcolor(v, bg);` |
| `_POSIX_C_SOURCE` | macro | `src/pv_media.c:6` | `#define _POSIX_C_SOURCE` |
| `acquire_page_sheet` | function | `src/pv_media.c:271` | `shc_sheet *acquire_page_sheet(lxb_dom_node_t *root, const char *extern_css,                      ...` |
| `ascii_ieq` | function | `src/pv_media.c:317` | `static int ascii_ieq(const char *s, const char *lit)` |
| `attr_dup` | function | `src/pv_media.c:329` | `char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen)` |
| `attributes` | function | `src/pv_media.c:224` | `* carries those attributes (spec/css.md, "Root matcher"). */ int root_els_match(void *ctx, const ...` |
| `classify_input` | function | `src/pv_media.c:411` | `pv_input_type classify_input(const char *type)` |
| `collect_text` | function | `src/pv_media.c:387` | `char *collect_text(const lxb_dom_node_t *el)` |
| `dimensions` | function | `src/pv_media.c:156` | `* viewport dimensions (data: inline detection, <picture> <source> scanning). */ void srcset_first...` |
| `find_body` | function | `src/pv_media.c:188` | `lxb_dom_node_t *find_body(lxb_dom_node_t *root)` |
| `find_root_els` | function | `src/pv_media.c:195` | `pv_root_els find_root_els(lxb_dom_node_t *root)` |
| `form_for` | function | `src/pv_media.c:358` | `int form_for(const form_table *ft, const lxb_dom_node_t *n,                     const lxb_dom_nod...` |
| `forms_add` | function | `src/pv_media.c:338` | `int forms_add(form_table *ft, const lxb_dom_node_t *node)` |
| `forms_free` | function | `src/pv_media.c:310` | `void forms_free(form_table *ft)` |
| `present` | function | `src/pv_media.c:15` | `* when no width descriptors are present (density-only or bare URLs). */ void srcset_best_url(cons...` |
| `root_style_dup` | function | `src/pv_media.c:208` | `char *root_style_dup(const pv_root_els *roots)` |
| `srcset_slot_width` | function | `src/pv_media.c:110` | `int srcset_slot_width(const lxb_char_t *sizes, size_t slen,                               int vie...` |
| `string` | function | `src/pv_media.c:235` | `* Returns a heap string (caller frees) or NULL when neither carries a class —  * NULL simply mean...` |
| `under_unrendered` | function | `src/pv_media.c:374` | `static int under_unrendered(const lxb_dom_node_t *n, const lxb_dom_node_t *el)` |
| `_POSIX_C_SOURCE` | macro | `src/pv_style.c:6` | `#define _POSIX_C_SOURCE` |
| `attr_type_is` | function | `src/pv_style.c:395` | `static int attr_type_is(const char *type, size_t tl, const char *want)` |
| `blockify_column_item` | function | `src/pv_style.c:463` | `static void blockify_column_item(lxb_dom_element_t *el, css_style *cs)` |
| `box_reg_id_ex` | function | `src/pv_style.c:866` | `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,                ...` |
| `builder` | function | `src/pv_style.c:1025` | `* unresolvable in this flat builder (no containing width in hand). box-sizing:border-box  * (the ...` |
| `cached_element_style` | function | `src/pv_style.c:706` | `css_style cached_element_style(lxb_dom_element_t *el, const css_sheet *sheet,                    ...` |
| `cached_element_style_ref` | function | `src/pv_style.c:589` | `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet,         ...` |
| `cached_pseudo_style` | function | `src/pv_style.c:936` | `css_style cached_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet,                     ...` |
| `clears_floats` | function | `src/pv_style.c:838` | `static int clears_floats(const css_style *cs)` |
| `column_stretches` | function | `src/pv_style.c:455` | `static int column_stretches(const css_style *cs)` |
| `contains_floats` | function | `src/pv_style.c:843` | `static int contains_floats(const lxb_dom_node_t *node, const css_style *cs,                      ...` |
| `css_replaced_h_fixed` | function | `src/pv_style.c:1007` | `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet,                          ...` |
| `css_to_fx_justify` | function | `src/pv_style.c:1054` | `int css_to_fx_justify(css_justify j)` |
| `css_width_declared` | function | `src/pv_style.c:390` | `static int css_width_declared(const css_style *cs)` |
| `inherited_text_color` | function | `src/pv_style.c:771` | `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet,                     ...` |
| `input_face` | function | `src/pv_style.c:402` | `static ua_face input_face(lxb_dom_element_t *el, lxb_tag_id_t t)` |
| `is_inline_container_style` | function | `src/pv_style.c:784` | `int is_inline_container_style(const css_style *cs)` |
| `none` | function | `src/pv_style.c:871` | `* inherited when it declares none (every hamburger bar and divider drawn as * a coloured empty box). A box cannot...` |
| `parent_is_author_container` | function | `src/pv_style.c:795` | `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet,               ...` |
| `pseudo_inline_box` | function | `src/pv_style.c:20` | `int pseudo_inline_box(const css_style *ps)` |
| `pseudo_is_block` | function | `src/pv_style.c:38` | `int pseudo_is_block(const css_style *ps)` |
| `pseudo_is_oof` | function | `src/pv_style.c:11` | `int pseudo_is_oof(const css_style *ps)` |
| `pseudo_key` | function | `src/pv_style.c:44` | `const void *pseudo_key(const lxb_dom_node_t *el, int which)` |
| `pv_apply_pres_hints` | function | `src/pv_style.c:310` | `static void pv_apply_pres_hints(lxb_dom_element_t *el, css_style *cs)` |
| `pv_cache_find` | function | `src/pv_style.c:134` | `static long pv_cache_find(const pv_style_cache *cache, const lxb_dom_node_t *node)` |
| `pv_cache_put` | function | `src/pv_style.c:154` | `static void pv_cache_put(pv_style_cache *cache, const lxb_dom_node_t *node,                      ...` |
| `pv_cache_reindex` | function | `src/pv_style.c:56` | `static void pv_cache_reindex(pv_style_cache *c)` |
| `pv_cached_font_px` | function | `src/pv_style.c:149` | `double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node)` |
| `pv_cell_table` | function | `src/pv_style.c:294` | `static lxb_dom_element_t *pv_cell_table(lxb_dom_element_t *el)` |
| `pv_cq_push` | function | `src/pv_style.c:227` | `static const cmq_container *pv_cq_push(pv_style_cache *cache, const lxb_dom_node_t *node,        ...` |
| `pv_hint_attr` | function | `src/pv_style.c:273` | `static const char *pv_hint_attr(void *ctx, const char *name, size_t *len)` |
| `pv_parent_element` | function | `src/pv_style.c:266` | `lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el)` |
| `pv_ptr_hash` | function | `src/pv_style.c:48` | `static size_t pv_ptr_hash(const void *p)` |
| `pv_resolve_block_sizes` | function | `src/pv_style.c:507` | `static pv_def_h pv_resolve_block_sizes(css_style *cs, pv_def_h in)` |
| `pv_style_cache_free` | function | `src/pv_style.c:88` | `void pv_style_cache_free(pv_style_cache *c)` |
| `pv_style_cache_init` | function | `src/pv_style.c:66` | `int pv_style_cache_init(pv_style_cache *c)` |
| `pv_style_cache_reserve` | function | `src/pv_style.c:109` | `void pv_style_cache_reserve(pv_style_cache *c, size_t n)` |
| `pv_var_push` | function | `src/pv_style.c:204` | `static const cvr_chain *pv_var_push(pv_style_cache *cache, cvr_table *own,                       ...` |
| `px_or_0` | function | `src/pv_style.c:968` | `static int px_or_0(int v)` |
| `settle_current_color` | function | `src/pv_style.c:826` | `static void settle_current_color(pv_box_def *d, const lxb_dom_node_t *node,                      ...` |
| `size` | function | `src/pv_style.c:978` | `* viewBox natural size (~100px) instead of the CSS 40px, blowing up flex rows. */ void apply_css_...` |
| `subtree_is_oof` | function | `src/pv_style.c:956` | `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet,                           pv...` |
| `ua_control_box` | function | `src/pv_style.c:420` | `static void ua_control_box(css_style *cs, ua_face face)` |
| `ua_face` | enum | `src/pv_style.c:400` | `` |
| `ua_fieldset` | function | `src/pv_style.c:482` | `static void ua_fieldset(css_style *cs, double font)` |
| `SVM_MAX_DEFS` | macro | `src/pv_svg_markup.c:60` | `#define SVM_MAX_DEFS` |
| `pv_svg_markup` | function | `src/pv_svg_markup.c:182` | `char *pv_svg_markup(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache,      ...` |
| `svm_buf` | struct | `src/pv_svg_markup.c:16` | `` |
| `svm_by_id` | function | `src/pv_svg_markup.c:145` | `static const lxb_dom_node_t *svm_by_id(const lxb_dom_node_t *root, const lxb_char_t *id, size_t n)` |
| `svm_escaped` | function | `src/pv_svg_markup.c:41` | `static void svm_escaped(svm_buf *o, const lxb_char_t *s, size_t n, int attr)` |
| `svm_foreign_defs` | function | `src/pv_svg_markup.c:158` | `static void svm_foreign_defs(svm_buf *o, const lxb_dom_node_t *svg, const css_sheet *sheet,      ...` |
| `svm_href_id` | function | `src/pv_svg_markup.c:129` | `static const lxb_char_t *svm_href_id(lxb_dom_element_t *el, size_t *n)` |
| `svm_next` | function | `src/pv_svg_markup.c:139` | `static const lxb_dom_node_t *svm_next(const lxb_dom_node_t *n, const lxb_dom_node_t *root)` |
| `svm_node` | function | `src/pv_svg_markup.c:74` | `static void svm_node(svm_buf *o, const lxb_dom_node_t *n, int root, int depth,                   ...` |
| `svm_paint` | function | `src/pv_svg_markup.c:62` | `static void svm_paint(svm_buf *o, const char *name, int v)` |
| `svm_put` | function | `src/pv_svg_markup.c:22` | `static void svm_put(svm_buf *o, const char *s, size_t n)` |
| `svm_puts` | function | `src/pv_svg_markup.c:38` | `static void svm_puts(svm_buf *o, const char *s)` |
| `place` | function | `src/render_doc.c:257` | `* judges it under the exact same policy an <img> already goes through: a data: * URI is judged in place (never...` |
| `rd_at` | function | `src/render_doc.c:815` | `const rd_block *rd_at(const rd_doc *d, size_t i)` |
| `rd_block_heading_level` | function | `src/render_doc.c:852` | `int rd_block_heading_level(const rd_block *b)` |
| `rd_block_tag` | function | `src/render_doc.c:863` | `const char *rd_block_tag(const rd_block *b)` |
| `rd_box_at` | function | `src/render_doc.c:824` | `const pv_box_def *rd_box_at(const rd_doc *d, size_t i)` |
| `rd_box_count` | function | `src/render_doc.c:820` | `size_t rd_box_count(const rd_doc *d)` |
| `rd_build` | function | `src/render_doc.c:313` | `rd_status rd_build(const pv_view *view, rdp_caps caps,                    const char *top_level_u...` |
| `rd_canvas_find` | function | `src/render_doc.c:802` | `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href)` |
| `rd_cont_at` | function | `src/render_doc.c:833` | `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i)` |
| `rd_cont_count` | function | `src/render_doc.c:829` | `size_t rd_cont_count(const rd_doc *d)` |
| `rd_copy_font` | function | `src/render_doc.c:217` | `static int rd_copy_font(rd_block *lb, const pv_run *r)` |
| `rd_count` | function | `src/render_doc.c:811` | `size_t rd_count(const rd_doc *d)` |
| `rd_free` | function | `src/render_doc.c:784` | `void rd_free(rd_doc *d)` |
| `rd_image_fail_label` | function | `src/render_doc.c:929` | `const char *rd_image_fail_label(img_fail_reason reason)` |
| `rd_image_label` | function | `src/render_doc.c:918` | `const char *rd_image_label(rdp_img_decision d)` |
| `rd_input_invisible` | function | `src/render_doc.c:914` | `int rd_input_invisible(int input_type)` |
| `rd_input_label` | function | `src/render_doc.c:894` | `const char *rd_input_label(int input_type)` |
| `rd_kind_name` | function | `src/render_doc.c:838` | `const char *rd_kind_name(rd_kind k)` |
| `rd_link_of` | function | `src/render_doc.c:807` | `const char *rd_link_of(const rd_doc *d, dom_node_id node)` |
| `rd_push` | function | `src/render_doc.c:60` | `static int rd_push(rd_doc *d, rd_kind kind, int heading_level, int block_break,                  ...` |
| `rd_push_input` | function | `src/render_doc.c:229` | `static int rd_push_input(rd_doc *d, int block_break, const pv_run *r)` |
| `resolve_image_decision` | function | `src/render_doc.c:267` | `static rdp_img_decision resolve_image_decision(rdp_caps caps, const char *top_level_url,         ...` |
| `too` | function | `src/render_doc.c:301` | `* that would not fit is cleared too (never truncated-and-fetched). */ static void gate_box_image_...` |
| `unset` | function | `src/render_doc.c:746` | `* background paints as if unset (no border/box-shadow-style * "broken image" placeholder) -- it is decoration, not...` |
| `utf8_sanitized_dup` | function | `src/render_doc.c:28` | `static char *utf8_sanitized_dup(const char *s)` |
| `rdp_caps_safe` | function | `src/render_policy.c:17` | `rdp_caps rdp_caps_safe(void)` |
| `rdp_image_decision` | function | `src/render_policy.c:28` | `rdp_img_decision rdp_image_decision(rdp_caps caps,                                     const char...` |
| `rdp_images_warning` | function | `src/render_policy.c:71` | `const char *rdp_images_warning(void)` |
| `rdp_img_reason` | function | `src/render_policy.c:60` | `const char *rdp_img_reason(rdp_img_decision d)` |
| `rdp_is_tracking_pixel` | function | `src/render_policy.c:22` | `int rdp_is_tracking_pixel(int w, int h)` |
| `_POSIX_C_SOURCE` | macro | `src/renderer.c:7` | `#define _POSIX_C_SOURCE` |
| `child_render` | function | `src/renderer.c:25` | `static void child_render(int wfd, const char *html, size_t len)` |
| `rd_render_html` | function | `src/renderer.c:70` | `rd_status rd_render_html(const char *html, size_t len, rd_result *out)` |
| `rd_result_free` | function | `src/renderer.c:120` | `void rd_result_free(rd_result *out)` |
| `read_field` | function | `src/renderer.c:53` | `static int read_field(int fd, char **out, size_t *out_len)` |
| `write_full` | function | `src/renderer.c:40` | `&& write_full(wfd, &tl, sizeof tl) == 0 && (tl == 0 \|\| write_full(wfd, title, tl) == 0) && write_full(wfd, &xl...` |
| `ACCEPT_DOC` | macro | `src/req_meta.c:9` | `#define ACCEPT_DOC` |
| `ACCEPT_FONT` | macro | `src/req_meta.c:11` | `#define ACCEPT_FONT` |
| `ACCEPT_IMAGE` | macro | `src/req_meta.c:10` | `#define ACCEPT_IMAGE` |
| `ACCEPT_MEDIA` | macro | `src/req_meta.c:12` | `#define ACCEPT_MEDIA` |
| `attr_of` | function | `src/req_meta.c:220` | `static int attr_of(const char *p, const char *e, const char *name, const char **v, size_t *vn)` |
| `authority_of` | function | `src/req_meta.c:44` | `static int authority_of(const char *url, const char **scheme, const char **a, const char **b)` |
| `dest_row` | struct | `src/req_meta.c:14` | `` |
| `full_url` | function | `src/req_meta.c:127` | `static int full_url(const char *initiator, const char *oi, char *out, size_t cap)` |
| `origin_is_overlay` | function | `src/req_meta.c:108` | `static int origin_is_overlay(const char *origin)` |
| `origin_only` | function | `src/req_meta.c:117` | `static int origin_only(const char *oi, char *out, size_t cap)` |
| `rp_token` | function | `src/req_meta.c:182` | `static rqm_rpolicy rp_token(const char *s, size_t n)` |
| `rqm_accept` | function | `src/req_meta.c:36` | `const char *rqm_accept(rqm_dest d)` |
| `rqm_dest_line` | function | `src/req_meta.c:40` | `const char *rqm_dest_line(rqm_dest d)` |
| `rqm_dest_token` | function | `src/req_meta.c:37` | `const char *rqm_dest_token(rqm_dest d)` |
| `rqm_get_ask` | function | `src/req_meta.c:317` | `rqm_ask rqm_get_ask(void)` |
| `rqm_is_navigation` | function | `src/req_meta.c:41` | `int rqm_is_navigation(rqm_dest d)` |
| `rqm_mode` | function | `src/req_meta.c:38` | `const char *rqm_mode(rqm_dest d)` |
| `rqm_origin` | function | `src/req_meta.c:282` | `int rqm_origin(const char *initiator, const char *target, rqm_dest d, const char *method,        ...` |
| `rqm_origin_of` | function | `src/req_meta.c:61` | `int rqm_origin_of(const char *url, char *out, size_t cap)` |
| `rqm_priority` | function | `src/req_meta.c:39` | `const char *rqm_priority(rqm_dest d)` |
| `rqm_referer` | function | `src/req_meta.c:170` | `int rqm_referer(const char *initiator, const char *target, int share, char *out, size_t cap)` |
| `rqm_referer_policy` | function | `src/req_meta.c:143` | `int rqm_referer_policy(const char *initiator, const char *target, int share, rqm_rpolicy p,      ...` |
| `rqm_rp_from_html` | function | `src/req_meta.c:251` | `rqm_rpolicy rqm_rp_from_html(const char *html, size_t n)` |
| `rqm_rp_meta` | function | `src/req_meta.c:204` | `rqm_rpolicy rqm_rp_meta(const char *s, size_t n)` |
| `rqm_rp_parse` | function | `src/req_meta.c:190` | `rqm_rpolicy rqm_rp_parse(const char *s, size_t n)` |
| `rqm_set_ask` | function | `src/req_meta.c:316` | `rqm_ask rqm_set_ask(rqm_ask a)` |
| `rqm_site_of` | function | `src/req_meta.c:86` | `rqm_site rqm_site_of(const char *initiator, const char *target)` |
| `rqm_site_token` | function | `src/req_meta.c:97` | `const char *rqm_site_token(rqm_site s)` |
| `rqm_take_dest` | function | `src/req_meta.c:302` | `const char *rqm_take_dest(const char *block, rqm_dest *d)` |
| `ws_char` | function | `src/req_meta.c:179` | `static int ws_char(char c)` |
| `RP_MAX_HOST` | macro | `src/request_policy.c:17` | `#define RP_MAX_HOST` |
| `RP_MAX_LABELS` | macro | `src/request_policy.c:18` | `#define RP_MAX_LABELS` |
| `ci_starts_with` | function | `src/request_policy.c:26` | `static int ci_starts_with(const char *s, const char *prefix)` |
| `hdr_forbidden` | function | `src/request_policy.c:184` | `static int hdr_forbidden(const char *n, size_t len)` |
| `hdr_lower` | function | `src/request_policy.c:162` | `static int hdr_lower(int c)` |
| `hdr_name_has_prefix` | function | `src/request_policy.c:171` | `static int hdr_name_has_prefix(const char *a, size_t alen, const char *lit)` |
| `hdr_name_ieq` | function | `src/request_policy.c:164` | `static int hdr_name_ieq(const char *a, size_t alen, const char *lit)` |
| `hdr_token_char` | function | `src/request_policy.c:178` | `static int hdr_token_char(unsigned char c)` |
| `lower` | function | `src/request_policy.c:22` | `static char lower(char c)` |
| `psl_cmp` | function | `src/request_policy.c:36` | `static int psl_cmp(const void *key, const void *elem)` |
| `psl_in` | function | `src/request_policy.c:40` | `static int psl_in(const char *const *arr, size_t n, const char *key)` |
| `public_suffix_labels` | function | `src/request_policy.c:48` | `static size_t public_suffix_labels(const char *host, const size_t *off, size_t n)` |
| `rp_evaluate` | function | `src/request_policy.c:143` | `rp_decision rp_evaluate(const char *top_level_url, const char *request_url)` |
| `rp_host_of` | function | `src/request_policy.c:76` | `int rp_host_of(const char *url, char *out, size_t out_size)` |
| `rp_same_site` | function | `src/request_policy.c:134` | `int rp_same_site(const char *top_level_url, const char *request_url)` |
| `rp_sanitize_request_headers` | function | `src/request_policy.c:197` | `int rp_sanitize_request_headers(const char *raw, char *out, size_t cap)` |
| `rp_site_of` | function | `src/request_policy.c:102` | `int rp_site_of(const char *host, char *out, size_t out_size)` |
| `clamp_coord` | function | `src/scroll_req.c:10` | `static int32_t clamp_coord(double v)` |
| `clamp_count` | function | `src/scroll_req.c:17` | `static int32_t clamp_count(size_t n)` |
| `coord_ok` | function | `src/scroll_req.c:33` | `static int coord_ok(int32_t v)` |
| `element_scroll` | function | `src/scroll_req.c:60` | `static double element_scroll(int block, double cur, double h, double pt, double pb,              ...` |
| `srq_decode` | function | `src/scroll_req.c:37` | `int srq_decode(const int32_t in[SRQ_WIRE_N], size_t max_handles, srq_req *out)` |
| `srq_encode` | function | `src/scroll_req.c:21` | `void srq_encode(const srq_req *r, int32_t out[SRQ_WIRE_N])` |
| `srq_smooth` | function | `src/scroll_req.c:110` | `int srq_smooth(const srq_req *r, int root_smooth)` |
| `srq_target` | function | `src/scroll_req.c:80` | `int srq_target(const srq_req *r, const srq_view *v, double el_top, double el_bottom,             ...` |
| `SF_GUARD_HOST_MAX` | macro | `src/secure_fetch.c:532` | `#define SF_GUARD_HOST_MAX` |
| `SF_RCACHE_SLOTS` | macro | `src/secure_fetch.c:1366` | `#define SF_RCACHE_SLOTS` |
| `SF_RCACHE_TTL_S` | macro | `src/secure_fetch.c:1367` | `#define SF_RCACHE_TTL_S` |
| `_POSIX_C_SOURCE` | macro | `src/secure_fetch.c:12` | `#define _POSIX_C_SOURCE` |
| `add_header` | function | `src/secure_fetch.c:933` | `static int add_header(struct curl_slist **h, const char *line)` |
| `add_header_kv` | function | `src/secure_fetch.c:947` | `static int add_header_kv(struct curl_slist **h, const char *name, const char *value)` |
| `body_sink` | struct | `src/secure_fetch.c:509` | `` |
| `ci_index` | function | `src/secure_fetch.c:63` | `static long ci_index(const char *haystack, const char *needle)` |
| `ci_starts_with` | function | `src/secure_fetch.c:51` | `static int ci_starts_with(const char *haystack, const char *prefix)` |
| `configuration` | function | `src/secure_fetch.c:1242` | `* configuration (version, curves, ciphers, verification) matches, and sf_enforce_policy still * runs on the live...` |
| `copy_bounded` | function | `src/secure_fetch.c:569` | `static void copy_bounded(char *dst, size_t dstsz, const char *src)` |
| `copy_checked` | function | `src/secure_fetch.c:358` | `static int copy_checked(char *dst, size_t dstsz, const char *src)` |
| `database` | function | `src/secure_fetch.c:584` | `* NID in the OBJ database (OBJ_sn2nid returns 0 on OpenSSL 3.6), so the * NID path below reports every PQ-hybrid...` |
| `fetch_ctx` | struct | `src/secure_fetch.c:534` | `` |
| `get_negotiated_group_name` | function | `src/secure_fetch.c:580` | `static const char *get_negotiated_group_name(SSL *ssl)` |
| `group` | function | `src/secure_fetch.c:598` | `* group (for both TLS 1.2 ECDHE and TLS 1.3). */ nid = SSL_get_shared_group(ssl, 0);` |
| `header_cb` | function | `src/secure_fetch.c:649` | `static size_t header_cb(char *buffer, size_t size, size_t nitems, void *userdata)` |
| `header_value_clean` | function | `src/secure_fetch.c:264` | `static int header_value_clean(const char *s)` |
| `inspect_chain` | function | `src/secure_fetch.c:748` | `static int inspect_chain(SSL *ssl, sf_chain_info *info, char *sigbuf, size_t sigbuf_len)` |
| `list` | function | `src/secure_fetch.c:1047` | `* group list (a test forcing a classical KE) is honoured. */ curl_easy_setopt(curl, CURLOPT_SSL_EC_CURVES...` |
| `module` | function | `src/secure_fetch.c:432` | `* pure url module (DRY);` |
| `name_is_pq_sig` | function | `src/secure_fetch.c:738` | `static int name_is_pq_sig(int pknid)` |
| `progress` | function | `src/secure_fetch.c:518` | `* transfer is in progress (via CURLINFO_TLS_SSL_PTR);` |
| `rcache_put_ram` | function | `src/secure_fetch.c:1399` | `static int rcache_put_ram(const char *from, const char *to, time_t now)` |
| `redirect` | function | `src/secure_fetch.c:1096` | `* redirect (CURLOPT_UNRESTRICTED_AUTH is 0), so credentials never leak to a      * different orig...` |
| `refused` | function | `src/secure_fetch.c:806` | `* a private peer is then refused (fail closed). */ static void sf_guard_init(fetch_ctx *ctx, cons...` |
| `sf_accept_encoding` | function | `src/secure_fetch.c:941` | `static const char *sf_accept_encoding(void)` |
| `sf_accept_language_or_default` | function | `src/secure_fetch.c:274` | `const char *sf_accept_language_or_default(const char *lang)` |
| `sf_add_request_meta` | function | `src/secure_fetch.c:956` | `static int sf_add_request_meta(struct curl_slist **hdrs, const char *url, const sf_config *local,...` |
| `sf_attempt_get` | function | `src/secure_fetch.c:1721` | `static sf_status sf_attempt_get(const char *url, const sf_config *cfg, sf_response *out,         ...` |
| `sf_attempt_post` | function | `src/secure_fetch.c:1727` | `static sf_status sf_attempt_post(const char *url, const sf_config *cfg, sf_response *out,        ...` |
| `sf_check_chain_policy` | function | `src/secure_fetch.c:317` | `sf_status sf_check_chain_policy(const sf_chain_info *chain, sf_policy policy)` |
| `sf_check_group_is_pq` | function | `src/secure_fetch.c:308` | `sf_status sf_check_group_is_pq(const char *negotiated_group)` |
| `sf_check_tls_version` | function | `src/secure_fetch.c:303` | `sf_status sf_check_tls_version(const char *negotiated_version)` |
| `sf_ci_prefix` | function | `src/secure_fetch.c:439` | `static int sf_ci_prefix(const char *s, const char *p)` |
| `sf_config_default` | function | `src/secure_fetch.c:233` | `sf_config sf_config_default(void)` |
| `sf_cookie_header_for` | function | `src/secure_fetch.c:183` | `size_t sf_cookie_header_for(const char *url, char *out, size_t outsz)` |
| `sf_cookie_line_matches` | function | `src/secure_fetch.c:113` | `int sf_cookie_line_matches(const char *line, const char *host, const char *path,                 ...` |
| `sf_cookie_put` | function | `src/secure_fetch.c:212` | `void sf_cookie_put(const char *url, const char *namevalue)` |
| `sf_document_url` | function | `src/secure_fetch.c:374` | `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap)` |
| `sf_downgrade_of` | function | `src/secure_fetch.c:1712` | `static int sf_downgrade_of(sf_policy p)` |
| `sf_enforce_policy` | function | `src/secure_fetch.c:327` | `sf_status sf_enforce_policy(const char *tls_version, const char *group,                          ...` |
| `sf_fallback_policy` | function | `src/secure_fetch.c:1691` | `int sf_fallback_policy(sf_status failed, sf_policy tried, int allowlisted, sf_policy *next)` |
| `sf_get` | function | `src/secure_fetch.c:1346` | `sf_status sf_get(const char *url, const sf_config *cfg, sf_response *out)` |
| `sf_get_follow` | function | `src/secure_fetch.c:1457` | `sf_status sf_get_follow(const char *url, const sf_config *cfg, sf_response *out,                 ...` |
| `sf_get_follow_navigable` | function | `src/secure_fetch.c:1754` | `sf_status sf_get_follow_navigable(const char *url, sf_config *cfg, sf_response *out,             ...` |
| `sf_global_init` | function | `src/secure_fetch.c:92` | `void sf_global_init(void)` |
| `sf_guard_opensocket` | function | `src/secure_fetch.c:833` | `static curl_socket_t sf_guard_opensocket(void *clientp, curlsocktype purpose,                    ...` |
| `sf_guard_prereq` | function | `src/secure_fetch.c:860` | `static int sf_guard_prereq(void *clientp, char *conn_primary_ip, char *conn_local_ip,            ...` |
| `sf_header_value` | function | `src/secure_fetch.c:387` | `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz)` |
| `sf_impersonate_kex_groups` | function | `src/secure_fetch.c:278` | `const char *sf_impersonate_kex_groups(void)` |
| `sf_impersonate_tls13_ciphers` | function | `src/secure_fetch.c:279` | `const char *sf_impersonate_tls13_ciphers(void)` |
| `sf_is_redirect_code` | function | `src/secure_fetch.c:367` | `int sf_is_redirect_code(long http_code)` |
| `sf_may_resend` | function | `src/secure_fetch.c:1687` | `int sf_may_resend(int idempotent, int request_sent)` |
| `sf_navigable` | function | `src/secure_fetch.c:1732` | `static sf_status sf_navigable(sf_attempt_fn attempt, int idempotent, const char *url,            ...` |
| `sf_parse_location_header` | function | `src/secure_fetch.c:409` | `sf_status sf_parse_location_header(const char *header_line, char *out, size_t outsz)` |
| `sf_perform` | function | `src/secure_fetch.c:1337` | `static sf_status sf_perform(const char *url, const sf_config *cfg, sf_response *out,             ...` |
| `sf_perform_once` | function | `src/secure_fetch.c:1153` | `static sf_status sf_perform_once(const char *url, const sf_config *cfg, sf_response *out,        ...` |
| `sf_post` | function | `src/secure_fetch.c:1350` | `sf_status sf_post(const char *url, const sf_config *cfg,                   const void *body, size...` |
| `sf_post_navigable` | function | `src/secure_fetch.c:1759` | `sf_status sf_post_navigable(const char *url, sf_config *cfg, const void *body,                   ...` |
| `sf_rcache_clear` | function | `src/secure_fetch.c:1380` | `void sf_rcache_clear(void)` |
| `sf_rcache_entry` | struct | `src/secure_fetch.c:1369` | `` |
| `sf_rcache_get` | function | `src/secure_fetch.c:1428` | `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap)` |
| `sf_rcache_put` | function | `src/secure_fetch.c:1418` | `int sf_rcache_put(const char *from, const char *to, time_t now)` |
| `sf_rcache_set_backing` | function | `src/secure_fetch.c:1391` | `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx)` |
| `sf_resolve_redirect` | function | `src/secure_fetch.c:427` | `sf_status sf_resolve_redirect(const char *base_url, const char *location,                        ...` |
| `sf_response_free` | function | `src/secure_fetch.c:479` | `void sf_response_free(sf_response *resp)` |
| `sf_setup_handle` | function | `src/secure_fetch.c:1011` | `static sf_status sf_setup_handle(CURL *curl, const char *url, const sf_config *local,            ...` |
| `sf_share_lock` | function | `src/secure_fetch.c:79` | `static void sf_share_lock(CURL *handle, curl_lock_data data,                           curl_lock_...` |
| `sf_share_unlock` | function | `src/secure_fetch.c:85` | `static void sf_share_unlock(CURL *handle, curl_lock_data data, void *userptr)` |
| `sf_ssl_ctx_cb` | function | `src/secure_fetch.c:993` | `static CURLcode sf_ssl_ctx_cb(CURL *curl, void *sslctx, void *userdata)` |
| `sf_trace_headers` | function | `src/secure_fetch.c:981` | `static int sf_trace_headers(CURL *h, curl_infotype type, char *data, size_t size, void *u)` |
| `sf_url_host_path` | function | `src/secure_fetch.c:168` | `static int sf_url_host_path(const char *url, char *host, size_t hostsz,                          ...` |
| `sf_url_is_http` | function | `src/secure_fetch.c:291` | `static int sf_url_is_http(const char *url)` |
| `sf_user_agent_or_default` | function | `src/secure_fetch.c:270` | `const char *sf_user_agent_or_default(const char *ua)` |
| `sf_validate_url` | function | `src/secure_fetch.c:283` | `sf_status sf_validate_url(const char *url)` |
| `sf_ws` | struct | `src/secure_fetch.c:1537` | `` |
| `sf_ws_close` | function | `src/secure_fetch.c:1676` | `void sf_ws_close(sf_ws *ws)` |
| `sf_ws_fd` | function | `src/secure_fetch.c:1669` | `int sf_ws_fd(const sf_ws *ws)` |
| `sf_ws_open` | function | `src/secure_fetch.c:1565` | `sf_status sf_ws_open(const char *url, const sf_config *cfg, sf_ws **out)` |
| `sf_ws_recv` | function | `src/secure_fetch.c:1647` | `sf_status sf_ws_recv(sf_ws *ws, void *buf, size_t cap, size_t *got, int *flags, size_t *left)` |
| `sf_ws_send` | function | `src/secure_fetch.c:1624` | `sf_status sf_ws_send(sf_ws *ws, const void *data, size_t len, int binary)` |
| `sf_ws_url_check` | function | `src/secure_fetch.c:1544` | `sf_status sf_ws_url_check(const char *url)` |
| `sink` | type_alias | `src/secure_fetch.c:533` | `typedef struct fetch_ctx { body_sink sink;` |
| `this` | function | `src/secure_fetch.c:630` | `* We must NOT hardcode this (e.g., to "X25519"), as it breaks the checks. * PQ for groups that are not X25519 and...` |
| `tls_capture` | struct | `src/secure_fetch.c:522` | `` |
| `tls_capture_from_ssl` | function | `src/secure_fetch.c:623` | `static void tls_capture_from_ssl(tls_capture *cap, SSL *ssl)` |
| `tls_capture_try` | function | `src/secure_fetch.c:613` | `static void tls_capture_try(tls_capture *cap)` |
| `write_cb` | function | `src/secure_fetch.c:706` | `static size_t write_cb(char *ptr, size_t size, size_t nmemb, void *userdata)` |
| `ws_free` | function | `src/secure_fetch.c:1556` | `static void ws_free(sf_ws *ws)` |
| `ws_ssl_info_cb` | function | `src/secure_fetch.c:1529` | `static void ws_ssl_info_cb(const SSL *ssl, int where, int ret)` |
| `FAIL` | macro | `src/sel_syntax.c:9` | `#define FAIL` |
| `attribute` | function | `src/sel_syntax.c:139` | `static size_t attribute(const sx_in *in, size_t p)` |
| `balanced` | function | `src/sel_syntax.c:86` | `static size_t balanced(sx_in *in, size_t p, bool *nonempty)` |
| `complex_sel` | function | `src/sel_syntax.c:207` | `static size_t complex_sel(sx_in *in, size_t p, bool relative)` |
| `compound` | function | `src/sel_syntax.c:182` | `static size_t compound(sx_in *in, size_t p)` |
| `ends_compound` | function | `src/sel_syntax.c:175` | `static bool ends_compound(const sx_in *in, size_t p)` |
| `escape` | function | `src/sel_syntax.c:37` | `static size_t escape(const sx_in *in, size_t p)` |
| `ident` | function | `src/sel_syntax.c:56` | `static size_t ident(const sx_in *in, size_t p)` |
| `is_hex` | function | `src/sel_syntax.c:14` | `static bool is_hex(unsigned char c)` |
| `is_ws` | function | `src/sel_syntax.c:13` | `static bool is_ws(unsigned char c)` |
| `list` | function | `src/sel_syntax.c:227` | `static size_t list(sx_in *in, size_t p, bool nested, bool relative)` |
| `name_ch` | function | `src/sel_syntax.c:20` | `static bool name_ch(unsigned char c)` |
| `name_is` | function | `src/sel_syntax.c:106` | `static bool name_is(const sx_in *in, size_t a, size_t b, const char *w)` |
| `name_start` | function | `src/sel_syntax.c:17` | `static bool name_start(unsigned char c)` |
| `pseudo` | function | `src/sel_syntax.c:116` | `static size_t pseudo(sx_in *in, size_t p)` |
| `skip_ws` | function | `src/sel_syntax.c:23` | `static size_t skip_ws(const sx_in *in, size_t p)` |
| `starts_escape` | function | `src/sel_syntax.c:51` | `static bool starts_escape(const sx_in *in, size_t p)` |
| `string` | function | `src/sel_syntax.c:73` | `static size_t string(const sx_in *in, size_t p)` |
| `sx_in` | struct | `src/sel_syntax.c:11` | `` |
| `sx_valid` | function | `src/sel_syntax.c:237` | `int sx_valid(const char *s, size_t n)` |
| `CTL_GAP` | macro | `src/settings_page.c:22` | `#define CTL_GAP` |
| `CTL_H` | macro | `src/settings_page.c:21` | `#define CTL_H` |

Next: [SYMBOLS_p19.md](SYMBOLS_p19.md)
