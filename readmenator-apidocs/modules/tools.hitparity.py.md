# `tools.hitparity`

> Source: [tools/hitparity.py:1](../../tools/hitparity.py#L1) | language `py` | coverage 14.3% | [API index](../index.md)

hitparity -- does an event land where Firefox would put it?

(spec/hit_parity.md)

Each page opens in the REAL Freedom window (nested weston) and real pointer clicks are made on a grid over
it. The page notes the innermost element each mousedown reached; the same page in Firefox, at the same
viewport size, is asked for elementFromPoint there (through shadow roots). The page also answers a denser
grid with its own elementFromPoint, which is compared the same way.
A point is right when Firefox names that element within SLACK px: a glyph edge is not a hit-test bug.

Usage: hitparity.py [--bin PATH] [--min PCT] [-v] page.html ...
Exit 0 when every page reaches the minimum, 1 when one does not, 2 when the environment is missing.

## Contents

- **Functions:** [`with_probe`](#with_probe), [`in_freedom`](#in_freedom), [`firefox`](#firefox), [`in_firefox`](#in_firefox), [`score`](#score), [`main`](#main)
- **Constants:** [`CHROME_H`](#chrome_h), [`GRID`](#grid), [`SLACK`](#slack), [`MIN_CLICKS`](#min_clicks), [`PROBE`](#probe)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_hitparity_py__main(["main"])
    n_tools_hitparity_py__firefox(["firefox"])
    n_tools_hitparity_py__in_firefox(["in_firefox"])
    n_tools_hitparity_py__in_freedom(["in_freedom"])
    n_tools_hitparity_py__score(["score"])
    n_tools_hitparity_py__with_probe(["with_probe"])
    n_tools_guitime_py__start_display["guitime.start_display"]
    n_tools_hitparity_py__main --> n_tools_hitparity_py__firefox
    n_tools_hitparity_py__main --> n_tools_hitparity_py__in_firefox
    n_tools_hitparity_py__main --> n_tools_hitparity_py__in_freedom
    n_tools_hitparity_py__main --> n_tools_hitparity_py__score
    n_tools_hitparity_py__main --> n_tools_hitparity_py__with_probe
    n_tools_hitparity_py__main -.-> n_tools_guitime_py__start_display
```

## Functions

<a id="with_probe"></a>

### `with_probe`

`function` | [tools/hitparity.py:45](../../tools/hitparity.py#L45)

```python
def with_probe(page, tmp)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `page` |  |  |  |
| `tmp` |  |  |  |

*Called by:* [`main`](#main)

---

<a id="in_freedom"></a>

### `in_freedom`

`function` | [tools/hitparity.py:54](../../tools/hitparity.py#L54)

```python
def in_freedom(binary, page, env, hosts, tmp)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `binary` |  |  |  |
| `page` |  |  |  |
| `env` |  |  |  |
| `hosts` |  |  |  |
| `tmp` |  |  |  |

*Called by:* [`main`](#main)

---

<a id="firefox"></a>

### `firefox`

`function` | [tools/hitparity.py:90](../../tools/hitparity.py#L90)

```python
def firefox()
```

*Called by:* [`main`](#main)

---

<a id="in_firefox"></a>

### `in_firefox`

`function` | [tools/hitparity.py:105](../../tools/hitparity.py#L105)

```python
def in_firefox(drv, page, got)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `drv` |  |  |  |
| `page` |  |  |  |
| `got` |  |  |  |

*Called by:* [`main`](#main)

---

<a id="score"></a>

### `score`

`function` | [tools/hitparity.py:117](../../tools/hitparity.py#L117)

```python
def score(kind, page, mine, theirs, verbose)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `kind` |  |  |  |
| `page` |  |  |  |
| `mine` |  |  |  |
| `theirs` |  |  |  |
| `verbose` |  |  |  |

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [tools/hitparity.py:125](../../tools/hitparity.py#L125)

```python
def main()
```

*Calls:* [`start_display`](tools.guitime.py.md#start_display), [`firefox`](#firefox), [`in_firefox`](#in_firefox), [`in_freedom`](#in_freedom), [`score`](#score), [`with_probe`](#with_probe)

---

## Constants

<a id="chrome_h"></a>

### `CHROME_H`

`constant` | [tools/hitparity.py:27](../../tools/hitparity.py#L27)

```python
CHROME_H = 80
```

---

<a id="grid"></a>

### `GRID`

`constant` | [tools/hitparity.py:29](../../tools/hitparity.py#L29)

```python
GRID = 24
```

---

<a id="slack"></a>

### `SLACK`

`constant` | [tools/hitparity.py:30](../../tools/hitparity.py#L30)

```python
SLACK = 2
```

---

<a id="min_clicks"></a>

### `MIN_CLICKS`

`constant` | [tools/hitparity.py:32](../../tools/hitparity.py#L32)

```python
MIN_CLICKS = 0.8
```

---

<a id="probe"></a>

### `PROBE`

`constant` | [tools/hitparity.py:34](../../tools/hitparity.py#L34)

```python
PROBE
```

---
