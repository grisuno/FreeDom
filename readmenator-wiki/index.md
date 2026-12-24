# Second Brain

*Last synthesized: 2026-12-24 | 879 files | 24 concept pages | offline, zero tokens*

> Raw sources -> readmenator wiki -> links (Karpathy LLM Wiki Pattern, deterministic).
> Start here, then open one community page. Prefer grep over full reads.

## Vault Overview

The codebase centres on `bui_window.h`, `bui_shared.h`, `tab_internal.h`. Architecturally it is 6 layers, dominant utility (596 files) across 24 import-based communities. Recorded risk surface: 0 security findings and 4 dependency cycles.

Surprising tissue lives between src: tab_internal, include: bui_window, src: css_internal: 20 extracted cross-community imports and 0 inferred bridges. Follow `connections.json` sorted by strength before refactoring.

Open work clusters around documentation (32% file coverage), 0 security findings, 20 taint paths, and 5 suggested exploration questions in `queries.md`.

## Stats

| Metric | Value |
|--------|-------|
| Files | 879 |
| Symbols | 17494 |
| Resolved imports | 1505 |
| Languages | c, h, inc, js, py, sh |
| Communities | 24 |
| Doc coverage | 32% (281/879 files) |
| Security findings | 0 |
| Estimated read cost | ~540057 tokens (chars/4, offline so $0) |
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

- [src: tab_internal (131 files, cohesion 0.72)](./community_0_src_tab_internal.md)
- [include: bui_window (112 files, cohesion 0.55)](./community_1_include_bui_window.md)
- [src: css_internal (87 files, cohesion 0.70)](./community_2_src_css_internal.md)
- [gui (81 files, cohesion 0.77)](./community_3_gui.md)
- [src: page_view_internal (75 files, cohesion 0.52)](./community_4_src_page_view_internal.md)
- [src: ext_api (58 files, cohesion 0.72)](./community_5_src_ext_api.md)
- [src: secure_fetch (53 files, cohesion 0.66)](./community_6_src_secure_fetch.md)
- [src: svg_render (37 files, cohesion 0.49)](./community_7_src_svg_render.md)
- [src: page_view (32 files, cohesion 0.56)](./community_8_src_page_view.md)
- [include: http_cache (32 files, cohesion 0.76)](./community_9_include_http_cache.md)
- [src: bui_chrome (28 files, cohesion 0.64)](./community_10_src_bui_chrome.md)
- [src: mse_player (24 files, cohesion 0.64)](./community_11_src_mse_player.md)
- [src: tab_parent (23 files, cohesion 0.66)](./community_12_src_tab_parent.md)
- [src: frame_host (22 files, cohesion 0.56)](./community_13_src_frame_host.md)
- [src: js_crypto (9 files, cohesion 0.80)](./community_14_src_js_crypto.md)
- [include: fb_cmdline (7 files, cohesion 0.46)](./community_15_include_fb_cmdline.md)
- [include: media_probe (4 files, cohesion 0.75)](./community_16_include_media_probe.md)
- [include: sel_syntax (4 files, cohesion 0.75)](./community_17_include_sel_syntax.md)
- [include: text_codec (4 files, cohesion 0.75)](./community_18_include_text_codec.md)
- [tools (4 files, cohesion 1.00)](./community_19_tools.md)
- [include: sha2 (3 files, cohesion 0.67)](./community_20_include_sha2.md)
- [include: subreq_batch (3 files, cohesion 0.67)](./community_21_include_subreq_batch.md)
- [src/shims (3 files, cohesion 1.00)](./community_22_src_shims.md)
- [orphans (43 files, cohesion 0.00)](./community_23_orphans.md)

## God Nodes

| File | Score |
|------|-------|
| `gui/bui_window.h` | 200.7 |
| `gui/bui_shared.h` | 174.8 |
| `src/tab_internal.h` | 134.3 |
| `include/css.h` | 125.7 |
| `include/js_sandbox.h` | 102.2 |

## Strongest Connections

- 2 -> 4: depends_on (strength 0.9, EXTRACTED)
- 4 -> 0: depends_on (strength 0.9, EXTRACTED)
- 5 -> 2: depends_on (strength 0.9, EXTRACTED)
- 3 -> 2: depends_on (strength 0.9, EXTRACTED)
- 8 -> 0: depends_on (strength 0.9, EXTRACTED)
- 7 -> 0: depends_on (strength 0.9, EXTRACTED)
- 7 -> 4: depends_on (strength 0.9, EXTRACTED)
- 1 -> 2: depends_on (strength 0.9, EXTRACTED)
- 13 -> 0: depends_on (strength 0.9, EXTRACTED)
- 4 -> 3: depends_on (strength 0.9, EXTRACTED)

## Navigation Tips

- Obsidian Graph View works: every community page links back here.
- `connections.json` is machine-readable for GraphRAG pipelines.
- `REPORT.md` states what was extracted vs inferred and current limits.
- Regenerate offline: `readmenator . --rebuild` (no network, no tokens).
