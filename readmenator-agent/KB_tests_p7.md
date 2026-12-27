# Subsystem: tests (page 7 of 15)
Previous: [KB_tests_p6.md](KB_tests_p6.md)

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
  - `one` (function, line 175) `static glw_status one(uint16_t op, const uint32_t *a, uint16_t na, const void *blob, uint32_t bl)`
  - `test_webgl2_records` (function, line 186) `static void test_webgl2_records(void **state)`
  - `test_feedback_and_query_records` (function, line 224) `static void test_feedback_and_query_records(void **state)`
  - `main` (function, line 256) `int main(void)`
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
  - `test_storage_starts_empty` (function, line 154) `static void test_storage_starts_empty(void **state)`
  - `test_transform_feedback` (function, line 196) `static void test_transform_feedback(void **state)`
  - `main` (function, line 261) `int main(void)`
  - `OP` (macro, line 22) `#define OP(s, op, ...)`
  - `OPB` (macro, line 24) `#define OPB(s, op, blob, bl, ...)`
  - `OP0` (macro, line 26) `#define OP0(s, op)`
- Depends on: `include/gl_wire.h`, `include/gpu_proc.h`

## tests/test_grid_tracks.c
- Doc: grid_tracks: columns sized by what they hold (spec/grid_tracks.md).
- Layer: testing
- Language: c
- Symbols:
  - `test_min_content_max_beside_fr` (function, line 14) `static void test_min_content_max_beside_fr(void **state)`
  - `test_auto_tracks_share_what_is_left` (function, line 25) `static void test_auto_tracks_share_what_is_left(void **state)`
  - `test_calc_track` (function, line 38) `static void test_calc_track(void **state)`
  - `test_fr_never_below_its_content` (function, line 48) `static void test_fr_never_below_its_content(void **state)`
  - `test_spanning_a_fr_asks_nothing` (function, line 61) `static void test_spanning_a_fr_asks_nothing(void **state)`
  - `test_bad_arguments` (function, line 75) `static void test_bad_arguments(void **state)`
  - `main` (function, line 82) `int main(void)`
  - `NEAR` (macro, line 10) `#define NEAR(a, b)`
- Depends on: `include/css.h`, `include/grid_tracks.h`

## tests/test_group_index.c
- Doc: Tests for group_index (spec/group_index.md).
- Layer: testing
- Language: c
- Symbols:
  - `test_groups_stable_and_excludes_out_of_range` (function, line 10) `static void test_groups_stable_and_excludes_out_of_range(void **state)`
  - `test_empty_input` (function, line 24) `static void test_empty_input(void **state)`
  - `test_no_keys` (function, line 31) `static void test_no_keys(void **state)`
  - `test_invalid_arguments` (function, line 40) `static void test_invalid_arguments(void **state)`
  - `main` (function, line 50) `int main(void)`
- Depends on: `include/group_index.h`

## tests/test_hit_stack.c
- Doc: test_hit_stack -- spec/hit_stack.md.
- Layer: testing
- Language: c
- Symbols:
  - `pick` (function, line 15) `static size_t pick(const hs_elem *e, size_t n, double x, double y, dom_node_id *o, size_t cap)`
  - `top` (function, line 23) `static dom_node_id top(const hs_elem *e, size_t n, double x, double y)`
  - `test_flow_order` (function, line 28) `static void test_flow_order(void **state)`
  - `test_stacking` (function, line 43) `static void test_stacking(void **state)`
  - `test_contexts` (function, line 58) `static void test_contexts(void **state)`
  - `test_pointer_visibility_clip` (function, line 69) `static void test_pointer_visibility_clip(void **state)`
  - `test_bad_input` (function, line 86) `static void test_bad_input(void **state)`
  - `test_rounded_corners` (function, line 98) `static void test_rounded_corners(void **state)`
  - `main` (function, line 116) `int main(void)`
  - `BOX` (macro, line 11) `#define BOX(N, P, X, Y, W, H)`
  - `COUNT` (macro, line 12) `#define COUNT(A)`
- Depends on: `include/hit_stack.h`

## tests/test_hls.c
- Doc: test_unterminated_tag_stays_in_bounds: static void test_segment_single_packet_and_bmff(void...
- Layer: testing
- Language: c
- Symbols:
  - `test_not_m3u8_returns_parse_error` (function, line 15) `static void test_not_m3u8_returns_parse_error(void **state)`
  - `test_empty_m3u8_is_ok` (function, line 22) `static void test_empty_m3u8_is_ok(void **state)`
  - `test_single_segment` (function, line 31) `static void test_single_segment(void **state)`
  - `test_multiple_segments` (function, line 46) `static void test_multiple_segments(void **state)`
  - `test_target_duration_is_parsed` (function, line 68) `static void test_target_duration_is_parsed(void **state)`
  - `test_variant_playlist_detected` (function, line 83) `static void test_variant_playlist_detected(void **state)`
  - `test_variant_playlist_collects_variants` (function, line 97) `static void test_variant_playlist_collects_variants(void **state)`
  - `test_multi_variant_collects_all` (function, line 114) `static void test_multi_variant_collects_all(void **state)`
  - `test_select_variant_highest_bandwidth_no_limit` (function, line 135) `static void test_select_variant_highest_bandwidth_no_limit(void **state)`
  - `test_select_variant_respects_max_dimensions` (function, line 152) `static void test_select_variant_respects_max_dimensions(void **state)`
  - `test_select_variant_empty_returns_error` (function, line 170) `static void test_select_variant_empty_returns_error(void **state)`
  - `test_resolve_url_absolute_passthrough` (function, line 180) `static void test_resolve_url_absolute_passthrough(void **state)`
  - `test_resolve_url_relative` (function, line 190) `static void test_resolve_url_relative(void **state)`
  - `test_resolve_url_deep_relative` (function, line 200) `static void test_resolve_url_deep_relative(void **state)`
  - `test_handles_windows_line_endings` (function, line 209) `static void test_handles_windows_line_endings(void **state)`
  - `fill_ts` (function, line 219) `static void fill_ts(unsigned char *b, size_t off, size_t packets)`
  - `test_segment_error_status_rejected` (function, line 226) `static void test_segment_error_status_rejected(void **state)`
  - `test_segment_text_body_rejected` (function, line 237) `static void test_segment_text_body_rejected(void **state)`
  - `test_segment_ts_behind_fake_png` (function, line 249) `static void test_segment_ts_behind_fake_png(void **state)`
  - `test_segment_single_packet_and_bmff` (function, line 259) `static void test_segment_single_packet_and_bmff(void **state)`
  - `test_unterminated_tag_stays_in_bounds` (function, line 273) `static void test_unterminated_tag_stays_in_bounds(void **state)`
  - `mirror_pl` (function, line 293) `static hls_playlist *mirror_pl(void)`
  - `test_mirror_uses_declared_sibling_hosts` (function, line 307) `static void test_mirror_uses_declared_sibling_hosts(void **state)`
  - `test_mirror_rejects_bad_inputs` (function, line 321) `static void test_mirror_rejects_bad_inputs(void **state)`
  - `main` (function, line 337) `int main(void)`
- Depends on: `include/hls.h`

## tests/test_host_conf.c
- Doc: test_working_directory_is_never_searched: assert_int_equal(hcf_shipped_dir("//freedom", out...
- Layer: testing
- Language: c
- Symbols:
  - `write_file` (function, line 21) `static void write_file(const char *dir, const char *name, const char *text)`
  - `make_dir` (function, line 30) `static void make_dir(char *buf, size_t cap)`
  - `test_search_order_and_dedup` (function, line 35) `static void test_search_order_and_dedup(void **state)`
  - `test_shipped_dir` (function, line 51) `static void test_shipped_dir(void **state)`
  - `test_working_directory_is_never_searched` (function, line 72) `static void test_working_directory_is_never_searched(void **state)`
  - `test_filter_is_cumulative_and_allow_wins` (function, line 90) `static void test_filter_is_cumulative_and_allow_wins(void **state)`
  - `test_allowlist_reads_named_file` (function, line 110) `static void test_allowlist_reads_named_file(void **state)`
  - `test_missing_files_fail_open` (function, line 128) `static void test_missing_files_fail_open(void **state)`
  - `main` (function, line 141) `int main(void)`
  - `_DEFAULT_SOURCE` (macro, line 6) `#define _DEFAULT_SOURCE`
- Depends on: `include/host_conf.h`

## tests/test_hostblock.c
- Doc: test_tld_entry_blocks_every_host_under_it: A bare top-level label blocks the whole TLD (.cyou is...
- Layer: testing
- Language: c
- Symbols:
  - `test_new_free` (function, line 38) `static void test_new_free(void **state)`
  - `test_free_null_idempotent` (function, line 47) `static void test_free_null_idempotent(void **state)`
  - `test_count_null_set` (function, line 52) `static void test_count_null_set(void **state)`
  - `test_load_null_args` (function, line 60) `static void test_load_null_args(void **state)`
  - `test_hosts_line_drops_ip` (function, line 70) `static void test_hosts_line_drops_ip(void **state)`
  - `test_various_ip_tokens_ignored` (function, line 79) `static void test_various_ip_tokens_ignored(void **state)`
  - `test_bare_domain_per_line` (function, line 88) `static void test_bare_domain_per_line(void **state)`
  - `test_comments_and_blanks` (function, line 98) `static void test_comments_and_blanks(void **state)`
  - `test_multiple_tokens_per_line` (function, line 114) `static void test_multiple_tokens_per_line(void **state)`
  - `test_no_trailing_newline` (function, line 122) `static void test_no_trailing_newline(void **state)`
  - `test_lowercased` (function, line 133) `static void test_lowercased(void **state)`
  - `test_trailing_dot_trimmed` (function, line 143) `static void test_trailing_dot_trimmed(void **state)`
  - `test_invalid_tokens_skipped` (function, line 154) `static void test_invalid_tokens_skipped(void **state)`
  - `test_oversize_token_skipped` (function, line 170) `static void test_oversize_token_skipped(void **state)`
  - `test_underscore_and_hyphen_valid` (function, line 181) `static void test_underscore_and_hyphen_valid(void **state)`
  - `test_dedup_and_accumulate` (function, line 189) `static void test_dedup_and_accumulate(void **state)`
  - `test_lists_independent` (function, line 200) `static void test_lists_independent(void **state)`
  - `test_block_covers_subdomains` (function, line 212) `static void test_block_covers_subdomains(void **state)`
  - `test_allow_wins_and_covers_subdomains` (function, line 225) `static void test_allow_wins_and_covers_subdomains(void **state)`
  - `test_no_lists_allows` (function, line 239) `static void test_no_lists_allows(void **state)`
  - `test_is_allowlisted` (function, line 246) `static void test_is_allowlisted(void **state)`
  - `test_check_fail_open_edges` (function, line 267) `static void test_check_fail_open_edges(void **state)`
  - `test_tld_entry_blocks_every_host_under_it` (function, line 283) `static void test_tld_entry_blocks_every_host_under_it(void **state)`
  - `test_negated_entry_takes_out` (function, line 298) `static void test_negated_entry_takes_out(void **state)`
  - `test_google_veto` (function, line 318) `static void test_google_veto(void **state)`
  - `main` (function, line 343) `int main(void)`
- Depends on: `include/hostblock.h`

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
- Doc: test_suspend_and_resume: static void test_clear_removes_every_entry(void **state) { (void)state...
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
  - `test_suspend_and_resume` (function, line 221) `static void test_suspend_and_resume(void **state)`
  - `main` (function, line 252) `int main(void)`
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

## tests/test_idle_lock.c
- Doc: idle_lock: when an unused window locks itself (spec/profile.md 7).
- Layer: testing
- Language: c
- Symbols:
  - `test_minutes` (function, line 9) `static void test_minutes(void **st)`
  - `test_wait` (function, line 17) `static void test_wait(void **st)`
  - `main` (function, line 28) `int main(void)`
- Depends on: `include/idle_lock.h`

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

## tests/test_js_blob.c
- Layer: testing
- Language: c
- Symbols:
  - `fake_fetch` (function, line 23) `static int fake_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl...`
  - `expect` (function, line 36) `static void expect(tab *t, const char *js, const char *want)`
  - `page` (function, line 46) `static tab *page(const char *html, tab_page *p)`
  - `ticks` (function, line 56) `static void ticks(tab *t)`
  - `test_blob` (function, line 65) `static void test_blob(void **state)`
  - `test_reader` (function, line 83) `static void test_reader(void **state)`
  - `test_picked_file` (function, line 100) `static void test_picked_file(void **state)`
  - `test_pick_request` (function, line 176) `static void test_pick_request(void **state)`
  - `_GNU_SOURCE` (macro, line 5) `#define _GNU_SOURCE`
- Depends on: `include/tab.h`

## tests/test_js_debug.c
- Doc: A user who types the given commands and remembers what was on screen at each stop.
- Layer: testing
- Language: c
- Symbols:
  - `user` (struct, line 17)
  - `on_pause` (function, line 23) `static char *on_pause(void *vu, const char *state, size_t n)`
  - `page` (function, line 37) `static js_context *page(user *u, js_debug **d, const char *breaks)`
  - `run` (function, line 46) `static void run(js_context *js, const char *src, const char *name, const char *want)`
  - `test_breakpoint_shows_where_and_what` (function, line 68) `static void test_breakpoint_shows_where_and_what(void **state)`
  - `test_steps` (function, line 93) `static void test_steps(void **state)`
  - `test_debugger_statement_closures_and_arrow` (function, line 112) `static void test_debugger_statement_closures_and_arrow(void **state)`
  - `run` (function, line 117) `run(js, "(function()`
  - `test_a_getter_does_not_run_and_a_proxy_is_not_asked` (function, line 135) `static void test_a_getter_does_not_run_and_a_proxy_is_not_asked(void **state)`
  - `test_the_wait_is_not_the_pages` (function, line 148) `static void test_the_wait_is_not_the_pages(void **state)`
  - `test_breaks_change_while_stopped_and_host_code_never_stops` (function, line 166) `static void test_breaks_change_while_stopped_and_host_code_never_stops(void **state)`
  - `test_module_and_generator` (function, line 188) `static void test_module_and_generator(void **state)`
  - `run` (function, line 194) `run(js, "function* g(n)`
  - `main` (function, line 207) `int main(void)`
  - `_GNU_SOURCE` (macro, line 1) `#define _GNU_SOURCE`
  - `HAS` (macro, line 65) `#define HAS(i, s)`
- Depends on: `include/dbg_core.h`, `include/js_debug.h`, `include/js_native.h`, `include/js_sandbox.h`


Next: [KB_tests_p8.md](KB_tests_p8.md)
