# `include/webcaps.h`

> Source: [include/webcaps.h:1](../../include/webcaps.h#L1) | language `h` | coverage 75.0% | [API index](../index.md)

## Contents

- **Structs:** [`wc_caps`](#wc_caps), [`wc_input`](#wc_input)
- **Type Aliases:** [`js`](#js), [`js_mode`](#js_mode)
- **Functions:** [`wc_tick_quota`](#wc_tick_quota)
- **Macros:** [`WC_TICKS_UNTRUSTED`](#wc_ticks_untrusted), [`WC_TICKS_UNLIMITED`](#wc_ticks_unlimited)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class js
    <<type_alias>> js
    class wc_caps
    <<struct>> wc_caps
    class js_mode
    <<type_alias>> js_mode
    class wc_input
    <<struct>> wc_input
```

## Structs

<a id="wc_caps"></a>

### `wc_caps`

`struct` | [include/webcaps.h:38](../../include/webcaps.h#L38)

```c
typedef struct wc_caps
```

Full capability table for one page.

The zero value ({0}) is the safe baseline: every capability off. Only an explicit derivation turns a field on, keeping every opt-in auditable.

---

<a id="wc_input"></a>

### `wc_input`

`struct` | [include/webcaps.h:57](../../include/webcaps.h#L57)

```c
typedef struct wc_input
```

Per-host derivation inputs (GUI path). host_in_js / host_in_allow are nonzero iff the page host is on js.conf / allow.conf (e.g. hb_is_allowlisted, subdomain-aware). user_css / user_images are the user's session toggles; reader is distraction-free (reader) mode.

---

## Type Aliases

<a id="js"></a>

### `js`

`type_alias` | [include/webcaps.h:38](../../include/webcaps.h#L38)

```c
typedef struct wc_caps { /* leak-free (global): granted by user toggle or allow.conf presentation-trust. */ bool js;
```

Full capability table for one page.

The zero value ({0}) is the safe baseline: every capability off. Only an explicit derivation turns a field on, keeping every opt-in auditable.

---

<a id="js_mode"></a>

### `js_mode`

`type_alias` | [include/webcaps.h:57](../../include/webcaps.h#L57)

```c
typedef struct wc_input { jsp_mode js_mode;
```

Per-host derivation inputs (GUI path). host_in_js / host_in_allow are nonzero iff the page host is on js.conf / allow.conf (e.g. hb_is_allowlisted, subdomain-aware). user_css / user_images are the user's session toggles; reader is distraction-free (reader) mode.

---

## Functions

<a id="wc_tick_quota"></a>

### `wc_tick_quota`

`function` | [include/webcaps.h:90](../../include/webcaps.h#L90)

```c
int wc_tick_quota(const wc_caps *c);
```

JS timer ticks a page load may run (the window's OP_TICK budget).

A trusted page (js AND net, allow∩js) is unlimited, as in Firefox: its timers, rAF and media clocks keep running while it * lives. Any other JS page keeps WC_TICKS_UNTRUSTED (anti battery-drain); no JS = 0. define WC_TICKS_UNTRUSTED 240 define WC_TICKS_UNLIMITED 2147483647

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wc_caps *` |  |  |

**Returns:** `int`

---

## Macros

<a id="wc_ticks_untrusted"></a>

### `WC_TICKS_UNTRUSTED`

`macro` | [include/webcaps.h:88](../../include/webcaps.h#L88)

```c
#define WC_TICKS_UNTRUSTED
```

JS timer ticks a page load may run (the window's OP_TICK budget).

A trusted page (js AND net, allow∩js) is unlimited, as in Firefox: its timers, rAF and media clocks keep running while it lives. Any other JS page keeps WC_TICKS_UNTRUSTED (anti battery-drain); no JS = 0.

---

<a id="wc_ticks_unlimited"></a>

### `WC_TICKS_UNLIMITED`

`macro` | [include/webcaps.h:89](../../include/webcaps.h#L89)

```c
#define WC_TICKS_UNLIMITED
```

---
