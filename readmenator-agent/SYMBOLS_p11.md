# Symbols (page 11 of 26)
Previous: [SYMBOLS_p10.md](SYMBOLS_p10.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `parse_lab_family` | function | `src/css_color.c:643` | `static int parse_lab_family(const char *s, cc_rgb *out)` |
| `parse_named` | function | `src/css_color.c:715` | `static int parse_named(const char *s, cc_rgb *out)` |
| `span` | function | `src/css_color.c:431` | `* span (when a slash is present) into ab/ae, and returns the component count,  * or -1. Bounded: ...` |
| `srgb_encode` | function | `src/css_color.c:609` | `static unsigned char srgb_encode(double lin)` |
| `strncmp` | function | `src/css_color.c:743` | `strncmp(buf, "oklab(", 6) == 0 \|\| strncmp(buf, "oklch(", 6) == 0)` |
| `v` | type_alias | `src/css_color.c:222` | `typedef struct cc_cv { double v;` |
| `CCM_NPROPS` | macro | `src/css_computed.c:335` | `#define CCM_NPROPS` |
| `LEN_FIELD` | macro | `src/css_computed.c:250` | `#define LEN_FIELD(NAME, FIELD, UNSET)` |
| `NAME` | function | `src/css_computed.c:251` | `static size_t NAME(const ccm_input *in, char *out, size_t cap)` |
| `ccm_get` | function | `src/css_computed.c:337` | `size_t ccm_get(const ccm_input *in, const char *prop, char *out, size_t cap)` |
| `ccm_prop` | struct | `src/css_computed.c:303` | `` |
| `ccm_property_count` | function | `src/css_computed.c:350` | `size_t ccm_property_count(void)` |
| `ccm_property_name` | function | `src/css_computed.c:352` | `const char *ccm_property_name(size_t i)` |
| `ccm_ua_display` | function | `src/css_computed.c:49` | `const char *ccm_ua_display(const char *tag)` |
| `f_align_items` | function | `src/css_computed.c:154` | `static size_t f_align_items(const ccm_input *in, char *out, size_t cap)` |
| `f_background_color` | function | `src/css_computed.c:225` | `static size_t f_background_color(const ccm_input *in, char *out, size_t cap)` |
| `f_border_bottom_style` | function | `src/css_computed.c:289` | `static size_t f_border_bottom_style(const ccm_input *in, char *out, size_t cap)` |
| `f_border_left_style` | function | `src/css_computed.c:292` | `static size_t f_border_left_style(const ccm_input *in, char *out, size_t cap)` |
| `f_border_right_style` | function | `src/css_computed.c:286` | `static size_t f_border_right_style(const ccm_input *in, char *out, size_t cap)` |
| `f_border_style` | function | `src/css_computed.c:244` | `static size_t f_border_style(int v, char *out, size_t cap)` |
| `f_border_top_style` | function | `src/css_computed.c:283` | `static size_t f_border_top_style(const ccm_input *in, char *out, size_t cap)` |
| `f_box_sizing` | function | `src/css_computed.c:133` | `static size_t f_box_sizing(const ccm_input *in, char *out, size_t cap)` |
| `f_clear` | function | `src/css_computed.c:113` | `static size_t f_clear(const ccm_input *in, char *out, size_t cap)` |
| `f_color` | function | `src/css_computed.c:220` | `static size_t f_color(const ccm_input *in, char *out, size_t cap)` |
| `f_cursor` | function | `src/css_computed.c:160` | `static size_t f_cursor(const ccm_input *in, char *out, size_t cap)` |
| `f_display` | function | `src/css_computed.c:77` | `static size_t f_display(const ccm_input *in, char *out, size_t cap)` |
| `f_flex_direction` | function | `src/css_computed.c:138` | `static size_t f_flex_direction(const ccm_input *in, char *out, size_t cap)` |
| `f_flex_grow` | function | `src/css_computed.c:296` | `static size_t f_flex_grow(const ccm_input *in, char *out, size_t cap)` |
| `f_flex_shrink` | function | `src/css_computed.c:299` | `static size_t f_flex_shrink(const ccm_input *in, char *out, size_t cap)` |
| `f_flex_wrap` | function | `src/css_computed.c:143` | `static size_t f_flex_wrap(const ccm_input *in, char *out, size_t cap)` |
| `f_float` | function | `src/css_computed.c:108` | `static size_t f_float(const ccm_input *in, char *out, size_t cap)` |
| `f_font_family` | function | `src/css_computed.c:184` | `static size_t f_font_family(const ccm_input *in, char *out, size_t cap)` |
| `f_font_size` | function | `src/css_computed.c:208` | `static size_t f_font_size(const ccm_input *in, char *out, size_t cap)` |
| `f_font_style` | function | `src/css_computed.c:176` | `static size_t f_font_style(const ccm_input *in, char *out, size_t cap)` |
| `f_font_weight` | function | `src/css_computed.c:180` | `static size_t f_font_weight(const ccm_input *in, char *out, size_t cap)` |
| `f_gap` | function | `src/css_computed.c:271` | `static size_t f_gap(const ccm_input *in, char *out, size_t cap)` |
| `f_justify` | function | `src/css_computed.c:148` | `static size_t f_justify(const ccm_input *in, char *out, size_t cap)` |
| `f_line_height` | function | `src/css_computed.c:214` | `static size_t f_line_height(const ccm_input *in, char *out, size_t cap)` |
| `f_opacity` | function | `src/css_computed.c:231` | `static size_t f_opacity(const ccm_input *in, char *out, size_t cap)` |
| `f_overflow_x` | function | `src/css_computed.c:118` | `static size_t f_overflow_x(const ccm_input *in, char *out, size_t cap)` |
| `f_overflow_y` | function | `src/css_computed.c:123` | `static size_t f_overflow_y(const ccm_input *in, char *out, size_t cap)` |
| `f_position` | function | `src/css_computed.c:98` | `static size_t f_position(const ccm_input *in, char *out, size_t cap)` |
| `f_text_align` | function | `src/css_computed.c:128` | `static size_t f_text_align(const ccm_input *in, char *out, size_t cap)` |
| `f_text_transform` | function | `src/css_computed.c:171` | `static size_t f_text_transform(const ccm_input *in, char *out, size_t cap)` |
| `f_visibility` | function | `src/css_computed.c:103` | `static size_t f_visibility(const ccm_input *in, char *out, size_t cap)` |
| `f_white_space` | function | `src/css_computed.c:166` | `static size_t f_white_space(const ccm_input *in, char *out, size_t cap)` |
| `f_z_index` | function | `src/css_computed.c:239` | `static size_t f_z_index(const ccm_input *in, char *out, size_t cap)` |
| `put` | function | `src/css_computed.c:9` | `static size_t put(char *out, size_t cap, const char *s)` |
| `put_enum` | function | `src/css_computed.c:42` | `static size_t put_enum(char *out, size_t cap, int v, const char *const *names, size_t n,         ...` |
| `put_len` | function | `src/css_computed.c:37` | `static size_t put_len(char *out, size_t cap, int v, const char *unset_text)` |
| `put_rgb` | function | `src/css_computed.c:26` | `static size_t put_rgb(char *out, size_t cap, int rgb, int alpha_pct)` |
| `putf` | function | `src/css_computed.c:17` | `static size_t putf(char *out, size_t cap, const char *fmt, ...)` |
| `CNT_FIELD_SEP` | macro | `src/css_counter.c:14` | `#define CNT_FIELD_SEP` |
| `CNT_ITEM_END` | macro | `src/css_counter.c:13` | `#define CNT_ITEM_END` |
| `CNT_SEQ_MARK` | macro | `src/css_counter.c:12` | `#define CNT_SEQ_MARK` |
| `CNT_STR_MAX` | macro | `src/css_counter.c:16` | `#define CNT_STR_MAX` |
| `CNT_VALUE_LIMIT` | macro | `src/css_counter.c:15` | `#define CNT_VALUE_LIMIT` |
| `ci_eq` | function | `src/css_counter.c:34` | `static int ci_eq(const char *a, const char *b)` |
| `clampv` | function | `src/css_counter.c:375` | `static int clampv(long v)` |
| `cnt_format` | function | `src/css_counter.c:120` | `size_t cnt_format(int style, long value, char *out, size_t cap)` |
| `cnt_hash` | function | `src/css_counter.c:18` | `unsigned cnt_hash(const char *name, size_t len)` |
| `cnt_increment` | function | `src/css_counter.c:392` | `void cnt_increment(cnt_state *s, int depth, const cnt_decl *d, int n)` |
| `cnt_inst` | struct | `src/css_counter.c:359` | `` |
| `cnt_is_marker` | function | `src/css_counter.c:272` | `int cnt_is_marker(const char *s)` |
| `cnt_leave` | function | `src/css_counter.c:421` | `void cnt_leave(cnt_state *s, int depth)` |
| `cnt_parse_content` | function | `src/css_counter.c:286` | `int cnt_parse_content(const char *val, char *out, size_t cap)` |
| `cnt_parse_decls` | function | `src/css_counter.c:59` | `int cnt_parse_decls(const char *val, int dflt, cnt_decl out[CNT_MAX_DECL])` |
| `cnt_reset` | function | `src/css_counter.c:379` | `void cnt_reset(cnt_state *s, int depth, const cnt_decl *d, int n)` |
| `cnt_resolve` | function | `src/css_counter.c:426` | `size_t cnt_resolve(const cnt_state *s, const char *marker, cnt_attr_fn attr, void *ctx,          ...` |
| `cnt_set` | function | `src/css_counter.c:407` | `void cnt_set(cnt_state *s, int depth, const cnt_decl *d, int n)` |
| `cnt_state` | struct | `src/css_counter.c:361` | `` |
| `cnt_state_free` | function | `src/css_counter.c:367` | `void cnt_state_free(cnt_state *s)` |
| `cnt_state_new` | function | `src/css_counter.c:366` | `cnt_state *cnt_state_new(void)` |
| `has_counter_fn` | function | `src/css_counter.c:276` | `static int has_counter_fn(const char *v)` |
| `is_ident_char` | function | `src/css_counter.c:32` | `static int is_ident_char(unsigned char c)` |
| `is_ident_start` | function | `src/css_counter.c:29` | `static int is_ident_start(unsigned char c)` |
| `is_ws` | function | `src/css_counter.c:27` | `static int is_ws(char c)` |
| `put` | function | `src/css_counter.c:102` | `static size_t put(char *out, size_t cap, size_t o, const char *s)` |
| `read_string` | function | `src/css_counter.c:201` | `static const char *read_string(const char *p, char *dst, size_t cap)` |
| `sink` | struct | `src/css_counter.c:190` | `` |
| `sk_char` | function | `src/css_counter.c:192` | `static void sk_char(sink *k, char c)` |
| `sk_str` | function | `src/css_counter.c:196` | `static void sk_str(sink *k, const char *s)` |
| `split_args` | function | `src/css_counter.c:238` | `static int split_args(const char *a, const char *b, char (*f)[CNT_STR_MAX], int max)` |
| `style_of` | function | `src/css_counter.c:174` | `static int style_of(const char *name)` |
| `top_of` | function | `src/css_counter.c:369` | `static cnt_inst *top_of(cnt_state *s, unsigned name)` |
| `utf8_put` | function | `src/css_counter.c:107` | `static void utf8_put(char *buf, unsigned cp)` |
| `valid_name` | function | `src/css_counter.c:45` | `static int valid_name(const char *s, size_t n)` |
| `drop_copy_text` | function | `src/css_dispatch.c:1039` | `static void drop_copy_text(char *dst, size_t cap, const char *src)` |
| `drop_record` | function | `src/css_dispatch.c:1058` | `void drop_record(css_drop_log *log, const char *prop, const char *val, int cause)` |
| `emit_scroll_side` | function | `src/css_dispatch.c:92` | `static int emit_scroll_side(css_decl *dst, int cap, int slot, const char *v, int padding)` |
| `here` | function | `src/css_dispatch.c:683` | `* servers have no form here (fail closed). */ int o = csel_ci_eq(val, "none") ? CSS_SVG_PAINT_NONE : interp_color(val);` |
| `interpret_prop` | function | `src/css_dispatch.c:1104` | `int interpret_prop(const char *prop, const char *val, css_decl *dst, int cap,                    ...` |
| `interpret_prop_dispatch` | function | `src/css_dispatch.c:134` | `static int interpret_prop_dispatch(const char *prop, const char *val, css_decl *dst, int cap,    ...` |
| `interpret_prop_value` | function | `src/css_dispatch.c:1010` | `static int interpret_prop_value(const char *prop, const char *val, css_decl *dst, int cap,       ...` |
| `is_inert_prop` | function | `src/css_dispatch.c:67` | `static int is_inert_prop(const char *prop)` |
| `multiplying` | function | `src/css_dispatch.c:14` | `* instead of the two multiplying (no page measured needs both on one element).  * A third (z) com...` |
| `raw_add` | function | `src/css_dispatch.c:1084` | `int raw_add(css_sheet *sh, const char *a, size_t al, const char *b, size_t bl)` |
| `sentinel` | function | `src/css_dispatch.c:464` | `* cascade carries as the currentColor sentinel (in `color` the two are the * same thing);` |
| `settle_wide_font` | function | `src/css_dispatch.c:990` | `static void settle_wide_font(const char *val, css_decl *d, int n)` |
| `slots` | function | `src/css_dispatch.c:324` | `* expand to several slots (border / box-shadow / outline / flex). */ if (strcmp(prop, "top") == 0) return...` |
| `wide_claim` | function | `src/css_dispatch.c:951` | `static int wide_claim(const char *prop, css_decl *dst, int cap,                       char (*urlt...` |
| `written` | function | `src/css_dispatch.c:100` | `* sides must parse or nothing is written (a shorthand is atomic). */ static int expand_scroll_box...` |
| `anim_easing_iv` | function | `src/css_expand.c:396` | `int anim_easing_iv(const char *tok)` |
| `axis` | function | `src/css_expand.c:741` | `* bare center displaces it to the free axis (`center right` = x:right, y:center).  * Any other co...` |
| `blur` | function | `src/css_expand.c:690` | `* The painter consumes only blur(Npx), but ONE value owns the slot, as with `filter`: * `none` or a valid list...` |
| `cap` | function | `src/css_expand.c:964` | `* string past the cap (emit_content): a conforming declaration must not * count as a discard just because an icon...` |
| `content_drop_alt` | function | `src/css_expand.c:1023` | `static void content_drop_alt(char *v)` |
| `content_string_end` | function | `src/css_expand.c:1013` | `static const char *content_string_end(const char *p)` |
| `declaration` | function | `src/css_expand.c:428` | `* declaration (precedent: expand_filter);` |
| `easing_steps` | function | `src/css_expand.c:374` | `static int easing_steps(const char *tok)` |
| `emit_content` | function | `src/css_expand.c:897` | `static int emit_content(css_decl *dst, int cap, const char *str,                         char (*c...` |
| `emit_radius_corner` | function | `src/css_expand.c:63` | `int emit_radius_corner(css_decl *dst, int cap, int slot, const char *val)` |
| `empty` | function | `src/css_expand.c:1051` | `* the slot with an explicit empty (ival -1) instead of dropping, or a * lower-priority string would leak through and...` |
| `expand_animation` | function | `src/css_expand.c:429` | `int expand_animation(const char *val, css_decl *dst, int cap)` |
| `expand_backdrop_filter` | function | `src/css_expand.c:695` | `int expand_backdrop_filter(const char *val, css_decl *dst, int cap)` |
| `expand_bg_size` | function | `src/css_expand.c:857` | `int expand_bg_size(const char *val, css_decl *dst, int cap)` |
| `expand_column_rule` | function | `src/css_expand.c:249` | `int expand_column_rule(const char *val, css_decl *dst, int cap)` |
| `expand_columns` | function | `src/css_expand.c:196` | `int expand_columns(const char *val, css_decl *dst, int cap)` |
| `expand_content` | function | `src/css_expand.c:1042` | `int expand_content(const char *decl, css_decl *dst, int cap,                           char (*con...` |
| `expand_content_attr` | function | `src/css_expand.c:909` | `static int expand_content_attr(const char *val, css_decl *dst, int cap,                          ...` |
| `expand_counter_decls` | function | `src/css_expand.c:995` | `int expand_counter_decls(const char *prop, const char *val, css_decl *dst, int cap,              ...` |
| `expand_flex_flow` | function | `src/css_expand.c:227` | `int expand_flex_flow(const char *val, css_decl *dst, int cap)` |
| `expand_grid_area` | function | `src/css_expand.c:1166` | `int expand_grid_area(const char *val, css_decl *dst, int cap)` |
| `expand_grid_area_lines` | function | `src/css_expand.c:1132` | `static int expand_grid_area_lines(const char *val, css_decl *dst, int cap)` |
| `expand_grid_areas` | function | `src/css_expand.c:1104` | `int expand_grid_areas(const char *val, css_decl *dst, int cap,                              char ...` |
| `expand_grid_line` | function | `src/css_expand.c:1157` | `int expand_grid_line(const char *val, css_decl *dst, int cap, int p_start, int p_end)` |
| `expand_grid_template` | function | `src/css_expand.c:1205` | `int expand_grid_template(const char *val, css_decl *dst, int cap,                                ...` |
| `expand_outline` | function | `src/css_expand.c:147` | `int expand_outline(const char *val, css_decl *dst, int cap)` |
| `filter_paren_body` | function | `src/css_expand.c:290` | `static const char *filter_paren_body(char *tok, const char *fn, size_t fnlen)` |
| `interp_bc_tok` | function | `src/css_expand.c:76` | `int interp_bc_tok(const char *t, int *o)` |
| `interp_border_color` | function | `src/css_expand.c:75` | `int interp_border_color(const char *v)` |
| `interp_bs_tok` | function | `src/css_expand.c:72` | `int interp_bs_tok(const char *t, int *o)` |
| `interp_bw_tok` | function | `src/css_expand.c:71` | `int interp_bw_tok(const char *t, int *o)` |
| `interp_bwidth1` | function | `src/css_expand.c:21` | `int interp_bwidth1(const char *v)` |
| `interp_column_count` | function | `src/css_expand.c:173` | `int interp_column_count(const char *v)` |
| `interp_column_width` | function | `src/css_expand.c:185` | `int interp_column_width(const char *v)` |
| `interp_filter_deg` | function | `src/css_expand.c:275` | `static int interp_filter_deg(const char *s)` |
| `interp_filter_pct` | function | `src/css_expand.c:261` | `static int interp_filter_pct(const char *s)` |
| `interp_outline_style` | function | `src/css_expand.c:142` | `int interp_outline_style(const char *v)` |
| `interp_time_ms` | function | `src/css_expand.c:30` | `int interp_time_ms(const char *v)` |
| `is_anim_ident` | function | `src/css_expand.c:413` | `static int is_anim_ident(const char *tok)` |
| `item` | function | `src/css_expand.c:303` | `* timing list takes its first item (CSS Animations/Transitions 1: with one  * transition/animatio...` |
| `order` | function | `src/css_expand.c:655` | `* declaration order (dx, dy, optional blur >= 0);` |
| `LIST` | function | `src/css_expand_fx.c:632` | `* transform FUNCTION LIST (CSS Transforms 1 3). * * Contract: space-separated functions apply in order and compose...` |
| `box_shadow_layer` | function | `src/css_expand_fx.c:14` | `static int box_shadow_layer(const char *val, size_t len, int out[6])` |
| `column` | function | `src/css_expand_fx.c:115` | `* column (`flex: 1 1 0%`);` |
| `copy_trim` | function | `src/css_expand_fx.c:286` | `size_t copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)` |
| `declaration` | function | `src/css_expand_fx.c:50` | `* invalid layer drops the whole declaration (fail closed). `none` is an explicit  * no-shadow. ur...` |
| `expand_clip_path` | function | `src/css_expand_fx.c:1323` | `int expand_clip_path(const char *val, css_decl *dst, int cap)` |
| `expand_flex` | function | `src/css_expand_fx.c:136` | `int expand_flex(const char *val, css_decl *dst, int cap)` |
| `expand_gap` | function | `src/css_expand_fx.c:1220` | `int expand_gap(const char *val, css_decl *dst, int cap)` |
| `expand_transform_list` | function | `src/css_expand_fx.c:957` | `* LISTS compose in order through expand_transform_list (CSS Transforms 1 3);` |
| `expand_transform_origin` | function | `src/css_expand_fx.c:1188` | `int expand_transform_origin(const char *val, css_decl *dst, int cap)` |
| `font_list_alias` | function | `src/css_expand_fx.c:1370` | `void font_list_alias(const css_sheet *sheet, const char *ls, char *out, size_t cap)` |
| `font_list_norm` | function | `src/css_expand_fx.c:1404` | `static int font_list_norm(const char *val, char *out, size_t cap)` |
| `function` | function | `src/css_expand_fx.c:961` | `* transform function (perspective/rotate3d/...), or unparseable syntax,  * rejects the WHOLE decl...` |
| `has_double_dash` | function | `src/css_expand_fx.c:352` | `int has_double_dash(const char *p, size_t n)` |
| `interp_align_kw` | function | `src/css_expand_fx.c:181` | `int interp_align_kw(const char *v, int allow_auto, int allow_dist)` |
| `interp_box_orient` | function | `src/css_expand_fx.c:223` | `int interp_box_orient(const char *v)` |
| `interp_flex_basis` | function | `src/css_expand_fx.c:102` | `int interp_flex_basis(const char *v, int *out)` |
| `interp_flex_direction` | function | `src/css_expand_fx.c:205` | `int interp_flex_direction(const char *v)` |
| `interp_flex_factor` | function | `src/css_expand_fx.c:92` | `int interp_flex_factor(const char *v)` |
| `interp_flex_line_pack` | function | `src/css_expand_fx.c:250` | `int interp_flex_line_pack(const char *v)` |
| `interp_flex_wrap` | function | `src/css_expand_fx.c:260` | `int interp_flex_wrap(const char *v)` |
| `interp_grid_flow` | function | `src/css_expand_fx.c:268` | `int interp_grid_flow(const char *v)` |
| `matrix` | function | `src/css_expand_fx.c:543` | `* * Contract: the matrix() branch's math, shared so the single-function and * list paths cannot disagree. Skew lands...` |
| `origin_component` | function | `src/css_expand_fx.c:1162` | `static int origin_component(const char *tok, int axis, int *out)` |
| `parse_angle_deg` | function | `src/css_expand_fx.c:954` | `* parse_angle_deg (any of deg/grad/rad/turn, fractional allowed, rounded to * whole degrees);` |
| `parse_matrix6` | function | `src/css_expand_fx.c:596` | `static int parse_matrix6(const char *p, size_t argn, double m6[6])` |
| `parse_numlist` | function | `src/css_expand_fx.c:573` | `static int parse_numlist(const char *p, size_t argn, double *m6, int count)` |
| `property` | function | `src/css_expand_fx.c:1279` | `* error drops the whole property (fail closed). */ int expand_clip(const char *val, css_decl *dst...` |
| `selector_matches_root` | function | `src/css_expand_fx.c:409` | `int selector_matches_root(const char *s, size_t a, size_t b, const css_media *m,                 ...` |
| `shorthand` | function | `src/css_expand_fx.c:1244` | `* An uninterpretable token drops the whole shorthand (fail closed). */ int expand_place(const cha...` |
| `shorthand` | function | `src/css_expand_fx.c:1491` | `* generic bucket keeps the rest of the shorthand (same net effect as the  * font-family longhand ...` |
| `split_top_args` | function | `src/css_expand_fx.c:609` | `static int split_top_args(const char *s, size_t n, size_t *starts, size_t *stops,                ...` |
| `strip_important` | function | `src/css_expand_fx.c:305` | `int strip_important(char *val)` |
| `subject_may_be_root` | function | `src/css_expand_fx.c:361` | `static int subject_may_be_root(const char *s, size_t a, size_t b, const char *root_scope)` |
| `tr_decompose` | function | `src/css_expand_fx.c:550` | `static int tr_decompose(const double m[6], int *tx, int *ty, int *rot,                         in...` |
| `tr_mul` | function | `src/css_expand_fx.c:530` | `static void tr_mul(double out[6], const double l[6], const double r[6])` |
| `translate3d` | function | `src/css_expand_fx.c:639` | `* translate3d()/translateZ() flatten to their 2D projection (a 2D engine  * renders z as nothing,...` |
| `translateX` | function | `src/css_expand_fx.c:950` | `* translateX()/translateY() offsets in px via interp_len (allow_auto=0 -- %, * viewport units and bare non-calc...` |
| `translateZ` | function | `src/css_expand_fx.c:959` | `* translateZ(), rotateX(0) and rotateY(0) emit the identity (with the stacking * context Firefox builds);` |
| `var` | function | `src/css_expand_fx.c:330` | `* cvr_resolve then substitutes var() references when a declaration's value is  * interpreted (par...` |
| `writing` | function | `src/css_expand_fx.c:1448` | `* Wide keywords claim BOTH slots without writing (inheritance then flows, as  * the tail does for...` |
| `CG_RAD_FLOOR` | macro | `src/css_gradient.c:833` | `#define CG_RAD_FLOOR` |
| `CG_RAD_PM_MAX` | macro | `src/css_gradient.c:676` | `#define CG_RAD_PM_MAX` |
| `CG_RAD_PX_MAX` | macro | `src/css_gradient.c:677` | `#define CG_RAD_PX_MAX` |
| `CG_RAD_TOKENS` | macro | `src/css_gradient.c:675` | `#define CG_RAD_TOKENS` |
| `CG_SQRT2` | macro | `src/css_gradient.c:834` | `#define CG_SQRT2` |
| `CSS_GRAD_STOPS_MAX` | function | `src/css_gradient.c:241` | `* CSS_GRAD_STOPS_MAX (stops past the cap are kept out unvalidated), or 0 when  * the gradient fai...` |
| `bg_layer_tokens_ok` | function | `src/css_gradient.c:551` | `static int bg_layer_tokens_ok(const char *s)` |
| `cg_dmax` | function | `src/css_gradient.c:837` | `static double cg_dmax(double a, double b)` |
| `cg_dmin` | function | `src/css_gradient.c:836` | `static double cg_dmin(double a, double b)` |
| `cg_expand_background` | function | `src/css_gradient.c:591` | `int cg_expand_background(const char *val, css_decl *dst, int cap,                              ch...` |
| `cg_first_url` | function | `src/css_gradient.c:459` | `int cg_first_url(const char *val, char *out, size_t outcap)` |
| `cg_parse_linear` | function | `src/css_gradient.c:876` | `int cg_parse_linear(const char *fn, int *angle, int *colors, int *positions)` |
| `cg_parse_num` | function | `src/css_gradient.c:13` | `static int cg_parse_num(const char *s, double *out, const char **endp)` |
| `cg_parse_radial_prelude` | function | `src/css_gradient.c:751` | `int cg_parse_radial_prelude(const char *seg, cg_radial *out)` |
| `cg_radial_geometry` | function | `src/css_gradient.c:839` | `void cg_radial_geometry(const cg_radial *r, double w, double h,                         double *c...` |
| `cg_radial_len_px` | function | `src/css_gradient.c:827` | `double cg_radial_len_px(int enc, double dim)` |
| `cg_wide_keyword` | function | `src/css_gradient.c:18` | `static int cg_wide_keyword(const char *v)` |
| `conic_prelude` | function | `src/css_gradient.c:111` | `static int conic_prelude(const char *seg, int *angle)` |
| `declaration` | function | `src/css_gradient.c:544` | `* declaration (fail closed);` |
| `downstream` | function | `src/css_gradient.c:483` | `* happens downstream (render_doc.c), gated by caps.images like an <img>. */ int cg_expand_bg_imag...` |
| `emit_gradient` | function | `src/css_gradient.c:352` | `static int emit_gradient(css_decl *dst, int cap, int angle, int nstops,                          ...` |
| `emit_radial_geom` | function | `src/css_gradient.c:466` | `static int emit_radial_geom(css_decl *dst, int cap, const cg_radial *r)` |
| `find_gradient_call` | function | `src/css_gradient.c:77` | `static int find_gradient_call(const char *v, const char *fn, size_t *start,                      ...` |
| `find_radial_gradient` | function | `src/css_gradient.c:421` | `static int find_radial_gradient(const char *v, size_t *start, size_t *end,                       ...` |
| `grad_stop_pos` | function | `src/css_gradient.c:210` | `static int grad_stop_pos(const char *pp, int conic, const char **endp)` |
| `gradient` | function | `src/css_gradient.c:28` | `* or fewer than 2 stops drop the gradient (and, for the `background` shorthand,  * the whole decl...` |
| `pool` | function | `src/css_gradient.c:479` | `* pool (gradient explicitly reset);` |
| `rad_ieq` | function | `src/css_gradient.c:679` | `static int rad_ieq(const char *a, const char *b)` |
| `rad_is_len_start` | function | `src/css_gradient.c:708` | `static int rad_is_len_start(const char *t)` |
| `rad_len` | function | `src/css_gradient.c:687` | `static int rad_len(const char *tok, int *enc)` |
| `rad_parse_position` | function | `src/css_gradient.c:722` | `static int rad_parse_position(char (*tok)[CSS_TOK_MAX], int n, int *cx, int *cy)` |
| `rad_pos_kw` | function | `src/css_gradient.c:713` | `static int rad_pos_kw(const char *t, int *axis)` |
| `sRGB` | function | `src/css_gradient.c:154` | `* sRGB (spec/css_gradient.md §3b). */ static int strip_interp(char *seg)` |
| `abs_ok` | function | `src/css_import.c:353` | `static int abs_ok(const char *u)` |
| `ci_balanced` | function | `src/css_import.c:251` | `int ci_balanced(const char *css, size_t len)` |
| `ci_link_media` | function | `src/css_import.c:220` | `int ci_link_media(const char *m, size_t len, char *out, size_t cap)` |
| `ci_rebase_urls` | function | `src/css_import.c:359` | `int ci_rebase_urls(const char *css, size_t len, const char *base,                    ci_resolve_f...` |
| `ci_repair_braces` | function | `src/css_import.c:274` | `int ci_repair_braces(char *css, size_t len, size_t *missing)` |
| `ci_scan` | function | `src/css_import.c:156` | `size_t ci_scan(const char *css, size_t len, ci_import *out, size_t cap)` |
| `ci_wrap` | function | `src/css_import.c:194` | `int ci_wrap(const ci_import *im, char *open, size_t ocap, char *close, size_t ccap)` |
| `copy_trim` | function | `src/css_import.c:53` | `static int copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)` |
| `has_scheme` | function | `src/css_import.c:306` | `static int has_scheme(const char *r)` |
| `is_ident_ch` | function | `src/css_import.c:299` | `static int is_ident_ch(char c)` |
| `is_ident_char` | function | `src/css_import.c:21` | `static int is_ident_char(char c)` |
| `is_ws` | function | `src/css_import.c:8` | `static int is_ws(char c)` |
| `kw_at` | function | `src/css_import.c:13` | `static int kw_at(const char *s, size_t i, size_t e, const char *kw)` |
| `lower` | function | `src/css_import.c:10` | `static char lower(char c)` |
| `match_paren` | function | `src/css_import.c:79` | `static size_t match_paren(const char *s, size_t i, size_t e)` |
| `parse_prelude` | function | `src/css_import.c:97` | `static int parse_prelude(const char *s, size_t a, size_t b, ci_import *im)` |
| `read_string` | function | `src/css_import.c:64` | `static size_t read_string(const char *s, size_t a, size_t e, char *dst, size_t cap)` |
| `skip_ws` | function | `src/css_import.c:27` | `static size_t skip_ws(const char *s, size_t i, size_t e)` |
| `url_arg` | function | `src/css_import.c:322` | `static int url_arg(const char *s, size_t a, size_t e, char *ref, size_t cap, size_t *end)` |
| `add_bucket` | function | `src/css_index.c:106` | `static void add_bucket(const cix_index *idx, uint64_t k, cix_run *runs, size_t *nr)` |
| `build` | function | `src/css_index.c:47` | `static void build(const css_sel *arr, css_sel *const *ptrs, size_t n, cix_index *idx)` |
| `cix_build` | function | `src/css_index.c:166` | `void cix_build(const css_sel *sels, size_t n, cix_index *idx)` |
| `cix_build_ptrs` | function | `src/css_index.c:168` | `void cix_build_ptrs(css_sel *const *sels, size_t n, cix_index *idx)` |
| `cix_candidates` | function | `src/css_index.c:129` | `size_t cix_candidates(const cix_index *idx, const css_element *el,                       uint32_t...` |
| `cix_free` | function | `src/css_index.c:40` | `void cix_free(cix_index *idx)` |
| `cix_run` | struct | `src/css_index.c:98` | `` |
| `entry_cmp` | function | `src/css_index.c:34` | `static int entry_cmp(const void *a, const void *b)` |
| `key_of` | function | `src/css_index.c:11` | `static uint64_t key_of(int kind, const char *s, size_t n, int lower)` |
| `key_of_token` | function | `src/css_index.c:26` | `static uint64_t key_of_token(int kind, const char *tok)` |
| `lower_bound` | function | `src/css_index.c:86` | `static size_t lower_bound(const cix_index *idx, uint64_t k)` |
| `push` | function | `src/css_index.c:114` | `static int push(uint32_t **buf, size_t *cap, size_t *n, uint32_t v)` |
| `run_head` | function | `src/css_index.c:104` | `static uint32_t run_head(const cix_run *r)` |
| `AUTO_REJECT` | macro | `src/css_internal.h:221` | `#define AUTO_REJECT` |
| `AUTO_RESET` | macro | `src/css_internal.h:223` | `#define AUTO_RESET` |
| `AUTO_RESET_NONE` | macro | `src/css_internal.h:224` | `#define AUTO_RESET_NONE` |
| `AUTO_VALUE` | macro | `src/css_internal.h:222` | `#define AUTO_VALUE` |
| `CSS_ANIM_ITERS_FINITE_MAX` | macro | `src/css_internal.h:229` | `#define CSS_ANIM_ITERS_FINITE_MAX` |
| `CSS_ATTR_MARK` | macro | `src/css_internal.h:239` | `#define CSS_ATTR_MARK` |
| `CSS_ATTR_SEP` | macro | `src/css_internal.h:240` | `#define CSS_ATTR_SEP` |
| `CSS_CQ_TEXT_MAX` | macro | `src/css_internal.h:253` | `#define CSS_CQ_TEXT_MAX` |
| `CSS_DECL_SLOTS_MIN` | macro | `src/css_internal.h:69` | `#define CSS_DECL_SLOTS_MIN` |
| `CSS_INIT_DECLS` | macro | `src/css_internal.h:54` | `#define CSS_INIT_DECLS` |
| `CSS_INIT_RULES` | macro | `src/css_internal.h:70` | `#define CSS_INIT_RULES` |
| `CSS_INIT_SELS` | macro | `src/css_internal.h:53` | `#define CSS_INIT_SELS` |
| `CSS_INLINE_DECLS` | macro | `src/css_internal.h:72` | `#define CSS_INLINE_DECLS` |
| `CSS_MAX_CQ` | macro | `src/css_internal.h:252` | `#define CSS_MAX_CQ` |
| `CSS_MAX_FONT_FACES` | macro | `src/css_internal.h:178` | `#define CSS_MAX_FONT_FACES` |
| `CSS_MAX_RAW` | macro | `src/css_internal.h:93` | `#define CSS_MAX_RAW` |
| `CSS_MEDIA_MAX_DEPTH` | macro | `src/css_internal.h:257` | `#define CSS_MEDIA_MAX_DEPTH` |
| `CSS_SELS_PER_GROUP` | macro | `src/css_internal.h:71` | `#define CSS_SELS_PER_GROUP` |
| `CSS_VAR_POOL` | macro | `src/css_internal.h:281` | `#define CSS_VAR_POOL` |
| `CSS_WIDE_RESET` | macro | `src/css_internal.h:202` | `#define CSS_WIDE_RESET` |
| `FREEDOM_CSS_INTERNAL_H` | macro | `src/css_internal.h:7` | `#define FREEDOM_CSS_INTERNAL_H` |
| `P_META_CQSRC` | macro | `src/css_internal.h:90` | `#define P_META_CQSRC` |
| `P_META_CUSTOM` | macro | `src/css_internal.h:85` | `#define P_META_CUSTOM` |
| `P_META_VARSRC` | macro | `src/css_internal.h:86` | `#define P_META_VARSRC` |
| `anim_easing_iv` | function | `src/css_internal.h:402` | `int anim_easing_iv(const char *tok);` |
| `anim_iters` | function | `src/css_internal.h:308` | `int anim_iters(double d);` |
| `apply_decl` | function | `src/css_internal.h:476` | `void apply_decl(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv, const css_decl *d, int spec, int layer...` |
| `bg_alpha_of` | function | `src/css_internal.h:289` | `int bg_alpha_of(const char *v);` |
| `collect_custom_props_scoped` | function | `src/css_internal.h:466` | `void collect_custom_props_scoped(const char *s, size_t start, size_t end, const css_media *m, const char...` |
| `color_ok` | function | `src/css_internal.h:287` | `int color_ok(int c);` |
| `computed_font_size` | function | `src/css_internal.h:481` | `double computed_font_size(const css_style *o, const css_element *el);` |
| `copy_trim` | function | `src/css_internal.h:433` | `size_t copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap);` |
| `cq_holds` | function | `src/css_internal.h:465` | `int cq_holds(const css_sheet *sheet, int id, const cmq_container *scope);` |
| `css_cand` | struct | `src/css_internal.h:274` | `` |
| `css_cq` | struct | `src/css_internal.h:147` | `` |
| `css_decl` | function | `src/css_internal.h:97` | `* text and stores the INDEX in the css_decl (int-only, see P_BG_IMAGE_URL);` |
| `css_keyframe_stop` | struct | `src/css_internal.h:157` | `` |
| `css_match` | struct | `src/css_internal.h:268` | `` |
| `css_media_height` | function | `src/css_internal.h:471` | `int css_media_height(const css_media *m);` |
| `css_rule` | struct | `src/css_internal.h:108` | `` |
| `css_sheet` | struct | `src/css_internal.h:110` | `` |
| `css_wide_keyword` | function | `src/css_internal.h:288` | `int css_wide_keyword(const char *v);` |
| `drop_record` | function | `src/css_internal.h:457` | `void drop_record(css_drop_log *log, const char *prop, const char *val, int cause);` |
| `emit` | function | `src/css_internal.h:66` | `* * It must exceed the most slots ANY single declaration can emit (the widest today * is the `background` shorthand...` |
| `emit_len` | function | `src/css_internal.h:295` | `int emit_len(css_decl *dst, int cap, int slot, const char *val, int allow_auto, int allow_neg);` |
| `emit_mask_image` | function | `src/css_internal.h:356` | `int emit_mask_image(const char *prop, const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t...` |
| `emit_radius_corner` | function | `src/css_internal.h:387` | `int emit_radius_corner(css_decl *dst, int cap, int slot, const char *val);` |
| `emit_spacing` | function | `src/css_internal.h:329` | `int emit_spacing(css_decl *dst, int cap, int slot, const char *val);` |
| `expand_animation` | function | `src/css_internal.h:403` | `int expand_animation(const char *val, css_decl *dst, int cap);` |
| `expand_backdrop_filter` | function | `src/css_internal.h:406` | `int expand_backdrop_filter(const char *val, css_decl *dst, int cap);` |
| `expand_background` | function | `src/css_internal.h:293` | `int expand_background(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t...` |
| `expand_background_layer` | function | `src/css_internal.h:354` | `int expand_background_layer(const char *val, css_decl *dst, int cap);` |
| `expand_bg_image` | function | `src/css_internal.h:291` | `int expand_bg_image(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap);` |
| `expand_bg_position` | function | `src/css_internal.h:407` | `int expand_bg_position(const char *val, css_decl *dst, int cap);` |
| `expand_bg_size` | function | `src/css_internal.h:408` | `int expand_bg_size(const char *val, css_decl *dst, int cap);` |
| `expand_border_radius` | function | `src/css_internal.h:386` | `int expand_border_radius(const char *val, css_decl *dst, int cap);` |
| `expand_border_shorthand` | function | `src/css_internal.h:393` | `int expand_border_shorthand(const char *val, int mask, css_decl *dst, int cap);` |
| `expand_box2` | function | `src/css_internal.h:299` | `int expand_box2(const char *val, int slot_start, int slot_end, int allow_auto, int allow_neg, css_decl *dst, int cap);` |
| `expand_box4` | function | `src/css_internal.h:297` | `int expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg, css_decl *dst, int cap);` |
| `expand_box_shadow` | function | `src/css_internal.h:422` | `int expand_box_shadow(const char *val, css_decl *dst, int cap);` |
| `expand_clip` | function | `src/css_internal.h:444` | `int expand_clip(const char *val, css_decl *dst, int cap);` |
| `expand_clip_path` | function | `src/css_internal.h:445` | `int expand_clip_path(const char *val, css_decl *dst, int cap);` |
| `expand_column_rule` | function | `src/css_internal.h:400` | `int expand_column_rule(const char *val, css_decl *dst, int cap);` |
| `expand_columns` | function | `src/css_internal.h:398` | `int expand_columns(const char *val, css_decl *dst, int cap);` |
| `expand_content` | function | `src/css_internal.h:412` | `int expand_content(const char *decl, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent...` |
| `expand_counter_decls` | function | `src/css_internal.h:409` | `int expand_counter_decls(const char *prop, const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX]...` |
| `expand_filter` | function | `src/css_internal.h:405` | `int expand_filter(const char *val, css_decl *dst, int cap);` |
| `expand_flex` | function | `src/css_internal.h:425` | `int expand_flex(const char *val, css_decl *dst, int cap);` |
| `expand_flex_flow` | function | `src/css_internal.h:399` | `int expand_flex_flow(const char *val, css_decl *dst, int cap);` |
| `expand_font` | function | `src/css_internal.h:450` | `int expand_font(const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t...` |
| `expand_fontfamily` | function | `src/css_internal.h:447` | `int expand_fontfamily(const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent...` |
| `expand_gap` | function | `src/css_internal.h:442` | `int expand_gap(const char *val, css_decl *dst, int cap);` |
| `expand_grid_area` | function | `src/css_internal.h:418` | `int expand_grid_area(const char *val, css_decl *dst, int cap);` |
| `expand_grid_areas` | function | `src/css_internal.h:414` | `int expand_grid_areas(const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent...` |
| `expand_grid_line` | function | `src/css_internal.h:417` | `int expand_grid_line(const char *val, css_decl *dst, int cap, int p_start, int p_end);` |
| `expand_grid_template` | function | `src/css_internal.h:419` | `int expand_grid_template(const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent...` |
| `expand_grid_template_cols` | function | `src/css_internal.h:316` | `int expand_grid_template_cols(const char *val, css_decl *dst, int cap);` |
| `expand_mask_geometry` | function | `src/css_internal.h:355` | `int expand_mask_geometry(const char *prop, const char *val, css_decl *dst, int cap);` |
| `expand_outline` | function | `src/css_internal.h:395` | `int expand_outline(const char *val, css_decl *dst, int cap);` |
| `expand_overflow` | function | `src/css_internal.h:337` | `int expand_overflow(const char *val, css_decl *dst, int cap);` |
| `expand_place` | function | `src/css_internal.h:443` | `int expand_place(const char *prop, const char *val, css_decl *dst, int cap);` |
| `expand_quad` | function | `src/css_internal.h:392` | `int expand_quad(const char *val, int slot_top, tok_interp f, css_decl *dst, int cap);` |
| `expand_shadow` | function | `src/css_internal.h:330` | `int expand_shadow(const char *val, css_decl *dst, int cap);` |
| `expand_transform` | function | `src/css_internal.h:440` | `int expand_transform(const char *val, css_decl *dst, int cap);` |
| `expand_transform_origin` | function | `src/css_internal.h:441` | `int expand_transform_origin(const char *val, css_decl *dst, int cap);` |
| `expand_transition` | function | `src/css_internal.h:404` | `int expand_transition(const char *val, css_decl *dst, int cap);` |
| `expand_valign` | function | `src/css_internal.h:320` | `int expand_valign(const char *val, css_decl *dst, int cap);` |
| `first_comma_item` | function | `src/css_internal.h:401` | `void first_comma_item(const char *val, char *buf, size_t cap);` |
| `font_list_alias` | function | `src/css_internal.h:446` | `void font_list_alias(const css_sheet *sheet, const char *ls, char *out, size_t cap);` |
| `has_double_dash` | function | `src/css_internal.h:435` | `int has_double_dash(const char *p, size_t n);` |
| `idx` | type_alias | `src/css_internal.h:274` | `typedef struct css_cand { int imp, espec, ord, idx;` |
| `interp_accent_color` | function | `src/css_internal.h:367` | `int interp_accent_color(const char *v);` |
| `interp_align` | function | `src/css_internal.h:306` | `int interp_align(const char *v);` |
| `interp_align_kw` | function | `src/css_internal.h:426` | `int interp_align_kw(const char *v, int allow_auto, int allow_dist);` |
| `interp_appearance` | function | `src/css_internal.h:351` | `int interp_appearance(const char *v);` |
| `interp_aspect_ratio` | function | `src/css_internal.h:326` | `int interp_aspect_ratio(const char *v, int *num, int *den);` |
| `interp_backface_visibility` | function | `src/css_internal.h:381` | `int interp_backface_visibility(const char *v);` |
| `interp_bc_tok` | function | `src/css_internal.h:391` | `int interp_bc_tok(const char *t, int *o);` |
| `interp_bg` | function | `src/css_internal.h:290` | `int interp_bg(const char *v);` |
| `interp_bg_attachment` | function | `src/css_internal.h:361` | `int interp_bg_attachment(const char *v);` |
| `interp_bg_clip` | function | `src/css_internal.h:359` | `int interp_bg_clip(const char *v);` |
| `interp_bg_origin` | function | `src/css_internal.h:360` | `int interp_bg_origin(const char *v);` |
| `interp_bg_repeat2` | function | `src/css_internal.h:353` | `int interp_bg_repeat2(const char *v);` |
| `interp_bg_size` | function | `src/css_internal.h:358` | `int interp_bg_size(const char *v);` |
| `interp_border_collapse` | function | `src/css_internal.h:342` | `int interp_border_collapse(const char *v);` |
| `interp_border_color` | function | `src/css_internal.h:390` | `int interp_border_color(const char *v);` |
| `interp_border_spacing` | function | `src/css_internal.h:343` | `int interp_border_spacing(const char *v);` |
| `interp_border_style` | function | `src/css_internal.h:383` | `int interp_border_style(const char *v);` |
| `interp_box_orient` | function | `src/css_internal.h:428` | `int interp_box_orient(const char *v);` |
| `interp_boxsizing` | function | `src/css_internal.h:332` | `int interp_boxsizing(const char *v);` |
| `interp_bs_tok` | function | `src/css_internal.h:389` | `int interp_bs_tok(const char *t, int *o);` |
| `interp_bw_tok` | function | `src/css_internal.h:388` | `int interp_bw_tok(const char *t, int *o);` |
| `interp_bwidth1` | function | `src/css_internal.h:384` | `int interp_bwidth1(const char *v);` |
| `interp_caption_side` | function | `src/css_internal.h:345` | `int interp_caption_side(const char *v);` |
| `interp_caret_color` | function | `src/css_internal.h:350` | `int interp_caret_color(const char *v);` |
| `interp_clear` | function | `src/css_internal.h:334` | `int interp_clear(const char *v);` |
| `interp_color` | function | `src/css_internal.h:286` | `int interp_color(const char *v);` |
| `interp_color_scheme` | function | `src/css_internal.h:366` | `int interp_color_scheme(const char *v);` |
| `interp_column_count` | function | `src/css_internal.h:396` | `int interp_column_count(const char *v);` |
| `interp_column_width` | function | `src/css_internal.h:397` | `int interp_column_width(const char *v);` |
| `interp_contain` | function | `src/css_internal.h:363` | `int interp_contain(const char *v);` |
| `interp_content_visibility` | function | `src/css_internal.h:364` | `int interp_content_visibility(const char *v);` |
| `interp_cursor` | function | `src/css_internal.h:338` | `int interp_cursor(const char *v);` |
| `interp_direction` | function | `src/css_internal.h:327` | `int interp_direction(const char *v);` |
| `interp_display` | function | `src/css_internal.h:313` | `int interp_display(const char *v);` |
| `interp_empty_cells` | function | `src/css_internal.h:344` | `int interp_empty_cells(const char *v);` |
| `interp_flex_basis` | function | `src/css_internal.h:424` | `int interp_flex_basis(const char *v, int *out);` |
| `interp_flex_direction` | function | `src/css_internal.h:427` | `int interp_flex_direction(const char *v);` |
| `interp_flex_factor` | function | `src/css_internal.h:423` | `int interp_flex_factor(const char *v);` |
| `interp_flex_line_pack` | function | `src/css_internal.h:430` | `int interp_flex_line_pack(const char *v);` |
| `interp_flex_pack` | function | `src/css_internal.h:429` | `int interp_flex_pack(const char *v);` |
| `interp_flex_wrap` | function | `src/css_internal.h:431` | `int interp_flex_wrap(const char *v);` |
| `interp_float` | function | `src/css_internal.h:333` | `int interp_float(const char *v);` |
| `interp_font_kerning` | function | `src/css_internal.h:374` | `int interp_font_kerning(const char *v);` |
| `interp_font_stretch` | function | `src/css_internal.h:376` | `int interp_font_stretch(const char *v);` |
| `interp_font_variant` | function | `src/css_internal.h:347` | `int interp_font_variant(const char *v);` |
| `interp_fontfamily` | function | `src/css_internal.h:317` | `int interp_fontfamily(const char *v);` |
| `interp_fontsize_ex` | function | `src/css_internal.h:307` | `int interp_fontsize_ex(const char *v, int *abs_out);` |
| `interp_forced_color_adjust` | function | `src/css_internal.h:369` | `int interp_forced_color_adjust(const char *v);` |
| `interp_gap` | function | `src/css_internal.h:314` | `int interp_gap(const char *v);` |
| `interp_grid_flow` | function | `src/css_internal.h:432` | `int interp_grid_flow(const char *v);` |
| `interp_hyphens` | function | `src/css_internal.h:348` | `int interp_hyphens(const char *v);` |
| `interp_image_rendering` | function | `src/css_internal.h:365` | `int interp_image_rendering(const char *v);` |
| `interp_int` | function | `src/css_internal.h:382` | `int interp_int(const char *v, int *out);` |
| `interp_isolation` | function | `src/css_internal.h:362` | `int interp_isolation(const char *v);` |
| `interp_justify` | function | `src/css_internal.h:315` | `int interp_justify(const char *v);` |
| `interp_len` | function | `src/css_internal.h:301` | `int interp_len(const char *v, int allow_auto, int *out);` |
| `interp_lineheight` | function | `src/css_internal.h:309` | `int interp_lineheight(const char *v);` |
| `interp_list_style_pos` | function | `src/css_internal.h:373` | `int interp_list_style_pos(const char *v);` |
| `interp_liststyle` | function | `src/css_internal.h:328` | `int interp_liststyle(const char *v);` |
| `interp_lp` | function | `src/css_internal.h:302` | `int interp_lp(const char *v, int allow_auto, int allow_pct, int *out_px, int *out_pm);` |
| `interp_mix_blend_mode` | function | `src/css_internal.h:370` | `int interp_mix_blend_mode(const char *v);` |
| `interp_object_fit` | function | `src/css_internal.h:372` | `int interp_object_fit(const char *v);` |
| `interp_object_pos` | function | `src/css_internal.h:371` | `int interp_object_pos(const char *v);` |
| `interp_opacity` | function | `src/css_internal.h:319` | `int interp_opacity(const char *v);` |
| `interp_outline_style` | function | `src/css_internal.h:394` | `int interp_outline_style(const char *v);` |
| `interp_overflow` | function | `src/css_internal.h:336` | `int interp_overflow(const char *v);` |
| `interp_overflow_wrap` | function | `src/css_internal.h:341` | `int interp_overflow_wrap(const char *v);` |
| `interp_overscroll_behavior` | function | `src/css_internal.h:380` | `int interp_overscroll_behavior(const char *v);` |
| `interp_pointer_events` | function | `src/css_internal.h:352` | `int interp_pointer_events(const char *v);` |
| `interp_position` | function | `src/css_internal.h:331` | `int interp_position(const char *v);` |
| `interp_print_color_adjust` | function | `src/css_internal.h:368` | `int interp_print_color_adjust(const char *v);` |
| `interp_resize` | function | `src/css_internal.h:377` | `int interp_resize(const char *v);` |
| `interp_scroll_behavior` | function | `src/css_internal.h:378` | `int interp_scroll_behavior(const char *v);` |
| `interp_style` | function | `src/css_internal.h:311` | `int interp_style(const char *v);` |
| `interp_table_layout` | function | `src/css_internal.h:346` | `int interp_table_layout(const char *v);` |
| `interp_tabsize` | function | `src/css_internal.h:323` | `int interp_tabsize(const char *v);` |
| `interp_text_overflow` | function | `src/css_internal.h:339` | `int interp_text_overflow(const char *v);` |
| `interp_text_rendering` | function | `src/css_internal.h:375` | `int interp_text_rendering(const char *v);` |
| `interp_textdeco` | function | `src/css_internal.h:312` | `int interp_textdeco(const char *v);` |
| `interp_textdeco_style` | function | `src/css_internal.h:324` | `int interp_textdeco_style(const char *v);` |
| `interp_textdeco_thickness` | function | `src/css_internal.h:325` | `int interp_textdeco_thickness(const char *v);` |
| `interp_texttransform` | function | `src/css_internal.h:318` | `int interp_texttransform(const char *v);` |
| `interp_time_ms` | function | `src/css_internal.h:385` | `int interp_time_ms(const char *v);` |
| `interp_touch_action` | function | `src/css_internal.h:379` | `int interp_touch_action(const char *v);` |
| `interp_transition_property` | function | `src/css_internal.h:321` | `int interp_transition_property(const char *v);` |
| `interp_user_select` | function | `src/css_internal.h:349` | `int interp_user_select(const char *v);` |
| `interp_visibility` | function | `src/css_internal.h:335` | `int interp_visibility(const char *v);` |
| `interp_weight` | function | `src/css_internal.h:310` | `int interp_weight(const char *v);` |
| `interp_whitespace` | function | `src/css_internal.h:322` | `int interp_whitespace(const char *v);` |
| `interp_word_break` | function | `src/css_internal.h:340` | `int interp_word_break(const char *v);` |
| `interpret_decls` | function | `src/css_internal.h:459` | `size_t interpret_decls(const char *s, size_t n, css_decl *dst, size_t cap, const cvr_scope *vs, css_sheet *rawsh...` |
| `interpret_prop` | function | `src/css_internal.h:453` | `int interpret_prop(const char *prop, const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t...` |
| `len_rebase` | function | `src/css_internal.h:475` | `char *len_rebase(const char *s, size_t n, const len_rebase_ctx *c, size_t *outlen);` |
| `len_rebase_ctx` | struct | `src/css_internal.h:260` | `` |
| `lp_can_be_nonneg` | function | `src/css_internal.h:304` | `int lp_can_be_nonneg(int px_val, int pct_pm);` |
| `next_ws_token` | function | `src/css_internal.h:305` | `int next_ws_token(const char **p, char *tok, size_t cap);` |
| `parse_block` | function | `src/css_internal.h:469` | `void parse_block(css_sheet *sh, const char *s, size_t start, size_t end, const css_media *media, int depth...` |
| `parse_num` | function | `src/css_internal.h:285` | `int parse_num(const char *s, double *out, const char **endp);` |
| `raw_add` | function | `src/css_internal.h:458` | `int raw_add(css_sheet *sh, const char *a, size_t al, const char *b, size_t bl);` |
| `rem_px` | type_alias | `src/css_internal.h:260` | `typedef struct len_rebase_ctx { double rem_px;` |
| `sel_list_comma` | function | `src/css_internal.h:464` | `size_t sel_list_comma(const char *s, size_t i, size_t end);` |
| `selector_is_root_scoped` | function | `src/css_internal.h:438` | `int selector_is_root_scoped(const char *s, size_t a, size_t b, const char *root_scope);` |
| `selector_matches_root` | function | `src/css_internal.h:436` | `int selector_matches_root(const char *s, size_t a, size_t b, const css_media *m, const char *root_scope);` |
| `strip_comments` | function | `src/css_internal.h:474` | `char *strip_comments(const char *text, size_t len, size_t *outlen);` |
| `strip_important` | function | `src/css_internal.h:434` | `int strip_important(char *val);` |
| `through` | function | `src/css_internal.h:192` | `* at the two SHARED chokepoints every property funnels through (the generic * dispatch tail, and emit_len for the...` |
| `var` | function | `src/css_internal.h:83` | `* value holds var(), followed by the `span` declarations the page-global * resolution produced. ival indexes the...` |
| `CL_PX_PER_IN` | macro | `src/css_length.c:21` | `#define CL_PX_PER_IN` |
| `CQ_PUT` | macro | `src/css_length.c:455` | `#define CQ_PUT(c)` |
| `cl_cq_rewrite` | function | `src/css_length.c:509` | `size_t cl_cq_rewrite(const char *s, double w, double h, double fw, double fh,                    ...` |
| `cl_ctx_initial` | function | `src/css_length.c:100` | `cl_ctx cl_ctx_initial(void)` |
| `cl_em_refit` | function | `src/css_length.c:219` | `double cl_em_refit(double px, double em, double from_font_size, double font_size)` |
| `cl_font_size` | function | `src/css_length.c:56` | `static double cl_font_size(const cl_ctx *ctx)` |
| `cl_has_cq_units` | function | `src/css_length.c:518` | `int cl_has_cq_units(const char *s)` |
| `cl_is_length_unit` | function | `src/css_length.c:167` | `int cl_is_length_unit(const char *unit, size_t unit_len)` |
| `cl_lp_used` | function | `src/css_length.c:395` | `double cl_lp_used(cl_lp lp, double basis)` |
| `cl_metric_or` | function | `src/css_length.c:67` | `static double cl_metric_or(double measured, double ratio, const cl_ctx *ctx)` |
| `cl_number` | function | `src/css_length.c:292` | `int cl_number(const char *s, double *out, const char **endp)` |
| `cl_parse_number` | function | `src/css_length.c:233` | `static int cl_parse_number(const char **pp, const char *end, double *out)` |
| `cl_resolve` | function | `src/css_length.c:377` | `cl_status cl_resolve(const char *value, const cl_ctx *ctx, double *out_px)` |
| `cl_resolve_core` | function | `src/css_length.c:309` | `static cl_status cl_resolve_core(const char *value, const cl_ctx *ctx, cl_lp *out)` |
| `cl_resolve_lp` | function | `src/css_length.c:391` | `cl_status cl_resolve_lp(const char *value, const cl_ctx *ctx, cl_lp *out)` |
| `cl_root_font_size` | function | `src/css_length.c:60` | `static double cl_root_font_size(const cl_ctx *ctx)` |
| `cl_unit_eq` | function | `src/css_length.c:30` | `static int cl_unit_eq(const char *unit, size_t len, const char *lit)` |
| `cl_unit_is_font_relative` | function | `src/css_length.c:174` | `int cl_unit_is_font_relative(const char *unit, size_t unit_len)` |
| `cl_unit_scale` | function | `src/css_length.c:117` | `cl_status cl_unit_scale(const char *unit, size_t unit_len,                         const cl_ctx *...` |
| `cl_viewport_scale` | function | `src/css_length.c:80` | `static int cl_viewport_scale(const char *u, size_t len, const cl_ctx *ctx, double *per)` |
| `cq_format_px` | function | `src/css_length.c:425` | `static size_t cq_format_px(double v, char *buf)` |
| `cq_ident_ch` | function | `src/css_length.c:404` | `static int cq_ident_ch(char c)` |
| `cq_scan` | function | `src/css_length.c:452` | `static size_t cq_scan(const char *s, double w, double h, char *out, size_t cap, int *found)` |
| `cq_unit` | function | `src/css_length.c:411` | `static int cq_unit(const char *s, size_t n)` |
| `know` | function | `src/css_length.c:7` | `* this module cannot know (real font metrics, the viewport) arrives through  * cl_ctx rather than...` |
| `CM_MAX_TOKS` | macro | `src/css_mask.c:11` | `#define CM_MAX_TOKS` |
| `CM_TOK_MAX` | macro | `src/css_mask.c:10` | `#define CM_TOK_MAX` |
| `clip_word` | function | `src/css_mask.c:106` | `static int clip_word(const char *t)` |
| `cm_decode_layer` | function | `src/css_mask.c:47` | `void cm_decode_layer(int meta, int alphas, int poss, cm_layer *out)` |
| `cm_encode_layer` | function | `src/css_mask.c:26` | `void cm_encode_layer(const cm_layer *l, int *meta, int *alphas, int *poss)` |
| `cm_expand` | function | `src/css_mask.c:201` | `int cm_expand(const char *prop, const char *val, css_decl *dst, int cap, int webkit_vocab)` |
| `cm_is_mask_prop` | function | `src/css_mask.c:19` | `int cm_is_mask_prop(const char *prop)` |
| `composite_word` | function | `src/css_mask.c:92` | `static int composite_word(const char *t, int webkit)` |
| `emit_layers` | function | `src/css_mask.c:132` | `static int emit_layers(css_decl *dst, int cap, int shorthand, const char *val)` |
| `ieq` | function | `src/css_mask.c:13` | `static int ieq(const char *a, const char *b)` |
| `image_layer` | function | `src/css_mask.c:114` | `static int image_layer(const char *tok, cm_layer *l)` |
| `split` | function | `src/css_mask.c:65` | `static int split(const char *s, int comma, char (*out)[CM_TOK_MAX], int max)` |
| `CMQ_CM_PER_IN` | macro | `src/css_mq.c:24` | `#define CMQ_CM_PER_IN` |
| `CMQ_COLOR_BITS` | macro | `src/css_mq.c:22` | `#define CMQ_COLOR_BITS` |
| `CMQ_DEVICE_H` | macro | `src/css_mq.c:20` | `#define CMQ_DEVICE_H` |
| `CMQ_DEVICE_W` | macro | `src/css_mq.c:19` | `#define CMQ_DEVICE_W` |
| `CMQ_DPI_PER_DPPX` | macro | `src/css_mq.c:23` | `#define CMQ_DPI_PER_DPPX` |
| `CMQ_DPPX` | macro | `src/css_mq.c:21` | `#define CMQ_DPPX` |
| `MQ_EPS` | macro | `src/css_mq.c:205` | `#define MQ_EPS` |
| `and3` | function | `src/css_mq.c:67` | `static int and3(int a, int b)` |
| `bool_ctx` | function | `src/css_mq.c:231` | `static int bool_ctx(const fval *v)` |

Next: [SYMBOLS_p12.md](SYMBOLS_p12.md)
