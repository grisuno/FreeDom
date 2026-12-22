# `tools.guishot`

> Source: [tools/guishot.py:1](../../tools/guishot.py#L1) | language `py` | coverage 40.0% | [API index](../index.md)

guishot -- a picture of the REAL Freedom window for the README.

The window runs in a nested weston (Xvfb + weston, pixman renderer: the same display
harness as guitime/guiscroll). The first URL is opened on the command line; every other
one in a new tab (xdotool: Ctrl+T, type, Enter), then the first tab is brought back to the
front, so the picture shows the tab strip, the omnibox and the connection badge of a real
session. FREEDOM_GUI_SHOT writes what the window's own painter drew (client-side
decorations included), so nothing of the virtual desktop leaks into the image.

The session is throwaway: HOME and FREEDOM_HOSTS_DIR point at a temporary copy of the
repository's config/, so the operator's profile, bookmarks and host lists are never read
or written (the auto-allow of CDN hosts writes to allow.conf). A page pictured with its
author CSS must be in the repository's allow.conf and js.conf (the trusted-host doctrine).

--profile DIR pictures what a given user sees instead: DIR is copied to the throwaway HOME as
~/.config/freedom and FREEDOM_HOSTS_DIR is left unset, so the search path is the one a real
launch has. --cwd DIR starts the window from another working directory.

--home DIR keeps the session's HOME in DIR across runs (what the window saved, such as extension
storage, is there for the next run); --profile seeds it only when it is empty.
--reload reloads the first tab once after --wait: an extension's background registers its
content scripts at start-up (scripting.registerContentScripts), so only a later load has them.

Usage: guishot.py [--bin PATH] [--out PNG] [--wait S] [--profile DIR] [--cwd DIR] [--reload] URL [URL...]
Exit 0 when the picture was written, 1 when it was not, 2 when the environment is missing.

## Contents

- **Functions:** [`xdo`](#xdo), [`drag`](#drag), [`act`](#act), [`main`](#main)
- **Constants:** [`TAB_GAP_S`](#tab_gap_s), [`KEY_DELAY_MS`](#key_delay_ms), [`SHOT_PERIOD_S`](#shot_period_s), [`POINTER_PARK`](#pointer_park)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_guishot_py__drag(["drag"])
    n_tools_guishot_py__xdo(["xdo"])
    n_tools_guishot_py__act(["act"])
    n_tools_guishot_py__main(["main"])
    n_tools_guitime_py__start_display["guitime.start_display"]
    n_tools_guishot_py__drag --> n_tools_guishot_py__xdo
    n_tools_guishot_py__act --> n_tools_guishot_py__drag
    n_tools_guishot_py__act --> n_tools_guishot_py__xdo
    n_tools_guishot_py__main --> n_tools_guishot_py__act
    n_tools_guishot_py__main --> n_tools_guishot_py__drag
    n_tools_guishot_py__main --> n_tools_guishot_py__xdo
    n_tools_guishot_py__main -.-> n_tools_guitime_py__start_display
```

## Functions

<a id="xdo"></a>

### `xdo`

`function` | [tools/guishot.py:47](../../tools/guishot.py#L47)

```python
def xdo(env, *args)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `env` |  |  |  |
| `*args` |  |  |  |

*Called by:* [`act`](#act), [`drag`](#drag), [`main`](#main), [`drive`](tools.guistall.py.md#drive)

---

<a id="drag"></a>

### `drag`

`function` | [tools/guishot.py:52](../../tools/guishot.py#L52)

```python
def drag(xenv, spec)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `xenv` |  |  |  |
| `spec` |  |  |  |

*Calls:* [`xdo`](#xdo)

*Called by:* [`act`](#act), [`main`](#main)

---

<a id="act"></a>

### `act`

`function` | [tools/guishot.py:64](../../tools/guishot.py#L64)

```python
def act(xenv, spec)
```

One step of --act.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `xenv` |  |  |  |
| `spec` |  |  |  |

**Raises**

- `SystemExit`: (raised in the body, not documented)

*Calls:* [`drag`](#drag), [`xdo`](#xdo)

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [tools/guishot.py:89](../../tools/guishot.py#L89)

```python
def main()
```

*Calls:* [`act`](#act), [`drag`](#drag), [`xdo`](#xdo), [`start_display`](tools.guitime.py.md#start_display)

---

## Constants

<a id="tab_gap_s"></a>

### `TAB_GAP_S`

`constant` | [tools/guishot.py:41](../../tools/guishot.py#L41)

```python
TAB_GAP_S = 2.5
```

---

<a id="key_delay_ms"></a>

### `KEY_DELAY_MS`

`constant` | [tools/guishot.py:42](../../tools/guishot.py#L42)

```python
KEY_DELAY_MS = 20
```

---

<a id="shot_period_s"></a>

### `SHOT_PERIOD_S`

`constant` | [tools/guishot.py:43](../../tools/guishot.py#L43)

```python
SHOT_PERIOD_S = 3.5
```

---

<a id="pointer_park"></a>

### `POINTER_PARK`

`constant` | [tools/guishot.py:44](../../tools/guishot.py#L44)

```python
POINTER_PARK = ('1290', '890')
```

---
