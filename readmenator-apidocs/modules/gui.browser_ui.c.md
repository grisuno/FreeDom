# `gui/browser_ui.c`

> Source: [gui/browser_ui.c:1](../../gui/browser_ui.c#L1) | language `c` | coverage 30.4% | [API index](../index.md)

## Contents

- **Structs:** [`ui_input_state`](#ui_input_state), [`ui_image`](#ui_image), [`ui_bg_image`](#ui_bg_image), [`page_live`](#page_live), [`tab_ctx`](#tab_ctx), [`browser_window`](#browser_window), [`fip_hit`](#fip_hit), [`tab_page`](#tab_page), [`repl_edges`](#repl_edges), [`gui_sub_prep`](#gui_sub_prep), [`gui_net_ctx`](#gui_net_ctx), [`fetch_prep`](#fetch_prep), [`gui_load`](#gui_load), [`fetch_job`](#fetch_job), [`gui_load`](#gui_load), [`rc_frag`](#rc_frag), [`rc_row`](#rc_row), [`rc_box`](#rc_box), [`rc_oof_sub`](#rc_oof_sub), [`rc_table_ctx`](#rc_table_ctx), [`rc_layout`](#rc_layout), [`rc_oof_sub`](#rc_oof_sub), [`rc_open_box`](#rc_open_box), [`rc_ibox`](#rc_ibox), [`rc_state`](#rc_state), [`rc_ext`](#rc_ext), [`item_sides`](#item_sides), [`rc_defer_col`](#rc_defer_col), [`rc_defer`](#rc_defer), [`bui_mask_ctx`](#bui_mask_ctx), [`screen_flow_ctx`](#screen_flow_ctx), [`frame_undo`](#frame_undo), [`png_flow_ctx`](#png_flow_ctx), [`frag_hit`](#frag_hit), [`frame_tgt`](#frame_tgt), [`freebug_window`](#freebug_window)
- **Enums:** [`rc_rowkind`](#rc_rowkind)
- **Type Aliases:** [`ui_hot`](#ui_hot), [`bs`](#bs), [`addr`](#addr), [`freebug_window`](#freebug_window), [`pl`](#pl), [`ln`](#ln), [`allowlisted`](#allowlisted), [`write_fd`](#write_fd), [`font_size`](#font_size), [`kind`](#kind), [`h`](#h), [`cid`](#cid), [`block_id`](#block_id), [`col_founder_box`](#col_founder_box), [`family`](#family), [`key`](#key), [`col`](#col), [`node`](#node)
- **Functions:** [`fields`](#fields), [`gutter`](#gutter), [`proxy`](#proxy), [`ui_set_operator_insecure`](#ui_set_operator_insecure), [`proceed`](#proceed), [`hb_is_allowlisted`](#hb_is_allowlisted), [`secure_fetch`](#secure_fetch), [`loader`](#loader), [`string`](#string), [`toggle`](#toggle), [`wc_derive`](#wc_derive), [`it`](#it), [`window`](#window), [`ALIVE`](#alive), [`arrives`](#arrives), [`strcmp`](#strcmp), [`resolve`](#resolve), [`HarfBuzz`](#harfbuzz), [`sites`](#sites), [`area`](#area), [`run`](#run), [`produced`](#produced), [`line`](#line), [`inlines`](#inlines), [`them`](#them), [`itself`](#itself), [`alone`](#alone), [`table`](#table), [`container`](#container), [`row`](#row), [`way`](#way), [`inside`](#inside), [`width`](#width), [`layout`](#layout), [`TABLE`](#table), [`axis`](#axis), [`slot`](#slot), [`struct`](#struct), [`descriptor`](#descriptor), [`builds`](#builds), [`flow`](#flow), [`own`](#own), [`items`](#items), [`wins`](#wins), [`children`](#children), [`behind`](#behind), [`column`](#column), [`columns`](#columns), [`picture`](#picture), [`treatment`](#treatment), [`context`](#context), [`path`](#path), [`beside`](#beside), [`x`](#x), [`yet`](#yet), [`chain`](#chain), [`first`](#first), [`anchor`](#anchor), [`key`](#key), [`inline`](#inline), [`have`](#have), [`standalone`](#standalone), [`count`](#count), [`approximation`](#approximation), [`margin`](#margin), [`page`](#page), [`one`](#one), [`rd_build`](#rd_build), [`dies`](#dies), [`descriptors`](#descriptors), [`again`](#again), [`blocking`](#blocking), [`video_stop`](#video_stop), [`centred`](#centred), [`upstream`](#upstream), [`rect`](#rect), [`text`](#text), [`spaced`](#spaced), [`layer`](#layer), [`widths`](#widths), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`convention`](#convention), [`set_rgb`](#set_rgb), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`identically`](#identically), [`exactly`](#exactly), [`bg`](#bg), [`rows`](#rows), [`fragment`](#fragment), [`made`](#made), [`the`](#the), [`limits`](#limits), [`fill`](#fill), [`bui_pop_group_composite`](#bui_pop_group_composite), [`compositing`](#compositing), [`box`](#box), [`bui_pop_group_composite`](#bui_pop_group_composite), [`bui_pop_group_composite`](#bui_pop_group_composite), [`once`](#once), [`ui_render_viewport_w`](#ui_render_viewport_w), [`caller`](#caller), [`ui_render_png`](#ui_render_png), [`origin`](#origin), [`ui_render_png_images`](#ui_render_png_images), [`ui_render_png_frames`](#ui_render_png_frames), [`ui_render_pdf_images`](#ui_render_pdf_images), [`ui_dump_layout`](#ui_dump_layout), [`in`](#in), [`Firefox`](#firefox), [`there`](#there), [`SRQ_SMOOTH`](#srq_smooth), [`started`](#started), [`reference`](#reference), [`load`](#load), [`click`](#click), [`sf_ws_url_check`](#sf_ws_url_check), [`more`](#more), [`vcl_layout`](#vcl_layout), [`GET`](#get), [`resizes`](#resizes), [`wl_array_for_each`](#wl_array_for_each), [`element`](#element), [`sees`](#sees), [`down`](#down), [`loop`](#loop), [`ui_run_browser`](#ui_run_browser), [`saving`](#saving), [`redraws`](#redraws), [`moves`](#moves), [`cost`](#cost)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`UI_MARGIN`](#ui_margin), [`UI_BTN_LEFT`](#ui_btn_left), [`UI_BTN_MIDDLE`](#ui_btn_middle), [`UI_LIST_INDENT`](#ui_list_indent), [`UI_SCROLLBAR_W`](#ui_scrollbar_w), [`UI_SCROLLBAR_MIN`](#ui_scrollbar_min), [`UI_SCROLLBAR_PAD`](#ui_scrollbar_pad), [`UI_RESIZE_MARGIN`](#ui_resize_margin), [`UI_CURSOR_SIZE`](#ui_cursor_size), [`UI_TOAST_PAD`](#ui_toast_pad), [`OMNI_MAX_SUGG`](#omni_max_sugg), [`UI_TWO_PI`](#ui_two_pi), [`UI_INPUT_PAD`](#ui_input_pad), [`UI_CONTROL_FONT`](#ui_control_font), [`UI_INPUT_MEASURE_W`](#ui_input_measure_w), [`UI_INPUT_WIDTH`](#ui_input_width), [`UI_BUTTON_HPAD`](#ui_button_hpad), [`UI_FORM_FIELDS_MAX`](#ui_form_fields_max), [`UI_UNDERLINE_OFFSET`](#ui_underline_offset), [`UI_UNDERLINE_THICK`](#ui_underline_thick), [`UI_STRIKE_OFFSET`](#ui_strike_offset), [`UI_OVERLINE_OFFSET`](#ui_overline_offset), [`UI_SLICE_MAX`](#ui_slice_max), [`AA_QUEUE_MAX`](#aa_queue_max), [`UI_HOT_NONE`](#ui_hot_none), [`UI_HOT_PART`](#ui_hot_part), [`UI_HOT_TAB`](#ui_hot_tab), [`UI_IMAGE_MAX_BODY`](#ui_image_max_body), [`UI_MAX_TABS`](#ui_max_tabs), [`UI_READER_COLUMN_W`](#ui_reader_column_w), [`JS_NAV_MAX`](#js_nav_max), [`HIST_STEP_DEPTH_MAX`](#hist_step_depth_max), [`RC_TABLE_SOLVED_N`](#rc_table_solved_n), [`RC_IBOX_MAX`](#rc_ibox_max), [`RC_BOX_STACK_MAX`](#rc_box_stack_max), [`RC_FLOAT_MAX`](#rc_float_max), [`RC_FLOAT_FIT_MIN`](#rc_float_fit_min), [`RC_GLUE_TAIL_MAX`](#rc_glue_tail_max), [`FLEX_MEASURE_W`](#flex_measure_w), [`FLEX_MIN_MEASURE_W`](#flex_min_measure_w), [`BALANCE_MAX_LINES`](#balance_max_lines), [`RC_ATOM_SCAN`](#rc_atom_scan), [`RC_COL_FREE_MAX`](#rc_col_free_max), [`RC_MAX_OUT_OF_FLOW`](#rc_max_out_of_flow), [`RC_OOF_PENDING`](#rc_oof_pending), [`RC_DEFER_COLS`](#rc_defer_cols), [`RC_DEFER_RANGES`](#rc_defer_ranges), [`RC_DEFER_BAND_RUNS`](#rc_defer_band_runs), [`RC_IBOX_ALIGN_SLACK`](#rc_ibox_align_slack), [`BUI_CONIC_SLICES`](#bui_conic_slices), [`ROW_PAINT_ALL`](#row_paint_all), [`ROW_PAINT_BAND`](#row_paint_band), [`ROW_PAINT_CONTENT`](#row_paint_content), [`OV_MAX_DEPTH`](#ov_max_depth), [`H2R`](#h2r), [`PDF_PAGE_W`](#pdf_page_w), [`PDF_MARGIN`](#pdf_margin), [`PNG_PAGE_W`](#png_page_w), [`PNG_MARGIN`](#png_margin), [`FRAME_BOX_MAX`](#frame_box_max), [`BOX_HIT_MAX`](#box_hit_max), [`FBW_W`](#fbw_w), [`FBW_HEADER`](#fbw_header), [`FBW_TABBAR`](#fbw_tabbar), [`FBW_TOP`](#fbw_top), [`FBW_TAB_PAD`](#fbw_tab_pad), [`FBW_PAD`](#fbw_pad), [`FBW_LINE`](#fbw_line), [`FBW_GUTTER`](#fbw_gutter), [`FBW_MIN_SPLIT`](#fbw_min_split), [`FBW_MAX_SPLIT`](#fbw_max_split), [`FBW_COPY_BTN_W`](#fbw_copy_btn_w), [`TIMING_QUIET_MS`](#timing_quiet_ms), [`GUI_EVAL_DEFAULT_AFTER_MS`](#gui_eval_default_after_ms)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class ui_hot
    <<type_alias>> ui_hot
    class ui_input_state
    <<struct>> ui_input_state
    class ui_image
    <<struct>> ui_image
    class ui_bg_image
    <<struct>> ui_bg_image
    class page_live
    <<struct>> page_live
    class bs
    <<type_alias>> bs
    class tab_ctx
    <<struct>> tab_ctx
    class browser_window
    <<struct>> browser_window
    browser_window : landed()
    browser_window : delay()
    browser_window : main()
    class browser_window_sub_defer_item
    <<struct>> browser_window_sub_defer_item
    class browser_window_win_act
    <<struct>> browser_window_win_act
    class addr
    <<type_alias>> addr
    class fip_hit
    <<struct>> fip_hit
    class freebug_window
    <<type_alias>> freebug_window
    class tab_page
    <<struct>> tab_page
    class pl
    <<type_alias>> pl
    class repl_edges
    <<struct>> repl_edges
    class ln
    <<type_alias>> ln
    class gui_sub_prep
    <<struct>> gui_sub_prep
    class gui_net_ctx
    <<struct>> gui_net_ctx
    class allowlisted
    <<type_alias>> allowlisted
    class fetch_prep
    <<struct>> fetch_prep
    class gui_load
    <<struct>> gui_load
    class write_fd
    <<type_alias>> write_fd
    class fetch_job
    <<struct>> fetch_job
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_browser_ui_c__UI_MAX_TABS(["UI_MAX_TABS"])
    n_gui_browser_ui_c__context(["context"])
    n_gui_browser_ui_c__yet(["yet"])
    n_gui_browser_ui_c__proxy(["proxy"])
    n_gui_browser_ui_c__strcmp(["strcmp"])
    n_gui_browser_ui_c__proceed(["proceed"])
    n_gui_browser_ui_c__hb_is_allowlisted(["hb_is_allowlisted"])
    n_gui_browser_ui_c__string(["string"])
    n_gui_browser_ui_c__toggle(["toggle"])
    n_gui_browser_ui_c__RC_FLOAT_FIT_MIN(["RC_FLOAT_FIT_MIN"])
    n_gui_browser_ui_c__line(["line"])
    n_gui_browser_ui_c__margin(["margin"])
    n_gui_browser_ui_c__UI_HOT_TAB(["UI_HOT_TAB"])
    n_include_box_style_h__block["box_style.block"]
    n_src_js_dom_ext_c__identity["js_dom_ext.identity"]
    n_src_page_view_c__control["page_view.control"]
    n_src_tab_c__frames["tab.frames"]
    n_gui_browser_ui_c__UI_READER_COLUMN_W(["UI_READER_COLUMN_W"])
    n_gui_bui_theme_c__ui_theme_for["bui_theme.ui_theme_for"]
    n_include_zoom_h__zm_apply["zoom.zm_apply"]
    n_include_zoom_h__zm_scale["zoom.zm_scale"]
    n_include_browser_h__browser_is_exception["browser.browser_is_exception"]
    n_include_hls_h__domain["hls.domain"]
    n_include_net_realm_h__nr_realm_name["net_realm.nr_realm_name"]
    n_include_tls_impersonate_h__ti_should_impersonate["tls_impersonate.ti_should_impersonate"]
    n_src_hostblock_c__hb_check["hostblock.hb_check"]
    n_src_net_realm_c__nr_classify_url["net_realm.nr_classify_url"]
    n_include_data_url_h__du_is_data_url["data_url.du_is_data_url"]
    n_include_render_doc_h__rd_box_at["render_doc.rd_box_at"]
    n_include_render_doc_h__rd_box_count["render_doc.rd_box_count"]
    n_gui_browser_ui_c__UI_MAX_TABS --> n_gui_browser_ui_c__context
    n_gui_browser_ui_c__UI_MAX_TABS --> n_gui_browser_ui_c__yet
    n_gui_browser_ui_c__proxy --> n_gui_browser_ui_c__strcmp
    n_gui_browser_ui_c__proceed --> n_gui_browser_ui_c__hb_is_allowlisted
    n_gui_browser_ui_c__string --> n_gui_browser_ui_c__strcmp
    n_gui_browser_ui_c__toggle --> n_gui_browser_ui_c__hb_is_allowlisted
    n_gui_browser_ui_c__RC_FLOAT_FIT_MIN --> n_gui_browser_ui_c__line
    n_gui_browser_ui_c__RC_FLOAT_FIT_MIN --> n_gui_browser_ui_c__margin
    n_gui_browser_ui_c__UI_HOT_TAB -.-> n_include_box_style_h__block
    n_gui_browser_ui_c__UI_MAX_TABS -.-> n_src_js_dom_ext_c__identity
    n_gui_browser_ui_c__UI_MAX_TABS -.-> n_src_page_view_c__control
    n_gui_browser_ui_c__UI_MAX_TABS -.-> n_src_tab_c__frames
    n_gui_browser_ui_c__UI_READER_COLUMN_W -.-> n_gui_bui_theme_c__ui_theme_for
    n_gui_browser_ui_c__UI_READER_COLUMN_W -.-> n_include_zoom_h__zm_apply
    n_gui_browser_ui_c__UI_READER_COLUMN_W -.-> n_include_zoom_h__zm_scale
    n_gui_browser_ui_c__proceed -.-> n_include_browser_h__browser_is_exception
    n_gui_browser_ui_c__proceed -.-> n_include_hls_h__domain
    n_gui_browser_ui_c__proceed -.-> n_include_net_realm_h__nr_realm_name
    n_gui_browser_ui_c__proceed -.-> n_include_tls_impersonate_h__ti_should_impersonate
    n_gui_browser_ui_c__proceed -.-> n_src_hostblock_c__hb_check
    n_gui_browser_ui_c__proceed -.-> n_src_net_realm_c__nr_classify_url
    n_gui_browser_ui_c__string -.-> n_include_data_url_h__du_is_data_url
    n_gui_browser_ui_c__string -.-> n_include_render_doc_h__rd_box_at
    n_gui_browser_ui_c__string -.-> n_include_render_doc_h__rd_box_count
```

## Structs

<a id="ui_input_state"></a>

### `ui_input_state`

`struct` | [gui/browser_ui.c:200](../../gui/browser_ui.c#L200)

```c
typedef struct ui_input_state
```

Live editable state for one form text control, aliasing a block of the current rd_doc (not owned; valid until the doc is replaced).

The field carries the value the user is editing; submission reads it back.

---

<a id="ui_image"></a>

### `ui_image`

`struct` | [gui/browser_ui.c:227](../../gui/browser_ui.c#L227)

```c
typedef struct ui_image
```

href is an OWNED copy of the image's URL, not a pointer into w->doc (fixed 2026-07-16): a worker result applied outside a fresh navigation (a click, or a JS timer firing via OP_TICK -- see apply_click_result) rebuilds w->doc WHOLESALE from scratch without re-running load_images, so any rd_block* recorded here would immediately dangle and, worse, silently stop matching ANY block in the new doc (find_image compared pointer identity) -- every already-decoded image would revert to its placeholder on the very next repaint even though nothing about the image actually changed.

Matching by URL content instead is stable across a doc rebuild with no re-fetch needed (the decoded surface is reused as-is): a JS timer firing seconds into a page like an ad-heavy anime-streaming site is exactly the case this fixes.

---

<a id="ui_bg_image"></a>

### `ui_bg_image`

`struct` | [gui/browser_ui.c:241](../../gui/browser_ui.c#L241)

```c
typedef struct ui_bg_image
```

A decoded CSS background-image for one box of the current doc (2026-07-16).

Same shape as ui_image and the same reasoning applies: url is an OWNED copy (not a pv_box_def* into w->doc), so it survives a doc rebuild that does not re-run load_bg_images. surface NULL means blocked/unset/failed (paint as if there were no background-image at all, no placeholder: it is decoration, not content with alt text, matching real-browser behaviour for a failed background).

---

<a id="page_live"></a>

### `page_live`

`struct` | [gui/browser_ui.c:264](../../gui/browser_ui.c#L264)

```c
typedef struct page_live
```

The live page of a tab (spec/popup_link.md 1): its confined JS worker and everything that belongs to that realm.

The foreground tab's lives in browser_window.live; a parked tab keeps its own in tab_ctx.live, so leaving a tab no longer kills its scripts (an OAuth opener must still be alive when its popup answers).

---

<a id="tab_ctx"></a>

### `tab_ctx`

`struct` | [gui/browser_ui.c:308](../../gui/browser_ui.c#L308)

```c
typedef struct tab_ctx
```

---

<a id="browser_window"></a>

### `browser_window`

`struct` | [gui/browser_ui.c:331](../../gui/browser_ui.c#L331)

```c
typedef struct browser_window
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`landed`](#browser_window-landed) | method |  |
| [`delay`](#browser_window-delay) | method |  |
| [`sub_defer_item`](#browser_window-sub_defer_item) | struct |  |
| [`win_act`](#browser_window-win_act) | struct | Cross-window actions recorded while a page operation is being applied, run from the event loop (win_drain) so a delivery never closes or swaps the tab a caller... |
| [`main`](#browser_window-main) | method |  |

<a id="browser_window-landed"></a>

#### `browser_window.landed`

`method` | [gui/browser_ui.c:447](../../gui/browser_ui.c#L447)

```c
* yet when the document landed (spec/anchor.md);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/anchor.` |  |  |

**Returns:** `* yet when the document`

<a id="browser_window-delay"></a>

#### `browser_window.delay`

`method` | [gui/browser_ui.c:464](../../gui/browser_ui.c#L464)

```c
* timer delay (tab_page.next_timer_ms);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `next_timer_ms` | `tab_page.` |  |  |

**Returns:** `* timer`

<a id="browser_window-sub_defer_item"></a>

#### `browser_window.sub_defer_item`

`struct` | [gui/browser_ui.c:487](../../gui/browser_ui.c#L487)

```c
struct sub_defer_item
```

<a id="browser_window-win_act"></a>

#### `browser_window.win_act`

`struct` | [gui/browser_ui.c:609](../../gui/browser_ui.c#L609)

```c
struct win_act { int act; uint32_t dest; int kind, id; char *data; size_t len; } win_q[64];
```

Cross-window actions recorded while a page operation is being applied, run from the event loop (win_drain) so a delivery never closes or swaps the tab a caller is still using.

<a id="browser_window-main"></a>

#### `browser_window.main`

`method` | [gui/browser_ui.c:637](../../gui/browser_ui.c#L637)

```c
* * Feeder thread: downloads TS segments and writes them to the decoder pipe * so the main (Wayland) thread never blocks on HTTP. The thread is spawned by * video_play() and joined by video_stop();
```

**Returns:** `* * Feeder thread: downloads TS segments and writes them to the decoder pipe * so the`

---

<a id="fip_hit"></a>

### `fip_hit`

`struct` | [gui/browser_ui.c:727](../../gui/browser_ui.c#L727)

```c
typedef struct fip_hit
```

---

<a id="tab_page"></a>

### `tab_page`

`struct` | [gui/browser_ui.c:762](../../gui/browser_ui.c#L762)

```c
struct tab_page;
```

---

<a id="repl_edges"></a>

### `repl_edges`

`struct` | [gui/browser_ui.c:1392](../../gui/browser_ui.c#L1392)

```c
typedef struct repl_edges
```

A replaced element's own box edges, px per side (spec/box_engine.md "Bordes del reemplazado"): its margin, border and padding from own_box_id -- what `img{border:1px solid;margin:3px}` adds around the picture in every browser (the wikipedia thumbnail frame).

All zero without an own box.

---

<a id="gui_sub_prep"></a>

### `gui_sub_prep`

`struct` | [gui/browser_ui.c:1836](../../gui/browser_ui.c#L1836)

```c
typedef struct gui_sub_prep
```

---

<a id="gui_net_ctx"></a>

### `gui_net_ctx`

`struct` | [gui/browser_ui.c:1946](../../gui/browser_ui.c#L1946)

```c
typedef struct gui_net_ctx
```

The page's DEFERRED XHR/fetch (tab_set_async_fetcher, spec/subreq_async.md): one per page, owned by its tab.

It snapshots the page it serves, and once the page is gone (retired) a request still in flight never touches the window again. g_net_mu covers the window reads.

---

<a id="fetch_prep"></a>

### `fetch_prep`

`struct` | [gui/browser_ui.c:2070](../../gui/browser_ui.c#L2070)

```c
typedef struct fetch_prep
```

Outcome of the pre-fetch gates shared by GET (do_load) and POST (do_submit_post).

Both MUST pass through the SAME host filter, per-host exception, allowlist override and Tor/I2P realm route before any socket opens -- otherwise a POST could reach the network under laxer rules than a GET, or leak a .onion lookup over clearnet.

---

<a id="gui_load"></a>

### `gui_load`

`struct` | [gui/browser_ui.c:2150](../../gui/browser_ui.c#L2150)

```c
struct gui_load;
```

A network request handed to the fetch thread.

It owns deep copies of every input string (the window's buffers may change while the fetch runs), and is filled with the result before being posted back to the main thread, which owns it from then on. The thread never touches the window: it posts the job through write_fd.

---

<a id="fetch_job"></a>

### `fetch_job`

`struct` | [gui/browser_ui.c:2153](../../gui/browser_ui.c#L2153)

```c
typedef struct fetch_job
```

---

<a id="gui_load"></a>

### `gui_load`

`struct` | [gui/browser_ui.c:2893](../../gui/browser_ui.c#L2893)

```c
typedef struct gui_load
```

One page's load (spec/page_load.md): prepared and applied on this thread, run on any.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`l`](#gui_load-l) | type_alias | One page's load (spec/page_load.md): prepared and applied on this thread, run on any. |

<a id="gui_load-l"></a>

#### `gui_load.l`

`type_alias` | [gui/browser_ui.c:2893](../../gui/browser_ui.c#L2893)

```c
typedef struct gui_load { pgl_load l;
```

One page's load (spec/page_load.md): prepared and applied on this thread, run on any.

---

<a id="rc_frag"></a>

### `rc_frag`

`struct` | [gui/browser_ui.c:4109](../../gui/browser_ui.c#L4109)

```c
typedef struct rc_frag
```

---

<a id="rc_row"></a>

### `rc_row`

`struct` | [gui/browser_ui.c:4177](../../gui/browser_ui.c#L4177)

```c
typedef struct rc_row
```

---

<a id="rc_box"></a>

### `rc_box`

`struct` | [gui/browser_ui.c:4200](../../gui/browser_ui.c#L4200)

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

`method` | [gui/browser_ui.c:4229](../../gui/browser_ui.c#L4229)

```c
* size when the content is smaller (height) or wider (min-width);
```

**Returns:** `* size when the content is`

---

<a id="rc_oof_sub"></a>

### `rc_oof_sub`

`struct` | [gui/browser_ui.c:4268](../../gui/browser_ui.c#L4268)

```c
struct rc_oof_sub;
```

---

<a id="rc_table_ctx"></a>

### `rc_table_ctx`

`struct` | [gui/browser_ui.c:4272](../../gui/browser_ui.c#L4272)

```c
typedef struct rc_table_ctx
```

The column tracks of the table being laid out row-chunk by row-chunk (layout_table): layout_container reads them instead of sizing the tracks of each chunk on its own.

---

<a id="rc_layout"></a>

### `rc_layout`

`struct` | [gui/browser_ui.c:4281](../../gui/browser_ui.c#L4281)

```c
typedef struct rc_layout
```

---

<a id="rc_oof_sub"></a>

### `rc_oof_sub`

`struct` | [gui/browser_ui.c:4339](../../gui/browser_ui.c#L4339)

```c
typedef struct rc_oof_sub
```

One out-of-flow subtree's own layout and where it lands on the page.

---

<a id="rc_open_box"></a>

### `rc_open_box`

`struct` | [gui/browser_ui.c:4349](../../gui/browser_ui.c#L4349)

```c
typedef struct rc_open_box
```

Box engine (Hito 23b-8 Step D): one entry of the open-box stack.

A box's content rect (inner_left/inner_w) is the coordinate context its children (text or nested boxes) are placed in; bl/br/pb/bb are its borders/bottom-padding reserved geometry; box_idx points at the rc_box rect being measured.

---

<a id="rc_ibox"></a>

### `rc_ibox`

`struct` | [gui/browser_ui.c:4402](../../gui/browser_ui.c#L4402)

```c
typedef struct rc_ibox
```

One inline-level box of the open line (see rc_state.ibx).

---

<a id="rc_state"></a>

### `rc_state`

`struct` | [gui/browser_ui.c:4447](../../gui/browser_ui.c#L4447)

```c
typedef struct rc_state
```

---

<a id="rc_ext"></a>

### `rc_ext`

`struct` | [gui/browser_ui.c:5163](../../gui/browser_ui.c#L5163)

```c
typedef struct rc_ext
```

Author text-presentation extensions for a block, derived from its rd_block (already gated by caps.css upstream) and handed to flow_text.

---

<a id="item_sides"></a>

### `item_sides`

`struct` | [gui/browser_ui.c:6355](../../gui/browser_ui.c#L6355)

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

`type_alias` | [gui/browser_ui.c:6355](../../gui/browser_ui.c#L6355)

```c
typedef struct item_sides { double ml, mr;
```

Padding + border edges (px) of a flex/grid item's ROOT box, plus that box's index (-1 when the item carries none: table cells, author CSS off).

Extracted so the auto-basis measuring pre-pass and the flow loop below cannot drift on what an item's content inset is.

---

<a id="rc_defer_col"></a>

### `rc_defer_col`

`struct` | [gui/browser_ui.c:10095](../../gui/browser_ui.c#L10095)

```c
typedef struct rc_defer_col
```

---

<a id="rc_defer"></a>

### `rc_defer`

`struct` | [gui/browser_ui.c:10102](../../gui/browser_ui.c#L10102)

```c
typedef struct rc_defer
```

---

<a id="bui_mask_ctx"></a>

### `bui_mask_ctx`

`struct` | [gui/browser_ui.c:15432](../../gui/browser_ui.c#L15432)

```c
typedef struct bui_mask_ctx
```

What the mask builder may need besides the box itself: the layout (to find the box that DECLARED an inherited mask) and the document (its box defs).

Either may be NULL.

---

<a id="screen_flow_ctx"></a>

### `screen_flow_ctx`

`struct` | [gui/browser_ui.c:16688](../../gui/browser_ui.c#L16688)

```c
typedef struct screen_flow_ctx
```

The interactive painter's in-flow context: everything paint_structured has resolved that the in-flow pass needs, so the normal pass and each deferred subtree pass (see paint_positioned_layer) run the SAME code.

---

<a id="frame_undo"></a>

### `frame_undo`

`struct` | [gui/browser_ui.c:17164](../../gui/browser_ui.c#L17164)

```c
typedef struct frame_undo
```

What the painter changes on a layout during one frame, so a retained layout can be put back exactly as layout_doc + position_doc left it: the sticky shifts of rows and positioned boxes (saved before they are applied) and the canvas pre-pass mark.

---

<a id="png_flow_ctx"></a>

### `png_flow_ctx`

`struct` | [gui/browser_ui.c:17524](../../gui/browser_ui.c#L17524)

```c
typedef struct png_flow_ctx
```

The headless PNG painter's in-flow context, shared by the normal pass and the deferred-subtree passes.

---

<a id="frag_hit"></a>

### `frag_hit`

`struct` | [gui/browser_ui.c:18524](../../gui/browser_ui.c#L18524)

```c
typedef struct frag_hit
```

---

<a id="frame_tgt"></a>

### `frame_tgt`

`struct` | [gui/browser_ui.c:18652](../../gui/browser_ui.c#L18652)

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

`type_alias` | [gui/browser_ui.c:18652](../../gui/browser_ui.c#L18652)

```c
typedef struct frame_tgt { uint32_t uid;
```

The live frame under window point (px, py), with the mapping to its frame-local coordinates and the node there.

0 when the point is not on a frame box.

---

<a id="freebug_window"></a>

### `freebug_window`

`struct` | [gui/browser_ui.c:21063](../../gui/browser_ui.c#L21063)

```c
struct freebug_window
```

---

## Enums

<a id="rc_rowkind"></a>

### `rc_rowkind`

`enum` | [gui/browser_ui.c:4175](../../gui/browser_ui.c#L4175)

```c
typedef enum rc_rowkind { RC_TEXT = 0, RC_IMAGE, RC_INPUT, RC_VIDEO, RC_SVG } rc_rowkind;
```

---

## Type Aliases

<a id="ui_hot"></a>

### `ui_hot`

`type_alias` | [gui/browser_ui.c:192](../../gui/browser_ui.c#L192)

```c
typedef int ui_hot;
```

The chrome part under the pointer, packed with its tab: (tab + 1) << 8 | chl_part.

One integer so a hover that moves between tabs (same part) still repaints.

---

<a id="bs"></a>

### `bs`

`type_alias` | [gui/browser_ui.c:307](../../gui/browser_ui.c#L307)

```c
typedef struct tab_ctx { browser_state bs;
```

---

<a id="addr"></a>

### `addr`

`type_alias` | [gui/browser_ui.c:726](../../gui/browser_ui.c#L726)

```c
typedef struct fip_hit { uintptr_t addr;
```

---

<a id="freebug_window"></a>

### `freebug_window`

`type_alias` | [gui/browser_ui.c:736](../../gui/browser_ui.c#L736)

```c
typedef struct freebug_window freebug_window;
```

Freebug second-window forward declarations (defined further down, but referenced by render_current_ex, the menu and the input listeners above their definition).

---

<a id="pl"></a>

### `pl`

`type_alias` | [gui/browser_ui.c:1392](../../gui/browser_ui.c#L1392)

```c
typedef struct repl_edges { double mt, mr, mb, ml, bt, br, bb, bl, pt, pr, pb, pl;
```

A replaced element's own box edges, px per side (spec/box_engine.md "Bordes del reemplazado"): its margin, border and padding from own_box_id -- what `img{border:1px solid;margin:3px}` adds around the picture in every browser (the wikipedia thumbnail frame).

All zero without an own box.

---

<a id="ln"></a>

### `ln`

`type_alias` | [gui/browser_ui.c:1835](../../gui/browser_ui.c#L1835)

```c
typedef struct gui_sub_prep { ln_result ln;
```

---

<a id="allowlisted"></a>

### `allowlisted`

`type_alias` | [gui/browser_ui.c:2070](../../gui/browser_ui.c#L2070)

```c
typedef struct fetch_prep { int allowlisted;
```

Outcome of the pre-fetch gates shared by GET (do_load) and POST (do_submit_post).

Both MUST pass through the SAME host filter, per-host exception, allowlist override and Tor/I2P realm route before any socket opens -- otherwise a POST could reach the network under laxer rules than a GET, or leak a .onion lookup over clearnet.

---

<a id="write_fd"></a>

### `write_fd`

`type_alias` | [gui/browser_ui.c:2152](../../gui/browser_ui.c#L2152)

```c
typedef struct fetch_job { int write_fd;
```

---

<a id="font_size"></a>

### `font_size`

`type_alias` | [gui/browser_ui.c:4108](../../gui/browser_ui.c#L4108)

```c
typedef struct rc_frag { double x, width, font_size;
```

The content area paints an rd_doc (the same structured document the headless mode prints): headings, paragraphs and inline links flow word-by-word into lines, the image-tracking warning is a banner, and each image is a bordered placeholder showing its render_policy decision.

Layout runs once per frame into transient arrays so vertical scrolling can be a smooth pixel offset over the real total height. This is visual-only (no headless test) but compiles under the same hardened flags.

---

<a id="kind"></a>

### `kind`

`type_alias` | [gui/browser_ui.c:4176](../../gui/browser_ui.c#L4176)

```c
typedef struct rc_row { rc_rowkind kind;
```

---

<a id="h"></a>

### `h`

`type_alias` | [gui/browser_ui.c:4200](../../gui/browser_ui.c#L4200)

```c
typedef struct rc_box { double x, top, w, h;
```

One painted block box (Hito 23b-8 Step C): a border-box rectangle in layout space with its author decoration, painted behind the rows it encloses.

Built from a maximal run of rd_blocks sharing one block_id. block_id is stamped at open_box time so position_doc can map an in-flow rc_box back to its pv_box_def (and the resolved out-of-flow rect to the right ancestor).

---

<a id="cid"></a>

### `cid`

`type_alias` | [gui/browser_ui.c:4272](../../gui/browser_ui.c#L4272)

```c
typedef struct rc_table_ctx { int cid;
```

The column tracks of the table being laid out row-chunk by row-chunk (layout_table): layout_container reads them instead of sizing the tracks of each chunk on its own.

---

<a id="block_id"></a>

### `block_id`

`type_alias` | [gui/browser_ui.c:4349](../../gui/browser_ui.c#L4349)

```c
typedef struct rc_open_box { int block_id;
```

Box engine (Hito 23b-8 Step D): one entry of the open-box stack.

A box's content rect (inner_left/inner_w) is the coordinate context its children (text or nested boxes) are placed in; bl/br/pb/bb are its borders/bottom-padding reserved geometry; box_idx points at the rc_box rect being measured.

---

<a id="col_founder_box"></a>

### `col_founder_box`

`type_alias` | [gui/browser_ui.c:4446](../../gui/browser_ui.c#L4446)

```c
typedef struct rc_state { /* Inside a float band column whose width was SHRUNK TO FIT: the float * founder's own box (col_founder_set). The column already IS that box's * border box, so open_box must not apply the box's width/max-width again * -- against the column they resolve to a fraction of themselves. */ int col_founder_set, col_founder_box;
```

Narrowest strip beside a float that still counts as room for a line box.

Below it the line is shifted under the float instead (CSS 2.1 9.5). It is a width in px, not a heuristic about content: a strip narrower than one average word cannot hold a line box, and pretending it can is what makes text paint * on top of the float. define RC_FLOAT_FIT_MIN 32.0

---

<a id="family"></a>

### `family`

`type_alias` | [gui/browser_ui.c:5163](../../gui/browser_ui.c#L5163)

```c
typedef struct rc_ext { int family;
```

Author text-presentation extensions for a block, derived from its rd_block (already gated by caps.css upstream) and handed to flow_text.

---

<a id="key"></a>

### `key`

`type_alias` | [gui/browser_ui.c:10095](../../gui/browser_ui.c#L10095)

```c
typedef struct rc_defer_col { int key;
```

---

<a id="col"></a>

### `col`

`type_alias` | [gui/browser_ui.c:10102](../../gui/browser_ui.c#L10102)

```c
typedef struct rc_defer { rc_defer_col col[RC_DEFER_COLS];
```

---

<a id="node"></a>

### `node`

`type_alias` | [gui/browser_ui.c:18523](../../gui/browser_ui.c#L18523)

```c
typedef struct frag_hit { dom_node_id node;
```

---

## Functions

<a id="fields"></a>

### `fields`

`function` | [gui/browser_ui.c:256](../../gui/browser_ui.c#L256)

```c
* fields (so the 200+ render/event call sites stay unchanged);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `unchanged` | `so the 200+ render/event call sites stay` |  |  |

**Returns:** `*`

---

<a id="gutter"></a>

### `gutter`

`function` | [gui/browser_ui.c:771](../../gui/browser_ui.c#L771)

```c
* gutter (content_margin) is intentionally left unzoomed, like a browser's text * zoom. The PDF ...
```

**Returns:** `*`

---

<a id="proxy"></a>

### `proxy`

`function` | [gui/browser_ui.c:1233](../../gui/browser_ui.c#L1233)

```c
* and enable each proxy ("1" => the default port);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `port` | `"1" => the default` |  |  |

**Returns:** `* and enable each`

*Calls:* [`strcmp`](#strcmp)

*Called by:* [`EXIT_USAGE`](src.freedom.c.md#exit_usage)

---

<a id="ui_set_operator_insecure"></a>

### `ui_set_operator_insecure`

`function` | [gui/browser_ui.c:1781](../../gui/browser_ui.c#L1781)

```c
void ui_set_operator_insecure(int on)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `on` | `int` |  |  |

*Called by:* [`main`](src.freedom.c.md#main)

---

<a id="proceed"></a>

### `proceed`

`function` | [gui/browser_ui.c:2076](../../gui/browser_ui.c#L2076)

```c
* may proceed (cfg and pr->allowlisted are then set);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `set` | `cfg and pr->allowlisted are then` |  |  |

**Returns:** `* may`

*Calls:* [`hb_is_allowlisted`](#hb_is_allowlisted), [`browser_is_exception`](include.browser.h.md#browser_is_exception), [`domain`](include.hls.h.md#domain), [`nr_realm_name`](include.net_realm.h.md#nr_realm_name), [`ti_should_impersonate`](include.tls_impersonate.h.md#ti_should_impersonate), [`hb_check`](src.hostblock.c.md#hb_check), [`nr_classify_url`](src.net_realm.c.md#nr_classify_url)

---

<a id="hb_is_allowlisted"></a>

### `hb_is_allowlisted`

`function` | [gui/browser_ui.c:2119](../../gui/browser_ui.c#L2119)

```c
have_host && hb_is_allowlisted(w->js_hosts, host), w->impersonate_optin);
```

1 iff a domain suffix of host is explicitly on the allowlist (covers subdomains), else 0.

Distinct from hb_check: this reports an EXPLICIT allowlist entry, not the "allowed because nothing blocks it" default. The orchestrator uses it as the user's sovereign per-host override -- e.g. to navigate a site below Freedom's TLS standard. s/host NULL, empty, or longer than 253 chars => 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `js_hosts` | `w->` |  |  |

**Returns:** `have_host &&`

> **Inherited:** Documentation from [`hb_is_allowlisted`](#hb_is_allowlisted) (include/hostblock.h:75).

*Called by:* [`proceed`](#proceed), [`toggle`](#toggle)

---

<a id="secure_fetch"></a>

### `secure_fetch`

`function` | [gui/browser_ui.c:2348](../../gui/browser_ui.c#L2348)

```c
* through secure_fetch (Zero Trust);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `Trust` | `Zero` |  |  |

**Returns:** `* through`

---

<a id="loader"></a>

### `loader`

`function` | [gui/browser_ui.c:2355](../../gui/browser_ui.c#L2355)

```c
* <img> loader (load_images) and the CSS background-image loader (load_bg_images, * 2026-07-16): from a trust standpoint the two are the identical operation -- * bytes are hostile either way and are d
```

**Returns:** `* <img>`

---

<a id="string"></a>

### `string`

`function` | [gui/browser_ui.c:2617](../../gui/browser_ui.c#L2617)

```c
* or an empty string (unset, blocked, or off by caps.images), so there is no * decision to re-check, unlike load_images which still reads b->img_decision (a * box def carries no decision field, only t
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `images` | `or off by caps.` |  |  |

**Returns:** `* or an empty`

*Calls:* [`strcmp`](#strcmp), [`du_is_data_url`](include.data_url.h.md#du_is_data_url), [`rd_box_at`](include.render_doc.h.md#rd_box_at), [`rd_box_count`](include.render_doc.h.md#rd_box_count)

---

<a id="toggle"></a>

### `toggle`

`function` | [gui/browser_ui.c:2705](../../gui/browser_ui.c#L2705)

```c
* No network: a capability toggle (images/CSS) re-renders from cache. Does nothing * when there is no cached source (start/error pages stay in plain-text mode). * * allow_js_nav: on a FRESH load (not
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `CSS` | `images/` |  |  |

**Returns:** `* No network: a capability`

*Calls:* [`hb_is_allowlisted`](#hb_is_allowlisted)

---

<a id="wc_derive"></a>

### `wc_derive`

`function` | [gui/browser_ui.c:2738](../../gui/browser_ui.c#L2738)

```c
return wc_derive((wc_input)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wc_input` |  |  |  |

**Returns:** `return`

---

<a id="it"></a>

### `it`

`function` | [gui/browser_ui.c:2820](../../gui/browser_ui.c#L2820)

```c
* never outlive the document that opened it (spec/js_dom.md 7f). */ static void fonts_drop(pgl_fonts *f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `spec/js_dom.md 7` |  |  |

**Returns:** `* never outlive the document that opened`

---

<a id="window"></a>

### `window`

`function` | [gui/browser_ui.c:2923](../../gui/browser_ui.c#L2923)

```c
* after the first paint and no fetch thread ever reads the window (spec/subreq_async.md). */ g->nctx = gui_net_ctx_new(w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/subreq_async.` |  |  |

**Returns:** `* after the first paint and no fetch thread ever reads the`

---

<a id="alive"></a>

### `ALIVE`

`function` | [gui/browser_ui.c:3135](../../gui/browser_ui.c#L3135)

```c
* keep the worker ALIVE (tab_worker): its handlers, timers and the console REPL run in it. */ fb_buffer_free(&w->live.console);
```

**Returns:** `its handlers, timers and the console REPL run in it. */ fb_buffer_free(&w->live.console)`

---

<a id="arrives"></a>

### `arrives`

`function` | [gui/browser_ui.c:3449](../../gui/browser_ui.c#L3449)

```c
* on screen until the result arrives (deliver_fetch_result renders it). about:blank * and local ...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `it` | `deliver_fetch_result renders` |  |  |

**Returns:** `* on screen until the result`

*Calls:* [`browser_commit_pending`](include.browser.h.md#browser_commit_pending), [`browser_set_page`](include.browser.h.md#browser_set_page), [`free`](include.prefs.h.md#free), [`rp_host_of`](include.request_policy.h.md#rp_host_of), [`url_file_path`](include.url.h.md#url_file_path), [`ab_classify`](src.about_page.c.md#ab_classify), [`browser_set_url_bar`](src.browser.c.md#browser_set_url_bar), [`prefs_bookmarks_page`](src.prefs.c.md#prefs_bookmarks_page), [`url_extract_userinfo`](src.url.c.md#url_extract_userinfo), [`url_is_file`](src.url.c.md#url_is_file), [`url_search_rewrite`](src.url.c.md#url_search_rewrite)

---

<a id="strcmp"></a>

### `strcmp`

`function` | [gui/browser_ui.c:3536](../../gui/browser_ui.c#L3536)

```c
&& strcmp(auth_host_buf, w->auth_host) != 0)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `auth_host` | `w->` |  |  |

**Returns:** `&&`

*Calls:* [`free`](include.prefs.h.md#free)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_hls.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_identity.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_site_panel.c.md#llvmfuzzertestoneinput), [`proxy`](#proxy), [`string`](#string), [`anc_resolve`](src.anchor.c.md#anc_resolve), [`bx_ua_of_tag`](src.box_style.c.md#bx_ua_of_tag), [`c2d_parse_color`](src.canvas2d.c.md#c2d_parse_color), [`c2d_set_composite`](src.canvas2d.c.md#c2d_set_composite), [`shorthand`](src.css.c.md#shorthand), [`cc_parse`](src.css_color.c.md#cc_parse), [`strncmp`](src.css_color.c.md#strncmp) and 37 more

---

<a id="resolve"></a>

### `resolve`

`function` | [gui/browser_ui.c:3573](../../gui/browser_ui.c#L3573)

```c
* origin so its relative references and local images resolve (confined to the * document's directory) -- a local page "acts like https" for resolution. */ clear_doc(w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `directory` | `confined to the * document's` |  |  |

**Returns:** `* origin so its relative references and images`

*Called by:* [`ci_rebase_urls`](src.css_import.c.md#ci_rebase_urls), [`im_parse`](src.import_map.c.md#im_parse), [`im_resolve`](src.import_map.c.md#im_resolve), [`tsh_pick_from_list`](src.text_shape.c.md#tsh_pick_from_list)

---

<a id="harfbuzz"></a>

### `HarfBuzz`

`function` | [gui/browser_ui.c:4712](../../gui/browser_ui.c#L4712)

```c
* descriptor via HarfBuzz (text_shape);
```

**Returns:** `* descriptor via`

---

<a id="sites"></a>

### `sites`

`function` | [gui/browser_ui.c:4736](../../gui/browser_ui.c#L4736)

```c
* sites (wfh 0, local 0) get the bucket face, which is the toy face's twin. */ if (wfh != 0u ...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wfh` |  |  |  |
| `local` |  |  |  |

**Returns:** `*`

*Calls:* [`tsh_face`](include.text_shape.h.md#tsh_face)

---

<a id="area"></a>

### `area`

`function` | [gui/browser_ui.c:4924](../../gui/browser_ui.c#L4924)

```c
* box spans its CONTENT area (the font's ascent + descent plus its vertical padding * and border), centred on the baseline, as in CSS 2.1 10.6.1. A box that survived a * line wrap simply ends at the wrap -- multi-line inline boxes are out of scope. */ static void close_inline_boxes(rc_layout *L, rc_state *s, double row_top, double row_h, double baseline)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `border` | `the font's ascent + descent plus its vertical padding * and` |  |  |

**Returns:** `* box spans its CONTENT`

---

<a id="run"></a>

### `run`

`function` | [gui/browser_ui.c:4984](../../gui/browser_ui.c#L4984)

```c
* continuation run (block_id < 0 with no block break) deliberately skips reconcile * to stay on the line, and that is exactly the run that follows a badge inside a * paragraph -- so hanging the close
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `break` | `block_id < 0 with no block` |  |  |

**Returns:** `* continuation`

---

<a id="produced"></a>

### `produced`

`function` | [gui/browser_ui.c:5298](../../gui/browser_ui.c#L5298)

```c
* href tags every fragment produced (NULL for non-link runs) so a later hit-test * can recover the click target without re-walking the document. node_id tags the * originating element for JS click dis
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `runs` | `NULL for non-link` |  |  |

**Returns:** `* href tags every fragment`

---

<a id="line"></a>

### `line`

`function` | [gui/browser_ui.c:5398](../../gui/browser_ui.c#L5398)

```c
* its neighbours on the line (spec/page_view.md "Colapso de espacio en el borde * entre runs"). Read from src, the same buffer the loop scans, so a tab-expanded * <pre> agrees with itself. */ int star
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `runs` | `spec/page_view.md "Colapso de espacio en el borde * entre "` |  |  |

**Returns:** `* its neighbours on the`

*Called by:* [`RC_FLOAT_FIT_MIN`](#rc_float_fit_min)

---

<a id="inlines"></a>

### `inlines`

`function` | [gui/browser_ui.c:5724](../../gui/browser_ui.c#L5724)

```c
* atomic inlines (`<img><img><img>`, collapsing blanks skipped) share one line * and wrap like words (CSS 2.1 9.2.2) instead of stacking one row each. Returns * that next run's index, or 0 when the element is not followed by inline flow. */ static size_t replaced_opens_inline_line(const rd_doc *doc, size_t i, size_t end)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `img` | `` `<img><img>< >` `` |  |  |
| `skipped` | `collapsing blanks` |  |  |

**Returns:** `* atomic`

---

<a id="them"></a>

### `them`

`function` | [gui/browser_ui.c:6235](../../gui/browser_ui.c#L6235)

```c
* to them (jkanime's badge-only tiles keep their box). */ static int item_root_box_in(const rd_do...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `box` | `jkanime's badge-only tiles keep their` |  |  |

**Returns:** `* to`

---

<a id="itself"></a>

### `itself`

`function` | [gui/browser_ui.c:6264](../../gui/browser_ui.c#L6264)

```c
* STRETCH itself (box_tree fills the line with it). */ static int css_align_to_bt(int align_kw)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `it` | `box_tree fills the line with` |  |  |

**Returns:** `* STRETCH`

---

<a id="alone"></a>

### `alone`

`function` | [gui/browser_ui.c:6432](../../gui/browser_ui.c#L6432)

```c
* centred column item and its fields measured as the fields alone (180px). */ int bb = (d->box_sizing == CSS_BOXS_BORDER);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `px` |  |  |  |

**Returns:** `* centred column item and its fields measured as the fields`

---

<a id="table"></a>

### `table`

`function` | [gui/browser_ui.c:6576](../../gui/browser_ui.c#L6576)

```c
* synthesised table (no descriptors to disagree) keeps the stamp. */ if (cd != NULL && !c...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `disagree` | `no descriptors to` |  |  |

**Returns:** `* synthesised`

---

<a id="container"></a>

### `container`

`function` | [gui/browser_ui.c:6586](../../gui/browser_ui.c#L6586)

```c
* were the container (github's tab pill). */ int item = item_at_level(doc, rd_at(doc, k), cid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pill` | `github's tab` |  |  |

**Returns:** `* were the`

---

<a id="row"></a>

### `row`

`function` | [gui/browser_ui.c:6641](../../gui/browser_ui.c#L6641)

```c
* label beside them shrank to one word per row (spec/page_view.md, jkanime/slashdot). */ static d...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/page_view.` |  |  |
| `slashdot` | `jkanime/` |  |  |

**Returns:** `* label beside them shrank to one word per`

---

<a id="way"></a>

### `way`

`function` | [gui/browser_ui.c:6686](../../gui/browser_ui.c#L6686)

```c
* intrinsic box either way (it does not wrap below its own size). */ static int block_leaves_flow(const rd_doc *doc, const rd_block *bk);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `size` | `it does not wrap below its own` |  |  |

**Returns:** `* intrinsic box either`

---

<a id="inside"></a>

### `inside`

`function` | [gui/browser_ui.c:6734](../../gui/browser_ui.c#L6734)

```c
* whatever its own items do inside (jkanime's fixed nav: one `<a display:flex>` per * entry, measured as one line "Inicio Directorio Comunidad" and three times too wide). */ static int top_block_cont(const rd_doc *doc, const rd_block *bk)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wide` | `` jkanime's fixed nav: one `<a display:flex>` per * entry, measured as one line "Inicio Directorio Comunidad" and three times too `` |  |  |

**Returns:** `* whatever its own items do`

---

<a id="width"></a>

### `width`

`function` | [gui/browser_ui.c:6811](../../gui/browser_ui.c#L6811)

```c
* the line: the layout spends its width (reconcile_boxes_below), so the * measure must too, or the label wraps inside a float sized without it. */ open_line(&M, &si);
```

**Returns:** `* the line: the layout spends its`

---

<a id="layout"></a>

### `layout`

`function` | [gui/browser_ui.c:7100](../../gui/browser_ui.c#L7100)

```c
* hypothetical size in the real layout (Flexbox 9.2.3). */ if (ibd != NULL && ibd->box_min_w > 0) base = bx_flex_min_clamp(base, (double)ibd->box_min_w, ibd->box_sizing == CSS_BOXS_BORDER, isd.pl + is
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `Flexbox` |  |  |  |

**Returns:** `* hypothetical size in the real`

---

<a id="table"></a>

### `TABLE`

`function` | [gui/browser_ui.c:7365](../../gui/browser_ui.c#L7365)

```c
* container TABLE (rd_cont_at) rather than from the head run, because a container * whose children are all containers has no run of its own to read them from -- that * is the whole reason the table ex
```

**Returns:** `* container`

---

<a id="axis"></a>

### `axis`

`function` | [gui/browser_ui.c:7928](../../gui/browser_ui.c#L7928)

```c
* differs: items stack on the vertical main axis (fx_column_place) and align on * the horizontal cross axis (fx_cross_offset). spec/flex_layout.md, tanda 40. */ int is_col = !is_grid && (cdv.direction
```

**Returns:** `* differs: items stack on the vertical main`

---

<a id="slot"></a>

### `slot`

`function` | [gui/browser_ui.c:7996](../../gui/browser_ui.c#L7996)

```c
* layout slot (item 0 → rightmost, last item → leftmost). */ if (use_flex && cdv.direction ==...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rightmost` | `item 0 →` |  |  |
| `leftmost` | `last item →` |  |  |

**Returns:** `* layout`

---

<a id="struct"></a>

### `struct`

`function` | [gui/browser_ui.c:8150](../../gui/browser_ui.c#L8150)

```c
* struct (0 = auto);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `0` |  | `auto` |  |

**Returns:** `*`

---

<a id="descriptor"></a>

### `descriptor`

`function` | [gui/browser_ui.c:8159](../../gui/browser_ui.c#L8159)

```c
* placement rides the nested descriptor (spec/grid_areas.md 6). */ int nbc = child_cont_at_level(doc, bk, cid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/grid_areas. 6` |  |  |

**Returns:** `* placement rides the nested`

---

<a id="builds"></a>

### `builds`

`function` | [gui/browser_ui.c:8412](../../gui/browser_ui.c#L8412)

```c
* wraps beside it: the same band the top level builds (spec/float.md). */ const rd_block *fk = rd_at(doc, k);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/float.` |  |  |

**Returns:** `* wraps beside it: the same band the top level`

---

<a id="flow"></a>

### `flow`

`function` | [gui/browser_ui.c:8508](../../gui/browser_ui.c#L8508)

```c
* it collapse their vertical margins with each other exactly as in * the main flow (CSS 2.1 8.3.1), and none escapes the item. A run of * the item's own boxed block carries the item's margins, which *
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `CSS` |  |  |  |

**Returns:** `* it collapse their vertical margins with each other exactly as in * the main`

---

<a id="own"></a>

### `own`

`function` | [gui/browser_ui.c:8556](../../gui/browser_ui.c#L8556)

```c
* root box of its own (rb < 0) the walk must still stop at the * container's box, or it re-opens the container (and its ancestors) * INSIDE the item -- which is what painted a nested nav's own backdro
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rb` |  |  |  |

**Returns:** `* root box of its`

---

<a id="items"></a>

### `items`

`function` | [gui/browser_ui.c:8640](../../gui/browser_ui.c#L8640)

```c
* items (Flexbox 4.2);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `Flexbox` |  |  |  |

**Returns:** `*`

---

<a id="wins"></a>

### `wins`

`function` | [gui/browser_ui.c:8979](../../gui/browser_ui.c#L8979)

```c
* content taller than the ratio still wins (min-height:auto). */ if (bx->aspect_num > 0 &...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `auto` | `min-height:` |  |  |

**Returns:** `* content taller than the ratio still`

---

<a id="children"></a>

### `children`

`function` | [gui/browser_ui.c:9130](../../gui/browser_ui.c#L9130)

```c
* own content rect onto the stack so its children (text or nested boxes) place inside * it. At t...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `boxes` | `text or nested` |  |  |

**Returns:** `* own content rect onto the stack so its`

*Called by:* [`BT_MAUTO_RIGHT`](include.box_tree.h.md#bt_mauto_right)

---

<a id="behind"></a>

### `behind`

`function` | [gui/browser_ui.c:9139](../../gui/browser_ui.c#L9139)

```c
* previous block left behind (CSS 2.1 8.3.1) -- read from the element's cascade, * never a theme constant. The old code used th->paragraph_gap as a floor here, * which gave a <div> the vertical rhythm
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `CSS` |  |  |  |

**Returns:** `* previous block left`

---

<a id="column"></a>

### `column`

`function` | [gui/browser_ui.c:9381](../../gui/browser_ui.c#L9381)

```c
* * Returns the height of the tallest column (0 when there is nothing to fragment). */ static do...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fragment` | `0 when there is nothing to` |  |  |

**Returns:** `* * Returns the height of the tallest`

---

<a id="columns"></a>

### `columns`

`function` | [gui/browser_ui.c:9489](../../gui/browser_ui.c#L9489)

```c
* each card made 1080px columns (huggingface, github). */ static int deepest_open_on_path(const r...
```

**Returns:** `* each card made 1080px`

*Called by:* [`BT_MAUTO_RIGHT`](include.box_tree.h.md#bt_mauto_right)

---

<a id="picture"></a>

### `picture`

`function` | [gui/browser_ui.c:9713](../../gui/browser_ui.c#L9713)

```c
* painter around the picture (paint_replaced_frame): opening it here too as an inline box * left two empty fragments of its border, a dot after the previous line and a bar under * the image. */ /* The
```

**Returns:** `opening it here too as an inline box * left two empty fragments of its border, a dot after the previous line and a bar under * the image. */ /* The`

---

<a id="treatment"></a>

### `treatment`

`function` | [gui/browser_ui.c:9777](../../gui/browser_ui.c#L9777)

```c
* block treatment (shrink-wrapped and placed by text-align), which is what a * standalone centred call-to-action button needs. A display:inline element * is inline-level wherever it sits: it never ope
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `align` | `shrink-wrapped and placed by text-` |  |  |

**Returns:** `* block`

---

<a id="context"></a>

### `context`

`function` | [gui/browser_ui.c:10048](../../gui/browser_ui.c#L10048)

```c
* side by side inside the current box context (spec/float.md). Blocks are grouped by * float_id into items (document order);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/float.` |  |  |

**Returns:** `* side by side inside the current box`

*Called by:* [`UI_MAX_TABS`](#ui_max_tabs)

---

<a id="path"></a>

### `path`

`function` `inline` | [gui/browser_ui.c:10080](../../gui/browser_ui.c#L10080)

```c
* overflow degrades to the old inline path (fail-open: content overlaps or * stacks instead of vanishing). With no nested float in the document the map * stays empty and every band lays out exactly as
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vanishing` | `fail-open: content overlaps or * stacks instead of` |  |  |

**Returns:** `* overflow degrades to the old`

---

<a id="beside"></a>

### `beside`

`function` | [gui/browser_ui.c:10279](../../gui/browser_ui.c#L10279)

```c
* margin: nothing to pull up beside (CSS 2.1 9.5.1 rule 5 -- a float's top is never * above an earlier block). They still lay out as columns -- the inline band path * does not nest -- but at the pen.
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `block` | `CSS 2.1 9.5.1 rule 5 -- a float's top is never * above an earlier` |  |  |

**Returns:** `* margin: nothing to pull up`

---

<a id="x"></a>

### `x`

`function` | [gui/browser_ui.c:10542](../../gui/browser_ui.c#L10542)

```c
* reported x is already the BORDER x (the §7c.2 rule);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rule` | `the §7c.2` |  |  |

**Returns:** `* reported`

---

<a id="yet"></a>

### `yet`

`function` | [gui/browser_ui.c:11249](../../gui/browser_ui.c#L11249)

```c
* does not carry yet (WPT flex-abspos-staticpos-*). */ static int runs_share_float(const rd_doc *...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `staticpos` | `WPT flex-abspos- -*` |  |  |

**Returns:** `* does not carry`

*Called by:* [`UI_MAX_TABS`](#ui_max_tabs)

---

<a id="chain"></a>

### `chain`

`function` | [gui/browser_ui.c:11320](../../gui/browser_ui.c#L11320)

```c
* chain (the box that left the normal flow at this pen position);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `position` | `the box that left the normal flow at this pen` |  |  |

**Returns:** `*`

---

<a id="first"></a>

### `first`

`function` | [gui/browser_ui.c:11406](../../gui/browser_ui.c#L11406)

```c
* flush first (no-op when nothing is deferred). */ /* The open line beside the float is committed where it is BEFORE the * float context ends -- clearing first moved it to the float bottom. */ flush_l
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `deferred` | `no-op when nothing is` |  |  |

**Returns:** `* flush`

---

<a id="anchor"></a>

### `anchor`

`function` | [gui/browser_ui.c:11439](../../gui/browser_ui.c#L11439)

```c
* anchor (spec/float.md §7d.3) exactly like a text block. An * empty/hidden one leaves cur_top untouched, so this is a no-op * for it. Without this a flex header never anchored and pulled * columns te
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `spec/float.md §7 .3` |  |  |

**Returns:** `*`

---

<a id="key"></a>

### `key`

`function` | [gui/browser_ui.c:11508](../../gui/browser_ui.c#L11508)

```c
* founders splits by key (stories, rail, footer nav each take * their column);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `column` | `footer nav each take * their` |  |  |

**Returns:** `* founders splits by`

---

<a id="inline"></a>

### `inline`

`function` `inline` | [gui/browser_ui.c:11510](../../gui/browser_ui.c#L11510)

```c
* lays out whole inline (fail-open: today's path). */ if (getenv("FREEDOM_DEFER_DEBUG") != NULL) fprintf(stderr, "[band] [%zu,%zu) cur=%.1f\n", i, j, s.cur_top);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `fail-open: today's` |  |  |

**Returns:** `* lays out whole`

---

<a id="have"></a>

### `have`

`function` | [gui/browser_ui.c:11545](../../gui/browser_ui.c#L11545)

```c
* as they always have (spec/float.md §6b.3). The line still open beside * the previous float is committed first, at its own top. */ flush_line(L, &s, th);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `spec/float.md §6 .3` |  |  |

**Returns:** `* as they always`

---

<a id="standalone"></a>

### `standalone`

`function` | [gui/browser_ui.c:11566](../../gui/browser_ui.c#L11566)

```c
* must not be treated as standalone (which would flush that line and give * the element a row of its own -- R7). */ size_t line_mate = replaced_opens_inline_line(doc, i, rd_count(doc));
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `R7` | `which would flush that line and give * the element a row of its own --` |  |  |

**Returns:** `* must not be treated as`

---

<a id="count"></a>

### `count`

`function` | [gui/browser_ui.c:11818](../../gui/browser_ui.c#L11818)

```c
* the box count (a hostile parent cycle terminates). */ static int oof_depth(const rd_doc *doc, s...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `terminates` | `a hostile parent cycle` |  |  |

**Returns:** `* the box`

---

<a id="approximation"></a>

### `approximation`

`function` | [gui/browser_ui.c:11837](../../gui/browser_ui.c#L11837)

```c
* anchors on the Stage 2d approximation (fail-open: content never vanishes). */ static void oof_s...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vanishes` | `fail-open: content never` |  |  |

**Returns:** `* anchors on the Stage 2d`

---

<a id="margin"></a>

### `margin`

`function` | [gui/browser_ui.c:12003](../../gui/browser_ui.c#L12003)

```c
* own left margin (the margin box starts at the anchor point), a right- * anchored one ends at it. Same for the vertical axis. */ int right_anchored = (bd->inset_left == PV_LEN_UNSET || bd->inset_left
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `point` | `the margin box starts at the anchor` |  |  |

**Returns:** `* own left`

*Called by:* [`RC_FLOAT_FIT_MIN`](#rc_float_fit_min)

---

<a id="page"></a>

### `page`

`function` | [gui/browser_ui.c:12061](../../gui/browser_ui.c#L12061)

```c
* such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no * in-flo...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `skin` | `Wikipedia's Vector` |  |  |

**Returns:** `* such a`

---

<a id="one"></a>

### `one`

`function` | [gui/browser_ui.c:12178](../../gui/browser_ui.c#L12178)

```c
* the padding of the boxes between the text and this one (a padded * `<a display:flex>` entry is as wide as its label PLUS its padding). */ double sw = box_shrink_width(cr, w, th, doc, i, anchor);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `padding` | `` a padded * `<a display:flex>` entry is as wide as its label PLUS its `` |  |  |

**Returns:** `* the padding of the boxes between the text and this`

---

<a id="rd_build"></a>

### `rd_build`

`function` | [gui/browser_ui.c:12738](../../gui/browser_ui.c#L12738)

```c
* rd_build (-1 = auto/off -> theme caret). */ if (b->caret_color >= 0 && !w->force_theme) set_rgb(cr, rgb_from_packed(b->caret_color));
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `-1` |  | `auto/off -> theme caret` |  |

**Returns:** `*`

---

<a id="dies"></a>

### `dies`

`function` | [gui/browser_ui.c:12982](../../gui/browser_ui.c#L12982)

```c
* child dies (exec failed, device busy, daemon absent) is detected on the * next PCM write (EPIP...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `failed` | `exec` |  |  |
| `busy` | `device` |  |  |
| `absent` | `daemon` |  |  |

**Returns:** `* child`

---

<a id="descriptors"></a>

### `descriptors`

`function` | [gui/browser_ui.c:13005](../../gui/browser_ui.c#L13005)

```c
* descriptors (especially the Wayland display fd) so the sink does * not corrupt the Wayland protocol connection — the most common * cause of the "page flashes white and render loops" bug. */ close(p[
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `especially the Wayland display` |  |  |

**Returns:** `*`

---

<a id="again"></a>

### `again`

`function` | [gui/browser_ui.c:13086](../../gui/browser_ui.c#L13086)

```c
* before a respawn opens it again (the WNOHANG reap left the old * process alive long enough to make the new one fail with "Device * or resource busy"). Death is immediate, so the wait is too. */ kill
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `busy` | `the WNOHANG reap left the old * process alive long enough to make the new one fail with "Device * or resource "` |  |  |

**Returns:** `* before a respawn opens it`

---

<a id="blocking"></a>

### `blocking`

`function` | [gui/browser_ui.c:13415](../../gui/browser_ui.c#L13415)

```c
* are blocking (POLLIN guaranteed data is available). */ int flags = fcntl(out_fd, F_GETFL, 0);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `available` | `POLLIN guaranteed data is` |  |  |

**Returns:** `* are`

---

<a id="video_stop"></a>

### `video_stop`

`function` | [gui/browser_ui.c:13461](../../gui/browser_ui.c#L13461)

```c
* each segment loop so a video_stop() in the main thread (which sets it to 0 * then calls pthrea...
```

**Returns:** `* each segment loop so a`

---

<a id="centred"></a>

### `centred`

`function` | [gui/browser_ui.c:13698](../../gui/browser_ui.c#L13698)

```c
* label was drawn centred (gnu.org's Donate buttons: empty pills on the left). */ #define RC_IBOX...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `left` | `gnu.org's Donate buttons: empty pills on the` |  |  |

**Returns:** `* label was drawn`

---

<a id="upstream"></a>

### `upstream`

`function` | [gui/browser_ui.c:13737](../../gui/browser_ui.c#L13737)

```c
* upstream (see spec/css.md). */ static void box_path4(cairo_t *cr, double x, double y, double w,...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `see spec/css.` |  |  |

**Returns:** `*`

---

<a id="rect"></a>

### `rect`

`function` | [gui/browser_ui.c:13953](../../gui/browser_ui.c#L13953)

```c
* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops land on the corners. Stops at explicit * 0-1000 positions (pos1000, -1 or NULL = evenly
```

**Returns:** `the gradient line runs through the rect center, long * enough that the first/last stops land on the corners. Stops at explicit * 0-1000 positions (pos1000, -1 or NULL`

*Called by:* [`CHL_WIDTH_MAX`](src.chrome_layout.c.md#chl_width_max), [`chl_compute`](src.chrome_layout.c.md#chl_compute), [`chl_findbar_compute`](src.chrome_layout.c.md#chl_findbar_compute)

---

<a id="text"></a>

### `text`

`function` | [gui/browser_ui.c:13957](../../gui/browser_ui.c#L13957)

```c
* fill and gradient text (2026-07-19). */ static cairo_pattern_t *bui_linear_grad(double x, doubl...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `2026-07-19` |  |  |  |

**Returns:** `* fill and gradient`

---

<a id="spaced"></a>

### `spaced`

`function` | [gui/browser_ui.c:14032](../../gui/browser_ui.c#L14032)

```c
* or evenly spaced (bui_grad_color_at). */ static void bui_paint_conic(cairo_t *cr, double x, dou...
```

**Returns:** `* or evenly`

---

<a id="layer"></a>

### `layer`

`function` | [gui/browser_ui.c:14255](../../gui/browser_ui.c#L14255)

```c
* first layer (CSS multi-background: the first declared URL is the topmost) * and OVER bg_rgb/gradient, UNDER the border. Same sizing/repeat/position * as the first layer, using the SAME rc_box fields
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `topmost` | `CSS multi-background: the first declared URL is the` |  |  |

**Returns:** `* first`

---

<a id="widths"></a>

### `widths`

`function` | [gui/browser_ui.c:14303](../../gui/browser_ui.c#L14303)

```c
* the outer minus the adjacent border widths (CSS Backgrounds 3 5.2). The straight * per-sid...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `Backgrounds` | `CSS 3 5.2` |  |  |

**Returns:** `* the outer minus the adjacent border`

---

<a id="cairo_set_dash"></a>

### `cairo_set_dash`

`function` | [gui/browser_ui.c:14339](../../gui/browser_ui.c#L14339)

```c
cairo_set_dash(cr, (double[])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `double` |  |  |  |

---

<a id="cairo_set_dash"></a>

### `cairo_set_dash`

`function` | [gui/browser_ui.c:14342](../../gui/browser_ui.c#L14342)

```c
cairo_set_dash(cr, (double[])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `double` |  |  |  |

---

<a id="cairo_set_dash"></a>

### `cairo_set_dash`

`function` | [gui/browser_ui.c:14388](../../gui/browser_ui.c#L14388)

```c
cairo_set_dash(cr, (double[])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `double` |  |  |  |

---

<a id="cairo_set_dash"></a>

### `cairo_set_dash`

`function` | [gui/browser_ui.c:14391](../../gui/browser_ui.c#L14391)

```c
cairo_set_dash(cr, (double[])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `double` |  |  |  |

---

<a id="convention"></a>

### `convention`

`function` | [gui/browser_ui.c:14411](../../gui/browser_ui.c#L14411)

```c
* on the 3D bevel convention (light top/left, dark right/bottom). */ int is_3d = (style == CSS_BST_GROOVE || style == CSS_BST_RIDGE || style == CSS_BST_INSET || style == CSS_BST_OUTSET);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `left` | `light top/` |  |  |
| `bottom` | `dark right/` |  |  |

**Returns:** `* on the 3D bevel`

---

<a id="set_rgb"></a>

### `set_rgb`

`function` | [gui/browser_ui.c:14425](../../gui/browser_ui.c#L14425)

```c
set_rgb(cr, (ui_rgb)
```

0xRRGGBB author colour -> theme RGB

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ui_rgb` |  |  |  |

> **Inherited:** Documentation from [`set_rgb`](#set_rgb) (gui/browser_ui_internal.h:120).

---

<a id="cairo_set_dash"></a>

### `cairo_set_dash`

`function` | [gui/browser_ui.c:14449](../../gui/browser_ui.c#L14449)

```c
cairo_set_dash(cr, (double[])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `double` |  |  |  |

---

<a id="cairo_set_dash"></a>

### `cairo_set_dash`

`function` | [gui/browser_ui.c:14452](../../gui/browser_ui.c#L14452)

```c
cairo_set_dash(cr, (double[])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `double` |  |  |  |

---

<a id="cairo_set_dash"></a>

### `cairo_set_dash`

`function` | [gui/browser_ui.c:14544](../../gui/browser_ui.c#L14544)

```c
cairo_set_dash(cr, (double[])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `double` |  |  |  |

---

<a id="cairo_set_dash"></a>

### `cairo_set_dash`

`function` | [gui/browser_ui.c:14546](../../gui/browser_ui.c#L14546)

```c
cairo_set_dash(cr, (double[])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `double` |  |  |  |

---

<a id="identically"></a>

### `identically`

`function` | [gui/browser_ui.c:14557](../../gui/browser_ui.c#L14557)

```c
* and the PDF exporter so both render identically (same fonts, colours, emphasis, * links and backgrounds). band_w is the full-bleed width for notice banners (the * window width on screen, the page wi
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fonts` | `same` |  |  |
| `backgrounds` | `* links and` |  |  |

**Returns:** `* and the PDF exporter so both render`

---

<a id="exactly"></a>

### `exactly`

`function` | [gui/browser_ui.c:14606](../../gui/browser_ui.c#L14606)

```c
* the resolved size exactly (like the SVG path above): routing through * paint_image_row would re-resolve a % width and compound it (tanda 42). */ repl_edges ed = replaced_edges(w->doc, blk, 0.0);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `above` | `like the SVG path` |  |  |

**Returns:** `routing through * paint_image_row would re-resolve a % width and compound it (tanda 42). */ repl_edges ed`

---

<a id="bg"></a>

### `bg`

`function` | [gui/browser_ui.c:14835](../../gui/browser_ui.c#L14835)

```c
* its own DISTINCT bg (an inline span highlight) still paints. */ int own_bid = row_owner_block_id(L, r);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `highlight` | `an inline span` |  |  |

**Returns:** `* its own DISTINCT`

---

<a id="rows"></a>

### `rows`

`function` | [gui/browser_ui.c:15066](../../gui/browser_ui.c#L15066)

```c
* RC_IMAGE rows (see its declaration);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `declaration` | `see its` |  |  |

**Returns:** `* RC_IMAGE`

---

<a id="fragment"></a>

### `fragment`

`function` | [gui/browser_ui.c:15067](../../gui/browser_ui.c#L15067)

```c
* first fragment (rc_frag.block_id, stamped at flow_emit_frag time) -- using * blk->block_id alo...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `block_id` | `rc_frag.` |  |  |
| `time` | `stamped at flow_emit_frag` |  |  |

**Returns:** `* first`

*Called by:* [`LN_MAX_FRAGMENT`](include.link_nav.h.md#ln_max_fragment)

---

<a id="made"></a>

### `made`

`function` | [gui/browser_ui.c:15637](../../gui/browser_ui.c#L15637)

```c
* its zero channels made (255,255,255,alpha 0) -- an invalid * premultiplied value Cairo composites as ADDITIVE white over * everything behind the group. Filter the straight colour of * the pixels tha
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `255` |  |  |  |
| `255` |  |  |  |
| `255` |  |  |  |
| `alpha` |  |  |  |

**Returns:** `* its zero channels`

---

<a id="the"></a>

### `the`

`function` | [gui/browser_ui.c:15741](../../gui/browser_ui.c#L15741)

```c
* the (already filtered) group with the shadow color, blur it, and * paint it under the group at the declared offset -- the shadow * follows the real content shape (PNG transparency, glyphs), not * th
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `filtered` | `already` |  |  |

**Returns:** `*`

---

<a id="limits"></a>

### `limits`

`function` | [gui/browser_ui.c:15827](../../gui/browser_ui.c#L15827)

```c
* documents narrower v1 limits (no overflow:hidden, no negative z-index). A box * grouped this w...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `hidden` | `no overflow:` |  |  |
| `index` | `no negative z-` |  |  |

**Returns:** `* documents narrower v1`

---

<a id="fill"></a>

### `fill`

`function` | [gui/browser_ui.c:15926](../../gui/browser_ui.c#L15926)

```c
* fill (paint_content_row's r->bg_rgb branch) cascades the SAME author * background-color as the box, but paints in the caller's separate row pass -- * left ungrouped, it shows as a solid, un-faded re
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `branch` | `paint_content_row's r->bg_rgb` |  |  |

**Returns:** `*`

---

<a id="bui_pop_group_composite"></a>

### `bui_pop_group_composite`

`function` | [gui/browser_ui.c:16014](../../gui/browser_ui.c#L16014)

```c
bui_pop_group_composite(cr, def, now_ms() - w->page_load_mono_ms, bx, left, origin, ...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `page_load_mono_ms` | `now_ms() - w->` |  |  |
| `...` |  |  |  |

---

<a id="compositing"></a>

### `compositing`

`function` | [gui/browser_ui.c:16030](../../gui/browser_ui.c#L16030)

```c
* * Group compositing (M1.1 increments 3-4): a box that forms a CSS stacking context * (box_forms_stacking_context: opacity<1, mix-blend != normal, isolation:isolate, * transform != none, or the posit
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `increments` | `M1.1 3-4` |  |  |

**Returns:** `a box that forms a CSS stacking context * (box_forms_stacking_context: opacity<1, mix-blend !`

---

<a id="box"></a>

### `box`

`function` | [gui/browser_ui.c:16322](../../gui/browser_ui.c#L16322)

```c
* content belongs to that box (painted by its own positioned entry). */ if (sub == NULL)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `entry` | `painted by its own positioned` |  |  |

**Returns:** `* content belongs to that`

---

<a id="bui_pop_group_composite"></a>

### `bui_pop_group_composite`

`function` | [gui/browser_ui.c:16466](../../gui/browser_ui.c#L16466)

```c
bui_pop_group_composite(cr, cdef, now_ms() - w->page_load_mono_ms, &L->boxes[j], left, origin, ...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `page_load_mono_ms` | `now_ms() - w->` |  |  |
| `j` | `&L->boxes[ ]` |  |  |
| `...` |  |  |  |

---

<a id="bui_pop_group_composite"></a>

### `bui_pop_group_composite`

`function` | [gui/browser_ui.c:16875](../../gui/browser_ui.c#L16875)

```c
bui_pop_group_composite(cr, def, now_ms() - w->page_load_mono_ms, bx, left, origin, ...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `page_load_mono_ms` | `now_ms() - w->` |  |  |
| `...` |  |  |  |

---

<a id="once"></a>

### `once`

`function` | [gui/browser_ui.c:16972](../../gui/browser_ui.c#L16972)

```c
* box the layout never placed loads at once (fail open);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `open` | `fail` |  |  |

**Returns:** `* box the layout never placed loads at`

---

<a id="ui_render_viewport_w"></a>

### `ui_render_viewport_w`

`function` | [gui/browser_ui.c:17508](../../gui/browser_ui.c#L17508)

```c
int ui_render_viewport_w(void)
```

The fixed canvas width (px) every headless render (ui_render_png/pdf, ui_dump_layout) lays out at.

The headless driver feeds it to tab_set_viewport_w so @media width queries match the width the page is actually painted at.

**Returns:** `int`

> **Inherited:** Documentation from [`ui_render_viewport_w`](#ui_render_viewport_w) (include/ui.h:156).

---

<a id="caller"></a>

### `caller`

`function` | [gui/browser_ui.c:18006](../../gui/browser_ui.c#L18006)

```c
* caller (freedom.c --download-pdf) owns the fetch/parse pipeline and supplies the * out_path ve...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pdf` | `freedom.c --download-` |  |  |

**Returns:** `*`

---

<a id="ui_render_png"></a>

### `ui_render_png`

`function` | [gui/browser_ui.c:18029](../../gui/browser_ui.c#L18029)

```c
ui_status ui_render_png(const rd_doc *doc, const char *out_path, long *out_h)
```

Headless PNG export (no Wayland; see include/ui.h).

One full-height bitmap of the whole page, the cheapest artifact for visual review (no PDF rasterise step). Same zeroed-window setup as ui_render_pdf.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `out_path` | `char *` |  |  |
| `out_h` | `long *` |  |  |

**Returns:** `ui_status`

---

<a id="origin"></a>

### `origin`

`function` | [gui/browser_ui.c:18085](../../gui/browser_ui.c#L18085)

```c
* top_url is the page origin (https or file://);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `file` | `https or ://` |  |  |

**Returns:** `* top_url is the page`

---

<a id="ui_render_png_images"></a>

### `ui_render_png_images`

`function` | [gui/browser_ui.c:18122](../../gui/browser_ui.c#L18122)

```c
ui_status ui_render_png_images(const rd_doc *doc, tab *t, const char *top_url, tab_fetch_fn img_fetch, void *fetch_ctx, const char *out_path, long *out_h)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `t` | `tab *` |  |  |
| `top_url` | `char *` |  |  |
| `img_fetch` | `tab_fetch_fn` |  |  |
| `fetch_ctx` | `void *` |  |  |
| `out_path` | `char *` |  |  |
| `out_h` | `long *` |  |  |

**Returns:** `ui_status`

---

<a id="ui_render_png_frames"></a>

### `ui_render_png_frames`

`function` | [gui/browser_ui.c:18128](../../gui/browser_ui.c#L18128)

```c
ui_status ui_render_png_frames(const rd_doc *doc, tab *t, const char *top_url, tab_fetch_fn img_fetch, void *fetch_ctx, struct fh_host *frames, const char *out_path, long *out_h)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `t` | `tab *` |  |  |
| `top_url` | `char *` |  |  |
| `img_fetch` | `tab_fetch_fn` |  |  |
| `fetch_ctx` | `void *` |  |  |
| `frames` | `struct fh_host *` |  |  |
| `out_path` | `char *` |  |  |
| `out_h` | `long *` |  |  |

**Returns:** `ui_status`

---

<a id="ui_render_pdf_images"></a>

### `ui_render_pdf_images`

`function` | [gui/browser_ui.c:18134](../../gui/browser_ui.c#L18134)

```c
ui_status ui_render_pdf_images(const rd_doc *doc, tab *t, const char *top_url, tab_fetch_fn img_fetch, void *fetch_ctx, const char *out_path, long *out_pages)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `t` | `tab *` |  |  |
| `top_url` | `char *` |  |  |
| `img_fetch` | `tab_fetch_fn` |  |  |
| `fetch_ctx` | `void *` |  |  |
| `out_path` | `char *` |  |  |
| `out_pages` | `long *` |  |  |

**Returns:** `ui_status`

---

<a id="ui_dump_layout"></a>

### `ui_dump_layout`

`function` | [gui/browser_ui.c:18149](../../gui/browser_ui.c#L18149)

```c
ui_status ui_dump_layout(const rd_doc *doc)
```

Headless layout dump: runs the same layout_doc + position_doc pass as the on-screen/PNG renderer and prints the resolved box geometry (in-flow boxes and out-of-flow positioned boxes) to stdout as agent-readable text.

This is the layout-side counterpart to --dump-dom (which prints the pre-layout render tree): it makes the EFFECT of the layout engine verifiable without a display or a rasterised image (CI, an AI agent) — the Stacking/positioning bugs that a PNG would reveal are inspectable as plain numbers. See `--dump-layout` in spec/freedom.md. Pure I/O on already-resolved, already-fuzzed data; no socket, no file, no mutation of the doc.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |

**Returns:** `ui_status`

---

<a id="in"></a>

### `in`

`function` | [gui/browser_ui.c:18171](../../gui/browser_ui.c#L18171)

```c
* a line landed in (Stage 3), which no other dump shows. Text stays out (it is * --dump-dom's job);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `Stage` |  |  |  |

**Returns:** `* a l`

---

<a id="firefox"></a>

### `Firefox`

`function` | [gui/browser_ui.c:18505](../../gui/browser_ui.c#L18505)

```c
* on its face does in Firefox (spec/page_view.md, tanda 40). */ static const rd_block *submit_pro...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/page_view.` |  |  |
| `tanda` |  |  |  |

**Returns:** `* on its face does in`

---

<a id="there"></a>

### `there`

`function` | [gui/browser_ui.c:18759](../../gui/browser_ui.c#L18759)

```c
* pointer there (the "Sign in with Google" button and the hCaptcha challenge are iframes). * Returns 1 when the press landed on a frame box (consumed: the top document never sees it). */ static const
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `iframes` | `the "Sign in with Google" button and the hCaptcha challenge are` |  |  |

**Returns:** `* pointer`

---

<a id="srq_smooth"></a>

### `SRQ_SMOOTH`

`function` | [gui/browser_ui.c:18852](../../gui/browser_ui.c#L18852)

```c
* lets SRQ_SMOOTH (or SRQ_AUTO under root scroll-behavior: smooth) animate. Returns 1 when * the...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `smooth` | `or SRQ_AUTO under root scroll-behavior:` |  |  |

**Returns:** `* lets`

---

<a id="started"></a>

### `started`

`function` | [gui/browser_ui.c:18902](../../gui/browser_ui.c#L18902)

```c
* fragment navigation they started (the hash set again) supersedes this one. */ static void scrol...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `again` | `the hash set` |  |  |

**Returns:** `* fragment navigation they`

---

<a id="reference"></a>

### `reference`

`function` | [gui/browser_ui.c:19077](../../gui/browser_ui.c#L19077)

```c
* reference (downgrade, foreign scheme, no resolvable base) navigates nowhere: * hostile content...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `scheme` | `foreign` |  |  |
| `base` | `no resolvable` |  |  |

**Returns:** `*`

---

<a id="load"></a>

### `load`

`function` | [gui/browser_ui.c:19099](../../gui/browser_ui.c#L19099)

```c
* without a load (spec/anchor.md);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/anchor.` |  |  |

**Returns:** `* without a`

---

<a id="click"></a>

### `click`

`function` | [gui/browser_ui.c:19155](../../gui/browser_ui.c#L19155)

```c
* applied like a click (handlers may mutate the DOM, send, navigate). */ static void input_pump(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `DOM` | `handlers may mutate the` |  |  |

**Returns:** `* applied like a`

---

<a id="sf_ws_url_check"></a>

### `sf_ws_url_check`

`function` | [gui/browser_ui.c:19249](../../gui/browser_ui.c#L19249)

```c
&& sf_ws_url_check(op->data) == SF_OK && rp_host_of(op->data, host, sizeof host) == 0 && hb_check_subresource(w->hosts, host, 1) != HB_BLOCK);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `op->` |  |  |

**Returns:** `&&`

---

<a id="more"></a>

### `more`

`function` | [gui/browser_ui.c:19683](../../gui/browser_ui.c#L19683)

```c
* more (a reply, a close);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `reply` | `a` |  |  |
| `close` | `a` |  |  |

**Returns:** `*`

---

<a id="vcl_layout"></a>

### `vcl_layout`

`function` | [gui/browser_ui.c:19938](../../gui/browser_ui.c#L19938)

```c
&& vcl_layout(w->video_rect.x, w->video_rect.y, w->video_rect.w, w->video_rect.h, &g);
```

Lays out the bar inside the video rect (x,y,w,h).

Returns 1 and fills *g, or 0 (and zeroes *g) when the rect is too small or not finite: then there is no bar.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `w->video_rect.` |  |  |
| `y` | `w->video_rect.` |  |  |
| `w` | `w->video_rect.` |  |  |
| `h` | `w->video_rect.` |  |  |
| `g` |  |  |  |

**Returns:** `&&`

> **Inherited:** Documentation from [`vcl_layout`](#vcl_layout) (include/video_controls.h:47).

---

<a id="get"></a>

### `GET`

`function` | [gui/browser_ui.c:20040](../../gui/browser_ui.c#L20040)

```c
* the network under weaker rules than a GET (Zero Trust). */ static void do_submit_post(browser_w...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `Trust` | `Zero` |  |  |

**Returns:** `* the network under weaker rules than a`

---

<a id="resizes"></a>

### `resizes`

`function` | [gui/browser_ui.c:20913](../../gui/browser_ui.c#L20913)

```c
* when the window resizes (a no-op for the other modes). */ if (w->reader) apply_theme(w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `modes` | `a no-op for the other` |  |  |

**Returns:** `* when the window`

---

<a id="wl_array_for_each"></a>

### `wl_array_for_each`

`function` | [gui/browser_ui.c:20921](../../gui/browser_ui.c#L20921)

```c
wl_array_for_each(st, states)
```

---

<a id="element"></a>

### `element`

`function` | [gui/browser_ui.c:20978](../../gui/browser_ui.c#L20978)

```c
* cursor:pointer element (a JS-driven button/div, not just an <a>) shows the hand * even without...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `div` | `a JS-driven button/` |  |  |
| `a` | `not just an < >` |  |  |

**Returns:** `* cursor:pointer`

---

<a id="sees"></a>

### `sees`

`function` | [gui/browser_ui.c:21588](../../gui/browser_ui.c#L21588)

```c
* what the user already sees (present-trust included). */ wc_caps wc = page_wc(w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `included` | `present-trust` |  |  |

**Returns:** `* what the user already`

---

<a id="down"></a>

### `down`

`function` | [gui/browser_ui.c:21876](../../gui/browser_ui.c#L21876)

```c
* defined further down (after dispatch_js_event) but called from ptr_enter/leave * /motion too. */ static void dispatch_mouse_event(browser_window *w, dom_node_id node_id, const char *event_type, int
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dispatch_js_event` | `after` |  |  |

**Returns:** `* defined further`

---

<a id="loop"></a>

### `loop`

`function` | [gui/browser_ui.c:22595](../../gui/browser_ui.c#L22595)

```c
* we return to the event loop (without this, the clipboard offer stays queued * and a paste that follows immediately might miss it). */ wl_display_roundtrip(w->display);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `this` | `without` |  |  |
| `it` | `the clipboard offer stays queued * and a paste that follows immediately might miss` |  |  |

**Returns:** `* we return to the event`

---

<a id="ui_run_browser"></a>

### `ui_run_browser`

`function` | [gui/browser_ui.c:23681](../../gui/browser_ui.c#L23681)

```c
ui_status ui_run_browser(const char *start_url_arg)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `start_url_arg` | `char *` |  |  |

**Returns:** `ui_status`

*Called by:* [`main`](src.freedom.c.md#main)

---

<a id="saving"></a>

### `saving`

`function` | [gui/browser_ui.c:23706](../../gui/browser_ui.c#L23706)

```c
* disables saving (never clobber);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `clobber` | `never` |  |  |

**Returns:** `* disables`

---

<a id="redraws"></a>

### `redraws`

`function` | [gui/browser_ui.c:23812](../../gui/browser_ui.c#L23812)

```c
* so a large page with frequent redraws (spinner, JS ticks, video frames) * never hits "Data too big for buffer". A 4 KiB buffer overflows when * accumulated messages exceed that, since manual flushes
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ticks` | `JS` |  |  |
| `frames` | `video` |  |  |

**Returns:** `* so a large page with frequent`

---

<a id="moves"></a>

### `moves`

`function` | [gui/browser_ui.c:23825](../../gui/browser_ui.c#L23825)

```c
* client that stops reading its socket while the pointer moves (spec/wl_guard.md). */ if (getenv("FREEDOM_NO_WL_GUARD") == NULL) w.wl_guard = wlg_start(w.display);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/wl_guard.` |  |  |

**Returns:** `* client that stops reading its socket while the pointer`

---

<a id="cost"></a>

### `cost`

`function` | [gui/browser_ui.c:24175](../../gui/browser_ui.c#L24175)

```c
* measured cost (floor 33 ms = the existing ~30 fps ceiling): * cheap pages paint at...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ms` | `floor 33` | `the existing ~30 fps ceiling` |  |

**Returns:** `* cheap pages paint at...`

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/browser_ui.c:12](../../gui/browser_ui.c#L12)

```c
#define _GNU_SOURCE
```

---

<a id="ui_margin"></a>

### `UI_MARGIN`

`macro` | [gui/browser_ui.c:123](../../gui/browser_ui.c#L123)

```c
#define UI_MARGIN
```

---

<a id="ui_btn_left"></a>

### `UI_BTN_LEFT`

`macro` | [gui/browser_ui.c:124](../../gui/browser_ui.c#L124)

```c
#define UI_BTN_LEFT
```

---

<a id="ui_btn_middle"></a>

### `UI_BTN_MIDDLE`

`macro` | [gui/browser_ui.c:125](../../gui/browser_ui.c#L125)

```c
#define UI_BTN_MIDDLE
```

BTN_LEFT

---

<a id="ui_list_indent"></a>

### `UI_LIST_INDENT`

`macro` | [gui/browser_ui.c:129](../../gui/browser_ui.c#L129)

```c
#define UI_LIST_INDENT
```

Left indent (px) per UA-padded list level: the HTML UA sheet gives ul/ol `padding-inline-start: 40px` (HTML rendering 15.3.7).

A level whose padding the author declared does not count (page_view), its padding goes through the box model.

---

<a id="ui_scrollbar_w"></a>

### `UI_SCROLLBAR_W`

`macro` | [gui/browser_ui.c:134](../../gui/browser_ui.c#L134)

```c
#define UI_SCROLLBAR_W
```

Vertical scrollbar in the content area's right gutter.

The gutter width is always reserved (subtracted from the content width) so the scroll affordance and the click hit-test share one geometry and never overlap the text.

---

<a id="ui_scrollbar_min"></a>

### `UI_SCROLLBAR_MIN`

`macro` | [gui/browser_ui.c:135](../../gui/browser_ui.c#L135)

```c
#define UI_SCROLLBAR_MIN
```

reserved gutter width on the content's right edge

---

<a id="ui_scrollbar_pad"></a>

### `UI_SCROLLBAR_PAD`

`macro` | [gui/browser_ui.c:136](../../gui/browser_ui.c#L136)

```c
#define UI_SCROLLBAR_PAD
```

minimum thumb height so it stays grabbable

---

<a id="ui_resize_margin"></a>

### `UI_RESIZE_MARGIN`

`macro` | [gui/browser_ui.c:140](../../gui/browser_ui.c#L140)

```c
#define UI_RESIZE_MARGIN
```

Border band (px) that starts an interactive window resize when dragged, used only with client-side decorations (the compositor handles edges under SSD).

---

<a id="ui_cursor_size"></a>

### `UI_CURSOR_SIZE`

`macro` | [gui/browser_ui.c:143](../../gui/browser_ui.c#L143)

```c
#define UI_CURSOR_SIZE
```

The pointer cursor size (the application menu geometry lives in app_menu.h).

---

<a id="ui_toast_pad"></a>

### `UI_TOAST_PAD`

`macro` | [gui/browser_ui.c:144](../../gui/browser_ui.c#L144)

```c
#define UI_TOAST_PAD
```

themed cursor size in px (XCURSOR_SIZE default)

---

<a id="omni_max_sugg"></a>

### `OMNI_MAX_SUGG`

`macro` | [gui/browser_ui.c:145](../../gui/browser_ui.c#L145)

```c
#define OMNI_MAX_SUGG
```

padding inside the toast banner

---

<a id="ui_two_pi"></a>

### `UI_TWO_PI`

`macro` | [gui/browser_ui.c:147](../../gui/browser_ui.c#L147)

```c
#define UI_TWO_PI
```

height of one omnibox suggestion row

---

<a id="ui_input_pad"></a>

### `UI_INPUT_PAD`

`macro` | [gui/browser_ui.c:151](../../gui/browser_ui.c#L151)

```c
#define UI_INPUT_PAD
```

Form control geometry: inner padding of a text box, the preferred text-box width (clamped to the content width), and the horizontal padding of a button.

---

<a id="ui_control_font"></a>

### `UI_CONTROL_FONT`

`macro` | [gui/browser_ui.c:154](../../gui/browser_ui.c#L154)

```c
#define UI_CONTROL_FONT
```

The form-control font: Firefox's `font: -moz-field` is 13.333px whatever the page's body size (HTML Rendering 15.5.x via the UA sheet).

---

<a id="ui_input_measure_w"></a>

### `UI_INPUT_MEASURE_W`

`macro` | [gui/browser_ui.c:160](../../gui/browser_ui.c#L160)

```c
#define UI_INPUT_MEASURE_W
```

The default width of a text field: Firefox's `size=20` field at its 13.33px control font, measured border box (180px).

ONE value for both the width a flex item reserves and the width the field paints -- they were 175 and 360, so a measured item overflowed its own slot. A real intrinsic-width model (size, font) is roadmap R11.

---

<a id="ui_input_width"></a>

### `UI_INPUT_WIDTH`

`macro` | [gui/browser_ui.c:161](../../gui/browser_ui.c#L161)

```c
#define UI_INPUT_WIDTH
```

---

<a id="ui_button_hpad"></a>

### `UI_BUTTON_HPAD`

`macro` | [gui/browser_ui.c:162](../../gui/browser_ui.c#L162)

```c
#define UI_BUTTON_HPAD
```

---

<a id="ui_form_fields_max"></a>

### `UI_FORM_FIELDS_MAX`

`macro` | [gui/browser_ui.c:163](../../gui/browser_ui.c#L163)

```c
#define UI_FORM_FIELDS_MAX
```

Firefox button: 6px padding + 1px border

---

<a id="ui_underline_offset"></a>

### `UI_UNDERLINE_OFFSET`

`macro` | [gui/browser_ui.c:168](../../gui/browser_ui.c#L168)

```c
#define UI_UNDERLINE_OFFSET
```

Link/author text-decoration geometry, expressed relative to the run's font so it scales with heading-sized text.

Underline offset is below the baseline; the line-through sits over the x-height and the overline above the ascent.

---

<a id="ui_underline_thick"></a>

### `UI_UNDERLINE_THICK`

`macro` | [gui/browser_ui.c:169](../../gui/browser_ui.c#L169)

```c
#define UI_UNDERLINE_THICK
```

---

<a id="ui_strike_offset"></a>

### `UI_STRIKE_OFFSET`

`macro` | [gui/browser_ui.c:170](../../gui/browser_ui.c#L170)

```c
#define UI_STRIKE_OFFSET
```

---

<a id="ui_overline_offset"></a>

### `UI_OVERLINE_OFFSET`

`macro` | [gui/browser_ui.c:171](../../gui/browser_ui.c#L171)

```c
#define UI_OVERLINE_OFFSET
```

above the baseline (≈ through the x-height)

---

<a id="ui_slice_max"></a>

### `UI_SLICE_MAX`

`macro` | [gui/browser_ui.c:175](../../gui/browser_ui.c#L175)

```c
#define UI_SLICE_MAX
```

Largest text slice measured/drawn at once (one word, or one clipped label).

Words longer than this are still placed, just measured up to the cap.

---

<a id="aa_queue_max"></a>

### `AA_QUEUE_MAX`

`macro` | [gui/browser_ui.c:186](../../gui/browser_ui.c#L186)

```c
#define AA_QUEUE_MAX
```

---

<a id="ui_hot_none"></a>

### `UI_HOT_NONE`

`macro` | [gui/browser_ui.c:193](../../gui/browser_ui.c#L193)

```c
#define UI_HOT_NONE
```

---

<a id="ui_hot_part"></a>

### `UI_HOT_PART`

`macro` | [gui/browser_ui.c:194](../../gui/browser_ui.c#L194)

```c
#define UI_HOT_PART(h)
```

---

<a id="ui_hot_tab"></a>

### `UI_HOT_TAB`

`macro` | [gui/browser_ui.c:195](../../gui/browser_ui.c#L195)

```c
#define UI_HOT_TAB(h)
```

*Calls:* [`block`](include.box_style.h.md#block)

---

<a id="ui_image_max_body"></a>

### `UI_IMAGE_MAX_BODY`

`macro` | [gui/browser_ui.c:208](../../gui/browser_ui.c#L208)

```c
#define UI_IMAGE_MAX_BODY
```

Hard cap on the response body of an image subresource (a PNG/JPEG; the decoder bounds the decoded pixels further).

Keeps a hostile server from streaming forever.

---

<a id="ui_max_tabs"></a>

### `UI_MAX_TABS`

`macro` | [gui/browser_ui.c:252](../../gui/browser_ui.c#L252)

```c
#define UI_MAX_TABS
```

Maximum concurrent tabs.

Bounded so the per-tab snapshot array is a fixed, auditable size (no unbounded growth from a hostile page opening tabs; this browser never opens a tab on a page's behalf anyway).

*Calls:* [`context`](#context), [`yet`](#yet), [`identity`](src.js_dom_ext.c.md#identity), [`control`](src.page_view.c.md#control), [`frames`](src.tab.c.md#frames)

---

<a id="ui_reader_column_w"></a>

### `UI_READER_COLUMN_W`

`macro` | [gui/browser_ui.c:775](../../gui/browser_ui.c#L775)

```c
#define UI_READER_COLUMN_W
```

Comfortable reading-column width (px) used by distraction-free mode: the text is centered in a column no wider than this, so long lines do not sprawl edge to edge.

*Calls:* [`ui_theme_for`](gui.bui_theme.c.md#ui_theme_for), [`zm_apply`](include.zoom.h.md#zm_apply), [`zm_scale`](include.zoom.h.md#zm_scale)

---

<a id="js_nav_max"></a>

### `JS_NAV_MAX`

`macro` | [gui/browser_ui.c:2700](../../gui/browser_ui.c#L2700)

```c
#define JS_NAV_MAX
```

Cap on consecutive JS-driven navigations (location.href=) without a settling page, so a hostile redirect loop cannot pin the browser.

Reset when a page settles.

---

<a id="hist_step_depth_max"></a>

### `HIST_STEP_DEPTH_MAX`

`macro` | [gui/browser_ui.c:2702](../../gui/browser_ui.c#L2702)

```c
#define HIST_STEP_DEPTH_MAX
```

Nested history steps a page can chain (a popstate handler that calls back()).

---

<a id="rc_table_solved_n"></a>

### `RC_TABLE_SOLVED_N`

`macro` | [gui/browser_ui.c:4279](../../gui/browser_ui.c#L4279)

```c
#define RC_TABLE_SOLVED_N
```

---

<a id="rc_ibox_max"></a>

### `RC_IBOX_MAX`

`macro` | [gui/browser_ui.c:4432](../../gui/browser_ui.c#L4432)

```c
#define RC_IBOX_MAX
```

---

<a id="rc_box_stack_max"></a>

### `RC_BOX_STACK_MAX`

`macro` | [gui/browser_ui.c:4434](../../gui/browser_ui.c#L4434)

```c
#define RC_BOX_STACK_MAX
```

---

<a id="rc_float_max"></a>

### `RC_FLOAT_MAX`

`macro` | [gui/browser_ui.c:4438](../../gui/browser_ui.c#L4438)

```c
#define RC_FLOAT_MAX
```

Live float exclusions one layout state tracks (anti-DoS).

A ninth float is dropped, so a pathological page overlaps a float instead of losing content.

---

<a id="rc_float_fit_min"></a>

### `RC_FLOAT_FIT_MIN`

`macro` | [gui/browser_ui.c:4445](../../gui/browser_ui.c#L4445)

```c
#define RC_FLOAT_FIT_MIN
```

Narrowest strip beside a float that still counts as room for a line box.

Below it the line is shifted under the float instead (CSS 2.1 9.5). It is a width in px, not a heuristic about content: a strip narrower than one average word cannot hold a line box, and pretending it can is what makes text paint on top of the float.

*Calls:* [`line`](#line), [`margin`](#margin), [`block`](include.box_style.h.md#block)

---

<a id="rc_glue_tail_max"></a>

### `RC_GLUE_TAIL_MAX`

`macro` | [gui/browser_ui.c:5197](../../gui/browser_ui.c#L5197)

```c
#define RC_GLUE_TAIL_MAX
```

Fragments of a glued word tail flow_text_block may carry to the next line.

*Calls:* [`bx_line_height_px`](include.box_style.h.md#bx_line_height_px), [`pv_content_hidden`](src.page_view.c.md#pv_content_hidden)

---

<a id="flex_measure_w"></a>

### `FLEX_MEASURE_W`

`macro` | [gui/browser_ui.c:6628](../../gui/browser_ui.c#L6628)

```c
#define FLEX_MEASURE_W
```

Wrap threshold used when measuring an item's MAX-CONTENT width: wide enough that no realistic line wraps, small enough to stay far from any overflow in the accumulating pen arithmetic.

---

<a id="flex_min_measure_w"></a>

### `FLEX_MIN_MEASURE_W`

`macro` | [gui/browser_ui.c:6633](../../gui/browser_ui.c#L6633)

```c
#define FLEX_MIN_MEASURE_W
```

The other end of the same measuring stick: flowed this narrow, every legal break is taken, so the widest resulting line IS the item's MIN-CONTENT width (CSS Sizing 3 5.1).

Like FLEX_MEASURE_W it is a measurement device, not a layout value -- no rendered geometry is ever placed at this width.

---

<a id="balance_max_lines"></a>

### `BALANCE_MAX_LINES`

`macro` | [gui/browser_ui.c:6880](../../gui/browser_ui.c#L6880)

```c
#define BALANCE_MAX_LINES
```

text-wrap: balance: the narrowest width (to 1px) that keeps the line count the block has at W, for 2..BALANCE_MAX_LINES lines (Gecko balances up to 10).

0 = leave the block alone.

---

<a id="rc_atom_scan"></a>

### `RC_ATOM_SCAN`

`macro` | [gui/browser_ui.c:7222](../../gui/browser_ui.c#L7222)

```c
#define RC_ATOM_SCAN
```

An inline-block WITH TEXT that opens a line whose line goes on after it: the badge in `<span class=badge>972</span> likes`.

It is an atom of that line exactly as when text precedes it (CSS 2.1 9.2.2: inline-level wherever it sits); opened as a block it flushed the line and the rest of the sentence dropped to the next one. Only an atom made of plain runs of its own box qualifies -- a structured inline-block (a card with block children) keeps the block treatment. Bounded scan (RC_ATOM_SCAN runs).

---

<a id="rc_col_free_max"></a>

### `RC_COL_FREE_MAX`

`macro` | [gui/browser_ui.c:8857](../../gui/browser_ui.c#L8857)

```c
#define RC_COL_FREE_MAX
```

The free space of a flex column that flows as block (spec/flex_layout.md, tanda 44), spent when its box closes: the children that claim a share (rc_box.col_grow / col_mauto, only ever set under such a column) grow or are pushed down, and everything after each one moves with it.

Every claim inside this box is consumed here, so a grandchild's claim (its own column already closed) is never spent twice. Rows and boxes carry absolute tops; fragments ride their row.

---

<a id="rc_max_out_of_flow"></a>

### `RC_MAX_OUT_OF_FLOW`

`macro` | [gui/browser_ui.c:9893](../../gui/browser_ui.c#L9893)

```c
#define RC_MAX_OUT_OF_FLOW
```

Stage 2: positioned blocks (absolute/fixed) that were skipped from the in-flow pass are recorded here for position_doc to lay out afterwards.

The cap mirrors PV's per-page container cap; a hostile page cannot exceed it.

---

<a id="rc_oof_pending"></a>

### `RC_OOF_PENDING`

`macro` | [gui/browser_ui.c:9953](../../gui/browser_ui.c#L9953)

```c
#define RC_OOF_PENDING
```

An out-of-flow box met before its parent box has opened (`li::before{position:absolute}` is the first thing in its <li>): its static position is where the parent's first line starts, known only once the next in-flow run has opened that box.

---

<a id="rc_defer_cols"></a>

### `RC_DEFER_COLS`

`macro` | [gui/browser_ui.c:10083](../../gui/browser_ui.c#L10083)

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

`macro` | [gui/browser_ui.c:10084](../../gui/browser_ui.c#L10084)

```c
#define RC_DEFER_RANGES
```

---

<a id="rc_defer_band_runs"></a>

### `RC_DEFER_BAND_RUNS`

`macro` | [gui/browser_ui.c:10168](../../gui/browser_ui.c#L10168)

```c
#define RC_DEFER_BAND_RUNS
```

Partition band [start, end) by defer key (spec/float.md §7d.2): a real band carries several outer founders (stories under 6, the aside under 67, footer nav under 75/89, plus single-level floats like the fortune quote under their own id).

Appends each key's maximal runs to its deferred column and returns the number of distinct keys. Returns -1 (lay the whole band inline, today's path, fail-open) when the band has no nesting at all (no oid and no id naming an outer founder: the byte-identical fast path for ordinary float pages) or any bound would overflow. OOF blocks ride the run they sit in (grouping and flow skip them with the same predicate, so they break nothing).

---

<a id="rc_ibox_align_slack"></a>

### `RC_IBOX_ALIGN_SLACK`

`macro` | [gui/browser_ui.c:13699](../../gui/browser_ui.c#L13699)

```c
#define RC_IBOX_ALIGN_SLACK
```

An inline-level box is placed at its fragments' pen position, but the painter shifts the fragments by their row's text-align offset at paint time: without the same shift the pill of a centred `<a style="background;padding">` stayed at the line start while its label was drawn centred (gnu.org's Donate buttons: empty pills on the left).

---

<a id="bui_conic_slices"></a>

### `BUI_CONIC_SLICES`

`macro` | [gui/browser_ui.c:14026](../../gui/browser_ui.c#L14026)

```c
#define BUI_CONIC_SLICES
```

---

<a id="row_paint_all"></a>

### `ROW_PAINT_ALL`

`macro` | [gui/browser_ui.c:14764](../../gui/browser_ui.c#L14764)

```c
#define ROW_PAINT_ALL
```

---

<a id="row_paint_band"></a>

### `ROW_PAINT_BAND`

`macro` | [gui/browser_ui.c:14765](../../gui/browser_ui.c#L14765)

```c
#define ROW_PAINT_BAND
```

---

<a id="row_paint_content"></a>

### `ROW_PAINT_CONTENT`

`macro` | [gui/browser_ui.c:14766](../../gui/browser_ui.c#L14766)

```c
#define ROW_PAINT_CONTENT
```

---

<a id="ov_max_depth"></a>

### `OV_MAX_DEPTH`

`macro` | [gui/browser_ui.c:14988](../../gui/browser_ui.c#L14988)

```c
#define OV_MAX_DEPTH
```

Max overflow:hidden nesting depth (anti-DoS).

---

<a id="h2r"></a>

### `H2R`

`macro` | [gui/browser_ui.c:15693](../../gui/browser_ui.c#L15693)

```c
#define H2R(p,q,t)
```

---

<a id="pdf_page_w"></a>

### `PDF_PAGE_W`

`macro` | [gui/browser_ui.c:17327](../../gui/browser_ui.c#L17327)

```c
#define PDF_PAGE_W
```

PDF page geometry: US Letter at 72 dpi (Cairo's PDF user-space unit is 1 point = 1/72 inch), with a uniform margin.

---

<a id="pdf_margin"></a>

### `PDF_MARGIN`

`macro` | [gui/browser_ui.c:17329](../../gui/browser_ui.c#L17329)

```c
#define PDF_MARGIN
```

---

<a id="png_page_w"></a>

### `PNG_PAGE_W`

`macro` | [gui/browser_ui.c:17495](../../gui/browser_ui.c#L17495)

```c
#define PNG_PAGE_W
```

PNG raster geometry: a single continuous bitmap (not paginated) of the whole page, sized to the laid-out content.

The width fixes the wrap column; the height follows the content but is capped so a hostile page cannot force an unbounded allocation (a taller page is clipped at PNG_MAX_H).

---

<a id="png_margin"></a>

### `PNG_MARGIN`

`macro` | [gui/browser_ui.c:17519](../../gui/browser_ui.c#L17519)

```c
#define PNG_MARGIN
```

Headless image padding.

0 by default: the PNG canvas IS the 1000px viewport, laid out edge to edge exactly like the reference renderer's headless screenshot (no scrollbar gutter, no window margins in either), so the two bitmaps share canvas AND content width 1:1 (spec/parity.md §4). A page can still opt into top whitespace via html_margin_top. Before, 24px here laid every headless page out 48px narrower than the reference at the same nominal width, and the absolute gap propagated down every inset chain (slashdot text 50px too narrow at every level once float columns started honouring boxes). Only the headless PNG/dump paths read this; the interactive window keeps its own margins + scrollbar gutter (content_width).

---

<a id="frame_box_max"></a>

### `FRAME_BOX_MAX`

`macro` | [gui/browser_ui.c:17753](../../gui/browser_ui.c#L17753)

```c
#define FRAME_BOX_MAX
```

---

<a id="box_hit_max"></a>

### `BOX_HIT_MAX`

`macro` | [gui/browser_ui.c:18597](../../gui/browser_ui.c#L18597)

```c
#define BOX_HIT_MAX
```

---

<a id="fbw_w"></a>

### `FBW_W`

`macro` | [gui/browser_ui.c:21049](../../gui/browser_ui.c#L21049)

```c
#define FBW_W
```

---

<a id="fbw_header"></a>

### `FBW_HEADER`

`macro` | [gui/browser_ui.c:21051](../../gui/browser_ui.c#L21051)

```c
#define FBW_HEADER
```

---

<a id="fbw_tabbar"></a>

### `FBW_TABBAR`

`macro` | [gui/browser_ui.c:21052](../../gui/browser_ui.c#L21052)

```c
#define FBW_TABBAR
```

---

<a id="fbw_top"></a>

### `FBW_TOP`

`macro` | [gui/browser_ui.c:21053](../../gui/browser_ui.c#L21053)

```c
#define FBW_TOP
```

---

<a id="fbw_tab_pad"></a>

### `FBW_TAB_PAD`

`macro` | [gui/browser_ui.c:21054](../../gui/browser_ui.c#L21054)

```c
#define FBW_TAB_PAD
```

y where the body starts, below the tab bar

---

<a id="fbw_pad"></a>

### `FBW_PAD`

`macro` | [gui/browser_ui.c:21055](../../gui/browser_ui.c#L21055)

```c
#define FBW_PAD
```

cells of padding each side of a tab label

---

<a id="fbw_line"></a>

### `FBW_LINE`

`macro` | [gui/browser_ui.c:21056](../../gui/browser_ui.c#L21056)

```c
#define FBW_LINE
```

---

<a id="fbw_gutter"></a>

### `FBW_GUTTER`

`macro` | [gui/browser_ui.c:21057](../../gui/browser_ui.c#L21057)

```c
#define FBW_GUTTER
```

---

<a id="fbw_min_split"></a>

### `FBW_MIN_SPLIT`

`macro` | [gui/browser_ui.c:21058](../../gui/browser_ui.c#L21058)

```c
#define FBW_MIN_SPLIT
```

---

<a id="fbw_max_split"></a>

### `FBW_MAX_SPLIT`

`macro` | [gui/browser_ui.c:21059](../../gui/browser_ui.c#L21059)

```c
#define FBW_MAX_SPLIT
```

---

<a id="fbw_copy_btn_w"></a>

### `FBW_COPY_BTN_W`

`macro` | [gui/browser_ui.c:21060](../../gui/browser_ui.c#L21060)

```c
#define FBW_COPY_BTN_W
```

---

<a id="timing_quiet_ms"></a>

### `TIMING_QUIET_MS`

`macro` | [gui/browser_ui.c:23593](../../gui/browser_ui.c#L23593)

```c
#define TIMING_QUIET_MS
```

Called every loop turn while FREEDOM_GUI_TIMING is set.

The page must stay idle with no new paint for TIMING_QUIET_MS before it counts; the reported time is the LAST PAINT, not the moment the quiet period ended. Returns the wake-up (ms) the poll must respect, or -1.

---

<a id="gui_eval_default_after_ms"></a>

### `GUI_EVAL_DEFAULT_AFTER_MS`

`macro` | [gui/browser_ui.c:23618](../../gui/browser_ui.c#L23618)

```c
#define GUI_EVAL_DEFAULT_AFTER_MS
```

Diagnostic, for reviewing the REAL window (CLAUDE.md: measure in the GUI, not headless): FREEDOM_GUI_EVAL=<js expression> is evaluated once against the live page worker FREEDOM_GUI_EVAL_AFTER_MS (default 15000) after the page loaded -- with the geometry, fonts and timers of a real session, which `--eval` cannot have -- and its value is written to FREEDOM_GUI_EVAL_OUT, followed by the frames' console lines.

An operator affordance like FREEDOM_GUI_SHOT: the expression comes from the environment, never from content. Returns the wake-up or -1.

---
