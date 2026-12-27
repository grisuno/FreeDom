# Second Brain

*Last synthesized: 2026-12-27 | 1018 files | 25 concept pages | offline, zero tokens*

> Raw sources -> readmenator wiki -> links (Karpathy LLM Wiki Pattern, deterministic).
> Start here, then open one community page. Prefer grep over full reads.

## Vault Overview

The codebase centres on `bui_window.h`, `bui_shared.h`, `tab_internal.h`. Architecturally it is 6 layers, dominant utility (692 files) across 25 import-based communities. Recorded risk surface: 0 security findings and 4 dependency cycles.

Surprising tissue lives between src: tab_internal, include: tab, src: page_view_internal: 20 extracted cross-community imports and 0 inferred bridges. Follow `connections.json` sorted by strength before refactoring.

Open work clusters around documentation (35% file coverage), 0 security findings, 20 taint paths, and 5 suggested exploration questions in `queries.md`.

## Stats

| Metric | Value |
|--------|-------|
| Files | 1018 |
| Symbols | 20290 |
| Resolved imports | 1745 |
| Languages | c, h, inc, js, py, sh |
| Communities | 25 |
| Doc coverage | 35% (356/1018 files) |
| Security findings | 0 |
| Estimated read cost | ~642504 tokens (chars/4, offline so $0) |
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

- [src: tab_internal (143 files, cohesion 0.71)](./community_0_src_tab_internal.md)
- [include: tab (125 files, cohesion 0.56)](./community_1_include_tab.md)
- [src: page_view_internal (98 files, cohesion 0.53)](./community_2_src_page_view_internal.md)
- [src: css_internal (96 files, cohesion 0.71)](./community_3_src_css_internal.md)
- [gui: bui_shared (86 files, cohesion 0.73)](./community_4_gui_bui_shared.md)
- [include: ext_api (74 files, cohesion 0.71)](./community_5_include_ext_api.md)
- [src: secure_fetch (65 files, cohesion 0.64)](./community_6_src_secure_fetch.md)
- [src: text_shape (42 files, cohesion 0.48)](./community_7_src_text_shape.md)
- [include: http_cache (39 files, cohesion 0.76)](./community_8_include_http_cache.md)
- [src: frame_host (31 files, cohesion 0.59)](./community_9_src_frame_host.md)
- [src: tab_parent (28 files, cohesion 0.67)](./community_10_src_tab_parent.md)
- [src: bui_addons (27 files, cohesion 0.71)](./community_11_src_bui_addons.md)
- [gui: bui_chrome (21 files, cohesion 0.54)](./community_12_gui_bui_chrome.md)
- [src: svg_render (21 files, cohesion 0.53)](./community_13_src_svg_render.md)
- [include: mp4_remux (14 files, cohesion 0.76)](./community_14_include_mp4_remux.md)
- [src: wa_nodes (10 files, cohesion 0.83)](./community_15_src_wa_nodes.md)
- [src: tab_child_ev (9 files, cohesion 0.80)](./community_16_src_tab_child_ev.md)
- [include: fb_panes (8 files, cohesion 0.50)](./community_17_include_fb_panes.md)
- [include: media_probe (6 files, cohesion 0.83)](./community_18_include_media_probe.md)
- [tools (5 files, cohesion 1.00)](./community_19_tools.md)
- [include: sel_syntax (4 files, cohesion 0.75)](./community_20_include_sel_syntax.md)
- [include: text_codec (4 files, cohesion 0.75)](./community_21_include_text_codec.md)
- [src/shims: platform (3 files, cohesion 1.00)](./community_22_src_shims_platform.md)
- [src/shims: members (2 files, cohesion 1.00)](./community_23_src_shims_members.md)
- [orphans (57 files, cohesion 0.00)](./community_24_orphans.md)

## God Nodes

| File | Score |
|------|-------|
| `gui/bui_window.h` | 211.7 |
| `gui/bui_shared.h` | 208.3 |
| `src/tab_internal.h` | 166.3 |
| `include/css.h` | 129.9 |
| `include/js_sandbox.h` | 114.5 |

## Strongest Connections

- 3 -> 2: depends_on (strength 0.9, EXTRACTED)
- 17 -> 4: depends_on (strength 0.9, EXTRACTED)
- 0 -> 2: depends_on (strength 0.9, EXTRACTED)
- 5 -> 3: depends_on (strength 0.9, EXTRACTED)
- 4 -> 3: depends_on (strength 0.9, EXTRACTED)
- 12 -> 0: depends_on (strength 0.9, EXTRACTED)
- 4 -> 2: depends_on (strength 0.9, EXTRACTED)
- 12 -> 2: depends_on (strength 0.9, EXTRACTED)
- 12 -> 11: depends_on (strength 0.9, EXTRACTED)
- 11 -> 4: depends_on (strength 0.9, EXTRACTED)

## Navigation Tips

- Obsidian Graph View works: every community page links back here.
- `connections.json` is machine-readable for GraphRAG pipelines.
- `REPORT.md` states what was extracted vs inferred and current limits.
- Regenerate offline: `readmenator . --rebuild` (no network, no tokens).
