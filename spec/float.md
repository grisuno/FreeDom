# spec: float — `float:left` / `float:right` side-by-side bands (+ `clear`)

> **Why.** The classic two-column web (Slashdot, forums, blogs of that era) is built
> on `float`: a sidebar `float:left`, a main column beside it, a `clear:both` footer
> below. Freedom had no `float`, so those columns **stacked vertically** — the sidebar,
> then the main content, then the footer, one under the other; the page looked broken.
> A wrapping `position:relative` background panel around the columns then paints its
> background **behind nothing** (its content is elsewhere), leaving the page background
> showing as grey stripes. This milestone lays consecutive floated siblings **side by
> side** and, crucially, **nests the float band inside the open box stack**, so the
> wrapping panel stays open and paints its background behind the columns.

This is layout **structure** (like flex/grid), applied regardless of `caps.css`, so
the two-column shape appears even with author colors off. It opens no socket, reads
no file, runs no script: it consumes inert, already-fuzzed `css` values and measures
geometry.

## 1. CSS layer (`[[css]]`)

Two new whitelisted, **non-inherited** properties (read from the element's own
resolved style, like the box model):

| Property | `css_style` field | Values (else the declaration is dropped, fail closed) |
| :-- | :-- | :-- |
| `float` | `float_side` (`css_float`) | `none` / `left` / `right` |
| `clear` | `clear` (`css_clear`) | `none` / `left` / `right` / `both` |

```c
typedef enum css_float { CSS_FLOAT_UNSET = 0, CSS_FLOAT_NONE, CSS_FLOAT_LEFT, CSS_FLOAT_RIGHT } css_float;
typedef enum css_clear { CSS_CLEAR_UNSET = 0, CSS_CLEAR_NONE, CSS_CLEAR_LEFT, CSS_CLEAR_RIGHT, CSS_CLEAR_BOTH } css_clear;
```

An unknown keyword drops the declaration (the property stays unset). No `url(`, no
`@`-rule, nothing to phone home: these are pure keyword enums.

## 2. page_view layer (`[[page_view]]`)

`resolve_context` walks a text run's ancestors. Two things are resolved:

- **`float_id` + `float_side`** come from the **nearest floated self-or-ancestor
  block** (the block element whose own `float_side` is left/right). Its identity is
  registered in a document-order registry (a `float_id`, separate from `cont_id`), so
  every run inside one floated element shares one id and the painter can group them
  into one column. `float_side` is that element's side. A run with no floated ancestor
  gets `float_id = -1`, `float_side = 0`.
- **`float_clear`** comes from the run's **own leaf block** element's `clear` (like the
  vertical margins `box_mt`/`box_mb`): the block that clears is the one that must drop
  below the preceding floats.

These are **structure**, carried on `pv_run` regardless of `caps.css`, exactly like
`cont_id`/`block_id`.

## 3. IPC (`[[tab]]`) + render_doc (`[[render_doc]]`)

`write_view`/`read_view` serialize the **3 new int32s** (`float_side`, `float_id`,
`float_clear`) **in the same order on both sides** (the desync gotcha,
`[[freedom-render-pipeline-ipc]]`), as one contiguous block right after `cont_item`,
via a new `pv_set_float` setter. `rd_build` copies them **always** (structure, like
`cont_*`/`block_id`), so the two-column layout is applied whether or not author CSS is
enabled. `dom_debug` prints `float=left|right`, `float_id=N`, `clear=...` after
`cont=` when set.

## 4. Painter (`[[browser_ui]]` `layout_doc` + a pure packer)

### 4.1 Pure packing helper (`[[flex_layout]]`)

```c
fx_status fx_float_pack(const double *width, const int *side, size_t n,
                        double avail, double gap, double *out_x);
```

Packs `n` float items into one band: `side[i] == 0` (left) items advance a left cursor
from `0` rightward in document order; `side[i] == 1` (right) items advance a right
cursor from `avail` leftward in document order. `out_x[i]` is each item's x offset from
the content start (clamped to `>= 0`; the band does **not** wrap in v1). Pure, no
allocation, no I/O. `n == 0` is a no-op.

### 4.2 Band detection + nesting

In `layout_doc`, a **float band** is a maximal run of consecutive blocks each with
`float_id >= 0`, stopping at the first non-floated block or a block whose
`float_clear != none`. For a band `[i, j)`:

1. **Nest, don't break the box.** Compute the band's **common box** — the innermost
   box that is an ancestor (via the `pv_box_def` parent chain) of *every* block in the
   band. `reconcile_boxes` opens that box (and its ancestors), so a wrapping
   `position:relative` background panel is **opened in flow and paints its background
   behind the columns**. (Flex/grid containers still `close_all_boxes`; floats do not —
   that is the whole point.)
2. **Group** the band's blocks by `float_id` into items (document order); each item's
   width is its first block's author `box_w` (an explicit `width`), and items without a
   width split the leftover evenly.
3. **Pack** the item widths + sides with `fx_float_pack` inside the common box's content
   rect (`[ctx_left, ctx_left + ctx_w)`).
4. **Flow** each item's blocks into its column (a fresh sub-state, like the flex
   per-item pass), translate the rows to `(base_top + column_x, column_y)`, and set the
   band height to the tallest column. A column's block formatting context is a real
   BFC, so a **flex/grid container nested inside a float column** (e.g. a data `<table>`
   in Slashdot's floated story body) is laid out by `layout_container` at the **column
   width**, exactly as the top-level loop does — not flowed run-by-run as plain lines
   (which dropped every table cell onto its own row, collapsing a 2-column table to a
   1-column list). The container's grid runs carry a per-column `x_off`; the row
   translation therefore **adds** `ctx_left + column_x` (symmetric with the box shift)
   instead of assigning it, so grid column offsets survive. A plain flowed row has
   `x_off = 0` in a column, so the add is identical to the old assignment.
5. Advance `cur_top` past the band; the next block (e.g. the `clear:both` footer)
   reconciles the box stack normally and flows below.

## 5. Security posture (non-negotiable)

- **No network, no execution.** Inert presentation data from the fuzzed `css` cascade;
  the painter only measures geometry. Opens no socket, reads no file, runs no script.
- **Structure, applied always.** Float is layout, like flex/grid: carried by
  `render_doc` regardless of `caps.css`. Author *colors* stay gated; the two-column
  *shape* is structure.
- **Fail closed / bounded.** Unknown `float`/`clear` keywords drop the declaration. The
  band is bounded by the existing `BT_MAX_CHILDREN` item cap and `RC_BOX_STACK_MAX`
  nesting cap; the packer clamps every x to `>= 0` and never wraps or allocates.
- **Default byte-identical.** A page with no `float` has every float field at its unset
  default (`float_id = -1`), so band detection never fires and the render is
  byte-identical to before.

## 6. Given-When-Then

- **Given** `<div style="float:left;width:180px">nav</div>
  <div style="float:left;width:400px">main</div>` **when** rendered, **then** the two
  divs lay **side by side** (nav's rows at x≈0, main's rows at x≈180+gap), not stacked.
- **Given** a `float:right` sidebar and a `float:left` main in document order, **when**
  packed, **then** the sidebar sits at the **right** edge and the main at the left,
  regardless of document order.
- **Given** a `position:relative;background:#fff` panel wrapping the floated columns,
  **when** laid out, **then** the panel box is **opened in flow** (not sent to the page
  bottom) and its background paints **behind** the columns — no grey stripes.
- **Given** a `clear:both` footer after the floats, **when** laid out, **then** the band
  ends and the footer flows **below** the tallest column at full width.
- **Given** a page with **no** `float`, **when** rendered, **then** `float_id == -1` on
  every run and the layout is **byte-identical** to before.
- **Given** `float` on a page rendered with author CSS **off** (`caps.css` off), **when**
  rendered, **then** the columns still lay side by side (structure), only the author
  colors are absent.

## 6b. Text flows BESIDE a single float (v3, 2026-08-10)

> **Why.** v1's headline limitation — "a float followed by non-floated content does not
> flow that content beside the float" — was the single largest measured divergence from
> Firefox in the whole renderer (`tests/parity/pages/float-beside.html`: 1.77× too tall,
> and every sidebar/infobox/pull-quote page collapses into one tall stack). A second bug
> hid inside the same probe: a **lone `float:right`** painted at the far **left**.

### 6b.1 The lone-float box bug (`band_shared_box`)

`band_common_box` returns the innermost box that is an ancestor **or self** of every
block in the band. For a band of exactly ONE float that is the float's **own** box, and
opening it as the band's *shared* context put the float's background/padding in the
**parent's** coordinates — so a `float:right` sidebar painted its box at the parent's
left edge while its text was packed to the right.

The band's shared context must be a box that cannot belong to a single float:

- **≥ 2 distinct `float_id`s** in the band: the common box is shared by two different
  floats, so it is a genuine wrapper. Unchanged — this is what keeps a wrapping
  `position:relative` panel open in flow and painting behind the columns (§4.2).
- **exactly 1** `float_id`: every box below the parent's already-open stack belongs to
  that one float and must be opened **inside its column**. The shared context is the
  deepest box **already open** on the parent state that lies on the band's common path
  (`-1` when none). A wrapper that also contains later, non-floated content is still
  opened — by that content's own reconcile, as any other block's box is.

### 6b.2 Line-box exclusion (`fx_float_insets`, pure)

CSS 2.1 §9.5: a float does not change the block's box, it **shortens the line boxes**
that overlap it. So the float keeps its column, `cur_top` does **not** jump past it, and
each following line box asks how much room the float leaves at its own `y`:

```c
typedef struct fx_float_rect { double top, bottom, edge; int side; } fx_float_rect;

fx_status fx_float_insets(const fx_float_rect *r, size_t n, double y, double h,
                          double avail, double *out_l, double *out_r);
```

`edge` is the **inner** content edge the float steals: for `side == 0` (left) the x just
past its right margin, for `side == 1` (right) the x of its left margin. A rect
contributes only when it vertically overlaps the half-open band `[y, y + h)`, which is
what makes a line **return to the full width** the moment it clears the float's bottom.
`out_l` is the max left `edge` over overlapping left rects, `out_r` is `avail` minus the
min right `edge`; both are clamped to `>= 0` and to leave at least
`FX_FLOAT_MIN_LINE` (1px) of room, so a hostile float wider than the container can never
produce a negative or zero line width (fail-open geometry, never an error). Pure, no
allocation, no I/O.

**Dado** un `float:left` de 220px con `bottom = 60`
**cuando** se pide el inset de una línea en `y = 10, h = 20`
**entonces** `out_l = 220`, `out_r = 0` — la línea empieza pasado el float.

**Dado** la misma exclusión
**cuando** la línea está en `y = 70` (ya pasó el `bottom`)
**entonces** `out_l = 0` — la línea recupera el ancho completo, como en Firefox.

**Dado** un `float:right` cuyo `edge` es `avail - 176`
**entonces** `out_r = 176` y `out_l = 0`.

### 6b.3 Wiring (`layout_doc` / `open_line` / `flow_text`)

- A band of **one item on one row** registers an exclusion instead of advancing
  `cur_top`: `top = base_top`, `bottom = base_top + column height`, `edge` from the
  packer's `outx` + the item width, `side` from the float. `cur_top` returns to
  `base_top`.
- Multi-item / multi-row bands keep advancing `cur_top` exactly as before, so the
  two-column era layout (Slashdot, 960.gs) is byte-identical.
- `open_line` recomputes the line's insets for its own `cur_top` and starts `pen_x` at
  the left inset; `flow_text` wraps against `content_w - right_inset`. Both read the
  cached `float_l`/`float_r` on `rc_state`, refreshed once per line.
- Exclusions are **dropped** (and `cur_top` advanced to the tallest `bottom`) by: a
  block whose own `clear` is set, the start of a new float band, a flex/grid container,
  and the end of the document. That is what keeps a `clear:both` footer below the
  columns and what makes the page tall enough when the float outlives its text.
- An exclusion whose `bottom <= cur_top` is expired and discarded.
- Bounded: `RC_FLOAT_MAX` (8) live exclusions; a ninth is dropped (fail-open — content
  overlaps a float rather than disappearing).

**Default byte-identical:** a page with no `float` registers nothing, `float_l`/`float_r`
stay 0, and `open_line`/`flow_text` behave exactly as before.

## 7. v1 limitations (documented, honest)
- **Float items' own nested box decoration is not composed** inside a column (same v1
  limit as flex/grid containers): a bordered `.story` inside a floated `.main` paints
  its text but not its border. The wrapping panel's background *does* paint (nesting).
- **`clear` granularity collapsed.** `clear:left`/`right`/`both` all end the band; the
  cleared block flows below the whole band (no per-side float context in v1).
- **Width-less floats split leftover evenly** (no shrink-to-fit content measure).
- **Nesting depth** bounded by `RC_BOX_STACK_MAX`; band item count by `BT_MAX_CHILDREN`.

## 7b. Band wrap + percentage widths (v2, Hito 32)

v1's "the band does not wrap" broke every 960.gs-era site (Slashdot): consecutive
`.grid_24 { width:99.8%; float:left }` items packed side by side into one row, and with
the `%` width dropped by the cascade each item degraded to an equal share — the page
became unreadable one-word columns. v2 fixes both, keeping the packer pure:

- **`fx_float_pack_wrap(width, side, n, avail, gap, out_x, out_row)`** — same cursor
  discipline as v1 plus a greedy row break: an item that no longer fits between the two
  cursors starts a **new row** (cursors reset; `out_row[i]` reports each item's row).
  An item wider than `avail` alone still gets a clamped `x = 0` and consumes its row
  (fail-open geometry, never an error). `fx_float_pack` (v1, single row) remains; both
  share one implementation.
- **Dado** dos floats `width:99.8%` consecutivos, **cuando** se empaqueta con wrap,
  **entonces** cada uno ocupa su PROPIA fila (`out_row` = 0, 1) en `x = 0` — apilados.
- **Dado** cuatro floats que sí caben juntos, **entonces** comparten la fila 0 con las
  mismas x que daba v1.
- `layout_float_band` lays each row's columns independently; the band height is the
  **sum over rows** of each row's tallest column.
- **Percentage widths** resolve at layout time: a run/box carries `box_w_pct`
  (per-mille, `0` = none) next to the px cap `box_w`; the effective cap is
  `bx_width_cap(box_w_px, box_w_pct, avail)` (`[[box_style]]`, pure; both set ⇒ the
  tighter wins). The cascade parses `width`/`max-width` percentages into
  `css_style.width_pct`/`max_width_pct` (`[[css]]`, per-mille, fail-closed on junk);
  every other `%` length still fails closed.

## 7c. Holy-grail floats: founder margins + column content width (2026-09-07)

> **Why.** The other classic two-column idiom — a `width:100%` float wrapping the
> article plus a `width:320px` rail pulled beside it with `margin-left:-320px`
> (Slashdot's `.main-wrap`/`.rail-right`) — rendered as a full-width article with
> the rail **below** it (`tests/parity/pages/slashdot-cols.html`: Freedom 1465px
> vs Firefox 2049px, score 13.41; real `slashdot.html` col_mae 0.38). Two summed
> breaches, both measurable against Firefox geometry (rail at top=8, left=664 in
> a 984 container; article 664 wide, not 984):
>
> 1. **The packer placed border boxes, not margin boxes.** CSS 2.1 §9.5 positions
>    floats by their OUTER (margin) edges: a 320px rail with `margin-left:-320px`
>    has a ZERO-width outer box, so it still fits on the row after a 100%-wide
>    float — and its border renders one margin to the LEFT of its packed slot
>    (`border_x = packed_outer_x + margin_left`, signed). The band packed
>    `952 + 320 > 952` and wrapped the rail onto its own row below.
> 2. **Column text wrapped at the column width, not the content width.** The flat
>    path flows text at the open box's inner width (`rc_box_context` + the block's
>    own cap/centring); the float-band column flowed at the raw column width, so
>    `.main-content{margin-right:320px}` narrowed its box to 632px while its text
>    still wrapped at 952px.

### 7c.1 Founder margins (`[[page_view]]` → `[[render_doc]]` → `[[tab]]`)

The margins the packer needs are the FLOAT FOUNDER's own (the element whose
`float_side` founded the `float_id` group) — not the nearest-hbox insets on the
run (those belong to descendants: `.main-content`'s `margin-right:320px` is
INTERIOR to `.main-wrap` and must never inflate its outer width), and not the
group's common box (same reason). `page_view` holds the founder's resolved style
in hand when it detects the float, so it stamps all four `<length-percentage>`
halves — `float_ml/float_ml_pct/float_mr/float_mr_pct`, signed ints, per-mille
pct — onto `pv_cont_info`, `pv_run` (via `pv_set_float`), and `rd_block`
(structure, carried regardless of `caps.css`, like `float_id`; resolved against
the band width by the painter with `bx_lp_px`). A run with no floated ancestor
carries zeros. `write_view`/`read_view` serialize them appended to block B (same
order both sides, `[[freedom-render-pipeline-ipc]]`); `dom_debug` prints them as
`fml=`/`fmr=` when nonzero.

### 7c.2 Margin-aware packing (pure, `[[flex_layout]]`)

```c
fx_status fx_float_pack_m(const double *width, const int *side,
                          const double *ml, const double *mr, size_t n,
                          double avail, double gap,
                          double *out_x, size_t *out_row);
```

`width[i]` is the BORDER width; `ml[i]`/`mr[i]` the founder margins in px
(signed, same basis — the caller resolved `%` already). Packs the OUTER widths
(`width + ml + mr`, clamped `>= 0`, so a negative margin NARROWS the slot and a
positive one widens it — both per CSS 2.1 §9.5 outer edges) with the v2 cursor
discipline + greedy row wrap, then reports the BORDER x (`packed_outer_x + ml`).
Zero margins are exactly `fx_float_pack_wrap` (locked by test). The lone-float
exclusion edge becomes the outer right (`x + ml + width + mr` for a left float;
symmetric from the right) — with zero margins identical to before.

### 7c.2b Cuanto del porcentaje (`fx_float_pack_mq`, 2026-11-28)

Un porcentaje viaja como **por mil entero**: `16.6666667%` llega como 167 ‰ y seis ítems de la
barra superior de python.org (o seis `col-*-2` de Bootstrap 3) suman 100,2 % de la banda: el sexto
bajaba de fila, en Firefox caben. Cada flotante con ancho `%` declara su **cuanto** (medio por mil
de su base, el máximo error de redondeo) y un ítem sigue cabiendo en la fila mientras lo que se pasa
no supere la SUMA de los cuantos de los ítems de esa fila, él incluido. Un ancho en px tiene cuanto
0: un desborde real sigue bajando de fila.

- **Dado** seis flotantes de 167 ‰ en 940 px **entonces** una sola fila.
- **Dado** siete **entonces** el séptimo baja (el cuanto no absorbe un desborde real).
- **Dado** los mismos anchos sin cuanto **entonces** el sexto baja (comportamiento previo intacto).

### 7c.3 Column content width (`[[browser_ui]]` `layout_float_band`)

Each item's blocks flow at the flat-path width: inside an open box, the box's
inner width via `rc_box_context` (the block's own width cap and `margin:0 auto`
centring still apply through `bx_place(0,0,…)` — re-applying insets would
double-count the box's); at column top level, the block's own `bx_place`
(insets + cap + centring, exactly as `layout_doc`). `si.indent_px`/`si.bg_w`
follow the same rule, so rows report the content width and `text-align` centres
inside the box, not the column. With no inner boxes and no author caps the
computation answers the raw column width — byte-identical.

### 7c.4 Given-When-Then

- **Given** `.main-wrap{width:100%;float:left}` + `.rail-right{width:320px;
  float:left;margin-left:-320px}` in a 952 band, **when** packed, **then** one
  row (`out_row` 0, 0), x = 0 and 632 — the rail's border fills the gap the
  article's `margin-right:320px` reserves (Firefox: left=664 of 984).
- **Given** two 500px floats with `margin-right:100px` on the first in a 1000
  band, **when** packed, **then** two rows — a positive margin WIDENS the slot.
- **Given** zero founder margins, **when** packed with `_m`, **then** byte-equal
  to `fx_float_pack_wrap` (same x, same rows).
- **Given** text inside `.main-content{margin-right:320px}` in a 952 float
  column, **when** flowed, **then** lines wrap at 632, not 952.
- **Given** a page with no float margins, **when** rendered, **then**
  `layout-diff` byte-identical (founder margins are all zero; the inner-width
  computation answers the column width).

### 7c.5 Out-of-flow blocks do not split bands (2026-09-07)

Stage 2d already skips out-of-flow-subtree blocks from FLOW (they are placed by
the positioner), but the float-band detector still ended the band on them: an
empty run riding an absolute box (`float_id = -1`, e.g. a comment bubble's
rotated square inside a rail list item) cut the rail's band on every list item,
so each link laid out as its own full-width band below the previous instead of
one compact rail column. A block that leaves the flow (`block_leaves_flow`,
same predicate) is now skipped by the band EXTENSION scan, by item GROUPING
(flanking same-id groups merge across it), and by the per-item flow loop (which
also closes the double-paint of non-empty OOF content inside float columns —
the tanda-21 absolute-dropdown class). Bands that share no OOF block behave
exactly as before.

- **Given** rail list items each carrying an absolute bubble run, **when** the
  band is detected, **then** the items form ONE band (one rail column), not one
  band per item.
- **Given** a page with no OOF block inside a float band, **when** rendered,
  **then** `layout-diff` byte-identical.

### 7c.5 Out-of-flow blocks do not split bands (2026-09-07)

Stage 2d already skips out-of-flow-subtree blocks from FLOW (they are placed by
the positioner), but the float-band detector still ended the band on them: an
empty run riding an absolute box (`float_id = -1`, e.g. a comment bubble's
rotated square inside a rail list item) cut the rail's band on every list item,
so each link laid out as its own full-width band below the previous instead of
one compact rail column. A block that leaves the flow (`block_leaves_flow`,
same predicate) is now skipped by the band EXTENSION scan, by item GROUPING
(flanking same-id groups merge across it), and by the per-item flow loop (which
also closes the double-paint of non-empty OOF content inside float columns —
the tanda-21 absolute-dropdown class). Bands that share no OOF block behave
exactly as before.

- **Given** rail list items each carrying an absolute bubble run, **when** the
  band is detected, **then** the items form ONE band (one rail column), not one
  band per item.
- **Given** a page with no OOF block inside a float band, **when** rendered,
  **then** `layout-diff` byte-identical.

## 7d. nested pull-up floats — the rail beside the stories (2026-09-07)

> **Status: IMPLEMENTED (`slashdot` 20.70 → 15.51, h_ratio 1.165 → 0.969).**
> The rail now paints beside the stories instead of below them. Two additional
> root causes surfaced and were fixed on top of §7d.1's: each story is a
> single-id band but every keyless inline float (the footer quote, the header
> login bar) of the same band was breaking deferral, and the OOF comment
> badges / "Posted by" bars inside floated stories had no static position so
> they painted at (0,0). The residual col_mae 0.332 is a nav gap and the main
> column ~520px vs Firefox ~654px (the `.main-content{margin-right:320px}`
> reservation half-applies), documented in §7d.5.

### 7d.1 Measured root cause (not a hypothesis)

`slashdot.html`'s rail (`aside#slashboxes.rail-right`, `width:320px`,
`margin-left:-320px`, founder margins cross the pipeline since §7c.1) never
shares a band with the articles, for TWO summed structural reasons measured in
`--dump-dom`/`--dump-layout`:

1. **Cross-band:** the articles are inner floats (`article.grid_24`, one group
   per story) in their own bands; the rail's blocks (`float #67`, `#68`, …)
   arrive dozens of bands later. Sequential bands can never place the rail at
   container top: §7c's packer only pulls WITHIN a band, and the probe
   (`slashdot-cols` 13.41 → 11.03) works precisely because it has NO inner
   floats (one shared band). A pagination band (`« Newer/Older »`, group #6,
   full-width outer) rides WITH the rail's band — so whole-band pull-up would
   teleport the pagination to page top: bands must SPLIT pull-up items
   (outer≤0) from sequential ones.
2. **Nested founders:** the rail's content carries TWO founder levels —
   `#67` blocks stamped with the aside's own `-320` margin (direct content)
   beside `#68` (poll section, an INNER float, no margins). `page_view`
   stamps only the NEAREST founder (`got_float` stops at the first), so the
   GUI cannot see that both live inside the aside's pulled column. Inner
   bands pack at page width instead of the 320px column.

Consequence for the score: stories now wrap at Firefox-exact widths (§7c.3
proven to 1–3px on `story-chain`), bodies break line-for-line with the
reference, yet the page stays +1480px: rail-below (~1200) + pre-existing
broken nav (~250, "nav tosco" debt) + boundary whitespace (pre-existing).

### 7d.2 Design: outermost-founder columns with pull-up placement

Runs/blocks carry the OUTERMOST float founder alongside the nearest:
`float_oid` (group id, -1 = nearest IS outermost), `float_oside`,
`float_oml/oml_pct/omr/omr_pct` (signed halves, for the outer column's pack) —
appended to IPC block B, same order both sides
(`[[freedom-render-pipeline-ipc]]`). `page_view`'s ancestor walk already visits
every ancestor: instead of stopping at the nearest float it keeps the last one
(identical cost). Blocks with `oid == -1` (or `oid == float_id`) behave
EXACTLY as today (gate-safe by construction: stories, probes, all 20 examples
byte-identical).

Layout (`layout_doc` + `layout_float_band`, reused, not forked):

1. **Defer:** bands whose groups carry `oid != id` do not lay out inline;
   their block ranges collect into a deferred column keyed by `oid` (bounded
   map, ≤8 live columns; a ninth flushes the oldest — fail-open, content
   overlaps instead of vanishing, same doctrine as `RC_FLOAT_MAX`).
2. **Flush:** at the next non-float, non-deferred block (or EOF — footer with
   `clear:both` is the canonical trigger), each deferred column lays its
   inner bands with `layout_float_band` at the COLUMN width (320, not page
   width), stacked vertically inside the column (inner bands keep their own
   row discipline; inner margins still apply within).
3. **Pull-up placement:** the column's outer packing uses the OUTER founder's
   margins (`oml/omr`): outer≤0 takes no room (fits any row, §7c.2 rule). Its
   vertical anchor is the in-flow top tracked since §7d.3: the column lands at
   container top beside earlier content instead of below it. `cur_top` becomes
   `max(cur_top, column_bottom)` — page flow never rewinds.
4. **Exclusion:** after placing a pulled column, register its rect as a float
   exclusion (existing `fx_float_rect` machinery), so FOLLOWING content wraps
   below/around it, and LATER fragments of the same column (same x-range)
   stack beneath earlier ones via the overlap rule — no new state.
   Earlier content is untouched (per CSS, later floats never move earlier
   content — this is what makes the design safe to interleave with the
   sequential loop).

### 7d.3 The anchor (measured, not invented)

The pull-up needs the containing block's content top. It is tracked, not
configured: `layout_doc` remembers the bottom of the last non-whitespace,
in-flow, non-OOF block (nav "Search Slashdot" text is the live instance on
slashdot; whitespace-only and float bands never move it; `clear` resets it).
Unset anchor (probe: everything floats) degrades EXACTLY to current behavior
(same-band pack proceeds). No box registry change is required: the anchor is
one scalar plus a per-shared-box direct-mapped table (16 slots, first-wins —
container tops do not move) for nested containers; miss ⇒ old path.

**Floor of the anchor (`defer_anchor_floor`, 2026-12-22).** The last text is not the whole story: a closed bar of
declared height holding only floats (slashdot's topics bar) has a bottom and no text, and the rail was
painted over it. A float is never above the top of its containing block (CSS 2.1 §9.5.1 rule 4) nor above an earlier
block box (rule 5), so before the first waiting column joins, the anchor is raised to the top of the
band's shared box and to the bottom of every closed in-flow, non-floated box of declared height whose parent is open.

**End of a band.** When a float of another wrapper ends the band, the band ends after its last own float:
the out-of-flow blocks and white space before the new float belong to what follows. Counted in, their boxes erased the
band's common box, and the bar's background was opened once per column.

### 7d.4 Given-When-Then (red; implement to green)

- **Given** `slashdot.html`, **when** rendered, **then** the rail paints
  top-right beside story 1 (rail rows at x≈632 from y≈440, as Firefox:
  `aside.rail-right top=8 left=672 of 984`), stories keep their exact widths,
  and the score drops from 20.70 toward ~8 (col_mae 0.30 → <0.10 with no page
  worse). **Result: 15.51, h_ratio 0.969** (rail beside stories; col_mae 0.332
  remains — §7d.5).
- **Given** `slashdot-cols` (no inner floats, anchor unset), **when**
  rendered, **then** byte-identical to §7c (11.03): the new path never fires.
  **Result: 8.65** (better than §7c).
- **Given** a page with no nested float, **when** rendered, **then**
  `layout-diff` byte-identical (no outer founder anywhere ⇒ `defer_split`
  answers inline). **Result: byte-identical across 20 pages.**
- **Given** 9 simultaneous pulled columns, **when** rendered, **then** the
  ninth degrades to sequential flow (bounded map, fail-open, content never
  lost). **Result: `RC_DEFER_COLS` 8 / `RC_DEFER_RANGES` 32 bounds, atomic
  per-band split (all-or-inline).**

### 7d.5 Residuals (honest, measured)

- **Main column width ~520px vs Firefox ~654px.** The `.main-content
  {margin-right:320px}` reservation reaches the story runs only incompletely:
  the width on the story title reads the column's full width, not the
  inset, so the teal header overhangs right. The margin box (#51) does open in
  the deferred column (fixed), but the runs' own `box_r` does not carry it
  (deliberate single-application: the box owns its margin), so the flat text
  path wraps at ~544px instead of ~654px across the several inset chains. A
  follow-up is to reconcile the column context once and flow all inner bands
  inside it rather than re-deriving the width per range.
- **Rail col_mae 0.332.** The rail lands at y≈338 (below the header that the
  deferred flush's first-row packing cannot pull above) and its boxes are a
  few px off Firefox; the nav "Search Slashdot" (key 1) and the login bar
  (keys 4/5) are single-level floats that now defer alongside the nested ones,
  changing their previous inline placement.
- **`story-chain` short (0.728).** The probe's story images are OOF (absolute
  thumb), so `--images` leaves them out of flow here while Firefox's reference
  keeps them — a harness/doctrine difference, not an engine regression.

### 7d.6 Pulled-column origin: the founder margin applied twice (2026-09-11)

> **Status: IMPLEMENTED.** A pulled column whose founder carries a left margin
> (the holy-grail rail: `width:320px; margin-left:-320px`) painted its text one
> margin too far left: the inner band pack applies every item's margin
> (`border = packed_outer + ml`, §7c.2) AND the flush shifted rows by the
> already-margin-inclusive border x. Measured on a minimal nested probe
> (outer float + inner floats + pulled rail): stories at x=0 w=680 correct,
> rail text at x=360 instead of Firefox's 680.

Two shifts compose in the deferred column, and they must agree on the origin:

- the inner band (`layout_float_band`) lays each item at its BORDER x,
  margins included (`outx = packed_outer + ml`: −320 for the rail's own
  item);
- the flush (`defer_flush`) shifts rows by `colx`, which §7c.2 also defines as
  the BORDER x (680 for the rail: `packed_outer + ml` again).

So the founder margin is spent twice (−320 + 680 = 360). Boxes do not suffer
it: they open on the outer state at the border origin already. The exclusion
edge never suffered it either: it is outer-based by construction
(`colx − oml` / `colx + colw + omr`).

The fix zeroes the founder margin inside the inner pack, for the founder's
own item only and only when it is the band's sole item: `layout_float_band`
takes the column key plus the founder's raw margin halves, and a lone item
whose group id IS the key packs margin-free (the flush already spent those
margins placing the column at its border x). Siblings keep their margins:
with company the margins place items relatively, and zeroing them repacked
slashdot's poll section wrong (measured: +1.06, reverted to the scoped form).
Nested items (their own id under the key) keep their own margins for
relative placement — zeroing theirs too packed the poll section at +320 the
wrong way, measured and reverted. With zero founder margins, or outside a
deferred column, the subtraction is zero and the pack is byte-identical.

**Given** a nested holy-grail (outer `float:left;width:100%` founder, inner
`float:left;width:100%` stories, `float:left;width:320px;margin-left:-320px`
rail), **when** rendered, **then** rail text rows sit at x=680 w=320 (Firefox:
left=680 w=320) and story rows at x=0 w=680 (Firefox: left=0 w=680).
**Given** zero founder margins, **when** rendered, **then** `layout-diff`
byte-identical (the correction is zero).

## 8. Errors

No new status codes. `css`/`page_view`/`render_doc`/`tab` keep their existing tables;
malformed author CSS was already dropped fail-closed by `css` before reaching here.
`fx_float_pack` returns `FX_ERR_NULL_ARG` (NULL with `n > 0`) / `FX_ERR_RANGE`
(`n > FX_MAX_ITEMS`, negative `avail`/`gap`) and writes nothing on error.

## Cierre de línea antes de terminar un contexto de float (2026-09-29)

Al empezar la **siguiente** banda flotante (o un contenedor flex/grid), la línea todavía
abierta al lado del float anterior se cierra **en su propio top** antes de
`rc_float_clear`. Limpiar primero movía el cursor al fondo del float y la línea se
asentaba ahí: cada línea de autor de lobste.rs caía 25 px por debajo de su votador.

Un contenedor cuyos runs viven TODOS en un mismo float está dentro de ese float
(`runs_share_float`): lo maqueta la banda flotante, que ya recursa en contenedores
anidados. Un float que es ítem flex tiene hermanos fuera de él y sigue la rama de
contenedor (un ítem flex ignora `float`).


Acotado a contenedores que aportan **texto en flujo**: un float que es él mismo un flex
sin contenido en flujo (solo hijos absolutos) sigue la rama de contenedor. Motivo
medido (WPT `flex-abspos-staticpos-*`, 3 regresiones revertidas): el `clear` de un
`<br style="clear:both">` no viaja en ningún run (el `<br>` no es el bloque del run), así
que la banda juntaba en una fila floats que Firefox separa. **Brecha abierta:** `clear`
sobre `<br>`.

## Flotantes dentro de ítems flex/grid y ancho del fundador (tanda 44, 2026-10-17)

- Un flotante cuyo fundador vive DENTRO de un ítem (no es el ítem: `float` no
  aplica a un ítem flex) se maqueta como banda en el flujo del ítem, y el texto del
  ítem lo rodea (pool.ntp.org: "Active Servers" a la derecha del texto, 9.12 → 1.38).
- La raíz de un contenedor dentro de la columna se busca solo DENTRO del flotante
  (`root_cont_in`): subir hasta el shell de la página re-maquetaba el flotante sin fin.
- La banda de un ítem no reabre cajas por encima del ítem (`fstop`): un envoltorio
  `height:100%` reabierto empujaba todo un viewport hacia abajo.
- Ancho de un flotante solitario: el `width` PROPIO del fundador
  (`pv_run.float_w`); si es `auto`, shrink-to-fit del contenido (contenedores
  internos medidos con `nested_cont_basis`) + padding/borde del fundador, acotado
  por su `max-width`; dentro de la columna la caja del fundador ocupa la columna
  (`rc_state.col_founder_box`) sin reaplicar márgenes ni anchos.
- Pintado: las bandas de fondo de fila se pintan en una pasada previa
  (`ROW_PAINT_BAND`) para que los fondos de bloque queden DEBAJO de los flotantes
  (CSS 2.1 Apéndice E).
- Residual: las figuras de wikipedia salen ~8 px más anchas que en Firefox.

## Tanda 51 — el ancho de un flotante anidado es parte de su flotante contenedor

**Dado** `nav{float:right;width:30%}` que contiene `form{float:left;width:50%}` y
`ul{float:right;width:50%}`, **cuando** se maqueta, **entonces** cada hijo mide 15 % de la
banda (150 de 1000 px), no 50 % de la página: un `%` es parte de su bloque contenedor
(CSS 2.1 §10.2), y el contenedor de un flotante anidado es el flotante exterior.

- El flotante exterior suele no tener ningún run propio (solo hijos flotantes), así que su
  `width` viaja en los runs anidados: `pv_run.float_ow/float_ow_pct` (mitades de la
  `<length-percentage>`), refrescado por cada ancestro flotante igual que `float_oid`, y
  plegado a 0 cuando el flotante más cercano ES el más externo. Cruza el IPC (`b[67]`,
  `b[68]`, `TAB_WIRE_B_N` 69).
- Banda de varios flotantes (`layout_float_band`): la base de `%` de un grupo anidado es
  `float_ow`; **dentro de la columna del exterior** (`founder_key == float_oid`) `ctx_w` YA es
  esa columna y no se reaplica (reaplicarla dio 15 % de 30 %).
- Columna diferida (`defer_flush`): el ancho de la columna sale de `float_ow` cuando el
  fundador no tiene runs propios, y la caja común de la banda que lleva ese mismo ancho es el
  fundador (`col_founder_box`): llena la columna en vez de resolver su 30 % contra ella.
- Sonda `float-pair-inline-rows`; test `test_dump_layout_nested_float_pct_is_share_of_outer`.
- Abierto: la base de un `%` de flotante ignora el padding del `body` (974 vs 1000: la barra
  de slashdot mide 674 donde Firefox da 682) y un contenedor de alto fijo que solo tiene
  flotantes empuja el flujo hasta el fondo del flotante más alto.

## 7e. Tanda 52 additions (Slashdot real GUI)

- `pv_run.float_obox`: box id of the OUTERMOST float founder; a nested float's `%` resolves against `float_ow` unless it is the founder itself.
- Consecutive floats whose boxes hang from different wrapper boxes break the band (`band_parent_box`).
- A lone float whose founder box sits in a wrapper with a declared height uses that wrapper as the shared context.
- `position:relative` offsets move the box content (`rc_open_box.rel_dx/rel_dy`).
- A declared height ends the box: overflowing content no longer pushes the cursor (CSS 2.1 10.6.3), unless pulled columns were placed inside it (`defer_mark`).
- Out-of-flow runs do not contribute to a float's preferred width.
- An empty in-flow spacer with a declared height anchors the pull-up (`anchor_top`).

## 7f. Tanda 84 — barras de navegación de flotantes (Bootstrap 3, telegram)

El patrón `ul.navbar-right{float:right}` + `li{float:left}` + `a{display:block;padding}`
(toda barra pre-flex) salía con las etiquetas comprimidas, apiladas y a la izquierda.
Cinco causas, todas medidas con sondas contra Firefox:

1. **Un flotante ES una caja** (CSS 2.1 §9.5, raíz de su BFC). `page_view` registra caja
   para todo elemento con `float:left|right`, decorado o no: sin ella el shrink-to-fit no
   sabía dónde terminaba el flotante.
2. **El shrink-to-fit cuenta las cajas interiores**: `float_group_pref_w` suma
   `item_inner_inset` (padding+borde entre el texto y el fundador), la misma regla que ya
   usaban los ítems flex. Antes cada etiqueta perdía exactamente su padding.
3. **Un átomo inline vacío con tamaño cuenta en la medición** (`empty_atom_outer_w` en
   `measure_item_w_at`): el icono de 21 px antes de "Follow on X" partía la etiqueta.
4. **Fundador exterior hecho solo de flotantes** (`defer_col_shrink_w`): su columna mide la
   SUMA de los anchos externos de sus flotantes (+ sus bordes), con su contenido directo
   (el `::before` de un clearfix) como mínimo; un `%` en los hijos cae al ancho completo
   (sería cíclico). Si todos los fundadores están completos en la banda y sin margen
   negativo, la banda se coloca en la pluma (`rc_defer.flush_now`), **nunca** por encima de
   un bloque anterior (§9.5.1 regla 5). "Completo" = el fundador no tiene runs fuera de la
   banda (antes: "tiene contenido directo Y anidado", que excluía justo este caso).
5. **Dentro de un `position:fixed`**: los runs OOF no llevan `block_break` (no deben cortar el
   flujo principal), y la supresión de texto en blanco usaba ese mismo flag: el `\n` entre
   las dos `ul` partía la banda. Ahora usa `starts_block` crudo. Y `float_group_pref_w`
   pregunta `block_leaves_flow` (relativo al flujo medido), no el flag `oof` crudo, que en
   la sub-maquetación de un `fixed` es verdadero para todo su propio contenido.

Además: un contenedor flex cuyo único contenido son átomos (icono+caret de un toggle) dentro
de un flotante pertenece a la banda (`runs_share_float`), y la caja común de una columna
diferida nunca queda DENTRO del flotante interno (aplicaba el padding del `a` dos veces).

Tests (rojo verificado con el binario de HEAD): `test_dump_layout_float_items_hold_inner_padding`,
`..._nested_float_navs_share_a_line`, `..._fixed_header_float_navs`, `..._float_counts_icon_atom`.
Paridad 88.90 → 86.88 (telegram −0.97, slashdot −0.57, ntp −0.49; ninguna peor salvo ddg
+0.04, cuyo formulario queda MÁS cerca de Firefox). GUI telegram 161 → 110 ms.


## 8. Tanda 88 (2026-11-13): bloque contenedor del flotante y `max-width`

- **Dado** un flotante con caja propia dentro de un envoltorio, **cuando** se abre su
  banda, **entonces** las cajas por encima de la del fundador son el contexto compartido
  de la banda (`band_shared_box`) y se abren ANTES de la columna, tenga o no altura
  declarada el envoltorio: son la cadena de bloques contenedores del flotante (CSS 2.1
  §10.1). Antes solo valía para un envoltorio con `height`; con `div{width:600px}` el
  flotante se medía contra la página (x=942 en vez de 542) y la caja del padre tomaba el
  ancho de la columna.
- **Dado** un flotante sin `width` y con `max-width`, **entonces** el `max-width` es el
  TECHO de su ancho shrink-to-fit (CSS 2.1 §10.4), nunca su ancho ni un piso: solo un
  `width` declarado dimensiona la columna. Lo mismo en `open_box` para toda caja que
  encoge al contenido.
- Sonda: `tests/parity/pages/float-narrow-parent.html`.

## 9. Tanda 126 (2026-12-14): altura que contiene flotantes y anchos ajenos

- **Dado** un bloque que es un contexto de formato (`overflow` ≠ visible, `inline-block`, ítem flex/grid,
  fuera de flujo), **o** cuyo último hijo en flujo limpia (`:after{display:block;clear:both}`,
  `<hr style=clear:both>`), **entonces** llega hasta el borde inferior de sus flotantes (CSS 2.1 §10.6.7,
  §9.5.2): `pv_box_def.holds_floats`, aplicado al cerrar la caja. Un flotante nunca lo lleva: su altura es
  de su banda y empujaría el flujo.
- **Dado** un flotante dentro de `div{width:300px}`, **entonces** esos 300 px son su ancho DISPONIBLE, no el
  suyo (`run_width_in_float`): antes ocupaba la línea entera y quedaba a la izquierda.
- **Dado** un flotante `auto` que baja de línea, **entonces** conserva su ancho shrink-to-fit acotado por el
  contenedor, no por el hueco que dejaron los anteriores (`<select>` de 1 px).
- **Dado** un flotante anidado en una columna con margen negativo, **entonces** se coloca en su columna
  (`float_in_pulled_column`; barra lateral de Slashdot).
- Sondas: `float-holds`, `slashdot`. Test: `test_build_holds_floats_flag`.

## Un flotante no mueve el flujo (tanda 142, 2026-12-22)

CSS 2.1 §9.5: un flotante está fuera del flujo, así que el bloque que lo sigue empieza donde habría
empezado sin él y sus líneas se acortan.

- Dado un flotante solo (sin otro flotante al lado con el que formar banda), cuando se cierra su
  banda, entonces la posición del flujo y el margen inferior pendiente son los de antes; sus propios
  márgenes no colapsan con los del flujo y el inferior forma parte de la exclusión.
- Dado un flotante con `clear` bajo otro que sigue vivo, entonces el nuevo se coloca debajo y las
  dos exclusiones conviven: el texto que sigue al primero sigue empezando a su altura.
- Dado un bloque con `clear` detrás, entonces baja hasta el fondo de todas las exclusiones.

`band_is_one_float` y `float_goes_under` (`gui/bui_oof.c`); `test_float_leaves_the_flow_where_it_was`.

## Tanda 145c — contextos al lado de un flotante (2026-12-22)

Una exclusión por flotante, no una por banda: `layout_float_band` registra cada uno con su propio alto,
hasta `RC_FLOAT_MAX`. El ancho declarado de un flotante es el de su caja de CONTENIDO salvo
`box-sizing: border-box`.

- Dado un flotante vivo y una tabla, un contenedor flex/grid o una caja con `overflow` distinto de
  `visible`, entonces la caja se coloca a su lado con el ancho que queda (CSS 2.1 §9.5); si su ancho
  declarado, o el min-content de sus columnas, no cabe, baja hasta el primer sitio donde cabe
  (`rc_float_next`). Sin caja propia lo hace `float_room`.
- Dada una de esas cajas ya abierta, entonces los flotantes de fuera no existen para su contenido
  (`rc_state.float_base`): ni acortan sus líneas ni los limpia un `clear` de dentro (`opens_bfc` cubre el
  bloque que la abre).
- Dado un bloque con `clear`, entonces las cajas que no lo contienen se cierran ANTES del salto: el espacio
  no es alto de ellas. `clear` se aplica una vez, en el primer run de su bloque (`pv_clear_pass`).
- Dada una línea que se abre junto a flotantes, entonces se prueba con su alto real (`rc_state.probe_h`).
- Dado un elemento en línea flotado (`<button>`, `<a>`), entonces es un bloque (§9.7): los márgenes
  verticales de su texto son los suyos, nunca los del párrafo en que flota.
- Dada una tabla flotada, entonces mide sus columnas con bordes y relleno de celda aunque su rejilla no
  tenga caja propia (`cont_element_box`).

Abierto: el margen superior de un padre cuyo primer hijo es un flotante queda 6–10 px corrido.
Tests: `tests/test_flow_details.c` (rojo comprobado con el binario anterior).

## `clear` en un `::before` o un `<br>` (`clear_before`, tanda 158)

El elemento que limpia puede no generar caja (`<br clear=all>`, `::before{clear:both}` vacío): el
primer run que lo sigue lleva `clear_before` y la línea baja bajo los flotantes de ese lado antes de
abrirse (CSS 2.1 §9.5.2). **Dado** un flotante de 100 px y `<br style=clear:left>texto` ⇒ el texto
empieza en y=100.

## 7e. Un flotante que contiene flotantes (tanda 159)

`float_place_whole` (gui/bui_bfc.c) coloca con las reglas de CSS 2.1 §9.5.1 el flotante exterior completo:
su contenido es un contexto de formato (`layout_bfc`), queda a la altura del flujo o por debajo de lo que
limpia, a la primera altura donde cabe, y el flujo sigue donde estaba, con las líneas a su lado.
- **DADO** `table{float:right}` con un icono `float:right` en una celda **ENTONCES** el párrafo que sigue
  corre a su izquierda, y la siguiente tabla con `clear:right` empieza en su borde inferior.
- La vía de columnas diferidas (§7d) queda para lo que no es un flotante completo: el que sigue en otra parte
  de la página, o una banda con márgenes negativos (el raíl «santo grial»).
- Un contenedor flex/grid/tabla cuyos ítems contienen flotantes está dentro del flotante exterior si su caja
  lo está (`cont_in_outer_float`); antes se maquetaba como si no flotara.

## Tanda 160

- Un `::before` en bloque (o `table`) que limpia y no muestra nada pone `clear_before` en el primer run que le sigue
  (`pv_clear_gap_before`). Uno en línea, fuera de flujo o ítem flex/grid no limpia.
- La caja compartida de una banda nunca es la de uno de sus flotantes (`band_shared_box`): dado `<img float>` sin caja y
  un `<div float>` de varias líneas, entonces la imagen no se maqueta dentro del `<div>` (cabecera de sqlite.org).

## 7f. Banda mixta de flotantes y flotante vacío (tanda 161)

`float_place_whole` solo coloca la banda entera cuando TODOS sus bloques tienen el mismo fundador
exterior (`e == j`). Si la banda mezcla fundadores —un `float:left` que contiene flotantes y un
`float:right` hermano—, se deja entera a `defer_split`/`layout_float_band`: consumir solo el primer
grupo dejaba al hermano en una banda nueva, que limpia los flotantes vivos y lo baja debajo de la
primera.

Un flotante `width:auto` sin contenido en flujo ni padding/borde (hijos `display:none`) mide **0**
(CSS 2.1 §10.3.5), no 1 px: el piso de 1 px hacía que el siguiente flotante no cupiera en una fila
de ancho exacto y bajara de línea.

- **DADO** un `float:left` de 144 px con dos flotantes de 48 px, uno vacío `auto` y otro de 48 px
  **ENTONCES** los cuatro caben en una fila (`x = 0, 48, 96, 96`, `total_h = 20`).
- **DADO** un `float:left` de 60 px de alto que contiene flotantes y un `float:right` hermano
  **ENTONCES** el hermano queda en la misma fila (`x = 292, top = 8`), no debajo.

Tests: `test_dump_layout_float_holding_floats_beside_sibling_float`,
`test_dump_layout_empty_auto_float_has_zero_width` (`tests/test_freedom.c`).
