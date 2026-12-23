# `tools.csplit`

> Source: [tools/csplit.py:1](../../tools/csplit.py#L1) | language `py` | coverage 33.3% | [API index](../index.md)

Split one C translation unit into several by contract (CLAUDE.md section 3, anti-monolith).

usage: python3 tools/csplit.py SRC.c HEADER_OUT.h PLAN.json   (or: make csplit SRC= HDR= PLAN=)

PLAN = {"header_guard": "...", "header_doc": "/* ... */",
        "unit_prelude": "#define _GNU_SOURCE

"            (optional),
        "units": [{"file": "src/x.c", "doc": "/* ... */", "ranges": [[from, to), ...]}, ...]}

Line ranges are in SRC as it is now; a top-level function or variable belongs to the unit
whose range holds the line its code starts on (unit 0 takes what no range claims). Types,
macros, includes and _Static_asserts go to the header in their original order. Prototypes
are regenerated: a function or variable another unit uses loses `static` and is declared
in the header; the rest keep `static` and get a forward prototype only when used before
their definition. A layered header (gui/) is requested with "layout_from", "layout" and
"shared" entries.

It refuses a macro defined after its name was already used: hoisting it to the header
would rebind the earlier uses (tab.c's `#define read_full tab_read_full` turned the
buffered reader into self-recursion). The result must still be proved equivalent: build
with -Werror, `make test`, and byte-identical `--download-png`/`--dump-layout` output over
the corpus and examples/ against the binary before the split.

## Contents

- **Functions:** [`skip_ws_comments`](#skip_ws_comments), [`strip_comments`](#strip_comments), [`strip_strings`](#strip_strings), [`unit_of`](#unit_of), [`unstatic`](#unstatic)

## Functions

<a id="skip_ws_comments"></a>

### `skip_ws_comments`

`function` | [tools/csplit.py:43](../../tools/csplit.py#L43)

```python
def skip_ws_comments(j)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `j` |  |  |  |

---

<a id="strip_comments"></a>

### `strip_comments`

`function` | [tools/csplit.py:124](../../tools/csplit.py#L124)

```python
def strip_comments(s)
```

Removes C-style block comments (never inside a string) and a leading BOM into a fresh NUL-terminated buffer; each comment becomes one space.

NULL on OOM. Caller frees.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` |  |  |  |

> **Inherited:** Documentation from [`strip_comments`](#strip_comments) (src/css_internal.h:482).

---

<a id="strip_strings"></a>

### `strip_strings`

`function` | [tools/csplit.py:129](../../tools/csplit.py#L129)

```python
def strip_strings(s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` |  |  |  |

---

<a id="unit_of"></a>

### `unit_of`

`function` | [tools/csplit.py:167](../../tools/csplit.py#L167)

```python
def unit_of(line)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `line` |  |  |  |

---

<a id="unstatic"></a>

### `unstatic`

`function` | [tools/csplit.py:198](../../tools/csplit.py#L198)

```python
def unstatic(s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` |  |  |  |

---
