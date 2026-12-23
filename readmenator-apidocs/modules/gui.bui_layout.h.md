# `gui/bui_layout.h`

> Source: [gui/bui_layout.h:1](../../gui/bui_layout.h#L1) | language `h` | coverage 54.7% | [API index](../index.md)

## Contents

- **Structs:** [`rc_frag`](#rc_frag), [`rc_view`](#rc_view), [`rc_row`](#rc_row), [`rc_box`](#rc_box), [`rc_oof_sub`](#rc_oof_sub), [`rc_table_ctx`](#rc_table_ctx), [`rc_grow_item`](#rc_grow_item), [`rc_grow_cont`](#rc_grow_cont), [`rc_layout`](#rc_layout), [`rc_oof_sub`](#rc_oof_sub), [`rc_open_box`](#rc_open_box), [`rc_ibox`](#rc_ibox), [`rc_state`](#rc_state), [`rc_ext`](#rc_ext), [`item_sides`](#item_sides), [`rc_defer_col`](#rc_defer_col), [`rc_defer`](#rc_defer), [`bui_mask_ctx`](#bui_mask_ctx), [`screen_flow_ctx`](#screen_flow_ctx), [`png_flow_ctx`](#png_flow_ctx), [`frag_hit`](#frag_hit), [`frame_tgt`](#frame_tgt), [`freebug_window`](#freebug_window)
- **Enums:** [`rc_rowkind`](#rc_rowkind)
- **Type Aliases:** [`font_size`](#font_size), [`on`](#on), [`kind`](#kind), [`h`](#h), [`cid`](#cid), [`noof`](#noof), [`cont_id`](#cont_id), [`block_id`](#block_id), [`col_founder_box`](#col_founder_box), [`family`](#family), [`key`](#key), [`col`](#col), [`node`](#node)
- **Functions:** [`rc_layout_reset`](#rc_layout_reset), [`rc_state_reset`](#rc_state_reset), [`it`](#it)
- **Macros:** [`RC_TABLE_SOLVED_N`](#rc_table_solved_n), [`RC_IBOX_MAX`](#rc_ibox_max), [`RC_BOX_STACK_MAX`](#rc_box_stack_max), [`RC_FLOAT_MAX`](#rc_float_max), [`RC_FLOAT_FIT_MIN`](#rc_float_fit_min), [`RC_FLOAT_STRUT`](#rc_float_strut), [`RC_GLUE_TAIL_MAX`](#rc_glue_tail_max), [`FLEX_MEASURE_W`](#flex_measure_w), [`FLEX_MIN_MEASURE_W`](#flex_min_measure_w), [`BALANCE_MAX_LINES`](#balance_max_lines), [`RC_ATOM_SCAN`](#rc_atom_scan), [`RC_COL_FREE_MAX`](#rc_col_free_max), [`RC_MAX_OUT_OF_FLOW`](#rc_max_out_of_flow), [`RC_OOF_PENDING`](#rc_oof_pending), [`RC_DEFER_COLS`](#rc_defer_cols), [`RC_DEFER_RANGES`](#rc_defer_ranges), [`RC_DEFER_BAND_RUNS`](#rc_defer_band_runs), [`RC_IBOX_ALIGN_SLACK`](#rc_ibox_align_slack), [`BUI_CONIC_SLICES`](#bui_conic_slices), [`ROW_PAINT_ALL`](#row_paint_all), [`ROW_PAINT_BAND`](#row_paint_band), [`ROW_PAINT_CONTENT`](#row_paint_content), [`OV_MAX_DEPTH`](#ov_max_depth), [`PDF_PAGE_W`](#pdf_page_w), [`PDF_MARGIN`](#pdf_margin), [`PNG_PAGE_W`](#png_page_w), [`PNG_MARGIN`](#png_margin), [`FRAME_BOX_MAX`](#frame_box_max), [`BOX_HIT_MAX`](#box_hit_max), [`FBW_W`](#fbw_w), [`FBW_HEADER`](#fbw_header), [`FBW_TABBAR`](#fbw_tabbar), [`FBW_TOP`](#fbw_top), [`FBW_TAB_PAD`](#fbw_tab_pad), [`FBW_PAD`](#fbw_pad), [`FBW_LINE`](#fbw_line), [`FBW_GUTTER`](#fbw_gutter), [`FBW_MIN_SPLIT`](#fbw_min_split), [`FBW_MAX_SPLIT`](#fbw_max_split), [`FBW_COPY_BTN_W`](#fbw_copy_btn_w), [`TIMING_QUIET_MS`](#timing_quiet_ms), [`GUI_EVAL_DEFAULT_AFTER_MS`](#gui_eval_default_after_ms)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class font_size
    <<type_alias>> font_size
    class rc_frag
    <<struct>> rc_frag
    class rc_rowkind
    <<enum>> rc_rowkind
    class on
    <<type_alias>> on
    class rc_view
    <<struct>> rc_view
    class kind
    <<type_alias>> kind
    class rc_row
    <<struct>> rc_row
    class h
    <<type_alias>> h
    class rc_box
    <<struct>> rc_box
    rc_box : smaller()
    class rc_oof_sub
    <<struct>> rc_oof_sub
    class cid
    <<type_alias>> cid
    class rc_table_ctx
    <<struct>> rc_table_ctx
    class noof
    <<type_alias>> noof
    class rc_grow_item
    <<struct>> rc_grow_item
    class cont_id
    <<type_alias>> cont_id
    class rc_grow_cont
    <<struct>> rc_grow_cont
    class rc_layout
    <<struct>> rc_layout
    class rc_oof_sub
    <<struct>> rc_oof_sub
    class block_id
    <<type_alias>> block_id
    class rc_open_box
    <<struct>> rc_open_box
    class rc_ibox
    <<struct>> rc_ibox
    class col_founder_box
    <<type_alias>> col_founder_box
    class rc_state
    <<struct>> rc_state
    class family
    <<type_alias>> family
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_layout_h__RC_FLOAT_STRUT(["RC_FLOAT_STRUT"])
    n_gui_bui_docflow_c__margin["bui_docflow.margin"]
    n_src_dnr_regex_c__greedy["dnr_regex.greedy"]
    n_gui_bui_layout_h__RC_DEFER_RANGES(["RC_DEFER_RANGES"])
    n_src_pv_inline_c__margins["pv_inline.margins"]
    n_gui_bui_layout_h__RC_FLOAT_STRUT -.-> n_gui_bui_docflow_c__margin
    n_gui_bui_layout_h__RC_FLOAT_STRUT -.-> n_src_dnr_regex_c__greedy
    n_gui_bui_layout_h__RC_DEFER_RANGES -.-> n_src_pv_inline_c__margins
```

## Structs

<a id="rc_frag"></a>

### `rc_frag`

`struct` | [gui/bui_layout.h:25](../../gui/bui_layout.h#L25)

```c
typedef struct rc_frag
```

---

<a id="rc_view"></a>

### `rc_view`

`struct` | [gui/bui_layout.h:100](../../gui/bui_layout.h#L100)

```c
typedef struct rc_view { int on; double top, bottom; } rc_view;
```

The part of the layout the scroll containers around something leave in sight (on = 0: no limit).

---

<a id="rc_row"></a>

### `rc_row`

`struct` | [gui/bui_layout.h:102](../../gui/bui_layout.h#L102)

```c
typedef struct rc_row
```

---

<a id="rc_box"></a>

### `rc_box`

`struct` | [gui/bui_layout.h:134](../../gui/bui_layout.h#L134)

```c
typedef struct rc_box
```

One painted block box (Hito 23b-8 Step C): a border-box rectangle in layout space with its author decoration, painted behind the rows it encloses.

Built from a maximal run of rd_blocks sharing one block_id. block_id is stamped at open_box time so position_doc can map an in-flow rc_box back to its pv_box_def (and the resolved out-of-flow rect to the right ancestor).

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`smaller`](#rc_box-smaller) | method |  |

<a id="rc_box-smaller"></a>

#### `rc_box.smaller`

`method` | [gui/bui_layout.h:168](../../gui/bui_layout.h#L168)

```c
* size when the content is smaller (height) or wider (min-width);
```

**Returns:** `* size when the content is`

---

<a id="rc_oof_sub"></a>

### `rc_oof_sub`

`struct` | [gui/bui_layout.h:209](../../gui/bui_layout.h#L209)

```c
struct rc_oof_sub;
```

---

<a id="rc_table_ctx"></a>

### `rc_table_ctx`

`struct` | [gui/bui_layout.h:213](../../gui/bui_layout.h#L213)

```c
typedef struct rc_table_ctx
```

The column tracks of the table being laid out row-chunk by row-chunk (layout_table): layout_container reads them instead of sizing the tracks of each chunk on its own.

---

<a id="rc_grow_item"></a>

### `rc_grow_item`

`struct` | [gui/bui_layout.h:224](../../gui/bui_layout.h#L224)

```c
typedef struct rc_grow_item
```

The items of a flex container as its layout left them, for grow_container (bui_grow.c).

---

<a id="rc_grow_cont"></a>

### `rc_grow_cont`

`struct` | [gui/bui_layout.h:236](../../gui/bui_layout.h#L236)

```c
typedef struct rc_grow_cont
```

---

<a id="rc_layout"></a>

### `rc_layout`

`struct` | [gui/bui_layout.h:246](../../gui/bui_layout.h#L246)

```c
typedef struct rc_layout
```

---

<a id="rc_oof_sub"></a>

### `rc_oof_sub`

`struct` | [gui/bui_layout.h:326](../../gui/bui_layout.h#L326)

```c
typedef struct rc_oof_sub
```

One out-of-flow subtree's own layout and where it lands on the page.

---

<a id="rc_open_box"></a>

### `rc_open_box`

`struct` | [gui/bui_layout.h:336](../../gui/bui_layout.h#L336)

```c
typedef struct rc_open_box
```

Box engine (Hito 23b-8 Step D): one entry of the open-box stack.

A box's content rect (inner_left/inner_w) is the coordinate context its children (text or nested boxes) are placed in; bl/br/pb/bb are its borders/bottom-padding reserved geometry; box_idx points at the rc_box rect being measured.

---

<a id="rc_ibox"></a>

### `rc_ibox`

`struct` | [gui/bui_layout.h:399](../../gui/bui_layout.h#L399)

```c
typedef struct rc_ibox
```

One inline-level box of the open line (see rc_state.ibx).

---

<a id="rc_state"></a>

### `rc_state`

`struct` | [gui/bui_layout.h:458](../../gui/bui_layout.h#L458)

```c
typedef struct rc_state
```

---

<a id="rc_ext"></a>

### `rc_ext`

`struct` | [gui/bui_layout.h:580](../../gui/bui_layout.h#L580)

```c
typedef struct rc_ext
```

Author text-presentation extensions for a block, derived from its rd_block (already gated by caps.css upstream) and handed to flow_text.

---

<a id="item_sides"></a>

### `item_sides`

`struct` | [gui/bui_layout.h:623](../../gui/bui_layout.h#L623)

```c
typedef struct item_sides
```

Padding + border edges (px) of a flex/grid item's ROOT box, plus that box's index (-1 when the item carries none: table cells, author CSS off).

Extracted so the auto-basis measuring pre-pass and the flow loop below cannot drift on what an item's content inset is.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`mr`](#item_sides-mr) | type_alias | Padding + border edges (px) of a flex/grid item's ROOT box, plus that box's index (-1 when the item carries none: table cells, author CSS off). |

<a id="item_sides-mr"></a>

#### `item_sides.mr`

`type_alias` | [gui/bui_layout.h:623](../../gui/bui_layout.h#L623)

```c
typedef struct item_sides { double ml, mr;
```

Padding + border edges (px) of a flex/grid item's ROOT box, plus that box's index (-1 when the item carries none: table cells, author CSS off).

Extracted so the auto-basis measuring pre-pass and the flow loop below cannot drift on what an item's content inset is.

---

<a id="rc_defer_col"></a>

### `rc_defer_col`

`struct` | [gui/bui_layout.h:688](../../gui/bui_layout.h#L688)

```c
typedef struct rc_defer_col
```

Deferred pull-up float columns (spec/float.md §7d.2-7d.3).

A float band whose groups live inside an OUTER float founder (the rail's inner poll section, the stories inside .main-wrap) cannot be placed by the sequential band loop: its outer column never shares a band with the earlier content it must sit beside. Such bands defer: their block ranges collect into a column keyed by the outermost founder id, and the column is placed (beside earlier content, at the tracked anchor) at the next in-flow, non-deferred block or EOF. Everything is bounded static storage; every overflow degrades to the old inline path (fail-open: content overlaps or stacks instead of vanishing). With no nested float in the document the map * stays empty and every band lays out exactly as before. define RC_DEFER_COLS 8 define RC_DEFER_RANGES 32

---

<a id="rc_defer"></a>

### `rc_defer`

`struct` | [gui/bui_layout.h:695](../../gui/bui_layout.h#L695)

```c
typedef struct rc_defer
```

---

<a id="bui_mask_ctx"></a>

### `bui_mask_ctx`

`struct` | [gui/bui_layout.h:745](../../gui/bui_layout.h#L745)

```c
typedef struct bui_mask_ctx
```

What the mask builder may need besides the box itself: the layout (to find the box that DECLARED an inherited mask) and the document (its box defs).

Either may be NULL.

---

<a id="screen_flow_ctx"></a>

### `screen_flow_ctx`

`struct` | [gui/bui_layout.h:758](../../gui/bui_layout.h#L758)

```c
typedef struct screen_flow_ctx
```

The interactive painter's in-flow context: everything paint_structured has resolved that the in-flow pass needs, so the normal pass and each deferred subtree pass (see paint_positioned_layer) run the SAME code.

---

<a id="png_flow_ctx"></a>

### `png_flow_ctx`

`struct` | [gui/bui_layout.h:797](../../gui/bui_layout.h#L797)

```c
typedef struct png_flow_ctx
```

The headless PNG painter's in-flow context, shared by the normal pass and the deferred-subtree passes.

---

<a id="frag_hit"></a>

### `frag_hit`

`struct` | [gui/bui_layout.h:812](../../gui/bui_layout.h#L812)

```c
typedef struct frag_hit
```

---

<a id="frame_tgt"></a>

### `frame_tgt`

`struct` | [gui/bui_layout.h:821](../../gui/bui_layout.h#L821)

```c
typedef struct frame_tgt
```

The live frame under window point (px, py), with the mapping to its frame-local coordinates and the node there.

0 when the point is not on a frame box.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`uid`](#frame_tgt-uid) | type_alias | The live frame under window point (px, py), with the mapping to its frame-local coordinates and the node there. |

<a id="frame_tgt-uid"></a>

#### `frame_tgt.uid`

`type_alias` | [gui/bui_layout.h:821](../../gui/bui_layout.h#L821)

```c
typedef struct frame_tgt { uint32_t uid;
```

The live frame under window point (px, py), with the mapping to its frame-local coordinates and the node there.

0 when the point is not on a frame box.

---

<a id="freebug_window"></a>

### `freebug_window`

`struct` | [gui/bui_layout.h:850](../../gui/bui_layout.h#L850)

```c
struct freebug_window
```

---

## Enums

<a id="rc_rowkind"></a>

### `rc_rowkind`

`enum` | [gui/bui_layout.h:97](../../gui/bui_layout.h#L97)

```c
typedef enum rc_rowkind { RC_TEXT = 0, RC_IMAGE, RC_INPUT, RC_VIDEO, RC_SVG } rc_rowkind;
```

---

## Type Aliases

<a id="font_size"></a>

### `font_size`

`type_alias` | [gui/bui_layout.h:24](../../gui/bui_layout.h#L24)

```c
typedef struct rc_frag { double x, width, font_size;
```

The content area paints an rd_doc (the same structured document the headless mode prints): headings, paragraphs and inline links flow word-by-word into lines, the image-tracking warning is a banner, and each image is a bordered placeholder showing its render_policy decision.

Layout runs once per frame into transient arrays so vertical scrolling can be a smooth pixel offset over the real total height. This is visual-only (no headless test) but compiles under the same hardened flags.

---

<a id="on"></a>

### `on`

`type_alias` | [gui/bui_layout.h:100](../../gui/bui_layout.h#L100)

```c
typedef struct rc_view { int on;
```

The part of the layout the scroll containers around something leave in sight (on = 0: no limit).

---

<a id="kind"></a>

### `kind`

`type_alias` | [gui/bui_layout.h:101](../../gui/bui_layout.h#L101)

```c
typedef struct rc_row { rc_rowkind kind;
```

---

<a id="h"></a>

### `h`

`type_alias` | [gui/bui_layout.h:134](../../gui/bui_layout.h#L134)

```c
typedef struct rc_box { double x, top, w, h;
```

One painted block box (Hito 23b-8 Step C): a border-box rectangle in layout space with its author decoration, painted behind the rows it encloses.

Built from a maximal run of rd_blocks sharing one block_id. block_id is stamped at open_box time so position_doc can map an in-flow rc_box back to its pv_box_def (and the resolved out-of-flow rect to the right ancestor).

---

<a id="cid"></a>

### `cid`

`type_alias` | [gui/bui_layout.h:213](../../gui/bui_layout.h#L213)

```c
typedef struct rc_table_ctx { int cid;
```

The column tracks of the table being laid out row-chunk by row-chunk (layout_table): layout_container reads them instead of sizing the tracks of each chunk on its own.

---

<a id="noof"></a>

### `noof`

`type_alias` | [gui/bui_layout.h:224](../../gui/bui_layout.h#L224)

```c
typedef struct rc_grow_item { size_t row0, nrow, box0, nbox, oof0, noof;
```

The items of a flex container as its layout left them, for grow_container (bui_grow.c).

---

<a id="cont_id"></a>

### `cont_id`

`type_alias` | [gui/bui_layout.h:236](../../gui/bui_layout.h#L236)

```c
typedef struct rc_grow_cont { int cont_id;
```

---

<a id="block_id"></a>

### `block_id`

`type_alias` | [gui/bui_layout.h:336](../../gui/bui_layout.h#L336)

```c
typedef struct rc_open_box { int block_id;
```

Box engine (Hito 23b-8 Step D): one entry of the open-box stack.

A box's content rect (inner_left/inner_w) is the coordinate context its children (text or nested boxes) are placed in; bl/br/pb/bb are its borders/bottom-padding reserved geometry; box_idx points at the rc_box rect being measured.

---

<a id="col_founder_box"></a>

### `col_founder_box`

`type_alias` | [gui/bui_layout.h:457](../../gui/bui_layout.h#L457)

```c
typedef struct rc_state { /* Inside a float band column whose width was SHRUNK TO FIT: the float * founder's own box (col_founder_set). The column already IS that box's * border box, so open_box must not apply the box's width/max-width again * -- against the column they resolve to a fraction of themselves. */ int col_founder_set, col_founder_box;
```

least height a line asks for beside floats, before its text is known

---

<a id="family"></a>

### `family`

`type_alias` | [gui/bui_layout.h:580](../../gui/bui_layout.h#L580)

```c
typedef struct rc_ext { int family;
```

Author text-presentation extensions for a block, derived from its rd_block (already gated by caps.css upstream) and handed to flow_text.

---

<a id="key"></a>

### `key`

`type_alias` | [gui/bui_layout.h:688](../../gui/bui_layout.h#L688)

```c
typedef struct rc_defer_col { int key;
```

Deferred pull-up float columns (spec/float.md §7d.2-7d.3).

A float band whose groups live inside an OUTER float founder (the rail's inner poll section, the stories inside .main-wrap) cannot be placed by the sequential band loop: its outer column never shares a band with the earlier content it must sit beside. Such bands defer: their block ranges collect into a column keyed by the outermost founder id, and the column is placed (beside earlier content, at the tracked anchor) at the next in-flow, non-deferred block or EOF. Everything is bounded static storage; every overflow degrades to the old inline path (fail-open: content overlaps or stacks instead of vanishing). With no nested float in the document the map * stays empty and every band lays out exactly as before. define RC_DEFER_COLS 8 define RC_DEFER_RANGES 32

---

<a id="col"></a>

### `col`

`type_alias` | [gui/bui_layout.h:695](../../gui/bui_layout.h#L695)

```c
typedef struct rc_defer { rc_defer_col col[RC_DEFER_COLS];
```

---

<a id="node"></a>

### `node`

`type_alias` | [gui/bui_layout.h:811](../../gui/bui_layout.h#L811)

```c
typedef struct frag_hit { dom_node_id node;
```

---

## Functions

<a id="rc_layout_reset"></a>

### `rc_layout_reset`

`function` `inline` `static` | [gui/bui_layout.h:321](../../gui/bui_layout.h#L321)

```c
static inline void rc_layout_reset(rc_layout *L, int measure)
```

An empty layout: for a whole document, or only to measure runs in (no static positions read).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `measure` | `int` |  |  |

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="rc_state_reset"></a>

### `rc_state_reset`

`function` `inline` `static` | [gui/bui_layout.h:576](../../gui/bui_layout.h#L576)

```c
static inline void rc_state_reset(rc_state *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`defer_flush`](gui.bui_defer.c.md#defer_flush), [`layout_doc`](gui.bui_oof.c.md#layout_doc), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="it"></a>

### `it`

`function` | [gui/bui_layout.h:647](../../gui/bui_layout.h#L647)

```c
* precedes it (CSS 2.1 9.2.2: inline-level wherever it sits);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sits` | `CSS 2.1 9.2.2: inline-level wherever it` |  |  |

**Returns:** `* precedes`

---

## Macros

<a id="rc_table_solved_n"></a>

### `RC_TABLE_SOLVED_N`

`macro` | [gui/bui_layout.h:221](../../gui/bui_layout.h#L221)

```c
#define RC_TABLE_SOLVED_N
```

---

<a id="rc_ibox_max"></a>

### `RC_IBOX_MAX`

`macro` | [gui/bui_layout.h:442](../../gui/bui_layout.h#L442)

```c
#define RC_IBOX_MAX
```

---

<a id="rc_box_stack_max"></a>

### `RC_BOX_STACK_MAX`

`macro` | [gui/bui_layout.h:444](../../gui/bui_layout.h#L444)

```c
#define RC_BOX_STACK_MAX
```

---

<a id="rc_float_max"></a>

### `RC_FLOAT_MAX`

`macro` | [gui/bui_layout.h:448](../../gui/bui_layout.h#L448)

```c
#define RC_FLOAT_MAX
```

Live float exclusions one layout state tracks (anti-DoS).

A ninth float is dropped, so a pathological page overlaps a float instead of losing content.

---

<a id="rc_float_fit_min"></a>

### `RC_FLOAT_FIT_MIN`

`macro` | [gui/bui_layout.h:455](../../gui/bui_layout.h#L455)

```c
#define RC_FLOAT_FIT_MIN
```

Narrowest strip beside a float that still counts as room for a line box.

Below it the line is shifted under the float instead (CSS 2.1 9.5). It is a width in px, not a heuristic about content: a strip narrower than one average word cannot hold a line box, and pretending it can is what makes text paint on top of the float.

---

<a id="rc_float_strut"></a>

### `RC_FLOAT_STRUT`

`macro` | [gui/bui_layout.h:456](../../gui/bui_layout.h#L456)

```c
#define RC_FLOAT_STRUT
```

*Calls:* [`margin`](gui.bui_docflow.c.md#margin), [`greedy`](src.dnr_regex.c.md#greedy)

---

<a id="rc_glue_tail_max"></a>

### `RC_GLUE_TAIL_MAX`

`macro` | [gui/bui_layout.h:617](../../gui/bui_layout.h#L617)

```c
#define RC_GLUE_TAIL_MAX
```

Fragments of a glued word tail flow_text_block may carry to the next line.

---

<a id="flex_measure_w"></a>

### `FLEX_MEASURE_W`

`macro` | [gui/bui_layout.h:633](../../gui/bui_layout.h#L633)

```c
#define FLEX_MEASURE_W
```

Wrap threshold used when measuring an item's MAX-CONTENT width: wide enough that no realistic line wraps, small enough to stay far from any overflow in the accumulating pen arithmetic.

---

<a id="flex_min_measure_w"></a>

### `FLEX_MIN_MEASURE_W`

`macro` | [gui/bui_layout.h:638](../../gui/bui_layout.h#L638)

```c
#define FLEX_MIN_MEASURE_W
```

The other end of the same measuring stick: flowed this narrow, every legal break is taken, so the widest resulting line IS the item's MIN-CONTENT width (CSS Sizing 3 5.1).

Like FLEX_MEASURE_W it is a measurement device, not a layout value -- no rendered geometry is ever placed at this width.

---

<a id="balance_max_lines"></a>

### `BALANCE_MAX_LINES`

`macro` | [gui/bui_layout.h:643](../../gui/bui_layout.h#L643)

```c
#define BALANCE_MAX_LINES
```

text-wrap: balance: the narrowest width (to 1px) that keeps the line count the block has at W, for 2..BALANCE_MAX_LINES lines (Gecko balances up to 10).

0 = leave the block alone.

---

<a id="rc_atom_scan"></a>

### `RC_ATOM_SCAN`

`macro` | [gui/bui_layout.h:651](../../gui/bui_layout.h#L651)

```c
#define RC_ATOM_SCAN
```

An inline-block WITH TEXT that opens a line whose line goes on after it: the badge in `<span class=badge>972</span> likes`.

It is an atom of that line exactly as when text precedes it (CSS 2.1 9.2.2: inline-level wherever it sits); opened as a block it flushed the line and the rest of the sentence dropped to the next one. Only an atom made of plain runs of its own box qualifies -- a structured inline-block (a card with block children) keeps the block treatment. Bounded scan (RC_ATOM_SCAN runs).

---

<a id="rc_col_free_max"></a>

### `RC_COL_FREE_MAX`

`macro` | [gui/bui_layout.h:662](../../gui/bui_layout.h#L662)

```c
#define RC_COL_FREE_MAX
```

The free space of a flex column that flows as block (spec/flex_layout.md, tanda 44), spent when its box closes: the children that claim a share (rc_box.col_grow / col_mauto, only ever set under such a column) grow or are pushed down, and everything after each one moves with it.

Every claim inside this box is consumed here, so a grandchild's claim (its own column already closed) is never spent twice. Rows and boxes carry absolute tops; fragments ride their row.

---

<a id="rc_max_out_of_flow"></a>

### `RC_MAX_OUT_OF_FLOW`

`macro` | [gui/bui_layout.h:667](../../gui/bui_layout.h#L667)

```c
#define RC_MAX_OUT_OF_FLOW
```

Stage 2: positioned blocks (absolute/fixed) that were skipped from the in-flow pass are recorded here for position_doc to lay out afterwards.

The cap mirrors PV's per-page container cap; a hostile page cannot exceed it.

---

<a id="rc_oof_pending"></a>

### `RC_OOF_PENDING`

`macro` | [gui/bui_layout.h:672](../../gui/bui_layout.h#L672)

```c
#define RC_OOF_PENDING
```

An out-of-flow box met before its parent box has opened (`li::before{position:absolute}` is the first thing in its <li>): its static position is where the parent's first line starts, known only once the next in-flow run has opened that box.

---

<a id="rc_defer_cols"></a>

### `RC_DEFER_COLS`

`macro` | [gui/bui_layout.h:686](../../gui/bui_layout.h#L686)

```c
#define RC_DEFER_COLS
```

Deferred pull-up float columns (spec/float.md §7d.2-7d.3).

A float band whose groups live inside an OUTER float founder (the rail's
inner poll section, the stories inside .main-wrap) cannot be placed by the
sequential band loop: its outer column never shares a band with the earlier
content it must sit beside. Such bands defer: their block ranges collect
into a column keyed by the outermost founder id, and the column is placed
(beside earlier content, at the tracked anchor) at the next in-flow,
non-deferred block or EOF. Everything is bounded static storage; every
overflow degrades to the old inline path (fail-open: content overlaps or
stacks instead of vanishing). With no nested float in the document the map
stays empty and every band lays out exactly as before.

---

<a id="rc_defer_ranges"></a>

### `RC_DEFER_RANGES`

`macro` | [gui/bui_layout.h:687](../../gui/bui_layout.h#L687)

```c
#define RC_DEFER_RANGES
```

*Calls:* [`margins`](src.pv_inline.c.md#margins)

---

<a id="rc_defer_band_runs"></a>

### `RC_DEFER_BAND_RUNS`

`macro` | [gui/bui_layout.h:720](../../gui/bui_layout.h#L720)

```c
#define RC_DEFER_BAND_RUNS
```

Partition band [start, end) by defer key (spec/float.md §7d.2): a real band carries several outer founders (stories under 6, the aside under 67, footer nav under 75/89, plus single-level floats like the fortune quote under their own id).

Appends each key's maximal runs to its deferred column and returns the number of distinct keys. Returns -1 (lay the whole band inline, today's path, fail-open) when the band has no nesting at all (no oid and no id naming an outer founder: the byte-identical fast path for ordinary float pages) or any bound would overflow. OOF blocks ride the run they sit in (grouping and flow skip them with the same predicate, so they break nothing).

---

<a id="rc_ibox_align_slack"></a>

### `RC_IBOX_ALIGN_SLACK`

`macro` | [gui/bui_layout.h:726](../../gui/bui_layout.h#L726)

```c
#define RC_IBOX_ALIGN_SLACK
```

An inline-level box is placed at its fragments' pen position, but the painter shifts the fragments by their row's text-align offset at paint time: without the same shift the pill of a centred `<a style="background;padding">` stayed at the line start while its label was drawn centred (gnu.org's Donate buttons: empty pills on the left).

---

<a id="bui_conic_slices"></a>

### `BUI_CONIC_SLICES`

`macro` | [gui/bui_layout.h:728](../../gui/bui_layout.h#L728)

```c
#define BUI_CONIC_SLICES
```

---

<a id="row_paint_all"></a>

### `ROW_PAINT_ALL`

`macro` | [gui/bui_layout.h:730](../../gui/bui_layout.h#L730)

```c
#define ROW_PAINT_ALL
```

---

<a id="row_paint_band"></a>

### `ROW_PAINT_BAND`

`macro` | [gui/bui_layout.h:731](../../gui/bui_layout.h#L731)

```c
#define ROW_PAINT_BAND
```

---

<a id="row_paint_content"></a>

### `ROW_PAINT_CONTENT`

`macro` | [gui/bui_layout.h:732](../../gui/bui_layout.h#L732)

```c
#define ROW_PAINT_CONTENT
```

---

<a id="ov_max_depth"></a>

### `OV_MAX_DEPTH`

`macro` | [gui/bui_layout.h:735](../../gui/bui_layout.h#L735)

```c
#define OV_MAX_DEPTH
```

Max overflow:hidden nesting depth (anti-DoS).

---

<a id="pdf_page_w"></a>

### `PDF_PAGE_W`

`macro` | [gui/bui_layout.h:773](../../gui/bui_layout.h#L773)

```c
#define PDF_PAGE_W
```

PDF page geometry: US Letter at 72 dpi (Cairo's PDF user-space unit is 1 point = 1/72 inch), with a uniform margin.

---

<a id="pdf_margin"></a>

### `PDF_MARGIN`

`macro` | [gui/bui_layout.h:775](../../gui/bui_layout.h#L775)

```c
#define PDF_MARGIN
```

---

<a id="png_page_w"></a>

### `PNG_PAGE_W`

`macro` | [gui/bui_layout.h:781](../../gui/bui_layout.h#L781)

```c
#define PNG_PAGE_W
```

PNG raster geometry: a single continuous bitmap (not paginated) of the whole page, sized to the laid-out content.

The width fixes the wrap column; the height follows the content but is capped so a hostile page cannot force an unbounded allocation (a taller page is clipped at PNG_MAX_H).

---

<a id="png_margin"></a>

### `PNG_MARGIN`

`macro` | [gui/bui_layout.h:792](../../gui/bui_layout.h#L792)

```c
#define PNG_MARGIN
```

Headless image padding.

0 by default: the PNG canvas IS the 1000px viewport, laid out edge to edge exactly like the reference renderer's headless screenshot (no scrollbar gutter, no window margins in either), so the two bitmaps share canvas AND content width 1:1 (spec/parity.md §4). A page can still opt into top whitespace via html_margin_top. Before, 24px here laid every headless page out 48px narrower than the reference at the same nominal width, and the absolute gap propagated down every inset chain (slashdot text 50px too narrow at every level once float columns started honouring boxes). Only the headless PNG/dump paths read this; the interactive window keeps its own margins + scrollbar gutter (content_width).

---

<a id="frame_box_max"></a>

### `FRAME_BOX_MAX`

`macro` | [gui/bui_layout.h:806](../../gui/bui_layout.h#L806)

```c
#define FRAME_BOX_MAX
```

---

<a id="box_hit_max"></a>

### `BOX_HIT_MAX`

`macro` | [gui/bui_layout.h:817](../../gui/bui_layout.h#L817)

```c
#define BOX_HIT_MAX
```

---

<a id="fbw_w"></a>

### `FBW_W`

`macro` | [gui/bui_layout.h:836](../../gui/bui_layout.h#L836)

```c
#define FBW_W
```

---

<a id="fbw_header"></a>

### `FBW_HEADER`

`macro` | [gui/bui_layout.h:838](../../gui/bui_layout.h#L838)

```c
#define FBW_HEADER
```

---

<a id="fbw_tabbar"></a>

### `FBW_TABBAR`

`macro` | [gui/bui_layout.h:839](../../gui/bui_layout.h#L839)

```c
#define FBW_TABBAR
```

---

<a id="fbw_top"></a>

### `FBW_TOP`

`macro` | [gui/bui_layout.h:840](../../gui/bui_layout.h#L840)

```c
#define FBW_TOP
```

---

<a id="fbw_tab_pad"></a>

### `FBW_TAB_PAD`

`macro` | [gui/bui_layout.h:841](../../gui/bui_layout.h#L841)

```c
#define FBW_TAB_PAD
```

y where the body starts, below the tab bar

---

<a id="fbw_pad"></a>

### `FBW_PAD`

`macro` | [gui/bui_layout.h:842](../../gui/bui_layout.h#L842)

```c
#define FBW_PAD
```

cells of padding each side of a tab label

---

<a id="fbw_line"></a>

### `FBW_LINE`

`macro` | [gui/bui_layout.h:843](../../gui/bui_layout.h#L843)

```c
#define FBW_LINE
```

---

<a id="fbw_gutter"></a>

### `FBW_GUTTER`

`macro` | [gui/bui_layout.h:844](../../gui/bui_layout.h#L844)

```c
#define FBW_GUTTER
```

---

<a id="fbw_min_split"></a>

### `FBW_MIN_SPLIT`

`macro` | [gui/bui_layout.h:845](../../gui/bui_layout.h#L845)

```c
#define FBW_MIN_SPLIT
```

---

<a id="fbw_max_split"></a>

### `FBW_MAX_SPLIT`

`macro` | [gui/bui_layout.h:846](../../gui/bui_layout.h#L846)

```c
#define FBW_MAX_SPLIT
```

---

<a id="fbw_copy_btn_w"></a>

### `FBW_COPY_BTN_W`

`macro` | [gui/bui_layout.h:847](../../gui/bui_layout.h#L847)

```c
#define FBW_COPY_BTN_W
```

---

<a id="timing_quiet_ms"></a>

### `TIMING_QUIET_MS`

`macro` | [gui/bui_layout.h:881](../../gui/bui_layout.h#L881)

```c
#define TIMING_QUIET_MS
```

Called every loop turn while FREEDOM_GUI_TIMING is set.

The page must stay idle with no new paint for TIMING_QUIET_MS before it counts; the reported time is the LAST PAINT, not the moment the quiet period ended. Returns the wake-up (ms) the poll must respect, or -1.

---

<a id="gui_eval_default_after_ms"></a>

### `GUI_EVAL_DEFAULT_AFTER_MS`

`macro` | [gui/bui_layout.h:889](../../gui/bui_layout.h#L889)

```c
#define GUI_EVAL_DEFAULT_AFTER_MS
```

Diagnostic, for reviewing the REAL window (CLAUDE.md: measure in the GUI, not headless): FREEDOM_GUI_EVAL=<js expression> is evaluated once against the live page worker FREEDOM_GUI_EVAL_AFTER_MS (default 15000) after the page loaded -- with the geometry, fonts and timers of a real session, which `--eval` cannot have -- and its value is written to FREEDOM_GUI_EVAL_OUT, followed by the frames' console lines.

An operator affordance like FREEDOM_GUI_SHOT: the expression comes from the environment, never from content. Returns the wake-up or -1.

---
