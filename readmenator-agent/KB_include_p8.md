# Subsystem: include (page 8 of 12)
Previous: [KB_include_p7.md](KB_include_p7.md)

## include/js_webgl.h
- Layer: utility
- Language: h
- Symbols:
  - `FREEDOM_JS_WEBGL_H` (macro, line 2) `#define FREEDOM_JS_WEBGL_H`
- Depends on: `include/js_dom.h`
- Imported by: `src/js_webgl.c`, `src/tab_child_js.c`

## include/json_lite.h
- Doc: jsl_parse: Parses one JSON value (surrounding whitespace allowed, nothing else).
- Layer: utility
- Language: h
- Symbols:
  - `jsl_doc` (type_alias, line 30) `typedef struct jsl_doc jsl_doc;`
  - `jsl_parse` (function, line 35) `jsl_doc *jsl_parse(const char *text, size_t len, unsigned flags);`
  - `jsl_root` (function, line 38) `int jsl_root(const jsl_doc *d);`
  - `jsl_str` (function, line 44) `const char *jsl_str(const jsl_doc *d, int node, size_t *len);`
  - `jsl_num` (function, line 47) `double jsl_num(const jsl_doc *d, int node);`
  - `jsl_len` (function, line 50) `size_t jsl_len(const jsl_doc *d, int node);`
  - `jsl_at` (function, line 53) `int jsl_at(const jsl_doc *d, int node, size_t i);`
  - `jsl_first` (function, line 57) `int jsl_first(const jsl_doc *d, int node);`
  - `jsl_next` (function, line 58) `int jsl_next(const jsl_doc *d, int child);`
  - `jsl_key_at` (function, line 61) `const char *jsl_key_at(const jsl_doc *d, int node, size_t i, size_t *len);`
  - `jsl_key_of` (function, line 65) `const char *jsl_key_of(const jsl_doc *d, int child, size_t *len);`
  - `jsl_get` (function, line 68) `int jsl_get(const jsl_doc *d, int node, const char *key);`
  - `jsl_get_str` (function, line 71) `const char *jsl_get_str(const jsl_doc *d, int node, const char *key);`
  - `expression` (function, line 74) `* escaped so the text is also a valid JavaScript expression (U+2028/2029 escaped, '<' * escaped as <). NULL on OOM...`
  - `jsl_quote` (function, line 80) `char *jsl_quote(const char *s, size_t n, size_t *len);`
  - `jsl_free` (function, line 83) `void jsl_free(jsl_doc *d);`
  - `FREEDOM_JSON_LITE_H` (macro, line 2) `#define FREEDOM_JSON_LITE_H`
  - `JSL_MAX_TEXT` (macro, line 18) `#define JSL_MAX_TEXT`
  - `JSL_MAX_NODES` (macro, line 19) `#define JSL_MAX_NODES`
  - `JSL_MAX_NODES_LARGE` (macro, line 20) `#define JSL_MAX_NODES_LARGE`
  - `JSL_MAX_DEPTH` (macro, line 21) `#define JSL_MAX_DEPTH`
  - `JSL_COMMENTS` (macro, line 28) `#define JSL_COMMENTS`
  - `JSL_LARGE` (macro, line 29) `#define JSL_LARGE`
- Imported by: `fuzz/fuzz_ext_api.c`, `fuzz/fuzz_ext_inject.c`, `fuzz/fuzz_json_lite.c`, `fuzz/fuzz_web_request.c`, `include/dnr_redirect.h`, `include/ext_action.h`, `include/ext_menu.h`, `src/bookmark_io.c`, `src/dnr.c`, `src/ext_api.c`, `src/ext_inject.c`, `src/ext_install.c`, `src/json_lite.c`, `src/tab_child_css.c`, `src/tab_child_js.c`, `src/web_request.c`, `src/webext.c`, `src/webext_store.c`, `tests/test_json_lite.c`, `tests/test_web_request.c`

## include/lazy_load.h
- Layer: utility
- Language: h
- Symbols:
  - `FREEDOM_LAZY_LOAD_H` (macro, line 2) `#define FREEDOM_LAZY_LOAD_H`
- Imported by: `gui/bui_window.h`, `tests/test_ui.c`

## include/line_break.h
- Doc: soft wrap opportunities inside a word (UAX 14, as Firefox takes them).
- Layer: utility
- Language: h
- Symbols:
  - `lbk_iter` (struct, line 15)
  - `lbk_init` (function, line 25) `void lbk_init(lbk_iter *it, const char *s, size_t n, int keep_all);`
  - `lbk_next` (function, line 29) `size_t lbk_next(lbk_iter *it);`
  - `lbk_between` (function, line 33) `int lbk_between(const char *a, size_t na, const char *b, size_t nb, int keep_all);`
  - `lbk_last` (function, line 36) `size_t lbk_last(const char *s, size_t n, int keep_all);`
  - `lbk_soft_hyphen` (function, line 39) `int lbk_soft_hyphen(const char *s, size_t cut);`
  - `LINE_BREAK_H` (macro, line 6) `#define LINE_BREAK_H`
- Imported by: `fuzz/fuzz_line_break.c`, `gui/bui_window.h`, `src/line_break.c`, `tests/test_line_break.c`

## include/link_nav.h
- Doc: ln_block_reason: Why a reference was blocked, for a precise user-facing notice and for *...
- Layer: utility
- Language: h
- Symbols:
  - `ln_result` (struct, line 62)
  - `ln_action` (enum, line 40)
  - `ln_target_kind` (enum, line 46)
  - `ln_block_reason` (enum, line 54)
  - `ln_status` (enum, line 70)
  - `action` (type_alias, line 61) `typedef struct ln_result { ln_action action;`
  - `dropped` (function, line 36) `* A longer fragment is dropped (stored as "");`
  - `ln_block_reason_text` (function, line 85) `const char *ln_block_reason_text(ln_block_reason reason);`
  - `FREEDOM_LINK_NAV_H` (macro, line 2) `#define FREEDOM_LINK_NAV_H`
  - `LN_MAX_TARGET` (macro, line 33) `#define LN_MAX_TARGET`
  - `LN_MAX_FRAGMENT` (macro, line 38) `#define LN_MAX_FRAGMENT`
- Imported by: `fuzz/fuzz_link_preview.c`, `fuzz/fuzz_url.c`, `gui/bui_window.h`, `src/frame_host.c`, `src/freedom.c`, `src/link_nav.c`, `src/link_preview.c`, `src/page_load.c`, `src/tab_internal.h`, `tests/test_link_nav.c`

## include/link_preview.h
- Layer: utility
- Language: h
- Symbols:
  - `lp_preview` (struct, line 29)
  - `lp_kind` (enum, line 23)
  - `lp_status` (enum, line 36)
  - `kind` (type_alias, line 28) `typedef struct lp_preview { lp_kind kind;`
  - `FREEDOM_LINK_PREVIEW_H` (macro, line 2) `#define FREEDOM_LINK_PREVIEW_H`
  - `LP_TEXT_MAX` (macro, line 21) `#define LP_TEXT_MAX`
- Imported by: `fuzz/fuzz_link_preview.c`, `gui/browser_ui_internal.h`, `src/link_preview.c`, `tests/test_link_preview.c`

## include/link_sheets.h
- Doc: lks_item: #include <stddef.h> #include <stdint.h> #define LKS_MAX 2048u           /* links...
- Layer: utility
- Language: h
- Symbols:
  - `lks_item` (struct, line 25)
  - `lks_entry` (struct, line 33)
  - `node` (type_alias, line 25) `typedef struct lks_item { uint32_t node;`
  - `id` (type_alias, line 32) `typedef struct lks_entry { uint32_t id;`
  - `lks_set` (type_alias, line 46) `typedef struct lks_set lks_set;`
  - `lks_new` (function, line 49) `lks_set *lks_new(void);`
  - `lks_free` (function, line 50) `void lks_free(lks_set *s);`
  - `lks_sync` (function, line 55) `int lks_sync(lks_set *s, const lks_item *items, size_t n);`
  - `lks_count` (function, line 58) `size_t lks_count(const lks_set *s);`
  - `lks_at` (function, line 59) `const lks_entry *lks_at(const lks_set *s, size_t i);`
  - `lks_take_new` (function, line 62) `const lks_entry *lks_take_new(lks_set *s);`
  - `lks_deliver` (function, line 66) `int lks_deliver(lks_set *s, uint32_t id, const char *text, size_t len);`
  - `lks_keep_source` (function, line 69) `int lks_keep_source(lks_set *s, uint32_t id, const char *src, size_t len);`
  - `lks_replace` (function, line 72) `int lks_replace(lks_set *s, uint32_t id, const char *text, size_t len);`
  - `lks_applies` (function, line 75) `int lks_applies(const lks_entry *e);`
  - `FREEDOM_LINK_SHEETS_H` (macro, line 2) `#define FREEDOM_LINK_SHEETS_H`
  - `LKS_MAX` (macro, line 16) `#define LKS_MAX`
- Imported by: `src/link_sheets.c`, `src/tab_child_css.c`, `src/tab_internal.h`, `tests/test_link_sheets.c`

## include/load_status.h
- Doc: lds_state: load_status (lds_) -- how far a navigation is and what the window says about it: a...
- Layer: utility
- Language: h
- Symbols:
  - `lds_state` (struct, line 23)
  - `lds_phase` (enum, line 20)
  - `nav` (type_alias, line 23) `typedef struct lds_state { uint64_t nav;`
  - `lds_step` (function, line 34) `double lds_step(lds_state *st, uint64_t nav, lds_phase phase, int64_t now, int64_t total, uint64_t t_ms);`
  - `lds_alpha` (function, line 37) `double lds_alpha(const lds_state *st, uint64_t t_ms);`
  - `lds_text` (function, line 40) `size_t lds_text(lds_phase phase, const char *url, int64_t now, char *out, size_t cap);`
  - `FREEDOM_LOAD_STATUS_H` (macro, line 2) `#define FREEDOM_LOAD_STATUS_H`
  - `LDS_FADE_MS` (macro, line 17) `#define LDS_FADE_MS`
  - `LDS_TEXT_MAX` (macro, line 18) `#define LDS_TEXT_MAX`
- Imported by: `fuzz/fuzz_ext_prompt.c`, `gui/bui_window.h`, `src/load_status.c`, `tests/test_load_status.c`

## include/local_store.h
- Doc: ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and...
- Layer: data_access
- Language: h
- Symbols:
  - `ls_aead` (enum, line 34)
  - `ls_status` (enum, line 39)
  - `ls_free` (function, line 80) `void ls_free(uint8_t *buf, size_t len);`
  - `FREEDOM_LOCAL_STORE_H` (macro, line 2) `#define FREEDOM_LOCAL_STORE_H`
  - `LS_KEY_LEN` (macro, line 26) `#define LS_KEY_LEN`
  - `LS_SALT_LEN` (macro, line 27) `#define LS_SALT_LEN`
  - `LS_NONCE_LEN` (macro, line 28) `#define LS_NONCE_LEN`
  - `LS_TAG_LEN` (macro, line 29) `#define LS_TAG_LEN`
  - `LS_HEADER_LEN` (macro, line 30) `#define LS_HEADER_LEN`
  - `LS_OVERHEAD` (macro, line 31) `#define LS_OVERHEAD`
  - `LS_MAX_PLAINTEXT` (macro, line 32) `#define LS_MAX_PLAINTEXT`
- Imported by: `include/disk_store.h`, `include/ext_persist.h`, `include/http_cache.h`, `include/pq_seal.h`, `include/profile.h`, `src/disk_store.c`, `src/local_store.c`, `tests/test_disk_store.c`, `tests/test_local_store.c`

## include/mask_cache.h
- Doc: mask_cache (mkc_) -- 8-bit alpha masks retained across frames (spec/mask_cache.md).
- Layer: infrastructure
- Language: h
- Symbols:
  - `mkc_key` (struct, line 17)
  - `h` (type_alias, line 17) `typedef struct mkc_key { int w, h;`
  - `mkc_cache` (type_alias, line 24) `typedef struct mkc_cache mkc_cache;`
  - `mkc_new` (function, line 29) `mkc_cache *mkc_new(size_t byte_budget, size_t max_entries);`
  - `mkc_free` (function, line 32) `void mkc_free(mkc_cache *c);`
  - `mkc_clear` (function, line 35) `void mkc_clear(mkc_cache *c);`
  - `mkc_get` (function, line 39) `const unsigned char *mkc_get(mkc_cache *c, const mkc_key *k, int *stride);`
  - `mkc_put` (function, line 45) `unsigned char *mkc_put(mkc_cache *c, const mkc_key *k, int stride);`
  - `mkc_bytes` (function, line 48) `size_t mkc_bytes(const mkc_cache *c);`
  - `mkc_count` (function, line 49) `size_t mkc_count(const mkc_cache *c);`
  - `FREEDOM_MASK_CACHE_H` (macro, line 2) `#define FREEDOM_MASK_CACHE_H`
- Imported by: `fuzz/fuzz_mask_cache.c`, `gui/bui_window.h`, `src/mask_cache.c`, `tests/test_mask_cache.c`

## include/media_convert.h
- Doc: mcv_video_bytes: Bytes `dst` must hold for mcv_video: aligned rows plus a tail libswscale may...
- Layer: utility
- Language: h
- Symbols:
  - `mcv_video_bytes` (function, line 22) `size_t mcv_video_bytes(int w, int h);`
  - `mcv_video` (function, line 26) `int mcv_video(struct SwsContext **sws, const AVFrame *f, uint8_t *dst, int w, int h);`
  - `mcv_pcm_bytes` (function, line 29) `size_t mcv_pcm_bytes(int samples, int channels);`
  - `mcv_audio` (function, line 33) `void mcv_audio(const AVFrame *f, uint8_t *dst, int channels);`
  - `FREEDOM_MEDIA_CONVERT_H` (macro, line 2) `#define FREEDOM_MEDIA_CONVERT_H`
  - `MCV_MAX_DIM` (macro, line 16) `#define MCV_MAX_DIM`
  - `MCV_MAX_CHANNELS` (macro, line 17) `#define MCV_MAX_CHANNELS`
  - `MCV_MAX_SAMPLES` (macro, line 18) `#define MCV_MAX_SAMPLES`
- Imported by: `fuzz/fuzz_media_convert.c`, `src/media_convert.c`, `src/media_decoder.c`, `tests/test_media_convert.c`

## include/media_decoder.h
- Doc: md_cmd: Communicates with the parent over two pipes: out_fd: decoder → parent (frames, stream...
- Layer: utility
- Language: h
- Symbols:
  - `md_pacer` (struct, line 72)
  - `md_cmd` (enum, line 29)
  - `md_resp` (enum, line 43)
  - `epoch_ms` (type_alias, line 71) `typedef struct md_pacer { uint64_t epoch_ms;`
  - `md_pace_due_ms` (function, line 84) `static inline uint64_t md_pace_due_ms(md_pacer *p, uint64_t now_ms,
                             ...`
  - `media_decoder_run` (function, line 104) `void media_decoder_run(int out_fd, int cmd_fd);`
  - `media_decoder_spawn` (function, line 109) `int media_decoder_spawn(pid_t *pid, int *out_fd, int *cmd_fd);`
  - `FREEDOM_MEDIA_DECODER_H` (macro, line 2) `#define FREEDOM_MEDIA_DECODER_H`
  - `MD_MAX_SEGMENT_BYTES` (macro, line 51) `#define MD_MAX_SEGMENT_BYTES`
  - `MD_PACE_MAX_LAG_MS` (macro, line 63) `#define MD_PACE_MAX_LAG_MS`
  - `MD_PACE_MAX_STEP_MS` (macro, line 67) `#define MD_PACE_MAX_STEP_MS`
  - `MD_MAX_CATCHUP_READS` (macro, line 70) `#define MD_MAX_CATCHUP_READS`
- Imported by: `gui/bui_window.h`, `src/freedom.c`, `src/media_decoder.c`, `src/media_frames_run.c`, `src/mse_player.c`, `tests/test_media_decoder.c`, `tests/test_media_frames.c`

## include/media_frames.h
- Doc: mf_frame: media_frames -- bounded decoded video frames for drawImage(video) on trusted pages...
- Layer: utility
- Language: h
- Symbols:
  - `mf_frame` (struct, line 26)
  - `mf_set` (struct, line 32)
  - `pts_us` (type_alias, line 26) `typedef struct mf_frame { int64_t pts_us;`
  - `f` (type_alias, line 31) `typedef struct mf_set { mf_frame f[MF_MAX_FRAMES];`
  - `mf_init` (function, line 38) `void mf_init(mf_set *s);`
  - `mf_free` (function, line 40) `void mf_free(mf_set *s);`
  - `mf_admit` (function, line 45) `int mf_admit(const mf_set *s, int64_t pts_us, uint32_t w, uint32_t h);`
  - `mf_push` (function, line 49) `int mf_push(mf_set *s, int64_t pts_us, uint32_t w, uint32_t h, uint8_t *argb);`
  - `mf_at` (function, line 53) `int mf_at(const mf_set *s, int64_t t_us);`
  - `mf_write` (function, line 57) `int mf_write(mf_io_fn wr, void *ctx, const mf_set *s);`
  - `mf_read` (function, line 60) `int mf_read(mf_io_fn rd, void *ctx, mf_set *out);`
  - `mf_decode_media` (function, line 64) `int mf_decode_media(const uint8_t *bytes, size_t len, mf_set *out);`
  - `FREEDOM_MEDIA_FRAMES_H` (macro, line 2) `#define FREEDOM_MEDIA_FRAMES_H`
  - `MF_MAX_INPUT` (macro, line 17) `#define MF_MAX_INPUT`
  - `MF_MAX_FRAMES` (macro, line 18) `#define MF_MAX_FRAMES`
  - `MF_STEP_US` (macro, line 19) `#define MF_STEP_US`
  - `MF_MAX_SIDE` (macro, line 20) `#define MF_MAX_SIDE`
  - `MF_MAX_TOTAL_BYTES` (macro, line 21) `#define MF_MAX_TOTAL_BYTES`
  - `MF_DEADLINE_MS` (macro, line 22) `#define MF_DEADLINE_MS`
  - `MF_MAX_PTS_US` (macro, line 23) `#define MF_MAX_PTS_US`
- Imported by: `fuzz/fuzz_media_frames.c`, `gui/bui_window.h`, `include/js_media.h`, `include/media_pcm.h`, `src/media_frames.c`, `src/media_frames_run.c`, `src/tab_internal.h`, `tests/test_frame_host.c`, `tests/test_media_frames.c`, `tests/test_tab.c`

## include/media_pcm.h
- Doc: mpc_push: Appends n bytes at rate/ch; the first call fixes the format.
- Layer: utility
- Language: h
- Symbols:
  - `mpc_set` (struct, line 25)
  - `ch` (type_alias, line 24) `typedef struct mpc_set { uint32_t rate, ch;`
  - `mpc_init` (function, line 31) `void mpc_init(mpc_set *s);`
  - `mpc_free` (function, line 32) `void mpc_free(mpc_set *s);`
  - `mpc_push` (function, line 35) `int mpc_push(mpc_set *s, uint32_t rate, uint32_t ch, const uint8_t *b, size_t n);`
  - `mpc_write` (function, line 39) `int mpc_write(mf_io_fn wr, void *ctx, const mpc_set *s);`
  - `mpc_read` (function, line 40) `int mpc_read(mf_io_fn rd, void *ctx, mpc_set *out);`
  - `mpc_decode_media` (function, line 43) `int mpc_decode_media(const uint8_t *bytes, size_t len, mpc_set *out);`
  - `FREEDOM_MEDIA_PCM_H` (macro, line 2) `#define FREEDOM_MEDIA_PCM_H`
  - `MPC_MAX_BYTES` (macro, line 19) `#define MPC_MAX_BYTES`
  - `MPC_MAX_CH` (macro, line 20) `#define MPC_MAX_CH`
  - `MPC_MIN_RATE` (macro, line 21) `#define MPC_MIN_RATE`
  - `MPC_MAX_RATE` (macro, line 22) `#define MPC_MAX_RATE`
  - `MPC_DEADLINE_MS` (macro, line 23) `#define MPC_DEADLINE_MS`
- Depends on: `include/media_frames.h`
- Imported by: `fuzz/fuzz_media_frames.c`, `gui/bui_window.h`, `include/js_webaudio.h`, `src/media_frames_run.c`, `src/media_pcm.c`, `tests/test_media_frames.c`, `tests/test_tab.c`

## include/media_probe.h
- Layer: utility
- Language: h
- Symbols:
  - `mpr_info` (struct, line 23)
  - `mpr_container` (enum, line 21)
  - `mpr_status` (enum, line 30)
  - `container` (type_alias, line 22) `typedef struct mpr_info { mpr_container container;`
  - `FREEDOM_MEDIA_PROBE_H` (macro, line 2) `#define FREEDOM_MEDIA_PROBE_H`
  - `MPR_MAX_DEPTH` (macro, line 16) `#define MPR_MAX_DEPTH`
  - `MPR_MAX_BOXES` (macro, line 17) `#define MPR_MAX_BOXES`
  - `MPR_MAX_DIM` (macro, line 18) `#define MPR_MAX_DIM`
  - `MPR_MAX_DURATION_S` (macro, line 19) `#define MPR_MAX_DURATION_S`
- Imported by: `fuzz/fuzz_media_probe.c`, `src/js_media.c`, `src/media_probe.c`, `tests/test_media_probe.c`

## include/media_probe_audio.h
- Doc: mpra_probe: 1 when it is one of them, with *seconds its length (0 = unknown, may be not finite...
- Layer: utility
- Language: h
- Symbols:
  - `mpra_probe` (function, line 19) `int mpra_probe(const uint8_t *d, size_t n, double *seconds);`
  - `FREEDOM_MEDIA_PROBE_AUDIO_H` (macro, line 2) `#define FREEDOM_MEDIA_PROBE_AUDIO_H`
- Imported by: `src/media_probe.c`, `src/media_probe_audio.c`

## include/motion.h
- Doc: mo_reset: #endif #include "css_motion.h" typedef struct mo_state mo_state; /* Events to fire...
- Layer: utility
- Language: h
- Symbols:
  - `mo_state` (type_alias, line 14) `typedef struct mo_state mo_state;`
  - `mo_new` (function, line 22) `mo_state *mo_new(void);`
  - `mo_free` (function, line 23) `void mo_free(mo_state *s);`
  - `mo_reset` (function, line 25) `void mo_reset(mo_state *s);`
  - `mo_update` (function, line 29) `int mo_update(mo_state *s, const cmo_table *t, double now, mo_event_fn fn, void *user);`
  - `mo_frame` (function, line 31) `int mo_frame(mo_state *s, double now);`
  - `mo_get` (function, line 33) `const cmo_vals *mo_get(const mo_state *s, int32_t node);`
  - `FREEDOM_MOTION_H` (macro, line 7) `#define FREEDOM_MOTION_H`
- Depends on: `include/css_motion.h`
- Imported by: `fuzz/fuzz_motion.c`, `include/render_doc.h`, `src/motion.c`, `src/tab_internal.h`, `tests/test_motion.c`

## include/mp4_remux.h
- Layer: utility
- Language: h
- Symbols:
  - `mrx_kind` (enum, line 21)
  - `mrx_status` (enum, line 23)
  - `FREEDOM_MP4_REMUX_H` (macro, line 2) `#define FREEDOM_MP4_REMUX_H`
  - `MRX_MAX_SAMPLES` (macro, line 16) `#define MRX_MAX_SAMPLES`
  - `MRX_MAX_DEPTH` (macro, line 17) `#define MRX_MAX_DEPTH`
  - `MRX_MAX_BOXES` (macro, line 18) `#define MRX_MAX_BOXES`
  - `MRX_FRAG_MS` (macro, line 19) `#define MRX_FRAG_MS`
- Imported by: `fuzz/fuzz_mp4_remux.c`, `src/js_mse.c`, `src/mp4_remux.c`, `tests/test_mp4_remux.c`

## include/mse_player.h
- Doc: msp_state: What the browser's own controls show of an element; known = the page plays it here...
- Layer: utility
- Language: h
- Symbols:
  - `msp_state` (struct, line 49)
  - `msp_hub` (type_alias, line 20) `typedef struct msp_hub msp_hub;`
  - `volume` (type_alias, line 49) `typedef struct msp_state { int known, playing, volume;`
  - `msp_new` (function, line 24) `msp_hub *msp_new(int audio);`
  - `msp_ref` (function, line 25) `msp_hub *msp_ref(msp_hub *h);`
  - `msp_stop` (function, line 29) `void msp_stop(msp_hub *h);`
  - `msp_unref` (function, line 31) `void msp_unref(msp_hub *h);`
  - `msp_request` (function, line 34) `void msp_request(msp_hub *h, const mw_req *q, mw_rep *rep);`
  - `msp_advance` (function, line 37) `int msp_advance(msp_hub *h);`
  - `msp_next_ms` (function, line 39) `int msp_next_ms(msp_hub *h);`
  - `msp_lock_frame` (function, line 43) `const uint8_t *msp_lock_frame(msp_hub *h, int node, int *w, int *h_px);`
  - `msp_unlock_frame` (function, line 44) `void msp_unlock_frame(msp_hub *h);`
  - `msp_video_size` (function, line 46) `int msp_video_size(msp_hub *h, int node, int *w, int *h_px);`
  - `msp_size_serial` (function, line 52) `unsigned msp_size_serial(msp_hub *h);`
  - `FREEDOM_MSE_PLAYER_H` (macro, line 2) `#define FREEDOM_MSE_PLAYER_H`
- Depends on: `include/mse_wire.h`
- Imported by: `gui/bui_window.h`, `src/mse_player.c`

## include/mse_store.h
- Doc: mst_remove: Copies a media segment in.
- Layer: data_access
- Language: h
- Symbols:
  - `mst_init` (struct, line 25)
  - `mst_seg` (struct, line 29)
  - `mst_store` (struct, line 37)
  - `mst_range` (struct, line 49)
  - `mst_status` (enum, line 45)
  - `end_us` (type_alias, line 28) `typedef struct mst_seg { int64_t start_us, end_us;`
  - `init` (type_alias, line 36) `typedef struct mst_store { mst_init init[MST_MAX_INITS];`
  - `end_us` (type_alias, line 48) `typedef struct mst_range { int64_t start_us, end_us;`
  - `mst_open` (function, line 51) `void mst_open(mst_store *s, size_t max_bytes);`
  - `mst_close` (function, line 52) `void mst_close(mst_store *s);`
  - `mst_remove` (function, line 63) `void mst_remove(mst_store *s, int64_t a_us, int64_t b_us);`
  - `mst_find` (function, line 67) `long mst_find(const mst_store *s, int64_t t_us);`
  - `mst_ranges` (function, line 69) `size_t mst_ranges(const mst_store *s, mst_range *out, size_t max);`
  - `FREEDOM_MSE_STORE_H` (macro, line 2) `#define FREEDOM_MSE_STORE_H`
  - `MST_MAX_SEGS` (macro, line 17) `#define MST_MAX_SEGS`
  - `MST_MAX_INITS` (macro, line 18) `#define MST_MAX_INITS`
  - `MST_MAX_INIT_BYTES` (macro, line 19) `#define MST_MAX_INIT_BYTES`
  - `MST_MAX_BYTES_VIDEO` (macro, line 20) `#define MST_MAX_BYTES_VIDEO`
  - `MST_MAX_BYTES_AUDIO` (macro, line 21) `#define MST_MAX_BYTES_AUDIO`
  - `MST_GAP_US` (macro, line 23) `#define MST_GAP_US`
  - `MST_NO_INIT` (macro, line 27) `#define MST_NO_INIT`
- Imported by: `fuzz/fuzz_fmp4.c`, `include/mse_wire.h`, `src/mse_store.c`, `tests/test_mse.c`

## include/mse_wire.h
- Doc: mw_req_ok: #define MW_F_SEEKING 8u typedef struct mw_rep { int32_t   status;             /* 0...
- Layer: utility
- Language: h
- Symbols:
  - `mw_req` (struct, line 47)
  - `mw_rep` (struct, line 60)
  - `mw_op` (enum, line 28)
  - `sb` (type_alias, line 46) `typedef struct mw_req { uint32_t op, player, sb;`
  - `status` (type_alias, line 59) `typedef struct mw_rep { int32_t status;`
  - `mw_req_ok` (function, line 72) `int mw_req_ok(const mw_req *q);`
  - `mw_write_req` (function, line 74) `int mw_write_req(mw_io w, void *ctx, const mw_req *q);`
  - `mw_read_req` (function, line 75) `int mw_read_req(mw_io r, void *ctx, mw_req *q);`
  - `mw_write_rep` (function, line 76) `int mw_write_rep(mw_io w, void *ctx, const mw_rep *p);`
  - `mw_read_rep` (function, line 77) `int mw_read_rep(mw_io r, void *ctx, mw_rep *p);`
  - `FREEDOM_MSE_WIRE_H` (macro, line 2) `#define FREEDOM_MSE_WIRE_H`
  - `MW_MAX_PLAYERS` (macro, line 18) `#define MW_MAX_PLAYERS`
  - `MW_MAX_SB` (macro, line 19) `#define MW_MAX_SB`
  - `MW_MAX_RANGES` (macro, line 20) `#define MW_MAX_RANGES`
  - `MW_MAX_PAYLOAD` (macro, line 21) `#define MW_MAX_PAYLOAD`
  - `MW_MAX_FILE` (macro, line 22) `#define MW_MAX_FILE`
  - `MW_MAX_PCM` (macro, line 23) `#define MW_MAX_PCM`
  - `MW_MAX_TIME_US` (macro, line 24) `#define MW_MAX_TIME_US`
  - `MW_RATE_ONE` (macro, line 25) `#define MW_RATE_ONE`
  - `MW_MAX_RATE` (macro, line 26) `#define MW_MAX_RATE`
  - `MW_F_PLAYING` (macro, line 55) `#define MW_F_PLAYING`
  - `MW_F_WAITING` (macro, line 56) `#define MW_F_WAITING`
  - `MW_F_ENDED` (macro, line 57) `#define MW_F_ENDED`
  - `MW_F_SEEKING` (macro, line 58) `#define MW_F_SEEKING`
- Depends on: `include/mse_store.h`
- Imported by: `fuzz/fuzz_mse_wire.c`, `include/js_mse.h`, `include/mse_player.h`, `include/tab.h`, `src/mse_wire.c`, `tests/test_mse.c`

## include/msg_port.h
- Doc: mp_transfer: End `side` of channel gid moves from window `from` to window `to` (registers a new...
- Layer: utility
- Language: h
- Symbols:
  - `mp_chan` (struct, line 21)
  - `mp_table` (struct, line 26)
  - `mp_ref` (struct, line 28)
  - `gid` (type_alias, line 20) `typedef struct mp_chan { uint64_t gid;`
  - `c` (type_alias, line 25) `typedef struct mp_table { mp_chan c[MP_MAX_CHANNELS];`
  - `gid` (type_alias, line 27) `typedef struct mp_ref { uint64_t gid;`
  - `mp_init` (function, line 30) `void mp_init(mp_table *t);`
  - `mp_transfer` (function, line 34) `int mp_transfer(mp_table *t, uint32_t from, uint32_t to, uint64_t gid, int side);`
  - `mp_route` (function, line 37) `int mp_route(const mp_table *t, uint32_t from, uint64_t gid, int side, uint32_t *dest);`
  - `mp_close` (function, line 40) `void mp_close(mp_table *t, uint32_t from, uint64_t gid, int side);`
  - `mp_gone` (function, line 43) `void mp_gone(mp_table *t, uint32_t uid);`
  - `mp_parse` (function, line 48) `int mp_parse(const char *s, size_t n, mp_ref *out, size_t cap);`
  - `FREEDOM_MSG_PORT_H` (macro, line 2) `#define FREEDOM_MSG_PORT_H`
  - `MP_MAX_CHANNELS` (macro, line 17) `#define MP_MAX_CHANNELS`
  - `MP_MAX_PER_MSG` (macro, line 18) `#define MP_MAX_PER_MSG`
  - `MP_GID_MAX` (macro, line 19) `#define MP_GID_MAX`
- Imported by: `fuzz/fuzz_msg_port.c`, `gui/bui_window.h`, `src/msg_port.c`, `tests/test_frame_host.c`, `tests/test_msg_port.c`

## include/nav_token.h
- Doc: nt_set_progress: How far the navigation is (spec/load_status.md): written by its threads, read...
- Layer: utility
- Language: h
- Symbols:
  - `nt_route_kind` (enum, line 18)
  - `nt_token` (type_alias, line 15) `typedef struct nt_token nt_token;`
  - `nt_new` (function, line 20) `nt_token *nt_new(void);`
  - `nt_ref` (function, line 21) `nt_token *nt_ref(nt_token *t);`
  - `nt_unref` (function, line 22) `void nt_unref(nt_token **t);`
  - `nt_cancel` (function, line 23) `void nt_cancel(nt_token *t);`
  - `nt_cancelled` (function, line 24) `int nt_cancelled(const nt_token *t);`
  - `nt_set_foreground` (function, line 25) `void nt_set_foreground(nt_token *t, int on);`
  - `nt_foreground` (function, line 26) `int nt_foreground(const nt_token *t);`
  - `nt_id` (function, line 27) `uint64_t nt_id(const nt_token *t);`
  - `nt_set_progress` (function, line 31) `void nt_set_progress(nt_token *t, int phase, int64_t now, int64_t total);`
  - `nt_progress` (function, line 32) `int nt_progress(const nt_token *t, int64_t *now, int64_t *total);`
  - `FREEDOM_NAV_TOKEN_H` (macro, line 2) `#define FREEDOM_NAV_TOKEN_H`
- Imported by: `fuzz/fuzz_nav_token.c`, `gui/bui_window.h`, `src/nav_token.c`, `tests/test_nav_token.c`

## include/net_guard.h
- Doc: ng_request: #ifndef __STDC_VERSION__ #error "net_guard requires C11" #endif #ifdef __cplusplus...
- Layer: utility
- Language: h
- Symbols:
  - `ng_request` (struct, line 26)
  - `ng_verdict` (enum, line 20)
  - `ng_addr_is_private` (function, line 38) `int ng_addr_is_private(int family, const unsigned char *addr, size_t len);`
  - `ng_text_is_private` (function, line 42) `int ng_text_is_private(const char *ip_text);`
  - `ng_host_is_ip` (function, line 46) `int ng_host_is_ip(const char *host);`
  - `ng_host_is_local` (function, line 50) `int ng_host_is_local(const char *host);`
  - `FREEDOM_NET_GUARD_H` (macro, line 9) `#define FREEDOM_NET_GUARD_H`
  - `NG_FAMILY_V4` (macro, line 22) `#define NG_FAMILY_V4`
  - `NG_FAMILY_V6` (macro, line 23) `#define NG_FAMILY_V6`
- Imported by: `fuzz/fuzz_net_guard.c`, `src/net_guard.c`, `src/secure_fetch.c`, `tests/test_net_guard.c`

## include/net_realm.h
- Doc: nr_realm_allows_http: 1 iff plain http:// is acceptable for this realm.
- Layer: utility
- Language: h
- Symbols:
  - `nr_config` (struct, line 42)
  - `nr_realm` (enum, line 29)
  - `nr_route` (enum, line 35)
  - `tor_enabled` (type_alias, line 41) `typedef struct nr_config { int tor_enabled;`
  - `NR_ROUTE_BLOCKED` (function, line 57) `* NR_ROUTE_BLOCKED (fail closed: never route what cannot be classified). A realm * whose proxy is not enabled =>...`
  - `address` (function, line 62) `* and encrypts by its address (the I2P destination / onion key), so http over it is * not a downgrade. Currently...`
  - `nr_realm_allows_http` (function, line 66) `int nr_realm_allows_http(nr_realm r);`
  - `nr_realm_name` (function, line 69) `const char *nr_realm_name(nr_realm r);`
  - `nr_route_name` (function, line 70) `const char *nr_route_name(nr_route r);`
  - `FREEDOM_NET_REALM_H` (macro, line 2) `#define FREEDOM_NET_REALM_H`
- Imported by: `gui/bui_window.h`, `src/freedom.c`, `src/net_realm.c`, `tests/test_net_realm.c`

## include/os_sandbox.h
- Doc: os_violation: See spec/os_sandbox.md for the full contract.  typedef enum os_status { OS_OK = 0...
- Layer: utility
- Language: h
- Symbols:
  - `os_fs_rule` (struct, line 131)
  - `os_status` (enum, line 21)
  - `os_violation` (enum, line 31)
  - `os_fs_access` (enum, line 125)
  - `flags` (function, line 40) `* permission also depends on the protection flags (see os_prot_allowed / W^X). */ int os_policy_allows(long syscall_nr);`
  - `os_policy_size` (function, line 44) `size_t os_policy_size(void);`
  - `os_prot_allowed` (function, line 53) `int os_prot_allowed(long syscall_nr, unsigned long prot);`
  - `denied` (function, line 60) `* request PROT_EXEC are denied (see os_prot_allowed). * Returns OS_ERR_UNSUPPORTED on platforms without seccomp-bpf...`
  - `os_decoder_soft_denies` (function, line 69) `int os_decoder_soft_denies(long syscall_nr);`
  - `os_helper_denies` (function, line 92) `int os_helper_denies(long syscall_nr);`
  - `namespace` (function, line 98) `* namespace (the unprivileged enabler), network (the worker never needs the * network -- the parent fetches and...`
  - `os_namespace_flags` (function, line 104) `int os_namespace_flags(void);`
  - `os_landlock_abi` (function, line 137) `int os_landlock_abi(void);`
  - `rights` (function, line 142) `* rights (read/write/execute/truncate/ioctl on a device). Irreversible. Must be called BEFORE os_harden * (it uses...`
  - `os_cmdline_is_helper` (function, line 152) `int os_cmdline_is_helper(const char *cmdline, size_t n);`
  - `os_is_helper_image` (function, line 156) `int os_is_helper_image(void);`
  - `FREEDOM_OS_SANDBOX_H` (macro, line 2) `#define FREEDOM_OS_SANDBOX_H`
- Imported by: `src/gpu_proc.c`, `src/media_decoder.c`, `src/os_sandbox.c`, `src/renderer.c`, `src/tab_internal.h`, `tests/test_os_sandbox.c`


Next: [KB_include_p9.md](KB_include_p9.md)
