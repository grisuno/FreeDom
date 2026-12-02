# freedom-0.0.3 Architecture and Execution Flows

[Back to index](index.md)

## Architecture Overview

24 components stacked in 9 dependency tiers (weighted Eades-Lin-Smyth ordering: arrows point from dependent to dependency, top to bottom). Labels are import counts, thick arrows the top quartile; 27 transitively implied edges are omitted. Dashed red arrows are upward dependencies: the smallest set of imports that closes every cycle and breaks the layering. Cyan components hold entry points. Interactive version: `readmenator-apidocs/index.html#/flows`.

Upward dependencies to fix first: `src: tab` -> `src: page_view` (7 imports); `src: tab` -> `include: page_view` (4 imports); `src: css` -> `include: page_view` (4 imports); `include: page_view` -> `include: browser_ui` (4 imports); `src: css` -> `src: tab` (3 imports); `src: css` -> `include: browser_ui` (2 imports); `include: bui_chrome` -> `src: tab` (2 imports); `include: bui_chrome` -> `include: page_view` (2 imports); `src: tab` -> `include: browser_ui` (1 imports); `include: prefetch` -> `src: tab` (1 imports); `src: css` -> `src: page_view` (1 imports); `include: bui_chrome` -> `include: browser_ui` (1 imports); `include: bui_chrome` -> `src: page_view` (1 imports); `src: page_view` -> `include: browser_ui` (1 imports); `include: http_cache` -> `src: tab` (1 imports); `include: http_cache` -> `src: page_view` (1 imports); `include: browser` -> `src: tab` (1 imports); `include: secure_fetch` -> `src: tab` (1 imports); `include: secure_fetch` -> `include: bui_chrome` (1 imports); `include: secure_fetch` -> `include: http_cache` (1 imports); `src: media_decoder` -> `src: tab` (1 imports)

```mermaid
flowchart TB
    classDef cycle fill:#1f1530,stroke:#f472b6,color:#fce7f3,stroke-width:2px;
    classDef default fill:#111827,stroke:#38bdf8,color:#e5e7eb;
    classDef entry fill:#0e7490,stroke:#22d3ee,color:#ecfeff,stroke-width:2px;
    subgraph lane_0["Tier 1 - entry / orchestration"]
        direction LR
        n_c0["include: browser_ui<br/>56 files, 1321 symbols<br/>Core / utility"]:::cycle
        n_d_tools["tools<br/>12 files, 66 symbols<br/>Core / utility"]:::default
        n_d_fuzz["fuzz<br/>1 files, 4 symbols<br/>Core / utility"]:::default
        n_d__root_["(root)<br/>6 files, 3 symbols<br/>Core / utility"]:::entry
        n_c20["tools<br/>3 files, 9 symbols<br/>Core / utility"]:::default
    end
    subgraph lane_1["Tier 2"]
        direction LR
        n_c10["src: frame_host<br/>7 files, 97 symbols<br/>Core / utility"]:::cycle
        n_c5["src: page_view<br/>22 files, 612 symbols<br/>Core / utility"]:::cycle
        n_c11["include: download<br/>6 files, 37 symbols<br/>Core / utility"]:::default
    end
    subgraph lane_2["Tier 3"]
        direction LR
        n_c14["include: pres_hints<br/>5 files, 38 symbols<br/>Presentation / entry"]:::cycle
        n_c3["include: page_view<br/>35 files, 715 symbols<br/>Core / utility"]:::cycle
    end
    subgraph lane_3["Tier 4"]
        direction LR
        n_c13["include: fb_cmdline<br/>5 files, 54 symbols<br/>Core / utility"]:::cycle
        n_c6["include: http_cache<br/>20 files, 263 symbols<br/>Core / utility"]:::cycle
    end
    subgraph lane_4["Tier 5"]
        direction LR
        n_c1["src: tab<br/>50 files, 887 symbols<br/>Core / utility"]:::cycle
    end
    subgraph lane_5["Tier 6"]
        direction LR
        n_c9["src: media_decoder<br/>10 files, 112 symbols<br/>Core / utility"]:::cycle
        n_c4["include: bui_chrome<br/>28 files, 370 symbols<br/>Core / utility"]:::cycle
        n_c12["include: prefetch<br/>6 files, 93 symbols<br/>Core / utility"]:::cycle
        n_c19["include: subreq_batch<br/>2 files, 37 symbols<br/>Core / utility"]:::default
        n_c18["include: sha2<br/>2 files, 21 symbols<br/>Core / utility"]:::default
        n_c17["include: scroll_req<br/>3 files, 23 symbols<br/>Core / utility"]:::default
        n_c16["include: media_probe<br/>3 files, 25 symbols<br/>Core / utility"]:::default
    end
    subgraph lane_6["Tier 7"]
        direction LR
        n_c2["src: css<br/>43 files, 1324 symbols<br/>Core / utility"]:::cycle
    end
    subgraph lane_7["Tier 8"]
        direction LR
        n_c7["include: browser<br/>17 files, 255 symbols<br/>Core / utility"]:::cycle
        n_c15["include: css_counter<br/>3 files, 56 symbols<br/>Core / utility"]:::default
    end
    subgraph lane_8["Tier 9 - foundation"]
        direction LR
        n_c8["include: secure_fetch<br/>16 files, 340 symbols<br/>Core / utility"]:::cycle
    end
    n_c0 ==>|"2"| n_c10
    n_c0 ==>|"2"| n_c11
    n_c0 ==>|"3"| n_c5
    n_c1 -->|"1"| n_c12
    n_c1 -->|"1"| n_c16
    n_c1 -->|"1"| n_c17
    n_c1 -->|"1"| n_c18
    n_c1 -->|"1"| n_c19
    n_c1 ==>|"2"| n_c4
    n_c1 ==>|"3"| n_c9
    n_c10 -->|"1"| n_c3
    n_c13 -->|"1"| n_c1
    n_c14 ==>|"2"| n_c2
    n_c2 -->|"1"| n_c15
    n_c2 -->|"1"| n_c7
    n_c3 -->|"1"| n_c13
    n_c3 -->|"1"| n_c6
    n_c4 ==>|"3"| n_c2
    n_c5 -->|"1"| n_c14
    n_c5 ==>|"6"| n_c3
    n_c6 -->|"1"| n_c7
    n_c7 -->|"1"| n_c8
    n_c9 -->|"1"| n_c7
    n_c0 <-.-|"1 upward"| n_c1
    n_c3 <-.-|"4 upward"| n_c1
    n_c5 <-.-|"7 upward"| n_c1
    n_c1 <-.-|"1 upward"| n_c12
    n_c0 <-.-|"2 upward"| n_c2
    n_c1 <-.-|"3 upward"| n_c2
    n_c3 <-.-|"4 upward"| n_c2
    n_c5 <-.-|"1 upward"| n_c2
    n_c0 <-.-|"4 upward"| n_c3
    n_c0 <-.-|"1 upward"| n_c4
    n_c1 <-.-|"2 upward"| n_c4
    n_c3 <-.-|"2 upward"| n_c4
    n_c5 <-.-|"1 upward"| n_c4
    n_c0 <-.-|"1 upward"| n_c5
    n_c1 <-.-|"1 upward"| n_c6
    n_c5 <-.-|"1 upward"| n_c6
    n_c1 <-.-|"1 upward"| n_c7
    n_c1 <-.-|"1 upward"| n_c8
    n_c4 <-.-|"1 upward"| n_c8
    n_c6 <-.-|"1 upward"| n_c8
    n_c1 <-.-|"1 upward"| n_c9
    linkStyle 23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43 stroke:#f87171,stroke-width:2px;
    n_c0 ~~~ n_c10
    n_c10 ~~~ n_c14
    n_c14 ~~~ n_c13
    n_c13 ~~~ n_c1
    n_c1 ~~~ n_c9
    n_c9 ~~~ n_c2
    n_c2 ~~~ n_c7
    n_c7 ~~~ n_c8
```

---

## Execution Flows

Entry points are scored from `__main__` guards, `main` functions, entry-style names and files, and call-graph sources. Each flow walks resolved calls in call-site order (depth <= 4, <= 40 steps); numbers give the call order, dashed arrows revisit an already expanded callee, red arrows are recursion. Interactive version with zoom and per-node docs: `readmenator-apidocs/index.html#/flows`.

### `freedom_view.main`

`gui/freedom_view.c:37`, score 11: `main` in a compiled-language file; entry-style name `main`.

Call tree:

```mermaid
flowchart LR
    classDef entry fill:#0e7490,stroke:#22d3ee,color:#ecfeff,stroke-width:2px;
    classDef external fill:#1a1530,stroke:#a78bfa,color:#ede9fe;
    n_gui_freedom_view_c__main["freedom_view.main<br/>freedom_view.c:37"]:::entry
    n_src_html_parse_c__hp_parse["html_parse.hp_parse<br/>html_parse.c:368"]:::external
    n_src_html_parse_c__hp_config_default["html_parse.hp_config_default<br/>html_parse.c:349"]:::external
    n_src_html_parse_c__hp_validate_input["html_parse.hp_validate_input<br/>html_parse.c:358"]:::external
    n_src_html_parse_c__strip_scripts["html_parse.strip_scripts<br/>html_parse.c:60"]:::external
    n_src_html_parse_c__node_next["html_parse.node_next<br/>}#59; /* --- helpers --- static char *dup_bytes(...<br/>html_parse.c:37"]:::external
    n_src_html_parse_c__node_is_script["html_parse.node_is_script<br/>html_parse.c:54"]:::external
    n_src_html_parse_c__strip_event_handlers["html_parse.strip_event_handlers<br/>html_parse.c:326"]:::external
    n_src_html_parse_c__attr_is_event_handler["html_parse.attr_is_event_handler<br/>html_parse.c:47"]:::external
    n_include_html_parse_h__hp_get_title["html_parse.hp_get_title<br/>html_parse.h:73"]:::external
    n_include_html_parse_h__hp_extract_text["html_parse.hp_extract_text<br/>Owned, NUL-terminated buffers#59; release with h...<br/>html_parse.h:72"]:::external
    n_include_html_parse_h__hp_document_free["html_parse.hp_document_free<br/>with its RAW href and RAW media list.<br/>html_parse.h:143"]:::external
    n_gui_ui_render_c__ui_run_text_view["ui_render.ui_run_text_view<br/>ui_render.c:410"]:::external
    n_gui_ui_render_c__destroy_buffer["ui_render.destroy_buffer<br/>ui_render.c:122"]:::external
    n_include_html_parse_h__hp_free["html_parse.hp_free<br/>Returns every #lt;link rel=stylesheet#gt; in docume...<br/>html_parse.h:140"]:::external
    n_gui_freedom_view_c__main -.->|"recursion"| n_gui_freedom_view_c__main
    n_gui_freedom_view_c__main -->|"1"| n_src_html_parse_c__hp_parse
    n_src_html_parse_c__hp_parse -.->|"recursion"| n_src_html_parse_c__hp_parse
    n_src_html_parse_c__hp_parse -->|"1"| n_src_html_parse_c__hp_config_default
    n_src_html_parse_c__hp_config_default -.->|"recursion"| n_src_html_parse_c__hp_config_default
    n_src_html_parse_c__hp_parse -->|"2"| n_src_html_parse_c__hp_validate_input
    n_src_html_parse_c__hp_validate_input -.->|"recursion"| n_src_html_parse_c__hp_validate_input
    n_src_html_parse_c__hp_parse -->|"3"| n_src_html_parse_c__strip_scripts
    n_src_html_parse_c__strip_scripts -->|"1"| n_src_html_parse_c__node_next
    n_src_html_parse_c__strip_scripts -->|"2"| n_src_html_parse_c__node_is_script
    n_src_html_parse_c__hp_parse -->|"4"| n_src_html_parse_c__strip_event_handlers
    n_src_html_parse_c__strip_event_handlers -.-> n_src_html_parse_c__node_next
    n_src_html_parse_c__strip_event_handlers -->|"1"| n_src_html_parse_c__attr_is_event_handler
    n_gui_freedom_view_c__main -->|"2"| n_include_html_parse_h__hp_get_title
    n_include_html_parse_h__hp_get_title -.->|"recursion"| n_include_html_parse_h__hp_get_title
    n_gui_freedom_view_c__main -->|"3"| n_include_html_parse_h__hp_extract_text
    n_include_html_parse_h__hp_extract_text -.->|"recursion"| n_include_html_parse_h__hp_extract_text
    n_gui_freedom_view_c__main -->|"4"| n_include_html_parse_h__hp_document_free
    n_include_html_parse_h__hp_document_free -.->|"recursion"| n_include_html_parse_h__hp_document_free
    n_gui_freedom_view_c__main -->|"5"| n_gui_ui_render_c__ui_run_text_view
    n_gui_ui_render_c__ui_run_text_view -.->|"recursion"| n_gui_ui_render_c__ui_run_text_view
    n_gui_ui_render_c__ui_run_text_view -->|"1"| n_gui_ui_render_c__destroy_buffer
    n_gui_freedom_view_c__main -->|"6"| n_include_html_parse_h__hp_free
    n_include_html_parse_h__hp_free -.->|"recursion"| n_include_html_parse_h__hp_free
    linkStyle 0,2,4,6,14,16,18,20,23 stroke:#f87171,stroke-width:2px;
```

Cross-file sequence:

```mermaid
sequenceDiagram
    autonumber
    participant p_gui_freedom_view_c as freedom_view.c
    participant p_src_html_parse_c as html_parse.c
    participant p_include_html_parse_h as html_parse.h
    participant p_gui_ui_render_c as ui_render.c
    p_gui_freedom_view_c->>p_src_html_parse_c: hp_parse()
    p_gui_freedom_view_c->>p_include_html_parse_h: hp_get_title()
    p_gui_freedom_view_c->>p_include_html_parse_h: hp_extract_text()
    p_gui_freedom_view_c->>p_include_html_parse_h: hp_document_free()
    p_gui_freedom_view_c->>p_gui_ui_render_c: ui_run_text_view()
    p_gui_freedom_view_c->>p_include_html_parse_h: hp_free()
```

### `freedom.main`

`src/freedom.c:1316`, score 11: `main` in a compiled-language file; entry-style name `main`.

Call tree:

```mermaid
flowchart LR
    classDef entry fill:#0e7490,stroke:#22d3ee,color:#ecfeff,stroke-width:2px;
    classDef external fill:#1a1530,stroke:#a78bfa,color:#ede9fe;
    n_src_freedom_c__main["freedom.main<br/>freedom.c:1316"]:::entry
    n_gui_browser_ui_c__strcmp["browser_ui.strcmp<br/>browser_ui.c:3437"]:::external
    n_include_prefs_h__free["prefs.free<br/>prefs.h:72"]:::external
    n_src_prefs_c__prefs_format["prefs.prefs_format<br/>prefs.c:183"]:::external
    n_src_prefs_c__prefs_parse["prefs.prefs_parse<br/>prefs.c:247"]:::external
    n_src_prefs_c__prefs_free["prefs.prefs_free<br/>prefs.c:74"]:::external
    n_src_prefs_c__prefs_init["prefs.prefs_init<br/>prefs.c:66"]:::external
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy<br/>wamr_glue.c:71"]:::external
    n_src_prefs_c__url_valid["prefs.url_valid<br/>A representable URL: 1..PREFS_MAX_URL-1 bytes...<br/>prefs.c:26"]:::external
    n_src_prefs_c__bookmark_push["prefs.bookmark_push<br/>Appends a cleaned bookmark.<br/>prefs.c:91"]:::external
    n_src_prefs_c__history_push_back["prefs.history_push_back<br/>Appends a history entry at the BACK preservin...<br/>prefs.c:109"]:::external
    n_src_prefs_c__apply_kv["prefs.apply_kv<br/>} for (size_t i = 0#59; i #lt; p-#gt;history_len#59; ++i)...<br/>prefs.c:231"]:::external
    n_gui_browser_ui_c__prepare_fetch["browser_ui.prepare_fetch<br/>Builds cfg for url and applies the pre-fetch...<br/>browser_ui.c:2175"]:::external
    n_gui_browser_ui_c__host_from_url["browser_ui.host_from_url<br/>A plain-http URL whose realm self-authenticat...<br/>browser_ui.c:1263"]:::external
    n_gui_browser_ui_c__is_https_url["browser_ui.is_https_url<br/>browser_ui.c:1248"]:::external
    n_src_hostblock_c__hb_check["hostblock.hb_check<br/>hostblock.c:193"]:::external
    n_src_hostblock_c__lower["hostblock.lower<br/>hostblock.c:107"]:::external
    n_src_hostblock_c__table_contains["hostblock.table_contains<br/>hostblock.c:92"]:::external
    n_include_hls_h__domain["hls.domain<br/>hls.h:87"]:::external
    n_src_hls_c__hls_mirror_url["hls.hls_mirror_url<br/>hls.c:348"]:::external
    n_include_browser_h__browser_is_exception["browser.browser_is_exception<br/>Scroll offset of the CURRENT entry (spec/anch...<br/>browser.h:131"]:::external
    n_src_browser_c__browser_add_exception["browser.browser_add_exception<br/>browser.c:571"]:::external
    n_src_browser_c__browser_set_url_bar["browser.browser_set_url_bar<br/>browser.c:221"]:::external
    n_src_browser_c__browser_commit_url_bar["browser.browser_commit_url_bar<br/>browser.c:233"]:::external
    n_src_browser_c__browser_url_bar_insert["browser.browser_url_bar_insert<br/>browser.c:425"]:::external
    n_src_browser_c__browser_url_bar_backspace["browser.browser_url_bar_backspace<br/>browser.c:440"]:::external
    n_src_browser_c__browser_url_bar_delete["browser.browser_url_bar_delete<br/>browser.c:454"]:::external
    n_src_browser_c__browser_url_bar_move_cursor["browser.browser_url_bar_move_cursor<br/>browser.c:465"]:::external
    n_src_browser_c__browser_url_bar_clear["browser.browser_url_bar_clear<br/>browser.c:499"]:::external
    n_src_browser_c__browser_url_bar_extend_cursor["browser.browser_url_bar_extend_cursor<br/>browser.c:475"]:::external
    n_src_browser_c__browser_url_bar_set_cursor["browser.browser_url_bar_set_cursor<br/>browser.c:484"]:::external
    n_src_browser_c__browser_url_bar_select_all["browser.browser_url_bar_select_all<br/>browser.c:492"]:::external
    n_gui_browser_ui_c__apply_operator_override["browser_ui.apply_operator_override<br/>browser_ui.c:1763"]:::external
    n_src_freedom_c__main -.->|"recursion"| n_src_freedom_c__main
    n_src_freedom_c__main -->|"1"| n_gui_browser_ui_c__strcmp
    n_gui_browser_ui_c__strcmp -.->|"recursion"| n_gui_browser_ui_c__strcmp
    n_gui_browser_ui_c__strcmp -->|"1"| n_include_prefs_h__free
    n_include_prefs_h__free -->|"1"| n_src_prefs_c__prefs_format
    n_src_prefs_c__prefs_format -.->|"recursion"| n_src_prefs_c__prefs_format
    n_src_prefs_c__prefs_format -.->|"recursion"| n_include_prefs_h__free
    n_include_prefs_h__free -->|"2"| n_src_prefs_c__prefs_parse
    n_src_prefs_c__prefs_parse -.->|"recursion"| n_src_prefs_c__prefs_parse
    n_src_prefs_c__prefs_parse -->|"1"| n_src_prefs_c__prefs_free
    n_src_prefs_c__prefs_parse -->|"2"| n_src_prefs_c__prefs_init
    n_src_prefs_c__prefs_parse -->|"3"| n_src_wamr_glue_c__memcpy
    n_src_prefs_c__prefs_parse -->|"4"| n_src_prefs_c__url_valid
    n_src_prefs_c__prefs_parse -->|"5"| n_src_prefs_c__bookmark_push
    n_src_prefs_c__prefs_parse -->|"6"| n_src_prefs_c__history_push_back
    n_src_prefs_c__prefs_parse -->|"7"| n_src_prefs_c__apply_kv
    n_gui_browser_ui_c__strcmp -->|"2"| n_gui_browser_ui_c__prepare_fetch
    n_gui_browser_ui_c__prepare_fetch -->|"1"| n_gui_browser_ui_c__host_from_url
    n_gui_browser_ui_c__host_from_url -->|"1"| n_gui_browser_ui_c__is_https_url
    n_gui_browser_ui_c__host_from_url -->|"2"| n_src_wamr_glue_c__memcpy
    n_gui_browser_ui_c__prepare_fetch -->|"2"| n_src_hostblock_c__hb_check
    n_src_hostblock_c__hb_check -.->|"recursion"| n_src_hostblock_c__hb_check
    n_src_hostblock_c__hb_check -->|"1"| n_src_hostblock_c__lower
    n_src_hostblock_c__hb_check -->|"2"| n_src_hostblock_c__table_contains
    n_gui_browser_ui_c__prepare_fetch -->|"3"| n_include_hls_h__domain
    n_include_hls_h__domain -->|"1"| n_src_hls_c__hls_mirror_url
    n_gui_browser_ui_c__prepare_fetch -->|"4"| n_include_browser_h__browser_is_exception
    n_include_browser_h__browser_is_exception -.->|"recursion"| n_include_browser_h__browser_is_exception
    n_include_browser_h__browser_is_exception -->|"1"| n_src_browser_c__browser_add_exception
    n_include_browser_h__browser_is_exception -->|"2"| n_src_browser_c__browser_set_url_bar
    n_include_browser_h__browser_is_exception -->|"3"| n_src_browser_c__browser_commit_url_bar
    n_include_browser_h__browser_is_exception -->|"4"| n_src_browser_c__browser_url_bar_insert
    n_include_browser_h__browser_is_exception -->|"5"| n_src_browser_c__browser_url_bar_backspace
    n_include_browser_h__browser_is_exception -->|"6"| n_src_browser_c__browser_url_bar_delete
    n_include_browser_h__browser_is_exception -->|"7"| n_src_browser_c__browser_url_bar_move_cursor
    n_include_browser_h__browser_is_exception -->|"8"| n_src_browser_c__browser_url_bar_clear
    n_include_browser_h__browser_is_exception -->|"9"| n_src_browser_c__browser_url_bar_extend_cursor
    n_include_browser_h__browser_is_exception -->|"10"| n_src_browser_c__browser_url_bar_set_cursor
    n_include_browser_h__browser_is_exception -->|"11"| n_src_browser_c__browser_url_bar_select_all
    n_gui_browser_ui_c__prepare_fetch -->|"5"| n_gui_browser_ui_c__apply_operator_override
    linkStyle 0,2,5,6,8,21,27 stroke:#f87171,stroke-width:2px;
```

Cross-file sequence:

```mermaid
sequenceDiagram
    autonumber
    participant p_src_freedom_c as freedom.c
    participant p_gui_browser_ui_c as browser_ui.c
    participant p_include_prefs_h as prefs.h
    participant p_src_prefs_c as prefs.c
    participant p_src_wamr_glue_c as wamr_glue.c
    participant p_src_hostblock_c as hostblock.c
    participant p_include_hls_h as hls.h
    participant p_src_hls_c as hls.c
    participant p_include_browser_h as browser.h
    participant p_src_browser_c as browser.c
    p_src_freedom_c->>p_gui_browser_ui_c: strcmp()
    p_gui_browser_ui_c->>p_include_prefs_h: free()
    p_include_prefs_h->>p_src_prefs_c: prefs_format()
    p_src_prefs_c->>p_include_prefs_h: free()
    p_include_prefs_h->>p_src_prefs_c: prefs_parse()
    p_src_prefs_c->>p_src_wamr_glue_c: memcpy()
    p_gui_browser_ui_c->>p_src_wamr_glue_c: memcpy()
    p_gui_browser_ui_c->>p_src_hostblock_c: hb_check()
    p_gui_browser_ui_c->>p_include_hls_h: domain()
    p_include_hls_h->>p_src_hls_c: hls_mirror_url()
    p_gui_browser_ui_c->>p_include_browser_h: browser_is_exception()
    p_include_browser_h->>p_src_browser_c: browser_add_exception()
    p_include_browser_h->>p_src_browser_c: browser_set_url_bar()
    p_include_browser_h->>p_src_browser_c: browser_commit_url_bar()
    p_include_browser_h->>p_src_browser_c: browser_url_bar_insert()
    p_include_browser_h->>p_src_browser_c: browser_url_bar_backspace()
    p_include_browser_h->>p_src_browser_c: browser_url_bar_delete()
    p_include_browser_h->>p_src_browser_c: browser_url_bar_move_cursor()
    p_include_browser_h->>p_src_browser_c: browser_url_bar_clear()
    p_include_browser_h->>p_src_browser_c: browser_url_bar_extend_cursor()
    p_include_browser_h->>p_src_browser_c: browser_url_bar_set_cursor()
    p_include_browser_h->>p_src_browser_c: browser_url_bar_select_all()
```

### `gen_psl.main`

`tools/gen_psl.c:67`, score 11: `main` in a compiled-language file; entry-style name `main`.

Call tree:

```mermaid
flowchart LR
    classDef default fill:#111827,stroke:#38bdf8,color:#e5e7eb;
    classDef entry fill:#0e7490,stroke:#22d3ee,color:#ecfeff,stroke-width:2px;
    classDef external fill:#1a1530,stroke:#a78bfa,color:#ede9fe;
    n_tools_gen_psl_c__main["gen_psl.main<br/>gen_psl.c:67"]:::entry
    n_tools_gen_psl_c__ascii_lower["gen_psl.ascii_lower<br/>/* Sorts then drops adjacent duplicates in pl...<br/>gen_psl.c:55"]:::default
    n_tools_gen_psl_c__vec_push["gen_psl.vec_push<br/>gen_psl.c:27"]:::default
    n_tools_gen_psl_c__sort_unique["gen_psl.sort_unique<br/>v-#gt;cap = v-#gt;cap ?<br/>gen_psl.c:43"]:::default
    n_gui_browser_ui_c__strcmp["browser_ui.strcmp<br/>browser_ui.c:3437"]:::external
    n_include_prefs_h__free["prefs.free<br/>prefs.h:72"]:::external
    n_src_prefs_c__prefs_format["prefs.prefs_format<br/>prefs.c:183"]:::external
    n_src_prefs_c__prefs_parse["prefs.prefs_parse<br/>prefs.c:247"]:::external
    n_gui_browser_ui_c__prepare_fetch["browser_ui.prepare_fetch<br/>Builds cfg for url and applies the pre-fetch...<br/>browser_ui.c:2175"]:::external
    n_gui_browser_ui_c__host_from_url["browser_ui.host_from_url<br/>A plain-http URL whose realm self-authenticat...<br/>browser_ui.c:1263"]:::external
    n_src_hostblock_c__hb_check["hostblock.hb_check<br/>hostblock.c:193"]:::external
    n_include_hls_h__domain["hls.domain<br/>hls.h:87"]:::external
    n_include_browser_h__browser_is_exception["browser.browser_is_exception<br/>Scroll offset of the CURRENT entry (spec/anch...<br/>browser.h:131"]:::external
    n_gui_browser_ui_c__apply_operator_override["browser_ui.apply_operator_override<br/>browser_ui.c:1763"]:::external
    n_gui_browser_ui_c__hb_is_allowlisted["browser_ui.hb_is_allowlisted<br/>browser_ui.c:2125"]:::external
    n_include_tls_impersonate_h__ti_should_impersonate["tls_impersonate.ti_should_impersonate<br/>The double opt-in + user-flag gate (pure).<br/>tls_impersonate.h:56"]:::external
    n_src_net_realm_c__nr_classify_url["net_realm.nr_classify_url<br/>net_realm.c:68"]:::external
    n_include_net_realm_h__nr_realm_name["net_realm.nr_realm_name<br/>1 iff plain http:// is acceptable for this re...<br/>net_realm.h:69"]:::external
    n_include_browser_h__browser_commit_pending["browser.browser_commit_pending<br/>Provisional navigation (spec/browser.md 3c).<br/>browser.h:107"]:::external
    n_gui_browser_ui_c__clear_doc["browser_ui.clear_doc<br/>Releases the structured render of the previou...<br/>browser_ui.c:1611"]:::external
    n_gui_browser_ui_c__free_inputs["browser_ui.free_inputs<br/>are not text-editable -- they are tracked via...<br/>browser_ui.c:1328"]:::external
    n_gui_browser_ui_c__free_images["browser_ui.free_images<br/>static int input_is_editable(int input_type)...<br/>browser_ui.c:1336"]:::external
    n_gui_browser_ui_c__set_doc["browser_ui.set_doc<br/>The ONE way the window's document changes: ev...<br/>browser_ui.c:1604"]:::external
    n_include_render_doc_h__rd_free["render_doc.rd_free<br/>Builds the paint-ready document from an inert...<br/>render_doc.h:325"]:::external
    n_gui_browser_ui_c__set_cache["browser_ui.set_cache<br/>if (w-#gt;doc != NULL) { rd_free(w-#gt;doc)#59; set_do...<br/>browser_ui.c:1629"]:::external
    n_gui_browser_ui_c__gui_quiesce["browser_ui.gui_quiesce<br/>browser_ui.c:19364"]:::external
    n_gui_browser_ui_c__load_requests_reset["browser_ui.load_requests_reset<br/>Releases the structured render of the previou...<br/>browser_ui.c:1621"]:::external
    n_include_browser_h__browser_set_page["browser.browser_set_page<br/>browser.h:85"]:::external
    n_src_browser_c__browser_navigate["browser.browser_navigate<br/>browser.c:289"]:::external
    n_src_browser_c__browser_back["browser.browser_back<br/>browser.c:365"]:::external
    n_src_browser_c__browser_forward["browser.browser_forward<br/>browser.c:378"]:::external
    n_src_browser_c__browser_push_state["browser.browser_push_state<br/>browser.c:321"]:::external
    n_src_browser_c__browser_replace_state["browser.browser_replace_state<br/>browser.c:329"]:::external
    n_gui_browser_ui_c__fetch_launch["browser_ui.fetch_launch<br/>Spawns a detached worker to fetch url under c...<br/>browser_ui.c:2411"]:::external
    n_gui_browser_ui_c__nav_supersede["browser_ui.nav_supersede<br/>Cancels the active tab's network navigation (...<br/>browser_ui.c:2403"]:::external
    n_include_nav_token_h__nt_new["nav_token.nt_new<br/>nav_token.h:20"]:::external
    n_include_nav_token_h__nt_ref["nav_token.nt_ref<br/>nav_token.h:21"]:::external
    n_tools_gen_psl_c__main -.->|"recursion"| n_tools_gen_psl_c__main
    n_tools_gen_psl_c__main -->|"1"| n_tools_gen_psl_c__ascii_lower
    n_tools_gen_psl_c__main -->|"2"| n_tools_gen_psl_c__vec_push
    n_tools_gen_psl_c__main -->|"3"| n_tools_gen_psl_c__sort_unique
    n_tools_gen_psl_c__sort_unique -->|"1"| n_gui_browser_ui_c__strcmp
    n_gui_browser_ui_c__strcmp -.->|"recursion"| n_gui_browser_ui_c__strcmp
    n_gui_browser_ui_c__strcmp -->|"1"| n_include_prefs_h__free
    n_include_prefs_h__free -->|"1"| n_src_prefs_c__prefs_format
    n_include_prefs_h__free -->|"2"| n_src_prefs_c__prefs_parse
    n_gui_browser_ui_c__strcmp -->|"2"| n_gui_browser_ui_c__prepare_fetch
    n_gui_browser_ui_c__prepare_fetch -->|"1"| n_gui_browser_ui_c__host_from_url
    n_gui_browser_ui_c__prepare_fetch -->|"2"| n_src_hostblock_c__hb_check
    n_gui_browser_ui_c__prepare_fetch -->|"3"| n_include_hls_h__domain
    n_gui_browser_ui_c__prepare_fetch -->|"4"| n_include_browser_h__browser_is_exception
    n_gui_browser_ui_c__prepare_fetch -->|"5"| n_gui_browser_ui_c__apply_operator_override
    n_gui_browser_ui_c__prepare_fetch -->|"6"| n_gui_browser_ui_c__hb_is_allowlisted
    n_gui_browser_ui_c__prepare_fetch -->|"7"| n_include_tls_impersonate_h__ti_should_impersonate
    n_gui_browser_ui_c__prepare_fetch -->|"8"| n_src_net_realm_c__nr_classify_url
    n_gui_browser_ui_c__prepare_fetch -->|"9"| n_include_net_realm_h__nr_realm_name
    n_gui_browser_ui_c__strcmp -->|"3"| n_include_browser_h__browser_commit_pending
    n_include_browser_h__browser_commit_pending -.->|"recursion"| n_include_browser_h__browser_commit_pending
    n_gui_browser_ui_c__strcmp -->|"4"| n_gui_browser_ui_c__clear_doc
    n_gui_browser_ui_c__clear_doc -->|"1"| n_gui_browser_ui_c__free_inputs
    n_gui_browser_ui_c__clear_doc -->|"2"| n_gui_browser_ui_c__free_images
    n_gui_browser_ui_c__clear_doc -->|"3"| n_gui_browser_ui_c__set_doc
    n_gui_browser_ui_c__clear_doc -->|"4"| n_include_render_doc_h__rd_free
    n_gui_browser_ui_c__strcmp -->|"5"| n_gui_browser_ui_c__set_cache
    n_gui_browser_ui_c__set_cache -->|"1"| n_gui_browser_ui_c__gui_quiesce
    n_gui_browser_ui_c__set_cache -->|"2"| n_gui_browser_ui_c__load_requests_reset
    n_gui_browser_ui_c__set_cache -.-> n_include_prefs_h__free
    n_gui_browser_ui_c__strcmp -->|"6"| n_include_browser_h__browser_set_page
    n_include_browser_h__browser_set_page -->|"1"| n_src_browser_c__browser_navigate
    n_include_browser_h__browser_set_page -->|"2"| n_src_browser_c__browser_back
    n_include_browser_h__browser_set_page -->|"3"| n_src_browser_c__browser_forward
    n_include_browser_h__browser_set_page -->|"4"| n_src_browser_c__browser_push_state
    n_include_browser_h__browser_set_page -->|"5"| n_src_browser_c__browser_replace_state
    n_gui_browser_ui_c__strcmp -->|"7"| n_gui_browser_ui_c__fetch_launch
    n_gui_browser_ui_c__fetch_launch -->|"1"| n_gui_browser_ui_c__nav_supersede
    n_gui_browser_ui_c__fetch_launch -->|"2"| n_include_nav_token_h__nt_new
    n_gui_browser_ui_c__fetch_launch -->|"3"| n_include_nav_token_h__nt_ref
    linkStyle 0,5,20 stroke:#f87171,stroke-width:2px;
```

Cross-file sequence:

```mermaid
sequenceDiagram
    autonumber
    participant p_tools_gen_psl_c as gen_psl.c
    participant p_gui_browser_ui_c as browser_ui.c
    participant p_include_prefs_h as prefs.h
    participant p_src_prefs_c as prefs.c
    participant p_src_hostblock_c as hostblock.c
    participant p_include_hls_h as hls.h
    participant p_include_browser_h as browser.h
    participant p_include_tls_impersonate_h as tls_impersonate.h
    participant p_src_net_realm_c as net_realm.c
    participant p_include_net_realm_h as net_realm.h
    participant p_include_render_doc_h as render_doc.h
    participant p_src_browser_c as browser.c
    participant p_include_nav_token_h as nav_token.h
    p_tools_gen_psl_c->>p_gui_browser_ui_c: strcmp()
    p_gui_browser_ui_c->>p_include_prefs_h: free()
    p_include_prefs_h->>p_src_prefs_c: prefs_format()
    p_include_prefs_h->>p_src_prefs_c: prefs_parse()
    p_gui_browser_ui_c->>p_src_hostblock_c: hb_check()
    p_gui_browser_ui_c->>p_include_hls_h: domain()
    p_gui_browser_ui_c->>p_include_browser_h: browser_is_exception()
    p_gui_browser_ui_c->>p_include_tls_impersonate_h: ti_should_impersonate()
    p_gui_browser_ui_c->>p_src_net_realm_c: nr_classify_url()
    p_gui_browser_ui_c->>p_include_net_realm_h: nr_realm_name()
    p_gui_browser_ui_c->>p_include_browser_h: browser_commit_pending()
    p_gui_browser_ui_c->>p_include_render_doc_h: rd_free()
    p_gui_browser_ui_c->>p_include_browser_h: browser_set_page()
    p_include_browser_h->>p_src_browser_c: browser_navigate()
    p_include_browser_h->>p_src_browser_c: browser_back()
    p_include_browser_h->>p_src_browser_c: browser_forward()
    p_include_browser_h->>p_src_browser_c: browser_push_state()
    p_include_browser_h->>p_src_browser_c: browser_replace_state()
    p_gui_browser_ui_c->>p_include_nav_token_h: nt_new()
    p_gui_browser_ui_c->>p_include_nav_token_h: nt_ref()
```

---
