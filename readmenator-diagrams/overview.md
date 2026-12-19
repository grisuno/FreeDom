```mermaid
graph LR
    src_tab_internal["src: tab_internal"]
    include_tab["include: tab"]
    src_css_internal["src: css_internal"]
    src_page_view_internal["src: page_view_internal"]
    src_ext_api["src: ext_api"]
    src_text_shape["src: text_shape"]
    src_secure_fetch["src: secure_fetch"]
    gui["gui"]
    include_http_cache["include: http_cache"]
    include_bui_chrome["include: bui_chrome"]
    src_page_view["src: page_view"]
    src_tab_parent["src: tab_parent"]
    src_prefetch["src: prefetch"]
    include_bui_settings["include: bui_settings"]
    include_mse_player["include: mse_player"]
    include_fb_cmdline["include: fb_cmdline"]
    src_tab_child_ev["src: tab_child_ev"]
    include_media_probe["include: media_probe"]
    include_sel_syntax["include: sel_syntax"]
    tools["tools"]
    include_sha2["include: sha2"]
    include_subreq_batch["include: subreq_batch"]
    src_tab_internal -- "calls into" --> include_bui_chrome
    src_tab_internal -- "calls into" --> src_page_view
    src_tab_internal -- "calls into" --> src_tab_parent
    src_tab_internal -- "calls into" --> src_prefetch
    src_tab_internal -- "calls into" --> include_bui_settings
    src_tab_internal -- "calls into" --> include_mse_player
    src_tab_internal -- "depends on" --> include_fb_cmdline
    src_tab_internal -- "calls into" --> src_tab_child_ev
    src_tab_internal -- "calls into" --> include_media_probe
    src_tab_internal -- "calls into" --> include_sel_syntax
    src_tab_internal -- "calls into" --> include_tab
    src_tab_internal -- "calls into" --> include_sha2
    src_tab_internal -- "calls into" --> include_subreq_batch
    src_tab_internal -- "calls into" --> src_css_internal
    src_tab_internal -- "calls into" --> src_page_view_internal
    src_tab_internal -- "calls into" --> src_ext_api
    src_tab_internal -- "calls into" --> src_text_shape
    src_tab_internal -- "calls into" --> src_secure_fetch
    src_tab_internal -- "calls into" --> gui
    include_bui_chrome -- "calls into" --> src_page_view
    include_bui_chrome -- "calls into" --> src_prefetch
    include_bui_chrome -- "calls into" --> include_bui_settings
    include_bui_chrome -- "calls into" --> include_mse_player
    include_bui_chrome -- "calls into" --> include_tab
    include_bui_chrome -- "calls into" --> src_css_internal
    include_bui_chrome -- "calls into" --> src_page_view_internal
    include_bui_chrome -- "calls into" --> src_text_shape
    include_bui_chrome -- "calls into" --> gui
    src_page_view -- "calls into" --> src_tab_internal
    src_page_view -- "calls into" --> include_bui_chrome
    src_page_view -- "calls into" --> src_tab_parent
    src_page_view -- "calls into" --> src_prefetch
    src_page_view -- "calls into" --> include_tab
    src_page_view -- "calls into" --> src_css_internal
    src_page_view -- "calls into" --> src_page_view_internal
    src_page_view -- "calls into" --> src_ext_api
    src_page_view -- "calls into" --> src_text_shape
    src_page_view -- "calls into" --> gui
    src_tab_parent -- "calls into" --> src_tab_internal
    src_tab_parent -- "calls into" --> include_bui_chrome
    src_tab_parent -- "calls into" --> src_page_view
    src_tab_parent -- "calls into" --> src_prefetch
    src_tab_parent -- "calls into" --> include_bui_settings
    src_tab_parent -- "calls into" --> include_mse_player
    src_tab_parent -- "calls into" --> include_fb_cmdline
    src_tab_parent -- "calls into" --> include_tab
    src_tab_parent -- "calls into" --> src_css_internal
    src_tab_parent -- "calls into" --> src_page_view_internal
    src_tab_parent -- "calls into" --> src_ext_api
    src_tab_parent -- "calls into" --> src_text_shape
    src_tab_parent -- "calls into" --> src_secure_fetch
    src_tab_parent -- "calls into" --> gui
    src_prefetch -- "calls into" --> src_tab_internal
    src_prefetch -- "calls into" --> src_page_view
    src_prefetch -- "calls into" --> src_tab_parent
    src_prefetch -- "calls into" --> include_tab
    src_prefetch -- "calls into" --> src_css_internal
    src_prefetch -- "calls into" --> src_page_view_internal
    src_prefetch -- "calls into" --> src_ext_api
    src_prefetch -- "calls into" --> src_text_shape
    src_prefetch -- "calls into" --> gui
    include_bui_settings -- "calls into" --> src_tab_internal
    include_bui_settings -- "calls into" --> src_page_view
    include_bui_settings -- "calls into" --> src_css_internal
    include_bui_settings -- "calls into" --> src_page_view_internal
    include_bui_settings -- "calls into" --> gui
    include_mse_player -- "calls into" --> include_bui_chrome
    include_mse_player -- "calls into" --> src_page_view
    include_mse_player -- "calls into" --> src_page_view_internal
    include_mse_player -- "calls into" --> gui
    include_fb_cmdline -- "calls into" --> src_tab_internal
    include_fb_cmdline -- "calls into" --> src_page_view
    include_fb_cmdline -- "calls into" --> include_tab
    include_fb_cmdline -- "calls into" --> src_css_internal
    include_fb_cmdline -- "calls into" --> src_page_view_internal
    include_fb_cmdline -- "calls into" --> src_ext_api
    include_fb_cmdline -- "calls into" --> src_text_shape
    src_tab_child_ev -- "calls into" --> src_tab_internal
    src_tab_child_ev -- "calls into" --> src_tab_parent
    src_tab_child_ev -- "calls into" --> include_bui_settings
    src_tab_child_ev -- "calls into" --> include_tab
    src_tab_child_ev -- "calls into" --> src_css_internal
    src_tab_child_ev -- "calls into" --> src_page_view_internal
    src_tab_child_ev -- "calls into" --> src_ext_api
    src_tab_child_ev -- "calls into" --> src_text_shape
    src_tab_child_ev -- "calls into" --> gui
    include_media_probe -- "calls into" --> src_page_view_internal
    include_sel_syntax -- "calls into" --> src_page_view_internal
    include_tab -- "calls into" --> src_tab_internal
    include_tab -- "calls into" --> include_bui_chrome
    include_tab -- "calls into" --> src_page_view
    include_tab -- "calls into" --> src_tab_parent
    include_tab -- "depends on" --> src_prefetch
    include_tab -- "depends on" --> include_bui_settings
    include_tab -- "depends on" --> include_mse_player
    include_tab -- "depends on" --> include_fb_cmdline
    include_tab -- "calls into" --> src_tab_child_ev
    include_tab -- "calls into" --> src_css_internal
    include_tab -- "calls into" --> src_page_view_internal
    include_tab -- "depends on" --> src_ext_api
    include_tab -- "depends on" --> src_text_shape
    include_tab -- "depends on" --> src_secure_fetch
    include_tab -- "calls into" --> gui
    include_tab -- "depends on" --> include_http_cache
    tools -- "calls into" --> src_page_view
    tools -- "calls into" --> include_mse_player
    tools -- "calls into" --> include_tab
    tools -- "calls into" --> src_css_internal
    tools -- "calls into" --> src_secure_fetch
    tools -- "calls into" --> gui
    include_sha2 -- "calls into" --> src_page_view
    include_sha2 -- "calls into" --> src_page_view_internal
    include_subreq_batch -- "calls into" --> src_page_view
    include_subreq_batch -- "calls into" --> include_tab
    include_subreq_batch -- "calls into" --> src_page_view_internal
    src_css_internal -- "calls into" --> src_tab_internal
    src_css_internal -- "calls into" --> src_page_view
    src_css_internal -- "calls into" --> include_mse_player
    src_css_internal -- "depends on" --> include_tab
    src_css_internal -- "calls into" --> src_page_view_internal
    src_css_internal -- "calls into" --> src_ext_api
    src_css_internal -- "calls into" --> src_text_shape
    src_css_internal -- "calls into" --> gui
    src_css_internal -- "calls into" --> include_http_cache
    src_page_view_internal -- "calls into" --> src_tab_internal
    src_page_view_internal -- "calls into" --> include_bui_chrome
    src_page_view_internal -- "calls into" --> src_page_view
    src_page_view_internal -- "calls into" --> src_tab_parent
    src_page_view_internal -- "calls into" --> src_prefetch
    src_page_view_internal -- "calls into" --> include_bui_settings
    src_page_view_internal -- "calls into" --> include_mse_player
    src_page_view_internal -- "calls into" --> include_fb_cmdline
    src_page_view_internal -- "calls into" --> src_tab_child_ev
    src_page_view_internal -- "calls into" --> include_tab
    src_page_view_internal -- "calls into" --> include_subreq_batch
    src_page_view_internal -- "calls into" --> src_css_internal
    src_page_view_internal -- "calls into" --> src_ext_api
    src_page_view_internal -- "calls into" --> src_text_shape
    src_page_view_internal -- "calls into" --> src_secure_fetch
    src_page_view_internal -- "calls into" --> gui
    src_page_view_internal -- "calls into" --> include_http_cache
    src_ext_api -- "calls into" --> src_tab_internal
    src_ext_api -- "calls into" --> include_bui_chrome
    src_ext_api -- "calls into" --> src_page_view
    src_ext_api -- "calls into" --> src_tab_parent
    src_ext_api -- "calls into" --> include_mse_player
    src_ext_api -- "calls into" --> include_fb_cmdline
    src_ext_api -- "calls into" --> include_tab
    src_ext_api -- "calls into" --> src_css_internal
    src_ext_api -- "calls into" --> src_page_view_internal
    src_ext_api -- "calls into" --> src_text_shape
    src_ext_api -- "calls into" --> gui
    src_text_shape -- "calls into" --> src_tab_internal
    src_text_shape -- "calls into" --> include_bui_chrome
    src_text_shape -- "calls into" --> src_page_view
    src_text_shape -- "calls into" --> src_tab_parent
    src_text_shape -- "calls into" --> src_prefetch
    src_text_shape -- "calls into" --> include_bui_settings
    src_text_shape -- "calls into" --> include_mse_player
    src_text_shape -- "calls into" --> src_tab_child_ev
    src_text_shape -- "calls into" --> include_tab
    src_text_shape -- "calls into" --> include_subreq_batch
    src_text_shape -- "calls into" --> src_css_internal
    src_text_shape -- "calls into" --> src_page_view_internal
    src_text_shape -- "calls into" --> src_ext_api
    src_text_shape -- "calls into" --> src_secure_fetch
    src_text_shape -- "calls into" --> gui
    src_secure_fetch -- "calls into" --> src_tab_internal
    src_secure_fetch -- "calls into" --> include_bui_chrome
    src_secure_fetch -- "calls into" --> src_page_view
    src_secure_fetch -- "calls into" --> src_css_internal
    src_secure_fetch -- "calls into" --> src_page_view_internal
    src_secure_fetch -- "calls into" --> src_ext_api
    src_secure_fetch -- "calls into" --> gui
    src_secure_fetch -- "calls into" --> include_http_cache
    gui -- "calls into" --> src_tab_internal
    gui -- "calls into" --> include_bui_chrome
    gui -- "calls into" --> src_page_view
    gui -- "calls into" --> src_tab_parent
    gui -- "calls into" --> src_prefetch
    gui -- "calls into" --> include_bui_settings
    gui -- "calls into" --> include_fb_cmdline
    gui -- "calls into" --> include_tab
    gui -- "calls into" --> src_css_internal
    gui -- "calls into" --> src_page_view_internal
    gui -- "calls into" --> src_ext_api
    gui -- "calls into" --> src_text_shape
    gui -- "calls into" --> src_secure_fetch
    gui -- "calls into" --> include_http_cache
    include_http_cache -- "calls into" --> src_tab_internal
    include_http_cache -- "calls into" --> include_bui_chrome
    include_http_cache -- "calls into" --> src_page_view
    include_http_cache -- "calls into" --> include_bui_settings
    include_http_cache -- "calls into" --> src_css_internal
    include_http_cache -- "calls into" --> src_page_view_internal
    include_http_cache -- "calls into" --> src_ext_api
    include_http_cache -- "calls into" --> src_text_shape
    include_http_cache -- "calls into" --> gui
    click src_tab_internal href "./src_tab_internal.md" "Details"
    click include_tab href "./include_tab.md" "Details"
    click src_css_internal href "./src_css_internal.md" "Details"
    click src_page_view_internal href "./src_page_view_internal.md" "Details"
    click src_ext_api href "./src_ext_api.md" "Details"
    click src_text_shape href "./src_text_shape.md" "Details"
    click src_secure_fetch href "./src_secure_fetch.md" "Details"
    click include_http_cache href "./include_http_cache.md" "Details"
    click include_bui_chrome href "./include_bui_chrome.md" "Details"
    click src_page_view href "./src_page_view.md" "Details"
    click src_tab_parent href "./src_tab_parent.md" "Details"
    click src_prefetch href "./src_prefetch.md" "Details"
    click include_bui_settings href "./include_bui_settings.md" "Details"
    click include_mse_player href "./include_mse_player.md" "Details"
    click include_fb_cmdline href "./include_fb_cmdline.md" "Details"
    click src_tab_child_ev href "./src_tab_child_ev.md" "Details"
```

## Details

Static architecture map of 701 files (c, h, inc, js, py, sh) in 22 components: src: tab_internal, include: tab, src: css_internal, src: page_view_internal, src: ext_api, src: text_shape, src: secure_fetch, gui. Structure is extracted statically without LLM calls; component prose may be enriched locally.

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

include: tab groups 104 files (c, h) around FREEDOM_BUI_WINDOW_H, painter, UI_TOOLBAR_H, UI_MARGIN, UI_BTN_LEFT. libFuzzer harness for box_blur (spec/box_blur.md): a hostile mask, size, stride and sigma

**Related Classes/Methods**:

- <a href="../gui/bui_window.h#L7-L122">gui/bui_window.h::FREEDOM_BUI_WINDOW_H</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::painter</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_TOOLBAR_H</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_MARGIN</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_BTN_LEFT</a>
- <a href="../gui/bui_window.h#L127-L130">gui/bui_window.h::UI_BTN_MIDDLE</a>
- <a href="../gui/bui_window.h#L131-L135">gui/bui_window.h::UI_LIST_INDENT</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_SCROLLBAR_W</a>

### src: css_internal (3)

src: css_internal groups 72 files (c, h) around FREEDOM_CSS_H, css_status, css_align, css_display, CSS_DISP_INLINE_OUTER. fuzz_root_match: Root matcher for the attribute-scoped custom-property path: a fixed...

**Related Classes/Methods**:

- <a href="../include/css.h#L2-L29">include/css.h::FREEDOM_CSS_H</a>
- <a href="../include/css.h#L30-L35">include/css.h::css_status</a>
- <a href="../include/css.h#L36-L43">include/css.h::css_align</a>
- <a href="../include/css.h#L44-L81">include/css.h::css_display</a>
- <a href="../include/css.h">include/css.h::CSS_DISP_INLINE_OUTER</a>
- <a href="../include/css.h#L83-L84">include/css.h::CSS_DISP_INNER_MASK</a>
- <a href="../include/css.h#L85-L95">include/css.h::css_justify</a>
- <a href="../include/css.h">include/css.h::CSS_GAP_MAX</a>

### src: page_view_internal (4)

src: page_view_internal groups 61 files (c, h) around FREEDOM_PAGE_VIEW_H, PV_ADOPTED_MARK, pv_status, PV_BSHADOW_LAYERS, PV_MAUTO_LEFT. Hostile box trees (any parent graph, cycles included) through the positioned paint

**Related Classes/Methods**:

- <a href="../include/page_view.h#L2-L12">include/page_view.h::FREEDOM_PAGE_VIEW_H</a>
- <a href="../include/page_view.h#L13-L37">include/page_view.h::PV_ADOPTED_MARK</a>
- <a href="../include/page_view.h#L38-L47">include/page_view.h::pv_status</a>
- <a href="../include/page_view.h#L48-L49">include/page_view.h::PV_BSHADOW_LAYERS</a>
- <a href="../include/page_view.h">include/page_view.h::PV_MAUTO_LEFT</a>
- <a href="../include/page_view.h#L51-L52">include/page_view.h::PV_MAUTO_RIGHT</a>
- <a href="../include/page_view.h">include/page_view.h::PV_VALIGN_LEN_BASE</a>
- <a href="../include/page_view.h">include/page_view.h::PV_VALIGN_LEN_MAX</a>

### src: ext_api (5)

src: ext_api groups 44 files (c, h) around FREEDOM_REQ_META_H, RQM_REFERER_MAX, RQM_ORIGIN_MAX, rqm_accept, rqm_dest_token. ref_glob: #include <stddef.h> #include <stdint.h> #include <stdlib.h> #include...

**Related Classes/Methods**:

- <a href="../include/req_meta.h#L4-L16">include/req_meta.h::FREEDOM_REQ_META_H</a>
- <a href="../include/req_meta.h">include/req_meta.h::RQM_REFERER_MAX</a>
- <a href="../include/req_meta.h#L18-L21">include/req_meta.h::RQM_ORIGIN_MAX</a>
- <a href="../include/req_meta.h">include/req_meta.h::rqm_accept</a>
- <a href="../include/req_meta.h">include/req_meta.h::rqm_dest_token</a>
- <a href="../include/req_meta.h">include/req_meta.h::rqm_mode</a>
- <a href="../include/req_meta.h">include/req_meta.h::rqm_priority</a>
- <a href="../include/req_meta.h#L26-L29">include/req_meta.h::rqm_is_navigation</a>

### src: text_shape (6)

src: text_shape groups 36 files (c, h) around FREEDOM_IMAGE_DECODE_H, guards, img_format, img_status, img_pixels. poke_and_free: Touch every claimed pixel corner so the sanitizer flags an...

**Related Classes/Methods**:

- <a href="../include/image_decode.h#L2-L24">include/image_decode.h::FREEDOM_IMAGE_DECODE_H</a>
- <a href="../include/image_decode.h#L25-L32">include/image_decode.h::guards</a>
- <a href="../include/image_decode.h#L33-L40">include/image_decode.h::img_format</a>
- <a href="../include/image_decode.h#L41-L55">include/image_decode.h::img_status</a>
- <a href="../include/image_decode.h">include/image_decode.h::img_pixels</a>
- <a href="../include/image_decode.h#L56-L66">include/image_decode.h::width</a>
- <a href="../include/image_decode.h#L67-L70">include/image_decode.h::IMG_MAX_SCALE</a>
- <a href="../include/image_decode.h">include/image_decode.h::IMG_MAX_DIM</a>

### src: secure_fetch (7)

src: secure_fetch groups 34 files (c, h) around FREEDOM_SECURE_FETCH_H, validators, sf_status, sf_policy, sf_chain_info. libFuzzer harness for identity (spec/identity.md) and he_cdn_kind (spec/hostedit.md):

**Related Classes/Methods**:

- <a href="../include/secure_fetch.h#L2-L18">include/secure_fetch.h::FREEDOM_SECURE_FETCH_H</a>
- <a href="../include/secure_fetch.h#L19-L24">include/secure_fetch.h::validators</a>
- <a href="../include/secure_fetch.h#L25-L47">include/secure_fetch.h::sf_status</a>
- <a href="../include/secure_fetch.h#L48-L67">include/secure_fetch.h::sf_policy</a>
- <a href="../include/secure_fetch.h#L68-L76">include/secure_fetch.h::sf_chain_info</a>
- <a href="../include/secure_fetch.h#L77-L83">include/secure_fetch.h::sf_proxy_type</a>
- <a href="../include/secure_fetch.h">include/secure_fetch.h::SF_META_MAX</a>
- <a href="../include/secure_fetch.h">include/secure_fetch.h::SF_RESPONSE_HEADERS_MAX</a>

### gui (8)

gui groups 34 files (c, h) around FREEDOM_BUI_SHARED_H, now_ms, apply_theme, apply_zoom, fb_buffer_listener. now_ms: seat/registry wiring and the public API (include/ui.h).

**Related Classes/Methods**:

- <a href="../gui/bui_shared.h#L7-L10">gui/bui_shared.h::FREEDOM_BUI_SHARED_H</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::now_ms</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::apply_theme</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::apply_zoom</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::fb_buffer_listener</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::ensure_buffer</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::read_file</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::read_file_bounded</a>

### include: http_cache (9)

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

### include: bui_chrome (10)

include: bui_chrome groups 27 files (c, h) around FREEDOM_HLS_H, hls_status, hls_segment, hls_variant, hls_playlist. libFuzzer harness for app_menu (spec/app_menu.md): hostile geometry (window sizes,

**Related Classes/Methods**:

- <a href="../include/hls.h#L2-L20">include/hls.h::FREEDOM_HLS_H</a>
- <a href="../include/hls.h#L21-L28">include/hls.h::hls_status</a>
- <a href="../include/hls.h#L29-L35">include/hls.h::hls_segment</a>
- <a href="../include/hls.h#L36-L44">include/hls.h::hls_variant</a>
- <a href="../include/hls.h#L45-L64">include/hls.h::hls_playlist</a>
- <a href="../include/hls.h#L65-L67">include/hls.h::hls_select_variant</a>
- <a href="../include/hls.h#L68-L73">include/hls.h::resolved</a>
- <a href="../include/hls.h#L74-L76">include/hls.h::hls_playlist_free</a>

### src: page_view (11)

src: page_view groups 25 files (c, h) around FREEDOM_MEDIA_FRAMES_H, MF_MAX_INPUT, MF_MAX_FRAMES, MF_STEP_US, MF_MAX_SIDE. fuzz_css_import -- hostile stylesheet text through the @import prelude reader

**Related Classes/Methods**:

- <a href="../include/media_frames.h#L2-L16">include/media_frames.h::FREEDOM_MEDIA_FRAMES_H</a>
- <a href="../include/media_frames.h">include/media_frames.h::MF_MAX_INPUT</a>
- <a href="../include/media_frames.h">include/media_frames.h::MF_MAX_FRAMES</a>
- <a href="../include/media_frames.h">include/media_frames.h::MF_STEP_US</a>
- <a href="../include/media_frames.h">include/media_frames.h::MF_MAX_SIDE</a>
- <a href="../include/media_frames.h">include/media_frames.h::MF_MAX_TOTAL_BYTES</a>
- <a href="../include/media_frames.h">include/media_frames.h::MF_DEADLINE_MS</a>
- <a href="../include/media_frames.h#L23-L25">include/media_frames.h::MF_MAX_PTS_US</a>

### src: tab_parent (12)

src: tab_parent groups 21 files (c, h) around FREEDOM_GL_WIRE_H, GLW_MAX_STREAM, GLW_MAX_ARGS, GLW_MAX_OBJECTS, GLW_MAX_DIM. fuzz_gl_wire -- hostile WebGL command streams (spec/webgl.md).

**Related Classes/Methods**:

- <a href="../include/gl_wire.h#L2-L18">include/gl_wire.h::FREEDOM_GL_WIRE_H</a>
- <a href="../include/gl_wire.h">include/gl_wire.h::GLW_MAX_STREAM</a>
- <a href="../include/gl_wire.h">include/gl_wire.h::GLW_MAX_ARGS</a>
- <a href="../include/gl_wire.h">include/gl_wire.h::GLW_MAX_OBJECTS</a>
- <a href="../include/gl_wire.h">include/gl_wire.h::GLW_MAX_DIM</a>
- <a href="../include/gl_wire.h">include/gl_wire.h::GLW_MAX_SHADER</a>
- <a href="../include/gl_wire.h">include/gl_wire.h::GLW_MAX_NAME</a>
- <a href="../include/gl_wire.h">include/gl_wire.h::GLW_MAX_BUFFER</a>

### src: prefetch (13)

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

### include: bui_settings (14)

include: bui_settings groups 16 files (c, h) around FREEDOM_ABOUT_PAGE_H, ab_page, ab_query_len, ab_canonical, FREEDOM_BROWSER_H. pos: define SNAP_MAX 512

**Related Classes/Methods**:

- <a href="../include/about_page.h#L2-L13">include/about_page.h::FREEDOM_ABOUT_PAGE_H</a>
- <a href="../include/about_page.h#L14-L27">include/about_page.h::ab_page</a>
- <a href="../include/about_page.h#L28-L30">include/about_page.h::ab_query_len</a>
- <a href="../include/about_page.h#L31-L33">include/about_page.h::ab_canonical</a>
- <a href="../include/browser.h#L2-L20">include/browser.h::FREEDOM_BROWSER_H</a>
- <a href="../include/browser.h#L21-L23">include/browser.h::BROWSER_URL_MAX</a>
- <a href="../include/browser.h">include/browser.h::BROWSER_STATUS_MAX</a>
- <a href="../include/browser.h#L25-L26">include/browser.h::BROWSER_STATUS_DURATION_MS</a>

### include: mse_player (15)

include: mse_player groups 13 files (c, h) around FREEDOM_MSE_STORE_H, MST_MAX_SEGS, MST_MAX_INITS, MST_MAX_INIT_BYTES, MST_MAX_BYTES_VIDEO. aus_play: #define AUS_PIPE_HLS (1 << 20)      /* ~6 s of 44.1 kHz stereo: absorbs...

**Related Classes/Methods**:

- <a href="../include/mse_store.h#L2-L16">include/mse_store.h::FREEDOM_MSE_STORE_H</a>
- <a href="../include/mse_store.h">include/mse_store.h::MST_MAX_SEGS</a>
- <a href="../include/mse_store.h">include/mse_store.h::MST_MAX_INITS</a>
- <a href="../include/mse_store.h">include/mse_store.h::MST_MAX_INIT_BYTES</a>
- <a href="../include/mse_store.h">include/mse_store.h::MST_MAX_BYTES_VIDEO</a>
- <a href="../include/mse_store.h#L21-L22">include/mse_store.h::MST_MAX_BYTES_AUDIO</a>
- <a href="../include/mse_store.h#L23-L24">include/mse_store.h::MST_GAP_US</a>
- <a href="../include/mse_store.h">include/mse_store.h::mst_init</a>

### include: fb_cmdline (16)

include: fb_cmdline groups 11 files (c, h) around FREEDOM_FREEBUG_H, fb_level, fb_entry, level, fb_buffer. LLVMFuzzerTestOneInput: include <stdint.h> include <stdlib.h> include <string.h>...

**Related Classes/Methods**:

- <a href="../include/freebug.h#L2-L23">include/freebug.h::FREEDOM_FREEBUG_H</a>
- <a href="../include/freebug.h#L24-L35">include/freebug.h::fb_level</a>
- <a href="../include/freebug.h">include/freebug.h::fb_entry</a>
- <a href="../include/freebug.h#L36-L45">include/freebug.h::level</a>
- <a href="../include/freebug.h#L46-L55">include/freebug.h::fb_buffer</a>
- <a href="../include/freebug.h">include/freebug.h::FB_MAX_ENTRIES</a>
- <a href="../include/freebug.h">include/freebug.h::FB_MAX_ENTRY_BYTES</a>
- <a href="../include/freebug.h#L58-L61">include/freebug.h::FB_MAX_TOTAL_BYTES</a>

### src: tab_child_ev (17)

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

### include: media_probe (18)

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

### include: sel_syntax (19)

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

### tools (20)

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

### include: sha2 (21)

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

### include: subreq_batch (22)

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
