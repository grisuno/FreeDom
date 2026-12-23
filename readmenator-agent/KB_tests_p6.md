# Subsystem: tests (page 6 of 12)
Previous: [KB_tests_p5.md](KB_tests_p5.md)

## tests/test_hostedit.c
- Doc: test_cdn_kind_from_url_path: Which auto-allow switch a subresource falls under, from its URL...
- Layer: testing
- Language: c
- Symbols:
  - `test_make_line_lowercases` (function, line 11) `static void test_make_line_lowercases(void **state)`
  - `test_make_line_plain_host` (function, line 18) `static void test_make_line_plain_host(void **state)`
  - `test_make_line_rejects_path_scheme_garbage` (function, line 25) `static void test_make_line_rejects_path_scheme_garbage(void **state)`
  - `test_make_line_rejects_bad_labels` (function, line 36) `static void test_make_line_rejects_bad_labels(void **state)`
  - `test_make_line_null_and_range` (function, line 47) `static void test_make_line_null_and_range(void **state)`
  - `test_make_line_single_label_ok` (function, line 56) `static void test_make_line_single_label_ok(void **state)`
  - `test_text_has_host` (function, line 63) `static void test_text_has_host(void **state)`
  - `test_suggest_prefix_first` (function, line 76) `static void test_suggest_prefix_first(void **state)`
  - `test_suggest_case_insensitive_and_dedup` (function, line 92) `static void test_suggest_case_insensitive_and_dedup(void **state)`
  - `test_suggest_empty_query_and_cap` (function, line 101) `static void test_suggest_empty_query_and_cap(void **state)`
  - `test_cdn_kind_from_url_path` (function, line 116) `static void test_cdn_kind_from_url_path(void **state)`
  - `rewrites` (function, line 130) `static void rewrites(const char *text, const char *host, he_edit op, const char *want)`
  - `test_rewrite` (function, line 136) `static void test_rewrite(void **state)`
  - `main` (function, line 150) `int main(void)`
- Depends on: `include/hostedit.h`

## tests/test_html_parse.c
- Doc: test_extract_script_list_external_semantics: External-script semantics (Hito 24 EXT): a <script...
- Layer: testing
- Language: c
- Symbols:
  - `test_config_default_is_secure` (function, line 37) `static void test_config_default_is_secure(void **state)`
  - `test_validate_rejects_null` (function, line 45) `static void test_validate_rejects_null(void **state)`
  - `test_validate_rejects_empty` (function, line 51) `static void test_validate_rejects_empty(void **state)`
  - `test_validate_rejects_oversize` (function, line 57) `static void test_validate_rejects_oversize(void **state)`
  - `test_validate_accepts_within_cap` (function, line 64) `static void test_validate_accepts_within_cap(void **state)`
  - `test_parse_rejects_null_args` (function, line 72) `static void test_parse_rejects_null_args(void **state)`
  - `test_parse_rejects_oversize` (function, line 80) `static void test_parse_rejects_oversize(void **state)`
  - `test_parse_simple_document` (function, line 91) `static void test_parse_simple_document(void **state)`
  - `test_scripts_stripped_by_default` (function, line 116) `static void test_scripts_stripped_by_default(void **state)`
  - `test_scripts_kept_when_disabled` (function, line 131) `static void test_scripts_kept_when_disabled(void **state)`
  - `test_event_handlers_stripped_by_default` (function, line 141) `static void test_event_handlers_stripped_by_default(void **state)`
  - `test_event_handlers_kept_when_disabled` (function, line 150) `static void test_event_handlers_kept_when_disabled(void **state)`
  - `test_extract_script_list_external_semantics` (function, line 200) `static void test_extract_script_list_external_semantics(void **state)`
  - `test_extract_script_list_skips_non_js_type` (function, line 234) `static void test_extract_script_list_skips_non_js_type(void **state)`
  - `test_extract_script_list_empty` (function, line 276) `static void test_extract_script_list_empty(void **state)`
  - `test_extract_stylesheets_basic` (function, line 323) `static void test_extract_stylesheets_basic(void **state)`
  - `test_extract_stylesheets_rel_tokens` (function, line 350) `static void test_extract_stylesheets_rel_tokens(void **state)`
  - `test_extract_stylesheets_media_kept` (function, line 377) `static void test_extract_stylesheets_media_kept(void **state)`
  - `test_extract_stylesheets_none_and_null` (function, line 407) `static void test_extract_stylesheets_none_and_null(void **state)`
  - `test_extract_stylesheets_caps` (function, line 424) `static void test_extract_stylesheets_caps(void **state)`
  - `test_parse_malformed_does_not_crash` (function, line 451) `static void test_parse_malformed_does_not_crash(void **state)`
  - `test_free_null_and_double` (function, line 463) `static void test_free_null_and_double(void **state)`
  - `test_extract_script_list_module_flags` (function, line 474) `static void test_extract_script_list_module_flags(void **state)`
  - `test_script_line_of` (function, line 529) `static void test_script_line_of(void **state)`
  - `main` (function, line 543) `int main(void)`
  - `LIT` (macro, line 21) `#define LIT(s)`
- Depends on: `include/html_parse.h`

## tests/test_http_cache.c
- Layer: testing
- Language: c
- Symbols:
  - `meta_of` (function, line 18) `static hc_meta meta_of(const char *cc, const char *etag, const char *lm, const char *date,
      ...`
  - `test_http_date_parses_imf_fixdate` (function, line 35) `static void test_http_date_parses_imf_fixdate(void **state)`
  - `test_lifetime_rules_in_order` (function, line 44) `static void test_lifetime_rules_in_order(void **state)`
  - `test_classify_fresh_revalidate_unusable` (function, line 63) `static void test_classify_fresh_revalidate_unusable(void **state)`
  - `test_storable_rules` (function, line 76) `static void test_storable_rules(void **state)`
  - `setup` (function, line 93) `static int setup(void **state)`
  - `teardown` (function, line 98) `static int teardown(void **state)`
  - `count_files` (function, line 105) `static size_t count_files(const char *skip)`
  - `test_put_get_roundtrip_and_no_plaintext_on_disk` (function, line 115) `static void test_put_get_roundtrip_and_no_plaintext_on_disk(void **state)`
  - `test_partitions_do_not_share_entries` (function, line 138) `static void test_partitions_do_not_share_entries(void **state)`
  - `test_tampered_entry_is_removed_and_misses` (function, line 151) `static void test_tampered_entry_is_removed_and_misses(void **state)`
  - `test_foreign_profile_key_empties_the_cache` (function, line 175) `static void test_foreign_profile_key_empties_the_cache(void **state)`
  - `test_redirect_memory_persists_and_expires` (function, line 189) `static void test_redirect_memory_persists_and_expires(void **state)`
  - `test_clear_removes_every_entry` (function, line 207) `static void test_clear_removes_every_entry(void **state)`
  - `main` (function, line 220) `int main(void)`
  - `_GNU_SOURCE` (macro, line 1) `#define _GNU_SOURCE`
  - `NOW` (macro, line 16) `#define NOW`
- Depends on: `include/http_cache.h`

## tests/test_identity.c
- Doc: test_auto_allow_defaults_off_and_counts_as_a_change: assert_int_equal(idn_apply_query(&c...
- Layer: testing
- Language: c
- Symbols:
  - `test_defaults_are_the_anti_fp_identity` (function, line 16) `static void test_defaults_are_the_anti_fp_identity(void **state)`
  - `test_user_agent_validation_is_fail_closed` (function, line 31) `static void test_user_agent_validation_is_fail_closed(void **state)`
  - `test_languages_build_header_and_primary` (function, line 52) `static void test_languages_build_header_and_primary(void **state)`
  - `test_geo_validation` (function, line 74) `static void test_geo_validation(void **state)`
  - `test_serialize_roundtrip_and_escaping` (function, line 92) `static void test_serialize_roundtrip_and_escaping(void **state)`
  - `test_parse_keeps_valid_fields_and_defaults_the_bad` (function, line 113) `static void test_parse_keeps_valid_fields_and_defaults_the_bad(void **state)`
  - `test_apply_query` (function, line 127) `static void test_apply_query(void **state)`
  - `test_auto_allow_defaults_off_and_counts_as_a_change` (function, line 161) `static void test_auto_allow_defaults_off_and_counts_as_a_change(void **state)`
  - `test_auto_allow_query_needs_the_marker` (function, line 172) `static void test_auto_allow_query_needs_the_marker(void **state)`
  - `test_auto_allow_roundtrips` (function, line 189) `static void test_auto_allow_roundtrips(void **state)`
  - `main` (function, line 202) `int main(void)`
- Depends on: `include/anti_fp.h`, `include/identity.h`

## tests/test_image_decode.c
- Doc: test_png_16bit_is_srgb: A 16-bit PNG with no gamma chunk is sRGB like any other (PNG 13.13)...
- Layer: testing
- Language: c
- Symbols:
  - `px` (function, line 65) `static uint32_t px(const img_pixels *p, uint32_t x, uint32_t y)`
  - `test_sniff_png` (function, line 75) `static void test_sniff_png(void **state)`
  - `test_sniff_unsupported` (function, line 80) `static void test_sniff_unsupported(void **state)`
  - `test_dimensions_from_ihdr` (function, line 89) `static void test_dimensions_from_ihdr(void **state)`
  - `test_dimensions_truncated` (function, line 97) `static void test_dimensions_truncated(void **state)`
  - `test_dimensions_non_png` (function, line 104) `static void test_dimensions_non_png(void **state)`
  - `test_dimensions_null` (function, line 111) `static void test_dimensions_null(void **state)`
  - `test_dimensions_ok_bounds` (function, line 120) `static void test_dimensions_ok_bounds(void **state)`
  - `test_fit_landscape_into_square` (function, line 136) `static void test_fit_landscape_into_square(void **state)`
  - `test_fit_portrait_into_box` (function, line 145) `static void test_fit_portrait_into_box(void **state)`
  - `test_fit_degenerate` (function, line 154) `static void test_fit_degenerate(void **state)`
  - `test_decode_dimensions_and_stride` (function, line 166) `static void test_decode_dimensions_and_stride(void **state)`
  - `test_decode_pixels_premultiplied` (function, line 178) `static void test_decode_pixels_premultiplied(void **state)`
  - `test_decode_rejects_non_png` (function, line 190) `static void test_decode_rejects_non_png(void **state)`
  - `test_decode_rejects_truncated` (function, line 200) `static void test_decode_rejects_truncated(void **state)`
  - `test_decode_null_args` (function, line 210) `static void test_decode_null_args(void **state)`
  - `test_pixels_free_idempotent` (function, line 218) `static void test_pixels_free_idempotent(void **state)`
  - `test_format_name` (function, line 227) `static void test_format_name(void **state)`
  - `test_sniff_jpeg` (function, line 236) `static void test_sniff_jpeg(void **state)`
  - `test_decode_jpeg_dimensions_and_alpha` (function, line 244) `static void test_decode_jpeg_dimensions_and_alpha(void **state)`
  - `test_decode_dispatch_routes_jpeg_and_png` (function, line 267) `static void test_decode_dispatch_routes_jpeg_and_png(void **state)`
  - `test_decode_dispatch_rejects_unknown` (function, line 279) `static void test_decode_dispatch_rejects_unknown(void **state)`
  - `test_decode_jpeg_rejects_truncated` (function, line 287) `static void test_decode_jpeg_rejects_truncated(void **state)`
  - `test_decode_jpeg_rejects_non_jpeg` (function, line 295) `static void test_decode_jpeg_rejects_non_jpeg(void **state)`
  - `test_decode_jpeg_null_args` (function, line 302) `static void test_decode_jpeg_null_args(void **state)`
  - `test_sniff_gif` (function, line 356) `static void test_sniff_gif(void **state)`
  - `test_decode_gif_pixels` (function, line 363) `static void test_decode_gif_pixels(void **state)`
  - `test_decode_gif_transparency` (function, line 378) `static void test_decode_gif_transparency(void **state)`
  - `test_decode_gif_interlaced` (function, line 390) `static void test_decode_gif_interlaced(void **state)`
  - `test_decode_gif_animated_first_frame` (function, line 405) `static void test_decode_gif_animated_first_frame(void **state)`
  - `test_decode_gif_fail_closed` (function, line 414) `static void test_decode_gif_fail_closed(void **state)`
  - `test_decode_dispatch_routes_gif` (function, line 430) `static void test_decode_dispatch_routes_gif(void **state)`
  - `test_sniff_webp` (function, line 448) `static void test_sniff_webp(void **state)`
  - `test_decode_webp_dimensions_and_pixels` (function, line 454) `static void test_decode_webp_dimensions_and_pixels(void **state)`
  - `test_decode_webp_fail_closed` (function, line 471) `static void test_decode_webp_fail_closed(void **state)`
  - `test_decode_dispatch_routes_webp` (function, line 483) `static void test_decode_dispatch_routes_webp(void **state)`
  - `test_png_16bit_is_srgb` (function, line 494) `static void test_png_16bit_is_srgb(void **state)`
  - `main` (function, line 510) `int main(void)`
- Depends on: `include/image_decode.h`

## tests/test_img_memo.c
- Layer: testing
- Language: c
- Symbols:
  - `count_free` (function, line 16) `static void count_free(void *v)`
  - `val` (function, line 17) `static void *val(void)`
  - `test_put_get` (function, line 19) `static void test_put_get(void **state)`
  - `test_lru_entries` (function, line 42) `static void test_lru_entries(void **state)`
  - `test_byte_bound` (function, line 58) `static void test_byte_bound(void **state)`
  - `main` (function, line 84) `int main(void)`
- Depends on: `include/img_memo.h`

## tests/test_import_map.c
- Doc: tres: Test URL resolver: absolute https passes, "/x" is origin-relative, "./x" and "../x" * are...
- Layer: testing
- Language: c
- Symbols:
  - `tres` (function, line 17) `static int tres(void *ctx, const char *base, const char *ref, char *out, size_t outsz)`
  - `expect_res` (function, line 38) `static void expect_res(const im_map *m, const char *base, const char *spec, const char *want)`
  - `test_exact_and_prefix_imports` (function, line 48) `static void test_exact_and_prefix_imports(void **state)`
  - `test_scopes_win_by_longest_prefix` (function, line 74) `static void test_scopes_win_by_longest_prefix(void **state)`
  - `test_json_escapes_and_ignored_members` (function, line 90) `static void test_json_escapes_and_ignored_members(void **state)`
  - `test_invalid_input_yields_empty_map` (function, line 102) `static void test_invalid_input_yields_empty_map(void **state)`
  - `main` (function, line 123) `int main(void)`
  - `DOC` (macro, line 36) `#define DOC`
- Depends on: `include/import_map.h`

## tests/test_inner_scroll.c
- Doc: inner_scroll (spec/inner_scroll.md).
- Layer: testing
- Language: c
- Symbols:
  - `test_offsets_by_node` (function, line 10) `static void test_offsets_by_node(void **state)`
  - `test_the_oldest_is_forgotten` (function, line 26) `static void test_the_oldest_is_forgotten(void **state)`
  - `test_moves_until_the_edge` (function, line 37) `static void test_moves_until_the_edge(void **state)`
  - `test_thumb` (function, line 48) `static void test_thumb(void **state)`
  - `test_sticky` (function, line 60) `static void test_sticky(void **state)`
  - `main` (function, line 74) `int main(void)`
- Depends on: `include/inner_scroll.h`

## tests/test_input_queue.c
- Doc: test_input_queue -- spec/input_queue.md
- Layer: testing
- Language: c
- Symbols:
  - `push` (function, line 13) `static int push(iq_queue *q, iq_kind k, int node, const char *type, int x, const char *value)`
  - `expect` (function, line 22) `static void expect(iq_queue *q, int node, const char *type, int x)`
  - `test_order_is_kept` (function, line 31) `static void test_order_is_kept(void **state)`
  - `test_motion_is_merged_and_the_last_wins` (function, line 44) `static void test_motion_is_merged_and_the_last_wins(void **state)`
  - `test_motion_is_not_merged_across_a_press` (function, line 58) `static void test_motion_is_not_merged_across_a_press(void **state)`
  - `test_a_pass_over_a_node_cancels_out` (function, line 70) `static void test_a_pass_over_a_node_cancels_out(void **state)`
  - `test_keys_and_text_are_never_merged` (function, line 83) `static void test_keys_and_text_are_never_merged(void **state)`
  - `test_full_refuses` (function, line 98) `static void test_full_refuses(void **state)`
  - `test_key_action_is_taken_once` (function, line 115) `static void test_key_action_is_taken_once(void **state)`
  - `test_press_holds_the_click_until_release` (function, line 133) `static void test_press_holds_the_click_until_release(void **state)`
  - `test_pointer_pairs_merge` (function, line 168) `static void test_pointer_pairs_merge(void **state)`
  - `main` (function, line 180) `int main(void)`
  - `_GNU_SOURCE` (macro, line 2) `#define _GNU_SOURCE`
- Depends on: `include/input_queue.h`

## tests/test_interp.c
- Doc: assert_float_equal: ip_ease_fn fns_0to0[] = { { .kind = IP_EASE_LINEAR }, { .kind = IP_EASE_EASE...
- Layer: testing
- Language: c
- Symbols:
  - `test_ease_endpoints` (function, line 31) `static void test_ease_endpoints(void **state)`
  - `assert_float_equal` (function, line 64) `assert_float_equal(ip_ease(0.0, &(ip_ease_fn)`
  - `assert_float_equal` (function, line 66) `assert_float_equal(ip_ease(0.0, &(ip_ease_fn)`
  - `test_ease_clamp` (function, line 78) `static void test_ease_clamp(void **state)`
  - `test_ease_null_fn` (function, line 85) `static void test_ease_null_fn(void **state)`
  - `test_ease_ease_in_concave` (function, line 92) `static void test_ease_ease_in_concave(void **state)`
  - `test_ease_ease_out_convex` (function, line 99) `static void test_ease_ease_out_convex(void **state)`
  - `test_ease_monotonic` (function, line 106) `static void test_ease_monotonic(void **state)`
  - `test_ease_steps_end` (function, line 127) `static void test_ease_steps_end(void **state)`
  - `test_ease_steps_start` (function, line 138) `static void test_ease_steps_start(void **state)`
  - `test_ease_step_start_end_aliases` (function, line 147) `static void test_ease_step_start_end_aliases(void **state)`
  - `test_lerp_scalar` (function, line 163) `static void test_lerp_scalar(void **state)`
  - `test_lerp_color_rgb` (function, line 171) `static void test_lerp_color_rgb(void **state)`
  - `test_interp_dispatches` (function, line 192) `static void test_interp_dispatches(void **state)`
  - `test_kf_two_keyframes` (function, line 205) `static void test_kf_two_keyframes(void **state)`
  - `test_kf_three_keyframes` (function, line 212) `static void test_kf_three_keyframes(void **state)`
  - `test_kf_exact_match` (function, line 219) `static void test_kf_exact_match(void **state)`
  - `test_kf_before_first` (function, line 225) `static void test_kf_before_first(void **state)`
  - `test_kf_after_last` (function, line 231) `static void test_kf_after_last(void **state)`
  - `test_kf_null_or_empty` (function, line 237) `static void test_kf_null_or_empty(void **state)`
  - `test_kf_color_interp` (function, line 247) `static void test_kf_color_interp(void **state)`
  - `linear_ease` (function, line 258) `static ip_ease_fn linear_ease(void)`
  - `test_anim_delay_no_fill` (function, line 263) `static void test_anim_delay_no_fill(void **state)`
  - `test_anim_delay_backwards_fill` (function, line 278) `static void test_anim_delay_backwards_fill(void **state)`
  - `test_anim_active_linear` (function, line 292) `static void test_anim_active_linear(void **state)`
  - `test_anim_single_iteration_done` (function, line 310) `static void test_anim_single_iteration_done(void **state)`
  - `test_anim_forwards_fill` (function, line 325) `static void test_anim_forwards_fill(void **state)`
  - `test_anim_two_iterations` (function, line 338) `static void test_anim_two_iterations(void **state)`
  - `test_anim_infinite` (function, line 367) `static void test_anim_infinite(void **state)`
  - `test_anim_reverse_direction` (function, line 380) `static void test_anim_reverse_direction(void **state)`
  - `test_anim_alternate` (function, line 393) `static void test_anim_alternate(void **state)`
  - `test_anim_alternate_reverse` (function, line 410) `static void test_anim_alternate_reverse(void **state)`
  - `test_anim_zero_duration` (function, line 423) `static void test_anim_zero_duration(void **state)`
  - `test_anim_no_keyframes` (function, line 436) `static void test_anim_no_keyframes(void **state)`
  - `test_anim_negative_dt` (function, line 448) `static void test_anim_negative_dt(void **state)`
  - `test_anim_null_init` (function, line 463) `static void test_anim_null_init(void **state)`
  - `main` (function, line 474) `int main(void)`
- Depends on: `include/interp.h`

## tests/test_js_adopt.c
- Doc: test_shared_sheet_is_composed_once: Components that share one large sheet (every Lit + Tailwind...
- Layer: testing
- Language: c
- Symbols:
  - `view_has_text` (function, line 16) `static int view_has_text(const pv_view *v, const char *want)`
  - `run` (function, line 24) `static void run(tab *t, const char *js)`
  - `load` (function, line 31) `static void load(tab *t, const char *html, tab_page *p)`
  - `test_document_adopts_and_reacts` (function, line 35) `static void test_document_adopts_and_reacts(void **state)`
  - `test_adopted_sheets_come_after_document_sheets` (function, line 71) `static void test_adopted_sheets_come_after_document_sheets(void **state)`
  - `test_shadow_root_adopts_scoped` (function, line 84) `static void test_shadow_root_adopts_scoped(void **state)`
  - `test_shared_sheet_is_composed_once` (function, line 102) `static void test_shared_sheet_is_composed_once(void **state)`
  - `test_contract_errors` (function, line 130) `static void test_contract_errors(void **state)`
  - `check_title` (function, line 149) `static void check_title(const char *html, const char *want)`
  - `test_rules_are_objects` (function, line 160) `static void test_rules_are_objects(void **state)`
  - `check_title` (function, line 170) `check_title("<title>T</title><style>@media screen, (min-width:1px)`
  - `test_sheet_disabled` (function, line 176) `static void test_sheet_disabled(void **state)`
  - `test_rule_edits_reach_the_render` (function, line 201) `static void test_rule_edits_reach_the_render(void **state)`
  - `test_sheet_errors_and_owner` (function, line 230) `static void test_sheet_errors_and_owner(void **state)`
  - `check_title` (function, line 232) `check_title("<title>T</title><style id=x></style><script>function e(f)`
  - `test_group_and_keyframes` (function, line 244) `static void test_group_and_keyframes(void **state)`
  - `main` (function, line 256) `int main(int argc, char **argv)`
- Depends on: `include/page_view.h`, `include/tab.h`


Next: [KB_tests_p7.md](KB_tests_p7.md)
