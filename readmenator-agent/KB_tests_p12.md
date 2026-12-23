# Subsystem: tests (page 12 of 12)
Previous: [KB_tests_p11.md](KB_tests_p11.md)

## tests/test_textfield.c
- Doc: show: assert_int_equal(tf_set(&f, "seed"), TF_OK); assert_int_equal(tf_set(&f, big)...
- Layer: testing
- Language: c
- Symbols:
  - `test_init_and_accessors` (function, line 21) `static void test_init_and_accessors(void **state)`
  - `test_null_safe` (function, line 30) `static void test_null_safe(void **state)`
  - `test_set` (function, line 47) `static void test_set(void **state)`
  - `test_insert_sequence` (function, line 61) `static void test_insert_sequence(void **state)`
  - `test_backspace_delete` (function, line 79) `static void test_backspace_delete(void **state)`
  - `test_move_saturates` (function, line 104) `static void test_move_saturates(void **state)`
  - `test_full_fails_closed` (function, line 118) `static void test_full_fails_closed(void **state)`
  - `show` (function, line 139) `static const char *show(const tf_field *f)`
  - `test_selection` (function, line 153) `static void test_selection(void **state)`
  - `test_lines` (function, line 185) `static void test_lines(void **state)`
  - `test_undo` (function, line 205) `static void test_undo(void **state)`
  - `test_steps_whole_characters` (function, line 244) `static void test_steps_whole_characters(void **state)`
  - `main` (function, line 266) `int main(void)`
- Depends on: `include/textfield.h`

## tests/test_tls_impersonate.c
- Layer: testing
- Language: c
- Symbols:
  - `test_gate_requires_all_three_signals` (function, line 22) `static void test_gate_requires_all_three_signals(void **state)`
  - `test_encode_decode_req_roundtrip` (function, line 39) `static void test_encode_decode_req_roundtrip(void **state)`
  - `test_encode_decode_req_empty_body` (function, line 65) `static void test_encode_decode_req_empty_body(void **state)`
  - `test_encode_decode_resp_roundtrip` (function, line 89) `static void test_encode_decode_resp_roundtrip(void **state)`
  - `test_resp_no_chain_ok` (function, line 121) `static void test_resp_no_chain_ok(void **state)`
  - `test_decode_rejects_truncated` (function, line 144) `static void test_decode_rejects_truncated(void **state)`
  - `test_decode_rejects_bad_magic` (function, line 163) `static void test_decode_rejects_bad_magic(void **state)`
  - `test_decode_rejects_overlong_field` (function, line 177) `static void test_decode_rejects_overlong_field(void **state)`
  - `test_encode_fails_when_no_room` (function, line 192) `static void test_encode_fails_when_no_room(void **state)`
  - `test_encode_rejects_oversize_url` (function, line 203) `static void test_encode_rejects_oversize_url(void **state)`
  - `main` (function, line 218) `int main(void)`
- Depends on: `include/tls_impersonate.h`

## tests/test_ui.c
- Doc: assert_line: Build: make test   ;   ASan: make asan  #include <stdarg.h> #include <stddef.h>...
- Layer: testing
- Language: c
- Symbols:
  - `assert_line` (function, line 21) `static void assert_line(const char *text, const ui_layout *lay, size_t n,
                       ...`
  - `test_wrap_null_args` (function, line 29) `static void test_wrap_null_args(void **state)`
  - `test_wrap_empty` (function, line 36) `static void test_wrap_empty(void **state)`
  - `test_wrap_short_single_line` (function, line 44) `static void test_wrap_short_single_line(void **state)`
  - `test_wrap_breaks_at_space` (function, line 54) `static void test_wrap_breaks_at_space(void **state)`
  - `test_wrap_hard_breaks_long_word` (function, line 65) `static void test_wrap_hard_breaks_long_word(void **state)`
  - `test_wrap_does_not_split_utf8` (function, line 77) `static void test_wrap_does_not_split_utf8(void **state)`
  - `test_wrap_respects_newline` (function, line 91) `static void test_wrap_respects_newline(void **state)`
  - `test_wrap_zero_cols_is_sanitised` (function, line 102) `static void test_wrap_zero_cols_is_sanitised(void **state)`
  - `test_clamp_scroll` (function, line 114) `static void test_clamp_scroll(void **state)`
  - `test_layout_free_null_and_double` (function, line 122) `static void test_layout_free_null_and_double(void **state)`
  - `test_lazy_near_viewport` (function, line 133) `static void test_lazy_near_viewport(void **state)`
  - `main` (function, line 146) `int main(void)`
- Depends on: `include/lazy_load.h`, `include/ui.h`

## tests/test_url.c
- Doc: test_validate_long_bundle_url: Modern bundle URLs exceed 2048 bytes (google.com's xjs script URL...
- Layer: testing
- Language: c
- Symbols:
  - `test_is_https` (function, line 23) `static void test_is_https(void **state)`
  - `test_validate_https` (function, line 36) `static void test_validate_https(void **state)`
  - `test_validate_long_bundle_url` (function, line 49) `static void test_validate_long_bundle_url(void **state)`
  - `test_has_scheme` (function, line 69) `static void test_has_scheme(void **state)`
  - `test_authority_len` (function, line 86) `static void test_authority_len(void **state)`
  - `test_remove_dot_segments` (function, line 98) `static void test_remove_dot_segments(void **state)`
  - `test_remove_dot_segments_nulls` (function, line 127) `static void test_remove_dot_segments_nulls(void **state)`
  - `test_resolve_absolute` (function, line 138) `static void test_resolve_absolute(void **state)`
  - `test_resolve_rejects_downgrade_and_schemes` (function, line 146) `static void test_resolve_rejects_downgrade_and_schemes(void **state)`
  - `test_resolve_scheme_relative` (function, line 161) `static void test_resolve_scheme_relative(void **state)`
  - `test_resolve_absolute_path` (function, line 169) `static void test_resolve_absolute_path(void **state)`
  - `test_resolve_relative_path` (function, line 181) `static void test_resolve_relative_path(void **state)`
  - `test_resolve_dot_segments` (function, line 193) `static void test_resolve_dot_segments(void **state)`
  - `test_resolve_fail_closed_on_bad_base` (function, line 210) `static void test_resolve_fail_closed_on_bad_base(void **state)`
  - `test_resolve_null_and_overflow` (function, line 222) `static void test_resolve_null_and_overflow(void **state)`
  - `test_omnibox_engine_prefix` (function, line 238) `static void test_omnibox_engine_prefix(void **state)`
  - `test_omnibox_engine_out_of_range_is_default` (function, line 267) `static void test_omnibox_engine_out_of_range_is_default(void **state)`
  - `test_omnibox_engine_table` (function, line 282) `static void test_omnibox_engine_table(void **state)`
  - `test_omnibox_navigate_https` (function, line 314) `static void test_omnibox_navigate_https(void **state)`
  - `test_omnibox_bare_host_gets_https` (function, line 327) `static void test_omnibox_bare_host_gets_https(void **state)`
  - `test_omnibox_http_upgraded_to_https` (function, line 344) `static void test_omnibox_http_upgraded_to_https(void **state)`
  - `test_omnibox_search_for_queries` (function, line 354) `static void test_omnibox_search_for_queries(void **state)`
  - `test_omnibox_foreign_scheme_is_searched_not_executed` (function, line 374) `static void test_omnibox_foreign_scheme_is_searched_not_executed(void **state)`
  - `test_omnibox_nulls_and_empty` (function, line 387) `static void test_omnibox_nulls_and_empty(void **state)`
  - `test_search_rewrite_ddg_spa` (function, line 403) `static void test_search_rewrite_ddg_spa(void **state)`
  - `test_search_rewrite_leaves_others_alone` (function, line 420) `static void test_search_rewrite_leaves_others_alone(void **state)`
  - `test_search_rewrite_nulls` (function, line 440) `static void test_search_rewrite_nulls(void **state)`
  - `test_is_file_and_path` (function, line 455) `static void test_is_file_and_path(void **state)`
  - `test_resolve_file_relative` (function, line 467) `static void test_resolve_file_relative(void **state)`
  - `test_resolve_file_confinement_fail_closed` (function, line 487) `static void test_resolve_file_confinement_fail_closed(void **state)`
  - `test_resolve_file_nulls` (function, line 513) `static void test_resolve_file_nulls(void **state)`
  - `assert_span` (function, line 525) `static void assert_span(const char *p, size_t len, const char *expect)`
  - `test_split_full_url` (function, line 530) `static void test_split_full_url(void **state)`
  - `test_split_no_port_no_path` (function, line 549) `static void test_split_no_port_no_path(void **state)`
  - `test_split_query_without_fragment` (function, line 562) `static void test_split_query_without_fragment(void **state)`
  - `test_split_fragment_without_query` (function, line 571) `static void test_split_fragment_without_query(void **state)`
  - `test_split_location_file` (function, line 582) `static void test_split_location_file(void **state)`
  - `test_split_ipv6_literal_with_port` (function, line 626) `static void test_split_ipv6_literal_with_port(void **state)`
  - `test_extract_userinfo_basic` (function, line 638) `static void test_extract_userinfo_basic(void **state)`
  - `test_extract_userinfo_user_only` (function, line 651) `static void test_extract_userinfo_user_only(void **state)`
  - `test_extract_userinfo_no_userinfo` (function, line 664) `static void test_extract_userinfo_no_userinfo(void **state)`
  - `test_extract_userinfo_non_https_passthrough` (function, line 676) `static void test_extract_userinfo_non_https_passthrough(void **state)`
  - `test_extract_userinfo_https_subresource_no_auth` (function, line 688) `static void test_extract_userinfo_https_subresource_no_auth(void **state)`
  - `test_extract_userinfo_nulls` (function, line 701) `static void test_extract_userinfo_nulls(void **state)`
  - `test_extract_userinfo_at_authority_start` (function, line 711) `static void test_extract_userinfo_at_authority_start(void **state)`
  - `test_extract_userinfo_no_at_sign` (function, line 724) `static void test_extract_userinfo_no_at_sign(void **state)`
  - `test_extract_userinfo_empty_password` (function, line 737) `static void test_extract_userinfo_empty_password(void **state)`
  - `test_split_fail_closed_non_https` (function, line 750) `static void test_split_fail_closed_non_https(void **state)`
  - `test_history_target_same_origin` (function, line 763) `static void test_history_target_same_origin(void **state)`
  - `test_history_target_cross_origin_rejected` (function, line 784) `static void test_history_target_cross_origin_rejected(void **state)`
  - `test_history_target_extension` (function, line 800) `static void test_history_target_extension(void **state)`
  - `test_history_target_file_query_fragment_only` (function, line 820) `static void test_history_target_file_query_fragment_only(void **state)`
  - `test_history_target_bad_args` (function, line 845) `static void test_history_target_bad_args(void **state)`
  - `test_resolve_extension` (function, line 857) `static void test_resolve_extension(void **state)`
  - `main` (function, line 882) `int main(void)`
- Depends on: `include/url.h`

## tests/test_url_whatwg.c
- Doc: test_url_whatwg -- spec/url_whatwg.md.
- Layer: testing
- Language: c
- Symbols:
  - `parse` (function, line 11) `static uw_status parse(const char *in, const char *base, uw_url *u)`
  - `test_parse` (function, line 15) `static void test_parse(void **state)`
  - `test_rejects` (function, line 41) `static void test_rejects(void **state)`
  - `test_setters` (function, line 55) `static void test_setters(void **state)`
  - `main` (function, line 84) `int main(void)`
- Depends on: `include/url_whatwg.h`

## tests/test_video_controls.c
- Layer: testing
- Language: c
- Symbols:
  - `pl_of` (function, line 10) `static hls_playlist *pl_of(const double *d, size_t n, hls_segment *segs)`
  - `layout_puts_bar_at_bottom_and_rejects_tiny` (function, line 24) `static void layout_puts_bar_at_bottom_and_rejects_tiny(void **st)`
  - `hit_classifies_button_track_bar_surface` (function, line 40) `static void hit_classifies_button_track_bar_surface(void **st)`
  - `hostile_durations_stay_finite` (function, line 62) `static void hostile_durations_stay_finite(void **st)`
  - `segment_at_maps_time_and_clamps` (function, line 75) `static void segment_at_maps_time_and_clamps(void **st)`
  - `position_is_clamped` (function, line 97) `static void position_is_clamped(void **st)`
  - `frac_and_time_format` (function, line 107) `static void frac_and_time_format(void **st)`
  - `main` (function, line 131) `int main(void)`
- Depends on: `include/video_controls.h`

## tests/test_video_pick.c
- Doc: page_driven_player_keeps_its_click: pv_view *f = view_with(fs, 1)...
- Layer: testing
- Language: c
- Symbols:
  - `view_with` (function, line 10) `static pv_view *view_with(const char *const *srcs, size_t n)`
  - `null_and_empty_views_have_no_video` (function, line 19) `static void null_and_empty_views_have_no_video(void **st)`
  - `first_non_empty_src_wins` (function, line 27) `static void first_non_empty_src_wins(void **st)`
  - `frame_video_beats_top_video` (function, line 37) `static void frame_video_beats_top_video(void **st)`
  - `frame_without_video_falls_back_to_top` (function, line 45) `static void frame_without_video_falls_back_to_top(void **st)`
  - `page_driven_player_keeps_its_click` (function, line 54) `static void page_driven_player_keeps_its_click(void **st)`
  - `nothing_anywhere_is_null` (function, line 68) `static void nothing_anywhere_is_null(void **st)`
  - `non_url_src_is_not_a_video` (function, line 77) `static void non_url_src_is_not_a_video(void **st)`
  - `scanned_frame_video_beats_top_video` (function, line 91) `static void scanned_frame_video_beats_top_video(void **st)`
  - `main` (function, line 105) `int main(void)`
- Depends on: `include/video_pick.h`, `include/video_scan.h`

## tests/test_web_request.c
- Doc: asks: #include "web_request.h" #define MF(perms) "{\"manifest_version\":2,\"name\":\"n\",\"versio...
- Layer: testing
- Language: c
- Symbols:
  - `set` (function, line 17) `static void set(wr_state *s, uint16_t ext, const char *m)`
  - `msg` (function, line 18) `static int msg(wr_state *s, uint16_t ext, const char *m)`
  - `req` (function, line 20) `static wr_request req(const char *url, int dest)`
  - `asks` (function, line 26) `static int asks(wr_state *s, uint16_t ext, wr_event ev, wr_request r)`
  - `test_listener_filters` (function, line 37) `static void test_listener_filters(void **state)`
  - `test_permissions` (function, line 62) `static void test_permissions(void **state)`
  - `test_details` (function, line 99) `static void test_details(void **state)`
  - `edit` (function, line 158) `static const char *edit(ho_side side, const char *lines, const char *j)`
  - `test_header_events` (function, line 163) `static void test_header_events(void **state)`
  - `ans` (function, line 206) `static wr_verdict ans(const char *j, char *u, size_t cap)`
  - `test_answers` (function, line 208) `static void test_answers(void **state)`
  - `test_bounds` (function, line 234) `static void test_bounds(void **state)`
  - `test_filters` (function, line 273) `static void test_filters(void **state)`
  - `main` (function, line 319) `int main(void)`
  - `MF` (macro, line 14) `#define MF(perms)`
  - `ALL` (macro, line 15) `#define ALL`
- Depends on: `include/json_lite.h`, `include/req_meta.h`, `include/web_request.h`

## tests/test_web_storage.c
- Layer: testing
- Language: c
- Symbols:
  - `build` (function, line 24) `static size_t build(char *b, const char *const *kv, uint32_t n)`
  - `test_unknown_origin_encodes_empty` (function, line 34) `static void test_unknown_origin_encodes_empty(void **state)`
  - `test_replace_then_encode_roundtrip` (function, line 49) `static void test_replace_then_encode_roundtrip(void **state)`
  - `test_hostile_snapshots_rejected_and_db_unchanged` (function, line 73) `static void test_hostile_snapshots_rejected_and_db_unchanged(void **state)`
  - `test_quota_enforced` (function, line 112) `static void test_quota_enforced(void **state)`
  - `test_origin_table_is_bounded_lru` (function, line 129) `static void test_origin_table_is_bounded_lru(void **state)`
  - `count_pair` (function, line 147) `static void count_pair(void *ctx, const char *k, size_t kl, const char *v, size_t vl)`
  - `test_pack_foreach_roundtrip` (function, line 154) `static void test_pack_foreach_roundtrip(void **state)`
  - `main` (function, line 182) `int main(void)`
- Depends on: `include/web_storage.h`

## tests/test_web_store.c
- Doc: buf: } static void test_crx_url(void **state) { (void)state; char u[CWS_URL_MAX]...
- Layer: testing
- Language: c
- Symbols:
  - `buf` (struct, line 57)
  - `d` (type_alias, line 57) `typedef struct buf { uint8_t d[8192];`
  - `test_item_id` (function, line 16) `static void test_item_id(void **state)`
  - `test_crx_url` (function, line 45) `static void test_crx_url(void **state)`
  - `put` (function, line 58) `static void put(buf *b, const void *p, size_t n)`
  - `put_varint` (function, line 59) `static void put_varint(buf *b, uint64_t v)`
  - `put_field` (function, line 62) `static void put_field(buf *b, unsigned no, const void *p, size_t n)`
  - `put_le` (function, line 67) `static void put_le(buf *b, size_t v)`
  - `make_crx` (function, line 72) `static void make_crx(buf *out, EVP_PKEY *signer, EVP_PKEY *owner, unsigned kind)`
  - `test_crx_signature` (function, line 102) `static void test_crx_signature(void **state)`
  - `main` (function, line 129) `int main(void)`
  - `ID` (macro, line 14) `#define ID`
- Depends on: `include/web_store.h`

## tests/test_webcaps.c
- Doc: mk: projection, and the headless operator-flag path.  #include <setjmp.h> #include <stdarg.h>...
- Layer: testing
- Language: c
- Symbols:
  - `mk` (function, line 20) `static wc_input mk(jsp_mode mode, int in_js, int in_allow)`
  - `test_safe_is_all_off` (function, line 29) `static void test_safe_is_all_off(void **state)`
  - `test_trusted_host_gets_all_caps` (function, line 38) `static void test_trusted_host_gets_all_caps(void **state)`
  - `test_present_trust_css_images_only` (function, line 56) `static void test_present_trust_css_images_only(void **state)`
  - `test_jspon_alone_is_not_trust` (function, line 85) `static void test_jspon_alone_is_not_trust(void **state)`
  - `test_user_toggles_grant_leakfree` (function, line 100) `static void test_user_toggles_grant_leakfree(void **state)`
  - `test_bad_mode_fails_closed` (function, line 127) `static void test_bad_mode_fails_closed(void **state)`
  - `test_render_caps_projection` (function, line 138) `static void test_render_caps_projection(void **state)`
  - `test_from_flags_headless` (function, line 153) `static void test_from_flags_headless(void **state)`
  - `assert_memory_equal` (function, line 176) `assert_memory_equal(&(rdp_caps)`
  - `test_tick_quota` (function, line 184) `static void test_tick_quota(void **state)`
  - `test_extension_styles_open_presentation_only` (function, line 199) `static void test_extension_styles_open_presentation_only(void **state)`
  - `main` (function, line 214) `int main(void)`
- Depends on: `include/webcaps.h`

## tests/test_webcrypto.c
- Doc: test_webcrypto -- spec/webcrypto.md.
- Layer: testing
- Language: c
- Symbols:
  - `unhex` (function, line 13) `static size_t unhex(const char *h, uint8_t *out)`
  - `test_sizes` (function, line 24) `static void test_sizes(void **st)`
  - `test_hmac` (function, line 34) `static void test_hmac(void **st)`
  - `test_hkdf` (function, line 44) `static void test_hkdf(void **st)`
  - `test_pbkdf2` (function, line 56) `static void test_pbkdf2(void **st)`
  - `test_aes_gcm` (function, line 66) `static void test_aes_gcm(void **st)`
  - `test_aes_cbc_ctr` (function, line 86) `static void test_aes_cbc_ctr(void **st)`
  - `test_ecdh_agree` (function, line 106) `static void test_ecdh_agree(void **st)`
  - `test_ecdsa` (function, line 127) `static void test_ecdsa(void **st)`
  - `test_der` (function, line 138) `static void test_der(void **st)`
  - `test_rsa_keys` (function, line 158) `static void test_rsa_keys(void **st)`
  - `test_rsa_ops` (function, line 192) `static void test_rsa_ops(void **st)`
  - `main` (function, line 220) `int main(void)`
- Depends on: `include/webcrypto.h`, `include/webcrypto_rsa.h`

## tests/test_webext.c
- Doc: test_manifest_long_lists: assert_string_equal(m.scripts[0].css.v[0], "s.css")...
- Layer: testing
- Language: c
- Symbols:
  - `mz` (struct, line 390)
  - `b` (type_alias, line 389) `typedef struct mz { uint8_t b[8192];`
  - `test_match_patterns` (function, line 27) `static void test_match_patterns(void **state)`
  - `test_path_ok` (function, line 67) `static void test_path_ok(void **state)`
  - `test_manifest_long_lists` (function, line 116) `static void test_manifest_long_lists(void **state)`
  - `test_i18n_expand` (function, line 146) `static void test_i18n_expand(void **state)`
  - `test_bundle_round_trip_and_corruption` (function, line 160) `static void test_bundle_round_trip_and_corruption(void **state)`
  - `test_js_world_program` (function, line 200) `static void test_js_world_program(void **state)`
  - `assert_true` (function, line 208) `assert_true(strncmp(src, "(function()`
  - `test_manifest_background` (function, line 219) `static void test_manifest_background(void **state)`
  - `test_program_takes_channel_first` (function, line 257) `static void test_program_takes_channel_first(void **state)`
  - `assert_true` (function, line 267) `assert_true(strncmp(src, "(function()`
  - `assert_true` (function, line 276) `assert_true(strncmp(src, "(function()`
  - `put` (function, line 304) `static void put(const char *rel, const char *text)`
  - `setup_store` (function, line 313) `static int setup_store(void **state)`
  - `teardown_store` (function, line 342) `static int teardown_store(void **state)`
  - `no_scripts_for` (function, line 350) `static int no_scripts_for(const wxs_store *s, const char *url)`
  - `test_store_loads_and_selects` (function, line 359) `static void test_store_loads_and_selects(void **state)`
  - `mz16` (function, line 392) `static void mz16(uint8_t *p, unsigned v)`
  - `mz32` (function, line 393) `static void mz32(uint8_t *p, uint32_t v)`
  - `mz_add` (function, line 395) `static void mz_add(mz *z, const char *name, const char *text)`
  - `mz_finish` (function, line 415) `static void mz_finish(mz *z)`
  - `write_bytes` (function, line 426) `static void write_bytes(const char *dir, const char *name, const void *pre, size_t pl, const void...`
  - `test_store_loads_packages` (function, line 436) `static void test_store_loads_packages(void **state)`
  - `test_store_modify_headers` (function, line 487) `static void test_store_modify_headers(void **state)`
  - `test_store_network_rules` (function, line 525) `static void test_store_network_rules(void **state)`
  - `mz_add` (function, line 542) `mz_add(&x, "war/noop.js", "(function()`
  - `assert_memory_equal` (function, line 568) `assert_memory_equal(body, "(function()`
  - `test_worker_injects_css_and_js` (function, line 607) `static void test_worker_injects_css_and_js(void **state)`
  - `inject_say` (function, line 643) `static const char *inject_say(tab *t, const char *msg, int *injected)`
  - `test_worker_inject_answers` (function, line 660) `static void test_worker_inject_answers(void **state)`
  - `assert_string_equal` (function, line 683) `assert_string_equal(inject_say(t, ISO("8", "(async function(a)`
  - `assert_string_equal` (function, line 688) `assert_string_equal(inject_say(t, MAINW("12", "[pageVar+1,typeof chrome,Object.getOwnPropertyName...`
  - `test_manifest_pages` (function, line 758) `static void test_manifest_pages(void **state)`
  - `test_ext_url` (function, line 781) `static void test_ext_url(void **state)`
  - `page_fetch` (function, line 807) `static int page_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bo...`
  - `test_ext_page_worker` (function, line 819) `static void test_ext_page_worker(void **state)`
  - `wfile` (function, line 903) `static void wfile(const char *dir, const char *rel, const char *text)`
  - `pump` (function, line 916) `static void pump(xm_router *x, tab *t, tab *bg, tab_page *pg, int from_bg, int depth)`
  - `test_background_messaging` (function, line 935) `static void test_background_messaging(void **state)`
  - `test_store_dynamic_scripts` (function, line 1157) `static void test_store_dynamic_scripts(void **state)`
  - `test_worker_storage_on_changed` (function, line 1200) `static void test_worker_storage_on_changed(void **state)`
  - `test_worker_isolated_world` (function, line 1250) `static void test_worker_isolated_world(void **state)`
  - `test_worker_user_scripts` (function, line 1319) `static void test_worker_user_scripts(void **state)`
  - `wfile` (function, line 1333) `wfile(p, "u.js", "this.hook=function(x)`
  - `test_bundle_meta_with_nul` (function, line 1373) `static void test_bundle_meta_with_nul(void **state)`
  - `main` (function, line 1386) `int main(int argc, char **argv)`
  - `_GNU_SOURCE` (macro, line 1) `#define _GNU_SOURCE`
  - `META` (macro, line 675) `#define META`
  - `ISO` (macro, line 676) `#define ISO(id, code)`
  - `MAINW` (macro, line 677) `#define MAINW(id, code)`
- Depends on: `include/ext_msg.h`, `include/js_ext.h`, `include/req_meta.h`, `include/tab.h`, `include/webext.h`, `include/webext_store.h`

## tests/test_webfont.c
- Doc: test_declares_face: "@font-face{font-family:W;src:url(wild.woff2);unicode-range:U+??}"...
- Layer: testing
- Language: c
- Symbols:
  - `test_scan_basic_two_formats` (function, line 36) `static void test_scan_basic_two_formats(void **state)`
  - `test_scan_weight_style` (function, line 55) `static void test_scan_weight_style(void **state)`
  - `test_scan_local_only_yields_nothing` (function, line 81) `static void test_scan_local_only_yields_nothing(void **state)`
  - `test_scan_quoted_family_variants` (function, line 92) `static void test_scan_quoted_family_variants(void **state)`
  - `test_scan_case_and_ws` (function, line 106) `static void test_scan_case_and_ws(void **state)`
  - `test_scan_hostile_truncations` (function, line 120) `static void test_scan_hostile_truncations(void **state)`
  - `test_scan_overlong_url_dropped` (function, line 140) `static void test_scan_overlong_url_dropped(void **state)`
  - `test_supported_format` (function, line 155) `static void test_supported_format(void **state)`
  - `test_scan_ignores_other_at_rules` (function, line 174) `static void test_scan_ignores_other_at_rules(void **state)`
  - `test_data_url_decodes_at_scan` (function, line 187) `static void test_data_url_decodes_at_scan(void **state)`
  - `test_ref_move_transfers_bytes` (function, line 204) `static void test_ref_move_transfers_bytes(void **state)`
  - `test_name_hash` (function, line 224) `static void test_name_hash(void **state)`
  - `test_declares_face` (function, line 276) `static void test_declares_face(void **state)`
  - `test_weight_names` (function, line 286) `static void test_weight_names(void **state)`
  - `main` (function, line 308) `int main(void)`
- Depends on: `include/webfont.h`

## tests/test_webfont_load.c
- Doc: test_b64: if (b == NULL) { fclose(f); return NULL; } if (fread(b, 1, (size_t)sz, f) !=...
- Layer: testing
- Language: c
- Symbols:
  - `stub` (struct, line 30)
  - `stub_fetch` (function, line 38) `static int stub_fetch(void *ctx, const char *url,
                      int *out_status, char **o...`
  - `read_host_font` (function, line 64) `static unsigned char *read_host_font(size_t *out_n)`
  - `test_b64` (function, line 92) `static char *test_b64(const unsigned char *in, size_t n)`
  - `test_null_args` (function, line 113) `static void test_null_args(void **state)`
  - `test_https_stub_registers` (function, line 126) `static void test_https_stub_registers(void **state)`
  - `test_woff2_fetched_and_validated` (function, line 155) `static void test_woff2_fetched_and_validated(void **state)`
  - `test_fallback_second_url` (function, line 195) `static void test_fallback_second_url(void **state)`
  - `test_first_wins` (function, line 219) `static void test_first_wins(void **state)`
  - `test_extern_sheet_relative_url` (function, line 242) `static void test_extern_sheet_relative_url(void **state)`
  - `test_data_url_bad_bytes_skipped` (function, line 265) `static void test_data_url_bad_bytes_skipped(void **state)`
  - `test_data_url_registers` (function, line 280) `static void test_data_url_registers(void **state)`
  - `test_null_page_data_only` (function, line 313) `static void test_null_page_data_only(void **state)`
  - `teardown` (function, line 343) `static int teardown(void **state)`
  - `main` (function, line 350) `int main(void)`
  - `_POSIX_C_SOURCE` (macro, line 13) `#define _POSIX_C_SOURCE`
- Depends on: `include/css.h`, `include/text_shape.h`, `include/webfont.h`, `include/webfont_load.h`

## tests/test_wire_identity.c
- Doc: wire_identity: Firefox 153's ClientHello and HTTP/2 shape (spec/wire_identity.md).
- Layer: testing
- Language: c
- Symbols:
  - `H` (function, line 10) `static wid_h2_hdr H(const char *n, const char *v)`
  - `assert_name` (function, line 15) `static void assert_name(const wid_h2_hdr *h, const char *n)`
  - `test_settings` (function, line 20) `static void test_settings(void **st)`
  - `test_rank` (function, line 33) `static void test_rank(void **st)`
  - `test_order` (function, line 44) `static void test_order(void **st)`
  - `test_order_bounds` (function, line 76) `static void test_order_bounds(void **st)`
  - `test_rsl` (function, line 89) `static void test_rsl(void **st)`
  - `test_ech` (function, line 108) `static void test_ech(void **st)`
  - `test_profile` (function, line 127) `static void test_profile(void **st)`
  - `main` (function, line 136) `int main(void)`
- Depends on: `include/wire_identity.h`

## tests/test_wl_display.c
- Doc: test_wl_display — CMocka suite for the pure Wayland socket picker.
- Layer: testing
- Language: c
- Symbols:
  - `test_picks_lowest` (function, line 11) `static void test_picks_lowest(void **state)`
  - `test_ignores_lock_and_garbage` (function, line 19) `static void test_ignores_lock_and_garbage(void **state)`
  - `test_small_cap_fails_closed` (function, line 27) `static void test_small_cap_fails_closed(void **state)`
  - `test_null_entry` (function, line 35) `static void test_null_entry(void **state)`
  - `main` (function, line 43) `int main(void)`
- Depends on: `include/wl_display.h`

## tests/test_wl_guard.c
- Doc: test_guard_starts_idles_and_stops_promptly: The helper starts on a live display, tolerates an...
- Layer: testing
- Language: c
- Symbols:
  - `ms_since` (function, line 13) `static long ms_since(const struct timespec *a)`
  - `test_guard_starts_idles_and_stops_promptly` (function, line 21) `static void test_guard_starts_idles_and_stops_promptly(void **state)`
  - `test_guard_survives_peer_hangup` (function, line 41) `static void test_guard_survives_peer_hangup(void **state)`
  - `main` (function, line 55) `int main(void)`
  - `_DEFAULT_SOURCE` (macro, line 1) `#define _DEFAULT_SOURCE`
- Depends on: `include/wl_guard.h`

## tests/test_ws_hub.c
- Doc: wait_notify: #include <string.h> #include <cmocka.h> #include "ws_hub.h" typedef struct rec {...
- Layer: testing
- Language: c
- Symbols:
  - `rec` (struct, line 19)
  - `n` (type_alias, line 18) `typedef struct rec { int n;`
  - `emit` (function, line 21) `static void emit(void *ctx, int id, int kind, int code, const char *data, size_t len)`
  - `wait_notify` (function, line 28) `static void wait_notify(wh_hub *h, rec *r)`
  - `test_new_free` (function, line 34) `static void test_new_free(void **state)`
  - `test_failed_open_reports_error_then_close` (function, line 47) `static void test_failed_open_reports_error_then_close(void **state)`
  - `test_duplicate_and_capacity` (function, line 64) `static void test_duplicate_and_capacity(void **state)`
  - `test_close_all_drops_late_results` (function, line 85) `static void test_close_all_drops_late_results(void **state)`
  - `test_close_cancels_pending_open` (function, line 102) `static void test_close_cancels_pending_open(void **state)`
  - `test_send_unknown_and_readable_unknown` (function, line 115) `static void test_send_unknown_and_readable_unknown(void **state)`
  - `test_free_with_pending_open` (function, line 132) `static void test_free_with_pending_open(void **state)`
  - `main` (function, line 142) `int main(void)`
  - `_POSIX_C_SOURCE` (macro, line 7) `#define _POSIX_C_SOURCE`
- Depends on: `include/ws_hub.h`

## tests/test_xfer_loop.c
- Doc: test_xfer_loop -- spec/xfer_loop.md: many threads, one pool of connections.
- Layer: testing
- Language: c
- Symbols:
  - `sink` (struct, line 77)
  - `b` (type_alias, line 76) `typedef struct sink { char b[256];`
  - `serve_conn` (function, line 28) `static void *serve_conn(void *arg)`
  - `accept_main` (function, line 50) `static void *accept_main(void *arg)`
  - `setup` (function, line 61) `static int setup(void **state)`
  - `on_body` (function, line 79) `static size_t on_body(char *p, size_t s, size_t n, void *ud)`
  - `get` (function, line 88) `static CURLcode get(int port, const char *path, sink *k, long *code)`
  - `client_main` (function, line 102) `static void *client_main(void *arg)`
  - `test_concurrent_callers_share_connections` (function, line 114) `static void test_concurrent_callers_share_connections(void **state)`
  - `test_errors_reach_the_caller` (function, line 129) `static void test_errors_reach_the_caller(void **state)`
  - `main` (function, line 141) `int main(void)`
  - `_GNU_SOURCE` (macro, line 2) `#define _GNU_SOURCE`
  - `THREADS` (macro, line 21) `#define THREADS`
  - `REQUESTS` (macro, line 22) `#define REQUESTS`
- Depends on: `include/xfer_loop.h`

## tests/test_zip_read.c
- Doc: add: #include "zip_read.h" typedef struct zb { uint8_t *p; size_t n; uint8_t cd[8192]; size_t...
- Layer: testing
- Language: c
- Symbols:
  - `zb` (struct, line 16)
  - `put16` (function, line 18) `static void put16(uint8_t *p, unsigned v)`
  - `put32` (function, line 19) `static void put32(uint8_t *p, uint32_t v)`
  - `app` (function, line 21) `static void app(zb *z, const void *d, size_t n)`
  - `add` (function, line 28) `static void add(zb *z, const char *name, const void *data, size_t len, int method, uint32_t usize...`
  - `finish` (function, line 64) `static void finish(zb *z)`
  - `test_reads_stored_and_deflated` (function, line 76) `static void test_reads_stored_and_deflated(void **state)`
  - `test_unsafe_names_are_not_listed` (function, line 105) `static void test_unsafe_names_are_not_listed(void **state)`
  - `test_corruption_is_refused` (function, line 121) `static void test_corruption_is_refused(void **state)`
  - `test_size_lie_and_bomb` (function, line 155) `static void test_size_lie_and_bomb(void **state)`
  - `test_crx_headers` (function, line 173) `static void test_crx_headers(void **state)`
  - `test_null_and_garbage` (function, line 207) `static void test_null_and_garbage(void **state)`
  - `main` (function, line 218) `int main(void)`
- Depends on: `include/zip_read.h`

## tests/test_zoom.c
- Layer: testing
- Language: c
- Symbols:
  - `test_clamp_bounds` (function, line 17) `static void test_clamp_bounds(void **state)`
  - `test_reset_is_default` (function, line 27) `static void test_reset_is_default(void **state)`
  - `test_zoom_in_steps_ladder` (function, line 33) `static void test_zoom_in_steps_ladder(void **state)`
  - `test_zoom_out_steps_ladder` (function, line 41) `static void test_zoom_out_steps_ladder(void **state)`
  - `test_step_snaps_off_ladder` (function, line 49) `static void test_step_snaps_off_ladder(void **state)`
  - `test_ends_are_idempotent` (function, line 59) `static void test_ends_are_idempotent(void **state)`
  - `test_repeated_in_reaches_max` (function, line 67) `static void test_repeated_in_reaches_max(void **state)`
  - `test_repeated_out_reaches_min` (function, line 79) `static void test_repeated_out_reaches_min(void **state)`
  - `test_scale_factor` (function, line 91) `static void test_scale_factor(void **state)`
  - `test_apply_scales_and_floors` (function, line 100) `static void test_apply_scales_and_floors(void **state)`
  - `main` (function, line 112) `int main(void)`
- Depends on: `include/zoom.h`

## tests/tiny_mp4.h
- Doc: 64x48, 2 s H.264 test clip (ffmpeg testsrc, faststart): the <video> load tests...
- Layer: testing
- Language: h
- Imported by: `tests/test_frame_host.c`, `tests/test_media_frames.c`, `tests/test_tab.c`

## tests/tiny_ts.h
- Doc: 32x32, 10 frames H.264 in MPEG-TS (ffmpeg testsrc): carries an SDT, whose service name makes...
- Layer: testing
- Language: h
- Imported by: `tests/test_media_frames.c`

