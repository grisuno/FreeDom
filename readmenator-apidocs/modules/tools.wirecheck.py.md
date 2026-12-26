# `tools.wirecheck`

> Source: [tools/wirecheck.py:1](../../tools/wirecheck.py#L1) | language `py` | coverage 50.0% | [API index](../index.md)

Every int the worker writes for a box must be read once, at an index inside the array.

read_view (src/tab_view_in.c) names the wire slots of a pv_box_def by number: `f[12]` or, in a loop, `f[191 + k]`.
Removing fields shifts them all, and one left behind reads another field, or past the end. This walks the
function's text and compares the slots it names with 0..TAB_WIRE_BOX_F_N-1.

## Contents

- **Functions:** [`main`](#main)
- **Constants:** [`RUNS`](#runs)

## Functions

<a id="main"></a>

### `main`

`function` | [tools/wirecheck.py:14](../../tools/wirecheck.py#L14)

```python
def main() -> int
```

**Returns:** `int`

---

## Constants

<a id="runs"></a>

### `RUNS`

`constant` | [tools/wirecheck.py:11](../../tools/wirecheck.py#L11)

```python
RUNS = {'PV_MASK_GEO_N': None, 'k < 4': 4}
```

---
