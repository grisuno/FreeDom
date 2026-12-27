# Subsystem: tests (page 15 of 15)
Previous: [KB_tests_p14.md](KB_tests_p14.md)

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
  - `test_new_faces_are_told_once` (function, line 308) `static void test_new_faces_are_told_once(void **state)`
  - `test_only_the_faces_are_kept` (function, line 327) `static void test_only_the_faces_are_kept(void **state)`
  - `test_weights_used` (function, line 341) `static void test_weights_used(void **state)`
  - `main` (function, line 361) `int main(void)`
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
  - `test_weight_faces` (function, line 266) `static void test_weight_faces(void **state)`
  - `test_data_url_bad_bytes_skipped` (function, line 286) `static void test_data_url_bad_bytes_skipped(void **state)`
  - `test_data_url_registers` (function, line 301) `static void test_data_url_registers(void **state)`
  - `test_null_page_data_only` (function, line 334) `static void test_null_page_data_only(void **state)`
  - `teardown` (function, line 364) `static int teardown(void **state)`
  - `main` (function, line 371) `int main(void)`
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
  - `sink` (struct, line 79)
  - `b` (type_alias, line 78) `typedef struct sink { char b[256];`
  - `serve_conn` (function, line 28) `static void *serve_conn(void *arg)`
  - `accept_main` (function, line 51) `static void *accept_main(void *arg)`
  - `setup` (function, line 63) `static int setup(void **state)`
  - `on_body` (function, line 81) `static size_t on_body(char *p, size_t s, size_t n, void *ud)`
  - `get` (function, line 92) `static CURLcode get(int port, const char *path, sink *k, long *code)`
  - `client_main` (function, line 106) `static void *client_main(void *arg)`
  - `test_concurrent_callers_share_connections` (function, line 118) `static void test_concurrent_callers_share_connections(void **state)`
  - `test_errors_reach_the_caller` (function, line 133) `static void test_errors_reach_the_caller(void **state)`
  - `test_each_site_has_its_connections` (function, line 146) `static void test_each_site_has_its_connections(void **state)`
  - `test_forget_closes_what_is_idle` (function, line 169) `static void test_forget_closes_what_is_idle(void **state)`
  - `main` (function, line 181) `int main(void)`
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

