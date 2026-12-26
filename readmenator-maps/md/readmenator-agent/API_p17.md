# API (page 17 of 32)
Previous: [API_p16.md](API_p16.md)

## src/css_computed.c
Depends on: `include/css_computed.h`
- `put` (function) `src/css_computed.c:9` `static size_t put(char *out, size_t cap, const char *s)`
- `putf` (function) `src/css_computed.c:17` `static size_t putf(char *out, size_t cap, const char *fmt, ...)`
- `put_rgb` (function) `src/css_computed.c:26` `static size_t put_rgb(char *out, size_t cap, int rgb, int alpha_pct)`
- `put_len` (function) `src/css_computed.c:37` `static size_t put_len(char *out, size_t cap, int v, const char *unset_text)`
- `put_lp` (function) `src/css_computed.c:43` `static size_t put_lp(char *out, size_t cap, int v, int pm, const char *unset_text)` -- if (alpha_pct == 0) return putf(out, cap, "rgba(%d, %d, %d, 0)", r, g, b); if (alpha_pct % 10 == 0) return putf(out...
- `put_enum` (function) `src/css_computed.c:50` `static size_t put_enum(char *out, size_t cap, int v, const char *const *names, size_t n,
        ...`
- `ccm_ua_display` (function) `src/css_computed.c:57` `const char *ccm_ua_display(const char *tag)` -- The HTML Rendering UA sheet's `display` for a tag when the cascade declared none * (the engine keeps block-ness of...
- `f_display_own` (function) `src/css_computed.c:85` `static size_t f_display_own(const ccm_input *in, char *out, size_t cap)`
- `f_display` (function) `src/css_computed.c:110` `static size_t f_display(const ccm_input *in, char *out, size_t cap)` -- CSS Display 3 2.7: the computed value of a flex/grid item, a float or an out-of-flow box is the * block-level...
- `f_position` (function) `src/css_computed.c:121` `static size_t f_position(const ccm_input *in, char *out, size_t cap)`
- `f_visibility` (function) `src/css_computed.c:126` `static size_t f_visibility(const ccm_input *in, char *out, size_t cap)`
- `f_float` (function) `src/css_computed.c:131` `static size_t f_float(const ccm_input *in, char *out, size_t cap)`
- `f_clear` (function) `src/css_computed.c:136` `static size_t f_clear(const ccm_input *in, char *out, size_t cap)`
- `f_overflow_x` (function) `src/css_computed.c:141` `static size_t f_overflow_x(const ccm_input *in, char *out, size_t cap)`
- `f_overflow_y` (function) `src/css_computed.c:146` `static size_t f_overflow_y(const ccm_input *in, char *out, size_t cap)`
- `f_text_align` (function) `src/css_computed.c:151` `static size_t f_text_align(const ccm_input *in, char *out, size_t cap)`
- `f_box_sizing` (function) `src/css_computed.c:156` `static size_t f_box_sizing(const ccm_input *in, char *out, size_t cap)`
- `f_flex_direction` (function) `src/css_computed.c:161` `static size_t f_flex_direction(const ccm_input *in, char *out, size_t cap)`
- `f_flex_wrap` (function) `src/css_computed.c:166` `static size_t f_flex_wrap(const ccm_input *in, char *out, size_t cap)`
- `f_justify` (function) `src/css_computed.c:171` `static size_t f_justify(const ccm_input *in, char *out, size_t cap)`
- `f_align_items` (function) `src/css_computed.c:177` `static size_t f_align_items(const ccm_input *in, char *out, size_t cap)`
- `f_cursor` (function) `src/css_computed.c:183` `static size_t f_cursor(const ccm_input *in, char *out, size_t cap)`
- `f_white_space` (function) `src/css_computed.c:189` `static size_t f_white_space(const ccm_input *in, char *out, size_t cap)`
- `f_text_transform` (function) `src/css_computed.c:194` `static size_t f_text_transform(const ccm_input *in, char *out, size_t cap)`
- `f_font_style` (function) `src/css_computed.c:199` `static size_t f_font_style(const ccm_input *in, char *out, size_t cap)`
- `f_font_weight` (function) `src/css_computed.c:203` `static size_t f_font_weight(const ccm_input *in, char *out, size_t cap)`
- `f_font_family` (function) `src/css_computed.c:210` `static size_t f_font_family(const ccm_input *in, char *out, size_t cap)`
- `f_font_size` (function) `src/css_computed.c:234` `static size_t f_font_size(const ccm_input *in, char *out, size_t cap)`
- `f_line_height` (function) `src/css_computed.c:240` `static size_t f_line_height(const ccm_input *in, char *out, size_t cap)`
- `f_color` (function) `src/css_computed.c:246` `static size_t f_color(const ccm_input *in, char *out, size_t cap)`
- `f_background_color` (function) `src/css_computed.c:251` `static size_t f_background_color(const ccm_input *in, char *out, size_t cap)`
- `f_opacity` (function) `src/css_computed.c:259` `static size_t f_opacity(const ccm_input *in, char *out, size_t cap)`
- `f_z_index` (function) `src/css_computed.c:267` `static size_t f_z_index(const ccm_input *in, char *out, size_t cap)`
- `f_border_style` (function) `src/css_computed.c:272` `static size_t f_border_style(int v, char *out, size_t cap)`
- `NAME` (function) `src/css_computed.c:279` `static size_t NAME(const ccm_input *in, char *out, size_t cap)` -- define LEN_FIELD(NAME, FIELD, UNSET) \
- `put_size` (function) `src/css_computed.c:292` `static size_t put_size(char *out, size_t cap, int v, int pm)` -- A percentage or a sizing keyword has no px value here: "auto" makes the caller read the used * size from the...
- `f_width` (function) `src/css_computed.c:295` `static size_t f_width(const ccm_input *in, char *out, size_t cap)`
- `f_height` (function) `src/css_computed.c:298` `static size_t f_height(const ccm_input *in, char *out, size_t cap)`
- `NAME` (function) `src/css_computed.c:303` `static size_t NAME(const ccm_input *in, char *out, size_t cap)` -- define LP_FIELD(NAME, FIELD, SLOT, UNSET) \
- `f_gap` (function) `src/css_computed.c:313` `static size_t f_gap(const ccm_input *in, char *out, size_t cap)`
- `f_border_top_style` (function) `src/css_computed.c:325` `static size_t f_border_top_style(const ccm_input *in, char *out, size_t cap)`
- `f_border_right_style` (function) `src/css_computed.c:328` `static size_t f_border_right_style(const ccm_input *in, char *out, size_t cap)`
- `f_border_bottom_style` (function) `src/css_computed.c:331` `static size_t f_border_bottom_style(const ccm_input *in, char *out, size_t cap)`
- `f_border_left_style` (function) `src/css_computed.c:334` `static size_t f_border_left_style(const ccm_input *in, char *out, size_t cap)`
- `f_flex_grow` (function) `src/css_computed.c:338` `static size_t f_flex_grow(const ccm_input *in, char *out, size_t cap)`
- `f_flex_shrink` (function) `src/css_computed.c:341` `static size_t f_flex_shrink(const ccm_input *in, char *out, size_t cap)`
- `f_flex_basis` (function) `src/css_computed.c:344` `static size_t f_flex_basis(const ccm_input *in, char *out, size_t cap)`
- `ccm_get` (function) `src/css_computed.c:385` `size_t ccm_get(const ccm_input *in, const char *prop, char *out, size_t cap)`
- `ccm_property_count` (function) `src/css_computed.c:400` `size_t ccm_property_count(void)`
- `ccm_property_name` (function) `src/css_computed.c:402` `const char *ccm_property_name(size_t i)`

## src/css_computed_more.c
Depends on: `include/css_computed.h`
- `neg` (function) `src/css_computed_more.c:30` `static int neg(int v)`
- `colour` (function) `src/css_computed_more.c:33` `static void colour(wr *w, int c)` -- __attribute__((format(printf, 2, 3))) static void add(wr *w, const char *fmt, ...) { if (w->bad) return; va_list ap...
- `text_colour` (function) `src/css_computed_more.c:39` `static int text_colour(const ccm_input *in)`
- `at` (function) `src/css_computed_more.c:110` `static int at(const css_style *s, size_t off)`
- `lp` (function) `src/css_computed_more.c:113` `static void lp(wr *w, int px, int pm)` -- { "scroll-margin-top", AT(scroll_margin_top) }, { "scroll-margin-bottom", AT(scroll_margin_bottom) }, {...
- `transform` (function) `src/css_computed_more.c:121` `static void transform(const ccm_input *in, wr *w)`
- `ccm_matrix` (function) `src/css_computed_more.c:132` `size_t ccm_matrix(char *out, size_t cap, const cmo_vals *v, double bw, double bh)`
- `shadow_layer` (function) `src/css_computed_more.c:146` `static void shadow_layer(wr *w, int c, const int v[4], int inset)`
- `box_shadow` (function) `src/css_computed_more.c:152` `static void box_shadow(const css_style *s, wr *w)`
- `filter` (function) `src/css_computed_more.c:160` `static void filter(const css_style *s, wr *w)`
- `background_image` (function) `src/css_computed_more.c:175` `static void background_image(const css_style *s, wr *w)`
- `tracks` (function) `src/css_computed_more.c:197` `static void tracks(wr *w, int n, const int *t)`
- `flow_relative` (function) `src/css_computed_more.c:205` `static int flow_relative(const ccm_input *in, const char *prop, char *out, size_t cap, size_t *n)`
- `special` (function) `src/css_computed_more.c:233` `static int special(const ccm_input *in, const char *p, wr *w)` -- p += inl ?
- `ccm_more` (function) `src/css_computed_more.c:291` `size_t ccm_more(const ccm_input *in, const char *prop, char *out, size_t cap)`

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
- `has_quote_kw` (function) `src/css_counter.c:277` `static int has_quote_kw(const char *v)` -- +n; } if (p >= b) break; if (*p != ',') return -1; ++p; } return n; } int cnt_is_marker(const char *s) { return s !=...
- `has_counter_fn` (function) `src/css_counter.c:289` `static int has_counter_fn(const char *v)`
- `cnt_parse_content` (function) `src/css_counter.c:299` `int cnt_parse_content(const char *val, char *out, size_t cap)`
- `cnt_state_new` (function) `src/css_counter.c:384` `cnt_state *cnt_state_new(void)`
- `cnt_state_free` (function) `src/css_counter.c:385` `void cnt_state_free(cnt_state *s)`
- `top_of` (function) `src/css_counter.c:387` `static cnt_inst *top_of(cnt_state *s, unsigned name)`
- `clampv` (function) `src/css_counter.c:393` `static int clampv(long v)`
- `cnt_reset` (function) `src/css_counter.c:397` `void cnt_reset(cnt_state *s, int depth, const cnt_decl *d, int n)`
- `cnt_increment` (function) `src/css_counter.c:410` `void cnt_increment(cnt_state *s, int depth, const cnt_decl *d, int n)`
- `cnt_set` (function) `src/css_counter.c:425` `void cnt_set(cnt_state *s, int depth, const cnt_decl *d, int n)`
- `cnt_leave` (function) `src/css_counter.c:439` `void cnt_leave(cnt_state *s, int depth)`
- `cnt_parse_quotes` (function) `src/css_counter.c:444` `int cnt_parse_quotes(const char *val, char *out, size_t cap)`
- `lang_quotes` (function) `src/css_counter.c:494` `static const char *lang_quotes(const char *lang, size_t len)`
- `cnt_quotes` (function) `src/css_counter.c:505` `void cnt_quotes(cnt_state *s, const char *quotes, const char *lang, size_t lang_len)`
- `sk_quote` (function) `src/css_counter.c:515` `static void sk_quote(sink *k, const cnt_state *s, int depth, int closing)` -- } return "l" Q_D Q_S; } void cnt_quotes(cnt_state *s, const char *quotes, const char *lang, size_t lang_len) { if (s...
- `cnt_resolve` (function) `src/css_counter.c:527` `size_t cnt_resolve(cnt_state *s, const char *marker, cnt_attr_fn attr, void *ctx,
               ...`

## src/css_dispatch.c
Depends on: `src/css_internal.h`
- `emit_scroll_side` (function) `src/css_dispatch.c:41` `static int emit_scroll_side(css_decl *dst, int cap, int slot, const char *v, int padding)` -- One scroll-margin/-padding side (spec/scroll_req.md 3).
- `written` (function) `src/css_dispatch.c:49` `* sides must parse or nothing is written (a shorthand is atomic). */
static int expand_scroll_box...`
- `last_comma_item` (function) `src/css_dispatch.c:84` `static const char *last_comma_item(const char *v)` -- if (a <= 0) return 0; int b = emit_scroll_side(dst + a, cap - a, sb, bottom, padding); if (b <= 0) return 0; if...
- `final_layer_color` (function) `src/css_dispatch.c:103` `static void final_layer_color(const char *whole, css_decl *dst, int n,
                          ...` -- background-color belongs to the FINAL layer of the shorthand (Backgrounds 3 section 3.10), while * the image painted...
- `interpret_prop_dispatch` (function) `src/css_dispatch.c:116` `static int interpret_prop_dispatch(const char *prop, const char *val, css_decl *dst, int cap,
   ...`
- `slots` (function) `src/css_dispatch.c:306` `* expand to several slots (border / box-shadow / outline / flex). */ if (strcmp(prop, "top") == 0) return...`
- `sentinel` (function) `src/css_dispatch.c:449` `* cascade carries as the currentColor sentinel (in `color` the two are the * same thing);`
- `here` (function) `src/css_dispatch.c:662` `* servers have no form here (fail closed). */ int o = csel_ci_eq(val, "none") ? CSS_SVG_PAINT_NONE : interp_color(val);`
- `wide_claim` (function) `src/css_dispatch.c:843` `static int wide_claim(const char *prop, css_decl *dst, int cap,
                      char (*urlt...` -- SHORTHAND it applies to every longhand the shorthand expands to.
- `settle_wide` (function) `src/css_dispatch.c:884` `static void settle_wide(const char *val, css_decl *d, int n)` -- `background-color: initial|unset` is transparent and `border: initial|unset` is no border, not the face a control...
- `interpret_prop_value` (function) `src/css_dispatch.c:909` `static int interpret_prop_value(const char *prop, const char *val, css_decl *dst, int cap,
      ...` -- The two value-level rules that hold for EVERY property, applied once around the dispatch so no per-property branch...
- `drop_copy_text` (function) `src/css_dispatch.c:944` `static void drop_copy_text(char *dst, size_t cap, const char *src)` -- Copies hostile CSS text into a fixed report buffer: bounded, NUL-terminated, truncated with a visible "..." marker...
- `drop_record` (function) `src/css_dispatch.c:963` `void drop_record(css_drop_log *log, const char *prop, const char *val, int cause)` -- Records one dropped declaration, coalescing by (property, cause).
- `raw_add` (function) `src/css_dispatch.c:989` `int raw_add(css_sheet *sh, const char *a, size_t al, const char *b, size_t bl)` -- Interprets one declaration span s[0,n) into dst (up to cap).
- `url` (function) `src/css_dispatch.c:1012` `* Strings and unquoted url()s are copied as they are. */
static size_t space_tokens(const char *v...`
- `interpret_prop` (function) `src/css_dispatch.c:1054` `int interpret_prop(const char *prop, const char *val, css_decl *dst, int cap,
                   ...`

## src/css_expand.c
Depends on: `src/css_internal.h`
- `interp_bwidth1` (function) `src/css_expand.c:21` `int interp_bwidth1(const char *v)`
- `emit_radius_corner` (function) `src/css_expand.c:49` `int emit_radius_corner(css_decl *dst, int cap, int slot, const char *val)` -- One corner longhand (border-top-left-radius and friends).
- `interp_bw_tok` (function) `src/css_expand.c:57` `int interp_bw_tok(const char *t, int *o)` -- One corner longhand (border-top-left-radius and friends).
- `interp_bs_tok` (function) `src/css_expand.c:58` `int interp_bs_tok(const char *t, int *o)`
- `interp_border_color` (function) `src/css_expand.c:61` `int interp_border_color(const char *v)` -- A border color keeps its alpha as transparency in bits 24..30 (cv_parse_color_t7), the * encoding box-shadow already...
- `interp_bc_tok` (function) `src/css_expand.c:62` `int interp_bc_tok(const char *t, int *o)`
- `interp_outline_style` (function) `src/css_expand.c:129` `int interp_outline_style(const char *v)` -- `outline-style: auto` (CSS UI 4 section 3.3) is the UA focus ring.
- `expand_outline` (function) `src/css_expand.c:134` `int expand_outline(const char *val, css_decl *dst, int cap)`
- `interp_column_count` (function) `src/css_expand.c:160` `int interp_column_count(const char *v)` -- `column-count`: a positive <integer>, or `auto`.
- `interp_column_width` (function) `src/css_expand.c:172` `int interp_column_width(const char *v)` -- layout, for the same reason CSS_LEN_MAX lives on the emitter: it is an * anti-DoS policy of the box model, not a...
- `expand_columns` (function) `src/css_expand.c:183` `int expand_columns(const char *val, css_decl *dst, int cap)` -- `columns` shorthand: <'column-width'> || <'column-count'> in either order, one or two tokens.
- `expand_flex_flow` (function) `src/css_expand.c:214` `int expand_flex_flow(const char *val, css_decl *dst, int cap)` -- `flex-flow` shorthand: the direction and the wrap keyword in either order, one or two tokens.
- `expand_column_rule` (function) `src/css_expand.c:236` `int expand_column_rule(const char *val, css_decl *dst, int cap)` -- `column-rule` shorthand: same <line-width> || <line-style> || <color> grammar * as `border`/`outline`, so it reuses...
- `interp_filter_pct` (function) `src/css_expand.c:248` `static int interp_filter_pct(const char *s)` -- Parse a percentage (or 0..1 float) from inside a filter function's parens. * Returns 0..100 (clamped), -1 on error.
- `interp_filter_deg` (function) `src/css_expand.c:262` `static int interp_filter_deg(const char *s)` -- Parse a degrees value (e.g. "45deg") from inside a filter function's parens.
- `filter_paren_body` (function) `src/css_expand.c:277` `static const char *filter_paren_body(char *tok, const char *fn, size_t fnlen)` -- Helper: extract content inside filter(...) parens.
- `comma_item_len` (function) `src/css_expand.c:288` `size_t comma_item_len(const char *val)` -- Helper: extract content inside filter(...) parens.
- `first_comma_item` (function) `src/css_expand.c:307` `void first_comma_item(const char *val, char *buf, size_t cap)` -- Copies the first top-level comma item of val into buf, trimmed of surrounding blanks. v1 represents a single...
- `order` (function) `src/css_expand.c:372` `* declaration order (dx, dy, optional blur >= 0);`
- `blur` (function) `src/css_expand.c:407` `* The painter consumes only blur(Npx), but ONE value owns the slot, as with `filter`: * `none` or a valid list...`
- `expand_backdrop_filter` (function) `src/css_expand.c:412` `int expand_backdrop_filter(const char *val, css_decl *dst, int cap)` -- backdrop-filter / -webkit-backdrop-filter (glassmorphism v1; spec/compositor.md).
- `axis` (function) `src/css_expand.c:458` `* bare center displaces it to the free axis (`center right` = x:right, y:center).
 * Any other co...`
- `expand_bg_size` (function) `src/css_expand.c:574` `int expand_bg_size(const char *val, css_decl *dst, int cap)` -- background-size (CSS Backgrounds 3 section 3.9): either a keyword (cover/contain) or one-to-two...
- `emit_content` (function) `src/css_expand.c:614` `static int emit_content(css_decl *dst, int cap, const char *str,
                        char (*c...` -- h = (n == 2) ? comp_px[1] : CSS_LEN_AUTO; hp = (n == 2) ? comp_pm[1] : 0; /* The bare keyword keeps its own code; an...
- `expand_content_attr` (function) `src/css_expand.c:626` `static int expand_content_attr(const char *val, css_decl *dst, int cap,
                         ...` -- /* R8: emit a content string into the pool, storing its index in ival (-1 = none). static int emit_content(css_decl...
- `cap` (function) `src/css_expand.c:681` `* string past the cap (emit_content): a conforming declaration must not * count as a discard just because an icon...`
- `expand_counter_decls` (function) `src/css_expand.c:712` `int expand_counter_decls(const char *prop, const char *val, css_decl *dst, int cap,
             ...` -- counter-reset / counter-increment / counter-set: validated here (hostile text), stored VERBATIM in the content pool...
- `content_string_end` (function) `src/css_expand.c:730` `static const char *content_string_end(const char *p)` -- int inc = (prop[8] == 'i');   /* counter-increment int set = (prop[8] == 's');   /* counter-set cnt_decl...
- `content_drop_alt` (function) `src/css_expand.c:740` `static void content_drop_alt(char *v)` -- Cuts the alternative text off a `content` value (CSS Content 3 section 1.2, `" >>" / "next"`): * it is for assistive...
- `expand_content` (function) `src/css_expand.c:759` `int expand_content(const char *decl, css_decl *dst, int cap,
                          char (*con...` -- R8: content property.
- `empty` (function) `src/css_expand.c:768` `* the slot with an explicit empty (ival -1) instead of dropping, or a * lower-priority string would leak through and...`
- `expand_grid_areas` (function) `src/css_expand.c:821` `int expand_grid_areas(const char *val, css_decl *dst, int cap,
                             char ...` -- grid-template-areas (CSS Grid 1 7.3): the value is a list of quoted strings, one per grid row.
- `expand_grid_area_lines` (function) `src/css_expand.c:848` `static int expand_grid_area_lines(const char *val, css_decl *dst, int cap)` -- grid-area on an ITEM.
- `expand_grid_line` (function) `src/css_expand.c:880` `int expand_grid_line(const char *val, css_decl *dst, int cap, int p_start, int p_end)` -- /* 8.4: an omitted side repeats the name across from it. for (int k = given; k < 4; ++k) { int from = (k == 3) ?...
- `expand_grid_area` (function) `src/css_expand.c:889` `int expand_grid_area(const char *val, css_decl *dst, int cap)`
- `expand_grid_names` (function) `src/css_expand.c:916` `int expand_grid_names(const char *val, css_decl *dst, int cap, int n, int slot,
                 ...` -- The line names of a track list ride the content pool as the text of the list, one more declaration after its tracks...
- `expand_grid_template` (function) `src/css_expand.c:945` `int expand_grid_template(const char *val, css_decl *dst, int cap,
                               ...` -- grid-template: <rows> / <columns>            e.g.

## src/css_expand_fx.c
Depends on: `include/clip_shape.h`, `src/css_internal.h`
- `box_shadow_layer` (function) `src/css_expand_fx.c:15` `static int box_shadow_layer(const char *val, size_t len, int out[6])` -- One box-shadow layer: up to four lengths in order dx, dy, blur, spread, an optional color, and an optional `inset`...
- `declaration` (function) `src/css_expand_fx.c:51` `* invalid layer drops the whole declaration (fail closed). `none` is an explicit
 * no-shadow. ur...`
- `interp_flex_factor` (function) `src/css_expand_fx.c:93` `int interp_flex_factor(const char *v)` -- flex-grow / flex-shrink: a non-negative number stored x100 (0.5 -> 50), clamped to * [0, CSS_FLEX_FACTOR_MAX].
- `interp_flex_basis` (function) `src/css_expand_fx.c:103` `int interp_flex_basis(const char *v, int *out)` -- flex-basis: `auto`/`content` -> CSS_LEN_AUTO; a non-negative length -> px; a percentage as per-mille encoded...
- `column` (function) `src/css_expand_fx.c:116` `* column (`flex: 1 1 0%`);`
- `expand_flex` (function) `src/css_expand_fx.c:137` `int expand_flex(const char *val, css_decl *dst, int cap)` -- flex shorthand -> the three contiguous P_FLEX_GROW/SHRINK/BASIS slots.
- `interp_align_kw` (function) `src/css_expand_fx.c:182` `int interp_align_kw(const char *v, int allow_auto, int allow_dist)` -- align-items / align-self / align-content / justify-items keyword. allow_auto is for * align-self; allow_dist...
- `interp_flex_direction` (function) `src/css_expand_fx.c:206` `int interp_flex_direction(const char *v)`
- `interp_box_orient` (function) `src/css_expand_fx.c:224` `int interp_box_orient(const char *v)` -- 2009 flexbox `box-orient` axis names onto `css_flex_direction`.
- `interp_flex_line_pack` (function) `src/css_expand_fx.c:251` `int interp_flex_line_pack(const char *v)` -- `flex-line-pack` (2012 align-content): the `flex-pack` vocabulary plus `stretch`, mapped onto the css_align_kw slots...
- `interp_flex_wrap` (function) `src/css_expand_fx.c:261` `int interp_flex_wrap(const char *v)`
- `interp_grid_flow` (function) `src/css_expand_fx.c:269` `int interp_grid_flow(const char *v)` -- if (csel_ci_eq(v, "justify")) return CSS_AK_SPACE_BETWEEN; if (csel_ci_eq(v, "distribute")) return...
- `copy_trim` (function) `src/css_expand_fx.c:287` `size_t copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)` -- Copies s[a,b) into dst (bounded, NUL-terminated), trimming ASCII whitespace from * both ends.
- `strip_important` (function) `src/css_expand_fx.c:306` `int strip_important(char *val)` -- Strips a trailing "!important" (case-insensitive, with optional whitespace before '!' and between '!' and the...
- `var` (function) `src/css_expand_fx.c:331` `* cvr_resolve then substitutes var() references when a declaration's value is
 * interpreted (par...`
- `has_double_dash` (function) `src/css_expand_fx.c:353` `int has_double_dash(const char *p, size_t n)` -- True when the caller's root matcher (css_media.scope_match) says the selector s[a,b) matches the document's <html>...
- `subject_may_be_root` (function) `src/css_expand_fx.c:362` `static int subject_may_be_root(const char *s, size_t a, size_t b, const char *root_scope)`
- `selector_matches_root` (function) `src/css_expand_fx.c:410` `int selector_matches_root(const char *s, size_t a, size_t b, const css_media *m,
                ...`
- `tr_mul` (function) `src/css_expand_fx.c:531` `void tr_mul(double out[6], const double l[6], const double r[6])` -- Right-multiply 2D affine matrices: out = l * r (r applies first).
- `matrix` (function) `src/css_expand_fx.c:544` `* * Contract: the matrix() branch's math, shared so the single-function and * list paths cannot disagree. Skew lands...`
- `tr_decompose` (function) `src/css_expand_fx.c:551` `int tr_decompose(const double m[6], int *tx, int *ty, int *rot,
                        int *sx, ...` -- QR-decompose an affine matrix into whole px/percent/degree slots.
- `parse_numlist` (function) `src/css_expand_fx.c:574` `static int parse_numlist(const char *p, size_t argn, double *m6, int count)` -- Parse matrix(a,b,c,d,e,f): six comma-separated unitless numbers.
- `parse_matrix6` (function) `src/css_expand_fx.c:597` `static int parse_matrix6(const char *p, size_t argn, double m6[6])`
- `split_top_args` (function) `src/css_expand_fx.c:610` `static int split_top_args(const char *s, size_t n, size_t *starts, size_t *stops,
               ...` -- Split a top-level comma list honouring paren depth.
- `LIST` (function) `src/css_expand_fx.c:633` `* transform FUNCTION LIST (CSS Transforms 1 3). * * Contract: space-separated functions apply in order and compose...`
- `translate3d` (function) `src/css_expand_fx.c:640` `* translate3d()/translateZ() flatten to their 2D projection (a 2D engine
 * renders z as nothing,...`
- `font_part` (function) `src/css_expand_fx.c:979` `static void font_part(css_decl *d, const char *v)` -- } if (spec & SPEC_ROT) { dst[n].prop = P_TRANSFORM_ROTATE; dst[n].ival = rot; ++n; } if (spec & SPEC_SX) {...
- `translateX` (function) `src/css_expand_fx.c:985` `* translateX()/translateY() offsets in px via interp_len (allow_auto=0 -- %, * viewport units and bare non-calc...`
- `parse_angle_deg` (function) `src/css_expand_fx.c:989` `* parse_angle_deg (any of deg/grad/rad/turn, fractional allowed, rounded to * whole degrees);`
- `expand_transform_list` (function) `src/css_expand_fx.c:992` `* LISTS compose in order through expand_transform_list (CSS Transforms 1 3);`
- `translateZ` (function) `src/css_expand_fx.c:994` `* translateZ(), rotateX(0) and rotateY(0) emit the identity (with the stacking * context Firefox builds);`
- `function` (function) `src/css_expand_fx.c:996` `* transform function (perspective/rotate3d/...), or unparseable syntax,
 * rejects the WHOLE decl...`
- `origin_component` (function) `src/css_expand_fx.c:1184` `static int origin_component(const char *tok, int axis, int *out)` -- One transform-origin component: keyword (axis-checked), a percent, or a bare zero. axis: 0 = x (left/right valid), 1...
- `expand_transform_origin` (function) `src/css_expand_fx.c:1210` `int expand_transform_origin(const char *val, css_decl *dst, int cap)` -- transform-origin (M1.2c): 1-2 values; keywords and percents only (px lengths fail closed -- the parser has no box...
- `expand_gap` (function) `src/css_expand_fx.c:1242` `int expand_gap(const char *val, css_decl *dst, int cap)` -- gap / grid-gap (2026-07-10): one value keeps the pre-existing semantics (both axes; row-gap stays unset and falls...
- `shorthand` (function) `src/css_expand_fx.c:1266` `* An uninterpretable token drops the whole shorthand (fail closed). */
int expand_place(const cha...`
- `property` (function) `src/css_expand_fx.c:1301` `* error drops the whole property (fail closed). */
int expand_clip(const char *val, css_decl *dst...`
- `edges` (function) `src/css_expand_fx.c:1343` `* clip edges (cb_clip_inset);`
- `expand_clip_path` (function) `src/css_expand_fx.c:1344` `int expand_clip_path(const char *val, css_decl *dst, int cap,
                     char (*urltab)...` -- clip-path (CSS Masking 1 3).
- `font_list_alias` (function) `src/css_expand_fx.c:1388` `void font_list_alias(const css_sheet *sheet, const char *ls, char *out, size_t cap)` -- Copies the normalized family list `ls` into out, replacing every name that matches a local()-only @font-face of the...
- `font_list_norm` (function) `src/css_expand_fx.c:1422` `static int font_list_norm(const char *val, char *out, size_t cap)`
- `writing` (function) `src/css_expand_fx.c:1466` `* Wide keywords claim BOTH slots without writing (inheritance then flows, as
 * the tail does for...`
- `shorthand` (function) `src/css_expand_fx.c:1509` `* generic bucket keeps the rest of the shorthand (same net effect as the
 * font-family longhand ...`

## src/css_gradient.c
Depends on: `include/css_color.h`, `include/css_decl.h`, `include/css_gradient.h`, `include/css_length.h`, `include/css_select.h`, `include/css_values.h`
- `cg_parse_num` (function) `src/css_gradient.c:13` `static int cg_parse_num(const char *s, double *out, const char **endp)`
- `cg_wide_keyword` (function) `src/css_gradient.c:18` `static int cg_wide_keyword(const char *v)`
- `gradient` (function) `src/css_gradient.c:28` `* or fewer than 2 stops drop the gradient (and, for the `background` shorthand,
 * the whole decl...`
- `find_gradient_call` (function) `src/css_gradient.c:77` `static int find_gradient_call(const char *v, const char *fn, size_t *start,
                     ...` -- Locates a gradient function call `fn` (e.g. "linear-gradient(") in v (case-insensitive; an occurrence that is the...
- `angle_turn` (function) `src/css_gradient.c:107` `static int angle_turn(const char *p, double *turn, const char **end)` -- while (j < n && depth > 0) { if (v[j] == '(') ++depth; else if (v[j] == ')') --depth; ++j; } if (depth != 0) return...
- `conic_prelude` (function) `src/css_gradient.c:128` `static int conic_prelude(const char *seg, int *angle, cg_radial *at)` -- conic-gradient prelude: `from <angle>`, optionally followed by `at <pos>` (into *at), or `at <pos>` alone.
- `sRGB` (function) `src/css_gradient.c:174` `* sRGB (spec/css_gradient.md §3b). */
static int strip_interp(char *seg)`
- `grad_stop_pos` (function) `src/css_gradient.c:230` `static int grad_stop_pos(const char *pp, int conic, const char **endp)` -- One stop position after a color: `N%` -> 0-1000 (x10); conic also accepts `Ndeg` -> the same 0-1000 turn fraction...
- `settle_positions` (function) `src/css_gradient.c:254` `static void settle_positions(int *pos, int n)` -- The stops without a position spread evenly between their neighbours that have one, and none goes back * (CSS Images...
- `CSS_GRAD_STOPS_MAX` (function) `src/css_gradient.c:282` `* CSS_GRAD_STOPS_MAX (stops past the cap are kept out unvalidated), or 0 when
 * the gradient fai...`
- `emit_gradient` (function) `src/css_gradient.c:394` `static int emit_gradient(css_decl *dst, int cap, int angle, int nstops,
                         ...` -- Emits the gradient decl group. nstops == 0 emits only the explicit reset * (P_BG_GRAD_N = 0), which is how a...
- `find_radial_gradient` (function) `src/css_gradient.c:470` `static int find_radial_gradient(const char *v, size_t *start, size_t *end,
                      ...` -- R5c: detects radial-gradient(circle at center, color1, color2).
- `cg_first_url` (function) `src/css_gradient.c:508` `int cg_first_url(const char *val, char *out, size_t outcap)`
- `emit_radial_geom` (function) `src/css_gradient.c:515` `static int emit_radial_geom(css_decl *dst, int cap, const cg_radial *r)` -- } memcpy(urltab[*nurl], url, strlen(url) + 1); dst[0].ival = (int)*nurl; ++*nurl; return 1; } int cg_first_url(const...
- `pool` (function) `src/css_gradient.c:528` `* pool (gradient explicitly reset);`
- `downstream` (function) `src/css_gradient.c:532` `* happens downstream (render_doc.c), gated by caps.images like an <img>. */
int cg_expand_bg_imag...`
- `declaration` (function) `src/css_gradient.c:578` `* declaration (fail closed);`
- `bg_layer_tokens_ok` (function) `src/css_gradient.c:585` `static int bg_layer_tokens_ok(const char *s)` -- True iff every token of s (split on whitespace, '/' and ',') is a valid non-colour component of a background layer...
- `cg_expand_background` (function) `src/css_gradient.c:625` `int cg_expand_background(const char *val, css_decl *dst, int cap,
                             ch...`
- `rad_ieq` (function) `src/css_gradient.c:713` `static int rad_ieq(const char *a, const char *b)`
- `rad_len` (function) `src/css_gradient.c:721` `static int rad_len(const char *tok, int *enc)` -- One <length-percentage> token (`12px`, `40%`, `0`) -> the cg_radial encoding; 1 = ok.
- `rad_pos_len` (function) `src/css_gradient.c:743` `static int rad_pos_len(const char *tok, int *enc)` -- if (pm > (double)CG_RAD_PM_MAX) return 0; enc = (int)pm; return 1; } if (*e == '\0' && v == 0.0) { *enc = 0; return...
- `rad_is_len_start` (function) `src/css_gradient.c:751` `static int rad_is_len_start(const char *t)`
- `rad_pos_kw` (function) `src/css_gradient.c:756` `static int rad_pos_kw(const char *t, int *axis)` -- /* As rad_len, for a position: it may be negative, before the box. static int rad_pos_len(const char *tok, int *enc)...
- `rad_parse_position` (function) `src/css_gradient.c:765` `static int rad_parse_position(char (*tok)[CSS_VAL_TOK_MAX], int n, int *cx, int *cy)`
- `cg_parse_radial_prelude` (function) `src/css_gradient.c:794` `int cg_parse_radial_prelude(const char *seg, cg_radial *out)`
- `cg_radial_len_px` (function) `src/css_gradient.c:870` `double cg_radial_len_px(int enc, double dim)`
- `cg_dmin` (function) `src/css_gradient.c:881` `static double cg_dmin(double a, double b)`
- `cg_dmax` (function) `src/css_gradient.c:882` `static double cg_dmax(double a, double b)`
- `cg_radial_geometry` (function) `src/css_gradient.c:884` `void cg_radial_geometry(const cg_radial *r, double w, double h,
                        double *c...`
- `cg_parse_linear` (function) `src/css_gradient.c:921` `int cg_parse_linear(const char *fn, int *angle, int colors[CSS_GRAD_STOPS_MAX], int positions[CSS...`

## src/css_has.c
Depends on: `include/css_chain.h`, `include/css_select.h`
- `covers` (function) `src/css_has.c:18` `static int covers(node_ref e, const void *el)` -- reads Lexbor nodes.
- `cch_state_bits` (function) `src/css_has.c:24` `unsigned cch_state_bits(const cch_state *s, const void *dom_node)`
- `csel_node_state` (function) `src/css_has.c:35` `unsigned csel_node_state(const void *dom_node)`
- `is_element` (function) `src/css_has.c:41` `static int is_element(node_ref n)`
- `sibling` (function) `src/css_has.c:43` `static node_ref sibling(node_ref n, int forward)`
- `kept_attr` (function) `src/css_has.c:49` `static const char *kept_attr(lxb_dom_attr_t *a, size_t *len)` -- unsigned csel_node_state(const void *dom_node) { node_ref e = (node_ref)dom_node; if (e == NULL || e->owner_document...
- `attr` (function) `src/css_has.c:56` `static const char *attr(node_ref n, const char *name, size_t *len)`
- `local_name` (function) `src/css_has.c:62` `static const char *local_name(node_ref n, size_t *len)`
- `is_edge` (function) `src/css_has.c:67` `static int is_edge(node_ref n, int forward, int of_type)` -- return v != NULL ?
- `name_is` (function) `src/css_has.c:73` `static int name_is(node_ref n, const char *const *names)`
- `node_pseudo` (function) `src/css_has.c:81` `static int node_pseudo(int kind, node_ref n)`
- `has_class` (function) `src/css_has.c:124` `static int has_class(const char *list, size_t len, const char *cls)`
- `compound_ok` (function) `src/css_has.c:138` `static int compound_ok(const css_sel *sel, const css_sub_sel *sub, node_ref n, int *budget)` -- static int has_class(const char *list, size_t len, const char *cls) { size_t i = 0; while (i < len) { while (i < len...
- `nested_ok` (function) `src/css_has.c:166` `static int nested_ok(const css_sel *sel, int idx, node_ref n, int *budget)` -- if (v == NULL || !has_class(v, l, cls)) return 0; } for (int i = 0; i < sub->nattrs; ++i) if...
- `chain_ok` (function) `src/css_has.c:179` `static int chain_ok(const css_sel *sel, int idx, node_ref n, node_ref anchor, int *budget)` -- n matches compound idx of an argument and, leftwards, the rest of it, down to the anchor: the * element :has() is on.
- `next_in` (function) `src/css_has.c:199` `static node_ref next_in(node_ref n, node_ref top, int descend)` -- if (sub->has_left && idx + 1 >= sel->nsubs) return 0; for (node_ref m = up ? n->parent : sibling(n, 0); m != NULL; m...
- `subtree_has` (function) `src/css_has.c:205` `static int subtree_has(const css_sel *sel, int idx, node_ref top, node_ref anchor, int deep, int ...`
- `csel_has_matches` (function) `src/css_has.c:213` `int csel_has_matches(const css_sel *sel, const css_pseudo_match *pm, const void *dom_node)`

## src/css_import.c
Depends on: `include/css_import.h`
- `is_ws` (function) `src/css_import.c:8` `static int is_ws(char c)`
- `lower` (function) `src/css_import.c:10` `static char lower(char c)`
- `kw_at` (function) `src/css_import.c:13` `static int kw_at(const char *s, size_t i, size_t e, const char *kw)` -- css_import -- @import prelude reader (spec/css_import.md).
- `is_ident_char` (function) `src/css_import.c:21` `static int is_ident_char(char c)`
- `skip_ws` (function) `src/css_import.c:27` `static size_t skip_ws(const char *s, size_t i, size_t e)` -- static int kw_at(const char *s, size_t i, size_t e, const char *kw) { size_t n = strlen(kw); if (e - i < n) return...
- `copy_trim` (function) `src/css_import.c:53` `static int copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)` -- Past the string that opens at s[i] (a quote), or (size_t)-1 when it does not * terminate before e or a newline (a...
- `read_string` (function) `src/css_import.c:64` `static size_t read_string(const char *s, size_t a, size_t e, char *dst, size_t cap)` -- Copies the body of the string opening at s[a] (quotes stripped, escapes kept * verbatim except an escaped quote).
- `match_paren` (function) `src/css_import.c:79` `static size_t match_paren(const char *s, size_t i, size_t e)` -- size_t end = skip_string(s, a, e); if (end == (size_t)-1) return end; size_t n = 0; for (size_t j = a + 1; j + 1 <...
- `parse_prelude` (function) `src/css_import.c:97` `static int parse_prelude(const char *s, size_t a, size_t b, ci_import *im)` -- Parses one import prelude s[a, b) (after "@import", before ';') into im. * Returns 0, or -1 when the import is...
- `ci_scan` (function) `src/css_import.c:156` `size_t ci_scan(const char *css, size_t len, ci_import *out, size_t cap)`
- `ci_wrap` (function) `src/css_import.c:194` `int ci_wrap(const ci_import *im, char *open, size_t ocap, char *close, size_t ccap)`
- `ci_link_media` (function) `src/css_import.c:220` `int ci_link_media(const char *m, size_t len, char *out, size_t cap)`
- `ci_balanced` (function) `src/css_import.c:251` `int ci_balanced(const char *css, size_t len)`
- `ci_repair_braces` (function) `src/css_import.c:274` `int ci_repair_braces(char *css, size_t len, size_t *missing)`
- `is_ident_ch` (function) `src/css_import.c:299` `static int is_ident_ch(char c)`
- `has_scheme` (function) `src/css_import.c:306` `static int has_scheme(const char *r)` -- else --depth; } } missing = depth; return 0; } static int is_ident_ch(char c) { unsigned char u = (unsigned char)c...
- `url_arg` (function) `src/css_import.c:322` `static int url_arg(const char *s, size_t a, size_t e, char *ref, size_t cap, size_t *end)` -- Reads the argument of the url( whose '(' ends at s[a-1]: the raw reference into ref and the index past ')' into...
- `abs_ok` (function) `src/css_import.c:353` `static int abs_ok(const char *u)`
- `ci_rebase_urls` (function) `src/css_import.c:359` `int ci_rebase_urls(const char *css, size_t len, const char *base,
                   ci_resolve_f...`

## src/css_index.c
Depends on: `include/css_index.h`
- `key_of` (function) `src/css_index.c:11` `static uint64_t key_of(int kind, const char *s, size_t n, int lower)` -- FNV-1a over the kind byte then the name; the tag is hashed lowercased because * compound_matches compares it with...
- `key_of_token` (function) `src/css_index.c:26` `static uint64_t key_of_token(int kind, const char *tok)` -- An element token in the canonical form csel_ident_eq compares against: as-is * when it fits CSS_TOK_MAX, folded...
- `entry_cmp` (function) `src/css_index.c:34` `static int entry_cmp(const void *a, const void *b)`
- `cix_free` (function) `src/css_index.c:40` `void cix_free(cix_index *idx)`
- `build` (function) `src/css_index.c:47` `static void build(const css_sel *arr, css_sel *const *ptrs, size_t n, cix_index *idx)`
- `lower_bound` (function) `src/css_index.c:84` `static size_t lower_bound(const cix_index *idx, uint64_t k)` -- e.key = key_of(KEY_TAG, c->tag, strlen(c->tag), 1); else { uni[nu++] = e; continue; } keyed[nk++] = e; }...
- `rejected` (function) `src/css_index.c:102` `static int rejected(const cix_entry *e, const css_element *el)` -- One sorted run of entries: the universal list, or the bucket of one key (entries with equal * keys are stored in...
- `skip_rejected` (function) `src/css_index.c:108` `static void skip_rejected(cix_run *r, const css_element *el)`
- `add_bucket` (function) `src/css_index.c:112` `static void add_bucket(const cix_index *idx, uint64_t k, cix_run *runs, size_t *nr)`
- `push` (function) `src/css_index.c:120` `static int push(uint32_t **buf, size_t *cap, size_t *n, uint32_t v)`
- `cix_candidates` (function) `src/css_index.c:135` `size_t cix_candidates(const cix_index *idx, const css_element *el,
                      uint32_t...` -- Candidates in ascending selector order without duplicates: a k-way merge of the (already * sorted) universal list...
- `cix_build` (function) `src/css_index.c:174` `void cix_build(const css_sel *sels, size_t n, cix_index *idx)`
- `cix_build_ptrs` (function) `src/css_index.c:176` `void cix_build_ptrs(css_sel *const *sels, size_t n, cix_index *idx)`


Next: [API_p18.md](API_p18.md)
