# API (page 22 of 25)
Previous: [API_p21.md](API_p21.md)

## src/pv_inline.c
Depends on: `src/page_view_internal.h`
- `is_bold_tag` (function) `src/pv_inline.c:20` `static int is_bold_tag(lxb_tag_id_t t)` -- Tags the user-agent sheet renders bold.
- `is_italic_tag` (function) `src/pv_inline.c:25` `static int is_italic_tag(lxb_tag_id_t t)`
- `is_mono_tag` (function) `src/pv_inline.c:30` `static int is_mono_tag(lxb_tag_id_t t)` -- Tags the user-agent sheet renders bold.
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
- `children_all_inline_block` (function) `src/pv_inline.c:139` `static int children_all_inline_block(const lxb_dom_node_t *p, const css_sheet *sheet,
           ...`
- `it` (function) `src/pv_inline.c:167` `* without it (minified markup) keeps the row gapless -- the mixed case is a known limit. */
stati...`
- `col_has_free_space` (function) `src/pv_inline.c:192` `static int col_has_free_space(const css_style *cs)` -- True iff a column can have FREE space on its main axis: a px height or a px min-height floor.
- `flex_column_flows_as_block` (function) `src/pv_inline.c:197` `int flex_column_flows_as_block(const lxb_dom_node_t *el, const css_style *cs,
                   ...`
- `column_item_gives_way` (function) `src/pv_inline.c:208` `static int column_item_gives_way(const css_style *col, const css_style *item)` -- A child that may end up shorter than its content -- the scrolling pane of an application -- is * sized by the flex...
- `flex_column_flows_as_block_uncached` (function) `src/pv_inline.c:215` `static int flex_column_flows_as_block_uncached(const lxb_dom_node_t *el, const css_style *cs,
   ...`
- `fold_column_gap` (function) `src/pv_inline.c:284` `static void fold_column_gap(const lxb_dom_node_t *el, css_style *cs,
                            ...` -- The gap of a column that flows as block (above) is the space BETWEEN its items (Flexbox 8.1), so every item but the...
- `column_gap_candidate` (function) `src/pv_inline.c:309` `static int column_gap_candidate(const lxb_dom_node_t *el, const css_sheet *sheet,
               ...` -- Cheap prefilter: could fold_column_gap change this element's style?
- `is_layout_container` (function) `src/pv_inline.c:319` `int is_layout_container(const lxb_dom_node_t *el, const css_style *cs,
                          ...` -- Cheap prefilter: could fold_column_gap change this element's style?
- `is_anon_cell_row` (function) `src/pv_inline.c:335` `static int is_anon_cell_row(const lxb_dom_node_t *p, const css_sheet *sheet, pv_style_cache *cache)` -- True iff p's in-flow content is a run of `display: table-cell` children with no row or table around * them: CSS 2.1...
- `is_hidden_input` (function) `src/pv_inline.c:378` `static int is_hidden_input(const lxb_dom_node_t *n)` -- const lxb_dom_node_t *par = el->parent; while (par != NULL && par->type == LXB_DOM_NODE_TYPE_ELEMENT) { const...
- `holds_only` (function) `src/pv_inline.c:388` `static int holds_only(const lxb_dom_node_t *el, const lxb_dom_node_t *inner, const css_sheet *she...` -- Whether everything el renders is inside its descendant `inner`: at each level down to it, the * siblings are blank...
- `css_has_hmargin` (function) `src/pv_inline.c:408` `static int css_has_hmargin(const css_style *cs)` -- if (k->type == LXB_DOM_NODE_TYPE_TEXT) { if (!text_node_is_blank(k)) return 0; } else if (k->type ==...
- `stops_decoration` (function) `src/pv_inline.c:419` `static int stops_decoration(const lxb_dom_node_t *p, const css_style *cs,
                       ...` -- True when the decorations of p's ancestors do not reach its contents (CSS Text Decoration 3 2): an out-of-flow box...
- `item_sizes_itself` (function) `src/pv_inline.c:455` `static int item_sizes_itself(const lxb_dom_node_t *el, const css_style *cs,
                     ...`
- `li_is_list_item` (function) `src/pv_inline.c:471` `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet,
                           ...` -- A marker is generated by a `display:list-item` box (CSS Lists 3 3.1), which is what the UA sheet makes an <li>; an...
- `float_width_px` (function) `src/pv_inline.c:479` `static int float_width_px(const css_style *cs)` -- A marker is generated by a `display:list-item` box (CSS Lists 3 3.1), which is what the UA sheet makes an <li>; an...
- `pv_element_has_before` (function) `src/pv_inline.c:554` `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet,
                            ...` -- True when the element's resolved style carries ::before generated content (spec/css.md ::before/::after: only...
- `has_flow_content` (function) `src/pv_inline.c:567` `int has_flow_content(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet,...`
- `subtree_has_own_text` (function) `src/pv_inline.c:590` `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                   ...` -- True when the subtree holds no non-blank text of its own outside skipped / hidden / closed-details subtrees...
- `is_plain_wrapper` (function) `src/pv_inline.c:612` `static int is_plain_wrapper(const lxb_dom_node_t *c, const css_style *cs)` -- A plain wrapper: a generic container with no decoration and no size of its own, so * it adds nothing to its parent's...
- `element_is_content_leaf_d` (function) `src/pv_inline.c:624` `static int element_is_content_leaf_d(const lxb_dom_node_t *n, const css_sheet *sheet,
           ...`
- `media_has_source` (function) `src/pv_inline.c:650` `int media_has_source(const lxb_dom_node_t *n)` -- Whether a <video>/<audio> names anything to play: its own `src`, or a <source> child with one.
- `element_is_content_leaf` (function) `src/pv_inline.c:664` `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet,
                    ...`
- `area_lines` (function) `src/pv_inline.c:673` `static void area_lines(const css_style *cs, unsigned name, int gl[4])` -- Named placement (CSS Grid 1 8.4): the lines gl (column start/end, row start/end) of an item whose `grid-area...
- `resolve_context` (function) `src/pv_inline.c:684` `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                       ...`
- `node_tag` (function) `src/pv_inline.c:833` `&& node_tag(p) != LXB_TAG_TD && node_tag(p) != LXB_TAG_TH && is_inline_level_style(t, cs);`
- `declares` (function) `src/pv_inline.c:884` `* declares (ua_flow_box);`
- `outermost` (function) `src/pv_inline.c:999` `* nearest IS the outermost (single-level float, old path). */ cont->float_oid = container_id(float_reg, p);`
- `opens` (function) `src/pv_inline.c:1059` `* painter applies it when the box opens (band/shared context) — seeding
             * it onto ru...`
- `css_inline_boxdeco` (function) `src/pv_inline.c:1124` `css_inline_boxdeco(cs) &&
                           !is_layout_item(p, sheet, style_cache))`
- `margins` (function) `src/pv_inline.c:1175` `* margins (boxdef_from_style) and the painter applies them when
                         * it ope...`
- `container` (function) `src/pv_inline.c:1311` `* membership in this container (and none in any container further out,
                 * since i...`
- `walk` (function) `src/pv_inline.c:1451` `* far on this walk (they are all inside this element). */

                        /* The innermo...`
- `float` (function) `src/pv_inline.c:1570` `* genuinely nested float (oid != id) takes the deferred-column path. */
    if (cont->float_oid =...`
- `collapse_ws` (function) `src/pv_inline.c:1621` `char *collapse_ws(const char *s, size_t n)` -- A float is blockified (CSS 2.1 9.7): a run of a floated <span> is the span's, not the * surrounding <p>'s, while a...
- `pv_frame_marked` (function) `src/pv_inline.c:1642` `int pv_frame_marked(const lxb_dom_node_t *n)`
- `parse_dim` (function) `src/pv_inline.c:1651` `int parse_dim(const lxb_char_t *s, size_t len)`

## src/pv_links.c
Depends on: `include/freedom_config.h`, `include/page_view.h`
- `pv_links_clear` (function) `src/pv_links.c:16` `void pv_links_clear(pv_links *l)`
- `pv_links_href` (function) `src/pv_links.c:24` `int pv_links_href(pv_links *l, const char *href, size_t len)`
- `pv_links_add` (function) `src/pv_links.c:41` `int pv_links_add(pv_links *l, dom_node_id node, int32_t href)`
- `pv_links_find` (function) `src/pv_links.c:54` `const char *pv_links_find(const pv_links *l, dom_node_id node)`
- `pv_links_copy` (function) `src/pv_links.c:60` `int pv_links_copy(pv_links *dst, const pv_links *src)`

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
- `inside` (function) `src/pv_live.c:201` `* page inside (the top one collapses with the first child's margin), so a * margin-only body stays box-less. */...`
- `control` (function) `src/pv_live.c:544` `* caret_color tints the caret of the focused control (2026-07-10). */ pv_set_text_ext(v, &ctl_ext);`
- `px` (function) `src/pv_live.c:721` `* the viewBox extent for intrinsic px (slashdot social-icon balloon). */
                if (iw <...`
- `height` (function) `src/pv_live.c:809` `* times its height (jkanime's donghuas/ovas panes). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);`
- `it` (function) `src/pv_live.c:850` `* pipeline never fetches it (render_doc/the painter look the frame up). */ int fr = snprintf(frame_src, sizeof...`
- `downstream` (function) `src/pv_live.c:882` `* downstream (rp_evaluate rejects it). A bare <img> * with nothing to show keeps the old skip. */ const css_style...`
- `block_id` (function) `src/pv_live.c:1001` `* box block_id (spec/float.md §7d, slashdot rail): without an * anchor the layout layer cannot position it and it...`
- `URL` (function) `src/pv_live.c:1144` `* path resolves it against the page URL (ln_resolve). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);`
- `content` (function) `src/pv_live.c:1214` `* gate is the SAME as for elements with content (is_block_like + * css_has_boxdeco): whether a box exists is decided...`
- `block` (function) `src/pv_live.c:1460` `* block (Gecko): it never resolves as its own block here. */ if (!br_oof) (void)oof_line_step(&oofl, 0...`
- `would` (function) `src/pv_live.c:1653` `* one its text would (bg), like the element's own text. */ pv_set_bgcolor(v, bg);`
- `flow` (function) `src/pv_live.c:1704` `* it is removed from flow (CSS 2.1 9.7), so neither a block change nor * a pending break may flush the band through...`
- `engine` (function) `src/pv_live.c:1837` `* layout engine (contiguous item gather) drops every cell onto its own row and
         * a 2-col...`
- `line` (function) `src/pv_live.c:1846` `* to paint an empty line (Wikipedia: 412 such runs = ~11000px of blank page);`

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
- `form_for` (function) `src/pv_media.c:359` `int form_for(const form_table *ft, const lxb_dom_node_t *n,
                    const lxb_dom_nod...` -- } lxb_dom_element_t *el = lxb_dom_interface_element((lxb_dom_node_t *)node); char *method = attr_dup(el, "method"...
- `under_unrendered` (function) `src/pv_media.c:375` `static int under_unrendered(const lxb_dom_node_t *n, const lxb_dom_node_t *el)` -- Nonzero if a descendant text node sits under a non-rendered element (a <style> or <script> nested in the collected...
- `collect_text` (function) `src/pv_media.c:388` `char *collect_text(const lxb_dom_node_t *el)` -- Concatenates the descendant text of el into an owned NUL-terminated string (the value of a <textarea> / the label of...
- `classify_input` (function) `src/pv_media.c:412` `pv_input_type classify_input(const char *type)`
- `has_attr` (function) `src/pv_media.c:440` `static int has_attr(lxb_dom_element_t *el, const char *name)`
- `control_lock` (function) `src/pv_media.c:446` `int control_lock(lxb_dom_element_t *el)` -- pv_run.ctl_lock: its own attributes, or a disabled fieldset around it (HTML 4.10.18.5; the controls of * the...
- `add_options` (function) `src/pv_media.c:458` `static int add_options(sm_buf *b, const lxb_dom_node_t *node, unsigned off, int in_group)` -- Appends the options under node (a <select>, or one of its <optgroup>s) to the wire string * (spec/select_menu.md)....

## src/pv_style.c
Depends on: `src/page_view_internal.h`
- `pseudo_is_oof` (function) `src/pv_style.c:12` `int pseudo_is_oof(const css_style *ps)`
- `pseudo_inline_box` (function) `src/pv_style.c:21` `int pseudo_inline_box(const css_style *ps)` -- A plain inline ::before/::after WITH TEXT that paints a background of its own (the run carries its element's) or...
- `pseudo_text_ext` (function) `src/pv_style.c:39` `void pseudo_text_ext(pv_text_ext *e, const css_style *ps)`
- `pseudo_is_block` (function) `src/pv_style.c:49` `int pseudo_is_block(const css_style *ps)`
- `pseudo_key` (function) `src/pv_style.c:55` `const void *pseudo_key(const lxb_dom_node_t *el, int which)` -- e->font_family = ps->font_family != CSS_FF_UNSET ? ps->font_family : 0; e->fontface = ps->fontface...
- `pv_ptr_hash` (function) `src/pv_style.c:59` `static size_t pv_ptr_hash(const void *p)`
- `pv_cache_reindex` (function) `src/pv_style.c:67` `static void pv_cache_reindex(pv_style_cache *c)`
- `pv_style_cache_init` (function) `src/pv_style.c:77` `int pv_style_cache_init(pv_style_cache *c)`
- `pv_style_cache_free` (function) `src/pv_style.c:99` `void pv_style_cache_free(pv_style_cache *c)`
- `pv_style_cache_reserve` (function) `src/pv_style.c:121` `void pv_style_cache_reserve(pv_style_cache *c, size_t n)` -- Sizes an EMPTY cache for n elements up front.
- `pv_cache_find` (function) `src/pv_style.c:146` `static long pv_cache_find(const pv_style_cache *cache, const lxb_dom_node_t *node)` -- cch_element_style(el, sheet), memoized in *cache.
- `pv_cached_style` (function) `src/pv_style.c:157` `css_style *pv_cached_style(pv_style_cache *cache, const lxb_dom_node_t *node)`
- `pv_cached_font_px` (function) `src/pv_style.c:166` `double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node)` -- The COMPUTED font-size memoized for `node`, or 0 when it is not in the cache (no cache, or the element's style was...
- `pv_cache_put` (function) `src/pv_style.c:171` `static void pv_cache_put(pv_style_cache *cache, const lxb_dom_node_t *node,
                     ...`
- `pv_var_push` (function) `src/pv_style.c:221` `static const cvr_chain *pv_var_push(pv_style_cache *cache, cvr_table *own,
                      ...` -- Takes ownership of *own (left zeroed) as a new chain node over `parent`. * Returns the node's chain, or `parent`...
- `pv_cq_push` (function) `src/pv_style.c:244` `static const cmq_container *pv_cq_push(pv_style_cache *cache, const lxb_dom_node_t *node,
       ...` -- The scope an element's children see: `parent` unless the element is itself a query container, in which case a new...
- `pv_parent_element` (function) `src/pv_style.c:283` `lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el)` -- int bw = (id != DOM_NODE_NONE) ? src->width(src->ctx, id) : -1; if (bw >= 0) n->width_px = (bw > edges) ? bw - edges...
- `pv_hint_attr` (function) `src/pv_style.c:290` `static const char *pv_hint_attr(void *ctx, const char *name, size_t *len)` -- } } cache->cqn[cache->ncqn++] = n; return n; } /* The nearest ancestor that is an element, or NULL at the root....
- `pv_cell_table` (function) `src/pv_style.c:317` `static lxb_dom_element_t *pv_cell_table(lxb_dom_element_t *el)` -- static int pv_centered_by_ancestor(lxb_dom_element_t *el) { lxb_dom_element_t *p = pv_parent_element(el); for (int...
- `pv_apply_pres_hints` (function) `src/pv_style.c:333` `static void pv_apply_pres_hints(lxb_dom_element_t *el, css_style *cs)` -- border-spacing as the table grid's gap (spec/pres_hints.md): never negative, and * none at all in the collapsing...
- `css_width_declared` (function) `src/pv_style.c:417` `static int css_width_declared(const css_style *cs)`
- `attr_type_is` (function) `src/pv_style.c:422` `static int attr_type_is(const char *type, size_t tl, const char *want)`
- `input_face` (function) `src/pv_style.c:430` `static ua_face input_face(lxb_dom_element_t *el, lxb_tag_id_t t)`
- `ua_control_box` (function) `src/pv_style.c:449` `static void ua_control_box(css_style *cs, ua_face face)` -- Firefox's forms.css, filled into whatever the author left undeclared.
- `pv_ua_control_def` (function) `src/pv_style.c:489` `void pv_ua_control_def(pv_input_type type, dom_node_id node, pv_box_def *out)`
- `pv_scheme_init` (function) `src/pv_style.c:512` `void pv_scheme_init(pv_style_cache *cache, lxb_dom_node_t *root, int prefers_dark)`
- `settle_scheme` (function) `src/pv_style.c:533` `static void settle_scheme(css_style *cs, const pv_style_cache *cache, int parent, int is_root)` -- The used colour scheme of an element (it inherits; the root's is the page's) and the system * colours the UA sheet...
- `column_stretches` (function) `src/pv_style.c:544` `static int column_stretches(const css_style *cs)` -- The used colour scheme of an element (it inherits; the root's is the page's) and the system * colours the UA sheet...
- `blockify_column_item` (function) `src/pv_style.c:552` `static void blockify_column_item(lxb_dom_element_t *el, css_style *cs)` -- An item of such a column is blockified (Display 3 2.7) and, with an auto width and no auto margin, as wide as the...
- `holds_plain_text` (function) `src/pv_style.c:570` `static int holds_plain_text(const lxb_dom_node_t *n)` -- lxb_tag_id_t t = lxb_dom_element_tag_id(el); if (t != LXB_TAG_BUTTON && input_face(el, t) != UA_FACE_NONE) { if...
- `flatten_text_flex` (function) `src/pv_style.c:583` `static void flatten_text_flex(const lxb_dom_element_t *el, css_style *cs, int parent_disp)` -- An `inline-flex` that holds only text has one anonymous item (Flexbox 4): it is the inline-block of * that text, and...
- `legend_child` (function) `src/pv_style.c:600` `static const lxb_dom_node_t *legend_child(const lxb_dom_node_t *fs)` -- cs->content_before_on || cs->content_after_on || parent_disp == CSS_DISP_FLEX || parent_disp == CSS_DISP_GRID ||...
- `ua_legend` (function) `src/pv_style.c:608` `static void ua_legend(const lxb_dom_element_t *el, css_style *cs, const css_style *fs, int behind)` -- UA sheet of a rendered legend: `padding: 0 2px`, as wide as its text, at the top of the fieldset's * border box; the...
- `ua_caption` (function) `src/pv_style.c:630` `static void ua_caption(css_style *cs, const css_style *table)` -- UA sheet of a table's caption (HTML 15.3.8), and the side of the table it goes to: caption-side * inherits, so the...
- `is_list_tag` (function) `src/pv_style.c:638` `static int is_list_tag(lxb_tag_id_t t)`
- `opens_with_element` (function) `src/pv_style.c:644` `static int opens_with_element(const lxb_dom_node_t *n)` -- A paragraph that opens with an element: the line of atoms that may start there is a container of its own, * and the...
- `ua_flow_box` (function) `src/pv_style.c:657` `static void ua_flow_box(const lxb_dom_element_t *el, css_style *cs, double font)` -- UA sheet of the blocks that hold other blocks (HTML 15.3.3, 15.3.7): lists take 1em above and below, none inside...
- `ua_fieldset` (function) `src/pv_style.c:681` `static void ua_fieldset(css_style *cs, double font)` -- UA sheet: fieldset { margin: 0 2px; border: 2px groove; padding: .35em .75em .625em } (HTML 15.3.13), side by side *...
- `pv_resolve_block_sizes` (function) `src/pv_style.c:706` `static pv_def_h pv_resolve_block_sizes(css_style *cs, pv_def_h in)`
- `cached_element_style_ref` (function) `src/pv_style.c:789` `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet,
        ...` -- The same, returning a pointer to the memoized entry instead of a copy: css_style is ~7 KB, and the ancestor/subtree...
- `cached_element_style` (function) `src/pv_style.c:950` `css_style cached_element_style(lxb_dom_element_t *el, const css_sheet *sheet,
                   ...`
- `inherited_text_color` (function) `src/pv_style.c:1015` `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet,
                    ...` -- The computed `color` of an element: its own declaration, else its nearest ancestor's (`color` inherits). -1 when no...
- `pv_generates_items` (function) `src/pv_style.c:1028` `int pv_generates_items(const css_style *cs)` -- An inline-level flex/grid container (`inline-flex`, `inline-grid`; CSS Display 3 * section 2): an atom of its line...
- `is_inline_container_style` (function) `src/pv_style.c:1032` `int is_inline_container_style(const css_style *cs)`
- `parent_is_author_container` (function) `src/pv_style.c:1043` `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet,
              ...` -- The parent element's own display is flex or grid (an AUTHOR container, as opposed * to the anonymous row synthesised...
- `settle_current_color` (function) `src/pv_style.c:1074` `static void settle_current_color(pv_box_def *d, const lxb_dom_node_t *node,
                     ...` -- A border, outline or shadow whose colour is undeclared or `currentColor` takes the element's computed `color`...
- `clears_floats` (function) `src/pv_style.c:1086` `int clears_floats(const css_style *cs)`
- `contains_floats` (function) `src/pv_style.c:1091` `static int contains_floats(const lxb_dom_node_t *node, const css_style *cs,
                     ...` -- const int width[5] = { d->bord_tw, d->bord_rw, d->bord_bw, d->bord_lw, d->outline_w }; int known = 0, cur = -1; for...
- `box_reg_id_ex` (function) `src/pv_style.c:1116` `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,
               ...`
- `cached_pseudo_style` (function) `src/pv_style.c:1194` `css_style cached_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet,
                    ...` -- The ::before/::after generated box's style of el (spec/page_view.md "Cajas generadas"): resolved against el's...
- `subtree_is_oof` (function) `src/pv_style.c:1214` `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet,
                          pv...` -- True iff the element itself is out of flow (position:absolute/fixed) or descends from one.
- `px_or_0` (function) `src/pv_style.c:1226` `static int px_or_0(int v)`
- `size` (function) `src/pv_style.c:1236` `* viewBox natural size (~100px) instead of the CSS 40px, blowing up flex rows. */
void apply_css_...`
- `css_replaced_h_fixed` (function) `src/pv_style.c:1265` `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet,
                         ...` -- HTML 15.4.3).
- `builder` (function) `src/pv_style.c:1283` `* unresolvable in this flat builder (no containing width in hand). box-sizing:border-box
 * (the ...`
- `ancestor` (function) `src/pv_style.c:1314` `* box of its nearest positioned ancestor (10.1). Fixed (the viewport) and anything else is indefi...`
- `nearest_ancestor_definite_height` (function) `src/pv_style.c:1351` `int nearest_ancestor_definite_height(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
       ...`
- `parse_pct_attr` (function) `src/pv_style.c:1358` `int parse_pct_attr(const lxb_char_t *s, size_t len)` -- p = p->parent; } } } return 0; } int nearest_ancestor_definite_height(const lxb_dom_node_t *n, const lxb_dom_node_t...
- `css_to_fx_justify` (function) `src/pv_style.c:1375` `int css_to_fx_justify(css_justify j)` -- Maps a css_justify (resolved by the css cascade) to a flex_layout fx_justify. * Unset / start / unknown all fall to...
- `pv_cached_vars` (function) `src/pv_style.c:1388` `const cvr_chain *pv_cached_vars(const pv_style_cache *c, const lxb_dom_node_t *n)`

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
- `rd_copy_font` (function) `src/render_doc.c:223` `static int rd_copy_font(rd_block *lb, const pv_run *r)` -- The author font of a run (size, family bucket, @font-face, named list).
- `rd_push_input` (function) `src/render_doc.c:235` `static int rd_push_input(rd_doc *d, int block_break, const pv_run *r)` -- Appends an RD_INPUT block, copying text (placeholder/label), the form action * (href), and the control name/value.
- `place` (function) `src/render_doc.c:263` `* judges it under the exact same policy an <img> already goes through: a data: * URI is judged in place (never...`
- `resolve_image_decision` (function) `src/render_doc.c:273` `static rdp_img_decision resolve_image_decision(rdp_caps caps, const char *top_level_url,
        ...` -- Resolves raw_src (possibly relative, or a data: URI) against top_level_url and judges it under the exact same policy...
- `too` (function) `src/render_doc.c:311` `* that would not fit is cleared too (never truncated-and-fetched). */
static void gate_box_image_...`
- `ua_box_keep` (function) `src/render_doc.c:329` `static void ua_box_keep(pv_input_type type, const pv_view *view, size_t i, int *map, pv_box_def *...` -- const char *data = dr_find(d->canv != NULL ? &d->canv->data : NULL, url); if (data == NULL ||...
- `ua_controls` (function) `src/render_doc.c:338` `static int ua_controls(rd_doc *d, const pv_view *view)` -- The controls of a page rendered without author CSS (spec/page_view.md "Controles sin CSS de autor"): each keeps the...
- `rd_build` (function) `src/render_doc.c:412` `rd_status rd_build(const pv_view *view, rdp_caps caps,
                   const char *top_level_u...`
- `unset` (function) `src/render_doc.c:856` `* background paints as if unset (no border/box-shadow-style * "broken image" placeholder) -- it is decoration, not...`
- `rd_free` (function) `src/render_doc.c:896` `void rd_free(rd_doc *d)`
- `rd_image_url` (function) `src/render_doc.c:914` `const char *rd_image_url(const rd_doc *d, const char *url)`
- `rd_canvas_find` (function) `src/render_doc.c:918` `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href)`
- `rd_link_of` (function) `src/render_doc.c:923` `const char *rd_link_of(const rd_doc *d, dom_node_id node)`
- `rd_count` (function) `src/render_doc.c:927` `size_t rd_count(const rd_doc *d)`
- `rd_at` (function) `src/render_doc.c:931` `const rd_block *rd_at(const rd_doc *d, size_t i)`
- `rd_box_count` (function) `src/render_doc.c:936` `size_t rd_box_count(const rd_doc *d)`
- `rd_box_at` (function) `src/render_doc.c:940` `const pv_box_def *rd_box_at(const rd_doc *d, size_t i)`
- `rd_cont_count` (function) `src/render_doc.c:945` `size_t rd_cont_count(const rd_doc *d)`
- `rd_cont_at` (function) `src/render_doc.c:949` `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i)`
- `rd_kind_name` (function) `src/render_doc.c:954` `const char *rd_kind_name(rd_kind k)`
- `rd_block_heading_level` (function) `src/render_doc.c:968` `int rd_block_heading_level(const rd_block *b)`
- `rd_block_tag` (function) `src/render_doc.c:979` `const char *rd_block_tag(const rd_block *b)`
- `rd_input_label` (function) `src/render_doc.c:1009` `const char *rd_input_label(int input_type)`
- `rd_input_invisible` (function) `src/render_doc.c:1029` `int rd_input_invisible(int input_type)`
- `rd_image_label` (function) `src/render_doc.c:1033` `const char *rd_image_label(rdp_img_decision d)`
- `rd_image_fail_label` (function) `src/render_doc.c:1044` `const char *rd_image_fail_label(img_fail_reason reason)`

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

## src/request_policy.c
Depends on: `include/psl_data.h`, `include/request_policy.h`
- `lower` (function) `src/request_policy.c:22` `static char lower(char c)`
- `ci_starts_with` (function) `src/request_policy.c:26` `static int ci_starts_with(const char *s, const char *prefix)`
- `psl_cmp` (function) `src/request_policy.c:36` `static int psl_cmp(const void *key, const void *elem)`
- `psl_in` (function) `src/request_policy.c:40` `static int psl_in(const char *const *arr, size_t n, const char *key)`
- `public_suffix_labels` (function) `src/request_policy.c:48` `static size_t public_suffix_labels(const char *host, const size_t *off, size_t n)` -- Number of labels of the public suffix (eTLD) of a lowercased host, applying the full PSL algorithm: exception rules...
- `rp_host_of` (function) `src/request_policy.c:76` `int rp_host_of(const char *url, char *out, size_t out_size)`
- `rp_site_of` (function) `src/request_policy.c:102` `int rp_site_of(const char *host, char *out, size_t out_size)`
- `rp_same_site` (function) `src/request_policy.c:134` `int rp_same_site(const char *top_level_url, const char *request_url)`
- `rp_evaluate` (function) `src/request_policy.c:143` `rp_decision rp_evaluate(const char *top_level_url, const char *request_url)`
- `hdr_lower` (function) `src/request_policy.c:162` `static int hdr_lower(int c)`
- `hdr_name_ieq` (function) `src/request_policy.c:164` `static int hdr_name_ieq(const char *a, size_t alen, const char *lit)`
- `hdr_name_has_prefix` (function) `src/request_policy.c:171` `static int hdr_name_has_prefix(const char *a, size_t alen, const char *lit)`
- `hdr_token_char` (function) `src/request_policy.c:178` `static int hdr_token_char(unsigned char c)`
- `hdr_forbidden` (function) `src/request_policy.c:184` `static int hdr_forbidden(const char *n, size_t len)` -- static int hdr_name_has_prefix(const char *a, size_t alen, const char *lit) { size_t n = strlen(lit); if (alen < n)...
- `rp_sanitize_request_headers` (function) `src/request_policy.c:197` `int rp_sanitize_request_headers(const char *raw, char *out, size_t cap)`
- `rp_headers_drop` (function) `src/request_policy.c:247` `void rp_headers_drop(char *lines, const char *name)`
- `rp_method_ok` (function) `src/request_policy.c:263` `int rp_method_ok(const char *m)`
- `rp_redirect_to_get` (function) `src/request_policy.c:274` `int rp_redirect_to_get(long code, const char *method)`

## src/scroll_req.c
Depends on: `include/scroll_req.h`
- `clamp_coord` (function) `src/scroll_req.c:10` `static int32_t clamp_coord(double v)`
- `clamp_count` (function) `src/scroll_req.c:17` `static int32_t clamp_count(size_t n)`
- `srq_encode` (function) `src/scroll_req.c:21` `void srq_encode(const srq_req *r, int32_t out[SRQ_WIRE_N])`
- `coord_ok` (function) `src/scroll_req.c:33` `static int coord_ok(int32_t v)`
- `srq_decode` (function) `src/scroll_req.c:37` `int srq_decode(const int32_t in[SRQ_WIRE_N], size_t max_handles, srq_req *out)`
- `element_scroll` (function) `src/scroll_req.c:60` `static double element_scroll(int block, double cur, double h, double pt, double pb,
             ...` -- The element's scroll for one block alignment inside the optimal viewing region * [scroll + pt, scroll + h - pb]...
- `srq_target` (function) `src/scroll_req.c:80` `int srq_target(const srq_req *r, const srq_view *v, double el_top, double el_bottom,
            ...`
- `srq_smooth` (function) `src/scroll_req.c:110` `int srq_smooth(const srq_req *r, int root_smooth)`

## src/secure_fetch.c
Depends on: `include/anti_fp.h`, `include/header_ops.h`, `include/net_guard.h`, `include/request_policy.h`, `include/secure_fetch.h`, `include/url.h`, `include/wire_tls.h`, `include/xfer_loop.h`
- `ci_starts_with` (function) `src/secure_fetch.c:52` `static int ci_starts_with(const char *haystack, const char *prefix)` -- /* --- small helpers (no libc locale dependence) --- static int ci_equal(const char *a, const char *b) { while (*a...
- `ci_index` (function) `src/secure_fetch.c:64` `static long ci_index(const char *haystack, const char *needle)` -- /* Case-insensitive: does haystack start with prefix? static int ci_starts_with(const char *haystack, const char...
- `sf_share_lock` (function) `src/secure_fetch.c:80` `static void sf_share_lock(CURL *handle, curl_lock_data data,
                          curl_lock_...`
- `sf_share_unlock` (function) `src/secure_fetch.c:86` `static void sf_share_unlock(CURL *handle, curl_lock_data data, void *userptr)`
- `sf_global_init` (function) `src/secure_fetch.c:93` `void sf_global_init(void)`
- `sf_cookie_line_matches` (function) `src/secure_fetch.c:114` `int sf_cookie_line_matches(const char *line, const char *host, const char *path,
                ...`
- `sf_url_host_path` (function) `src/secure_fetch.c:169` `static int sf_url_host_path(const char *url, char *host, size_t hostsz,
                         ...` -- Extracts host + path from a validated https url into caller buffers (path defaults * to "/").
- `cookies_for` (function) `src/secure_fetch.c:187` `static size_t cookies_for(const char *url, int http_only, char *out, size_t outsz)`
- `sf_cookie_header_for` (function) `src/secure_fetch.c:217` `size_t sf_cookie_header_for(const char *url, char *out, size_t outsz)`
- `sf_cookie_sent_for` (function) `src/secure_fetch.c:219` `size_t sf_cookie_sent_for(const char *url, char *out, size_t outsz)`
- `sf_cookie_put` (function) `src/secure_fetch.c:221` `void sf_cookie_put(const char *url, const char *namevalue)`
- `sf_config_default` (function) `src/secure_fetch.c:242` `sf_config sf_config_default(void)`
- `header_value_clean` (function) `src/secure_fetch.c:273` `static int header_value_clean(const char *s)` -- c.dest = RQM_DOCUMENT; c.nav_from = NULL; c.nav_scripted = 0; c.share_referrer = 0; c.progress_ctx = NULL...
- `sf_user_agent_or_default` (function) `src/secure_fetch.c:279` `const char *sf_user_agent_or_default(const char *ua)`
- `sf_accept_language_or_default` (function) `src/secure_fetch.c:283` `const char *sf_accept_language_or_default(const char *lang)`
- `sf_impersonate_kex_groups` (function) `src/secure_fetch.c:287` `const char *sf_impersonate_kex_groups(void)`
- `sf_impersonate_tls13_ciphers` (function) `src/secure_fetch.c:288` `const char *sf_impersonate_tls13_ciphers(void)`
- `sf_validate_url` (function) `src/secure_fetch.c:292` `sf_status sf_validate_url(const char *url)`
- `sf_url_is_http` (function) `src/secure_fetch.c:300` `static int sf_url_is_http(const char *url)` -- Nonzero iff url is "http://host..." (case-insensitive) with a non-empty host.
- `sf_check_tls_version` (function) `src/secure_fetch.c:312` `sf_status sf_check_tls_version(const char *negotiated_version)`
- `sf_check_group_is_pq` (function) `src/secure_fetch.c:317` `sf_status sf_check_group_is_pq(const char *negotiated_group)`
- `sf_check_chain_policy` (function) `src/secure_fetch.c:326` `sf_status sf_check_chain_policy(const sf_chain_info *chain, sf_policy policy)`
- `sf_enforce_policy` (function) `src/secure_fetch.c:336` `sf_status sf_enforce_policy(const char *tls_version, const char *group,
                         ...`
- `copy_checked` (function) `src/secure_fetch.c:367` `static int copy_checked(char *dst, size_t dstsz, const char *src)`
- `sf_is_redirect_code` (function) `src/secure_fetch.c:376` `int sf_is_redirect_code(long http_code)`
- `sf_document_url` (function) `src/secure_fetch.c:383` `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap)`
- `sf_header_value` (function) `src/secure_fetch.c:396` `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz)`
- `sf_parse_location_header` (function) `src/secure_fetch.c:418` `sf_status sf_parse_location_header(const char *header_line, char *out, size_t outsz)`
- `sf_resolve_redirect` (function) `src/secure_fetch.c:436` `sf_status sf_resolve_redirect(const char *base_url, const char *location,
                       ...`
- `module` (function) `src/secure_fetch.c:441` `* pure url module (DRY);`
- `sf_ci_prefix` (function) `src/secure_fetch.c:448` `static int sf_ci_prefix(const char *s, const char *p)` -- Reference resolution + the https-only / no-downgrade policy live in the pure url module (DRY); a redirect is just a...
- `sf_response_free` (function) `src/secure_fetch.c:488` `void sf_response_free(sf_response *resp)`
- `progress` (function) `src/secure_fetch.c:527` `* transfer is in progress (via CURLINFO_TLS_SSL_PTR);`
- `copy_bounded` (function) `src/secure_fetch.c:578` `static void copy_bounded(char *dst, size_t dstsz, const char *src)`
- `get_negotiated_group_name` (function) `src/secure_fetch.c:589` `static const char *get_negotiated_group_name(SSL *ssl)` -- static int inspect_chain(SSL *ssl, sf_chain_info *info, char *sigbuf, size_t sigbuf_len); static void...
- `database` (function) `src/secure_fetch.c:593` `* NID in the OBJ database (OBJ_sn2nid returns 0 on OpenSSL 3.6), so the * NID path below reports every PQ-hybrid...`
- `group` (function) `src/secure_fetch.c:607` `* group (for both TLS 1.2 ECDHE and TLS 1.3). */ nid = SSL_get_shared_group(ssl, 0);`
- `tls_capture_try` (function) `src/secure_fetch.c:622` `static void tls_capture_try(tls_capture *cap)` -- nid = SSL_get_shared_group(ssl, 0); #endif if (nid == 0) { return NULL; /* There is no negotiated group (e.g., TLS...
- `tls_capture_from_ssl` (function) `src/secure_fetch.c:632` `static void tls_capture_from_ssl(tls_capture *cap, SSL *ssl)` -- static void tls_capture_from_ssl(tls_capture *cap, SSL *ssl); /* Idempotent: takes the TLS snapshot the first time...
- `this` (function) `src/secure_fetch.c:639` `* We must NOT hardcode this (e.g., to "X25519"), as it breaks the checks. * PQ for groups that are not X25519 and...`
- `header_cb` (function) `src/secure_fetch.c:658` `static size_t header_cb(char *buffer, size_t size, size_t nitems, void *userdata)` -- Fires for every HTTP response (status line + headers) even when there is no * body, so it is the reliable point to...
- `write_cb` (function) `src/secure_fetch.c:715` `static size_t write_cb(char *ptr, size_t size, size_t nmemb, void *userdata)`
- `name_is_pq_sig` (function) `src/secure_fetch.c:747` `static int name_is_pq_sig(int pknid)` -- if (grown == NULL) { sink->overflow = 2; /* OOM marker return 0; } sink->data = grown; sink->cap = newcap; }...
- `inspect_chain` (function) `src/secure_fetch.c:757` `static int inspect_chain(SSL *ssl, sf_chain_info *info, char *sigbuf, size_t sigbuf_len)` -- Walks the verified chain into *info. sigbuf receives the leaf signature alg name. * Returns 0 on success, nonzero if...
- `refused` (function) `src/secure_fetch.c:815` `* a private peer is then refused (fail closed). */
static void sf_guard_init(fetch_ctx *ctx, cons...`
- `sf_guard_opensocket` (function) `src/secure_fetch.c:842` `static curl_socket_t sf_guard_opensocket(void *clientp, curlsocktype purpose,
                   ...` -- CURLOPT_OPENSOCKETFUNCTION: judged on the RESOLVED address before a socket exists, so a refused request sends...
- `sf_guard_prereq` (function) `src/secure_fetch.c:869` `static int sf_guard_prereq(void *clientp, char *conn_primary_ip, char *conn_local_ip,
           ...` -- CURLOPT_PREREQFUNCTION: the same decision on the peer of the connection actually used, which covers one REUSED from...
- `add_header` (function) `src/secure_fetch.c:942` `static int add_header(struct curl_slist **h, const char *line)` -- Appends one header line without losing the list on OOM (the plain "h = curl_slist_append(h, ...)" idiom dropped the...
- `sf_accept_encoding` (function) `src/secure_fetch.c:950` `static const char *sf_accept_encoding(void)` -- Appends one header line without losing the list on OOM (the plain "h = curl_slist_append(h, ...)" idiom dropped the...
- `add_header_kv` (function) `src/secure_fetch.c:956` `static int add_header_kv(struct curl_slist **h, const char *name, const char *value)`
- `sf_add_request_meta` (function) `src/secure_fetch.c:965` `static int sf_add_request_meta(struct curl_slist **hdrs, const char *url, const sf_config *local,...` -- What the request is for and who asks (spec/req_meta.md): Referer, Origin, Sec-Fetch-*, Priority. * A redirect hop...
- `sf_trace_headers` (function) `src/secure_fetch.c:990` `static int sf_trace_headers(CURL *h, curl_infotype type, char *data, size_t size, void *u)` -- if (rqm_origin(from, url, local->dest, method, local->share_referrer, val, sizeof val) && add_header_kv(hdrs...
- `sf_ssl_ctx_cb` (function) `src/secure_fetch.c:1002` `static CURLcode sf_ssl_ctx_cb(CURL *curl, void *sslctx, void *userdata)` -- Every connection's SSL_CTX: Firefox's ClientHello, and for a WebSocket the TLS snapshot hook. * A profile OpenSSL...
- `sf_setup_handle` (function) `src/secure_fetch.c:1020` `static sf_status sf_setup_handle(CURL *curl, const char *url, const sf_config *local,
           ...` -- The ONE place a curl handle is configured for a request (spec/secure_fetch.md): URL, realm proxy, TLS floor + KE...
- `list` (function) `src/secure_fetch.c:1056` `* group list (a test forcing a classical KE) is honoured. */ curl_easy_setopt(curl, CURLOPT_SSL_EC_CURVES...`
- `redirect` (function) `src/secure_fetch.c:1105` `* redirect (CURLOPT_UNRESTRICTED_AUTH is 0), so credentials never leak to a
     * different orig...`
- `lines_put` (function) `src/secure_fetch.c:1158` `static void lines_put(char *out, size_t cap, size_t *n, const char *name, const char *value)`
- `sf_header_lines` (function) `src/secure_fetch.c:1165` `static char *sf_header_lines(const struct curl_slist *h, const char *url, const sf_config *local)` -- p = (eol != NULL) ? eol + 1 : p + n; } } return sf_add_request_meta(hdrs, url, local, method) == 0 ?
- `sf_perform_once` (function) `src/secure_fetch.c:1218` `static sf_status sf_perform_once(const char *url, const sf_config *cfg, sf_response *out,
       ...` -- The shared request engine for sf_get and sf_post.
- `strcmp` (function) `src/secure_fetch.c:1280` `&& strcmp(method, "PATCH") != 0)`
- `configuration` (function) `src/secure_fetch.c:1330` `* configuration (version, curves, ciphers, verification) matches, and sf_enforce_policy still * runs on the live...`
- `sf_perform` (function) `src/secure_fetch.c:1427` `static sf_status sf_perform(const char *url, const sf_config *cfg, sf_response *out,
            ...` -- A served delegated credential aborts the handshake (OpenSSL cannot verify one): try once more * without announcing it.
- `sf_get` (function) `src/secure_fetch.c:1436` `sf_status sf_get(const char *url, const sf_config *cfg, sf_response *out)`
- `sf_post` (function) `src/secure_fetch.c:1440` `sf_status sf_post(const char *url, const sf_config *cfg,
                  const void *body, size...`
- `sf_rcache_clear` (function) `src/secure_fetch.c:1470` `void sf_rcache_clear(void)`
- `sf_rcache_set_backing` (function) `src/secure_fetch.c:1481` `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx)`
- `rcache_put_ram` (function) `src/secure_fetch.c:1489` `static int rcache_put_ram(const char *from, const char *to, time_t now)`
- `sf_rcache_put` (function) `src/secure_fetch.c:1508` `int sf_rcache_put(const char *from, const char *to, time_t now)`
- `sf_rcache_get` (function) `src/secure_fetch.c:1518` `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap)`
- `hop_drop_header` (function) `src/secure_fetch.c:1554` `static int hop_drop_header(sf_hop *h, const char *name)`
- `hop_to` (function) `src/secure_fetch.c:1568` `static sf_status hop_to(sf_hop *h, const char *from, const char *to, const char *method, const sf...` -- The request goes on from `from` to `to`, asked with `method`: remote content caused it, not the user, and what...
- `sf_get_follow` (function) `src/secure_fetch.c:1583` `sf_status sf_get_follow(const char *url, const sf_config *cfg, sf_response *out,
                ...`
- `get_follow` (function) `src/secure_fetch.c:1593` `static sf_status get_follow(sf_hop *hop, const char *url, sf_response *out, int max_redirects)`
- `ws_ssl_info_cb` (function) `src/secure_fetch.c:1659` `static void ws_ssl_info_cb(const SSL *ssl, int where, int ret)` -- An upgraded (CONNECT_ONLY) connection never runs the header callback that snapshots TLS for a fetch, and curl no...
- `sf_ws_url_check` (function) `src/secure_fetch.c:1674` `sf_status sf_ws_url_check(const char *url)`
- `ws_free` (function) `src/secure_fetch.c:1686` `static void ws_free(sf_ws *ws)`
- `sf_ws_open` (function) `src/secure_fetch.c:1695` `sf_status sf_ws_open(const char *url, const sf_config *cfg, sf_ws **out)`
- `sf_ws_send` (function) `src/secure_fetch.c:1754` `sf_status sf_ws_send(sf_ws *ws, const void *data, size_t len, int binary)`
- `sf_ws_recv` (function) `src/secure_fetch.c:1777` `sf_status sf_ws_recv(sf_ws *ws, void *buf, size_t cap, size_t *got, int *flags, size_t *left)`
- `sf_ws_fd` (function) `src/secure_fetch.c:1799` `int sf_ws_fd(const sf_ws *ws)`
- `sf_ws_close` (function) `src/secure_fetch.c:1806` `void sf_ws_close(sf_ws *ws)`
- `sf_may_resend` (function) `src/secure_fetch.c:1817` `int sf_may_resend(int idempotent, int request_sent)`
- `sf_fallback_policy` (function) `src/secure_fetch.c:1821` `int sf_fallback_policy(sf_status failed, sf_policy tried, int allowlisted, sf_policy *next)`
- `sf_downgrade_of` (function) `src/secure_fetch.c:1842` `static int sf_downgrade_of(sf_policy p)`
- `sf_attempt_get` (function) `src/secure_fetch.c:1851` `static sf_status sf_attempt_get(const char *url, const sf_config *cfg, sf_response *out,
        ...`
- `sf_attempt_post` (function) `src/secure_fetch.c:1857` `static sf_status sf_attempt_post(const char *url, const sf_config *cfg, sf_response *out,
       ...`
- `sf_navigable` (function) `src/secure_fetch.c:1862` `static sf_status sf_navigable(sf_attempt_fn attempt, int idempotent, const char *url,
           ...`
- `sf_get_follow_navigable` (function) `src/secure_fetch.c:1884` `sf_status sf_get_follow_navigable(const char *url, sf_config *cfg, sf_response *out,
            ...`
- `sf_post_navigable` (function) `src/secure_fetch.c:1889` `sf_status sf_post_navigable(const char *url, sf_config *cfg, const void *body,
                  ...`
- `hop_becomes_get` (function) `src/secure_fetch.c:1897` `static int hop_becomes_get(sf_hop *h)` -- sf_status sf_get_follow_navigable(const char *url, sf_config *cfg, sf_response *out, int *downgraded, int...
- `request_follow` (function) `src/secure_fetch.c:1908` `static sf_status request_follow(sf_hop *h, const char *url, const char *method, const void *body,...` -- Each hop runs its own fallback ladder: starting over from the first URL would send again a * request that the first...
- `sf_request_navigable` (function) `src/secure_fetch.c:1938` `sf_status sf_request_navigable(const char *url, sf_config *cfg, const char *method,
             ...`

## src/sel_syntax.c
Depends on: `include/sel_syntax.h`
- `is_ws` (function) `src/sel_syntax.c:13` `static bool is_ws(unsigned char c)`
- `is_hex` (function) `src/sel_syntax.c:14` `static bool is_hex(unsigned char c)`
- `name_start` (function) `src/sel_syntax.c:17` `static bool name_start(unsigned char c)`
- `name_ch` (function) `src/sel_syntax.c:20` `static bool name_ch(unsigned char c)`
- `skip_ws` (function) `src/sel_syntax.c:23` `static size_t skip_ws(const sx_in *in, size_t p)` -- #define FAIL ((size_t)-1) typedef struct { const unsigned char *s; size_t n; int depth; } sx_in; static bool...
- `escape` (function) `src/sel_syntax.c:37` `static size_t escape(const sx_in *in, size_t p)` -- static size_t skip_ws(const sx_in *in, size_t p) { for (;;) { while (p < in->n && is_ws(in->s[p])) p++; if (p + 1 <...
- `starts_escape` (function) `src/sel_syntax.c:51` `static bool starts_escape(const sx_in *in, size_t p)`
- `ident` (function) `src/sel_syntax.c:56` `static size_t ident(const sx_in *in, size_t p)`
- `string` (function) `src/sel_syntax.c:73` `static size_t string(const sx_in *in, size_t p)` -- q++; if (!(q < in->n && (in->s[q] == '-' || name_start(in->s[q]) || starts_escape(in, q)))) return FAIL; } else if...
- `balanced` (function) `src/sel_syntax.c:86` `static size_t balanced(sx_in *in, size_t p, bool *nonempty)` -- /* A quoted string; a raw newline is a bad string, EOF closes it. static size_t string(const sx_in *in, size_t p) {...
- `name_is` (function) `src/sel_syntax.c:106` `static bool name_is(const sx_in *in, size_t a, size_t b, const char *w)`
- `pseudo` (function) `src/sel_syntax.c:116` `static size_t pseudo(sx_in *in, size_t p)`
- `attribute` (function) `src/sel_syntax.c:139` `static size_t attribute(const sx_in *in, size_t p)`
- `ends_compound` (function) `src/sel_syntax.c:175` `static bool ends_compound(const sx_in *in, size_t p)`
- `compound` (function) `src/sel_syntax.c:182` `static size_t compound(sx_in *in, size_t p)`
- `complex_sel` (function) `src/sel_syntax.c:207` `static size_t complex_sel(sx_in *in, size_t p, bool relative)` -- } } while (!ends_compound(in, p)) { unsigned char c = in->s[p]; if (c == '#' || c == '.') p = ident(in, p + 1); else...
- `list` (function) `src/sel_syntax.c:227` `static size_t list(sx_in *in, size_t p, bool nested, bool relative)`
- `sx_valid` (function) `src/sel_syntax.c:237` `int sx_valid(const char *s, size_t n)`


Next: [API_p23.md](API_p23.md)
