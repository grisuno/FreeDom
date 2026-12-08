```mermaid
graph LR
    include_tab["include: tab"]
    src_tab_internal["src: tab_internal"]
    src_css_internal["src: css_internal"]
    src_text_shape["src: text_shape"]
    src_page_view_internal["src: page_view_internal"]
    include_bui_chrome["include: bui_chrome"]
    include_http_cache["include: http_cache"]
    include_freedom_config["include: freedom_config"]
    include_secure_fetch["include: secure_fetch"]
    gui["gui"]
    include_browser["include: browser"]
    src_media_decoder["src: media_decoder"]
    include_download["include: download"]
    include_fb_cmdline["include: fb_cmdline"]
    include_pres_hints["include: pres_hints"]
    include_media_probe["include: media_probe"]
    tools["tools"]
    include_sha2["include: sha2"]
    include_subreq_batch["include: subreq_batch"]
    include_tab -- "calls into" --> gui
    include_tab -- "depends on" --> include_browser
    include_tab -- "depends on" --> src_media_decoder
    include_tab -- "depends on" --> include_download
    include_tab -- "calls into" --> include_fb_cmdline
    include_tab -- "depends on" --> include_pres_hints
    include_tab -- "calls into" --> src_tab_internal
    include_tab -- "calls into" --> src_css_internal
    include_tab -- "depends on" --> src_text_shape
    include_tab -- "depends on" --> src_page_view_internal
    include_tab -- "calls into" --> include_bui_chrome
    include_tab -- "depends on" --> include_http_cache
    include_tab -- "calls into" --> include_freedom_config
    include_tab -- "depends on" --> include_secure_fetch
    gui -- "calls into" --> include_tab
    gui -- "calls into" --> include_browser
    gui -- "calls into" --> src_media_decoder
    gui -- "calls into" --> include_download
    gui -- "calls into" --> include_pres_hints
    gui -- "calls into" --> src_tab_internal
    gui -- "calls into" --> src_css_internal
    gui -- "calls into" --> src_text_shape
    gui -- "calls into" --> src_page_view_internal
    gui -- "calls into" --> include_bui_chrome
    gui -- "calls into" --> include_http_cache
    gui -- "calls into" --> include_freedom_config
    gui -- "calls into" --> include_secure_fetch
    include_browser -- "calls into" --> include_tab
    include_browser -- "calls into" --> gui
    include_browser -- "calls into" --> include_download
    include_browser -- "calls into" --> include_fb_cmdline
    include_browser -- "calls into" --> src_tab_internal
    include_browser -- "calls into" --> src_css_internal
    include_browser -- "calls into" --> src_text_shape
    include_browser -- "calls into" --> src_page_view_internal
    include_browser -- "calls into" --> include_bui_chrome
    include_browser -- "calls into" --> include_freedom_config
    include_browser -- "depends on" --> include_secure_fetch
    src_media_decoder -- "calls into" --> include_tab
    src_media_decoder -- "calls into" --> gui
    src_media_decoder -- "calls into" --> include_browser
    src_media_decoder -- "calls into" --> include_fb_cmdline
    src_media_decoder -- "calls into" --> src_tab_internal
    src_media_decoder -- "calls into" --> src_css_internal
    src_media_decoder -- "calls into" --> src_text_shape
    src_media_decoder -- "calls into" --> src_page_view_internal
    src_media_decoder -- "calls into" --> include_bui_chrome
    src_media_decoder -- "calls into" --> include_freedom_config
    include_download -- "calls into" --> gui
    include_download -- "calls into" --> include_fb_cmdline
    include_download -- "calls into" --> src_tab_internal
    include_download -- "calls into" --> src_css_internal
    include_download -- "calls into" --> include_freedom_config
    include_fb_cmdline -- "calls into" --> include_tab
    include_fb_cmdline -- "calls into" --> src_tab_internal
    include_fb_cmdline -- "calls into" --> src_css_internal
    include_fb_cmdline -- "calls into" --> src_text_shape
    include_fb_cmdline -- "calls into" --> include_freedom_config
    include_pres_hints -- "calls into" --> gui
    include_pres_hints -- "calls into" --> include_fb_cmdline
    include_pres_hints -- "calls into" --> src_css_internal
    include_pres_hints -- "calls into" --> src_text_shape
    include_pres_hints -- "depends on" --> src_page_view_internal
    include_pres_hints -- "calls into" --> include_freedom_config
    include_media_probe -- "calls into" --> include_fb_cmdline
    include_media_probe -- "calls into" --> include_freedom_config
    tools -- "calls into" --> gui
    tools -- "calls into" --> include_download
    tools -- "calls into" --> src_tab_internal
    tools -- "calls into" --> src_css_internal
    tools -- "calls into" --> include_secure_fetch
    include_sha2 -- "calls into" --> src_tab_internal
    include_sha2 -- "calls into" --> include_freedom_config
    include_subreq_batch -- "calls into" --> include_tab
    include_subreq_batch -- "calls into" --> include_fb_cmdline
    include_subreq_batch -- "calls into" --> src_tab_internal
    include_subreq_batch -- "calls into" --> include_freedom_config
    src_tab_internal -- "calls into" --> include_tab
    src_tab_internal -- "calls into" --> gui
    src_tab_internal -- "calls into" --> include_browser
    src_tab_internal -- "depends on" --> src_media_decoder
    src_tab_internal -- "calls into" --> include_fb_cmdline
    src_tab_internal -- "calls into" --> include_media_probe
    src_tab_internal -- "calls into" --> include_sha2
    src_tab_internal -- "calls into" --> include_subreq_batch
    src_tab_internal -- "calls into" --> src_css_internal
    src_tab_internal -- "calls into" --> src_text_shape
    src_tab_internal -- "calls into" --> src_page_view_internal
    src_tab_internal -- "calls into" --> include_bui_chrome
    src_tab_internal -- "calls into" --> include_freedom_config
    src_tab_internal -- "calls into" --> include_secure_fetch
    src_css_internal -- "calls into" --> gui
    src_css_internal -- "calls into" --> include_browser
    src_css_internal -- "calls into" --> include_fb_cmdline
    src_css_internal -- "calls into" --> src_tab_internal
    src_css_internal -- "calls into" --> src_text_shape
    src_css_internal -- "calls into" --> src_page_view_internal
    src_css_internal -- "calls into" --> include_bui_chrome
    src_css_internal -- "calls into" --> include_http_cache
    src_css_internal -- "calls into" --> include_freedom_config
    src_text_shape -- "calls into" --> include_tab
    src_text_shape -- "calls into" --> gui
    src_text_shape -- "calls into" --> include_browser
    src_text_shape -- "calls into" --> src_media_decoder
    src_text_shape -- "calls into" --> include_fb_cmdline
    src_text_shape -- "calls into" --> src_tab_internal
    src_text_shape -- "calls into" --> src_css_internal
    src_text_shape -- "calls into" --> src_page_view_internal
    src_text_shape -- "calls into" --> include_bui_chrome
    src_text_shape -- "calls into" --> include_http_cache
    src_text_shape -- "calls into" --> include_freedom_config
    src_text_shape -- "calls into" --> include_secure_fetch
    src_page_view_internal -- "calls into" --> include_tab
    src_page_view_internal -- "calls into" --> gui
    src_page_view_internal -- "calls into" --> include_browser
    src_page_view_internal -- "calls into" --> include_fb_cmdline
    src_page_view_internal -- "depends on" --> include_pres_hints
    src_page_view_internal -- "calls into" --> src_tab_internal
    src_page_view_internal -- "calls into" --> src_css_internal
    src_page_view_internal -- "calls into" --> src_text_shape
    src_page_view_internal -- "calls into" --> include_bui_chrome
    src_page_view_internal -- "calls into" --> include_freedom_config
    src_page_view_internal -- "calls into" --> include_secure_fetch
    include_bui_chrome -- "calls into" --> gui
    include_bui_chrome -- "calls into" --> include_fb_cmdline
    include_bui_chrome -- "calls into" --> src_tab_internal
    include_bui_chrome -- "calls into" --> src_css_internal
    include_bui_chrome -- "calls into" --> src_text_shape
    include_bui_chrome -- "calls into" --> src_page_view_internal
    include_bui_chrome -- "calls into" --> include_freedom_config
    include_http_cache -- "calls into" --> gui
    include_http_cache -- "calls into" --> include_browser
    include_http_cache -- "calls into" --> include_fb_cmdline
    include_http_cache -- "calls into" --> src_tab_internal
    include_http_cache -- "calls into" --> src_css_internal
    include_http_cache -- "calls into" --> src_text_shape
    include_http_cache -- "calls into" --> include_bui_chrome
    include_http_cache -- "calls into" --> include_freedom_config
    include_freedom_config -- "calls into" --> include_tab
    include_freedom_config -- "calls into" --> gui
    include_freedom_config -- "calls into" --> include_browser
    include_freedom_config -- "calls into" --> include_fb_cmdline
    include_freedom_config -- "calls into" --> include_pres_hints
    include_freedom_config -- "calls into" --> include_subreq_batch
    include_freedom_config -- "calls into" --> src_tab_internal
    include_freedom_config -- "calls into" --> src_css_internal
    include_freedom_config -- "calls into" --> src_text_shape
    include_freedom_config -- "calls into" --> src_page_view_internal
    include_freedom_config -- "calls into" --> include_bui_chrome
    include_freedom_config -- "calls into" --> include_secure_fetch
    include_secure_fetch -- "calls into" --> gui
    include_secure_fetch -- "calls into" --> include_fb_cmdline
    include_secure_fetch -- "calls into" --> src_tab_internal
    include_secure_fetch -- "calls into" --> src_css_internal
    include_secure_fetch -- "calls into" --> src_text_shape
    include_secure_fetch -- "calls into" --> include_bui_chrome
    include_secure_fetch -- "calls into" --> include_http_cache
    include_secure_fetch -- "calls into" --> include_freedom_config
    click include_tab href "./include_tab.md" "Details"
    click src_tab_internal href "./src_tab_internal.md" "Details"
    click src_css_internal href "./src_css_internal.md" "Details"
    click src_text_shape href "./src_text_shape.md" "Details"
    click src_page_view_internal href "./src_page_view_internal.md" "Details"
    click include_bui_chrome href "./include_bui_chrome.md" "Details"
    click include_http_cache href "./include_http_cache.md" "Details"
    click include_freedom_config href "./include_freedom_config.md" "Details"
    click include_secure_fetch href "./include_secure_fetch.md" "Details"
    click include_browser href "./include_browser.md" "Details"
    click src_media_decoder href "./src_media_decoder.md" "Details"
    click include_download href "./include_download.md" "Details"
    click include_fb_cmdline href "./include_fb_cmdline.md" "Details"
    click include_pres_hints href "./include_pres_hints.md" "Details"
```

## Details

Static architecture map of 536 files (c, h, py, sh) in 19 components: include: tab, src: tab_internal, src: css_internal, src: text_shape, src: page_view_internal, include: bui_chrome, include: http_cache, include: freedom_config. Structure is extracted statically without LLM calls; component prose may be enriched locally.

### include: tab (1)

include: tab groups 84 files (c, h) around FREEDOM_BUI_WINDOW_H, UI_TOOLBAR_H, UI_MARGIN, UI_BTN_LEFT, UI_BTN_MIDDLE. libFuzzer harness for box_blur (spec/box_blur.md): a hostile mask, size, stride and sigma

**Related Classes/Methods**:

- <a href="../gui/bui_window.h#L7-L117">gui/bui_window.h::FREEDOM_BUI_WINDOW_H</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_TOOLBAR_H</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_MARGIN</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_BTN_LEFT</a>
- <a href="../gui/bui_window.h#L121-L124">gui/bui_window.h::UI_BTN_MIDDLE</a>
- <a href="../gui/bui_window.h#L125-L129">gui/bui_window.h::UI_LIST_INDENT</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_SCROLLBAR_W</a>
- <a href="../gui/bui_window.h">gui/bui_window.h::UI_SCROLLBAR_MIN</a>

### src: tab_internal (2)

src: tab_internal groups 70 files (c, h) around FREEDOM_HTML_PARSE_H, hp_status, max_bytes, hp_config, hp_document. Fuzzer for anchor (spec/anchor.md) and url_split_location: a hostile document x a

**Related Classes/Methods**:

- <a href="../include/html_parse.h#L2-L21">include/html_parse.h::FREEDOM_HTML_PARSE_H</a>
- <a href="../include/html_parse.h#L22-L30">include/html_parse.h::hp_status</a>
- <a href="../include/html_parse.h">include/html_parse.h::max_bytes</a>
- <a href="../include/html_parse.h#L32-L41">include/html_parse.h::hp_config</a>
- <a href="../include/html_parse.h#L42-L43">include/html_parse.h::hp_document</a>
- <a href="../include/html_parse.h#L44-L49">include/html_parse.h::HP_DEFAULT_MAX_BYTES</a>
- <a href="../include/html_parse.h">include/html_parse.h::dropped</a>
- <a href="../include/html_parse.h#L51-L59">include/html_parse.h::HP_MAX_SCRIPTS</a>

### src: css_internal (3)

src: css_internal groups 57 files (c, h) around FREEDOM_CSS_COLOR_H, b, cc_rgb, cc_status, cc_pack. libFuzzer harness for css_nest (spec/css_nest.md): hostile nested stylesheets.

**Related Classes/Methods**:

- <a href="../include/css_color.h#L2-L25">include/css_color.h::FREEDOM_CSS_COLOR_H</a>
- <a href="../include/css_color.h">include/css_color.h::b</a>
- <a href="../include/css_color.h#L27-L30">include/css_color.h::cc_rgb</a>
- <a href="../include/css_color.h#L31-L48">include/css_color.h::cc_status</a>
- <a href="../include/css_color.h#L49-L58">include/css_color.h::cc_pack</a>
- <a href="../include/css_color.h">include/css_color.h::CC_COLOR_CURRENT</a>
- <a href="../include/css_color.h#L60-L62">include/css_color.h::CC_COLOR_TRANSPARENT</a>
- <a href="../include/css_mq.h#L2-L15">include/css_mq.h::FREEDOM_CSS_MQ_H</a>

### src: text_shape (4)

src: text_shape groups 52 files (c, h) around FREEDOM_WEBFONT_H, WF_FAMILY_MAX, WF_URL_MAX, WF_FORMAT_MAX, WF_MAX_REFS. libFuzzer harness for the prefetch lookahead scanner (Hito 29).

**Related Classes/Methods**:

- <a href="../include/webfont.h#L2-L19">include/webfont.h::FREEDOM_WEBFONT_H</a>
- <a href="../include/webfont.h">include/webfont.h::WF_FAMILY_MAX</a>
- <a href="../include/webfont.h">include/webfont.h::WF_URL_MAX</a>
- <a href="../include/webfont.h">include/webfont.h::WF_FORMAT_MAX</a>
- <a href="../include/webfont.h">include/webfont.h::WF_MAX_REFS</a>
- <a href="../include/webfont.h">include/webfont.h::WF_MAX_FACE_BYTES</a>
- <a href="../include/webfont.h#L25-L28">include/webfont.h::WF_MAX_TOTAL_BYTES</a>
- <a href="../include/webfont.h">include/webfont.h::WF_DATA_URL_MAX</a>

### src: page_view_internal (5)

src: page_view_internal groups 48 files (c, h) around FREEDOM_CSS_H, css_status, css_align, css_display, CSS_DISP_INLINE_OUTER. Hostile box trees (any parent graph, cycles included) through the positioned paint

**Related Classes/Methods**:

- <a href="../include/css.h#L2-L29">include/css.h::FREEDOM_CSS_H</a>
- <a href="../include/css.h#L30-L35">include/css.h::css_status</a>
- <a href="../include/css.h#L36-L43">include/css.h::css_align</a>
- <a href="../include/css.h#L44-L81">include/css.h::css_display</a>
- <a href="../include/css.h">include/css.h::CSS_DISP_INLINE_OUTER</a>
- <a href="../include/css.h#L83-L84">include/css.h::CSS_DISP_INNER_MASK</a>
- <a href="../include/css.h#L85-L95">include/css.h::css_justify</a>
- <a href="../include/css.h">include/css.h::CSS_GAP_MAX</a>

### include: bui_chrome (6)

include: bui_chrome groups 34 files (c, h) around FREEDOM_HLS_H, hls_status, hls_segment, hls_variant, hls_playlist. libFuzzer harness for app_menu (spec/app_menu.md): hostile geometry (window sizes,

**Related Classes/Methods**:

- <a href="../include/hls.h#L2-L20">include/hls.h::FREEDOM_HLS_H</a>
- <a href="../include/hls.h#L21-L28">include/hls.h::hls_status</a>
- <a href="../include/hls.h#L29-L35">include/hls.h::hls_segment</a>
- <a href="../include/hls.h#L36-L44">include/hls.h::hls_variant</a>
- <a href="../include/hls.h#L45-L64">include/hls.h::hls_playlist</a>
- <a href="../include/hls.h#L65-L67">include/hls.h::hls_select_variant</a>
- <a href="../include/hls.h#L68-L73">include/hls.h::resolved</a>
- <a href="../include/hls.h#L74-L76">include/hls.h::hls_playlist_free</a>

### include: http_cache (7)

include: http_cache groups 28 files (c, h) around FREEDOM_LOCAL_STORE_H, LS_KEY_LEN, LS_SALT_LEN, LS_NONCE_LEN, LS_TAG_LEN. sanitize_utf8_inplace: Rewrites s in place to well-formed UTF-8, replacing any byte...

**Related Classes/Methods**:

- <a href="../include/local_store.h#L2-L25">include/local_store.h::FREEDOM_LOCAL_STORE_H</a>
- <a href="../include/local_store.h">include/local_store.h::LS_KEY_LEN</a>
- <a href="../include/local_store.h">include/local_store.h::LS_SALT_LEN</a>
- <a href="../include/local_store.h">include/local_store.h::LS_NONCE_LEN</a>
- <a href="../include/local_store.h">include/local_store.h::LS_TAG_LEN</a>
- <a href="../include/local_store.h">include/local_store.h::LS_HEADER_LEN</a>
- <a href="../include/local_store.h">include/local_store.h::LS_OVERHEAD</a>
- <a href="../include/local_store.h#L32-L33">include/local_store.h::LS_MAX_PLAINTEXT</a>

### include: freedom_config (8)

include: freedom_config groups 27 files (c, h) around FREEDOM_CONFIG_H, FC_PNG_PAGE_W, FC_MONO_DEFAULT_PX, FC_SMOOTH_SCROLL_MS, FC_SMOOTH_SCROLL_FRAME_MS. poke_and_free: Touch every claimed pixel corner so the sanitizer flags an...

**Related Classes/Methods**:

- <a href="../include/freedom_config.h#L14-L19">include/freedom_config.h::FREEDOM_CONFIG_H</a>
- <a href="../include/freedom_config.h#L20-L25">include/freedom_config.h::FC_PNG_PAGE_W</a>
- <a href="../include/freedom_config.h#L26-L30">include/freedom_config.h::FC_MONO_DEFAULT_PX</a>
- <a href="../include/freedom_config.h">include/freedom_config.h::FC_SMOOTH_SCROLL_MS</a>
- <a href="../include/freedom_config.h#L32-L34">include/freedom_config.h::FC_SMOOTH_SCROLL_FRAME_MS</a>
- <a href="../include/freedom_config.h#L35-L36">include/freedom_config.h::FC_GUI_STALL_LOG_MS</a>
- <a href="../include/freedom_config.h#L37-L39">include/freedom_config.h::FC_IMG_THREADS</a>
- <a href="../include/freedom_config.h#L40-L42">include/freedom_config.h::FC_KEY_RESPONSE_MS</a>

### include: secure_fetch (9)

include: secure_fetch groups 24 files (c, h) around FREEDOM_ANTI_FP_H, FP_TIMER_RESOLUTION_MS, FP_USER_AGENT, FP_ACCEPT_LANGUAGE, FP_ACCEPT_LANGUAGE_HEADER. libFuzzer harness for identity (spec/identity.md) and he_cdn_kind (spec/hostedit.md):

**Related Classes/Methods**:

- <a href="../include/anti_fp.h#L2-L21">include/anti_fp.h::FREEDOM_ANTI_FP_H</a>
- <a href="../include/anti_fp.h#L22-L30">include/anti_fp.h::FP_TIMER_RESOLUTION_MS</a>
- <a href="../include/anti_fp.h#L31-L32">include/anti_fp.h::FP_USER_AGENT</a>
- <a href="../include/anti_fp.h">include/anti_fp.h::FP_ACCEPT_LANGUAGE</a>
- <a href="../include/anti_fp.h#L34-L39">include/anti_fp.h::FP_ACCEPT_LANGUAGE_HEADER</a>
- <a href="../include/anti_fp.h#L40-L44">include/anti_fp.h::FP_ACCEPT_HEADER_NAV</a>
- <a href="../include/anti_fp.h">include/anti_fp.h::FP_SEC_FETCH_DEST_NAV</a>
- <a href="../include/anti_fp.h">include/anti_fp.h::FP_SEC_FETCH_MODE_NAV</a>

### gui (10)

gui groups 23 files (c, h) around FREEDOM_BUI_SHARED_H, now_ms, apply_theme, apply_zoom, fb_buffer_listener. now_ms: Owns the window lifecycle: shm buffers, the redraw entry point, the pointer...

**Related Classes/Methods**:

- <a href="../gui/bui_shared.h#L7-L10">gui/bui_shared.h::FREEDOM_BUI_SHARED_H</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::now_ms</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::apply_theme</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::apply_zoom</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::fb_buffer_listener</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::ensure_buffer</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::read_file</a>
- <a href="../gui/bui_shared.h">gui/bui_shared.h::read_file_bounded</a>

### include: browser (11)

include: browser groups 18 files (c, h) around UTIL_H, write_full, read_full, mem_contains_ci, utf8_seq_len. pos: define SNAP_MAX 512

**Related Classes/Methods**:

- <a href="../include/util.h#L5-L14">include/util.h::UTIL_H</a>
- <a href="../include/util.h#L15-L25">include/util.h::write_full</a>
- <a href="../include/util.h#L26-L42">include/util.h::read_full</a>
- <a href="../include/util.h#L43-L56">include/util.h::mem_contains_ci</a>
- <a href="../include/util.h#L57-L66">include/util.h::utf8_seq_len</a>
- <a href="../include/util.h#L67-L76">include/util.h::fnv1a</a>
- <a href="../include/about_page.h#L2-L13">include/about_page.h::FREEDOM_ABOUT_PAGE_H</a>
- <a href="../include/about_page.h#L14-L27">include/about_page.h::ab_page</a>

### src: media_decoder (12)

src: media_decoder groups 14 files (c, h) around FREEDOM_MEDIA_FRAMES_H, MF_MAX_INPUT, MF_MAX_FRAMES, MF_STEP_US, MF_MAX_SIDE. fuzz_msg_port -- random transfer/route/close/gone against a naive model, plus mp_parse.

**Related Classes/Methods**:

- <a href="../include/media_frames.h#L2-L16">include/media_frames.h::FREEDOM_MEDIA_FRAMES_H</a>
- <a href="../include/media_frames.h">include/media_frames.h::MF_MAX_INPUT</a>
- <a href="../include/media_frames.h">include/media_frames.h::MF_MAX_FRAMES</a>
- <a href="../include/media_frames.h">include/media_frames.h::MF_STEP_US</a>
- <a href="../include/media_frames.h">include/media_frames.h::MF_MAX_SIDE</a>
- <a href="../include/media_frames.h">include/media_frames.h::MF_MAX_TOTAL_BYTES</a>
- <a href="../include/media_frames.h">include/media_frames.h::MF_DEADLINE_MS</a>
- <a href="../include/media_frames.h#L23-L25">include/media_frames.h::MF_MAX_PTS_US</a>

### include: download (13)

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

### include: fb_cmdline (14)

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

### include: pres_hints (15)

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

### include: media_probe (16)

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

### tools (17)

tools groups 4 files (py) around start_display, one_run, main, phase_ms, one_page. guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls....

**Related Classes/Methods**:

- <a href="../tools/guitime.py#L34-L66">tools/guitime.py::start_display</a>
- <a href="../tools/guitime.py#L67-L95">tools/guitime.py::one_run</a>
- <a href="../tools/guitime.py#L96-L151">tools/guitime.py::main</a>
- <a href="../tools/guiscroll.py#L38-L47">tools/guiscroll.py::phase_ms</a>
- <a href="../tools/guiscroll.py#L48-L94">tools/guiscroll.py::one_page</a>
- <a href="../tools/guiscroll.py#L95-L148">tools/guiscroll.py::main</a>
- <a href="../tools/guiscroll.py#L149-L156">tools/guiscroll.py::procs_display</a>
- <a href="../tools/guishot.py#L38-L42">tools/guishot.py::xdo</a>

### include: sha2 (18)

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

### include: subreq_batch (19)

include: subreq_batch groups 3 files (c, h) around SUBREQ_BATCH_H, SQB_MAX_JOBS, sqb_req, ok, sqb_res. sqb_res: #ifndef SUBREQ_BATCH_H #define SUBREQ_BATCH_H #include <stddef.h> #define...

**Related Classes/Methods**:

- <a href="../include/subreq_batch.h#L10-L13">include/subreq_batch.h::SUBREQ_BATCH_H</a>
- <a href="../include/subreq_batch.h#L14-L15">include/subreq_batch.h::SQB_MAX_JOBS</a>
- <a href="../include/subreq_batch.h#L16-L22">include/subreq_batch.h::sqb_req</a>
- <a href="../include/subreq_batch.h">include/subreq_batch.h::ok</a>
- <a href="../include/subreq_batch.h#L23-L33">include/subreq_batch.h::sqb_res</a>
- <a href="../include/subreq_batch.h#L34-L36">include/subreq_batch.h::sqb</a>
- <a href="../include/subreq_batch.h#L37-L39">include/subreq_batch.h::sqb_new</a>
- <a href="../include/subreq_batch.h#L40-L42">include/subreq_batch.h::sqb_new_owned</a>
