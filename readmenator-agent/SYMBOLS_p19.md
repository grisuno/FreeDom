# Symbols (page 19 of 21)
Previous: [SYMBOLS_p18.md](SYMBOLS_p18.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `test_mode_str_roundtrip` | function | `tests/test_js_policy.c:53` | `static void test_mode_str_roundtrip(void **state)` |
| `test_trusted_requires_both_signals` | function | `tests/test_js_policy.c:68` | `static void test_trusted_requires_both_signals(void **state)` |
| `assert_int_equal` | function | `tests/test_js_sandbox.c:175` | `assert_int_equal(js_eval_once("while(true)` |
| `assert_int_equal` | function | `tests/test_js_sandbox.c:190` | `assert_int_equal(js_eval(ctx, "while(true)` |
| `fetches` | type_alias | `tests/test_js_sandbox.c:459` | `typedef struct mod_host { int fetches;` |
| `main` | function | `tests/test_js_sandbox.c:722` | `int main(void)` |
| `mh_fetch` | function | `tests/test_js_sandbox.c:483` | `static char *mh_fetch(void *host, const char *url, size_t *len)` |
| `mh_resolve` | function | `tests/test_js_sandbox.c:462` | `static int mh_resolve(void *host, const char *base, const char *spec, char *out, size_t outsz)` |
| `mod_host` | struct | `tests/test_js_sandbox.c:460` | `` |
| `realm_expect` | function | `tests/test_js_sandbox.c:669` | `static void realm_expect(js_context *ctx, const char *src, const char *want)` |
| `self_fetch` | function | `tests/test_js_sandbox.c:630` | `static char *self_fetch(void *host, const char *url, size_t *len)` |
| `test_context_free_null_and_double` | function | `tests/test_js_sandbox.c:321` | `static void test_context_free_null_and_double(void **state)` |
| `test_context_new_and_free` | function | `tests/test_js_sandbox.c:79` | `static void test_context_new_and_free(void **state)` |
| `test_context_new_null_out` | function | `tests/test_js_sandbox.c:87` | `static void test_context_new_null_out(void **state)` |
| `test_deep_recursion_runs_and_runaway_is_caught` | function | `tests/test_js_sandbox.c:294` | `static void test_deep_recursion_runs_and_runaway_is_caught(void **state)` |
| `test_dynamic_import_of_long_data_url` | function | `tests/test_js_sandbox.c:582` | `static void test_dynamic_import_of_long_data_url(void **state)` |
| `test_eval_arithmetic` | function | `tests/test_js_sandbox.c:94` | `static void test_eval_arithmetic(void **state)` |
| `test_eval_named_captures_location` | function | `tests/test_js_sandbox.c:406` | `static void test_eval_named_captures_location(void **state)` |
| `test_eval_named_null_filename_defaults` | function | `tests/test_js_sandbox.c:427` | `static void test_eval_named_null_filename_defaults(void **state)` |
| `test_eval_null_args` | function | `tests/test_js_sandbox.c:329` | `static void test_eval_null_args(void **state)` |
| `test_eval_runtime_exception` | function | `tests/test_js_sandbox.c:129` | `static void test_eval_runtime_exception(void **state)` |
| `test_eval_string_concat` | function | `tests/test_js_sandbox.c:108` | `static void test_eval_string_concat(void **state)` |
| `test_eval_syntax_error` | function | `tests/test_js_sandbox.c:120` | `static void test_eval_syntax_error(void **state)` |
| `test_eval_thrown_primitive_has_no_location` | function | `tests/test_js_sandbox.c:442` | `static void test_eval_thrown_primitive_has_no_location(void **state)` |
| `test_filesystem_access_is_reference_error` | function | `tests/test_js_sandbox.c:156` | `static void test_filesystem_access_is_reference_error(void **state)` |
| `test_infinite_loop_times_out` | function | `tests/test_js_sandbox.c:169` | `static void test_infinite_loop_times_out(void **state)` |
| `test_limits_default_heap_holds_real_bundles` | function | `tests/test_js_sandbox.c:37` | `static void test_limits_default_heap_holds_real_bundles(void **state)` |
| `test_loc_file_may_contain_colons` | function | `tests/test_js_sandbox.c:363` | `static void test_loc_file_may_contain_colons(void **state)` |
| `test_loc_line_only_sets_col_zero` | function | `tests/test_js_sandbox.c:374` | `static void test_loc_line_only_sets_col_zero(void **state)` |
| `test_loc_parses_bare_frame` | function | `tests/test_js_sandbox.c:354` | `static void test_loc_parses_bare_frame(void **state)` |
| `test_loc_parses_named_frame` | function | `tests/test_js_sandbox.c:343` | `static void test_loc_parses_named_frame(void **state)` |
| `test_loc_rejects_garbage_and_null` | function | `tests/test_js_sandbox.c:391` | `static void test_loc_rejects_garbage_and_null(void **state)` |
| `test_loc_truncates_to_cap` | function | `tests/test_js_sandbox.c:383` | `static void test_loc_truncates_to_cap(void **state)` |
| `test_memory_limit_is_enforced` | function | `tests/test_js_sandbox.c:266` | `static void test_memory_limit_is_enforced(void **state)` |
| `test_module_errors_are_reported` | function | `tests/test_js_sandbox.c:528` | `static void test_module_errors_are_reported(void **state)` |
| `test_module_imports_resolve_and_run` | function | `tests/test_js_sandbox.c:507` | `static void test_module_imports_resolve_and_run(void **state)` |
| `test_module_self_await_teardown` | function | `tests/test_js_sandbox.c:640` | `static void test_module_self_await_teardown(void **state)` |
| `test_module_without_host_cannot_import` | function | `tests/test_js_sandbox.c:608` | `static void test_module_without_host_cannot_import(void **state)` |
| `test_no_io_globals` | function | `tests/test_js_sandbox.c:143` | `static void test_no_io_globals(void **state)` |
| `test_profiler_names_the_hot_function` | function | `tests/test_js_sandbox.c:201` | `static void test_profiler_names_the_hot_function(void **state)` |
| `test_realm_shares_time_budget` | function | `tests/test_js_sandbox.c:708` | `static void test_realm_shares_time_budget(void **state)` |
| `test_realms_isolate_and_clone` | function | `tests/test_js_sandbox.c:677` | `static void test_realms_isolate_and_clone(void **state)` |
| `test_result_free_on_zeroed` | function | `tests/test_js_sandbox.c:312` | `static void test_result_free_on_zeroed(void **state)` |
| `test_set_time_budget_applies` | function | `tests/test_js_sandbox.c:182` | `static void test_set_time_budget_applies(void **state)` |
| `test_stack_limit_follows_process_stack` | function | `tests/test_js_sandbox.c:281` | `static void test_stack_limit_follows_process_stack(void **state)` |
| `test_throw_tracer_records_caught_exceptions` | function | `tests/test_js_sandbox.c:235` | `static void test_throw_tracer_records_caught_exceptions(void **state)` |
| `test_validate_accepts_within_cap` | function | `tests/test_js_sandbox.c:72` | `static void test_validate_accepts_within_cap(void **state)` |
| `test_validate_rejects_empty` | function | `tests/test_js_sandbox.c:60` | `static void test_validate_rejects_empty(void **state)` |
| `test_validate_rejects_null` | function | `tests/test_js_sandbox.c:55` | `static void test_validate_rejects_null(void **state)` |
| `test_validate_rejects_oversize` | function | `tests/test_js_sandbox.c:65` | `static void test_validate_rejects_oversize(void **state)` |
| `HDR` | macro | `tests/test_js_wasm.c:16` | `#define HDR` |
| `WASM_ADD` | macro | `tests/test_js_wasm.c:18` | `#define WASM_ADD` |
| `WASM_BIG` | macro | `tests/test_js_wasm.c:30` | `#define WASM_BIG` |
| `WASM_IMP` | macro | `tests/test_js_wasm.c:20` | `#define WASM_IMP` |
| `WASM_MEM` | macro | `tests/test_js_wasm.c:24` | `#define WASM_MEM` |
| `WASM_SPIN` | macro | `tests/test_js_wasm.c:28` | `#define WASM_SPIN` |
| `expect` | function | `tests/test_js_wasm.c:44` | `static void expect(tab *t, const char *js, const char *want)` |
| `main` | function | `tests/test_js_wasm.c:136` | `int main(int argc, char **argv)` |
| `open_page` | function | `tests/test_js_wasm.c:34` | `static tab *open_page(int net)` |
| `test_absent_for_untrusted` | function | `tests/test_js_wasm.c:129` | `static void test_absent_for_untrusted(void **state)` |
| `test_add_and_validate` | function | `tests/test_js_wasm.c:52` | `static void test_add_and_validate(void **state)` |
| `test_huge_declared_count_is_refused` | function | `tests/test_js_wasm.c:119` | `static void test_huge_declared_count_is_refused(void **state)` |
| `test_imports_and_errors` | function | `tests/test_js_wasm.c:66` | `static void test_imports_and_errors(void **state)` |
| `test_memory_aliases_and_detaches_on_grow` | function | `tests/test_js_wasm.c:81` | `static void test_memory_aliases_and_detaches_on_grow(void **state)` |
| `test_promise_api` | function | `tests/test_js_wasm.c:104` | `static void test_promise_api(void **state)` |
| `test_spin_is_bounded_and_i64` | function | `tests/test_js_wasm.c:93` | `static void test_spin_is_bounded_and_i64(void **state)` |
| `main` | function | `tests/test_link_nav.c:273` | `int main(void)` |
| `test_block_reason_text` | function | `tests/test_link_nav.c:234` | `static void test_block_reason_text(void **state)` |
| `test_block_reasons` | function | `tests/test_link_nav.c:207` | `static void test_block_reasons(void **state)` |
| `test_file_absolute_path` | function | `tests/test_link_nav.c:141` | `static void test_file_absolute_path(void **state)` |
| `test_file_base_blocks_schemes_and_scheme_relative` | function | `tests/test_link_nav.c:165` | `static void test_file_base_blocks_schemes_and_scheme_relative(void **state)` |
| `test_file_base_to_https` | function | `tests/test_link_nav.c:157` | `static void test_file_base_to_https(void **state)` |
| `test_file_drops_fragment` | function | `tests/test_link_nav.c:149` | `static void test_file_drops_fragment(void **state)` |
| `test_file_parent` | function | `tests/test_link_nav.c:133` | `static void test_file_parent(void **state)` |
| `test_file_relative` | function | `tests/test_link_nav.c:125` | `static void test_file_relative(void **state)` |
| `test_fragment_capture` | function | `tests/test_link_nav.c:244` | `static void test_fragment_capture(void **state)` |
| `test_fragment_is_same_document` | function | `tests/test_link_nav.c:37` | `static void test_fragment_is_same_document(void **state)` |
| `test_href_cleaning` | function | `tests/test_link_nav.c:114` | `static void test_href_cleaning(void **state)` |
| `test_https_absolute` | function | `tests/test_link_nav.c:49` | `static void test_https_absolute(void **state)` |
| `test_https_absolute_path_and_parent` | function | `tests/test_link_nav.c:65` | `static void test_https_absolute_path_and_parent(void **state)` |
| `test_https_blocks_downgrade_and_schemes` | function | `tests/test_link_nav.c:76` | `static void test_https_blocks_downgrade_and_schemes(void **state)` |
| `test_https_relative` | function | `tests/test_link_nav.c:57` | `static void test_https_relative(void **state)` |
| `test_https_scheme_relative` | function | `tests/test_link_nav.c:91` | `static void test_https_scheme_relative(void **state)` |
| `test_no_base` | function | `tests/test_link_nav.c:179` | `static void test_no_base(void **state)` |
| `test_null_href_blocked` | function | `tests/test_link_nav.c:29` | `static void test_null_href_blocked(void **state)` |
| `test_null_out` | function | `tests/test_link_nav.c:24` | `static void test_null_out(void **state)` |
| `test_overflow_blocked` | function | `tests/test_link_nav.c:195` | `static void test_overflow_blocked(void **state)` |
| `test_resolve_long_bundle_target` | function | `tests/test_link_nav.c:101` | `static void test_resolve_long_bundle_target(void **state)` |
| `assert_clean` | function | `tests/test_link_preview.c:11` | `static void assert_clean(const lp_preview *p)` |
| `host_is` | function | `tests/test_link_preview.c:21` | `static void host_is(const lp_preview *p, const char *host)` |
| `main` | function | `tests/test_link_preview.c:139` | `int main(void)` |
| `test_bidi_and_controls_escaped` | function | `tests/test_link_preview.c:71` | `static void test_bidi_and_controls_escaped(void **state)` |
| `test_downgrade_blocked` | function | `tests/test_link_preview.c:63` | `static void test_downgrade_blocked(void **state)` |
| `test_fragment_same_document` | function | `tests/test_link_preview.c:84` | `static void test_fragment_same_document(void **state)` |
| `test_javascript_blocked` | function | `tests/test_link_preview.c:52` | `static void test_javascript_blocked(void **state)` |
| `test_local_file` | function | `tests/test_link_preview.c:97` | `static void test_local_file(void **state)` |
| `test_long_blocked_bounded` | function | `tests/test_link_preview.c:124` | `static void test_long_blocked_bounded(void **state)` |
| `test_long_path_keeps_host` | function | `tests/test_link_preview.c:106` | `static void test_long_path_keeps_host(void **state)` |
| `test_null_out` | function | `tests/test_link_preview.c:26` | `static void test_null_out(void **state)` |
| `test_relative_resolves_to_absolute` | function | `tests/test_link_preview.c:31` | `static void test_relative_resolves_to_absolute(void **state)` |
| `test_userinfo_and_port_not_host` | function | `tests/test_link_preview.c:42` | `static void test_userinfo_and_port_not_host(void **state)` |
| `local_store` | function | `tests/test_local_store.c:2` | `* TDD suite for local_store (Hito 5 - Zero Knowledge: encrypted local state). * * RED state until src/local_store.c...` |
| `main` | function | `tests/test_local_store.c:193` | `int main(void)` |
| `roundtrip_raw` | function | `tests/test_local_store.c:30` | `static void roundtrip_raw(ls_aead aead)` |
| `tamper_at` | function | `tests/test_local_store.c:85` | `static void tamper_at(size_t off)` |
| `test_derive_key` | function | `tests/test_local_store.c:149` | `static void test_derive_key(void **s)` |
| `test_empty_plaintext` | function | `tests/test_local_store.c:53` | `static void test_empty_plaintext(void **s)` |
| `test_format_errors` | function | `tests/test_local_store.c:166` | `static void test_format_errors(void **s)` |
| `test_nondeterministic` | function | `tests/test_local_store.c:107` | `static void test_nondeterministic(void **s)` |
| `test_null_and_limits` | function | `tests/test_local_store.c:181` | `static void test_null_and_limits(void **s)` |
| `test_passphrase_roundtrip` | function | `tests/test_local_store.c:121` | `static void test_passphrase_roundtrip(void **s)` |
| `test_roundtrip_aes` | function | `tests/test_local_store.c:48` | `static void test_roundtrip_aes(void **s)` |
| `test_roundtrip_chacha` | function | `tests/test_local_store.c:49` | `static void test_roundtrip_chacha(void **s)` |
| `test_tamper_aead_id` | function | `tests/test_local_store.c:103` | `static void test_tamper_aead_id(void **s)` |
| `test_tamper_ciphertext` | function | `tests/test_local_store.c:99` | `static void test_tamper_ciphertext(void **s)` |
| `test_tamper_nonce` | function | `tests/test_local_store.c:101` | `static void test_tamper_nonce(void **s)` |
| `test_tamper_salt` | function | `tests/test_local_store.c:102` | `static void test_tamper_salt(void **s)` |
| `test_tamper_tag` | function | `tests/test_local_store.c:100` | `static void test_tamper_tag(void **s)` |
| `test_wrong_key` | function | `tests/test_local_store.c:67` | `static void test_wrong_key(void **s)` |
| `key_of` | function | `tests/test_mask_cache.c:11` | `static mkc_key key_of(int w, int h, double sigma)` |
| `main` | function | `tests/test_mask_cache.c:158` | `int main(void)` |
| `test_any_field_differs_misses` | function | `tests/test_mask_cache.c:46` | `static void test_any_field_differs_misses(void **state)` |
| `test_clear_and_null_safety` | function | `tests/test_mask_cache.c:133` | `static void test_clear_and_null_safety(void **state)` |
| `test_empty_misses` | function | `tests/test_mask_cache.c:16` | `static void test_empty_misses(void **state)` |
| `test_entry_cap` | function | `tests/test_mask_cache.c:81` | `static void test_entry_cap(void **state)` |
| `test_lru_eviction_by_bytes` | function | `tests/test_mask_cache.c:65` | `static void test_lru_eviction_by_bytes(void **state)` |
| `test_over_budget_and_invalid_fail_closed` | function | `tests/test_mask_cache.c:97` | `static void test_over_budget_and_invalid_fail_closed(void **state)` |
| `test_put_then_get_same_buffer` | function | `tests/test_mask_cache.c:28` | `static void test_put_then_get_same_buffer(void **state)` |
| `test_replace_keeps_one_entry` | function | `tests/test_mask_cache.c:119` | `static void test_replace_keeps_one_entry(void **state)` |
| `main` | function | `tests/test_media_decoder.c:89` | `int main(void)` |
| `test_pacer_backwards_pts_reanchors` | function | `tests/test_media_decoder.c:40` | `static void test_pacer_backwards_pts_reanchors(void **state)` |
| `test_pacer_hostile_pts_bounded` | function | `tests/test_media_decoder.c:69` | `static void test_pacer_hostile_pts_bounded(void **state)` |
| `test_pacer_lag_reanchors` | function | `tests/test_media_decoder.c:52` | `static void test_pacer_lag_reanchors(void **state)` |
| `test_pacer_null_safe` | function | `tests/test_media_decoder.c:84` | `static void test_pacer_null_safe(void **state)` |
| `test_pacer_paces_by_pts_delta` | function | `tests/test_media_decoder.c:28` | `static void test_pacer_paces_by_pts_delta(void **state)` |
| `main` | function | `tests/test_media_frames.c:133` | `int main(int argc, char **argv)` |
| `mem` | struct | `tests/test_media_frames.c:65` | `` |
| `mem_rd` | function | `tests/test_media_frames.c:76` | `static int mem_rd(void *c, void *buf, size_t n)` |
| `mem_wr` | function | `tests/test_media_frames.c:66` | `static int mem_wr(void *c, void *buf, size_t n)` |
| `px` | function | `tests/test_media_frames.c:15` | `static uint8_t *px(uint32_t w, uint32_t h, uint8_t v)` |
| `test_admit_push_at` | function | `tests/test_media_frames.c:21` | `static void test_admit_push_at(void **state)` |
| `test_byte_budget_and_count` | function | `tests/test_media_frames.c:48` | `static void test_byte_budget_and_count(void **state)` |
| `test_decode_real_mp4` | function | `tests/test_media_frames.c:114` | `static void test_decode_real_mp4(void **state)` |
| `test_wire_roundtrip_and_hostile` | function | `tests/test_media_frames.c:82` | `static void test_wire_roundtrip_and_hostile(void **state)` |
| `box` | function | `tests/test_media_probe.c:15` | `static size_t box(uint8_t *p, const char *type, const uint8_t *payload, size_t n)` |
| `ebml` | function | `tests/test_media_probe.c:91` | `static size_t ebml(uint8_t *p, uint32_t id, const uint8_t *payload, size_t n)` |
| `main` | function | `tests/test_media_probe.c:152` | `int main(void)` |
| `make_mp4` | function | `tests/test_media_probe.c:23` | `static size_t make_mp4(uint8_t *out, int v1, uint32_t w, uint32_t h, const char *handler)` |
| `put32` | function | `tests/test_media_probe.c:14` | `static size_t put32(uint8_t *p, uint32_t v)` |
| `test_mp4_hostile_sizes` | function | `tests/test_media_probe.c:76` | `static void test_mp4_hostile_sizes(void **state)` |
| `test_mp4_v0_and_v1` | function | `tests/test_media_probe.c:53` | `static void test_mp4_v0_and_v1(void **state)` |
| `test_not_media` | function | `tests/test_media_probe.c:143` | `static void test_not_media(void **state)` |
| `test_webm` | function | `tests/test_media_probe.c:103` | `static void test_webm(void **state)` |
| `main` | function | `tests/test_msg_port.c:94` | `int main(void)` |
| `test_close_and_gone` | function | `tests/test_msg_port.c:59` | `static void test_close_and_gone(void **state)` |
| `test_parse` | function | `tests/test_msg_port.c:75` | `static void test_parse(void **state)` |
| `test_rejects` | function | `tests/test_msg_port.c:45` | `static void test_rejects(void **state)` |
| `test_retransfer_only_by_holder` | function | `tests/test_msg_port.c:29` | `static void test_retransfer_only_by_holder(void **state)` |
| `test_transfer_then_route_both_ways` | function | `tests/test_msg_port.c:12` | `static void test_transfer_then_route_both_ways(void **state)` |
| `hammer` | function | `tests/test_nav_token.c:75` | `static void *hammer(void *arg)` |
| `main` | function | `tests/test_nav_token.c:98` | `int main(void)` |
| `test_concurrent_refcount` | function | `tests/test_nav_token.c:87` | `static void test_concurrent_refcount(void **state)` |
| `test_new_defaults` | function | `tests/test_nav_token.c:11` | `static void test_new_defaults(void **state)` |
| `test_null_fails_closed` | function | `tests/test_nav_token.c:28` | `static void test_null_fails_closed(void **state)` |
| `test_route` | function | `tests/test_nav_token.c:52` | `static void test_route(void **state)` |
| `test_shared_reference` | function | `tests/test_nav_token.c:39` | `static void test_shared_reference(void **state)` |
| `expect_private` | function | `tests/test_net_guard.c:10` | `static void expect_private(const char *const *ips, size_t n, int want)` |
| `main` | function | `tests/test_net_guard.c:150` | `int main(void)` |
| `test_decide` | function | `tests/test_net_guard.c:124` | `static void test_decide(void **state)` |
| `test_host_is_ip` | function | `tests/test_net_guard.c:112` | `static void test_host_is_ip(void **state)` |
| `test_host_is_local` | function | `tests/test_net_guard.c:93` | `static void test_host_is_local(void **state)` |
| `test_ipv4_embedded_in_ipv6_is_unwrapped` | function | `tests/test_net_guard.c:56` | `static void test_ipv4_embedded_in_ipv6_is_unwrapped(void **state)` |
| `test_ipv4_private_and_special_ranges` | function | `tests/test_net_guard.c:16` | `static void test_ipv4_private_and_special_ranges(void **state)` |
| `test_ipv4_public_edges` | function | `tests/test_net_guard.c:29` | `static void test_ipv4_public_edges(void **state)` |
| `test_ipv6_private_and_special_ranges` | function | `tests/test_net_guard.c:41` | `static void test_ipv6_private_and_special_ranges(void **state)` |
| `test_unclassifiable_fails_closed` | function | `tests/test_net_guard.c:71` | `static void test_unclassifiable_fails_closed(void **state)` |
| `main` | function | `tests/test_net_realm.c:140` | `int main(void)` |
| `test_classify_host_clearnet` | function | `tests/test_net_realm.c:37` | `static void test_classify_host_clearnet(void **state)` |
| `test_classify_host_edges` | function | `tests/test_net_realm.c:54` | `static void test_classify_host_edges(void **state)` |
| `test_classify_host_i2p` | function | `tests/test_net_realm.c:30` | `static void test_classify_host_i2p(void **state)` |
| `test_classify_host_lookalikes` | function | `tests/test_net_realm.c:44` | `static void test_classify_host_lookalikes(void **state)` |
| `test_classify_host_onion` | function | `tests/test_net_realm.c:22` | `static void test_classify_host_onion(void **state)` |
| `test_classify_url` | function | `tests/test_net_realm.c:67` | `static void test_classify_url(void **state)` |
| `test_names` | function | `tests/test_net_realm.c:126` | `static void test_names(void **state)` |
| `test_realm_allows_http` | function | `tests/test_net_realm.c:118` | `static void test_realm_allows_http(void **state)` |
| `test_route_clearnet` | function | `tests/test_net_realm.c:96` | `static void test_route_clearnet(void **state)` |
| `test_route_i2p` | function | `tests/test_net_realm.c:88` | `static void test_route_i2p(void **state)` |
| `test_route_null_blocked` | function | `tests/test_net_realm.c:110` | `static void test_route_null_blocked(void **state)` |
| `test_route_onion` | function | `tests/test_net_realm.c:79` | `static void test_route_onion(void **state)` |
| `_GNU_SOURCE` | macro | `tests/test_os_sandbox.c:14` | `#define _GNU_SOURCE` |
| `main` | function | `tests/test_os_sandbox.c:335` | `int main(void)` |
| `net_ns_inode` | function | `tests/test_os_sandbox.c:304` | `static unsigned long net_ns_inode(void)` |
| `suite` | function | `tests/test_os_sandbox.c:313` | `* suite (it is best-effort defense in depth), and on a host that allows them the  * isolation mus...` |
| `test_harden_allows_permitted_syscall` | function | `tests/test_os_sandbox.c:96` | `static void test_harden_allows_permitted_syscall(void **state)` |
| `test_harden_blocks_exec_mmap` | function | `tests/test_os_sandbox.c:162` | `static void test_harden_blocks_exec_mmap(void **state)` |
| `test_harden_blocks_exec_mprotect` | function | `tests/test_os_sandbox.c:182` | `static void test_harden_blocks_exec_mprotect(void **state)` |
| `test_harden_errno_denies_with_eperm` | function | `tests/test_os_sandbox.c:112` | `static void test_harden_errno_denies_with_eperm(void **state)` |
| `test_harden_kills_denied_syscall` | function | `tests/test_os_sandbox.c:79` | `static void test_harden_kills_denied_syscall(void **state)` |
| `test_harden_kills_io_uring_setup` | function | `tests/test_os_sandbox.c:130` | `static void test_harden_kills_io_uring_setup(void **state)` |
| `test_landlock_abi_present` | function | `tests/test_os_sandbox.c:233` | `static void test_landlock_abi_present(void **state)` |
| `test_landlock_allow_read` | function | `tests/test_os_sandbox.c:257` | `static void test_landlock_allow_read(void **state)` |
| `test_landlock_deny_all` | function | `tests/test_os_sandbox.c:239` | `static void test_landlock_deny_all(void **state)` |
| `test_no_dump_undumpable` | function | `tests/test_os_sandbox.c:214` | `static void test_no_dump_undumpable(void **state)` |
| `test_policy_allows_safe` | function | `tests/test_os_sandbox.c:43` | `static void test_policy_allows_safe(void **state)` |
| `test_policy_denies_dangerous` | function | `tests/test_os_sandbox.c:51` | `static void test_policy_denies_dangerous(void **state)` |
| `test_policy_denies_io_uring` | function | `tests/test_os_sandbox.c:64` | `static void test_policy_denies_io_uring(void **state)` |
| `test_policy_size` | function | `tests/test_os_sandbox.c:71` | `static void test_policy_size(void **state)` |
| `test_prot_allowed_wx` | function | `tests/test_os_sandbox.c:151` | `static void test_prot_allowed_wx(void **state)` |
| `PNG1` | macro | `tests/test_page_load.c:21` | `#define PNG1` |
| `_GNU_SOURCE` | macro | `tests/test_page_load.c:2` | `#define _GNU_SOURCE` |
| `after` | function | `tests/test_page_load.c:91` | `static int after(void *ctx)` |
| `load_with_preview` | function | `tests/test_page_load.c:145` | `static seen load_with_preview(const char *script_src)` |
| `main` | function | `tests/test_page_load.c:222` | `int main(int argc, char **argv)` |
| `n` | type_alias | `tests/test_page_load.c:131` | `typedef struct seen { int n;` |
| `next` | function | `tests/test_page_load.c:37` | `static il_result *next(int fd)` |
| `no_fetch` | function | `tests/test_page_load.c:29` | `static int no_fetch(void *ctx, const char *m, const char *url, const char *b, size_t bl, int *st,...` |
| `note_free` | function | `tests/test_page_load.c:68` | `static void note_free(void *ctx)` |
| `now_s` | function | `tests/test_page_load.c:23` | `static double now_s(void)` |
| `on_preview` | function | `tests/test_page_load.c:134` | `static void on_preview(void *ctx, char *title, pv_view *v)` |
| `seen` | struct | `tests/test_page_load.c:132` | `` |
| `test_a_load_is_cancelled_while_its_script_runs` | function | `tests/test_page_load.c:93` | `static void test_a_load_is_cancelled_while_its_script_runs(void **state)` |
| `test_a_load_returns_the_page` | function | `tests/test_page_load.c:115` | `static void test_a_load_returns_the_page(void **state)` |
| `test_closing_a_loader_never_waits` | function | `tests/test_page_load.c:70` | `static void test_closing_a_loader_never_waits(void **state)` |
| `test_images_arrive_decoded` | function | `tests/test_page_load.c:45` | `static void test_images_arrive_decoded(void **state)` |
| `test_input_job_and_dispose` | function | `tests/test_page_load.c:183` | `static void test_input_job_and_dispose(void **state)` |
| `test_preview_comes_before_the_scripts` | function | `tests/test_page_load.c:170` | `static void test_preview_comes_before_the_scripts(void **state)` |
| `applies` | function | `tests/test_page_view.c:5595` | `* <style>: an extern rule applies (presentation and display:none alike);` |
| `box` | function | `tests/test_page_view.c:4919` | `* registers no box (Wikipedia's `[`/`]` round every reference keep the per-fragment fill);` |
| `box_of_run_with_bg` | function | `tests/test_page_view.c:4510` | `static const pv_box_def *box_of_run_with_bg(const pv_view *v, int bg)` |
| `break` | function | `tests/test_page_view.c:763` | `* block break (from entering <p>);` |
| `collect_elements` | function | `tests/test_page_view.c:5310` | `static void collect_elements(lxb_dom_node_t *n, lxb_dom_element_t **out, size_t *cnt, size_t cap)` |
| `count_empty_lines` | function | `tests/test_page_view.c:4213` | `static int count_empty_lines(const pv_view *v)` |
| `count_inputs` | function | `tests/test_page_view.c:4110` | `static size_t count_inputs(const pv_view *v, int type)` |
| `dropped` | function | `tests/test_page_view.c:429` | `* either flank is dropped (the inter-cell rule above stays). */ static void test_build_table_inli...` |
| `find_image` | function | `tests/test_page_view.c:57` | `static const pv_run *find_image(const pv_view *v, const char *src)` |
| `find_input` | function | `tests/test_page_view.c:3984` | `static const pv_run *find_input(const pv_view *v, const char *name)` |
| `find_link` | function | `tests/test_page_view.c:75` | `static const pv_run *find_link(const pv_view *v, const char *href)` |
| `find_sub` | function | `tests/test_page_view.c:48` | `static const pv_run *find_sub(const pv_view *v, const char *sub)` |
| `find_svg` | function | `tests/test_page_view.c:83` | `static const pv_run *find_svg(const pv_view *v)` |
| `find_text` | function | `tests/test_page_view.c:39` | `static const pv_run *find_text(const pv_view *v, const char *text)` |
| `find_video` | function | `tests/test_page_view.c:66` | `static const pv_run *find_video(const pv_view *v, const char *src)` |
| `float_id` | function | `tests/test_page_view.c:1911` | `* A run inside a float nested in another float reports the inner element as * float_id (unchanged) plus the outer...` |
| `form` | function | `tests/test_page_view.c:4050` | `* invisible PV_IN_SUBMIT_BOX proxy carries the form (spec/page_view.md). */ assert_non_null(find_text(v, "Log in"));` |
| `height` | function | `tests/test_page_view.c:5569` | `* real height (jkanime's donghuas/ovas panes are display:none, yet all their  * thumbnails flowed...` |
| `ids_probe` | struct | `tests/test_page_view.c:1661` | `` |
| `ids_probe_fn` | function | `tests/test_page_view.c:1662` | `static dom_node_id ids_probe_fn(void *ctx, const void *native)` |
| `it` | function | `tests/test_page_view.c:694` | `* the rest of the row share it (so an overflowing table degrades to one row per * line, not one blob). */...` |
| `line` | function | `tests/test_page_view.c:2380` | `* contiguous item run and dropped every cell onto its own line (Wikipedia's sister  * projects ta...` |
| `main` | function | `tests/test_page_view.c:6403` | `int main(void)` |
| `margin` | function | `tests/test_page_view.c:4640` | `* inline box of its own that carries the margin (CSS 2.1 12.1: the pseudo is a box whose  * style...` |
| `ordinal` | function | `tests/test_page_view.c:2213` | `* cont_item ordinal (they are one flex/grid item and must flow together in one * cell);` |
| `parse` | function | `tests/test_page_view.c:31` | `static hp_document *parse(const char *html)` |
| `reverted` | function | `tests/test_page_view.c:5555` | `* behavior of treating inline display:none as visible when JS is off * was reverted (commit 897f414 regression)...` |
| `run_with_text` | function | `tests/test_page_view.c:4580` | `static const pv_run *run_with_text(const pv_view *v, const char *text)` |
| `scales` | function | `tests/test_page_view.c:5471` | `* value the UA rule scales (tanda 19). */ static void test_build_heading_own_relative_size_replac...` |
| `short` | function | `tests/test_page_view.c:2097` | `* heading came out two thirds short (and its UA margin with it, once it had a box). */ static voi...` |
| `size` | function | `tests/test_page_view.c:832` | `* size (~100px) instead of the CSS 40px, blowing up flex rows (slashdot socials). */ static void ...` |
| `table` | function | `tests/test_page_view.c:6360` | `* table (the cache replays the root matcher), and must equal the uncached build. */ static void t...` |
| `test_after_box_on_empty_element` | function | `tests/test_page_view.c:5018` | `static void test_after_box_on_empty_element(void **state)` |
| `test_after_content_stays_in_flex_item` | function | `tests/test_page_view.c:4995` | `static void test_after_content_stays_in_flex_item(void **state)` |
| `test_append_copies_fields` | function | `tests/test_page_view.c:102` | `static void test_append_copies_fields(void **state)` |
| `test_append_image_copies_fields` | function | `tests/test_page_view.c:129` | `static void test_append_image_copies_fields(void **state)` |
| `test_append_image_null_args` | function | `tests/test_page_view.c:145` | `static void test_append_image_null_args(void **state)` |
| `test_append_null_args` | function | `tests/test_page_view.c:209` | `static void test_append_null_args(void **state)` |
| `test_append_transcodes_cp1252_quotes` | function | `tests/test_page_view.c:181` | `static void test_append_transcodes_cp1252_quotes(void **state)` |
| `test_append_transcodes_latin1` | function | `tests/test_page_view.c:160` | `static void test_append_transcodes_latin1(void **state)` |
| `test_append_transcodes_word` | function | `tests/test_page_view.c:170` | `static void test_append_transcodes_word(void **state)` |
| `test_append_undefined_cp1252_is_qmark` | function | `tests/test_page_view.c:191` | `static void test_append_undefined_cp1252_is_qmark(void **state)` |
| `test_append_valid_utf8_passthrough` | function | `tests/test_page_view.c:201` | `static void test_append_valid_utf8_passthrough(void **state)` |
| `test_append_video_copies_fields` | function | `tests/test_page_view.c:6148` | `static void test_append_video_copies_fields(void **state)` |
| `test_append_video_no_poster` | function | `tests/test_page_view.c:6167` | `static void test_append_video_no_poster(void **state)` |
| `test_append_video_null_args` | function | `tests/test_page_view.c:6183` | `static void test_append_video_null_args(void **state)` |
| `test_author_list_padding_replaces_ua_indent` | function | `tests/test_page_view.c:5628` | `static void test_author_list_padding_replaces_ua_indent(void **state)` |
| `test_before_box_before_text` | function | `tests/test_page_view.c:4888` | `static void test_before_box_before_text(void **state)` |
| `test_before_box_on_empty_element` | function | `tests/test_page_view.c:4742` | `static void test_before_box_on_empty_element(void **state)` |
| `test_before_box_on_host_with_only_element_children` | function | `tests/test_page_view.c:4761` | `static void test_before_box_on_host_with_only_element_children(void **state)` |
| `test_before_rides_float_and_container` | function | `tests/test_page_view.c:5653` | `static void test_before_rides_float_and_container(void **state)` |
| `test_block_inside_inline_block_in_line` | function | `tests/test_page_view.c:5751` | `static void test_block_inside_inline_block_in_line(void **state)` |
| `test_body_background_propagates_to_canvas` | function | `tests/test_page_view.c:4780` | `static void test_body_background_propagates_to_canvas(void **state)` |
| `test_box_defaults_and_setter` | function | `tests/test_page_view.c:3271` | `static void test_box_defaults_and_setter(void **state)` |
| `test_box_min_width_zero_is_declared` | function | `tests/test_page_view.c:4461` | `static void test_box_min_width_zero_is_declared(void **state)` |
| `test_br_continuation_flag` | function | `tests/test_page_view.c:4256` | `static void test_br_continuation_flag(void **state)` |
| `test_br_opening_line_is_empty_line` | function | `tests/test_page_view.c:4225` | `static void test_br_opening_line_is_empty_line(void **state)` |
| `test_build_abs_child_is_not_a_flex_item` | function | `tests/test_page_view.c:3023` | `static void test_build_abs_child_is_not_a_flex_item(void **state)` |
| `test_build_absolute_inside_float_escapes` | function | `tests/test_page_view.c:2060` | `static void test_build_absolute_inside_float_escapes(void **state)` |
| `test_build_anon_inline_block_row_wraps` | function | `tests/test_page_view.c:1732` | `static void test_build_anon_inline_block_row_wraps(void **state)` |
| `test_build_anon_row_word_space_gap` | function | `tests/test_page_view.c:1694` | `static void test_build_anon_row_word_space_gap(void **state)` |
| `test_build_audio_as_video_kind` | function | `tests/test_page_view.c:6277` | `static void test_build_audio_as_video_kind(void **state)` |
| `test_build_author_color` | function | `tests/test_page_view.c:1446` | `static void test_build_author_color(void **state)` |
| `test_build_bgcolor_attr_fallback` | function | `tests/test_page_view.c:642` | `static void test_build_bgcolor_attr_fallback(void **state)` |
| `test_build_block_break_between_paragraphs` | function | `tests/test_page_view.c:731` | `static void test_build_block_break_between_paragraphs(void **state)` |
| `test_build_box_leaf_inline` | function | `tests/test_page_view.c:3236` | `static void test_build_box_leaf_inline(void **state)` |
| `test_build_box_tree_empty_no_box` | function | `tests/test_page_view.c:3972` | `static void test_build_box_tree_empty_no_box(void **state)` |
| `test_build_box_tree_textless_wrapper` | function | `tests/test_page_view.c:3880` | `static void test_build_box_tree_textless_wrapper(void **state)` |
| `test_build_boxdeco_border_padding` | function | `tests/test_page_view.c:3423` | `static void test_build_boxdeco_border_padding(void **state)` |
| `test_build_boxdeco_defaults_no_box` | function | `tests/test_page_view.c:3786` | `static void test_build_boxdeco_defaults_no_box(void **state)` |
| `test_build_boxdeco_dims_alone_trigger_box` | function | `tests/test_page_view.c:3681` | `static void test_build_boxdeco_dims_alone_trigger_box(void **state)` |
| `test_build_boxdeco_fit_content_height_is_auto` | function | `tests/test_page_view.c:3383` | `static void test_build_boxdeco_fit_content_height_is_auto(void **state)` |
| `test_build_boxdeco_h_margin_alone_creates_box` | function | `tests/test_page_view.c:3302` | `static void test_build_boxdeco_h_margin_alone_creates_box(void **state)` |
| `test_build_boxdeco_h_margin_zero_auto_no_box` | function | `tests/test_page_view.c:3322` | `static void test_build_boxdeco_h_margin_zero_auto_no_box(void **state)` |
| `test_build_boxdeco_min_content_height_is_auto` | function | `tests/test_page_view.c:3405` | `static void test_build_boxdeco_min_content_height_is_auto(void **state)` |
| `test_build_boxdeco_shadow_outline` | function | `tests/test_page_view.c:3579` | `static void test_build_boxdeco_shadow_outline(void **state)` |
| `test_build_boxdeco_shared_id_within_block` | function | `tests/test_page_view.c:3818` | `static void test_build_boxdeco_shared_id_within_block(void **state)` |
| `test_build_boxdeco_sibling_blocks_distinct_ids` | function | `tests/test_page_view.c:3800` | `static void test_build_boxdeco_sibling_blocks_distinct_ids(void **state)` |
| `test_build_boxdeco_visibility_overflow_cursor` | function | `tests/test_page_view.c:3602` | `static void test_build_boxdeco_visibility_overflow_cursor(void **state)` |
| `test_build_boxdef_carries_node_id` | function | `tests/test_page_view.c:3346` | `static void test_build_boxdef_carries_node_id(void **state)` |
| `test_build_caret_color_inherited` | function | `tests/test_page_view.c:6124` | `static void test_build_caret_color_inherited(void **state)` |
| `test_build_closed_dialog_hidden` | function | `tests/test_page_view.c:2332` | `static void test_build_closed_dialog_hidden(void **state)` |
| `test_build_combinator_selectors` | function | `tests/test_page_view.c:1578` | `static void test_build_combinator_selectors(void **state)` |
| `test_build_component_custom_props` | function | `tests/test_page_view.c:5504` | `static void test_build_component_custom_props(void **state)` |
| `test_build_cont_item_identity` | function | `tests/test_page_view.c:2215` | `static void test_build_cont_item_identity(void **state)` |
| `test_build_container_registry_holds_a_real_page` | function | `tests/test_page_view.c:2825` | `static void test_build_container_registry_holds_a_real_page(void **state)` |
| `test_build_content_visibility_hidden_folds` | function | `tests/test_page_view.c:6079` | `static void test_build_content_visibility_hidden_folds(void **state)` |
| `test_build_control_without_form` | function | `tests/test_page_view.c:5091` | `static void test_build_control_without_form(void **state)` |
| `test_build_css_bold_and_inline_wins` | function | `tests/test_page_view.c:5448` | `static void test_build_css_bold_and_inline_wins(void **state)` |
| `test_build_cursor_alone_triggers_box` | function | `tests/test_page_view.c:3626` | `static void test_build_cursor_alone_triggers_box(void **state)` |
| `test_build_display_inherit_contents` | function | `tests/test_page_view.c:2281` | `static void test_build_display_inherit_contents(void **state)` |
| `test_build_display_none_hidden` | function | `tests/test_page_view.c:5543` | `static void test_build_display_none_hidden(void **state)` |
| `test_build_empty_box_gets_run_and_box` | function | `tests/test_page_view.c:3497` | `static void test_build_empty_box_gets_run_and_box(void **state)` |
| `test_build_empty_document` | function | `tests/test_page_view.c:1410` | `static void test_build_empty_document(void **state)` |
| `test_build_empty_flex_grow_spacer` | function | `tests/test_page_view.c:1228` | `static void test_build_empty_flex_grow_spacer(void **state)` |
| `test_build_flex_anchor_is_its_own_block` | function | `tests/test_page_view.c:2121` | `static void test_build_flex_anchor_is_its_own_block(void **state)` |
| `test_build_flex_container` | function | `tests/test_page_view.c:1616` | `static void test_build_flex_container(void **state)` |
| `test_build_flex_container_from_sheet` | function | `tests/test_page_view.c:3124` | `static void test_build_flex_container_from_sheet(void **state)` |
| `test_build_flex_item_values` | function | `tests/test_page_view.c:1804` | `static void test_build_flex_item_values(void **state)` |
| `test_build_flex_whitespace_not_item` | function | `tests/test_page_view.c:2137` | `static void test_build_flex_whitespace_not_item(void **state)` |
| `test_build_flex_wrap_align_row_gap` | function | `tests/test_page_view.c:1763` | `static void test_build_flex_wrap_align_row_gap(void **state)` |
| `test_build_float_ignored_in_flex_item` | function | `tests/test_page_view.c:2693` | `static void test_build_float_ignored_in_flex_item(void **state)` |
| `test_build_float_outermost_founder` | function | `tests/test_page_view.c:1914` | `static void test_build_float_outermost_founder(void **state)` |
| `test_build_float_threading` | function | `tests/test_page_view.c:1868` | `static void test_build_float_threading(void **state)` |
| `test_build_float_widthless_stays_unset` | function | `tests/test_page_view.c:1172` | `static void test_build_float_widthless_stays_unset(void **state)` |
| `test_build_flow_table_row_is_one_block` | function | `tests/test_page_view.c:3539` | `static void test_build_flow_table_row_is_one_block(void **state)` |
| `test_build_font_family_one_property` | function | `tests/test_page_view.c:2309` | `static void test_build_font_family_one_property(void **state)` |
| `test_build_font_list_inherits` | function | `tests/test_page_view.c:2953` | `static void test_build_font_list_inherits(void **state)` |
| `test_build_fontface_hash` | function | `tests/test_page_view.c:2550` | `static void test_build_fontface_hash(void **state)` |
| `test_build_form_post_and_hidden` | function | `tests/test_page_view.c:4027` | `static void test_build_form_post_and_hidden(void **state)` |
| `test_build_frame_with_only_oof_content_keeps_box` | function | `tests/test_page_view.c:3908` | `static void test_build_frame_with_only_oof_content_keeps_box(void **state)` |
| `test_build_generic_mono_default_size` | function | `tests/test_page_view.c:1036` | `static void test_build_generic_mono_default_size(void **state)` |
| `test_build_grid_autofill_marker` | function | `tests/test_page_view.c:2530` | `static void test_build_grid_autofill_marker(void **state)` |
| `test_build_grid_columns_from_sheet` | function | `tests/test_page_view.c:3146` | `static void test_build_grid_columns_from_sheet(void **state)` |
| `test_build_grid_container` | function | `tests/test_page_view.c:2510` | `static void test_build_grid_container(void **state)` |
| `test_build_hbox_container_width_never_seeds_items` | function | `tests/test_page_view.c:2031` | `static void test_build_hbox_container_width_never_seeds_items(void **state)` |
| `test_build_hbox_margin_above_container_merges` | function | `tests/test_page_view.c:2011` | `static void test_build_hbox_margin_above_container_merges(void **state)` |
| `test_build_heading_level` | function | `tests/test_page_view.c:248` | `static void test_build_heading_level(void **state)` |
| `test_build_iframe_display_none_hidden` | function | `tests/test_page_view.c:6344` | `static void test_build_iframe_display_none_hidden(void **state)` |
| `test_build_iframe_emits_navigable_link` | function | `tests/test_page_view.c:6291` | `static void test_build_iframe_emits_navigable_link(void **state)` |
| `test_build_iframe_without_src_ignored` | function | `tests/test_page_view.c:6331` | `static void test_build_iframe_without_src_ignored(void **state)` |
| `test_build_image_auto_size_keeps_attr` | function | `tests/test_page_view.c:1208` | `static void test_build_image_auto_size_keeps_attr(void **state)` |
| `test_build_image_css_size_overrides_attr` | function | `tests/test_page_view.c:1191` | `static void test_build_image_css_size_overrides_attr(void **state)` |
| `test_build_image_in_skipped_subtree_ignored` | function | `tests/test_page_view.c:1246` | `static void test_build_image_in_skipped_subtree_ignored(void **state)` |
| `test_build_image_no_src_and_no_srcset_ignored` | function | `tests/test_page_view.c:1395` | `static void test_build_image_no_src_and_no_srcset_ignored(void **state)` |
| `test_build_image_plain_src_wins_over_srcset` | function | `tests/test_page_view.c:1352` | `static void test_build_image_plain_src_wins_over_srcset(void **state)` |
| `test_build_image_px_and_tracking_dims` | function | `tests/test_page_view.c:807` | `static void test_build_image_px_and_tracking_dims(void **state)` |
| `test_build_image_rendering_inherited` | function | `tests/test_page_view.c:6105` | `static void test_build_image_rendering_inherited(void **state)` |
| `test_build_image_srcset_data_url_not_truncated_at_comma` | function | `tests/test_page_view.c:1380` | `static void test_build_image_srcset_data_url_not_truncated_at_comma(void **state)` |
| `test_build_image_srcset_fallback_when_no_src` | function | `tests/test_page_view.c:1336` | `static void test_build_image_srcset_fallback_when_no_src(void **state)` |
| `test_build_image_srcset_single_no_descriptor` | function | `tests/test_page_view.c:1367` | `static void test_build_image_srcset_single_no_descriptor(void **state)` |
| `test_build_image_unknown_dims` | function | `tests/test_page_view.c:792` | `static void test_build_image_unknown_dims(void **state)` |
| `test_build_image_with_dims` | function | `tests/test_page_view.c:775` | `static void test_build_image_with_dims(void **state)` |
| `test_build_image_without_src_dims_emit_broken` | function | `tests/test_page_view.c:1319` | `static void test_build_image_without_src_dims_emit_broken(void **state)` |
| `test_build_image_without_src_ignored` | function | `tests/test_page_view.c:1288` | `static void test_build_image_without_src_ignored(void **state)` |
| `test_build_img_css_auto_beats_attributes` | function | `tests/test_page_view.c:990` | `static void test_build_img_css_auto_beats_attributes(void **state)` |
| `test_build_img_loading_lazy_is_recorded` | function | `tests/test_page_view.c:2646` | `static void test_build_img_loading_lazy_is_recorded(void **state)` |
| `test_build_inline_block_row_alignment` | function | `tests/test_page_view.c:2622` | `static void test_build_inline_block_row_alignment(void **state)` |
| `test_build_inline_block_row_ignores_oof_child` | function | `tests/test_page_view.c:2765` | `static void test_build_inline_block_row_ignores_oof_child(void **state)` |
| `test_build_inline_emphasis` | function | `tests/test_page_view.c:265` | `static void test_build_inline_emphasis(void **state)` |
| `test_build_inline_flex_is_inline_level` | function | `tests/test_page_view.c:2789` | `static void test_build_inline_flex_is_inline_level(void **state)` |
| `test_build_inline_link_no_break_within_paragraph` | function | `tests/test_page_view.c:757` | `static void test_build_inline_link_no_break_within_paragraph(void **state)` |
| `test_build_inline_whitespace_kept` | function | `tests/test_page_view.c:2193` | `static void test_build_inline_whitespace_kept(void **state)` |
| `test_build_input_bare_chrome` | function | `tests/test_page_view.c:2671` | `static void test_build_input_bare_chrome(void **state)` |
| `test_build_input_keeps_ua_field_background` | function | `tests/test_page_view.c:2713` | `static void test_build_input_keeps_ua_field_background(void **state)` |
| `test_build_input_own_box_and_placeholder` | function | `tests/test_page_view.c:2738` | `static void test_build_input_own_box_and_placeholder(void **state)` |
| `test_build_intrinsic_width_flag` | function | `tests/test_page_view.c:2879` | `static void test_build_intrinsic_width_flag(void **state)` |
| `test_build_link_with_href` | function | `tests/test_page_view.c:712` | `static void test_build_link_with_href(void **state)` |
| `test_build_live_iframe_is_a_sized_replaced_run` | function | `tests/test_page_view.c:6311` | `static void test_build_live_iframe_is_a_sized_replaced_run(void **state)` |
| `test_build_live_uses_resolver_ids` | function | `tests/test_page_view.c:1671` | `static void test_build_live_uses_resolver_ids(void **state)` |
| `test_build_lone_float_container_is_row_item` | function | `tests/test_page_view.c:2851` | `static void test_build_lone_float_container_is_row_item(void **state)` |
| `test_build_long_class_attribute_keeps_classes` | function | `tests/test_page_view.c:2575` | `static void test_build_long_class_attribute_keeps_classes(void **state)` |
| `test_build_nested_table_not_flattened` | function | `tests/test_page_view.c:663` | `static void test_build_nested_table_not_flattened(void **state)` |
| `test_build_node_id_matches_dom_index` | function | `tests/test_page_view.c:5990` | `static void test_build_node_id_matches_dom_index(void **state)` |
| `test_build_noscript_hidden_when_js_on` | function | `tests/test_page_view.c:1275` | `static void test_build_noscript_hidden_when_js_on(void **state)` |
| `test_build_noscript_shown_when_js_off` | function | `tests/test_page_view.c:1262` | `static void test_build_noscript_shown_when_js_off(void **state)` |
| `test_build_null_args` | function | `tests/test_page_view.c:226` | `static void test_build_null_args(void **state)` |
| `test_build_oof_flag_badges_idiom` | function | `tests/test_page_view.c:3104` | `static void test_build_oof_flag_badges_idiom(void **state)` |
| `test_build_oof_flag_via_cascade` | function | `tests/test_page_view.c:3080` | `static void test_build_oof_flag_via_cascade(void **state)` |
| `test_build_oof_image_carries_block_id` | function | `tests/test_page_view.c:1946` | `static void test_build_oof_image_carries_block_id(void **state)` |
| `test_build_ordered_and_nested_list` | function | `tests/test_page_view.c:324` | `static void test_build_ordered_and_nested_list(void **state)` |
| `test_build_plain_text` | function | `tests/test_page_view.c:235` | `static void test_build_plain_text(void **state)` |
| `test_build_pointer_events_on_box` | function | `tests/test_page_view.c:6060` | `static void test_build_pointer_events_on_box(void **state)` |
| `test_build_pre_inherited_by_child_blocks` | function | `tests/test_page_view.c:904` | `static void test_build_pre_inherited_by_child_blocks(void **state)` |
| `test_build_pre_trailing_newline_breaks` | function | `tests/test_page_view.c:882` | `static void test_build_pre_trailing_newline_breaks(void **state)` |
| `test_build_pseudo_classes_and_siblings` | function | `tests/test_page_view.c:5163` | `static void test_build_pseudo_classes_and_siblings(void **state)` |
| `test_build_reader_skips_boilerplate` | function | `tests/test_page_view.c:5946` | `static void test_build_reader_skips_boilerplate(void **state)` |
| `test_build_root_element_style_inherits` | function | `tests/test_page_view.c:2985` | `static void test_build_root_element_style_inherits(void **state)` |
| `test_build_root_font_size_is_overridable` | function | `tests/test_page_view.c:3003` | `static void test_build_root_font_size_is_overridable(void **state)` |
| `test_build_search_form_get` | function | `tests/test_page_view.c:3994` | `static void test_build_search_form_get(void **state)` |
| `test_build_select_defaults_to_first_option` | function | `tests/test_page_view.c:5074` | `static void test_build_select_defaults_to_first_option(void **state)` |
| `test_build_select_shows_selected_option` | function | `tests/test_page_view.c:5035` | `static void test_build_select_shows_selected_option(void **state)` |
| `test_build_skips_script_and_style` | function | `tests/test_page_view.c:743` | `static void test_build_skips_script_and_style(void **state)` |
| `test_build_sourceless_video_keeps_its_box` | function | `tests/test_page_view.c:3932` | `static void test_build_sourceless_video_keeps_its_box(void **state)` |
| `test_build_space_after_leading_float_img_dropped` | function | `tests/test_page_view.c:932` | `static void test_build_space_after_leading_float_img_dropped(void **state)` |
| `test_build_style_cache_distinct_siblings` | function | `tests/test_page_view.c:5286` | `static void test_build_style_cache_distinct_siblings(void **state)` |
| `test_build_styled_external_css` | function | `tests/test_page_view.c:5599` | `static void test_build_styled_external_css(void **state)` |
| `test_build_svg_css_stroke_inherited` | function | `tests/test_page_view.c:2917` | `static void test_build_svg_css_stroke_inherited(void **state)` |
| `test_build_svg_fills_border_box_ancestor` | function | `tests/test_page_view.c:1107` | `static void test_build_svg_fills_border_box_ancestor(void **state)` |
| `test_build_svg_no_ancestor_width_unset` | function | `tests/test_page_view.c:1127` | `static void test_build_svg_no_ancestor_width_unset(void **state)` |
| `test_build_table_cell_author_styles` | function | `tests/test_page_view.c:5226` | `static void test_build_table_cell_author_styles(void **state)` |
| `test_build_table_cellless_display_table_is_not_nested` | function | `tests/test_page_view.c:2438` | `static void test_build_table_cellless_display_table_is_not_nested(void **state)` |
| `test_build_table_colspan_rowspan` | function | `tests/test_page_view.c:2464` | `static void test_build_table_colspan_rowspan(void **state)` |
| `test_build_table_flattens_cell` | function | `tests/test_page_view.c:455` | `static void test_build_table_flattens_cell(void **state)` |
| `test_build_table_grid` | function | `tests/test_page_view.c:347` | `static void test_build_table_grid(void **state)` |
| `test_build_table_intercell_whitespace_dropped` | function | `tests/test_page_view.c:387` | `static void test_build_table_intercell_whitespace_dropped(void **state)` |
| `test_build_text_align_and_font_size` | function | `tests/test_page_view.c:5378` | `static void test_build_text_align_and_font_size(void **state)` |
| `test_build_text_balance_inherits` | function | `tests/test_page_view.c:2938` | `static void test_build_text_balance_inherits(void **state)` |
| `test_build_text_decoration` | function | `tests/test_page_view.c:5425` | `static void test_build_text_decoration(void **state)` |
| `test_build_text_overflow_and_word_break` | function | `tests/test_page_view.c:3726` | `static void test_build_text_overflow_and_word_break(void **state)` |
| `test_build_textarea_value` | function | `tests/test_page_view.c:4091` | `static void test_build_textarea_value(void **state)` |
| `test_build_two_forms_distinct_groups` | function | `tests/test_page_view.c:5104` | `static void test_build_two_forms_distinct_groups(void **state)` |
| `test_build_ua_mono_and_italic_tags` | function | `tests/test_page_view.c:851` | `static void test_build_ua_mono_and_italic_tags(void **state)` |
| `test_build_unordered_list` | function | `tests/test_page_view.c:306` | `static void test_build_unordered_list(void **state)` |
| `test_build_video_fallback_suppressed` | function | `tests/test_page_view.c:6251` | `static void test_build_video_fallback_suppressed(void **state)` |
| `test_build_video_source_type_preference` | function | `tests/test_page_view.c:6233` | `static void test_build_video_source_type_preference(void **state)` |
| `test_build_video_uses_source_child` | function | `tests/test_page_view.c:6213` | `static void test_build_video_uses_source_child(void **state)` |
| `test_build_video_with_source` | function | `tests/test_page_view.c:6193` | `static void test_build_video_with_source(void **state)` |
| `test_build_video_without_src_ignored` | function | `tests/test_page_view.c:6266` | `static void test_build_video_without_src_ignored(void **state)` |
| `test_build_zero_padding_is_not_a_box` | function | `tests/test_page_view.c:3522` | `static void test_build_zero_padding_is_not_a_box(void **state)` |
| `test_button_content_flows` | function | `tests/test_page_view.c:4132` | `static void test_button_content_flows(void **state)` |
| `test_button_icon_invents_no_label` | function | `tests/test_page_view.c:4117` | `static void test_button_icon_invents_no_label(void **state)` |
| `test_button_submit_proxy` | function | `tests/test_page_view.c:4146` | `static void test_button_submit_proxy(void **state)` |
| `test_button_ua_face_loses_to_author` | function | `tests/test_page_view.c:4171` | `static void test_button_ua_face_loses_to_author(void **state)` |
| `test_checked_boolean_attribute_is_detected` | function | `tests/test_page_view.c:4557` | `static void test_checked_boolean_attribute_is_detected(void **state)` |
| `test_container_defaults` | function | `tests/test_page_view.c:3185` | `static void test_container_defaults(void **state)` |
| `test_counters_mediawiki_counter_set_sections` | function | `tests/test_page_view.c:4614` | `static void test_counters_mediawiki_counter_set_sections(void **state)` |
| `test_empty_oof_button_keeps_blanks_collapsed` | function | `tests/test_page_view.c:3485` | `static void test_empty_oof_button_keeps_blanks_collapsed(void **state)` |
| `test_flex_item_inline_is_blockified` | function | `tests/test_page_view.c:4481` | `static void test_flex_item_inline_is_blockified(void **state)` |
| `test_float_inner_blocks_keep_breaks` | function | `tests/test_page_view.c:4308` | `static void test_float_inner_blocks_keep_breaks(void **state)` |
| `test_float_pct_width_resolves_once` | function | `tests/test_page_view.c:4683` | `static void test_float_pct_width_resolves_once(void **state)` |
| `test_free_null_and_double` | function | `tests/test_page_view.c:217` | `static void test_free_null_and_double(void **state)` |
| `test_gradient_text_runs` | function | `tests/test_page_view.c:1500` | `static void test_gradient_text_runs(void **state)` |
| `test_grid_line_placement_nested_container_item` | function | `tests/test_page_view.c:4373` | `static void test_grid_line_placement_nested_container_item(void **state)` |
| `test_grid_line_placement_plain_item` | function | `tests/test_page_view.c:4348` | `static void test_grid_line_placement_plain_item(void **state)` |
| `test_hidden_attribute_is_display_none` | function | `tests/test_page_view.c:4325` | `static void test_hidden_attribute_is_display_none(void **state)` |
| `test_hidden_controls_and_empty_button` | function | `tests/test_page_view.c:3456` | `static void test_hidden_controls_and_empty_button(void **state)` |
| `test_hidden_input_keeps_block_break` | function | `tests/test_page_view.c:4067` | `static void test_hidden_input_keeps_block_break(void **state)` |
| `test_inline_level_tag_list_stays_in_line` | function | `tests/test_page_view.c:5684` | `static void test_inline_level_tag_list_stays_in_line(void **state)` |
| `test_inline_pseudo_registers_no_box` | function | `tests/test_page_view.c:4922` | `static void test_inline_pseudo_registers_no_box(void **state)` |
| `test_link_color_inherit` | function | `tests/test_page_view.c:4527` | `static void test_link_color_inherit(void **state)` |
| `test_marker_only_for_list_item_display` | function | `tests/test_page_view.c:5712` | `static void test_marker_only_for_list_item_display(void **state)` |
| `test_mask_reaches_the_box` | function | `tests/test_page_view.c:4825` | `static void test_mask_reaches_the_box(void **state)` |
| `test_new_is_empty` | function | `tests/test_page_view.c:93` | `static void test_new_is_empty(void **state)` |
| `test_oof_before_text_not_left_on_host_box` | function | `tests/test_page_view.c:4866` | `static void test_oof_before_text_not_left_on_host_box(void **state)` |
| `test_pct_padding_generates_box` | function | `tests/test_page_view.c:4541` | `static void test_pct_padding_generates_box(void **state)` |
| `test_phrasing_ua_faces` | function | `tests/test_page_view.c:4193` | `static void test_phrasing_ua_faces(void **state)` |
| `test_pseudo_after_on_element_with_children` | function | `tests/test_page_view.c:5827` | `static void test_pseudo_after_on_element_with_children(void **state)` |
| `test_pseudo_after_on_whitespace_only_no_run` | function | `tests/test_page_view.c:5905` | `static void test_pseudo_after_on_whitespace_only_no_run(void **state)` |
| `test_pseudo_before_escape_end_to_end` | function | `tests/test_page_view.c:5892` | `static void test_pseudo_before_escape_end_to_end(void **state)` |
| `test_pseudo_before_fires_with_nested_text` | function | `tests/test_page_view.c:5919` | `static void test_pseudo_before_fires_with_nested_text(void **state)` |
| `test_pseudo_before_on_element_with_children` | function | `tests/test_page_view.c:5812` | `static void test_pseudo_before_on_element_with_children(void **state)` |
| `test_pseudo_before_on_empty` | function | `tests/test_page_view.c:5799` | `static void test_pseudo_before_on_empty(void **state)` |
| `test_pseudo_before_on_textless_subtree` | function | `tests/test_page_view.c:5876` | `static void test_pseudo_before_on_textless_subtree(void **state)` |
| `test_pseudo_both_before_and_after` | function | `tests/test_page_view.c:5842` | `static void test_pseudo_both_before_and_after(void **state)` |
| `test_pseudo_content_inherits_color` | function | `tests/test_page_view.c:4975` | `static void test_pseudo_content_inherits_color(void **state)` |
| `test_pseudo_display_none_generates_nothing` | function | `tests/test_page_view.c:4904` | `static void test_pseudo_display_none_generates_nothing(void **state)` |
| `test_pseudo_no_content_no_run` | function | `tests/test_page_view.c:5932` | `static void test_pseudo_no_content_no_run(void **state)` |
| `test_root_insets` | function | `tests/test_page_view.c:2602` | `static void test_root_insets(void **state)` |
| `test_set_color_model` | function | `tests/test_page_view.c:1424` | `static void test_set_color_model(void **state)` |
| `test_set_node_id_model` | function | `tests/test_page_view.c:5974` | `static void test_set_node_id_model(void **state)` |
| `test_set_text_style_model` | function | `tests/test_page_view.c:6029` | `static void test_set_text_style_model(void **state)` |
| `test_style_path_matches_uncached_chain` | function | `tests/test_page_view.c:5318` | `static void test_style_path_matches_uncached_chain(void **state)` |
| `test_svg_append_root_attrs` | function | `tests/test_page_view.c:2900` | `static void test_svg_append_root_attrs(void **state)` |
| `test_text_fill_color_runs` | function | `tests/test_page_view.c:1532` | `static void test_text_fill_color_runs(void **state)` |
| `unset` | function | `tests/test_page_view.c:1087` | `* unset (-1) so the render step derives it from the viewBox aspect. */ static void test_build_svg...` |
| `main` | function | `tests/test_pdf_export.c:290` | `int main(void)` |
| `pagination` | function | `tests/test_pdf_export.c:8` | `* deterministic pagination (single/multi page, no row splitting, oversized row,  * gap preservati...` |
| `test_basename_all_separators_fall_back` | function | `tests/test_pdf_export.c:105` | `static void test_basename_all_separators_fall_back(void **state)` |
| `test_basename_collapses_underscores` | function | `tests/test_pdf_export.c:72` | `static void test_basename_collapses_underscores(void **state)` |
| `test_basename_control_bytes_mapped` | function | `tests/test_pdf_export.c:79` | `static void test_basename_control_bytes_mapped(void **state)` |
| `test_basename_dotdot_only_falls_back` | function | `tests/test_pdf_export.c:57` | `static void test_basename_dotdot_only_falls_back(void **state)` |
| `test_basename_empty_and_null_fall_back` | function | `tests/test_pdf_export.c:96` | `static void test_basename_empty_and_null_fall_back(void **state)` |
| `test_basename_length_bound` | function | `tests/test_pdf_export.c:112` | `static void test_basename_length_bound(void **state)` |
| `test_basename_maps_spaces_and_reserved` | function | `tests/test_pdf_export.c:31` | `static void test_basename_maps_spaces_and_reserved(void **state)` |
| `test_basename_neutralizes_traversal` | function | `tests/test_pdf_export.c:49` | `static void test_basename_neutralizes_traversal(void **state)` |
| `test_basename_non_ascii_mapped` | function | `tests/test_pdf_export.c:87` | `static void test_basename_non_ascii_mapped(void **state)` |
| `test_basename_null_out_and_zero_size` | function | `tests/test_pdf_export.c:123` | `static void test_basename_null_out_and_zero_size(void **state)` |
| `test_basename_overflow_fails_closed` | function | `tests/test_pdf_export.c:130` | `static void test_basename_overflow_fails_closed(void **state)` |
| `test_basename_rejects_path_separators` | function | `tests/test_pdf_export.c:39` | `static void test_basename_rejects_path_separators(void **state)` |
| `test_basename_trims_edges` | function | `tests/test_pdf_export.c:64` | `static void test_basename_trims_edges(void **state)` |
| `test_build_path_basic` | function | `tests/test_pdf_export.c:139` | `static void test_build_path_basic(void **state)` |
| `test_build_path_empty_title_fallback` | function | `tests/test_pdf_export.c:162` | `static void test_build_path_empty_title_fallback(void **state)` |
| `test_build_path_ext_hostile_title_contained` | function | `tests/test_pdf_export.c:202` | `static void test_build_path_ext_hostile_title_contained(void **state)` |
| `test_build_path_ext_null_ext` | function | `tests/test_pdf_export.c:194` | `static void test_build_path_ext_null_ext(void **state)` |
| `test_build_path_ext_overflow_fails_closed` | function | `tests/test_pdf_export.c:213` | `static void test_build_path_ext_overflow_fails_closed(void **state)` |
| `test_build_path_ext_png` | function | `tests/test_pdf_export.c:186` | `static void test_build_path_ext_png(void **state)` |

Next: [SYMBOLS_p20.md](SYMBOLS_p20.md)
