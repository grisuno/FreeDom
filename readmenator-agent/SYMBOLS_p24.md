# Symbols (page 24 of 41)
Previous: [SYMBOLS_p23.md](SYMBOLS_p23.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `le32` | function | `src/media_probe_audio.c:8` | `static uint32_t le32(const uint8_t *p)` |
| `le64` | function | `src/media_probe_audio.c:10` | `static uint64_t le64(const uint8_t *p)` |
| `mpeg` | function | `src/media_probe_audio.c:95` | `static double mpeg(const uint8_t *d, size_t n)` |
| `mpeg_frame` | function | `src/media_probe_audio.c:71` | `static int mpeg_frame(const uint8_t *p, frame *f)` |
| `mpra_probe` | function | `src/media_probe_audio.c:130` | `int mpra_probe(const uint8_t *d, size_t n, double *seconds)` |
| `ogg` | function | `src/media_probe_audio.c:43` | `static double ogg(const uint8_t *d, size_t n)` |
| `samples` | type_alias | `src/media_probe_audio.c:67` | `typedef struct frame { uint32_t rate, kbps, samples;` |
| `wav` | function | `src/media_probe_audio.c:14` | `static double wav(const uint8_t *d, size_t n)` |
| `anim_events` | function | `src/motion.c:177` | `static void anim_events(const cmo_css *c, int i, const mo_el *e, double now, mo_event_fn fn, void...` |
| `animations` | function | `src/motion.c:188` | `static void animations(const mo_state *s, const mo_state *old, const mo_el *o, mo_el *e, double n...` |
| `by_node` | function | `src/motion.c:44` | `static int by_node(const void *a, const void *b)` |
| `find` | function | `src/motion.c:49` | `static mo_el *find(const mo_state *s, int32_t node)` |
| `mo_el` | struct | `src/motion.c:16` | `` |
| `mo_frame` | function | `src/motion.c:252` | `int mo_frame(mo_state *s, double now)` |
| `mo_free` | function | `src/motion.c:42` | `void mo_free(mo_state *s)` |
| `mo_get` | function | `src/motion.c:258` | `const cmo_vals *mo_get(const mo_state *s, int32_t node)` |
| `mo_new` | function | `src/motion.c:33` | `mo_state *mo_new(void)` |
| `mo_reset` | function | `src/motion.c:35` | `void mo_reset(mo_state *s)` |
| `mo_run` | struct | `src/motion.c:10` | `` |
| `mo_state` | struct | `src/motion.c:27` | `` |
| `mo_update` | function | `src/motion.c:217` | `int mo_update(mo_state *s, const cmo_table *t, double now, mo_event_fn fn, void *user)` |
| `progress` | function | `src/motion.c:58` | `static double progress(const mo_run *r, double now)` |
| `sample` | function | `src/motion.c:64` | `static uint32_t sample(const mo_state *s, const mo_el *e, double now, cmo_vals *out, int *moving)` |
| `spec` | type_alias | `src/motion.c:15` | `typedef struct mo_el { int32_t node, spec;` |
| `to` | type_alias | `src/motion.c:9` | `typedef struct mo_run { /* one group on its way */ cmo_vals from, to;` |
| `trans_events` | function | `src/motion.c:124` | `static void trans_events(int32_t node, uint32_t bit, double dur, double delay, mo_event_fn fn, vo...` |
| `trans_of` | function | `src/motion.c:111` | `static int trans_of(const cmo_css *c, uint32_t bit, double *dur, double *delay, cmo_ease *ease)` |
| `transitions` | function | `src/motion.c:131` | `static void transitions(const mo_state *s, const mo_el *o, mo_el *e, double now, mo_event_fn fn, ...` |
| `DELTA_FLAGS` | macro | `src/mp4_remux.c:10` | `#define DELTA_FLAGS` |
| `KEY_FLAGS` | macro | `src/mp4_remux.c:9` | `#define KEY_FLAGS` |
| `TFHD_BASE_IS_MOOF` | macro | `src/mp4_remux.c:13` | `#define TFHD_BASE_IS_MOOF` |
| `TRUN_FLAGS` | macro | `src/mp4_remux.c:11` | `#define TRUN_FLAGS` |
| `TRUN_REC` | macro | `src/mp4_remux.c:12` | `#define TRUN_REC` |
| `be32` | function | `src/mp4_remux.c:15` | `static uint32_t be32(const uint8_t *p)` |
| `be64` | function | `src/mp4_remux.c:18` | `static uint64_t be64(const uint8_t *p)` |
| `box` | struct | `src/mp4_remux.c:21` | `` |
| `box_at` | function | `src/mp4_remux.c:26` | `static int box_at(span s, box *b)` |
| `close_box` | function | `src/mp4_remux.c:206` | `static void close_box(sink *o, size_t at)` |
| `copy_trak` | function | `src/mp4_remux.c:220` | `static void copy_trak(sink *o, span s, int depth)` |
| `edit_shift` | function | `src/mp4_remux.c:75` | `static int64_t edit_shift(span trak)` |
| `find` | function | `src/mp4_remux.c:44` | `static int find(span s, const char *t, box *b)` |
| `fragment` | function | `src/mp4_remux.c:263` | `static void fragment(sink *o, const uint8_t *d, const track *t, uint32_t from, uint32_t to, uint3...` |
| `header` | function | `src/mp4_remux.c:245` | `static void header(sink *o, span moov, const track *t)` |
| `is` | function | `src/mp4_remux.c:23` | `static int is(const box *b, const char *t)` |
| `keys` | function | `src/mp4_remux.c:130` | `static int keys(track *t)` |
| `mrx_track` | function | `src/mp4_remux.c:305` | `mrx_status mrx_track(const uint8_t *d, size_t n, mrx_kind kind, uint8_t **out, size_t *out_len)` |
| `off` | type_alias | `src/mp4_remux.c:63` | `typedef struct sample { size_t off;` |
| `open_box` | function | `src/mp4_remux.c:200` | `static size_t open_box(sink *o, const char *t)` |
| `places` | function | `src/mp4_remux.c:148` | `static int places(track *t, size_t file)` |
| `put` | function | `src/mp4_remux.c:191` | `static void put(sink *o, const void *src, size_t n)` |
| `put32` | function | `src/mp4_remux.c:198` | `static void put32(sink *o, uint32_t v)` |
| `room` | function | `src/mp4_remux.c:177` | `static uint8_t *room(sink *o, size_t n)` |
| `sample` | struct | `src/mp4_remux.c:64` | `` |
| `sample_table` | function | `src/mp4_remux.c:294` | `static mrx_status sample_table(track *t, size_t file)` |
| `set32` | function | `src/mp4_remux.c:195` | `static void set32(uint8_t *p, uint32_t v)` |
| `sink` | struct | `src/mp4_remux.c:175` | `` |
| `span` | struct | `src/mp4_remux.c:20` | `` |
| `table` | function | `src/mp4_remux.c:54` | `static int table(span stbl, const char *t, size_t head, size_t rec, const uint8_t **at, uint32_t ...` |
| `times` | function | `src/mp4_remux.c:108` | `static int times(track *t)` |
| `track` | struct | `src/mp4_remux.c:66` | `` |
| `track_open` | function | `src/mp4_remux.c:87` | `static int track_open(const box *trak, mrx_kind kind, track *t)` |
| `trak` | type_alias | `src/mp4_remux.c:65` | `typedef struct track { box trak;` |
| `words` | function | `src/mp4_remux.c:212` | `static void words(sink *o, const char *t, const uint32_t *w, size_t n)` |
| `AUDIO_LEAD_US` | macro | `src/mse_player.c:25` | `#define AUDIO_LEAD_US` |
| `GET` | macro | `src/mse_player.c:300` | `#define GET(v)` |
| `MAX_PCM` | macro | `src/mse_player.c:28` | `#define MAX_PCM` |
| `MAX_PIC_BYTES` | macro | `src/mse_player.c:29` | `#define MAX_PIC_BYTES` |
| `PICS` | macro | `src/mse_player.c:24` | `#define PICS` |
| `POLL_MS` | macro | `src/mse_player.c:27` | `#define POLL_MS` |
| `RESUME_US` | macro | `src/mse_player.c:26` | `#define RESUME_US` |
| `_GNU_SOURCE` | macro | `src/mse_player.c:9` | `#define _GNU_SOURCE` |
| `data_end` | function | `src/mse_player.c:102` | `static int64_t data_end(const player *p, int64_t pos)` |
| `feeder_main` | function | `src/mse_player.c:184` | `static void *feeder_main(void *arg)` |
| `msp_advance` | function | `src/mse_player.c:516` | `int msp_advance(msp_hub *h)` |
| `msp_get_state` | function | `src/mse_player.c:576` | `msp_state msp_get_state(msp_hub *h, int node)` |
| `msp_hub` | struct | `src/mse_player.c:65` | `` |
| `msp_lock_frame` | function | `src/mse_player.c:556` | `const uint8_t *msp_lock_frame(msp_hub *h, int node, int *w, int *h_px)` |
| `msp_new` | function | `src/mse_player.c:607` | `msp_hub *msp_new(int audio)` |
| `msp_next_ms` | function | `src/mse_player.c:532` | `int msp_next_ms(msp_hub *h)` |
| `msp_ref` | function | `src/mse_player.c:622` | `msp_hub *msp_ref(msp_hub *h)` |
| `msp_request` | function | `src/mse_player.c:504` | `void msp_request(msp_hub *h, const mw_req *q, mw_rep *rep)` |
| `msp_size_serial` | function | `src/mse_player.c:597` | `unsigned msp_size_serial(msp_hub *h)` |
| `msp_stop` | function | `src/mse_player.c:640` | `void msp_stop(msp_hub *h)` |
| `msp_unlock_frame` | function | `src/mse_player.c:605` | `void msp_unlock_frame(msp_hub *h)` |
| `msp_unref` | function | `src/mse_player.c:647` | `void msp_unref(msp_hub *h)` |
| `msp_video_size` | function | `src/mse_player.c:570` | `int msp_video_size(msp_hub *h, int node, int *w, int *h_px)` |
| `now_ns` | function | `src/mse_player.c:76` | `static uint64_t now_ns(void)` |
| `pic` | struct | `src/mse_player.c:31` | `` |
| `pic_free` | function | `src/mse_player.c:129` | `static void pic_free(pic *c)` |
| `play_pcm` | function | `src/mse_player.c:252` | `static void play_pcm(track *k, int64_t pts, uint8_t *b, size_t len, int rate, int ch)` |
| `player` | type_alias | `src/mse_player.c:32` | `typedef struct player player;` |
| `player` | struct | `src/mse_player.c:53` | `` |
| `player_close` | function | `src/mse_player.c:410` | `static void player_close(player *p)` |
| `player_open` | function | `src/mse_player.c:425` | `static void player_open(player *p, int node)` |
| `pts` | type_alias | `src/mse_player.c:30` | `typedef struct pic { int64_t pts;` |
| `put` | function | `src/mse_player.c:180` | `static int put(int fd, uint8_t cmd, const void *p, size_t n)` |
| `queue_pic` | function | `src/mse_player.c:284` | `static void queue_pic(track *k, pic c)` |
| `queue_pic` | function | `src/mse_player.c:316` | `queue_pic(k, (pic)` |
| `raw_pos` | function | `src/mse_player.c:84` | `static int64_t raw_pos(const player *p, uint64_t t)` |
| `read_msg` | function | `src/mse_player.c:303` | `static int read_msg(track *k)` |
| `reader_main` | function | `src/mse_player.c:342` | `static void *reader_main(void *arg)` |
| `run` | function | `src/mse_player.c:93` | `static void run(player *p, int on, uint64_t t)` |
| `scale_pcm` | function | `src/mse_player.c:241` | `static void scale_pcm(uint8_t *b, size_t len, int volume)` |
| `seek` | function | `src/mse_player.c:400` | `static void seek(player *p, int64_t us)` |
| `serve` | function | `src/mse_player.c:445` | `static void serve(msp_hub *h, const mw_req *q, mw_rep *rep)` |
| `set_pos` | function | `src/mse_player.c:91` | `static void set_pos(player *p, int64_t us, uint64_t t)` |
| `show` | function | `src/mse_player.c:131` | `static void show(player *p, track *k)` |
| `step` | function | `src/mse_player.c:141` | `static void step(player *p, uint64_t t)` |
| `stop_locked` | function | `src/mse_player.c:631` | `static void stop_locked(msp_hub *h)` |
| `store` | function | `src/mse_player.c:432` | `static int store(player *p, track *k, const mw_req *q)` |
| `track` | struct | `src/mse_player.c:34` | `` |
| `track_down` | function | `src/mse_player.c:354` | `static void track_down(track *k)` |
| `track_up` | function | `src/mse_player.c:376` | `static void track_up(track *k, int64_t from_us)` |
| `tracks_ready` | function | `src/mse_player.c:123` | `static int tracks_ready(const player *p)` |
| `wait_ms` | function | `src/mse_player.c:172` | `static void wait_ms(msp_hub *h, int ms)` |
| `copy` | function | `src/mse_store.c:23` | `static uint8_t *copy(const uint8_t *d, size_t len)` |
| `drop` | function | `src/mse_store.c:55` | `static void drop(mst_store *s, size_t from, size_t to)` |
| `free_init_slot` | function | `src/mse_store.c:30` | `static long free_init_slot(const mst_store *s)` |
| `lower` | function | `src/mse_store.c:63` | `static size_t lower(const mst_store *s, int64_t t)` |
| `mst_add` | function | `src/mse_store.c:72` | `mst_status mst_add(mst_store *s, int64_t start_us, int64_t end_us, int64_t offset_us,            ...` |
| `mst_close` | function | `src/mse_store.c:15` | `void mst_close(mst_store *s)` |
| `mst_find` | function | `src/mse_store.c:121` | `long mst_find(const mst_store *s, int64_t t_us)` |
| `mst_open` | function | `src/mse_store.c:9` | `void mst_open(mst_store *s, size_t max_bytes)` |
| `mst_ranges` | function | `src/mse_store.c:130` | `size_t mst_ranges(const mst_store *s, mst_range *out, size_t max)` |
| `mst_remove` | function | `src/mse_store.c:114` | `void mst_remove(mst_store *s, int64_t a_us, int64_t b_us)` |
| `mst_set_file` | function | `src/mse_store.c:98` | `mst_status mst_set_file(mst_store *s, int64_t end_us, const uint8_t *d, size_t len)` |
| `mst_set_init` | function | `src/mse_store.c:40` | `mst_status mst_set_init(mst_store *s, const uint8_t *d, size_t len)` |
| `MOVE` | macro | `src/mse_wire.c:32` | `#define MOVE(io, ctx, f)` |
| `head` | function | `src/mse_wire.c:34` | `static int head(mw_io io, void *ctx, mw_req *q)` |
| `mw_read_rep` | function | `src/mse_wire.c:76` | `int mw_read_rep(mw_io r, void *ctx, mw_rep *p)` |
| `mw_read_req` | function | `src/mse_wire.c:46` | `int mw_read_req(mw_io r, void *ctx, mw_req *q)` |
| `mw_req_ok` | function | `src/mse_wire.c:11` | `int mw_req_ok(const mw_req *q)` |
| `mw_write_rep` | function | `src/mse_wire.c:69` | `int mw_write_rep(mw_io w, void *ctx, const mw_rep *p)` |
| `mw_write_req` | function | `src/mse_wire.c:39` | `int mw_write_req(mw_io w, void *ctx, const mw_req *q)` |
| `rep_head` | function | `src/mse_wire.c:64` | `static int rep_head(mw_io io, void *ctx, mw_rep *p)` |
| `rep_ok` | function | `src/mse_wire.c:58` | `static int rep_ok(const mw_rep *p)` |
| `time_ok` | function | `src/mse_wire.c:9` | `static int time_ok(int64_t t)` |
| `find` | function | `src/msg_port.c:13` | `static mp_chan *find(mp_table *t, uint64_t gid)` |
| `mp_close` | function | `src/msg_port.c:47` | `void mp_close(mp_table *t, uint32_t from, uint64_t gid, int side)` |
| `mp_gone` | function | `src/msg_port.c:53` | `void mp_gone(mp_table *t, uint32_t uid)` |
| `mp_init` | function | `src/msg_port.c:9` | `void mp_init(mp_table *t)` |
| `mp_parse` | function | `src/msg_port.c:60` | `int mp_parse(const char *s, size_t n, mp_ref *out, size_t cap)` |
| `mp_route` | function | `src/msg_port.c:39` | `int mp_route(const mp_table *t, uint32_t from, uint64_t gid, int side, uint32_t *dest)` |
| `mp_transfer` | function | `src/msg_port.c:23` | `int mp_transfer(mp_table *t, uint32_t from, uint32_t to, uint64_t gid, int side)` |
| `ok_ref` | function | `src/msg_port.c:19` | `static int ok_ref(uint64_t gid, int side)` |
| `nt_cancel` | function | `src/nav_token.c:43` | `void nt_cancel(nt_token *t)` |
| `nt_cancelled` | function | `src/nav_token.c:47` | `int nt_cancelled(const nt_token *t)` |
| `nt_foreground` | function | `src/nav_token.c:56` | `int nt_foreground(const nt_token *t)` |
| `nt_id` | function | `src/nav_token.c:76` | `uint64_t nt_id(const nt_token *t)` |
| `nt_new` | function | `src/nav_token.c:18` | `nt_token *nt_new(void)` |
| `nt_progress` | function | `src/nav_token.c:68` | `int nt_progress(const nt_token *ct, int64_t *now, int64_t *total)` |
| `nt_ref` | function | `src/nav_token.c:31` | `nt_token *nt_ref(nt_token *t)` |
| `nt_route` | function | `src/nav_token.c:78` | `nt_route_kind nt_route(const nt_token *job, const nt_token *active, nt_token *const *parked,     ...` |
| `nt_set_foreground` | function | `src/nav_token.c:52` | `void nt_set_foreground(nt_token *t, int on)` |
| `nt_set_progress` | function | `src/nav_token.c:61` | `void nt_set_progress(nt_token *t, int phase, int64_t now, int64_t total)` |
| `nt_token` | struct | `src/nav_token.c:7` | `` |
| `nt_unref` | function | `src/nav_token.c:36` | `void nt_unref(nt_token **tp)` |
| `NG_TEXT_MAX` | macro | `src/net_guard.c:10` | `#define NG_TEXT_MAX` |
| `NG_V4_LEN` | macro | `src/net_guard.c:8` | `#define NG_V4_LEN` |
| `NG_V6_LEN` | macro | `src/net_guard.c:9` | `#define NG_V6_LEN` |
| `decides` | function | `src/net_guard.c:40` | `* IPv4 decides (:: and ::1 embed 0.0.0.0 and 0.0.0.1, both in 0/8). */ if (head_zero && (s[5] == 0 \|\| s[5] ==...` |
| `ng_addr_is_private` | function | `src/net_guard.c:63` | `int ng_addr_is_private(int family, const unsigned char *addr, size_t len)` |
| `ng_ci_eq` | function | `src/net_guard.c:97` | `static int ng_ci_eq(const char *a, const char *b, size_t n)` |
| `ng_decide` | function | `src/net_guard.c:121` | `ng_verdict ng_decide(const ng_request *r, int peer_private)` |
| `ng_host_is_ip` | function | `src/net_guard.c:91` | `int ng_host_is_ip(const char *host)` |
| `ng_host_is_local` | function | `src/net_guard.c:107` | `int ng_host_is_local(const char *host)` |
| `ng_parse` | function | `src/net_guard.c:71` | `static int ng_parse(const char *text, int *family, unsigned char out[NG_V6_LEN])` |
| `ng_seg` | function | `src/net_guard.c:29` | `static unsigned ng_seg(const unsigned char a[NG_V6_LEN], int i)` |
| `ng_text_is_private` | function | `src/net_guard.c:84` | `int ng_text_is_private(const char *ip_text)` |
| `ng_v4_is_private` | function | `src/net_guard.c:12` | `static int ng_v4_is_private(const unsigned char o[NG_V4_LEN])` |
| `ng_v6_is_private` | function | `src/net_guard.c:33` | `static int ng_v6_is_private(const unsigned char a[NG_V6_LEN])` |
| `NR_MAX_HOST` | macro | `src/net_realm.c:15` | `#define NR_MAX_HOST` |
| `ends_with_realm` | function | `src/net_realm.c:23` | `static int ends_with_realm(const char *host, size_t n, const char *suffix)` |
| `host_of` | function | `src/net_realm.c:52` | `static int host_of(const char *url, char *out, size_t out_size)` |
| `lower` | function | `src/net_realm.c:17` | `static char lower(char c)` |
| `nr_classify_host` | function | `src/net_realm.c:34` | `nr_realm nr_classify_host(const char *host)` |
| `nr_classify_url` | function | `src/net_realm.c:68` | `nr_realm nr_classify_url(const char *url)` |
| `nr_realm_allows_http` | function | `src/net_realm.c:88` | `int nr_realm_allows_http(nr_realm r)` |
| `nr_realm_name` | function | `src/net_realm.c:94` | `const char *nr_realm_name(nr_realm r)` |
| `nr_route_for` | function | `src/net_realm.c:74` | `nr_route nr_route_for(const char *url, nr_config cfg)` |
| `nr_route_name` | function | `src/net_realm.c:103` | `const char *nr_route_name(nr_route r)` |
| `LL_FS_BASE` | macro | `src/os_sandbox.c:384` | `#define LL_FS_BASE` |
| `OS_ALLOWED_N` | macro | `src/os_sandbox.c:66` | `#define OS_ALLOWED_N` |
| `OS_HELPER_DENIED_N` | macro | `src/os_sandbox.c:304` | `#define OS_HELPER_DENIED_N` |
| `OS_SECCOMP_ARCH` | macro | `src/os_sandbox.c:199` | `#  define OS_SECCOMP_ARCH` |
| `OS_SECCOMP_ARCH` | macro | `src/os_sandbox.c:201` | `#  define OS_SECCOMP_ARCH` |
| `OS_SOFT_OPEN_N` | macro | `src/os_sandbox.c:76` | `#define OS_SOFT_OPEN_N` |
| `OS_UNDER_ASAN` | macro | `src/os_sandbox.c:121` | `#define OS_UNDER_ASAN` |
| `_GNU_SOURCE` | macro | `src/os_sandbox.c:13` | `#define _GNU_SOURCE` |
| `__has_feature` | macro | `src/os_sandbox.c:118` | `#define __has_feature(x)` |
| `excluded` | function | `src/os_sandbox.c:144` | `* intentionally excluded (they need /proc remounting and a post-unshare fork). */ int os_namespac...` |
| `fields` | function | `src/os_sandbox.c:444` | `* long as the unknown trailing fields (net/scoped) are zero, which they are. */ int rfd =...` |
| `harden_filter` | function | `src/os_sandbox.c:204` | `static os_status harden_filter(os_violation action, int soft_open)` |
| `headroom` | function | `src/os_sandbox.c:271` | `* wide headroom (room for ~125 allowed syscalls). */ prog[at_mmap].jt = (unsigned char)(prot_check - (at_mmap + 1));` |
| `ll_add_rule` | function | `src/os_sandbox.c:374` | `static long ll_add_rule(int fd, enum landlock_rule_type type,                         const void ...` |
| `ll_create_ruleset` | function | `src/os_sandbox.c:369` | `static long ll_create_ruleset(const struct landlock_ruleset_attr *attr,                          ...` |
| `ll_file_access` | function | `src/os_sandbox.c:415` | `static uint64_t ll_file_access(uint64_t handled)` |
| `ll_handled` | function | `src/os_sandbox.c:395` | `static uint64_t ll_handled(int abi)` |
| `ll_read_access` | function | `src/os_sandbox.c:409` | `static uint64_t ll_read_access(uint64_t handled)` |
| `ll_restrict_self` | function | `src/os_sandbox.c:379` | `static long ll_restrict_self(int fd, uint32_t flags)` |
| `number` | function | `src/os_sandbox.c:216` | `* number (x32/i386 on x86_64, AArch32 on aarch64). */ prog[n++] = (struct sock_filter)BPF_STMT(BPF_LD \| BPF_W \|...` |
| `os_cap_memory` | function | `src/os_sandbox.c:125` | `os_status os_cap_memory(size_t bytes)` |
| `os_cap_memory` | function | `src/os_sandbox.c:167` | `os_status os_cap_memory(size_t bytes)` |
| `os_decoder_soft_denies` | function | `src/os_sandbox.c:78` | `int os_decoder_soft_denies(long syscall_nr)` |
| `os_harden` | function | `src/os_sandbox.c:169` | `os_status os_harden(os_violation action)` |
| `os_harden` | function | `src/os_sandbox.c:284` | `os_status os_harden(os_violation action)` |
| `os_harden_decoder` | function | `src/os_sandbox.c:170` | `os_status os_harden_decoder(void)` |
| `os_harden_decoder` | function | `src/os_sandbox.c:286` | `os_status os_harden_decoder(void)` |
| `os_harden_decoder` | function | `src/os_sandbox.c:351` | `os_status os_harden_decoder(void)` |
| `os_helper_denies` | function | `src/os_sandbox.c:174` | `int os_helper_denies(long syscall_nr)` |
| `os_helper_denies` | function | `src/os_sandbox.c:306` | `int os_helper_denies(long syscall_nr)` |
| `os_helper_denies` | function | `src/os_sandbox.c:344` | `int os_helper_denies(long syscall_nr)` |
| `os_helper_harden` | function | `src/os_sandbox.c:175` | `os_status os_helper_harden(void)` |
| `os_helper_harden` | function | `src/os_sandbox.c:312` | `os_status os_helper_harden(void)` |
| `os_helper_harden` | function | `src/os_sandbox.c:345` | `os_status os_helper_harden(void)` |
| `os_is_helper_image` | function | `src/os_sandbox.c:486` | `int os_is_helper_image(void)` |
| `os_is_helper_image` | function | `src/os_sandbox.c:495` | `int os_is_helper_image(void)` |
| `os_isolate_namespaces` | function | `src/os_sandbox.c:149` | `os_status os_isolate_namespaces(void)` |
| `os_isolate_namespaces` | function | `src/os_sandbox.c:173` | `os_status os_isolate_namespaces(void)` |
| `os_landlock_abi` | function | `src/os_sandbox.c:426` | `int os_landlock_abi(void)` |
| `os_landlock_abi` | function | `src/os_sandbox.c:475` | `int os_landlock_abi(void)` |
| `os_landlock_restrict` | function | `src/os_sandbox.c:432` | `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)` |
| `os_landlock_restrict` | function | `src/os_sandbox.c:476` | `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)` |
| `os_namespace_flags` | function | `src/os_sandbox.c:172` | `int os_namespace_flags(void)` |
| `os_no_dump` | function | `src/os_sandbox.c:107` | `os_status os_no_dump(void)` |
| `os_no_dump` | function | `src/os_sandbox.c:166` | `os_status os_no_dump(void)` |
| `os_policy_allows` | function | `src/os_sandbox.c:84` | `int os_policy_allows(long syscall_nr)` |
| `os_policy_allows` | function | `src/os_sandbox.c:161` | `int os_policy_allows(long syscall_nr)` |
| `os_policy_size` | function | `src/os_sandbox.c:91` | `size_t os_policy_size(void)` |
| `os_policy_size` | function | `src/os_sandbox.c:162` | `size_t os_policy_size(void)` |
| `os_prot_allowed` | function | `src/os_sandbox.c:97` | `int os_prot_allowed(long syscall_nr, unsigned long prot)` |
| `os_prot_allowed` | function | `src/os_sandbox.c:163` | `int os_prot_allowed(long syscall_nr, unsigned long prot)` |
| `x86_64` | function | `src/os_sandbox.c:8` | `*  * The filter rejects any architecture other than x86_64 (ABI-confusion  * defence), allows the...` |
| `PGL_CSS_MAX_BYTES` | macro | `src/page_load.c:20` | `#define PGL_CSS_MAX_BYTES` |
| `PGL_CSS_MAX_SHEETS` | macro | `src/page_load.c:19` | `#define PGL_CSS_MAX_SHEETS` |
| `PGL_FONTS_MAX` | macro | `src/page_load.c:21` | `#define PGL_FONTS_MAX` |
| `_GNU_SOURCE` | macro | `src/page_load.c:4` | `#define _GNU_SOURCE` |
| `css_keep` | function | `src/page_load.c:42` | `static int css_keep(pgl_css *c, const char *abs, const char *body, size_t len)` |
| `css_sink` | function | `src/page_load.c:68` | `static void css_sink(void *ctx, const char *url, const char *body, size_t len, const char *ctype)` |
| `dup_n` | function | `src/page_load.c:23` | `static char *dup_n(const char *s, size_t n)` |
| `fetch_keep` | function | `src/page_load.c:150` | `static int fetch_keep(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)` |
| `fetch_kept` | function | `src/page_load.c:165` | `static int fetch_kept(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)` |
| `fetch_probe` | function | `src/page_load.c:180` | `static int fetch_probe(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)` |
| `font_probe` | struct | `src/page_load.c:179` | `` |
| `pgl_css_free` | function | `src/page_load.c:32` | `void pgl_css_free(pgl_css *c)` |
| `pgl_fonts` | struct | `src/page_load.c:114` | `` |
| `pgl_fonts_apply` | function | `src/page_load.c:219` | `int pgl_fonts_apply(pgl_fonts *f)` |
| `pgl_fonts_free` | function | `src/page_load.c:226` | `void pgl_fonts_free(pgl_fonts *f)` |
| `pgl_fonts_more` | function | `src/page_load.c:187` | `pgl_fonts *pgl_fonts_more(const pgl_fonts *prev, const char *css, size_t len, const char *url,   ...` |
| `pgl_fonts_new` | function | `src/page_load.c:126` | `pgl_fonts *pgl_fonts_new(pgl_css *css, const char *html, size_t html_len, const char *url,       ...` |
| `pgl_fonts_run` | function | `src/page_load.c:214` | `void pgl_fonts_run(pgl_fonts *f)` |
| `pgl_fonts_url` | function | `src/page_load.c:224` | `const char *pgl_fonts_url(const pgl_fonts *f)` |
| `pgl_run` | function | `src/page_load.c:88` | `void pgl_run(pgl_load *l)` |
| `PM_QUOTE` | macro | `src/page_menu.c:8` | `#define PM_QUOTE` |
| `add` | function | `src/page_menu.c:15` | `static pm_row *add(build *b, pm_action a, const char *label, const char *keys, int enabled)` |
| `add_extension` | function | `src/page_menu.c:38` | `static void add_extension(build *b, const pm_ext *x)` |
| `build` | struct | `src/page_menu.c:10` | `` |
| `height_of` | function | `src/page_menu.c:12` | `static double height_of(pm_action a, double row_h)` |
| `pm_build` | function | `src/page_menu.c:57` | `size_t pm_build(const pm_ctx *c, const pm_ext *x, size_t nx, double max_h, pm_row *out, size_t cap)` |
| `pm_place` | function | `src/page_menu.c:112` | `void pm_place(double px, double py, double w, const pm_row *rows, size_t n,               double ...` |
| `pm_row_at` | function | `src/page_menu.c:138` | `int pm_row_at(const pm_box *b, const pm_row *rows, size_t n, double x, double y)` |
| `pm_row_y` | function | `src/page_menu.c:130` | `double pm_row_y(const pm_box *b, const pm_row *rows, size_t n, size_t i)` |
| `pm_step` | function | `src/page_menu.c:149` | `int pm_step(const pm_row *rows, size_t n, int from, int dir)` |
| `pm_takes` | function | `src/page_menu.c:136` | `int pm_takes(const pm_row *r)` |
| `quote` | function | `src/page_menu.c:29` | `static void quote(const char *s, char *out, size_t cap)` |
| `_POSIX_C_SOURCE` | macro | `src/page_view.c:7` | `#define _POSIX_C_SOURCE` |
| `adopted_tail` | function | `src/page_view.c:1645` | `static const char *adopted_tail(const char *ext, size_t len, size_t *head_len, size_t *tail_len)` |
| `annotate_replaced_run` | function | `src/page_view.c:1530` | `void annotate_replaced_run(pv_view *v, pv_container_reg *reg,                                   p...` |
| `append_after` | function | `src/page_view.c:1660` | `static void append_after(char **text, size_t *len, const char *tail, size_t tl)` |
| `append_hidden_controls` | function | `src/page_view.c:1756` | `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet,       ...` |
| `append_style_sheet` | function | `src/page_view.c:1320` | `static int append_style_sheet(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap)` |
| `append_style_text` | function | `src/page_view.c:1289` | `static int append_style_text(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap)` |
| `bg_from_inline` | function | `src/page_view.c:1728` | `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block,                         ...` |
| `cell_content_align` | function | `src/page_view.c:1220` | `int cell_content_align(const lxb_dom_node_t *cell, const css_sheet *sheet, pv_style_cache *cache)` |
| `cell_has_nested_table` | function | `src/page_view.c:1052` | `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr)` |
| `cell_is_grid_item` | function | `src/page_view.c:1240` | `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base,                    ...` |
| `cell_is_walked` | function | `src/page_view.c:1236` | `int cell_is_walked(const lxb_dom_node_t *cell, pv_flow_reg *fr)` |
| `cell_kind` | function | `src/page_view.c:1191` | `static unsigned cell_kind(pv_flow_reg *fr, const lxb_dom_node_t *cell)` |
| `cell_span_attr` | function | `src/page_view.c:1076` | `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len, int max)` |
| `collect_page_css` | function | `src/page_view.c:1684` | `char *collect_page_css(dr_table *refs, lxb_dom_node_t *root, const char *extern_css,             ...` |
| `collect_style_text` | function | `src/page_view.c:1359` | `static char *collect_style_text(lxb_dom_node_t *root, size_t *outlen)` |
| `computed_cache` | function | `src/page_view.c:1855` | `static pv_style_cache *computed_cache(pv_computed *pc)` |
| `cp1252_to_ucs` | function | `src/page_view.c:53` | `static unsigned int cp1252_to_ucs(unsigned char c)` |
| `dup_n` | function | `src/page_view.c:114` | `char *dup_n(const char *s, size_t n)` |
| `hides_itself` | function | `src/page_view.c:1411` | `static int hides_itself(const lxb_dom_node_t *p, const css_sheet *sheet, pv_style_cache *style_ca...` |
| `ignored` | function | `src/page_view.c:542` | `* source is ignored (fail-visible: never invisible text from half a      * pattern). A real text-...` |
| `in_boilerplate_subtree` | function | `src/page_view.c:1465` | `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)` |
| `in_closed_details_subtree` | function | `src/page_view.c:1480` | `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)` |
| `in_collected_cell` | function | `src/page_view.c:1250` | `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                       ...` |
| `in_hidden_subtree` | function | `src/page_view.c:1435` | `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                       ...` |
| `inherit_text` | function | `src/page_view.c:1840` | `static void inherit_text(css_style *st, const css_style *up)` |
| `li_ordinal` | function | `src/page_view.c:879` | `static int li_ordinal(const lxb_dom_node_t *li)` |
| `lift_data` | function | `src/page_view.c:1674` | `static char *lift_data(dr_table *refs, char *text, size_t *len)` |
| `list_marker` | function | `src/page_view.c:930` | `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style,                         c...` |
| `next_skip` | function | `src/page_view.c:1066` | `static lxb_dom_node_t *next_skip(lxb_dom_node_t *n, const lxb_dom_node_t *root)` |
| `node_table_role` | function | `src/page_view.c:959` | `bx_table_role node_table_role(const lxb_dom_node_t *n, const pv_flow_reg *fr)` |
| `own_cell_align` | function | `src/page_view.c:1204` | `static int own_cell_align(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache)` |
| `parent_is_table_internal` | function | `src/page_view.c:1020` | `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr)` |
| `positions` | function | `src/page_view.c:103` | `* positions (cp == 0) keep the legacy '?' fallback. */ unsigned int cp = cp1252_to_ucs(c);` |
| `pv_add_box_def` | function | `src/page_view.c:821` | `pv_status pv_add_box_def(pv_view *v, const pv_box_def *d)` |
| `pv_add_cont_def` | function | `src/page_view.c:799` | `pv_status pv_add_cont_def(pv_view *v, const pv_cont_def *d)` |
| `pv_append` | function | `src/page_view.c:311` | `pv_status pv_append(pv_view *v, pv_kind kind, int heading, int block_break,                     c...` |
| `pv_append_image` | function | `src/page_view.c:335` | `pv_status pv_append_image(pv_view *v, int heading, int block_break,                           con...` |
| `pv_append_input` | function | `src/page_view.c:358` | `pv_status pv_append_input(pv_view *v, int heading, int block_break,                           pv_...` |
| `pv_append_svg` | function | `src/page_view.c:422` | `pv_status pv_append_svg(pv_view *v, int heading, int block_break,                         const c...` |
| `pv_append_video` | function | `src/page_view.c:392` | `pv_status pv_append_video(pv_view *v, int heading, int block_break,                           con...` |
| `pv_at` | function | `src/page_view.c:860` | `const pv_run *pv_at(const pv_view *v, size_t i)` |
| `pv_box_at` | function | `src/page_view.c:869` | `const pv_box_def *pv_box_at(const pv_view *v, size_t i)` |
| `pv_box_count` | function | `src/page_view.c:865` | `size_t pv_box_count(const pv_view *v)` |
| `pv_build` | function | `src/page_view.c:1500` | `pv_status pv_build(const hp_document *doc, pv_view **out)` |
| `pv_build_cached` | function | `src/page_view.c:1739` | `pv_status pv_build_cached(const hp_document *doc, int js_enabled, int reader,                    ...` |
| `pv_build_cq` | function | `src/page_view.c:1746` | `pv_status pv_build_cq(const hp_document *doc, int js_enabled, int reader,                       i...` |
| `pv_build_ex` | function | `src/page_view.c:1504` | `pv_status pv_build_ex(const hp_document *doc, int js_enabled, pv_view **out)` |
| `pv_build_full` | function | `src/page_view.c:1508` | `pv_status pv_build_full(const hp_document *doc, int js_enabled, int reader,                      ...` |
| `pv_build_styled` | function | `src/page_view.c:1718` | `pv_status pv_build_styled(const hp_document *doc, int js_enabled, int reader,                    ...` |
| `pv_computed_free` | function | `src/page_view.c:1933` | `void pv_computed_free(pv_computed *pc)` |
| `pv_computed_get` | function | `src/page_view.c:1871` | `int pv_computed_get(pv_computed *pc, const void *native_el, css_style *st,                     do...` |
| `pv_computed_new` | function | `src/page_view.c:1816` | `pv_computed *pv_computed_new(const hp_document *doc, int prefers_dark, const char *extern_css,   ...` |
| `pv_computed_new_cached` | function | `src/page_view.c:1821` | `pv_computed *pv_computed_new_cached(const hp_document *doc, int prefers_dark,                    ...` |
| `pv_computed_pseudo` | function | `src/page_view.c:1916` | `int pv_computed_pseudo(pv_computed *pc, const void *native_el, int which, css_style *st, double *...` |
| `pv_computed_stamp` | function | `src/page_view.c:1865` | `void pv_computed_stamp(pv_computed *pc, uint64_t stamp)` |
| `pv_computed_var` | function | `src/page_view.c:1903` | `int pv_computed_var(pv_computed *pc, const void *native_el, const char *name, char *out, size_t cap)` |
| `pv_cont_at` | function | `src/page_view.c:816` | `const pv_cont_def *pv_cont_at(const pv_view *v, size_t i)` |
| `pv_cont_count` | function | `src/page_view.c:812` | `size_t pv_cont_count(const pv_view *v)` |
| `pv_count` | function | `src/page_view.c:856` | `size_t pv_count(const pv_view *v)` |
| `pv_css_drops` | function | `src/page_view.c:1786` | `pv_status pv_css_drops(const hp_document *doc, int prefers_dark,                        const cha...` |
| `pv_free` | function | `src/page_view.c:834` | `void pv_free(pv_view *v)` |
| `pv_new` | function | `src/page_view.c:297` | `pv_view *pv_new(void)` |
| `pv_node_map_build` | function | `src/page_view.c:286` | `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root,                              co...` |
| `pv_node_map_free` | function | `src/page_view.c:234` | `void pv_node_map_free(pv_node_map *m)` |
| `pv_node_map_init` | function | `src/page_view.c:224` | `static int pv_node_map_init(pv_node_map *m)` |
| `pv_placeholder_color` | function | `src/page_view.c:783` | `int pv_placeholder_color(const css_style *ph)` |
| `pv_ptrmap_free` | function | `src/page_view.c:218` | `void pv_ptrmap_free(pv_ptrmap *m)` |
| `pv_ptrmap_get` | function | `src/page_view.c:188` | `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out)` |
| `pv_ptrmap_put` | function | `src/page_view.c:196` | `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v)` |
| `pv_ptrmap_slot` | function | `src/page_view.c:178` | `static size_t pv_ptrmap_slot(const pv_ptrmap *m, const void *k)` |
| `pv_root_insets` | function | `src/page_view.c:1633` | `void pv_root_insets(const css_style *body, int out[4])` |
| `pv_set_bgcolor` | function | `src/page_view.c:462` | `void pv_set_bgcolor(pv_view *v, int bg_rgb)` |
| `pv_set_block_id` | function | `src/page_view.c:698` | `void pv_set_block_id(pv_view *v, int block_id)` |
| `pv_set_block_node` | function | `src/page_view.c:727` | `void pv_set_block_node(pv_view *v, dom_node_id id)` |
| `pv_set_box` | function | `src/page_view.c:657` | `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w,                 int box_center, int ...` |
| `pv_set_box_maxw` | function | `src/page_view.c:680` | `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct)` |
| `pv_set_box_pct` | function | `src/page_view.c:669` | `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct,                     ...` |
| `pv_set_br_line` | function | `src/page_view.c:732` | `void pv_set_br_line(pv_view *v, int br_line)` |
| `pv_set_color` | function | `src/page_view.c:457` | `void pv_set_color(pv_view *v, int fg_rgb)` |
| `pv_set_cont_box` | function | `src/page_view.c:597` | `void pv_set_cont_box(pv_view *v, int cont_box_id)` |
| `pv_set_cont_item` | function | `src/page_view.c:619` | `void pv_set_cont_item(pv_view *v, int cont_item)` |
| `pv_set_container` | function | `src/page_view.c:557` | `void pv_set_container(pv_view *v, int cont_id, int cont_display,                       int cont_g...` |
| `pv_set_emphasis` | function | `src/page_view.c:445` | `void pv_set_emphasis(pv_view *v, int bold, int italic)` |
| `pv_set_flex` | function | `src/page_view.c:601` | `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis,                  int...` |
| `pv_set_flex_mauto` | function | `src/page_view.c:613` | `void pv_set_flex_mauto(pv_view *v, int mauto)` |
| `pv_set_float` | function | `src/page_view.c:635` | `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear,                 int ...` |
| `pv_set_float_w` | function | `src/page_view.c:624` | `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box,                     ...` |
| `pv_set_grad_text` | function | `src/page_view.c:478` | `void pv_set_grad_text(pv_view *v, int n, int angle, const int *c4)` |
| `pv_set_grid` | function | `src/page_view.c:583` | `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span)` |
| `pv_set_grid_area` | function | `src/page_view.c:576` | `void pv_set_grid_area(pv_view *v, int row_start, int col_start)` |
| `pv_set_grid_rows` | function | `src/page_view.c:593` | `void pv_set_grid_rows(pv_view *v, int grid_rows)` |
| `pv_set_indent` | function | `src/page_view.c:452` | `void pv_set_indent(pv_view *v, int indent)` |
| `pv_set_input_checked` | function | `src/page_view.c:737` | `void pv_set_input_checked(pv_view *v, int checked)` |
| `pv_set_input_extent` | function | `src/page_view.c:742` | `void pv_set_input_extent(pv_view *v, int cols, int rows)` |
| `pv_set_input_placeholder` | function | `src/page_view.c:749` | `void pv_set_input_placeholder(pv_view *v, int ph_color)` |
| `pv_set_input_select_opts` | function | `src/page_view.c:791` | `void pv_set_input_select_opts(pv_view *v, const char *select_opts)` |
| `pv_set_justify_self` | function | `src/page_view.c:722` | `void pv_set_justify_self(pv_view *v, int justify_self)` |
| `pv_set_node_id` | function | `src/page_view.c:693` | `void pv_set_node_id(pv_view *v, dom_node_id node_id)` |
| `pv_set_oof` | function | `src/page_view.c:717` | `void pv_set_oof(pv_view *v, int oof)` |
| `pv_set_own_box` | function | `src/page_view.c:703` | `void pv_set_own_box(pv_view *v, int box_id)` |
| `pv_set_replaced_valign` | function | `src/page_view.c:708` | `void pv_set_replaced_valign(pv_view *v, const css_style *cs)` |
| `pv_set_row_span` | function | `src/page_view.c:572` | `void pv_set_row_span(pv_view *v, int row_span)` |
| `pv_set_text_ext` | function | `src/page_view.c:496` | `void pv_set_text_ext(pv_view *v, const pv_text_ext *e)` |
| `pv_set_text_style` | function | `src/page_view.c:467` | `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs,                 ...` |
| `pv_set_ua_tag` | function | `src/page_view.c:687` | `void pv_set_ua_tag(pv_view *v, int ua_tag)` |
| `pv_settle_weights` | function | `src/page_view.c:486` | `void pv_settle_weights(pv_view *v)` |
| `pv_svg_append_root_attrs` | function | `src/page_view.c:754` | `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs,                ...` |
| `roman_marker` | function | `src/page_view.c:905` | `static void roman_marker(int n, int upper, char *out, size_t cap)` |
| `round_font` | function | `src/page_view.c:34` | `int round_font(double units)` |
| `run_init_common` | function | `src/page_view.c:128` | `static void run_init_common(pv_run *r)` |
| `run_room` | function | `src/page_view.c:301` | `static int run_room(pv_view *v)` |
| `spans_whole_group` | function | `src/page_view.c:1108` | `static int spans_whole_group(const lxb_dom_node_t *cell)` |
| `style_media` | function | `src/page_view.c:1312` | `static const char *style_media(const lxb_dom_node_t *n, size_t *len)` |
| `style_single_text` | function | `src/page_view.c:1275` | `static const char *style_single_text(const lxb_dom_node_t *n, size_t *len)` |
| `table_cell_slot` | function | `src/page_view.c:1160` | `int table_cell_slot(pv_flow_reg *fr, const lxb_dom_node_t *table, const lxb_dom_node_t *cell, pv_...` |
| `table_columns` | function | `src/page_view.c:1264` | `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr)` |
| `table_is_its_row` | function | `src/page_view.c:1103` | `static int table_is_its_row(const lxb_dom_node_t *table, const pv_flow_reg *fr)` |
| `table_next_row` | function | `src/page_view.c:1088` | `static const lxb_dom_node_t *table_next_row(const lxb_dom_node_t *table,                         ...` |
| `table_scan` | function | `src/page_view.c:1121` | `static int table_scan(const lxb_dom_node_t *table, pv_ptrmap *pos, const pv_flow_reg *fr,        ...` |
| `tree_has_q` | function | `src/page_view.c:1605` | `static int tree_has_q(const lxb_dom_node_t *root)` |
| `utf8_encode` | function | `src/page_view.c:67` | `static size_t utf8_encode(unsigned int cp, char *out)` |
| `utf8_sanitized_dup` | function | `src/page_view.c:80` | `static char *utf8_sanitized_dup(const char *s)` |
| `FREEDOM_PAGE_VIEW_INTERNAL_H` | macro | `src/page_view_internal.h:7` | `#define FREEDOM_PAGE_VIEW_INTERNAL_H` |
| `PV_ATOM_SPACE_MAX` | macro | `src/page_view_internal.h:217` | `#define PV_ATOM_SPACE_MAX` |
| `PV_BORDER_MEDIUM` | macro | `src/page_view_internal.h:889` | `#define PV_BORDER_MEDIUM` |
| `PV_CELL_NESTED` | macro | `src/page_view_internal.h:482` | `#define PV_CELL_NESTED` |
| `PV_CELL_RICH` | macro | `src/page_view_internal.h:483` | `#define PV_CELL_RICH` |
| `PV_COLOR_TOKEN_MAX` | macro | `src/page_view_internal.h:95` | `#define PV_COLOR_TOKEN_MAX` |
| `PV_COMPUTED_KEEP` | macro | `src/page_view_internal.h:514` | `#define PV_COMPUTED_KEEP` |
| `PV_CQ_NODES_MAX` | macro | `src/page_view_internal.h:390` | `#define PV_CQ_NODES_MAX` |
| `PV_DARK_CANVAS` | macro | `src/page_view_internal.h:718` | `#define PV_DARK_CANVAS` |
| `PV_DARK_FACE` | macro | `src/page_view_internal.h:721` | `#define PV_DARK_FACE` |
| `PV_DARK_LINK` | macro | `src/page_view_internal.h:720` | `#define PV_DARK_LINK` |
| `PV_DARK_TEXT` | macro | `src/page_view_internal.h:719` | `#define PV_DARK_TEXT` |
| `PV_FONT_CHAIN_MAX` | macro | `src/page_view_internal.h:67` | `#define PV_FONT_CHAIN_MAX` |
| `PV_FONT_REL_MAX` | macro | `src/page_view_internal.h:61` | `#define PV_FONT_REL_MAX` |
| `PV_FONT_REL_MIN` | macro | `src/page_view_internal.h:60` | `#define PV_FONT_REL_MIN` |
| `PV_FRAME_URL_MAX` | macro | `src/page_view_internal.h:440` | `#define PV_FRAME_URL_MAX` |
| `PV_MAX_BOXES` | macro | `src/page_view_internal.h:112` | `#define PV_MAX_BOXES` |
| `PV_MAX_DIM` | macro | `src/page_view_internal.h:55` | `#define PV_MAX_DIM` |
| `PV_MAX_GRID_COLS` | macro | `src/page_view_internal.h:103` | `#define PV_MAX_GRID_COLS` |
| `PV_MAX_INLINE_ROW_ITEMS` | macro | `src/page_view_internal.h:426` | `#define PV_MAX_INLINE_ROW_ITEMS` |
| `PV_MAX_ROW_SPAN` | macro | `src/page_view_internal.h:104` | `#define PV_MAX_ROW_SPAN` |
| `PV_MAX_STYLE_BYTES` | macro | `src/page_view_internal.h:488` | `#define PV_MAX_STYLE_BYTES` |
| `PV_NODE_MAP_INIT_CAP` | macro | `src/page_view_internal.h:83` | `#define PV_NODE_MAP_INIT_CAP` |
| `PV_ROW_WRAPPERS` | macro | `src/page_view_internal.h:425` | `#define PV_ROW_WRAPPERS` |
| `PV_STYLE_RESERVE_MAX` | macro | `src/page_view_internal.h:394` | `#define PV_STYLE_RESERVE_MAX` |
| `PV_STYLE_RETIRE_MAX` | macro | `src/page_view_internal.h:341` | `#define PV_STYLE_RETIRE_MAX` |
| `PV_SVG_MARKUP_DEPTH` | macro | `src/page_view_internal.h:813` | `#define PV_SVG_MARKUP_DEPTH` |
| `PV_TEXTLESS_DEPTH_MAX` | macro | `src/page_view_internal.h:430` | `#define PV_TEXTLESS_DEPTH_MAX` |
| `PV_UA_BUTTON_EDGE` | macro | `src/page_view_internal.h:715` | `#define PV_UA_BUTTON_EDGE` |
| `PV_UA_BUTTON_FACE` | macro | `src/page_view_internal.h:714` | `#define PV_UA_BUTTON_FACE` |
| `PV_UA_BUTTON_RADIUS` | macro | `src/page_view_internal.h:716` | `#define PV_UA_BUTTON_RADIUS` |
| `PV_UA_COLOR_H` | macro | `src/page_view_internal.h:728` | `#define PV_UA_COLOR_H` |
| `PV_UA_COLOR_W` | macro | `src/page_view_internal.h:727` | `#define PV_UA_COLOR_W` |
| `PV_UA_FIELD_RADIUS` | macro | `src/page_view_internal.h:729` | `#define PV_UA_FIELD_RADIUS` |
| `PV_UA_LINK_MARK` | macro | `src/page_view_internal.h:725` | `#define PV_UA_LINK_MARK` |
| `PV_UA_TEXT_MARK` | macro | `src/page_view_internal.h:724` | `#define PV_UA_TEXT_MARK` |
| `acquire_page_sheet` | function | `src/page_view_internal.h:832` | `shc_sheet *acquire_page_sheet(dr_table *refs, lxb_dom_node_t *root, const char *extern_css, size_t extern_len, int...` |
| `address` | function | `src/page_view_internal.h:115` | `* registry accepts must be one the solver can address (include/box_tree.h). */ _Static_assert(PV_MAX_BOXES <=...` |
| `annotate_flow_run` | function | `src/page_view_internal.h:648` | `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, const pv_cont_info *cont, const...` |
| `annotate_replaced_run` | function | `src/page_view_internal.h:872` | `void annotate_replaced_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, pv_cont_info *cont, const...` |
| `append_hidden_controls` | function | `src/page_view_internal.h:900` | `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache *cache...` |
| `apply_css_replaced_size` | function | `src/page_view_internal.h:756` | `void apply_css_replaced_size(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, int *iw, int *ih);` |
| `attr_dup` | function | `src/page_view_internal.h:836` | `char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen);` |
| `bg_from_inline` | function | `src/page_view_internal.h:898` | `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block, const css_sheet *sheet, pv_style_cache *cache);` |
| `box_reg_find` | function | `src/page_view_internal.h:656` | `int box_reg_find(const pv_box_reg *r, const lxb_dom_node_t *node);` |
| `box_reg_free` | function | `src/page_view_internal.h:655` | `void box_reg_free(pv_box_reg *r);` |
| `box_reg_has` | function | `src/page_view_internal.h:654` | `int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node);` |
| `box_reg_id` | function | `src/page_view_internal.h:657` | `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px);` |
| `box_reg_id_ex` | function | `src/page_view_internal.h:750` | `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px, const css_sheet...` |
| `boxdef_from_style` | function | `src/page_view_internal.h:638` | `void boxdef_from_style(pv_box_def *d, const css_style *cs);` |
| `cached_element_style_ref` | function | `src/page_view_internal.h:736` | `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);` |
| `cap` | function | `src/page_view_internal.h:789` | `* depth cap (the caller then keeps n's own run). */ int has_flow_content(const lxb_dom_node_t *n, const...` |
| `causes_block_break` | function | `src/page_view_internal.h:622` | `int causes_block_break(lxb_tag_id_t t, css_display display);` |
| `cell_content_align` | function | `src/page_view_internal.h:860` | `int cell_content_align(const lxb_dom_node_t *cell, const css_sheet *sheet, pv_style_cache *cache);` |
| `cell_has_nested_table` | function | `src/page_view_internal.h:856` | `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr);` |
| `cell_is_grid_item` | function | `src/page_view_internal.h:862` | `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base, pv_flow_reg *fr);` |
| `cell_is_walked` | function | `src/page_view_internal.h:861` | `int cell_is_walked(const lxb_dom_node_t *cell, pv_flow_reg *fr);` |
| `cell_span_attr` | function | `src/page_view_internal.h:857` | `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len, int max);` |
| `chain` | type_alias | `src/page_view_internal.h:312` | `typedef struct pv_var_node { cvr_chain chain;` |
| `child` | function | `src/page_view_internal.h:123` | `* child (NULL = anonymous item: text directly inside the container);` |
| `clears_floats` | function | `src/page_view_internal.h:675` | `int clears_floats(const css_style *cs);` |
| `col_free_share` | function | `src/page_view_internal.h:776` | `int col_free_share(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache, int...` |
| `collapse_ws` | function | `src/page_view_internal.h:816` | `char *collapse_ws(const char *s, size_t n);` |
| `collect_page_css` | function | `src/page_view_internal.h:884` | `char *collect_page_css(dr_table *refs, lxb_dom_node_t *root, const char *extern_css, size_t extern_len, size_t *outlen);` |
| `collect_root_scope` | function | `src/page_view_internal.h:831` | `char *collect_root_scope(lxb_dom_node_t *root);` |
| `collect_text` | function | `src/page_view_internal.h:840` | `char *collect_text(const lxb_dom_node_t *el);` |
| `cols` | type_alias | `src/page_view_internal.h:125` | `typedef struct pv_cont_info { int id, display, gap, justify, cols;` |
| `cont_reg_free` | function | `src/page_view_internal.h:642` | `void cont_reg_free(pv_container_reg *reg);` |
| `cont_reg_init` | function | `src/page_view_internal.h:641` | `int cont_reg_init(pv_container_reg *reg, size_t cap);` |
| `container_id` | function | `src/page_view_internal.h:643` | `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node);` |
| `control_chars` | function | `src/page_view_internal.h:843` | `int control_chars(lxb_dom_element_t *el, const char *name);` |
| `control_lock` | function | `src/page_view_internal.h:842` | `int control_lock(lxb_dom_element_t *el);` |
| `css_has_boxdeco` | function | `src/page_view_internal.h:640` | `int css_has_boxdeco(const css_style *cs);` |
| `css_has_hbox` | function | `src/page_view_internal.h:634` | `int css_has_hbox(const css_style *cs);` |
| `css_hbox_resolve` | function | `src/page_view_internal.h:636` | `void css_hbox_resolve(const css_style *cs, pv_box_info *out);` |
| `css_inline_boxdeco` | function | `src/page_view_internal.h:781` | `int css_inline_boxdeco(const css_style *cs);` |
| `css_replaced_h_fixed` | function | `src/page_view_internal.h:761` | `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);` |
| `css_to_fx_justify` | function | `src/page_view_internal.h:772` | `int css_to_fx_justify(css_justify j);` |
| `describe_control` | function | `src/page_view_internal.h:844` | `int describe_control(lxb_dom_element_t *el, lxb_tag_id_t tag, const lxb_dom_node_t *node, pv_input_type *out_type...` |
| `dup_n` | function | `src/page_view_internal.h:519` | `char *dup_n(const char *s, size_t n);` |
| `element_is_content_leaf` | function | `src/page_view_internal.h:796` | `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);` |
| `find_body` | function | `src/page_view_internal.h:827` | `lxb_dom_node_t *find_body(lxb_dom_node_t *root);` |
| `flex_column_flows_as_block` | function | `src/page_view_internal.h:774` | `int flex_column_flows_as_block(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache...` |
| `float_line_flag` | function | `src/page_view_internal.h:681` | `void float_line_flag(oof_line *o, pv_view *v);` |
| `float_line_step` | function | `src/page_view_internal.h:679` | `void float_line_step(oof_line *o, pv_view *v, const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache...` |
| `font_color_attr` | function | `src/page_view_internal.h:630` | `int font_color_attr(lxb_dom_element_t *el);` |
| `form_for` | function | `src/page_view_internal.h:838` | `int form_for(const form_table *ft, const lxb_dom_node_t *n, const lxb_dom_node_t *base);` |
| `form_rec` | struct | `src/page_view_internal.h:453` | `` |
| `form_table` | struct | `src/page_view_internal.h:459` | `` |
| `forms_add` | function | `src/page_view_internal.h:837` | `int forms_add(form_table *ft, const lxb_dom_node_t *node);` |
| `forms_free` | function | `src/page_view_internal.h:835` | `void forms_free(form_table *ft);` |
| `gap_clear_of` | function | `src/page_view_internal.h:604` | `int gap_clear_of(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);` |
| `generates_box_style` | function | `src/page_view_internal.h:620` | `int generates_box_style(lxb_tag_id_t t, const css_style *cs);` |
| `heading_level` | function | `src/page_view_internal.h:626` | `int heading_level(lxb_tag_id_t t);` |
| `id` | function | `src/page_view_internal.h:147` | `* group id (-1 = the nearest IS the outermost: single-level float, the * painter's old path);` |
| `ignored` | function | `src/page_view_internal.h:94` | `* color and is ignored (fail closed). */ #define PV_COLOR_TOKEN_MAX 64u /* --- author flex/grid container layout...` |
| `in_boilerplate_subtree` | function | `src/page_view_internal.h:870` | `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);` |
| `in_closed_details_subtree` | function | `src/page_view_internal.h:871` | `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);` |
| `in_collected_cell` | function | `src/page_view_internal.h:864` | `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base, pv_flow_reg *fr);` |
| `in_hidden_subtree` | function | `src/page_view_internal.h:867` | `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...` |
| `in_skipped_subtree` | function | `src/page_view_internal.h:628` | `int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, int js_enabled);` |
| `inherited_text_color` | function | `src/page_view_internal.h:744` | `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);` |
| `is_block_like` | function | `src/page_view_internal.h:600` | `int is_block_like(lxb_tag_id_t t, css_display display);` |
| `is_block_like_style` | function | `src/page_view_internal.h:619` | `int is_block_like_style(lxb_tag_id_t t, const css_style *cs);` |
| `is_block_tag` | function | `src/page_view_internal.h:599` | `int is_block_tag(lxb_tag_id_t t);` |

Next: [SYMBOLS_p25.md](SYMBOLS_p25.md)
