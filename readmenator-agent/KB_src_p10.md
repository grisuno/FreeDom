# Subsystem: src (page 10 of 16)
Previous: [KB_src_p9.md](KB_src_p9.md)

## src/media_probe.c
- Doc: mp4_walk: typedef struct walk { int boxes; mpr_info *out; int have_meta; } walk; static void...
- Layer: utility
- Language: c
- Symbols:
  - `walk` (struct, line 14)
  - `mkv` (struct, line 113)
  - `boxes` (type_alias, line 13) `typedef struct walk { int boxes;`
  - `scale` (type_alias, line 112) `typedef struct mkv { uint64_t scale;`
  - `be32` (function, line 9) `static uint32_t be32(const uint8_t *p)`
  - `be64` (function, line 12) `static uint64_t be64(const uint8_t *p)`
  - `set_duration` (function, line 16) `static void set_duration(mpr_info *o, double d)`
  - `set_dims` (function, line 19) `static void set_dims(mpr_info *o, uint32_t w, uint32_t h)`
  - `mp4_walk` (function, line 28) `static void mp4_walk(walk *wk, const uint8_t *p, size_t n, int depth, uint32_t *tw, uint32_t *th,...`
  - `is_mp4` (function, line 77) `static int is_mp4(const uint8_t *d, size_t n)`
  - `vint` (function, line 87) `static size_t vint(const uint8_t *p, size_t n, uint64_t *v, int keep_marker, int *unknown)`
  - `ebml_uint` (function, line 101) `static uint64_t ebml_uint(const uint8_t *p, size_t n)`
  - `ebml_float` (function, line 107) `static double ebml_float(const uint8_t *p, size_t n)`
  - `mkv_walk` (function, line 115) `static void mkv_walk(walk *wk, mkv *m, const uint8_t *p, size_t n, int depth,
                   ...`
  - `mpr_probe` (function, line 161) `mpr_status mpr_probe(const uint8_t *data, size_t len, mpr_info *out)`
- Depends on: `include/media_probe.h`

## src/mse_player.c
- Doc: data_end: Where playback from pos must stop for lack of data: the nearest end of a buffered range.
- Layer: utility
- Language: c
- Symbols:
  - `pic` (struct, line 31)
  - `track` (struct, line 34)
  - `player` (struct, line 53)
  - `msp_hub` (struct, line 65)
  - `pts` (type_alias, line 30) `typedef struct pic { int64_t pts;`
  - `player` (type_alias, line 32) `typedef struct player player;`
  - `now_ns` (function, line 75) `static uint64_t now_ns(void)`
  - `raw_pos` (function, line 83) `static int64_t raw_pos(const player *p, uint64_t t)`
  - `set_pos` (function, line 90) `static void set_pos(player *p, int64_t us, uint64_t t)`
  - `run` (function, line 92) `static void run(player *p, int on, uint64_t t)`
  - `data_end` (function, line 101) `static int64_t data_end(const player *p, int64_t pos)`
  - `tracks_ready` (function, line 122) `static int tracks_ready(const player *p)`
  - `pic_free` (function, line 128) `static void pic_free(pic *c)`
  - `show` (function, line 130) `static void show(player *p, track *k)`
  - `step` (function, line 140) `static void step(player *p, uint64_t t)`
  - `wait_ms` (function, line 171) `static void wait_ms(msp_hub *h, int ms)`
  - `put` (function, line 179) `static int put(int fd, uint8_t cmd, const void *p, size_t n)`
  - `feeder_main` (function, line 183) `static void *feeder_main(void *arg)`
  - `scale_pcm` (function, line 237) `static void scale_pcm(uint8_t *b, size_t len, int volume)`
  - `play_pcm` (function, line 248) `static void play_pcm(track *k, int64_t pts, uint8_t *b, size_t len, int rate, int ch)`
  - `queue_pic` (function, line 280) `static void queue_pic(track *k, pic c)`
  - `read_msg` (function, line 299) `static int read_msg(track *k)`
  - `queue_pic` (function, line 312) `queue_pic(k, (pic)`
  - `reader_main` (function, line 338) `static void *reader_main(void *arg)`
  - `track_down` (function, line 350) `static void track_down(track *k)`
  - `track_up` (function, line 372) `static void track_up(track *k, int64_t from_us)`
  - `seek` (function, line 396) `static void seek(player *p, int64_t us)`
  - `player_close` (function, line 406) `static void player_close(player *p)`
  - `player_open` (function, line 421) `static void player_open(player *p, int node)`
  - `store` (function, line 428) `static int store(player *p, track *k, const mw_req *q)`
  - `serve` (function, line 436) `static void serve(msp_hub *h, const mw_req *q, mw_rep *rep)`
  - `msp_request` (function, line 487) `void msp_request(msp_hub *h, const mw_req *q, mw_rep *rep)`
  - `msp_advance` (function, line 499) `int msp_advance(msp_hub *h)`
  - `msp_next_ms` (function, line 515) `int msp_next_ms(msp_hub *h)`
  - `msp_lock_frame` (function, line 539) `const uint8_t *msp_lock_frame(msp_hub *h, int node, int *w, int *h_px)`
  - `msp_video_size` (function, line 553) `int msp_video_size(msp_hub *h, int node, int *w, int *h_px)`
  - `msp_size_serial` (function, line 559) `unsigned msp_size_serial(msp_hub *h)`
  - `msp_unlock_frame` (function, line 567) `void msp_unlock_frame(msp_hub *h)`
  - `msp_new` (function, line 569) `msp_hub *msp_new(int audio)`
  - `msp_ref` (function, line 584) `msp_hub *msp_ref(msp_hub *h)`
  - `stop_locked` (function, line 593) `static void stop_locked(msp_hub *h)`
  - `msp_stop` (function, line 599) `void msp_stop(msp_hub *h)`
  - `msp_unref` (function, line 606) `void msp_unref(msp_hub *h)`
  - `_GNU_SOURCE` (macro, line 9) `#define _GNU_SOURCE`
  - `PICS` (macro, line 24) `#define PICS`
  - `AUDIO_LEAD_US` (macro, line 25) `#define AUDIO_LEAD_US`
  - `RESUME_US` (macro, line 26) `#define RESUME_US`
  - `POLL_MS` (macro, line 27) `#define POLL_MS`
  - `MAX_PCM` (macro, line 28) `#define MAX_PCM`
  - `MAX_PIC_BYTES` (macro, line 29) `#define MAX_PIC_BYTES`
  - `GET` (macro, line 296) `#define GET(v)`
- Depends on: `include/audio_sink.h`, `include/media_decoder.h`, `include/mse_player.h`, `include/util.h`

## src/mse_store.c
- Doc: free_init_slot: if (s == NULL) return; for (uint32_t i = 0; i < s->ninit; ++i)...
- Layer: data_access
- Language: c
- Symbols:
  - `mst_open` (function, line 9) `void mst_open(mst_store *s, size_t max_bytes)`
  - `mst_close` (function, line 15) `void mst_close(mst_store *s)`
  - `copy` (function, line 23) `static uint8_t *copy(const uint8_t *d, size_t len)`
  - `free_init_slot` (function, line 30) `static long free_init_slot(const mst_store *s)`
  - `mst_set_init` (function, line 40) `mst_status mst_set_init(mst_store *s, const uint8_t *d, size_t len)`
  - `drop` (function, line 55) `static void drop(mst_store *s, size_t from, size_t to)`
  - `lower` (function, line 63) `static size_t lower(const mst_store *s, int64_t t)`
  - `mst_add` (function, line 72) `mst_status mst_add(mst_store *s, int64_t start_us, int64_t end_us, int64_t offset_us,
           ...`
  - `mst_remove` (function, line 98) `void mst_remove(mst_store *s, int64_t a_us, int64_t b_us)`
  - `mst_find` (function, line 105) `long mst_find(const mst_store *s, int64_t t_us)`
  - `mst_ranges` (function, line 114) `size_t mst_ranges(const mst_store *s, mst_range *out, size_t max)`
- Depends on: `include/mse_store.h`

## src/mse_wire.c
- Layer: utility
- Language: c
- Symbols:
  - `time_ok` (function, line 9) `static int time_ok(int64_t t)`
  - `mw_req_ok` (function, line 11) `int mw_req_ok(const mw_req *q)`
  - `head` (function, line 31) `static int head(mw_io io, void *ctx, mw_req *q)`
  - `mw_write_req` (function, line 36) `int mw_write_req(mw_io w, void *ctx, const mw_req *q)`
  - `mw_read_req` (function, line 43) `int mw_read_req(mw_io r, void *ctx, mw_req *q)`
  - `rep_ok` (function, line 55) `static int rep_ok(const mw_rep *p)`
  - `rep_head` (function, line 61) `static int rep_head(mw_io io, void *ctx, mw_rep *p)`
  - `mw_write_rep` (function, line 66) `int mw_write_rep(mw_io w, void *ctx, const mw_rep *p)`
  - `mw_read_rep` (function, line 73) `int mw_read_rep(mw_io r, void *ctx, mw_rep *p)`
  - `MOVE` (macro, line 29) `#define MOVE(io, ctx, f)`
- Depends on: `include/mse_wire.h`

## src/msg_port.c
- Layer: utility
- Language: c
- Symbols:
  - `mp_init` (function, line 9) `void mp_init(mp_table *t)`
  - `find` (function, line 13) `static mp_chan *find(mp_table *t, uint64_t gid)`
  - `ok_ref` (function, line 19) `static int ok_ref(uint64_t gid, int side)`
  - `mp_transfer` (function, line 23) `int mp_transfer(mp_table *t, uint32_t from, uint32_t to, uint64_t gid, int side)`
  - `mp_route` (function, line 39) `int mp_route(const mp_table *t, uint32_t from, uint64_t gid, int side, uint32_t *dest)`
  - `mp_close` (function, line 47) `void mp_close(mp_table *t, uint32_t from, uint64_t gid, int side)`
  - `mp_gone` (function, line 53) `void mp_gone(mp_table *t, uint32_t uid)`
  - `mp_parse` (function, line 60) `int mp_parse(const char *s, size_t n, mp_ref *out, size_t cap)`
- Depends on: `include/msg_port.h`

## src/nav_token.c
- Doc: nav_token -- per-tab navigation identity shared with fetch threads. spec/nav_token.md
- Layer: utility
- Language: c
- Symbols:
  - `nt_token` (struct, line 7)
  - `nt_new` (function, line 16) `nt_token *nt_new(void)`
  - `nt_ref` (function, line 26) `nt_token *nt_ref(nt_token *t)`
  - `nt_unref` (function, line 31) `void nt_unref(nt_token **tp)`
  - `nt_cancel` (function, line 38) `void nt_cancel(nt_token *t)`
  - `nt_cancelled` (function, line 42) `int nt_cancelled(const nt_token *t)`
  - `nt_set_foreground` (function, line 47) `void nt_set_foreground(nt_token *t, int on)`
  - `nt_foreground` (function, line 51) `int nt_foreground(const nt_token *t)`
  - `nt_id` (function, line 56) `uint64_t nt_id(const nt_token *t)`
  - `nt_route` (function, line 58) `nt_route_kind nt_route(const nt_token *job, const nt_token *active, nt_token *const *parked,
    ...`
- Depends on: `include/nav_token.h`

## src/net_guard.c
- Doc: net_guard -- see include/net_guard.h and spec/net_guard.md.
- Layer: utility
- Language: c
- Symbols:
  - `ng_v4_is_private` (function, line 12) `static int ng_v4_is_private(const unsigned char o[NG_V4_LEN])`
  - `ng_seg` (function, line 29) `static unsigned ng_seg(const unsigned char a[NG_V6_LEN], int i)`
  - `ng_v6_is_private` (function, line 33) `static int ng_v6_is_private(const unsigned char a[NG_V6_LEN])`
  - `ng_addr_is_private` (function, line 63) `int ng_addr_is_private(int family, const unsigned char *addr, size_t len)`
  - `ng_parse` (function, line 71) `static int ng_parse(const char *text, int *family, unsigned char out[NG_V6_LEN])`
  - `ng_text_is_private` (function, line 84) `int ng_text_is_private(const char *ip_text)`
  - `ng_host_is_ip` (function, line 91) `int ng_host_is_ip(const char *host)`
  - `ng_ci_eq` (function, line 97) `static int ng_ci_eq(const char *a, const char *b, size_t n)`
  - `ng_host_is_local` (function, line 107) `int ng_host_is_local(const char *host)`
  - `ng_decide` (function, line 121) `ng_verdict ng_decide(const ng_request *r, int peer_private)`
  - `decides` (function, line 40) `* IPv4 decides (:: and ::1 embed 0.0.0.0 and 0.0.0.1, both in 0/8). */ if (head_zero && (s[5] == 0 || s[5] ==...`
  - `NG_V4_LEN` (macro, line 8) `#define NG_V4_LEN`
  - `NG_V6_LEN` (macro, line 9) `#define NG_V6_LEN`
  - `NG_TEXT_MAX` (macro, line 10) `#define NG_TEXT_MAX`
- Depends on: `include/net_guard.h`

## src/net_realm.c
- Doc: ends_with_realm: True if the lowercased host (length n) ends with ".suffix" AND has at least one...
- Layer: utility
- Language: c
- Symbols:
  - `lower` (function, line 17) `static char lower(char c)`
  - `ends_with_realm` (function, line 23) `static int ends_with_realm(const char *host, size_t n, const char *suffix)`
  - `nr_classify_host` (function, line 34) `nr_realm nr_classify_host(const char *host)`
  - `host_of` (function, line 52) `static int host_of(const char *url, char *out, size_t out_size)`
  - `nr_classify_url` (function, line 68) `nr_realm nr_classify_url(const char *url)`
  - `nr_route_for` (function, line 74) `nr_route nr_route_for(const char *url, nr_config cfg)`
  - `nr_realm_allows_http` (function, line 88) `int nr_realm_allows_http(nr_realm r)`
  - `nr_realm_name` (function, line 94) `const char *nr_realm_name(nr_realm r)`
  - `nr_route_name` (function, line 103) `const char *nr_route_name(nr_route r)`
  - `NR_MAX_HOST` (macro, line 15) `#define NR_MAX_HOST`
- Depends on: `include/net_realm.h`

## src/os_sandbox.c
- Doc: os_prot_allowed: W^X mirror: mmap/mprotect keep their membership but lose any request that asks...
- Layer: utility
- Language: c
- Symbols:
  - `os_decoder_soft_denies` (function, line 63) `int os_decoder_soft_denies(long syscall_nr)`
  - `os_policy_allows` (function, line 69) `int os_policy_allows(long syscall_nr)`
  - `os_policy_size` (function, line 76) `size_t os_policy_size(void)`
  - `os_prot_allowed` (function, line 82) `int os_prot_allowed(long syscall_nr, unsigned long prot)`
  - `os_no_dump` (function, line 92) `os_status os_no_dump(void)`
  - `os_cap_memory` (function, line 110) `os_status os_cap_memory(size_t bytes)`
  - `excluded` (function, line 129) `* intentionally excluded (they need /proc remounting and a post-unshare fork). */
int os_namespac...`
  - `os_isolate_namespaces` (function, line 134) `os_status os_isolate_namespaces(void)`
  - `os_policy_allows` (function, line 146) `int os_policy_allows(long syscall_nr)`
  - `os_policy_size` (function, line 147) `size_t os_policy_size(void)`
  - `os_prot_allowed` (function, line 148) `int os_prot_allowed(long syscall_nr, unsigned long prot)`
  - `os_no_dump` (function, line 151) `os_status os_no_dump(void)`
  - `os_cap_memory` (function, line 152) `os_status os_cap_memory(size_t bytes)`
  - `os_harden` (function, line 154) `os_status os_harden(os_violation action)`
  - `os_harden_decoder` (function, line 155) `os_status os_harden_decoder(void)`
  - `os_namespace_flags` (function, line 157) `int os_namespace_flags(void)`
  - `os_isolate_namespaces` (function, line 158) `os_status os_isolate_namespaces(void)`
  - `os_helper_denies` (function, line 159) `int os_helper_denies(long syscall_nr)`
  - `os_helper_harden` (function, line 160) `os_status os_helper_harden(void)`
  - `harden_filter` (function, line 189) `static os_status harden_filter(os_violation action, int soft_open)`
  - `os_harden` (function, line 269) `os_status os_harden(os_violation action)`
  - `os_harden_decoder` (function, line 271) `os_status os_harden_decoder(void)`
  - `os_helper_denies` (function, line 291) `int os_helper_denies(long syscall_nr)`
  - `os_helper_harden` (function, line 297) `os_status os_helper_harden(void)`
  - `os_helper_denies` (function, line 329) `int os_helper_denies(long syscall_nr)`
  - `os_helper_harden` (function, line 330) `os_status os_helper_harden(void)`
  - `os_harden_decoder` (function, line 336) `os_status os_harden_decoder(void)`
  - `ll_create_ruleset` (function, line 354) `static long ll_create_ruleset(const struct landlock_ruleset_attr *attr,
                         ...`
  - `ll_add_rule` (function, line 359) `static long ll_add_rule(int fd, enum landlock_rule_type type,
                        const void ...`
  - `ll_restrict_self` (function, line 364) `static long ll_restrict_self(int fd, uint32_t flags)`
  - `ll_handled` (function, line 380) `static uint64_t ll_handled(int abi)`
  - `ll_read_access` (function, line 394) `static uint64_t ll_read_access(uint64_t handled)`
  - `ll_file_access` (function, line 400) `static uint64_t ll_file_access(uint64_t handled)`
  - `os_landlock_abi` (function, line 411) `int os_landlock_abi(void)`
  - `os_landlock_restrict` (function, line 417) `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)`
  - `os_landlock_abi` (function, line 460) `int os_landlock_abi(void)`
  - `os_landlock_restrict` (function, line 461) `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)`
  - `number` (function, line 201) `* number (x32/i386 on x86_64, AArch32 on aarch64). */ prog[n++] = (struct sock_filter)BPF_STMT(BPF_LD | BPF_W |...`
  - `headroom` (function, line 256) `* wide headroom (room for ~125 allowed syscalls). */ prog[at_mmap].jt = (unsigned char)(prot_check - (at_mmap + 1));`
  - `fields` (function, line 429) `* long as the unknown trailing fields (net/scoped) are zero, which they are. */ int rfd =...`
  - `_GNU_SOURCE` (macro, line 13) `#define _GNU_SOURCE`
  - `OS_ALLOWED_N` (macro, line 51) `#define OS_ALLOWED_N`
  - `OS_SOFT_OPEN_N` (macro, line 61) `#define OS_SOFT_OPEN_N`
  - `__has_feature` (macro, line 103) `#define __has_feature(x)`
  - `OS_UNDER_ASAN` (macro, line 106) `#define OS_UNDER_ASAN`
  - `OS_SECCOMP_ARCH` (macro, line 184) `#  define OS_SECCOMP_ARCH`
  - `OS_SECCOMP_ARCH` (macro, line 186) `#  define OS_SECCOMP_ARCH`
  - `OS_HELPER_DENIED_N` (macro, line 289) `#define OS_HELPER_DENIED_N`
  - `LL_FS_BASE` (macro, line 369) `#define LL_FS_BASE`
- Depends on: `include/os_sandbox.h`

## src/page_load.c
- Doc: css_sink: c[n] = '\0'; return c; } void pgl_css_free(pgl_css *c) { if (c == NULL) return; for...
- Layer: presentation
- Language: c
- Symbols:
  - `pgl_fonts` (struct, line 96)
  - `dup_n` (function, line 21) `static char *dup_n(const char *s, size_t n)`
  - `pgl_css_free` (function, line 30) `void pgl_css_free(pgl_css *c)`
  - `css_sink` (function, line 40) `static void css_sink(void *ctx, const char *url, const char *body, size_t len, const char *ctype)`
  - `pgl_run` (function, line 70) `void pgl_run(pgl_load *l)`
  - `pgl_fonts_new` (function, line 108) `pgl_fonts *pgl_fonts_new(pgl_css *css, const char *html, size_t html_len, const char *url,
      ...`
  - `fetch_keep` (function, line 130) `static int fetch_keep(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)`
  - `fetch_kept` (function, line 144) `static int fetch_kept(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)`
  - `pgl_fonts_run` (function, line 157) `void pgl_fonts_run(pgl_fonts *f)`
  - `pgl_fonts_apply` (function, line 162) `int pgl_fonts_apply(pgl_fonts *f)`
  - `pgl_fonts_url` (function, line 167) `const char *pgl_fonts_url(const pgl_fonts *f)`
  - `pgl_fonts_free` (function, line 169) `void pgl_fonts_free(pgl_fonts *f)`
  - `_GNU_SOURCE` (macro, line 4) `#define _GNU_SOURCE`
  - `PGL_CSS_MAX_SHEETS` (macro, line 17) `#define PGL_CSS_MAX_SHEETS`
  - `PGL_CSS_MAX_BYTES` (macro, line 18) `#define PGL_CSS_MAX_BYTES`
  - `PGL_FONTS_MAX` (macro, line 19) `#define PGL_FONTS_MAX`
- Depends on: `include/link_nav.h`, `include/page_load.h`, `include/prefetch.h`, `include/url.h`, `include/webfont_load.h`

## src/page_view.c
- Doc: round_font: Rounds a font-size share (CSS_FONT_ONE units) to int, clamped to the same window one...
- Layer: presentation
- Language: c
- Symbols:
  - `round_font` (function, line 34) `int round_font(double units)`
  - `cp1252_to_ucs` (function, line 53) `static unsigned int cp1252_to_ucs(unsigned char c)`
  - `utf8_encode` (function, line 67) `static size_t utf8_encode(unsigned int cp, char *out)`
  - `utf8_sanitized_dup` (function, line 80) `static char *utf8_sanitized_dup(const char *s)`
  - `dup_n` (function, line 114) `char *dup_n(const char *s, size_t n)`
  - `run_init_common` (function, line 128) `static void run_init_common(pv_run *r)`
  - `pv_ptrmap_slot` (function, line 253) `static size_t pv_ptrmap_slot(const pv_ptrmap *m, const void *k)`
  - `pv_ptrmap_get` (function, line 263) `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out)`
  - `pv_ptrmap_put` (function, line 271) `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v)`
  - `pv_ptrmap_free` (function, line 293) `void pv_ptrmap_free(pv_ptrmap *m)`
  - `pv_node_map_init` (function, line 299) `static int pv_node_map_init(pv_node_map *m)`
  - `pv_node_map_free` (function, line 309) `void pv_node_map_free(pv_node_map *m)`
  - `pv_node_map_build` (function, line 361) `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root,
                             co...`
  - `pv_new` (function, line 372) `pv_view *pv_new(void)`
  - `pv_append` (function, line 376) `pv_status pv_append(pv_view *v, pv_kind kind, int heading, int block_break,
                    c...`
  - `pv_append_image` (function, line 411) `pv_status pv_append_image(pv_view *v, int heading, int block_break,
                          con...`
  - `pv_append_input` (function, line 441) `pv_status pv_append_input(pv_view *v, int heading, int block_break,
                          pv_...`
  - `pv_append_video` (function, line 481) `pv_status pv_append_video(pv_view *v, int heading, int block_break,
                          con...`
  - `pv_append_svg` (function, line 517) `pv_status pv_append_svg(pv_view *v, int heading, int block_break,
                        const c...`
  - `pv_set_emphasis` (function, line 546) `void pv_set_emphasis(pv_view *v, int bold, int italic)`
  - `pv_set_indent` (function, line 553) `void pv_set_indent(pv_view *v, int indent)`
  - `pv_set_color` (function, line 558) `void pv_set_color(pv_view *v, int fg_rgb)`
  - `pv_set_bgcolor` (function, line 563) `void pv_set_bgcolor(pv_view *v, int bg_rgb)`
  - `pv_set_text_style` (function, line 568) `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs,
                ...`
  - `pv_set_grad_text` (function, line 579) `void pv_set_grad_text(pv_view *v, int n, int angle, const int *c4)`
  - `pv_settle_weights` (function, line 587) `void pv_settle_weights(pv_view *v)`
  - `pv_set_text_ext` (function, line 597) `void pv_set_text_ext(pv_view *v, const pv_text_ext *e)`
  - `ignored` (function, line 642) `* source is ignored (fail-visible: never invisible text from half a
     * pattern). A real text-...`
  - `pv_set_container` (function, line 657) `void pv_set_container(pv_view *v, int cont_id, int cont_display,
                      int cont_g...`
  - `pv_set_row_span` (function, line 672) `void pv_set_row_span(pv_view *v, int row_span)`
  - `pv_set_grid_area` (function, line 676) `void pv_set_grid_area(pv_view *v, int row_start, int col_start)`
  - `pv_set_grid` (function, line 683) `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span)`
  - `pv_set_grid_rows` (function, line 693) `void pv_set_grid_rows(pv_view *v, int grid_rows)`
  - `pv_set_cont_box` (function, line 697) `void pv_set_cont_box(pv_view *v, int cont_box_id)`
  - `pv_set_flex` (function, line 701) `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis,
                 int...`
  - `pv_set_flex_mauto` (function, line 713) `void pv_set_flex_mauto(pv_view *v, int mauto)`
  - `pv_set_cont_item` (function, line 719) `void pv_set_cont_item(pv_view *v, int cont_item)`
  - `pv_set_float_w` (function, line 724) `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box,
                    ...`
  - `pv_set_float` (function, line 735) `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear,
                int ...`
  - `pv_set_box` (function, line 757) `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w,
                int box_center, int ...`
  - `pv_set_box_pct` (function, line 769) `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct,
                    ...`
  - `pv_set_box_maxw` (function, line 780) `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct)`
  - `pv_set_ua_tag` (function, line 787) `void pv_set_ua_tag(pv_view *v, int ua_tag)`
  - `pv_set_node_id` (function, line 793) `void pv_set_node_id(pv_view *v, dom_node_id node_id)`
  - `pv_set_block_id` (function, line 798) `void pv_set_block_id(pv_view *v, int block_id)`
  - `pv_set_own_box` (function, line 803) `void pv_set_own_box(pv_view *v, int box_id)`
  - `pv_set_replaced_valign` (function, line 808) `void pv_set_replaced_valign(pv_view *v, const css_style *cs)`
  - `pv_set_oof` (function, line 817) `void pv_set_oof(pv_view *v, int oof)`
  - `pv_set_justify_self` (function, line 822) `void pv_set_justify_self(pv_view *v, int justify_self)`
  - `pv_set_block_node` (function, line 827) `void pv_set_block_node(pv_view *v, dom_node_id id)`
  - `pv_set_br_line` (function, line 832) `void pv_set_br_line(pv_view *v, int br_line)`
  - `pv_set_input_checked` (function, line 837) `void pv_set_input_checked(pv_view *v, int checked)`
  - `pv_set_input_extent` (function, line 842) `void pv_set_input_extent(pv_view *v, int cols, int rows)`
  - `pv_set_input_placeholder` (function, line 849) `void pv_set_input_placeholder(pv_view *v, int ph_color)`
  - `pv_svg_append_root_attrs` (function, line 854) `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs,
               ...`
  - `pv_placeholder_color` (function, line 883) `int pv_placeholder_color(const css_style *ph)`
  - `pv_set_input_select_opts` (function, line 891) `void pv_set_input_select_opts(pv_view *v, const char *select_opts)`
  - `pv_add_cont_def` (function, line 899) `pv_status pv_add_cont_def(pv_view *v, const pv_cont_def *d)`
  - `pv_cont_count` (function, line 912) `size_t pv_cont_count(const pv_view *v)`
  - `pv_cont_at` (function, line 916) `const pv_cont_def *pv_cont_at(const pv_view *v, size_t i)`
  - `pv_add_box_def` (function, line 921) `pv_status pv_add_box_def(pv_view *v, const pv_box_def *d)`
  - `pv_free` (function, line 934) `void pv_free(pv_view *v)`
  - `pv_count` (function, line 954) `size_t pv_count(const pv_view *v)`
  - `pv_at` (function, line 958) `const pv_run *pv_at(const pv_view *v, size_t i)`
  - `pv_box_count` (function, line 963) `size_t pv_box_count(const pv_view *v)`
  - `pv_box_at` (function, line 967) `const pv_box_def *pv_box_at(const pv_view *v, size_t i)`
  - `li_ordinal` (function, line 977) `static int li_ordinal(const lxb_dom_node_t *li)`
  - `roman_marker` (function, line 1003) `static void roman_marker(int n, int upper, char *out, size_t cap)`
  - `list_marker` (function, line 1028) `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style,
                        c...`
  - `node_table_role` (function, line 1053) `bx_table_role node_table_role(const lxb_dom_node_t *n, const pv_flow_reg *fr)`
  - `nearest_table` (function, line 1071) `const lxb_dom_node_t *nearest_table(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
        ...`
  - `parent_is_table_internal` (function, line 1110) `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr)`
  - `cell_has_nested_table` (function, line 1142) `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr)`
  - `next_skip` (function, line 1156) `static lxb_dom_node_t *next_skip(lxb_dom_node_t *n, const lxb_dom_node_t *root)`
  - `cell_span_attr` (function, line 1166) `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len,
               ...`
  - `table_next_row` (function, line 1179) `static const lxb_dom_node_t *table_next_row(const lxb_dom_node_t *table,
                        ...`
  - `cell_is_rich` (function, line 1240) `static int cell_is_rich(const lxb_dom_node_t *cell)`
  - `cell_kind` (function, line 1264) `static unsigned cell_kind(pv_flow_reg *fr, const lxb_dom_node_t *cell)`
  - `cell_is_walked` (function, line 1275) `int cell_is_walked(const lxb_dom_node_t *cell, pv_flow_reg *fr)`
  - `cell_is_grid_item` (function, line 1279) `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base,
                   ...`
  - `in_collected_cell` (function, line 1289) `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                      ...`
  - `table_columns` (function, line 1305) `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr)`
  - `table_columns_scan` (function, line 1314) `static int table_columns_scan(const lxb_dom_node_t *table, const pv_flow_reg *fr)`
  - `style_single_text` (function, line 1340) `static const char *style_single_text(const lxb_dom_node_t *n, size_t *len)`
  - `append_style_text` (function, line 1354) `static int append_style_text(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap)`
  - `style_media` (function, line 1377) `static const char *style_media(const lxb_dom_node_t *n, size_t *len)`
  - `append_style_sheet` (function, line 1385) `static int append_style_sheet(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap)`
  - `collect_style_text` (function, line 1424) `static char *collect_style_text(lxb_dom_node_t *root, size_t *outlen)`
  - `in_hidden_subtree` (function, line 1476) `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                      ...`
  - `in_boilerplate_subtree` (function, line 1507) `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)`
  - `in_closed_details_subtree` (function, line 1522) `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)`
  - `pv_build` (function, line 1542) `pv_status pv_build(const hp_document *doc, pv_view **out)`
  - `pv_build_ex` (function, line 1546) `pv_status pv_build_ex(const hp_document *doc, int js_enabled, pv_view **out)`
  - `pv_build_full` (function, line 1550) `pv_status pv_build_full(const hp_document *doc, int js_enabled, int reader,
                     ...`
  - `annotate_replaced_run` (function, line 1572) `void annotate_replaced_run(pv_view *v, pv_container_reg *reg,
                                  p...`
  - `pv_root_insets` (function, line 1657) `void pv_root_insets(const css_style *body, int out[4])`
  - `adopted_tail` (function, line 1669) `static const char *adopted_tail(const char *ext, size_t len, size_t *head_len, size_t *tail_len)`
  - `append_after` (function, line 1684) `static void append_after(char **text, size_t *len, const char *tail, size_t tl)`
  - `collect_page_css` (function, line 1696) `char *collect_page_css(lxb_dom_node_t *root, const char *extern_css,
                            ...`
  - `pv_cnt_attr` (function, line 1729) `static const char *pv_cnt_attr(void *ctx, const char *name)`
  - `pv_cnt_resolve_field` (function, line 1742) `static void pv_cnt_resolve_field(const cnt_state *st, lxb_dom_element_t *el, char *field)`
  - `pv_cnt_enter` (function, line 1753) `static int pv_cnt_enter(cnt_state *st, lxb_dom_node_t *n, int depth, const css_sheet *sheet,
    ...`
  - `pv_cnt_exit` (function, line 1779) `static void pv_cnt_exit(cnt_state *st, lxb_dom_node_t *n, int depth, const css_sheet *sheet,
    ...`
  - `pv_counters_pass` (function, line 1792) `void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache)`
  - `pv_build_styled` (function, line 1816) `pv_status pv_build_styled(const hp_document *doc, int js_enabled, int reader,
                   ...`
  - `bg_from_inline` (function, line 1826) `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block,
                        ...`
  - `pv_build_cached` (function, line 1837) `pv_status pv_build_cached(const hp_document *doc, int js_enabled, int reader,
                   ...`
  - `pv_build_cq` (function, line 1844) `pv_status pv_build_cq(const hp_document *doc, int js_enabled, int reader,
                      i...`
  - `append_hidden_controls` (function, line 1854) `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet,
      ...`
  - `pv_css_drops` (function, line 1884) `pv_status pv_css_drops(const hp_document *doc, int prefers_dark,
                       const cha...`
  - `pv_computed_new` (function, line 1914) `pv_computed *pv_computed_new(const hp_document *doc, int prefers_dark, const char *extern_css,
  ...`
  - `pv_computed_new_cached` (function, line 1919) `pv_computed *pv_computed_new_cached(const hp_document *doc, int prefers_dark,
                   ...`
  - `inherit_text` (function, line 1934) `static void inherit_text(css_style *st, const css_style *up)`
  - `pv_computed_get` (function, line 1947) `int pv_computed_get(pv_computed *pc, const void *native_el, css_style *st,
                    do...`
  - `pv_computed_free` (function, line 1980) `void pv_computed_free(pv_computed *pc)`
  - `positions` (function, line 103) `* positions (cp == 0) keep the legacy '?' fallback. */ unsigned int cp = cp1252_to_ucs(c);`
  - `_POSIX_C_SOURCE` (macro, line 7) `#define _POSIX_C_SOURCE`
- Depends on: `include/css_import.h`, `include/style_set.h`, `include/webfont.h`, `src/page_view_internal.h`


Next: [KB_src_p11.md](KB_src_p11.md)
