# Symbols (page 7 of 24)
Previous: [SYMBOLS_p6.md](SYMBOLS_p6.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `js_set_current_script` | function | `include/js_sandbox.h:223` | `void js_set_current_script(js_context *ctx, const char *src, const char *type);` |
| `js_set_module_host` | function | `include/js_sandbox.h:139` | `void js_set_module_host(js_context *ctx, js_module_resolve_fn resolve, js_module_fetch_fn fetch, void *host);` |
| `js_set_time_budget` | function | `include/js_sandbox.h:174` | `void js_set_time_budget(js_context *ctx, uint64_t budget_ms);` |
| `js_stack_limit_for` | function | `include/js_sandbox.h:75` | `size_t js_stack_limit_for(size_t soft_stack);` |
| `js_status` | enum | `include/js_sandbox.h:24` | `` |
| `js_task_begin` | function | `include/js_sandbox.h:167` | `void js_task_begin(js_context *ctx);` |
| `js_throws_report` | function | `include/js_sandbox.h:192` | `size_t js_throws_report(js_context *ctx, char *out, size_t cap, size_t top_n);` |
| `loaded` | function | `include/js_sandbox.h:134` | `* NULL when it cannot be loaded (policy refusal, network error, not JavaScript). */ typedef char...` |
| `max_source_bytes` | type_alias | `include/js_sandbox.h:39` | `typedef struct js_limits { size_t max_source_bytes;` |
| `out` | function | `include/js_sandbox.h:179` | `* into out (NUL-terminated, truncated at cap);` |
| `silently` | function | `include/js_sandbox.h:187` | `* fails silently (an exception swallowed by a try/catch, a rejected promise nobody awaits) shows * its real first...` |
| `status` | type_alias | `include/js_sandbox.h:48` | `typedef struct js_result { js_status status;` |
| `FREEDOM_JS_TRUSTED_H` | macro | `include/js_trusted.h:2` | `#define FREEDOM_JS_TRUSTED_H` |
| `JT_WS_MAX` | macro | `include/js_trusted.h:51` | `#define JT_WS_MAX` |
| `JT_WS_MAX_BYTES` | macro | `include/js_trusted.h:53` | `#define JT_WS_MAX_BYTES` |
| `JT_WS_MAX_OPS` | macro | `include/js_trusted.h:52` | `#define JT_WS_MAX_OPS` |
| `jt_take_opens` | function | `include/js_trusted.h:47` | `char *jt_take_opens(js_context *ctx);` |
| `jt_take_storage` | function | `include/js_trusted.h:128` | `int jt_take_storage(js_context *ctx, char **out, size_t *len);` |
| `jt_take_ws` | function | `include/js_trusted.h:110` | `size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap);` |
| `jt_ws_event` | function | `include/js_trusted.h:116` | `int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len);` |
| `jt_ws_event_kind` | enum | `include/js_trusted.h:82` | `` |
| `jt_ws_kind` | enum | `include/js_trusted.h:55` | `` |
| `jt_ws_op` | struct | `include/js_trusted.h:75` | `` |
| `jt_ws_ops_free` | function | `include/js_trusted.h:111` | `void jt_ws_ops_free(jt_ws_op *ops, size_t n);` |
| `kind` | type_alias | `include/js_trusted.h:74` | `typedef struct jt_ws_op { int kind;` |
| `null` | function | `include/js_trusted.h:24` | `* noopener semantics: it returns null (no cross-window reference, so no same-origin * channel) and only records up...` |
| `parent` | function | `include/js_trusted.h:104` | `* socket: the object records operations for the parent (jt_take_ws). */ jd_status jt_enable_ws(js_context *ctx);` |
| `realm` | function | `include/js_trusted.h:131` | `* runs in its own realm (js_install_realms) of this context's runtime, inside the * same confined process and...` |
| `scripts` | function | `include/js_trusted.h:42` | `* scripts (the first geometry table only exists after them). Trusted page only. */ jd_status...` |
| `FREEDOM_JS_URL_H` | macro | `include/js_url.h:3` | `#define FREEDOM_JS_URL_H` |
| `ju_install` | function | `include/js_url.h:8` | `int ju_install(js_context *ctx);` |
| `FREEDOM_JS_WASM_H` | macro | `include/js_wasm.h:2` | `#define FREEDOM_JS_WASM_H` |
| `page` | function | `include/js_wasm.h:12` | `* Installed for a trusted page (allow.conf AND js.conf) only, before the page's scripts. */ /* Installs...` |
| `FREEDOM_JS_WEBGL_H` | macro | `include/js_webgl.h:2` | `#define FREEDOM_JS_WEBGL_H` |
| `FREEDOM_LAZY_LOAD_H` | macro | `include/lazy_load.h:2` | `#define FREEDOM_LAZY_LOAD_H` |
| `FREEDOM_LINK_NAV_H` | macro | `include/link_nav.h:2` | `#define FREEDOM_LINK_NAV_H` |
| `LN_MAX_FRAGMENT` | macro | `include/link_nav.h:38` | `#define LN_MAX_FRAGMENT` |
| `LN_MAX_TARGET` | macro | `include/link_nav.h:33` | `#define LN_MAX_TARGET` |
| `action` | type_alias | `include/link_nav.h:61` | `typedef struct ln_result { ln_action action;` |
| `dropped` | function | `include/link_nav.h:36` | `* A longer fragment is dropped (stored as "");` |
| `ln_action` | enum | `include/link_nav.h:40` | `` |
| `ln_block_reason` | enum | `include/link_nav.h:54` | `` |
| `ln_block_reason_text` | function | `include/link_nav.h:85` | `const char *ln_block_reason_text(ln_block_reason reason);` |
| `ln_result` | struct | `include/link_nav.h:62` | `` |
| `ln_status` | enum | `include/link_nav.h:70` | `` |
| `ln_target_kind` | enum | `include/link_nav.h:46` | `` |
| `FREEDOM_LINK_PREVIEW_H` | macro | `include/link_preview.h:2` | `#define FREEDOM_LINK_PREVIEW_H` |
| `LP_TEXT_MAX` | macro | `include/link_preview.h:21` | `#define LP_TEXT_MAX` |
| `kind` | type_alias | `include/link_preview.h:28` | `typedef struct lp_preview { lp_kind kind;` |
| `lp_kind` | enum | `include/link_preview.h:23` | `` |
| `lp_preview` | struct | `include/link_preview.h:29` | `` |
| `lp_status` | enum | `include/link_preview.h:36` | `` |
| `FREEDOM_LOCAL_STORE_H` | macro | `include/local_store.h:2` | `#define FREEDOM_LOCAL_STORE_H` |
| `LS_HEADER_LEN` | macro | `include/local_store.h:30` | `#define LS_HEADER_LEN` |
| `LS_KEY_LEN` | macro | `include/local_store.h:26` | `#define LS_KEY_LEN` |
| `LS_MAX_PLAINTEXT` | macro | `include/local_store.h:32` | `#define LS_MAX_PLAINTEXT` |
| `LS_NONCE_LEN` | macro | `include/local_store.h:28` | `#define LS_NONCE_LEN` |
| `LS_OVERHEAD` | macro | `include/local_store.h:31` | `#define LS_OVERHEAD` |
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
| `MD_MAX_CATCHUP_READS` | macro | `include/media_decoder.h:65` | `#define MD_MAX_CATCHUP_READS` |
| `MD_MAX_SEGMENT_BYTES` | macro | `include/media_decoder.h:46` | `#define MD_MAX_SEGMENT_BYTES` |
| `MD_PACE_MAX_LAG_MS` | macro | `include/media_decoder.h:58` | `#define MD_PACE_MAX_LAG_MS` |
| `MD_PACE_MAX_STEP_MS` | macro | `include/media_decoder.h:62` | `#define MD_PACE_MAX_STEP_MS` |
| `epoch_ms` | type_alias | `include/media_decoder.h:66` | `typedef struct md_pacer { uint64_t epoch_ms;` |
| `md_cmd` | enum | `include/media_decoder.h:29` | `` |
| `md_pace_due_ms` | function | `include/media_decoder.h:79` | `static inline uint64_t md_pace_due_ms(md_pacer *p, uint64_t now_ms,                              ...` |
| `md_pacer` | struct | `include/media_decoder.h:67` | `` |
| `md_resp` | enum | `include/media_decoder.h:38` | `` |
| `media_decoder_run` | function | `include/media_decoder.h:99` | `void media_decoder_run(int out_fd, int cmd_fd);` |
| `media_decoder_spawn` | function | `include/media_decoder.h:104` | `int media_decoder_spawn(pid_t *pid, int *out_fd, int *cmd_fd);` |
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
| `nt_ref` | function | `include/nav_token.h:21` | `nt_token *nt_ref(nt_token *t);` |
| `nt_route_kind` | enum | `include/nav_token.h:18` | `` |
| `nt_set_foreground` | function | `include/nav_token.h:25` | `void nt_set_foreground(nt_token *t, int on);` |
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
| `CSS_LEN_UNSET` | function | `include/page_view.h:581` | `* CSS_LEN_UNSET (unset) / CSS_LEN_AUTO. z_index is signed, or CSS_LEN_UNSET. v1 * paints only position:relative (an...` |
| `FREEDOM_PAGE_VIEW_H` | macro | `include/page_view.h:2` | `#define FREEDOM_PAGE_VIEW_H` |
| `PV_BG_URL_MAX` | macro | `include/page_view.h:78` | `#define PV_BG_URL_MAX` |
| `PV_BR_ATOM_SPACE` | macro | `include/page_view.h:1316` | `#define PV_BR_ATOM_SPACE` |
| `PV_BR_CONT` | macro | `include/page_view.h:1312` | `#define PV_BR_CONT` |
| `PV_BR_EMPTY` | macro | `include/page_view.h:1311` | `#define PV_BR_EMPTY` |
| `PV_BSHADOW_LAYERS` | macro | `include/page_view.h:44` | `#define PV_BSHADOW_LAYERS` |
| `PV_CANVAS_DEF_H` | macro | `include/page_view.h:1380` | `#define PV_CANVAS_DEF_H` |
| `PV_CANVAS_DEF_W` | macro | `include/page_view.h:1379` | `#define PV_CANVAS_DEF_W` |
| `PV_CANVAS_SCHEME` | macro | `include/page_view.h:1378` | `#define PV_CANVAS_SCHEME` |
| `PV_CONT_DEPTH` | macro | `include/page_view.h:72` | `#define PV_CONT_DEPTH` |
| `PV_CQ_MAX` | macro | `include/page_view.h:976` | `#define PV_CQ_MAX` |
| `PV_FRAME_SCHEME` | macro | `include/page_view.h:1374` | `#define PV_FRAME_SCHEME` |
| `PV_GAP_WORD_SPACE` | macro | `include/page_view.h:819` | `#define PV_GAP_WORD_SPACE` |
| `PV_GRID_TRACKS` | macro | `include/page_view.h:58` | `#define PV_GRID_TRACKS` |
| `PV_LEN_AUTO` | macro | `include/page_view.h:54` | `#define PV_LEN_AUTO` |
| `PV_LEN_END` | macro | `include/page_view.h:55` | `#define PV_LEN_END` |
| `PV_LEN_UNSET` | macro | `include/page_view.h:53` | `#define PV_LEN_UNSET` |
| `PV_MASK_GEO_N` | macro | `include/page_view.h:79` | `#define PV_MASK_GEO_N` |
| `PV_MAUTO_BOTTOM` | macro | `include/page_view.h:49` | `#define PV_MAUTO_BOTTOM` |
| `PV_MAUTO_LEFT` | macro | `include/page_view.h:46` | `#define PV_MAUTO_LEFT` |
| `PV_MAUTO_RIGHT` | macro | `include/page_view.h:47` | `#define PV_MAUTO_RIGHT` |
| `PV_MAUTO_TOP` | macro | `include/page_view.h:48` | `#define PV_MAUTO_TOP` |
| `PV_MAX_CONTAINERS` | macro | `include/page_view.h:65` | `#define PV_MAX_CONTAINERS` |
| `PV_MAX_FLOATS` | macro | `include/page_view.h:67` | `#define PV_MAX_FLOATS` |
| `PV_PH_HIDDEN` | macro | `include/page_view.h:1342` | `#define PV_PH_HIDDEN` |
| `PV_PH_THEME` | macro | `include/page_view.h:1341` | `#define PV_PH_THEME` |
| `PV_UA_BODY_MARGIN` | macro | `include/page_view.h:904` | `#define PV_UA_BODY_MARGIN` |
| `PV_UA_FIELD_BG` | macro | `include/page_view.h:906` | `#define PV_UA_FIELD_BG` |
| `PV_VIEWPORT` | macro | `include/page_view.h:946` | `#define PV_VIEWPORT(w, h)` |
| `PV_VIEWPORT_H` | macro | `include/page_view.h:949` | `#define PV_VIEWPORT_H(v)` |
| `PV_VIEWPORT_MAX` | macro | `include/page_view.h:945` | `#define PV_VIEWPORT_MAX` |
| `PV_VIEWPORT_W` | macro | `include/page_view.h:948` | `#define PV_VIEWPORT_W(v)` |
| `ancestors` | function | `include/page_view.h:1187` | `* itself by walking its ancestors (css_visibility, 0 = unset). * * An explicit value on the run WINS over the box...` |
| `bx_display` | function | `include/page_view.h:243` | `* bx_display (flex/grid);` |
| `cause` | function | `include/page_view.h:1032` | `* cause (spec/css_drops.md). Builds no view and changes nothing -- it exists so * "what is this page's CSS losing?"...` |
| `container` | function | `include/page_view.h:242` | `* cont_id groups runs of one container (-1 = none);` |
| `declare` | function | `include/page_view.h:909` | `* margin the author did not declare (px or %), 0 on a declared side (the body's * own box, or nothing for 0, owns...` |
| `default` | function | `include/page_view.h:1100` | `* structure is carried by default (not gated by caps.css). */ void pv_set_indent(pv_view *v, int indent);` |
| `form` | function | `include/page_view.h:1063` | `* form (-1 if none);` |
| `itself` | function | `include/page_view.h:371` | `* by itself (bx_width_cap2);` |
| `kind` | type_alias | `include/page_view.h:131` | `typedef struct pv_run { pv_kind kind;` |
| `node` | type_alias | `include/page_view.h:1383` | `typedef struct pv_canvas { int32_t node;` |
| `nonzero` | function | `include/page_view.h:921` | `* when nonzero (JS allowed for this page) the <noscript> subtree is suppressed. */ pv_status pv_build_ex(const...` |
| `order` | function | `include/page_view.h:307` | `* groups the runs of ONE floated element in document order (-1 = not in a float);` |
| `parent_id` | type_alias | `include/page_view.h:476` | `typedef struct pv_box_def { int parent_id;` |
| `parent_id` | type_alias | `include/page_view.h:820` | `typedef struct pv_cont_def { int parent_id;` |
| `policy` | function | `include/page_view.h:936` | `* TRUSTED parent under full network policy (spec/tab.md §8) -- page_view stays * pure and never fetches. The...` |
| `pv_at` | function | `include/page_view.h:1364` | `const pv_run *pv_at(const pv_view *v, size_t i);` |
| `pv_box_at` | function | `include/page_view.h:1369` | `const pv_box_def *pv_box_at(const pv_view *v, size_t i);` |
| `pv_box_count` | function | `include/page_view.h:1368` | `size_t pv_box_count(const pv_view *v);` |
| `pv_box_def` | struct | `include/page_view.h:476` | `` |
| `pv_canvas` | struct | `include/page_view.h:1383` | `` |
| `pv_canvas_at` | function | `include/page_view.h:1394` | `const pv_canvas *pv_canvas_at(const pv_view *v, size_t i);` |
| `pv_canvas_clear` | function | `include/page_view.h:1395` | `void pv_canvas_clear(pv_view *v);` |
| `pv_canvas_count` | function | `include/page_view.h:1393` | `size_t pv_canvas_count(const pv_view *v);` |
| `pv_canvas_find` | function | `include/page_view.h:1392` | `const pv_canvas *pv_canvas_find(const pv_view *v, int32_t node);` |
| `pv_canvas_src_node` | function | `include/page_view.h:1397` | `int32_t pv_canvas_src_node(const char *src);` |
| `pv_computed` | type_alias | `include/page_view.h:1013` | `typedef struct pv_computed pv_computed;` |
| `pv_computed_free` | function | `include/page_view.h:1028` | `void pv_computed_free(pv_computed *pc);` |
| `pv_computed_get` | function | `include/page_view.h:1025` | `int pv_computed_get(pv_computed *pc, const void *native_el, css_style *st, double *font_px, int *inherited_color);` |
| `pv_computed_new` | function | `include/page_view.h:1014` | `pv_computed *pv_computed_new(const hp_document *doc, int prefers_dark, const char *extern_css, size_t extern_len...` |
| `pv_computed_new_cached` | function | `include/page_view.h:1017` | `pv_computed *pv_computed_new_cached(const hp_document *doc, int prefers_dark, const char *extern_css, size_t...` |
| `pv_cont_at` | function | `include/page_view.h:1336` | `const pv_cont_def *pv_cont_at(const pv_view *v, size_t i);` |
| `pv_cont_count` | function | `include/page_view.h:1335` | `size_t pv_cont_count(const pv_view *v);` |
| `pv_cont_def` | struct | `include/page_view.h:821` | `` |
| `pv_count` | function | `include/page_view.h:1363` | `size_t pv_count(const pv_view *v);` |
| `pv_cq_src` | struct | `include/page_view.h:977` | `` |
| `pv_form_method` | enum | `include/page_view.h:117` | `` |
| `pv_free` | function | `include/page_view.h:1360` | `void pv_free(pv_view *v);` |
| `pv_input_type` | enum | `include/page_view.h:97` | `` |
| `pv_kind` | enum | `include/page_view.h:81` | `` |
| `pv_new` | function | `include/page_view.h:1044` | `pv_view *pv_new(void);` |
| `pv_node_ids` | struct | `include/page_view.h:997` | `` |
| `pv_placeholder_color` | function | `include/page_view.h:1353` | `int pv_placeholder_color(const css_style *ph);` |
| `pv_run` | struct | `include/page_view.h:131` | `` |
| `pv_set_bgcolor` | function | `include/page_view.h:1110` | `void pv_set_bgcolor(pv_view *v, int bg_rgb);` |
| `pv_set_block_id` | function | `include/page_view.h:1294` | `void pv_set_block_id(pv_view *v, int block_id);` |
| `pv_set_block_node` | function | `include/page_view.h:1308` | `void pv_set_block_node(pv_view *v, dom_node_id id);` |
| `pv_set_box` | function | `include/page_view.h:1273` | `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w, int box_center, int box_mt, int box_mb);` |
| `pv_set_box_maxw` | function | `include/page_view.h:1284` | `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct);` |
| `pv_set_box_pct` | function | `include/page_view.h:1279` | `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct, int box_mt_pct, int box_mb_pct);` |
| `pv_set_br_line` | function | `include/page_view.h:1320` | `void pv_set_br_line(pv_view *v, int br_line);` |
| `pv_set_color` | function | `include/page_view.h:1103` | `void pv_set_color(pv_view *v, int fg_rgb);` |
| `pv_set_cont_box` | function | `include/page_view.h:1233` | `void pv_set_cont_box(pv_view *v, int cont_box_id);` |
| `pv_set_cont_item` | function | `include/page_view.h:1249` | `void pv_set_cont_item(pv_view *v, int cont_item);` |
| `pv_set_emphasis` | function | `include/page_view.h:1095` | `void pv_set_emphasis(pv_view *v, int bold, int italic);` |
| `pv_set_flex` | function | `include/page_view.h:1242` | `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis, int flex_order, int flex_direction, int...` |
| `pv_set_flex_mauto` | function | `include/page_view.h:1245` | `void pv_set_flex_mauto(pv_view *v, int mauto);` |
| `pv_set_float` | function | `include/page_view.h:1263` | `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear, int float_ml, int float_ml_pct, int...` |
| `pv_set_float_w` | function | `include/page_view.h:1260` | `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box, int float_ow, int float_ow_pct, int...` |
| `pv_set_grad_text` | function | `include/page_view.h:1203` | `void pv_set_grad_text(pv_view *v, int n, int angle, const int *c4);` |
| `pv_set_grid` | function | `include/page_view.h:1234` | `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span);` |
| `pv_set_grid_area` | function | `include/page_view.h:1223` | `void pv_set_grid_area(pv_view *v, int row_start, int col_start);` |
| `pv_set_grid_rows` | function | `include/page_view.h:1224` | `void pv_set_grid_rows(pv_view *v, int grid_rows);` |
| `pv_set_input_checked` | function | `include/page_view.h:1340` | `void pv_set_input_checked(pv_view *v, int checked);` |
| `pv_set_input_placeholder` | function | `include/page_view.h:1344` | `void pv_set_input_placeholder(pv_view *v, int ph_color);` |
| `pv_set_input_select_opts` | function | `include/page_view.h:1357` | `void pv_set_input_select_opts(pv_view *v, const char *select_opts);` |
| `pv_set_justify_self` | function | `include/page_view.h:1305` | `void pv_set_justify_self(pv_view *v, int justify_self);` |
| `pv_set_node_id` | function | `include/page_view.h:1289` | `void pv_set_node_id(pv_view *v, dom_node_id node_id);` |
| `pv_set_oof` | function | `include/page_view.h:1302` | `void pv_set_oof(pv_view *v, int oof);` |
| `pv_set_own_box` | function | `include/page_view.h:1298` | `void pv_set_own_box(pv_view *v, int box_id);` |
| `pv_set_row_span` | function | `include/page_view.h:1219` | `void pv_set_row_span(pv_view *v, int row_span);` |
| `pv_set_text_ext` | function | `include/page_view.h:1197` | `void pv_set_text_ext(pv_view *v, const pv_text_ext *e);` |
| `pv_set_text_style` | function | `include/page_view.h:1119` | `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs, int line_scale, int text_decoration);` |
| `pv_set_ua_tag` | function | `include/page_view.h:1229` | `void pv_set_ua_tag(pv_view *v, int ua_tag);` |
| `pv_status` | enum | `include/page_view.h:34` | `` |
| `pv_svg_append_root_attrs` | function | `include/page_view.h:1350` | `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs, size_t *out_len);` |
| `pv_text_ext` | struct | `include/page_view.h:1135` | `` |
| `pv_text_ext_reset` | function | `include/page_view.h:1182` | `void pv_text_ext_reset(pv_text_ext *e);` |
| `pv_view` | struct | `include/page_view.h:872` | `` |
| `resolved` | function | `include/page_view.h:928` | `* author CSS is still resolved (the presentation layer decides whether to apply it). * pv_build_ex is pv_build_full...` |
| `run` | function | `include/page_view.h:1206` | `* run (cont_id, the bx_display, the parsed gap/justify/cols, plus flex-wrap/ * row-gap/align-items). No-op on an...` |
| `scale` | function | `include/page_view.h:656` | `* scale(1)) and rotate in whole degrees (transform_rotate);` |
| `shc_cache` | struct | `include/page_view.h:966` | `` |
| `tree` | function | `include/page_view.h:701` | `* box tree (a mask covers its whole subtree);` |
| `word_spacing` | type_alias | `include/page_view.h:1135` | `typedef struct pv_text_ext { int font_family, text_transform, letter_spacing, word_spacing;` |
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
| `anyway` | function | `include/prefs.h:106` | `* page is rendered by the normal confined pipeline anyway (defence in depth). * *out is owned (free());` |
| `free` | function | `include/prefs.h:72` | `* free(). */ prefs_status prefs_format(const prefs_state *p, char **out, size_t *out_len);` |
| `prefs_bookmark_index` | function | `include/prefs.h:82` | `int prefs_bookmark_index(const prefs_state *p, const char *url);` |
| `prefs_entry` | struct | `include/prefs.h:45` | `` |
| `prefs_free` | function | `include/prefs.h:69` | `void prefs_free(prefs_state *p);` |
| `prefs_init` | function | `include/prefs.h:66` | `void prefs_init(prefs_state *p);` |
| `prefs_state` | struct | `include/prefs.h:50` | `` |
| `prefs_status` | enum | `include/prefs.h:36` | `` |
| `prefs_suggest` | function | `include/prefs.h:101` | `int prefs_suggest(const prefs_state *p, const char *query, char *out, size_t row_len, int max_rows);` |
| `theme_mode` | type_alias | `include/prefs.h:49` | `typedef struct prefs_state { int theme_mode;` |
| `FREEDOM_PRES_HINTS_H` | macro | `include/pres_hints.h:8` | `#define FREEDOM_PRES_HINTS_H` |
| `PH_ATTR_MAX` | macro | `include/pres_hints.h:17` | `#define PH_ATTR_MAX` |
| `PH_CENTERED` | macro | `include/pres_hints.h:26` | `#define PH_CENTERED` |
| `PH_DIM_MAX_PX` | macro | `include/pres_hints.h:18` | `#define PH_DIM_MAX_PX` |
| `PH_QUIRKS` | macro | `include/pres_hints.h:27` | `#define PH_QUIRKS` |
| `ph_apply` | function | `include/pres_hints.h:31` | `void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs);` |
| `ph_cell_padding` | function | `include/pres_hints.h:41` | `void ph_cell_padding(int cellpad, css_style *cs);` |
| `ph_parse_dimension` | function | `include/pres_hints.h:24` | `int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille);` |
| `ph_parse_nonneg` | function | `include/pres_hints.h:34` | `int ph_parse_nonneg(const char *s, size_t len, int *out);` |
| `ph_table_cellpadding` | function | `include/pres_hints.h:37` | `int ph_table_cellpadding(ph_attr_fn get, void *ctx);` |
| `FREEDOM_PROFILE_H` | macro | `include/profile.h:2` | `#define FREEDOM_PROFILE_H` |
| `PROFILE_KEY_FILE` | macro | `include/profile.h:32` | `#define PROFILE_KEY_FILE` |
| `PROFILE_PREFS_FILE` | macro | `include/profile.h:33` | `#define PROFILE_PREFS_FILE` |
| `absent` | function | `include/profile.h:53` | `* the keyfile when absent (0600, atomic write);` |
| `closed` | function | `include/profile.h:54` | `* wrong size fails closed (PROFILE_ERR_KEY, never overwritten). Derives the * AEAD key (Argon2id, per-device salt)...` |
| `dir` | type_alias | `include/profile.h:45` | `typedef struct profile_ctx { char dir[1024];` |
| `profile_close` | function | `include/profile.h:67` | `void profile_close(profile_ctx *ctx);` |
| `profile_ctx` | struct | `include/profile.h:46` | `` |
| `profile_status` | enum | `include/profile.h:35` | `` |
| `FREEDOM_PSL_DATA_H` | macro | `include/psl_data.h:2` | `#define FREEDOM_PSL_DATA_H` |
| `psl_exceptions` | variable | `include/psl_data.h:25` | `extern const char *const psl_exceptions[];` |
| `psl_exceptions_n` | variable | `include/psl_data.h:26` | `extern const size_t psl_exceptions_n;` |
| `psl_rules` | variable | `include/psl_data.h:21` | `extern const char *const psl_rules[];` |
| `psl_rules_n` | variable | `include/psl_data.h:22` | `extern const size_t psl_rules_n;` |
| `psl_wildcards` | variable | `include/psl_data.h:23` | `extern const char *const psl_wildcards[];` |
| `psl_wildcards_n` | variable | `include/psl_data.h:24` | `extern const size_t psl_wildcards_n;` |
| `FREEDOM_RENDER_DOC_H` | macro | `include/render_doc.h:2` | `#define FREEDOM_RENDER_DOC_H` |
| `IMG_FAIL_OK` | function | `include/render_doc.h:369` | `* IMG_FAIL_OK (not a failure) or the reason is unknown. */ const char *rd_image_fail_label(img_fail_reason reason);` |
| `RD_IMAGE` | function | `include/render_doc.h:59` | `* RD_IMAGE (image src) and RD_INPUT (the owning form's action);` |
| `decision` | function | `include/render_doc.h:363` | `* decision (e.g. "image (allowed)" / "image blocked: tracking pixel"). Never * NULL. */ const char...` |
| `default` | function | `include/render_doc.h:154` | `* default (layout is structure, not author styling, and leaks nothing to the * network) so the presentation layer...` |
| `form` | function | `include/render_doc.h:63` | `* form (-1 = none);` |
| `img_fail_reason` | enum | `include/render_doc.h:34` | `` |
| `kind` | type_alias | `include/render_doc.h:64` | `typedef struct rd_block { rd_kind kind;` |
| `list` | function | `include/render_doc.h:18` | `* inert display list (page_view) and the presentation orchestrator (the GUI and * the --headless writer). It decides...` |
| `rd_at` | function | `include/render_doc.h:329` | `const rd_block *rd_at(const rd_doc *d, size_t i);` |
| `rd_block` | struct | `include/render_doc.h:64` | `` |
| `rd_block_heading_level` | function | `include/render_doc.h:360` | `int rd_block_heading_level(const rd_block *b);` |
| `rd_block_tag` | function | `include/render_doc.h:353` | `const char *rd_block_tag(const rd_block *b);` |
| `rd_box_at` | function | `include/render_doc.h:336` | `const pv_box_def *rd_box_at(const rd_doc *d, size_t i);` |
| `rd_box_count` | function | `include/render_doc.h:335` | `size_t rd_box_count(const rd_doc *d);` |
| `rd_canvas_find` | function | `include/render_doc.h:334` | `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href);` |
| `rd_cont_at` | function | `include/render_doc.h:341` | `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i);` |
| `rd_cont_count` | function | `include/render_doc.h:340` | `size_t rd_cont_count(const rd_doc *d);` |
| `rd_count` | function | `include/render_doc.h:328` | `size_t rd_count(const rd_doc *d);` |
| `rd_doc` | struct | `include/render_doc.h:268` | `` |
| `rd_free` | function | `include/render_doc.h:325` | `void rd_free(rd_doc *d);` |
| `rd_input_invisible` | function | `include/render_doc.h:379` | `int rd_input_invisible(int input_type);` |
| `rd_input_label` | function | `include/render_doc.h:374` | `const char *rd_input_label(int input_type);` |
| `rd_kind` | enum | `include/render_doc.h:42` | `` |
| `rd_kind_name` | function | `include/render_doc.h:345` | `const char *rd_kind_name(rd_kind k);` |
| `rd_status` | enum | `include/render_doc.h:306` | `` |
| `rdp_images_warning` | function | `include/render_doc.h:315` | `* rdp_images_warning() is prepended so the user is always told. Each image * becomes an RD_IMAGE block whose...` |
| `to` | function | `include/render_doc.h:254` | `* belongs to (-1 = none);` |
| `FREEDOM_RENDER_POLICY_H` | macro | `include/render_policy.h:2` | `#define FREEDOM_RENDER_POLICY_H` |
| `RDP_TRACKER_MAX_DIM` | macro | `include/render_policy.h:27` | `#define RDP_TRACKER_MAX_DIM` |
| `images` | type_alias | `include/render_policy.h:32` | `typedef struct rdp_caps { bool images;` |
| `rdp_caps` | struct | `include/render_policy.h:32` | `` |
| `rdp_images_warning` | function | `include/render_policy.h:69` | `const char *rdp_images_warning(void);` |
| `rdp_img_decision` | enum | `include/render_policy.h:39` | `` |
| `rdp_img_reason` | function | `include/render_policy.h:66` | `const char *rdp_img_reason(rdp_img_decision d);` |
| `rdp_is_tracking_pixel` | function | `include/render_policy.h:53` | `int rdp_is_tracking_pixel(int w, int h);` |
| `size` | function | `include/render_policy.h:56` | `* announced size (e.g. <img width height>);` |
| `FREEDOM_RENDERER_H` | macro | `include/renderer.h:2` | `#define FREEDOM_RENDERER_H` |
| `RD_MAX_FIELD` | macro | `include/renderer.h:38` | `#define RD_MAX_FIELD` |
| `RD_MAX_INPUT` | macro | `include/renderer.h:37` | `#define RD_MAX_INPUT` |
| `rd_result` | struct | `include/renderer.h:29` | `` |
| `rd_result_free` | function | `include/renderer.h:46` | `void rd_result_free(rd_result *out);` |
| `rd_status` | enum | `include/renderer.h:20` | `` |
| `status` | type_alias | `include/renderer.h:28` | `typedef struct rd_result { rd_status status;` |
| `FREEDOM_REQ_META_H` | macro | `include/req_meta.h:4` | `#define FREEDOM_REQ_META_H` |
| `RQM_ORIGIN_MAX` | macro | `include/req_meta.h:18` | `#define RQM_ORIGIN_MAX` |
| `RQM_REFERER_MAX` | macro | `include/req_meta.h:17` | `#define RQM_REFERER_MAX` |
| `is` | function | `include/req_meta.h:37` | `* origin where it is (a trusted page). */ int rqm_referer(const char *initiator, const char *target, int share, char...` |
| `rqm_accept` | function | `include/req_meta.h:22` | `const char *rqm_accept(rqm_dest d);` |
| `rqm_ask` | struct | `include/req_meta.h:55` | `` |
| `rqm_dest_line` | function | `include/req_meta.h:50` | `const char *rqm_dest_line(rqm_dest d);` |
| `rqm_dest_token` | function | `include/req_meta.h:23` | `const char *rqm_dest_token(rqm_dest d);` |
| `rqm_is_navigation` | function | `include/req_meta.h:26` | `int rqm_is_navigation(rqm_dest d);` |
| `rqm_mode` | function | `include/req_meta.h:24` | `const char *rqm_mode(rqm_dest d);` |
| `rqm_origin` | function | `include/req_meta.h:42` | `int rqm_origin(const char *initiator, const char *target, rqm_dest d, const char *method, int share, char *out...` |
| `rqm_origin_of` | function | `include/req_meta.h:34` | `int rqm_origin_of(const char *url, char *out, size_t cap);` |
| `rqm_priority` | function | `include/req_meta.h:25` | `const char *rqm_priority(rqm_dest d);` |

Next: [SYMBOLS_p8.md](SYMBOLS_p8.md)
