# `gui/bui_window.h`

> Source: [gui/bui_window.h:1](../../gui/bui_window.h#L1) | language `h` | coverage 58.3% | [API index](../index.md)

## Contents

- **Structs:** [`field_box`](#field_box), [`ui_input_state`](#ui_input_state), [`ui_image`](#ui_image), [`ui_bg_image`](#ui_bg_image), [`page_live`](#page_live), [`tab_ctx`](#tab_ctx), [`browser_window`](#browser_window), [`fip_hit`](#fip_hit), [`tab_page`](#tab_page), [`repl_edges`](#repl_edges), [`gui_sub_prep`](#gui_sub_prep), [`gui_net_ctx`](#gui_net_ctx), [`fetch_prep`](#fetch_prep), [`gui_load`](#gui_load), [`fetch_job`](#fetch_job), [`gui_load`](#gui_load)
- **Type Aliases:** [`ui_hot`](#ui_hot), [`asc`](#asc), [`bs`](#bs), [`addr`](#addr), [`freebug_window`](#freebug_window), [`pl`](#pl), [`ln`](#ln), [`allowlisted`](#allowlisted), [`write_fd`](#write_fd)
- **Functions:** [`painter`](#painter), [`fields`](#fields)
- **Macros:** [`UI_MARGIN`](#ui_margin), [`UI_BTN_LEFT`](#ui_btn_left), [`UI_BTN_MIDDLE`](#ui_btn_middle), [`UI_ACTIVATION_MS`](#ui_activation_ms), [`UI_DBLCLICK_MS`](#ui_dblclick_ms), [`UI_BTN_RIGHT`](#ui_btn_right), [`UI_LIST_INDENT`](#ui_list_indent), [`UI_SCROLLBAR_W`](#ui_scrollbar_w), [`UI_SCROLLBAR_MIN`](#ui_scrollbar_min), [`UI_ISCROLL_W`](#ui_iscroll_w), [`UI_SCROLLBAR_PAD`](#ui_scrollbar_pad), [`UI_RESIZE_MARGIN`](#ui_resize_margin), [`UI_CURSOR_SIZE`](#ui_cursor_size), [`UI_TOAST_PAD`](#ui_toast_pad), [`OMNI_MAX_SUGG`](#omni_max_sugg), [`UI_TWO_PI`](#ui_two_pi), [`UI_PLACEHOLDER_OPACITY`](#ui_placeholder_opacity), [`UI_FIELD_COLS`](#ui_field_cols), [`UI_FIELD_AVG_ADVANCE`](#ui_field_avg_advance), [`UI_FIELD_AVG_SERIF`](#ui_field_avg_serif), [`UI_AREA_ROWS`](#ui_area_rows), [`UI_AREA_SCROLL_W`](#ui_area_scroll_w), [`UI_TICK_SIZE`](#ui_tick_size), [`UI_FIELD_RADIUS`](#ui_field_radius), [`UI_SELECT_PAD_L`](#ui_select_pad_l), [`UI_SELECT_ARROW_W`](#ui_select_arrow_w), [`UI_SELECT_BOX_ARROW_W`](#ui_select_box_arrow_w), [`UI_SELECT_CHEVRON_W`](#ui_select_chevron_w), [`UI_INPUT_PAD`](#ui_input_pad), [`UI_CONTROL_FONT`](#ui_control_font), [`UI_INPUT_MEASURE_W`](#ui_input_measure_w), [`UI_INPUT_WIDTH`](#ui_input_width), [`UI_BUTTON_HPAD`](#ui_button_hpad), [`UI_FORM_FIELDS_MAX`](#ui_form_fields_max), [`UI_UNDERLINE_OFFSET`](#ui_underline_offset), [`UI_UNDERLINE_THICK`](#ui_underline_thick), [`UI_STRIKE_OFFSET`](#ui_strike_offset), [`UI_OVERLINE_OFFSET`](#ui_overline_offset), [`UI_SLICE_MAX`](#ui_slice_max), [`AA_QUEUE_MAX`](#aa_queue_max), [`UI_HOT_NONE`](#ui_hot_none), [`UI_HOT_PART`](#ui_hot_part), [`UI_HOT_TAB`](#ui_hot_tab), [`UI_IMAGE_MAX_BODY`](#ui_image_max_body), [`UI_MAX_TABS`](#ui_max_tabs), [`WIN_NAV_BROWSER`](#win_nav_browser), [`UI_READER_COLUMN_W`](#ui_reader_column_w), [`JS_NAV_MAX`](#js_nav_max), [`HIST_STEP_DEPTH_MAX`](#hist_step_depth_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class ui_hot
    <<type_alias>> ui_hot
    class asc
    <<type_alias>> asc
    class field_box
    <<struct>> field_box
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
    browser_window : UI_FADE_MAX()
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
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_window_h__UI_MAX_TABS(["UI_MAX_TABS"])
    n_gui_bui_oof_c__yet["bui_oof.yet"]
    n_src_js_dom_ext_c__identity["js_dom_ext.identity"]
    n_gui_bui_window_h__UI_MAX_TABS -.-> n_gui_bui_oof_c__yet
    n_gui_bui_window_h__UI_MAX_TABS -.-> n_src_js_dom_ext_c__identity
```

## Structs

<a id="field_box"></a>

### `field_box`

`struct` | [gui/bui_window.h:222](../../gui/bui_window.h#L222)

```c
typedef struct field_box { double x, y, w, h, lh, asc; } field_box;
```

A field's text area: its top left, its size, and the metrics of its font.

---

<a id="ui_input_state"></a>

### `ui_input_state`

`struct` | [gui/bui_window.h:224](../../gui/bui_window.h#L224)

```c
typedef struct ui_input_state
```

---

<a id="ui_image"></a>

### `ui_image`

`struct` | [gui/bui_window.h:262](../../gui/bui_window.h#L262)

```c
typedef struct ui_image
```

href is an OWNED copy of the image's URL, not a pointer into w->doc (fixed 2026-07-16): a worker result applied outside a fresh navigation (a click, or a JS timer firing via OP_TICK -- see apply_click_result) rebuilds w->doc WHOLESALE from scratch without re-running load_images, so any rd_block* recorded here would immediately dangle and, worse, silently stop matching ANY block in the new doc (find_image compared pointer identity) -- every already-decoded image would revert to its placeholder on the very next repaint even though nothing about the image actually changed.

Matching by URL content instead is stable across a doc rebuild with no re-fetch needed (the decoded surface is reused as-is): a JS timer firing seconds into a page like an ad-heavy anime-streaming site is exactly the case this fixes.

---

<a id="ui_bg_image"></a>

### `ui_bg_image`

`struct` | [gui/bui_window.h:277](../../gui/bui_window.h#L277)

```c
typedef struct ui_bg_image
```

A decoded CSS background-image for one box of the current doc (2026-07-16).

Same shape as ui_image and the same reasoning applies: url is an OWNED copy (not a pv_box_def* into w->doc), so it survives a doc rebuild that does not re-run load_bg_images. surface NULL means blocked/unset/failed (paint as if there were no background-image at all, no placeholder: it is decoration, not content with alt text, matching real-browser behaviour for a failed background).

---

<a id="page_live"></a>

### `page_live`

`struct` | [gui/bui_window.h:300](../../gui/bui_window.h#L300)

```c
typedef struct page_live
```

The live page of a tab (spec/popup_link.md 1): its confined JS worker and everything that belongs to that realm.

The foreground tab's lives in browser_window.live; a parked tab keeps its own in tab_ctx.live, so leaving a tab no longer kills its scripts (an OAuth opener must still be alive when its popup answers).

---

<a id="tab_ctx"></a>

### `tab_ctx`

`struct` | [gui/bui_window.h:348](../../gui/bui_window.h#L348)

```c
typedef struct tab_ctx
```

---

<a id="browser_window"></a>

### `browser_window`

`struct` | [gui/bui_window.h:377](../../gui/bui_window.h#L377)

```c
typedef struct browser_window
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`UI_FADE_MAX`](#browser_window-ui_fade_max) | macro |  |
| [`landed`](#browser_window-landed) | method |  |
| [`delay`](#browser_window-delay) | method |  |
| [`sub_defer_item`](#browser_window-sub_defer_item) | struct |  |
| [`win_act`](#browser_window-win_act) | struct | Cross-window actions recorded while a page operation is being applied, run from the event loop (win_drain) so a delivery never closes or swaps the tab a caller... |
| [`main`](#browser_window-main) | method |  |

<a id="browser_window-ui_fade_max"></a>

#### `browser_window.UI_FADE_MAX`

`macro` | [gui/bui_window.h:408](../../gui/bui_window.h#L408)

```c
#define UI_FADE_MAX
```

<a id="browser_window-landed"></a>

#### `browser_window.landed`

`method` | [gui/bui_window.h:521](../../gui/bui_window.h#L521)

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

`method` | [gui/bui_window.h:538](../../gui/bui_window.h#L538)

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

`struct` | [gui/bui_window.h:569](../../gui/bui_window.h#L569)

```c
struct sub_defer_item
```

<a id="browser_window-win_act"></a>

#### `browser_window.win_act`

`struct` | [gui/bui_window.h:704](../../gui/bui_window.h#L704)

```c
struct win_act { int act; uint32_t dest; int kind, id; char *data; size_t len; } win_q[64];
```

Cross-window actions recorded while a page operation is being applied, run from the event loop (win_drain) so a delivery never closes or swaps the tab a caller is still using.

<a id="browser_window-main"></a>

#### `browser_window.main`

`method` | [gui/bui_window.h:732](../../gui/bui_window.h#L732)

```c
* * Feeder thread: downloads TS segments and writes them to the decoder pipe * so the main (Wayland) thread never blocks on HTTP. The thread is spawned by * video_play() and joined by video_stop();
```

**Returns:** `* * Feeder thread: downloads TS segments and writes them to the decoder pipe * so the`

---

<a id="fip_hit"></a>

### `fip_hit`

`struct` | [gui/bui_window.h:820](../../gui/bui_window.h#L820)

```c
typedef struct fip_hit
```

---

<a id="tab_page"></a>

### `tab_page`

`struct` | [gui/bui_window.h:834](../../gui/bui_window.h#L834)

```c
struct tab_page;
```

spec/popup_link.md, spec/ext_pages.md 8

---

<a id="repl_edges"></a>

### `repl_edges`

`struct` | [gui/bui_window.h:866](../../gui/bui_window.h#L866)

```c
typedef struct repl_edges
```

A replaced element's own box edges, px per side (spec/box_engine.md "Bordes del reemplazado"): its margin, border and padding from own_box_id -- what `img{border:1px solid;margin:3px}` adds around the picture in every browser (the wikipedia thumbnail frame).

All zero without an own box.

---

<a id="gui_sub_prep"></a>

### `gui_sub_prep`

`struct` | [gui/bui_window.h:875](../../gui/bui_window.h#L875)

```c
typedef struct gui_sub_prep
```

---

<a id="gui_net_ctx"></a>

### `gui_net_ctx`

`struct` | [gui/bui_window.h:899](../../gui/bui_window.h#L899)

```c
typedef struct gui_net_ctx
```

The page's DEFERRED XHR/fetch (tab_set_async_fetcher, spec/subreq_async.md): one per page, owned by its tab.

It snapshots the page it serves, and once the page is gone (retired) a request still in flight never touches the window again. g_net_mu covers the window reads.

---

<a id="fetch_prep"></a>

### `fetch_prep`

`struct` | [gui/bui_window.h:913](../../gui/bui_window.h#L913)

```c
typedef struct fetch_prep
```

Outcome of the pre-fetch gates shared by GET (do_load) and POST (do_submit_post).

Both MUST pass through the SAME host filter, per-host exception, allowlist override and Tor/I2P realm route before any socket opens -- otherwise a POST could reach the network under laxer rules than a GET, or leak a .onion lookup over clearnet.

---

<a id="gui_load"></a>

### `gui_load`

`struct` | [gui/bui_window.h:922](../../gui/bui_window.h#L922)

```c
struct gui_load;
```

A network request handed to the fetch thread.

It owns deep copies of every input string (the window's buffers may change while the fetch runs), and is filled with the result before being posted back to the main thread, which owns it from then on. The thread never touches the window: it posts the job through write_fd.

---

<a id="fetch_job"></a>

### `fetch_job`

`struct` | [gui/bui_window.h:924](../../gui/bui_window.h#L924)

```c
typedef struct fetch_job
```

---

<a id="gui_load"></a>

### `gui_load`

`struct` | [gui/bui_window.h:985](../../gui/bui_window.h#L985)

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

`type_alias` | [gui/bui_window.h:985](../../gui/bui_window.h#L985)

```c
typedef struct gui_load { pgl_load l;
```

One page's load (spec/page_load.md): prepared and applied on this thread, run on any.

---

## Type Aliases

<a id="ui_hot"></a>

### `ui_hot`

`type_alias` | [gui/bui_window.h:213](../../gui/bui_window.h#L213)

```c
typedef int ui_hot;
```

The chrome part under the pointer, packed with its tab: (tab + 1) << 8 | chl_part.

One integer so a hover that moves between tabs (same part) still repaints.

---

<a id="asc"></a>

### `asc`

`type_alias` | [gui/bui_window.h:222](../../gui/bui_window.h#L222)

```c
typedef struct field_box { double x, y, w, h, lh, asc;
```

A field's text area: its top left, its size, and the metrics of its font.

---

<a id="bs"></a>

### `bs`

`type_alias` | [gui/bui_window.h:347](../../gui/bui_window.h#L347)

```c
typedef struct tab_ctx { browser_state bs;
```

---

<a id="addr"></a>

### `addr`

`type_alias` | [gui/bui_window.h:819](../../gui/bui_window.h#L819)

```c
typedef struct fip_hit { uintptr_t addr;
```

---

<a id="freebug_window"></a>

### `freebug_window`

`type_alias` | [gui/bui_window.h:829](../../gui/bui_window.h#L829)

```c
typedef struct freebug_window freebug_window;
```

Freebug second-window forward declarations (defined further down, but referenced by render_current_ex, the menu and the input listeners above their definition).

---

<a id="pl"></a>

### `pl`

`type_alias` | [gui/bui_window.h:866](../../gui/bui_window.h#L866)

```c
typedef struct repl_edges { double mt, mr, mb, ml, bt, br, bb, bl, pt, pr, pb, pl;
```

A replaced element's own box edges, px per side (spec/box_engine.md "Bordes del reemplazado"): its margin, border and padding from own_box_id -- what `img{border:1px solid;margin:3px}` adds around the picture in every browser (the wikipedia thumbnail frame).

All zero without an own box.

---

<a id="ln"></a>

### `ln`

`type_alias` | [gui/bui_window.h:874](../../gui/bui_window.h#L874)

```c
typedef struct gui_sub_prep { ln_result ln;
```

---

<a id="allowlisted"></a>

### `allowlisted`

`type_alias` | [gui/bui_window.h:913](../../gui/bui_window.h#L913)

```c
typedef struct fetch_prep { int allowlisted;
```

Outcome of the pre-fetch gates shared by GET (do_load) and POST (do_submit_post).

Both MUST pass through the SAME host filter, per-host exception, allowlist override and Tor/I2P realm route before any socket opens -- otherwise a POST could reach the network under laxer rules than a GET, or leak a .onion lookup over clearnet.

---

<a id="write_fd"></a>

### `write_fd`

`type_alias` | [gui/bui_window.h:923](../../gui/bui_window.h#L923)

```c
typedef struct fetch_job { int write_fd;
```

---

## Functions

<a id="painter"></a>

### `painter`

`function` | [gui/bui_window.h:130](../../gui/bui_window.h#L130)

```c
* truth for the painter (gui/bui_chrome.c) and every pointer hit-test. */ #define UI_TOOLBAR_H CHL_TOOLBAR_H #define UI_MARGIN 6.0 #define UI_BTN_LEFT 0x110 /* BTN_LEFT */ #define UI_BTN_MIDDLE 0x112
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `gui/bui_chrome.` |  |  |

**Returns:** `* truth for the`

---

<a id="fields"></a>

### `fields`

`function` | [gui/bui_window.h:292](../../gui/bui_window.h#L292)

```c
* fields (so the 200+ render/event call sites stay unchanged);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `unchanged` | `so the 200+ render/event call sites stay` |  |  |

**Returns:** `*`

---

## Macros

<a id="ui_margin"></a>

### `UI_MARGIN`

`macro` | [gui/bui_window.h:132](../../gui/bui_window.h#L132)

```c
#define UI_MARGIN
```

---

<a id="ui_btn_left"></a>

### `UI_BTN_LEFT`

`macro` | [gui/bui_window.h:133](../../gui/bui_window.h#L133)

```c
#define UI_BTN_LEFT
```

---

<a id="ui_btn_middle"></a>

### `UI_BTN_MIDDLE`

`macro` | [gui/bui_window.h:134](../../gui/bui_window.h#L134)

```c
#define UI_BTN_MIDDLE
```

BTN_LEFT

---

<a id="ui_activation_ms"></a>

### `UI_ACTIVATION_MS`

`macro` | [gui/bui_window.h:135](../../gui/bui_window.h#L135)

```c
#define UI_ACTIVATION_MS
```

BTN_MIDDLE

---

<a id="ui_dblclick_ms"></a>

### `UI_DBLCLICK_MS`

`macro` | [gui/bui_window.h:136](../../gui/bui_window.h#L136)

```c
#define UI_DBLCLICK_MS
```

how long a press or a key lets the page act for the user (Firefox)

---

<a id="ui_btn_right"></a>

### `UI_BTN_RIGHT`

`macro` | [gui/bui_window.h:137](../../gui/bui_window.h#L137)

```c
#define UI_BTN_RIGHT
```

two presses closer than this are one double click

---

<a id="ui_list_indent"></a>

### `UI_LIST_INDENT`

`macro` | [gui/bui_window.h:141](../../gui/bui_window.h#L141)

```c
#define UI_LIST_INDENT
```

Left indent (px) per UA-padded list level: the HTML UA sheet gives ul/ol `padding-inline-start: 40px` (HTML rendering 15.3.7).

A level whose padding the author declared does not count (page_view), its padding goes through the box model.

---

<a id="ui_scrollbar_w"></a>

### `UI_SCROLLBAR_W`

`macro` | [gui/bui_window.h:146](../../gui/bui_window.h#L146)

```c
#define UI_SCROLLBAR_W
```

Vertical scrollbar in the content area's right gutter.

The gutter width is always reserved (subtracted from the content width) so the scroll affordance and the click hit-test share one geometry and never overlap the text.

---

<a id="ui_scrollbar_min"></a>

### `UI_SCROLLBAR_MIN`

`macro` | [gui/bui_window.h:147](../../gui/bui_window.h#L147)

```c
#define UI_SCROLLBAR_MIN
```

reserved gutter width on the content's right edge

---

<a id="ui_iscroll_w"></a>

### `UI_ISCROLL_W`

`macro` | [gui/bui_window.h:148](../../gui/bui_window.h#L148)

```c
#define UI_ISCROLL_W
```

minimum thumb height so it stays grabbable

---

<a id="ui_scrollbar_pad"></a>

### `UI_SCROLLBAR_PAD`

`macro` | [gui/bui_window.h:149](../../gui/bui_window.h#L149)

```c
#define UI_SCROLLBAR_PAD
```

overlay thumb of a scroll container inside the page

---

<a id="ui_resize_margin"></a>

### `UI_RESIZE_MARGIN`

`macro` | [gui/bui_window.h:153](../../gui/bui_window.h#L153)

```c
#define UI_RESIZE_MARGIN
```

Border band (px) that starts an interactive window resize when dragged, used only with client-side decorations (the compositor handles edges under SSD).

---

<a id="ui_cursor_size"></a>

### `UI_CURSOR_SIZE`

`macro` | [gui/bui_window.h:156](../../gui/bui_window.h#L156)

```c
#define UI_CURSOR_SIZE
```

The pointer cursor size (the application menu geometry lives in app_menu.h).

---

<a id="ui_toast_pad"></a>

### `UI_TOAST_PAD`

`macro` | [gui/bui_window.h:157](../../gui/bui_window.h#L157)

```c
#define UI_TOAST_PAD
```

themed cursor size in px (XCURSOR_SIZE default)

---

<a id="omni_max_sugg"></a>

### `OMNI_MAX_SUGG`

`macro` | [gui/bui_window.h:158](../../gui/bui_window.h#L158)

```c
#define OMNI_MAX_SUGG
```

padding inside the toast banner

---

<a id="ui_two_pi"></a>

### `UI_TWO_PI`

`macro` | [gui/bui_window.h:160](../../gui/bui_window.h#L160)

```c
#define UI_TWO_PI
```

height of one omnibox suggestion row

---

<a id="ui_placeholder_opacity"></a>

### `UI_PLACEHOLDER_OPACITY`

`macro` | [gui/bui_window.h:164](../../gui/bui_window.h#L164)

```c
#define UI_PLACEHOLDER_OPACITY
```

Form control geometry: inner padding of a text box, the preferred text-box width (clamped to the content width), and the horizontal padding of a button.

---

<a id="ui_field_cols"></a>

### `UI_FIELD_COLS`

`macro` | [gui/bui_window.h:167](../../gui/bui_window.h#L167)

```c
#define UI_FIELD_COLS
```

A text field's width: size characters (20 by default) of the font's average advance c, in whole pixels, plus 2c - 4 (Gecko caps the widest glyph at 2c); a textarea adds its scrollbar.

---

<a id="ui_field_avg_advance"></a>

### `UI_FIELD_AVG_ADVANCE`

`macro` | [gui/bui_window.h:168](../../gui/bui_window.h#L168)

```c
#define UI_FIELD_AVG_ADVANCE
```

---

<a id="ui_field_avg_serif"></a>

### `UI_FIELD_AVG_SERIF`

`macro` | [gui/bui_window.h:169](../../gui/bui_window.h#L169)

```c
#define UI_FIELD_AVG_SERIF
```

---

<a id="ui_area_rows"></a>

### `UI_AREA_ROWS`

`macro` | [gui/bui_window.h:170](../../gui/bui_window.h#L170)

```c
#define UI_AREA_ROWS
```

---

<a id="ui_area_scroll_w"></a>

### `UI_AREA_SCROLL_W`

`macro` | [gui/bui_window.h:171](../../gui/bui_window.h#L171)

```c
#define UI_AREA_SCROLL_W
```

---

<a id="ui_tick_size"></a>

### `UI_TICK_SIZE`

`macro` | [gui/bui_window.h:173](../../gui/bui_window.h#L173)

```c
#define UI_TICK_SIZE
```

the swatch of an <input type=color> whose box says no height

---

<a id="ui_field_radius"></a>

### `UI_FIELD_RADIUS`

`macro` | [gui/bui_window.h:174](../../gui/bui_window.h#L174)

```c
#define UI_FIELD_RADIUS
```

checkbox and radio

---

<a id="ui_select_pad_l"></a>

### `UI_SELECT_PAD_L`

`macro` | [gui/bui_window.h:175](../../gui/bui_window.h#L175)

```c
#define UI_SELECT_PAD_L
```

corners of the native frame

---

<a id="ui_select_arrow_w"></a>

### `UI_SELECT_ARROW_W`

`macro` | [gui/bui_window.h:176](../../gui/bui_window.h#L176)

```c
#define UI_SELECT_ARROW_W
```

---

<a id="ui_select_box_arrow_w"></a>

### `UI_SELECT_BOX_ARROW_W`

`macro` | [gui/bui_window.h:177](../../gui/bui_window.h#L177)

```c
#define UI_SELECT_BOX_ARROW_W
```

---

<a id="ui_select_chevron_w"></a>

### `UI_SELECT_CHEVRON_W`

`macro` | [gui/bui_window.h:178](../../gui/bui_window.h#L178)

```c
#define UI_SELECT_CHEVRON_W
```

the same inside a box that carries the padding

---

<a id="ui_input_pad"></a>

### `UI_INPUT_PAD`

`macro` | [gui/bui_window.h:179](../../gui/bui_window.h#L179)

```c
#define UI_INPUT_PAD
```

---

<a id="ui_control_font"></a>

### `UI_CONTROL_FONT`

`macro` | [gui/bui_window.h:182](../../gui/bui_window.h#L182)

```c
#define UI_CONTROL_FONT
```

The form-control font: Firefox's `font: -moz-field` is 13.333px whatever the page's body size (HTML Rendering 15.5.x via the UA sheet).

---

<a id="ui_input_measure_w"></a>

### `UI_INPUT_MEASURE_W`

`macro` | [gui/bui_window.h:188](../../gui/bui_window.h#L188)

```c
#define UI_INPUT_MEASURE_W
```

The default width of a text field: Firefox's `size=20` field at its 13.33px control font, measured border box (180px).

ONE value for both the width a flex item reserves and the width the field paints -- they were 175 and 360, so a measured item overflowed its own slot. A real intrinsic-width model (size, font) is roadmap R11.

---

<a id="ui_input_width"></a>

### `UI_INPUT_WIDTH`

`macro` | [gui/bui_window.h:189](../../gui/bui_window.h#L189)

```c
#define UI_INPUT_WIDTH
```

---

<a id="ui_button_hpad"></a>

### `UI_BUTTON_HPAD`

`macro` | [gui/bui_window.h:190](../../gui/bui_window.h#L190)

```c
#define UI_BUTTON_HPAD
```

---

<a id="ui_form_fields_max"></a>

### `UI_FORM_FIELDS_MAX`

`macro` | [gui/bui_window.h:191](../../gui/bui_window.h#L191)

```c
#define UI_FORM_FIELDS_MAX
```

Firefox button: 6px padding + 1px border

---

<a id="ui_underline_offset"></a>

### `UI_UNDERLINE_OFFSET`

`macro` | [gui/bui_window.h:196](../../gui/bui_window.h#L196)

```c
#define UI_UNDERLINE_OFFSET
```

Link/author text-decoration geometry, expressed relative to the run's font so it scales with heading-sized text.

Underline offset is below the baseline; the line-through sits over the x-height and the overline above the ascent.

---

<a id="ui_underline_thick"></a>

### `UI_UNDERLINE_THICK`

`macro` | [gui/bui_window.h:197](../../gui/bui_window.h#L197)

```c
#define UI_UNDERLINE_THICK
```

---

<a id="ui_strike_offset"></a>

### `UI_STRIKE_OFFSET`

`macro` | [gui/bui_window.h:198](../../gui/bui_window.h#L198)

```c
#define UI_STRIKE_OFFSET
```

---

<a id="ui_overline_offset"></a>

### `UI_OVERLINE_OFFSET`

`macro` | [gui/bui_window.h:199](../../gui/bui_window.h#L199)

```c
#define UI_OVERLINE_OFFSET
```

above the baseline (≈ through the x-height)

---

<a id="ui_slice_max"></a>

### `UI_SLICE_MAX`

`macro` | [gui/bui_window.h:203](../../gui/bui_window.h#L203)

```c
#define UI_SLICE_MAX
```

Largest text slice measured/drawn at once (one word, or one clipped label).

Words longer than this are still placed, just measured up to the cap.

---

<a id="aa_queue_max"></a>

### `AA_QUEUE_MAX`

`macro` | [gui/bui_window.h:207](../../gui/bui_window.h#L207)

```c
#define AA_QUEUE_MAX
```

---

<a id="ui_hot_none"></a>

### `UI_HOT_NONE`

`macro` | [gui/bui_window.h:214](../../gui/bui_window.h#L214)

```c
#define UI_HOT_NONE
```

---

<a id="ui_hot_part"></a>

### `UI_HOT_PART`

`macro` | [gui/bui_window.h:215](../../gui/bui_window.h#L215)

```c
#define UI_HOT_PART(h)
```

*Called by:* [`element`](gui.browser_ui.c.md#element), [`ext_action_tip`](gui.bui_action.c.md#ext_action_tip), [`chrome_view_fill`](gui.bui_events.c.md#chrome_view_fill), [`hot_actionable`](gui.bui_tabs.c.md#hot_actionable)

---

<a id="ui_hot_tab"></a>

### `UI_HOT_TAB`

`macro` | [gui/bui_window.h:216](../../gui/bui_window.h#L216)

```c
#define UI_HOT_TAB(h)
```

*Called by:* [`ext_action_tip`](gui.bui_action.c.md#ext_action_tip), [`chrome_view_fill`](gui.bui_events.c.md#chrome_view_fill)

---

<a id="ui_image_max_body"></a>

### `UI_IMAGE_MAX_BODY`

`macro` | [gui/bui_window.h:243](../../gui/bui_window.h#L243)

```c
#define UI_IMAGE_MAX_BODY
```

Hard cap on the response body of an image subresource (a PNG/JPEG; the decoder bounds the decoded pixels further).

Keeps a hostile server from streaming forever.

---

<a id="ui_max_tabs"></a>

### `UI_MAX_TABS`

`macro` | [gui/bui_window.h:288](../../gui/bui_window.h#L288)

```c
#define UI_MAX_TABS
```

Maximum concurrent tabs.

Bounded so the per-tab snapshot array is a fixed, auditable size (no unbounded growth from a hostile page opening tabs; this browser never opens a tab on a page's behalf anyway).

*Calls:* [`yet`](gui.bui_oof.c.md#yet), [`identity`](src.js_dom_ext.c.md#identity)

---

<a id="win_nav_browser"></a>

### `WIN_NAV_BROWSER`

`macro` | [gui/bui_window.h:831](../../gui/bui_window.h#L831)

```c
#define WIN_NAV_BROWSER
```

The kind of a WIN_ACT_NAV an extension asked for (tabs.update): no page is behind it.

---

<a id="ui_reader_column_w"></a>

### `UI_READER_COLUMN_W`

`macro` | [gui/bui_window.h:843](../../gui/bui_window.h#L843)

```c
#define UI_READER_COLUMN_W
```

Comfortable reading-column width (px) used by distraction-free mode: the text is centered in a column no wider than this, so long lines do not sprawl edge to edge.

---

<a id="js_nav_max"></a>

### `JS_NAV_MAX`

`macro` | [gui/bui_window.h:980](../../gui/bui_window.h#L980)

```c
#define JS_NAV_MAX
```

Cap on consecutive JS-driven navigations (location.href=) without a settling page, so a hostile redirect loop cannot pin the browser.

Reset when a page settles.

---

<a id="hist_step_depth_max"></a>

### `HIST_STEP_DEPTH_MAX`

`macro` | [gui/bui_window.h:982](../../gui/bui_window.h#L982)

```c
#define HIST_STEP_DEPTH_MAX
```

Nested history steps a page can chain (a popstate handler that calls back()).

---
