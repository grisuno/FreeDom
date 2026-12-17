# Second Brain

*Last synthesized: 2026-12-17 | 670 files | 23 concept pages | offline, zero tokens*

> Raw sources -> readmenator wiki -> links (Karpathy LLM Wiki Pattern, deterministic).
> Start here, then open one community page. Prefer grep over full reads.

## Vault Overview

The codebase centres on `bui_window.h`, `tab_internal.h`, `css.h`. Architecturally it is 6 layers, dominant utility (447 files) across 23 import-based communities. Recorded risk surface: 0 security findings and 1 dependency cycles.

Surprising tissue lives between include: tab, src: tab_internal, src: page_view_internal: 20 extracted cross-community imports and 0 inferred bridges. Follow `connections.json` sorted by strength before refactoring.

Open work clusters around documentation (29% file coverage), 0 security findings, 20 taint paths, and 5 suggested exploration questions in `queries.md`.

## Stats

| Metric | Value |
|--------|-------|
| Files | 670 |
| Symbols | 12889 |
| Resolved imports | 1154 |
| Languages | c, h, inc, js, py, sh |
| Communities | 23 |
| Doc coverage | 29% (192/670 files) |
| Security findings | 0 |
| Estimated read cost | ~366050 tokens (chars/4, offline so $0) |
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

- [include: tab (100 files, cohesion 0.58)](./community_0_include_tab.md)
- [src: tab_internal (98 files, cohesion 0.71)](./community_1_src_tab_internal.md)
- [src: page_view_internal (71 files, cohesion 0.53)](./community_2_src_page_view_internal.md)
- [src: css_internal (57 files, cohesion 0.68)](./community_3_src_css_internal.md)
- [src: secure_fetch (45 files, cohesion 0.71)](./community_4_src_secure_fetch.md)
- [src: dnr (44 files, cohesion 0.66)](./community_5_src_dnr.md)
- [src: bui_chrome (33 files, cohesion 0.61)](./community_6_src_bui_chrome.md)
- [gui (31 files, cohesion 0.97)](./community_7_gui.md)
- [include: mse_player (28 files, cohesion 0.57)](./community_8_include_mse_player.md)
- [include: http_cache (28 files, cohesion 0.77)](./community_9_include_http_cache.md)
- [src: tab_parent (26 files, cohesion 0.69)](./community_10_src_tab_parent.md)
- [src: text_shape (21 files, cohesion 0.49)](./community_11_src_text_shape.md)
- [src: svg_render (15 files, cohesion 0.53)](./community_12_src_svg_render.md)
- [include: fb_cmdline (11 files, cohesion 0.42)](./community_13_include_fb_cmdline.md)
- [include: pres_hints (7 files, cohesion 0.60)](./community_14_include_pres_hints.md)
- [src: webcrypto (7 files, cohesion 0.67)](./community_15_src_webcrypto.md)
- [src: page_view (5 files, cohesion 0.80)](./community_16_src_page_view.md)
- [include: media_probe (4 files, cohesion 0.75)](./community_17_include_media_probe.md)
- [include: sel_syntax (4 files, cohesion 0.75)](./community_18_include_sel_syntax.md)
- [tools (4 files, cohesion 1.00)](./community_19_tools.md)
- [include: sha2 (3 files, cohesion 0.67)](./community_20_include_sha2.md)
- [include: subreq_batch (3 files, cohesion 0.67)](./community_21_include_subreq_batch.md)
- [orphans (25 files, cohesion 0.00)](./community_22_orphans.md)

## God Nodes

| File | Score |
|------|-------|
| `gui/bui_window.h` | 181.6 |
| `src/tab_internal.h` | 112.8 |
| `include/css.h` | 105.0 |
| `gui/bui_shared.h` | 102.2 |
| `include/js_sandbox.h` | 77.8 |

## Strongest Connections

- 2 -> 3: depends_on (strength 0.9, EXTRACTED)
- 2 -> 1: depends_on (strength 0.9, EXTRACTED)
- 8 -> 1: depends_on (strength 0.9, EXTRACTED)
- 6 -> 1: depends_on (strength 0.9, EXTRACTED)
- 6 -> 2: depends_on (strength 0.9, EXTRACTED)
- 7 -> 0: depends_on (strength 0.9, EXTRACTED)
- 6 -> 3: depends_on (strength 0.9, EXTRACTED)
- 0 -> 1: depends_on (strength 0.9, EXTRACTED)
- 0 -> 4: depends_on (strength 0.9, EXTRACTED)
- 0 -> 14: depends_on (strength 0.9, EXTRACTED)

## Navigation Tips

- Obsidian Graph View works: every community page links back here.
- `connections.json` is machine-readable for GraphRAG pipelines.
- `REPORT.md` states what was extracted vs inferred and current limits.
- Regenerate offline: `readmenator . --rebuild` (no network, no tokens).
