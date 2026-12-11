# Second Brain

*Last synthesized: 2026-12-11 | 554 files | 22 concept pages | offline, zero tokens*

> Raw sources -> readmenator wiki -> links (Karpathy LLM Wiki Pattern, deterministic).
> Start here, then open one community page. Prefer grep over full reads.

## Vault Overview

The codebase centres on `bui_window.h`, `css.h`, `tab_internal.h`. Architecturally it is 6 layers, dominant utility (355 files) across 22 import-based communities. Recorded risk surface: 0 security findings and 1 dependency cycles.

Surprising tissue lives between include: tab, src: tab_internal, src: page_view_internal: 20 extracted cross-community imports and 0 inferred bridges. Follow `connections.json` sorted by strength before refactoring.

Open work clusters around documentation (25% file coverage), 0 security findings, 20 taint paths, and 5 suggested exploration questions in `queries.md`.

## Stats

| Metric | Value |
|--------|-------|
| Files | 554 |
| Symbols | 11311 |
| Resolved imports | 961 |
| Languages | c, h, py, sh |
| Communities | 22 |
| Doc coverage | 25% (139/554 files) |
| Security findings | 0 |
| Estimated read cost | ~315013 tokens (chars/4, offline so $0) |
| Large files (>256KB, maybe generated) | 3: `test_css.c`, `test_page_view.c`, `test_tab.c` |

## Reading Order

1. Skim Stats and God Nodes below for blast radius.
2. Open the largest community page first, then follow Connections.
3. Use `queries.md` for the next question; log the answer there.

```
grep -rn '<keyword>' index.md community_*.md
readmenator query "<question>" --target freedom-0.0.3
```

## Concept Wiki

- [include: tab (87 files, cohesion 0.55)](./community_0_include_tab.md)
- [src: tab_internal (73 files, cohesion 0.68)](./community_1_src_tab_internal.md)
- [src: page_view_internal (68 files, cohesion 0.54)](./community_2_src_page_view_internal.md)
- [src: css_internal (53 files, cohesion 0.67)](./community_3_src_css_internal.md)
- [include: secure_fetch (38 files, cohesion 0.63)](./community_4_include_secure_fetch.md)
- [src: bui_chrome (29 files, cohesion 0.60)](./community_5_src_bui_chrome.md)
- [src: canvas2d (28 files, cohesion 0.52)](./community_6_src_canvas2d.md)
- [src: tab_parent (28 files, cohesion 0.64)](./community_7_src_tab_parent.md)
- [include: http_cache (28 files, cohesion 0.77)](./community_8_include_http_cache.md)
- [gui (23 files, cohesion 0.96)](./community_9_gui.md)
- [src: text_shape (17 files, cohesion 0.51)](./community_10_src_text_shape.md)
- [include: browser (11 files, cohesion 0.67)](./community_11_include_browser.md)
- [src: frame_host (9 files, cohesion 0.69)](./community_12_src_frame_host.md)
- [include: download (8 files, cohesion 0.78)](./community_13_include_download.md)
- [include: fb_cmdline (7 files, cohesion 0.46)](./community_14_include_fb_cmdline.md)
- [include: pres_hints (7 files, cohesion 0.60)](./community_15_include_pres_hints.md)
- [src: page_view (5 files, cohesion 0.80)](./community_16_src_page_view.md)
- [include: media_probe (4 files, cohesion 0.75)](./community_17_include_media_probe.md)
- [tools (4 files, cohesion 1.00)](./community_18_tools.md)
- [include: sha2 (3 files, cohesion 0.67)](./community_19_include_sha2.md)
- [include: subreq_batch (3 files, cohesion 0.67)](./community_20_include_subreq_batch.md)
- [orphans (21 files, cohesion 0.00)](./community_21_orphans.md)

## God Nodes

| File | Score |
|------|-------|
| `gui/bui_window.h` | 170.5 |
| `include/css.h` | 104.8 |
| `src/tab_internal.h` | 99.8 |
| `gui/bui_shared.h` | 80.2 |
| `src/page_view_internal.h` | 69.4 |

## Strongest Connections

- 2 -> 3: depends_on (strength 0.9, EXTRACTED)
- 2 -> 1: depends_on (strength 0.9, EXTRACTED)
- 6 -> 1: depends_on (strength 0.9, EXTRACTED)
- 6 -> 2: depends_on (strength 0.9, EXTRACTED)
- 5 -> 1: depends_on (strength 0.9, EXTRACTED)
- 5 -> 6: depends_on (strength 0.9, EXTRACTED)
- 5 -> 4: depends_on (strength 0.9, EXTRACTED)
- 9 -> 0: depends_on (strength 0.9, EXTRACTED)
- 2 -> 5: depends_on (strength 0.9, EXTRACTED)
- 5 -> 3: depends_on (strength 0.9, EXTRACTED)

## Navigation Tips

- Obsidian Graph View works: every community page links back here.
- `connections.json` is machine-readable for GraphRAG pipelines.
- `REPORT.md` states what was extracted vs inferred and current limits.
- Regenerate offline: `readmenator . --rebuild` (no network, no tokens).
