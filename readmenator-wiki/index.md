# Second Brain

*Last synthesized: 2026-12-23 | 827 files | 24 concept pages | offline, zero tokens*

> Raw sources -> readmenator wiki -> links (Karpathy LLM Wiki Pattern, deterministic).
> Start here, then open one community page. Prefer grep over full reads.

## Vault Overview

The codebase centres on `bui_window.h`, `bui_shared.h`, `tab_internal.h`. Architecturally it is 6 layers, dominant utility (552 files) across 24 import-based communities. Recorded risk surface: 0 security findings and 1 dependency cycles.

Surprising tissue lives between src: tab_internal, include: bui_window, src: css_internal: 20 extracted cross-community imports and 0 inferred bridges. Follow `connections.json` sorted by strength before refactoring.

Open work clusters around documentation (31% file coverage), 0 security findings, 20 taint paths, and 5 suggested exploration questions in `queries.md`.

## Stats

| Metric | Value |
|--------|-------|
| Files | 827 |
| Symbols | 16486 |
| Resolved imports | 1445 |
| Languages | c, h, inc, js, py, sh |
| Communities | 24 |
| Doc coverage | 31% (254/827 files) |
| Security findings | 0 |
| Estimated read cost | ~507042 tokens (chars/4, offline so $0) |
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

- [src: tab_internal (123 files, cohesion 0.72)](./community_0_src_tab_internal.md)
- [include: bui_window (117 files, cohesion 0.57)](./community_1_include_bui_window.md)
- [src: css_internal (82 files, cohesion 0.69)](./community_2_src_css_internal.md)
- [src: page_view_internal (77 files, cohesion 0.52)](./community_3_src_page_view_internal.md)
- [src: ext_api (58 files, cohesion 0.72)](./community_4_src_ext_api.md)
- [src: secure_fetch (49 files, cohesion 0.65)](./community_5_src_secure_fetch.md)
- [gui (48 files, cohesion 0.78)](./community_6_gui.md)
- [include: bui_settings (37 files, cohesion 0.72)](./community_7_include_bui_settings.md)
- [src: page_view (36 files, cohesion 0.56)](./community_8_src_page_view.md)
- [include: http_cache (32 files, cohesion 0.76)](./community_9_include_http_cache.md)
- [include: bui_chrome (25 files, cohesion 0.60)](./community_10_include_bui_chrome.md)
- [src: svg_render (24 files, cohesion 0.47)](./community_11_src_svg_render.md)
- [src: mse_player (24 files, cohesion 0.64)](./community_12_src_mse_player.md)
- [src: tab_parent (21 files, cohesion 0.65)](./community_13_src_tab_parent.md)
- [src: js_crypto (9 files, cohesion 0.80)](./community_14_src_js_crypto.md)
- [include: download (8 files, cohesion 0.70)](./community_15_include_download.md)
- [include: fb_cmdline (7 files, cohesion 0.46)](./community_16_include_fb_cmdline.md)
- [include: media_probe (4 files, cohesion 0.75)](./community_17_include_media_probe.md)
- [include: sel_syntax (4 files, cohesion 0.75)](./community_18_include_sel_syntax.md)
- [include: text_codec (4 files, cohesion 0.75)](./community_19_include_text_codec.md)
- [tools (4 files, cohesion 1.00)](./community_20_tools.md)
- [include: sha2 (3 files, cohesion 0.67)](./community_21_include_sha2.md)
- [include: subreq_batch (3 files, cohesion 0.67)](./community_22_include_subreq_batch.md)
- [orphans (28 files, cohesion 0.00)](./community_23_orphans.md)

## God Nodes

| File | Score |
|------|-------|
| `gui/bui_window.h` | 200.7 |
| `gui/bui_shared.h` | 163.5 |
| `src/tab_internal.h` | 125.8 |
| `include/css.h` | 123.5 |
| `include/js_sandbox.h` | 96.2 |

## Strongest Connections

- 2 -> 3: depends_on (strength 0.9, EXTRACTED)
- 3 -> 0: depends_on (strength 0.9, EXTRACTED)
- 4 -> 2: depends_on (strength 0.9, EXTRACTED)
- 6 -> 2: depends_on (strength 0.9, EXTRACTED)
- 8 -> 0: depends_on (strength 0.9, EXTRACTED)
- 1 -> 2: depends_on (strength 0.9, EXTRACTED)
- 10 -> 0: depends_on (strength 0.9, EXTRACTED)
- 3 -> 6: depends_on (strength 0.9, EXTRACTED)
- 10 -> 3: depends_on (strength 0.9, EXTRACTED)
- 7 -> 6: depends_on (strength 0.9, EXTRACTED)

## Navigation Tips

- Obsidian Graph View works: every community page links back here.
- `connections.json` is machine-readable for GraphRAG pipelines.
- `REPORT.md` states what was extracted vs inferred and current limits.
- Regenerate offline: `readmenator . --rebuild` (no network, no tokens).
