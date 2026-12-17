# Symbols (page 6 of 26)
Previous: [SYMBOLS_p5.md](SYMBOLS_p5.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `cycle` | function | `include/dom.h:190` | `* Rejects a cycle (child being an ancestor of parent). Invalid handle / self / cycle * => DOM_ERR_NULL_ARG. */...` |
| `document` | function | `include/dom.h:147` | `* repeated reads never grow the document (spec/dom.md 12). Copy it to keep it. */ const char...` |
| `dom_attribute_names` | function | `include/dom.h:141` | `size_t dom_attribute_names(const dom_index *idx, dom_node_id node, const char **names, size_t *lens, size_t cap);` |
| `dom_document_position` | function | `include/dom.h:114` | `size_t dom_document_position(const dom_index *idx, dom_node_id node);` |
| `dom_document_title` | function | `include/dom.h:151` | `const char *dom_document_title(const dom_index *idx, size_t *len);` |
| `dom_free` | function | `include/dom.h:48` | `void dom_free(dom_index *idx);` |
| `dom_get_attribute` | function | `include/dom.h:134` | `const char *dom_get_attribute(const dom_index *idx, dom_node_id node, const char *name, size_t *len);` |
| `dom_get_by_class` | function | `include/dom.h:75` | `size_t dom_get_by_class(const dom_index *idx, const char *cls, dom_node_id *out, size_t cap);` |
| `dom_get_by_tag` | function | `include/dom.h:73` | `size_t dom_get_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap);` |
| `dom_index` | type_alias | `include/dom.h:40` | `typedef struct dom_index dom_index;` |
| `dom_is_connected` | function | `include/dom.h:65` | `int dom_is_connected(const dom_index *idx, dom_node_id node);` |
| `dom_matches` | function | `include/dom.h:104` | `int dom_matches(const dom_index *idx, dom_node_id node, const char *selector);` |
| `dom_node_count` | function | `include/dom.h:51` | `size_t dom_node_count(const dom_index *idx);` |
| `dom_node_id` | type_alias | `include/dom.h:34` | `typedef uint32_t dom_node_id;` |
| `dom_node_kind` | function | `include/dom.h:242` | `int dom_node_kind(const dom_index *idx, dom_node_id node);` |
| `dom_place` | enum | `include/dom.h:208` | `` |
| `dom_precedes` | function | `include/dom.h:117` | `int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b);` |
| `dom_status` | enum | `include/dom.h:26` | `` |
| `dom_tag_name` | function | `include/dom.h:131` | `const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len);` |
| `index` | function | `include/dom.h:258` | `* stays valid in the index (not freed). Invalid handle / not-a-child => DOM_ERR_NULL_ARG. */ dom_status...` |
| `length` | function | `include/dom.h:283` | `* length (no children => an owned empty string). Uses a chain of fixed-size * blocks internally so there is no hard...` |
| `parent` | function | `include/dom.h:217` | `* child of parent (for the *_REF places) or an invalid handle => DOM_ERR_NULL_ARG. */ dom_status...` |
| `process` | function | `include/dom.h:290` | `* modules in the same process (style resolution). NULL for a bad or non-element * handle. Valid until the next...` |
| `sight` | function | `include/dom.h:295` | `* first sight (an innerHTML subtree has no handles until something asks). Registration * is not a tree change...` |
| `tree` | function | `include/dom.h:59` | `* tree (the index only grows, so a node a script removed is still registered and must not be * found);` |
| `valid` | function | `include/dom.h:156` | `* detached node stays valid (it just becomes unreachable from the root and is no * longer rendered). These never...` |
| `DD_FIELD_MAX` | macro | `include/dom_debug.h:28` | `#define DD_FIELD_MAX` |
| `FREEDOM_DOM_DEBUG_H` | macro | `include/dom_debug.h:2` | `#define FREEDOM_DOM_DEBUG_H` |
| `dd_format` | function | `include/dom_debug.h:36` | `size_t dd_format(const rd_doc *doc, char *out, size_t cap);` |
| `dd_format_css` | function | `include/dom_debug.h:41` | `size_t dd_format_css(const rd_doc *doc, char *out, size_t cap);` |
| `DL_ERR_OVERFLOW` | function | `include/download.h:56` | `* DL_ERR_OVERFLOW (out left empty). url/content_disposition NULL => absent. */ dl_status dl_pick_name(const char...` |
| `DL_FALLBACK_NAME` | macro | `include/download.h:30` | `#define DL_FALLBACK_NAME` |
| `DL_MAX_BYTES` | macro | `include/download.h:31` | `#define DL_MAX_BYTES` |
| `DL_NAME_MAX` | macro | `include/download.h:29` | `#define DL_NAME_MAX` |
| `FREEDOM_DOWNLOAD_H` | macro | `include/download.h:2` | `#define FREEDOM_DOWNLOAD_H` |
| `basename` | function | `include/download.h:61` | `* sanitized basename (a name still containing '/' is rejected => DL_ERR_OVERFLOW, * so the path can never escape...` |
| `dl_should_download` | function | `include/download.h:43` | `int dl_should_download(const char *content_type, const char *content_disposition);` |
| `dl_status` | enum | `include/download.h:33` | `` |
| `literal` | function | `include/download.h:47` | `* a static string literal (never freed). */ const char *dl_ext_for_type(const char *content_type);` |
| `EK_MAX_BYTES` | macro | `include/exact_key.h:15` | `#define EK_MAX_BYTES` |
| `FREEDOM_EXACT_KEY_H` | macro | `include/exact_key.h:2` | `#define FREEDOM_EXACT_KEY_H` |
| `ek_equal` | function | `include/exact_key.h:34` | `int ek_equal(const ek_key *a, const ek_key *b);` |
| `ek_free` | function | `include/exact_key.h:40` | `void ek_free(ek_key *k);` |
| `ek_init` | function | `include/exact_key.h:24` | `void ek_init(ek_key *k);` |
| `ek_key` | struct | `include/exact_key.h:17` | `` |
| `ek_put` | function | `include/exact_key.h:31` | `void ek_put(ek_key *k, const void *p, size_t len);` |
| `ek_reset` | function | `include/exact_key.h:27` | `void ek_reset(ek_key *k);` |
| `ek_swap` | function | `include/exact_key.h:37` | `void ek_swap(ek_key *a, ek_key *b);` |
| `FBC_BASE_MAX` | macro | `include/fb_cmdline.h:17` | `#define FBC_BASE_MAX` |
| `FBC_ENTRY_MAX` | macro | `include/fb_cmdline.h:16` | `#define FBC_ENTRY_MAX` |
| `FBC_HIST_MAX` | macro | `include/fb_cmdline.h:15` | `#define FBC_HIST_MAX` |
| `FBC_LIST_NAMES` | macro | `include/fb_cmdline.h:18` | `#define FBC_LIST_NAMES` |
| `FREEDOM_FB_CMDLINE_H` | macro | `include/fb_cmdline.h:2` | `#define FREEDOM_FB_CMDLINE_H` |
| `fbc_complete_pick` | function | `include/fb_cmdline.h:51` | `size_t fbc_complete_pick(const char *names, const char *prefix, size_t plen, char *ins, size_t ins_cap, char *list...` |
| `fbc_complete_split` | function | `include/fb_cmdline.h:42` | `long fbc_complete_split(const char *text, size_t n, char *base, size_t cap, size_t *prefix_off);` |
| `fbc_filter` | enum | `include/fb_cmdline.h:54` | `` |
| `fbc_filter_label` | function | `include/fb_cmdline.h:64` | `const char *fbc_filter_label(int filter);` |
| `fbc_filter_next` | function | `include/fb_cmdline.h:63` | `int fbc_filter_next(int filter);` |
| `fbc_filter_passes` | function | `include/fb_cmdline.h:62` | `int fbc_filter_passes(int filter, int level);` |
| `fbc_history` | struct | `include/fb_cmdline.h:20` | `` |
| `fbc_history_free` | function | `include/fb_cmdline.h:28` | `void fbc_history_free(fbc_history *h);` |
| `fbc_history_init` | function | `include/fb_cmdline.h:27` | `void fbc_history_init(fbc_history *h);` |
| `fbc_history_next` | function | `include/fb_cmdline.h:38` | `const char *fbc_history_next(fbc_history *h);` |
| `fbc_history_prev` | function | `include/fb_cmdline.h:35` | `const char *fbc_history_prev(fbc_history *h, const char *cur, size_t curlen);` |
| `fbc_history_push` | function | `include/fb_cmdline.h:31` | `int fbc_history_push(fbc_history *h, const char *text, size_t len);` |
| `fbc_names_expr` | function | `include/fb_cmdline.h:46` | `size_t fbc_names_expr(const char *base, char *out, size_t cap);` |
| `FBP_EXPR_MAX` | macro | `include/fb_panes.h:31` | `#define FBP_EXPR_MAX` |
| `FBP_SELECTOR_MAX` | macro | `include/fb_panes.h:30` | `#define FBP_SELECTOR_MAX` |
| `FREEDOM_FB_PANES_H` | macro | `include/fb_panes.h:2` | `#define FREEDOM_FB_PANES_H` |
| `fbp_expr` | function | `include/fb_panes.h:57` | `size_t fbp_expr(int tab, const char *sel, size_t n, char *out, size_t cap);` |
| `fbp_is_pane` | function | `include/fb_panes.h:49` | `int fbp_is_pane(int tab);` |
| `fbp_js_quote` | function | `include/fb_panes.h:53` | `size_t fbp_js_quote(const char *s, size_t n, char *out, size_t cap);` |
| `fbp_tab` | enum | `include/fb_panes.h:17` | `` |
| `fbp_tab_at` | function | `include/fb_panes.h:46` | `int fbp_tab_at(double x, double cell_w, double pad_cells);` |
| `fbp_tab_from_name` | function | `include/fb_panes.h:37` | `int fbp_tab_from_name(const char *name);` |
| `fbp_tab_label` | function | `include/fb_panes.h:34` | `const char *fbp_tab_label(int tab);` |
| `fbp_tab_span` | function | `include/fb_panes.h:43` | `void fbp_tab_span(int tab, double cell_w, double pad_cells, double *x, double *w);` |
| `fbp_tab_wrap` | function | `include/fb_panes.h:40` | `int fbp_tab_wrap(int tab, int dir);` |
| `FREEDOM_FIND_TEXT_H` | macro | `include/find_text.h:8` | `#define FREEDOM_FIND_TEXT_H` |
| `FT_MATCH_MAX` | macro | `include/find_text.h:18` | `#define FT_MATCH_MAX` |
| `FT_QUERY_MAX` | macro | `include/find_text.h:17` | `#define FT_QUERY_MAX` |
| `end` | type_alias | `include/find_text.h:31` | `typedef struct ft_match { ft_pos start, end;` |
| `exist` | function | `include/find_text.h:42` | `* cap matches exist (truncated may be NULL). */ ft_status ft_search(const ft_piece *pieces, size_t n, const uint32_t...` |
| `find_text` | function | `include/find_text.h:2` | `* find_text (ft_) -- find in page over the rendered text (spec/find_text.md). * * Pure: no I/O, no global state...` |
| `ft_compile` | function | `include/find_text.h:39` | `size_t ft_compile(const char *q, size_t qlen, uint32_t *out, size_t cap);` |
| `ft_fold` | function | `include/find_text.h:35` | `uint32_t ft_fold(uint32_t cp);` |
| `ft_match` | struct | `include/find_text.h:31` | `` |
| `ft_piece` | struct | `include/find_text.h:24` | `` |
| `ft_pos` | struct | `include/find_text.h:30` | `` |
| `ft_span` | struct | `include/find_text.h:32` | `` |
| `ft_spans` | function | `include/find_text.h:48` | `size_t ft_spans(const ft_piece *pieces, size_t n, const ft_match *m, size_t nm, ft_span *out, size_t cap);` |
| `ft_status` | enum | `include/find_text.h:20` | `` |
| `ft_step` | function | `include/find_text.h:53` | `long ft_step(long cur, size_t n, int dir);` |
| `match` | type_alias | `include/find_text.h:32` | `typedef struct ft_span { size_t piece, start, end, match;` |
| `piece` | type_alias | `include/find_text.h:29` | `typedef struct ft_pos { size_t piece;` |
| `written` | function | `include/find_text.h:38` | `* number of code points written (<= cap, <= FT_QUERY_MAX);` |
| `FREEDOM_FLEX_LAYOUT_H` | macro | `include/flex_layout.h:2` | `#define FREEDOM_FLEX_LAYOUT_H` |
| `FX_AREA_MAX_CELLS` | macro | `include/flex_layout.h:164` | `#define FX_AREA_MAX_CELLS` |
| `FX_AREA_MAX_COLS` | macro | `include/flex_layout.h:163` | `#define FX_AREA_MAX_COLS` |
| `FX_AREA_MAX_ROWS` | macro | `include/flex_layout.h:162` | `#define FX_AREA_MAX_ROWS` |
| `FX_AREA_NAME_MAX` | macro | `include/flex_layout.h:165` | `#define FX_AREA_NAME_MAX` |
| `FX_ERR_NULL_ARG` | function | `include/flex_layout.h:264` | `* Returns FX_ERR_NULL_ARG (a required pointer NULL with n > 0), FX_ERR_RANGE * (negative h/avail, or n > FX_MAX_ITEMS);` |
| `FX_FLOAT_MIN_LINE` | macro | `include/flex_layout.h:244` | `#define FX_FLOAT_MIN_LINE` |
| `FX_GL_AUTO` | macro | `include/flex_layout.h:123` | `#define FX_GL_AUTO` |
| `FX_GL_LINE_MAX` | macro | `include/flex_layout.h:126` | `#define FX_GL_LINE_MAX` |
| `FX_GL_SPAN_BASE` | macro | `include/flex_layout.h:124` | `#define FX_GL_SPAN_BASE` |
| `FX_GL_SPAN_MAX` | macro | `include/flex_layout.h:125` | `#define FX_GL_SPAN_MAX` |
| `FX_GRID_COLS_MAX` | macro | `include/flex_layout.h:148` | `#define FX_GRID_COLS_MAX` |
| `FX_MAUTO_BOTTOM` | macro | `include/flex_layout.h:374` | `#define FX_MAUTO_BOTTOM` |
| `FX_MAUTO_TOP` | macro | `include/flex_layout.h:373` | `#define FX_MAUTO_TOP` |
| `FX_MAX_COLUMNS` | macro | `include/flex_layout.h:306` | `#define FX_MAX_COLUMNS` |
| `FX_MAX_ITEMS` | macro | `include/flex_layout.h:28` | `#define FX_MAX_ITEMS` |
| `basis` | type_alias | `include/flex_layout.h:40` | `typedef struct fx_item { double basis;` |
| `bottom` | type_alias | `include/flex_layout.h:250` | `typedef struct fx_float_rect { double top, bottom;` |
| `cols` | type_alias | `include/flex_layout.h:170` | `typedef struct fx_area_map { int rows, cols;` |
| `fx_area_map` | struct | `include/flex_layout.h:170` | `` |
| `fx_auto_min_size` | function | `include/flex_layout.h:301` | `double fx_auto_min_size(double min_content, double basis, double author_min, int scroll_container);` |
| `fx_autofill_count` | function | `include/flex_layout.h:145` | `size_t fx_autofill_count(double avail, double gap, double minw);` |
| `fx_cross_offset` | function | `include/flex_layout.h:390` | `double fx_cross_offset(double avail, double w, int align, int mauto_l, int mauto_r);` |
| `fx_float_rect` | struct | `include/flex_layout.h:250` | `` |
| `fx_grid_area_hash` | function | `include/flex_layout.h:179` | `unsigned fx_grid_area_hash(const char *name);` |
| `fx_grid_cell` | function | `include/flex_layout.h:78` | `void fx_grid_cell(size_t index, size_t ncols, size_t *row, size_t *col);` |
| `fx_grid_column_count` | function | `include/flex_layout.h:155` | `int fx_grid_column_count(int flow, int cols, int rows, size_t items);` |
| `fx_grid_line_parse` | function | `include/flex_layout.h:133` | `int fx_grid_line_parse(const char *v, int *start, int *end);` |
| `fx_grid_line_resolve` | function | `include/flex_layout.h:138` | `void fx_grid_line_resolve(int start, int end, int ntracks, int *pos0, int *span);` |
| `fx_hypothetical` | function | `include/flex_layout.h:49` | `double fx_hypothetical(double basis, double min, double max);` |
| `fx_item` | struct | `include/flex_layout.h:40` | `` |
| `fx_justify` | enum | `include/flex_layout.h:30` | `` |
| `fx_justify_name` | function | `include/flex_layout.h:357` | `const char *fx_justify_name(fx_justify j);` |
| `fx_result` | struct | `include/flex_layout.h:52` | `` |
| `fx_status` | enum | `include/flex_layout.h:57` | `` |
| `height` | function | `include/flex_layout.h:363` | `* used height (h_out);` |
| `it` | function | `include/flex_layout.h:380` | `* children that claim it (spec/flex_layout.md, tanda 44): proportionally to * grow[i] (x100) when any grows, else...` |
| `number` | function | `include/flex_layout.h:122` | `* line number (negative counts from the end). */ #define FX_GL_AUTO 0 #define FX_GL_SPAN_BASE (1 << 20) #define...` |
| `offset` | function | `include/flex_layout.h:197` | `* offset (from the content start, clamped to >= 0) to out_x[n]. The band does NOT wrap * (v1): an item that would...` |
| `out` | function | `include/flex_layout.h:66` | `* fx_result to out (caller-owned). n == 0 is a no-op (out may be NULL). */ fx_status fx_flex_line(const fx_item...` |
| `pos` | type_alias | `include/flex_layout.h:52` | `typedef struct fx_result { double pos;` |
| `required` | function | `include/flex_layout.h:210` | `* out_row is required (NULL with n > 0 yields FX_ERR_NULL_ARG);` |
| `shrunk` | function | `include/flex_layout.h:97` | `* shrunk (the grid overflows). minv NULL = all zero. Same errors otherwise. */ fx_status...` |
| `size` | function | `include/flex_layout.h:64` | `* content size (px);` |
| `space` | function | `include/flex_layout.h:270` | `* line order: positive free space (avail - sizes - gaps) is split equally among every * auto margin...` |
| `stored` | function | `include/flex_layout.h:234` | `* stored (a % width travels as per-mille: half a per-mille of its basis). An item * still fits a row when the...` |
| `widths` | function | `include/flex_layout.h:220` | `* the OUTER widths (width + ml + mr, clamped >= 0, so a negative margin narrows * the slot and a positive one widens...` |
| `win` | function | `include/flex_layout.h:388` | `* margins win (both = centre, left only = end);` |
| `F4_MAX_BOXES` | macro | `include/fmp4.h:18` | `#define F4_MAX_BOXES` |
| `F4_MAX_DEPTH` | macro | `include/fmp4.h:17` | `#define F4_MAX_DEPTH` |
| `F4_MAX_DIM` | macro | `include/fmp4.h:19` | `#define F4_MAX_DIM` |
| `F4_MAX_SEGMENT` | macro | `include/fmp4.h:22` | `#define F4_MAX_SEGMENT` |
| `F4_MAX_TIME_US` | macro | `include/fmp4.h:20` | `#define F4_MAX_TIME_US` |
| `F4_MAX_TRACKS` | macro | `include/fmp4.h:16` | `#define F4_MAX_TRACKS` |
| `FREEDOM_FMP4_H` | macro | `include/fmp4.h:2` | `#define FREEDOM_FMP4_H` |
| `default_dur` | type_alias | `include/fmp4.h:23` | `typedef struct f4_track { uint32_t id, timescale, default_dur;` |
| `f4_init` | struct | `include/fmp4.h:30` | `` |
| `f4_kind` | enum | `include/fmp4.h:37` | `` |
| `f4_seg` | struct | `include/fmp4.h:45` | `` |
| `f4_track` | struct | `include/fmp4.h:24` | `` |
| `len` | type_alias | `include/fmp4.h:44` | `typedef struct f4_seg { size_t len;` |
| `t` | type_alias | `include/fmp4.h:29` | `typedef struct f4_init { f4_track t[F4_MAX_TRACKS];` |
| `FM_BODY_MAX` | macro | `include/form.h:30` | `#define FM_BODY_MAX` |
| `FM_CONTENT_TYPE_URLENCODED` | variable | `include/form.h:68` | `extern const char FM_CONTENT_TYPE_URLENCODED[];` |
| `FM_MAX_FIELDS` | macro | `include/form.h:31` | `#define FM_MAX_FIELDS` |
| `FM_URL_MAX` | macro | `include/form.h:29` | `#define FM_URL_MAX` |
| `FREEDOM_FORM_H` | macro | `include/form.h:2` | `#define FREEDOM_FORM_H` |
| `fm_block_reason` | enum | `include/form.h:45` | `` |
| `fm_field` | struct | `include/form.h:37` | `` |
| `fm_kind` | enum | `include/form.h:39` | `` |
| `fm_method` | enum | `include/form.h:33` | `` |
| `fm_plan` | struct | `include/form.h:52` | `` |
| `fm_status` | enum | `include/form.h:61` | `` |
| `kind` | type_alias | `include/form.h:51` | `typedef struct fm_plan { fm_kind kind;` |
| `FBK_MAX_DEPTH` | macro | `include/frame_broker.h:17` | `#define FBK_MAX_DEPTH` |
| `FBK_MAX_FRAMES` | macro | `include/frame_broker.h:16` | `#define FBK_MAX_FRAMES` |
| `FBK_MAX_MSG` | macro | `include/frame_broker.h:18` | `#define FBK_MAX_MSG` |
| `FBK_MAX_SERIAL` | macro | `include/frame_broker.h:22` | `#define FBK_MAX_SERIAL` |
| `FBK_NAME_MAX` | macro | `include/frame_broker.h:21` | `#define FBK_NAME_MAX` |
| `FBK_ORIGIN_MAX` | macro | `include/frame_broker.h:19` | `#define FBK_ORIGIN_MAX` |
| `FBK_URL_MAX` | macro | `include/frame_broker.h:20` | `#define FBK_URL_MAX` |
| `FREEDOM_FRAME_BROKER_H` | macro | `include/frame_broker.h:2` | `#define FREEDOM_FRAME_BROKER_H` |
| `f` | type_alias | `include/frame_broker.h:40` | `typedef struct fbk_table { fbk_frame f[FBK_MAX_FRAMES];` |
| `fbk_add` | function | `include/frame_broker.h:52` | `int fbk_add(fbk_table *t, int parent, const char *url, int *out_id);` |
| `fbk_frame` | struct | `include/frame_broker.h:33` | `` |
| `fbk_init` | function | `include/frame_broker.h:48` | `int fbk_init(fbk_table *t, const char *top_url);` |
| `fbk_origin` | function | `include/frame_broker.h:65` | `const char *fbk_origin(const fbk_table *t, int id);` |
| `fbk_origin_of` | function | `include/frame_broker.h:45` | `int fbk_origin_of(const char *url, char *out, size_t cap);` |
| `fbk_rel` | enum | `include/frame_broker.h:24` | `` |
| `fbk_remove` | function | `include/frame_broker.h:58` | `void fbk_remove(fbk_table *t, int id);` |
| `fbk_set_url` | function | `include/frame_broker.h:55` | `int fbk_set_url(fbk_table *t, int id, const char *url);` |
| `fbk_table` | struct | `include/frame_broker.h:41` | `` |
| `fbk_verdict` | enum | `include/frame_broker.h:26` | `` |
| `it` | function | `include/frame_broker.h:61` | `* addresses any other live frame of the tree by it (parent.frames[name]). */ int fbk_serial(const fbk_table *t, int id);` |
| `to` | function | `include/frame_broker.h:69` | `* to (default port, path and query do not matter). An opaque receiver ("null") matches only "*". NULL => 0. Shared *...` |
| `used` | type_alias | `include/frame_broker.h:32` | `typedef struct fbk_frame { int used;` |
| `FREEDOM_FRAME_CLOCK_H` | macro | `include/frame_clock.h:2` | `#define FREEDOM_FRAME_CLOCK_H` |
| `active` | type_alias | `include/frame_clock.h:14` | `typedef struct fc_clock { int active;` |
| `fc_clock` | struct | `include/frame_clock.h:15` | `` |
| `fc_init` | function | `include/frame_clock.h:20` | `void fc_init(fc_clock *c);` |
| `fc_interval_ms` | function | `include/frame_clock.h:23` | `int fc_interval_ms(const fc_clock *c);` |
| `fc_needs_tick` | function | `include/frame_clock.h:22` | `int fc_needs_tick(const fc_clock *c);` |
| `fc_set_active` | function | `include/frame_clock.h:21` | `void fc_set_active(fc_clock *c, int active);` |
| `FH_MAX_DEPTH` | macro | `include/frame_host.h:20` | `#define FH_MAX_DEPTH` |
| `FH_POLL_MS` | macro | `include/frame_host.h:21` | `#define FH_POLL_MS` |
| `FREEDOM_FRAME_HOST_H` | macro | `include/frame_host.h:2` | `#define FREEDOM_FRAME_HOST_H` |
| `fb_buffer` | struct | `include/frame_host.h:141` | `` |
| `fh_apply_top` | function | `include/frame_host.h:66` | `void fh_apply_top(fh_host *h, const tab_page *page);` |
| `fh_console` | function | `include/frame_host.h:142` | `const struct fb_buffer *fh_console(const fh_host *h);` |
| `fh_count` | function | `include/frame_host.h:78` | `int fh_count(const fh_host *h);` |
| `fh_engine_at` | function | `include/frame_host.h:58` | `void *fh_engine_at(const fh_host *h, int i);` |
| `fh_frame_engine` | function | `include/frame_host.h:57` | `void *fh_frame_engine(const fh_host *h, const char *url);` |
| `fh_frame_uid` | function | `include/frame_host.h:101` | `uint32_t fh_frame_uid(const fh_host *h, const char *url);` |
| `fh_frame_video` | function | `include/frame_host.h:87` | `const char *fh_frame_video(const fh_host *h, const char *url);` |
| `fh_frame_view` | function | `include/frame_host.h:84` | `const pv_view *fh_frame_view(const fh_host *h, const char *url, tab **t_out);` |
| `fh_free` | function | `include/frame_host.h:62` | `void fh_free(fh_host *h);` |
| `fh_generation` | function | `include/frame_host.h:136` | `unsigned fh_generation(const fh_host *h);` |
| `fh_host` | type_alias | `include/frame_host.h:22` | `typedef struct fh_host fh_host;` |
| `fh_new` | function | `include/frame_host.h:31` | `fh_host *fh_new(const char *top_url, tab_fetch_fn fetch, void *fetch_ctx, fh_top_msg_fn top_msg, void *top_ctx);` |
| `fh_set_async` | function | `include/frame_host.h:37` | `void fh_set_async(fh_host *h, int on);` |
| `fh_set_extensions` | function | `include/frame_host.h:46` | `void fh_set_extensions(fh_host *h, const struct wxs_store *s);` |
| `fh_set_geometry` | function | `include/frame_host.h:75` | `int fh_set_geometry(fh_host *h, const char *url, const jg_table *g);` |
| `fh_set_media_decoder` | function | `include/frame_host.h:41` | `void fh_set_media_decoder(fh_host *h, tab_media_fn fn);` |
| `fh_set_media_engine` | function | `include/frame_host.h:53` | `void fh_set_media_engine(fh_host *h, fh_engine_open open, fh_engine_close close);` |
| `fh_set_port_hook` | function | `include/frame_host.h:133` | `void fh_set_port_hook(fh_host *h, fh_port_fn fn, void *ctx, uint32_t top_uid);` |
| `fh_set_window_hooks` | function | `include/frame_host.h:98` | `void fh_set_window_hooks(fh_host *h, fh_uid_fn uid, fh_win_fn sink, void *ctx);` |
| `fh_tick` | function | `include/frame_host.h:70` | `int fh_tick(fh_host *h, int elapsed_ms);` |
| `fh_window_click` | function | `include/frame_host.h:107` | `int fh_window_click(fh_host *h, uint32_t uid, dom_node_id node);` |
| `fh_window_click_at` | function | `include/frame_host.h:109` | `int fh_window_click_at(fh_host *h, uint32_t uid, dom_node_id node, int client_x, int client_y);` |
| `fh_window_event` | function | `include/frame_host.h:124` | `int fh_window_event(fh_host *h, uint32_t uid, int kind, int id, const char *data, size_t len);` |
| `fh_window_key` | function | `include/frame_host.h:120` | `int fh_window_key(fh_host *h, uint32_t uid, const char *key, int key_code, const char *text);` |
| `fh_window_mouse` | function | `include/frame_host.h:114` | `int fh_window_mouse(fh_host *h, uint32_t uid, dom_node_id node, const char *types, int client_x, int client_y, int...` |
| `fh_window_url` | function | `include/frame_host.h:104` | `const char *fh_window_url(const fh_host *h, uint32_t uid);` |
| `it` | function | `include/frame_host.h:81` | `* confined worker last built it (NULL when no live frame has that URL);` |
| `written` | function | `include/frame_host.h:128` | `* Returns the length written (0 = none). Without a hook every transferred port is dropped. */ typedef size_t...` |
| `wxs_store` | struct | `include/frame_host.h:45` | `` |
| `FB_MAX_ENTRIES` | macro | `include/freebug.h:56` | `#define FB_MAX_ENTRIES` |
| `FB_MAX_ENTRY_BYTES` | macro | `include/freebug.h:57` | `#define FB_MAX_ENTRY_BYTES` |
| `FB_MAX_FILE_BYTES` | macro | `include/freebug.h:62` | `#define FB_MAX_FILE_BYTES` |
| `FB_MAX_TOTAL_BYTES` | macro | `include/freebug.h:58` | `#define FB_MAX_TOTAL_BYTES` |
| `FREEDOM_FREEBUG_H` | macro | `include/freebug.h:2` | `#define FREEDOM_FREEBUG_H` |
| `copied` | function | `include/freebug.h:75` | `* copied (truncated to FB_MAX_FILE_BYTES);` |
| `fb_buffer` | struct | `include/freebug.h:46` | `` |
| `fb_buffer_at` | function | `include/freebug.h:92` | `const fb_entry *fb_buffer_at(const fb_buffer *b, size_t i);` |
| `fb_buffer_count` | function | `include/freebug.h:89` | `size_t fb_buffer_count(const fb_buffer *b);` |
| `fb_buffer_free` | function | `include/freebug.h:86` | `void fb_buffer_free(fb_buffer *b);` |
| `fb_buffer_init` | function | `include/freebug.h:65` | `void fb_buffer_init(fb_buffer *b);` |
| `fb_buffer_push_loc` | function | `include/freebug.h:78` | `int fb_buffer_push_loc(fb_buffer *b, int level, const char *text, size_t len, const char *file, int line, int col);` |
| `fb_buffer_reset` | function | `include/freebug.h:83` | `void fb_buffer_reset(fb_buffer *b);` |
| `fb_entry` | struct | `include/freebug.h:36` | `` |
| `fb_level` | enum | `include/freebug.h:24` | `` |
| `fb_level_name` | function | `include/freebug.h:96` | `const char *fb_level_name(int level);` |
| `level` | type_alias | `include/freebug.h:36` | `typedef struct fb_entry { int level;` |
| `truncated` | function | `include/freebug.h:69` | `* A message longer than FB_MAX_ENTRY_BYTES is stored truncated (not dropped). A * dropped push raises b->overflow...` |
| `FC_ANCHOR_HOLD_MS` | macro | `include/freedom_config.h:50` | `#define FC_ANCHOR_HOLD_MS` |
| `FC_CANVAS_MAX_LIVE` | macro | `include/freedom_config.h:182` | `#define FC_CANVAS_MAX_LIVE` |
| `FC_CANVAS_MAX_PIXELS` | macro | `include/freedom_config.h:180` | `#define FC_CANVAS_MAX_PIXELS` |
| `FC_CANVAS_TOTAL_BYTES` | macro | `include/freedom_config.h:181` | `#define FC_CANVAS_TOTAL_BYTES` |
| `FC_CANVAS_VIEW_BYTES` | macro | `include/freedom_config.h:183` | `#define FC_CANVAS_VIEW_BYTES` |
| `FC_FLEX_MEASURE_W` | macro | `include/freedom_config.h:88` | `#define FC_FLEX_MEASURE_W` |
| `FC_FLEX_MIN_MEASURE_W` | macro | `include/freedom_config.h:94` | `#define FC_FLEX_MIN_MEASURE_W` |
| `FC_FONT_CHAIN_MAX` | macro | `include/freedom_config.h:99` | `#define FC_FONT_CHAIN_MAX` |
| `FC_FONT_FALLBACK_PX` | macro | `include/freedom_config.h:109` | `#define FC_FONT_FALLBACK_PX` |
| `FC_FRAME_IMG_MEMO_BYTES` | macro | `include/freedom_config.h:185` | `#define FC_FRAME_IMG_MEMO_BYTES` |
| `FC_FRAME_IMG_MEMO_ENTRIES` | macro | `include/freedom_config.h:184` | `#define FC_FRAME_IMG_MEMO_ENTRIES` |
| `FC_GUI_STALL_LOG_MS` | macro | `include/freedom_config.h:35` | `#define FC_GUI_STALL_LOG_MS` |
| `FC_HEADLESS_VIEW_H` | macro | `include/freedom_config.h:57` | `#define FC_HEADLESS_VIEW_H` |
| `FC_IMG_THREADS` | macro | `include/freedom_config.h:37` | `#define FC_IMG_THREADS` |
| `FC_JS_FRAGMENT_DEPTH` | macro | `include/freedom_config.h:53` | `#define FC_JS_FRAGMENT_DEPTH` |
| `FC_JS_IMAGE_BYTES` | macro | `include/freedom_config.h:186` | `#define FC_JS_IMAGE_BYTES` |
| `FC_KEY_RESPONSE_MS` | macro | `include/freedom_config.h:40` | `#define FC_KEY_RESPONSE_MS` |
| `FC_LAZY_IMAGE_MARGIN_PX` | macro | `include/freedom_config.h:142` | `#define FC_LAZY_IMAGE_MARGIN_PX` |
| `FC_MASK_CACHE_BYTES` | macro | `include/freedom_config.h:138` | `#define FC_MASK_CACHE_BYTES` |
| `FC_MASK_CACHE_ENTRIES` | macro | `include/freedom_config.h:139` | `#define FC_MASK_CACHE_ENTRIES` |
| `FC_MAX_AUTHOR_CSS_BYTES` | macro | `include/freedom_config.h:121` | `#define FC_MAX_AUTHOR_CSS_BYTES` |
| `FC_MAX_BOXES` | macro | `include/freedom_config.h:104` | `#define FC_MAX_BOXES` |
| `FC_MONO_DEFAULT_PX` | macro | `include/freedom_config.h:26` | `#define FC_MONO_DEFAULT_PX` |
| `FC_NET_LOAD_SETTLE_MS` | macro | `include/freedom_config.h:155` | `#define FC_NET_LOAD_SETTLE_MS` |
| `FC_NET_POLL_MS` | macro | `include/freedom_config.h:156` | `#define FC_NET_POLL_MS` |
| `FC_NET_TICK_SETTLE_MS` | macro | `include/freedom_config.h:159` | `#define FC_NET_TICK_SETTLE_MS` |
| `FC_PNG_MARGIN` | macro | `include/freedom_config.h:77` | `#define FC_PNG_MARGIN` |
| `FC_PNG_MAX_H` | macro | `include/freedom_config.h:82` | `#define FC_PNG_MAX_H` |
| `FC_PNG_PAGE_W` | macro | `include/freedom_config.h:20` | `#define FC_PNG_PAGE_W` |
| `FC_PREVIEW_HOLD_MS` | macro | `include/freedom_config.h:44` | `#define FC_PREVIEW_HOLD_MS` |
| `FC_PREVIEW_SCRIPT_BYTES` | macro | `include/freedom_config.h:43` | `#define FC_PREVIEW_SCRIPT_BYTES` |
| `FC_SHC_MAX_QUERIES` | macro | `include/freedom_config.h:133` | `#define FC_SHC_MAX_QUERIES` |
| `FC_SHC_MAX_TEXT_BYTES` | macro | `include/freedom_config.h:127` | `#define FC_SHC_MAX_TEXT_BYTES` |
| `FC_SMOOTH_SCROLL_ANCHOR_MS` | macro | `include/freedom_config.h:47` | `#define FC_SMOOTH_SCROLL_ANCHOR_MS` |
| `FC_SMOOTH_SCROLL_FRAME_MS` | macro | `include/freedom_config.h:32` | `#define FC_SMOOTH_SCROLL_FRAME_MS` |
| `FC_SMOOTH_SCROLL_MS` | macro | `include/freedom_config.h:31` | `#define FC_SMOOTH_SCROLL_MS` |
| `FC_TABLE_TRACK_MAX_PX` | macro | `include/freedom_config.h:163` | `#define FC_TABLE_TRACK_MAX_PX` |
| `FC_TAB_OP_NET_BUDGET_MS` | macro | `include/freedom_config.h:148` | `#define FC_TAB_OP_NET_BUDGET_MS` |
| `FC_TRUSTED_JS_BUDGET_MS` | macro | `include/freedom_config.h:63` | `#define FC_TRUSTED_JS_BUDGET_MS` |
| `FC_TRUSTED_JS_HEAP_BYTES` | macro | `include/freedom_config.h:176` | `#define FC_TRUSTED_JS_HEAP_BYTES` |
| `FC_TRUSTED_TASK_BUDGET_MS` | macro | `include/freedom_config.h:69` | `#define FC_TRUSTED_TASK_BUDGET_MS` |
| `FC_UI_FONT_SIZE` | macro | `include/freedom_config.h:113` | `#define FC_UI_FONT_SIZE` |
| `FC_WASM_HEAP_BYTES` | macro | `include/freedom_config.h:177` | `#define FC_WASM_HEAP_BYTES` |
| `FC_WASM_INSN_PER_CALL` | macro | `include/freedom_config.h:169` | `#define FC_WASM_INSN_PER_CALL` |
| `FC_WASM_MAX_IMPORTS` | macro | `include/freedom_config.h:170` | `#define FC_WASM_MAX_IMPORTS` |
| `FC_WASM_MAX_MODULE_BYTES` | macro | `include/freedom_config.h:166` | `#define FC_WASM_MAX_MODULE_BYTES` |
| `FC_WASM_MAX_PAGES` | macro | `include/freedom_config.h:167` | `#define FC_WASM_MAX_PAGES` |
| `FC_WASM_STACK_BYTES` | macro | `include/freedom_config.h:168` | `#define FC_WASM_STACK_BYTES` |
| `FC_WEBEXT_TASK_BUDGET_MS` | macro | `include/freedom_config.h:73` | `#define FC_WEBEXT_TASK_BUDGET_MS` |
| `FC_WORKER_DATA_BYTES` | macro | `include/freedom_config.h:173` | `#define FC_WORKER_DATA_BYTES` |
| `FREEDOM_CONFIG_H` | macro | `include/freedom_config.h:14` | `#define FREEDOM_CONFIG_H` |
| `FREEDOM_GL_WIRE_H` | macro | `include/gl_wire.h:2` | `#define FREEDOM_GL_WIRE_H` |
| `GLW_FLAG_ALPHA` | macro | `include/gl_wire.h:144` | `#define GLW_FLAG_ALPHA` |
| `GLW_FLAG_DEPTH` | macro | `include/gl_wire.h:145` | `#define GLW_FLAG_DEPTH` |
| `GLW_FLAG_STENCIL` | macro | `include/gl_wire.h:146` | `#define GLW_FLAG_STENCIL` |
| `GLW_FLAG_WEBGL2` | macro | `include/gl_wire.h:143` | `#define GLW_FLAG_WEBGL2` |
| `GLW_HDR_BYTES` | macro | `include/gl_wire.h:142` | `#define GLW_HDR_BYTES` |
| `GLW_MAX_ARGS` | macro | `include/gl_wire.h:20` | `#define GLW_MAX_ARGS` |
| `GLW_MAX_ATTRIBS` | macro | `include/gl_wire.h:26` | `#define GLW_MAX_ATTRIBS` |
| `GLW_MAX_BUFFER` | macro | `include/gl_wire.h:25` | `#define GLW_MAX_BUFFER` |
| `GLW_MAX_CONTEXTS` | macro | `include/gl_wire.h:147` | `#define GLW_MAX_CONTEXTS` |
| `GLW_MAX_DIM` | macro | `include/gl_wire.h:22` | `#define GLW_MAX_DIM` |
| `GLW_MAX_DRAW` | macro | `include/gl_wire.h:29` | `#define GLW_MAX_DRAW` |
| `GLW_MAX_NAME` | macro | `include/gl_wire.h:24` | `#define GLW_MAX_NAME` |
| `GLW_MAX_OBJECTS` | macro | `include/gl_wire.h:21` | `#define GLW_MAX_OBJECTS` |
| `GLW_MAX_REPLY` | macro | `include/gl_wire.h:30` | `#define GLW_MAX_REPLY` |
| `GLW_MAX_SHADER` | macro | `include/gl_wire.h:23` | `#define GLW_MAX_SHADER` |
| `GLW_MAX_STREAM` | macro | `include/gl_wire.h:19` | `#define GLW_MAX_STREAM` |
| `GLW_MAX_UNIFORM` | macro | `include/gl_wire.h:28` | `#define GLW_MAX_UNIFORM` |
| `GLW_MAX_UNITS` | macro | `include/gl_wire.h:27` | `#define GLW_MAX_UNITS` |
| `flags` | type_alias | `include/gl_wire.h:148` | `typedef struct glw_hdr { uint32_t ctx, w, h, flags;` |
| `glw_cmd` | struct | `include/gl_wire.h:133` | `` |
| `glw_hdr` | struct | `include/gl_wire.h:149` | `` |
| `glw_image_bytes` | function | `include/gl_wire.h:171` | `size_t glw_image_bytes(uint32_t w, uint32_t h, uint32_t format, uint32_t type);` |
| `glw_is_query` | function | `include/gl_wire.h:177` | `int glw_is_query(uint16_t op);` |
| `glw_next` | function | `include/gl_wire.h:158` | `int glw_next(const uint8_t *buf, size_t len, size_t *pos, glw_cmd *out);` |
| `glw_op` | enum | `include/gl_wire.h:44` | `` |
| `glw_reply` | struct | `include/gl_wire.h:180` | `` |
| `glw_reply_next` | function | `include/gl_wire.h:181` | `int glw_reply_next(const uint8_t *buf, size_t len, size_t *pos, glw_reply *out);` |
| `glw_status` | enum | `include/gl_wire.h:32` | `` |
| `glw_ukind` | enum | `include/gl_wire.h:125` | `` |
| `glw_uniform_comps` | function | `include/gl_wire.h:174` | `uint32_t glw_uniform_comps(uint32_t kind);` |
| `glw_write_hdr` | function | `include/gl_wire.h:154` | `void glw_write_hdr(uint8_t out[GLW_HDR_BYTES], const glw_hdr *h);` |
| `op` | type_alias | `include/gl_wire.h:132` | `typedef struct glw_cmd { uint16_t op;` |
| `seq` | type_alias | `include/gl_wire.h:180` | `typedef struct glw_reply { uint32_t seq;` |
| `FREEDOM_GPU_PROC_H` | macro | `include/gpu_proc.h:2` | `#define FREEDOM_GPU_PROC_H` |
| `GPU_DEADLINE_MS` | macro | `include/gpu_proc.h:32` | `#define GPU_DEADLINE_MS` |
| `gpu_client` | type_alias | `include/gpu_proc.h:33` | `typedef struct gpu_client gpu_client;` |
| `gpu_client_free` | function | `include/gpu_proc.h:46` | `void gpu_client_free(gpu_client *g);` |
| `gpu_client_new` | function | `include/gpu_proc.h:38` | `gpu_client *gpu_client_new(const char *exe);` |
| `gpu_client_reset` | function | `include/gpu_proc.h:45` | `void gpu_client_reset(gpu_client *g);` |
| `gpu_exec` | type_alias | `include/gpu_proc.h:52` | `typedef struct gpu_exec gpu_exec;` |
| `gpu_exec_close` | function | `include/gpu_proc.h:58` | `void gpu_exec_close(gpu_exec *x);` |
| `gpu_exec_open` | function | `include/gpu_proc.h:54` | `gpu_exec *gpu_exec_open(void);` |
| `gpu_exec_run` | function | `include/gpu_proc.h:56` | `int gpu_exec_run(gpu_exec *x, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen, size_t *rcap);` |
| `gpu_proc_main` | function | `include/gpu_proc.h:49` | `void gpu_proc_main(int in_fd, int out_fd);` |
| `gpu_status` | enum | `include/gpu_proc.h:25` | `` |
| `FREEDOM_GROUP_INDEX_H` | macro | `include/group_index.h:2` | `#define FREEDOM_GROUP_INDEX_H` |
| `gi_build` | function | `include/group_index.h:20` | `size_t gi_build(const int *keys, size_t n, size_t nkeys, size_t *offs, size_t *items);` |
| `group_index` | function | `include/group_index.h:9` | `* group_index (gi_) -- stable group-by of n items by an integer key, in CSR form, so a * per-group pass visits only...` |
| `FREEDOM_HLS_H` | macro | `include/hls.h:2` | `#define FREEDOM_HLS_H` |
| `HLS_MAX_MIRRORS` | macro | `include/hls.h:83` | `#define HLS_MAX_MIRRORS` |
| `domain` | function | `include/hls.h:87` | `* domain (everything after the first label). Writes NUL-terminated into out and * returns the length, or 0 when...` |
| `hls_playlist` | struct | `include/hls.h:45` | `` |
| `hls_playlist_free` | function | `include/hls.h:74` | `void hls_playlist_free(hls_playlist *pl);` |
| `hls_segment` | struct | `include/hls.h:29` | `` |
| `hls_select_variant` | function | `include/hls.h:65` | `size_t hls_select_variant(const hls_playlist *pl, int max_w, int max_h);` |
| `hls_status` | enum | `include/hls.h:21` | `` |
| `hls_variant` | struct | `include/hls.h:36` | `` |
| `media` | function | `include/hls.h:77` | `* media (non-2xx status, HTML/text error body, empty). Recognises MPEG-TS (also * behind a fake image prefix, probed...` |
| `resolved` | function | `include/hls.h:68` | `* Writes the absolute URL into resolved (bounded by resolved_sz). Returns the * written length, or 0 on failure. */...` |
| `FREEDOM_HOST_CONF_H` | macro | `include/host_conf.h:2` | `#define FREEDOM_HOST_CONF_H` |
| `HCF_MAX_DIRS` | macro | `include/host_conf.h:15` | `#define HCF_MAX_DIRS` |
| `HCF_MAX_FILE_BYTES` | macro | `include/host_conf.h:18` | `#define HCF_MAX_FILE_BYTES` |
| `HCF_PATH_MAX` | macro | `include/host_conf.h:16` | `#define HCF_PATH_MAX` |
| `hcf_dirs` | struct | `include/host_conf.h:20` | `` |
| `hcf_load_allowlist` | function | `include/host_conf.h:46` | `hb_set *hcf_load_allowlist(const hcf_dirs *dirs, const char *fname);` |
| `hcf_load_filter` | function | `include/host_conf.h:42` | `hb_set *hcf_load_filter(const hcf_dirs *dirs);` |
| `hcf_search_dirs` | function | `include/host_conf.h:35` | `void hcf_search_dirs(const char *env, const char *home, const char *exe, hcf_dirs *out);` |
| `hcf_search_dirs_from_env` | function | `include/host_conf.h:38` | `void hcf_search_dirs_from_env(hcf_dirs *out);` |
| `hcf_shipped_dir` | function | `include/host_conf.h:29` | `int hcf_shipped_dir(const char *exe, char *out, size_t cap);` |
| `FREEDOM_HOSTBLOCK_H` | macro | `include/hostblock.h:2` | `#define FREEDOM_HOSTBLOCK_H` |
| `hb_count` | function | `include/hostblock.h:85` | `size_t hb_count(const hb_set *s, hb_list list);` |
| `hb_decision` | enum | `include/hostblock.h:37` | `` |
| `hb_free` | function | `include/hostblock.h:52` | `void hb_free(hb_set *s);` |
| `hb_is_allowlisted` | function | `include/hostblock.h:75` | `int hb_is_allowlisted(const hb_set *s, const char *host);` |
| `hb_list` | enum | `include/hostblock.h:32` | `` |
| `hb_new` | function | `include/hostblock.h:49` | `hb_set *hb_new(void);` |
| `hb_set` | type_alias | `include/hostblock.h:29` | `typedef struct hb_set hb_set;` |
| `hb_status` | enum | `include/hostblock.h:42` | `` |
| `walked` | function | `include/hostblock.h:65` | `* walked (the host, then without its first label, ...): any suffix on the allowlist * => HB_ALLOW (allow wins...` |
| `FREEDOM_HOSTEDIT_H` | macro | `include/hostedit.h:2` | `#define FREEDOM_HOSTEDIT_H` |
| `HE_MAX_HOST` | macro | `include/hostedit.h:32` | `#define HE_MAX_HOST` |
| `he_cdn_kind` | function | `include/hostedit.h:62` | `he_cdn_kind_t he_cdn_kind(const char *url);` |
| `he_cdn_kind_t` | enum | `include/hostedit.h:61` | `` |
| `he_status` | enum | `include/hostedit.h:24` | `` |
| `he_suggest` | function | `include/hostedit.h:55` | `int he_suggest(const char *text, const char *query, char results[][HE_MAX_HOST + 1], int max);` |
| `he_text_has_host` | function | `include/hostedit.h:46` | `int he_text_has_host(const char *text, const char *host);` |
| `FREEDOM_HTML_PARSE_H` | macro | `include/html_parse.h:2` | `#define FREEDOM_HTML_PARSE_H` |
| `HP_DEFAULT_MAX_BYTES` | macro | `include/html_parse.h:44` | `#define HP_DEFAULT_MAX_BYTES` |
| `HP_MAX_SCRIPTS` | macro | `include/html_parse.h:51` | `#define HP_MAX_SCRIPTS` |
| `HP_MAX_STYLESHEETS` | macro | `include/html_parse.h:123` | `#define HP_MAX_STYLESHEETS` |
| `NULL` | function | `include/html_parse.h:137` | `* NULL (with *out_count == 0) when there are none or on allocation failure. * Release with hp_free_stylesheets. */...` |
| `cfg` | function | `include/html_parse.h:60` | `* policy in cfg (cfg == NULL => secure defaults). No script is ever executed. * html == NULL or out == NULL =>...` |
| `dropped` | function | `include/html_parse.h:50` | `* dropped (not executed). */ #define HP_MAX_SCRIPTS ((size_t)4096) /* Returns a configuration with the secure...` |
| `hp_config` | struct | `include/html_parse.h:32` | `` |
| `hp_document` | type_alias | `include/html_parse.h:42` | `typedef struct hp_document hp_document;` |
| `hp_document_free` | function | `include/html_parse.h:148` | `void hp_document_free(hp_document *doc);` |
| `hp_document_root` | function | `include/html_parse.h:154` | `const void *hp_document_root(const hp_document *doc);` |
| `hp_element_count` | function | `include/html_parse.h:66` | `size_t hp_element_count(const hp_document *doc);` |
| `hp_event_handler_count` | function | `include/html_parse.h:68` | `size_t hp_event_handler_count(const hp_document *doc);` |
| `hp_extract_text` | function | `include/html_parse.h:72` | `char *hp_extract_text(const hp_document *doc, size_t *out_len);` |
| `hp_free` | function | `include/html_parse.h:145` | `void hp_free(char *buf);` |
| `hp_free_scripts` | function | `include/html_parse.h:119` | `void hp_free_scripts(hp_script *scripts, size_t count);` |
| `hp_free_stylesheets` | function | `include/html_parse.h:142` | `void hp_free_stylesheets(hp_stylesheet *sheets, size_t count);` |
| `hp_get_title` | function | `include/html_parse.h:73` | `char *hp_get_title(const hp_document *doc, size_t *out_len);` |
| `hp_line_of` | function | `include/html_parse.h:94` | `size_t hp_line_of(const char *html, size_t hlen, const char *needle, size_t nlen, size_t *from);` |
| `hp_script` | struct | `include/html_parse.h:79` | `` |
| `hp_script_count` | function | `include/html_parse.h:67` | `size_t hp_script_count(const hp_document *doc);` |
| `hp_status` | enum | `include/html_parse.h:22` | `` |
| `hp_stylesheet` | struct | `include/html_parse.h:127` | `` |
| `max_bytes` | type_alias | `include/html_parse.h:31` | `typedef struct hp_config { size_t max_bytes;` |
| `modules` | function | `include/html_parse.h:102` | `* ES modules (import/export cannot run as a classic script), and template blocks * (text/x-jquery-tmpl, text/html...` |
| `src` | function | `include/html_parse.h:98` | `* carry their raw src (a <script src> with an inline body lists ONLY the src -- * browser rule: when src is present...` |
| `FREEDOM_HTTP_CACHE_H` | macro | `include/http_cache.h:2` | `#define FREEDOM_HTTP_CACHE_H` |
| `HC_HEURISTIC_CAP` | macro | `include/http_cache.h:26` | `#define HC_HEURISTIC_CAP` |
| `HC_MAX_ENTRY` | macro | `include/http_cache.h:23` | `#define HC_MAX_ENTRY` |
| `HC_MAX_TOTAL` | macro | `include/http_cache.h:24` | `#define HC_MAX_TOTAL` |
| `HC_REDIRECT_TTL` | macro | `include/http_cache.h:25` | `#define HC_REDIRECT_TTL` |
| `HC_TYPE_MAX` | macro | `include/http_cache.h:22` | `#define HC_TYPE_MAX` |
| `HC_URL_MAX` | macro | `include/http_cache.h:21` | `#define HC_URL_MAX` |
| `HC_VAL_MAX` | macro | `include/http_cache.h:20` | `#define HC_VAL_MAX` |
| `by` | function | `include/http_cache.h:59` | `* something to reuse it by (validator, max-age or Expires). */ int hc_storable(long http_code, const hc_meta *m...` |
| `final_url` | type_alias | `include/http_cache.h:43` | `typedef struct hc_meta { char final_url[HC_URL_MAX];` |
| `hc_body_free` | function | `include/http_cache.h:78` | `void hc_body_free(uint8_t *body, size_t len);` |
| `hc_class` | enum | `include/http_cache.h:38` | `` |
| `hc_clear` | function | `include/http_cache.h:84` | `void hc_clear(hc_store *s);` |
| `hc_close` | function | `include/http_cache.h:72` | `void hc_close(hc_store *s);` |
| `hc_lifetime` | function | `include/http_cache.h:63` | `long hc_lifetime(const hc_meta *m);` |
| `hc_meta` | struct | `include/http_cache.h:44` | `` |
| `hc_parse_http_date` | function | `include/http_cache.h:56` | `time_t hc_parse_http_date(const char *s);` |
| `hc_status` | enum | `include/http_cache.h:28` | `` |
| `hc_store` | type_alias | `include/http_cache.h:66` | `typedef struct hc_store hc_store;` |
| `FREEDOM_IDENTITY_H` | macro | `include/identity.h:2` | `#define FREEDOM_IDENTITY_H` |
| `IDN_GEO_ACC_MAX` | macro | `include/identity.h:22` | `#define IDN_GEO_ACC_MAX` |
| `IDN_GEO_ACC_MIN` | macro | `include/identity.h:21` | `#define IDN_GEO_ACC_MIN` |
| `IDN_LANG_MAX` | macro | `include/identity.h:17` | `#define IDN_LANG_MAX` |
| `IDN_LANG_TAGS_MAX` | macro | `include/identity.h:18` | `#define IDN_LANG_TAGS_MAX` |
| `IDN_SERIAL_MAX` | macro | `include/identity.h:19` | `#define IDN_SERIAL_MAX` |
| `IDN_UA_MAX` | macro | `include/identity.h:16` | `#define IDN_UA_MAX` |
| `idn_accept_language` | function | `include/identity.h:62` | `size_t idn_accept_language(const idn_config *c, char *out, size_t cap);` |
| `idn_apply_query` | function | `include/identity.h:74` | `unsigned idn_apply_query(idn_config *c, const char *query);` |
| `idn_clear_geo` | function | `include/identity.h:58` | `void idn_clear_geo(idn_config *c);` |
| `idn_config` | struct | `include/identity.h:36` | `` |
| `idn_defaults` | function | `include/identity.h:49` | `void idn_defaults(idn_config *c);` |
| `idn_geo_mode` | enum | `include/identity.h:24` | `` |
| `idn_is_default` | function | `include/identity.h:52` | `int idn_is_default(const idn_config *c);` |
| `idn_parse` | function | `include/identity.h:71` | `void idn_parse(idn_config *c, const char *text);` |
| `idn_primary_language` | function | `include/identity.h:63` | `size_t idn_primary_language(const idn_config *c, char *out, size_t cap);` |
| `idn_serialize` | function | `include/identity.h:67` | `size_t idn_serialize(const idn_config *c, char *out, size_t cap);` |
| `idn_set_geo` | function | `include/identity.h:57` | `int idn_set_geo(idn_config *c, double lat, double lon, double accuracy_m);` |
| `idn_set_languages` | function | `include/identity.h:56` | `int idn_set_languages(idn_config *c, const char *list);` |
| `idn_set_user_agent` | function | `include/identity.h:55` | `int idn_set_user_agent(idn_config *c, const char *ua);` |
| `idn_user_agent` | function | `include/identity.h:61` | `const char *idn_user_agent(const idn_config *c);` |
| `user_agent` | type_alias | `include/identity.h:35` | `typedef struct idn_config { char user_agent[IDN_UA_MAX];` |
| `FREEDOM_IMAGE_DECODE_H` | macro | `include/image_decode.h:2` | `#define FREEDOM_IMAGE_DECODE_H` |
| `IMG_MAX_DIM` | macro | `include/image_decode.h:71` | `#define IMG_MAX_DIM` |
| `IMG_MAX_PIXELS` | macro | `include/image_decode.h:72` | `#define IMG_MAX_PIXELS` |
| `IMG_MAX_SCALE` | macro | `include/image_decode.h:67` | `#define IMG_MAX_SCALE` |
| `decode` | function | `include/image_decode.h:98` | `* the declared dimensions BEFORE the full decode (anti-bomb), decodes to RGB and * expands to BGRA. Rejects non-JPEG...` |
| `guards` | function | `include/image_decode.h:25` | `* guards (in-memory source only, longjmp error manager so a bad stream never * calls exit(), dimension caps before...` |
| `img_dimensions_ok` | function | `include/image_decode.h:84` | `int img_dimensions_ok(uint32_t w, uint32_t h);` |
| `img_format` | enum | `include/image_decode.h:33` | `` |
| `img_format_name` | function | `include/image_decode.h:130` | `const char *img_format_name(img_format f);` |
| `img_pixels` | struct | `include/image_decode.h:56` | `` |
| `img_pixels_free` | function | `include/image_decode.h:127` | `void img_pixels_free(img_pixels *p);` |
| `img_status` | enum | `include/image_decode.h:41` | `` |
| `inputs` | function | `include/image_decode.h:87` | `* Degenerate inputs (<= 0) yield (0,0). Pure. */ void img_fit(uint32_t iw, uint32_t ih, double box_w, double box_h...` |
| `width` | type_alias | `include/image_decode.h:56` | `typedef struct img_pixels { uint32_t width;` |
| `FREEDOM_IMAGE_LOADER_H` | macro | `include/image_loader.h:6` | `#define FREEDOM_IMAGE_LOADER_H` |
| `IL_MAX_PENDING` | macro | `include/image_loader.h:17` | `#define IL_MAX_PENDING` |
| `il_close` | function | `include/image_loader.h:37` | `void il_close(il_loader *l);` |
| `il_loader` | type_alias | `include/image_loader.h:18` | `typedef struct il_loader il_loader;` |
| `il_new` | function | `include/image_loader.h:30` | `il_loader *il_new(tab_fetch_fn fetch, void *fetch_ctx, void (*free_ctx)(void *), int write_fd);` |
| `il_request` | function | `include/image_loader.h:33` | `int il_request(il_loader *l, const char *href);` |
| `il_result` | struct | `include/image_loader.h:22` | `` |
| `il_result_free` | function | `include/image_loader.h:38` | `void il_result_free(il_result *r);` |
| `il_uid` | function | `include/image_loader.h:34` | `uint64_t il_uid(const il_loader *l);` |
| `uid` | type_alias | `include/image_loader.h:22` | `typedef struct il_result { uint64_t uid;` |
| `FREEDOM_IMG_MEMO_H` | macro | `include/img_memo.h:2` | `#define FREEDOM_IMG_MEMO_H` |
| `IMC_KEY_MAX` | macro | `include/img_memo.h:15` | `#define IMC_KEY_MAX` |
| `imc_bytes` | function | `include/img_memo.h:32` | `size_t imc_bytes(const imc_cache *c);` |
| `imc_cache` | type_alias | `include/img_memo.h:18` | `typedef struct imc_cache imc_cache;` |
| `imc_clear` | function | `include/img_memo.h:23` | `void imc_clear(imc_cache *c);` |
| `imc_count` | function | `include/img_memo.h:31` | `size_t imc_count(const imc_cache *c);` |
| `imc_free` | function | `include/img_memo.h:22` | `void imc_free(imc_cache *c);` |
| `imc_get` | function | `include/img_memo.h:26` | `void *imc_get(imc_cache *c, const char *key, int *w, int *h);` |
| `imc_new` | function | `include/img_memo.h:21` | `imc_cache *imc_new(size_t max_entries, size_t max_bytes, imc_free_fn free_fn);` |
| `imc_put` | function | `include/img_memo.h:29` | `int imc_put(imc_cache *c, const char *key, void *value, int w, int h, size_t bytes);` |
| `FREEDOM_IMPORT_MAP_H` | macro | `include/import_map.h:2` | `#define FREEDOM_IMPORT_MAP_H` |
| `IM_MAX_ENTRIES` | macro | `include/import_map.h:18` | `#define IM_MAX_ENTRIES` |
| `IM_MAX_SCOPES` | macro | `include/import_map.h:19` | `#define IM_MAX_SCOPES` |
| `IM_MAX_TEXT` | macro | `include/import_map.h:17` | `#define IM_MAX_TEXT` |

Next: [SYMBOLS_p7.md](SYMBOLS_p7.md)
