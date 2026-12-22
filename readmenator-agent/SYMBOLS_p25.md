# Symbols (page 25 of 33)
Previous: [SYMBOLS_p24.md](SYMBOLS_p24.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `test_exceptions` | function | `tests/test_browser.c:274` | `static void test_exceptions(void **state)` |
| `test_init` | function | `tests/test_browser.c:39` | `static void test_init(void **state)` |
| `test_multi_step_back_is_one_pending` | function | `tests/test_browser.c:526` | `static void test_multi_step_back_is_one_pending(void **state)` |
| `test_navigate_from_middle_discards_future` | function | `tests/test_browser.c:80` | `static void test_navigate_from_middle_discards_future(void **state)` |
| `test_navigate_history` | function | `tests/test_browser.c:50` | `static void test_navigate_history(void **state)` |
| `test_navigate_replaces_pending` | function | `tests/test_browser.c:498` | `static void test_navigate_replaces_pending(void **state)` |
| `test_pending_guards_push_state` | function | `tests/test_browser.c:551` | `static void test_pending_guards_push_state(void **state)` |
| `test_push_state_rejects_and_guards` | function | `tests/test_browser.c:383` | `static void test_push_state_rejects_and_guards(void **state)` |
| `test_push_state_same_document` | function | `tests/test_browser.c:350` | `static void test_push_state_same_document(void **state)` |
| `test_redirect_moves_the_pending_entry` | function | `tests/test_browser.c:481` | `static void test_redirect_moves_the_pending_entry(void **state)` |
| `test_rejects_invalid_url` | function | `tests/test_browser.c:114` | `static void test_rejects_invalid_url(void **state)` |
| `test_set_page` | function | `tests/test_browser.c:218` | `static void test_set_page(void **state)` |
| `test_set_page_sanitizes_invalid_utf8` | function | `tests/test_browser.c:240` | `static void test_set_page_sanitizes_invalid_utf8(void **state)` |
| `test_status_toast` | function | `tests/test_browser.c:299` | `static void test_status_toast(void **state)` |
| `test_status_truncates` | function | `tests/test_browser.c:331` | `static void test_status_truncates(void **state)` |
| `test_stop_restores_history` | function | `tests/test_browser.c:435` | `static void test_stop_restores_history(void **state)` |
| `test_url_bar_editing` | function | `tests/test_browser.c:144` | `static void test_url_bar_editing(void **state)` |
| `test_url_bar_selection` | function | `tests/test_browser.c:174` | `static void test_url_bar_selection(void **state)` |
| `test_url_bar_whole_characters` | function | `tests/test_browser.c:615` | `static void test_url_bar_whole_characters(void **state)` |
| `NOW` | macro | `tests/test_cached_fetch.c:12` | `#define NOW` |
| `_GNU_SOURCE` | macro | `tests/test_cached_fetch.c:1` | `#define _GNU_SOURCE` |
| `fake_fetch` | function | `tests/test_cached_fetch.c:23` | `static sf_status fake_fetch(const char *url, sf_config *cfg, sf_response *out, int *dg, int al)` |
| `get` | function | `tests/test_cached_fetch.c:61` | `static sf_status get(const char *part, const char *url, sf_config *cfg, sf_response *r, time_t now)` |
| `main` | function | `tests/test_cached_fetch.c:173` | `int main(void)` |
| `setup` | function | `tests/test_cached_fetch.c:44` | `static int setup(void **state)` |
| `teardown` | function | `tests/test_cached_fetch.c:53` | `static int teardown(void **state)` |
| `test_miss_fetches_stores_then_fresh_hit_skips_network` | function | `tests/test_cached_fetch.c:66` | `static void test_miss_fetches_stores_then_fresh_hit_skips_network(void **state)` |
| `test_no_store_credentials_range_and_non_200_are_never_cached` | function | `tests/test_cached_fetch.c:129` | `static void test_no_store_credentials_range_and_non_200_are_never_cached(void **state)` |
| `test_non_https_url_bypasses_the_cache` | function | `tests/test_cached_fetch.c:154` | `static void test_non_https_url_bypasses_the_cache(void **state)` |
| `test_null_store_is_a_plain_fetch` | function | `tests/test_cached_fetch.c:163` | `static void test_null_store_is_a_plain_fetch(void **state)` |
| `test_partitions_isolated` | function | `tests/test_cached_fetch.c:118` | `static void test_partitions_isolated(void **state)` |
| `test_stale_entry_revalidates_and_304_serves_cached_body` | function | `tests/test_cached_fetch.c:82` | `static void test_stale_entry_revalidates_and_304_serves_cached_body(void **state)` |
| `test_stale_entry_with_new_200_replaces_the_body` | function | `tests/test_cached_fetch.c:101` | `static void test_stale_entry_with_new_200_replaces_the_body(void **state)` |
| `_GNU_SOURCE` | macro | `tests/test_canvas2d.c:4` | `#define _GNU_SOURCE` |
| `assert_px` | function | `tests/test_canvas2d.c:22` | `static void assert_px(c2d_canvas *c, int x, int y, int r, int g, int b, int a)` |
| `main` | function | `tests/test_canvas2d.c:402` | `int main(void)` |
| `mk` | function | `tests/test_canvas2d.c:29` | `static c2d_canvas *mk(uint32_t w, uint32_t h)` |
| `px` | function | `tests/test_canvas2d.c:18` | `static void px(c2d_canvas *c, int x, int y, uint8_t out[4])` |
| `set_fill` | function | `tests/test_canvas2d.c:36` | `static void set_fill(c2d_canvas *c, const char *css)` |
| `test_arc_fill` | function | `tests/test_canvas2d.c:71` | `static void test_arc_fill(void **state)` |
| `test_bounds_and_resize` | function | `tests/test_canvas2d.c:216` | `static void test_bounds_and_resize(void **state)` |
| `test_clear_rect_and_composite` | function | `tests/test_canvas2d.c:174` | `static void test_clear_rect_and_composite(void **state)` |
| `test_clip` | function | `tests/test_canvas2d.c:106` | `static void test_clip(void **state)` |
| `test_colors` | function | `tests/test_canvas2d.c:238` | `static void test_colors(void **state)` |
| `test_dash_work_is_bounded` | function | `tests/test_canvas2d.c:291` | `static void test_dash_work_is_bounded(void **state)` |
| `test_draw_image_scaled` | function | `tests/test_canvas2d.c:120` | `static void test_draw_image_scaled(void **state)` |
| `test_fill_rect_and_readback` | function | `tests/test_canvas2d.c:42` | `static void test_fill_rect_and_readback(void **state)` |
| `test_global_alpha_unpremultiplied` | function | `tests/test_canvas2d.c:56` | `static void test_global_alpha_unpremultiplied(void **state)` |
| `test_gradient_and_dash` | function | `tests/test_canvas2d.c:261` | `static void test_gradient_and_dash(void **state)` |
| `test_non_finite_is_noop` | function | `tests/test_canvas2d.c:191` | `static void test_non_finite_is_noop(void **state)` |
| `test_path_work_is_bounded` | function | `tests/test_canvas2d.c:311` | `static void test_path_work_is_bounded(void **state)` |
| `test_point_in_path` | function | `tests/test_canvas2d.c:279` | `static void test_point_in_path(void **state)` |
| `test_put_image_data_replaces` | function | `tests/test_canvas2d.c:156` | `static void test_put_image_data_replaces(void **state)` |
| `test_transform_and_state` | function | `tests/test_canvas2d.c:84` | `static void test_transform_and_state(void **state)` |
| `cx` | function | `tests/test_chrome_layout.c:16` | `static double cx(chl_rect r)` |
| `cy` | function | `tests/test_chrome_layout.c:17` | `static double cy(chl_rect r)` |
| `main` | function | `tests/test_chrome_layout.c:387` | `int main(void)` |
| `overlaps` | function | `tests/test_chrome_layout.c:11` | `static int overlaps(chl_rect a, chl_rect b)` |
| `test_action_buttons` | function | `tests/test_chrome_layout.c:360` | `static void test_action_buttons(void **state)` |
| `test_bookmark_star` | function | `tests/test_chrome_layout.c:126` | `static void test_bookmark_star(void **state)` |
| `test_close_buttons` | function | `tests/test_chrome_layout.c:78` | `static void test_close_buttons(void **state)` |
| `test_csd_single_tab` | function | `tests/test_chrome_layout.c:31` | `static void test_csd_single_tab(void **state)` |
| `test_findbar` | function | `tests/test_chrome_layout.c:229` | `static void test_findbar(void **state)` |
| `test_hidden_tab_indicators` | function | `tests/test_chrome_layout.c:270` | `static void test_hidden_tab_indicators(void **state)` |
| `test_identity_labels` | function | `tests/test_chrome_layout.c:219` | `static void test_identity_labels(void **state)` |
| `test_identity_table` | function | `tests/test_chrome_layout.c:189` | `static void test_identity_table(void **state)` |
| `test_many_tabs_keep_minimum_and_drag` | function | `tests/test_chrome_layout.c:58` | `static void test_many_tabs_keep_minimum_and_drag(void **state)` |
| `test_move_index` | function | `tests/test_chrome_layout.c:342` | `static void test_move_index(void **state)` |
| `test_rejects_bad_input` | function | `tests/test_chrome_layout.c:19` | `static void test_rejects_bad_input(void **state)` |
| `test_ssd_has_no_window_buttons` | function | `tests/test_chrome_layout.c:48` | `static void test_ssd_has_no_window_buttons(void **state)` |
| `test_tab_drop_index` | function | `tests/test_chrome_layout.c:308` | `static void test_tab_drop_index(void **state)` |
| `test_tab_fallback_title` | function | `tests/test_chrome_layout.c:149` | `static void test_tab_fallback_title(void **state)` |
| `test_tab_for_digit` | function | `tests/test_chrome_layout.c:329` | `static void test_tab_for_digit(void **state)` |
| `test_tiny_and_hostile_widths` | function | `tests/test_chrome_layout.c:170` | `static void test_tiny_and_hostile_widths(void **state)` |
| `test_toolbar_hits` | function | `tests/test_chrome_layout.c:100` | `static void test_toolbar_hits(void **state)` |
| `main` | function | `tests/test_compositor.c:297` | `int main(void)` |
| `mk` | function | `tests/test_compositor.c:134` | `static cx_item mk(cx_layer layer, int z, int z_auto, size_t doc, size_t ref)` |
| `test_compare_layer_then_z_then_doc` | function | `tests/test_compositor.c:140` | `static void test_compare_layer_then_z_then_doc(void **state)` |
| `test_ink_reach` | function | `tests/test_compositor.c:233` | `static void test_ink_reach(void **state)` |
| `test_layer_float` | function | `tests/test_compositor.c:117` | `static void test_layer_float(void **state)` |
| `test_layer_inline_and_block` | function | `tests/test_compositor.c:124` | `static void test_layer_inline_and_block(void **state)` |
| `test_layer_negative_z` | function | `tests/test_compositor.c:87` | `static void test_layer_negative_z(void **state)` |
| `test_layer_positive_z` | function | `tests/test_compositor.c:94` | `static void test_layer_positive_z(void **state)` |
| `test_layer_zero_z_context` | function | `tests/test_compositor.c:101` | `static void test_layer_zero_z_context(void **state)` |
| `test_layer_zero_z_positioned_auto` | function | `tests/test_compositor.c:110` | `static void test_layer_zero_z_positioned_auto(void **state)` |
| `test_sc_fixed_sticky_always` | function | `tests/test_compositor.c:71` | `static void test_sc_fixed_sticky_always(void **state)` |
| `test_sc_isolation` | function | `tests/test_compositor.c:44` | `static void test_sc_isolation(void **state)` |
| `test_sc_mix_blend` | function | `tests/test_compositor.c:36` | `static void test_sc_mix_blend(void **state)` |
| `test_sc_opacity` | function | `tests/test_compositor.c:27` | `static void test_sc_opacity(void **state)` |
| `test_sc_positioned_z` | function | `tests/test_compositor.c:59` | `static void test_sc_positioned_z(void **state)` |
| `test_sc_static_none` | function | `tests/test_compositor.c:78` | `static void test_sc_static_none(void **state)` |
| `test_sc_transform` | function | `tests/test_compositor.c:52` | `static void test_sc_transform(void **state)` |
| `test_sort_full_paint_order` | function | `tests/test_compositor.c:161` | `static void test_sort_full_paint_order(void **state)` |
| `test_sort_large_matches_insertion` | function | `tests/test_compositor.c:267` | `static void test_sort_large_matches_insertion(void **state)` |
| `test_sort_matches_zindex_only_ordering` | function | `tests/test_compositor.c:219` | `static void test_sort_matches_zindex_only_ordering(void **state)` |
| `test_sort_noop_guards` | function | `tests/test_compositor.c:208` | `static void test_sort_noop_guards(void **state)` |
| `test_sort_stability` | function | `tests/test_compositor.c:194` | `static void test_sort_stability(void **state)` |
| `test_sort_z_within_layer` | function | `tests/test_compositor.c:178` | `static void test_sort_z_within_layer(void **state)` |
| `test_span_visible` | function | `tests/test_compositor.c:252` | `static void test_span_visible(void **state)` |
| `COL` | macro | `tests/test_css.c:2116` | `#define COL(tag, cls, par)` |
| `CSS_FONT_PCT` | macro | `tests/test_css.c:28` | `#define CSS_FONT_PCT` |
| `FL` | macro | `tests/test_css.c:6495` | `#define FL` |
| `assert_int_equal` | function | `tests/test_css.c:1073` | `assert_int_equal(css_parse(         "@supports (display:grid)` |
| `assert_int_equal` | function | `tests/test_css.c:1099` | `assert_int_equal(css_parse(         "@supports (-webkit-overflow-scrolling:touch)` |
| `assert_int_equal` | function | `tests/test_css.c:1113` | `assert_int_equal(css_parse(         "@supports (display:flex)` |
| `assert_int_equal` | function | `tests/test_css.c:1210` | `assert_int_equal(css_parse("@container (width>=10px)` |
| `assert_int_equal` | function | `tests/test_css.c:1852` | `assert_int_equal(css_parse("tr:nth-child(even)` |
| `assert_int_equal` | function | `tests/test_css.c:1875` | `assert_int_equal(css_parse("li:nth-last-child(2)` |
| `assert_int_equal` | function | `tests/test_css.c:1971` | `assert_int_equal(css_parse(".s:not(:focus)` |
| `assert_int_equal` | function | `tests/test_css.c:1999` | `assert_int_equal(css_parse("p:not(.x + y)` |
| `assert_int_equal` | function | `tests/test_css.c:2021` | `assert_int_equal(css_parse(".t:not(.mini *)` |
| `assert_int_equal` | function | `tests/test_css.c:2108` | `assert_int_equal(css_parse("p:where(:not(.x))` |
| `assert_int_equal` | function | `tests/test_css.c:2565` | `assert_int_equal(css_parse("li:nth-child()` |
| `assert_int_equal` | function | `tests/test_css.c:2600` | `assert_int_equal(css_parse("li:nth-of-type(2n)` |
| `assert_int_equal` | function | `tests/test_css.c:2632` | `assert_int_equal(css_parse("div:has(.x)` |
| `assert_int_equal` | function | `tests/test_css.c:2653` | `assert_int_equal(css_parse("html:lang(en)` |
| `assert_int_equal` | function | `tests/test_css.c:3009` | `assert_int_equal(css_parse(         "@media (min-width: 600px)` |
| `assert_int_equal` | function | `tests/test_css.c:3024` | `assert_int_equal(css_parse(         "@media screen and (min-width: 600px)` |
| `assert_int_equal` | function | `tests/test_css.c:3040` | `assert_int_equal(css_parse(         "@media (frobnicate: 1)` |
| `assert_int_equal` | function | `tests/test_css.c:6044` | `assert_int_equal(css_resolve(sh, "div", NULL, (const char *[])` |
| `assert_int_equal` | function | `tests/test_css.c:6167` | `assert_int_equal(css_parse("@media (min-width: 200em)` |
| `assert_int_equal` | function | `tests/test_css.c:6173` | `assert_int_equal(css_parse("@media (min-width: 40em)` |
| `box` | function | `tests/test_css.c:239` | `* box (CSS 2.1 section 10.8.1). With one line box per line and no separate * parent content edge, they land on the...` |
| `cls_el` | function | `tests/test_css.c:1308` | `static css_element cls_el(const char *tag, const char *const *cl, size_t n,                      ...` |
| `color_for_class` | function | `tests/test_css.c:1231` | `static int color_for_class(const char *css, const char *cls)` |
| `downstream` | function | `tests/test_css.c:670` | `* and deciding whether to fetch happens downstream (render_doc.c) */ assert_string_equal(css_parse_inline(...` |
| `dropped` | function | `tests/test_css.c:525` | `* dropped (which kept a lower rule's, or the UA button face's, colour). */ static void test_backg...` |
| `el_attr_node` | function | `tests/test_css.c:1635` | `static css_element el_attr_node(const char *tag, const char *id,                                 ...` |
| `el_node` | function | `tests/test_css.c:1600` | `static css_element el_node(const char *tag, const char *id,                            const char...` |
| `el_sib_node` | function | `tests/test_css.c:1615` | `static css_element el_sib_node(const char *tag, int nth, int nsib,                               ...` |
| `el_type_node` | function | `tests/test_css.c:1624` | `static css_element el_type_node(const char *tag, int nth, int nsib,                              ...` |
| `geometry` | function | `tests/test_css.c:3292` | `* hostile sheet never sees real window geometry (anti-fingerprinting) yet 100vh  * heroes and cal...` |
| `grammar` | function | `tests/test_css.c:6208` | `* grammar (spec/css.md), so they parse instead of dropping. */ static void test_vendor_prefixes(v...` |
| `invalid` | function | `tests/test_css.c:4456` | `* declaration stays invalid (fail closed, no invented unit). */ assert_int_equal(css_parse_inline("flex:1 1 10"...` |
| `main` | function | `tests/test_css.c:6505` | `int main(void)` |
| `root_is_dark_html` | function | `tests/test_css.c:976` | `static int root_is_dark_html(void *ctx, const css_sel *sel)` |
| `silent` | function | `tests/test_css.c:2906` | `* silent (anti-DoS truncation, not a parse failure). 500 filler rules is well past  * the OLD cap...` |
| `terminator` | function | `tests/test_css.c:2307` | `* terminator (consumed, not painted);` |
| `test_adjacent_sibling_combinator` | function | `tests/test_css.c:1726` | `static void test_adjacent_sibling_combinator(void **state)` |
| `test_alignment_keywords` | function | `tests/test_css.c:4073` | `static void test_alignment_keywords(void **state)` |
| `test_anim_iterations_huge_is_infinite` | function | `tests/test_css.c:6357` | `static void test_anim_iterations_huge_is_infinite(void **state)` |
| `test_anim_keyframes_resolved_from_sheet` | function | `tests/test_css.c:5873` | `static void test_anim_keyframes_resolved_from_sheet(void **state)` |
| `test_anim_transform_keyframes_from_sheet` | function | `tests/test_css.c:5906` | `static void test_anim_transform_keyframes_from_sheet(void **state)` |
| `test_animation_none_resets` | function | `tests/test_css.c:3727` | `static void test_animation_none_resets(void **state)` |
| `test_animation_shorthand_basic` | function | `tests/test_css.c:3702` | `static void test_animation_shorthand_basic(void **state)` |
| `test_animation_shorthand_ignores_bezier` | function | `tests/test_css.c:3720` | `static void test_animation_shorthand_ignores_bezier(void **state)` |
| `test_animation_shorthand_order_free` | function | `tests/test_css.c:3711` | `static void test_animation_shorthand_order_free(void **state)` |
| `test_at_rules_skipped` | function | `tests/test_css.c:2954` | `static void test_at_rules_skipped(void **state)` |
| `test_attr_case_insensitive_flag` | function | `tests/test_css.c:2741` | `static void test_attr_case_insensitive_flag(void **state)` |
| `test_attr_equals` | function | `tests/test_css.c:2691` | `static void test_attr_equals(void **state)` |
| `test_attr_in_combinator` | function | `tests/test_css.c:2798` | `static void test_attr_in_combinator(void **state)` |
| `test_attr_malformed_fail_closed` | function | `tests/test_css.c:2814` | `static void test_attr_malformed_fail_closed(void **state)` |
| `test_attr_name_case_insensitive` | function | `tests/test_css.c:2756` | `static void test_attr_name_case_insensitive(void **state)` |
| `test_attr_operators` | function | `tests/test_css.c:2709` | `static void test_attr_operators(void **state)` |
| `test_attr_presence` | function | `tests/test_css.c:2678` | `static void test_attr_presence(void **state)` |
| `test_attr_quoted_value_with_space` | function | `tests/test_css.c:2767` | `static void test_attr_quoted_value_with_space(void **state)` |
| `test_attr_specificity_and_compound` | function | `tests/test_css.c:2781` | `static void test_attr_specificity_and_compound(void **state)` |
| `test_backdrop_filter_blur` | function | `tests/test_css.c:5812` | `static void test_backdrop_filter_blur(void **state)` |
| `test_backdrop_filter_owns_slot` | function | `tests/test_css.c:5827` | `static void test_backdrop_filter_owns_slot(void **state)` |
| `test_background_clip_text` | function | `tests/test_css.c:5658` | `static void test_background_clip_text(void **state)` |
| `test_background_rgba_alpha` | function | `tests/test_css.c:5629` | `static void test_background_rgba_alpha(void **state)` |
| `test_background_shorthand_multi_layer_takes_first` | function | `tests/test_css.c:4166` | `static void test_background_shorthand_multi_layer_takes_first(void **state)` |
| `test_background_shorthand_resets_gradient` | function | `tests/test_css.c:628` | `static void test_background_shorthand_resets_gradient(void **state)` |
| `test_background_shorthand_sets_layer_longhands` | function | `tests/test_css.c:4144` | `static void test_background_shorthand_sets_layer_longhands(void **state)` |
| `test_bare_ms_box_sizing_drops` | function | `tests/test_css.c:4266` | `static void test_bare_ms_box_sizing_drops(void **state)` |
| `test_bg_image_url_absolute` | function | `tests/test_css.c:667` | `static void test_bg_image_url_absolute(void **state)` |
| `test_bg_image_url_basic` | function | `tests/test_css.c:649` | `static void test_bg_image_url_basic(void **state)` |
| `test_bg_image_url_gradient_mutually_exclusive` | function | `tests/test_css.c:703` | `static void test_bg_image_url_gradient_mutually_exclusive(void **state)` |
| `test_bg_image_url_none_and_junk_reset` | function | `tests/test_css.c:676` | `static void test_bg_image_url_none_and_junk_reset(void **state)` |
| `test_bg_image_url_overlong_fails_closed` | function | `tests/test_css.c:690` | `static void test_bg_image_url_overlong_fails_closed(void **state)` |
| `test_bg_image_url_quoted` | function | `tests/test_css.c:656` | `static void test_bg_image_url_quoted(void **state)` |
| `test_bg_position_center_by_identity` | function | `tests/test_css.c:3788` | `static void test_bg_position_center_by_identity(void **state)` |
| `test_bg_position_collision_drops` | function | `tests/test_css.c:3809` | `static void test_bg_position_collision_drops(void **state)` |
| `test_bg_position_edge_offset` | function | `tests/test_css.c:3776` | `static void test_bg_position_edge_offset(void **state)` |
| `test_bg_position_four_value` | function | `tests/test_css.c:3799` | `static void test_bg_position_four_value(void **state)` |
| `test_bg_shorthand_captures_url_and_resets_color` | function | `tests/test_css.c:711` | `static void test_bg_shorthand_captures_url_and_resets_color(void **state)` |
| `test_bg_size_and_repeat` | function | `tests/test_css.c:730` | `static void test_bg_size_and_repeat(void **state)` |
| `test_border_color_alpha` | function | `tests/test_css.c:5785` | `static void test_border_color_alpha(void **state)` |
| `test_border_longhands` | function | `tests/test_css.c:4348` | `static void test_border_longhands(void **state)` |
| `test_border_shorthand` | function | `tests/test_css.c:4318` | `static void test_border_shorthand(void **state)` |
| `test_box_auto_and_centering` | function | `tests/test_css.c:3125` | `static void test_box_auto_and_centering(void **state)` |
| `test_box_clamp_anti_dos` | function | `tests/test_css.c:3382` | `static void test_box_clamp_anti_dos(void **state)` |
| `test_box_extension_sheet_cascade` | function | `tests/test_css.c:3432` | `static void test_box_extension_sheet_cascade(void **state)` |
| `test_box_orient_maps_to_flex_direction` | function | `tests/test_css.c:4496` | `static void test_box_orient_maps_to_flex_direction(void **state)` |
| `test_box_shadow_and_outline` | function | `tests/test_css.c:4374` | `static void test_box_shadow_and_outline(void **state)` |
| `test_box_shadow_layers_and_alpha` | function | `tests/test_css.c:6284` | `static void test_box_shadow_layers_and_alpha(void **state)` |
| `test_box_sheet_cascade_inline_wins` | function | `tests/test_css.c:3559` | `static void test_box_sheet_cascade_inline_wins(void **state)` |
| `test_box_shorthand_expansion` | function | `tests/test_css.c:3097` | `static void test_box_shorthand_expansion(void **state)` |
| `test_box_sizing` | function | `tests/test_css.c:4310` | `static void test_box_sizing(void **state)` |
| `test_box_units_and_failclosed` | function | `tests/test_css.c:3142` | `static void test_box_units_and_failclosed(void **state)` |
| `test_calc_bare_zero_is_number_under_mul` | function | `tests/test_css.c:4056` | `static void test_calc_bare_zero_is_number_under_mul(void **state)` |
| `test_calc_basic_arithmetic` | function | `tests/test_css.c:3238` | `static void test_calc_basic_arithmetic(void **state)` |
| `test_calc_clamped_anti_dos` | function | `tests/test_css.c:3284` | `static void test_calc_clamped_anti_dos(void **state)` |
| `test_calc_dimension_errors_fail_closed` | function | `tests/test_css.c:3262` | `static void test_calc_dimension_errors_fail_closed(void **state)` |
| `test_calc_inside_shorthands` | function | `tests/test_css.c:3337` | `static void test_calc_inside_shorthands(void **state)` |
| `test_calc_precedence_and_parens` | function | `tests/test_css.c:3247` | `static void test_calc_precedence_and_parens(void **state)` |
| `test_calc_shape_mismatch_drops` | function | `tests/test_css.c:4258` | `static void test_calc_shape_mismatch_drops(void **state)` |
| `test_calc_units_and_signs` | function | `tests/test_css.c:3254` | `static void test_calc_units_and_signs(void **state)` |
| `test_calc_with_custom_property` | function | `tests/test_css.c:3375` | `static void test_calc_with_custom_property(void **state)` |
| `test_cascade_document_order` | function | `tests/test_css.c:2936` | `static void test_cascade_document_order(void **state)` |
| `test_cascade_inline_wins` | function | `tests/test_css.c:2945` | `static void test_cascade_inline_wins(void **state)` |
| `test_cascade_specificity` | function | `tests/test_css.c:2890` | `static void test_cascade_specificity(void **state)` |
| `test_child_combinator` | function | `tests/test_css.c:1679` | `static void test_child_combinator(void **state)` |
| `test_clip_auto` | function | `tests/test_css.c:6191` | `static void test_clip_auto(void **state)` |
| `test_clip_rect` | function | `tests/test_css.c:6181` | `static void test_clip_rect(void **state)` |
| `test_color_calc_and_angle_hue` | function | `tests/test_css.c:4131` | `static void test_color_calc_and_angle_hue(void **state)` |
| `test_color_keeps_alpha` | function | `tests/test_css.c:2278` | `static void test_color_keeps_alpha(void **state)` |
| `test_combinator_class_chain` | function | `tests/test_css.c:1707` | `static void test_combinator_class_chain(void **state)` |
| `test_combinator_specificity_sum` | function | `tests/test_css.c:1692` | `static void test_combinator_specificity_sum(void **state)` |
| `test_component_var_cascade_order` | function | `tests/test_css.c:1488` | `static void test_component_var_cascade_order(void **state)` |
| `test_component_var_inherited_by_child` | function | `tests/test_css.c:1468` | `static void test_component_var_inherited_by_child(void **state)` |
| `test_component_var_inline_overrides` | function | `tests/test_css.c:1505` | `static void test_component_var_inline_overrides(void **state)` |
| `test_component_var_same_element` | function | `tests/test_css.c:1455` | `static void test_component_var_same_element(void **state)` |
| `test_conic_gradient_basic` | function | `tests/test_css.c:5678` | `static void test_conic_gradient_basic(void **state)` |
| `test_conic_gradient_deg_positions` | function | `tests/test_css.c:5719` | `static void test_conic_gradient_deg_positions(void **state)` |
| `test_conic_gradient_fails_closed` | function | `tests/test_css.c:5729` | `static void test_conic_gradient_fails_closed(void **state)` |
| `test_conic_gradient_from_angle` | function | `tests/test_css.c:5690` | `static void test_conic_gradient_from_angle(void **state)` |
| `test_conic_gradient_pie_hard_stop` | function | `tests/test_css.c:5704` | `static void test_conic_gradient_pie_hard_stop(void **state)` |
| `test_container_block_still_skipped` | function | `tests/test_css.c:1207` | `static void test_container_block_still_skipped(void **state)` |
| `test_container_cascade_inline_wins` | function | `tests/test_css.c:392` | `static void test_container_cascade_inline_wins(void **state)` |
| `test_container_fail_closed_and_bounds` | function | `tests/test_css.c:407` | `static void test_container_fail_closed_and_bounds(void **state)` |
| `test_container_query_real_width` | function | `tests/test_css.c:6366` | `static void test_container_query_real_width(void **state)` |
| `test_container_query_surely_true_applies` | function | `tests/test_css.c:4212` | `static void test_container_query_surely_true_applies(void **state)` |
| `test_container_unset` | function | `tests/test_css.c:502` | `static void test_container_unset(void **state)` |
| `test_content_list_alt_and_line_breaks` | function | `tests/test_css.c:2184` | `static void test_content_list_alt_and_line_breaks(void **state)` |
| `test_cursor` | function | `tests/test_css.c:3669` | `static void test_cursor(void **state)` |
| `test_custom_prop_attr_scoped_skipped_without_matcher` | function | `tests/test_css.c:1000` | `static void test_custom_prop_attr_scoped_skipped_without_matcher(void **state)` |
| `test_custom_prop_attr_scoped_via_root_matcher` | function | `tests/test_css.c:988` | `static void test_custom_prop_attr_scoped_via_root_matcher(void **state)` |
| `test_custom_prop_chain_eight_deep` | function | `tests/test_css.c:953` | `static void test_custom_prop_chain_eight_deep(void **state)` |
| `test_custom_prop_class_scoped_applies_with_root_scope` | function | `tests/test_css.c:858` | `static void test_custom_prop_class_scoped_applies_with_root_scope(void **state)` |
| `test_custom_prop_class_scoped_skipped_without_scope` | function | `tests/test_css.c:846` | `static void test_custom_prop_class_scoped_skipped_without_scope(void **state)` |
| `test_custom_prop_dark_media_collected_in_dark` | function | `tests/test_css.c:833` | `static void test_custom_prop_dark_media_collected_in_dark(void **state)` |
| `test_custom_prop_dark_media_not_collected_in_light` | function | `tests/test_css.c:818` | `static void test_custom_prop_dark_media_not_collected_in_light(void **state)` |
| `test_custom_prop_descendant_scoped_skipped` | function | `tests/test_css.c:871` | `static void test_custom_prop_descendant_scoped_skipped(void **state)` |
| `test_custom_prop_fanout_bounded` | function | `tests/test_css.c:961` | `static void test_custom_prop_fanout_bounded(void **state)` |
| `test_custom_prop_long_name_survives` | function | `tests/test_css.c:922` | `static void test_custom_prop_long_name_survives(void **state)` |
| `test_custom_prop_long_value_survives` | function | `tests/test_css.c:907` | `static void test_custom_prop_long_value_survives(void **state)` |
| `test_custom_prop_root_matcher_rejects_descendant` | function | `tests/test_css.c:1031` | `static void test_custom_prop_root_matcher_rejects_descendant(void **state)` |
| `test_custom_prop_table_holds_hundreds` | function | `tests/test_css.c:883` | `static void test_custom_prop_table_holds_hundreds(void **state)` |
| `test_custom_prop_table_holds_thousands` | function | `tests/test_css.c:934` | `static void test_custom_prop_table_holds_thousands(void **state)` |
| `test_custom_prop_var_basic` | function | `tests/test_css.c:752` | `static void test_custom_prop_var_basic(void **state)` |
| `test_custom_prop_var_chain` | function | `tests/test_css.c:778` | `static void test_custom_prop_var_chain(void **state)` |
| `test_custom_prop_var_fallback_used_when_missing` | function | `tests/test_css.c:763` | `static void test_custom_prop_var_fallback_used_when_missing(void **state)` |
| `test_custom_prop_var_in_shorthand` | function | `tests/test_css.c:795` | `static void test_custom_prop_var_in_shorthand(void **state)` |
| `test_custom_prop_var_later_declaration_wins` | function | `tests/test_css.c:805` | `static void test_custom_prop_var_later_declaration_wins(void **state)` |
| `test_custom_prop_var_never_phones_home` | function | `tests/test_css.c:1542` | `static void test_custom_prop_var_never_phones_home(void **state)` |
| `test_custom_prop_var_no_fallback_drops_decl` | function | `tests/test_css.c:769` | `static void test_custom_prop_var_no_fallback_drops_decl(void **state)` |
| `test_custom_prop_var_self_reference_fails_closed` | function | `tests/test_css.c:786` | `static void test_custom_prop_var_self_reference_fails_closed(void **state)` |
| `test_custom_prop_var_unbalanced_paren_drops` | function | `tests/test_css.c:1529` | `static void test_custom_prop_var_unbalanced_paren_drops(void **state)` |
| `test_decl_split_ignores_semicolon_in_url_and_string` | function | `tests/test_css.c:1286` | `static void test_decl_split_ignores_semicolon_in_url_and_string(void **state)` |
| `test_descendant_combinator` | function | `tests/test_css.c:1663` | `static void test_descendant_combinator(void **state)` |
| `test_drops_retry_rewinds_buckets` | function | `tests/test_css.c:2398` | `static void test_drops_retry_rewinds_buckets(void **state)` |
| `test_easing_functions_map_to_kinds` | function | `tests/test_css.c:4095` | `static void test_easing_functions_map_to_kinds(void **state)` |
| `test_env_resolves_insets` | function | `tests/test_css.c:4109` | `static void test_env_resolves_insets(void **state)` |
| `test_filter_blur_and_grayscale` | function | `tests/test_css.c:5845` | `static void test_filter_blur_and_grayscale(void **state)` |
| `test_filter_drop_shadow` | function | `tests/test_css.c:5756` | `static void test_filter_drop_shadow(void **state)` |
| `test_filter_drop_shadow_alpha` | function | `tests/test_css.c:5800` | `static void test_filter_drop_shadow_alpha(void **state)` |
| `test_filter_drop_shadow_defaults_and_failclosed` | function | `tests/test_css.c:5769` | `static void test_filter_drop_shadow_defaults_and_failclosed(void **state)` |
| `test_filter_none_and_default_argument` | function | `tests/test_css.c:3999` | `static void test_filter_none_and_default_argument(void **state)` |
| `test_flat_3d_transforms` | function | `tests/test_css.c:4122` | `static void test_flat_3d_transforms(void **state)` |
| `test_flex_align` | function | `tests/test_css.c:4465` | `static void test_flex_align(void **state)` |
| `test_flex_item` | function | `tests/test_css.c:4421` | `static void test_flex_item(void **state)` |
| `test_float_and_clear` | function | `tests/test_css.c:3605` | `static void test_float_and_clear(void **state)` |
| `test_font_family` | function | `tests/test_css.c:145` | `static void test_font_family(void **state)` |
| `test_font_list_inline_and_fontface_first_name` | function | `tests/test_css.c:3941` | `static void test_font_list_inline_and_fontface_first_name(void **state)` |
| `test_font_list_normalized` | function | `tests/test_css.c:3923` | `static void test_font_list_normalized(void **state)` |
| `test_font_shorthand` | function | `tests/test_css.c:5595` | `static void test_font_shorthand(void **state)` |
| `test_font_size_math_functions` | function | `tests/test_css.c:3982` | `static void test_font_size_math_functions(void **state)` |
| `test_font_wide_keywords_have_a_value` | function | `tests/test_css.c:1371` | `static void test_font_wide_keywords_have_a_value(void **state)` |
| `test_font_without_family_drops` | function | `tests/test_css.c:4272` | `static void test_font_without_family_drops(void **state)` |
| `test_fontface_case_insensitive` | function | `tests/test_css.c:3855` | `static void test_fontface_case_insensitive(void **state)` |
| `test_fontface_data_url_family_matches` | function | `tests/test_css.c:3878` | `static void test_fontface_data_url_family_matches(void **state)` |
| `test_fontface_icon_only_family` | function | `tests/test_css.c:3866` | `static void test_fontface_icon_only_family(void **state)` |
| `test_fontface_inline_has_no_sheet` | function | `tests/test_css.c:3900` | `static void test_fontface_inline_has_no_sheet(void **state)` |
| `test_fontface_later_rule_clears` | function | `tests/test_css.c:3908` | `static void test_fontface_later_rule_clears(void **state)` |
| `test_fontface_local_only_is_alias` | function | `tests/test_css.c:6248` | `static void test_fontface_local_only_is_alias(void **state)` |
| `test_fontface_local_then_url_keeps_url` | function | `tests/test_css.c:6266` | `static void test_fontface_local_then_url_keeps_url(void **state)` |
| `test_fontface_matches_sheet_face` | function | `tests/test_css.c:3832` | `static void test_fontface_matches_sheet_face(void **state)` |
| `test_fontface_no_match_is_zero` | function | `tests/test_css.c:3844` | `static void test_fontface_no_match_is_zero(void **state)` |
| `test_gap_two_value` | function | `tests/test_css.c:5578` | `static void test_gap_two_value(void **state)` |
| `test_general_sibling_combinator` | function | `tests/test_css.c:1741` | `static void test_general_sibling_combinator(void **state)` |
| `test_gradient_stop_alpha` | function | `tests/test_css.c:1403` | `static void test_gradient_stop_alpha(void **state)` |
| `test_grid_autofill_marker` | function | `tests/test_css.c:3819` | `static void test_grid_autofill_marker(void **state)` |
| `test_grid_extras` | function | `tests/test_css.c:4575` | `static void test_grid_extras(void **state)` |
| `test_grid_line_names_are_not_tracks` | function | `tests/test_css.c:4555` | `static void test_grid_line_names_are_not_tracks(void **state)` |
| `test_grid_minmax_counts_as_one_track` | function | `tests/test_css.c:480` | `static void test_grid_minmax_counts_as_one_track(void **state)` |
| `test_grid_repeat_clamped_anti_dos` | function | `tests/test_css.c:495` | `static void test_grid_repeat_clamped_anti_dos(void **state)` |
| `test_grid_repeat_expands_count` | function | `tests/test_css.c:469` | `static void test_grid_repeat_expands_count(void **state)` |
| `test_grid_repeat_malformed_fails_closed` | function | `tests/test_css.c:488` | `static void test_grid_repeat_malformed_fails_closed(void **state)` |
| `test_grid_template_rows_tracks` | function | `tests/test_css.c:6309` | `static void test_grid_template_rows_tracks(void **state)` |
| `test_has_parses_and_fails_closed` | function | `tests/test_css.c:2626` | `static void test_has_parses_and_fails_closed(void **state)` |
| `test_important_beats_specificity` | function | `tests/test_css.c:2842` | `static void test_important_beats_specificity(void **state)` |
| `test_important_in_shorthand` | function | `tests/test_css.c:2873` | `static void test_important_in_shorthand(void **state)` |
| `test_important_inline_beats_sheet_important` | function | `tests/test_css.c:2861` | `static void test_important_inline_beats_sheet_important(void **state)` |
| `test_important_inline_not_dropped` | function | `tests/test_css.c:2832` | `static void test_important_inline_not_dropped(void **state)` |
| `test_important_tier_then_normal_order` | function | `tests/test_css.c:2851` | `static void test_important_tier_then_normal_order(void **state)` |
| `test_individual_transforms_compose` | function | `tests/test_css.c:5014` | `static void test_individual_transforms_compose(void **state)` |
| `test_inline_accent_color` | function | `tests/test_css.c:4947` | `static void test_inline_accent_color(void **state)` |
| `test_inline_appearance` | function | `tests/test_css.c:4784` | `static void test_inline_appearance(void **state)` |
| `test_inline_aspect_ratio` | function | `tests/test_css.c:3498` | `static void test_inline_aspect_ratio(void **state)` |
| `test_inline_backface_visibility` | function | `tests/test_css.c:5462` | `static void test_inline_backface_visibility(void **state)` |
| `test_inline_bg_clip_origin_attachment` | function | `tests/test_css.c:4842` | `static void test_inline_bg_clip_origin_attachment(void **state)` |
| `test_inline_bg_repeat` | function | `tests/test_css.c:4821` | `static void test_inline_bg_repeat(void **state)` |
| `test_inline_bg_size` | function | `tests/test_css.c:4833` | `static void test_inline_bg_size(void **state)` |
| `test_inline_border_collapse` | function | `tests/test_css.c:4697` | `static void test_inline_border_collapse(void **state)` |
| `test_inline_border_spacing` | function | `tests/test_css.c:4706` | `static void test_inline_border_spacing(void **state)` |
| `test_inline_box_longhands` | function | `tests/test_css.c:3079` | `static void test_inline_box_longhands(void **state)` |
| `test_inline_caption_side` | function | `tests/test_css.c:4726` | `static void test_inline_caption_side(void **state)` |
| `test_inline_caret_color` | function | `tests/test_css.c:4774` | `static void test_inline_caret_color(void **state)` |
| `test_inline_clip_path_forms_stacking_context` | function | `tests/test_css.c:4888` | `static void test_inline_clip_path_forms_stacking_context(void **state)` |
| `test_inline_clip_path_inset_sets_clip_edges` | function | `tests/test_css.c:4868` | `static void test_inline_clip_path_inset_sets_clip_edges(void **state)` |
| `test_inline_color_scheme` | function | `tests/test_css.c:4937` | `static void test_inline_color_scheme(void **state)` |
| `test_inline_contain` | function | `tests/test_css.c:4904` | `static void test_inline_contain(void **state)` |
| `test_inline_container_props` | function | `tests/test_css.c:338` | `static void test_inline_container_props(void **state)` |
| `test_inline_content_visibility` | function | `tests/test_css.c:4919` | `static void test_inline_content_visibility(void **state)` |
| `test_inline_direction` | function | `tests/test_css.c:3528` | `static void test_inline_direction(void **state)` |
| `test_inline_display` | function | `tests/test_css.c:300` | `static void test_inline_display(void **state)` |
| `test_inline_display_table_family` | function | `tests/test_css.c:313` | `static void test_inline_display_table_family(void **state)` |
| `test_inline_empty_cells` | function | `tests/test_css.c:4717` | `static void test_inline_empty_cells(void **state)` |
| `test_inline_font_kerning` | function | `tests/test_css.c:5389` | `static void test_inline_font_kerning(void **state)` |
| `test_inline_font_size` | function | `tests/test_css.c:47` | `static void test_inline_font_size(void **state)` |
| `test_inline_font_size_absolute_flag` | function | `tests/test_css.c:62` | `static void test_inline_font_size_absolute_flag(void **state)` |
| `test_inline_font_stretch` | function | `tests/test_css.c:5408` | `static void test_inline_font_stretch(void **state)` |
| `test_inline_font_variant` | function | `tests/test_css.c:4744` | `static void test_inline_font_variant(void **state)` |
| `test_inline_font_weight_style` | function | `tests/test_css.c:106` | `static void test_inline_font_weight_style(void **state)` |
| `test_inline_hyphens` | function | `tests/test_css.c:4753` | `static void test_inline_hyphens(void **state)` |
| `test_inline_image_rendering` | function | `tests/test_css.c:4928` | `static void test_inline_image_rendering(void **state)` |
| `test_inline_isolation` | function | `tests/test_css.c:4896` | `static void test_inline_isolation(void **state)` |
| `test_inline_line_height` | function | `tests/test_css.c:89` | `static void test_inline_line_height(void **state)` |
| `test_inline_line_height_calc` | function | `tests/test_css.c:6328` | `static void test_inline_line_height_calc(void **state)` |
| `test_inline_list_style_pos` | function | `tests/test_css.c:5381` | `static void test_inline_list_style_pos(void **state)` |
| `test_inline_min_max_height` | function | `tests/test_css.c:3418` | `static void test_inline_min_max_height(void **state)` |
| `test_inline_min_width_height` | function | `tests/test_css.c:3391` | `static void test_inline_min_width_height(void **state)` |
| `test_inline_mix_blend_mode` | function | `tests/test_css.c:4970` | `static void test_inline_mix_blend_mode(void **state)` |
| `test_inline_object_fit` | function | `tests/test_css.c:5370` | `static void test_inline_object_fit(void **state)` |
| `test_inline_object_position` | function | `tests/test_css.c:5349` | `static void test_inline_object_position(void **state)` |
| `test_inline_outline_auto` | function | `tests/test_css.c:6343` | `static void test_inline_outline_auto(void **state)` |
| `test_inline_outline_longhands` | function | `tests/test_css.c:4666` | `static void test_inline_outline_longhands(void **state)` |
| `test_inline_outline_offset` | function | `tests/test_css.c:3537` | `static void test_inline_outline_offset(void **state)` |
| `test_inline_overscroll_behavior` | function | `tests/test_css.c:5453` | `static void test_inline_overscroll_behavior(void **state)` |
| `test_inline_pointer_events` | function | `tests/test_css.c:4795` | `static void test_inline_pointer_events(void **state)` |
| `test_inline_print_forced_adjust` | function | `tests/test_css.c:4956` | `static void test_inline_print_forced_adjust(void **state)` |
| `test_inline_resize` | function | `tests/test_css.c:5423` | `static void test_inline_resize(void **state)` |
| `test_inline_scroll_behavior` | function | `tests/test_css.c:5433` | `static void test_inline_scroll_behavior(void **state)` |
| `test_inline_scroll_margin_padding` | function | `tests/test_css.c:5314` | `static void test_inline_scroll_margin_padding(void **state)` |
| `test_inline_tab_size` | function | `tests/test_css.c:3549` | `static void test_inline_tab_size(void **state)` |
| `test_inline_table_layout` | function | `tests/test_css.c:4735` | `static void test_inline_table_layout(void **state)` |
| `test_inline_text_align` | function | `tests/test_css.c:39` | `static void test_inline_text_align(void **state)` |
| `test_inline_text_decoration` | function | `tests/test_css.c:118` | `static void test_inline_text_decoration(void **state)` |
| `test_inline_text_decoration_color_style` | function | `tests/test_css.c:3452` | `static void test_inline_text_decoration_color_style(void **state)` |
| `test_inline_text_decoration_thickness` | function | `tests/test_css.c:3481` | `static void test_inline_text_decoration_thickness(void **state)` |
| `test_inline_text_rendering` | function | `tests/test_css.c:5398` | `static void test_inline_text_rendering(void **state)` |
| `test_inline_touch_action` | function | `tests/test_css.c:5441` | `static void test_inline_touch_action(void **state)` |
| `test_inline_transform_rotate` | function | `tests/test_css.c:5127` | `static void test_inline_transform_rotate(void **state)` |
| `test_inline_transform_scale` | function | `tests/test_css.c:5087` | `static void test_inline_transform_scale(void **state)` |
| `test_inline_transform_skew` | function | `tests/test_css.c:5157` | `static void test_inline_transform_skew(void **state)` |
| `test_inline_transform_translate` | function | `tests/test_css.c:5037` | `static void test_inline_transform_translate(void **state)` |
| `test_inline_user_select` | function | `tests/test_css.c:4763` | `static void test_inline_user_select(void **state)` |
| `test_is_with_compound_and_long_lists` | function | `tests/test_css.c:6468` | `static void test_is_with_compound_and_long_lists(void **state)` |
| `test_justify_self_parsed` | function | `tests/test_css.c:2290` | `static void test_justify_self_parsed(void **state)` |
| `test_keyframes_content_does_not_crash` | function | `tests/test_css.c:1216` | `static void test_keyframes_content_does_not_crash(void **state)` |
| `test_keyframes_overflow_skips_block_not_sheet` | function | `tests/test_css.c:5977` | `static void test_keyframes_overflow_skips_block_not_sheet(void **state)` |
| `test_layer_block_applies` | function | `tests/test_css.c:1120` | `static void test_layer_block_applies(void **state)` |
| `test_layer_important_reverses` | function | `tests/test_css.c:1155` | `static void test_layer_important_reverses(void **state)` |
| `test_layer_inline_still_wins` | function | `tests/test_css.c:1198` | `static void test_layer_inline_still_wins(void **state)` |
| `test_layer_lists_take_first` | function | `tests/test_css.c:4084` | `static void test_layer_lists_take_first(void **state)` |
| `test_layer_order_statement` | function | `tests/test_css.c:1142` | `static void test_layer_order_statement(void **state)` |
| `test_layout_sheet_cascade_and_unset` | function | `tests/test_css.c:4630` | `static void test_layout_sheet_cascade_and_unset(void **state)` |
| `test_letter_word_spacing` | function | `tests/test_css.c:180` | `static void test_letter_word_spacing(void **state)` |
| `test_lh_unit_is_the_computed_line_height` | function | `tests/test_css.c:1324` | `static void test_lh_unit_is_the_computed_line_height(void **state)` |
| `test_linear_gradient_basic` | function | `tests/test_css.c:550` | `static void test_linear_gradient_basic(void **state)` |
| `test_linear_gradient_directions` | function | `tests/test_css.c:561` | `static void test_linear_gradient_directions(void **state)` |
| `test_linear_gradient_fail_closed` | function | `tests/test_css.c:598` | `static void test_linear_gradient_fail_closed(void **state)` |
| `test_linear_gradient_positions_emitted` | function | `tests/test_css.c:5739` | `static void test_linear_gradient_positions_emitted(void **state)` |
| `test_linear_gradient_stops` | function | `tests/test_css.c:580` | `static void test_linear_gradient_stops(void **state)` |
| `test_list_style_type` | function | `tests/test_css.c:271` | `static void test_list_style_type(void **state)` |
| `test_logical_borders` | function | `tests/test_css.c:4013` | `static void test_logical_borders(void **state)` |
| `test_logical_inset_and_sizes` | function | `tests/test_css.c:5533` | `static void test_logical_inset_and_sizes(void **state)` |
| `test_logical_margin_padding` | function | `tests/test_css.c:5507` | `static void test_logical_margin_padding(void **state)` |
| `test_long_value_components` | function | `tests/test_css.c:6493` | `static void test_long_value_components(void **state)` |
| `test_malformed_inline_no_crash` | function | `tests/test_css.c:744` | `static void test_malformed_inline_no_crash(void **state)` |
| `test_mask_image_url_and_geometry` | function | `tests/test_css.c:4183` | `static void test_mask_image_url_and_geometry(void **state)` |
| `test_math_clamp` | function | `tests/test_css.c:5483` | `static void test_math_clamp(void **state)` |
| `test_math_min_max_top_level` | function | `tests/test_css.c:5471` | `static void test_math_min_max_top_level(void **state)` |
| `test_math_nested_in_calc` | function | `tests/test_css.c:5493` | `static void test_math_nested_in_calc(void **state)` |
| `test_media_and_or` | function | `tests/test_css.c:3021` | `static void test_media_and_or(void **state)` |
| `test_media_prefers_color_scheme` | function | `tests/test_css.c:2990` | `static void test_media_prefers_color_scheme(void **state)` |
| `test_media_query_length_honours_its_unit` | function | `tests/test_css.c:6160` | `static void test_media_query_length_honours_its_unit(void **state)` |
| `test_media_range_syntax_applies` | function | `tests/test_css.c:1047` | `static void test_media_range_syntax_applies(void **state)` |
| `test_media_screen_and_print` | function | `tests/test_css.c:2971` | `static void test_media_screen_and_print(void **state)` |
| `test_media_width_queries` | function | `tests/test_css.c:3006` | `static void test_media_width_queries(void **state)` |
| `test_not_complex_argument` | function | `tests/test_css.c:2018` | `static void test_not_complex_argument(void **state)` |
| `test_not_unreadable_argument_fails_closed` | function | `tests/test_css.c:1996` | `static void test_not_unreadable_argument_fails_closed(void **state)` |
| `test_not_with_pseudo_class` | function | `tests/test_css.c:1968` | `static void test_not_with_pseudo_class(void **state)` |
| `test_opacity` | function | `tests/test_css.c:220` | `static void test_opacity(void **state)` |
| `test_overflow` | function | `tests/test_css.c:3646` | `static void test_overflow(void **state)` |
| `test_parse_null_args` | function | `tests/test_css.c:3055` | `static void test_parse_null_args(void **state)` |
| `test_place_shorthands` | function | `tests/test_css.c:5555` | `static void test_place_shorthands(void **state)` |
| `test_placeholder_pseudo_element` | function | `tests/test_css.c:3957` | `static void test_placeholder_pseudo_element(void **state)` |
| `test_position_and_insets` | function | `tests/test_css.c:3574` | `static void test_position_and_insets(void **state)` |
| `test_property_initial_value` | function | `tests/test_css.c:1515` | `static void test_property_initial_value(void **state)` |
| `test_pseudo_content_attr_fallback` | function | `tests/test_css.c:2381` | `static void test_pseudo_content_attr_fallback(void **state)` |
| `test_pseudo_content_attr_missing_is_empty` | function | `tests/test_css.c:2370` | `static void test_pseudo_content_attr_missing_is_empty(void **state)` |
| `test_pseudo_content_attr_resolves` | function | `tests/test_css.c:2359` | `static void test_pseudo_content_attr_resolves(void **state)` |
| `test_pseudo_content_before_after_separate` | function | `tests/test_css.c:2135` | `static void test_pseudo_content_before_after_separate(void **state)` |
| `test_pseudo_content_decodes_escaped_char` | function | `tests/test_css.c:2172` | `static void test_pseudo_content_decodes_escaped_char(void **state)` |
| `test_pseudo_content_decodes_hex_escape` | function | `tests/test_css.c:2149` | `static void test_pseudo_content_decodes_hex_escape(void **state)` |
| `test_pseudo_content_empty_without_pseudo` | function | `tests/test_css.c:2438` | `static void test_pseudo_content_empty_without_pseudo(void **state)` |
| `test_pseudo_content_escape_eats_terminator_space` | function | `tests/test_css.c:2161` | `static void test_pseudo_content_escape_eats_terminator_space(void **state)` |
| `test_pseudo_content_escapes_fail_closed` | function | `tests/test_css.c:2303` | `static void test_pseudo_content_escapes_fail_closed(void **state)` |
| `test_pseudo_content_none_parses_empty` | function | `tests/test_css.c:2334` | `static void test_pseudo_content_none_parses_empty(void **state)` |
| `test_pseudo_does_not_claim_cascade_slot` | function | `tests/test_css.c:2512` | `static void test_pseudo_does_not_claim_cascade_slot(void **state)` |
| `test_pseudo_element_style` | function | `tests/test_css.c:1418` | `static void test_pseudo_element_style(void **state)` |
| `test_pseudo_empty` | function | `tests/test_css.c:2613` | `static void test_pseudo_empty(void **state)` |
| `test_pseudo_geometry_does_not_leak_to_element` | function | `tests/test_css.c:2456` | `static void test_pseudo_geometry_does_not_leak_to_element(void **state)` |
| `test_pseudo_lang` | function | `tests/test_css.c:2650` | `static void test_pseudo_lang(void **state)` |
| `test_pseudo_link` | function | `tests/test_css.c:1773` | `static void test_pseudo_link(void **state)` |
| `test_pseudo_never_match_keeps_group` | function | `tests/test_css.c:1791` | `static void test_pseudo_never_match_keeps_group(void **state)` |
| `test_pseudo_nth_child` | function | `tests/test_css.c:1849` | `static void test_pseudo_nth_child(void **state)` |
| `test_pseudo_nth_last_child` | function | `tests/test_css.c:1872` | `static void test_pseudo_nth_last_child(void **state)` |
| `test_pseudo_nth_malformed_drops` | function | `tests/test_css.c:2560` | `static void test_pseudo_nth_malformed_drops(void **state)` |
| `test_pseudo_nth_of_type` | function | `tests/test_css.c:2597` | `static void test_pseudo_nth_of_type(void **state)` |
| `test_pseudo_of_type` | function | `tests/test_css.c:2578` | `static void test_pseudo_of_type(void **state)` |
| `test_pseudo_root_and_form_state` | function | `tests/test_css.c:1883` | `static void test_pseudo_root_and_form_state(void **state)` |
| `test_pseudo_single_colon_before_class_tmp` | function | `tests/test_css.c:2346` | `static void test_pseudo_single_colon_before_class_tmp(void **state)` |
| `test_pseudo_single_colon_before_matches` | function | `tests/test_css.c:2210` | `static void test_pseudo_single_colon_before_matches(void **state)` |
| `test_pseudo_specificity` | function | `tests/test_css.c:2525` | `static void test_pseudo_specificity(void **state)` |
| `test_pseudo_structural` | function | `tests/test_css.c:1829` | `static void test_pseudo_structural(void **state)` |
| `test_pseudo_target` | function | `tests/test_css.c:2639` | `static void test_pseudo_target(void **state)` |
| `test_pseudo_unknown_drops_selector` | function | `tests/test_css.c:1907` | `static void test_pseudo_unknown_drops_selector(void **state)` |
| `test_pseudo_with_sibling_combinator` | function | `tests/test_css.c:2543` | `static void test_pseudo_with_sibling_combinator(void **state)` |
| `test_rem_follows_the_root_style_attribute` | function | `tests/test_css.c:1013` | `static void test_rem_follows_the_root_style_attribute(void **state)` |
| `test_rem_rebase_62_5_percent_idiom` | function | `tests/test_css.c:6146` | `static void test_rem_rebase_62_5_percent_idiom(void **state)` |
| `test_rem_rebase_absent_root_declaration_is_byte_identical` | function | `tests/test_css.c:6075` | `static void test_rem_rebase_absent_root_declaration_is_byte_identical(void **state)` |
| `test_rem_rebase_applies_to_box_lengths` | function | `tests/test_css.c:6061` | `static void test_rem_rebase_applies_to_box_lengths(void **state)` |
| `test_rem_rebase_honours_root_pseudo_class` | function | `tests/test_css.c:6087` | `static void test_rem_rebase_honours_root_pseudo_class(void **state)` |
| `test_rem_rebase_ignores_identifier_lookalikes` | function | `tests/test_css.c:6131` | `static void test_rem_rebase_ignores_identifier_lookalikes(void **state)` |
| `test_rem_rebase_leaves_quoted_text_alone` | function | `tests/test_css.c:6120` | `static void test_rem_rebase_leaves_quoted_text_alone(void **state)` |
| `test_rem_rebase_skips_at_rule_prelude` | function | `tests/test_css.c:6097` | `static void test_rem_rebase_skips_at_rule_prelude(void **state)` |
| `test_rem_rebased_on_root_font_size` | function | `tests/test_css.c:6049` | `static void test_rem_rebased_on_root_font_size(void **state)` |
| `test_resolve_el_inline_only` | function | `tests/test_css.c:2671` | `static void test_resolve_el_inline_only(void **state)` |
| `test_resolve_null_safe` | function | `tests/test_css.c:3065` | `static void test_resolve_null_safe(void **state)` |
| `test_selector_escape_inside_not` | function | `tests/test_css.c:1264` | `static void test_selector_escape_inside_not(void **state)` |
| `test_selector_escaped_colon_and_slash` | function | `tests/test_css.c:1240` | `static void test_selector_escaped_colon_and_slash(void **state)` |
| `test_selector_escaped_comma_and_parens` | function | `tests/test_css.c:1255` | `static void test_selector_escaped_comma_and_parens(void **state)` |
| `test_selector_hex_escape` | function | `tests/test_css.c:1248` | `static void test_selector_hex_escape(void **state)` |
| `test_selector_long_class_exact` | function | `tests/test_css.c:1271` | `static void test_selector_long_class_exact(void **state)` |
| `test_sheet_class_and_id` | function | `tests/test_css.c:1567` | `static void test_sheet_class_and_id(void **state)` |
| `test_sheet_compound_selector` | function | `tests/test_css.c:1587` | `static void test_sheet_compound_selector(void **state)` |
| `test_sheet_container_props` | function | `tests/test_css.c:372` | `static void test_sheet_container_props(void **state)` |
| `test_sheet_type_selector` | function | `tests/test_css.c:1556` | `static void test_sheet_type_selector(void **state)` |
| `test_sheet_universal_and_group` | function | `tests/test_css.c:1577` | `static void test_sheet_universal_and_group(void **state)` |
| `test_sibling_mixed_with_child` | function | `tests/test_css.c:1756` | `static void test_sibling_mixed_with_child(void **state)` |
| `test_supports_collects_custom_props` | function | `tests/test_css.c:1110` | `static void test_supports_collects_custom_props(void **state)` |
| `test_supports_is_not_another_browser` | function | `tests/test_css.c:1096` | `static void test_supports_is_not_another_browser(void **state)` |
| `test_supports_true_block_applies` | function | `tests/test_css.c:1070` | `static void test_supports_true_block_applies(void **state)` |
| `test_svg_stroke_and_fill_none` | function | `tests/test_css.c:4031` | `static void test_svg_stroke_and_fill_none(void **state)` |
| `test_table_sheet_cascade` | function | `tests/test_css.c:4806` | `static void test_table_sheet_cascade(void **state)` |
| `test_text_decoration_cascade` | function | `tests/test_css.c:1644` | `static void test_text_decoration_cascade(void **state)` |
| `test_text_decoration_wide_keyword_is_none` | function | `tests/test_css.c:1390` | `static void test_text_decoration_wide_keyword_is_none(void **state)` |
| `test_text_ext_cascade_and_important` | function | `tests/test_css.c:285` | `static void test_text_ext_cascade_and_important(void **state)` |
| `test_text_fill_color` | function | `tests/test_css.c:5667` | `static void test_text_fill_color(void **state)` |
| `test_text_indent` | function | `tests/test_css.c:251` | `static void test_text_indent(void **state)` |
| `test_text_overflow_and_word_break` | function | `tests/test_css.c:4278` | `static void test_text_overflow_and_word_break(void **state)` |
| `test_text_shadow` | function | `tests/test_css.c:198` | `static void test_text_shadow(void **state)` |
| `test_text_transform` | function | `tests/test_css.c:166` | `static void test_text_transform(void **state)` |
| `test_text_wrap_balance` | function | `tests/test_css.c:4046` | `static void test_text_wrap_balance(void **state)` |
| `test_transform_origin` | function | `tests/test_css.c:5236` | `static void test_transform_origin(void **state)` |
| `test_transform_replaces_whole_transform` | function | `tests/test_css.c:4994` | `static void test_transform_replaces_whole_transform(void **state)` |
| `test_transform_z_identity` | function | `tests/test_css.c:4241` | `static void test_transform_z_identity(void **state)` |
| `test_transition_comma_takes_first` | function | `tests/test_css.c:3734` | `static void test_transition_comma_takes_first(void **state)` |
| `test_tweener_align` | function | `tests/test_css.c:3766` | `static void test_tweener_align(void **state)` |
| `test_tweener_flex_factors` | function | `tests/test_css.c:3748` | `static void test_tweener_flex_factors(void **state)` |
| `test_tweener_flex_order` | function | `tests/test_css.c:3742` | `static void test_tweener_flex_order(void **state)` |
| `test_tweener_pack_vocab` | function | `tests/test_css.c:3756` | `static void test_tweener_pack_vocab(void **state)` |
| `test_ua_heading_font_size` | function | `tests/test_css.c:4401` | `static void test_ua_heading_font_size(void **state)` |
| `test_unknown_props_ignored` | function | `tests/test_css.c:541` | `static void test_unknown_props_ignored(void **state)` |
| `test_unlayered_beats_layer_despite_specificity` | function | `tests/test_css.c:1132` | `static void test_unlayered_beats_layer_despite_specificity(void **state)` |
| `test_url_value_dropped` | function | `tests/test_css.c:512` | `static void test_url_value_dropped(void **state)` |
| `test_user_origin` | function | `tests/test_css.c:1168` | `static void test_user_origin(void **state)` |
| `test_vertical_align` | function | `tests/test_css.c:230` | `static void test_vertical_align(void **state)` |
| `test_viewport_units_font_size` | function | `tests/test_css.c:3316` | `static void test_viewport_units_font_size(void **state)` |
| `test_viewport_units_in_calc_and_mathfn` | function | `tests/test_css.c:3308` | `static void test_viewport_units_in_calc_and_mathfn(void **state)` |
| `test_viewport_units_junk_fail_closed` | function | `tests/test_css.c:3324` | `static void test_viewport_units_junk_fail_closed(void **state)` |
| `test_visibility` | function | `tests/test_css.c:3629` | `static void test_visibility(void **state)` |
| `test_vw_resolves_against_render_width` | function | `tests/test_css.c:6008` | `static void test_vw_resolves_against_render_width(void **state)` |
| `test_white_space` | function | `tests/test_css.c:260` | `static void test_white_space(void **state)` |
| `test_white_space_break_spaces` | function | `tests/test_css.c:5621` | `static void test_white_space_break_spaces(void **state)` |
| `test_wide_keyword_resets_earlier_loser` | function | `tests/test_css.c:4523` | `static void test_wide_keyword_resets_earlier_loser(void **state)` |
| `test_z_index_auto_claims_slot` | function | `tests/test_css.c:4064` | `static void test_z_index_auto_claims_slot(void **state)` |
| `main` | function | `tests/test_css_atrule.c:102` | `int main(void)` |
| `sup` | function | `tests/test_css_atrule.c:30` | `static int sup(const char *c)` |
| `test_boolean_combinators` | function | `tests/test_css_atrule.c:41` | `static void test_boolean_combinators(void **state)` |

Next: [SYMBOLS_p26.md](SYMBOLS_p26.md)
