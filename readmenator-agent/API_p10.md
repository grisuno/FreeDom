# API (page 10 of 20)
Previous: [API_p9.md](API_p9.md)

## src/css.c
Depends on: `src/css_internal.h`
- `parse_num` (function) `src/css.c:18` `int parse_num(const char *s, double *out, const char **endp)` -- Parses a leading non-negative number (digits + optional fraction).
- `parse_color` (function) `src/css.c:29` `static int parse_color(const char *v)` -- Delegates to the canonical CSS <number> grammar so a number means the same thing here as in a length, a colour...
- `interp_color` (function) `src/css.c:33` `int interp_color(const char *v)`
- `css_wide_keyword` (function) `src/css.c:46` `int css_wide_keyword(const char *v)`
- `bg_alpha_of` (function) `src/css.c:58` `int bg_alpha_of(const char *v)` -- Alpha (4th) component of the first rgba()/hsla() call inside v, as a percent 0..100; CSS_LEN_UNSET when there is none.
- `interp_bg` (function) `src/css.c:62` `int interp_bg(const char *v)`
- `expand_bg_image` (function) `src/css.c:70` `int expand_bg_image(const char *val, css_decl *dst, int cap,
                           char (*ur...`
- `expand_background` (function) `src/css.c:75` `int expand_background(const char *val, css_decl *dst, int cap,
                             char ...`
- `emit_len` (function) `src/css.c:80` `int emit_len(css_decl *dst, int cap, int slot, const char *val,
                    int allow_aut...`
- `expand_box4` (function) `src/css.c:85` `int expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg,
                   ...`
- `expand_box2` (function) `src/css.c:90` `int expand_box2(const char *val, int slot_start, int slot_end,
                       int allow_a...`
- `interp_len` (function) `src/css.c:95` `int interp_len(const char *v, int allow_auto, int *out)`
- `interp_lp` (function) `src/css.c:99` `int interp_lp(const char *v, int allow_auto, int allow_pct,
                     int *out_px, int...`
- `lp_can_be_nonneg` (function) `src/css.c:104` `int lp_can_be_nonneg(int px_val, int pct_pm)`
- `next_ws_token` (function) `src/css.c:108` `int next_ws_token(const char **p, char *tok, size_t cap)`
- `interp_align` (function) `src/css.c:112` `int interp_align(const char *v)`
- `interp_fontsize_ex` (function) `src/css.c:116` `int interp_fontsize_ex(const char *v, int *abs_out)`
- `anim_iters` (function) `src/css.c:119` `int anim_iters(double d)`
- `interp_lineheight` (function) `src/css.c:125` `int interp_lineheight(const char *v)`
- `interp_weight` (function) `src/css.c:129` `int interp_weight(const char *v)`
- `interp_style` (function) `src/css.c:133` `int interp_style(const char *v)`
- `interp_textdeco` (function) `src/css.c:137` `int interp_textdeco(const char *v)`
- `interp_display` (function) `src/css.c:141` `int interp_display(const char *v)`
- `interp_gap` (function) `src/css.c:145` `int interp_gap(const char *v)`
- `interp_justify` (function) `src/css.c:149` `int interp_justify(const char *v)`
- `expand_grid_template_cols` (function) `src/css.c:153` `int expand_grid_template_cols(const char *val, css_decl *dst, int cap)`
- `interp_fontfamily` (function) `src/css.c:159` `int interp_fontfamily(const char *v)` -- Text-presentation family lives in css_text.c (single owner).
- `interp_texttransform` (function) `src/css.c:160` `int interp_texttransform(const char *v)`
- `interp_opacity` (function) `src/css.c:161` `int interp_opacity(const char *v)`
- `expand_valign` (function) `src/css.c:162` `int expand_valign(const char *val, css_decl *dst, int cap)`
- `interp_transition_property` (function) `src/css.c:163` `int interp_transition_property(const char *v)`
- `interp_whitespace` (function) `src/css.c:164` `int interp_whitespace(const char *v)`
- `interp_tabsize` (function) `src/css.c:165` `int interp_tabsize(const char *v)`
- `interp_textdeco_style` (function) `src/css.c:166` `int interp_textdeco_style(const char *v)`
- `interp_textdeco_thickness` (function) `src/css.c:167` `int interp_textdeco_thickness(const char *v)`
- `interp_aspect_ratio` (function) `src/css.c:168` `int interp_aspect_ratio(const char *v, int *num, int *den)`
- `interp_direction` (function) `src/css.c:169` `int interp_direction(const char *v)`
- `interp_liststyle` (function) `src/css.c:170` `int interp_liststyle(const char *v)`
- `emit_spacing` (function) `src/css.c:171` `int emit_spacing(css_decl *dst, int cap, int slot, const char *val)`
- `expand_shadow` (function) `src/css.c:172` `int expand_shadow(const char *val, css_decl *dst, int cap)`
- `interp_position` (function) `src/css.c:176` `int interp_position(const char *v)`
- `interp_boxsizing` (function) `src/css.c:185` `int interp_boxsizing(const char *v)`
- `interp_float` (function) `src/css.c:191` `int interp_float(const char *v)`
- `interp_clear` (function) `src/css.c:198` `int interp_clear(const char *v)`
- `interp_visibility` (function) `src/css.c:208` `int interp_visibility(const char *v)`
- `interp_overflow` (function) `src/css.c:215` `int interp_overflow(const char *v)`
- `interp_cursor` (function) `src/css.c:247` `int interp_cursor(const char *v)`
- `interp_text_overflow` (function) `src/css.c:279` `int interp_text_overflow(const char *v)`
- `interp_word_break` (function) `src/css.c:285` `int interp_word_break(const char *v)`
- `interp_overflow_wrap` (function) `src/css.c:293` `int interp_overflow_wrap(const char *v)`
- `interp_border_collapse` (function) `src/css.c:301` `int interp_border_collapse(const char *v)` -- if (csel_ci_eq(v, "break-all"))  return CSS_WB_BREAK;       /* greedy mid-line break if (csel_ci_eq(v...
- `number` (function) `src/css.c:310` `* number (no unit) as px (common in shorthand context like "10 5"). */
int interp_border_spacing(...`
- `interp_empty_cells` (function) `src/css.c:335` `int interp_empty_cells(const char *v)` -- if (interp_len(tok, 0, &px) && px >= 0) { if (px > CSS_BORDER_SPACING_MAX) px = CSS_BORDER_SPACING_MAX; return px; }...
- `interp_caption_side` (function) `src/css.c:342` `int interp_caption_side(const char *v)` -- px = css_round_clamp(num, 0, CSS_BORDER_SPACING_MAX); return px; } return -1; } /* empty-cells: show/hide. -1...
- `interp_table_layout` (function) `src/css.c:349` `int interp_table_layout(const char *v)` -- int interp_empty_cells(const char *v) { if (csel_ci_eq(v, "show")) return CSS_EC_SHOW; if (csel_ci_eq(v, "hide"))...
- `interp_font_variant` (function) `src/css.c:356` `int interp_font_variant(const char *v)` -- int interp_caption_side(const char *v) { if (csel_ci_eq(v, "top"))    return CSS_CS_TOP; if (csel_ci_eq(v...
- `interp_hyphens` (function) `src/css.c:364` `int interp_hyphens(const char *v)` -- if (csel_ci_eq(v, "auto"))  return CSS_TL_AUTO; if (csel_ci_eq(v, "fixed")) return CSS_TL_FIXED; return -1; } /*...
- `interp_user_select` (function) `src/css.c:372` `int interp_user_select(const char *v)` -- if (csel_ci_eq(v, "small-caps")) return CSS_FV_SMALL_CAPS; /* all-small-caps, petite-caps, etc: out of scope, fail...
- `interp_caret_color` (function) `src/css.c:381` `int interp_caret_color(const char *v)` -- if (csel_ci_eq(v, "auto"))   return CSS_HY_AUTO; return -1; } /* user-select: none/text/all/auto. -1 unknown. int...
- `interp_appearance` (function) `src/css.c:393` `int interp_appearance(const char *v)` -- appearance (CSS Basic UI 4 section 6.1).
- `interp_pointer_events` (function) `src/css.c:411` `int interp_pointer_events(const char *v)` -- pointer-events.
- `interp_bg_repeat` (function) `src/css.c:423` `static int interp_bg_repeat(const char *v)` -- of them means "this element is a target" -- the same answer as `auto`.
- `interp_bg_repeat2` (function) `src/css.c:434` `int interp_bg_repeat2(const char *v)` -- Two-value background-repeat (CSS Backgrounds 3 3.4): `repeat no-repeat` is * repeat-x, `no-repeat repeat` is...
- `layer` (function) `src/css.c:455` `* first layer (the one painted) -- so `background: url(x) no-repeat` stops tiling
 * and a later ...`
- `expand_background_layer` (function) `src/css.c:464` `int expand_background_layer(const char *val, css_decl *dst, int cap)`
- `bg_to_mask_slot` (function) `src/css.c:534` `static int bg_to_mask_slot(int prop)`
- `remap_to_mask` (function) `src/css.c:548` `static int remap_to_mask(css_decl *dst, int n)`
- `expand_mask_geometry` (function) `src/css.c:557` `int expand_mask_geometry(const char *prop, const char *val, css_decl *dst, int cap)`
- `emit_mask_image` (function) `src/css.c:576` `int emit_mask_image(const char *prop, const char *val, css_decl *dst, int cap,
                  ...` -- mask / mask-image with a url(): the URL into the image pool (gated downstream like a background-image; a data: SVG...
- `interp_bg_size` (function) `src/css.c:595` `int interp_bg_size(const char *v)` -- dst[n].prop = P_MASK_URL; dst[n].ival = -1; if (has && urltab != NULL && *nurl < urlcap) { memcpy(urltab[*nurl], u...
- `interp_bg_clip` (function) `src/css.c:602` `int interp_bg_clip(const char *v)` -- +n; if (strcmp(prop, "mask") == 0 && !css_wide_keyword(val)) n += remap_to_mask(dst + n...
- `interp_bg_origin` (function) `src/css.c:610` `int interp_bg_origin(const char *v)` -- if (csel_ci_eq(v, "auto"))    return CSS_BGS_AUTO; if (csel_ci_eq(v, "cover"))   return CSS_BGS_COVER; if...
- `interp_bg_attachment` (function) `src/css.c:617` `int interp_bg_attachment(const char *v)` -- if (csel_ci_eq(v, "border-box"))   return CSS_BGC_BORDER_BOX; if (csel_ci_eq(v, "padding-box"))  return...
- `interp_isolation` (function) `src/css.c:624` `int interp_isolation(const char *v)` -- int interp_bg_origin(const char *v) { if (csel_ci_eq(v, "padding-box"))  return CSS_BGO_PADDING_BOX; if...
- `interp_contain` (function) `src/css.c:630` `int interp_contain(const char *v)` -- /* background-attachment: scroll/fixed/local. -1 unknown. int interp_bg_attachment(const char *v) { if...
- `interp_content_visibility` (function) `src/css.c:651` `int interp_content_visibility(const char *v)` -- while (*p == ' ' || *p == '\t') ++p; if (*p == '\0') break; char tok[CSS_TOK_MAX]; size_t k = 0; while (*p != '\0'...
- `interp_image_rendering` (function) `src/css.c:658` `int interp_image_rendering(const char *v)` -- else if (csel_ci_eq(tok, "layout")) mask |= CSS_CONTAIN_LAYOUT; else if (csel_ci_eq(tok, "style"))  mask |=...
- `interp_color_scheme` (function) `src/css.c:665` `int interp_color_scheme(const char *v)` -- int interp_content_visibility(const char *v) { if (csel_ci_eq(v, "visible")) return CSS_CV_VISIBLE; if...
- `interp_accent_color` (function) `src/css.c:683` `int interp_accent_color(const char *v)` -- const char *p = v; while (*p != '\0') { while (*p == ' ' || *p == '\t') ++p; if (*p == '\0') break; char...
- `interp_print_color_adjust` (function) `src/css.c:688` `int interp_print_color_adjust(const char *v)` -- size_t k = 0; while (*p != '\0' && *p != ' ' && *p != '\t' && k + 1 < sizeof tok) tok[k++] = *p++; tok[k] = '\0'; if...
- `interp_forced_color_adjust` (function) `src/css.c:694` `int interp_forced_color_adjust(const char *v)` -- return -1; } /* accent-color: auto -> CSS_LEN_AUTO; color -> 0xRRGGBB; -1 unknown. int interp_accent_color(const...
- `interp_mix_blend_mode` (function) `src/css.c:701` `int interp_mix_blend_mode(const char *v)` -- /* print-color-adjust: economy/exact. -1 unknown. int interp_print_color_adjust(const char *v) { if (csel_ci_eq(v...
- `interp_object_pos` (function) `src/css.c:724` `int interp_object_pos(const char *v)` -- object-position: <position> restricted to keywords and percentages (a length would need the free space at paint...
- `interp_object_fit` (function) `src/css.c:766` `int interp_object_fit(const char *v)`
- `interp_list_style_pos` (function) `src/css.c:775` `int interp_list_style_pos(const char *v)` -- y = swap ? pm[0] : pm[1]; } return CSS_OBJPOS_PACK(x, y); } int interp_object_fit(const char *v) { if (csel_ci_eq(v...
- `interp_font_kerning` (function) `src/css.c:781` `int interp_font_kerning(const char *v)` -- if (csel_ci_eq(v, "fill"))        return CSS_OFI_FILL; if (csel_ci_eq(v, "contain"))     return CSS_OFI_CONTAIN; if...
- `interp_text_rendering` (function) `src/css.c:788` `int interp_text_rendering(const char *v)` -- /* list-style-position: inside/outside. -1 unknown. int interp_list_style_pos(const char *v) { if (csel_ci_eq(v...
- `interp_font_stretch` (function) `src/css.c:796` `int interp_font_stretch(const char *v)` -- if (csel_ci_eq(v, "auto"))   return CSS_FK_AUTO; if (csel_ci_eq(v, "normal")) return CSS_FK_NORMAL; if...
- `interp_resize` (function) `src/css.c:809` `int interp_resize(const char *v)` -- /* font-stretch: normal/condensed/expanded/etc. -1 unknown. int interp_font_stretch(const char *v) { if...
- `interp_scroll_behavior` (function) `src/css.c:817` `int interp_scroll_behavior(const char *v)` -- if (csel_ci_eq(v, "semi-expanded"))      return CSS_FS_SEMI_EXPANDED; if (csel_ci_eq(v, "extra-expanded"))...
- `interp_overscroll_behavior` (function) `src/css.c:839` `int interp_overscroll_behavior(const char *v)` -- all, so every one of them behaves exactly like the default -- the same answer as `auto`.
- `interp_backface_visibility` (function) `src/css.c:846` `int interp_backface_visibility(const char *v)` -- if (csel_ci_eq(v, "pan-x") || csel_ci_eq(v, "pan-y") || csel_ci_eq(v, "pan-left") || csel_ci_eq(v, "pan-right") ||...
- `interp_border_style` (function) `src/css.c:869` `int interp_border_style(const char *v)`
- `interpret_decls` (function) `src/css.c:1010` `size_t interpret_decls(const char *s, size_t n, css_decl *dst, size_t cap,
                      ...` -- Splits a ';'-separated declaration block into dst (up to cap).
- `sheet_pools_reserve` (function) `src/css.c:1068` `static void sheet_pools_reserve(css_sheet *sh)`
- `add_rule` (function) `src/css.c:1074` `static void add_rule(css_sheet *sh, const char *s, size_t ss, size_t se,
                     siz...` -- while (nc - n < CSS_POOL_HEADROOM && nc < hard_cap) nc *= 2; if (nc > hard_cap) nc = hard_cap; char...
- `skip_at_rule` (function) `src/css.c:1200` `static size_t skip_at_rule(const char *s, size_t i, size_t n)` -- Skips an @-rule starting at s[i] ('@'): to the terminating ';' or past a * brace-balanced block.
- `block_end` (function) `src/css.c:1216` `static size_t block_end(const char *s, size_t open, size_t n)` -- Index just past the '}' that closes the block whose '{' is at s[open]. n if * unbalanced.
- `at_is_media` (function) `src/css.c:1238` `static int at_is_media(const char *s, size_t i, size_t n)` -- A media query list s[a,b), evaluated by the Media Queries 4 module against the render width (the only real datum...
- `at_keyword` (function) `src/css.c:1249` `static int at_keyword(const char *s, size_t i, size_t n, const char *kw)` -- True when s[i] ('@') begins the at-keyword kw (lowercase, without '@') followed * by a delimiter.
- `csel_substr` (function) `src/css.c:1271` `return known && csel_substr(val, "var(", 1);`
- `supports_selector_ok` (function) `src/css.c:1274` `static int supports_selector_ok(void *ctx, const char *sel)`
- `supports_matches` (function) `src/css.c:1283` `static int supports_matches(const char *s, size_t a, size_t b)`
- `cq_register` (function) `src/css.c:1336` `static int cq_register(css_sheet *sh, const char *text, size_t len, int max_w)` -- Records an @container prelude under the condition the parser is inside and returns * its 1-based id, or 0 when it...
- `cq_holds` (function) `src/css.c:1358` `int cq_holds(const css_sheet *sheet, int id, const cmq_container *scope)` -- Every @container condition from id outward holds for an element whose ancestor containers are `scope`.
- `layer_register` (function) `src/css.c:1372` `static int layer_register(css_sheet *sh, const char *s, size_t a, size_t b,
                     ...` -- Registers the layer name s[a,b) (trimmed; empty = anonymous) nested under the sheet's current layer, and returns its...
- `collect_custom_props_scoped` (function) `src/css.c:1411` `void collect_custom_props_scoped(const char *s, size_t start, size_t end,
                       ...` -- Structure-aware custom-property collection (see the block comment above cvr_collect_decls): walks s[start,end) with...
- `parse_block` (function) `src/css.c:1493` `void parse_block(css_sheet *sh, const char *s, size_t start, size_t end,
                        ...` -- Parses rules in s[start,end).
- `download` (function) `src/css.c:1683` `* the download (spec/webfont.md b3b). An empty src_url
                     * simply never resolv...`

## src/css_atrule.c
Depends on: `include/css.h`, `include/css_atrule.h`, `include/css_select.h`
- `skip_ws` (function) `src/css_atrule.c:18` `static size_t skip_ws(const char *s, size_t i, size_t b)`
- `keyword_at` (function) `src/css_atrule.c:24` `static int keyword_at(const char *s, size_t i, size_t b, const char *kw)` -- Scratch size for one declaration or selector handed to the caller.
- `close_paren` (function) `src/css_atrule.c:34` `static size_t close_paren(const char *s, size_t open, size_t b)` -- Index of the ')' matching the '(' at s[open], or b when unbalanced.
- `copy_trimmed` (function) `src/css_atrule.c:55` `static int copy_trimmed(const char *s, size_t a, size_t b, char *dst, size_t cap, int lower)` -- Copies s[a,b) trimmed into dst (cap bytes, NUL-terminated); 0 if it does not fit * or is empty. lower != 0...
- `eval_declaration` (function) `src/css_atrule.c:69` `static int eval_declaration(const char *s, size_t a, size_t b, const car_ops *ops, int *ok)` -- True when s[a,b) (inside a pair of parens) is a declaration `prop: value` * rather than a nested condition.
- `eval_in_parens` (function) `src/css_atrule.c:86` `static int eval_in_parens(const char *s, size_t *i, size_t b, const car_ops *ops,
               ...` -- while (i < b && (csel_ident_ch(s[i]) || s[i] == '-')) ++i; if (i == n0) { *ok = 0; return 0; } size_t n1 = i; i =...
- `eval_condition` (function) `src/css_atrule.c:115` `static int eval_condition(const char *s, size_t a, size_t b, const car_ops *ops,
                ...`
- `car_supports` (function) `src/css_atrule.c:142` `int car_supports(const char *s, size_t a, size_t b, const car_ops *ops)`
- `car_layer_rank` (function) `src/css_atrule.c:149` `int car_layer_rank(car_layers *L, const char *name, size_t len)`
- `css_defang_origin` (function) `src/css_atrule.c:172` `size_t css_defang_origin(char *s, size_t n)`
- `car_effective_spec` (function) `src/css_atrule.c:183` `int car_effective_spec(int spec, int layer, int important)`

## src/css_box.c
Depends on: `include/css.h`, `include/css_box.h`, `include/css_color.h`, `include/css_decl.h`, `include/css_length.h`, `include/css_select.h`, `include/css_values.h`
- `cb_parse_num` (function) `src/css_box.c:13` `static int cb_parse_num(const char *s, double *out, const char **endp)`
- `cb_wide_keyword` (function) `src/css_box.c:18` `static int cb_wide_keyword(const char *v)`
- `cb_copy_trim` (function) `src/css_box.c:25` `static size_t cb_copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)`
- `cb_length_px` (function) `src/css_box.c:49` `int cb_length_px(const char *v, double *px)` -- Resolves a NUL-terminated <length> token to px through the canonical resolver.
- `cb_interp_align` (function) `src/css_box.c:54` `int cb_interp_align(const char *v)`
- `RELATIVE` (function) `src/css_box.c:63` `* or RELATIVE (of the inherited size). Absolute: px/pt/rem/viewport units and the * absolute keywords. Relative: em...`
- `cb_interp_fontsize_ex` (function) `src/css_box.c:72` `int cb_interp_fontsize_ex(const char *v, int *abs_out)`
- `cb_interp_lineheight` (function) `src/css_box.c:145` `int cb_interp_lineheight(const char *v)` -- line-height as a percent of the natural line box.
- `cb_interp_weight` (function) `src/css_box.c:194` `int cb_interp_weight(const char *v)`
- `cb_interp_style` (function) `src/css_box.c:203` `int cb_interp_style(const char *v)`
- `cb_interp_textdeco` (function) `src/css_box.c:213` `int cb_interp_textdeco(const char *v)` -- text-decoration / text-decoration-line: OR of the line keywords underline / overline / line-through found in the...
- `cb_interp_display` (function) `src/css_box.c:233` `int cb_interp_display(const char *v)`
- `cb_interp_gap` (function) `src/css_box.c:315` `int cb_interp_gap(const char *v)` -- One gap length.
- `cb_interp_justify` (function) `src/css_box.c:322` `int cb_interp_justify(const char *v)`
- `repeat` (function) `src/css_box.c:343` `* repeat(<positive-integer>, <track-list>) into (count * tracks-in-pattern). * repeat(auto-fill|...) /...`
- `cb_starts_with_ci` (function) `src/css_box.c:354` `static int cb_starts_with_ci(const char *s, const char *pre)`
- `count_tracks` (function) `src/css_box.c:360` `static int count_tracks(const char *s, size_t n)`
- `track_size_of` (function) `src/css_box.c:394` `static int track_size_of(const char *tok)` -- Size of ONE track token: `<N>fr` -> -(N*100); a px/em/rem length -> px (> 0); minmax(a,b) -> the size of its max...
- `count_one_repeat` (function) `src/css_box.c:424` `static int count_one_repeat(const char *s, size_t tokstart, size_t toklen,
                      ...`
- `walk_tracks` (function) `src/css_box.c:471` `static int walk_tracks(const char *s, size_t n, int *sizes, int *mins, int szcap, int *pos)`
- `track_min_of` (function) `src/css_box.c:541` `static int track_min_of(const char *tok)` -- Minimum width of ONE track token for repeat(auto-fill): minmax(a,b) takes a's length; a plain track takes itself....
- `expand_auto_fill` (function) `src/css_box.c:579` `static int expand_auto_fill(const char *val, css_decl *dst, int cap)` -- repeat(auto-fill|auto-fit, <single-track pattern>) tried as a whole value: returns 1 and emits grid_cols = -min_px...
- `cb_expand_grid_template_cols` (function) `src/css_box.c:657` `int cb_expand_grid_template_cols(const char *val, css_decl *dst, int cap)` -- grid-template-columns: track count PLUS the first CSS_GRID_TRACKS_MAX track sizes, emitted in lock-step (P_GRIDCOLS...
- `cb_expand_grid_template_rows` (function) `src/css_box.c:683` `int cb_expand_grid_template_rows(const char *val, css_decl *dst, int cap)`
- `accepts` (function) `src/css_box.c:743` `* itself accepts (no %: this engine has no containing block to resolve it * against, so calc() cannot reach further...`
- `calc_skip_ws` (function) `src/css_box.c:776` `static void calc_skip_ws(calc_parser *p)`
- `calc_match_fn` (function) `src/css_box.c:783` `static int calc_match_fn(calc_parser *p, const char *name)` -- bare0: the token was a unitless 0.
- `calc_piecewise` (function) `src/css_box.c:810` `static double calc_piecewise(const calc_val *args, int nargs, int want_pct)` -- Shared by BOTH symbolic components: the percentage is piecewise for exactly the same reason the em derivative is...
- `calc_mathfn` (function) `src/css_box.c:825` `static int calc_mathfn(calc_parser *p, calc_val *out, int depth, int kind)` -- min()/max()/clamp() (2026-07-10): comma-separated full expressions, every argument the same shape (all lengths or...
- `min` (function) `src/css_box.c:844` `* without the basis: min(50%, 600px) would compare a px half of 0 against 600 * and pick 0, i.e. collapse the...`
- `calc_term` (function) `src/css_box.c:948` `static int calc_term(calc_parser *p, calc_val *out, int depth)` -- out->pct = num; out->is_length = 1;   /* a <percentage> is dimensional, like a length ++p->i; return 1; } out->px =...
- `calc_expr` (function) `src/css_box.c:975` `static int calc_expr(calc_parser *p, calc_val *out, int depth)`
- `calc_eval_full` (function) `src/css_box.c:997` `static int calc_eval_full(const char *v, size_t vlen, double *out_px, double *out_em,
           ...` -- Evaluates the inside of a calc(...) (v[0,vlen), the "calc(" prefix and matching ")" already stripped by the caller).
- `calc_eval_em` (function) `src/css_box.c:1011` `static int calc_eval_em(const char *v, size_t vlen, double *out_em)` -- static int calc_eval_full(const char *v, size_t vlen, double *out_px, double *out_em, double *out_pct) { calc_parser...
- `calc_unwrap` (function) `src/css_box.c:1019` `static int calc_unwrap(const char *s, size_t *inner_start, size_t *inner_len)` -- True if s (already trimmed) is a "calc(...)" call spanning the whole string (case-insensitive keyword, balanced...
- `cb_math_length_px` (function) `src/css_box.c:1070` `int cb_math_length_px(const char *v, double *px)`
- `cb_interp_len` (function) `src/css_box.c:1079` `int cb_interp_len(const char *v, int allow_auto, int *out)`
- `pct_slot_of` (function) `src/css_box.c:1108` `static int pct_slot_of(int slot)` -- The css_pct_slot mirroring a px length slot, or -1 when the property does not accept the <length-percentage> type.
- `cb_value_em_milli` (function) `src/css_box.c:1158` `int cb_value_em_milli(const char *v)` -- The font-relative derivative of `v`, in thousandths of an em, saturating at CSS_EM_MILLI_MAX.
- `cb_clip_inset` (function) `src/css_box.c:1178` `int cb_clip_inset(const char *val, int px[4], int pm[4])`
- `cb_interp_lp` (function) `src/css_box.c:1212` `int cb_interp_lp(const char *v, int allow_auto, int allow_pct,
                     int *out_px, ...`
- `term` (function) `src/css_box.c:1219` `* the same expression and failed closed on the percentage term (its property * may not accept one);`
- `interp_len` (function) `src/css_box.c:1388` `* this file that might hand a token to interp_len (transitively: margin/padding/
 * inset, flex-b...`
- `cb_expand_box2` (function) `src/css_box.c:1459` `int cb_expand_box2(const char *val, int slot_start, int slot_end,
                       int allo...` -- Expands a two-slot logical shorthand (margin-inline / padding-block / inset-inline: one value sets both sides, two...

## src/css_cascade.c
Depends on: `src/css_internal.h`
- `css_resolve_anim_keyframes` (function) `src/css_cascade.c:14` `void css_resolve_anim_keyframes(css_style *s, const css_sheet *sheet);`
- `cand_cmp` (function) `src/css_cascade.c:17` `static int cand_cmp(const void *pa, const void *pb)`
- `cq_container_box` (function) `src/css_cascade.c:81` `static void cq_container_box(const css_element *el, double *w, double *h)` -- The element's nearest query container's content box for container query units: cqw/cqi from the nearest inline-size...
- `cq_resolve_text` (function) `src/css_cascade.c:94` `static int cq_resolve_text(char *v, size_t cap, const css_element *el, const css_sheet *sheet)` -- Rewrites container query units of v in place against el's container (spec/css_length.md * section 12).
- `apply_var_source` (function) `src/css_cascade.c:109` `static void apply_var_source(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,
        ...`
- `apply_rule` (function) `src/css_cascade.c:137` `static void apply_rule(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,
              ...` -- Applies one matched rule. es == NULL: the page-global meaning of every var() (markers skipped, their spans applied).
- `fold_font_relative` (function) `src/css_cascade.c:185` `static void fold_font_relative(css_style *o, int *wi, int *ws, int *wo,
                         ...` -- computed font-size.
- `css_resolve_el` (function) `src/css_cascade.c:216` `css_style css_resolve_el(const css_sheet *sheet, const css_element *el,
                         ...`
- `css_resolve_el_ex` (function) `src/css_cascade.c:221` `css_style css_resolve_el_ex(const css_sheet *sheet, const css_element *el,
                      ...`
- `pseudo_of` (function) `src/css_cascade.c:228` `static int pseudo_of(int which)` -- } css_style css_resolve_el(const css_sheet *sheet, const css_element *el, const char *inline_style, size_t...
- `css_resolve_pseudo` (function) `src/css_cascade.c:237` `css_style css_resolve_pseudo(const css_sheet *sheet, const css_element *el, int which)`
- `resolve_core` (function) `src/css_cascade.c:248` `static css_style resolve_core(const css_sheet *sheet, const css_element *el,
                    ...` -- The cascade. want_pseudo 0 resolves the ELEMENT (a ::before/::after rule only hands it `content`)...
- `css_resolve` (function) `src/css_cascade.c:544` `css_style css_resolve(const css_sheet *sheet, const char *tag, const char *id,
                  ...`
- `NULL` (function) `src/css_cascade.c:568` `* Sheet can be NULL (inline style, no @keyframes). */
void css_resolve_anim_keyframes(css_style *...`
- `css_font_face_count` (function) `src/css_cascade.c:600` `size_t css_font_face_count(const css_sheet *sheet)`
- `css_font_face_at` (function) `src/css_cascade.c:604` `int css_font_face_at(const css_sheet *sheet, size_t i,
                     char *family, size_t ...`
- `css_parse_inline` (function) `src/css_cascade.c:614` `css_style css_parse_inline(const char *style, size_t len)`
- `css_sheet_uses_containers` (function) `src/css_cascade.c:618` `int css_sheet_uses_containers(const css_sheet *sheet)`
- `css_sheet_uses_counters` (function) `src/css_cascade.c:626` `int css_sheet_uses_counters(const css_sheet *sheet)`

## src/css_chain.c
Depends on: `include/css_chain.h`, `include/css_select.h`
- `cls_space` (function) `src/css_chain.c:44` `static int cls_space(char c)`
- `release_node` (function) `src/css_chain.c:91` `static void release_node(cch_node *node)`
- `release_nodes` (function) `src/css_chain.c:99` `static void release_nodes(cch_node *nodes, int n)` -- while (i < n && !cls_space(buf[i])) ++i; } node->el.classes = ptr; node->el.nclasses = nc; } static void...
- `capture_attrs` (function) `src/css_chain.c:106` `static void capture_attrs(cch_node *node, lxb_dom_element_t *e)` -- Captures every attribute (name lowercased) for [attr] selectors. id/class/style are attributes too, so [id=...]...
- `fill_css_node` (function) `src/css_chain.c:161` `static void fill_css_node(lxb_dom_element_t *e, cch_node *node)` -- Fills *node with element e's tag/id/class tokens (no style=, no parent link yet). * Over-long tokens are simply...
- `sibling_position` (function) `src/css_chain.c:224` `static void sibling_position(lxb_dom_node_t *n, int *nth, int *nsib)` -- Computes the 1-based index of n among its ELEMENT siblings and the total element-sibling count (both walks bounded...
- `same_name` (function) `src/css_chain.c:240` `static int same_name(lxb_dom_node_t *a, const lxb_char_t *name, size_t nl)`
- `sibling_types` (function) `src/css_chain.c:250` `static void sibling_types(lxb_dom_node_t *subj, lxb_dom_node_t *const *sib, cch_node *sn, int ns)` -- :nth-of-type() and friends on the previous siblings a `~`/`+` selector reads (sib[k] is the k-th element before subj).
- `sibling_type_position` (function) `src/css_chain.c:281` `static void sibling_type_position(lxb_dom_node_t *n, int *nth, int *nsib)` -- Like sibling_position but only counts siblings with the SAME local name as n. * R2: for :nth-of-type() /...
- `count_children` (function) `src/css_chain.c:309` `static int count_children(lxb_dom_node_t *n)` -- Counts ALL child nodes (elements, text, comments) of the DOM element n. * R2: for :empty matching.
- `inputs` (function) `src/css_chain.c:323` `* identical inputs (single source of truth). */
static const css_element *build_chain(lxb_dom_ele...`
- `cch_element_style_vars` (function) `src/css_chain.c:395` `css_style cch_element_style_vars(lxb_dom_element_t *el, const css_sheet *sheet,
                 ...`
- `cch_path_new` (function) `src/css_chain.c:438` `cch_path *cch_path_new(void)`
- `path_truncate` (function) `src/css_chain.c:442` `static void path_truncate(cch_path *pa, int keep)`
- `cch_path_free` (function) `src/css_chain.c:449` `void cch_path_free(cch_path *pa)`
- `cch_element_style_path` (function) `src/css_chain.c:456` `css_style cch_element_style_path(cch_path *pa, lxb_dom_element_t *el, const css_sheet *sheet,
   ...`
- `cch_pseudo_style` (function) `src/css_chain.c:529` `css_style cch_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet, int which,
            ...`
- `cch_element_style` (function) `src/css_chain.c:548` `css_style cch_element_style(lxb_dom_element_t *el, const css_sheet *sheet)`
- `matches_in` (function) `src/css_chain.c:553` `static int matches_in(lxb_dom_element_t *el, const css_sel *sel, lxb_dom_element_t *scope)` -- chain[0].el.font_size = font_size; chain[0].el.vars = inherited; } css_style out = css_resolve_pseudo(sheet...
- `cch_element_matches` (function) `src/css_chain.c:572` `int cch_element_matches(lxb_dom_element_t *el, const css_sel *sel)`
- `cch_element_matches_any` (function) `src/css_chain.c:576` `int cch_element_matches_any(lxb_dom_element_t *el, const css_sel *sels, size_t n)`
- `cch_element_matches_any_in` (function) `src/css_chain.c:580` `int cch_element_matches_any_in(lxb_dom_element_t *el, const css_sel *sels, size_t n,
            ...`
- `cch_set_target` (function) `src/css_chain.c:594` `int cch_set_target(lxb_dom_node_t *doc_node, lxb_dom_element_t *el)`

## src/css_color.c
Depends on: `include/css_color.h`
- `ascii_lower` (function) `src/css_color.c:119` `static int ascii_lower(int c)`
- `hex_val` (function) `src/css_color.c:123` `static int hex_val(int c)`
- `normalize` (function) `src/css_color.c:132` `static int normalize(const char *token, char *out)` -- Trims surrounding ASCII spaces and lowercases into out (CC_TOKEN_MAX bytes). * Returns 0, or -1 if the trimmed token...
- `parse_hex` (function) `src/css_color.c:146` `static int parse_hex(const char *s, cc_rgb *out)` -- static int normalize(const char *token, char *out) { size_t start = 0; while (token[start] == ' ' || token[start] ==...
- `cc_cws` (function) `src/css_color.c:226` `static void cc_cws(cc_cp *c)`
- `cc_cfactor` (function) `src/css_color.c:229` `static int cc_cfactor(cc_cp *c, cc_cv *out, int depth)`
- `cc_cterm` (function) `src/css_color.c:250` `static int cc_cterm(cc_cp *c, cc_cv *out, int depth)`
- `cc_cexpr` (function) `src/css_color.c:269` `static int cc_cexpr(cc_cp *c, cc_cv *out, int depth)`
- `cc_fold_calc` (function) `src/css_color.c:285` `static int cc_fold_calc(const char **b, const char **e, char *buf, size_t cap)` -- When [*b, *e) is exactly one calc(...), folds it into buf (cap bytes) and repoints the span there.
- `cc_round` (function) `src/css_color.c:305` `static long cc_round(double v)` -- cc_cv r; if (cc_cfactor(&c, &r, 0) != 0) return -1; cc_cws(&c); if (c.p != y || r.v != r.v) return -1; if (r.v >...
- `parse_component` (function) `src/css_color.c:310` `static int parse_component(const char *b, const char *e, int is_alpha, int *out)` -- Parses one rgb() component in [b, e).
- `parse_hsl_comp` (function) `src/css_color.c:343` `static int parse_hsl_comp(const char *b, const char *e, int is_hue, int *out)` -- Parses one hsl() component: H is integer 0..360, S/L are 0%..100%. * Returns 0 / -1.
- `span` (function) `src/css_color.c:431` `* span (when a slash is present) into ab/ae, and returns the component count,
 * or -1. Bounded: ...`
- `parse_func` (function) `src/css_color.c:508` `static int parse_func(const char *s, cc_rgb *out)` -- Parses the functional rgb()/rgba()/hsl()/hsla() form (lowercased token).
- `lab_comp` (function) `src/css_color.c:581` `static int lab_comp(const char *b, const char *e, double pct_ref, int is_hue, double *out)` -- One component: a <number>, a <percentage> (scaled so 100% == pct_ref), `none` * (0), or -- when is_hue -- an <angle>...
- `srgb_encode` (function) `src/css_color.c:609` `static unsigned char srgb_encode(double lin)`
- `oklab_to_rgb` (function) `src/css_color.c:616` `static void oklab_to_rgb(double L, double a, double b, cc_rgb *out)`
- `lab_to_rgb` (function) `src/css_color.c:627` `static void lab_to_rgb(double L, double a, double b, cc_rgb *out)` -- return (unsigned char)cc_round(v * 255.0); } static void oklab_to_rgb(double L, double a, double b, cc_rgb *out) {...
- `parse_lab_family` (function) `src/css_color.c:643` `static int parse_lab_family(const char *s, cc_rgb *out)` -- double fy = (L + 16.0) / 116.0, fx = a / 500.0 + fy, fz = fy - b / 200.0; double xr = (fx * fx * fx > e) ? fx * fx *...
- `named_cmp` (function) `src/css_color.c:681` `static int named_cmp(const void *key, const void *element)`
- `parse_named` (function) `src/css_color.c:715` `static int parse_named(const char *s, cc_rgb *out)`
- `cc_parse` (function) `src/css_color.c:728` `cc_status cc_parse(const char *token, cc_rgb *out)`
- `strncmp` (function) `src/css_color.c:743` `strncmp(buf, "oklab(", 6) == 0 || strncmp(buf, "oklch(", 6) == 0)`
- `cc_pack` (function) `src/css_color.c:768` `int cc_pack(cc_rgb c)`
- `cc_unpack` (function) `src/css_color.c:772` `cc_rgb cc_unpack(int packed)`

## src/css_computed.c
Depends on: `include/css_computed.h`
- `put` (function) `src/css_computed.c:9` `static size_t put(char *out, size_t cap, const char *s)`
- `putf` (function) `src/css_computed.c:17` `static size_t putf(char *out, size_t cap, const char *fmt, ...)`
- `put_rgb` (function) `src/css_computed.c:26` `static size_t put_rgb(char *out, size_t cap, int rgb, int alpha_pct)`
- `put_len` (function) `src/css_computed.c:37` `static size_t put_len(char *out, size_t cap, int v, const char *unset_text)`
- `put_enum` (function) `src/css_computed.c:42` `static size_t put_enum(char *out, size_t cap, int v, const char *const *names, size_t n,
        ...`
- `ccm_ua_display` (function) `src/css_computed.c:49` `const char *ccm_ua_display(const char *tag)` -- The HTML Rendering UA sheet's `display` for a tag when the cascade declared none * (the engine keeps block-ness of...
- `f_display` (function) `src/css_computed.c:77` `static size_t f_display(const ccm_input *in, char *out, size_t cap)`
- `f_position` (function) `src/css_computed.c:98` `static size_t f_position(const ccm_input *in, char *out, size_t cap)`
- `f_visibility` (function) `src/css_computed.c:103` `static size_t f_visibility(const ccm_input *in, char *out, size_t cap)`
- `f_float` (function) `src/css_computed.c:108` `static size_t f_float(const ccm_input *in, char *out, size_t cap)`
- `f_clear` (function) `src/css_computed.c:113` `static size_t f_clear(const ccm_input *in, char *out, size_t cap)`
- `f_overflow_x` (function) `src/css_computed.c:118` `static size_t f_overflow_x(const ccm_input *in, char *out, size_t cap)`
- `f_overflow_y` (function) `src/css_computed.c:123` `static size_t f_overflow_y(const ccm_input *in, char *out, size_t cap)`
- `f_text_align` (function) `src/css_computed.c:128` `static size_t f_text_align(const ccm_input *in, char *out, size_t cap)`
- `f_box_sizing` (function) `src/css_computed.c:133` `static size_t f_box_sizing(const ccm_input *in, char *out, size_t cap)`
- `f_flex_direction` (function) `src/css_computed.c:138` `static size_t f_flex_direction(const ccm_input *in, char *out, size_t cap)`
- `f_flex_wrap` (function) `src/css_computed.c:143` `static size_t f_flex_wrap(const ccm_input *in, char *out, size_t cap)`
- `f_justify` (function) `src/css_computed.c:148` `static size_t f_justify(const ccm_input *in, char *out, size_t cap)`
- `f_align_items` (function) `src/css_computed.c:154` `static size_t f_align_items(const ccm_input *in, char *out, size_t cap)`
- `f_cursor` (function) `src/css_computed.c:160` `static size_t f_cursor(const ccm_input *in, char *out, size_t cap)`
- `f_white_space` (function) `src/css_computed.c:166` `static size_t f_white_space(const ccm_input *in, char *out, size_t cap)`
- `f_text_transform` (function) `src/css_computed.c:171` `static size_t f_text_transform(const ccm_input *in, char *out, size_t cap)`
- `f_font_style` (function) `src/css_computed.c:176` `static size_t f_font_style(const ccm_input *in, char *out, size_t cap)`
- `f_font_weight` (function) `src/css_computed.c:180` `static size_t f_font_weight(const ccm_input *in, char *out, size_t cap)`
- `f_font_family` (function) `src/css_computed.c:184` `static size_t f_font_family(const ccm_input *in, char *out, size_t cap)`
- `f_font_size` (function) `src/css_computed.c:208` `static size_t f_font_size(const ccm_input *in, char *out, size_t cap)`
- `f_line_height` (function) `src/css_computed.c:214` `static size_t f_line_height(const ccm_input *in, char *out, size_t cap)`
- `f_color` (function) `src/css_computed.c:220` `static size_t f_color(const ccm_input *in, char *out, size_t cap)`
- `f_background_color` (function) `src/css_computed.c:225` `static size_t f_background_color(const ccm_input *in, char *out, size_t cap)`
- `f_opacity` (function) `src/css_computed.c:231` `static size_t f_opacity(const ccm_input *in, char *out, size_t cap)`
- `f_z_index` (function) `src/css_computed.c:239` `static size_t f_z_index(const ccm_input *in, char *out, size_t cap)`
- `f_border_style` (function) `src/css_computed.c:244` `static size_t f_border_style(int v, char *out, size_t cap)`
- `NAME` (function) `src/css_computed.c:251` `static size_t NAME(const ccm_input *in, char *out, size_t cap)` -- define LEN_FIELD(NAME, FIELD, UNSET) \
- `f_gap` (function) `src/css_computed.c:271` `static size_t f_gap(const ccm_input *in, char *out, size_t cap)`
- `f_border_top_style` (function) `src/css_computed.c:283` `static size_t f_border_top_style(const ccm_input *in, char *out, size_t cap)`
- `f_border_right_style` (function) `src/css_computed.c:286` `static size_t f_border_right_style(const ccm_input *in, char *out, size_t cap)`
- `f_border_bottom_style` (function) `src/css_computed.c:289` `static size_t f_border_bottom_style(const ccm_input *in, char *out, size_t cap)`
- `f_border_left_style` (function) `src/css_computed.c:292` `static size_t f_border_left_style(const ccm_input *in, char *out, size_t cap)`
- `f_flex_grow` (function) `src/css_computed.c:296` `static size_t f_flex_grow(const ccm_input *in, char *out, size_t cap)`
- `f_flex_shrink` (function) `src/css_computed.c:299` `static size_t f_flex_shrink(const ccm_input *in, char *out, size_t cap)`
- `ccm_get` (function) `src/css_computed.c:337` `size_t ccm_get(const ccm_input *in, const char *prop, char *out, size_t cap)`
- `ccm_property_count` (function) `src/css_computed.c:350` `size_t ccm_property_count(void)`
- `ccm_property_name` (function) `src/css_computed.c:352` `const char *ccm_property_name(size_t i)`

## src/css_counter.c
Depends on: `include/css_counter.h`
- `cnt_hash` (function) `src/css_counter.c:18` `unsigned cnt_hash(const char *name, size_t len)`
- `is_ws` (function) `src/css_counter.c:27` `static int is_ws(char c)`
- `is_ident_start` (function) `src/css_counter.c:29` `static int is_ident_start(unsigned char c)`
- `is_ident_char` (function) `src/css_counter.c:32` `static int is_ident_char(unsigned char c)`
- `ci_eq` (function) `src/css_counter.c:34` `static int ci_eq(const char *a, const char *b)`
- `valid_name` (function) `src/css_counter.c:45` `static int valid_name(const char *s, size_t n)` -- A <custom-ident> usable as a counter name: identifier syntax, not a CSS-wide * keyword or `none`, and short enough...
- `cnt_parse_decls` (function) `src/css_counter.c:59` `int cnt_parse_decls(const char *val, int dflt, cnt_decl out[CNT_MAX_DECL])`
- `put` (function) `src/css_counter.c:102` `static size_t put(char *out, size_t cap, size_t o, const char *s)`
- `utf8_put` (function) `src/css_counter.c:107` `static void utf8_put(char *buf, unsigned cp)`
- `cnt_format` (function) `src/css_counter.c:120` `size_t cnt_format(int style, long value, char *out, size_t cap)`
- `style_of` (function) `src/css_counter.c:174` `static int style_of(const char *name)`
- `sk_char` (function) `src/css_counter.c:192` `static void sk_char(sink *k, char c)`
- `sk_str` (function) `src/css_counter.c:196` `static void sk_str(sink *k, const char *s)`
- `read_string` (function) `src/css_counter.c:201` `static const char *read_string(const char *p, char *dst, size_t cap)` -- A quoted string at p (p[0] is the quote).
- `split_args` (function) `src/css_counter.c:238` `static int split_args(const char *a, const char *b, char (*f)[CNT_STR_MAX], int max)` -- continue; } cp = (unsigned char)*p; } if (cp >= 0x20 && o + 1 < cap) dst[o++] = (char)cp; else if (cp >= 0x20)...
- `cnt_is_marker` (function) `src/css_counter.c:272` `int cnt_is_marker(const char *s)`
- `has_counter_fn` (function) `src/css_counter.c:276` `static int has_counter_fn(const char *v)`
- `cnt_parse_content` (function) `src/css_counter.c:286` `int cnt_parse_content(const char *val, char *out, size_t cap)`
- `cnt_state_new` (function) `src/css_counter.c:366` `cnt_state *cnt_state_new(void)`
- `cnt_state_free` (function) `src/css_counter.c:367` `void cnt_state_free(cnt_state *s)`
- `top_of` (function) `src/css_counter.c:369` `static cnt_inst *top_of(cnt_state *s, unsigned name)`
- `clampv` (function) `src/css_counter.c:375` `static int clampv(long v)`
- `cnt_reset` (function) `src/css_counter.c:379` `void cnt_reset(cnt_state *s, int depth, const cnt_decl *d, int n)`
- `cnt_increment` (function) `src/css_counter.c:392` `void cnt_increment(cnt_state *s, int depth, const cnt_decl *d, int n)`
- `cnt_set` (function) `src/css_counter.c:407` `void cnt_set(cnt_state *s, int depth, const cnt_decl *d, int n)`
- `cnt_leave` (function) `src/css_counter.c:421` `void cnt_leave(cnt_state *s, int depth)`
- `cnt_resolve` (function) `src/css_counter.c:426` `size_t cnt_resolve(const cnt_state *s, const char *marker, cnt_attr_fn attr, void *ctx,
         ...`

## src/css_dispatch.c
Depends on: `src/css_internal.h`
- `multiplying` (function) `src/css_dispatch.c:14` `* instead of the two multiplying (no page measured needs both on one element).
 * A third (z) com...`
- `is_inert_prop` (function) `src/css_dispatch.c:67` `static int is_inert_prop(const char *prop)` -- Properties that are valid CSS but change nothing in a static, non-interactive render: scrolling affordances...
- `emit_scroll_side` (function) `src/css_dispatch.c:92` `static int emit_scroll_side(css_decl *dst, int cap, int slot, const char *v, int padding)` -- One scroll-margin/-padding side (spec/scroll_req.md 3).
- `written` (function) `src/css_dispatch.c:100` `* sides must parse or nothing is written (a shorthand is atomic). */
static int expand_scroll_box...`
- `interpret_prop_dispatch` (function) `src/css_dispatch.c:134` `static int interpret_prop_dispatch(const char *prop, const char *val, css_decl *dst, int cap,
   ...`
- `slots` (function) `src/css_dispatch.c:324` `* expand to several slots (border / box-shadow / outline / flex). */ if (strcmp(prop, "top") == 0) return...`
- `sentinel` (function) `src/css_dispatch.c:464` `* cascade carries as the currentColor sentinel (in `color` the two are the * same thing);`
- `here` (function) `src/css_dispatch.c:683` `* servers have no form here (fail closed). */ int o = csel_ci_eq(val, "none") ? CSS_SVG_PAINT_NONE : interp_color(val);`
- `wide_claim` (function) `src/css_dispatch.c:951` `static int wide_claim(const char *prop, css_decl *dst, int cap,
                      char (*urlt...` -- SHORTHAND it applies to every longhand the shorthand expands to.
- `settle_wide_font` (function) `src/css_dispatch.c:990` `static void settle_wide_font(const char *val, css_decl *d, int n)` -- A CSS-wide keyword on the font properties has a value of its own: `inherit` is the parent's size, not the user-agent...
- `interpret_prop_value` (function) `src/css_dispatch.c:1010` `static int interpret_prop_value(const char *prop, const char *val, css_decl *dst, int cap,
      ...` -- The two value-level rules that hold for EVERY property, applied once around the dispatch so no per-property branch...
- `drop_copy_text` (function) `src/css_dispatch.c:1039` `static void drop_copy_text(char *dst, size_t cap, const char *src)` -- Copies hostile CSS text into a fixed report buffer: bounded, NUL-terminated, truncated with a visible "..." marker...
- `drop_record` (function) `src/css_dispatch.c:1058` `void drop_record(css_drop_log *log, const char *prop, const char *val, int cause)` -- Records one dropped declaration, coalescing by (property, cause).
- `raw_add` (function) `src/css_dispatch.c:1084` `int raw_add(css_sheet *sh, const char *a, size_t al, const char *b, size_t bl)` -- Interprets one declaration span s[0,n) into dst (up to cap).
- `interpret_prop` (function) `src/css_dispatch.c:1104` `int interpret_prop(const char *prop, const char *val, css_decl *dst, int cap,
                   ...`

## src/css_expand.c
Depends on: `src/css_internal.h`
- `interp_bwidth1` (function) `src/css_expand.c:21` `int interp_bwidth1(const char *v)`
- `interp_time_ms` (function) `src/css_expand.c:30` `int interp_time_ms(const char *v)` -- Parses a CSS time: "2s" → 2000, "500ms" → 500, "0s" → 0. * Returns -1 on invalid/missing unit.
- `emit_radius_corner` (function) `src/css_expand.c:63` `int emit_radius_corner(css_decl *dst, int cap, int slot, const char *val)` -- One corner longhand (border-top-left-radius and friends).
- `interp_bw_tok` (function) `src/css_expand.c:71` `int interp_bw_tok(const char *t, int *o)` -- One corner longhand (border-top-left-radius and friends).
- `interp_bs_tok` (function) `src/css_expand.c:72` `int interp_bs_tok(const char *t, int *o)`
- `interp_border_color` (function) `src/css_expand.c:75` `int interp_border_color(const char *v)` -- A border color keeps its alpha as transparency in bits 24..30 (cv_parse_color_t7), the * encoding box-shadow already...
- `interp_bc_tok` (function) `src/css_expand.c:76` `int interp_bc_tok(const char *t, int *o)`
- `interp_outline_style` (function) `src/css_expand.c:142` `int interp_outline_style(const char *v)` -- `outline-style: auto` (CSS UI 4 section 3.3) is the UA focus ring.
- `expand_outline` (function) `src/css_expand.c:147` `int expand_outline(const char *val, css_decl *dst, int cap)`
- `interp_column_count` (function) `src/css_expand.c:173` `int interp_column_count(const char *v)` -- `column-count`: a positive <integer>, or `auto`.
- `interp_column_width` (function) `src/css_expand.c:185` `int interp_column_width(const char *v)` -- layout, for the same reason CSS_LEN_MAX lives on the emitter: it is an * anti-DoS policy of the box model, not a...
- `expand_columns` (function) `src/css_expand.c:196` `int expand_columns(const char *val, css_decl *dst, int cap)` -- `columns` shorthand: <'column-width'> || <'column-count'> in either order, one or two tokens.
- `expand_flex_flow` (function) `src/css_expand.c:227` `int expand_flex_flow(const char *val, css_decl *dst, int cap)` -- `flex-flow` shorthand: the direction and the wrap keyword in either order, one or two tokens.
- `expand_column_rule` (function) `src/css_expand.c:249` `int expand_column_rule(const char *val, css_decl *dst, int cap)` -- `column-rule` shorthand: same <line-width> || <line-style> || <color> grammar * as `border`/`outline`, so it reuses...
- `interp_filter_pct` (function) `src/css_expand.c:261` `static int interp_filter_pct(const char *s)` -- Parse a percentage (or 0..1 float) from inside a filter function's parens. * Returns 0..100 (clamped), -1 on error.
- `interp_filter_deg` (function) `src/css_expand.c:275` `static int interp_filter_deg(const char *s)` -- Parse a degrees value (e.g. "45deg") from inside a filter function's parens.
- `filter_paren_body` (function) `src/css_expand.c:290` `static const char *filter_paren_body(char *tok, const char *fn, size_t fnlen)` -- Helper: extract content inside filter(...) parens.
- `item` (function) `src/css_expand.c:303` `* timing list takes its first item (CSS Animations/Transitions 1: with one
 * transition/animatio...`
- `easing_steps` (function) `src/css_expand.c:374` `static int easing_steps(const char *tok)`
- `anim_easing_iv` (function) `src/css_expand.c:396` `int anim_easing_iv(const char *tok)`
- `is_anim_ident` (function) `src/css_expand.c:413` `static int is_anim_ident(const char *tok)` -- True when tok is a CSS <custom-ident> (the shape an animation-name takes): starts with a letter, underscore, hyphen...
- `declaration` (function) `src/css_expand.c:428` `* declaration (precedent: expand_filter);`
- `expand_animation` (function) `src/css_expand.c:429` `int expand_animation(const char *val, css_decl *dst, int cap)` -- animation shorthand (CSS Animations 1 6.2): every longhand in any order in the first top-level comma item.
- `order` (function) `src/css_expand.c:655` `* declaration order (dx, dy, optional blur >= 0);`
- `blur` (function) `src/css_expand.c:690` `* The painter consumes only blur(Npx), but ONE value owns the slot, as with `filter`: * `none` or a valid list...`
- `expand_backdrop_filter` (function) `src/css_expand.c:695` `int expand_backdrop_filter(const char *val, css_decl *dst, int cap)` -- backdrop-filter / -webkit-backdrop-filter (glassmorphism v1; spec/compositor.md).
- `axis` (function) `src/css_expand.c:741` `* bare center displaces it to the free axis (`center right` = x:right, y:center).
 * Any other co...`
- `expand_bg_size` (function) `src/css_expand.c:857` `int expand_bg_size(const char *val, css_decl *dst, int cap)` -- background-size (CSS Backgrounds 3 section 3.9): either a keyword (cover/contain) or one-to-two...
- `emit_content` (function) `src/css_expand.c:897` `static int emit_content(css_decl *dst, int cap, const char *str,
                        char (*c...` -- h = (n == 2) ? comp_px[1] : CSS_LEN_AUTO; hp = (n == 2) ? comp_pm[1] : 0; /* The bare keyword keeps its own code; an...
- `expand_content_attr` (function) `src/css_expand.c:909` `static int expand_content_attr(const char *val, css_decl *dst, int cap,
                         ...` -- /* R8: emit a content string into the pool, storing its index in ival (-1 = none). static int emit_content(css_decl...
- `cap` (function) `src/css_expand.c:964` `* string past the cap (emit_content): a conforming declaration must not * count as a discard just because an icon...`
- `expand_counter_decls` (function) `src/css_expand.c:995` `int expand_counter_decls(const char *prop, const char *val, css_decl *dst, int cap,
             ...` -- counter-reset / counter-increment / counter-set: validated here (hostile text), stored VERBATIM in the content pool...
- `content_string_end` (function) `src/css_expand.c:1013` `static const char *content_string_end(const char *p)` -- int inc = (prop[8] == 'i');   /* counter-increment int set = (prop[8] == 's');   /* counter-set cnt_decl...
- `content_drop_alt` (function) `src/css_expand.c:1023` `static void content_drop_alt(char *v)` -- Cuts the alternative text off a `content` value (CSS Content 3 section 1.2, `" >>" / "next"`): * it is for assistive...
- `expand_content` (function) `src/css_expand.c:1042` `int expand_content(const char *decl, css_decl *dst, int cap,
                          char (*con...` -- R8: content property.
- `empty` (function) `src/css_expand.c:1051` `* the slot with an explicit empty (ival -1) instead of dropping, or a * lower-priority string would leak through and...`
- `expand_grid_areas` (function) `src/css_expand.c:1104` `int expand_grid_areas(const char *val, css_decl *dst, int cap,
                             char ...` -- grid-template-areas (CSS Grid 1 7.3): the value is a list of quoted strings, one per grid row.
- `expand_grid_area_lines` (function) `src/css_expand.c:1132` `static int expand_grid_area_lines(const char *val, css_decl *dst, int cap)` -- grid-area on an ITEM.
- `expand_grid_line` (function) `src/css_expand.c:1157` `int expand_grid_line(const char *val, css_decl *dst, int cap, int p_start, int p_end)` -- if (!fx_grid_line_side(part, &side[k])) return 0; if (slash == NULL) break; p = slash + 1; if (k == 3) return 0...
- `expand_grid_area` (function) `src/css_expand.c:1166` `int expand_grid_area(const char *val, css_decl *dst, int cap)`
- `expand_grid_template` (function) `src/css_expand.c:1205` `int expand_grid_template(const char *val, css_decl *dst, int cap,
                               ...` -- grid-template: <rows> / <columns>            e.g.

## src/css_expand_fx.c
Depends on: `src/css_internal.h`
- `box_shadow_layer` (function) `src/css_expand_fx.c:14` `static int box_shadow_layer(const char *val, size_t len, int out[6])` -- One box-shadow layer: up to four lengths in order dx, dy, blur, spread, an optional color, and an optional `inset`...
- `declaration` (function) `src/css_expand_fx.c:50` `* invalid layer drops the whole declaration (fail closed). `none` is an explicit
 * no-shadow. ur...`
- `interp_flex_factor` (function) `src/css_expand_fx.c:92` `int interp_flex_factor(const char *v)` -- flex-grow / flex-shrink: a non-negative number stored x100 (0.5 -> 50), clamped to * [0, CSS_FLEX_FACTOR_MAX].
- `interp_flex_basis` (function) `src/css_expand_fx.c:102` `int interp_flex_basis(const char *v, int *out)` -- flex-basis: `auto`/`content` -> CSS_LEN_AUTO; a non-negative length -> px; a percentage as per-mille encoded...
- `column` (function) `src/css_expand_fx.c:115` `* column (`flex: 1 1 0%`);`
- `expand_flex` (function) `src/css_expand_fx.c:136` `int expand_flex(const char *val, css_decl *dst, int cap)` -- flex shorthand -> the three contiguous P_FLEX_GROW/SHRINK/BASIS slots.
- `interp_align_kw` (function) `src/css_expand_fx.c:181` `int interp_align_kw(const char *v, int allow_auto, int allow_dist)` -- align-items / align-self / align-content / justify-items keyword. allow_auto is for * align-self; allow_dist...
- `interp_flex_direction` (function) `src/css_expand_fx.c:205` `int interp_flex_direction(const char *v)`
- `interp_box_orient` (function) `src/css_expand_fx.c:223` `int interp_box_orient(const char *v)` -- 2009 flexbox `box-orient` axis names onto `css_flex_direction`.
- `interp_flex_line_pack` (function) `src/css_expand_fx.c:250` `int interp_flex_line_pack(const char *v)` -- `flex-line-pack` (2012 align-content): the `flex-pack` vocabulary plus `stretch`, mapped onto the css_align_kw slots...
- `interp_flex_wrap` (function) `src/css_expand_fx.c:260` `int interp_flex_wrap(const char *v)`
- `interp_grid_flow` (function) `src/css_expand_fx.c:268` `int interp_grid_flow(const char *v)` -- if (csel_ci_eq(v, "justify")) return CSS_AK_SPACE_BETWEEN; if (csel_ci_eq(v, "distribute")) return...
- `copy_trim` (function) `src/css_expand_fx.c:286` `size_t copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)` -- Copies s[a,b) into dst (bounded, NUL-terminated), trimming ASCII whitespace from * both ends.
- `strip_important` (function) `src/css_expand_fx.c:305` `int strip_important(char *val)` -- Strips a trailing "!important" (case-insensitive, with optional whitespace before '!' and between '!' and the...
- `var` (function) `src/css_expand_fx.c:330` `* cvr_resolve then substitutes var() references when a declaration's value is
 * interpreted (par...`
- `has_double_dash` (function) `src/css_expand_fx.c:352` `int has_double_dash(const char *p, size_t n)` -- True when the caller's root matcher (css_media.scope_match) says the selector s[a,b) matches the document's <html>...
- `subject_may_be_root` (function) `src/css_expand_fx.c:361` `static int subject_may_be_root(const char *s, size_t a, size_t b, const char *root_scope)`
- `selector_matches_root` (function) `src/css_expand_fx.c:409` `int selector_matches_root(const char *s, size_t a, size_t b, const css_media *m,
                ...`
- `tr_mul` (function) `src/css_expand_fx.c:530` `static void tr_mul(double out[6], const double l[6], const double r[6])` -- Right-multiply 2D affine matrices: out = l * r (r applies first).
- `matrix` (function) `src/css_expand_fx.c:543` `* * Contract: the matrix() branch's math, shared so the single-function and * list paths cannot disagree. Skew lands...`
- `tr_decompose` (function) `src/css_expand_fx.c:550` `static int tr_decompose(const double m[6], int *tx, int *ty, int *rot,
                        in...` -- QR-decompose an affine matrix into whole px/percent/degree slots.
- `parse_numlist` (function) `src/css_expand_fx.c:573` `static int parse_numlist(const char *p, size_t argn, double *m6, int count)` -- Parse matrix(a,b,c,d,e,f): six comma-separated unitless numbers.
- `parse_matrix6` (function) `src/css_expand_fx.c:596` `static int parse_matrix6(const char *p, size_t argn, double m6[6])`
- `split_top_args` (function) `src/css_expand_fx.c:609` `static int split_top_args(const char *s, size_t n, size_t *starts, size_t *stops,
               ...` -- Split a top-level comma list honouring paren depth.
- `LIST` (function) `src/css_expand_fx.c:632` `* transform FUNCTION LIST (CSS Transforms 1 3). * * Contract: space-separated functions apply in order and compose...`
- `translate3d` (function) `src/css_expand_fx.c:639` `* translate3d()/translateZ() flatten to their 2D projection (a 2D engine
 * renders z as nothing,...`
- `translateX` (function) `src/css_expand_fx.c:950` `* translateX()/translateY() offsets in px via interp_len (allow_auto=0 -- %, * viewport units and bare non-calc...`
- `parse_angle_deg` (function) `src/css_expand_fx.c:954` `* parse_angle_deg (any of deg/grad/rad/turn, fractional allowed, rounded to * whole degrees);`
- `expand_transform_list` (function) `src/css_expand_fx.c:957` `* LISTS compose in order through expand_transform_list (CSS Transforms 1 3);`
- `translateZ` (function) `src/css_expand_fx.c:959` `* translateZ(), rotateX(0) and rotateY(0) emit the identity (with the stacking * context Firefox builds);`
- `function` (function) `src/css_expand_fx.c:961` `* transform function (perspective/rotate3d/...), or unparseable syntax,
 * rejects the WHOLE decl...`
- `origin_component` (function) `src/css_expand_fx.c:1162` `static int origin_component(const char *tok, int axis, int *out)` -- One transform-origin component: keyword (axis-checked), a percent, or a bare zero. axis: 0 = x (left/right valid), 1...
- `expand_transform_origin` (function) `src/css_expand_fx.c:1188` `int expand_transform_origin(const char *val, css_decl *dst, int cap)` -- transform-origin (M1.2c): 1-2 values; keywords and percents only (px lengths fail closed -- the parser has no box...
- `expand_gap` (function) `src/css_expand_fx.c:1220` `int expand_gap(const char *val, css_decl *dst, int cap)` -- gap / grid-gap (2026-07-10): one value keeps the pre-existing semantics (both axes; row-gap stays unset and falls...
- `shorthand` (function) `src/css_expand_fx.c:1244` `* An uninterpretable token drops the whole shorthand (fail closed). */
int expand_place(const cha...`
- `property` (function) `src/css_expand_fx.c:1279` `* error drops the whole property (fail closed). */
int expand_clip(const char *val, css_decl *dst...`
- `expand_clip_path` (function) `src/css_expand_fx.c:1323` `int expand_clip_path(const char *val, css_decl *dst, int cap)` -- clip-path (CSS Masking 1 3).
- `font_list_alias` (function) `src/css_expand_fx.c:1370` `void font_list_alias(const css_sheet *sheet, const char *ls, char *out, size_t cap)` -- Copies the normalized family list `ls` into out, replacing every name that matches a local()-only @font-face of the...
- `font_list_norm` (function) `src/css_expand_fx.c:1404` `static int font_list_norm(const char *val, char *out, size_t cap)`
- `writing` (function) `src/css_expand_fx.c:1448` `* Wide keywords claim BOTH slots without writing (inheritance then flows, as
 * the tail does for...`
- `shorthand` (function) `src/css_expand_fx.c:1491` `* generic bucket keeps the rest of the shorthand (same net effect as the
 * font-family longhand ...`


Next: [API_p11.md](API_p11.md)
