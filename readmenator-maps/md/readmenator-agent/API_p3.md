# API (page 3 of 16)
Previous: [API_p2.md](API_p2.md)

## gui/browser_ui.c (continued)
- `convention` (function) `gui/browser_ui.c:14411` `* on the 3D bevel convention (light top/left, dark right/bottom). */ int is_3d = (style == CSS_BST_GROOVE || style...`
- `set_rgb` (function) `gui/browser_ui.c:14425` `set_rgb(cr, (ui_rgb)`
- `cairo_set_dash` (function) `gui/browser_ui.c:14449` `cairo_set_dash(cr, (double[])`
- `cairo_set_dash` (function) `gui/browser_ui.c:14452` `cairo_set_dash(cr, (double[])`
- `paint_deco_line` (function) `gui/browser_ui.c:14510` `static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,
                       ...` -- Paints one text-decoration line at a given y.
- `cairo_set_dash` (function) `gui/browser_ui.c:14544` `cairo_set_dash(cr, (double[])`
- `cairo_set_dash` (function) `gui/browser_ui.c:14546` `cairo_set_dash(cr, (double[])`
- `identically` (function) `gui/browser_ui.c:14557` `* and the PDF exporter so both render identically (same fonts, colours, emphasis, * links and backgrounds). band_w...`
- `paint_svg_at` (function) `gui/browser_ui.c:14565` `static void paint_svg_at(cairo_t *cr, const rd_block *blk, int cur,
                         doub...` -- Draws one SVG block into an arbitrary rect.
- `replaced_current_color` (function) `gui/browser_ui.c:14585` `static int replaced_current_color(const browser_window *w, const rd_block *blk)` -- Resolves currentColor for a replaced element: the run's own author colour when it has one, else the theme's text...
- `paint_inline_replaced` (function) `gui/browser_ui.c:14594` `static void paint_inline_replaced(cairo_t *cr, browser_window *w,
                               ...` -- Resolves currentColor for a replaced element: the run's own author colour when it has one, else the theme's text...
- `exactly` (function) `gui/browser_ui.c:14606` `* the resolved size exactly (like the SVG path above): routing through * paint_image_row would re-resolve a % width...`
- `fip_lower` (function) `gui/browser_ui.c:14633` `static size_t fip_lower(const browser_window *w, uintptr_t addr)` -- Row painting modes: the block-level BAND (a banner or the row's background) and the row's CONTENT.
- `fip_paint_frag` (function) `gui/browser_ui.c:14644` `static void fip_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,
              ...` -- Highlights the parts of fragment f that are matches, behind its glyphs.
- `fip_clear_hits` (function) `gui/browser_ui.c:14665` `static void fip_clear_hits(browser_window *w)`
- `fip_hit_cmp` (function) `gui/browser_ui.c:14676` `static int fip_hit_cmp(const void *a, const void *b)`
- `fip_collect` (function) `gui/browser_ui.c:14682` `static void fip_collect(const rc_layout *L, double dy, ft_piece *p, double *ys, size_t cap,
     ...` -- w->fip_hits = NULL; w->fip_y = NULL; w->fip_nhit = 0; w->fip_total = 0; w->fip_cur = -1; w->fip_trunc = 0; } static...
- `fip_sync` (function) `gui/browser_ui.c:14704` `static void fip_sync(browser_window *w, const rc_layout *L)` -- Recomputes the matches against layout L when the query, the layout or the document * changed.
- `fip_reveal` (function) `gui/browser_ui.c:14754` `static void fip_reveal(browser_window *w, double content_h)` -- } qsort(w->fip_hits, ns, sizeof *w->fip_hits, fip_hit_cmp); for (size_t i = 0; i < nm; ++i) w->fip_y[i] =...
- `paint_content_row` (function) `gui/browser_ui.c:14772` `static void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,
               ...`
- `paint_content_row_ex` (function) `gui/browser_ui.c:14778` `static void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,
            ...`
- `bg` (function) `gui/browser_ui.c:14835` `* its own DISTINCT bg (an inline span highlight) still paints. */ int own_bid = row_owner_block_id(L, r);`
- `ov_box_clips` (function) `gui/browser_ui.c:14992` `static int ov_box_clips(const pv_box_def *d)` -- Returns nonzero if a box clips content on either axis (single predicate with * the layout path's close_top_box...
- `ov_collect_chain` (function) `gui/browser_ui.c:14999` `static int ov_collect_chain(const rd_doc *doc, int block_id, int *out, int cap)` -- Walks the ancestor chain of block_id and collects overflow:hidden box IDs * into out[] (outermost first).
- `ov_box_bounds` (function) `gui/browser_ui.c:15025` `static int ov_box_bounds(const rc_layout *L, int bid, rc_box *out)` -- Fills *out (x/top/w/h only) with the UNION of every rc_box fragment carrying block_id bid, returning 1 if any exists.
- `ov_content_rect` (function) `gui/browser_ui.c:15051` `static void ov_content_rect(const rc_box *bx, const pv_box_def *d,
                            do...` -- Computes the PADDING-box rect (in page coords: y, x, w, h) of a box: the region overflow clips to (CSS Overflow 3...
- `rows` (function) `gui/browser_ui.c:15066` `* RC_IMAGE rows (see its declaration);`
- `fragment` (function) `gui/browser_ui.c:15067` `* first fragment (rc_frag.block_id, stamped at flow_emit_frag time) -- using
 * blk->block_id alo...`
- `box_forms_stacking_context` (function) `gui/browser_ui.c:15122` `static int box_forms_stacking_context(const pv_box_def *def)` -- Does this box need its own offscreen compositing group?
- `bui_skew_tan` (function) `gui/browser_ui.c:15166` `static double bui_skew_tan(int deg)` -- transform (M1.2 translate; M1.2b scale/rotate; M1.2c skew + origin): builds the box's full 2D affine transform...
- `box_transform_matrix` (function) `gui/browser_ui.c:15173` `static int box_transform_matrix(const pv_box_def *def, double box_x, double box_y,
              ...`
- `bui_blend_operator` (function) `gui/browser_ui.c:15301` `static cairo_operator_t bui_blend_operator(int mix_blend)` -- Maps CSS mix-blend-mode to the Cairo compositing operator used when a box's offscreen group is blended back over its...
- `bui_gaussian_blur_surface` (function) `gui/browser_ui.c:15327` `static void bui_gaussian_blur_surface(cairo_surface_t *surf, double sigma)` -- Gaussian blur of a premultiplied ARGB32 surface, standard deviation `sigma` px, in place (CSS Filter Effects 1...
- `bui_paint_backdrop_blur` (function) `gui/browser_ui.c:15370` `static void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def,
                         ...` -- backdrop-filter: blur (2026-07-19, glassmorphism v1).
- `bui_mask_ref_rect` (function) `gui/browser_ui.c:15440` `static int bui_mask_ref_rect(const rc_layout *L, int ref, rc_box *out)` -- The layout rect (x, y, w, h) and rc_box of box `ref`, found among the in-flow boxes or the * positioned ones; 0 when...
- `bui_build_mask` (function) `gui/browser_ui.c:15456` `static cairo_surface_t *bui_build_mask(const pv_box_def *def, const rc_box *bx_in,
              ...`
- `bui_pop_group_composite` (function) `gui/browser_ui.c:15572` `static void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, uint64_t elapsed_ms,
    ...` -- Composites the currently-pushed group back onto cr using def's opacity/mix-blend (the group must already be open via...
- `made` (function) `gui/browser_ui.c:15637` `* its zero channels made (255,255,255,alpha 0) -- an invalid * premultiplied value Cairo composites as ADDITIVE...`
- `the` (function) `gui/browser_ui.c:15741` `* the (already filtered) group with the shadow color, blur it, and * paint it under the group at the declared offset...`
- `limits` (function) `gui/browser_ui.c:15827` `* documents narrower v1 limits (no overflow:hidden, no negative z-index). A box
 * grouped this w...`
- `paint_box_decoration_grouped` (function) `gui/browser_ui.c:15896` `static void paint_box_decoration_grouped(cairo_t *cr, browser_window *w,
                        ...`
- `fill` (function) `gui/browser_ui.c:15926` `* fill (paint_content_row's r->bg_rgb branch) cascades the SAME author * background-color as the box, but paints in...`
- `paint_box_and_direct_rows` (function) `gui/browser_ui.c:15937` `static void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L,
       ...` -- (blk->block_id match), together, when the box forms a stacking context -- so a translucent/blended box's background...
- `bui_pop_group_composite` (function) `gui/browser_ui.c:16014` `bui_pop_group_composite(cr, def, now_ms() - w->page_load_mono_ms, bx, left, origin,
             ...`
- `compositing` (function) `gui/browser_ui.c:16030` `* * Group compositing (M1.1 increments 3-4): a box that forms a CSS stacking context * (box_forms_stacking_context...`
- `pinned_dy_at` (function) `gui/browser_ui.c:16071` `static double pinned_dy_at(const browser_window *w, int box_index, double pin)` -- The scroll a viewport-pinned box adds back to the page origin in this frame: the window's pin_dy for a box...
- `pinned_dy` (function) `gui/browser_ui.c:16076` `static double pinned_dy(const browser_window *w, int box_index)`
- `sub_defer_root` (function) `gui/browser_ui.c:16083` `static int sub_defer_root(const rd_doc *doc, int box, int anchor)` -- The outermost box between `box` (inclusive) and `anchor` (exclusive) that is an in-flow positioned box with a...
- `box_within` (function) `gui/browser_ui.c:16095` `static int box_within(const rd_doc *doc, int box, int root)`
- `paint_oof_sub` (function) `gui/browser_ui.c:16106` `static void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub,
                ...` -- only_root < 0: the whole sub-layout, except (when the layer is collecting, sub_defer_on) the * positive-z subtrees...
- `paint_positioned_one` (function) `gui/browser_ui.c:16173` `static void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th,
            ...`
- `box` (function) `gui/browser_ui.c:16322` `* content belongs to that box (painted by its own positioned entry). */
    if (sub == NULL)`
- `paint_owned_negz` (function) `gui/browser_ui.c:16427` `static void paint_owned_negz(cairo_t *cr, browser_window *w, rc_layout *L, double left,
         ...` -- Paints the negative-z positioned boxes owned by stacking-context box `owner`, right after * that box's own...
- `paint_nested_children` (function) `gui/browser_ui.c:16443` `static void paint_nested_children(cairo_t *cr, browser_window *w,
                               ...` -- R6: recursively paints child boxes of `parent_id` that form stacking contexts, inside the parent's already-open...
- `bui_pop_group_composite` (function) `gui/browser_ui.c:16466` `bui_pop_group_composite(cr, cdef, now_ms() - w->page_load_mono_ms, &L->boxes[j], left, origin,
  ...`
- `geom_from_layout` (function) `gui/browser_ui.c:16488` `static void geom_from_layout(const rd_doc *doc, const rc_layout *L, double left,
                ...` -- One rect per element from a final layout, in document coordinates (spec/js_geom.md): every text fragment under its...
- `publish_geometry` (function) `gui/browser_ui.c:16522` `static void publish_geometry(browser_window *w, const rc_layout *L, double left,
                ...` -- Hands the window's final layout to a TRUSTED page's JS.
- `defer_root_z` (function) `gui/browser_ui.c:16584` `static int defer_root_z(const rd_doc *doc, size_t root)` -- if (!bx->canvas_bg || bx->bg_rgb < 0 || bx->canvas_done) continue; double a = (bx->bg_alpha != PV_LEN_UNSET) ?
- `defer_root_before` (function) `gui/browser_ui.c:16590` `static int defer_root_before(const rd_doc *doc, const rc_layout *L, size_t a, size_t b)` -- cairo_paint(cr); cairo_restore(cr); bx->canvas_done = 1; return; } } /* The z-index a deferred root paints at (auto...
- `paint_positioned_layer` (function) `gui/browser_ui.c:16623` `static void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th,
          ...`
- `flow_box_of` (function) `gui/browser_ui.c:16703` `static const rc_box *flow_box_of(const screen_flow_ctx *c, int bid)` -- Frame index (spec/group_index.md), NULL = full scans (same result, slower): boxes and * rows grouped by deferred...
- `flow_index_build` (function) `gui/browser_ui.c:16717` `static void flow_index_build(screen_flow_ctx *c, void **blob)` -- Builds the frame index into c (spec/group_index.md); on any allocation failure the * index stays NULL and the passes...
- `flow_index_free` (function) `gui/browser_ui.c:16781` `static void flow_index_free(void **blob)`
- `paint_screen_inflow` (function) `gui/browser_ui.c:16790` `static void paint_screen_inflow(const screen_flow_ctx *c, int only_root)` -- Paints the in-flow boxes and rows the pass `only_root` serves (see defer_wants): * -1 = everything that is not...
- `bui_pop_group_composite` (function) `gui/browser_ui.c:16875` `bui_pop_group_composite(cr, def, now_ms() - w->page_load_mono_ms, bx, left, origin,
             ...`
- `lazy_slot` (function) `gui/browser_ui.c:16920` `static ui_image *lazy_slot(browser_window *w, const char *href, size_t *idx)`
- `once` (function) `gui/browser_ui.c:16972` `* box the layout never placed loads at once (fail open);`
- `load_lazy_bg_images` (function) `gui/browser_ui.c:16973` `static void load_lazy_bg_images(browser_window *w, const rc_layout *L, double origin,
           ...` -- Fetches the deferred CSS background-images whose box is near the viewport (spec/lazy_load.md).
- `paint_screen_deferred` (function) `gui/browser_ui.c:17005` `static void paint_screen_deferred(void *ctx, int root)`
- `gui_prof_now_ms` (function) `gui/browser_ui.c:17010` `static double gui_prof_now_ms(void)` -- if (twin != NULL) { slot->surface = cairo_surface_reference(twin->surface); slot->nat_w = twin->nat_w; slot->nat_h =...
- `gui_prof_log` (function) `gui/browser_ui.c:17015` `static void gui_prof_log(const char *what, double ms)`
- `layout_key_build` (function) `gui/browser_ui.c:17026` `static void layout_key_build(const browser_window *w, double content_w, double content_h,
       ...` -- Every input layout_doc + position_doc read, observed into k: the document and its serial, the sizes, the whole theme...
- `layout_diff` (function) `gui/browser_ui.c:17070` `static const char *layout_diff(const rc_layout *a, const rc_layout *b)` -- First difference between two layouts of the same inputs, or NULL when they are the same * geometry: the differential...
- `layout_for_frame` (function) `gui/browser_ui.c:17110` `static rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w,
            ...` -- Lays the document out for this frame and returns the layout to paint: the retained one when every observed input is...
- `layout_cache_free` (function) `gui/browser_ui.c:17151` `static void layout_cache_free(browser_window *w)` -- } rc_free(L); ++w->lc_gen; double prof_t0 = gui_prof_now_ms(); layout_doc(cr, w, content_w, L); double prof_t1 =...
- `frame_undo_restore` (function) `gui/browser_ui.c:17170` `static void frame_undo_restore(rc_layout *L, frame_undo *u)`
- `paint_structured` (function) `gui/browser_ui.c:17181` `static void paint_structured(cairo_t *cr, browser_window *w, double content_top,
                ...`
- `write_doc_pdf` (function) `gui/browser_ui.c:17343` `static long write_doc_pdf(browser_window *w, const char *path)` -- Writes the window's current laid-out document to a vector PDF at `path`, paginated to US Letter.
- `export_pdf` (function) `gui/browser_ui.c:17453` `static void export_pdf(browser_window *w)`
- `ui_render_viewport_w` (function) `gui/browser_ui.c:17508` `int ui_render_viewport_w(void)`
- `paint_png_inflow` (function) `gui/browser_ui.c:17537` `static void paint_png_inflow(const png_flow_ctx *c, int only_root)` -- Paints the in-flow boxes and rows the pass `only_root` serves (see defer_wants): -1 = everything that is not...
- `paint_png_deferred` (function) `gui/browser_ui.c:17574` `static void paint_png_deferred(void *ctx, int root)`
- `paint_doc_surface` (function) `gui/browser_ui.c:17605` `static cairo_surface_t *paint_doc_surface(browser_window *w, double page_w, double png_margin,
  ...`
- `write_doc_png` (function) `gui/browser_ui.c:17694` `static long write_doc_png(browser_window *w, const char *path)`
- `render_frame_surface` (function) `gui/browser_ui.c:17706` `static cairo_surface_t *render_frame_surface(const pv_view *view, tab *ft, const char *url,
     ...` -- Renders a frame's document at its box size: a white canvas bw x bh with the page laid out at * that width from the...
- `live_frame_view` (function) `gui/browser_ui.c:17757` `static const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft,
      ...` -- The live frame document a freedom-frame: block names (NULL when none is loaded): its src * resolves against the top...
- `fill_frame_slot` (function) `gui/browser_ui.c:17771` `static void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot,
               ...`
- `refresh_canvas_slots` (function) `gui/browser_ui.c:17804` `static void refresh_canvas_slots(browser_window *w)`
- `ensure_image_slots` (function) `gui/browser_ui.c:17822` `static int ensure_image_slots(browser_window *w)` -- The document changed after the load that sized w->images: a script inserted an image, or a live frame was marked by...
- `ensure_bg_slots` (function) `gui/browser_ui.c:17852` `static void ensure_bg_slots(browser_window *w)` -- The same for CSS backgrounds: a class a script set can name an image nothing asked for yet.
- `image_fill` (function) `gui/browser_ui.c:17883` `static void image_fill(const il_result *r, cairo_surface_t *surf, ui_image *im, size_t nim,
     ...` -- ui_bg_image *g = (ui_bg_image *)realloc(w->bg_images, (w->bg_image_count + 1) * sizeof *g); if (g == NULL) return...
- `frame_image_land` (function) `gui/browser_ui.c:17909` `static int frame_image_land(page_live *l, const il_result *r, cairo_surface_t *surf)` -- if (bg[i].deferred != IMG_ASKED || strcmp(bg[i].url, r->href) != 0) continue; bg[i].deferred = IMG_SETTLED; if (surf...
- `images_land` (function) `gui/browser_ui.c:17923` `static void images_land(browser_window *w)` -- static int frame_image_land(page_live *l, const il_result *r, cairo_surface_t *surf) { size_t i = 0; while (i <...
- `refresh_frame_images` (function) `gui/browser_ui.c:17948` `static void refresh_frame_images(browser_window *w)`
- `export_png` (function) `gui/browser_ui.c:17972` `static void export_png(browser_window *w)`
- `caller` (function) `gui/browser_ui.c:18006` `* caller (freedom.c --download-pdf) owns the fetch/parse pipeline and supplies the
 * out_path ve...`
- `ui_render_png` (function) `gui/browser_ui.c:18029` `ui_status ui_render_png(const rd_doc *doc, const char *out_path, long *out_h)` -- Headless PNG export (no Wayland; see include/ui.h).
- `origin` (function) `gui/browser_ui.c:18085` `* top_url is the page origin (https or file://);`
- `render_doc_images` (function) `gui/browser_ui.c:18089` `static ui_status render_doc_images(const rd_doc *doc, tab *t, const char *top_url,
              ...` -- Headless PNG/PDF export WITH image decoding (see include/ui.h).
- `ui_render_png_images` (function) `gui/browser_ui.c:18122` `ui_status ui_render_png_images(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
- `ui_render_png_frames` (function) `gui/browser_ui.c:18128` `ui_status ui_render_png_frames(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
- `ui_render_pdf_images` (function) `gui/browser_ui.c:18134` `ui_status ui_render_pdf_images(const rd_doc *doc, tab *t, const char *top_url,
                  ...`
- `ui_dump_layout` (function) `gui/browser_ui.c:18149` `ui_status ui_dump_layout(const rd_doc *doc)` -- Headless layout dump: runs the same layout_doc + position_doc pass as the on-screen/PNG renderer and prints the...
- `in` (function) `gui/browser_ui.c:18171` `* a line landed in (Stage 3), which no other dump shows. Text stays out (it is * --dump-dom's job);`
- `hit_layout` (function) `gui/browser_ui.c:18229` `static const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w,
            ...`
- `hit_layout_done` (function) `gui/browser_ui.c:18239` `static void hit_layout_done(rc_layout *own, int owned)`
- `hit_scroll` (function) `gui/browser_ui.c:18245` `static double hit_scroll(const browser_window *w, const rc_layout *L, double content_h)` -- The scroll the last frame was painted at: w->scroll clamped to the page, exactly as * paint_structured clamps it, so...
- `hit_layout_rows` (function) `gui/browser_ui.c:18256` `static int hit_layout_rows(const browser_window *w, const rc_layout *L, double px, double py,
   ...` -- Text rows of one layout (the page flow or a positioned box's sub-layout) under * (px, py), with the same alignment...
- `hit_text_frags` (function) `gui/browser_ui.c:18295` `static int hit_text_frags(const browser_window *w, const rc_layout *L, double px, double py,
    ...` -- The text fragment under (px, py) in paint order, topmost first: positioned boxes with z >= 0 (their sub-layouts, a...
- `hit_href` (function) `gui/browser_ui.c:18316` `static int hit_href(void *ctx, const browser_window *w, const rc_frag *f)`
- `link_at_point` (function) `gui/browser_ui.c:18323` `static const char *link_at_point(browser_window *w, double px, double py)`
- `video_at_point` (function) `gui/browser_ui.c:18369` `static const char *video_at_point(browser_window *w, double px, double py,
                      ...` -- The video a click at (px,py) plays, or NULL: a <video> row under the cursor, or a live frame box (an embedded...
- `resolve_box_cursor` (function) `gui/browser_ui.c:18417` `static int resolve_box_cursor(const rd_doc *doc, int block_id)` -- First non-unset author `cursor` on block_id's box or an ancestor (nearest wins, like the rest of the box-decoration...
- `box_pointer_events_none` (function) `gui/browser_ui.c:18431` `static int box_pointer_events_none(const rd_doc *doc, int block_id)` -- True when author `pointer-events: none` removes block_id's content from hit-testing (2026-07-10): the nearest box in...
- `hit_cursor` (function) `gui/browser_ui.c:18447` `static int hit_cursor(void *ctx, const browser_window *w, const rc_frag *f)` -- Returns the resolved author `cursor` (css_cursor) at (px, py), or CSS_CUR_UNSET when outside content / no box sets one.
- `cursor_at_point` (function) `gui/browser_ui.c:18452` `static int cursor_at_point(browser_window *w, double px, double py)`
- `box_node_at` (function) `gui/browser_ui.c:18494` `static dom_node_id box_node_at(const browser_window *w, const rc_layout *L, double px, double py, double origin...`
- `node_at_point` (function) `gui/browser_ui.c:18497` `static dom_node_id node_at_point(browser_window *w, double px, double py)`
- `Firefox` (function) `gui/browser_ui.c:18505` `* on its face does in Firefox (spec/page_view.md, tanda 40). */
static const rd_block *submit_pro...`
- `hit_node` (function) `gui/browser_ui.c:18529` `static int hit_node(void *ctx, const browser_window *w, const rc_frag *f)`
- `frag_at_point` (function) `gui/browser_ui.c:18538` `static dom_node_id frag_at_point(browser_window *w, double px, double py,
                       ...`
- `box_rects` (function) `gui/browser_ui.c:18571` `static size_t box_rects(const browser_window *w, const rc_layout *L, double origin, double left,
...` -- Collects the placed boxes of one layout (flow boxes, then positioned ones with their own * sub-layouts) as bh_rects...
- `frame_node_at` (function) `gui/browser_ui.c:18617` `static dom_node_id frame_node_at(const pv_view *view, const char *url, int bw, int bh,
          ...`
- `frame_row_hit` (function) `gui/browser_ui.c:18660` `static int frame_row_hit(browser_window *w, const rc_layout *L, double px, double py,
           ...` -- The live frame under window point (px, py), with the mapping to its frame-local coordinates and * the node there.
- `frame_box_above` (function) `gui/browser_ui.c:18690` `static int frame_box_above(const rd_doc *doc, int fbox, int occ)` -- Whether the frame in box `fbox` paints above box `occ` that covers it: their order inside the stacking context they...
- `frame_target_at` (function) `gui/browser_ui.c:18712` `static int frame_target_at(browser_window *w, double px, double py, frame_tgt *out)` -- Same walk as hit_text_frags: the positioned layer top-down (an absolutely positioned * challenge overlay is an...
- `frames_after_input` (function) `gui/browser_ui.c:18750` `static void frames_after_input(browser_window *w)` -- After a worker call into a frame: its timers may be armed (hCaptcha: setTimeout(send, 1)), its * posts are queued...
- `there` (function) `gui/browser_ui.c:18759` `* pointer there (the "Sign in with Google" button and the hCaptcha challenge are iframes). * Returns 1 when the...`
- `frame_press` (function) `gui/browser_ui.c:18762` `static int frame_press(browser_window *w, double px, double py)`
- `frame_capture_move` (function) `gui/browser_ui.c:18788` `static int frame_capture_move(browser_window *w, double px, double py)` -- A move while a frame holds the pointer: frame-local, to the pressed node (it bubbles to the * document and window...
- `frame_hover` (function) `gui/browser_ui.c:18802` `static void frame_hover(browser_window *w, double px, double py)` -- The pointer over a frame without a press (spec/frame_broker.md 9): pointerover/mouseover and pointerout/mouseout...
- `frame_capture_release` (function) `gui/browser_ui.c:18830` `static int frame_capture_release(browser_window *w, double px, double py)` -- The release ends the capture: pointerup/mouseup, then a click when the pointer did not travel * (a drag is not a click).
- `scroll_apply_request` (function) `gui/browser_ui.c:18845` `static int scroll_apply_request(browser_window *w, const srq_req *r, const dom_node_id *h, int allow_anim);`
- `SRQ_SMOOTH` (function) `gui/browser_ui.c:18852` `* lets SRQ_SMOOTH (or SRQ_AUTO under root scroll-behavior: smooth) animate. Returns 1 when
 * the...`
- `started` (function) `gui/browser_ui.c:18902` `* fragment navigation they started (the hash set again) supersedes this one. */
static void scrol...`
- `scroll_to_fragment` (function) `gui/browser_ui.c:18935` `static void scroll_to_fragment(browser_window *w, const char *fragment, const char *push_url,
   ...`
- `url_fragment` (function) `gui/browser_ui.c:18941` `static const char *url_fragment(const char *url)` -- } if (scroll_apply_request(w, &later, later_h, 1)) moved = 1; } free(later_h); tab_anchor_free(&a); if (!moved &&...
- `scroll_to_url_fragment_inner` (function) `gui/browser_ui.c:18962` `static void scroll_to_url_fragment_inner(browser_window *w)`
- `frag_hold_check` (function) `gui/browser_ui.c:19000` `static void frag_hold_check(browser_window *w)` -- Called after every frame: re-applies a held fragment when the document height moved * under it, drops the hold once...
- `navigate_fragment_ex` (function) `gui/browser_ui.c:19024` `static void navigate_fragment_ex(browser_window *w, const char *fragment, int replace)` -- Same-document fragment navigation (spec/anchor.md 3): the entry being left keeps its * scroll, a new entry is pushed...
- `navigate_fragment` (function) `gui/browser_ui.c:19050` `static void navigate_fragment(browser_window *w, const char *fragment)`
- `reference` (function) `gui/browser_ui.c:19077` `* reference (downgrade, foreign scheme, no resolvable base) navigates nowhere:
 * hostile content...`
- `follow_link` (function) `gui/browser_ui.c:19084` `static void follow_link(browser_window *w, const char *href)`
- `load` (function) `gui/browser_ui.c:19099` `* without a load (spec/anchor.md);`
- `open_link_background` (function) `gui/browser_ui.c:19123` `static void open_link_background(browser_window *w, const char *href)` -- Middle-click / Ctrl+click on a link (Firefox): the target opens in a new tab next to this one that loads in the...
- `set_page_url` (function) `gui/browser_ui.c:19146` `static void set_page_url(browser_window *w, const char *url)` -- Makes url the page's base (link/image resolution) without touching the cached * source: after pushState the...
- `click` (function) `gui/browser_ui.c:19155` `* applied like a click (handlers may mutate the DOM, send, navigate). */ static void input_pump(browser_window *w);`
- `gui_ws_emit` (function) `gui/browser_ui.c:19157` `static void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len)`
- `gui_frame_top_msg` (function) `gui/browser_ui.c:19188` `static void gui_frame_top_msg(void *ctx, const char *data, size_t len)` -- fh_top_msg_fn: a frame posted to the top document.
- `frames_drain` (function) `gui/browser_ui.c:19201` `static void frames_drain(browser_window *w)` -- Delivers the queued frame messages to the top document, one at a time.
- `frames_apply` (function) `gui/browser_ui.c:19215` `static void frames_apply(browser_window *w, const tab_page *page)` -- static void frames_drain(browser_window *w) { if (w->frame_draining) return; w->frame_draining = 1; while...
- `ws_apply_ops` (function) `gui/browser_ui.c:19238` `static void ws_apply_ops(browser_window *w, const tab_page *page)`
- `sf_ws_url_check` (function) `gui/browser_ui.c:19249` `&& sf_ws_url_check(op->data) == SF_OK && rp_host_of(op->data, host, sizeof host) == 0 &&...`
- `apply_history_ops` (function) `gui/browser_ui.c:19276` `static void apply_history_ops(browser_window *w, const tab_page *page)` -- Mirrors the page's history.pushState/replaceState into the session history (spec/js_dom.md 7e): same-document...
- `history_step` (function) `gui/browser_ui.c:19288` `static void history_step(browser_window *w, int steps)` -- Moves steps entries through the session history (negative = back).
- `refresh_fragment_target` (function) `gui/browser_ui.c:19330` `static void refresh_fragment_target(browser_window *w)` -- Re-points :target at the current entry's fragment after Back/Forward within a document * (spec/anchor.md 3c): the...
- `gui_navigate` (function) `gui/browser_ui.c:19347` `static browser_status gui_navigate(browser_window *w, const char *url)` -- Every new navigation from this window: the entry being left keeps its scroll (Back to it * restores it...
- `page_render_caps` (function) `gui/browser_ui.c:19355` `static rdp_caps page_render_caps(const browser_window *w)` -- The caps a document of THIS page is rendered with: the user's toggles widened by the host's trust * (webcaps)...
- `tab_index_of_uid` (function) `gui/browser_ui.c:19361` `static int tab_index_of_uid(const browser_window *w, uint32_t uid)`
- `tab_top_url` (function) `gui/browser_ui.c:19371` `static const char *tab_top_url(const browser_window *w, int idx)` -- } /* --- script-opened windows (spec/popup_link.md) --- static int tab_index_of_uid(const browser_window *w...
- `win_enqueue` (function) `gui/browser_ui.c:19377` `static void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id,
            ...` -- Records a cross-window action for win_drain.
- `popup_open` (function) `gui/browser_ui.c:19394` `static void popup_open(browser_window *w, uint32_t opener, const char *url, int token)` -- Opens a WindowProxy target in a new tab and links it to its opener (token 0 = noopener). "" is * about:blank.
- `window_url` (function) `gui/browser_ui.c:19410` `static const char *window_url(const browser_window *w, uint32_t uid)` -- The WIN_* ops a page recorded: each is routed by popup_link and becomes a queued action.
- `frame_owner_tab` (function) `gui/browser_ui.c:19422` `static int frame_owner_tab(const browser_window *w, uint32_t uid)` -- matched against the receiver's CURRENT origin with the iframe rule. /* The current URL of window uid: a tab's...
- `win_apply_ops` (function) `gui/browser_ui.c:19433` `static void win_apply_ops(browser_window *w, const tab_page *page)`
- `gui_frame_uid` (function) `gui/browser_ui.c:19461` `static uint32_t gui_frame_uid(void *ctx)` -- char *m = (bl <= FBK_MAX_MSG * 4) ?
- `gui_frame_win` (function) `gui/browser_ui.c:19469` `static void gui_frame_win(void *ctx, uint32_t uid, const char *url, const tab_page *page)` -- fh_win_fn: what a frame operation asked of other windows, recorded for win_drain (never run * here: the frame host...
- `gui_port_hook` (function) `gui/browser_ui.c:19490` `static size_t gui_port_hook(void *ctx, uint32_t from, uint32_t to, const char *ports, size_t len,...` -- Moves the MessagePort ends a message transfers ("gid:side,...") from window `from` to `to` and * writes the ones the...
- `split3` (function) `gui/browser_ui.c:19509` `static int split3(const char *d, size_t n, size_t *hl, const char **pp, size_t *pl,
             ...` -- mp_ref r[MP_MAX_PER_MSG]; int k = mp_parse(ports, len, r, MP_MAX_PER_MSG); size_t n = 0; for (int i = 0; i < k; ++i)...
- `win_enqueue_msg` (function) `gui/browser_ui.c:19524` `static void win_enqueue_msg(browser_window *w, uint32_t dest, int kind, const char *a, const char...` -- const char **rest, size_t *rl) { const char *a = memchr(d, '\n', n); if (a == NULL) return -1; hl = (size_t)(a - d)...
- `win_apply_ops_as` (function) `gui/browser_ui.c:19540` `static void win_apply_ops_as(browser_window *w, uint32_t self, const char *self_url, int closable...`
- `has_live_popup` (function) `gui/browser_ui.c:19656` `static int has_live_popup(const browser_window *w, uint32_t uid)` -- memset(&page, 0, sizeof page); if (tab_tick(w->live.tab_worker, w->live.js_tick_elapsed, &page) == TAB_OK)...
- `win_background_ticks` (function) `gui/browser_ui.c:19665` `static int win_background_ticks(browser_window *w, uint64_t now)` -- A parked tab waiting on its popup keeps its timers (an OAuth opener closes the popup from a setTimeout, polls...
- `more` (function) `gui/browser_ui.c:19683` `* more (a reply, a close);`
- `win_drain` (function) `gui/browser_ui.c:19684` `static void win_drain(browser_window *w)` -- Runs the queued cross-window actions from the event loop, oldest first.
- `apply_click_result` (function) `gui/browser_ui.c:19718` `static int apply_click_result(browser_window *w, tab_page *page)`
- `submit_form` (function) `gui/browser_ui.c:19796` `static void submit_form(browser_window *w, const rd_block *rep);`
- `control_of_node` (function) `gui/browser_ui.c:19801` `static const rd_block *control_of_node(const browser_window *w, int node, int type)` -- if (js_frag_set && w->js_frag_depth < FC_JS_FRAGMENT_DEPTH) { w->js_frag_depth++; navigate_fragment_ex(w, js_frag...
- `form_has_password` (function) `gui/browser_ui.c:19809` `static int form_has_password(const browser_window *w, int node)`
- `input_pump` (function) `gui/browser_ui.c:19819` `static void input_pump(browser_window *w)` -- } return NULL; } static int form_has_password(const browser_window *w, int node) { const rd_block *b =...
- `input_post` (function) `gui/browser_ui.c:19829` `static void input_post(browser_window *w, iq_item *it)` -- return 0; } /* Starts the next queued event on the page's worker, unless it is busy. static void...
- `input_default` (function) `gui/browser_ui.c:19837` `static int input_default(browser_window *w, const iq_item *it, int prevented, int navigated)` -- What the window does after the page saw the event (activation behavior). navigated: a handler * already left this...
- `key_wait_step` (function) `gui/browser_ui.c:19864` `static int key_wait_step(browser_window *w, uint64_t now)` -- Keys a busy page did not answer in time act on the window anyway (spec/input_queue.md).
- `on_tab_async` (function) `gui/browser_ui.c:19880` `static void on_tab_async(browser_window *w)` -- Completion of the tab's background job (a tick, geometry or an input event).
- `settle_page` (function) `gui/browser_ui.c:19920` `static void settle_page(browser_window *w)` -- size_t lines_after = fb_buffer_count(&tp.console); int handled = apply_click_result(w, &tp); if (same_doc &&...
- `vcl_layout` (function) `gui/browser_ui.c:19938` `&& vcl_layout(w->video_rect.x, w->video_rect.y, w->video_rect.w, w->video_rect.h, &g);`
- `input_at_point` (function) `gui/browser_ui.c:20016` `static const rd_block *input_at_point(browser_window *w, double px, double py)`
- `GET` (function) `gui/browser_ui.c:20040` `* the network under weaker rules than a GET (Zero Trust). */
static void do_submit_post(browser_w...`
- `ensure_download_dir` (function) `gui/browser_ui.c:20075` `static int ensure_download_dir(char *out, size_t outsz)` -- Builds ~/Downloads/freedom into out and creates both levels (best effort; an existing directory is fine).
- `write_file_atomic` (function) `gui/browser_ui.c:20090` `static int write_file_atomic(const char *path, const void *bytes, size_t len)` -- Writes len bytes to path with 0600 perms via a temp file + atomic rename (the disk_store convention): a crash...
- `save_download` (function) `gui/browser_ui.c:20112` `static void save_download(browser_window *w, const char *url, const char *bytes,
                ...` -- Saves a fetched resource to ~/Downloads/freedom instead of rendering it.
- `save_current_page` (function) `gui/browser_ui.c:20145` `static void save_current_page(browser_window *w)` -- Ctrl+S: save the current page's cached source to ~/Downloads/freedom.
- `adopt_document` (function) `gui/browser_ui.c:20156` `static void adopt_document(browser_window *w, fetch_job *j)` -- Ctrl+S: save the current page's cached source to ~/Downloads/freedom.
- `show_preview` (function) `gui/browser_ui.c:20177` `static void show_preview(browser_window *w, fetch_job *j)` -- j->html = NULL; /* ownership moves into the page cache if (html == NULL) { html = strdup(""); len = 0; } /* Image...
- `preview_drop` (function) `gui/browser_ui.c:20191` `static void preview_drop(browser_window *w)`
- `preview_step` (function) `gui/browser_ui.c:20197` `static int preview_step(browser_window *w, uint64_t now)` -- rd_doc *doc = NULL; if (rd_build(j->preview, wc_render_caps(page_wc(w)), w->cur_top, &doc) == RD_OK) set_doc(w...
- `deliver_fetch_result` (function) `gui/browser_ui.c:20230` `static void deliver_fetch_result(browser_window *w, fetch_job *j)`
- `drain_fetch_results` (function) `gui/browser_ui.c:20304` `static void drain_fetch_results(browser_window *w)` -- Drains every completed fetch the worker threads have posted (the read end is non-blocking; pointer-sized writes are...
- `toggle_choice` (function) `gui/browser_ui.c:20351` `static void toggle_choice(browser_window *w, const rd_block *ctl)`
- `submit_form_now` (function) `gui/browser_ui.c:20385` `static void submit_form_now(browser_window *w, const rd_block *rep)`
- `toggle_reader` (function) `gui/browser_ui.c:20472` `static void toggle_reader(browser_window *w)` -- Toggles distraction-free (reader) mode and re-renders from cache (no network): the worker drops boilerplate, author...
- `reopen_closed_tab` (function) `gui/browser_ui.c:20483` `static void reopen_closed_tab(browser_window *w)` -- Toggles distraction-free (reader) mode and re-renders from cache (no network): the worker drops boilerplate, author...
- `open_site_panel` (function) `gui/browser_ui.c:20490` `static void open_site_panel(browser_window *w)` -- ? "Distraction-free mode ON (boilerplate and author styles hidden)." : "Distraction-free mode OFF.", now_ms())...
- `menu_checked_bits` (function) `gui/browser_ui.c:20498` `static unsigned menu_checked_bits(const browser_window *w)` -- char u[BROWSER_URL_MAX]; if (browser_closed_pop(&w->closed_tabs, u, sizeof u)) tab_new(w, u); else...
- `menu_activate` (function) `gui/browser_ui.c:20512` `static void menu_activate(browser_window *w, int row, am_part part)` -- Runs a row of the application menu (spec/app_menu.md).
- `draw_menu` (function) `gui/browser_ui.c:20542` `static void draw_menu(cairo_t *cr, browser_window *w)` -- case AM_BOOKMARKS:     open_internal(w, "about:bookmarks"); break; case AM_FIND:          fip_open_bar(w); break...
- `draw_toast` (function) `gui/browser_ui.c:20576` `static void draw_toast(cairo_t *cr, browser_window *w, double bottom_offset)` -- Draws the transient status toast (a banner near the bottom of the window), * raised by bottom_offset so it stacks...
- `page_identity` (function) `gui/browser_ui.c:20602` `static chl_identity page_identity(const browser_window *w)` -- double bh = fe.height + 2.0 * UI_TOAST_PAD; double bw = te.width + 2.0 * UI_TOAST_PAD; double bx = 2.0 * UI_MARGIN...
- `site_panel_now` (function) `gui/browser_ui.c:20608` `static int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g)` -- The site identity panel for the page on screen and where it sits (spec/site_panel.md). * Built from live state every...
- `draw_site_panel` (function) `gui/browser_ui.c:20628` `static void draw_site_panel(cairo_t *cr, browser_window *w)`
- `site_panel_act` (function) `gui/browser_ui.c:20636` `static void site_panel_act(browser_window *w, sp_action a)` -- && he_make_line(host, line, sizeof line) == HE_OK; if (sp_build(&f, p) != SP_OK) return 0; chl_layout l =...
- `chrome_view_fill` (function) `gui/browser_ui.c:20643` `static void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles,
       ...` -- if (!w->site_panel_open) return; sp_panel p; sp_geom g; if (site_panel_now(w, &p, &g)) bui_paint_site_panel(cr...
- `paint_chrome` (function) `gui/browser_ui.c:20674` `static void paint_chrome(cairo_t *cr, browser_window *w)`
- `draw_omnibox` (function) `gui/browser_ui.c:20686` `static void draw_omnibox(cairo_t *cr, browser_window *w)` -- Omnibox autocomplete dropdown: a panel of favorite-host suggestions below the URL bar, drawn as an overlay (on top...
- `draw_findbar` (function) `gui/browser_ui.c:20721` `static void draw_findbar(cairo_t *cr, browser_window *w)` -- double ry = top + UI_OMNI_ROW_H * (double)i; if (i == w->omni_sel) { set_rgb(cr, th->btn_hover_bg)...
- `paint` (function) `gui/browser_ui.c:20736` `static void paint(browser_window *w)`
- `redraw` (function) `gui/browser_ui.c:20841` `static void redraw(browser_window *w)`
- `wm_base_ping` (function) `gui/browser_ui.c:20891` `static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial)`
- `xdg_surface_configure` (function) `gui/browser_ui.c:20897` `static void xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)`
- `toplevel_configure` (function) `gui/browser_ui.c:20905` `static void toplevel_configure(void *data, struct xdg_toplevel *t,
                              ...`
- `resizes` (function) `gui/browser_ui.c:20913` `* when the window resizes (a no-op for the other modes). */ if (w->reader) apply_theme(w);`
- `wl_array_for_each` (function) `gui/browser_ui.c:20921` `wl_array_for_each(st, states)`
- `toplevel_close` (function) `gui/browser_ui.c:20927` `static void toplevel_close(void *data, struct xdg_toplevel *t)`
- `deco_configure` (function) `gui/browser_ui.c:20936` `static void deco_configure(void *data, struct zxdg_toplevel_decoration_v1 *d, uint32_t mode)`
- `set_cursor` (function) `gui/browser_ui.c:20948` `static void set_cursor(browser_window *w, int cur_kind)` -- Applies the appropriate Wayland cursor for the given CSS cursor value. * A no-op when no themed cursor is available...
- `element` (function) `gui/browser_ui.c:20978` `* cursor:pointer element (a JS-driven button/div, not just an <a>) shows the hand
 * even without...`
- `update_hover` (function) `gui/browser_ui.c:20992` `static void update_hover(browser_window *w)` -- The pointer shape: the page's `cursor` when it set one, else a hand over a link or * an actionable chrome part, an...
- `update_hover_inner` (function) `gui/browser_ui.c:20998` `static void update_hover_inner(browser_window *w)`
- `fbw_split_y` (function) `gui/browser_ui.c:21092` `static double fbw_split_y(const freebug_window *fb)` -- int    dragging_split; /* the divider is being dragged int    hover_copy;     /* mouse is over the copy button int...
- `freebug_ensure_buffer` (function) `gui/browser_ui.c:21101` `static int freebug_ensure_buffer(freebug_window *fb)`
- `fbw_level_rgb` (function) `gui/browser_ui.c:21128` `static void fbw_level_rgb(int level, double *r, double *g, double *b)` -- struct wl_shm_pool *pool = wl_shm_create_pool(fb->owner->shm, fd, (int32_t)size); fb->buffer =...
- `con_count` (function) `gui/browser_ui.c:21140` `static size_t con_count(const browser_window *w)` -- The console Freebug shows: the page's transcript, then its frames' (spec/frame_broker.md * section 7), one index space.
- `con_at` (function) `gui/browser_ui.c:21144` `static const fb_entry *con_at(const browser_window *w, size_t i)`
- `con_overflow` (function) `gui/browser_ui.c:21149` `static int con_overflow(const browser_window *w)`
- `fbw_console_lines` (function) `gui/browser_ui.c:21155` `static size_t fbw_console_lines(const browser_window *w, int filter)` -- return fb_buffer_count(&w->live.console) + fb_buffer_count(fh_console(w->live.frames)); } static const fb_entry...
- `fbw_cell_w` (function) `gui/browser_ui.c:21170` `static double fbw_cell_w(cairo_t *cr)` -- size_t lines = 0; for (size_t i = 0; i < con_count(w); ++i) { const fb_entry *e = con_at(w, i); if...
- `fbw_text_lines` (function) `gui/browser_ui.c:21176` `static size_t fbw_text_lines(const char *t)`
- `fbw_arg_hint` (function) `gui/browser_ui.c:21183` `static const char *fbw_arg_hint(int which)`
- `fbw_paint_tabs` (function) `gui/browser_ui.c:21194` `static void fbw_paint_tabs(cairo_t *cr, const freebug_window *fb)` -- return n; } static const char *fbw_arg_hint(int which) { switch (which) { case FBP_HTML:   return "CSS selector...
- `fbw_paint_pane` (function) `gui/browser_ui.c:21227` `static void fbw_paint_pane(cairo_t *cr, const freebug_window *fb, double y, double split_y)` -- cairo_show_text(cr, fbp_tab_label(t)); } if (fb->tab == FBP_CONSOLE) { char flt[40]; snprintf(flt, sizeof flt...
- `freebug_paint` (function) `gui/browser_ui.c:21258` `static void freebug_paint(freebug_window *fb)`
- `freebug_redraw_fb` (function) `gui/browser_ui.c:21470` `static void freebug_redraw_fb(freebug_window *fb)`
- `freebug_redraw` (function) `gui/browser_ui.c:21479` `static void freebug_redraw(browser_window *w)`
- `freebug_hide` (function) `gui/browser_ui.c:21483` `static void freebug_hide(browser_window *w)`
- `fbw_xdg_surface_configure` (function) `gui/browser_ui.c:21499` `static void fbw_xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)`
- `fbw_toplevel_configure` (function) `gui/browser_ui.c:21507` `static void fbw_toplevel_configure(void *data, struct xdg_toplevel *t,
                          ...`
- `fbw_toplevel_close` (function) `gui/browser_ui.c:21516` `static void fbw_toplevel_close(void *data, struct xdg_toplevel *t)`
- `freebug_show` (function) `gui/browser_ui.c:21526` `static void freebug_show(browser_window *w)`
- `freebug_toggle` (function) `gui/browser_ui.c:21556` `static void freebug_toggle(browser_window *w)`
- `freebug_destroy` (function) `gui/browser_ui.c:21561` `static void freebug_destroy(browser_window *w)`
- `freebug_owns_surface` (function) `gui/browser_ui.c:21570` `static int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf)`
- `freebug_is_open` (function) `gui/browser_ui.c:21574` `static int freebug_is_open(const browser_window *w)`
- `freebug_repl_worker` (function) `gui/browser_ui.c:21581` `static tab *freebug_repl_worker(browser_window *w)` -- Returns the live page worker for the REPL, lazily (re)opening one bound to the active page's cache if none is kept...
- `sees` (function) `gui/browser_ui.c:21588` `* what the user already sees (present-trust included). */ wc_caps wc = page_wc(w);`
- `freebug_pane_refresh` (function) `gui/browser_ui.c:21617` `static void freebug_pane_refresh(browser_window *w)` -- Runs the active panel's expression (fb_panes) in the page's REPL worker and stores the text it returns.
- `freebug_set_tab` (function) `gui/browser_ui.c:21654` `static void freebug_set_tab(browser_window *w, int which)` -- Activates `tab`: each tab keeps its own editor text and scroll, so switching back finds the * argument and position...
- `freebug_panes_invalidate` (function) `gui/browser_ui.c:21672` `static void freebug_panes_invalidate(browser_window *w)` -- A new page (or a dropped worker) makes every fetched panel stale: forget them and, when the * window shows one...
- `freebug_eval` (function) `gui/browser_ui.c:21679` `static void freebug_eval(browser_window *w)`
- `freebug_set_editor` (function) `gui/browser_ui.c:21722` `static void freebug_set_editor(freebug_window *fb, const char *s)` -- char out[1100]; int m = snprintf(out, sizeof out, "%s %.1000s", r.is_exception ? "x" : "=", r.value ? r.value...
- `freebug_complete` (function) `gui/browser_ui.c:21730` `static void freebug_complete(browser_window *w)` -- Tab in the console: completes the property path before the cursor.
- `freebug_handle_key` (function) `gui/browser_ui.c:21760` `static void freebug_handle_key(browser_window *w, xkb_keysym_t sym,
                             ...`
- `freebug_pointer_button` (function) `gui/browser_ui.c:21813` `static void freebug_pointer_button(browser_window *w, uint32_t serial,
                          ...`
- `freebug_pointer_motion` (function) `gui/browser_ui.c:21842` `static void freebug_pointer_motion(browser_window *w)`
- `freebug_pointer_axis` (function) `gui/browser_ui.c:21864` `static void freebug_pointer_axis(browser_window *w, wl_fixed_t value)`
- `down` (function) `gui/browser_ui.c:21876` `* defined further down (after dispatch_js_event) but called from ptr_enter/leave * /motion too. */ static void...`
- `ptr_enter` (function) `gui/browser_ui.c:21882` `static void ptr_enter(void *d, struct wl_pointer *p, uint32_t s,
                      struct wl_...`
- `ptr_leave` (function) `gui/browser_ui.c:21900` `static void ptr_leave(void *d, struct wl_pointer *p, uint32_t s, struct wl_surface *sf)`
- `ptr_motion` (function) `gui/browser_ui.c:21917` `static void ptr_motion(void *d, struct wl_pointer *p, uint32_t t, wl_fixed_t x, wl_fixed_t y)`
- `stop_loading` (function) `gui/browser_ui.c:21948` `static int stop_loading(browser_window *w)` -- Stop (spec/browser.md 3c): the in-flight navigation is superseded -- its transfer aborts at the next libcurl poll...
- `load_current` (function) `gui/browser_ui.c:21960` `static void load_current(browser_window *w)`
- `go_omnibox` (function) `gui/browser_ui.c:21973` `static void go_omnibox(browser_window *w)` -- Commits the URL bar like a real omnibox: an existing local file is opened as before; otherwise url_omnibox (pure)...
- `ptr_button` (function) `gui/browser_ui.c:22020` `static void ptr_button(void *d, struct wl_pointer *p, uint32_t serial, uint32_t t,
              ...`
- `scroll_line_px` (function) `gui/browser_ui.c:22294` `static double scroll_line_px(const browser_window *w)` -- /* Clicking non-input: dispatch blur on old if any. if (old_nid != DOM_NODE_NONE) dispatch_js_event(w, old_nid...
- `scroll_max` (function) `gui/browser_ui.c:22299` `static double scroll_max(const browser_window *w)` -- (void)frag_at_point(w, w->ptr_x, w->ptr_y, &hit_bid); const rd_block *proxy = submit_proxy_for_box(w->doc, hit_bid)...
- `smooth_scroll_step` (function) `gui/browser_ui.c:22315` `static int smooth_scroll_step(browser_window *w)` -- Cancel by observation (spec/smooth_scroll.md): a scroll offset the animation did not write means another path moved...
- `scroll_goal` (function) `gui/browser_ui.c:22326` `static double scroll_goal(browser_window *w)` -- Where the page is heading: a running animation's target, else where it is.
- `scroll_animate_to_ms` (function) `gui/browser_ui.c:22333` `static void scroll_animate_to_ms(browser_window *w, double target, double dur_ms)` -- Scrolls the page to target (clamped to the document) over dur_ms, animated unless * disabled.
- `scroll_animate_to` (function) `gui/browser_ui.c:22351` `static void scroll_animate_to(browser_window *w, double target)`
- `ptr_axis` (function) `gui/browser_ui.c:22355` `static void ptr_axis(void *data, struct wl_pointer *p, uint32_t time,
                     uint32...`
- `ptr_frame` (function) `gui/browser_ui.c:22388` `static void ptr_frame(void *d, struct wl_pointer *p)`
- `ptr_axis_source` (function) `gui/browser_ui.c:22394` `static void ptr_axis_source(void *d, struct wl_pointer *p, uint32_t source)` -- dom_node_id nid = node_at_point(w, w->ptr_x, w->ptr_y); if (nid != DOM_NODE_NONE) { dispatch_mouse_event(w, nid...
- `ptr_axis_stop` (function) `gui/browser_ui.c:22399` `static void ptr_axis_stop(void *d, struct wl_pointer *p, uint32_t time, uint32_t axis)`
- `ptr_axis_discrete` (function) `gui/browser_ui.c:22403` `static void ptr_axis_discrete(void *d, struct wl_pointer *p, uint32_t axis, int32_t discrete)`
- `mime_is_text` (function) `gui/browser_ui.c:22422` `static int mime_is_text(const char *mime)` -- .enter = ptr_enter, .leave = ptr_leave, .motion = ptr_motion, .button = ptr_button, .axis = ptr_axis, .frame =...
- `data_offer_source_actions` (function) `gui/browser_ui.c:22440` `static void data_offer_source_actions(void *d, struct wl_data_offer *o, uint32_t a)`
- `data_offer_action` (function) `gui/browser_ui.c:22443` `static void data_offer_action(void *d, struct wl_data_offer *o, uint32_t a)`
- `data_device_data_offer` (function) `gui/browser_ui.c:22453` `static void data_device_data_offer(void *data, struct wl_data_device *dev,
                      ...` -- } static void data_offer_source_actions(void *d, struct wl_data_offer *o, uint32_t a) { (void)d; (void)o; (void)a; }...
- `data_device_selection` (function) `gui/browser_ui.c:22465` `static void data_device_selection(void *data, struct wl_data_device *dev,
                       ...` -- The clipboard selection changed.
- `data_device_enter` (function) `gui/browser_ui.c:22484` `static void data_device_enter(void *d, struct wl_data_device *dev, uint32_t serial,
             ...` -- wl_data_offer_destroy(w->selection_offer); if (offer == NULL) { w->selection_offer = NULL...
- `data_device_leave` (function) `gui/browser_ui.c:22489` `static void data_device_leave(void *d, struct wl_data_device *dev)`
- `data_device_motion` (function) `gui/browser_ui.c:22490` `static void data_device_motion(void *d, struct wl_data_device *dev, uint32_t t,
                 ...`
- `data_device_drop` (function) `gui/browser_ui.c:22494` `static void data_device_drop(void *d, struct wl_data_device *dev)`
- `data_source_cancelled` (function) `gui/browser_ui.c:22505` `static void data_source_cancelled(void *data, struct wl_data_source *src)` -- wl_fixed_t x, wl_fixed_t y) { (void)d; (void)dev; (void)t; (void)x; (void)y; } static void data_device_drop(void *d...
- `data_source_send` (function) `gui/browser_ui.c:22511` `static void data_source_send(void *data, struct wl_data_source *src,
                            ...` -- .enter = data_device_enter, .leave = data_device_leave, .motion = data_device_motion, .drop = data_device_drop...
- `data_source_target` (function) `gui/browser_ui.c:22524` `static void data_source_target(void *d, struct wl_data_source *s, const char *m)`
- `freebug_copy_console` (function) `gui/browser_ui.c:22536` `static void freebug_copy_console(browser_window *w)` -- Formats the entire Freebug console buffer and places it on the Wayland clipboard, so the user can paste the...
- `loop` (function) `gui/browser_ui.c:22595` `* we return to the event loop (without this, the clipboard offer stays queued * and a paste that follows immediately...`
- `insert_pasted_text` (function) `gui/browser_ui.c:22604` `static void insert_pasted_text(browser_window *w, const char *text, size_t len)` -- Inserts pasted bytes into whichever text target currently has focus (page input, User-Agent box, or the URL bar).
- `clipboard_copy` (function) `gui/browser_ui.c:22668` `static void clipboard_copy(browser_window *w)` -- Ctrl+C: copy the focused field's text (or, with nothing focused, the page address) * to the clipboard by owning a...
- `keyboard_keymap` (function) `gui/browser_ui.c:22716` `static void keyboard_keymap(void *data, struct wl_keyboard *kbd,
                            uint...`
- `keyboard_enter` (function) `gui/browser_ui.c:22737` `static void keyboard_enter(void *d, struct wl_keyboard *kbd, uint32_t s,
                        ...`
- `keyboard_leave` (function) `gui/browser_ui.c:22744` `static void keyboard_leave(void *d, struct wl_keyboard *kbd, uint32_t s, struct wl_surface *sf)`
- `key_sym_to_js_key` (function) `gui/browser_ui.c:22752` `static const char *key_sym_to_js_key(xkb_keysym_t sym)` -- Maps an xkb keysym to a JS event.key string.
- `key_sym_to_keycode` (function) `gui/browser_ui.c:22778` `static int key_sym_to_keycode(xkb_keysym_t sym)` -- Maps an xkb keysym to a JS keyCode number.
- `dispatch_js_event` (function) `gui/browser_ui.c:22799` `static void dispatch_js_event(browser_window *w, dom_node_id node_id,
                           ...` -- case XKB_KEY_Tab: case XKB_KEY_KP_Tab: return 9; case XKB_KEY_Left: return 37; case XKB_KEY_Right: return 39; case...
- `dispatch_mouse_event` (function) `gui/browser_ui.c:22817` `static void dispatch_mouse_event(browser_window *w, dom_node_id node_id,
                        ...` -- iq_item it; iq_item_init(&it, IQ_EVENT, (int)node_id); snprintf(it.type, sizeof it.type, "%s", event_type); if (key...
- `fip_focus` (function) `gui/browser_ui.c:22834` `static void fip_focus(browser_window *w)`
- `fip_open_bar` (function) `gui/browser_ui.c:22843` `static void fip_open_bar(browser_window *w)` -- input_post(w, &it); } /* --- Find bar control (spec/find_text.md) --- static void fip_focus(browser_window *w) {...
- `fip_close_bar` (function) `gui/browser_ui.c:22854` `static void fip_close_bar(browser_window *w)`
- `fip_step` (function) `gui/browser_ui.c:22865` `static void fip_step(browser_window *w, int dir)` -- redraw(w); } static void fip_close_bar(browser_window *w) { if (!w->fip_open) return; w->fip_open = 0...
- `fip_edited` (function) `gui/browser_ui.c:22874` `static void fip_edited(browser_window *w)` -- fip_clear_hits(w); redraw(w); } /* Enter / F3 (dir > 0) and Shift+Enter / Shift+F3 (dir < 0). static void...
- `fip_type` (function) `gui/browser_ui.c:22880` `static void fip_type(browser_window *w, const char *s, size_t n)`
- `fip_key` (function) `gui/browser_ui.c:22891` `static int fip_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl,
      ...` -- redraw(w); } static void fip_type(browser_window *w, const char *s, size_t n) { if (w->fip_selected) {...
- `fip_click` (function) `gui/browser_ui.c:22924` `static int fip_click(browser_window *w, double x, double y)` -- case XKB_KEY_End:   w->fip_selected = 0; tf_end(&w->fip_field);      redraw(w); return 1; default: break; } if (ctrl...
- `fip_hot_at` (function) `gui/browser_ui.c:22939` `static chl_find_part fip_hot_at(const browser_window *w, double x, double y)`
- `page_key_default` (function) `gui/browser_ui.c:22947` `static void page_key_default(browser_window *w, xkb_keysym_t sym)` -- case CHL_FIND_CLOSE: fip_close_bar(w); return 1; case CHL_FIND_BAR:   return 1; } return 1; } static chl_find_part...
- `handle_key_press` (function) `gui/browser_ui.c:22992` `static void handle_key_press(browser_window *w, xkb_keysym_t sym, const char *utf8,
             ...` -- Performs the effect of a single key press.
- `key_is_repeatable` (function) `gui/browser_ui.c:23408` `static int key_is_repeatable(xkb_keysym_t sym, int n, int ctrl)` -- Keys whose held-down auto-repeat is safe and useful: text editing, cursor motion and scrolling.
- `key_repeat_arm` (function) `gui/browser_ui.c:23424` `static void key_repeat_arm(browser_window *w, uint32_t key)` -- Arms the repeat timer for key: first fire after repeat_delay ms, then every * 1/repeat_rate s.
- `key_repeat_stop` (function) `gui/browser_ui.c:23437` `static void key_repeat_stop(browser_window *w)` -- 1/repeat_rate s.
- `key_repeat_fire` (function) `gui/browser_ui.c:23448` `static void key_repeat_fire(browser_window *w)` -- Re-fires the currently held key.
- `keyboard_key` (function) `gui/browser_ui.c:23462` `static void keyboard_key(void *data, struct wl_keyboard *kbd, uint32_t serial,
                  ...`
- `keyboard_modifiers` (function) `gui/browser_ui.c:23502` `static void keyboard_modifiers(void *data, struct wl_keyboard *kbd, uint32_t s,
                 ...`
- `keyboard_repeat_info` (function) `gui/browser_ui.c:23511` `static void keyboard_repeat_info(void *d, struct wl_keyboard *kbd, int32_t rate, int32_t delay)`
- `seat_caps` (function) `gui/browser_ui.c:23530` `static void seat_caps(void *data, struct wl_seat *seat, uint32_t caps)`
- `seat_name` (function) `gui/browser_ui.c:23541` `static void seat_name(void *d, struct wl_seat *s, const char *name)`
- `registry_global` (function) `gui/browser_ui.c:23548` `static void registry_global(void *data, struct wl_registry *reg, uint32_t name,
                 ...`
- `registry_remove` (function) `gui/browser_ui.c:23570` `static void registry_remove(void *d, struct wl_registry *r, uint32_t name)`
- `gui_is_idle` (function) `gui/browser_ui.c:23583` `static int gui_is_idle(const browser_window *w)` -- The page has nothing left to do: loaded, no background job, no JS tick due, no deferred repaint.
- `gui_timing_step` (function) `gui/browser_ui.c:23594` `static int gui_timing_step(browser_window *w, uint64_t now)` -- Called every loop turn while FREEDOM_GUI_TIMING is set.
- `startup_abort_release` (function) `gui/browser_ui.c:23660` `static void startup_abort_release(browser_window *w)` -- Release what ui_run_browser opened before the window exists (profile, sealed cache, prefs) so a * failed start -- no...
- `absolute_start` (function) `gui/browser_ui.c:23675` `static const char *absolute_start(const char *start, char *abs, size_t cap)` -- A relative local path on the command line becomes its canonical absolute path, as in Firefox: the URL bar, the link...
- `ui_run_browser` (function) `gui/browser_ui.c:23681` `ui_status ui_run_browser(const char *start_url_arg)`
- `saving` (function) `gui/browser_ui.c:23706` `* disables saving (never clobber);`
- `redraws` (function) `gui/browser_ui.c:23812` `* so a large page with frequent redraws (spinner, JS ticks, video frames) * never hits "Data too big for buffer". A...`
- `moves` (function) `gui/browser_ui.c:23825` `* client that stops reading its socket while the pointer moves (spec/wl_guard.md). */ if...`
- `cost` (function) `gui/browser_ui.c:24175` `* measured cost (floor 33 ms = the existing ~30 fps ceiling):
             * cheap pages paint at...`

## gui/browser_ui_internal.h
Depends on: `include/app_menu.h`, `include/chrome_layout.h`, `include/freedom_config.h`, `include/link_preview.h`, `include/video_controls.h`
Imported by: `gui/browser_ui.c`, `gui/bui_chrome.c`, `gui/bui_mask_img.c`, `gui/bui_menu.c`, `gui/bui_theme.c`
- `set_rgb` (function) `gui/browser_ui_internal.h:120` `void set_rgb(cairo_t *cr, ui_rgb c);` -- /* Selectable palettes for the options menu. typedef enum ui_theme_mode { UI_THEME_LIGHT = 0, UI_THEME_DARK...
- `bui_paint_findbar` (function) `gui/browser_ui_internal.h:164` `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v);`
- `bui_chrome_font` (function) `gui/browser_ui_internal.h:166` `void bui_chrome_font(cairo_t *cr, double size);`
- `bui_paint_chrome` (function) `gui/browser_ui_internal.h:168` `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v);` -- const char        *text;        /* query size_t             len, cursor; int                focused; int...
- `bui_url_text_x` (function) `gui/browser_ui_internal.h:171` `double bui_url_text_x(const bui_chrome_view *v, cairo_t *cr, double *shift);` -- X where URL text starts and the horizontal shift keeping the caret visible: * the single geometry the painter and...
- `bui_url_index_at` (function) `gui/browser_ui_internal.h:173` `size_t bui_url_index_at(cairo_t *cr, const bui_chrome_view *v, double x);` -- X where URL text starts and the horizontal shift keeping the caret visible: * the single geometry the painter and...
- `bui_round_rect` (function) `gui/browser_ui_internal.h:175` `void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r);` -- X where URL text starts and the horizontal shift keeping the caret visible: * the single geometry the painter and...
- `bui_paint_video_bar` (function) `gui/browser_ui_internal.h:180` `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total);` -- The browser's player bar over a playing video (spec/video_controls.md), drawn in the * geometry g the pointer...
- `bui_paint_site_panel` (function) `gui/browser_ui_internal.h:184` `void bui_paint_site_panel(cairo_t *cr, const ui_theme *th, const sp_panel *p, const sp_geom *g, int hot_action);` -- The browser's player bar over a playing video (spec/video_controls.md), drawn in the * geometry g the pointer...
- `bui_paint_link_status` (function) `gui/browser_ui_internal.h:191` `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left, double right, double...` -- The status strip for the link under the pointer (spec/link_preview.md): bottom-left of the content area [left...
- `bui_link_status_flips` (function) `gui/browser_ui_internal.h:196` `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y);` -- Whether the pointer sits over the strip's left placement `zone` (left, top, right) that the * last paint reported...
- `bui_paint_menu` (function) `gui/browser_ui_internal.h:211` `void bui_paint_menu(cairo_t *cr, const ui_theme *th, const bui_menu_view *v);`
- `area` (function) `gui/browser_ui_internal.h:216` `* tiled over the mask area (ax, ay, aw, ah) by the layer geometry `geo` (css.h CSS_MG_*, * resolved by...`

## gui/bui_chrome.c
Depends on: `gui/browser_ui_internal.h`
- `bui_round_rect` (function) `gui/bui_chrome.c:35` `void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r)`
- `tab_path` (function) `gui/bui_chrome.c:48` `static void tab_path(cairo_t *cr, chl_rect t, double r)` -- void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r) { if (r > w / 2.0) r = w / 2.0...
- `set_rgba` (function) `gui/bui_chrome.c:57` `static void set_rgba(cairo_t *cr, ui_rgb c, double a)`
- `bui_chrome_font` (function) `gui/bui_chrome.c:61` `void bui_chrome_font(cairo_t *cr, double size)`
- `rcx` (function) `gui/bui_chrome.c:66` `static double rcx(chl_rect r)`
- `rcy` (function) `gui/bui_chrome.c:67` `static double rcy(chl_rect r)`
- `icon_stroke` (function) `gui/bui_chrome.c:69` `static void icon_stroke(cairo_t *cr)`
- `icon_arrow` (function) `gui/bui_chrome.c:76` `static void icon_arrow(cairo_t *cr, double cx, double cy, int dir)`
- `icon_reload` (function) `gui/bui_chrome.c:87` `static void icon_reload(cairo_t *cr, double cx, double cy)` -- cairo_stroke(cr); } static void icon_arrow(cairo_t *cr, double cx, double cy, int dir) { double s = 6.0 *...
- `icon_menu` (function) `gui/bui_chrome.c:99` `static void icon_menu(cairo_t *cr, double cx, double cy)`
- `icon_cross` (function) `gui/bui_chrome.c:107` `static void icon_cross(cairo_t *cr, double cx, double cy, double h)`
- `icon_plus` (function) `gui/bui_chrome.c:115` `static void icon_plus(cairo_t *cr, double cx, double cy, double h)`
- `spinner` (function) `gui/bui_chrome.c:123` `static void spinner(cairo_t *cr, ui_rgb c, double cx, double cy, double phase)`
- `glyph_shield` (function) `gui/bui_chrome.c:137` `static void glyph_shield(cairo_t *cr, double cx, double cy, int check, int fill)`
- `glyph_lock` (function) `gui/bui_chrome.c:161` `static void glyph_lock(cairo_t *cr, double cx, double cy)`
- `glyph_warning` (function) `gui/bui_chrome.c:173` `static void glyph_warning(cairo_t *cr, double cx, double cy)`
- `glyph_overlay` (function) `gui/bui_chrome.c:192` `static void glyph_overlay(cairo_t *cr, double cx, double cy)`
- `glyph_page` (function) `gui/bui_chrome.c:200` `static void glyph_page(cairo_t *cr, double cx, double cy)`
- `glyph_info` (function) `gui/bui_chrome.c:210` `static void glyph_info(cairo_t *cr, double cx, double cy)`
- `paint_identity` (function) `gui/bui_chrome.c:220` `static void paint_identity(cairo_t *cr, const bui_chrome_view *v)`
- `star_path` (function) `gui/bui_chrome.c:269` `static void star_path(cairo_t *cr, double cx, double cy, double ro)` -- break; case CHL_ID_INTERNAL: set_rgb(cr, th->url_text_dim); glyph_shield(cr, cx, cy, 0, 0); break; case...
- `paint_star` (function) `gui/bui_chrome.c:280` `static void paint_star(cairo_t *cr, const bui_chrome_view *v)`
- `url_text_end` (function) `gui/bui_chrome.c:302` `static double url_text_end(const bui_chrome_view *v)` -- } star_path(cr, rcx(r), rcy(r), 7.5); if (v->star == 2) { set_rgb(cr, th->accent); cairo_fill_preserve(cr); } else {...
- `utf8_next` (function) `gui/bui_chrome.c:310` `static size_t utf8_next(const char *s, size_t n, size_t i)`
- `text_w` (function) `gui/bui_chrome.c:317` `static double text_w(cairo_t *cr, const char *s, size_t n)`
- `show_n` (function) `gui/bui_chrome.c:327` `static void show_n(cairo_t *cr, const char *s, size_t n)`
- `bui_url_text_x` (function) `gui/bui_chrome.c:335` `double bui_url_text_x(const bui_chrome_view *v, cairo_t *cr, double *shift)`
- `bui_url_index_at` (function) `gui/bui_chrome.c:349` `size_t bui_url_index_at(cairo_t *cr, const bui_chrome_view *v, double x)`
- `paint_url` (function) `gui/bui_chrome.c:386` `static void paint_url(cairo_t *cr, const bui_chrome_view *v)`
- `round_button` (function) `gui/bui_chrome.c:459` `static void round_button(cairo_t *cr, const bui_chrome_view *v, chl_rect r, chl_part part,
      ...`
- `paint_toolbar` (function) `gui/bui_chrome.c:470` `static void paint_toolbar(cairo_t *cr, const bui_chrome_view *v)`
- `tab_title` (function) `gui/bui_chrome.c:489` `static void tab_title(cairo_t *cr, const char *s, ui_rgb c, double alpha,
                      d...` -- round_button(cr, v, l->back, CHL_PART_BACK, v->can_back); icon_arrow(cr, rcx(l->back), rcy(l->back), 1)...
- `icon_side_chevron` (function) `gui/bui_chrome.c:521` `static void icon_side_chevron(cairo_t *cr, double cx, double cy, int dir)` -- double f0 = x1 - BUI_TAB_FADE; if (f0 < x0) f0 = x0; cairo_pattern_t *fade = cairo_pattern_create_linear(f0, 0.0...
- `paint_tabstrip` (function) `gui/bui_chrome.c:554` `static void paint_tabstrip(cairo_t *cr, const bui_chrome_view *v)`
- `bui_paint_chrome` (function) `gui/bui_chrome.c:648` `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v)`
- `paint_find_field` (function) `gui/bui_chrome.c:665` `static void paint_find_field(cairo_t *cr, const bui_find_view *v)`
- `find_button` (function) `gui/bui_chrome.c:714` `static void find_button(cairo_t *cr, const bui_find_view *v, chl_rect r, chl_find_part part,
    ...`
- `icon_chevron` (function) `gui/bui_chrome.c:726` `static void icon_chevron(cairo_t *cr, double cx, double cy, int dir)` -- } static void find_button(cairo_t *cr, const bui_find_view *v, chl_rect r, chl_find_part part, int enabled) { if...
- `bui_paint_findbar` (function) `gui/bui_chrome.c:734` `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v)`
- `mix_rgb` (function) `gui/bui_chrome.c:787` `static ui_rgb mix_rgb(ui_rgb a, ui_rgb b, double t)` -- set_rgb(cr, v->total == 0 ? v->th->id_bad : v->th->chrome_text); cairo_move_to(cr, f->count.x, rcy(f->count) +...
- `tone_rgb` (function) `gui/bui_chrome.c:795` `static ui_rgb tone_rgb(const ui_theme *th, sp_tone t)`
- `text_in` (function) `gui/bui_chrome.c:806` `static void text_in(cairo_t *cr, const char *s, double x, double baseline, double w, double top,
...` -- return c; } static ui_rgb tone_rgb(const ui_theme *th, sp_tone t) { switch (t) { case SP_TONE_GOOD: return...
- `bui_paint_site_panel` (function) `gui/bui_chrome.c:817` `void bui_paint_site_panel(cairo_t *cr, const ui_theme *th, const sp_panel *p, const sp_geom *g,
 ...`
- `bui_paint_video_bar` (function) `gui/bui_chrome.c:905` `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total)`
- `bui_link_status_flips` (function) `gui/bui_chrome.c:964` `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y)`
- `bui_paint_link_status` (function) `gui/bui_chrome.c:968` `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left,
 ...`


Next: [API_p4.md](API_p4.md)
