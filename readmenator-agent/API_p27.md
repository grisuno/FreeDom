# API (page 27 of 33)
Previous: [API_p26.md](API_p26.md)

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
- `fold_column_gap` (function) `src/pv_inline.c:318` `static void fold_column_gap(const lxb_dom_node_t *el, css_style *cs,
                            ...` -- The gap of a column that flows as block (above) is the space BETWEEN its items (Flexbox 8.1), so every item but the...
- `column_gap_candidate` (function) `src/pv_inline.c:343` `static int column_gap_candidate(const lxb_dom_node_t *el, const css_sheet *sheet,
               ...` -- Cheap prefilter: could fold_column_gap change this element's style?
- `is_layout_container` (function) `src/pv_inline.c:353` `int is_layout_container(const lxb_dom_node_t *el, const css_style *cs,
                          ...` -- Cheap prefilter: could fold_column_gap change this element's style?
- `is_anon_cell_row` (function) `src/pv_inline.c:369` `static int is_anon_cell_row(const lxb_dom_node_t *p, const css_sheet *sheet, pv_style_cache *cache)` -- True iff p's in-flow content is a run of `display: table-cell` children with no row or table around * them: CSS 2.1...
- `is_hidden_input` (function) `src/pv_inline.c:412` `static int is_hidden_input(const lxb_dom_node_t *n)` -- const lxb_dom_node_t *par = el->parent; while (par != NULL && par->type == LXB_DOM_NODE_TYPE_ELEMENT) { const...
- `holds_only` (function) `src/pv_inline.c:422` `static int holds_only(const lxb_dom_node_t *el, const lxb_dom_node_t *inner, const css_sheet *she...` -- Whether everything el renders is inside its descendant `inner`: at each level down to it, the * siblings are blank...
- `css_has_hmargin` (function) `src/pv_inline.c:442` `static int css_has_hmargin(const css_style *cs)` -- if (k->type == LXB_DOM_NODE_TYPE_TEXT) { if (!text_node_is_blank(k)) return 0; } else if (k->type ==...
- `stops_decoration` (function) `src/pv_inline.c:453` `static int stops_decoration(const lxb_dom_node_t *p, const css_style *cs,
                       ...` -- True when the decorations of p's ancestors do not reach its contents (CSS Text Decoration 3 2): an out-of-flow box...
- `item_sizes_itself` (function) `src/pv_inline.c:489` `static int item_sizes_itself(const lxb_dom_node_t *el, const css_style *cs,
                     ...`
- `li_is_list_item` (function) `src/pv_inline.c:505` `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet,
                           ...` -- A marker is generated by a `display:list-item` box (CSS Lists 3 3.1), which is what the UA sheet makes an <li>; an...
- `float_width_px` (function) `src/pv_inline.c:513` `static int float_width_px(const css_style *cs)` -- A marker is generated by a `display:list-item` box (CSS Lists 3 3.1), which is what the UA sheet makes an <li>; an...
- `row_element` (function) `src/pv_inline.c:538` `static const lxb_dom_node_t *row_element(const lxb_dom_node_t *par, const css_sheet *sheet,
     ...` -- The element whose anonymous row the child `p` of `par` would be an item of: the nearest one that * does not merely...
- `is_row_wrapper` (function) `src/pv_inline.c:549` `static int is_row_wrapper(const lxb_dom_node_t *p, const css_style *cs, const css_sheet *sheet,
 ...` -- The element whose anonymous row the child `p` of `par` would be an item of: the nearest one that * does not merely...
- `pv_element_has_before` (function) `src/pv_inline.c:609` `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet,
                            ...` -- True when the element's resolved style carries ::before generated content (spec/css.md ::before/::after: only...
- `has_flow_content` (function) `src/pv_inline.c:622` `int has_flow_content(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet,...`
- `subtree_has_own_text` (function) `src/pv_inline.c:645` `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                   ...` -- True when the subtree holds no non-blank text of its own outside skipped / hidden / closed-details subtrees...
- `is_plain_wrapper` (function) `src/pv_inline.c:667` `static int is_plain_wrapper(const lxb_dom_node_t *c, const css_style *cs)` -- A plain wrapper: a generic container with no decoration and no size of its own, so * it adds nothing to its parent's...
- `element_is_content_leaf_d` (function) `src/pv_inline.c:683` `static int element_is_content_leaf_d(const lxb_dom_node_t *n, const css_sheet *sheet,
           ...`
- `media_has_source` (function) `src/pv_inline.c:709` `int media_has_source(const lxb_dom_node_t *n)` -- Whether a <video>/<audio> names anything to play: its own `src`, or a <source> child with one.
- `element_is_content_leaf` (function) `src/pv_inline.c:723` `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet,
                    ...`
- `area_lines` (function) `src/pv_inline.c:732` `static void area_lines(const css_style *cs, const pv_cont_def *cd, unsigned name, int gl[4])` -- The placement sides gl (column start/end, row start/end) of an item in container cs, as numbers: the lines its...
- `resolve_context` (function) `src/pv_inline.c:753` `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                       ...`
- `node_tag` (function) `src/pv_inline.c:902` `&& node_tag(p) != LXB_TAG_TD && node_tag(p) != LXB_TAG_TH && is_inline_level_style(t, cs);`
- `declares` (function) `src/pv_inline.c:956` `* declares (ua_flow_box);`
- `outermost` (function) `src/pv_inline.c:1072` `* nearest IS the outermost (single-level float, old path). */ cont->float_oid = container_id(float_reg, p);`
- `opens` (function) `src/pv_inline.c:1132` `* painter applies it when the box opens (band/shared context) — seeding
             * it onto ru...`
- `css_inline_boxdeco` (function) `src/pv_inline.c:1197` `css_inline_boxdeco(cs) &&
                           !is_layout_item(p, sheet, style_cache))`
- `box` (function) `src/pv_inline.c:1260` `* box (its own, or one around the inline-level box the run is in),
                         * the...`
- `container` (function) `src/pv_inline.c:1398` `* membership in this container (and none in any container further out,
                 * since i...`
- `walk` (function) `src/pv_inline.c:1537` `* far on this walk (they are all inside this element). */

                        /* The innermo...`
- `float` (function) `src/pv_inline.c:1654` `* genuinely nested float (oid != id) takes the deferred-column path. */
    if (cont->float_oid =...`
- `collapse_ws` (function) `src/pv_inline.c:1705` `char *collapse_ws(const char *s, size_t n)` -- A float is blockified (CSS 2.1 9.7): a run of a floated <span> is the span's, not the * surrounding <p>'s, while a...
- `pv_frame_srcdoc` (function) `src/pv_inline.c:1726` `int pv_frame_srcdoc(const lxb_dom_node_t *n)`
- `pv_frame_marked` (function) `src/pv_inline.c:1732` `int pv_frame_marked(const lxb_dom_node_t *n)`
- `parse_svg_dim` (function) `src/pv_inline.c:1745` `int parse_svg_dim(const lxb_char_t *s, size_t len, double font_px)` -- int pv_frame_marked(const lxb_dom_node_t *n) { if (n == NULL || n->local_name != LXB_TAG_IFRAME) return 0...
- `parse_dim` (function) `src/pv_inline.c:1759` `int parse_dim(const lxb_char_t *s, size_t len)`

## src/pv_links.c
Depends on: `include/freedom_config.h`, `include/page_view.h`, `include/req_meta.h`
- `pv_links_clear` (function) `src/pv_links.c:19` `void pv_links_clear(pv_links *l)`
- `pv_links_href` (function) `src/pv_links.c:29` `int pv_links_href(pv_links *l, const char *href, size_t len)`
- `pv_links_add` (function) `src/pv_links.c:46` `int pv_links_add(pv_links *l, dom_node_id node, int32_t href)`
- `pv_links_find` (function) `src/pv_links.c:59` `const char *pv_links_find(const pv_links *l, dom_node_id node)`
- `list_add` (function) `src/pv_links.c:66` `static int list_add(int32_t **list, size_t *n, size_t *cap, int32_t v)` -- l->entry = g; l->cap = cap; } l->entry[l->n++] = (pv_link_entry){ node, href }; return 0; } const char...
- `list_has` (function) `src/pv_links.c:79` `static int list_has(const pv_links *l, const int32_t *list, size_t n, const char *href)`
- `pv_links_blank_add` (function) `src/pv_links.c:85` `int pv_links_blank_add(pv_links *l, int32_t href)`
- `pv_links_is_blank` (function) `src/pv_links.c:89` `int pv_links_is_blank(const pv_links *l, const char *href)`
- `pv_links_policy_add` (function) `src/pv_links.c:93` `int pv_links_policy_add(pv_links *l, int32_t word)`
- `pv_links_policy` (function) `src/pv_links.c:99` `int pv_links_policy(const pv_links *l, int image, const char *href)`
- `pv_links_copy` (function) `src/pv_links.c:110` `int pv_links_copy(pv_links *dst, const pv_links *src)`
- `rebased` (function) `src/pv_links.c:123` `static const char *rebased(const char *ref, const char *base, pv_resolve_fn f, void *ctx, char *o...` -- int pv_links_copy(pv_links *dst, const pv_links *src) { for (size_t i = 0; i < src->nhref; ++i) if...
- `rebase_dup` (function) `src/pv_links.c:127` `static void rebase_dup(char **s, const char *base, pv_resolve_fn f, void *ctx)`
- `pv_rebase` (function) `src/pv_links.c:136` `void pv_rebase(pv_view *v, const char *base, pv_resolve_fn resolve, void *ctx)`

## src/pv_live.c
Depends on: `include/flat_tree.h`, `src/page_view_internal.h`
- `box_outside_table` (function) `src/pv_live.c:19` `static int box_outside_table(const pv_box_reg *br, int box, const lxb_dom_node_t *table)` -- The first box of the chain from `box` that is the table's own or further out, -1 when none: what * bounds the item...
- `after_wbr` (function) `src/pv_live.c:31` `static int after_wbr(const lxb_dom_node_t *n)` -- The first box of the chain from `box` that is the table's own or further out, -1 when none: what * bounds the item...
- `prefix_zwsp` (function) `src/pv_live.c:42` `static char *prefix_zwsp(const char *s)`
- `line_strut` (function) `src/pv_live.c:53` `static int line_strut(const lxb_dom_node_t *n, const css_style *cs, const pv_container_reg *reg,
...` -- return 0; } static char *prefix_zwsp(const char *s) { size_t n = strlen(s); if (n > SIZE_MAX - 4) return NULL; char...
- `pv_build_live` (function) `src/pv_live.c:64` `pv_status pv_build_live(const hp_document *doc, int js_enabled, int reader,
                     ...`
- `build_tree` (function) `src/pv_live.c:75` `static pv_status build_tree(const hp_document *doc, int js_enabled, int reader,
                 ...`
- `inside` (function) `src/pv_live.c:208` `* page inside (the top one collapses with the first child's margin), so a * margin-only body stays box-less. */...`
- `control` (function) `src/pv_live.c:527` `* caret_color tints the caret of the focused control (2026-07-10). */ pv_set_text_ext(v, &ctl_ext);`
- `px` (function) `src/pv_live.c:709` `* the viewBox extent for intrinsic px (slashdot social-icon balloon). */
                if (iw <...`
- `height` (function) `src/pv_live.c:798` `* times its height (jkanime's donghuas/ovas panes). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);`
- `downstream` (function) `src/pv_live.c:879` `* downstream (rp_evaluate rejects it). A bare <img> * with nothing to show keeps the old skip. */ const css_style...`
- `block_id` (function) `src/pv_live.c:1005` `* box block_id (spec/float.md §7d, slashdot rail): without an * anchor the layout layer cannot position it and it...`
- `URL` (function) `src/pv_live.c:1152` `* path resolves it against the page URL (ln_resolve). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);`
- `content` (function) `src/pv_live.c:1223` `* gate is the SAME as for elements with content (is_block_like + * css_has_boxdeco): whether a box exists is decided...`
- `would` (function) `src/pv_live.c:1677` `* one its text would (bg), like the element's own text. */ pv_set_bgcolor(v, bg);`
- `flow` (function) `src/pv_live.c:1728` `* it is removed from flow (CSS 2.1 9.7), so neither a block change nor * a pending break may flush the band through...`
- `it` (function) `src/pv_live.c:1768` `* only the first line opens it (and collapses its margins). A first * line that follows a newline ending the...`
- `engine` (function) `src/pv_live.c:1864` `* layout engine (contiguous item gather) drops every cell onto its own row and
         * a 2-col...`
- `line` (function) `src/pv_live.c:1873` `* to paint an empty line (Wikipedia: 412 such runs = ~11000px of blank page);`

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
- `ua_hidden_tag` (function) `src/pv_style.c:415` `static int ua_hidden_tag(lxb_tag_id_t t)` -- HTML Rendering 15.3.1: the elements the UA sheet hides, unless the author displays them. * <rp> stays: without ruby...
- `ua_margin_tag` (function) `src/pv_style.c:426` `static int ua_margin_tag(lxb_tag_id_t t)` -- HTML Rendering 15.3.1: the elements the UA sheet hides, unless the author displays them. * <rp> stays: without ruby...
- `edge_child` (function) `src/pv_style.c:437` `static int edge_child(const lxb_dom_node_t *n, int last)` -- } /* An element the UA style sheet gives vertical margins (HTML 15.3.10). static int ua_margin_tag(lxb_tag_id_t t) {...
- `ph_quirk_margins` (function) `src/pv_style.c:449` `static void ph_quirk_margins(const lxb_dom_element_t *el, lxb_tag_id_t t, css_style *cs)` -- /* Nothing but blank text and comments beside n on that side. static int edge_child(const lxb_dom_node_t *n, int...
- `pv_apply_pres_hints` (function) `src/pv_style.c:461` `static void pv_apply_pres_hints(lxb_dom_element_t *el, css_style *cs, const pv_style_cache *cache)` -- /* Quirks mode (HTML 15.3.10): the UA margin that opens <body> or a cell, or closes a cell, is not there. static...
- `css_width_declared` (function) `src/pv_style.c:558` `static int css_width_declared(const css_style *cs)`
- `attr_type_is` (function) `src/pv_style.c:563` `static int attr_type_is(const char *type, size_t tl, const char *want)`
- `input_face` (function) `src/pv_style.c:571` `static ua_face input_face(lxb_dom_element_t *el, lxb_tag_id_t t)`
- `ua_control_box` (function) `src/pv_style.c:590` `static void ua_control_box(css_style *cs, ua_face face)` -- Firefox's forms.css, filled into whatever the author left undeclared.
- `pv_ua_control_def` (function) `src/pv_style.c:630` `void pv_ua_control_def(pv_input_type type, dom_node_id node, pv_box_def *out)`
- `pv_ua_flow_def` (function) `src/pv_style.c:653` `void pv_ua_flow_def(int flow, dom_node_id node, pv_box_def *out)`
- `pv_scheme_init` (function) `src/pv_style.c:665` `void pv_scheme_init(pv_style_cache *cache, lxb_dom_node_t *root, int prefers_dark)`
- `settle_scheme` (function) `src/pv_style.c:686` `static void settle_scheme(css_style *cs, const pv_style_cache *cache, int parent, int is_root)` -- The used colour scheme of an element (it inherits; the root's is the page's) and the system * colours the UA sheet...
- `is_replaced_tag` (function) `src/pv_style.c:697` `static int is_replaced_tag(lxb_tag_id_t t)` -- The used colour scheme of an element (it inherits; the root's is the page's) and the system * colours the UA sheet...
- `column_stretches` (function) `src/pv_style.c:703` `static int column_stretches(const css_style *cs)` -- int dark = s == CSS_CSH_DARK || (s == CSS_CSH_BOTH && cache != NULL && cache->prefers_dark); cs->color_scheme = dark ?
- `blockify_column_item` (function) `src/pv_style.c:711` `static void blockify_column_item(lxb_dom_element_t *el, css_style *cs)` -- An item of such a column is blockified (Display 3 2.7) and, with an auto width and no auto margin, as wide as the...
- `holds_plain_text` (function) `src/pv_style.c:729` `static int holds_plain_text(const lxb_dom_node_t *n)` -- lxb_tag_id_t t = lxb_dom_element_tag_id(el); if (t != LXB_TAG_BUTTON && input_face(el, t) != UA_FACE_NONE) { if...
- `flatten_text_flex` (function) `src/pv_style.c:742` `static void flatten_text_flex(const lxb_dom_element_t *el, css_style *cs, int parent_disp)` -- An `inline-flex` that holds only text has one anonymous item (Flexbox 4): it is the inline-block of * that text, and...
- `legend_child` (function) `src/pv_style.c:759` `static const lxb_dom_node_t *legend_child(const lxb_dom_node_t *fs)` -- cs->content_before_on || cs->content_after_on || parent_disp == CSS_DISP_FLEX || parent_disp == CSS_DISP_GRID ||...
- `ua_legend` (function) `src/pv_style.c:767` `static void ua_legend(const lxb_dom_element_t *el, css_style *cs, const css_style *fs, int behind)` -- UA sheet of a rendered legend: `padding: 0 2px`, as wide as its text, at the top of the fieldset's * border box; the...
- `ua_caption` (function) `src/pv_style.c:789` `static void ua_caption(css_style *cs, const css_style *table)` -- UA sheet of a table's caption (HTML 15.3.8), and the side of the table it goes to: caption-side * inherits, so the...
- `is_list_tag` (function) `src/pv_style.c:797` `static int is_list_tag(lxb_tag_id_t t)`
- `opens_with_element` (function) `src/pv_style.c:803` `static int opens_with_element(const lxb_dom_node_t *n)` -- A paragraph that opens with an element: the line of atoms that may start there is a container of its own, * and the...
- `ua_flow_box` (function) `src/pv_style.c:816` `static void ua_flow_box(const lxb_dom_element_t *el, css_style *cs, double font)` -- UA sheet of the blocks that hold other blocks (HTML 15.3.3, 15.3.7): lists take 1em above and below, none inside...
- `ua_fieldset` (function) `src/pv_style.c:840` `static void ua_fieldset(css_style *cs, double font)` -- UA sheet: fieldset { margin: 0 2px; border: 2px groove; padding: .35em .75em .625em } (HTML 15.3.13), side by side *...
- `instead` (function) `src/pv_style.c:867` `* item that stretches across its container has that width instead (Flexbox 9.8). */
static void p...`
- `pv_resolve_block_sizes` (function) `src/pv_style.c:879` `static pv_def_h pv_resolve_block_sizes(css_style *cs, pv_def_h in)`
- `cached_element_style_ref` (function) `src/pv_style.c:966` `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet,
        ...` -- The same, returning a pointer to the memoized entry instead of a copy: css_style is ~7 KB, and the ancestor/subtree...
- `cached_element_style` (function) `src/pv_style.c:1147` `css_style cached_element_style(lxb_dom_element_t *el, const css_sheet *sheet,
                   ...`
- `inherited_text_color` (function) `src/pv_style.c:1212` `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet,
                    ...` -- The computed `color` of an element: its own declaration, else its nearest ancestor's (`color` inherits). -1 when no...
- `pv_generates_items` (function) `src/pv_style.c:1225` `int pv_generates_items(const css_style *cs)` -- An inline-level flex/grid container (`inline-flex`, `inline-grid`; CSS Display 3 * section 2): an atom of its line...
- `is_inline_container_style` (function) `src/pv_style.c:1229` `int is_inline_container_style(const css_style *cs)`
- `parent_is_author_container` (function) `src/pv_style.c:1240` `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet,
              ...` -- The parent element's own display is flex or grid (an AUTHOR container, as opposed * to the anonymous row synthesised...
- `settle_current_color` (function) `src/pv_style.c:1271` `static void settle_current_color(pv_box_def *d, const lxb_dom_node_t *node,
                     ...` -- A border, outline or shadow whose colour is undeclared or `currentColor` takes the element's computed `color`...
- `clears_floats` (function) `src/pv_style.c:1283` `int clears_floats(const css_style *cs)`
- `gap_clear_of` (function) `src/pv_style.c:1287` `int gap_clear_of(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache)`
- `contains_floats` (function) `src/pv_style.c:1295` `static int contains_floats(const lxb_dom_node_t *node, const css_style *cs,
                     ...` -- } int clears_floats(const css_style *cs) { return cs->clear == CSS_CLEAR_LEFT || cs->clear == CSS_CLEAR_RIGHT ||...
- `box_reg_id_ex` (function) `src/pv_style.c:1320` `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,
               ...`
- `cached_pseudo_style` (function) `src/pv_style.c:1398` `css_style cached_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet,
                    ...` -- The ::before/::after generated box's style of el (spec/page_view.md "Cajas generadas"): resolved against el's...
- `subtree_is_oof` (function) `src/pv_style.c:1424` `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet,
                          pv...` -- True iff the element itself is out of flow (position:absolute/fixed) or descends from one.
- `px_or_0` (function) `src/pv_style.c:1436` `static int px_or_0(int v)`
- `size` (function) `src/pv_style.c:1446` `* viewBox natural size (~100px) instead of the CSS 40px, blowing up flex rows. */
void apply_css_...`
- `frame_zero_size` (function) `src/pv_style.c:1474` `void frame_zero_size(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, int *i...`
- `css_replaced_h_fixed` (function) `src/pv_style.c:1481` `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet,
                         ...` -- } else if (own->height_auto) { ih = (aw > 0 && ah > 0 && *iw > 0) ?
- `builder` (function) `src/pv_style.c:1499` `* unresolvable in this flat builder (no containing width in hand). box-sizing:border-box
 * (the ...`
- `ancestor` (function) `src/pv_style.c:1530` `* box of its nearest positioned ancestor (10.1). Fixed (the viewport) and anything else is indefi...`
- `nearest_ancestor_definite_height` (function) `src/pv_style.c:1567` `int nearest_ancestor_definite_height(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
       ...`
- `parse_pct_attr` (function) `src/pv_style.c:1574` `int parse_pct_attr(const lxb_char_t *s, size_t len)` -- p = p->parent; } } } return 0; } int nearest_ancestor_definite_height(const lxb_dom_node_t *n, const lxb_dom_node_t...
- `css_to_fx_justify` (function) `src/pv_style.c:1591` `int css_to_fx_justify(css_justify j)` -- Maps a css_justify (resolved by the css cascade) to a flex_layout fx_justify. * Unset / start / unknown all fall to...
- `pv_cached_vars` (function) `src/pv_style.c:1604` `const cvr_chain *pv_cached_vars(const pv_style_cache *c, const lxb_dom_node_t *n)`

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
Depends on: `include/box_style.h`, `include/css.h`, `include/data_url.h`, `include/render_doc.h`, `include/req_meta.h`, `include/url.h`, `include/util.h`
- `utf8_sanitized_dup` (function) `src/render_doc.c:29` `static char *utf8_sanitized_dup(const char *s)`
- `rd_push` (function) `src/render_doc.c:61` `static int rd_push(rd_doc *d, rd_kind kind, int heading_level, int block_break,
                 ...` -- Appends one block, taking owned copies of text (required) and href (optional). * Returns 0 on success, -1 on...
- `rd_copy_font` (function) `src/render_doc.c:228` `static int rd_copy_font(rd_block *lb, const pv_run *r)` -- The author font of a run (size, family bucket, @font-face, named list).
- `copy_structure` (function) `src/render_doc.c:244` `static void copy_structure(rd_block *lb, const pv_run *r)` -- Where a run sits in its flex/grid containers and floats: page structure, the same for text and for * replaced runs...
- `rd_push_input` (function) `src/render_doc.c:299` `static int rd_push_input(rd_doc *d, int block_break, const pv_run *r)` -- Appends an RD_INPUT block, copying text (placeholder/label), the form action * (href), and the control name/value.
- `place` (function) `src/render_doc.c:327` `* judges it under the exact same policy an <img> already goes through: a data: * URI is judged in place (never...`
- `resolve_image_decision` (function) `src/render_doc.c:337` `static rdp_img_decision resolve_image_decision(rdp_caps caps, const char *top_level_url,
        ...` -- Resolves raw_src (possibly relative, or a data: URI) against top_level_url and judges it under the exact same policy...
- `too` (function) `src/render_doc.c:375` `* that would not fit is cleared too (never truncated-and-fetched). */
static void gate_box_image_...`
- `ua_box_keep` (function) `src/render_doc.c:393` `static void ua_box_keep(pv_input_type type, const pv_view *view, size_t i, int *map, pv_box_def *...` -- const char *data = dr_find(d->canv != NULL ? &d->canv->data : NULL, url); if (data == NULL ||...
- `ua_controls` (function) `src/render_doc.c:402` `static int ua_controls(rd_doc *d, const pv_view *view)` -- The controls of a page rendered without author CSS (spec/page_view.md "Controles sin CSS de autor"): each keeps the...
- `rd_build` (function) `src/render_doc.c:501` `rd_status rd_build(const pv_view *view, rdp_caps caps,
                   const char *top_level_u...`
- `unset` (function) `src/render_doc.c:875` `* background paints as if unset (no border/box-shadow-style * "broken image" placeholder) -- it is decoration, not...`
- `rd_free` (function) `src/render_doc.c:915` `void rd_free(rd_doc *d)`
- `rd_image_url` (function) `src/render_doc.c:933` `const char *rd_image_url(const rd_doc *d, const char *url)`
- `rd_image_rpolicy` (function) `src/render_doc.c:937` `int rd_image_rpolicy(const rd_doc *d, const char *url)`
- `rd_canvas_find` (function) `src/render_doc.c:947` `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href)`
- `rd_link_of` (function) `src/render_doc.c:952` `const char *rd_link_of(const rd_doc *d, dom_node_id node)`
- `rd_link_blank` (function) `src/render_doc.c:956` `int rd_link_blank(const rd_doc *d, const char *href)`
- `rd_link_rpolicy` (function) `src/render_doc.c:960` `int rd_link_rpolicy(const rd_doc *d, const char *href)`
- `rd_count` (function) `src/render_doc.c:964` `size_t rd_count(const rd_doc *d)`
- `rd_at` (function) `src/render_doc.c:968` `const rd_block *rd_at(const rd_doc *d, size_t i)`
- `rd_box_count` (function) `src/render_doc.c:973` `size_t rd_box_count(const rd_doc *d)`
- `rd_box_at` (function) `src/render_doc.c:977` `const pv_box_def *rd_box_at(const rd_doc *d, size_t i)`
- `rd_motion` (function) `src/render_doc.c:982` `const cmo_table *rd_motion(const rd_doc *d)`
- `rd_motion_show` (function) `src/render_doc.c:986` `void rd_motion_show(rd_doc *d, const mo_state *s)`
- `rd_cont_count` (function) `src/render_doc.c:992` `size_t rd_cont_count(const rd_doc *d)`
- `rd_cont_at` (function) `src/render_doc.c:996` `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i)`
- `rd_kind_name` (function) `src/render_doc.c:1001` `const char *rd_kind_name(rd_kind k)`
- `rd_block_heading_level` (function) `src/render_doc.c:1015` `int rd_block_heading_level(const rd_block *b)`
- `rd_block_tag` (function) `src/render_doc.c:1026` `const char *rd_block_tag(const rd_block *b)`
- `rd_input_label` (function) `src/render_doc.c:1056` `const char *rd_input_label(int input_type)`
- `rd_input_invisible` (function) `src/render_doc.c:1077` `int rd_input_invisible(int input_type)`
- `rd_image_label` (function) `src/render_doc.c:1081` `const char *rd_image_label(rdp_img_decision d)`
- `rd_image_fail_label` (function) `src/render_doc.c:1092` `const char *rd_image_fail_label(img_fail_reason reason)`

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
- `rqm_accept` (function) `src/req_meta.c:39` `const char *rqm_accept(rqm_dest d)`
- `rqm_dest_token` (function) `src/req_meta.c:40` `const char *rqm_dest_token(rqm_dest d)`
- `rqm_mode` (function) `src/req_meta.c:41` `const char *rqm_mode(rqm_dest d)`
- `rqm_priority` (function) `src/req_meta.c:42` `const char *rqm_priority(rqm_dest d)`
- `rqm_dest_line` (function) `src/req_meta.c:43` `const char *rqm_dest_line(rqm_dest d)`
- `rqm_is_navigation` (function) `src/req_meta.c:44` `int rqm_is_navigation(rqm_dest d)`
- `authority_of` (function) `src/req_meta.c:47` `static int authority_of(const char *url, const char **scheme, const char **a, const char **b)` -- }; static const struct dest_row *row_of(rqm_dest d) { return &ROWS[((unsigned)d < (unsigned)RQM_DEST_COUNT) ? d...
- `rqm_origin_of` (function) `src/req_meta.c:64` `int rqm_origin_of(const char *url, char *out, size_t cap)`
- `rqm_site_of` (function) `src/req_meta.c:89` `rqm_site rqm_site_of(const char *initiator, const char *target)`
- `rqm_site_token` (function) `src/req_meta.c:100` `const char *rqm_site_token(rqm_site s)`
- `origin_is_overlay` (function) `src/req_meta.c:111` `static int origin_is_overlay(const char *origin)` -- return rp_same_site(oi, ot) ?
- `origin_only` (function) `src/req_meta.c:120` `static int origin_only(const char *oi, char *out, size_t cap)` -- } return "cross-site"; } /* An overlay service never tells another origin that the user came from it. static int...
- `full_url` (function) `src/req_meta.c:130` `static int full_url(const char *initiator, const char *oi, char *out, size_t cap)` -- The initiator's URL without credentials or fragment (Referrer Policy 8.4); a path that is not * plain ASCII or does...
- `rqm_referer_policy` (function) `src/req_meta.c:146` `int rqm_referer_policy(const char *initiator, const char *target, int share, rqm_rpolicy p,
     ...`
- `rqm_referer` (function) `src/req_meta.c:173` `int rqm_referer(const char *initiator, const char *target, int share, char *out, size_t cap)`
- `ws_char` (function) `src/req_meta.c:182` `static int ws_char(char c)`
- `rp_token` (function) `src/req_meta.c:185` `static rqm_rpolicy rp_token(const char *s, size_t n)` -- } int rqm_referer(const char *initiator, const char *target, int share, char *out, size_t cap) { return...
- `rqm_rp_parse` (function) `src/req_meta.c:193` `rqm_rpolicy rqm_rp_parse(const char *s, size_t n)`
- `rqm_rp_meta` (function) `src/req_meta.c:207` `rqm_rpolicy rqm_rp_meta(const char *s, size_t n)`
- `attr_of` (function) `src/req_meta.c:223` `static int attr_of(const char *p, const char *e, const char *name, const char **v, size_t *vn)` -- for (size_t i = 0; i < n; ++i) if (s[i] == ',') return RQM_RP_UNSET; static const struct { const char *k...
- `rqm_rp_from_html` (function) `src/req_meta.c:254` `rqm_rpolicy rqm_rp_from_html(const char *html, size_t n)`
- `rqm_rp_from_headers` (function) `src/req_meta.c:285` `rqm_rpolicy rqm_rp_from_headers(const char *lines)`
- `rqm_rp_document` (function) `src/req_meta.c:299` `rqm_rpolicy rqm_rp_document(rqm_rpolicy header, const char *html, size_t n)`
- `rqm_origin` (function) `src/req_meta.c:304` `int rqm_origin(const char *initiator, const char *target, rqm_dest d, const char *method,
       ...`
- `nonce_ch` (function) `src/req_meta.c:324` `static int nonce_ch(char c)`
- `rqm_take_ask` (function) `src/req_meta.c:326` `const char *rqm_take_ask(const char *block, rqm_ask *a)`
- `rqm_take_dest` (function) `src/req_meta.c:352` `const char *rqm_take_dest(const char *block, rqm_dest *d)`
- `rqm_ask_line` (function) `src/req_meta.c:359` `const char *rqm_ask_line(rqm_dest d, const char *nonce, int inserted, int own_rp, char out[RQM_NO...`
- `rqm_after_redirect` (function) `src/req_meta.c:377` `int rqm_after_redirect(const char *initiator, const char *asked, int share, const char *headers, ...`
- `rqm_ask_rpolicy` (function) `src/req_meta.c:388` `int rqm_ask_rpolicy(const rqm_ask *a, int document)`
- `rqm_rp_attr` (function) `src/req_meta.c:390` `rqm_rpolicy rqm_rp_attr(const char *s, size_t n)`
- `rqm_ask_own` (function) `src/req_meta.c:392` `int rqm_ask_own(rqm_ask *out, const rqm_ask *a)`
- `rqm_ask_free` (function) `src/req_meta.c:403` `void rqm_ask_free(rqm_ask *a)`
- `rqm_set_ask` (function) `src/req_meta.c:412` `rqm_ask rqm_set_ask(rqm_ask a)`
- `rqm_get_ask` (function) `src/req_meta.c:413` `rqm_ask rqm_get_ask(void)`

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

## src/resource_gate.c
Depends on: `include/resource_gate.h`
- `trim` (function) `src/resource_gate.c:11` `static span trim(const char *p, size_t n)`
- `is` (function) `src/resource_gate.c:17` `static int is(span s, const char *word)`
- `header` (function) `src/resource_gate.c:22` `static span header(const char *lines, const char *name, int *count)` -- typedef struct { const char *p; size_t n; } span; static span trim(const char *p, size_t n) { while (n > 0 &&...
- `is_js` (function) `src/resource_gate.c:35` `static int is_js(span t)`
- `type_ok` (function) `src/resource_gate.c:47` `static int type_ok(rqm_dest dest, const char *ctype, const char *headers)`
- `policy_ok` (function) `src/resource_gate.c:60` `static int policy_ok(rqm_dest dest, const char *initiator, const char *url, const char *headers)`
- `rsg_admits` (function) `src/resource_gate.c:71` `int rsg_admits(rqm_dest dest, const char *initiator, const char *url, const char *ctype, const ch...`
- `rsg_coop` (function) `src/resource_gate.c:75` `rsg_coop_policy rsg_coop(const char *headers)`
- `rsg_coop_keeps` (function) `src/resource_gate.c:88` `int rsg_coop_keeps(rsg_coop_policy prev, const char *prev_origin, int fresh, rsg_coop_policy next...`
- `rsg_coop_hop` (function) `src/resource_gate.c:96` `void rsg_coop_hop(rsg_coop_hops *h, const char *from, const char *headers)`
- `rsg_coop_keeps_via` (function) `src/resource_gate.c:102` `int rsg_coop_keeps_via(rsg_coop_policy prev, const char *prev_origin, int fresh, const rsg_coop_h...`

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


Next: [API_p28.md](API_p28.md)
