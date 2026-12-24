# API (page 16 of 28)
Previous: [API_p15.md](API_p15.md)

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
- `css_ua_heading_em` (function) `src/css_rebase.c:1026` `double css_ua_heading_em(int level)`
- `css_computed_font_size_for_tag` (function) `src/css_rebase.c:1031` `double css_computed_font_size_for_tag(const css_style *o, double inherited_px, const char *tag)`
- `computed_font_size` (function) `src/css_rebase.c:1039` `double computed_font_size(const css_style *o, const css_element *el)`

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
- `between` (function) `src/css_select.c:414` `* between ( and ) is split on commas (not inside [] or ());`
- `simple_pseudo_kind` (function) `src/css_select.c:480` `static int simple_pseudo_kind(const char *nm)` -- The PSEUDO_* kind of an argument-less pseudo-class usable inside a * sub-selector, or -1.
- `csel_sub_class` (function) `src/css_select.c:503` `int csel_sub_class(const css_sub_sel *sub, int k, char *out)` -- Parses one SIMPLE sub-selector span s[a,b) for :not()/:is()/:where(): only tag name, .class, #id, or [attr] (no...
- `sub_add_class` (function) `src/css_select.c:514` `static int sub_add_class(css_sub_sel *sub, const char *name)` -- tag name, .class, #id, or [attr] (no pseudo-classes, no combinators).
- `parse_sub_compound` (function) `src/css_select.c:523` `static int parse_sub_compound(const char *s, size_t a, size_t b, css_sub_sel *sub, sub_fn *fn)`
- `take_nested_list` (function) `src/css_select.c:591` `static int take_nested_list(const char *s, const sub_fn *fn, css_sel *sel)` -- Reads the argument list of the functional pseudo-class of slot fn->slot into the free slots. * Returns 0 when the...
- `last_arg_compound` (function) `src/css_select.c:618` `static size_t last_arg_compound(const char *s, size_t a, size_t b, int *comb, size_t *left_end)` -- The start of the LAST compound of s[a,b) (trimmed). *comb is the combinator on its left and * *left_end where what...
- `strict` (function) `src/css_select.c:647` `* Returns 0 only when strict (the :not() list) and the argument is unreadable or
 * the storage i...`
- `parse_compound` (function) `src/css_select.c:691` `static int parse_compound(const char *s, size_t a, size_t b, css_compound *cp,
                  ...` -- Parses one COMPOUND selector span s[a,b) (no combinators, no surrounding space) into *cp. sel holds the sub-selector...
- `selector` (function) `src/css_select.c:733` `* the whole selector (fail closed). A chain deeper than CSS_MAX_COMPOUNDS is
 * dropped. Whitespa...`
- `attr_bits` (function) `src/css_select.c:754` `static unsigned long long attr_bits(const char *name)` -- char folded[CSS_TOK_MAX]; if (len >= CSS_TOK_MAX) {            /* the same fold csel_ident_eq applies to long names...
- `csel_element_feature_bits` (function) `src/css_select.c:762` `unsigned long long csel_element_feature_bits(const css_element *e)`
- `csel_element_attr_bits` (function) `src/css_select.c:773` `unsigned long long csel_element_attr_bits(const css_element *e)`
- `sub_req` (function) `src/css_select.c:781` `static csel_req sub_req(const css_sub_sel *u)` -- for (size_t i = 0; i < e->nclasses; ++i) if (e->classes[i] != NULL && e->classes[i][0] != '\0') b |=...
- `compound_req` (function) `src/css_select.c:797` `static csel_req compound_req(const css_sel *sel, const css_compound *c)` -- What a compound requires of whatever element it is tested against: its tag, id, classes and attribute names; :root...
- `sub_slot_spec` (function) `src/css_select.c:843` `static int sub_slot_spec(const css_sub_sel *u)`
- `nested_spec` (function) `src/css_select.c:849` `static int nested_spec(const css_sel *sel, const css_sub_sel *u)` -- sel->attr_req = r.attr; } else if (above) { sel->anc_req |= r.feat; } above = above && (sel->comb[j] ==...
- `csel_parse_core` (function) `src/css_select.c:860` `static int csel_parse_core(const char *s, size_t a, size_t b, css_sel *sel)`
- `seven` (function) `src/css_select.c:866` `* pay for the other seven (a css_sel is ~12.8 KiB). */ memset(sel, 0, offsetof(css_sel, parts));`
- `csel_compact_size` (function) `src/css_select.c:952` `size_t csel_compact_size(int nparts)`
- `csel_compact_dup` (function) `src/css_select.c:958` `css_sel *csel_compact_dup(const css_sel *sel)`
- `csel_parse` (function) `src/css_select.c:967` `int csel_parse(const char *s, size_t a, size_t b, css_sel *sel)`
- `el_attr_value` (function) `src/css_select.c:976` `static const char *el_attr_value(const css_element *el, const char *name)` -- The value of element attribute `name` (case-insensitive name), or NULL if absent. * A present attribute with no...
- `ends_with` (function) `src/css_select.c:986` `static int ends_with(const char *v, const char *suf, int ci)` -- The value of element attribute `name` (case-insensitive name), or NULL if absent. * A present attribute with no...
- `has_word` (function) `src/css_select.c:994` `static int has_word(const char *v, const char *w, int ci)` -- True if `v` is a whitespace-separated list containing the word `w` (non-empty), * case-folded when ci (the `~=`...
- `attr_matches` (function) `src/css_select.c:1009` `static int attr_matches(const css_attr_match *am, const css_element *el)` -- size_t wl = strlen(w); if (wl == 0) return 0; const char *p = v; while (*p != '\0') { while (*p == ' ' || *p == '\t'...
- `csel_attr_value_ok` (function) `src/css_select.c:1013` `int csel_attr_value_ok(const css_attr_match *am, const char *v)`
- `nth_matches` (function) `src/css_select.c:1032` `static int nth_matches(int A, int B, int idx)` -- True if the 1-based index idx satisfies idx = A*m + B for some integer m >= 0. * idx <= 0 means "unknown sibling...
- `is_form_control` (function) `src/css_select.c:1041` `static int is_form_control(const char *tag)` -- True if the 1-based index idx satisfies idx = A*m + B for some integer m >= 0. * idx <= 0 means "unknown sibling...
- `pseudo_matches` (function) `src/css_select.c:1050` `static int pseudo_matches(const css_pseudo_match *pm, const css_element *el, const css_sel *sel, const char...` -- if (A > 0) return d >= 0 && d % A == 0; return d <= 0 && (-d) % (long)(-A) == 0; } /* Form controls for :enabled...
- `sub_sel_matches` (function) `src/css_select.c:1054` `static int sub_sel_matches(const css_sub_sel *sub, const css_element *el)`
- `sub_arg_matches` (function) `src/css_select.c:1080` `static int sub_arg_matches(const css_sel *sel, int idx, const css_element *el)` -- True if the argument whose subject is sel->subs[idx] matches el, its left compounds against * the ancestors.
- `compound_matches` (function) `src/css_select.c:1200` `static int compound_matches(const css_compound *c, const css_element *el,
                       ...` -- True if one compound matches one element (no ancestor context).
- `built` (function) `src/css_select.c:1235` `* chains the caller built (an element without parent/prev links never matches
 * through that com...`
- `pseudo_is_local` (function) `src/css_select.c:1281` `static int pseudo_is_local(int kind)` -- el = css_prev_element(el); return el != NULL && complex_matches(sel, k - 1, el, target_id, allow_pseudo_el, pk)...
- `csel_needs_structure` (function) `src/css_select.c:1294` `int csel_needs_structure(const css_sel *sel)`
- `csel_is_shadow_scoped` (function) `src/css_select.c:1317` `int csel_is_shadow_scoped(const css_sel *sel)`
- `csel_in_shadow` (function) `src/css_select.c:1325` `int csel_in_shadow(const css_element *el)`
- `pseudo_state` (function) `src/css_select.c:1331` `static unsigned pseudo_state(int kind)`
- `csel_state_hit` (function) `src/css_select.c:1355` `int csel_state_hit(const css_sel *sel, unsigned bits, const css_element *el)`
- `csel_matches` (function) `src/css_select.c:1375` `int csel_matches(const css_sel *sel, const css_element *el, const char *target_id,
              ...`
- `is_sel_ws` (function) `src/css_select.c:1385` `static int is_sel_ws(char c)`
- `compound_end` (function) `src/css_select.c:1389` `static size_t compound_end(const char *s, size_t i, size_t b)` -- End of the compound starting at i: the first whitespace or combinator at bracket and paren * depth 0, or b.
- `close_paren` (function) `src/css_select.c:1406` `static size_t close_paren(const char *s, size_t i, size_t b)` -- size_t esc = csel_escape_len(s, i, b); if (esc > 0) { i += esc; continue; } char c = s[i]; if (c == '[') ++br; else...
- `trim_span` (function) `src/css_select.c:1436` `static void trim_span(const char *s, size_t *x, size_t *y)`
- `type_len` (function) `src/css_select.c:1442` `static size_t type_len(const char *t, size_t n)` -- if (e >= y) break; i = e; while (i < y && (is_sel_ws(s[i]) || s[i] == '>' || s[i] == '+' || s[i] == '~')) ++i; q =...
- `sb_put` (function) `src/css_select.c:1460` `static void sb_put(sel_buf *w, const char *t, size_t n)`
- `arg_is_complex` (function) `src/css_select.c:1476` `static int arg_is_complex(const char *s, size_t x, size_t y)`
- `find_is_site` (function) `src/css_select.c:1485` `static int find_is_site(const char *s, size_t a, size_t b, is_site *st)` -- Finds, in the first compound of the trimmed s[a,b), an :is()/:where() with at least one * complex argument.
- `site_spec` (function) `src/css_select.c:1549` `static int site_spec(const char *s, size_t b, const is_site *st, int depth)` -- The specificity of the original selector: everything but the pseudo, plus (for :is) its * most specific argument.
- `text_spec` (function) `src/css_select.c:1590` `static int text_spec(const char *t, size_t n, int depth)` -- Specificity of a selector text as csel_parse sees it, or through its own :is() rewrite; * -1 when it is not a...
- `complex_alt` (function) `src/css_select.c:1610` `static int complex_alt(const char *s, size_t b, const is_site *st, size_t x, size_t y,
          ...` -- } else if (depth < 3) { csel_is_alt *alts = (csel_is_alt *)malloc(CSEL_IS_MAX_ALT * sizeof *alts); if (alts != NULL)...
- `push_alt` (function) `src/css_select.c:1636` `static size_t push_alt(const char *t, size_t n, int spec, csel_is_alt *out, size_t cap,
         ...`
- `expand_is_depth` (function) `src/css_select.c:1661` `static int expand_is_depth(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap,
     ...`
- `csel_expand_is` (function) `src/css_select.c:1741` `int csel_expand_is(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap,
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

## src/css_values.c
Depends on: `include/css.h`, `include/css_color.h`, `include/css_decl.h`, `include/css_length.h`, `include/css_select.h`, `include/css_values.h`
- `cv_parse_num` (function) `src/css_values.c:11` `static int cv_parse_num(const char *s, double *out, const char **endp)`
- `light_dark_arg` (function) `src/css_values.c:24` `static int light_dark_arg(const char *v, char *buf, size_t cap, const char **end)` -- light-dark(<light>, <dark>) (CSS Color 5 section 6) at v: copies the LIGHT argument, trimmed, into buf.
- `is_light_dark` (function) `src/css_values.c:47` `static int is_light_dark(const char *v)`
- `parse_color_depth` (function) `src/css_values.c:55` `static int parse_color_depth(const char *v, int depth)`
- `cv_parse_color` (function) `src/css_values.c:87` `int cv_parse_color(const char *v)`
- `cv_interp_color` (function) `src/css_values.c:92` `int cv_interp_color(const char *v)`
- `cv_color_ok` (function) `src/css_values.c:97` `int cv_color_ok(int c)`
- `mix_arg` (function) `src/css_values.c:106` `static int mix_arg(const char *s, size_t n, double *pct, double *alpha, int *rgb, int depth)` -- One color-mix() argument `[<pct>] <color> [<pct>]` in s[0,n): its percentage (-1 when * absent) and its alpha in...
- `mix_solve` (function) `src/css_values.c:155` `static int mix_solve(const char *v, int depth, int *rgb_out, double *alpha_out)` -- color-mix(in <space>, c1 [p1], c2 [p2]) (CSS Color 5 §2): percentages normalised to 100, a sum under 100 scales the...
- `mix_color` (function) `src/css_values.c:216` `static int mix_color(const char *v, int depth)`
- `mix_alpha` (function) `src/css_values.c:224` `static int mix_alpha(const char *v, int depth)`
- `cv_bg_alpha_of` (function) `src/css_values.c:244` `int cv_bg_alpha_of(const char *v)`
- `fn_close` (function) `src/css_values.c:250` `static const char *fn_close(const char *open)` -- { if (p > v && (csel_ident_ch(p[-1]))) return 0; size_t n = strlen(name); for (size_t k = 0; k < n; ++k) if...
- `alpha_of_depth` (function) `src/css_values.c:260` `static int alpha_of_depth(const char *v, int depth)`
- `cv_interp_bg` (function) `src/css_values.c:387` `int cv_interp_bg(const char *v)`
- `cv_parse_color_t7` (function) `src/css_values.c:432` `int cv_parse_color_t7(const char *v)`
- `cv_text_color` (function) `src/css_values.c:449` `int cv_text_color(const char *v)`
- `cv_filter_scale` (function) `src/css_values.c:458` `double cv_filter_scale(int pct)`

## src/css_vars.c
Depends on: `include/css_select.h`, `include/css_vars.h`
- `name_hash` (function) `src/css_vars.c:12` `static size_t name_hash(const char *s, size_t n)`
- `dup_n` (function) `src/css_vars.c:21` `static char *dup_n(const char *s, size_t n)`
- `find_slot` (function) `src/css_vars.c:32` `static size_t find_slot(const cvr_table *t, const char *name, size_t nlen)` -- Index into t->slot where name lives, or the empty slot where it would go. * Requires t->nslot > t->n (the index is...
- `grow` (function) `src/css_vars.c:45` `static int grow(cvr_table *t)` -- Requires t->nslot > t->n (the index is never full). static size_t find_slot(const cvr_table *t, const char *name...
- `cvr_set` (function) `src/css_vars.c:67` `int cvr_set(cvr_table *t, const char *name, size_t nlen, const char *value, size_t vlen)`
- `cvr_get` (function) `src/css_vars.c:94` `const char *cvr_get(const cvr_table *t, const char *name, size_t nlen)`
- `cvr_count` (function) `src/css_vars.c:100` `size_t cvr_count(const cvr_table *t)`
- `cvr_reset` (function) `src/css_vars.c:102` `void cvr_reset(cvr_table *t)`
- `cvr_free` (function) `src/css_vars.c:112` `void cvr_free(cvr_table *t)`
- `is_ws` (function) `src/css_vars.c:120` `static int is_ws(char c)`
- `without_important` (function) `src/css_vars.c:124` `static size_t without_important(const char *val, size_t n)` -- Length of val[0,n) once a trailing !important (optional blanks around the '!') * is removed, trailing blanks included.
- `cvr_collect_decls` (function) `src/css_vars.c:139` `void cvr_collect_decls(cvr_table *t, const char *s, size_t a, size_t b)`
- `wide_keyword` (function) `src/css_vars.c:168` `static int wide_keyword(const char *v)` -- A stored value that is a CSS-wide keyword (Cascade 5 §7.3), compared whole and case-insensitively: 1 = initial /...
- `scope_get` (function) `src/css_vars.c:179` `static const char *scope_get(const cvr_scope *sc, const char *name, size_t nlen)`
- `env_value` (function) `src/css_vars.c:204` `static const char *env_value(const char *name, size_t n)` -- The value an env() name resolves to on this device class (CSS Environment Variables 1): a desktop window has no...
- `keep_apart` (function) `src/css_vars.c:216` `static int keep_apart(char *out, size_t outcap, size_t *o, size_t at)` -- Where a substitution meets other text the tokens stay apart (CSS Variables 1 section 3): 12 next to px * is a number...
- `resolve_rec` (function) `src/css_vars.c:225` `static int resolve_rec(const char *val, size_t vlen, char *out, size_t outcap,
                  ...`
- `cvr_resolve` (function) `src/css_vars.c:317` `int cvr_resolve(const char *val, char *out, size_t outcap, const cvr_scope *sc)`
- `cvr_lookup` (function) `src/css_vars.c:326` `const char *cvr_lookup(const cvr_scope *sc, const char *name, size_t nlen)`

## src/data_refs.c
Depends on: `include/data_refs.h`
- `is_ws` (function) `src/data_refs.c:12` `static int is_ws(char c)`
- `lower` (function) `src/data_refs.c:13` `static int lower(char c)`
- `is_image_url` (function) `src/data_refs.c:15` `static int is_image_url(const char *s, size_t n)`
- `fnv` (function) `src/data_refs.c:21` `static uint64_t fnv(const char *s, size_t n, uint64_t h)`
- `dr_is_ref` (function) `src/data_refs.c:26` `int dr_is_ref(const char *s)`
- `dr_find` (function) `src/data_refs.c:28` `const char *dr_find(const dr_table *t, const char *ref)`
- `dr_add` (function) `src/data_refs.c:34` `const char *dr_add(dr_table *t, const char *url, size_t len)`
- `dr_clear` (function) `src/data_refs.c:62` `void dr_clear(dr_table *t)`
- `hex` (function) `src/data_refs.c:69` `static int hex(char c)`
- `escape` (function) `src/data_refs.c:76` `static size_t escape(const char *s, size_t i, size_t e, char *out, size_t *n)` -- Decodes the escape whose backslash is s[i] into out, never more bytes than it reads. * Index past it.
- `argument` (function) `src/data_refs.c:93` `static int argument(const char *s, size_t a, size_t e, char *buf, size_t *n, size_t *end)` -- Reads the url() argument that starts at s[a]: its unescaped content into buf (room for e - a) and * the index past...
- `ident_ch` (function) `src/data_refs.c:114` `static int ident_ch(char c)`
- `skip_token` (function) `src/data_refs.c:120` `static size_t skip_token(const char *s, size_t i, size_t e)` -- } if (q != '\0') ++j; while (j < e && is_ws(s[j])) ++j; if (j >= e || s[j] != ')') return -1; end = j + 1; return 0...
- `url_open` (function) `src/data_refs.c:134` `static size_t url_open(const char *s, size_t i, size_t e)` -- static size_t skip_token(const char *s, size_t i, size_t e) { if (s[i] == '/' && i + 1 < e && s[i + 1] == '*') { for...
- `may_hold` (function) `src/data_refs.c:141` `static int may_hold(const char *s, size_t n)` -- if (s[j] == '\\') { ++j; continue; } if (s[j] == s[i] || s[j] == '\n' || s[j] == '\r' || s[j] == '\f') return j + 1...
- `dr_lift` (function) `src/data_refs.c:147` `char *dr_lift(dr_table *t, const char *css, size_t len, size_t *outlen)`
- `dr_expand` (function) `src/data_refs.c:181` `int dr_expand(const dr_table *t, const char *text, char *out, size_t cap)`

## src/data_url.c
Depends on: `include/data_url.h`
- `lower` (function) `src/data_url.c:16` `static int lower(char c)`
- `ci_starts_with` (function) `src/data_url.c:20` `static int ci_starts_with(const char *s, const char *prefix)`
- `du_is_data_url` (function) `src/data_url.c:28` `int du_is_data_url(const char *url)`
- `du_base64_payload` (function) `src/data_url.c:32` `du_status du_base64_payload(const char *url, const char **payload, size_t *payload_len)`
- `du_shape_ok` (function) `src/data_url.c:59` `du_status du_shape_ok(const char *url)`
- `b64_val` (function) `src/data_url.c:70` `static int b64_val(unsigned char c)` -- 0-63 for a base64 alphabet character, -1 otherwise.
- `du_base64_decode` (function) `src/data_url.c:79` `du_status du_base64_decode(const char *b64, size_t b64_len, uint8_t **out, size_t *out_len)`
- `hexval` (function) `src/data_url.c:117` `static int hexval(char c)`
- `ascii_ws` (function) `src/data_url.c:124` `static int ascii_ws(char c)`
- `ends_ci` (function) `src/data_url.c:129` `static int ends_ci(const char *s, size_t n, const char *suf)` -- } static int hexval(char c) { if (c >= '0' && c <= '9') return c - '0'; if (c >= 'a' && c <= 'f') return c - 'a' +...
- `du_decode` (function) `src/data_url.c:140` `du_status du_decode(const char *url, char *mime, size_t mime_cap, uint8_t **out, size_t *out_len)`

## src/disk_store.c
Depends on: `include/disk_store.h`, `include/local_store.h`, `include/util.h`
- `fsync_dir` (function) `src/disk_store.c:32` `static void fsync_dir(const char *path)` -- Best-effort fsync of the directory holding path, for crash durability of the * rename.
- `map_ls` (function) `src/disk_store.c:50` `static ds_status map_ls(ls_status s)`
- `ds_write` (function) `src/disk_store.c:66` `ds_status ds_write(const char *path, const uint8_t key[LS_KEY_LEN], ls_aead aead,
               ...`
- `ds_read` (function) `src/disk_store.c:103` `ds_status ds_read(const char *path, const uint8_t key[LS_KEY_LEN],
                  uint8_t **ou...`
- `ds_free` (function) `src/disk_store.c:136` `void ds_free(uint8_t *buf, size_t len)`

## src/dnr.c
Depends on: `include/dnr.h`, `include/dnr_regex.h`, `include/header_ops.h`, `include/json_lite.h`, `include/request_policy.h`
- `act_rank` (function) `src/dnr.c:20` `static int act_rank(int a)`
- `dnr_type_from_name` (function) `src/dnr.c:67` `int dnr_type_from_name(const char *name)`
- `method_bit` (function) `src/dnr.c:73` `static unsigned method_bit(const char *m)`
- `grow` (function) `src/dnr.c:84` `static int grow(void **p, size_t *cap, size_t need, size_t elem, size_t max)`
- `arena_put` (function) `src/dnr.c:97` `static size_t arena_put(dnr_engine *e, const char *s, size_t len, int lower)`
- `dnr_new` (function) `src/dnr.c:110` `dnr_engine *dnr_new(void)`
- `dnr_rule_count` (function) `src/dnr.c:112` `size_t dnr_rule_count(const dnr_engine *e)`
- `hindex_free` (function) `src/dnr.c:114` `static void hindex_free(hindex *x)`
- `dnr_free` (function) `src/dnr.c:116` `void dnr_free(dnr_engine *e)`
- `ascii_printable` (function) `src/dnr.c:132` `static int ascii_printable(const char *s, size_t n)`
- `str_cmp` (function) `src/dnr.c:137` `static int str_cmp(const void *a, const void *b)`
- `parse_domains` (function) `src/dnr.c:140` `static int parse_domains(dnr_engine *e, const jsl_doc *d, int obj, const char *key, dlist *out, i...` -- free(e->rx); free(e); } /* --- parsing --- static int ascii_printable(const char *s, size_t n) { for (size_t i = 0...
- `parse_types` (function) `src/dnr.c:179` `static int parse_types(const jsl_doc *d, int obj, const char *key, uint32_t *mask, int *present)`
- `parse_methods` (function) `src/dnr.c:199` `static int parse_methods(const jsl_doc *d, int obj, const char *key, uint32_t *mask)`
- `int_field` (function) `src/dnr.c:218` `static int int_field(const jsl_doc *d, int obj, const char *key, int dflt, int *out)`
- `parse_header_ops` (function) `src/dnr.c:230` `static int parse_header_ops(dnr_engine *e, const jsl_doc *d, int action, const char *key, ho_side...` -- The operations of one side of a modifyHeaders action.
- `parse_rule` (function) `src/dnr.c:252` `static int parse_rule(dnr_engine *e, int ext, const jsl_doc *d, int obj, rule *r)` -- size_t nl = 0, vl = 0; const char *op = jsl_get_str(d, c, "operation"), *name = jsl_str(d, jsl_get(d, c, "header")...
- `dnr_add_rules` (function) `src/dnr.c:347` `long dnr_add_rules(dnr_engine *e, int ext, const char *json, size_t len)`
- `fnv` (function) `src/dnr.c:373` `static uint64_t fnv(const char *s, size_t n)`
- `is_tok` (function) `src/dnr.c:379` `static int is_tok(char c)`
- `hput` (function) `src/dnr.c:381` `static int hput(hindex *x, uint64_t h, uint32_t rule_i)`
- `hkey_cmp` (function) `src/dnr.c:389` `static int hkey_cmp(const void *a, const void *b)`
- `hlower` (function) `src/dnr.c:395` `static size_t hlower(const hindex *x, uint64_t h)`
- `best_token` (function) `src/dnr.c:405` `static int best_token(const rule *r, const char *body, size_t *ts, size_t *tl)` -- if (x->h != y->h) return x->h < y->h ? -1 : 1; return (x->rule > y->rule) - (x->rule < y->rule); } static size_t...
- `dnr_finish` (function) `src/dnr.c:421` `int dnr_finish(dnr_engine *e)`
- `is_sep` (function) `src/dnr.c:459` `static int is_sep(unsigned char c)`
- `fold` (function) `src/dnr.c:464` `static unsigned char fold(unsigned char c, int cs)`
- `glob_at` (function) `src/dnr.c:468` `static int glob_at(const char *body, size_t m, const char *u, size_t s0, size_t n, int lead, int ...` -- Wildcard match of body (`*`, `^`, literals) against u[s0..n): single-star backtracking, * O(n*m) at worst. lead: an...
- `host_range` (function) `src/dnr.c:487` `static int host_range(const char *u, size_t n, size_t *hs, size_t *he)` -- if (trail || s == n) return 1; } else { unsigned char c = (unsigned char)body[p]; if (c == '*') { sp = ++p; ss = s...
- `filter_match` (function) `src/dnr.c:507` `static int filter_match(const char *body, int left, int domain, int right, int cs, const char *u)`
- `dnr_url_filter_match` (function) `src/dnr.c:521` `int dnr_url_filter_match(const char *filter, int case_sensitive, const char *url)`
- `list_has` (function) `src/dnr.c:551` `static int list_has(const dnr_engine *e, const dlist *l, const char *host)`
- `rule_matches` (function) `src/dnr.c:568` `static int rule_matches(const dnr_engine *e, const rule *r, const ctx *c)`
- `consider` (function) `src/dnr.c:587` `static void consider(best *b, const rule *r)`
- `eval_rule` (function) `src/dnr.c:598` `static void eval_rule(const dnr_engine *e, uint32_t i, const ctx *c, best *per_ext, int only_allo...` -- Ties go to the earliest rule: the indexed and the brute-force passes visit rules in * different orders and must give...
- `lookup` (function) `src/dnr.c:611` `static void lookup(const dnr_engine *e, const hindex *x, uint64_t h, const ctx *c, best *pe, int ...`
- `host_suffixes` (function) `src/dnr.c:615` `static void host_suffixes(const dnr_engine *e, const hindex *x, const char *host, const ctx *c, b...`
- `collect` (function) `src/dnr.c:624` `static void collect(const dnr_engine *e, const ctx *c, best *pe, int oaa, int slow)`
- `host_of` (function) `src/dnr.c:648` `static int host_of(const char *url, char *out)`
- `ctx_init` (function) `src/dnr.c:656` `static int ctx_init(ctx *c, const char *url, const char *init, dnr_type type, const char *method)`
- `decide` (function) `src/dnr.c:672` `static dnr_result decide(const dnr_engine *e, const dnr_request *req, int slow)`
- `dnr_decide` (function) `src/dnr.c:724` `dnr_result dnr_decide(const dnr_engine *e, const dnr_request *req)`
- `dnr_decide_slow` (function) `src/dnr.c:726` `dnr_result dnr_decide_slow(const dnr_engine *e, const dnr_request *req)`
- `dnr_redirect_paths` (function) `src/dnr.c:728` `size_t dnr_redirect_paths(const dnr_engine *e, int ext, const char **out, size_t cap)`
- `mod_cmp` (function) `src/dnr.c:742` `static int mod_cmp(const void *a, const void *b)`
- `header_ops` (function) `src/dnr.c:749` `static size_t header_ops(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok...`
- `dnr_header_ops` (function) `src/dnr.c:788` `size_t dnr_header_ops(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok, v...`
- `dnr_header_ops_slow` (function) `src/dnr.c:793` `size_t dnr_header_ops_slow(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ...`

## src/dnr_redirect.c
Depends on: `include/dnr_redirect.h`
- `put` (function) `src/dnr_redirect.c:13` `static void put(obuf *o, const char *s, size_t n)`
- `putch` (function) `src/dnr_redirect.c:20` `static void putch(obuf *o, char c)`
- `put_pct` (function) `src/dnr_redirect.c:22` `static void put_pct(obuf *o, unsigned char c)`
- `alnum` (function) `src/dnr_redirect.c:28` `static int alnum(unsigned char c)`
- `put_param` (function) `src/dnr_redirect.c:31` `static void put_param(obuf *o, const char *s, size_t n)` -- o->p[o->n] = '\0'; } static void putch(obuf *o, char c) { put(o, &c, 1); } static void put_pct(obuf *o, unsigned...
- `put_piece` (function) `src/dnr_redirect.c:41` `static void put_piece(obuf *o, const char *s, size_t n, const char *ends)` -- static int alnum(unsigned char c) { return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <=...
- `usable` (function) `src/dnr_redirect.c:50` `static int usable(const char *u)` -- else put_pct(o, c); } } /* A piece of a URL: what is not printable ASCII, and the marks of `ends`, go...
- `str_member` (function) `src/dnr_redirect.c:61` `static int str_member(const jsl_doc *d, int obj, const char *key, const char **s, size_t *n)` -- } /* An absolute address a request may be sent to: printable, a known scheme, a host. static int usable(const char...
- `host_ok` (function) `src/dnr_redirect.c:68` `static int host_ok(const char *s, size_t n)`
- `port_ok` (function) `src/dnr_redirect.c:75` `static int port_ok(const char *s, size_t n)`
- `parse_query_transform` (function) `src/dnr_redirect.c:85` `static int parse_query_transform(const jsl_doc *d, int q, obuf *o)`
- `parse_transform` (function) `src/dnr_redirect.c:111` `static int parse_transform(const jsl_doc *d, int t, obuf *o)`
- `drd_parse` (function) `src/dnr_redirect.c:139` `int drd_parse(const jsl_doc *d, int node, const drx *re, drd_kind *kind, char *plan, size_t cap)`
- `span` (function) `src/dnr_redirect.c:180` `static piece span(const char *a, const char *b)`
- `next_rec` (function) `src/dnr_redirect.c:183` `static char next_rec(const char **p, piece *v)` -- +i;                                   /* s[n] is the NUL: a trailing '\' fails below if (s[i] == '\\') continue; if...
- `same` (function) `src/dnr_redirect.c:193` `static int same(piece a, piece b)`
- `param_key` (function) `src/dnr_redirect.c:195` `static piece param_key(piece v)`
- `transform_query` (function) `src/dnr_redirect.c:203` `static void transform_query(const char *plan, piece q, obuf *o)` -- p = e + 1; return k; } static int same(piece a, piece b) { return a.n == b.n && memcmp(a.s, b.s, a.n) == 0; } static...
- `apply_transform` (function) `src/dnr_redirect.c:252` `static int apply_transform(const char *plan, const char *url, obuf *o)`
- `apply_regex` (function) `src/dnr_redirect.c:307` `static int apply_regex(const char *plan, const drx *re, const char *url, obuf *o)`
- `drd_apply` (function) `src/dnr_redirect.c:324` `int drd_apply(drd_kind kind, const char *plan, const drx *re, const char *url, char *out, size_t ...`

## src/dnr_regex.c
Depends on: `include/dnr_regex.h`
- `lower` (function) `src/dnr_regex.c:52` `static int lower(int c)`
- `is_word` (function) `src/dnr_regex.c:53` `static int is_word(int c)`
- `new_node` (function) `src/dnr_regex.c:57` `static int new_node(parser *ps, uint8_t type)`
- `new_class` (function) `src/dnr_regex.c:67` `static int new_class(parser *ps)`
- `set_bit` (function) `src/dnr_regex.c:74` `static void set_bit(cls *c, int b)`
- `has_bit` (function) `src/dnr_regex.c:75` `static int has_bit(const cls *c, int b)`
- `perl_class` (function) `src/dnr_regex.c:78` `static int perl_class(cls *c, char e)` -- return (int)r->nn++; } static int new_class(parser *ps) { drx *r = ps->r; if (r->nc == r->ccap) { ps->err =...
- `hexv` (function) `src/dnr_regex.c:91` `static int hexv(char c)`
- `byte_escape` (function) `src/dnr_regex.c:98` `static int byte_escape(parser *ps)` -- else if (k == 's') { set_bit(&t, '\t'); set_bit(&t, '\n'); set_bit(&t, '\f'); set_bit(&t, '\r'); set_bit(&t, ' '); }...
- `fold_class` (function) `src/dnr_regex.c:122` `static void fold_class(cls *c)` -- Folds a set for case-insensitive matching: the text is lowered, so a letter in either case * must be present lowered.
- `parse_class` (function) `src/dnr_regex.c:127` `static int parse_class(parser *ps)`
- `leaf_class` (function) `src/dnr_regex.c:165` `static int leaf_class(parser *ps, char e)`
- `leaf_byte` (function) `src/dnr_regex.c:175` `static int leaf_byte(parser *ps, int b)`
- `leaf_assert` (function) `src/dnr_regex.c:181` `static int leaf_assert(parser *ps, int k)`
- `pair` (function) `src/dnr_regex.c:187` `static int pair(parser *ps, uint8_t type, int a, int b)`
- `parse_atom` (function) `src/dnr_regex.c:195` `static int parse_atom(parser *ps, unsigned depth)`
- `parse_count` (function) `src/dnr_regex.c:247` `static int parse_count(parser *ps, unsigned *mn, unsigned *mx)` -- {n}, {n,}, {n,m} at ps->i: 1 and the bounds, 0 when it is not a repetition (a literal '{'), * -1 on a bad count.
- `parse_rep` (function) `src/dnr_regex.c:269` `static int parse_rep(parser *ps, unsigned depth)`
- `parse_cat` (function) `src/dnr_regex.c:300` `static int parse_cat(parser *ps, unsigned depth)`
- `parse_alt` (function) `src/dnr_regex.c:311` `static int parse_alt(parser *ps, unsigned depth)`
- `top_items` (function) `src/dnr_regex.c:324` `static void top_items(const drx *r, int ni, int *out, size_t *n, size_t cap)`
- `find_literal` (function) `src/dnr_regex.c:331` `static void find_literal(drx *r)`
- `emit` (function) `src/dnr_regex.c:353` `static int emit(drx *r, uint8_t op, uint8_t arg, int x, int y)`
- `gen` (function) `src/dnr_regex.c:359` `static int gen(drx *r, int ni)`
- `drx_free` (function) `src/dnr_regex.c:412` `void drx_free(drx *r)`
- `compile` (function) `src/dnr_regex.c:420` `static drx_status compile(const char *pat, size_t len, int case_sensitive, int save, drx **out)`
- `drx_compile` (function) `src/dnr_regex.c:448` `drx_status drx_compile(const char *pat, size_t len, int case_sensitive, drx **out)`
- `drx_compile_groups` (function) `src/dnr_regex.c:452` `drx_status drx_compile_groups(const char *pat, size_t len, int case_sensitive, drx **out)`
- `drx_groups` (function) `src/dnr_regex.c:456` `int drx_groups(const drx *r)`
- `assert_holds` (function) `src/dnr_regex.c:460` `static int assert_holds(int k, const unsigned char *t, size_t len, size_t pos)`
- `add` (function) `src/dnr_regex.c:481` `static int add(vm *v, int *l, size_t *ln, int pc, size_t pos, uint32_t g)` -- Follows the epsilon closure of pc at text position pos (visit generation g) into list l. * 1 when MATCH is reached.
- `has_run` (function) `src/dnr_regex.c:502` `static int has_run(const drx *r, const char *lit, size_t ln, const unsigned char *t, size_t len)` -- const instr *in = &v->r->prog[p]; switch (in->op) { case I_MATCH: return 1; case I_JMP: v->stack[sp++] = in->x...
- `has_literal` (function) `src/dnr_regex.c:511` `static int has_literal(const drx *r, const unsigned char *t, size_t len)`
- `drx_search` (function) `src/dnr_regex.c:519` `int drx_search(const drx *r, const char *text, size_t len)`
- `push` (function) `src/dnr_regex.c:567` `static int push(walk *w, int pc, size_t pos)`
- `walk_from` (function) `src/dnr_regex.c:580` `static int walk_from(const drx *r, const unsigned char *t, size_t len, size_t start, unsigned cha...`
- `drx_match` (function) `src/dnr_regex.c:614` `int drx_match(const drx *r, const char *text, size_t len, size_t cap[DRX_CAPS])`
- `bt_node` (function) `src/dnr_regex.c:637` `static int bt_node(bt *b, int ni, size_t pos, const kont *k)`
- `bt_rep` (function) `src/dnr_regex.c:662` `static int bt_rep(bt *b, const node *x, int ni, int count, size_t pos, const kont *next)` -- } case N_ASSERT: return assert_holds(x->c, b->t, b->len, pos) ? bt_cont(b, pos, k) : 0; case N_CAT: { kont nk = {...
- `bt_cont` (function) `src/dnr_regex.c:671` `static int bt_cont(bt *b, size_t pos, const kont *k)`
- `drx_search_slow` (function) `src/dnr_regex.c:681` `int drx_search_slow(const drx *r, const char *text, size_t len, size_t *at)`

## src/doc_title.c
Depends on: `include/doc_title.h`
- `is_ascii_space` (function) `src/doc_title.c:19` `static int is_ascii_space(unsigned c)`
- `is_bidi_control` (function) `src/doc_title.c:23` `static int is_bidi_control(uint32_t cp)`
- `lower` (function) `src/doc_title.c:28` `static unsigned lower(unsigned c)`
- `utf8_next` (function) `src/doc_title.c:62` `static size_t utf8_next(const unsigned char *s, size_t n, uint32_t *cp)` -- } else { b[0] = (unsigned char)(0xF0u | (cp >> 18)); b[1] = (unsigned char)(0x80u | ((cp >> 12) & 0x3Fu)); b[2] =...
- `char_ref` (function) `src/doc_title.c:83` `static size_t char_ref(const unsigned char *s, size_t n, uint32_t *cp)` -- A character reference at s[0] == '&'.
- `at_end_tag` (function) `src/doc_title.c:116` `static int at_end_tag(const unsigned char *s, size_t i, size_t n, const char *name)` -- } if (i == d0) return 0; if (i < n && s[i] == ';') ++i; cp = v; return i; } for (size_t k = 0; k < sizeof named /...
- `find_end_tag` (function) `src/doc_title.c:125` `static size_t find_end_tag(const unsigned char *s, size_t i, size_t n, const char *name)`
- `dt_scan` (function) `src/doc_title.c:131` `int dt_scan(const char *html, size_t len, char *out, size_t cap)`

## src/dom.c
Depends on: `include/css_chain.h`, `include/css_select.h`, `include/dom.h`, `include/flat_tree.h`, `include/html_parse.h`, `include/util.h`
- `to_lower_buf` (function) `src/dom.c:34` `static int to_lower_buf(const char *s, size_t n, char *out, size_t outcap)` -- #include <stdint.h> #include <stdlib.h> #include <string.h> #include <lexbor/dom/dom.h> #include...
- `ptr_hash` (function) `src/dom.c:46` `static size_t ptr_hash(const void *p)`
- `sm_entry_append` (function) `src/dom.c:71` `static int sm_entry_append(sm_entry *e, dom_node_id id)`
- `sm_grow` (function) `src/dom.c:83` `static int sm_grow(strmap *m)`
- `sm_put` (function) `src/dom.c:100` `static int sm_put(strmap *m, const char *key, size_t klen, dom_node_id id)`
- `sm_find` (function) `src/dom.c:128` `static const sm_entry *sm_find(const strmap *m, const char *key, size_t klen)`
- `sm_free` (function) `src/dom.c:140` `static void sm_free(strmap *m)`
- `pm_grow` (function) `src/dom.c:167` `static int pm_grow(ptrmap *m)`
- `pm_put` (function) `src/dom.c:184` `static int pm_put(ptrmap *m, const void *key, dom_node_id id)`
- `pm_get` (function) `src/dom.c:201` `static int pm_get(const ptrmap *m, const void *key, dom_node_id *out)`
- `pm_free` (function) `src/dom.c:212` `static void pm_free(ptrmap *m)`
- `node_next` (function) `src/dom.c:237` `static lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` -- size_t                count; size_t                cap;      /* capacity of nodes[] (grows when JS creates nodes)...
- `valid` (function) `src/dom.c:247` `static int valid(const dom_index *idx, dom_node_id n)`
- `index_element` (function) `src/dom.c:259` `static int index_element(dom_index *idx, lxb_dom_element_t *el, dom_node_id id)` -- A handle that is an ELEMENT: every element-only operation (tag, attributes, selectors, innerHTML, being a parent)...
- `dom_build` (function) `src/dom.c:296` `dom_status dom_build(const hp_document *doc, dom_index **out)`
- `dom_free` (function) `src/dom.c:338` `void dom_free(dom_index *idx)`
- `dom_quirks` (function) `src/dom.c:350` `int dom_quirks(const dom_index *idx)`
- `dom_mutation_count` (function) `src/dom.c:354` `uint64_t dom_mutation_count(const dom_index *idx)`
- `dom_set_focus` (function) `src/dom.c:358` `void dom_set_focus(dom_index *idx, dom_node_id node, int visible)`
- `dom_set_shadow_top` (function) `src/dom.c:367` `void dom_set_shadow_top(dom_index *idx, dom_node_id node, int on)`
- `dom_note_repaint` (function) `src/dom.c:373` `void dom_note_repaint(dom_index *idx)`
- `dom_set_sheet_off` (function) `src/dom.c:377` `void dom_set_sheet_off(dom_index *idx, dom_node_id node, int off)`
- `dom_sheet_off` (function) `src/dom.c:386` `int dom_sheet_off(const dom_index *idx, dom_node_id node)`
- `dom_node_count` (function) `src/dom.c:390` `size_t dom_node_count(const dom_index *idx)`
- `node_in_document` (function) `src/dom.c:398` `static int node_in_document(const lxb_dom_node_t *node)` -- 1 when `node` is in the document tree (its topmost ancestor is the document node).
- `dom_get_element_by_id` (function) `src/dom.c:404` `dom_node_id dom_get_element_by_id(const dom_index *idx, const char *id)`
- `dom_is_connected` (function) `src/dom.c:410` `int dom_is_connected(const dom_index *idx, dom_node_id node)`
- `dom_get_connected_by_id` (function) `src/dom.c:416` `dom_node_id dom_get_connected_by_id(const dom_index *idx, const char *id)`
- `dom_get_tree_by_id` (function) `src/dom.c:420` `dom_node_id dom_get_tree_by_id(const dom_index *idx, const char *id)`
- `connected_by_id` (function) `src/dom.c:424` `static dom_node_id connected_by_id(const dom_index *idx, const char *id, int tree_only)`
- `copy_ids` (function) `src/dom.c:448` `static size_t copy_ids(const sm_entry *e, dom_node_id *out, size_t cap)`
- `dom_live_by_tag` (function) `src/dom.c:455` `size_t dom_live_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap)`
- `dom_get_by_tag` (function) `src/dom.c:473` `size_t dom_get_by_tag(const dom_index *idx, const char *tag,
                      dom_node_id *o...`
- `dom_get_by_class` (function) `src/dom.c:482` `size_t dom_get_by_class(const dom_index *idx, const char *cls,
                        dom_node_i...`
- `id_of` (function) `src/dom.c:496` `static dom_node_id id_of(const dom_index *idx, const lxb_dom_node_t *node)` -- Complex selectors of one list kept on the stack; a longer list goes to the heap, up to the * anti-DoS cap (a page's...
- `parse_selector_list` (function) `src/dom.c:506` `static size_t parse_selector_list(const char *sel, css_sel *out, size_t cap)` -- Parses a selector list "a, b, c" into up to cap css_sel.
- `node_matches_any` (function) `src/dom.c:548` `static int node_matches_any(const lxb_dom_node_t *cn, const css_sel *sels, size_t nsel,
         ...` -- s.order = (int)n; s.rule = 0; out[n++] = s; } } start = i + 1; } break; default: break; } } return n; } /* Nonzero...
- `count` (function) `src/dom.c:557` `* count (may exceed cap), and returns DOM_NODE_NONE. */
/* node_next, without entering a shadow r...`
- `qs_walk` (function) `src/dom.c:577` `static dom_node_id qs_walk(const dom_index *idx, dom_node_id root,
                           con...`
- `qs_list_parse` (function) `src/dom.c:614` `static void qs_list_parse(qs_list *q, const char *selector)`
- `qs_list_done` (function) `src/dom.c:627` `static void qs_list_done(qs_list *q)`
- `dom_query_selector` (function) `src/dom.c:631` `dom_node_id dom_query_selector(const dom_index *idx, dom_node_id root,
                          ...`
- `dom_tree_query_selector` (function) `src/dom.c:641` `dom_node_id dom_tree_query_selector(const dom_index *idx, dom_node_id root, const char *selector)`
- `dom_tree_query_selector_all` (function) `src/dom.c:650` `size_t dom_tree_query_selector_all(const dom_index *idx, dom_node_id root,
                      ...`
- `dom_in_shadow_tree` (function) `src/dom.c:661` `int dom_in_shadow_tree(const dom_index *idx, dom_node_id node)`
- `dom_query_selector_all` (function) `src/dom.c:668` `size_t dom_query_selector_all(const dom_index *idx, dom_node_id root,
                           ...`
- `dom_matches` (function) `src/dom.c:679` `int dom_matches(const dom_index *idx, dom_node_id node, const char *selector)`
- `dom_closest` (function) `src/dom.c:690` `dom_node_id dom_closest(const dom_index *idx, dom_node_id node,
                        const cha...`
- `dom_document_position` (function) `src/dom.c:704` `size_t dom_document_position(const dom_index *idx, dom_node_id node)`
- `dom_precedes` (function) `src/dom.c:709` `int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b)`
- `dom_node_at` (function) `src/dom.c:714` `dom_node_id dom_node_at(const dom_index *idx, size_t position)`
- `dom_parent` (function) `src/dom.c:719` `dom_node_id dom_parent(const dom_index *idx, dom_node_id node)`
- `dom_first_child` (function) `src/dom.c:729` `dom_node_id dom_first_child(const dom_index *idx, dom_node_id node)`
- `dom_next_sibling` (function) `src/dom.c:737` `dom_node_id dom_next_sibling(const dom_index *idx, dom_node_id node)`
- `dom_tag_name` (function) `src/dom.c:745` `const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len)`
- `dom_get_attribute` (function) `src/dom.c:756` `const char *dom_get_attribute(const dom_index *idx, dom_node_id node,
                           ...`
- `dom_attribute_names` (function) `src/dom.c:778` `size_t dom_attribute_names(const dom_index *idx, dom_node_id node,
                           con...`
- `tops_take` (function) `src/dom.c:802` `static int tops_take(lxb_dom_node_t *root, top_slot **out, size_t *count)`
- `tops_restore` (function) `src/dom.c:830` `static void tops_restore(top_slot *t, size_t count)`
- `dom_tree_text_content` (function) `src/dom.c:838` `const char *dom_tree_text_content(dom_index *idx, dom_node_id node, size_t *len)`
- `dom_text_content` (function) `src/dom.c:851` `const char *dom_text_content(dom_index *idx, dom_node_id node, size_t *len)`
- `dom_document_title` (function) `src/dom.c:877` `const char *dom_document_title(const dom_index *idx, size_t *len)`
- `dom_set_text_content` (function) `src/dom.c:890` `dom_status dom_set_text_content(dom_index *idx, dom_node_id node,
                               ...`
- `dom_set_document_title` (function) `src/dom.c:928` `dom_status dom_set_document_title(dom_index *idx, const char *text, size_t len)`
- `idx_push` (function) `src/dom.c:940` `static dom_status idx_push(dom_index *idx, lxb_dom_node_t *node, dom_node_id *out_id)` -- } dom_status dom_set_document_title(dom_index *idx, const char *text, size_t len) { if (idx != NULL)...
- `created` (function) `src/dom.c:958` `static dom_status created(dom_index *idx, lxb_dom_element_t *el, const char *lower, size_t tlen, ...`
- `dom_create_element` (function) `src/dom.c:968` `dom_status dom_create_element(dom_index *idx, const char *tag, dom_node_id *out_id)`
- `dom_create_element_ns` (function) `src/dom.c:972` `dom_status dom_create_element_ns(dom_index *idx, dom_ns ns, const char *tag, dom_node_id *out_id)`
- `dom_namespace` (function) `src/dom.c:989` `dom_ns dom_namespace(const dom_index *idx, dom_node_id node)`
- `dom_append_child` (function) `src/dom.c:995` `dom_status dom_append_child(dom_index *idx, dom_node_id parent, dom_node_id child)`
- `dom_remove_child` (function) `src/dom.c:1010` `dom_status dom_remove_child(dom_index *idx, dom_node_id parent, dom_node_id child)`
- `dom_set_attribute` (function) `src/dom.c:1019` `dom_status dom_set_attribute(dom_index *idx, dom_node_id node,
                             const...`
- `dom_remove_attribute` (function) `src/dom.c:1049` `dom_status dom_remove_attribute(dom_index *idx, dom_node_id node, const char *name)`
- `index_subtree` (function) `src/dom.c:1059` `static dom_status index_subtree(dom_index *idx, lxb_dom_node_t *sub)` -- } return DOM_OK; } dom_status dom_remove_attribute(dom_index *idx, dom_node_id node, const char *name) { if (idx !=...
- `dom_set_inner_html` (function) `src/dom.c:1069` `dom_status dom_set_inner_html(dom_index *idx, dom_node_id node,
                              con...`
- `ih_append` (function) `src/dom.c:1123` `static lxb_status_t ih_append(const lxb_char_t *data, size_t len, void *ctx)`
- `ih_free` (function) `src/dom.c:1150` `static void ih_free(ih_acc *a)`
- `dom_get_inner_html` (function) `src/dom.c:1177` `dom_status dom_get_inner_html(const dom_index *idx, dom_node_id node,
                           ...`
- `dom_insert_before` (function) `src/dom.c:1211` `dom_status dom_insert_before(dom_index *idx, dom_node_id parent, dom_node_id child,
             ...`
- `dom_clone_node` (function) `src/dom.c:1229` `dom_status dom_clone_node(dom_index *idx, dom_node_id node, int deep, dom_node_id *out_id)`
- `dom_move_children` (function) `src/dom.c:1249` `dom_status dom_move_children(dom_index *idx, dom_node_id src, dom_node_id parent,
               ...`
- `char_kind` (function) `src/dom.c:1283` `static int char_kind(const lxb_dom_node_t *n)`
- `handle_of` (function) `src/dom.c:1294` `static dom_node_id handle_of(dom_index *idx, lxb_dom_node_t *n)` -- /* --- text and comment nodes (spec/dom.md 9) --- static int char_kind(const lxb_dom_node_t *n) { switch (n->type) {...
- `dom_node_kind` (function) `src/dom.c:1302` `int dom_node_kind(const dom_index *idx, dom_node_id node)`
- `dom_child_node` (function) `src/dom.c:1306` `dom_node_id dom_child_node(dom_index *idx, dom_node_id node, int last)`
- `dom_sibling_node` (function) `src/dom.c:1313` `dom_node_id dom_sibling_node(dom_index *idx, dom_node_id node, int prev)`
- `same_tree` (function) `src/dom.c:1323` `static int same_tree(const lxb_dom_node_t *a, const lxb_dom_node_t *b)` -- Tree-local navigation (spec/js_dom.md 7k.3): a shadow root's top-level nodes are mirrored under the host to be...
- `tree_step` (function) `src/dom.c:1328` `static lxb_dom_node_t *tree_step(lxb_dom_node_t *c, int back, int elements)` -- Tree-local navigation (spec/js_dom.md 7k.3): a shadow root's top-level nodes are mirrored under the host to be...
- `dom_tree_child_node` (function) `src/dom.c:1335` `dom_node_id dom_tree_child_node(dom_index *idx, dom_node_id node, int last, int elements)`
- `dom_tree_child_count` (function) `src/dom.c:1341` `uint32_t dom_tree_child_count(dom_index *idx, dom_node_id node, int elements)`
- `dom_tree_sibling_node` (function) `src/dom.c:1348` `dom_node_id dom_tree_sibling_node(dom_index *idx, dom_node_id node, int prev, int elements)`
- `dom_create_char_node` (function) `src/dom.c:1361` `dom_status dom_create_char_node(dom_index *idx, int kind, const char *text, size_t len,
         ...`
- `dom_handle_of_native` (function) `src/dom.c:1375` `dom_node_id dom_handle_of_native(dom_index *idx, const void *native)`
- `dom_native_node` (function) `src/dom.c:1381` `const void *dom_native_node(const dom_index *idx, dom_node_id node)`
- `dom_take_template_content` (function) `src/dom.c:1385` `dom_status dom_take_template_content(dom_index *idx, dom_node_id tmpl, dom_node_id holder)`
- `dom_set_custom_defined` (function) `src/dom.c:1403` `dom_status dom_set_custom_defined(dom_index *idx, dom_node_id node)`


Next: [API_p17.md](API_p17.md)
