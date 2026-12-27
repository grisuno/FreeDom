# Subsystem: tests (page 10 of 15)
Previous: [KB_tests_p9.md](KB_tests_p9.md)

## tests/test_mp4_remux.c
- Doc: spec/mp4_remux.md: a progressive MP4 comes out as the fragmented stream the media engine plays.
- Layer: testing
- Language: c
- Symbols:
  - `box_offset` (function, line 15) `static size_t box_offset(const uint8_t *d, size_t n, const char *name)`
  - `walk` (function, line 21) `static void walk(mrx_kind kind, int want_media)`
  - `test_tracks` (function, line 49) `static void test_tracks(void **state)`
  - `test_starts_at_zero` (function, line 52) `static void test_starts_at_zero(void **state)`
  - `test_no_track` (function, line 68) `static void test_no_track(void **state)`
  - `test_hostile_tables` (function, line 85) `static void test_hostile_tables(void **state)`
  - `main` (function, line 106) `int main(void)`
- Depends on: `include/fmp4.h`, `include/mp4_remux.h`, `tests/clip_mp4.h`

## tests/test_mse.c
- Doc: spec/mse.md: the three pure modules of Media Source Extensions -- container cutter (fmp4)...
- Layer: testing
- Language: c
- Symbols:
  - `bw` (struct, line 16)
  - `pipe_buf` (struct, line 139)
  - `d` (type_alias, line 15) `typedef struct bw { uint8_t d[4096];`
  - `d` (type_alias, line 138) `typedef struct pipe_buf { uint8_t d[8192];`
  - `u32` (function, line 18) `static void u32(bw *b, uint32_t v)`
  - `zeros` (function, line 21) `static void zeros(bw *b, size_t n)`
  - `open_b` (function, line 22) `static size_t open_b(bw *b, const char *type)`
  - `close_b` (function, line 28) `static void close_b(bw *b, size_t at)`
  - `put_init` (function, line 33) `static void put_init(bw *b, uint32_t timescale, uint32_t dur)`
  - `put_media` (function, line 52) `static void put_media(bw *b, uint32_t base, uint32_t samples)`
  - `test_cutter_reads_times` (function, line 64) `static void test_cutter_reads_times(void **state)`
  - `test_cutter_refuses_garbage` (function, line 89) `static void test_cutter_refuses_garbage(void **state)`
  - `test_store_orders_and_merges` (function, line 104) `static void test_store_orders_and_merges(void **state)`
  - `test_store_replaces_and_obeys_quota` (function, line 124) `static void test_store_replaces_and_obeys_quota(void **state)`
  - `pw` (function, line 140) `static int pw(void *c, void *b, size_t n)`
  - `pr` (function, line 146) `static int pr(void *c, void *b, size_t n)`
  - `test_wire_round_trip` (function, line 153) `static void test_wire_round_trip(void **state)`
  - `test_file_is_one_segment` (function, line 178) `static void test_file_is_one_segment(void **state)`
  - `test_wire_refuses_out_of_bounds` (function, line 203) `static void test_wire_refuses_out_of_bounds(void **state)`
  - `main` (function, line 215) `int main(void)`
- Depends on: `include/fmp4.h`, `include/mse_store.h`, `include/mse_wire.h`

## tests/test_msg_port.c
- Doc: test_msg_port -- CMocka suite for the pure cross-window MessagePort registry (spec/msg_port.md).
- Layer: testing
- Language: c
- Symbols:
  - `test_transfer_then_route_both_ways` (function, line 12) `static void test_transfer_then_route_both_ways(void **state)`
  - `test_retransfer_only_by_holder` (function, line 29) `static void test_retransfer_only_by_holder(void **state)`
  - `test_rejects` (function, line 45) `static void test_rejects(void **state)`
  - `test_close_and_gone` (function, line 59) `static void test_close_and_gone(void **state)`
  - `test_parse` (function, line 75) `static void test_parse(void **state)`
  - `main` (function, line 94) `int main(void)`
- Depends on: `include/msg_port.h`

## tests/test_nav_token.c
- Doc: Suite for nav_token (spec/nav_token.md).
- Layer: testing
- Language: c
- Symbols:
  - `test_new_defaults` (function, line 11) `static void test_new_defaults(void **state)`
  - `test_null_fails_closed` (function, line 28) `static void test_null_fails_closed(void **state)`
  - `test_shared_reference` (function, line 39) `static void test_shared_reference(void **state)`
  - `test_progress` (function, line 52) `static void test_progress(void **state)`
  - `test_route` (function, line 70) `static void test_route(void **state)`
  - `hammer` (function, line 93) `static void *hammer(void *arg)`
  - `test_concurrent_refcount` (function, line 105) `static void test_concurrent_refcount(void **state)`
  - `main` (function, line 116) `int main(void)`
- Depends on: `include/nav_token.h`

## tests/test_net_guard.c
- Doc: Suite for net_guard (spec/net_guard.md).
- Layer: testing
- Language: c
- Symbols:
  - `expect_private` (function, line 10) `static void expect_private(const char *const *ips, size_t n, int want)`
  - `test_ipv4_private_and_special_ranges` (function, line 16) `static void test_ipv4_private_and_special_ranges(void **state)`
  - `test_ipv4_public_edges` (function, line 29) `static void test_ipv4_public_edges(void **state)`
  - `test_ipv6_private_and_special_ranges` (function, line 41) `static void test_ipv6_private_and_special_ranges(void **state)`
  - `test_ipv4_embedded_in_ipv6_is_unwrapped` (function, line 56) `static void test_ipv4_embedded_in_ipv6_is_unwrapped(void **state)`
  - `test_unclassifiable_fails_closed` (function, line 71) `static void test_unclassifiable_fails_closed(void **state)`
  - `test_host_is_local` (function, line 93) `static void test_host_is_local(void **state)`
  - `test_host_is_ip` (function, line 112) `static void test_host_is_ip(void **state)`
  - `test_decide` (function, line 124) `static void test_decide(void **state)`
  - `main` (function, line 150) `int main(void)`
- Depends on: `include/net_guard.h`

## tests/test_net_realm.c
- Doc: test_classify_host_lookalikes: static void test_classify_host_i2p(void **state) { (void)state...
- Layer: testing
- Language: c
- Symbols:
  - `test_classify_host_onion` (function, line 22) `static void test_classify_host_onion(void **state)`
  - `test_classify_host_i2p` (function, line 30) `static void test_classify_host_i2p(void **state)`
  - `test_classify_host_clearnet` (function, line 37) `static void test_classify_host_clearnet(void **state)`
  - `test_classify_host_lookalikes` (function, line 44) `static void test_classify_host_lookalikes(void **state)`
  - `test_classify_host_edges` (function, line 54) `static void test_classify_host_edges(void **state)`
  - `test_classify_url` (function, line 67) `static void test_classify_url(void **state)`
  - `test_route_onion` (function, line 79) `static void test_route_onion(void **state)`
  - `test_route_i2p` (function, line 88) `static void test_route_i2p(void **state)`
  - `test_route_clearnet` (function, line 96) `static void test_route_clearnet(void **state)`
  - `test_route_null_blocked` (function, line 110) `static void test_route_null_blocked(void **state)`
  - `test_realm_allows_http` (function, line 118) `static void test_realm_allows_http(void **state)`
  - `test_names` (function, line 126) `static void test_names(void **state)`
  - `main` (function, line 140) `int main(void)`
- Depends on: `include/net_realm.h`

## tests/test_os_sandbox.c
- Doc: test_policy_denies_io_uring: io_uring is a seccomp-bypass primitive (its IORING_OP_* operations...
- Layer: testing
- Language: c
- Symbols:
  - `test_policy_allows_safe` (function, line 43) `static void test_policy_allows_safe(void **state)`
  - `test_policy_denies_dangerous` (function, line 51) `static void test_policy_denies_dangerous(void **state)`
  - `test_policy_denies_io_uring` (function, line 64) `static void test_policy_denies_io_uring(void **state)`
  - `test_policy_size` (function, line 71) `static void test_policy_size(void **state)`
  - `test_harden_kills_denied_syscall` (function, line 79) `static void test_harden_kills_denied_syscall(void **state)`
  - `test_harden_decoder_soft_open` (function, line 97) `static void test_harden_decoder_soft_open(void **state)`
  - `test_harden_allows_permitted_syscall` (function, line 136) `static void test_harden_allows_permitted_syscall(void **state)`
  - `test_harden_errno_denies_with_eperm` (function, line 152) `static void test_harden_errno_denies_with_eperm(void **state)`
  - `test_harden_kills_io_uring_setup` (function, line 170) `static void test_harden_kills_io_uring_setup(void **state)`
  - `test_prot_allowed_wx` (function, line 191) `static void test_prot_allowed_wx(void **state)`
  - `test_harden_blocks_exec_mmap` (function, line 202) `static void test_harden_blocks_exec_mmap(void **state)`
  - `test_harden_blocks_exec_mprotect` (function, line 222) `static void test_harden_blocks_exec_mprotect(void **state)`
  - `test_no_dump_undumpable` (function, line 254) `static void test_no_dump_undumpable(void **state)`
  - `test_cap_memory_denies_past_cap` (function, line 281) `static void test_cap_memory_denies_past_cap(void **state)`
  - `test_landlock_abi_present` (function, line 307) `static void test_landlock_abi_present(void **state)`
  - `test_landlock_deny_all` (function, line 313) `static void test_landlock_deny_all(void **state)`
  - `test_landlock_allow_read` (function, line 331) `static void test_landlock_allow_read(void **state)`
  - `net_ns_inode` (function, line 378) `static unsigned long net_ns_inode(void)`
  - `suite` (function, line 387) `* suite (it is best-effort defense in depth), and on a host that allows them the
 * isolation mus...`
  - `test_helper_denylist` (function, line 411) `static void test_helper_denylist(void **state)`
  - `test_helper_image` (function, line 448) `static void test_helper_image(void **state)`
  - `main` (function, line 467) `int main(void)`
  - `_GNU_SOURCE` (macro, line 14) `#define _GNU_SOURCE`
  - `__has_feature` (macro, line 274) `#define __has_feature(x)`
  - `FREEDOM_TEST_ASAN` (macro, line 277) `#define FREEDOM_TEST_ASAN`
  - `IS` (macro, line 450) `#define IS(s)`
- Depends on: `include/os_sandbox.h`

## tests/test_page_load.c
- Doc: test_page_load -- page_load, image_loader and the tab's non-waiting calls (spec/page_load.md)
- Layer: testing
- Language: c
- Symbols:
  - `seen` (struct, line 171)
  - `n` (type_alias, line 170) `typedef struct seen { int n;`
  - `now_s` (function, line 24) `static double now_s(void)`
  - `no_fetch` (function, line 30) `static int no_fetch(void *ctx, const char *m, const char *url, const char *b, size_t bl, int *st,...`
  - `next` (function, line 38) `static il_result *next(int fd)`
  - `test_images_arrive_decoded` (function, line 46) `static void test_images_arrive_decoded(void **state)`
  - `asked_as` (function, line 73) `static int asked_as(void *ctx, const char *m, const char *url, const char *b, size_t bl,
        ...`
  - `test_an_image_keeps_who_asked` (function, line 83) `static void test_an_image_keeps_who_asked(void **state)`
  - `note_free` (function, line 107) `static void note_free(void *ctx)`
  - `test_closing_a_loader_never_waits` (function, line 109) `static void test_closing_a_loader_never_waits(void **state)`
  - `after` (function, line 130) `static int after(void *ctx)`
  - `test_a_load_is_cancelled_while_its_script_runs` (function, line 132) `static void test_a_load_is_cancelled_while_its_script_runs(void **state)`
  - `test_a_load_returns_the_page` (function, line 154) `static void test_a_load_returns_the_page(void **state)`
  - `css_fetch` (function, line 173) `static int css_fetch(void *ctx, const char *m, const char *url, const char *b, size_t bl, int *st...`
  - `test_kept_sheets_carry_their_url` (function, line 186) `static void test_kept_sheets_carry_their_url(void **state)`
  - `big_css_fetch` (function, line 215) `static int big_css_fetch(void *ctx, const char *m, const char *url, const char *b, size_t bl, int...`
  - `test_faces_of_many_big_sheets_are_kept` (function, line 235) `static void test_faces_of_many_big_sheets_are_kept(void **state)`
  - `on_preview` (function, line 260) `static void on_preview(void *ctx, char *title, pv_view *v)`
  - `load_with_preview` (function, line 271) `static seen load_with_preview(const char *script_src)`
  - `test_preview_comes_before_the_scripts` (function, line 296) `static void test_preview_comes_before_the_scripts(void **state)`
  - `test_input_job_and_dispose` (function, line 309) `static void test_input_job_and_dispose(void **state)`
  - `font_fetch` (function, line 348) `static int font_fetch(void *ctx, const char *m, const char *url, const char *b, size_t bl, int *s...`
  - `test_fonts_grow_without_asking_twice` (function, line 362) `static void test_fonts_grow_without_asking_twice(void **state)`
  - `main` (function, line 381) `int main(int argc, char **argv)`
  - `_GNU_SOURCE` (macro, line 2) `#define _GNU_SOURCE`
  - `PNG1` (macro, line 22) `#define PNG1`
- Depends on: `include/image_loader.h`, `include/page_load.h`, `include/req_meta.h`, `include/tab.h`

## tests/test_page_menu.c
- Doc: Suite for page_menu (spec/page_menu.md).
- Layer: testing
- Language: c
- Symbols:
  - `show` (function, line 13) `static const char *show(const pm_ctx *c, const pm_ext *x, size_t nx, double h)`
  - `test_groups` (function, line 25) `static void test_groups(void **state)`
  - `test_extensions` (function, line 57) `static void test_extensions(void **state)`
  - `test_geometry` (function, line 75) `static void test_geometry(void **state)`
  - `main` (function, line 92) `int main(void)`
- Depends on: `include/page_menu.h`


Next: [KB_tests_p11.md](KB_tests_p11.md)
