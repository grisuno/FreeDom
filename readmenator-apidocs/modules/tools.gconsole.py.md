# `tools.gconsole`

> Source: [tools/gconsole.py:1](../../tools/gconsole.py#L1) | language `py` | coverage 40.0% | [API index](../index.md)

gconsole -- what a live page's console says in Freedom's window and not in Firefox.

Each page is loaded in the real window (tools/guishot.py) and in Firefox (tools/fflive.py), both with
its scripts and the network on, and the errors and warnings of Freedom that Firefox does not report
are printed. A page both engines complain about the same way prints nothing.

Usage: gconsole.py [--wait s] [--shots DIR] [--all] URL [URL ...]

## Contents

- **Functions:** [`key`](#key), [`freedom`](#freedom), [`firefox`](#firefox), [`main`](#main)
- **Constants:** [`HERE`](#here)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_gconsole_py__main(["main"])
    n_tools_gconsole_py__firefox(["firefox"])
    n_tools_gconsole_py__freedom(["freedom"])
    n_tools_gconsole_py__key(["key"])
    n_tools_gconsole_py__main --> n_tools_gconsole_py__firefox
    n_tools_gconsole_py__main --> n_tools_gconsole_py__freedom
    n_tools_gconsole_py__main --> n_tools_gconsole_py__key
```

## Functions

<a id="key"></a>

### `key`

`function` | [tools/gconsole.py:22](../../tools/gconsole.py#L22)

```python
def key(line)
```

The words of a message without what changes between two loads (numbers, addresses, quotes).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `line` |  |  |  |

*Called by:* [`main`](#main)

---

<a id="freedom"></a>

### `freedom`

`function` | [tools/gconsole.py:28](../../tools/gconsole.py#L28)

```python
def freedom(url, wait, shot, tmp, binary)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` |  |  |  |
| `wait` |  |  |  |
| `shot` |  |  |  |
| `tmp` |  |  |  |
| `binary` |  |  |  |

*Called by:* [`main`](#main)

---

<a id="firefox"></a>

### `firefox`

`function` | [tools/gconsole.py:43](../../tools/gconsole.py#L43)

```python
def firefox(url, wait)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` |  |  |  |
| `wait` |  |  |  |

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [tools/gconsole.py:49](../../tools/gconsole.py#L49)

```python
def main()
```

*Calls:* [`firefox`](#firefox), [`freedom`](#freedom), [`key`](#key)

---

## Constants

<a id="here"></a>

### `HERE`

`constant` | [tools/gconsole.py:19](../../tools/gconsole.py#L19)

```python
HERE = os.path.dirname(os.path.abspath(__file__))
```

---
