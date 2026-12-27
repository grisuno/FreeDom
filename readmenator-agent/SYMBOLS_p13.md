# Symbols (page 13 of 42)
Previous: [SYMBOLS_p12.md](SYMBOLS_p12.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `os_status` | enum | `include/os_sandbox.h:21` | `` |
| `os_violation` | enum | `include/os_sandbox.h:31` | `` |
| `rights` | function | `include/os_sandbox.h:142` | `* rights (read/write/execute/truncate/ioctl on a device). Irreversible. Must be called BEFORE os_harden * (it uses...` |
| `FREEDOM_PAGE_LOAD_H` | macro | `include/page_load.h:6` | `#define FREEDOM_PAGE_LOAD_H` |
| `caller` | type_alias | `include/page_load.h:26` | `typedef struct pgl_load { /* In. t is configured (grants, identity, cookies, viewport) by the caller;` |
| `new` | function | `include/page_load.h:60` | `* asks for nothing new (or on OOM). prev is untouched. */ pgl_fonts *pgl_fonts_more(const pgl_fonts *prev, const...` |
| `pgl_css` | struct | `include/page_load.h:17` | `` |
| `pgl_css_free` | function | `include/page_load.h:25` | `void pgl_css_free(pgl_css *c);` |
| `pgl_fonts` | type_alias | `include/page_load.h:52` | `typedef struct pgl_fonts pgl_fonts;` |
| `pgl_fonts_apply` | function | `include/page_load.h:64` | `int pgl_fonts_apply(pgl_fonts *f);` |
| `pgl_fonts_free` | function | `include/page_load.h:66` | `void pgl_fonts_free(pgl_fonts *f);` |
| `pgl_fonts_run` | function | `include/page_load.h:63` | `void pgl_fonts_run(pgl_fonts *f);` |
| `pgl_fonts_url` | function | `include/page_load.h:65` | `const char *pgl_fonts_url(const pgl_fonts *f);` |
| `pgl_load` | struct | `include/page_load.h:27` | `` |
| `pgl_run` | function | `include/page_load.h:49` | `void pgl_run(pgl_load *l);` |
| `scan` | function | `include/page_load.h:55` | `* there is nothing to scan (css and fetch_ctx are then released too). */ pgl_fonts *pgl_fonts_new(pgl_css *css...` |
| `FREEDOM_PAGE_MENU_H` | macro | `include/page_menu.h:6` | `#define FREEDOM_PAGE_MENU_H` |
| `PM_MAX_ROWS` | macro | `include/page_menu.h:12` | `#define PM_MAX_ROWS` |
| `PM_PAD` | macro | `include/page_menu.h:16` | `#define PM_PAD` |
| `PM_ROW_H` | macro | `include/page_menu.h:13` | `#define PM_ROW_H` |
| `PM_ROW_MIN_H` | macro | `include/page_menu.h:14` | `#define PM_ROW_MIN_H` |
| `PM_SEP_H` | macro | `include/page_menu.h:15` | `#define PM_SEP_H` |
| `action` | type_alias | `include/page_menu.h:40` | `typedef struct pm_row { pm_action action;` |
| `ext` | type_alias | `include/page_menu.h:39` | `typedef struct pm_ext { int ext;` |
| `image_fetchable` | type_alias | `include/page_menu.h:28` | `typedef struct pm_ctx { int link, link_fetchable, image, image_fetchable;` |
| `pm_action` | enum | `include/page_menu.h:18` | `` |
| `pm_box` | struct | `include/page_menu.h:50` | `` |
| `pm_build` | function | `include/page_menu.h:53` | `size_t pm_build(const pm_ctx *c, const pm_ext *x, size_t nx, double max_h, pm_row *out, size_t cap);` |
| `pm_ctx` | struct | `include/page_menu.h:28` | `` |
| `pm_ext` | struct | `include/page_menu.h:39` | `` |
| `pm_place` | function | `include/page_menu.h:56` | `void pm_place(double px, double py, double w, const pm_row *rows, size_t n, double bx, double by, double bw, double...` |
| `pm_row` | struct | `include/page_menu.h:41` | `` |
| `pm_row_at` | function | `include/page_menu.h:61` | `int pm_row_at(const pm_box *b, const pm_row *rows, size_t n, double x, double y);` |
| `pm_row_y` | function | `include/page_menu.h:60` | `double pm_row_y(const pm_box *b, const pm_row *rows, size_t n, size_t i);` |
| `pm_step` | function | `include/page_menu.h:63` | `int pm_step(const pm_row *rows, size_t n, int from, int dir);` |
| `pm_takes` | function | `include/page_menu.h:62` | `int pm_takes(const pm_row *r);` |
| `row_h` | type_alias | `include/page_menu.h:49` | `typedef struct pm_box { double x, y, w, h, row_h;` |
| `CSS_LEN_UNSET` | function | `include/page_view.h:674` | `* CSS_LEN_UNSET (unset) / CSS_LEN_AUTO. z_index is signed, or CSS_LEN_UNSET. v1 * paints only position:relative (an...` |
| `FREEDOM_PAGE_VIEW_H` | macro | `include/page_view.h:2` | `#define FREEDOM_PAGE_VIEW_H` |
| `PV_ADOPTED_MARK` | macro | `include/page_view.h:15` | `#define PV_ADOPTED_MARK` |
| `PV_BG_URL_MAX` | macro | `include/page_view.h:119` | `#define PV_BG_URL_MAX` |
| `PV_BR_ATOM_SPACE` | macro | `include/page_view.h:1435` | `#define PV_BR_ATOM_SPACE` |
| `PV_BR_CONT` | macro | `include/page_view.h:1429` | `#define PV_BR_CONT` |
| `PV_BR_EMPTY` | macro | `include/page_view.h:1428` | `#define PV_BR_EMPTY` |
| `PV_BR_FLOAT` | macro | `include/page_view.h:1431` | `#define PV_BR_FLOAT` |
| `PV_BSHADOW_LAYERS` | macro | `include/page_view.h:50` | `#define PV_BSHADOW_LAYERS` |
| `PV_CANVAS_DEF_H` | macro | `include/page_view.h:1541` | `#define PV_CANVAS_DEF_H` |
| `PV_CANVAS_DEF_W` | macro | `include/page_view.h:1540` | `#define PV_CANVAS_DEF_W` |
| `PV_CANVAS_SCHEME` | macro | `include/page_view.h:1539` | `#define PV_CANVAS_SCHEME` |
| `PV_CAPTION_BOTTOM` | macro | `include/page_view.h:62` | `#define PV_CAPTION_BOTTOM` |
| `PV_CAPTION_TOP` | macro | `include/page_view.h:61` | `#define PV_CAPTION_TOP` |
| `PV_CONT_DEPTH` | macro | `include/page_view.h:113` | `#define PV_CONT_DEPTH` |
| `PV_CQ_MAX` | macro | `include/page_view.h:1073` | `#define PV_CQ_MAX` |
| `PV_CTL_MAX` | macro | `include/page_view.h:518` | `#define PV_CTL_MAX` |
| `PV_FRAME_DEF_H` | macro | `include/page_view.h:1512` | `#define PV_FRAME_DEF_H` |
| `PV_FRAME_DEF_W` | macro | `include/page_view.h:1511` | `#define PV_FRAME_DEF_W` |
| `PV_FRAME_SCHEME` | macro | `include/page_view.h:1500` | `#define PV_FRAME_SCHEME` |
| `PV_GAP_WORD_SPACE` | macro | `include/page_view.h:889` | `#define PV_GAP_WORD_SPACE` |
| `PV_GRID_TRACKS` | macro | `include/page_view.h:99` | `#define PV_GRID_TRACKS` |
| `PV_IS_RAISE` | macro | `include/page_view.h:79` | `#define PV_IS_RAISE(v)` |
| `PV_ITEM_VA` | macro | `include/page_view.h:84` | `#define PV_ITEM_VA(kw)` |
| `PV_ITEM_VA_BASE` | macro | `include/page_view.h:83` | `#define PV_ITEM_VA_BASE` |
| `PV_ITEM_VA_OF` | macro | `include/page_view.h:85` | `#define PV_ITEM_VA_OF(a)` |
| `PV_LEN_AUTO` | macro | `include/page_view.h:95` | `#define PV_LEN_AUTO` |
| `PV_LEN_END` | macro | `include/page_view.h:96` | `#define PV_LEN_END` |
| `PV_LEN_UNSET` | macro | `include/page_view.h:94` | `#define PV_LEN_UNSET` |
| `PV_LINK_POLICY` | macro | `include/page_view.h:1525` | `#define PV_LINK_POLICY(href, image, rp)` |
| `PV_MASK_GEO_N` | macro | `include/page_view.h:120` | `#define PV_MASK_GEO_N` |
| `PV_MAUTO_BOTTOM` | macro | `include/page_view.h:90` | `#define PV_MAUTO_BOTTOM` |
| `PV_MAUTO_LEFT` | macro | `include/page_view.h:64` | `#define PV_MAUTO_LEFT` |
| `PV_MAUTO_RIGHT` | macro | `include/page_view.h:65` | `#define PV_MAUTO_RIGHT` |
| `PV_MAUTO_TOP` | macro | `include/page_view.h:89` | `#define PV_MAUTO_TOP` |
| `PV_MAX_CONTAINERS` | macro | `include/page_view.h:106` | `#define PV_MAX_CONTAINERS` |
| `PV_MAX_FLOATS` | macro | `include/page_view.h:108` | `#define PV_MAX_FLOATS` |
| `PV_MEDIA_AUDIO` | macro | `include/page_view.h:191` | `#define PV_MEDIA_AUDIO` |
| `PV_MEDIA_CONTROLS` | macro | `include/page_view.h:190` | `#define PV_MEDIA_CONTROLS` |
| `PV_MINW_MAX_CONTENT` | macro | `include/page_view.h:549` | `#define PV_MINW_MAX_CONTENT` |
| `PV_MINW_MIN_CONTENT` | macro | `include/page_view.h:548` | `#define PV_MINW_MIN_CONTENT` |
| `PV_PH_HIDDEN` | macro | `include/page_view.h:1466` | `#define PV_PH_HIDDEN` |
| `PV_PH_THEME` | macro | `include/page_view.h:1465` | `#define PV_PH_THEME` |
| `PV_RAISE` | macro | `include/page_view.h:78` | `#define PV_RAISE(tenths)` |
| `PV_RAISE_BASE` | macro | `include/page_view.h:76` | `#define PV_RAISE_BASE` |
| `PV_RAISE_MAX` | macro | `include/page_view.h:77` | `#define PV_RAISE_MAX` |
| `PV_RAISE_PX` | macro | `include/page_view.h:80` | `#define PV_RAISE_PX(v)` |
| `PV_STRUT_BLOCK` | macro | `include/page_view.h:192` | `#define PV_STRUT_BLOCK` |
| `PV_STRUT_OWN_FONT` | macro | `include/page_view.h:373` | `#define PV_STRUT_OWN_FONT` |
| `PV_SVG_H_IS_PCT` | macro | `include/page_view.h:1507` | `#define PV_SVG_H_IS_PCT(h)` |
| `PV_SVG_H_PCT_BASE` | macro | `include/page_view.h:1505` | `#define PV_SVG_H_PCT_BASE` |
| `PV_SVG_H_PCT_MAX` | macro | `include/page_view.h:1506` | `#define PV_SVG_H_PCT_MAX` |
| `PV_SVG_H_PCT_OF` | macro | `include/page_view.h:1508` | `#define PV_SVG_H_PCT_OF(h)` |
| `PV_TABLE_AUTO` | macro | `include/page_view.h:891` | `#define PV_TABLE_AUTO` |
| `PV_TABLE_FIXED` | macro | `include/page_view.h:892` | `#define PV_TABLE_FIXED` |
| `PV_UA_BODY_MARGIN` | macro | `include/page_view.h:1001` | `#define PV_UA_BODY_MARGIN` |
| `PV_UA_FIELD_BG` | macro | `include/page_view.h:1003` | `#define PV_UA_FIELD_BG` |
| `PV_UA_FLOW_ALL` | macro | `include/page_view.h:58` | `#define PV_UA_FLOW_ALL` |
| `PV_UA_FLOW_EM` | macro | `include/page_view.h:57` | `#define PV_UA_FLOW_EM` |
| `PV_UA_FLOW_LEFT` | macro | `include/page_view.h:55` | `#define PV_UA_FLOW_LEFT` |
| `PV_UA_FLOW_PAD` | macro | `include/page_view.h:54` | `#define PV_UA_FLOW_PAD` |
| `PV_UA_FLOW_RIGHT` | macro | `include/page_view.h:56` | `#define PV_UA_FLOW_RIGHT` |
| `PV_VALIGN_IS_LEN` | macro | `include/page_view.h:70` | `#define PV_VALIGN_IS_LEN(v)` |
| `PV_VALIGN_LEN` | macro | `include/page_view.h:69` | `#define PV_VALIGN_LEN(px)` |
| `PV_VALIGN_LEN_BASE` | macro | `include/page_view.h:67` | `#define PV_VALIGN_LEN_BASE` |
| `PV_VALIGN_LEN_MAX` | macro | `include/page_view.h:68` | `#define PV_VALIGN_LEN_MAX` |
| `PV_VALIGN_LINE_BOTTOM` | macro | `include/page_view.h:88` | `#define PV_VALIGN_LINE_BOTTOM` |
| `PV_VALIGN_LINE_TOP` | macro | `include/page_view.h:87` | `#define PV_VALIGN_LINE_TOP` |
| `PV_VALIGN_PX` | macro | `include/page_view.h:72` | `#define PV_VALIGN_PX(v)` |
| `PV_VIEWPORT` | macro | `include/page_view.h:1043` | `#define PV_VIEWPORT(w, h)` |
| `PV_VIEWPORT_H` | macro | `include/page_view.h:1046` | `#define PV_VIEWPORT_H(v)` |
| `PV_VIEWPORT_MAX` | macro | `include/page_view.h:1042` | `#define PV_VIEWPORT_MAX` |
| `PV_VIEWPORT_W` | macro | `include/page_view.h:1045` | `#define PV_VIEWPORT_W(v)` |
| `PV_W_MIN_CONTENT` | macro | `include/page_view.h:550` | `#define PV_W_MIN_CONTENT` |
| `ancestors` | function | `include/page_view.h:1304` | `* itself by walking its ancestors (css_visibility, 0 = unset). * * An explicit value on the run WINS over the box...` |
| `box` | function | `include/page_view.h:570` | `* middle of this box (HTML 15.3.13);` |
| `bx_display` | function | `include/page_view.h:296` | `* bx_display (flex/grid);` |
| `cause` | function | `include/page_view.h:1141` | `* cause (spec/css_drops.md). Builds no view and changes nothing -- it exists so * "what is this page's CSS losing?"...` |
| `container` | function | `include/page_view.h:295` | `* cont_id groups runs of one container (-1 = none);` |
| `declare` | function | `include/page_view.h:1006` | `* margin the author did not declare (px or %), 0 on a declared side (the body's * own box, or nothing for 0, owns...` |
| `default` | function | `include/page_view.h:1209` | `* structure is carried by default (not gated by caps.css). */ void pv_set_indent(pv_view *v, int indent);` |
| `form` | function | `include/page_view.h:1172` | `* form (-1 if none);` |
| `img_h` | function | `include/page_view.h:1504` | `* img_h (a px height, or -1 unset) is above the base. */ #define PV_SVG_H_PCT_BASE (-1000000) #define...` |
| `itself` | function | `include/page_view.h:434` | `* by itself (bx_width_cap2);` |
| `kind` | type_alias | `include/page_view.h:174` | `typedef struct pv_run { pv_kind kind;` |
| `node` | type_alias | `include/page_view.h:948` | `typedef struct pv_link_entry { dom_node_id node;` |
| `node` | type_alias | `include/page_view.h:1544` | `typedef struct pv_canvas { int32_t node;` |
| `nonzero` | function | `include/page_view.h:1018` | `* when nonzero (JS allowed for this page) the <noscript> subtree is suppressed. */ pv_status pv_build_ex(const...` |
| `order` | function | `include/page_view.h:360` | `* groups the runs of ONE floated element in document order (-1 = not in a float);` |
| `parent_id` | type_alias | `include/page_view.h:551` | `typedef struct pv_box_def { int parent_id;` |
| `parent_id` | type_alias | `include/page_view.h:893` | `typedef struct pv_cont_def { int parent_id;` |
| `policy` | function | `include/page_view.h:1033` | `* TRUSTED parent under full network policy (spec/tab.md §8) -- page_view stays * pure and never fetches. The...` |
| `pv_at` | function | `include/page_view.h:1489` | `const pv_run *pv_at(const pv_view *v, size_t i);` |
| `pv_box_at` | function | `include/page_view.h:1494` | `const pv_box_def *pv_box_at(const pv_view *v, size_t i);` |
| `pv_box_count` | function | `include/page_view.h:1493` | `size_t pv_box_count(const pv_view *v);` |
| `pv_box_def` | struct | `include/page_view.h:552` | `` |
| `pv_canvas` | struct | `include/page_view.h:1544` | `` |
| `pv_canvas_at` | function | `include/page_view.h:1555` | `const pv_canvas *pv_canvas_at(const pv_view *v, size_t i);` |
| `pv_canvas_clear` | function | `include/page_view.h:1556` | `void pv_canvas_clear(pv_view *v);` |
| `pv_canvas_count` | function | `include/page_view.h:1554` | `size_t pv_canvas_count(const pv_view *v);` |
| `pv_canvas_find` | function | `include/page_view.h:1553` | `const pv_canvas *pv_canvas_find(const pv_view *v, int32_t node);` |
| `pv_canvas_src_node` | function | `include/page_view.h:1558` | `int32_t pv_canvas_src_node(const char *src);` |
| `pv_computed` | type_alias | `include/page_view.h:1110` | `typedef struct pv_computed pv_computed;` |
| `pv_computed_free` | function | `include/page_view.h:1137` | `void pv_computed_free(pv_computed *pc);` |
| `pv_computed_get` | function | `include/page_view.h:1122` | `int pv_computed_get(pv_computed *pc, const void *native_el, css_style *st, double *font_px, int *inherited_color...` |
| `pv_computed_new` | function | `include/page_view.h:1111` | `pv_computed *pv_computed_new(const hp_document *doc, int prefers_dark, const char *extern_css, size_t extern_len...` |
| `pv_computed_new_cached` | function | `include/page_view.h:1114` | `pv_computed *pv_computed_new_cached(const hp_document *doc, int prefers_dark, const char *extern_css, size_t...` |
| `pv_computed_pseudo` | function | `include/page_view.h:1131` | `int pv_computed_pseudo(pv_computed *pc, const void *native_el, int which, css_style *st, double *font_px, int...` |
| `pv_computed_stamp` | function | `include/page_view.h:1135` | `void pv_computed_stamp(pv_computed *pc, uint64_t stamp);` |
| `pv_computed_var` | function | `include/page_view.h:1127` | `int pv_computed_var(pv_computed *pc, const void *native_el, const char *name, char *out, size_t cap);` |
| `pv_cont_at` | function | `include/page_view.h:1460` | `const pv_cont_def *pv_cont_at(const pv_view *v, size_t i);` |
| `pv_cont_count` | function | `include/page_view.h:1459` | `size_t pv_cont_count(const pv_view *v);` |
| `pv_cont_def` | struct | `include/page_view.h:893` | `` |
| `pv_count` | function | `include/page_view.h:1488` | `size_t pv_count(const pv_view *v);` |
| `pv_cq_src` | struct | `include/page_view.h:1074` | `` |
| `pv_form_method` | enum | `include/page_view.h:159` | `` |
| `pv_free` | function | `include/page_view.h:1485` | `void pv_free(pv_view *v);` |
| `pv_input_type` | enum | `include/page_view.h:138` | `` |
| `pv_kind` | enum | `include/page_view.h:122` | `` |
| `pv_link_entry` | struct | `include/page_view.h:948` | `` |
| `pv_links` | struct | `include/page_view.h:952` | `` |
| `pv_links_add` | function | `include/page_view.h:1517` | `int pv_links_add(pv_links *l, dom_node_id node, int32_t href);` |
| `pv_links_blank_add` | function | `include/page_view.h:1521` | `int pv_links_blank_add(pv_links *l, int32_t href);` |
| `pv_links_clear` | function | `include/page_view.h:1529` | `void pv_links_clear(pv_links *l);` |
| `pv_links_copy` | function | `include/page_view.h:1528` | `int pv_links_copy(pv_links *dst, const pv_links *src);` |
| `pv_links_find` | function | `include/page_view.h:1519` | `const char *pv_links_find(const pv_links *l, dom_node_id node);` |
| `pv_links_is_blank` | function | `include/page_view.h:1522` | `int pv_links_is_blank(const pv_links *l, const char *href);` |
| `pv_links_policy` | function | `include/page_view.h:1527` | `int pv_links_policy(const pv_links *l, int image, const char *href);` |
| `pv_links_policy_add` | function | `include/page_view.h:1526` | `int pv_links_policy_add(pv_links *l, int32_t word);` |
| `pv_motion_key` | macro | `include/page_view.h:998` | `#define pv_motion_key(node, after)` |
| `pv_new` | function | `include/page_view.h:1153` | `pv_view *pv_new(void);` |
| `pv_node_ids` | struct | `include/page_view.h:1094` | `` |
| `pv_placeholder_color` | function | `include/page_view.h:1478` | `int pv_placeholder_color(const css_style *ph);` |
| `pv_rebase` | function | `include/page_view.h:1535` | `void pv_rebase(pv_view *v, const char *base, pv_resolve_fn resolve, void *ctx);` |
| `pv_run` | struct | `include/page_view.h:174` | `` |
| `pv_set_bgcolor` | function | `include/page_view.h:1219` | `void pv_set_bgcolor(pv_view *v, int bg_rgb);` |
| `pv_set_block_id` | function | `include/page_view.h:1411` | `void pv_set_block_id(pv_view *v, int block_id);` |
| `pv_set_block_node` | function | `include/page_view.h:1425` | `void pv_set_block_node(pv_view *v, dom_node_id id);` |
| `pv_set_box` | function | `include/page_view.h:1390` | `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w, int box_center, int box_mt, int box_mb);` |
| `pv_set_box_maxw` | function | `include/page_view.h:1401` | `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct);` |
| `pv_set_box_pct` | function | `include/page_view.h:1396` | `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct, int box_mt_pct, int box_mb_pct);` |
| `pv_set_br_line` | function | `include/page_view.h:1439` | `void pv_set_br_line(pv_view *v, int br_line);` |
| `pv_set_color` | function | `include/page_view.h:1212` | `void pv_set_color(pv_view *v, int fg_rgb);` |
| `pv_set_cont_box` | function | `include/page_view.h:1350` | `void pv_set_cont_box(pv_view *v, int cont_box_id);` |
| `pv_set_cont_item` | function | `include/page_view.h:1366` | `void pv_set_cont_item(pv_view *v, int cont_item);` |
| `pv_set_emphasis` | function | `include/page_view.h:1204` | `void pv_set_emphasis(pv_view *v, int bold, int italic);` |
| `pv_set_flex` | function | `include/page_view.h:1359` | `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis, int flex_order, int flex_direction, int...` |
| `pv_set_flex_mauto` | function | `include/page_view.h:1362` | `void pv_set_flex_mauto(pv_view *v, int mauto);` |
| `pv_set_float` | function | `include/page_view.h:1380` | `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear, int float_ml, int float_ml_pct, int...` |
| `pv_set_float_w` | function | `include/page_view.h:1377` | `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box, int float_ow, int float_ow_pct, int...` |
| `pv_set_grad_text` | function | `include/page_view.h:1320` | `void pv_set_grad_text(pv_view *v, int n, int angle, const int *c4);` |
| `pv_set_grid` | function | `include/page_view.h:1351` | `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span);` |
| `pv_set_grid_area` | function | `include/page_view.h:1340` | `void pv_set_grid_area(pv_view *v, int row_start, int col_start);` |
| `pv_set_grid_rows` | function | `include/page_view.h:1341` | `void pv_set_grid_rows(pv_view *v, int grid_rows);` |
| `pv_set_input_checked` | function | `include/page_view.h:1464` | `void pv_set_input_checked(pv_view *v, int checked);` |
| `pv_set_input_extent` | function | `include/page_view.h:1468` | `void pv_set_input_extent(pv_view *v, int cols, int rows);` |
| `pv_set_input_placeholder` | function | `include/page_view.h:1469` | `void pv_set_input_placeholder(pv_view *v, int ph_color);` |
| `pv_set_input_select_opts` | function | `include/page_view.h:1482` | `void pv_set_input_select_opts(pv_view *v, const char *select_opts);` |
| `pv_set_justify_self` | function | `include/page_view.h:1422` | `void pv_set_justify_self(pv_view *v, int justify_self);` |
| `pv_set_node_id` | function | `include/page_view.h:1406` | `void pv_set_node_id(pv_view *v, dom_node_id node_id);` |
| `pv_set_oof` | function | `include/page_view.h:1419` | `void pv_set_oof(pv_view *v, int oof);` |
| `pv_set_own_box` | function | `include/page_view.h:1415` | `void pv_set_own_box(pv_view *v, int box_id);` |
| `pv_set_row_span` | function | `include/page_view.h:1336` | `void pv_set_row_span(pv_view *v, int row_span);` |
| `pv_set_text_ext` | function | `include/page_view.h:1314` | `void pv_set_text_ext(pv_view *v, const pv_text_ext *e);` |
| `pv_set_text_style` | function | `include/page_view.h:1228` | `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs, int line_scale, int text_decoration);` |
| `pv_set_ua_tag` | function | `include/page_view.h:1346` | `void pv_set_ua_tag(pv_view *v, int ua_tag);` |
| `pv_status` | enum | `include/page_view.h:40` | `` |
| `pv_svg_append_root_attrs` | function | `include/page_view.h:1475` | `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs, size_t *out_len);` |
| `pv_text_ext` | struct | `include/page_view.h:1244` | `` |
| `pv_text_ext_reset` | function | `include/page_view.h:1299` | `void pv_text_ext_reset(pv_text_ext *e);` |
| `pv_ua_control_def` | function | `include/page_view.h:1449` | `void pv_ua_control_def(pv_input_type type, dom_node_id node, pv_box_def *out);` |
| `pv_ua_flow_def` | function | `include/page_view.h:1451` | `void pv_ua_flow_def(int flow, dom_node_id node, pv_box_def *out);` |
| `pv_view` | struct | `include/page_view.h:963` | `` |
| `resolved` | function | `include/page_view.h:1025` | `* author CSS is still resolved (the presentation layer decides whether to apply it). * pv_build_ex is pv_build_full...` |
| `run` | function | `include/page_view.h:1323` | `* run (cont_id, the bx_display, the parsed gap/justify/cols, plus flex-wrap/ * row-gap/align-items). No-op on an...` |
| `scale` | function | `include/page_view.h:749` | `* scale(1)) and rotate in whole degrees (transform_rotate);` |
| `shc_cache` | struct | `include/page_view.h:1063` | `` |
| `tree` | function | `include/page_view.h:797` | `* box tree (a mask covers its whole subtree);` |
| `word_spacing` | type_alias | `include/page_view.h:1244` | `typedef struct pv_text_ext { int font_family, text_transform, letter_spacing, word_spacing;` |
| `FREEDOM_PDF_EXPORT_H` | macro | `include/pdf_export.h:2` | `#define FREEDOM_PDF_EXPORT_H` |
| `PE_EXT` | macro | `include/pdf_export.h:29` | `#define PE_EXT` |
| `PE_EXT_PNG` | macro | `include/pdf_export.h:30` | `#define PE_EXT_PNG` |
| `PE_FALLBACK_NAME` | macro | `include/pdf_export.h:31` | `#define PE_FALLBACK_NAME` |
| `PE_NAME_MAX` | macro | `include/pdf_export.h:28` | `#define PE_NAME_MAX` |
| `fallback` | function | `include/pdf_export.h:46` | `* fallback (PE_ERR_OVERFLOW, out left empty). title == NULL is treated as empty. * Does NOT append the extension...` |
| `literal` | function | `include/pdf_export.h:52` | `* trusted literal (e.g. PE_EXT / PE_EXT_PNG);` |
| `pe_paginate` | function | `include/pdf_export.h:70` | `size_t pe_paginate(const double *tops, const double *heights, size_t n, double page_h, int *out_page, double...` |
| `pe_status` | enum | `include/pdf_export.h:33` | `` |
| `trusted` | function | `include/pdf_export.h:51` | `* dir is trusted (chosen by the app from XDG/$HOME);` |
| `FREEDOM_PERF_TRACE_H` | macro | `include/perf_trace.h:2` | `#define FREEDOM_PERF_TRACE_H` |
| `PT_MAX_SAMPLES` | macro | `include/perf_trace.h:35` | `#define PT_MAX_SAMPLES` |
| `order` | enum | `include/perf_trace.h:74` | `` |
| `pt_count` | function | `include/perf_trace.h:60` | `size_t pt_count(const pt_trace *t, pt_stage stage);` |
| `pt_elapsed_us` | function | `include/perf_trace.h:53` | `uint64_t pt_elapsed_us(uint64_t start_us, uint64_t end_us);` |
| `pt_format` | function | `include/perf_trace.h:79` | `size_t pt_format(const pt_trace *t, char *buf, size_t cap);` |
| `pt_init` | function | `include/perf_trace.h:49` | `void pt_init(pt_trace *t);` |
| `pt_last_us` | function | `include/perf_trace.h:63` | `uint64_t pt_last_us(const pt_trace *t, pt_stage stage);` |
| `pt_max_us` | function | `include/perf_trace.h:67` | `uint64_t pt_max_us(const pt_trace *t, pt_stage stage);` |
| `pt_median_us` | function | `include/perf_trace.h:68` | `uint64_t pt_median_us(const pt_trace *t, pt_stage stage);` |
| `pt_min_us` | function | `include/perf_trace.h:66` | `uint64_t pt_min_us(const pt_trace *t, pt_stage stage);` |
| `pt_record` | function | `include/perf_trace.h:57` | `void pt_record(pt_trace *t, pt_stage stage, uint64_t elapsed_us);` |
| `pt_stage_name` | function | `include/perf_trace.h:72` | `const char *pt_stage_name(pt_stage stage);` |
| `pt_stage_stats` | struct | `include/perf_trace.h:37` | `` |
| `pt_trace` | struct | `include/perf_trace.h:44` | `` |
| `samples` | type_alias | `include/perf_trace.h:36` | `typedef struct pt_stage_stats { uint64_t samples[PT_MAX_SAMPLES];` |
| `stage` | type_alias | `include/perf_trace.h:43` | `typedef struct pt_trace { pt_stage_stats stage[PT_STAGE_COUNT];` |
| `FREEDOM_POPUP_LINK_H` | macro | `include/popup_link.h:2` | `#define FREEDOM_POPUP_LINK_H` |
| `PL_MAX_LINKS` | macro | `include/popup_link.h:17` | `#define PL_MAX_LINKS` |
| `PL_MAX_TOKEN` | macro | `include/popup_link.h:18` | `#define PL_MAX_TOKEN` |
| `PL_REL_MAX` | macro | `include/popup_link.h:19` | `#define PL_REL_MAX` |
| `dest` | type_alias | `include/popup_link.h:30` | `typedef struct pl_note { uint32_t dest;` |
| `e` | type_alias | `include/popup_link.h:26` | `typedef struct pl_table { pl_link_entry e[PL_MAX_LINKS];` |
| `opener` | type_alias | `include/popup_link.h:20` | `typedef struct pl_link_entry { uint32_t opener;` |
| `pl_gone` | function | `include/popup_link.h:51` | `size_t pl_gone(pl_table *t, uint32_t uid, pl_note *out, size_t cap);` |
| `pl_init` | function | `include/popup_link.h:32` | `void pl_init(pl_table *t);` |
| `pl_link` | function | `include/popup_link.h:36` | `int pl_link(pl_table *t, uint32_t opener_uid, uint32_t popup_uid, int token);` |
| `pl_link_entry` | struct | `include/popup_link.h:21` | `` |
| `pl_note` | struct | `include/popup_link.h:30` | `` |
| `pl_opener_of` | function | `include/popup_link.h:39` | `int pl_opener_of(const pl_table *t, uint32_t popup_uid, uint32_t *opener_uid, int *token);` |
| `pl_popup_of` | function | `include/popup_link.h:42` | `uint32_t pl_popup_of(const pl_table *t, uint32_t opener_uid, int token);` |
| `pl_route` | function | `include/popup_link.h:46` | `int pl_route(const pl_table *t, uint32_t from_uid, int id, uint32_t *dest_uid, char *rel, size_t cap);` |
| `pl_table` | struct | `include/popup_link.h:27` | `` |
| `FREEDOM_PQ_SEAL_H` | macro | `include/pq_seal.h:2` | `#define FREEDOM_PQ_SEAL_H` |
| `PQS_CT_LEN` | macro | `include/pq_seal.h:22` | `#define PQS_CT_LEN` |
| `PQS_MAGIC` | macro | `include/pq_seal.h:20` | `#define PQS_MAGIC` |
| `PQS_MAGIC_LEN` | macro | `include/pq_seal.h:21` | `#define PQS_MAGIC_LEN` |
| `pqs_buf_free` | function | `include/pq_seal.h:51` | `void pqs_buf_free(uint8_t *buf, size_t len);` |
| `pqs_free` | function | `include/pq_seal.h:41` | `void pqs_free(pqs_keys *k);` |
| `pqs_keys` | type_alias | `include/pq_seal.h:33` | `typedef struct pqs_keys pqs_keys;` |
| `pqs_status` | enum | `include/pq_seal.h:24` | `` |
| `FREEDOM_PREFETCH_H` | macro | `include/prefetch.h:2` | `#define FREEDOM_PREFETCH_H` |
| `PF_MAX_IMPORTS` | macro | `include/prefetch.h:55` | `#define PF_MAX_IMPORTS` |
| `PF_MAX_JOBS` | macro | `include/prefetch.h:54` | `#define PF_MAX_JOBS` |
| `PF_MAX_REFS` | macro | `include/prefetch.h:52` | `#define PF_MAX_REFS` |
| `PF_MAX_THREADS` | macro | `include/prefetch.h:53` | `#define PF_MAX_THREADS` |
| `PF_REFUSED` | macro | `include/prefetch.h:170` | `#define PF_REFUSED` |
| `PF_SPEC_MAX` | macro | `include/prefetch.h:56` | `#define PF_SPEC_MAX` |
| `fetch` | function | `include/prefetch.h:141` | `* claiming jobs and running fetch(ctx, "GET", url, ...). Returns 0 on success or * -1 when no thread could start...` |
| `inner` | type_alias | `include/prefetch.h:171` | `typedef struct pf_gated_fetch { pf_fetch_fn inner;` |
| `jobs` | type_alias | `include/prefetch.h:97` | `typedef struct pf_pool { pf_job jobs[PF_MAX_JOBS];` |
| `kind` | type_alias | `include/prefetch.h:45` | `typedef struct pf_ref { pf_kind kind;` |
| `pf_find_importmap` | function | `include/prefetch.h:124` | `int pf_find_importmap(const char *html, size_t len, size_t *start, size_t *n);` |
| `pf_gated_fetch` | struct | `include/prefetch.h:172` | `` |
| `pf_job` | struct | `include/prefetch.h:85` | `` |
| `pf_job_state` | enum | `include/prefetch.h:78` | `` |
| `pf_kind` | enum | `include/prefetch.h:37` | `` |
| `pf_list` | struct | `include/prefetch.h:58` | `` |
| `pf_list_free` | function | `include/prefetch.h:68` | `void pf_list_free(pf_list *l);` |
| `pf_pool` | struct | `include/prefetch.h:98` | `` |
| `pf_pool_add` | function | `include/prefetch.h:136` | `int pf_pool_add(pf_pool *p, const char *url);` |
| `pf_pool_finish` | function | `include/prefetch.h:160` | `void pf_pool_finish(pf_pool *p);` |
| `pf_pool_take` | function | `include/prefetch.h:154` | `int pf_pool_take(pf_pool *p, const char *url, int *rc, int *status, char **body, size_t *len, char **ctype);` |
| `pf_pooled_fetch` | function | `include/prefetch.h:178` | `int pf_pooled_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `pf_ref` | struct | `include/prefetch.h:45` | `` |
| `pf_scan` | function | `include/prefetch.h:67` | `int pf_scan(const char *html, size_t len, pf_list *out);` |
| `pool` | function | `include/prefetch.h:164` | `* whose URL is pooled is served from the pool (a failed prefetch propagates the * failure -- never refetched);` |
| `refs` | type_alias | `include/prefetch.h:57` | `typedef struct pf_list { pf_ref refs[PF_MAX_REFS];` |
| `specifiers` | function | `include/prefetch.h:119` | `* specifiers (each < PF_SPEC_MAX) into out[k] and returns how many. Pure. */ size_t pf_scan_imports(const char *js...` |
| `started` | function | `include/prefetch.h:130` | `* to fetch or no thread started (the caller fetches serially). */ int pf_pool_start_page(pf_pool *p, const char...` |
| `FREEDOM_PREFS_H` | macro | `include/prefs.h:2` | `#define FREEDOM_PREFS_H` |
| `PREFS_MAX_BOOKMARKS` | macro | `include/prefs.h:29` | `#define PREFS_MAX_BOOKMARKS` |
| `PREFS_MAX_HISTORY` | macro | `include/prefs.h:30` | `#define PREFS_MAX_HISTORY` |
| `PREFS_MAX_TEXT` | macro | `include/prefs.h:31` | `#define PREFS_MAX_TEXT` |
| `PREFS_MAX_TITLE` | macro | `include/prefs.h:28` | `#define PREFS_MAX_TITLE` |
| `PREFS_MAX_URL` | macro | `include/prefs.h:27` | `#define PREFS_MAX_URL` |
| `PREFS_PAGE_HISTORY` | macro | `include/prefs.h:34` | `#define PREFS_PAGE_HISTORY` |
| `PREFS_VERSION` | macro | `include/prefs.h:26` | `#define PREFS_VERSION` |
| `free` | function | `include/prefs.h:80` | `* free(). */ prefs_status prefs_format(const prefs_state *p, char **out, size_t *out_len);` |
| `prefs_bookmark_index` | function | `include/prefs.h:90` | `int prefs_bookmark_index(const prefs_state *p, const char *url);` |
| `prefs_bookmarks_clear` | function | `include/prefs.h:112` | `void prefs_bookmarks_clear(prefs_state *p);` |
| `prefs_entry` | struct | `include/prefs.h:45` | `` |
| `prefs_free` | function | `include/prefs.h:77` | `void prefs_free(prefs_state *p);` |
| `prefs_history_forget` | function | `include/prefs.h:105` | `void prefs_history_forget(prefs_state *p);` |
| `prefs_history_remove` | function | `include/prefs.h:109` | `void prefs_history_remove(prefs_state *p, size_t i);` |
| `prefs_init` | function | `include/prefs.h:74` | `void prefs_init(prefs_state *p);` |
| `prefs_state` | struct | `include/prefs.h:50` | `` |
| `prefs_status` | enum | `include/prefs.h:36` | `` |
| `prefs_suggest` | function | `include/prefs.h:120` | `int prefs_suggest(const prefs_state *p, const prefs_entry *marks, size_t n_marks, const char *query, char *out...` |
| `theme_mode` | type_alias | `include/prefs.h:49` | `typedef struct prefs_state { int theme_mode;` |
| `FREEDOM_PRES_HINTS_H` | macro | `include/pres_hints.h:8` | `#define FREEDOM_PRES_HINTS_H` |
| `PH_ATTR_MAX` | macro | `include/pres_hints.h:17` | `#define PH_ATTR_MAX` |
| `PH_CENTERED` | macro | `include/pres_hints.h:26` | `#define PH_CENTERED` |
| `PH_DIM_MAX_PX` | macro | `include/pres_hints.h:18` | `#define PH_DIM_MAX_PX` |
| `PH_FRAME_COLOR` | macro | `include/pres_hints.h:54` | `#define PH_FRAME_COLOR` |
| `PH_QUIRKS` | macro | `include/pres_hints.h:27` | `#define PH_QUIRKS` |
| `ph_apply` | function | `include/pres_hints.h:37` | `void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs);` |
| `ph_cell_padding` | function | `include/pres_hints.h:51` | `void ph_cell_padding(int cellpad, css_style *cs);` |
| `ph_frame` | function | `include/pres_hints.h:62` | `void ph_frame(int width, int style, int color, css_style *cs);` |
| `ph_parse_dimension` | function | `include/pres_hints.h:24` | `int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille);` |
| `ph_parse_nonneg` | function | `include/pres_hints.h:40` | `int ph_parse_nonneg(const char *s, size_t len, int *out);` |
| `ph_parse_valign` | function | `include/pres_hints.h:44` | `int ph_parse_valign(const char *s, size_t len);` |
| `ph_row_box` | function | `include/pres_hints.h:65` | `void ph_row_box(css_style *cs);` |
| `ph_table_border` | function | `include/pres_hints.h:58` | `int ph_table_border(ph_attr_fn get, void *ctx, int *color);` |
| `ph_table_cellpadding` | function | `include/pres_hints.h:47` | `int ph_table_cellpadding(ph_attr_fn get, void *ctx);` |
| `ph_top` | enum | `include/pres_hints.h:32` | `` |
| `ph_top_layer` | function | `include/pres_hints.h:35` | `void ph_top_layer(css_style *cs, ph_top kind, int em, const css_style *backdrop);` |
| `FREEDOM_PROFILE_H` | macro | `include/profile.h:2` | `#define FREEDOM_PROFILE_H` |
| `PROFILE_KEY_FILE` | macro | `include/profile.h:32` | `#define PROFILE_KEY_FILE` |
| `PROFILE_PREFS_FILE` | macro | `include/profile.h:35` | `#define PROFILE_PREFS_FILE` |
| `PROFILE_PW_MAX` | macro | `include/profile.h:34` | `#define PROFILE_PW_MAX` |
| `PROFILE_PW_MIN` | macro | `include/profile.h:33` | `#define PROFILE_PW_MIN` |
| `absent` | function | `include/profile.h:58` | `* the keyfile when absent (0600, atomic write);` |
| `closed` | function | `include/profile.h:59` | `* wrong size fails closed (PROFILE_ERR_KEY, never overwritten). Derives the * AEAD key (Argon2id, per-device salt)...` |
| `dir` | type_alias | `include/profile.h:49` | `typedef struct profile_ctx { char dir[1024];` |
| `profile_close` | function | `include/profile.h:95` | `void profile_close(profile_ctx *ctx);` |
| `profile_ctx` | struct | `include/profile.h:50` | `` |
| `profile_has_password` | function | `include/profile.h:65` | `int profile_has_password(const char *dir);` |
| `profile_status` | enum | `include/profile.h:37` | `` |
| `profile_suspend` | function | `include/profile.h:73` | `int profile_suspend(profile_ctx *ctx);` |
| `FREEDOM_PSL_DATA_H` | macro | `include/psl_data.h:2` | `#define FREEDOM_PSL_DATA_H` |
| `psl_exceptions` | variable | `include/psl_data.h:25` | `extern const char *const psl_exceptions[];` |
| `psl_exceptions_n` | variable | `include/psl_data.h:26` | `extern const size_t psl_exceptions_n;` |
| `psl_rules` | variable | `include/psl_data.h:21` | `extern const char *const psl_rules[];` |
| `psl_rules_n` | variable | `include/psl_data.h:22` | `extern const size_t psl_rules_n;` |
| `psl_wildcards` | variable | `include/psl_data.h:23` | `extern const char *const psl_wildcards[];` |
| `psl_wildcards_n` | variable | `include/psl_data.h:24` | `extern const size_t psl_wildcards_n;` |
| `FREEDOM_RENDER_DOC_H` | macro | `include/render_doc.h:2` | `#define FREEDOM_RENDER_DOC_H` |
| `IMG_FAIL_OK` | function | `include/render_doc.h:404` | `* IMG_FAIL_OK (not a failure) or the reason is unknown. */ const char *rd_image_fail_label(img_fail_reason reason);` |
| `RD_IMAGE` | function | `include/render_doc.h:60` | `* RD_IMAGE (image src) and RD_INPUT (the owning form's action);` |
| `RD_UA_CONTROL_FONT` | macro | `include/render_doc.h:66` | `#define RD_UA_CONTROL_FONT` |
| `RD_UA_CONTROL_INK` | macro | `include/render_doc.h:67` | `#define RD_UA_CONTROL_INK` |
| `decision` | function | `include/render_doc.h:398` | `* decision (e.g. "image (allowed)" / "image blocked: tracking pixel"). Never * NULL. */ const char...` |
| `default` | function | `include/render_doc.h:165` | `* default (layout is structure, not author styling, and leaks nothing to the * network) so the presentation layer...` |
| `form` | function | `include/render_doc.h:64` | `* form (-1 = none);` |
| `img_fail_reason` | enum | `include/render_doc.h:35` | `` |
| `kind` | type_alias | `include/render_doc.h:68` | `typedef struct rd_block { rd_kind kind;` |
| `list` | function | `include/render_doc.h:19` | `* inert display list (page_view) and the presentation orchestrator (the GUI and * the --headless writer). It decides...` |
| `rd_at` | function | `include/render_doc.h:349` | `const rd_block *rd_at(const rd_doc *d, size_t i);` |
| `rd_block` | struct | `include/render_doc.h:69` | `` |
| `rd_block_heading_level` | function | `include/render_doc.h:395` | `int rd_block_heading_level(const rd_block *b);` |
| `rd_block_tag` | function | `include/render_doc.h:388` | `const char *rd_block_tag(const rd_block *b);` |
| `rd_box_at` | function | `include/render_doc.h:366` | `const pv_box_def *rd_box_at(const rd_doc *d, size_t i);` |
| `rd_box_count` | function | `include/render_doc.h:365` | `size_t rd_box_count(const rd_doc *d);` |
| `rd_canvas_find` | function | `include/render_doc.h:364` | `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href);` |
| `rd_cont_at` | function | `include/render_doc.h:376` | `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i);` |
| `rd_cont_count` | function | `include/render_doc.h:375` | `size_t rd_cont_count(const rd_doc *d);` |
| `rd_count` | function | `include/render_doc.h:348` | `size_t rd_count(const rd_doc *d);` |
| `rd_doc` | struct | `include/render_doc.h:285` | `` |
| `rd_free` | function | `include/render_doc.h:345` | `void rd_free(rd_doc *d);` |
| `rd_image_rpolicy` | function | `include/render_doc.h:358` | `int rd_image_rpolicy(const rd_doc *d, const char *url);` |
| `rd_image_url` | function | `include/render_doc.h:363` | `const char *rd_image_url(const rd_doc *d, const char *url);` |
| `rd_input_invisible` | function | `include/render_doc.h:414` | `int rd_input_invisible(int input_type);` |
| `rd_input_label` | function | `include/render_doc.h:409` | `const char *rd_input_label(int input_type);` |
| `rd_kind` | enum | `include/render_doc.h:43` | `` |
| `rd_kind_name` | function | `include/render_doc.h:380` | `const char *rd_kind_name(rd_kind k);` |
| `rd_link_blank` | function | `include/render_doc.h:356` | `int rd_link_blank(const rd_doc *d, const char *href);` |
| `rd_link_of` | function | `include/render_doc.h:354` | `const char *rd_link_of(const rd_doc *d, dom_node_id node);` |
| `rd_link_rpolicy` | function | `include/render_doc.h:359` | `int rd_link_rpolicy(const rd_doc *d, const char *href);` |
| `rd_motion` | function | `include/render_doc.h:368` | `const cmo_table *rd_motion(const rd_doc *d);` |
| `rd_motion_show` | function | `include/render_doc.h:371` | `void rd_motion_show(rd_doc *d, const mo_state *s);` |
| `rd_status` | enum | `include/render_doc.h:326` | `` |
| `rdp_images_warning` | function | `include/render_doc.h:335` | `* rdp_images_warning() is prepended so the user is always told. Each image * becomes an RD_IMAGE block whose...` |
| `to` | function | `include/render_doc.h:271` | `* belongs to (-1 = none);` |
| `FREEDOM_RENDER_POLICY_H` | macro | `include/render_policy.h:2` | `#define FREEDOM_RENDER_POLICY_H` |
| `RDP_TRACKER_MAX_DIM` | macro | `include/render_policy.h:27` | `#define RDP_TRACKER_MAX_DIM` |
| `images` | type_alias | `include/render_policy.h:32` | `typedef struct rdp_caps { bool images;` |
| `rdp_caps` | struct | `include/render_policy.h:32` | `` |
| `rdp_images_warning` | function | `include/render_policy.h:69` | `const char *rdp_images_warning(void);` |
| `rdp_img_decision` | enum | `include/render_policy.h:39` | `` |
| `rdp_img_reason` | function | `include/render_policy.h:66` | `const char *rdp_img_reason(rdp_img_decision d);` |
| `rdp_is_tracking_pixel` | function | `include/render_policy.h:53` | `int rdp_is_tracking_pixel(int w, int h);` |
| `size` | function | `include/render_policy.h:56` | `* announced size (e.g. <img width height>);` |
| `FREEDOM_RENDERER_H` | macro | `include/renderer.h:2` | `#define FREEDOM_RENDERER_H` |
| `RD_MAX_FIELD` | macro | `include/renderer.h:38` | `#define RD_MAX_FIELD` |
| `RD_MAX_INPUT` | macro | `include/renderer.h:37` | `#define RD_MAX_INPUT` |
| `rd_result` | struct | `include/renderer.h:29` | `` |
| `rd_result_free` | function | `include/renderer.h:46` | `void rd_result_free(rd_result *out);` |
| `rd_status` | enum | `include/renderer.h:20` | `` |
| `status` | type_alias | `include/renderer.h:28` | `typedef struct rd_result { rd_status status;` |
| `FREEDOM_REQ_META_H` | macro | `include/req_meta.h:4` | `#define FREEDOM_REQ_META_H` |
| `RQM_NONCE_MAX` | macro | `include/req_meta.h:85` | `#define RQM_NONCE_MAX` |
| `RQM_ORIGIN_MAX` | macro | `include/req_meta.h:18` | `#define RQM_ORIGIN_MAX` |
| `RQM_REFERER_MAX` | macro | `include/req_meta.h:17` | `#define RQM_REFERER_MAX` |
| `RQM_RP_DEFAULT` | macro | `include/req_meta.h:46` | `#define RQM_RP_DEFAULT` |
| `RQM_RP_SCAN_MAX` | macro | `include/req_meta.h:47` | `#define RQM_RP_SCAN_MAX` |
| `is` | function | `include/req_meta.h:37` | `* origin where it is (a trusted page). */ int rqm_referer(const char *initiator, const char *target, int share, char...` |
| `lines` | function | `include/req_meta.h:62` | `* with those header lines (NULL: a remembered redirect). The next hop goes in the name of what was said to * this...` |
| `rqm_accept` | function | `include/req_meta.h:22` | `const char *rqm_accept(rqm_dest d);` |
| `rqm_ask` | struct | `include/req_meta.h:86` | `` |
| `rqm_ask_free` | function | `include/req_meta.h:109` | `void rqm_ask_free(rqm_ask *a);` |
| `rqm_ask_line` | function | `include/req_meta.h:102` | `const char *rqm_ask_line(rqm_dest d, const char *nonce, int inserted, int own_rp, char out[RQM_NONCE_MAX + 16]);` |
| `rqm_ask_own` | function | `include/req_meta.h:108` | `int rqm_ask_own(rqm_ask *out, const rqm_ask *a);` |
| `rqm_ask_rpolicy` | function | `include/req_meta.h:104` | `int rqm_ask_rpolicy(const rqm_ask *a, int document);` |
| `rqm_dest_line` | function | `include/req_meta.h:80` | `const char *rqm_dest_line(rqm_dest d);` |
| `rqm_dest_token` | function | `include/req_meta.h:23` | `const char *rqm_dest_token(rqm_dest d);` |
| `rqm_is_navigation` | function | `include/req_meta.h:26` | `int rqm_is_navigation(rqm_dest d);` |
| `rqm_mode` | function | `include/req_meta.h:24` | `const char *rqm_mode(rqm_dest d);` |
| `rqm_origin` | function | `include/req_meta.h:72` | `int rqm_origin(const char *initiator, const char *target, rqm_dest d, const char *method, int share, char *out...` |
| `rqm_origin_of` | function | `include/req_meta.h:34` | `int rqm_origin_of(const char *url, char *out, size_t cap);` |
| `rqm_priority` | function | `include/req_meta.h:25` | `const char *rqm_priority(rqm_dest d);` |
| `rqm_referer_policy` | function | `include/req_meta.h:51` | `int rqm_referer_policy(const char *initiator, const char *target, int share, rqm_rpolicy p, char *out, size_t cap);` |
| `rqm_site_token` | function | `include/req_meta.h:30` | `const char *rqm_site_token(rqm_site s);` |
| `rqm_take_ask` | function | `include/req_meta.h:100` | `const char *rqm_take_ask(const char *block, rqm_ask *a);` |
| `rqm_take_dest` | function | `include/req_meta.h:78` | `const char *rqm_take_dest(const char *block, rqm_dest *d);` |
| `FREEDOM_REQUEST_POLICY_H` | macro | `include/request_policy.h:2` | `#define FREEDOM_REQUEST_POLICY_H` |
| `RP_HDR_MAX_BYTES` | macro | `include/request_policy.h:44` | `#define RP_HDR_MAX_BYTES` |
| `RP_HDR_MAX_COUNT` | macro | `include/request_policy.h:43` | `#define RP_HDR_MAX_COUNT` |
| `RP_HDR_NAME_MAX` | macro | `include/request_policy.h:45` | `#define RP_HDR_NAME_MAX` |
| `RP_HDR_VALUE_MAX` | macro | `include/request_policy.h:46` | `#define RP_HDR_VALUE_MAX` |
| `RP_METHOD_MAX` | macro | `include/request_policy.h:64` | `#define RP_METHOD_MAX` |
| `rp_decision` | enum | `include/request_policy.h:21` | `` |
| `rp_headers_drop` | function | `include/request_policy.h:60` | `void rp_headers_drop(char *lines, const char *name);` |
| `rp_headers_have` | function | `include/request_policy.h:73` | `static inline int rp_headers_have(const char *lines, const char *name)` |
| `rp_host_of` | function | `include/request_policy.h:30` | `int rp_host_of(const char *url, char *out, size_t out_size);` |
| `rp_method_ok` | function | `include/request_policy.h:65` | `int rp_method_ok(const char *m);` |
| `rp_redirect_to_get` | function | `include/request_policy.h:69` | `int rp_redirect_to_get(long code, const char *method);` |
| `rp_same_site` | function | `include/request_policy.h:37` | `int rp_same_site(const char *top_level_url, const char *request_url);` |
| `rp_sanitize_request_headers` | function | `include/request_policy.h:57` | `int rp_sanitize_request_headers(const char *raw, char *out, size_t cap);` |
| `rp_site_of` | function | `include/request_policy.h:34` | `int rp_site_of(const char *host, char *out, size_t out_size);` |
| `FREEDOM_RESOURCE_GATE_H` | macro | `include/resource_gate.h:2` | `#define FREEDOM_RESOURCE_GATE_H` |
| `headers` | function | `include/resource_gate.h:13` | `* ctype and headers ("Name: value" lines) may be NULL. */ int rsg_admits(rqm_dest dest, const char *initiator, const...` |
| `rsg_coop_hop` | function | `include/resource_gate.h:31` | `void rsg_coop_hop(rsg_coop_hops *h, const char *from, const char *headers);` |
| `rsg_coop_hops` | struct | `include/resource_gate.h:28` | `` |
| `rsg_coop_keeps` | function | `include/resource_gate.h:25` | `int rsg_coop_keeps(rsg_coop_policy prev, const char *prev_origin, int fresh, rsg_coop_policy next, const char...` |
| `rsg_coop_keeps_via` | function | `include/resource_gate.h:34` | `int rsg_coop_keeps_via(rsg_coop_policy prev, const char *prev_origin, int fresh, const rsg_coop_hops *h...` |
| `FREEDOM_SCROLL_REQ_H` | macro | `include/scroll_req.h:2` | `#define FREEDOM_SCROLL_REQ_H` |
| `SRQ_MAX_COORD` | macro | `include/scroll_req.h:21` | `#define SRQ_MAX_COORD` |
| `SRQ_WIRE_N` | macro | `include/scroll_req.h:22` | `#define SRQ_WIRE_N` |
| `kind` | type_alias | `include/scroll_req.h:36` | `typedef struct srq_req { int kind;` |
| `scroll` | type_alias | `include/scroll_req.h:47` | `typedef struct srq_view { double scroll;` |
| `srq_behavior` | enum | `include/scroll_req.h:31` | `` |
| `srq_block` | enum | `include/scroll_req.h:33` | `` |
| `srq_decode` | function | `include/scroll_req.h:65` | `int srq_decode(const int32_t in[SRQ_WIRE_N], size_t max_handles, srq_req *out);` |
| `srq_encode` | function | `include/scroll_req.h:59` | `void srq_encode(const srq_req *r, int32_t out[SRQ_WIRE_N]);` |
| `srq_kind` | enum | `include/scroll_req.h:24` | `` |
| `srq_req` | struct | `include/scroll_req.h:37` | `` |
| `srq_smooth` | function | `include/scroll_req.h:77` | `int srq_smooth(const srq_req *r, int root_smooth);` |
| `srq_target` | function | `include/scroll_req.h:72` | `int srq_target(const srq_req *r, const srq_view *v, double el_top, double el_bottom, double *out);` |
| `srq_view` | struct | `include/scroll_req.h:48` | `` |
| `FREEDOM_SECURE_FETCH_H` | macro | `include/secure_fetch.h:2` | `#define FREEDOM_SECURE_FETCH_H` |
| `SF_CONNECT_TIMEOUT_MS` | macro | `include/secure_fetch.h:277` | `#define SF_CONNECT_TIMEOUT_MS` |
| `SF_DEFAULT_KEX_GROUPS` | macro | `include/secure_fetch.h:227` | `#define SF_DEFAULT_KEX_GROUPS` |
| `SF_DEFAULT_MAX_BODY` | macro | `include/secure_fetch.h:253` | `#define SF_DEFAULT_MAX_BODY` |
| `SF_DEFAULT_MAX_REDIRECTS` | macro | `include/secure_fetch.h:279` | `#define SF_DEFAULT_MAX_REDIRECTS` |
| `SF_DEFAULT_TIMEOUT_MS` | macro | `include/secure_fetch.h:254` | `#define SF_DEFAULT_TIMEOUT_MS` |
| `SF_DEFAULT_USER_AGENT` | macro | `include/secure_fetch.h:252` | `#define SF_DEFAULT_USER_AGENT` |
| `SF_DOH_URL` | macro | `include/secure_fetch.h:281` | `#define SF_DOH_URL` |
| `SF_HDR_CANCEL` | macro | `include/secure_fetch.h:94` | `#define SF_HDR_CANCEL` |
| `SF_IMPERSONATE_KEX_GROUPS` | macro | `include/secure_fetch.h:236` | `#define SF_IMPERSONATE_KEX_GROUPS` |
| `SF_IMPERSONATE_TLS12_CIPHERS` | macro | `include/secure_fetch.h:241` | `#define SF_IMPERSONATE_TLS12_CIPHERS` |
| `SF_IMPERSONATE_TLS13_CIPHERS` | macro | `include/secure_fetch.h:237` | `#define SF_IMPERSONATE_TLS13_CIPHERS` |
| `SF_MAX_URL` | macro | `include/secure_fetch.h:283` | `#define SF_MAX_URL` |
| `SF_META_MAX` | macro | `include/secure_fetch.h:91` | `#define SF_META_MAX` |
| `SF_RESPONSE_HEADERS_MAX` | macro | `include/secure_fetch.h:92` | `#define SF_RESPONSE_HEADERS_MAX` |
| `SF_SUBRESOURCE_TIMEOUT_MS` | macro | `include/secure_fetch.h:278` | `#define SF_SUBRESOURCE_TIMEOUT_MS` |
| `SF_WS_MAX_MESSAGE` | macro | `include/secure_fetch.h:390` | `#define SF_WS_MAX_MESSAGE` |
| `bits` | function | `include/secure_fetch.h:408` | `* *flags receives CURLWS_* bits (text/binary/close/cont);` |
| `connection` | function | `include/secure_fetch.h:422` | `* on each connection (Zero Trust). Each target is re-validated and a downgrade * to http:// is refused. Exceeding...` |
| `exhausted` | function | `include/secure_fetch.h:453` | `* is exhausted (*next untouched). `allowlisted` enables the sovereignty rung. */ int sf_fallback_policy(sf_status...` |
| `left` | function | `include/secure_fetch.h:457` | `* POST only if it never left (request_sent 0): resending one that the server may already have * acted on spends a...` |
| `page` | function | `include/secure_fetch.h:302` | `* a trusted page (the caller gates). Safe from any thread. */ char *sf_document_cookie(const char *url, const char...` |
| `policy` | type_alias | `include/secure_fetch.h:97` | `typedef struct sf_config { sf_policy policy;` |
| `rp_sanitize_request_headers` | function | `include/secure_fetch.h:136` | `* rp_sanitize_request_headers ("Name: value\n" lines);` |
| `sf_accept_language_or_default` | function | `include/secure_fetch.h:318` | `const char *sf_accept_language_or_default(const char *lang);` |
| `sf_chain_info` | struct | `include/secure_fetch.h:75` | `` |
| `sf_config` | struct | `include/secure_fetch.h:98` | `` |

Next: [SYMBOLS_p14.md](SYMBOLS_p14.md)
