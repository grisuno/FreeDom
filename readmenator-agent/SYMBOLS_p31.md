# Symbols (page 31 of 34)
Previous: [SYMBOLS_p30.md](SYMBOLS_p30.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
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
| `CANARY` | macro | `tests/test_media_convert.c:13` | `#define CANARY` |
| `assert_canary` | function | `tests/test_media_convert.c:34` | `static void assert_canary(const uint8_t *b, size_t n)` |
| `canary_buf` | function | `tests/test_media_convert.c:27` | `static uint8_t *canary_buf(size_t n)` |
| `gray_frame` | function | `tests/test_media_convert.c:15` | `static AVFrame *gray_frame(int w, int h, int fmt, int luma)` |
| `main` | function | `tests/test_media_convert.c:136` | `int main(void)` |
| `pcm_frame` | function | `tests/test_media_convert.c:89` | `static AVFrame *pcm_frame(int ch, int n, float v)` |
| `s16` | function | `tests/test_media_convert.c:100` | `static int16_t s16(const uint8_t *b, int i)` |
| `test_audio_fewer_channels_is_silence` | function | `tests/test_media_convert.c:104` | `static void test_audio_fewer_channels_is_silence(void **state)` |
| `test_audio_hostile_samples` | function | `tests/test_media_convert.c:118` | `static void test_audio_hostile_samples(void **state)` |
| `test_frame_geometry_change` | function | `tests/test_media_convert.c:57` | `static void test_frame_geometry_change(void **state)` |
| `test_no_write_past_buffer` | function | `tests/test_media_convert.c:39` | `static void test_no_write_past_buffer(void **state)` |
| `test_video_rejects` | function | `tests/test_media_convert.c:76` | `static void test_video_rejects(void **state)` |
| `main` | function | `tests/test_media_decoder.c:89` | `int main(void)` |
| `test_pacer_backwards_pts_reanchors` | function | `tests/test_media_decoder.c:40` | `static void test_pacer_backwards_pts_reanchors(void **state)` |
| `test_pacer_hostile_pts_bounded` | function | `tests/test_media_decoder.c:69` | `static void test_pacer_hostile_pts_bounded(void **state)` |
| `test_pacer_lag_reanchors` | function | `tests/test_media_decoder.c:52` | `static void test_pacer_lag_reanchors(void **state)` |
| `test_pacer_null_safe` | function | `tests/test_media_decoder.c:84` | `static void test_pacer_null_safe(void **state)` |
| `test_pacer_paces_by_pts_delta` | function | `tests/test_media_decoder.c:28` | `static void test_pacer_paces_by_pts_delta(void **state)` |
| `_DEFAULT_SOURCE` | macro | `tests/test_media_frames.c:2` | `#define _DEFAULT_SOURCE` |
| `main` | function | `tests/test_media_frames.c:230` | `int main(int argc, char **argv)` |
| `mem` | struct | `tests/test_media_frames.c:69` | `` |
| `mem_rd` | function | `tests/test_media_frames.c:80` | `static int mem_rd(void *c, void *buf, size_t n)` |
| `mem_wr` | function | `tests/test_media_frames.c:70` | `static int mem_wr(void *c, void *buf, size_t n)` |
| `px` | function | `tests/test_media_frames.c:19` | `static uint8_t *px(uint32_t w, uint32_t h, uint8_t v)` |
| `rd_n` | function | `tests/test_media_frames.c:172` | `static int rd_n(int fd, void *b, size_t n)` |
| `status_field` | function | `tests/test_media_frames.c:139` | `static int status_field(pid_t pid, const char *key)` |
| `test_admit_push_at` | function | `tests/test_media_frames.c:25` | `static void test_admit_push_at(void **state)` |
| `test_byte_budget_and_count` | function | `tests/test_media_frames.c:52` | `static void test_byte_budget_and_count(void **state)` |
| `test_confined_decoder_decodes_ts` | function | `tests/test_media_frames.c:180` | `static void test_confined_decoder_decodes_ts(void **state)` |
| `test_decode_real_mp4` | function | `tests/test_media_frames.c:118` | `static void test_decode_real_mp4(void **state)` |
| `test_decoder_process_is_confined` | function | `tests/test_media_frames.c:152` | `static void test_decoder_process_is_confined(void **state)` |
| `test_wire_roundtrip_and_hostile` | function | `tests/test_media_frames.c:86` | `static void test_wire_roundtrip_and_hostile(void **state)` |
| `box` | function | `tests/test_media_probe.c:15` | `static size_t box(uint8_t *p, const char *type, const uint8_t *payload, size_t n)` |
| `ebml` | function | `tests/test_media_probe.c:91` | `static size_t ebml(uint8_t *p, uint32_t id, const uint8_t *payload, size_t n)` |
| `main` | function | `tests/test_media_probe.c:152` | `int main(void)` |
| `make_mp4` | function | `tests/test_media_probe.c:23` | `static size_t make_mp4(uint8_t *out, int v1, uint32_t w, uint32_t h, const char *handler)` |
| `put32` | function | `tests/test_media_probe.c:14` | `static size_t put32(uint8_t *p, uint32_t v)` |
| `test_mp4_hostile_sizes` | function | `tests/test_media_probe.c:76` | `static void test_mp4_hostile_sizes(void **state)` |
| `test_mp4_v0_and_v1` | function | `tests/test_media_probe.c:53` | `static void test_mp4_v0_and_v1(void **state)` |
| `test_not_media` | function | `tests/test_media_probe.c:143` | `static void test_not_media(void **state)` |
| `test_webm` | function | `tests/test_media_probe.c:103` | `static void test_webm(void **state)` |
| `bw` | struct | `tests/test_mse.c:16` | `` |
| `close_b` | function | `tests/test_mse.c:28` | `static void close_b(bw *b, size_t at)` |
| `d` | type_alias | `tests/test_mse.c:15` | `typedef struct bw { uint8_t d[4096];` |
| `d` | type_alias | `tests/test_mse.c:138` | `typedef struct pipe_buf { uint8_t d[8192];` |
| `main` | function | `tests/test_mse.c:189` | `int main(void)` |
| `open_b` | function | `tests/test_mse.c:22` | `static size_t open_b(bw *b, const char *type)` |
| `pipe_buf` | struct | `tests/test_mse.c:139` | `` |
| `pr` | function | `tests/test_mse.c:146` | `static int pr(void *c, void *b, size_t n)` |
| `put_init` | function | `tests/test_mse.c:33` | `static void put_init(bw *b, uint32_t timescale, uint32_t dur)` |
| `put_media` | function | `tests/test_mse.c:52` | `static void put_media(bw *b, uint32_t base, uint32_t samples)` |
| `pw` | function | `tests/test_mse.c:140` | `static int pw(void *c, void *b, size_t n)` |
| `test_cutter_reads_times` | function | `tests/test_mse.c:64` | `static void test_cutter_reads_times(void **state)` |
| `test_cutter_refuses_garbage` | function | `tests/test_mse.c:89` | `static void test_cutter_refuses_garbage(void **state)` |
| `test_store_orders_and_merges` | function | `tests/test_mse.c:104` | `static void test_store_orders_and_merges(void **state)` |
| `test_store_replaces_and_obeys_quota` | function | `tests/test_mse.c:124` | `static void test_store_replaces_and_obeys_quota(void **state)` |
| `test_wire_refuses_out_of_bounds` | function | `tests/test_mse.c:177` | `static void test_wire_refuses_out_of_bounds(void **state)` |
| `test_wire_round_trip` | function | `tests/test_mse.c:153` | `static void test_wire_round_trip(void **state)` |
| `u32` | function | `tests/test_mse.c:18` | `static void u32(bw *b, uint32_t v)` |
| `zeros` | function | `tests/test_mse.c:21` | `static void zeros(bw *b, size_t n)` |
| `main` | function | `tests/test_msg_port.c:94` | `int main(void)` |
| `test_close_and_gone` | function | `tests/test_msg_port.c:59` | `static void test_close_and_gone(void **state)` |
| `test_parse` | function | `tests/test_msg_port.c:75` | `static void test_parse(void **state)` |
| `test_rejects` | function | `tests/test_msg_port.c:45` | `static void test_rejects(void **state)` |
| `test_retransfer_only_by_holder` | function | `tests/test_msg_port.c:29` | `static void test_retransfer_only_by_holder(void **state)` |
| `test_transfer_then_route_both_ways` | function | `tests/test_msg_port.c:12` | `static void test_transfer_then_route_both_ways(void **state)` |
| `hammer` | function | `tests/test_nav_token.c:93` | `static void *hammer(void *arg)` |
| `main` | function | `tests/test_nav_token.c:116` | `int main(void)` |
| `test_concurrent_refcount` | function | `tests/test_nav_token.c:105` | `static void test_concurrent_refcount(void **state)` |
| `test_new_defaults` | function | `tests/test_nav_token.c:11` | `static void test_new_defaults(void **state)` |
| `test_null_fails_closed` | function | `tests/test_nav_token.c:28` | `static void test_null_fails_closed(void **state)` |
| `test_progress` | function | `tests/test_nav_token.c:52` | `static void test_progress(void **state)` |
| `test_route` | function | `tests/test_nav_token.c:70` | `static void test_route(void **state)` |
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
| `FREEDOM_TEST_ASAN` | macro | `tests/test_os_sandbox.c:277` | `#define FREEDOM_TEST_ASAN` |
| `_GNU_SOURCE` | macro | `tests/test_os_sandbox.c:14` | `#define _GNU_SOURCE` |
| `__has_feature` | macro | `tests/test_os_sandbox.c:274` | `#define __has_feature(x)` |
| `main` | function | `tests/test_os_sandbox.c:447` | `int main(void)` |
| `net_ns_inode` | function | `tests/test_os_sandbox.c:378` | `static unsigned long net_ns_inode(void)` |
| `suite` | function | `tests/test_os_sandbox.c:387` | `* suite (it is best-effort defense in depth), and on a host that allows them the  * isolation mus...` |
| `test_cap_memory_denies_past_cap` | function | `tests/test_os_sandbox.c:281` | `static void test_cap_memory_denies_past_cap(void **state)` |
| `test_harden_allows_permitted_syscall` | function | `tests/test_os_sandbox.c:136` | `static void test_harden_allows_permitted_syscall(void **state)` |
| `test_harden_blocks_exec_mmap` | function | `tests/test_os_sandbox.c:202` | `static void test_harden_blocks_exec_mmap(void **state)` |
| `test_harden_blocks_exec_mprotect` | function | `tests/test_os_sandbox.c:222` | `static void test_harden_blocks_exec_mprotect(void **state)` |
| `test_harden_decoder_soft_open` | function | `tests/test_os_sandbox.c:97` | `static void test_harden_decoder_soft_open(void **state)` |
| `test_harden_errno_denies_with_eperm` | function | `tests/test_os_sandbox.c:152` | `static void test_harden_errno_denies_with_eperm(void **state)` |
| `test_harden_kills_denied_syscall` | function | `tests/test_os_sandbox.c:79` | `static void test_harden_kills_denied_syscall(void **state)` |
| `test_harden_kills_io_uring_setup` | function | `tests/test_os_sandbox.c:170` | `static void test_harden_kills_io_uring_setup(void **state)` |
| `test_helper_denylist` | function | `tests/test_os_sandbox.c:411` | `static void test_helper_denylist(void **state)` |
| `test_landlock_abi_present` | function | `tests/test_os_sandbox.c:307` | `static void test_landlock_abi_present(void **state)` |
| `test_landlock_allow_read` | function | `tests/test_os_sandbox.c:331` | `static void test_landlock_allow_read(void **state)` |
| `test_landlock_deny_all` | function | `tests/test_os_sandbox.c:313` | `static void test_landlock_deny_all(void **state)` |
| `test_no_dump_undumpable` | function | `tests/test_os_sandbox.c:254` | `static void test_no_dump_undumpable(void **state)` |
| `test_policy_allows_safe` | function | `tests/test_os_sandbox.c:43` | `static void test_policy_allows_safe(void **state)` |
| `test_policy_denies_dangerous` | function | `tests/test_os_sandbox.c:51` | `static void test_policy_denies_dangerous(void **state)` |
| `test_policy_denies_io_uring` | function | `tests/test_os_sandbox.c:64` | `static void test_policy_denies_io_uring(void **state)` |
| `test_policy_size` | function | `tests/test_os_sandbox.c:71` | `static void test_policy_size(void **state)` |
| `test_prot_allowed_wx` | function | `tests/test_os_sandbox.c:191` | `static void test_prot_allowed_wx(void **state)` |
| `PNG1` | macro | `tests/test_page_load.c:21` | `#define PNG1` |
| `_GNU_SOURCE` | macro | `tests/test_page_load.c:2` | `#define _GNU_SOURCE` |
| `after` | function | `tests/test_page_load.c:96` | `static int after(void *ctx)` |
| `css_fetch` | function | `tests/test_page_load.c:139` | `static int css_fetch(void *ctx, const char *m, const char *url, const char *b, size_t bl, int *st...` |
| `load_with_preview` | function | `tests/test_page_load.c:192` | `static seen load_with_preview(const char *script_src)` |
| `main` | function | `tests/test_page_load.c:269` | `int main(int argc, char **argv)` |
| `n` | type_alias | `tests/test_page_load.c:136` | `typedef struct seen { int n;` |
| `next` | function | `tests/test_page_load.c:37` | `static il_result *next(int fd)` |
| `no_fetch` | function | `tests/test_page_load.c:29` | `static int no_fetch(void *ctx, const char *m, const char *url, const char *b, size_t bl, int *st,...` |
| `note_free` | function | `tests/test_page_load.c:73` | `static void note_free(void *ctx)` |
| `now_s` | function | `tests/test_page_load.c:23` | `static double now_s(void)` |
| `on_preview` | function | `tests/test_page_load.c:181` | `static void on_preview(void *ctx, char *title, pv_view *v)` |
| `seen` | struct | `tests/test_page_load.c:137` | `` |
| `test_a_load_is_cancelled_while_its_script_runs` | function | `tests/test_page_load.c:98` | `static void test_a_load_is_cancelled_while_its_script_runs(void **state)` |
| `test_a_load_returns_the_page` | function | `tests/test_page_load.c:120` | `static void test_a_load_returns_the_page(void **state)` |
| `test_closing_a_loader_never_waits` | function | `tests/test_page_load.c:75` | `static void test_closing_a_loader_never_waits(void **state)` |
| `test_images_arrive_decoded` | function | `tests/test_page_load.c:45` | `static void test_images_arrive_decoded(void **state)` |
| `test_input_job_and_dispose` | function | `tests/test_page_load.c:230` | `static void test_input_job_and_dispose(void **state)` |
| `test_kept_sheets_carry_their_url` | function | `tests/test_page_load.c:152` | `static void test_kept_sheets_carry_their_url(void **state)` |
| `test_preview_comes_before_the_scripts` | function | `tests/test_page_load.c:217` | `static void test_preview_comes_before_the_scripts(void **state)` |
| `main` | function | `tests/test_page_menu.c:83` | `int main(void)` |
| `show` | function | `tests/test_page_menu.c:13` | `static const char *show(const pm_ctx *c, const pm_ext *x, size_t nx, double h)` |
| `test_extensions` | function | `tests/test_page_menu.c:48` | `static void test_extensions(void **state)` |
| `test_geometry` | function | `tests/test_page_menu.c:66` | `static void test_geometry(void **state)` |
| `test_groups` | function | `tests/test_page_menu.c:25` | `static void test_groups(void **state)` |
| `BOX` | macro | `tests/test_page_view.c:7581` | `#define BOX(t)` |
| `CSS_FONT_PCT` | macro | `tests/test_page_view.c:33` | `#define CSS_FONT_PCT` |
| `ancestor` | function | `tests/test_page_view.c:3549` | `* wrapper to its positioned ancestor (Reddit's Apple sign-in overlay). Read as the width (315 px)...` |
| `applies` | function | `tests/test_page_view.c:6737` | `* <style>: an extern rule applies (presentation and display:none alike);` |
| `box_of_run_with_bg` | function | `tests/test_page_view.c:5415` | `static const pv_box_def *box_of_run_with_bg(const pv_view *v, int bg)` |
| `break` | function | `tests/test_page_view.c:787` | `* block break (from entering <p>);` |
| `collect_elements` | function | `tests/test_page_view.c:6452` | `static void collect_elements(lxb_dom_node_t *n, lxb_dom_element_t **out, size_t *cnt, size_t cap)` |
| `count_empty_lines` | function | `tests/test_page_view.c:5118` | `static int count_empty_lines(const pv_view *v)` |
| `count_inputs` | function | `tests/test_page_view.c:4859` | `static size_t count_inputs(const pv_view *v, int type)` |
| `dropped` | function | `tests/test_page_view.c:436` | `* either flank is dropped (the inter-cell rule above stays). */ static void test_build_table_inli...` |
| `find_image` | function | `tests/test_page_view.c:62` | `static const pv_run *find_image(const pv_view *v, const char *src)` |
| `find_input` | function | `tests/test_page_view.c:4733` | `static const pv_run *find_input(const pv_view *v, const char *name)` |
| `find_link` | function | `tests/test_page_view.c:80` | `static const pv_run *find_link(const pv_view *v, const char *href)` |
| `find_sub` | function | `tests/test_page_view.c:53` | `static const pv_run *find_sub(const pv_view *v, const char *sub)` |
| `find_svg` | function | `tests/test_page_view.c:88` | `static const pv_run *find_svg(const pv_view *v)` |
| `find_text` | function | `tests/test_page_view.c:44` | `static const pv_run *find_text(const pv_view *v, const char *text)` |
| `find_video` | function | `tests/test_page_view.c:71` | `static const pv_run *find_video(const pv_view *v, const char *src)` |
| `float_id` | function | `tests/test_page_view.c:2259` | `* A run inside a float nested in another float reports the inner element as * float_id (unchanged) plus the outer...` |
| `form` | function | `tests/test_page_view.c:4799` | `* invisible PV_IN_SUBMIT_BOX proxy carries the form (spec/page_view.md). */ assert_non_null(find_text(v, "Log in"));` |
| `height` | function | `tests/test_page_view.c:6711` | `* real height (jkanime's donghuas/ovas panes are display:none, yet all their  * thumbnails flowed...` |
| `ids_probe` | struct | `tests/test_page_view.c:1982` | `` |
| `ids_probe_fn` | function | `tests/test_page_view.c:1983` | `static dom_node_id ids_probe_fn(void *ctx, const void *native)` |
| `input_label_of` | function | `tests/test_page_view.c:4883` | `static const char *input_label_of(const pv_view *v, size_t nth)` |
| `it` | function | `tests/test_page_view.c:718` | `* the rest of the row share it (so an overflowing table degrades to one row per * line, not one blob). */...` |
| `line` | function | `tests/test_page_view.c:2728` | `* contiguous item run and dropped every cell onto its own line (Wikipedia's sister  * projects ta...` |
| `main` | function | `tests/test_page_view.c:7703` | `int main(void)` |
| `margin` | function | `tests/test_page_view.c:5545` | `* inline box of its own that carries the margin (CSS 2.1 12.1: the pseudo is a box whose  * style...` |
| `opt_is` | function | `tests/test_page_view.c:7670` | `static int opt_is(const sm_opt *o, const char *value, const char *label, unsigned flags, int index)` |
| `ordinal` | function | `tests/test_page_view.c:2561` | `* cont_item ordinal (they are one flex/grid item and must flow together in one * cell);` |
| `parse` | function | `tests/test_page_view.c:36` | `static hp_document *parse(const char *html)` |
| `reverted` | function | `tests/test_page_view.c:6697` | `* behavior of treating inline display:none as visible when JS is off * was reverted (commit 897f414 regression)...` |
| `run_with_text` | function | `tests/test_page_view.c:5485` | `static const pv_run *run_with_text(const pv_view *v, const char *text)` |
| `scales` | function | `tests/test_page_view.c:6613` | `* value the UA rule scales (tanda 19). */ static void test_build_heading_own_relative_size_replac...` |
| `short` | function | `tests/test_page_view.c:2445` | `* heading came out two thirds short (and its UA margin with it, once it had a box). */ static voi...` |
| `size` | function | `tests/test_page_view.c:856` | `* size (~100px) instead of the CSS 40px, blowing up flex rows (slashdot socials). */ static void ...` |
| `styled` | function | `tests/test_page_view.c:872` | `static pv_view *styled(hp_document *doc, const char *css)` |
| `table` | function | `tests/test_page_view.c:7520` | `* table (the cache replays the root matcher), and must equal the uncached build. */ static void t...` |
| `test_after_box_on_empty_element` | function | `tests/test_page_view.c:6073` | `static void test_after_box_on_empty_element(void **state)` |
| `test_after_content_stays_in_flex_item` | function | `tests/test_page_view.c:6050` | `static void test_after_content_stays_in_flex_item(void **state)` |
| `test_append_copies_fields` | function | `tests/test_page_view.c:107` | `static void test_append_copies_fields(void **state)` |
| `test_append_image_copies_fields` | function | `tests/test_page_view.c:134` | `static void test_append_image_copies_fields(void **state)` |
| `test_append_image_null_args` | function | `tests/test_page_view.c:150` | `static void test_append_image_null_args(void **state)` |
| `test_append_null_args` | function | `tests/test_page_view.c:214` | `static void test_append_null_args(void **state)` |
| `test_append_transcodes_cp1252_quotes` | function | `tests/test_page_view.c:186` | `static void test_append_transcodes_cp1252_quotes(void **state)` |
| `test_append_transcodes_latin1` | function | `tests/test_page_view.c:165` | `static void test_append_transcodes_latin1(void **state)` |
| `test_append_transcodes_word` | function | `tests/test_page_view.c:175` | `static void test_append_transcodes_word(void **state)` |
| `test_append_undefined_cp1252_is_qmark` | function | `tests/test_page_view.c:196` | `static void test_append_undefined_cp1252_is_qmark(void **state)` |
| `test_append_valid_utf8_passthrough` | function | `tests/test_page_view.c:206` | `static void test_append_valid_utf8_passthrough(void **state)` |
| `test_append_video_copies_fields` | function | `tests/test_page_view.c:7308` | `static void test_append_video_copies_fields(void **state)` |
| `test_append_video_no_poster` | function | `tests/test_page_view.c:7327` | `static void test_append_video_no_poster(void **state)` |
| `test_append_video_null_args` | function | `tests/test_page_view.c:7343` | `static void test_append_video_null_args(void **state)` |
| `test_author_list_padding_replaces_ua_indent` | function | `tests/test_page_view.c:6770` | `static void test_author_list_padding_replaces_ua_indent(void **state)` |
| `test_bare_table_cells_share_a_row` | function | `tests/test_page_view.c:3291` | `static void test_bare_table_cells_share_a_row(void **state)` |
| `test_before_box_before_text` | function | `tests/test_page_view.c:5902` | `static void test_before_box_before_text(void **state)` |
| `test_before_box_on_empty_element` | function | `tests/test_page_view.c:5647` | `static void test_before_box_on_empty_element(void **state)` |
| `test_before_box_on_host_with_only_element_children` | function | `tests/test_page_view.c:5666` | `static void test_before_box_on_host_with_only_element_children(void **state)` |
| `test_before_rides_float_and_container` | function | `tests/test_page_view.c:6797` | `static void test_before_rides_float_and_container(void **state)` |
| `test_block_inside_inline_block_in_line` | function | `tests/test_page_view.c:6895` | `static void test_block_inside_inline_block_in_line(void **state)` |
| `test_body_background_propagates_to_canvas` | function | `tests/test_page_view.c:5685` | `static void test_body_background_propagates_to_canvas(void **state)` |
| `test_body_overflow_goes_to_viewport` | function | `tests/test_page_view.c:4980` | `static void test_body_overflow_goes_to_viewport(void **state)` |
| `test_box_defaults_and_setter` | function | `tests/test_page_view.c:3949` | `static void test_box_defaults_and_setter(void **state)` |
| `test_box_min_width_zero_is_declared` | function | `tests/test_page_view.c:5366` | `static void test_box_min_width_zero_is_declared(void **state)` |
| `test_br_continuation_flag` | function | `tests/test_page_view.c:5161` | `static void test_br_continuation_flag(void **state)` |
| `test_br_opening_line_is_empty_line` | function | `tests/test_page_view.c:5130` | `static void test_br_opening_line_is_empty_line(void **state)` |
| `test_build_abs_child_is_not_a_flex_item` | function | `tests/test_page_view.c:3701` | `static void test_build_abs_child_is_not_a_flex_item(void **state)` |
| `test_build_absolute_inside_float_escapes` | function | `tests/test_page_view.c:2408` | `static void test_build_absolute_inside_float_escapes(void **state)` |
| `test_build_anon_inline_block_row_wraps` | function | `tests/test_page_view.c:2053` | `static void test_build_anon_inline_block_row_wraps(void **state)` |
| `test_build_anon_row_word_space_gap` | function | `tests/test_page_view.c:2015` | `static void test_build_anon_row_word_space_gap(void **state)` |
| `test_build_audio_as_video_kind` | function | `tests/test_page_view.c:7437` | `static void test_build_audio_as_video_kind(void **state)` |
| `test_build_author_color` | function | `tests/test_page_view.c:1767` | `static void test_build_author_color(void **state)` |
| `test_build_bgcolor_attr_fallback` | function | `tests/test_page_view.c:666` | `static void test_build_bgcolor_attr_fallback(void **state)` |
| `test_build_blank_nodes_of_a_heading` | function | `tests/test_page_view.c:3433` | `static void test_build_blank_nodes_of_a_heading(void **state)` |
| `test_build_block_break_between_paragraphs` | function | `tests/test_page_view.c:755` | `static void test_build_block_break_between_paragraphs(void **state)` |
| `test_build_block_control_keeps_its_size` | function | `tests/test_page_view.c:3315` | `static void test_build_block_control_keeps_its_size(void **state)` |
| `test_build_border_none_has_no_width` | function | `tests/test_page_view.c:989` | `static void test_build_border_none_has_no_width(void **state)` |
| `test_build_box_leaf_inline` | function | `tests/test_page_view.c:3914` | `static void test_build_box_leaf_inline(void **state)` |
| `test_build_box_tree_empty_no_box` | function | `tests/test_page_view.c:4721` | `static void test_build_box_tree_empty_no_box(void **state)` |
| `test_build_box_tree_textless_wrapper` | function | `tests/test_page_view.c:4590` | `static void test_build_box_tree_textless_wrapper(void **state)` |
| `test_build_boxdeco_border_padding` | function | `tests/test_page_view.c:4101` | `static void test_build_boxdeco_border_padding(void **state)` |
| `test_build_boxdeco_defaults_no_box` | function | `tests/test_page_view.c:4496` | `static void test_build_boxdeco_defaults_no_box(void **state)` |
| `test_build_boxdeco_dims_alone_trigger_box` | function | `tests/test_page_view.c:4391` | `static void test_build_boxdeco_dims_alone_trigger_box(void **state)` |
| `test_build_boxdeco_fit_content_height_is_auto` | function | `tests/test_page_view.c:4061` | `static void test_build_boxdeco_fit_content_height_is_auto(void **state)` |
| `test_build_boxdeco_h_margin_alone_creates_box` | function | `tests/test_page_view.c:3980` | `static void test_build_boxdeco_h_margin_alone_creates_box(void **state)` |
| `test_build_boxdeco_h_margin_zero_auto_no_box` | function | `tests/test_page_view.c:4000` | `static void test_build_boxdeco_h_margin_zero_auto_no_box(void **state)` |
| `test_build_boxdeco_min_content_height_is_auto` | function | `tests/test_page_view.c:4083` | `static void test_build_boxdeco_min_content_height_is_auto(void **state)` |
| `test_build_boxdeco_shadow_outline` | function | `tests/test_page_view.c:4289` | `static void test_build_boxdeco_shadow_outline(void **state)` |
| `test_build_boxdeco_shared_id_within_block` | function | `tests/test_page_view.c:4528` | `static void test_build_boxdeco_shared_id_within_block(void **state)` |
| `test_build_boxdeco_sibling_blocks_distinct_ids` | function | `tests/test_page_view.c:4510` | `static void test_build_boxdeco_sibling_blocks_distinct_ids(void **state)` |
| `test_build_boxdeco_visibility_overflow_cursor` | function | `tests/test_page_view.c:4312` | `static void test_build_boxdeco_visibility_overflow_cursor(void **state)` |
| `test_build_boxdef_carries_node_id` | function | `tests/test_page_view.c:4024` | `static void test_build_boxdef_carries_node_id(void **state)` |
| `test_build_caret_color_inherited` | function | `tests/test_page_view.c:7284` | `static void test_build_caret_color_inherited(void **state)` |
| `test_build_cell_inline_styles_and_th_align` | function | `tests/test_page_view.c:2945` | `static void test_build_cell_inline_styles_and_th_align(void **state)` |
| `test_build_clear_of_empty_elements` | function | `tests/test_page_view.c:2187` | `static void test_build_clear_of_empty_elements(void **state)` |
| `test_build_closed_dialog_hidden` | function | `tests/test_page_view.c:2680` | `static void test_build_closed_dialog_hidden(void **state)` |
| `test_build_combinator_selectors` | function | `tests/test_page_view.c:1899` | `static void test_build_combinator_selectors(void **state)` |
| `test_build_component_custom_props` | function | `tests/test_page_view.c:6646` | `static void test_build_component_custom_props(void **state)` |
| `test_build_cont_item_identity` | function | `tests/test_page_view.c:2563` | `static void test_build_cont_item_identity(void **state)` |
| `test_build_container_registry_holds_a_real_page` | function | `tests/test_page_view.c:3378` | `static void test_build_container_registry_holds_a_real_page(void **state)` |
| `test_build_content_visibility_hidden_folds` | function | `tests/test_page_view.c:7239` | `static void test_build_content_visibility_hidden_folds(void **state)` |
| `test_build_control_without_form` | function | `tests/test_page_view.c:6146` | `static void test_build_control_without_form(void **state)` |
| `test_build_css_bold_and_inline_wins` | function | `tests/test_page_view.c:6590` | `static void test_build_css_bold_and_inline_wins(void **state)` |
| `test_build_current_color_background_has_initial` | function | `tests/test_page_view.c:3241` | `static void test_build_current_color_background_has_initial(void **state)` |
| `test_build_cursor_alone_triggers_box` | function | `tests/test_page_view.c:4336` | `static void test_build_cursor_alone_triggers_box(void **state)` |
| `test_build_display_inherit_contents` | function | `tests/test_page_view.c:2629` | `static void test_build_display_inherit_contents(void **state)` |
| `test_build_display_none_hidden` | function | `tests/test_page_view.c:6685` | `static void test_build_display_none_hidden(void **state)` |
| `test_build_empty_box_gets_run_and_box` | function | `tests/test_page_view.c:4175` | `static void test_build_empty_box_gets_run_and_box(void **state)` |
| `test_build_empty_document` | function | `tests/test_page_view.c:1731` | `static void test_build_empty_document(void **state)` |
| `test_build_empty_flex_grow_spacer` | function | `tests/test_page_view.c:1549` | `static void test_build_empty_flex_grow_spacer(void **state)` |
| `test_build_flex_anchor_is_its_own_block` | function | `tests/test_page_view.c:2469` | `static void test_build_flex_anchor_is_its_own_block(void **state)` |
| `test_build_flex_container` | function | `tests/test_page_view.c:1937` | `static void test_build_flex_container(void **state)` |
| `test_build_flex_container_from_sheet` | function | `tests/test_page_view.c:3802` | `static void test_build_flex_container_from_sheet(void **state)` |
| `test_build_flex_item_values` | function | `tests/test_page_view.c:2125` | `static void test_build_flex_item_values(void **state)` |
| `test_build_flex_whitespace_not_item` | function | `tests/test_page_view.c:2485` | `static void test_build_flex_whitespace_not_item(void **state)` |
| `test_build_flex_wrap_align_row_gap` | function | `tests/test_page_view.c:2084` | `static void test_build_flex_wrap_align_row_gap(void **state)` |
| `test_build_float_ignored_in_flex_item` | function | `tests/test_page_view.c:3143` | `static void test_build_float_ignored_in_flex_item(void **state)` |
| `test_build_float_outermost_founder` | function | `tests/test_page_view.c:2262` | `static void test_build_float_outermost_founder(void **state)` |
| `test_build_float_threading` | function | `tests/test_page_view.c:2216` | `static void test_build_float_threading(void **state)` |
| `test_build_float_widthless_stays_unset` | function | `tests/test_page_view.c:1493` | `static void test_build_float_widthless_stays_unset(void **state)` |
| `test_build_flow_table_row_is_one_block` | function | `tests/test_page_view.c:4249` | `static void test_build_flow_table_row_is_one_block(void **state)` |
| `test_build_font_family_one_property` | function | `tests/test_page_view.c:2657` | `static void test_build_font_family_one_property(void **state)` |
| `test_build_font_list_inherits` | function | `tests/test_page_view.c:3631` | `static void test_build_font_list_inherits(void **state)` |
| `test_build_fontface_hash` | function | `tests/test_page_view.c:3000` | `static void test_build_fontface_hash(void **state)` |
| `test_build_form_post_and_hidden` | function | `tests/test_page_view.c:4776` | `static void test_build_form_post_and_hidden(void **state)` |
| `test_build_frame_with_only_oof_content_keeps_box` | function | `tests/test_page_view.c:4618` | `static void test_build_frame_with_only_oof_content_keeps_box(void **state)` |
| `test_build_generic_mono_default_size` | function | `tests/test_page_view.c:1331` | `static void test_build_generic_mono_default_size(void **state)` |
| `test_build_grid_autofill_marker` | function | `tests/test_page_view.c:2980` | `static void test_build_grid_autofill_marker(void **state)` |
| `test_build_grid_columns_from_sheet` | function | `tests/test_page_view.c:3824` | `static void test_build_grid_columns_from_sheet(void **state)` |
| `test_build_grid_container` | function | `tests/test_page_view.c:2960` | `static void test_build_grid_container(void **state)` |
| `test_build_hbox_container_width_never_seeds_items` | function | `tests/test_page_view.c:2379` | `static void test_build_hbox_container_width_never_seeds_items(void **state)` |
| `test_build_hbox_margin_above_container_merges` | function | `tests/test_page_view.c:2359` | `static void test_build_hbox_margin_above_container_merges(void **state)` |
| `test_build_heading_level` | function | `tests/test_page_view.c:253` | `static void test_build_heading_level(void **state)` |
| `test_build_holds_floats_flag` | function | `tests/test_page_view.c:1232` | `static void test_build_holds_floats_flag(void **state)` |
| `test_build_iframe_display_none_hidden` | function | `tests/test_page_view.c:7504` | `static void test_build_iframe_display_none_hidden(void **state)` |
| `test_build_iframe_emits_navigable_link` | function | `tests/test_page_view.c:7451` | `static void test_build_iframe_emits_navigable_link(void **state)` |
| `test_build_iframe_without_src_ignored` | function | `tests/test_page_view.c:7491` | `static void test_build_iframe_without_src_ignored(void **state)` |
| `test_build_image_auto_size_keeps_attr` | function | `tests/test_page_view.c:1529` | `static void test_build_image_auto_size_keeps_attr(void **state)` |
| `test_build_image_css_size_overrides_attr` | function | `tests/test_page_view.c:1512` | `static void test_build_image_css_size_overrides_attr(void **state)` |
| `test_build_image_in_skipped_subtree_ignored` | function | `tests/test_page_view.c:1567` | `static void test_build_image_in_skipped_subtree_ignored(void **state)` |
| `test_build_image_no_src_and_no_srcset_ignored` | function | `tests/test_page_view.c:1716` | `static void test_build_image_no_src_and_no_srcset_ignored(void **state)` |
| `test_build_image_plain_src_wins_over_srcset` | function | `tests/test_page_view.c:1673` | `static void test_build_image_plain_src_wins_over_srcset(void **state)` |
| `test_build_image_px_and_tracking_dims` | function | `tests/test_page_view.c:831` | `static void test_build_image_px_and_tracking_dims(void **state)` |
| `test_build_image_rendering_inherited` | function | `tests/test_page_view.c:7265` | `static void test_build_image_rendering_inherited(void **state)` |
| `test_build_image_srcset_data_url_not_truncated_at_comma` | function | `tests/test_page_view.c:1701` | `static void test_build_image_srcset_data_url_not_truncated_at_comma(void **state)` |
| `test_build_image_srcset_fallback_when_no_src` | function | `tests/test_page_view.c:1657` | `static void test_build_image_srcset_fallback_when_no_src(void **state)` |
| `test_build_image_srcset_single_no_descriptor` | function | `tests/test_page_view.c:1688` | `static void test_build_image_srcset_single_no_descriptor(void **state)` |
| `test_build_image_unknown_dims` | function | `tests/test_page_view.c:816` | `static void test_build_image_unknown_dims(void **state)` |
| `test_build_image_with_dims` | function | `tests/test_page_view.c:799` | `static void test_build_image_with_dims(void **state)` |
| `test_build_image_without_src_dims_emit_broken` | function | `tests/test_page_view.c:1640` | `static void test_build_image_without_src_dims_emit_broken(void **state)` |
| `test_build_image_without_src_ignored` | function | `tests/test_page_view.c:1609` | `static void test_build_image_without_src_ignored(void **state)` |
| `test_build_img_css_auto_beats_attributes` | function | `tests/test_page_view.c:1285` | `static void test_build_img_css_auto_beats_attributes(void **state)` |
| `test_build_img_loading_lazy_is_recorded` | function | `tests/test_page_view.c:3096` | `static void test_build_img_loading_lazy_is_recorded(void **state)` |
| `test_build_inline_block_row_alignment` | function | `tests/test_page_view.c:3072` | `static void test_build_inline_block_row_alignment(void **state)` |
| `test_build_inline_block_row_ignores_oof_child` | function | `tests/test_page_view.c:3218` | `static void test_build_inline_block_row_ignores_oof_child(void **state)` |
| `test_build_inline_emphasis` | function | `tests/test_page_view.c:270` | `static void test_build_inline_emphasis(void **state)` |
| `test_build_inline_flex_is_inline_level` | function | `tests/test_page_view.c:3342` | `static void test_build_inline_flex_is_inline_level(void **state)` |
| `test_build_inline_link_no_break_within_paragraph` | function | `tests/test_page_view.c:781` | `static void test_build_inline_link_no_break_within_paragraph(void **state)` |
| `test_build_inline_text_shifts` | function | `tests/test_page_view.c:945` | `static void test_build_inline_text_shifts(void **state)` |
| `test_build_inline_whitespace_kept` | function | `tests/test_page_view.c:2541` | `static void test_build_inline_whitespace_kept(void **state)` |
| `test_build_input_bare_chrome` | function | `tests/test_page_view.c:3121` | `static void test_build_input_bare_chrome(void **state)` |
| `test_build_input_keeps_ua_field_background` | function | `tests/test_page_view.c:3163` | `static void test_build_input_keeps_ua_field_background(void **state)` |
| `test_build_input_own_box_and_placeholder` | function | `tests/test_page_view.c:3188` | `static void test_build_input_own_box_and_placeholder(void **state)` |
| `test_build_intrinsic_width_flag` | function | `tests/test_page_view.c:3451` | `static void test_build_intrinsic_width_flag(void **state)` |
| `test_build_line_height_normal_stops_inheritance` | function | `tests/test_page_view.c:971` | `static void test_build_line_height_normal_stops_inheritance(void **state)` |
| `test_build_link_with_href` | function | `tests/test_page_view.c:736` | `static void test_build_link_with_href(void **state)` |
| `test_build_live_iframe_is_a_sized_replaced_run` | function | `tests/test_page_view.c:7471` | `static void test_build_live_iframe_is_a_sized_replaced_run(void **state)` |
| `test_build_live_uses_resolver_ids` | function | `tests/test_page_view.c:1992` | `static void test_build_live_uses_resolver_ids(void **state)` |
| `test_build_lone_float_container_is_row_item` | function | `tests/test_page_view.c:3404` | `static void test_build_lone_float_container_is_row_item(void **state)` |
| `test_build_lone_rich_table_cell_once` | function | `tests/test_page_view.c:3581` | `static void test_build_lone_rich_table_cell_once(void **state)` |
| `test_build_long_class_attribute_keeps_classes` | function | `tests/test_page_view.c:3025` | `static void test_build_long_class_attribute_keeps_classes(void **state)` |
| `test_build_multilink_table_flows_links` | function | `tests/test_page_view.c:576` | `static void test_build_multilink_table_flows_links(void **state)` |
| `test_build_nested_table_not_flattened` | function | `tests/test_page_view.c:687` | `static void test_build_nested_table_not_flattened(void **state)` |
| `test_build_node_id_matches_dom_index` | function | `tests/test_page_view.c:7150` | `static void test_build_node_id_matches_dom_index(void **state)` |
| `test_build_noscript_hidden_when_js_on` | function | `tests/test_page_view.c:1596` | `static void test_build_noscript_hidden_when_js_on(void **state)` |
| `test_build_noscript_shown_when_js_off` | function | `tests/test_page_view.c:1583` | `static void test_build_noscript_shown_when_js_off(void **state)` |
| `test_build_null_args` | function | `tests/test_page_view.c:231` | `static void test_build_null_args(void **state)` |
| `test_build_of_type_on_sibling` | function | `tests/test_page_view.c:6318` | `static void test_build_of_type_on_sibling(void **state)` |
| `test_build_oof_flag_badges_idiom` | function | `tests/test_page_view.c:3782` | `static void test_build_oof_flag_badges_idiom(void **state)` |
| `test_build_oof_flag_via_cascade` | function | `tests/test_page_view.c:3758` | `static void test_build_oof_flag_via_cascade(void **state)` |
| `test_build_oof_image_carries_block_id` | function | `tests/test_page_view.c:2294` | `static void test_build_oof_image_carries_block_id(void **state)` |
| `test_build_ordered_and_nested_list` | function | `tests/test_page_view.c:330` | `static void test_build_ordered_and_nested_list(void **state)` |
| `test_build_pct_height_under_definite_auto_parent` | function | `tests/test_page_view.c:4683` | `static void test_build_pct_height_under_definite_auto_parent(void **state)` |
| `test_build_plain_text` | function | `tests/test_page_view.c:240` | `static void test_build_plain_text(void **state)` |
| `test_build_pointer_events_on_box` | function | `tests/test_page_view.c:7220` | `static void test_build_pointer_events_on_box(void **state)` |
| `test_build_pre_inherited_by_child_blocks` | function | `tests/test_page_view.c:1099` | `static void test_build_pre_inherited_by_child_blocks(void **state)` |
| `test_build_pre_trailing_newline_breaks` | function | `tests/test_page_view.c:1077` | `static void test_build_pre_trailing_newline_breaks(void **state)` |
| `test_build_pseudo_classes_and_siblings` | function | `tests/test_page_view.c:6252` | `static void test_build_pseudo_classes_and_siblings(void **state)` |
| `test_build_quotation_marks` | function | `tests/test_page_view.c:7648` | `static void test_build_quotation_marks(void **state)` |
| `test_build_reader_skips_boilerplate` | function | `tests/test_page_view.c:7106` | `static void test_build_reader_skips_boilerplate(void **state)` |
| `test_build_replaced_vertical_align` | function | `tests/test_page_view.c:906` | `static void test_build_replaced_vertical_align(void **state)` |
| `test_build_root_element_style_inherits` | function | `tests/test_page_view.c:3663` | `static void test_build_root_element_style_inherits(void **state)` |
| `test_build_root_font_size_is_overridable` | function | `tests/test_page_view.c:3681` | `static void test_build_root_font_size_is_overridable(void **state)` |
| `test_build_row_background_shows_in_its_cells` | function | `tests/test_page_view.c:2888` | `static void test_build_row_background_shows_in_its_cells(void **state)` |
| `test_build_rowspan_moves_later_rows` | function | `tests/test_page_view.c:2859` | `static void test_build_rowspan_moves_later_rows(void **state)` |
| `test_build_search_form_get` | function | `tests/test_page_view.c:4743` | `static void test_build_search_form_get(void **state)` |
| `test_build_select_defaults_to_first_option` | function | `tests/test_page_view.c:6129` | `static void test_build_select_defaults_to_first_option(void **state)` |
| `test_build_select_shows_selected_option` | function | `tests/test_page_view.c:6090` | `static void test_build_select_shows_selected_option(void **state)` |
| `test_build_sibling_combinator_on_an_ancestor` | function | `tests/test_page_view.c:2922` | `static void test_build_sibling_combinator_on_an_ancestor(void **state)` |
| `test_build_skips_script_and_style` | function | `tests/test_page_view.c:767` | `static void test_build_skips_script_and_style(void **state)` |
| `test_build_sourceless_video_keeps_its_box` | function | `tests/test_page_view.c:4642` | `static void test_build_sourceless_video_keeps_its_box(void **state)` |
| `test_build_space_after_leading_float_img_dropped` | function | `tests/test_page_view.c:1127` | `static void test_build_space_after_leading_float_img_dropped(void **state)` |
| `test_build_style_cache_distinct_siblings` | function | `tests/test_page_view.c:6408` | `static void test_build_style_cache_distinct_siblings(void **state)` |
| `test_build_styled_external_css` | function | `tests/test_page_view.c:6741` | `static void test_build_styled_external_css(void **state)` |
| `test_build_svg_css_stroke_inherited` | function | `tests/test_page_view.c:3527` | `static void test_build_svg_css_stroke_inherited(void **state)` |
| `test_build_svg_descendant_css_paint` | function | `tests/test_page_view.c:3495` | `static void test_build_svg_descendant_css_paint(void **state)` |
| `test_build_svg_fills_border_box_ancestor` | function | `tests/test_page_view.c:1428` | `static void test_build_svg_fills_border_box_ancestor(void **state)` |
| `test_build_svg_no_ancestor_width_unset` | function | `tests/test_page_view.c:1448` | `static void test_build_svg_no_ancestor_width_unset(void **state)` |
| `test_build_svg_own_box` | function | `tests/test_page_view.c:881` | `static void test_build_svg_own_box(void **state)` |
| `test_build_svg_percent_width` | function | `tests/test_page_view.c:1026` | `static void test_build_svg_percent_width(void **state)` |
| `test_build_table_cell_author_styles` | function | `tests/test_page_view.c:6347` | `static void test_build_table_cell_author_styles(void **state)` |
| `test_build_table_cell_keeps_its_runs` | function | `tests/test_page_view.c:461` | `static void test_build_table_cell_keeps_its_runs(void **state)` |
| `test_build_table_cellless_display_table_is_not_nested` | function | `tests/test_page_view.c:2786` | `static void test_build_table_cellless_display_table_is_not_nested(void **state)` |
| `test_build_table_colspan_rowspan` | function | `tests/test_page_view.c:2812` | `static void test_build_table_colspan_rowspan(void **state)` |
| `test_build_table_grid` | function | `tests/test_page_view.c:354` | `static void test_build_table_grid(void **state)` |
| `test_build_table_intercell_whitespace_dropped` | function | `tests/test_page_view.c:394` | `static void test_build_table_intercell_whitespace_dropped(void **state)` |
| `test_build_text_align_and_font_size` | function | `tests/test_page_view.c:6520` | `static void test_build_text_align_and_font_size(void **state)` |
| `test_build_text_balance_inherits` | function | `tests/test_page_view.c:3600` | `static void test_build_text_balance_inherits(void **state)` |
| `test_build_text_decoration` | function | `tests/test_page_view.c:6567` | `static void test_build_text_decoration(void **state)` |
| `test_build_text_overflow_and_word_break` | function | `tests/test_page_view.c:4436` | `static void test_build_text_overflow_and_word_break(void **state)` |
| `test_build_textarea_value` | function | `tests/test_page_view.c:4840` | `static void test_build_textarea_value(void **state)` |
| `test_build_two_forms_distinct_groups` | function | `tests/test_page_view.c:6159` | `static void test_build_two_forms_distinct_groups(void **state)` |
| `test_build_ua_mono_and_italic_tags` | function | `tests/test_page_view.c:1045` | `static void test_build_ua_mono_and_italic_tags(void **state)` |
| `test_build_unordered_list` | function | `tests/test_page_view.c:311` | `static void test_build_unordered_list(void **state)` |
| `test_build_user_select` | function | `tests/test_page_view.c:3614` | `static void test_build_user_select(void **state)` |
| `test_build_valign_stays_off_layout_items` | function | `tests/test_page_view.c:924` | `static void test_build_valign_stays_off_layout_items(void **state)` |
| `test_build_video_fallback_suppressed` | function | `tests/test_page_view.c:7411` | `static void test_build_video_fallback_suppressed(void **state)` |
| `test_build_video_source_type_preference` | function | `tests/test_page_view.c:7393` | `static void test_build_video_source_type_preference(void **state)` |
| `test_build_video_uses_source_child` | function | `tests/test_page_view.c:7373` | `static void test_build_video_uses_source_child(void **state)` |
| `test_build_video_with_source` | function | `tests/test_page_view.c:7353` | `static void test_build_video_with_source(void **state)` |
| `test_build_video_without_src_ignored` | function | `tests/test_page_view.c:7426` | `static void test_build_video_without_src_ignored(void **state)` |
| `test_build_zero_padding_is_not_a_box` | function | `tests/test_page_view.c:4232` | `static void test_build_zero_padding_is_not_a_box(void **state)` |
| `test_build_zero_width_is_a_width` | function | `tests/test_page_view.c:1006` | `static void test_build_zero_width_is_a_width(void **state)` |
| `test_build_zero_width_takes_min_width` | function | `tests/test_page_view.c:1165` | `static void test_build_zero_width_takes_min_width(void **state)` |
| `test_button_content_flows` | function | `tests/test_page_view.c:5037` | `static void test_button_content_flows(void **state)` |
| `test_button_icon_invents_no_label` | function | `tests/test_page_view.c:4866` | `static void test_button_icon_invents_no_label(void **state)` |
| `test_button_submit_proxy` | function | `tests/test_page_view.c:5051` | `static void test_button_submit_proxy(void **state)` |
| `test_button_ua_face_loses_to_author` | function | `tests/test_page_view.c:5076` | `static void test_button_ua_face_loses_to_author(void **state)` |
| `test_checked_boolean_attribute_is_detected` | function | `tests/test_page_view.c:5462` | `static void test_checked_boolean_attribute_is_detected(void **state)` |
| `test_collect_css_drops_identical_earlier_style` | function | `tests/test_page_view.c:6434` | `static void test_collect_css_drops_identical_earlier_style(void **state)` |
| `test_color_scheme_dark` | function | `tests/test_page_view.c:6179` | `static void test_color_scheme_dark(void **state)` |
| `test_container_defaults` | function | `tests/test_page_view.c:3863` | `static void test_container_defaults(void **state)` |
| `test_control_text_style` | function | `tests/test_page_view.c:5003` | `static void test_control_text_style(void **state)` |
| `test_counters_mediawiki_counter_set_sections` | function | `tests/test_page_view.c:5519` | `static void test_counters_mediawiki_counter_set_sections(void **state)` |
| `test_decoration_stops_at_atoms` | function | `tests/test_page_view.c:4956` | `static void test_decoration_stops_at_atoms(void **state)` |
| `test_empty_oof_button_keeps_blanks_collapsed` | function | `tests/test_page_view.c:4163` | `static void test_empty_oof_button_keeps_blanks_collapsed(void **state)` |
| `test_flex_item_inline_is_blockified` | function | `tests/test_page_view.c:5386` | `static void test_flex_item_inline_is_blockified(void **state)` |
| `test_float_inner_blocks_keep_breaks` | function | `tests/test_page_view.c:5213` | `static void test_float_inner_blocks_keep_breaks(void **state)` |
| `test_float_pct_width_resolves_once` | function | `tests/test_page_view.c:5588` | `static void test_float_pct_width_resolves_once(void **state)` |
| `test_free_null_and_double` | function | `tests/test_page_view.c:222` | `static void test_free_null_and_double(void **state)` |
| `test_gradient_text_runs` | function | `tests/test_page_view.c:1821` | `static void test_gradient_text_runs(void **state)` |
| `test_grid_line_placement_nested_container_item` | function | `tests/test_page_view.c:5278` | `static void test_grid_line_placement_nested_container_item(void **state)` |
| `test_grid_line_placement_plain_item` | function | `tests/test_page_view.c:5253` | `static void test_grid_line_placement_plain_item(void **state)` |
| `test_hidden_attribute_is_display_none` | function | `tests/test_page_view.c:5230` | `static void test_hidden_attribute_is_display_none(void **state)` |
| `test_hidden_controls_and_empty_button` | function | `tests/test_page_view.c:4134` | `static void test_hidden_controls_and_empty_button(void **state)` |
| `test_hidden_input_keeps_block_break` | function | `tests/test_page_view.c:4816` | `static void test_hidden_input_keeps_block_break(void **state)` |
| `test_inline_block_before_text_rides_run_only` | function | `tests/test_page_view.c:5797` | `static void test_inline_block_before_text_rides_run_only(void **state)` |
| `test_inline_level_tag_list_stays_in_line` | function | `tests/test_page_view.c:6828` | `static void test_inline_level_tag_list_stays_in_line(void **state)` |
| `test_inline_pseudo_flows_in_its_line` | function | `tests/test_page_view.c:5972` | `static void test_inline_pseudo_flows_in_its_line(void **state)` |
| `test_input_button_label_from_value_attribute` | function | `tests/test_page_view.c:4895` | `static void test_input_button_label_from_value_attribute(void **state)` |
| `test_link_color_inherit` | function | `tests/test_page_view.c:5432` | `static void test_link_color_inherit(void **state)` |
| `test_lone_table_cell_stays_in_its_flex_item` | function | `tests/test_page_view.c:7600` | `static void test_lone_table_cell_stays_in_its_flex_item(void **state)` |
| `test_marker_only_for_list_item_display` | function | `tests/test_page_view.c:6856` | `static void test_marker_only_for_list_item_display(void **state)` |
| `test_mask_reaches_the_box` | function | `tests/test_page_view.c:5730` | `static void test_mask_reaches_the_box(void **state)` |
| `test_named_area_of_a_nested_container` | function | `tests/test_page_view.c:3263` | `static void test_named_area_of_a_nested_container(void **state)` |
| `test_new_is_empty` | function | `tests/test_page_view.c:98` | `static void test_new_is_empty(void **state)` |
| `test_oof_before_text_not_left_on_host_box` | function | `tests/test_page_view.c:5771` | `static void test_oof_before_text_not_left_on_host_box(void **state)` |
| `test_oof_region_blocks_break` | function | `tests/test_page_view.c:1218` | `static void test_oof_region_blocks_break(void **state)` |
| `test_pct_padding_generates_box` | function | `tests/test_page_view.c:5446` | `static void test_pct_padding_generates_box(void **state)` |
| `test_phrasing_ua_faces` | function | `tests/test_page_view.c:5098` | `static void test_phrasing_ua_faces(void **state)` |
| `test_pseudo_after_on_element_with_children` | function | `tests/test_page_view.c:6971` | `static void test_pseudo_after_on_element_with_children(void **state)` |
| `test_pseudo_after_on_whitespace_only_fires_once` | function | `tests/test_page_view.c:7050` | `static void test_pseudo_after_on_whitespace_only_fires_once(void **state)` |
| `test_pseudo_before_escape_end_to_end` | function | `tests/test_page_view.c:7036` | `static void test_pseudo_before_escape_end_to_end(void **state)` |
| `test_pseudo_before_fires_with_nested_text` | function | `tests/test_page_view.c:7079` | `static void test_pseudo_before_fires_with_nested_text(void **state)` |
| `test_pseudo_before_on_element_with_children` | function | `tests/test_page_view.c:6956` | `static void test_pseudo_before_on_element_with_children(void **state)` |
| `test_pseudo_before_on_empty` | function | `tests/test_page_view.c:6943` | `static void test_pseudo_before_on_empty(void **state)` |
| `test_pseudo_before_on_textless_subtree` | function | `tests/test_page_view.c:7020` | `static void test_pseudo_before_on_textless_subtree(void **state)` |
| `test_pseudo_both_before_and_after` | function | `tests/test_page_view.c:6986` | `static void test_pseudo_both_before_and_after(void **state)` |
| `test_pseudo_content_inherits_color` | function | `tests/test_page_view.c:6030` | `static void test_pseudo_content_inherits_color(void **state)` |
| `test_pseudo_display_none_generates_nothing` | function | `tests/test_page_view.c:5918` | `static void test_pseudo_display_none_generates_nothing(void **state)` |
| `test_pseudo_no_content_no_run` | function | `tests/test_page_view.c:7092` | `static void test_pseudo_no_content_no_run(void **state)` |
| `test_pseudo_of_an_element_only_host` | function | `tests/test_page_view.c:5934` | `static void test_pseudo_of_an_element_only_host(void **state)` |
| `test_pseudo_text_uses_its_own_font_family` | function | `tests/test_page_view.c:5876` | `static void test_pseudo_text_uses_its_own_font_family(void **state)` |
| `test_root_insets` | function | `tests/test_page_view.c:3052` | `static void test_root_insets(void **state)` |
| `test_row_padding_does_not_apply` | function | `tests/test_page_view.c:7634` | `static void test_row_padding_does_not_apply(void **state)` |
| `test_select_options_with_groups` | function | `tests/test_page_view.c:7676` | `static void test_select_options_with_groups(void **state)` |
| `test_set_color_model` | function | `tests/test_page_view.c:1745` | `static void test_set_color_model(void **state)` |
| `test_set_node_id_model` | function | `tests/test_page_view.c:7134` | `static void test_set_node_id_model(void **state)` |
| `test_set_text_style_model` | function | `tests/test_page_view.c:7189` | `static void test_set_text_style_model(void **state)` |
| `test_sized_inline_block_gets_box` | function | `tests/test_page_view.c:5825` | `static void test_sized_inline_block_gets_box(void **state)` |
| `test_style_media_gates` | function | `tests/test_page_view.c:1191` | `static void test_style_media_gates(void **state)` |
| `test_style_path_matches_uncached_chain` | function | `tests/test_page_view.c:6460` | `static void test_style_path_matches_uncached_chain(void **state)` |
| `test_svg_append_root_attrs` | function | `tests/test_page_view.c:3474` | `static void test_svg_append_root_attrs(void **state)` |
| `test_svg_without_viewbox_knows_its_used_size` | function | `tests/test_page_view.c:1378` | `static void test_svg_without_viewbox_knows_its_used_size(void **state)` |
| `test_table_cell_inside_a_td_is_not_of_the_outer_table` | function | `tests/test_page_view.c:7617` | `static void test_table_cell_inside_a_td_is_not_of_the_outer_table(void **state)` |
| `test_tag_emphasis_beats_inherited_weight` | function | `tests/test_page_view.c:4917` | `static void test_tag_emphasis_beats_inherited_weight(void **state)` |
| `test_text_fill_color_runs` | function | `tests/test_page_view.c:1853` | `static void test_text_fill_color_runs(void **state)` |
| `test_viewport_height_reaches_the_cascade` | function | `tests/test_page_view.c:7566` | `static void test_viewport_height_reaches_the_cascade(void **state)` |
| `unset` | function | `tests/test_page_view.c:1408` | `* unset (-1) so the render step derives it from the viewBox aspect. */ static void test_build_svg...` |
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
| `test_build_path_hostile_title_contained` | function | `tests/test_pdf_export.c:153` | `static void test_build_path_hostile_title_contained(void **state)` |
| `test_build_path_null_args` | function | `tests/test_pdf_export.c:176` | `static void test_build_path_null_args(void **state)` |

Next: [SYMBOLS_p32.md](SYMBOLS_p32.md)
