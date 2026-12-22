# Symbols (page 28 of 33)
Previous: [SYMBOLS_p27.md](SYMBOLS_p27.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `main` | function | `tests/test_host_conf.c:141` | `int main(void)` |
| `make_dir` | function | `tests/test_host_conf.c:30` | `static void make_dir(char *buf, size_t cap)` |
| `test_allowlist_reads_named_file` | function | `tests/test_host_conf.c:110` | `static void test_allowlist_reads_named_file(void **state)` |
| `test_filter_is_cumulative_and_allow_wins` | function | `tests/test_host_conf.c:90` | `static void test_filter_is_cumulative_and_allow_wins(void **state)` |
| `test_missing_files_fail_open` | function | `tests/test_host_conf.c:128` | `static void test_missing_files_fail_open(void **state)` |
| `test_search_order_and_dedup` | function | `tests/test_host_conf.c:35` | `static void test_search_order_and_dedup(void **state)` |
| `test_shipped_dir` | function | `tests/test_host_conf.c:51` | `static void test_shipped_dir(void **state)` |
| `test_working_directory_is_never_searched` | function | `tests/test_host_conf.c:72` | `static void test_working_directory_is_never_searched(void **state)` |
| `write_file` | function | `tests/test_host_conf.c:21` | `static void write_file(const char *dir, const char *name, const char *text)` |
| `main` | function | `tests/test_hostblock.c:317` | `int main(void)` |
| `test_allow_wins_and_covers_subdomains` | function | `tests/test_hostblock.c:225` | `static void test_allow_wins_and_covers_subdomains(void **state)` |
| `test_bare_domain_per_line` | function | `tests/test_hostblock.c:88` | `static void test_bare_domain_per_line(void **state)` |
| `test_block_covers_subdomains` | function | `tests/test_hostblock.c:212` | `static void test_block_covers_subdomains(void **state)` |
| `test_check_fail_open_edges` | function | `tests/test_hostblock.c:267` | `static void test_check_fail_open_edges(void **state)` |
| `test_comments_and_blanks` | function | `tests/test_hostblock.c:98` | `static void test_comments_and_blanks(void **state)` |
| `test_count_null_set` | function | `tests/test_hostblock.c:52` | `static void test_count_null_set(void **state)` |
| `test_dedup_and_accumulate` | function | `tests/test_hostblock.c:189` | `static void test_dedup_and_accumulate(void **state)` |
| `test_free_null_idempotent` | function | `tests/test_hostblock.c:47` | `static void test_free_null_idempotent(void **state)` |
| `test_hosts_line_drops_ip` | function | `tests/test_hostblock.c:70` | `static void test_hosts_line_drops_ip(void **state)` |
| `test_invalid_tokens_skipped` | function | `tests/test_hostblock.c:154` | `static void test_invalid_tokens_skipped(void **state)` |
| `test_is_allowlisted` | function | `tests/test_hostblock.c:246` | `static void test_is_allowlisted(void **state)` |
| `test_lists_independent` | function | `tests/test_hostblock.c:200` | `static void test_lists_independent(void **state)` |
| `test_load_null_args` | function | `tests/test_hostblock.c:60` | `static void test_load_null_args(void **state)` |
| `test_lowercased` | function | `tests/test_hostblock.c:133` | `static void test_lowercased(void **state)` |
| `test_multiple_tokens_per_line` | function | `tests/test_hostblock.c:114` | `static void test_multiple_tokens_per_line(void **state)` |
| `test_negated_entry_takes_out` | function | `tests/test_hostblock.c:298` | `static void test_negated_entry_takes_out(void **state)` |
| `test_new_free` | function | `tests/test_hostblock.c:38` | `static void test_new_free(void **state)` |
| `test_no_lists_allows` | function | `tests/test_hostblock.c:239` | `static void test_no_lists_allows(void **state)` |
| `test_no_trailing_newline` | function | `tests/test_hostblock.c:122` | `static void test_no_trailing_newline(void **state)` |
| `test_oversize_token_skipped` | function | `tests/test_hostblock.c:170` | `static void test_oversize_token_skipped(void **state)` |
| `test_tld_entry_blocks_every_host_under_it` | function | `tests/test_hostblock.c:283` | `static void test_tld_entry_blocks_every_host_under_it(void **state)` |
| `test_trailing_dot_trimmed` | function | `tests/test_hostblock.c:143` | `static void test_trailing_dot_trimmed(void **state)` |
| `test_underscore_and_hyphen_valid` | function | `tests/test_hostblock.c:181` | `static void test_underscore_and_hyphen_valid(void **state)` |
| `test_various_ip_tokens_ignored` | function | `tests/test_hostblock.c:79` | `static void test_various_ip_tokens_ignored(void **state)` |
| `main` | function | `tests/test_hostedit.c:150` | `int main(void)` |
| `rewrites` | function | `tests/test_hostedit.c:130` | `static void rewrites(const char *text, const char *host, he_edit op, const char *want)` |
| `test_cdn_kind_from_url_path` | function | `tests/test_hostedit.c:116` | `static void test_cdn_kind_from_url_path(void **state)` |
| `test_make_line_lowercases` | function | `tests/test_hostedit.c:11` | `static void test_make_line_lowercases(void **state)` |
| `test_make_line_null_and_range` | function | `tests/test_hostedit.c:47` | `static void test_make_line_null_and_range(void **state)` |
| `test_make_line_plain_host` | function | `tests/test_hostedit.c:18` | `static void test_make_line_plain_host(void **state)` |
| `test_make_line_rejects_bad_labels` | function | `tests/test_hostedit.c:36` | `static void test_make_line_rejects_bad_labels(void **state)` |
| `test_make_line_rejects_path_scheme_garbage` | function | `tests/test_hostedit.c:25` | `static void test_make_line_rejects_path_scheme_garbage(void **state)` |
| `test_make_line_single_label_ok` | function | `tests/test_hostedit.c:56` | `static void test_make_line_single_label_ok(void **state)` |
| `test_rewrite` | function | `tests/test_hostedit.c:136` | `static void test_rewrite(void **state)` |
| `test_suggest_case_insensitive_and_dedup` | function | `tests/test_hostedit.c:92` | `static void test_suggest_case_insensitive_and_dedup(void **state)` |
| `test_suggest_empty_query_and_cap` | function | `tests/test_hostedit.c:101` | `static void test_suggest_empty_query_and_cap(void **state)` |
| `test_suggest_prefix_first` | function | `tests/test_hostedit.c:76` | `static void test_suggest_prefix_first(void **state)` |
| `test_text_has_host` | function | `tests/test_hostedit.c:63` | `static void test_text_has_host(void **state)` |
| `LIT` | macro | `tests/test_html_parse.c:21` | `#define LIT(s)` |
| `main` | function | `tests/test_html_parse.c:543` | `int main(void)` |
| `test_config_default_is_secure` | function | `tests/test_html_parse.c:37` | `static void test_config_default_is_secure(void **state)` |
| `test_event_handlers_kept_when_disabled` | function | `tests/test_html_parse.c:150` | `static void test_event_handlers_kept_when_disabled(void **state)` |
| `test_event_handlers_stripped_by_default` | function | `tests/test_html_parse.c:141` | `static void test_event_handlers_stripped_by_default(void **state)` |
| `test_extract_script_list_empty` | function | `tests/test_html_parse.c:276` | `static void test_extract_script_list_empty(void **state)` |
| `test_extract_script_list_external_semantics` | function | `tests/test_html_parse.c:200` | `static void test_extract_script_list_external_semantics(void **state)` |
| `test_extract_script_list_module_flags` | function | `tests/test_html_parse.c:474` | `static void test_extract_script_list_module_flags(void **state)` |
| `test_extract_script_list_skips_non_js_type` | function | `tests/test_html_parse.c:234` | `static void test_extract_script_list_skips_non_js_type(void **state)` |
| `test_extract_stylesheets_basic` | function | `tests/test_html_parse.c:323` | `static void test_extract_stylesheets_basic(void **state)` |
| `test_extract_stylesheets_caps` | function | `tests/test_html_parse.c:424` | `static void test_extract_stylesheets_caps(void **state)` |
| `test_extract_stylesheets_media_kept` | function | `tests/test_html_parse.c:377` | `static void test_extract_stylesheets_media_kept(void **state)` |
| `test_extract_stylesheets_none_and_null` | function | `tests/test_html_parse.c:407` | `static void test_extract_stylesheets_none_and_null(void **state)` |
| `test_extract_stylesheets_rel_tokens` | function | `tests/test_html_parse.c:350` | `static void test_extract_stylesheets_rel_tokens(void **state)` |
| `test_free_null_and_double` | function | `tests/test_html_parse.c:463` | `static void test_free_null_and_double(void **state)` |
| `test_parse_malformed_does_not_crash` | function | `tests/test_html_parse.c:451` | `static void test_parse_malformed_does_not_crash(void **state)` |
| `test_parse_rejects_null_args` | function | `tests/test_html_parse.c:72` | `static void test_parse_rejects_null_args(void **state)` |
| `test_parse_rejects_oversize` | function | `tests/test_html_parse.c:80` | `static void test_parse_rejects_oversize(void **state)` |
| `test_parse_simple_document` | function | `tests/test_html_parse.c:91` | `static void test_parse_simple_document(void **state)` |
| `test_script_line_of` | function | `tests/test_html_parse.c:529` | `static void test_script_line_of(void **state)` |
| `test_scripts_kept_when_disabled` | function | `tests/test_html_parse.c:131` | `static void test_scripts_kept_when_disabled(void **state)` |
| `test_scripts_stripped_by_default` | function | `tests/test_html_parse.c:116` | `static void test_scripts_stripped_by_default(void **state)` |
| `test_validate_accepts_within_cap` | function | `tests/test_html_parse.c:64` | `static void test_validate_accepts_within_cap(void **state)` |
| `test_validate_rejects_empty` | function | `tests/test_html_parse.c:51` | `static void test_validate_rejects_empty(void **state)` |
| `test_validate_rejects_null` | function | `tests/test_html_parse.c:45` | `static void test_validate_rejects_null(void **state)` |
| `test_validate_rejects_oversize` | function | `tests/test_html_parse.c:57` | `static void test_validate_rejects_oversize(void **state)` |
| `NOW` | macro | `tests/test_http_cache.c:16` | `#define NOW` |
| `_GNU_SOURCE` | macro | `tests/test_http_cache.c:1` | `#define _GNU_SOURCE` |
| `count_files` | function | `tests/test_http_cache.c:105` | `static size_t count_files(const char *skip)` |
| `main` | function | `tests/test_http_cache.c:220` | `int main(void)` |
| `meta_of` | function | `tests/test_http_cache.c:18` | `static hc_meta meta_of(const char *cc, const char *etag, const char *lm, const char *date,       ...` |
| `setup` | function | `tests/test_http_cache.c:93` | `static int setup(void **state)` |
| `teardown` | function | `tests/test_http_cache.c:98` | `static int teardown(void **state)` |
| `test_classify_fresh_revalidate_unusable` | function | `tests/test_http_cache.c:63` | `static void test_classify_fresh_revalidate_unusable(void **state)` |
| `test_clear_removes_every_entry` | function | `tests/test_http_cache.c:207` | `static void test_clear_removes_every_entry(void **state)` |
| `test_foreign_profile_key_empties_the_cache` | function | `tests/test_http_cache.c:175` | `static void test_foreign_profile_key_empties_the_cache(void **state)` |
| `test_http_date_parses_imf_fixdate` | function | `tests/test_http_cache.c:35` | `static void test_http_date_parses_imf_fixdate(void **state)` |
| `test_lifetime_rules_in_order` | function | `tests/test_http_cache.c:44` | `static void test_lifetime_rules_in_order(void **state)` |
| `test_partitions_do_not_share_entries` | function | `tests/test_http_cache.c:138` | `static void test_partitions_do_not_share_entries(void **state)` |
| `test_put_get_roundtrip_and_no_plaintext_on_disk` | function | `tests/test_http_cache.c:115` | `static void test_put_get_roundtrip_and_no_plaintext_on_disk(void **state)` |
| `test_redirect_memory_persists_and_expires` | function | `tests/test_http_cache.c:189` | `static void test_redirect_memory_persists_and_expires(void **state)` |
| `test_storable_rules` | function | `tests/test_http_cache.c:76` | `static void test_storable_rules(void **state)` |
| `test_tampered_entry_is_removed_and_misses` | function | `tests/test_http_cache.c:151` | `static void test_tampered_entry_is_removed_and_misses(void **state)` |
| `main` | function | `tests/test_identity.c:202` | `int main(void)` |
| `test_apply_query` | function | `tests/test_identity.c:127` | `static void test_apply_query(void **state)` |
| `test_auto_allow_defaults_off_and_counts_as_a_change` | function | `tests/test_identity.c:161` | `static void test_auto_allow_defaults_off_and_counts_as_a_change(void **state)` |
| `test_auto_allow_query_needs_the_marker` | function | `tests/test_identity.c:172` | `static void test_auto_allow_query_needs_the_marker(void **state)` |
| `test_auto_allow_roundtrips` | function | `tests/test_identity.c:189` | `static void test_auto_allow_roundtrips(void **state)` |
| `test_defaults_are_the_anti_fp_identity` | function | `tests/test_identity.c:16` | `static void test_defaults_are_the_anti_fp_identity(void **state)` |
| `test_geo_validation` | function | `tests/test_identity.c:74` | `static void test_geo_validation(void **state)` |
| `test_languages_build_header_and_primary` | function | `tests/test_identity.c:52` | `static void test_languages_build_header_and_primary(void **state)` |
| `test_parse_keeps_valid_fields_and_defaults_the_bad` | function | `tests/test_identity.c:113` | `static void test_parse_keeps_valid_fields_and_defaults_the_bad(void **state)` |
| `test_serialize_roundtrip_and_escaping` | function | `tests/test_identity.c:92` | `static void test_serialize_roundtrip_and_escaping(void **state)` |
| `test_user_agent_validation_is_fail_closed` | function | `tests/test_identity.c:31` | `static void test_user_agent_validation_is_fail_closed(void **state)` |
| `main` | function | `tests/test_image_decode.c:510` | `int main(void)` |
| `px` | function | `tests/test_image_decode.c:65` | `static uint32_t px(const img_pixels *p, uint32_t x, uint32_t y)` |
| `test_decode_dimensions_and_stride` | function | `tests/test_image_decode.c:166` | `static void test_decode_dimensions_and_stride(void **state)` |
| `test_decode_dispatch_rejects_unknown` | function | `tests/test_image_decode.c:279` | `static void test_decode_dispatch_rejects_unknown(void **state)` |
| `test_decode_dispatch_routes_gif` | function | `tests/test_image_decode.c:430` | `static void test_decode_dispatch_routes_gif(void **state)` |
| `test_decode_dispatch_routes_jpeg_and_png` | function | `tests/test_image_decode.c:267` | `static void test_decode_dispatch_routes_jpeg_and_png(void **state)` |
| `test_decode_dispatch_routes_webp` | function | `tests/test_image_decode.c:483` | `static void test_decode_dispatch_routes_webp(void **state)` |
| `test_decode_gif_animated_first_frame` | function | `tests/test_image_decode.c:405` | `static void test_decode_gif_animated_first_frame(void **state)` |
| `test_decode_gif_fail_closed` | function | `tests/test_image_decode.c:414` | `static void test_decode_gif_fail_closed(void **state)` |
| `test_decode_gif_interlaced` | function | `tests/test_image_decode.c:390` | `static void test_decode_gif_interlaced(void **state)` |
| `test_decode_gif_pixels` | function | `tests/test_image_decode.c:363` | `static void test_decode_gif_pixels(void **state)` |
| `test_decode_gif_transparency` | function | `tests/test_image_decode.c:378` | `static void test_decode_gif_transparency(void **state)` |
| `test_decode_jpeg_dimensions_and_alpha` | function | `tests/test_image_decode.c:244` | `static void test_decode_jpeg_dimensions_and_alpha(void **state)` |
| `test_decode_jpeg_null_args` | function | `tests/test_image_decode.c:302` | `static void test_decode_jpeg_null_args(void **state)` |
| `test_decode_jpeg_rejects_non_jpeg` | function | `tests/test_image_decode.c:295` | `static void test_decode_jpeg_rejects_non_jpeg(void **state)` |
| `test_decode_jpeg_rejects_truncated` | function | `tests/test_image_decode.c:287` | `static void test_decode_jpeg_rejects_truncated(void **state)` |
| `test_decode_null_args` | function | `tests/test_image_decode.c:210` | `static void test_decode_null_args(void **state)` |
| `test_decode_pixels_premultiplied` | function | `tests/test_image_decode.c:178` | `static void test_decode_pixels_premultiplied(void **state)` |
| `test_decode_rejects_non_png` | function | `tests/test_image_decode.c:190` | `static void test_decode_rejects_non_png(void **state)` |
| `test_decode_rejects_truncated` | function | `tests/test_image_decode.c:200` | `static void test_decode_rejects_truncated(void **state)` |
| `test_decode_webp_dimensions_and_pixels` | function | `tests/test_image_decode.c:454` | `static void test_decode_webp_dimensions_and_pixels(void **state)` |
| `test_decode_webp_fail_closed` | function | `tests/test_image_decode.c:471` | `static void test_decode_webp_fail_closed(void **state)` |
| `test_dimensions_from_ihdr` | function | `tests/test_image_decode.c:89` | `static void test_dimensions_from_ihdr(void **state)` |
| `test_dimensions_non_png` | function | `tests/test_image_decode.c:104` | `static void test_dimensions_non_png(void **state)` |
| `test_dimensions_null` | function | `tests/test_image_decode.c:111` | `static void test_dimensions_null(void **state)` |
| `test_dimensions_ok_bounds` | function | `tests/test_image_decode.c:120` | `static void test_dimensions_ok_bounds(void **state)` |
| `test_dimensions_truncated` | function | `tests/test_image_decode.c:97` | `static void test_dimensions_truncated(void **state)` |
| `test_fit_degenerate` | function | `tests/test_image_decode.c:154` | `static void test_fit_degenerate(void **state)` |
| `test_fit_landscape_into_square` | function | `tests/test_image_decode.c:136` | `static void test_fit_landscape_into_square(void **state)` |
| `test_fit_portrait_into_box` | function | `tests/test_image_decode.c:145` | `static void test_fit_portrait_into_box(void **state)` |
| `test_format_name` | function | `tests/test_image_decode.c:227` | `static void test_format_name(void **state)` |
| `test_pixels_free_idempotent` | function | `tests/test_image_decode.c:218` | `static void test_pixels_free_idempotent(void **state)` |
| `test_png_16bit_is_srgb` | function | `tests/test_image_decode.c:494` | `static void test_png_16bit_is_srgb(void **state)` |
| `test_sniff_gif` | function | `tests/test_image_decode.c:356` | `static void test_sniff_gif(void **state)` |
| `test_sniff_jpeg` | function | `tests/test_image_decode.c:236` | `static void test_sniff_jpeg(void **state)` |
| `test_sniff_png` | function | `tests/test_image_decode.c:75` | `static void test_sniff_png(void **state)` |
| `test_sniff_unsupported` | function | `tests/test_image_decode.c:80` | `static void test_sniff_unsupported(void **state)` |
| `test_sniff_webp` | function | `tests/test_image_decode.c:448` | `static void test_sniff_webp(void **state)` |
| `count_free` | function | `tests/test_img_memo.c:16` | `static void count_free(void *v)` |
| `main` | function | `tests/test_img_memo.c:84` | `int main(void)` |
| `test_byte_bound` | function | `tests/test_img_memo.c:58` | `static void test_byte_bound(void **state)` |
| `test_lru_entries` | function | `tests/test_img_memo.c:42` | `static void test_lru_entries(void **state)` |
| `test_put_get` | function | `tests/test_img_memo.c:19` | `static void test_put_get(void **state)` |
| `val` | function | `tests/test_img_memo.c:17` | `static void *val(void)` |
| `DOC` | macro | `tests/test_import_map.c:36` | `#define DOC` |
| `expect_res` | function | `tests/test_import_map.c:38` | `static void expect_res(const im_map *m, const char *base, const char *spec, const char *want)` |
| `main` | function | `tests/test_import_map.c:123` | `int main(void)` |
| `test_exact_and_prefix_imports` | function | `tests/test_import_map.c:48` | `static void test_exact_and_prefix_imports(void **state)` |
| `test_invalid_input_yields_empty_map` | function | `tests/test_import_map.c:102` | `static void test_invalid_input_yields_empty_map(void **state)` |
| `test_json_escapes_and_ignored_members` | function | `tests/test_import_map.c:90` | `static void test_json_escapes_and_ignored_members(void **state)` |
| `test_scopes_win_by_longest_prefix` | function | `tests/test_import_map.c:74` | `static void test_scopes_win_by_longest_prefix(void **state)` |
| `tres` | function | `tests/test_import_map.c:17` | `static int tres(void *ctx, const char *base, const char *ref, char *out, size_t outsz)` |
| `main` | function | `tests/test_inner_scroll.c:74` | `int main(void)` |
| `test_moves_until_the_edge` | function | `tests/test_inner_scroll.c:37` | `static void test_moves_until_the_edge(void **state)` |
| `test_offsets_by_node` | function | `tests/test_inner_scroll.c:10` | `static void test_offsets_by_node(void **state)` |
| `test_sticky` | function | `tests/test_inner_scroll.c:60` | `static void test_sticky(void **state)` |
| `test_the_oldest_is_forgotten` | function | `tests/test_inner_scroll.c:26` | `static void test_the_oldest_is_forgotten(void **state)` |
| `test_thumb` | function | `tests/test_inner_scroll.c:48` | `static void test_thumb(void **state)` |
| `_GNU_SOURCE` | macro | `tests/test_input_queue.c:2` | `#define _GNU_SOURCE` |
| `expect` | function | `tests/test_input_queue.c:22` | `static void expect(iq_queue *q, int node, const char *type, int x)` |
| `main` | function | `tests/test_input_queue.c:180` | `int main(void)` |
| `push` | function | `tests/test_input_queue.c:13` | `static int push(iq_queue *q, iq_kind k, int node, const char *type, int x, const char *value)` |
| `test_a_pass_over_a_node_cancels_out` | function | `tests/test_input_queue.c:70` | `static void test_a_pass_over_a_node_cancels_out(void **state)` |
| `test_full_refuses` | function | `tests/test_input_queue.c:98` | `static void test_full_refuses(void **state)` |
| `test_key_action_is_taken_once` | function | `tests/test_input_queue.c:115` | `static void test_key_action_is_taken_once(void **state)` |
| `test_keys_and_text_are_never_merged` | function | `tests/test_input_queue.c:83` | `static void test_keys_and_text_are_never_merged(void **state)` |
| `test_motion_is_merged_and_the_last_wins` | function | `tests/test_input_queue.c:44` | `static void test_motion_is_merged_and_the_last_wins(void **state)` |
| `test_motion_is_not_merged_across_a_press` | function | `tests/test_input_queue.c:58` | `static void test_motion_is_not_merged_across_a_press(void **state)` |
| `test_order_is_kept` | function | `tests/test_input_queue.c:31` | `static void test_order_is_kept(void **state)` |
| `test_pointer_pairs_merge` | function | `tests/test_input_queue.c:168` | `static void test_pointer_pairs_merge(void **state)` |
| `test_press_holds_the_click_until_release` | function | `tests/test_input_queue.c:133` | `static void test_press_holds_the_click_until_release(void **state)` |
| `assert_float_equal` | function | `tests/test_interp.c:64` | `assert_float_equal(ip_ease(0.0, &(ip_ease_fn)` |
| `assert_float_equal` | function | `tests/test_interp.c:66` | `assert_float_equal(ip_ease(0.0, &(ip_ease_fn)` |
| `linear_ease` | function | `tests/test_interp.c:258` | `static ip_ease_fn linear_ease(void)` |
| `main` | function | `tests/test_interp.c:474` | `int main(void)` |
| `test_anim_active_linear` | function | `tests/test_interp.c:292` | `static void test_anim_active_linear(void **state)` |
| `test_anim_alternate` | function | `tests/test_interp.c:393` | `static void test_anim_alternate(void **state)` |
| `test_anim_alternate_reverse` | function | `tests/test_interp.c:410` | `static void test_anim_alternate_reverse(void **state)` |
| `test_anim_delay_backwards_fill` | function | `tests/test_interp.c:278` | `static void test_anim_delay_backwards_fill(void **state)` |
| `test_anim_delay_no_fill` | function | `tests/test_interp.c:263` | `static void test_anim_delay_no_fill(void **state)` |
| `test_anim_forwards_fill` | function | `tests/test_interp.c:325` | `static void test_anim_forwards_fill(void **state)` |
| `test_anim_infinite` | function | `tests/test_interp.c:367` | `static void test_anim_infinite(void **state)` |
| `test_anim_negative_dt` | function | `tests/test_interp.c:448` | `static void test_anim_negative_dt(void **state)` |
| `test_anim_no_keyframes` | function | `tests/test_interp.c:436` | `static void test_anim_no_keyframes(void **state)` |
| `test_anim_null_init` | function | `tests/test_interp.c:463` | `static void test_anim_null_init(void **state)` |
| `test_anim_reverse_direction` | function | `tests/test_interp.c:380` | `static void test_anim_reverse_direction(void **state)` |
| `test_anim_single_iteration_done` | function | `tests/test_interp.c:310` | `static void test_anim_single_iteration_done(void **state)` |
| `test_anim_two_iterations` | function | `tests/test_interp.c:338` | `static void test_anim_two_iterations(void **state)` |
| `test_anim_zero_duration` | function | `tests/test_interp.c:423` | `static void test_anim_zero_duration(void **state)` |
| `test_ease_clamp` | function | `tests/test_interp.c:78` | `static void test_ease_clamp(void **state)` |
| `test_ease_ease_in_concave` | function | `tests/test_interp.c:92` | `static void test_ease_ease_in_concave(void **state)` |
| `test_ease_ease_out_convex` | function | `tests/test_interp.c:99` | `static void test_ease_ease_out_convex(void **state)` |
| `test_ease_endpoints` | function | `tests/test_interp.c:31` | `static void test_ease_endpoints(void **state)` |
| `test_ease_monotonic` | function | `tests/test_interp.c:106` | `static void test_ease_monotonic(void **state)` |
| `test_ease_null_fn` | function | `tests/test_interp.c:85` | `static void test_ease_null_fn(void **state)` |
| `test_ease_step_start_end_aliases` | function | `tests/test_interp.c:147` | `static void test_ease_step_start_end_aliases(void **state)` |
| `test_ease_steps_end` | function | `tests/test_interp.c:127` | `static void test_ease_steps_end(void **state)` |
| `test_ease_steps_start` | function | `tests/test_interp.c:138` | `static void test_ease_steps_start(void **state)` |
| `test_interp_dispatches` | function | `tests/test_interp.c:192` | `static void test_interp_dispatches(void **state)` |
| `test_kf_after_last` | function | `tests/test_interp.c:231` | `static void test_kf_after_last(void **state)` |
| `test_kf_before_first` | function | `tests/test_interp.c:225` | `static void test_kf_before_first(void **state)` |
| `test_kf_color_interp` | function | `tests/test_interp.c:247` | `static void test_kf_color_interp(void **state)` |
| `test_kf_exact_match` | function | `tests/test_interp.c:219` | `static void test_kf_exact_match(void **state)` |
| `test_kf_null_or_empty` | function | `tests/test_interp.c:237` | `static void test_kf_null_or_empty(void **state)` |
| `test_kf_three_keyframes` | function | `tests/test_interp.c:212` | `static void test_kf_three_keyframes(void **state)` |
| `test_kf_two_keyframes` | function | `tests/test_interp.c:205` | `static void test_kf_two_keyframes(void **state)` |
| `test_lerp_color_rgb` | function | `tests/test_interp.c:171` | `static void test_lerp_color_rgb(void **state)` |
| `test_lerp_scalar` | function | `tests/test_interp.c:163` | `static void test_lerp_scalar(void **state)` |
| `check_title` | function | `tests/test_js_adopt.c:149` | `static void check_title(const char *html, const char *want)` |
| `check_title` | function | `tests/test_js_adopt.c:170` | `check_title("<title>T</title><style>@media screen, (min-width:1px)` |
| `check_title` | function | `tests/test_js_adopt.c:232` | `check_title("<title>T</title><style id=x></style><script>function e(f)` |
| `load` | function | `tests/test_js_adopt.c:31` | `static void load(tab *t, const char *html, tab_page *p)` |
| `main` | function | `tests/test_js_adopt.c:256` | `int main(int argc, char **argv)` |
| `run` | function | `tests/test_js_adopt.c:24` | `static void run(tab *t, const char *js)` |
| `test_adopted_sheets_come_after_document_sheets` | function | `tests/test_js_adopt.c:71` | `static void test_adopted_sheets_come_after_document_sheets(void **state)` |
| `test_contract_errors` | function | `tests/test_js_adopt.c:130` | `static void test_contract_errors(void **state)` |
| `test_document_adopts_and_reacts` | function | `tests/test_js_adopt.c:35` | `static void test_document_adopts_and_reacts(void **state)` |
| `test_group_and_keyframes` | function | `tests/test_js_adopt.c:244` | `static void test_group_and_keyframes(void **state)` |
| `test_rule_edits_reach_the_render` | function | `tests/test_js_adopt.c:201` | `static void test_rule_edits_reach_the_render(void **state)` |
| `test_rules_are_objects` | function | `tests/test_js_adopt.c:160` | `static void test_rules_are_objects(void **state)` |
| `test_shadow_root_adopts_scoped` | function | `tests/test_js_adopt.c:84` | `static void test_shadow_root_adopts_scoped(void **state)` |
| `test_shared_sheet_is_composed_once` | function | `tests/test_js_adopt.c:102` | `static void test_shared_sheet_is_composed_once(void **state)` |
| `test_sheet_disabled` | function | `tests/test_js_adopt.c:176` | `static void test_sheet_disabled(void **state)` |
| `test_sheet_errors_and_owner` | function | `tests/test_js_adopt.c:230` | `static void test_sheet_errors_and_owner(void **state)` |
| `view_has_text` | function | `tests/test_js_adopt.c:16` | `static int view_has_text(const pv_view *v, const char *want)` |
| `CHANGE` | function | `tests/test_js_dom.c:3266` | `* size is reported first: code that only acts on a CHANGE (YouTube's home grid) would otherwise  ...` |
| `EXPECT` | macro | `tests/test_js_dom.c:84` | `#define EXPECT(f, src, expected)` |
| `EXPECT` | function | `tests/test_js_dom.c:331` | `EXPECT(f, "typeof (new MutationObserver(function()` |
| `EXPECT` | function | `tests/test_js_dom.c:653` | `EXPECT(f, "typeof $ === 'undefined' ? (function()` |
| `EXPECT` | function | `tests/test_js_dom.c:779` | `EXPECT(f, "['setText','appendChild','insertBefore','moveChildren','removeChild','setAttribute'," ...` |
| `EXPECT` | function | `tests/test_js_dom.c:1159` | `EXPECT(f,         "setTimeout(function()` |
| `EXPECT` | function | `tests/test_js_dom.c:1706` | `EXPECT(f, "document.getElementById('l').addEventListener('click',function(e)` |
| `EXPECT` | function | `tests/test_js_dom.c:2487` | `EXPECT(f, "globalThis.$=function()` |
| `EXPECT` | function | `tests/test_js_dom.c:2547` | `EXPECT(f, "c.addEventListener('click',function(e)` |
| `EXPECT` | function | `tests/test_js_dom.c:2549` | `EXPECT(f, "function radio()` |
| `EXPECT` | function | `tests/test_js_dom.c:2719` | `EXPECT(f, "var mk=function()` |
| `EXPECT` | function | `tests/test_js_dom.c:2787` | `EXPECT(f, "function t(fn)` |
| `EXPECT` | function | `tests/test_js_dom.c:2799` | `EXPECT(f, "globalThis.D1=function(c)` |
| `EXPECT` | function | `tests/test_js_dom.c:2867` | `EXPECT(f, "function t(fn)` |
| `EXPECT` | function | `tests/test_js_dom.c:2925` | `EXPECT(f, "function box(css,html)` |
| `EXPECT` | function | `tests/test_js_dom.c:2944` | `EXPECT(f, "function mk(css)` |
| `EXPECT` | function | `tests/test_js_dom.c:3119` | `EXPECT(f, "R[2].declarations.concat(R[3].declarations).map(function(x)` |
| `EXPECT` | function | `tests/test_js_dom.c:3254` | `EXPECT(f, "function onc()` |
| `EXPECT` | function | `tests/test_js_dom.c:4044` | `EXPECT(f, "['DocumentType','CDATASection','ProcessingInstruction','Window','NamedNodeMap',"      ...` |
| `EXPECT` | function | `tests/test_js_dom.c:4371` | `EXPECT(f, "function mk(h)` |
| `EXPECT` | function | `tests/test_js_dom.c:4436` | `EXPECT(f, "(function()` |
| `EXPECT` | function | `tests/test_js_dom.c:4451` | `EXPECT(f, "(function()` |
| `EXPECT` | function | `tests/test_js_dom.c:4455` | `EXPECT(f, "(function()` |
| `EXPECT` | function | `tests/test_js_dom.c:4459` | `EXPECT(f, "(function()` |
| `EXPECT` | function | `tests/test_js_dom.c:4471` | `EXPECT(f, "(function()` |
| `EXPECT` | function | `tests/test_js_dom.c:4482` | `EXPECT(f, "(function()` |
| `EXPECT` | function | `tests/test_js_dom.c:4486` | `EXPECT(f, "(function()` |
| `EXPECT` | function | `tests/test_js_dom.c:4489` | `EXPECT(f, "(function()` |
| `EXPECT` | function | `tests/test_js_dom.c:4497` | `EXPECT(f, "(function()` |
| `EXPECT` | function | `tests/test_js_dom.c:4508` | `EXPECT(f, "(function()` |
| `EXPECT` | function | `tests/test_js_dom.c:4510` | `EXPECT(f, "(function()` |
| `EXPECT` | function | `tests/test_js_dom.c:4522` | `EXPECT(f, "(function()` |
| `EXPECT` | function | `tests/test_js_dom.c:4532` | `EXPECT(f, "(function()` |
| `EXPECT` | function | `tests/test_js_dom.c:4543` | `EXPECT(f, "(function()` |
| `EXPECT` | function | `tests/test_js_dom.c:4552` | `EXPECT(f, "(function()` |
| `EXPECT` | function | `tests/test_js_dom.c:4567` | `EXPECT(f, "(function()` |
| `EXPECT` | function | `tests/test_js_dom.c:4581` | `EXPECT(f, "(function()` |
| `EXPECT` | function | `tests/test_js_dom.c:4594` | `EXPECT(f, "(function()` |
| `EXPECT` | function | `tests/test_js_dom.c:4609` | `EXPECT(f, "(function()` |
| `EXPECT` | function | `tests/test_js_dom.c:4622` | `EXPECT(f, "(function()` |
| `EXPECT` | function | `tests/test_js_dom.c:4635` | `EXPECT(f, "(function()` |
| `EXPECT` | function | `tests/test_js_dom.c:4646` | `EXPECT(f, "(function()` |
| `EXPECT` | function | `tests/test_js_dom.c:4702` | `EXPECT(f, "c0.port2.onmessage=function(e)` |
| `HANDLE` | macro | `tests/test_js_dom.c:1688` | `#define HANDLE(id)` |
| `KEY` | macro | `tests/test_js_dom.c:3924` | `#define KEY(k, t)` |
| `assert_int_equal` | function | `tests/test_js_dom.c:1148` | `assert_int_equal(run(f,         "window.onload=function()` |
| `assert_int_equal` | function | `tests/test_js_dom.c:3414` | `assert_int_equal(run(f,         "(function()` |
| `assert_int_equal` | function | `tests/test_js_dom.c:3429` | `assert_int_equal(run(f,         "(function()` |
| `bundle` | function | `tests/test_js_dom.c:899` | `* library bundle (DuckDuckGo's l.js "cannot read property createElement of  * undefined"). This l...` |
| `console_fixture` | function | `tests/test_js_dom.c:1342` | `static void console_fixture(hp_document **doc, dom_index **idx, js_context **ctx,                ...` |
| `console_teardown` | function | `tests/test_js_dom.c:1355` | `static void console_teardown(hp_document *doc, dom_index *idx, js_context *ctx,                  ...` |
| `fake_fetch` | function | `tests/test_js_dom.c:4282` | `static int fake_fetch(void *ctx, const char *method, const char *url, const char *body,          ...` |
| `fake_net` | struct | `tests/test_js_dom.c:4281` | `` |
| `fixture` | struct | `tests/test_js_dom.c:49` | `` |
| `geom_parent` | function | `tests/test_js_dom.c:2380` | `static dom_node_id geom_parent(void *ctx, dom_node_id n)` |
| `handle_after` | function | `tests/test_js_dom.c:2181` | `static dom_node_id handle_after(fixture *f, const char *src)` |
| `identity` | function | `tests/test_js_dom.c:866` | `* identity (the same one innerWidth and the CSS viewport units use);` |
| `ifr_fetch` | function | `tests/test_js_dom.c:660` | `static int ifr_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,...` |
| `it` | function | `tests/test_js_dom.c:1053` | `* itself no longer finds it (getElementById only answers with attached elements). */ assert_string_equal(r.value...` |
| `jQuery` | function | `tests/test_js_dom.c:307` | `* page that ships jQuery (Slashdot). The fragment must be complete enough that the  * detection c...` |
| `js_handle` | function | `tests/test_js_dom.c:2384` | `static dom_node_id js_handle(fixture *f, const char *expr)` |
| `main` | function | `tests/test_js_dom.c:4932` | `int main(void)` |
| `methods` | function | `tests/test_js_dom.c:915` | `* backed by the sealed dom methods (this element's own attributes only). */ static void test_elem...` |
| `persisted` | function | `tests/test_js_dom.c:1206` | `* never persisted (process-lifetime only). */ static void test_cookie_jar_enabled_for_trusted_hos...` |
| `pump_ticks` | function | `tests/test_js_dom.c:4656` | `static void pump_ticks(fixture *f, int n)` |
| `ran` | function | `tests/test_js_dom.c:4564` | `* deferred reconcile ran (reddit's login error text never found its helper). */ static void test_...` |
| `run` | function | `tests/test_js_dom.c:80` | `static js_status run(fixture *f, const char *src, js_result *r)` |
| `run_pane` | function | `tests/test_js_dom.c:3129` | `static void run_pane(fixture *f, int tab, const char *arg, js_result *r)` |
| `set_https_location` | function | `tests/test_js_dom.c:1242` | `static void set_https_location(fixture *f, const char *url)` |
| `set_loc` | function | `tests/test_js_dom.c:3478` | `static void set_loc(fixture *f, const char *href)` |
| `setup` | function | `tests/test_js_dom.c:56` | `static int setup(void **state)` |
| `teardown` | function | `tests/test_js_dom.c:67` | `static int teardown(void **state)` |
| `test_ambient_apis_do_not_throw` | function | `tests/test_js_dom.c:1231` | `static void test_ambient_apis_do_not_throw(void **state)` |
| `test_anchor_url_decomposition` | function | `tests/test_js_dom.c:4272` | `static void test_anchor_url_decomposition(void **state)` |
| `test_append_cycle_is_rejected` | function | `tests/test_js_dom.c:1136` | `static void test_append_cycle_is_rejected(void **state)` |
| `test_attributes` | function | `tests/test_js_dom.c:137` | `static void test_attributes(void **state)` |
| `test_attributes_are_iterable` | function | `tests/test_js_dom.c:549` | `static void test_attributes_are_iterable(void **state)` |
| `test_attributes_is_array_like` | function | `tests/test_js_dom.c:4116` | `static void test_attributes_is_array_like(void **state)` |
| `test_blur_onblur_fires` | function | `tests/test_js_dom.c:1789` | `static void test_blur_onblur_fires(void **state)` |
| `test_by_class_and_tag` | function | `tests/test_js_dom.c:119` | `static void test_by_class_and_tag(void **state)` |
| `test_canvas_element_inherits_html_element` | function | `tests/test_js_dom.c:285` | `static void test_canvas_element_inherits_html_element(void **state)` |
| `test_ce_attribute_changed` | function | `tests/test_js_dom.c:4550` | `static void test_ce_attribute_changed(void **state)` |
| `test_ce_connected_callbacks` | function | `tests/test_js_dom.c:4541` | `static void test_ce_connected_callbacks(void **state)` |
| `test_ce_create_runs_constructor` | function | `tests/test_js_dom.c:4520` | `static void test_ce_create_runs_constructor(void **state)` |
| `test_ce_define_upgrades_existing` | function | `tests/test_js_dom.c:4530` | `static void test_ce_define_upgrades_existing(void **state)` |
| `test_ce_define_upgrades_in_shadow` | function | `tests/test_js_dom.c:4579` | `static void test_ce_define_upgrades_in_shadow(void **state)` |
| `test_ce_define_validation` | function | `tests/test_js_dom.c:4644` | `static void test_ce_define_validation(void **state)` |
| `test_ce_sync_on_mutation` | function | `tests/test_js_dom.c:4633` | `static void test_ce_sync_on_mutation(void **state)` |
| `test_classlist_backs_class_attr` | function | `tests/test_js_dom.c:229` | `static void test_classlist_backs_class_attr(void **state)` |
| `test_classlist_is_iterable_like_domtokenlist` | function | `tests/test_js_dom.c:270` | `static void test_classlist_is_iterable_like_domtokenlist(void **state)` |
| `test_click_add_event_listener_fires` | function | `tests/test_js_dom.c:2029` | `static void test_click_add_event_listener_fires(void **state)` |
| `test_click_install_null_args` | function | `tests/test_js_dom.c:2023` | `static void test_click_install_null_args(void **state)` |
| `test_click_no_handler_allows_default` | function | `tests/test_js_dom.c:2100` | `static void test_click_no_handler_allows_default(void **state)` |
| `test_click_onclick_fires` | function | `tests/test_js_dom.c:2053` | `static void test_click_onclick_fires(void **state)` |
| `test_click_prevent_default` | function | `tests/test_js_dom.c:2077` | `static void test_click_prevent_default(void **state)` |
| `test_collections_hold_connected_elements_in_order` | function | `tests/test_js_dom.c:4092` | `static void test_collections_hold_connected_elements_in_order(void **state)` |
| `test_console_captures_levels` | function | `tests/test_js_dom.c:1381` | `static void test_console_captures_levels(void **state)` |
| `test_console_formats_errors_and_elements` | function | `tests/test_js_dom.c:1365` | `static void test_console_formats_errors_and_elements(void **state)` |
| `test_console_methods_are_writable` | function | `tests/test_js_dom.c:1432` | `static void test_console_methods_are_writable(void **state)` |
| `test_console_null_buffer_is_noop` | function | `tests/test_js_dom.c:1472` | `static void test_console_null_buffer_is_noop(void **state)` |
| `test_console_null_ctx` | function | `tests/test_js_dom.c:1493` | `static void test_console_null_ctx(void **state)` |
| `test_console_object_and_throwing_tostring` | function | `tests/test_js_dom.c:1408` | `static void test_console_object_and_throwing_tostring(void **state)` |
| `test_cookie_and_referrer_leak_nothing` | function | `tests/test_js_dom.c:1192` | `static void test_cookie_and_referrer_leak_nothing(void **state)` |
| `test_create_append_renders_in_tree` | function | `tests/test_js_dom.c:1068` | `static void test_create_append_renders_in_tree(void **state)` |
| `test_create_html_document_is_detached` | function | `tests/test_js_dom.c:2733` | `static void test_create_html_document_is_detached(void **state)` |
| `test_created_document_and_can_play_type` | function | `tests/test_js_dom.c:2745` | `static void test_created_document_and_can_play_type(void **state)` |
| `test_cssom_shorthands` | function | `tests/test_js_dom.c:2797` | `static void test_cssom_shorthands(void **state)` |
| `test_cssom_style_declarations` | function | `tests/test_js_dom.c:2764` | `static void test_cssom_style_declarations(void **state)` |
| `test_current_script_is_the_real_element` | function | `tests/test_js_dom.c:3854` | `static void test_current_script_is_the_real_element(void **state)` |
| `test_current_script_values_and_methods` | function | `tests/test_js_dom.c:3840` | `static void test_current_script_values_and_methods(void **state)` |
| `test_custom_element_defined_pseudo` | function | `tests/test_js_dom.c:490` | `static void test_custom_element_defined_pseudo(void **state)` |
| `test_custom_element_found_in_subtree_with_many_definitions` | function | `tests/test_js_dom.c:4260` | `static void test_custom_element_found_in_subtree_with_many_definitions(void **state)` |
| `test_custom_element_reactions_through_template_fragment` | function | `tests/test_js_dom.c:4211` | `static void test_custom_element_reactions_through_template_fragment(void **state)` |
| `test_dataset_is_a_domstringmap` | function | `tests/test_js_dom.c:568` | `static void test_dataset_is_a_domstringmap(void **state)` |
| `test_document_contains_and_position` | function | `tests/test_js_dom.c:260` | `static void test_document_contains_and_position(void **state)` |
| `test_document_fragment_reparents` | function | `tests/test_js_dom.c:293` | `static void test_document_fragment_reparents(void **state)` |
| `test_document_is_not_io` | function | `tests/test_js_dom.c:1059` | `static void test_document_is_not_io(void **state)` |
| `test_document_order` | function | `tests/test_js_dom.c:144` | `static void test_document_order(void **state)` |
| `test_document_parentnode_surface` | function | `tests/test_js_dom.c:540` | `static void test_document_parentnode_surface(void **state)` |
| `test_document_shim_present` | function | `tests/test_js_dom.c:182` | `static void test_document_shim_present(void **state)` |
| `test_document_title_set_reflects_in_tree` | function | `tests/test_js_dom.c:1017` | `static void test_document_title_set_reflects_in_tree(void **state)` |
| `test_dom_childnode_mixins` | function | `tests/test_js_dom.c:3806` | `static void test_dom_childnode_mixins(void **state)` |
| `test_dom_interface_prototypes` | function | `tests/test_js_dom.c:3818` | `static void test_dom_interface_prototypes(void **state)` |
| `test_dom_mutators_are_sealed_after_install` | function | `tests/test_js_dom.c:777` | `static void test_dom_mutators_are_sealed_after_install(void **state)` |
| `test_dom_ordered_insertion` | function | `tests/test_js_dom.c:3796` | `static void test_dom_ordered_insertion(void **state)` |
| `test_dom_template_content` | function | `tests/test_js_dom.c:3827` | `static void test_dom_template_content(void **state)` |
| `test_dynamic_inline_script_runs_once_on_insert` | function | `tests/test_js_dom.c:597` | `static void test_dynamic_inline_script_runs_once_on_insert(void **state)` |
| `test_dynamic_script_src_loads_async_and_reports_load_or_error` | function | `tests/test_js_dom.c:612` | `static void test_dynamic_script_src_loads_async_and_reports_load_or_error(void **state)` |
| `test_element_has_attribute` | function | `tests/test_js_dom.c:1110` | `static void test_element_has_attribute(void **state)` |
| `test_element_local_name_namespace` | function | `tests/test_js_dom.c:576` | `static void test_element_local_name_namespace(void **state)` |
| `test_element_matches_closest_query_from_js` | function | `tests/test_js_dom.c:203` | `static void test_element_matches_closest_query_from_js(void **state)` |
| `test_element_members_survive_prototype_swaps_and_detached_calls` | function | `tests/test_js_dom.c:695` | `static void test_element_members_survive_prototype_swaps_and_detached_calls(void **state)` |
| `test_element_nodevalue_is_null` | function | `tests/test_js_dom.c:557` | `static void test_element_nodevalue_is_null(void **state)` |
| `test_element_remove_attribute` | function | `tests/test_js_dom.c:1116` | `static void test_element_remove_attribute(void **state)` |
| `test_element_src_href_are_strings` | function | `tests/test_js_dom.c:1126` | `static void test_element_src_href_are_strings(void **state)` |
| `test_element_traversal` | function | `tests/test_js_dom.c:220` | `static void test_element_traversal(void **state)` |
| `test_event_add_event_listener_fires` | function | `tests/test_js_dom.c:1502` | `static void test_event_add_event_listener_fires(void **state)` |
| `test_event_capture_target_bubble_order` | function | `tests/test_js_dom.c:2204` | `static void test_event_capture_target_bubble_order(void **state)` |
| `test_event_click_bubbles_to_ancestor` | function | `tests/test_js_dom.c:2192` | `static void test_event_click_bubbles_to_ancestor(void **state)` |
| `test_event_delegated_prevent_default` | function | `tests/test_js_dom.c:2282` | `static void test_event_delegated_prevent_default(void **state)` |
| `test_event_focus_does_not_bubble` | function | `tests/test_js_dom.c:2317` | `static void test_event_focus_does_not_bubble(void **state)` |
| `test_event_handle_event_object` | function | `tests/test_js_dom.c:2368` | `static void test_event_handle_event_object(void **state)` |
| `test_event_handler_property_slot` | function | `tests/test_js_dom.c:2329` | `static void test_event_handler_property_slot(void **state)` |
| `test_event_input_bypasses_instance_value_setter` | function | `tests/test_js_dom.c:1585` | `static void test_event_input_bypasses_instance_value_setter(void **state)` |
| `test_event_input_handler_fires_with_value` | function | `tests/test_js_dom.c:1538` | `static void test_event_input_handler_fires_with_value(void **state)` |
| `test_event_input_updates_element_value` | function | `tests/test_js_dom.c:1559` | `static void test_event_input_updates_element_value(void **state)` |
| `test_event_listener_exception_continues` | function | `tests/test_js_dom.c:2356` | `static void test_event_listener_exception_continues(void **state)` |
| `test_event_multiple_click_listeners` | function | `tests/test_js_dom.c:2243` | `static void test_event_multiple_click_listeners(void **state)` |
| `test_event_no_handler_allows_default` | function | `tests/test_js_dom.c:1753` | `static void test_event_no_handler_allows_default(void **state)` |
| `test_event_null_args` | function | `tests/test_js_dom.c:1760` | `static void test_event_null_args(void **state)` |
| `test_event_once` | function | `tests/test_js_dom.c:2270` | `static void test_event_once(void **state)` |
| `test_event_onkeydown_fires` | function | `tests/test_js_dom.c:1520` | `static void test_event_onkeydown_fires(void **state)` |
| `test_event_prevent_default_suppresses` | function | `tests/test_js_dom.c:1736` | `static void test_event_prevent_default_suppresses(void **state)` |
| `test_event_remove_listener` | function | `tests/test_js_dom.c:2256` | `static void test_event_remove_listener(void **state)` |
| `test_event_script_dispatch_custom_event` | function | `tests/test_js_dom.c:2343` | `static void test_event_script_dispatch_custom_event(void **state)` |
| `test_event_stop_immediate_propagation` | function | `tests/test_js_dom.c:2231` | `static void test_event_stop_immediate_propagation(void **state)` |
| `test_event_stop_propagation` | function | `tests/test_js_dom.c:2218` | `static void test_event_stop_propagation(void **state)` |
| `test_event_submit_bubbles_to_document` | function | `tests/test_js_dom.c:2292` | `static void test_event_submit_bubbles_to_document(void **state)` |
| `test_ext_blob_family` | function | `tests/test_js_dom.c:4059` | `static void test_ext_blob_family(void **state)` |
| `test_ext_compare_document_position` | function | `tests/test_js_dom.c:3879` | `static void test_ext_compare_document_position(void **state)` |
| `test_ext_document_helpers` | function | `tests/test_js_dom.c:3909` | `static void test_ext_document_helpers(void **state)` |
| `test_ext_insert_adjacent` | function | `tests/test_js_dom.c:4124` | `static void test_ext_insert_adjacent(void **state)` |
| `test_ext_is_equal_node` | function | `tests/test_js_dom.c:4369` | `static void test_ext_is_equal_node(void **state)` |
| `test_ext_prototype_delegation` | function | `tests/test_js_dom.c:4139` | `static void test_ext_prototype_delegation(void **state)` |
| `test_ext_shadow_root` | function | `tests/test_js_dom.c:3888` | `static void test_ext_shadow_root(void **state)` |
| `test_ext_tree_navigation` | function | `tests/test_js_dom.c:3868` | `static void test_ext_tree_navigation(void **state)` |
| `test_ext_tree_walker_terminates` | function | `tests/test_js_dom.c:3899` | `static void test_ext_tree_walker_terminates(void **state)` |
| `test_focus_add_event_listener_fires` | function | `tests/test_js_dom.c:1772` | `static void test_focus_add_event_listener_fires(void **state)` |
| `test_focus_blur_scroll_no_handler_allows_default` | function | `tests/test_js_dom.c:1871` | `static void test_focus_blur_scroll_no_handler_allows_default(void **state)` |
| `test_focus_blur_scroll_null_args` | function | `tests/test_js_dom.c:1879` | `static void test_focus_blur_scroll_null_args(void **state)` |
| `test_focus_blur_scroll_prevent_default` | function | `tests/test_js_dom.c:1842` | `static void test_focus_blur_scroll_prevent_default(void **state)` |
| `test_form_elements_collection` | function | `tests/test_js_dom.c:2636` | `static void test_form_elements_collection(void **state)` |
| `test_form_entries_face_not_shadow_input` | function | `tests/test_js_dom.c:2610` | `static void test_form_entries_face_not_shadow_input(void **state)` |
| `test_form_reflected_attributes` | function | `tests/test_js_dom.c:2660` | `static void test_form_reflected_attributes(void **state)` |
| `test_fragment_proto_swap_native_reentry` | function | `tests/test_js_dom.c:4228` | `static void test_fragment_proto_swap_native_reentry(void **state)` |
| `test_fragment_queries` | function | `tests/test_js_dom.c:2705` | `static void test_fragment_queries(void **state)` |
| `test_fragment_setter_yields_to_prototype` | function | `tests/test_js_dom.c:3411` | `static void test_fragment_setter_yields_to_prototype(void **state)` |
| `test_frames_blank_iframe_document_and_window_are_event_targets` | function | `tests/test_js_dom.c:3645` | `static void test_frames_blank_iframe_document_and_window_are_event_targets(void **state)` |
| `test_frames_blank_iframe_has_writable_document` | function | `tests/test_js_dom.c:3631` | `static void test_frames_blank_iframe_has_writable_document(void **state)` |
| `test_frames_child_document_posts_to_parent_and_top` | function | `tests/test_js_dom.c:3614` | `static void test_frames_child_document_posts_to_parent_and_top(void **state)` |
| `test_frames_iframe_discovery_and_child_post` | function | `tests/test_js_dom.c:3659` | `static void test_frames_iframe_discovery_and_child_post(void **state)` |
| `test_frames_message_delivery_sets_origin_and_source` | function | `tests/test_js_dom.c:3705` | `static void test_frames_message_delivery_sets_origin_and_source(void **state)` |
| `test_frames_named_access` | function | `tests/test_js_dom.c:3691` | `static void test_frames_named_access(void **state)` |
| `test_frames_oversize_payload_rejected` | function | `tests/test_js_dom.c:3720` | `static void test_frames_oversize_payload_rejected(void **state)` |
| `test_frames_top_document_parent_is_self` | function | `tests/test_js_dom.c:3607` | `static void test_frames_top_document_parent_is_self(void **state)` |
| `test_freebug_css_pane_lists_rules_computed_and_box` | function | `tests/test_js_dom.c:3153` | `static void test_freebug_css_pane_lists_rules_computed_and_box(void **state)` |
| `test_freebug_dom_and_storage_panes` | function | `tests/test_js_dom.c:3188` | `static void test_freebug_dom_and_storage_panes(void **state)` |
| `test_freebug_html_pane_outlines_the_dom` | function | `tests/test_js_dom.c:3136` | `static void test_freebug_html_pane_outlines_the_dom(void **state)` |
| `test_freebug_net_pane_empty_and_selector_is_data` | function | `tests/test_js_dom.c:3236` | `static void test_freebug_net_pane_empty_and_selector_is_data(void **state)` |
| `test_freebug_script_pane_lists_and_numbers_source` | function | `tests/test_js_dom.c:3171` | `static void test_freebug_script_pane_lists_and_numbers_source(void **state)` |
| `test_geolocation_fixed_coordinates` | function | `tests/test_js_dom.c:3044` | `static void test_geolocation_fixed_coordinates(void **state)` |
| `test_geom_absent_is_zero` | function | `tests/test_js_dom.c:2395` | `static void test_geom_absent_is_zero(void **state)` |
| `test_geom_installed_is_real` | function | `tests/test_js_dom.c:2402` | `static void test_geom_installed_is_real(void **state)` |
| `test_geom_null_ctx` | function | `tests/test_js_dom.c:3471` | `static void test_geom_null_ctx(void **state)` |
| `test_geom_offset_parent_chain` | function | `tests/test_js_dom.c:2446` | `static void test_geom_offset_parent_chain(void **state)` |
| `test_get_computed_style_inline` | function | `tests/test_js_dom.c:404` | `static void test_get_computed_style_inline(void **state)` |
| `test_get_element_by_id` | function | `tests/test_js_dom.c:106` | `static void test_get_element_by_id(void **state)` |
| `test_global_event_handlers_on_document_and_window` | function | `tests/test_js_dom.c:1715` | `static void test_global_event_handlers_on_document_and_window(void **state)` |
| `test_history_cross_origin_is_security_error` | function | `tests/test_js_dom.c:3504` | `static void test_history_cross_origin_is_security_error(void **state)` |
| `test_history_go_records_delta` | function | `tests/test_js_dom.c:3530` | `static void test_history_go_records_delta(void **state)` |
| `test_history_is_bounded` | function | `tests/test_js_dom.c:3540` | `static void test_history_is_bounded(void **state)` |
| `test_history_popstate_restores_entry` | function | `tests/test_js_dom.c:3515` | `static void test_history_popstate_restores_entry(void **state)` |
| `test_history_push_replace_update_location` | function | `tests/test_js_dom.c:3484` | `static void test_history_push_replace_update_location(void **state)` |
| `test_host_edit_is_a_real_key` | function | `tests/test_js_dom.c:1636` | `static void test_host_edit_is_a_real_key(void **state)` |
| `test_host_keys_edit_move_and_press` | function | `tests/test_js_dom.c:3922` | `static void test_host_keys_edit_move_and_press(void **state)` |
| `test_host_tasks_survive_a_replaced_timer` | function | `tests/test_js_dom.c:4105` | `static void test_host_tasks_survive_a_replaced_timer(void **state)` |
| `test_html_collections` | function | `tests/test_js_dom.c:2909` | `static void test_html_collections(void **state)` |
| `test_import_node_upgrades_custom_elements` | function | `tests/test_js_dom.c:3426` | `static void test_import_node_upgrades_custom_elements(void **state)` |
| `test_indexeddb_core` | function | `tests/test_js_dom.c:3006` | `static void test_indexeddb_core(void **state)` |
| `test_inner_html_builds_and_queryable` | function | `tests/test_js_dom.c:1165` | `static void test_inner_html_builds_and_queryable(void **state)` |
| `test_inner_html_getter_serializes` | function | `tests/test_js_dom.c:1175` | `static void test_inner_html_getter_serializes(void **state)` |
| `test_inner_scroll_container` | function | `tests/test_js_dom.c:3367` | `static void test_inner_scroll_container(void **state)` |
| `test_inner_text_is_rendered_text` | function | `tests/test_js_dom.c:1617` | `static void test_inner_text_is_rendered_text(void **state)` |
| `test_install_null_args` | function | `tests/test_js_dom.c:95` | `static void test_install_null_args(void **state)` |
| `test_interfaces_window_and_canvas` | function | `tests/test_js_dom.c:4042` | `static void test_interfaces_window_and_canvas(void **state)` |
| `test_intersection_observer_fires_synthetically` | function | `tests/test_js_dom.c:349` | `static void test_intersection_observer_fires_synthetically(void **state)` |
| `test_intl_stub_does_not_throw` | function | `tests/test_js_dom.c:934` | `static void test_intl_stub_does_not_throw(void **state)` |
| `test_intl_surface` | function | `tests/test_js_dom.c:4155` | `static void test_intl_surface(void **state)` |
| `test_invalid_handles` | function | `tests/test_js_dom.c:153` | `static void test_invalid_handles(void **state)` |
| `test_invalid_selector_throws` | function | `tests/test_js_dom.c:2865` | `static void test_invalid_selector_throws(void **state)` |
| `test_io_observe_after_layout_reports` | function | `tests/test_js_dom.c:3445` | `static void test_io_observe_after_layout_reports(void **state)` |
| `test_io_real_follows_scroll` | function | `tests/test_js_dom.c:3325` | `static void test_io_real_follows_scroll(void **state)` |
| `test_io_untrusted_stays_synthetic` | function | `tests/test_js_dom.c:3465` | `static void test_io_untrusted_stays_synthetic(void **state)` |
| `test_label_click_and_host_focus` | function | `tests/test_js_dom.c:1682` | `static void test_label_click_and_host_focus(void **state)` |
| `test_lifecycle_listeners_get_event` | function | `tests/test_js_dom.c:4169` | `static void test_lifecycle_listeners_get_event(void **state)` |
| `test_local_page_captures_nav` | function | `tests/test_js_dom.c:1320` | `static void test_local_page_captures_nav(void **state)` |
| `test_location_assign_and_window_last_wins` | function | `tests/test_js_dom.c:1299` | `static void test_location_assign_and_window_last_wins(void **state)` |
| `test_location_href_set_captures_raw` | function | `tests/test_js_dom.c:1273` | `static void test_location_href_set_captures_raw(void **state)` |
| `test_location_pathname_defaults_slash` | function | `tests/test_js_dom.c:1265` | `static void test_location_pathname_defaults_slash(void **state)` |
| `test_location_reads_real_components` | function | `tests/test_js_dom.c:1248` | `static void test_location_reads_real_components(void **state)` |
| `test_location_replace_sets_replace_flag` | function | `tests/test_js_dom.c:1287` | `static void test_location_replace_sets_replace_flag(void **state)` |
| `test_match_media_follows_the_real_viewport` | function | `tests/test_js_dom.c:4079` | `static void test_match_media_follows_the_real_viewport(void **state)` |
| `test_methods_are_frozen` | function | `tests/test_js_dom.c:163` | `static void test_methods_are_frozen(void **state)` |
| `test_modern_globals_do_not_throw` | function | `tests/test_js_dom.c:326` | `static void test_modern_globals_do_not_throw(void **state)` |
| `test_mouse_add_event_listener_fires` | function | `tests/test_js_dom.c:1889` | `static void test_mouse_add_event_listener_fires(void **state)` |
| `test_mouse_mousemove_sees_coords` | function | `tests/test_js_dom.c:1922` | `static void test_mouse_mousemove_sees_coords(void **state)` |
| `test_mouse_multi_event_fires` | function | `tests/test_js_dom.c:1957` | `static void test_mouse_multi_event_fires(void **state)` |
| `test_mouse_no_handler_allows_default` | function | `tests/test_js_dom.c:2007` | `static void test_mouse_no_handler_allows_default(void **state)` |
| `test_mouse_null_args` | function | `tests/test_js_dom.c:2014` | `static void test_mouse_null_args(void **state)` |
| `test_mouse_onmouseout_fires` | function | `tests/test_js_dom.c:1906` | `static void test_mouse_onmouseout_fires(void **state)` |
| `test_mouse_prevent_default_suppresses` | function | `tests/test_js_dom.c:1991` | `static void test_mouse_prevent_default_suppresses(void **state)` |
| `test_mouse_right_button` | function | `tests/test_js_dom.c:1939` | `static void test_mouse_right_button(void **state)` |
| `test_mutation_observer_accepts_document_target` | function | `tests/test_js_dom.c:451` | `static void test_mutation_observer_accepts_document_target(void **state)` |
| `test_mutation_observer_reports_attributes` | function | `tests/test_js_dom.c:731` | `static void test_mutation_observer_reports_attributes(void **state)` |
| `test_mutation_observer_reports_child_list` | function | `tests/test_js_dom.c:428` | `static void test_mutation_observer_reports_child_list(void **state)` |
| `test_mutation_observer_subtree_character_data_and_take_records` | function | `tests/test_js_dom.c:747` | `static void test_mutation_observer_subtree_character_data_and_take_records(void **state)` |
| `test_navigation` | function | `tests/test_js_dom.c:127` | `static void test_navigation(void **state)` |
| `test_no_io_with_dom` | function | `tests/test_js_dom.c:174` | `static void test_no_io_with_dom(void **state)` |
| `test_no_nav_request_when_idle` | function | `tests/test_js_dom.c:1311` | `static void test_no_nav_request_when_idle(void **state)` |
| `test_node_count` | function | `tests/test_js_dom.c:114` | `static void test_node_count(void **state)` |
| `test_node_identity_is_cached` | function | `tests/test_js_dom.c:213` | `static void test_node_identity_is_cached(void **state)` |
| `test_node_normalize` | function | `tests/test_js_dom.c:391` | `static void test_node_normalize(void **state)` |
| `test_onload_runs_and_mutates` | function | `tests/test_js_dom.c:1144` | `static void test_onload_runs_and_mutates(void **state)` |
| `test_parsed_template_content_reaches_js` | function | `tests/test_js_dom.c:502` | `static void test_parsed_template_content_reaches_js(void **state)` |
| `test_performance_observer_supported_entry_types` | function | `tests/test_js_dom.c:532` | `static void test_performance_observer_supported_entry_types(void **state)` |
| `test_platform_click_method` | function | `tests/test_js_dom.c:2534` | `static void test_platform_click_method(void **state)` |
| `test_platform_dommatrix_and_imagedata` | function | `tests/test_js_dom.c:2523` | `static void test_platform_dommatrix_and_imagedata(void **state)` |
| `test_platform_element_surface` | function | `tests/test_js_dom.c:3085` | `static void test_platform_element_surface(void **state)` |
| `test_platform_form_controls` | function | `tests/test_js_dom.c:2577` | `static void test_platform_form_controls(void **state)` |
| `test_platform_streams` | function | `tests/test_js_dom.c:3061` | `static void test_platform_streams(void **state)` |
| `test_port_transfer_in_realm` | function | `tests/test_js_dom.c:4696` | `static void test_port_transfer_in_realm(void **state)` |
| `test_process_iframes_fetches_each_src_once` | function | `tests/test_js_dom.c:676` | `static void test_process_iframes_fetches_each_src_once(void **state)` |
| `test_queries_stay_in_their_tree` | function | `tests/test_js_dom.c:2626` | `static void test_queries_stay_in_their_tree(void **state)` |
| `test_query_selector_from_js` | function | `tests/test_js_dom.c:189` | `static void test_query_selector_from_js(void **state)` |
| `test_range_and_selection` | function | `tests/test_js_dom.c:3969` | `static void test_range_and_selection(void **state)` |
| `test_ready_state_walks_loading_interactive_complete` | function | `tests/test_js_dom.c:4183` | `static void test_ready_state_walks_loading_interactive_complete(void **state)` |

Next: [SYMBOLS_p29.md](SYMBOLS_p29.md)
