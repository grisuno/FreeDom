# Splitting the monoliths

[Back to README](../README.md)

The owner's decision before adding new features was to fix the base first: the
four largest translation units had grown into "god objects". This page records
what was split, how equivalence was proven, and what is still monolithic. The
working log is the Tanda 119 entry in [CLAUDE.md](../CLAUDE.md).

## What was split

| Before | Lines | After |
| :-- | --: | :-- |
| `gui/browser_ui.c` | 24,275 | `gui/bui_*.c` units (24 today) plus `bui_window.h`, `bui_layout.h`, `bui_shared.h` |
| `src/page_view.c` | 8,152 | 6 units sharing `src/page_view_internal.h` (now 1,779 lines in `page_view.c`) |
| `src/css.c` | 7,335 | 6 units sharing `src/css_internal.h` (now 1,786 lines in `css.c`) |
| `src/tab.c` | 5,923 | 5 units sharing `src/tab_internal.h` (now 1,274 lines in `tab.c`) |

The rule is contract-based: a unit owns one job, and only what another unit
actually uses crosses the boundary. Everything else stays `static`. Shared
types and cross-unit declarations live in the `*_internal.h` header of the
subsystem.

## How the split is done

`tools/csplit.py` (`make csplit`) performs the cut. It also refuses a macro
that is defined after it is used, which caught a real bug: a
`#define read_full tab_read_full` alias made the buffered protocol reader call
itself. The alias is gone and the calls are explicit.

## Equivalence evidence

A refactor is only safe if the output does not move. For the split commit:

- 222 outputs (`--download-png` and `--dump-layout` over the page corpus and
  `examples/`) were byte-identical to the previous HEAD. jkanime, gitlab and
  justpaste were already non-deterministic at HEAD and were excluded on that
  basis.
- 125 CMocka suites passed, plus ASan/UBSan (124 suites), `make drift`,
  `fuzz-pv` and `fuzz-css`.
- The real window under weston was exercised (lobste.rs and es.wikipedia with
  scroll and `Ctrl+F`), including with the ASan binary.

One behavior fix came with the work: `backdrop-filter: none` (or a list without
`blur()`) now cancels the blur of an earlier rule. This reduced the author-CSS
drop count by 38.

## What is still monolithic

- `pv_build_live` is a single function of about 1,858 lines in
  `src/pv_live.c`. Cutting it is a real refactor, not a file split.
- `src/js_dom.c` is 2,439 lines, 1,450 of them the `document` shim held in one
  string.
- `site-justpaste` is non-deterministic in headless rendering.
- Measured CSS gaps: `grid-auto-rows` with a size, `font-variation-settings`
  (600 misses on YouTube), 3D (`perspective`, `transform-style`),
  `stroke-dash*`, `animation-play-state` and `round()`.
