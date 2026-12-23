# Symbols (page 7 of 34)
Previous: [SYMBOLS_p6.md](SYMBOLS_p6.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `CHL_TAB_CLOSE` | macro | `include/chrome_layout.h:24` | `#define CHL_TAB_CLOSE` |
| `CHL_TAB_CLOSE_MIN_W` | macro | `include/chrome_layout.h:25` | `#define CHL_TAB_CLOSE_MIN_W` |
| `CHL_TAB_GAP` | macro | `include/chrome_layout.h:23` | `#define CHL_TAB_GAP` |
| `CHL_TAB_MAX_W` | macro | `include/chrome_layout.h:22` | `#define CHL_TAB_MAX_W` |
| `CHL_TAB_MIN_W` | macro | `include/chrome_layout.h:21` | `#define CHL_TAB_MIN_W` |
| `CHL_TAB_TOP_GAP` | macro | `include/chrome_layout.h:20` | `#define CHL_TAB_TOP_GAP` |
| `CHL_TOOLBAR_H` | macro | `include/chrome_layout.h:18` | `#define CHL_TOOLBAR_H` |
| `CHL_URL_H` | macro | `include/chrome_layout.h:31` | `#define CHL_URL_H` |
| `CHL_WIN_BTN_W` | macro | `include/chrome_layout.h:27` | `#define CHL_WIN_BTN_W` |
| `FREEDOM_CHROME_LAYOUT_H` | macro | `include/chrome_layout.h:2` | `#define FREEDOM_CHROME_LAYOUT_H` |
| `chl_find_part` | enum | `include/chrome_layout.h:138` | `` |
| `chl_findbar` | struct | `include/chrome_layout.h:147` | `` |
| `chl_identity` | enum | `include/chrome_layout.h:160` | `` |
| `chl_identity_label` | function | `include/chrome_layout.h:179` | `const char *chl_identity_label(chl_identity id);` |
| `chl_layout` | struct | `include/chrome_layout.h:69` | `` |
| `chl_move_index` | function | `include/chrome_layout.h:120` | `int chl_move_index(int i, int from, int to);` |
| `chl_part` | enum | `include/chrome_layout.h:46` | `` |
| `chl_rect` | struct | `include/chrome_layout.h:44` | `` |
| `chl_rect_has` | function | `include/chrome_layout.h:108` | `int chl_rect_has(chl_rect r, double x, double y);` |
| `chl_set_actions` | function | `include/chrome_layout.h:98` | `void chl_set_actions(chl_layout *l, int n);` |
| `chl_set_offer` | function | `include/chrome_layout.h:101` | `void chl_set_offer(chl_layout *l, int on);` |
| `chl_status` | enum | `include/chrome_layout.h:42` | `` |
| `chl_tab_close_rect` | function | `include/chrome_layout.h:105` | `int chl_tab_close_rect(const chl_layout *l, int i, chl_rect *r);` |
| `chl_tab_drop_index` | function | `include/chrome_layout.h:116` | `int chl_tab_drop_index(const chl_layout *l, double x);` |
| `chl_tab_fallback_title` | function | `include/chrome_layout.h:128` | `void chl_tab_fallback_title(const char *url, char *out, size_t cap);` |
| `chl_tab_for_digit` | function | `include/chrome_layout.h:123` | `int chl_tab_for_digit(int digit, int tab_count);` |
| `chl_tab_rect` | function | `include/chrome_layout.h:104` | `int chl_tab_rect(const chl_layout *l, int i, chl_rect *r);` |
| `close` | type_alias | `include/chrome_layout.h:146` | `typedef struct chl_findbar { chl_rect bar, field, prev, next, count, close;` |
| `h` | type_alias | `include/chrome_layout.h:43` | `typedef struct chl_rect { double x, y, w, h;` |
| `width` | type_alias | `include/chrome_layout.h:68` | `typedef struct chl_layout { double width;` |
| `FREEDOM_COMPOSITOR_H` | macro | `include/compositor.h:2` | `#define FREEDOM_COMPOSITOR_H` |
| `cx_forms_stacking_context` | function | `include/compositor.h:60` | `int cx_forms_stacking_context(const cx_style *s);` |
| `cx_ink_reach` | function | `include/compositor.h:91` | `double cx_ink_reach(const int (*layers)[6], int n, int outline_w, int outline_offset);` |
| `cx_item` | struct | `include/compositor.h:69` | `` |
| `cx_item_compare` | function | `include/compositor.h:80` | `int cx_item_compare(const cx_item *a, const cx_item *b);` |
| `cx_layer` | enum | `include/compositor.h:27` | `` |
| `cx_sort` | function | `include/compositor.h:84` | `void cx_sort(cx_item *items, size_t n);` |
| `cx_span_visible` | function | `include/compositor.h:95` | `int cx_span_visible(double top, double h, double reach, double view_top, double view_h);` |
| `cx_style` | struct | `include/compositor.h:46` | `` |
| `layer` | type_alias | `include/compositor.h:69` | `typedef struct cx_item { cx_layer layer;` |
| `position` | type_alias | `include/compositor.h:46` | `typedef struct cx_style { int position;` |
| `CK_EXPIRED` | macro | `include/cookie.h:18` | `#define CK_EXPIRED` |
| `CK_MAX_ATTR` | macro | `include/cookie.h:17` | `#define CK_MAX_ATTR` |
| `CK_MAX_LINE` | macro | `include/cookie.h:16` | `#define CK_MAX_LINE` |
| `CK_MAX_PAIR` | macro | `include/cookie.h:15` | `#define CK_MAX_PAIR` |
| `FREEDOM_COOKIE_H` | macro | `include/cookie.h:7` | `#define FREEDOM_COOKIE_H` |
| `ck_applies` | function | `include/cookie.h:48` | `int ck_applies(const ck_cookie *c, const char *host, const char *path);` |
| `ck_cookie` | struct | `include/cookie.h:22` | `` |
| `ck_date` | function | `include/cookie.h:56` | `long long ck_date(const char *s, size_t n);` |
| `ck_document` | function | `include/cookie.h:60` | `char *ck_document(const char *const *lines, size_t n, const char *host, const char *path, long long now, int http_only);` |
| `ck_expired` | function | `include/cookie.h:49` | `int ck_expired(const ck_cookie *c, long long now);` |
| `ck_from_script` | function | `include/cookie.h:34` | `int ck_from_script(const char *set, const char *host, const char *path, long long now, ck_cookie *out);` |
| `ck_line` | function | `include/cookie.h:45` | `size_t ck_line(const ck_cookie *c, char *out, size_t cap);` |
| `ck_make` | function | `include/cookie.h:38` | `int ck_make(ck_str name, ck_str value, const char *domain, const char *cpath, int secure, int http_only, long long...` |
| `ck_parse_line` | function | `include/cookie.h:42` | `int ck_parse_line(const char *line, ck_cookie *out);` |
| `ck_same` | function | `include/cookie.h:53` | `int ck_same(const ck_cookie *a, const ck_cookie *b);` |
| `ck_shadowed` | function | `include/cookie.h:52` | `int ck_shadowed(const ck_cookie *c, const ck_cookie *old);` |
| `ck_str` | struct | `include/cookie.h:20` | `` |
| `value` | type_alias | `include/cookie.h:21` | `typedef struct ck_cookie { ck_str name, value;` |
| `CSS_BORDER_SPACING_MAX` | macro | `include/css.h:495` | `#define CSS_BORDER_SPACING_MAX` |
| `CSS_BORDER_W_MAX` | macro | `include/css.h:494` | `#define CSS_BORDER_W_MAX` |
| `CSS_BSHADOW_LAYERS` | macro | `include/css.h:507` | `#define CSS_BSHADOW_LAYERS` |
| `CSS_COLUMN_COUNT_MAX` | macro | `include/css.h:586` | `#define CSS_COLUMN_COUNT_MAX` |
| `CSS_CONTAIN_LAYOUT` | macro | `include/css.h:394` | `#define CSS_CONTAIN_LAYOUT` |
| `CSS_CONTAIN_PAINT` | macro | `include/css.h:396` | `#define CSS_CONTAIN_PAINT` |
| `CSS_CONTAIN_SIZE` | macro | `include/css.h:393` | `#define CSS_CONTAIN_SIZE` |
| `CSS_CONTAIN_STYLE` | macro | `include/css.h:395` | `#define CSS_CONTAIN_STYLE` |
| `CSS_DECO_LINE_THROUGH` | macro | `include/css.h:145` | `#define CSS_DECO_LINE_THROUGH` |
| `CSS_DECO_OVERLINE` | macro | `include/css.h:146` | `#define CSS_DECO_OVERLINE` |
| `CSS_DECO_UNDERLINE` | macro | `include/css.h:144` | `#define CSS_DECO_UNDERLINE` |
| `CSS_DISP_INLINE_OUTER` | macro | `include/css.h:82` | `#define CSS_DISP_INLINE_OUTER` |
| `CSS_DISP_INNER_MASK` | macro | `include/css.h:83` | `#define CSS_DISP_INNER_MASK` |
| `CSS_DISP_LEGACY_BOX` | macro | `include/css.h:87` | `#define CSS_DISP_LEGACY_BOX` |
| `CSS_DROP_PROP_MAX` | macro | `include/css.h:1203` | `#define CSS_DROP_PROP_MAX` |
| `CSS_DROP_VAL_MAX` | macro | `include/css.h:1204` | `#define CSS_DROP_VAL_MAX` |
| `CSS_EM_MILLI_MAX` | macro | `include/css.h:569` | `#define CSS_EM_MILLI_MAX` |
| `CSS_FLEX_FACTOR_MAX` | macro | `include/css.h:496` | `#define CSS_FLEX_FACTOR_MAX` |
| `CSS_FONT_LIST_MAX` | macro | `include/css.h:131` | `#define CSS_FONT_LIST_MAX` |
| `CSS_FONT_ONE` | macro | `include/css.h:578` | `#define CSS_FONT_ONE` |
| `CSS_FONT_SCALE_MAX` | macro | `include/css.h:582` | `#define CSS_FONT_SCALE_MAX` |
| `CSS_FONT_SCALE_MIN` | macro | `include/css.h:581` | `#define CSS_FONT_SCALE_MIN` |
| `CSS_FONT_SIZE_MAX` | macro | `include/css.h:575` | `#define CSS_FONT_SIZE_MAX` |
| `CSS_GAP_MAX` | macro | `include/css.h:100` | `#define CSS_GAP_MAX` |
| `CSS_GRAD_STOPS_MAX` | macro | `include/css.h:109` | `#define CSS_GRAD_STOPS_MAX` |
| `CSS_GRID_AREAS_MAX` | macro | `include/css.h:108` | `#define CSS_GRID_AREAS_MAX` |
| `CSS_GRID_COLS_MAX` | macro | `include/css.h:101` | `#define CSS_GRID_COLS_MAX` |
| `CSS_GRID_SPAN_MAX` | macro | `include/css.h:497` | `#define CSS_GRID_SPAN_MAX` |
| `CSS_GRID_TRACKS_MAX` | macro | `include/css.h:102` | `#define CSS_GRID_TRACKS_MAX` |
| `CSS_LEN_AUTO` | macro | `include/css.h:527` | `#define CSS_LEN_AUTO` |
| `CSS_LEN_END` | macro | `include/css.h:528` | `#define CSS_LEN_END` |
| `CSS_LEN_FIT_CONTENT` | macro | `include/css.h:537` | `#define CSS_LEN_FIT_CONTENT` |
| `CSS_LEN_IS_INTRINSIC` | macro | `include/css.h:540` | `#define CSS_LEN_IS_INTRINSIC(v)` |
| `CSS_LEN_MAX` | macro | `include/css.h:512` | `#define CSS_LEN_MAX` |
| `CSS_LEN_MAX_CONTENT` | macro | `include/css.h:536` | `#define CSS_LEN_MAX_CONTENT` |
| `CSS_LEN_MIN_CONTENT` | macro | `include/css.h:535` | `#define CSS_LEN_MIN_CONTENT` |
| `CSS_LEN_UNSET` | macro | `include/css.h:526` | `#define CSS_LEN_UNSET` |
| `CSS_LINE_ABS_BASE` | macro | `include/css.h:117` | `#define CSS_LINE_ABS_BASE` |
| `CSS_LINE_ABS_MAX_PX` | macro | `include/css.h:118` | `#define CSS_LINE_ABS_MAX_PX` |
| `CSS_LINE_MAX` | macro | `include/css.h:112` | `#define CSS_LINE_MAX` |
| `CSS_LINE_MIN` | macro | `include/css.h:110` | `#define CSS_LINE_MIN` |
| `CSS_LINE_NORMAL` | macro | `include/css.h:111` | `#define CSS_LINE_NORMAL` |
| `CSS_MAX_ATTR_SEL` | macro | `include/css.h:645` | `#define CSS_MAX_ATTR_SEL` |
| `CSS_MAX_COMPOUNDS` | macro | `include/css.h:641` | `#define CSS_MAX_COMPOUNDS` |
| `CSS_MAX_KF_STOPS` | macro | `include/css.h:1026` | `#define CSS_MAX_KF_STOPS` |
| `CSS_MAX_PSEUDO_SEL` | macro | `include/css.h:649` | `#define CSS_MAX_PSEUDO_SEL` |
| `CSS_MEDIA_DEFAULT_HEIGHT` | macro | `include/css.h:1153` | `#define CSS_MEDIA_DEFAULT_HEIGHT` |
| `CSS_MEDIA_DEFAULT_WIDTH` | macro | `include/css.h:1148` | `#define CSS_MEDIA_DEFAULT_WIDTH` |
| `CSS_NTH_MAX` | macro | `include/css.h:653` | `#define CSS_NTH_MAX` |
| `CSS_OBJPOS_PACK` | macro | `include/css.h:438` | `#define CSS_OBJPOS_PACK(x_pm, y_pm)` |
| `CSS_OBJPOS_X` | macro | `include/css.h:439` | `#define CSS_OBJPOS_X(p)` |
| `CSS_OBJPOS_Y` | macro | `include/css.h:440` | `#define CSS_OBJPOS_Y(p)` |
| `CSS_PCT_MAX` | macro | `include/css.h:563` | `#define CSS_PCT_MAX` |
| `CSS_PSEUDO_AFTER` | macro | `include/css.h:1373` | `#define CSS_PSEUDO_AFTER` |
| `CSS_PSEUDO_BEFORE` | macro | `include/css.h:1372` | `#define CSS_PSEUDO_BEFORE` |
| `CSS_PSEUDO_PLACEHOLDER` | macro | `include/css.h:1374` | `#define CSS_PSEUDO_PLACEHOLDER` |
| `CSS_SHADOW_MAX` | macro | `include/css.h:506` | `#define CSS_SHADOW_MAX` |
| `CSS_SPACING_MAX` | macro | `include/css.h:501` | `#define CSS_SPACING_MAX` |
| `CSS_SPACING_ONE` | macro | `include/css.h:505` | `#define CSS_SPACING_ONE` |
| `CSS_SVG_PAINT_NONE` | macro | `include/css.h:130` | `#define CSS_SVG_PAINT_NONE` |
| `CSS_TMIN_AUTO` | macro | `include/css.h:521` | `#define CSS_TMIN_AUTO` |
| `CSS_TMIN_CALC` | macro | `include/css.h:524` | `#define CSS_TMIN_CALC` |
| `CSS_TMIN_MAX` | macro | `include/css.h:525` | `#define CSS_TMIN_MAX` |
| `CSS_TMIN_MAX_CONTENT` | macro | `include/css.h:520` | `#define CSS_TMIN_MAX_CONTENT` |
| `CSS_TMIN_MIN_CONTENT` | macro | `include/css.h:519` | `#define CSS_TMIN_MIN_CONTENT` |
| `CSS_TRACK_MAX_CONTENT` | macro | `include/css.h:516` | `#define CSS_TRACK_MAX_CONTENT` |
| `CSS_TRACK_MIN_CONTENT` | macro | `include/css.h:515` | `#define CSS_TRACK_MIN_CONTENT` |
| `CSS_TRACK_PCT` | macro | `include/css.h:517` | `#define CSS_TRACK_PCT` |
| `CSS_TRACK_PCT_MAX` | macro | `include/css.h:518` | `#define CSS_TRACK_PCT_MAX` |
| `CSS_UA_LAYER` | macro | `include/css.h:1238` | `#define CSS_UA_LAYER` |
| `CSS_URL_MAX` | macro | `include/css.h:132` | `#define CSS_URL_MAX` |
| `CSS_USER_ORIGIN_AT` | macro | `include/css.h:1244` | `#define CSS_USER_ORIGIN_AT` |
| `CSS_WEIGHT_BOLD` | macro | `include/css.h:503` | `#define CSS_WEIGHT_BOLD` |
| `CSS_WEIGHT_BOLD_MIN` | macro | `include/css.h:504` | `#define CSS_WEIGHT_BOLD_MIN` |
| `CSS_WEIGHT_NORMAL` | macro | `include/css.h:502` | `#define CSS_WEIGHT_NORMAL` |
| `FREEDOM_CSS_H` | macro | `include/css.h:2` | `#define FREEDOM_CSS_H` |
| `POINTER` | function | `include/css.h:259` | `* POINTER (shows the hand cursor already used for links) from every other value * (shows the default arrow);` |
| `color` | type_alias | `include/css.h:674` | `typedef struct css_style { int color;` |
| `container` | function | `include/css.h:747` | `* container (Display 3 section 2);` |
| `css_align` | enum | `include/css.h:36` | `` |
| `css_align_kw` | enum | `include/css.h:218` | `` |
| `css_appearance` | enum | `include/css.h:356` | `` |
| `css_attr` | struct | `include/css.h:1265` | `` |
| `css_backface` | enum | `include/css.h:487` | `` |
| `css_bg_attachment` | enum | `include/css.h:385` | `` |
| `css_bg_clip` | enum | `include/css.h:376` | `` |
| `css_bg_origin` | enum | `include/css.h:381` | `` |
| `css_bg_repeat` | enum | `include/css.h:367` | `` |
| `css_bg_size` | enum | `include/css.h:372` | `` |
| `css_border_collapse` | enum | `include/css.h:314` | `` |
| `css_border_style` | enum | `include/css.h:199` | `` |
| `css_box_sizing` | enum | `include/css.h:192` | `` |
| `css_caption_side` | enum | `include/css.h:326` | `` |
| `css_clear` | enum | `include/css.h:237` | `` |
| `css_color_scheme` | enum | `include/css.h:406` | `` |
| `css_column_fill` | enum | `include/css.h:478` | `` |
| `css_column_span` | enum | `include/css.h:483` | `` |
| `css_content_visibility` | enum | `include/css.h:398` | `` |
| `css_cursor` | enum | `include/css.h:264` | `` |
| `css_custom_value` | function | `include/css.h:1360` | `int css_custom_value(const css_sheet *sheet, const struct cvr_chain *vars, const char *name, char *out, size_t cap);` |
| `css_direction` | enum | `include/css.h:308` | `` |
| `css_display` | enum | `include/css.h:44` | `` |
| `css_drop` | struct | `include/css.h:1211` | `` |
| `css_drop_cause` | enum | `include/css.h:1198` | `` |
| `css_drop_log` | struct | `include/css.h:1223` | `` |
| `css_element` | struct | `include/css.h:1275` | `` |
| `css_empty_cells` | enum | `include/css.h:320` | `` |
| `css_flex_direction` | enum | `include/css.h:206` | `` |
| `css_flex_wrap` | enum | `include/css.h:212` | `` |
| `css_float` | enum | `include/css.h:231` | `` |
| `css_font_face_at` | function | `include/css.h:1414` | `int css_font_face_at(const css_sheet *sheet, size_t i, char *family, size_t fam_cap, char *src_url, size_t url_cap);` |
| `css_font_face_count` | function | `include/css.h:1413` | `size_t css_font_face_count(const css_sheet *sheet);` |
| `css_font_family` | enum | `include/css.h:150` | `` |
| `css_font_kerning` | enum | `include/css.h:446` | `` |
| `css_font_stretch` | enum | `include/css.h:455` | `` |
| `css_font_variant` | enum | `include/css.h:338` | `` |
| `css_forced_color_adjust` | enum | `include/css.h:417` | `` |
| `css_free` | function | `include/css.h:1251` | `void css_free(css_sheet *s);` |
| `css_grid_flow` | enum | `include/css.h:225` | `` |
| `css_hyphens` | enum | `include/css.h:344` | `` |
| `css_image_rendering` | enum | `include/css.h:402` | `` |
| `css_isolation` | enum | `include/css.h:389` | `` |
| `css_justify` | enum | `include/css.h:89` | `` |
| `css_line_height_px` | function | `include/css.h:120` | `static inline double css_line_height_px(int line_scale, double font_px)` |
| `css_list_pos` | enum | `include/css.h:442` | `` |
| `css_list_style` | enum | `include/css.h:173` | `` |
| `css_media` | struct | `include/css.h:1129` | `` |
| `css_mix_blend` | enum | `include/css.h:422` | `` |
| `css_object_fit` | enum | `include/css.h:430` | `` |
| `css_overflow` | enum | `include/css.h:254` | `` |
| `css_overscroll` | enum | `include/css.h:473` | `` |
| `css_pct_slot` | enum | `include/css.h:588` | `` |
| `css_pointer_events` | enum | `include/css.h:362` | `` |
| `css_position` | enum | `include/css.h:185` | `` |
| `css_prev_element` | function | `include/css.h:1349` | `static inline const css_element *css_prev_element(const css_element *e)` |
| `css_print_color_adjust` | enum | `include/css.h:413` | `` |
| `css_resize` | enum | `include/css.h:461` | `` |
| `css_resolve_anim_keyframes` | function | `include/css.h:1422` | `void css_resolve_anim_keyframes(css_style *s, const css_sheet *sheet);` |
| `css_scroll_behavior` | enum | `include/css.h:465` | `` |
| `css_sel` | struct | `include/css.h:1127` | `` |
| `css_sheet` | type_alias | `include/css.h:1121` | `typedef struct css_sheet css_sheet;` |
| `css_sheet_state_hit` | function | `include/css.h:1427` | `int css_sheet_state_hit(const css_sheet *sheet, unsigned bits, const struct css_element *el);` |
| `css_sheet_uses_containers` | function | `include/css.h:1171` | `int css_sheet_uses_containers(const css_sheet *sheet);` |
| `css_sheet_uses_counters` | function | `include/css.h:1164` | `int css_sheet_uses_counters(const css_sheet *sheet);` |
| `css_sheet_viewport_h` | function | `include/css.h:1167` | `double css_sheet_viewport_h(const css_sheet *sheet);` |
| `css_status` | enum | `include/css.h:30` | `` |
| `css_style` | struct | `include/css.h:674` | `` |
| `css_table_layout` | enum | `include/css.h:332` | `` |
| `css_text_decoration_style` | enum | `include/css.h:301` | `` |
| `css_text_overflow` | enum | `include/css.h:277` | `` |
| `css_text_rendering` | enum | `include/css.h:450` | `` |
| `css_text_transform` | enum | `include/css.h:156` | `` |
| `css_touch_action` | enum | `include/css.h:469` | `` |
| `css_ua_heading_em` | function | `include/css.h:1398` | `double css_ua_heading_em(int level);` |
| `css_user_select` | enum | `include/css.h:350` | `` |
| `css_valign` | enum | `include/css.h:161` | `` |
| `css_visibility` | enum | `include/css.h:245` | `` |
| `css_white_space` | enum | `include/css.h:167` | `` |
| `css_word_break` | enum | `include/css.h:292` | `` |
| `cvr_table` | struct | `include/css.h:1362` | `` |
| `declared` | function | `include/css.h:990` | `* function was not declared (identity: 0 offset / 100% scale / 0deg). * Percentage translate arguments are not...` |
| `family` | function | `include/css.h:807` | `* LOCAL family (spec/text_shape.md section 7);` |
| `inherited_px` | function | `include/css.h:1386` | `* whose PARENT computes to inherited_px (<= 0 = unknown -> the CSS initial). * * Exported because the caller that...` |
| `interp_color_scheme` | function | `include/css.h:411` | `int interp_color_scheme(const char *v);` |
| `name` | function | `include/css.h:1403` | `* name (NULL = not a heading). */ double css_computed_font_size_for_tag(const css_style *o, double inherited_px...` |
| `order` | function | `include/css.h:1254` | `* cascade order (specificity, then document order), then the element's own * inline_style (which wins)....` |
| `palette` | function | `include/css.h:1188` | `* so an inactive theme * palette (a dark palette in a light render) can never clobber the active one. *...` |
| `parent` | function | `include/css.h:1119` | `* parent (the root) leaves the initial values. */ void css_inherit_from(css_style *st, const css_style *parent);` |
| `prefers_dark` | type_alias | `include/css.h:1128` | `typedef struct css_media { int prefers_dark;` |
| `prop` | type_alias | `include/css.h:1211` | `typedef struct css_drop { char prop[CSS_DROP_PROP_MAX];` |
| `scaleY` | function | `include/css.h:986` | `* scaleY() as a PERCENT of identity (100 = scale(1) * convention);` |
| `slots` | function | `include/css.h:999` | `* parse time into ALL seven slots (singular matrices fail closed);` |
| `them` | function | `include/css.h:1243` | `* all of them (CSS Cascade 5 section 6.2). Page text must pass through css_defang_origin first. */ #define...` |
| `translate` | function | `include/css.h:985` | `* translate()/translateX()/translateY();` |
| `verbatim` | function | `include/css.h:104` | `* the quoted row strings verbatim (flex_layout parses them);` |
| `CAR_INLINE_SPEC` | macro | `include/css_atrule.h:18` | `#define CAR_INLINE_SPEC` |
| `CAR_LAYER_NAME_MAX` | macro | `include/css_atrule.h:17` | `#define CAR_LAYER_NAME_MAX` |
| `CAR_LAYER_USER` | macro | `include/css_atrule.h:19` | `#define CAR_LAYER_USER` |
| `CAR_MAX_DEPTH` | macro | `include/css_atrule.h:15` | `#define CAR_MAX_DEPTH` |
| `CAR_MAX_LAYERS` | macro | `include/css_atrule.h:16` | `#define CAR_MAX_LAYERS` |
| `FREEDOM_CSS_ATRULE_H` | macro | `include/css_atrule.h:2` | `#define FREEDOM_CSS_ATRULE_H` |
| `car_effective_spec` | function | `include/css_atrule.h:45` | `int car_effective_spec(int spec, int layer, int important);` |
| `car_layer_rank` | function | `include/css_atrule.h:41` | `int car_layer_rank(car_layers *L, const char *name, size_t len);` |
| `car_layers` | struct | `include/css_atrule.h:32` | `` |
| `car_ops` | struct | `include/css_atrule.h:23` | `` |
| `car_supports` | function | `include/css_atrule.h:30` | `int car_supports(const char *s, size_t a, size_t b, const car_ops *ops);` |
| `CB_AUTO_REJECT` | macro | `include/css_box.h:10` | `#define CB_AUTO_REJECT` |
| `CB_AUTO_RESET` | macro | `include/css_box.h:12` | `#define CB_AUTO_RESET` |
| `CB_AUTO_RESET_NONE` | macro | `include/css_box.h:13` | `#define CB_AUTO_RESET_NONE` |
| `CB_AUTO_VALUE` | macro | `include/css_box.h:11` | `#define CB_AUTO_VALUE` |
| `CB_BOUND_HI` | macro | `include/css_box.h:28` | `#define CB_BOUND_HI` |
| `CB_BOUND_LO` | macro | `include/css_box.h:27` | `#define CB_BOUND_LO` |
| `FREEDOM_CSS_BOX_H` | macro | `include/css_box.h:2` | `#define FREEDOM_CSS_BOX_H` |
| `block` | function | `include/css_box.h:21` | `* For contexts with no element and no containing block (media query values). */ int cb_math_length_px(const char *v...` |
| `cb_emit_len` | function | `include/css_box.h:36` | `int cb_emit_len(css_decl *dst, int cap, int slot, const char *val, int allow_auto, int allow_neg);` |
| `cb_expand_box2` | function | `include/css_box.h:40` | `int cb_expand_box2(const char *val, int slot_start, int slot_end, int allow_auto, int allow_neg, css_decl *dst, int...` |
| `cb_expand_box4` | function | `include/css_box.h:38` | `int cb_expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg, css_decl *dst, int cap);` |
| `cb_expand_grid_auto_cols` | function | `include/css_box.h:68` | `int cb_expand_grid_auto_cols(const char *v, css_decl *dst, int cap);` |
| `cb_expand_grid_template_cols` | function | `include/css_box.h:67` | `int cb_expand_grid_template_cols(const char *val, css_decl *dst, int cap);` |
| `cb_interp_align` | function | `include/css_box.h:54` | `int cb_interp_align(const char *v);` |
| `cb_interp_display` | function | `include/css_box.h:63` | `int cb_interp_display(const char *v);` |
| `cb_interp_fontsize_ex` | function | `include/css_box.h:55` | `int cb_interp_fontsize_ex(const char *v, int *abs_out);` |
| `cb_interp_gap` | function | `include/css_box.h:64` | `int cb_interp_gap(const char *v);` |
| `cb_interp_gridcols` | function | `include/css_box.h:66` | `int cb_interp_gridcols(const char *v);` |
| `cb_interp_justify` | function | `include/css_box.h:65` | `int cb_interp_justify(const char *v);` |
| `cb_interp_len` | function | `include/css_box.h:23` | `int cb_interp_len(const char *v, int allow_auto, int *out);` |
| `cb_interp_len_px` | function | `include/css_box.h:17` | `int cb_interp_len_px(const char *v, double *px);` |
| `cb_interp_lineheight` | function | `include/css_box.h:56` | `int cb_interp_lineheight(const char *v);` |
| `cb_interp_lp` | function | `include/css_box.h:42` | `int cb_interp_lp(const char *v, int allow_auto, int allow_pct, int *out_px, int *out_pm);` |
| `cb_interp_style` | function | `include/css_box.h:61` | `int cb_interp_style(const char *v);` |
| `cb_interp_textdeco` | function | `include/css_box.h:62` | `int cb_interp_textdeco(const char *v);` |
| `cb_interp_weight` | function | `include/css_box.h:60` | `int cb_interp_weight(const char *v);` |
| `cb_length_px` | function | `include/css_box.h:15` | `int cb_length_px(const char *v, double *px);` |
| `cb_lineheight_is_length` | function | `include/css_box.h:59` | `int cb_lineheight_is_length(const char *v, int line);` |
| `cb_lp3` | struct | `include/css_box.h:26` | `` |
| `cb_lp_can_be_nonneg` | function | `include/css_box.h:52` | `int cb_lp_can_be_nonneg(int px_val, int pct_pm);` |
| `cb_math_bounds` | function | `include/css_box.h:31` | `int cb_math_bounds(const char *v, cb_lp3 *mid, cb_lp3 *lo, cb_lp3 *hi);` |
| `cb_next_ws_token` | function | `include/css_box.h:53` | `int cb_next_ws_token(const char **p, char *tok, size_t cap);` |
| `cb_value_em_milli` | function | `include/css_box.h:44` | `int cb_value_em_milli(const char *v);` |
| `cb_value_lh_milli` | function | `include/css_box.h:46` | `int cb_value_lh_milli(const char *v);` |
| `em` | type_alias | `include/css_box.h:26` | `typedef struct cb_lp3 { int px, pm, em;` |
| `rectangle` | function | `include/css_box.h:48` | `* rectangle (top, right, bottom, left): px[i] + pm[i]/1000 of the border box (height for * top/bottom, width for...` |
| `strings` | function | `include/css_box.h:70` | `* Quoted area strings (the grid-template shorthand's row half) are skipped. */ int...` |
| `wide` | function | `include/css_box.h:33` | `* containing block is as wide (or tall) as the viewport vw x vh. Returns 1 with the new text in out, * 0 when v has...` |
| `CCH_CHAIN_MAX` | macro | `include/css_chain.h:26` | `#define CCH_CHAIN_MAX` |
| `CCH_NTH_MAX` | macro | `include/css_chain.h:28` | `#define CCH_NTH_MAX` |
| `CCH_SIB_MAX` | macro | `include/css_chain.h:27` | `#define CCH_SIB_MAX` |
| `COMPARED` | function | `include/css_chain.h:102` | `* pointer is only ever COMPARED (a detached element is never freed while the document * lives). Returns 1 when the...` |
| `FREEDOM_CSS_CHAIN_H` | macro | `include/css_chain.h:2` | `#define FREEDOM_CSS_CHAIN_H` |
| `box` | function | `include/css_chain.h:127` | `* generated box (css_resolve_pseudo) against the same element context. * font_size is el's own COMPUTED font-size...` |
| `cch_element_matches` | function | `include/css_chain.h:85` | `int cch_element_matches(lxb_dom_element_t *el, const css_sel *sel);` |
| `cch_element_matches_any_in` | function | `include/css_chain.h:96` | `int cch_element_matches_any_in(lxb_dom_element_t *el, const css_sel *sels, size_t n, lxb_dom_element_t *scope);` |
| `cch_path` | type_alias | `include/css_chain.h:69` | `typedef struct cch_path cch_path;` |
| `cch_path_free` | function | `include/css_chain.h:74` | `void cch_path_free(cch_path *pa);` |
| `cch_path_new` | function | `include/css_chain.h:70` | `cch_path *cch_path_new(void);` |
| `cch_path_on_style` | function | `include/css_chain.h:73` | `void cch_path_on_style(cch_path *p, cch_style_fn fn, void *ctx);` |
| `cch_state` | struct | `include/css_chain.h:108` | `` |
| `cch_state_bits` | function | `include/css_chain.h:115` | `unsigned cch_state_bits(const cch_state *s, const void *dom_node);` |
| `cch_state_matters` | function | `include/css_chain.h:124` | `int cch_state_matters(const css_sheet *sheet, const cch_state *was, const cch_state *now);` |
| `cch_state_of` | function | `include/css_chain.h:119` | `cch_state *cch_state_of(lxb_dom_node_t *doc_node);` |
| `cvr_chain` | struct | `include/css_chain.h:51` | `` |
| `cvr_table` | struct | `include/css_chain.h:52` | `` |
| `lacks` | function | `include/css_chain.h:89` | `* the element lacks (csel's subj_req) is rejected before the ancestor chain is built: on a * query that scans a...` |
| `CC_COLOR_CURRENT` | macro | `include/css_color.h:59` | `#define CC_COLOR_CURRENT` |
| `CC_COLOR_TRANSPARENT` | macro | `include/css_color.h:60` | `#define CC_COLOR_TRANSPARENT` |
| `FREEDOM_CSS_COLOR_H` | macro | `include/css_color.h:2` | `#define FREEDOM_CSS_COLOR_H` |
| `b` | type_alias | `include/css_color.h:26` | `typedef struct cc_rgb { unsigned char r, g, b;` |
| `cc_pack` | function | `include/css_color.h:49` | `int cc_pack(cc_rgb c);` |
| `cc_rgb` | struct | `include/css_color.h:27` | `` |
| `cc_status` | enum | `include/css_color.h:31` | `` |
| `CCM_VALUE_MAX` | macro | `include/css_computed.h:17` | `#define CCM_VALUE_MAX` |
| `FREEDOM_CSS_COMPUTED_H` | macro | `include/css_computed.h:2` | `#define FREEDOM_CSS_COMPUTED_H` |
| `ccm_get` | function | `include/css_computed.h:30` | `size_t ccm_get(const ccm_input *in, const char *prop, char *out, size_t cap);` |
| `ccm_input` | struct | `include/css_computed.h:19` | `` |
| `ccm_property_count` | function | `include/css_computed.h:36` | `size_t ccm_property_count(void);` |
| `ccm_property_name` | function | `include/css_computed.h:37` | `const char *ccm_property_name(size_t i);` |
| `ccm_ua_display` | function | `include/css_computed.h:33` | `const char *ccm_ua_display(const char *tag);` |
| `CNT_MAX_DECL` | macro | `include/css_counter.h:17` | `#define CNT_MAX_DECL` |
| `CNT_MAX_INSTANCES` | macro | `include/css_counter.h:18` | `#define CNT_MAX_INSTANCES` |
| `CNT_NAME_MAX` | macro | `include/css_counter.h:19` | `#define CNT_NAME_MAX` |
| `CNT_QUOTES_MAX` | macro | `include/css_counter.h:20` | `#define CNT_QUOTES_MAX` |
| `FREEDOM_CSS_COUNTER_H` | macro | `include/css_counter.h:9` | `#define FREEDOM_CSS_COUNTER_H` |
| `cnt_decl` | struct | `include/css_counter.h:22` | `` |
| `cnt_format` | function | `include/css_counter.h:54` | `size_t cnt_format(int style, long value, char *out, size_t cap);` |
| `cnt_hash` | function | `include/css_counter.h:35` | `unsigned cnt_hash(const char *name, size_t len);` |
| `cnt_increment` | function | `include/css_counter.h:64` | `void cnt_increment(cnt_state *s, int depth, const cnt_decl *d, int n);` |
| `cnt_is_marker` | function | `include/css_counter.h:50` | `int cnt_is_marker(const char *s);` |
| `cnt_leave` | function | `include/css_counter.h:68` | `void cnt_leave(cnt_state *s, int depth);` |
| `cnt_parse_content` | function | `include/css_counter.h:49` | `int cnt_parse_content(const char *val, char *out, size_t cap);` |
| `cnt_parse_quotes` | function | `include/css_counter.h:44` | `int cnt_parse_quotes(const char *val, char *out, size_t cap);` |
| `cnt_quotes` | function | `include/css_counter.h:75` | `void cnt_quotes(cnt_state *s, const char *quotes, const char *lang, size_t lang_len);` |
| `cnt_reset` | function | `include/css_counter.h:63` | `void cnt_reset(cnt_state *s, int depth, const cnt_decl *d, int n);` |
| `cnt_resolve` | function | `include/css_counter.h:79` | `size_t cnt_resolve(cnt_state *s, const char *marker, cnt_attr_fn attr, void *ctx, char *out, size_t cap);` |
| `cnt_set` | function | `include/css_counter.h:65` | `void cnt_set(cnt_state *s, int depth, const cnt_decl *d, int n);` |
| `cnt_state` | type_alias | `include/css_counter.h:55` | `typedef struct cnt_state cnt_state;` |
| `cnt_state_free` | function | `include/css_counter.h:58` | `void cnt_state_free(cnt_state *s);` |
| `cnt_state_new` | function | `include/css_counter.h:57` | `cnt_state *cnt_state_new(void);` |
| `cnt_style` | enum | `include/css_counter.h:27` | `` |
| `name` | type_alias | `include/css_counter.h:21` | `typedef struct cnt_decl { unsigned name;` |
| `written` | function | `include/css_counter.h:38` | `* written (0 for `none`) or -1 when invalid. `dflt` is the value of an entry with no * integer: 0 for reset, 1 for...` |
| `CSS_INLINE_BG_URLS` | macro | `include/css_decl.h:28` | `#define CSS_INLINE_BG_URLS` |
| `CSS_MAX_BG_URLS` | macro | `include/css_decl.h:22` | `#define CSS_MAX_BG_URLS` |
| `CSS_MAX_CONTENT_URLS` | macro | `include/css_decl.h:23` | `#define CSS_MAX_CONTENT_URLS` |
| `CSS_MAX_KEYFRAMES` | macro | `include/css_decl.h:25` | `#define CSS_MAX_KEYFRAMES` |
| `CSS_MAX_KEYFRAME_DECLS` | macro | `include/css_decl.h:27` | `#define CSS_MAX_KEYFRAME_DECLS` |
| `CSS_MAX_KEYFRAME_STOPS` | macro | `include/css_decl.h:26` | `#define CSS_MAX_KEYFRAME_STOPS` |
| `CSS_POOL_HEADROOM` | macro | `include/css_decl.h:21` | `#define CSS_POOL_HEADROOM` |
| `CSS_POOL_INIT` | macro | `include/css_decl.h:20` | `#define CSS_POOL_INIT` |
| `CSS_WIDE_PROBE_DECLS` | macro | `include/css_decl.h:35` | `#define CSS_WIDE_PROBE_DECLS` |
| `FREEDOM_CSS_DECL_H` | macro | `include/css_decl.h:2` | `#define FREEDOM_CSS_DECL_H` |
| `contiguous` | function | `include/css_decl.h:65` | `* contiguous (dx,dy,color) so expand_shadow writes them as a group. */ P_FONTFAMILY, P_TEXTTRANSFORM...` |
| `css_decl` | struct | `include/css_decl.h:260` | `` |
| `order` | function | `include/css_decl.h:50` | `* The four margin slots are contiguous in CSS shorthand order (top,right,bottom, * left);` |
| `part` | function | `include/css_decl.h:224` | `* each P_CLIP_* edge adds to its px part (the other half of a <length-percentage>). */ P_CLIP_TOP_PM...` |
| `prop` | type_alias | `include/css_decl.h:259` | `typedef struct css_decl { int prop;` |
| `CG_LEN_UNSET` | macro | `include/css_gradient.h:26` | `#define CG_LEN_UNSET` |
| `CG_NEG_END` | macro | `include/css_gradient.h:25` | `#define CG_NEG_END` |
| `CG_NEG_PM` | macro | `include/css_gradient.h:23` | `#define CG_NEG_PM` |
| `CG_NEG_PX` | macro | `include/css_gradient.h:24` | `#define CG_NEG_PX` |
| `FREEDOM_CSS_GRADIENT_H` | macro | `include/css_gradient.h:2` | `#define FREEDOM_CSS_GRADIENT_H` |
| `cg_expand_background` | function | `include/css_gradient.h:17` | `int cg_expand_background(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t...` |
| `cg_expand_bg_image` | function | `include/css_gradient.h:15` | `int cg_expand_bg_image(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t...` |
| `cg_first_url` | function | `include/css_gradient.h:13` | `int cg_first_url(const char *val, char *out, size_t outcap);` |
| `cg_parse_linear` | function | `include/css_gradient.h:59` | `int cg_parse_linear(const char *fn, int *angle, int *colors, int *positions);` |
| `cg_radial` | struct | `include/css_gradient.h:32` | `` |
| `cg_radial_len_px` | function | `include/css_gradient.h:45` | `double cg_radial_len_px(int enc, double dim);` |
| `cg_radial_shape` | enum | `include/css_gradient.h:27` | `` |
| `cg_radial_size` | enum | `include/css_gradient.h:28` | `` |
| `out` | function | `include/css_gradient.h:40` | `* Returns 1 and fills *out (defaults first) when seg is a valid prelude, 0 when seg is not * one (it is a colour...` |
| `shape` | type_alias | `include/css_gradient.h:32` | `typedef struct cg_radial { int shape;` |
| `width` | function | `include/css_gradient.h:21` | `* width (x, rx) or height (y, ry);` |
| `zero` | function | `include/css_gradient.h:49` | `* floored at a hair above zero (the spec paints the last colour for a degenerate size) and * never non-finite. Pure....` |
| `CI_COND_MAX` | macro | `include/css_import.h:20` | `#define CI_COND_MAX` |
| `CI_LM_ALL` | macro | `include/css_import.h:44` | `#define CI_LM_ALL` |
| `CI_LM_SKIP` | macro | `include/css_import.h:46` | `#define CI_LM_SKIP` |
| `CI_LM_WRAP` | macro | `include/css_import.h:45` | `#define CI_LM_WRAP` |
| `CI_MAX_DEPTH` | macro | `include/css_import.h:21` | `#define CI_MAX_DEPTH` |
| `CI_MAX_PER_PAGE` | macro | `include/css_import.h:22` | `#define CI_MAX_PER_PAGE` |
| `CI_MAX_PER_SHEET` | macro | `include/css_import.h:23` | `#define CI_MAX_PER_SHEET` |
| `CI_URL_MAX` | macro | `include/css_import.h:19` | `#define CI_URL_MAX` |
| `FREEDOM_CSS_IMPORT_H` | macro | `include/css_import.h:2` | `#define FREEDOM_CSS_IMPORT_H` |
| `ci_balanced` | function | `include/css_import.h:57` | `int ci_balanced(const char *css, size_t len);` |
| `ci_import` | struct | `include/css_import.h:25` | `` |
| `ci_link_media` | function | `include/css_import.h:53` | `int ci_link_media(const char *m, size_t len, char *out, size_t cap);` |
| `ci_scan` | function | `include/css_import.h:36` | `size_t ci_scan(const char *css, size_t len, ci_import *out, size_t cap);` |
| `ci_wrap` | function | `include/css_import.h:41` | `int ci_wrap(const ci_import *im, char *open, size_t ocap, char *close, size_t ccap);` |
| `url` | type_alias | `include/css_import.h:24` | `typedef struct ci_import { char url[CI_URL_MAX];` |
| `url` | function | `include/css_import.h:75` | `* rewritten to url("ABS"), ABS = resolve(base, ref) (spec/css_import.md, "Rebase"). * Fragment-only, schemed, empty...` |
| `zero` | function | `include/css_import.h:60` | `* outside comments and strings that would take the depth below zero (a stray closer, which * the parser folds into...` |
| `FREEDOM_CSS_INDEX_H` | macro | `include/css_index.h:12` | `#define FREEDOM_CSS_INDEX_H` |
| `cix_build` | function | `include/css_index.h:38` | `void cix_build(const css_sel *sels, size_t n, cix_index *idx);` |
| `cix_build_ptrs` | function | `include/css_index.h:41` | `void cix_build_ptrs(css_sel *const *sels, size_t n, cix_index *idx);` |
| `cix_entry` | struct | `include/css_index.h:19` | `` |
| `cix_free` | function | `include/css_index.h:44` | `void cix_free(cix_index *idx);` |
| `cix_index` | struct | `include/css_index.h:27` | `` |
| `index` | function | `include/css_index.h:48` | `* index (the caller then scans linearly). */ size_t cix_candidates(const cix_index *idx, const css_element *el...` |
| `key` | type_alias | `include/css_index.h:18` | `typedef struct cix_entry { uint64_t key;` |
| `selector` | function | `include/css_index.h:5` | `* selective simple selector (id, else first class, else tag, else universal). * cix_candidates returns, in ascending...` |
| `CL_FALLBACK_CAP_RATIO` | macro | `include/css_length.h:67` | `#define CL_FALLBACK_CAP_RATIO` |
| `CL_FALLBACK_CH_RATIO` | macro | `include/css_length.h:66` | `#define CL_FALLBACK_CH_RATIO` |
| `CL_FALLBACK_EX_RATIO` | macro | `include/css_length.h:59` | `#define CL_FALLBACK_EX_RATIO` |
| `CL_FALLBACK_IC_RATIO` | macro | `include/css_length.h:68` | `#define CL_FALLBACK_IC_RATIO` |
| `CL_INITIAL_FONT_SIZE` | macro | `include/css_length.h:39` | `#define CL_INITIAL_FONT_SIZE` |
| `CL_MAX_TOKEN` | macro | `include/css_length.h:33` | `#define CL_MAX_TOKEN` |
| `CL_NORMAL_LINE_RATIO` | macro | `include/css_length.h:47` | `#define CL_NORMAL_LINE_RATIO` |
| `FREEDOM_CSS_LENGTH_H` | macro | `include/css_length.h:2` | `#define FREEDOM_CSS_LENGTH_H` |
| `cl_cq_rewrite` | function | `include/css_length.h:280` | `size_t cl_cq_rewrite(const char *s, double w, double h, double fw, double fh, char *out, size_t cap);` |
| `cl_ctx` | struct | `include/css_length.h:93` | `` |
| `cl_has_cq_units` | function | `include/css_length.h:284` | `int cl_has_cq_units(const char *s);` |
| `cl_is_length_unit` | function | `include/css_length.h:258` | `int cl_is_length_unit(const char *unit, size_t unit_len);` |
| `cl_lp` | struct | `include/css_length.h:141` | `` |
| `cl_number` | function | `include/css_length.h:242` | `int cl_number(const char *s, double *out, const char **endp);` |
| `cl_status` | enum | `include/css_length.h:70` | `` |
| `cl_unit_font_ratio` | function | `include/css_length.h:194` | `double cl_unit_font_ratio(const char *unit, size_t unit_len);` |
| `cl_unit_is_font_relative` | function | `include/css_length.h:169` | `* cl_unit_is_font_relative() draws. */ /* * Re-fits a resolved length to a different font-size: * * used = px + em *...` |
| `font` | function | `include/css_length.h:43` | `* painter measures it per font (gui/bui_text.c);` |
| `font_size` | type_alias | `include/css_length.h:93` | `typedef struct cl_ctx { double font_size;` |
| `here` | function | `include/css_length.h:198` | `* Every input cl_resolve accepts resolves identically here (with has_pct 0);` |
| `length` | function | `include/css_length.h:218` | `* * A basis that is not a usable length (negative, zero, non-finite) contributes * nothing, but the absolute...` |
| `prelude` | function | `include/css_length.h:108` | `* correct context for a media query prelude (whose `em` is defined to use the * initial font size, never the...` |
| `px` | type_alias | `include/css_length.h:141` | `typedef struct cl_lp { double px;` |
| `CM_LAYERS` | macro | `include/css_mask.h:12` | `#define CM_LAYERS` |
| `FREEDOM_CSS_MASK_H` | macro | `include/css_mask.h:2` | `#define FREEDOM_CSS_MASK_H` |
| `cm_clip` | enum | `include/css_mask.h:15` | `` |
| `cm_comp` | enum | `include/css_mask.h:14` | `` |
| `cm_decode_layer` | function | `include/css_mask.h:36` | `void cm_decode_layer(int meta, int alphas, int poss, cm_layer *out);` |
| `cm_encode_layer` | function | `include/css_mask.h:35` | `void cm_encode_layer(const cm_layer *l, int *meta, int *alphas, int *poss);` |
| `cm_is_mask_prop` | function | `include/css_mask.h:28` | `int cm_is_mask_prop(const char *prop);` |
| `cm_layer` | struct | `include/css_mask.h:19` | `` |
| `kind` | type_alias | `include/css_mask.h:19` | `typedef struct cm_layer { int kind;` |
| `malformed` | function | `include/css_mask.h:31` | `* the value is unsupported or malformed (the caller drops the declaration). */ int cm_expand(const char *prop, const...` |
| `CMQ_CONTAINER_NAMES` | macro | `include/css_mq.h:37` | `#define CMQ_CONTAINER_NAMES` |
| `CMQ_MAX_DEPTH` | macro | `include/css_mq.h:16` | `#define CMQ_MAX_DEPTH` |
| `CMQ_TOK_MAX` | macro | `include/css_mq.h:17` | `#define CMQ_TOK_MAX` |
| `FREEDOM_CSS_MQ_H` | macro | `include/css_mq.h:2` | `#define FREEDOM_CSS_MQ_H` |
| `cmq_container` | struct | `include/css_mq.h:41` | `` |
| `cmq_container_decl` | function | `include/css_mq.h:63` | `int cmq_container_decl(const char *prop, const char *val, int *type, unsigned names[CMQ_CONTAINER_NAMES], int...` |
| `cmq_container_surely` | function | `include/css_mq.h:34` | `int cmq_container_surely(const char *s, size_t len, int max_width);` |
| `cmq_env` | struct | `include/css_mq.h:19` | `` |
| `cmq_matches` | function | `include/css_mq.h:28` | `int cmq_matches(const char *s, size_t len, const cmq_env *env);` |
| `cmq_name_hash` | function | `include/css_mq.h:50` | `unsigned cmq_name_hash(const char *s, size_t n);` |
| `names` | type_alias | `include/css_mq.h:41` | `typedef struct cmq_container { unsigned names[CMQ_CONTAINER_NAMES];` |
| `width_px` | type_alias | `include/css_mq.h:18` | `typedef struct cmq_env { int width_px;` |
| `CN_MAX_DEPTH` | macro | `include/css_nest.h:18` | `#define CN_MAX_DEPTH` |
| `CN_MAX_OUT_FACTOR` | macro | `include/css_nest.h:20` | `#define CN_MAX_OUT_FACTOR` |
| `CN_MAX_SELECTORS` | macro | `include/css_nest.h:19` | `#define CN_MAX_SELECTORS` |
| `CN_OUT_SLACK` | macro | `include/css_nest.h:21` | `#define CN_OUT_SLACK` |
| `FREEDOM_CSS_NEST_H` | macro | `include/css_nest.h:10` | `#define FREEDOM_CSS_NEST_H` |
| `cn_has_nesting` | function | `include/css_nest.h:27` | `int cn_has_nesting(const char *css, size_t len);` |
| `cn_status` | enum | `include/css_nest.h:23` | `` |
| `CSEL_ATTRS_KNOWN` | macro | `include/css_select.h:256` | `#define CSEL_ATTRS_KNOWN` |
| `CSEL_FOLD_MARK` | macro | `include/css_select.h:280` | `#define CSEL_FOLD_MARK` |
| `CSEL_FOLD_PREFIX` | macro | `include/css_select.h:279` | `#define CSEL_FOLD_PREFIX` |
| `CSEL_IDENT_SCRATCH` | macro | `include/css_select.h:281` | `#define CSEL_IDENT_SCRATCH` |
| `CSEL_IS_MAX_ALT` | macro | `include/css_select.h:220` | `#define CSEL_IS_MAX_ALT` |
| `CSEL_IS_TEXT_MAX` | macro | `include/css_select.h:219` | `#define CSEL_IS_TEXT_MAX` |
| `CSEL_SUB_IS_ARG` | macro | `include/css_select.h:131` | `#define CSEL_SUB_IS_ARG(sub)` |
| `CSS_MAX_CLASSES_PER_SEL` | macro | `include/css_select.h:32` | `#define CSS_MAX_CLASSES_PER_SEL` |
| `CSS_MAX_SUB_SELS` | macro | `include/css_select.h:92` | `#define CSS_MAX_SUB_SELS` |
| `CSS_SUB_MAX_ATTRS` | macro | `include/css_select.h:93` | `#define CSS_SUB_MAX_ATTRS` |
| `CSS_SUB_MAX_PSEUDOS` | macro | `include/css_select.h:94` | `#define CSS_SUB_MAX_PSEUDOS` |
| `CSS_TOK_MAX` | macro | `include/css_select.h:27` | `#define CSS_TOK_MAX` |
| `CSS_VAL_TOK_MAX` | macro | `include/css_select.h:31` | `#define CSS_VAL_TOK_MAX` |
| `FREEDOM_CSS_SELECT_H` | macro | `include/css_select.h:2` | `#define FREEDOM_CSS_SELECT_H` |
| `comb` | type_alias | `include/css_select.h:164` | `typedef struct css_sel { int comb[CSS_MAX_COMPOUNDS];` |
| `conservative` | function | `include/css_select.h:266` | `* Pure and conservative (anything unrecognised answers 1). A selector that answers 0 matches * from the element's...` |
| `csel_anc_reject` | function | `include/css_select.h:258` | `static inline int csel_anc_reject(const css_sel *sel, const css_element *el)` |
| `csel_attr_value_ok` | function | `include/css_select.h:298` | `int csel_attr_value_ok(const css_attr_match *am, const char *v);` |
| `csel_ci_eq` | function | `include/css_select.h:318` | `static inline int csel_ci_eq(const char *a, const char *b)` |
| `csel_ci_starts` | function | `include/css_select.h:327` | `static inline int csel_ci_starts(const char *a, const char *p)` |
| `csel_compact_dup` | function | `include/css_select.h:200` | `css_sel *csel_compact_dup(const css_sel *sel);` |
| `csel_compact_size` | function | `include/css_select.h:195` | `size_t csel_compact_size(int nparts);` |
| `csel_decl_end` | function | `include/css_select.h:310` | `size_t csel_decl_end(const char *s, size_t i, size_t b, int stop_brace);` |
| `csel_element_attr_bits` | function | `include/css_select.h:257` | `unsigned long long csel_element_attr_bits(const css_element *e);` |
| `csel_element_feature_bits` | function | `include/css_select.h:253` | `unsigned long long csel_element_feature_bits(const css_element *e);` |
| `csel_emit_utf8` | function | `include/css_select.h:284` | `size_t csel_emit_utf8(unsigned int cp, char *out);` |
| `csel_escape_len` | function | `include/css_select.h:288` | `size_t csel_escape_len(const char *s, size_t i, size_t b);` |
| `csel_expand_is` | function | `include/css_select.h:225` | `int csel_expand_is(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap, size_t *nout);` |
| `csel_has_matches` | function | `include/css_select.h:303` | `int csel_has_matches(const css_sel *sel, const css_pseudo_match *pm, const void *dom_node);` |
| `csel_ident_ch` | function | `include/css_select.h:355` | `static inline int csel_ident_ch(char c)` |
| `csel_ident_eq` | function | `include/css_select.h:292` | `int csel_ident_eq(const char *stored, const char *tok, size_t tlen);` |
| `csel_ident_fold` | function | `include/css_select.h:290` | `void csel_ident_fold(const char *src, size_t len, char *dst);` |
| `csel_is_alt` | struct | `include/css_select.h:221` | `` |
| `csel_is_shadow_scoped` | function | `include/css_select.h:229` | `int csel_is_shadow_scoped(const css_sel *sel);` |
| `csel_lower_ch` | function | `include/css_select.h:314` | `static inline char csel_lower_ch(char c)` |
| `csel_matches` | function | `include/css_select.h:245` | `int csel_matches(const css_sel *sel, const css_element *el, const char *target_id, int allow_pseudo_el, int...` |
| `csel_node_state` | function | `include/css_select.h:305` | `unsigned csel_node_state(const void *dom_node);` |
| `csel_parse` | function | `include/css_select.h:204` | `int csel_parse(const char *s, size_t a, size_t b, css_sel *sel);` |
| `csel_read_ident` | function | `include/css_select.h:295` | `int csel_read_ident(const char *s, size_t *ip, size_t b, char *dst, int lower);` |
| `csel_span_eq` | function | `include/css_select.h:336` | `static inline int csel_span_eq(const char *a, const char *b, size_t n, int ci)` |
| `csel_state_hit` | function | `include/css_select.h:236` | `int csel_state_hit(const css_sel *sel, unsigned bits, const css_element *el);` |
| `csel_sub_class` | function | `include/css_select.h:128` | `int csel_sub_class(const css_sub_sel *sub, int k, char *out);` |
| `csel_substr` | function | `include/css_select.h:347` | `static inline int csel_substr(const char *hay, const char *needle, int ci)` |
| `csel_unescape` | function | `include/css_select.h:286` | `void csel_unescape(char *dst, size_t cap, const char *src, size_t n);` |

Next: [SYMBOLS_p8.md](SYMBOLS_p8.md)
