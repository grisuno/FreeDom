# Symbols (page 14 of 34)
Previous: [SYMBOLS_p13.md](SYMBOLS_p13.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `c2d_quad_to` | function | `src/canvas2d.c:350` | `void c2d_quad_to(c2d_canvas *c, double cx, double cy, double x, double y)` |
| `c2d_rect` | function | `src/canvas2d.c:445` | `void c2d_rect(c2d_canvas *c, double x, double y, double w, double h)` |
| `c2d_resize` | function | `src/canvas2d.c:177` | `c2d_status c2d_resize(c2d_canvas *c, uint32_t w, uint32_t h)` |
| `c2d_restore` | function | `src/canvas2d.c:202` | `void c2d_restore(c2d_canvas *c)` |
| `c2d_save` | function | `src/canvas2d.c:192` | `void c2d_save(c2d_canvas *c)` |
| `c2d_serialize_color` | function | `src/canvas2d.c:885` | `size_t c2d_serialize_color(const double rgba[4], char *out, size_t cap)` |
| `c2d_set_color` | function | `src/canvas2d.c:280` | `void c2d_set_color(c2d_canvas *c, int which, const double rgba[4])` |
| `c2d_set_composite` | function | `src/canvas2d.c:242` | `c2d_status c2d_set_composite(c2d_canvas *c, const char *op)` |
| `c2d_set_dash` | function | `src/canvas2d.c:265` | `c2d_status c2d_set_dash(c2d_canvas *c, const double *seg, size_t n, double offset)` |
| `c2d_set_global_alpha` | function | `src/canvas2d.c:236` | `void c2d_set_global_alpha(c2d_canvas *c, double a)` |
| `c2d_set_gradient` | function | `src/canvas2d.c:289` | `c2d_status c2d_set_gradient(c2d_canvas *c, int which, int kind, const double geo[6],             ...` |
| `c2d_set_line_cap` | function | `src/canvas2d.c:254` | `void c2d_set_line_cap(c2d_canvas *c, c2d_cap cap)` |
| `c2d_set_line_join` | function | `src/canvas2d.c:257` | `void c2d_set_line_join(c2d_canvas *c, c2d_join join)` |
| `c2d_set_line_width` | function | `src/canvas2d.c:250` | `void c2d_set_line_width(c2d_canvas *c, double w)` |
| `c2d_set_miter_limit` | function | `src/canvas2d.c:260` | `void c2d_set_miter_limit(c2d_canvas *c, double m)` |
| `c2d_set_none` | function | `src/canvas2d.c:314` | `void c2d_set_none(c2d_canvas *c, int which)` |
| `c2d_set_smoothing` | function | `src/canvas2d.c:278` | `void c2d_set_smoothing(c2d_canvas *c, int on)` |
| `c2d_set_transform` | function | `src/canvas2d.c:212` | `void c2d_set_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f)` |
| `c2d_state` | struct | `src/canvas2d.c:27` | `` |
| `c2d_stroke` | function | `src/canvas2d.c:545` | `void c2d_stroke(c2d_canvas *c)` |
| `c2d_stroke_rect` | function | `src/canvas2d.c:637` | `void c2d_stroke_rect(c2d_canvas *c, double x, double y, double w, double h)` |
| `c2d_style` | struct | `src/canvas2d.c:21` | `` |
| `c2d_take_dirty` | function | `src/canvas2d.c:814` | `int c2d_take_dirty(c2d_canvas *c)` |
| `c2d_transform` | function | `src/canvas2d.c:218` | `void c2d_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f)` |
| `c2d_width` | function | `src/canvas2d.c:187` | `uint32_t c2d_width(const c2d_canvas *c)` |
| `ccur` | function | `src/canvas2d.c:77` | `static const c2d_state *ccur(const c2d_canvas *c)` |
| `clampc` | function | `src/canvas2d.c:73` | `static double clampc(double v)` |
| `cur` | function | `src/canvas2d.c:76` | `static c2d_state *cur(c2d_canvas *c)` |
| `destroy_cr` | function | `src/canvas2d.c:114` | `static void destroy_cr(c2d_canvas *c)` |
| `ensure_sub` | function | `src/canvas2d.c:333` | `static void ensure_sub(c2d_canvas *c, double x, double y)` |
| `fin` | function | `src/canvas2d.c:72` | `static int fin(double v)` |
| `heal` | function | `src/canvas2d.c:123` | `static void heal(c2d_canvas *c)` |
| `kind` | type_alias | `src/canvas2d.c:20` | `typedef struct c2d_style { int kind;` |
| `m` | type_alias | `src/canvas2d.c:26` | `typedef struct c2d_state { cairo_matrix_t m;` |
| `minutes` | function | `src/canvas2d.c:559` | `* of clips of huge curves ran the tessellator for minutes (fuzz-c2d). Past the bound the clip * becomes empty (fail...` |
| `norm_sweep` | function | `src/canvas2d.c:370` | `static void norm_sweep(double *a0, double *a1, int ccw)` |
| `paint_path` | function | `src/canvas2d.c:511` | `static void paint_path(c2d_canvas *c, int which, int evenodd)` |
| `path_length` | function | `src/canvas2d.c:454` | `static double path_length(cairo_t *cr, double cap)` |
| `path_ok` | function | `src/canvas2d.c:322` | `static int path_ok(c2d_canvas *c)` |
| `rect_op` | function | `src/canvas2d.c:613` | `static void rect_op(c2d_canvas *c, double x, double y, double w, double h, int mode)` |
| `reset_state` | function | `src/canvas2d.c:131` | `static void reset_state(c2d_canvas *c)` |
| `set_source` | function | `src/canvas2d.c:498` | `static double set_source(c2d_canvas *c, int which)` |
| `singular` | function | `src/canvas2d.c:100` | `static int singular(const cairo_matrix_t *m)` |
| `state_init` | function | `src/canvas2d.c:88` | `static void state_init(c2d_state *s)` |
| `style_drop` | function | `src/canvas2d.c:79` | `static void style_drop(c2d_style *s)` |
| `style_ref` | function | `src/canvas2d.c:84` | `static void style_ref(c2d_style *s)` |
| `sync_matrix` | function | `src/canvas2d.c:108` | `static void sync_matrix(c2d_canvas *c)` |
| `token_alpha` | function | `src/canvas2d.c:825` | `static double token_alpha(const char *s)` |
| `CHL_ID_INSET` | macro | `src/chrome_layout.c:13` | `#define CHL_ID_INSET` |
| `CHL_TAB_CLOSE_INSET` | macro | `src/chrome_layout.c:9` | `#define CHL_TAB_CLOSE_INSET` |
| `CHL_URL_GAP` | macro | `src/chrome_layout.c:11` | `#define CHL_URL_GAP` |
| `CHL_WIDTH_MAX` | macro | `src/chrome_layout.c:15` | `#define CHL_WIDTH_MAX` |
| `chl_compute` | function | `src/chrome_layout.c:38` | `chl_status chl_compute(double width, int csd, int tab_count, int active, chl_layout *out)` |
| `chl_findbar_compute` | function | `src/chrome_layout.c:309` | `chl_status chl_findbar_compute(double width, double height, chl_findbar *out)` |
| `chl_findbar_hit` | function | `src/chrome_layout.c:345` | `chl_find_part chl_findbar_hit(const chl_findbar *f, double x, double y)` |
| `chl_hit` | function | `src/chrome_layout.c:165` | `chl_part chl_hit(const chl_layout *l, double x, double y, int *tab)` |
| `chl_identity_label` | function | `src/chrome_layout.c:292` | `const char *chl_identity_label(chl_identity id)` |
| `chl_identity_of` | function | `src/chrome_layout.c:268` | `chl_identity chl_identity_of(const char *url, int transport_known, int downgrade,                ...` |
| `chl_move_index` | function | `src/chrome_layout.c:215` | `int chl_move_index(int i, int from, int to)` |
| `chl_rect_has` | function | `src/chrome_layout.c:26` | `int chl_rect_has(chl_rect r, double x, double y)` |
| `chl_set_actions` | function | `src/chrome_layout.c:121` | `void chl_set_actions(chl_layout *l, int n)` |
| `chl_set_offer` | function | `src/chrome_layout.c:138` | `void chl_set_offer(chl_layout *l, int on)` |
| `chl_tab_close_rect` | function | `src/chrome_layout.c:155` | `int chl_tab_close_rect(const chl_layout *l, int i, chl_rect *r)` |
| `chl_tab_drop_index` | function | `src/chrome_layout.c:205` | `int chl_tab_drop_index(const chl_layout *l, double x)` |
| `chl_tab_fallback_title` | function | `src/chrome_layout.c:357` | `void chl_tab_fallback_title(const char *url, char *out, size_t cap)` |
| `chl_tab_for_digit` | function | `src/chrome_layout.c:222` | `int chl_tab_for_digit(int digit, int tab_count)` |
| `chl_tab_rect` | function | `src/chrome_layout.c:145` | `int chl_tab_rect(const chl_layout *l, int i, chl_rect *r)` |
| `has_prefix_ci` | function | `src/chrome_layout.c:233` | `static int has_prefix_ci(const char *s, const char *prefix)` |
| `host_ends_with` | function | `src/chrome_layout.c:240` | `static int host_ends_with(const char *h, size_t n, const char *suffix)` |
| `lower` | function | `src/chrome_layout.c:230` | `static int lower(int c)` |
| `place_star` | function | `src/chrome_layout.c:31` | `static void place_star(chl_layout *l)` |
| `rect` | function | `src/chrome_layout.c:17` | `static chl_rect rect(double x, double y, double w, double h)` |
| `url_host` | function | `src/chrome_layout.c:250` | `static size_t url_host(const char *rest, const char **out)` |
| `CX_BUF` | macro | `src/compositor.c:74` | `#define CX_BUF` |
| `CX_RUN` | macro | `src/compositor.c:73` | `#define CX_RUN` |
| `cx_box_layer` | function | `src/compositor.c:37` | `cx_layer cx_box_layer(const cx_style *s)` |
| `cx_forms_stacking_context` | function | `src/compositor.c:19` | `int cx_forms_stacking_context(const cx_style *s)` |
| `cx_ink_reach` | function | `src/compositor.c:106` | `double cx_ink_reach(const int (*layers)[6], int n, int outline_w, int outline_offset)` |
| `cx_item_compare` | function | `src/compositor.c:57` | `int cx_item_compare(const cx_item *a, const cx_item *b)` |
| `cx_sort` | function | `src/compositor.c:88` | `void cx_sort(cx_item *items, size_t n)` |
| `cx_span_visible` | function | `src/compositor.c:123` | `int cx_span_visible(double top, double h, double reach, double view_top, double view_h)` |
| `eff_z` | function | `src/compositor.c:53` | `static int eff_z(const cx_item *it)` |
| `insertion` | function | `src/compositor.c:72` | `* falls back to insertion (correct, only slower). */ #define CX_RUN 16u #define CX_BUF 1024u  sta...` |
| `IS` | macro | `src/cookie.c:17` | `#define IS(a, lit)` |
| `ck_applies` | function | `src/cookie.c:183` | `int ck_applies(const ck_cookie *c, const char *host, const char *path)` |
| `ck_date` | function | `src/cookie.c:242` | `long long ck_date(const char *s, size_t n)` |
| `ck_document` | function | `src/cookie.c:270` | `char *ck_document(const char *const *lines, size_t n, const char *host, const char *path, long lo...` |
| `ck_expired` | function | `src/cookie.c:193` | `int ck_expired(const ck_cookie *c, long long now)` |
| `ck_from_script` | function | `src/cookie.c:92` | `int ck_from_script(const char *set, const char *host, const char *path, long long now, ck_cookie ...` |
| `ck_line` | function | `src/cookie.c:171` | `size_t ck_line(const ck_cookie *c, char *out, size_t cap)` |
| `ck_make` | function | `src/cookie.c:67` | `int ck_make(ck_str name, ck_str value, const char *domain, const char *cpath, int secure, int htt...` |
| `ck_parse_line` | function | `src/cookie.c:140` | `int ck_parse_line(const char *line, ck_cookie *out)` |
| `ck_same` | function | `src/cookie.c:195` | `int ck_same(const ck_cookie *a, const ck_cookie *b)` |
| `ck_shadowed` | function | `src/cookie.c:199` | `int ck_shadowed(const ck_cookie *c, const ck_cookie *old)` |
| `clean` | function | `src/cookie.c:29` | `static int clean(ck_str s)` |
| `days_from_civil` | function | `src/cookie.c:235` | `static long long days_from_civil(long long y, int m, int d)` |
| `default_path` | function | `src/cookie.c:58` | `static ck_str default_path(const char *path)` |
| `delimiter` | function | `src/cookie.c:203` | `static int delimiter(char c)` |
| `digits` | function | `src/cookie.c:209` | `static int digits(ck_str t, size_t lo, size_t hi, size_t *used)` |
| `domain_match` | function | `src/cookie.c:38` | `static int domain_match(const char *host, ck_str domain)` |
| `hms` | function | `src/cookie.c:218` | `static int hms(ck_str t, int *h, int *m, int *s)` |
| `ieq` | function | `src/cookie.c:12` | `static int ieq(ck_str a, const char *b, size_t n)` |
| `is_ip` | function | `src/cookie.c:44` | `static int is_ip(const char *host)` |
| `lower` | function | `src/cookie.c:10` | `static char lower(char c)` |
| `public_suffix` | function | `src/cookie.c:50` | `static int public_suffix(ck_str d)` |
| `seq` | function | `src/cookie.c:21` | `static int seq(ck_str a, ck_str b)` |
| `starts` | function | `src/cookie.c:19` | `static int starts(ck_str a, const char *lit, size_t n)` |
| `trim` | function | `src/cookie.c:23` | `static ck_str trim(ck_str s)` |
| `add_rule` | function | `src/css.c:1135` | `static void add_rule(css_sheet *sh, const char *s, size_t ss, size_t se,                      siz...` |
| `add_rule_block` | function | `src/css.c:1145` | `static int add_rule_block(css_sheet *sh, const char *s, size_t ds, size_t de, css_drop_log *log)` |
| `anim_iters` | function | `src/css.c:119` | `int anim_iters(double d)` |
| `at_is_media` | function | `src/css.c:1269` | `static int at_is_media(const char *s, size_t i, size_t n)` |
| `at_keyword` | function | `src/css.c:1280` | `static int at_keyword(const char *s, size_t i, size_t n, const char *kw)` |
| `bg_alpha_of` | function | `src/css.c:58` | `int bg_alpha_of(const char *v)` |
| `bg_to_mask_slot` | function | `src/css.c:534` | `static int bg_to_mask_slot(int prop)` |
| `block_end` | function | `src/css.c:1247` | `static size_t block_end(const char *s, size_t open, size_t n)` |
| `collect_custom_props_scoped` | function | `src/css.c:1460` | `void collect_custom_props_scoped(const char *s, size_t start, size_t end,                        ...` |
| `cq_holds` | function | `src/css.c:1407` | `int cq_holds(const css_sheet *sheet, int id, const cmq_container *scope)` |
| `cq_register` | function | `src/css.c:1385` | `static int cq_register(css_sheet *sh, const char *text, size_t len, int max_w)` |
| `csel_substr` | function | `src/css.c:1320` | `return known && csel_substr(val, "var(", 1);` |
| `css_wide_keyword` | function | `src/css.c:46` | `int css_wide_keyword(const char *v)` |
| `emit_len` | function | `src/css.c:80` | `int emit_len(css_decl *dst, int cap, int slot, const char *val,                     int allow_aut...` |
| `emit_mask_image` | function | `src/css.c:576` | `int emit_mask_image(const char *prop, const char *val, css_decl *dst, int cap,                   ...` |
| `emit_spacing` | function | `src/css.c:171` | `int emit_spacing(css_decl *dst, int cap, int slot, const char *val)` |
| `expand_background` | function | `src/css.c:75` | `int expand_background(const char *val, css_decl *dst, int cap,                              char ...` |
| `expand_background_layer` | function | `src/css.c:464` | `int expand_background_layer(const char *val, css_decl *dst, int cap)` |
| `expand_bg_image` | function | `src/css.c:70` | `int expand_bg_image(const char *val, css_decl *dst, int cap,                            char (*ur...` |
| `expand_box2` | function | `src/css.c:90` | `int expand_box2(const char *val, int slot_start, int slot_end,                        int allow_a...` |
| `expand_box4` | function | `src/css.c:85` | `int expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg,                    ...` |
| `expand_grid_template_cols` | function | `src/css.c:153` | `int expand_grid_template_cols(const char *val, css_decl *dst, int cap)` |
| `expand_mask_geometry` | function | `src/css.c:557` | `int expand_mask_geometry(const char *prop, const char *val, css_decl *dst, int cap)` |
| `expand_shadow` | function | `src/css.c:172` | `int expand_shadow(const char *val, css_decl *dst, int cap)` |
| `expand_valign` | function | `src/css.c:162` | `int expand_valign(const char *val, css_decl *dst, int cap)` |
| `interp_accent_color` | function | `src/css.c:679` | `int interp_accent_color(const char *v)` |
| `interp_align` | function | `src/css.c:112` | `int interp_align(const char *v)` |
| `interp_appearance` | function | `src/css.c:393` | `int interp_appearance(const char *v)` |
| `interp_aspect_ratio` | function | `src/css.c:168` | `int interp_aspect_ratio(const char *v, int *num, int *den)` |
| `interp_backface_visibility` | function | `src/css.c:842` | `int interp_backface_visibility(const char *v)` |
| `interp_bg` | function | `src/css.c:62` | `int interp_bg(const char *v)` |
| `interp_bg_attachment` | function | `src/css.c:617` | `int interp_bg_attachment(const char *v)` |
| `interp_bg_clip` | function | `src/css.c:602` | `int interp_bg_clip(const char *v)` |
| `interp_bg_origin` | function | `src/css.c:610` | `int interp_bg_origin(const char *v)` |
| `interp_bg_repeat` | function | `src/css.c:423` | `static int interp_bg_repeat(const char *v)` |
| `interp_bg_repeat2` | function | `src/css.c:434` | `int interp_bg_repeat2(const char *v)` |
| `interp_bg_size` | function | `src/css.c:595` | `int interp_bg_size(const char *v)` |
| `interp_border_collapse` | function | `src/css.c:301` | `int interp_border_collapse(const char *v)` |
| `interp_border_style` | function | `src/css.c:865` | `int interp_border_style(const char *v)` |
| `interp_boxsizing` | function | `src/css.c:185` | `int interp_boxsizing(const char *v)` |
| `interp_caption_side` | function | `src/css.c:342` | `int interp_caption_side(const char *v)` |
| `interp_caret_color` | function | `src/css.c:381` | `int interp_caret_color(const char *v)` |
| `interp_clear` | function | `src/css.c:198` | `int interp_clear(const char *v)` |
| `interp_color` | function | `src/css.c:33` | `int interp_color(const char *v)` |
| `interp_color_scheme` | function | `src/css.c:666` | `int interp_color_scheme(const char *v)` |
| `interp_contain` | function | `src/css.c:630` | `int interp_contain(const char *v)` |
| `interp_content_visibility` | function | `src/css.c:651` | `int interp_content_visibility(const char *v)` |
| `interp_cursor` | function | `src/css.c:247` | `int interp_cursor(const char *v)` |
| `interp_direction` | function | `src/css.c:169` | `int interp_direction(const char *v)` |
| `interp_display` | function | `src/css.c:141` | `int interp_display(const char *v)` |
| `interp_empty_cells` | function | `src/css.c:335` | `int interp_empty_cells(const char *v)` |
| `interp_float` | function | `src/css.c:191` | `int interp_float(const char *v)` |
| `interp_font_kerning` | function | `src/css.c:777` | `int interp_font_kerning(const char *v)` |
| `interp_font_stretch` | function | `src/css.c:792` | `int interp_font_stretch(const char *v)` |
| `interp_font_variant` | function | `src/css.c:356` | `int interp_font_variant(const char *v)` |
| `interp_fontfamily` | function | `src/css.c:159` | `int interp_fontfamily(const char *v)` |
| `interp_fontsize_ex` | function | `src/css.c:116` | `int interp_fontsize_ex(const char *v, int *abs_out)` |
| `interp_forced_color_adjust` | function | `src/css.c:690` | `int interp_forced_color_adjust(const char *v)` |
| `interp_gap` | function | `src/css.c:145` | `int interp_gap(const char *v)` |
| `interp_hyphens` | function | `src/css.c:364` | `int interp_hyphens(const char *v)` |
| `interp_image_rendering` | function | `src/css.c:658` | `int interp_image_rendering(const char *v)` |
| `interp_isolation` | function | `src/css.c:624` | `int interp_isolation(const char *v)` |
| `interp_justify` | function | `src/css.c:149` | `int interp_justify(const char *v)` |
| `interp_len` | function | `src/css.c:95` | `int interp_len(const char *v, int allow_auto, int *out)` |
| `interp_lineheight` | function | `src/css.c:125` | `int interp_lineheight(const char *v)` |
| `interp_list_style_pos` | function | `src/css.c:771` | `int interp_list_style_pos(const char *v)` |
| `interp_liststyle` | function | `src/css.c:170` | `int interp_liststyle(const char *v)` |
| `interp_lp` | function | `src/css.c:99` | `int interp_lp(const char *v, int allow_auto, int allow_pct,                      int *out_px, int...` |
| `interp_mix_blend_mode` | function | `src/css.c:697` | `int interp_mix_blend_mode(const char *v)` |
| `interp_object_fit` | function | `src/css.c:762` | `int interp_object_fit(const char *v)` |
| `interp_object_pos` | function | `src/css.c:720` | `int interp_object_pos(const char *v)` |
| `interp_opacity` | function | `src/css.c:161` | `int interp_opacity(const char *v)` |
| `interp_overflow` | function | `src/css.c:215` | `int interp_overflow(const char *v)` |
| `interp_overflow_wrap` | function | `src/css.c:293` | `int interp_overflow_wrap(const char *v)` |
| `interp_overscroll_behavior` | function | `src/css.c:835` | `int interp_overscroll_behavior(const char *v)` |
| `interp_pointer_events` | function | `src/css.c:411` | `int interp_pointer_events(const char *v)` |
| `interp_position` | function | `src/css.c:176` | `int interp_position(const char *v)` |
| `interp_print_color_adjust` | function | `src/css.c:684` | `int interp_print_color_adjust(const char *v)` |
| `interp_resize` | function | `src/css.c:805` | `int interp_resize(const char *v)` |
| `interp_scroll_behavior` | function | `src/css.c:813` | `int interp_scroll_behavior(const char *v)` |
| `interp_style` | function | `src/css.c:133` | `int interp_style(const char *v)` |
| `interp_table_layout` | function | `src/css.c:349` | `int interp_table_layout(const char *v)` |
| `interp_tabsize` | function | `src/css.c:165` | `int interp_tabsize(const char *v)` |
| `interp_text_overflow` | function | `src/css.c:279` | `int interp_text_overflow(const char *v)` |
| `interp_text_rendering` | function | `src/css.c:784` | `int interp_text_rendering(const char *v)` |
| `interp_textdeco` | function | `src/css.c:137` | `int interp_textdeco(const char *v)` |
| `interp_textdeco_style` | function | `src/css.c:166` | `int interp_textdeco_style(const char *v)` |
| `interp_textdeco_thickness` | function | `src/css.c:167` | `int interp_textdeco_thickness(const char *v)` |
| `interp_texttransform` | function | `src/css.c:160` | `int interp_texttransform(const char *v)` |
| `interp_transition_property` | function | `src/css.c:163` | `int interp_transition_property(const char *v)` |
| `interp_user_select` | function | `src/css.c:372` | `int interp_user_select(const char *v)` |
| `interp_visibility` | function | `src/css.c:208` | `int interp_visibility(const char *v)` |
| `interp_weight` | function | `src/css.c:129` | `int interp_weight(const char *v)` |
| `interp_whitespace` | function | `src/css.c:164` | `int interp_whitespace(const char *v)` |
| `interp_word_break` | function | `src/css.c:285` | `int interp_word_break(const char *v)` |
| `interpret_decls` | function | `src/css.c:1025` | `size_t interpret_decls(const char *s, size_t n, css_decl *dst, size_t cap,                       ...` |
| `layer` | function | `src/css.c:455` | `* first layer (the one painted) -- so `background: url(x) no-repeat` stops tiling  * and a later ...` |
| `layer_register` | function | `src/css.c:1421` | `static int layer_register(css_sheet *sh, const char *s, size_t a, size_t b,                      ...` |
| `lp_can_be_nonneg` | function | `src/css.c:104` | `int lp_can_be_nonneg(int px_val, int pct_pm)` |
| `next_ws_token` | function | `src/css.c:108` | `int next_ws_token(const char **p, char *tok, size_t cap)` |
| `number` | function | `src/css.c:310` | `* number (no unit) as px (common in shorthand context like "10 5"). */ int interp_border_spacing(...` |
| `parse_block` | function | `src/css.c:1542` | `void parse_block(css_sheet *sh, const char *s, size_t start, size_t end,                         ...` |
| `parse_color` | function | `src/css.c:29` | `static int parse_color(const char *v)` |
| `parse_num` | function | `src/css.c:18` | `int parse_num(const char *s, double *out, const char **endp)` |
| `push_sel` | function | `src/css.c:1089` | `static int push_sel(css_sheet *sh, css_sel *sel)` |
| `push_selectors` | function | `src/css.c:1112` | `static void push_selectors(css_sheet *sh, const char *s, size_t ss, size_t se)` |
| `remap_to_mask` | function | `src/css.c:548` | `static int remap_to_mask(css_decl *dst, int n)` |
| `sheet_pools_reserve` | function | `src/css.c:1083` | `static void sheet_pools_reserve(css_sheet *sh)` |
| `sheet_viewport` | function | `src/css.c:1014` | `void sheet_viewport(const css_sheet *sheet, double *w, double *h)` |
| `skip_at_rule` | function | `src/css.c:1231` | `static size_t skip_at_rule(const char *s, size_t i, size_t n)` |
| `supports_decl_ok` | function | `src/css.c:1310` | `static int supports_decl_ok(void *ctx, const char *prop, const char *val)` |
| `supports_matches` | function | `src/css.c:1332` | `static int supports_matches(const char *s, size_t a, size_t b)` |
| `supports_selector_ok` | function | `src/css.c:1323` | `static int supports_selector_ok(void *ctx, const char *sel)` |
| `CAR_TEXT_MAX` | macro | `src/css_atrule.c:14` | `#define CAR_TEXT_MAX` |
| `car_effective_spec` | function | `src/css_atrule.c:183` | `int car_effective_spec(int spec, int layer, int important)` |
| `car_layer_rank` | function | `src/css_atrule.c:149` | `int car_layer_rank(car_layers *L, const char *name, size_t len)` |
| `car_supports` | function | `src/css_atrule.c:142` | `int car_supports(const char *s, size_t a, size_t b, const car_ops *ops)` |
| `close_paren` | function | `src/css_atrule.c:34` | `static size_t close_paren(const char *s, size_t open, size_t b)` |
| `copy_trimmed` | function | `src/css_atrule.c:55` | `static int copy_trimmed(const char *s, size_t a, size_t b, char *dst, size_t cap, int lower)` |
| `css_defang_origin` | function | `src/css_atrule.c:172` | `size_t css_defang_origin(char *s, size_t n)` |
| `eval_condition` | function | `src/css_atrule.c:115` | `static int eval_condition(const char *s, size_t a, size_t b, const car_ops *ops,                 ...` |
| `eval_declaration` | function | `src/css_atrule.c:69` | `static int eval_declaration(const char *s, size_t a, size_t b, const car_ops *ops, int *ok)` |
| `eval_in_parens` | function | `src/css_atrule.c:86` | `static int eval_in_parens(const char *s, size_t *i, size_t b, const car_ops *ops,                ...` |
| `keyword_at` | function | `src/css_atrule.c:24` | `static int keyword_at(const char *s, size_t i, size_t b, const char *kw)` |
| `skip_ws` | function | `src/css_atrule.c:18` | `static size_t skip_ws(const char *s, size_t i, size_t b)` |
| `AUTO_REJECT` | macro | `src/css_box.c:1499` | `#define AUTO_REJECT` |
| `AUTO_RESET` | macro | `src/css_box.c:1501` | `#define AUTO_RESET` |
| `AUTO_RESET_NONE` | macro | `src/css_box.c:1505` | `#define AUTO_RESET_NONE` |
| `AUTO_VALUE` | macro | `src/css_box.c:1500` | `#define AUTO_VALUE` |
| `CSS_CALC_MAX_DEPTH` | macro | `src/css_box.c:817` | `#define CSS_CALC_MAX_DEPTH` |
| `CSS_MATHFN_MAX_ARGS` | macro | `src/css_box.c:821` | `#define CSS_MATHFN_MAX_ARGS` |
| `RELATIVE` | function | `src/css_box.c:64` | `* or RELATIVE (of the inherited size). Absolute: px/pt/rem/viewport units and the * absolute keywords. Relative: em...` |
| `accepts` | function | `src/css_box.c:809` | `* itself accepts (no %: this engine has no containing block to resolve it * against, so calc() cannot reach further...` |
| `calc_eval_em` | function | `src/css_box.c:1094` | `static int calc_eval_em(const char *v, size_t vlen, double *out_em)` |
| `calc_eval_full` | function | `src/css_box.c:1080` | `static int calc_eval_full(const char *v, size_t vlen, double *out_px, double *out_em,            ...` |
| `calc_expr` | function | `src/css_box.c:1058` | `static int calc_expr(calc_parser *p, calc_val *out, int depth)` |
| `calc_fn_kind` | function | `src/css_box.c:1154` | `static int calc_fn_kind(calc_parser *p)` |
| `calc_match_fn` | function | `src/css_box.c:851` | `static int calc_match_fn(calc_parser *p, const char *name)` |
| `calc_mathfn` | function | `src/css_box.c:907` | `static int calc_mathfn(calc_parser *p, calc_val *out, int depth, int kind)` |
| `calc_parser` | struct | `src/css_box.c:842` | `` |
| `calc_piecewise` | function | `src/css_box.c:878` | `static double calc_piecewise(const calc_val *args, int nargs, int want_pct)` |
| `calc_skip_ws` | function | `src/css_box.c:844` | `static void calc_skip_ws(calc_parser *p)` |
| `calc_term` | function | `src/css_box.c:1031` | `static int calc_term(calc_parser *p, calc_val *out, int depth)` |
| `calc_unwrap` | function | `src/css_box.c:1102` | `static int calc_unwrap(const char *s, size_t *inner_start, size_t *inner_len)` |
| `calc_val` | struct | `src/css_box.c:839` | `` |
| `calc_winner` | function | `src/css_box.c:889` | `static int calc_winner(const calc_val *args, int nargs, int kind, double basis)` |
| `cb_clip_inset` | function | `src/css_box.c:1392` | `int cb_clip_inset(const char *val, int px[4], int pm[4])` |
| `cb_copy_trim` | function | `src/css_box.c:26` | `static size_t cb_copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)` |
| `cb_emit_len` | function | `src/css_box.c:1530` | `int cb_emit_len(css_decl *dst, int cap, int slot, const char *val,                     int allow_...` |
| `cb_expand_box2` | function | `src/css_box.c:1704` | `int cb_expand_box2(const char *val, int slot_start, int slot_end,                        int allo...` |
| `cb_expand_grid_auto_cols` | function | `src/css_box.c:580` | `int cb_expand_grid_auto_cols(const char *v, css_decl *dst, int cap)` |
| `cb_expand_grid_template_cols` | function | `src/css_box.c:723` | `int cb_expand_grid_template_cols(const char *val, css_decl *dst, int cap)` |
| `cb_expand_grid_template_rows` | function | `src/css_box.c:749` | `int cb_expand_grid_template_rows(const char *val, css_decl *dst, int cap)` |
| `cb_interp_align` | function | `src/css_box.c:55` | `int cb_interp_align(const char *v)` |
| `cb_interp_display` | function | `src/css_box.c:248` | `int cb_interp_display(const char *v)` |
| `cb_interp_fontsize_ex` | function | `src/css_box.c:77` | `int cb_interp_fontsize_ex(const char *v, int *abs_out)` |
| `cb_interp_gap` | function | `src/css_box.c:332` | `int cb_interp_gap(const char *v)` |
| `cb_interp_justify` | function | `src/css_box.c:339` | `int cb_interp_justify(const char *v)` |
| `cb_interp_len` | function | `src/css_box.c:1278` | `int cb_interp_len(const char *v, int allow_auto, int *out)` |
| `cb_interp_len_px` | function | `src/css_box.c:1271` | `int cb_interp_len_px(const char *v, double *px)` |
| `cb_interp_lineheight` | function | `src/css_box.c:150` | `int cb_interp_lineheight(const char *v)` |
| `cb_interp_lp` | function | `src/css_box.c:1426` | `int cb_interp_lp(const char *v, int allow_auto, int allow_pct,                      int *out_px, ...` |
| `cb_interp_style` | function | `src/css_box.c:218` | `int cb_interp_style(const char *v)` |
| `cb_interp_textdeco` | function | `src/css_box.c:228` | `int cb_interp_textdeco(const char *v)` |
| `cb_interp_weight` | function | `src/css_box.c:208` | `int cb_interp_weight(const char *v)` |
| `cb_length_px` | function | `src/css_box.c:50` | `int cb_length_px(const char *v, double *px)` |
| `cb_lineheight_is_length` | function | `src/css_box.c:199` | `int cb_lineheight_is_length(const char *v, int line)` |
| `cb_math_bounds` | function | `src/css_box.c:1169` | `int cb_math_bounds(const char *v, cb_lp3 *mid, cb_lp3 *lo, cb_lp3 *hi)` |
| `cb_math_length_px` | function | `src/css_box.c:1262` | `int cb_math_length_px(const char *v, double *px)` |
| `cb_math_pick` | function | `src/css_box.c:1223` | `int cb_math_pick(const char *prop, const char *v, double vw, double vh, char *out, size_t cap)` |
| `cb_parse_num` | function | `src/css_box.c:14` | `static int cb_parse_num(const char *s, double *out, const char **endp)` |
| `cb_starts_with_ci` | function | `src/css_box.c:371` | `static int cb_starts_with_ci(const char *s, const char *pre)` |
| `cb_value_em_milli` | function | `src/css_box.c:1357` | `int cb_value_em_milli(const char *v)` |
| `cb_wide_keyword` | function | `src/css_box.c:19` | `static int cb_wide_keyword(const char *v)` |
| `col_size_of` | function | `src/css_box.c:418` | `static int col_size_of(const char *tok)` |
| `count_one_repeat` | function | `src/css_box.c:478` | `static int count_one_repeat(const char *s, size_t tokstart, size_t toklen,                       ...` |
| `count_tracks` | function | `src/css_box.c:377` | `static int count_tracks(const char *s, size_t n)` |
| `expand_auto_fill` | function | `src/css_box.c:645` | `static int expand_auto_fill(const char *val, css_decl *dst, int cap)` |
| `font_units` | function | `src/css_box.c:73` | `static int font_units(double ratio)` |
| `interp_len` | function | `src/css_box.c:1631` | `* this file that might hand a token to interp_len (transitively: margin/padding/  * inset, flex-b...` |
| `lp3_of` | function | `src/css_box.c:1161` | `static cb_lp3 lp3_of(const calc_val *c)` |
| `pct_slot_of` | function | `src/css_box.c:1307` | `static int pct_slot_of(int slot)` |
| `pick_basis` | function | `src/css_box.c:1207` | `static double pick_basis(const char *prop, double vw, double vh)` |
| `px` | type_alias | `src/css_box.c:839` | `typedef struct calc_val { double px;` |
| `repeat` | function | `src/css_box.c:360` | `* repeat(<positive-integer>, <track-list>) into (count * tracks-in-pattern). * repeat(auto-fill\|...) /...` |
| `resolve` | function | `src/css_box.c:416` | `* only columns resolve (spec/grid_tracks.md). */ static int track_size_of(const char *tok);` |
| `term` | function | `src/css_box.c:1433` | `* the same expression and failed closed on the percentage term (its property * may not accept one);` |
| `track_min_of` | function | `src/css_box.c:607` | `static int track_min_of(const char *tok)` |
| `track_minmax_min` | function | `src/css_box.c:385` | `static int track_minmax_min(const char *tok)` |
| `track_size_of` | function | `src/css_box.c:448` | `static int track_size_of(const char *tok)` |
| `walk_tracks` | function | `src/css_box.c:525` | `static int walk_tracks(const char *s, size_t n, int *sizes, int *mins, int szcap, int *pos)` |
| `NULL` | function | `src/css_cascade.c:644` | `* Sheet can be NULL (inline style, no @keyframes). */ void css_resolve_anim_keyframes(css_style *...` |
| `apply_rule` | function | `src/css_cascade.c:146` | `static void apply_rule(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,               ...` |
| `apply_var_source` | function | `src/css_cascade.c:107` | `static void apply_var_source(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,         ...` |
| `cand_cmp` | function | `src/css_cascade.c:17` | `static int cand_cmp(const void *pa, const void *pb)` |
| `cq_container_box` | function | `src/css_cascade.c:81` | `static void cq_container_box(const css_element *el, double *w, double *h)` |
| `cq_resolve_text` | function | `src/css_cascade.c:94` | `static int cq_resolve_text(char *v, size_t cap, const css_element *el, const css_sheet *sheet)` |
| `css_custom_value` | function | `src/css_cascade.c:718` | `int css_custom_value(const css_sheet *sheet, const cvr_chain *vars, const char *name, char *out, ...` |
| `css_font_face_at` | function | `src/css_cascade.c:680` | `int css_font_face_at(const css_sheet *sheet, size_t i,                      char *family, size_t ...` |
| `css_font_face_count` | function | `src/css_cascade.c:676` | `size_t css_font_face_count(const css_sheet *sheet)` |
| `css_parse_inline` | function | `src/css_cascade.c:690` | `css_style css_parse_inline(const char *style, size_t len)` |
| `css_resolve` | function | `src/css_cascade.c:620` | `css_style css_resolve(const css_sheet *sheet, const char *tag, const char *id,                   ...` |
| `css_resolve_anim_keyframes` | function | `src/css_cascade.c:14` | `void css_resolve_anim_keyframes(css_style *s, const css_sheet *sheet);` |
| `css_resolve_el` | function | `src/css_cascade.c:277` | `css_style css_resolve_el(const css_sheet *sheet, const css_element *el,                          ...` |
| `css_resolve_el_ex` | function | `src/css_cascade.c:282` | `css_style css_resolve_el_ex(const css_sheet *sheet, const css_element *el,                       ...` |
| `css_resolve_pseudo` | function | `src/css_cascade.c:298` | `css_style css_resolve_pseudo(const css_sheet *sheet, const css_element *el, int which)` |
| `css_sheet_state_hit` | function | `src/css_cascade.c:712` | `int css_sheet_state_hit(const css_sheet *sheet, unsigned bits, const css_element *el)` |
| `css_sheet_uses_containers` | function | `src/css_cascade.c:694` | `int css_sheet_uses_containers(const css_sheet *sheet)` |
| `css_sheet_uses_counters` | function | `src/css_cascade.c:702` | `int css_sheet_uses_counters(const css_sheet *sheet)` |
| `fold_font_relative` | function | `src/css_cascade.c:194` | `static void fold_font_relative(css_style *o, int *wi, int *ws, int *wo,                          ...` |
| `fold_size_bounds` | function | `src/css_cascade.c:257` | `static void fold_size_bounds(css_style *o, const int *wi, const int *ws, const int *wo,          ...` |
| `lp_at` | function | `src/css_cascade.c:241` | `static double lp_at(int px, int pm, double basis)` |
| `meet_bound` | function | `src/css_cascade.c:248` | `static void meet_bound(int *px, int *pm, const int bound[2], int is_max, double basis)` |
| `pseudo_of` | function | `src/css_cascade.c:289` | `static int pseudo_of(int which)` |
| `resolve_core` | function | `src/css_cascade.c:309` | `static css_style resolve_core(const css_sheet *sheet, const css_element *el,                     ...` |
| `CCH_ATTR_BUF` | macro | `src/css_chain.c:26` | `#define CCH_ATTR_BUF` |
| `CCH_ATTR_SPILL_MAX` | macro | `src/css_chain.c:27` | `#define CCH_ATTR_SPILL_MAX` |
| `CCH_CLASS_BUF` | macro | `src/css_chain.c:20` | `#define CCH_CLASS_BUF` |
| `CCH_CLASS_SPILL_MAX` | macro | `src/css_chain.c:24` | `#define CCH_CLASS_SPILL_MAX` |
| `CCH_ID_MAX` | macro | `src/css_chain.c:19` | `#define CCH_ID_MAX` |
| `CCH_MAX_ATTRS` | macro | `src/css_chain.c:25` | `#define CCH_MAX_ATTRS` |
| `CCH_MAX_CLASSES` | macro | `src/css_chain.c:21` | `#define CCH_MAX_CLASSES` |
| `CCH_TAG_MAX` | macro | `src/css_chain.c:18` | `#define CCH_TAG_MAX` |
| `capture_attrs` | function | `src/css_chain.c:121` | `static void capture_attrs(cch_node *node, lxb_dom_element_t *e)` |
| `cch_element_matches` | function | `src/css_chain.c:565` | `int cch_element_matches(lxb_dom_element_t *el, const css_sel *sel)` |
| `cch_element_matches_any` | function | `src/css_chain.c:569` | `int cch_element_matches_any(lxb_dom_element_t *el, const css_sel *sels, size_t n)` |
| `cch_element_matches_any_in` | function | `src/css_chain.c:573` | `int cch_element_matches_any_in(lxb_dom_element_t *el, const css_sel *sels, size_t n,             ...` |
| `cch_element_style` | function | `src/css_chain.c:545` | `css_style cch_element_style(lxb_dom_element_t *el, const css_sheet *sheet)` |
| `cch_element_style_path` | function | `src/css_chain.c:473` | `css_style cch_element_style_path(cch_path *pa, lxb_dom_element_t *el, const css_sheet *sheet,    ...` |
| `cch_element_style_vars` | function | `src/css_chain.c:400` | `css_style cch_element_style_vars(lxb_dom_element_t *el, const css_sheet *sheet,                  ...` |
| `cch_node` | struct | `src/css_chain.c:31` | `` |
| `cch_path` | struct | `src/css_chain.c:441` | `` |
| `cch_path_free` | function | `src/css_chain.c:466` | `void cch_path_free(cch_path *pa)` |
| `cch_path_new` | function | `src/css_chain.c:455` | `cch_path *cch_path_new(void)` |
| `cch_path_on_style` | function | `src/css_chain.c:449` | `void cch_path_on_style(cch_path *p, cch_style_fn fn, void *ctx)` |
| `cch_pseudo_style` | function | `src/css_chain.c:529` | `css_style cch_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet, int which,             ...` |
| `cch_set_target` | function | `src/css_chain.c:587` | `int cch_set_target(lxb_dom_node_t *doc_node, lxb_dom_element_t *el)` |
| `cch_state_matters` | function | `src/css_chain.c:605` | `int cch_state_matters(const css_sheet *sheet, const cch_state *was, const cch_state *now)` |
| `cch_state_of` | function | `src/css_chain.c:596` | `cch_state *cch_state_of(lxb_dom_node_t *doc_node)` |
| `chain` | function | `src/css_chain.c:349` | `* the ancestor chain (for descendant/child combinators), nth/nsib on every node * (so a zebra `tr:nth-child(even)...` |
| `cls_space` | function | `src/css_chain.c:53` | `static int cls_space(char c)` |
| `count_children` | function | `src/css_chain.c:300` | `static int count_children(lxb_dom_node_t *n)` |
| `demand` | function | `src/css_chain.c:351` | `* siblings of any of them load on demand (load_prev). Returns the subject css_element (&chain[0]....` |
| `element_style_ls` | function | `src/css_chain.c:407` | `static css_style element_style_ls(lxb_dom_element_t *el, const css_sheet *sheet,                 ...` |
| `fill_css_node` | function | `src/css_chain.c:186` | `static void fill_css_node(lxb_dom_element_t *e, cch_node *node)` |
| `fill_structure` | function | `src/css_chain.c:308` | `static void fill_structure(lxb_dom_node_t *n, css_element *e)` |
| `load_prev` | function | `src/css_chain.c:317` | `static const css_element *load_prev(const css_element *e)` |
| `matches_in` | function | `src/css_chain.c:550` | `static int matches_in(lxb_dom_element_t *el, const css_sel *sel, lxb_dom_element_t *scope)` |
| `path_truncate` | function | `src/css_chain.c:459` | `static void path_truncate(cch_path *pa, int keep)` |
| `release_node` | function | `src/css_chain.c:100` | `static void release_node(cch_node *node)` |
| `release_nodes` | function | `src/css_chain.c:114` | `static void release_nodes(cch_node *nodes, int n)` |
| `shadow_top_encapsulated` | function | `src/css_chain.c:176` | `static int shadow_top_encapsulated(const lxb_dom_node_t *n)` |
| `sibling_position` | function | `src/css_chain.c:254` | `static void sibling_position(lxb_dom_node_t *n, int *nth, int *nsib)` |
| `sibling_type_position` | function | `src/css_chain.c:272` | `static void sibling_type_position(lxb_dom_node_t *n, int *nth, int *nsib)` |
| `tag` | type_alias | `src/css_chain.c:31` | `typedef struct cch_node { char tag[CCH_TAG_MAX];` |
| `CC_CALC_DEPTH` | macro | `src/css_color.c:221` | `#define CC_CALC_DEPTH` |
| `CC_CHANNEL_MAX` | macro | `src/css_color.c:23` | `#define CC_CHANNEL_MAX` |
| `CC_HSL_SCALE` | macro | `src/css_color.c:32` | `#define CC_HSL_SCALE` |
| `CC_NUMBER_MAX_DIGITS` | macro | `src/css_color.c:29` | `#define CC_NUMBER_MAX_DIGITS` |
| `CC_PERCENT_MAX` | macro | `src/css_color.c:24` | `#define CC_PERCENT_MAX` |
| `CC_PI` | macro | `src/css_color.c:577` | `#define CC_PI` |
| `CC_TOKEN_MAX` | macro | `src/css_color.c:20` | `#define CC_TOKEN_MAX` |
| `ascii_lower` | function | `src/css_color.c:119` | `static int ascii_lower(int c)` |
| `cc_cexpr` | function | `src/css_color.c:269` | `static int cc_cexpr(cc_cp *c, cc_cv *out, int depth)` |
| `cc_cfactor` | function | `src/css_color.c:229` | `static int cc_cfactor(cc_cp *c, cc_cv *out, int depth)` |
| `cc_cp` | struct | `src/css_color.c:224` | `` |
| `cc_cterm` | function | `src/css_color.c:250` | `static int cc_cterm(cc_cp *c, cc_cv *out, int depth)` |
| `cc_cv` | struct | `src/css_color.c:223` | `` |
| `cc_cws` | function | `src/css_color.c:226` | `static void cc_cws(cc_cp *c)` |
| `cc_fold_calc` | function | `src/css_color.c:285` | `static int cc_fold_calc(const char **b, const char **e, char *buf, size_t cap)` |
| `cc_named` | struct | `src/css_color.c:34` | `` |
| `cc_pack` | function | `src/css_color.c:768` | `int cc_pack(cc_rgb c)` |
| `cc_parse` | function | `src/css_color.c:728` | `cc_status cc_parse(const char *token, cc_rgb *out)` |
| `cc_round` | function | `src/css_color.c:305` | `static long cc_round(double v)` |
| `cc_unpack` | function | `src/css_color.c:772` | `cc_rgb cc_unpack(int packed)` |
| `hex_val` | function | `src/css_color.c:123` | `static int hex_val(int c)` |
| `lab_comp` | function | `src/css_color.c:581` | `static int lab_comp(const char *b, const char *e, double pct_ref, int is_hue, double *out)` |
| `lab_to_rgb` | function | `src/css_color.c:627` | `static void lab_to_rgb(double L, double a, double b, cc_rgb *out)` |
| `named_cmp` | function | `src/css_color.c:681` | `static int named_cmp(const void *key, const void *element)` |
| `normalize` | function | `src/css_color.c:132` | `static int normalize(const char *token, char *out)` |
| `oklab_to_rgb` | function | `src/css_color.c:616` | `static void oklab_to_rgb(double L, double a, double b, cc_rgb *out)` |
| `parse_component` | function | `src/css_color.c:310` | `static int parse_component(const char *b, const char *e, int is_alpha, int *out)` |
| `parse_func` | function | `src/css_color.c:508` | `static int parse_func(const char *s, cc_rgb *out)` |
| `parse_hex` | function | `src/css_color.c:146` | `static int parse_hex(const char *s, cc_rgb *out)` |
| `parse_hsl_comp` | function | `src/css_color.c:343` | `static int parse_hsl_comp(const char *b, const char *e, int is_hue, int *out)` |
| `parse_lab_family` | function | `src/css_color.c:643` | `static int parse_lab_family(const char *s, cc_rgb *out)` |
| `parse_named` | function | `src/css_color.c:715` | `static int parse_named(const char *s, cc_rgb *out)` |
| `span` | function | `src/css_color.c:431` | `* span (when a slash is present) into ab/ae, and returns the component count,  * or -1. Bounded: ...` |
| `srgb_encode` | function | `src/css_color.c:609` | `static unsigned char srgb_encode(double lin)` |
| `strncmp` | function | `src/css_color.c:743` | `strncmp(buf, "oklab(", 6) == 0 \|\| strncmp(buf, "oklch(", 6) == 0)` |
| `v` | type_alias | `src/css_color.c:222` | `typedef struct cc_cv { double v;` |
| `CCM_NPROPS` | macro | `src/css_computed.c:381` | `#define CCM_NPROPS` |
| `LEN_FIELD` | macro | `src/css_computed.c:276` | `#define LEN_FIELD(NAME, FIELD, UNSET)` |
| `LP_FIELD` | macro | `src/css_computed.c:300` | `#define LP_FIELD(NAME, FIELD, SLOT, UNSET)` |
| `NAME` | function | `src/css_computed.c:277` | `static size_t NAME(const ccm_input *in, char *out, size_t cap)` |
| `NAME` | function | `src/css_computed.c:301` | `static size_t NAME(const ccm_input *in, char *out, size_t cap)` |
| `ccm_get` | function | `src/css_computed.c:383` | `size_t ccm_get(const ccm_input *in, const char *prop, char *out, size_t cap)` |
| `ccm_prop` | struct | `src/css_computed.c:349` | `` |
| `ccm_property_count` | function | `src/css_computed.c:396` | `size_t ccm_property_count(void)` |
| `ccm_property_name` | function | `src/css_computed.c:398` | `const char *ccm_property_name(size_t i)` |
| `ccm_ua_display` | function | `src/css_computed.c:57` | `const char *ccm_ua_display(const char *tag)` |
| `f_align_items` | function | `src/css_computed.c:175` | `static size_t f_align_items(const ccm_input *in, char *out, size_t cap)` |
| `f_background_color` | function | `src/css_computed.c:249` | `static size_t f_background_color(const ccm_input *in, char *out, size_t cap)` |
| `f_border_bottom_style` | function | `src/css_computed.c:329` | `static size_t f_border_bottom_style(const ccm_input *in, char *out, size_t cap)` |
| `f_border_left_style` | function | `src/css_computed.c:332` | `static size_t f_border_left_style(const ccm_input *in, char *out, size_t cap)` |
| `f_border_right_style` | function | `src/css_computed.c:326` | `static size_t f_border_right_style(const ccm_input *in, char *out, size_t cap)` |
| `f_border_style` | function | `src/css_computed.c:270` | `static size_t f_border_style(int v, char *out, size_t cap)` |
| `f_border_top_style` | function | `src/css_computed.c:323` | `static size_t f_border_top_style(const ccm_input *in, char *out, size_t cap)` |
| `f_box_sizing` | function | `src/css_computed.c:154` | `static size_t f_box_sizing(const ccm_input *in, char *out, size_t cap)` |
| `f_clear` | function | `src/css_computed.c:134` | `static size_t f_clear(const ccm_input *in, char *out, size_t cap)` |
| `f_color` | function | `src/css_computed.c:244` | `static size_t f_color(const ccm_input *in, char *out, size_t cap)` |
| `f_cursor` | function | `src/css_computed.c:181` | `static size_t f_cursor(const ccm_input *in, char *out, size_t cap)` |
| `f_display` | function | `src/css_computed.c:108` | `static size_t f_display(const ccm_input *in, char *out, size_t cap)` |
| `f_display_own` | function | `src/css_computed.c:85` | `static size_t f_display_own(const ccm_input *in, char *out, size_t cap)` |
| `f_flex_basis` | function | `src/css_computed.c:342` | `static size_t f_flex_basis(const ccm_input *in, char *out, size_t cap)` |
| `f_flex_direction` | function | `src/css_computed.c:159` | `static size_t f_flex_direction(const ccm_input *in, char *out, size_t cap)` |
| `f_flex_grow` | function | `src/css_computed.c:336` | `static size_t f_flex_grow(const ccm_input *in, char *out, size_t cap)` |
| `f_flex_shrink` | function | `src/css_computed.c:339` | `static size_t f_flex_shrink(const ccm_input *in, char *out, size_t cap)` |
| `f_flex_wrap` | function | `src/css_computed.c:164` | `static size_t f_flex_wrap(const ccm_input *in, char *out, size_t cap)` |
| `f_float` | function | `src/css_computed.c:129` | `static size_t f_float(const ccm_input *in, char *out, size_t cap)` |
| `f_font_family` | function | `src/css_computed.c:208` | `static size_t f_font_family(const ccm_input *in, char *out, size_t cap)` |
| `f_font_size` | function | `src/css_computed.c:232` | `static size_t f_font_size(const ccm_input *in, char *out, size_t cap)` |
| `f_font_style` | function | `src/css_computed.c:197` | `static size_t f_font_style(const ccm_input *in, char *out, size_t cap)` |
| `f_font_weight` | function | `src/css_computed.c:201` | `static size_t f_font_weight(const ccm_input *in, char *out, size_t cap)` |
| `f_gap` | function | `src/css_computed.c:311` | `static size_t f_gap(const ccm_input *in, char *out, size_t cap)` |
| `f_height` | function | `src/css_computed.c:296` | `static size_t f_height(const ccm_input *in, char *out, size_t cap)` |
| `f_justify` | function | `src/css_computed.c:169` | `static size_t f_justify(const ccm_input *in, char *out, size_t cap)` |
| `f_line_height` | function | `src/css_computed.c:238` | `static size_t f_line_height(const ccm_input *in, char *out, size_t cap)` |
| `f_opacity` | function | `src/css_computed.c:257` | `static size_t f_opacity(const ccm_input *in, char *out, size_t cap)` |
| `f_overflow_x` | function | `src/css_computed.c:139` | `static size_t f_overflow_x(const ccm_input *in, char *out, size_t cap)` |
| `f_overflow_y` | function | `src/css_computed.c:144` | `static size_t f_overflow_y(const ccm_input *in, char *out, size_t cap)` |
| `f_position` | function | `src/css_computed.c:119` | `static size_t f_position(const ccm_input *in, char *out, size_t cap)` |
| `f_text_align` | function | `src/css_computed.c:149` | `static size_t f_text_align(const ccm_input *in, char *out, size_t cap)` |
| `f_text_transform` | function | `src/css_computed.c:192` | `static size_t f_text_transform(const ccm_input *in, char *out, size_t cap)` |
| `f_visibility` | function | `src/css_computed.c:124` | `static size_t f_visibility(const ccm_input *in, char *out, size_t cap)` |
| `f_white_space` | function | `src/css_computed.c:187` | `static size_t f_white_space(const ccm_input *in, char *out, size_t cap)` |
| `f_width` | function | `src/css_computed.c:293` | `static size_t f_width(const ccm_input *in, char *out, size_t cap)` |
| `f_z_index` | function | `src/css_computed.c:265` | `static size_t f_z_index(const ccm_input *in, char *out, size_t cap)` |
| `put` | function | `src/css_computed.c:9` | `static size_t put(char *out, size_t cap, const char *s)` |
| `put_enum` | function | `src/css_computed.c:50` | `static size_t put_enum(char *out, size_t cap, int v, const char *const *names, size_t n,         ...` |
| `put_len` | function | `src/css_computed.c:37` | `static size_t put_len(char *out, size_t cap, int v, const char *unset_text)` |
| `put_lp` | function | `src/css_computed.c:43` | `static size_t put_lp(char *out, size_t cap, int v, int pm, const char *unset_text)` |
| `put_rgb` | function | `src/css_computed.c:26` | `static size_t put_rgb(char *out, size_t cap, int rgb, int alpha_pct)` |
| `put_size` | function | `src/css_computed.c:290` | `static size_t put_size(char *out, size_t cap, int v, int pm)` |
| `putf` | function | `src/css_computed.c:17` | `static size_t putf(char *out, size_t cap, const char *fmt, ...)` |
| `CNT_FIELD_SEP` | macro | `src/css_counter.c:14` | `#define CNT_FIELD_SEP` |
| `CNT_ITEM_END` | macro | `src/css_counter.c:13` | `#define CNT_ITEM_END` |
| `CNT_SEQ_MARK` | macro | `src/css_counter.c:12` | `#define CNT_SEQ_MARK` |
| `CNT_STR_MAX` | macro | `src/css_counter.c:16` | `#define CNT_STR_MAX` |
| `CNT_VALUE_LIMIT` | macro | `src/css_counter.c:15` | `#define CNT_VALUE_LIMIT` |
| `QS` | macro | `src/css_counter.c:469` | `#define QS` |
| `Q_9D` | macro | `src/css_counter.c:477` | `#define Q_9D` |
| `Q_9S` | macro | `src/css_counter.c:478` | `#define Q_9S` |
| `Q_A` | macro | `src/css_counter.c:473` | `#define Q_A` |
| `Q_D` | macro | `src/css_counter.c:470` | `#define Q_D` |
| `Q_G` | macro | `src/css_counter.c:472` | `#define Q_G` |
| `Q_L9` | macro | `src/css_counter.c:476` | `#define Q_L9` |
| `Q_LD` | macro | `src/css_counter.c:474` | `#define Q_LD` |
| `Q_LS` | macro | `src/css_counter.c:475` | `#define Q_LS` |
| `Q_S` | macro | `src/css_counter.c:471` | `#define Q_S` |
| `ci_eq` | function | `src/css_counter.c:34` | `static int ci_eq(const char *a, const char *b)` |
| `clampv` | function | `src/css_counter.c:393` | `static int clampv(long v)` |
| `cnt_format` | function | `src/css_counter.c:120` | `size_t cnt_format(int style, long value, char *out, size_t cap)` |
| `cnt_hash` | function | `src/css_counter.c:18` | `unsigned cnt_hash(const char *name, size_t len)` |
| `cnt_increment` | function | `src/css_counter.c:410` | `void cnt_increment(cnt_state *s, int depth, const cnt_decl *d, int n)` |
| `cnt_inst` | struct | `src/css_counter.c:375` | `` |
| `cnt_is_marker` | function | `src/css_counter.c:272` | `int cnt_is_marker(const char *s)` |
| `cnt_leave` | function | `src/css_counter.c:439` | `void cnt_leave(cnt_state *s, int depth)` |
| `cnt_parse_content` | function | `src/css_counter.c:299` | `int cnt_parse_content(const char *val, char *out, size_t cap)` |
| `cnt_parse_decls` | function | `src/css_counter.c:59` | `int cnt_parse_decls(const char *val, int dflt, cnt_decl out[CNT_MAX_DECL])` |
| `cnt_parse_quotes` | function | `src/css_counter.c:444` | `int cnt_parse_quotes(const char *val, char *out, size_t cap)` |
| `cnt_quotes` | function | `src/css_counter.c:505` | `void cnt_quotes(cnt_state *s, const char *quotes, const char *lang, size_t lang_len)` |
| `cnt_reset` | function | `src/css_counter.c:397` | `void cnt_reset(cnt_state *s, int depth, const cnt_decl *d, int n)` |
| `cnt_resolve` | function | `src/css_counter.c:527` | `size_t cnt_resolve(cnt_state *s, const char *marker, cnt_attr_fn attr, void *ctx,                ...` |
| `cnt_set` | function | `src/css_counter.c:425` | `void cnt_set(cnt_state *s, int depth, const cnt_decl *d, int n)` |
| `cnt_state` | struct | `src/css_counter.c:377` | `` |
| `cnt_state_free` | function | `src/css_counter.c:385` | `void cnt_state_free(cnt_state *s)` |
| `cnt_state_new` | function | `src/css_counter.c:384` | `cnt_state *cnt_state_new(void)` |
| `has_counter_fn` | function | `src/css_counter.c:289` | `static int has_counter_fn(const char *v)` |
| `has_quote_kw` | function | `src/css_counter.c:277` | `static int has_quote_kw(const char *v)` |
| `is_ident_char` | function | `src/css_counter.c:32` | `static int is_ident_char(unsigned char c)` |
| `is_ident_start` | function | `src/css_counter.c:29` | `static int is_ident_start(unsigned char c)` |
| `is_ws` | function | `src/css_counter.c:27` | `static int is_ws(char c)` |
| `lang_quotes` | function | `src/css_counter.c:494` | `static const char *lang_quotes(const char *lang, size_t len)` |
| `put` | function | `src/css_counter.c:102` | `static size_t put(char *out, size_t cap, size_t o, const char *s)` |

Next: [SYMBOLS_p15.md](SYMBOLS_p15.md)
