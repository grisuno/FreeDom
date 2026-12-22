# `tools.ffbreaks`

> Source: [tools/ffbreaks.py:1](../../tools/ffbreaks.py#L1) | language `py` | coverage 33.3% | [API index](../index.md)

ffbreaks -- where Firefox may break a line, as a fixture for tests/test_line_break.c.

Every sample is laid out in a zero-width box, so every soft wrap opportunity is taken.
Output, one line per sample: the text with each break marked by a space (samples hold
none), code points as hex:  0061 0062 | 4e2d

Usage: ffbreaks.py > tests/data/line_breaks.txt      (make line-breaks)

## Contents

- **Functions:** [`samples`](#samples), [`main`](#main)
- **Constants:** [`REPS`](#reps), [`TEXTS`](#texts), [`SCRIPT`](#script)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_ffbreaks_py__main(["main"])
    n_tools_ffbreaks_py__samples(["samples"])
    n_tools_ffbreaks_py__main --> n_tools_ffbreaks_py__samples
```

## Functions

<a id="samples"></a>

### `samples`

`function` | [tools/ffbreaks.py:55](../../tools/ffbreaks.py#L55)

```python
def samples()
```

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [tools/ffbreaks.py:68](../../tools/ffbreaks.py#L68)

```python
def main()
```

*Calls:* [`samples`](#samples)

---

## Constants

<a id="reps"></a>

### `REPS`

`constant` | [tools/ffbreaks.py:19](../../tools/ffbreaks.py#L19)

```python
REPS
```

---

<a id="texts"></a>

### `TEXTS`

`constant` | [tools/ffbreaks.py:24](../../tools/ffbreaks.py#L24)

```python
TEXTS
```

---

<a id="script"></a>

### `SCRIPT`

`constant` | [tools/ffbreaks.py:36](../../tools/ffbreaks.py#L36)

```python
SCRIPT
```

---
