# API (page 23 of 28)
Previous: [API_p22.md](API_p22.md)

## src/profile.c
Depends on: `include/disk_store.h`, `include/profile.h`
- `join_path` (function) `src/profile.c:29` `static int join_path(const profile_ctx *ctx, const char *name,
                     char *out, si...`
- `keyfile_create` (function) `src/profile.c:36` `static profile_status keyfile_create(const char *dir, const char *path,
                         ...` -- #include <unistd.h> #include <openssl/crypto.h> #include <openssl/rand.h> #define PROFILE_KEYFILE_LEN (LS_SALT_LEN +...
- `profile_open` (function) `src/profile.c:59` `profile_status profile_open(profile_ctx *ctx, const char *dir)`
- `map_ds` (function) `src/profile.c:98` `static profile_status map_ds(ds_status ds)`
- `profile_load` (function) `src/profile.c:112` `profile_status profile_load(const profile_ctx *ctx, prefs_state *out)`
- `profile_save` (function) `src/profile.c:133` `profile_status profile_save(const profile_ctx *ctx, const prefs_state *p)`
- `profile_close` (function) `src/profile.c:149` `void profile_close(profile_ctx *ctx)`

## src/pv_canvas.c
Depends on: `include/freedom_config.h`, `include/page_view.h`
- `pv_canvas_add` (function) `src/pv_canvas.c:12` `pv_status pv_canvas_add(pv_view *v, int32_t node, uint32_t w, uint32_t h, const uint8_t *argb)`
- `pv_canvas_find` (function) `src/pv_canvas.c:37` `const pv_canvas *pv_canvas_find(const pv_view *v, int32_t node)`
- `pv_canvas_count` (function) `src/pv_canvas.c:43` `size_t pv_canvas_count(const pv_view *v)`
- `pv_canvas_at` (function) `src/pv_canvas.c:45` `const pv_canvas *pv_canvas_at(const pv_view *v, size_t i)`
- `pv_canvas_clear` (function) `src/pv_canvas.c:49` `void pv_canvas_clear(pv_view *v)`
- `pv_canvas_src_node` (function) `src/pv_canvas.c:58` `int32_t pv_canvas_src_node(const char *src)`

## src/pv_clear.c
Depends on: `src/page_view_internal.h`
- `block_already_open` (function) `src/pv_clear.c:11` `static int block_already_open(const pv_view *v, size_t k, const lxb_dom_node_t *const *by_id, siz...` -- Freedom - `clear` belongs to the element, not to each run in it (CSS 2.1 9.5.2, spec/float.md).
- `pv_clear_pass` (function) `src/pv_clear.c:23` `int pv_clear_pass(pv_view *v, const pv_node_map *map)`
- `node_within` (function) `src/pv_clear.c:45` `static int node_within(const lxb_dom_node_t *n, const lxb_dom_node_t *anc)`
- `pv_clear_gap_leave` (function) `src/pv_clear.c:51` `void pv_clear_gap_leave(pv_clear_gap *g, pv_view *v, const lxb_dom_node_t *n)`
- `pv_clear_gap_enter` (function) `src/pv_clear.c:69` `void pv_clear_gap_enter(pv_clear_gap *g, const pv_view *v, const lxb_dom_node_t *n, int clear)`

## src/pv_collapse.c
Depends on: `include/border_collapse.h`, `src/page_view_internal.h`
- `own_style` (function) `src/pv_collapse.c:23` `static css_style *own_style(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache)`
- `read_sides` (function) `src/pv_collapse.c:28` `static void read_sides(const css_style *cs, bcl_side out[4])`
- `write_sides` (function) `src/pv_collapse.c:43` `static void write_sides(css_style *cs, const bcl_side in[4])`
- `grow` (function) `src/pv_collapse.c:50` `static int grow(void **p, size_t *cap, size_t need, size_t size)`
- `keep_strip` (function) `src/pv_collapse.c:62` `static int keep_strip(table_grid *t, lxb_dom_element_t *el)`
- `add_row` (function) `src/pv_collapse.c:69` `static int add_row(table_grid *t, lxb_dom_element_t *row, const bcl_side group[4], const css_shee...` -- void *g = realloc(*p, nc * size); if (g == NULL) return 0; p = g; cap = nc; return 1; } static int...
- `add_group` (function) `src/pv_collapse.c:112` `static int add_group(table_grid *t, lxb_dom_node_t *g, const css_sheet *sheet, pv_style_cache *ca...`
- `collapse_table` (function) `src/pv_collapse.c:135` `static void collapse_table(lxb_dom_element_t *table, const css_sheet *sheet, pv_style_cache *cache)`
- `pv_collapse_pass` (function) `src/pv_collapse.c:169` `void pv_collapse_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache)`

## src/pv_cols.c
Depends on: `src/page_view_internal.h`
- `own_style` (function) `src/pv_cols.c:12` `static css_style *own_style(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache)`
- `width_of` (function) `src/pv_cols.c:17` `static col_width width_of(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache)`
- `add_cols` (function) `src/pv_cols.c:34` `static int add_cols(lxb_dom_node_t *n, col_width w, col_width *col, int at)`
- `side_px` (function) `src/pv_cols.c:41` `static int side_px(int v)`
- `give_width` (function) `src/pv_cols.c:43` `static void give_width(css_style *cs, col_width w)`
- `first_row` (function) `src/pv_cols.c:60` `static lxb_dom_node_t *first_row(lxb_dom_node_t *table, const css_sheet *sheet, pv_style_cache *c...`
- `pv_col_widths` (function) `src/pv_cols.c:76` `void pv_col_widths(lxb_dom_element_t *table, const css_sheet *sheet, pv_style_cache *cache)`

## src/pv_container.c
Depends on: `src/page_view_internal.h`
- `node_next` (function) `src/pv_container.c:14` `lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` -- pv_container — author flex/grid containers as structure: the builder helpers, the container registry and the per-run...
- `is_block_tag` (function) `src/pv_container.c:24` `int is_block_tag(lxb_tag_id_t t)`
- `is_block_like` (function) `src/pv_container.c:49` `int is_block_like(lxb_tag_id_t t, css_display display)` -- An element should be treated as block-like (eligible for box registration, hbox, float) when its CSS display...
- `resolves` (function) `src/pv_container.c:78` `* box_tree already resolves (R4/R8) had nothing to place -- every badge/close
 * button/tooltip w...`
- `is_block_like_style` (function) `src/pv_container.c:90` `int is_block_like_style(lxb_tag_id_t t, const css_style *cs)` -- is_block_like with the out-of-flow coercion applied.
- `generates_box` (function) `src/pv_container.c:94` `static int generates_box(lxb_tag_id_t t, css_display display)`
- `generates_box_style` (function) `src/pv_container.c:106` `int generates_box_style(lxb_tag_id_t t, const css_style *cs)` -- Form controls (input/select/textarea/button) are inline-block by default but can carry author CSS like...
- `causes_block_break` (function) `src/pv_container.c:113` `int causes_block_break(lxb_tag_id_t t, css_display display)` -- Returns 1 when the element should cause a block break (start a new line). display:inline-block and display:inline do...
- `pre_ancestor` (function) `src/pv_container.c:126` `int pre_ancestor(const lxb_dom_node_t *n)` -- True when an ancestor element of `n` (inclusive) is one whose UA style is * `white-space: pre` (HTML Rendering...
- `text_node_is_blank` (function) `src/pv_container.c:137` `int text_node_is_blank(const lxb_dom_node_t *c)`
- `ua_tag_of` (function) `src/pv_container.c:158` `bx_ua_tag ua_tag_of(lxb_tag_id_t t)` -- User-agent box identity of a block-level element, from its lexbor tag id.
- `heading_level` (function) `src/pv_container.c:180` `int heading_level(lxb_tag_id_t t)`
- `is_skipped_tag` (function) `src/pv_container.c:192` `static int is_skipped_tag(lxb_tag_id_t t)`
- `node_tag` (function) `src/pv_container.c:213` `lxb_tag_id_t node_tag(const lxb_dom_node_t *n)`
- `content` (function) `src/pv_container.c:218` `* a <noscript> ancestor also suppresses content (the script would run, so the * fallback is hidden);`
- `in_skipped_subtree` (function) `src/pv_container.c:221` `int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                     ...` -- Nonzero if any ancestor up to base is a non-rendered container.
- `color_attr` (function) `src/pv_container.c:240` `static int color_attr(lxb_dom_element_t *el, const char *name, size_t name_len)` -- A color-valued legacy attribute (e.g. <font color>, bgcolor) as a packed 0xRRGGBB, or -1.
- `font_color_attr` (function) `src/pv_container.c:257` `int font_color_attr(lxb_dom_element_t *el)`
- `item_space_before` (function) `src/pv_container.c:260` `static int item_space_before(const lxb_dom_node_t *item)`
- `item_ordinal` (function) `src/pv_container.c:275` `int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item)` -- Ordinal for a run of container `cid` whose direct-child item is `item` (NULL = * anonymous: every such run is its...
- `it` (function) `src/pv_container.c:298` `* it (they inherit in CSS). list_style drives the <li> marker (structural);`
- `pv_content_hidden` (function) `src/pv_container.c:302` `int pv_content_hidden(int box_hidden, int run_visibility)` -- The author text-presentation extensions struct (pv_text_ext) is public now (include/page_view.h): each field...
- `pv_text_ext_reset` (function) `src/pv_container.c:308` `void pv_text_ext_reset(pv_text_ext *e)`
- `pv_text_ext_merge` (function) `src/pv_container.c:340` `void pv_text_ext_merge(pv_text_ext *e, const css_style *cs)` -- Merges one ancestor's resolved css_style into ext, nearest ancestor first (a field * already set is not overwritten...
- `css_has_hbox` (function) `src/pv_container.c:414` `int css_has_hbox(const css_style *cs)` -- True if the resolved style declares any HORIZONTAL box property, in either half of the <length-percentage>: `width...
- `pv_mauto_of` (function) `src/pv_container.c:428` `int pv_mauto_of(const css_style *cs)` -- Pre-resolves the horizontal box (px) into a run's wire fields: l/r insets = padding + non-auto margin of each side...
- `is_table_box` (function) `src/pv_container.c:435` `static int is_table_box(const css_style *cs)`
- `css_hbox_resolve` (function) `src/pv_container.c:439` `void css_hbox_resolve(const css_style *cs, pv_box_info *out)`
- `css_has_position` (function) `src/pv_container.c:505` `static int css_has_position(const css_style *cs)` -- A real (non-static) position makes a block box-carrying too, so its position/insets/ * z-index ride the box-def tree...
- `border_side_cleared` (function) `src/pv_container.c:512` `static int border_side_cleared(int width, int style)` -- A side whose border the author zeroed (`border:0`, `border-width:0`) or switched off * (`border:none`); an unset...
- `pv_control_frame_cleared` (function) `src/pv_container.c:518` `int pv_control_frame_cleared(const css_style *cs)` -- The author cleared the control's frame on all four sides (pure): Firefox then paints * no native field chrome at all.
- `ua_field_background` (function) `src/pv_container.c:530` `void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color)` -- A text field whose author frame replaces the native chrome (frame cleared, a border or a radius: the painter then...
- `css_moves` (function) `src/pv_container.c:537` `static int css_moves(const css_style *cs)`
- `css_has_boxdeco` (function) `src/pv_container.c:541` `int css_has_boxdeco(const css_style *cs)`
- `cont_def_reset` (function) `src/pv_container.c:675` `static void cont_def_reset(pv_cont_def *d)` -- clip:rect(...) (2026-07-30): a positioned box with a clip rect needs the box def so paint_positioned_one can apply...
- `cont_reg_init` (function) `src/pv_container.c:695` `int cont_reg_init(pv_container_reg *reg, size_t cap)` -- Allocates a registry of `cap` slots.
- `cont_reg_free` (function) `src/pv_container.c:708` `void cont_reg_free(pv_container_reg *reg)`
- `container_id` (function) `src/pv_container.c:714` `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node)` -- free(reg->node); free(reg->def); reg->node = NULL; reg->def = NULL; return -1; } reg->cap = cap; return 0; } void...
- `annotate_flow_run` (function) `src/pv_container.c:803` `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items,
                 ...` -- Stamps the last run with its element's layout annotation: container membership and item slot, flex/grid item...
- `after_pending_emit` (function) `src/pv_container.c:832` `pv_status after_pending_emit(pv_view *v, pv_container_reg *reg, pv_item_track *items,
           ...`
- `trying` (function) `src/pv_container.c:860` `* a real page passes without trying (slashdot's front page saturates it), and past
 * it box_reg_...`
- `box_reg_find` (function) `src/pv_container.c:890` `int box_reg_find(const pv_box_reg *r, const lxb_dom_node_t *key)` -- V-002: realloc leaves the new tail uninitialised, and a pv_box_def read before boxdef_from_style fills it would make...
- `box_reg_has` (function) `src/pv_container.c:898` `int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node)`
- `box_reg_free` (function) `src/pv_container.c:902` `void box_reg_free(pv_box_reg *r)`
- `border_side_off` (function) `src/pv_container.c:909` `static int border_side_off(int style)`
- `boxdef_from_style` (function) `src/pv_container.c:916` `void boxdef_from_style(pv_box_def *d, const css_style *cs)` -- Fills *d (decoration + hbox + bg; parent_id defaults to -1) from a resolved style.
- `here` (function) `src/pv_container.c:1030` `* always 0 here (the engine sizes boxes by their content). An intrinsic * keyword on the block axis (CSS Sizing 3...`
- `glyphs` (function) `src/pv_container.c:1086` `* glyphs (the runs carry it as their fill source);`
- `box_reg_id` (function) `src/pv_container.c:1158` `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,
                  ...` -- Registers (or finds) the box for `node`. font_px is the element's COMPUTED font-size, needed because the user-agent...
- `motion_add` (function) `src/pv_container.c:1206` `static int motion_add(cmo_table *t, int32_t key, const css_style *cs, const css_sheet *sheet)` -- r->def[id].content_str[0] = '\0'; r->def[id].content_before_str[0] = '\0'; r->def[id].content_after_str[0] = '\0'...
- `pseudo_box_reg` (function) `src/pv_container.c:1217` `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,
                          ...`
- `pv_motion_elements` (function) `src/pv_container.c:1241` `void pv_motion_elements(pv_view *v, const pv_style_cache *cache, const pv_node_map *ids, const cs...` -- pv_ptrmap_put(&r->index, key, (int)id); boxdef_from_style(&r->def[id], ps); r->def[id].parent_id = parent...
- `pseudo_inline_reg` (function) `src/pv_container.c:1250` `int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,
                      c...`
- `pseudo_generates_box` (function) `src/pv_container.c:1261` `int pseudo_generates_box(const css_style *ps)` -- True iff a generated box paints or sizes something of its own: the same gate as any element's box, plus a declared...
- `opens_window` (function) `src/pv_container.c:1275` `static int opens_window(const lxb_dom_node_t *a)` -- Only a box that is not plain inline-level: an inline generated box (the `[`/`]` round every Wikipedia reference) is...
- `pv_link_table` (function) `src/pv_container.c:1286` `void pv_link_table(pv_view *v, lxb_dom_node_t *root, const pv_box_reg *boxes, const pv_node_map *...`
- `pv_lift_style` (function) `src/pv_container.c:1314` `char *pv_lift_style(void *refs, const char *style, size_t len, size_t *outlen)`
- `pv_keep_data` (function) `src/pv_container.c:1318` `void pv_keep_data(pv_view *v, const dr_table *refs, const pv_box_def *d)`

## src/pv_counters.c
Depends on: `src/page_view_internal.h`
- `pv_cnt_attr` (function) `src/pv_counters.c:8` `static const char *pv_cnt_attr(void *ctx, const char *name)`
- `pv_cnt_resolve_field` (function) `src/pv_counters.c:21` `static void pv_cnt_resolve_field(cnt_state *st, lxb_dom_element_t *el, char *field)` -- static const char *pv_cnt_attr(void *ctx, const char *name) { pv_cnt_attr_ctx *c = (pv_cnt_attr_ctx *)ctx; size_t vl...
- `pv_cnt_enter` (function) `src/pv_counters.c:52` `static int pv_cnt_enter(cnt_state *st, lxb_dom_node_t *n, int depth, const css_sheet *sheet,
    ...` -- Element entry: its own counter operations, then its ::before's, then the resolution of the generated text.
- `pv_cnt_exit` (function) `src/pv_counters.c:87` `static void pv_cnt_exit(cnt_state *st, lxb_dom_node_t *n, int depth, const css_sheet *sheet,
    ...` -- css_style *w = (css_style *)cached_element_style_ref(el, sheet, cache); if (!cnt_is_marker(w->content_before_str) &&...
- `pv_counters_pass` (function) `src/pv_counters.c:104` `void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache)`

## src/pv_generated.c
Depends on: `src/page_view_internal.h`
- `blank` (function) `src/pv_generated.c:22` `static int blank(const char *s)`
- `inside` (function) `src/pv_generated.c:27` `static int inside(const lxb_dom_node_t *n, const lxb_dom_node_t *anc)`
- `takes_no_space` (function) `src/pv_generated.c:34` `static int takes_no_space(const css_style *ps)` -- } static int blank(const char *s) { while (*s == ' ' || *s == '\t' || *s == '\n' || *s == '\r' || *s == '\f') ++s...
- `emit` (function) `src/pv_generated.c:43` `static pv_status emit(pv_gen *g, lxb_dom_node_t *host, int which)`
- `pv_gen_enter` (function) `src/pv_generated.c:141` `pv_status pv_gen_enter(pv_gen *g, lxb_dom_node_t *host)`
- `pv_gen_leave` (function) `src/pv_generated.c:161` `pv_status pv_gen_leave(pv_gen *g, const lxb_dom_node_t *next, const lxb_dom_node_t *within)`

## src/pv_inline.c
Depends on: `src/page_view_internal.h`
- `is_bold_tag` (function) `src/pv_inline.c:20` `static int is_bold_tag(lxb_tag_id_t t)` -- Tags the user-agent sheet renders bold.
- `is_italic_tag` (function) `src/pv_inline.c:25` `static int is_italic_tag(lxb_tag_id_t t)`
- `is_mono_tag` (function) `src/pv_inline.c:30` `int is_mono_tag(lxb_tag_id_t t)` -- Tags the user-agent sheet renders bold.
- `mono_generic_size` (function) `src/pv_inline.c:38` `void mono_generic_size(const pv_text_ext *ext, int *font_scale)` -- A bare generic monospace (the UA family of code/kbd/samp/tt/pre, or an author list that is exactly `monospace`)...
- `is_inline_level_style` (function) `src/pv_inline.c:47` `static int is_inline_level_style(lxb_tag_id_t t, const css_style *cs)` -- Inline-level box (CSS 2.1 9.2.2): display inline or inline-block, or a tag the UA * sheet makes inline, and not...
- `inline_raise` (function) `src/pv_inline.c:56` `static void inline_raise(const lxb_dom_node_t *p, const css_style *cs,
                         c...` -- The baseline shift an inline element gives the text inside it (CSS 2.1 10.8.1), added to the one of the inline...
- `inline_rel_shift` (function) `src/pv_inline.c:82` `static void inline_rel_shift(const css_style *cs, pv_text_ext *ext)` -- position:relative of an inline-level element (CSS 2.1 9.4.3): left wins over right, top over * bottom.
- `in_mixed_line` (function) `src/pv_inline.c:91` `static int in_mixed_line(const lxb_dom_node_t *p, const css_sheet *sheet,
                       ...` -- True when `p` shares a line with inline content: a sibling that is non-blank text * or an inline-level element.
- `is_float_container_style` (function) `src/pv_inline.c:112` `static int is_float_container_style(const css_style *cs)` -- A FLOATED flex/grid container (in flow otherwise).
- `row_lone_float_side` (function) `src/pv_inline.c:120` `static int row_lone_float_side(const lxb_dom_node_t *p, const css_sheet *sheet,
                 ...` -- The float side of `p`'s LONE in-flow child when that child is a floated flex/grid * container and `p` has no text of...
- `children_all_inline_block` (function) `src/pv_inline.c:152` `static int children_all_inline_block(const lxb_dom_node_t *p, const css_sheet *sheet,
           ...`
- `atoms_under` (function) `src/pv_inline.c:158` `static int atoms_under(const lxb_dom_node_t *p, const css_sheet *sheet, pv_style_cache *cache, in...` -- pv_style_cache *cache, int depth) { return depth < PV_ROW_WRAPPERS && is_inline_level_style(node_tag(c), cs) &&...
- `it` (function) `src/pv_inline.c:187` `* without it (minified markup) keeps the row gapless -- the mixed case is a known limit. */
stati...`
- `row_atoms_space_separated` (function) `src/pv_inline.c:212` `static int row_atoms_space_separated(const lxb_dom_node_t *p, const css_sheet *sheet,
           ...`
- `col_has_free_space` (function) `src/pv_inline.c:221` `static int col_has_free_space(const css_style *cs)` -- True iff a column can have FREE space on its main axis: a px height or a px min-height floor.
- `flex_column_flows_as_block` (function) `src/pv_inline.c:226` `int flex_column_flows_as_block(const lxb_dom_node_t *el, const css_style *cs,
                   ...`
- `column_item_gives_way` (function) `src/pv_inline.c:237` `static int column_item_gives_way(const css_style *col, const css_style *item)` -- A child that may end up shorter than its content -- the scrolling pane of an application -- is * sized by the flex...
- `flex_column_flows_as_block_uncached` (function) `src/pv_inline.c:244` `static int flex_column_flows_as_block_uncached(const lxb_dom_node_t *el, const css_style *cs,
   ...`
- `fold_column_gap` (function) `src/pv_inline.c:313` `static void fold_column_gap(const lxb_dom_node_t *el, css_style *cs,
                            ...` -- The gap of a column that flows as block (above) is the space BETWEEN its items (Flexbox 8.1), so every item but the...
- `column_gap_candidate` (function) `src/pv_inline.c:338` `static int column_gap_candidate(const lxb_dom_node_t *el, const css_sheet *sheet,
               ...` -- Cheap prefilter: could fold_column_gap change this element's style?
- `is_layout_container` (function) `src/pv_inline.c:348` `int is_layout_container(const lxb_dom_node_t *el, const css_style *cs,
                          ...` -- Cheap prefilter: could fold_column_gap change this element's style?
- `is_anon_cell_row` (function) `src/pv_inline.c:364` `static int is_anon_cell_row(const lxb_dom_node_t *p, const css_sheet *sheet, pv_style_cache *cache)` -- True iff p's in-flow content is a run of `display: table-cell` children with no row or table around * them: CSS 2.1...
- `is_hidden_input` (function) `src/pv_inline.c:407` `static int is_hidden_input(const lxb_dom_node_t *n)` -- const lxb_dom_node_t *par = el->parent; while (par != NULL && par->type == LXB_DOM_NODE_TYPE_ELEMENT) { const...
- `holds_only` (function) `src/pv_inline.c:417` `static int holds_only(const lxb_dom_node_t *el, const lxb_dom_node_t *inner, const css_sheet *she...` -- Whether everything el renders is inside its descendant `inner`: at each level down to it, the * siblings are blank...
- `css_has_hmargin` (function) `src/pv_inline.c:437` `static int css_has_hmargin(const css_style *cs)` -- if (k->type == LXB_DOM_NODE_TYPE_TEXT) { if (!text_node_is_blank(k)) return 0; } else if (k->type ==...
- `stops_decoration` (function) `src/pv_inline.c:448` `static int stops_decoration(const lxb_dom_node_t *p, const css_style *cs,
                       ...` -- True when the decorations of p's ancestors do not reach its contents (CSS Text Decoration 3 2): an out-of-flow box...
- `item_sizes_itself` (function) `src/pv_inline.c:484` `static int item_sizes_itself(const lxb_dom_node_t *el, const css_style *cs,
                     ...`
- `li_is_list_item` (function) `src/pv_inline.c:500` `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet,
                           ...` -- A marker is generated by a `display:list-item` box (CSS Lists 3 3.1), which is what the UA sheet makes an <li>; an...
- `float_width_px` (function) `src/pv_inline.c:508` `static int float_width_px(const css_style *cs)` -- A marker is generated by a `display:list-item` box (CSS Lists 3 3.1), which is what the UA sheet makes an <li>; an...
- `row_element` (function) `src/pv_inline.c:533` `static const lxb_dom_node_t *row_element(const lxb_dom_node_t *par, const css_sheet *sheet,
     ...` -- The element whose anonymous row the child `p` of `par` would be an item of: the nearest one that * does not merely...
- `is_row_wrapper` (function) `src/pv_inline.c:544` `static int is_row_wrapper(const lxb_dom_node_t *p, const css_style *cs, const css_sheet *sheet,
 ...` -- The element whose anonymous row the child `p` of `par` would be an item of: the nearest one that * does not merely...
- `pv_element_has_before` (function) `src/pv_inline.c:604` `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet,
                            ...` -- True when the element's resolved style carries ::before generated content (spec/css.md ::before/::after: only...
- `has_flow_content` (function) `src/pv_inline.c:617` `int has_flow_content(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet,...`
- `subtree_has_own_text` (function) `src/pv_inline.c:640` `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                   ...` -- True when the subtree holds no non-blank text of its own outside skipped / hidden / closed-details subtrees...
- `is_plain_wrapper` (function) `src/pv_inline.c:662` `static int is_plain_wrapper(const lxb_dom_node_t *c, const css_style *cs)` -- A plain wrapper: a generic container with no decoration and no size of its own, so * it adds nothing to its parent's...
- `element_is_content_leaf_d` (function) `src/pv_inline.c:674` `static int element_is_content_leaf_d(const lxb_dom_node_t *n, const css_sheet *sheet,
           ...`
- `media_has_source` (function) `src/pv_inline.c:700` `int media_has_source(const lxb_dom_node_t *n)` -- Whether a <video>/<audio> names anything to play: its own `src`, or a <source> child with one.
- `element_is_content_leaf` (function) `src/pv_inline.c:714` `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet,
                    ...`
- `area_lines` (function) `src/pv_inline.c:723` `static void area_lines(const css_style *cs, unsigned name, int gl[4])` -- Named placement (CSS Grid 1 8.4): the lines gl (column start/end, row start/end) of an item whose `grid-area...
- `resolve_context` (function) `src/pv_inline.c:734` `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                       ...`
- `node_tag` (function) `src/pv_inline.c:883` `&& node_tag(p) != LXB_TAG_TD && node_tag(p) != LXB_TAG_TH && is_inline_level_style(t, cs);`
- `declares` (function) `src/pv_inline.c:936` `* declares (ua_flow_box);`
- `outermost` (function) `src/pv_inline.c:1052` `* nearest IS the outermost (single-level float, old path). */ cont->float_oid = container_id(float_reg, p);`
- `opens` (function) `src/pv_inline.c:1112` `* painter applies it when the box opens (band/shared context) — seeding
             * it onto ru...`
- `css_inline_boxdeco` (function) `src/pv_inline.c:1177` `css_inline_boxdeco(cs) &&
                           !is_layout_item(p, sheet, style_cache))`
- `margins` (function) `src/pv_inline.c:1230` `* margins (boxdef_from_style) and the painter applies them when
                         * it ope...`
- `container` (function) `src/pv_inline.c:1366` `* membership in this container (and none in any container further out,
                 * since i...`
- `walk` (function) `src/pv_inline.c:1505` `* far on this walk (they are all inside this element). */

                        /* The innermo...`
- `float` (function) `src/pv_inline.c:1622` `* genuinely nested float (oid != id) takes the deferred-column path. */
    if (cont->float_oid =...`
- `collapse_ws` (function) `src/pv_inline.c:1673` `char *collapse_ws(const char *s, size_t n)` -- A float is blockified (CSS 2.1 9.7): a run of a floated <span> is the span's, not the * surrounding <p>'s, while a...
- `pv_frame_marked` (function) `src/pv_inline.c:1694` `int pv_frame_marked(const lxb_dom_node_t *n)`
- `parse_dim` (function) `src/pv_inline.c:1705` `int parse_dim(const lxb_char_t *s, size_t len)`

## src/pv_links.c
Depends on: `include/freedom_config.h`, `include/page_view.h`
- `pv_links_clear` (function) `src/pv_links.c:16` `void pv_links_clear(pv_links *l)`
- `pv_links_href` (function) `src/pv_links.c:25` `int pv_links_href(pv_links *l, const char *href, size_t len)`
- `pv_links_add` (function) `src/pv_links.c:42` `int pv_links_add(pv_links *l, dom_node_id node, int32_t href)`
- `pv_links_find` (function) `src/pv_links.c:55` `const char *pv_links_find(const pv_links *l, dom_node_id node)`
- `pv_links_blank_add` (function) `src/pv_links.c:61` `int pv_links_blank_add(pv_links *l, int32_t href)`
- `pv_links_is_blank` (function) `src/pv_links.c:74` `int pv_links_is_blank(const pv_links *l, const char *href)`
- `pv_links_copy` (function) `src/pv_links.c:80` `int pv_links_copy(pv_links *dst, const pv_links *src)`

## src/pv_live.c
Depends on: `include/flat_tree.h`, `src/page_view_internal.h`
- `box_outside_table` (function) `src/pv_live.c:19` `static int box_outside_table(const pv_box_reg *br, int box, const lxb_dom_node_t *table)` -- The first box of the chain from `box` that is the table's own or further out, -1 when none: what * bounds the item...
- `after_wbr` (function) `src/pv_live.c:31` `static int after_wbr(const lxb_dom_node_t *n)` -- The first box of the chain from `box` that is the table's own or further out, -1 when none: what * bounds the item...
- `prefix_zwsp` (function) `src/pv_live.c:42` `static char *prefix_zwsp(const char *s)`
- `line_strut` (function) `src/pv_live.c:53` `static int line_strut(const lxb_dom_node_t *n, const css_style *cs, const pv_container_reg *reg,
...` -- return 0; } static char *prefix_zwsp(const char *s) { size_t n = strlen(s); if (n > SIZE_MAX - 4) return NULL; char...
- `pv_build_live` (function) `src/pv_live.c:62` `pv_status pv_build_live(const hp_document *doc, int js_enabled, int reader,
                     ...`
- `build_tree` (function) `src/pv_live.c:73` `static pv_status build_tree(const hp_document *doc, int js_enabled, int reader,
                 ...`
- `inside` (function) `src/pv_live.c:205` `* page inside (the top one collapses with the first child's margin), so a * margin-only body stays box-less. */...`
- `control` (function) `src/pv_live.c:523` `* caret_color tints the caret of the focused control (2026-07-10). */ pv_set_text_ext(v, &ctl_ext);`
- `px` (function) `src/pv_live.c:700` `* the viewBox extent for intrinsic px (slashdot social-icon balloon). */
                if (iw <...`
- `height` (function) `src/pv_live.c:788` `* times its height (jkanime's donghuas/ovas panes). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);`
- `it` (function) `src/pv_live.c:829` `* pipeline never fetches it (render_doc/the painter look the frame up). */ int fr = snprintf(frame_src, sizeof...`
- `downstream` (function) `src/pv_live.c:862` `* downstream (rp_evaluate rejects it). A bare <img> * with nothing to show keeps the old skip. */ const css_style...`
- `block_id` (function) `src/pv_live.c:983` `* box block_id (spec/float.md §7d, slashdot rail): without an * anchor the layout layer cannot position it and it...`
- `URL` (function) `src/pv_live.c:1126` `* path resolves it against the page URL (ln_resolve). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);`
- `content` (function) `src/pv_live.c:1196` `* gate is the SAME as for elements with content (is_block_like + * css_has_boxdeco): whether a box exists is decided...`
- `block` (function) `src/pv_live.c:1442` `* block (Gecko): it never resolves as its own block here. */ if (!br_oof) (void)oof_line_step(&oofl, 0...`
- `would` (function) `src/pv_live.c:1635` `* one its text would (bg), like the element's own text. */ pv_set_bgcolor(v, bg);`
- `flow` (function) `src/pv_live.c:1686` `* it is removed from flow (CSS 2.1 9.7), so neither a block change nor * a pending break may flush the band through...`
- `engine` (function) `src/pv_live.c:1821` `* layout engine (contiguous item gather) drops every cell onto its own row and
         * a 2-col...`
- `line` (function) `src/pv_live.c:1830` `* to paint an empty line (Wikipedia: 412 such runs = ~11000px of blank page);`

## src/pv_media.c
Depends on: `include/select_menu.h`, `src/page_view_internal.h`
- `present` (function) `src/pv_media.c:16` `* when no width descriptors are present (density-only or bare URLs). */
void srcset_best_url(cons...`
- `srcset_slot_width` (function) `src/pv_media.c:111` `int srcset_slot_width(const lxb_char_t *sizes, size_t slen,
                              int vie...` -- Parses a sizes attribute ("(max-width: 600px) 100vw, 50vw") and returns the effective slot width in px for the given...
- `dimensions` (function) `src/pv_media.c:157` `* viewport dimensions (data: inline detection, <picture> <source> scanning). */
void srcset_first...`
- `find_body` (function) `src/pv_media.c:189` `lxb_dom_node_t *find_body(lxb_dom_node_t *root)`
- `find_root_els` (function) `src/pv_media.c:196` `pv_root_els find_root_els(lxb_dom_node_t *root)`
- `root_style_dup` (function) `src/pv_media.c:209` `char *root_style_dup(const pv_root_els *roots)` -- css_media.root_style: <html>'s style attribute as a string.
- `attributes` (function) `src/pv_media.c:225` `* carries those attributes (spec/css.md, "Root matcher"). */
int root_els_match(void *ctx, const ...`
- `string` (function) `src/pv_media.c:236` `* Returns a heap string (caller frees) or NULL when neither carries a class —
 * NULL simply mean...`
- `acquire_page_sheet` (function) `src/pv_media.c:272` `shc_sheet *acquire_page_sheet(dr_table *refs, lxb_dom_node_t *root, const char *extern_css,
     ...` -- The page's parsed sheet: collects the CSS text and every other parse input and asks the sheet cache for it (cache ==...
- `forms_free` (function) `src/pv_media.c:311` `void forms_free(form_table *ft)`
- `ascii_ieq` (function) `src/pv_media.c:318` `static int ascii_ieq(const char *s, const char *lit)` -- } free(root_scope); free(root_style); free(style_text); return sh; } void forms_free(form_table *ft) { for (size_t i...
- `attr_dup` (function) `src/pv_media.c:330` `char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen)` -- Owned NUL-terminated copy of an attribute value, or NULL when the attribute is * absent.
- `forms_add` (function) `src/pv_media.c:339` `int forms_add(form_table *ft, const lxb_dom_node_t *node)` -- Owned NUL-terminated copy of an attribute value, or NULL when the attribute is * absent.
- `form_for` (function) `src/pv_media.c:362` `int form_for(const form_table *ft, const lxb_dom_node_t *n,
                    const lxb_dom_nod...` -- char *enc = attr_dup(el, "enctype", 7); int m = !ascii_ieq(method, "post") ?
- `under_unrendered` (function) `src/pv_media.c:378` `static int under_unrendered(const lxb_dom_node_t *n, const lxb_dom_node_t *el)` -- Nonzero if a descendant text node sits under a non-rendered element (a <style> or <script> nested in the collected...
- `collect_text` (function) `src/pv_media.c:391` `char *collect_text(const lxb_dom_node_t *el)` -- Concatenates the descendant text of el into an owned NUL-terminated string (the value of a <textarea> / the label of...
- `classify_input` (function) `src/pv_media.c:415` `pv_input_type classify_input(const char *type)`
- `has_attr` (function) `src/pv_media.c:444` `static int has_attr(lxb_dom_element_t *el, const char *name)`
- `control_lock` (function) `src/pv_media.c:450` `int control_lock(lxb_dom_element_t *el)` -- pv_run.ctl_lock: its own attributes, or a disabled fieldset around it (HTML 4.10.18.5; the controls of * the...
- `add_options` (function) `src/pv_media.c:462` `static int add_options(sm_buf *b, const lxb_dom_node_t *node, unsigned off, int in_group)` -- Appends the options under node (a <select>, or one of its <optgroup>s) to the wire string * (spec/select_menu.md)....

## src/pv_strut.c
Depends on: `include/freedom_config.h`, `src/page_view_internal.h`
- `line_block` (function) `src/pv_strut.c:13` `static const lxb_dom_node_t *line_block(const lxb_dom_node_t *el, const css_sheet *sheet, pv_styl...` -- the strut of the lines a small inline text sits on (spec/page_view.md "Strut").
- `generic_only` (function) `src/pv_strut.c:25` `static int generic_only(const char *list)` -- /* The block container whose line holds what el prints: the nearest element that is no plain inline. static const...
- `font_owner` (function) `src/pv_strut.c:33` `static const lxb_dom_node_t *font_owner(const lxb_dom_node_t *el, const css_sheet *sheet, pv_styl...` -- is_layout_item(el, sheet, cache)) return el; } return NULL; } /* A list that says no more than its generic bucket....
- `pv_set_strut` (function) `src/pv_strut.c:42` `void pv_set_strut(pv_view *v, const lxb_dom_node_t *text, const css_sheet *sheet, pv_style_cache ...`

## src/pv_style.c
Depends on: `include/flat_tree.h`, `src/page_view_internal.h`
- `pseudo_is_oof` (function) `src/pv_style.c:13` `int pseudo_is_oof(const css_style *ps)`
- `pseudo_inline_box` (function) `src/pv_style.c:22` `int pseudo_inline_box(const css_style *ps)` -- A plain inline ::before/::after WITH TEXT that paints a background of its own (the run carries its element's) or...
- `pseudo_text_ext` (function) `src/pv_style.c:40` `void pseudo_text_ext(pv_text_ext *e, const css_style *ps)`
- `pseudo_is_block` (function) `src/pv_style.c:50` `int pseudo_is_block(const css_style *ps)`
- `pseudo_key` (function) `src/pv_style.c:56` `const void *pseudo_key(const lxb_dom_node_t *el, int which)` -- e->font_family = ps->font_family != CSS_FF_UNSET ? ps->font_family : 0; e->fontface = ps->fontface...
- `pv_ptr_hash` (function) `src/pv_style.c:60` `static size_t pv_ptr_hash(const void *p)`
- `pv_cache_reindex` (function) `src/pv_style.c:68` `static void pv_cache_reindex(pv_style_cache *c)`
- `pv_style_cache_init` (function) `src/pv_style.c:78` `int pv_style_cache_init(pv_style_cache *c)`
- `pv_style_cache_free` (function) `src/pv_style.c:100` `void pv_style_cache_free(pv_style_cache *c)`
- `pv_style_cache_reserve` (function) `src/pv_style.c:122` `void pv_style_cache_reserve(pv_style_cache *c, size_t n)` -- Sizes an EMPTY cache for n elements up front.
- `pv_cache_find` (function) `src/pv_style.c:147` `static long pv_cache_find(const pv_style_cache *cache, const lxb_dom_node_t *node)` -- cch_element_style(el, sheet), memoized in *cache.
- `pv_cached_style` (function) `src/pv_style.c:158` `css_style *pv_cached_style(pv_style_cache *cache, const lxb_dom_node_t *node)`
- `pv_cached_font_px` (function) `src/pv_style.c:167` `double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node)` -- The COMPUTED font-size memoized for `node`, or 0 when it is not in the cache (no cache, or the element's style was...
- `pv_cached_line_scale` (function) `src/pv_style.c:172` `int pv_cached_line_scale(const pv_style_cache *cache, const lxb_dom_node_t *node)`
- `pv_cache_put` (function) `src/pv_style.c:177` `static void pv_cache_put(pv_style_cache *cache, const lxb_dom_node_t *node,
                     ...`
- `pv_var_push` (function) `src/pv_style.c:227` `static const cvr_chain *pv_var_push(pv_style_cache *cache, cvr_table *own,
                      ...` -- Takes ownership of *own (left zeroed) as a new chain node over `parent`. * Returns the node's chain, or `parent`...
- `pv_cq_push` (function) `src/pv_style.c:250` `static const cmq_container *pv_cq_push(pv_style_cache *cache, const lxb_dom_node_t *node,
       ...` -- The scope an element's children see: `parent` unless the element is itself a query container, in which case a new...
- `pv_parent_element` (function) `src/pv_style.c:289` `lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el)` -- int bw = (id != DOM_NODE_NONE) ? src->width(src->ctx, id) : -1; if (bw >= 0) n->width_px = (bw > edges) ? bw - edges...
- `pv_hint_attr` (function) `src/pv_style.c:296` `static const char *pv_hint_attr(void *ctx, const char *name, size_t *len)` -- } } cache->cqn[cache->ncqn++] = n; return n; } /* The nearest ancestor that is an element, or NULL at the root....
- `pv_cell_table` (function) `src/pv_style.c:323` `static lxb_dom_element_t *pv_cell_table(lxb_dom_element_t *el)` -- static int pv_centered_by_ancestor(lxb_dom_element_t *el) { lxb_dom_element_t *p = pv_parent_element(el); for (int...
- `table_role` (function) `src/pv_style.c:330` `static bx_table_role table_role(const lxb_dom_node_t *n, const css_style *cs)`
- `color_over` (function) `src/pv_style.c:341` `static int color_over(int top, int at, int under, int au, int *a)` -- return NULL; } static bx_table_role table_role(const lxb_dom_node_t *n, const css_style *cs) { size_t tl = 0; const...
- `align_declared_above` (function) `src/pv_style.c:393` `static int align_declared_above(lxb_dom_element_t *el, const pv_style_cache *cache)`
- `pv_top_of` (function) `src/pv_style.c:402` `static ph_top pv_top_of(lxb_dom_element_t *el)` -- if (cs == NULL || cs->border_collapse == CSS_BCOL_COLLAPSE) return 0; return (cs->border_spacing != CSS_LEN_UNSET &&...
- `pv_apply_pres_hints` (function) `src/pv_style.c:410` `static void pv_apply_pres_hints(lxb_dom_element_t *el, css_style *cs, const pv_style_cache *cache)` -- if (h >= 0 && cache->style[h].text_align != CSS_ALIGN_UNSET) return !cache->style[h].align_reset; } return 0; } /*...
- `css_width_declared` (function) `src/pv_style.c:499` `static int css_width_declared(const css_style *cs)`
- `attr_type_is` (function) `src/pv_style.c:504` `static int attr_type_is(const char *type, size_t tl, const char *want)`
- `input_face` (function) `src/pv_style.c:512` `static ua_face input_face(lxb_dom_element_t *el, lxb_tag_id_t t)`
- `ua_control_box` (function) `src/pv_style.c:531` `static void ua_control_box(css_style *cs, ua_face face)` -- Firefox's forms.css, filled into whatever the author left undeclared.
- `pv_ua_control_def` (function) `src/pv_style.c:571` `void pv_ua_control_def(pv_input_type type, dom_node_id node, pv_box_def *out)`
- `pv_ua_flow_def` (function) `src/pv_style.c:594` `void pv_ua_flow_def(int flow, dom_node_id node, pv_box_def *out)`
- `pv_scheme_init` (function) `src/pv_style.c:606` `void pv_scheme_init(pv_style_cache *cache, lxb_dom_node_t *root, int prefers_dark)`
- `settle_scheme` (function) `src/pv_style.c:627` `static void settle_scheme(css_style *cs, const pv_style_cache *cache, int parent, int is_root)` -- The used colour scheme of an element (it inherits; the root's is the page's) and the system * colours the UA sheet...
- `is_replaced_tag` (function) `src/pv_style.c:638` `static int is_replaced_tag(lxb_tag_id_t t)` -- The used colour scheme of an element (it inherits; the root's is the page's) and the system * colours the UA sheet...
- `column_stretches` (function) `src/pv_style.c:644` `static int column_stretches(const css_style *cs)` -- int dark = s == CSS_CSH_DARK || (s == CSS_CSH_BOTH && cache != NULL && cache->prefers_dark); cs->color_scheme = dark ?
- `blockify_column_item` (function) `src/pv_style.c:652` `static void blockify_column_item(lxb_dom_element_t *el, css_style *cs)` -- An item of such a column is blockified (Display 3 2.7) and, with an auto width and no auto margin, as wide as the...
- `holds_plain_text` (function) `src/pv_style.c:670` `static int holds_plain_text(const lxb_dom_node_t *n)` -- lxb_tag_id_t t = lxb_dom_element_tag_id(el); if (t != LXB_TAG_BUTTON && input_face(el, t) != UA_FACE_NONE) { if...
- `flatten_text_flex` (function) `src/pv_style.c:683` `static void flatten_text_flex(const lxb_dom_element_t *el, css_style *cs, int parent_disp)` -- An `inline-flex` that holds only text has one anonymous item (Flexbox 4): it is the inline-block of * that text, and...
- `legend_child` (function) `src/pv_style.c:700` `static const lxb_dom_node_t *legend_child(const lxb_dom_node_t *fs)` -- cs->content_before_on || cs->content_after_on || parent_disp == CSS_DISP_FLEX || parent_disp == CSS_DISP_GRID ||...
- `ua_legend` (function) `src/pv_style.c:708` `static void ua_legend(const lxb_dom_element_t *el, css_style *cs, const css_style *fs, int behind)` -- UA sheet of a rendered legend: `padding: 0 2px`, as wide as its text, at the top of the fieldset's * border box; the...
- `ua_caption` (function) `src/pv_style.c:730` `static void ua_caption(css_style *cs, const css_style *table)` -- UA sheet of a table's caption (HTML 15.3.8), and the side of the table it goes to: caption-side * inherits, so the...
- `is_list_tag` (function) `src/pv_style.c:738` `static int is_list_tag(lxb_tag_id_t t)`
- `opens_with_element` (function) `src/pv_style.c:744` `static int opens_with_element(const lxb_dom_node_t *n)` -- A paragraph that opens with an element: the line of atoms that may start there is a container of its own, * and the...
- `ua_flow_box` (function) `src/pv_style.c:757` `static void ua_flow_box(const lxb_dom_element_t *el, css_style *cs, double font)` -- UA sheet of the blocks that hold other blocks (HTML 15.3.3, 15.3.7): lists take 1em above and below, none inside...
- `ua_fieldset` (function) `src/pv_style.c:781` `static void ua_fieldset(css_style *cs, double font)` -- UA sheet: fieldset { margin: 0 2px; border: 2px groove; padding: .35em .75em .625em } (HTML 15.3.13), side by side *...
- `pv_resolve_block_sizes` (function) `src/pv_style.c:806` `static pv_def_h pv_resolve_block_sizes(css_style *cs, pv_def_h in)`
- `cached_element_style_ref` (function) `src/pv_style.c:889` `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet,
        ...` -- The same, returning a pointer to the memoized entry instead of a copy: css_style is ~7 KB, and the ancestor/subtree...
- `cached_element_style` (function) `src/pv_style.c:1060` `css_style cached_element_style(lxb_dom_element_t *el, const css_sheet *sheet,
                   ...`
- `inherited_text_color` (function) `src/pv_style.c:1125` `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet,
                    ...` -- The computed `color` of an element: its own declaration, else its nearest ancestor's (`color` inherits). -1 when no...
- `pv_generates_items` (function) `src/pv_style.c:1138` `int pv_generates_items(const css_style *cs)` -- An inline-level flex/grid container (`inline-flex`, `inline-grid`; CSS Display 3 * section 2): an atom of its line...
- `is_inline_container_style` (function) `src/pv_style.c:1142` `int is_inline_container_style(const css_style *cs)`
- `parent_is_author_container` (function) `src/pv_style.c:1153` `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet,
              ...` -- The parent element's own display is flex or grid (an AUTHOR container, as opposed * to the anonymous row synthesised...
- `settle_current_color` (function) `src/pv_style.c:1184` `static void settle_current_color(pv_box_def *d, const lxb_dom_node_t *node,
                     ...` -- A border, outline or shadow whose colour is undeclared or `currentColor` takes the element's computed `color`...
- `clears_floats` (function) `src/pv_style.c:1196` `int clears_floats(const css_style *cs)`
- `gap_clear_of` (function) `src/pv_style.c:1200` `int gap_clear_of(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache)`
- `contains_floats` (function) `src/pv_style.c:1208` `static int contains_floats(const lxb_dom_node_t *node, const css_style *cs,
                     ...` -- } int clears_floats(const css_style *cs) { return cs->clear == CSS_CLEAR_LEFT || cs->clear == CSS_CLEAR_RIGHT ||...
- `box_reg_id_ex` (function) `src/pv_style.c:1233` `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,
               ...`
- `cached_pseudo_style` (function) `src/pv_style.c:1311` `css_style cached_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet,
                    ...` -- The ::before/::after generated box's style of el (spec/page_view.md "Cajas generadas"): resolved against el's...
- `subtree_is_oof` (function) `src/pv_style.c:1331` `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet,
                          pv...` -- True iff the element itself is out of flow (position:absolute/fixed) or descends from one.
- `px_or_0` (function) `src/pv_style.c:1343` `static int px_or_0(int v)`
- `size` (function) `src/pv_style.c:1353` `* viewBox natural size (~100px) instead of the CSS 40px, blowing up flex rows. */
void apply_css_...`
- `css_replaced_h_fixed` (function) `src/pv_style.c:1382` `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet,
                         ...` -- HTML 15.4.3).
- `builder` (function) `src/pv_style.c:1400` `* unresolvable in this flat builder (no containing width in hand). box-sizing:border-box
 * (the ...`
- `ancestor` (function) `src/pv_style.c:1431` `* box of its nearest positioned ancestor (10.1). Fixed (the viewport) and anything else is indefi...`
- `nearest_ancestor_definite_height` (function) `src/pv_style.c:1468` `int nearest_ancestor_definite_height(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
       ...`
- `parse_pct_attr` (function) `src/pv_style.c:1475` `int parse_pct_attr(const lxb_char_t *s, size_t len)` -- p = p->parent; } } } return 0; } int nearest_ancestor_definite_height(const lxb_dom_node_t *n, const lxb_dom_node_t...
- `css_to_fx_justify` (function) `src/pv_style.c:1492` `int css_to_fx_justify(css_justify j)` -- Maps a css_justify (resolved by the css cascade) to a flex_layout fx_justify. * Unset / start / unknown all fall to...
- `pv_cached_vars` (function) `src/pv_style.c:1505` `const cvr_chain *pv_cached_vars(const pv_style_cache *c, const lxb_dom_node_t *n)`

## src/pv_svg_markup.c
Depends on: `src/page_view_internal.h`
- `svm_put` (function) `src/pv_svg_markup.c:22` `static void svm_put(svm_buf *o, const char *s, size_t n)`
- `svm_puts` (function) `src/pv_svg_markup.c:38` `static void svm_puts(svm_buf *o, const char *s)`
- `svm_escaped` (function) `src/pv_svg_markup.c:41` `static void svm_escaped(svm_buf *o, const lxb_char_t *s, size_t n, int attr)` -- while (nc < o->n + n + 1) nc *= 2; char *g = (char *)realloc(o->b, nc); if (g == NULL) { o->bad = 1; return; } o->b...
- `svm_paint` (function) `src/pv_svg_markup.c:62` `static void svm_paint(svm_buf *o, const char *name, int v)`
- `svm_node` (function) `src/pv_svg_markup.c:74` `static void svm_node(svm_buf *o, const lxb_dom_node_t *n, int root, int depth,
                  ...`
- `svm_href_id` (function) `src/pv_svg_markup.c:129` `static const lxb_char_t *svm_href_id(lxb_dom_element_t *el, size_t *n)` -- snprintf(t, sizeof t, " opacity=\"0.%02d\"", cs->opacity); svm_puts(o, t); } } svm_puts(o, ">"); for (const...
- `svm_next` (function) `src/pv_svg_markup.c:139` `static const lxb_dom_node_t *svm_next(const lxb_dom_node_t *n, const lxb_dom_node_t *root)`
- `svm_by_id` (function) `src/pv_svg_markup.c:145` `static const lxb_dom_node_t *svm_by_id(const lxb_dom_node_t *root, const lxb_char_t *id, size_t n)`
- `svm_foreign_defs` (function) `src/pv_svg_markup.c:158` `static void svm_foreign_defs(svm_buf *o, const lxb_dom_node_t *svg, const css_sheet *sheet,
     ...` -- A <use> often names a symbol of ANOTHER <svg> of the page (an icon sprite): those targets travel with the markup...
- `pv_svg_markup` (function) `src/pv_svg_markup.c:182` `char *pv_svg_markup(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache,
     ...`

## src/render_doc.c
Depends on: `include/box_style.h`, `include/css.h`, `include/data_url.h`, `include/render_doc.h`, `include/url.h`, `include/util.h`
- `utf8_sanitized_dup` (function) `src/render_doc.c:28` `static char *utf8_sanitized_dup(const char *s)`
- `rd_push` (function) `src/render_doc.c:60` `static int rd_push(rd_doc *d, rd_kind kind, int heading_level, int block_break,
                 ...` -- Appends one block, taking owned copies of text (required) and href (optional). * Returns 0 on success, -1 on...
- `rd_copy_font` (function) `src/render_doc.c:225` `static int rd_copy_font(rd_block *lb, const pv_run *r)` -- The author font of a run (size, family bucket, @font-face, named list).
- `copy_structure` (function) `src/render_doc.c:241` `static void copy_structure(rd_block *lb, const pv_run *r)` -- Where a run sits in its flex/grid containers and floats: page structure, the same for text and for * replaced runs...
- `rd_push_input` (function) `src/render_doc.c:296` `static int rd_push_input(rd_doc *d, int block_break, const pv_run *r)` -- Appends an RD_INPUT block, copying text (placeholder/label), the form action * (href), and the control name/value.
- `place` (function) `src/render_doc.c:324` `* judges it under the exact same policy an <img> already goes through: a data: * URI is judged in place (never...`
- `resolve_image_decision` (function) `src/render_doc.c:334` `static rdp_img_decision resolve_image_decision(rdp_caps caps, const char *top_level_url,
        ...` -- Resolves raw_src (possibly relative, or a data: URI) against top_level_url and judges it under the exact same policy...
- `too` (function) `src/render_doc.c:372` `* that would not fit is cleared too (never truncated-and-fetched). */
static void gate_box_image_...`
- `ua_box_keep` (function) `src/render_doc.c:390` `static void ua_box_keep(pv_input_type type, const pv_view *view, size_t i, int *map, pv_box_def *...` -- const char *data = dr_find(d->canv != NULL ? &d->canv->data : NULL, url); if (data == NULL ||...
- `ua_controls` (function) `src/render_doc.c:399` `static int ua_controls(rd_doc *d, const pv_view *view)` -- The controls of a page rendered without author CSS (spec/page_view.md "Controles sin CSS de autor"): each keeps the...
- `rd_build` (function) `src/render_doc.c:498` `rd_status rd_build(const pv_view *view, rdp_caps caps,
                   const char *top_level_u...`
- `unset` (function) `src/render_doc.c:860` `* background paints as if unset (no border/box-shadow-style * "broken image" placeholder) -- it is decoration, not...`
- `rd_free` (function) `src/render_doc.c:900` `void rd_free(rd_doc *d)`
- `rd_image_url` (function) `src/render_doc.c:918` `const char *rd_image_url(const rd_doc *d, const char *url)`
- `rd_canvas_find` (function) `src/render_doc.c:922` `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href)`
- `rd_link_of` (function) `src/render_doc.c:927` `const char *rd_link_of(const rd_doc *d, dom_node_id node)`
- `rd_link_blank` (function) `src/render_doc.c:931` `int rd_link_blank(const rd_doc *d, const char *href)`
- `rd_count` (function) `src/render_doc.c:935` `size_t rd_count(const rd_doc *d)`
- `rd_at` (function) `src/render_doc.c:939` `const rd_block *rd_at(const rd_doc *d, size_t i)`
- `rd_box_count` (function) `src/render_doc.c:944` `size_t rd_box_count(const rd_doc *d)`
- `rd_box_at` (function) `src/render_doc.c:948` `const pv_box_def *rd_box_at(const rd_doc *d, size_t i)`
- `rd_motion` (function) `src/render_doc.c:953` `const cmo_table *rd_motion(const rd_doc *d)`
- `rd_motion_show` (function) `src/render_doc.c:957` `void rd_motion_show(rd_doc *d, const mo_state *s)`
- `rd_cont_count` (function) `src/render_doc.c:963` `size_t rd_cont_count(const rd_doc *d)`
- `rd_cont_at` (function) `src/render_doc.c:967` `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i)`
- `rd_kind_name` (function) `src/render_doc.c:972` `const char *rd_kind_name(rd_kind k)`
- `rd_block_heading_level` (function) `src/render_doc.c:986` `int rd_block_heading_level(const rd_block *b)`
- `rd_block_tag` (function) `src/render_doc.c:997` `const char *rd_block_tag(const rd_block *b)`
- `rd_input_label` (function) `src/render_doc.c:1027` `const char *rd_input_label(int input_type)`
- `rd_input_invisible` (function) `src/render_doc.c:1048` `int rd_input_invisible(int input_type)`
- `rd_image_label` (function) `src/render_doc.c:1052` `const char *rd_image_label(rdp_img_decision d)`
- `rd_image_fail_label` (function) `src/render_doc.c:1063` `const char *rd_image_fail_label(img_fail_reason reason)`

## src/render_policy.c
Depends on: `include/data_url.h`, `include/render_policy.h`, `include/request_policy.h`
- `rdp_caps_safe` (function) `src/render_policy.c:17` `rdp_caps rdp_caps_safe(void)`
- `rdp_is_tracking_pixel` (function) `src/render_policy.c:22` `int rdp_is_tracking_pixel(int w, int h)`
- `rdp_image_decision` (function) `src/render_policy.c:28` `rdp_img_decision rdp_image_decision(rdp_caps caps,
                                    const char...`
- `rdp_img_reason` (function) `src/render_policy.c:60` `const char *rdp_img_reason(rdp_img_decision d)`
- `rdp_images_warning` (function) `src/render_policy.c:71` `const char *rdp_images_warning(void)`

## src/renderer.c
Depends on: `include/html_parse.h`, `include/os_sandbox.h`, `include/renderer.h`, `include/util.h`
- `child_render` (function) `src/renderer.c:25` `static void child_render(int wfd, const char *html, size_t len)`
- `write_full` (function) `src/renderer.c:40` `&& write_full(wfd, &tl, sizeof tl) == 0 && (tl == 0 || write_full(wfd, title, tl) == 0) && write_full(wfd, &xl...`
- `read_field` (function) `src/renderer.c:53` `static int read_field(int fd, char **out, size_t *out_len)`
- `rd_render_html` (function) `src/renderer.c:70` `rd_status rd_render_html(const char *html, size_t len, rd_result *out)`
- `rd_result_free` (function) `src/renderer.c:120` `void rd_result_free(rd_result *out)`

## src/req_meta.c
Depends on: `include/req_meta.h`, `include/request_policy.h`
- `rqm_accept` (function) `src/req_meta.c:36` `const char *rqm_accept(rqm_dest d)`
- `rqm_dest_token` (function) `src/req_meta.c:37` `const char *rqm_dest_token(rqm_dest d)`
- `rqm_mode` (function) `src/req_meta.c:38` `const char *rqm_mode(rqm_dest d)`
- `rqm_priority` (function) `src/req_meta.c:39` `const char *rqm_priority(rqm_dest d)`
- `rqm_dest_line` (function) `src/req_meta.c:40` `const char *rqm_dest_line(rqm_dest d)`
- `rqm_is_navigation` (function) `src/req_meta.c:41` `int rqm_is_navigation(rqm_dest d)`
- `authority_of` (function) `src/req_meta.c:44` `static int authority_of(const char *url, const char **scheme, const char **a, const char **b)` -- }; static const struct dest_row *row_of(rqm_dest d) { return &ROWS[((unsigned)d < (unsigned)RQM_DEST_COUNT) ? d...
- `rqm_origin_of` (function) `src/req_meta.c:61` `int rqm_origin_of(const char *url, char *out, size_t cap)`
- `rqm_site_of` (function) `src/req_meta.c:86` `rqm_site rqm_site_of(const char *initiator, const char *target)`
- `rqm_site_token` (function) `src/req_meta.c:97` `const char *rqm_site_token(rqm_site s)`
- `origin_is_overlay` (function) `src/req_meta.c:108` `static int origin_is_overlay(const char *origin)` -- return rp_same_site(oi, ot) ?
- `origin_only` (function) `src/req_meta.c:117` `static int origin_only(const char *oi, char *out, size_t cap)` -- } return "cross-site"; } /* An overlay service never tells another origin that the user came from it. static int...
- `full_url` (function) `src/req_meta.c:127` `static int full_url(const char *initiator, const char *oi, char *out, size_t cap)` -- The initiator's URL without credentials or fragment (Referrer Policy 8.4); a path that is not * plain ASCII or does...
- `rqm_referer_policy` (function) `src/req_meta.c:143` `int rqm_referer_policy(const char *initiator, const char *target, int share, rqm_rpolicy p,
     ...`
- `rqm_referer` (function) `src/req_meta.c:170` `int rqm_referer(const char *initiator, const char *target, int share, char *out, size_t cap)`
- `ws_char` (function) `src/req_meta.c:179` `static int ws_char(char c)`
- `rp_token` (function) `src/req_meta.c:182` `static rqm_rpolicy rp_token(const char *s, size_t n)` -- } int rqm_referer(const char *initiator, const char *target, int share, char *out, size_t cap) { return...
- `rqm_rp_parse` (function) `src/req_meta.c:190` `rqm_rpolicy rqm_rp_parse(const char *s, size_t n)`
- `rqm_rp_meta` (function) `src/req_meta.c:204` `rqm_rpolicy rqm_rp_meta(const char *s, size_t n)`
- `attr_of` (function) `src/req_meta.c:220` `static int attr_of(const char *p, const char *e, const char *name, const char **v, size_t *vn)` -- for (size_t i = 0; i < n; ++i) if (s[i] == ',') return RQM_RP_UNSET; static const struct { const char *k...
- `rqm_rp_from_html` (function) `src/req_meta.c:251` `rqm_rpolicy rqm_rp_from_html(const char *html, size_t n)`
- `rqm_origin` (function) `src/req_meta.c:282` `int rqm_origin(const char *initiator, const char *target, rqm_dest d, const char *method,
       ...`
- `rqm_take_dest` (function) `src/req_meta.c:302` `const char *rqm_take_dest(const char *block, rqm_dest *d)`
- `rqm_set_ask` (function) `src/req_meta.c:316` `rqm_ask rqm_set_ask(rqm_ask a)`
- `rqm_get_ask` (function) `src/req_meta.c:317` `rqm_ask rqm_get_ask(void)`


Next: [API_p24.md](API_p24.md)
