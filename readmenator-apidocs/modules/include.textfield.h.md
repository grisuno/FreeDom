# `include/textfield.h`

> Source: [include/textfield.h:1](../../include/textfield.h#L1) | language `h` | coverage 39.3% | [API index](../index.md)

## Contents

- **Structs:** [`tf_history`](#tf_history), [`tf_field`](#tf_field)
- **Enums:** [`tf_status`](#tf_status)
- **Functions:** [`tf_init`](#tf_init), [`tf_free`](#tf_free), [`tf_take`](#tf_take), [`tf_clear`](#tf_clear), [`tf_backspace`](#tf_backspace), [`tf_delete`](#tf_delete), [`tf_move`](#tf_move), [`tf_step`](#tf_step), [`tf_word`](#tf_word), [`tf_edge`](#tf_edge), [`tf_to`](#tf_to), [`tf_home`](#tf_home), [`tf_end`](#tf_end), [`tf_select_all`](#tf_select_all), [`tf_pick_word`](#tf_pick_word), [`tf_selection`](#tf_selection), [`tf_undo`](#tf_undo), [`tf_redo`](#tf_redo), [`tf_text`](#tf_text), [`tf_len`](#tf_len), [`tf_cursor`](#tf_cursor)
- **Macros:** [`TF_MAX`](#tf_max), [`TF_UNDO_MAX`](#tf_undo_max), [`TF_SECRET_MAX`](#tf_secret_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class tf_history
    <<struct>> tf_history
    class tf_field
    <<struct>> tf_field
    class tf_status
    <<enum>> tf_status
```

## Structs

<a id="tf_history"></a>

### `tf_history`

`struct` | [include/textfield.h:21](../../include/textfield.h#L21)

```c
struct tf_history;
```

---

<a id="tf_field"></a>

### `tf_field`

`struct` | [include/textfield.h:24](../../include/textfield.h#L24)

```c
typedef struct tf_field
```

{0} is an empty field.

Owns its text: tf_free releases it, tf_take moves it; never assign one.

---

## Enums

<a id="tf_status"></a>

### `tf_status`

`enum` | [include/textfield.h:36](../../include/textfield.h#L36)

```c
typedef enum tf_status
```

---

## Functions

<a id="tf_init"></a>

### `tf_init`

`function` | [include/textfield.h:43](../../include/textfield.h#L43)

```c
void tf_init(tf_field *f);
```

Every function is NULL-safe. tf_init is for a field that owns nothing yet.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

---

<a id="tf_free"></a>

### `tf_free`

`function` | [include/textfield.h:44](../../include/textfield.h#L44)

```c
void tf_free(tf_field *f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_textfield.c.md#llvmfuzzertestoneinput)

---

<a id="tf_take"></a>

### `tf_take`

`function` | [include/textfield.h:45](../../include/textfield.h#L45)

```c
void tf_take(tf_field *dst, tf_field *src);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `tf_field *` |  |  |
| `src` | `tf_field *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_textfield.c.md#llvmfuzzertestoneinput)

---

<a id="tf_clear"></a>

### `tf_clear`

`function` | [include/textfield.h:49](../../include/textfield.h#L49)

```c
void tf_clear(tf_field *f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

---

<a id="tf_backspace"></a>

### `tf_backspace`

`function` | [include/textfield.h:56](../../include/textfield.h#L56)

```c
void tf_backspace(tf_field *f);
```

Deletes the selection, or the character before / after the caret.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_textfield.c.md#llvmfuzzertestoneinput)

---

<a id="tf_delete"></a>

### `tf_delete`

`function` | [include/textfield.h:57](../../include/textfield.h#L57)

```c
void tf_delete(tf_field *f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_textfield.c.md#llvmfuzzertestoneinput)

---

<a id="tf_move"></a>

### `tf_move`

`function` | [include/textfield.h:60](../../include/textfield.h#L60)

```c
void tf_move(tf_field *f, long delta);
```

The caret.

With extend the anchor stays, which selects. tf_move is tf_step without extend.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |
| `delta` | `long` |  |  |

---

<a id="tf_step"></a>

### `tf_step`

`function` | [include/textfield.h:61](../../include/textfield.h#L61)

```c
void tf_step(tf_field *f, long delta, int extend);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |
| `delta` | `long` |  |  |
| `extend` | `int` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_textfield.c.md#llvmfuzzertestoneinput)

---

<a id="tf_word"></a>

### `tf_word`

`function` | [include/textfield.h:62](../../include/textfield.h#L62)

```c
void tf_word(tf_field *f, int dir, int extend);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |
| `dir` | `int` |  |  |
| `extend` | `int` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_textfield.c.md#llvmfuzzertestoneinput)

---

<a id="tf_edge"></a>

### `tf_edge`

`function` | [include/textfield.h:63](../../include/textfield.h#L63)

```c
void tf_edge(tf_field *f, int dir, int extend);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |
| `dir` | `int` |  |  |
| `extend` | `int` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_textfield.c.md#llvmfuzzertestoneinput)

---

<a id="tf_to"></a>

### `tf_to`

`function` | [include/textfield.h:64](../../include/textfield.h#L64)

```c
void tf_to(tf_field *f, size_t pos, int extend);
```

of the line

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |
| `pos` | `size_t` |  |  |
| `extend` | `int` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_textfield.c.md#llvmfuzzertestoneinput)

---

<a id="tf_home"></a>

### `tf_home`

`function` | [include/textfield.h:65](../../include/textfield.h#L65)

```c
void tf_home(tf_field *f);
```

moved back to a character's start

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

---

<a id="tf_end"></a>

### `tf_end`

`function` | [include/textfield.h:66](../../include/textfield.h#L66)

```c
void tf_end(tf_field *f);
```

of the text

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

---

<a id="tf_select_all"></a>

### `tf_select_all`

`function` | [include/textfield.h:67](../../include/textfield.h#L67)

```c
void tf_select_all(tf_field *f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_textfield.c.md#llvmfuzzertestoneinput)

---

<a id="tf_pick_word"></a>

### `tf_pick_word`

`function` | [include/textfield.h:68](../../include/textfield.h#L68)

```c
void tf_pick_word(tf_field *f, size_t pos);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |
| `pos` | `size_t` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_textfield.c.md#llvmfuzzertestoneinput)

---

<a id="tf_selection"></a>

### `tf_selection`

`function` | [include/textfield.h:71](../../include/textfield.h#L71)

```c
int tf_selection(const tf_field *f, size_t *a, size_t *b);
```

1 with a selection, and its ends in [*a, *b) (either may be NULL).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |
| `a` | `size_t *` |  |  |
| `b` | `size_t *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_textfield.c.md#llvmfuzzertestoneinput)

---

<a id="tf_undo"></a>

### `tf_undo`

`function` | [include/textfield.h:74](../../include/textfield.h#L74)

```c
int tf_undo(tf_field *f);
```

1 when there was a step to take.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_textfield.c.md#llvmfuzzertestoneinput)

---

<a id="tf_redo"></a>

### `tf_redo`

`function` | [include/textfield.h:75](../../include/textfield.h#L75)

```c
int tf_redo(tf_field *f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_textfield.c.md#llvmfuzzertestoneinput)

---

<a id="tf_text"></a>

### `tf_text`

`function` `const` | [include/textfield.h:77](../../include/textfield.h#L77)

```c
const char *tf_text(const tf_field *f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

**Returns:** `char *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_textfield.c.md#llvmfuzzertestoneinput)

---

<a id="tf_len"></a>

### `tf_len`

`function` | [include/textfield.h:78](../../include/textfield.h#L78)

```c
size_t tf_len(const tf_field *f);
```

"" when empty

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

**Returns:** `size_t`

---

<a id="tf_cursor"></a>

### `tf_cursor`

`function` | [include/textfield.h:79](../../include/textfield.h#L79)

```c
size_t tf_cursor(const tf_field *f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

**Returns:** `size_t`

---

## Macros

<a id="tf_max"></a>

### `TF_MAX`

`macro` | [include/textfield.h:16](../../include/textfield.h#L16)

```c
#define TF_MAX
```

---

<a id="tf_undo_max"></a>

### `TF_UNDO_MAX`

`macro` | [include/textfield.h:17](../../include/textfield.h#L17)

```c
#define TF_UNDO_MAX
```

bytes a field may hold, its NUL included

---

<a id="tf_secret_max"></a>

### `TF_SECRET_MAX`

`macro` | [include/textfield.h:19](../../include/textfield.h#L19)

```c
#define TF_SECRET_MAX
```

---
