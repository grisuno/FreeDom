# Second Brain

*Last synthesized: 2026-12-22 | 790 files | 23 concept pages | offline, zero tokens*

> Raw sources -> readmenator wiki -> links (Karpathy LLM Wiki Pattern, deterministic).
> Start here, then open one community page. Prefer grep over full reads.

## Vault Overview

The codebase centres on `bui_window.h`, `bui_shared.h`, `css.h`. Architecturally it is 6 layers, dominant utility (529 files) across 23 import-based communities. Recorded risk surface: 0 security findings and 1 dependency cycles.

Surprising tissue lives between src: tab_internal, include: bui_window, src: css_internal: 20 extracted cross-community imports and 0 inferred bridges. Follow `connections.json` sorted by strength before refactoring.

Open work clusters around documentation (30% file coverage), 0 security findings, 20 taint paths, and 5 suggested exploration questions in `queries.md`.

## Stats

| Metric | Value |
|--------|-------|
| Files | 790 |
| Symbols | 15810 |
| Resolved imports | 1377 |
| Languages | c, h, inc, js, py, sh |
| Communities | 23 |
| Doc coverage | 30% (237/790 files) |
| Security findings | 0 |
| Estimated read cost | ~477555 tokens (chars/4, offline so $0) |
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

- [src: tab_internal (117 files, cohesion 0.72)](./community_0_src_tab_internal.md)
- [include: bui_window (113 files, cohesion 0.57)](./community_1_include_bui_window.md)
- [src: css_internal (81 files, cohesion 0.69)](./community_2_src_css_internal.md)
- [src: page_view_internal (65 files, cohesion 0.50)](./community_3_src_page_view_internal.md)
- [src: ext_api (58 files, cohesion 0.72)](./community_4_src_ext_api.md)
- [src: secure_fetch (49 files, cohesion 0.66)](./community_5_src_secure_fetch.md)
- [gui (47 files, cohesion 0.79)](./community_6_gui.md)
- [src: canvas2d (40 files, cohesion 0.52)](./community_7_src_canvas2d.md)
- [include: http_cache (32 files, cohesion 0.76)](./community_8_include_http_cache.md)
- [src: bui_chrome (30 files, cohesion 0.59)](./community_9_src_bui_chrome.md)
- [src: mse_player (24 files, cohesion 0.64)](./community_10_src_mse_player.md)
- [src: page_view (23 files, cohesion 0.55)](./community_11_src_page_view.md)
- [include: bui_settings (22 files, cohesion 0.71)](./community_12_include_bui_settings.md)
- [src: tab_parent (21 files, cohesion 0.65)](./community_13_src_tab_parent.md)
- [include: download (8 files, cohesion 0.70)](./community_14_include_download.md)
- [include: fb_cmdline (7 files, cohesion 0.46)](./community_15_include_fb_cmdline.md)
- [src: tab_child_ev (7 files, cohesion 0.67)](./community_16_src_tab_child_ev.md)
- [include: media_probe (4 files, cohesion 0.75)](./community_17_include_media_probe.md)
- [include: sel_syntax (4 files, cohesion 0.75)](./community_18_include_sel_syntax.md)
- [tools (4 files, cohesion 1.00)](./community_19_tools.md)
- [include: sha2 (3 files, cohesion 0.67)](./community_20_include_sha2.md)
- [include: subreq_batch (3 files, cohesion 0.67)](./community_21_include_subreq_batch.md)
- [orphans (28 files, cohesion 0.00)](./community_22_orphans.md)

## God Nodes

| File | Score |
|------|-------|
| `gui/bui_window.h` | 196.5 |
| `gui/bui_shared.h` | 155.9 |
| `include/css.h` | 123.4 |
| `src/tab_internal.h` | 119.6 |
| `include/js_sandbox.h` | 90.1 |

## Strongest Connections

- 2 -> 3: depends_on (strength 0.9, EXTRACTED)
- 3 -> 0: depends_on (strength 0.9, EXTRACTED)
- 4 -> 2: depends_on (strength 0.9, EXTRACTED)
- 6 -> 2: depends_on (strength 0.9, EXTRACTED)
- 11 -> 0: depends_on (strength 0.9, EXTRACTED)
- 7 -> 0: depends_on (strength 0.9, EXTRACTED)
- 7 -> 3: depends_on (strength 0.9, EXTRACTED)
- 1 -> 2: depends_on (strength 0.9, EXTRACTED)
- 9 -> 0: depends_on (strength 0.9, EXTRACTED)
- 3 -> 6: depends_on (strength 0.9, EXTRACTED)

## Navigation Tips

- Obsidian Graph View works: every community page links back here.
- `connections.json` is machine-readable for GraphRAG pipelines.
- `REPORT.md` states what was extracted vs inferred and current limits.
- Regenerate offline: `readmenator . --rebuild` (no network, no tokens).
