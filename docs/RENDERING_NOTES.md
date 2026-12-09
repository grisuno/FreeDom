# Rendering notes: inline SVG styles, container units, replaced geometry

[Back to README](../README.md)

Smaller rendering changes that came with the recent feature work. The
contracts are [spec/svg_render.md](../spec/svg_render.md),
[spec/css_length.md](../spec/css_length.md) and
[spec/page_view.md](../spec/page_view.md).

## Inline SVG `<style>` (spec/svg_render.md section 4b)

`svg_render` used to drop `<style>` with its whole subtree. It now reads the
body as bounded, allocation-free simple rules and feeds each declaration to the
same presentation-property path as `style=""`:

- at most `SV_MAX_RULES` (128) rules;
- a selector must be one compound: an optional type or `*`, at most one class
  and at most one id. Comma lists are split. Anything with a combinator,
  pseudo-class or attribute test is skipped;
- every at-rule is skipped whole;
- a rule's declarations go through `sv_apply_prop`, exactly like `style=""`.

This adds no capability. The accepted SVG grammar has no way to name a
resource, so no `url()` can fetch, and the same paint grammar applies whether a
property came from an attribute, `style=""` or the sheet.

The serializer changed with it. `pv_svg_markup` (new
`src/pv_svg_markup.c`, replacing the old `serialize_subtree`) walks an inline
`<svg>` subtree and writes each descendant's author-CSS paint as attributes,
leaving `display:none` descendants out. It returns NULL past `SV_MAX_INPUT`,
past `PV_SVG_MARKUP_DEPTH` (256) or on OOM; the page then renders without that
graphic.

## Container query units

`cqw`, `cqh`, `cqi`, `cqb`, `cqmin` and `cqmax` (CSS Contain 3 section 6)
depend on the element, not only on the stylesheet, so they cannot be resolved
in the cascade without an element. They are handled like `var()`:

- `cl_cq_rewrite` (pure) rewrites every `<n>cq*` dimension in a declaration to
  `px`, given the container's content box and the small viewport as fallback.
  `cqi` is `cqw` and `cqb` is `cqh` in horizontal writing. It never touches
  string literals, the inside of `url(...)`, or an identifier that merely
  contains `cqw` (`a1cqw`, `--cqw`). It fails closed (the declaration is
  dropped) when the output does not fit.
- `cl_has_cq_units` detects such a declaration with the same scanner.
- The parser keeps the raw declaration text behind a `P_META_CQSRC` marker and
  gives it its no-container meaning (the viewport). The cascade re-resolves the
  marker always, per element, against the nearest query container: `cqw` from
  the nearest `inline-size` or `size` container with a known width, `cqh` from a
  `size` container (its height is often not measured yet, so the viewport is
  used). The real width arrives with geometry (`OP_GEOM`), only on trusted
  hosts, like container queries.

Real case: GitHub's product cards use `inline-size: calc(100cqw - 64px)` and
collapsed to 1 px before this.

## More boxes per page

`PV_MAX_BOXES` and `FC_MAX_BOXES` moved from 1024 to 4096 (they are coupled by
a static assertion). A normal page can exceed 1024 boxes, which was a render
bug, not a denial-of-service bound; a page built to exhaust memory still
stops.

## Replaced elements have geometry

No `<img>` or `<canvas>` had geometry in the window: `render_doc` did not copy
`node_id` to replaced blocks, so page JS could not measure them. It now does,
and `image_row_rect` is the single answer for where an image row's picture
lands (content box after margin, border, padding, placed by the parent's
`text-align`), shared by the painter and by the geometry published to page JS.
The canvas `clientWidth`/`clientHeight` and their events therefore work.

## `visibility:hidden` is laid out

A `visibility:hidden` box still takes part in layout, as CSS 2.1 section 11.2
says: it paints nothing and takes no clicks, but page JS measures it. GitHub's
carousel sizes itself from its hidden slides, so skipping them in the
out-of-flow sub-layout broke the visible slides.
