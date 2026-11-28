# Second Brain

*Last synthesized: 2026-11-28 | 432 files | 19 concept pages | offline, zero tokens*

> Raw sources -> readmenator wiki -> links (Karpathy LLM Wiki Pattern, deterministic).
> Start here, then open one community page. Prefer grep over full reads.

## Vault Overview

The codebase centres on `browser_ui.c`, `css.h`, `tab.c`. Architecturally it is 6 layers, dominant utility (266 files) across 19 import-based communities. Recorded risk surface: 0 security findings and 1 dependency cycles.

Surprising tissue lives between include: browser_ui, src: tab, src: css: 20 extracted cross-community imports and 0 inferred bridges. Follow `connections.json` sorted by strength before refactoring.

Open work clusters around documentation (27% file coverage), 0 security findings, 10 taint paths, and 5 suggested exploration questions in `queries.md`.

## Stats

| Metric | Value |
|--------|-------|
| Files | 432 |
| Symbols | 9157 |
| Resolved imports | 779 |
| Languages | c, h, py, sh |
| Communities | 19 |
| Doc coverage | 27% (115/432 files) |
| Security findings | 0 |
| Estimated read cost | ~273402 tokens (chars/4, offline so $0) |
| Large files (>256KB, maybe generated) | 6: `browser_ui.c`, `css.c`, `page_view.c`, `tab.c`, `test_css.c` (+1 more) |

## Reading Order

1. Skim Stats and God Nodes below for blast radius.
2. Open the largest community page first, then follow Connections.
3. Use `queries.md` for the next question; log the answer there.

```
grep -rn '<keyword>' index.md community_*.md
readmenator query "<question>" --target freedom-0.0.3
```

## Concept Wiki

- [include: browser_ui (72 files, cohesion 0.54)](./community_0_include_browser_ui.md)
- [src: tab (63 files, cohesion 0.71)](./community_1_src_tab.md)
- [src: css (59 files, cohesion 0.68)](./community_2_src_css.md)
- [include: page_view (43 files, cohesion 0.49)](./community_3_include_page_view.md)
- [include: bui_chrome (30 files, cohesion 0.61)](./community_4_include_bui_chrome.md)
- [include: http_cache (28 files, cohesion 0.77)](./community_5_include_http_cache.md)
- [include: secure_fetch (24 files, cohesion 0.64)](./community_6_include_secure_fetch.md)
- [include: browser (20 files, cohesion 0.56)](./community_7_include_browser.md)
- [include: text_shape (16 files, cohesion 0.55)](./community_8_include_text_shape.md)
- [include: svg_render (14 files, cohesion 0.62)](./community_9_include_svg_render.md)
- [include: download (8 files, cohesion 0.78)](./community_10_include_download.md)
- [include: prefetch (8 files, cohesion 0.64)](./community_11_include_prefetch.md)
- [include: fb_cmdline (7 files, cohesion 0.46)](./community_12_include_fb_cmdline.md)
- [include: pres_hints (7 files, cohesion 0.60)](./community_13_include_pres_hints.md)
- [include: css_counter (4 files, cohesion 0.75)](./community_14_include_css_counter.md)
- [include: sha2 (3 files, cohesion 0.67)](./community_15_include_sha2.md)
- [include: subreq_batch (3 files, cohesion 0.67)](./community_16_include_subreq_batch.md)
- [tools (3 files, cohesion 1.00)](./community_17_tools.md)
- [orphans (20 files, cohesion 0.00)](./community_18_orphans.md)

## God Nodes

| File | Score |
|------|-------|
| `gui/browser_ui.c` | 218.0 (large, maybe generated) |
| `include/css.h` | 104.8 |
| `src/tab.c` | 92.0 (large, maybe generated) |
| `src/css.c` | 63.6 (large, maybe generated) |
| `src/page_view.c` | 63.5 (large, maybe generated) |

## Strongest Connections

- 2 -> 3: depends_on (strength 0.9, EXTRACTED)
- 3 -> 1: depends_on (strength 0.9, EXTRACTED)
- 4 -> 1: depends_on (strength 0.9, EXTRACTED)
- 0 -> 1: depends_on (strength 0.9, EXTRACTED)
- 0 -> 7: depends_on (strength 0.9, EXTRACTED)
- 0 -> 13: depends_on (strength 0.9, EXTRACTED)
- 0 -> 3: depends_on (strength 0.9, EXTRACTED)
- 0 -> 2: depends_on (strength 0.9, EXTRACTED)
- 0 -> 9: depends_on (strength 0.9, EXTRACTED)
- 0 -> 8: depends_on (strength 0.9, EXTRACTED)

## Navigation Tips

- Obsidian Graph View works: every community page links back here.
- `connections.json` is machine-readable for GraphRAG pipelines.
- `REPORT.md` states what was extracted vs inferred and current limits.
- Regenerate offline: `readmenator . --rebuild` (no network, no tokens).
