# Subsystem: tests (page 4 of 11)
Previous: [KB_tests_p3.md](KB_tests_p3.md)

## tests/test_exact_key.c
- Layer: testing
- Language: c
- Symbols:
  - `test_same_puts_equal` (function, line 11) `static void test_same_puts_equal(void **state)`
  - `test_byte_or_length_differs` (function, line 28) `static void test_byte_or_length_differs(void **state)`
  - `test_growth_across_many_puts` (function, line 48) `static void test_growth_across_many_puts(void **state)`
  - `test_bad_never_equal` (function, line 67) `static void test_bad_never_equal(void **state)`
  - `test_swap_and_null_safety` (function, line 94) `static void test_swap_and_null_safety(void **state)`
  - `main` (function, line 123) `int main(void)`
- Depends on: `include/exact_key.h`

## tests/test_ext_api.c
- Doc: call: #include <string.h> #include <cmocka.h> #include "ext_api.h" static const char MANIFEST[]...
- Layer: testing
- Language: c
- Symbols:
  - `call` (function, line 24) `static const char *call(xa_state *s, const char *c)`
  - `fresh` (function, line 33) `static xa_state *fresh(void)`
  - `test_storage` (function, line 41) `static void test_storage(void **state)`
  - `test_permissions_and_rulesets` (function, line 75) `static void test_permissions_and_rulesets(void **state)`
  - `test_registered_content_scripts` (function, line 145) `static void test_registered_content_scripts(void **state)`
  - `test_wire` (function, line 180) `static void test_wire(void **state)`
  - `test_inject` (function, line 222) `static void test_inject(void **state)`
  - `changes` (function, line 281) `static const char *changes(xa_state *s, const char *c, int *bg_only)`
  - `test_storage_changes` (function, line 291) `static void test_storage_changes(void **state)`
  - `test_tabs` (function, line 336) `static void test_tabs(void **state)`
  - `test_storage_persist` (function, line 382) `static void test_storage_persist(void **state)`
  - `main` (function, line 426) `int main(void)`
- Depends on: `include/ext_api.h`

## tests/test_ext_msg.c
- Doc: win: /* a tab that owes an answer goes away: the bg hears "x" assert_int_equal(xm_from_bg(&x, 2...
- Layer: testing
- Language: c
- Symbols:
  - `test_parse_and_format` (function, line 13) `static void test_parse_and_format(void **state)`
  - `test_router` (function, line 40) `static void test_router(void **state)`
  - `test_capacity` (function, line 77) `static void test_capacity(void **state)`
  - `test_round_trips` (function, line 91) `static void test_round_trips(void **state)`
  - `win` (function, line 145) `static void win(xm_router *x, uint32_t uid, uint16_t ext, const char *m, xm_delivery *d, int want)`
  - `test_bg_ports` (function, line 151) `static void test_bg_ports(void **state)`
  - `test_ports` (function, line 224) `static void test_ports(void **state)`
  - `main` (function, line 314) `int main(void)`
- Depends on: `include/ext_msg.h`

## tests/test_ext_persist.c
- Doc: only_file: static int setup(void **state) { (void)state; strcpy(g_dir...
- Layer: testing
- Language: c
- Symbols:
  - `setup` (function, line 21) `static int setup(void **state)`
  - `teardown` (function, line 27) `static int teardown(void **state)`
  - `only_file` (function, line 35) `static void only_file(char *out, size_t cap)`
  - `test_round_trip_and_names` (function, line 51) `static void test_round_trip_and_names(void **state)`
  - `test_tampered` (function, line 94) `static void test_tampered(void **state)`
  - `main` (function, line 115) `int main(void)`
  - `_GNU_SOURCE` (macro, line 4) `#define _GNU_SOURCE`
- Depends on: `include/ext_persist.h`

## tests/test_fb_cmdline.c
- Layer: testing
- Language: c
- Symbols:
  - `test_history_walks_and_restores_the_draft` (function, line 11) `static void test_history_walks_and_restores_the_draft(void **state)`
  - `test_history_is_bounded_and_push_returns_to_live` (function, line 31) `static void test_history_is_bounded_and_push_returns_to_live(void **state)`
  - `test_complete_split` (function, line 50) `static void test_complete_split(void **state)`
  - `test_names_expr_quotes_the_base` (function, line 69) `static void test_names_expr_quotes_the_base(void **state)`
  - `test_pick_common_prefix_and_list` (function, line 79) `static void test_pick_common_prefix_and_list(void **state)`
  - `test_filter` (function, line 98) `static void test_filter(void **state)`
  - `main` (function, line 117) `int main(void)`
- Depends on: `include/fb_cmdline.h`, `include/freebug.h`

## tests/test_fb_panes.c
- Doc: test_net_pane_shows_timing_and_headers: assert_int_equal(fbp_expr(FBP_CONSOLE, "", 0, out...
- Layer: testing
- Language: c
- Symbols:
  - `test_labels_and_names` (function, line 9) `static void test_labels_and_names(void **state)`
  - `test_wrap_is_cyclic_and_total` (function, line 28) `static void test_wrap_is_cyclic_and_total(void **state)`
  - `test_hit_test_inverts_the_layout` (function, line 38) `static void test_hit_test_inverts_the_layout(void **state)`
  - `test_quote_escapes_and_fails_closed` (function, line 57) `static void test_quote_escapes_and_fails_closed(void **state)`
  - `test_expr_per_tab` (function, line 83) `static void test_expr_per_tab(void **state)`
  - `assert_true` (function, line 91) `assert_true(strncmp(out, "(function(q)`
  - `test_net_pane_shows_timing_and_headers` (function, line 100) `static void test_net_pane_shows_timing_and_headers(void **state)`
  - `test_profile_and_throws_tabs` (function, line 112) `static void test_profile_and_throws_tabs(void **state)`
  - `test_dom_and_storage_tabs` (function, line 127) `static void test_dom_and_storage_tabs(void **state)`
  - `test_expr_selector_cannot_escape_the_literal` (function, line 144) `static void test_expr_selector_cannot_escape_the_literal(void **state)`
  - `main` (function, line 167) `int main(void)`
- Depends on: `include/fb_panes.h`

## tests/test_find_text.c
- Doc: Suite for find_text (spec/find_text.md).
- Layer: testing
- Language: c
- Symbols:
  - `run` (function, line 10) `static size_t run(const ft_piece *p, size_t n, const char *q, ft_match *m, size_t cap,
          ...`
  - `test_across_gap` (function, line 19) `static void test_across_gap(void **state)`
  - `test_across_pieces_without_gap` (function, line 31) `static void test_across_pieces_without_gap(void **state)`
  - `test_diacritics_and_case` (function, line 42) `static void test_diacritics_and_case(void **state)`
  - `test_whitespace_runs` (function, line 58) `static void test_whitespace_runs(void **state)`
  - `test_non_overlapping_and_cap` (function, line 71) `static void test_non_overlapping_and_cap(void **state)`
  - `test_match_never_starts_on_space` (function, line 83) `static void test_match_never_starts_on_space(void **state)`
  - `test_invalid_utf8_bounded` (function, line 91) `static void test_invalid_utf8_bounded(void **state)`
  - `test_spans` (function, line 101) `static void test_spans(void **state)`
  - `test_step` (function, line 120) `static void test_step(void **state)`
  - `test_rejects_bad_input` (function, line 130) `static void test_rejects_bad_input(void **state)`
  - `main` (function, line 144) `int main(void)`
- Depends on: `include/find_text.h`

## tests/test_flex_layout.c
- Doc: test_grid_column_count_for_column_flow: Given `grid-auto-flow: column` with no explicit rows...
- Layer: testing
- Language: c
- Symbols:
  - `assert_item` (function, line 26) `static void assert_item(fx_result r, double pos, double size)`
  - `test_grow_equal` (function, line 31) `static void test_grow_equal(void **state)`
  - `test_grow_weighted` (function, line 40) `static void test_grow_weighted(void **state)`
  - `test_shrink_equal` (function, line 49) `static void test_shrink_equal(void **state)`
  - `test_shrink_with_min_clamp` (function, line 58) `static void test_shrink_with_min_clamp(void **state)`
  - `test_gap_start` (function, line 68) `static void test_gap_start(void **state)`
  - `test_justify_center` (function, line 77) `static void test_justify_center(void **state)`
  - `test_justify_end` (function, line 86) `static void test_justify_end(void **state)`
  - `test_justify_space_between` (function, line 95) `static void test_justify_space_between(void **state)`
  - `test_justify_space_around` (function, line 104) `static void test_justify_space_around(void **state)`
  - `test_justify_space_evenly` (function, line 113) `static void test_justify_space_evenly(void **state)`
  - `test_space_between_single_item_is_start` (function, line 123) `static void test_space_between_single_item_is_start(void **state)`
  - `test_negative_fields_clamped` (function, line 131) `static void test_negative_fields_clamped(void **state)`
  - `test_grid_column_count_for_column_flow` (function, line 145) `static void test_grid_column_count_for_column_flow(void **state)`
  - `test_autofill_count` (function, line 158) `static void test_autofill_count(void **state)`
  - `test_flex_zero_items_is_noop` (function, line 168) `static void test_flex_zero_items_is_noop(void **state)`
  - `test_flex_errors` (function, line 173) `static void test_flex_errors(void **state)`
  - `test_grid_columns` (function, line 185) `static void test_grid_columns(void **state)`
  - `test_grid_columns_too_narrow_clamps_to_zero` (function, line 197) `static void test_grid_columns_too_narrow_clamps_to_zero(void **state)`
  - `test_grid_columns_edges` (function, line 204) `static void test_grid_columns_edges(void **state)`
  - `test_grid_cell` (function, line 214) `static void test_grid_cell(void **state)`
  - `test_grid_weighted_fr` (function, line 225) `static void test_grid_weighted_fr(void **state)`
  - `test_grid_weighted_fixed_px_reserved_first` (function, line 237) `static void test_grid_weighted_fixed_px_reserved_first(void **state)`
  - `test_grid_weighted_all_auto_matches_equal` (function, line 249) `static void test_grid_weighted_all_auto_matches_equal(void **state)`
  - `test_grid_weighted_fixed_overflow_zeroes_fr` (function, line 262) `static void test_grid_weighted_fixed_overflow_zeroes_fr(void **state)`
  - `test_grid_weighted_errors` (function, line 272) `static void test_grid_weighted_errors(void **state)`
  - `test_grid_place_span_basic` (function, line 282) `static void test_grid_place_span_basic(void **state)`
  - `test_grid_place_span_wraps_when_it_does_not_fit` (function, line 293) `static void test_grid_place_span_wraps_when_it_does_not_fit(void **state)`
  - `test_grid_place_span_clamps_and_defaults` (function, line 305) `static void test_grid_place_span_clamps_and_defaults(void **state)`
  - `test_grid_place_rowspan` (function, line 321) `static void test_grid_place_rowspan(void **state)`
  - `test_float_pack_left` (function, line 338) `static void test_float_pack_left(void **state)`
  - `test_float_pack_left_and_right` (function, line 349) `static void test_float_pack_left_and_right(void **state)`
  - `test_float_pack_two_right` (function, line 361) `static void test_float_pack_two_right(void **state)`
  - `article` (function, line 378) `* article (slashdot-cols probe: score 13.41). */

static void test_float_pack_m_holy_grail_pull_u...`
  - `quantum` (function, line 401) `* rounding quantum (half a per-mille of the band), summed along the row. */
static void test_floa...`
  - `test_grid_minmax_mdn` (function, line 427) `static void test_grid_minmax_mdn(void **state)`
  - `test_grid_minmax_fr_floor` (function, line 446) `static void test_grid_minmax_fr_floor(void **state)`
  - `test_grid_minmax_legacy_identical` (function, line 462) `static void test_grid_minmax_legacy_identical(void **state)`
  - `test_float_pack_m_zero_margins_match_wrap` (function, line 478) `static void test_float_pack_m_zero_margins_match_wrap(void **state)`
  - `test_float_pack_m_positive_margin_widens` (function, line 498) `static void test_float_pack_m_positive_margin_widens(void **state)`
  - `test_float_pack_m_right_float_negative_margin` (function, line 514) `static void test_float_pack_m_right_float_negative_margin(void **state)`
  - `test_float_pack_m_errors` (function, line 530) `static void test_float_pack_m_errors(void **state)`
  - `test_float_insets_left_overlapping_line` (function, line 555) `static void test_float_insets_left_overlapping_line(void **state)`
  - `test_float_insets_line_past_bottom_is_full_width` (function, line 565) `static void test_float_insets_line_past_bottom_is_full_width(void **state)`
  - `test_float_insets_right` (function, line 582) `static void test_float_insets_right(void **state)`
  - `test_float_insets_both_sides_take_the_tightest` (function, line 592) `static void test_float_insets_both_sides_take_the_tightest(void **state)`
  - `test_float_insets_never_starve_the_line` (function, line 607) `static void test_float_insets_never_starve_the_line(void **state)`
  - `test_float_insets_edges` (function, line 629) `static void test_float_insets_edges(void **state)`
  - `test_float_pack_edges` (function, line 649) `static void test_float_pack_edges(void **state)`
  - `test_float_pack_wrap_full_width_stack` (function, line 665) `static void test_float_pack_wrap_full_width_stack(void **state)`
  - `test_float_pack_wrap_fits_matches_v1` (function, line 679) `static void test_float_pack_wrap_fits_matches_v1(void **state)`
  - `test_float_pack_wrap_partial` (function, line 702) `static void test_float_pack_wrap_partial(void **state)`
  - `test_float_pack_wrap_errors` (function, line 725) `static void test_float_pack_wrap_errors(void **state)`
  - `test_justify_name` (function, line 734) `static void test_justify_name(void **state)`
  - `test_auto_min_size_is_min_content` (function, line 750) `static void test_auto_min_size_is_min_content(void **state)`
  - `test_multicol_used_counts` (function, line 783) `static void test_multicol_used_counts(void **state)`
  - `test_multicol_used_edges` (function, line 820) `static void test_multicol_used_edges(void **state)`
  - `test_area_hash_basics` (function, line 889) `static void test_area_hash_basics(void **state)`
  - `test_areas_parse_and_resolve` (function, line 901) `static void test_areas_parse_and_resolve(void **state)`
  - `test_areas_null_cell` (function, line 935) `static void test_areas_null_cell(void **state)`
  - `test_areas_rect_spans_rows_and_cols` (function, line 950) `static void test_areas_rect_spans_rows_and_cols(void **state)`
  - `test_areas_non_rectangular_is_rejected` (function, line 967) `static void test_areas_non_rectangular_is_rejected(void **state)`
  - `test_areas_parse_fails_closed` (function, line 981) `static void test_areas_parse_fails_closed(void **state)`
  - `test_areas_parse_bounds` (function, line 999) `static void test_areas_parse_bounds(void **state)`
  - `test_grid_line_side` (function, line 1028) `static void test_grid_line_side(void **state)`
  - `test_grid_line_parse` (function, line 1056) `static void test_grid_line_parse(void **state)`
  - `test_grid_line_resolve_table` (function, line 1075) `static void test_grid_line_resolve_table(void **state)`
  - `test_grid_place_fixed_col_auto_row` (function, line 1106) `static void test_grid_place_fixed_col_auto_row(void **state)`
  - `test_grid_place_null_fixed_is_unchanged` (function, line 1137) `static void test_grid_place_null_fixed_is_unchanged(void **state)`
  - `test_grid_place_explicit_out_of_range_clamps` (function, line 1149) `static void test_grid_place_explicit_out_of_range_clamps(void **state)`
  - `test_auto_margins_push_right_and_center` (function, line 1160) `static void test_auto_margins_push_right_and_center(void **state)`
  - `test_column_place_stack_and_justify` (function, line 1193) `static void test_column_place_stack_and_justify(void **state)`
  - `test_cross_offset` (function, line 1222) `static void test_cross_offset(void **state)`
  - `test_column_place_auto_margins` (function, line 1236) `static void test_column_place_auto_margins(void **state)`
  - `test_flex_bounds_do_not_shift_the_share` (function, line 1278) `static void test_flex_bounds_do_not_shift_the_share(void **state)`
  - `main` (function, line 1306) `int main(void)`
  - `to` (function, line 296) `* jumps to (1,0);`
- Depends on: `include/flex_layout.h`

## tests/test_form.c
- Layer: testing
- Language: c
- Symbols:
  - `test_encode_basic` (function, line 24) `static void test_encode_basic(void **state)`
  - `test_encode_space_and_reserved` (function, line 34) `static void test_encode_space_and_reserved(void **state)`
  - `test_encode_unreserved_kept` (function, line 43) `static void test_encode_unreserved_kept(void **state)`
  - `test_encode_empty_and_nameless` (function, line 51) `static void test_encode_empty_and_nameless(void **state)`
  - `test_encode_overflow_fails_closed` (function, line 59) `static void test_encode_overflow_fails_closed(void **state)`
  - `test_encode_null_args` (function, line 67) `static void test_encode_null_args(void **state)`
  - `test_get_relative_action_on_https_base` (function, line 78) `static void test_get_relative_action_on_https_base(void **state)`
  - `test_get_absolute_https_action_ignores_base` (function, line 89) `static void test_get_absolute_https_action_ignores_base(void **state)`
  - `test_get_empty_action_submits_to_base` (function, line 100) `static void test_get_empty_action_submits_to_base(void **state)`
  - `test_get_replaces_existing_query` (function, line 109) `static void test_get_replaces_existing_query(void **state)`
  - `test_get_action_cleaned_of_whitespace` (function, line 119) `static void test_get_action_cleaned_of_whitespace(void **state)`
  - `test_post_builds_body` (function, line 130) `static void test_post_builds_body(void **state)`
  - `test_block_http_downgrade` (function, line 145) `static void test_block_http_downgrade(void **state)`
  - `test_block_foreign_scheme` (function, line 155) `static void test_block_foreign_scheme(void **state)`
  - `test_block_relative_action_on_local_base` (function, line 164) `static void test_block_relative_action_on_local_base(void **state)`
  - `test_block_too_many_fields` (function, line 173) `static void test_block_too_many_fields(void **state)`
  - `test_block_null_field_name` (function, line 183) `static void test_block_null_field_name(void **state)`
  - `test_build_null_args` (function, line 192) `static void test_build_null_args(void **state)`
  - `test_get_no_fields_still_navigates` (function, line 199) `static void test_get_no_fields_still_navigates(void **state)`
  - `main` (function, line 207) `int main(void)`
- Depends on: `include/form.h`

## tests/test_frame_broker.c
- Doc: test_frame_broker -- CMocka suite for the pure iframe tree + postMessage router.
- Layer: testing
- Language: c
- Symbols:
  - `test_origin_of` (function, line 12) `static void test_origin_of(void **state)`
  - `build` (function, line 27) `static void build(fbk_table *t, int *a, int *b)`
  - `test_parent_top_child_routes` (function, line 33) `static void test_parent_top_child_routes(void **state)`
  - `test_any_frame_by_serial` (function, line 47) `static void test_any_frame_by_serial(void **state)`
  - `test_siblings_not_addressable` (function, line 68) `static void test_siblings_not_addressable(void **state)`
  - `test_target_origin` (function, line 78) `static void test_target_origin(void **state)`
  - `test_opaque_never_matches_exact` (function, line 92) `static void test_opaque_never_matches_exact(void **state)`
  - `test_size_and_dead_frames` (function, line 101) `static void test_size_and_dead_frames(void **state)`
  - `test_limits_fail_closed` (function, line 113) `static void test_limits_fail_closed(void **state)`
  - `test_remove_subtree_and_top` (function, line 125) `static void test_remove_subtree_and_top(void **state)`
  - `main` (function, line 139) `int main(void)`
- Depends on: `include/frame_broker.h`

## tests/test_frame_clock.c
- Layer: testing
- Language: c
- Symbols:
  - `test_set_active_and_needs_tick` (function, line 23) `static void test_set_active_and_needs_tick(void **state)`
  - `test_set_active_twice` (function, line 36) `static void test_set_active_twice(void **state)`
  - `test_null_safe` (function, line 45) `static void test_null_safe(void **state)`
  - `main` (function, line 53) `int main(void)`
- Depends on: `include/frame_clock.h`

## tests/test_frame_host.c
- Doc: on_top_msg: static const char FRAME_PAGE[] = "<html><body><script>"...
- Layer: testing
- Language: c
- Symbols:
  - `on_top_msg` (function, line 45) `static void on_top_msg(void *ctx, const char *data, size_t len)`
  - `stub_fetch` (function, line 52) `static int stub_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl...`
  - `btn_fetch` (function, line 77) `static int btn_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,...`
  - `uid_src` (function, line 93) `static uint32_t uid_src(void *ctx)`
  - `win_sink` (function, line 95) `static void win_sink(void *ctx, uint32_t uid, const char *url, const tab_page *page)`
  - `test_frame_window_click_open_and_message` (function, line 107) `static void test_frame_window_click_open_and_message(void **state)`
  - `port_fetch` (function, line 164) `static int port_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl...`
  - `port_hook` (function, line 177) `static size_t port_hook(void *ctx, uint32_t from, uint32_t to, const char *ports, size_t len,
   ...`
  - `test_transferred_port_round_trip` (function, line 193) `static void test_transferred_port_round_trip(void **state)`
  - `sib_fetch` (function, line 272) `static int sib_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,...`
  - `test_sibling_frames_by_name` (function, line 286) `static void test_sibling_frames_by_name(void **state)`
  - `redir_fetch` (function, line 313) `static int redir_fetch(void *ctx, const char *method, const char *url, const char *body, size_t b...`
  - `test_redirected_frame_has_its_real_origin` (function, line 324) `static void test_redirected_frame_has_its_real_origin(void **state)`
  - `test_open_route_both_ways_and_drop_mismatch` (function, line 344) `static void test_open_route_both_ways_and_drop_mismatch(void **state)`
  - `test_frame_view_is_exposed_for_painting` (function, line 378) `static void test_frame_view_is_exposed_for_painting(void **state)`
  - `test_removing_iframe_closes_worker` (function, line 402) `static void test_removing_iframe_closes_worker(void **state)`
  - `test_failed_fetch_leaves_no_frame` (function, line 427) `static void test_failed_fetch_leaves_no_frame(void **state)`
  - `sleep_ms` (function, line 446) `static void sleep_ms(long ms)`
  - `slow_stub_fetch` (function, line 451) `static int slow_stub_fetch(void *ctx, const char *method, const char *url, const char *body, size...`
  - `ms_since` (function, line 457) `static long ms_since(const struct timespec *a)`
  - `test_async_frames_load_off_thread` (function, line 463) `static void test_async_frames_load_off_thread(void **state)`
  - `eng_open` (function, line 506) `static void *eng_open(tab *t)`
  - `eng_close` (function, line 507) `static void eng_close(void *e)`
  - `test_frame_media_engine_is_balanced` (function, line 509) `static void test_frame_media_engine_is_balanced(void **state)`
  - `test_bad_args` (function, line 549) `static void test_bad_args(void **state)`
  - `log_fetch` (function, line 566) `static int log_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,...`
  - `count_text` (function, line 578) `static size_t count_text(const fb_buffer *b, const char *needle, const char *file)`
  - `test_frame_console_reaches_host_once` (function, line 588) `static void test_frame_console_reaches_host_once(void **state)`
  - `busy_fetch` (function, line 628) `static int busy_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl...`
  - `test_async_frame_ticks_do_not_block` (function, line 640) `static void test_async_frame_ticks_do_not_block(void **state)`
  - `geom_fetch` (function, line 676) `static int geom_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl...`
  - `geometry_case` (function, line 688) `static void geometry_case(int async)`
  - `test_frame_geometry_reaches_frame_js` (function, line 725) `static void test_frame_geometry_reaches_frame_js(void **state)`
  - `drag_fetch` (function, line 740) `static int drag_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl...`
  - `test_frame_pointer_drag` (function, line 752) `static void test_frame_pointer_drag(void **state)`
  - `vid_fetch` (function, line 793) `static int vid_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,...`
  - `red_frames` (function, line 810) `static int red_frames(const uint8_t *b, size_t n, mf_set *out)`
  - `video_frame_case` (function, line 820) `static void video_frame_case(tab_media_fn dec, const char *want)`
  - `test_frame_draws_its_video` (function, line 839) `static void test_frame_draws_its_video(void **state)`
  - `key_fetch` (function, line 853) `static int key_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,...`
  - `test_frame_keyboard` (function, line 865) `static void test_frame_keyboard(void **state)`
  - `test_frame_load_event_reaches_parent` (function, line 900) `static void test_frame_load_event_reaches_parent(void **state)`
  - `main` (function, line 933) `int main(int argc, char **argv)`
  - `_POSIX_C_SOURCE` (macro, line 1) `#define _POSIX_C_SOURCE`
- Depends on: `include/frame_broker.h`, `include/frame_host.h`, `include/media_frames.h`, `include/msg_port.h`, `include/tab.h`, `tests/tiny_mp4.h`

## tests/test_freebug.c
- Layer: testing
- Language: c
- Symbols:
  - `test_push_and_read` (function, line 21) `static void test_push_and_read(void **state)`
  - `test_empty_and_null_text` (function, line 46) `static void test_empty_and_null_text(void **state)`
  - `test_count_cap_fails_closed` (function, line 59) `static void test_count_cap_fails_closed(void **state)`
  - `test_entry_truncated_not_dropped` (function, line 75) `static void test_entry_truncated_not_dropped(void **state)`
  - `test_total_bytes_cap_fails_closed` (function, line 93) `static void test_total_bytes_cap_fails_closed(void **state)`
  - `test_level_clamped` (function, line 118) `static void test_level_clamped(void **state)`
  - `test_level_name` (function, line 129) `static void test_level_name(void **state)`
  - `test_reset_reuses_and_no_leak` (function, line 140) `static void test_reset_reuses_and_no_leak(void **state)`
  - `test_free_idempotent` (function, line 161) `static void test_free_idempotent(void **state)`
  - `test_push_loc_records_location` (function, line 175) `static void test_push_loc_records_location(void **state)`
  - `test_push_loc_null_file_and_negative_nums` (function, line 197) `static void test_push_loc_null_file_and_negative_nums(void **state)`
  - `test_push_loc_file_truncated` (function, line 214) `static void test_push_loc_file_truncated(void **state)`
  - `main` (function, line 228) `int main(void)`
- Depends on: `include/freebug.h`

## tests/test_freedom.c
- Doc: run_freedom_raw: Runs the binary with a raw argument string (no implicit --headless), capturing...
- Layer: testing
- Language: c
- Symbols:
  - `run_freedom` (function, line 32) `static int run_freedom(const char *arg, char *out, size_t out_size, int *exit_status)`
  - `run_freedom_raw` (function, line 54) `static int run_freedom_raw(const char *args, int *exit_status)`
  - `is_pdf_file` (function, line 66) `static int is_pdf_file(const char *path)`
  - `is_png_file` (function, line 76) `static int is_png_file(const char *path)`
  - `cleanup_files` (function, line 86) `static void cleanup_files(void)`
  - `read_file_all` (function, line 92) `static uint8_t *read_file_all(const char *path, size_t *out_len)`
  - `test_help` (function, line 109) `static void test_help(void **state)`
  - `test_version` (function, line 118) `static void test_version(void **state)`
  - `test_no_args` (function, line 127) `static void test_no_args(void **state)`
  - `test_local_html` (function, line 137) `static void test_local_html(void **state)`
  - `test_headless_js_measures_real_geometry` (function, line 163) `static void test_headless_js_measures_real_geometry(void **state)`
  - `test_headless_intersection_observer_reveals_visible_only` (function, line 191) `static void test_headless_intersection_observer_reveals_visible_only(void **state)`
  - `test_headless_timer_navigation_followed` (function, line 220) `static void test_headless_timer_navigation_followed(void **state)`
  - `test_local_form_renders_inputs` (function, line 243) `static void test_local_form_renders_inputs(void **state)`
  - `test_missing_file` (function, line 269) `static void test_missing_file(void **state)`
  - `test_download_pdf_local` (function, line 279) `static void test_download_pdf_local(void **state)`
  - `test_download_pdf_requires_path` (function, line 305) `static void test_download_pdf_requires_path(void **state)`
  - `test_download_png_local` (function, line 314) `static void test_download_png_local(void **state)`
  - `png_leftmost_ink` (function, line 366) `static int png_leftmost_ink(const img_pixels *px, uint32_t y0, uint32_t y1, uint32_t *row)`
  - `lost` (function, line 382) `* lost (every code sample on animate.css lost its leading characters). */
static void test_pre_le...`
  - `test_download_png_svg_in_button_stays_in_its_box` (function, line 427) `static void test_download_png_svg_in_button_stays_in_its_box(void **state)`
  - `test_download_png_overflow_clips_at_padding_box` (function, line 465) `static void test_download_png_overflow_clips_at_padding_box(void **state)`
  - `test_download_png_background_clip_content_and_padding_box` (function, line 506) `static void test_download_png_background_clip_content_and_padding_box(void **state)`
  - `test_grid_item_nested_box_keeps_padding` (function, line 645) `static void test_grid_item_nested_box_keeps_padding(void **state)`
  - `test_line_height_leading_is_split_above_and_below` (function, line 714) `static void test_line_height_leading_is_split_above_and_below(void **state)`
  - `render_html_pixels` (function, line 756) `static int render_html_pixels(const char *html, img_pixels *out)`
  - `count_color_in_row` (function, line 783) `static int count_color_in_row(const img_pixels *px, uint32_t y, uint32_t rgb)`
  - `test_inline_horizontal_padding_spaces_neighbours` (function, line 796) `static void test_inline_horizontal_padding_spaces_neighbours(void **state)`
  - `test_inline_box_paints_padding_around_text` (function, line 820) `static void test_inline_box_paints_padding_around_text(void **state)`
  - `test_download_png_images_local` (function, line 845) `static void test_download_png_images_local(void **state)`
  - `test_download_png_requires_path` (function, line 906) `static void test_download_png_requires_path(void **state)`
  - `test_download_png_negative_zindex_paints_behind_inflow` (function, line 922) `static void test_download_png_negative_zindex_paints_behind_inflow(void **state)`
  - `test_download_png_overflow_cell_clip_not_shifted` (function, line 979) `static void test_download_png_overflow_cell_clip_not_shifted(void **state)`
  - `test_download_png_degenerate_transform_paints_rest` (function, line 1028) `static void test_download_png_degenerate_transform_paints_rest(void **state)`
  - `test_download_png_positioned_overflow_clips_own_content` (function, line 1079) `static void test_download_png_positioned_overflow_clips_own_content(void **state)`
  - `blend` (function, line 1127) `* not some other blend (double-composited or wrong alpha). */
static void test_download_png_group...`
  - `test_download_png_absolute_shrinks_and_anchors_right` (function, line 1192) `static void test_download_png_absolute_shrinks_and_anchors_right(void **state)`
  - `ink_width` (function, line 1266) `static double ink_width(const char *html)`
  - `test_absolute_font_size_lands_exact` (function, line 1313) `static void test_absolute_font_size_lands_exact(void **state)`
  - `test_author_font_size_on_heading_replaces_ua_scale` (function, line 1331) `static void test_author_font_size_on_heading_replaces_ua_scale(void **state)`
  - `test_heading_colour_matches_body_text` (function, line 1351) `static void test_heading_colour_matches_body_text(void **state)`
  - `test_author_can_unbold_a_heading` (function, line 1406) `static void test_author_can_unbold_a_heading(void **state)`
  - `test_absolute_span_honours_right_bottom` (function, line 1425) `static void test_absolute_span_honours_right_bottom(void **state)`
  - `test_download_png_nested_flex_lays_out_on_one_row` (function, line 1495) `static void test_download_png_nested_flex_lays_out_on_one_row(void **state)`
  - `test_download_png_inline_block_flows_in_line` (function, line 1574) `static void test_download_png_inline_block_flows_in_line(void **state)`
  - `test_inline_run_boundary_does_not_invent_space` (function, line 1647) `static void test_inline_run_boundary_does_not_invent_space(void **state)`
  - `test_inline_run_boundary_collapses_runs_of_space` (function, line 1668) `static void test_inline_run_boundary_collapses_runs_of_space(void **state)`
  - `test_download_png_inline_replaced_share_row` (function, line 1688) `static void test_download_png_inline_replaced_share_row(void **state)`
  - `test_download_png_broken_image_keeps_row_order` (function, line 1748) `static void test_download_png_broken_image_keeps_row_order(void **state)`
  - `test_download_png_replaced_pct_width` (function, line 1800) `static void test_download_png_replaced_pct_width(void **state)`
  - `wf_test_host_font` (function, line 1879) `static uint8_t *wf_test_host_font(const char *name, size_t *out_n)`
  - `test_download_png_webfont_shapes` (function, line 1900) `static void test_download_png_webfont_shapes(void **state)`
  - `test_download_png_line_height_zero_does_not_shrink_line` (function, line 2022) `static void test_download_png_line_height_zero_does_not_shrink_line(void **state)`
  - `blend` (function, line 2153) `* visibly different from either input color or an OVER blend (which would show
 * opaque blue). E...`
  - `markup` (function, line 2283) `* against an unrotated control render of the identical markup (a 50-char-wide box
 * at x:[24,975...`
  - `markup` (function, line 2342) `* unscaled control render of the identical markup (box y:[24,49] at x=500,
 * center y~36.5): y=2...`
  - `test_dump_console_shows_output_and_error` (function, line 2401) `static void test_dump_console_shows_output_and_error(void **state)`
  - `test_no_dump_console_without_flag` (function, line 2436) `static void test_no_dump_console_without_flag(void **state)`
  - `test_dump_dom_prints_render_tree` (function, line 2461) `static void test_dump_dom_prints_render_tree(void **state)`
  - `ballooned` (function, line 2494) `* ballooned (body + wrapper re-opened per child) and the LAST wrapper piece
 * became the contain...`
  - `test_dump_layout_oof_subtree_real_layout` (function, line 2563) `static void test_dump_layout_oof_subtree_real_layout(void **state)`
  - `test_dump_layout_total_h_covers_overflowing_content` (function, line 2607) `static void test_dump_layout_total_h_covers_overflowing_content(void **state)`
  - `dump_layout_of` (function, line 2635) `static void dump_layout_of(const char *html, const char *path, char *out, size_t cap)`
  - `test_dump_layout_table_cells_do_not_reopen_wrappers` (function, line 2679) `static void test_dump_layout_table_cells_do_not_reopen_wrappers(void **state)`
  - `test_dump_layout_margin_before_container_in_wrapper` (function, line 2704) `static void test_dump_layout_margin_before_container_in_wrapper(void **state)`
  - `it` (function, line 2733) `* the clip does not hide it (slashdot with JS on, tanda 53). */
static void test_dump_layout_rail...`
  - `nav_layout_of` (function, line 2771) `static void nav_layout_of(const char *html, const char *path, char *out, size_t cap)`
  - `test_dump_layout_fixed_header_float_navs` (function, line 2836) `static void test_dump_layout_fixed_header_float_navs(void **state)`
  - `test_dump_layout_float_counts_icon_atom` (function, line 2864) `static void test_dump_layout_float_counts_icon_atom(void **state)`
  - `test_dump_layout_flex_item_sibling_boxes` (function, line 2884) `static void test_dump_layout_flex_item_sibling_boxes(void **state)`
  - `test_dump_layout_two_auto_floats_shrink_to_fit` (function, line 3002) `static void test_dump_layout_two_auto_floats_shrink_to_fit(void **state)`
  - `test_dump_layout_deferred_float_column_shrinks_to_content` (function, line 3041) `static void test_dump_layout_deferred_float_column_shrinks_to_content(void **state)`
  - `test_dump_layout_float_band_keeps_wrapper_width` (function, line 3080) `static void test_dump_layout_float_band_keeps_wrapper_width(void **state)`
  - `test_dump_layout_nested_padded_item_opens_once` (function, line 3119) `static void test_dump_layout_nested_padded_item_opens_once(void **state)`
  - `test_dump_layout_float_pct_widths_resolve_once` (function, line 3163) `static void test_dump_layout_float_pct_widths_resolve_once(void **state)`
  - `layout_of` (function, line 3199) `static void layout_of(const char *html, const char *path, char *out, size_t cap)`
  - `has_box` (function, line 3213) `static int has_box(const char *out, double w, double h, double t0, double t1)`
  - `has_box_x` (function, line 3227) `static int has_box_x(const char *out, double x0, double w0)`
  - `has_row_x` (function, line 3240) `static int has_row_x(const char *out, double x0)`
  - `has_sub_x` (function, line 3251) `static int has_sub_x(const char *out, double x0)`
  - `test_dump_layout_relative_offset_moves_content` (function, line 3263) `static void test_dump_layout_relative_offset_moves_content(void **state)`
  - `test_dump_layout_inline_abs_static_position_on_line` (function, line 3280) `static void test_dump_layout_inline_abs_static_position_on_line(void **state)`
  - `test_dump_layout_bounded_wrapper_around_lone_right_float` (function, line 3296) `static void test_dump_layout_bounded_wrapper_around_lone_right_float(void **state)`
  - `test_dump_layout_sticky_footer` (function, line 3457) `static void test_dump_layout_sticky_footer(void **state)`
  - `test_dump_layout_root_box_survives_replaced_run` (function, line 3492) `static void test_dump_layout_root_box_survives_replaced_run(void **state)`
  - `test_dump_layout_pulled_rail_single_margin` (function, line 3585) `static void test_dump_layout_pulled_rail_single_margin(void **state)`
  - `test_dump_layout_row_nested_in_column` (function, line 3702) `static void test_dump_layout_row_nested_in_column(void **state)`
  - `test_dump_layout_inline_box_second_run_stays` (function, line 3753) `static void test_dump_layout_inline_box_second_run_stays(void **state)`
  - `band` (function, line 3782) `* band (which already recurses into nested containers) owns it. */
static void test_dump_layout_c...`
  - `test_dump_layout_line_opening_image_is_inline` (function, line 3825) `static void test_dump_layout_line_opening_image_is_inline(void **state)`
  - `test_dump_layout_band_flushes_line_before_clear` (function, line 3851) `static void test_dump_layout_band_flushes_line_before_clear(void **state)`
  - `test_dump_layout_flex_auto_margin_push_right` (function, line 3891) `static void test_dump_layout_flex_auto_margin_push_right(void **state)`
  - `test_dump_layout_flex_item_negative_margin_widens_sibling` (function, line 3931) `static void test_dump_layout_flex_item_negative_margin_widens_sibling(void **state)`
  - `test_dump_layout_flex_item_is_wrapper_around_nested_container` (function, line 3961) `static void test_dump_layout_flex_item_is_wrapper_around_nested_container(void **state)`
  - `test_dump_layout_nested_column_takes_max` (function, line 3994) `static void test_dump_layout_nested_column_takes_max(void **state)`
  - `test_rejects_http_url` (function, line 4044) `static void test_rejects_http_url(void **state)`
  - `white` (function, line 4106) `* and not white (the old behaviour where only text rows got background fills). */
static void tes...`
  - `test_png_leading_inline_block_shares_line` (function, line 4212) `static void test_png_leading_inline_block_shares_line(void **state)`
  - `test_download_png_gradient_box_text_keeps_gradient` (function, line 4232) `static void test_download_png_gradient_box_text_keeps_gradient(void **state)`
  - `test_download_png_flex_container_paints_one_band` (function, line 4257) `static void test_download_png_flex_container_paints_one_band(void **state)`
  - `test_download_png_inline_block_shrinks_and_centers` (function, line 4277) `static void test_download_png_inline_block_shrinks_and_centers(void **state)`
  - `test_download_png_inline_svg_path_and_drops_image` (function, line 4321) `static void test_download_png_inline_svg_path_and_drops_image(void **state)`
  - `test_dump_timings_prints_stages` (function, line 4337) `static void test_dump_timings_prints_stages(void **state)`
  - `test_dump_layout_shrink_pill_nested_container` (function, line 4367) `static void test_dump_layout_shrink_pill_nested_container(void **state)`
  - `test_dump_layout_inline_input_shares_line` (function, line 4404) `static void test_dump_layout_inline_input_shares_line(void **state)`
  - `test_dump_layout_oof_label_does_not_widen_nested_container` (function, line 4450) `static void test_dump_layout_oof_label_does_not_widen_nested_container(void **state)`
  - `test_dump_layout_br_after_block_is_a_line` (function, line 4485) `static void test_dump_layout_br_after_block_is_a_line(void **state)`
  - `test_dump_layout_flex_item_contains_block_margins` (function, line 4505) `static void test_dump_layout_flex_item_contains_block_margins(void **state)`
  - `test_dump_layout_flex_definite_height_centres_item` (function, line 4530) `static void test_dump_layout_flex_definite_height_centres_item(void **state)`
  - `test_download_png_text_color_alpha_blends` (function, line 4554) `static void test_download_png_text_color_alpha_blends(void **state)`
  - `test_dump_layout_ua_margin_scales_with_font_size` (function, line 4591) `static void test_dump_layout_ua_margin_scales_with_font_size(void **state)`
  - `main` (function, line 4637) `int main(void)`
  - `rows` (function, line 1628) `* rows (the bug) made it several times taller. */ assert_true(px.height < 60);`
  - `bottom` (function, line 3565) `* at the page bottom (the grey-stripe bug had npositioned pushing it away). */ /* (Each sized float now has a box of...`
  - `_DEFAULT_SOURCE` (macro, line 1) `#define _DEFAULT_SOURCE`
  - `_POSIX_C_SOURCE` (macro, line 12) `#define _POSIX_C_SOURCE`
  - `FREEDOM_BIN` (macro, line 28) `#define FREEDOM_BIN`
  - `OUT_FILE` (macro, line 29) `#define OUT_FILE`
  - `ERR_FILE` (macro, line 30) `#define ERR_FILE`
  - `PIXEL` (macro, line 535) `#define PIXEL(yy, xx)`
  - `NAV_CSS` (macro, line 2784) `#define NAV_CSS`
- Depends on: `include/image_decode.h`

## tests/test_gl_wire.c
- Doc: test_gl_wire -- CMocka suite for the WebGL command stream codec (spec/webgl.md).
- Layer: testing
- Language: c
- Symbols:
  - `sbuf` (struct, line 13)
  - `put` (function, line 15) `static void put(sbuf *s, uint16_t op, const uint32_t *a, uint16_t na, const void *blob, uint32_t bl)`
  - `hdr` (function, line 19) `static void hdr(sbuf *s, uint32_t ctx, uint32_t w, uint32_t h)`
  - `test_roundtrip_triangle` (function, line 28) `static void test_roundtrip_triangle(void **state)`
  - `test_rejects_hostile_records` (function, line 67) `static void test_rejects_hostile_records(void **state)`
  - `test_image_bytes` (function, line 143) `static void test_image_bytes(void **state)`
  - `test_replies` (function, line 155) `static void test_replies(void **state)`
  - `main` (function, line 175) `int main(void)`
- Depends on: `include/gl_wire.h`

## tests/test_gpu_proc.c
- Doc: test_gpu_proc -- the confined GPU process runs a real WebGL stream (spec/webgl.md).
- Layer: testing
- Language: c
- Symbols:
  - `sbuf` (struct, line 15)
  - `begin` (function, line 17) `static void begin(sbuf *s, uint32_t ctx, uint32_t w, uint32_t h)`
  - `fb` (function, line 28) `static uint32_t fb(float f)`
  - `run` (function, line 30) `static gpu_status run(gpu_client *g, sbuf *s, glw_reply *out, size_t nout)`
  - `test_triangle_pixels` (function, line 44) `static void test_triangle_pixels(void **state)`
  - `test_client_memory_paths_refused` (function, line 98) `static void test_client_memory_paths_refused(void **state)`
  - `test_draw_work_bounded` (function, line 133) `static void test_draw_work_bounded(void **state)`
  - `main` (function, line 152) `int main(void)`
  - `OP` (macro, line 22) `#define OP(s, op, ...)`
  - `OPB` (macro, line 24) `#define OPB(s, op, blob, bl, ...)`
  - `OP0` (macro, line 26) `#define OP0(s, op)`
- Depends on: `include/gl_wire.h`, `include/gpu_proc.h`


Next: [KB_tests_p5.md](KB_tests_p5.md)
