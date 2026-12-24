# freedom-0.0.3 Architecture and Execution Flows

[Back to index](index.md)

## Architecture Overview

27 components stacked in 11 dependency tiers (weighted Eades-Lin-Smyth ordering: arrows point from dependent to dependency, top to bottom). Labels are import counts, thick arrows the top quartile; 41 transitively implied edges are omitted. Dashed red arrows are upward dependencies: the smallest set of imports that closes every cycle and breaks the layering. Cyan components hold entry points. Interactive version: `readmenator-apidocs/index.html#/flows`.

Upward dependencies to fix first: `src: css_internal` -> `src: page_view_internal` (9 imports); `src: tab_internal` -> `src: page_view_internal` (6 imports); `src: tab_internal` -> `src: svg_render` (6 imports); `src: page_view_internal` -> `include: bui_window` (6 imports); `src: tab_internal` -> `include: bui_window` (5 imports); `src: frame_host` -> `src: tab_internal` (4 imports); `src: svg_render` -> `src: page_view_internal` (4 imports); `src: css_internal` -> `src: tab_internal` (3 imports); `gui` -> `src: page_view_internal` (3 imports); `src: secure_fetch` -> `src: tab_internal` (3 imports); `src: tab_internal` -> `src: tab_parent` (2 imports); `src: tab_internal` -> `src: ext_api` (2 imports); `src: tab_internal` -> `src: page_view` (2 imports); `src: mse_player` -> `src: page_view_internal` (2 imports); `src: frame_host` -> `include: bui_window` (2 imports); `src: js_crypto` -> `src: tab_internal` (2 imports); `src: secure_fetch` -> `src: ext_api` (2 imports); `src: page_view` -> `src: page_view_internal` (2 imports); `include: http_cache` -> `src: tab_internal` (2 imports); `src: mse_player` -> `src: tab_internal` (1 imports); `src: mse_player` -> `src: tab_parent` (1 imports); `src: tab_parent` -> `src: page_view_internal` (1 imports); `src: tab_parent` -> `src: ext_api` (1 imports); `src: tab_parent` -> `src: svg_render` (1 imports); `src: frame_host` -> `src: page_view_internal` (1 imports); `src: frame_host` -> `src: ext_api` (1 imports); `src: css_internal` -> `gui` (1 imports); `src: css_internal` -> `src: svg_render` (1 imports); `src: css_internal` -> `src: page_view` (1 imports); `gui` -> `include: bui_window` (1 imports); `gui` -> `src: bui_chrome` (1 imports); `src: ext_api` -> `include: bui_window` (1 imports); `src: secure_fetch` -> `src: page_view_internal` (1 imports); `src: secure_fetch` -> `src: svg_render` (1 imports); `src: svg_render` -> `include: bui_window` (1 imports); `src: svg_render` -> `src: ext_api` (1 imports); `src: page_view` -> `include: bui_window` (1 imports); `include: http_cache` -> `gui` (1 imports); `include: http_cache` -> `src: page_view_internal` (1 imports); `include: http_cache` -> `src: svg_render` (1 imports)

```mermaid
flowchart TB
    classDef cycle fill:#1f1530,stroke:#f472b6,color:#fce7f3,stroke-width:2px;
    classDef default fill:#111827,stroke:#38bdf8,color:#e5e7eb;
    classDef entry fill:#0e7490,stroke:#22d3ee,color:#ecfeff,stroke-width:2px;
    subgraph lane_0["Tier 1 - entry / orchestration"]
        direction LR
        n_c1["include: bui_window<br/>80 files, 945 symbols<br/>Core / utility"]:::cycle
        n_d_tools["tools<br/>23 files, 87 symbols<br/>Core / utility"]:::default
        n_d_src["src<br/>11 files, 345 symbols<br/>Core / utility"]:::default
        n_d_fuzz["fuzz<br/>1 files, 4 symbols<br/>Core / utility"]:::default
        n_d__root_["(root)<br/>6 files, 3 symbols<br/>Core / utility"]:::entry
        n_c22["src/shims<br/>3 files, 106 symbols<br/>Core / utility"]:::default
        n_c19["tools<br/>4 files, 16 symbols<br/>Core / utility"]:::default
    end
    subgraph lane_1["Tier 2"]
        direction LR
        n_c10["src: bui_chrome<br/>23 files, 412 symbols<br/>Core / utility"]:::cycle
    end
    subgraph lane_2["Tier 3"]
        direction LR
        n_c4["src: page_view_internal<br/>56 files, 1495 symbols<br/>Core / utility"]:::cycle
    end
    subgraph lane_3["Tier 4"]
        direction LR
        n_c15["include: fb_cmdline<br/>5 files, 54 symbols<br/>Core / utility"]:::cycle
        n_c8["src: page_view<br/>25 files, 480 symbols<br/>Core / utility"]:::cycle
    end
    subgraph lane_4["Tier 5"]
        direction LR
        n_c5["src: ext_api<br/>46 files, 1127 symbols<br/>Core / utility"]:::cycle
    end
    subgraph lane_5["Tier 6"]
        direction LR
        n_c7["src: svg_render<br/>30 files, 506 symbols<br/>Core / utility"]:::cycle
    end
    subgraph lane_6["Tier 7"]
        direction LR
        n_c3["gui<br/>72 files, 2512 symbols<br/>Core / utility"]:::cycle
    end
    subgraph lane_7["Tier 8"]
        direction LR
        n_c12["src: tab_parent<br/>18 files, 403 symbols<br/>Core / utility"]:::cycle
    end
    subgraph lane_8["Tier 9"]
        direction LR
        n_c0["src: tab_internal<br/>114 files, 1174 symbols<br/>Core / utility"]:::cycle
    end
    subgraph lane_9["Tier 10"]
        direction LR
        n_c6["src: secure_fetch<br/>38 files, 592 symbols<br/>Core / utility"]:::cycle
        n_c2["src: css_internal<br/>66 files, 1937 symbols<br/>Core / utility"]:::cycle
        n_c14["src: js_crypto<br/>8 files, 153 symbols<br/>Core / utility"]:::cycle
        n_c13["src: frame_host<br/>17 files, 172 symbols<br/>Core / utility"]:::cycle
        n_c11["src: mse_player<br/>18 files, 261 symbols<br/>Core / utility"]:::cycle
        n_c21["include: subreq_batch<br/>2 files, 37 symbols<br/>Core / utility"]:::default
        n_c20["include: sha2<br/>2 files, 21 symbols<br/>Core / utility"]:::default
        n_c18["include: text_codec<br/>3 files, 20 symbols<br/>Core / utility"]:::default
        n_c17["include: sel_syntax<br/>3 files, 24 symbols<br/>Core / utility"]:::default
        n_c16["include: media_probe<br/>3 files, 25 symbols<br/>Core / utility"]:::default
    end
    subgraph lane_10["Tier 11 - foundation"]
        direction LR
        n_c9["include: http_cache<br/>23 files, 296 symbols<br/>Core / utility"]:::cycle
    end
    n_c0 ==>|"2"| n_c11
    n_c0 ==>|"2"| n_c13
    n_c0 -->|"1"| n_c14
    n_c0 -->|"1"| n_c16
    n_c0 -->|"1"| n_c17
    n_c0 -->|"1"| n_c18
    n_c0 ==>|"6"| n_c2
    n_c0 -->|"1"| n_c20
    n_c0 -->|"1"| n_c21
    n_c0 ==>|"6"| n_c6
    n_c1 ==>|"3"| n_c10
    n_c10 -->|"1"| n_c4
    n_c12 ==>|"6"| n_c0
    n_c15 -->|"1"| n_c0
    n_c3 -->|"1"| n_c12
    n_c4 -->|"1"| n_c15
    n_c4 ==>|"4"| n_c8
    n_c5 ==>|"2"| n_c7
    n_c6 -->|"1"| n_c9
    n_c7 ==>|"2"| n_c3
    n_c8 ==>|"2"| n_c5
    n_c1 <-.-|"5 upward"| n_c0
    n_c12 <-.-|"2 upward"| n_c0
    n_c4 <-.-|"6 upward"| n_c0
    n_c5 <-.-|"2 upward"| n_c0
    n_c7 <-.-|"6 upward"| n_c0
    n_c8 <-.-|"2 upward"| n_c0
    n_c0 <-.-|"1 upward"| n_c11
    n_c12 <-.-|"1 upward"| n_c11
    n_c4 <-.-|"2 upward"| n_c11
    n_c4 <-.-|"1 upward"| n_c12
    n_c5 <-.-|"1 upward"| n_c12
    n_c7 <-.-|"1 upward"| n_c12
    n_c0 <-.-|"4 upward"| n_c13
    n_c1 <-.-|"2 upward"| n_c13
    n_c4 <-.-|"1 upward"| n_c13
    n_c5 <-.-|"1 upward"| n_c13
    n_c0 <-.-|"2 upward"| n_c14
    n_c0 <-.-|"3 upward"| n_c2
    n_c3 <-.-|"1 upward"| n_c2
    n_c4 <-.-|"9 upward"| n_c2
    n_c7 <-.-|"1 upward"| n_c2
    n_c8 <-.-|"1 upward"| n_c2
    n_c1 <-.-|"1 upward"| n_c3
    n_c10 <-.-|"1 upward"| n_c3
    n_c4 <-.-|"3 upward"| n_c3
    n_c1 <-.-|"6 upward"| n_c4
    n_c1 <-.-|"1 upward"| n_c5
    n_c0 <-.-|"3 upward"| n_c6
    n_c4 <-.-|"1 upward"| n_c6
    n_c5 <-.-|"2 upward"| n_c6
    n_c7 <-.-|"1 upward"| n_c6
    n_c1 <-.-|"1 upward"| n_c7
    n_c4 <-.-|"4 upward"| n_c7
    n_c5 <-.-|"1 upward"| n_c7
    n_c1 <-.-|"1 upward"| n_c8
    n_c4 <-.-|"2 upward"| n_c8
    n_c0 <-.-|"2 upward"| n_c9
    n_c3 <-.-|"1 upward"| n_c9
    n_c4 <-.-|"1 upward"| n_c9
    n_c7 <-.-|"1 upward"| n_c9
    linkStyle 21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60 stroke:#f87171,stroke-width:2px;
    n_c1 ~~~ n_c10
    n_c10 ~~~ n_c4
    n_c4 ~~~ n_c15
    n_c15 ~~~ n_c5
    n_c5 ~~~ n_c7
    n_c7 ~~~ n_c3
    n_c3 ~~~ n_c12
    n_c12 ~~~ n_c0
    n_c0 ~~~ n_c6
    n_c6 ~~~ n_c9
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
    n_src_shims_worker_js__failed["worker.failed<br/>worker.js:91"]:::external
    n_src_shims_worker_js__emit["worker.emit<br/>worker.js:83"]:::external
    n_src_shims_worker_js__toOwner["worker.toOwner<br/>worker.js:65"]:::external
    n_src_shims_worker_js__load["worker.load<br/>worker.js:35"]:::external
    n_src_shims_worker_js__data["worker.data<br/>worker.js:29"]:::external
    n_src_shims_worker_js__text["worker.text<br/>worker.js:28"]:::external
    n_src_js_fetch_c__task["js_fetch.task<br/>js_fetch.c:384"]:::external
    n_src_css_expand_fx_c__function["css_expand_fx.function<br/>css_expand_fx.c:970"]:::external
    n_src_shims_worker_js__def["worker.def<br/>worker.js:20"]:::external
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
    n_gui_freedom_view_c__main -->|"2"| n_src_shims_worker_js__failed
    n_src_shims_worker_js__failed -->|"1"| n_src_shims_worker_js__emit
    n_src_shims_worker_js__emit -.->|"recursion"| n_src_shims_worker_js__failed
    n_src_shims_worker_js__failed -->|"2"| n_src_shims_worker_js__toOwner
    n_src_shims_worker_js__toOwner -->|"1"| n_src_shims_worker_js__load
    n_src_shims_worker_js__load -->|"1"| n_src_shims_worker_js__data
    n_src_shims_worker_js__load -->|"2"| n_src_shims_worker_js__text
    n_src_shims_worker_js__toOwner -->|"2"| n_src_js_fetch_c__task
    n_src_js_fetch_c__task -->|"1"| n_src_css_expand_fx_c__function
    n_src_shims_worker_js__toOwner -.->|"recursion"| n_src_shims_worker_js__toOwner
    n_src_shims_worker_js__failed -.->|"recursion"| n_src_shims_worker_js__failed
    n_src_shims_worker_js__failed -.-> n_src_js_fetch_c__task
    n_src_shims_worker_js__failed -->|"3"| n_src_shims_worker_js__def
    n_src_shims_worker_js__def -.->|"recursion"| n_src_shims_worker_js__def
    n_gui_freedom_view_c__main -->|"3"| n_include_html_parse_h__hp_get_title
    n_include_html_parse_h__hp_get_title -.->|"recursion"| n_include_html_parse_h__hp_get_title
    n_gui_freedom_view_c__main -->|"4"| n_include_html_parse_h__hp_extract_text
    n_include_html_parse_h__hp_extract_text -.->|"recursion"| n_include_html_parse_h__hp_extract_text
    n_gui_freedom_view_c__main -->|"5"| n_include_html_parse_h__hp_document_free
    n_include_html_parse_h__hp_document_free -.->|"recursion"| n_include_html_parse_h__hp_document_free
    n_gui_freedom_view_c__main -->|"6"| n_gui_ui_render_c__ui_run_text_view
    n_gui_ui_render_c__ui_run_text_view -.->|"recursion"| n_gui_ui_render_c__ui_run_text_view
    n_gui_ui_render_c__ui_run_text_view -->|"1"| n_gui_ui_render_c__destroy_buffer
    n_gui_freedom_view_c__main -->|"7"| n_include_html_parse_h__hp_free
    n_include_html_parse_h__hp_free -.->|"recursion"| n_include_html_parse_h__hp_free
    linkStyle 0,2,4,6,15,22,23,26,28,30,32,34,37 stroke:#f87171,stroke-width:2px;
```

Cross-file sequence:

```mermaid
sequenceDiagram
    autonumber
    participant p_gui_freedom_view_c as freedom_view.c
    participant p_src_html_parse_c as html_parse.c
    participant p_src_shims_worker_js as worker.js
    participant p_src_js_fetch_c as js_fetch.c
    participant p_src_css_expand_fx_c as css_expand_fx.c
    participant p_include_html_parse_h as html_parse.h
    participant p_gui_ui_render_c as ui_render.c
    p_gui_freedom_view_c->>p_src_html_parse_c: hp_parse()
    p_gui_freedom_view_c->>p_src_shims_worker_js: failed()
    p_src_shims_worker_js->>p_src_js_fetch_c: task()
    p_src_js_fetch_c->>p_src_css_expand_fx_c: function()
    p_gui_freedom_view_c->>p_include_html_parse_h: hp_get_title()
    p_gui_freedom_view_c->>p_include_html_parse_h: hp_extract_text()
    p_gui_freedom_view_c->>p_include_html_parse_h: hp_document_free()
    p_gui_freedom_view_c->>p_gui_ui_render_c: ui_run_text_view()
    p_gui_freedom_view_c->>p_include_html_parse_h: hp_free()
```

### `freedom.main`

`src/freedom.c:1450`, score 11: `main` in a compiled-language file; entry-style name `main`.

Call tree:

```mermaid
flowchart LR
    classDef default fill:#111827,stroke:#38bdf8,color:#e5e7eb;
    classDef entry fill:#0e7490,stroke:#22d3ee,color:#ecfeff,stroke-width:2px;
    classDef external fill:#1a1530,stroke:#a78bfa,color:#ede9fe;
    n_src_freedom_c__main["freedom.main<br/>freedom.c:1450"]:::entry
    n_include_media_decoder_h__media_decoder_run["media_decoder.media_decoder_run<br/>Entry point for the decoder child process.<br/>media_decoder.h:102"]:::external
    n_include_gpu_proc_h__gpu_proc_main["gpu_proc.gpu_proc_main<br/>exe: the binary to exec with --gpu-process (N...<br/>gpu_proc.h:49"]:::external
    n_include_tab_h__tab_worker_dispatch["tab.tab_worker_dispatch<br/>tab.h:203"]:::external
    n_src_freedom_c__print_usage["freedom.print_usage<br/>freedom.c:61"]:::default
    n_gui_bui_load_c__proxy["bui_load.proxy<br/>bui_load.c:440"]:::external
    n_include_page_view_h__policy["page_view.policy<br/>page_view.h:1019"]:::external
    n_include_page_view_h__tree["page_view.tree<br/>page_view.h:785"]:::external
    n_src_css_color_c__strncmp["css_color.strncmp<br/>css_color.c:743"]:::external
    n_tests_test_css_color_c__oklch["test_css_color.oklch<br/>test_css_color.c:176"]:::external
    n_src_css_color_c__parse_lab_family["css_color.parse_lab_family<br/>double fy = (L + 16.0) / 116.0, fx = a / 500....<br/>css_color.c:643"]:::external
    n_src_css_color_c__parse_component["css_color.parse_component<br/>Parses one rgb() component in [b, e).<br/>css_color.c:310"]:::external
    n_src_css_color_c__lab_comp["css_color.lab_comp<br/>One component: a #lt;number#gt;, a #lt;percentage#gt; (sc...<br/>css_color.c:581"]:::external
    n_src_css_color_c__oklab_to_rgb["css_color.oklab_to_rgb<br/>css_color.c:616"]:::external
    n_src_css_color_c__srgb_encode["css_color.srgb_encode<br/>css_color.c:609"]:::external
    n_src_css_color_c__lab_to_rgb["css_color.lab_to_rgb<br/>return (unsigned char)cc_round(v * 255.0)#59; }...<br/>css_color.c:627"]:::external
    n_src_css_color_c__parse_named["css_color.parse_named<br/>css_color.c:715"]:::external
    n_src_js_dom_c__ms["js_dom.ms<br/>js_dom.c:1481"]:::external
    n_src_css_expand_fx_c__function["css_expand_fx.function<br/>css_expand_fx.c:970"]:::external
    n_src_css_internal_h__expand_transform_functions["css_internal.expand_transform_functions<br/>int interp_flex_wrap(const char *v)#59; int inte...<br/>css_internal.h:421"]:::external
    n_include_css_select_h__csel_span_eq["css_select.csel_span_eq<br/>} return *a == '\0' && *b == '\0'#59; } /* True...<br/>css_select.h:344"]:::external
    n_include_css_select_h__csel_lower_ch["css_select.csel_lower_ch<br/>css_select.h:322"]:::external
    n_include_css_h__translate["css.translate<br/>css.h:986"]:::external
    n_src_css_expand_fx_c__translate3d["css_expand_fx.translate3d<br/>css_expand_fx.c:639"]:::external
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy<br/>wamr_glue.c:71"]:::external
    n_src_css_expand_fx_c__parse_numlist["css_expand_fx.parse_numlist<br/>Parse matrix(a,b,c,d,e,f): six comma-separate...<br/>css_expand_fx.c:573"]:::external
    n_src_css_expand_fx_c__split_top_args["css_expand_fx.split_top_args<br/>Split a top-level comma list honouring paren...<br/>css_expand_fx.c:609"]:::external
    n_src_css_expand_fx_c__copy_trim["css_expand_fx.copy_trim<br/>Copies s[a,b) into dst (bounded, NUL-terminat...<br/>css_expand_fx.c:286"]:::external
    n_src_css_expand_fx_c__parse_angle_deg["css_expand_fx.parse_angle_deg<br/>css_expand_fx.c:963"]:::external
    n_src_css_internal_h__interp_lp["css_internal.interp_lp<br/>css_internal.h:285"]:::external
    n_src_css_expand_fx_c__parse_matrix6["css_expand_fx.parse_matrix6<br/>css_expand_fx.c:596"]:::external
    n_src_css_expand_fx_c__tr_mul["css_expand_fx.tr_mul<br/>Right-multiply 2D affine matrices: out = l *...<br/>css_expand_fx.c:530"]:::external
    n_src_freedom_c__main -.->|"recursion"| n_src_freedom_c__main
    n_src_freedom_c__main -->|"1"| n_include_media_decoder_h__media_decoder_run
    n_include_media_decoder_h__media_decoder_run -.->|"recursion"| n_include_media_decoder_h__media_decoder_run
    n_src_freedom_c__main -->|"2"| n_include_gpu_proc_h__gpu_proc_main
    n_include_gpu_proc_h__gpu_proc_main -.->|"recursion"| n_include_gpu_proc_h__gpu_proc_main
    n_src_freedom_c__main -->|"3"| n_include_tab_h__tab_worker_dispatch
    n_src_freedom_c__main -->|"4"| n_src_freedom_c__print_usage
    n_src_freedom_c__print_usage -->|"1"| n_gui_bui_load_c__proxy
    n_src_freedom_c__print_usage -->|"2"| n_include_page_view_h__policy
    n_src_freedom_c__print_usage -->|"3"| n_include_page_view_h__tree
    n_src_freedom_c__main -->|"5"| n_src_css_color_c__strncmp
    n_src_css_color_c__strncmp -.->|"recursion"| n_src_css_color_c__strncmp
    n_src_css_color_c__strncmp -->|"1"| n_tests_test_css_color_c__oklch
    n_src_css_color_c__strncmp -->|"2"| n_src_css_color_c__parse_lab_family
    n_src_css_color_c__parse_lab_family -.->|"recursion"| n_src_css_color_c__strncmp
    n_src_css_color_c__parse_lab_family -.-> n_tests_test_css_color_c__oklch
    n_src_css_color_c__parse_lab_family -->|"1"| n_src_css_color_c__parse_component
    n_src_css_color_c__parse_lab_family -->|"2"| n_src_css_color_c__lab_comp
    n_src_css_color_c__parse_lab_family -->|"3"| n_src_css_color_c__oklab_to_rgb
    n_src_css_color_c__oklab_to_rgb -->|"1"| n_src_css_color_c__srgb_encode
    n_src_css_color_c__parse_lab_family -->|"4"| n_src_css_color_c__lab_to_rgb
    n_src_css_color_c__lab_to_rgb -->|"1"| n_src_css_color_c__srgb_encode
    n_src_css_color_c__strncmp -->|"3"| n_src_css_color_c__parse_named
    n_src_freedom_c__main -->|"6"| n_src_js_dom_c__ms
    n_src_js_dom_c__ms -->|"1"| n_src_css_expand_fx_c__function
    n_src_css_expand_fx_c__function -->|"1"| n_src_css_internal_h__expand_transform_functions
    n_src_css_internal_h__expand_transform_functions -.->|"recursion"| n_src_css_internal_h__expand_transform_functions
    n_src_css_expand_fx_c__function -->|"2"| n_include_css_select_h__csel_span_eq
    n_include_css_select_h__csel_span_eq -->|"1"| n_include_css_select_h__csel_lower_ch
    n_src_css_expand_fx_c__function -->|"3"| n_include_css_h__translate
    n_src_css_expand_fx_c__function -->|"4"| n_src_css_expand_fx_c__translate3d
    n_src_css_expand_fx_c__translate3d -->|"1"| n_include_css_select_h__csel_lower_ch
    n_src_css_expand_fx_c__translate3d -->|"2"| n_src_wamr_glue_c__memcpy
    n_src_css_expand_fx_c__translate3d -->|"3"| n_src_css_expand_fx_c__parse_numlist
    n_src_css_expand_fx_c__translate3d -->|"4"| n_src_css_expand_fx_c__split_top_args
    n_src_css_expand_fx_c__translate3d -->|"5"| n_src_css_expand_fx_c__copy_trim
    n_src_css_expand_fx_c__translate3d -->|"6"| n_src_css_expand_fx_c__parse_angle_deg
    n_src_css_expand_fx_c__translate3d -->|"7"| n_src_css_internal_h__interp_lp
    n_src_css_expand_fx_c__translate3d -->|"8"| n_src_css_expand_fx_c__parse_matrix6
    n_src_css_expand_fx_c__translate3d -->|"9"| n_src_css_expand_fx_c__tr_mul
    linkStyle 0,2,4,11,14,26 stroke:#f87171,stroke-width:2px;
```

Cross-file sequence:

```mermaid
sequenceDiagram
    autonumber
    participant p_src_freedom_c as freedom.c
    participant p_include_media_decoder_h as media_decoder.h
    participant p_include_gpu_proc_h as gpu_proc.h
    participant p_include_tab_h as tab.h
    participant p_gui_bui_load_c as bui_load.c
    participant p_include_page_view_h as page_view.h
    participant p_src_css_color_c as css_color.c
    participant p_tests_test_css_color_c as test_css_color.c
    participant p_src_js_dom_c as js_dom.c
    participant p_src_css_expand_fx_c as css_expand_fx.c
    participant p_src_css_internal_h as css_internal.h
    participant p_include_css_select_h as css_select.h
    participant p_include_css_h as css.h
    participant p_src_wamr_glue_c as wamr_glue.c
    p_src_freedom_c->>p_include_media_decoder_h: media_decoder_run()
    p_src_freedom_c->>p_include_gpu_proc_h: gpu_proc_main()
    p_src_freedom_c->>p_include_tab_h: tab_worker_dispatch()
    p_src_freedom_c->>p_gui_bui_load_c: proxy()
    p_src_freedom_c->>p_include_page_view_h: policy()
    p_src_freedom_c->>p_include_page_view_h: tree()
    p_src_freedom_c->>p_src_css_color_c: strncmp()
    p_src_css_color_c->>p_tests_test_css_color_c: oklch()
    p_src_freedom_c->>p_src_js_dom_c: ms()
    p_src_js_dom_c->>p_src_css_expand_fx_c: function()
    p_src_css_expand_fx_c->>p_src_css_internal_h: expand_transform_functions()
    p_src_css_expand_fx_c->>p_include_css_select_h: csel_span_eq()
    p_src_css_expand_fx_c->>p_include_css_h: translate()
    p_src_css_expand_fx_c->>p_include_css_select_h: csel_lower_ch()
    p_src_css_expand_fx_c->>p_src_wamr_glue_c: memcpy()
    p_src_css_expand_fx_c->>p_src_css_internal_h: interp_lp()
```

### `gen_psl.main`

`tools/gen_psl.c:67`, score 11: `main` in a compiled-language file; entry-style name `main`.

Call tree:

```mermaid
flowchart LR
    classDef default fill:#111827,stroke:#38bdf8,color:#e5e7eb;
    classDef entry fill:#0e7490,stroke:#22d3ee,color:#ecfeff,stroke-width:2px;
    n_tools_gen_psl_c__main["gen_psl.main<br/>gen_psl.c:67"]:::entry
    n_tools_gen_psl_c__ascii_lower["gen_psl.ascii_lower<br/>/* Sorts then drops adjacent duplicates in pl...<br/>gen_psl.c:55"]:::default
    n_tools_gen_psl_c__vec_push["gen_psl.vec_push<br/>gen_psl.c:27"]:::default
    n_tools_gen_psl_c__sort_unique["gen_psl.sort_unique<br/>v-#gt;cap = v-#gt;cap ?<br/>gen_psl.c:43"]:::default
    n_tools_gen_psl_c__emit["gen_psl.emit<br/>gen_psl.c:61"]:::default
    n_tools_gen_psl_c__main -.->|"recursion"| n_tools_gen_psl_c__main
    n_tools_gen_psl_c__main -->|"1"| n_tools_gen_psl_c__ascii_lower
    n_tools_gen_psl_c__main -->|"2"| n_tools_gen_psl_c__vec_push
    n_tools_gen_psl_c__main -->|"3"| n_tools_gen_psl_c__sort_unique
    n_tools_gen_psl_c__main -->|"4"| n_tools_gen_psl_c__emit
    linkStyle 0 stroke:#f87171,stroke-width:2px;
```

---
