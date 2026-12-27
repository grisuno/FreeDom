# `src/browser.c`

> Source: [src/browser.c:1](../../src/browser.c#L1) | language `c` | coverage 26.2% | [API index](../index.md)

## Contents

- **Functions:** [`browser_init`](#browser_init), [`browser_free`](#browser_free), [`browser_set_url_bar`](#browser_set_url_bar), [`browser_commit_url_bar`](#browser_commit_url_bar), [`browser_navigate`](#browser_navigate), [`browser_push_state`](#browser_push_state), [`browser_replace_state`](#browser_replace_state), [`browser_redirect_entry`](#browser_redirect_entry), [`browser_set_entry_scroll`](#browser_set_entry_scroll), [`browser_entry_scroll`](#browser_entry_scroll), [`browser_entry_doc`](#browser_entry_doc), [`browser_doc_index`](#browser_doc_index), [`browser_back`](#browser_back), [`browser_forward`](#browser_forward), [`browser_can_back`](#browser_can_back), [`browser_can_forward`](#browser_can_forward), [`browser_current_url`](#browser_current_url), [`browser_url_bar_selection`](#browser_url_bar_selection), [`browser_url_bar_delete_selection`](#browser_url_bar_delete_selection), [`browser_url_bar_insert`](#browser_url_bar_insert), [`browser_url_bar_backspace`](#browser_url_bar_backspace), [`browser_url_bar_delete`](#browser_url_bar_delete), [`browser_url_bar_move_cursor`](#browser_url_bar_move_cursor), [`browser_url_bar_extend_cursor`](#browser_url_bar_extend_cursor), [`browser_url_bar_set_cursor`](#browser_url_bar_set_cursor), [`browser_url_bar_select_all`](#browser_url_bar_select_all), [`browser_url_bar_clear`](#browser_url_bar_clear), [`browser_set_page`](#browser_set_page), [`browser_set_status`](#browser_set_status), [`browser_status_text`](#browser_status_text), [`browser_is_exception`](#browser_is_exception), [`browser_add_exception`](#browser_add_exception), [`browser_closed_push`](#browser_closed_push), [`browser_closed_pop`](#browser_closed_pop), [`browser_commit_pending`](#browser_commit_pending), [`browser_abort_pending`](#browser_abort_pending), [`browser_has_pending`](#browser_has_pending), [`browser_seal`](#browser_seal), [`browser_closed_seal`](#browser_closed_seal)
- **Macros:** [`_DEFAULT_SOURCE`](#_default_source), [`SEALED`](#sealed)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_browser_c__browser_init(["browser_init"])
    n_src_browser_c__browser_free(["browser_free"])
    n_src_browser_c__browser_set_url_bar(["browser_set_url_bar"])
    n_src_browser_c__browser_commit_url_bar(["browser_commit_url_bar"])
    n_src_browser_c__browser_navigate(["browser_navigate"])
    n_src_browser_c__browser_abort_pending(["browser_abort_pending"])
    n_src_browser_c__browser_replace_state(["browser_replace_state"])
    n_src_browser_c__browser_redirect_entry(["browser_redirect_entry"])
    n_src_browser_c__browser_back(["browser_back"])
    n_src_browser_c__browser_forward(["browser_forward"])
    n_src_browser_c__browser_url_bar_delete_selection(["browser_url_bar_delete_selection"])
    n_src_browser_c__browser_url_bar_selection(["browser_url_bar_selection"])
    n_src_browser_c__browser_url_bar_insert(["browser_url_bar_insert"])
    n_src_browser_c__browser_url_bar_backspace(["browser_url_bar_backspace"])
    n_src_browser_c__browser_url_bar_delete(["browser_url_bar_delete"])
    n_src_browser_c__browser_add_exception(["browser_add_exception"])
    n_src_browser_c__browser_is_exception(["browser_is_exception"])
    n_src_browser_c__browser_current_url(["browser_current_url"])
    n_src_browser_c__browser_seal(["browser_seal"])
    n_src_browser_c__browser_entry_doc(["browser_entry_doc"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_url_c__url_serialize["url.url_serialize"]
    n_include_utf8_step_h__u8_prev["utf8_step.u8_prev"]
    n_include_utf8_step_h__u8_next["utf8_step.u8_next"]
    n_src_browser_c__browser_set_status(["browser_set_status"])
    n_src_browser_c__browser_closed_push(["browser_closed_push"])
    n_src_browser_c__browser_init --> n_src_browser_c__browser_free
    n_src_browser_c__browser_init --> n_src_browser_c__browser_set_url_bar
    n_src_browser_c__browser_commit_url_bar --> n_src_browser_c__browser_navigate
    n_src_browser_c__browser_navigate --> n_src_browser_c__browser_abort_pending
    n_src_browser_c__browser_replace_state --> n_src_browser_c__browser_redirect_entry
    n_src_browser_c__browser_redirect_entry --> n_src_browser_c__browser_set_url_bar
    n_src_browser_c__browser_back --> n_src_browser_c__browser_abort_pending
    n_src_browser_c__browser_back --> n_src_browser_c__browser_set_url_bar
    n_src_browser_c__browser_forward --> n_src_browser_c__browser_abort_pending
    n_src_browser_c__browser_forward --> n_src_browser_c__browser_set_url_bar
    n_src_browser_c__browser_url_bar_delete_selection --> n_src_browser_c__browser_url_bar_selection
    n_src_browser_c__browser_url_bar_insert --> n_src_browser_c__browser_url_bar_delete_selection
    n_src_browser_c__browser_url_bar_backspace --> n_src_browser_c__browser_url_bar_delete_selection
    n_src_browser_c__browser_url_bar_delete --> n_src_browser_c__browser_url_bar_delete_selection
    n_src_browser_c__browser_add_exception --> n_src_browser_c__browser_is_exception
    n_src_browser_c__browser_abort_pending --> n_src_browser_c__browser_current_url
    n_src_browser_c__browser_abort_pending --> n_src_browser_c__browser_set_url_bar
    n_src_browser_c__browser_seal --> n_src_browser_c__browser_entry_doc
    n_src_browser_c__browser_set_url_bar -.-> n_src_wamr_glue_c__memcpy
    n_src_browser_c__browser_redirect_entry -.-> n_src_url_c__url_serialize
    n_src_browser_c__browser_url_bar_backspace -.-> n_include_utf8_step_h__u8_prev
    n_src_browser_c__browser_url_bar_delete -.-> n_include_utf8_step_h__u8_next
    n_src_browser_c__browser_set_status -.-> n_src_wamr_glue_c__memcpy
    n_src_browser_c__browser_closed_push -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="browser_init"></a>

### `browser_init`

`function` | [src/browser.c:202](../../src/browser.c#L202)

```c
browser_status browser_init(browser_state *bs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |

**Returns:** `browser_status`

*Calls:* [`browser_free`](#browser_free), [`browser_set_url_bar`](#browser_set_url_bar)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_browser.c.md#llvmfuzzertestoneinput), [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`tab_new_as`](gui.bui_tabs.c.md#tab_new_as)

---

<a id="browser_free"></a>

### `browser_free`

`function` | [src/browser.c:213](../../src/browser.c#L213)

```c
void browser_free(browser_state *bs)
```

Release all owned memory.

Safe on NULL and zero-initialised.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |

> **Inherited:** Documentation from [`browser_free`](#browser_free) (include/browser.h:80).

*Called by:* [`browser_init`](#browser_init)

---

<a id="browser_set_url_bar"></a>

### `browser_set_url_bar`

`function` | [src/browser.c:225](../../src/browser.c#L225)

```c
browser_status browser_set_url_bar(browser_state *bs, const char *url)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `browser_status`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`load_current`](gui.browser_ui.c.md#load_current), [`_GNU_SOURCE`](gui.bui_tabs.c.md#_gnu_source), [`arrives`](gui.bui_tabs.c.md#arrives), [`tab_switch`](gui.bui_tabs.c.md#tab_switch), [`uitab_close`](gui.bui_tabs.c.md#uitab_close), [`browser_abort_pending`](#browser_abort_pending), [`browser_back`](#browser_back), [`browser_forward`](#browser_forward), [`browser_init`](#browser_init), [`browser_redirect_entry`](#browser_redirect_entry)

---

<a id="browser_commit_url_bar"></a>

### `browser_commit_url_bar`

`function` | [src/browser.c:237](../../src/browser.c#L237)

```c
browser_status browser_commit_url_bar(browser_state *bs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |

**Returns:** `browser_status`

*Calls:* [`browser_navigate`](#browser_navigate)

*Called by:* [`go_omnibox`](gui.browser_ui.c.md#go_omnibox)

---

<a id="browser_navigate"></a>

### `browser_navigate`

`function` | [src/browser.c:295](../../src/browser.c#L295)

```c
browser_status browser_navigate(browser_state *bs, const char *url)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `browser_status`

*Calls:* [`browser_abort_pending`](#browser_abort_pending)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_browser.c.md#llvmfuzzertestoneinput), [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`gui_navigate`](gui.bui_nav.c.md#gui_navigate), [`browser_commit_url_bar`](#browser_commit_url_bar)

---

<a id="browser_push_state"></a>

### `browser_push_state`

`function` | [src/browser.c:327](../../src/browser.c#L327)

```c
browser_status browser_push_state(browser_state *bs, const char *url)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `browser_status`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_browser.c.md#llvmfuzzertestoneinput), [`navigate_fragment_ex`](gui.bui_hit.c.md#navigate_fragment_ex), [`apply_history_ops`](gui.bui_nav.c.md#apply_history_ops)

---

<a id="browser_replace_state"></a>

### `browser_replace_state`

`function` | [src/browser.c:335](../../src/browser.c#L335)

```c
browser_status browser_replace_state(browser_state *bs, const char *url)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `browser_status`

*Calls:* [`browser_redirect_entry`](#browser_redirect_entry)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_browser.c.md#llvmfuzzertestoneinput), [`navigate_fragment_ex`](gui.bui_hit.c.md#navigate_fragment_ex), [`apply_history_ops`](gui.bui_nav.c.md#apply_history_ops)

---

<a id="browser_redirect_entry"></a>

### `browser_redirect_entry`

`function` | [src/browser.c:342](../../src/browser.c#L342)

```c
browser_status browser_redirect_entry(browser_state *bs, const char *url)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `browser_status`

*Calls:* [`browser_set_url_bar`](#browser_set_url_bar), [`url_serialize`](src.url.c.md#url_serialize)

*Called by:* [`browser_replace_state`](#browser_replace_state)

---

<a id="browser_set_entry_scroll"></a>

### `browser_set_entry_scroll`

`function` | [src/browser.c:356](../../src/browser.c#L356)

```c
void browser_set_entry_scroll(browser_state *bs, double scroll)
```

Scroll offset of the CURRENT entry (spec/anchor.md 3): set it when leaving an entry, read it when a same-document Back/Forward lands on one.

A new entry starts at 0; a non-finite value is ignored and a negative one is stored as 0. NULL-safe; 0 with no entry.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |
| `scroll` | `double` |  |  |

> **Inherited:** Documentation from [`browser_set_entry_scroll`](#browser_set_entry_scroll) (include/browser.h:126).

---

<a id="browser_entry_scroll"></a>

### `browser_entry_scroll`

`function` | [src/browser.c:361](../../src/browser.c#L361)

```c
double browser_entry_scroll(const browser_state *bs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |

**Returns:** `double`

---

<a id="browser_entry_doc"></a>

### `browser_entry_doc`

`function` | [src/browser.c:366](../../src/browser.c#L366)

```c
int browser_entry_doc(const browser_state *bs, size_t pos)
```

Document id of entry pos, or -1 when out of range / NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |
| `pos` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`browser_entry_doc`](#browser_entry_doc) (include/browser.h:116).

*Called by:* [`browser_seal`](#browser_seal)

---

<a id="browser_doc_index"></a>

### `browser_doc_index`

`function` | [src/browser.c:371](../../src/browser.c#L371)

```c
int browser_doc_index(const browser_state *bs)
```

Index of the current entry within its document's contiguous run of entries (0 for the entry the document was loaded at) -- the worker's own history index.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`browser_doc_index`](#browser_doc_index) (include/browser.h:120).

---

<a id="browser_back"></a>

### `browser_back`

`function` | [src/browser.c:381](../../src/browser.c#L381)

```c
browser_status browser_back(browser_state *bs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |

**Returns:** `browser_status`

*Calls:* [`browser_abort_pending`](#browser_abort_pending), [`browser_set_url_bar`](#browser_set_url_bar)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_browser.c.md#llvmfuzzertestoneinput), [`history_step`](gui.bui_nav.c.md#history_step)

---

<a id="browser_forward"></a>

### `browser_forward`

`function` | [src/browser.c:395](../../src/browser.c#L395)

```c
browser_status browser_forward(browser_state *bs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |

**Returns:** `browser_status`

*Calls:* [`browser_abort_pending`](#browser_abort_pending), [`browser_set_url_bar`](#browser_set_url_bar)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_browser.c.md#llvmfuzzertestoneinput), [`history_step`](gui.bui_nav.c.md#history_step)

---

<a id="browser_can_back"></a>

### `browser_can_back`

`function` | [src/browser.c:409](../../src/browser.c#L409)

```c
int browser_can_back(const browser_state *bs)
```

Query helpers.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`browser_can_back`](#browser_can_back) (include/browser.h:130).

---

<a id="browser_can_forward"></a>

### `browser_can_forward`

`function` | [src/browser.c:413](../../src/browser.c#L413)

```c
int browser_can_forward(const browser_state *bs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |

**Returns:** `int`

---

<a id="browser_current_url"></a>

### `browser_current_url`

`function` `const` | [src/browser.c:417](../../src/browser.c#L417)

```c
const char *browser_current_url(const browser_state *bs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |

**Returns:** `char *`

*Called by:* [`browser_abort_pending`](#browser_abort_pending)

---

<a id="browser_url_bar_selection"></a>

### `browser_url_bar_selection`

`function` | [src/browser.c:422](../../src/browser.c#L422)

```c
int browser_url_bar_selection(const browser_state *bs, size_t *start, size_t *len)
```

If a selection exists, writes its start offset and length and returns 1; else 0.

Lets the GUI copy/cut the selected text and paint the highlight. NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |
| `start` | `size_t *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`browser_url_bar_selection`](#browser_url_bar_selection) (include/browser.h:167).

*Called by:* [`browser_url_bar_delete_selection`](#browser_url_bar_delete_selection)

---

<a id="browser_url_bar_delete_selection"></a>

### `browser_url_bar_delete_selection`

`function` | [src/browser.c:433](../../src/browser.c#L433)

```c
int browser_url_bar_delete_selection(browser_state *bs)
```

Removes the selected range (if any), placing the cursor at its start; returns 1 if something was removed, else 0.

Used by cut and by an edit over a selection.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`browser_url_bar_delete_selection`](#browser_url_bar_delete_selection) (include/browser.h:171).

*Calls:* [`browser_url_bar_selection`](#browser_url_bar_selection)

*Called by:* [`browser_url_bar_backspace`](#browser_url_bar_backspace), [`browser_url_bar_delete`](#browser_url_bar_delete), [`browser_url_bar_insert`](#browser_url_bar_insert)

---

<a id="browser_url_bar_insert"></a>

### `browser_url_bar_insert`

`function` | [src/browser.c:443](../../src/browser.c#L443)

```c
browser_status browser_url_bar_insert(browser_state *bs, char c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |
| `c` | `char` |  |  |

**Returns:** `browser_status`

*Calls:* [`browser_url_bar_delete_selection`](#browser_url_bar_delete_selection)

---

<a id="browser_url_bar_backspace"></a>

### `browser_url_bar_backspace`

`function` | [src/browser.c:458](../../src/browser.c#L458)

```c
browser_status browser_url_bar_backspace(browser_state *bs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |

**Returns:** `browser_status`

*Calls:* [`u8_prev`](include.utf8_step.h.md#u8_prev), [`browser_url_bar_delete_selection`](#browser_url_bar_delete_selection)

---

<a id="browser_url_bar_delete"></a>

### `browser_url_bar_delete`

`function` | [src/browser.c:471](../../src/browser.c#L471)

```c
browser_status browser_url_bar_delete(browser_state *bs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |

**Returns:** `browser_status`

*Calls:* [`u8_next`](include.utf8_step.h.md#u8_next), [`browser_url_bar_delete_selection`](#browser_url_bar_delete_selection)

---

<a id="browser_url_bar_move_cursor"></a>

### `browser_url_bar_move_cursor`

`function` | [src/browser.c:489](../../src/browser.c#L489)

```c
browser_status browser_url_bar_move_cursor(browser_state *bs, long delta)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |
| `delta` | `long` |  |  |

**Returns:** `browser_status`

---

<a id="browser_url_bar_extend_cursor"></a>

### `browser_url_bar_extend_cursor`

`function` | [src/browser.c:496](../../src/browser.c#L496)

```c
browser_status browser_url_bar_extend_cursor(browser_state *bs, long delta)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |
| `delta` | `long` |  |  |

**Returns:** `browser_status`

---

<a id="browser_url_bar_set_cursor"></a>

### `browser_url_bar_set_cursor`

`function` | [src/browser.c:502](../../src/browser.c#L502)

```c
browser_status browser_url_bar_set_cursor(browser_state *bs, size_t pos, int extend)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |
| `pos` | `size_t` |  |  |
| `extend` | `int` |  |  |

**Returns:** `browser_status`

---

<a id="browser_url_bar_select_all"></a>

### `browser_url_bar_select_all`

`function` | [src/browser.c:510](../../src/browser.c#L510)

```c
browser_status browser_url_bar_select_all(browser_state *bs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |

**Returns:** `browser_status`

---

<a id="browser_url_bar_clear"></a>

### `browser_url_bar_clear`

`function` | [src/browser.c:517](../../src/browser.c#L517)

```c
browser_status browser_url_bar_clear(browser_state *bs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |

**Returns:** `browser_status`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`tab_new_as`](gui.bui_tabs.c.md#tab_new_as)

---

<a id="browser_set_page"></a>

### `browser_set_page`

`function` | [src/browser.c:526](../../src/browser.c#L526)

```c
browser_status browser_set_page(browser_state *bs, const char *title, const char *text, int error)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |
| `title` | `char *` |  |  |
| `text` | `char *` |  |  |
| `error` | `int` |  |  |

**Returns:** `browser_status`

---

<a id="browser_set_status"></a>

### `browser_set_status`

`function` | [src/browser.c:548](../../src/browser.c#L548)

```c
browser_status browser_set_status(browser_state *bs, const char *msg, uint64_t now_ms)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |
| `msg` | `char *` |  |  |
| `now_ms` | `uint64_t` |  |  |

**Returns:** `browser_status`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`apply_zoom`](gui.browser_ui.c.md#apply_zoom), [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`addons_store_click`](gui.bui_addons.c.md#addons_store_click), [`star_open`](gui.bui_bookmarks.c.md#star_open), [`deliver_fetch_result`](gui.bui_events.c.md#deliver_fetch_result), [`image_save_png`](gui.bui_events.c.md#image_save_png), [`reopen_closed_tab`](gui.bui_events.c.md#reopen_closed_tab), [`save_current_page`](gui.bui_events.c.md#save_current_page), [`save_download`](gui.bui_events.c.md#save_download), [`toggle_reader`](gui.bui_events.c.md#toggle_reader), [`export_pdf`](gui.bui_export.c.md#export_pdf), [`export_png`](gui.bui_export.c.md#export_png) and 11 more

---

<a id="browser_status_text"></a>

### `browser_status_text`

`function` `const` | [src/browser.c:562](../../src/browser.c#L562)

```c
const char *browser_status_text(const browser_state *bs, uint64_t now_ms)
```

The active status text, or NULL when there is none or it has expired at now_ms.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |
| `now_ms` | `uint64_t` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`browser_status_text`](#browser_status_text) (include/browser.h:186).

---

<a id="browser_is_exception"></a>

### `browser_is_exception`

`function` | [src/browser.c:581](../../src/browser.c#L581)

```c
int browser_is_exception(const browser_state *bs, const char *host)
```

Exception list: hosts explicitly allowed to use weak TLS.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |
| `host` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`browser_is_exception`](#browser_is_exception) (include/browser.h:135).

*Called by:* [`browser_add_exception`](#browser_add_exception)

---

<a id="browser_add_exception"></a>

### `browser_add_exception`

`function` | [src/browser.c:589](../../src/browser.c#L589)

```c
browser_status browser_add_exception(browser_state *bs, const char *host)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |
| `host` | `char *` |  |  |

**Returns:** `browser_status`

*Calls:* [`browser_is_exception`](#browser_is_exception)

---

<a id="browser_closed_push"></a>

### `browser_closed_push`

`function` | [src/browser.c:607](../../src/browser.c#L607)

```c
browser_status browser_closed_push(browser_closed *c, const char *url)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `browser_closed *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `browser_status`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`uitab_close`](gui.bui_tabs.c.md#uitab_close)

---

<a id="browser_closed_pop"></a>

### `browser_closed_pop`

`function` | [src/browser.c:622](../../src/browser.c#L622)

```c
int browser_closed_pop(browser_closed *c, char *out, size_t cap)
```

Takes the most recently closed URL into out[cap].

1 = taken, 0 = none (or it does not fit, in which case it stays).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `browser_closed *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`browser_closed_pop`](#browser_closed_pop) (include/browser.h:201).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="browser_commit_pending"></a>

### `browser_commit_pending`

`function` | [src/browser.c:634](../../src/browser.c#L634)

```c
void browser_commit_pending(browser_state *bs)
```

Provisional navigation (spec/browser.md 3c). commit: the document (or its error page) landed -- the entry stays and the stashed forward entries are freed. abort: Stop -- the history returns to exactly what it was before the pending navigation and the URL bar shows the current entry; 1 if something was reverted, else 0.

A navigate while pending first aborts the pending one (the new one replaces it); several back/forward steps are ONE pending navigation. push/replace_state while pending return BROWSER_ERR_PENDING. All NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |

> **Inherited:** Documentation from [`browser_commit_pending`](#browser_commit_pending) (include/browser.h:111).

---

<a id="browser_abort_pending"></a>

### `browser_abort_pending`

`function` | [src/browser.c:639](../../src/browser.c#L639)

```c
int browser_abort_pending(browser_state *bs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |

**Returns:** `int`

*Calls:* [`browser_current_url`](#browser_current_url), [`browser_set_url_bar`](#browser_set_url_bar)

*Called by:* [`browser_back`](#browser_back), [`browser_forward`](#browser_forward), [`browser_navigate`](#browser_navigate)

---

<a id="browser_has_pending"></a>

### `browser_has_pending`

`function` | [src/browser.c:669](../../src/browser.c#L669)

```c
int browser_has_pending(const browser_state *bs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |

**Returns:** `int`

---

<a id="browser_seal"></a>

### `browser_seal`

`function` | [src/browser.c:696](../../src/browser.c#L696)

```c
void browser_seal(browser_state *bs, int seal, browser_recode recode, void *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bs` | `browser_state *` |  |  |
| `seal` | `int` |  |  |
| `recode` | `browser_recode` |  |  |
| `ctx` | `void *` |  |  |

*Calls:* [`browser_entry_doc`](#browser_entry_doc)

---

<a id="browser_closed_seal"></a>

### `browser_closed_seal`

`function` | [src/browser.c:710](../../src/browser.c#L710)

```c
void browser_closed_seal(browser_closed *c, int seal, browser_recode recode, void *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `browser_closed *` |  |  |
| `seal` | `int` |  |  |
| `recode` | `browser_recode` |  |  |
| `ctx` | `void *` |  |  |

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

## Macros

<a id="_default_source"></a>

### `_DEFAULT_SOURCE`

`macro` | [src/browser.c:7](../../src/browser.c#L7)

```c
#define _DEFAULT_SOURCE
```

---

<a id="sealed"></a>

### `SEALED`

`macro` `sealed` | [src/browser.c:379](../../src/browser.c#L379)

```c
#define SEALED
```

---
