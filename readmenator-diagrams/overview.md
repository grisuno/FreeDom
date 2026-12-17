```mermaid
graph LR
    src_tab_internal["src: tab_internal"]
    include_tab["include: tab"]
    src_page_view_internal["src: page_view_internal"]
    src_css_internal["src: css_internal"]
    src_secure_fetch["src: secure_fetch"]
    include_http_cache["include: http_cache"]
    gui["gui"]
    src_frame_host["src: frame_host"]
    include_mse_player["include: mse_player"]
    include_bui_chrome["include: bui_chrome"]
    src_tab_parent["src: tab_parent"]
    src_ext_api["src: ext_api"]
    src_text_shape["src: text_shape"]
    src_prefetch["src: prefetch"]
    src_svg_render["src: svg_render"]
    include_download["include: download"]
    include_pres_hints["include: pres_hints"]
    src_tab_child_ev["src: tab_child_ev"]
    src_page_view["src: page_view"]
    include_media_probe["include: media_probe"]
    include_sel_syntax["include: sel_syntax"]
    tools["tools"]
    include_sha2["include: sha2"]
    include_subreq_batch["include: subreq_batch"]
    src_tab_internal -- "calls into" --> include_bui_chrome
    src_tab_internal -- "calls into" --> src_tab_parent
    src_tab_internal -- "calls into" --> src_ext_api
    src_tab_internal -- "calls into" --> src_text_shape
    src_tab_internal -- "calls into" --> src_prefetch
    src_tab_internal -- "calls into" --> src_svg_render
    src_tab_internal -- "calls into" --> src_tab_child_ev
    src_tab_internal -- "calls into" --> src_page_view
    src_tab_internal -- "calls into" --> include_tab
    src_tab_internal -- "calls into" --> include_media_probe
    src_tab_internal -- "calls into" --> include_sel_syntax
    src_tab_internal -- "calls into" --> include_sha2
    src_tab_internal -- "calls into" --> include_subreq_batch
    src_tab_internal -- "calls into" --> src_page_view_internal
    src_tab_internal -- "calls into" --> src_css_internal
    src_tab_internal -- "calls into" --> src_secure_fetch
    src_tab_internal -- "calls into" --> gui
    src_tab_internal -- "depends on" --> src_frame_host
    src_tab_internal -- "calls into" --> include_mse_player
    include_bui_chrome -- "calls into" --> src_tab_internal
    include_bui_chrome -- "calls into" --> src_text_shape
    include_bui_chrome -- "calls into" --> src_prefetch
    include_bui_chrome -- "calls into" --> src_page_view_internal
    include_bui_chrome -- "calls into" --> src_css_internal
    include_bui_chrome -- "calls into" --> gui
    include_bui_chrome -- "calls into" --> include_mse_player
    src_tab_parent -- "calls into" --> src_tab_internal
    src_tab_parent -- "calls into" --> include_bui_chrome
    src_tab_parent -- "calls into" --> src_ext_api
    src_tab_parent -- "calls into" --> src_text_shape
    src_tab_parent -- "calls into" --> src_prefetch
    src_tab_parent -- "calls into" --> src_svg_render
    src_tab_parent -- "calls into" --> src_page_view
    src_tab_parent -- "calls into" --> include_tab
    src_tab_parent -- "calls into" --> src_page_view_internal
    src_tab_parent -- "calls into" --> src_css_internal
    src_tab_parent -- "calls into" --> src_secure_fetch
    src_tab_parent -- "calls into" --> gui
    src_tab_parent -- "calls into" --> src_frame_host
    src_tab_parent -- "calls into" --> include_mse_player
    src_ext_api -- "calls into" --> src_tab_internal
    src_ext_api -- "calls into" --> include_bui_chrome
    src_ext_api -- "calls into" --> src_tab_parent
    src_ext_api -- "calls into" --> src_text_shape
    src_ext_api -- "calls into" --> include_tab
    src_ext_api -- "calls into" --> src_page_view_internal
    src_ext_api -- "calls into" --> src_css_internal
    src_ext_api -- "calls into" --> gui
    src_ext_api -- "depends on" --> src_frame_host
    src_ext_api -- "calls into" --> include_mse_player
    src_text_shape -- "calls into" --> src_tab_internal
    src_text_shape -- "calls into" --> src_tab_parent
    src_text_shape -- "calls into" --> src_prefetch
    src_text_shape -- "calls into" --> include_tab
    src_text_shape -- "depends on" --> src_page_view_internal
    src_text_shape -- "calls into" --> src_css_internal
    src_text_shape -- "calls into" --> src_secure_fetch
    src_text_shape -- "calls into" --> gui
    src_text_shape -- "calls into" --> src_frame_host
    src_text_shape -- "calls into" --> include_mse_player
    src_prefetch -- "calls into" --> src_tab_internal
    src_prefetch -- "calls into" --> src_tab_parent
    src_prefetch -- "calls into" --> src_text_shape
    src_prefetch -- "calls into" --> include_tab
    src_prefetch -- "calls into" --> src_css_internal
    src_prefetch -- "calls into" --> gui
    src_prefetch -- "calls into" --> src_frame_host
    src_prefetch -- "calls into" --> include_mse_player
    src_svg_render -- "calls into" --> src_tab_internal
    src_svg_render -- "calls into" --> include_bui_chrome
    src_svg_render -- "calls into" --> src_ext_api
    src_svg_render -- "calls into" --> src_text_shape
    src_svg_render -- "calls into" --> src_prefetch
    src_svg_render -- "calls into" --> src_tab_child_ev
    src_svg_render -- "calls into" --> include_tab
    src_svg_render -- "calls into" --> include_subreq_batch
    src_svg_render -- "calls into" --> src_page_view_internal
    src_svg_render -- "calls into" --> src_css_internal
    src_svg_render -- "calls into" --> src_secure_fetch
    src_svg_render -- "calls into" --> gui
    src_svg_render -- "calls into" --> include_mse_player
    include_download -- "calls into" --> src_tab_internal
    include_download -- "calls into" --> src_css_internal
    include_download -- "calls into" --> gui
    include_download -- "calls into" --> include_mse_player
    include_pres_hints -- "calls into" --> src_tab_internal
    include_pres_hints -- "depends on" --> src_page_view_internal
    include_pres_hints -- "calls into" --> src_css_internal
    include_pres_hints -- "calls into" --> gui
    src_tab_child_ev -- "calls into" --> src_tab_internal
    src_tab_child_ev -- "calls into" --> src_tab_parent
    src_tab_child_ev -- "calls into" --> src_ext_api
    src_tab_child_ev -- "calls into" --> src_text_shape
    src_tab_child_ev -- "calls into" --> src_svg_render
    src_tab_child_ev -- "calls into" --> include_tab
    src_tab_child_ev -- "calls into" --> src_page_view_internal
    src_tab_child_ev -- "calls into" --> src_css_internal
    src_tab_child_ev -- "calls into" --> src_secure_fetch
    src_tab_child_ev -- "calls into" --> gui
    src_page_view -- "calls into" --> src_tab_internal
    src_page_view -- "calls into" --> src_page_view_internal
    src_page_view -- "calls into" --> src_css_internal
    include_tab -- "calls into" --> src_tab_internal
    include_tab -- "calls into" --> include_bui_chrome
    include_tab -- "calls into" --> src_tab_parent
    include_tab -- "calls into" --> src_ext_api
    include_tab -- "depends on" --> src_text_shape
    include_tab -- "depends on" --> src_prefetch
    include_tab -- "depends on" --> src_svg_render
    include_tab -- "depends on" --> include_download
    include_tab -- "depends on" --> include_pres_hints
    include_tab -- "calls into" --> src_tab_child_ev
    include_tab -- "calls into" --> src_page_view_internal
    include_tab -- "calls into" --> src_css_internal
    include_tab -- "depends on" --> src_secure_fetch
    include_tab -- "depends on" --> include_http_cache
    include_tab -- "calls into" --> gui
    include_tab -- "depends on" --> src_frame_host
    include_tab -- "calls into" --> include_mse_player
    include_media_probe -- "calls into" --> src_tab_internal
    include_sel_syntax -- "calls into" --> src_tab_internal
    include_sel_syntax -- "calls into" --> src_page_view_internal
    tools -- "calls into" --> include_download
    tools -- "calls into" --> src_css_internal
    tools -- "calls into" --> src_secure_fetch
    tools -- "calls into" --> gui
    tools -- "calls into" --> include_mse_player
    include_sha2 -- "calls into" --> src_tab_internal
    include_sha2 -- "calls into" --> include_mse_player
    include_subreq_batch -- "calls into" --> src_tab_internal
    include_subreq_batch -- "calls into" --> include_tab
    include_subreq_batch -- "calls into" --> include_mse_player
    src_page_view_internal -- "calls into" --> src_tab_internal
    src_page_view_internal -- "calls into" --> include_bui_chrome
    src_page_view_internal -- "calls into" --> src_tab_parent
    src_page_view_internal -- "calls into" --> src_ext_api
    src_page_view_internal -- "calls into" --> src_text_shape
    src_page_view_internal -- "calls into" --> src_prefetch
    src_page_view_internal -- "calls into" --> src_svg_render
    src_page_view_internal -- "depends on" --> include_pres_hints
    src_page_view_internal -- "calls into" --> src_tab_child_ev
    src_page_view_internal -- "calls into" --> src_page_view
    src_page_view_internal -- "calls into" --> include_tab
    src_page_view_internal -- "calls into" --> src_css_internal
    src_page_view_internal -- "calls into" --> src_secure_fetch
    src_page_view_internal -- "calls into" --> include_http_cache
    src_page_view_internal -- "calls into" --> gui
    src_page_view_internal -- "calls into" --> src_frame_host
    src_page_view_internal -- "calls into" --> include_mse_player
    src_css_internal -- "calls into" --> src_tab_internal
    src_css_internal -- "calls into" --> src_ext_api
    src_css_internal -- "calls into" --> src_text_shape
    src_css_internal -- "calls into" --> include_tab
    src_css_internal -- "calls into" --> src_page_view_internal
    src_css_internal -- "calls into" --> include_http_cache
    src_css_internal -- "calls into" --> gui
    src_css_internal -- "calls into" --> include_mse_player
    src_secure_fetch -- "calls into" --> src_tab_internal
    src_secure_fetch -- "calls into" --> include_bui_chrome
    src_secure_fetch -- "calls into" --> src_tab_parent
    src_secure_fetch -- "calls into" --> include_download
    src_secure_fetch -- "calls into" --> include_tab
    src_secure_fetch -- "calls into" --> src_page_view_internal
    src_secure_fetch -- "calls into" --> src_css_internal
    src_secure_fetch -- "calls into" --> include_http_cache
    src_secure_fetch -- "calls into" --> gui
    src_secure_fetch -- "calls into" --> src_frame_host
    src_secure_fetch -- "calls into" --> include_mse_player
    include_http_cache -- "calls into" --> src_tab_internal
    include_http_cache -- "calls into" --> include_bui_chrome
    include_http_cache -- "calls into" --> src_ext_api
    include_http_cache -- "calls into" --> src_text_shape
    include_http_cache -- "calls into" --> include_tab
    include_http_cache -- "calls into" --> src_page_view_internal
    include_http_cache -- "calls into" --> src_css_internal
    include_http_cache -- "calls into" --> src_secure_fetch
    include_http_cache -- "calls into" --> gui
    include_http_cache -- "calls into" --> include_mse_player
    gui -- "calls into" --> src_tab_internal
    gui -- "calls into" --> include_bui_chrome
    gui -- "calls into" --> src_tab_parent
    gui -- "calls into" --> src_ext_api
    gui -- "calls into" --> src_text_shape
    gui -- "calls into" --> src_prefetch
    gui -- "calls into" --> src_svg_render
    gui -- "calls into" --> include_download
    gui -- "calls into" --> include_pres_hints
    gui -- "calls into" --> include_tab
    gui -- "calls into" --> src_page_view_internal
    gui -- "calls into" --> src_css_internal
    gui -- "calls into" --> src_secure_fetch
    gui -- "calls into" --> include_http_cache
    gui -- "calls into" --> src_frame_host
    gui -- "calls into" --> include_mse_player
    src_frame_host -- "calls into" --> src_tab_internal
    src_frame_host -- "calls into" --> include_bui_chrome
    src_frame_host -- "calls into" --> src_tab_parent
    src_frame_host -- "calls into" --> src_ext_api
    src_frame_host -- "calls into" --> src_text_shape
    src_frame_host -- "calls into" --> src_page_view
    src_frame_host -- "calls into" --> include_tab
    src_frame_host -- "calls into" --> src_page_view_internal
    src_frame_host -- "calls into" --> src_css_internal
    src_frame_host -- "calls into" --> gui
    src_frame_host -- "calls into" --> include_mse_player
    include_mse_player -- "calls into" --> src_tab_internal
    include_mse_player -- "calls into" --> include_bui_chrome
    include_mse_player -- "calls into" --> src_tab_parent
    include_mse_player -- "calls into" --> src_ext_api
    include_mse_player -- "calls into" --> src_prefetch
    include_mse_player -- "calls into" --> include_tab
    include_mse_player -- "calls into" --> src_page_view_internal
    include_mse_player -- "calls into" --> src_css_internal
    include_mse_player -- "calls into" --> gui
    click src_tab_internal href "./src_tab_internal.md" "Details"
    click include_tab href "./include_tab.md" "Details"
    click src_page_view_internal href "./src_page_view_internal.md" "Details"
    click src_css_internal href "./src_css_internal.md" "Details"
    click src_secure_fetch href "./src_secure_fetch.md" "Details"
    click include_http_cache href "./include_http_cache.md" "Details"
    click src_frame_host href "./src_frame_host.md" "Details"
    click include_mse_player href "./include_mse_player.md" "Details"
    click include_bui_chrome href "./include_bui_chrome.md" "Details"
    click src_tab_parent href "./src_tab_parent.md" "Details"
    click src_ext_api href "./src_ext_api.md" "Details"
    click src_text_shape href "./src_text_shape.md" "Details"
    click src_prefetch href "./src_prefetch.md" "Details"
    click src_svg_render href "./src_svg_render.md" "Details"
    click include_download href "./include_download.md" "Details"
    click include_pres_hints href "./include_pres_hints.md" "Details"
    click src_tab_child_ev href "./src_tab_child_ev.md" "Details"
```

## Details

Static architecture map of 680 files (c, h, inc, js, py, sh) in 24 components: src: tab_internal, include: tab, src: page_view_internal, src: css_internal, src: secure_fetch, include: http_cache, gui, src: frame_host. Structure is extracted statically without LLM calls; component prose may be enriched locally.

### src: tab_internal (1)

src: tab_internal groups 104 files (c, h, inc) around FREEDOM_JS_SANDBOX_H, js_status, js_limits, max_source_bytes, js_context. Fuzzer for anchor (spec/anchor.md) and url_split_location: a hostile document x a

**Related Classes/Methods**:

- <a href="../include/js_sandbox.h#L2-L23">include/js_sandbox.h::FREEDOM_JS_SANDBOX_H</a>
- <a href="../include/js_sandbox.h#L24-L38">include/js_sandbox.h::js_status</a>
- <a href="../include/js_sandbox.h">include/js_sandbox.h::js_limits</a>
- <a href="../include/js_sandbox.h#L39-L46">include/js_sandbox.h::max_source_bytes</a>
- <a href="../include/js_sandbox.h">include/js_sandbox.h::js_context</a>
- <a href="../include/js_sandbox.h">include/js_sandbox.h::status</a>
- <a href="../include/js_sandbox.h#L49-L63">include/js_sandbox.h::js_result</a>
- <a href="../include/js_sandbox.h#L64-L65">include/js_sandbox.h::JS_LOC_FILE_MAX</a>

### include: tab (2)

include: tab groups 99 files (c, h) around FREEDOM_BUI_WINDOW_H, UI_TOOLBAR_H, UI_MARGIN, UI_BTN_LEFT, UI_BTN_MIDDLE. libFuzzer harness for box_blur (spec/box_blur.md): a hostile mask, size, stride and sigma

**Related Classes/Methods**:

- <a href="../gui/bui_window.h#L7-L122">gui/bui_window.h::FREEDOM_BUI_WINDOW_H</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_TOOLBAR_H</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_MARGIN</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_BTN_LEFT</a>
- <a href="../gui/bui_window.h#L126-L129">gui/bui_window.h::UI_BTN_MIDDLE</a>
- <a href="../gui/bui_window.h#L130-L134">gui/bui_window.h::UI_LIST_INDENT</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_SCROLLBAR_W</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_SCROLLBAR_MIN</a>

### src: page_view_internal (3)

src: page_view_internal groups 76 files (c, h) around FREEDOM_CSS_H, css_status, css_align, css_display, CSS_DISP_INLINE_OUTER. Hostile box trees (any parent graph, cycles included) through the positioned paint

**Related Classes/Methods**:

- <a href="../include/css.h#L2-L29">include/css.h::FREEDOM_CSS_H</a>
- <a href="../include/css.h#L30-L35">include/css.h::css_status</a>
- <a href="../include/css.h#L36-L43">include/css.h::css_align</a>
- <a href="../include/css.h#L44-L81">include/css.h::css_display</a>
- <a href="../include/css.h">include/css.h::CSS_DISP_INLINE_OUTER</a>
- <a href="../include/css.h#L83-L84">include/css.h::CSS_DISP_INNER_MASK</a>
- <a href="../include/css.h#L85-L95">include/css.h::css_justify</a>
- <a href="../include/css.h">include/css.h::CSS_GAP_MAX</a>

### src: css_internal (4)

src: css_internal groups 46 files (c, h) around FREEDOM_CSS_COLOR_H, b, cc_rgb, cc_status, cc_pack. libFuzzer harness for css_nest (spec/css_nest.md): hostile nested stylesheets.

**Related Classes/Methods**:

- <a href="../include/css_color.h#L2-L25">include/css_color.h::FREEDOM_CSS_COLOR_H</a>
- <a href="../include/css_color.h">include/css_color.h::b</a>
- <a href="../include/css_color.h#L27-L30">include/css_color.h::cc_rgb</a>
- <a href="../include/css_color.h#L31-L48">include/css_color.h::cc_status</a>
- <a href="../include/css_color.h#L49-L58">include/css_color.h::cc_pack</a>
- <a href="../include/css_color.h">include/css_color.h::CC_COLOR_CURRENT</a>
- <a href="../include/css_color.h#L60-L62">include/css_color.h::CC_COLOR_TRANSPARENT</a>
- <a href="../include/css_mq.h#L2-L15">include/css_mq.h::FREEDOM_CSS_MQ_H</a>

### src: secure_fetch (5)

src: secure_fetch groups 45 files (c, h) around FREEDOM_SECURE_FETCH_H, validators, sf_status, sf_policy, sf_chain_info. pos: define SNAP_MAX 512

**Related Classes/Methods**:

- <a href="../include/secure_fetch.h#L2-L18">include/secure_fetch.h::FREEDOM_SECURE_FETCH_H</a>
- <a href="../include/secure_fetch.h#L19-L24">include/secure_fetch.h::validators</a>
- <a href="../include/secure_fetch.h#L25-L47">include/secure_fetch.h::sf_status</a>
- <a href="../include/secure_fetch.h#L48-L67">include/secure_fetch.h::sf_policy</a>
- <a href="../include/secure_fetch.h#L68-L76">include/secure_fetch.h::sf_chain_info</a>
- <a href="../include/secure_fetch.h#L77-L83">include/secure_fetch.h::sf_proxy_type</a>
- <a href="../include/secure_fetch.h">include/secure_fetch.h::SF_META_MAX</a>
- <a href="../include/secure_fetch.h">include/secure_fetch.h::SF_RESPONSE_HEADERS_MAX</a>

### include: http_cache (6)

include: http_cache groups 32 files (c, h) around FREEDOM_LOCAL_STORE_H, LS_KEY_LEN, LS_SALT_LEN, LS_NONCE_LEN, LS_TAG_LEN. storage_restore: storage.local/sync of ext i from its sealed file...

**Related Classes/Methods**:

- <a href="../include/local_store.h#L2-L25">include/local_store.h::FREEDOM_LOCAL_STORE_H</a>
- <a href="../include/local_store.h">include/local_store.h::LS_KEY_LEN</a>
- <a href="../include/local_store.h">include/local_store.h::LS_SALT_LEN</a>
- <a href="../include/local_store.h">include/local_store.h::LS_NONCE_LEN</a>
- <a href="../include/local_store.h">include/local_store.h::LS_TAG_LEN</a>
- <a href="../include/local_store.h">include/local_store.h::LS_HEADER_LEN</a>
- <a href="../include/local_store.h">include/local_store.h::LS_OVERHEAD</a>
- <a href="../include/local_store.h#L32-L33">include/local_store.h::LS_MAX_PLAINTEXT</a>

### gui (7)

gui groups 30 files (c, h) around FREEDOM_BUI_SHARED_H, now_ms, apply_theme, apply_zoom, fb_buffer_listener. now_ms: Owns the window lifecycle: shm buffers, the redraw entry point, the pointer...

**Related Classes/Methods**:

- <a href="../gui/bui_shared.h#L7-L10">gui/bui_shared.h::FREEDOM_BUI_SHARED_H</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::now_ms</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::apply_theme</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::apply_zoom</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::fb_buffer_listener</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::ensure_buffer</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::read_file</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::read_file_bounded</a>

### src: frame_host (8)

src: frame_host groups 29 files (c, h) around FREEDOM_FREEBUG_H, fb_level, fb_entry, level, fb_buffer. LLVMFuzzerTestOneInput: include <stdint.h> include <stdlib.h> include <string.h>...

**Related Classes/Methods**:

- <a href="../include/freebug.h#L2-L23">include/freebug.h::FREEDOM_FREEBUG_H</a>
- <a href="../include/freebug.h#L24-L35">include/freebug.h::fb_level</a>
- <a href="../include/freebug.h">include/freebug.h::fb_entry</a>
- <a href="../include/freebug.h#L36-L45">include/freebug.h::level</a>
- <a href="../include/freebug.h#L46-L55">include/freebug.h::fb_buffer</a>
- <a href="../include/freebug.h">include/freebug.h::FB_MAX_ENTRIES</a>
- <a href="../include/freebug.h">include/freebug.h::FB_MAX_ENTRY_BYTES</a>
- <a href="../include/freebug.h#L58-L61">include/freebug.h::FB_MAX_TOTAL_BYTES</a>

### include: mse_player (9)

include: mse_player groups 28 files (c, h) around FREEDOM_MSE_STORE_H, MST_MAX_SEGS, MST_MAX_INITS, MST_MAX_INIT_BYTES, MST_MAX_BYTES_VIDEO. fuzz_css_import -- hostile stylesheet text through the @import prelude reader

**Related Classes/Methods**:

- <a href="../include/mse_store.h#L2-L16">include/mse_store.h::FREEDOM_MSE_STORE_H</a>
- <a href="../include/mse_store.h">include/mse_store.h::MST_MAX_SEGS</a>
- <a href="../include/mse_store.h">include/mse_store.h::MST_MAX_INITS</a>
- <a href="../include/mse_store.h">include/mse_store.h::MST_MAX_INIT_BYTES</a>
- <a href="../include/mse_store.h">include/mse_store.h::MST_MAX_BYTES_VIDEO</a>
- <a href="../include/mse_store.h#L21-L22">include/mse_store.h::MST_MAX_BYTES_AUDIO</a>
- <a href="../include/mse_store.h#L23-L24">include/mse_store.h::MST_GAP_US</a>
- <a href="../include/mse_store.h">include/mse_store.h::mst_init</a>

### include: bui_chrome (10)

include: bui_chrome groups 26 files (c, h) around FREEDOM_HLS_H, hls_status, hls_segment, hls_variant, hls_playlist. libFuzzer harness for app_menu (spec/app_menu.md): hostile geometry (window sizes,

**Related Classes/Methods**:

- <a href="../include/hls.h#L2-L20">include/hls.h::FREEDOM_HLS_H</a>
- <a href="../include/hls.h#L21-L28">include/hls.h::hls_status</a>
- <a href="../include/hls.h#L29-L35">include/hls.h::hls_segment</a>
- <a href="../include/hls.h#L36-L44">include/hls.h::hls_variant</a>
- <a href="../include/hls.h#L45-L64">include/hls.h::hls_playlist</a>
- <a href="../include/hls.h#L65-L67">include/hls.h::hls_select_variant</a>
- <a href="../include/hls.h#L68-L73">include/hls.h::resolved</a>
- <a href="../include/hls.h#L74-L76">include/hls.h::hls_playlist_free</a>

### src: tab_parent (11)

src: tab_parent groups 26 files (c, h) around FREEDOM_GL_WIRE_H, GLW_MAX_STREAM, GLW_MAX_ARGS, GLW_MAX_OBJECTS, GLW_MAX_DIM. fuzz_gl_wire -- hostile WebGL command streams (spec/webgl.md).

**Related Classes/Methods**:

- <a href="../include/gl_wire.h#L2-L18">include/gl_wire.h::FREEDOM_GL_WIRE_H</a>
- <a href="../include/gl_wire.h">include/gl_wire.h::GLW_MAX_STREAM</a>
- <a href="../include/gl_wire.h">include/gl_wire.h::GLW_MAX_ARGS</a>
- <a href="../include/gl_wire.h">include/gl_wire.h::GLW_MAX_OBJECTS</a>
- <a href="../include/gl_wire.h">include/gl_wire.h::GLW_MAX_DIM</a>
- <a href="../include/gl_wire.h">include/gl_wire.h::GLW_MAX_SHADER</a>
- <a href="../include/gl_wire.h">include/gl_wire.h::GLW_MAX_NAME</a>
- <a href="../include/gl_wire.h">include/gl_wire.h::GLW_MAX_BUFFER</a>

### src: ext_api (12)

src: ext_api groups 20 files (c, h) around FREEDOM_JSON_LITE_H, JSL_MAX_TEXT, JSL_MAX_NODES, JSL_MAX_NODES_LARGE, JSL_MAX_DEPTH. ref_glob: #include <stddef.h> #include <stdint.h> #include <stdlib.h> #include...

**Related Classes/Methods**:

- <a href="../include/json_lite.h#L2-L17">include/json_lite.h::FREEDOM_JSON_LITE_H</a>
- <a href="../include/json_lite.h">include/json_lite.h::JSL_MAX_TEXT</a>
- <a href="../include/json_lite.h">include/json_lite.h::JSL_MAX_NODES</a>
- <a href="../include/json_lite.h">include/json_lite.h::JSL_MAX_NODES_LARGE</a>
- <a href="../include/json_lite.h#L21-L27">include/json_lite.h::JSL_MAX_DEPTH</a>
- <a href="../include/json_lite.h">include/json_lite.h::JSL_COMMENTS</a>
- <a href="../include/json_lite.h">include/json_lite.h::JSL_LARGE</a>
- <a href="../include/json_lite.h#L30-L34">include/json_lite.h::jsl_doc</a>

### src: text_shape (13)

src: text_shape groups 17 files (c, h) around FREEDOM_DATA_URL_H, allocation, du_status, DU_MAX_ENCODED_LEN, du_is_data_url. libFuzzer harness for the webfont lookahead scanner (spec/webfont.md).

**Related Classes/Methods**:

- <a href="../include/data_url.h#L2-L20">include/data_url.h::FREEDOM_DATA_URL_H</a>
- <a href="../include/data_url.h#L21-L26">include/data_url.h::allocation</a>
- <a href="../include/data_url.h#L27-L42">include/data_url.h::du_status</a>
- <a href="../include/data_url.h#L43-L45">include/data_url.h::DU_MAX_ENCODED_LEN</a>
- <a href="../include/data_url.h#L46-L58">include/data_url.h::du_is_data_url</a>
- <a href="../include/data_url.h#L59-L64">include/data_url.h::worker</a>
- <a href="../include/data_url.h#L65-L78">include/data_url.h::closed</a>
- <a href="../include/webfont.h#L2-L19">include/webfont.h::FREEDOM_WEBFONT_H</a>

### src: prefetch (14)

src: prefetch groups 17 files (c, h) around FREEDOM_LINK_NAV_H, LN_MAX_TARGET, dropped, LN_MAX_FRAGMENT, ln_action. Fuzzer for link_preview (spec/link_preview.md): input = base NUL href.

**Related Classes/Methods**:

- <a href="../include/link_nav.h#L2-L32">include/link_nav.h::FREEDOM_LINK_NAV_H</a>
- <a href="../include/link_nav.h#L33-L35">include/link_nav.h::LN_MAX_TARGET</a>
- <a href="../include/link_nav.h#L36-L37">include/link_nav.h::dropped</a>
- <a href="../include/link_nav.h#L38-L39">include/link_nav.h::LN_MAX_FRAGMENT</a>
- <a href="../include/link_nav.h#L40-L45">include/link_nav.h::ln_action</a>
- <a href="../include/link_nav.h#L46-L53">include/link_nav.h::ln_target_kind</a>
- <a href="../include/link_nav.h#L54-L60">include/link_nav.h::ln_block_reason</a>
- <a href="../include/link_nav.h">include/link_nav.h::action</a>

### src: svg_render (15)

src: svg_render groups 15 files (c, h) around FREEDOM_IMAGE_DECODE_H, guards, img_format, img_status, img_pixels. poke_and_free: Touch every claimed pixel corner so the sanitizer flags an...

**Related Classes/Methods**:

- <a href="../include/image_decode.h#L2-L24">include/image_decode.h::FREEDOM_IMAGE_DECODE_H</a>
- <a href="../include/image_decode.h#L25-L32">include/image_decode.h::guards</a>
- <a href="../include/image_decode.h#L33-L40">include/image_decode.h::img_format</a>
- <a href="../include/image_decode.h#L41-L55">include/image_decode.h::img_status</a>
- <a href="../include/image_decode.h">include/image_decode.h::img_pixels</a>
- <a href="../include/image_decode.h#L56-L66">include/image_decode.h::width</a>
- <a href="../include/image_decode.h#L67-L70">include/image_decode.h::IMG_MAX_SCALE</a>
- <a href="../include/image_decode.h">include/image_decode.h::IMG_MAX_DIM</a>

### include: download (16)

include: download groups 8 files (c, h) around FREEDOM_PDF_EXPORT_H, PE_NAME_MAX, PE_EXT, PE_EXT_PNG, PE_FALLBACK_NAME. dl_should_download: 1 if the response should be saved (attachment, or a non-renderable...

**Related Classes/Methods**:

- <a href="../include/pdf_export.h#L2-L27">include/pdf_export.h::FREEDOM_PDF_EXPORT_H</a>
- <a href="../include/pdf_export.h">include/pdf_export.h::PE_NAME_MAX</a>
- <a href="../include/pdf_export.h">include/pdf_export.h::PE_EXT</a>
- <a href="../include/pdf_export.h">include/pdf_export.h::PE_EXT_PNG</a>
- <a href="../include/pdf_export.h#L31-L32">include/pdf_export.h::PE_FALLBACK_NAME</a>
- <a href="../include/pdf_export.h#L33-L45">include/pdf_export.h::pe_status</a>
- <a href="../include/pdf_export.h#L46-L50">include/pdf_export.h::fallback</a>
- <a href="../include/pdf_export.h">include/pdf_export.h::trusted</a>

### include: pres_hints (17)

include: pres_hints groups 7 files (c, h) around FREEDOM_TABLE_LAYOUT_H, TL_MAX_COLS, TL_WIDTH_MAX, TL_PER_MILLE, col. libFuzzer harness for table_layout and pres_hints (spec/table_layout.md...

**Related Classes/Methods**:

- <a href="../include/table_layout.h#L11-L19">include/table_layout.h::FREEDOM_TABLE_LAYOUT_H</a>
- <a href="../include/table_layout.h#L20-L22">include/table_layout.h::TL_MAX_COLS</a>
- <a href="../include/table_layout.h#L23-L25">include/table_layout.h::TL_WIDTH_MAX</a>
- <a href="../include/table_layout.h">include/table_layout.h::TL_PER_MILLE</a>
- <a href="../include/table_layout.h">include/table_layout.h::col</a>
- <a href="../include/table_layout.h#L28-L40">include/table_layout.h::tl_cell</a>
- <a href="../include/table_layout.h#L41-L52">include/table_layout.h::px</a>
- <a href="../include/table_layout.h#L53-L56">include/table_layout.h::tl_intrinsic</a>

### src: tab_child_ev (18)

src: tab_child_ev groups 7 files (c, h) around FREEDOM_WEBCRYPTO_H, WCR_MAX_SCALAR, WCR_MAX_POINT, WCR_MAX_DER, WCR_MAX_DIGEST. webcrypto (spec/webcrypto.md) over hostile key material and ciphertext -- what a page...

**Related Classes/Methods**:

- <a href="../include/webcrypto.h#L4-L13">include/webcrypto.h::FREEDOM_WEBCRYPTO_H</a>
- <a href="../include/webcrypto.h">include/webcrypto.h::WCR_MAX_SCALAR</a>
- <a href="../include/webcrypto.h">include/webcrypto.h::WCR_MAX_POINT</a>
- <a href="../include/webcrypto.h">include/webcrypto.h::WCR_MAX_DER</a>
- <a href="../include/webcrypto.h#L17-L18">include/webcrypto.h::WCR_MAX_DIGEST</a>
- <a href="../include/webcrypto.h">include/webcrypto.h::wcr_scalar_len</a>
- <a href="../include/webcrypto.h">include/webcrypto.h::wcr_point_len</a>
- <a href="../include/webcrypto.h#L21-L22">include/webcrypto.h::wcr_hash_len</a>

### src: page_view (19)

src: page_view groups 5 files (c, h) around FREEDOM_STYLE_SET_H, sts_keep_mask, lower_ascii, oracle_layer, LLVMFuzzerTestOneInput. libFuzzer: sts_keep_mask over hostile texts (spec/style_set.md).

**Related Classes/Methods**:

- <a href="../include/style_set.h#L2-L12">include/style_set.h::FREEDOM_STYLE_SET_H</a>
- <a href="../include/style_set.h#L13-L15">include/style_set.h::sts_keep_mask</a>
- <a href="../fuzz/fuzz_style_set.c#L12-L13">fuzz/fuzz_style_set.c::lower_ascii</a>
- <a href="../fuzz/fuzz_style_set.c#L14-L24">fuzz/fuzz_style_set.c::oracle_layer</a>
- <a href="../fuzz/fuzz_style_set.c#L25-L55">fuzz/fuzz_style_set.c::LLVMFuzzerTestOneInput</a>
- <a href="../src/page_view.c#L7-L31">src/page_view.c::_POSIX_C_SOURCE</a>
- <a href="../src/page_view.c#L32-L50">src/page_view.c::round_pct</a>
- <a href="../src/page_view.c#L51-L64">src/page_view.c::cp1252_to_ucs</a>

### include: media_probe (20)

include: media_probe groups 4 files (c, h) around FREEDOM_MEDIA_PROBE_H, MPR_MAX_DEPTH, MPR_MAX_BOXES, MPR_MAX_DIM, MPR_MAX_DURATION_S. mp4_walk: typedef struct walk { int boxes; mpr_info *out; int have_meta; } walk...

**Related Classes/Methods**:

- <a href="../include/media_probe.h#L2-L15">include/media_probe.h::FREEDOM_MEDIA_PROBE_H</a>
- <a href="../include/media_probe.h">include/media_probe.h::MPR_MAX_DEPTH</a>
- <a href="../include/media_probe.h">include/media_probe.h::MPR_MAX_BOXES</a>
- <a href="../include/media_probe.h">include/media_probe.h::MPR_MAX_DIM</a>
- <a href="../include/media_probe.h#L19-L20">include/media_probe.h::MPR_MAX_DURATION_S</a>
- <a href="../include/media_probe.h">include/media_probe.h::mpr_container</a>
- <a href="../include/media_probe.h">include/media_probe.h::container</a>
- <a href="../include/media_probe.h#L23-L29">include/media_probe.h::mpr_info</a>

### include: sel_syntax (21)

include: sel_syntax groups 4 files (c, h) around FREEDOM_SEL_SYNTAX_H, SX_MAX_DEPTH, sx_valid, LLVMFuzzerTestOneInput, FAIL. sel_syntax (spec/sel_syntax.md) over hostile selector strings.

**Related Classes/Methods**:

- <a href="../include/sel_syntax.h#L5-L10">include/sel_syntax.h::FREEDOM_SEL_SYNTAX_H</a>
- <a href="../include/sel_syntax.h#L11-L13">include/sel_syntax.h::SX_MAX_DEPTH</a>
- <a href="../include/sel_syntax.h#L14-L16">include/sel_syntax.h::sx_valid</a>
- <a href="../fuzz/fuzz_sel_syntax.c#L10-L46">fuzz/fuzz_sel_syntax.c::LLVMFuzzerTestOneInput</a>
- <a href="../src/sel_syntax.c#L9-L10">src/sel_syntax.c::FAIL</a>
- <a href="../src/sel_syntax.c#L11-L12">src/sel_syntax.c::sx_in</a>
- <a href="../src/sel_syntax.c">src/sel_syntax.c::is_ws</a>
- <a href="../src/sel_syntax.c#L14-L16">src/sel_syntax.c::is_hex</a>

### tools (22)

tools groups 4 files (py) around start_display, one_run, main, phase_ms, one_page. guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls....

**Related Classes/Methods**:

- <a href="../tools/guitime.py#L34-L66">tools/guitime.py::start_display</a>
- <a href="../tools/guitime.py#L67-L95">tools/guitime.py::one_run</a>
- <a href="../tools/guitime.py#L96-L151">tools/guitime.py::main</a>
- <a href="../tools/guiscroll.py#L38-L47">tools/guiscroll.py::phase_ms</a>
- <a href="../tools/guiscroll.py#L48-L94">tools/guiscroll.py::one_page</a>
- <a href="../tools/guiscroll.py#L95-L148">tools/guiscroll.py::main</a>
- <a href="../tools/guiscroll.py#L149-L156">tools/guiscroll.py::procs_display</a>
- <a href="../tools/guishot.py#L47-L51">tools/guishot.py::xdo</a>

### include: sha2 (23)

include: sha2 groups 3 files (c, h) around FREEDOM_SHA2_H, sha_alg, SHA_MAX_DIGEST, sha_digest_len, sha_alg_from_name. sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4)...

**Related Classes/Methods**:

- <a href="../include/sha2.h#L2-L15">include/sha2.h::FREEDOM_SHA2_H</a>
- <a href="../include/sha2.h#L16-L17">include/sha2.h::sha_alg</a>
- <a href="../include/sha2.h#L18-L20">include/sha2.h::SHA_MAX_DIGEST</a>
- <a href="../include/sha2.h#L21-L23">include/sha2.h::sha_digest_len</a>
- <a href="../include/sha2.h#L24-L27">include/sha2.h::sha_alg_from_name</a>
- <a href="../include/sha2.h#L28-L30">include/sha2.h::sha_digest</a>
- <a href="../src/sha2.c">src/sha2.c::ROR32</a>
- <a href="../src/sha2.c">src/sha2.c::ROL32</a>

### include: subreq_batch (24)

include: subreq_batch groups 3 files (c, h) around SUBREQ_BATCH_H, SQB_MAX_JOBS, sqb_req, ok, sqb_res. sqb_res: #include <stddef.h> #define SQB_MAX_JOBS 64 typedef struct sqb_req { const...

**Related Classes/Methods**:

- <a href="../include/subreq_batch.h#L10-L13">include/subreq_batch.h::SUBREQ_BATCH_H</a>
- <a href="../include/subreq_batch.h#L14-L15">include/subreq_batch.h::SQB_MAX_JOBS</a>
- <a href="../include/subreq_batch.h#L16-L25">include/subreq_batch.h::sqb_req</a>
- <a href="../include/subreq_batch.h">include/subreq_batch.h::ok</a>
- <a href="../include/subreq_batch.h#L26-L36">include/subreq_batch.h::sqb_res</a>
- <a href="../include/subreq_batch.h#L37-L39">include/subreq_batch.h::sqb</a>
- <a href="../include/subreq_batch.h#L40-L42">include/subreq_batch.h::sqb_new</a>
- <a href="../include/subreq_batch.h#L43-L45">include/subreq_batch.h::sqb_new_owned</a>
