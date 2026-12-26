# Symbols (page 39 of 41)
Previous: [SYMBOLS_p38.md](SYMBOLS_p38.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `bk_load` | function | `tests/test_secure_fetch.c:358` | `static int bk_load(void *c, const char *from, time_t now, char *out, size_t cap)` |
| `bk_save` | function | `tests/test_secure_fetch.c:352` | `static void bk_save(void *c, const char *from, const char *to, time_t now)` |
| `doc_is` | function | `tests/test_secure_fetch.c:643` | `static void doc_is(const char *url, const char *set, const char *want)` |
| `drop_ctx` | function | `tests/test_secure_fetch.c:793` | `static SSL_CTX *drop_ctx(void)` |
| `drop_run` | function | `tests/test_secure_fetch.c:813` | `static void *drop_run(void *arg)` |
| `drop_srv` | struct | `tests/test_secure_fetch.c:787` | `` |
| `main` | function | `tests/test_secure_fetch.c:872` | `int main(void)` |
| `test_chain_hybrid_allows_classical` | function | `tests/test_secure_fetch.c:186` | `static void test_chain_hybrid_allows_classical(void **state)` |
| `test_chain_permissive_allows_weak_certs` | function | `tests/test_secure_fetch.c:203` | `static void test_chain_permissive_allows_weak_certs(void **state)` |
| `test_chain_rejects_null` | function | `tests/test_secure_fetch.c:224` | `static void test_chain_rejects_null(void **state)` |
| `test_chain_rejects_sha1_in_any_policy` | function | `tests/test_secure_fetch.c:194` | `static void test_chain_rejects_sha1_in_any_policy(void **state)` |
| `test_chain_rejects_weak_rsa` | function | `tests/test_secure_fetch.c:216` | `static void test_chain_rejects_weak_rsa(void **state)` |
| `test_chain_strict_accepts_pq` | function | `tests/test_secure_fetch.c:178` | `static void test_chain_strict_accepts_pq(void **state)` |
| `test_chain_strict_rejects_classical` | function | `tests/test_secure_fetch.c:169` | `static void test_chain_strict_rejects_classical(void **state)` |
| `test_config_blend_fields_default_null` | function | `tests/test_secure_fetch.c:53` | `static void test_config_blend_fields_default_null(void **state)` |
| `test_default_groups_offer_p384` | function | `tests/test_secure_fetch.c:47` | `static void test_default_groups_offer_p384(void **state)` |
| `test_document_cookie_over_the_jar` | function | `tests/test_secure_fetch.c:650` | `static void test_document_cookie_over_the_jar(void **state)` |
| `test_document_url_after_redirect` | function | `tests/test_secure_fetch.c:485` | `static void test_document_url_after_redirect(void **state)` |
| `test_enforce_all_good_hybrid` | function | `tests/test_secure_fetch.c:238` | `static void test_enforce_all_good_hybrid(void **state)` |
| `test_enforce_allow_classical_ke` | function | `tests/test_secure_fetch.c:281` | `static void test_enforce_allow_classical_ke(void **state)` |
| `test_enforce_allowlisted_insecure` | function | `tests/test_secure_fetch.c:300` | `static void test_enforce_allowlisted_insecure(void **state)` |
| `test_enforce_checks_group_after_version` | function | `tests/test_secure_fetch.c:253` | `static void test_enforce_checks_group_after_version(void **state)` |
| `test_enforce_checks_version_first` | function | `tests/test_secure_fetch.c:244` | `static void test_enforce_checks_version_first(void **state)` |
| `test_enforce_fails_closed_on_null_chain` | function | `tests/test_secure_fetch.c:261` | `static void test_enforce_fails_closed_on_null_chain(void **state)` |
| `test_enforce_strict_requires_pq_chain` | function | `tests/test_secure_fetch.c:268` | `static void test_enforce_strict_requires_pq_chain(void **state)` |
| `test_fallback_ladder_is_shared_and_ordered` | function | `tests/test_secure_fetch.c:322` | `static void test_fallback_ladder_is_shared_and_ordered(void **state)` |
| `test_get_follow_null_args` | function | `tests/test_secure_fetch.c:598` | `static void test_get_follow_null_args(void **state)` |
| `test_get_null_args` | function | `tests/test_secure_fetch.c:607` | `static void test_get_null_args(void **state)` |
| `test_group_accepts_hybrid` | function | `tests/test_secure_fetch.c:160` | `static void test_group_accepts_hybrid(void **state)` |
| `test_group_rejects_classical` | function | `tests/test_secure_fetch.c:146` | `static void test_group_rejects_classical(void **state)` |
| `test_group_rejects_pure_pq` | function | `tests/test_secure_fetch.c:153` | `static void test_group_rejects_pure_pq(void **state)` |
| `test_header_value_reads_named_header` | function | `tests/test_secure_fetch.c:422` | `static void test_header_value_reads_named_header(void **state)` |
| `test_header_value_rejects_other_empty_and_oversize` | function | `tests/test_secure_fetch.c:433` | `static void test_header_value_rejects_other_empty_and_oversize(void **state)` |
| `test_jars_are_bounded` | function | `tests/test_secure_fetch.c:681` | `static void test_jars_are_bounded(void **state)` |
| `test_location_is_case_insensitive_and_trims` | function | `tests/test_secure_fetch.c:454` | `static void test_location_is_case_insensitive_and_trims(void **state)` |
| `test_location_parses_value` | function | `tests/test_secure_fetch.c:446` | `static void test_location_parses_value(void **state)` |
| `test_location_rejects_non_location_and_empty` | function | `tests/test_secure_fetch.c:464` | `static void test_location_rejects_non_location_and_empty(void **state)` |
| `test_location_rejects_overflow` | function | `tests/test_secure_fetch.c:476` | `static void test_location_rejects_overflow(void **state)` |
| `test_post_null_args` | function | `tests/test_secure_fetch.c:616` | `static void test_post_null_args(void **state)` |
| `test_post_sent_is_not_retried_by_the_ladder` | function | `tests/test_secure_fetch.c:833` | `static void test_post_sent_is_not_retried_by_the_ladder(void **state)` |
| `test_rcache_backing_persists_and_serves_after_ram_loss` | function | `tests/test_secure_fetch.c:365` | `static void test_rcache_backing_persists_and_serves_after_ram_loss(void **state)` |
| `test_rcache_remembers_permanent_redirects` | function | `tests/test_secure_fetch.c:383` | `static void test_rcache_remembers_permanent_redirects(void **state)` |
| `test_redirect_code_recognizes_3xx` | function | `tests/test_secure_fetch.c:402` | `static void test_redirect_code_recognizes_3xx(void **state)` |
| `test_redirect_code_rejects_others` | function | `tests/test_secure_fetch.c:411` | `static void test_redirect_code_rejects_others(void **state)` |
| `test_resolve_absolute_https` | function | `tests/test_secure_fetch.c:506` | `static void test_resolve_absolute_https(void **state)` |
| `test_resolve_absolute_path` | function | `tests/test_secure_fetch.c:540` | `static void test_resolve_absolute_path(void **state)` |
| `test_resolve_null_args` | function | `tests/test_secure_fetch.c:564` | `static void test_resolve_null_args(void **state)` |
| `test_resolve_refuses_dangerous_schemes` | function | `tests/test_secure_fetch.c:521` | `static void test_resolve_refuses_dangerous_schemes(void **state)` |
| `test_resolve_refuses_http_downgrade` | function | `tests/test_secure_fetch.c:514` | `static void test_resolve_refuses_http_downgrade(void **state)` |
| `test_resolve_relative_path` | function | `tests/test_secure_fetch.c:552` | `static void test_resolve_relative_path(void **state)` |
| `test_resolve_scheme_relative` | function | `tests/test_secure_fetch.c:532` | `static void test_resolve_scheme_relative(void **state)` |
| `test_response_free_on_zeroed` | function | `tests/test_secure_fetch.c:575` | `static void test_response_free_on_zeroed(void **state)` |
| `test_response_free_releases_location` | function | `tests/test_secure_fetch.c:584` | `static void test_response_free_releases_location(void **state)` |
| `test_tls_accepts_13` | function | `tests/test_secure_fetch.c:139` | `static void test_tls_accepts_13(void **state)` |
| `test_tls_rejects_12` | function | `tests/test_secure_fetch.c:125` | `static void test_tls_rejects_12(void **state)` |
| `test_tls_rejects_older_and_garbage` | function | `tests/test_secure_fetch.c:130` | `static void test_tls_rejects_older_and_garbage(void **state)` |
| `test_url_accepts_https` | function | `tests/test_secure_fetch.c:117` | `static void test_url_accepts_https(void **state)` |
| `test_url_rejects_dangerous_schemes` | function | `tests/test_secure_fetch.c:107` | `static void test_url_rejects_dangerous_schemes(void **state)` |
| `test_url_rejects_null` | function | `tests/test_secure_fetch.c:97` | `static void test_url_rejects_null(void **state)` |
| `test_url_rejects_plain_http` | function | `tests/test_secure_fetch.c:102` | `static void test_url_rejects_plain_http(void **state)` |
| `test_user_agent_default_when_unset` | function | `tests/test_secure_fetch.c:70` | `static void test_user_agent_default_when_unset(void **state)` |
| `test_user_agent_uses_override` | function | `tests/test_secure_fetch.c:76` | `static void test_user_agent_uses_override(void **state)` |
| `test_ws_open_rejects_before_any_io` | function | `tests/test_secure_fetch.c:709` | `static void test_ws_open_rejects_before_any_io(void **state)` |
| `test_ws_url_check` | function | `tests/test_secure_fetch.c:697` | `static void test_ws_url_check(void **state)` |
| `V` | function | `tests/test_sel_syntax.c:10` | `static int V(const char *s)` |
| `main` | function | `tests/test_sel_syntax.c:66` | `int main(void)` |
| `test_attributes` | function | `tests/test_sel_syntax.c:37` | `static void test_attributes(void **st)` |
| `test_bounds` | function | `tests/test_sel_syntax.c:55` | `static void test_bounds(void **st)` |
| `test_combinators` | function | `tests/test_sel_syntax.c:20` | `static void test_combinators(void **st)` |
| `test_empty_list_items` | function | `tests/test_sel_syntax.c:12` | `static void test_empty_list_items(void **st)` |
| `test_pseudos` | function | `tests/test_sel_syntax.c:46` | `static void test_pseudos(void **st)` |
| `test_simple_selectors` | function | `tests/test_sel_syntax.c:28` | `static void test_simple_selectors(void **st)` |
| `add` | function | `tests/test_select_menu.c:13` | `static void add(sm_buf *b, unsigned f, const char *v, const char *l)` |
| `eq` | function | `tests/test_select_menu.c:17` | `static void eq(const char *s, size_t n, const char *want)` |
| `main` | function | `tests/test_select_menu.c:114` | `int main(void)` |
| `test_options_round_trip` | function | `tests/test_select_menu.c:23` | `static void test_options_round_trip(void **state)` |
| `test_the_current_option` | function | `tests/test_select_menu.c:49` | `static void test_the_current_option(void **state)` |
| `test_the_keyboard` | function | `tests/test_select_menu.c:71` | `static void test_the_keyboard(void **state)` |
| `test_the_place_of_the_list` | function | `tests/test_select_menu.c:93` | `static void test_the_place_of_the_list(void **state)` |
| `base` | function | `tests/test_settings_page.c:23` | `static stp_state base(stp_cat cat)` |
| `check_geometry` | function | `tests/test_settings_page.c:52` | `static void check_geometry(double w)` |
| `has_label` | function | `tests/test_settings_page.c:46` | `static int has_label(const char *t)` |
| `item` | function | `tests/test_settings_page.c:40` | `static const stp_item *item(stp_act a, int arg)` |
| `main` | function | `tests/test_settings_page.c:276` | `int main(void)` |
| `measure` | function | `tests/test_settings_page.c:12` | `static double measure(void *ctx, const char *s, size_t n, stp_font f)` |
| `test_every_category_lays_out` | function | `tests/test_settings_page.c:71` | `static void test_every_category_lays_out(void **state)` |
| `test_extension_remove` | function | `tests/test_settings_page.c:130` | `static void test_extension_remove(void **state)` |
| `test_extension_sources` | function | `tests/test_settings_page.c:148` | `static void test_extension_sources(void **state)` |
| `test_hostile_sizes` | function | `tests/test_settings_page.c:258` | `static void test_hostile_sizes(void **state)` |
| `test_keyboard_focus` | function | `tests/test_settings_page.c:217` | `static void test_keyboard_focus(void **state)` |
| `test_query_only_chooses_the_category` | function | `tests/test_settings_page.c:247` | `static void test_query_only_chooses_the_category(void **state)` |
| `test_scroll_moves_content_not_sidebar` | function | `tests/test_settings_page.c:206` | `static void test_scroll_moves_content_not_sidebar(void **state)` |
| `test_search_engine` | function | `tests/test_settings_page.c:103` | `static void test_search_engine(void **state)` |
| `test_search_spans_categories` | function | `tests/test_settings_page.c:188` | `static void test_search_spans_categories(void **state)` |
| `test_sites` | function | `tests/test_settings_page.c:165` | `static void test_sites(void **state)` |
| `test_state_is_shown` | function | `tests/test_settings_page.c:85` | `static void test_state_is_shown(void **state)` |
| `test_wrap` | function | `tests/test_settings_page.c:232` | `static void test_wrap(void **state)` |
| `check` | function | `tests/test_sha2.c:18` | `static void check(sha_alg a, const char *msg, size_t rep, const char *want)` |
| `hex` | function | `tests/test_sha2.c:14` | `static void hex(const uint8_t *d, size_t n, char *out)` |
| `main` | function | `tests/test_sha2.c:74` | `int main(void)` |
| `test_abc_vectors` | function | `tests/test_sha2.c:31` | `static void test_abc_vectors(void **state)` |
| `test_empty_and_long` | function | `tests/test_sha2.c:39` | `static void test_empty_and_long(void **state)` |
| `test_names_and_errors` | function | `tests/test_sha2.c:60` | `static void test_names_and_errors(void **state)` |
| `test_padding_boundaries` | function | `tests/test_sha2.c:52` | `static void test_padding_boundaries(void **state)` |
| `calls` | type_alias | `tests/test_sheet_cache.c:35` | `typedef struct matcher_log { int calls;` |
| `key_of` | function | `tests/test_sheet_cache.c:25` | `static shc_key key_of(const char *text, const css_media *m)` |
| `log_match` | function | `tests/test_sheet_cache.c:38` | `static int log_match(void *ctx, const struct css_sel *sel)` |
| `main` | function | `tests/test_sheet_cache.c:332` | `int main(void)` |
| `matcher_log` | struct | `tests/test_sheet_cache.c:36` | `` |
| `p_color` | function | `tests/test_sheet_cache.c:21` | `static int p_color(const shc_sheet *s)` |
| `stats_of` | function | `tests/test_sheet_cache.c:30` | `static shc_stats stats_of(const shc_cache *c)` |
| `test_a_bypassed_parse_does_not_evict_the_retained_entry` | function | `tests/test_sheet_cache.c:252` | `static void test_a_bypassed_parse_does_not_evict_the_retained_entry(void **state)` |
| `test_a_hit_replays_the_matcher_and_needs_the_same_answers` | function | `tests/test_sheet_cache.c:154` | `static void test_a_hit_replays_the_matcher_and_needs_the_same_answers(void **state)` |
| `test_a_reference_outlives_replacement_and_the_cache` | function | `tests/test_sheet_cache.c:282` | `static void test_a_reference_outlives_replacement_and_the_cache(void **state)` |
| `test_fails_closed_on_bad_arguments` | function | `tests/test_sheet_cache.c:308` | `static void test_fails_closed_on_bad_arguments(void **state)` |
| `test_matcher_presence_is_part_of_the_key` | function | `tests/test_sheet_cache.c:205` | `static void test_matcher_presence_is_part_of_the_key(void **state)` |
| `test_media_inputs_are_part_of_the_key` | function | `tests/test_sheet_cache.c:81` | `static void test_media_inputs_are_part_of_the_key(void **state)` |
| `test_no_cache_parses_without_retaining` | function | `tests/test_sheet_cache.c:296` | `static void test_no_cache_parses_without_retaining(void **state)` |
| `test_one_byte_of_text_changes_the_result` | function | `tests/test_sheet_cache.c:66` | `static void test_one_byte_of_text_changes_the_result(void **state)` |
| `test_oversized_text_is_parsed_but_not_retained` | function | `tests/test_sheet_cache.c:267` | `static void test_oversized_text_is_parsed_but_not_retained(void **state)` |
| `test_root_scope_is_part_of_the_key` | function | `tests/test_sheet_cache.c:136` | `static void test_root_scope_is_part_of_the_key(void **state)` |
| `test_root_style_is_part_of_the_key` | function | `tests/test_sheet_cache.c:121` | `static void test_root_style_is_part_of_the_key(void **state)` |
| `test_same_key_is_a_hit_and_returns_the_same_sheet` | function | `tests/test_sheet_cache.c:45` | `static void test_same_key_is_a_hit_and_returns_the_same_sheet(void **state)` |
| `test_structural_root_selector_is_replayed_too` | function | `tests/test_sheet_cache.c:185` | `static void test_structural_root_selector_is_replayed_too(void **state)` |
| `test_too_many_matcher_questions_are_never_reused` | function | `tests/test_sheet_cache.c:221` | `static void test_too_many_matcher_questions_are_never_reused(void **state)` |
| `test_viewport_height_is_part_of_the_key` | function | `tests/test_sheet_cache.c:108` | `static void test_viewport_height_is_part_of_the_key(void **state)` |
| `main` | function | `tests/test_shm_slots.c:42` | `int main(void)` |
| `test_alternates_and_never_paints_a_held_slot` | function | `tests/test_shm_slots.c:8` | `static void test_alternates_and_never_paints_a_held_slot(void **state)` |
| `test_release_of_unknown_or_idle_slot_is_ignored` | function | `tests/test_shm_slots.c:23` | `static void test_release_of_unknown_or_idle_slot_is_ignored(void **state)` |
| `test_repaint_before_commit_reuses_the_same_free_slot` | function | `tests/test_shm_slots.c:34` | `static void test_repaint_before_commit_reuses_the_same_free_slot(void **state)` |
| `main` | function | `tests/test_site_panel.c:218` | `int main(void)` |
| `pq_facts` | function | `tests/test_site_panel.c:11` | `static sp_facts pq_facts(void)` |
| `row` | function | `tests/test_site_panel.c:23` | `static const sp_row *row(const sp_panel *p, const char *label)` |
| `test_classical_weak_unverified` | function | `tests/test_site_panel.c:96` | `static void test_classical_weak_unverified(void **state)` |
| `test_hostile_host_sanitized` | function | `tests/test_site_panel.c:160` | `static void test_hostile_host_sanitized(void **state)` |
| `test_insecure_http` | function | `tests/test_site_panel.c:146` | `static void test_insecure_http(void **state)` |
| `test_layout_fits_and_hits` | function | `tests/test_site_panel.c:185` | `static void test_layout_fits_and_hits(void **state)` |
| `test_local_and_internal` | function | `tests/test_site_panel.c:124` | `static void test_local_and_internal(void **state)` |
| `test_pq_page` | function | `tests/test_site_panel.c:37` | `static void test_pq_page(void **state)` |
| `test_rejects_null` | function | `tests/test_site_panel.c:29` | `static void test_rejects_null(void **state)` |
| `test_trusted_site_offers_the_way_back` | function | `tests/test_site_panel.c:58` | `static void test_trusted_site_offers_the_way_back(void **state)` |
| `test_unknown_never_claims_pq` | function | `tests/test_site_panel.c:84` | `static void test_unknown_never_claims_pq(void **state)` |
| `test_unlistable_host_offers_nothing` | function | `tests/test_site_panel.c:73` | `static void test_unlistable_host_offers_nothing(void **state)` |
| `main` | function | `tests/test_smooth_scroll.c:99` | `int main(void)` |
| `test_clock_backwards_and_jump` | function | `tests/test_smooth_scroll.c:67` | `static void test_clock_backwards_and_jump(void **state)` |
| `test_ease_out_curve` | function | `tests/test_smooth_scroll.c:11` | `static void test_ease_out_curve(void **state)` |
| `test_non_finite_inputs_ignored` | function | `tests/test_smooth_scroll.c:79` | `static void test_non_finite_inputs_ignored(void **state)` |
| `test_retarget_accumulates_and_is_continuous` | function | `tests/test_smooth_scroll.c:27` | `static void test_retarget_accumulates_and_is_continuous(void **state)` |
| `test_upward_monotone_no_overshoot` | function | `tests/test_smooth_scroll.c:40` | `static void test_upward_monotone_no_overshoot(void **state)` |
| `test_zero_duration_and_same_target_jump` | function | `tests/test_smooth_scroll.c:54` | `static void test_zero_duration_and_same_target_jump(void **state)` |
| `H256` | macro | `tests/test_sri.c:11` | `#define H256` |
| `H384` | macro | `tests/test_sri.c:12` | `#define H384` |
| `H512` | macro | `tests/test_sri.c:13` | `#define H512` |
| `ZERO256` | macro | `tests/test_sri.c:14` | `#define ZERO256` |
| `ZERO384` | macro | `tests/test_sri.c:15` | `#define ZERO384` |
| `main` | function | `tests/test_sri.c:71` | `int main(void)` |
| `ok` | function | `tests/test_sri.c:18` | `static int ok(const char *i)` |
| `test_each_algorithm` | function | `tests/test_sri.c:28` | `static void test_each_algorithm(void **s)` |
| `test_malformed_is_refused` | function | `tests/test_sri.c:61` | `static void test_malformed_is_refused(void **s)` |
| `test_no_metadata_admits` | function | `tests/test_sri.c:20` | `static void test_no_metadata_admits(void **s)` |
| `test_spelling` | function | `tests/test_sri.c:47` | `static void test_spelling(void **s)` |
| `test_the_strongest_rules` | function | `tests/test_sri.c:39` | `static void test_the_strongest_rules(void **s)` |
| `main` | function | `tests/test_style_set.c:70` | `int main(void)` |
| `run` | function | `tests/test_style_set.c:11` | `static size_t run(const char *const *t, size_t n, unsigned char *keep)` |
| `test_earlier_duplicate_dropped` | function | `tests/test_style_set.c:18` | `static void test_earlier_duplicate_dropped(void **state)` |
| `test_layer_text_kept` | function | `tests/test_style_set.c:29` | `static void test_layer_text_kept(void **state)` |
| `test_many_copies` | function | `tests/test_style_set.c:55` | `static void test_many_copies(void **state)` |
| `test_near_duplicates_and_edges` | function | `tests/test_style_set.c:39` | `static void test_near_duplicates_and_edges(void **state)` |
| `_GNU_SOURCE` | macro | `tests/test_subreq_batch.c:2` | `#define _GNU_SOURCE` |
| `count_free` | function | `tests/test_subreq_batch.c:147` | `static void count_free(void *c)` |
| `main` | function | `tests/test_subreq_batch.c:178` | `int main(void)` |
| `mk` | function | `tests/test_subreq_batch.c:31` | `static sqb_req mk(const char *u)` |
| `slow_run` | function | `tests/test_subreq_batch.c:19` | `static int slow_run(void *ctx, const sqb_req *rq, sqb_res *out)` |
| `test_abandon_and_free_never_wait` | function | `tests/test_subreq_batch.c:151` | `static void test_abandon_and_free_never_wait(void **st)` |
| `test_full_batch_refuses_and_reset_reuses` | function | `tests/test_subreq_batch.c:76` | `static void test_full_batch_refuses_and_reset_reuses(void **st)` |
| `test_null_args_fail_closed` | function | `tests/test_subreq_batch.c:90` | `static void test_null_args_fail_closed(void **st)` |
| `test_refused_and_failed_keep_their_slot` | function | `tests/test_subreq_batch.c:61` | `static void test_refused_and_failed_keep_their_slot(void **st)` |
| `test_results_in_issue_order_and_overlap` | function | `tests/test_subreq_batch.c:33` | `static void test_results_in_issue_order_and_overlap(void **st)` |
| `test_thread_limit_is_respected` | function | `tests/test_subreq_batch.c:51` | `static void test_thread_limit_is_respected(void **st)` |
| `test_wait_ready_delivers_finished_out_of_issue_order` | function | `tests/test_subreq_batch.c:113` | `static void test_wait_ready_delivers_finished_out_of_issue_order(void **st)` |
| `varied_run` | function | `tests/test_subreq_batch.c:101` | `static int varied_run(void *ctx, const sqb_req *rq, sqb_res *out)` |
| `FLT` | macro | `tests/test_svg_raster.c:91` | `#define FLT(body)` |
| `main` | function | `tests/test_svg_raster.c:176` | `int main(void)` |
| `pixel` | function | `tests/test_svg_raster.c:19` | `static uint32_t pixel(const img_pixels *px, uint32_t x, uint32_t y)` |
| `raster` | function | `tests/test_svg_raster.c:15` | `static img_status raster(const char *s, img_pixels *px)` |
| `test_colour_overlay_filter` | function | `tests/test_svg_raster.c:89` | `static void test_colour_overlay_filter(void **state)` |
| `test_garbage_fails_closed` | function | `tests/test_svg_raster.c:154` | `static void test_garbage_fails_closed(void **state)` |
| `test_huge_scales_down` | function | `tests/test_svg_raster.c:144` | `static void test_huge_scales_down(void **state)` |
| `test_large_svg_is_not_oversampled` | function | `tests/test_svg_raster.c:134` | `static void test_large_svg_is_not_oversampled(void **state)` |
| `test_ratio_without_a_size` | function | `tests/test_svg_raster.c:71` | `static void test_ratio_without_a_size(void **state)` |
| `test_rect_fills_red` | function | `tests/test_svg_raster.c:43` | `static void test_rect_fills_red(void **state)` |
| `test_root_size_has_units` | function | `tests/test_svg_raster.c:114` | `static void test_root_size_has_units(void **state)` |
| `test_sniff` | function | `tests/test_svg_raster.c:25` | `static void test_sniff(void **state)` |
| `test_text_is_skipped_not_fatal` | function | `tests/test_svg_raster.c:166` | `static void test_text_is_skipped_not_fatal(void **state)` |
| `test_viewbox_sets_size_and_transparent_bg` | function | `tests/test_svg_raster.c:57` | `static void test_viewbox_sets_size_and_transparent_bg(void **state)` |
| `main` | function | `tests/test_svg_render.c:571` | `int main(void)` |
| `parse` | function | `tests/test_svg_render.c:26` | `static sv_status parse(sv_image *im, const char *s)` |
| `parse_ok` | function | `tests/test_svg_render.c:434` | `static sv_image *parse_ok(const char *m)` |
| `test_basic_shapes` | function | `tests/test_svg_render.c:71` | `static void test_basic_shapes(void **state)` |
| `test_bounds_are_enforced` | function | `tests/test_svg_render.c:248` | `static void test_bounds_are_enforced(void **state)` |
| `test_clip_mask_image` | function | `tests/test_svg_render.c:534` | `static void test_clip_mask_image(void **state)` |
| `test_clip_path_function` | function | `tests/test_svg_render.c:517` | `static void test_clip_path_function(void **state)` |
| `test_dimensions_and_viewbox` | function | `tests/test_svg_render.c:50` | `static void test_dimensions_and_viewbox(void **state)` |
| `test_empty_and_garbage_do_not_parse` | function | `tests/test_svg_render.c:38` | `static void test_empty_and_garbage_do_not_parse(void **state)` |
| `test_fit_preserve_aspect_ratio` | function | `tests/test_svg_render.c:345` | `static void test_fit_preserve_aspect_ratio(void **state)` |
| `test_fit_uniform_and_centered` | function | `tests/test_svg_render.c:320` | `static void test_fit_uniform_and_centered(void **state)` |
| `test_fit_without_viewbox_is_one_to_one` | function | `tests/test_svg_render.c:368` | `static void test_fit_without_viewbox_is_one_to_one(void **state)` |
| `test_gradients` | function | `tests/test_svg_render.c:442` | `static void test_gradients(void **state)` |
| `test_group_inheritance_and_transform` | function | `tests/test_svg_render.c:118` | `static void test_group_inheritance_and_transform(void **state)` |
| `test_inline_root_style_belongs_to_the_box` | function | `tests/test_svg_render.c:381` | `static void test_inline_root_style_belongs_to_the_box(void **state)` |
| `test_internal_style_sheet` | function | `tests/test_svg_render.c:399` | `static void test_internal_style_sheet(void)` |
| `test_internal_style_sheet_cmocka` | function | `tests/test_svg_render.c:429` | `static void test_internal_style_sheet_cmocka(void **state)` |
| `test_malformed_values_degrade` | function | `tests/test_svg_render.c:285` | `static void test_malformed_values_degrade(void **state)` |
| `test_null_args` | function | `tests/test_svg_render.c:30` | `static void test_null_args(void **state)` |
| `test_paint_attributes` | function | `tests/test_svg_render.c:96` | `static void test_paint_attributes(void **state)` |
| `test_path_arc_compact_flags` | function | `tests/test_svg_render.c:208` | `static void test_path_arc_compact_flags(void **state)` |
| `test_path_arc_reaches_endpoint` | function | `tests/test_svg_render.c:192` | `static void test_path_arc_reaches_endpoint(void **state)` |
| `test_path_commands` | function | `tests/test_svg_render.c:159` | `static void test_path_commands(void **state)` |
| `test_polygon_points` | function | `tests/test_svg_render.c:140` | `static void test_polygon_points(void **state)` |
| `test_stroke_dashes` | function | `tests/test_svg_render.c:555` | `static void test_stroke_dashes(void **state)` |
| `test_text_element` | function | `tests/test_svg_render.c:304` | `static void test_text_element(void **state)` |
| `test_url_bearing_elements_are_dropped` | function | `tests/test_svg_render.c:224` | `static void test_url_bearing_elements_are_dropped(void **state)` |
| `test_use` | function | `tests/test_svg_render.c:468` | `static void test_use(void **state)` |
| `test_use_bomb` | function | `tests/test_svg_render.c:501` | `static void test_use_bomb(void **state)` |
| `test_use_fills_the_used_box` | function | `tests/test_svg_render.c:484` | `static void test_use_fills_the_used_box(void **state)` |
| `CSS_FONT_PCT` | macro | `tests/test_tab.c:47` | `#define CSS_FONT_PCT` |
| `CSS_PAGE` | macro | `tests/test_tab.c:2791` | `#define CSS_PAGE(HREF)` |
| `EXT_PAGE` | macro | `tests/test_tab.c:2613` | `#define EXT_PAGE(SRC)` |
| `LAZY_PAGE` | macro | `tests/test_tab.c:923` | `#define LAZY_PAGE(body_script)` |
| `SHOWN` | macro | `tests/test_tab.c:6756` | `#define SHOWN` |
| `XHR_PAGE` | macro | `tests/test_tab.c:2514` | `#define XHR_PAGE(URL)` |
| `_DEFAULT_SOURCE` | macro | `tests/test_tab.c:1` | `#define _DEFAULT_SOURCE` |
| `_POSIX_C_SOURCE` | macro | `tests/test_tab.c:15` | `#define _POSIX_C_SOURCE` |
| `addon_op` | function | `tests/test_tab.c:3510` | `static const tab_ws_op *addon_op(const tab_page *p)` |
| `click_event_case` | function | `tests/test_tab.c:4073` | `static void click_event_case(int net, const char *want)` |
| `clip_op` | function | `tests/test_tab.c:3456` | `static const char *clip_op(const tab_page *p)` |
| `console_find` | function | `tests/test_tab.c:1866` | `static const fb_entry *console_find(const fb_buffer *log, int level, const char *needle)` |
| `cs_eval` | function | `tests/test_tab.c:3709` | `static void cs_eval(tab *t, const char *js, char *out, size_t outsz)` |
| `cs_open` | function | `tests/test_tab.c:3717` | `static void cs_open(tab **t, int net)` |
| `document` | function | `tests/test_tab.c:3263` | `* listener is on document (the React/jQuery-delegation shape);` |
| `engine_case` | function | `tests/test_tab.c:5423` | `static void engine_case(const char *attrs, int refuse, const char *ops, const char *state_js)` |
| `engine_log` | struct | `tests/test_tab.c:5368` | `` |
| `expect_eval` | function | `tests/test_tab.c:80` | `static void expect_eval(tab *t, const char *js, const char *expected)` |
| `expect_eval` | function | `tests/test_tab.c:2191` | `expect_eval(f->t, "var fr=function(n)` |
| `expect_eval` | function | `tests/test_tab.c:2192` | `expect_eval(f->t, "var gr=function()` |
| `expect_eval` | function | `tests/test_tab.c:2300` | `expect_eval(t, "var n=net(), a=n.filter(function(e)` |
| `expect_eval` | function | `tests/test_tab.c:3483` | `expect_eval(t, "[].map.call(document.body.children,function(n)` |
| `expect_eval` | function | `tests/test_tab.c:4198` | `expect_eval(t, "(function()` |
| `expect_eval` | function | `tests/test_tab.c:5340` | `expect_eval(t, "ts.length>=4 && ts.every(function(x,i)` |
| `faces_op` | function | `tests/test_tab.c:6782` | `static const tab_ws_op *faces_op(const tab_page *p)` |
| `fake_engine` | function | `tests/test_tab.c:5370` | `static void fake_engine(void *ctx, const mw_req *q, mw_rep *rep)` |
| `fake_pcm` | function | `tests/test_tab.c:5462` | `static int fake_pcm(const uint8_t *bytes, size_t len, struct mpc_set *out)` |
| `fg_of_text` | function | `tests/test_tab.c:6671` | `static int fg_of_text(const pv_view *v, const char *text)` |
| `fixture` | struct | `tests/test_tab.c:57` | `` |
| `geom_load_and_measure` | function | `tests/test_tab.c:3323` | `static int geom_load_and_measure(int net, char *out, size_t outsz)` |
| `image_fetch` | function | `tests/test_tab.c:4350` | `static int image_fetch(void *ctx, const char *method, const char *url,                        con...` |
| `import_align` | function | `tests/test_tab.c:3040` | `static int import_align(const char *html, int prefers_dark)` |
| `inline_fetch` | function | `tests/test_tab.c:5518` | `static int inline_fetch(void *ctx, const char *method, const char *url, const char *body, size_t ...` |
| `inline_tab` | function | `tests/test_tab.c:5537` | `static tab *inline_tab(const char *head, int on)` |
| `load` | function | `tests/test_tab.c:3313` | `* table only for a trusted load (net granted: allow.conf AND js.conf);` |
| `load_js_page` | function | `tests/test_tab.c:3835` | `static void load_js_page(tab **out_t, const char *html, tab_page *p)` |
| `long_task_case` | function | `tests/test_tab.c:4326` | `static void long_task_case(int net, const char *want)` |
| `loud` | type_alias | `tests/test_tab.c:5449` | `typedef struct pcm_log { int pcm, hush, loud;` |
| `ls_load` | function | `tests/test_tab.c:4865` | `static void ls_load(int net, tab **t, tab_page *p)` |
| `main` | function | `tests/test_tab.c:6824` | `int main(int argc, char **argv)` |
| `media_fetch` | function | `tests/test_tab.c:5180` | `static int media_fetch(void *ctx, const char *method, const char *url,                        con...` |
| `module_page` | function | `tests/test_tab.c:4956` | `static const pv_run *module_page(int net, tab **t, tab_page *p, const char *needle)` |
| `ms_since` | function | `tests/test_tab.c:5131` | `static long ms_since(const struct timespec *a)` |
| `n` | type_alias | `tests/test_tab.c:3144` | `typedef struct sink_cap { int n;` |
| `netctx_free` | function | `tests/test_tab.c:2480` | `static void netctx_free(void *c)` |
| `node_of_text` | function | `tests/test_tab.c:6320` | `static dom_node_id node_of_text(const pv_view *v, const char *text)` |
| `on_poked` | function | `tests/test_tab.c:2907` | `static void on_poked(void *vs)` |
| `on_stopped` | function | `tests/test_tab.c:2895` | `static char *on_stopped(void *vs, tab *t, const char *state, size_t n)` |
| `open_in_thread` | function | `tests/test_tab.c:1114` | `static void *open_in_thread(void *out)` |
| `open_page` | function | `tests/test_tab.c:3966` | `static void open_page(int net, tab **t, tab_page *p)` |
| `ops` | type_alias | `tests/test_tab.c:5368` | `typedef struct engine_log { char ops[256];` |
| `paragraph` | function | `tests/test_tab.c:292` | `* reserved 200x280 box and the alt flowed as a paragraph (jkanime tiles). */ static void test_loa...` |
| `pcm_engine` | function | `tests/test_tab.c:5451` | `static void pcm_engine(void *ctx, const mw_req *q, mw_rep *rep)` |
| `pcm_log` | struct | `tests/test_tab.c:5449` | `` |
| `read` | function | `tests/test_tab.c:5816` | `* vector no page may read (Zero Knowledge). Google's real JS hit exactly this. */ static void tes...` |
| `script_host_fetch` | function | `tests/test_tab.c:2364` | `static int script_host_fetch(void *ctx, const char *method, const char *url,                     ...` |
| `settle_title` | function | `tests/test_tab.c:4447` | `static void settle_title(tab *t, const char *want)` |
| `setup_loaded` | function | `tests/test_tab.c:59` | `static int setup_loaded(void **state)` |
| `sink_cap` | struct | `tests/test_tab.c:3144` | `` |
| `sink_capture` | function | `tests/test_tab.c:3146` | `static void sink_capture(void *ctx, const char *url,                          const char *body, s...` |
| `slow_fetch` | function | `tests/test_tab.c:2256` | `static int slow_fetch(void *ctx, const char *method, const char *url,                       const...` |
| `slow_tab` | function | `tests/test_tab.c:5120` | `static tab *slow_tab(void)` |
| `stops` | struct | `tests/test_tab.c:2893` | `` |
| `stub_base_fetch` | function | `tests/test_tab.c:2658` | `static int stub_base_fetch(void *ctx, const char *method, const char *url, const char *body, size...` |
| `stub_css_fetch` | function | `tests/test_tab.c:2774` | `static int stub_css_fetch(void *ctx, const char *method, const char *url,                        ...` |
| `stub_fetch` | function | `tests/test_tab.c:2240` | `static int stub_fetch(void *ctx, const char *method, const char *url,                       const...` |
| `stub_import_fetch` | function | `tests/test_tab.c:3006` | `static int stub_import_fetch(void *ctx, const char *method, const char *url,                     ...` |
| `stub_layout` | function | `tests/test_tab.c:3349` | `static int stub_layout(void *ctx, const pv_view *v, jg_table *out)` |
| `stub_module_fetch` | function | `tests/test_tab.c:4918` | `static int stub_module_fetch(void *ctx, const char *method, const char *url,                     ...` |
| `stub_script_fetch` | function | `tests/test_tab.c:2589` | `static int stub_script_fetch(void *ctx, const char *method, const char *url,                     ...` |
| `stub_slow_fetch` | function | `tests/test_tab.c:5050` | `static int stub_slow_fetch(void *ctx, const char *method, const char *url, const char *body,     ...` |
| `submit_fetch` | function | `tests/test_tab.c:982` | `static int submit_fetch(void *ctx, const char *method, const char *url, const char *body, size_t ...` |
| `teardown` | function | `tests/test_tab.c:70` | `static int teardown(void **state)` |
| `test_addon_manager_is_of_the_add_ons_site` | function | `tests/test_tab.c:3516` | `static void test_addon_manager_is_of_the_add_ons_site(void **state)` |
| `test_ajax_after_load_reaches_the_gated_fetcher` | function | `tests/test_tab.c:5019` | `static void test_ajax_after_load_reaches_the_gated_fetcher(void **state)` |
| `test_anchor_query_push_fires_hashchange` | function | `tests/test_tab.c:6401` | `static void test_anchor_query_push_fires_hashchange(void **state)` |
| `test_anchor_query_resolves` | function | `tests/test_tab.c:6354` | `static void test_anchor_query_resolves(void **state)` |
| `test_anchor_scroll_margin_padding` | function | `tests/test_tab.c:6647` | `static void test_anchor_scroll_margin_padding(void **state)` |
| `test_anchor_target_js` | function | `tests/test_tab.c:6719` | `static void test_anchor_target_js(void **state)` |
| `test_anchor_target_pseudo` | function | `tests/test_tab.c:6681` | `static void test_anchor_target_pseudo(void **state)` |
| `test_async_subrequests_run_in_parallel` | function | `tests/test_tab.c:2275` | `static void test_async_subrequests_run_in_parallel(void **state)` |
| `test_async_tick_returns_at_once_and_delivers_through_eventfd` | function | `tests/test_tab.c:5137` | `static void test_async_tick_returns_at_once_and_delivers_through_eventfd(void **state)` |
| `test_audio_file_goes_whole_to_the_engine` | function | `tests/test_tab.c:5404` | `static void test_audio_file_goes_whole_to_the_engine(void **state)` |
| `test_autofocus_takes_focus_on_load` | function | `tests/test_tab.c:4206` | `static void test_autofocus_takes_focus_on_load(void **state)` |
| `test_binary_does_not_crash_parent` | function | `tests/test_tab.c:5894` | `static void test_binary_does_not_crash_parent(void **state)` |
| `test_blank_frame_has_location` | function | `tests/test_tab.c:4602` | `static void test_blank_frame_has_location(void **state)` |
| `test_blank_iframe_window_has_location` | function | `tests/test_tab.c:4231` | `static void test_blank_iframe_window_has_location(void **state)` |
| `test_boxdef_node_id_crosses_codec` | function | `tests/test_tab.c:3294` | `static void test_boxdef_node_id_crosses_codec(void **state)` |
| `test_busy_worker_dies_with_its_parent` | function | `tests/test_tab.c:1116` | `static void test_busy_worker_dies_with_its_parent(void **state)` |
| `test_canvas_draw_in_timer_is_not_unchanged` | function | `tests/test_tab.c:4418` | `static void test_canvas_draw_in_timer_is_not_unchanged(void **state)` |
| `test_canvas_draws_and_reaches_view` | function | `tests/test_tab.c:4381` | `static void test_canvas_draws_and_reaches_view(void **state)` |
| `test_child_death_survived` | function | `tests/test_tab.c:5909` | `static void test_child_death_survived(void **state)` |
| `test_click_bubbles_to_delegated_document_listener` | function | `tests/test_tab.c:3266` | `static void test_click_bubbles_to_delegated_document_listener(void **state)` |
| `test_click_handler_navigation_reaches_parent` | function | `tests/test_tab.c:3841` | `static void test_click_handler_navigation_reaches_parent(void **state)` |
| `test_click_reports_default_prevented` | function | `tests/test_tab.c:6328` | `static void test_click_reports_default_prevented(void **state)` |
| `test_click_runs_handler_and_returns_view` | function | `tests/test_tab.c:727` | `static void test_click_runs_handler_and_returns_view(void **state)` |
| `test_close_abandons_hung_request` | function | `tests/test_tab.c:2482` | `static void test_close_abandons_hung_request(void **state)` |
| `test_computed_style_follows_dom_mutation` | function | `tests/test_tab.c:3749` | `static void test_computed_style_follows_dom_mutation(void **state)` |
| `test_computed_style_is_inline_only_for_untrusted_host` | function | `tests/test_tab.c:3777` | `static void test_computed_style_is_inline_only_for_untrusted_host(void **state)` |
| `test_computed_style_reads_the_cascade_for_trusted_host` | function | `tests/test_tab.c:3725` | `static void test_computed_style_reads_the_cascade_for_trusted_host(void **state)` |
| `test_control_lock_crosses_codec` | function | `tests/test_tab.c:3440` | `static void test_control_lock_crosses_codec(void **state)` |
| `test_cookies_go_through_the_parent` | function | `tests/test_tab.c:1683` | `static void test_cookies_go_through_the_parent(void **state)` |
| `test_css_sink_ignores_non_css_body` | function | `tests/test_tab.c:3187` | `static void test_css_sink_ignores_non_css_body(void **state)` |
| `test_css_sink_observes_served_stylesheet` | function | `tests/test_tab.c:3161` | `static void test_css_sink_observes_served_stylesheet(void **state)` |
| `test_data_module_imports_absolute_https` | function | `tests/test_tab.c:5746` | `static void test_data_module_imports_absolute_https(void **state)` |
| `test_data_url_classic_script_runs_without_network` | function | `tests/test_tab.c:5676` | `static void test_data_url_classic_script_runs_without_network(void **state)` |
| `test_data_url_stylesheet` | function | `tests/test_tab.c:2977` | `static void test_data_url_stylesheet(void **state)` |
| `test_debugger_stops_a_page` | function | `tests/test_tab.c:2909` | `static void test_debugger_stops_a_page(void **state)` |
| `test_decode_image_data_url_in_sandbox` | function | `tests/test_tab.c:6025` | `static void test_decode_image_data_url_in_sandbox(void **state)` |
| `test_decode_image_data_url_null_args` | function | `tests/test_tab.c:6098` | `static void test_decode_image_data_url_null_args(void **state)` |
| `test_decode_image_in_sandbox` | function | `tests/test_tab.c:5969` | `static void test_decode_image_in_sandbox(void **state)` |
| `test_decode_image_null_args` | function | `tests/test_tab.c:6006` | `static void test_decode_image_null_args(void **state)` |
| `test_decode_image_rejects_junk` | function | `tests/test_tab.c:5991` | `static void test_decode_image_rejects_junk(void **state)` |
| `test_decode_svg_image_in_sandbox` | function | `tests/test_tab.c:6070` | `static void test_decode_svg_image_in_sandbox(void **state)` |
| `test_detached_video_has_no_row` | function | `tests/test_tab.c:5268` | `static void test_detached_video_has_no_row(void **state)` |
| `test_dynamic_import_from_classic_script_uses_document_base` | function | `tests/test_tab.c:4987` | `static void test_dynamic_import_from_classic_script_uses_document_base(void **state)` |
| `test_dynamic_script_from_dead_host_does_not_block` | function | `tests/test_tab.c:2378` | `static void test_dynamic_script_from_dead_host_does_not_block(void **state)` |
| `test_elements_from_point` | function | `tests/test_tab.c:3378` | `static void test_elements_from_point(void **state)` |
| `test_endless_listener_is_interrupted` | function | `tests/test_tab.c:1092` | `static void test_endless_listener_is_interrupted(void **state)` |
| `test_eval_captures_console_output` | function | `tests/test_tab.c:2023` | `static void test_eval_captures_console_output(void **state)` |
| `test_eval_exception` | function | `tests/test_tab.c:5837` | `static void test_eval_exception(void **state)` |
| `test_eval_no_network_or_cross_origin_api` | function | `tests/test_tab.c:2221` | `static void test_eval_no_network_or_cross_origin_api(void **state)` |
| `test_eval_persistent_state` | function | `tests/test_tab.c:5849` | `static void test_eval_persistent_state(void **state)` |
| `test_eval_sees_dom` | function | `tests/test_tab.c:2178` | `static void test_eval_sees_dom(void **state)` |
| `test_eval_sees_env` | function | `tests/test_tab.c:2199` | `static void test_eval_sees_env(void **state)` |
| `test_eval_without_load` | function | `tests/test_tab.c:5882` | `static void test_eval_without_load(void **state)` |
| `test_event_ipc_via_tab_eval` | function | `tests/test_tab.c:766` | `static void test_event_ipc_via_tab_eval(void **state)` |
| `test_event_navigation_is_policy_gated` | function | `tests/test_tab.c:3884` | `static void test_event_navigation_is_policy_gated(void **state)` |
| `test_external_css_applied_when_allowed` | function | `tests/test_tab.c:2807` | `static void test_external_css_applied_when_allowed(void **state)` |
| `test_external_css_bad_ctype_not_parsed` | function | `tests/test_tab.c:3226` | `static void test_external_css_bad_ctype_not_parsed(void **state)` |
| `test_external_css_blocked_host_refused` | function | `tests/test_tab.c:3244` | `static void test_external_css_blocked_host_refused(void **state)` |
| `test_external_css_skipped_without_grant` | function | `tests/test_tab.c:3207` | `static void test_external_css_skipped_without_grant(void **state)` |
| `test_external_css_survives_click_rederive` | function | `tests/test_tab.c:5767` | `static void test_external_css_survives_click_rederive(void **state)` |
| `test_external_script_bad_ctype_not_executed` | function | `tests/test_tab.c:2734` | `static void test_external_script_bad_ctype_not_executed(void **state)` |
| `test_external_script_blocked_host_refused` | function | `tests/test_tab.c:2751` | `static void test_external_script_blocked_host_refused(void **state)` |
| `test_external_script_document_order` | function | `tests/test_tab.c:2636` | `static void test_external_script_document_order(void **state)` |
| `test_external_script_executes_when_net_allowed` | function | `tests/test_tab.c:2619` | `static void test_external_script_executes_when_net_allowed(void **state)` |
| `test_external_script_skipped_without_net` | function | `tests/test_tab.c:2710` | `static void test_external_script_skipped_without_net(void **state)` |
| `test_focus_ipc_round_trip` | function | `tests/test_tab.c:866` | `static void test_focus_ipc_round_trip(void **state)` |
| `test_frames_absent_for_untrusted_host` | function | `tests/test_tab.c:4838` | `static void test_frames_absent_for_untrusted_host(void **state)` |
| `test_frames_cross_the_worker` | function | `tests/test_tab.c:4801` | `static void test_frames_cross_the_worker(void **state)` |
| `test_free_null_and_double` | function | `tests/test_tab.c:5935` | `static void test_free_null_and_double(void **state)` |
| `test_geometry_never_reaches_untrusted_page` | function | `tests/test_tab.c:3695` | `static void test_geometry_never_reaches_untrusted_page(void **state)` |
| `test_geometry_reaches_trusted_page` | function | `tests/test_tab.c:3687` | `static void test_geometry_reaches_trusted_page(void **state)` |
| `test_history_ops_reach_parent_and_popstate_returns` | function | `tests/test_tab.c:3912` | `static void test_history_ops_reach_parent_and_popstate_returns(void **state)` |
| `test_host_click_is_a_mouse_event` | function | `tests/test_tab.c:4088` | `static void test_host_click_is_a_mouse_event(void **state)` |
| `test_identity_override_reaches_worker` | function | `tests/test_tab.c:1734` | `static void test_identity_override_reaches_worker(void **state)` |
| `test_iframe_in_shadow_root_is_started` | function | `tests/test_tab.c:4281` | `static void test_iframe_in_shadow_root_is_started(void **state)` |
| `test_import_cycle_bounded` | function | `tests/test_tab.c:3074` | `static void test_import_cycle_bounded(void **state)` |
| `test_import_from_inline_style` | function | `tests/test_tab.c:3089` | `static void test_import_from_inline_style(void **state)` |
| `test_import_map_resolves_bare_specifier` | function | `tests/test_tab.c:5655` | `static void test_import_map_resolves_bare_specifier(void **state)` |
| `test_import_media_gated` | function | `tests/test_tab.c:3067` | `static void test_import_media_gated(void **state)` |
| `test_import_needs_css_grant` | function | `tests/test_tab.c:3126` | `static void test_import_needs_css_grant(void **state)` |
| `test_import_resolved_against_sheet` | function | `tests/test_tab.c:3059` | `static void test_import_resolved_against_sheet(void **state)` |
| `test_import_unbalanced_dropped` | function | `tests/test_tab.c:3082` | `static void test_import_unbalanced_dropped(void **state)` |
| `test_indexeddb_only_for_trusted_host` | function | `tests/test_tab.c:1715` | `static void test_indexeddb_only_for_trusted_host(void **state)` |
| `test_inline_handlers` | function | `tests/test_tab.c:5552` | `static void test_inline_handlers(void **state)` |
| `test_jar` | function | `tests/test_tab.c:1672` | `static char *test_jar(const char *url, const char *top, const char *set)` |
| `test_js_fragment_nav_variants` | function | `tests/test_tab.c:6460` | `static void test_js_fragment_nav_variants(void **state)` |
| `test_js_hash_replace_keeps_length` | function | `tests/test_tab.c:6531` | `static void test_js_hash_replace_keeps_length(void **state)` |
| `test_js_hash_set_is_fragment_nav` | function | `tests/test_tab.c:6439` | `static void test_js_hash_set_is_fragment_nav(void **state)` |
| `test_js_navigation_relative_resolved` | function | `tests/test_tab.c:2089` | `static void test_js_navigation_relative_resolved(void **state)` |
| `test_js_navigation_unsafe_is_blocked` | function | `tests/test_tab.c:2109` | `static void test_js_navigation_unsafe_is_blocked(void **state)` |
| `test_lazy_event_without_mutation_sends_no_view` | function | `tests/test_tab.c:928` | `static void test_lazy_event_without_mutation_sends_no_view(void **state)` |
| `test_lazy_script_src_and_import_after_load` | function | `tests/test_tab.c:5030` | `static void test_lazy_script_src_and_import_after_load(void **state)` |
| `test_lazy_tick_after_discarded_result_sends_view` | function | `tests/test_tab.c:1276` | `static void test_lazy_tick_after_discarded_result_sends_view(void **state)` |
| `test_lazy_tick_after_viewless_mutation_sends_view` | function | `tests/test_tab.c:1253` | `static void test_lazy_tick_after_viewless_mutation_sends_view(void **state)` |
| `test_lazy_tick_with_mutation_sends_view` | function | `tests/test_tab.c:1215` | `static void test_lazy_tick_with_mutation_sends_view(void **state)` |
| `test_lazy_tick_without_mutation_sends_no_view` | function | `tests/test_tab.c:1182` | `static void test_lazy_tick_without_mutation_sends_no_view(void **state)` |
| `test_link_sheet_rules_in_extension_page` | function | `tests/test_tab.c:2957` | `static void test_link_sheet_rules_in_extension_page(void **state)` |
| `test_load_basic` | function | `tests/test_tab.c:215` | `static void test_load_basic(void **state)` |
| `test_load_captures_console_and_error` | function | `tests/test_tab.c:1876` | `static void test_load_captures_console_and_error(void **state)` |
| `test_load_carries_author_color` | function | `tests/test_tab.c:323` | `static void test_load_carries_author_color(void **state)` |
| `test_load_carries_box_decoration` | function | `tests/test_tab.c:1371` | `static void test_load_carries_box_decoration(void **state)` |
| `test_load_carries_box_tree` | function | `tests/test_tab.c:1407` | `static void test_load_carries_box_tree(void **state)` |
| `test_load_carries_flex_item` | function | `tests/test_tab.c:350` | `static void test_load_carries_flex_item(void **state)` |
| `test_load_carries_flex_wrap_align_row_gap` | function | `tests/test_tab.c:437` | `static void test_load_carries_flex_wrap_align_row_gap(void **state)` |
| `test_load_carries_float` | function | `tests/test_tab.c:512` | `static void test_load_carries_float(void **state)` |
| `test_load_carries_fontface` | function | `tests/test_tab.c:477` | `static void test_load_carries_fontface(void **state)` |
| `test_load_carries_input_box_and_clip` | function | `tests/test_tab.c:1506` | `static void test_load_carries_input_box_and_clip(void **state)` |
| `test_load_carries_node_id` | function | `tests/test_tab.c:639` | `static void test_load_carries_node_id(void **state)` |
| `test_load_carries_oof_flag` | function | `tests/test_tab.c:692` | `static void test_load_carries_oof_flag(void **state)` |
| `test_load_carries_visibility_overflow_cursor_and_text_wrap` | function | `tests/test_tab.c:555` | `static void test_load_carries_visibility_overflow_cursor_and_text_wrap(void **state)` |
| `test_load_document_fonts_stub` | function | `tests/test_tab.c:1987` | `static void test_load_document_fonts_stub(void **state)` |
| `test_load_element_wrapper_idioms` | function | `tests/test_tab.c:1957` | `static void test_load_element_wrapper_idioms(void **state)` |
| `test_load_error_carries_location` | function | `tests/test_tab.c:1931` | `static void test_load_error_carries_location(void **state)` |
| `test_load_ex_builds_dom_and_fires_onload` | function | `tests/test_tab.c:1787` | `static void test_load_ex_builds_dom_and_fires_onload(void **state)` |
| `test_load_ex_inner_html_renders` | function | `tests/test_tab.c:1815` | `static void test_load_ex_inner_html_renders(void **state)` |
| `test_load_ex_noscript_hidden_with_js` | function | `tests/test_tab.c:1620` | `static void test_load_ex_noscript_hidden_with_js(void **state)` |
| `test_load_ex_prescript_view_rebuilt_when_dom_shrinks` | function | `tests/test_tab.c:1599` | `static void test_load_ex_prescript_view_rebuilt_when_dom_shrinks(void **state)` |
| `test_load_full_location_is_real` | function | `tests/test_tab.c:2052` | `static void test_load_full_location_is_real(void **state)` |
| `test_load_isolates_script_errors` | function | `tests/test_tab.c:1903` | `static void test_load_isolates_script_errors(void **state)` |
| `test_load_no_session_cookies_when_untrusted` | function | `tests/test_tab.c:1764` | `static void test_load_no_session_cookies_when_untrusted(void **state)` |
| `test_load_null_and_too_large` | function | `tests/test_tab.c:2153` | `static void test_load_null_and_too_large(void **state)` |
| `test_load_reports_its_phases` | function | `tests/test_tab.c:674` | `static void test_load_reports_its_phases(void **state)` |
| `test_load_returns_image_run` | function | `tests/test_tab.c:259` | `static void test_load_returns_image_run(void **state)` |
| `test_load_returns_view_with_link` | function | `tests/test_tab.c:232` | `static void test_load_returns_view_with_link(void **state)` |
| `test_load_script_measures` | function | `tests/test_tab.c:3357` | `static void test_load_script_measures(void **state)` |
| `test_load_strips_script` | function | `tests/test_tab.c:1552` | `static void test_load_strips_script(void **state)` |
| `test_load_view_codec_full_roundtrip` | function | `tests/test_tab.c:6158` | `static void test_load_view_codec_full_roundtrip(void **state)` |
| `test_load_without_js_has_empty_console` | function | `tests/test_tab.c:2007` | `static void test_load_without_js_has_empty_console(void **state)` |
| `test_local_storage_never_seeded_for_untrusted` | function | `tests/test_tab.c:4905` | `static void test_local_storage_never_seeded_for_untrusted(void **state)` |
| `test_local_storage_seeded_and_collected_for_trusted` | function | `tests/test_tab.c:4880` | `static void test_local_storage_seeded_and_collected_for_trusted(void **state)` |
| `test_long_data_image_crosses_codec` | function | `tests/test_tab.c:3412` | `static void test_long_data_image_crosses_codec(void **state)` |
| `test_long_data_module_runs_whole` | function | `tests/test_tab.c:5696` | `static void test_long_data_module_runs_whole(void **state)` |
| `test_message_handler_microtasks_settle_in_delivery` | function | `tests/test_tab.c:4570` | `static void test_message_handler_microtasks_settle_in_delivery(void **state)` |
| `test_module_scripts_run_for_trusted_host` | function | `tests/test_tab.c:4965` | `static void test_module_scripts_run_for_trusted_host(void **state)` |
| `test_module_src_is_a_url_and_data_modules_run` | function | `tests/test_tab.c:5721` | `static void test_module_src_is_a_url_and_data_modules_run(void **state)` |
| `test_mouse_and_key_events_do_not_click` | function | `tests/test_tab.c:4038` | `static void test_mouse_and_key_events_do_not_click(void **state)` |
| `test_mouse_ipc_round_trip` | function | `tests/test_tab.c:821` | `static void test_mouse_ipc_round_trip(void **state)` |
| `test_named_access` | function | `tests/test_tab.c:5576` | `static void test_named_access(void **state)` |
| `test_no_js_no_navigation` | function | `tests/test_tab.c:2139` | `static void test_no_js_no_navigation(void **state)` |
| `test_nomodule_fallback_for_untrusted_host` | function | `tests/test_tab.c:4974` | `static void test_nomodule_fallback_for_untrusted_host(void **state)` |
| `test_noscript_style_ignored_when_js_runs` | function | `tests/test_tab.c:4010` | `static void test_noscript_style_ignored_when_js_runs(void **state)` |
| `test_observer_hears_the_parser` | function | `tests/test_tab.c:3490` | `static void test_observer_hears_the_parser(void **state)` |
| `test_open_close` | function | `tests/test_tab.c:154` | `static void test_open_close(void **state)` |
| `test_open_null` | function | `tests/test_tab.c:208` | `static void test_open_null(void **state)` |
| `test_other_worker_calls_wait_for_the_job_and_discard_its_view` | function | `tests/test_tab.c:5162` | `static void test_other_worker_calls_wait_for_the_job_and_discard_its_view(void **state)` |
| `test_page_copies_on_a_gesture` | function | `tests/test_tab.c:3548` | `static void test_page_copies_on_a_gesture(void **state)` |
| `test_parser_async_script_does_not_block` | function | `tests/test_tab.c:2418` | `static void test_parser_async_script_does_not_block(void **state)` |
| `test_pointer_drag_sequence` | function | `tests/test_tab.c:4096` | `static void test_pointer_drag_sequence(void **state)` |
| `test_popup_has_opener_only_when_flagged` | function | `tests/test_tab.c:4615` | `static void test_popup_has_opener_only_when_flagged(void **state)` |
| `test_post_form_is_sent_from_the_dom` | function | `tests/test_tab.c:1052` | `static void test_post_form_is_sent_from_the_dom(void **state)` |
| `test_post_load_network_time_is_bounded_per_operation` | function | `tests/test_tab.c:5059` | `static void test_post_load_network_time_is_bounded_per_operation(void **state)` |
| `test_postmessage_absent_for_untrusted_host` | function | `tests/test_tab.c:4716` | `static void test_postmessage_absent_for_untrusted_host(void **state)` |
| `test_prewarm_dead_spare_falls_back` | function | `tests/test_tab.c:186` | `static void test_prewarm_dead_spare_falls_back(void **state)` |
| `test_prewarm_is_consumed_by_open` | function | `tests/test_tab.c:166` | `static void test_prewarm_is_consumed_by_open(void **state)` |
| `test_raf_timestamp_is_frame_time` | function | `tests/test_tab.c:5320` | `static void test_raf_timestamp_is_frame_time(void **state)` |
| `test_real_viewport_height_is_for_trusted_pages` | function | `tests/test_tab.c:2826` | `static void test_real_viewport_height_is_for_trusted_pages(void **state)` |
| `test_relative_addresses_use_the_document_base` | function | `tests/test_tab.c:2672` | `static void test_relative_addresses_use_the_document_base(void **state)` |
| `test_reload_replaces_page` | function | `tests/test_tab.c:5858` | `static void test_reload_replaces_page(void **state)` |
| `test_repl_net_lists_page_requests` | function | `tests/test_tab.c:3794` | `static void test_repl_net_lists_page_requests(void **state)` |
| `test_repl_panels_tree_styles_box` | function | `tests/test_tab.c:3814` | `static void test_repl_panels_tree_styles_box(void **state)` |
| `test_script_image_fetches_nothing_untrusted` | function | `tests/test_tab.c:4492` | `static void test_script_image_fetches_nothing_untrusted(void **state)` |
| `test_script_image_loads_and_draws` | function | `tests/test_tab.c:4458` | `static void test_script_image_loads_and_draws(void **state)` |
| `test_scroll_request_hostile_values` | function | `tests/test_tab.c:6621` | `static void test_scroll_request_hostile_values(void **state)` |
| `test_scroll_requests_travel` | function | `tests/test_tab.c:6560` | `static void test_scroll_requests_travel(void **state)` |
| `test_self_postmessage_and_document_domain_trusted` | function | `tests/test_tab.c:4673` | `static void test_self_postmessage_and_document_domain_trusted(void **state)` |
| `test_sheet_url_resolved_against_sheet` | function | `tests/test_tab.c:3107` | `static void test_sheet_url_resolved_against_sheet(void **state)` |
| `test_shutdown_spare_is_safe_without_one` | function | `tests/test_tab.c:201` | `static void test_shutdown_spare_is_safe_without_one(void **state)` |
| `test_slow_async_request_does_not_hold_first_view` | function | `tests/test_tab.c:2321` | `static void test_slow_async_request_does_not_hold_first_view(void **state)` |
| `test_spent_operation_still_starts_deferred_requests` | function | `tests/test_tab.c:5084` | `static void test_spent_operation_still_starts_deferred_requests(void **state)` |
| `test_submit_event_reaches_the_form` | function | `tests/test_tab.c:957` | `static void test_submit_event_reaches_the_form(void **state)` |
| `test_submit_handler_may_use_the_network` | function | `tests/test_tab.c:990` | `static void test_submit_handler_may_use_the_network(void **state)` |
| `test_subreq_permitted_pure` | function | `tests/test_tab.c:5795` | `static void test_subreq_permitted_pure(void **state)` |
| `test_tick_default_always_carries_view` | function | `tests/test_tab.c:1162` | `static void test_tick_default_always_carries_view(void **state)` |
| `test_tick_fires_delayed_timer` | function | `tests/test_tab.c:1304` | `static void test_tick_fires_delayed_timer(void **state)` |
| `test_tick_interval_rearms` | function | `tests/test_tab.c:1341` | `static void test_tick_interval_rearms(void **state)` |
| `test_timer_navigation_reaches_parent` | function | `tests/test_tab.c:3862` | `static void test_timer_navigation_reaches_parent(void **state)` |
| `test_trusted_task_budget_after_load` | function | `tests/test_tab.c:4511` | `static void test_trusted_task_budget_after_load(void **state)` |
| `test_video_file_plays_through_engine` | function | `tests/test_tab.c:5510` | `static void test_video_file_plays_through_engine(void **state)` |
| `test_video_frames_draw_into_canvas` | function | `tests/test_tab.c:5600` | `static void test_video_frames_draw_into_canvas(void **state)` |
| `test_video_loads_metadata_and_plays` | function | `tests/test_tab.c:5200` | `static void test_video_loads_metadata_and_plays(void **state)` |
| `test_view_ids_survive_script_insertion` | function | `tests/test_tab.c:3650` | `static void test_view_ids_survive_script_insertion(void **state)` |
| `test_web_audio_waits_for_the_user_and_sounds` | function | `tests/test_tab.c:5467` | `static void test_web_audio_waits_for_the_user_and_sounds(void **state)` |
| `test_webgl_draws_through_gpu_process` | function | `tests/test_tab.c:107` | `static void test_webgl_draws_through_gpu_process(void **state)` |
| `test_websocket_absent_for_untrusted_host` | function | `tests/test_tab.c:4768` | `static void test_websocket_absent_for_untrusted_host(void **state)` |
| `test_websocket_ops_and_events_cross_the_worker` | function | `tests/test_tab.c:4741` | `static void test_websocket_ops_and_events_cross_the_worker(void **state)` |
| `test_window_named_elements` | function | `tests/test_tab.c:4188` | `static void test_window_named_elements(void **state)` |
| `test_window_open_absent_for_untrusted_host` | function | `tests/test_tab.c:4644` | `static void test_window_open_absent_for_untrusted_host(void **state)` |
| `test_window_open_on_gesture_for_trusted_host` | function | `tests/test_tab.c:3973` | `static void test_window_open_on_gesture_for_trusted_host(void **state)` |
| `test_window_proxy_messages_and_close` | function | `tests/test_tab.c:4529` | `static void test_window_proxy_messages_and_close(void **state)` |
| `test_without_async_fetcher_load_waits_for_all` | function | `tests/test_tab.c:2457` | `static void test_without_async_fetcher_load_waits_for_all(void **state)` |
| `test_worker_args_malformed` | function | `tests/test_tab.c:6127` | `static void test_worker_args_malformed(void **state)` |
| `test_worker_args_not_worker` | function | `tests/test_tab.c:6120` | `static void test_worker_args_not_worker(void **state)` |
| `test_worker_args_null_safe` | function | `tests/test_tab.c:6142` | `static void test_worker_args_null_safe(void **state)` |
| `test_worker_args_valid` | function | `tests/test_tab.c:6111` | `static void test_worker_args_valid(void **state)` |
| `test_worker_deep_recursion_and_runaway` | function | `tests/test_tab.c:2189` | `static void test_worker_deep_recursion_and_runaway(void **state)` |

Next: [SYMBOLS_p40.md](SYMBOLS_p40.md)
