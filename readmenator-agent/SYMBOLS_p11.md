# Symbols (page 11 of 42)
Previous: [SYMBOLS_p10.md](SYMBOLS_p10.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `fb_buffer` | struct | `include/frame_host.h:173` | `` |
| `fh_apply_top` | function | `include/frame_host.h:86` | `void fh_apply_top(fh_host *h, const tab_page *page);` |
| `fh_console` | function | `include/frame_host.h:174` | `const struct fb_buffer *fh_console(const fh_host *h);` |
| `fh_count` | function | `include/frame_host.h:98` | `int fh_count(const fh_host *h);` |
| `fh_engine_at` | function | `include/frame_host.h:78` | `void *fh_engine_at(const fh_host *h, int i);` |
| `fh_frame_csp` | function | `include/frame_host.h:113` | `const char *fh_frame_csp(const fh_host *h, const char *url);` |
| `fh_frame_engine` | function | `include/frame_host.h:77` | `void *fh_frame_engine(const fh_host *h, const char *url);` |
| `fh_frame_uid` | function | `include/frame_host.h:127` | `uint32_t fh_frame_uid(const fh_host *h, const char *url);` |
| `fh_frame_video` | function | `include/frame_host.h:111` | `const char *fh_frame_video(const fh_host *h, const char *url);` |
| `fh_frame_view` | function | `include/frame_host.h:108` | `const pv_view *fh_frame_view(const fh_host *h, const char *url, tab **t_out);` |
| `fh_free` | function | `include/frame_host.h:82` | `void fh_free(fh_host *h);` |
| `fh_generation` | function | `include/frame_host.h:168` | `unsigned fh_generation(const fh_host *h);` |
| `fh_host` | type_alias | `include/frame_host.h:22` | `typedef struct fh_host fh_host;` |
| `fh_name_url` | function | `include/frame_host.h:66` | `const char *fh_name_url(const char *name);` |
| `fh_new` | function | `include/frame_host.h:31` | `fh_host *fh_new(const char *top_url, tab_fetch_fn fetch, void *fetch_ctx, fh_top_msg_fn top_msg, void *top_ctx);` |
| `fh_set_async` | function | `include/frame_host.h:37` | `void fh_set_async(fh_host *h, int on);` |
| `fh_set_cookie_jar` | function | `include/frame_host.h:43` | `void fh_set_cookie_jar(fh_host *h, tab_cookie_fn fn);` |
| `fh_set_extensions` | function | `include/frame_host.h:60` | `void fh_set_extensions(fh_host *h, const struct wxs_store *s);` |
| `fh_set_geometry` | function | `include/frame_host.h:95` | `int fh_set_geometry(fh_host *h, const char *url, const jg_table *g);` |
| `fh_set_layout` | function | `include/frame_host.h:54` | `void fh_set_layout(fh_host *h, fh_layout_fn fn, void *ctx);` |
| `fh_set_media_decoder` | function | `include/frame_host.h:55` | `void fh_set_media_decoder(fh_host *h, tab_media_fn fn, tab_pcm_fn pcm);` |
| `fh_set_media_engine` | function | `include/frame_host.h:73` | `void fh_set_media_engine(fh_host *h, fh_engine_open open, fh_engine_close close);` |
| `fh_set_policy` | function | `include/frame_host.h:40` | `int fh_set_policy(fh_host *h, const char *csp, int rpolicy);` |
| `fh_set_port_hook` | function | `include/frame_host.h:165` | `void fh_set_port_hook(fh_host *h, fh_port_fn fn, void *ctx, uint32_t top_uid);` |
| `fh_set_text` | function | `include/frame_host.h:48` | `void fh_set_text(fh_host *h, tab_text_fn fn);` |
| `fh_set_window_hooks` | function | `include/frame_host.h:124` | `void fh_set_window_hooks(fh_host *h, fh_uid_fn uid, fh_win_fn sink, void *ctx);` |
| `fh_tick` | function | `include/frame_host.h:90` | `int fh_tick(fh_host *h, int elapsed_ms);` |
| `fh_window_busy` | function | `include/frame_host.h:156` | `int fh_window_busy(fh_host *h, uint32_t uid);` |
| `fh_window_click` | function | `include/frame_host.h:136` | `int fh_window_click(fh_host *h, uint32_t uid, dom_node_id node);` |
| `fh_window_click_at` | function | `include/frame_host.h:138` | `int fh_window_click_at(fh_host *h, uint32_t uid, dom_node_id node, int client_x, int client_y);` |
| `fh_window_event` | function | `include/frame_host.h:153` | `int fh_window_event(fh_host *h, uint32_t uid, int kind, int id, const char *data, size_t len);` |
| `fh_window_key` | function | `include/frame_host.h:149` | `int fh_window_key(fh_host *h, uint32_t uid, const char *key, int key_code, const char *text);` |
| `fh_window_mouse` | function | `include/frame_host.h:143` | `int fh_window_mouse(fh_host *h, uint32_t uid, dom_node_id node, const char *types, int client_x, int client_y, int...` |
| `fh_window_tab` | function | `include/frame_host.h:133` | `tab *fh_window_tab(const fh_host *h, uint32_t uid);` |
| `fh_window_uids` | function | `include/frame_host.h:102` | `size_t fh_window_uids(const fh_host *h, uint32_t *out, size_t cap);` |
| `fh_window_url` | function | `include/frame_host.h:130` | `const char *fh_window_url(const fh_host *h, uint32_t uid);` |
| `it` | function | `include/frame_host.h:105` | `* confined worker last built it (NULL when no live frame has that URL);` |
| `written` | function | `include/frame_host.h:160` | `* Returns the length written (0 = none). Without a hook every transferred port is dropped. */ typedef size_t...` |
| `wxs_store` | struct | `include/frame_host.h:59` | `` |
| `FREEDOM_FRAME_POLICY_H` | macro | `include/frame_policy.h:2` | `#define FREEDOM_FRAME_POLICY_H` |
| `frp_embed_ok` | function | `include/frame_policy.h:22` | `int frp_embed_ok(const char *hdrs, const char *csp, const char *self, const char *const *ancestors, size_t n);` |
| `frp_sandbox` | function | `include/frame_policy.h:25` | `unsigned frp_sandbox(const char *tokens, size_t n);` |
| `frp_sandbox_csp` | function | `include/frame_policy.h:28` | `unsigned frp_sandbox_csp(const char *csp);` |
| `FB_MAX_ENTRIES` | macro | `include/freebug.h:56` | `#define FB_MAX_ENTRIES` |
| `FB_MAX_ENTRY_BYTES` | macro | `include/freebug.h:57` | `#define FB_MAX_ENTRY_BYTES` |
| `FB_MAX_FILE_BYTES` | macro | `include/freebug.h:62` | `#define FB_MAX_FILE_BYTES` |
| `FB_MAX_TOTAL_BYTES` | macro | `include/freebug.h:58` | `#define FB_MAX_TOTAL_BYTES` |
| `FREEDOM_FREEBUG_H` | macro | `include/freebug.h:2` | `#define FREEDOM_FREEBUG_H` |
| `copied` | function | `include/freebug.h:75` | `* copied (truncated to FB_MAX_FILE_BYTES);` |
| `fb_buffer` | struct | `include/freebug.h:46` | `` |
| `fb_buffer_at` | function | `include/freebug.h:92` | `const fb_entry *fb_buffer_at(const fb_buffer *b, size_t i);` |
| `fb_buffer_count` | function | `include/freebug.h:89` | `size_t fb_buffer_count(const fb_buffer *b);` |
| `fb_buffer_free` | function | `include/freebug.h:86` | `void fb_buffer_free(fb_buffer *b);` |
| `fb_buffer_init` | function | `include/freebug.h:65` | `void fb_buffer_init(fb_buffer *b);` |
| `fb_buffer_push_loc` | function | `include/freebug.h:78` | `int fb_buffer_push_loc(fb_buffer *b, int level, const char *text, size_t len, const char *file, int line, int col);` |
| `fb_buffer_reset` | function | `include/freebug.h:83` | `void fb_buffer_reset(fb_buffer *b);` |
| `fb_entry` | struct | `include/freebug.h:36` | `` |
| `fb_level` | enum | `include/freebug.h:24` | `` |
| `fb_level_name` | function | `include/freebug.h:96` | `const char *fb_level_name(int level);` |
| `level` | type_alias | `include/freebug.h:36` | `typedef struct fb_entry { int level;` |
| `truncated` | function | `include/freebug.h:69` | `* A message longer than FB_MAX_ENTRY_BYTES is stored truncated (not dropped). A * dropped push raises b->overflow...` |
| `FREEDOM_BUILD_H` | macro | `include/freedom_build.h:3` | `#define FREEDOM_BUILD_H` |
| `freedom_build` | variable | `include/freedom_build.h:8` | `extern const char freedom_build[];` |
| `FC_ANCHOR_HOLD_MS` | macro | `include/freedom_config.h:56` | `#define FC_ANCHOR_HOLD_MS` |
| `FC_BLUR_CACHE_BYTES` | macro | `include/freedom_config.h:152` | `#define FC_BLUR_CACHE_BYTES` |
| `FC_BLUR_CACHE_ENTRIES` | macro | `include/freedom_config.h:153` | `#define FC_BLUR_CACHE_ENTRIES` |
| `FC_CANVAS_MAX_LIVE` | macro | `include/freedom_config.h:198` | `#define FC_CANVAS_MAX_LIVE` |
| `FC_CANVAS_MAX_PIXELS` | macro | `include/freedom_config.h:196` | `#define FC_CANVAS_MAX_PIXELS` |
| `FC_CANVAS_TOTAL_BYTES` | macro | `include/freedom_config.h:197` | `#define FC_CANVAS_TOTAL_BYTES` |
| `FC_CANVAS_VIEW_BYTES` | macro | `include/freedom_config.h:201` | `#define FC_CANVAS_VIEW_BYTES` |
| `FC_CLIPBOARD_MAX` | macro | `include/freedom_config.h:204` | `#define FC_CLIPBOARD_MAX` |
| `FC_EXT_POPUP_MAX_H` | macro | `include/freedom_config.h:218` | `#define FC_EXT_POPUP_MAX_H` |
| `FC_EXT_POPUP_MIN_H` | macro | `include/freedom_config.h:217` | `#define FC_EXT_POPUP_MIN_H` |
| `FC_EXT_POPUP_MIN_W` | macro | `include/freedom_config.h:219` | `#define FC_EXT_POPUP_MIN_W` |
| `FC_EXT_POPUP_W` | macro | `include/freedom_config.h:216` | `#define FC_EXT_POPUP_W` |
| `FC_EXT_STORAGE_SAVE_MS` | macro | `include/freedom_config.h:209` | `#define FC_EXT_STORAGE_SAVE_MS` |
| `FC_FLEX_MEASURE_W` | macro | `include/freedom_config.h:94` | `#define FC_FLEX_MEASURE_W` |
| `FC_FLEX_MIN_MEASURE_W` | macro | `include/freedom_config.h:100` | `#define FC_FLEX_MIN_MEASURE_W` |
| `FC_FONT_CHAIN_MAX` | macro | `include/freedom_config.h:105` | `#define FC_FONT_CHAIN_MAX` |
| `FC_FONT_FALLBACK_PX` | macro | `include/freedom_config.h:115` | `#define FC_FONT_FALLBACK_PX` |
| `FC_FRAME_IMG_MEMO_BYTES` | macro | `include/freedom_config.h:205` | `#define FC_FRAME_IMG_MEMO_BYTES` |
| `FC_FRAME_IMG_MEMO_ENTRIES` | macro | `include/freedom_config.h:202` | `#define FC_FRAME_IMG_MEMO_ENTRIES` |
| `FC_GUI_STALL_LOG_MS` | macro | `include/freedom_config.h:37` | `#define FC_GUI_STALL_LOG_MS` |
| `FC_HEADLESS_VIEW_H` | macro | `include/freedom_config.h:63` | `#define FC_HEADLESS_VIEW_H` |
| `FC_HOVER_VIEW_MS` | macro | `include/freedom_config.h:175` | `#define FC_HOVER_VIEW_MS` |
| `FC_IMAGE_PNG_MAX` | macro | `include/freedom_config.h:203` | `#define FC_IMAGE_PNG_MAX` |
| `FC_IMG_THREADS` | macro | `include/freedom_config.h:39` | `#define FC_IMG_THREADS` |
| `FC_JS_FRAGMENT_DEPTH` | macro | `include/freedom_config.h:59` | `#define FC_JS_FRAGMENT_DEPTH` |
| `FC_JS_IMAGE_BYTES` | macro | `include/freedom_config.h:206` | `#define FC_JS_IMAGE_BYTES` |
| `FC_KEY_RESPONSE_MS` | macro | `include/freedom_config.h:42` | `#define FC_KEY_RESPONSE_MS` |
| `FC_LAYOUT_SPACING` | macro | `include/freedom_config.h:50` | `#define FC_LAYOUT_SPACING` |
| `FC_LAYOUT_WAIT_MS` | macro | `include/freedom_config.h:49` | `#define FC_LAYOUT_WAIT_MS` |
| `FC_LAZY_IMAGE_MARGIN_PX` | macro | `include/freedom_config.h:156` | `#define FC_LAZY_IMAGE_MARGIN_PX` |
| `FC_LINKS_MAX` | macro | `include/freedom_config.h:199` | `#define FC_LINKS_MAX` |
| `FC_LINK_HREF_MAX` | macro | `include/freedom_config.h:200` | `#define FC_LINK_HREF_MAX` |
| `FC_MASK_CACHE_BYTES` | macro | `include/freedom_config.h:144` | `#define FC_MASK_CACHE_BYTES` |
| `FC_MASK_CACHE_ENTRIES` | macro | `include/freedom_config.h:145` | `#define FC_MASK_CACHE_ENTRIES` |
| `FC_MAX_AUTHOR_CSS_BYTES` | macro | `include/freedom_config.h:127` | `#define FC_MAX_AUTHOR_CSS_BYTES` |
| `FC_MAX_BOXES` | macro | `include/freedom_config.h:110` | `#define FC_MAX_BOXES` |
| `FC_MONO_DEFAULT_PX` | macro | `include/freedom_config.h:26` | `#define FC_MONO_DEFAULT_PX` |
| `FC_MOTION_GEOM_MS` | macro | `include/freedom_config.h:34` | `#define FC_MOTION_GEOM_MS` |
| `FC_NET_LOAD_SETTLE_MS` | macro | `include/freedom_config.h:169` | `#define FC_NET_LOAD_SETTLE_MS` |
| `FC_NET_POLL_MS` | macro | `include/freedom_config.h:170` | `#define FC_NET_POLL_MS` |
| `FC_NET_TICK_SETTLE_MS` | macro | `include/freedom_config.h:173` | `#define FC_NET_TICK_SETTLE_MS` |
| `FC_PNG_MARGIN` | macro | `include/freedom_config.h:83` | `#define FC_PNG_MARGIN` |
| `FC_PNG_MAX_H` | macro | `include/freedom_config.h:88` | `#define FC_PNG_MAX_H` |
| `FC_PNG_PAGE_W` | macro | `include/freedom_config.h:20` | `#define FC_PNG_PAGE_W` |
| `FC_PREVIEW_HOLD_MS` | macro | `include/freedom_config.h:46` | `#define FC_PREVIEW_HOLD_MS` |
| `FC_PREVIEW_SCRIPT_BYTES` | macro | `include/freedom_config.h:45` | `#define FC_PREVIEW_SCRIPT_BYTES` |
| `FC_SCALED_MAX_PIXELS` | macro | `include/freedom_config.h:149` | `#define FC_SCALED_MAX_PIXELS` |
| `FC_SHC_MAX_QUERIES` | macro | `include/freedom_config.h:139` | `#define FC_SHC_MAX_QUERIES` |
| `FC_SHC_MAX_TEXT_BYTES` | macro | `include/freedom_config.h:133` | `#define FC_SHC_MAX_TEXT_BYTES` |
| `FC_SMOOTH_SCROLL_ANCHOR_MS` | macro | `include/freedom_config.h:53` | `#define FC_SMOOTH_SCROLL_ANCHOR_MS` |
| `FC_SMOOTH_SCROLL_FRAME_MS` | macro | `include/freedom_config.h:32` | `#define FC_SMOOTH_SCROLL_FRAME_MS` |
| `FC_SMOOTH_SCROLL_MS` | macro | `include/freedom_config.h:31` | `#define FC_SMOOTH_SCROLL_MS` |
| `FC_TABLE_TRACK_MAX_PX` | macro | `include/freedom_config.h:179` | `#define FC_TABLE_TRACK_MAX_PX` |
| `FC_TAB_OP_NET_BUDGET_MS` | macro | `include/freedom_config.h:162` | `#define FC_TAB_OP_NET_BUDGET_MS` |
| `FC_TRUSTED_JS_BUDGET_MS` | macro | `include/freedom_config.h:69` | `#define FC_TRUSTED_JS_BUDGET_MS` |
| `FC_TRUSTED_JS_HEAP_BYTES` | macro | `include/freedom_config.h:192` | `#define FC_TRUSTED_JS_HEAP_BYTES` |
| `FC_TRUSTED_TASK_BUDGET_MS` | macro | `include/freedom_config.h:75` | `#define FC_TRUSTED_TASK_BUDGET_MS` |
| `FC_UI_FONT_SIZE` | macro | `include/freedom_config.h:119` | `#define FC_UI_FONT_SIZE` |
| `FC_WASM_HEAP_BYTES` | macro | `include/freedom_config.h:193` | `#define FC_WASM_HEAP_BYTES` |
| `FC_WASM_INSN_PER_CALL` | macro | `include/freedom_config.h:185` | `#define FC_WASM_INSN_PER_CALL` |
| `FC_WASM_MAX_IMPORTS` | macro | `include/freedom_config.h:186` | `#define FC_WASM_MAX_IMPORTS` |
| `FC_WASM_MAX_MODULE_BYTES` | macro | `include/freedom_config.h:182` | `#define FC_WASM_MAX_MODULE_BYTES` |
| `FC_WASM_MAX_PAGES` | macro | `include/freedom_config.h:183` | `#define FC_WASM_MAX_PAGES` |
| `FC_WASM_STACK_BYTES` | macro | `include/freedom_config.h:184` | `#define FC_WASM_STACK_BYTES` |
| `FC_WEBEXT_TASK_BUDGET_MS` | macro | `include/freedom_config.h:79` | `#define FC_WEBEXT_TASK_BUDGET_MS` |
| `FC_WEBREQUEST_LATE_MS` | macro | `include/freedom_config.h:213` | `#define FC_WEBREQUEST_LATE_MS` |
| `FC_WEBREQUEST_TIMEOUT_MS` | macro | `include/freedom_config.h:212` | `#define FC_WEBREQUEST_TIMEOUT_MS` |
| `FC_WEBREQUEST_WINDOW_MS` | macro | `include/freedom_config.h:214` | `#define FC_WEBREQUEST_WINDOW_MS` |
| `FC_WORKER_DATA_BYTES` | macro | `include/freedom_config.h:189` | `#define FC_WORKER_DATA_BYTES` |
| `FREEDOM_CONFIG_H` | macro | `include/freedom_config.h:14` | `#define FREEDOM_CONFIG_H` |
| `FREEDOM_GL_WIRE_H` | macro | `include/gl_wire.h:2` | `#define FREEDOM_GL_WIRE_H` |
| `GLW_FLAG_ALPHA` | macro | `include/gl_wire.h:195` | `#define GLW_FLAG_ALPHA` |
| `GLW_FLAG_DEPTH` | macro | `include/gl_wire.h:196` | `#define GLW_FLAG_DEPTH` |
| `GLW_FLAG_STENCIL` | macro | `include/gl_wire.h:197` | `#define GLW_FLAG_STENCIL` |
| `GLW_FLAG_WEBGL2` | macro | `include/gl_wire.h:194` | `#define GLW_FLAG_WEBGL2` |
| `GLW_HDR_BYTES` | macro | `include/gl_wire.h:193` | `#define GLW_HDR_BYTES` |
| `GLW_MAX_ARGS` | macro | `include/gl_wire.h:20` | `#define GLW_MAX_ARGS` |
| `GLW_MAX_ATTRIBS` | macro | `include/gl_wire.h:26` | `#define GLW_MAX_ATTRIBS` |
| `GLW_MAX_BINDINGS` | macro | `include/gl_wire.h:33` | `#define GLW_MAX_BINDINGS` |
| `GLW_MAX_BUFFER` | macro | `include/gl_wire.h:25` | `#define GLW_MAX_BUFFER` |
| `GLW_MAX_CONTEXTS` | macro | `include/gl_wire.h:198` | `#define GLW_MAX_CONTEXTS` |
| `GLW_MAX_DEPTH` | macro | `include/gl_wire.h:29` | `#define GLW_MAX_DEPTH` |
| `GLW_MAX_DIM` | macro | `include/gl_wire.h:22` | `#define GLW_MAX_DIM` |
| `GLW_MAX_DRAW` | macro | `include/gl_wire.h:35` | `#define GLW_MAX_DRAW` |
| `GLW_MAX_LEVELS` | macro | `include/gl_wire.h:31` | `#define GLW_MAX_LEVELS` |
| `GLW_MAX_NAME` | macro | `include/gl_wire.h:24` | `#define GLW_MAX_NAME` |
| `GLW_MAX_OBJECTS` | macro | `include/gl_wire.h:21` | `#define GLW_MAX_OBJECTS` |
| `GLW_MAX_REPLY` | macro | `include/gl_wire.h:36` | `#define GLW_MAX_REPLY` |
| `GLW_MAX_SAMPLES` | macro | `include/gl_wire.h:32` | `#define GLW_MAX_SAMPLES` |
| `GLW_MAX_SHADER` | macro | `include/gl_wire.h:23` | `#define GLW_MAX_SHADER` |
| `GLW_MAX_STREAM` | macro | `include/gl_wire.h:19` | `#define GLW_MAX_STREAM` |
| `GLW_MAX_TEXELS` | macro | `include/gl_wire.h:30` | `#define GLW_MAX_TEXELS` |
| `GLW_MAX_UNIFORM` | macro | `include/gl_wire.h:28` | `#define GLW_MAX_UNIFORM` |
| `GLW_MAX_UNITS` | macro | `include/gl_wire.h:27` | `#define GLW_MAX_UNITS` |
| `GLW_MAX_VARYINGS` | macro | `include/gl_wire.h:34` | `#define GLW_MAX_VARYINGS` |
| `flags` | type_alias | `include/gl_wire.h:199` | `typedef struct glw_hdr { uint32_t ctx, w, h, flags;` |
| `glw_cmd` | struct | `include/gl_wire.h:184` | `` |
| `glw_hdr` | struct | `include/gl_wire.h:200` | `` |
| `glw_image_bytes` | function | `include/gl_wire.h:222` | `size_t glw_image_bytes(uint32_t w, uint32_t h, uint32_t format, uint32_t type);` |
| `glw_is_query` | function | `include/gl_wire.h:234` | `int glw_is_query(uint16_t op);` |
| `glw_next` | function | `include/gl_wire.h:209` | `int glw_next(const uint8_t *buf, size_t len, size_t *pos, glw_cmd *out);` |
| `glw_op` | enum | `include/gl_wire.h:50` | `` |
| `glw_reply` | struct | `include/gl_wire.h:237` | `` |
| `glw_reply_next` | function | `include/gl_wire.h:238` | `int glw_reply_next(const uint8_t *buf, size_t len, size_t *pos, glw_reply *out);` |
| `glw_sized_format` | function | `include/gl_wire.h:228` | `int glw_sized_format(uint32_t ifmt, uint32_t *format, uint32_t *type);` |
| `glw_status` | enum | `include/gl_wire.h:38` | `` |
| `glw_ukind` | enum | `include/gl_wire.h:175` | `` |
| `glw_uniform_comps` | function | `include/gl_wire.h:231` | `uint32_t glw_uniform_comps(uint32_t kind);` |
| `glw_volume_bytes` | function | `include/gl_wire.h:225` | `size_t glw_volume_bytes(uint32_t w, uint32_t h, uint32_t d, uint32_t format, uint32_t type);` |
| `glw_write_hdr` | function | `include/gl_wire.h:205` | `void glw_write_hdr(uint8_t out[GLW_HDR_BYTES], const glw_hdr *h);` |
| `op` | type_alias | `include/gl_wire.h:183` | `typedef struct glw_cmd { uint16_t op;` |
| `seq` | type_alias | `include/gl_wire.h:237` | `typedef struct glw_reply { uint32_t seq;` |
| `FREEDOM_GPU_PROC_H` | macro | `include/gpu_proc.h:2` | `#define FREEDOM_GPU_PROC_H` |
| `GPU_DEADLINE_MS` | macro | `include/gpu_proc.h:32` | `#define GPU_DEADLINE_MS` |
| `gpu_client` | type_alias | `include/gpu_proc.h:33` | `typedef struct gpu_client gpu_client;` |
| `gpu_client_free` | function | `include/gpu_proc.h:46` | `void gpu_client_free(gpu_client *g);` |
| `gpu_client_new` | function | `include/gpu_proc.h:38` | `gpu_client *gpu_client_new(const char *exe);` |
| `gpu_client_reset` | function | `include/gpu_proc.h:45` | `void gpu_client_reset(gpu_client *g);` |
| `gpu_exec` | type_alias | `include/gpu_proc.h:52` | `typedef struct gpu_exec gpu_exec;` |
| `gpu_exec_close` | function | `include/gpu_proc.h:58` | `void gpu_exec_close(gpu_exec *x);` |
| `gpu_exec_open` | function | `include/gpu_proc.h:54` | `gpu_exec *gpu_exec_open(void);` |
| `gpu_exec_run` | function | `include/gpu_proc.h:56` | `int gpu_exec_run(gpu_exec *x, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen, size_t *rcap);` |
| `gpu_proc_main` | function | `include/gpu_proc.h:49` | `void gpu_proc_main(int in_fd, int out_fd);` |
| `gpu_status` | enum | `include/gpu_proc.h:25` | `` |
| `FREEDOM_GRID_TRACKS_H` | macro | `include/grid_tracks.h:2` | `#define FREEDOM_GRID_TRACKS_H` |
| `gtk_columns` | function | `include/grid_tracks.h:39` | `double gtk_columns(gtk_mode mode, double avail, size_t ncols, double gap, const int *track, const int *minv, size_t...` |
| `gtk_item` | struct | `include/grid_tracks.h:24` | `` |
| `gtk_mode` | enum | `include/grid_tracks.h:18` | `` |
| `gtk_needs` | function | `include/grid_tracks.h:33` | `unsigned gtk_needs(gtk_mode mode, const int *track, const int *minv, size_t ntrack, size_t ncols, size_t col, size_t...` |
| `span` | type_alias | `include/grid_tracks.h:23` | `typedef struct gtk_item { size_t col, span;` |
| `FREEDOM_GROUP_INDEX_H` | macro | `include/group_index.h:2` | `#define FREEDOM_GROUP_INDEX_H` |
| `gi_build` | function | `include/group_index.h:20` | `size_t gi_build(const int *keys, size_t n, size_t nkeys, size_t *offs, size_t *items);` |
| `group_index` | function | `include/group_index.h:9` | `* group_index (gi_) -- stable group-by of n items by an integer key, in CSR form, so a * per-group pass visits only...` |
| `FREEDOM_HEADER_OPS_H` | macro | `include/header_ops.h:2` | `#define FREEDOM_HEADER_OPS_H` |
| `HO_BLOCK_MAX` | macro | `include/header_ops.h:17` | `#define HO_BLOCK_MAX` |
| `HO_NAME_MAX` | macro | `include/header_ops.h:18` | `#define HO_NAME_MAX` |
| `HO_VALUE_MAX` | macro | `include/header_ops.h:19` | `#define HO_VALUE_MAX` |
| `ho_add` | function | `include/header_ops.h:30` | `int ho_add(char *block, size_t cap, ho_side side, char op, const char *name, size_t name_len, const char *value...` |
| `ho_allowed` | function | `include/header_ops.h:26` | `int ho_allowed(ho_side side, char op, const char *name, size_t name_len);` |
| `ho_apply` | function | `include/header_ops.h:41` | `char *ho_apply(const char *lines, const char *block);` |
| `ho_cors_admits` | function | `include/header_ops.h:49` | `int ho_cors_admits(const char *lines, const char *origin);` |
| `ho_merge` | function | `include/header_ops.h:35` | `void ho_merge(char *dst, size_t cap, const char *src, int same_ext);` |
| `ho_next` | function | `include/header_ops.h:53` | `int ho_next(const char **p, ho_op *out);` |
| `ho_op` | struct | `include/header_ops.h:52` | `` |
| `ho_removes` | function | `include/header_ops.h:38` | `int ho_removes(const char *block, const char *name);` |
| `ho_value` | function | `include/header_ops.h:45` | `long ho_value(const char *lines, const char *name, char *out, size_t cap);` |
| `op` | type_alias | `include/header_ops.h:52` | `typedef struct ho_op { char op;` |
| `FREEDOM_HIT_STACK_H` | macro | `include/hit_stack.h:2` | `#define FREEDOM_HIT_STACK_H` |
| `HS_MAX_CHAIN` | macro | `include/hit_stack.h:19` | `#define HS_MAX_CHAIN` |
| `HS_MAX_ELEMS` | macro | `include/hit_stack.h:18` | `#define HS_MAX_ELEMS` |
| `hs_elem` | struct | `include/hit_stack.h:21` | `` |
| `hs_pick` | function | `include/hit_stack.h:45` | `size_t hs_pick(const hs_elem *e, size_t n, dom_node_id *out, size_t cap);` |
| `node` | type_alias | `include/hit_stack.h:20` | `typedef struct hs_elem { dom_node_id node;` |
| `together` | function | `include/hit_stack.h:40` | `* do not fit shrink together (5.5). */ int hs_holds(double w, double h, const double radius[4], double x, double y);` |
| `FREEDOM_HLS_H` | macro | `include/hls.h:2` | `#define FREEDOM_HLS_H` |
| `HLS_MAX_MIRRORS` | macro | `include/hls.h:83` | `#define HLS_MAX_MIRRORS` |
| `domain` | function | `include/hls.h:87` | `* domain (everything after the first label). Writes NUL-terminated into out and * returns the length, or 0 when...` |
| `hls_playlist` | struct | `include/hls.h:45` | `` |
| `hls_playlist_free` | function | `include/hls.h:74` | `void hls_playlist_free(hls_playlist *pl);` |
| `hls_segment` | struct | `include/hls.h:29` | `` |
| `hls_select_variant` | function | `include/hls.h:65` | `size_t hls_select_variant(const hls_playlist *pl, int max_w, int max_h);` |
| `hls_status` | enum | `include/hls.h:21` | `` |
| `hls_variant` | struct | `include/hls.h:36` | `` |
| `media` | function | `include/hls.h:77` | `* media (non-2xx status, HTML/text error body, empty). Recognises MPEG-TS (also * behind a fake image prefix, probed...` |
| `resolved` | function | `include/hls.h:68` | `* Writes the absolute URL into resolved (bounded by resolved_sz). Returns the * written length, or 0 on failure. */...` |
| `FREEDOM_HOST_CONF_H` | macro | `include/host_conf.h:2` | `#define FREEDOM_HOST_CONF_H` |
| `HCF_MAX_DIRS` | macro | `include/host_conf.h:15` | `#define HCF_MAX_DIRS` |
| `HCF_MAX_FILE_BYTES` | macro | `include/host_conf.h:18` | `#define HCF_MAX_FILE_BYTES` |
| `HCF_PATH_MAX` | macro | `include/host_conf.h:16` | `#define HCF_PATH_MAX` |
| `hcf_dirs` | struct | `include/host_conf.h:20` | `` |
| `hcf_load_allowlist` | function | `include/host_conf.h:46` | `hb_set *hcf_load_allowlist(const hcf_dirs *dirs, const char *fname);` |
| `hcf_load_filter` | function | `include/host_conf.h:42` | `hb_set *hcf_load_filter(const hcf_dirs *dirs);` |
| `hcf_search_dirs` | function | `include/host_conf.h:35` | `void hcf_search_dirs(const char *env, const char *home, const char *exe, hcf_dirs *out);` |
| `hcf_search_dirs_from_env` | function | `include/host_conf.h:38` | `void hcf_search_dirs_from_env(hcf_dirs *out);` |
| `hcf_shipped_dir` | function | `include/host_conf.h:29` | `int hcf_shipped_dir(const char *exe, char *out, size_t cap);` |
| `FREEDOM_HOSTBLOCK_H` | macro | `include/hostblock.h:2` | `#define FREEDOM_HOSTBLOCK_H` |
| `hb_count` | function | `include/hostblock.h:93` | `size_t hb_count(const hb_set *s, hb_list list);` |
| `hb_decision` | enum | `include/hostblock.h:37` | `` |
| `hb_each` | function | `include/hostblock.h:97` | `void hb_each(const hb_set *s, hb_list list, hb_visit fn, void *ctx);` |
| `hb_free` | function | `include/hostblock.h:52` | `void hb_free(hb_set *s);` |
| `hb_is_allowlisted` | function | `include/hostblock.h:76` | `int hb_is_allowlisted(const hb_set *s, const char *host);` |
| `hb_is_google` | function | `include/hostblock.h:89` | `int hb_is_google(const char *host);` |
| `hb_list` | enum | `include/hostblock.h:32` | `` |
| `hb_lists` | function | `include/hostblock.h:100` | `int hb_lists(const hb_set *s, hb_list list, const char *host);` |
| `hb_new` | function | `include/hostblock.h:49` | `hb_set *hb_new(void);` |
| `hb_refuse_google` | function | `include/hostblock.h:86` | `void hb_refuse_google(hb_set *s, int on);` |
| `hb_set` | type_alias | `include/hostblock.h:29` | `typedef struct hb_set hb_set;` |
| `hb_status` | enum | `include/hostblock.h:42` | `` |
| `walked` | function | `include/hostblock.h:66` | `* walked (the host, then without its first label, ...): any suffix on the allowlist * => HB_ALLOW (allow wins...` |
| `FREEDOM_HOSTEDIT_H` | macro | `include/hostedit.h:2` | `#define FREEDOM_HOSTEDIT_H` |
| `HE_MAX_HOST` | macro | `include/hostedit.h:32` | `#define HE_MAX_HOST` |
| `he_cdn_kind` | function | `include/hostedit.h:69` | `he_cdn_kind_t he_cdn_kind(const char *url);` |
| `he_cdn_kind_t` | enum | `include/hostedit.h:68` | `` |
| `he_edit` | enum | `include/hostedit.h:52` | `` |
| `he_status` | enum | `include/hostedit.h:24` | `` |
| `he_suggest` | function | `include/hostedit.h:62` | `int he_suggest(const char *text, const char *query, char results[][HE_MAX_HOST + 1], int max);` |
| `he_text_has_host` | function | `include/hostedit.h:46` | `int he_text_has_host(const char *text, const char *host);` |
| `FREEDOM_HTML_PARSE_H` | macro | `include/html_parse.h:2` | `#define FREEDOM_HTML_PARSE_H` |
| `HP_DEFAULT_MAX_BYTES` | macro | `include/html_parse.h:45` | `#define HP_DEFAULT_MAX_BYTES` |
| `HP_MAX_SCRIPTS` | macro | `include/html_parse.h:52` | `#define HP_MAX_SCRIPTS` |
| `HP_MAX_STYLESHEETS` | macro | `include/html_parse.h:131` | `#define HP_MAX_STYLESHEETS` |
| `NULL` | function | `include/html_parse.h:145` | `* NULL (with *out_count == 0) when there are none or on allocation failure. * Release with hp_free_stylesheets. */...` |
| `cfg` | function | `include/html_parse.h:61` | `* policy in cfg (cfg == NULL => secure defaults). No script is ever executed. * html == NULL or out == NULL =>...` |
| `dropped` | function | `include/html_parse.h:51` | `* dropped (not executed). */ #define HP_MAX_SCRIPTS ((size_t)4096) /* Returns a configuration with the secure...` |
| `hp_config` | struct | `include/html_parse.h:32` | `` |
| `hp_document` | type_alias | `include/html_parse.h:43` | `typedef struct hp_document hp_document;` |
| `hp_document_free` | function | `include/html_parse.h:156` | `void hp_document_free(hp_document *doc);` |
| `hp_document_root` | function | `include/html_parse.h:162` | `const void *hp_document_root(const hp_document *doc);` |
| `hp_element_count` | function | `include/html_parse.h:67` | `size_t hp_element_count(const hp_document *doc);` |
| `hp_event_handler_count` | function | `include/html_parse.h:69` | `size_t hp_event_handler_count(const hp_document *doc);` |
| `hp_extract_text` | function | `include/html_parse.h:73` | `char *hp_extract_text(const hp_document *doc, size_t *out_len);` |
| `hp_free` | function | `include/html_parse.h:153` | `void hp_free(char *buf);` |
| `hp_free_scripts` | function | `include/html_parse.h:123` | `void hp_free_scripts(hp_script *scripts, size_t count);` |
| `hp_free_stylesheets` | function | `include/html_parse.h:150` | `void hp_free_stylesheets(hp_stylesheet *sheets, size_t count);` |
| `hp_get_title` | function | `include/html_parse.h:74` | `char *hp_get_title(const hp_document *doc, size_t *out_len);` |
| `hp_line_of` | function | `include/html_parse.h:98` | `size_t hp_line_of(const char *html, size_t hlen, const char *needle, size_t nlen, size_t *from);` |
| `hp_meta_csp` | function | `include/html_parse.h:127` | `char *hp_meta_csp(const hp_document *doc, int *bad);` |
| `hp_script` | struct | `include/html_parse.h:80` | `` |
| `hp_script_count` | function | `include/html_parse.h:68` | `size_t hp_script_count(const hp_document *doc);` |
| `hp_status` | enum | `include/html_parse.h:22` | `` |
| `hp_stylesheet` | struct | `include/html_parse.h:135` | `` |
| `max_bytes` | type_alias | `include/html_parse.h:31` | `typedef struct hp_config { size_t max_bytes;` |
| `modules` | function | `include/html_parse.h:106` | `* ES modules (import/export cannot run as a classic script), and template blocks * (text/x-jquery-tmpl, text/html...` |
| `src` | function | `include/html_parse.h:102` | `* carry their raw src (a <script src> with an inline body lists ONLY the src -- * browser rule: when src is present...` |
| `FREEDOM_HTTP_CACHE_H` | macro | `include/http_cache.h:2` | `#define FREEDOM_HTTP_CACHE_H` |
| `HC_HEURISTIC_CAP` | macro | `include/http_cache.h:26` | `#define HC_HEURISTIC_CAP` |
| `HC_MAX_ENTRY` | macro | `include/http_cache.h:23` | `#define HC_MAX_ENTRY` |
| `HC_MAX_TOTAL` | macro | `include/http_cache.h:24` | `#define HC_MAX_TOTAL` |
| `HC_REDIRECT_TTL` | macro | `include/http_cache.h:25` | `#define HC_REDIRECT_TTL` |
| `HC_TYPE_MAX` | macro | `include/http_cache.h:22` | `#define HC_TYPE_MAX` |
| `HC_URL_MAX` | macro | `include/http_cache.h:21` | `#define HC_URL_MAX` |
| `HC_VAL_MAX` | macro | `include/http_cache.h:20` | `#define HC_VAL_MAX` |
| `by` | function | `include/http_cache.h:59` | `* something to reuse it by (validator, max-age or Expires). */ int hc_storable(long http_code, const hc_meta *m...` |
| `final_url` | type_alias | `include/http_cache.h:43` | `typedef struct hc_meta { char final_url[HC_URL_MAX];` |
| `hc_body_free` | function | `include/http_cache.h:82` | `void hc_body_free(uint8_t *body, size_t len);` |
| `hc_class` | enum | `include/http_cache.h:38` | `` |
| `hc_clear` | function | `include/http_cache.h:88` | `void hc_clear(hc_store *s);` |
| `hc_close` | function | `include/http_cache.h:72` | `void hc_close(hc_store *s);` |
| `hc_lifetime` | function | `include/http_cache.h:63` | `long hc_lifetime(const hc_meta *m);` |
| `hc_meta` | struct | `include/http_cache.h:44` | `` |
| `hc_parse_http_date` | function | `include/http_cache.h:56` | `time_t hc_parse_http_date(const char *s);` |
| `hc_status` | enum | `include/http_cache.h:28` | `` |
| `hc_store` | type_alias | `include/http_cache.h:66` | `typedef struct hc_store hc_store;` |
| `hc_suspend` | function | `include/http_cache.h:75` | `void hc_suspend(hc_store *s);` |
| `FREEDOM_IDENTITY_H` | macro | `include/identity.h:2` | `#define FREEDOM_IDENTITY_H` |
| `IDN_GEO_ACC_MAX` | macro | `include/identity.h:22` | `#define IDN_GEO_ACC_MAX` |
| `IDN_GEO_ACC_MIN` | macro | `include/identity.h:21` | `#define IDN_GEO_ACC_MIN` |
| `IDN_LANG_MAX` | macro | `include/identity.h:17` | `#define IDN_LANG_MAX` |
| `IDN_LANG_TAGS_MAX` | macro | `include/identity.h:18` | `#define IDN_LANG_TAGS_MAX` |
| `IDN_SERIAL_MAX` | macro | `include/identity.h:19` | `#define IDN_SERIAL_MAX` |
| `IDN_UA_MAX` | macro | `include/identity.h:16` | `#define IDN_UA_MAX` |
| `idn_accept_language` | function | `include/identity.h:62` | `size_t idn_accept_language(const idn_config *c, char *out, size_t cap);` |
| `idn_apply_query` | function | `include/identity.h:74` | `unsigned idn_apply_query(idn_config *c, const char *query);` |
| `idn_clear_geo` | function | `include/identity.h:58` | `void idn_clear_geo(idn_config *c);` |
| `idn_config` | struct | `include/identity.h:36` | `` |
| `idn_defaults` | function | `include/identity.h:49` | `void idn_defaults(idn_config *c);` |
| `idn_geo_mode` | enum | `include/identity.h:24` | `` |
| `idn_is_default` | function | `include/identity.h:52` | `int idn_is_default(const idn_config *c);` |
| `idn_parse` | function | `include/identity.h:71` | `void idn_parse(idn_config *c, const char *text);` |
| `idn_primary_language` | function | `include/identity.h:63` | `size_t idn_primary_language(const idn_config *c, char *out, size_t cap);` |
| `idn_serialize` | function | `include/identity.h:67` | `size_t idn_serialize(const idn_config *c, char *out, size_t cap);` |
| `idn_set_geo` | function | `include/identity.h:57` | `int idn_set_geo(idn_config *c, double lat, double lon, double accuracy_m);` |
| `idn_set_languages` | function | `include/identity.h:56` | `int idn_set_languages(idn_config *c, const char *list);` |
| `idn_set_user_agent` | function | `include/identity.h:55` | `int idn_set_user_agent(idn_config *c, const char *ua);` |
| `idn_user_agent` | function | `include/identity.h:61` | `const char *idn_user_agent(const idn_config *c);` |
| `user_agent` | type_alias | `include/identity.h:35` | `typedef struct idn_config { char user_agent[IDN_UA_MAX];` |
| `FREEDOM_IDLE_LOCK_H` | macro | `include/idle_lock.h:2` | `#define FREEDOM_IDLE_LOCK_H` |
| `ILK_DEFAULT_MIN` | macro | `include/idle_lock.h:9` | `#define ILK_DEFAULT_MIN` |
| `ilk_minutes` | function | `include/idle_lock.h:12` | `int ilk_minutes(long asked);` |
| `ilk_wait_ms` | function | `include/idle_lock.h:16` | `int ilk_wait_ms(uint64_t now, uint64_t used, int minutes);` |
| `FREEDOM_IMAGE_DECODE_H` | macro | `include/image_decode.h:2` | `#define FREEDOM_IMAGE_DECODE_H` |
| `IMG_MAX_DIM` | macro | `include/image_decode.h:72` | `#define IMG_MAX_DIM` |
| `IMG_MAX_PIXELS` | macro | `include/image_decode.h:73` | `#define IMG_MAX_PIXELS` |
| `IMG_MAX_SCALE` | macro | `include/image_decode.h:68` | `#define IMG_MAX_SCALE` |
| `decode` | function | `include/image_decode.h:99` | `* the declared dimensions BEFORE the full decode (anti-bomb), decodes to RGB and * expands to BGRA. Rejects non-JPEG...` |
| `guards` | function | `include/image_decode.h:25` | `* guards (in-memory source only, longjmp error manager so a bad stream never * calls exit(), dimension caps before...` |
| `img_dimensions_ok` | function | `include/image_decode.h:85` | `int img_dimensions_ok(uint32_t w, uint32_t h);` |
| `img_format` | enum | `include/image_decode.h:33` | `` |
| `img_format_name` | function | `include/image_decode.h:131` | `const char *img_format_name(img_format f);` |
| `img_pixels` | struct | `include/image_decode.h:56` | `` |
| `img_pixels_free` | function | `include/image_decode.h:128` | `void img_pixels_free(img_pixels *p);` |
| `img_status` | enum | `include/image_decode.h:41` | `` |
| `inputs` | function | `include/image_decode.h:88` | `* Degenerate inputs (<= 0) yield (0,0). Pure. */ void img_fit(uint32_t iw, uint32_t ih, double box_w, double box_h...` |
| `width` | type_alias | `include/image_decode.h:56` | `typedef struct img_pixels { uint32_t width;` |
| `FREEDOM_IMAGE_LOADER_H` | macro | `include/image_loader.h:6` | `#define FREEDOM_IMAGE_LOADER_H` |
| `IL_MAX_PENDING` | macro | `include/image_loader.h:17` | `#define IL_MAX_PENDING` |
| `il_close` | function | `include/image_loader.h:38` | `void il_close(il_loader *l);` |
| `il_loader` | type_alias | `include/image_loader.h:18` | `typedef struct il_loader il_loader;` |
| `il_new` | function | `include/image_loader.h:30` | `il_loader *il_new(tab_fetch_fn fetch, void *fetch_ctx, void (*free_ctx)(void *), int write_fd);` |
| `il_request` | function | `include/image_loader.h:34` | `int il_request(il_loader *l, const char *href, const char *data);` |
| `il_result` | struct | `include/image_loader.h:22` | `` |
| `il_result_free` | function | `include/image_loader.h:39` | `void il_result_free(il_result *r);` |
| `il_uid` | function | `include/image_loader.h:35` | `uint64_t il_uid(const il_loader *l);` |
| `uid` | type_alias | `include/image_loader.h:22` | `typedef struct il_result { uint64_t uid;` |
| `FREEDOM_IMG_MEMO_H` | macro | `include/img_memo.h:2` | `#define FREEDOM_IMG_MEMO_H` |
| `IMC_KEY_MAX` | macro | `include/img_memo.h:15` | `#define IMC_KEY_MAX` |
| `imc_bytes` | function | `include/img_memo.h:32` | `size_t imc_bytes(const imc_cache *c);` |
| `imc_cache` | type_alias | `include/img_memo.h:18` | `typedef struct imc_cache imc_cache;` |
| `imc_clear` | function | `include/img_memo.h:23` | `void imc_clear(imc_cache *c);` |
| `imc_count` | function | `include/img_memo.h:31` | `size_t imc_count(const imc_cache *c);` |
| `imc_free` | function | `include/img_memo.h:22` | `void imc_free(imc_cache *c);` |
| `imc_get` | function | `include/img_memo.h:26` | `void *imc_get(imc_cache *c, const char *key, int *w, int *h);` |
| `imc_new` | function | `include/img_memo.h:21` | `imc_cache *imc_new(size_t max_entries, size_t max_bytes, imc_free_fn free_fn);` |
| `imc_put` | function | `include/img_memo.h:29` | `int imc_put(imc_cache *c, const char *key, void *value, int w, int h, size_t bytes);` |
| `FREEDOM_IMPORT_MAP_H` | macro | `include/import_map.h:2` | `#define FREEDOM_IMPORT_MAP_H` |
| `IM_MAX_ENTRIES` | macro | `include/import_map.h:18` | `#define IM_MAX_ENTRIES` |
| `IM_MAX_SCOPES` | macro | `include/import_map.h:19` | `#define IM_MAX_SCOPES` |
| `IM_MAX_TEXT` | macro | `include/import_map.h:17` | `#define IM_MAX_TEXT` |
| `algorithm` | function | `include/import_map.h:13` | `* resolution algorithm (scopes, exact and prefix matches). URL resolution is the * caller's (the same resolver the...` |
| `im_count` | function | `include/import_map.h:37` | `size_t im_count(const im_map *m);` |
| `im_free` | function | `include/import_map.h:40` | `void im_free(im_map *m);` |
| `im_map` | type_alias | `include/import_map.h:23` | `typedef struct im_map im_map;` |
| `im_resolve` | function | `include/import_map.h:33` | `int im_resolve(const im_map *m, const char *base, const char *specifier, im_url_fn resolve, void *ctx, char *out...` |
| `map` | function | `include/import_map.h:28` | `* map (fail closed = no mapping). NULL only on OOM. */ im_map *im_parse(const char *json, size_t len, const char...` |
| `FREEDOM_INNER_SCROLL_H` | macro | `include/inner_scroll.h:2` | `#define FREEDOM_INNER_SCROLL_H` |
| `ISC_MAX` | macro | `include/inner_scroll.h:19` | `#define ISC_MAX` |
| `ISC_THUMB_MIN` | macro | `include/inner_scroll.h:20` | `#define ISC_THUMB_MIN` |
| `e` | type_alias | `include/inner_scroll.h:23` | `typedef struct isc_table { isc_entry e[ISC_MAX];` |
| `isc_can_move` | function | `include/inner_scroll.h:38` | `int isc_can_move(double top, double max, double delta);` |
| `isc_clamp` | function | `include/inner_scroll.h:35` | `double isc_clamp(double top, double max);` |
| `isc_clear` | function | `include/inner_scroll.h:30` | `void isc_clear(isc_table *t);` |
| `isc_entry` | struct | `include/inner_scroll.h:22` | `` |
| `isc_from_thumb` | function | `include/inner_scroll.h:45` | `double isc_from_thumb(double track_h, double thumb_h, double max, double y);` |
| `isc_get` | function | `include/inner_scroll.h:31` | `double isc_get(const isc_table *t, uint32_t node);` |
| `isc_set` | function | `include/inner_scroll.h:32` | `void isc_set(isc_table *t, uint32_t node, double top);` |
| `isc_stick` | function | `include/inner_scroll.h:50` | `double isc_stick(double top, double h, double view_top, double view_bottom, double inset_top, double inset_bottom...` |
| `isc_table` | struct | `include/inner_scroll.h:24` | `` |
| `isc_thumb` | function | `include/inner_scroll.h:42` | `int isc_thumb(double track_h, double view_h, double max, double top, double *y, double *h);` |
| `node` | type_alias | `include/inner_scroll.h:21` | `typedef struct isc_entry { uint32_t node;` |
| `FREEDOM_INPUT_QUEUE_H` | macro | `include/input_queue.h:6` | `#define FREEDOM_INPUT_QUEUE_H` |
| `IQ_KEPT_MAX` | macro | `include/input_queue.h:16` | `#define IQ_KEPT_MAX` |
| `IQ_MAX` | macro | `include/input_queue.h:14` | `#define IQ_MAX` |
| `IQ_MAX_BYTES` | macro | `include/input_queue.h:15` | `#define IQ_MAX_BYTES` |
| `IQ_T_DOWN` | macro | `include/input_queue.h:22` | `#define IQ_T_DOWN` |
| `IQ_T_MOVE` | macro | `include/input_queue.h:19` | `#define IQ_T_MOVE` |
| `IQ_T_OUT` | macro | `include/input_queue.h:21` | `#define IQ_T_OUT` |
| `IQ_T_OVER` | macro | `include/input_queue.h:20` | `#define IQ_T_OVER` |
| `IQ_T_UP` | macro | `include/input_queue.h:23` | `#define IQ_T_UP` |
| `iq_clear` | function | `include/input_queue.h:62` | `void iq_clear(iq_queue *q);` |
| `iq_has_text` | function | `include/input_queue.h:59` | `int iq_has_text(const iq_queue *q, int node);` |
| `iq_hold` | function | `include/input_queue.h:65` | `void iq_hold(iq_queue *q);` |
| `iq_item` | struct | `include/input_queue.h:27` | `` |
| `iq_item_free` | function | `include/input_queue.h:52` | `void iq_item_free(iq_item *it);` |
| `iq_item_init` | function | `include/input_queue.h:51` | `void iq_item_init(iq_item *it, iq_kind kind, int node);` |
| `iq_kind` | enum | `include/input_queue.h:25` | `` |
| `iq_pop` | function | `include/input_queue.h:57` | `int iq_pop(iq_queue *q, iq_item *out);` |
| `iq_push` | function | `include/input_queue.h:55` | `int iq_push(iq_queue *q, iq_item *it);` |
| `iq_queue` | struct | `include/input_queue.h:43` | `` |
| `iq_release` | function | `include/input_queue.h:68` | `int iq_release(iq_queue *q, iq_item *up);` |
| `iq_take_key` | function | `include/input_queue.h:61` | `unsigned iq_take_key(iq_queue *q);` |
| `kind` | type_alias | `include/input_queue.h:26` | `typedef struct iq_item { iq_kind kind;` |
| `FREEDOM_JS_ADDONS_H` | macro | `include/js_addons.h:3` | `#define FREEDOM_JS_ADDONS_H` |
| `jam_install` | function | `include/js_addons.h:14` | `int jam_install(js_context *ctx, const char *page_url);` |
| `FREEDOM_JS_ADOPT_H` | macro | `include/js_adopt.h:9` | `#define FREEDOM_JS_ADOPT_H` |
| `JAD_MAX_BYTES` | macro | `include/js_adopt.h:16` | `#define JAD_MAX_BYTES` |
| `change` | function | `include/js_adopt.h:23` | `* change (nothing allocated). Shadow-root sheets come out rewritten to their scope. */ int jad_take(js_context *ctx...` |
| `jad_install` | function | `include/js_adopt.h:19` | `int jad_install(js_context *ctx);` |
| `text` | function | `include/js_adopt.h:22` | `* composed text (owned, NUL-terminated, possibly empty: *out may be NULL with *len 0);` |
| `FREEDOM_JS_BLOB_H` | macro | `include/js_blob.h:9` | `#define FREEDOM_JS_BLOB_H` |
| `JBL_PIECE` | macro | `include/js_blob.h:23` | `#define JBL_PIECE` |
| `JBL_PIECE_JS` | macro | `include/js_blob.h:22` | `#define JBL_PIECE_JS` |
| `JBL_SCHEME` | macro | `include/js_blob.h:20` | `#define JBL_SCHEME` |
| `jbl_install` | function | `include/js_blob.h:26` | `int jbl_install(js_context *ctx);` |
| `jbl_install_input` | function | `include/js_blob.h:28` | `int jbl_install_input(js_context *ctx);` |
| `FREEDOM_JS_CANVAS_H` | macro | `include/js_canvas.h:2` | `#define FREEDOM_JS_CANVAS_H` |
| `jc_canvas_pixels` | function | `include/js_canvas.h:33` | `const uint8_t *jc_canvas_pixels(js_context *ctx, int32_t node, uint32_t *w, uint32_t *h);` |
| `jc_take_dirty` | function | `include/js_canvas.h:28` | `int jc_take_dirty(js_context *ctx);` |
| `FREEDOM_JS_CLIPBOARD_H` | macro | `include/js_clipboard.h:3` | `#define FREEDOM_JS_CLIPBOARD_H` |
| `jcb_install` | function | `include/js_clipboard.h:10` | `int jcb_install(js_context *ctx);` |
| `FREEDOM_JS_COLLECTION_H` | macro | `include/js_collection.h:3` | `#define FREEDOM_JS_COLLECTION_H` |
| `jcl_install` | function | `include/js_collection.h:9` | `int jcl_install(js_context *ctx);` |
| `FREEDOM_JS_CONSOLE_H` | macro | `include/js_console.h:2` | `#define FREEDOM_JS_CONSOLE_H` |
| `code` | function | `include/js_console.h:13` | `* * What a page logs is formatted without running its code (no getter, no toString, no proxy trap) and stored with *...` |
| `jcn_page_frame` | function | `include/js_console.h:22` | `int jcn_page_frame(const char *stack, char *file, size_t cap, int *line, int *col);` |
| `FREEDOM_JS_COOKIE_H` | macro | `include/js_cookie.h:2` | `#define FREEDOM_JS_COOKIE_H` |
| `FREEDOM_JS_CRYPTO_H` | macro | `include/js_crypto.h:3` | `#define FREEDOM_JS_CRYPTO_H` |
| `digest` | function | `include/js_crypto.h:10` | `* digest_fn is the native digest(algorithm, data). 0 on success, -1 on failure. */ int jcr_install(JSContext *ctx...` |
| `FREEDOM_JS_CSP_H` | macro | `include/js_csp.h:2` | `#define FREEDOM_JS_CSP_H` |
| `js_csp` | function | `include/js_csp.h:11` | `* js_csp (jcsp_) -- a page's Content-Security-Policy where its own script asks (spec/csp.md): eval and Function, *...` |
| `FREEDOM_JS_CSSOM_H` | macro | `include/js_cssom.h:3` | `#define FREEDOM_JS_CSSOM_H` |
| `jcso_install` | function | `include/js_cssom.h:14` | `int jcso_install(js_context *ctx);` |
| `FREEDOM_JS_CSSRULE_H` | macro | `include/js_cssrule.h:10` | `#define FREEDOM_JS_CSSRULE_H` |
| `jcu_install` | function | `include/js_cssrule.h:15` | `int jcu_install(js_context *ctx);` |
| `FREEDOM_JS_DEBUG_H` | macro | `include/js_debug.h:2` | `#define FREEDOM_JS_DEBUG_H` |
| `JDBG_MAX_BYTES` | macro | `include/js_debug.h:18` | `#define JDBG_MAX_BYTES` |
| `JDBG_MAX_SOURCES` | macro | `include/js_debug.h:17` | `#define JDBG_MAX_SOURCES` |
| `jdbg_expose` | function | `include/js_debug.h:38` | `int jdbg_expose(js_debug *d);` |
| `jdbg_free` | function | `include/js_debug.h:28` | `void jdbg_free(js_debug *d);` |
| `jdbg_new` | function | `include/js_debug.h:27` | `js_debug *jdbg_new(js_context *js, jdbg_pause_fn pause, void *ctx);` |
| `jdbg_paused_ms` | function | `include/js_debug.h:34` | `unsigned long jdbg_paused_ms(const js_debug *d);` |
| `jdbg_set_breaks` | function | `include/js_debug.h:31` | `int jdbg_set_breaks(js_debug *d, const char *text, size_t n);` |
| `js_debug` | type_alias | `include/js_debug.h:19` | `typedef struct js_debug js_debug;` |
| `FREEDOM_JS_DOC_ALL_H` | macro | `include/js_doc_all.h:3` | `#define FREEDOM_JS_DOC_ALL_H` |
| `prototypes` | function | `include/js_doc_all.h:8` | `* prototypes (jrf_install). 0 or -1. */ int jda_install(js_context *ctx);` |
| `FREEDOM_JS_DOC_WRITE_H` | macro | `include/js_doc_write.h:2` | `#define FREEDOM_JS_DOC_WRITE_H` |
| `jdw_install` | function | `include/js_doc_write.h:15` | `int jdw_install(js_context *jc);` |
| `FREEDOM_JS_DOM_H` | macro | `include/js_dom.h:2` | `#define FREEDOM_JS_DOM_H` |
| `JD_IFRAME_TRACK_MAX` | macro | `include/js_dom.h:40` | `#define JD_IFRAME_TRACK_MAX` |
| `JD_REPL_CSS_MAX` | macro | `include/js_dom.h:100` | `#define JD_REPL_CSS_MAX` |
| `URLs` | function | `include/js_dom.h:277` | `* video URLs (.m3u8 then .mp4 patterns), and creates <video> elements in the document for * any found. Does NOT...` |
| `date` | function | `include/js_dom.h:142` | `* date (jd_set_geometry). */ jd_status jd_set_layout(js_context *ctx, jd_layout_fn fn, void *fn_ctx);` |
| `getComputedStyle` | function | `include/js_dom.h:129` | `* getComputedStyle (spec/js_computed_style.md). fn writes the computed value of the * kebab-case `prop` of element h...` |
| `global` | function | `include/js_dom.h:94` | `* globals: page scripts never see them and an existing page global (jQuery's `$`) is * never replaced. Read-only...` |
| `is` | function | `include/js_dom.h:176` | `* point is (client_x, client_y). The caller zeroes it for an untrusted page (spec/js_geom.md). */ int...` |
| `jd_click_state` | type_alias | `include/js_dom.h:35` | `typedef struct jd_click_state jd_click_state;` |
| `jd_click_state_free` | function | `include/js_dom.h:162` | `* jd_click_state_free(). Bound to one context via jd_install_events(). */ jd_click_state *jd_click_state_new(void);` |
| `jd_fire_motion` | function | `include/js_dom.h:192` | `void jd_fire_motion(js_context *ctx, dom_node_id node, int after, int ev, int anim, uint32_t what, double after_ms...` |
| `jd_fire_mouse_event` | function | `include/js_dom.h:217` | `int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id, const char *event_type, int client_x, int client_y...` |
| `jd_fire_submit_from` | function | `include/js_dom.h:188` | `int jd_fire_submit_from(js_context *ctx, dom_node_id form_node_id, dom_node_id from);` |
| `jd_flush_custom_elements` | function | `include/js_dom.h:302` | `void jd_flush_custom_elements(js_context *ctx);` |
| `jd_iframe_track` | struct | `include/js_dom.h:41` | `` |
| `jd_install_repl_api` | function | `include/js_dom.h:103` | `* jd_install_repl_api (the shim reads and deletes the carrier global, so a page script never * sees it). css == NULL...` |
| `jd_opaque` | struct | `include/js_dom.h:50` | `` |
| `jd_parser_script` | function | `include/js_dom.h:305` | `void jd_parser_script(js_context *ctx, const char *src, int ok);` |
| `jd_process_iframes` | function | `include/js_dom.h:270` | `* BEFORE jd_process_iframes() (so iframes are in the DOM for it to process). * ctx == NULL => JD_ERR_NULL_ARG. */...` |
| `jd_status` | enum | `include/js_dom.h:25` | `` |
| `jd_video_from_scripts` | function | `include/js_dom.h:291` | `size_t jd_video_from_scripts(dom_index *idx, const char *const *script_texts, const size_t *script_lens, size_t...` |
| `jd_wants_motion` | function | `include/js_dom.h:194` | `int jd_wants_motion(js_context *ctx);` |
| `opaque` | function | `include/js_dom.h:87` | `* the engine runtime opaque (unreachable from script);` |
| `out_status` | function | `include/js_dom.h:228` | `* On success returns 0 and sets *out_status (HTTP status, 0 if unknown), *out_body / * *out_body_len (response...` |
| `place` | function | `include/js_dom.h:108` | `* configured place (spec/identity.md), no sensor, no network. Call it ONLY for a trusted host * with geolocation set...` |
| `preventDefault` | function | `include/js_dom.h:181` | `* preventDefault() was called, 1 if the default (form submission) should proceed. * ctx == NULL or no form found =>...` |
| `processed` | type_alias | `include/js_dom.h:41` | `typedef struct jd_iframe_track { dom_node_id processed[JD_IFRAME_TRACK_MAX];` |
| `run` | function | `include/js_dom.h:171` | `* run (no handler registered, or handlers ran without calling preventDefault()), * and 0 if a handler called...` |
| `FREEDOM_JS_DYNSCRIPT_H` | macro | `include/js_dynscript.h:2` | `#define FREEDOM_JS_DYNSCRIPT_H` |
| `jds_parser_done` | function | `include/js_dynscript.h:20` | `void jds_parser_done(JSContext *ctx, const char *src, int ok);` |
| `own` | function | `include/js_dynscript.h:12` | `* Each one runs as a program of its own (its let/const are global, its errors carry its address), from the *...` |
| `FREEDOM_JS_ENV_H` | macro | `include/js_env.h:2` | `#define FREEDOM_JS_ENV_H` |
| `JE_READBACK_EXACT` | macro | `include/js_env.h:59` | `#define JE_READBACK_EXACT` |
| `je_status` | enum | `include/js_env.h:27` | `` |

Next: [SYMBOLS_p12.md](SYMBOLS_p12.md)
