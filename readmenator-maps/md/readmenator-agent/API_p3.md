# API (page 3 of 20)
Previous: [API_p2.md](API_p2.md)

## gui/bui_items.c
Depends on: `gui/bui_shared.h`
- `run_is_content` (function) `gui/bui_items.c:37` `static int run_is_content(const rd_block *bk)` -- Whether a run is real content, as opposed to the empty or whitespace-only placeholder a decorated box with nothing...
- `item_root_box_pass` (function) `gui/bui_items.c:47` `static int item_root_box_pass(const rd_doc *doc, size_t b0, size_t b1, int cbox,
                ...`
- `them` (function) `gui/bui_items.c:100` `* to them (jkanime's badge-only tiles keep their box). */
static int item_root_box_in(const rd_do...`
- `item_root_box` (function) `gui/bui_items.c:121` `static int item_root_box(const rd_doc *doc, size_t b0, size_t b1)` -- Root box of a flex/grid item, bounded by the container box page_view stamped on the item's runs (pv_run.cont_box_id).
- `itself` (function) `gui/bui_items.c:129` `* STRETCH itself (box_tree fills the line with it). */
int css_align_to_bt(int align_kw)`
- `box_edge_px` (function) `gui/bui_items.c:140` `double box_edge_px(int wpx)` -- Maps a css_align_kw (align-items/align-self) to the box_tree cross-axis alignment it drives.
- `rc_box_copy_decoration` (function) `gui/bui_items.c:160` `void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def)` -- Copies a box def's paint-time decoration (borders, radius, shadow, outline, background, gradient, background-image...
- `box_is_strict_descendant` (function) `gui/bui_items.c:243` `static int box_is_strict_descendant(const rd_doc *doc, int id, int anc)` -- True iff box `id` is a STRICT descendant of `anc` in the box tree (or anc < 0, * which means "no container box"...
- `nested_wrap_outer` (function) `gui/bui_items.c:266` `double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box,
                        ...` -- The horizontal edges (padding + border + margin) of the boxes that sit BETWEEN a flex item's own box and the nested...
- `alone` (function) `gui/bui_items.c:285` `* centred column item and its fields measured as the fields alone (180px). */ int bb = (d->box_sizing ==...`
- `block_space_px` (function) `gui/bui_items.c:301` `static double block_space_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
          ...` -- The advance of one collapsed word space in the font of block `b`: what separates two inline-level atoms written with...
- `item_sides_at_level` (function) `gui/bui_items.c:318` `item_sides item_sides_at_level(cairo_t *cr, const browser_window *w, const ui_theme *th,
        ...` -- item_sides for one item of container `cid`, plus the word space that precedes an atom of a MIXED anonymous...
- `item_sides_at_level_raw` (function) `gui/bui_items.c:337` `static item_sides item_sides_at_level_raw(const rd_doc *doc, size_t b0, size_t b1,
              ...` -- The sides proper.
- `container_box_of` (function) `gui/bui_items.c:389` `int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid)`
- `table` (function) `gui/bui_items.c:411` `* synthesised table (no descriptors to disagree) keeps the stamp. */
        if (cd != NULL && !c...`
- `container` (function) `gui/bui_items.c:421` `* were the container (github's tab pill). */ int item = item_at_level(doc, rd_at(doc, k), cid);`
- `row` (function) `gui/bui_items.c:466` `* label beside them shrank to one word per row (spec/page_view.md, jkanime/slashdot). */
static d...`
- `empty_atom_outer_w` (function) `gui/bui_items.c:507` `double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk)` -- Outer width of a run that is an EMPTY inline-block with a declared width (an icon * atom), 0 otherwise -- the same...
- `sized_block_content_w` (function) `gui/bui_items.c:526` `static double sized_block_content_w(const rd_doc *doc, const rd_block *bk)` -- The content width a run's OWN block-level box declares in px (CSS 2.1 10.2), or 0 when it declares none, declares a...
- `box_declared_content_w` (function) `gui/bui_items.c:532` `double box_declared_content_w(const pv_box_def *d)` -- The content width a run's OWN block-level box declares in px (CSS 2.1 10.2), or 0 when it declares none, declares a...
- `inside` (function) `gui/bui_items.c:552` `* whatever its own items do inside (jkanime's fixed nav: one `<a display:flex>` per
 * entry, mea...`
- `measure_runs_w` (function) `gui/bui_items.c:571` `static double measure_runs_w(cairo_t *cr, const browser_window *w,
                              ...` -- inline_root: -2 = the measure does not spend inline boxes' padding/border (the callers add it through...
- `width` (function) `gui/bui_items.c:629` `* the line: the layout spends its width (reconcile_boxes_below), so the * measure must too, or the label wraps...`
- `measure_item_w_ex` (function) `gui/bui_items.c:679` `double measure_item_w_ex(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *...`
- `measure_cell_w` (function) `gui/bui_items.c:686` `double measure_cell_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc...` -- What a table cell holds, its own declared width left out: the column algorithm weighs that one * apart, against this...
- `measure_item_w_at` (function) `gui/bui_items.c:691` `double measure_item_w_at(cairo_t *cr, const browser_window *w,
                                co...`
- `lines_at` (function) `gui/bui_items.c:699` `static size_t lines_at(cairo_t *cr, const browser_window *w, const ui_theme *th,
                ...` -- Lines block b takes when flowed alone at width W (scratch layout, the real * flow_text_block -- so the count cannot...
- `balanced_wrap_width` (function) `gui/bui_items.c:712` `double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
            ...`
- `item_inner_inset_ex` (function) `gui/bui_items.c:733` `static double item_inner_inset_ex(const rd_doc *doc, size_t b0, size_t b1, int root,
            ...` -- The horizontal padding+border of the boxes that sit INSIDE a flex/grid item, between its text and the item's own...
- `item_inner_inset` (function) `gui/bui_items.c:764` `double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root)`
- `measure_item_content_w` (function) `gui/bui_items.c:774` `double measure_item_content_w(cairo_t *cr, const browser_window *w,
                             ...`
- `run_width_cap` (function) `gui/bui_items.c:794` `double run_width_cap(const rd_block *b, double avail_w)` -- The used width cap of a run / a box: the tighter of its `width` and its * `max-width`, each its own...
- `def_width_cap` (function) `gui/bui_items.c:798` `double def_width_cap(const pv_box_def *d, double avail_w)`
- `def_declared_width` (function) `gui/bui_items.c:804` `double def_declared_width(const pv_box_def *d, double avail_w)` -- A DECLARED width (not a max-width alone), clamped by max-width: what an item's * flex base size is when the author...
- `cont_gap_px` (function) `gui/bui_items.c:813` `double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
                    ...` -- The column gap of a container in px.
- `item_declared_basis` (function) `gui/bui_items.c:820` `double item_declared_basis(const rd_doc *doc, const item_sides *sd,
                             ...`
- `nested_cont_basis` (function) `gui/bui_items.c:834` `double nested_cont_basis(cairo_t *cr, const browser_window *w,
                                co...`
- `layout` (function) `gui/bui_items.c:902` `* hypothetical size in the real layout (Flexbox 9.2.3). */ if (ibd != NULL && ibd->box_min_w > 0) base =...`
- `flex_item_basis` (function) `gui/bui_items.c:916` `double flex_item_basis(cairo_t *cr, const browser_window *w,
                              const ...`
- `icon_atom_box` (function) `gui/bui_items.c:981` `int icon_atom_box(const rd_doc *doc, size_t run_i, size_t mate)` -- The innermost inline-block that holds a line-opening icon (`<button><svg></button> label`) and not the run sharing...
- `text_atom_continues_line` (function) `gui/bui_items.c:995` `int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id)`
- `item_at_level` (function) `gui/bui_items.c:1020` `int item_at_level(const rd_doc *doc, const rd_block *bk, int cid)` -- Item index of run `bk` at container level `cid`: the run's own cont_item when it sits directly in cid, otherwise the...
- `child_cont_at_level` (function) `gui/bui_items.c:1035` `int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid)` -- The container on `bk`'s ancestor chain that is a DIRECT child of cid, or -1 when the run sits directly in cid.
- `cont_in_view` (function) `gui/bui_items.c:1054` `int cont_in_view(const rd_doc *doc, int cid)` -- Whether container cid belongs to the layout being built: always on the page; in a Stage-2f sub-view only when its...
- `root_cont_of` (function) `gui/bui_items.c:1068` `int root_cont_of(const rd_doc *doc, int cid)`
- `box_under` (function) `gui/bui_items.c:1079` `int box_under(const rd_doc *doc, int child, int anc)` -- return 0; } int root_cont_of(const rd_doc *doc, int cid) { int c = cid; for (int guard = 0; c >= 0 && guard <...
- `box_inside_item` (function) `gui/bui_items.c:1090` `int box_inside_item(const rd_doc *doc, int bid, int cbox)`
- `root_cont_in` (function) `gui/bui_items.c:1100` `int root_cont_in(const rd_doc *doc, int cid, int float_box)` -- root_cont_of, but never climbing OUT of the float founder whose box is float_box: a container laid out inside a...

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
- `insert_pasted_text` (function) `gui/bui_keys.c:198` `static void insert_pasted_text(browser_window *w, const char *text, size_t len)` -- Inserts pasted bytes into whichever text target currently has focus (page input, User-Agent box, or the URL bar).
- `clipboard_copy` (function) `gui/bui_keys.c:262` `static void clipboard_copy(browser_window *w)` -- Ctrl+C: copy the focused field's text (or, with nothing focused, the page address) * to the clipboard by owning a...
- `keyboard_keymap` (function) `gui/bui_keys.c:310` `static void keyboard_keymap(void *data, struct wl_keyboard *kbd,
                            uint...`
- `keyboard_enter` (function) `gui/bui_keys.c:331` `static void keyboard_enter(void *d, struct wl_keyboard *kbd, uint32_t s,
                        ...`
- `keyboard_leave` (function) `gui/bui_keys.c:338` `static void keyboard_leave(void *d, struct wl_keyboard *kbd, uint32_t s, struct wl_surface *sf)`
- `key_sym_to_js_key` (function) `gui/bui_keys.c:346` `static const char *key_sym_to_js_key(xkb_keysym_t sym)` -- Maps an xkb keysym to a JS event.key string.
- `key_sym_to_keycode` (function) `gui/bui_keys.c:372` `static int key_sym_to_keycode(xkb_keysym_t sym)` -- Maps an xkb keysym to a JS keyCode number.
- `dispatch_js_event` (function) `gui/bui_keys.c:402` `void dispatch_js_event(browser_window *w, dom_node_id node_id,
                              cons...` -- case XKB_KEY_Tab: case XKB_KEY_KP_Tab: return 9; case XKB_KEY_Left: return 37; case XKB_KEY_Right: return 39; case...
- `mouse_item` (function) `gui/bui_keys.c:419` `static void mouse_item(browser_window *w, iq_item *it, dom_node_id node_id, const char *event_typ...`
- `dispatch_mouse_release` (function) `gui/bui_keys.c:443` `void dispatch_mouse_release(browser_window *w, dom_node_id node_id, int client_x, int client_y)`
- `fip_focus` (function) `gui/bui_keys.c:453` `static void fip_focus(browser_window *w)`
- `fip_open_bar` (function) `gui/bui_keys.c:462` `void fip_open_bar(browser_window *w)` -- input_pump(w); } /* --- Find bar control (spec/find_text.md) --- static void fip_focus(browser_window *w) {...
- `fip_close_bar` (function) `gui/bui_keys.c:473` `void fip_close_bar(browser_window *w)`
- `fip_step` (function) `gui/bui_keys.c:484` `static void fip_step(browser_window *w, int dir)` -- redraw(w); } void fip_close_bar(browser_window *w) { if (!w->fip_open) return; w->fip_open = 0; w->fip_focused = 0...
- `fip_edited` (function) `gui/bui_keys.c:493` `static void fip_edited(browser_window *w)` -- fip_clear_hits(w); redraw(w); } /* Enter / F3 (dir > 0) and Shift+Enter / Shift+F3 (dir < 0). static void...
- `fip_type` (function) `gui/bui_keys.c:499` `static void fip_type(browser_window *w, const char *s, size_t n)`
- `fip_key` (function) `gui/bui_keys.c:510` `static int fip_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl,
      ...` -- redraw(w); } static void fip_type(browser_window *w, const char *s, size_t n) { if (w->fip_selected) {...
- `fip_click` (function) `gui/bui_keys.c:543` `int fip_click(browser_window *w, double x, double y)` -- case XKB_KEY_End:   w->fip_selected = 0; tf_end(&w->fip_field);      redraw(w); return 1; default: break; } if (ctrl...
- `fip_hot_at` (function) `gui/bui_keys.c:558` `chl_find_part fip_hot_at(const browser_window *w, double x, double y)`
- `page_key_default` (function) `gui/bui_keys.c:566` `void page_key_default(browser_window *w, xkb_keysym_t sym)` -- case CHL_FIND_CLOSE: fip_close_bar(w); return 1; case CHL_FIND_BAR:   return 1; } return 1; } chl_find_part...
- `key_mark_sent` (function) `gui/bui_keys.c:609` `static void key_mark_sent(browser_window *w)` -- else if (sym == XKB_KEY_g) { if (was_g) goal = 0.0; else w->pending_g = 1; scrolled = was_g; } else { scrolled = 0...
- `key_released` (function) `gui/bui_keys.c:613` `static void key_released(browser_window *w, uint32_t key)`
- `dispatch_key` (function) `gui/bui_keys.c:637` `static void dispatch_key(browser_window *w, dom_node_id nid, const char *key, int key_code,
     ...` -- if (fh_window_key(w->live.frames, w->live.fkey_uid, name, key_sym_to_keycode(sym), NULL) == 0)...
- `focus_next_field` (function) `gui/bui_keys.c:652` `static void focus_next_field(browser_window *w, int dir)` -- const char *text) { if (!w->caps.js || w->live.tab_worker == NULL || nid == DOM_NODE_NONE || key == NULL) return...
- `handle_key_press` (function) `gui/bui_keys.c:670` `static void handle_key_press(browser_window *w, xkb_keysym_t sym, const char *utf8,
             ...` -- Performs the effect of a single key press.
- `key_is_repeatable` (function) `gui/bui_keys.c:1088` `static int key_is_repeatable(xkb_keysym_t sym, int n, int ctrl)` -- Keys whose held-down auto-repeat is safe and useful: text editing, cursor motion and scrolling.
- `key_repeat_arm` (function) `gui/bui_keys.c:1104` `static void key_repeat_arm(browser_window *w, uint32_t key)` -- Arms the repeat timer for key: first fire after repeat_delay ms, then every * 1/repeat_rate s.
- `key_repeat_stop` (function) `gui/bui_keys.c:1117` `static void key_repeat_stop(browser_window *w)` -- 1/repeat_rate s.
- `key_repeat_fire` (function) `gui/bui_keys.c:1128` `void key_repeat_fire(browser_window *w)` -- Re-fires the currently held key.
- `keyboard_key` (function) `gui/bui_keys.c:1142` `static void keyboard_key(void *data, struct wl_keyboard *kbd, uint32_t serial,
                  ...`
- `keyboard_modifiers` (function) `gui/bui_keys.c:1184` `static void keyboard_modifiers(void *data, struct wl_keyboard *kbd, uint32_t s,
                 ...`
- `keyboard_repeat_info` (function) `gui/bui_keys.c:1193` `static void keyboard_repeat_info(void *d, struct wl_keyboard *kbd, int32_t rate, int32_t delay)`

## gui/bui_layout.h
Depends on: `gui/bui_window.h`
Imported by: `gui/bui_shared.h`
- `smaller` (function) `gui/bui_layout.h:149` `* size when the content is smaller (height) or wider (min-width);`
- `it` (function) `gui/bui_layout.h:551` `* precedes it (CSS 2.1 9.2.2: inline-level wherever it sits);`

## gui/bui_load.c
Depends on: `gui/bui_shared.h`
- `build_file_origin` (function) `gui/bui_load.c:52` `int build_file_origin(const char *path_or_url, char *out, size_t outsz)` -- Builds a "file:///<canonical absolute path>" origin from a local path (or passes through a file:// URL's path)....
- `build_host_filter` (function) `gui/bui_load.c:66` `hb_set *build_host_filter(void)` -- Builds the host filter from the user's .conf lists.
- `build_js_filter` (function) `gui/bui_load.c:82` `hb_set *build_js_filter(void)`
- `build_impersonate_optin` (function) `gui/bui_load.c:85` `int build_impersonate_optin(void)` -- No impersonate.conf: third signal is the user flag (FREEDOM_IMPERSONATE=1). * allow.conf AND js.conf AND this flag...
- `freedom_write_dir` (function) `gui/bui_load.c:94` `int freedom_write_dir(char *out, size_t cap)` -- The writable Freedom config dir: $FREEDOM_HOSTS_DIR if set, else ~/.config/freedom (created if absent).
- `list_append_host` (function) `gui/bui_load.c:116` `static int list_append_host(const char *filename, const char *host)` -- Appends `host` to one of the user's .conf lists in the writable config dir, skipping a duplicate.
- `reload_host_list` (function) `gui/bui_load.c:146` `static void reload_host_list(browser_window *w, int sel)`
- `add_current_host_to_list` (function) `gui/bui_load.c:195` `int add_current_host_to_list(browser_window *w, int sel)` -- Appends the current page's host to one of the user's .conf lists (block/allow/js), * then reloads the in-memory...
- `load_favorites` (function) `gui/bui_load.c:229` `void load_favorites(browser_window *w)` -- Concatenates the allow.conf bodies along the same search path build_host_filter uses into one string: the omnibox...
- `omni_refresh` (function) `gui/bui_load.c:266` `void omni_refresh(browser_window *w)` -- Recomputes the omnibox autocomplete suggestions for the current URL-bar text.
- `profile_sync` (function) `gui/bui_load.c:297` `void profile_sync(browser_window *w)` -- Mirrors the session's persistable choices into w->prefs and seals them to disk.
- `remember_visit` (function) `gui/bui_load.c:314` `void remember_visit(browser_window *w, const char *url)` -- Records a committed navigation in the persistent history (dedup + cap live in prefs).
- `bookmark_star_state` (function) `gui/bui_load.c:323` `int bookmark_star_state(const browser_window *w)` -- The pill's bookmark star: 0 hidden (nothing to bookmark: start page, about:), 1 the * page is not bookmarked, 2 it...
- `bookmark_toggle_current` (function) `gui/bui_load.c:330` `void bookmark_toggle_current(browser_window *w)` -- The pill's bookmark star: 0 hidden (nothing to bookmark: start page, about:), 1 the * page is not bookmarked, 2 it...
- `proxy_addr_from_env` (function) `gui/bui_load.c:354` `static int proxy_addr_from_env(const char *envname, const char *deflt,
                          ...` -- Copies a proxy "host:port" into dst: if the env value is unset/empty the default is used; the literal "1" also means...
- `proxy` (function) `gui/bui_load.c:365` `* and enable each proxy ("1" => the default port);`
- `init_net_config` (function) `gui/bui_load.c:368` `void init_net_config(browser_window *w)` -- Builds the Tor/I2P routing config from the environment (Privacy by Default: opt-in, everything off unless explicitly...
- `is_https_url` (function) `gui/bui_load.c:378` `int is_https_url(const char *s)`
- `is_http_url` (function) `gui/bui_load.c:382` `static int is_http_url(const char *s)`
- `host_from_url` (function) `gui/bui_load.c:393` `int host_from_url(const char *url, char *out, size_t outsz)` -- A plain-http URL whose realm self-authenticates (an i2p eepsite today): it is * fetched over the network (through...
- `toggle_fullscreen` (function) `gui/bui_load.c:411` `void toggle_fullscreen(browser_window *w)` -- Fullscreen toggle: ALT+ENTER switches the window between windowed and * compositor-managed fullscreen.
- `input_is_interactive` (function) `gui/bui_load.c:426` `static int input_is_interactive(int input_type)` -- An editable control gets a live text field; submit/button/hidden do not.
- `input_is_editable` (function) `gui/bui_load.c:432` `int input_is_editable(int input_type)`
- `free_inputs` (function) `gui/bui_load.c:438` `static void free_inputs(browser_window *w)` -- are not text-editable -- they are tracked via rebuild_inputs so clicks * dispatch to them, but they have no...
- `free_images` (function) `gui/bui_load.c:446` `void free_images(browser_window *w)` -- int input_is_editable(int input_type) { return input_type == PV_IN_TEXT || input_type == PV_IN_PASSWORD ||...
- `find_bg_image` (function) `gui/bui_load.c:485` `const ui_bg_image *find_bg_image(const browser_window *w, const char *url)` -- The decoded background-image for url (a box's bg_image_url), or NULL when it has none (unset / blocked / failed...
- `set_packed_rgba` (function) `gui/bui_load.c:498` `void set_packed_rgba(cairo_t *cr, int col)` -- Sets a packed author color whose bits 24..30 carry its transparency (cv_parse_color_t7): * an opaque color is...
- `frame_auto_height` (function) `gui/bui_load.c:506` `static double frame_auto_height(const rd_doc *doc, const rd_block *blk, double used_w, double dec...` -- An <iframe> has no natural ratio (HTML 4.8.5): its height is the declared one, or what its * aspect-ratio gives the...
- `image_display_size` (function) `gui/bui_load.c:513` `int image_display_size(const browser_window *w, const rd_block *blk,
                            ...`
- `placeholder_display_size` (function) `gui/bui_load.c:590` `int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w,
              ...`
- `rebuild_inputs` (function) `gui/bui_load.c:622` `void rebuild_inputs(browser_window *w)` -- Builds the live editable state for the current doc: one entry per editable * control, seeded with its declared value.
- `refresh_inputs` (function) `gui/bui_load.c:650` `void refresh_inputs(browser_window *w, const rd_doc *old_doc)` -- The controls of a document a script rebuilt.
- `find_input_state` (function) `gui/bui_load.c:680` `ui_input_state *find_input_state(browser_window *w, const rd_block *blk)` -- size_t o = (at + k) % nwas; at = o + 1; const char *v0 = was[o].blk->value, *v1 = st->blk->value; int same =...
- `set_doc` (function) `gui/bui_load.c:688` `void set_doc(browser_window *w, rd_doc *d)` -- The ONE way the window's document changes: every reassignment advances doc_serial, which * the retained layout's key...
- `clear_doc` (function) `gui/bui_load.c:695` `void clear_doc(browser_window *w)` -- Releases the structured render of the previous page (text mode resumes).
- `load_requests_reset` (function) `gui/bui_load.c:705` `void load_requests_reset(browser_window *w)` -- Releases the structured render of the previous page (text mode resumes).
- `set_cache` (function) `gui/bui_load.c:713` `void set_cache(browser_window *w, char *html, size_t len, const char *top)` -- if (w->doc != NULL) { rd_free(w->doc); set_doc(w, NULL); } w->hover_href = NULL; w->hover_cursor = CSS_CUR_UNSET; }...
- `img_css_w` (function) `gui/bui_load.c:730` `uint32_t img_css_w(const tab_image *img)` -- Wraps decoded ARGB32 pixels in a Cairo surface the painter can blit.
- `img_css_h` (function) `gui/bui_load.c:731` `uint32_t img_css_h(const tab_image *img)`
- `surface_from_pixels` (function) `gui/bui_load.c:733` `cairo_surface_t *surface_from_pixels(const tab_image *img)`
- `fetch_follow_navigable` (function) `gui/bui_load.c:792` `sf_status fetch_follow_navigable(const char *url, sf_config *cfg,
                               ...`
- `fetch_post_navigable` (function) `gui/bui_load.c:798` `sf_status fetch_post_navigable(const char *url, sf_config *cfg,
                                 ...`
- `page_host_allowlisted` (function) `gui/bui_load.c:822` `int page_host_allowlisted(const browser_window *w)`
- `ui_set_operator_insecure` (function) `gui/bui_load.c:831` `void ui_set_operator_insecure(int on)`
- `apply_operator_override` (function) `gui/bui_load.c:832` `void apply_operator_override(sf_config *cfg)`
- `aa_note` (function) `gui/bui_load.c:842` `static void aa_note(browser_window *w, const char *abs, const char *host)` -- A fetch thread asks: should `host` (pulled by the page at `abs`) be auto-allowed?
- `net_ctx_lock` (function) `gui/bui_load.c:874` `void net_ctx_lock(browser_window *w)` -- Everything a subresource fetch decides from the window, taken BEFORE the network: the resolved URL, its policy and...
- `net_ctx_unlock` (function) `gui/bui_load.c:875` `void net_ctx_unlock(browser_window *w)`
- `gui_sub_own` (function) `gui/bui_load.c:878` `static int gui_sub_own(gui_sub_prep *p)` -- Everything a subresource fetch decides from the window, taken BEFORE the network: the resolved URL, its policy and...
- `gui_sub_from` (function) `gui/bui_load.c:893` `static void gui_sub_from(gui_sub_prep *p, const char *top, int trusted, int top_rpolicy)` -- Who asks: the document the caller published (an iframe's, spec/req_meta.md) or the page itself. * One that does not...
- `ext_page_prepare` (function) `gui/bui_load.c:908` `static int ext_page_prepare(browser_window *w, const char *top, const char *url, gui_sub_prep *p)` -- An extension's own page asks (spec/ext_pages.md): gui_sub_perform serves its package, never * the network.
- `gui_sub_prepare` (function) `gui/bui_load.c:917` `static int gui_sub_prepare(browser_window *w, const char *top, int trusted, int top_allowed,
    ...`
- `gui_sub_perform` (function) `gui/bui_load.c:961` `static int gui_sub_perform(gui_sub_prep *p, const char *method, const void *body, size_t body_len...` -- RSA-2048 leaf) at the relaxed strength: without it the page loads unstyled while * the user's explicit sovereignty...
- `gui_subresource_fetch` (function) `gui/bui_load.c:1026` `int gui_subresource_fetch(void *vctx, const char *method, const char *url,
                      ...`
- `gui_net_ctx_free` (function) `gui/bui_load.c:1040` `void gui_net_ctx_free(void *p)`
- `gui_net_ctx_new` (function) `gui/bui_load.c:1047` `gui_net_ctx *gui_net_ctx_new(browser_window *w)`
- `gui_net_ctx_retire` (function) `gui/bui_load.c:1061` `void gui_net_ctx_retire(gui_net_ctx *c)` -- gui_net_ctx *gui_net_ctx_new(browser_window *w) { if (w == NULL || w->cur_top == NULL) return NULL; gui_net_ctx *c =...
- `gui_async_fetch` (function) `gui/bui_load.c:1068` `int gui_async_fetch(void *vctx, const char *method, const char *url,
                           c...`
- `gui_image_fetch` (function) `gui/bui_load.c:1122` `int gui_image_fetch(void *vctx, const char *method, const char *url,
                           c...`
- `gui_image_fetch_bg` (function) `gui/bui_load.c:1137` `int gui_image_fetch_bg(void *vctx, const char *method, const char *url,
                         ...` -- The same fetch for the page's image_loader threads: a gui_net_ctx names the page.
- `proceed` (function) `gui/bui_load.c:1160` `* may proceed (cfg and pr->allowlisted are then set);`
- `prepare_fetch` (function) `gui/bui_load.c:1163` `int prepare_fetch(browser_window *w, const char *url, sf_config *cfg,
                         fe...` -- Builds cfg for url and applies the pre-fetch gates.
- `hb_is_allowlisted` (function) `gui/bui_load.c:1217` `have_host && hb_is_allowlisted(w->js_hosts, host), w->impersonate_optin);`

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
Depends on: `gui/bui_shared.h`
- `box_edges_x` (function) `gui/bui_minsize.c:5` `static double box_edges_x(const pv_box_def *d)`
- `sized_box_below` (function) `gui/bui_minsize.c:12` `static int sized_box_below(const rd_doc *doc, const rd_block *bk, int root)` -- The outermost box strictly between run `bk` and the item's root box that declares a px width, * or -1: whatever it...
- `run_compressible` (function) `gui/bui_minsize.c:26` `static int run_compressible(const rd_block *bk)` -- A replaced element sized by a percentage is compressible: it contributes nothing to a * min-content size (Sizing 3...
- `flow_min_content_w` (function) `gui/bui_minsize.c:31` `static double flow_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...` -- A replaced element sized by a percentage is compressible: it contributes nothing to a * min-content size (Sizing 3...
- `cont_min_content_w` (function) `gui/bui_minsize.c:72` `static double cont_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...` -- Min-content width of nested container cid holding runs [b0, b1): a single-line row needs all of its items side by...
- `item_min_content_w` (function) `gui/bui_minsize.c:102` `static double item_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...` -- Min-content width of the CONTENT of an item of container cid, its root box's edges out.
- `flex_item_min_main` (function) `gui/bui_minsize.c:128` `double flex_item_min_main(cairo_t *cr, const browser_window *w,
                                 ...` -- Automatic minimum size of one flex item (CSS Flexbox 4.5), in the same border-box+margin units flex_item_basis...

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
- `load` (function) `gui/bui_nav.c:64` `* without a load (spec/anchor.md);`
- `open_link_background` (function) `gui/bui_nav.c:88` `void open_link_background(browser_window *w, const char *href)` -- Middle-click / Ctrl+click on a link (Firefox): the target opens in a new tab next to this one that loads in the...
- `set_page_url` (function) `gui/bui_nav.c:111` `void set_page_url(browser_window *w, const char *url)` -- Makes url the page's base (link/image resolution) without touching the cached * source: after pushState the...
- `gui_ws_emit` (function) `gui/bui_nav.c:118` `void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len)`
- `gui_frame_top_msg` (function) `gui/bui_nav.c:149` `static void gui_frame_top_msg(void *ctx, const char *data, size_t len)` -- fh_top_msg_fn: a frame posted to the top document.
- `frames_drain` (function) `gui/bui_nav.c:162` `void frames_drain(browser_window *w)` -- Delivers the queued frame messages to the top document, one at a time.
- `frames_apply` (function) `gui/bui_nav.c:176` `static void frames_apply(browser_window *w, const tab_page *page)` -- void frames_drain(browser_window *w) { if (w->frame_draining) return; w->frame_draining = 1; while (w->live.frame_qn...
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
- `gui_frame_uid` (function) `gui/bui_nav.c:423` `static uint32_t gui_frame_uid(void *ctx)` -- char *m = (bl <= FBK_MAX_MSG * 4) ?
- `gui_frame_win` (function) `gui/bui_nav.c:431` `static void gui_frame_win(void *ctx, uint32_t uid, const char *url, const tab_page *page)` -- fh_win_fn: what a frame operation asked of other windows, recorded for win_drain (never run * here: the frame host...
- `gui_port_hook` (function) `gui/bui_nav.c:458` `static size_t gui_port_hook(void *ctx, uint32_t from, uint32_t to, const char *ports, size_t len,...` -- Moves the MessagePort ends a message transfers ("gid:side,...") from window `from` to `to` and * writes the ones the...
- `split3` (function) `gui/bui_nav.c:477` `static int split3(const char *d, size_t n, size_t *hl, const char **pp, size_t *pl,
             ...` -- mp_ref r[MP_MAX_PER_MSG]; int k = mp_parse(ports, len, r, MP_MAX_PER_MSG); size_t n = 0; for (int i = 0; i < k; ++i)...
- `win_enqueue_msg` (function) `gui/bui_nav.c:492` `static void win_enqueue_msg(browser_window *w, uint32_t dest, int kind, const char *a, const char...` -- const char **rest, size_t *rl) { const char *a = memchr(d, '\n', n); if (a == NULL) return -1; hl = (size_t)(a - d)...
- `win_apply_ops_as` (function) `gui/bui_nav.c:508` `static void win_apply_ops_as(browser_window *w, uint32_t self, const char *self_url, int closable...`
- `has_live_popup` (function) `gui/bui_nav.c:626` `static int has_live_popup(const browser_window *w, uint32_t uid)` -- memset(&page, 0, sizeof page); if (tab_tick(w->live.tab_worker, w->live.js_tick_elapsed, &page) == TAB_OK)...
- `win_background_ticks` (function) `gui/bui_nav.c:635` `int win_background_ticks(browser_window *w, uint64_t now)` -- A parked tab waiting on its popup keeps its timers (an OAuth opener closes the popup from a setTimeout, polls...
- `more` (function) `gui/bui_nav.c:653` `* more (a reply, a close);`
- `win_drain` (function) `gui/bui_nav.c:654` `void win_drain(browser_window *w)` -- Runs the queued cross-window actions from the event loop, oldest first.
- `focus_follow_page` (function) `gui/bui_nav.c:689` `void focus_follow_page(browser_window *w, dom_node_id node)` -- The page's focus moved (a script's focus(), a label): the control painted for it takes the keyboard, natively.
- `apply_click_result` (function) `gui/bui_nav.c:705` `int apply_click_result(browser_window *w, tab_page *page)`
- `control_of_node` (function) `gui/bui_nav.c:784` `static const rd_block *control_of_node(const browser_window *w, int node, int type)` -- location.hash= / href='#x' (spec/anchor.md 3b): a same-document fragment navigation, after the view the handler...
- `form_has_password` (function) `gui/bui_nav.c:792` `static int form_has_password(const browser_window *w, int node)`
- `input_pump` (function) `gui/bui_nav.c:802` `void input_pump(browser_window *w)` -- } return NULL; } static int form_has_password(const browser_window *w, int node) { const rd_block *b =...
- `input_post` (function) `gui/bui_nav.c:812` `void input_post(browser_window *w, iq_item *it)` -- return 0; } /* Starts the next queued event on the page's worker, unless it is busy. void input_pump(browser_window...
- `input_default` (function) `gui/bui_nav.c:820` `static int input_default(browser_window *w, const iq_item *it, int prevented, int navigated)` -- What the window does after the page saw the event (activation behavior). navigated: a handler * already left this...
- `key_wait_step` (function) `gui/bui_nav.c:857` `int key_wait_step(browser_window *w, uint64_t now)` -- Keys a busy page did not answer in time act on the window anyway (spec/input_queue.md).
- `on_tab_async` (function) `gui/bui_nav.c:873` `void on_tab_async(browser_window *w)` -- Completion of the tab's background job (a tick, geometry or an input event).
- `settle_page` (function) `gui/bui_nav.c:913` `void settle_page(browser_window *w)` -- size_t lines_after = fb_buffer_count(&tp.console); int handled = apply_click_result(w, &tp); if (same_doc &&...
- `vcl_layout` (function) `gui/bui_nav.c:931` `&& vcl_layout(w->video_rect.x, w->video_rect.y, w->video_rect.w, w->video_rect.h, &g);`
- `input_at_point` (function) `gui/bui_nav.c:1009` `const rd_block *input_at_point(browser_window *w, double px, double py)`
- `GET` (function) `gui/bui_nav.c:1038` `* the network under weaker rules than a GET (Zero Trust). */
void do_submit_post(browser_window *...`

## gui/bui_oof.c
Depends on: `gui/bui_shared.h`
- `box_path_of` (function) `gui/bui_oof.c:24` `static int box_path_of(const rd_doc *doc, int block_id, int *out)` -- Box path root..block_id via the box-def parent_id chain (root first), written into * out (bounded by RC_BOX_STACK_MAX).
- `oof_static_xy` (function) `gui/bui_oof.c:44` `void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w,
                     ...` -- Static position of an out-of-flow run met in the flow (CSS 2.1 10.3.7, 10.6.4): where a `position:static` box would...
- `rc_box_is_open` (function) `gui/bui_oof.c:71` `static int rc_box_is_open(const rc_state *s, int bid)` -- (the padded heading the text before it belongs to) is a sibling, not its * container. for (int k = s->box_depth - 1...
- `flex_container_of` (function) `gui/bui_oof.c:77` `const pv_cont_def *flex_container_of(const rd_doc *doc, int box)`
- `oof_static_note` (function) `gui/bui_oof.c:85` `void oof_static_note(rc_layout *L, size_t bid, double x, double y)`
- `oof_static_shift` (function) `gui/bui_oof.c:93` `void oof_static_shift(rc_layout *L, size_t from, double dx, double dy)`
- `opens_inline_block` (function) `gui/bui_oof.c:101` `static int opens_inline_block(const rc_state *s, const rd_doc *doc, int bid)` -- L->oof_sx[bid] = x; L->oof_sy[bid] = y; L->oof_static_set[bid] = 1; if (L->noof_log < BT_MAX_POSITIONED)...
- `band_parent_box` (function) `gui/bui_oof.c:113` `static int band_parent_box(const rd_doc *doc, const rd_block *bk)` -- The box a run's OUTERMOST float founder sits in (its parent box), or -2 when the * founder carries no box of its own...
- `band_common_box_ex` (function) `gui/bui_oof.c:120` `static int band_common_box_ex(const rd_doc *doc, size_t start, size_t end, int skip_boxless)`
- `band_common_box` (function) `gui/bui_oof.c:145` `int band_common_box(const rd_doc *doc, size_t start, size_t end)`
- `context` (function) `gui/bui_oof.c:204` `* side by side inside the current box context (spec/float.md). Blocks are grouped by * float_id into items (document...`
- `row` (function) `gui/bui_oof.c:208` `* NEW band row (spec/float.md §7b), so consecutive full-width floats stack. Each * item's blocks flow into its...`
- `block_in_table_caption` (function) `gui/bui_oof.c:215` `static int block_in_table_caption(const rd_doc *doc, const rd_block *b)` -- True when a block sits inside a `display: table-caption` box.
- `defer_key_block` (function) `gui/bui_oof.c:230` `static int defer_key_block(const rd_block *bk)` -- The defer key of one block: its outermost founder id, else its own id (a single-level float is its own column).
- `defer_split` (function) `gui/bui_oof.c:262` `static int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end,
                ...`
- `beside` (function) `gui/bui_oof.c:372` `* margin: nothing to pull up beside (CSS 2.1 9.5.1 rule 5 -- a float's top is never * above an earlier block). They...`
- `defer_append` (function) `gui/bui_oof.c:418` `static int defer_append(rc_defer *d, int key, int side,
                        int ml, int mlpct...`
- `float_founder_edges` (function) `gui/bui_oof.c:483` `static double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w)` -- The border+padding a floated founder's box adds around its content: the shrink-to-fit width is the founder's BORDER...
- `defer_col_shrink_w` (function) `gui/bui_oof.c:498` `static double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
      ...` -- Shrink-to-fit width of an outer float whose content is ONLY floats (a `ul{float:right}` holding `li{float:left}`...
- `run_width_in_float` (function) `gui/bui_oof.c:544` `static int run_width_in_float(const rd_doc *doc, const rd_block *b)` -- Whether the declared width a float's run carries was declared inside the float: the run inherits the nearest one...
- `defer_flush` (function) `gui/bui_oof.c:581` `static void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L,
                     ...` -- Places every deferred column: each lays its inner bands (reused, not forked) at the column's border width, stacked...
- `width` (function) `gui/bui_oof.c:611` `* box width (an inline-block icon `width:12px` inside the float) is * not the float's. */ double t =...`
- `x` (function) `gui/bui_oof.c:663` `* reported x is already the BORDER x (the §7c.2 rule);`
- `layout_float_band` (function) `gui/bui_oof.c:878` `void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L,
                      ...`
- `whole` (function) `gui/bui_oof.c:1078` `* that no longer fits beside them moves down whole (CSS 2.1 9.5.1). */ double room = ctx_w - fmax(0.0...`
- `flow` (function) `gui/bui_oof.c:1264` `* collapse their vertical margins as in the main flow (CSS 2.1 8.3.1);`
- `it` (function) `gui/bui_oof.c:1282` `* already sized it (see col_founder_set), so it is not a cap again. */ int fills_column = (si.col_founder_set &&...`
- `yet` (function) `gui/bui_oof.c:1370` `* does not carry yet (WPT flex-abspos-staticpos-*). */
static int runs_share_float(const rd_doc *...`
- `layout_doc` (function) `gui/bui_oof.c:1385` `void layout_doc(cairo_t *cr, const browser_window *w, double content_w,
                       rc...`
- `chain` (function) `gui/bui_oof.c:1441` `* chain (the box that left the normal flow at this pen position);`
- `first` (function) `gui/bui_oof.c:1535` `* flush first (no-op when nothing is deferred). */ /* The open line beside the float is committed where it is BEFORE...`
- `anchor` (function) `gui/bui_oof.c:1568` `* anchor (spec/float.md §7d.3) exactly like a text block. An * empty/hidden one leaves cur_top untouched, so this is...`
- `key` (function) `gui/bui_oof.c:1637` `* founders splits by key (stories, rail, footer nav each take * their column);`
- `inline` (function) `gui/bui_oof.c:1639` `* lays out whole inline (fail-open: today's path). */ if (getenv("FREEDOM_DEFER_DEBUG") != NULL) fprintf(stderr...`
- `have` (function) `gui/bui_oof.c:1674` `* as they always have (spec/float.md §6b.3). The line still open beside * the previous float is committed first, at...`
- `standalone` (function) `gui/bui_oof.c:1695` `* must not be treated as standalone (which would flush that line and give * the element a row of its own -- R7). */...`
- `line` (function) `gui/bui_oof.c:1742` `* line (a dash at the top, a stray box after the last word). */ atom_first = (abd != NULL && ((abd->display ==...`

## gui/bui_paint.c
Depends on: `gui/bui_shared.h`
- `row_align_offset` (function) `gui/bui_paint.c:17` `double row_align_offset(const rc_layout *L, const rc_row *r, double content_w)` -- Horizontal shift a row's text gets from author text-align (center/right): the slack between the available width and...
- `align_inline_boxes` (function) `gui/bui_paint.c:23` `void align_inline_boxes(rc_layout *L, double content_w)`
- `upstream` (function) `gui/bui_paint.c:60` `* upstream (see spec/css.md). */
void box_path4(cairo_t *cr, double x, double y, double w, double...`
- `box_path` (function) `gui/bui_paint.c:88` `void box_path(cairo_t *cr, double x, double y, double w, double h, double r)` -- One radius for all four corners: the shape every non-border-radius caller * (shadow blur, backdrop clip) still wants.
- `box_shadow_layers` (function) `gui/bui_paint.c:101` `static int box_shadow_layers(const rc_box *bx, int layers[PV_BSHADOW_LAYERS][6])` -- The box-shadow layers of a box as {dx, dy, blur, spread, color, inset} rows, first on * top; returns how many (0 =...
- `cr_mask_cache` (function) `gui/bui_paint.c:125` `static mkc_cache *cr_mask_cache(cairo_t *cr)`
- `shadow_mask_surface` (function) `gui/bui_paint.c:163` `static cairo_surface_t *shadow_mask_surface(mkc_cache *mc, const mkc_key *k)` -- The blurred mask for k as an A8 surface the caller masks with and destroys: from the window's cache when it holds k...
- `paint_box_shadow_layer` (function) `gui/bui_paint.c:203` `static void paint_box_shadow_layer(cairo_t *cr, double x, double y, double w, double h,
         ...`
- `rect` (function) `gui/bui_paint.c:267` `* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops...`
- `text` (function) `gui/bui_paint.c:271` `* fill and gradient text (2026-07-19). */
cairo_pattern_t *bui_linear_grad(double x, double y, do...`
- `grad_stop` (function) `gui/bui_paint.c:298` `static ui_rgb grad_stop(const int *cols, int nst, int k, double *alpha)` -- Stop k of a gradient (spec/css.md, stop alpha): its colour and opacity.
- `bui_grad_color_at` (function) `gui/bui_paint.c:313` `static ui_rgb bui_grad_color_at(const int *cols, const int *pos1000, int nst,
                   ...` -- Interpolated gradient color at fraction t (0..1) of the stop run.
- `spaced` (function) `gui/bui_paint.c:344` `* or evenly spaced (bui_grad_color_at). */
static void bui_paint_conic(cairo_t *cr, double x, dou...`
- `paint_bg_layer` (function) `gui/bui_paint.c:377` `static void paint_bg_layer(cairo_t *cr, const rc_box *bx, const ui_bg_image *img,
               ...` -- Paints one background-image layer into the box rect (x,y,w,h) with `radius_c` corners.
- `paint_gradient_fill` (function) `gui/bui_paint.c:423` `static void paint_gradient_fill(cairo_t *cr, const rc_box *bx, double x, double y,
              ...` -- Fills (x,y,w,h) with the box's gradient (conic, radial or linear), clipped to the rounded * path.
- `paint_gradient_tiled` (function) `gui/bui_paint.c:470` `static void paint_gradient_tiled(cairo_t *cr, const rc_box *bx, double x, double y,
             ...` -- A gradient with an explicit px background-size repeats as a tile (`radial-gradient(circle, #8a8a934d .8px, #0000...
- `paint_box_decoration` (function) `gui/bui_paint.c:497` `void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,
                  ...`
- `layer` (function) `gui/bui_paint.c:567` `* first layer (CSS multi-background: the first declared URL is the topmost) * and OVER bg_rgb/gradient, UNDER the...`
- `cairo_set_dash` (function) `gui/bui_paint.c:603` `cairo_set_dash(cr, (double[])`
- `cairo_set_dash` (function) `gui/bui_paint.c:606` `cairo_set_dash(cr, (double[])`
- `paint_deco_line` (function) `gui/bui_paint.c:664` `static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,
                       ...` -- Paints one text-decoration line at a given y.
- `cairo_set_dash` (function) `gui/bui_paint.c:698` `cairo_set_dash(cr, (double[])`
- `cairo_set_dash` (function) `gui/bui_paint.c:700` `cairo_set_dash(cr, (double[])`
- `paint_inline_replaced` (function) `gui/bui_paint.c:710` `static void paint_inline_replaced(cairo_t *cr, browser_window *w,
                               ...` -- if (style == CSS_TDS_DASHED) { double on = 4.0 * thick, off = 2.0 * thick; cairo_set_dash(cr, (double[]){ on, off }...
- `exactly` (function) `gui/bui_paint.c:721` `* the resolved size exactly (like the SVG path above): routing through * paint_image_row would re-resolve a % width...`
- `fip_lower` (function) `gui/bui_paint.c:751` `static size_t fip_lower(const browser_window *w, uintptr_t addr)` -- Row painting modes: the block-level BAND (a banner or the row's background) and the row's CONTENT.
- `fip_paint_frag` (function) `gui/bui_paint.c:762` `static void fip_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,
              ...` -- Highlights the parts of fragment f that are matches, behind its glyphs.
- `fip_clear_hits` (function) `gui/bui_paint.c:783` `void fip_clear_hits(browser_window *w)`
- `fip_hit_cmp` (function) `gui/bui_paint.c:794` `static int fip_hit_cmp(const void *a, const void *b)`
- `fip_collect` (function) `gui/bui_paint.c:800` `static void fip_collect(const rc_layout *L, double dy, ft_piece *p, double *ys, size_t cap,
     ...` -- w->fip_hits = NULL; w->fip_y = NULL; w->fip_nhit = 0; w->fip_total = 0; w->fip_cur = -1; w->fip_trunc = 0; } static...
- `fip_sync` (function) `gui/bui_paint.c:822` `void fip_sync(browser_window *w, const rc_layout *L)` -- Recomputes the matches against layout L when the query, the layout or the document * changed.
- `fip_reveal` (function) `gui/bui_paint.c:872` `void fip_reveal(browser_window *w, double content_h)` -- } qsort(w->fip_hits, ns, sizeof *w->fip_hits, fip_hit_cmp); for (size_t i = 0; i < nm; ++i) w->fip_y[i] =...
- `paint_content_row` (function) `gui/bui_paint.c:882` `void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,
                      ...`
- `paint_content_row_ex` (function) `gui/bui_paint.c:888` `void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,
                   ...`
- `bg` (function) `gui/bui_paint.c:943` `* its own DISTINCT bg (an inline span highlight) still paints. */ int own_bid = row_owner_block_id(L, r);`
- `ov_box_clips` (function) `gui/bui_paint.c:1101` `int ov_box_clips(const pv_box_def *d)` -- Returns nonzero if a box clips content on either axis (single predicate with * the layout path's close_top_box...

## gui/bui_popup.c
Depends on: `gui/bui_shared.h`
- `action_ext` (function) `gui/bui_popup.c:31` `static size_t action_ext(const browser_window *w, int k)` -- gui_net_ctx      net;      /* package-only fetcher context: top = the popup's own URL char             url[2048]...
- `ext_action_count` (function) `gui/bui_popup.c:41` `int ext_action_count(const browser_window *w)`
- `ext_action_name` (function) `gui/bui_popup.c:47` `const char *ext_action_name(const browser_window *w, int k)`
- `ext_panel_action` (function) `gui/bui_popup.c:52` `int ext_panel_action(const browser_window *w)`
- `panel_rect` (function) `gui/bui_popup.c:57` `static void panel_rect(const browser_window *w, const struct ext_panel *p,
                      ...` -- while (c < (int)CHL_MAX_ACTIONS && action_ext(w, c) != (size_t)-1) ++c; return c; } const char...
- `painted_width` (function) `gui/bui_popup.c:71` `static int painted_width(cairo_surface_t *s)` -- A popup is as wide as what it paints (Firefox sizes it to its content): the rightmost column * that differs from the...
- `panel_repaint` (function) `gui/bui_popup.c:91` `static void panel_repaint(browser_window *w, struct ext_panel *p)`
- `panel_apply` (function) `gui/bui_popup.c:106` `static void panel_apply(browser_window *w, struct ext_panel *p, tab_page *pg)` -- if (p->surf != NULL) cairo_surface_destroy(p->surf); p->surf = NULL; if (p->view == NULL) return; long h = 0...
- `ext_panel_close` (function) `gui/bui_popup.c:121` `void ext_panel_close(browser_window *w)`
- `ext_panel_open` (function) `gui/bui_popup.c:134` `void ext_panel_open(browser_window *w, int action)`
- `ext_panel_owns` (function) `gui/bui_popup.c:184` `int ext_panel_owns(const browser_window *w, uint32_t uid)`
- `ext_panel_event` (function) `gui/bui_popup.c:188` `void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len)`
- `ext_panel_timeout` (function) `gui/bui_popup.c:197` `int ext_panel_timeout(const browser_window *w, uint64_t now)`
- `ext_panel_step` (function) `gui/bui_popup.c:203` `void ext_panel_step(browser_window *w)`
- `ext_panel_press` (function) `gui/bui_popup.c:216` `int ext_panel_press(browser_window *w, double px, double py)`
- `ext_panel_paint` (function) `gui/bui_popup.c:239` `void ext_panel_paint(cairo_t *cr, browser_window *w)`

## gui/bui_replaced.c
Depends on: `gui/bui_shared.h`
- `replaced_edges` (function) `gui/bui_replaced.c:12` `repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w)`
- `repl_edges_x` (function) `gui/bui_replaced.c:36` `double repl_edges_x(const repl_edges *e)`
- `repl_edges_y` (function) `gui/bui_replaced.c:40` `double repl_edges_y(const repl_edges *e)`
- `repl_ascent` (function) `gui/bui_replaced.c:88` `double repl_ascent(const rd_block *b, double h, double font_px)` -- The part of an inline picture h px tall (margin box) above the baseline: all of it, unless its vertical-align says...
- `repl_fx_begin` (function) `gui/bui_replaced.c:99` `int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e,
       ...` -- Opens the group a replaced element composes in; repl_fx_end closes it.
- `repl_fx_end` (function) `gui/bui_replaced.c:122` `void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx)`
- `paint_svg_at` (function) `gui/bui_replaced.c:131` `static void paint_svg_at(cairo_t *cr, const rd_block *blk, int cur,
                         doub...` -- Draws one SVG block into an arbitrary rect.
- `replaced_current_color` (function) `gui/bui_replaced.c:149` `static int replaced_current_color(const browser_window *w, const rd_block *blk)` -- Resolves currentColor for a replaced element: the run's own author colour when it has one, else the theme's text...
- `paint_svg_box` (function) `gui/bui_replaced.c:158` `void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk,
                         ...` -- Resolves currentColor for a replaced element: the run's own author colour when it has one, else the theme's text...


Next: [API_p4.md](API_p4.md)
