# Symbols (page 26 of 29)
Previous: [SYMBOLS_p25.md](SYMBOLS_p25.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `test_tree_order_and_stale_reply` | function | `tests/test_link_sheets.c:27` | `static void test_tree_order_and_stale_reply(void **state)` |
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
| `BOX` | macro | `tests/test_page_view.c:7051` | `#define BOX(t)` |
| `CSS_FONT_PCT` | macro | `tests/test_page_view.c:31` | `#define CSS_FONT_PCT` |
| `ancestor` | function | `tests/test_page_view.c:3251` | `* wrapper to its positioned ancestor (Reddit's Apple sign-in overlay). Read as the width (315 px)...` |
| `applies` | function | `tests/test_page_view.c:6209` | `* <style>: an extern rule applies (presentation and display:none alike);` |
| `box_of_run_with_bg` | function | `tests/test_page_view.c:5067` | `static const pv_box_def *box_of_run_with_bg(const pv_view *v, int bg)` |
| `break` | function | `tests/test_page_view.c:766` | `* block break (from entering <p>);` |
| `collect_elements` | function | `tests/test_page_view.c:5924` | `static void collect_elements(lxb_dom_node_t *n, lxb_dom_element_t **out, size_t *cnt, size_t cap)` |
| `count_empty_lines` | function | `tests/test_page_view.c:4770` | `static int count_empty_lines(const pv_view *v)` |
| `count_inputs` | function | `tests/test_page_view.c:4545` | `static size_t count_inputs(const pv_view *v, int type)` |
| `dropped` | function | `tests/test_page_view.c:432` | `* either flank is dropped (the inter-cell rule above stays). */ static void test_build_table_inli...` |
| `find_image` | function | `tests/test_page_view.c:60` | `static const pv_run *find_image(const pv_view *v, const char *src)` |
| `find_input` | function | `tests/test_page_view.c:4419` | `static const pv_run *find_input(const pv_view *v, const char *name)` |
| `find_link` | function | `tests/test_page_view.c:78` | `static const pv_run *find_link(const pv_view *v, const char *href)` |
| `find_sub` | function | `tests/test_page_view.c:51` | `static const pv_run *find_sub(const pv_view *v, const char *sub)` |
| `find_svg` | function | `tests/test_page_view.c:86` | `static const pv_run *find_svg(const pv_view *v)` |
| `find_text` | function | `tests/test_page_view.c:42` | `static const pv_run *find_text(const pv_view *v, const char *text)` |
| `find_video` | function | `tests/test_page_view.c:69` | `static const pv_run *find_video(const pv_view *v, const char *src)` |
| `float_id` | function | `tests/test_page_view.c:2184` | `* A run inside a float nested in another float reports the inner element as * float_id (unchanged) plus the outer...` |
| `form` | function | `tests/test_page_view.c:4485` | `* invisible PV_IN_SUBMIT_BOX proxy carries the form (spec/page_view.md). */ assert_non_null(find_text(v, "Log in"));` |
| `height` | function | `tests/test_page_view.c:6183` | `* real height (jkanime's donghuas/ovas panes are display:none, yet all their  * thumbnails flowed...` |
| `ids_probe` | struct | `tests/test_page_view.c:1934` | `` |
| `ids_probe_fn` | function | `tests/test_page_view.c:1935` | `static dom_node_id ids_probe_fn(void *ctx, const void *native)` |
| `it` | function | `tests/test_page_view.c:697` | `* the rest of the row share it (so an overflowing table degrades to one row per * line, not one blob). */...` |
| `line` | function | `tests/test_page_view.c:2653` | `* contiguous item run and dropped every cell onto its own line (Wikipedia's sister  * projects ta...` |
| `main` | function | `tests/test_page_view.c:7068` | `int main(void)` |
| `margin` | function | `tests/test_page_view.c:5197` | `* inline box of its own that carries the margin (CSS 2.1 12.1: the pseudo is a box whose  * style...` |
| `ordinal` | function | `tests/test_page_view.c:2486` | `* cont_item ordinal (they are one flex/grid item and must flow together in one * cell);` |
| `parse` | function | `tests/test_page_view.c:34` | `static hp_document *parse(const char *html)` |
| `reverted` | function | `tests/test_page_view.c:6169` | `* behavior of treating inline display:none as visible when JS is off * was reverted (commit 897f414 regression)...` |
| `run_with_text` | function | `tests/test_page_view.c:5137` | `static const pv_run *run_with_text(const pv_view *v, const char *text)` |
| `scales` | function | `tests/test_page_view.c:6085` | `* value the UA rule scales (tanda 19). */ static void test_build_heading_own_relative_size_replac...` |
| `short` | function | `tests/test_page_view.c:2370` | `* heading came out two thirds short (and its UA margin with it, once it had a box). */ static voi...` |
| `size` | function | `tests/test_page_view.c:835` | `* size (~100px) instead of the CSS 40px, blowing up flex rows (slashdot socials). */ static void ...` |
| `styled` | function | `tests/test_page_view.c:851` | `static pv_view *styled(hp_document *doc, const char *css)` |
| `table` | function | `tests/test_page_view.c:6990` | `* table (the cache replays the root matcher), and must equal the uncached build. */ static void t...` |
| `test_after_box_on_empty_element` | function | `tests/test_page_view.c:5580` | `static void test_after_box_on_empty_element(void **state)` |
| `test_after_content_stays_in_flex_item` | function | `tests/test_page_view.c:5557` | `static void test_after_content_stays_in_flex_item(void **state)` |
| `test_append_copies_fields` | function | `tests/test_page_view.c:105` | `static void test_append_copies_fields(void **state)` |
| `test_append_image_copies_fields` | function | `tests/test_page_view.c:132` | `static void test_append_image_copies_fields(void **state)` |
| `test_append_image_null_args` | function | `tests/test_page_view.c:148` | `static void test_append_image_null_args(void **state)` |
| `test_append_null_args` | function | `tests/test_page_view.c:212` | `static void test_append_null_args(void **state)` |
| `test_append_transcodes_cp1252_quotes` | function | `tests/test_page_view.c:184` | `static void test_append_transcodes_cp1252_quotes(void **state)` |
| `test_append_transcodes_latin1` | function | `tests/test_page_view.c:163` | `static void test_append_transcodes_latin1(void **state)` |
| `test_append_transcodes_word` | function | `tests/test_page_view.c:173` | `static void test_append_transcodes_word(void **state)` |
| `test_append_undefined_cp1252_is_qmark` | function | `tests/test_page_view.c:194` | `static void test_append_undefined_cp1252_is_qmark(void **state)` |
| `test_append_valid_utf8_passthrough` | function | `tests/test_page_view.c:204` | `static void test_append_valid_utf8_passthrough(void **state)` |
| `test_append_video_copies_fields` | function | `tests/test_page_view.c:6778` | `static void test_append_video_copies_fields(void **state)` |
| `test_append_video_no_poster` | function | `tests/test_page_view.c:6797` | `static void test_append_video_no_poster(void **state)` |
| `test_append_video_null_args` | function | `tests/test_page_view.c:6813` | `static void test_append_video_null_args(void **state)` |
| `test_author_list_padding_replaces_ua_indent` | function | `tests/test_page_view.c:6242` | `static void test_author_list_padding_replaces_ua_indent(void **state)` |
| `test_before_box_before_text` | function | `tests/test_page_view.c:5445` | `static void test_before_box_before_text(void **state)` |
| `test_before_box_on_empty_element` | function | `tests/test_page_view.c:5299` | `static void test_before_box_on_empty_element(void **state)` |
| `test_before_box_on_host_with_only_element_children` | function | `tests/test_page_view.c:5318` | `static void test_before_box_on_host_with_only_element_children(void **state)` |
| `test_before_rides_float_and_container` | function | `tests/test_page_view.c:6267` | `static void test_before_rides_float_and_container(void **state)` |
| `test_block_inside_inline_block_in_line` | function | `tests/test_page_view.c:6365` | `static void test_block_inside_inline_block_in_line(void **state)` |
| `test_body_background_propagates_to_canvas` | function | `tests/test_page_view.c:5337` | `static void test_body_background_propagates_to_canvas(void **state)` |
| `test_body_overflow_goes_to_viewport` | function | `tests/test_page_view.c:4632` | `static void test_body_overflow_goes_to_viewport(void **state)` |
| `test_box_defaults_and_setter` | function | `tests/test_page_view.c:3635` | `static void test_box_defaults_and_setter(void **state)` |
| `test_box_min_width_zero_is_declared` | function | `tests/test_page_view.c:5018` | `static void test_box_min_width_zero_is_declared(void **state)` |
| `test_br_continuation_flag` | function | `tests/test_page_view.c:4813` | `static void test_br_continuation_flag(void **state)` |
| `test_br_opening_line_is_empty_line` | function | `tests/test_page_view.c:4782` | `static void test_br_opening_line_is_empty_line(void **state)` |
| `test_build_abs_child_is_not_a_flex_item` | function | `tests/test_page_view.c:3387` | `static void test_build_abs_child_is_not_a_flex_item(void **state)` |
| `test_build_absolute_inside_float_escapes` | function | `tests/test_page_view.c:2333` | `static void test_build_absolute_inside_float_escapes(void **state)` |
| `test_build_anon_inline_block_row_wraps` | function | `tests/test_page_view.c:2005` | `static void test_build_anon_inline_block_row_wraps(void **state)` |
| `test_build_anon_row_word_space_gap` | function | `tests/test_page_view.c:1967` | `static void test_build_anon_row_word_space_gap(void **state)` |
| `test_build_audio_as_video_kind` | function | `tests/test_page_view.c:6907` | `static void test_build_audio_as_video_kind(void **state)` |
| `test_build_author_color` | function | `tests/test_page_view.c:1719` | `static void test_build_author_color(void **state)` |
| `test_build_bgcolor_attr_fallback` | function | `tests/test_page_view.c:645` | `static void test_build_bgcolor_attr_fallback(void **state)` |
| `test_build_block_break_between_paragraphs` | function | `tests/test_page_view.c:734` | `static void test_build_block_break_between_paragraphs(void **state)` |
| `test_build_border_none_has_no_width` | function | `tests/test_page_view.c:968` | `static void test_build_border_none_has_no_width(void **state)` |
| `test_build_box_leaf_inline` | function | `tests/test_page_view.c:3600` | `static void test_build_box_leaf_inline(void **state)` |
| `test_build_box_tree_empty_no_box` | function | `tests/test_page_view.c:4407` | `static void test_build_box_tree_empty_no_box(void **state)` |
| `test_build_box_tree_textless_wrapper` | function | `tests/test_page_view.c:4276` | `static void test_build_box_tree_textless_wrapper(void **state)` |
| `test_build_boxdeco_border_padding` | function | `tests/test_page_view.c:3787` | `static void test_build_boxdeco_border_padding(void **state)` |
| `test_build_boxdeco_defaults_no_box` | function | `tests/test_page_view.c:4182` | `static void test_build_boxdeco_defaults_no_box(void **state)` |
| `test_build_boxdeco_dims_alone_trigger_box` | function | `tests/test_page_view.c:4077` | `static void test_build_boxdeco_dims_alone_trigger_box(void **state)` |
| `test_build_boxdeco_fit_content_height_is_auto` | function | `tests/test_page_view.c:3747` | `static void test_build_boxdeco_fit_content_height_is_auto(void **state)` |
| `test_build_boxdeco_h_margin_alone_creates_box` | function | `tests/test_page_view.c:3666` | `static void test_build_boxdeco_h_margin_alone_creates_box(void **state)` |
| `test_build_boxdeco_h_margin_zero_auto_no_box` | function | `tests/test_page_view.c:3686` | `static void test_build_boxdeco_h_margin_zero_auto_no_box(void **state)` |
| `test_build_boxdeco_min_content_height_is_auto` | function | `tests/test_page_view.c:3769` | `static void test_build_boxdeco_min_content_height_is_auto(void **state)` |
| `test_build_boxdeco_shadow_outline` | function | `tests/test_page_view.c:3975` | `static void test_build_boxdeco_shadow_outline(void **state)` |
| `test_build_boxdeco_shared_id_within_block` | function | `tests/test_page_view.c:4214` | `static void test_build_boxdeco_shared_id_within_block(void **state)` |
| `test_build_boxdeco_sibling_blocks_distinct_ids` | function | `tests/test_page_view.c:4196` | `static void test_build_boxdeco_sibling_blocks_distinct_ids(void **state)` |
| `test_build_boxdeco_visibility_overflow_cursor` | function | `tests/test_page_view.c:3998` | `static void test_build_boxdeco_visibility_overflow_cursor(void **state)` |
| `test_build_boxdef_carries_node_id` | function | `tests/test_page_view.c:3710` | `static void test_build_boxdef_carries_node_id(void **state)` |
| `test_build_caret_color_inherited` | function | `tests/test_page_view.c:6754` | `static void test_build_caret_color_inherited(void **state)` |
| `test_build_closed_dialog_hidden` | function | `tests/test_page_view.c:2605` | `static void test_build_closed_dialog_hidden(void **state)` |
| `test_build_combinator_selectors` | function | `tests/test_page_view.c:1851` | `static void test_build_combinator_selectors(void **state)` |
| `test_build_component_custom_props` | function | `tests/test_page_view.c:6118` | `static void test_build_component_custom_props(void **state)` |
| `test_build_cont_item_identity` | function | `tests/test_page_view.c:2488` | `static void test_build_cont_item_identity(void **state)` |
| `test_build_container_registry_holds_a_real_page` | function | `tests/test_page_view.c:3101` | `static void test_build_container_registry_holds_a_real_page(void **state)` |
| `test_build_content_visibility_hidden_folds` | function | `tests/test_page_view.c:6709` | `static void test_build_content_visibility_hidden_folds(void **state)` |
| `test_build_control_without_form` | function | `tests/test_page_view.c:5653` | `static void test_build_control_without_form(void **state)` |
| `test_build_css_bold_and_inline_wins` | function | `tests/test_page_view.c:6062` | `static void test_build_css_bold_and_inline_wins(void **state)` |
| `test_build_cursor_alone_triggers_box` | function | `tests/test_page_view.c:4022` | `static void test_build_cursor_alone_triggers_box(void **state)` |
| `test_build_display_inherit_contents` | function | `tests/test_page_view.c:2554` | `static void test_build_display_inherit_contents(void **state)` |
| `test_build_display_none_hidden` | function | `tests/test_page_view.c:6157` | `static void test_build_display_none_hidden(void **state)` |
| `test_build_empty_box_gets_run_and_box` | function | `tests/test_page_view.c:3861` | `static void test_build_empty_box_gets_run_and_box(void **state)` |
| `test_build_empty_document` | function | `tests/test_page_view.c:1683` | `static void test_build_empty_document(void **state)` |
| `test_build_empty_flex_grow_spacer` | function | `tests/test_page_view.c:1501` | `static void test_build_empty_flex_grow_spacer(void **state)` |
| `test_build_flex_anchor_is_its_own_block` | function | `tests/test_page_view.c:2394` | `static void test_build_flex_anchor_is_its_own_block(void **state)` |
| `test_build_flex_container` | function | `tests/test_page_view.c:1889` | `static void test_build_flex_container(void **state)` |
| `test_build_flex_container_from_sheet` | function | `tests/test_page_view.c:3488` | `static void test_build_flex_container_from_sheet(void **state)` |
| `test_build_flex_item_values` | function | `tests/test_page_view.c:2077` | `static void test_build_flex_item_values(void **state)` |
| `test_build_flex_whitespace_not_item` | function | `tests/test_page_view.c:2410` | `static void test_build_flex_whitespace_not_item(void **state)` |
| `test_build_flex_wrap_align_row_gap` | function | `tests/test_page_view.c:2036` | `static void test_build_flex_wrap_align_row_gap(void **state)` |
| `test_build_float_ignored_in_flex_item` | function | `tests/test_page_view.c:2966` | `static void test_build_float_ignored_in_flex_item(void **state)` |
| `test_build_float_outermost_founder` | function | `tests/test_page_view.c:2187` | `static void test_build_float_outermost_founder(void **state)` |
| `test_build_float_threading` | function | `tests/test_page_view.c:2141` | `static void test_build_float_threading(void **state)` |
| `test_build_float_widthless_stays_unset` | function | `tests/test_page_view.c:1445` | `static void test_build_float_widthless_stays_unset(void **state)` |
| `test_build_flow_table_row_is_one_block` | function | `tests/test_page_view.c:3935` | `static void test_build_flow_table_row_is_one_block(void **state)` |
| `test_build_font_family_one_property` | function | `tests/test_page_view.c:2582` | `static void test_build_font_family_one_property(void **state)` |
| `test_build_font_list_inherits` | function | `tests/test_page_view.c:3317` | `static void test_build_font_list_inherits(void **state)` |
| `test_build_fontface_hash` | function | `tests/test_page_view.c:2823` | `static void test_build_fontface_hash(void **state)` |
| `test_build_form_post_and_hidden` | function | `tests/test_page_view.c:4462` | `static void test_build_form_post_and_hidden(void **state)` |
| `test_build_frame_with_only_oof_content_keeps_box` | function | `tests/test_page_view.c:4304` | `static void test_build_frame_with_only_oof_content_keeps_box(void **state)` |
| `test_build_generic_mono_default_size` | function | `tests/test_page_view.c:1309` | `static void test_build_generic_mono_default_size(void **state)` |
| `test_build_grid_autofill_marker` | function | `tests/test_page_view.c:2803` | `static void test_build_grid_autofill_marker(void **state)` |
| `test_build_grid_columns_from_sheet` | function | `tests/test_page_view.c:3510` | `static void test_build_grid_columns_from_sheet(void **state)` |
| `test_build_grid_container` | function | `tests/test_page_view.c:2783` | `static void test_build_grid_container(void **state)` |
| `test_build_hbox_container_width_never_seeds_items` | function | `tests/test_page_view.c:2304` | `static void test_build_hbox_container_width_never_seeds_items(void **state)` |
| `test_build_hbox_margin_above_container_merges` | function | `tests/test_page_view.c:2284` | `static void test_build_hbox_margin_above_container_merges(void **state)` |
| `test_build_heading_level` | function | `tests/test_page_view.c:251` | `static void test_build_heading_level(void **state)` |
| `test_build_holds_floats_flag` | function | `tests/test_page_view.c:1210` | `static void test_build_holds_floats_flag(void **state)` |
| `test_build_iframe_display_none_hidden` | function | `tests/test_page_view.c:6974` | `static void test_build_iframe_display_none_hidden(void **state)` |
| `test_build_iframe_emits_navigable_link` | function | `tests/test_page_view.c:6921` | `static void test_build_iframe_emits_navigable_link(void **state)` |
| `test_build_iframe_without_src_ignored` | function | `tests/test_page_view.c:6961` | `static void test_build_iframe_without_src_ignored(void **state)` |
| `test_build_image_auto_size_keeps_attr` | function | `tests/test_page_view.c:1481` | `static void test_build_image_auto_size_keeps_attr(void **state)` |
| `test_build_image_css_size_overrides_attr` | function | `tests/test_page_view.c:1464` | `static void test_build_image_css_size_overrides_attr(void **state)` |
| `test_build_image_in_skipped_subtree_ignored` | function | `tests/test_page_view.c:1519` | `static void test_build_image_in_skipped_subtree_ignored(void **state)` |
| `test_build_image_no_src_and_no_srcset_ignored` | function | `tests/test_page_view.c:1668` | `static void test_build_image_no_src_and_no_srcset_ignored(void **state)` |
| `test_build_image_plain_src_wins_over_srcset` | function | `tests/test_page_view.c:1625` | `static void test_build_image_plain_src_wins_over_srcset(void **state)` |
| `test_build_image_px_and_tracking_dims` | function | `tests/test_page_view.c:810` | `static void test_build_image_px_and_tracking_dims(void **state)` |
| `test_build_image_rendering_inherited` | function | `tests/test_page_view.c:6735` | `static void test_build_image_rendering_inherited(void **state)` |
| `test_build_image_srcset_data_url_not_truncated_at_comma` | function | `tests/test_page_view.c:1653` | `static void test_build_image_srcset_data_url_not_truncated_at_comma(void **state)` |
| `test_build_image_srcset_fallback_when_no_src` | function | `tests/test_page_view.c:1609` | `static void test_build_image_srcset_fallback_when_no_src(void **state)` |
| `test_build_image_srcset_single_no_descriptor` | function | `tests/test_page_view.c:1640` | `static void test_build_image_srcset_single_no_descriptor(void **state)` |
| `test_build_image_unknown_dims` | function | `tests/test_page_view.c:795` | `static void test_build_image_unknown_dims(void **state)` |
| `test_build_image_with_dims` | function | `tests/test_page_view.c:778` | `static void test_build_image_with_dims(void **state)` |
| `test_build_image_without_src_dims_emit_broken` | function | `tests/test_page_view.c:1592` | `static void test_build_image_without_src_dims_emit_broken(void **state)` |
| `test_build_image_without_src_ignored` | function | `tests/test_page_view.c:1561` | `static void test_build_image_without_src_ignored(void **state)` |
| `test_build_img_css_auto_beats_attributes` | function | `tests/test_page_view.c:1263` | `static void test_build_img_css_auto_beats_attributes(void **state)` |
| `test_build_img_loading_lazy_is_recorded` | function | `tests/test_page_view.c:2919` | `static void test_build_img_loading_lazy_is_recorded(void **state)` |
| `test_build_inline_block_row_alignment` | function | `tests/test_page_view.c:2895` | `static void test_build_inline_block_row_alignment(void **state)` |
| `test_build_inline_block_row_ignores_oof_child` | function | `tests/test_page_view.c:3041` | `static void test_build_inline_block_row_ignores_oof_child(void **state)` |
| `test_build_inline_emphasis` | function | `tests/test_page_view.c:268` | `static void test_build_inline_emphasis(void **state)` |
| `test_build_inline_flex_is_inline_level` | function | `tests/test_page_view.c:3065` | `static void test_build_inline_flex_is_inline_level(void **state)` |
| `test_build_inline_link_no_break_within_paragraph` | function | `tests/test_page_view.c:760` | `static void test_build_inline_link_no_break_within_paragraph(void **state)` |
| `test_build_inline_text_shifts` | function | `tests/test_page_view.c:924` | `static void test_build_inline_text_shifts(void **state)` |
| `test_build_inline_whitespace_kept` | function | `tests/test_page_view.c:2466` | `static void test_build_inline_whitespace_kept(void **state)` |
| `test_build_input_bare_chrome` | function | `tests/test_page_view.c:2944` | `static void test_build_input_bare_chrome(void **state)` |
| `test_build_input_keeps_ua_field_background` | function | `tests/test_page_view.c:2986` | `static void test_build_input_keeps_ua_field_background(void **state)` |
| `test_build_input_own_box_and_placeholder` | function | `tests/test_page_view.c:3011` | `static void test_build_input_own_box_and_placeholder(void **state)` |
| `test_build_intrinsic_width_flag` | function | `tests/test_page_view.c:3155` | `static void test_build_intrinsic_width_flag(void **state)` |
| `test_build_line_height_normal_stops_inheritance` | function | `tests/test_page_view.c:950` | `static void test_build_line_height_normal_stops_inheritance(void **state)` |
| `test_build_link_with_href` | function | `tests/test_page_view.c:715` | `static void test_build_link_with_href(void **state)` |
| `test_build_live_iframe_is_a_sized_replaced_run` | function | `tests/test_page_view.c:6941` | `static void test_build_live_iframe_is_a_sized_replaced_run(void **state)` |
| `test_build_live_uses_resolver_ids` | function | `tests/test_page_view.c:1944` | `static void test_build_live_uses_resolver_ids(void **state)` |
| `test_build_lone_float_container_is_row_item` | function | `tests/test_page_view.c:3127` | `static void test_build_lone_float_container_is_row_item(void **state)` |
| `test_build_lone_rich_table_cell_once` | function | `tests/test_page_view.c:3283` | `static void test_build_lone_rich_table_cell_once(void **state)` |
| `test_build_long_class_attribute_keeps_classes` | function | `tests/test_page_view.c:2848` | `static void test_build_long_class_attribute_keeps_classes(void **state)` |
| `test_build_nested_table_not_flattened` | function | `tests/test_page_view.c:666` | `static void test_build_nested_table_not_flattened(void **state)` |
| `test_build_node_id_matches_dom_index` | function | `tests/test_page_view.c:6620` | `static void test_build_node_id_matches_dom_index(void **state)` |
| `test_build_noscript_hidden_when_js_on` | function | `tests/test_page_view.c:1548` | `static void test_build_noscript_hidden_when_js_on(void **state)` |
| `test_build_noscript_shown_when_js_off` | function | `tests/test_page_view.c:1535` | `static void test_build_noscript_shown_when_js_off(void **state)` |
| `test_build_null_args` | function | `tests/test_page_view.c:229` | `static void test_build_null_args(void **state)` |
| `test_build_of_type_on_sibling` | function | `tests/test_page_view.c:5791` | `static void test_build_of_type_on_sibling(void **state)` |
| `test_build_oof_flag_badges_idiom` | function | `tests/test_page_view.c:3468` | `static void test_build_oof_flag_badges_idiom(void **state)` |
| `test_build_oof_flag_via_cascade` | function | `tests/test_page_view.c:3444` | `static void test_build_oof_flag_via_cascade(void **state)` |
| `test_build_oof_image_carries_block_id` | function | `tests/test_page_view.c:2219` | `static void test_build_oof_image_carries_block_id(void **state)` |
| `test_build_ordered_and_nested_list` | function | `tests/test_page_view.c:327` | `static void test_build_ordered_and_nested_list(void **state)` |
| `test_build_pct_height_under_definite_auto_parent` | function | `tests/test_page_view.c:4369` | `static void test_build_pct_height_under_definite_auto_parent(void **state)` |
| `test_build_plain_text` | function | `tests/test_page_view.c:238` | `static void test_build_plain_text(void **state)` |
| `test_build_pointer_events_on_box` | function | `tests/test_page_view.c:6690` | `static void test_build_pointer_events_on_box(void **state)` |
| `test_build_pre_inherited_by_child_blocks` | function | `tests/test_page_view.c:1077` | `static void test_build_pre_inherited_by_child_blocks(void **state)` |
| `test_build_pre_trailing_newline_breaks` | function | `tests/test_page_view.c:1055` | `static void test_build_pre_trailing_newline_breaks(void **state)` |
| `test_build_pseudo_classes_and_siblings` | function | `tests/test_page_view.c:5725` | `static void test_build_pseudo_classes_and_siblings(void **state)` |
| `test_build_reader_skips_boilerplate` | function | `tests/test_page_view.c:6576` | `static void test_build_reader_skips_boilerplate(void **state)` |
| `test_build_replaced_vertical_align` | function | `tests/test_page_view.c:885` | `static void test_build_replaced_vertical_align(void **state)` |
| `test_build_root_element_style_inherits` | function | `tests/test_page_view.c:3349` | `static void test_build_root_element_style_inherits(void **state)` |
| `test_build_root_font_size_is_overridable` | function | `tests/test_page_view.c:3367` | `static void test_build_root_font_size_is_overridable(void **state)` |
| `test_build_search_form_get` | function | `tests/test_page_view.c:4429` | `static void test_build_search_form_get(void **state)` |
| `test_build_select_defaults_to_first_option` | function | `tests/test_page_view.c:5636` | `static void test_build_select_defaults_to_first_option(void **state)` |
| `test_build_select_shows_selected_option` | function | `tests/test_page_view.c:5597` | `static void test_build_select_shows_selected_option(void **state)` |
| `test_build_skips_script_and_style` | function | `tests/test_page_view.c:746` | `static void test_build_skips_script_and_style(void **state)` |
| `test_build_sourceless_video_keeps_its_box` | function | `tests/test_page_view.c:4328` | `static void test_build_sourceless_video_keeps_its_box(void **state)` |
| `test_build_space_after_leading_float_img_dropped` | function | `tests/test_page_view.c:1105` | `static void test_build_space_after_leading_float_img_dropped(void **state)` |
| `test_build_style_cache_distinct_siblings` | function | `tests/test_page_view.c:5880` | `static void test_build_style_cache_distinct_siblings(void **state)` |
| `test_build_styled_external_css` | function | `tests/test_page_view.c:6213` | `static void test_build_styled_external_css(void **state)` |
| `test_build_svg_css_stroke_inherited` | function | `tests/test_page_view.c:3229` | `static void test_build_svg_css_stroke_inherited(void **state)` |
| `test_build_svg_descendant_css_paint` | function | `tests/test_page_view.c:3197` | `static void test_build_svg_descendant_css_paint(void **state)` |
| `test_build_svg_fills_border_box_ancestor` | function | `tests/test_page_view.c:1380` | `static void test_build_svg_fills_border_box_ancestor(void **state)` |
| `test_build_svg_no_ancestor_width_unset` | function | `tests/test_page_view.c:1400` | `static void test_build_svg_no_ancestor_width_unset(void **state)` |
| `test_build_svg_own_box` | function | `tests/test_page_view.c:860` | `static void test_build_svg_own_box(void **state)` |
| `test_build_svg_percent_width` | function | `tests/test_page_view.c:1005` | `static void test_build_svg_percent_width(void **state)` |
| `test_build_table_cell_author_styles` | function | `tests/test_page_view.c:5820` | `static void test_build_table_cell_author_styles(void **state)` |
| `test_build_table_cellless_display_table_is_not_nested` | function | `tests/test_page_view.c:2711` | `static void test_build_table_cellless_display_table_is_not_nested(void **state)` |
| `test_build_table_colspan_rowspan` | function | `tests/test_page_view.c:2737` | `static void test_build_table_colspan_rowspan(void **state)` |
| `test_build_table_flattens_cell` | function | `tests/test_page_view.c:458` | `static void test_build_table_flattens_cell(void **state)` |
| `test_build_table_grid` | function | `tests/test_page_view.c:350` | `static void test_build_table_grid(void **state)` |
| `test_build_table_intercell_whitespace_dropped` | function | `tests/test_page_view.c:390` | `static void test_build_table_intercell_whitespace_dropped(void **state)` |
| `test_build_text_align_and_font_size` | function | `tests/test_page_view.c:5992` | `static void test_build_text_align_and_font_size(void **state)` |
| `test_build_text_balance_inherits` | function | `tests/test_page_view.c:3302` | `static void test_build_text_balance_inherits(void **state)` |
| `test_build_text_decoration` | function | `tests/test_page_view.c:6039` | `static void test_build_text_decoration(void **state)` |
| `test_build_text_overflow_and_word_break` | function | `tests/test_page_view.c:4122` | `static void test_build_text_overflow_and_word_break(void **state)` |
| `test_build_textarea_value` | function | `tests/test_page_view.c:4526` | `static void test_build_textarea_value(void **state)` |
| `test_build_two_forms_distinct_groups` | function | `tests/test_page_view.c:5666` | `static void test_build_two_forms_distinct_groups(void **state)` |
| `test_build_ua_mono_and_italic_tags` | function | `tests/test_page_view.c:1024` | `static void test_build_ua_mono_and_italic_tags(void **state)` |
| `test_build_unordered_list` | function | `tests/test_page_view.c:309` | `static void test_build_unordered_list(void **state)` |
| `test_build_valign_stays_off_layout_items` | function | `tests/test_page_view.c:903` | `static void test_build_valign_stays_off_layout_items(void **state)` |
| `test_build_video_fallback_suppressed` | function | `tests/test_page_view.c:6881` | `static void test_build_video_fallback_suppressed(void **state)` |
| `test_build_video_source_type_preference` | function | `tests/test_page_view.c:6863` | `static void test_build_video_source_type_preference(void **state)` |
| `test_build_video_uses_source_child` | function | `tests/test_page_view.c:6843` | `static void test_build_video_uses_source_child(void **state)` |
| `test_build_video_with_source` | function | `tests/test_page_view.c:6823` | `static void test_build_video_with_source(void **state)` |
| `test_build_video_without_src_ignored` | function | `tests/test_page_view.c:6896` | `static void test_build_video_without_src_ignored(void **state)` |
| `test_build_zero_padding_is_not_a_box` | function | `tests/test_page_view.c:3918` | `static void test_build_zero_padding_is_not_a_box(void **state)` |
| `test_build_zero_width_is_a_width` | function | `tests/test_page_view.c:985` | `static void test_build_zero_width_is_a_width(void **state)` |
| `test_build_zero_width_takes_min_width` | function | `tests/test_page_view.c:1143` | `static void test_build_zero_width_takes_min_width(void **state)` |
| `test_button_content_flows` | function | `tests/test_page_view.c:4689` | `static void test_button_content_flows(void **state)` |
| `test_button_icon_invents_no_label` | function | `tests/test_page_view.c:4552` | `static void test_button_icon_invents_no_label(void **state)` |
| `test_button_submit_proxy` | function | `tests/test_page_view.c:4703` | `static void test_button_submit_proxy(void **state)` |
| `test_button_ua_face_loses_to_author` | function | `tests/test_page_view.c:4728` | `static void test_button_ua_face_loses_to_author(void **state)` |
| `test_checked_boolean_attribute_is_detected` | function | `tests/test_page_view.c:5114` | `static void test_checked_boolean_attribute_is_detected(void **state)` |
| `test_collect_css_drops_identical_earlier_style` | function | `tests/test_page_view.c:5906` | `static void test_collect_css_drops_identical_earlier_style(void **state)` |
| `test_container_defaults` | function | `tests/test_page_view.c:3549` | `static void test_container_defaults(void **state)` |
| `test_control_text_style` | function | `tests/test_page_view.c:4655` | `static void test_control_text_style(void **state)` |
| `test_counters_mediawiki_counter_set_sections` | function | `tests/test_page_view.c:5171` | `static void test_counters_mediawiki_counter_set_sections(void **state)` |
| `test_decoration_stops_at_atoms` | function | `tests/test_page_view.c:4608` | `static void test_decoration_stops_at_atoms(void **state)` |
| `test_empty_oof_button_keeps_blanks_collapsed` | function | `tests/test_page_view.c:3849` | `static void test_empty_oof_button_keeps_blanks_collapsed(void **state)` |
| `test_flex_item_inline_is_blockified` | function | `tests/test_page_view.c:5038` | `static void test_flex_item_inline_is_blockified(void **state)` |
| `test_float_inner_blocks_keep_breaks` | function | `tests/test_page_view.c:4865` | `static void test_float_inner_blocks_keep_breaks(void **state)` |
| `test_float_pct_width_resolves_once` | function | `tests/test_page_view.c:5240` | `static void test_float_pct_width_resolves_once(void **state)` |
| `test_free_null_and_double` | function | `tests/test_page_view.c:220` | `static void test_free_null_and_double(void **state)` |
| `test_gradient_text_runs` | function | `tests/test_page_view.c:1773` | `static void test_gradient_text_runs(void **state)` |
| `test_grid_line_placement_nested_container_item` | function | `tests/test_page_view.c:4930` | `static void test_grid_line_placement_nested_container_item(void **state)` |
| `test_grid_line_placement_plain_item` | function | `tests/test_page_view.c:4905` | `static void test_grid_line_placement_plain_item(void **state)` |
| `test_hidden_attribute_is_display_none` | function | `tests/test_page_view.c:4882` | `static void test_hidden_attribute_is_display_none(void **state)` |
| `test_hidden_controls_and_empty_button` | function | `tests/test_page_view.c:3820` | `static void test_hidden_controls_and_empty_button(void **state)` |
| `test_hidden_input_keeps_block_break` | function | `tests/test_page_view.c:4502` | `static void test_hidden_input_keeps_block_break(void **state)` |
| `test_inline_level_tag_list_stays_in_line` | function | `tests/test_page_view.c:6298` | `static void test_inline_level_tag_list_stays_in_line(void **state)` |
| `test_inline_pseudo_flows_in_its_line` | function | `tests/test_page_view.c:5479` | `static void test_inline_pseudo_flows_in_its_line(void **state)` |
| `test_link_color_inherit` | function | `tests/test_page_view.c:5084` | `static void test_link_color_inherit(void **state)` |
| `test_marker_only_for_list_item_display` | function | `tests/test_page_view.c:6326` | `static void test_marker_only_for_list_item_display(void **state)` |
| `test_mask_reaches_the_box` | function | `tests/test_page_view.c:5382` | `static void test_mask_reaches_the_box(void **state)` |
| `test_new_is_empty` | function | `tests/test_page_view.c:96` | `static void test_new_is_empty(void **state)` |
| `test_oof_before_text_not_left_on_host_box` | function | `tests/test_page_view.c:5423` | `static void test_oof_before_text_not_left_on_host_box(void **state)` |
| `test_oof_region_blocks_break` | function | `tests/test_page_view.c:1196` | `static void test_oof_region_blocks_break(void **state)` |
| `test_pct_padding_generates_box` | function | `tests/test_page_view.c:5098` | `static void test_pct_padding_generates_box(void **state)` |
| `test_phrasing_ua_faces` | function | `tests/test_page_view.c:4750` | `static void test_phrasing_ua_faces(void **state)` |
| `test_pseudo_after_on_element_with_children` | function | `tests/test_page_view.c:6441` | `static void test_pseudo_after_on_element_with_children(void **state)` |
| `test_pseudo_after_on_whitespace_only_fires_once` | function | `tests/test_page_view.c:6520` | `static void test_pseudo_after_on_whitespace_only_fires_once(void **state)` |
| `test_pseudo_before_escape_end_to_end` | function | `tests/test_page_view.c:6506` | `static void test_pseudo_before_escape_end_to_end(void **state)` |
| `test_pseudo_before_fires_with_nested_text` | function | `tests/test_page_view.c:6549` | `static void test_pseudo_before_fires_with_nested_text(void **state)` |
| `test_pseudo_before_on_element_with_children` | function | `tests/test_page_view.c:6426` | `static void test_pseudo_before_on_element_with_children(void **state)` |
| `test_pseudo_before_on_empty` | function | `tests/test_page_view.c:6413` | `static void test_pseudo_before_on_empty(void **state)` |
| `test_pseudo_before_on_textless_subtree` | function | `tests/test_page_view.c:6490` | `static void test_pseudo_before_on_textless_subtree(void **state)` |
| `test_pseudo_both_before_and_after` | function | `tests/test_page_view.c:6456` | `static void test_pseudo_both_before_and_after(void **state)` |
| `test_pseudo_content_inherits_color` | function | `tests/test_page_view.c:5537` | `static void test_pseudo_content_inherits_color(void **state)` |
| `test_pseudo_display_none_generates_nothing` | function | `tests/test_page_view.c:5461` | `static void test_pseudo_display_none_generates_nothing(void **state)` |
| `test_pseudo_no_content_no_run` | function | `tests/test_page_view.c:6562` | `static void test_pseudo_no_content_no_run(void **state)` |
| `test_root_insets` | function | `tests/test_page_view.c:2875` | `static void test_root_insets(void **state)` |
| `test_set_color_model` | function | `tests/test_page_view.c:1697` | `static void test_set_color_model(void **state)` |
| `test_set_node_id_model` | function | `tests/test_page_view.c:6604` | `static void test_set_node_id_model(void **state)` |
| `test_set_text_style_model` | function | `tests/test_page_view.c:6659` | `static void test_set_text_style_model(void **state)` |
| `test_style_media_gates` | function | `tests/test_page_view.c:1169` | `static void test_style_media_gates(void **state)` |
| `test_style_path_matches_uncached_chain` | function | `tests/test_page_view.c:5932` | `static void test_style_path_matches_uncached_chain(void **state)` |
| `test_svg_append_root_attrs` | function | `tests/test_page_view.c:3176` | `static void test_svg_append_root_attrs(void **state)` |
| `test_tag_emphasis_beats_inherited_weight` | function | `tests/test_page_view.c:4569` | `static void test_tag_emphasis_beats_inherited_weight(void **state)` |
| `test_text_fill_color_runs` | function | `tests/test_page_view.c:1805` | `static void test_text_fill_color_runs(void **state)` |
| `test_viewport_height_reaches_the_cascade` | function | `tests/test_page_view.c:7036` | `static void test_viewport_height_reaches_the_cascade(void **state)` |
| `unset` | function | `tests/test_page_view.c:1360` | `* unset (-1) so the render step derives it from the viewBox aspect. */ static void test_build_svg...` |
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
| `test_build_path_overflow_fails_closed` | function | `tests/test_pdf_export.c:169` | `static void test_build_path_overflow_fails_closed(void **state)` |
| `test_build_path_trailing_slash` | function | `tests/test_pdf_export.c:146` | `static void test_build_path_trailing_slash(void **state)` |
| `test_paginate_breaks_without_splitting` | function | `tests/test_pdf_export.c:238` | `static void test_paginate_breaks_without_splitting(void **state)` |
| `test_paginate_invalid_args` | function | `tests/test_pdf_export.c:276` | `static void test_paginate_invalid_args(void **state)` |
| `test_paginate_oversized_row_not_split` | function | `tests/test_pdf_export.c:252` | `static void test_paginate_oversized_row_not_split(void **state)` |
| `test_paginate_preserves_gaps` | function | `tests/test_pdf_export.c:264` | `static void test_paginate_preserves_gaps(void **state)` |
| `test_paginate_single_page` | function | `tests/test_pdf_export.c:223` | `static void test_paginate_single_page(void **state)` |
| `main` | function | `tests/test_perf_trace.c:174` | `int main(void)` |
| `test_elapsed_us_normal` | function | `tests/test_perf_trace.c:89` | `static void test_elapsed_us_normal(void **state)` |
| `test_elapsed_us_underflow_guard` | function | `tests/test_perf_trace.c:95` | `static void test_elapsed_us_underflow_guard(void **state)` |
| `test_format_deterministic_and_only_nonempty_stages` | function | `tests/test_perf_trace.c:115` | `static void test_format_deterministic_and_only_nonempty_stages(void **state)` |
| `test_format_null_or_zero_cap` | function | `tests/test_perf_trace.c:152` | `static void test_format_null_or_zero_cap(void **state)` |
| `test_format_truncates_never_overflows` | function | `tests/test_perf_trace.c:138` | `static void test_format_truncates_never_overflows(void **state)` |
| `test_min_max_median` | function | `tests/test_perf_trace.c:42` | `static void test_min_max_median(void **state)` |
| `test_null_safe` | function | `tests/test_perf_trace.c:163` | `static void test_null_safe(void **state)` |
| `test_ring_wraparound_fifo` | function | `tests/test_perf_trace.c:55` | `static void test_ring_wraparound_fifo(void **state)` |
| `test_single_record` | function | `tests/test_perf_trace.c:28` | `static void test_single_record(void **state)` |
| `test_stage_name` | function | `tests/test_perf_trace.c:101` | `static void test_stage_name(void **state)` |
| `test_stage_out_of_range_is_noop` | function | `tests/test_perf_trace.c:72` | `static void test_stage_out_of_range_is_noop(void **state)` |
| `main` | function | `tests/test_popup_link.c:121` | `int main(void)` |
| `matter` | function | `tests/test_popup_link.c:110` | `* query do not matter (reCAPTCHA sends "https://www.google.com:443") */...` |
| `test_gone_cap_still_removes` | function | `tests/test_popup_link.c:91` | `static void test_gone_cap_still_removes(void **state)` |
| `test_gone_notifies_both_sides` | function | `tests/test_popup_link.c:67` | `static void test_gone_notifies_both_sides(void **state)` |
| `test_link_rejects` | function | `tests/test_popup_link.c:49` | `static void test_link_rejects(void **state)` |
| `test_route_both_ways` | function | `tests/test_popup_link.c:13` | `static void test_route_both_ways(void **state)` |
| `test_target_admits_shared_rule` | function | `tests/test_popup_link.c:102` | `static void test_target_admits_shared_rule(void **state)` |
| `test_unlinked_routes_fail` | function | `tests/test_popup_link.c:33` | `static void test_unlinked_routes_fail(void **state)` |
| `_GNU_SOURCE` | macro | `tests/test_pq_seal.c:1` | `#define _GNU_SOURCE` |
| `main` | function | `tests/test_pq_seal.c:95` | `int main(void)` |
| `test_each_seal_is_fresh` | function | `tests/test_pq_seal.c:31` | `static void test_each_seal_is_fresh(void **state)` |
| `test_export_import_keeps_decapsulation` | function | `tests/test_pq_seal.c:77` | `static void test_export_import_keeps_decapsulation(void **state)` |
| `test_format_errors` | function | `tests/test_pq_seal.c:65` | `static void test_format_errors(void **state)` |

Next: [SYMBOLS_p27.md](SYMBOLS_p27.md)
