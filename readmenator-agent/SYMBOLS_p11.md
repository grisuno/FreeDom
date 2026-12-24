# Symbols (page 11 of 36)
Previous: [SYMBOLS_p10.md](SYMBOLS_p10.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `LS_SALT_LEN` | macro | `include/local_store.h:27` | `#define LS_SALT_LEN` |
| `LS_TAG_LEN` | macro | `include/local_store.h:29` | `#define LS_TAG_LEN` |
| `ls_aead` | enum | `include/local_store.h:34` | `` |
| `ls_free` | function | `include/local_store.h:80` | `void ls_free(uint8_t *buf, size_t len);` |
| `ls_status` | enum | `include/local_store.h:39` | `` |
| `FREEDOM_MASK_CACHE_H` | macro | `include/mask_cache.h:2` | `#define FREEDOM_MASK_CACHE_H` |
| `h` | type_alias | `include/mask_cache.h:17` | `typedef struct mkc_key { int w, h;` |
| `mkc_bytes` | function | `include/mask_cache.h:48` | `size_t mkc_bytes(const mkc_cache *c);` |
| `mkc_cache` | type_alias | `include/mask_cache.h:24` | `typedef struct mkc_cache mkc_cache;` |
| `mkc_clear` | function | `include/mask_cache.h:35` | `void mkc_clear(mkc_cache *c);` |
| `mkc_count` | function | `include/mask_cache.h:49` | `size_t mkc_count(const mkc_cache *c);` |
| `mkc_free` | function | `include/mask_cache.h:32` | `void mkc_free(mkc_cache *c);` |
| `mkc_get` | function | `include/mask_cache.h:39` | `const unsigned char *mkc_get(mkc_cache *c, const mkc_key *k, int *stride);` |
| `mkc_key` | struct | `include/mask_cache.h:17` | `` |
| `mkc_new` | function | `include/mask_cache.h:29` | `mkc_cache *mkc_new(size_t byte_budget, size_t max_entries);` |
| `mkc_put` | function | `include/mask_cache.h:45` | `unsigned char *mkc_put(mkc_cache *c, const mkc_key *k, int stride);` |
| `FREEDOM_MEDIA_CONVERT_H` | macro | `include/media_convert.h:2` | `#define FREEDOM_MEDIA_CONVERT_H` |
| `MCV_MAX_CHANNELS` | macro | `include/media_convert.h:17` | `#define MCV_MAX_CHANNELS` |
| `MCV_MAX_DIM` | macro | `include/media_convert.h:16` | `#define MCV_MAX_DIM` |
| `MCV_MAX_SAMPLES` | macro | `include/media_convert.h:18` | `#define MCV_MAX_SAMPLES` |
| `mcv_audio` | function | `include/media_convert.h:33` | `void mcv_audio(const AVFrame *f, uint8_t *dst, int channels);` |
| `mcv_pcm_bytes` | function | `include/media_convert.h:29` | `size_t mcv_pcm_bytes(int samples, int channels);` |
| `mcv_video` | function | `include/media_convert.h:26` | `int mcv_video(struct SwsContext **sws, const AVFrame *f, uint8_t *dst, int w, int h);` |
| `mcv_video_bytes` | function | `include/media_convert.h:22` | `size_t mcv_video_bytes(int w, int h);` |
| `FREEDOM_MEDIA_DECODER_H` | macro | `include/media_decoder.h:2` | `#define FREEDOM_MEDIA_DECODER_H` |
| `MD_MAX_CATCHUP_READS` | macro | `include/media_decoder.h:68` | `#define MD_MAX_CATCHUP_READS` |
| `MD_MAX_SEGMENT_BYTES` | macro | `include/media_decoder.h:49` | `#define MD_MAX_SEGMENT_BYTES` |
| `MD_PACE_MAX_LAG_MS` | macro | `include/media_decoder.h:61` | `#define MD_PACE_MAX_LAG_MS` |
| `MD_PACE_MAX_STEP_MS` | macro | `include/media_decoder.h:65` | `#define MD_PACE_MAX_STEP_MS` |
| `epoch_ms` | type_alias | `include/media_decoder.h:69` | `typedef struct md_pacer { uint64_t epoch_ms;` |
| `md_cmd` | enum | `include/media_decoder.h:29` | `` |
| `md_pace_due_ms` | function | `include/media_decoder.h:82` | `static inline uint64_t md_pace_due_ms(md_pacer *p, uint64_t now_ms,                              ...` |
| `md_pacer` | struct | `include/media_decoder.h:70` | `` |
| `md_resp` | enum | `include/media_decoder.h:41` | `` |
| `media_decoder_run` | function | `include/media_decoder.h:102` | `void media_decoder_run(int out_fd, int cmd_fd);` |
| `media_decoder_spawn` | function | `include/media_decoder.h:107` | `int media_decoder_spawn(pid_t *pid, int *out_fd, int *cmd_fd);` |
| `FREEDOM_MEDIA_FRAMES_H` | macro | `include/media_frames.h:2` | `#define FREEDOM_MEDIA_FRAMES_H` |
| `MF_DEADLINE_MS` | macro | `include/media_frames.h:22` | `#define MF_DEADLINE_MS` |
| `MF_MAX_FRAMES` | macro | `include/media_frames.h:18` | `#define MF_MAX_FRAMES` |
| `MF_MAX_INPUT` | macro | `include/media_frames.h:17` | `#define MF_MAX_INPUT` |
| `MF_MAX_PTS_US` | macro | `include/media_frames.h:23` | `#define MF_MAX_PTS_US` |
| `MF_MAX_SIDE` | macro | `include/media_frames.h:20` | `#define MF_MAX_SIDE` |
| `MF_MAX_TOTAL_BYTES` | macro | `include/media_frames.h:21` | `#define MF_MAX_TOTAL_BYTES` |
| `MF_STEP_US` | macro | `include/media_frames.h:19` | `#define MF_STEP_US` |
| `f` | type_alias | `include/media_frames.h:31` | `typedef struct mf_set { mf_frame f[MF_MAX_FRAMES];` |
| `mf_admit` | function | `include/media_frames.h:45` | `int mf_admit(const mf_set *s, int64_t pts_us, uint32_t w, uint32_t h);` |
| `mf_at` | function | `include/media_frames.h:53` | `int mf_at(const mf_set *s, int64_t t_us);` |
| `mf_decode_media` | function | `include/media_frames.h:64` | `int mf_decode_media(const uint8_t *bytes, size_t len, mf_set *out);` |
| `mf_frame` | struct | `include/media_frames.h:26` | `` |
| `mf_free` | function | `include/media_frames.h:40` | `void mf_free(mf_set *s);` |
| `mf_init` | function | `include/media_frames.h:38` | `void mf_init(mf_set *s);` |
| `mf_push` | function | `include/media_frames.h:49` | `int mf_push(mf_set *s, int64_t pts_us, uint32_t w, uint32_t h, uint8_t *argb);` |
| `mf_read` | function | `include/media_frames.h:60` | `int mf_read(mf_io_fn rd, void *ctx, mf_set *out);` |
| `mf_set` | struct | `include/media_frames.h:32` | `` |
| `mf_write` | function | `include/media_frames.h:57` | `int mf_write(mf_io_fn wr, void *ctx, const mf_set *s);` |
| `pts_us` | type_alias | `include/media_frames.h:26` | `typedef struct mf_frame { int64_t pts_us;` |
| `FREEDOM_MEDIA_PROBE_H` | macro | `include/media_probe.h:2` | `#define FREEDOM_MEDIA_PROBE_H` |
| `MPR_MAX_BOXES` | macro | `include/media_probe.h:17` | `#define MPR_MAX_BOXES` |
| `MPR_MAX_DEPTH` | macro | `include/media_probe.h:16` | `#define MPR_MAX_DEPTH` |
| `MPR_MAX_DIM` | macro | `include/media_probe.h:18` | `#define MPR_MAX_DIM` |
| `MPR_MAX_DURATION_S` | macro | `include/media_probe.h:19` | `#define MPR_MAX_DURATION_S` |
| `container` | type_alias | `include/media_probe.h:22` | `typedef struct mpr_info { mpr_container container;` |
| `mpr_container` | enum | `include/media_probe.h:21` | `` |
| `mpr_info` | struct | `include/media_probe.h:23` | `` |
| `mpr_status` | enum | `include/media_probe.h:30` | `` |
| `FREEDOM_MOTION_H` | macro | `include/motion.h:7` | `#define FREEDOM_MOTION_H` |
| `mo_frame` | function | `include/motion.h:31` | `int mo_frame(mo_state *s, double now);` |
| `mo_free` | function | `include/motion.h:23` | `void mo_free(mo_state *s);` |
| `mo_get` | function | `include/motion.h:33` | `const cmo_vals *mo_get(const mo_state *s, int32_t node);` |
| `mo_new` | function | `include/motion.h:22` | `mo_state *mo_new(void);` |
| `mo_reset` | function | `include/motion.h:25` | `void mo_reset(mo_state *s);` |
| `mo_state` | type_alias | `include/motion.h:14` | `typedef struct mo_state mo_state;` |
| `mo_update` | function | `include/motion.h:29` | `int mo_update(mo_state *s, const cmo_table *t, double now, mo_event_fn fn, void *user);` |
| `FREEDOM_MSE_PLAYER_H` | macro | `include/mse_player.h:2` | `#define FREEDOM_MSE_PLAYER_H` |
| `msp_advance` | function | `include/mse_player.h:37` | `int msp_advance(msp_hub *h);` |
| `msp_hub` | type_alias | `include/mse_player.h:20` | `typedef struct msp_hub msp_hub;` |
| `msp_lock_frame` | function | `include/mse_player.h:43` | `const uint8_t *msp_lock_frame(msp_hub *h, int node, int *w, int *h_px);` |
| `msp_new` | function | `include/mse_player.h:24` | `msp_hub *msp_new(int audio);` |
| `msp_next_ms` | function | `include/mse_player.h:39` | `int msp_next_ms(msp_hub *h);` |
| `msp_ref` | function | `include/mse_player.h:25` | `msp_hub *msp_ref(msp_hub *h);` |
| `msp_request` | function | `include/mse_player.h:34` | `void msp_request(msp_hub *h, const mw_req *q, mw_rep *rep);` |
| `msp_size_serial` | function | `include/mse_player.h:48` | `unsigned msp_size_serial(msp_hub *h);` |
| `msp_stop` | function | `include/mse_player.h:29` | `void msp_stop(msp_hub *h);` |
| `msp_unlock_frame` | function | `include/mse_player.h:44` | `void msp_unlock_frame(msp_hub *h);` |
| `msp_unref` | function | `include/mse_player.h:31` | `void msp_unref(msp_hub *h);` |
| `msp_video_size` | function | `include/mse_player.h:46` | `int msp_video_size(msp_hub *h, int node, int *w, int *h_px);` |
| `FREEDOM_MSE_STORE_H` | macro | `include/mse_store.h:2` | `#define FREEDOM_MSE_STORE_H` |
| `MST_GAP_US` | macro | `include/mse_store.h:23` | `#define MST_GAP_US` |
| `MST_MAX_BYTES_AUDIO` | macro | `include/mse_store.h:21` | `#define MST_MAX_BYTES_AUDIO` |
| `MST_MAX_BYTES_VIDEO` | macro | `include/mse_store.h:20` | `#define MST_MAX_BYTES_VIDEO` |
| `MST_MAX_INITS` | macro | `include/mse_store.h:18` | `#define MST_MAX_INITS` |
| `MST_MAX_INIT_BYTES` | macro | `include/mse_store.h:19` | `#define MST_MAX_INIT_BYTES` |
| `MST_MAX_SEGS` | macro | `include/mse_store.h:17` | `#define MST_MAX_SEGS` |
| `end_us` | type_alias | `include/mse_store.h:26` | `typedef struct mst_seg { int64_t start_us, end_us;` |
| `end_us` | type_alias | `include/mse_store.h:46` | `typedef struct mst_range { int64_t start_us, end_us;` |
| `init` | type_alias | `include/mse_store.h:34` | `typedef struct mst_store { mst_init init[MST_MAX_INITS];` |
| `mst_close` | function | `include/mse_store.h:50` | `void mst_close(mst_store *s);` |
| `mst_find` | function | `include/mse_store.h:63` | `long mst_find(const mst_store *s, int64_t t_us);` |
| `mst_init` | struct | `include/mse_store.h:25` | `` |
| `mst_open` | function | `include/mse_store.h:49` | `void mst_open(mst_store *s, size_t max_bytes);` |
| `mst_range` | struct | `include/mse_store.h:47` | `` |
| `mst_ranges` | function | `include/mse_store.h:65` | `size_t mst_ranges(const mst_store *s, mst_range *out, size_t max);` |
| `mst_remove` | function | `include/mse_store.h:59` | `void mst_remove(mst_store *s, int64_t a_us, int64_t b_us);` |
| `mst_seg` | struct | `include/mse_store.h:27` | `` |
| `mst_status` | enum | `include/mse_store.h:43` | `` |
| `mst_store` | struct | `include/mse_store.h:35` | `` |
| `FREEDOM_MSE_WIRE_H` | macro | `include/mse_wire.h:2` | `#define FREEDOM_MSE_WIRE_H` |
| `MW_F_ENDED` | macro | `include/mse_wire.h:52` | `#define MW_F_ENDED` |
| `MW_F_PLAYING` | macro | `include/mse_wire.h:50` | `#define MW_F_PLAYING` |
| `MW_F_SEEKING` | macro | `include/mse_wire.h:53` | `#define MW_F_SEEKING` |
| `MW_F_WAITING` | macro | `include/mse_wire.h:51` | `#define MW_F_WAITING` |
| `MW_MAX_PAYLOAD` | macro | `include/mse_wire.h:21` | `#define MW_MAX_PAYLOAD` |
| `MW_MAX_PLAYERS` | macro | `include/mse_wire.h:18` | `#define MW_MAX_PLAYERS` |
| `MW_MAX_RANGES` | macro | `include/mse_wire.h:20` | `#define MW_MAX_RANGES` |
| `MW_MAX_RATE` | macro | `include/mse_wire.h:24` | `#define MW_MAX_RATE` |
| `MW_MAX_SB` | macro | `include/mse_wire.h:19` | `#define MW_MAX_SB` |
| `MW_MAX_TIME_US` | macro | `include/mse_wire.h:22` | `#define MW_MAX_TIME_US` |
| `MW_RATE_ONE` | macro | `include/mse_wire.h:23` | `#define MW_RATE_ONE` |
| `mw_op` | enum | `include/mse_wire.h:26` | `` |
| `mw_read_rep` | function | `include/mse_wire.h:72` | `int mw_read_rep(mw_io r, void *ctx, mw_rep *p);` |
| `mw_read_req` | function | `include/mse_wire.h:70` | `int mw_read_req(mw_io r, void *ctx, mw_req *q);` |
| `mw_rep` | struct | `include/mse_wire.h:55` | `` |
| `mw_req` | struct | `include/mse_wire.h:42` | `` |
| `mw_req_ok` | function | `include/mse_wire.h:67` | `int mw_req_ok(const mw_req *q);` |
| `mw_write_rep` | function | `include/mse_wire.h:71` | `int mw_write_rep(mw_io w, void *ctx, const mw_rep *p);` |
| `mw_write_req` | function | `include/mse_wire.h:69` | `int mw_write_req(mw_io w, void *ctx, const mw_req *q);` |
| `sb` | type_alias | `include/mse_wire.h:41` | `typedef struct mw_req { uint32_t op, player, sb;` |
| `status` | type_alias | `include/mse_wire.h:54` | `typedef struct mw_rep { int32_t status;` |
| `FREEDOM_MSG_PORT_H` | macro | `include/msg_port.h:2` | `#define FREEDOM_MSG_PORT_H` |
| `MP_GID_MAX` | macro | `include/msg_port.h:19` | `#define MP_GID_MAX` |
| `MP_MAX_CHANNELS` | macro | `include/msg_port.h:17` | `#define MP_MAX_CHANNELS` |
| `MP_MAX_PER_MSG` | macro | `include/msg_port.h:18` | `#define MP_MAX_PER_MSG` |
| `c` | type_alias | `include/msg_port.h:25` | `typedef struct mp_table { mp_chan c[MP_MAX_CHANNELS];` |
| `gid` | type_alias | `include/msg_port.h:20` | `typedef struct mp_chan { uint64_t gid;` |
| `gid` | type_alias | `include/msg_port.h:27` | `typedef struct mp_ref { uint64_t gid;` |
| `mp_chan` | struct | `include/msg_port.h:21` | `` |
| `mp_close` | function | `include/msg_port.h:40` | `void mp_close(mp_table *t, uint32_t from, uint64_t gid, int side);` |
| `mp_gone` | function | `include/msg_port.h:43` | `void mp_gone(mp_table *t, uint32_t uid);` |
| `mp_init` | function | `include/msg_port.h:30` | `void mp_init(mp_table *t);` |
| `mp_parse` | function | `include/msg_port.h:48` | `int mp_parse(const char *s, size_t n, mp_ref *out, size_t cap);` |
| `mp_ref` | struct | `include/msg_port.h:28` | `` |
| `mp_route` | function | `include/msg_port.h:37` | `int mp_route(const mp_table *t, uint32_t from, uint64_t gid, int side, uint32_t *dest);` |
| `mp_table` | struct | `include/msg_port.h:26` | `` |
| `mp_transfer` | function | `include/msg_port.h:34` | `int mp_transfer(mp_table *t, uint32_t from, uint32_t to, uint64_t gid, int side);` |
| `FREEDOM_NAV_TOKEN_H` | macro | `include/nav_token.h:2` | `#define FREEDOM_NAV_TOKEN_H` |
| `nt_cancel` | function | `include/nav_token.h:23` | `void nt_cancel(nt_token *t);` |
| `nt_cancelled` | function | `include/nav_token.h:24` | `int nt_cancelled(const nt_token *t);` |
| `nt_foreground` | function | `include/nav_token.h:26` | `int nt_foreground(const nt_token *t);` |
| `nt_id` | function | `include/nav_token.h:27` | `uint64_t nt_id(const nt_token *t);` |
| `nt_new` | function | `include/nav_token.h:20` | `nt_token *nt_new(void);` |
| `nt_progress` | function | `include/nav_token.h:32` | `int nt_progress(const nt_token *t, int64_t *now, int64_t *total);` |
| `nt_ref` | function | `include/nav_token.h:21` | `nt_token *nt_ref(nt_token *t);` |
| `nt_route_kind` | enum | `include/nav_token.h:18` | `` |
| `nt_set_foreground` | function | `include/nav_token.h:25` | `void nt_set_foreground(nt_token *t, int on);` |
| `nt_set_progress` | function | `include/nav_token.h:31` | `void nt_set_progress(nt_token *t, int phase, int64_t now, int64_t total);` |
| `nt_token` | type_alias | `include/nav_token.h:15` | `typedef struct nt_token nt_token;` |
| `nt_unref` | function | `include/nav_token.h:22` | `void nt_unref(nt_token **t);` |
| `FREEDOM_NET_GUARD_H` | macro | `include/net_guard.h:9` | `#define FREEDOM_NET_GUARD_H` |
| `NG_FAMILY_V4` | macro | `include/net_guard.h:22` | `#define NG_FAMILY_V4` |
| `NG_FAMILY_V6` | macro | `include/net_guard.h:23` | `#define NG_FAMILY_V6` |
| `ng_addr_is_private` | function | `include/net_guard.h:38` | `int ng_addr_is_private(int family, const unsigned char *addr, size_t len);` |
| `ng_host_is_ip` | function | `include/net_guard.h:46` | `int ng_host_is_ip(const char *host);` |
| `ng_host_is_local` | function | `include/net_guard.h:50` | `int ng_host_is_local(const char *host);` |
| `ng_request` | struct | `include/net_guard.h:26` | `` |
| `ng_text_is_private` | function | `include/net_guard.h:42` | `int ng_text_is_private(const char *ip_text);` |
| `ng_verdict` | enum | `include/net_guard.h:20` | `` |
| `FREEDOM_NET_REALM_H` | macro | `include/net_realm.h:2` | `#define FREEDOM_NET_REALM_H` |
| `NR_ROUTE_BLOCKED` | function | `include/net_realm.h:57` | `* NR_ROUTE_BLOCKED (fail closed: never route what cannot be classified). A realm * whose proxy is not enabled =>...` |
| `address` | function | `include/net_realm.h:62` | `* and encrypts by its address (the I2P destination / onion key), so http over it is * not a downgrade. Currently...` |
| `nr_config` | struct | `include/net_realm.h:42` | `` |
| `nr_realm` | enum | `include/net_realm.h:29` | `` |
| `nr_realm_allows_http` | function | `include/net_realm.h:66` | `int nr_realm_allows_http(nr_realm r);` |
| `nr_realm_name` | function | `include/net_realm.h:69` | `const char *nr_realm_name(nr_realm r);` |
| `nr_route` | enum | `include/net_realm.h:35` | `` |
| `nr_route_name` | function | `include/net_realm.h:70` | `const char *nr_route_name(nr_route r);` |
| `tor_enabled` | type_alias | `include/net_realm.h:41` | `typedef struct nr_config { int tor_enabled;` |
| `FREEDOM_OS_SANDBOX_H` | macro | `include/os_sandbox.h:2` | `#define FREEDOM_OS_SANDBOX_H` |
| `denied` | function | `include/os_sandbox.h:60` | `* request PROT_EXEC are denied (see os_prot_allowed). * Returns OS_ERR_UNSUPPORTED on platforms without seccomp-bpf...` |
| `flags` | function | `include/os_sandbox.h:40` | `* permission also depends on the protection flags (see os_prot_allowed / W^X). */ int os_policy_allows(long syscall_nr);` |
| `namespace` | function | `include/os_sandbox.h:98` | `* namespace (the unprivileged enabler), network (the worker never needs the * network -- the parent fetches and...` |
| `os_decoder_soft_denies` | function | `include/os_sandbox.h:69` | `int os_decoder_soft_denies(long syscall_nr);` |
| `os_fs_access` | enum | `include/os_sandbox.h:125` | `` |
| `os_fs_rule` | struct | `include/os_sandbox.h:131` | `` |
| `os_helper_denies` | function | `include/os_sandbox.h:92` | `int os_helper_denies(long syscall_nr);` |
| `os_landlock_abi` | function | `include/os_sandbox.h:137` | `int os_landlock_abi(void);` |
| `os_namespace_flags` | function | `include/os_sandbox.h:104` | `int os_namespace_flags(void);` |
| `os_policy_size` | function | `include/os_sandbox.h:44` | `size_t os_policy_size(void);` |
| `os_prot_allowed` | function | `include/os_sandbox.h:53` | `int os_prot_allowed(long syscall_nr, unsigned long prot);` |
| `os_status` | enum | `include/os_sandbox.h:21` | `` |
| `os_violation` | enum | `include/os_sandbox.h:31` | `` |
| `rights` | function | `include/os_sandbox.h:142` | `* rights (read/write/execute/truncate/ioctl on a device). Irreversible. Must be called BEFORE os_harden * (it uses...` |
| `FREEDOM_PAGE_LOAD_H` | macro | `include/page_load.h:6` | `#define FREEDOM_PAGE_LOAD_H` |
| `caller` | type_alias | `include/page_load.h:25` | `typedef struct pgl_load { /* In. t is configured (grants, identity, cookies, viewport) by the caller;` |
| `pgl_css` | struct | `include/page_load.h:17` | `` |
| `pgl_css_free` | function | `include/page_load.h:24` | `void pgl_css_free(pgl_css *c);` |
| `pgl_fonts` | type_alias | `include/page_load.h:51` | `typedef struct pgl_fonts pgl_fonts;` |
| `pgl_fonts_apply` | function | `include/page_load.h:58` | `int pgl_fonts_apply(pgl_fonts *f);` |
| `pgl_fonts_free` | function | `include/page_load.h:60` | `void pgl_fonts_free(pgl_fonts *f);` |
| `pgl_fonts_run` | function | `include/page_load.h:57` | `void pgl_fonts_run(pgl_fonts *f);` |
| `pgl_fonts_url` | function | `include/page_load.h:59` | `const char *pgl_fonts_url(const pgl_fonts *f);` |
| `pgl_load` | struct | `include/page_load.h:26` | `` |
| `pgl_run` | function | `include/page_load.h:48` | `void pgl_run(pgl_load *l);` |
| `scan` | function | `include/page_load.h:54` | `* there is nothing to scan (css and fetch_ctx are then released too). */ pgl_fonts *pgl_fonts_new(pgl_css *css...` |
| `FREEDOM_PAGE_MENU_H` | macro | `include/page_menu.h:6` | `#define FREEDOM_PAGE_MENU_H` |
| `PM_MAX_ROWS` | macro | `include/page_menu.h:12` | `#define PM_MAX_ROWS` |
| `PM_PAD` | macro | `include/page_menu.h:16` | `#define PM_PAD` |
| `PM_ROW_H` | macro | `include/page_menu.h:13` | `#define PM_ROW_H` |
| `PM_ROW_MIN_H` | macro | `include/page_menu.h:14` | `#define PM_ROW_MIN_H` |
| `PM_SEP_H` | macro | `include/page_menu.h:15` | `#define PM_SEP_H` |
| `action` | type_alias | `include/page_menu.h:38` | `typedef struct pm_row { pm_action action;` |
| `ext` | type_alias | `include/page_menu.h:37` | `typedef struct pm_ext { int ext;` |
| `image_fetchable` | type_alias | `include/page_menu.h:28` | `typedef struct pm_ctx { int link, link_fetchable, image, image_fetchable;` |
| `pm_action` | enum | `include/page_menu.h:18` | `` |
| `pm_box` | struct | `include/page_menu.h:48` | `` |
| `pm_build` | function | `include/page_menu.h:51` | `size_t pm_build(const pm_ctx *c, const pm_ext *x, size_t nx, double max_h, pm_row *out, size_t cap);` |
| `pm_ctx` | struct | `include/page_menu.h:28` | `` |
| `pm_ext` | struct | `include/page_menu.h:37` | `` |
| `pm_place` | function | `include/page_menu.h:54` | `void pm_place(double px, double py, double w, const pm_row *rows, size_t n, double bx, double by, double bw, double...` |
| `pm_row` | struct | `include/page_menu.h:39` | `` |
| `pm_row_at` | function | `include/page_menu.h:59` | `int pm_row_at(const pm_box *b, const pm_row *rows, size_t n, double x, double y);` |
| `pm_row_y` | function | `include/page_menu.h:58` | `double pm_row_y(const pm_box *b, const pm_row *rows, size_t n, size_t i);` |
| `pm_step` | function | `include/page_menu.h:61` | `int pm_step(const pm_row *rows, size_t n, int from, int dir);` |
| `pm_takes` | function | `include/page_menu.h:60` | `int pm_takes(const pm_row *r);` |
| `row_h` | type_alias | `include/page_menu.h:47` | `typedef struct pm_box { double x, y, w, h, row_h;` |
| `CSS_LEN_UNSET` | function | `include/page_view.h:665` | `* CSS_LEN_UNSET (unset) / CSS_LEN_AUTO. z_index is signed, or CSS_LEN_UNSET. v1 * paints only position:relative (an...` |
| `FREEDOM_PAGE_VIEW_H` | macro | `include/page_view.h:2` | `#define FREEDOM_PAGE_VIEW_H` |
| `PV_ADOPTED_MARK` | macro | `include/page_view.h:15` | `#define PV_ADOPTED_MARK` |
| `PV_BG_URL_MAX` | macro | `include/page_view.h:119` | `#define PV_BG_URL_MAX` |
| `PV_BR_ATOM_SPACE` | macro | `include/page_view.h:1419` | `#define PV_BR_ATOM_SPACE` |
| `PV_BR_CONT` | macro | `include/page_view.h:1415` | `#define PV_BR_CONT` |
| `PV_BR_EMPTY` | macro | `include/page_view.h:1414` | `#define PV_BR_EMPTY` |
| `PV_BSHADOW_LAYERS` | macro | `include/page_view.h:50` | `#define PV_BSHADOW_LAYERS` |
| `PV_CANVAS_DEF_H` | macro | `include/page_view.h:1513` | `#define PV_CANVAS_DEF_H` |
| `PV_CANVAS_DEF_W` | macro | `include/page_view.h:1512` | `#define PV_CANVAS_DEF_W` |
| `PV_CANVAS_SCHEME` | macro | `include/page_view.h:1511` | `#define PV_CANVAS_SCHEME` |
| `PV_CAPTION_BOTTOM` | macro | `include/page_view.h:62` | `#define PV_CAPTION_BOTTOM` |
| `PV_CAPTION_TOP` | macro | `include/page_view.h:61` | `#define PV_CAPTION_TOP` |
| `PV_CONT_DEPTH` | macro | `include/page_view.h:113` | `#define PV_CONT_DEPTH` |
| `PV_CQ_MAX` | macro | `include/page_view.h:1059` | `#define PV_CQ_MAX` |
| `PV_CTL_MAX` | macro | `include/page_view.h:514` | `#define PV_CTL_MAX` |
| `PV_FRAME_DEF_H` | macro | `include/page_view.h:1495` | `#define PV_FRAME_DEF_H` |
| `PV_FRAME_DEF_W` | macro | `include/page_view.h:1494` | `#define PV_FRAME_DEF_W` |
| `PV_FRAME_SCHEME` | macro | `include/page_view.h:1483` | `#define PV_FRAME_SCHEME` |
| `PV_GAP_WORD_SPACE` | macro | `include/page_view.h:877` | `#define PV_GAP_WORD_SPACE` |
| `PV_GRID_TRACKS` | macro | `include/page_view.h:99` | `#define PV_GRID_TRACKS` |
| `PV_IS_RAISE` | macro | `include/page_view.h:79` | `#define PV_IS_RAISE(v)` |
| `PV_ITEM_VA` | macro | `include/page_view.h:84` | `#define PV_ITEM_VA(kw)` |
| `PV_ITEM_VA_BASE` | macro | `include/page_view.h:83` | `#define PV_ITEM_VA_BASE` |
| `PV_ITEM_VA_OF` | macro | `include/page_view.h:85` | `#define PV_ITEM_VA_OF(a)` |
| `PV_LEN_AUTO` | macro | `include/page_view.h:95` | `#define PV_LEN_AUTO` |
| `PV_LEN_END` | macro | `include/page_view.h:96` | `#define PV_LEN_END` |
| `PV_LEN_UNSET` | macro | `include/page_view.h:94` | `#define PV_LEN_UNSET` |
| `PV_MASK_GEO_N` | macro | `include/page_view.h:120` | `#define PV_MASK_GEO_N` |
| `PV_MAUTO_BOTTOM` | macro | `include/page_view.h:90` | `#define PV_MAUTO_BOTTOM` |
| `PV_MAUTO_LEFT` | macro | `include/page_view.h:64` | `#define PV_MAUTO_LEFT` |
| `PV_MAUTO_RIGHT` | macro | `include/page_view.h:65` | `#define PV_MAUTO_RIGHT` |
| `PV_MAUTO_TOP` | macro | `include/page_view.h:89` | `#define PV_MAUTO_TOP` |
| `PV_MAX_CONTAINERS` | macro | `include/page_view.h:106` | `#define PV_MAX_CONTAINERS` |
| `PV_MAX_FLOATS` | macro | `include/page_view.h:108` | `#define PV_MAX_FLOATS` |
| `PV_PH_HIDDEN` | macro | `include/page_view.h:1450` | `#define PV_PH_HIDDEN` |
| `PV_PH_THEME` | macro | `include/page_view.h:1449` | `#define PV_PH_THEME` |
| `PV_RAISE` | macro | `include/page_view.h:78` | `#define PV_RAISE(tenths)` |
| `PV_RAISE_BASE` | macro | `include/page_view.h:76` | `#define PV_RAISE_BASE` |
| `PV_RAISE_MAX` | macro | `include/page_view.h:77` | `#define PV_RAISE_MAX` |
| `PV_RAISE_PX` | macro | `include/page_view.h:80` | `#define PV_RAISE_PX(v)` |
| `PV_STRUT_OWN_FONT` | macro | `include/page_view.h:369` | `#define PV_STRUT_OWN_FONT` |
| `PV_SVG_H_IS_PCT` | macro | `include/page_view.h:1490` | `#define PV_SVG_H_IS_PCT(h)` |
| `PV_SVG_H_PCT_BASE` | macro | `include/page_view.h:1488` | `#define PV_SVG_H_PCT_BASE` |
| `PV_SVG_H_PCT_MAX` | macro | `include/page_view.h:1489` | `#define PV_SVG_H_PCT_MAX` |
| `PV_SVG_H_PCT_OF` | macro | `include/page_view.h:1491` | `#define PV_SVG_H_PCT_OF(h)` |
| `PV_TABLE_AUTO` | macro | `include/page_view.h:879` | `#define PV_TABLE_AUTO` |
| `PV_TABLE_FIXED` | macro | `include/page_view.h:880` | `#define PV_TABLE_FIXED` |
| `PV_UA_BODY_MARGIN` | macro | `include/page_view.h:987` | `#define PV_UA_BODY_MARGIN` |
| `PV_UA_FIELD_BG` | macro | `include/page_view.h:989` | `#define PV_UA_FIELD_BG` |
| `PV_UA_FLOW_ALL` | macro | `include/page_view.h:58` | `#define PV_UA_FLOW_ALL` |
| `PV_UA_FLOW_EM` | macro | `include/page_view.h:57` | `#define PV_UA_FLOW_EM` |
| `PV_UA_FLOW_LEFT` | macro | `include/page_view.h:55` | `#define PV_UA_FLOW_LEFT` |
| `PV_UA_FLOW_PAD` | macro | `include/page_view.h:54` | `#define PV_UA_FLOW_PAD` |
| `PV_UA_FLOW_RIGHT` | macro | `include/page_view.h:56` | `#define PV_UA_FLOW_RIGHT` |
| `PV_VALIGN_IS_LEN` | macro | `include/page_view.h:70` | `#define PV_VALIGN_IS_LEN(v)` |
| `PV_VALIGN_LEN` | macro | `include/page_view.h:69` | `#define PV_VALIGN_LEN(px)` |
| `PV_VALIGN_LEN_BASE` | macro | `include/page_view.h:67` | `#define PV_VALIGN_LEN_BASE` |
| `PV_VALIGN_LEN_MAX` | macro | `include/page_view.h:68` | `#define PV_VALIGN_LEN_MAX` |
| `PV_VALIGN_LINE_BOTTOM` | macro | `include/page_view.h:88` | `#define PV_VALIGN_LINE_BOTTOM` |
| `PV_VALIGN_LINE_TOP` | macro | `include/page_view.h:87` | `#define PV_VALIGN_LINE_TOP` |
| `PV_VALIGN_PX` | macro | `include/page_view.h:72` | `#define PV_VALIGN_PX(v)` |
| `PV_VIEWPORT` | macro | `include/page_view.h:1029` | `#define PV_VIEWPORT(w, h)` |
| `PV_VIEWPORT_H` | macro | `include/page_view.h:1032` | `#define PV_VIEWPORT_H(v)` |
| `PV_VIEWPORT_MAX` | macro | `include/page_view.h:1028` | `#define PV_VIEWPORT_MAX` |
| `PV_VIEWPORT_W` | macro | `include/page_view.h:1031` | `#define PV_VIEWPORT_W(v)` |
| `PV_W_MIN_CONTENT` | macro | `include/page_view.h:544` | `#define PV_W_MIN_CONTENT` |
| `ancestors` | function | `include/page_view.h:1290` | `* itself by walking its ancestors (css_visibility, 0 = unset). * * An explicit value on the run WINS over the box...` |
| `box` | function | `include/page_view.h:564` | `* middle of this box (HTML 15.3.13);` |
| `bx_display` | function | `include/page_view.h:292` | `* bx_display (flex/grid);` |
| `cause` | function | `include/page_view.h:1127` | `* cause (spec/css_drops.md). Builds no view and changes nothing -- it exists so * "what is this page's CSS losing?"...` |
| `container` | function | `include/page_view.h:291` | `* cont_id groups runs of one container (-1 = none);` |
| `declare` | function | `include/page_view.h:992` | `* margin the author did not declare (px or %), 0 on a declared side (the body's * own box, or nothing for 0, owns...` |
| `default` | function | `include/page_view.h:1195` | `* structure is carried by default (not gated by caps.css). */ void pv_set_indent(pv_view *v, int indent);` |
| `form` | function | `include/page_view.h:1158` | `* form (-1 if none);` |
| `img_h` | function | `include/page_view.h:1487` | `* img_h (a px height, or -1 unset) is above the base. */ #define PV_SVG_H_PCT_BASE (-1000000) #define...` |
| `itself` | function | `include/page_view.h:430` | `* by itself (bx_width_cap2);` |
| `kind` | type_alias | `include/page_view.h:174` | `typedef struct pv_run { pv_kind kind;` |
| `node` | type_alias | `include/page_view.h:936` | `typedef struct pv_link_entry { dom_node_id node;` |
| `node` | type_alias | `include/page_view.h:1516` | `typedef struct pv_canvas { int32_t node;` |
| `nonzero` | function | `include/page_view.h:1004` | `* when nonzero (JS allowed for this page) the <noscript> subtree is suppressed. */ pv_status pv_build_ex(const...` |
| `order` | function | `include/page_view.h:356` | `* groups the runs of ONE floated element in document order (-1 = not in a float);` |
| `parent_id` | type_alias | `include/page_view.h:545` | `typedef struct pv_box_def { int parent_id;` |
| `parent_id` | type_alias | `include/page_view.h:881` | `typedef struct pv_cont_def { int parent_id;` |
| `policy` | function | `include/page_view.h:1019` | `* TRUSTED parent under full network policy (spec/tab.md §8) -- page_view stays * pure and never fetches. The...` |
| `pv_at` | function | `include/page_view.h:1473` | `const pv_run *pv_at(const pv_view *v, size_t i);` |
| `pv_box_at` | function | `include/page_view.h:1478` | `const pv_box_def *pv_box_at(const pv_view *v, size_t i);` |
| `pv_box_count` | function | `include/page_view.h:1477` | `size_t pv_box_count(const pv_view *v);` |
| `pv_box_def` | struct | `include/page_view.h:546` | `` |
| `pv_canvas` | struct | `include/page_view.h:1516` | `` |
| `pv_canvas_at` | function | `include/page_view.h:1527` | `const pv_canvas *pv_canvas_at(const pv_view *v, size_t i);` |
| `pv_canvas_clear` | function | `include/page_view.h:1528` | `void pv_canvas_clear(pv_view *v);` |
| `pv_canvas_count` | function | `include/page_view.h:1526` | `size_t pv_canvas_count(const pv_view *v);` |
| `pv_canvas_find` | function | `include/page_view.h:1525` | `const pv_canvas *pv_canvas_find(const pv_view *v, int32_t node);` |
| `pv_canvas_src_node` | function | `include/page_view.h:1530` | `int32_t pv_canvas_src_node(const char *src);` |
| `pv_computed` | type_alias | `include/page_view.h:1096` | `typedef struct pv_computed pv_computed;` |
| `pv_computed_free` | function | `include/page_view.h:1123` | `void pv_computed_free(pv_computed *pc);` |
| `pv_computed_get` | function | `include/page_view.h:1108` | `int pv_computed_get(pv_computed *pc, const void *native_el, css_style *st, double *font_px, int *inherited_color...` |
| `pv_computed_new` | function | `include/page_view.h:1097` | `pv_computed *pv_computed_new(const hp_document *doc, int prefers_dark, const char *extern_css, size_t extern_len...` |
| `pv_computed_new_cached` | function | `include/page_view.h:1100` | `pv_computed *pv_computed_new_cached(const hp_document *doc, int prefers_dark, const char *extern_css, size_t...` |
| `pv_computed_pseudo` | function | `include/page_view.h:1117` | `int pv_computed_pseudo(pv_computed *pc, const void *native_el, int which, css_style *st, double *font_px, int...` |
| `pv_computed_stamp` | function | `include/page_view.h:1121` | `void pv_computed_stamp(pv_computed *pc, uint64_t stamp);` |
| `pv_computed_var` | function | `include/page_view.h:1113` | `int pv_computed_var(pv_computed *pc, const void *native_el, const char *name, char *out, size_t cap);` |
| `pv_cont_at` | function | `include/page_view.h:1444` | `const pv_cont_def *pv_cont_at(const pv_view *v, size_t i);` |
| `pv_cont_count` | function | `include/page_view.h:1443` | `size_t pv_cont_count(const pv_view *v);` |
| `pv_cont_def` | struct | `include/page_view.h:881` | `` |
| `pv_count` | function | `include/page_view.h:1472` | `size_t pv_count(const pv_view *v);` |
| `pv_cq_src` | struct | `include/page_view.h:1060` | `` |
| `pv_form_method` | enum | `include/page_view.h:159` | `` |
| `pv_free` | function | `include/page_view.h:1469` | `void pv_free(pv_view *v);` |
| `pv_input_type` | enum | `include/page_view.h:138` | `` |
| `pv_kind` | enum | `include/page_view.h:122` | `` |
| `pv_link_entry` | struct | `include/page_view.h:936` | `` |
| `pv_links` | struct | `include/page_view.h:940` | `` |
| `pv_links_add` | function | `include/page_view.h:1500` | `int pv_links_add(pv_links *l, dom_node_id node, int32_t href);` |
| `pv_links_blank_add` | function | `include/page_view.h:1504` | `int pv_links_blank_add(pv_links *l, int32_t href);` |
| `pv_links_clear` | function | `include/page_view.h:1507` | `void pv_links_clear(pv_links *l);` |
| `pv_links_copy` | function | `include/page_view.h:1506` | `int pv_links_copy(pv_links *dst, const pv_links *src);` |
| `pv_links_find` | function | `include/page_view.h:1502` | `const char *pv_links_find(const pv_links *l, dom_node_id node);` |
| `pv_links_is_blank` | function | `include/page_view.h:1505` | `int pv_links_is_blank(const pv_links *l, const char *href);` |
| `pv_motion_key` | macro | `include/page_view.h:984` | `#define pv_motion_key(node, after)` |
| `pv_new` | function | `include/page_view.h:1139` | `pv_view *pv_new(void);` |
| `pv_node_ids` | struct | `include/page_view.h:1080` | `` |
| `pv_placeholder_color` | function | `include/page_view.h:1462` | `int pv_placeholder_color(const css_style *ph);` |
| `pv_run` | struct | `include/page_view.h:174` | `` |
| `pv_set_bgcolor` | function | `include/page_view.h:1205` | `void pv_set_bgcolor(pv_view *v, int bg_rgb);` |
| `pv_set_block_id` | function | `include/page_view.h:1397` | `void pv_set_block_id(pv_view *v, int block_id);` |
| `pv_set_block_node` | function | `include/page_view.h:1411` | `void pv_set_block_node(pv_view *v, dom_node_id id);` |
| `pv_set_box` | function | `include/page_view.h:1376` | `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w, int box_center, int box_mt, int box_mb);` |
| `pv_set_box_maxw` | function | `include/page_view.h:1387` | `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct);` |
| `pv_set_box_pct` | function | `include/page_view.h:1382` | `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct, int box_mt_pct, int box_mb_pct);` |
| `pv_set_br_line` | function | `include/page_view.h:1423` | `void pv_set_br_line(pv_view *v, int br_line);` |
| `pv_set_color` | function | `include/page_view.h:1198` | `void pv_set_color(pv_view *v, int fg_rgb);` |
| `pv_set_cont_box` | function | `include/page_view.h:1336` | `void pv_set_cont_box(pv_view *v, int cont_box_id);` |
| `pv_set_cont_item` | function | `include/page_view.h:1352` | `void pv_set_cont_item(pv_view *v, int cont_item);` |
| `pv_set_emphasis` | function | `include/page_view.h:1190` | `void pv_set_emphasis(pv_view *v, int bold, int italic);` |
| `pv_set_flex` | function | `include/page_view.h:1345` | `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis, int flex_order, int flex_direction, int...` |
| `pv_set_flex_mauto` | function | `include/page_view.h:1348` | `void pv_set_flex_mauto(pv_view *v, int mauto);` |
| `pv_set_float` | function | `include/page_view.h:1366` | `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear, int float_ml, int float_ml_pct, int...` |
| `pv_set_float_w` | function | `include/page_view.h:1363` | `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box, int float_ow, int float_ow_pct, int...` |
| `pv_set_grad_text` | function | `include/page_view.h:1306` | `void pv_set_grad_text(pv_view *v, int n, int angle, const int *c4);` |
| `pv_set_grid` | function | `include/page_view.h:1337` | `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span);` |
| `pv_set_grid_area` | function | `include/page_view.h:1326` | `void pv_set_grid_area(pv_view *v, int row_start, int col_start);` |
| `pv_set_grid_rows` | function | `include/page_view.h:1327` | `void pv_set_grid_rows(pv_view *v, int grid_rows);` |
| `pv_set_input_checked` | function | `include/page_view.h:1448` | `void pv_set_input_checked(pv_view *v, int checked);` |
| `pv_set_input_extent` | function | `include/page_view.h:1452` | `void pv_set_input_extent(pv_view *v, int cols, int rows);` |
| `pv_set_input_placeholder` | function | `include/page_view.h:1453` | `void pv_set_input_placeholder(pv_view *v, int ph_color);` |
| `pv_set_input_select_opts` | function | `include/page_view.h:1466` | `void pv_set_input_select_opts(pv_view *v, const char *select_opts);` |
| `pv_set_justify_self` | function | `include/page_view.h:1408` | `void pv_set_justify_self(pv_view *v, int justify_self);` |
| `pv_set_node_id` | function | `include/page_view.h:1392` | `void pv_set_node_id(pv_view *v, dom_node_id node_id);` |
| `pv_set_oof` | function | `include/page_view.h:1405` | `void pv_set_oof(pv_view *v, int oof);` |
| `pv_set_own_box` | function | `include/page_view.h:1401` | `void pv_set_own_box(pv_view *v, int box_id);` |
| `pv_set_row_span` | function | `include/page_view.h:1322` | `void pv_set_row_span(pv_view *v, int row_span);` |
| `pv_set_text_ext` | function | `include/page_view.h:1300` | `void pv_set_text_ext(pv_view *v, const pv_text_ext *e);` |
| `pv_set_text_style` | function | `include/page_view.h:1214` | `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs, int line_scale, int text_decoration);` |
| `pv_set_ua_tag` | function | `include/page_view.h:1332` | `void pv_set_ua_tag(pv_view *v, int ua_tag);` |
| `pv_status` | enum | `include/page_view.h:40` | `` |
| `pv_svg_append_root_attrs` | function | `include/page_view.h:1459` | `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs, size_t *out_len);` |
| `pv_text_ext` | struct | `include/page_view.h:1230` | `` |
| `pv_text_ext_reset` | function | `include/page_view.h:1285` | `void pv_text_ext_reset(pv_text_ext *e);` |
| `pv_ua_control_def` | function | `include/page_view.h:1433` | `void pv_ua_control_def(pv_input_type type, dom_node_id node, pv_box_def *out);` |
| `pv_ua_flow_def` | function | `include/page_view.h:1435` | `void pv_ua_flow_def(int flow, dom_node_id node, pv_box_def *out);` |
| `pv_view` | struct | `include/page_view.h:949` | `` |
| `resolved` | function | `include/page_view.h:1011` | `* author CSS is still resolved (the presentation layer decides whether to apply it). * pv_build_ex is pv_build_full...` |
| `run` | function | `include/page_view.h:1309` | `* run (cont_id, the bx_display, the parsed gap/justify/cols, plus flex-wrap/ * row-gap/align-items). No-op on an...` |
| `scale` | function | `include/page_view.h:740` | `* scale(1)) and rotate in whole degrees (transform_rotate);` |
| `shc_cache` | struct | `include/page_view.h:1049` | `` |
| `tree` | function | `include/page_view.h:785` | `* box tree (a mask covers its whole subtree);` |
| `word_spacing` | type_alias | `include/page_view.h:1230` | `typedef struct pv_text_ext { int font_family, text_transform, letter_spacing, word_spacing;` |
| `FREEDOM_PDF_EXPORT_H` | macro | `include/pdf_export.h:2` | `#define FREEDOM_PDF_EXPORT_H` |
| `PE_EXT` | macro | `include/pdf_export.h:29` | `#define PE_EXT` |
| `PE_EXT_PNG` | macro | `include/pdf_export.h:30` | `#define PE_EXT_PNG` |
| `PE_FALLBACK_NAME` | macro | `include/pdf_export.h:31` | `#define PE_FALLBACK_NAME` |
| `PE_NAME_MAX` | macro | `include/pdf_export.h:28` | `#define PE_NAME_MAX` |
| `fallback` | function | `include/pdf_export.h:46` | `* fallback (PE_ERR_OVERFLOW, out left empty). title == NULL is treated as empty. * Does NOT append the extension...` |
| `literal` | function | `include/pdf_export.h:52` | `* trusted literal (e.g. PE_EXT / PE_EXT_PNG);` |
| `pe_paginate` | function | `include/pdf_export.h:70` | `size_t pe_paginate(const double *tops, const double *heights, size_t n, double page_h, int *out_page, double...` |
| `pe_status` | enum | `include/pdf_export.h:33` | `` |
| `trusted` | function | `include/pdf_export.h:51` | `* dir is trusted (chosen by the app from XDG/$HOME);` |
| `FREEDOM_PERF_TRACE_H` | macro | `include/perf_trace.h:2` | `#define FREEDOM_PERF_TRACE_H` |
| `PT_MAX_SAMPLES` | macro | `include/perf_trace.h:32` | `#define PT_MAX_SAMPLES` |
| `order` | enum | `include/perf_trace.h:71` | `` |
| `pt_count` | function | `include/perf_trace.h:57` | `size_t pt_count(const pt_trace *t, pt_stage stage);` |
| `pt_elapsed_us` | function | `include/perf_trace.h:50` | `uint64_t pt_elapsed_us(uint64_t start_us, uint64_t end_us);` |
| `pt_format` | function | `include/perf_trace.h:76` | `size_t pt_format(const pt_trace *t, char *buf, size_t cap);` |
| `pt_init` | function | `include/perf_trace.h:46` | `void pt_init(pt_trace *t);` |
| `pt_last_us` | function | `include/perf_trace.h:60` | `uint64_t pt_last_us(const pt_trace *t, pt_stage stage);` |
| `pt_max_us` | function | `include/perf_trace.h:64` | `uint64_t pt_max_us(const pt_trace *t, pt_stage stage);` |
| `pt_median_us` | function | `include/perf_trace.h:65` | `uint64_t pt_median_us(const pt_trace *t, pt_stage stage);` |
| `pt_min_us` | function | `include/perf_trace.h:63` | `uint64_t pt_min_us(const pt_trace *t, pt_stage stage);` |
| `pt_record` | function | `include/perf_trace.h:54` | `void pt_record(pt_trace *t, pt_stage stage, uint64_t elapsed_us);` |
| `pt_stage_name` | function | `include/perf_trace.h:69` | `const char *pt_stage_name(pt_stage stage);` |
| `pt_stage_stats` | struct | `include/perf_trace.h:34` | `` |
| `pt_trace` | struct | `include/perf_trace.h:41` | `` |
| `samples` | type_alias | `include/perf_trace.h:33` | `typedef struct pt_stage_stats { uint64_t samples[PT_MAX_SAMPLES];` |
| `stage` | type_alias | `include/perf_trace.h:40` | `typedef struct pt_trace { pt_stage_stats stage[PT_STAGE_COUNT];` |
| `FREEDOM_POPUP_LINK_H` | macro | `include/popup_link.h:2` | `#define FREEDOM_POPUP_LINK_H` |
| `PL_MAX_LINKS` | macro | `include/popup_link.h:17` | `#define PL_MAX_LINKS` |
| `PL_MAX_TOKEN` | macro | `include/popup_link.h:18` | `#define PL_MAX_TOKEN` |
| `PL_REL_MAX` | macro | `include/popup_link.h:19` | `#define PL_REL_MAX` |
| `dest` | type_alias | `include/popup_link.h:30` | `typedef struct pl_note { uint32_t dest;` |
| `e` | type_alias | `include/popup_link.h:26` | `typedef struct pl_table { pl_link_entry e[PL_MAX_LINKS];` |
| `opener` | type_alias | `include/popup_link.h:20` | `typedef struct pl_link_entry { uint32_t opener;` |
| `pl_gone` | function | `include/popup_link.h:51` | `size_t pl_gone(pl_table *t, uint32_t uid, pl_note *out, size_t cap);` |
| `pl_init` | function | `include/popup_link.h:32` | `void pl_init(pl_table *t);` |
| `pl_link` | function | `include/popup_link.h:36` | `int pl_link(pl_table *t, uint32_t opener_uid, uint32_t popup_uid, int token);` |
| `pl_link_entry` | struct | `include/popup_link.h:21` | `` |
| `pl_note` | struct | `include/popup_link.h:30` | `` |
| `pl_opener_of` | function | `include/popup_link.h:39` | `int pl_opener_of(const pl_table *t, uint32_t popup_uid, uint32_t *opener_uid, int *token);` |
| `pl_popup_of` | function | `include/popup_link.h:42` | `uint32_t pl_popup_of(const pl_table *t, uint32_t opener_uid, int token);` |
| `pl_route` | function | `include/popup_link.h:46` | `int pl_route(const pl_table *t, uint32_t from_uid, int id, uint32_t *dest_uid, char *rel, size_t cap);` |
| `pl_table` | struct | `include/popup_link.h:27` | `` |
| `FREEDOM_PQ_SEAL_H` | macro | `include/pq_seal.h:2` | `#define FREEDOM_PQ_SEAL_H` |
| `PQS_CT_LEN` | macro | `include/pq_seal.h:22` | `#define PQS_CT_LEN` |
| `PQS_MAGIC` | macro | `include/pq_seal.h:20` | `#define PQS_MAGIC` |
| `PQS_MAGIC_LEN` | macro | `include/pq_seal.h:21` | `#define PQS_MAGIC_LEN` |
| `pqs_buf_free` | function | `include/pq_seal.h:51` | `void pqs_buf_free(uint8_t *buf, size_t len);` |
| `pqs_free` | function | `include/pq_seal.h:41` | `void pqs_free(pqs_keys *k);` |
| `pqs_keys` | type_alias | `include/pq_seal.h:33` | `typedef struct pqs_keys pqs_keys;` |
| `pqs_status` | enum | `include/pq_seal.h:24` | `` |
| `FREEDOM_PREFETCH_H` | macro | `include/prefetch.h:2` | `#define FREEDOM_PREFETCH_H` |
| `PF_MAX_IMPORTS` | macro | `include/prefetch.h:51` | `#define PF_MAX_IMPORTS` |
| `PF_MAX_JOBS` | macro | `include/prefetch.h:50` | `#define PF_MAX_JOBS` |
| `PF_MAX_REFS` | macro | `include/prefetch.h:48` | `#define PF_MAX_REFS` |
| `PF_MAX_THREADS` | macro | `include/prefetch.h:49` | `#define PF_MAX_THREADS` |
| `PF_SPEC_MAX` | macro | `include/prefetch.h:52` | `#define PF_SPEC_MAX` |
| `fetch` | function | `include/prefetch.h:134` | `* claiming jobs and running fetch(ctx, "GET", url, ...). Returns 0 on success or * -1 when no thread could start...` |
| `inner` | type_alias | `include/prefetch.h:161` | `typedef struct pf_gated_fetch { pf_fetch_fn inner;` |
| `jobs` | type_alias | `include/prefetch.h:91` | `typedef struct pf_pool { pf_job jobs[PF_MAX_JOBS];` |
| `kind` | type_alias | `include/prefetch.h:43` | `typedef struct pf_ref { pf_kind kind;` |
| `pf_find_importmap` | function | `include/prefetch.h:117` | `int pf_find_importmap(const char *html, size_t len, size_t *start, size_t *n);` |
| `pf_gated_fetch` | struct | `include/prefetch.h:161` | `` |
| `pf_job` | struct | `include/prefetch.h:81` | `` |
| `pf_job_state` | enum | `include/prefetch.h:74` | `` |
| `pf_kind` | enum | `include/prefetch.h:35` | `` |
| `pf_list` | struct | `include/prefetch.h:54` | `` |
| `pf_list_free` | function | `include/prefetch.h:64` | `void pf_list_free(pf_list *l);` |
| `pf_pool` | struct | `include/prefetch.h:92` | `` |
| `pf_pool_add` | function | `include/prefetch.h:129` | `int pf_pool_add(pf_pool *p, const char *url);` |
| `pf_pool_finish` | function | `include/prefetch.h:153` | `void pf_pool_finish(pf_pool *p);` |
| `pf_pool_take` | function | `include/prefetch.h:147` | `int pf_pool_take(pf_pool *p, const char *url, int *rc, int *status, char **body, size_t *len, char **ctype);` |
| `pf_pooled_fetch` | function | `include/prefetch.h:167` | `int pf_pooled_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `pf_ref` | struct | `include/prefetch.h:43` | `` |
| `pf_scan` | function | `include/prefetch.h:63` | `int pf_scan(const char *html, size_t len, pf_list *out);` |
| `pool` | function | `include/prefetch.h:157` | `* whose URL is pooled is served from the pool (a failed prefetch propagates the * failure -- never refetched);` |
| `refs` | type_alias | `include/prefetch.h:53` | `typedef struct pf_list { pf_ref refs[PF_MAX_REFS];` |
| `specifiers` | function | `include/prefetch.h:112` | `* specifiers (each < PF_SPEC_MAX) into out[k] and returns how many. Pure. */ size_t pf_scan_imports(const char *js...` |
| `started` | function | `include/prefetch.h:123` | `* to fetch or no thread started (the caller fetches serially). */ int pf_pool_start_page(pf_pool *p, const char...` |
| `FREEDOM_PREFS_H` | macro | `include/prefs.h:2` | `#define FREEDOM_PREFS_H` |
| `PREFS_MAX_BOOKMARKS` | macro | `include/prefs.h:29` | `#define PREFS_MAX_BOOKMARKS` |
| `PREFS_MAX_HISTORY` | macro | `include/prefs.h:30` | `#define PREFS_MAX_HISTORY` |
| `PREFS_MAX_TEXT` | macro | `include/prefs.h:31` | `#define PREFS_MAX_TEXT` |
| `PREFS_MAX_TITLE` | macro | `include/prefs.h:28` | `#define PREFS_MAX_TITLE` |
| `PREFS_MAX_URL` | macro | `include/prefs.h:27` | `#define PREFS_MAX_URL` |
| `PREFS_PAGE_HISTORY` | macro | `include/prefs.h:34` | `#define PREFS_PAGE_HISTORY` |
| `PREFS_VERSION` | macro | `include/prefs.h:26` | `#define PREFS_VERSION` |
| `anyway` | function | `include/prefs.h:110` | `* page is rendered by the normal confined pipeline anyway (defence in depth). * *out is owned (free());` |
| `free` | function | `include/prefs.h:76` | `* free(). */ prefs_status prefs_format(const prefs_state *p, char **out, size_t *out_len);` |
| `prefs_bookmark_index` | function | `include/prefs.h:86` | `int prefs_bookmark_index(const prefs_state *p, const char *url);` |
| `prefs_entry` | struct | `include/prefs.h:45` | `` |
| `prefs_free` | function | `include/prefs.h:73` | `void prefs_free(prefs_state *p);` |
| `prefs_init` | function | `include/prefs.h:70` | `void prefs_init(prefs_state *p);` |
| `prefs_state` | struct | `include/prefs.h:50` | `` |
| `prefs_status` | enum | `include/prefs.h:36` | `` |
| `prefs_suggest` | function | `include/prefs.h:105` | `int prefs_suggest(const prefs_state *p, const char *query, char *out, size_t row_len, int max_rows);` |
| `theme_mode` | type_alias | `include/prefs.h:49` | `typedef struct prefs_state { int theme_mode;` |
| `FREEDOM_PRES_HINTS_H` | macro | `include/pres_hints.h:8` | `#define FREEDOM_PRES_HINTS_H` |
| `PH_ATTR_MAX` | macro | `include/pres_hints.h:17` | `#define PH_ATTR_MAX` |
| `PH_CENTERED` | macro | `include/pres_hints.h:26` | `#define PH_CENTERED` |

Next: [SYMBOLS_p12.md](SYMBOLS_p12.md)
