# API (page 18 of 32)
Previous: [API_p17.md](API_p17.md)

## src/css_internal.h
Depends on: `include/css.h`, `include/css_atrule.h`, `include/css_box.h`, `include/css_color.h`, `include/css_decl.h`, `include/css_gradient.h`, `include/css_index.h`, `include/css_length.h`, `include/css_mask.h`, `include/css_mq.h`, `include/css_nest.h`, `include/css_select.h`, `include/css_text.h`, `include/css_values.h`, `include/css_vars.h`, `include/flex_layout.h`, `include/webfont.h`
Imported by: `src/css.c`, `src/css_bg_layers.c`, `src/css_cascade.c`, `src/css_dispatch.c`, `src/css_expand.c`, `src/css_expand_fx.c`, `src/css_keyframes.c`, `src/css_number.c`, `src/css_rebase.c`, `src/css_transform.c`
- `emit` (function) `src/css_internal.h:65` `* * It must exceed the most slots ANY single declaration can emit (the widest today * is the `background` shorthand...`
- `var` (function) `src/css_internal.h:81` `* value holds var(), followed by the `span` declarations the page-global * resolution produced. ival indexes the...`
- `css_decl` (function) `src/css_internal.h:95` `* text and stores the INDEX in the css_decl (int-only, see P_BG_IMAGE_URL);`
- `through` (function) `src/css_internal.h:175` `* at the two SHARED chokepoints every property funnels through (the generic * dispatch tail, and emit_len for the...`
- `parse_num` (function) `src/css_internal.h:268` `int parse_num(const char *s, double *out, const char **endp);`
- `interp_color` (function) `src/css_internal.h:269` `int interp_color(const char *v);`
- `color_ok` (function) `src/css_internal.h:270` `int color_ok(int c);`
- `css_wide_keyword` (function) `src/css_internal.h:271` `int css_wide_keyword(const char *v);`
- `bg_alpha_of` (function) `src/css_internal.h:272` `int bg_alpha_of(const char *v);`
- `interp_bg` (function) `src/css_internal.h:273` `int interp_bg(const char *v);`
- `expand_bg_image` (function) `src/css_internal.h:274` `int expand_bg_image(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap);`
- `expand_background` (function) `src/css_internal.h:276` `int expand_background(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t...`
- `emit_len` (function) `src/css_internal.h:278` `int emit_len(css_decl *dst, int cap, int slot, const char *val, int allow_auto, int allow_neg);`
- `expand_box4` (function) `src/css_internal.h:280` `int expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg, css_decl *dst, int cap);`
- `expand_box2` (function) `src/css_internal.h:282` `int expand_box2(const char *val, int slot_start, int slot_end, int allow_auto, int allow_neg, css_decl *dst, int cap);`
- `interp_len` (function) `src/css_internal.h:284` `int interp_len(const char *v, int allow_auto, int *out);`
- `interp_lp` (function) `src/css_internal.h:285` `int interp_lp(const char *v, int allow_auto, int allow_pct, int *out_px, int *out_pm);`
- `lp_can_be_nonneg` (function) `src/css_internal.h:287` `int lp_can_be_nonneg(int px_val, int pct_pm);`
- `next_ws_token` (function) `src/css_internal.h:288` `int next_ws_token(const char **p, char *tok, size_t cap);`
- `interp_align` (function) `src/css_internal.h:289` `int interp_align(const char *v);`
- `interp_fontsize_ex` (function) `src/css_internal.h:290` `int interp_fontsize_ex(const char *v, int *abs_out);`
- `interp_lineheight` (function) `src/css_internal.h:291` `int interp_lineheight(const char *v);`
- `interp_weight` (function) `src/css_internal.h:292` `int interp_weight(const char *v);`
- `interp_style` (function) `src/css_internal.h:293` `int interp_style(const char *v);`
- `interp_textdeco` (function) `src/css_internal.h:294` `int interp_textdeco(const char *v);`
- `interp_display` (function) `src/css_internal.h:295` `int interp_display(const char *v);`
- `interp_gap` (function) `src/css_internal.h:296` `int interp_gap(const char *v);`
- `interp_justify` (function) `src/css_internal.h:297` `int interp_justify(const char *v);`
- `expand_grid_template_cols` (function) `src/css_internal.h:298` `int expand_grid_template_cols(const char *val, css_decl *dst, int cap);`
- `interp_fontfamily` (function) `src/css_internal.h:299` `int interp_fontfamily(const char *v);`
- `interp_texttransform` (function) `src/css_internal.h:300` `int interp_texttransform(const char *v);`
- `interp_opacity` (function) `src/css_internal.h:301` `int interp_opacity(const char *v);`
- `expand_valign` (function) `src/css_internal.h:302` `int expand_valign(const char *val, css_decl *dst, int cap);`
- `interp_whitespace` (function) `src/css_internal.h:303` `int interp_whitespace(const char *v);`
- `interp_tabsize` (function) `src/css_internal.h:304` `int interp_tabsize(const char *v);`
- `interp_textdeco_style` (function) `src/css_internal.h:305` `int interp_textdeco_style(const char *v);`
- `interp_textdeco_thickness` (function) `src/css_internal.h:306` `int interp_textdeco_thickness(const char *v);`
- `interp_aspect_ratio` (function) `src/css_internal.h:307` `int interp_aspect_ratio(const char *v, int *num, int *den);`
- `interp_direction` (function) `src/css_internal.h:308` `int interp_direction(const char *v);`
- `interp_liststyle` (function) `src/css_internal.h:309` `int interp_liststyle(const char *v);`
- `emit_spacing` (function) `src/css_internal.h:310` `int emit_spacing(css_decl *dst, int cap, int slot, const char *val);`
- `expand_shadow` (function) `src/css_internal.h:311` `int expand_shadow(const char *val, css_decl *dst, int cap);`
- `interp_position` (function) `src/css_internal.h:312` `int interp_position(const char *v);`
- `interp_boxsizing` (function) `src/css_internal.h:313` `int interp_boxsizing(const char *v);`
- `interp_float` (function) `src/css_internal.h:314` `int interp_float(const char *v);`
- `interp_clear` (function) `src/css_internal.h:315` `int interp_clear(const char *v);`
- `interp_visibility` (function) `src/css_internal.h:316` `int interp_visibility(const char *v);`
- `interp_overflow` (function) `src/css_internal.h:317` `int interp_overflow(const char *v);`
- `expand_overflow` (function) `src/css_internal.h:318` `int expand_overflow(const char *val, css_decl *dst, int cap);`
- `interp_cursor` (function) `src/css_internal.h:319` `int interp_cursor(const char *v);`
- `interp_text_overflow` (function) `src/css_internal.h:320` `int interp_text_overflow(const char *v);`
- `interp_word_break` (function) `src/css_internal.h:321` `int interp_word_break(const char *v);`
- `interp_overflow_wrap` (function) `src/css_internal.h:322` `int interp_overflow_wrap(const char *v);`
- `interp_border_collapse` (function) `src/css_internal.h:323` `int interp_border_collapse(const char *v);`
- `interp_border_spacing` (function) `src/css_internal.h:324` `int interp_border_spacing(const char *v);`
- `interp_empty_cells` (function) `src/css_internal.h:325` `int interp_empty_cells(const char *v);`
- `interp_caption_side` (function) `src/css_internal.h:326` `int interp_caption_side(const char *v);`
- `interp_table_layout` (function) `src/css_internal.h:327` `int interp_table_layout(const char *v);`
- `interp_font_variant` (function) `src/css_internal.h:328` `int interp_font_variant(const char *v);`
- `interp_hyphens` (function) `src/css_internal.h:329` `int interp_hyphens(const char *v);`
- `interp_user_select` (function) `src/css_internal.h:330` `int interp_user_select(const char *v);`
- `interp_caret_color` (function) `src/css_internal.h:331` `int interp_caret_color(const char *v);`
- `interp_appearance` (function) `src/css_internal.h:332` `int interp_appearance(const char *v);`
- `interp_pointer_events` (function) `src/css_internal.h:333` `int interp_pointer_events(const char *v);`
- `interp_bg_repeat2` (function) `src/css_internal.h:334` `int interp_bg_repeat2(const char *v);`
- `expand_background_layer` (function) `src/css_internal.h:335` `int expand_background_layer(const char *val, css_decl *dst, int cap);`
- `expand_mask_geometry` (function) `src/css_internal.h:336` `int expand_mask_geometry(const char *prop, const char *val, css_decl *dst, int cap);`
- `emit_mask_image` (function) `src/css_internal.h:337` `int emit_mask_image(const char *prop, const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t...`
- `interp_bg_size` (function) `src/css_internal.h:339` `int interp_bg_size(const char *v);`
- `interp_bg_clip` (function) `src/css_internal.h:340` `int interp_bg_clip(const char *v);`
- `interp_bg_origin` (function) `src/css_internal.h:341` `int interp_bg_origin(const char *v);`
- `interp_bg_attachment` (function) `src/css_internal.h:342` `int interp_bg_attachment(const char *v);`
- `interp_isolation` (function) `src/css_internal.h:343` `int interp_isolation(const char *v);`
- `interp_contain` (function) `src/css_internal.h:344` `int interp_contain(const char *v);`
- `interp_content_visibility` (function) `src/css_internal.h:345` `int interp_content_visibility(const char *v);`
- `interp_image_rendering` (function) `src/css_internal.h:346` `int interp_image_rendering(const char *v);`
- `interp_accent_color` (function) `src/css_internal.h:347` `int interp_accent_color(const char *v);`
- `interp_print_color_adjust` (function) `src/css_internal.h:348` `int interp_print_color_adjust(const char *v);`
- `interp_forced_color_adjust` (function) `src/css_internal.h:349` `int interp_forced_color_adjust(const char *v);`
- `interp_mix_blend_mode` (function) `src/css_internal.h:350` `int interp_mix_blend_mode(const char *v);`
- `interp_object_pos` (function) `src/css_internal.h:351` `int interp_object_pos(const char *v);`
- `interp_object_fit` (function) `src/css_internal.h:352` `int interp_object_fit(const char *v);`
- `interp_list_style_pos` (function) `src/css_internal.h:353` `int interp_list_style_pos(const char *v);`
- `interp_font_kerning` (function) `src/css_internal.h:354` `int interp_font_kerning(const char *v);`
- `interp_text_rendering` (function) `src/css_internal.h:355` `int interp_text_rendering(const char *v);`
- `interp_font_stretch` (function) `src/css_internal.h:356` `int interp_font_stretch(const char *v);`
- `interp_resize` (function) `src/css_internal.h:357` `int interp_resize(const char *v);`
- `interp_scroll_behavior` (function) `src/css_internal.h:358` `int interp_scroll_behavior(const char *v);`
- `interp_touch_action` (function) `src/css_internal.h:359` `int interp_touch_action(const char *v);`
- `interp_overscroll_behavior` (function) `src/css_internal.h:360` `int interp_overscroll_behavior(const char *v);`
- `interp_backface_visibility` (function) `src/css_internal.h:361` `int interp_backface_visibility(const char *v);`
- `interp_int` (function) `src/css_internal.h:362` `int interp_int(const char *v, int *out);`
- `interp_border_style` (function) `src/css_internal.h:363` `int interp_border_style(const char *v);`
- `interp_bwidth1` (function) `src/css_internal.h:364` `int interp_bwidth1(const char *v);`
- `expand_border_radius` (function) `src/css_internal.h:365` `int expand_border_radius(const char *val, css_decl *dst, int cap);`
- `emit_radius_corner` (function) `src/css_internal.h:366` `int emit_radius_corner(css_decl *dst, int cap, int slot, const char *val);`
- `interp_bw_tok` (function) `src/css_internal.h:367` `int interp_bw_tok(const char *t, int *o);`
- `interp_bs_tok` (function) `src/css_internal.h:368` `int interp_bs_tok(const char *t, int *o);`
- `interp_border_color` (function) `src/css_internal.h:369` `int interp_border_color(const char *v);`
- `interp_bc_tok` (function) `src/css_internal.h:370` `int interp_bc_tok(const char *t, int *o);`
- `expand_quad` (function) `src/css_internal.h:371` `int expand_quad(const char *val, int slot_top, tok_interp f, css_decl *dst, int cap);`
- `expand_border_shorthand` (function) `src/css_internal.h:372` `int expand_border_shorthand(const char *val, int mask, css_decl *dst, int cap);`
- `interp_outline_style` (function) `src/css_internal.h:373` `int interp_outline_style(const char *v);`
- `expand_outline` (function) `src/css_internal.h:374` `int expand_outline(const char *val, css_decl *dst, int cap);`
- `interp_column_count` (function) `src/css_internal.h:375` `int interp_column_count(const char *v);`
- `interp_column_width` (function) `src/css_internal.h:376` `int interp_column_width(const char *v);`
- `expand_columns` (function) `src/css_internal.h:377` `int expand_columns(const char *val, css_decl *dst, int cap);`
- `expand_flex_flow` (function) `src/css_internal.h:378` `int expand_flex_flow(const char *val, css_decl *dst, int cap);`
- `expand_column_rule` (function) `src/css_internal.h:379` `int expand_column_rule(const char *val, css_decl *dst, int cap);`
- `first_comma_item` (function) `src/css_internal.h:380` `void first_comma_item(const char *val, char *buf, size_t cap);`
- `comma_item_len` (function) `src/css_internal.h:381` `size_t comma_item_len(const char *val);`
- `css_layer_slot` (function) `src/css_internal.h:385` `int css_layer_slot(int prop, int base);` -- (spec/css_bg_layers.md).
- `css_remap_layer` (function) `src/css_internal.h:386` `int css_remap_layer(css_decl *dst, int n, int base);`
- `cbl_geometry` (function) `src/css_internal.h:388` `int cbl_geometry(const char *prop, const char *val, css_decl *dst, int cap);` -- (spec/css_bg_layers.md).
- `cbl_image` (function) `src/css_internal.h:390` `int cbl_image(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap);` -- (spec/css_bg_layers.md).
- `cbl_second_of_shorthand` (function) `src/css_internal.h:392` `int cbl_second_of_shorthand(const char *val, css_decl *dst, int n, int cap, char (*urltab)[CSS_URL_MAX], size_t...` -- (spec/css_bg_layers.md).
- `expand_filter` (function) `src/css_internal.h:394` `int expand_filter(const char *val, css_decl *dst, int cap);`
- `expand_backdrop_filter` (function) `src/css_internal.h:395` `int expand_backdrop_filter(const char *val, css_decl *dst, int cap);`
- `expand_bg_position` (function) `src/css_internal.h:396` `int expand_bg_position(const char *val, css_decl *dst, int cap);`
- `expand_bg_size` (function) `src/css_internal.h:397` `int expand_bg_size(const char *val, css_decl *dst, int cap);`
- `expand_counter_decls` (function) `src/css_internal.h:398` `int expand_counter_decls(const char *prop, const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX]...`
- `expand_content` (function) `src/css_internal.h:401` `int expand_content(const char *decl, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent...`
- `expand_grid_areas` (function) `src/css_internal.h:403` `int expand_grid_areas(const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent...`
- `expand_grid_line` (function) `src/css_internal.h:406` `int expand_grid_line(const char *val, css_decl *dst, int cap, int p_start, int p_end);`
- `expand_grid_area` (function) `src/css_internal.h:407` `int expand_grid_area(const char *val, css_decl *dst, int cap);`
- `expand_grid_names` (function) `src/css_internal.h:408` `int expand_grid_names(const char *val, css_decl *dst, int cap, int n, int slot, char (*contenttab)[CSS_URL_MAX]...`
- `expand_grid_template` (function) `src/css_internal.h:410` `int expand_grid_template(const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent...`
- `expand_box_shadow` (function) `src/css_internal.h:413` `int expand_box_shadow(const char *val, css_decl *dst, int cap);`
- `interp_flex_factor` (function) `src/css_internal.h:414` `int interp_flex_factor(const char *v);`
- `interp_flex_basis` (function) `src/css_internal.h:415` `int interp_flex_basis(const char *v, int *out);`
- `expand_flex` (function) `src/css_internal.h:416` `int expand_flex(const char *val, css_decl *dst, int cap);`
- `interp_align_kw` (function) `src/css_internal.h:417` `int interp_align_kw(const char *v, int allow_auto, int allow_dist);`
- `interp_flex_direction` (function) `src/css_internal.h:418` `int interp_flex_direction(const char *v);`
- `interp_box_orient` (function) `src/css_internal.h:419` `int interp_box_orient(const char *v);`
- `interp_flex_pack` (function) `src/css_internal.h:420` `int interp_flex_pack(const char *v);`
- `interp_flex_line_pack` (function) `src/css_internal.h:421` `int interp_flex_line_pack(const char *v);`
- `interp_flex_wrap` (function) `src/css_internal.h:422` `int interp_flex_wrap(const char *v);`
- `interp_grid_flow` (function) `src/css_internal.h:423` `int interp_grid_flow(const char *v);`
- `copy_trim` (function) `src/css_internal.h:424` `size_t copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap);`
- `strip_important` (function) `src/css_internal.h:425` `int strip_important(char *val);`
- `has_double_dash` (function) `src/css_internal.h:426` `int has_double_dash(const char *p, size_t n);`
- `selector_matches_root` (function) `src/css_internal.h:427` `int selector_matches_root(const char *s, size_t a, size_t b, const css_media *m, const char *root_scope);`
- `selector_is_root_scoped` (function) `src/css_internal.h:429` `int selector_is_root_scoped(const char *s, size_t a, size_t b, const char *root_scope);`
- `expand_transform` (function) `src/css_internal.h:432` `int expand_transform(const char *val, css_decl *dst, int cap);` -- int interp_flex_direction(const char *v); int interp_box_orient(const char *v); int interp_flex_pack(const char *v)...
- `expand_individual_transform` (function) `src/css_internal.h:433` `int expand_individual_transform(const char *prop, const char *val, css_decl *dst, int cap);`
- `fold_individual_transforms` (function) `src/css_internal.h:434` `void fold_individual_transforms(css_style *o);`
- `expand_transform_functions` (function) `src/css_internal.h:436` `int expand_transform_functions(const char *val, css_decl *dst, int cap);` -- int interp_flex_wrap(const char *v); int interp_grid_flow(const char *v); size_t copy_trim(const char *s, size_t a...
- `tr_mul` (function) `src/css_internal.h:437` `void tr_mul(double out[6], const double l[6], const double r[6]);`
- `tr_decompose` (function) `src/css_internal.h:438` `int tr_decompose(const double m[6], int *tx, int *ty, int *rot, int *sx, int *sy, int *skx);`
- `expand_transform_origin` (function) `src/css_internal.h:439` `int expand_transform_origin(const char *val, css_decl *dst, int cap);`
- `expand_gap` (function) `src/css_internal.h:440` `int expand_gap(const char *val, css_decl *dst, int cap);`
- `expand_place` (function) `src/css_internal.h:441` `int expand_place(const char *prop, const char *val, css_decl *dst, int cap);`
- `expand_clip` (function) `src/css_internal.h:442` `int expand_clip(const char *val, css_decl *dst, int cap);`
- `expand_clip_path` (function) `src/css_internal.h:443` `int expand_clip_path(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap);`
- `font_list_alias` (function) `src/css_internal.h:445` `void font_list_alias(const css_sheet *sheet, const char *ls, char *out, size_t cap);`
- `expand_fontfamily` (function) `src/css_internal.h:446` `int expand_fontfamily(const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent...`
- `expand_font` (function) `src/css_internal.h:449` `int expand_font(const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t...`
- `css_fold_numbers` (function) `src/css_internal.h:453` `int css_fold_numbers(const char *val, char *out, size_t cap);` -- int expand_transform_origin(const char *val, css_decl *dst, int cap); int expand_gap(const char *val, css_decl *dst...
- `interpret_prop` (function) `src/css_internal.h:455` `int interpret_prop(const char *prop, const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t...`
- `drop_record` (function) `src/css_internal.h:459` `void drop_record(css_drop_log *log, const char *prop, const char *val, int cause);`
- `raw_add` (function) `src/css_internal.h:460` `int raw_add(css_sheet *sh, const char *a, size_t al, const char *b, size_t bl);`
- `interpret_decls` (function) `src/css_internal.h:461` `size_t interpret_decls(const char *s, size_t n, css_decl *dst, size_t cap, const cvr_scope *vs, css_sheet *rawsh...`
- `sel_list_comma` (function) `src/css_internal.h:466` `size_t sel_list_comma(const char *s, size_t i, size_t end);`
- `cq_holds` (function) `src/css_internal.h:467` `int cq_holds(const css_sheet *sheet, int id, const cmq_container *scope);`
- `collect_custom_props_scoped` (function) `src/css_internal.h:468` `void collect_custom_props_scoped(const char *s, size_t start, size_t end, const css_media *m, const char...`
- `parse_block` (function) `src/css_internal.h:471` `void parse_block(css_sheet *sh, const char *s, size_t start, size_t end, const css_media *media, int depth...`
- `css_media_height` (function) `src/css_internal.h:473` `int css_media_height(const css_media *m);`
- `strip_comments` (function) `src/css_internal.h:476` `char *strip_comments(const char *text, size_t len, size_t *outlen);` -- Removes C-style block comments (never inside a string) and a leading BOM into a fresh * NUL-terminated buffer; each...
- `len_rebase` (function) `src/css_internal.h:477` `char *len_rebase(const char *s, size_t n, const len_rebase_ctx *c, size_t *outlen);`
- `apply_decl` (function) `src/css_internal.h:478` `void apply_decl(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv, const css_decl *d, int spec, int layer...`
- `computed_font_size` (function) `src/css_internal.h:483` `double computed_font_size(const css_style *o, const css_element *el);`
- `sheet_viewport` (function) `src/css_internal.h:489` `void sheet_viewport(const css_sheet *sheet, double *w, double *h);` -- NUL-terminated buffer; each comment becomes one space.
- `css_motion_list` (function) `src/css_internal.h:492` `int css_motion_list(int slot);` -- void apply_decl(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv, const css_decl *d, int spec, int layer...
- `expand_motion` (function) `src/css_internal.h:493` `int expand_motion(const char *prop, const char *val, css_decl *dst, int cap, char (*tab)[CSS_URL_MAX], size_t *n...` -- const css_decl *d, int spec, int layer, int ord, const char (*urltab)[CSS_URL_MAX], const char...
- `css_parse_keyframes` (function) `src/css_internal.h:496` `void css_parse_keyframes(css_sheet *sh, const char *s, size_t name, size_t open, size_t end, css_drop_log *log);` -- const css_element *el, const css_sheet *sheet); double computed_font_size(const css_style *o, const css_element...

## src/css_keyframes.c
Depends on: `src/css_internal.h`
- `css_motion_list` (function) `src/css_keyframes.c:14` `int css_motion_list(int slot)`
- `emit` (function) `src/css_keyframes.c:20` `static void emit(css_decl *d, int list, const char *txt, char (*tab)[CSS_URL_MAX], size_t *n, siz...` -- #include <stdlib.h> #include <string.h> static const int SLOT[CMO_LISTS] = { P_ANIM_NAME, P_ANIM_DURATION...
- `expand_motion` (function) `src/css_keyframes.c:32` `int expand_motion(const char *prop, const char *val, css_decl *dst, int cap,
                  ch...`
- `css_motion_vals` (function) `src/css_keyframes.c:50` `void css_motion_vals(const css_style *s, cmo_vals *o)`
- `len_x` (function) `src/css_keyframes.c:81` `static int32_t len_x(const css_style *s, int px, int pct, int32_t none)` -- o->v[CMO_V_BG_R] = (float)(s->background >> 16 & 255) / 255.f * a; o->v[CMO_V_BG_G] = (float)(s->background >> 8 &...
- `mix_x` (function) `src/css_keyframes.c:87` `static int32_t mix_x(const int *v, int n)`
- `css_motion_x` (function) `src/css_keyframes.c:92` `void css_motion_x(const css_style *s, int32_t o[CMO_NX])`
- `groups_of` (function) `src/css_keyframes.c:127` `static uint32_t groups_of(const css_decl *d, int n)` -- o[CMO_X_VISIBILITY] = s->visibility == CSS_VIS_HIDDEN || s->visibility == CSS_VIS_COLLAPSE; const int sh[] = {...
- `kf_slot` (function) `src/css_keyframes.c:140` `static cmo_kf *kf_slot(css_sheet *sh)`
- `ws` (function) `src/css_keyframes.c:152` `static int ws(char c)`
- `css_parse_keyframes` (function) `src/css_keyframes.c:154` `void css_parse_keyframes(css_sheet *sh, const char *s, size_t name, size_t open, size_t end, css_...`
- `css_keyframes` (function) `src/css_keyframes.c:200` `const cmo_kf *css_keyframes(const css_sheet *sheet, size_t *n)`

## src/css_length.c
Depends on: `include/css.h`, `include/css_length.h`
- `know` (function) `src/css_length.c:7` `* this module cannot know (real font metrics, the viewport) arrives through
 * cl_ctx rather than...`
- `cl_unit_eq` (function) `src/css_length.c:30` `static int cl_unit_eq(const char *unit, size_t len, const char *lit)` -- ASCII case-insensitive compare of a possibly-unterminated unit slice against a lowercase literal.
- `cl_font_size` (function) `src/css_length.c:56` `static double cl_font_size(const cl_ctx *ctx)` -- The element's font-size, falling back to the CSS initial value when the caller left it unset.
- `cl_root_font_size` (function) `src/css_length.c:60` `static double cl_root_font_size(const cl_ctx *ctx)`
- `cl_metric_or` (function) `src/css_length.c:67` `static double cl_metric_or(double measured, double ratio, const cl_ctx *ctx)` -- A font metric, or the fallback the spec itself names for when that metric is unavailable -- expressed as a ratio of...
- `cl_viewport_scale` (function) `src/css_length.c:80` `static int cl_viewport_scale(const char *u, size_t len, const cl_ctx *ctx, double *per)` -- Viewport-relative units (section 6.2).
- `cl_ctx_initial` (function) `src/css_length.c:100` `cl_ctx cl_ctx_initial(void)`
- `cl_unit_scale` (function) `src/css_length.c:117` `cl_status cl_unit_scale(const char *unit, size_t unit_len,
                        const cl_ctx *...`
- `cl_is_length_unit` (function) `src/css_length.c:167` `int cl_is_length_unit(const char *unit, size_t unit_len)`
- `cl_unit_is_font_relative` (function) `src/css_length.c:174` `int cl_unit_is_font_relative(const char *unit, size_t unit_len)`
- `cl_em_refit` (function) `src/css_length.c:219` `double cl_em_refit(double px, double em, double from_font_size, double font_size)`
- `cl_parse_number` (function) `src/css_length.c:233` `static int cl_parse_number(const char **pp, const char *end, double *out)` -- Parses a CSS <number> (CSS Syntax 4.3.12) without strtod -- strtod is locale-dependent, and a locale whose decimal...
- `cl_number` (function) `src/css_length.c:292` `int cl_number(const char *s, double *out, const char **endp)`
- `cl_resolve_core` (function) `src/css_length.c:309` `static cl_status cl_resolve_core(const char *value, const cl_ctx *ctx, cl_lp *out)` -- The shared core of cl_resolve and cl_resolve_lp: tokenize <number><unit> and resolve it into the two components of a...
- `cl_resolve` (function) `src/css_length.c:383` `cl_status cl_resolve(const char *value, const cl_ctx *ctx, double *out_px)`
- `cl_resolve_lp` (function) `src/css_length.c:397` `cl_status cl_resolve_lp(const char *value, const cl_ctx *ctx, cl_lp *out)`
- `cl_lp_used` (function) `src/css_length.c:401` `double cl_lp_used(cl_lp lp, double basis)`
- `cq_ident_ch` (function) `src/css_length.c:410` `static int cq_ident_ch(char c)`
- `cq_unit` (function) `src/css_length.c:417` `static int cq_unit(const char *s, size_t n)` -- The cq unit spelled by s[0,n) (case-insensitive): 1 w, 2 h, 3 min, 4 max; 0 otherwise. * cqi/cqb are the...
- `cq_format_px` (function) `src/css_length.c:431` `static size_t cq_format_px(double v, char *buf)` -- px as text without the locale (snprintf's %g would print "2,5" under a ',' locale): at * most 4 decimals, trailing...
- `cq_scan` (function) `src/css_length.c:458` `static size_t cq_scan(const char *s, double w, double h, char *out, size_t cap, int *found)` -- char d[4]; for (int k = 3; k >= 0; --k) { d[k] = (char)('0' + fp % 10ull); fp /= 10ull; } int last = 3; while (last...
- `cl_cq_rewrite` (function) `src/css_length.c:515` `size_t cl_cq_rewrite(const char *s, double w, double h, double fw, double fh,
                   ...`
- `cl_has_cq_units` (function) `src/css_length.c:524` `int cl_has_cq_units(const char *s)`

## src/css_mask.c
Depends on: `include/css_gradient.h`, `include/css_mask.h`
- `ieq` (function) `src/css_mask.c:13` `static int ieq(const char *a, const char *b)`
- `cm_is_mask_prop` (function) `src/css_mask.c:19` `int cm_is_mask_prop(const char *prop)`
- `cm_encode_layer` (function) `src/css_mask.c:26` `void cm_encode_layer(const cm_layer *l, int *meta, int *alphas, int *poss)`
- `cm_decode_layer` (function) `src/css_mask.c:47` `void cm_decode_layer(int meta, int alphas, int poss, cm_layer *out)`
- `split` (function) `src/css_mask.c:65` `static int split(const char *s, int comma, char (*out)[CM_TOK_MAX], int max)` -- out->kind = 1; out->nst = (meta >> 4) & 0xf; if (out->nst < 2) out->nst = 2; if (out->nst > 4) out->nst = 4...
- `composite_word` (function) `src/css_mask.c:92` `static int composite_word(const char *t, int webkit)`
- `clip_word` (function) `src/css_mask.c:106` `static int clip_word(const char *t)`
- `image_layer` (function) `src/css_mask.c:114` `static int image_layer(const char *tok, cm_layer *l)` -- if (ieq(t, "source-in")) return CM_COMP_INTERSECT; if (ieq(t, "xor")) return CM_COMP_EXCLUDE; } return -1; } static...
- `emit_layers` (function) `src/css_mask.c:137` `static int emit_layers(css_decl *dst, int cap, int shorthand, const char *val)`
- `cm_expand` (function) `src/css_mask.c:206` `int cm_expand(const char *prop, const char *val, css_decl *dst, int cap, int webkit_vocab)`

## src/css_motion.c
Depends on: `include/css_motion.h`
- `cmo_hash` (function) `src/css_motion.c:15` `uint32_t cmo_hash(const char *s, size_t n)`
- `blank` (function) `src/css_motion.c:21` `static int blank(char c)`
- `is` (function) `src/css_motion.c:47` `static int is(const char *a, size_t n, const char *w)`
- `word` (function) `src/css_motion.c:49` `static int word(const char *a, size_t n, const char *const *w, int nw)`
- `num` (function) `src/css_motion.c:54` `static int num(const char *a, size_t n, double *out, const char **rest)`
- `time_ms` (function) `src/css_motion.c:67` `static int time_ms(const char *a, size_t n, double *out)`
- `cmo_parse_ease` (function) `src/css_motion.c:79` `int cmo_parse_ease(const char *a, size_t n, cmo_ease *out)`
- `bez` (function) `src/css_motion.c:120` `static double bez(double a, double b, double t)`
- `cmo_ease_at` (function) `src/css_motion.c:125` `double cmo_ease_at(const cmo_ease *e, double t)`
- `cmo_longhand` (function) `src/css_motion.c:149` `int cmo_longhand(const char *p)`
- `ident` (function) `src/css_motion.c:157` `static int ident(const char *a, size_t n)`
- `group_of` (function) `src/css_motion.c:166` `static uint32_t group_of(const char *a, size_t n)`
- `keep` (function) `src/css_motion.c:188` `static void keep(char dst[CMO_IDENT], const char *a, size_t n)`
- `item` (function) `src/css_motion.c:194` `static int item(cmo_css *c, int list, int i, const char *a, size_t n)` -- int i = word(a, n, W, (int)(sizeof W / sizeof *W)); return i < 0 ?
- `cmo_set` (function) `src/css_motion.c:229` `int cmo_set(cmo_css *c, int list, const char *val)`
- `append` (function) `src/css_motion.c:247` `static int append(char *out, int first, const char *a, size_t n)`
- `cmo_shorthand` (function) `src/css_motion.c:256` `int cmo_shorthand(const char *val, int transition, char out[CMO_LISTS][CMO_TEXT])`
- `ease_text` (function) `src/css_motion.c:298` `static int ease_text(const cmo_ease *e, char *o, size_t cap)`
- `cmo_text` (function) `src/css_motion.c:307` `size_t cmo_text(const cmo_css *c, int list, char *out, size_t cap)`
- `cmo_trans_groups` (function) `src/css_motion.c:333` `uint32_t cmo_trans_groups(const cmo_css *c)`
- `cmo_has_anim` (function) `src/css_motion.c:342` `int cmo_has_anim(const cmo_css *c)`
- `cmo_take` (function) `src/css_motion.c:349` `void cmo_take(cmo_vals *d, const cmo_vals *s, uint32_t g)`
- `cmo_mix` (function) `src/css_motion.c:356` `void cmo_mix(cmo_vals *o, const cmo_vals *a, const cmo_vals *b, double p)`
- `cmo_diff` (function) `src/css_motion.c:363` `uint32_t cmo_diff(const cmo_vals *a, const cmo_vals *b, uint32_t g)`
- `cmo_kf_add` (function) `src/css_motion.c:371` `void cmo_kf_add(cmo_kf *kf, double at, const cmo_vals *v, const cmo_ease *e)`
- `room` (function) `src/css_motion.c:388` `static int room(void **p, size_t *cap, size_t n, size_t max, size_t size)`
- `cmo_table_kf` (function) `src/css_motion.c:400` `const cmo_kf *cmo_table_kf(const cmo_table *t, uint32_t name)`
- `cmo_table_add` (function) `src/css_motion.c:405` `int cmo_table_add(cmo_table *t, int32_t node, const cmo_css *c, const cmo_vals *base, const int32...`
- `dup_of` (function) `src/css_motion.c:429` `static void *dup_of(const void *p, size_t n, size_t size, int *bad)`
- `cmo_table_copy` (function) `src/css_motion.c:437` `int cmo_table_copy(cmo_table *d, const cmo_table *s)`
- `cmo_table_free` (function) `src/css_motion.c:448` `void cmo_table_free(cmo_table *t)`
- `ease_ok` (function) `src/css_motion.c:456` `static int ease_ok(const cmo_ease *e)`
- `vals_ok` (function) `src/css_motion.c:461` `static int vals_ok(const cmo_vals *v)`
- `cmo_table_ok` (function) `src/css_motion.c:467` `int cmo_table_ok(const cmo_table *t)`

## src/css_mq.c
Depends on: `include/css_box.h`, `include/css_length.h`, `include/css_mq.h`
- `lower_ch` (function) `src/css_mq.c:32` `static char lower_ch(char c)`
- `is_space` (function) `src/css_mq.c:36` `static int is_space(char c)`
- `is_ident_ch` (function) `src/css_mq.c:40` `static int is_ident_ch(char c)`
- `skip_ws` (function) `src/css_mq.c:45` `static void skip_ws(mq_cur *c)`
- `read_word` (function) `src/css_mq.c:50` `static int read_word(mq_cur *c, char *w, size_t cap)` -- static int is_space(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f'; } static int...
- `peek_word` (function) `src/css_mq.c:62` `static int peek_word(const mq_cur *c, char *w, size_t cap)` -- /* Reads one identifier at the cursor (lowercased into w); 0 if none. static int read_word(mq_cur *c, char *w...
- `and3` (function) `src/css_mq.c:67` `static int and3(int a, int b)`
- `or3` (function) `src/css_mq.c:73` `static int or3(int a, int b)`
- `not3` (function) `src/css_mq.c:79` `static int not3(int a)`
- `copy_trim_lower` (function) `src/css_mq.c:84` `static int copy_trim_lower(const char *s, size_t a, size_t b, char *dst, size_t cap)` -- return MQ_TRUE; } static int or3(int a, int b) { if (a == MQ_TRUE || b == MQ_TRUE) return MQ_TRUE; if (a ==...
- `feature_of` (function) `src/css_mq.c:107` `static fval feature_of(const char *name, const cmq_env *env)` -- /* --- feature values --- typedef enum { FV_NONE, FV_NUM, FV_KW } fv_kind; typedef struct fval { fv_kind     kind...
- `read_num` (function) `src/css_mq.c:163` `static int read_num(const char *t, double *out, const char **end)` -- } else if (strcmp(name, "update") == 0) { v.kind = FV_KW; v.kw = "fast"; } else if (strcmp(name, "overflow-block")...
- `parse_value` (function) `src/css_mq.c:168` `static int parse_value(const char *t, int unit, double *out)` -- || strcmp(name, "video-dynamic-range") == 0) { v.kind = FV_KW; v.kw = "standard"; } else if (strcmp(name, "scan") ==...
- `cmp_op` (function) `src/css_mq.c:208` `static int cmp_op(double lhs, int op, double rhs)` -- if (strcmp(e, "dpcm") == 0) { out = n * CMQ_CM_PER_IN / CMQ_DPI_PER_DPPX; return 1; } return 0; } if (*e != '\0')...
- `flip_op` (function) `src/css_mq.c:220` `static int flip_op(int op)` -- /* op: '<' '<=' '>' '>=' '=' encoded as 1..5.
- `bool_ctx` (function) `src/css_mq.c:231` `static int bool_ctx(const fval *v)` -- } /* Flips an operator so that `v op name` reads `name op' v`. static int flip_op(int op) { switch (op) { case 1...
- `eval_plain` (function) `src/css_mq.c:239` `static int eval_plain(const char *name, const char *value, const cmq_env *env)` -- case 4: return 2; default: return op; } } /* Boolean context (MQ4 2.4.2): true unless the value is 0 or `none`....
- `read_op` (function) `src/css_mq.c:268` `static int read_op(const char **p)` -- fval f = feature_of(base, env); if (f.kind == FV_NONE) return MQ_UNKNOWN; if (f.kind == FV_KW) { if (range != 0)...
- `eval_range` (function) `src/css_mq.c:282` `static int eval_range(const char *t, const cmq_env *env)` -- static int read_op(const char **p) { const char *q = *p; int op = 0; if (q[0] == '<' && q[1] == '=') { op = 2; q +=...
- `eval_feature` (function) `src/css_mq.c:330` `static int eval_feature(const char *s, size_t a, size_t b, const cmq_env *env)` -- } /* v1 op name op v2: both operators point the same way (MQ4 grammar). int lt = (ops[0] == 1 || ops[0] == 2) &&...
- `eval_in_parens` (function) `src/css_mq.c:355` `static int eval_in_parens(mq_cur *c, int depth)` -- if (name[0] == '\0' || value[0] == '\0') return MQ_UNKNOWN; return eval_plain(name, value, env); } if (strpbrk(t...
- `eval_cond` (function) `src/css_mq.c:382` `static int eval_cond(mq_cur *c, int depth)` -- mq_cur in = { c->s, open + 1, close, c->env }; skip_ws(&in); char w[16]; int nested = (in.i < in.b && in.s[in.i] ==...
- `eval_query` (function) `src/css_mq.c:406` `static int eval_query(const char *s, size_t a, size_t b, const cmq_env *env)` -- skip_ws(c); if (c->i >= c->b) break; mq_cur save = *c; if (!read_word(c, w, sizeof w)) { *c = save; break; } int m =...
- `cmq_matches` (function) `src/css_mq.c:460` `int cmq_matches(const char *s, size_t len, const cmq_env *env)`
- `has_word` (function) `src/css_mq.c:481` `static int has_word(const char *t, const char *w)` -- while (i < len && !(s[i] == ',' && d == 0)) { if (s[i] == '(') ++d; else if (s[i] == ')') --d; ++i; } if...
- `cmq_container_surely` (function) `src/css_mq.c:537` `int cmq_container_surely(const char *s, size_t len, int max_width)`
- `cmq_name_hash` (function) `src/css_mq.c:549` `unsigned cmq_name_hash(const char *s, size_t n)`
- `cmq_container_holds` (function) `src/css_mq.c:556` `int cmq_container_holds(const char *s, size_t len, const cmq_container *scope, int max_width)`
- `container_type_kw` (function) `src/css_mq.c:580` `static int container_type_kw(const char *s, size_t n, int *type)`
- `container_names` (function) `src/css_mq.c:596` `static int container_names(const char *s, size_t n, unsigned names[CMQ_CONTAINER_NAMES])`
- `cmq_container_decl` (function) `src/css_mq.c:618` `int cmq_container_decl(const char *prop, const char *val, int *type,
                       unsig...`

## src/css_nest.c
Depends on: `include/css_nest.h`
- `put` (function) `src/css_nest.c:21` `static int put(cn_out *o, const char *s, size_t n)` -- Appends s[0,n).
- `puts_` (function) `src/css_nest.c:39` `static int puts_(cn_out *o, const char *s)`
- `rewind_to` (function) `src/css_nest.c:42` `static void rewind_to(cn_out *o, size_t mark)` -- char *nb = (char *)realloc(o->b, nc); if (nb == NULL) { o->oom = 1; return -1; } o->b = nb; o->cap = nc; }...
- `is_ws` (function) `src/css_nest.c:47` `static int is_ws(char c)`
- `skip_quoted` (function) `src/css_nest.c:50` `static size_t skip_quoted(const char *s, size_t i, size_t n)` -- return 0; } static int puts_(cn_out *o, const char *s) { return put(o, s, strlen(s)); } /* Drops everything written...
- `block_end` (function) `src/css_nest.c:62` `static size_t block_end(const char *s, size_t i, size_t n)` -- /* Index just past the string or escape starting at i (s[i] is a quote or a backslash). static size_t...
- `escaped_at` (function) `src/css_nest.c:76` `static int escaped_at(const char *s, size_t a, size_t i)` -- static size_t block_end(const char *s, size_t i, size_t n) { int d = 1; while (i < n) { char c = s[i]; if (c > '\\'...
- `next_item` (function) `src/css_nest.c:110` `static int next_item(const char *s, size_t i, size_t n, cn_item *it)`
- `at_name` (function) `src/css_nest.c:148` `static void at_name(const char *s, size_t a, size_t b, char *nm, size_t cap)` -- it->next = (it->close < n) ? it->close + 1 : n; return 1; } else if (c == '}') break;   /* the enclosing block's...
- `at_is_group` (function) `src/css_nest.c:160` `static int at_is_group(const char *nm)` -- /* Lower-case at-rule name after '@' at s[a], into nm (truncated). static void at_name(const char *s, size_t a...
- `sels_free` (function) `src/css_nest.c:175` `static void sels_free(cn_sels *l)`
- `split_list` (function) `src/css_nest.c:182` `static int split_list(const char *s, size_t a, size_t b, size_t *sa, size_t *sb, int max)` -- Splits s[a,b) at top-level commas into trimmed spans.
- `dup_span` (function) `src/css_nest.c:206` `static char *dup_span(const char *s, size_t n)`
- `resolve_one` (function) `src/css_nest.c:217` `static char *resolve_one(const char *p, const char *c, size_t cn)` -- The child selector c[0,cn) resolved against parent p: every '&' outside a string * replaced by p, or `p c` when...
- `resolve_list` (function) `src/css_nest.c:254` `static int resolve_list(const char *s, size_t a, size_t b, const cn_sels *parents,
              ...` -- The selector list s[a,b) resolved against parents (NULL = top level) into out. * 0, or -1 when the cross product...
- `put_sels` (function) `src/css_nest.c:278` `static int put_sels(cn_out *o, const cn_sels *l)`
- `flatten_style` (function) `src/css_nest.c:292` `static void flatten_style(cn_out *o, const char *s, size_t a, size_t b, const cn_sels *sels,
    ...` -- A style rule's body [a,b) under the resolved selectors `sels`: its own declarations * as one rule, then each nested...
- `flatten_top` (function) `src/css_nest.c:340` `static void flatten_top(cn_out *o, const char *s, size_t a, size_t b, int depth)` -- if (put(o, s + x, y - x) != 0 || put(o, "{", 1) != 0) { rewind_to(o, m2); break; } flatten_style(o, s, it.open + 1...
- `put` (function) `src/css_nest.c:358` `put(o, s + it.open + 1, e - (it.open + 1)) != 0 || put(o, "}", 1) != 0)`
- `cn_flatten` (function) `src/css_nest.c:378` `cn_status cn_flatten(const char *css, size_t len, char **out, size_t *out_len)`
- `cn_has_nesting` (function) `src/css_nest.c:422` `int cn_has_nesting(const char *css, size_t len)`

## src/css_number.c
Depends on: `src/css_internal.h`
- `blanks` (function) `src/css_number.c:17` `static void blanks(cnum *c)`
- `arguments` (function) `src/css_number.c:20` `static int arguments(cnum *c, double *v, int cap, int *n)` -- #include "css_internal.h" #include <math.h> #define CNUM_DEPTH_MAX 16          /* nested parentheses and functions...
- `value` (function) `src/css_number.c:34` `static int value(cnum *c, double *out)` -- static int arguments(cnum *c, double *v, int cap, int *n) { n = 0; for (;;) { if (*n == cap || !sum(c, &v[*n]))...
- `product` (function) `src/css_number.c:62` `static int product(cnum *c, double *out)`
- `sum` (function) `src/css_number.c:75` `static int sum(cnum *c, double *out)`
- `css_fold_numbers` (function) `src/css_number.c:91` `int css_fold_numbers(const char *val, char *out, size_t cap)`

## src/css_rebase.c
Depends on: `src/css_internal.h`
- `css_media_height` (function) `src/css_rebase.c:30` `int css_media_height(const css_media *m)`
- `css_sheet_viewport_h` (function) `src/css_rebase.c:34` `double css_sheet_viewport_h(const css_sheet *sheet)`
- `rem_ident_ch` (function) `src/css_rebase.c:41` `static int rem_ident_ch(char c)` -- True for a character that continues a CSS identifier, so a `rem` glued to one is * part of a name and not a unit.
- `rem_num_starts_after` (function) `src/css_rebase.c:49` `static int rem_num_starts_after(char prev)` -- True when a number may START at a character preceded by prev -- i.e. prev cannot be part of a longer name or number.
- `rem_emit_px` (function) `src/css_rebase.c:59` `static int rem_emit_px(char *out, size_t cap, size_t *o, double px)` -- Appends the px equivalent of num rem.
- `len_unit_px` (function) `src/css_rebase.c:81` `static double len_unit_px(const char *u, size_t len, const len_rebase_ctx *c)` -- px per unit for a unit identifier u[0,len) under c, or 0 when c leaves it alone.
- `len_rebase` (function) `src/css_rebase.c:113` `char *len_rebase(const char *s, size_t n, const len_rebase_ctx *c, size_t *outlen)` -- width family) in s[0,n) into `<number x scale>px`.
- `rem_rebase` (function) `src/css_rebase.c:185` `static char *rem_rebase(const char *s, size_t n, double rem_px, size_t *outlen)`
- `sheet_index` (function) `src/css_rebase.c:193` `static void sheet_index(css_sheet *sh)` -- Rewinds a sheet to empty while keeping every allocation, so the text can be * re-parsed in place.
- `sheet_rewind` (function) `src/css_rebase.c:198` `static void sheet_rewind(css_sheet *sh)`
- `sheet_root_font_px` (function) `src/css_rebase.c:239` `static double sheet_root_font_px(const css_sheet *sh, const css_media *m)` -- The root element's font-size in px, as the cascade resolves it (16px when the sheet leaves the root alone).
- `strip_comments` (function) `src/css_rebase.c:245` `char *strip_comments(const char *text, size_t len, size_t *outlen)`
- `var` (function) `src/css_rebase.c:255` `* collected and forty var() declarations -- font sizes, widths, radii, the
     * whole theme -- ...`
- `css_parse` (function) `src/css_rebase.c:286` `css_status css_parse(const char *text, size_t len, css_sheet **out)`
- `css_parse_media` (function) `src/css_rebase.c:290` `css_status css_parse_media(const char *text, size_t len, const css_media *media,
                ...`
- `css_parse_scoped` (function) `src/css_rebase.c:295` `css_status css_parse_scoped(const char *text, size_t len, const css_media *media,
               ...`
- `css_parse_logged` (function) `src/css_rebase.c:300` `css_status css_parse_logged(const char *text, size_t len, const css_media *media,
               ...`
- `css_free` (function) `src/css_rebase.c:407` `void css_free(css_sheet *s)`
- `content_attr_of` (function) `src/css_rebase.c:433` `static const char *content_attr_of(const css_element *el, const char *name)` -- Looks up an attribute value on the element being styled (names are stored * lowercased by css_chain; the query is...
- `inherit_bit` (function) `src/css_rebase.c:443` `static unsigned inherit_bit(int slot)` -- Looks up an attribute value on the element being styled (names are stored * lowercased by css_chain; the query is...
- `css_inherit_from` (function) `src/css_rebase.c:469` `void css_inherit_from(css_style *st, const css_style *parent)`
- `INH_LEN` (function) `src/css_rebase.c:482` `INH_LEN(CSS_INH_WIDTH, width, CSS_PCT_WIDTH)
    INH_LEN(CSS_INH_HEIGHT, height, CSS_PCT_HEIGHT)
...`
- `apply_decl` (function) `src/css_rebase.c:509` `void apply_decl(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,
                     ...`
- `page_view` (function) `src/css_rebase.c:516` `* the generated text reaches page_view (which materialises it as a synthetic * run);`
- `css_ua_heading_em` (function) `src/css_rebase.c:1047` `double css_ua_heading_em(int level)`
- `css_computed_font_size_for_tag` (function) `src/css_rebase.c:1052` `double css_computed_font_size_for_tag(const css_style *o, double inherited_px, const char *tag)`
- `computed_font_size` (function) `src/css_rebase.c:1060` `double computed_font_size(const css_style *o, const css_element *el)`

## src/css_select.c
Depends on: `include/css_select.h`
- `csel_hex_val` (function) `src/css_select.c:23` `int csel_hex_val(char c)` -- CSS Syntax 4.3.7 escape consumption (moved from css.c; shared by quoted content values and selector identifiers).
- `csel_emit_utf8` (function) `src/css_select.c:30` `size_t csel_emit_utf8(unsigned int cp, char *out)`
- `csel_unescape` (function) `src/css_select.c:52` `void csel_unescape(char *dst, size_t cap, const char *src, size_t n)`
- `csel_escape_len` (function) `src/css_select.c:91` `size_t csel_escape_len(const char *s, size_t i, size_t b)`
- `csel_decl_end` (function) `src/css_select.c:104` `size_t csel_decl_end(const char *s, size_t i, size_t b, int stop_brace)`
- `ident_hash` (function) `src/css_select.c:121` `static unsigned long long ident_hash(const char *s, size_t n)` -- 64-bit FNV-1a of the whole identifier: what makes a folded long name exact up to * a hash collision -- and a...
- `csel_ident_fold` (function) `src/css_select.c:127` `void csel_ident_fold(const char *src, size_t len, char *dst)`
- `csel_ident_eq` (function) `src/css_select.c:142` `int csel_ident_eq(const char *stored, const char *tok, size_t tlen)`
- `csel_read_ident` (function) `src/css_select.c:150` `int csel_read_ident(const char *s, size_t *ip, size_t b, char *dst, int lower)`
- `parse_attr_sel` (function) `src/css_select.c:184` `static int parse_attr_sel(const char *s, size_t *ip, size_t b, css_attr_match *am)` -- Parses one attribute selector starting at s[*ip] == '[' (within s[.,b)) into *am.
- `parse_nth_arg` (function) `src/css_select.c:241` `static int parse_nth_arg(const char *s, size_t a, size_t b, int *A, int *B)` -- Parses the An+B argument of the nth-child family, s[a,b) (surrounding space trimmed here).
- `take_sub_arg` (function) `src/css_select.c:294` `static int take_sub_arg(const char *s, size_t a, size_t b, css_sel *sel, int strict, int rel);`
- `parse_pseudo` (function) `src/css_select.c:329` `static int parse_pseudo(const char *s, size_t *ip, size_t b, css_pseudo_match *pm,
              ...`
- `between` (function) `src/css_select.c:415` `* between ( and ) is split on commas (not inside [] or ());`
- `simple_pseudo_kind` (function) `src/css_select.c:481` `static int simple_pseudo_kind(const char *nm)` -- The PSEUDO_* kind of an argument-less pseudo-class usable inside a * sub-selector, or -1.
- `csel_sub_class` (function) `src/css_select.c:504` `int csel_sub_class(const css_sub_sel *sub, int k, char *out)` -- Parses one SIMPLE sub-selector span s[a,b) for :not()/:is()/:where(): only tag name, .class, #id, or [attr] (no...
- `sub_add_class` (function) `src/css_select.c:515` `static int sub_add_class(css_sub_sel *sub, const char *name)` -- tag name, .class, #id, or [attr] (no pseudo-classes, no combinators).
- `parse_sub_compound` (function) `src/css_select.c:524` `static int parse_sub_compound(const char *s, size_t a, size_t b, css_sub_sel *sub, sub_fn *fn)`
- `take_nested_list` (function) `src/css_select.c:592` `static int take_nested_list(const char *s, const sub_fn *fn, css_sel *sel)` -- Reads the argument list of the functional pseudo-class of slot fn->slot into the free slots. * Returns 0 when the...
- `last_arg_compound` (function) `src/css_select.c:619` `static size_t last_arg_compound(const char *s, size_t a, size_t b, int *comb, size_t *left_end)` -- The start of the LAST compound of s[a,b) (trimmed). *comb is the combinator on its left and * *left_end where what...
- `strict` (function) `src/css_select.c:648` `* Returns 0 only when strict (the :not() list) and the argument is unreadable or
 * the storage i...`
- `parse_compound` (function) `src/css_select.c:692` `static int parse_compound(const char *s, size_t a, size_t b, css_compound *cp,
                  ...` -- Parses one COMPOUND selector span s[a,b) (no combinators, no surrounding space) into *cp. sel holds the sub-selector...
- `selector` (function) `src/css_select.c:734` `* the whole selector (fail closed). A chain deeper than CSS_MAX_COMPOUNDS is
 * dropped. Whitespa...`
- `attr_bits` (function) `src/css_select.c:755` `static unsigned long long attr_bits(const char *name)` -- char folded[CSS_TOK_MAX]; if (len >= CSS_TOK_MAX) {            /* the same fold csel_ident_eq applies to long names...
- `csel_element_feature_bits` (function) `src/css_select.c:763` `unsigned long long csel_element_feature_bits(const css_element *e)`
- `csel_element_attr_bits` (function) `src/css_select.c:774` `unsigned long long csel_element_attr_bits(const css_element *e)`
- `sub_req` (function) `src/css_select.c:782` `static csel_req sub_req(const css_sub_sel *u)` -- for (size_t i = 0; i < e->nclasses; ++i) if (e->classes[i] != NULL && e->classes[i][0] != '\0') b |=...
- `compound_req` (function) `src/css_select.c:798` `static csel_req compound_req(const css_sel *sel, const css_compound *c)` -- What a compound requires of whatever element it is tested against: its tag, id, classes and attribute names; :root...
- `sub_slot_spec` (function) `src/css_select.c:844` `static int sub_slot_spec(const css_sub_sel *u)`
- `nested_spec` (function) `src/css_select.c:850` `static int nested_spec(const css_sel *sel, const css_sub_sel *u)` -- sel->attr_req = r.attr; } else if (above) { sel->anc_req |= r.feat; } above = above && (sel->comb[j] ==...
- `csel_parse_core` (function) `src/css_select.c:861` `static int csel_parse_core(const char *s, size_t a, size_t b, css_sel *sel)`
- `seven` (function) `src/css_select.c:867` `* pay for the other seven (a css_sel is ~12.8 KiB). */ memset(sel, 0, offsetof(css_sel, parts));`
- `csel_compact_size` (function) `src/css_select.c:953` `size_t csel_compact_size(int nparts)`
- `csel_compact_dup` (function) `src/css_select.c:959` `css_sel *csel_compact_dup(const css_sel *sel)`
- `csel_parse` (function) `src/css_select.c:968` `int csel_parse(const char *s, size_t a, size_t b, css_sel *sel)`
- `el_attr_value` (function) `src/css_select.c:977` `static const char *el_attr_value(const css_element *el, const char *name)` -- The value of element attribute `name` (case-insensitive name), or NULL if absent. * A present attribute with no...
- `ends_with` (function) `src/css_select.c:987` `static int ends_with(const char *v, const char *suf, int ci)` -- The value of element attribute `name` (case-insensitive name), or NULL if absent. * A present attribute with no...
- `has_word` (function) `src/css_select.c:995` `static int has_word(const char *v, const char *w, int ci)` -- True if `v` is a whitespace-separated list containing the word `w` (non-empty), * case-folded when ci (the `~=`...
- `attr_matches` (function) `src/css_select.c:1010` `static int attr_matches(const css_attr_match *am, const css_element *el)` -- size_t wl = strlen(w); if (wl == 0) return 0; const char *p = v; while (*p != '\0') { while (*p == ' ' || *p == '\t'...
- `csel_attr_value_ok` (function) `src/css_select.c:1014` `int csel_attr_value_ok(const css_attr_match *am, const char *v)`
- `nth_matches` (function) `src/css_select.c:1033` `static int nth_matches(int A, int B, int idx)` -- True if the 1-based index idx satisfies idx = A*m + B for some integer m >= 0. * idx <= 0 means "unknown sibling...
- `is_form_control` (function) `src/css_select.c:1042` `static int is_form_control(const char *tag)` -- True if the 1-based index idx satisfies idx = A*m + B for some integer m >= 0. * idx <= 0 means "unknown sibling...
- `pseudo_matches` (function) `src/css_select.c:1051` `static int pseudo_matches(const css_pseudo_match *pm, const css_element *el, const css_sel *sel, const char...` -- if (A > 0) return d >= 0 && d % A == 0; return d <= 0 && (-d) % (long)(-A) == 0; } /* Form controls for :enabled...
- `sub_sel_matches` (function) `src/css_select.c:1055` `static int sub_sel_matches(const css_sub_sel *sub, const css_element *el)`
- `sub_arg_matches` (function) `src/css_select.c:1081` `static int sub_arg_matches(const css_sel *sel, int idx, const css_element *el)` -- True if the argument whose subject is sel->subs[idx] matches el, its left compounds against * the ancestors.
- `compound_matches` (function) `src/css_select.c:1202` `static int compound_matches(const css_compound *c, const css_element *el,
                       ...` -- True if one compound matches one element (no ancestor context).
- `built` (function) `src/css_select.c:1237` `* chains the caller built (an element without parent/prev links never matches
 * through that com...`
- `pseudo_is_local` (function) `src/css_select.c:1283` `static int pseudo_is_local(int kind)` -- el = css_prev_element(el); return el != NULL && complex_matches(sel, k - 1, el, target_id, allow_pseudo_el, pk)...
- `csel_needs_structure` (function) `src/css_select.c:1296` `int csel_needs_structure(const css_sel *sel)`
- `csel_is_shadow_scoped` (function) `src/css_select.c:1319` `int csel_is_shadow_scoped(const css_sel *sel)`
- `csel_in_shadow` (function) `src/css_select.c:1327` `int csel_in_shadow(const css_element *el)`
- `pseudo_state` (function) `src/css_select.c:1333` `static unsigned pseudo_state(int kind)`
- `csel_state_hit` (function) `src/css_select.c:1357` `int csel_state_hit(const css_sel *sel, unsigned bits, const css_element *el)`
- `csel_matches` (function) `src/css_select.c:1377` `int csel_matches(const css_sel *sel, const css_element *el, const char *target_id,
              ...`
- `is_sel_ws` (function) `src/css_select.c:1387` `static int is_sel_ws(char c)`
- `compound_end` (function) `src/css_select.c:1391` `static size_t compound_end(const char *s, size_t i, size_t b)` -- End of the compound starting at i: the first whitespace or combinator at bracket and paren * depth 0, or b.
- `close_paren` (function) `src/css_select.c:1408` `static size_t close_paren(const char *s, size_t i, size_t b)` -- size_t esc = csel_escape_len(s, i, b); if (esc > 0) { i += esc; continue; } char c = s[i]; if (c == '[') ++br; else...
- `trim_span` (function) `src/css_select.c:1438` `static void trim_span(const char *s, size_t *x, size_t *y)`
- `type_len` (function) `src/css_select.c:1444` `static size_t type_len(const char *t, size_t n)` -- if (e >= y) break; i = e; while (i < y && (is_sel_ws(s[i]) || s[i] == '>' || s[i] == '+' || s[i] == '~')) ++i; q =...
- `sb_put` (function) `src/css_select.c:1462` `static void sb_put(sel_buf *w, const char *t, size_t n)`
- `arg_is_complex` (function) `src/css_select.c:1478` `static int arg_is_complex(const char *s, size_t x, size_t y)`
- `find_is_site` (function) `src/css_select.c:1487` `static int find_is_site(const char *s, size_t a, size_t b, is_site *st)` -- Finds, in the first compound of the trimmed s[a,b), an :is()/:where() with at least one * complex argument.
- `site_spec` (function) `src/css_select.c:1551` `static int site_spec(const char *s, size_t b, const is_site *st, int depth)` -- The specificity of the original selector: everything but the pseudo, plus (for :is) its * most specific argument.
- `text_spec` (function) `src/css_select.c:1592` `static int text_spec(const char *t, size_t n, int depth)` -- Specificity of a selector text as csel_parse sees it, or through its own :is() rewrite; * -1 when it is not a...
- `complex_alt` (function) `src/css_select.c:1612` `static int complex_alt(const char *s, size_t b, const is_site *st, size_t x, size_t y,
          ...` -- } else if (depth < 3) { csel_is_alt *alts = (csel_is_alt *)malloc(CSEL_IS_MAX_ALT * sizeof *alts); if (alts != NULL)...
- `push_alt` (function) `src/css_select.c:1638` `static size_t push_alt(const char *t, size_t n, int spec, csel_is_alt *out, size_t cap,
         ...`
- `expand_is_depth` (function) `src/css_select.c:1663` `static int expand_is_depth(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap,
     ...`
- `csel_expand_is` (function) `src/css_select.c:1743` `int csel_expand_is(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap,
             ...`

## src/css_text.c
Depends on: `include/css.h`, `include/css_box.h`, `include/css_color.h`, `include/css_decl.h`, `include/css_length.h`, `include/css_select.h`, `include/css_text.h`, `include/css_values.h`
- `ct_family_of` (function) `src/css_text.c:18` `static int ct_family_of(const char *name)` -- Maps one font-family name (a generic keyword or a common family) to a generic css_font_family bucket; -1 if...
- `ct_interp_fontfamily` (function) `src/css_text.c:47` `int ct_interp_fontfamily(const char *v)` -- font-family: the first recognised name in the comma-separated stack wins (its * generic bucket).
- `ct_interp_texttransform` (function) `src/css_text.c:69` `int ct_interp_texttransform(const char *v)`
- `ct_interp_valign` (function) `src/css_text.c:91` `int ct_interp_valign(const char *v)`
- `ct_expand_valign` (function) `src/css_text.c:122` `int ct_expand_valign(const char *val, css_decl *dst, int cap)` -- vertical-align (CSS 2.1 section 10.8.1) has two productions: a keyword, and a <length-percentage> baseline SHIFT...
- `ct_interp_whitespace` (function) `src/css_text.c:137` `int ct_interp_whitespace(const char *v)`
- `ct_interp_tabsize` (function) `src/css_text.c:150` `int ct_interp_tabsize(const char *v)` -- break-spaces preserves whitespace and wraps; this engine only models the * wrap/keep distinction, so it collapses to...
- `ct_interp_textdeco_style` (function) `src/css_text.c:161` `int ct_interp_textdeco_style(const char *v)` -- } /* tab-size: a non-negative integer (number of spaces). -1 if unsupported. int ct_interp_tabsize(const char *v) {...
- `ct_interp_textdeco_thickness` (function) `src/css_text.c:172` `int ct_interp_textdeco_thickness(const char *v)` -- text-decoration-thickness: `from-font` (keyword -> 0), or a non-negative length * (px -> px, em/rem x16). -1 if...
- `ct_interp_aspect_ratio` (function) `src/css_text.c:184` `int ct_interp_aspect_ratio(const char *v, int *num, int *den)` -- aspect-ratio: `auto`, a `<ratio>` such as `16/9` or `1.5`, or `auto <ratio>` (auto fallback).
- `ct_interp_direction` (function) `src/css_text.c:226` `int ct_interp_direction(const char *v)` -- Both halves share ONE scale, so the ratio keeps its shape: clamping each half to * CSS_LEN_MAX on its own turned...
- `ct_liststyle_kw` (function) `src/css_text.c:232` `static int ct_liststyle_kw(const char *t)`
- `ct_liststyle_unknown_name` (function) `src/css_text.c:253` `static int ct_liststyle_unknown_name(const char *t)` -- A <counter-style> name this engine has no glyph set for.
- `ct_interp_liststyle` (function) `src/css_text.c:264` `int ct_interp_liststyle(const char *v)` -- list-style-type, or the type token of the list-style shorthand: the first * recognised keyword wins. url() (a...
- `ct_emit_spacing` (function) `src/css_text.c:298` `int ct_emit_spacing(css_decl *dst, int cap, int slot, const char *val)`
- `ct_expand_shadow` (function) `src/css_text.c:314` `int ct_expand_shadow(const char *val, css_decl *dst, int cap)` -- text-shadow (single layer): collects up to three lengths (dx, dy, blur — blur is ignored) and an optional color, in...

## src/css_transform.c
Depends on: `src/css_internal.h`
- `individual_slot` (function) `src/css_transform.c:13` `static int individual_slot(int slot)` -- css_transform -- `transform` as ONE property, and the individual `translate`, `rotate` and `scale` (CSS Transforms 1...
- `expand_transform` (function) `src/css_transform.c:29` `int expand_transform(const char *val, css_decl *dst, int cap)` -- `transform` replaces the whole transform of a weaker rule: every slot is claimed, the ones the value does not name...
- `or_identity` (function) `src/css_transform.c:106` `static int or_identity(int v, int identity)`
- `other` (function) `src/css_transform.c:111` `* other (they measure different sides), so a turn that is not a half one keeps only its own share...`


Next: [API_p19.md](API_p19.md)
