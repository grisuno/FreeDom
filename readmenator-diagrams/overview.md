```mermaid
graph LR
    include_browser_ui["include: browser_ui"]
    src_tab["src: tab"]
    src_css["src: css"]
    include_page_view["include: page_view"]
    include_bui_chrome["include: bui_chrome"]
    src_page_view["src: page_view"]
    include_http_cache["include: http_cache"]
    include_browser["include: browser"]
    include_secure_fetch["include: secure_fetch"]
    src_media_decoder["src: media_decoder"]
    src_frame_host["src: frame_host"]
    include_download["include: download"]
    include_prefetch["include: prefetch"]
    include_fb_cmdline["include: fb_cmdline"]
    include_pres_hints["include: pres_hints"]
    include_css_counter["include: css_counter"]
    include_media_probe["include: media_probe"]
    include_scroll_req["include: scroll_req"]
    include_sha2["include: sha2"]
    include_subreq_batch["include: subreq_batch"]
    tools["tools"]
    include_browser_ui -- "calls into" --> src_media_decoder
    include_browser_ui -- "calls into" --> src_frame_host
    include_browser_ui -- "depends on" --> include_download
    include_browser_ui -- "calls into" --> include_prefetch
    include_browser_ui -- "calls into" --> include_fb_cmdline
    include_browser_ui -- "calls into" --> include_pres_hints
    include_browser_ui -- "calls into" --> include_scroll_req
    include_browser_ui -- "calls into" --> src_tab
    include_browser_ui -- "calls into" --> src_css
    include_browser_ui -- "calls into" --> include_page_view
    include_browser_ui -- "calls into" --> include_bui_chrome
    include_browser_ui -- "calls into" --> src_page_view
    include_browser_ui -- "calls into" --> include_http_cache
    include_browser_ui -- "calls into" --> include_browser
    include_browser_ui -- "calls into" --> include_secure_fetch
    src_media_decoder -- "calls into" --> include_browser_ui
    src_media_decoder -- "calls into" --> include_prefetch
    src_media_decoder -- "calls into" --> include_fb_cmdline
    src_media_decoder -- "calls into" --> src_tab
    src_media_decoder -- "calls into" --> src_css
    src_media_decoder -- "calls into" --> include_page_view
    src_media_decoder -- "calls into" --> include_bui_chrome
    src_media_decoder -- "calls into" --> src_page_view
    src_media_decoder -- "calls into" --> include_browser
    src_frame_host -- "calls into" --> include_browser_ui
    src_frame_host -- "calls into" --> src_media_decoder
    src_frame_host -- "calls into" --> include_fb_cmdline
    src_frame_host -- "calls into" --> src_tab
    src_frame_host -- "calls into" --> src_css
    src_frame_host -- "depends on" --> include_page_view
    src_frame_host -- "calls into" --> src_page_view
    include_download -- "calls into" --> include_browser_ui
    include_download -- "calls into" --> src_media_decoder
    include_download -- "calls into" --> include_fb_cmdline
    include_download -- "calls into" --> src_css
    include_download -- "calls into" --> src_page_view
    include_prefetch -- "calls into" --> include_browser_ui
    include_prefetch -- "calls into" --> src_media_decoder
    include_prefetch -- "calls into" --> include_fb_cmdline
    include_prefetch -- "calls into" --> src_tab
    include_prefetch -- "calls into" --> src_css
    include_prefetch -- "calls into" --> src_page_view
    include_fb_cmdline -- "calls into" --> include_browser_ui
    include_fb_cmdline -- "calls into" --> src_media_decoder
    include_fb_cmdline -- "depends on" --> src_tab
    include_fb_cmdline -- "calls into" --> src_css
    include_fb_cmdline -- "calls into" --> include_page_view
    include_fb_cmdline -- "calls into" --> src_page_view
    include_pres_hints -- "calls into" --> include_browser_ui
    include_pres_hints -- "calls into" --> include_fb_cmdline
    include_pres_hints -- "calls into" --> src_css
    include_pres_hints -- "calls into" --> include_page_view
    include_pres_hints -- "calls into" --> src_page_view
    include_css_counter -- "calls into" --> include_browser_ui
    include_css_counter -- "calls into" --> src_media_decoder
    include_css_counter -- "calls into" --> include_fb_cmdline
    include_css_counter -- "calls into" --> src_tab
    include_css_counter -- "calls into" --> src_css
    include_css_counter -- "calls into" --> src_page_view
    include_media_probe -- "calls into" --> include_fb_cmdline
    include_media_probe -- "calls into" --> src_page_view
    include_scroll_req -- "calls into" --> include_fb_cmdline
    include_scroll_req -- "calls into" --> src_page_view
    include_sha2 -- "calls into" --> src_media_decoder
    include_sha2 -- "calls into" --> src_page_view
    src_tab -- "calls into" --> include_browser_ui
    src_tab -- "calls into" --> src_media_decoder
    src_tab -- "calls into" --> src_frame_host
    src_tab -- "calls into" --> include_prefetch
    src_tab -- "calls into" --> include_fb_cmdline
    src_tab -- "calls into" --> include_media_probe
    src_tab -- "calls into" --> include_scroll_req
    src_tab -- "calls into" --> include_sha2
    src_tab -- "calls into" --> include_subreq_batch
    src_tab -- "calls into" --> src_css
    src_tab -- "calls into" --> include_page_view
    src_tab -- "calls into" --> include_bui_chrome
    src_tab -- "calls into" --> src_page_view
    src_tab -- "calls into" --> include_browser
    src_tab -- "calls into" --> include_secure_fetch
    include_subreq_batch -- "calls into" --> src_media_decoder
    include_subreq_batch -- "calls into" --> include_fb_cmdline
    include_subreq_batch -- "calls into" --> include_page_view
    include_subreq_batch -- "calls into" --> src_page_view
    tools -- "calls into" --> include_browser_ui
    tools -- "calls into" --> src_media_decoder
    tools -- "calls into" --> include_download
    tools -- "calls into" --> src_css
    tools -- "calls into" --> include_secure_fetch
    src_css -- "calls into" --> include_browser_ui
    src_css -- "calls into" --> src_media_decoder
    src_css -- "calls into" --> include_fb_cmdline
    src_css -- "calls into" --> include_css_counter
    src_css -- "calls into" --> src_tab
    src_css -- "calls into" --> include_page_view
    src_css -- "calls into" --> include_bui_chrome
    src_css -- "calls into" --> src_page_view
    src_css -- "calls into" --> include_http_cache
    src_css -- "calls into" --> include_browser
    src_css -- "calls into" --> include_secure_fetch
    include_page_view -- "calls into" --> include_browser_ui
    include_page_view -- "calls into" --> src_media_decoder
    include_page_view -- "calls into" --> include_prefetch
    include_page_view -- "calls into" --> include_fb_cmdline
    include_page_view -- "depends on" --> include_scroll_req
    include_page_view -- "calls into" --> src_tab
    include_page_view -- "calls into" --> src_css
    include_page_view -- "calls into" --> include_bui_chrome
    include_page_view -- "calls into" --> src_page_view
    include_page_view -- "calls into" --> include_http_cache
    include_page_view -- "calls into" --> include_browser
    include_page_view -- "calls into" --> include_secure_fetch
    include_bui_chrome -- "calls into" --> include_browser_ui
    include_bui_chrome -- "calls into" --> src_media_decoder
    include_bui_chrome -- "calls into" --> include_fb_cmdline
    include_bui_chrome -- "calls into" --> src_tab
    include_bui_chrome -- "calls into" --> src_css
    include_bui_chrome -- "calls into" --> include_page_view
    include_bui_chrome -- "calls into" --> src_page_view
    src_page_view -- "calls into" --> include_browser_ui
    src_page_view -- "calls into" --> src_media_decoder
    src_page_view -- "calls into" --> include_prefetch
    src_page_view -- "calls into" --> include_fb_cmdline
    src_page_view -- "calls into" --> include_pres_hints
    src_page_view -- "calls into" --> src_tab
    src_page_view -- "calls into" --> include_subreq_batch
    src_page_view -- "calls into" --> src_css
    src_page_view -- "calls into" --> include_page_view
    src_page_view -- "calls into" --> include_bui_chrome
    src_page_view -- "calls into" --> include_browser
    src_page_view -- "calls into" --> include_secure_fetch
    include_http_cache -- "calls into" --> include_browser_ui
    include_http_cache -- "calls into" --> src_media_decoder
    include_http_cache -- "calls into" --> include_fb_cmdline
    include_http_cache -- "calls into" --> src_tab
    include_http_cache -- "calls into" --> src_css
    include_http_cache -- "calls into" --> include_page_view
    include_http_cache -- "calls into" --> include_bui_chrome
    include_http_cache -- "calls into" --> src_page_view
    include_http_cache -- "calls into" --> include_browser
    include_browser -- "calls into" --> include_browser_ui
    include_browser -- "calls into" --> src_media_decoder
    include_browser -- "calls into" --> include_download
    include_browser -- "calls into" --> include_fb_cmdline
    include_browser -- "calls into" --> src_tab
    include_browser -- "calls into" --> src_css
    include_browser -- "calls into" --> include_page_view
    include_browser -- "calls into" --> include_bui_chrome
    include_browser -- "calls into" --> src_page_view
    include_browser -- "depends on" --> include_secure_fetch
    include_secure_fetch -- "calls into" --> include_browser_ui
    include_secure_fetch -- "calls into" --> src_media_decoder
    include_secure_fetch -- "calls into" --> include_fb_cmdline
    include_secure_fetch -- "calls into" --> src_tab
    include_secure_fetch -- "calls into" --> src_css
    include_secure_fetch -- "calls into" --> include_page_view
    include_secure_fetch -- "calls into" --> include_bui_chrome
    include_secure_fetch -- "calls into" --> src_page_view
    include_secure_fetch -- "calls into" --> include_http_cache
    click include_browser_ui href "./include_browser_ui.md" "Details"
    click src_tab href "./src_tab.md" "Details"
    click src_css href "./src_css.md" "Details"
    click include_page_view href "./include_page_view.md" "Details"
    click include_bui_chrome href "./include_bui_chrome.md" "Details"
    click src_page_view href "./src_page_view.md" "Details"
    click include_http_cache href "./include_http_cache.md" "Details"
    click include_browser href "./include_browser.md" "Details"
    click include_secure_fetch href "./include_secure_fetch.md" "Details"
    click src_media_decoder href "./src_media_decoder.md" "Details"
    click src_frame_host href "./src_frame_host.md" "Details"
    click include_download href "./include_download.md" "Details"
    click include_prefetch href "./include_prefetch.md" "Details"
    click include_fb_cmdline href "./include_fb_cmdline.md" "Details"
    click include_pres_hints href "./include_pres_hints.md" "Details"
```

## Details

Static architecture map of 485 files (c, h, py, sh) in 21 components: include: browser_ui, src: tab, src: css, include: page_view, include: bui_chrome, src: page_view, include: http_cache, include: browser. Structure is extracted statically without LLM calls; component prose may be enriched locally.

### include: browser_ui (1)

include: browser_ui groups 77 files (c, h) around FREEDOM_WEBFONT_H, WF_FAMILY_MAX, WF_URL_MAX, WF_FORMAT_MAX, WF_MAX_REFS. libFuzzer harness for box_blur (spec/box_blur.md): a hostile mask, size, stride and sigma

**Related Classes/Methods**:

- <a href="../include/webfont.h#L2-L19">include/webfont.h::FREEDOM_WEBFONT_H</a>
- <a href="../include/webfont.h">include/webfont.h::WF_FAMILY_MAX</a>
- <a href="../include/webfont.h">include/webfont.h::WF_URL_MAX</a>
- <a href="../include/webfont.h">include/webfont.h::WF_FORMAT_MAX</a>
- <a href="../include/webfont.h">include/webfont.h::WF_MAX_REFS</a>
- <a href="../include/webfont.h">include/webfont.h::WF_MAX_FACE_BYTES</a>
- <a href="../include/webfont.h#L25-L28">include/webfont.h::WF_MAX_TOTAL_BYTES</a>
- <a href="../include/webfont.h">include/webfont.h::WF_DATA_URL_MAX</a>

### src: tab (2)

src: tab groups 62 files (c, h) around FREEDOM_HTML_PARSE_H, hp_status, max_bytes, hp_config, hp_document. Fuzzer for anchor (spec/anchor.md) and url_split_location: a hostile document x a

**Related Classes/Methods**:

- <a href="../include/html_parse.h#L2-L21">include/html_parse.h::FREEDOM_HTML_PARSE_H</a>
- <a href="../include/html_parse.h#L22-L30">include/html_parse.h::hp_status</a>
- <a href="../include/html_parse.h">include/html_parse.h::max_bytes</a>
- <a href="../include/html_parse.h#L32-L41">include/html_parse.h::hp_config</a>
- <a href="../include/html_parse.h#L42-L43">include/html_parse.h::hp_document</a>
- <a href="../include/html_parse.h#L44-L49">include/html_parse.h::HP_DEFAULT_MAX_BYTES</a>
- <a href="../include/html_parse.h">include/html_parse.h::dropped</a>
- <a href="../include/html_parse.h#L51-L59">include/html_parse.h::HP_MAX_SCRIPTS</a>

### src: css (3)

src: css groups 60 files (c, h) around FREEDOM_CSS_H, css_status, css_align, css_display, CSS_DISP_INLINE_OUTER. fuzz_root_match: Root matcher for the attribute-scoped custom-property path: a fixed...

**Related Classes/Methods**:

- <a href="../include/css.h#L2-L29">include/css.h::FREEDOM_CSS_H</a>
- <a href="../include/css.h#L30-L35">include/css.h::css_status</a>
- <a href="../include/css.h#L36-L43">include/css.h::css_align</a>
- <a href="../include/css.h#L44-L81">include/css.h::css_display</a>
- <a href="../include/css.h">include/css.h::CSS_DISP_INLINE_OUTER</a>
- <a href="../include/css.h#L83-L84">include/css.h::CSS_DISP_INNER_MASK</a>
- <a href="../include/css.h#L85-L95">include/css.h::css_justify</a>
- <a href="../include/css.h">include/css.h::CSS_GAP_MAX</a>

### include: page_view (4)

include: page_view groups 52 files (c, h) around FREEDOM_PAGE_VIEW_H, pv_status, PV_BSHADOW_LAYERS, PV_MAUTO_LEFT, PV_MAUTO_RIGHT. Hostile box trees (any parent graph, cycles included) through the positioned paint

**Related Classes/Methods**:

- <a href="../include/page_view.h#L2-L33">include/page_view.h::FREEDOM_PAGE_VIEW_H</a>
- <a href="../include/page_view.h#L34-L43">include/page_view.h::pv_status</a>
- <a href="../include/page_view.h#L44-L45">include/page_view.h::PV_BSHADOW_LAYERS</a>
- <a href="../include/page_view.h">include/page_view.h::PV_MAUTO_LEFT</a>
- <a href="../include/page_view.h">include/page_view.h::PV_MAUTO_RIGHT</a>
- <a href="../include/page_view.h">include/page_view.h::PV_MAUTO_TOP</a>
- <a href="../include/page_view.h#L49-L52">include/page_view.h::PV_MAUTO_BOTTOM</a>
- <a href="../include/page_view.h">include/page_view.h::PV_LEN_UNSET</a>

### include: bui_chrome (5)

include: bui_chrome groups 35 files (c, h) around FREEDOM_HLS_H, hls_status, hls_segment, hls_variant, hls_playlist. libFuzzer harness for app_menu (spec/app_menu.md): hostile geometry (window sizes,

**Related Classes/Methods**:

- <a href="../include/hls.h#L2-L20">include/hls.h::FREEDOM_HLS_H</a>
- <a href="../include/hls.h#L21-L28">include/hls.h::hls_status</a>
- <a href="../include/hls.h#L29-L35">include/hls.h::hls_segment</a>
- <a href="../include/hls.h#L36-L44">include/hls.h::hls_variant</a>
- <a href="../include/hls.h#L45-L64">include/hls.h::hls_playlist</a>
- <a href="../include/hls.h#L65-L67">include/hls.h::hls_select_variant</a>
- <a href="../include/hls.h#L68-L73">include/hls.h::resolved</a>
- <a href="../include/hls.h#L74-L76">include/hls.h::hls_playlist_free</a>

### src: page_view (6)

src: page_view groups 28 files (c, h) around FREEDOM_CONFIG_H, FC_PNG_PAGE_W, FC_MONO_DEFAULT_PX, FC_SMOOTH_SCROLL_MS, FC_SMOOTH_SCROLL_FRAME_MS. poke_and_free: Touch every claimed pixel corner so the sanitizer flags an...

**Related Classes/Methods**:

- <a href="../include/freedom_config.h#L14-L19">include/freedom_config.h::FREEDOM_CONFIG_H</a>
- <a href="../include/freedom_config.h#L20-L25">include/freedom_config.h::FC_PNG_PAGE_W</a>
- <a href="../include/freedom_config.h#L26-L30">include/freedom_config.h::FC_MONO_DEFAULT_PX</a>
- <a href="../include/freedom_config.h">include/freedom_config.h::FC_SMOOTH_SCROLL_MS</a>
- <a href="../include/freedom_config.h#L32-L34">include/freedom_config.h::FC_SMOOTH_SCROLL_FRAME_MS</a>
- <a href="../include/freedom_config.h#L35-L37">include/freedom_config.h::FC_SMOOTH_SCROLL_ANCHOR_MS</a>
- <a href="../include/freedom_config.h#L38-L40">include/freedom_config.h::FC_ANCHOR_HOLD_MS</a>
- <a href="../include/freedom_config.h#L41-L44">include/freedom_config.h::FC_JS_FRAGMENT_DEPTH</a>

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

### include: browser (8)

include: browser groups 24 files (c, h) around FREEDOM_HOSTBLOCK_H, hb_set, hb_list, hb_decision, hb_status. pos: define SNAP_MAX 512

**Related Classes/Methods**:

- <a href="../include/hostblock.h#L2-L28">include/hostblock.h::FREEDOM_HOSTBLOCK_H</a>
- <a href="../include/hostblock.h#L29-L31">include/hostblock.h::hb_set</a>
- <a href="../include/hostblock.h#L32-L36">include/hostblock.h::hb_list</a>
- <a href="../include/hostblock.h#L37-L41">include/hostblock.h::hb_decision</a>
- <a href="../include/hostblock.h#L42-L48">include/hostblock.h::hb_status</a>
- <a href="../include/hostblock.h#L49-L51">include/hostblock.h::hb_new</a>
- <a href="../include/hostblock.h#L52-L64">include/hostblock.h::hb_free</a>
- <a href="../include/hostblock.h#L65-L74">include/hostblock.h::walked</a>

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

### src: media_decoder (10)

src: media_decoder groups 15 files (c, h) around FREEDOM_MEDIA_FRAMES_H, MF_MAX_INPUT, MF_MAX_FRAMES, MF_STEP_US, MF_MAX_SIDE. fuzz_css_import -- hostile stylesheet text through the @import prelude reader

**Related Classes/Methods**:

- <a href="../include/media_frames.h#L2-L16">include/media_frames.h::FREEDOM_MEDIA_FRAMES_H</a>
- <a href="../include/media_frames.h">include/media_frames.h::MF_MAX_INPUT</a>
- <a href="../include/media_frames.h">include/media_frames.h::MF_MAX_FRAMES</a>
- <a href="../include/media_frames.h">include/media_frames.h::MF_STEP_US</a>
- <a href="../include/media_frames.h">include/media_frames.h::MF_MAX_SIDE</a>
- <a href="../include/media_frames.h">include/media_frames.h::MF_MAX_TOTAL_BYTES</a>
- <a href="../include/media_frames.h">include/media_frames.h::MF_DEADLINE_MS</a>
- <a href="../include/media_frames.h#L23-L25">include/media_frames.h::MF_MAX_PTS_US</a>

### src: frame_host (11)

src: frame_host groups 9 files (c, h) around FREEDOM_FRAME_BROKER_H, FBK_MAX_FRAMES, FBK_MAX_DEPTH, FBK_MAX_MSG, FBK_ORIGIN_MAX. fuzz_popup_link -- random link/route/gone sequences against a naive model...

**Related Classes/Methods**:

- <a href="../include/frame_broker.h#L2-L15">include/frame_broker.h::FREEDOM_FRAME_BROKER_H</a>
- <a href="../include/frame_broker.h">include/frame_broker.h::FBK_MAX_FRAMES</a>
- <a href="../include/frame_broker.h">include/frame_broker.h::FBK_MAX_DEPTH</a>
- <a href="../include/frame_broker.h">include/frame_broker.h::FBK_MAX_MSG</a>
- <a href="../include/frame_broker.h">include/frame_broker.h::FBK_ORIGIN_MAX</a>
- <a href="../include/frame_broker.h#L20-L21">include/frame_broker.h::FBK_URL_MAX</a>
- <a href="../include/frame_broker.h#L22-L23">include/frame_broker.h::fbk_rel</a>
- <a href="../include/frame_broker.h#L24-L29">include/frame_broker.h::fbk_verdict</a>

### include: download (12)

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

### include: prefetch (13)

include: prefetch groups 8 files (c, h) around FREEDOM_IMPORT_MAP_H, algorithm, IM_MAX_TEXT, IM_MAX_ENTRIES, IM_MAX_SCOPES. libFuzzer harness for the prefetch lookahead scanner (Hito 29).

**Related Classes/Methods**:

- <a href="../include/import_map.h#L2-L12">include/import_map.h::FREEDOM_IMPORT_MAP_H</a>
- <a href="../include/import_map.h#L13-L16">include/import_map.h::algorithm</a>
- <a href="../include/import_map.h">include/import_map.h::IM_MAX_TEXT</a>
- <a href="../include/import_map.h">include/import_map.h::IM_MAX_ENTRIES</a>
- <a href="../include/import_map.h#L19-L22">include/import_map.h::IM_MAX_SCOPES</a>
- <a href="../include/import_map.h#L23-L27">include/import_map.h::im_map</a>
- <a href="../include/import_map.h#L28-L32">include/import_map.h::map</a>
- <a href="../include/import_map.h#L33-L36">include/import_map.h::im_resolve</a>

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

### include: css_counter (16)

include: css_counter groups 4 files (c, h) around FREEDOM_CSS_COUNTER_H, CNT_MAX_DECL, CNT_MAX_INSTANCES, CNT_NAME_MAX, name. libFuzzer harness for css_counter (spec/css_counter.md): hostile `content` and counter

**Related Classes/Methods**:

- <a href="../include/css_counter.h#L9-L16">include/css_counter.h::FREEDOM_CSS_COUNTER_H</a>
- <a href="../include/css_counter.h">include/css_counter.h::CNT_MAX_DECL</a>
- <a href="../include/css_counter.h">include/css_counter.h::CNT_MAX_INSTANCES</a>
- <a href="../include/css_counter.h">include/css_counter.h::CNT_NAME_MAX</a>
- <a href="../include/css_counter.h">include/css_counter.h::name</a>
- <a href="../include/css_counter.h#L21-L25">include/css_counter.h::cnt_decl</a>
- <a href="../include/css_counter.h#L26-L33">include/css_counter.h::cnt_style</a>
- <a href="../include/css_counter.h#L34-L36">include/css_counter.h::cnt_hash</a>

### include: media_probe (17)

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

### include: scroll_req (18)

include: scroll_req groups 4 files (c, h) around FREEDOM_SCROLL_REQ_H, SRQ_MAX_COORD, SRQ_WIRE_N, srq_kind, srq_behavior. fuzz_scroll_req -- spec/scroll_req.md: a hostile wire record either decodes to an

**Related Classes/Methods**:

- <a href="../include/scroll_req.h#L2-L20">include/scroll_req.h::FREEDOM_SCROLL_REQ_H</a>
- <a href="../include/scroll_req.h">include/scroll_req.h::SRQ_MAX_COORD</a>
- <a href="../include/scroll_req.h#L22-L23">include/scroll_req.h::SRQ_WIRE_N</a>
- <a href="../include/scroll_req.h#L24-L30">include/scroll_req.h::srq_kind</a>
- <a href="../include/scroll_req.h#L31-L32">include/scroll_req.h::srq_behavior</a>
- <a href="../include/scroll_req.h#L33-L35">include/scroll_req.h::srq_block</a>
- <a href="../include/scroll_req.h">include/scroll_req.h::kind</a>
- <a href="../include/scroll_req.h#L37-L45">include/scroll_req.h::srq_req</a>

### include: sha2 (19)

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

### include: subreq_batch (20)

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

### tools (21)

tools groups 3 files (py) around start_display, one_run, main, phase_ms, one_page. guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls....

**Related Classes/Methods**:

- <a href="../tools/guitime.py#L34-L66">tools/guitime.py::start_display</a>
- <a href="../tools/guitime.py#L67-L95">tools/guitime.py::one_run</a>
- <a href="../tools/guitime.py#L96-L151">tools/guitime.py::main</a>
- <a href="../tools/guiscroll.py#L38-L47">tools/guiscroll.py::phase_ms</a>
- <a href="../tools/guiscroll.py#L48-L94">tools/guiscroll.py::one_page</a>
- <a href="../tools/guiscroll.py#L95-L148">tools/guiscroll.py::main</a>
- <a href="../tools/guiscroll.py#L149-L156">tools/guiscroll.py::procs_display</a>
- <a href="../tools/guishot.py#L38-L42">tools/guishot.py::xdo</a>
