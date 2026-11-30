# Symbols (page 15 of 19)
Previous: [SYMBOLS_p14.md](SYMBOLS_p14.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `digit` | function | `tests/test_css_values.c:43` | `* digit(s) -- the minifier writes `transparent` as #0000. */ assert_int_equal(cv_bg_alpha_of("#0000"), 0);` |
| `main` | function | `tests/test_css_values.c:133` | `int main(void)` |
| `test_alpha` | function | `tests/test_css_values.c:33` | `static void test_alpha(void **state)` |
| `test_alpha_modern_functions` | function | `tests/test_css_values.c:70` | `static void test_alpha_modern_functions(void **state)` |
| `test_bg_skips_url` | function | `tests/test_css_values.c:113` | `static void test_bg_skips_url(void **state)` |
| `test_filter_scale_neutral_when_undeclared` | function | `tests/test_css_values.c:120` | `static void test_filter_scale_neutral_when_undeclared(void **state)` |
| `test_junk_fails_closed` | function | `tests/test_css_values.c:24` | `static void test_junk_fails_closed(void **state)` |
| `test_light_dark_takes_the_light_branch` | function | `tests/test_css_values.c:56` | `static void test_light_dark_takes_the_light_branch(void **state)` |
| `test_parse_named` | function | `tests/test_css_values.c:9` | `static void test_parse_named(void **state)` |
| `test_sentinels_ok` | function | `tests/test_css_values.c:16` | `static void test_sentinels_ok(void **state)` |
| `get` | function | `tests/test_css_vars.c:19` | `static const char *get(const cvr_table *t, const char *n)` |
| `main` | function | `tests/test_css_vars.c:219` | `int main(void)` |
| `set` | function | `tests/test_css_vars.c:15` | `static int set(cvr_table *t, const char *n, const char *v)` |
| `test_bounds_drop_whole` | function | `tests/test_css_vars.c:46` | `static void test_bounds_drop_whole(void **state)` |
| `test_collect_keeps_semicolon_inside_url` | function | `tests/test_css_vars.c:98` | `static void test_collect_keeps_semicolon_inside_url(void **state)` |
| `test_collect_strips_important_and_trims` | function | `tests/test_css_vars.c:86` | `static void test_collect_strips_important_and_trims(void **state)` |
| `test_css_wide_keyword_values` | function | `tests/test_css_vars.c:185` | `static void test_css_wide_keyword_values(void **state)` |
| `test_cycle_takes_fallback` | function | `tests/test_css_vars.c:149` | `static void test_cycle_takes_fallback(void **state)` |
| `test_fallback_fanout_is_budgeted` | function | `tests/test_css_vars.c:162` | `static void test_fallback_fanout_is_budgeted(void **state)` |
| `test_grows_to_thousands` | function | `tests/test_css_vars.c:66` | `static void test_grows_to_thousands(void **state)` |
| `test_names_are_case_sensitive` | function | `tests/test_css_vars.c:36` | `static void test_names_are_case_sensitive(void **state)` |
| `test_resolve_depth_and_cycle` | function | `tests/test_css_vars.c:129` | `static void test_resolve_depth_and_cycle(void **state)` |
| `test_resolve_overflow_fails` | function | `tests/test_css_vars.c:174` | `static void test_resolve_overflow_fails(void **state)` |
| `test_resolve_scope_order_and_fallback` | function | `tests/test_css_vars.c:110` | `static void test_resolve_scope_order_and_fallback(void **state)` |
| `test_set_get_overwrite` | function | `tests/test_css_vars.c:23` | `static void test_set_get_overwrite(void **state)` |
| `main` | function | `tests/test_data_url.c:317` | `int main(void)` |
| `test_decode_bad_length_not_multiple_of_4` | function | `tests/test_data_url.c:193` | `static void test_decode_bad_length_not_multiple_of_4(void **state)` |
| `test_decode_base64_forgiving_and_mime` | function | `tests/test_data_url.c:284` | `static void test_decode_base64_forgiving_and_mime(void **state)` |
| `test_decode_empty` | function | `tests/test_data_url.c:183` | `static void test_decode_empty(void **state)` |
| `test_decode_invalid_character` | function | `tests/test_data_url.c:210` | `static void test_decode_invalid_character(void **state)` |
| `test_decode_multi_group` | function | `tests/test_data_url.c:171` | `static void test_decode_multi_group(void **state)` |
| `test_decode_no_padding_needed` | function | `tests/test_data_url.c:159` | `static void test_decode_no_padding_needed(void **state)` |
| `test_decode_nulls` | function | `tests/test_data_url.c:236` | `static void test_decode_nulls(void **state)` |
| `test_decode_one_byte_double_pad` | function | `tests/test_data_url.c:135` | `static void test_decode_one_byte_double_pad(void **state)` |
| `test_decode_padding_in_wrong_position` | function | `tests/test_data_url.c:201` | `static void test_decode_padding_in_wrong_position(void **state)` |
| `test_decode_percent_encoded_script` | function | `tests/test_data_url.c:270` | `static void test_decode_percent_encoded_script(void **state)` |
| `test_decode_rejects` | function | `tests/test_data_url.c:302` | `static void test_decode_rejects(void **state)` |
| `test_decode_too_large` | function | `tests/test_data_url.c:221` | `static void test_decode_too_large(void **state)` |
| `test_decode_two_bytes_single_pad` | function | `tests/test_data_url.c:146` | `static void test_decode_two_bytes_single_pad(void **state)` |
| `test_end_to_end_png_data_uri` | function | `tests/test_data_url.c:247` | `static void test_end_to_end_png_data_uri(void **state)` |
| `test_is_data_url_false` | function | `tests/test_data_url.c:31` | `static void test_is_data_url_false(void **state)` |
| `test_is_data_url_true` | function | `tests/test_data_url.c:23` | `static void test_is_data_url_true(void **state)` |
| `test_payload_base64_flag_case_insensitive` | function | `tests/test_data_url.c:97` | `static void test_payload_base64_flag_case_insensitive(void **state)` |
| `test_payload_basic` | function | `tests/test_data_url.c:43` | `static void test_payload_basic(void **state)` |
| `test_payload_empty` | function | `tests/test_data_url.c:63` | `static void test_payload_empty(void **state)` |
| `test_payload_no_comma` | function | `tests/test_data_url.c:89` | `static void test_payload_no_comma(void **state)` |
| `test_payload_no_mediatype` | function | `tests/test_data_url.c:54` | `static void test_payload_no_mediatype(void **state)` |
| `test_payload_not_data_url` | function | `tests/test_data_url.c:73` | `static void test_payload_not_data_url(void **state)` |
| `test_payload_nulls` | function | `tests/test_data_url.c:122` | `static void test_payload_nulls(void **state)` |
| `test_payload_percent_encoded_not_supported` | function | `tests/test_data_url.c:81` | `static void test_payload_percent_encoded_not_supported(void **state)` |
| `test_payload_too_large` | function | `tests/test_data_url.c:106` | `static void test_payload_too_large(void **state)` |
| `_POSIX_C_SOURCE` | macro | `tests/test_disk_store.c:8` | `#define _POSIX_C_SOURCE` |
| `count_dir_entries` | function | `tests/test_disk_store.c:65` | `static size_t count_dir_entries(const char *dir)` |
| `dir` | type_alias | `tests/test_disk_store.c:32` | `typedef struct fixture { char dir[64];` |
| `fixture` | struct | `tests/test_disk_store.c:33` | `` |
| `main` | function | `tests/test_disk_store.c:181` | `int main(void)` |
| `setup` | function | `tests/test_disk_store.c:35` | `static int setup(void **state)` |
| `teardown` | function | `tests/test_disk_store.c:45` | `static int teardown(void **state)` |
| `test_empty` | function | `tests/test_disk_store.c:99` | `static void test_empty(void **state)` |
| `test_missing_and_null` | function | `tests/test_disk_store.c:168` | `static void test_missing_and_null(void **state)` |
| `test_no_temp_left` | function | `tests/test_disk_store.c:117` | `static void test_no_temp_left(void **state)` |
| `test_overwrite` | function | `tests/test_disk_store.c:124` | `static void test_overwrite(void **state)` |
| `test_permissions` | function | `tests/test_disk_store.c:108` | `static void test_permissions(void **state)` |
| `test_roundtrip` | function | `tests/test_disk_store.c:78` | `static void test_roundtrip(void **state)` |
| `test_roundtrip_chacha` | function | `tests/test_disk_store.c:89` | `static void test_roundtrip_chacha(void **state)` |
| `test_tamper_on_disk` | function | `tests/test_disk_store.c:150` | `static void test_tamper_on_disk(void **state)` |
| `test_wrong_key` | function | `tests/test_disk_store.c:138` | `static void test_wrong_key(void **state)` |
| `main` | function | `tests/test_doc_title.c:68` | `int main(void)` |
| `scan` | function | `tests/test_doc_title.c:11` | `static const char *scan(const char *html, size_t cap)` |
| `test_absent_or_empty` | function | `tests/test_doc_title.c:36` | `static void test_absent_or_empty(void **state)` |
| `test_entities` | function | `tests/test_doc_title.c:19` | `static void test_entities(void **state)` |
| `test_scan_bound` | function | `tests/test_doc_title.c:59` | `static void test_scan_bound(void **state)` |
| `test_skips_raw_text_and_comments` | function | `tests/test_doc_title.c:27` | `static void test_skips_raw_text_and_comments(void **state)` |
| `test_utf8_sanitized` | function | `tests/test_doc_title.c:50` | `static void test_utf8_sanitized(void **state)` |
| `DOC` | macro | `tests/test_dom.c:58` | `#define DOC(state)` |
| `IDX` | macro | `tests/test_dom.c:59` | `#define IDX(state)` |
| `_POSIX_C_SOURCE` | macro | `tests/test_dom.c:1` | `#define _POSIX_C_SOURCE` |
| `main` | function | `tests/test_dom.c:788` | `int main(void)` |
| `rule` | function | `tests/test_dom.c:462` | `* silently drops the whole rule (fail closed), so the title read black-on-teal  * instead of the ...` |
| `setup_doc` | function | `tests/test_dom.c:35` | `static int setup_doc(void **state)` |
| `teardown_doc` | function | `tests/test_dom.c:48` | `static int teardown_doc(void **state)` |
| `test_append_rejects_cycle` | function | `tests/test_dom.c:262` | `static void test_append_rejects_cycle(void **state)` |
| `test_attributes` | function | `tests/test_dom.c:174` | `static void test_attributes(void **state)` |
| `test_build_null_args` | function | `tests/test_dom.c:63` | `static void test_build_null_args(void **state)` |
| `test_by_class` | function | `tests/test_dom.c:112` | `static void test_by_class(void **state)` |
| `test_by_tag` | function | `tests/test_dom.c:121` | `static void test_by_tag(void **state)` |
| `test_by_tag_results_in_document_order` | function | `tests/test_dom.c:130` | `static void test_by_tag_results_in_document_order(void **state)` |
| `test_char_nodes` | function | `tests/test_dom.c:680` | `static void test_char_nodes(void **state)` |
| `test_clone_node` | function | `tests/test_dom.c:582` | `static void test_clone_node(void **state)` |
| `test_construction_invalid_args` | function | `tests/test_dom.c:330` | `static void test_construction_invalid_args(void **state)` |
| `test_create_and_append` | function | `tests/test_dom.c:244` | `static void test_create_and_append(void **state)` |
| `test_document_order` | function | `tests/test_dom.c:140` | `static void test_document_order(void **state)` |
| `test_free_null_and_double` | function | `tests/test_dom.c:73` | `static void test_free_null_and_double(void **state)` |
| `test_get_by_id` | function | `tests/test_dom.c:91` | `static void test_get_by_id(void **state)` |
| `test_get_by_id_absent` | function | `tests/test_dom.c:105` | `static void test_get_by_id_absent(void **state)` |
| `test_get_element_by_id_ignores_detached_nodes` | function | `tests/test_dom.c:755` | `static void test_get_element_by_id_ignores_detached_nodes(void **state)` |
| `test_get_inner_html` | function | `tests/test_dom.c:338` | `static void test_get_inner_html(void **state)` |
| `test_insert_before` | function | `tests/test_dom.c:550` | `static void test_insert_before(void **state)` |
| `test_matches_and_closest` | function | `tests/test_dom.c:517` | `static void test_matches_and_closest(void **state)` |
| `test_move_children` | function | `tests/test_dom.c:605` | `static void test_move_children(void **state)` |
| `test_mutation_count` | function | `tests/test_dom.c:648` | `static void test_mutation_count(void **state)` |
| `test_navigation` | function | `tests/test_dom.c:154` | `static void test_navigation(void **state)` |
| `test_node_count` | function | `tests/test_dom.c:84` | `static void test_node_count(void **state)` |
| `test_qs_subject_prefilter_is_exact` | function | `tests/test_dom.c:729` | `static void test_qs_subject_prefilter_is_exact(void **state)` |
| `test_query_selector_all_counts` | function | `tests/test_dom.c:434` | `static void test_query_selector_all_counts(void **state)` |
| `test_query_selector_combinators` | function | `tests/test_dom.c:445` | `static void test_query_selector_combinators(void **state)` |
| `test_query_selector_fail_closed` | function | `tests/test_dom.c:530` | `static void test_query_selector_fail_closed(void **state)` |
| `test_query_selector_nth_and_structural` | function | `tests/test_dom.c:492` | `static void test_query_selector_nth_and_structural(void **state)` |
| `test_query_selector_scope_is_descendants_only` | function | `tests/test_dom.c:505` | `static void test_query_selector_scope_is_descendants_only(void **state)` |
| `test_query_selector_type_class_id` | function | `tests/test_dom.c:420` | `static void test_query_selector_type_class_id(void **state)` |
| `test_remove_attribute` | function | `tests/test_dom.c:297` | `static void test_remove_attribute(void **state)` |
| `test_remove_child` | function | `tests/test_dom.c:272` | `static void test_remove_child(void **state)` |
| `test_set_and_get_document_title` | function | `tests/test_dom.c:232` | `static void test_set_and_get_document_title(void **state)` |
| `test_set_attribute_reindexes_id` | function | `tests/test_dom.c:284` | `static void test_set_attribute_reindexes_id(void **state)` |
| `test_set_inner_html` | function | `tests/test_dom.c:314` | `static void test_set_inner_html(void **state)` |
| `test_set_text_content_changes_tree` | function | `tests/test_dom.c:199` | `static void test_set_text_content_changes_tree(void **state)` |
| `test_set_text_content_empty_clears` | function | `tests/test_dom.c:217` | `static void test_set_text_content_empty_clears(void **state)` |
| `test_set_text_content_invalid_node` | function | `tests/test_dom.c:227` | `static void test_set_text_content_invalid_node(void **state)` |
| `test_text_content_read` | function | `tests/test_dom.c:188` | `static void test_text_content_read(void **state)` |
| `build` | function | `tests/test_dom_debug.c:36` | `static rd_doc *build(pv_view *v, rdp_caps caps)` |
| `caps_css_on` | function | `tests/test_dom_debug.c:29` | `static rdp_caps caps_css_on(void)` |
| `main` | function | `tests/test_dom_debug.c:269` | `int main(void)` |
| `test_box_tree_width_cap` | function | `tests/test_dom_debug.c:116` | `static void test_box_tree_width_cap(void **state)` |
| `test_control_bytes_kept_on_one_line` | function | `tests/test_dom_debug.c:245` | `static void test_control_bytes_kept_on_one_line(void **state)` |
| `test_grid_container_annotation` | function | `tests/test_dom_debug.c:92` | `static void test_grid_container_annotation(void **state)` |
| `test_heading_paragraph_link` | function | `tests/test_dom_debug.c:59` | `static void test_heading_paragraph_link(void **state)` |
| `test_no_box_tree_without_css` | function | `tests/test_dom_debug.c:197` | `static void test_no_box_tree_without_css(void **state)` |
| `test_null_doc_is_empty_header` | function | `tests/test_dom_debug.c:45` | `static void test_null_doc_is_empty_header(void **state)` |
| `test_truncation_no_overflow` | function | `tests/test_dom_debug.c:217` | `static void test_truncation_no_overflow(void **state)` |
| `test_visibility_overflow_cursor_and_text_wrap` | function | `tests/test_dom_debug.c:154` | `static void test_visibility_overflow_cursor_and_text_wrap(void **state)` |
| `builder` | function | `tests/test_download.c:8` | `* builder (join, separator rejection, overflow, NULL), and the size cap.  */  #include <setjmp.h>...` |
| `main` | function | `tests/test_download.c:204` | `int main(void)` |
| `test_build_path_basic` | function | `tests/test_download.c:158` | `static void test_build_path_basic(void **state)` |
| `test_build_path_null_args` | function | `tests/test_download.c:186` | `static void test_build_path_null_args(void **state)` |
| `test_build_path_overflow` | function | `tests/test_download.c:179` | `static void test_build_path_overflow(void **state)` |
| `test_build_path_rejects_separator_in_name` | function | `tests/test_download.c:172` | `static void test_build_path_rejects_separator_in_name(void **state)` |
| `test_build_path_trailing_slash` | function | `tests/test_download.c:165` | `static void test_build_path_trailing_slash(void **state)` |
| `test_check_size` | function | `tests/test_download.c:197` | `static void test_check_size(void **state)` |
| `test_ext_known_types` | function | `tests/test_download.c:52` | `static void test_ext_known_types(void **state)` |
| `test_ext_unknown_type` | function | `tests/test_download.c:63` | `static void test_ext_unknown_type(void **state)` |
| `test_pick_appends_extension_when_missing` | function | `tests/test_download.c:99` | `static void test_pick_appends_extension_when_missing(void **state)` |
| `test_pick_fallback_when_empty` | function | `tests/test_download.c:129` | `static void test_pick_fallback_when_empty(void **state)` |
| `test_pick_from_disposition_ext_form` | function | `tests/test_download.c:81` | `static void test_pick_from_disposition_ext_form(void **state)` |
| `test_pick_from_disposition_quoted` | function | `tests/test_download.c:72` | `static void test_pick_from_disposition_quoted(void **state)` |
| `test_pick_from_url_segment` | function | `tests/test_download.c:91` | `static void test_pick_from_url_segment(void **state)` |
| `test_pick_keeps_existing_extension` | function | `tests/test_download.c:108` | `static void test_pick_keeps_existing_extension(void **state)` |
| `test_pick_null_out` | function | `tests/test_download.c:141` | `static void test_pick_null_out(void **state)` |
| `test_pick_overflow_fails_closed` | function | `tests/test_download.c:148` | `static void test_pick_overflow_fails_closed(void **state)` |
| `test_pick_traversal_contained` | function | `tests/test_download.c:117` | `static void test_pick_traversal_contained(void **state)` |
| `test_should_binary_types` | function | `tests/test_download.c:41` | `static void test_should_binary_types(void **state)` |
| `test_should_renderable_types` | function | `tests/test_download.c:30` | `static void test_should_renderable_types(void **state)` |
| `main` | function | `tests/test_exact_key.c:123` | `int main(void)` |
| `test_bad_never_equal` | function | `tests/test_exact_key.c:67` | `static void test_bad_never_equal(void **state)` |
| `test_byte_or_length_differs` | function | `tests/test_exact_key.c:28` | `static void test_byte_or_length_differs(void **state)` |
| `test_growth_across_many_puts` | function | `tests/test_exact_key.c:48` | `static void test_growth_across_many_puts(void **state)` |
| `test_same_puts_equal` | function | `tests/test_exact_key.c:11` | `static void test_same_puts_equal(void **state)` |
| `test_swap_and_null_safety` | function | `tests/test_exact_key.c:94` | `static void test_swap_and_null_safety(void **state)` |
| `main` | function | `tests/test_fb_cmdline.c:117` | `int main(void)` |
| `test_complete_split` | function | `tests/test_fb_cmdline.c:50` | `static void test_complete_split(void **state)` |
| `test_filter` | function | `tests/test_fb_cmdline.c:98` | `static void test_filter(void **state)` |
| `test_history_is_bounded_and_push_returns_to_live` | function | `tests/test_fb_cmdline.c:31` | `static void test_history_is_bounded_and_push_returns_to_live(void **state)` |
| `test_history_walks_and_restores_the_draft` | function | `tests/test_fb_cmdline.c:11` | `static void test_history_walks_and_restores_the_draft(void **state)` |
| `test_names_expr_quotes_the_base` | function | `tests/test_fb_cmdline.c:69` | `static void test_names_expr_quotes_the_base(void **state)` |
| `test_pick_common_prefix_and_list` | function | `tests/test_fb_cmdline.c:79` | `static void test_pick_common_prefix_and_list(void **state)` |
| `assert_true` | function | `tests/test_fb_panes.c:91` | `assert_true(strncmp(out, "(function(q)` |
| `main` | function | `tests/test_fb_panes.c:167` | `int main(void)` |
| `test_dom_and_storage_tabs` | function | `tests/test_fb_panes.c:127` | `static void test_dom_and_storage_tabs(void **state)` |
| `test_expr_per_tab` | function | `tests/test_fb_panes.c:83` | `static void test_expr_per_tab(void **state)` |
| `test_expr_selector_cannot_escape_the_literal` | function | `tests/test_fb_panes.c:144` | `static void test_expr_selector_cannot_escape_the_literal(void **state)` |
| `test_hit_test_inverts_the_layout` | function | `tests/test_fb_panes.c:38` | `static void test_hit_test_inverts_the_layout(void **state)` |
| `test_labels_and_names` | function | `tests/test_fb_panes.c:9` | `static void test_labels_and_names(void **state)` |
| `test_net_pane_shows_timing_and_headers` | function | `tests/test_fb_panes.c:100` | `static void test_net_pane_shows_timing_and_headers(void **state)` |
| `test_profile_and_throws_tabs` | function | `tests/test_fb_panes.c:112` | `static void test_profile_and_throws_tabs(void **state)` |
| `test_quote_escapes_and_fails_closed` | function | `tests/test_fb_panes.c:57` | `static void test_quote_escapes_and_fails_closed(void **state)` |
| `test_wrap_is_cyclic_and_total` | function | `tests/test_fb_panes.c:28` | `static void test_wrap_is_cyclic_and_total(void **state)` |
| `main` | function | `tests/test_find_text.c:144` | `int main(void)` |
| `run` | function | `tests/test_find_text.c:10` | `static size_t run(const ft_piece *p, size_t n, const char *q, ft_match *m, size_t cap,           ...` |
| `test_across_gap` | function | `tests/test_find_text.c:19` | `static void test_across_gap(void **state)` |
| `test_across_pieces_without_gap` | function | `tests/test_find_text.c:31` | `static void test_across_pieces_without_gap(void **state)` |
| `test_diacritics_and_case` | function | `tests/test_find_text.c:42` | `static void test_diacritics_and_case(void **state)` |
| `test_invalid_utf8_bounded` | function | `tests/test_find_text.c:91` | `static void test_invalid_utf8_bounded(void **state)` |
| `test_match_never_starts_on_space` | function | `tests/test_find_text.c:83` | `static void test_match_never_starts_on_space(void **state)` |
| `test_non_overlapping_and_cap` | function | `tests/test_find_text.c:71` | `static void test_non_overlapping_and_cap(void **state)` |
| `test_rejects_bad_input` | function | `tests/test_find_text.c:130` | `static void test_rejects_bad_input(void **state)` |
| `test_spans` | function | `tests/test_find_text.c:101` | `static void test_spans(void **state)` |
| `test_step` | function | `tests/test_find_text.c:120` | `static void test_step(void **state)` |
| `test_whitespace_runs` | function | `tests/test_find_text.c:58` | `static void test_whitespace_runs(void **state)` |
| `article` | function | `tests/test_flex_layout.c:378` | `* article (slashdot-cols probe: score 13.41). */  static void test_float_pack_m_holy_grail_pull_u...` |
| `assert_item` | function | `tests/test_flex_layout.c:26` | `static void assert_item(fx_result r, double pos, double size)` |
| `main` | function | `tests/test_flex_layout.c:1277` | `int main(void)` |
| `quantum` | function | `tests/test_flex_layout.c:401` | `* rounding quantum (half a per-mille of the band), summed along the row. */ static void test_floa...` |
| `test_area_hash_basics` | function | `tests/test_flex_layout.c:889` | `static void test_area_hash_basics(void **state)` |
| `test_areas_non_rectangular_is_rejected` | function | `tests/test_flex_layout.c:967` | `static void test_areas_non_rectangular_is_rejected(void **state)` |
| `test_areas_null_cell` | function | `tests/test_flex_layout.c:935` | `static void test_areas_null_cell(void **state)` |
| `test_areas_parse_and_resolve` | function | `tests/test_flex_layout.c:901` | `static void test_areas_parse_and_resolve(void **state)` |
| `test_areas_parse_bounds` | function | `tests/test_flex_layout.c:999` | `static void test_areas_parse_bounds(void **state)` |
| `test_areas_parse_fails_closed` | function | `tests/test_flex_layout.c:981` | `static void test_areas_parse_fails_closed(void **state)` |
| `test_areas_rect_spans_rows_and_cols` | function | `tests/test_flex_layout.c:950` | `static void test_areas_rect_spans_rows_and_cols(void **state)` |
| `test_auto_margins_push_right_and_center` | function | `tests/test_flex_layout.c:1160` | `static void test_auto_margins_push_right_and_center(void **state)` |
| `test_auto_min_size_is_min_content` | function | `tests/test_flex_layout.c:750` | `static void test_auto_min_size_is_min_content(void **state)` |
| `test_autofill_count` | function | `tests/test_flex_layout.c:158` | `static void test_autofill_count(void **state)` |
| `test_column_place_auto_margins` | function | `tests/test_flex_layout.c:1236` | `static void test_column_place_auto_margins(void **state)` |
| `test_column_place_stack_and_justify` | function | `tests/test_flex_layout.c:1193` | `static void test_column_place_stack_and_justify(void **state)` |
| `test_cross_offset` | function | `tests/test_flex_layout.c:1222` | `static void test_cross_offset(void **state)` |
| `test_flex_errors` | function | `tests/test_flex_layout.c:173` | `static void test_flex_errors(void **state)` |
| `test_flex_zero_items_is_noop` | function | `tests/test_flex_layout.c:168` | `static void test_flex_zero_items_is_noop(void **state)` |
| `test_float_insets_both_sides_take_the_tightest` | function | `tests/test_flex_layout.c:592` | `static void test_float_insets_both_sides_take_the_tightest(void **state)` |
| `test_float_insets_edges` | function | `tests/test_flex_layout.c:629` | `static void test_float_insets_edges(void **state)` |
| `test_float_insets_left_overlapping_line` | function | `tests/test_flex_layout.c:555` | `static void test_float_insets_left_overlapping_line(void **state)` |
| `test_float_insets_line_past_bottom_is_full_width` | function | `tests/test_flex_layout.c:565` | `static void test_float_insets_line_past_bottom_is_full_width(void **state)` |
| `test_float_insets_never_starve_the_line` | function | `tests/test_flex_layout.c:607` | `static void test_float_insets_never_starve_the_line(void **state)` |
| `test_float_insets_right` | function | `tests/test_flex_layout.c:582` | `static void test_float_insets_right(void **state)` |
| `test_float_pack_edges` | function | `tests/test_flex_layout.c:649` | `static void test_float_pack_edges(void **state)` |
| `test_float_pack_left` | function | `tests/test_flex_layout.c:338` | `static void test_float_pack_left(void **state)` |
| `test_float_pack_left_and_right` | function | `tests/test_flex_layout.c:349` | `static void test_float_pack_left_and_right(void **state)` |
| `test_float_pack_m_errors` | function | `tests/test_flex_layout.c:530` | `static void test_float_pack_m_errors(void **state)` |
| `test_float_pack_m_positive_margin_widens` | function | `tests/test_flex_layout.c:498` | `static void test_float_pack_m_positive_margin_widens(void **state)` |
| `test_float_pack_m_right_float_negative_margin` | function | `tests/test_flex_layout.c:514` | `static void test_float_pack_m_right_float_negative_margin(void **state)` |
| `test_float_pack_m_zero_margins_match_wrap` | function | `tests/test_flex_layout.c:478` | `static void test_float_pack_m_zero_margins_match_wrap(void **state)` |
| `test_float_pack_two_right` | function | `tests/test_flex_layout.c:361` | `static void test_float_pack_two_right(void **state)` |
| `test_float_pack_wrap_errors` | function | `tests/test_flex_layout.c:725` | `static void test_float_pack_wrap_errors(void **state)` |
| `test_float_pack_wrap_fits_matches_v1` | function | `tests/test_flex_layout.c:679` | `static void test_float_pack_wrap_fits_matches_v1(void **state)` |
| `test_float_pack_wrap_full_width_stack` | function | `tests/test_flex_layout.c:665` | `static void test_float_pack_wrap_full_width_stack(void **state)` |
| `test_float_pack_wrap_partial` | function | `tests/test_flex_layout.c:702` | `static void test_float_pack_wrap_partial(void **state)` |
| `test_gap_start` | function | `tests/test_flex_layout.c:68` | `static void test_gap_start(void **state)` |
| `test_grid_cell` | function | `tests/test_flex_layout.c:214` | `static void test_grid_cell(void **state)` |
| `test_grid_column_count_for_column_flow` | function | `tests/test_flex_layout.c:145` | `static void test_grid_column_count_for_column_flow(void **state)` |
| `test_grid_columns` | function | `tests/test_flex_layout.c:185` | `static void test_grid_columns(void **state)` |
| `test_grid_columns_edges` | function | `tests/test_flex_layout.c:204` | `static void test_grid_columns_edges(void **state)` |
| `test_grid_columns_too_narrow_clamps_to_zero` | function | `tests/test_flex_layout.c:197` | `static void test_grid_columns_too_narrow_clamps_to_zero(void **state)` |
| `test_grid_line_parse` | function | `tests/test_flex_layout.c:1056` | `static void test_grid_line_parse(void **state)` |
| `test_grid_line_resolve_table` | function | `tests/test_flex_layout.c:1075` | `static void test_grid_line_resolve_table(void **state)` |
| `test_grid_line_side` | function | `tests/test_flex_layout.c:1028` | `static void test_grid_line_side(void **state)` |
| `test_grid_minmax_fr_floor` | function | `tests/test_flex_layout.c:446` | `static void test_grid_minmax_fr_floor(void **state)` |
| `test_grid_minmax_legacy_identical` | function | `tests/test_flex_layout.c:462` | `static void test_grid_minmax_legacy_identical(void **state)` |
| `test_grid_minmax_mdn` | function | `tests/test_flex_layout.c:427` | `static void test_grid_minmax_mdn(void **state)` |
| `test_grid_place_explicit_out_of_range_clamps` | function | `tests/test_flex_layout.c:1149` | `static void test_grid_place_explicit_out_of_range_clamps(void **state)` |
| `test_grid_place_fixed_col_auto_row` | function | `tests/test_flex_layout.c:1106` | `static void test_grid_place_fixed_col_auto_row(void **state)` |
| `test_grid_place_null_fixed_is_unchanged` | function | `tests/test_flex_layout.c:1137` | `static void test_grid_place_null_fixed_is_unchanged(void **state)` |
| `test_grid_place_rowspan` | function | `tests/test_flex_layout.c:321` | `static void test_grid_place_rowspan(void **state)` |
| `test_grid_place_span_basic` | function | `tests/test_flex_layout.c:282` | `static void test_grid_place_span_basic(void **state)` |
| `test_grid_place_span_clamps_and_defaults` | function | `tests/test_flex_layout.c:305` | `static void test_grid_place_span_clamps_and_defaults(void **state)` |
| `test_grid_place_span_wraps_when_it_does_not_fit` | function | `tests/test_flex_layout.c:293` | `static void test_grid_place_span_wraps_when_it_does_not_fit(void **state)` |
| `test_grid_weighted_all_auto_matches_equal` | function | `tests/test_flex_layout.c:249` | `static void test_grid_weighted_all_auto_matches_equal(void **state)` |
| `test_grid_weighted_errors` | function | `tests/test_flex_layout.c:272` | `static void test_grid_weighted_errors(void **state)` |
| `test_grid_weighted_fixed_overflow_zeroes_fr` | function | `tests/test_flex_layout.c:262` | `static void test_grid_weighted_fixed_overflow_zeroes_fr(void **state)` |
| `test_grid_weighted_fixed_px_reserved_first` | function | `tests/test_flex_layout.c:237` | `static void test_grid_weighted_fixed_px_reserved_first(void **state)` |
| `test_grid_weighted_fr` | function | `tests/test_flex_layout.c:225` | `static void test_grid_weighted_fr(void **state)` |
| `test_grow_equal` | function | `tests/test_flex_layout.c:31` | `static void test_grow_equal(void **state)` |
| `test_grow_weighted` | function | `tests/test_flex_layout.c:40` | `static void test_grow_weighted(void **state)` |
| `test_justify_center` | function | `tests/test_flex_layout.c:77` | `static void test_justify_center(void **state)` |
| `test_justify_end` | function | `tests/test_flex_layout.c:86` | `static void test_justify_end(void **state)` |
| `test_justify_name` | function | `tests/test_flex_layout.c:734` | `static void test_justify_name(void **state)` |
| `test_justify_space_around` | function | `tests/test_flex_layout.c:104` | `static void test_justify_space_around(void **state)` |
| `test_justify_space_between` | function | `tests/test_flex_layout.c:95` | `static void test_justify_space_between(void **state)` |
| `test_justify_space_evenly` | function | `tests/test_flex_layout.c:113` | `static void test_justify_space_evenly(void **state)` |
| `test_multicol_used_counts` | function | `tests/test_flex_layout.c:783` | `static void test_multicol_used_counts(void **state)` |
| `test_multicol_used_edges` | function | `tests/test_flex_layout.c:820` | `static void test_multicol_used_edges(void **state)` |
| `test_negative_fields_clamped` | function | `tests/test_flex_layout.c:131` | `static void test_negative_fields_clamped(void **state)` |
| `test_shrink_equal` | function | `tests/test_flex_layout.c:49` | `static void test_shrink_equal(void **state)` |
| `test_shrink_with_min_clamp` | function | `tests/test_flex_layout.c:58` | `static void test_shrink_with_min_clamp(void **state)` |
| `test_space_between_single_item_is_start` | function | `tests/test_flex_layout.c:123` | `static void test_space_between_single_item_is_start(void **state)` |
| `to` | function | `tests/test_flex_layout.c:296` | `* jumps to (1,0);` |
| `main` | function | `tests/test_form.c:207` | `int main(void)` |
| `test_block_foreign_scheme` | function | `tests/test_form.c:155` | `static void test_block_foreign_scheme(void **state)` |
| `test_block_http_downgrade` | function | `tests/test_form.c:145` | `static void test_block_http_downgrade(void **state)` |
| `test_block_null_field_name` | function | `tests/test_form.c:183` | `static void test_block_null_field_name(void **state)` |
| `test_block_relative_action_on_local_base` | function | `tests/test_form.c:164` | `static void test_block_relative_action_on_local_base(void **state)` |
| `test_block_too_many_fields` | function | `tests/test_form.c:173` | `static void test_block_too_many_fields(void **state)` |
| `test_build_null_args` | function | `tests/test_form.c:192` | `static void test_build_null_args(void **state)` |
| `test_encode_basic` | function | `tests/test_form.c:24` | `static void test_encode_basic(void **state)` |
| `test_encode_empty_and_nameless` | function | `tests/test_form.c:51` | `static void test_encode_empty_and_nameless(void **state)` |
| `test_encode_null_args` | function | `tests/test_form.c:67` | `static void test_encode_null_args(void **state)` |
| `test_encode_overflow_fails_closed` | function | `tests/test_form.c:59` | `static void test_encode_overflow_fails_closed(void **state)` |
| `test_encode_space_and_reserved` | function | `tests/test_form.c:34` | `static void test_encode_space_and_reserved(void **state)` |
| `test_encode_unreserved_kept` | function | `tests/test_form.c:43` | `static void test_encode_unreserved_kept(void **state)` |
| `test_get_absolute_https_action_ignores_base` | function | `tests/test_form.c:89` | `static void test_get_absolute_https_action_ignores_base(void **state)` |
| `test_get_action_cleaned_of_whitespace` | function | `tests/test_form.c:119` | `static void test_get_action_cleaned_of_whitespace(void **state)` |
| `test_get_empty_action_submits_to_base` | function | `tests/test_form.c:100` | `static void test_get_empty_action_submits_to_base(void **state)` |
| `test_get_no_fields_still_navigates` | function | `tests/test_form.c:199` | `static void test_get_no_fields_still_navigates(void **state)` |
| `test_get_relative_action_on_https_base` | function | `tests/test_form.c:78` | `static void test_get_relative_action_on_https_base(void **state)` |
| `test_get_replaces_existing_query` | function | `tests/test_form.c:109` | `static void test_get_replaces_existing_query(void **state)` |
| `test_post_builds_body` | function | `tests/test_form.c:130` | `static void test_post_builds_body(void **state)` |
| `build` | function | `tests/test_frame_broker.c:27` | `static void build(fbk_table *t, int *a, int *b)` |
| `main` | function | `tests/test_frame_broker.c:116` | `int main(void)` |
| `test_limits_fail_closed` | function | `tests/test_frame_broker.c:90` | `static void test_limits_fail_closed(void **state)` |
| `test_opaque_never_matches_exact` | function | `tests/test_frame_broker.c:69` | `static void test_opaque_never_matches_exact(void **state)` |
| `test_origin_of` | function | `tests/test_frame_broker.c:12` | `static void test_origin_of(void **state)` |
| `test_parent_top_child_routes` | function | `tests/test_frame_broker.c:33` | `static void test_parent_top_child_routes(void **state)` |
| `test_remove_subtree_and_top` | function | `tests/test_frame_broker.c:102` | `static void test_remove_subtree_and_top(void **state)` |
| `test_siblings_not_addressable` | function | `tests/test_frame_broker.c:45` | `static void test_siblings_not_addressable(void **state)` |
| `test_size_and_dead_frames` | function | `tests/test_frame_broker.c:78` | `static void test_size_and_dead_frames(void **state)` |
| `test_target_origin` | function | `tests/test_frame_broker.c:55` | `static void test_target_origin(void **state)` |
| `main` | function | `tests/test_frame_clock.c:53` | `int main(void)` |
| `test_null_safe` | function | `tests/test_frame_clock.c:45` | `static void test_null_safe(void **state)` |
| `test_set_active_and_needs_tick` | function | `tests/test_frame_clock.c:23` | `static void test_set_active_and_needs_tick(void **state)` |
| `test_set_active_twice` | function | `tests/test_frame_clock.c:36` | `static void test_set_active_twice(void **state)` |
| `_POSIX_C_SOURCE` | macro | `tests/test_frame_host.c:1` | `#define _POSIX_C_SOURCE` |
| `main` | function | `tests/test_frame_host.c:223` | `int main(int argc, char **argv)` |
| `ms_since` | function | `tests/test_frame_host.c:168` | `static long ms_since(const struct timespec *a)` |
| `on_top_msg` | function | `tests/test_frame_host.c:39` | `static void on_top_msg(void *ctx, const char *data, size_t len)` |
| `sleep_ms` | function | `tests/test_frame_host.c:157` | `static void sleep_ms(long ms)` |
| `slow_stub_fetch` | function | `tests/test_frame_host.c:162` | `static int slow_stub_fetch(void *ctx, const char *method, const char *url, const char *body, size...` |
| `stub_fetch` | function | `tests/test_frame_host.c:44` | `static int stub_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl...` |
| `test_async_frames_load_off_thread` | function | `tests/test_frame_host.c:174` | `static void test_async_frames_load_off_thread(void **state)` |
| `test_bad_args` | function | `tests/test_frame_host.c:214` | `static void test_bad_args(void **state)` |
| `test_failed_fetch_leaves_no_frame` | function | `tests/test_frame_host.c:138` | `static void test_failed_fetch_leaves_no_frame(void **state)` |
| `test_frame_view_is_exposed_for_painting` | function | `tests/test_frame_host.c:91` | `static void test_frame_view_is_exposed_for_painting(void **state)` |
| `test_open_route_both_ways_and_drop_mismatch` | function | `tests/test_frame_host.c:57` | `static void test_open_route_both_ways_and_drop_mismatch(void **state)` |
| `test_removing_iframe_closes_worker` | function | `tests/test_frame_host.c:113` | `static void test_removing_iframe_closes_worker(void **state)` |
| `main` | function | `tests/test_freebug.c:228` | `int main(void)` |
| `test_count_cap_fails_closed` | function | `tests/test_freebug.c:59` | `static void test_count_cap_fails_closed(void **state)` |
| `test_empty_and_null_text` | function | `tests/test_freebug.c:46` | `static void test_empty_and_null_text(void **state)` |
| `test_entry_truncated_not_dropped` | function | `tests/test_freebug.c:75` | `static void test_entry_truncated_not_dropped(void **state)` |
| `test_free_idempotent` | function | `tests/test_freebug.c:161` | `static void test_free_idempotent(void **state)` |
| `test_level_clamped` | function | `tests/test_freebug.c:118` | `static void test_level_clamped(void **state)` |
| `test_level_name` | function | `tests/test_freebug.c:129` | `static void test_level_name(void **state)` |
| `test_push_and_read` | function | `tests/test_freebug.c:21` | `static void test_push_and_read(void **state)` |
| `test_push_loc_file_truncated` | function | `tests/test_freebug.c:214` | `static void test_push_loc_file_truncated(void **state)` |
| `test_push_loc_null_file_and_negative_nums` | function | `tests/test_freebug.c:197` | `static void test_push_loc_null_file_and_negative_nums(void **state)` |
| `test_push_loc_records_location` | function | `tests/test_freebug.c:175` | `static void test_push_loc_records_location(void **state)` |
| `test_reset_reuses_and_no_leak` | function | `tests/test_freebug.c:140` | `static void test_reset_reuses_and_no_leak(void **state)` |
| `test_total_bytes_cap_fails_closed` | function | `tests/test_freebug.c:93` | `static void test_total_bytes_cap_fails_closed(void **state)` |
| `ERR_FILE` | macro | `tests/test_freedom.c:29` | `#define ERR_FILE` |
| `FREEDOM_BIN` | macro | `tests/test_freedom.c:27` | `#define FREEDOM_BIN` |
| `NAV_CSS` | macro | `tests/test_freedom.c:2758` | `#define NAV_CSS` |
| `OUT_FILE` | macro | `tests/test_freedom.c:28` | `#define OUT_FILE` |
| `PIXEL` | macro | `tests/test_freedom.c:509` | `#define PIXEL(yy, xx)` |
| `_DEFAULT_SOURCE` | macro | `tests/test_freedom.c:1` | `#define _DEFAULT_SOURCE` |
| `_POSIX_C_SOURCE` | macro | `tests/test_freedom.c:12` | `#define _POSIX_C_SOURCE` |
| `ballooned` | function | `tests/test_freedom.c:2468` | `* ballooned (body + wrapper re-opened per child) and the LAST wrapper piece  * became the contain...` |
| `band` | function | `tests/test_freedom.c:3756` | `* band (which already recurses into nested containers) owns it. */ static void test_dump_layout_c...` |
| `blend` | function | `tests/test_freedom.c:1101` | `* not some other blend (double-composited or wrong alpha). */ static void test_download_png_group...` |
| `blend` | function | `tests/test_freedom.c:2127` | `* visibly different from either input color or an OVER blend (which would show  * opaque blue). E...` |
| `bottom` | function | `tests/test_freedom.c:3539` | `* at the page bottom (the grey-stripe bug had npositioned pushing it away). */ /* (Each sized float now has a box of...` |
| `cleanup_files` | function | `tests/test_freedom.c:85` | `static void cleanup_files(void)` |
| `count_color_in_row` | function | `tests/test_freedom.c:757` | `static int count_color_in_row(const img_pixels *px, uint32_t y, uint32_t rgb)` |
| `dump_layout_of` | function | `tests/test_freedom.c:2609` | `static void dump_layout_of(const char *html, const char *path, char *out, size_t cap)` |
| `has_box` | function | `tests/test_freedom.c:3187` | `static int has_box(const char *out, double w, double h, double t0, double t1)` |
| `has_box_x` | function | `tests/test_freedom.c:3201` | `static int has_box_x(const char *out, double x0, double w0)` |
| `has_row_x` | function | `tests/test_freedom.c:3214` | `static int has_row_x(const char *out, double x0)` |
| `has_sub_x` | function | `tests/test_freedom.c:3225` | `static int has_sub_x(const char *out, double x0)` |
| `ink_width` | function | `tests/test_freedom.c:1240` | `static double ink_width(const char *html)` |
| `is_pdf_file` | function | `tests/test_freedom.c:65` | `static int is_pdf_file(const char *path)` |
| `is_png_file` | function | `tests/test_freedom.c:75` | `static int is_png_file(const char *path)` |
| `it` | function | `tests/test_freedom.c:2707` | `* the clip does not hide it (slashdot with JS on, tanda 53). */ static void test_dump_layout_rail...` |
| `layout_of` | function | `tests/test_freedom.c:3173` | `static void layout_of(const char *html, const char *path, char *out, size_t cap)` |
| `lost` | function | `tests/test_freedom.c:356` | `* lost (every code sample on animate.css lost its leading characters). */ static void test_pre_le...` |
| `main` | function | `tests/test_freedom.c:4611` | `int main(void)` |
| `markup` | function | `tests/test_freedom.c:2257` | `* against an unrotated control render of the identical markup (a 50-char-wide box  * at x:[24,975...` |
| `markup` | function | `tests/test_freedom.c:2316` | `* unscaled control render of the identical markup (box y:[24,49] at x=500,  * center y~36.5): y=2...` |
| `nav_layout_of` | function | `tests/test_freedom.c:2745` | `static void nav_layout_of(const char *html, const char *path, char *out, size_t cap)` |
| `png_leftmost_ink` | function | `tests/test_freedom.c:340` | `static int png_leftmost_ink(const img_pixels *px, uint32_t y0, uint32_t y1, uint32_t *row)` |
| `read_file_all` | function | `tests/test_freedom.c:91` | `static uint8_t *read_file_all(const char *path, size_t *out_len)` |
| `render_html_pixels` | function | `tests/test_freedom.c:730` | `static int render_html_pixels(const char *html, img_pixels *out)` |
| `rows` | function | `tests/test_freedom.c:1602` | `* rows (the bug) made it several times taller. */ assert_true(px.height < 60);` |
| `run_freedom` | function | `tests/test_freedom.c:31` | `static int run_freedom(const char *arg, char *out, size_t out_size, int *exit_status)` |
| `run_freedom_raw` | function | `tests/test_freedom.c:53` | `static int run_freedom_raw(const char *args, int *exit_status)` |
| `test_absolute_font_size_lands_exact` | function | `tests/test_freedom.c:1287` | `static void test_absolute_font_size_lands_exact(void **state)` |
| `test_absolute_span_honours_right_bottom` | function | `tests/test_freedom.c:1399` | `static void test_absolute_span_honours_right_bottom(void **state)` |
| `test_author_can_unbold_a_heading` | function | `tests/test_freedom.c:1380` | `static void test_author_can_unbold_a_heading(void **state)` |
| `test_author_font_size_on_heading_replaces_ua_scale` | function | `tests/test_freedom.c:1305` | `static void test_author_font_size_on_heading_replaces_ua_scale(void **state)` |
| `test_download_pdf_local` | function | `tests/test_freedom.c:278` | `static void test_download_pdf_local(void **state)` |
| `test_download_pdf_requires_path` | function | `tests/test_freedom.c:304` | `static void test_download_pdf_requires_path(void **state)` |
| `test_download_png_absolute_shrinks_and_anchors_right` | function | `tests/test_freedom.c:1166` | `static void test_download_png_absolute_shrinks_and_anchors_right(void **state)` |
| `test_download_png_background_clip_content_and_padding_box` | function | `tests/test_freedom.c:480` | `static void test_download_png_background_clip_content_and_padding_box(void **state)` |
| `test_download_png_broken_image_keeps_row_order` | function | `tests/test_freedom.c:1722` | `static void test_download_png_broken_image_keeps_row_order(void **state)` |
| `test_download_png_degenerate_transform_paints_rest` | function | `tests/test_freedom.c:1002` | `static void test_download_png_degenerate_transform_paints_rest(void **state)` |
| `test_download_png_flex_container_paints_one_band` | function | `tests/test_freedom.c:4231` | `static void test_download_png_flex_container_paints_one_band(void **state)` |
| `test_download_png_gradient_box_text_keeps_gradient` | function | `tests/test_freedom.c:4206` | `static void test_download_png_gradient_box_text_keeps_gradient(void **state)` |
| `test_download_png_images_local` | function | `tests/test_freedom.c:819` | `static void test_download_png_images_local(void **state)` |
| `test_download_png_inline_block_flows_in_line` | function | `tests/test_freedom.c:1548` | `static void test_download_png_inline_block_flows_in_line(void **state)` |
| `test_download_png_inline_block_shrinks_and_centers` | function | `tests/test_freedom.c:4251` | `static void test_download_png_inline_block_shrinks_and_centers(void **state)` |
| `test_download_png_inline_replaced_share_row` | function | `tests/test_freedom.c:1662` | `static void test_download_png_inline_replaced_share_row(void **state)` |
| `test_download_png_inline_svg_path_and_drops_image` | function | `tests/test_freedom.c:4295` | `static void test_download_png_inline_svg_path_and_drops_image(void **state)` |
| `test_download_png_line_height_zero_does_not_shrink_line` | function | `tests/test_freedom.c:1996` | `static void test_download_png_line_height_zero_does_not_shrink_line(void **state)` |
| `test_download_png_local` | function | `tests/test_freedom.c:313` | `static void test_download_png_local(void **state)` |
| `test_download_png_negative_zindex_paints_behind_inflow` | function | `tests/test_freedom.c:896` | `static void test_download_png_negative_zindex_paints_behind_inflow(void **state)` |
| `test_download_png_nested_flex_lays_out_on_one_row` | function | `tests/test_freedom.c:1469` | `static void test_download_png_nested_flex_lays_out_on_one_row(void **state)` |
| `test_download_png_overflow_cell_clip_not_shifted` | function | `tests/test_freedom.c:953` | `static void test_download_png_overflow_cell_clip_not_shifted(void **state)` |
| `test_download_png_overflow_clips_at_padding_box` | function | `tests/test_freedom.c:439` | `static void test_download_png_overflow_clips_at_padding_box(void **state)` |
| `test_download_png_positioned_overflow_clips_own_content` | function | `tests/test_freedom.c:1053` | `static void test_download_png_positioned_overflow_clips_own_content(void **state)` |
| `test_download_png_replaced_pct_width` | function | `tests/test_freedom.c:1774` | `static void test_download_png_replaced_pct_width(void **state)` |
| `test_download_png_requires_path` | function | `tests/test_freedom.c:880` | `static void test_download_png_requires_path(void **state)` |
| `test_download_png_svg_in_button_stays_in_its_box` | function | `tests/test_freedom.c:401` | `static void test_download_png_svg_in_button_stays_in_its_box(void **state)` |
| `test_download_png_text_color_alpha_blends` | function | `tests/test_freedom.c:4528` | `static void test_download_png_text_color_alpha_blends(void **state)` |
| `test_download_png_webfont_shapes` | function | `tests/test_freedom.c:1874` | `static void test_download_png_webfont_shapes(void **state)` |
| `test_dump_console_shows_output_and_error` | function | `tests/test_freedom.c:2375` | `static void test_dump_console_shows_output_and_error(void **state)` |
| `test_dump_dom_prints_render_tree` | function | `tests/test_freedom.c:2435` | `static void test_dump_dom_prints_render_tree(void **state)` |
| `test_dump_layout_band_flushes_line_before_clear` | function | `tests/test_freedom.c:3825` | `static void test_dump_layout_band_flushes_line_before_clear(void **state)` |
| `test_dump_layout_bounded_wrapper_around_lone_right_float` | function | `tests/test_freedom.c:3270` | `static void test_dump_layout_bounded_wrapper_around_lone_right_float(void **state)` |
| `test_dump_layout_br_after_block_is_a_line` | function | `tests/test_freedom.c:4459` | `static void test_dump_layout_br_after_block_is_a_line(void **state)` |
| `test_dump_layout_deferred_float_column_shrinks_to_content` | function | `tests/test_freedom.c:3015` | `static void test_dump_layout_deferred_float_column_shrinks_to_content(void **state)` |
| `test_dump_layout_fixed_header_float_navs` | function | `tests/test_freedom.c:2810` | `static void test_dump_layout_fixed_header_float_navs(void **state)` |
| `test_dump_layout_flex_auto_margin_push_right` | function | `tests/test_freedom.c:3865` | `static void test_dump_layout_flex_auto_margin_push_right(void **state)` |
| `test_dump_layout_flex_definite_height_centres_item` | function | `tests/test_freedom.c:4504` | `static void test_dump_layout_flex_definite_height_centres_item(void **state)` |
| `test_dump_layout_flex_item_contains_block_margins` | function | `tests/test_freedom.c:4479` | `static void test_dump_layout_flex_item_contains_block_margins(void **state)` |
| `test_dump_layout_flex_item_is_wrapper_around_nested_container` | function | `tests/test_freedom.c:3935` | `static void test_dump_layout_flex_item_is_wrapper_around_nested_container(void **state)` |
| `test_dump_layout_flex_item_negative_margin_widens_sibling` | function | `tests/test_freedom.c:3905` | `static void test_dump_layout_flex_item_negative_margin_widens_sibling(void **state)` |
| `test_dump_layout_flex_item_sibling_boxes` | function | `tests/test_freedom.c:2858` | `static void test_dump_layout_flex_item_sibling_boxes(void **state)` |
| `test_dump_layout_float_band_keeps_wrapper_width` | function | `tests/test_freedom.c:3054` | `static void test_dump_layout_float_band_keeps_wrapper_width(void **state)` |
| `test_dump_layout_float_counts_icon_atom` | function | `tests/test_freedom.c:2838` | `static void test_dump_layout_float_counts_icon_atom(void **state)` |
| `test_dump_layout_float_pct_widths_resolve_once` | function | `tests/test_freedom.c:3137` | `static void test_dump_layout_float_pct_widths_resolve_once(void **state)` |
| `test_dump_layout_inline_abs_static_position_on_line` | function | `tests/test_freedom.c:3254` | `static void test_dump_layout_inline_abs_static_position_on_line(void **state)` |
| `test_dump_layout_inline_box_second_run_stays` | function | `tests/test_freedom.c:3727` | `static void test_dump_layout_inline_box_second_run_stays(void **state)` |
| `test_dump_layout_inline_input_shares_line` | function | `tests/test_freedom.c:4378` | `static void test_dump_layout_inline_input_shares_line(void **state)` |
| `test_dump_layout_line_opening_image_is_inline` | function | `tests/test_freedom.c:3799` | `static void test_dump_layout_line_opening_image_is_inline(void **state)` |
| `test_dump_layout_margin_before_container_in_wrapper` | function | `tests/test_freedom.c:2678` | `static void test_dump_layout_margin_before_container_in_wrapper(void **state)` |
| `test_dump_layout_nested_column_takes_max` | function | `tests/test_freedom.c:3968` | `static void test_dump_layout_nested_column_takes_max(void **state)` |
| `test_dump_layout_nested_padded_item_opens_once` | function | `tests/test_freedom.c:3093` | `static void test_dump_layout_nested_padded_item_opens_once(void **state)` |
| `test_dump_layout_oof_label_does_not_widen_nested_container` | function | `tests/test_freedom.c:4424` | `static void test_dump_layout_oof_label_does_not_widen_nested_container(void **state)` |
| `test_dump_layout_oof_subtree_real_layout` | function | `tests/test_freedom.c:2537` | `static void test_dump_layout_oof_subtree_real_layout(void **state)` |
| `test_dump_layout_pulled_rail_single_margin` | function | `tests/test_freedom.c:3559` | `static void test_dump_layout_pulled_rail_single_margin(void **state)` |
| `test_dump_layout_relative_offset_moves_content` | function | `tests/test_freedom.c:3237` | `static void test_dump_layout_relative_offset_moves_content(void **state)` |
| `test_dump_layout_root_box_survives_replaced_run` | function | `tests/test_freedom.c:3466` | `static void test_dump_layout_root_box_survives_replaced_run(void **state)` |
| `test_dump_layout_row_nested_in_column` | function | `tests/test_freedom.c:3676` | `static void test_dump_layout_row_nested_in_column(void **state)` |
| `test_dump_layout_shrink_pill_nested_container` | function | `tests/test_freedom.c:4341` | `static void test_dump_layout_shrink_pill_nested_container(void **state)` |
| `test_dump_layout_sticky_footer` | function | `tests/test_freedom.c:3431` | `static void test_dump_layout_sticky_footer(void **state)` |
| `test_dump_layout_table_cells_do_not_reopen_wrappers` | function | `tests/test_freedom.c:2653` | `static void test_dump_layout_table_cells_do_not_reopen_wrappers(void **state)` |
| `test_dump_layout_total_h_covers_overflowing_content` | function | `tests/test_freedom.c:2581` | `static void test_dump_layout_total_h_covers_overflowing_content(void **state)` |
| `test_dump_layout_two_auto_floats_shrink_to_fit` | function | `tests/test_freedom.c:2976` | `static void test_dump_layout_two_auto_floats_shrink_to_fit(void **state)` |
| `test_dump_layout_ua_margin_scales_with_font_size` | function | `tests/test_freedom.c:4565` | `static void test_dump_layout_ua_margin_scales_with_font_size(void **state)` |
| `test_dump_timings_prints_stages` | function | `tests/test_freedom.c:4311` | `static void test_dump_timings_prints_stages(void **state)` |
| `test_grid_item_nested_box_keeps_padding` | function | `tests/test_freedom.c:619` | `static void test_grid_item_nested_box_keeps_padding(void **state)` |
| `test_heading_colour_matches_body_text` | function | `tests/test_freedom.c:1325` | `static void test_heading_colour_matches_body_text(void **state)` |
| `test_headless_intersection_observer_reveals_visible_only` | function | `tests/test_freedom.c:190` | `static void test_headless_intersection_observer_reveals_visible_only(void **state)` |
| `test_headless_js_measures_real_geometry` | function | `tests/test_freedom.c:162` | `static void test_headless_js_measures_real_geometry(void **state)` |
| `test_headless_timer_navigation_followed` | function | `tests/test_freedom.c:219` | `static void test_headless_timer_navigation_followed(void **state)` |
| `test_help` | function | `tests/test_freedom.c:108` | `static void test_help(void **state)` |
| `test_inline_box_paints_padding_around_text` | function | `tests/test_freedom.c:794` | `static void test_inline_box_paints_padding_around_text(void **state)` |
| `test_inline_horizontal_padding_spaces_neighbours` | function | `tests/test_freedom.c:770` | `static void test_inline_horizontal_padding_spaces_neighbours(void **state)` |
| `test_inline_run_boundary_collapses_runs_of_space` | function | `tests/test_freedom.c:1642` | `static void test_inline_run_boundary_collapses_runs_of_space(void **state)` |
| `test_inline_run_boundary_does_not_invent_space` | function | `tests/test_freedom.c:1621` | `static void test_inline_run_boundary_does_not_invent_space(void **state)` |
| `test_line_height_leading_is_split_above_and_below` | function | `tests/test_freedom.c:688` | `static void test_line_height_leading_is_split_above_and_below(void **state)` |
| `test_local_form_renders_inputs` | function | `tests/test_freedom.c:242` | `static void test_local_form_renders_inputs(void **state)` |
| `test_local_html` | function | `tests/test_freedom.c:136` | `static void test_local_html(void **state)` |
| `test_missing_file` | function | `tests/test_freedom.c:268` | `static void test_missing_file(void **state)` |
| `test_no_args` | function | `tests/test_freedom.c:126` | `static void test_no_args(void **state)` |
| `test_no_dump_console_without_flag` | function | `tests/test_freedom.c:2410` | `static void test_no_dump_console_without_flag(void **state)` |
| `test_png_leading_inline_block_shares_line` | function | `tests/test_freedom.c:4186` | `static void test_png_leading_inline_block_shares_line(void **state)` |
| `test_rejects_http_url` | function | `tests/test_freedom.c:4018` | `static void test_rejects_http_url(void **state)` |
| `test_version` | function | `tests/test_freedom.c:117` | `static void test_version(void **state)` |
| `wf_test_host_font` | function | `tests/test_freedom.c:1853` | `static uint8_t *wf_test_host_font(const char *name, size_t *out_n)` |
| `white` | function | `tests/test_freedom.c:4080` | `* and not white (the old behaviour where only text rows got background fills). */ static void tes...` |
| `main` | function | `tests/test_group_index.c:50` | `int main(void)` |
| `test_empty_input` | function | `tests/test_group_index.c:24` | `static void test_empty_input(void **state)` |
| `test_groups_stable_and_excludes_out_of_range` | function | `tests/test_group_index.c:10` | `static void test_groups_stable_and_excludes_out_of_range(void **state)` |
| `test_invalid_arguments` | function | `tests/test_group_index.c:40` | `static void test_invalid_arguments(void **state)` |
| `test_no_keys` | function | `tests/test_group_index.c:31` | `static void test_no_keys(void **state)` |
| `fill_ts` | function | `tests/test_hls.c:219` | `static void fill_ts(unsigned char *b, size_t off, size_t packets)` |
| `main` | function | `tests/test_hls.c:337` | `int main(void)` |
| `mirror_pl` | function | `tests/test_hls.c:293` | `static hls_playlist *mirror_pl(void)` |
| `test_empty_m3u8_is_ok` | function | `tests/test_hls.c:22` | `static void test_empty_m3u8_is_ok(void **state)` |
| `test_handles_windows_line_endings` | function | `tests/test_hls.c:209` | `static void test_handles_windows_line_endings(void **state)` |
| `test_mirror_rejects_bad_inputs` | function | `tests/test_hls.c:321` | `static void test_mirror_rejects_bad_inputs(void **state)` |
| `test_mirror_uses_declared_sibling_hosts` | function | `tests/test_hls.c:307` | `static void test_mirror_uses_declared_sibling_hosts(void **state)` |
| `test_multi_variant_collects_all` | function | `tests/test_hls.c:114` | `static void test_multi_variant_collects_all(void **state)` |
| `test_multiple_segments` | function | `tests/test_hls.c:46` | `static void test_multiple_segments(void **state)` |
| `test_not_m3u8_returns_parse_error` | function | `tests/test_hls.c:15` | `static void test_not_m3u8_returns_parse_error(void **state)` |
| `test_resolve_url_absolute_passthrough` | function | `tests/test_hls.c:180` | `static void test_resolve_url_absolute_passthrough(void **state)` |
| `test_resolve_url_deep_relative` | function | `tests/test_hls.c:200` | `static void test_resolve_url_deep_relative(void **state)` |
| `test_resolve_url_relative` | function | `tests/test_hls.c:190` | `static void test_resolve_url_relative(void **state)` |
| `test_segment_error_status_rejected` | function | `tests/test_hls.c:226` | `static void test_segment_error_status_rejected(void **state)` |
| `test_segment_single_packet_and_bmff` | function | `tests/test_hls.c:259` | `static void test_segment_single_packet_and_bmff(void **state)` |
| `test_segment_text_body_rejected` | function | `tests/test_hls.c:237` | `static void test_segment_text_body_rejected(void **state)` |
| `test_segment_ts_behind_fake_png` | function | `tests/test_hls.c:249` | `static void test_segment_ts_behind_fake_png(void **state)` |
| `test_select_variant_empty_returns_error` | function | `tests/test_hls.c:170` | `static void test_select_variant_empty_returns_error(void **state)` |
| `test_select_variant_highest_bandwidth_no_limit` | function | `tests/test_hls.c:135` | `static void test_select_variant_highest_bandwidth_no_limit(void **state)` |
| `test_select_variant_respects_max_dimensions` | function | `tests/test_hls.c:152` | `static void test_select_variant_respects_max_dimensions(void **state)` |
| `test_single_segment` | function | `tests/test_hls.c:31` | `static void test_single_segment(void **state)` |
| `test_target_duration_is_parsed` | function | `tests/test_hls.c:68` | `static void test_target_duration_is_parsed(void **state)` |
| `test_unterminated_tag_stays_in_bounds` | function | `tests/test_hls.c:273` | `static void test_unterminated_tag_stays_in_bounds(void **state)` |
| `test_variant_playlist_collects_variants` | function | `tests/test_hls.c:97` | `static void test_variant_playlist_collects_variants(void **state)` |
| `test_variant_playlist_detected` | function | `tests/test_hls.c:83` | `static void test_variant_playlist_detected(void **state)` |
| `_DEFAULT_SOURCE` | macro | `tests/test_host_conf.c:6` | `#define _DEFAULT_SOURCE` |
| `main` | function | `tests/test_host_conf.c:101` | `int main(void)` |
| `make_dir` | function | `tests/test_host_conf.c:29` | `static void make_dir(char *buf, size_t cap)` |
| `test_allowlist_reads_named_file` | function | `tests/test_host_conf.c:70` | `static void test_allowlist_reads_named_file(void **state)` |
| `test_filter_is_cumulative_and_allow_wins` | function | `tests/test_host_conf.c:50` | `static void test_filter_is_cumulative_and_allow_wins(void **state)` |
| `test_missing_files_fail_open` | function | `tests/test_host_conf.c:88` | `static void test_missing_files_fail_open(void **state)` |
| `test_search_order_and_dedup` | function | `tests/test_host_conf.c:34` | `static void test_search_order_and_dedup(void **state)` |
| `write_file` | function | `tests/test_host_conf.c:20` | `static void write_file(const char *dir, const char *name, const char *text)` |
| `main` | function | `tests/test_hostblock.c:297` | `int main(void)` |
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

Next: [SYMBOLS_p16.md](SYMBOLS_p16.md)
