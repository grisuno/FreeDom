```mermaid
graph LR
    src_tab_internal["src: tab_internal"]
    include_bui_window["include: bui_window"]
    src_css_internal["src: css_internal"]
    src_page_view_internal["src: page_view_internal"]
    src_ext_api["src: ext_api"]
    src_secure_fetch["src: secure_fetch"]
    gui["gui"]
    include_bui_settings["include: bui_settings"]
    src_page_view["src: page_view"]
    include_http_cache["include: http_cache"]
    include_bui_chrome["include: bui_chrome"]
    src_svg_render["src: svg_render"]
    src_mse_player["src: mse_player"]
    src_tab_parent["src: tab_parent"]
    src_js_crypto["src: js_crypto"]
    include_download["include: download"]
    include_fb_cmdline["include: fb_cmdline"]
    include_media_probe["include: media_probe"]
    include_sel_syntax["include: sel_syntax"]
    include_text_codec["include: text_codec"]
    tools["tools"]
    include_sha2["include: sha2"]
    include_subreq_batch["include: subreq_batch"]
    src_tab_internal -- "calls into" --> include_bui_chrome
    src_tab_internal -- "calls into" --> src_svg_render
    src_tab_internal -- "calls into" --> src_mse_player
    src_tab_internal -- "calls into" --> src_tab_parent
    src_tab_internal -- "calls into" --> src_js_crypto
    src_tab_internal -- "depends on" --> include_fb_cmdline
    src_tab_internal -- "calls into" --> include_media_probe
    src_tab_internal -- "calls into" --> include_sel_syntax
    src_tab_internal -- "calls into" --> include_bui_window
    src_tab_internal -- "calls into" --> include_text_codec
    src_tab_internal -- "calls into" --> include_sha2
    src_tab_internal -- "depends on" --> include_subreq_batch
    src_tab_internal -- "calls into" --> src_css_internal
    src_tab_internal -- "calls into" --> src_page_view_internal
    src_tab_internal -- "calls into" --> src_ext_api
    src_tab_internal -- "calls into" --> src_secure_fetch
    src_tab_internal -- "calls into" --> gui
    src_tab_internal -- "calls into" --> include_bui_settings
    src_tab_internal -- "calls into" --> src_page_view
    include_http_cache -- "calls into" --> src_tab_internal
    include_http_cache -- "calls into" --> include_bui_chrome
    include_http_cache -- "calls into" --> include_bui_window
    include_http_cache -- "calls into" --> src_css_internal
    include_http_cache -- "calls into" --> src_page_view_internal
    include_http_cache -- "calls into" --> src_ext_api
    include_http_cache -- "calls into" --> gui
    include_http_cache -- "calls into" --> include_bui_settings
    include_http_cache -- "calls into" --> src_page_view
    include_bui_chrome -- "calls into" --> src_tab_internal
    include_bui_chrome -- "calls into" --> src_mse_player
    include_bui_chrome -- "calls into" --> src_css_internal
    include_bui_chrome -- "calls into" --> src_page_view_internal
    include_bui_chrome -- "calls into" --> src_ext_api
    include_bui_chrome -- "depends on" --> src_secure_fetch
    include_bui_chrome -- "calls into" --> include_bui_settings
    include_bui_chrome -- "calls into" --> src_page_view
    src_svg_render -- "calls into" --> src_tab_internal
    src_svg_render -- "calls into" --> include_bui_chrome
    src_svg_render -- "calls into" --> src_tab_parent
    src_svg_render -- "calls into" --> src_js_crypto
    src_svg_render -- "calls into" --> include_bui_window
    src_svg_render -- "calls into" --> src_css_internal
    src_svg_render -- "calls into" --> src_page_view_internal
    src_svg_render -- "calls into" --> src_ext_api
    src_svg_render -- "calls into" --> gui
    src_svg_render -- "calls into" --> include_bui_settings
    src_svg_render -- "calls into" --> src_page_view
    src_mse_player -- "calls into" --> src_tab_internal
    src_mse_player -- "calls into" --> include_bui_chrome
    src_mse_player -- "calls into" --> src_tab_parent
    src_mse_player -- "calls into" --> src_css_internal
    src_mse_player -- "calls into" --> src_page_view_internal
    src_mse_player -- "calls into" --> src_ext_api
    src_mse_player -- "calls into" --> gui
    src_tab_parent -- "calls into" --> src_tab_internal
    src_tab_parent -- "calls into" --> include_bui_chrome
    src_tab_parent -- "calls into" --> src_svg_render
    src_tab_parent -- "calls into" --> include_bui_window
    src_tab_parent -- "calls into" --> src_css_internal
    src_tab_parent -- "calls into" --> src_page_view_internal
    src_tab_parent -- "calls into" --> src_ext_api
    src_tab_parent -- "calls into" --> src_secure_fetch
    src_tab_parent -- "calls into" --> include_bui_settings
    src_tab_parent -- "calls into" --> src_page_view
    src_js_crypto -- "calls into" --> src_tab_internal
    src_js_crypto -- "calls into" --> src_svg_render
    src_js_crypto -- "calls into" --> src_tab_parent
    src_js_crypto -- "calls into" --> include_bui_window
    src_js_crypto -- "calls into" --> src_css_internal
    src_js_crypto -- "calls into" --> src_page_view_internal
    src_js_crypto -- "calls into" --> src_ext_api
    src_js_crypto -- "calls into" --> include_bui_settings
    src_js_crypto -- "calls into" --> src_page_view
    include_download -- "calls into" --> src_tab_internal
    include_download -- "calls into" --> src_css_internal
    include_download -- "calls into" --> src_page_view_internal
    include_download -- "calls into" --> src_ext_api
    include_fb_cmdline -- "depends on" --> src_tab_internal
    include_fb_cmdline -- "calls into" --> include_bui_window
    include_fb_cmdline -- "calls into" --> src_css_internal
    include_fb_cmdline -- "calls into" --> src_page_view_internal
    include_fb_cmdline -- "calls into" --> src_ext_api
    include_fb_cmdline -- "calls into" --> src_secure_fetch
    include_fb_cmdline -- "calls into" --> include_bui_settings
    include_fb_cmdline -- "calls into" --> src_page_view
    include_media_probe -- "calls into" --> src_page_view_internal
    include_sel_syntax -- "calls into" --> src_page_view_internal
    include_bui_window -- "calls into" --> src_tab_internal
    include_bui_window -- "depends on" --> include_http_cache
    include_bui_window -- "calls into" --> include_bui_chrome
    include_bui_window -- "depends on" --> src_svg_render
    include_bui_window -- "depends on" --> src_mse_player
    include_bui_window -- "calls into" --> src_tab_parent
    include_bui_window -- "calls into" --> src_js_crypto
    include_bui_window -- "depends on" --> include_download
    include_bui_window -- "depends on" --> include_fb_cmdline
    include_bui_window -- "calls into" --> include_text_codec
    include_bui_window -- "calls into" --> src_css_internal
    include_bui_window -- "calls into" --> src_page_view_internal
    include_bui_window -- "calls into" --> src_ext_api
    include_bui_window -- "depends on" --> src_secure_fetch
    include_bui_window -- "calls into" --> gui
    include_bui_window -- "depends on" --> include_bui_settings
    include_bui_window -- "calls into" --> src_page_view
    include_text_codec -- "calls into" --> src_page_view_internal
    include_text_codec -- "calls into" --> src_ext_api
    tools -- "calls into" --> src_tab_internal
    tools -- "calls into" --> src_mse_player
    tools -- "calls into" --> include_download
    tools -- "calls into" --> src_secure_fetch
    tools -- "calls into" --> gui
    include_sha2 -- "calls into" --> src_page_view_internal
    include_subreq_batch -- "calls into" --> include_bui_window
    include_subreq_batch -- "calls into" --> src_page_view_internal
    include_subreq_batch -- "calls into" --> src_ext_api
    src_css_internal -- "calls into" --> src_tab_internal
    src_css_internal -- "calls into" --> include_http_cache
    src_css_internal -- "calls into" --> src_svg_render
    src_css_internal -- "calls into" --> src_mse_player
    src_css_internal -- "calls into" --> include_bui_window
    src_css_internal -- "calls into" --> src_page_view_internal
    src_css_internal -- "calls into" --> src_ext_api
    src_css_internal -- "calls into" --> src_secure_fetch
    src_css_internal -- "calls into" --> gui
    src_css_internal -- "calls into" --> src_page_view
    src_page_view_internal -- "calls into" --> src_tab_internal
    src_page_view_internal -- "calls into" --> include_http_cache
    src_page_view_internal -- "calls into" --> include_bui_chrome
    src_page_view_internal -- "calls into" --> src_svg_render
    src_page_view_internal -- "calls into" --> src_mse_player
    src_page_view_internal -- "calls into" --> src_tab_parent
    src_page_view_internal -- "calls into" --> src_js_crypto
    src_page_view_internal -- "calls into" --> include_download
    src_page_view_internal -- "calls into" --> include_fb_cmdline
    src_page_view_internal -- "calls into" --> include_bui_window
    src_page_view_internal -- "calls into" --> src_css_internal
    src_page_view_internal -- "calls into" --> src_ext_api
    src_page_view_internal -- "calls into" --> src_secure_fetch
    src_page_view_internal -- "calls into" --> gui
    src_page_view_internal -- "calls into" --> include_bui_settings
    src_page_view_internal -- "calls into" --> src_page_view
    src_ext_api -- "calls into" --> src_tab_internal
    src_ext_api -- "calls into" --> include_http_cache
    src_ext_api -- "calls into" --> include_bui_chrome
    src_ext_api -- "calls into" --> src_svg_render
    src_ext_api -- "calls into" --> src_tab_parent
    src_ext_api -- "calls into" --> include_bui_window
    src_ext_api -- "calls into" --> src_css_internal
    src_ext_api -- "calls into" --> src_page_view_internal
    src_ext_api -- "calls into" --> src_secure_fetch
    src_ext_api -- "calls into" --> gui
    src_ext_api -- "calls into" --> include_bui_settings
    src_ext_api -- "calls into" --> src_page_view
    src_secure_fetch -- "calls into" --> src_tab_internal
    src_secure_fetch -- "calls into" --> include_http_cache
    src_secure_fetch -- "calls into" --> include_bui_chrome
    src_secure_fetch -- "calls into" --> src_svg_render
    src_secure_fetch -- "calls into" --> src_mse_player
    src_secure_fetch -- "calls into" --> include_bui_window
    src_secure_fetch -- "calls into" --> src_css_internal
    src_secure_fetch -- "calls into" --> src_page_view_internal
    src_secure_fetch -- "calls into" --> src_ext_api
    src_secure_fetch -- "calls into" --> gui
    src_secure_fetch -- "calls into" --> src_page_view
    gui -- "calls into" --> src_tab_internal
    gui -- "calls into" --> include_http_cache
    gui -- "calls into" --> include_bui_chrome
    gui -- "calls into" --> src_svg_render
    gui -- "calls into" --> src_mse_player
    gui -- "calls into" --> src_tab_parent
    gui -- "calls into" --> include_download
    gui -- "calls into" --> include_bui_window
    gui -- "calls into" --> src_css_internal
    gui -- "calls into" --> src_page_view_internal
    gui -- "calls into" --> src_ext_api
    gui -- "calls into" --> src_secure_fetch
    gui -- "calls into" --> include_bui_settings
    gui -- "calls into" --> src_page_view
    include_bui_settings -- "calls into" --> src_tab_internal
    include_bui_settings -- "calls into" --> include_bui_chrome
    include_bui_settings -- "calls into" --> src_mse_player
    include_bui_settings -- "calls into" --> include_bui_window
    include_bui_settings -- "calls into" --> src_css_internal
    include_bui_settings -- "calls into" --> src_page_view_internal
    include_bui_settings -- "calls into" --> src_ext_api
    include_bui_settings -- "calls into" --> gui
    include_bui_settings -- "calls into" --> src_page_view
    src_page_view -- "calls into" --> src_tab_internal
    src_page_view -- "calls into" --> include_bui_chrome
    src_page_view -- "depends on" --> src_svg_render
    src_page_view -- "calls into" --> src_tab_parent
    src_page_view -- "calls into" --> include_bui_window
    src_page_view -- "calls into" --> src_css_internal
    src_page_view -- "calls into" --> src_page_view_internal
    src_page_view -- "calls into" --> src_ext_api
    src_page_view -- "calls into" --> include_bui_settings
    click src_tab_internal href "./src_tab_internal.md" "Details"
    click include_bui_window href "./include_bui_window.md" "Details"
    click src_css_internal href "./src_css_internal.md" "Details"
    click src_page_view_internal href "./src_page_view_internal.md" "Details"
    click src_ext_api href "./src_ext_api.md" "Details"
    click src_secure_fetch href "./src_secure_fetch.md" "Details"
    click gui href "./gui.md" "Details"
    click include_bui_settings href "./include_bui_settings.md" "Details"
    click src_page_view href "./src_page_view.md" "Details"
    click include_http_cache href "./include_http_cache.md" "Details"
    click include_bui_chrome href "./include_bui_chrome.md" "Details"
    click src_svg_render href "./src_svg_render.md" "Details"
    click src_mse_player href "./src_mse_player.md" "Details"
    click src_tab_parent href "./src_tab_parent.md" "Details"
    click src_js_crypto href "./src_js_crypto.md" "Details"
    click include_download href "./include_download.md" "Details"
    click include_fb_cmdline href "./include_fb_cmdline.md" "Details"
```

## Details

Static architecture map of 827 files (c, h, inc, js, py, sh) in 23 components: src: tab_internal, include: bui_window, src: css_internal, src: page_view_internal, src: ext_api, src: secure_fetch, gui, include: bui_settings. Structure is extracted statically without LLM calls; component prose may be enriched locally.

### src: tab_internal (1)

src: tab_internal groups 123 files (c, h, inc) around FREEDOM_JS_SANDBOX_H, js_status, js_limits, max_source_bytes, js_context. Fuzzer for anchor (spec/anchor.md) and url_split_location: a hostile document x a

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

include: bui_window groups 117 files (c, h) around FREEDOM_BUI_WINDOW_H, painter, UI_TOOLBAR_H, UI_MARGIN, UI_BTN_LEFT. fuzz_blur_cache -- every answer of the cache equals a blur made from scratch...

**Related Classes/Methods**:

- <a href="../gui/bui_window.h#L7-L129">gui/bui_window.h::FREEDOM_BUI_WINDOW_H</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::painter</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_TOOLBAR_H</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_MARGIN</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_BTN_LEFT</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_BTN_MIDDLE</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_ACTIVATION_MS</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_DBLCLICK_MS</a>

### src: css_internal (3)

src: css_internal groups 82 files (c, h) around FREEDOM_CSS_H, css_status, css_align, css_display, CSS_DISP_INLINE_OUTER. any grid: no crash, refusal leaves the cells alone, and between two plain neighbours...

**Related Classes/Methods**:

- <a href="../include/css.h#L2-L29">include/css.h::FREEDOM_CSS_H</a>
- <a href="../include/css.h#L30-L35">include/css.h::css_status</a>
- <a href="../include/css.h#L36-L43">include/css.h::css_align</a>
- <a href="../include/css.h#L44-L81">include/css.h::css_display</a>
- <a href="../include/css.h">include/css.h::CSS_DISP_INLINE_OUTER</a>
- <a href="../include/css.h#L83-L86">include/css.h::CSS_DISP_INNER_MASK</a>
- <a href="../include/css.h#L87-L88">include/css.h::CSS_DISP_LEGACY_BOX</a>
- <a href="../include/css.h#L89-L99">include/css.h::css_justify</a>

### src: page_view_internal (4)

src: page_view_internal groups 77 files (c, h) around FREEDOM_PAGE_VIEW_H, PV_ADOPTED_MARK, pv_status, PV_BSHADOW_LAYERS, PV_CAPTION_TOP. Hostile box trees (any parent graph, cycles included) through the positioned paint

**Related Classes/Methods**:

- <a href="../include/page_view.h#L2-L13">include/page_view.h::FREEDOM_PAGE_VIEW_H</a>
- <a href="../include/page_view.h#L14-L38">include/page_view.h::PV_ADOPTED_MARK</a>
- <a href="../include/page_view.h#L39-L48">include/page_view.h::pv_status</a>
- <a href="../include/page_view.h#L49-L51">include/page_view.h::PV_BSHADOW_LAYERS</a>
- <a href="../include/page_view.h">include/page_view.h::PV_CAPTION_TOP</a>
- <a href="../include/page_view.h#L53-L54">include/page_view.h::PV_CAPTION_BOTTOM</a>
- <a href="../include/page_view.h">include/page_view.h::PV_MAUTO_LEFT</a>
- <a href="../include/page_view.h#L56-L57">include/page_view.h::PV_MAUTO_RIGHT</a>

### src: ext_api (5)

src: ext_api groups 58 files (c, h) around FREEDOM_JSON_LITE_H, JSL_MAX_TEXT, JSL_MAX_NODES, JSL_MAX_NODES_LARGE, JSL_MAX_DEPTH. ref_glob: #include <stdint.h> #include <stdlib.h> #include <string.h> #include "dnr.h"...

**Related Classes/Methods**:

- <a href="../include/json_lite.h#L2-L17">include/json_lite.h::FREEDOM_JSON_LITE_H</a>
- <a href="../include/json_lite.h">include/json_lite.h::JSL_MAX_TEXT</a>
- <a href="../include/json_lite.h">include/json_lite.h::JSL_MAX_NODES</a>
- <a href="../include/json_lite.h">include/json_lite.h::JSL_MAX_NODES_LARGE</a>
- <a href="../include/json_lite.h#L21-L27">include/json_lite.h::JSL_MAX_DEPTH</a>
- <a href="../include/json_lite.h">include/json_lite.h::JSL_COMMENTS</a>
- <a href="../include/json_lite.h">include/json_lite.h::JSL_LARGE</a>
- <a href="../include/json_lite.h#L30-L34">include/json_lite.h::jsl_doc</a>

### src: secure_fetch (6)

src: secure_fetch groups 49 files (c, h) around FREEDOM_SECURE_FETCH_H, validators, sf_status, sf_policy, sf_chain_info. libFuzzer harness for hls (spec/hls.md): hostile playlist text, hostile

**Related Classes/Methods**:

- <a href="../include/secure_fetch.h#L2-L18">include/secure_fetch.h::FREEDOM_SECURE_FETCH_H</a>
- <a href="../include/secure_fetch.h#L19-L24">include/secure_fetch.h::validators</a>
- <a href="../include/secure_fetch.h#L25-L47">include/secure_fetch.h::sf_status</a>
- <a href="../include/secure_fetch.h#L48-L67">include/secure_fetch.h::sf_policy</a>
- <a href="../include/secure_fetch.h#L68-L76">include/secure_fetch.h::sf_chain_info</a>
- <a href="../include/secure_fetch.h#L77-L83">include/secure_fetch.h::sf_proxy_type</a>
- <a href="../include/secure_fetch.h">include/secure_fetch.h::SF_META_MAX</a>
- <a href="../include/secure_fetch.h#L85-L86">include/secure_fetch.h::SF_RESPONSE_HEADERS_MAX</a>

### gui (7)

gui groups 48 files (c, h) around FREEDOM_BUI_SHARED_H, now_ms, apply_theme, apply_zoom, fb_buffer_listener. libFuzzer harness for gtk_columns (spec/grid_tracks.md).

**Related Classes/Methods**:

- <a href="../gui/bui_shared.h#L7-L10">gui/bui_shared.h::FREEDOM_BUI_SHARED_H</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::now_ms</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::apply_theme</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::apply_zoom</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::fb_buffer_listener</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::ensure_buffer</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::read_file</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::read_file_bounded</a>

### include: bui_settings (8)

include: bui_settings groups 37 files (c, h) around FREEDOM_INNER_SCROLL_H, ISC_MAX, ISC_THUMB_MIN, node, isc_entry. pos: define SNAP_MAX 512

**Related Classes/Methods**:

- <a href="../include/inner_scroll.h#L2-L18">include/inner_scroll.h::FREEDOM_INNER_SCROLL_H</a>
- <a href="../include/inner_scroll.h">include/inner_scroll.h::ISC_MAX</a>
- <a href="../include/inner_scroll.h">include/inner_scroll.h::ISC_THUMB_MIN</a>
- <a href="../include/inner_scroll.h">include/inner_scroll.h::node</a>
- <a href="../include/inner_scroll.h">include/inner_scroll.h::isc_entry</a>
- <a href="../include/inner_scroll.h">include/inner_scroll.h::e</a>
- <a href="../include/inner_scroll.h#L24-L29">include/inner_scroll.h::isc_table</a>
- <a href="../include/inner_scroll.h">include/inner_scroll.h::isc_clear</a>

### src: page_view (9)

src: page_view groups 36 files (c, h, inc) around FREEDOM_WEBFONT_H, WF_FAMILY_MAX, WF_URL_MAX, WF_FORMAT_MAX, WF_MAX_REFS. fuzz_css_import -- hostile stylesheet text through the @import prelude reader

**Related Classes/Methods**:

- <a href="../include/webfont.h#L2-L19">include/webfont.h::FREEDOM_WEBFONT_H</a>
- <a href="../include/webfont.h">include/webfont.h::WF_FAMILY_MAX</a>
- <a href="../include/webfont.h">include/webfont.h::WF_URL_MAX</a>
- <a href="../include/webfont.h">include/webfont.h::WF_FORMAT_MAX</a>
- <a href="../include/webfont.h">include/webfont.h::WF_MAX_REFS</a>
- <a href="../include/webfont.h">include/webfont.h::WF_MAX_FACE_BYTES</a>
- <a href="../include/webfont.h#L25-L28">include/webfont.h::WF_MAX_TOTAL_BYTES</a>
- <a href="../include/webfont.h">include/webfont.h::WF_DATA_URL_MAX</a>

### include: http_cache (10)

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

### include: bui_chrome (11)

include: bui_chrome groups 25 files (c, h) around FREEDOM_CHROME_LAYOUT_H, CHL_TABBAR_H, CHL_TOOLBAR_H, CHL_PAD, CHL_TAB_TOP_GAP. libFuzzer harness for app_menu (spec/app_menu.md): hostile geometry (window sizes,

**Related Classes/Methods**:

- <a href="../include/chrome_layout.h#L2-L16">include/chrome_layout.h::FREEDOM_CHROME_LAYOUT_H</a>
- <a href="../include/chrome_layout.h">include/chrome_layout.h::CHL_TABBAR_H</a>
- <a href="../include/chrome_layout.h">include/chrome_layout.h::CHL_TOOLBAR_H</a>
- <a href="../include/chrome_layout.h">include/chrome_layout.h::CHL_PAD</a>
- <a href="../include/chrome_layout.h">include/chrome_layout.h::CHL_TAB_TOP_GAP</a>
- <a href="../include/chrome_layout.h">include/chrome_layout.h::CHL_TAB_MIN_W</a>
- <a href="../include/chrome_layout.h">include/chrome_layout.h::CHL_TAB_MAX_W</a>
- <a href="../include/chrome_layout.h">include/chrome_layout.h::CHL_TAB_GAP</a>

### src: svg_render (12)

src: svg_render groups 24 files (c, h) around FREEDOM_IMAGE_DECODE_H, guards, img_format, img_status, img_pixels. poke_and_free: Touch every claimed pixel corner so the sanitizer flags an...

**Related Classes/Methods**:

- <a href="../include/image_decode.h#L2-L24">include/image_decode.h::FREEDOM_IMAGE_DECODE_H</a>
- <a href="../include/image_decode.h#L25-L32">include/image_decode.h::guards</a>
- <a href="../include/image_decode.h#L33-L40">include/image_decode.h::img_format</a>
- <a href="../include/image_decode.h#L41-L55">include/image_decode.h::img_status</a>
- <a href="../include/image_decode.h">include/image_decode.h::img_pixels</a>
- <a href="../include/image_decode.h#L56-L66">include/image_decode.h::width</a>
- <a href="../include/image_decode.h#L67-L70">include/image_decode.h::IMG_MAX_SCALE</a>
- <a href="../include/image_decode.h">include/image_decode.h::IMG_MAX_DIM</a>

### src: mse_player (13)

src: mse_player groups 24 files (c, h) around FREEDOM_MSE_STORE_H, MST_MAX_SEGS, MST_MAX_INITS, MST_MAX_INIT_BYTES, MST_MAX_BYTES_VIDEO. fuzz_media_convert -- one converter across frames of hostile geometry and pixel format

**Related Classes/Methods**:

- <a href="../include/mse_store.h#L2-L16">include/mse_store.h::FREEDOM_MSE_STORE_H</a>
- <a href="../include/mse_store.h">include/mse_store.h::MST_MAX_SEGS</a>
- <a href="../include/mse_store.h">include/mse_store.h::MST_MAX_INITS</a>
- <a href="../include/mse_store.h">include/mse_store.h::MST_MAX_INIT_BYTES</a>
- <a href="../include/mse_store.h">include/mse_store.h::MST_MAX_BYTES_VIDEO</a>
- <a href="../include/mse_store.h#L21-L22">include/mse_store.h::MST_MAX_BYTES_AUDIO</a>
- <a href="../include/mse_store.h#L23-L24">include/mse_store.h::MST_GAP_US</a>
- <a href="../include/mse_store.h">include/mse_store.h::mst_init</a>

### src: tab_parent (14)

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

### src: js_crypto (15)

src: js_crypto groups 9 files (c, h) around FREEDOM_WEBCRYPTO_H, WCR_MAX_SCALAR, WCR_MAX_POINT, WCR_MAX_DER, WCR_MAX_DIGEST. webcrypto (spec/webcrypto.md) over hostile key material and ciphertext -- what a page...

**Related Classes/Methods**:

- <a href="../include/webcrypto.h#L4-L13">include/webcrypto.h::FREEDOM_WEBCRYPTO_H</a>
- <a href="../include/webcrypto.h">include/webcrypto.h::WCR_MAX_SCALAR</a>
- <a href="../include/webcrypto.h">include/webcrypto.h::WCR_MAX_POINT</a>
- <a href="../include/webcrypto.h">include/webcrypto.h::WCR_MAX_DER</a>
- <a href="../include/webcrypto.h#L17-L18">include/webcrypto.h::WCR_MAX_DIGEST</a>
- <a href="../include/webcrypto.h">include/webcrypto.h::wcr_scalar_len</a>
- <a href="../include/webcrypto.h">include/webcrypto.h::wcr_point_len</a>
- <a href="../include/webcrypto.h#L21-L22">include/webcrypto.h::wcr_hash_len</a>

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

### include: fb_cmdline (17)

include: fb_cmdline groups 7 files (c, h) around FREEDOM_FB_PANES_H, fbp_tab, FBP_SELECTOR_MAX, FBP_EXPR_MAX, fbp_tab_label. LLVMFuzzerTestOneInput: include <stdint.h> include <stdlib.h> include <string.h>...

**Related Classes/Methods**:

- <a href="../include/fb_panes.h#L2-L16">include/fb_panes.h::FREEDOM_FB_PANES_H</a>
- <a href="../include/fb_panes.h#L17-L29">include/fb_panes.h::fbp_tab</a>
- <a href="../include/fb_panes.h">include/fb_panes.h::FBP_SELECTOR_MAX</a>
- <a href="../include/fb_panes.h#L31-L33">include/fb_panes.h::FBP_EXPR_MAX</a>
- <a href="../include/fb_panes.h#L34-L36">include/fb_panes.h::fbp_tab_label</a>
- <a href="../include/fb_panes.h#L37-L39">include/fb_panes.h::fbp_tab_from_name</a>
- <a href="../include/fb_panes.h#L40-L42">include/fb_panes.h::fbp_tab_wrap</a>
- <a href="../include/fb_panes.h#L43-L45">include/fb_panes.h::fbp_tab_span</a>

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

### include: text_codec (20)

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

### tools (21)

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

### include: sha2 (22)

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

### include: subreq_batch (23)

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
