# Symbols (page 14 of 42)
Previous: [SYMBOLS_p13.md](SYMBOLS_p13.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `sf_cookie_sent_for` | function | `include/secure_fetch.h:298` | `size_t sf_cookie_sent_for(const char *url, const char *top, char *out, size_t outsz);` |
| `sf_cookie_store` | function | `include/secure_fetch.h:306` | `int sf_cookie_store(const char *line);` |
| `sf_document_url` | function | `include/secure_fetch.h:360` | `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap);` |
| `sf_get` | function | `include/secure_fetch.h:431` | `* sf_get (Zero Trust): an insecure POST is not representable. Does not follow * redirects (the caller inspects...` |
| `sf_global_init` | function | `include/secure_fetch.h:291` | `void sf_global_init(void);` |
| `sf_header_value` | function | `include/secure_fetch.h:371` | `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz);` |
| `sf_impersonate_kex_groups` | function | `include/secure_fetch.h:322` | `const char *sf_impersonate_kex_groups(void);` |
| `sf_impersonate_tls13_ciphers` | function | `include/secure_fetch.h:323` | `const char *sf_impersonate_tls13_ciphers(void);` |
| `sf_is_redirect_code` | function | `include/secure_fetch.h:354` | `int sf_is_redirect_code(long http_code);` |
| `sf_policy` | enum | `include/secure_fetch.h:55` | `` |
| `sf_proxy_type` | enum | `include/secure_fetch.h:84` | `` |
| `sf_rcache_clear` | function | `include/secure_fetch.h:483` | `void sf_rcache_clear(void);` |
| `sf_rcache_get` | function | `include/secure_fetch.h:482` | `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap);` |
| `sf_rcache_put` | function | `include/secure_fetch.h:481` | `int sf_rcache_put(const char *from, const char *to, time_t now);` |
| `sf_rcache_set_backing` | function | `include/secure_fetch.h:492` | `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx);` |
| `sf_response` | struct | `include/secure_fetch.h:189` | `` |
| `sf_response_free` | function | `include/secure_fetch.h:442` | `void sf_response_free(sf_response *resp);` |
| `sf_status` | enum | `include/secure_fetch.h:25` | `` |
| `sf_user_agent_or_default` | function | `include/secure_fetch.h:314` | `const char *sf_user_agent_or_default(const char *ua);` |
| `sf_ws` | type_alias | `include/secure_fetch.h:391` | `typedef struct sf_ws sf_ws;` |
| `sf_ws_close` | function | `include/secure_fetch.h:418` | `void sf_ws_close(sf_ws *ws);` |
| `sf_ws_fd` | function | `include/secure_fetch.h:415` | `int sf_ws_fd(const sf_ws *ws);` |
| `sf_xfer_phase` | enum | `include/secure_fetch.h:96` | `` |
| `skipped` | function | `include/secure_fetch.h:343` | `* skipped (a classical key exchange is accepted);` |
| `status` | type_alias | `include/secure_fetch.h:188` | `typedef struct sf_response { sf_status status;` |
| `validators` | function | `include/secure_fetch.h:19` | `* The security logic lives in pure validators (no I/O);` |
| `FREEDOM_SEL_SYNTAX_H` | macro | `include/sel_syntax.h:5` | `#define FREEDOM_SEL_SYNTAX_H` |
| `SX_MAX_DEPTH` | macro | `include/sel_syntax.h:11` | `#define SX_MAX_DEPTH` |
| `sx_valid` | function | `include/sel_syntax.h:14` | `int sx_valid(const char *s, size_t n);` |
| `FREEDOM_SELECT_MENU_H` | macro | `include/select_menu.h:2` | `#define FREEDOM_SELECT_MENU_H` |
| `SM_DISABLED` | macro | `include/select_menu.h:16` | `#define SM_DISABLED` |
| `SM_FLAGS` | macro | `include/select_menu.h:20` | `#define SM_FLAGS` |
| `SM_GROUP` | macro | `include/select_menu.h:17` | `#define SM_GROUP` |
| `SM_HIDDEN` | macro | `include/select_menu.h:19` | `#define SM_HIDDEN` |
| `SM_IN_GROUP` | macro | `include/select_menu.h:18` | `#define SM_IN_GROUP` |
| `SM_MAX_ROWS` | macro | `include/select_menu.h:22` | `#define SM_MAX_ROWS` |
| `SM_SELECTED` | macro | `include/select_menu.h:15` | `#define SM_SELECTED` |
| `h` | type_alias | `include/select_menu.h:55` | `typedef struct sm_box { double x, y, w, h;` |
| `sm_append` | function | `include/select_menu.h:36` | `int sm_append(sm_buf *b, unsigned flags, const char *value, size_t vlen, const char *label, size_t llen);` |
| `sm_box` | struct | `include/select_menu.h:56` | `` |
| `sm_buf` | struct | `include/select_menu.h:32` | `` |
| `sm_current` | function | `include/select_menu.h:44` | `int sm_current(const char *opts, int choice, sm_opt *out);` |
| `sm_opt` | struct | `include/select_menu.h:24` | `` |
| `sm_parse` | function | `include/select_menu.h:40` | `size_t sm_parse(const char *opts, int visible, sm_opt *out, size_t cap);` |
| `sm_pickable` | function | `include/select_menu.h:47` | `int sm_pickable(const sm_opt *o);` |
| `sm_place` | function | `include/select_menu.h:64` | `int sm_place(double ax, double ay, double aw, double ah, double want_w, size_t n, double row_h, double vx, double...` |
| `sm_row_at` | function | `include/select_menu.h:71` | `int sm_row_at(const sm_box *b, size_t n, size_t first, double px, double py);` |
| `sm_scroll` | function | `include/select_menu.h:68` | `size_t sm_scroll(const sm_box *b, size_t n, size_t first, int row);` |
| `sm_step` | function | `include/select_menu.h:51` | `int sm_step(const sm_opt *o, size_t n, int from, int dir, size_t steps);` |
| `sm_type` | function | `include/select_menu.h:54` | `int sm_type(const sm_opt *o, size_t n, int from, const char *prefix, size_t len);` |
| `FREEDOM_SETTINGS_PAGE_H` | macro | `include/settings_page.h:2` | `#define FREEDOM_SETTINGS_PAGE_H` |
| `STP_COLUMN_W` | macro | `include/settings_page.h:24` | `#define STP_COLUMN_W` |
| `STP_COMPACT_W` | macro | `include/settings_page.h:23` | `#define STP_COMPACT_W` |
| `STP_MAX_ENGINES` | macro | `include/settings_page.h:20` | `#define STP_MAX_ENGINES` |
| `STP_MAX_EXTS` | macro | `include/settings_page.h:19` | `#define STP_MAX_EXTS` |
| `STP_MAX_HOSTS` | macro | `include/settings_page.h:18` | `#define STP_MAX_HOSTS` |
| `STP_MAX_ITEMS` | macro | `include/settings_page.h:17` | `#define STP_MAX_ITEMS` |
| `STP_SIDE_NARROW` | macro | `include/settings_page.h:22` | `#define STP_SIDE_NARROW` |
| `STP_SIDE_W` | macro | `include/settings_page.h:21` | `#define STP_SIDE_W` |
| `cat` | type_alias | `include/settings_page.h:165` | `typedef struct stp_state { stp_cat cat;` |
| `h` | type_alias | `include/settings_page.h:146` | `typedef struct stp_rect { double x, y, w, h;` |
| `it` | type_alias | `include/settings_page.h:201` | `typedef struct stp_layout { stp_item it[STP_MAX_ITEMS];` |
| `kind` | type_alias | `include/settings_page.h:150` | `typedef struct stp_item { stp_kind kind;` |
| `stp_act` | enum | `include/settings_page.h:86` | `` |
| `stp_build` | function | `include/settings_page.h:210` | `void stp_build(const stp_state *s, double w, double scroll, stp_measure m, void *ctx, stp_layout *out);` |
| `stp_build_unlock` | function | `include/settings_page.h:215` | `void stp_build_unlock(const char *note, int midway, double w, double h, stp_measure m, void *ctx, stp_layout *out);` |
| `stp_cat` | enum | `include/settings_page.h:26` | `` |
| `stp_cat_name` | function | `include/settings_page.h:238` | `const char *stp_cat_name(stp_cat c);` |
| `stp_cat_title` | function | `include/settings_page.h:239` | `const char *stp_cat_title(stp_cat c);` |
| `stp_field` | enum | `include/settings_page.h:71` | `` |
| `stp_find` | function | `include/settings_page.h:225` | `int stp_find(const stp_layout *l, int act, int arg);` |
| `stp_font` | enum | `include/settings_page.h:142` | `` |
| `stp_hit` | function | `include/settings_page.h:218` | `const stp_item *stp_hit(const stp_layout *l, double x, double y);` |
| `stp_icon` | enum | `include/settings_page.h:137` | `` |
| `stp_item` | struct | `include/settings_page.h:150` | `` |
| `stp_js` | enum | `include/settings_page.h:38` | `` |
| `stp_kind` | enum | `include/settings_page.h:121` | `` |
| `stp_layout` | struct | `include/settings_page.h:202` | `` |
| `stp_line_h` | function | `include/settings_page.h:232` | `double stp_line_h(stp_font f);` |
| `stp_list` | enum | `include/settings_page.h:47` | `` |
| `stp_list_file` | function | `include/settings_page.h:242` | `const char *stp_list_file(stp_list l);` |
| `stp_lists` | enum | `include/settings_page.h:42` | `` |
| `stp_lock` | enum | `include/settings_page.h:44` | `` |
| `stp_opt` | enum | `include/settings_page.h:50` | `` |
| `stp_rect` | struct | `include/settings_page.h:147` | `` |
| `stp_state` | struct | `include/settings_page.h:165` | `` |
| `stp_step` | function | `include/settings_page.h:222` | `int stp_step(const stp_layout *l, int from, int dir);` |
| `stp_store` | enum | `include/settings_page.h:118` | `` |
| `stp_store_url` | function | `include/settings_page.h:119` | `const char *stp_store_url(int store);` |
| `stp_theme` | enum | `include/settings_page.h:37` | `` |
| `stp_wrap` | function | `include/settings_page.h:229` | `size_t stp_wrap(const char *s, double w, stp_font f, stp_measure m, void *ctx, size_t *len);` |
| `FREEDOM_SHA2_H` | macro | `include/sha2.h:2` | `#define FREEDOM_SHA2_H` |
| `SHA_MAX_DIGEST` | macro | `include/sha2.h:18` | `#define SHA_MAX_DIGEST` |
| `sha_alg` | enum | `include/sha2.h:16` | `` |
| `sha_alg_from_name` | function | `include/sha2.h:24` | `int sha_alg_from_name(const char *name, sha_alg *out);` |
| `sha_digest` | function | `include/sha2.h:28` | `int sha_digest(sha_alg alg, const void *data, size_t len, uint8_t *out);` |
| `sha_digest_len` | function | `include/sha2.h:21` | `size_t sha_digest_len(sha_alg alg);` |
| `FREEDOM_SHEET_CACHE_H` | macro | `include/sheet_cache.h:14` | `#define FREEDOM_SHEET_CACHE_H` |
| `hits` | type_alias | `include/sheet_cache.h:43` | `typedef struct shc_stats { unsigned long hits;` |
| `shc_acquire` | function | `include/sheet_cache.h:65` | `shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key);` |
| `shc_cache` | type_alias | `include/sheet_cache.h:27` | `typedef struct shc_cache shc_cache;` |
| `shc_css` | function | `include/sheet_cache.h:69` | `const css_sheet *shc_css(const shc_sheet *s);` |
| `shc_current` | function | `include/sheet_cache.h:75` | `const css_sheet *shc_current(const shc_cache *c);` |
| `shc_current_text` | function | `include/sheet_cache.h:78` | `const char *shc_current_text(const shc_cache *c, size_t *len);` |
| `shc_free` | function | `include/sheet_cache.h:60` | `void shc_free(shc_cache *c);` |
| `shc_key` | struct | `include/sheet_cache.h:37` | `` |
| `shc_new` | function | `include/sheet_cache.h:54` | `shc_cache *shc_new(size_t max_text_bytes);` |
| `shc_release` | function | `include/sheet_cache.h:72` | `void shc_release(shc_sheet *s);` |
| `shc_set_clock` | function | `include/sheet_cache.h:57` | `void shc_set_clock(shc_cache *c, uint64_t (*now_us)(void));` |
| `shc_sheet` | type_alias | `include/sheet_cache.h:29` | `typedef struct shc_sheet shc_sheet;` |
| `shc_stats` | struct | `include/sheet_cache.h:44` | `` |
| `shc_stats_get` | function | `include/sheet_cache.h:81` | `void shc_stats_get(const shc_cache *c, shc_stats *out);` |
| `FREEDOM_SHM_SLOTS_H` | macro | `include/shm_slots.h:2` | `#define FREEDOM_SHM_SLOTS_H` |
| `SS_COUNT` | macro | `include/shm_slots.h:17` | `#define SS_COUNT` |
| `busy` | type_alias | `include/shm_slots.h:18` | `typedef struct ss_state { int busy[SS_COUNT];` |
| `ss_committed` | function | `include/shm_slots.h:41` | `static inline void ss_committed(ss_state *s, int i)` |
| `ss_init` | function | `include/shm_slots.h:24` | `static inline void ss_init(ss_state *s)` |
| `ss_released` | function | `include/shm_slots.h:49` | `static inline int ss_released(ss_state *s, int i)` |
| `ss_state` | struct | `include/shm_slots.h:19` | `` |
| `FREEDOM_SMOOTH_SCROLL_H` | macro | `include/smooth_scroll.h:2` | `#define FREEDOM_SMOOTH_SCROLL_H` |
| `from` | type_alias | `include/smooth_scroll.h:17` | `typedef struct sms_state { double from;` |
| `sms_active` | function | `include/smooth_scroll.h:32` | `int sms_active(const sms_state *s);` |
| `sms_goal` | function | `include/smooth_scroll.h:31` | `double sms_goal(const sms_state *s);` |
| `sms_init` | function | `include/smooth_scroll.h:27` | `void sms_init(sms_state *s, double pos);` |
| `sms_jump` | function | `include/smooth_scroll.h:28` | `void sms_jump(sms_state *s, double pos);` |
| `sms_retarget` | function | `include/smooth_scroll.h:29` | `void sms_retarget(sms_state *s, double target, double now_ms, double dur_ms);` |
| `sms_sample` | function | `include/smooth_scroll.h:30` | `double sms_sample(sms_state *s, double now_ms);` |
| `sms_state` | struct | `include/smooth_scroll.h:18` | `` |
| `FREEDOM_SRI_H` | macro | `include/sri.h:2` | `#define FREEDOM_SRI_H` |
| `SRI_REFUSED` | macro | `include/sri.h:16` | `#define SRI_REFUSED` |
| `sri_hash_ok` | function | `include/sri.h:19` | `int sri_hash_ok(const char *tok, size_t n, const void *data, size_t len);` |
| `sri_ok` | function | `include/sri.h:22` | `int sri_ok(const char *integrity, const void *data, size_t len);` |
| `FREEDOM_STYLE_SET_H` | macro | `include/style_set.h:2` | `#define FREEDOM_STYLE_SET_H` |
| `sts_keep_mask` | function | `include/style_set.h:13` | `size_t sts_keep_mask(const char *const *txt, const size_t *len, size_t n, unsigned char *keep);` |
| `SQB_MAX_JOBS` | macro | `include/subreq_batch.h:16` | `#define SQB_MAX_JOBS` |
| `SUBREQ_BATCH_H` | macro | `include/subreq_batch.h:10` | `#define SUBREQ_BATCH_H` |
| `ok` | type_alias | `include/subreq_batch.h:26` | `typedef struct sqb_res { int ok;` |
| `sqb` | type_alias | `include/subreq_batch.h:37` | `typedef struct sqb sqb;` |
| `sqb_abandon` | function | `include/subreq_batch.h:46` | `void sqb_abandon(sqb *b);` |
| `sqb_count` | function | `include/subreq_batch.h:51` | `size_t sqb_count(const sqb *b);` |
| `sqb_free` | function | `include/subreq_batch.h:67` | `void sqb_free(sqb *b);` |
| `sqb_new` | function | `include/subreq_batch.h:40` | `sqb *sqb_new(int max_threads, sqb_run_fn run, void *ctx);` |
| `sqb_new_owned` | function | `include/subreq_batch.h:43` | `sqb *sqb_new_owned(int max_threads, sqb_run_fn run, void *ctx, void (*free_ctx)(void *));` |
| `sqb_remove` | function | `include/subreq_batch.h:62` | `void sqb_remove(sqb *b, const size_t *idx, size_t k);` |
| `sqb_req` | struct | `include/subreq_batch.h:18` | `` |
| `sqb_res` | struct | `include/subreq_batch.h:26` | `` |
| `sqb_reset` | function | `include/subreq_batch.h:64` | `void sqb_reset(sqb *b);` |
| `sqb_result` | function | `include/subreq_batch.h:55` | `const sqb_res *sqb_result(const sqb *b, size_t i);` |
| `sqb_submit` | function | `include/subreq_batch.h:50` | `int sqb_submit(sqb *b, int refused, const sqb_req *req);` |
| `sqb_wait_all` | function | `include/subreq_batch.h:53` | `void sqb_wait_all(sqb *b);` |
| `sqb_wait_ready` | function | `include/subreq_batch.h:59` | `size_t sqb_wait_ready(sqb *b, long wait_ms, size_t *idx, size_t cap);` |
| `FREEDOM_SVG_PAINT_H` | macro | `include/svg_paint.h:2` | `#define FREEDOM_SVG_PAINT_H` |
| `svp_draw` | function | `include/svg_paint.h:31` | `void svp_draw(cairo_t *cr, const sv_image *img, double x, double y, double w, double h, int current_rgb);` |
| `svp_draw_images` | function | `include/svg_paint.h:45` | `void svp_draw_images(cairo_t *cr, const sv_image *img, double x, double y, double w, double h, int current_rgb, int...` |
| `way` | function | `include/svg_paint.h:35` | `* worker rasterizes SVG images this way (spec/svg_raster.md section 3): drawing text * would open fontconfig, i.e....` |
| `FREEDOM_SVG_RASTER_H` | macro | `include/svg_raster.h:2` | `#define FREEDOM_SVG_RASTER_H` |
| `SR_MAX_DIM` | macro | `include/svg_raster.h:25` | `#define SR_MAX_DIM` |
| `SR_MAX_IMAGES` | macro | `include/svg_raster.h:23` | `#define SR_MAX_IMAGES` |
| `SR_MIN_RASTER` | macro | `include/svg_raster.h:26` | `#define SR_MIN_RASTER` |
| `SR_SNIFF_MAX` | macro | `include/svg_raster.h:24` | `#define SR_SNIFF_MAX` |
| `sr_sniff` | function | `include/svg_raster.h:30` | `int sr_sniff(const uint8_t *bytes, size_t len);` |
| `FREEDOM_SVG_RENDER_H` | macro | `include/svg_render.h:2` | `#define FREEDOM_SVG_RENDER_H` |
| `SV_DEFAULT_H` | macro | `include/svg_render.h:51` | `#define SV_DEFAULT_H` |
| `SV_DEFAULT_W` | macro | `include/svg_render.h:50` | `#define SV_DEFAULT_W` |
| `SV_MAX_BOX` | macro | `include/svg_render.h:49` | `#define SV_MAX_BOX` |
| `SV_MAX_CLIPS` | macro | `include/svg_render.h:41` | `#define SV_MAX_CLIPS` |
| `SV_MAX_DASHES` | macro | `include/svg_render.h:85` | `#define SV_MAX_DASHES` |
| `SV_MAX_DEPTH` | macro | `include/svg_render.h:36` | `#define SV_MAX_DEPTH` |
| `SV_MAX_GRADS` | macro | `include/svg_render.h:39` | `#define SV_MAX_GRADS` |
| `SV_MAX_HREF` | macro | `include/svg_render.h:42` | `#define SV_MAX_HREF` |
| `SV_MAX_IDS` | macro | `include/svg_render.h:38` | `#define SV_MAX_IDS` |
| `SV_MAX_INPUT` | macro | `include/svg_render.h:45` | `#define SV_MAX_INPUT` |
| `SV_MAX_POINTS` | macro | `include/svg_render.h:34` | `#define SV_MAX_POINTS` |
| `SV_MAX_SEGS` | macro | `include/svg_render.h:35` | `#define SV_MAX_SEGS` |
| `SV_MAX_SHAPES` | macro | `include/svg_render.h:33` | `#define SV_MAX_SHAPES` |
| `SV_MAX_STOPS` | macro | `include/svg_render.h:40` | `#define SV_MAX_STOPS` |
| `SV_MAX_USE` | macro | `include/svg_render.h:43` | `#define SV_MAX_USE` |
| `SV_MAX_VISITS` | macro | `include/svg_render.h:44` | `#define SV_MAX_VISITS` |
| `SV_TEXT_MAX` | macro | `include/svg_render.h:37` | `#define SV_TEXT_MAX` |
| `against` | function | `include/svg_render.h:171` | `* that box IS the viewport a percentage or a <symbol> measures against (SVG 2 8.9), and only the * layout knows it....` |
| `asks` | function | `include/svg_render.h:177` | `* preserveAspectRatio asks (SVG 2 8.6): meet = all of the viewBox shows, slice = it covers the box, * none = each...` |
| `count` | type_alias | `include/svg_render.h:132` | `typedef struct sv_clip { size_t first, count;` |
| `height` | type_alias | `include/svg_render.h:138` | `typedef struct sv_image { double width, height;` |
| `kind` | type_alias | `include/svg_render.h:86` | `typedef struct sv_shape { int kind;` |
| `opacity` | type_alias | `include/svg_render.h:117` | `typedef struct sv_stop { double offset, opacity;` |
| `sv_clip` | struct | `include/svg_render.h:132` | `` |
| `sv_grad` | struct | `include/svg_render.h:122` | `` |
| `sv_image` | struct | `include/svg_render.h:139` | `` |
| `sv_seg` | struct | `include/svg_render.h:75` | `` |
| `sv_shape` | struct | `include/svg_render.h:86` | `` |
| `sv_shape_kind` | enum | `include/svg_render.h:53` | `` |
| `sv_status` | enum | `include/svg_render.h:26` | `` |
| `sv_stop` | struct | `include/svg_render.h:118` | `` |
| `sv_verb` | enum | `include/svg_render.h:68` | `` |
| `user_space` | type_alias | `include/svg_render.h:122` | `typedef struct sv_grad { int radial, user_space;` |
| `verb` | type_alias | `include/svg_render.h:74` | `typedef struct sv_seg { int verb;` |
| `FREEDOM_TAB_H` | macro | `include/tab.h:2` | `#define FREEDOM_TAB_H` |
| `TAB_ANCHOR_REPLACE` | macro | `include/tab.h:604` | `#define TAB_ANCHOR_REPLACE` |
| `TAB_JOB_INPUT` | macro | `include/tab.h:400` | `#define TAB_JOB_INPUT` |
| `TAB_MAX_COOKIES` | macro | `include/tab.h:412` | `#define TAB_MAX_COOKIES` |
| `TAB_MAX_FRAME_NAMES` | macro | `include/tab.h:450` | `#define TAB_MAX_FRAME_NAMES` |
| `TAB_MAX_INPUT` | macro | `include/tab.h:207` | `#define TAB_MAX_INPUT` |
| `TAB_MAX_OPENS` | macro | `include/tab.h:105` | `#define TAB_MAX_OPENS` |
| `TAB_POINTER_LEFT_PAGE` | macro | `include/tab.h:527` | `#define TAB_POINTER_LEFT_PAGE` |
| `bytes` | function | `include/tab.h:345` | `* so the parent can retain the bytes (spec/webfont.md b3b feeds them to the * @font-face loader as extern sheets)....` |
| `cvt_metrics` | struct | `include/tab.h:260` | `` |
| `cvt_req` | struct | `include/tab.h:259` | `` |
| `decode` | function | `include/tab.h:625` | `* could not decode (caller shows the placeholder), which is not a transport error. * TAB_ERR_* is reserved for...` |
| `exclusively` | function | `include/tab.h:425` | `* exclusively (tab_subreq_permitted). Default 0: zero fetches, Privacy by Default. */ void tab_set_css_allowed(tab...` |
| `free_ctx` | function | `include/tab.h:361` | `* free_ctx(ctx) (may be NULL) runs once the tab is closed AND its last abandoned request ended, * so the fetcher may...` |
| `granted` | function | `include/tab.h:573` | `* granted (allow.conf AND js.conf);` |
| `kind` | type_alias | `include/tab.h:96` | `typedef struct tab_ws_op { int kind;` |
| `kind` | type_alias | `include/tab.h:592` | `typedef struct tab_anchor { int kind;` |
| `load` | function | `include/tab.h:444` | `* trusted load (net granted). */ void tab_set_frame_id(tab *t, int id);` |
| `mf_set` | struct | `include/tab.h:274` | `` |
| `mpc_set` | struct | `include/tab.h:277` | `` |
| `network` | function | `include/tab.h:410` | `* only for a load granted network (allow.conf AND js.conf). Called from the thread running the * operation. NULL...` |
| `none` | function | `include/tab.h:373` | `* worker sent carries none (tab_page.unchanged) -- on a live page that is almost every tick. * The caller must then...` |
| `one` | function | `include/tab.h:602` | `* history entry with push_url instead of adding one (location.replace('#x'), a fragment * set while the document...` |
| `origin` | function | `include/tab.h:417` | `* the page origin (and the tab) (web_storage snapshot, copied). Used only when the load is trusted * (net granted);` |
| `out_status` | function | `include/tab.h:248` | `* On success return 0 and set *out_status (HTTP status), *out_body / *out_body_len * (malloc'd response bytes, tab...` |
| `popstate` | function | `include/tab.h:580` | `* popstate (+ hashchange) and re-derives the view like a click. */ tab_status tab_popstate(tab *t, int index...` |
| `preorder` | function | `include/tab.h:585` | `* preorder (out->nsub handles) followed by the elements after it, at most * ANC_MAX_HANDLES -- live DOM handles, the...` |
| `replace` | type_alias | `include/tab.h:58` | `typedef struct tab_hist_op { int replace;` |
| `returned` | function | `include/tab.h:574` | `* returned (the page keeps its zeros). The worker re-checks the same condition. * g must be finished (jg_finish). */...` |
| `string` | function | `include/tab.h:531` | `* event_type is a JS event type string (e.g. "mouseover", "mouseout", "mousemove", * "mouseenter", "mouseleave"...` |
| `tab` | type_alias | `include/tab.h:50` | `typedef struct tab tab;` |
| `tab_alive` | function | `include/tab.h:638` | `int tab_alive(const tab *t);` |
| `tab_anchor` | struct | `include/tab.h:592` | `` |
| `tab_anchor_free` | function | `include/tab.h:607` | `void tab_anchor_free(tab_anchor *a);` |
| `tab_async_busy` | function | `include/tab.h:395` | `int tab_async_busy(const tab *t);` |
| `tab_async_done` | function | `include/tab.h:396` | `int tab_async_done(const tab *t);` |
| `tab_async_fd` | function | `include/tab.h:389` | `* the completion is signalled on tab_async_fd (readable). The pipe to the worker is a single * channel, so EVERY...` |
| `tab_child_pid` | function | `include/tab.h:641` | `pid_t tab_child_pid(const tab *t);` |
| `tab_close` | function | `include/tab.h:658` | `void tab_close(tab *t);` |
| `tab_csp` | function | `include/tab.h:313` | `const char *tab_csp(const tab *t);` |
| `tab_debug_must_go` | function | `include/tab.h:673` | `int tab_debug_must_go(tab *t);` |
| `tab_dispose` | function | `include/tab.h:654` | `void tab_dispose(tab *t);` |
| `tab_eval_result` | struct | `include/tab.h:184` | `` |
| `tab_eval_result_free` | function | `include/tab.h:664` | `void tab_eval_result_free(tab_eval_result *r);` |
| `tab_grant_file` | function | `include/tab.h:467` | `size_t tab_grant_file(tab *t, const char *path, char *out, size_t cap);` |
| `tab_hist_op` | struct | `include/tab.h:58` | `` |
| `tab_image` | struct | `include/tab.h:197` | `` |
| `tab_image_free` | function | `include/tab.h:676` | `void tab_image_free(tab_image *img);` |
| `tab_inflight_request_headers` | function | `include/tab.h:326` | `const char *tab_inflight_request_headers(void);` |
| `tab_is_apart` | function | `include/tab.h:306` | `int tab_is_apart(const tab *t);` |
| `tab_is_opaque` | function | `include/tab.h:307` | `int tab_is_opaque(const tab *t);` |
| `tab_last_phases` | function | `include/tab.h:479` | `void tab_last_phases(const tab *t, uint64_t us[TAB_PH_N]);` |
| `tab_last_subreq_stats` | function | `include/tab.h:474` | `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us);` |
| `tab_open` | function | `include/tab.h:215` | `* and reaches tab_open (the app and the test harness) must call this first. */ void tab_worker_dispatch(int argc...` |
| `tab_page` | struct | `include/tab.h:110` | `` |
| `tab_page_drop_opens` | function | `include/tab.h:663` | `void tab_page_drop_opens(tab_page *p);` |
| `tab_page_free` | function | `include/tab.h:661` | `void tab_page_free(tab_page *p);` |
| `tab_page_keep_view` | function | `include/tab.h:380` | `void tab_page_keep_view(tab_page *prev, tab_page *next);` |
| `tab_parse_worker_args` | function | `include/tab.h:222` | `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd);` |
| `tab_prewarm` | function | `include/tab.h:231` | `void tab_prewarm(void);` |
| `tab_prewarmed` | function | `include/tab.h:234` | `int tab_prewarmed(void);` |
| `tab_prewarmed_pid` | function | `include/tab.h:237` | `int tab_prewarmed_pid(void);` |
| `tab_referrer_policy` | function | `include/tab.h:301` | `int tab_referrer_policy(const tab *t);` |
| `tab_report_final_url` | function | `include/tab.h:331` | `void tab_report_final_url(const char *url);` |
| `tab_report_response_headers` | function | `include/tab.h:337` | `void tab_report_response_headers(const char *lines);` |
| `tab_set_cancel` | function | `include/tab.h:645` | `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx);` |
| `tab_set_cookie_jar` | function | `include/tab.h:414` | `void tab_set_cookie_jar(tab *t, tab_cookie_fn fn, const char *top);` |
| `tab_set_csp` | function | `include/tab.h:311` | `int tab_set_csp(tab *t, const char *list);` |
| `tab_set_css_sink` | function | `include/tab.h:354` | `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx);` |
| `tab_set_debugger` | function | `include/tab.h:672` | `void tab_set_debugger(tab *t, tab_pause_fn pause, tab_poke_fn poke, void *ctx);` |
| `tab_set_extensions` | function | `include/tab.h:468` | `void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len);` |
| `tab_set_fetcher` | function | `include/tab.h:321` | `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx);` |
| `tab_set_frame_names` | function | `include/tab.h:451` | `void tab_set_frame_names(tab *t, const char *names);` |
| `tab_set_has_opener` | function | `include/tab.h:455` | `void tab_set_has_opener(tab *t, int on);` |
| `tab_set_identity` | function | `include/tab.h:460` | `void tab_set_identity(tab *t, const char *serialized);` |
| `tab_set_layout` | function | `include/tab.h:269` | `void tab_set_layout(tab *t, tab_layout_fn fn, void *ctx);` |
| `tab_set_media_decoder` | function | `include/tab.h:279` | `void tab_set_media_decoder(tab *t, tab_media_fn fn, tab_pcm_fn pcm);` |
| `tab_set_mse` | function | `include/tab.h:286` | `void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *));` |
| `tab_set_net_allowed` | function | `include/tab.h:369` | `void tab_set_net_allowed(tab *t, int allowed);` |
| `tab_set_op_net_budget_ms` | function | `include/tab.h:384` | `void tab_set_op_net_budget_ms(tab *t, int ms);` |
| `tab_set_preview` | function | `include/tab.h:650` | `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx);` |
| `tab_set_standing` | function | `include/tab.h:305` | `void tab_set_standing(tab *t, int opaque, int apart);` |
| `tab_set_storage` | function | `include/tab.h:419` | `void tab_set_storage(tab *t, wst_area area, const char *blob, size_t len);` |
| `tab_set_text` | function | `include/tab.h:263` | `void tab_set_text(tab *t, tab_text_fn fn);` |
| `tab_set_viewport` | function | `include/tab.h:436` | `void tab_set_viewport(tab *t, int w, int h);` |
| `tab_set_viewport_w` | function | `include/tab.h:432` | `void tab_set_viewport_w(tab *t, int px);` |
| `tab_set_webgl` | function | `include/tab.h:292` | `int tab_set_webgl(tab *t, int on, const char *exe);` |
| `tab_shutdown_spare` | function | `include/tab.h:240` | `void tab_shutdown_spare(void);` |
| `tab_status` | enum | `include/tab.h:35` | `` |
| `tab_stored` | struct | `include/tab.h:108` | `` |
| `tab_subreq_permitted` | function | `include/tab.h:484` | `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);` |
| `tab_take_final_url` | function | `include/tab.h:332` | `char *tab_take_final_url(void);` |
| `tab_take_response_headers` | function | `include/tab.h:341` | `char *tab_take_response_headers(void);` |
| `tab_watch_response_headers` | function | `include/tab.h:340` | `void tab_watch_response_headers(void);` |
| `tab_worker_dispatch` | function | `include/tab.h:211` | `* Call tab_worker_dispatch(argc, argv) as the FIRST thing in main(): if argv is the * internal "--tab-worker <rfd>...` |
| `tab_ws_event_kind` | enum | `include/tab.h:84` | `` |
| `tab_ws_kind` | enum | `include/tab.h:65` | `` |
| `tab_ws_op` | struct | `include/tab.h:97` | `` |
| `them` | function | `include/tab.h:295` | `* the document admits them (csp_headers_inline_attr_ok). Off by default: they are removed. */ void...` |
| `video` | function | `include/tab.h:316` | `* each one a second time to look for a video (a one-time frame URL would be spent twice). */ void...` |
| `view` | function | `include/tab.h:492` | `* <noscript> handling in the built view (off => fallback shown, on => suppressed) * and is where allowlisted...` |
| `width` | type_alias | `include/tab.h:197` | `typedef struct tab_image { uint32_t width;` |
| `wins` | function | `include/tab.h:299` | `* its <meta> wins (spec/req_meta.md). tab_referrer_policy: what rules the document it holds. */ void...` |
| `FREEDOM_TABLE_LAYOUT_H` | macro | `include/table_layout.h:11` | `#define FREEDOM_TABLE_LAYOUT_H` |
| `TL_MAX_COLS` | macro | `include/table_layout.h:20` | `#define TL_MAX_COLS` |
| `TL_PER_MILLE` | macro | `include/table_layout.h:26` | `#define TL_PER_MILLE` |
| `TL_WIDTH_MAX` | macro | `include/table_layout.h:23` | `#define TL_WIDTH_MAX` |
| `col` | type_alias | `include/table_layout.h:27` | `typedef struct tl_cell { int col;` |
| `height` | function | `include/table_layout.h:68` | `* in proportion to their height (evenly when they are all empty) and the gaps stay. fixed[k] says * that cell k...` |
| `percentage` | function | `include/table_layout.h:52` | `* percentage (a spanning cell shares it evenly);` |
| `px` | function | `include/table_layout.h:41` | `* px (< 0 = auto: the table is as wide as its content, capped at avail). gap is the space * between adjacent...` |
| `tl_cell` | struct | `include/table_layout.h:28` | `` |
| `tl_columns_fixed` | function | `include/table_layout.h:56` | `double tl_columns_fixed(const tl_cell *cells, size_t n, size_t ncols, double gap, double table_w, double *out);` |
| `tl_fill_rows` | function | `include/table_layout.h:72` | `double tl_fill_rows(const double *y, const double *h, const unsigned char *fixed, size_t n, double gap, double...` |
| `tl_intrinsic` | function | `include/table_layout.h:62` | `void tl_intrinsic(const tl_cell *cells, size_t n, size_t ncols, double gap, double *min_total, double *max_total);` |
| `FREEDOM_TEXT_CASE_H` | macro | `include/text_case.h:2` | `#define FREEDOM_TEXT_CASE_H` |
| `TC_SMALLCAPS_SCALE` | macro | `include/text_case.h:15` | `#define TC_SMALLCAPS_SCALE` |
| `cp` | function | `include/text_case.h:19` | `* cp (identity otherwise), so a transformed text keeps its length. */ uint32_t tc_upper(uint32_t cp);` |
| `tc_is_lower` | function | `include/text_case.h:24` | `int tc_is_lower(uint32_t cp);` |
| `tc_lower` | function | `include/text_case.h:21` | `uint32_t tc_lower(uint32_t cp);` |
| `tc_run` | struct | `include/text_case.h:33` | `` |
| `tc_smallcaps_runs` | function | `include/text_case.h:41` | `size_t tc_smallcaps_runs(const char *s, size_t n, int all, tc_run *out, size_t cap);` |
| `tc_transform` | function | `include/text_case.h:29` | `size_t tc_transform(const char *s, size_t n, int transform, int word_start, char *out, size_t cap);` |
| `FREEDOM_TEXT_CODEC_H` | macro | `include/text_codec.h:6` | `#define FREEDOM_TEXT_CODEC_H` |
| `ignore_bom` | type_alias | `include/text_codec.h:19` | `typedef struct tcd_state { uint8_t enc, fatal, ignore_bom;` |
| `tcd_encoding` | enum | `include/text_codec.h:15` | `` |
| `tcd_name` | function | `include/text_codec.h:29` | `const char *tcd_name(tcd_encoding e);` |
| `tcd_scrub` | function | `include/text_codec.h:36` | `void tcd_scrub(char *utf8, size_t n);` |
| `tcd_state` | struct | `include/text_codec.h:19` | `` |
| `tcd_status` | enum | `include/text_codec.h:16` | `` |
| `FREEDOM_TEXT_SELECT_H` | macro | `include/text_select.h:6` | `#define FREEDOM_TEXT_SELECT_H` |
| `TXS_NONE` | macro | `include/text_select.h:14` | `#define TXS_NONE` |
| `TXS_REBASE_MAX` | macro | `include/text_select.h:15` | `#define TXS_REBASE_MAX` |
| `focus` | type_alias | `include/text_select.h:28` | `typedef struct txs_sel { txs_pos anchor, focus;` |
| `h` | type_alias | `include/text_select.h:32` | `typedef struct txs_piece { double x, y, w, h;` |
| `off` | type_alias | `include/text_select.h:26` | `typedef struct txs_pos { size_t block, off;` |
| `txs_all` | function | `include/text_select.h:50` | `int txs_all(const txs_block *b, size_t n, txs_pos *s, txs_pos *e);` |
| `txs_block` | struct | `include/text_select.h:18` | `` |
| `txs_cmp` | function | `include/text_select.h:39` | `int txs_cmp(txs_pos a, txs_pos b);` |
| `txs_nearest` | function | `include/text_select.h:45` | `size_t txs_nearest(const txs_piece *p, size_t n, double x, double y);` |
| `txs_order` | function | `include/text_select.h:42` | `int txs_order(const txs_sel *sel, txs_pos *s, txs_pos *e);` |
| `txs_para` | function | `include/text_select.h:49` | `int txs_para(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e);` |
| `txs_piece` | struct | `include/text_select.h:32` | `` |
| `txs_pos` | struct | `include/text_select.h:27` | `` |
| `txs_rebase` | function | `include/text_select.h:57` | `int txs_rebase(const txs_block *b, size_t n, const char *want, size_t wlen, long node, txs_pos *s, txs_pos *e);` |
| `txs_sel` | struct | `include/text_select.h:28` | `` |
| `txs_text` | function | `include/text_select.h:53` | `size_t txs_text(const txs_block *b, size_t n, txs_pos s, txs_pos e, char *out, size_t cap);` |
| `txs_word` | function | `include/text_select.h:48` | `int txs_word(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e);` |
| `FREEDOM_TEXT_SHAPE_H` | macro | `include/text_shape.h:19` | `#define FREEDOM_TEXT_SHAPE_H` |
| `TSH_COVER_EMOJI` | macro | `include/text_shape.h:154` | `#define TSH_COVER_EMOJI` |
| `TSH_FAMILY_MAX` | macro | `include/text_shape.h:48` | `#define TSH_FAMILY_MAX` |
| `TSH_LOCAL_FAMILIES` | macro | `include/text_shape.h:47` | `#define TSH_LOCAL_FAMILIES` |
| `TSH_LOCAL_LISTS` | macro | `include/text_shape.h:46` | `#define TSH_LOCAL_LISTS` |
| `TSH_MAX_GLYPHS` | macro | `include/text_shape.h:77` | `#define TSH_MAX_GLYPHS` |
| `TSH_MAX_TEXT` | macro | `include/text_shape.h:78` | `#define TSH_MAX_TEXT` |
| `content` | function | `include/text_shape.h:11` | `* TEXT is hostile remote content (sanitised UTF-8) and is fuzzed (make fuzz-tsh);` |
| `end` | type_alias | `include/text_shape.h:149` | `typedef struct tsh_run { size_t start, end;` |
| `family` | type_alias | `include/text_shape.h:33` | `typedef struct tsh_font { int family;` |
| `form` | function | `include/text_shape.h:153` | `* form (spec/text_shape.md 8b). */ #define TSH_COVER_EMOJI 0x80000000u /* Splits [text,len) into maximal runs of one...` |
| `origin` | function | `include/text_shape.h:92` | `* glyphs are written with positions relative to origin (0,0) on the baseline, * and *out_adv holds the total pen...` |
| `tsh_face` | function | `include/text_shape.h:144` | `cairo_font_face_t *tsh_face(const tsh_font *f);` |
| `tsh_face_generation` | function | `include/text_shape.h:126` | `unsigned tsh_face_generation(void);` |
| `tsh_family_is_generic` | function | `include/text_shape.h:52` | `int tsh_family_is_generic(const char *name);` |
| `tsh_font` | struct | `include/text_shape.h:33` | `` |
| `tsh_forget_text` | function | `include/text_shape.h:164` | `void tsh_forget_text(void);` |
| `tsh_local_handle` | function | `include/text_shape.h:75` | `int tsh_local_handle(const char *list);` |
| `tsh_measure` | function | `include/text_shape.h:101` | `double tsh_measure(const tsh_font *f, double px, const char *text, size_t len);` |
| `tsh_pick_family` | function | `include/text_shape.h:68` | `const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong, size_t n, int...` |
| `tsh_ready` | function | `include/text_shape.h:89` | `int tsh_ready(void);` |
| `tsh_run` | struct | `include/text_shape.h:149` | `` |
| `tsh_shutdown` | function | `include/text_shape.h:167` | `void tsh_shutdown(void);` |
| `tsh_status` | enum | `include/text_shape.h:80` | `` |
| `tsh_webfont_clear` | function | `include/text_shape.h:130` | `void tsh_webfont_clear(void);` |
| `tsh_webfont_register` | function | `include/text_shape.h:114` | `int tsh_webfont_register(const char *name, const unsigned char *bytes, size_t nbytes, int bold, int italic);` |
| `tsh_webfont_register_weight` | function | `include/text_shape.h:119` | `int tsh_webfont_register_weight(const char *name, const unsigned char *bytes, size_t nbytes, int bold, int italic...` |
| `tsh_webset` | type_alias | `include/text_shape.h:134` | `typedef struct tsh_webset tsh_webset;` |
| `tsh_webset_free` | function | `include/text_shape.h:137` | `void tsh_webset_free(tsh_webset *s);` |
| `tsh_webset_new` | function | `include/text_shape.h:135` | `tsh_webset *tsh_webset_new(void);` |
| `tsh_webset_use` | function | `include/text_shape.h:136` | `tsh_webset *tsh_webset_use(tsh_webset *s);` |
| `wins` | function | `include/text_shape.h:58` | `* the first name the resolver accepts wins (returns 1, family in out). Pure: the * resolver is injected (fontconfig...` |
| `FREEDOM_TEXTFIELD_H` | macro | `include/textfield.h:8` | `#define FREEDOM_TEXTFIELD_H` |
| `TF_MAX` | macro | `include/textfield.h:16` | `#define TF_MAX` |
| `TF_SECRET_MAX` | macro | `include/textfield.h:19` | `#define TF_SECRET_MAX` |
| `TF_UNDO_MAX` | macro | `include/textfield.h:17` | `#define TF_UNDO_MAX` |
| `tf_backspace` | function | `include/textfield.h:56` | `void tf_backspace(tf_field *f);` |
| `tf_clear` | function | `include/textfield.h:49` | `void tf_clear(tf_field *f);` |
| `tf_cursor` | function | `include/textfield.h:79` | `size_t tf_cursor(const tf_field *f);` |
| `tf_delete` | function | `include/textfield.h:57` | `void tf_delete(tf_field *f);` |
| `tf_edge` | function | `include/textfield.h:63` | `void tf_edge(tf_field *f, int dir, int extend);` |
| `tf_end` | function | `include/textfield.h:66` | `void tf_end(tf_field *f);` |
| `tf_field` | struct | `include/textfield.h:24` | `` |
| `tf_free` | function | `include/textfield.h:44` | `void tf_free(tf_field *f);` |
| `tf_history` | struct | `include/textfield.h:21` | `` |
| `tf_home` | function | `include/textfield.h:65` | `void tf_home(tf_field *f);` |
| `tf_init` | function | `include/textfield.h:43` | `void tf_init(tf_field *f);` |
| `tf_len` | function | `include/textfield.h:78` | `size_t tf_len(const tf_field *f);` |
| `tf_move` | function | `include/textfield.h:60` | `void tf_move(tf_field *f, long delta);` |
| `tf_pick_word` | function | `include/textfield.h:68` | `void tf_pick_word(tf_field *f, size_t pos);` |
| `tf_redo` | function | `include/textfield.h:75` | `int tf_redo(tf_field *f);` |
| `tf_select_all` | function | `include/textfield.h:67` | `void tf_select_all(tf_field *f);` |
| `tf_selection` | function | `include/textfield.h:71` | `int tf_selection(const tf_field *f, size_t *a, size_t *b);` |
| `tf_status` | enum | `include/textfield.h:36` | `` |
| `tf_step` | function | `include/textfield.h:61` | `void tf_step(tf_field *f, long delta, int extend);` |
| `tf_take` | function | `include/textfield.h:45` | `void tf_take(tf_field *dst, tf_field *src);` |
| `tf_text` | function | `include/textfield.h:77` | `const char *tf_text(const tf_field *f);` |
| `tf_to` | function | `include/textfield.h:64` | `void tf_to(tf_field *f, size_t pos, int extend);` |
| `tf_undo` | function | `include/textfield.h:74` | `int tf_undo(tf_field *f);` |
| `tf_word` | function | `include/textfield.h:62` | `void tf_word(tf_field *f, int dir, int extend);` |
| `FREEDOM_TLS_IMPERSONATE_H` | macro | `include/tls_impersonate.h:2` | `#define FREEDOM_TLS_IMPERSONATE_H` |
| `TI_MAGIC` | macro | `include/tls_impersonate.h:60` | `#define TI_MAGIC` |
| `TI_MAX_BODY` | macro | `include/tls_impersonate.h:64` | `#define TI_MAX_BODY` |
| `TI_MAX_CHAIN` | macro | `include/tls_impersonate.h:67` | `#define TI_MAX_CHAIN` |
| `TI_MAX_GROUP` | macro | `include/tls_impersonate.h:68` | `#define TI_MAX_GROUP` |
| `TI_MAX_HEADERS` | macro | `include/tls_impersonate.h:63` | `#define TI_MAX_HEADERS` |
| `TI_MAX_METHOD` | macro | `include/tls_impersonate.h:62` | `#define TI_MAX_METHOD` |
| `TI_MAX_RESP_BODY` | macro | `include/tls_impersonate.h:66` | `#define TI_MAX_RESP_BODY` |
| `TI_MAX_RESP_HDR` | macro | `include/tls_impersonate.h:65` | `#define TI_MAX_RESP_HDR` |
| `TI_MAX_URL` | macro | `include/tls_impersonate.h:61` | `#define TI_MAX_URL` |
| `chain` | function | `include/tls_impersonate.h:32` | `* * The response carries the peer certificate chain (DER) and the negotiated group so * the TRUSTED PARENT...` |
| `path` | function | `include/tls_impersonate.h:26` | `* Zero Knowledge path (PQ-hybrid, VERIFYPEER). * * 2. ti_encode_x / ti_decode_x — the length-prefixed, fail-closed...` |
| `status` | type_alias | `include/tls_impersonate.h:82` | `typedef struct ti_resp { long status;` |
| `success` | function | `include/tls_impersonate.h:97` | `* ti_decode_* returns 0 on success (out fully populated), <0 on any malformed, * truncated or over-cap input (out...` |
| `ti_decode_req` | function | `include/tls_impersonate.h:101` | `int ti_decode_req(const uint8_t *in, size_t len, ti_req *out);` |
| `ti_decode_resp` | function | `include/tls_impersonate.h:105` | `int ti_decode_resp(const uint8_t *in, size_t len, ti_resp *out);` |
| `ti_encode_resp` | function | `include/tls_impersonate.h:104` | `size_t ti_encode_resp(const ti_resp *r, uint8_t *out, size_t out_cap);` |
| `ti_profile` | enum | `include/tls_impersonate.h:41` | `` |
| `ti_req` | struct | `include/tls_impersonate.h:72` | `` |
| `ti_req_free` | function | `include/tls_impersonate.h:102` | `void ti_req_free(ti_req *r);` |
| `ti_resp` | struct | `include/tls_impersonate.h:82` | `` |
| `ti_resp_free` | function | `include/tls_impersonate.h:106` | `void ti_resp_free(ti_resp *r);` |
| `ti_should_impersonate` | function | `include/tls_impersonate.h:56` | `int ti_should_impersonate(int host_in_allowlist, int host_js_enabled, int user_opt_in);` |
| `FREEDOM_UI_H` | macro | `include/ui.h:2` | `#define FREEDOM_UI_H` |
| `available` | function | `include/ui.h:91` | `* cheapest artifact to inspect a render where no display is available (CI, an AI * agent): export, then read the PNG...` |
| `disk` | function | `include/ui.h:118` | `* images are read from disk (confined to the document directory by render_doc). * top_url is the page origin (https...` |
| `fh_host` | struct | `include/ui.h:131` | `` |
| `hb_set` | struct | `include/ui.h:166` | `` |
| `images` | function | `include/ui.h:120` | `* fetcher loads no images (placeholders, as before). Any image that fails falls back * to its placeholder...` |
| `jg_table` | struct | `include/ui.h:100` | `` |
| `offset` | type_alias | `include/ui.h:30` | `typedef struct ui_line { size_t offset;` |
| `out` | function | `include/ui.h:103` | `* ui_render_png does and fills *out (jg_init'ed by the caller) with one rect per * element in document coordinates...` |
| `placeholders` | function | `include/ui.h:113` | `* above always draw image placeholders (no worker to decode hostile bytes);` |
| `rd_doc` | struct | `include/ui.h:74` | `` |
| `shortcut` | function | `include/ui.h:71` | `* from a keyboard shortcut (Ctrl+Shift+E only relaxes a weak-but-valid certificate). */ void...` |
| `space` | function | `include/ui.h:44` | `* Breaks at the last fitting space (the break space is consumed), hard-breaks * words longer than max_cols, and...` |
| `tab` | struct | `include/ui.h:110` | `` |
| `ui_clamp_scroll` | function | `include/ui.h:55` | `size_t ui_clamp_scroll(size_t desired, size_t total_lines, size_t viewport_lines);` |
| `ui_layout` | struct | `include/ui.h:35` | `` |
| `ui_layout_free` | function | `include/ui.h:52` | `void ui_layout_free(ui_layout *lay);` |
| `ui_line` | struct | `include/ui.h:30` | `` |
| `ui_persisted_prefs` | function | `include/ui.h:162` | `int ui_persisted_prefs(prefs_state *out);` |
| `ui_persisted_sites` | function | `include/ui.h:167` | `void ui_persisted_sites(struct hb_set *hosts, struct hb_set *js_hosts);` |
| `ui_render_viewport_w` | function | `include/ui.h:157` | `int ui_render_viewport_w(void);` |
| `ui_status` | enum | `include/ui.h:20` | `` |
| `FREEDOM_URL_H` | macro | `include/url.h:2` | `#define FREEDOM_URL_H` |
| `URL_ERR_NOT_HTTPS` | function | `include/url.h:131` | `* URL_ERR_NOT_HTTPS (out untouched);` |
| `URL_MAX_LEN` | macro | `include/url.h:30` | `#define URL_MAX_LEN` |
| `URL_SEARCH_ENDPOINT` | macro | `include/url.h:76` | `#define URL_SEARCH_ENDPOINT` |
| `none` | function | `include/url.h:232` | `* that URL has none (Fetch 4.4). 1 = redirected, 0 = the requested document, -1 = unknown or does not * fit (*out is...` |
| `password` | function | `include/url.h:182` | `* username and password (owned, must be freed) into *username_out and * *password_out, and returns URL_OK. When...` |
| `path` | function | `include/url.h:137` | `* absolute path ("file:///..."). NULL => 0. */ int url_is_file(const char *s);` |
| `url` | function | `include/url.h:148` | `* Every field ALIASES the input url (not owned, valid while url is alive);` |
| `url_authority_len` | function | `include/url.h:51` | `size_t url_authority_len(const char *url);` |
| `url_file_path` | function | `include/url.h:143` | `const char *url_file_path(const char *s);` |
| `url_has_scheme` | function | `include/url.h:46` | `int url_has_scheme(const char *s);` |
| `url_is_extension` | function | `include/url.h:206` | `int url_is_extension(const char *s);` |
| `url_is_https` | function | `include/url.h:42` | `int url_is_https(const char *s);` |
| `url_omni_kind` | enum | `include/url.h:78` | `` |
| `url_parts` | struct | `include/url.h:151` | `` |
| `url_search_endpoint` | function | `include/url.h:117` | `const char *url_search_endpoint(url_search_engine e);` |
| `url_search_engine` | enum | `include/url.h:101` | `` |
| `url_search_engine_host` | function | `include/url.h:119` | `const char *url_search_engine_host(url_search_engine e);` |
| `url_search_engine_name` | function | `include/url.h:118` | `const char *url_search_engine_name(url_search_engine e);` |
| `url_split` | function | `include/url.h:176` | `* it for a network or storage decision: those take url_split (https-only). */ url_status url_split_location(const...` |
| `url_status` | enum | `include/url.h:32` | `` |
| `FREEDOM_URL_CLEAN_H` | macro | `include/url_clean.h:2` | `#define FREEDOM_URL_CLEAN_H` |
| `ucl_strip` | function | `include/url_clean.h:13` | `int ucl_strip(const char *url, char *out, size_t cap);` |
| `FREEDOM_URL_WHATWG_H` | macro | `include/url_whatwg.h:6` | `#define FREEDOM_URL_WHATWG_H` |
| `UW_MAX_LEN` | macro | `include/url_whatwg.h:14` | `#define UW_MAX_LEN` |
| `part` | type_alias | `include/url_whatwg.h:26` | `typedef struct uw_url { uw_span part[UW_N];` |
| `setter` | function | `include/url_whatwg.h:32` | `* UW_ORIGIN has no setter (UW_ERR_INVALID). */ uw_status uw_set(uw_url *u, uw_part part, const char *value, size_t...` |
| `uw_free` | function | `include/url_whatwg.h:36` | `void uw_free(uw_url *u);` |
| `uw_part` | enum | `include/url_whatwg.h:18` | `` |
| `uw_span` | struct | `include/url_whatwg.h:23` | `` |
| `uw_status` | enum | `include/url_whatwg.h:16` | `` |
| `uw_url` | struct | `include/url_whatwg.h:26` | `` |
| `FREEDOM_UTF8_STEP_H` | macro | `include/utf8_step.h:2` | `#define FREEDOM_UTF8_STEP_H` |
| `U8_MAX` | macro | `include/utf8_step.h:19` | `#define U8_MAX` |
| `u8_decode` | function | `include/utf8_step.h:42` | `static inline size_t u8_decode(const char *s, size_t n, uint32_t *cp)` |
| `u8_is_bidi` | function | `include/utf8_step.h:60` | `static inline int u8_is_bidi(uint32_t c)` |
| `u8_is_hidden` | function | `include/utf8_step.h:67` | `static inline int u8_is_hidden(uint32_t c)` |
| `u8_label` | function | `include/utf8_step.h:77` | `static inline size_t u8_label(const char *src, char *dst, size_t cap, int *cut)` |
| `u8_next` | function | `include/utf8_step.h:32` | `static inline size_t u8_next(const char *s, size_t len, size_t pos)` |
| `u8_prev` | function | `include/utf8_step.h:24` | `static inline size_t u8_prev(const char *s, size_t pos)` |
| `UTIL_H` | macro | `include/util.h:5` | `#define UTIL_H` |
| `fnv1a` | function | `include/util.h:67` | `static inline uint64_t fnv1a(const char *s, size_t n)` |
| `mem_contains_ci` | function | `include/util.h:43` | `static inline int mem_contains_ci(const void *hay, size_t hlen, const char *needle)` |
| `read_full` | function | `include/util.h:26` | `static inline int read_full(int fd, void *buf, size_t n)` |

Next: [SYMBOLS_p15.md](SYMBOLS_p15.md)
