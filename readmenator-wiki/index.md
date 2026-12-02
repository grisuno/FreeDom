# Second Brain

*Last synthesized: 2026-12-02 | 485 files | 22 concept pages | offline, zero tokens*

> Raw sources -> readmenator wiki -> links (Karpathy LLM Wiki Pattern, deterministic).
> Start here, then open one community page. Prefer grep over full reads.

## Vault Overview

The codebase centres on `browser_ui.c`, `css.h`, `tab.c`. Architecturally it is 6 layers, dominant utility (302 files) across 22 import-based communities. Recorded risk surface: 0 security findings and 1 dependency cycles.

Surprising tissue lives between include: browser_ui, src: tab, src: css: 20 extracted cross-community imports and 0 inferred bridges. Follow `connections.json` sorted by strength before refactoring.

Open work clusters around documentation (26% file coverage), 0 security findings, 10 taint paths, and 5 suggested exploration questions in `queries.md`.

## Stats

| Metric | Value |
|--------|-------|
| Files | 485 |
| Symbols | 10009 |
| Resolved imports | 870 |
| Languages | c, h, py, sh |
| Communities | 22 |
| Doc coverage | 26% (127/485 files) |
| Security findings | 0 |
| Estimated read cost | ~292167 tokens (chars/4, offline so $0) |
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

- [include: browser_ui (77 files, cohesion 0.53)](./community_0_include_browser_ui.md)
- [src: tab (62 files, cohesion 0.67)](./community_1_src_tab.md)
- [src: css (60 files, cohesion 0.69)](./community_2_src_css.md)
- [include: page_view (52 files, cohesion 0.52)](./community_3_include_page_view.md)
- [include: bui_chrome (35 files, cohesion 0.63)](./community_4_include_bui_chrome.md)
- [src: page_view (28 files, cohesion 0.47)](./community_5_src_page_view.md)
- [include: http_cache (28 files, cohesion 0.77)](./community_6_include_http_cache.md)
- [include: browser (24 files, cohesion 0.57)](./community_7_include_browser.md)
- [include: secure_fetch (24 files, cohesion 0.62)](./community_8_include_secure_fetch.md)
- [src: media_decoder (15 files, cohesion 0.48)](./community_9_src_media_decoder.md)
- [src: frame_host (9 files, cohesion 0.69)](./community_10_src_frame_host.md)
- [include: download (8 files, cohesion 0.78)](./community_11_include_download.md)
- [include: prefetch (8 files, cohesion 0.64)](./community_12_include_prefetch.md)
- [include: fb_cmdline (7 files, cohesion 0.46)](./community_13_include_fb_cmdline.md)
- [include: pres_hints (7 files, cohesion 0.60)](./community_14_include_pres_hints.md)
- [include: css_counter (4 files, cohesion 0.75)](./community_15_include_css_counter.md)
- [include: media_probe (4 files, cohesion 0.75)](./community_16_include_media_probe.md)
- [include: scroll_req (4 files, cohesion 0.50)](./community_17_include_scroll_req.md)
- [include: sha2 (3 files, cohesion 0.67)](./community_18_include_sha2.md)
- [include: subreq_batch (3 files, cohesion 0.67)](./community_19_include_subreq_batch.md)
- [tools (3 files, cohesion 1.00)](./community_20_tools.md)
- [orphans (20 files, cohesion 0.00)](./community_21_orphans.md)

## God Nodes

| File | Score |
|------|-------|
| `gui/browser_ui.c` | 241.4 (large, maybe generated) |
| `include/css.h` | 104.8 |
| `src/tab.c` | 103.3 (large, maybe generated) |
| `src/page_view.c` | 63.7 (large, maybe generated) |
| `src/css.c` | 63.6 (large, maybe generated) |

## Strongest Connections

- 2 -> 3: depends_on (strength 0.9, EXTRACTED)
- 3 -> 1: depends_on (strength 0.9, EXTRACTED)
- 9 -> 1: depends_on (strength 0.9, EXTRACTED)
- 5 -> 1: depends_on (strength 0.9, EXTRACTED)
- 5 -> 3: depends_on (strength 0.9, EXTRACTED)
- 4 -> 1: depends_on (strength 0.9, EXTRACTED)
- 0 -> 1: depends_on (strength 0.9, EXTRACTED)
- 0 -> 17: depends_on (strength 0.9, EXTRACTED)
- 0 -> 7: depends_on (strength 0.9, EXTRACTED)
- 0 -> 14: depends_on (strength 0.9, EXTRACTED)

## Navigation Tips

- Obsidian Graph View works: every community page links back here.
- `connections.json` is machine-readable for GraphRAG pipelines.
- `REPORT.md` states what was extracted vs inferred and current limits.
- Regenerate offline: `readmenator . --rebuild` (no network, no tokens).
