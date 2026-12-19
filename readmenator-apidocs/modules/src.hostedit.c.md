# `src/hostedit.c`

> Source: [src/hostedit.c:1](../../src/hostedit.c#L1) | language `c` | coverage 28.6% | [API index](../index.md)

## Contents

- **Structs:** [`suggest_ctx`](#suggest_ctx)
- **Functions:** [`he_make_line`](#he_make_line), [`he_text_has_host`](#he_text_has_host), [`he_rewrite`](#he_rewrite), [`he_suggest`](#he_suggest), [`he_cdn_kind`](#he_cdn_kind)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_hostedit_c__he_rewrite(["he_rewrite"])
    n_src_hostedit_c__he_make_line(["he_make_line"])
    n_src_css_internal_h__emit["css_internal.emit"]
    n_src_hostedit_c__he_cdn_kind(["he_cdn_kind"])
    n_gui_bui_tabs_c__strcmp["bui_tabs.strcmp"]
    n_src_hostedit_c__he_rewrite --> n_src_hostedit_c__he_make_line
    n_src_hostedit_c__he_rewrite -.-> n_src_css_internal_h__emit
    n_src_hostedit_c__he_cdn_kind -.-> n_gui_bui_tabs_c__strcmp
```

## Structs

<a id="suggest_ctx"></a>

### `suggest_ctx`

`struct` | [src/hostedit.c:191](../../src/hostedit.c#L191)

```c
struct suggest_ctx
```

---

## Functions

<a id="he_make_line"></a>

### `he_make_line`

`function` | [src/hostedit.c:41](../../src/hostedit.c#L41)

```c
he_status he_make_line(const char *host, char *out, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `host` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `he_status`

*Called by:* [`site_panel_now`](gui.bui_events.c.md#site_panel_now), [`host_list_edit`](gui.bui_load.c.md#host_list_edit), [`he_rewrite`](#he_rewrite)

---

<a id="he_text_has_host"></a>

### `he_text_has_host`

`function` | [src/hostedit.c:110](../../src/hostedit.c#L110)

```c
int he_text_has_host(const char *text, const char *host)
```

Returns 1 if text (the body of a hosts-format file) already lists host as a domain token on a non-comment line (case-insensitive; a leading IP token like "0.0.0.0" is ignored, matching hostblock), else 0.

NULL args -> 0. Lets the orchestrator skip a duplicate append.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` | `char *` |  |  |
| `host` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`he_text_has_host`](#he_text_has_host) (include/hostedit.h:46).

---

<a id="he_rewrite"></a>

### `he_rewrite`

`function` | [src/hostedit.c:126](../../src/hostedit.c#L126)

```c
he_status he_rewrite(const char *text, const char *host, he_edit op, char *out, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` | `char *` |  |  |
| `host` | `char *` |  |  |
| `op` | `he_edit` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `he_status`

*Calls:* [`emit`](src.css_internal.h.md#emit), [`he_make_line`](#he_make_line)

---

<a id="he_suggest"></a>

### `he_suggest`

`function` | [src/hostedit.c:219](../../src/hostedit.c#L219)

```c
int he_suggest(const char *text, const char *query, char results[][HE_MAX_HOST + 1], int max)
```

Omnibar autocomplete: treats allow.conf (a hosts-format text) as a favorites list.

Fills results[0..max) with up to max distinct domain tokens of text that match query case-insensitively -- PREFIX matches first (document order), then non-prefix SUBSTRING matches. query "" matches everything (favorites browsing). Each result is lowercased and NUL-terminated; hosts longer than HE_MAX_HOST are skipped. results is a caller array results[max][HE_MAX_HOST+1]. Returns the count written. Pure (no allocation, no I/O). NULL args / max <= 0 -> 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` | `char *` |  |  |
| `query` | `char *` |  |  |
| `HE_MAX_HOST` | `char results[][ + 1]` |  |  |
| `max` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`he_suggest`](#he_suggest) (include/hostedit.h:62).

---

<a id="he_cdn_kind"></a>

### `he_cdn_kind`

`function` | [src/hostedit.c:228](../../src/hostedit.c#L228)

```c
he_cdn_kind_t he_cdn_kind(const char *url)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp)

---
