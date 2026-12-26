# API (page 11 of 32)
Previous: [API_p10.md](API_p10.md)

## include/ext_pin.h
Imported by: `fuzz/fuzz_ext_prompt.c`, `gui/bui_addons.c`, `src/ext_pin.c`, `tests/test_ext_pin.c`
- `xpn_version_cmp` (function) `include/ext_pin.h:46` `int xpn_version_cmp(const char *a, const char *b);` -- xpn_rec v[XPN_MAX]; size_t  n; } xpn_list; /* What is different about the package that claims an id already known....
- `xpn_judge` (function) `include/ext_pin.h:50` `unsigned xpn_judge(const xpn_rec *had, const xpn_rec *next, int proven, const char *had_perms, const char *next_perms);` -- The flags of next against had. proven: the id of next is backed by a verified signature, so the * place it came from...
- `xpn_say` (function) `include/ext_pin.h:53` `size_t xpn_say(unsigned flags, const xpn_rec *had, const xpn_rec *next, char out[XPN_SAY_MAX]);` -- The flags of next against had. proven: the id of next is backed by a verified signature, so the * place it came from...
- `xpn_find` (function) `include/ext_pin.h:55` `const xpn_rec *xpn_find(const xpn_list *l, const char *id);`
- `xpn_put` (function) `include/ext_pin.h:56` `int xpn_put(xpn_list *l, const xpn_rec *r);`
- `xpn_drop` (function) `include/ext_pin.h:57` `void xpn_drop(xpn_list *l, const char *id);` -- The flags of next against had. proven: the id of next is backed by a verified signature, so the * place it came from...
- `xpn_write` (function) `include/ext_pin.h:60` `size_t xpn_write(const xpn_list *l, char *out, size_t cap);` -- The flags of next against had. proven: the id of next is backed by a verified signature, so the * place it came from...
- `xpn_read` (function) `include/ext_pin.h:62` `int xpn_read(const char *s, size_t n, xpn_list *l);` -- The flags of next against had. proven: the id of next is backed by a verified signature, so the * place it came from...

## include/ext_prompt.h
Depends on: `include/chrome_layout.h`
Imported by: `fuzz/fuzz_ext_prompt.c`, `gui/bui_addons.c`, `src/ext_prompt.c`, `tests/test_ext_prompt.c`
- `xpr_build` (function) `include/ext_prompt.h:70` `int xpr_build(const xpr_in *in, double win_w, double win_h, double anchor_x, double top, xpr_measure measure, void...` -- Lays the panel out under y = top, at anchor_x when it fits.
- `xpr_hit` (function) `include/ext_prompt.h:73` `int xpr_hit(const xpr_panel *p, double x, double y);`
- `xpr_armed` (function) `include/ext_prompt.h:76` `int xpr_armed(uint64_t shown_ms, uint64_t now_ms);` -- Lays the panel out under y = top, at anchor_x when it fits.
- `xpr_permission_text` (function) `include/ext_prompt.h:80` `size_t xpr_permission_text(const char *p, size_t n, char *out, size_t cap);` -- What permission p lets an extension do, in Firefox's words, into out.

## include/fb_cmdline.h
Imported by: `fuzz/fuzz_fb_cmdline.c`, `gui/bui_window.h`, `src/fb_cmdline.c`, `tests/test_fb_cmdline.c`, `tests/test_js_dom.c`
- `fbc_history_init` (function) `include/fb_cmdline.h:27` `void fbc_history_init(fbc_history *h);`
- `fbc_history_free` (function) `include/fb_cmdline.h:28` `void fbc_history_free(fbc_history *h);`
- `fbc_history_push` (function) `include/fb_cmdline.h:31` `int fbc_history_push(fbc_history *h, const char *text, size_t len);` -- #define FBC_BASE_MAX   256    /* bytes of a completion base path #define FBC_LIST_NAMES 40     /* candidates shown...
- `fbc_history_prev` (function) `include/fb_cmdline.h:35` `const char *fbc_history_prev(fbc_history *h, const char *cur, size_t curlen);` -- Older entry (saves cur as the draft when leaving the live line), or NULL when there is none. * The pointer is valid...
- `fbc_history_next` (function) `include/fb_cmdline.h:38` `const char *fbc_history_next(fbc_history *h);` -- Older entry (saves cur as the draft when leaving the live line), or NULL when there is none. * The pointer is valid...
- `fbc_complete_split` (function) `include/fb_cmdline.h:42` `long fbc_complete_split(const char *text, size_t n, char *base, size_t cap, size_t *prefix_off);` -- Splits the trailing property path of text[0,n): base ("a.b" of "a.b.c", "" = global) into base[cap], * *prefix_off =...
- `fbc_names_expr` (function) `include/fb_cmdline.h:46` `size_t fbc_names_expr(const char *base, char *out, size_t cap);` -- JS expression returning the newline-joined property names reachable from the path `base` * (no getter is run).
- `fbc_complete_pick` (function) `include/fb_cmdline.h:51` `size_t fbc_complete_pick(const char *names, const char *prefix, size_t plen, char *ins, size_t ins_cap, char *list...` -- From the newline-separated `names`, those starting with prefix[0,plen): `ins` gets the longest common extension...
- `fbc_filter_passes` (function) `include/fb_cmdline.h:62` `int fbc_filter_passes(int filter, int level);`
- `fbc_filter_next` (function) `include/fb_cmdline.h:63` `int fbc_filter_next(int filter);` -- extension beyond the prefix, `list` the candidates space-separated; *count how many matched.
- `fbc_filter_label` (function) `include/fb_cmdline.h:64` `const char *fbc_filter_label(int filter);` -- the length of the insertion. size_t fbc_complete_pick(const char *names, const char *prefix, size_t plen, char *ins...

## include/fb_panes.h
Imported by: `fuzz/fuzz_dbg_core.c`, `fuzz/fuzz_fb_cmdline.c`, `gui/bui_window.h`, `src/fb_cmdline.c`, `src/fb_panes.c`, `src/freedom.c`, `tests/test_fb_panes.c`, `tests/test_js_dom.c`
- `fbp_tab_label` (function) `include/fb_panes.h:34` `const char *fbp_tab_label(int tab);` -- FBP_CSS, FBP_SCRIPT, FBP_NET, FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted)...
- `fbp_tab_from_name` (function) `include/fb_panes.h:37` `int fbp_tab_from_name(const char *name);` -- FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted) FBP_THROWS,    /* every exception...
- `fbp_tab_wrap` (function) `include/fb_panes.h:40` `int fbp_tab_wrap(int tab, int dir);` -- FBP_STORAGE,   /* cookies, localStorage and sessionStorage of the page FBP_COUNT } fbp_tab; #define FBP_SELECTOR_MAX...
- `fbp_tab_span` (function) `include/fb_panes.h:43` `void fbp_tab_span(int tab, double cell_w, double pad_cells, double *x, double *w);` -- #define FBP_SELECTOR_MAX 256   /* bytes of the user's argument (selector / index / filter) #define FBP_EXPR_MAX...
- `fbp_tab_at` (function) `include/fb_panes.h:46` `int fbp_tab_at(double x, double cell_w, double pad_cells);` -- /* Label of a tab; an out-of-range id is the console.
- `fbp_is_pane` (function) `include/fb_panes.h:49` `int fbp_is_pane(int tab);` -- /* Tab named `name` (case-insensitive), or -1 when unknown / NULL. int fbp_tab_from_name(const char *name); /* The...
- `fbp_js_quote` (function) `include/fb_panes.h:53` `size_t fbp_js_quote(const char *s, size_t n, char *out, size_t cap);` -- JS string literal for s[0,n) (double-quoted).
- `fbp_expr` (function) `include/fb_panes.h:57` `size_t fbp_expr(int tab, const char *sel, size_t n, char *out, size_t cap);` -- The expression that fills `tab`'s panel for argument sel[0,n); NUL-terminated in out. * Returns its length, or 0 for...
- `fbp_css_edit_expr` (function) `include/fb_panes.h:70` `size_t fbp_css_edit_expr(long line, const char *text, size_t n, int toggle, char *out, size_t cap);` -- The expression that replaces what line `line` stands for with text[0,n) (empty removes it), or turns it * on or off.
- `fbp_src_line` (function) `include/fb_panes.h:74` `int fbp_src_line(const char *pane, long line, size_t *name_at, size_t *name_len);` -- Scripts (spec/debugger.md).
- `fbp_src_code` (function) `include/fb_panes.h:76` `long fbp_src_code(const char *pane, long line);` -- Scripts (spec/debugger.md).
- `fbp_src_pick` (function) `include/fb_panes.h:78` `int fbp_src_pick(const char *pane, long line);` -- Scripts (spec/debugger.md).
- `fbp_pick_expr` (function) `include/fb_panes.h:91` `size_t fbp_pick_expr(fbp_pick what, long n, int x, int y, char *out, size_t cap);` -- /* The script a line of the Script panel's list names, from 1; 0 = none. int fbp_src_pick(const char *pane, long...
- `document` (function) `include/fb_panes.h:94` `* document (px, each within +-FBP_COORD_MAX) and its label without brackets or controls, cut to cap at a *...`

## include/file_grant.h
Imported by: `src/file_grant.c`, `src/tab.c`, `src/tab_parent.c`, `tests/test_file_grant.c`
- `fg_new` (function) `include/file_grant.h:23` `fg_set *fg_new(void);`
- `fg_free` (function) `include/file_grant.h:24` `void fg_free(fg_set *s);`
- `fg_clear` (function) `include/file_grant.h:26` `void fg_clear(fg_set *s);` -- #include <stddef.h> #define FG_SCHEME     "freedom-file:" #define FG_TOKEN_HEX  32u                     /* 128...
- `out` (function) `include/file_grant.h:29` `* at out (NUL-terminated). Returns its length, 0 when it was not granted. */ size_t fg_add(fg_set *s, const char...`
- `fg_read` (function) `include/file_grant.h:34` `int fg_read(fg_set *s, const char *url, char **out, size_t *len);` -- "freedom-file:TOKEN/OFFSET/LENGTH" -> exactly LENGTH bytes in *out (owned).

## include/file_picker.h
Depends on: `include/chrome_layout.h`
Imported by: `fuzz/fuzz_file_picker.c`, `gui/bui_shared.h`, `src/file_grant.c`, `src/file_picker.c`, `tests/test_file_picker.c`
- `fpk_accepts` (function) `include/file_picker.h:41` `int fpk_accepts(const char *accept, const char *name);` -- } fpk_entry; typedef enum fpk_part { FPK_OUTSIDE = 0, FPK_PANEL, FPK_UP, FPK_PATH, FPK_PLACE, FPK_ROW, FPK_ALL...
- `fpk_mime` (function) `include/file_picker.h:44` `const char *fpk_mime(const char *name);` -- FPK_OUTSIDE = 0, FPK_PANEL, FPK_UP, FPK_PATH, FPK_PLACE, FPK_ROW, FPK_ALL, FPK_CANCEL, FPK_OPEN } fpk_part; typedef...
- `fpk_cmp` (function) `include/file_picker.h:47` `int fpk_cmp(const fpk_entry *a, const fpk_entry *b);` -- typedef struct fpk_layout { chl_rect panel, title, up, path, places, list, all, cancel, open; size_t   n_places...
- `fpk_join` (function) `include/file_picker.h:50` `int fpk_join(const char *dir, const char *name, char *out, size_t cap);` -- size_t   rows;             /* rows in view, >= 3 size_t   n_rows; } fpk_layout; /* 1 when name satisfies the accept...
- `fpk_parent` (function) `include/file_picker.h:53` `int fpk_parent(const char *path, char *out, size_t cap);` -- /* 1 when name satisfies the accept attribute (extensions, types, "image/" + "*").
- `fpk_label` (function) `include/file_picker.h:56` `size_t fpk_label(const char *name, char *out, size_t cap);` -- /* The MIME type a name's extension says, "" when unknown.
- `fpk_size_text` (function) `include/file_picker.h:59` `void fpk_size_text(uint64_t bytes, char *out, size_t cap);` -- /* Total order: directories first, then natural and ASCII case-insensitive. int fpk_cmp(const fpk_entry *a, const...
- `fpk_build` (function) `include/file_picker.h:62` `int fpk_build(double win_w, double win_h, double top, size_t n_places, size_t n_rows, fpk_layout *l);` -- /* dir + "/" + name. -1 (out "") when it does not fit or name is not one plain component. int fpk_join(const char...
- `fpk_scroll` (function) `include/file_picker.h:68` `size_t fpk_scroll(const fpk_layout *l, size_t first, long row);` -- /* name as it can be shown: valid UTF-8 without control characters or bidi marks.
- `fpk_type` (function) `include/file_picker.h:71` `long fpk_type(const fpk_entry *e, size_t n, size_t from, const char *prefix, size_t len);` -- /* "812 bytes", "4.2 MB". void fpk_size_text(uint64_t bytes, char *out, size_t cap); /* Lays the panel out centred...

## include/find_text.h
Imported by: `fuzz/fuzz_find_text.c`, `gui/bui_window.h`, `src/find_text.c`, `tests/test_find_text.c`
- `find_text` (function) `include/find_text.h:2` `* find_text (ft_) -- find in page over the rendered text (spec/find_text.md). * * Pure: no I/O, no global state...`
- `ft_fold` (function) `include/find_text.h:35` `uint32_t ft_fold(uint32_t cp);` -- One laid-out text piece. gap_before = 1: white space separates it from the previous * piece (another line or block...
- `written` (function) `include/find_text.h:38` `* number of code points written (<= cap, <= FT_QUERY_MAX);`
- `ft_compile` (function) `include/find_text.h:39` `size_t ft_compile(const char *q, size_t qlen, uint32_t *out, size_t cap);` -- Folds the query, trims it and collapses white space to one ' ' (U+0020).
- `exist` (function) `include/find_text.h:42` `* cap matches exist (truncated may be NULL). */ ft_status ft_search(const ft_piece *pieces, size_t n, const uint32_t...`
- `ft_spans` (function) `include/find_text.h:48` `size_t ft_spans(const ft_piece *pieces, size_t n, const ft_match *m, size_t nm, ft_span *out, size_t cap);` -- Splits matches into per-piece spans (one per piece a match touches, empty spans * dropped), in order.
- `ft_step` (function) `include/find_text.h:53` `long ft_step(long cur, size_t n, int dir);` -- Next (dir > 0) or previous (dir < 0) match index with wrap-around; -1 when n == 0. * A cur outside [0, n) starts at...

## include/flat_tree.h
Imported by: `src/css_chain.c`, `src/dom.c`, `src/flat_tree.c`, `src/page_view.c`, `src/pv_live.c`, `src/pv_style.c`
- `ft_set_sheet_off` (function) `include/flat_tree.h:23` `static inline void ft_set_sheet_off(lxb_dom_node_t *n, int off)` -- lxb_dom_node_t.user of an ELEMENT or text: bit 0 = the node is a direct child of its parent's shadow root; bit 1 = a...
- `ft_sheet_off` (function) `include/flat_tree.h:27` `static inline int ft_sheet_off(const lxb_dom_node_t *n)`
- `ft_mark_top` (function) `include/flat_tree.h:29` `static inline void ft_mark_top(lxb_dom_node_t *n, int on)`
- `ft_is_top` (function) `include/flat_tree.h:34` `static inline int ft_is_top(const lxb_dom_node_t *n)`
- `ft_logical_parent` (function) `include/flat_tree.h:37` `static inline lxb_dom_node_t *ft_logical_parent(const lxb_dom_node_t *n)` -- static inline void ft_set_sheet_off(lxb_dom_node_t *n, int off) { n->user = (void *)(((uintptr_t)n->user &...
- `ft_project` (function) `include/flat_tree.h:48` `ft_moves *ft_project(lxb_dom_node_t *root);` -- Projects every host under root.
- `ft_restore` (function) `include/flat_tree.h:51` `void ft_restore(ft_moves *m);` -- Projects every host under root.

## include/flex_layout.h
Imported by: `fuzz/fuzz_css.c`, `fuzz/fuzz_grid_minmax.c`, `fuzz/fuzz_grid_names.c`, `include/box_tree.h`, `include/css.h`, `include/grid_tracks.h`, `src/css_internal.h`, `src/dom_debug.c`, `src/flex_layout.c`, `src/page_view_internal.h`, `src/tab_internal.h`, `tests/test_css.c`, `tests/test_dom_debug.c`, `tests/test_flex_layout.c`, `tests/test_page_view.c`, `tests/test_render_doc.c`
- `fx_abspos_static` (function) `include/flex_layout.h:37` `void fx_abspos_static(int justify, int align, int direction, double cw, double ch, double w, double h, double *dx...` -- Flexbox 4.1: the static position of an absolutely positioned child of a flex container, as the offset (*dx, *dy) of...
- `fx_hypothetical` (function) `include/flex_layout.h:62` `double fx_hypothetical(double basis, double min, double max);` -- Hypothetical main size (CSS Flexbox 9.2.3): basis held to its maximum, then to its minimum.
- `size` (function) `include/flex_layout.h:77` `* content size (px);`
- `out` (function) `include/flex_layout.h:79` `* fx_result to out (caller-owned). n == 0 is a no-op (out may be NULL). */ fx_status fx_flex_line(const fx_item...`
- `fx_grid_cell` (function) `include/flex_layout.h:91` `void fx_grid_cell(size_t index, size_t ncols, size_t *row, size_t *col);` -- Row and column of the index-th item placed row-major into ncols columns. * ncols == 0 yields row = col = 0...
- `shrunk` (function) `include/flex_layout.h:110` `* shrunk (the grid overflows). minv NULL = all zero. Same errors otherwise. */ fx_status...`
- `number` (function) `include/flex_layout.h:135` `* line number (negative counts from the end). */ #define FX_GL_AUTO 0 #define FX_GL_SPAN_BASE (1 << 20) #define...`
- `fx_grid_line_parse` (function) `include/flex_layout.h:150` `int fx_grid_line_parse(const char *v, int *start, int *end);` -- The shorthand `<side> [ / <side> ]` (no slash => end is auto, or the same name).
- `fx_grid_line_resolve` (function) `include/flex_layout.h:155` `void fx_grid_line_resolve(int start, int end, int ntracks, int *pos0, int *span);` -- Resolves a start/end pair against ntracks explicit tracks: *pos0 = 0-based start track or -1 (auto-place), *span >= 1.
- `fx_autofill_count` (function) `include/flex_layout.h:162` `size_t fx_autofill_count(double avail, double gap, double minw);` -- repeat(auto-fill, minmax(min, max)): how many min-wide tracks fit in avail (CSS Grid 1 7.2.3.2; one gap between tracks).
- `fx_grid_column_count` (function) `include/flex_layout.h:172` `int fx_grid_column_count(int flow, int cols, int rows, size_t items);` -- Column count of a grid container (CSS Grid 1 8.5).
- `fx_grid_area_hash` (function) `include/flex_layout.h:196` `unsigned fx_grid_area_hash(const char *name);` -- FNV-1a of a trimmed, case-sensitive CSS identifier; never returns 0 for a non-empty name (0 is reserved for "unnamed").
- `empty` (function) `include/flex_layout.h:221` `* table empty (no names: the side falls to auto), never half a table. */ void fx_line_names_parse(const char...`
- `fx_grid_area_side` (function) `include/flex_layout.h:226` `void fx_grid_area_side(const fx_line_names *names, unsigned area, int *start, int *end);` -- `grid-area: <name>` where only line names define the area ([name-start] ... [name-end]): * both sides, written only...
- `fx_grid_names_resolve` (function) `include/flex_layout.h:231` `void fx_grid_names_resolve(const fx_line_names *names, const fx_area_map *areas, int col, int ntracks, int *start...` -- Turns the named sides of one axis into line numbers. col != 0: the column axis of `areas` (NULL = none), whose names...
- `offset` (function) `include/flex_layout.h:239` `* offset (from the content start, clamped to >= 0) to out_x[n]. The band does NOT wrap * (v1): an item that would...`
- `required` (function) `include/flex_layout.h:252` `* out_row is required (NULL with n > 0 yields FX_ERR_NULL_ARG);`
- `widths` (function) `include/flex_layout.h:262` `* the OUTER widths (width + ml + mr, clamped >= 0, so a negative margin narrows * the slot and a positive one widens...`
- `stored` (function) `include/flex_layout.h:276` `* stored (a % width travels as per-mille: half a per-mille of its basis). An item * still fits a row when the...`
- `FX_ERR_NULL_ARG` (function) `include/flex_layout.h:306` `* Returns FX_ERR_NULL_ARG (a required pointer NULL with n > 0), FX_ERR_RANGE * (negative h/avail, or n > FX_MAX_ITEMS);`
- `space` (function) `include/flex_layout.h:312` `* line order: positive free space (avail - sizes - gaps) is split equally among every * auto margin...`
- `fx_auto_min_size` (function) `include/flex_layout.h:343` `double fx_auto_min_size(double min_content, double basis, double author_min, int scroll_container);` -- units as fx_item.basis.
- `fx_justify_name` (function) `include/flex_layout.h:399` `const char *fx_justify_name(fx_justify j);` -- Stable, short English name of a justify mode for structured/agent output.
- `height` (function) `include/flex_layout.h:405` `* used height (h_out);`
- `it` (function) `include/flex_layout.h:422` `* children that claim it (spec/flex_layout.md, tanda 44): proportionally to * grow[i] (x100) when any grows, else...`
- `win` (function) `include/flex_layout.h:430` `* margins win (both = centre, left only = end);`
- `fx_cross_offset` (function) `include/flex_layout.h:432` `double fx_cross_offset(double avail, double w, int align, int mauto_l, int mauto_r);` -- Cross-axis (horizontal) offset of a column item of width w in avail px. auto margins win (both = centre, left only =...

## include/frame_broker.h
Imported by: `fuzz/fuzz_frame_broker.c`, `fuzz/fuzz_popup_link.c`, `gui/bui_window.h`, `src/frame_broker.c`, `src/frame_host.c`, `tests/test_frame_broker.c`, `tests/test_frame_host.c`, `tests/test_popup_link.c`
- `fbk_origin_of` (function) `include/frame_broker.h:45` `int fbk_origin_of(const char *url, char *out, size_t cap);` -- Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0 on success, -1...
- `fbk_init` (function) `include/frame_broker.h:48` `int fbk_init(fbk_table *t, const char *top_url);` -- Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0 on success, -1...
- `fbk_add` (function) `include/frame_broker.h:52` `int fbk_add(fbk_table *t, int parent, const char *url, int *out_id);` -- Adds a child of `parent` for url.
- `fbk_set_url` (function) `include/frame_broker.h:55` `int fbk_set_url(fbk_table *t, int id, const char *url);` -- Adds a child of `parent` for url.
- `fbk_remove` (function) `include/frame_broker.h:58` `void fbk_remove(fbk_table *t, int id);` -- Adds a child of `parent` for url.
- `it` (function) `include/frame_broker.h:61` `* addresses any other live frame of the tree by it (parent.frames[name]). */ int fbk_serial(const fbk_table *t, int id);`
- `fbk_origin` (function) `include/frame_broker.h:65` `const char *fbk_origin(const fbk_table *t, int id);` -- Serial of a live frame (> 0), 0 for the top document, a dead frame or a bad id.
- `to` (function) `include/frame_broker.h:69` `* to (default port, path and query do not matter). An opaque receiver ("null") matches only "*". NULL => 0. Shared *...`

## include/frame_clock.h
Imported by: `gui/bui_window.h`, `src/frame_clock.c`, `tests/test_frame_clock.c`
- `fc_init` (function) `include/frame_clock.h:20` `void fc_init(fc_clock *c);`
- `fc_set_active` (function) `include/frame_clock.h:21` `void fc_set_active(fc_clock *c, int active);`
- `fc_needs_tick` (function) `include/frame_clock.h:22` `int fc_needs_tick(const fc_clock *c);`
- `fc_interval_ms` (function) `include/frame_clock.h:23` `int fc_interval_ms(const fc_clock *c);`

## include/frame_host.h
Depends on: `include/js_geom.h`, `include/page_view.h`, `include/tab.h`
Imported by: `gui/bui_window.h`, `src/frame_host.c`, `src/freedom.c`, `tests/test_frame_host.c`
- `fh_new` (function) `include/frame_host.h:31` `fh_host *fh_new(const char *top_url, tab_fetch_fn fetch, void *fetch_ctx, fh_top_msg_fn top_msg, void *top_ctx);` -- top_url: the trusted top document; fetch/fetch_ctx: the page's policy-gated subresource fetcher (used for the frame...
- `fh_set_async` (function) `include/frame_host.h:37` `void fh_set_async(fh_host *h, int on);` -- on != 0: each FRAME_OPEN loads its frame on a background thread and fh_tick integrates it (spec/frame_broker.md...
- `fh_set_cookie_jar` (function) `include/frame_host.h:40` `void fh_set_cookie_jar(fh_host *h, tab_cookie_fn fn);` -- on != 0: each FRAME_OPEN loads its frame on a background thread and fh_tick integrates it (spec/frame_broker.md...
- `fh_set_text` (function) `include/frame_host.h:45` `void fh_set_text(fh_host *h, tab_text_fn fn);` -- Each frame worker's video-frame decoder (tab_set_media_decoder); NULL = none.
- `fh_set_layout` (function) `include/frame_host.h:51` `void fh_set_layout(fh_host *h, fh_layout_fn fn, void *ctx);`
- `fh_set_media_decoder` (function) `include/frame_host.h:52` `void fh_set_media_decoder(fh_host *h, tab_media_fn fn, tab_pcm_fn pcm);`
- `fh_set_extensions` (function) `include/frame_host.h:57` `void fh_set_extensions(fh_host *h, const struct wxs_store *s);`
- `fh_name_url` (function) `include/frame_host.h:63` `const char *fh_name_url(const char *name);` -- How the painter names a frame: "3.1:https://…", the tokens its <iframe>s carry (data-fzf) from the tab's page down...
- `fh_set_media_engine` (function) `include/frame_host.h:70` `void fh_set_media_engine(fh_host *h, fh_engine_open open, fh_engine_close close);`
- `fh_frame_engine` (function) `include/frame_host.h:74` `void *fh_frame_engine(const fh_host *h, const char *url);` -- The engine of the frame loaded from url, NULL = none; and the i-th live frame's, i in * [0, FBK_MAX_FRAMES).
- `fh_engine_at` (function) `include/frame_host.h:75` `void *fh_engine_at(const fh_host *h, int i);`
- `fh_free` (function) `include/frame_host.h:79` `void fh_free(fh_host *h);` -- Closes every frame worker and frees the host; a frame still loading is abandoned (its thread * closes its own worker...
- `fh_apply_top` (function) `include/frame_host.h:83` `void fh_apply_top(fh_host *h, const tab_page *page);` -- Processes the frame ops (kinds FRAME_OPEN/CLOSE/POST) among page->ws of the TOP document; other * kinds are ignored.
- `fh_tick` (function) `include/frame_host.h:87` `int fh_tick(fh_host *h, int elapsed_ms);` -- Advances every frame's virtual clock by elapsed_ms and processes what they posted.
- `fh_set_geometry` (function) `include/frame_host.h:92` `int fh_set_geometry(fh_host *h, const char *url, const jg_table *g);` -- The painter's layout of the frame at url, as geometry for that frame's JS (spec/frame_broker.md section 9): copied...
- `fh_count` (function) `include/frame_host.h:95` `int fh_count(const fh_host *h);` -- The painter's layout of the frame at url, as geometry for that frame's JS (spec/frame_broker.md section 9): copied...
- `fh_window_uids` (function) `include/frame_host.h:99` `size_t fh_window_uids(const fh_host *h, uint32_t *out, size_t cap);` -- The window uids of the live frames (the top excluded, frames without one skipped), up to cap; * returns how many...
- `it` (function) `include/frame_host.h:102` `* confined worker last built it (NULL when no live frame has that URL);`
- `fh_frame_view` (function) `include/frame_host.h:105` `const pv_view *fh_frame_view(const fh_host *h, const char *url, tab **t_out);` -- Painting (spec/frame_broker.md section 5).
- `fh_frame_video` (function) `include/frame_host.h:108` `const char *fh_frame_video(const fh_host *h, const char *url);` -- Painting (spec/frame_broker.md section 5).
- `fh_set_window_hooks` (function) `include/frame_host.h:119` `void fh_set_window_hooks(fh_host *h, fh_uid_fn uid, fh_win_fn sink, void *ctx);`
- `fh_frame_uid` (function) `include/frame_host.h:122` `uint32_t fh_frame_uid(const fh_host *h, const char *url);` -- Called after every operation of frame `uid` with its result page (WIN_* ops, window.open targets, refused opens)...
- `fh_window_url` (function) `include/frame_host.h:125` `const char *fh_window_url(const fh_host *h, uint32_t uid);` -- Called after every operation of frame `uid` with its result page (WIN_* ops, window.open targets, refused opens)...
- `fh_window_tab` (function) `include/frame_host.h:128` `tab *fh_window_tab(const fh_host *h, uint32_t uid);` -- Called after every operation of frame `uid` with its result page (WIN_* ops, window.open targets, refused opens)...
- `fh_window_click` (function) `include/frame_host.h:131` `int fh_window_click(fh_host *h, uint32_t uid, dom_node_id node);` -- typedef void (*fh_win_fn)(void *ctx, uint32_t uid, const char *url, const tab_page *page); void...
- `fh_window_click_at` (function) `include/frame_host.h:133` `int fh_window_click_at(fh_host *h, uint32_t uid, dom_node_id node, int client_x, int client_y);` -- void fh_set_window_hooks(fh_host *h, fh_uid_fn uid, fh_win_fn sink, void *ctx); /* The uid of the live frame loaded...
- `fh_window_mouse` (function) `include/frame_host.h:138` `int fh_window_mouse(fh_host *h, uint32_t uid, dom_node_id node, const char *types, int client_x, int client_y, int...` -- Pointer events on node inside frame uid at frame-local (client_x, client_y): `types` is the comma-separated sequence...
- `fh_window_key` (function) `include/frame_host.h:144` `int fh_window_key(fh_host *h, uint32_t uid, const char *key, int key_code, const char *text);` -- One key typed while frame uid holds the keyboard: to its document.activeElement (keydown, keypress, keyup; a text...
- `fh_window_event` (function) `include/frame_host.h:148` `int fh_window_event(fh_host *h, uint32_t uid, int kind, int id, const char *data, size_t len);` -- Delivers a parent-routed event (TAB_WSE_WIN_MSG / TAB_WSE_WIN_CLOSED / TAB_WSE_PORT_MSG) into * frame uid.
- `fh_window_busy` (function) `include/frame_host.h:151` `int fh_window_busy(fh_host *h, uint32_t uid);` -- Delivers a parent-routed event (TAB_WSE_WIN_MSG / TAB_WSE_WIN_CLOSED / TAB_WSE_PORT_MSG) into * frame uid.
- `written` (function) `include/frame_host.h:155` `* Returns the length written (0 = none). Without a hook every transferred port is dropped. */ typedef size_t...`
- `fh_set_port_hook` (function) `include/frame_host.h:160` `void fh_set_port_hook(fh_host *h, fh_port_fn fn, void *ctx, uint32_t top_uid);` -- Validates the MessagePort ends a message transfers from window `from` to window `to` ("gid:side,..." of len bytes)...
- `fh_generation` (function) `include/frame_host.h:163` `unsigned fh_generation(const fh_host *h);` -- Validates the MessagePort ends a message transfers from window `from` to window `to` ("gid:side,..." of len bytes)...
- `fh_console` (function) `include/frame_host.h:169` `const struct fb_buffer *fh_console(const fh_host *h);`

## include/frame_policy.h
Imported by: `fuzz/fuzz_frame_policy.c`, `src/frame_host.c`, `src/frame_policy.c`, `tests/test_frame_policy.c`
- `frp_embed_ok` (function) `include/frame_policy.h:22` `int frp_embed_ok(const char *hdrs, const char *csp, const char *self, const char *const *ancestors, size_t n);` -- hdrs: response lines ("name: value\n"), NULL = unknown = no restriction. csp: its policies (cspm_from_headers), *...
- `frp_sandbox` (function) `include/frame_policy.h:25` `unsigned frp_sandbox(const char *tokens, size_t n);` -- hdrs: response lines ("name: value\n"), NULL = unknown = no restriction. csp: its policies (cspm_from_headers), *...
- `frp_sandbox_csp` (function) `include/frame_policy.h:28` `unsigned frp_sandbox_csp(const char *csp);` -- hdrs: response lines ("name: value\n"), NULL = unknown = no restriction. csp: its policies (cspm_from_headers), *...

## include/freebug.h
Imported by: `fuzz/fuzz_freebug.c`, `gui/bui_window.h`, `include/js_dom.h`, `include/tab.h`, `src/fb_cmdline.c`, `src/frame_host.c`, `src/freebug.c`, `src/freedom.c`, `src/js_console.c`, `src/js_dom.c`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`, `src/tab_internal.h`, `tests/test_fb_cmdline.c`, `tests/test_freebug.c`
- `fb_buffer_init` (function) `include/freebug.h:65` `void fb_buffer_init(fb_buffer *b);` -- A stored source name is truncated to this many bytes (NUL excluded).
- `truncated` (function) `include/freebug.h:69` `* A message longer than FB_MAX_ENTRY_BYTES is stored truncated (not dropped). A * dropped push raises b->overflow...`
- `copied` (function) `include/freebug.h:75` `* copied (truncated to FB_MAX_FILE_BYTES);`
- `fb_buffer_push_loc` (function) `include/freebug.h:78` `int fb_buffer_push_loc(fb_buffer *b, int level, const char *text, size_t len, const char *file, int line, int col);` -- As fb_buffer_push, but also records a source location. file (may be NULL) is copied (truncated to...
- `fb_buffer_reset` (function) `include/freebug.h:83` `void fb_buffer_reset(fb_buffer *b);` -- Frees every entry's text; resets count/total_bytes/overflow to 0 but KEEPS the * entry array allocation for reuse.
- `fb_buffer_free` (function) `include/freebug.h:86` `void fb_buffer_free(fb_buffer *b);` -- Frees every entry's text; resets count/total_bytes/overflow to 0 but KEEPS the * entry array allocation for reuse.
- `fb_buffer_count` (function) `include/freebug.h:89` `size_t fb_buffer_count(const fb_buffer *b);` -- Frees every entry's text; resets count/total_bytes/overflow to 0 but KEEPS the * entry array allocation for reuse.
- `fb_buffer_at` (function) `include/freebug.h:92` `const fb_entry *fb_buffer_at(const fb_buffer *b, size_t i);` -- Frees every entry's text; resets count/total_bytes/overflow to 0 but KEEPS the * entry array allocation for reuse.
- `fb_level_name` (function) `include/freebug.h:96` `const char *fb_level_name(int level);` -- A stable lowercase level name ("log"/"info"/"warn"/"error"/"debug"); an * out-of-range level clamps to "log".

## include/gl_wire.h
Imported by: `fuzz/fuzz_gl_wire.c`, `fuzz/fuzz_gpu_exec.c`, `src/gl_wire.c`, `src/gpu_exec.c`, `src/gpu_proc.c`, `src/js_webgl.c`, `src/tab_child.c`, `src/tab_parent.c`, `tests/test_gl_wire.c`, `tests/test_gpu_proc.c`
- `glw_write_hdr` (function) `include/gl_wire.h:205` `void glw_write_hdr(uint8_t out[GLW_HDR_BYTES], const glw_hdr *h);` -- /* Stream header of one flush: [u32 ctx][u32 canvas_w][u32 canvas_h][u32 flags] then records. #define GLW_HDR_BYTES...
- `glw_next` (function) `include/gl_wire.h:209` `int glw_next(const uint8_t *buf, size_t len, size_t *pos, glw_cmd *out);` -- Decodes the record at *pos into *out and advances *pos.
- `glw_image_bytes` (function) `include/gl_wire.h:222` `size_t glw_image_bytes(uint32_t w, uint32_t h, uint32_t format, uint32_t type);` -- Appends a record to a growing buffer (*buf, *len, *cap; realloc'd).
- `glw_volume_bytes` (function) `include/gl_wire.h:225` `size_t glw_volume_bytes(uint32_t w, uint32_t h, uint32_t d, uint32_t format, uint32_t type);` -- Appends a record to a growing buffer (*buf, *len, *cap; realloc'd).
- `glw_sized_format` (function) `include/gl_wire.h:228` `int glw_sized_format(uint32_t ifmt, uint32_t *format, uint32_t *type);` -- Appends a record to a growing buffer (*buf, *len, *cap; realloc'd).
- `glw_uniform_comps` (function) `include/gl_wire.h:231` `uint32_t glw_uniform_comps(uint32_t kind);` -- or GLW_ERR_SIZE on allocation failure.
- `glw_is_query` (function) `include/gl_wire.h:234` `int glw_is_query(uint16_t op);` -- /* Bytes of a tightly packed w x h image of (format, type); 0 for an unknown pair or overflow. size_t...
- `glw_reply_next` (function) `include/gl_wire.h:238` `int glw_reply_next(const uint8_t *buf, size_t len, size_t *pos, glw_reply *out);`

## include/gpu_proc.h
Imported by: `fuzz/fuzz_gpu_exec.c`, `src/freedom.c`, `src/gpu_exec.c`, `src/gpu_proc.c`, `src/tab.c`, `src/tab_parent.c`, `tests/test_gpu_proc.c`
- `gpu_client_new` (function) `include/gpu_proc.h:38` `gpu_client *gpu_client_new(const char *exe);` -- exe: the binary to exec with --gpu-process (NULL = fork only and run gpu_proc_main in the * child: tests).
- `gpu_client_reset` (function) `include/gpu_proc.h:45` `void gpu_client_reset(gpu_client *g);` -- exe: the binary to exec with --gpu-process (NULL = fork only and run gpu_proc_main in the * child: tests).
- `gpu_client_free` (function) `include/gpu_proc.h:46` `void gpu_client_free(gpu_client *g);`
- `gpu_proc_main` (function) `include/gpu_proc.h:49` `void gpu_proc_main(int in_fd, int out_fd);` -- exe: the binary to exec with --gpu-process (NULL = fork only and run gpu_proc_main in the * child: tests).
- `gpu_exec_open` (function) `include/gpu_proc.h:54` `gpu_exec *gpu_exec_open(void);` -- /* Runs one stream.
- `gpu_exec_run` (function) `include/gpu_proc.h:56` `int gpu_exec_run(gpu_exec *x, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen, size_t *rcap);` -- uint8_t **reply, size_t *rlen); /* Kills the process (if any); the next exec starts clean. void...
- `gpu_exec_close` (function) `include/gpu_proc.h:58` `void gpu_exec_close(gpu_exec *x);`

## include/grid_tracks.h
Depends on: `include/flex_layout.h`
Imported by: `fuzz/fuzz_grid_tracks.c`, `gui/bui_container.c`, `gui/bui_items.c`, `gui/bui_minsize.c`, `src/grid_tracks.c`, `tests/test_grid_tracks.c`
- `gtk_needs` (function) `include/grid_tracks.h:33` `unsigned gtk_needs(gtk_mode mode, const int *track, const int *minv, size_t ntrack, size_t ncols, size_t col, size_t...` -- Which contributions gtk_columns reads for an item spanning these tracks: bit 0 min, bit 1 max. * Measuring is what...
- `gtk_columns` (function) `include/grid_tracks.h:39` `double gtk_columns(gtk_mode mode, double avail, size_t ncols, double gap, const int *track, const int *minv, size_t...` -- Widths of `ncols` tracks into col_w and their left edges into col_x.

## include/group_index.h
Imported by: `fuzz/fuzz_group_index.c`, `gui/bui_window.h`, `src/group_index.c`, `tests/test_group_index.c`
- `group_index` (function) `include/group_index.h:9` `* group_index (gi_) -- stable group-by of n items by an integer key, in CSR form, so a * per-group pass visits only...`
- `gi_build` (function) `include/group_index.h:20` `size_t gi_build(const int *keys, size_t n, size_t nkeys, size_t *offs, size_t *items);` -- Groups item i under keys[i] when 0 <= keys[i] < nkeys (other keys are left out).

## include/header_ops.h
Imported by: `fuzz/fuzz_dnr.c`, `gui/bui_load.c`, `include/web_request.h`, `src/dnr.c`, `src/header_ops.c`, `src/secure_fetch.c`, `src/webext_store.c`, `tests/test_dnr.c`
- `ho_allowed` (function) `include/header_ops.h:26` `int ho_allowed(ho_side side, char op, const char *name, size_t name_len);` -- 1 when an extension may apply op ('-', '=', '+') to header name on that side.
- `ho_add` (function) `include/header_ops.h:30` `int ho_add(char *block, size_t cap, ho_side side, char op, const char *name, size_t name_len, const char *value...` -- Appends one operation to block (NUL-terminated, cap bytes). value is ignored for '-'.
- `ho_merge` (function) `include/header_ops.h:35` `void ho_merge(char *dst, size_t cap, const char *src, int same_ext);` -- Merges the operations of src into dst, the lower-priority ones: a header dst already removes is * left alone, and...
- `ho_removes` (function) `include/header_ops.h:38` `int ho_removes(const char *block, const char *name);` -- Merges the operations of src into dst, the lower-priority ones: a header dst already removes is * left alone, and...
- `ho_apply` (function) `include/header_ops.h:41` `char *ho_apply(const char *lines, const char *block);` -- Merges the operations of src into dst, the lower-priority ones: a header dst already removes is * left alone, and...
- `ho_value` (function) `include/header_ops.h:45` `long ho_value(const char *lines, const char *name, char *out, size_t cap);` -- The value of header name (any case) in lines, copied to out.
- `ho_cors_admits` (function) `include/header_ops.h:49` `int ho_cors_admits(const char *lines, const char *origin);` -- 1 when the answer whose header lines these are lets origin read it without credentials (Fetch 4.10): * exactly one...
- `ho_next` (function) `include/header_ops.h:53` `int ho_next(const char **p, ho_op *out);`

## include/hit_stack.h
Depends on: `include/dom.h`
Imported by: `fuzz/fuzz_hit_stack.c`, `gui/bui_hit.c`, `src/hit_stack.c`, `src/tab_child_point.c`, `tests/test_hit_stack.c`
- `together` (function) `include/hit_stack.h:40` `* do not fit shrink together (5.5). */ int hs_holds(double w, double h, const double radius[4], double x, double y);`
- `hs_pick` (function) `include/hit_stack.h:45` `size_t hs_pick(const hs_elem *e, size_t n, dom_node_id *out, size_t cap);` -- e[0,n) in tree order (a parent before its children, siblings in order).

## include/hls.h
Imported by: `fuzz/fuzz_hls.c`, `gui/bui_window.h`, `include/video_controls.h`, `src/freedom.c`, `src/hls.c`, `tests/test_hls.c`
- `hls_select_variant` (function) `include/hls.h:65` `size_t hls_select_variant(const hls_playlist *pl, int max_w, int max_h);` -- Selects the best variant from a multi-variant playlist.
- `resolved` (function) `include/hls.h:68` `* Writes the absolute URL into resolved (bounded by resolved_sz). Returns the * written length, or 0 on failure. */...`
- `hls_playlist_free` (function) `include/hls.h:74` `void hls_playlist_free(hls_playlist *pl);` -- Resolves a (possibly relative) segment URL against the playlist base URL.
- `media` (function) `include/hls.h:77` `* media (non-2xx status, HTML/text error body, empty). Recognises MPEG-TS (also * behind a fake image prefix, probed...`
- `domain` (function) `include/hls.h:87` `* domain (everything after the first label). Writes NUL-terminated into out and * returns the length, or 0 when...`

## include/host_conf.h
Depends on: `include/hostblock.h`
Imported by: `gui/bui_window.h`, `include/webext_store.h`, `src/freedom.c`, `src/host_conf.c`, `tests/test_host_conf.c`
- `hcf_shipped_dir` (function) `include/host_conf.h:29` `int hcf_shipped_dir(const char *exe, char *out, size_t cap);` -- Pure.
- `hcf_search_dirs` (function) `include/host_conf.h:35` `void hcf_search_dirs(const char *env, const char *home, const char *exe, hcf_dirs *out);` -- Pure.
- `hcf_search_dirs_from_env` (function) `include/host_conf.h:38` `void hcf_search_dirs_from_env(hcf_dirs *out);` -- Pure.
- `hcf_load_filter` (function) `include/host_conf.h:42` `hb_set *hcf_load_filter(const hcf_dirs *dirs);` -- block.conf (BLOCK) + allow.conf (ALLOW) from every directory, cumulative.
- `hcf_load_allowlist` (function) `include/host_conf.h:46` `hb_set *hcf_load_allowlist(const hcf_dirs *dirs, const char *fname);` -- One file (js.conf, allow.conf, ...) from every directory as an ALLOW list.

## include/hostblock.h
Imported by: `gui/bui_window.h`, `include/host_conf.h`, `src/freedom.c`, `src/hostblock.c`, `tests/test_hostblock.c`
- `hb_new` (function) `include/hostblock.h:49` `hb_set *hb_new(void);` -- } hb_list; typedef enum hb_decision { HB_ALLOW = 0,  /* the host may be contacted HB_BLOCK       /* the host is on...
- `hb_free` (function) `include/hostblock.h:52` `void hb_free(hb_set *s);` -- HB_ALLOW = 0,  /* the host may be contacted HB_BLOCK       /* the host is on the blocklist (and not re-enabled) }...
- `walked` (function) `include/hostblock.h:66` `* walked (the host, then without its first label, ...): any suffix on the allowlist * => HB_ALLOW (allow wins...`
- `hb_is_allowlisted` (function) `include/hostblock.h:76` `int hb_is_allowlisted(const hb_set *s, const char *host);` -- 1 iff a domain suffix of host is explicitly on the allowlist (covers subdomains), else 0.
- `hb_refuse_google` (function) `include/hostblock.h:86` `void hb_refuse_google(hb_set *s, int on);` -- The veto on Google (spec/hostblock.md "Veto"): with on != 0 every host Google serves from is HB_BLOCK * and never...
- `hb_is_google` (function) `include/hostblock.h:89` `int hb_is_google(const char *host);` -- The veto on Google (spec/hostblock.md "Veto"): with on != 0 every host Google serves from is HB_BLOCK * and never...
- `hb_count` (function) `include/hostblock.h:93` `size_t hb_count(const hb_set *s, hb_list list);` -- Number of unique domains on the given list (for tests/diagnostics).
- `hb_each` (function) `include/hostblock.h:97` `void hb_each(const hb_set *s, hb_list list, hb_visit fn, void *ctx);`
- `hb_lists` (function) `include/hostblock.h:100` `int hb_lists(const hb_set *s, hb_list list, const char *host);` -- Number of unique domains on the given list (for tests/diagnostics).

## include/hostedit.h
Imported by: `fuzz/fuzz_identity.c`, `gui/bui_window.h`, `src/hostedit.c`, `tests/test_hostedit.c`
- `he_text_has_host` (function) `include/hostedit.h:46` `int he_text_has_host(const char *text, const char *host);` -- Returns 1 if text (the body of a hosts-format file) already lists host as a domain token on a non-comment line...
- `he_suggest` (function) `include/hostedit.h:62` `int he_suggest(const char *text, const char *query, char results[][HE_MAX_HOST + 1], int max);` -- Omnibar autocomplete: treats allow.conf (a hosts-format text) as a favorites list.
- `he_cdn_kind` (function) `include/hostedit.h:69` `he_cdn_kind_t he_cdn_kind(const char *url);`

## include/html_parse.h
Imported by: `fuzz/fuzz_anchor.c`, `fuzz/fuzz_dom.c`, `fuzz/fuzz_dom_debug.c`, `fuzz/fuzz_html_parse.c`, `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_page_view.c`, `gui/freedom_view.c`, `include/dom.h`, `include/page_view.h`, `src/dom.c`, `src/freedom.c`, `src/html_parse.c`, `src/js_dom.c`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`, `src/page_view_internal.h`, `src/renderer.c`, `src/tab_internal.h`, `tests/test_anchor.c`, `tests/test_dom.c`, `tests/test_html_parse.c`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_event_target.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`, `tests/test_page_view.c`
- `dropped` (function) `include/html_parse.h:51` `* dropped (not executed). */ #define HP_MAX_SCRIPTS ((size_t)4096) /* Returns a configuration with the secure...`
- `cfg` (function) `include/html_parse.h:61` `* policy in cfg (cfg == NULL => secure defaults). No script is ever executed. * html == NULL or out == NULL =>...`
- `hp_element_count` (function) `include/html_parse.h:67` `size_t hp_element_count(const hp_document *doc);` -- Parses untrusted HTML into an inert document and applies the sanitisation policy in cfg (cfg == NULL => secure...
- `hp_script_count` (function) `include/html_parse.h:68` `size_t hp_script_count(const hp_document *doc);`
- `hp_event_handler_count` (function) `include/html_parse.h:69` `size_t hp_event_handler_count(const hp_document *doc);`
- `hp_extract_text` (function) `include/html_parse.h:73` `char *hp_extract_text(const hp_document *doc, size_t *out_len);` -- Owned, NUL-terminated buffers; release with hp_free. *out_len (optional) * excludes the trailing NUL.
- `hp_get_title` (function) `include/html_parse.h:74` `char *hp_get_title(const hp_document *doc, size_t *out_len);`
- `hp_line_of` (function) `include/html_parse.h:97` `size_t hp_line_of(const char *html, size_t hlen, const char *needle, size_t nlen, size_t *from);` -- Line (1-based) of the first occurrence of `needle` in `html` at or after byte *from, and *from moves past it, so...
- `src` (function) `include/html_parse.h:101` `* carry their raw src (a <script src> with an inline body lists ONLY the src -- * browser rule: when src is present...`
- `modules` (function) `include/html_parse.h:105` `* ES modules (import/export cannot run as a classic script), and template blocks * (text/x-jquery-tmpl, text/html...`
- `hp_free_scripts` (function) `include/html_parse.h:122` `void hp_free_scripts(hp_script *scripts, size_t count);` -- Releases an array returned by hp_extract_script_list (each text/src and the * array).
- `hp_meta_csp` (function) `include/html_parse.h:126` `char *hp_meta_csp(const hp_document *doc, int *bad);` -- The policies of the document's <meta http-equiv=content-security-policy> as one comma separated list, owned by the *...
- `NULL` (function) `include/html_parse.h:144` `* NULL (with *out_count == 0) when there are none or on allocation failure. * Release with hp_free_stylesheets. */...`
- `hp_free_stylesheets` (function) `include/html_parse.h:149` `void hp_free_stylesheets(hp_stylesheet *sheets, size_t count);` -- Returns every <link rel=stylesheet> in document order (rel carries the token "stylesheet", ASCII case-insensitive...
- `hp_free` (function) `include/html_parse.h:152` `void hp_free(char *buf);` -- Returns every <link rel=stylesheet> in document order (rel carries the token "stylesheet", ASCII case-insensitive...
- `hp_document_free` (function) `include/html_parse.h:155` `void hp_document_free(hp_document *doc);` -- with its RAW href and RAW media list.
- `hp_document_root` (function) `include/html_parse.h:161` `const void *hp_document_root(const hp_document *doc);` -- Internal seam for the dom layer: returns the document's root node as an opaque handle (so html_parse.h stays free of...

## include/http_cache.h
Depends on: `include/local_store.h`
Imported by: `include/cached_fetch.h`, `src/http_cache.c`, `tests/test_http_cache.c`
- `hc_parse_http_date` (function) `include/http_cache.h:56` `time_t hc_parse_http_date(const char *s);` -- } hc_class; typedef struct hc_meta { char   final_url[HC_URL_MAX]; char   content_type[HC_TYPE_MAX]; char...
- `by` (function) `include/http_cache.h:59` `* something to reuse it by (validator, max-age or Expires). */ int hc_storable(long http_code, const hc_meta *m...`
- `hc_lifetime` (function) `include/http_cache.h:63` `long hc_lifetime(const hc_meta *m);` -- True when a response may be stored: 200, no `no-store`, body within HC_MAX_ENTRY, and * something to reuse it by...
- `hc_close` (function) `include/http_cache.h:72` `void hc_close(hc_store *s);`
- `hc_body_free` (function) `include/http_cache.h:78` `void hc_body_free(uint8_t *body, size_t len);`
- `hc_clear` (function) `include/http_cache.h:84` `void hc_clear(hc_store *s);` -- ML-KEM keys and empties the directory when the sealed key cannot be opened. hc_status hc_open(hc_store **out, const...

## include/identity.h
Imported by: `fuzz/fuzz_identity.c`, `gui/bui_window.h`, `src/freedom.c`, `src/identity.c`, `src/tab_internal.h`, `tests/test_identity.c`
- `idn_defaults` (function) `include/identity.h:49` `void idn_defaults(idn_config *c);` -- typedef struct idn_config { char   user_agent[IDN_UA_MAX];  /* "" = FP_USER_AGENT char   languages[IDN_LANG_MAX]; /*...
- `idn_is_default` (function) `include/identity.h:52` `int idn_is_default(const idn_config *c);` -- char   languages[IDN_LANG_MAX]; /* "" = the anti_fp default; comma-separated tags int    geo_mode;                /*...
- `idn_set_user_agent` (function) `include/identity.h:55` `int idn_set_user_agent(idn_config *c, const char *ua);` -- unsigned auto_allow;            /* IDN_AA_* switches: hosts a page on allow.conf pulls CSS/JS/ resources from are...
- `idn_set_languages` (function) `include/identity.h:56` `int idn_set_languages(idn_config *c, const char *list);`
- `idn_set_geo` (function) `include/identity.h:57` `int idn_set_geo(idn_config *c, double lat, double lon, double accuracy_m);`
- `idn_clear_geo` (function) `include/identity.h:58` `void idn_clear_geo(idn_config *c);`
- `idn_user_agent` (function) `include/identity.h:61` `const char *idn_user_agent(const idn_config *c);` -- /* The anti_fp identity, geolocation off.
- `idn_accept_language` (function) `include/identity.h:62` `size_t idn_accept_language(const idn_config *c, char *out, size_t cap);`
- `idn_primary_language` (function) `include/identity.h:63` `size_t idn_primary_language(const idn_config *c, char *out, size_t cap);`
- `idn_serialize` (function) `include/identity.h:67` `size_t idn_serialize(const idn_config *c, char *out, size_t cap);` -- One-line text form for prefs and the worker IPC.
- `idn_parse` (function) `include/identity.h:71` `void idn_parse(idn_config *c, const char *text);` -- Parses idn_serialize output field by field; an invalid field keeps its default.
- `idn_apply_query` (function) `include/identity.h:74` `unsigned idn_apply_query(idn_config *c, const char *query);` -- Parses idn_serialize output field by field; an invalid field keeps its default.

## include/image_decode.h
Imported by: `fuzz/fuzz_image_decode.c`, `gui/bui_window.h`, `include/svg_raster.h`, `src/image_decode.c`, `src/js_canvas.c`, `src/tab_internal.h`, `tests/test_freedom.c`, `tests/test_image_decode.c`
- `guards` (function) `include/image_decode.h:25` `* guards (in-memory source only, longjmp error manager so a bad stream never * calls exit(), dimension caps before...`
- `img_dimensions_ok` (function) `include/image_decode.h:85` `int img_dimensions_ok(uint32_t w, uint32_t h);` -- 1 iff (w,h) is non-zero and fits the anti-DoS caps (per-side and area, no * overflow of width*height*4); 0 otherwise.
- `inputs` (function) `include/image_decode.h:88` `* Degenerate inputs (<= 0) yield (0,0). Pure. */ void img_fit(uint32_t iw, uint32_t ih, double box_w, double box_h...`
- `decode` (function) `include/image_decode.h:99` `* the declared dimensions BEFORE the full decode (anti-bomb), decodes to RGB and * expands to BGRA. Rejects non-JPEG...`
- `img_pixels_free` (function) `include/image_decode.h:128` `void img_pixels_free(img_pixels *p);` -- Releases data and zeroes the struct.
- `img_format_name` (function) `include/image_decode.h:131` `const char *img_format_name(img_format f);` -- Releases data and zeroes the struct.

## include/image_loader.h
Depends on: `include/tab.h`
Imported by: `gui/bui_window.h`, `src/image_loader.c`, `tests/test_page_load.c`
- `il_new` (function) `include/image_loader.h:30` `il_loader *il_new(tab_fetch_fn fetch, void *fetch_ctx, void (*free_ctx)(void *), int write_fd);` -- fetch (policy-gated) answers every non-data: href; free_ctx releases its ctx when the last thread * ends. write_fd...
- `il_request` (function) `include/image_loader.h:33` `int il_request(il_loader *l, const char *href, const char *data);` -- fetch (policy-gated) answers every non-data: href; free_ctx releases its ctx when the last thread * ends. write_fd...
- `il_uid` (function) `include/image_loader.h:34` `uint64_t il_uid(const il_loader *l);`
- `il_close` (function) `include/image_loader.h:37` `void il_close(il_loader *l);` -- fetch (policy-gated) answers every non-data: href; free_ctx releases its ctx when the last thread * ends. write_fd...
- `il_result_free` (function) `include/image_loader.h:38` `void il_result_free(il_result *r);`

## include/img_memo.h
Imported by: `fuzz/fuzz_img_memo.c`, `gui/bui_window.h`, `src/img_memo.c`, `tests/test_img_memo.c`
- `imc_new` (function) `include/img_memo.h:21` `imc_cache *imc_new(size_t max_entries, size_t max_bytes, imc_free_fn free_fn);` -- img_memo -- a bounded LRU of decoded images by URL, reused across repaints of one page (spec/img_memo.md).
- `imc_free` (function) `include/img_memo.h:22` `void imc_free(imc_cache *c);`
- `imc_clear` (function) `include/img_memo.h:23` `void imc_clear(imc_cache *c);`
- `imc_get` (function) `include/img_memo.h:26` `void *imc_get(imc_cache *c, const char *key, int *w, int *h);` -- #include <stddef.h> #define IMC_KEY_MAX 8192u typedef void (*imc_free_fn)(void *value); typedef struct imc_cache...
- `imc_put` (function) `include/img_memo.h:29` `int imc_put(imc_cache *c, const char *key, void *value, int w, int h, size_t bytes);` -- #define IMC_KEY_MAX 8192u typedef void (*imc_free_fn)(void *value); typedef struct imc_cache imc_cache; /* NULL on...
- `imc_count` (function) `include/img_memo.h:31` `size_t imc_count(const imc_cache *c);`
- `imc_bytes` (function) `include/img_memo.h:32` `size_t imc_bytes(const imc_cache *c);`

## include/import_map.h
Imported by: `fuzz/fuzz_import_map.c`, `src/import_map.c`, `src/prefetch.c`, `src/tab_internal.h`, `tests/test_import_map.c`
- `algorithm` (function) `include/import_map.h:13` `* resolution algorithm (scopes, exact and prefix matches). URL resolution is the * caller's (the same resolver the...`
- `map` (function) `include/import_map.h:28` `* map (fail closed = no mapping). NULL only on OOM. */ im_map *im_parse(const char *json, size_t len, const char...`
- `im_resolve` (function) `include/import_map.h:33` `int im_resolve(const im_map *m, const char *base, const char *specifier, im_url_fn resolve, void *ctx, char *out...` -- Resolves specifier as imported from base (the importing module's URL).
- `im_count` (function) `include/import_map.h:37` `size_t im_count(const im_map *m);` -- Resolves specifier as imported from base (the importing module's URL).
- `im_free` (function) `include/import_map.h:40` `void im_free(im_map *m);` -- Resolves specifier as imported from base (the importing module's URL).

## include/inner_scroll.h
Imported by: `fuzz/fuzz_inner_scroll.c`, `gui/bui_field.c`, `gui/bui_window.h`, `src/inner_scroll.c`, `tests/test_inner_scroll.c`
- `isc_clear` (function) `include/inner_scroll.h:30` `void isc_clear(isc_table *t);`
- `isc_get` (function) `include/inner_scroll.h:31` `double isc_get(const isc_table *t, uint32_t node);`
- `isc_set` (function) `include/inner_scroll.h:32` `void isc_set(isc_table *t, uint32_t node, double top);`
- `isc_clamp` (function) `include/inner_scroll.h:35` `double isc_clamp(double top, double max);` -- typedef struct isc_entry { uint32_t node; unsigned used; double top; } isc_entry; typedef struct isc_table {...
- `isc_can_move` (function) `include/inner_scroll.h:38` `int isc_can_move(double top, double max, double delta);` -- typedef struct isc_table { isc_entry e[ISC_MAX]; size_t    n; unsigned  clock;   /* moves with every write }...
- `isc_thumb` (function) `include/inner_scroll.h:42` `int isc_thumb(double track_h, double view_h, double max, double top, double *y, double *h);` -- The thumb of a track of track_h px that shows view_h of content: 0 when nothing scrolls. *y is * relative to the track.
- `isc_from_thumb` (function) `include/inner_scroll.h:45` `double isc_from_thumb(double track_h, double thumb_h, double max, double y);` -- The thumb of a track of track_h px that shows view_h of content: 0 when nothing scrolls. *y is * relative to the...
- `isc_stick` (function) `include/inner_scroll.h:50` `double isc_stick(double top, double h, double view_top, double view_bottom, double inset_top, double inset_bottom...` -- How far a sticky box of height h whose flow place is top moves (CSS Positioned 3 3.4): inset_top below the top of...

## include/input_queue.h
Imported by: `fuzz/fuzz_input_queue.c`, `include/tab.h`, `src/input_queue.c`, `tests/test_input_queue.c`
- `iq_item_init` (function) `include/input_queue.h:51` `void iq_item_init(iq_item *it, iq_kind kind, int node);`
- `iq_item_free` (function) `include/input_queue.h:52` `void iq_item_free(iq_item *it);`
- `iq_push` (function) `include/input_queue.h:55` `int iq_push(iq_queue *q, iq_item *it);` -- } iq_item; typedef struct iq_queue { iq_item *v;             /* IQ_MAX slots, allocated by the first push size_t...
- `iq_pop` (function) `include/input_queue.h:57` `int iq_pop(iq_queue *q, iq_item *out);` -- typedef struct iq_queue { iq_item *v;             /* IQ_MAX slots, allocated by the first push size_t   head, n...
- `iq_has_text` (function) `include/input_queue.h:59` `int iq_has_text(const iq_queue *q, int node);` -- size_t   head, n, bytes; int      held;          /* a press is down: clicks wait in kept[] iq_item...
- `iq_take_key` (function) `include/input_queue.h:61` `unsigned iq_take_key(iq_queue *q);` -- iq_item  kept[IQ_KEPT_MAX]; size_t   nkept; } iq_queue; void iq_item_init(iq_item *it, iq_kind kind, int node); void...
- `iq_clear` (function) `include/input_queue.h:62` `void iq_clear(iq_queue *q);`
- `iq_hold` (function) `include/input_queue.h:65` `void iq_hold(iq_queue *q);` -- A press went down: an IQ_CLICK pushed from now on waits (past IQ_KEPT_MAX the oldest kept * ones queue first, in order).
- `iq_release` (function) `include/input_queue.h:68` `int iq_release(iq_queue *q, iq_item *up);` -- The press ended: queues `up` (taken; NULL = none), then the clicks it held, in order.

## include/js_addons.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_addons.c`, `src/tab_internal.h`
- `jam_install` (function) `include/js_addons.h:14` `int jam_install(js_context *ctx, const char *page_url);` -- Installs it in a top-level document of page_url when that is the add-ons site (addon_api); nothing for any other page.

## include/js_adopt.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_adopt.c`, `src/js_dom.c`, `src/tab_child_css.c`
- `jad_install` (function) `include/js_adopt.h:19` `int jad_install(js_context *ctx);` -- document or on a shadow root.
- `text` (function) `include/js_adopt.h:22` `* composed text (owned, NUL-terminated, possibly empty: *out may be NULL with *len 0);`
- `change` (function) `include/js_adopt.h:23` `* change (nothing allocated). Shadow-root sheets come out rewritten to their scope. */ int jad_take(js_context *ctx...`

## include/js_blob.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_blob.c`, `src/js_dom.c`
- `jbl_install` (function) `include/js_blob.h:26` `int jbl_install(js_context *ctx);` -- #error "Freedom is pure C (C11).
- `jbl_install_input` (function) `include/js_blob.h:28` `int jbl_install_input(js_context *ctx);` -- #include <stddef.h> #include "js_sandbox.h" /* The address the worker asks the parent for a picked file's bytes...

## include/js_canvas.h
Depends on: `include/canvas_text.h`, `include/js_dom.h`
Imported by: `src/js_canvas.c`, `src/tab_internal.h`
- `jc_take_dirty` (function) `include/js_canvas.h:28` `int jc_take_dirty(js_context *ctx);` -- Installs the 2D context for every scripted page; with load_images != 0 (a trusted page, where fetch exists) <img>...
- `jc_canvas_pixels` (function) `include/js_canvas.h:33` `const uint8_t *jc_canvas_pixels(js_context *ctx, int32_t node, uint32_t *w, uint32_t *h);` -- The pixels of the canvas whose element is live handle `node`: premultiplied ARGB32 with stride == width*4, valid...

## include/js_clipboard.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_clipboard.c`, `src/tab_internal.h`
- `jcb_install` (function) `include/js_clipboard.h:10` `int jcb_install(js_context *ctx);` -- navigator.clipboard.write/writeText, ClipboardItem and execCommand('copy'|'cut') for a page with the network...

## include/js_collection.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_collection.c`, `src/js_dom.c`
- `jcl_install` (function) `include/js_collection.h:9` `int jcl_install(js_context *ctx);` -- Defines __liveColl(read), a collection over what read() returns now, and the members of * HTMLCollection.prototype.

## include/js_console.h
Imported by: `src/js_console.c`, `src/js_dom.c`
- `code` (function) `include/js_console.h:13` `* * What a page logs is formatted without running its code (no getter, no toString, no proxy trap) and stored with *...`
- `jcn_page_frame` (function) `include/js_console.h:22` `int jcn_page_frame(const char *stack, char *file, size_t cap, int *line, int *col);` -- js_console -- the page's `console` (Console Standard) writing into Freebug.

## include/js_crypto.h
Imported by: `src/js_crypto.c`, `src/js_env.c`
- `digest` (function) `include/js_crypto.h:10` `* digest_fn is the native digest(algorithm, data). 0 on success, -1 on failure. */ int jcr_install(JSContext *ctx...`

## include/js_csp.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_csp.c`, `src/tab_child_csp.c`
- `js_csp` (function) `include/js_csp.h:11` `* js_csp (jcsp_) -- a page's Content-Security-Policy where its own script asks (spec/csp.md): eval and Function, *...`

## include/js_cssom.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_cssom.c`, `src/js_dom.c`
- `jcso_install` (function) `include/js_cssom.h:14` `int jcso_install(js_context *ctx);` -- Installs getComputedStyle and the factory behind every element's `style` (__cssInline), and rebuilds...

## include/js_cssrule.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_cssrule.c`, `src/js_dom.c`
- `jcu_install` (function) `include/js_cssrule.h:15` `int jcu_install(js_context *ctx);` -- js_cssrule -- the CSSOM rule tree behind every sheet script can read (spec/js_cssrule.md).

## include/js_debug.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_debug.c`, `src/tab_internal.h`, `tests/test_js_debug.c`
- `jdbg_new` (function) `include/js_debug.h:27` `js_debug *jdbg_new(js_context *js, jdbg_pause_fn pause, void *ctx);` -- A script stopped: state[0,n) says where ("<line>\t<file>\n", then the text the panel shows).
- `jdbg_free` (function) `include/js_debug.h:28` `void jdbg_free(js_debug *d);`
- `jdbg_set_breaks` (function) `include/js_debug.h:31` `int jdbg_set_breaks(js_debug *d, const char *text, size_t n);` -- A script stopped: state[0,n) says where ("<line>\t<file>\n", then the text the panel shows).
- `jdbg_paused_ms` (function) `include/js_debug.h:34` `unsigned long jdbg_paused_ms(const js_debug *d);` -- A script stopped: state[0,n) says where ("<line>\t<file>\n", then the text the panel shows).
- `jdbg_expose` (function) `include/js_debug.h:38` `int jdbg_expose(js_debug *d);` -- Puts __fbSources on the global for the REPL's shim to take: () = [{name,line,chars}], (i) = the text or null, * (i...

## include/js_doc_all.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_doc_all.c`, `src/js_dom.c`
- `prototypes` (function) `include/js_doc_all.h:8` `* prototypes (jrf_install). 0 or -1. */ int jda_install(js_context *ctx);`

## include/js_doc_write.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_doc_write.c`, `src/js_dom.c`
- `jdw_install` (function) `include/js_doc_write.h:15` `int jdw_install(js_context *jc);` -- js_doc_write -- document.write, writeln, open and close (spec/js_doc_write.md).  #include "js_sandbox.h" /* After...

## include/js_dom.h
Depends on: `include/dom.h`, `include/freebug.h`, `include/js_geom.h`, `include/js_location.h`, `include/js_sandbox.h`, `include/url.h`
Imported by: `fuzz/fuzz_js_dom.c`, `include/js_canvas.h`, `include/js_cookie.h`, `include/js_link.h`, `include/js_location.h`, `include/js_media.h`, `include/js_mse.h`, `include/js_trusted.h`, `include/js_wasm.h`, `include/js_webaudio.h`, `include/js_webgl.h`, `src/js_dom.c`, `src/js_dom_ext.c`, `src/js_dom_internal.h`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_location.c`, `src/js_named.c`, `src/js_repl.c`, `src/tab_internal.h`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_event_target.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`
- `opaque` (function) `include/js_dom.h:87` `* the engine runtime opaque (unreachable from script);`
- `global` (function) `include/js_dom.h:94` `* globals: page scripts never see them and an existing page global (jQuery's `$`) is * never replaced. Read-only...`
- `jd_install_repl_api` (function) `include/js_dom.h:103` `* jd_install_repl_api (the shim reads and deletes the carrier global, so a page script never * sees it). css == NULL...`
- `place` (function) `include/js_dom.h:108` `* configured place (spec/identity.md), no sensor, no network. Call it ONLY for a trusted host * with geolocation set...`
- `getComputedStyle` (function) `include/js_dom.h:129` `* getComputedStyle (spec/js_computed_style.md). fn writes the computed value of the * kebab-case `prop` of element h...`
- `date` (function) `include/js_dom.h:142` `* date (jd_set_geometry). */ jd_status jd_set_layout(js_context *ctx, jd_layout_fn fn, void *fn_ctx);`
- `jd_click_state_free` (function) `include/js_dom.h:162` `* jd_click_state_free(). Bound to one context via jd_install_events(). */ jd_click_state *jd_click_state_new(void);`
- `run` (function) `include/js_dom.h:171` `* run (no handler registered, or handlers ran without calling preventDefault()), * and 0 if a handler called...`
- `is` (function) `include/js_dom.h:176` `* point is (client_x, client_y). The caller zeroes it for an untrusted page (spec/js_geom.md). */ int...`
- `preventDefault` (function) `include/js_dom.h:181` `* preventDefault() was called, 1 if the default (form submission) should proceed. * ctx == NULL or no form found =>...`
- `jd_fire_submit_from` (function) `include/js_dom.h:188` `int jd_fire_submit_from(js_context *ctx, dom_node_id form_node_id, dom_node_id from);` -- A submission the user started on control `from` (Enter in a field, a press on a submit input): the form's button...
- `jd_fire_motion` (function) `include/js_dom.h:192` `void jd_fire_motion(js_context *ctx, dom_node_id node, int after, int ev, int anim, uint32_t what, double after_ms...` -- An event of a CSS animation or transition of node will happen after_ms from now (spec/motion.md 5): ev and * what as...
- `jd_wants_motion` (function) `include/js_dom.h:194` `int jd_wants_motion(js_context *ctx);` -- An event of a CSS animation or transition of node will happen after_ms from now (spec/motion.md 5): ev and * what as...
- `jd_fire_mouse_event` (function) `include/js_dom.h:217` `int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id, const char *event_type, int client_x, int client_y...`
- `out_status` (function) `include/js_dom.h:228` `* On success returns 0 and sets *out_status (HTTP status, 0 if unknown), *out_body / * *out_body_len (response...`
- `jd_process_iframes` (function) `include/js_dom.h:270` `* BEFORE jd_process_iframes() (so iframes are in the DOM for it to process). * ctx == NULL => JD_ERR_NULL_ARG. */...`
- `URLs` (function) `include/js_dom.h:277` `* video URLs (.m3u8 then .mp4 patterns), and creates <video> elements in the document for * any found. Does NOT...`
- `jd_video_from_scripts` (function) `include/js_dom.h:291` `size_t jd_video_from_scripts(dom_index *idx, const char *const *script_texts, const size_t *script_lens, size_t...` -- Creates <iframe> elements in the DOM from video data (`video[N]` / `video_data`) found in inline script text...
- `jd_flush_custom_elements` (function) `include/js_dom.h:302` `void jd_flush_custom_elements(js_context *ctx);` -- Reconciles Custom Elements (spec/js_custom_elements.md): upgrades the elements whose tag was just defined and fires...
- `jd_parser_script` (function) `include/js_dom.h:305` `void jd_parser_script(js_context *ctx, const char *src, int ok);` -- Reconciles Custom Elements (spec/js_custom_elements.md): upgrades the elements whose tag was just defined and fires...

## include/js_dynscript.h
Imported by: `src/js_dom_ext.c`, `src/js_dynscript.c`
- `own` (function) `include/js_dynscript.h:12` `* Each one runs as a program of its own (its let/const are global, its errors carry its address), from the *...`
- `jds_parser_done` (function) `include/js_dynscript.h:20` `void jds_parser_done(JSContext *ctx, const char *src, int ok);` -- js_dynscript -- the <script> elements a script inserts (HTML 4.12.1).

## include/js_env.h
Depends on: `include/js_sandbox.h`
Imported by: `src/js_env.c`, `src/tab_internal.h`, `tests/test_js_env.c`, `tests/test_js_native.c`
- `poisoned` (function) `include/js_env.h:49` `* readback is poisoned (deterministic within an origin, unlinkable across * sessions and across origins) to defeat...`


Next: [API_p12.md](API_p12.md)
