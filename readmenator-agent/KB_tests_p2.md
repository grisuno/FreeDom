# Subsystem: tests (page 2 of 15)
Previous: [KB_tests.md](KB_tests.md)

## tests/test_chrome_layout.c
- Doc: Suite for chrome_layout (spec/chrome_layout.md).
- Layer: testing
- Language: c
- Symbols:
  - `overlaps` (function, line 11) `static int overlaps(chl_rect a, chl_rect b)`
  - `cx` (function, line 16) `static double cx(chl_rect r)`
  - `cy` (function, line 17) `static double cy(chl_rect r)`
  - `test_rejects_bad_input` (function, line 19) `static void test_rejects_bad_input(void **state)`
  - `test_csd_single_tab` (function, line 31) `static void test_csd_single_tab(void **state)`
  - `test_ssd_has_no_window_buttons` (function, line 48) `static void test_ssd_has_no_window_buttons(void **state)`
  - `test_many_tabs_keep_minimum_and_drag` (function, line 58) `static void test_many_tabs_keep_minimum_and_drag(void **state)`
  - `test_close_buttons` (function, line 78) `static void test_close_buttons(void **state)`
  - `test_toolbar_hits` (function, line 100) `static void test_toolbar_hits(void **state)`
  - `test_bookmark_star` (function, line 126) `static void test_bookmark_star(void **state)`
  - `test_tab_fallback_title` (function, line 149) `static void test_tab_fallback_title(void **state)`
  - `test_tiny_and_hostile_widths` (function, line 170) `static void test_tiny_and_hostile_widths(void **state)`
  - `test_identity_table` (function, line 189) `static void test_identity_table(void **state)`
  - `test_identity_labels` (function, line 219) `static void test_identity_labels(void **state)`
  - `test_findbar` (function, line 229) `static void test_findbar(void **state)`
  - `test_hidden_tab_indicators` (function, line 270) `static void test_hidden_tab_indicators(void **state)`
  - `test_tab_drop_index` (function, line 308) `static void test_tab_drop_index(void **state)`
  - `test_tab_for_digit` (function, line 329) `static void test_tab_for_digit(void **state)`
  - `test_move_index` (function, line 342) `static void test_move_index(void **state)`
  - `test_action_buttons` (function, line 360) `static void test_action_buttons(void **state)`
  - `test_offer_chip` (function, line 389) `static void test_offer_chip(void **state)`
  - `main` (function, line 406) `int main(void)`
- Depends on: `include/chrome_layout.h`

## tests/test_clip_shape.c
- Doc: clip_shape (spec/clip_shape.md).
- Layer: testing
- Language: c
- Symbols:
  - `in` (function, line 12) `static int in(const char *t, double w, double h, double x, double y)`
  - `parses` (function, line 13) `static int parses(const char *t)`
  - `test_polygon` (function, line 15) `static void test_polygon(void **st)`
  - `test_fill_rule` (function, line 25) `static void test_fill_rule(void **st)`
  - `test_circle_and_ellipse` (function, line 35) `static void test_circle_and_ellipse(void **st)`
  - `test_inset` (function, line 50) `static void test_inset(void **st)`
  - `test_rejects` (function, line 72) `static void test_rejects(void **st)`
  - `test_bounds` (function, line 86) `static void test_bounds(void **st)`
  - `main` (function, line 95) `int main(void)`
- Depends on: `include/clip_shape.h`

## tests/test_compositor.c
- Doc: test_sort_matches_zindex_only_ordering: The positioned subset the painter already orders by...
- Layer: testing
- Language: c
- Symbols:
  - `test_sc_opacity` (function, line 27) `static void test_sc_opacity(void **state)`
  - `test_sc_mix_blend` (function, line 36) `static void test_sc_mix_blend(void **state)`
  - `test_sc_isolation` (function, line 44) `static void test_sc_isolation(void **state)`
  - `test_sc_transform` (function, line 52) `static void test_sc_transform(void **state)`
  - `test_sc_positioned_z` (function, line 59) `static void test_sc_positioned_z(void **state)`
  - `test_sc_fixed_sticky_always` (function, line 71) `static void test_sc_fixed_sticky_always(void **state)`
  - `test_sc_static_none` (function, line 78) `static void test_sc_static_none(void **state)`
  - `test_layer_negative_z` (function, line 87) `static void test_layer_negative_z(void **state)`
  - `test_layer_positive_z` (function, line 94) `static void test_layer_positive_z(void **state)`
  - `test_layer_zero_z_context` (function, line 101) `static void test_layer_zero_z_context(void **state)`
  - `test_layer_zero_z_positioned_auto` (function, line 110) `static void test_layer_zero_z_positioned_auto(void **state)`
  - `test_layer_float` (function, line 117) `static void test_layer_float(void **state)`
  - `test_layer_inline_and_block` (function, line 124) `static void test_layer_inline_and_block(void **state)`
  - `mk` (function, line 134) `static cx_item mk(cx_layer layer, int z, int z_auto, size_t doc, size_t ref)`
  - `test_compare_layer_then_z_then_doc` (function, line 140) `static void test_compare_layer_then_z_then_doc(void **state)`
  - `test_sort_full_paint_order` (function, line 161) `static void test_sort_full_paint_order(void **state)`
  - `test_sort_z_within_layer` (function, line 178) `static void test_sort_z_within_layer(void **state)`
  - `test_sort_stability` (function, line 194) `static void test_sort_stability(void **state)`
  - `test_sort_noop_guards` (function, line 208) `static void test_sort_noop_guards(void **state)`
  - `test_sort_matches_zindex_only_ordering` (function, line 219) `static void test_sort_matches_zindex_only_ordering(void **state)`
  - `test_ink_reach` (function, line 233) `static void test_ink_reach(void **state)`
  - `test_span_visible` (function, line 252) `static void test_span_visible(void **state)`
  - `test_sort_large_matches_insertion` (function, line 267) `static void test_sort_large_matches_insertion(void **state)`
  - `main` (function, line 297) `int main(void)`
- Depends on: `include/compositor.h`, `include/css.h`

## tests/test_cookie.c
- Layer: testing
- Language: c
- Symbols:
  - `line_of` (function, line 13) `static const char *line_of(const char *set, const char *host, const char *path)`
  - `test_script_writes` (function, line 20) `static void test_script_writes(void **state)`
  - `test_script_refusals` (function, line 32) `static void test_script_refusals(void **state)`
  - `test_long_values` (function, line 46) `static void test_long_values(void **state)`
  - `test_dates` (function, line 60) `static void test_dates(void **state)`
  - `test_matching` (function, line 75) `static void test_matching(void **state)`
  - `test_http_only_is_not_a_scripts` (function, line 94) `static void test_http_only_is_not_a_scripts(void **state)`
  - `test_document` (function, line 104) `static void test_document(void **state)`
  - `test_clear_site_data` (function, line 119) `static void test_clear_site_data(void **state)`
  - `main` (function, line 129) `int main(void)`
  - `NOW` (macro, line 11) `#define NOW`
  - `D` (macro, line 62) `#define D(s)`
- Depends on: `include/cookie.h`

## tests/test_csp.c
- Doc: Contract: spec/csp.md.
- Layer: testing
- Language: c
- Symbols:
  - `ok` (function, line 11) `static int ok(const char *s)`
  - `test_directive_choice` (function, line 13) `static void test_directive_choice(void **state)`
  - `test_what_cancels_unsafe_inline` (function, line 28) `static void test_what_cancels_unsafe_inline(void **state)`
  - `test_every_policy_must_admit` (function, line 36) `static void test_every_policy_must_admit(void **state)`
  - `test_headers` (function, line 42) `static void test_headers(void **state)`
  - `main` (function, line 52) `int main(void)`
- Depends on: `include/csp.h`

## tests/test_csp_match.c
- Doc: Contract: spec/csp.md, "Qué se carga y qué corre".
- Layer: testing
- Language: c
- Symbols:
  - `url` (function, line 14) `static int url(const char *l, cspm_kind k, const char *u)`
  - `test_no_policy_admits` (function, line 16) `static void test_no_policy_admits(void **state)`
  - `test_fallback_chain` (function, line 25) `static void test_fallback_chain(void **state)`
  - `test_sources` (function, line 38) `static void test_sources(void **state)`
  - `test_nonce_and_strict_dynamic` (function, line 71) `static void test_nonce_and_strict_dynamic(void **state)`
  - `test_worker_strict_dynamic` (function, line 83) `static void test_worker_strict_dynamic(void **state)`
  - `test_inline` (function, line 96) `static void test_inline(void **state)`
  - `test_eval` (function, line 118) `static void test_eval(void **state)`
  - `test_headers` (function, line 128) `static void test_headers(void **state)`
  - `main` (function, line 153) `int main(void)`
  - `PAGE` (macro, line 12) `#define PAGE`
  - `S` (macro, line 40) `#define S(src, u)`
  - `I` (macro, line 99) `#define I(p, w)`
- Depends on: `include/csp_match.h`


Next: [KB_tests_p3.md](KB_tests_p3.md)
