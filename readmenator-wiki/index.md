# Second Brain

*Last synthesized: 2026-12-26 | 996 files | 27 concept pages | offline, zero tokens*

> Raw sources -> readmenator wiki -> links (Karpathy LLM Wiki Pattern, deterministic).
> Start here, then open one community page. Prefer grep over full reads.

## Vault Overview

The codebase centres on `bui_window.h`, `bui_shared.h`, `tab_internal.h`. Architecturally it is 6 layers, dominant utility (676 files) across 27 import-based communities. Recorded risk surface: 0 security findings and 4 dependency cycles.

Surprising tissue lives between src: tab_internal, include: bui_window, src: page_view_internal: 20 extracted cross-community imports and 0 inferred bridges. Follow `connections.json` sorted by strength before refactoring.

Open work clusters around documentation (34% file coverage), 0 security findings, 20 taint paths, and 5 suggested exploration questions in `queries.md`.

## Stats

| Metric | Value |
|--------|-------|
| Files | 996 |
| Symbols | 19869 |
| Resolved imports | 1702 |
| Languages | c, h, inc, js, py, sh |
| Communities | 27 |
| Doc coverage | 34% (338/996 files) |
| Security findings | 0 |
| Estimated read cost | ~624741 tokens (chars/4, offline so $0) |
| Large files (>256KB, maybe generated) | 4: `test_css.c`, `test_js_dom.c`, `test_page_view.c`, `test_tab.c` |

## Reading Order

1. Skim Stats and God Nodes below for blast radius.
2. Open the largest community page first, then follow Connections.
3. Use `queries.md` for the next question; log the answer there.

```
grep -rn '<keyword>' index.md community_*.md
readmenator query "<question>" --target freedom-0.0.3
```

## Concept Wiki

- [src: tab_internal (139 files, cohesion 0.71)](./community_0_src_tab_internal.md)
- [include: bui_window (118 files, cohesion 0.55)](./community_1_include_bui_window.md)
- [src: page_view_internal (100 files, cohesion 0.54)](./community_2_src_page_view_internal.md)
- [src: css_internal (96 files, cohesion 0.71)](./community_3_src_css_internal.md)
- [include: ext_api (89 files, cohesion 0.72)](./community_4_include_ext_api.md)
- [gui: bui_shared (75 files, cohesion 0.72)](./community_5_gui_bui_shared.md)
- [src: secure_fetch (60 files, cohesion 0.66)](./community_6_src_secure_fetch.md)
- [include: http_cache (32 files, cohesion 0.75)](./community_7_include_http_cache.md)
- [src: text_shape (31 files, cohesion 0.49)](./community_8_src_text_shape.md)
- [src: frame_host (30 files, cohesion 0.62)](./community_9_src_frame_host.md)
- [src: tab_parent (28 files, cohesion 0.67)](./community_10_src_tab_parent.md)
- [src: bui_addons (27 files, cohesion 0.71)](./community_11_src_bui_addons.md)
- [gui: bui_chrome (21 files, cohesion 0.54)](./community_12_gui_bui_chrome.md)
- [src: svg_render (21 files, cohesion 0.53)](./community_13_src_svg_render.md)
- [include: mp4_remux (14 files, cohesion 0.76)](./community_14_include_mp4_remux.md)
- [src: wa_nodes (10 files, cohesion 0.83)](./community_15_src_wa_nodes.md)
- [src: tab_child_ev (9 files, cohesion 0.80)](./community_16_src_tab_child_ev.md)
- [include: fb_panes (8 files, cohesion 0.50)](./community_17_include_fb_panes.md)
- [include: download (8 files, cohesion 0.70)](./community_18_include_download.md)
- [include: media_probe (6 files, cohesion 0.83)](./community_19_include_media_probe.md)
- [tools (5 files, cohesion 1.00)](./community_20_tools.md)
- [include: sel_syntax (4 files, cohesion 0.75)](./community_21_include_sel_syntax.md)
- [include: text_codec (4 files, cohesion 0.75)](./community_22_include_text_codec.md)
- [include: subreq_batch (3 files, cohesion 0.67)](./community_23_include_subreq_batch.md)
- [src/shims: platform (3 files, cohesion 1.00)](./community_24_src_shims_platform.md)
- [src/shims: members (2 files, cohesion 1.00)](./community_25_src_shims_members.md)
- [orphans (53 files, cohesion 0.00)](./community_26_orphans.md)

## God Nodes

| File | Score |
|------|-------|
| `gui/bui_window.h` | 209.7 |
| `gui/bui_shared.h` | 202.6 |
| `src/tab_internal.h` | 164.1 |
| `include/css.h` | 129.9 |
| `include/js_sandbox.h` | 114.5 |

## Strongest Connections

- 3 -> 2: depends_on (strength 0.9, EXTRACTED)
- 17 -> 5: depends_on (strength 0.9, EXTRACTED)
- 0 -> 2: depends_on (strength 0.9, EXTRACTED)
- 4 -> 3: depends_on (strength 0.9, EXTRACTED)
- 5 -> 3: depends_on (strength 0.9, EXTRACTED)
- 12 -> 0: depends_on (strength 0.9, EXTRACTED)
- 2 -> 5: depends_on (strength 0.9, EXTRACTED)
- 12 -> 2: depends_on (strength 0.9, EXTRACTED)
- 12 -> 11: depends_on (strength 0.9, EXTRACTED)
- 11 -> 5: depends_on (strength 0.9, EXTRACTED)

## Navigation Tips

- Obsidian Graph View works: every community page links back here.
- `connections.json` is machine-readable for GraphRAG pipelines.
- `REPORT.md` states what was extracted vs inferred and current limits.
- Regenerate offline: `readmenator . --rebuild` (no network, no tokens).
