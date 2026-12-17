# Symbols (page 12 of 27)
Previous: [SYMBOLS_p11.md](SYMBOLS_p11.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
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
| `cmp_op` | function | `src/css_mq.c:208` | `static int cmp_op(double lhs, int op, double rhs)` |
| `cmq_container_decl` | function | `src/css_mq.c:618` | `int cmq_container_decl(const char *prop, const char *val, int *type,                        unsig...` |
| `cmq_container_holds` | function | `src/css_mq.c:556` | `int cmq_container_holds(const char *s, size_t len, const cmq_container *scope, int max_width)` |
| `cmq_container_surely` | function | `src/css_mq.c:537` | `int cmq_container_surely(const char *s, size_t len, int max_width)` |
| `cmq_matches` | function | `src/css_mq.c:460` | `int cmq_matches(const char *s, size_t len, const cmq_env *env)` |
| `cmq_name_hash` | function | `src/css_mq.c:549` | `unsigned cmq_name_hash(const char *s, size_t n)` |
| `container_names` | function | `src/css_mq.c:596` | `static int container_names(const char *s, size_t n, unsigned names[CMQ_CONTAINER_NAMES])` |
| `container_type_kw` | function | `src/css_mq.c:580` | `static int container_type_kw(const char *s, size_t n, int *type)` |
| `copy_trim_lower` | function | `src/css_mq.c:84` | `static int copy_trim_lower(const char *s, size_t a, size_t b, char *dst, size_t cap)` |
| `eval_cond` | function | `src/css_mq.c:382` | `static int eval_cond(mq_cur *c, int depth)` |
| `eval_feature` | function | `src/css_mq.c:330` | `static int eval_feature(const char *s, size_t a, size_t b, const cmq_env *env)` |
| `eval_in_parens` | function | `src/css_mq.c:355` | `static int eval_in_parens(mq_cur *c, int depth)` |
| `eval_plain` | function | `src/css_mq.c:239` | `static int eval_plain(const char *name, const char *value, const cmq_env *env)` |
| `eval_query` | function | `src/css_mq.c:406` | `static int eval_query(const char *s, size_t a, size_t b, const cmq_env *env)` |
| `eval_range` | function | `src/css_mq.c:282` | `static int eval_range(const char *t, const cmq_env *env)` |
| `feature_of` | function | `src/css_mq.c:107` | `static fval feature_of(const char *name, const cmq_env *env)` |
| `flip_op` | function | `src/css_mq.c:220` | `static int flip_op(int op)` |
| `fval` | struct | `src/css_mq.c:97` | `` |
| `has_word` | function | `src/css_mq.c:481` | `static int has_word(const char *t, const char *w)` |
| `is_ident_ch` | function | `src/css_mq.c:40` | `static int is_ident_ch(char c)` |
| `is_space` | function | `src/css_mq.c:36` | `static int is_space(char c)` |
| `kind` | type_alias | `src/css_mq.c:96` | `typedef struct fval { fv_kind kind;` |
| `lower_ch` | function | `src/css_mq.c:32` | `static char lower_ch(char c)` |
| `mq_cur` | struct | `src/css_mq.c:26` | `` |
| `not3` | function | `src/css_mq.c:79` | `static int not3(int a)` |
| `or3` | function | `src/css_mq.c:73` | `static int or3(int a, int b)` |
| `parse_value` | function | `src/css_mq.c:168` | `static int parse_value(const char *t, int unit, double *out)` |
| `peek_word` | function | `src/css_mq.c:62` | `static int peek_word(const mq_cur *c, char *w, size_t cap)` |
| `read_num` | function | `src/css_mq.c:163` | `static int read_num(const char *t, double *out, const char **end)` |
| `read_op` | function | `src/css_mq.c:268` | `static int read_op(const char **p)` |
| `read_word` | function | `src/css_mq.c:50` | `static int read_word(mq_cur *c, char *w, size_t cap)` |
| `skip_ws` | function | `src/css_mq.c:45` | `static void skip_ws(mq_cur *c)` |
| `CN_STACK_MAX` | macro | `src/css_nest.c:11` | `#define CN_STACK_MAX` |
| `at_is_group` | function | `src/css_nest.c:159` | `static int at_is_group(const char *nm)` |
| `at_name` | function | `src/css_nest.c:147` | `static void at_name(const char *s, size_t a, size_t b, char *nm, size_t cap)` |
| `block_end` | function | `src/css_nest.c:62` | `static size_t block_end(const char *s, size_t i, size_t n)` |
| `cn_flatten` | function | `src/css_nest.c:377` | `cn_status cn_flatten(const char *css, size_t len, char **out, size_t *out_len)` |
| `cn_has_nesting` | function | `src/css_nest.c:419` | `int cn_has_nesting(const char *css, size_t len)` |
| `cn_item` | struct | `src/css_nest.c:107` | `` |
| `cn_out` | struct | `src/css_nest.c:13` | `` |
| `cn_sels` | struct | `src/css_nest.c:169` | `` |
| `dup_span` | function | `src/css_nest.c:205` | `static char *dup_span(const char *s, size_t n)` |
| `escaped_at` | function | `src/css_nest.c:75` | `static int escaped_at(const char *s, size_t a, size_t i)` |
| `flatten_style` | function | `src/css_nest.c:291` | `static void flatten_style(cn_out *o, const char *s, size_t a, size_t b, const cn_sels *sels,     ...` |
| `flatten_top` | function | `src/css_nest.c:339` | `static void flatten_top(cn_out *o, const char *s, size_t a, size_t b, int depth)` |
| `is_ws` | function | `src/css_nest.c:47` | `static int is_ws(char c)` |
| `next` | type_alias | `src/css_nest.c:107` | `typedef struct cn_item { size_t a, b, open, close, next;` |
| `next_item` | function | `src/css_nest.c:109` | `static int next_item(const char *s, size_t i, size_t n, cn_item *it)` |
| `put` | function | `src/css_nest.c:21` | `static int put(cn_out *o, const char *s, size_t n)` |
| `put` | function | `src/css_nest.c:357` | `put(o, s + it.open + 1, e - (it.open + 1)) != 0 \|\| put(o, "}", 1) != 0)` |
| `put_sels` | function | `src/css_nest.c:277` | `static int put_sels(cn_out *o, const cn_sels *l)` |
| `puts_` | function | `src/css_nest.c:39` | `static int puts_(cn_out *o, const char *s)` |
| `resolve_list` | function | `src/css_nest.c:253` | `static int resolve_list(const char *s, size_t a, size_t b, const cn_sels *parents,               ...` |
| `resolve_one` | function | `src/css_nest.c:216` | `static char *resolve_one(const char *p, const char *c, size_t cn)` |
| `rewind_to` | function | `src/css_nest.c:42` | `static void rewind_to(cn_out *o, size_t mark)` |
| `sels_free` | function | `src/css_nest.c:174` | `static void sels_free(cn_sels *l)` |
| `skip_quoted` | function | `src/css_nest.c:50` | `static size_t skip_quoted(const char *s, size_t i, size_t n)` |
| `split_list` | function | `src/css_nest.c:181` | `static int split_list(const char *s, size_t a, size_t b, size_t *sa, size_t *sb, int max)` |
| `apply_decl` | function | `src/css_rebase.c:446` | `void apply_decl(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,                      ...` |
| `computed_font_size` | function | `src/css_rebase.c:963` | `double computed_font_size(const css_style *o, const css_element *el)` |
| `content_attr_of` | function | `src/css_rebase.c:437` | `static const char *content_attr_of(const css_element *el, const char *name)` |
| `css_computed_font_size_for_tag` | function | `src/css_rebase.c:955` | `double css_computed_font_size_for_tag(const css_style *o, double inherited_px, const char *tag)` |
| `css_free` | function | `src/css_rebase.c:412` | `void css_free(css_sheet *s)` |
| `css_media_height` | function | `src/css_rebase.c:30` | `int css_media_height(const css_media *m)` |
| `css_parse` | function | `src/css_rebase.c:291` | `css_status css_parse(const char *text, size_t len, css_sheet **out)` |
| `css_parse_logged` | function | `src/css_rebase.c:305` | `css_status css_parse_logged(const char *text, size_t len, const css_media *media,                ...` |
| `css_parse_media` | function | `src/css_rebase.c:295` | `css_status css_parse_media(const char *text, size_t len, const css_media *media,                 ...` |
| `css_parse_scoped` | function | `src/css_rebase.c:300` | `css_status css_parse_scoped(const char *text, size_t len, const css_media *media,                ...` |
| `css_sheet_viewport_h` | function | `src/css_rebase.c:34` | `double css_sheet_viewport_h(const css_sheet *sheet)` |
| `css_ua_heading_em` | function | `src/css_rebase.c:950` | `double css_ua_heading_em(int level)` |
| `len_rebase` | function | `src/css_rebase.c:113` | `char *len_rebase(const char *s, size_t n, const len_rebase_ctx *c, size_t *outlen)` |
| `len_unit_px` | function | `src/css_rebase.c:81` | `static double len_unit_px(const char *u, size_t len, const len_rebase_ctx *c)` |
| `page_view` | function | `src/css_rebase.c:453` | `* the generated text reaches page_view (which materialises it as a synthetic * run);` |
| `parent` | function | `src/css_rebase.c:486` | `* property from the parent (`inherit`), and an unset non-inherited one          * stands at its i...` |
| `rem_emit_px` | function | `src/css_rebase.c:59` | `static int rem_emit_px(char *out, size_t cap, size_t *o, double px)` |
| `rem_ident_ch` | function | `src/css_rebase.c:41` | `static int rem_ident_ch(char c)` |
| `rem_num_starts_after` | function | `src/css_rebase.c:49` | `static int rem_num_starts_after(char prev)` |
| `rem_rebase` | function | `src/css_rebase.c:185` | `static char *rem_rebase(const char *s, size_t n, double rem_px, size_t *outlen)` |
| `sheet_index` | function | `src/css_rebase.c:193` | `static void sheet_index(css_sheet *sh)` |
| `sheet_rewind` | function | `src/css_rebase.c:198` | `static void sheet_rewind(css_sheet *sh)` |
| `sheet_root_font_px` | function | `src/css_rebase.c:239` | `static double sheet_root_font_px(const css_sheet *sh, const css_media *m)` |
| `strip_comments` | function | `src/css_rebase.c:250` | `char *strip_comments(const char *text, size_t len, size_t *outlen)` |
| `var` | function | `src/css_rebase.c:260` | `* collected and forty var() declarations -- font sizes, widths, radii, the      * whole theme -- ...` |
| `HAS_MAX_DEPTH` | macro | `src/css_select.c:1008` | `#define HAS_MAX_DEPTH` |
| `arg_is_complex` | function | `src/css_select.c:1365` | `static int arg_is_complex(const char *s, size_t x, size_t y)` |
| `attr_matches` | function | `src/css_select.c:840` | `static int attr_matches(const css_attr_match *am, const css_element *el)` |
| `between` | function | `src/css_select.c:386` | `* between ( and ) is split on commas (not inside [] or ());` |
| `built` | function | `src/css_select.c:1184` | `* chains the caller built (an element without parent/prev links never matches  * through that com...` |
| `ce` | type_alias | `src/css_select.c:1357` | `typedef struct is_site { size_t cs, ce;` |
| `close_paren` | function | `src/css_select.c:1296` | `static size_t close_paren(const char *s, size_t i, size_t b)` |
| `complex_alt` | function | `src/css_select.c:1497` | `static int complex_alt(const char *s, size_t b, const is_site *st, size_t x, size_t y,           ...` |
| `compound_end` | function | `src/css_select.c:1279` | `static size_t compound_end(const char *s, size_t i, size_t b)` |
| `compound_matches` | function | `src/css_select.c:1149` | `static int compound_matches(const css_compound *c, const css_element *el,                        ...` |
| `compound_req` | function | `src/css_select.c:761` | `static unsigned long long compound_req(const css_compound *c)` |
| `compute_anc_req` | function | `src/css_select.c:652` | `static unsigned long long compute_anc_req(const css_sel *sel)` |
| `compute_subj_req` | function | `src/css_select.c:770` | `static unsigned long long compute_subj_req(const css_sel *sel)` |
| `csel_compact_dup` | function | `src/css_select.c:787` | `css_sel *csel_compact_dup(const css_sel *sel)` |
| `csel_compact_size` | function | `src/css_select.c:781` | `size_t csel_compact_size(int nparts)` |
| `csel_decl_end` | function | `src/css_select.c:106` | `size_t csel_decl_end(const char *s, size_t i, size_t b, int stop_brace)` |
| `csel_element_feature_bits` | function | `src/css_select.c:637` | `unsigned long long csel_element_feature_bits(const css_element *e)` |
| `csel_emit_utf8` | function | `src/css_select.c:32` | `size_t csel_emit_utf8(unsigned int cp, char *out)` |
| `csel_escape_len` | function | `src/css_select.c:93` | `size_t csel_escape_len(const char *s, size_t i, size_t b)` |
| `csel_expand_is` | function | `src/css_select.c:1619` | `int csel_expand_is(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap,              ...` |
| `csel_hex_val` | function | `src/css_select.c:25` | `int csel_hex_val(char c)` |
| `csel_ident_eq` | function | `src/css_select.c:144` | `int csel_ident_eq(const char *stored, const char *tok, size_t tlen)` |
| `csel_ident_fold` | function | `src/css_select.c:129` | `void csel_ident_fold(const char *src, size_t len, char *dst)` |
| `csel_matches` | function | `src/css_select.c:1265` | `int csel_matches(const css_sel *sel, const css_element *el, const char *target_id,               ...` |
| `csel_needs_structure` | function | `src/css_select.c:1242` | `int csel_needs_structure(const css_sel *sel)` |
| `csel_parse` | function | `src/css_select.c:796` | `int csel_parse(const char *s, size_t a, size_t b, css_sel *sel)` |
| `csel_parse_core` | function | `src/css_select.c:665` | `static int csel_parse_core(const char *s, size_t a, size_t b, css_sel *sel)` |
| `csel_read_ident` | function | `src/css_select.c:152` | `int csel_read_ident(const char *s, size_t *ip, size_t b, char *dst, int lower)` |
| `csel_unescape` | function | `src/css_select.c:54` | `void csel_unescape(char *dst, size_t cap, const char *src, size_t n)` |
| `el_attr_value` | function | `src/css_select.c:807` | `static const char *el_attr_value(const css_element *el, const char *name)` |
| `ends_with` | function | `src/css_select.c:817` | `static int ends_with(const char *v, const char *suf, int ci)` |
| `expand_is_depth` | function | `src/css_select.c:1548` | `static int expand_is_depth(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap,      ...` |
| `find_is_site` | function | `src/css_select.c:1374` | `static int find_is_site(const char *s, size_t a, size_t b, is_site *st)` |
| `has_word` | function | `src/css_select.c:825` | `static int has_word(const char *v, const char *w, int ci)` |
| `ident_hash` | function | `src/css_select.c:123` | `static unsigned long long ident_hash(const char *s, size_t n)` |
| `is_form_control` | function | `src/css_select.c:869` | `static int is_form_control(const char *tag)` |
| `is_sel_space` | function | `src/css_select.c:510` | `static int is_sel_space(char c)` |
| `is_sel_ws` | function | `src/css_select.c:1275` | `static int is_sel_ws(char c)` |
| `is_site` | struct | `src/css_select.c:1358` | `` |
| `last_arg_compound` | function | `src/css_select.c:516` | `static size_t last_arg_compound(const char *s, size_t a, size_t b, int *comb, size_t *left_end)` |
| `nth_matches` | function | `src/css_select.c:860` | `static int nth_matches(int A, int B, int idx)` |
| `parse_attr_sel` | function | `src/css_select.c:186` | `static int parse_attr_sel(const char *s, size_t *ip, size_t b, css_attr_match *am)` |
| `parse_compound` | function | `src/css_select.c:575` | `static int parse_compound(const char *s, size_t a, size_t b, css_compound *cp,                   ...` |
| `parse_nth_arg` | function | `src/css_select.c:243` | `static int parse_nth_arg(const char *s, size_t a, size_t b, int *A, int *B)` |
| `parse_sub_compound` | function | `src/css_select.c:463` | `static int parse_sub_compound(const char *s, size_t a, size_t b, css_sub_sel *sub)` |
| `pseudo_is_local` | function | `src/css_select.c:1229` | `static int pseudo_is_local(int kind)` |
| `pseudo_matches` | function | `src/css_select.c:878` | `static int pseudo_matches(const css_pseudo_match *pm, const css_element *el, const css_sel *sel, const char...` |
| `push_alt` | function | `src/css_select.c:1523` | `static size_t push_alt(const char *t, size_t n, int spec, csel_is_alt *out, size_t cap,          ...` |
| `sb_put` | function | `src/css_select.c:1350` | `static void sb_put(sel_buf *w, const char *t, size_t n)` |
| `sel_buf` | struct | `src/css_select.c:1348` | `` |
| `selector` | function | `src/css_select.c:617` | `* the whole selector (fail closed). A chain deeper than CSS_MAX_COMPOUNDS is  * dropped. Whitespa...` |
| `seven` | function | `src/css_select.c:671` | `* pay for the other seven (a css_sel is ~12.8 KiB). */ memset(sel, 0, offsetof(css_sel, parts));` |
| `simple_pseudo_kind` | function | `src/css_select.c:441` | `static int simple_pseudo_kind(const char *nm)` |
| `site_spec` | function | `src/css_select.c:1436` | `static int site_spec(const char *s, size_t b, const is_site *st, int depth)` |
| `sub_arg_matches` | function | `src/css_select.c:911` | `static int sub_arg_matches(const css_sel *sel, int idx, const css_element *el)` |
| `sub_sel_matches` | function | `src/css_select.c:882` | `static int sub_sel_matches(const css_sub_sel *sub, const css_element *el)` |
| `take_sub_arg` | function | `src/css_select.c:295` | `static int take_sub_arg(const char *s, size_t a, size_t b, css_sel *sel, int strict, int chain);` |
| `text_spec` | function | `src/css_select.c:1477` | `static int text_spec(const char *t, size_t n, int depth)` |
| `trim_span` | function | `src/css_select.c:1326` | `static void trim_span(const char *s, size_t *x, size_t *y)` |
| `type_len` | function | `src/css_select.c:1332` | `static size_t type_len(const char *t, size_t n)` |
| `ct_emit_spacing` | function | `src/css_text.c:344` | `int ct_emit_spacing(css_decl *dst, int cap, int slot, const char *val)` |
| `ct_expand_shadow` | function | `src/css_text.c:357` | `int ct_expand_shadow(const char *val, css_decl *dst, int cap)` |
| `ct_expand_valign` | function | `src/css_text.c:122` | `int ct_expand_valign(const char *val, css_decl *dst, int cap)` |
| `ct_family_of` | function | `src/css_text.c:18` | `static int ct_family_of(const char *name)` |
| `ct_interp_aspect_ratio` | function | `src/css_text.c:229` | `int ct_interp_aspect_ratio(const char *v, int *num, int *den)` |
| `ct_interp_direction` | function | `src/css_text.c:271` | `int ct_interp_direction(const char *v)` |
| `ct_interp_fontfamily` | function | `src/css_text.c:47` | `int ct_interp_fontfamily(const char *v)` |
| `ct_interp_liststyle` | function | `src/css_text.c:309` | `int ct_interp_liststyle(const char *v)` |
| `ct_interp_tabsize` | function | `src/css_text.c:195` | `int ct_interp_tabsize(const char *v)` |
| `ct_interp_textdeco_style` | function | `src/css_text.c:206` | `int ct_interp_textdeco_style(const char *v)` |
| `ct_interp_textdeco_thickness` | function | `src/css_text.c:217` | `int ct_interp_textdeco_thickness(const char *v)` |
| `ct_interp_texttransform` | function | `src/css_text.c:69` | `int ct_interp_texttransform(const char *v)` |
| `ct_interp_valign` | function | `src/css_text.c:91` | `int ct_interp_valign(const char *v)` |
| `ct_interp_whitespace` | function | `src/css_text.c:182` | `int ct_interp_whitespace(const char *v)` |
| `ct_liststyle_kw` | function | `src/css_text.c:277` | `static int ct_liststyle_kw(const char *t)` |
| `ct_liststyle_unknown_name` | function | `src/css_text.c:298` | `static int ct_liststyle_unknown_name(const char *t)` |
| `transition_prop_one` | function | `src/css_text.c:139` | `static int transition_prop_one(const char *v)` |
| `CV_LD_MAX` | macro | `src/css_values.c:18` | `#define CV_LD_MAX` |
| `alpha_of_depth` | function | `src/css_values.c:249` | `static int alpha_of_depth(const char *v, int depth)` |
| `cv_bg_alpha_of` | function | `src/css_values.c:244` | `int cv_bg_alpha_of(const char *v)` |
| `cv_color_ok` | function | `src/css_values.c:97` | `int cv_color_ok(int c)` |
| `cv_filter_scale` | function | `src/css_values.c:445` | `double cv_filter_scale(int pct)` |
| `cv_interp_bg` | function | `src/css_values.c:374` | `int cv_interp_bg(const char *v)` |
| `cv_interp_color` | function | `src/css_values.c:92` | `int cv_interp_color(const char *v)` |
| `cv_parse_color` | function | `src/css_values.c:87` | `int cv_parse_color(const char *v)` |
| `cv_parse_color_t7` | function | `src/css_values.c:419` | `int cv_parse_color_t7(const char *v)` |
| `cv_parse_num` | function | `src/css_values.c:11` | `static int cv_parse_num(const char *s, double *out, const char **endp)` |
| `cv_text_color` | function | `src/css_values.c:436` | `int cv_text_color(const char *v)` |
| `is_light_dark` | function | `src/css_values.c:47` | `static int is_light_dark(const char *v)` |
| `light_dark_arg` | function | `src/css_values.c:24` | `static int light_dark_arg(const char *v, char *buf, size_t cap, const char **end)` |
| `mix_alpha` | function | `src/css_values.c:224` | `static int mix_alpha(const char *v, int depth)` |
| `mix_arg` | function | `src/css_values.c:106` | `static int mix_arg(const char *s, size_t n, double *pct, double *alpha, int *rgb, int depth)` |
| `mix_color` | function | `src/css_values.c:216` | `static int mix_color(const char *v, int depth)` |
| `mix_solve` | function | `src/css_values.c:155` | `static int mix_solve(const char *v, int depth, int *rgb_out, double *alpha_out)` |
| `parse_color_depth` | function | `src/css_values.c:55` | `static int parse_color_depth(const char *v, int depth)` |
| `cvr_collect_decls` | function | `src/css_vars.c:139` | `void cvr_collect_decls(cvr_table *t, const char *s, size_t a, size_t b)` |
| `cvr_count` | function | `src/css_vars.c:100` | `size_t cvr_count(const cvr_table *t)` |
| `cvr_free` | function | `src/css_vars.c:112` | `void cvr_free(cvr_table *t)` |
| `cvr_get` | function | `src/css_vars.c:94` | `const char *cvr_get(const cvr_table *t, const char *name, size_t nlen)` |
| `cvr_lookup` | function | `src/css_vars.c:312` | `const char *cvr_lookup(const cvr_scope *sc, const char *name, size_t nlen)` |
| `cvr_reset` | function | `src/css_vars.c:102` | `void cvr_reset(cvr_table *t)` |
| `cvr_resolve` | function | `src/css_vars.c:303` | `int cvr_resolve(const char *val, char *out, size_t outcap, const cvr_scope *sc)` |
| `cvr_set` | function | `src/css_vars.c:67` | `int cvr_set(cvr_table *t, const char *name, size_t nlen, const char *value, size_t vlen)` |
| `dup_n` | function | `src/css_vars.c:21` | `static char *dup_n(const char *s, size_t n)` |
| `env_value` | function | `src/css_vars.c:204` | `static const char *env_value(const char *name, size_t n)` |
| `find_slot` | function | `src/css_vars.c:32` | `static size_t find_slot(const cvr_table *t, const char *name, size_t nlen)` |
| `grow` | function | `src/css_vars.c:45` | `static int grow(cvr_table *t)` |
| `is_ws` | function | `src/css_vars.c:120` | `static int is_ws(char c)` |
| `name_hash` | function | `src/css_vars.c:12` | `static size_t name_hash(const char *s, size_t n)` |
| `resolve_rec` | function | `src/css_vars.c:214` | `static int resolve_rec(const char *val, size_t vlen, char *out, size_t outcap,                   ...` |
| `scope_get` | function | `src/css_vars.c:179` | `static const char *scope_get(const cvr_scope *sc, const char *name, size_t nlen)` |
| `wide_keyword` | function | `src/css_vars.c:168` | `static int wide_keyword(const char *v)` |
| `without_important` | function | `src/css_vars.c:124` | `static size_t without_important(const char *val, size_t n)` |
| `ascii_ws` | function | `src/data_url.c:124` | `static int ascii_ws(char c)` |
| `b64_val` | function | `src/data_url.c:70` | `static int b64_val(unsigned char c)` |
| `ci_starts_with` | function | `src/data_url.c:20` | `static int ci_starts_with(const char *s, const char *prefix)` |
| `du_base64_decode` | function | `src/data_url.c:79` | `du_status du_base64_decode(const char *b64, size_t b64_len, uint8_t **out, size_t *out_len)` |
| `du_base64_payload` | function | `src/data_url.c:32` | `du_status du_base64_payload(const char *url, const char **payload, size_t *payload_len)` |
| `du_decode` | function | `src/data_url.c:140` | `du_status du_decode(const char *url, char *mime, size_t mime_cap, uint8_t **out, size_t *out_len)` |
| `du_is_data_url` | function | `src/data_url.c:28` | `int du_is_data_url(const char *url)` |
| `du_shape_ok` | function | `src/data_url.c:59` | `du_status du_shape_ok(const char *url)` |
| `ends_ci` | function | `src/data_url.c:129` | `static int ends_ci(const char *s, size_t n, const char *suf)` |
| `hexval` | function | `src/data_url.c:117` | `static int hexval(char c)` |
| `lower` | function | `src/data_url.c:16` | `static int lower(char c)` |
| `_POSIX_C_SOURCE` | macro | `src/disk_store.c:11` | `#define _POSIX_C_SOURCE` |
| `ds_free` | function | `src/disk_store.c:136` | `void ds_free(uint8_t *buf, size_t len)` |
| `ds_read` | function | `src/disk_store.c:103` | `ds_status ds_read(const char *path, const uint8_t key[LS_KEY_LEN],                   uint8_t **ou...` |
| `ds_write` | function | `src/disk_store.c:66` | `ds_status ds_write(const char *path, const uint8_t key[LS_KEY_LEN], ls_aead aead,                ...` |
| `fsync_dir` | function | `src/disk_store.c:32` | `static void fsync_dir(const char *path)` |
| `map_ls` | function | `src/disk_store.c:50` | `static ds_status map_ls(ls_status s)` |
| `DNR_HOST_MAX` | macro | `src/dnr.c:11` | `#define DNR_HOST_MAX` |
| `DNR_MAX_EXTS` | macro | `src/dnr.c:10` | `#define DNR_MAX_EXTS` |
| `DNR_RULES_FILE` | macro | `src/dnr.c:12` | `#define DNR_RULES_FILE` |
| `act_rank` | function | `src/dnr.c:17` | `static int act_rank(int a)` |
| `arena_put` | function | `src/dnr.c:88` | `static size_t arena_put(dnr_engine *e, const char *s, size_t len, int lower)` |
| `ascii_printable` | function | `src/dnr.c:121` | `static int ascii_printable(const char *s, size_t n)` |
| `best` | struct | `src/dnr.c:517` | `` |
| `best_token` | function | `src/dnr.c:344` | `static int best_token(const rule *r, const char *body, size_t *ts, size_t *tl)` |
| `collect` | function | `src/dnr.c:549` | `static void collect(const dnr_engine *e, const ctx *c, best *pe, int oaa, int slow)` |
| `consider` | function | `src/dnr.c:519` | `static void consider(best *b, const rule *r)` |
| `ctx` | struct | `src/dnr.c:475` | `` |
| `ctx_init` | function | `src/dnr.c:581` | `static int ctx_init(ctx *c, const char *url, const char *init, dnr_type type, const char *method)` |
| `decide` | function | `src/dnr.c:597` | `static dnr_result decide(const dnr_engine *e, const dnr_request *req, int slow)` |
| `dlist` | struct | `src/dnr.c:23` | `` |
| `dnr_add_rules` | function | `src/dnr.c:289` | `long dnr_add_rules(dnr_engine *e, int ext, const char *json, size_t len)` |
| `dnr_decide` | function | `src/dnr.c:639` | `dnr_result dnr_decide(const dnr_engine *e, const dnr_request *req)` |
| `dnr_decide_slow` | function | `src/dnr.c:641` | `dnr_result dnr_decide_slow(const dnr_engine *e, const dnr_request *req)` |
| `dnr_engine` | struct | `src/dnr.c:39` | `` |
| `dnr_finish` | function | `src/dnr.c:360` | `int dnr_finish(dnr_engine *e)` |
| `dnr_free` | function | `src/dnr.c:107` | `void dnr_free(dnr_engine *e)` |
| `dnr_new` | function | `src/dnr.c:101` | `dnr_engine *dnr_new(void)` |
| `dnr_redirect_paths` | function | `src/dnr.c:643` | `size_t dnr_redirect_paths(const dnr_engine *e, int ext, const char **out, size_t cap)` |
| `dnr_rule_count` | function | `src/dnr.c:103` | `size_t dnr_rule_count(const dnr_engine *e)` |
| `dnr_type_from_name` | function | `src/dnr.c:58` | `int dnr_type_from_name(const char *name)` |
| `dnr_url_filter_match` | function | `src/dnr.c:459` | `int dnr_url_filter_match(const char *filter, int case_sensitive, const char *url)` |
| `eval_rule` | function | `src/dnr.c:530` | `static void eval_rule(const dnr_engine *e, uint32_t i, const ctx *c, best *per_ext, int only_allo...` |
| `filter_match` | function | `src/dnr.c:445` | `static int filter_match(const char *body, int left, int domain, int right, int cs, const char *u)` |
| `fnv` | function | `src/dnr.c:312` | `static uint64_t fnv(const char *s, size_t n)` |
| `fold` | function | `src/dnr.c:402` | `static unsigned char fold(unsigned char c, int cs)` |
| `glob_at` | function | `src/dnr.c:406` | `static int glob_at(const char *body, size_t m, const char *u, size_t s0, size_t n, int lead, int ...` |
| `grow` | function | `src/dnr.c:75` | `static int grow(void **p, size_t *cap, size_t need, size_t elem, size_t max)` |
| `h` | type_alias | `src/dnr.c:34` | `typedef struct hkey { uint64_t h;` |
| `hindex` | struct | `src/dnr.c:37` | `` |
| `hindex_free` | function | `src/dnr.c:105` | `static void hindex_free(hindex *x)` |
| `hkey` | struct | `src/dnr.c:35` | `` |
| `hkey_cmp` | function | `src/dnr.c:328` | `static int hkey_cmp(const void *a, const void *b)` |
| `hlower` | function | `src/dnr.c:334` | `static size_t hlower(const hindex *x, uint64_t h)` |
| `host_of` | function | `src/dnr.c:573` | `static int host_of(const char *url, char *out)` |
| `host_range` | function | `src/dnr.c:425` | `static int host_range(const char *u, size_t n, size_t *hs, size_t *he)` |
| `host_suffixes` | function | `src/dnr.c:540` | `static void host_suffixes(const dnr_engine *e, const hindex *x, const char *host, const ctx *c, b...` |
| `hput` | function | `src/dnr.c:320` | `static int hput(hindex *x, uint64_t h, uint32_t rule_i)` |
| `int_field` | function | `src/dnr.c:207` | `static int int_field(const jsl_doc *d, int obj, const char *key, int dflt, int *out)` |
| `is_sep` | function | `src/dnr.c:397` | `static int is_sep(unsigned char c)` |
| `is_tok` | function | `src/dnr.c:318` | `static int is_tok(char c)` |
| `list_has` | function | `src/dnr.c:484` | `static int list_has(const dnr_engine *e, const dlist *l, const char *host)` |
| `lookup` | function | `src/dnr.c:536` | `static void lookup(const dnr_engine *e, const hindex *x, uint64_t h, const ctx *c, best *pe, int ...` |
| `method_bit` | function | `src/dnr.c:64` | `static unsigned method_bit(const char *m)` |
| `n` | type_alias | `src/dnr.c:22` | `typedef struct dlist { size_t off, n;` |
| `parse_domains` | function | `src/dnr.c:129` | `static int parse_domains(dnr_engine *e, const jsl_doc *d, int obj, const char *key, dlist *out, i...` |
| `parse_methods` | function | `src/dnr.c:188` | `static int parse_methods(const jsl_doc *d, int obj, const char *key, uint32_t *mask)` |
| `parse_rule` | function | `src/dnr.c:218` | `static int parse_rule(dnr_engine *e, int ext, const jsl_doc *d, int obj, rule *r)` |
| `parse_types` | function | `src/dnr.c:168` | `static int parse_types(const jsl_doc *d, int obj, const char *key, uint32_t *mask, int *present)` |
| `priority` | type_alias | `src/dnr.c:24` | `typedef struct rule { int id, ext, priority;` |
| `rank` | type_alias | `src/dnr.c:516` | `typedef struct best { int set, prio, rank;` |
| `rule` | struct | `src/dnr.c:25` | `` |
| `rule_matches` | function | `src/dnr.c:501` | `static int rule_matches(const dnr_engine *e, const rule *r, const ctx *c)` |
| `str_cmp` | function | `src/dnr.c:126` | `static int str_cmp(const void *a, const void *b)` |
| `DT_MAX_CP` | macro | `src/doc_title.c:9` | `#define DT_MAX_CP` |
| `DT_REF_DIGITS` | macro | `src/doc_title.c:10` | `#define DT_REF_DIGITS` |
| `DT_REPLACEMENT` | macro | `src/doc_title.c:8` | `#define DT_REPLACEMENT` |
| `at_end_tag` | function | `src/doc_title.c:116` | `static int at_end_tag(const unsigned char *s, size_t i, size_t n, const char *name)` |
| `char_ref` | function | `src/doc_title.c:83` | `static size_t char_ref(const unsigned char *s, size_t n, uint32_t *cp)` |
| `dt_scan` | function | `src/doc_title.c:131` | `int dt_scan(const char *html, size_t len, char *out, size_t cap)` |
| `dt_writer` | struct | `src/doc_title.c:12` | `` |
| `find_end_tag` | function | `src/doc_title.c:125` | `static size_t find_end_tag(const unsigned char *s, size_t i, size_t n, const char *name)` |
| `is_ascii_space` | function | `src/doc_title.c:19` | `static int is_ascii_space(unsigned c)` |
| `is_bidi_control` | function | `src/doc_title.c:23` | `static int is_bidi_control(uint32_t cp)` |
| `lower` | function | `src/doc_title.c:28` | `static unsigned lower(unsigned c)` |
| `utf8_next` | function | `src/doc_title.c:62` | `static size_t utf8_next(const unsigned char *s, size_t n, uint32_t *cp)` |
| `DOM_QS_MAX_SELECTORS` | macro | `src/dom.c:448` | `#define DOM_QS_MAX_SELECTORS` |
| `IH_BLOCK_SIZE` | macro | `src/dom.c:916` | `#define IH_BLOCK_SIZE` |
| `_POSIX_C_SOURCE` | macro | `src/dom.c:11` | `#define _POSIX_C_SOURCE` |
| `char_kind` | function | `src/dom.c:1081` | `static int char_kind(const lxb_dom_node_t *n)` |
| `copy_ids` | function | `src/dom.c:404` | `static size_t copy_ids(const sm_entry *e, dom_node_id *out, size_t cap)` |
| `count` | function | `src/dom.c:512` | `* count (may exceed cap), and returns DOM_NODE_NONE. */ static dom_node_id qs_walk(const dom_inde...` |
| `dom_append_child` | function | `src/dom.c:803` | `dom_status dom_append_child(dom_index *idx, dom_node_id parent, dom_node_id child)` |
| `dom_attribute_names` | function | `src/dom.c:661` | `size_t dom_attribute_names(const dom_index *idx, dom_node_id node,                            con...` |
| `dom_build` | function | `src/dom.c:295` | `dom_status dom_build(const hp_document *doc, dom_index **out)` |
| `dom_child_node` | function | `src/dom.c:1104` | `dom_node_id dom_child_node(dom_index *idx, dom_node_id node, int last)` |
| `dom_clone_node` | function | `src/dom.c:1033` | `dom_status dom_clone_node(dom_index *idx, dom_node_id node, int deep, dom_node_id *out_id)` |
| `dom_closest` | function | `src/dom.c:571` | `dom_node_id dom_closest(const dom_index *idx, dom_node_id node,                         const cha...` |
| `dom_create_char_node` | function | `src/dom.c:1118` | `dom_status dom_create_char_node(dom_index *idx, int kind, const char *text, size_t len,          ...` |
| `dom_create_element` | function | `src/dom.c:783` | `dom_status dom_create_element(dom_index *idx, const char *tag, dom_node_id *out_id)` |
| `dom_document_position` | function | `src/dom.c:587` | `size_t dom_document_position(const dom_index *idx, dom_node_id node)` |
| `dom_document_title` | function | `src/dom.c:705` | `const char *dom_document_title(const dom_index *idx, size_t *len)` |
| `dom_first_child` | function | `src/dom.c:612` | `dom_node_id dom_first_child(const dom_index *idx, dom_node_id node)` |
| `dom_free` | function | `src/dom.c:337` | `void dom_free(dom_index *idx)` |
| `dom_get_attribute` | function | `src/dom.c:639` | `const char *dom_get_attribute(const dom_index *idx, dom_node_id node,                            ...` |
| `dom_get_by_class` | function | `src/dom.c:438` | `size_t dom_get_by_class(const dom_index *idx, const char *cls,                         dom_node_i...` |
| `dom_get_by_tag` | function | `src/dom.c:429` | `size_t dom_get_by_tag(const dom_index *idx, const char *tag,                       dom_node_id *o...` |
| `dom_get_connected_by_id` | function | `src/dom.c:381` | `dom_node_id dom_get_connected_by_id(const dom_index *idx, const char *id)` |
| `dom_get_element_by_id` | function | `src/dom.c:371` | `dom_node_id dom_get_element_by_id(const dom_index *idx, const char *id)` |
| `dom_get_inner_html` | function | `src/dom.c:985` | `dom_status dom_get_inner_html(const dom_index *idx, dom_node_id node,                            ...` |
| `dom_handle_of_native` | function | `src/dom.c:1132` | `dom_node_id dom_handle_of_native(dom_index *idx, const void *native)` |
| `dom_index` | struct | `src/dom.c:220` | `` |
| `dom_insert_before` | function | `src/dom.c:1015` | `dom_status dom_insert_before(dom_index *idx, dom_node_id parent, dom_node_id child,              ...` |
| `dom_is_connected` | function | `src/dom.c:377` | `int dom_is_connected(const dom_index *idx, dom_node_id node)` |
| `dom_live_by_tag` | function | `src/dom.c:411` | `size_t dom_live_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap)` |
| `dom_matches` | function | `src/dom.c:562` | `int dom_matches(const dom_index *idx, dom_node_id node, const char *selector)` |
| `dom_move_children` | function | `src/dom.c:1047` | `dom_status dom_move_children(dom_index *idx, dom_node_id src, dom_node_id parent,                ...` |

Next: [SYMBOLS_p13.md](SYMBOLS_p13.md)
