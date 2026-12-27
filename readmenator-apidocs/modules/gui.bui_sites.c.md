# `gui/bui_sites.c`

> Source: [gui/bui_sites.c:1](../../gui/bui_sites.c#L1) | language `c` | coverage 46.2% | [API index](../index.md)

## Contents

- **Structs:** [`names`](#names)
- **Functions:** [`sites_start`](#sites_start), [`sites_move`](#sites_move), [`host_list_edit`](#host_list_edit), [`host_list_ensure`](#host_list_ensure), [`site_trusted`](#site_trusted), [`site_trust`](#site_trust), [`page_listable_host`](#page_listable_host), [`add_current_host_to_list`](#add_current_host_to_list), [`load_favorites`](#load_favorites)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`FAVORITES_MAX`](#favorites_max)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_sites_c__sites_start(["sites_start"])
    n_gui_bui_sites_c__load_favorites(["load_favorites"])
    n_gui_bui_sites_c__host_list_ensure(["host_list_ensure"])
    n_gui_bui_sites_c__host_list_edit(["host_list_edit"])
    n_gui_bui_sites_c__site_trust(["site_trust"])
    n_gui_bui_sites_c__add_current_host_to_list(["add_current_host_to_list"])
    n_gui_bui_shared_h__freedom_write_dir["bui_shared.freedom_write_dir"]
    n_src_hostedit_c__he_make_line["hostedit.he_make_line"]
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_src_browser_c__browser_set_status["browser.browser_set_status"]
    n_gui_bui_sites_c__page_listable_host(["page_listable_host"])
    n_gui_bui_shared_h__render_current["bui_shared.render_current"]
    n_gui_bui_sites_c__sites_start --> n_gui_bui_sites_c__load_favorites
    n_gui_bui_sites_c__host_list_ensure --> n_gui_bui_sites_c__host_list_edit
    n_gui_bui_sites_c__site_trust --> n_gui_bui_sites_c__host_list_edit
    n_gui_bui_sites_c__site_trust --> n_gui_bui_sites_c__host_list_ensure
    n_gui_bui_sites_c__add_current_host_to_list --> n_gui_bui_sites_c__host_list_edit
    n_gui_bui_sites_c__sites_start -.-> n_gui_bui_shared_h__freedom_write_dir
    n_gui_bui_sites_c__host_list_edit -.-> n_src_hostedit_c__he_make_line
    n_gui_bui_sites_c__site_trust -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_sites_c__site_trust -.-> n_src_browser_c__browser_set_status
    n_gui_bui_sites_c__page_listable_host -.-> n_src_hostedit_c__he_make_line
    n_gui_bui_sites_c__add_current_host_to_list -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_sites_c__add_current_host_to_list -.-> n_gui_bui_shared_h__render_current
    n_gui_bui_sites_c__add_current_host_to_list -.-> n_src_browser_c__browser_set_status
```

## Structs

<a id="names"></a>

### `names`

`struct` | [gui/bui_sites.c:196](../../gui/bui_sites.c#L196)

```c
struct names { char *t; size_t n, cap; };
```

---

## Functions

<a id="sites_start"></a>

### `sites_start`

`function` | [gui/bui_sites.c:35](../../gui/bui_sites.c#L35)

```c
void sites_start(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`freedom_write_dir`](gui.bui_shared.h.md#freedom_write_dir), [`load_favorites`](#load_favorites)

---

<a id="sites_move"></a>

### `sites_move`

`function` | [gui/bui_sites.c:56](../../gui/bui_sites.c#L56)

```c
int sites_move(browser_window *w, int seal)
```

the site lists; after the profile is open

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `seal` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`sites_move`](#sites_move) (gui/bui_shared.h:21).

---

<a id="host_list_edit"></a>

### `host_list_edit`

`function` | [gui/bui_sites.c:75](../../gui/bui_sites.c#L75)

```c
int host_list_edit(browser_window *w, int sel, const char *host, int add)
```

Adds host to one of the lists, or takes it out of it, and reloads the filter.

A host a read-only list still carries after that is taken out with "!host" (spec/hostblock.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sel` | `int` |  |  |
| `host` | `char *` |  |  |
| `add` | `int` |  |  |

**Returns:** `int`

*Calls:* [`he_make_line`](src.hostedit.c.md#he_make_line)

*Called by:* [`add_current_host_to_list`](#add_current_host_to_list), [`host_list_ensure`](#host_list_ensure), [`site_trust`](#site_trust)

---

<a id="host_list_ensure"></a>

### `host_list_ensure`

`function` | [gui/bui_sites.c:90](../../gui/bui_sites.c#L90)

```c
int host_list_ensure(browser_window *w, int sel, const char *host, int *added)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sel` | `int` |  |  |
| `host` | `char *` |  |  |
| `added` | `int *` |  |  |

**Returns:** `int`

*Calls:* [`host_list_edit`](#host_list_edit)

*Called by:* [`site_trust`](#site_trust)

---

<a id="site_trusted"></a>

### `site_trusted`

`function` | [gui/bui_sites.c:97](../../gui/bui_sites.c#L97)

```c
int site_trusted(const browser_window *w, const char *host)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `host` | `char *` |  |  |

**Returns:** `int`

---

<a id="site_trust"></a>

### `site_trust`

`function` | [gui/bui_sites.c:112](../../gui/bui_sites.c#L112)

```c
int site_trust(browser_window *w, const char *host, int on)
```

Puts host on both lists, or takes it off both, and says so in the status line.

Both or neither: 0 and nothing changed when a list cannot be written.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `host` | `char *` |  |  |
| `on` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`site_trust`](#site_trust) (gui/bui_shared.h:162).

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms), [`host_list_edit`](#host_list_edit), [`host_list_ensure`](#host_list_ensure), [`browser_set_status`](src.browser.c.md#browser_set_status)

---

<a id="page_listable_host"></a>

### `page_listable_host`

`function` | [gui/bui_sites.c:128](../../gui/bui_sites.c#L128)

```c
int page_listable_host(const browser_window *w, char *host, size_t cap)
```

The host of the page when the site lists accept it; 0 when there is none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `host` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`page_listable_host`](#page_listable_host) (gui/bui_shared.h:158).

*Calls:* [`he_make_line`](src.hostedit.c.md#he_make_line)

---

<a id="add_current_host_to_list"></a>

### `add_current_host_to_list`

`function` | [gui/bui_sites.c:169](../../gui/bui_sites.c#L169)

```c
int add_current_host_to_list(browser_window *w, int sel)
```

Appends the current page's host to one of the user's lists (block/allow/js), then reloads the in-memory filter so it applies.

Feedback goes through the status toast.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sel` | `int` |  |  |

**Returns:** `int`

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms), [`render_current`](gui.bui_shared.h.md#render_current), [`host_list_edit`](#host_list_edit), [`browser_set_status`](src.browser.c.md#browser_set_status)

---

<a id="load_favorites"></a>

### `load_favorites`

`function` | [gui/bui_sites.c:218](../../gui/bui_sites.c#L218)

```c
void load_favorites(browser_window *w)
```

The trusted sites as one text, for the omnibox to suggest from (he_suggest): the files of the search path and what the profile keeps sealed.

On OOM: no suggestions.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`sites_start`](#sites_start)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_sites.c:6](../../gui/bui_sites.c#L6)

```c
#define _GNU_SOURCE
```

---

<a id="favorites_max"></a>

### `FAVORITES_MAX`

`macro` | [gui/bui_sites.c:10](../../gui/bui_sites.c#L10)

```c
#define FAVORITES_MAX
```

---
