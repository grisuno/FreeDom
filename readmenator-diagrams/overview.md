```mermaid
graph LR
    src_tab_internal["src: tab_internal"]
    include_bui_window["include: bui_window"]
    src_page_view_internal["src: page_view_internal"]
    src_css_internal["src: css_internal"]
    include_ext_api["include: ext_api"]
    gui_bui_shared["gui: bui_shared"]
    src_secure_fetch["src: secure_fetch"]
    include_http_cache["include: http_cache"]
    src_text_shape["src: text_shape"]
    src_frame_host["src: frame_host"]
    src_tab_parent["src: tab_parent"]
    src_bui_addons["src: bui_addons"]
    gui_bui_chrome["gui: bui_chrome"]
    src_svg_render["src: svg_render"]
    include_mp4_remux["include: mp4_remux"]
    src_wa_nodes["src: wa_nodes"]
    src_tab_child_ev["src: tab_child_ev"]
    include_fb_panes["include: fb_panes"]
    include_download["include: download"]
    include_media_probe["include: media_probe"]
    tools["tools"]
    include_sel_syntax["include: sel_syntax"]
    include_text_codec["include: text_codec"]
    include_subreq_batch["include: subreq_batch"]
    src_shims_platform["src/shims: platform"]
    src_shims_members["src/shims: members"]
    src_tab_internal -- "calls into" --> src_frame_host
    src_tab_internal -- "calls into" --> src_tab_parent
    src_tab_internal -- "calls into" --> src_bui_addons
    src_tab_internal -- "depends on" --> gui_bui_chrome
    src_tab_internal -- "calls into" --> src_svg_render
    src_tab_internal -- "calls into" --> include_mp4_remux
    src_tab_internal -- "calls into" --> src_wa_nodes
    src_tab_internal -- "calls into" --> src_tab_child_ev
    src_tab_internal -- "depends on" --> include_fb_panes
    src_tab_internal -- "calls into" --> include_bui_window
    src_tab_internal -- "calls into" --> include_media_probe
    src_tab_internal -- "calls into" --> include_sel_syntax
    src_tab_internal -- "calls into" --> include_text_codec
    src_tab_internal -- "depends on" --> include_subreq_batch
    src_tab_internal -- "calls into" --> src_shims_platform
    src_tab_internal -- "calls into" --> src_shims_members
    src_tab_internal -- "calls into" --> src_page_view_internal
    src_tab_internal -- "calls into" --> src_css_internal
    src_tab_internal -- "calls into" --> include_ext_api
    src_tab_internal -- "calls into" --> gui_bui_shared
    src_tab_internal -- "calls into" --> src_secure_fetch
    src_tab_internal -- "calls into" --> src_text_shape
    src_frame_host -- "calls into" --> src_tab_internal
    src_frame_host -- "calls into" --> src_tab_parent
    src_frame_host -- "calls into" --> gui_bui_chrome
    src_frame_host -- "calls into" --> include_bui_window
    src_frame_host -- "calls into" --> src_shims_platform
    src_frame_host -- "calls into" --> src_page_view_internal
    src_frame_host -- "calls into" --> src_css_internal
    src_frame_host -- "calls into" --> include_ext_api
    src_frame_host -- "calls into" --> gui_bui_shared
    src_frame_host -- "calls into" --> src_secure_fetch
    src_frame_host -- "calls into" --> src_text_shape
    src_tab_parent -- "calls into" --> src_tab_internal
    src_tab_parent -- "calls into" --> src_bui_addons
    src_tab_parent -- "calls into" --> gui_bui_chrome
    src_tab_parent -- "calls into" --> src_svg_render
    src_tab_parent -- "calls into" --> src_tab_child_ev
    src_tab_parent -- "calls into" --> include_bui_window
    src_tab_parent -- "calls into" --> src_shims_platform
    src_tab_parent -- "calls into" --> src_page_view_internal
    src_tab_parent -- "calls into" --> src_css_internal
    src_tab_parent -- "calls into" --> include_ext_api
    src_tab_parent -- "depends on" --> gui_bui_shared
    src_tab_parent -- "calls into" --> src_secure_fetch
    src_tab_parent -- "calls into" --> src_text_shape
    src_bui_addons -- "calls into" --> src_tab_internal
    src_bui_addons -- "calls into" --> src_tab_parent
    src_bui_addons -- "calls into" --> include_bui_window
    src_bui_addons -- "calls into" --> src_shims_members
    src_bui_addons -- "calls into" --> src_page_view_internal
    src_bui_addons -- "calls into" --> src_css_internal
    src_bui_addons -- "calls into" --> include_ext_api
    src_bui_addons -- "calls into" --> gui_bui_shared
    src_bui_addons -- "calls into" --> include_http_cache
    gui_bui_chrome -- "calls into" --> src_tab_internal
    gui_bui_chrome -- "depends on" --> src_bui_addons
    gui_bui_chrome -- "depends on" --> src_page_view_internal
    gui_bui_chrome -- "calls into" --> src_css_internal
    gui_bui_chrome -- "calls into" --> include_ext_api
    gui_bui_chrome -- "depends on" --> src_secure_fetch
    src_svg_render -- "calls into" --> src_tab_internal
    src_svg_render -- "calls into" --> src_tab_parent
    src_svg_render -- "calls into" --> src_bui_addons
    src_svg_render -- "calls into" --> src_tab_child_ev
    src_svg_render -- "calls into" --> include_bui_window
    src_svg_render -- "calls into" --> src_shims_platform
    src_svg_render -- "depends on" --> src_page_view_internal
    src_svg_render -- "calls into" --> src_css_internal
    src_svg_render -- "calls into" --> include_ext_api
    src_svg_render -- "calls into" --> gui_bui_shared
    src_svg_render -- "calls into" --> src_text_shape
    include_mp4_remux -- "calls into" --> src_tab_internal
    include_mp4_remux -- "calls into" --> src_css_internal
    include_mp4_remux -- "calls into" --> include_ext_api
    src_wa_nodes -- "calls into" --> src_tab_internal
    src_wa_nodes -- "calls into" --> src_css_internal
    src_wa_nodes -- "calls into" --> include_ext_api
    src_tab_child_ev -- "calls into" --> src_tab_internal
    src_tab_child_ev -- "calls into" --> src_tab_parent
    src_tab_child_ev -- "calls into" --> src_bui_addons
    src_tab_child_ev -- "calls into" --> src_svg_render
    src_tab_child_ev -- "calls into" --> include_bui_window
    src_tab_child_ev -- "calls into" --> src_page_view_internal
    src_tab_child_ev -- "calls into" --> src_css_internal
    src_tab_child_ev -- "calls into" --> include_ext_api
    src_tab_child_ev -- "calls into" --> src_text_shape
    include_fb_panes -- "calls into" --> src_tab_internal
    include_fb_panes -- "calls into" --> src_tab_parent
    include_fb_panes -- "calls into" --> include_bui_window
    include_fb_panes -- "calls into" --> src_css_internal
    include_fb_panes -- "calls into" --> include_ext_api
    include_fb_panes -- "calls into" --> gui_bui_shared
    include_download -- "calls into" --> src_tab_internal
    include_download -- "calls into" --> src_css_internal
    include_download -- "calls into" --> include_ext_api
    include_bui_window -- "calls into" --> src_tab_internal
    include_bui_window -- "calls into" --> src_frame_host
    include_bui_window -- "calls into" --> src_tab_parent
    include_bui_window -- "calls into" --> src_bui_addons
    include_bui_window -- "depends on" --> gui_bui_chrome
    include_bui_window -- "calls into" --> src_svg_render
    include_bui_window -- "calls into" --> include_mp4_remux
    include_bui_window -- "calls into" --> src_tab_child_ev
    include_bui_window -- "depends on" --> include_fb_panes
    include_bui_window -- "depends on" --> include_download
    include_bui_window -- "calls into" --> src_shims_platform
    include_bui_window -- "calls into" --> src_page_view_internal
    include_bui_window -- "calls into" --> src_css_internal
    include_bui_window -- "calls into" --> include_ext_api
    include_bui_window -- "calls into" --> gui_bui_shared
    include_bui_window -- "depends on" --> src_secure_fetch
    include_bui_window -- "depends on" --> include_http_cache
    include_bui_window -- "calls into" --> src_text_shape
    include_media_probe -- "calls into" --> src_tab_internal
    tools -- "calls into" --> src_tab_internal
    tools -- "calls into" --> src_wa_nodes
    tools -- "calls into" --> include_download
    tools -- "calls into" --> include_bui_window
    tools -- "calls into" --> src_shims_platform
    tools -- "calls into" --> gui_bui_shared
    include_sel_syntax -- "calls into" --> src_tab_internal
    include_sel_syntax -- "calls into" --> src_page_view_internal
    include_text_codec -- "calls into" --> src_tab_internal
    include_text_codec -- "calls into" --> include_ext_api
    include_subreq_batch -- "calls into" --> src_tab_internal
    include_subreq_batch -- "calls into" --> include_bui_window
    include_subreq_batch -- "calls into" --> include_ext_api
    src_shims_platform -- "calls into" --> src_tab_internal
    src_shims_platform -- "calls into" --> src_frame_host
    src_shims_platform -- "calls into" --> src_svg_render
    src_shims_platform -- "calls into" --> src_tab_child_ev
    src_shims_platform -- "calls into" --> include_bui_window
    src_shims_platform -- "calls into" --> src_css_internal
    src_shims_platform -- "calls into" --> include_ext_api
    src_shims_platform -- "calls into" --> src_text_shape
    src_shims_members -- "calls into" --> src_shims_platform
    src_shims_members -- "calls into" --> src_css_internal
    src_shims_members -- "calls into" --> include_ext_api
    src_page_view_internal -- "calls into" --> src_tab_internal
    src_page_view_internal -- "calls into" --> src_frame_host
    src_page_view_internal -- "calls into" --> src_tab_parent
    src_page_view_internal -- "calls into" --> src_bui_addons
    src_page_view_internal -- "calls into" --> gui_bui_chrome
    src_page_view_internal -- "calls into" --> src_svg_render
    src_page_view_internal -- "calls into" --> src_wa_nodes
    src_page_view_internal -- "calls into" --> src_tab_child_ev
    src_page_view_internal -- "calls into" --> include_fb_panes
    src_page_view_internal -- "calls into" --> include_download
    src_page_view_internal -- "calls into" --> include_bui_window
    src_page_view_internal -- "calls into" --> src_shims_platform
    src_page_view_internal -- "calls into" --> src_shims_members
    src_page_view_internal -- "calls into" --> src_css_internal
    src_page_view_internal -- "calls into" --> include_ext_api
    src_page_view_internal -- "calls into" --> gui_bui_shared
    src_page_view_internal -- "calls into" --> src_secure_fetch
    src_page_view_internal -- "calls into" --> include_http_cache
    src_page_view_internal -- "calls into" --> src_text_shape
    src_css_internal -- "calls into" --> src_tab_internal
    src_css_internal -- "calls into" --> src_wa_nodes
    src_css_internal -- "calls into" --> include_bui_window
    src_css_internal -- "calls into" --> src_page_view_internal
    src_css_internal -- "calls into" --> include_ext_api
    src_css_internal -- "calls into" --> gui_bui_shared
    src_css_internal -- "calls into" --> src_secure_fetch
    src_css_internal -- "depends on" --> src_text_shape
    include_ext_api -- "calls into" --> src_tab_internal
    include_ext_api -- "calls into" --> src_frame_host
    include_ext_api -- "calls into" --> src_tab_parent
    include_ext_api -- "calls into" --> gui_bui_chrome
    include_ext_api -- "calls into" --> src_svg_render
    include_ext_api -- "calls into" --> include_bui_window
    include_ext_api -- "calls into" --> include_text_codec
    include_ext_api -- "calls into" --> src_shims_platform
    include_ext_api -- "calls into" --> src_page_view_internal
    include_ext_api -- "calls into" --> src_css_internal
    include_ext_api -- "calls into" --> gui_bui_shared
    include_ext_api -- "calls into" --> src_secure_fetch
    include_ext_api -- "calls into" --> include_http_cache
    include_ext_api -- "calls into" --> src_text_shape
    gui_bui_shared -- "calls into" --> src_tab_internal
    gui_bui_shared -- "calls into" --> src_frame_host
    gui_bui_shared -- "calls into" --> src_tab_parent
    gui_bui_shared -- "calls into" --> src_bui_addons
    gui_bui_shared -- "calls into" --> gui_bui_chrome
    gui_bui_shared -- "calls into" --> src_svg_render
    gui_bui_shared -- "calls into" --> include_mp4_remux
    gui_bui_shared -- "calls into" --> include_fb_panes
    gui_bui_shared -- "calls into" --> include_download
    gui_bui_shared -- "calls into" --> include_bui_window
    gui_bui_shared -- "calls into" --> src_shims_platform
    gui_bui_shared -- "calls into" --> src_page_view_internal
    gui_bui_shared -- "calls into" --> src_css_internal
    gui_bui_shared -- "calls into" --> include_ext_api
    gui_bui_shared -- "calls into" --> src_secure_fetch
    gui_bui_shared -- "calls into" --> include_http_cache
    gui_bui_shared -- "calls into" --> src_text_shape
    src_secure_fetch -- "calls into" --> src_tab_internal
    src_secure_fetch -- "calls into" --> include_bui_window
    src_secure_fetch -- "depends on" --> src_page_view_internal
    src_secure_fetch -- "calls into" --> src_css_internal
    src_secure_fetch -- "calls into" --> include_ext_api
    src_secure_fetch -- "calls into" --> gui_bui_shared
    src_secure_fetch -- "calls into" --> include_http_cache
    src_secure_fetch -- "calls into" --> src_text_shape
    include_http_cache -- "calls into" --> src_tab_internal
    include_http_cache -- "calls into" --> src_wa_nodes
    include_http_cache -- "calls into" --> include_bui_window
    include_http_cache -- "calls into" --> src_shims_platform
    include_http_cache -- "calls into" --> src_page_view_internal
    include_http_cache -- "calls into" --> src_css_internal
    include_http_cache -- "calls into" --> include_ext_api
    include_http_cache -- "calls into" --> gui_bui_shared
    include_http_cache -- "calls into" --> src_text_shape
    src_text_shape -- "calls into" --> src_tab_internal
    src_text_shape -- "calls into" --> src_tab_parent
    src_text_shape -- "calls into" --> src_bui_addons
    src_text_shape -- "calls into" --> gui_bui_chrome
    src_text_shape -- "calls into" --> include_bui_window
    src_text_shape -- "calls into" --> src_shims_platform
    src_text_shape -- "depends on" --> src_page_view_internal
    src_text_shape -- "calls into" --> src_css_internal
    src_text_shape -- "calls into" --> include_ext_api
    src_text_shape -- "calls into" --> gui_bui_shared
    click src_tab_internal href "./src_tab_internal.md" "Details"
    click include_bui_window href "./include_bui_window.md" "Details"
    click src_page_view_internal href "./src_page_view_internal.md" "Details"
    click src_css_internal href "./src_css_internal.md" "Details"
    click include_ext_api href "./include_ext_api.md" "Details"
    click gui_bui_shared href "./gui_bui_shared.md" "Details"
    click src_secure_fetch href "./src_secure_fetch.md" "Details"
    click include_http_cache href "./include_http_cache.md" "Details"
    click src_text_shape href "./src_text_shape.md" "Details"
    click src_frame_host href "./src_frame_host.md" "Details"
    click src_tab_parent href "./src_tab_parent.md" "Details"
    click src_bui_addons href "./src_bui_addons.md" "Details"
    click gui_bui_chrome href "./gui_bui_chrome.md" "Details"
    click src_svg_render href "./src_svg_render.md" "Details"
    click include_mp4_remux href "./include_mp4_remux.md" "Details"
    click src_wa_nodes href "./src_wa_nodes.md" "Details"
    click src_tab_child_ev href "./src_tab_child_ev.md" "Details"
    click include_fb_panes href "./include_fb_panes.md" "Details"
    click include_download href "./include_download.md" "Details"
    click include_media_probe href "./include_media_probe.md" "Details"
```

## Details

Static architecture map of 996 files (c, h, inc, js, py, sh) in 26 components: src: tab_internal, include: bui_window, src: page_view_internal, src: css_internal, include: ext_api, gui: bui_shared, src: secure_fetch, include: http_cache. Structure is extracted statically without LLM calls; component prose may be enriched locally.

### src: tab_internal (1)

src: tab_internal groups 139 files (c, h, inc) around FREEDOM_JS_SANDBOX_H, js_status, js_limits, max_source_bytes, js_context. Fuzzer for anchor (spec/anchor.md) and url_split_location: a hostile document x a

**Related Classes/Methods**:

- <a href="../include/js_sandbox.h#L2-L23">include/js_sandbox.h::FREEDOM_JS_SANDBOX_H</a>
- <a href="../include/js_sandbox.h#L24-L38">include/js_sandbox.h::js_status</a>
- <a href="../include/js_sandbox.h">include/js_sandbox.h::js_limits</a>
- <a href="../include/js_sandbox.h#L39-L46">include/js_sandbox.h::max_source_bytes</a>
- <a href="../include/js_sandbox.h">include/js_sandbox.h::js_context</a>
- <a href="../include/js_sandbox.h">include/js_sandbox.h::status</a>
- <a href="../include/js_sandbox.h#L49-L63">include/js_sandbox.h::js_result</a>
- <a href="../include/js_sandbox.h#L64-L65">include/js_sandbox.h::JS_LOC_FILE_MAX</a>

### include: bui_window (2)

include: bui_window groups 118 files (c, h) around FREEDOM_BUI_WINDOW_H, UI_TOOLBAR_H, UI_MARGIN, UI_BTN_LEFT, UI_BTN_MIDDLE. fuzz_blur_cache -- every answer of the cache equals a blur made from scratch...

**Related Classes/Methods**:

- <a href="../gui/bui_window.h#L7-L134">gui/bui_window.h::FREEDOM_BUI_WINDOW_H</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_TOOLBAR_H</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_MARGIN</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_BTN_LEFT</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_BTN_MIDDLE</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_ACTIVATION_MS</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_DBLCLICK_MS</a>
- <a href="../gui/bui_window.h#L141-L144">gui/bui_window.h::UI_BTN_RIGHT</a>

### src: page_view_internal (3)

src: page_view_internal groups 100 files (c, h) around FREEDOM_FLEX_LAYOUT_H, FX_MAX_ITEMS, fx_abspos_static, fx_justify, basis. Hostile box trees (any parent graph, cycles included) through the positioned paint

**Related Classes/Methods**:

- <a href="../include/flex_layout.h#L2-L27">include/flex_layout.h::FREEDOM_FLEX_LAYOUT_H</a>
- <a href="../include/flex_layout.h#L28-L36">include/flex_layout.h::FX_MAX_ITEMS</a>
- <a href="../include/flex_layout.h#L37-L39">include/flex_layout.h::fx_abspos_static</a>
- <a href="../include/flex_layout.h#L40-L50">include/flex_layout.h::fx_justify</a>
- <a href="../include/flex_layout.h">include/flex_layout.h::basis</a>
- <a href="../include/flex_layout.h#L51-L61">include/flex_layout.h::fx_item</a>
- <a href="../include/flex_layout.h#L62-L64">include/flex_layout.h::fx_hypothetical</a>
- <a href="../include/flex_layout.h">include/flex_layout.h::fx_result</a>

### src: css_internal (4)

src: css_internal groups 96 files (c, h) around FREEDOM_CSS_H, css_status, css_align, css_display, CSS_DISP_INLINE_OUTER. any grid: no crash, refusal leaves the cells alone, and between two plain neighbours...

**Related Classes/Methods**:

- <a href="../include/css.h#L2-L32">include/css.h::FREEDOM_CSS_H</a>
- <a href="../include/css.h#L33-L38">include/css.h::css_status</a>
- <a href="../include/css.h#L39-L46">include/css.h::css_align</a>
- <a href="../include/css.h#L47-L84">include/css.h::css_display</a>
- <a href="../include/css.h">include/css.h::CSS_DISP_INLINE_OUTER</a>
- <a href="../include/css.h#L86-L89">include/css.h::CSS_DISP_INNER_MASK</a>
- <a href="../include/css.h#L90-L91">include/css.h::CSS_DISP_LEGACY_BOX</a>
- <a href="../include/css.h#L92-L102">include/css.h::css_justify</a>

### include: ext_api (5)

include: ext_api groups 89 files (c, h) around FREEDOM_JSON_LITE_H, JSL_MAX_TEXT, JSL_MAX_NODES, JSL_MAX_NODES_LARGE, JSL_MAX_DEPTH. bookmark files of other browsers and the codec of the sealed file (spec/bookmarks.md).

**Related Classes/Methods**:

- <a href="../include/json_lite.h#L2-L17">include/json_lite.h::FREEDOM_JSON_LITE_H</a>
- <a href="../include/json_lite.h">include/json_lite.h::JSL_MAX_TEXT</a>
- <a href="../include/json_lite.h">include/json_lite.h::JSL_MAX_NODES</a>
- <a href="../include/json_lite.h">include/json_lite.h::JSL_MAX_NODES_LARGE</a>
- <a href="../include/json_lite.h#L21-L27">include/json_lite.h::JSL_MAX_DEPTH</a>
- <a href="../include/json_lite.h">include/json_lite.h::JSL_COMMENTS</a>
- <a href="../include/json_lite.h">include/json_lite.h::JSL_LARGE</a>
- <a href="../include/json_lite.h#L30-L34">include/json_lite.h::jsl_doc</a>

### gui: bui_shared (6)

gui: bui_shared groups 75 files (c, h) around FREEDOM_BUI_SHARED_H, now_ms, apply_theme, apply_zoom, fb_buffer_listener. libFuzzer harness for gtk_columns (spec/grid_tracks.md).

**Related Classes/Methods**:

- <a href="../gui/bui_shared.h#L7-L11">gui/bui_shared.h::FREEDOM_BUI_SHARED_H</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::now_ms</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::apply_theme</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::apply_zoom</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::fb_buffer_listener</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::ensure_buffer</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::read_file</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::read_file_bounded</a>

### src: secure_fetch (7)

src: secure_fetch groups 60 files (c, h) around FREEDOM_SECURE_FETCH_H, validators, sf_status, sf_policy, sf_chain_info. libFuzzer harness for hls (spec/hls.md): hostile playlist text, hostile

**Related Classes/Methods**:

- <a href="../include/secure_fetch.h#L2-L18">include/secure_fetch.h::FREEDOM_SECURE_FETCH_H</a>
- <a href="../include/secure_fetch.h#L19-L24">include/secure_fetch.h::validators</a>
- <a href="../include/secure_fetch.h#L25-L47">include/secure_fetch.h::sf_status</a>
- <a href="../include/secure_fetch.h#L48-L67">include/secure_fetch.h::sf_policy</a>
- <a href="../include/secure_fetch.h#L68-L76">include/secure_fetch.h::sf_chain_info</a>
- <a href="../include/secure_fetch.h#L77-L83">include/secure_fetch.h::sf_proxy_type</a>
- <a href="../include/secure_fetch.h">include/secure_fetch.h::SF_META_MAX</a>
- <a href="../include/secure_fetch.h#L85-L86">include/secure_fetch.h::SF_RESPONSE_HEADERS_MAX</a>

### include: http_cache (8)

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

### src: text_shape (9)

src: text_shape groups 31 files (c, h, inc) around FREEDOM_DATA_URL_H, allocation, du_status, DU_MAX_ENCODED_LEN, du_is_data_url. libFuzzer harness for the prefetch lookahead scanner (Hito 29).

**Related Classes/Methods**:

- <a href="../include/data_url.h#L2-L20">include/data_url.h::FREEDOM_DATA_URL_H</a>
- <a href="../include/data_url.h#L21-L26">include/data_url.h::allocation</a>
- <a href="../include/data_url.h#L27-L42">include/data_url.h::du_status</a>
- <a href="../include/data_url.h#L43-L45">include/data_url.h::DU_MAX_ENCODED_LEN</a>
- <a href="../include/data_url.h#L46-L58">include/data_url.h::du_is_data_url</a>
- <a href="../include/data_url.h#L59-L64">include/data_url.h::worker</a>
- <a href="../include/data_url.h#L65-L78">include/data_url.h::closed</a>
- <a href="../include/webfont.h#L2-L19">include/webfont.h::FREEDOM_WEBFONT_H</a>

### src: frame_host (10)

src: frame_host groups 30 files (c, h) around FREEDOM_CSP_H, csp_inline_attr_ok, csp_headers_inline_attr_ok, FREEDOM_SRI_H, SRI_REFUSED. csp: no crash; a policy added to a list never turns a refusal into a grant, and one...

**Related Classes/Methods**:

- <a href="../include/csp.h#L2-L15">include/csp.h::FREEDOM_CSP_H</a>
- <a href="../include/csp.h#L16-L18">include/csp.h::csp_inline_attr_ok</a>
- <a href="../include/csp.h#L19-L21">include/csp.h::csp_headers_inline_attr_ok</a>
- <a href="../include/sri.h#L2-L15">include/sri.h::FREEDOM_SRI_H</a>
- <a href="../include/sri.h#L16-L18">include/sri.h::SRI_REFUSED</a>
- <a href="../include/sri.h#L19-L21">include/sri.h::sri_hash_ok</a>
- <a href="../include/sri.h#L22-L24">include/sri.h::sri_ok</a>
- <a href="../include/sha2.h#L2-L15">include/sha2.h::FREEDOM_SHA2_H</a>

### src: tab_parent (11)

src: tab_parent groups 28 files (c, h) around FREEDOM_GL_WIRE_H, GLW_MAX_STREAM, GLW_MAX_ARGS, GLW_MAX_OBJECTS, GLW_MAX_DIM. fuzz_gl_wire -- hostile WebGL command streams (spec/webgl.md).

**Related Classes/Methods**:

- <a href="../include/gl_wire.h#L2-L18">include/gl_wire.h::FREEDOM_GL_WIRE_H</a>
- <a href="../include/gl_wire.h">include/gl_wire.h::GLW_MAX_STREAM</a>
- <a href="../include/gl_wire.h">include/gl_wire.h::GLW_MAX_ARGS</a>
- <a href="../include/gl_wire.h">include/gl_wire.h::GLW_MAX_OBJECTS</a>
- <a href="../include/gl_wire.h">include/gl_wire.h::GLW_MAX_DIM</a>
- <a href="../include/gl_wire.h">include/gl_wire.h::GLW_MAX_SHADER</a>
- <a href="../include/gl_wire.h">include/gl_wire.h::GLW_MAX_NAME</a>
- <a href="../include/gl_wire.h">include/gl_wire.h::GLW_MAX_BUFFER</a>

### src: bui_addons (12)

src: bui_addons groups 27 files (c, h) around FREEDOM_CHROME_LAYOUT_H, CHL_TABBAR_H, CHL_TOOLBAR_H, CHL_PAD, CHL_TAB_TOP_GAP. libFuzzer harness for chrome_layout (spec/chrome_layout.md): a hostile URL (a page

**Related Classes/Methods**:

- <a href="../include/chrome_layout.h#L2-L16">include/chrome_layout.h::FREEDOM_CHROME_LAYOUT_H</a>
- <a href="../include/chrome_layout.h">include/chrome_layout.h::CHL_TABBAR_H</a>
- <a href="../include/chrome_layout.h">include/chrome_layout.h::CHL_TOOLBAR_H</a>
- <a href="../include/chrome_layout.h">include/chrome_layout.h::CHL_PAD</a>
- <a href="../include/chrome_layout.h">include/chrome_layout.h::CHL_TAB_TOP_GAP</a>
- <a href="../include/chrome_layout.h">include/chrome_layout.h::CHL_TAB_MIN_W</a>
- <a href="../include/chrome_layout.h">include/chrome_layout.h::CHL_TAB_MAX_W</a>
- <a href="../include/chrome_layout.h">include/chrome_layout.h::CHL_TAB_GAP</a>

### gui: bui_chrome (13)

gui: bui_chrome groups 21 files (c, h) around FREEDOM_APP_MENU_H, AM_PANEL_W, AM_ROW_H, AM_ROW_MIN_H, AM_ZOOM_H. libFuzzer harness for app_menu (spec/app_menu.md): hostile geometry (window sizes,

**Related Classes/Methods**:

- <a href="../include/app_menu.h#L2-L14">include/app_menu.h::FREEDOM_APP_MENU_H</a>
- <a href="../include/app_menu.h">include/app_menu.h::AM_PANEL_W</a>
- <a href="../include/app_menu.h">include/app_menu.h::AM_ROW_H</a>
- <a href="../include/app_menu.h">include/app_menu.h::AM_ROW_MIN_H</a>
- <a href="../include/app_menu.h">include/app_menu.h::AM_ZOOM_H</a>
- <a href="../include/app_menu.h">include/app_menu.h::AM_SEP_H</a>
- <a href="../include/app_menu.h">include/app_menu.h::AM_PAD</a>
- <a href="../include/app_menu.h">include/app_menu.h::AM_GAP_Y</a>

### src: svg_render (14)

src: svg_render groups 21 files (c, h) around FREEDOM_IMAGE_DECODE_H, guards, img_format, img_status, img_pixels. poke_and_free: Touch every claimed pixel corner so the sanitizer flags an...

**Related Classes/Methods**:

- <a href="../include/image_decode.h#L2-L24">include/image_decode.h::FREEDOM_IMAGE_DECODE_H</a>
- <a href="../include/image_decode.h#L25-L32">include/image_decode.h::guards</a>
- <a href="../include/image_decode.h#L33-L40">include/image_decode.h::img_format</a>
- <a href="../include/image_decode.h#L41-L55">include/image_decode.h::img_status</a>
- <a href="../include/image_decode.h">include/image_decode.h::img_pixels</a>
- <a href="../include/image_decode.h#L56-L67">include/image_decode.h::width</a>
- <a href="../include/image_decode.h#L68-L71">include/image_decode.h::IMG_MAX_SCALE</a>
- <a href="../include/image_decode.h">include/image_decode.h::IMG_MAX_DIM</a>

### include: mp4_remux (15)

include: mp4_remux groups 14 files (c, h) around FREEDOM_MSE_STORE_H, MST_MAX_SEGS, MST_MAX_INITS, MST_MAX_INIT_BYTES, MST_MAX_BYTES_VIDEO.

**Related Classes/Methods**:

- <a href="../include/mse_store.h#L2-L16">include/mse_store.h::FREEDOM_MSE_STORE_H</a>
- <a href="../include/mse_store.h">include/mse_store.h::MST_MAX_SEGS</a>
- <a href="../include/mse_store.h">include/mse_store.h::MST_MAX_INITS</a>
- <a href="../include/mse_store.h">include/mse_store.h::MST_MAX_INIT_BYTES</a>
- <a href="../include/mse_store.h">include/mse_store.h::MST_MAX_BYTES_VIDEO</a>
- <a href="../include/mse_store.h#L21-L22">include/mse_store.h::MST_MAX_BYTES_AUDIO</a>
- <a href="../include/mse_store.h#L23-L24">include/mse_store.h::MST_GAP_US</a>
- <a href="../include/mse_store.h#L25-L26">include/mse_store.h::mst_init</a>

### src: wa_nodes (16)

src: wa_nodes groups 10 files (c, h) around FREEDOM_WEB_AUDIO_INTERNAL_H, Q, ch, wa_buf, silent. wad_log2: wa_dsp -- the arithmetic of web_audio (spec/web_audio.md): elementary...

**Related Classes/Methods**:

- <a href="../src/web_audio_internal.h#L2-L9">src/web_audio_internal.h::FREEDOM_WEB_AUDIO_INTERNAL_H</a>
- <a href="../src/web_audio_internal.h">src/web_audio_internal.h::Q</a>
- <a href="../src/web_audio_internal.h">src/web_audio_internal.h::ch</a>
- <a href="../src/web_audio_internal.h">src/web_audio_internal.h::wa_buf</a>
- <a href="../src/web_audio_internal.h">src/web_audio_internal.h::silent</a>
- <a href="../src/web_audio_internal.h">src/web_audio_internal.h::wa_bus</a>
- <a href="../src/web_audio_internal.h">src/web_audio_internal.h::v0_ok</a>
- <a href="../src/web_audio_internal.h">src/web_audio_internal.h::wa_ev</a>

### src: tab_child_ev (17)

src: tab_child_ev groups 9 files (c, h) around FREEDOM_WEBCRYPTO_H, WCR_MAX_SCALAR, WCR_MAX_POINT, WCR_MAX_DER, WCR_MAX_DIGEST. webcrypto (spec/webcrypto.md) over hostile key material and ciphertext -- what a page...

**Related Classes/Methods**:

- <a href="../include/webcrypto.h#L4-L13">include/webcrypto.h::FREEDOM_WEBCRYPTO_H</a>
- <a href="../include/webcrypto.h">include/webcrypto.h::WCR_MAX_SCALAR</a>
- <a href="../include/webcrypto.h">include/webcrypto.h::WCR_MAX_POINT</a>
- <a href="../include/webcrypto.h">include/webcrypto.h::WCR_MAX_DER</a>
- <a href="../include/webcrypto.h#L17-L18">include/webcrypto.h::WCR_MAX_DIGEST</a>
- <a href="../include/webcrypto.h">include/webcrypto.h::wcr_scalar_len</a>
- <a href="../include/webcrypto.h">include/webcrypto.h::wcr_point_len</a>
- <a href="../include/webcrypto.h#L21-L22">include/webcrypto.h::wcr_hash_len</a>

### include: fb_panes (18)

include: fb_panes groups 8 files (c, h) around FREEDOM_FB_PANES_H, fbp_tab, FBP_SELECTOR_MAX, FBP_EXPR_MAX, fbp_tab_label. The debugger's list of breakpoints crosses a pipe as text (spec/debugger.md): what is...

**Related Classes/Methods**:

- <a href="../include/fb_panes.h#L2-L16">include/fb_panes.h::FREEDOM_FB_PANES_H</a>
- <a href="../include/fb_panes.h#L17-L29">include/fb_panes.h::fbp_tab</a>
- <a href="../include/fb_panes.h">include/fb_panes.h::FBP_SELECTOR_MAX</a>
- <a href="../include/fb_panes.h#L31-L33">include/fb_panes.h::FBP_EXPR_MAX</a>
- <a href="../include/fb_panes.h#L34-L36">include/fb_panes.h::fbp_tab_label</a>
- <a href="../include/fb_panes.h#L37-L39">include/fb_panes.h::fbp_tab_from_name</a>
- <a href="../include/fb_panes.h#L40-L42">include/fb_panes.h::fbp_tab_wrap</a>
- <a href="../include/fb_panes.h#L43-L45">include/fb_panes.h::fbp_tab_span</a>

### include: download (19)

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

### include: media_probe (20)

include: media_probe groups 6 files (c, h) around FREEDOM_MEDIA_PROBE_H, MPR_MAX_DEPTH, MPR_MAX_BOXES, MPR_MAX_DIM, MPR_MAX_DURATION_S. mpra_probe: 1 when it is one of them, with *seconds its length (0 = unknown, may be...

**Related Classes/Methods**:

- <a href="../include/media_probe.h#L2-L15">include/media_probe.h::FREEDOM_MEDIA_PROBE_H</a>
- <a href="../include/media_probe.h">include/media_probe.h::MPR_MAX_DEPTH</a>
- <a href="../include/media_probe.h">include/media_probe.h::MPR_MAX_BOXES</a>
- <a href="../include/media_probe.h">include/media_probe.h::MPR_MAX_DIM</a>
- <a href="../include/media_probe.h#L19-L20">include/media_probe.h::MPR_MAX_DURATION_S</a>
- <a href="../include/media_probe.h">include/media_probe.h::mpr_container</a>
- <a href="../include/media_probe.h">include/media_probe.h::container</a>
- <a href="../include/media_probe.h#L23-L29">include/media_probe.h::mpr_info</a>

### tools (21)

tools groups 5 files (py) around start_display, one_run, main, phase_ms, one_page. guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls....

**Related Classes/Methods**:

- <a href="../tools/guitime.py#L34-L66">tools/guitime.py::start_display</a>
- <a href="../tools/guitime.py#L67-L95">tools/guitime.py::one_run</a>
- <a href="../tools/guitime.py#L96-L151">tools/guitime.py::main</a>
- <a href="../tools/guiscroll.py#L38-L47">tools/guiscroll.py::phase_ms</a>
- <a href="../tools/guiscroll.py#L48-L94">tools/guiscroll.py::one_page</a>
- <a href="../tools/guiscroll.py#L95-L148">tools/guiscroll.py::main</a>
- <a href="../tools/guiscroll.py#L149-L156">tools/guiscroll.py::procs_display</a>
- <a href="../tools/guishot.py#L47-L51">tools/guishot.py::xdo</a>

### include: sel_syntax (22)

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

### include: text_codec (23)

include: text_codec groups 4 files (c, h) around FREEDOM_TEXT_CODEC_H, tcd_encoding, tcd_status, ignore_bom, tcd_state. tcd_state: #ifndef FREEDOM_TEXT_CODEC_H #define FREEDOM_TEXT_CODEC_H #ifdef...

**Related Classes/Methods**:

- <a href="../include/text_codec.h#L6-L14">include/text_codec.h::FREEDOM_TEXT_CODEC_H</a>
- <a href="../include/text_codec.h">include/text_codec.h::tcd_encoding</a>
- <a href="../include/text_codec.h#L16-L18">include/text_codec.h::tcd_status</a>
- <a href="../include/text_codec.h">include/text_codec.h::ignore_bom</a>
- <a href="../include/text_codec.h#L19-L28">include/text_codec.h::tcd_state</a>
- <a href="../include/text_codec.h#L29-L35">include/text_codec.h::tcd_name</a>
- <a href="../include/text_codec.h#L36-L38">include/text_codec.h::tcd_scrub</a>
- <a href="../fuzz/fuzz_text_codec.c#L13-L27">fuzz/fuzz_text_codec.c::well_formed</a>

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

### src/shims: platform (25)

src/shims: platform groups 3 files (js) around fail, of, plain, platform, kind. Structured clone (HTML 2.7, spec/js_clone.md): one algorithm for structuredClone...

**Related Classes/Methods**:

- <a href="../src/shims/clone.js#L8-L10">src/shims/clone.js::fail</a>
- <a href="../src/shims/clone.js">src/shims/clone.js::of</a>
- <a href="../src/shims/clone.js#L12-L23">src/shims/clone.js::plain</a>
- <a href="../src/shims/clone.js#L24-L39">src/shims/clone.js::platform</a>
- <a href="../src/shims/clone.js#L40-L48">src/shims/clone.js::kind</a>
- <a href="../src/shims/clone.js#L49-L62">src/shims/clone.js::transfers</a>
- <a href="../src/shims/clone.js#L63-L68">src/shims/clone.js::clone</a>
- <a href="../src/shims/clone.js">src/shims/clone.js::put</a>

### src/shims: members (26)

src/shims: members groups 2 files (js) around allowed, fire, top, refuse, laid. The Fullscreen API's page half (spec/fullscreen.md).

**Related Classes/Methods**:

- <a href="../src/shims/fullscreen.js#L10-L12">src/shims/fullscreen.js::allowed</a>
- <a href="../src/shims/fullscreen.js">src/shims/fullscreen.js::fire</a>
- <a href="../src/shims/fullscreen.js#L14-L16">src/shims/fullscreen.js::top</a>
- <a href="../src/shims/fullscreen.js#L17-L19">src/shims/fullscreen.js::refuse</a>
- <a href="../src/shims/fullscreen.js#L20-L23">src/shims/fullscreen.js::laid</a>
- <a href="../src/shims/fullscreen.js#L24-L30">src/shims/fullscreen.js::enter</a>
- <a href="../src/shims/fullscreen.js#L31-L44">src/shims/fullscreen.js::left</a>
- <a href="../src/shims/fullscreen.js#L45-L52">src/shims/fullscreen.js::requestFullscreen</a>
