# spec: box engine (Hito 23b-8) — honor the box layout/decoration resolved by Hito 23b-7

> The CSS cascade (`[[css]]`, Hito 23b-7) already resolves ~40 layout/decoration
> values into `css_style` (`include/css.h:223-252`), but **nothing consumes them**:
> they never leave `css_style`. This hito threads the box-decoration subset
> through the render pipeline and paints it. It is delivered in steps so each is a
> green §3 cycle:
>
> - **Step A (DELIVERED):** thread the box-decoration values
>   `css_style → pv_run → IPC (tab.c) → rd_block`, plus a `block_id` that groups the
>   runs of one block-level box. No painting → default render byte-identical.
> - **Step B+C (DELIVERED):** in `gui/browser_ui.c` `layout_doc`, group consecutive
>   `rd_block`s sharing a `block_id` into a block box (`open_box`/`close_box`),
>   reserve its border+padding geometry, and record an `rc_box` rect; a new
>   `paint_box_decoration` draws box-shadow / background fill / the four borders /
>   outline behind the rows, on screen and in the PDF path. The existing hbox/
>   `bx_place` already insets content by the box padding, so the box engine only adds
>   the border. Verified visually (`--author-css --download-pdf`): three cards
>   (border+bg+padding, border+drop-shadow, border+outline) render correctly and the
>   non-author-CSS path stays byte-identical (boxes vanish).
>   **v1 limitations:** square corners (`border-radius` threaded, not yet rounded);
>   dashed/dotted collapse to solid; a box broken by an image/input/flex container;
>   no nested-box composition; `box-sizing` resolved but border-box width math not yet
>   subtracted from an explicit author `width`.
>
> - **Step D (DELIVERED):** nested box composition — boxes become a TREE (`parent_id`
>   + a box-definition list), so a child box composes inside its parent instead of
>   splitting it, and text-less wrapper boxes paint. See below.
>
> - **Stage 2 (DELIVERED):** `position` (relative / absolute / fixed) + `z-index`
>   stacking pass. The values were already resolved into `pv_box_def.position` /
>   `inset_*` / `z_index` (`include/page_view.h:193-195`); Stage 2 threads them
>   through the layout and paints out-of-flow boxes in the correct stacking order.
>   `position:sticky` rests in the flow and moves with the scroll: `spec/sticky.md`.
>   See below.
>
> Out of scope for this hito (own follow-ups): `%`/viewport units, corner-by-corner
> radius, multi-layer shadow, layout invalidation ("dirty flag"),
> The flex per-item sizing (grow/shrink/basis/
> order/direction) is closed by Stage 3a below; grid per-item (span N,
> `grid-template-rows`, `grid-auto-flow`) and flex-wrap/align-items remain
> resolved-but-unconsumed (Stage 3b).
>
> ## Stage 3a — flex per-item (grow/shrink/basis/order/direction) wired end-to-end
>
> The CSS cascade (Hito 23b-7) already resolves `flex-grow`/`-shrink`/`-basis`/
> `order`/`flex-direction` into `css_style` (`include/css.h:243-247`), and the pure
> solver `flex_layout` (`fx_flex_line`) already implements the full grow/shrink/
> freeze algorithm. `bt_node` already carries `grow`/`shrink`/`basis`/`min_main`
> slots (`include/box_tree.h:59`). **The gap was purely the wire:** the per-item
> values never left `css_style`, so the GUI's `layout_container` built every flex
> child with `grow=shrink=basis=0` — i.e. every flex page rendered as equal columns
> (it used `BX_DISPLAY_GRID` for flex containers, not `BX_DISPLAY_FLEX`). Stage 3a
> threads the per-item values through the pipeline and switches flex containers to
> the real `layout_flex` path.
>
> ### Fields threaded onto `pv_run` and `rd_block` (structure, always carried)
>
> Like `cont_id`/`cont_display`/`cont_gap`/`cont_justify`/`cont_cols` (the container
> params), the per-item flex values are **layout structure, not author styling**:
> they describe how the container distributes space, which is structure (it leaks
> nothing to the network and opens no socket). So they are carried **regardless of
> `caps.css`**, exactly like the existing `cont_*` fields. With author CSS off, the
> values are all at their no-op defaults (grow=0, shrink unset→CSS default 1, basis
> unset→auto, order=0, direction=0→row) and the layout is byte-identical to before.
>
> | Field | Type | Wire default | CSS default (when unset) | Meaning |
> | :-- | :-- | :-- | :-- | :-- |
> | `flex_grow` | int (x100) | `-1` (unset) | `0` (no grow) | grow factor × 100 (1.0 → 100) |
> | `flex_shrink` | int (x100) | `-1` (unset) | `1.0` (shrink) | shrink factor × 100 |
> | `flex_basis` | int (px) | `CSS_LEN_UNSET` | `auto` (use content size) | preferred main size |
> | `flex_order` | int (signed) | `CSS_LEN_UNSET` | `0` | paint/sort order (lower first) |
> | `flex_direction` | int (enum) | `0` (unset) | `row` (0 unset→row) | `css_flex_direction` |
>
> The values are read from the **block element's own resolved `css_style`** (the flex
> item = the nearest block ancestor of the text run), not from an ancestor chain —
> flex item properties are not inherited. `resolve_context` already computes
> `element_css_style(el, sheet)` for the block ancestor when `got_block` is set;
> Stage 3a reads the four flex fields + direction from that same `cs`.
>
> ### IPC (`tab.c`)
>
> `write_view`/`read_view` serialize the 5 new int32s **in the same order on both
> sides** (the desync gotcha), as one contiguous block right after `cont_cols`, via a
> new `pv_set_flex` setter on the receiving view.
>
> ### render_doc
>
> `rd_build` copies the 5 fields **always** (structure, like `cont_*`), so the GUI's
> `layout_container` can read them whether or not author CSS is enabled.
>
> ### GUI `layout_container` — the real flex path
>
> For a `BX_DISPLAY_FLEX` container:
> - `root.display = BX_DISPLAY_FLEX` (was `BX_DISPLAY_GRID` with `ncols = n`).
> - For each item `k`, set `kids[k].grow`/`shrink`/`basis` from the block's
>   `flex_grow`/`flex_shrink`/`flex_basis`, applying CSS defaults: grow `-1`→`0`,
>   shrink `-1`→`1.0`, basis `CSS_LEN_UNSET`→`0` (= auto → content size), basis
>   `CSS_LEN_AUTO`→`0`. `min_main` stays `0` (no `min-width`/`min-height` threaded
>   yet — a v1 limitation).
> - `flex-direction: column` (or `column-reverse`) falls back to `BX_DISPLAY_BLOCK`
>   (a vertical stack, each item full-width) — column flex is a block stack in v1;
>   grow/shrink on the **vertical** axis is not honored (the items take their
>   measured content height). `row-reverse` is honored by reversing the item order
>   before `fx_flex_line`.
> - The two-pass measure→pack approach is unchanged: pass 1 gets item widths from
>   the flex solver, pass 2 re-layouts with measured heights for the cross axis.
>
> ### Given-When-Then
>
> - **Given** `<div style="display:flex"><div style="flex-grow:1">A</div>
>   <div style="flex-grow:2">B</div></div>` with `--author-css`, **when** rendered,
>   **then** item B is twice as wide as item A (not equal columns).
> - **Given** the same page with author CSS **disabled**, **when** rendered, **then**
>   both items are equal width (defaults: grow 0 → no growth, basis auto → content)
>   and the layout is byte-identical to the pre-Stage-3a render.
> - **Given** `flex-direction:column` on a container, **when** rendered, **then**
>   the items stack vertically (block fallback), each at full content width.
> - **Given** `flex-shrink:0` on an item in an overflowing container, **when** laid
>   out, **then** that item does not shrink (keeps its basis).
> - **Given** a page with no flex CSS, **when** rendered, **then** all flex fields
>   are at their unset defaults → byte-identical to before.
>
> ### v1 limitations (Stage 3a)
>
> - **`min_main` = 0.** No `min-width`/`min-height` is threaded; items can shrink to
>   0 (the solver clamps at its `min` field, which defaults to 0).
> - **`flex-direction: column` = block stack.** No vertical grow/shrink (needs a
>   column-aware flex solver; the main axis would be height, which is measured, not
>   distributed, in the flat model).
> - **`align-items`/`align-self`/`align-content` not honored.** Cross-axis alignment
>   is start (top) for all items (the existing `layout_flex` behavior).
> - **`flex-wrap` not honored.** Single-line only (the existing `fx_flex_line`).
> - **Multi-run flex items.** A flex item with multiple text runs (`<div>a <b>b</b>
>   </div>`) is treated as multiple items by the flat `layout_container` (each
>   `rd_block` is one item). Only single-run items get correct per-item sizing.
> - **`order` resolved but not consumed.** The field is threaded for future use; the
>   GUI does not re-sort items by `order` yet (items stay in document order).
>
> ### Out of scope (Stage 3b)
>
> - `flex-wrap` / multi-line flex; `align-items`/`-self`/`-content` (cross axis).
> - Grid per-item: `grid-column`/`grid-row: span N`, `grid-template-rows`,
>   `row-gap` distinct from `column-gap`, `grid-auto-flow: column`.
> - `min-width`/`min-height` per-item clamps (`max-width` is in: see below).
> - `order` re-sorting.

### Hypothetical main size: `max-width` clamps the flex base size (2026-10-15)

Flexbox 1 §9.2.3: the *hypothetical main size* is the flex base size clamped by
the item's min/max main size. `bx_flex_max_clamp(outer_basis, mw_cap, border_box,
pad_bord_h, margin_h)` — pure, in `box_style` — caps an item's OUTER base at its
`max-width` converted to the same outer edge (content-box adds padding+border;
`border-box` already contains them; both add the horizontal margins). `mw_cap <= 0`
= no max-width ⇒ the base is returned untouched (byte-identical for every item
without one). Applied on BOTH item branches, the plain block and the item that is
itself a container: measured on Hugo Stack (andreagrandi.it), whose sidebar is a
`display:flex` column with `flex-shrink:0; max-width:25%` — its max-content base
(780 px) never shrank, and the post column was pushed off the canvas.

## Security posture (non-negotiable)

- **No network, no execution.** This is inert presentation data already resolved by
  the fuzzed `css` cascade; the box engine only measures geometry and paints. It
  opens no socket, reads no file, runs no script.
- **Author presentation, gated.** A border/box-shadow/padding can reshape content
  (e.g. a tiny `width` + huge padding), so the box-decoration values are gated
  behind `caps.css` in `render_doc`, exactly like author colors and the Hito 23b-3
  box model. `block_id` is **structure** (identity/grouping, leaks nothing) and is
  carried regardless of `caps.css`, like `cont_id`.
- **Fail closed / bounded.** Every value arrives already clamped by `css`
  (`CSS_LEN_MAX`, `CSS_BORDER_W_MAX`, enum ranges). `block_id` is `-1` when the run
  is not inside a box-carrying block. Geometry uses `box_tree`'s existing
  `BT_MAX_DEPTH`/`BT_MAX_CHILDREN` caps.

## Step A — fields threaded onto `pv_run` and `rd_block`

All are ints (the wire is int32, like every existing run field). Defaults are the
no-op sentinels so a page with no author box styling renders identically.

| Group | Fields | Unset sentinel |
| :-- | :-- | :-- |
| grouping | `block_id` | `-1` |
| box-sizing | `box_sizing` | `0` (unset → content-box) |
| padding (px) | `pad_t`, `pad_r`, `pad_b`, `pad_l` | `0` |
| border width (px) | `bord_tw`, `bord_rw`, `bord_bw`, `bord_lw` | `PV_LEN_UNSET` |
| border style | `bord_ts`, `bord_rs`, `bord_bs`, `bord_ls` | `0` (none) |
| border color | `bord_tc`, `bord_rc`, `bord_bc`, `bord_lc` | `-1` |
| border-radius (px) | `border_radius` | `PV_LEN_UNSET` |
| box-shadow | `bsh_dx`, `bsh_dy`, `bsh_blur`, `bsh_spread`, `bsh_color`, `bsh_inset` | `0/0/0/0/-1/-1` |
| outline | `outline_w`, `outline_style`, `outline_color` | `PV_LEN_UNSET / 0 / -1` |

### Given-When-Then

- **Given** a block element with `border:2px solid #f00; padding:10px; box-sizing:border-box`
  and author CSS enabled (`caps.css`), **when** the page is rendered, **then** every
  run inside that block carries the same `block_id`, `bord_*w = 2`, `bord_*s = solid`,
  `bord_*c = 0xff0000`, `pad_* = 10`, `box_sizing = border-box`.
- **Given** the same page with author CSS **disabled**, **when** rendered, **then**
  `rd_block` carries the box-decoration fields at their unset defaults (gated off),
  but `block_id` is still set (structure).
- **Given** a page with no author box styling, **when** rendered, **then** every run
  has `block_id = -1` and all box-decoration fields at unset → byte-identical output.
- **Given** runs of two sibling bordered blocks, **when** rendered, **then** the two
  blocks get distinct `block_id`s (document order), and runs of each share theirs.

### How they are produced (page_view)

`resolve_context` already finds the nearest block-level ancestor (`*block`) and,
with the `got_hbox` logic, the nearest block ancestor that declares a horizontal
box. Mirroring that: the nearest block ancestor whose resolved `css_style` declares
any box decoration (`css_has_boxdeco`) is the **box-carrying block**; its
`css_style` fills the box-decoration fields and its element gets a `block_id` from a
document-order registry (`container_id`, reused). A run with no box-carrying block
ancestor gets `block_id = -1` and unset decoration.

### IPC (tab.c)

`write_view`/`read_view` serialize the new ints **in the same order on both sides**
(the desync gotcha — `[[freedom-render-pipeline-ipc]]`), inserted as one contiguous
block right after the existing `box_*` fields, reconstructed via a new
`pv_set_boxdeco`/`pv_set_box_border` setter pair on the just-appended run.

### render_doc

`rd_build` copies `block_id` **and** the box-decoration fields **only with `caps.css`**.
Unlike `cont_id` (flex/grid is page structure, always applied), `block_id` exists
*only* to group runs for painting the author box decoration, which is presentation;
with author styling off there is no box to draw, so the runs are not grouped and the
layout is byte-identical to before. (The event dispatcher's node identity, Stage 4,
is a separate always-available field.)

## Step B — geometry (`bt_node` + `bt_layout`)

`gui/browser_ui.c` `layout_doc` groups consecutive `rd_block`s sharing a `block_id`
into a block box, builds a `bt_node` (`[[box_tree]]`) carrying the block's
margins/padding/border as `bx_edges`, sets the leaf `content_h` from the measured
text height, calls `bt_layout(root, content_w)` for the border-box rect, and places
the existing `rc_row`s inside the box's content rect (origin shifted by
border+padding). Blocks with `block_id = -1` keep today's flat vertical flow
(default byte-identical). `box-sizing` selects whether the author `width` is the
content box or the border box.

## Step C — paint

A new `paint_box_decoration(cr, rect, b)` draws, in order: box-shadow (offset rect,
blurred via a soft stroke, spread, color; `inset` clips inward), the background fill
within the border, the 4 borders (per-side width/style/color; `solid`/`dashed`/
`dotted`/`double`; uniform `border-radius` via `cairo_arc` corners), and the
outline (outside the border box). Reuses the Cairo surface the painter already owns.

## Step D (DELIVERED) — nested box composition: a box-definition TREE

> **Why D.** Steps B/C grouped a *maximal run of consecutive `rd_block`s sharing a
> `block_id`* into one box. That is a flat 1:1 model: a parent box whose runs are
> interrupted by a child box is **split into two boxes** (the child renders as a
> sibling, not nested). Modern pages are 1:N (a wrapper with many children) and N
> levels deep (`<section><div class="card"><div class="card-body">…`), so this fails
> visually — confirmed: an `.outer{border;bg;padding}` wrapping
> `<p>…</p><div class="inner">…</div><p>…</p>` paints two outer boxes with the inner
> as a sibling. Step D makes boxes a **tree**: every box knows its `parent_id`, and a
> child box composes *inside* its parent's content rect.
>
> Two structural problems Step B/C could not solve and D does:
> 1. **Identity is a tree, not a flat id.** A run's box must know its ancestor boxes
>    so the painter can open them outer→inner and keep the parent open across the
>    child. → `parent_id`.
> 2. **A text-less wrapper carries no run.** `<div class="card"><div class="body">
>    <p>…` has the card's decoration on *no* run (only `.body`'s runs exist, and they
>    carry `.body`'s decoration). Duplicating one box's decoration on each of its runs
>    (Step A) cannot represent a box that owns no direct text. → decoration moves off
>    runs onto a **box-definition list** that has an entry for *every* box, text-less
>    wrappers included.

### Data model — `pv_box_def` / `rd_box_def` (the box tree)

The box decoration is **moved off `pv_run`/`rd_block`** (extinguishing the per-run
duplication of Step A) into a parallel, document-order list of box definitions:

| Field | Meaning |
| :-- | :-- |
| `parent_id` | block_id of the nearest box-carrying block *ancestor*, or `-1` (root box) |
| the 27 decoration fields | `box_sizing`, `pad_*`, `bord_*{w,s,c}`, `border_radius`, `bsh_*`, `outline_*` — same set, same sentinels as Step A |

`pv_view` gains `pv_box_def *boxes; size_t nbox` (bounded by `PV_MAX_CONTAINERS`,
the same cap as `block_id`s). `rd_doc` gains `rd_box_def *boxes; size_t nbox`. A box's
`block_id` **is its index** in this list. `pv_run`/`rd_block` keep only `block_id`
(which box a run belongs to). So a run "knows its parent" via
`boxes[run.block_id].parent_id` — the tree lives in one place, not copied per run.

### How produced (page_view)

`resolve_context` walks a run's ancestors child→parent. The first box-carrying block
(`css_has_boxdeco`) is the run's `block_id` (registered in `block_reg`, decoration
recorded into `boxes[id]`). Walking on, **each** further box-carrying ancestor is
also registered/recorded, and the parent link is stamped: the previously seen (more
inner) box's `parent_id` is set to the current (outer) box's id. Idempotent — every
run that passes through the same ancestors records the same defs and links. Result:
`boxes[]` has an entry for every box-carrying block (text-bearing or not), each with
its decoration and `parent_id`; the outermost box has `parent_id = -1`.

### IPC (tab.c)

After the run array, `write_view`/`read_view` serialize `[nbox]` then each box def's
fields **in the same order on both sides** (the desync gotcha,
`[[freedom-render-pipeline-ipc]]`), via a `pv_add_box_def` builder on the receiving
view. `block_id` stays on each run (unchanged).

### render_doc

`rd_build` copies the box-def list into `rd_doc.boxes` **only with `caps.css`** (the
whole list is author presentation; with author styling off the list is empty and the
runs are not grouped → byte-identical to before, exactly as Step A gated `block_id`).
`block_id` on `rd_block` stays gated by `caps.css` for the same reason.

### Painter (gui/browser_ui.c `layout_doc`) — open-box STACK reconciliation

Replaces the single `cur_box_id` with a bounded stack (`RC_BOX_STACK_MAX`, 64; past it the innermost are left out) of
open boxes. For each run it computes the run's box **path** root→`block_id` from the
box-def `parent_id` chain (bounded), then reconciles: pop (close, innermost first)
any open box not on the path; push (open, outermost first) any path box not yet open,
using its `rd_box_def` decoration. A child box is placed inside its parent's **content
rect** (`bx_place` against the parent's inner width/left), so it nests instead of
splitting the parent. Boxes are recorded and painted in **open (tree/document) order**
— the parent's decoration paints before the child's, i.e. the implicit z-order of the
tree is respected (Gap "Z-Index y Composición", implicit case — see below). At
top level (empty stack) the geometry is the Step B/C single-level placement → **single
boxes and the default path stay byte-identical**.

### Given-When-Then (Step D)

- **Given** `.outer{border;bg;padding}` containing `<p>a</p><div class="inner">
  {border}<p>b</p></div><p>c</p>` with `caps.css`, **when** rendered, **then** one
  outer box encloses all three paragraphs and the inner box nests inside it (not three
  boxes); `boxes[inner].parent_id == outer`, `boxes[outer].parent_id == -1`.
- **Given** a text-less wrapper `.card{border}` whose only child is `.body{padding}`
  with text, **when** rendered, **then** `boxes[]` has an entry for *both* `.card` and
  `.body` (the card's border paints although the card owns no run), and
  `boxes[body].parent_id == card`.
- **Given** author CSS **disabled**, **when** rendered, **then** `rd_doc.boxes` is
  empty and every `block_id == -1` → byte-identical to the no-box render.
- **Given** a page with no author box styling, **when** rendered, **then** `boxes`
  is empty → byte-identical.

### v1 limitations (Step D)

Carried from Step B/C plus: a box's own list-indent is not applied to the box rect
(boxes are assumed block-level, indent 0); a flex/grid container still ends all open
boxes (a box broken by a flex container is not composed); nesting depth capped at
`RC_BOX_STACK_MAX`; `box-sizing` border-box width math still not subtracted.

## Stage 2 — `position` (relative / absolute / fixed) + `z-index` stacking

> **Why now.** Modern sites use `position:absolute` for **navigation structure**
> (sticky-look headers, dropdowns, cookie banners, modals, fixed navbars). The CSS
> cascade already resolves every value (`css_style.position` / `inset_*` / `z_index`,
> `include/css.h:223-225`) and `pv_box_def` already carries it
> (`include/page_view.h:193-195`); the dom_debug dump already shows it
> (`src/dom_debug.c:118-185`). The gap is purely a render-pipeline one: the values
> never leave `pv_box_def`, so a `<div style="position:fixed;top:0;z-index:100">`
> paints at the same static rect as `<div>`. Stage 2 closes the gap: a box out of
> flow is removed from the in-flow layout, placed against its containing block, and
> painted in the correct stacking order.

### Position values (mirror of `css_position`; 0 = static/unset)

| Constant | Value | Meaning |
| :-- | :-- | :-- |
| `BT_POS_STATIC` | 0 | In-flow; no offset. The default (also for unset). |
| `BT_POS_RELATIVE` | 2 | In-flow; offset by insets. Siblings unaffected. |
| `BT_POS_ABSOLUTE` | 3 | Out-of-flow; placed against nearest positioned ancestor. |
| `BT_POS_FIXED` | 4 | Out-of-flow; placed against the viewport. |
| `BT_POS_STICKY` | 5 | In-flow; scrolling moves it (`spec/sticky.md`). |

The `1` gap is intentional: `css_position` reserves `CSS_POS_STATIC = 1` for the
explicit in-flow keyword; both 0 and 1 are "static" for layout purposes (the
pv_box_def comment already says "0 unset/static"). This keeps the wire format a
direct copy of `css_position` and avoids an extra translation layer.

### Inset sentinels

`pv_box_def.inset_{top,right,bottom,left}` use the CSS sentinels:

| Sentinel | Meaning | Stage 2 handling |
| :-- | :-- | :-- |
| `CSS_LEN_UNSET` (0) | Not declared | Static position (Stage 2b); legacy fallback: the containing block's edge (left=cb.x, top=cb.y) |
| `CSS_LEN_AUTO` (-2147483647) | `auto` | Static position (Stage 2b), same as unset |
| signed px | Pixels | Used as-is |

Only `top` and `left` insets are honored in v1. `right`/`bottom` are read but
ignored (a v1 limitation; documented below) — a positioned box without `top` is
anchored at the containing block's top edge, which is the common case.

### Data model — one new pure struct + one new function

No changes to `bt_node` (the layout tree stays in-flow only). A new struct carries
the out-of-flow result:

```c
/* One positioned box in the final paint order. The GUI paints
 * rc_layout.rows (in-flow) first, then these in the returned order. */
typedef struct bt_positioned {
    size_t  box_index;   /* index into pv_box_def (== block_id) */
    int     z_index;     /* signed, or 0 if unset; CSS_LEN_UNSET -> 0 */
    size_t  doc_order;   /* depth-first pre-order index, for stable tiebreak */
    double  x, y, w, h;  /* final content-box rect, viewport-relative */
} bt_positioned;
```

A new pure function resolves all positioning in one pass:

```c
bt_status bt_resolve_positioning(
    const pv_box_def   *boxes,        /* box tree (parent_id chain) */
    size_t              nbox,
    const double       *box_x,        /* in-flow geometry, indexed by box_index, or NULL */
    const double       *box_y,
    const double       *box_w,
    const double       *box_h,
    double              viewport_w,   /* initial containing block (= content area) */
    double              viewport_h,
    bt_positioned      *out,          /* caller-owned; sorted by (z_index, doc_order) */
    size_t              out_cap,
    size_t             *out_count     /* number of positioned boxes found */
);
```

Semantics:

1. **Walk the box tree** (via `parent_id` chain) depth-first, assigning `doc_order`
   in pre-order. Idempotent — each box gets one `doc_order` regardless of how many
   runs reference it.
2. **For each box with `position != BT_POS_STATIC` (i.e. relative/absolute/fixed/
   sticky):**
   - **`STICKY`:** keep the in-flow geometry (`spec/sticky.md`).
   - **`RELATIVE`:** keep the in-flow geometry
     (`box_x[i]`, `box_y[i]`, `box_w[i]`, `box_h[i]`) and offset by
     `(inset_left, inset_top)`. If an inset is `CSS_LEN_UNSET`/`CSS_LEN_AUTO`, the
     offset on that axis is 0.
   - **`ABSOLUTE`:** walk the `parent_id` chain to find the nearest ancestor with
     `position != BT_POS_STATIC`. If found, the containing block is the ancestor's
     `(box_x[a], box_y[a], box_w[a], box_h[a])`. If not, fall back to the viewport
     `(0, 0, viewport_w, viewport_h)`. The box's `(x, y)` = containing-block origin
     + `(inset_left, inset_top)`; `(w, h)` come from the in-flow geometry (the box
     does not collapse — its measured content height stands).
   - **`FIXED`:** containing block = the viewport. Same offset rules.
3. **Sort `out[]` by `(z_index ASC, doc_order ASC)`.** Negative z-index boxes sort
   first (they paint behind in-flow content); the caller's painter uses this order
   to split paint into two passes (see GUI below).
4. `out_count` is the number of positioned boxes found (may exceed `out_cap`; the
   caller can detect truncation by comparing `out_count` to a prior measure pass,
   or by re-calling with a larger cap).

### Status codes

| Code | When |
| :-- | :-- |
| `BT_OK` | Success. `out_count` set; `out[]` filled up to `out_cap` (truncation reported). |
| `BT_ERR_NULL_ARG` | `boxes` is NULL and `nbox > 0`, or `out_count` is NULL. `box_x/y/w/h` may be NULL for boxes without an in-flow rect — `bt_resolve_positioning` then treats those boxes as zero-size at `(0, 0)`. |
| `BT_ERR_RANGE` | `nbox` > `BT_MAX_POSITIONED` (caller-side cap; the function fails closed rather than overflowing). |

### Security posture (carries from Step D)

- **No network, no execution.** Pure geometry on already-resolved, already-fuzzed
  `pv_box_def` values. The values arrive already clamped by `css`
  (`CSS_LEN_MAX`, `CSS_ZINDEX_MAX = 1<<20`, enum ranges), so the solver never
  trusts an author value.
- **Author presentation, gated.** `position`/`z-index` reshape content (a fixed
  navbar covers the viewport; a modal covers the page). Stage 2's wire values are
  author presentation → `render_doc` copies them ONLY with `caps.css`, like the
  box decoration subset. The default render path (caps off) stays byte-identical
  to Step D — no `position` field ever appears on a run or box, and the
  positioning pass is a no-op.
- **Containment.** A positioned box cannot escape the layout: `position:fixed`
  is bounded by the viewport; `position:absolute` is bounded by the nearest
  positioned ancestor (the box tree has bounded depth `BT_MAX_DEPTH`); the
  containing block is always derived from the caller's geometry, never from
  user-controlled input. `z_index` is clamped to `CSS_ZINDEX_MAX` upstream.
- **Fail closed.** Out-of-cap / out-of-range / NULL inputs return an error
  status; the caller skips the positioning pass for that frame rather than
  painting garbage.

### GUI integration (`gui/browser_ui.c`)

The `rc_layout` struct gains a positioned section (sized by `BT_MAX_POSITIONED`):

```c
bt_positioned positioned[BT_MAX_POSITIONED];
size_t        npositioned;
```

**`layout_doc` (in-flow pass, as today, plus one addition):**

1. Walk `rd_doc` blocks in document order.
2. For a block with `block_id >= 0` and `pv_box_def[block_id].position ==
   BT_POS_RELATIVE`, offset the open box's `(x, y)` by `(inset_left,
   inset_top)` in `open_box`/`reconcile_boxes`. Sibling rows are unaffected
   (the box's own content moves).
3. For a block with `position == BT_POS_ABSOLUTE` or `BT_POS_FIXED`:
   **skip the in-flow placement entirely** (no row, no box, no margin; the
   `prev_bottom`/`pending_gap` are not touched). Record the block for the
   out-of-flow pass.
4. For everything else, today's flat flow (Step D) is unchanged.

**`position_doc` (new, runs after `layout_doc`):**

1. Build a parallel `pv_box_def`-indexed geometry array from the in-flow pass
   (each block's final `(x, y, w, h)` if it was placed; zero otherwise).
2. Call `bt_resolve_positioning(boxes, nbox, gx, gy, gw, gh, content_w, content_h,
   L->positioned, BT_MAX_POSITIONED, &L->npositioned)`.
3. On `BT_OK`, `L->positioned` is sorted by stacking order.

**`paint_content_row` / `paint_doc` (the painter):**

1. Paint in-flow boxes (`paint_box_decoration` + `paint_content_row` per `rc_row`,
   in document order) — byte-identical to today.
2. Walk `L->positioned` from index 0 to `npositioned`. For each:
   - If `z_index < 0`: paint now (behind in-flow; but since in-flow already
     painted, this is a v1 limitation — see below). **v1:** skip negative z-index
     boxes (they would have to paint before in-flow, requiring a two-pass
     painter that doesn't exist yet).
   - If `z_index >= 0` or unset: paint the box decoration + its block's runs at
     the resolved `(x, y, w, h)`. A positioned box is a mini `rc_layout`: one
     text run painted at the box's content origin, decoration drawn around it.
3. For the **headless** export paths (`ui_render_pdf`, `ui_render_png`): the
   same `layout_doc` + `position_doc` + paint sequence runs; the only
   difference is the surface.

### IPC + page_view plumbing

The values are **already** in `pv_box_def` (`include/page_view.h:193-195`); they
were resolved by `css` (Hito 23b-7) and carried by `page_view` into the box
tree. The IPC `tab.c` `write_view`/`read_view` serialises `pv_box_def` in full
**today** (the Step D wire format includes the whole struct). So:

- **No new `pv_box_def` fields.** The `position`/`inset_*`/`z_index` fields are
  already there; the writer/reader already round-trip them.
- **No new `rd_block` / `rd_box_def` fields.** `render_doc` already copies the
  box-def list to `rd_doc.boxes` (`src/render_doc.c`); the new fields ride
  along. The whole list is gated by `caps.css` — unchanged.
- **`dom_debug` already prints them** (`src/dom_debug.c:118-185`: `pos=...`,
  `inset(t/r/b/l)`, `z=N`). After Stage 2 the values finally **affect pixels**.

This is the cheap property of the closed Hito 23b-7 + Step D: the wire was
already complete, so Stage 2 only adds the **consumer** (the pure solver + the
GUI's stacking pass). No desync risk on `tab.c` (nothing new on the wire).

### Given-When-Then

- **Given** a `position:relative` box with `top:10px;left:20px`, **when** laid
  out, **then** the box's content rect is offset by `(20, 10)` from its
  in-flow position; siblings are unaffected; `dom_debug` reports
  `pos=relative inset(t=10 l=20)`.
- **Given** a `position:absolute` box with `top:0;left:0` inside a
  `position:relative` wrapper, **when** laid out, **then** the absolute box
  sits at the wrapper's `(0, 0)`; outside any positioned ancestor, it sits at
  the viewport's `(0, 0)`.
- **Given** a `position:fixed` box with `top:0;right:0`, **when** laid out,
  **then** the box is anchored to the viewport's top-right (v1: only `top` is
  honored, so the box sits at the viewport's top; `right` is read but ignored).
- **Given** three positioned boxes with `z-index:1`, `z-index:10`, `z-index:-1`
  in document order, **when** the stacking pass runs, **then** the sorted order
  is `[z=-1, z=1, z=10]`; the painter paints the `z=-1` skip in v1, then
  `z=1` and `z=10` in that order on top of the in-flow content.
- **Given** `position:sticky`, **when** laid out, **then** it keeps its in-flow
  place; `spec/sticky.md` says how scrolling moves it.
- **Given** author CSS **disabled** (`caps.css` off), **when** rendered, **then**
  the `rd_doc.boxes` list is empty, the in-flow layout runs unchanged, and
  `npositioned == 0` → byte-identical to the no-position render.
- **Given** a `position:absolute` box whose ancestor chain has no positioned
  node, **when** laid out, **then** the containing block falls back to the
  viewport; the box is bounded by `content_w` × `content_h`.
- **Given** a `nbox > BT_MAX_POSITIONED` page, **when** resolved, **then** the
  function returns `BT_ERR_RANGE`; the GUI skips the positioning pass for that
  frame and the in-flow layout is still painted (fail-closed: no garbage).

### v1 limitations (Stage 2)

Carried from the previous steps plus the new positioning scope:

- **`right`/`bottom` insets read but ignored.** Only `top` and `left` are
  honored. A box without `top` anchors at the containing block's top; without
  `left`, at its left. Adding `right`/`bottom` is a future extension (no
  algorithm blocker; just the containing-block math).
- **`CSS_LEN_AUTO` for insets treated as `CSS_LEN_UNSET`.** No inset solver; the
  box uses its measured content size (see "Out-of-flow width" below).
- **Negative `z-index` skipped.** They would need to paint **before** in-flow,
  requiring a two-pass painter. The `z_index` value is read and sorted; the
  GUI skips `z_index < 0` entries for now and logs nothing (silent fail-closed;
  a hostile doc can't use this to hide content because the default is to NOT
  skip — only negative-z is the missing case).
- **Containing block = padding box** of the nearest positioned ancestor (CSS 2.1
  10.1): `bt_containing_block` takes the borders off the ancestor's border box.
- **No percentage or viewport units** for insets (`top: 50%` is ignored and
  treated as `top: 0`). The cascade already drops `%`/vw for box-model lengths
  (Hito 23b-3); the same fail-closed carries.
- **Positioned image / input blocks** (rare but possible) paint their text
  placeholder at the resolved rect; the image decode path is unchanged.

### Out-of-flow width: shrink-to-fit + the missing containing block (2026-07-27)

Two defects that only showed up together, found by rendering the same page in
Firefox 140 ESR headless and in `--download-png`:

- **`width: auto` on an out-of-flow box SHRINK-WRAPS to its content**
  (CSS 2.2 §10.3.7); it does not fill its containing block. `position_doc` used to
  fall back to the full page content width, so every absolutely positioned badge,
  label, tooltip or overlay became a full-width bar — and, because a `right`-anchored
  box is placed at `cb_right − width`, a right-anchored badge landed far off the
  **left** edge of the page (verified: x = −954 for a 90px label). The width now
  comes from measuring the box's own blocks through the real text-flow
  (`measure_item_content_w`, the same code that lays them out, so the measurement
  cannot drift), plus its padding and border, clamped to the content width. An author
  `width` still wins; images use their display size, inputs their control width.
- **A wrapper holding only out-of-flow children generates its own box.** See
  `spec/page_view.md` §4 "hoja out-of-flow": such a wrapper registered no box at all,
  so it painted nothing, reserved no height, and left its children resolving insets
  against a degenerate 0×0 containing block.

`right`/`bottom` insets are honored (box_tree R8), so with both fixes a
`position:relative` panel with `top/left` and `right/bottom` badges matches Firefox.
Regression lock: `test_download_png_absolute_shrinks_and_anchors_right` (scans the
export for the badge and asserts it is narrow and right-anchored, and that the
wrapper's background painted).

**Still v1:** a box with BOTH `left` and `right` set and `width:auto` shrink-wraps
instead of stretching between the two insets — the stretch needs the containing-block
width, which only `bt_resolve_positioning` knows (it already computes `cb_w`, today
unused). Full-bleed overlays (`left:0;right:0`) are the case this leaves short.

### Stage 2b — static position + visibility gate (2026-07-30)

Found by the same Firefox-parity diff (`examples/` micro-tests + a saved Wikipedia
article): an out-of-flow box whose insets are all `auto` was anchored at the
containing block's **origin** instead of its **static position** (CSS 2.2
§10.3.7/§10.6.4: "with `top:auto`, the used value is the position the box would have
had in the flow"), and the positioned paint pass ignored `visibility:hidden`
entirely. Real-world symptom: Wikipedia's Vector menus
(`position:absolute; visibility:hidden; height:0` dropdowns) painted stacked at the
top of the page, pushing the article thousands of px down.

Two rules close the gap:

1. **Static position for auto insets.** `bt_resolve_positioning_ex` is
   `bt_resolve_positioning` plus two extra caller-provided arrays,
   `static_x[]`/`static_y[]` (indexed by box_index; either may be NULL). The GUI's
   `layout_doc` records, at the moment it skips an out-of-flow block, the pen
   position where that block *would* have started in flow (current inner-left,
   current line top incl. the pending gap). In the solver, for an
   ABSOLUTE/FIXED box:
   - `left` unset/auto → `x = static_x[i]` when the array is provided, else the
     legacy containing-block edge. An explicit `left` still wins; `right` with
     auto `left` still anchors right (R4/R8 unchanged).
   - `top` unset/auto → `y = static_y[i]` same rule. An explicit `top` wins;
     `bottom` with auto `top` still anchors bottom.
   The legacy entry point `bt_resolve_positioning` delegates with NULL arrays
   (byte-identical behaviour for callers that cannot know a static position).
3. **Placed-ancestor fallback.** `bt_resolve_positioning_ex` takes a `placed[]`
   bitmap (indexed by box_index; NULL keeps legacy behaviour). An ABSOLUTE box whose
   containing block was never placed in flow — an undecorated `position:relative`
   wrapper whose only child is a blocked image, so nothing opened its box — would
   resolve its offsets against a zero rect and land off-page. The lookup now climbs
   from the containing block to the nearest **placed** ancestor on the chain; with
   none placed it falls back to the viewport. The ancestor is the flow's best
   approximation of the true containing block (same position neighbourhood),
   strictly better than zeros.
4. **Visibility gate.** `bt_box_hidden(boxes, nbox, bid)` (pure) walks the
   `parent_id` chain from `bid` and returns 1 when the nearest explicit
   `visibility` on the chain is HIDDEN or COLLAPSE (the property inherits, CSS 2.1
   §11.2: a `visible` box shows inside a hidden one, in flow too), bounded to `nbox` steps
   so a hostile cycle terminates, fail-closed to 1 (hidden) on NULL/range/cycle.
   The positioned painter (`paint_positioned_one`) skips a box whose chain is
   hidden: out-of-flow reserves no in-flow space anyway, so nothing is reserved
   and nothing paints.

**Given** an `<div style="position:absolute;visibility:hidden">x</div>` between two
paragraphs, **when** the page is laid out and painted, **then** the positioned pass
resolves the box's rect but paints nothing for it, and the paragraphs flow as if it
were not there.

**Given** `<p>a</p><div style="position:absolute">B</div><p>c</p>` (no insets),
**when** positioning resolves, **then** B's top-left is the pen position right after
`a` (its hypothetical in-flow spot), not the page/viewport origin — matching Firefox.

**Given** the same box with `top:5px;left:10px`, **when** positioning resolves,
**then** the explicit insets win over the recorded static position (regression: the
Stage-2 behaviour is unchanged).

Security posture: unchanged — pure geometry on already-clamped values; the static
arrays come from the trusted layout pass, never from author input; the hidden walk
is cycle-bounded and fail-closed. `visibility` remains author presentation gated by
`caps.css` upstream (no boxes without author CSS).

### Stage 2d — the out-of-flow SUBTREE leaves the flow (2026-07-30)

Found by the Firefox-parity diff on a live Wikipedia article: the Stage-2 skip in
`layout_doc` only fired when the block's **own** box (`b->block_id`) was
ABSOLUTE/FIXED. A block living in a **child box** of an absolute box (the `<li>`
items of a Vector dropdown, each with its own static box under the
`position:absolute` menu container) was laid out **in flow**, reserving hundreds of
px of blank space before the article; worse, `reconcile_boxes` opened the absolute
ancestor as a normal in-flow box (giving it an `rc_box`), which then made
`position_doc` treat it as in-flow and drop it from the positioned list. A flex/grid
container inside an absolute subtree hit the container branch *before* the Stage-2
check and laid out in flow too (Wikipedia's language menu). CSS 2.2 §9.6: an
absolutely positioned element establishes a new block formatting context — **its
whole subtree is out of flow**, not just its root.

Two pure classification helpers in `box_tree` close the gap:

- `int bt_oof_anchor(const pv_box_def *boxes, size_t nbox, int bid)` — walks
  self→parent and returns the index of the **nearest** box on the chain whose
  `position` is ABSOLUTE or FIXED, or -1 when the chain is static/relative all the
  way up. This is the box a block's content belongs to for out-of-flow
  **measurement and painting** (a nested absolute box owns its own content, so the
  nearest anchor wins over an outer one).
- `int bt_oof_root(const pv_box_def *boxes, size_t nbox, int bid)` — same walk,
  returns the **outermost** ABSOLUTE/FIXED box on the chain, or -1. This is the box
  whose **static position** the flow records when it skips the subtree (the
  outermost box is the one that left the normal flow at this pen position).

Both are pure, cycle-bounded to `nbox` steps, and **fail-open** (-1: treat as
in-flow) on NULL/out-of-range/cycle — a misclassified hostile chain renders
somewhere visible rather than vanishing (fail-visible, same posture as the rest of
the painter).

Consumers (`gui/browser_ui.c`):

1. `layout_doc` computes `bt_oof_anchor` for every boxed block **before** the
   flex/grid container branch; a block inside an out-of-flow subtree records the
   static position of its `bt_oof_root` (first fragment wins, as before) and is
   skipped from flow — container or not.
2. `position_doc`'s measurement pass sizes an out-of-flow box from **all** blocks
   whose `bt_oof_anchor` is that box (the subtree run), not just blocks whose
   `block_id` equals the box: width = the widest measured block run (author width
   cap still wins), height = the sum of the stacked line heights of those blocks.
3. `paint_positioned_one` paints every block whose `bt_oof_anchor` is the box,
   stacked vertically inside the box's content origin (one line per block, the same
   v1 approximation as before), instead of only the first block whose `block_id`
   matches exactly.

**Given** a checkbox-hack dropdown (`position:absolute; visibility:hidden` content
holding a 12-item list, each item its own static box), **when** the page is laid out,
**then** no in-flow row is reserved for any of the 12 items (the article starts right
under the dropdown button) and nothing paints for the hidden subtree.

**Given** the same dropdown with `visibility:visible`, **when** painted, **then** the
12 items paint stacked inside the absolutely positioned box at its resolved rect,
overlapping the article like Firefox — not woven into the flow.

**Given** a flex container inside a `position:absolute` box, **when** laid out,
**then** the container branch never runs for it in flow (the subtree is skipped
first).

**Given** a page whose absolute boxes only ever carry their own blocks (no child
boxes), **when** laid out and painted, **then** the result is identical to Stage 2b
(the nearest/outermost anchor of those blocks is the box itself).

v1 limits (recorded, not hidden): a nested absolute box with all-auto insets inside
another absolute box gets a zero static position (its hypothetical spot inside the
outer box's content is not tracked); boxless continuation runs (`block_id < 0`)
inside an out-of-flow subtree still flow (no chain to classify); the stacked
one-line-per-block paint approximation stays.

### Stage 2e — "leaves flow" needs an anchor, and undecorated absolute wrappers (2026-09-06)

Two gaps found on the jkanime card grid (a four-column `row-cols-*` grid rendering
one card per line). Both are the CSS 2.1 §9.7 rule — an absolutely positioned subtree
is out of flow — applied to the two carriers that can express it, not just the box
chain:

1. **The maximal-run scan trusted a single run's `cont_box_id` stamp.** The stamp
   answers for the run's **innermost** container, so when a container's items sit
   inside nested elements the stamp is an **item** box, and `container_box_of`
   returned that item box as the whole container's containing block: a `.row` of
   `25%` cards was given the first card's 200px as its block, so nothing could fit
   beside it. `container_box_of` now only keeps the per-run stamp for synthesised
   tables (which stamp none); an author flex/grid container resolves its containing
   block from the loop over item root boxes' common parent (the container's own box
   or nearest ancestor wrapper), falling back to `-1` when items disagree.

2. **An out-of-flow block was skipped from a flex/grid run only when it had no
   `cont_id`.** The GUI now classifies a block as *leaving the flow* only when it is
   out-of-flow **and** Stage 2 can anchor it (`block_leaves_flow`: the IPC
   `oof_subtree` flag or the box chain, **plus** a `bt_oof_root >= 0`). That one
   predicate is used at every skip site — the maximal-run scan, the per-item
   segment scan, and the band grouping — so an absolute badge inside one card stops
   the whole grid from splitting into one line per card, and a float-column segment
   no longer ends at the first skipped badge. Anchorless out-of-flow blocks (only
   reachable when the box budget is exhausted) stay in flow: positioned nowhere is
   worse than positioned in flow, so the predicate is **fail-open**, never vanishing
   content.

**Given** a `display:flex;flex-wrap:wrap` row whose items each hold an
`position:absolute` badge (and no decorated box carries the badge), **when** laid
out, **then** the items share one line (four across) and the badges are still
positioned out of flow — not woven into the row as full-width text.

**Given** the same row holding a nested `display:flex` container per item, **when**
`container_box_of` resolves the row's containing block, **then** it is the row's own
(or nearest ancestor) box, never one item's box, so 25%-wide items fit four across.

Security posture: unchanged — the predicate is a pure function of already-clamped
box ids; `block_leaves_flow` fails open (content stays visible) exactly like the
box-chain classifiers it centralises.

### Nested column max-content: max, not sum (2026-09-19)

Found by the Firefox-parity diff on `tests/parity/pages/jkanime-tile.html`
(score 9.02): a one-item flex row holding a card (`display:flex` column) with a
blocked thumbnail, a title and a badge rendered full-width (998 px) where
Firefox renders 660 px. Measured with `FREEDOM_MEASURE_DEBUG` (scratch
instrumentation, never shipped): the card-body's three items measure 316.2 +
636.6 + 61.9 px and `nested_cont_basis` returned their SUM, 1014.8, capped to
the row — while Firefox takes the MAX (636.6 + padding + border ≈ 660, the
remaining delta is font metrics).

- **CSS Sizing 3 §5.1–§5.2: the max-content size of a column container is the
  LARGEST max-content contribution among its items**, not their sum. The sum is
  the row-direction rule (items sit side by side); in a column they stack, so
  the widest one sets the width. `nested_cont_basis` summed unconditionally,
  which is correct only for `flex-direction:row` (and grids, whose tracks add).
- The container's own `direction` (`pv_cont_def.direction`, `css_flex_direction`)
  already crosses the IPC, so the measure site reads it: `COLUMN`/
  `COLUMN_REVERSE` take the max and skip the column-gap term (a gap between
  stacked rows adds no width); every other direction keeps the historical sum.
  Row containers, grids and the single-item fast path are byte-identical.
- The recursion is fixed at the same single site: a doubly-nested column
  (card > card-body) maxes at each level through the same function.

**Given** a flex row whose item is a `flex-direction:column` container with
items of max-content widths 316/636/62 px, **when** the row measures the item's
flex base size, **then** the basis is ≈ 636 + the item's own padding/border
(the max), never the ≈ 1015 sum. **Given** the same shape with
`flex-direction:row`, **when** measured, **then** the basis is still the sum
plus gaps (unchanged behaviour).

Security posture: unchanged — pure width arithmetic over already-measured,
already-clamped inputs; fail-open cap (`> content_w → content_w`) untouched.

Regression lock: `test_dump_layout_nested_column_takes_max` (card ≈ title
width, not row width) plus the `jkanime-tile` parity probe as the real-page
guard.

### Stage 2f — the out-of-flow subtree is laid out by the real engine (tanda 40)

Measured on the allow.conf sites (exploit.in, github.com, youtube.com): every
`position:absolute|fixed` subtree was painted by an approximation inside
`paint_positioned_one` — one theme-coloured text line per block, the theme font,
no nested boxes, no flex/grid, no author colour or size. An overlay
(`position:fixed; inset:0; display:flex; justify-content:center`) collapsed to a
132×22 box at the top-left holding its label in body text; its 6 px progress
track and every decorated descendant vanished. And `width:auto` with BOTH `left`
and `right` set shrink-wrapped instead of stretching (the "Still v1" note above).

Two rules close it.

1. **Used size, CSS 2.1 §10.3.7 / §10.6.4** — pure `bt_oof_avail(a, a_pct, b,
   b_pct, cb, &both)`: the space an out-of-flow box's MARGIN box gets on one axis
   is `cb − a − b`, an `auto`/unset inset counting 0; `both` reports whether the
   two insets were declared. Width: a declared width (or both insets) lays the
   subtree out at that available width — the box fills it, capped by its own
   `width`; otherwise the box shrink-wraps, `min(max-content + edges, avail)`.
   Height: with `height:auto` and BOTH `top` and `bottom` declared, the box's
   used border height is `cb_h − top − bottom − margins` (it is forced on the
   box before layout, so a flex column inside can centre against it); otherwise
   it is the laid-out content height (an author `height` still wins).

2. **The subtree is laid out by `layout_doc` itself**, not approximated. The
   subtree's blocks are consecutive in document order, so a *view* of the document
   (the same block array from the subtree's first block, the same box/container
   tables) is laid out at the used width with the anchor box turned into the root
   of its own flow (`position` static, `parent_id` −1, the forced height when
   rule 1 applies). Everything the in-flow engine knows applies inside: boxes,
   margins, flex/grid, floats, author colours and fonts, images. The anchor's
   border box gives `w`/`h` to the solver, which places it exactly as before;
   the painter then paints the sub-layout translated so the anchor's border box
   lands at the solved position. Anchors are processed outermost first, so a
   nested absolute box resolves its containing block against geometry that the
   enclosing sub-layout has already placed, and its static position is the pen
   position inside that sub-layout, translated.

Fail-open as Stage 2e: an anchor whose sub-layout cannot be built (OOM) keeps the
approximation, so content never disappears.

**Given** `.o{position:fixed;inset:0;display:flex;flex-direction:column;
justify-content:center;align-items:center}` holding a 280 px meter, **when** the
page is laid out at 1000×768, **then** the overlay's rect is 0,0 1000×768 and the
meter is centred in it with its track painted.

**Given** `position:absolute;left:10px;right:10px` with `width:auto` inside a
400 px relative box, **then** the box is 380 px wide (stretch), not its content.

### Out of scope (Stage 2)

- `width:auto` stretched between `left` and `right` (see above).
- `visibility:visible` re-entry under a `visibility:hidden` ancestor (both the
  in-flow and the positioned paths treat a hidden chain as hidden, matching the
  existing in-flow simplification).
- Negative `z-index` paint (two-pass painter).
- Flex/grid per-item sizing (Stage 3 of the plan).
- Event dispatcher / click → JS (Stage 4 of the plan).
- Layout invalidation / incremental repaint (gated by JS-mutation path;
  CLAUDE.md §7.3 Hito 20e p2 follow-up).

## Gaps deferred with reason (Layout Invalidation only)

The remaining gap after Stage 2 is layout invalidation. Its status is recorded
here so the gap is *closed as a decision*, not left ambiguous:

- **Layout invalidation ("dirty flag").** A per-block dirty flag so a JS style
  mutation re-lays-out only the changed box, instead of rebuilding the whole tree per
  frame. **Blocked:** Freedom has **no incremental render path** — a JS DOM/style
  mutation re-derives the *entire* `tab_page` view in the worker, ships it over IPC,
  and the GUI rebuilds the whole `rd_doc` and repaints (`render_current`). A `dirty`
  field would have no consumer until that path exists. It belongs to the existing
  roadmap item "**repintado incremental en mutación**" (CLAUDE.md §7.3, Hito 20e p2
  follow-up): the dirty tracking, the incremental relayout, and the JS-mutation hook
  land together, or the flag is dead. Not added until then.

## Errors

No new status codes. `page_view`/`render_doc`/`tab` keep their existing tables;
malformed author CSS was already dropped fail-closed by `css` before reaching here.

## Notes

- `block_id` is the seed the **event dispatcher** (Hito 20e p2) will also use, but
  the dispatcher needs the run's *own element* `node_id` (a `dom_node_id`), which is
  threaded separately when that hito starts — not here.
- Default-init duplication across the three `pv_append*` helpers is collapsed into a
  shared `run_init_style_defaults` (boy-scout) so the ~28 new fields are defaulted in
  one place, not three.

## Tanda 32 (2026-09-29): recorte propio, reemplazado que abre línea, flex columna

- **Una caja posicionada con `overflow` no-`visible` recorta su PROPIO contenido** a su
  padding box (CSS Overflow 3 §2.2). `ov_reconcile` solo conoce `rc_box` en flujo, así
  que el pase posicionado fija ese recorte él mismo. Era el idioma `.sr-only`
  (absoluto, 1×1, `overflow:hidden`) pintando su etiqueta entera sobre la página.
- **Un reemplazado que ABRE una línea seguida de texto no-blanco del mismo bloque** es un
  átomo de esa línea (R7 extendido): el avatar de 16 px antes de " via autor". Se
  reconcilia a la caja del texto que lo sigue (la imagen no lleva `block_id` propio en
  el códec). Seguido solo de espacio en blanco conserva su fila.
- **La rama columna de `layout_container` recursa en contenedores anidados** con la misma
  segmentación que la rama fila (`item_segment_end`); un run fuera de flujo no corta un
  segmento. Y una caja inline-block abierta se reconoce en cualquier posición del camino
  de cajas: sus cajas internas no se abren como bloques.


## Reconciliación de un run sin caja (tanda 41)

`block_id == -1` en un run significa "no pertenece a ninguna caja **debajo** de las
que su propia cadena ya tiene abiertas", nunca "cerrá también a los ancestros".
- Un run de texto sin caja reconcilia contra la caja abierta más profunda de su
  camino (`deepest_open_on_path`).
- Un reemplazado (`RD_IMAGE`/`RD_SVG`/`RD_VIDEO`) sin caja no es dueño de caja: no
  cierra ni abre nada, queda dentro de lo que esté abierto.

Dado-Cuando-Entonces:
- Dado `<body>` con fondo y un `<img style=float:right>` sin caja en medio de los
  resultados (ddg), cuando se maqueta, entonces la caja raíz es UNA sola y cubre
  toda la página (antes terminaba en 167 px y reabría un segundo fragmento).

## Reemplazados en línea consecutivos + ancho % (tanda 42)

Un `<img>` (o `<svg>` en línea) sin `block_break` entre corridas de texto es un
átomo inline (CSS 2.1 §9.2.2, R7) — pero cuando ABRE el bloque, la línea solo se
formaba si lo seguía TEXTO: una fila de íconos o miniaturas (`<img><img><img>`,
el idioma de cada grilla social y de cada tile) caía en una fila por imagen.
`replaced_opens_inline_line` acepta ahora como compañero al siguiente
`RD_IMAGE`/`RD_SVG` sin break (mismo float y contenedor, saltando blancos):
los tres comparten línea y envuelven como palabras. Un roto (`invalid.invalid`,
sin bytes) sigue en su propia fila v1 — su `alt` como texto inline es otro hito.

Un `width` en `%` sobre un reemplazado es SU ancho (CSS 2.1 §10.3.2), no un tope:
`img{width:50%}` con bytes disponibles pinta al 50 % del ancho disponible
(conservando aspecto por el intrínseco), en vez de colapsar al natural. Viaja en
`box_w_pct` (mitad ya existente del IPC: el px queda 0/ninguno, sin campo nuevo)
y se combina en `image_display_size` con `bx_lp_px`, como todo `<length-percentage>`.
`height` en `%` (necesita alto definido del contenedor) y `max-width` sobre
reemplazados quedan fuera de alcance v1.

Dado-Cuando-Entonces:
- Dado `<img><img><img>` sin blancos entre ellos, cuando se maqueta, entonces
  los tres comparten UNA fila (antes: tres filas).
- Dado `<img style="width:50%">` de 60×60 natural en contenido de 900px, cuando
  se maqueta, entonces pinta 450×450 (antes: 60×60).
- Dado un `<img>` roto entre dos imágenes sanas, cuando se maqueta, entonces las
  sanas comparten línea y el roto conserva su fila (documentado, no regresión).

## Tanda 43 (2026-10-16)

- `bx_border_span`: el `content_w` con que `open_box` coloca una caja incluye los
  bordes (`inner_w` los resta después); un `width` content-box es W + bordes y uno
  border-box W − padding. Antes un `width:300px;border:1px` pintaba 300 de borde a
  borde (Firefox 302) y un border-box perdía el borde dos veces.
- `bx_flex_min_clamp`: el tamaño hipotético de un ítem flex se acota también por su
  `min-width` (Flexbox §9.2.3), no solo por `max-width`.
- Un subárbol fuera de flujo (Stage 2f) se maqueta sin los insets raíz y sin los
  contenedores cuya caja queda fuera del subárbol (`rd_doc.oof_view_root`); la caja de
  un ítem la deciden sus runs EN flujo (los fuera de flujo solo si no hay otros).
- `line-height: normal` = ascent + descent + line gap de la cara realmente dibujada
  (half-leading), con las métricas de esa cara (`tsh_face`).
- **Medida intrínseca de contenedores anidados** (`nested_cont_basis`, modo `cyclic`
  solo para el ancho shrink-to-fit del eje transversal de una columna): un `%` de un
  ítem es cíclico y vale `auto` (CSS Sizing 3 §5.2.1), un ítem contribuye su
  max-content y no su `flex-basis` (Flexbox §9.9.1) y su `min-width` lo acota.
- `container_box_of` agrupa por ítems DEL NIVEL (`item_at_level`), no por el ítem del
  contenedor más interno: los botones de una fila anónima dentro del único ítem de una
  columna ya no hacen de la caja de ese ítem la "caja del contenedor".
- Dentro de un ítem, un segmento que es contenedor abre primero su caja y las
  intermedias (`reconcile_boxes_below`) y se maqueta dentro de ella (padding de
  `.article-details` en una tarjeta).
- `width:max-content|fit-content`: la medida shrink-to-fit cuenta también las cajas
  descendientes con ancho px declarado + padding/borde/margen intermedios.
- Una imagen dentro de una caja se dimensiona contra el ancho de contenido de esa caja.
- **Imagen no disponible** (HTML Rendering §15.4.2, medido en Firefox): con fuente,
  `alt` no vacío y de nivel INLINE se pinta como su texto (sin su tamaño declarado);
  sin fuente, o de nivel bloque (`display:block` + `aspect-ratio`), conserva la caja.
  Con `%` de ancho y alto CSS px, el alto se conserva (no se escala por aspecto). En
  una medida intrínseca un `%` de ancho contribuye 0 (comprimible, §5.2.2).
- **Controles de formulario nativos** (sin caja de autor) son átomos inline de su
  línea (HTML Rendering §15.5): `place_inline_replaced`, alineados por su texto
  interior (`repl_asc`), fuente de control 13.333 px (`-moz-field`), padding 3 px,
  `type=submit|button` con la cara UA de `<button>`; el hit-test considera su
  fragmento y el `x_off` de su fila. El espacio colapsable previo separa el átomo.

## Tanda 45 — márgenes en BFC, bordes del reemplazado, `alt` en línea

- **Ítems flex/grid y columnas flotantes son BFC**: los bloques de adentro colapsan
  márgenes entre sí como en el flujo principal y el margen inferior del último queda
  adentro. Un ítem sin caja no "presta" márgenes hacia afuera. El margen del
  contenedor solo es el del primer run si el bloque de ese run ES el contenedor
  (`block_node`).
- **Un contenedor anidado es el ítem** solo si cubre todos sus runs.
- **Bordes propios del reemplazado** (`replaced_edges`): margen + borde + relleno de
  `own_box_id` se suman a la medida, a la fila y al átomo en línea, y se pintan
  (fondo + bordes sólidos). Eliminado `theme.image_box_pad` (6 px inventados).
- **Imagen no disponible con `alt` en línea**: su `alt` fluye como texto en la fuente
  del elemento (`image_alt_flows`), no como fila propia.
- **Margen UA en em del tamaño COMPUTADO** (`block_margins` aplica el `font-size` de
  autor).
- **Reemplazado en línea dentro de ítems/flotantes** (`flow_nested_block`): misma regla
  que el flujo principal; la medida del ítem lo suma a su línea.

## Tanda 47 — el subárbol posicionado EN FLUJO se pinta en la capa posicionada

**Contexto (CSS 2.1 Apéndice E, pasos 8–9).** Un elemento `position:relative|sticky`
(con o sin `z-index`) pinta TODO su subárbol en la capa de los posicionados, en orden de
árbol junto a los absolutos/fijos de `z-index` auto/0. El pintor pintaba todo el flujo
primero y los absolutos encima, así que un fondo absoluto anterior (`#app{position:absolute;
background:#fff}`) tapaba el contenido `position:relative` que le sigue en el árbol.

**Dado** una caja absoluta/fija P (fuera de flujo, `z >= 0`, sin ancestro fuera de flujo) y
una caja en flujo S con `position: relative|sticky`, `idx(P) < idx(S)` y `z(P) <= z(S)`
(`z` sin declarar = 0), **cuando** se decide el orden de pintado, **entonces** S es una
*raíz diferida*: su subárbol (cajas y filas cuyo propietario cuelga de S por `parent_id`) se
retira del paso en flujo y se pinta en la capa posicionada, intercalado con P por
`(z, índice de caja)`.

- `bt_defer_roots(boxes, nbox, pos, npos, in_flow, root_of)` (pura): llena `root_of[i]` con
  la raíz diferida MÁS EXTERNA que contiene a la caja `i` (o `-1`) y devuelve cuántas raíces
  hay. Acotada por `nbox` enlaces; entradas inválidas (NULL, ciclos) fallan ABIERTO: `-1`,
  o sea pintado normal en flujo.
- Una caja `sticky` con `z >= 0` es raíz siempre: lo que la sigue se desplaza por debajo.
- Una caja en flujo con `0 < opacity < 100` que contiene otras cajas (`bt_fades`) es raíz siempre, y
  nada de dentro escapa de ella: la opacidad se aplica UNA vez al grupo (CSS Color 4 §3.3).
- Una página sin absolutos anteriores a un relativo, ni pegajosas, ni atenuadas no difiere nada:
  pintado byte-idéntico.
- **Raíz anidada con `z` mayor (tanda 67):** un candidato en flujo DENTRO de otra raíz diferida
  conserva su propio turno cuando su `z` es ESTRICTAMENTE mayor que el de su raíz envolvente más
  cercana; `root_of` de su subárbol es él mismo. **Dado** `.b` (relative, z auto) que sigue a un
  absoluto z 0, con un `::before` absoluto z auto y un `.layout` relative `z-index:1` dentro,
  **cuando** se pinta, **entonces** `.layout` va DESPUÉS del `::before` (sección de tarjetas de
  GitLab: el `::before` gris tapaba el cuerpo de cada tarjeta). Igual `z` ⇒ viaja con su raíz.
- Fuera de alcance: `z-index` en ítems flex/grid.

## Tanda 51 — átomo inline-block vacío, raíz de ítem y alto de un átomo sin filas

- **Un `inline-block` vacío con tamaño declarado** (`<i class=ico></i>` de 12×12) es un átomo de
  su línea (CSS 2.1 §9.2.2, §10.8.1): avanza el lápiz su ancho, apoya su borde inferior en la
  línea base y comparte fila con el texto que le sigue (`empty_atom_continues_line`,
  `rc_ibox.min_w/min_h`). Antes abría un bloque que vaciaba la línea y apilaba el icono sobre
  su propia etiqueta (cada icono de navegación). En flujo plano el flush del bloque anterior y
  el margen superior se resuelven ANTES de abrir la línea del icono (`atom_first`). Sondas
  `empty-inline-block-atom`; test `test_dump_layout_empty_inline_block_atom_shares_line`.
- **Un ítem de la fila anónima de inline-blocks que no produce filas mide 0**, no la altura de
  la línea (estirado): un `<li>` vacío (solo contenía un `<ul>` oculto) fijaba la línea base de
  toda la barra 26 px más abajo.
- **La raíz de un ítem flex/grid no adopta la caja de un hijo absoluto** salvo que el ítem no
  tenga NINGÚN run en flujo (`item_root_box_in`): un `<video>` absoluto dentro de un marco
  `display:flex` salía como una barra de alto 0 pintada en flujo. Test
  `test_dump_layout_aspect_ratio_frame_with_absolute_child`.

### Fixed pinned to the viewport (tanda 105, 2026-11-26)

Until now a `position:fixed` box was laid out against the viewport at scroll 0 and then
scrolled away with the page in the window, like `absolute`. Clicks inside it (and inside any
absolute box with its own sub-layout) never landed: every hit-test walked only the page flow.

- `int bt_fixed_pinned(const pv_box_def *boxes, size_t nbox, int bid)` (pure, `box_tree`):
  1 when `bid` is fixed or inside a fixed box and no box above that fixed box has a transform
  (translate percentages included) or a filter, since such a box is its containing block
  (Transforms 1 §2, Filter Effects 1 §5). An outer fixed box above the capturing one pins the
  whole chain again. Fails open to 0 (scrolls with the page, the old behaviour) on NULL, an
  out-of-range id, a dangling link or a cycle.
- Painter: during a window frame `w->pin_dy` = the clamped scroll; `paint_positioned_one` adds
  it to the origin of a pinned box, so the box, its sub-layout and its Stage-2d rows stay put.
  PNG/PDF paint at scroll 0 (`pin_dy` 0): unchanged.
- Overflow: the clip chain (`ov_collect_chain`) stops at a pinned fixed box: no ancestor's
  `overflow` clips it (CSS Overflow 3 §2.3; its containing block is the viewport).
- Hit-test: `hit_text_frags` is the ONE walk shared by link, cursor and node hits. Positioned
  boxes with z >= 0 come first, topmost first (their sub-layouts, pinned ones where they are on
  screen); a positioned box that paints a background covers what lies under it. The page flow
  comes after.

**Given** a fixed header and a fixed button on a page taller than the window, **when** the
user scrolls, **then** both stay where they were and the content passes under the header.

**Given** the same page scrolled, **when** the user hovers or clicks the header link or the
button, **then** the cursor, the link preview and the navigation are those of the link
(verified in weston + xdotool, `examples/fixed-pin.html`).

**Given** a fixed box inside a `transform`ed or `filter`ed ancestor, **when** the page scrolls,
**then** it scrolls with that ancestor (not pinned).

**Given** a hostile parent graph (cycles, dangling links), **when** pinning is asked, **then**
the walk ends within nbox links and answers 0 (`fuzz-bt` oracle).

Out of scope (open): the Stage-2d path (a positioned box with no sub-layout) is still not
hit-testable; `getBoundingClientRect` of a pinned box reports its scroll-0 page position.

## Tanda 108 — medidas y cajas inline

- **Envoltorio entre ítem y contenedor anidado** (`nested_wrap_inset`): cuando la caja del ítem
  flex (un `div.vt-flyout` posicionado) no es la del contenedor que contiene (`button{display:
  flex;padding:0 12px}`), el padding/borde/margen de las cajas intermedias entra en la base. Sin
  eso el botón medía 24 px de menos y su etiqueta `nowrap` se partía letra a letra (vuejs.org).
- **La medida max-content gasta los márgenes de una caja inline** como lo hace el layout
  (`reconcile_boxes_below`): `Get Started <svg style=margin-left:2px>` ya no baja la flecha.
- **Una caja inline se desplaza con el `text-align` de su fila** (`align_inline_boxes`, al
  cerrar `layout_doc`): el pintor movía los glifos y dejaba la píldora al inicio de la línea.
  Solo cajas que siguen en su fila (índice de fila guardado al cerrarse, comprobado contra la
  geometría final).
- **`max-height` de un `<img>`** acota la altura usada; con ancho `auto` conserva la proporción
  (CSS 2.1 §10.4): logos de go.dev 95×32 = Firefox.

## Tanda 118 — ejes de flex, medida de ítems y login de Facebook

Dado un formulario de login real (facebook.com) medido contra Firefox en la ventana real:
- **`flex-basis` es del eje PRINCIPAL:** en una columna no fija el ancho del ítem
  (`flex_item_basis(..., row_axis)`).
- **El ancho declarado de un ítem es su border box** cuando `box-sizing: content-box`
  (`item_declared_basis` suma padding y borde).
- **Columna anidada que crece** (`col_grow`) con `justify-content: center|end` reparte su espacio
  libre dentro de la caja crecida (`rc_box.col_justify`, `col_spend_free_space`).
- **Envoltorios hasta el ítem:** cada uno aplica su ancho usado (px declarado, acotado por
  `max-width`, con piso `min-width`) más bordes y márgenes positivos (`nested_wrap_outer`).
- **Un ítem con varios segmentos** (contenedores anidados y texto plano) mide el MÁS ANCHO; las
  filas anónimas inline consecutivas suman como una línea (`item_segments_basis`).
- **La medida max-content gasta el padding/borde de cada caja inline** de su línea, salvo la propia
  del ítem, que suma el llamador (`measure_item_w_ex(..., inline_root)` + `item_inner_inset_max`).
- **Sin oportunidad de corte entre un run y la palabra pegada que sigue** (`<a>X</a>,`; CSS Text 3
  §5.1): si no cabe, baja la cola pegada entera (`RC_GLUE_TAIL_MAX`).
- **Un campo de texto con cara de autor** se pinta y se toca con el MISMO ancho
  (`input_field_width`): antes solo aceptaba clics en sus primeros 180 px.
Sondas: `flex-column-axes`, `glued-punct` (= Firefox).

## Tanda 126: líneas, topes y mínimos

- **Dueño de una línea** (`rc_row.owner`): la caja que contiene TODOS sus fragmentos. Un icono
  `inline-block; overflow:hidden` que abre la línea no es su dueño: su recorte se llevaba el texto que lo
  seguía. Dentro de un ítem flex/grid ese icono también abre la línea (`reconcile_nested_run`).
- **`max-height` con desbordamiento visible** termina la caja ahí (CSS 2.1 §10.7): lo que sobra se pinta
  encima de lo siguiente, no lo empuja. Igual que un `height` declarado.
- **El margen del bloque anterior** colapsa con la caja que abre un átomo inicial; antes se perdía.
- **`width:0` es un ancho** y `min-width` le gana, también en % (`width:0;min-width:100%`, carruseles).
- Sondas: `icon-atom-lead`, `max-height-flow`, `zero-width-min`.

## Tanda 140 — el ítem que abre con blanco antes de su contenedor anidado

Dado `<li>\n <ul class=in>…</ul>\n</li>` como ítem de una fila inline-block (la barra de
slashdot: `Firehose › All Popular`), cuando se mide o se maqueta, entonces el ítem ES el
contenedor anidado aunque su PRIMER run sea el blanco que precede al `<ul>`: la pregunta «¿qué
contenedor anidado tiene este ítem?» se responde con el primero de sus runs que esté en uno
(`item_child_cont`), en la medida (`nested_cont_basis`) y en la maquetación de la fila
(`bui_container.c`, base flex). Leer solo el primer run medía la fila interior como texto plano
(el padding de un enlace en lugar de tres): el flotante quedaba 16 px corto y «Software» bajaba
a una segunda línea fuera de la barra, y dentro del ítem «Popular» también. Medido contra
Firefox con `make geom`: las seis posiciones iguales al píxel.

La medida max-content (`measure_item_w_ex`) también: (a) un `inline-block` con ancho px y
texto gasta su caja una sola vez, en su primer run (la maquetación lo pone como átomo, no
mide el avance del glifo); (b) `position: relative` solo desplaza la pintura
(`valign_offset_line`), así que la medida lee el fragmento donde se maquetó
(`x − rel_dx`): la flecha `left:-5px` de slashdot dejaba la etiqueta 5 px corta y la
mandaba a otra línea.

## Tanda 145 — cajas inline en la medida y al partir la línea

- `measure_inner_w` es la ÚNICA medida max-content de un ítem: gasta margen, borde y relleno de cada caja inline
  donde abre y donde cierra.
- **Dado** una caja inline que no cabe, **cuando** la línea se parte, **entonces** sigue abierta en la siguiente
  (`break_line`); una que aún no tiene contenido baja entera. Cada trozo lleva solo los lados que le tocan
  (`box-decoration-break: slice`): el izquierdo el primero, el derecho el último.
- El lado derecho de la caja cuenta para decidir si cabe su última palabra (`closing_side`).

El alto del *strut* del padre: `spec/page_view.md` «Strut».

## Tanda 145c — imágenes en porcentaje, palabra partida y tope de `<html>`

- Dada una imagen con `width:%` y alto en px, entonces el alto declarado se respeta. El `%` mide contra la caja
  abierta (`rc_box_context`), no contra la página.
- Dada una imagen inline sola en su línea en modo estándar, entonces la línea suma el descendente (`img_strut`).
- Una palabra repartida entre elementos inline se mueve entera; la que no cabe en una línea vacía se parte donde
  dice `line_break`.
- Dado `html{max-width}`, entonces acota el documento (`root_cap`), también en el PNG.
- Los biseles `inset`/`outset` usan el color y dos tercios de él; el negro usa `#b2b2b2` y `#4c4c4c` (`bevel_shade`).

## Tanda 145c — bloques vacíos y topes de contenido (2026-12-22)

- **Un primer hijo vacío no separa los márgenes** (CSS 2.1 §8.3.1): su margen superior ya se fundió
  con el de su padre; el inferior se une al mismo conjunto y el siguiente bloque sigue siendo «el
  primero» (`rc_open_box.empty_box0`: hasta ahí solo hay cajas vacías). Antes se gastaba dos veces:
  24 px de franja gris sobre el título de es.wikipedia (`#siteNotice` vacío).
- **Un `display:table` generado (`::before` de un clearfix) sí los separa**: es un BFC, no una caja
  vacía transparente.
- **`max-width` en px acota lo que el contenido pide** (`cap_outer_w`): vale en la contribución
  min-content, en la max-content y en el mínimo automático del ítem (Sizing 3 §5.2, Flexbox §4.5).
  Un `%` es cíclico y no acota.
- **El min-content de una fila de una sola línea es la SUMA de sus ítems** (Flexbox §9.9.1);
  `cont_min_content_w` comparaba con el enum de la cascada (`CSS_DISP_FLEX`), no con el de las cajas.
- **Un absoluto dentro de un ítem no es ítem** (`runs_flow`): lo que cuelga fuera de flujo del
  flujo que se mide no aporta ancho, aunque lleve el sello del contenedor.
- **Un ítem sin decorar que solo contiene una caja tiene la suya** (`holds_only`): la caja más externa
  de un ítem es la que su contenedor estira y coloca, y no puede ser la de un descendiente (el botón
  «Join» de Stack Overflow, dentro de `div > form`, medía 43 px en vez de 35). Con texto o cajas
  inline alrededor no se crea: el ítem fluye como antes.

## Tandas 152–153: ítems y menús

- **Un ítem de grid tiene tamaño propio** (`grid_item_sizes`): `width`/`height`, `min-*`/`max-*` px o `%` se
  miden contra su área; sin ellos se estira. Los que abarcan varias filas se alinean en la suma de ellas.
- **Un reemplazado absoluto con `%`** mide contra la caja de relleno de su bloque contenedor
  (`examples/abs-replaced-percent.html`). Un ítem flex vacío sin caja no ocupa ni gasta `gap`.
- **Un desplegable absoluto dentro de un ítem no lo ensancha ni elige su caja**: `container_box_of` salta los
  trozos que salen del flujo, y `flow_min_content_w` los juzga contra el flujo del tramo ENTERO: un pedazo que
  empieza dentro del menú tomaba el flujo del menú por propio y «Products» de GitHub medía 158 px en vez de 98
  (`examples/flex-dropdown.html` = Firefox).
- **Celdas `display:table-cell` sin tabla** (CSS 2.1 §17.2.1): si todo lo que un bloque tiene en flujo son ≥ 2
  celdas, comparten una fila anónima (`is_anon_cell_row`): contenedor flex sin envoltura, sin espacio entre
  ellas, altura igualada; el ancho declarado nunca baja del contenido (§17.5.2.2) y no tienen margen.
  `vertical-align: middle` centra (`vcenter`). Una celda hija de flex/grid es un bloque (Display 3 §2.7).
  `examples/bare-table-cells.html`. Fuera de alcance: ancho en `%` de la celda (Firefox encoge la tabla
  anónima), texto suelto entre celdas.
- **El ancho de la caja del contenedor no es el de un ítem sin caja** (`sized_block_content_w`).

## Átomo que abre línea dentro de un ítem (tanda 157)

El flujo de un ítem flex/grid aplica la misma regla que el principal (`atom_opens_line`): antes de que un átomo
inline abra su línea se cierran las cajas que quedan fuera y se fija el margen pendiente. El botón bajo el último
campo de un formulario centrado perdía el margen de ese campo. La medida max-content suma los márgenes de las
cajas interiores (`item_inner_inset`).

## Tanda 158 — anchos mínimos y ventana sin esperas

- El mínimo de una caja (`box_min_content_w`) es el de su contenido más sus lados; un ítem no baja de él salvo que declare
  `min-width`. Un control en línea dentro de una celda, un ítem o un flotante comparte la línea con el texto.
- Un ítem flex/grid contiene a sus flotantes: es un contexto de formato propio y mide hasta el final de ellos.
- Los arreglos grandes de `rc_layout` van al final de la estructura y `rc_layout_reset` solo limpia la cabecera: maquetar
  un ítem ya no borra megabytes.

## Reemplazados: tamaño natural y márgenes negativos (2026-12-25)

- Un `<svg>` con alto declarado y sin ancho mide `alto × proporción` y puede salirse de su columna, como
  uno con ancho declarado; antes se encogía a la columna (mandala de MDN: 335 px en vez de 560).
- `width:auto; height:auto` del autor quita el tamaño de los atributos, no el **natural**: un `<svg
  width=16 height=16>` sigue midiendo 16 (el icono de Codeberg medía 1280 y empujaba la lista fuera).
- El margen vertical negativo de un reemplazado (`repl_edges.pull_t/pull_b`) lo sube, a él y a lo que
  sigue.
- El margen inferior de un contenedor flex/grid con caja propia se gasta una vez, fuera de su caja.

Geometría medida en Firefox: `examples/replaced-natural.html`.

## Tanda 160 — ancho por proporción, `<br>` y cajas en línea

- **Ancho desde `aspect-ratio`.** `width` automático (o `fit-content`/`max-content`) con alto definido, declarado o
  estirado por su fila, es el alto por la proporción, sobre la caja que nombra `box-sizing` (`pv_width_from_ratio`).
  Un ítem de columna que se estira conserva el ancho de su contenedor. Ejemplo: `examples/aspect-width.html`.
- **`<br>` termina su línea antes de abrir la caja que lo sigue** (`end_line_before`): un `inline-block` justo
  detrás de un `<br>` perdía su caja. Ejemplo: `examples/inline-breaks.html`.
- Un bloque con márgenes que solo contiene un `inline-block` tiene caja propia: su margen se pintaba dentro del botón.
- Los márgenes horizontales negativos de un átomo en línea lo acercan a sus vecinos.
- **Base flexible sin recortar.** En una fila, la base de un ítem con ancho declarado no pasa por su `max-width`: el tope
  acota la resolución (Flexbox §9.2, §9.7). `width:100%; max-width:276px` junto a otro `width:100%` conserva sus 276 px
  (medía 193). En columna y en el mínimo automático el recorte sigue. Ejemplo: `examples/flex-shrink-max.html`.

## Line height, percentage heights and clear (tanda 160)

- **Line box** (CSS 2.1 10.8.1): each inline box contributes its ascent and descent plus half its
  leading; the line spans the highest top to the lowest bottom, starting from the block's strut. A
  replaced element contributes its margin box, on the baseline, with no leading (`line_note_box`).
- **`height: N%` of an automatic height is `auto`** (10.5), and it is still a declaration: the `height`
  attribute of an `<img>` stays out of it (`height_auto`), and the picture keeps its ratio.
- **An `<img>` with a percentage width**: its max-content width is that of the picture, its min-content
  width is zero (CSS Sizing 3 5.2.1, 5.2.2).
- **`clear` moves the element** (9.5.2): when the element is not the block of its first text, or is a
  flex or grid container, it gets a box so the clearance has something to move.

Example compared with Firefox: `examples/image-percent-height.html`.
- **A negative bottom margin of the last child**, kept inside by a formatting context, a border or a
  padding, makes the content that much shorter (10.6.3, 10.6.7), never less than zero
  (`spend_last_margin`). Example compared with Firefox: `examples/negative-last-margin.html`.
- **What fits exactly fits**: a line has `LINE_FIT_SLACK` of room, because a shrink-to-fit box loses and
  recovers its padding in floating point and its own text could wrap.

## Tanda 160: márgenes auto e imágenes fuera de flujo

- **Eje transversal de una fila flex** (`BT_MAUTO_TOP`/`BOTTOM`, Flexbox §8.1): un margen auto se queda el espacio
  libre diga lo que diga `align-*`, y el ítem no se estira. En una columna, un margen horizontal auto hace lo mismo.
- **Absolutos con los dos insets** (`bt_abs_auto_offset`, `pv_box_def.oof_mauto`, CSS 2.1 §10.3.7 y §10.6.4): el hueco
  va a los márgenes auto; a uno solo, entero; si falta sitio en horizontal, se pega al inicio.
- **Una imagen absoluta** se mide sola (§10.3.8, §10.6.5: `auto` no es el hueco entre insets). Su caja sí se abre: ella
  pinta marco y relleno, y los márgenes solo la colocan. `examples/abs-image-margins.html`.
- **Marcadores de lista** (`rc_frag.bullet`): disco, círculo y cuadrado son formas de 0,33 em centradas a 0,68 em del
  texto y 0,29 em sobre la línea base, como en Firefox, no el glifo de la fuente.
- **Medida max-content**: cada línea suma los bordes y márgenes de SUS cajas (`run_inner_inset`). Dado un `<li>` largo con
  un `<ul>` anidado corto, entonces el flotante mide la línea larga, no la línea más los 40 px del anidado.
- **`aspect-ratio` de un contenedor flex/grid sin alto** da un alto definido a su alineación (`laid_inner_h`, Sizing 4 §5.1).

## Tanda 160: átomos vacíos y posición estática

- **Una línea que solo lleva un `inline-block` vacío mide también su puntal** (CSS 2.1 §10.8.1): ascendente y
  descendente de la fuente del bloque, `line-height` incluido. `pv_run.img_strut` lo pide y lo aplican la línea
  (`line_note_strut`) y la fila anónima de átomos (`strut_extents`). No en modo quirks. `text-align` la mueve
  aunque no tenga texto (`rc_row.trail`). `examples/empty-atom-strut.html`.
- **Los márgenes de un bloque no cruzan una caja fuera de flujo:** el contenido de un absoluto dentro de un
  `<blockquote>` no recibe el margen de este.
- **La posición estática de un `::before`/`::after` absoluto en línea** es el punto de la línea donde estaría, con
  la caja en línea de su elemento ya cerrada; igual en el flujo, en un ítem y en un flotante.
  `examples/pseudo-static-position.html`.
- `audio:not([controls])` es `display:none` (HTML, Rendering 15.4.1).

Candado: `test_empty_atoms_and_static_positions` (valores medidos en Firefox).

## Un ancho declarado no se recorta a su línea (tanda 167)

La base de un ítem que contiene un contenedor anidado se acotaba al ancho disponible aunque el autor la declarara. El
botón de Google (`width:368px` en un `inline-block`, dentro de un iframe de 184 px) medía 184, se lo decía a Reddit y
salía cortado. Solo se acota la base **medida** (`test_dump_layout_declared_width_around_a_flex_overflows`).
