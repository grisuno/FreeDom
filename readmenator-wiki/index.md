# Second Brain

*Last synthesized: 2026-12-17 | 677 files | 25 concept pages | offline, zero tokens*

> Raw sources -> readmenator wiki -> links (Karpathy LLM Wiki Pattern, deterministic).
> Start here, then open one community page. Prefer grep over full reads.

## Vault Overview

The codebase centres on `bui_window.h`, `tab_internal.h`, `css.h`. Architecturally it is 6 layers, dominant utility (449 files) across 25 import-based communities. Recorded risk surface: 0 security findings and 1 dependency cycles.

Surprising tissue lives between src: tab_internal, include: tab, src: page_view_internal: 20 extracted cross-community imports and 0 inferred bridges. Follow `connections.json` sorted by strength before refactoring.

Open work clusters around documentation (29% file coverage), 0 security findings, 20 taint paths, and 5 suggested exploration questions in `queries.md`.

## Stats

| Metric | Value |
|--------|-------|
| Files | 677 |
| Symbols | 13062 |
| Resolved imports | 1175 |
| Languages | c, h, inc, js, py, sh |
| Communities | 25 |
| Doc coverage | 29% (193/677 files) |
| Security findings | 0 |
| Estimated read cost | ~369996 tokens (chars/4, offline so $0) |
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

- [src: tab_internal (104 files, cohesion 0.72)](./community_0_src_tab_internal.md)
- [include: tab (99 files, cohesion 0.55)](./community_1_include_tab.md)
- [src: page_view_internal (76 files, cohesion 0.55)](./community_2_src_page_view_internal.md)
- [src: css_internal (46 files, cohesion 0.65)](./community_3_src_css_internal.md)
- [src: secure_fetch (45 files, cohesion 0.71)](./community_4_src_secure_fetch.md)
- [gui (31 files, cohesion 0.97)](./community_5_gui.md)
- [src: frame_host (29 files, cohesion 0.51)](./community_6_src_frame_host.md)
- [include: mse_player (28 files, cohesion 0.57)](./community_7_include_mse_player.md)
- [include: http_cache (28 files, cohesion 0.77)](./community_8_include_http_cache.md)
- [include: bui_chrome (26 files, cohesion 0.59)](./community_9_include_bui_chrome.md)
- [src: tab_parent (26 files, cohesion 0.69)](./community_10_src_tab_parent.md)
- [src: ext_api (20 files, cohesion 0.69)](./community_11_src_ext_api.md)
- [src: text_shape (17 files, cohesion 0.48)](./community_12_src_text_shape.md)
- [src: prefetch (17 files, cohesion 0.55)](./community_13_src_prefetch.md)
- [src: svg_render (15 files, cohesion 0.53)](./community_14_src_svg_render.md)
- [include: download (8 files, cohesion 0.78)](./community_15_include_download.md)
- [include: pres_hints (7 files, cohesion 0.60)](./community_16_include_pres_hints.md)
- [src: tab_child_ev (7 files, cohesion 0.67)](./community_17_src_tab_child_ev.md)
- [src: page_view (5 files, cohesion 0.80)](./community_18_src_page_view.md)
- [include: media_probe (4 files, cohesion 0.75)](./community_19_include_media_probe.md)
- [include: sel_syntax (4 files, cohesion 0.75)](./community_20_include_sel_syntax.md)
- [tools (4 files, cohesion 1.00)](./community_21_tools.md)
- [include: sha2 (3 files, cohesion 0.67)](./community_22_include_sha2.md)
- [include: subreq_batch (3 files, cohesion 0.67)](./community_23_include_subreq_batch.md)
- [orphans (25 files, cohesion 0.00)](./community_24_orphans.md)

## God Nodes

| File | Score |
|------|-------|
| `gui/bui_window.h` | 183.6 |
| `src/tab_internal.h` | 113.1 |
| `include/css.h` | 109.2 |
| `gui/bui_shared.h` | 102.2 |
| `include/js_sandbox.h` | 79.8 |

## Strongest Connections

- 2 -> 3: depends_on (strength 0.9, EXTRACTED)
- 2 -> 0: depends_on (strength 0.9, EXTRACTED)
- 11 -> 2: depends_on (strength 0.9, EXTRACTED)
- 7 -> 0: depends_on (strength 0.9, EXTRACTED)
- 13 -> 0: depends_on (strength 0.9, EXTRACTED)
- 9 -> 2: depends_on (strength 0.9, EXTRACTED)
- 9 -> 13: depends_on (strength 0.9, EXTRACTED)
- 5 -> 1: depends_on (strength 0.9, EXTRACTED)
- 9 -> 3: depends_on (strength 0.9, EXTRACTED)
- 1 -> 0: depends_on (strength 0.9, EXTRACTED)

## Navigation Tips

- Obsidian Graph View works: every community page links back here.
- `connections.json` is machine-readable for GraphRAG pipelines.
- `REPORT.md` states what was extracted vs inferred and current limits.
- Regenerate offline: `readmenator . --rebuild` (no network, no tokens).
