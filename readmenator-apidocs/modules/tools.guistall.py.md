# `tools.guistall`

> Source: [tools/guistall.py:1](../../tools/guistall.py#L1) | language `py` | coverage 20.0% | [API index](../index.md)

guistall -- how long the REAL Freedom window stops answering while the user interacts.

guiscroll measures frames of offline pages with JS off. This one runs a page as the user
does (its own host trusted, JS on, live timers), then moves the pointer, turns the wheel,
clicks an empty spot and types, and reads the "gui-profile stall" lines: every main-loop turn
during which the window could neither paint nor read input for longer than FC_GUI_STALL_LOG_MS.

The session is throwaway (HOME and FREEDOM_HOSTS_DIR are temporary copies of config/).

Usage: guistall.py [--bin PATH] [--wait S] [--phases] URL [URL...]
Prints two lines per page, "load" (until the interaction starts) and "use" (from there on):
<host> <phase> <stalls> <total stalled ms> <worst ms>.
Exit 0 when every page was measured, 2 when the environment is missing.

## Contents

- **Functions:** [`phases_of`](#phases_of), [`drive`](#drive), [`one_page`](#one_page), [`main`](#main)
- **Constants:** [`STEP_S`](#step_s), [`SETTLE_S`](#settle_s), [`MOVES`](#moves), [`NOTCHES`](#notches), [`TYPED`](#typed)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_guistall_py__one_page(["one_page"])
    n_tools_guistall_py__drive(["drive"])
    n_tools_guistall_py__phases_of(["phases_of"])
    n_tools_guistall_py__main(["main"])
    n_tools_guishot_py__xdo["guishot.xdo"]
    n_tools_guitime_py__start_display["guitime.start_display"]
    n_tools_guistall_py__one_page --> n_tools_guistall_py__drive
    n_tools_guistall_py__one_page --> n_tools_guistall_py__phases_of
    n_tools_guistall_py__main --> n_tools_guistall_py__one_page
    n_tools_guistall_py__drive -.-> n_tools_guishot_py__xdo
    n_tools_guistall_py__main -.-> n_tools_guitime_py__start_display
```

## Functions

<a id="phases_of"></a>

### `phases_of`

`function` | [tools/guistall.py:37](../../tools/guistall.py#L37)

```python
def phases_of(lines)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lines` |  |  |  |

*Called by:* [`one_page`](#one_page)

---

<a id="drive"></a>

### `drive`

`function` | [tools/guistall.py:49](../../tools/guistall.py#L49)

```python
def drive(xenv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `xenv` |  |  |  |

*Calls:* [`xdo`](tools.guishot.py.md#xdo)

*Called by:* [`one_page`](#one_page)

---

<a id="one_page"></a>

### `one_page`

`function` | [tools/guistall.py:66](../../tools/guistall.py#L66)

```python
def one_page(a, url, env, tmp)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` |  |  |  |
| `url` |  |  |  |
| `env` |  |  |  |
| `tmp` |  |  |  |

*Calls:* [`drive`](#drive), [`phases_of`](#phases_of)

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [tools/guistall.py:95](../../tools/guistall.py#L95)

```python
def main()
```

*Calls:* [`one_page`](#one_page), [`start_display`](tools.guitime.py.md#start_display)

---

## Constants

<a id="step_s"></a>

### `STEP_S`

`constant` | [tools/guistall.py:30](../../tools/guistall.py#L30)

```python
STEP_S = 0.12
```

---

<a id="settle_s"></a>

### `SETTLE_S`

`constant` | [tools/guistall.py:31](../../tools/guistall.py#L31)

```python
SETTLE_S = 3.0
```

---

<a id="moves"></a>

### `MOVES`

`constant` | [tools/guistall.py:32](../../tools/guistall.py#L32)

```python
MOVES = 30
```

---

<a id="notches"></a>

### `NOTCHES`

`constant` | [tools/guistall.py:33](../../tools/guistall.py#L33)

```python
NOTCHES = 12
```

---

<a id="typed"></a>

### `TYPED`

`constant` | [tools/guistall.py:34](../../tools/guistall.py#L34)

```python
TYPED = 'freedom'
```

---
