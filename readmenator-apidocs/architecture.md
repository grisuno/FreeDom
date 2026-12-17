# freedom-0.0.3 Architecture and Execution Flows

[Back to index](index.md)

## Architecture Overview

26 components stacked in 8 dependency tiers (weighted Eades-Lin-Smyth ordering: arrows point from dependent to dependency, top to bottom). Labels are import counts, thick arrows the top quartile; 28 transitively implied edges are omitted. Dashed red arrows are upward dependencies: the smallest set of imports that closes every cycle and breaks the layering. Cyan components hold entry points. Interactive version: `readmenator-apidocs/index.html#/flows`.

Upward dependencies to fix first: `src: page_view_internal` -> `src: tab_internal` (12 imports); `src: tab_internal` -> `include: tab` (8 imports); `src: page_view_internal` -> `include: tab` (6 imports); `src: page_view_internal` -> `src: css_internal` (6 imports); `src: prefetch` -> `src: tab_internal` (4 imports); `src: ext_api` -> `include: tab` (4 imports); `src: svg_render` -> `src: tab_internal` (3 imports); `src: svg_render` -> `src: css_internal` (3 imports); `src: ext_api` -> `src: page_view_internal` (3 imports); `include: bui_chrome` -> `src: page_view_internal` (3 imports); `src: tab_internal` -> `src: tab_parent` (2 imports); `src: text_shape` -> `src: page_view_internal` (2 imports); `src: svg_render` -> `src: page_view_internal` (2 imports); `src: tab_child_ev` -> `src: tab_internal` (2 imports); `src: secure_fetch` -> `src: tab_internal` (2 imports); `src: ext_api` -> `src: tab_internal` (2 imports); `include: http_cache` -> `src: page_view_internal` (2 imports); `src: text_shape` -> `include: tab` (1 imports); `src: text_shape` -> `src: tab_internal` (1 imports); `src: text_shape` -> `src: ext_api` (1 imports); `src: prefetch` -> `include: tab` (1 imports); `include: pres_hints` -> `src: page_view_internal` (1 imports); `include: pres_hints` -> `src: css_internal` (1 imports); `src: page_view_internal` -> `src: tab_parent` (1 imports); `src: secure_fetch` -> `src: page_view_internal` (1 imports); `include: http_cache` -> `src: tab_internal` (1 imports); `gui` -> `include: tab` (1 imports); `include: mse_player` -> `src: tab_internal` (1 imports); `include: mse_player` -> `src: page_view_internal` (1 imports); `include: bui_chrome` -> `src: prefetch` (1 imports); `include: bui_chrome` -> `src: css_internal` (1 imports)

```mermaid
flowchart TB
    classDef cycle fill:#1f1530,stroke:#f472b6,color:#fce7f3,stroke-width:2px;
    classDef default fill:#111827,stroke:#38bdf8,color:#e5e7eb;
    classDef entry fill:#0e7490,stroke:#22d3ee,color:#ecfeff,stroke-width:2px;
    subgraph lane_0["Tier 1 - entry / orchestration"]
        direction LR
        n_c17["src: page_view<br/>4 files, 121 symbols<br/>Core / utility"]:::default
        n_c0["include: tab<br/>74 files, 777 symbols<br/>Core / utility"]:::cycle
        n_c10["src: tab_parent<br/>21 files, 418 symbols<br/>Core / utility"]:::cycle
        n_d_tools["tools<br/>17 files, 78 symbols<br/>Core / utility"]:::default
        n_d_fuzz["fuzz<br/>1 files, 4 symbols<br/>Core / utility"]:::default
        n_d__root_["(root)<br/>6 files, 3 symbols<br/>Core / utility"]:::entry
        n_c20["tools<br/>4 files, 14 symbols<br/>Core / utility"]:::default
    end
    subgraph lane_1["Tier 2"]
        direction LR
        n_c1["src: tab_internal<br/>86 files, 1069 symbols<br/>Core / utility"]:::cycle
        n_c14["include: download<br/>6 files, 37 symbols<br/>Core / utility"]:::default
    end
    subgraph lane_2["Tier 3"]
        direction LR
        n_c3["src: css_internal<br/>34 files, 1047 symbols<br/>Core / utility"]:::cycle
        n_c16["src: tab_child_ev<br/>6 files, 107 symbols<br/>Core / utility"]:::cycle
        n_c22["include: subreq_batch<br/>2 files, 37 symbols<br/>Core / utility"]:::default
        n_c21["include: sha2<br/>2 files, 21 symbols<br/>Core / utility"]:::default
        n_c19["include: sel_syntax<br/>3 files, 24 symbols<br/>Core / utility"]:::default
        n_c18["include: media_probe<br/>3 files, 25 symbols<br/>Core / utility"]:::default
    end
    subgraph lane_3["Tier 4"]
        direction LR
        n_c2["src: page_view_internal<br/>61 files, 1652 symbols<br/>Core / utility"]:::cycle
    end
    subgraph lane_4["Tier 5"]
        direction LR
        n_c13["src: svg_render<br/>11 files, 172 symbols<br/>Core / utility"]:::cycle
        n_c4["src: secure_fetch<br/>32 files, 551 symbols<br/>Core / utility"]:::cycle
        n_c12["src: prefetch<br/>13 files, 146 symbols<br/>Core / utility"]:::cycle
        n_c8["include: mse_player<br/>21 files, 287 symbols<br/>Core / utility"]:::cycle
        n_c15["include: pres_hints<br/>5 files, 38 symbols<br/>Presentation / entry"]:::cycle
    end
    subgraph lane_5["Tier 6"]
        direction LR
        n_c5["src: ext_api<br/>35 files, 755 symbols<br/>Core / utility"]:::cycle
        n_c6["include: http_cache<br/>23 files, 286 symbols<br/>Core / utility"]:::cycle
    end
    subgraph lane_6["Tier 7"]
        direction LR
        n_c9["include: bui_chrome<br/>21 files, 332 symbols<br/>Core / utility"]:::cycle
        n_c7["gui<br/>30 files, 1326 symbols<br/>Core / utility"]:::cycle
    end
    subgraph lane_7["Tier 8 - foundation"]
        direction LR
        n_c11["src: text_shape<br/>13 files, 198 symbols<br/>Core / utility"]:::cycle
    end
    n_c0 ==>|"7"| n_c1
    n_c0 ==>|"2"| n_c14
    n_c1 -->|"1"| n_c16
    n_c1 -->|"1"| n_c18
    n_c1 -->|"1"| n_c19
    n_c1 -->|"1"| n_c21
    n_c1 -->|"1"| n_c22
    n_c1 -->|"1"| n_c3
    n_c10 ==>|"6"| n_c1
    n_c12 -->|"1"| n_c11
    n_c12 -->|"1"| n_c5
    n_c13 -->|"1"| n_c11
    n_c17 -->|"1"| n_c2
    n_c2 ==>|"2"| n_c12
    n_c2 -->|"1"| n_c13
    n_c2 -->|"1"| n_c15
    n_c2 ==>|"2"| n_c4
    n_c2 -->|"1"| n_c8
    n_c3 ==>|"17"| n_c2
    n_c4 -->|"1"| n_c5
    n_c4 -->|"1"| n_c6
    n_c5 ==>|"2"| n_c9
    n_c6 -->|"1"| n_c7
    n_c9 -->|"1"| n_c11
    n_c0 <-.-|"8 upward"| n_c1
    n_c10 <-.-|"2 upward"| n_c1
    n_c0 <-.-|"1 upward"| n_c11
    n_c1 <-.-|"1 upward"| n_c11
    n_c2 <-.-|"2 upward"| n_c11
    n_c5 <-.-|"1 upward"| n_c11
    n_c0 <-.-|"1 upward"| n_c12
    n_c1 <-.-|"4 upward"| n_c12
    n_c1 <-.-|"3 upward"| n_c13
    n_c2 <-.-|"2 upward"| n_c13
    n_c3 <-.-|"3 upward"| n_c13
    n_c2 <-.-|"1 upward"| n_c15
    n_c3 <-.-|"1 upward"| n_c15
    n_c1 <-.-|"2 upward"| n_c16
    n_c0 <-.-|"6 upward"| n_c2
    n_c1 <-.-|"12 upward"| n_c2
    n_c10 <-.-|"1 upward"| n_c2
    n_c3 <-.-|"6 upward"| n_c2
    n_c1 <-.-|"2 upward"| n_c4
    n_c2 <-.-|"1 upward"| n_c4
    n_c0 <-.-|"4 upward"| n_c5
    n_c1 <-.-|"2 upward"| n_c5
    n_c2 <-.-|"3 upward"| n_c5
    n_c1 <-.-|"1 upward"| n_c6
    n_c2 <-.-|"2 upward"| n_c6
    n_c0 <-.-|"1 upward"| n_c7
    n_c1 <-.-|"1 upward"| n_c8
    n_c2 <-.-|"1 upward"| n_c8
    n_c12 <-.-|"1 upward"| n_c9
    n_c2 <-.-|"3 upward"| n_c9
    n_c3 <-.-|"1 upward"| n_c9
    linkStyle 24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54 stroke:#f87171,stroke-width:2px;
    n_c17 ~~~ n_c1
    n_c1 ~~~ n_c3
    n_c3 ~~~ n_c2
    n_c2 ~~~ n_c13
    n_c13 ~~~ n_c5
    n_c5 ~~~ n_c9
    n_c9 ~~~ n_c11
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
    n_src_html_parse_c__hp_parse["html_parse.hp_parse<br/>html_parse.c:389"]:::external
    n_src_html_parse_c__hp_config_default["html_parse.hp_config_default<br/>html_parse.c:370"]:::external
    n_src_html_parse_c__hp_validate_input["html_parse.hp_validate_input<br/>html_parse.c:379"]:::external
    n_src_html_parse_c__strip_scripts["html_parse.strip_scripts<br/>html_parse.c:60"]:::external
    n_src_html_parse_c__node_next["html_parse.node_next<br/>}#59; /* --- helpers --- static char *dup_bytes(...<br/>html_parse.c:37"]:::external
    n_src_html_parse_c__node_is_script["html_parse.node_is_script<br/>html_parse.c:54"]:::external
    n_src_html_parse_c__strip_event_handlers["html_parse.strip_event_handlers<br/>html_parse.c:347"]:::external
    n_src_html_parse_c__attr_is_event_handler["html_parse.attr_is_event_handler<br/>html_parse.c:47"]:::external
    n_include_html_parse_h__hp_get_title["html_parse.hp_get_title<br/>html_parse.h:73"]:::external
    n_include_html_parse_h__hp_extract_text["html_parse.hp_extract_text<br/>Owned, NUL-terminated buffers#59; release with h...<br/>html_parse.h:72"]:::external
    n_include_html_parse_h__hp_document_free["html_parse.hp_document_free<br/>with its RAW href and RAW media list.<br/>html_parse.h:148"]:::external
    n_gui_ui_render_c__ui_run_text_view["ui_render.ui_run_text_view<br/>ui_render.c:410"]:::external
    n_gui_ui_render_c__destroy_buffer["ui_render.destroy_buffer<br/>ui_render.c:122"]:::external
    n_include_html_parse_h__hp_free["html_parse.hp_free<br/>Returns every #lt;link rel=stylesheet#gt; in docume...<br/>html_parse.h:145"]:::external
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

`src/freedom.c:1422`, score 11: `main` in a compiled-language file; entry-style name `main`.

Call tree:

```mermaid
flowchart LR
    classDef default fill:#111827,stroke:#38bdf8,color:#e5e7eb;
    classDef entry fill:#0e7490,stroke:#22d3ee,color:#ecfeff,stroke-width:2px;
    classDef external fill:#1a1530,stroke:#a78bfa,color:#ede9fe;
    n_src_freedom_c__main["freedom.main<br/>freedom.c:1422"]:::entry
    n_gui_bui_tabs_c__strcmp["bui_tabs.strcmp<br/>bui_tabs.c:207"]:::external
    n_gui_bui_shared_h__prepare_fetch["bui_shared.prepare_fetch<br/>bui_shared.h:99"]:::external
    n_gui_bui_shared_h__clear_doc["bui_shared.clear_doc<br/>bui_shared.h:58"]:::external
    n_gui_bui_shared_h__set_cache["bui_shared.set_cache<br/>bui_shared.h:60"]:::external
    n_gui_bui_shared_h__fetch_launch["bui_shared.fetch_launch<br/>bui_shared.h:103"]:::external
    n_gui_bui_shared_h__remember_visit["bui_shared.remember_visit<br/>bui_shared.h:28"]:::external
    n_gui_bui_shared_h__show_busy["bui_shared.show_busy<br/>bui_shared.h:138"]:::external
    n_src_browser_c__browser_set_url_bar["browser.browser_set_url_bar<br/>browser.c:223"]:::external
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy<br/>wamr_glue.c:71"]:::external
    n_gui_bui_shared_h__render_current_ex["bui_shared.render_current_ex<br/>bui_shared.h:135"]:::external
    n_src_css_color_c__strncmp["css_color.strncmp<br/>css_color.c:743"]:::external
    n_tests_test_css_color_c__oklch["test_css_color.oklch<br/>test_css_color.c:176"]:::external
    n_src_css_color_c__parse_lab_family["css_color.parse_lab_family<br/>double fy = (L + 16.0) / 116.0, fx = a / 500....<br/>css_color.c:643"]:::external
    n_src_css_color_c__parse_component["css_color.parse_component<br/>Parses one rgb() component in [b, e).<br/>css_color.c:310"]:::external
    n_src_css_color_c__lab_comp["css_color.lab_comp<br/>One component: a #lt;number#gt;, a #lt;percentage#gt; (sc...<br/>css_color.c:581"]:::external
    n_src_css_color_c__oklab_to_rgb["css_color.oklab_to_rgb<br/>css_color.c:616"]:::external
    n_src_css_color_c__lab_to_rgb["css_color.lab_to_rgb<br/>return (unsigned char)cc_round(v * 255.0)#59; }...<br/>css_color.c:627"]:::external
    n_src_css_color_c__parse_named["css_color.parse_named<br/>css_color.c:715"]:::external
    n_include_media_decoder_h__media_decoder_run["media_decoder.media_decoder_run<br/>Entry point for the decoder child process.<br/>media_decoder.h:102"]:::external
    n_include_gpu_proc_h__gpu_proc_main["gpu_proc.gpu_proc_main<br/>exe: the binary to exec with --gpu-process (N...<br/>gpu_proc.h:49"]:::external
    n_include_tab_h__tab_worker_dispatch["tab.tab_worker_dispatch<br/>tab.h:202"]:::external
    n_src_freedom_c__print_usage["freedom.print_usage<br/>freedom.c:60"]:::default
    n_tests_test_settings_page_c__render["test_settings_page.render<br/>test_settings_page.c:25"]:::external
    n_src_freedom_c__main -.->|"recursion"| n_src_freedom_c__main
    n_src_freedom_c__main -->|"1"| n_gui_bui_tabs_c__strcmp
    n_gui_bui_tabs_c__strcmp -.->|"recursion"| n_gui_bui_tabs_c__strcmp
    n_gui_bui_tabs_c__strcmp -->|"1"| n_gui_bui_shared_h__prepare_fetch
    n_gui_bui_shared_h__prepare_fetch -.->|"recursion"| n_gui_bui_shared_h__prepare_fetch
    n_gui_bui_tabs_c__strcmp -->|"2"| n_gui_bui_shared_h__clear_doc
    n_gui_bui_shared_h__clear_doc -.->|"recursion"| n_gui_bui_shared_h__clear_doc
    n_gui_bui_tabs_c__strcmp -->|"3"| n_gui_bui_shared_h__set_cache
    n_gui_bui_shared_h__set_cache -.->|"recursion"| n_gui_bui_shared_h__set_cache
    n_gui_bui_tabs_c__strcmp -->|"4"| n_gui_bui_shared_h__fetch_launch
    n_gui_bui_shared_h__fetch_launch -.->|"recursion"| n_gui_bui_shared_h__fetch_launch
    n_gui_bui_tabs_c__strcmp -->|"5"| n_gui_bui_shared_h__remember_visit
    n_gui_bui_shared_h__remember_visit -.->|"recursion"| n_gui_bui_shared_h__remember_visit
    n_gui_bui_tabs_c__strcmp -->|"6"| n_gui_bui_shared_h__show_busy
    n_gui_bui_shared_h__show_busy -.->|"recursion"| n_gui_bui_shared_h__show_busy
    n_gui_bui_tabs_c__strcmp -->|"7"| n_src_browser_c__browser_set_url_bar
    n_src_browser_c__browser_set_url_bar -.->|"recursion"| n_src_browser_c__browser_set_url_bar
    n_src_browser_c__browser_set_url_bar -->|"1"| n_src_wamr_glue_c__memcpy
    n_src_wamr_glue_c__memcpy -.->|"recursion"| n_src_wamr_glue_c__memcpy
    n_gui_bui_tabs_c__strcmp -->|"8"| n_gui_bui_shared_h__render_current_ex
    n_gui_bui_shared_h__render_current_ex -.->|"recursion"| n_gui_bui_shared_h__render_current_ex
    n_gui_bui_tabs_c__strcmp -->|"9"| n_src_css_color_c__strncmp
    n_src_css_color_c__strncmp -.->|"recursion"| n_src_css_color_c__strncmp
    n_src_css_color_c__strncmp -->|"1"| n_tests_test_css_color_c__oklch
    n_src_css_color_c__strncmp -->|"2"| n_src_css_color_c__parse_lab_family
    n_src_css_color_c__parse_lab_family -.->|"recursion"| n_src_css_color_c__strncmp
    n_src_css_color_c__parse_lab_family -.-> n_tests_test_css_color_c__oklch
    n_src_css_color_c__parse_lab_family -->|"1"| n_src_css_color_c__parse_component
    n_src_css_color_c__parse_lab_family -->|"2"| n_src_css_color_c__lab_comp
    n_src_css_color_c__parse_lab_family -->|"3"| n_src_css_color_c__oklab_to_rgb
    n_src_css_color_c__parse_lab_family -->|"4"| n_src_css_color_c__lab_to_rgb
    n_src_css_color_c__strncmp -.->|"recursion"| n_gui_bui_tabs_c__strcmp
    n_src_css_color_c__strncmp -->|"3"| n_src_css_color_c__parse_named
    n_src_freedom_c__main -->|"2"| n_include_media_decoder_h__media_decoder_run
    n_include_media_decoder_h__media_decoder_run -.->|"recursion"| n_include_media_decoder_h__media_decoder_run
    n_src_freedom_c__main -->|"3"| n_include_gpu_proc_h__gpu_proc_main
    n_include_gpu_proc_h__gpu_proc_main -.->|"recursion"| n_include_gpu_proc_h__gpu_proc_main
    n_src_freedom_c__main -->|"4"| n_include_tab_h__tab_worker_dispatch
    n_src_freedom_c__main -->|"5"| n_src_freedom_c__print_usage
    n_src_freedom_c__print_usage -->|"1"| n_tests_test_settings_page_c__render
    linkStyle 0,2,4,6,8,10,12,14,16,18,20,22,25,31,34,36 stroke:#f87171,stroke-width:2px;
```

Cross-file sequence:

```mermaid
sequenceDiagram
    autonumber
    participant p_src_freedom_c as freedom.c
    participant p_gui_bui_tabs_c as bui_tabs.c
    participant p_gui_bui_shared_h as bui_shared.h
    participant p_src_browser_c as browser.c
    participant p_src_wamr_glue_c as wamr_glue.c
    participant p_src_css_color_c as css_color.c
    participant p_tests_test_css_color_c as test_css_color.c
    participant p_include_media_decoder_h as media_decoder.h
    participant p_include_gpu_proc_h as gpu_proc.h
    participant p_include_tab_h as tab.h
    participant p_tests_test_settings_page_c as test_settings_page.c
    p_src_freedom_c->>p_gui_bui_tabs_c: strcmp()
    p_gui_bui_tabs_c->>p_gui_bui_shared_h: prepare_fetch()
    p_gui_bui_tabs_c->>p_gui_bui_shared_h: clear_doc()
    p_gui_bui_tabs_c->>p_gui_bui_shared_h: set_cache()
    p_gui_bui_tabs_c->>p_gui_bui_shared_h: fetch_launch()
    p_gui_bui_tabs_c->>p_gui_bui_shared_h: remember_visit()
    p_gui_bui_tabs_c->>p_gui_bui_shared_h: show_busy()
    p_gui_bui_tabs_c->>p_src_browser_c: browser_set_url_bar()
    p_src_browser_c->>p_src_wamr_glue_c: memcpy()
    p_gui_bui_tabs_c->>p_gui_bui_shared_h: render_current_ex()
    p_gui_bui_tabs_c->>p_src_css_color_c: strncmp()
    p_src_css_color_c->>p_tests_test_css_color_c: oklch()
    p_src_css_color_c->>p_gui_bui_tabs_c: strcmp()
    p_src_freedom_c->>p_include_media_decoder_h: media_decoder_run()
    p_src_freedom_c->>p_include_gpu_proc_h: gpu_proc_main()
    p_src_freedom_c->>p_include_tab_h: tab_worker_dispatch()
    p_src_freedom_c->>p_tests_test_settings_page_c: render()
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
    n_gui_bui_tabs_c__strcmp["bui_tabs.strcmp<br/>bui_tabs.c:207"]:::external
    n_gui_bui_shared_h__prepare_fetch["bui_shared.prepare_fetch<br/>bui_shared.h:99"]:::external
    n_gui_bui_shared_h__clear_doc["bui_shared.clear_doc<br/>bui_shared.h:58"]:::external
    n_gui_bui_shared_h__set_cache["bui_shared.set_cache<br/>bui_shared.h:60"]:::external
    n_gui_bui_shared_h__fetch_launch["bui_shared.fetch_launch<br/>bui_shared.h:103"]:::external
    n_gui_bui_shared_h__remember_visit["bui_shared.remember_visit<br/>bui_shared.h:28"]:::external
    n_gui_bui_shared_h__show_busy["bui_shared.show_busy<br/>bui_shared.h:138"]:::external
    n_src_browser_c__browser_set_url_bar["browser.browser_set_url_bar<br/>browser.c:223"]:::external
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy<br/>wamr_glue.c:71"]:::external
    n_gui_bui_shared_h__render_current_ex["bui_shared.render_current_ex<br/>bui_shared.h:135"]:::external
    n_src_css_color_c__strncmp["css_color.strncmp<br/>css_color.c:743"]:::external
    n_tests_test_css_color_c__oklch["test_css_color.oklch<br/>test_css_color.c:176"]:::external
    n_src_css_color_c__parse_lab_family["css_color.parse_lab_family<br/>double fy = (L + 16.0) / 116.0, fx = a / 500....<br/>css_color.c:643"]:::external
    n_src_css_color_c__parse_named["css_color.parse_named<br/>css_color.c:715"]:::external
    n_tools_gen_psl_c__emit["gen_psl.emit<br/>gen_psl.c:61"]:::default
    n_tools_gen_psl_c__main -.->|"recursion"| n_tools_gen_psl_c__main
    n_tools_gen_psl_c__main -->|"1"| n_tools_gen_psl_c__ascii_lower
    n_tools_gen_psl_c__main -->|"2"| n_tools_gen_psl_c__vec_push
    n_tools_gen_psl_c__main -->|"3"| n_tools_gen_psl_c__sort_unique
    n_tools_gen_psl_c__sort_unique -->|"1"| n_gui_bui_tabs_c__strcmp
    n_gui_bui_tabs_c__strcmp -.->|"recursion"| n_gui_bui_tabs_c__strcmp
    n_gui_bui_tabs_c__strcmp -->|"1"| n_gui_bui_shared_h__prepare_fetch
    n_gui_bui_shared_h__prepare_fetch -.->|"recursion"| n_gui_bui_shared_h__prepare_fetch
    n_gui_bui_tabs_c__strcmp -->|"2"| n_gui_bui_shared_h__clear_doc
    n_gui_bui_shared_h__clear_doc -.->|"recursion"| n_gui_bui_shared_h__clear_doc
    n_gui_bui_tabs_c__strcmp -->|"3"| n_gui_bui_shared_h__set_cache
    n_gui_bui_shared_h__set_cache -.->|"recursion"| n_gui_bui_shared_h__set_cache
    n_gui_bui_tabs_c__strcmp -->|"4"| n_gui_bui_shared_h__fetch_launch
    n_gui_bui_shared_h__fetch_launch -.->|"recursion"| n_gui_bui_shared_h__fetch_launch
    n_gui_bui_tabs_c__strcmp -->|"5"| n_gui_bui_shared_h__remember_visit
    n_gui_bui_shared_h__remember_visit -.->|"recursion"| n_gui_bui_shared_h__remember_visit
    n_gui_bui_tabs_c__strcmp -->|"6"| n_gui_bui_shared_h__show_busy
    n_gui_bui_shared_h__show_busy -.->|"recursion"| n_gui_bui_shared_h__show_busy
    n_gui_bui_tabs_c__strcmp -->|"7"| n_src_browser_c__browser_set_url_bar
    n_src_browser_c__browser_set_url_bar -.->|"recursion"| n_src_browser_c__browser_set_url_bar
    n_src_browser_c__browser_set_url_bar -->|"1"| n_src_wamr_glue_c__memcpy
    n_gui_bui_tabs_c__strcmp -->|"8"| n_gui_bui_shared_h__render_current_ex
    n_gui_bui_shared_h__render_current_ex -.->|"recursion"| n_gui_bui_shared_h__render_current_ex
    n_gui_bui_tabs_c__strcmp -->|"9"| n_src_css_color_c__strncmp
    n_src_css_color_c__strncmp -.->|"recursion"| n_src_css_color_c__strncmp
    n_src_css_color_c__strncmp -->|"1"| n_tests_test_css_color_c__oklch
    n_src_css_color_c__strncmp -->|"2"| n_src_css_color_c__parse_lab_family
    n_src_css_color_c__strncmp -.->|"recursion"| n_gui_bui_tabs_c__strcmp
    n_src_css_color_c__strncmp -->|"3"| n_src_css_color_c__parse_named
    n_tools_gen_psl_c__main -->|"4"| n_tools_gen_psl_c__emit
    linkStyle 0,5,7,9,11,13,15,17,19,22,24,27 stroke:#f87171,stroke-width:2px;
```

Cross-file sequence:

```mermaid
sequenceDiagram
    autonumber
    participant p_tools_gen_psl_c as gen_psl.c
    participant p_gui_bui_tabs_c as bui_tabs.c
    participant p_gui_bui_shared_h as bui_shared.h
    participant p_src_browser_c as browser.c
    participant p_src_wamr_glue_c as wamr_glue.c
    participant p_src_css_color_c as css_color.c
    participant p_tests_test_css_color_c as test_css_color.c
    p_tools_gen_psl_c->>p_gui_bui_tabs_c: strcmp()
    p_gui_bui_tabs_c->>p_gui_bui_shared_h: prepare_fetch()
    p_gui_bui_tabs_c->>p_gui_bui_shared_h: clear_doc()
    p_gui_bui_tabs_c->>p_gui_bui_shared_h: set_cache()
    p_gui_bui_tabs_c->>p_gui_bui_shared_h: fetch_launch()
    p_gui_bui_tabs_c->>p_gui_bui_shared_h: remember_visit()
    p_gui_bui_tabs_c->>p_gui_bui_shared_h: show_busy()
    p_gui_bui_tabs_c->>p_src_browser_c: browser_set_url_bar()
    p_src_browser_c->>p_src_wamr_glue_c: memcpy()
    p_gui_bui_tabs_c->>p_gui_bui_shared_h: render_current_ex()
    p_gui_bui_tabs_c->>p_src_css_color_c: strncmp()
    p_src_css_color_c->>p_tests_test_css_color_c: oklch()
    p_src_css_color_c->>p_gui_bui_tabs_c: strcmp()
```

---
