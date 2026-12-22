# `tools.idl_lengths`

> Source: [tools/idl_lengths.py:1](../../tools/idl_lengths.py#L1) | language `py` | coverage 25.0% | [API index](../index.md)

idl_lengths -- the `length` Firefox 153 gives each platform function, where Freedom's differs.

A host function written in JS takes its `length` from its parameter list, so `setTimeout(f, ms)`
answered 2 where Firefox's WebIDL answers 1: a one-line "not a real browser" test. This tool diffs
two dumps made by the same expression (tools/idl_dump.js) -- one from Firefox, one from Freedom's
real window -- and writes the entries that differ as the C string the seal applies
(src/js_idl_len.inc, spec/js_native.md "Longitudes WebIDL").

Usage: idl_lengths.py <firefox-dump.txt> <freedom-dump.txt> <out.inc>
Dump lines: "Iface ctor N", "Iface#member N" (prototype), "window.member N"; "get" for accessors.

## Contents

- **Functions:** [`load`](#load), [`keep`](#keep), [`main`](#main)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_idl_lengths_py__main(["main"])
    n_tools_idl_lengths_py__keep(["keep"])
    n_tools_idl_lengths_py__load(["load"])
    n_tools_idl_lengths_py__main --> n_tools_idl_lengths_py__keep
    n_tools_idl_lengths_py__main --> n_tools_idl_lengths_py__load
```

## Functions

<a id="load"></a>

### `load`

`function` | [tools/idl_lengths.py:18](../../tools/idl_lengths.py#L18)

```python
def load(path)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` |  |  |  |

*Called by:* [`main`](#main)

---

<a id="keep"></a>

### `keep`

`function` | [tools/idl_lengths.py:28](../../tools/idl_lengths.py#L28)

```python
def keep(key)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `key` |  |  |  |

*Called by:* [`ext_icon_land`](gui.bui_action.c.md#ext_icon_land), [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [tools/idl_lengths.py:37](../../tools/idl_lengths.py#L37)

```python
def main()
```

*Calls:* [`keep`](#keep), [`load`](#load)

---
