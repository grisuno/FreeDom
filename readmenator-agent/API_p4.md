# API (page 4 of 28)
Previous: [API_p3.md](API_p3.md)

## gui/bui_items.c
Depends on: `gui/bui_shared.h`, `include/grid_tracks.h`
- `run_is_content` (function) `gui/bui_items.c:40` `static int run_is_content(const rd_block *bk)` -- Whether a run is real content, as opposed to the empty or whitespace-only placeholder a decorated box with nothing...
- `item_root_box_pass` (function) `gui/bui_items.c:50` `static int item_root_box_pass(const rd_doc *doc, size_t b0, size_t b1, int cbox,
                ...`
- `them` (function) `gui/bui_items.c:103` `* to them (jkanime's badge-only tiles keep their box). */
static int item_root_box_in(const rd_do...`
- `item_root_box` (function) `gui/bui_items.c:124` `static int item_root_box(const rd_doc *doc, size_t b0, size_t b1)` -- Root box of a flex/grid item, bounded by the container box page_view stamped on the item's runs (pv_run.cont_box_id).
- `itself` (function) `gui/bui_items.c:132` `* STRETCH itself (box_tree fills the line with it). */
int css_align_to_bt(int align_kw)`
- `box_edge_px` (function) `gui/bui_items.c:143` `double box_edge_px(int wpx)` -- Maps a css_align_kw (align-items/align-self) to the box_tree cross-axis alignment it drives.
- `box_min_width` (function) `gui/bui_items.c:159` `double box_min_width(const pv_box_def *d, double cb_w)` -- The declared min-width against a containing block cb_w wide (0: unknown, a percentage is then * cyclic and counts as...
- `rc_box_copy_decoration` (function) `gui/bui_items.c:170` `void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def)` -- Copies a box def's paint-time decoration (borders, radius, shadow, outline, background, gradient, background-image...
- `box_is_strict_descendant` (function) `gui/bui_items.c:251` `static int box_is_strict_descendant(const rd_doc *doc, int id, int anc)` -- True iff box `id` is a STRICT descendant of `anc` in the box tree (or anc < 0, * which means "no container box"...
- `nested_wrap_outer` (function) `gui/bui_items.c:274` `double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box,
                        ...` -- The horizontal edges (padding + border + margin) of the boxes that sit BETWEEN a flex item's own box and the nested...
- `alone` (function) `gui/bui_items.c:293` `* centred column item and its fields measured as the fields alone (180px). */ int bb = (d->box_sizing ==...`
- `block_space_px` (function) `gui/bui_items.c:309` `static double block_space_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
          ...` -- The advance of one collapsed word space in the font of block `b`: what separates two inline-level atoms written with...
- `item_sides_at_level` (function) `gui/bui_items.c:326` `item_sides item_sides_at_level(cairo_t *cr, const browser_window *w, const ui_theme *th,
        ...` -- item_sides for one item of container `cid`, plus the word space that precedes an atom of a MIXED anonymous...
- `item_sides_at_level_raw` (function) `gui/bui_items.c:345` `static item_sides item_sides_at_level_raw(const rd_doc *doc, size_t b0, size_t b1,
              ...` -- The sides proper.
- `container_box_of` (function) `gui/bui_items.c:397` `int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid)`
- `table` (function) `gui/bui_items.c:419` `* synthesised table (no descriptors to disagree) keeps the stamp. */
        if (cd != NULL && !c...`
- `container` (function) `gui/bui_items.c:429` `* were the container (github's tab pill). */ int item = item_at_level(doc, rd_at(doc, k), cid);`
- `row` (function) `gui/bui_items.c:476` `* label beside them shrank to one word per row (spec/page_view.md, jkanime/slashdot). */
static d...`
- `nothing` (function) `gui/bui_items.c:487` `* element is compressible: it contributes nothing (CSS Sizing 3 5.2.2), * so a 100%-wide cover does not inflate its...`
- `sized_atom_outer_w` (function) `gui/bui_items.c:523` `static double sized_atom_outer_w(const pv_box_def *d)` -- The outer width of the px-sized inline-block box d (its border box plus positive * margins), or 0 when d is not one.
- `empty_atom_outer_w` (function) `gui/bui_items.c:536` `double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk)`
- `sized_block_content_w` (function) `gui/bui_items.c:547` `static double sized_block_content_w(const rd_doc *doc, const rd_block *bk)` -- The content width a run's OWN block-level box declares in px (CSS 2.1 10.2), or 0 when it declares none, declares a...
- `box_declared_content_w` (function) `gui/bui_items.c:556` `double box_declared_content_w(const pv_box_def *d)` -- The content width a run's OWN block-level box declares in px (CSS 2.1 10.2), or 0 when it declares none, declares a...
- `inside` (function) `gui/bui_items.c:576` `* whatever its own items do inside (jkanime's fixed nav: one `<a display:flex>` per
 * entry, mea...`
- `blank_row` (function) `gui/bui_items.c:593` `static int blank_row(const rc_layout *M, const rc_row *r)` -- int top = -1; size_t nc = rd_cont_count(doc); for (int c = bk->cont_id, n = 0; c >= 0 && (size_t)c < nc && n <=...
- `atom_is_one_line` (function) `gui/bui_items.c:605` `static int atom_is_one_line(const rd_doc *doc, size_t b0, size_t b1, size_t k, int id)` -- /* A line of nothing but collapsible white space does not exist (CSS 2.1 16.6.1). static int blank_row(const...
- `inline_chain` (function) `gui/bui_items.c:618` `static int inline_chain(const rd_doc *doc, size_t b0, size_t b1, size_t k, int root, int atoms,
 ...` -- The inline-level boxes around run k, innermost first and below `root`, whose sides the text measure spends on the line.
- `chain_has` (function) `gui/bui_items.c:637` `static int chain_has(const int *chain, int n, int id)`
- `inline_side_w` (function) `gui/bui_items.c:643` `static double inline_side_w(const pv_box_def *d, int right)` -- atom_is_one_line(doc, b0, b1, k, id))) break; out[n++] = id; id = d->parent_id; } above = id; return n; } static int...
- `inline_floor_slack` (function) `gui/bui_items.c:650` `static double inline_floor_slack(const pv_box_def *d, double used)` -- static int chain_has(const int *chain, int n, int id) { for (int i = 0; i < n; ++i) if (chain[i] == id) return 1...
- `measure_root` (function) `gui/bui_items.c:660` `static int measure_root(const rd_doc *doc, size_t k, int root)` -- return p + box_edge_px(right ? d->bord_rw : d->bord_lw) + (m > 0.0 ? m : 0.0); } /* What an inline-block's...
- `measure_flow` (function) `gui/bui_items.c:668` `int measure_flow(const rd_doc *doc, size_t b0, size_t b1, int root)` -- box_edge_px(d->bord_lw) + box_edge_px(d->bord_rw); double slack = (double)d->box_min_w - edges - used; return (slack...
- `measure_runs_w` (function) `gui/bui_items.c:674` `static double measure_runs_w(cairo_t *cr, const browser_window *w,
                              ...` -- static int measure_root(const rd_doc *doc, size_t k, int root) { if (root >= 0) return root; int c = rd_at(doc...
- `width` (function) `gui/bui_items.c:751` `* the line: the layout spends its width (reconcile_boxes_below), so the * measure must too, or the label wraps...`
- `item_inner_inset` (function) `gui/bui_items.c:812` `static double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root, int atoms)` -- The horizontal padding, border and margin of the boxes between the runs and `root` that inline_chain leaves out (a...
- `measure_inner_w` (function) `gui/bui_items.c:835` `double measure_inner_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *do...`
- `measure_cell_w` (function) `gui/bui_items.c:848` `double measure_cell_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc...` -- What a table cell holds, its own declared width left out: the column algorithm weighs that one * apart, against this...
- `lines_at` (function) `gui/bui_items.c:857` `static size_t lines_at(cairo_t *cr, const browser_window *w, const ui_theme *th,
                ...` -- Lines block b takes when flowed alone at width W (scratch layout, the real * flow_text_block -- so the count cannot...
- `balanced_wrap_width` (function) `gui/bui_items.c:870` `double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
            ...`
- `run_cap_in_box` (function) `gui/bui_items.c:898` `double run_cap_in_box(const rc_state *s, const rd_doc *doc, const rd_block *b, double avail_w)` -- The used width cap of a run / a box: the tighter of its `width` and its * `max-width`, each its own...
- `run_width_cap` (function) `gui/bui_items.c:908` `double run_width_cap(const rd_block *b, double avail_w)`
- `def_width_cap` (function) `gui/bui_items.c:912` `double def_width_cap(const pv_box_def *d, double avail_w)`
- `def_declared_width` (function) `gui/bui_items.c:918` `double def_declared_width(const pv_box_def *d, double avail_w)` -- A DECLARED width (not a max-width alone), clamped by max-width: what an item's * flex base size is when the author...
- `cont_gap_px` (function) `gui/bui_items.c:927` `double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
                    ...` -- The column gap of a container in px.
- `item_least_w` (function) `gui/bui_items.c:935` `double item_least_w(const item_sides *sd)` -- The column gap of a container in px.
- `item_declared_basis` (function) `gui/bui_items.c:940` `double item_declared_basis(const rd_doc *doc, const item_sides *sd,
                             ...`
- `cont_bound_box` (function) `gui/bui_items.c:957` `int cont_bound_box(const rd_doc *doc, const pv_cont_def *cd, size_t b0, size_t b1)` -- The box that bounds the items of container cd over runs [b0, b1): its own, or for a table (whose synthesised grid...
- `item_contribution` (function) `gui/bui_items.c:972` `static double item_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,
       ...` -- What item [k, e) adds to the width of container cid: its max-content contribution when * `cyclic`, else its flex...
- `text` (function) `gui/bui_items.c:979` `* inside as flat text (one link's padding instead of three), so the float was * 16px short and its last link wrapped...`
- `layout` (function) `gui/bui_items.c:1014` `* hypothetical size in the real layout (Flexbox 9.2.3). */ if (ibd != NULL && box_min_width(ibd, content_w) > 0.0)...`
- `item_max_contribution` (function) `gui/bui_items.c:1022` `double item_max_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,
          ...`
- `item_run_floats` (function) `gui/bui_items.c:1029` `static int item_run_floats(const rd_doc *doc, const rd_block *b)` -- if (ibd != NULL && box_min_width(ibd, content_w) > 0.0) base = bx_flex_min_clamp(base, box_min_width(ibd...
- `runs_flow` (function) `gui/bui_items.c:1037` `static int runs_flow(const rd_doc *doc, size_t b0, size_t b1)` -- The flow runs [b0, b1) are laid out in: the outermost out-of-flow box among those that hold them, * -1 for the...
- `nested_cont_basis` (function) `gui/bui_items.c:1047` `double nested_cont_basis(cairo_t *cr, const browser_window *w,
                                co...`
- `flex_item_basis` (function) `gui/bui_items.c:1100` `double flex_item_basis(cairo_t *cr, const browser_window *w,
                              const ...`
- `icon_atom_box` (function) `gui/bui_items.c:1164` `int icon_atom_box(const rd_doc *doc, size_t run_i, size_t mate)` -- The innermost inline-block that holds a line-opening icon (`<button><svg></button> label`) and not the run sharing...
- `flows_as_text` (function) `gui/bui_items.c:1179` `static int flows_as_text(const rd_block *b)` -- const rd_block *b = rd_at(doc, run_i); if (b->kind != RD_SVG && b->kind != RD_IMAGE) return -1; int mate_id =...
- `text_atom_continues_line` (function) `gui/bui_items.c:1181` `int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id)`
- `atom_opens_line` (function) `gui/bui_items.c:1208` `int atom_opens_line(const rd_doc *doc, size_t i)` -- Whether run i starts a block whose own box is an inline atom that opens the line: an inline-block with more of the...
- `item_at_level` (function) `gui/bui_items.c:1224` `int item_at_level(const rd_doc *doc, const rd_block *bk, int cid)` -- Item index of run `bk` at container level `cid`: the run's own cont_item when it sits directly in cid, otherwise the...
- `item_child_cont` (function) `gui/bui_items.c:1239` `int item_child_cont(const rd_doc *doc, size_t b0, size_t b1, int cid)` -- The container on `bk`'s ancestor chain that is a DIRECT child of cid, or -1 when the run sits directly in cid.
- `child_cont_at_level` (function) `gui/bui_items.c:1248` `int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid)`
- `cont_in_view` (function) `gui/bui_items.c:1267` `int cont_in_view(const rd_doc *doc, int cid)` -- Whether container cid belongs to the layout being built: always on the page; in a Stage-2f sub-view only when its...
- `root_cont_of` (function) `gui/bui_items.c:1281` `int root_cont_of(const rd_doc *doc, int cid)`
- `box_under` (function) `gui/bui_items.c:1292` `int box_under(const rd_doc *doc, int child, int anc)` -- return 0; } int root_cont_of(const rd_doc *doc, int cid) { int c = cid; for (int guard = 0; c >= 0 && guard <...
- `box_inside_item` (function) `gui/bui_items.c:1303` `int box_inside_item(const rd_doc *doc, int bid, int cbox)`
- `cont_element_box` (function) `gui/bui_items.c:1309` `static int cont_element_box(const rd_doc *doc, const pv_cont_def *cd)` -- The box of container cd: its own, or for a table (whose synthesised grid names none) the box its * <table> element...
- `root_cont_in` (function) `gui/bui_items.c:1322` `int root_cont_in(const rd_doc *doc, int cid, int float_box)` -- root_cont_of, but never climbing OUT of the float founder whose box is float_box: a container laid out inside a...

## gui/bui_keys.c
Depends on: `gui/bui_shared.h`
- `control` (function) `gui/bui_keys.c:3` `* bar control (spec/find_text.md). */ #define _GNU_SOURCE #include "bui_shared.h" static void...`
- `mime_is_text` (function) `gui/bui_keys.c:16` `static int mime_is_text(const char *mime)` -- bui_keys — clipboard (wl_data_device), keyboard input through xkbcommon and the find bar control...
- `data_offer_source_actions` (function) `gui/bui_keys.c:34` `static void data_offer_source_actions(void *d, struct wl_data_offer *o, uint32_t a)`
- `data_offer_action` (function) `gui/bui_keys.c:37` `static void data_offer_action(void *d, struct wl_data_offer *o, uint32_t a)`
- `data_device_data_offer` (function) `gui/bui_keys.c:47` `static void data_device_data_offer(void *data, struct wl_data_device *dev,
                      ...` -- } static void data_offer_source_actions(void *d, struct wl_data_offer *o, uint32_t a) { (void)d; (void)o; (void)a; }...
- `data_device_selection` (function) `gui/bui_keys.c:59` `static void data_device_selection(void *data, struct wl_data_device *dev,
                       ...` -- The clipboard selection changed.
- `data_device_enter` (function) `gui/bui_keys.c:78` `static void data_device_enter(void *d, struct wl_data_device *dev, uint32_t serial,
             ...` -- wl_data_offer_destroy(w->selection_offer); if (offer == NULL) { w->selection_offer = NULL...
- `data_device_leave` (function) `gui/bui_keys.c:83` `static void data_device_leave(void *d, struct wl_data_device *dev)`
- `data_device_motion` (function) `gui/bui_keys.c:84` `static void data_device_motion(void *d, struct wl_data_device *dev, uint32_t t,
                 ...`
- `data_device_drop` (function) `gui/bui_keys.c:88` `static void data_device_drop(void *d, struct wl_data_device *dev)`
- `data_source_cancelled` (function) `gui/bui_keys.c:99` `static void data_source_cancelled(void *data, struct wl_data_source *src)` -- wl_fixed_t x, wl_fixed_t y) { (void)d; (void)dev; (void)t; (void)x; (void)y; } static void data_device_drop(void *d...
- `data_source_send` (function) `gui/bui_keys.c:105` `static void data_source_send(void *data, struct wl_data_source *src,
                            ...` -- .enter = data_device_enter, .leave = data_device_leave, .motion = data_device_motion, .drop = data_device_drop...
- `data_source_target` (function) `gui/bui_keys.c:118` `static void data_source_target(void *d, struct wl_data_source *s, const char *m)`
- `freebug_copy_console` (function) `gui/bui_keys.c:130` `void freebug_copy_console(browser_window *w)` -- Formats the entire Freebug console buffer and places it on the Wayland clipboard, so the user can paste the...
- `loop` (function) `gui/bui_keys.c:189` `* we return to the event loop (without this, the clipboard offer stays queued * and a paste that follows immediately...`
- `insert_pasted_text` (function) `gui/bui_keys.c:206` `static void insert_pasted_text(browser_window *w, const char *text, size_t len)` -- Inserts pasted bytes into whichever text target currently has focus (page input, User-Agent box, or the URL bar).
- `clipboard_copy` (function) `gui/bui_keys.c:304` `void clipboard_copy(browser_window *w)` -- Ctrl+C: copy the focused field's text (or, with nothing focused, the page address) * to the clipboard by owning a...
- `clipboard_set` (function) `gui/bui_keys.c:334` `void clipboard_set(browser_window *w, const char *text)` -- memcpy(selbuf, w->bs.url_bar + s, l); selbuf[l] = '\0'; text = selbuf; } else { text = w->bs.url_bar; } } else {...
- `clipboard_from_page` (function) `gui/bui_keys.c:352` `void clipboard_from_page(browser_window *w, const tab_page *page)` -- What a page (or a frame, or an extension popup) on screen asked to copy: only right after the user * pressed...
- `clipboard_cut` (function) `gui/bui_keys.c:362` `void clipboard_cut(browser_window *w)` -- What a page (or a frame, or an extension popup) on screen asked to copy: only right after the user * pressed...
- `keyboard_keymap` (function) `gui/bui_keys.c:371` `static void keyboard_keymap(void *data, struct wl_keyboard *kbd,
                            uint...`
- `keyboard_enter` (function) `gui/bui_keys.c:392` `static void keyboard_enter(void *d, struct wl_keyboard *kbd, uint32_t s,
                        ...`
- `keyboard_leave` (function) `gui/bui_keys.c:399` `static void keyboard_leave(void *d, struct wl_keyboard *kbd, uint32_t s, struct wl_surface *sf)`
- `key_sym_to_js_key` (function) `gui/bui_keys.c:407` `const char *key_sym_to_js_key(xkb_keysym_t sym)` -- Maps an xkb keysym to a JS event.key string.
- `key_sym_to_keycode` (function) `gui/bui_keys.c:434` `int key_sym_to_keycode(xkb_keysym_t sym)` -- Maps an xkb keysym to a JS keyCode number.
- `dispatch_js_event` (function) `gui/bui_keys.c:464` `void dispatch_js_event(browser_window *w, dom_node_id node_id,
                              cons...` -- case XKB_KEY_Tab: case XKB_KEY_KP_Tab: return 9; case XKB_KEY_Left: return 37; case XKB_KEY_Right: return 39; case...
- `mouse_item` (function) `gui/bui_keys.c:481` `static void mouse_item(browser_window *w, iq_item *it, dom_node_id node_id, const char *event_typ...`
- `dispatch_mouse_release` (function) `gui/bui_keys.c:505` `void dispatch_mouse_release(browser_window *w, dom_node_id node_id, int client_x, int client_y)`
- `fip_focus` (function) `gui/bui_keys.c:515` `static void fip_focus(browser_window *w)`
- `fip_open_bar` (function) `gui/bui_keys.c:524` `void fip_open_bar(browser_window *w)` -- input_pump(w); } /* --- Find bar control (spec/find_text.md) --- static void fip_focus(browser_window *w) {...
- `fip_close_bar` (function) `gui/bui_keys.c:535` `void fip_close_bar(browser_window *w)`
- `fip_step` (function) `gui/bui_keys.c:546` `static void fip_step(browser_window *w, int dir)` -- redraw(w); } void fip_close_bar(browser_window *w) { if (!w->fip_open) return; w->fip_open = 0; w->fip_focused = 0...
- `fip_edited` (function) `gui/bui_keys.c:555` `static void fip_edited(browser_window *w)` -- fip_clear_hits(w); redraw(w); } /* Enter / F3 (dir > 0) and Shift+Enter / Shift+F3 (dir < 0). static void...
- `fip_type` (function) `gui/bui_keys.c:561` `static void fip_type(browser_window *w, const char *s, size_t n)`
- `fip_key` (function) `gui/bui_keys.c:572` `static int fip_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl,
      ...` -- redraw(w); } static void fip_type(browser_window *w, const char *s, size_t n) { if (w->fip_selected) {...
- `fip_click` (function) `gui/bui_keys.c:605` `int fip_click(browser_window *w, double x, double y)` -- case XKB_KEY_End:   w->fip_selected = 0; tf_end(&w->fip_field);      redraw(w); return 1; default: break; } if (ctrl...
- `fip_hot_at` (function) `gui/bui_keys.c:620` `chl_find_part fip_hot_at(const browser_window *w, double x, double y)`
- `page_key_default` (function) `gui/bui_keys.c:628` `void page_key_default(browser_window *w, xkb_keysym_t sym)` -- case CHL_FIND_CLOSE: fip_close_bar(w); return 1; case CHL_FIND_BAR:   return 1; } return 1; } chl_find_part...
- `key_mark_sent` (function) `gui/bui_keys.c:672` `static void key_mark_sent(browser_window *w)` -- else if (sym == XKB_KEY_g) { if (was_g) goal = 0.0; else w->pending_g = 1; scrolled = was_g; } else { scrolled = 0...
- `key_released` (function) `gui/bui_keys.c:676` `static void key_released(browser_window *w, uint32_t key)`
- `dispatch_key` (function) `gui/bui_keys.c:701` `void dispatch_key(browser_window *w, dom_node_id nid, const char *key, int key_code, const char *...` -- if (fh_window_key(w->live.frames, w->live.fkey_uid, name, key_sym_to_keycode(sym), NULL) == 0)...
- `focus_next_field` (function) `gui/bui_keys.c:715` `static void focus_next_field(browser_window *w, int dir)` -- void dispatch_key(browser_window *w, dom_node_id nid, const char *key, int key_code, const char *text) { if...
- `handle_key_press` (function) `gui/bui_keys.c:733` `static void handle_key_press(browser_window *w, xkb_keysym_t sym, const char *utf8,
             ...` -- Performs the effect of a single key press.
- `key_is_repeatable` (function) `gui/bui_keys.c:1175` `static int key_is_repeatable(xkb_keysym_t sym, int n, int ctrl)` -- Keys whose held-down auto-repeat is safe and useful: text editing, cursor motion and scrolling.
- `key_repeat_arm` (function) `gui/bui_keys.c:1191` `static void key_repeat_arm(browser_window *w, uint32_t key)` -- Arms the repeat timer for key: first fire after repeat_delay ms, then every * 1/repeat_rate s.
- `key_repeat_stop` (function) `gui/bui_keys.c:1204` `static void key_repeat_stop(browser_window *w)` -- 1/repeat_rate s.
- `key_repeat_fire` (function) `gui/bui_keys.c:1215` `void key_repeat_fire(browser_window *w)` -- Re-fires the currently held key.
- `keyboard_key` (function) `gui/bui_keys.c:1229` `static void keyboard_key(void *data, struct wl_keyboard *kbd, uint32_t serial,
                  ...`
- `keyboard_modifiers` (function) `gui/bui_keys.c:1271` `static void keyboard_modifiers(void *data, struct wl_keyboard *kbd, uint32_t s,
                 ...`
- `keyboard_repeat_info` (function) `gui/bui_keys.c:1280` `static void keyboard_repeat_info(void *d, struct wl_keyboard *kbd, int32_t rate, int32_t delay)`

## gui/bui_layout.h
Depends on: `gui/bui_window.h`
Imported by: `gui/bui_shared.h`
- `smaller` (function) `gui/bui_layout.h:168` `* size when the content is smaller (height) or wider (min-width);`
- `rc_layout_reset` (function) `gui/bui_layout.h:321` `static inline void rc_layout_reset(rc_layout *L, int measure)` -- double         oof_sx[BT_MAX_POSITIONED]; double         oof_sy[BT_MAX_POSITIONED]; struct { rc_table_ctx ctx...
- `rc_state_reset` (function) `gui/bui_layout.h:576` `static inline void rc_state_reset(rc_state *s)`
- `it` (function) `gui/bui_layout.h:647` `* precedes it (CSS 2.1 9.2.2: inline-level wherever it sits);`

## gui/bui_load.c
Depends on: `gui/bui_shared.h`, `include/header_ops.h`
- `build_file_origin` (function) `gui/bui_load.c:53` `int build_file_origin(const char *path_or_url, char *out, size_t outsz)` -- Builds a "file:///<canonical absolute path>" origin from a local path (or passes through a file:// URL's path)....
- `build_host_filter` (function) `gui/bui_load.c:67` `hb_set *build_host_filter(void)` -- Builds the host filter from the user's .conf lists.
- `build_js_filter` (function) `gui/bui_load.c:83` `hb_set *build_js_filter(void)`
- `build_impersonate_optin` (function) `gui/bui_load.c:86` `int build_impersonate_optin(void)` -- No impersonate.conf: third signal is the user flag (FREEDOM_IMPERSONATE=1). * allow.conf AND js.conf AND this flag...
- `freedom_write_dir` (function) `gui/bui_load.c:95` `int freedom_write_dir(char *out, size_t cap)` -- The writable Freedom config dir: $FREEDOM_HOSTS_DIR if set, else ~/.config/freedom (created if absent).
- `list_append_host` (function) `gui/bui_load.c:117` `static int list_append_host(const char *filename, const char *host)` -- Appends `host` to one of the user's .conf lists in the writable config dir, skipping a duplicate.
- `list_text` (function) `gui/bui_load.c:148` `static char *list_text(const char *path)` -- } free(cur); if (dup) return LIST_DUPLICATE; } int fd = open(path, O_WRONLY | O_CREAT | O_APPEND, 0600); if (fd < 0...
- `list_replace` (function) `gui/bui_load.c:162` `static int list_replace(const char *path, const char *txt)` -- static char *list_text(const char *path) { size_t len = 0; uint8_t *raw = read_file_bounded(path...
- `reload_host_list` (function) `gui/bui_load.c:184` `static void reload_host_list(browser_window *w, int sel)`
- `rewrite_list` (function) `gui/bui_load.c:197` `static int rewrite_list(const char *file, const char *host, he_edit op)`
- `host_list_edit` (function) `gui/bui_load.c:216` `int host_list_edit(browser_window *w, int sel, const char *host, int add)` -- Adds host to one of the lists, or takes it out of it, and reloads the filter.
- `add_current_host_to_list` (function) `gui/bui_load.c:271` `int add_current_host_to_list(browser_window *w, int sel)` -- Appends the current page's host to one of the user's .conf lists (block/allow/js), * then reloads the in-memory...
- `load_favorites` (function) `gui/bui_load.c:304` `void load_favorites(browser_window *w)` -- Concatenates the allow.conf bodies along the same search path build_host_filter uses into one string: the omnibox...
- `omni_refresh` (function) `gui/bui_load.c:341` `void omni_refresh(browser_window *w)` -- Recomputes the omnibox autocomplete suggestions for the current URL-bar text.
- `profile_sync` (function) `gui/bui_load.c:372` `void profile_sync(browser_window *w)` -- Mirrors the session's persistable choices into w->prefs and seals them to disk.
- `remember_visit` (function) `gui/bui_load.c:389` `void remember_visit(browser_window *w, const char *url)` -- Records a committed navigation in the persistent history (dedup + cap live in prefs).
- `bookmark_star_state` (function) `gui/bui_load.c:398` `int bookmark_star_state(const browser_window *w)` -- The pill's bookmark star: 0 hidden (nothing to bookmark: start page, about:), 1 the * page is not bookmarked, 2 it...
- `bookmark_toggle_current` (function) `gui/bui_load.c:405` `void bookmark_toggle_current(browser_window *w)` -- The pill's bookmark star: 0 hidden (nothing to bookmark: start page, about:), 1 the * page is not bookmarked, 2 it...
- `proxy_addr_from_env` (function) `gui/bui_load.c:429` `static int proxy_addr_from_env(const char *envname, const char *deflt,
                          ...` -- Copies a proxy "host:port" into dst: if the env value is unset/empty the default is used; the literal "1" also means...
- `proxy` (function) `gui/bui_load.c:440` `* and enable each proxy ("1" => the default port);`
- `init_net_config` (function) `gui/bui_load.c:443` `void init_net_config(browser_window *w)` -- Builds the Tor/I2P routing config from the environment (Privacy by Default: opt-in, everything off unless explicitly...
- `is_https_url` (function) `gui/bui_load.c:453` `int is_https_url(const char *s)`
- `is_http_url` (function) `gui/bui_load.c:457` `static int is_http_url(const char *s)`
- `host_from_url` (function) `gui/bui_load.c:468` `int host_from_url(const char *url, char *out, size_t outsz)` -- A plain-http URL whose realm self-authenticates (an i2p eepsite today): it is * fetched over the network (through...
- `toggle_fullscreen` (function) `gui/bui_load.c:486` `void toggle_fullscreen(browser_window *w)` -- Fullscreen toggle: ALT+ENTER switches the window between windowed and * compositor-managed fullscreen.
- `input_is_interactive` (function) `gui/bui_load.c:501` `static int input_is_interactive(int input_type)` -- An editable control gets a live text field; submit/button/hidden do not.
- `input_is_editable` (function) `gui/bui_load.c:508` `int input_is_editable(int input_type)`
- `free_inputs` (function) `gui/bui_load.c:514` `static void free_inputs(browser_window *w)` -- dispatch to them, but they have no tf_field. static int input_is_interactive(int input_type) { return input_type ==...
- `free_images` (function) `gui/bui_load.c:522` `void free_images(browser_window *w)` -- int input_is_editable(int input_type) { return input_type == PV_IN_TEXT || input_type == PV_IN_PASSWORD ||...
- `find_bg_image` (function) `gui/bui_load.c:561` `const ui_bg_image *find_bg_image(const browser_window *w, const char *url)` -- The decoded background-image for url (a box's bg_image_url), or NULL when it has none (unset / blocked / failed...
- `set_packed_rgba` (function) `gui/bui_load.c:574` `void set_packed_rgba(cairo_t *cr, int col)` -- Sets a packed author color whose bits 24..30 carry its transparency (cv_parse_color_t7): * an opaque color is...
- `frame_auto_height` (function) `gui/bui_load.c:582` `static double frame_auto_height(const rd_doc *doc, const rd_block *blk, double used_w, double dec...` -- An <iframe> has no natural ratio (HTML 4.8.5): its height is the declared one, or what its * aspect-ratio gives the...
- `image_min_width` (function) `gui/bui_load.c:589` `double image_min_width(const rd_doc *doc, const rd_block *blk)`
- `image_display_size` (function) `gui/bui_load.c:594` `int image_display_size(const browser_window *w, const rd_block *blk,
                            ...`
- `placeholder_display_size` (function) `gui/bui_load.c:683` `int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w,
              ...`
- `rebuild_inputs` (function) `gui/bui_load.c:715` `void rebuild_inputs(browser_window *w)` -- Builds the live editable state for the current doc: one entry per editable * control, seeded with its declared value.
- `select_opts_of` (function) `gui/bui_load.c:742` `static const char *select_opts_of(const rd_block *b)`
- `refresh_inputs` (function) `gui/bui_load.c:747` `void refresh_inputs(browser_window *w, const rd_doc *old_doc)` -- The controls of a document a script rebuilt.
- `find_input_state` (function) `gui/bui_load.c:785` `ui_input_state *find_input_state(browser_window *w, const rd_block *blk)` -- st->sx = was[o].sx; st->sy = was[o].sy; st->goal = was[o].goal; st->seen = was[o].seen; st->seen_gen =...
- `set_doc` (function) `gui/bui_load.c:793` `void set_doc(browser_window *w, rd_doc *d)` -- The ONE way the window's document changes: every reassignment advances doc_serial, which * the retained layout's key...
- `clear_doc` (function) `gui/bui_load.c:801` `void clear_doc(browser_window *w)` -- Releases the structured render of the previous page (text mode resumes).
- `load_requests_reset` (function) `gui/bui_load.c:815` `void load_requests_reset(browser_window *w)` -- void clear_doc(browser_window *w) { select_close(w); pagemenu_close(w); textsel_free(w); free_inputs(w)...
- `set_cache` (function) `gui/bui_load.c:823` `void set_cache(browser_window *w, char *html, size_t len, const char *top)` -- motion_forget(w); w->hover_href = NULL; w->hover_cursor = CSS_CUR_UNSET; } /* Drops what a load script asked for...
- `img_css_w` (function) `gui/bui_load.c:840` `uint32_t img_css_w(const tab_image *img)` -- Wraps decoded ARGB32 pixels in a Cairo surface the painter can blit.
- `img_css_h` (function) `gui/bui_load.c:841` `uint32_t img_css_h(const tab_image *img)`
- `surface_from_pixels` (function) `gui/bui_load.c:843` `cairo_surface_t *surface_from_pixels(const tab_image *img)`
- `fetch_follow_navigable` (function) `gui/bui_load.c:902` `sf_status fetch_follow_navigable(const char *url, sf_config *cfg,
                               ...`
- `fetch_post_navigable` (function) `gui/bui_load.c:908` `sf_status fetch_post_navigable(const char *url, sf_config *cfg,
                                 ...`
- `page_host_allowlisted` (function) `gui/bui_load.c:932` `int page_host_allowlisted(const browser_window *w)`
- `ui_set_operator_insecure` (function) `gui/bui_load.c:941` `void ui_set_operator_insecure(int on)`
- `apply_operator_override` (function) `gui/bui_load.c:942` `void apply_operator_override(sf_config *cfg)`
- `aa_note` (function) `gui/bui_load.c:952` `static void aa_note(browser_window *w, const char *abs, const char *host)` -- A fetch thread asks: should `host` (pulled by the page at `abs`) be auto-allowed?
- `net_ctx_lock` (function) `gui/bui_load.c:984` `void net_ctx_lock(browser_window *w)` -- Everything a subresource fetch decides from the window, taken BEFORE the network: the resolved URL, its policy and...
- `net_ctx_unlock` (function) `gui/bui_load.c:985` `void net_ctx_unlock(browser_window *w)`
- `net_host_refused` (function) `gui/bui_load.c:987` `int net_host_refused(browser_window *w, const int *alive, const char *url, int page_trusted)`
- `gui_sub_own` (function) `gui/bui_load.c:998` `static int gui_sub_own(gui_sub_prep *p)` -- void net_ctx_lock(browser_window *w)   { (void)w; pthread_mutex_lock(&g_net_mu); } void...
- `gui_sub_from` (function) `gui/bui_load.c:1013` `static void gui_sub_from(gui_sub_prep *p, const char *top, int trusted, int top_rpolicy)` -- Who asks: the document the caller published (an iframe's, spec/req_meta.md) or the page itself. * One that does not...
- `ext_page_prepare` (function) `gui/bui_load.c:1028` `static int ext_page_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p)` -- An extension's own page asks (spec/ext_pages.md): gui_sub_perform serves its package, never * the network.
- `ext_net_prepare` (function) `gui/bui_load.c:1043` `static int ext_net_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p)` -- An extension's background or page asks the network (spec/ext_background.md "Red"): only the hosts * its manifest...
- `gui_sub_prepare` (function) `gui/bui_load.c:1071` `static int gui_sub_prepare(browser_window *w, const char *top, int trusted, int top_allowed,
    ...`
- `gui_sub_deliver` (function) `gui/bui_load.c:1118` `static int gui_sub_deliver(sf_response *resp, int *out_status, char **out_body, size_t *out_body_...` -- RSA-2048 leaf) at the relaxed strength: without it the page loads unstyled while * the user's explicit sovereignty...
- `ext_net_perform` (function) `gui/bui_load.c:1134` `static int ext_net_perform(gui_sub_prep *p, const char *method, const void *body, size_t body_len...` -- if (rb == NULL) { sf_response_free(resp); return -1; } if (resp->body_len != 0) memcpy(rb, resp->body...
- `ext_sub_redirected` (function) `gui/bui_load.c:1162` `static int ext_sub_redirected(const gui_sub_prep *p, uint16_t by, ext_req *q, const char *to,
   ...` -- An extension's webRequest sends a subresource elsewhere: a file of its own package, served here, or an * https...
- `gui_sub_perform` (function) `gui/bui_load.c:1180` `static int gui_sub_perform(gui_sub_prep *p, const char *top, uint64_t *id, char *to, size_t to_ca...` -- The network half: touches no window state (the cache is module-level and locked). id links the * webRequest events...
- `gui_image_prepare` (function) `gui/bui_load.c:1280` `static int gui_image_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p);`
- `gui_sub_fetch` (function) `gui/bui_load.c:1285` `static int gui_sub_fetch(browser_window *w, gui_net_ctx *c, int image, const char *method, const ...` -- One subresource, prepared and performed, following the redirects of extensions: each hop goes through the whole...
- `gui_subresource_fetch` (function) `gui/bui_load.c:1320` `int gui_subresource_fetch(void *vctx, const char *method, const char *url,
                      ...`
- `gui_ext_fetch` (function) `gui/bui_load.c:1331` `int gui_ext_fetch(void *vw, const char *page, int (*stop)(void *), void *stop_ctx, const char *me...` -- return -1; } int gui_subresource_fetch(void *vctx, const char *method, const char *url, const char *body, size_t...
- `gui_net_ctx_free` (function) `gui/bui_load.c:1343` `void gui_net_ctx_free(void *p)`
- `gui_net_ctx_new` (function) `gui/bui_load.c:1350` `gui_net_ctx *gui_net_ctx_new(browser_window *w)`
- `gui_net_ctx_retire` (function) `gui/bui_load.c:1365` `void gui_net_ctx_retire(gui_net_ctx *c)` -- if (w == NULL || w->cur_top == NULL) return NULL; gui_net_ctx *c = (gui_net_ctx *)calloc(1, sizeof *c); if (c ==...
- `gui_async_fetch` (function) `gui/bui_load.c:1372` `int gui_async_fetch(void *vctx, const char *method, const char *url,
                           c...`
- `hb_is_allowlisted` (function) `gui/bui_load.c:1409` `&& hb_is_allowlisted(w->hosts, phost) && hb_is_allowlisted(w->js_hosts, phost);`
- `gui_image_fetch` (function) `gui/bui_load.c:1425` `int gui_image_fetch(void *vctx, const char *method, const char *url,
                           c...`
- `gui_image_fetch_bg` (function) `gui/bui_load.c:1438` `int gui_image_fetch_bg(void *vctx, const char *method, const char *url,
                         ...` -- The same fetch for the page's image_loader threads: a gui_net_ctx names the page.
- `proceed` (function) `gui/bui_load.c:1455` `* may proceed (cfg and pr->allowlisted are then set);`
- `prepare_fetch` (function) `gui/bui_load.c:1458` `int prepare_fetch(browser_window *w, const char *url, sf_config *cfg,
                         fe...` -- Builds cfg for url and applies the pre-fetch gates.

## gui/bui_mask_img.c
Depends on: `gui/browser_ui_internal.h`, `include/box_style.h`, `include/css.h`
- `bui_paint_mask_image` (function) `gui/bui_mask_img.c:17` `int bui_paint_mask_image(cairo_t *c, cairo_surface_t *img, int nat_w, int nat_h,
                ...`

## gui/bui_media.c
Depends on: `gui/bui_shared.h`
- `bar` (function) `gui/bui_media.c:3` `* and the player bar (spec/video_controls.md). */ #define _GNU_SOURCE #include "bui_shared.h" static int...`
- `video_feeder_thread` (function) `gui/bui_media.c:11` `static void *video_feeder_thread(void *arg);`
- `v_read` (function) `gui/bui_media.c:34` `static int v_read(int fd, void *buf, size_t n)` -- EINTR/EAGAIN-safe pipe read — loops until all bytes arrive or hard error.
- `video_stop` (function) `gui/bui_media.c:90` `void video_stop(browser_window *w)`
- `hb_is_allowlisted` (function) `gui/bui_media.c:236` `have_host && hb_is_allowlisted(w->js_hosts, host), w != NULL && w->impersonate_optin);`
- `video_feed_cancelled` (function) `gui/bui_media.c:244` `static int video_feed_cancelled(void *ctx)` -- Fetches a single resource (m3u8 or TS segment) under the full policy gates: impersonation, routing, auth...
- `video_fetch_ex` (function) `gui/bui_media.c:250` `static sf_status video_fetch_ex(const char *url, browser_window *w, sf_response *resp,
          ...` -- cancellable: the feeder's fetches stop as soon as the pipeline is torn down (seek, stop), * so the join never waits...
- `video_fetch` (function) `gui/bui_media.c:265` `static sf_status video_fetch(const char *url, browser_window *w, sf_response *resp)`
- `video_play` (function) `gui/bui_media.c:275` `int video_play(browser_window *w, const char *m3u8_url)` -- Starts video playback from an m3u8 playlist URL.
- `video_pipeline_up` (function) `gui/bui_media.c:351` `static int video_pipeline_up(browser_window *w, size_t start_seg)` -- Spawns the decoder and the feeder thread starting at segment start_seg of the playlist already held in w->video_pl...
- `blocking` (function) `gui/bui_media.c:374` `* are blocking (POLLIN guaranteed data is available). */ int flags = fcntl(out_fd, F_GETFL, 0);`
- `video_seek_to` (function) `gui/bui_media.c:390` `void video_seek_to(browser_window *w, double t)` -- Seeks to t seconds: the segment containing t is where the feeder restarts (segment * granularity...
- `video_position_s` (function) `gui/bui_media.c:398` `double video_position_s(const browser_window *w)` -- Seeks to t seconds: the segment containing t is where the feeder restarts (segment * granularity...
- `video_toggle_pause` (function) `gui/bui_media.c:405` `void video_toggle_pause(browser_window *w)` -- Pause stops reading the decoder (backpressure stalls decoder and feeder) and drops the * audio sink; resume...
- `video_stop` (function) `gui/bui_media.c:420` `* each segment loop so a video_stop() in the main thread (which sets it to 0
 * then calls pthrea...`
- `video_draw_rect` (function) `gui/bui_media.c:497` `static void video_draw_rect(const browser_window *w, double *x, double *y,
                      ...` -- In fullscreen mode the video occupies the entire viewport (titlebar excluded * when CSD is active); otherwise the...
- `blit_video_frame` (function) `gui/bui_media.c:536` `int blit_video_frame(cairo_t *cr, browser_window *w,
                            double x, double...`
- `paint_video_row` (function) `gui/bui_media.c:564` `void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                       ...`
- `row_line_slack` (function) `gui/bui_media.c:636` `double row_line_slack(const rc_layout *L, const rc_row *r, double content_w)` -- Free space left on a row's LINE BOX after its last fragment, or a negative/zero value when the line is full.

## gui/bui_menu.c
Depends on: `gui/browser_ui_internal.h`
- `text_baseline` (function) `gui/bui_menu.c:31` `static void text_baseline(cairo_t *cr, const am_rect *r, double *base)`
- `zoom_button` (function) `gui/bui_menu.c:37` `static void zoom_button(cairo_t *cr, const ui_theme *th, const am_rect *b, int hot)`
- `paint_zoom_row` (function) `gui/bui_menu.c:43` `static void paint_zoom_row(cairo_t *cr, const ui_theme *th, const bui_menu_view *v, const am_rect...`
- `bui_paint_menu` (function) `gui/bui_menu.c:79` `void bui_paint_menu(cairo_t *cr, const ui_theme *th, const bui_menu_view *v)`

## gui/bui_minsize.c
Depends on: `gui/bui_shared.h`, `include/grid_tracks.h`
- `box_edges_x` (function) `gui/bui_minsize.c:6` `static double box_edges_x(const pv_box_def *d)`
- `sized_box_below` (function) `gui/bui_minsize.c:13` `static int sized_box_below(const rd_doc *doc, const rd_block *bk, int root)` -- The outermost box strictly between run `bk` and the item's root box that declares a px width, * or -1: whatever it...
- `run_compressible` (function) `gui/bui_minsize.c:27` `static int run_compressible(const rd_block *bk)` -- A replaced element sized by a percentage is compressible: it contributes nothing to a * min-content size (Sizing 3...
- `flow_min_content_w` (function) `gui/bui_minsize.c:32` `static double flow_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...` -- A replaced element sized by a percentage is compressible: it contributes nothing to a * min-content size (Sizing 3...
- `item_min_contribution` (function) `gui/bui_minsize.c:77` `double item_min_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,
          ...` -- } else { v = image_min_width(doc, bk);      /* compressible, but never below its min-width } if (v > best) best = v...
- `cont_min_content_w` (function) `gui/bui_minsize.c:98` `static double cont_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...` -- Min-content width of nested container cid holding runs [b0, b1): a single-line row needs all of its items side by...
- `item_min_content_w` (function) `gui/bui_minsize.c:123` `static double item_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...` -- Min-content width of the CONTENT of an item of container cid, its root box's edges out.
- `box_min_content_w` (function) `gui/bui_minsize.c:143` `double box_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
              ...` -- The preferred minimum width (CSS 2.1 10.3.7) of box `box` holding runs [b0, b1): its content's * min-content width...
- `flex_item_min_main` (function) `gui/bui_minsize.c:161` `double flex_item_min_main(cairo_t *cr, const browser_window *w,
                                 ...` -- Automatic minimum size of one flex item (CSS Flexbox 4.5), in the same border-box+margin units flex_item_basis...
- `grid_item_cell` (function) `gui/bui_minsize.c:202` `void grid_item_cell(const rd_doc *doc, size_t b0, int cid, grid_cell *out)`
- `grid_flow_columns` (function) `gui/bui_minsize.c:216` `void grid_flow_columns(const pv_cont_def *cd, grid_cell *cell, size_t n)`
- `grid_template` (function) `gui/bui_minsize.c:228` `static void grid_template(const pv_cont_def *cd, size_t ncols, int *track, int *minv)` -- The template of container cd over ncols columns.
- `grid_solve_columns` (function) `gui/bui_minsize.c:237` `double grid_solve_columns(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc ...`
- `grid_intrinsic_w` (function) `gui/bui_minsize.c:274` `double grid_intrinsic_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *d...`
- `float_under` (function) `gui/bui_minsize.c:299` `static int float_under(const rd_doc *doc, const rd_block *b, int root, int *box)` -- from[n] = k; to[n] = e; grid_item_cell(doc, k, cid, &cell[n]); ++n; } grid_flow_columns(cd, cell, n); /* auto-fill...
- `measure_float_lines_w` (function) `gui/bui_minsize.c:309` `double measure_float_lines_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_d...` -- Max-content width of runs [b0, b1) when box root holds floats: those between two clears stand side by side, with the...

## gui/bui_motion.c
Depends on: `gui/bui_shared.h`
- `motion_document` (function) `gui/bui_motion.c:10` `void motion_document(browser_window *w)`
- `motion_forget` (function) `gui/bui_motion.c:21` `void motion_forget(browser_window *w)`
- `motion_frame` (function) `gui/bui_motion.c:27` `int motion_frame(browser_window *w)`
- `motion_background` (function) `gui/bui_motion.c:34` `void motion_background(const pv_box_def *def, rc_box *bx)`

## gui/bui_mse.c
Depends on: `gui/bui_shared.h`
- `mse_answer` (function) `gui/bui_mse.c:14` `static void mse_answer(void *ctx, const mw_req *q, mw_rep *rep)`
- `mse_release` (function) `gui/bui_mse.c:15` `static void mse_release(void *ctx)`
- `mse_for_tab` (function) `gui/bui_mse.c:19` `msp_hub *mse_for_tab(tab *t)` -- The player hub of a document about to load; the tab holds its own reference.
- `mse_for_frame` (function) `gui/bui_mse.c:26` `void *mse_for_frame(tab *t)` -- The player hub of a document about to load; the tab holds its own reference.
- `mse_close_frame` (function) `gui/bui_mse.c:27` `void mse_close_frame(void *engine)`
- `paint_mse_frame` (function) `gui/bui_mse.c:33` `int paint_mse_frame(cairo_t *cr, browser_window *w, const rd_block *blk,
                    doub...` -- msp_hub *mse_for_tab(tab *t) { msp_hub *h = msp_new(1); if (h != NULL) tab_set_mse(t, mse_answer, msp_ref(h)...
- `mse_gap` (function) `gui/bui_mse.c:62` `static uint64_t mse_gap(const browser_window *w)`
- `mse_timeout` (function) `gui/bui_mse.c:68` `int mse_timeout(browser_window *w, uint64_t now)` -- cairo_fill(cr); cairo_restore(cr); } cairo_surface_destroy(s); msp_unlock_frame(w->live.mse); return ok; } static...
- `mse_step` (function) `gui/bui_mse.c:79` `void mse_step(browser_window *w)`
- `video_display_size` (function) `gui/bui_mse.c:97` `void video_display_size(const browser_window *w, const rd_block *blk, double box_w,
             ...` -- The used size of a <video>'s content box (CSS 2.1 10.3.2, 10.6.2): the declared axes, the other * one by the aspect...
- `video_row_rect` (function) `gui/bui_mse.c:119` `void video_row_rect(const browser_window *w, const rd_block *blk, double left, double ry,
       ...` -- Where a video row's content box lands: inside its own margin, border and padding.

## gui/bui_nav.c
Depends on: `gui/bui_shared.h`
- `reference` (function) `gui/bui_nav.c:23` `* reference (downgrade, foreign scheme, no resolvable base) navigates nowhere:
 * hostile content...`
- `do_load_as` (function) `gui/bui_nav.c:31` `void do_load_as(browser_window *w, const char *url, nav_cause why)` -- Resolves a clicked link's raw href against the current page location through the pure navigation policy and, only...
- `tab_new_from_page` (function) `gui/bui_nav.c:38` `static void tab_new_from_page(browser_window *w, const char *url, nav_cause why)` -- hostile content cannot drive an unsafe load. /* Navigates to an internal page (spec/about_page.md) with a history...
- `follow_link` (function) `gui/bui_nav.c:49` `static void follow_link(browser_window *w, const char *href)`
- `load` (function) `gui/bui_nav.c:58` `* without a load (spec/anchor.md);`
- `open_link_background` (function) `gui/bui_nav.c:86` `void open_link_background(browser_window *w, const char *href)` -- Middle-click / Ctrl+click on a link (Firefox): the target opens in a new tab next to this one that loads in the...
- `set_page_url` (function) `gui/bui_nav.c:109` `void set_page_url(browser_window *w, const char *url)` -- Makes url the page's base (link/image resolution) without touching the cached * source: after pushState the...
- `gui_ws_emit` (function) `gui/bui_nav.c:116` `void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len)`
- `gui_frame_top_msg` (function) `gui/bui_nav.c:147` `static void gui_frame_top_msg(void *ctx, const char *data, size_t len)` -- fh_top_msg_fn: a frame posted to the top document.
- `frames_drain` (function) `gui/bui_nav.c:160` `void frames_drain(browser_window *w)` -- Delivers the queued frame messages to the top document, one at a time.
- `frames_apply` (function) `gui/bui_nav.c:174` `static void frames_apply(browser_window *w, const tab_page *page)` -- void frames_drain(browser_window *w) { if (w->frame_draining) return; w->frame_draining = 1; while (w->live.frame_qn...
- `ws_apply_ops` (function) `gui/bui_nav.c:199` `void ws_apply_ops(browser_window *w, const tab_page *page)`
- `sf_ws_url_check` (function) `gui/bui_nav.c:210` `&& sf_ws_url_check(op->data) == SF_OK && rp_host_of(op->data, host, sizeof host) == 0 &&...`
- `apply_history_ops` (function) `gui/bui_nav.c:240` `void apply_history_ops(browser_window *w, const tab_page *page)` -- Mirrors the page's history.pushState/replaceState into the session history (spec/js_dom.md 7e): same-document...
- `history_step` (function) `gui/bui_nav.c:252` `void history_step(browser_window *w, int steps)` -- Moves steps entries through the session history (negative = back).
- `refresh_fragment_target` (function) `gui/bui_nav.c:294` `static void refresh_fragment_target(browser_window *w)` -- Re-points :target at the current entry's fragment after Back/Forward within a document * (spec/anchor.md 3c): the...
- `gui_navigate` (function) `gui/bui_nav.c:311` `browser_status gui_navigate(browser_window *w, const char *url)` -- Every new navigation from this window: the entry being left keeps its scroll (Back to it * restores it...
- `page_render_caps` (function) `gui/bui_nav.c:319` `static rdp_caps page_render_caps(const browser_window *w)` -- The caps a document of THIS page is rendered with: the user's toggles widened by the host's trust * (webcaps)...
- `tab_index_of_uid` (function) `gui/bui_nav.c:325` `int tab_index_of_uid(const browser_window *w, uint32_t uid)`
- `tab_top_url` (function) `gui/bui_nav.c:335` `static const char *tab_top_url(const browser_window *w, int idx)` -- } /* --- script-opened windows (spec/popup_link.md) --- int tab_index_of_uid(const browser_window *w, uint32_t uid)...
- `win_enqueue` (function) `gui/bui_nav.c:341` `void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id,
                   ...` -- Records a cross-window action for win_drain.
- `popup_open` (function) `gui/bui_nav.c:358` `static void popup_open(browser_window *w, uint32_t opener, const char *url, int token)` -- Opens a WindowProxy target in a new tab and links it to its opener (token 0 = noopener). "" is * about:blank.
- `window_url` (function) `gui/bui_nav.c:374` `static const char *window_url(const browser_window *w, uint32_t uid)` -- The WIN_* ops a page recorded: each is routed by popup_link and becomes a queued action.
- `frame_owner_tab` (function) `gui/bui_nav.c:386` `static int frame_owner_tab(const browser_window *w, uint32_t uid)` -- matched against the receiver's CURRENT origin with the iframe rule. /* The current URL of window uid: a tab's...
- `win_apply_ops` (function) `gui/bui_nav.c:394` `static void win_apply_ops(browser_window *w, const tab_page *page)`
- `gui_frame_uid` (function) `gui/bui_nav.c:424` `static uint32_t gui_frame_uid(void *ctx)` -- char *m = (bl <= (multi ?
- `gui_frame_win` (function) `gui/bui_nav.c:432` `static void gui_frame_win(void *ctx, uint32_t uid, const char *url, const tab_page *page)` -- fh_win_fn: what a frame operation asked of other windows, recorded for win_drain (never run * here: the frame host...
- `gui_port_hook` (function) `gui/bui_nav.c:459` `static size_t gui_port_hook(void *ctx, uint32_t from, uint32_t to, const char *ports, size_t len,...` -- Moves the MessagePort ends a message transfers ("gid:side,...") from window `from` to `to` and * writes the ones the...
- `split3` (function) `gui/bui_nav.c:478` `static int split3(const char *d, size_t n, size_t *hl, const char **pp, size_t *pl,
             ...` -- mp_ref r[MP_MAX_PER_MSG]; int k = mp_parse(ports, len, r, MP_MAX_PER_MSG); size_t n = 0; for (int i = 0; i < k; ++i)...
- `win_enqueue_msg` (function) `gui/bui_nav.c:493` `static void win_enqueue_msg(browser_window *w, uint32_t dest, int kind, const char *a, const char...` -- const char **rest, size_t *rl) { const char *a = memchr(d, '\n', n); if (a == NULL) return -1; hl = (size_t)(a - d)...
- `win_apply_ops_as` (function) `gui/bui_nav.c:509` `static void win_apply_ops_as(browser_window *w, uint32_t self, const char *self_url, int closable...`
- `gesture` (function) `gui/bui_nav.c:542` `* gesture (HTML 7.4.2.1), as in Firefox */ int owner = frame_owner_tab(w, self);`
- `has_live_popup` (function) `gui/bui_nav.c:664` `static int has_live_popup(const browser_window *w, uint32_t uid)` -- memset(&page, 0, sizeof page); if (tab_tick(w->live.tab_worker, w->live.js_tick_elapsed, &page) == TAB_OK)...
- `win_background_ticks` (function) `gui/bui_nav.c:673` `int win_background_ticks(browser_window *w, uint64_t now)` -- A parked tab waiting on its popup keeps its timers (an OAuth opener closes the popup from a setTimeout, polls...
- `win_act_waits` (function) `gui/bui_nav.c:695` `static int win_act_waits(browser_window *w, size_t i, int filling)` -- Whether queued action i has to wait: its frame is running a script (delivering now would hold the window until it...
- `more` (function) `gui/bui_nav.c:703` `* more (a reply, a close);`
- `win_drain` (function) `gui/bui_nav.c:704` `int win_drain(browser_window *w)` -- Runs the queued cross-window actions from the event loop, oldest first.
- `focus_follow_page` (function) `gui/bui_nav.c:750` `void focus_follow_page(browser_window *w, dom_node_id node)` -- The page's focus moved (a script's focus(), a label): the control painted for it takes the keyboard, natively.
- `apply_click_result` (function) `gui/bui_nav.c:766` `int apply_click_result(browser_window *w, tab_page *page)`
- `control_of_node` (function) `gui/bui_nav.c:845` `static const rd_block *control_of_node(const browser_window *w, int node, int type)` -- location.hash= / href='#x' (spec/anchor.md 3b): a same-document fragment navigation, after the view the handler...
- `form_has_password` (function) `gui/bui_nav.c:853` `static int form_has_password(const browser_window *w, int node)`
- `input_pump` (function) `gui/bui_nav.c:863` `void input_pump(browser_window *w)` -- } return NULL; } static int form_has_password(const browser_window *w, int node) { const rd_block *b =...
- `input_post` (function) `gui/bui_nav.c:873` `void input_post(browser_window *w, iq_item *it)` -- return 0; } /* Starts the next queued event on the page's worker, unless it is busy. void input_pump(browser_window...
- `input_default` (function) `gui/bui_nav.c:883` `static int input_default(browser_window *w, const iq_item *it, int prevented, int navigated)` -- What the window does after the page saw the event (activation behavior). navigated: a handler * already left this...
- `key_wait_step` (function) `gui/bui_nav.c:926` `int key_wait_step(browser_window *w, uint64_t now)` -- Keys a busy page did not answer in time act on the window anyway (spec/input_queue.md).
- `on_tab_async` (function) `gui/bui_nav.c:942` `void on_tab_async(browser_window *w)` -- Completion of the tab's background job (a tick, geometry or an input event).
- `settle_page` (function) `gui/bui_nav.c:982` `void settle_page(browser_window *w)` -- size_t lines_after = fb_buffer_count(&tp.console); int handled = apply_click_result(w, &tp); if (same_doc &&...
- `vcl_layout` (function) `gui/bui_nav.c:1000` `&& vcl_layout(w->video_rect.x, w->video_rect.y, w->video_rect.w, w->video_rect.h, &g);`
- `input_at_point` (function) `gui/bui_nav.c:1078` `const rd_block *input_at_point(browser_window *w, double px, double py)`
- `GET` (function) `gui/bui_nav.c:1107` `* the network under weaker rules than a GET (Zero Trust). */
void do_submit_post(browser_window *...`

## gui/bui_oof.c
Depends on: `gui/bui_shared.h`
- `box_path_of` (function) `gui/bui_oof.c:20` `int box_path_of(const rd_doc *doc, int block_id, int *out)` -- Box path root..block_id via the box-def parent_id chain (root first), written into out[RC_BOX_STACK_MAX].
- `oof_static_xy` (function) `gui/bui_oof.c:44` `void oof_static_xy(const rd_doc *doc, const rc_state *s, const ui_theme *th, double content_w,
  ...` -- Static position of an out-of-flow run met in the flow (CSS 2.1 10.3.7, 10.6.4): where a `position:static` box would...
- `rc_box_is_open` (function) `gui/bui_oof.c:77` `int rc_box_is_open(const rc_state *s, int bid)` -- Below the previous sibling's bottom margin, which waits in prev_bottom until the next * in-flow block spends it....
- `flex_container_of` (function) `gui/bui_oof.c:83` `const pv_cont_def *flex_container_of(const rd_doc *doc, int box)`
- `oof_static_note` (function) `gui/bui_oof.c:91` `void oof_static_note(rc_layout *L, size_t bid, double x, double y)`
- `oof_static_shift` (function) `gui/bui_oof.c:99` `void oof_static_shift(rc_layout *L, size_t from, double dx, double dy)`
- `trim_trailing_oof` (function) `gui/bui_oof.c:125` `static size_t trim_trailing_oof(const rd_doc *doc, size_t i, size_t j, int cont)` -- The end of container `cont`'s run range [i, j) without the out-of-flow boxes that come after it: * they are outside...
- `opens_inline_block` (function) `gui/bui_oof.c:138` `static int opens_inline_block(const rc_state *s, const rd_doc *doc, int bid)` -- they are outside its box, so their static position is below it, not its row's top. static size_t...
- `band_parent_box` (function) `gui/bui_oof.c:150` `static int band_parent_box(const rd_doc *doc, const rd_block *bk)` -- The box a run's OUTERMOST float founder sits in (its parent box), or -2 when the * founder carries no box of its own...
- `band_common_box_ex` (function) `gui/bui_oof.c:157` `static int band_common_box_ex(const rd_doc *doc, size_t start, size_t end, int skip_boxless)`
- `band_common_box` (function) `gui/bui_oof.c:182` `int band_common_box(const rd_doc *doc, size_t start, size_t end)`
- `table_outer_box` (function) `gui/bui_oof.c:188` `int table_outer_box(const rd_doc *doc, const pv_cont_def *cd, size_t start, size_t end)` -- The box around table cd, which has none of its own and spans runs [start, end).
- `context` (function) `gui/bui_oof.c:252` `* side by side inside the current box context (spec/float.md). Blocks are grouped by * float_id into items (document...`
- `row` (function) `gui/bui_oof.c:256` `* NEW band row (spec/float.md §7b), so consecutive full-width floats stack. Each * item's blocks flow into its...`
- `float_leads_with_child` (function) `gui/bui_oof.c:262` `static int float_leads_with_child(const rd_doc *doc, const rd_block *b)` -- The float's first run belongs to a block INSIDE the float: a float is a block formatting * context, so that block's...
- `layout_float_band` (function) `gui/bui_oof.c:268` `void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L,
                      ...`
- `whole` (function) `gui/bui_oof.c:484` `* that no longer fits beside them moves down whole (CSS 2.1 9.5.1). */ double room = ctx_w - fmax(0.0...`
- `flow` (function) `gui/bui_oof.c:684` `* collapse their vertical margins as in the main flow (CSS 2.1 8.3.1);`
- `it` (function) `gui/bui_oof.c:703` `* already sized it (see col_founder_set), so it is not a cap again. */ int fills_column = (si.col_founder_set &&...`
- `several` (function) `gui/bui_oof.c:766` `* several (float_many 0), a band of more than one keeps advancing. spec/float.md 6b.3. */
    if ...`
- `OUTER` (function) `gui/bui_oof.c:779` `* are OUTER (margin) edges (fx_float_rect contract): outx is the border x, * so the right outer edge adds the right...`
- `yet` (function) `gui/bui_oof.c:798` `* does not carry yet (WPT flex-abspos-staticpos-*). */
int runs_share_float(const rd_doc *doc, si...`
- `cont_in_outer_float` (function) `gui/bui_oof.c:815` `static int cont_in_outer_float(const rd_doc *doc, size_t i, size_t j, int cid)` -- The container cid of runs [i, j) lies inside ONE outer float, which also holds floats of its own (an * infobox table...
- `band_is_one_float` (function) `gui/bui_oof.c:829` `static int band_is_one_float(const rd_doc *doc, size_t i, size_t j)` -- static int cont_in_outer_float(const rd_doc *doc, size_t i, size_t j, int cid) { int key =...
- `float_goes_under` (function) `gui/bui_oof.c:839` `static int float_goes_under(const rc_state *s, const rd_block *b)` -- return fbox >= 0 && cbox >= 0 && box_path_has(doc, cbox, fbox); } /* One floated element makes up the whole band [i...
- `opens_bfc` (function) `gui/bui_oof.c:849` `static int opens_bfc(const rd_doc *doc, const rc_state *s, int id)` -- return 1; } /* The float of block b goes under every live one, which keep shortening the lines beside them. static...
- `layout_doc` (function) `gui/bui_oof.c:884` `void layout_doc(cairo_t *cr, const browser_window *w, double content_w,
                       rc...`
- `chain` (function) `gui/bui_oof.c:956` `* chain (the box that left the normal flow at this pen position);`
- `anchor` (function) `gui/bui_oof.c:1081` `* anchor (spec/float.md §7d.3) exactly like a text block. An * empty/hidden one leaves cur_top untouched, so this is...`
- `key` (function) `gui/bui_oof.c:1186` `* founders splits by key (stories, rail, footer nav each take * their column);`
- `inline` (function) `gui/bui_oof.c:1188` `* lays out whole inline (fail-open: today's path). */ if (getenv("FREEDOM_DEFER_DEBUG") != NULL) fprintf(stderr...`
- `have` (function) `gui/bui_oof.c:1238` `* as they always have (spec/float.md §6b.3). The line still open beside * the previous float is committed first, at...`
- `first` (function) `gui/bui_oof.c:1275` `* flush first (no-op when nothing is deferred). */ defer_flush(cr, w, L, &s, th, content_w, doc, &df);`
- `standalone` (function) `gui/bui_oof.c:1279` `* must not be treated as standalone (which would flush that line and give * the element a row of its own -- R7). */...`

## gui/bui_pagemenu.c
Depends on: `gui/bui_shared.h`, `include/data_url.h`, `include/page_menu.h`
- `pagemenu_close` (function) `gui/bui_pagemenu.c:34` `void pagemenu_close(browser_window *w)`
- `click_of` (function) `gui/bui_pagemenu.c:45` `static xu_ctx click_of(const struct page_menu *m)`
- `fill` (function) `gui/bui_pagemenu.c:50` `static void fill(browser_window *w, struct page_menu *m, pm_ctx *c, size_t only)` -- w->pmenu = NULL; if (m == NULL) return; free(m->link); free(m->image); free(m->selection); free(m->page); free(m); }...
- `place` (function) `gui/bui_pagemenu.c:80` `static void place(const browser_window *w, const struct page_menu *m, pm_box *b)`
- `link_address` (function) `gui/bui_pagemenu.c:86` `static char *link_address(const browser_window *w, const char *href)` -- const pm_row *p = &m->rows[i]; double kw = p->keys[0] != '\0' ? measure_slice(cr, p->keys, strlen(p->keys)) + 24.0...
- `image_address` (function) `gui/bui_pagemenu.c:95` `static char *image_address(const browser_window *w, const char *src)`
- `fetchable` (function) `gui/bui_pagemenu.c:102` `static int fetchable(const char *url)`
- `field_focus` (function) `gui/bui_pagemenu.c:104` `void field_focus(browser_window *w, const rd_block *ctl, dom_node_id was)`
- `tell_page` (function) `gui/bui_pagemenu.c:115` `static void tell_page(browser_window *w, dom_node_id node, const char *type, double x, double y)` -- static int fetchable(const char *url) { return url != NULL && strncmp(url, "https://", 8) == 0; } void...
- `page_hears` (function) `gui/bui_pagemenu.c:127` `static int page_hears(const browser_window *w)`
- `open_chrome` (function) `gui/bui_pagemenu.c:130` `static void open_chrome(browser_window *w, struct page_menu *m)` -- double top, h; content_geometry(w, &top, &h); iq_item it; iq_item_init(&it, IQ_MOUSE, (int)node)...
- `pagemenu_open` (function) `gui/bui_pagemenu.c:156` `void pagemenu_open(browser_window *w, double x, double y, int force)`
- `pagemenu_release` (function) `gui/bui_pagemenu.c:216` `void pagemenu_release(browser_window *w, double x, double y)`
- `pagemenu_allowed` (function) `gui/bui_pagemenu.c:223` `void pagemenu_allowed(browser_window *w, int prevented)`
- `pagemenu_step` (function) `gui/bui_pagemenu.c:230` `int pagemenu_step(browser_window *w, uint64_t now)`
- `search_for` (function) `gui/bui_pagemenu.c:237` `static void search_for(browser_window *w, const char *text)`
- `take` (function) `gui/bui_pagemenu.c:246` `static void take(browser_window *w, int row)`
- `pagemenu_shown` (function) `gui/bui_pagemenu.c:285` `int pagemenu_shown(const browser_window *w)`
- `pagemenu_press` (function) `gui/bui_pagemenu.c:287` `int pagemenu_press(browser_window *w, double x, double y)`
- `pagemenu_motion` (function) `gui/bui_pagemenu.c:300` `int pagemenu_motion(browser_window *w, double x, double y)`
- `pagemenu_key` (function) `gui/bui_pagemenu.c:310` `int pagemenu_key(browser_window *w, xkb_keysym_t sym)`
- `pagemenu_paint` (function) `gui/bui_pagemenu.c:328` `void pagemenu_paint(cairo_t *cr, browser_window *w)`


Next: [API_p5.md](API_p5.md)
