# API (page 20 of 25)
Previous: [API_p19.md](API_p19.md)

## src/media_frames.c
Depends on: `include/media_frames.h`
- `mf_init` (function) `src/media_frames.c:10` `void mf_init(mf_set *s)`
- `mf_free` (function) `src/media_frames.c:14` `void mf_free(mf_set *s)`
- `frame_bytes` (function) `src/media_frames.c:20` `static size_t frame_bytes(uint32_t w, uint32_t h)`
- `mf_admit` (function) `src/media_frames.c:22` `int mf_admit(const mf_set *s, int64_t pts_us, uint32_t w, uint32_t h)`
- `mf_push` (function) `src/media_frames.c:32` `int mf_push(mf_set *s, int64_t pts_us, uint32_t w, uint32_t h, uint8_t *argb)`
- `mf_at` (function) `src/media_frames.c:40` `int mf_at(const mf_set *s, int64_t t_us)`
- `mf_write` (function) `src/media_frames.c:48` `int mf_write(mf_io_fn wr, void *ctx, const mf_set *s)`
- `mf_read` (function) `src/media_frames.c:63` `int mf_read(mf_io_fn rd, void *ctx, mf_set *out)`

## src/media_frames_run.c
Depends on: `include/media_decoder.h`, `include/media_frames.h`
- `now_ms` (function) `src/media_frames_run.c:20` `static int64_t now_ms(void)`
- `rd_until` (function) `src/media_frames_run.c:27` `static int rd_until(int fd, void *dst, size_t n, int64_t deadline)` -- #include <string.h> #include <sys/wait.h> #include <time.h> #include <unistd.h> #include "media_decoder.h" static...
- `wr_all` (function) `src/media_frames_run.c:48` `static int wr_all(int fd, const void *src, size_t n)`
- `collect` (function) `src/media_frames_run.c:60` `static void collect(int fd, mf_set *out, int64_t deadline)` -- } static int wr_all(int fd, const void *src, size_t n) { const uint8_t *p = (const uint8_t *)src; while (n > 0) {...
- `mf_decode_media` (function) `src/media_frames_run.c:93` `int mf_decode_media(const uint8_t *bytes, size_t len, mf_set *out)`

## src/media_probe.c
Depends on: `include/media_probe.h`
- `be32` (function) `src/media_probe.c:9` `static uint32_t be32(const uint8_t *p)`
- `be64` (function) `src/media_probe.c:12` `static uint64_t be64(const uint8_t *p)`
- `set_duration` (function) `src/media_probe.c:16` `static void set_duration(mpr_info *o, double d)`
- `set_dims` (function) `src/media_probe.c:19` `static void set_dims(mpr_info *o, uint32_t w, uint32_t h)`
- `mp4_walk` (function) `src/media_probe.c:28` `static void mp4_walk(walk *wk, const uint8_t *p, size_t n, int depth, uint32_t *tw, uint32_t *th,...` -- typedef struct walk { int boxes; mpr_info *out; int have_meta; } walk; static void set_duration(mpr_info *o, double...
- `is_mp4` (function) `src/media_probe.c:77` `static int is_mp4(const uint8_t *d, size_t n)`
- `vint` (function) `src/media_probe.c:87` `static size_t vint(const uint8_t *p, size_t n, uint64_t *v, int keep_marker, int *unknown)` -- off += (size_t)size; } } static int is_mp4(const uint8_t *d, size_t n) { if (n < 8) return 0; const uint8_t *t = d +...
- `ebml_uint` (function) `src/media_probe.c:101` `static uint64_t ebml_uint(const uint8_t *p, size_t n)`
- `ebml_float` (function) `src/media_probe.c:107` `static double ebml_float(const uint8_t *p, size_t n)`
- `mkv_walk` (function) `src/media_probe.c:115` `static void mkv_walk(walk *wk, mkv *m, const uint8_t *p, size_t n, int depth,
                   ...`
- `mpr_probe` (function) `src/media_probe.c:161` `mpr_status mpr_probe(const uint8_t *data, size_t len, mpr_info *out)`

## src/mse_player.c
Depends on: `include/audio_sink.h`, `include/media_decoder.h`, `include/mse_player.h`, `include/util.h`
- `now_ns` (function) `src/mse_player.c:75` `static uint64_t now_ns(void)`
- `raw_pos` (function) `src/mse_player.c:83` `static int64_t raw_pos(const player *p, uint64_t t)`
- `set_pos` (function) `src/mse_player.c:90` `static void set_pos(player *p, int64_t us, uint64_t t)`
- `run` (function) `src/mse_player.c:92` `static void run(player *p, int on, uint64_t t)`
- `data_end` (function) `src/mse_player.c:101` `static int64_t data_end(const player *p, int64_t pos)` -- Where playback from pos must stop for lack of data: the nearest end of a buffered range.
- `tracks_ready` (function) `src/mse_player.c:122` `static int tracks_ready(const player *p)`
- `pic_free` (function) `src/mse_player.c:128` `static void pic_free(pic *c)`
- `show` (function) `src/mse_player.c:130` `static void show(player *p, track *k)`
- `step` (function) `src/mse_player.c:140` `static void step(player *p, uint64_t t)` -- } static void pic_free(pic *c) { free(c->argb); memset(c, 0, sizeof *c); } static void show(player *p, track *k) {...
- `wait_ms` (function) `src/mse_player.c:171` `static void wait_ms(msp_hub *h, int ms)`
- `put` (function) `src/mse_player.c:179` `static int put(int fd, uint8_t cmd, const void *p, size_t n)`
- `feeder_main` (function) `src/mse_player.c:183` `static void *feeder_main(void *arg)`
- `scale_pcm` (function) `src/mse_player.c:237` `static void scale_pcm(uint8_t *b, size_t len, int volume)`
- `play_pcm` (function) `src/mse_player.c:248` `static void play_pcm(track *k, int64_t pts, uint8_t *b, size_t len, int rate, int ch)` -- return NULL; } static void scale_pcm(uint8_t *b, size_t len, int volume) { if (volume == MW_RATE_ONE) return; for...
- `queue_pic` (function) `src/mse_player.c:280` `static void queue_pic(track *k, pic c)` -- continue; } if (p->running) wait_ms(h, (int)((ahead - AUDIO_LEAD_US) / 1000) + 1); else pthread_cond_wait(&h->cv...
- `read_msg` (function) `src/mse_player.c:299` `static int read_msg(track *k)` -- pthread_mutex_unlock(&h->mu); free(c.argb); return; } k->q[k->nq++] = c; k->last_us = c.pts; k->ready = 1...
- `queue_pic` (function) `src/mse_player.c:312` `queue_pic(k, (pic)`
- `reader_main` (function) `src/mse_player.c:338` `static void *reader_main(void *arg)`
- `track_down` (function) `src/mse_player.c:350` `static void track_down(track *k)`
- `track_up` (function) `src/mse_player.c:372` `static void track_up(track *k, int64_t from_us)`
- `seek` (function) `src/mse_player.c:396` `static void seek(player *p, int64_t us)`
- `player_close` (function) `src/mse_player.c:406` `static void player_close(player *p)`
- `player_open` (function) `src/mse_player.c:421` `static void player_open(player *p, int node)`
- `store` (function) `src/mse_player.c:428` `static int store(player *p, track *k, const mw_req *q)`
- `serve` (function) `src/mse_player.c:436` `static void serve(msp_hub *h, const mw_req *q, mw_rep *rep)` -- player_close(p); p->used = 1; p->node = node; p->rate = p->volume = MW_RATE_ONE; } static int store(player *p, track...
- `msp_request` (function) `src/mse_player.c:487` `void msp_request(msp_hub *h, const mw_req *q, mw_rep *rep)`
- `msp_advance` (function) `src/mse_player.c:499` `int msp_advance(msp_hub *h)`
- `msp_next_ms` (function) `src/mse_player.c:515` `int msp_next_ms(msp_hub *h)`
- `msp_lock_frame` (function) `src/mse_player.c:539` `const uint8_t *msp_lock_frame(msp_hub *h, int node, int *w, int *h_px)`
- `msp_video_size` (function) `src/mse_player.c:553` `int msp_video_size(msp_hub *h, int node, int *w, int *h_px)`
- `msp_size_serial` (function) `src/mse_player.c:559` `unsigned msp_size_serial(msp_hub *h)`
- `msp_unlock_frame` (function) `src/mse_player.c:567` `void msp_unlock_frame(msp_hub *h)`
- `msp_new` (function) `src/mse_player.c:569` `msp_hub *msp_new(int audio)`
- `msp_ref` (function) `src/mse_player.c:584` `msp_hub *msp_ref(msp_hub *h)`
- `stop_locked` (function) `src/mse_player.c:593` `static void stop_locked(msp_hub *h)` -- h->refs = 1; for (int i = 0; i < MW_MAX_PLAYERS; ++i) h->p[i].hub = h; return h; } msp_hub *msp_ref(msp_hub *h) { if...
- `msp_stop` (function) `src/mse_player.c:599` `void msp_stop(msp_hub *h)`
- `msp_unref` (function) `src/mse_player.c:606` `void msp_unref(msp_hub *h)`

## src/mse_store.c
Depends on: `include/mse_store.h`
- `mst_open` (function) `src/mse_store.c:9` `void mst_open(mst_store *s, size_t max_bytes)`
- `mst_close` (function) `src/mse_store.c:15` `void mst_close(mst_store *s)`
- `copy` (function) `src/mse_store.c:23` `static uint8_t *copy(const uint8_t *d, size_t len)`
- `free_init_slot` (function) `src/mse_store.c:30` `static long free_init_slot(const mst_store *s)` -- if (s == NULL) return; for (uint32_t i = 0; i < s->ninit; ++i) free(s->init[i].d); for (size_t i = 0; i < s->n; ++i)...
- `mst_set_init` (function) `src/mse_store.c:40` `mst_status mst_set_init(mst_store *s, const uint8_t *d, size_t len)`
- `drop` (function) `src/mse_store.c:55` `static void drop(mst_store *s, size_t from, size_t to)`
- `lower` (function) `src/mse_store.c:63` `static size_t lower(const mst_store *s, int64_t t)` -- else s->ninit++; s->init[at] = (mst_init){ c, len }; s->cur_init = (uint32_t)at; return MST_OK; } static void...
- `mst_add` (function) `src/mse_store.c:72` `mst_status mst_add(mst_store *s, int64_t start_us, int64_t end_us, int64_t offset_us,
           ...`
- `mst_remove` (function) `src/mse_store.c:98` `void mst_remove(mst_store *s, int64_t a_us, int64_t b_us)`
- `mst_find` (function) `src/mse_store.c:105` `long mst_find(const mst_store *s, int64_t t_us)`
- `mst_ranges` (function) `src/mse_store.c:114` `size_t mst_ranges(const mst_store *s, mst_range *out, size_t max)`

## src/mse_wire.c
Depends on: `include/mse_wire.h`
- `time_ok` (function) `src/mse_wire.c:9` `static int time_ok(int64_t t)`
- `mw_req_ok` (function) `src/mse_wire.c:11` `int mw_req_ok(const mw_req *q)`
- `head` (function) `src/mse_wire.c:31` `static int head(mw_io io, void *ctx, mw_req *q)`
- `mw_write_req` (function) `src/mse_wire.c:36` `int mw_write_req(mw_io w, void *ctx, const mw_req *q)`
- `mw_read_req` (function) `src/mse_wire.c:43` `int mw_read_req(mw_io r, void *ctx, mw_req *q)`
- `rep_ok` (function) `src/mse_wire.c:55` `static int rep_ok(const mw_rep *p)`
- `rep_head` (function) `src/mse_wire.c:61` `static int rep_head(mw_io io, void *ctx, mw_rep *p)`
- `mw_write_rep` (function) `src/mse_wire.c:66` `int mw_write_rep(mw_io w, void *ctx, const mw_rep *p)`
- `mw_read_rep` (function) `src/mse_wire.c:73` `int mw_read_rep(mw_io r, void *ctx, mw_rep *p)`

## src/msg_port.c
Depends on: `include/msg_port.h`
- `mp_init` (function) `src/msg_port.c:9` `void mp_init(mp_table *t)`
- `find` (function) `src/msg_port.c:13` `static mp_chan *find(mp_table *t, uint64_t gid)`
- `ok_ref` (function) `src/msg_port.c:19` `static int ok_ref(uint64_t gid, int side)`
- `mp_transfer` (function) `src/msg_port.c:23` `int mp_transfer(mp_table *t, uint32_t from, uint32_t to, uint64_t gid, int side)`
- `mp_route` (function) `src/msg_port.c:39` `int mp_route(const mp_table *t, uint32_t from, uint64_t gid, int side, uint32_t *dest)`
- `mp_close` (function) `src/msg_port.c:47` `void mp_close(mp_table *t, uint32_t from, uint64_t gid, int side)`
- `mp_gone` (function) `src/msg_port.c:53` `void mp_gone(mp_table *t, uint32_t uid)`
- `mp_parse` (function) `src/msg_port.c:60` `int mp_parse(const char *s, size_t n, mp_ref *out, size_t cap)`

## src/nav_token.c
Depends on: `include/nav_token.h`
- `nt_new` (function) `src/nav_token.c:16` `nt_token *nt_new(void)`
- `nt_ref` (function) `src/nav_token.c:26` `nt_token *nt_ref(nt_token *t)`
- `nt_unref` (function) `src/nav_token.c:31` `void nt_unref(nt_token **tp)`
- `nt_cancel` (function) `src/nav_token.c:38` `void nt_cancel(nt_token *t)`
- `nt_cancelled` (function) `src/nav_token.c:42` `int nt_cancelled(const nt_token *t)`
- `nt_set_foreground` (function) `src/nav_token.c:47` `void nt_set_foreground(nt_token *t, int on)`
- `nt_foreground` (function) `src/nav_token.c:51` `int nt_foreground(const nt_token *t)`
- `nt_id` (function) `src/nav_token.c:56` `uint64_t nt_id(const nt_token *t)`
- `nt_route` (function) `src/nav_token.c:58` `nt_route_kind nt_route(const nt_token *job, const nt_token *active, nt_token *const *parked,
    ...`

## src/net_guard.c
Depends on: `include/net_guard.h`
- `ng_v4_is_private` (function) `src/net_guard.c:12` `static int ng_v4_is_private(const unsigned char o[NG_V4_LEN])`
- `ng_seg` (function) `src/net_guard.c:29` `static unsigned ng_seg(const unsigned char a[NG_V6_LEN], int i)`
- `ng_v6_is_private` (function) `src/net_guard.c:33` `static int ng_v6_is_private(const unsigned char a[NG_V6_LEN])`
- `decides` (function) `src/net_guard.c:40` `* IPv4 decides (:: and ::1 embed 0.0.0.0 and 0.0.0.1, both in 0/8). */ if (head_zero && (s[5] == 0 || s[5] ==...`
- `ng_addr_is_private` (function) `src/net_guard.c:63` `int ng_addr_is_private(int family, const unsigned char *addr, size_t len)`
- `ng_parse` (function) `src/net_guard.c:71` `static int ng_parse(const char *text, int *family, unsigned char out[NG_V6_LEN])` -- if (s[0] == 0x2001 && s[1] == 0x0db8) return 1;              /* documentation if (s[0] == 0x3fff && (s[1] & 0xf000)...
- `ng_text_is_private` (function) `src/net_guard.c:84` `int ng_text_is_private(const char *ip_text)`
- `ng_host_is_ip` (function) `src/net_guard.c:91` `int ng_host_is_ip(const char *host)`
- `ng_ci_eq` (function) `src/net_guard.c:97` `static int ng_ci_eq(const char *a, const char *b, size_t n)`
- `ng_host_is_local` (function) `src/net_guard.c:107` `int ng_host_is_local(const char *host)`
- `ng_decide` (function) `src/net_guard.c:121` `ng_verdict ng_decide(const ng_request *r, int peer_private)`

## src/net_realm.c
Depends on: `include/net_realm.h`
- `lower` (function) `src/net_realm.c:17` `static char lower(char c)`
- `ends_with_realm` (function) `src/net_realm.c:23` `static int ends_with_realm(const char *host, size_t n, const char *suffix)` -- True if the lowercased host (length n) ends with ".suffix" AND has at least one * non-empty label before the dot....
- `nr_classify_host` (function) `src/net_realm.c:34` `nr_realm nr_classify_host(const char *host)`
- `host_of` (function) `src/net_realm.c:52` `static int host_of(const char *url, char *out, size_t out_size)` -- Extracts the host of scheme://host[:port][/...] into out (lowercased not required * here; nr_classify_host lowercases).
- `nr_classify_url` (function) `src/net_realm.c:68` `nr_realm nr_classify_url(const char *url)`
- `nr_route_for` (function) `src/net_realm.c:74` `nr_route nr_route_for(const char *url, nr_config cfg)`
- `nr_realm_allows_http` (function) `src/net_realm.c:88` `int nr_realm_allows_http(nr_realm r)`
- `nr_realm_name` (function) `src/net_realm.c:94` `const char *nr_realm_name(nr_realm r)`
- `nr_route_name` (function) `src/net_realm.c:103` `const char *nr_route_name(nr_route r)`

## src/os_sandbox.c
Depends on: `include/os_sandbox.h`
- `os_decoder_soft_denies` (function) `src/os_sandbox.c:63` `int os_decoder_soft_denies(long syscall_nr)`
- `os_policy_allows` (function) `src/os_sandbox.c:69` `int os_policy_allows(long syscall_nr)`
- `os_policy_size` (function) `src/os_sandbox.c:76` `size_t os_policy_size(void)`
- `os_prot_allowed` (function) `src/os_sandbox.c:82` `int os_prot_allowed(long syscall_nr, unsigned long prot)` -- W^X mirror: mmap/mprotect keep their membership but lose any request that asks * for executable memory.
- `os_no_dump` (function) `src/os_sandbox.c:92` `os_status os_no_dump(void)` -- Anti-dump defense in depth: undumpable + no core file, so neither a crash nor a foreign ptrace can exfiltrate worker...
- `os_cap_memory` (function) `src/os_sandbox.c:110` `os_status os_cap_memory(size_t bytes)` -- under a pre-existing lower hard cap, so its failure is non-fatal. struct rlimit rl = { .rlim_cur = 0, .rlim_max = 0...
- `excluded` (function) `src/os_sandbox.c:129` `* intentionally excluded (they need /proc remounting and a post-unshare fork). */
int os_namespac...`
- `os_isolate_namespaces` (function) `src/os_sandbox.c:134` `os_status os_isolate_namespaces(void)`
- `os_policy_allows` (function) `src/os_sandbox.c:146` `int os_policy_allows(long syscall_nr)`
- `os_policy_size` (function) `src/os_sandbox.c:147` `size_t os_policy_size(void)`
- `os_prot_allowed` (function) `src/os_sandbox.c:148` `int os_prot_allowed(long syscall_nr, unsigned long prot)`
- `os_no_dump` (function) `src/os_sandbox.c:151` `os_status os_no_dump(void)`
- `os_cap_memory` (function) `src/os_sandbox.c:152` `os_status os_cap_memory(size_t bytes)`
- `os_harden` (function) `src/os_sandbox.c:154` `os_status os_harden(os_violation action)`
- `os_harden_decoder` (function) `src/os_sandbox.c:155` `os_status os_harden_decoder(void)`
- `os_namespace_flags` (function) `src/os_sandbox.c:157` `int os_namespace_flags(void)`
- `os_isolate_namespaces` (function) `src/os_sandbox.c:158` `os_status os_isolate_namespaces(void)`
- `os_helper_denies` (function) `src/os_sandbox.c:159` `int os_helper_denies(long syscall_nr)`
- `os_helper_harden` (function) `src/os_sandbox.c:160` `os_status os_helper_harden(void)`
- `harden_filter` (function) `src/os_sandbox.c:189` `static os_status harden_filter(os_violation action, int soft_open)`
- `number` (function) `src/os_sandbox.c:201` `* number (x32/i386 on x86_64, AArch32 on aarch64). */ prog[n++] = (struct sock_filter)BPF_STMT(BPF_LD | BPF_W |...`
- `headroom` (function) `src/os_sandbox.c:256` `* wide headroom (room for ~125 allowed syscalls). */ prog[at_mmap].jt = (unsigned char)(prot_check - (at_mmap + 1));`
- `os_harden` (function) `src/os_sandbox.c:269` `os_status os_harden(os_violation action)`
- `os_harden_decoder` (function) `src/os_sandbox.c:271` `os_status os_harden_decoder(void)`
- `os_helper_denies` (function) `src/os_sandbox.c:291` `int os_helper_denies(long syscall_nr)`
- `os_helper_harden` (function) `src/os_sandbox.c:297` `os_status os_helper_harden(void)`
- `os_helper_denies` (function) `src/os_sandbox.c:329` `int os_helper_denies(long syscall_nr)`
- `os_helper_harden` (function) `src/os_sandbox.c:330` `os_status os_helper_harden(void)`
- `os_harden_decoder` (function) `src/os_sandbox.c:336` `os_status os_harden_decoder(void)`
- `ll_create_ruleset` (function) `src/os_sandbox.c:354` `static long ll_create_ruleset(const struct landlock_ruleset_attr *attr,
                         ...`
- `ll_add_rule` (function) `src/os_sandbox.c:359` `static long ll_add_rule(int fd, enum landlock_rule_type type,
                        const void ...`
- `ll_restrict_self` (function) `src/os_sandbox.c:364` `static long ll_restrict_self(int fd, uint32_t flags)`
- `ll_handled` (function) `src/os_sandbox.c:380` `static uint64_t ll_handled(int abi)` -- The set of FS rights the ruleset handles, masked to what this ABI supports so * landlock_create_ruleset does not...
- `ll_read_access` (function) `src/os_sandbox.c:394` `static uint64_t ll_read_access(uint64_t handled)`
- `ll_file_access` (function) `src/os_sandbox.c:400` `static uint64_t ll_file_access(uint64_t handled)`
- `os_landlock_abi` (function) `src/os_sandbox.c:411` `int os_landlock_abi(void)`
- `os_landlock_restrict` (function) `src/os_sandbox.c:417` `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)`
- `fields` (function) `src/os_sandbox.c:429` `* long as the unknown trailing fields (net/scoped) are zero, which they are. */ int rfd =...`
- `os_landlock_abi` (function) `src/os_sandbox.c:460` `int os_landlock_abi(void)`
- `os_landlock_restrict` (function) `src/os_sandbox.c:461` `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)`

## src/page_load.c
Depends on: `include/link_nav.h`, `include/page_load.h`, `include/prefetch.h`, `include/url.h`, `include/webfont_load.h`
- `dup_n` (function) `src/page_load.c:21` `static char *dup_n(const char *s, size_t n)`
- `pgl_css_free` (function) `src/page_load.c:30` `void pgl_css_free(pgl_css *c)`
- `css_sink` (function) `src/page_load.c:40` `static void css_sink(void *ctx, const char *url, const char *body, size_t len, const char *ctype)` -- c[n] = '\0'; return c; } void pgl_css_free(pgl_css *c) { if (c == NULL) return; for (size_t i = 0; i < c->n; ++i) {...
- `pgl_run` (function) `src/page_load.c:74` `void pgl_run(pgl_load *l)`
- `pgl_fonts_new` (function) `src/page_load.c:112` `pgl_fonts *pgl_fonts_new(pgl_css *css, const char *html, size_t html_len, const char *url,
      ...`
- `fetch_keep` (function) `src/page_load.c:134` `static int fetch_keep(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)` -- if (css != NULL) { f->css = *css; memset(css, 0, sizeof *css); } f->fetch = fetch; f->fetch_ctx = fetch_ctx...
- `fetch_kept` (function) `src/page_load.c:148` `static int fetch_kept(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)` -- static int fetch_keep(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype) { pgl_fonts *f =...
- `pgl_fonts_run` (function) `src/page_load.c:161` `void pgl_fonts_run(pgl_fonts *f)`
- `pgl_fonts_apply` (function) `src/page_load.c:166` `int pgl_fonts_apply(pgl_fonts *f)`
- `pgl_fonts_url` (function) `src/page_load.c:171` `const char *pgl_fonts_url(const pgl_fonts *f)`
- `pgl_fonts_free` (function) `src/page_load.c:173` `void pgl_fonts_free(pgl_fonts *f)`

## src/page_menu.c
Depends on: `include/page_menu.h`
- `height_of` (function) `src/page_menu.c:12` `static double height_of(pm_action a, double row_h)`
- `add` (function) `src/page_menu.c:15` `static pm_row *add(build *b, pm_action a, const char *label, const char *keys, int enabled)` -- /* page_menu (pm_) -- the right-click menu. spec/page_menu.md. #include "page_menu.h" #include <math.h> #include...
- `quote` (function) `src/page_menu.c:29` `static void quote(const char *s, char *out, size_t cap)` -- static pm_row *add(build *b, pm_action a, const char *label, const char *keys, int enabled) { int line = b->line &&...
- `add_extension` (function) `src/page_menu.c:38` `static void add_extension(build *b, const pm_ext *x)`
- `pm_build` (function) `src/page_menu.c:57` `size_t pm_build(const pm_ctx *c, const pm_ext *x, size_t nx, double max_h, pm_row *out, size_t cap)`
- `pm_place` (function) `src/page_menu.c:112` `void pm_place(double px, double py, double w, const pm_row *rows, size_t n,
              double ...`
- `pm_row_y` (function) `src/page_menu.c:130` `double pm_row_y(const pm_box *b, const pm_row *rows, size_t n, size_t i)`
- `pm_takes` (function) `src/page_menu.c:136` `int pm_takes(const pm_row *r)`
- `pm_row_at` (function) `src/page_menu.c:138` `int pm_row_at(const pm_box *b, const pm_row *rows, size_t n, double x, double y)`
- `pm_step` (function) `src/page_menu.c:149` `int pm_step(const pm_row *rows, size_t n, int from, int dir)`

## src/page_view.c
Depends on: `include/css_import.h`, `include/flat_tree.h`, `include/style_set.h`, `include/webfont.h`, `src/page_view_internal.h`
- `round_font` (function) `src/page_view.c:35` `int round_font(double units)` -- Rounds a font-size share (CSS_FONT_ONE units) to int, clamped to the same window one declaration gets.
- `cp1252_to_ucs` (function) `src/page_view.c:54` `static unsigned int cp1252_to_ucs(unsigned char c)` -- Unicode scalar for a Windows-1252 byte (only meaningful for c >= 0x80).
- `utf8_encode` (function) `src/page_view.c:68` `static size_t utf8_encode(unsigned int cp, char *out)` -- Encodes a BMP scalar (<= 0xFFFF, which covers all Windows-1252 targets) as * UTF-8 into out (up to 3 bytes); returns...
- `utf8_sanitized_dup` (function) `src/page_view.c:81` `static char *utf8_sanitized_dup(const char *s)`
- `positions` (function) `src/page_view.c:104` `* positions (cp == 0) keep the legacy '?' fallback. */ unsigned int cp = cp1252_to_ucs(c);`
- `dup_n` (function) `src/page_view.c:115` `char *dup_n(const char *s, size_t n)`
- `run_init_common` (function) `src/page_view.c:129` `static void run_init_common(pv_run *r)` -- Common field initialization shared by all append helpers.
- `pv_ptrmap_slot` (function) `src/page_view.c:260` `static size_t pv_ptrmap_slot(const pv_ptrmap *m, const void *k)`
- `pv_ptrmap_get` (function) `src/page_view.c:270` `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out)`
- `pv_ptrmap_put` (function) `src/page_view.c:278` `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v)`
- `pv_ptrmap_free` (function) `src/page_view.c:300` `void pv_ptrmap_free(pv_ptrmap *m)`
- `pv_node_map_init` (function) `src/page_view.c:306` `static int pv_node_map_init(pv_node_map *m)`
- `pv_node_map_free` (function) `src/page_view.c:316` `void pv_node_map_free(pv_node_map *m)`
- `pv_node_map_build` (function) `src/page_view.c:368` `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root,
                             co...` -- Builds a document-order map of all element nodes under root.
- `pv_new` (function) `src/page_view.c:379` `pv_view *pv_new(void)`
- `pv_append` (function) `src/page_view.c:383` `pv_status pv_append(pv_view *v, pv_kind kind, int heading, int block_break,
                    c...`
- `pv_append_image` (function) `src/page_view.c:419` `pv_status pv_append_image(pv_view *v, int heading, int block_break,
                          con...`
- `pv_append_input` (function) `src/page_view.c:449` `pv_status pv_append_input(pv_view *v, int heading, int block_break,
                          pv_...`
- `pv_append_video` (function) `src/page_view.c:489` `pv_status pv_append_video(pv_view *v, int heading, int block_break,
                          con...`
- `pv_append_svg` (function) `src/page_view.c:525` `pv_status pv_append_svg(pv_view *v, int heading, int block_break,
                        const c...`
- `pv_set_emphasis` (function) `src/page_view.c:554` `void pv_set_emphasis(pv_view *v, int bold, int italic)`
- `pv_set_indent` (function) `src/page_view.c:561` `void pv_set_indent(pv_view *v, int indent)`
- `pv_set_color` (function) `src/page_view.c:566` `void pv_set_color(pv_view *v, int fg_rgb)`
- `pv_set_bgcolor` (function) `src/page_view.c:571` `void pv_set_bgcolor(pv_view *v, int bg_rgb)`
- `pv_set_text_style` (function) `src/page_view.c:576` `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs,
                ...`
- `pv_set_grad_text` (function) `src/page_view.c:587` `void pv_set_grad_text(pv_view *v, int n, int angle, const int *c4)`
- `pv_settle_weights` (function) `src/page_view.c:595` `void pv_settle_weights(pv_view *v)`
- `pv_set_text_ext` (function) `src/page_view.c:605` `void pv_set_text_ext(pv_view *v, const pv_text_ext *e)`
- `ignored` (function) `src/page_view.c:651` `* source is ignored (fail-visible: never invisible text from half a
     * pattern). A real text-...`
- `pv_set_container` (function) `src/page_view.c:666` `void pv_set_container(pv_view *v, int cont_id, int cont_display,
                      int cont_g...`
- `pv_set_row_span` (function) `src/page_view.c:681` `void pv_set_row_span(pv_view *v, int row_span)`
- `pv_set_grid_area` (function) `src/page_view.c:685` `void pv_set_grid_area(pv_view *v, int row_start, int col_start)`
- `pv_set_grid` (function) `src/page_view.c:692` `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span)`
- `pv_set_grid_rows` (function) `src/page_view.c:702` `void pv_set_grid_rows(pv_view *v, int grid_rows)`
- `pv_set_cont_box` (function) `src/page_view.c:706` `void pv_set_cont_box(pv_view *v, int cont_box_id)`
- `pv_set_flex` (function) `src/page_view.c:710` `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis,
                 int...`
- `pv_set_flex_mauto` (function) `src/page_view.c:722` `void pv_set_flex_mauto(pv_view *v, int mauto)`
- `pv_set_cont_item` (function) `src/page_view.c:728` `void pv_set_cont_item(pv_view *v, int cont_item)`
- `pv_set_float_w` (function) `src/page_view.c:733` `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box,
                    ...`
- `pv_set_float` (function) `src/page_view.c:744` `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear,
                int ...`
- `pv_set_box` (function) `src/page_view.c:766` `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w,
                int box_center, int ...`
- `pv_set_box_pct` (function) `src/page_view.c:778` `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct,
                    ...`
- `pv_set_box_maxw` (function) `src/page_view.c:789` `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct)`
- `pv_set_ua_tag` (function) `src/page_view.c:796` `void pv_set_ua_tag(pv_view *v, int ua_tag)`
- `pv_set_node_id` (function) `src/page_view.c:802` `void pv_set_node_id(pv_view *v, dom_node_id node_id)`
- `pv_set_block_id` (function) `src/page_view.c:807` `void pv_set_block_id(pv_view *v, int block_id)`
- `pv_set_own_box` (function) `src/page_view.c:812` `void pv_set_own_box(pv_view *v, int box_id)`
- `pv_set_replaced_valign` (function) `src/page_view.c:817` `void pv_set_replaced_valign(pv_view *v, const css_style *cs)`
- `pv_set_oof` (function) `src/page_view.c:826` `void pv_set_oof(pv_view *v, int oof)`
- `pv_set_justify_self` (function) `src/page_view.c:831` `void pv_set_justify_self(pv_view *v, int justify_self)`
- `pv_set_block_node` (function) `src/page_view.c:836` `void pv_set_block_node(pv_view *v, dom_node_id id)`
- `pv_set_br_line` (function) `src/page_view.c:841` `void pv_set_br_line(pv_view *v, int br_line)`
- `pv_set_input_checked` (function) `src/page_view.c:846` `void pv_set_input_checked(pv_view *v, int checked)`
- `pv_set_input_extent` (function) `src/page_view.c:851` `void pv_set_input_extent(pv_view *v, int cols, int rows)`
- `pv_set_input_placeholder` (function) `src/page_view.c:858` `void pv_set_input_placeholder(pv_view *v, int ph_color)`
- `pv_svg_append_root_attrs` (function) `src/page_view.c:863` `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs,
               ...`
- `pv_placeholder_color` (function) `src/page_view.c:892` `int pv_placeholder_color(const css_style *ph)`
- `pv_set_input_select_opts` (function) `src/page_view.c:900` `void pv_set_input_select_opts(pv_view *v, const char *select_opts)`
- `pv_add_cont_def` (function) `src/page_view.c:908` `pv_status pv_add_cont_def(pv_view *v, const pv_cont_def *d)`
- `pv_cont_count` (function) `src/page_view.c:921` `size_t pv_cont_count(const pv_view *v)`
- `pv_cont_at` (function) `src/page_view.c:925` `const pv_cont_def *pv_cont_at(const pv_view *v, size_t i)`
- `pv_add_box_def` (function) `src/page_view.c:930` `pv_status pv_add_box_def(pv_view *v, const pv_box_def *d)`
- `pv_free` (function) `src/page_view.c:943` `void pv_free(pv_view *v)`
- `pv_count` (function) `src/page_view.c:964` `size_t pv_count(const pv_view *v)`
- `pv_at` (function) `src/page_view.c:968` `const pv_run *pv_at(const pv_view *v, size_t i)`
- `pv_box_count` (function) `src/page_view.c:973` `size_t pv_box_count(const pv_view *v)`
- `pv_box_at` (function) `src/page_view.c:977` `const pv_box_def *pv_box_at(const pv_view *v, size_t i)`
- `li_ordinal` (function) `src/page_view.c:987` `static int li_ordinal(const lxb_dom_node_t *li)` -- 1-based position of an <li> among its <li> siblings (an <ol> counter, basic: the `start`/`value` attributes are out...
- `roman_marker` (function) `src/page_view.c:1013` `static void roman_marker(int n, int upper, char *out, size_t cap)` -- int k = 0; if (n < 1) n = 1; while (n > 0 && k < (int)sizeof buf) { int r = (n - 1) % 26; buf[k++] = (char)((upper ?...
- `list_marker` (function) `src/page_view.c:1038` `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style,
                        c...` -- Builds the list marker for the first run of an <li>.
- `node_table_role` (function) `src/page_view.c:1067` `bx_table_role node_table_role(const lxb_dom_node_t *n, const pv_flow_reg *fr)` -- The table role of an element: its computed `display` when that names one, else the role the HTML user-agent sheet...
- `parent_is_table_internal` (function) `src/page_view.c:1128` `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr)` -- Nonzero when n's DIRECT parent is table structure that is not a cell -- a table, a row group, a row or a column group.
- `cell_has_nested_table` (function) `src/page_view.c:1160` `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr)` -- Nonzero if cell has a descendant table box: it is then a structural CONTAINER, not a leaf cell.
- `next_skip` (function) `src/page_view.c:1174` `static lxb_dom_node_t *next_skip(lxb_dom_node_t *n, const lxb_dom_node_t *root)` -- Pre-order successor that does NOT descend into n's children (used to skip an * already-decided subtree during the...
- `cell_span_attr` (function) `src/page_view.c:1184` `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len,
               ...` -- Pre-order successor that does NOT descend into n's children (used to skip an * already-decided subtree during the...
- `table_next_row` (function) `src/page_view.c:1197` `static const lxb_dom_node_t *table_next_row(const lxb_dom_node_t *table,
                        ...` -- The row after `from` among the rows of `table` in document order (from == NULL: the * first), skipping nested...
- `table_is_its_row` (function) `src/page_view.c:1212` `static int table_is_its_row(const lxb_dom_node_t *table, const pv_flow_reg *fr)` -- Cells written straight inside a table that has no row at all share ONE anonymous row (CSS 2.1 * 17.2.1), which the...
- `cell_is_rich` (function) `src/page_view.c:1265` `static int cell_is_rich(const lxb_dom_node_t *cell, const pv_flow_reg *fr)` -- Nonzero when flattening the cell to one text run would lose structure: it holds a line break, a replaced element or...
- `cell_kind` (function) `src/page_view.c:1289` `static unsigned cell_kind(pv_flow_reg *fr, const lxb_dom_node_t *cell)` -- break; } if (is_block_tag(t) || node_table_role(k, fr) == BX_TROLE_CELL) return 1; if (t == LXB_TAG_A) { size_t hl =...
- `own_cell_align` (function) `src/page_view.c:1302` `static int own_cell_align(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache)` -- The vertical-align a table element settles for the cells inside it: its author style, else its * `valign` attribute...
- `cell_content_align` (function) `src/page_view.c:1318` `int cell_content_align(const lxb_dom_node_t *cell, const css_sheet *sheet, pv_style_cache *cache)` -- Where a cell's content sits when its row is taller (CSS 2.1 17.5.3), as a css_align_kw.
- `cell_is_walked` (function) `src/page_view.c:1334` `int cell_is_walked(const lxb_dom_node_t *cell, pv_flow_reg *fr)` -- A cell whose content is walked (rich or holding a nested table) rather than collected into one run: *...
- `cell_is_grid_item` (function) `src/page_view.c:1338` `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base,
                   ...`
- `in_collected_cell` (function) `src/page_view.c:1348` `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                      ...` -- Nonzero if n's NEAREST <td>/<th> ancestor (up to base) is a COLLECTED leaf cell: its text was already emitted as one...
- `table_columns` (function) `src/page_view.c:1364` `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr)` -- Memoised per table: every run of every rich cell asks, and the scan is the whole table.
- `table_columns_scan` (function) `src/page_view.c:1373` `static int table_columns_scan(const lxb_dom_node_t *table, const pv_flow_reg *fr)`
- `style_single_text` (function) `src/page_view.c:1401` `static const char *style_single_text(const lxb_dom_node_t *n, size_t *len)` -- The single text child of <style> n (its whole sheet), or NULL when it has none or several: * only a one-piece sheet...
- `append_style_text` (function) `src/page_view.c:1415` `static int append_style_text(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap)` -- static const char *style_single_text(const lxb_dom_node_t *n, size_t *len) { const char *one = NULL; len = 0; for...
- `style_media` (function) `src/page_view.c:1438` `static const char *style_media(const lxb_dom_node_t *n, size_t *len)`
- `append_style_sheet` (function) `src/page_view.c:1446` `static int append_style_sheet(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap)` -- append_style_text honouring <style media> (HTML 4.2.6): the sheet goes inside "@media <list> {}" so the parser's own...
- `collect_style_text` (function) `src/page_view.c:1485` `static char *collect_style_text(lxb_dom_node_t *root, size_t *outlen)` -- Concatenates the text of every <style> element in the document (head included) into one owned, NUL-terminated...
- `hides_itself` (function) `src/page_view.c:1537` `static int hides_itself(const lxb_dom_node_t *p, const css_sheet *sheet, pv_style_cache *style_ca...` -- Nonzero if n or any ancestor up to base has display:none (from the <style> sheet or its inline style=). display:none...
- `in_hidden_subtree` (function) `src/page_view.c:1555` `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                      ...` -- The verdict is the element's own or its parent's, so it is kept per element: the walk stops at * the first ancestor...
- `in_boilerplate_subtree` (function) `src/page_view.c:1585` `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)` -- Nonzero if n or any ancestor up to base is page boilerplate (<nav>/<header>/ <footer>/<aside>).
- `in_closed_details_subtree` (function) `src/page_view.c:1600` `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)` -- Nonzero if n or any ancestor up to base is inside a <details> without an `open` attribute and n is NOT inside its...
- `pv_build` (function) `src/page_view.c:1620` `pv_status pv_build(const hp_document *doc, pv_view **out)`
- `pv_build_ex` (function) `src/page_view.c:1624` `pv_status pv_build_ex(const hp_document *doc, int js_enabled, pv_view **out)`
- `pv_build_full` (function) `src/page_view.c:1628` `pv_status pv_build_full(const hp_document *doc, int js_enabled, int reader,
                     ...`
- `annotate_replaced_run` (function) `src/page_view.c:1650` `void annotate_replaced_run(pv_view *v, pv_container_reg *reg,
                                  p...` -- Attaches the layout membership a replaced run needs to take part in its surroundings: flex/grid container identity...
- `tree_has_q` (function) `src/page_view.c:1725` `static int tree_has_q(const lxb_dom_node_t *root)`
- `pv_root_insets` (function) `src/page_view.c:1753` `void pv_root_insets(const css_style *body, int out[4])`
- `adopted_tail` (function) `src/page_view.c:1765` `static const char *adopted_tail(const char *ext, size_t len, size_t *head_len, size_t *tail_len)` -- The adopted tail of extern_css: the text after its LAST PV_ADOPTED_MARK (only the page writes on * either side, so a...
- `append_after` (function) `src/page_view.c:1780` `static void append_after(char **text, size_t *len, const char *tail, size_t tl)` -- static const char mark[] = PV_ADOPTED_MARK; const size_t ml = sizeof mark - 1; head_len = len; tail_len = 0; for...
- `lift_data` (function) `src/page_view.c:1794` `static char *lift_data(dr_table *refs, char *text, size_t *len)` -- text (owned) with its long data: images named by references kept in refs (spec/data_refs.md); refs == * NULL drops...
- `collect_page_css` (function) `src/page_view.c:1804` `char *collect_page_css(dr_table *refs, lxb_dom_node_t *root, const char *extern_css,
            ...` -- text (owned) with its long data: images named by references kept in refs (spec/data_refs.md); refs == * NULL drops...
- `pv_build_styled` (function) `src/page_view.c:1838` `pv_status pv_build_styled(const hp_document *doc, int js_enabled, int reader,
                   ...`
- `bg_from_inline` (function) `src/page_view.c:1848` `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block,
                        ...` -- True when the background a text run takes (resolve_context: the nearest ancestor's) is an INLINE element's: some...
- `pv_build_cached` (function) `src/page_view.c:1859` `pv_status pv_build_cached(const hp_document *doc, int js_enabled, int reader,
                   ...`
- `pv_build_cq` (function) `src/page_view.c:1866` `pv_status pv_build_cq(const hp_document *doc, int js_enabled, int reader,
                      i...`
- `append_hidden_controls` (function) `src/page_view.c:1876` `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet,
      ...` -- display:none keeps a control out of the page, not out of its form (HTML 4.10.21.4): a CSRF token in a hidden <div>...
- `pv_css_drops` (function) `src/page_view.c:1906` `pv_status pv_css_drops(const hp_document *doc, int prefers_dark,
                       const cha...` -- Diagnostic counterpart to pv_build_styled: same document, same collected CSS text, same @media/root-scope context...
- `pv_computed_new` (function) `src/page_view.c:1936` `pv_computed *pv_computed_new(const hp_document *doc, int prefers_dark, const char *extern_css,
  ...`
- `pv_computed_new_cached` (function) `src/page_view.c:1941` `pv_computed *pv_computed_new_cached(const hp_document *doc, int prefers_dark,
                   ...`
- `inherit_text` (function) `src/page_view.c:1960` `static void inherit_text(css_style *st, const css_style *up)` -- if (root == NULL) return NULL; pv_computed *pc = (pv_computed *)calloc(1, sizeof *pc); if (pc == NULL) return NULL...
- `pv_computed_get` (function) `src/page_view.c:1973` `int pv_computed_get(pv_computed *pc, const void *native_el, css_style *st,
                    do...`
- `pv_computed_var` (function) `src/page_view.c:2008` `int pv_computed_var(pv_computed *pc, const void *native_el, const char *name, char *out, size_t cap)`
- `pv_computed_free` (function) `src/page_view.c:2022` `void pv_computed_free(pv_computed *pc)`


Next: [API_p21.md](API_p21.md)
