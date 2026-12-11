# Subsystem: tests (page 9 of 11)
Previous: [KB_tests_p8.md](KB_tests_p8.md)

## tests/test_render_policy.c
- Doc: test_image_allow_data_url: A data: URI embeds its bytes inline: no socket opens, so it skips the...
- Layer: testing
- Language: c
- Symbols:
  - `test_caps_safe_is_all_off` (function, line 18) `static void test_caps_safe_is_all_off(void **state)`
  - `test_caps_zero_value_is_safe` (function, line 26) `static void test_caps_zero_value_is_safe(void **state)`
  - `test_tracking_pixel_tiny` (function, line 37) `static void test_tracking_pixel_tiny(void **state)`
  - `test_tracking_pixel_zero_area` (function, line 45) `static void test_tracking_pixel_zero_area(void **state)`
  - `test_tracking_pixel_normal` (function, line 52) `static void test_tracking_pixel_normal(void **state)`
  - `test_tracking_pixel_unknown` (function, line 62) `static void test_tracking_pixel_unknown(void **state)`
  - `test_image_disabled_by_default` (function, line 72) `static void test_image_disabled_by_default(void **state)`
  - `caps_images_on` (function, line 90) `static rdp_caps caps_images_on(void)`
  - `test_image_allow_same_site` (function, line 96) `static void test_image_allow_same_site(void **state)`
  - `test_image_allow_cross_site_when_enabled` (function, line 108) `static void test_image_allow_cross_site_when_enabled(void **state)`
  - `test_image_block_tracker` (function, line 119) `static void test_image_block_tracker(void **state)`
  - `test_image_block_scheme` (function, line 134) `static void test_image_block_scheme(void **state)`
  - `test_image_block_invalid` (function, line 142) `static void test_image_block_invalid(void **state)`
  - `test_image_allow_data_url` (function, line 164) `static void test_image_allow_data_url(void **state)`
  - `test_image_data_url_disabled_by_default` (function, line 183) `static void test_image_data_url_disabled_by_default(void **state)`
  - `test_image_data_url_malformed_is_invalid` (function, line 191) `static void test_image_data_url_malformed_is_invalid(void **state)`
  - `test_image_disabled_precedence` (function, line 209) `static void test_image_disabled_precedence(void **state)`
  - `test_img_reason_total_and_stable` (function, line 219) `static void test_img_reason_total_and_stable(void **state)`
  - `test_images_warning_present` (function, line 234) `static void test_images_warning_present(void **state)`
  - `main` (function, line 243) `int main(void)`
  - `consulted` (function, line 76) `* is not even consulted (a bogus URL still yields BLOCK_DISABLED). */ assert_int_equal( rdp_image_decision(off...`
- Depends on: `include/render_policy.h`

## tests/test_renderer.c
- Doc: test_render_binary_does_not_crash_parent: (void)state; rd_result r...
- Layer: testing
- Language: c
- Symbols:
  - `test_render_basic` (function, line 27) `static void test_render_basic(void **state)`
  - `test_render_strips_script` (function, line 39) `static void test_render_strips_script(void **state)`
  - `test_render_null_args` (function, line 48) `static void test_render_null_args(void **state)`
  - `test_render_too_large` (function, line 55) `static void test_render_too_large(void **state)`
  - `test_render_binary_does_not_crash_parent` (function, line 63) `static void test_render_binary_does_not_crash_parent(void **state)`
  - `test_render_multiple_independent` (function, line 74) `static void test_render_multiple_independent(void **state)`
  - `test_result_free_null_and_double` (function, line 84) `static void test_result_free_null_and_double(void **state)`
  - `main` (function, line 93) `int main(void)`
- Depends on: `include/renderer.h`

## tests/test_request_policy.c
- Doc: test_site_of_psl: } static void test_site_of_multi_suffix(void **state) { (void)state; char...
- Layer: testing
- Language: c
- Symbols:
  - `test_host_of_basic` (function, line 19) `static void test_host_of_basic(void **state)`
  - `test_host_of_invalid` (function, line 30) `static void test_host_of_invalid(void **state)`
  - `test_host_of_overflow` (function, line 38) `static void test_host_of_overflow(void **state)`
  - `test_site_of` (function, line 46) `static void test_site_of(void **state)`
  - `test_site_of_multi_suffix` (function, line 59) `static void test_site_of_multi_suffix(void **state)`
  - `test_site_of_psl` (function, line 71) `static void test_site_of_psl(void **state)`
  - `test_same_site` (function, line 92) `static void test_same_site(void **state)`
  - `test_evaluate_allow_same_site` (function, line 106) `static void test_evaluate_allow_same_site(void **state)`
  - `test_evaluate_block_third_party` (function, line 113) `static void test_evaluate_block_third_party(void **state)`
  - `test_evaluate_block_scheme` (function, line 121) `static void test_evaluate_block_scheme(void **state)`
  - `test_evaluate_block_invalid` (function, line 129) `static void test_evaluate_block_invalid(void **state)`
  - `test_hdr_keeps_application_headers` (function, line 142) `static void test_hdr_keeps_application_headers(void **state)`
  - `test_hdr_drops_forbidden_and_identity` (function, line 157) `static void test_hdr_drops_forbidden_and_identity(void **state)`
  - `test_hdr_rejects_malformed` (function, line 171) `static void test_hdr_rejects_malformed(void **state)`
  - `test_hdr_first_duplicate_wins` (function, line 184) `static void test_hdr_first_duplicate_wins(void **state)`
  - `test_hdr_caps_and_args` (function, line 191) `static void test_hdr_caps_and_args(void **state)`
  - `main` (function, line 212) `int main(void)`
- Depends on: `include/request_policy.h`

## tests/test_scroll_req.c
- Doc: test_scroll_req -- spec/scroll_req.md (tanda 104).
- Layer: testing
- Language: c
- Symbols:
  - `view` (function, line 12) `static srq_view view(double scroll, double max, double h)`
  - `test_to_and_by_clamped` (function, line 16) `static void test_to_and_by_clamped(void **state)`
  - `test_element_blocks` (function, line 37) `static void test_element_blocks(void **state)`
  - `test_element_nearest` (function, line 53) `static void test_element_nearest(void **state)`
  - `test_padding_and_margin` (function, line 71) `static void test_padding_and_margin(void **state)`
  - `test_target_rejects` (function, line 100) `static void test_target_rejects(void **state)`
  - `test_encode_decode_roundtrip` (function, line 125) `static void test_encode_decode_roundtrip(void **state)`
  - `test_decode_rejects` (function, line 152) `static void test_decode_rejects(void **state)`
  - `test_smooth` (function, line 176) `static void test_smooth(void **state)`
  - `main` (function, line 188) `int main(void)`
- Depends on: `include/scroll_req.h`

## tests/test_secure_fetch.c
- Doc: drop_srv: A loopback TLS server that takes each request and drops the connection without...
- Layer: testing
- Language: c
- Symbols:
  - `drop_srv` (struct, line 783)
  - `test_default_groups_offer_p384` (function, line 47) `static void test_default_groups_offer_p384(void **state)`
  - `test_config_blend_fields_default_null` (function, line 53) `static void test_config_blend_fields_default_null(void **state)`
  - `test_user_agent_default_when_unset` (function, line 67) `static void test_user_agent_default_when_unset(void **state)`
  - `test_user_agent_uses_override` (function, line 73) `static void test_user_agent_uses_override(void **state)`
  - `test_url_rejects_null` (function, line 94) `static void test_url_rejects_null(void **state)`
  - `test_url_rejects_plain_http` (function, line 99) `static void test_url_rejects_plain_http(void **state)`
  - `test_url_rejects_dangerous_schemes` (function, line 104) `static void test_url_rejects_dangerous_schemes(void **state)`
  - `test_url_accepts_https` (function, line 114) `static void test_url_accepts_https(void **state)`
  - `test_tls_rejects_12` (function, line 122) `static void test_tls_rejects_12(void **state)`
  - `test_tls_rejects_older_and_garbage` (function, line 127) `static void test_tls_rejects_older_and_garbage(void **state)`
  - `test_tls_accepts_13` (function, line 136) `static void test_tls_accepts_13(void **state)`
  - `test_group_rejects_classical` (function, line 143) `static void test_group_rejects_classical(void **state)`
  - `test_group_rejects_pure_pq` (function, line 150) `static void test_group_rejects_pure_pq(void **state)`
  - `test_group_accepts_hybrid` (function, line 157) `static void test_group_accepts_hybrid(void **state)`
  - `test_chain_strict_rejects_classical` (function, line 166) `static void test_chain_strict_rejects_classical(void **state)`
  - `test_chain_strict_accepts_pq` (function, line 175) `static void test_chain_strict_accepts_pq(void **state)`
  - `test_chain_hybrid_allows_classical` (function, line 183) `static void test_chain_hybrid_allows_classical(void **state)`
  - `test_chain_rejects_sha1_in_any_policy` (function, line 191) `static void test_chain_rejects_sha1_in_any_policy(void **state)`
  - `test_chain_permissive_allows_weak_certs` (function, line 200) `static void test_chain_permissive_allows_weak_certs(void **state)`
  - `test_chain_rejects_weak_rsa` (function, line 213) `static void test_chain_rejects_weak_rsa(void **state)`
  - `test_chain_rejects_null` (function, line 221) `static void test_chain_rejects_null(void **state)`
  - `test_enforce_all_good_hybrid` (function, line 235) `static void test_enforce_all_good_hybrid(void **state)`
  - `test_enforce_checks_version_first` (function, line 241) `static void test_enforce_checks_version_first(void **state)`
  - `test_enforce_checks_group_after_version` (function, line 250) `static void test_enforce_checks_group_after_version(void **state)`
  - `test_enforce_fails_closed_on_null_chain` (function, line 258) `static void test_enforce_fails_closed_on_null_chain(void **state)`
  - `test_enforce_strict_requires_pq_chain` (function, line 265) `static void test_enforce_strict_requires_pq_chain(void **state)`
  - `test_enforce_allow_classical_ke` (function, line 278) `static void test_enforce_allow_classical_ke(void **state)`
  - `test_enforce_allowlisted_insecure` (function, line 297) `static void test_enforce_allowlisted_insecure(void **state)`
  - `test_fallback_ladder_is_shared_and_ordered` (function, line 319) `static void test_fallback_ladder_is_shared_and_ordered(void **state)`
  - `bk_save` (function, line 349) `static void bk_save(void *c, const char *from, const char *to, time_t now)`
  - `bk_load` (function, line 355) `static int bk_load(void *c, const char *from, time_t now, char *out, size_t cap)`
  - `test_rcache_backing_persists_and_serves_after_ram_loss` (function, line 362) `static void test_rcache_backing_persists_and_serves_after_ram_loss(void **state)`
  - `test_rcache_remembers_permanent_redirects` (function, line 380) `static void test_rcache_remembers_permanent_redirects(void **state)`
  - `test_redirect_code_recognizes_3xx` (function, line 399) `static void test_redirect_code_recognizes_3xx(void **state)`
  - `test_redirect_code_rejects_others` (function, line 408) `static void test_redirect_code_rejects_others(void **state)`
  - `test_header_value_reads_named_header` (function, line 419) `static void test_header_value_reads_named_header(void **state)`
  - `test_header_value_rejects_other_empty_and_oversize` (function, line 430) `static void test_header_value_rejects_other_empty_and_oversize(void **state)`
  - `test_location_parses_value` (function, line 443) `static void test_location_parses_value(void **state)`
  - `test_location_is_case_insensitive_and_trims` (function, line 451) `static void test_location_is_case_insensitive_and_trims(void **state)`
  - `test_location_rejects_non_location_and_empty` (function, line 461) `static void test_location_rejects_non_location_and_empty(void **state)`
  - `test_location_rejects_overflow` (function, line 473) `static void test_location_rejects_overflow(void **state)`
  - `test_document_url_after_redirect` (function, line 482) `static void test_document_url_after_redirect(void **state)`
  - `test_resolve_absolute_https` (function, line 503) `static void test_resolve_absolute_https(void **state)`
  - `test_resolve_refuses_http_downgrade` (function, line 511) `static void test_resolve_refuses_http_downgrade(void **state)`
  - `test_resolve_refuses_dangerous_schemes` (function, line 518) `static void test_resolve_refuses_dangerous_schemes(void **state)`
  - `test_resolve_scheme_relative` (function, line 529) `static void test_resolve_scheme_relative(void **state)`
  - `test_resolve_absolute_path` (function, line 537) `static void test_resolve_absolute_path(void **state)`
  - `test_resolve_relative_path` (function, line 549) `static void test_resolve_relative_path(void **state)`
  - `test_resolve_null_args` (function, line 561) `static void test_resolve_null_args(void **state)`
  - `test_response_free_on_zeroed` (function, line 572) `static void test_response_free_on_zeroed(void **state)`
  - `test_response_free_releases_location` (function, line 581) `static void test_response_free_releases_location(void **state)`
  - `test_get_follow_null_args` (function, line 595) `static void test_get_follow_null_args(void **state)`
  - `test_get_null_args` (function, line 604) `static void test_get_null_args(void **state)`
  - `test_post_null_args` (function, line 613) `static void test_post_null_args(void **state)`
  - `test_cookie_line_matches_pure` (function, line 639) `static void test_cookie_line_matches_pure(void **state)`
  - `test_cookie_jar_put_and_header` (function, line 675) `static void test_cookie_jar_put_and_header(void **state)`
  - `test_ws_url_check` (function, line 693) `static void test_ws_url_check(void **state)`
  - `test_ws_open_rejects_before_any_io` (function, line 705) `static void test_ws_open_rejects_before_any_io(void **state)`
  - `drop_ctx` (function, line 789) `static SSL_CTX *drop_ctx(void)`
  - `drop_run` (function, line 809) `static void *drop_run(void *arg)`
  - `test_post_sent_is_not_retried_by_the_ladder` (function, line 829) `static void test_post_sent_is_not_retried_by_the_ladder(void **state)`
  - `main` (function, line 868) `int main(void)`
  - `allowlist` (function, line 334) `* allowlist (spec/browser.md 3c). */ assert_int_equal(sf_fallback_policy(SF_ERR_CANCELLED, SF_POLICY_PQ_HYBRID_KE...`
- Depends on: `include/secure_fetch.h`

## tests/test_settings_page.c
- Doc: Suite for settings_page (spec/settings_page.md).
- Layer: testing
- Language: c
- Symbols:
  - `base_state` (function, line 14) `static void base_state(stp_state *s, idn_config *id)`
  - `render` (function, line 25) `static char *render(const stp_state *s)`
  - `find_input` (function, line 35) `static const char *find_input(const char *page, const char *name, const char *value)`
  - `input_checked` (function, line 42) `static int input_checked(const char *page, const char *name, const char *value)`
  - `test_renders_categories_token_and_state` (function, line 51) `static void test_renders_categories_token_and_state(void **state)`
  - `test_escapes_user_strings` (function, line 99) `static void test_escapes_user_strings(void **state)`
  - `test_render_fails_closed` (function, line 111) `static void test_render_fails_closed(void **state)`
  - `test_parse_needs_token` (function, line 128) `static void test_parse_needs_token(void **state)`
  - `test_parse_full_form` (function, line 148) `static void test_parse_full_form(void **state)`
  - `test_parse_rejects_unknown_values` (function, line 170) `static void test_parse_rejects_unknown_values(void **state)`
  - `test_token_helpers` (function, line 211) `static void test_token_helpers(void **state)`
  - `main` (function, line 231) `int main(void)`
- Depends on: `include/settings_page.h`

## tests/test_sha2.c
- Doc: test_sha2 -- CMocka suite for the pure SHA-1/256/384/512 (FIPS 180-4 vectors).
- Layer: testing
- Language: c
- Symbols:
  - `hex` (function, line 14) `static void hex(const uint8_t *d, size_t n, char *out)`
  - `check` (function, line 18) `static void check(sha_alg a, const char *msg, size_t rep, const char *want)`
  - `test_abc_vectors` (function, line 31) `static void test_abc_vectors(void **state)`
  - `test_empty_and_long` (function, line 39) `static void test_empty_and_long(void **state)`
  - `test_padding_boundaries` (function, line 52) `static void test_padding_boundaries(void **state)`
  - `test_names_and_errors` (function, line 60) `static void test_names_and_errors(void **state)`
  - `main` (function, line 74) `int main(void)`
- Depends on: `include/sha2.h`

## tests/test_sheet_cache.c
- Doc: Suite for sheet_cache (spec/sheet_cache.md).
- Layer: testing
- Language: c
- Symbols:
  - `matcher_log` (struct, line 36)
  - `calls` (type_alias, line 35) `typedef struct matcher_log { int calls;`
  - `p_color` (function, line 21) `static int p_color(const shc_sheet *s)`
  - `key_of` (function, line 25) `static shc_key key_of(const char *text, const css_media *m)`
  - `stats_of` (function, line 30) `static shc_stats stats_of(const shc_cache *c)`
  - `log_match` (function, line 38) `static int log_match(void *ctx, const struct css_sel *sel)`
  - `test_same_key_is_a_hit_and_returns_the_same_sheet` (function, line 45) `static void test_same_key_is_a_hit_and_returns_the_same_sheet(void **state)`
  - `test_one_byte_of_text_changes_the_result` (function, line 66) `static void test_one_byte_of_text_changes_the_result(void **state)`
  - `test_media_inputs_are_part_of_the_key` (function, line 81) `static void test_media_inputs_are_part_of_the_key(void **state)`
  - `test_root_scope_is_part_of_the_key` (function, line 107) `static void test_root_scope_is_part_of_the_key(void **state)`
  - `test_a_hit_replays_the_matcher_and_needs_the_same_answers` (function, line 125) `static void test_a_hit_replays_the_matcher_and_needs_the_same_answers(void **state)`
  - `test_structural_root_selector_is_replayed_too` (function, line 156) `static void test_structural_root_selector_is_replayed_too(void **state)`
  - `test_matcher_presence_is_part_of_the_key` (function, line 176) `static void test_matcher_presence_is_part_of_the_key(void **state)`
  - `test_too_many_matcher_questions_are_never_reused` (function, line 192) `static void test_too_many_matcher_questions_are_never_reused(void **state)`
  - `test_a_bypassed_parse_does_not_evict_the_retained_entry` (function, line 223) `static void test_a_bypassed_parse_does_not_evict_the_retained_entry(void **state)`
  - `test_oversized_text_is_parsed_but_not_retained` (function, line 238) `static void test_oversized_text_is_parsed_but_not_retained(void **state)`
  - `test_a_reference_outlives_replacement_and_the_cache` (function, line 253) `static void test_a_reference_outlives_replacement_and_the_cache(void **state)`
  - `test_no_cache_parses_without_retaining` (function, line 267) `static void test_no_cache_parses_without_retaining(void **state)`
  - `test_fails_closed_on_bad_arguments` (function, line 279) `static void test_fails_closed_on_bad_arguments(void **state)`
  - `main` (function, line 303) `int main(void)`
- Depends on: `include/freedom_config.h`, `include/sheet_cache.h`

## tests/test_shm_slots.c
- Layer: testing
- Language: c
- Symbols:
  - `test_alternates_and_never_paints_a_held_slot` (function, line 8) `static void test_alternates_and_never_paints_a_held_slot(void **state)`
  - `test_release_of_unknown_or_idle_slot_is_ignored` (function, line 23) `static void test_release_of_unknown_or_idle_slot_is_ignored(void **state)`
  - `test_repaint_before_commit_reuses_the_same_free_slot` (function, line 34) `static void test_repaint_before_commit_reuses_the_same_free_slot(void **state)`
  - `main` (function, line 42) `int main(void)`
- Depends on: `include/shm_slots.h`

## tests/test_site_panel.c
- Doc: Suite for site_panel (spec/site_panel.md).
- Layer: testing
- Language: c
- Symbols:
  - `pq_facts` (function, line 11) `static sp_facts pq_facts(void)`
  - `row` (function, line 23) `static const sp_row *row(const sp_panel *p, const char *label)`
  - `test_rejects_null` (function, line 29) `static void test_rejects_null(void **state)`
  - `test_pq_page` (function, line 37) `static void test_pq_page(void **state)`
  - `test_trusted_site_offers_nothing` (function, line 59) `static void test_trusted_site_offers_nothing(void **state)`
  - `test_unlistable_host_offers_nothing` (function, line 73) `static void test_unlistable_host_offers_nothing(void **state)`
  - `test_unknown_never_claims_pq` (function, line 84) `static void test_unknown_never_claims_pq(void **state)`
  - `test_classical_weak_unverified` (function, line 96) `static void test_classical_weak_unverified(void **state)`
  - `test_local_and_internal` (function, line 124) `static void test_local_and_internal(void **state)`
  - `test_insecure_http` (function, line 146) `static void test_insecure_http(void **state)`
  - `test_hostile_host_sanitized` (function, line 160) `static void test_hostile_host_sanitized(void **state)`
  - `test_layout_fits_and_hits` (function, line 185) `static void test_layout_fits_and_hits(void **state)`
  - `main` (function, line 218) `int main(void)`

## tests/test_smooth_scroll.c
- Doc: Tests for smooth_scroll (spec/smooth_scroll.md).
- Layer: testing
- Language: c
- Symbols:
  - `test_ease_out_curve` (function, line 11) `static void test_ease_out_curve(void **state)`
  - `test_retarget_accumulates_and_is_continuous` (function, line 27) `static void test_retarget_accumulates_and_is_continuous(void **state)`
  - `test_upward_monotone_no_overshoot` (function, line 40) `static void test_upward_monotone_no_overshoot(void **state)`
  - `test_zero_duration_and_same_target_jump` (function, line 54) `static void test_zero_duration_and_same_target_jump(void **state)`
  - `test_clock_backwards_and_jump` (function, line 67) `static void test_clock_backwards_and_jump(void **state)`
  - `test_non_finite_inputs_ignored` (function, line 79) `static void test_non_finite_inputs_ignored(void **state)`
  - `main` (function, line 99) `int main(void)`
- Depends on: `include/smooth_scroll.h`

## tests/test_style_set.c
- Doc: test_earlier_duplicate_dropped: #include <stdint.h> #include <stdlib.h> #include <string.h>...
- Layer: testing
- Language: c
- Symbols:
  - `run` (function, line 11) `static size_t run(const char *const *t, size_t n, unsigned char *keep)`
  - `test_earlier_duplicate_dropped` (function, line 18) `static void test_earlier_duplicate_dropped(void **state)`
  - `test_layer_text_kept` (function, line 29) `static void test_layer_text_kept(void **state)`
  - `test_near_duplicates_and_edges` (function, line 39) `static void test_near_duplicates_and_edges(void **state)`
  - `test_many_copies` (function, line 55) `static void test_many_copies(void **state)`
  - `main` (function, line 70) `int main(void)`
- Depends on: `include/style_set.h`

## tests/test_subreq_batch.c
- Doc: subreq_batch (spec/subreq_async.md): parallelism, issue order, refusals, reuse.
- Layer: testing
- Language: c
- Symbols:
  - `slow_run` (function, line 19) `static int slow_run(void *ctx, const sqb_req *rq, sqb_res *out)`
  - `mk` (function, line 31) `static sqb_req mk(const char *u)`
  - `test_results_in_issue_order_and_overlap` (function, line 33) `static void test_results_in_issue_order_and_overlap(void **st)`
  - `test_thread_limit_is_respected` (function, line 51) `static void test_thread_limit_is_respected(void **st)`
  - `test_refused_and_failed_keep_their_slot` (function, line 61) `static void test_refused_and_failed_keep_their_slot(void **st)`
  - `test_full_batch_refuses_and_reset_reuses` (function, line 76) `static void test_full_batch_refuses_and_reset_reuses(void **st)`
  - `test_null_args_fail_closed` (function, line 90) `static void test_null_args_fail_closed(void **st)`
  - `varied_run` (function, line 101) `static int varied_run(void *ctx, const sqb_req *rq, sqb_res *out)`
  - `test_wait_ready_delivers_finished_out_of_issue_order` (function, line 113) `static void test_wait_ready_delivers_finished_out_of_issue_order(void **st)`
  - `count_free` (function, line 147) `static void count_free(void *c)`
  - `test_abandon_and_free_never_wait` (function, line 151) `static void test_abandon_and_free_never_wait(void **st)`
  - `main` (function, line 178) `int main(void)`
  - `_GNU_SOURCE` (macro, line 2) `#define _GNU_SOURCE`
- Depends on: `include/subreq_batch.h`

## tests/test_svg_raster.c
- Doc: tests/test_svg_raster.c -- CMocka suite for SVG-as-image rasterization (sr_). spec/svg_raster.md...
- Layer: testing
- Language: c
- Symbols:
  - `raster` (function, line 14) `static img_status raster(const char *s, img_pixels *px)`
  - `pixel` (function, line 18) `static uint32_t pixel(const img_pixels *px, uint32_t x, uint32_t y)`
  - `test_sniff` (function, line 24) `static void test_sniff(void **state)`
  - `test_rect_fills_red` (function, line 42) `static void test_rect_fills_red(void **state)`
  - `test_viewbox_sets_size_and_transparent_bg` (function, line 56) `static void test_viewbox_sets_size_and_transparent_bg(void **state)`
  - `test_large_svg_is_not_oversampled` (function, line 69) `static void test_large_svg_is_not_oversampled(void **state)`
  - `test_huge_scales_down` (function, line 79) `static void test_huge_scales_down(void **state)`
  - `test_garbage_fails_closed` (function, line 89) `static void test_garbage_fails_closed(void **state)`
  - `test_text_is_skipped_not_fatal` (function, line 101) `static void test_text_is_skipped_not_fatal(void **state)`
  - `main` (function, line 111) `int main(void)`
- Depends on: `include/svg_raster.h`

## tests/test_svg_render.c
- Doc: tests/test_svg_render.c — CMocka suite for the pure inline-SVG parser (sv_).
- Layer: testing
- Language: c
- Symbols:
  - `parse` (function, line 26) `static sv_status parse(sv_image *im, const char *s)`
  - `test_null_args` (function, line 30) `static void test_null_args(void **state)`
  - `test_empty_and_garbage_do_not_parse` (function, line 38) `static void test_empty_and_garbage_do_not_parse(void **state)`
  - `test_dimensions_and_viewbox` (function, line 50) `static void test_dimensions_and_viewbox(void **state)`
  - `test_basic_shapes` (function, line 71) `static void test_basic_shapes(void **state)`
  - `test_paint_attributes` (function, line 96) `static void test_paint_attributes(void **state)`
  - `test_group_inheritance_and_transform` (function, line 118) `static void test_group_inheritance_and_transform(void **state)`
  - `test_polygon_points` (function, line 140) `static void test_polygon_points(void **state)`
  - `test_path_commands` (function, line 159) `static void test_path_commands(void **state)`
  - `test_path_arc_reaches_endpoint` (function, line 192) `static void test_path_arc_reaches_endpoint(void **state)`
  - `test_path_arc_compact_flags` (function, line 208) `static void test_path_arc_compact_flags(void **state)`
  - `test_url_bearing_elements_are_dropped` (function, line 224) `static void test_url_bearing_elements_are_dropped(void **state)`
  - `test_bounds_are_enforced` (function, line 248) `static void test_bounds_are_enforced(void **state)`
  - `test_malformed_values_degrade` (function, line 285) `static void test_malformed_values_degrade(void **state)`
  - `test_text_element` (function, line 304) `static void test_text_element(void **state)`
  - `test_fit_uniform_and_centered` (function, line 320) `static void test_fit_uniform_and_centered(void **state)`
  - `test_internal_style_sheet` (function, line 347) `static void test_internal_style_sheet(void)`
  - `test_internal_style_sheet_cmocka` (function, line 377) `static void test_internal_style_sheet_cmocka(void **state)`
  - `main` (function, line 382) `int main(void)`
- Depends on: `include/svg_render.h`


Next: [KB_tests_p10.md](KB_tests_p10.md)
