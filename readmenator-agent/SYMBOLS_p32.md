# Symbols (page 32 of 42)
Previous: [SYMBOLS_p31.md](SYMBOLS_p31.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `wh_free` | function | `src/ws_hub.c:129` | `void wh_free(wh_hub *h)` |
| `wh_hub` | struct | `src/ws_hub.c:35` | `` |
| `wh_job` | struct | `src/ws_hub.c:43` | `` |
| `wh_new` | function | `src/ws_hub.c:116` | `wh_hub *wh_new(void)` |
| `wh_notify_fd` | function | `src/ws_hub.c:144` | `int wh_notify_fd(const wh_hub *h)` |
| `wh_on_notify` | function | `src/ws_hub.c:191` | `void wh_on_notify(wh_hub *h, wh_emit_fn emit, void *ctx)` |
| `wh_on_readable` | function | `src/ws_hub.c:265` | `void wh_on_readable(wh_hub *h, int id, wh_emit_fn emit, void *ctx)` |
| `wh_open_async` | function | `src/ws_hub.c:148` | `int wh_open_async(wh_hub *h, int id, const char *url, const sf_config *cfg)` |
| `wh_poll_fds` | function | `src/ws_hub.c:239` | `size_t wh_poll_fds(const wh_hub *h, struct pollfd *out, int *ids, size_t cap)` |
| `wh_send` | function | `src/ws_hub.c:220` | `int wh_send(wh_hub *h, int id, const void *data, size_t len, int binary)` |
| `XL_IDLE_MS` | macro | `src/xfer_loop.c:22` | `#define XL_IDLE_MS` |
| `XL_IDLE_POLL_MS` | macro | `src/xfer_loop.c:24` | `#define XL_IDLE_POLL_MS` |
| `XL_IDLE_SITES` | macro | `src/xfer_loop.c:21` | `#define XL_IDLE_SITES` |
| `XL_MAX_IDLE_CONNS` | macro | `src/xfer_loop.c:20` | `#define XL_MAX_IDLE_CONNS` |
| `XL_POLL_MS` | macro | `src/xfer_loop.c:23` | `#define XL_POLL_MS` |
| `_GNU_SOURCE` | macro | `src/xfer_loop.c:4` | `#define _GNU_SOURCE` |
| `admit_queued` | function | `src/xfer_loop.c:106` | `static void admit_queued(void)` |
| `collect_finished` | function | `src/xfer_loop.c:121` | `static void collect_finished(xl_site *s)` |
| `drop_idle` | function | `src/xfer_loop.c:85` | `static void drop_idle(void)` |
| `fds_reserve` | function | `src/xfer_loop.c:139` | `static int fds_reserve(size_t n)` |
| `finish` | function | `src/xfer_loop.c:98` | `static void finish(xl_job *j, CURLcode rc)` |
| `loop_main` | function | `src/xfer_loop.c:180` | `static void *loop_main(void *arg)` |
| `now_ms` | function | `src/xfer_loop.c:53` | `static int64_t now_ms(void)` |
| `site_of` | function | `src/xfer_loop.c:60` | `static xl_site *site_of(const char *name)` |
| `start_loop` | function | `src/xfer_loop.c:195` | `static void start_loop(void)` |
| `wait_for_work` | function | `src/xfer_loop.c:150` | `static void wait_for_work(void)` |
| `xl_forget` | function | `src/xfer_loop.c:230` | `void xl_forget(void)` |
| `xl_job` | struct | `src/xfer_loop.c:27` | `` |
| `xl_run` | function | `src/xfer_loop.c:211` | `CURLcode xl_run(CURL *h, const char *site)` |
| `xl_site` | struct | `src/xfer_loop.c:44` | `` |
| `ZR_CEN_LEN` | macro | `src/zip_read.c:13` | `#define ZR_CEN_LEN` |
| `ZR_CEN_SIG` | macro | `src/zip_read.c:10` | `#define ZR_CEN_SIG` |
| `ZR_EOCD_LEN` | macro | `src/zip_read.c:12` | `#define ZR_EOCD_LEN` |
| `ZR_EOCD_SIG` | macro | `src/zip_read.c:9` | `#define ZR_EOCD_SIG` |
| `ZR_FLAG_ENCRYPTED` | macro | `src/zip_read.c:16` | `#define ZR_FLAG_ENCRYPTED` |
| `ZR_LOC_LEN` | macro | `src/zip_read.c:14` | `#define ZR_LOC_LEN` |
| `ZR_LOC_SIG` | macro | `src/zip_read.c:11` | `#define ZR_LOC_SIG` |
| `ZR_MAX_COMMENT` | macro | `src/zip_read.c:15` | `#define ZR_MAX_COMMENT` |
| `find_eocd` | function | `src/zip_read.c:61` | `static long find_eocd(const uint8_t *d, size_t n)` |
| `name` | type_alias | `src/zip_read.c:17` | `typedef struct zr_entry { char name[ZR_MAX_NAME + 1];` |
| `rd16` | function | `src/zip_read.c:31` | `static uint16_t rd16(const uint8_t *p)` |
| `rd32` | function | `src/zip_read.c:32` | `static uint32_t rd32(const uint8_t *p)` |
| `zr_archive` | struct | `src/zip_read.c:24` | `` |
| `zr_count` | function | `src/zip_read.c:111` | `size_t zr_count(const zr_archive *a)` |
| `zr_crx_payload` | function | `src/zip_read.c:34` | `const uint8_t *zr_crx_payload(const uint8_t *data, size_t len, size_t *zip_len)` |
| `zr_entry` | struct | `src/zip_read.c:18` | `` |
| `zr_extract` | function | `src/zip_read.c:121` | `uint8_t *zr_extract(const zr_archive *a, size_t i, size_t cap, size_t *len)` |
| `zr_find` | function | `src/zip_read.c:115` | `long zr_find(const zr_archive *a, const char *name)` |
| `zr_free` | function | `src/zip_read.c:156` | `void zr_free(zr_archive *a)` |
| `zr_name` | function | `src/zip_read.c:113` | `const char *zr_name(const zr_archive *a, size_t i)` |
| `zr_open` | function | `src/zip_read.c:70` | `zr_archive *zr_open(const uint8_t *data, size_t len)` |
| `ZM_LADDER_N` | macro | `src/zoom.c:12` | `#define ZM_LADDER_N` |
| `zm_apply` | function | `src/zoom.c:44` | `double zm_apply(double base_px, int pct)` |
| `zm_clamp` | function | `src/zoom.c:14` | `int zm_clamp(int pct)` |
| `zm_reset` | function | `src/zoom.c:36` | `int zm_reset(void)` |
| `zm_scale` | function | `src/zoom.c:40` | `double zm_scale(int pct)` |
| `zm_zoom_in` | function | `src/zoom.c:20` | `int zm_zoom_in(int pct)` |
| `zm_zoom_out` | function | `src/zoom.c:28` | `int zm_zoom_out(int pct)` |
| `CLIP_MP4_H` | macro | `tests/clip_mp4.h:4` | `#define CLIP_MP4_H` |
| `FREEDOM_CT_FIXTURE_H` | macro | `tests/ct_fixture.h:2` | `#define FREEDOM_CT_FIXTURE_H` |
| `ct_embed` | function | `tests/ct_fixture.h:57` | `static void ct_embed(X509 *leaf, EVP_PKEY *issuer, STACK_OF(SCT) *l)` |
| `ct_key_id` | function | `tests/ct_fixture.h:12` | `static void ct_key_id(X509 *c, unsigned char out[32])` |
| `ct_put` | function | `tests/ct_fixture.h:19` | `static size_t ct_put(unsigned char *p, uint64_t v, int bytes)` |
| `ct_receipt` | function | `tests/ct_fixture.h:25` | `static SCT *ct_receipt(EVP_PKEY *key, const unsigned char id[32], X509 *leaf, X509 *issuer, int e...` |
| `CHECK` | macro | `tests/itest_secure_fetch.c:18` | `#define CHECK(cond, msg)` |
| `always_cancel` | function | `tests/itest_secure_fetch.c:16` | `static int always_cancel(void *ctx)` |
| `main` | function | `tests/itest_secure_fetch.c:28` | `int main(void)` |
| `main` | function | `tests/test_about_page.c:63` | `int main(void)` |
| `test_canonical` | function | `tests/test_about_page.c:54` | `static void test_canonical(void **state)` |
| `test_names_and_aliases` | function | `tests/test_about_page.c:10` | `static void test_names_and_aliases(void **state)` |
| `test_query_and_fragment` | function | `tests/test_about_page.c:37` | `static void test_query_and_fragment(void **state)` |
| `test_rejects_loose_names` | function | `tests/test_about_page.c:23` | `static void test_rejects_loose_names(void **state)` |
| `attr` | function | `tests/test_anchor.c:33` | `static const char *attr(const fixture *f, dom_node_id n, const char *name)` |
| `fixture` | struct | `tests/test_anchor.c:15` | `` |
| `load` | function | `tests/test_anchor.c:17` | `static int load(fixture *f, const char *html)` |
| `main` | function | `tests/test_anchor.c:222` | `int main(void)` |
| `tag` | function | `tests/test_anchor.c:29` | `static const char *tag(const fixture *f, dom_node_id n)` |
| `test_collect_subtree_then_following` | function | `tests/test_anchor.c:134` | `static void test_collect_subtree_then_following(void **state)` |
| `test_percent_decode` | function | `tests/test_anchor.c:37` | `static void test_percent_decode(void **state)` |
| `test_resolve_decoded` | function | `tests/test_anchor.c:97` | `static void test_resolve_decoded(void **state)` |
| `test_resolve_id_then_name` | function | `tests/test_anchor.c:54` | `static void test_resolve_id_then_name(void **state)` |
| `test_resolve_name_only_on_a` | function | `tests/test_anchor.c:71` | `static void test_resolve_name_only_on_a(void **state)` |
| `test_resolve_rejects_detached_and_bad_args` | function | `tests/test_anchor.c:112` | `static void test_resolve_rejects_detached_and_bad_args(void **state)` |
| `test_resolve_top_and_empty` | function | `tests/test_anchor.c:80` | `static void test_resolve_top_and_empty(void **state)` |
| `test_scroll_for` | function | `tests/test_anchor.c:212` | `static void test_scroll_for(void **state)` |
| `test_target_box` | function | `tests/test_anchor.c:163` | `static void test_target_box(void **state)` |
| `test_target_top` | function | `tests/test_anchor.c:186` | `static void test_target_top(void **state)` |
| `unload` | function | `tests/test_anchor.c:24` | `static void unload(fixture *f)` |
| `main` | function | `tests/test_anti_fp.c:197` | `int main(void)` |
| `test_boolean_props` | function | `tests/test_anti_fp.c:74` | `static void test_boolean_props(void **state)` |
| `test_bucket_screen` | function | `tests/test_anti_fp.c:83` | `static void test_bucket_screen(void **state)` |
| `test_coarsen_time` | function | `tests/test_anti_fp.c:18` | `static void test_coarsen_time(void **state)` |
| `test_identity_is_fixed` | function | `tests/test_anti_fp.c:34` | `static void test_identity_is_fixed(void **state)` |
| `test_legacy_identity_fixed` | function | `tests/test_anti_fp.c:61` | `static void test_legacy_identity_fixed(void **state)` |
| `test_origin_key_deterministic` | function | `tests/test_anti_fp.c:146` | `static void test_origin_key_deterministic(void **state)` |
| `test_origin_key_empty_namespace` | function | `tests/test_anti_fp.c:171` | `static void test_origin_key_empty_namespace(void **state)` |
| `test_origin_key_per_session` | function | `tests/test_anti_fp.c:165` | `static void test_origin_key_per_session(void **state)` |
| `test_origin_key_per_site` | function | `tests/test_anti_fp.c:153` | `static void test_origin_key_per_site(void **state)` |
| `test_origin_key_unlinks_readback` | function | `tests/test_anti_fp.c:183` | `static void test_origin_key_unlinks_readback(void **state)` |
| `test_perturb_bounded_lsb` | function | `tests/test_anti_fp.c:111` | `static void test_perturb_bounded_lsb(void **state)` |
| `test_perturb_deterministic` | function | `tests/test_anti_fp.c:101` | `static void test_perturb_deterministic(void **state)` |
| `test_perturb_key_sensitive` | function | `tests/test_anti_fp.c:126` | `static void test_perturb_key_sensitive(void **state)` |
| `test_perturb_safe_edges` | function | `tests/test_anti_fp.c:136` | `static void test_perturb_safe_edges(void **state)` |
| `cx` | function | `tests/test_app_menu.c:11` | `static double cx(am_rect r)` |
| `cy` | function | `tests/test_app_menu.c:12` | `static double cy(am_rect r)` |
| `main` | function | `tests/test_app_menu.c:122` | `int main(void)` |
| `test_hit_matches_geometry` | function | `tests/test_app_menu.c:62` | `static void test_hit_matches_geometry(void **state)` |
| `test_keyboard_step_skips_separators` | function | `tests/test_app_menu.c:105` | `static void test_keyboard_step_skips_separators(void **state)` |
| `test_layout_right_aligned_and_stacked` | function | `tests/test_app_menu.c:37` | `static void test_layout_right_aligned_and_stacked(void **state)` |
| `test_model_is_firefox_like` | function | `tests/test_app_menu.c:14` | `static void test_model_is_firefox_like(void **state)` |
| `test_short_window_compresses_inside_panel` | function | `tests/test_app_menu.c:90` | `static void test_short_window_compresses_inside_panel(void **state)` |
| `dbl_eq` | function | `tests/test_block_flow.c:21` | `static int dbl_eq(double a, double b)` |
| `main` | function | `tests/test_block_flow.c:105` | `int main(void)` |
| `test_collapse_n_edges` | function | `tests/test_block_flow.c:84` | `static void test_collapse_n_edges(void **state)` |
| `test_collapse_n_matches_binary` | function | `tests/test_block_flow.c:70` | `static void test_collapse_n_matches_binary(void **state)` |
| `test_margins_adjoin` | function | `tests/test_block_flow.c:95` | `static void test_margins_adjoin(void **state)` |
| `test_non_finite_is_absent` | function | `tests/test_block_flow.c:59` | `static void test_non_finite_is_absent(void **state)` |
| `test_two_negative_take_the_most_negative` | function | `tests/test_block_flow.c:50` | `static void test_two_negative_take_the_most_negative(void **state)` |
| `test_two_positive_collapse_to_max` | function | `tests/test_block_flow.c:29` | `static void test_two_positive_collapse_to_max(void **state)` |
| `fill` | function | `tests/test_blur_cache.c:13` | `static void fill(unsigned char *p, int seed)` |
| `main` | function | `tests/test_blur_cache.c:83` | `int main(void)` |
| `test_budget` | function | `tests/test_blur_cache.c:42` | `static void test_budget(void **state)` |
| `test_hit_equals_fresh` | function | `tests/test_blur_cache.c:19` | `static void test_hit_equals_fresh(void **state)` |
| `test_refusals` | function | `tests/test_blur_cache.c:64` | `static void test_refusals(void **state)` |
| `expect` | function | `tests/test_bookmark_io.c:15` | `static void expect(const bm_tree *t, const char *want)` |
| `lz` | function | `tests/test_bookmark_io.c:90` | `static size_t lz(const char *text, unsigned char *out)` |
| `main` | function | `tests/test_bookmark_io.c:188` | `int main(void)` |
| `read_ok` | function | `tests/test_bookmark_io.c:23` | `static bm_tree *read_ok(const char *text, bio_format f, size_t skipped)` |
| `test_chromium` | function | `tests/test_bookmark_io.c:137` | `static void test_chromium(void **s)` |
| `test_deep_html_keeps_links` | function | `tests/test_bookmark_io.c:167` | `static void test_deep_html_keeps_links(void **s)` |
| `test_export_reads_back` | function | `tests/test_bookmark_io.c:52` | `static void test_export_reads_back(void **s)` |
| `test_firefox_json` | function | `tests/test_bookmark_io.c:82` | `static void test_firefox_json(void **s)` |
| `test_firefox_jsonlz4` | function | `tests/test_bookmark_io.c:103` | `static void test_firefox_jsonlz4(void **s)` |
| `test_lz4_match_overlaps` | function | `tests/test_bookmark_io.c:124` | `static void test_lz4_match_overlaps(void **s)` |
| `test_netscape` | function | `tests/test_bookmark_io.c:44` | `static void test_netscape(void **s)` |
| `test_refuses_the_rest` | function | `tests/test_bookmark_io.c:154` | `static void test_refuses_the_rest(void **s)` |
| `bkp_star_build` | function | `tests/test_bookmark_page.c:155` | `bkp_star_build(&ss, (stp_rect)` |
| `build` | function | `tests/test_bookmark_page.c:32` | `static void build(const bkp_state *s, double w, double scroll)` |
| `item` | function | `tests/test_bookmark_page.c:19` | `static const stp_item *item(int act, bm_id arg)` |
| `main` | function | `tests/test_bookmark_page.c:163` | `int main(void)` |
| `sample` | function | `tests/test_bookmark_page.c:24` | `static bm_tree *sample(bm_id *f, bm_id *a, bm_id *b)` |
| `seven` | function | `tests/test_bookmark_page.c:15` | `static double seven(void *ctx, const char *s, size_t n, stp_font f)` |
| `test_edit_move_import` | function | `tests/test_bookmark_page.c:55` | `static void test_edit_move_import(void **s)` |
| `test_folder_and_rows` | function | `tests/test_bookmark_page.c:34` | `static void test_folder_and_rows(void **s)` |
| `test_history_and_search` | function | `tests/test_bookmark_page.c:95` | `static void test_history_and_search(void **s)` |
| `test_hostile_sizes` | function | `tests/test_bookmark_page.c:143` | `static void test_hostile_sizes(void **s)` |
| `test_only_visible_rows` | function | `tests/test_bookmark_page.c:79` | `static void test_only_visible_rows(void **s)` |
| `test_star_panel` | function | `tests/test_bookmark_page.c:113` | `static void test_star_panel(void **s)` |
| `add` | function | `tests/test_bookmarks.c:15` | `static bm_id add(bm_tree *t, bm_id in, const char *title, const char *url)` |
| `list` | function | `tests/test_bookmarks.c:22` | `static const char *list(const bm_tree *t, bm_id folder)` |
| `main` | function | `tests/test_bookmarks.c:259` | `int main(void)` |
| `test_clone_is_apart` | function | `tests/test_bookmarks.c:229` | `static void test_clone_is_apart(void **s)` |
| `test_codec_hostile` | function | `tests/test_bookmarks.c:244` | `static void test_codec_hostile(void **s)` |
| `test_codec_round_trip` | function | `tests/test_bookmarks.c:203` | `static void test_codec_round_trip(void **s)` |
| `test_depth_is_bounded` | function | `tests/test_bookmarks.c:89` | `static void test_depth_is_bounded(void **s)` |
| `test_full` | function | `tests/test_bookmarks.c:191` | `static void test_full(void **s)` |
| `test_index_follows_edits` | function | `tests/test_bookmarks.c:124` | `static void test_index_follows_edits(void **s)` |
| `test_merge_is_all_or_nothing` | function | `tests/test_bookmarks.c:177` | `static void test_merge_is_all_or_nothing(void **s)` |
| `test_merge_twice_changes_nothing` | function | `tests/test_bookmarks.c:155` | `static void test_merge_twice_changes_nothing(void **s)` |
| `test_move_and_order` | function | `tests/test_bookmarks.c:68` | `static void test_move_and_order(void **s)` |
| `test_only_web_and_file_addresses` | function | `tests/test_bookmarks.c:36` | `static void test_only_web_and_file_addresses(void **s)` |
| `test_remove_subtree_and_reuse` | function | `tests/test_bookmarks.c:101` | `static void test_remove_subtree_and_reuse(void **s)` |
| `test_sort_and_search` | function | `tests/test_bookmarks.c:137` | `static void test_sort_and_search(void **s)` |
| `test_title_is_cleaned` | function | `tests/test_bookmarks.c:54` | `static void test_title_is_cleaned(void **s)` |
| `cell` | function | `tests/test_border_collapse.c:14` | `static bcl_cell cell(int r, int c, int rs, int cs, bcl_side s)` |
| `line` | function | `tests/test_border_collapse.c:12` | `static bcl_side line(int w, int style, int color)` |
| `main` | function | `tests/test_border_collapse.c:89` | `int main(void)` |
| `test_other_styles_stay_whole` | function | `tests/test_border_collapse.c:69` | `static void test_other_styles_stay_whole(void **st)` |
| `test_refuses` | function | `tests/test_border_collapse.c:78` | `static void test_refuses(void **st)` |
| `test_row_border_and_hidden` | function | `tests/test_border_collapse.c:55` | `static void test_row_border_and_hidden(void **st)` |
| `test_shared_once` | function | `tests/test_border_collapse.c:29` | `static void test_shared_once(void **st)` |
| `test_table_frame` | function | `tests/test_border_collapse.c:43` | `static void test_table_frame(void **st)` |
| `test_winner` | function | `tests/test_border_collapse.c:18` | `static void test_winner(void **st)` |
| `main` | function | `tests/test_box_blur.c:181` | `int main(void)` |
| `mass` | function | `tests/test_box_blur.c:11` | `static long mass(const unsigned char *b, int n)` |
| `put_px` | function | `tests/test_box_blur.c:80` | `static void put_px(unsigned char *d, int stride, int x, int y, unsigned char a)` |
| `ref_blur` | function | `tests/test_box_blur.c:147` | `static void ref_blur(unsigned char *buf, int w, int h, int stride, double sigma)` |
| `ref_line` | function | `tests/test_box_blur.c:134` | `static void ref_line(unsigned char *p, int n, int step, int bw, unsigned char *tmp)` |
| `rng_next` | function | `tests/test_box_blur.c:159` | `static unsigned rng_next(unsigned *s)` |
| `test_blur_matches_reference_byte_for_byte` | function | `tests/test_box_blur.c:161` | `static void test_blur_matches_reference_byte_for_byte(void **state)` |
| `test_box_sizes` | function | `tests/test_box_blur.c:17` | `static void test_box_sizes(void **state)` |
| `test_impulse_conserves_mass_and_is_symmetric` | function | `tests/test_box_blur.c:34` | `static void test_impulse_conserves_mass_and_is_symmetric(void **state)` |
| `test_ink_rect_covers_every_pixel_the_blur_can_touch` | function | `tests/test_box_blur.c:112` | `static void test_ink_rect_covers_every_pixel_the_blur_can_touch(void **state)` |
| `test_ink_rect_empty_surface_has_no_ink` | function | `tests/test_box_blur.c:85` | `static void test_ink_rect_empty_surface_has_no_ink(void **state)` |
| `test_ink_rect_grows_by_the_blur_reach_and_clamps` | function | `tests/test_box_blur.c:93` | `static void test_ink_rect_grows_by_the_blur_reach_and_clamps(void **state)` |
| `test_invalid_arguments` | function | `tests/test_box_blur.c:69` | `static void test_invalid_arguments(void **state)` |
| `test_uniform_interior_unchanged` | function | `tests/test_box_blur.c:58` | `static void test_uniform_interior_unchanged(void **state)` |
| `test_zero_sigma_is_identity` | function | `tests/test_box_blur.c:50` | `static void test_zero_sigma_is_identity(void **state)` |
| `PICK` | macro | `tests/test_box_hit.c:95` | `#define PICK(level, x, y)` |
| `main` | function | `tests/test_box_hit.c:104` | `int main(void)` |
| `test_degenerate_skipped` | function | `tests/test_box_hit.c:50` | `static void test_degenerate_skipped(void **state)` |
| `test_descendant_beats_smaller_ancestor` | function | `tests/test_box_hit.c:68` | `static void test_descendant_beats_smaller_ancestor(void **state)` |
| `test_half_open_edges` | function | `tests/test_box_hit.c:28` | `static void test_half_open_edges(void **state)` |
| `test_innermost_wins` | function | `tests/test_box_hit.c:14` | `static void test_innermost_wins(void **state)` |
| `test_painted_last_wins` | function | `tests/test_box_hit.c:85` | `static void test_painted_last_wins(void **state)` |
| `test_ties_layer_then_order` | function | `tests/test_box_hit.c:37` | `static void test_ties_layer_then_order(void **state)` |
| `assert_edges` | function | `tests/test_box_style.c:28` | `static void assert_edges(bx_edges e, double t, double r, double b, double l)` |
| `dbl_eq` | function | `tests/test_box_style.c:23` | `static int dbl_eq(double a, double b)` |
| `main` | function | `tests/test_box_style.c:748` | `int main(void)` |
| `percentage` | function | `tests/test_box_style.c:549` | `* percentage (a plain `width:50%` leaves the px half UNSET, a plain `width:300px`  * leaves the p...` |
| `test_background_auto_of_a_ratio` | function | `tests/test_box_style.c:733` | `static void test_background_auto_of_a_ratio(void **state)` |
| `test_block_ua_box_heading_level_wins` | function | `tests/test_box_style.c:206` | `static void test_block_ua_box_heading_level_wins(void **state)` |
| `test_block_ua_box_is_content_independent` | function | `tests/test_box_style.c:195` | `static void test_block_ua_box_is_content_independent(void **state)` |
| `test_block_ua_box_is_total` | function | `tests/test_box_style.c:228` | `static void test_block_ua_box_is_total(void **state)` |
| `test_block_ua_box_list_item_wins_over_ancestor` | function | `tests/test_box_style.c:219` | `static void test_block_ua_box_list_item_wins_over_ancestor(void **state)` |
| `test_blockquote` | function | `tests/test_box_style.c:77` | `static void test_blockquote(void **state)` |
| `test_body_has_no_margin` | function | `tests/test_box_style.c:35` | `static void test_body_has_no_margin(void **state)` |
| `test_border_box_height` | function | `tests/test_box_style.c:481` | `static void test_border_box_height(void **state)` |
| `test_border_span` | function | `tests/test_box_style.c:652` | `static void test_border_span(void **state)` |
| `test_case_insensitive` | function | `tests/test_box_style.c:111` | `static void test_case_insensitive(void **state)` |
| `test_content_clipped` | function | `tests/test_box_style.c:499` | `static void test_content_clipped(void **state)` |
| `test_definite_content_h` | function | `tests/test_box_style.c:694` | `static void test_definite_content_h(void **state)` |
| `test_display_name` | function | `tests/test_box_style.c:375` | `static void test_display_name(void **state)` |
| `test_display_none_for_non_rendered` | function | `tests/test_box_style.c:102` | `static void test_display_none_for_non_rendered(void **state)` |
| `test_div_is_block` | function | `tests/test_box_style.c:134` | `static void test_div_is_block(void **state)` |
| `test_flex_max_clamp` | function | `tests/test_box_style.c:617` | `static void test_flex_max_clamp(void **state)` |
| `test_flex_min_clamp` | function | `tests/test_box_style.c:665` | `static void test_flex_min_clamp(void **state)` |
| `test_heading_ladder` | function | `tests/test_box_style.c:50` | `static void test_heading_ladder(void **state)` |
| `test_hr` | function | `tests/test_box_style.c:84` | `static void test_hr(void **state)` |
| `test_inline_and_inline_block` | function | `tests/test_box_style.c:91` | `static void test_inline_and_inline_block(void **state)` |
| `test_line_height_px` | function | `tests/test_box_style.c:707` | `static void test_line_height_px(void **state)` |
| `test_lists` | function | `tests/test_box_style.c:66` | `static void test_lists(void **state)` |
| `test_paragraph` | function | `tests/test_box_style.c:43` | `static void test_paragraph(void **state)` |
| `test_parse_display_case_and_trim` | function | `tests/test_box_style.c:348` | `static void test_parse_display_case_and_trim(void **state)` |
| `test_parse_display_errors` | function | `tests/test_box_style.c:357` | `static void test_parse_display_errors(void **state)` |
| `test_parse_display_inline_aliases` | function | `tests/test_box_style.c:339` | `static void test_parse_display_inline_aliases(void **state)` |
| `test_parse_display_keywords` | function | `tests/test_box_style.c:320` | `static void test_parse_display_keywords(void **state)` |
| `test_pct_block_size` | function | `tests/test_box_style.c:678` | `static void test_pct_block_size(void **state)` |
| `test_place_centering` | function | `tests/test_box_style.c:408` | `static void test_place_centering(void **state)` |
| `test_place_declared_width_overflows` | function | `tests/test_box_style.c:633` | `static void test_place_declared_width_overflows(void **state)` |
| `test_place_failclosed_bounds` | function | `tests/test_box_style.c:432` | `static void test_place_failclosed_bounds(void **state)` |
| `test_place_insets` | function | `tests/test_box_style.c:420` | `static void test_place_insets(void **state)` |
| `test_place_max_width_caps` | function | `tests/test_box_style.c:397` | `static void test_place_max_width_caps(void **state)` |
| `test_place_no_box_is_identity` | function | `tests/test_box_style.c:390` | `static void test_place_no_box_is_identity(void **state)` |
| `test_rel_shift` | function | `tests/test_box_style.c:719` | `static void test_rel_shift(void **state)` |
| `test_table_role_from_tag` | function | `tests/test_box_style.c:243` | `static void test_table_role_from_tag(void **state)` |
| `test_table_role_is_total` | function | `tests/test_box_style.c:273` | `static void test_table_role_is_total(void **state)` |
| `test_ua_case_insensitive_and_trimmed` | function | `tests/test_box_style.c:283` | `static void test_ua_case_insensitive_and_trimmed(void **state)` |
| `test_ua_code_space_is_total` | function | `tests/test_box_style.c:309` | `static void test_ua_code_space_is_total(void **state)` |
| `test_ua_fails_closed` | function | `tests/test_box_style.c:291` | `static void test_ua_fails_closed(void **state)` |
| `test_ua_list_item_is_distinct_but_unspaced` | function | `tests/test_box_style.c:182` | `static void test_ua_list_item_is_distinct_but_unspaced(void **state)` |
| `test_ua_spaced_tags_round_trip` | function | `tests/test_box_style.c:162` | `static void test_ua_spaced_tags_round_trip(void **state)` |
| `test_ua_structural_wrappers_have_no_margin` | function | `tests/test_box_style.c:145` | `static void test_ua_structural_wrappers_have_no_margin(void **state)` |
| `test_unknown_and_null_are_neutral_inline` | function | `tests/test_box_style.c:119` | `static void test_unknown_and_null_are_neutral_inline(void **state)` |
| `test_width_cap2_is_min_of_two_values` | function | `tests/test_box_style.c:530` | `static void test_width_cap2_is_min_of_two_values(void **state)` |
| `test_width_cap_pct` | function | `tests/test_box_style.c:515` | `static void test_width_cap_pct(void **state)` |
| `width` | function | `tests/test_box_style.c:559` | `* a negative width (CSS Values 4 section 10.1: out-of-range calc() results are * clamped at used-value time). */...` |
| `UNSET4` | macro | `tests/test_box_tree.c:708` | `#define UNSET4` |
| `assert_rect` | function | `tests/test_box_tree.c:30` | `static void assert_rect(const bt_node *n, double x, double y, double w, double h)` |
| `card` | function | `tests/test_box_tree.c:847` | `* containing block climbs the unplaced card(1) → placed ancestor(0, x=100). */ assert_true(dbl_eq(out[2].x, 100));` |
| `dbox` | function | `tests/test_box_tree.c:1358` | `static pv_box_def dbox(int parent, int position, int z)` |
| `main` | function | `tests/test_box_tree.c:1698` | `int main(void)` |
| `naive_order` | function | `tests/test_box_tree.c:1666` | `static void naive_order(const pv_box_def *b, size_t n, size_t i, char *seen, size_t *rank, size_t...` |
| `pin_box` | function | `tests/test_box_tree.c:935` | `static pv_box_def pin_box(int parent, int position)` |
| `test_abs_auto_offset` | function | `tests/test_box_tree.c:139` | `static void test_abs_auto_offset(void **state)` |
| `test_abspos_resolves_against_placed_ancestor` | function | `tests/test_box_tree.c:822` | `static void test_abspos_resolves_against_placed_ancestor(void **state)` |
| `test_abspos_unplaced_without_anchor_falls_to_viewport` | function | `tests/test_box_tree.c:852` | `static void test_abspos_unplaced_without_anchor_falls_to_viewport(void **state)` |
| `test_block_stacking_with_collapse` | function | `tests/test_box_tree.c:64` | `static void test_block_stacking_with_collapse(void **state)` |
| `test_box_hidden_ancestor` | function | `tests/test_box_tree.c:884` | `static void test_box_hidden_ancestor(void **state)` |
| `test_box_hidden_fail_closed` | function | `tests/test_box_tree.c:900` | `static void test_box_hidden_fail_closed(void **state)` |
| `test_box_hidden_self` | function | `tests/test_box_tree.c:872` | `static void test_box_hidden_self(void **state)` |
| `test_child_of_negative_context_follows_it` | function | `tests/test_box_tree.c:1418` | `static void test_child_of_negative_context_follows_it(void **state)` |
| `test_children_cap` | function | `tests/test_box_tree.c:465` | `static void test_children_cap(void **state)` |
| `test_containing_block_is_padding_box` | function | `tests/test_box_tree.c:1160` | `static void test_containing_block_is_padding_box(void **state)` |
| `test_defer_faded` | function | `tests/test_box_tree.c:1500` | `static void test_defer_faded(void **state)` |
| `test_defer_fails_open` | function | `tests/test_box_tree.c:1651` | `static void test_defer_fails_open(void **state)` |
| `test_defer_inside_a_context` | function | `tests/test_box_tree.c:1607` | `static void test_defer_inside_a_context(void **state)` |
| `test_defer_nested_higher_z_keeps_own_turn` | function | `tests/test_box_tree.c:1582` | `static void test_defer_nested_higher_z_keeps_own_turn(void **state)` |
| `test_defer_outermost_root_and_negative_z` | function | `tests/test_box_tree.c:1558` | `static void test_defer_outermost_root_and_negative_z(void **state)` |
| `test_defer_relative_after_abs` | function | `tests/test_box_tree.c:1482` | `static void test_defer_relative_after_abs(void **state)` |
| `test_defer_relative_before_abs_is_not_deferred` | function | `tests/test_box_tree.c:1531` | `static void test_defer_relative_before_abs_is_not_deferred(void **state)` |
| `test_defer_respects_z_order` | function | `tests/test_box_tree.c:1543` | `static void test_defer_respects_z_order(void **state)` |
| `test_defer_sticky_alone` | function | `tests/test_box_tree.c:1519` | `static void test_defer_sticky_alone(void **state)` |
| `test_defer_uses_tree_order_not_index` | function | `tests/test_box_tree.c:1635` | `static void test_defer_uses_tree_order_not_index(void **state)` |
| `test_defers_above_a_later_lower_box` | function | `tests/test_box_tree.c:1444` | `static void test_defers_above_a_later_lower_box(void **state)` |
| `test_depth_cap` | function | `tests/test_box_tree.c:475` | `static void test_depth_cap(void **state)` |
| `test_display_none_skipped` | function | `tests/test_box_tree.c:430` | `static void test_display_none_skipped(void **state)` |
| `test_fixed_pinned_absolute_is_not` | function | `tests/test_box_tree.c:956` | `static void test_fixed_pinned_absolute_is_not(void **state)` |
| `test_fixed_pinned_captured_by_transform_or_filter` | function | `tests/test_box_tree.c:966` | `static void test_fixed_pinned_captured_by_transform_or_filter(void **state)` |
| `test_fixed_pinned_fails_open` | function | `tests/test_box_tree.c:991` | `static void test_fixed_pinned_fails_open(void **state)` |
| `test_fixed_pinned_self_and_subtree` | function | `tests/test_box_tree.c:945` | `static void test_fixed_pinned_self_and_subtree(void **state)` |
| `test_flex_align_content` | function | `tests/test_box_tree.c:1225` | `static void test_flex_align_content(void **state)` |
| `test_flex_auto_margin_pushes_item` | function | `tests/test_box_tree.c:97` | `static void test_flex_auto_margin_pushes_item(void **state)` |
| `test_flex_cross_auto_margins` | function | `tests/test_box_tree.c:149` | `static void test_flex_cross_auto_margins(void **state)` |
| `test_flex_cross_axis_align` | function | `tests/test_box_tree.c:290` | `static void test_flex_cross_axis_align(void **state)` |
| `test_flex_gap_and_justify_center` | function | `tests/test_box_tree.c:165` | `static void test_flex_gap_and_justify_center(void **state)` |
| `test_flex_negative_gap` | function | `tests/test_box_tree.c:455` | `static void test_flex_negative_gap(void **state)` |
| `test_flex_nowrap_default_single_line_unchanged` | function | `tests/test_box_tree.c:203` | `static void test_flex_nowrap_default_single_line_unchanged(void **state)` |
| `test_flex_row_grow` | function | `tests/test_box_tree.c:77` | `static void test_flex_row_grow(void **state)` |
| `test_flex_row_reverse` | function | `tests/test_box_tree.c:246` | `static void test_flex_row_reverse(void **state)` |
| `test_flex_single_line_definite_height` | function | `tests/test_box_tree.c:1199` | `static void test_flex_single_line_definite_height(void **state)` |
| `test_flex_wrap_reverse_two_lines` | function | `tests/test_box_tree.c:223` | `static void test_flex_wrap_reverse_two_lines(void **state)` |
| `test_flex_wrap_row_gap_distinct_from_gap` | function | `tests/test_box_tree.c:270` | `static void test_flex_wrap_row_gap_distinct_from_gap(void **state)` |
| `test_flex_wrap_two_lines` | function | `tests/test_box_tree.c:181` | `static void test_flex_wrap_two_lines(void **state)` |
| `test_grid` | function | `tests/test_box_tree.c:347` | `static void test_grid(void **state)` |
| `test_grid_align_content` | function | `tests/test_box_tree.c:1145` | `static void test_grid_align_content(void **state)` |
| `test_grid_bad_columns` | function | `tests/test_box_tree.c:445` | `static void test_grid_bad_columns(void **state)` |
| `test_grid_column_span` | function | `tests/test_box_tree.c:386` | `static void test_grid_column_span(void **state)` |
| `test_grid_item_own_size` | function | `tests/test_box_tree.c:1326` | `static void test_grid_item_own_size(void **state)` |
| `test_grid_justify_self` | function | `tests/test_box_tree.c:1254` | `static void test_grid_justify_self(void **state)` |
| `test_grid_row_gap_distinct_from_gap` | function | `tests/test_box_tree.c:308` | `static void test_grid_row_gap_distinct_from_gap(void **state)` |
| `test_grid_row_span_alignment` | function | `tests/test_box_tree.c:1311` | `static void test_grid_row_span_alignment(void **state)` |
| `test_grid_row_span_shares` | function | `tests/test_box_tree.c:1282` | `static void test_grid_row_span_shares(void **state)` |
| `test_grid_row_tracks_definite_height` | function | `tests/test_box_tree.c:1105` | `static void test_grid_row_tracks_definite_height(void **state)` |
| `test_grid_spanning_item_fits_tracked_rows` | function | `tests/test_box_tree.c:1175` | `static void test_grid_spanning_item_fits_tracked_rows(void **state)` |
| `test_grid_weighted_tracks` | function | `tests/test_box_tree.c:368` | `static void test_grid_weighted_tracks(void **state)` |
| `test_grid_without_row_gap_falls_back_to_gap` | function | `tests/test_box_tree.c:331` | `static void test_grid_without_row_gap_falls_back_to_gap(void **state)` |
| `test_grid_zero_fr_row` | function | `tests/test_box_tree.c:117` | `static void test_grid_zero_fr_row(void **state)` |
| `test_leaf` | function | `tests/test_box_tree.c:42` | `static void test_leaf(void **state)` |
| `test_leaf_with_padding` | function | `tests/test_box_tree.c:49` | `static void test_leaf_with_padding(void **state)` |
| `test_nested_flex_in_block` | function | `tests/test_box_tree.c:406` | `static void test_nested_flex_in_block(void **state)` |
| `test_null_root` | function | `tests/test_box_tree.c:37` | `static void test_null_root(void **state)` |
| `test_oof_anchor_none_on_static_chain` | function | `tests/test_box_tree.c:1003` | `static void test_oof_anchor_none_on_static_chain(void **state)` |
| `test_oof_anchor_self` | function | `tests/test_box_tree.c:1013` | `static void test_oof_anchor_self(void **state)` |
| `test_oof_anchor_via_ancestor` | function | `tests/test_box_tree.c:1020` | `static void test_oof_anchor_via_ancestor(void **state)` |
| `test_oof_avail_stretch_and_shrink` | function | `tests/test_box_tree.c:1084` | `static void test_oof_avail_stretch_and_shrink(void **state)` |
| `test_oof_fail_open` | function | `tests/test_box_tree.c:1062` | `static void test_oof_fail_open(void **state)` |
| `test_oof_nested_absolute_anchor_vs_root` | function | `tests/test_box_tree.c:1033` | `static void test_oof_nested_absolute_anchor_vs_root(void **state)` |
| `test_oof_relative_does_not_anchor` | function | `tests/test_box_tree.c:1048` | `static void test_oof_relative_does_not_anchor(void **state)` |
| `test_positioning_absolute_against_ancestor` | function | `tests/test_box_tree.c:539` | `static void test_positioning_absolute_against_ancestor(void **state)` |
| `test_positioning_absolute_against_viewport` | function | `tests/test_box_tree.c:562` | `static void test_positioning_absolute_against_viewport(void **state)` |
| `test_positioning_doc_order_tiebreak` | function | `tests/test_box_tree.c:635` | `static void test_positioning_doc_order_tiebreak(void **state)` |
| `test_positioning_fixed_against_viewport` | function | `tests/test_box_tree.c:579` | `static void test_positioning_fixed_against_viewport(void **state)` |
| `test_positioning_nbox_cap` | function | `tests/test_box_tree.c:687` | `static void test_positioning_nbox_cap(void **state)` |
| `test_positioning_no_insets` | function | `tests/test_box_tree.c:653` | `static void test_positioning_no_insets(void **state)` |
| `test_positioning_null_args` | function | `tests/test_box_tree.c:492` | `static void test_positioning_null_args(void **state)` |
| `test_positioning_null_geometry` | function | `tests/test_box_tree.c:670` | `static void test_positioning_null_geometry(void **state)` |
| `test_positioning_relative_offset` | function | `tests/test_box_tree.c:518` | `static void test_positioning_relative_offset(void **state)` |
| `test_positioning_stacking_order` | function | `tests/test_box_tree.c:615` | `static void test_positioning_stacking_order(void **state)` |
| `test_positioning_static_unchanged` | function | `tests/test_box_tree.c:506` | `static void test_positioning_static_unchanged(void **state)` |
| `test_positioning_sticky_rests_in_the_flow` | function | `tests/test_box_tree.c:598` | `static void test_positioning_sticky_rests_in_the_flow(void **state)` |
| `test_relative_context_does_not_capture` | function | `tests/test_box_tree.c:1464` | `static void test_relative_context_does_not_capture(void **state)` |
| `test_static_position_absolute_auto_insets` | function | `tests/test_box_tree.c:711` | `static void test_static_position_absolute_auto_insets(void **state)` |
| `test_static_position_explicit_insets_win` | function | `tests/test_box_tree.c:743` | `static void test_static_position_explicit_insets_win(void **state)` |
| `test_static_position_fixed_auto_insets` | function | `tests/test_box_tree.c:727` | `static void test_static_position_fixed_auto_insets(void **state)` |
| `test_static_position_mixed_axis` | function | `tests/test_box_tree.c:764` | `static void test_static_position_mixed_axis(void **state)` |
| `test_static_position_null_arrays_legacy` | function | `tests/test_box_tree.c:804` | `static void test_static_position_null_arrays_legacy(void **state)` |
| `test_static_position_right_inset_keeps_anchor` | function | `tests/test_box_tree.c:784` | `static void test_static_position_right_inset_keeps_anchor(void **state)` |
| `test_tree_order_matches_recursive_walk` | function | `tests/test_box_tree.c:1673` | `static void test_tree_order_matches_recursive_walk(void **state)` |
| `_POSIX_C_SOURCE` | macro | `tests/test_browser.c:8` | `#define _POSIX_C_SOURCE` |
| `back` | function | `tests/test_browser.c:28` | `static browser_status back(browser_state *bs)` |
| `entry` | function | `tests/test_browser.c:542` | `* returns to the COMMITTED entry (c), with its whole history intact. */ assert_int_equal(browser_back(&bs), BROWSER_OK);` |
| `fwd` | function | `tests/test_browser.c:33` | `static browser_status fwd(browser_state *bs)` |
| `main` | function | `tests/test_browser.c:698` | `int main(void)` |
| `nav` | function | `tests/test_browser.c:23` | `static browser_status nav(browser_state *bs, const char *url)` |
| `shift_by_one` | function | `tests/test_browser.c:636` | `static char *shift_by_one(const char *t, int seal, void *ctx)` |
| `test_accepts_https_and_file` | function | `tests/test_browser.c:129` | `static void test_accepts_https_and_file(void **state)` |
| `test_back_forward_bounds` | function | `tests/test_browser.c:98` | `static void test_back_forward_bounds(void **state)` |
| `test_closed_tabs` | function | `tests/test_browser.c:400` | `static void test_closed_tabs(void **state)` |
| `test_commit_keeps_entry` | function | `tests/test_browser.c:463` | `static void test_commit_keeps_entry(void **state)` |
| `test_entry_scroll` | function | `tests/test_browser.c:580` | `static void test_entry_scroll(void **state)` |
| `test_exceptions` | function | `tests/test_browser.c:274` | `static void test_exceptions(void **state)` |
| `test_init` | function | `tests/test_browser.c:39` | `static void test_init(void **state)` |
| `test_locked_history` | function | `tests/test_browser.c:643` | `static void test_locked_history(void **state)` |
| `test_multi_step_back_is_one_pending` | function | `tests/test_browser.c:526` | `static void test_multi_step_back_is_one_pending(void **state)` |
| `test_navigate_from_middle_discards_future` | function | `tests/test_browser.c:80` | `static void test_navigate_from_middle_discards_future(void **state)` |
| `test_navigate_history` | function | `tests/test_browser.c:50` | `static void test_navigate_history(void **state)` |
| `test_navigate_replaces_pending` | function | `tests/test_browser.c:498` | `static void test_navigate_replaces_pending(void **state)` |
| `test_pending_guards_push_state` | function | `tests/test_browser.c:551` | `static void test_pending_guards_push_state(void **state)` |
| `test_push_state_rejects_and_guards` | function | `tests/test_browser.c:383` | `static void test_push_state_rejects_and_guards(void **state)` |
| `test_push_state_same_document` | function | `tests/test_browser.c:350` | `static void test_push_state_same_document(void **state)` |
| `test_redirect_moves_the_pending_entry` | function | `tests/test_browser.c:481` | `static void test_redirect_moves_the_pending_entry(void **state)` |
| `test_rejects_invalid_url` | function | `tests/test_browser.c:114` | `static void test_rejects_invalid_url(void **state)` |
| `test_set_page` | function | `tests/test_browser.c:218` | `static void test_set_page(void **state)` |
| `test_set_page_sanitizes_invalid_utf8` | function | `tests/test_browser.c:240` | `static void test_set_page_sanitizes_invalid_utf8(void **state)` |
| `test_status_toast` | function | `tests/test_browser.c:299` | `static void test_status_toast(void **state)` |
| `test_status_truncates` | function | `tests/test_browser.c:331` | `static void test_status_truncates(void **state)` |
| `test_stop_restores_history` | function | `tests/test_browser.c:435` | `static void test_stop_restores_history(void **state)` |
| `test_url_bar_editing` | function | `tests/test_browser.c:144` | `static void test_url_bar_editing(void **state)` |
| `test_url_bar_selection` | function | `tests/test_browser.c:174` | `static void test_url_bar_selection(void **state)` |
| `test_url_bar_whole_characters` | function | `tests/test_browser.c:615` | `static void test_url_bar_whole_characters(void **state)` |
| `NOW` | macro | `tests/test_cached_fetch.c:12` | `#define NOW` |
| `_GNU_SOURCE` | macro | `tests/test_cached_fetch.c:1` | `#define _GNU_SOURCE` |
| `fake_fetch` | function | `tests/test_cached_fetch.c:23` | `static sf_status fake_fetch(const char *url, sf_config *cfg, sf_response *out, int *dg, int al)` |
| `get` | function | `tests/test_cached_fetch.c:61` | `static sf_status get(const char *part, const char *url, sf_config *cfg, sf_response *r, time_t now)` |
| `main` | function | `tests/test_cached_fetch.c:173` | `int main(void)` |
| `setup` | function | `tests/test_cached_fetch.c:44` | `static int setup(void **state)` |
| `teardown` | function | `tests/test_cached_fetch.c:53` | `static int teardown(void **state)` |
| `test_miss_fetches_stores_then_fresh_hit_skips_network` | function | `tests/test_cached_fetch.c:66` | `static void test_miss_fetches_stores_then_fresh_hit_skips_network(void **state)` |
| `test_no_store_credentials_range_and_non_200_are_never_cached` | function | `tests/test_cached_fetch.c:129` | `static void test_no_store_credentials_range_and_non_200_are_never_cached(void **state)` |
| `test_non_https_url_bypasses_the_cache` | function | `tests/test_cached_fetch.c:154` | `static void test_non_https_url_bypasses_the_cache(void **state)` |
| `test_null_store_is_a_plain_fetch` | function | `tests/test_cached_fetch.c:163` | `static void test_null_store_is_a_plain_fetch(void **state)` |
| `test_partitions_isolated` | function | `tests/test_cached_fetch.c:118` | `static void test_partitions_isolated(void **state)` |
| `test_stale_entry_revalidates_and_304_serves_cached_body` | function | `tests/test_cached_fetch.c:82` | `static void test_stale_entry_revalidates_and_304_serves_cached_body(void **state)` |
| `test_stale_entry_with_new_200_replaces_the_body` | function | `tests/test_cached_fetch.c:101` | `static void test_stale_entry_with_new_200_replaces_the_body(void **state)` |
| `_GNU_SOURCE` | macro | `tests/test_canvas2d.c:4` | `#define _GNU_SOURCE` |
| `assert_px` | function | `tests/test_canvas2d.c:22` | `static void assert_px(c2d_canvas *c, int x, int y, int r, int g, int b, int a)` |
| `main` | function | `tests/test_canvas2d.c:402` | `int main(void)` |
| `mk` | function | `tests/test_canvas2d.c:29` | `static c2d_canvas *mk(uint32_t w, uint32_t h)` |
| `px` | function | `tests/test_canvas2d.c:18` | `static void px(c2d_canvas *c, int x, int y, uint8_t out[4])` |
| `set_fill` | function | `tests/test_canvas2d.c:36` | `static void set_fill(c2d_canvas *c, const char *css)` |
| `test_arc_fill` | function | `tests/test_canvas2d.c:71` | `static void test_arc_fill(void **state)` |
| `test_bounds_and_resize` | function | `tests/test_canvas2d.c:216` | `static void test_bounds_and_resize(void **state)` |
| `test_clear_rect_and_composite` | function | `tests/test_canvas2d.c:174` | `static void test_clear_rect_and_composite(void **state)` |
| `test_clip` | function | `tests/test_canvas2d.c:106` | `static void test_clip(void **state)` |
| `test_colors` | function | `tests/test_canvas2d.c:238` | `static void test_colors(void **state)` |
| `test_dash_work_is_bounded` | function | `tests/test_canvas2d.c:291` | `static void test_dash_work_is_bounded(void **state)` |
| `test_draw_image_scaled` | function | `tests/test_canvas2d.c:120` | `static void test_draw_image_scaled(void **state)` |
| `test_fill_rect_and_readback` | function | `tests/test_canvas2d.c:42` | `static void test_fill_rect_and_readback(void **state)` |
| `test_global_alpha_unpremultiplied` | function | `tests/test_canvas2d.c:56` | `static void test_global_alpha_unpremultiplied(void **state)` |
| `test_gradient_and_dash` | function | `tests/test_canvas2d.c:261` | `static void test_gradient_and_dash(void **state)` |
| `test_non_finite_is_noop` | function | `tests/test_canvas2d.c:191` | `static void test_non_finite_is_noop(void **state)` |
| `test_path_work_is_bounded` | function | `tests/test_canvas2d.c:311` | `static void test_path_work_is_bounded(void **state)` |
| `test_point_in_path` | function | `tests/test_canvas2d.c:279` | `static void test_point_in_path(void **state)` |
| `test_put_image_data_replaces` | function | `tests/test_canvas2d.c:156` | `static void test_put_image_data_replaces(void **state)` |
| `test_transform_and_state` | function | `tests/test_canvas2d.c:84` | `static void test_transform_and_state(void **state)` |
| `lay` | function | `tests/test_canvas_text.c:14` | `static int lay(const char *fam, const char *s, double px, int bold, double ls, cvt_metrics *m, fl...` |
| `main` | function | `tests/test_canvas_text.c:101` | `int main(void)` |
| `test_bidi` | function | `tests/test_canvas_text.c:73` | `static void test_bidi(void **state)` |
| `test_check` | function | `tests/test_canvas_text.c:88` | `static void test_check(void **state)` |
| `test_edges` | function | `tests/test_canvas_text.c:40` | `static void test_edges(void **state)` |
| `test_many_fallbacks` | function | `tests/test_canvas_text.c:57` | `static void test_many_fallbacks(void **state)` |
| `test_metrics` | function | `tests/test_canvas_text.c:20` | `static void test_metrics(void **state)` |
| `DAY` | macro | `tests/test_cert_log.c:14` | `#define DAY` |
| `NLOGS` | macro | `tests/test_cert_log.c:15` | `#define NLOGS` |
| `P` | macro | `tests/test_cert_log.c:152` | `#define P(life, ...)` |
| `embed` | function | `tests/test_cert_log.c:73` | `static void embed(X509 *leaf, const ident *issuer, STACK_OF(SCT) *l)` |
| `ident` | struct | `tests/test_cert_log.c:17` | `` |
| `main` | function | `tests/test_cert_log.c:205` | `int main(void)` |
| `make_ident` | function | `tests/test_cert_log.c:27` | `static ident make_ident(const char *cn, const ident *issuer, long days)` |
| `receipt` | function | `tests/test_cert_log.c:69` | `static SCT *receipt(int log, X509 *leaf, const ident *issuer, int embedded, long age_s, int leaf_...` |
| `setup` | function | `tests/test_cert_log.c:43` | `static int setup(void **st)` |
| `teardown` | function | `tests/test_cert_log.c:61` | `static int teardown(void **st)` |
| `test_compiled_list` | function | `tests/test_cert_log.c:175` | `static void test_compiled_list(void **st)` |
| `test_days_left` | function | `tests/test_cert_log.c:194` | `static void test_days_left(void **state)` |
| `test_embedded_receipts_of_a_real_shape` | function | `tests/test_cert_log.c:75` | `static void test_embedded_receipts_of_a_real_shape(void **st)` |
| `test_policy` | function | `tests/test_cert_log.c:147` | `static void test_policy(void **st)` |
| `test_receipts_of_the_connection` | function | `tests/test_cert_log.c:97` | `static void test_receipts_of_the_connection(void **st)` |
| `test_receipts_that_do_not_count` | function | `tests/test_cert_log.c:118` | `static void test_receipts_that_do_not_count(void **st)` |
| `DAY` | macro | `tests/test_cert_status.c:18` | `#define DAY` |
| `free_ident` | function | `tests/test_cert_status.c:54` | `static void free_ident(ident *id)` |
| `handshakes` | function | `tests/test_cert_status.c:219` | `static void handshakes(int version)` |
| `ident` | struct | `tests/test_cert_status.c:20` | `` |
| `judge` | function | `tests/test_cert_status.c:96` | `static cst_verdict judge(const ident *of, const unsigned char *der, size_t n)` |
| `judge_new` | function | `tests/test_cert_status.c:105` | `static cst_verdict judge_new(const ident *about, const ident *signer, int status, long from, long...` |
| `main` | function | `tests/test_cert_status.c:325` | `int main(void)` |
| `make_ident` | function | `tests/test_cert_status.c:25` | `static ident make_ident(const char *cn, long serial, const ident *issuer, int is_ca, int must)` |
| `serve_staple` | function | `tests/test_cert_status.c:170` | `static int serve_staple(SSL *ssl, void *arg)` |
| `served` | struct | `tests/test_cert_status.c:168` | `` |
| `setup` | function | `tests/test_cert_status.c:56` | `static int setup(void **st)` |
| `shake` | function | `tests/test_cert_status.c:179` | `static int shake(const ident *srv, served *s, int version, cst_refusal *refused, SSL_CTX *sctx,  ...` |
| `staple` | function | `tests/test_cert_status.c:78` | `static unsigned char *staple(const ident *about, const ident *signer, int status, long from,     ...` |
| `teardown` | function | `tests/test_cert_status.c:69` | `static int teardown(void **st)` |
| `test_foreign_or_unsigned_answers_say_nothing` | function | `tests/test_cert_status.c:128` | `static void test_foreign_or_unsigned_answers_say_nothing(void **st)` |
| `test_garbage` | function | `tests/test_cert_status.c:137` | `static void test_garbage(void **st)` |
| `test_handshake_tls12` | function | `tests/test_cert_status.c:238` | `static void test_handshake_tls12(void **st)` |
| `test_handshake_tls13` | function | `tests/test_cert_status.c:237` | `static void test_handshake_tls13(void **st)` |
| `test_judges_signed_answers` | function | `tests/test_cert_status.c:113` | `static void test_judges_signed_answers(void **st)` |
| `test_policy` | function | `tests/test_cert_status.c:153` | `static void test_policy(void **st)` |
| `test_receipts_survive_a_staple` | function | `tests/test_cert_status.c:290` | `static void test_receipts_survive_a_staple(void **st)` |
| `test_resumption_is_not_judged_again` | function | `tests/test_cert_status.c:241` | `static void test_resumption_is_not_judged_again(void **st)` |
| `test_revocation_does_not_expire_but_good_does` | function | `tests/test_cert_status.c:120` | `static void test_revocation_does_not_expire_but_good_does(void **st)` |
| `test_unpublished_certificate` | function | `tests/test_cert_status.c:263` | `static void test_unpublished_certificate(void **st)` |
| `cx` | function | `tests/test_chrome_layout.c:16` | `static double cx(chl_rect r)` |
| `cy` | function | `tests/test_chrome_layout.c:17` | `static double cy(chl_rect r)` |
| `main` | function | `tests/test_chrome_layout.c:406` | `int main(void)` |
| `overlaps` | function | `tests/test_chrome_layout.c:11` | `static int overlaps(chl_rect a, chl_rect b)` |
| `test_action_buttons` | function | `tests/test_chrome_layout.c:360` | `static void test_action_buttons(void **state)` |
| `test_bookmark_star` | function | `tests/test_chrome_layout.c:126` | `static void test_bookmark_star(void **state)` |
| `test_close_buttons` | function | `tests/test_chrome_layout.c:78` | `static void test_close_buttons(void **state)` |
| `test_csd_single_tab` | function | `tests/test_chrome_layout.c:31` | `static void test_csd_single_tab(void **state)` |
| `test_findbar` | function | `tests/test_chrome_layout.c:229` | `static void test_findbar(void **state)` |
| `test_hidden_tab_indicators` | function | `tests/test_chrome_layout.c:270` | `static void test_hidden_tab_indicators(void **state)` |
| `test_identity_labels` | function | `tests/test_chrome_layout.c:219` | `static void test_identity_labels(void **state)` |
| `test_identity_table` | function | `tests/test_chrome_layout.c:189` | `static void test_identity_table(void **state)` |
| `test_many_tabs_keep_minimum_and_drag` | function | `tests/test_chrome_layout.c:58` | `static void test_many_tabs_keep_minimum_and_drag(void **state)` |
| `test_move_index` | function | `tests/test_chrome_layout.c:342` | `static void test_move_index(void **state)` |
| `test_offer_chip` | function | `tests/test_chrome_layout.c:389` | `static void test_offer_chip(void **state)` |
| `test_rejects_bad_input` | function | `tests/test_chrome_layout.c:19` | `static void test_rejects_bad_input(void **state)` |
| `test_ssd_has_no_window_buttons` | function | `tests/test_chrome_layout.c:48` | `static void test_ssd_has_no_window_buttons(void **state)` |
| `test_tab_drop_index` | function | `tests/test_chrome_layout.c:308` | `static void test_tab_drop_index(void **state)` |
| `test_tab_fallback_title` | function | `tests/test_chrome_layout.c:149` | `static void test_tab_fallback_title(void **state)` |
| `test_tab_for_digit` | function | `tests/test_chrome_layout.c:329` | `static void test_tab_for_digit(void **state)` |
| `test_tiny_and_hostile_widths` | function | `tests/test_chrome_layout.c:170` | `static void test_tiny_and_hostile_widths(void **state)` |
| `test_toolbar_hits` | function | `tests/test_chrome_layout.c:100` | `static void test_toolbar_hits(void **state)` |
| `in` | function | `tests/test_clip_shape.c:12` | `static int in(const char *t, double w, double h, double x, double y)` |
| `main` | function | `tests/test_clip_shape.c:95` | `int main(void)` |
| `parses` | function | `tests/test_clip_shape.c:13` | `static int parses(const char *t)` |
| `test_bounds` | function | `tests/test_clip_shape.c:86` | `static void test_bounds(void **st)` |
| `test_circle_and_ellipse` | function | `tests/test_clip_shape.c:35` | `static void test_circle_and_ellipse(void **st)` |
| `test_fill_rule` | function | `tests/test_clip_shape.c:25` | `static void test_fill_rule(void **st)` |
| `test_inset` | function | `tests/test_clip_shape.c:50` | `static void test_inset(void **st)` |
| `test_polygon` | function | `tests/test_clip_shape.c:15` | `static void test_polygon(void **st)` |
| `test_rejects` | function | `tests/test_clip_shape.c:72` | `static void test_rejects(void **st)` |
| `main` | function | `tests/test_compositor.c:297` | `int main(void)` |
| `mk` | function | `tests/test_compositor.c:134` | `static cx_item mk(cx_layer layer, int z, int z_auto, size_t doc, size_t ref)` |
| `test_compare_layer_then_z_then_doc` | function | `tests/test_compositor.c:140` | `static void test_compare_layer_then_z_then_doc(void **state)` |
| `test_ink_reach` | function | `tests/test_compositor.c:233` | `static void test_ink_reach(void **state)` |
| `test_layer_float` | function | `tests/test_compositor.c:117` | `static void test_layer_float(void **state)` |
| `test_layer_inline_and_block` | function | `tests/test_compositor.c:124` | `static void test_layer_inline_and_block(void **state)` |
| `test_layer_negative_z` | function | `tests/test_compositor.c:87` | `static void test_layer_negative_z(void **state)` |
| `test_layer_positive_z` | function | `tests/test_compositor.c:94` | `static void test_layer_positive_z(void **state)` |
| `test_layer_zero_z_context` | function | `tests/test_compositor.c:101` | `static void test_layer_zero_z_context(void **state)` |

Next: [SYMBOLS_p33.md](SYMBOLS_p33.md)
