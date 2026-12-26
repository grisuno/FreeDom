# `src/textfield.c`

> Source: [src/textfield.c:1](../../src/textfield.c#L1) | language `c` | coverage 38.7% | [API index](../index.md)

textfield -- see include/textfield.h and spec/textfield.md.

## Contents

- **Structs:** [`snap`](#snap), [`stack`](#stack), [`tf_history`](#tf_history)
- **Enums:** [`edit_kind`](#edit_kind), [`char_class`](#char_class)
- **Functions:** [`tf_init`](#tf_init), [`tf_free`](#tf_free), [`tf_take`](#tf_take), [`tf_set`](#tf_set), [`tf_clear`](#tf_clear), [`tf_selection`](#tf_selection), [`tf_insert`](#tf_insert), [`tf_insert_text`](#tf_insert_text), [`tf_backspace`](#tf_backspace), [`tf_delete`](#tf_delete), [`tf_step`](#tf_step), [`tf_move`](#tf_move), [`tf_word`](#tf_word), [`tf_edge`](#tf_edge), [`tf_to`](#tf_to), [`tf_home`](#tf_home), [`tf_end`](#tf_end), [`tf_select_all`](#tf_select_all), [`tf_pick_word`](#tf_pick_word), [`tf_undo`](#tf_undo), [`tf_redo`](#tf_redo), [`tf_text`](#tf_text), [`tf_len`](#tf_len), [`tf_cursor`](#tf_cursor)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class snap
    <<struct>> snap
    class stack
    <<struct>> stack
    class stack_v
    <<type_alias>> stack_v
    class edit_kind
    <<enum>> edit_kind
    class tf_history
    <<struct>> tf_history
    class char_class
    <<enum>> char_class
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_textfield_c__tf_take(["tf_take"])
    n_src_textfield_c__tf_free(["tf_free"])
    n_src_textfield_c__tf_clear(["tf_clear"])
    n_src_textfield_c__tf_set(["tf_set"])
    n_src_textfield_c__tf_insert(["tf_insert"])
    n_src_textfield_c__tf_selection(["tf_selection"])
    n_src_textfield_c__tf_insert_text(["tf_insert_text"])
    n_src_textfield_c__tf_step(["tf_step"])
    n_src_textfield_c__tf_move(["tf_move"])
    n_src_textfield_c__tf_word(["tf_word"])
    n_src_textfield_c__tf_text(["tf_text"])
    n_src_textfield_c__tf_edge(["tf_edge"])
    n_src_textfield_c__tf_home(["tf_home"])
    n_src_textfield_c__tf_to(["tf_to"])
    n_src_textfield_c__tf_end(["tf_end"])
    n_src_textfield_c__tf_len(["tf_len"])
    n_include_utf8_step_h__u8_next["utf8_step.u8_next"]
    n_include_utf8_step_h__u8_prev["utf8_step.u8_prev"]
    n_src_textfield_c__tf_take --> n_src_textfield_c__tf_free
    n_src_textfield_c__tf_clear --> n_src_textfield_c__tf_set
    n_src_textfield_c__tf_insert --> n_src_textfield_c__tf_selection
    n_src_textfield_c__tf_insert_text --> n_src_textfield_c__tf_selection
    n_src_textfield_c__tf_step --> n_src_textfield_c__tf_selection
    n_src_textfield_c__tf_move --> n_src_textfield_c__tf_step
    n_src_textfield_c__tf_word --> n_src_textfield_c__tf_text
    n_src_textfield_c__tf_edge --> n_src_textfield_c__tf_text
    n_src_textfield_c__tf_home --> n_src_textfield_c__tf_to
    n_src_textfield_c__tf_end --> n_src_textfield_c__tf_len
    n_src_textfield_c__tf_end --> n_src_textfield_c__tf_to
    n_src_textfield_c__tf_step -.-> n_include_utf8_step_h__u8_next
    n_src_textfield_c__tf_step -.-> n_include_utf8_step_h__u8_prev
```

## Structs

<a id="snap"></a>

### `snap`

`struct` | [src/textfield.c:9](../../src/textfield.c#L9)

```c
typedef struct snap { char *s; size_t len, cursor, anchor; } snap;
```

---

<a id="stack"></a>

### `stack`

`struct` | [src/textfield.c:12](../../src/textfield.c#L12)

```c
typedef struct stack { snap v[TF_UNDO_MAX]; size_t n, bytes; } stack;
```

A stack of the states to go back to, oldest first.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`v`](#stack-v) | type_alias | A stack of the states to go back to, oldest first. |

<a id="stack-v"></a>

#### `stack.v`

`type_alias` | [src/textfield.c:12](../../src/textfield.c#L12)

```c
typedef struct stack { snap v[TF_UNDO_MAX];
```

A stack of the states to go back to, oldest first.

---

<a id="tf_history"></a>

### `tf_history`

`struct` | [src/textfield.c:16](../../src/textfield.c#L16)

```c
struct tf_history
```

---

## Enums

<a id="edit_kind"></a>

### `edit_kind`

`enum` | [src/textfield.c:14](../../src/textfield.c#L14)

```c
typedef enum edit_kind { ED_NONE = 0, ED_TYPE, ED_ERASE, ED_OTHER } edit_kind;
```

---

<a id="char_class"></a>

### `char_class`

`enum` | [src/textfield.c:192](../../src/textfield.c#L192)

```c
typedef enum char_class { CC_SPACE, CC_WORD, CC_MARK } char_class;
```

---

## Functions

<a id="tf_init"></a>

### `tf_init`

`function` | [src/textfield.c:62](../../src/textfield.c#L62)

```c
void tf_init(tf_field *f)
```

Every function is NULL-safe. tf_init is for a field that owns nothing yet.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

> **Inherited:** Documentation from [`tf_init`](#tf_init) (include/textfield.h:40).

---

<a id="tf_free"></a>

### `tf_free`

`function` | [src/textfield.c:64](../../src/textfield.c#L64)

```c
void tf_free(tf_field *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

*Called by:* [`tf_take`](#tf_take)

---

<a id="tf_take"></a>

### `tf_take`

`function` | [src/textfield.c:71](../../src/textfield.c#L71)

```c
void tf_take(tf_field *dst, tf_field *src)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `tf_field *` |  |  |
| `src` | `tf_field *` |  |  |

*Calls:* [`tf_free`](#tf_free)

---

<a id="tf_set"></a>

### `tf_set`

`function` | [src/textfield.c:94](../../src/textfield.c#L94)

```c
tf_status tf_set(tf_field *f, const char *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |
| `s` | `char *` |  |  |

**Returns:** `tf_status`

*Called by:* [`star_open`](gui.bui_bookmarks.c.md#star_open), [`field_paint`](gui.bui_field.c.md#field_paint), [`rebuild_inputs`](gui.bui_load.c.md#rebuild_inputs), [`tf_clear`](#tf_clear)

---

<a id="tf_clear"></a>

### `tf_clear`

`function` | [src/textfield.c:107](../../src/textfield.c#L107)

```c
void tf_clear(tf_field *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

*Calls:* [`tf_set`](#tf_set)

---

<a id="tf_selection"></a>

### `tf_selection`

`function` | [src/textfield.c:109](../../src/textfield.c#L109)

```c
int tf_selection(const tf_field *f, size_t *a, size_t *b)
```

1 with a selection, and its ends in [*a, *b) (either may be NULL).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |
| `a` | `size_t *` |  |  |
| `b` | `size_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`tf_selection`](#tf_selection) (include/textfield.h:68).

*Called by:* [`tf_insert`](#tf_insert), [`tf_insert_text`](#tf_insert_text), [`tf_step`](#tf_step)

---

<a id="tf_insert"></a>

### `tf_insert`

`function` | [src/textfield.c:131](../../src/textfield.c#L131)

```c
tf_status tf_insert(tf_field *f, char c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |
| `c` | `char` |  |  |

**Returns:** `tf_status`

*Calls:* [`tf_selection`](#tf_selection)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_textfield.c.md#llvmfuzzertestoneinput), [`field_key`](gui.bui_field.c.md#field_key), [`freebug_handle_key`](gui.bui_freebug.c.md#freebug_handle_key), [`panel_edit`](gui.bui_panel.c.md#panel_edit)

---

<a id="tf_insert_text"></a>

### `tf_insert_text`

`function` | [src/textfield.c:138](../../src/textfield.c#L138)

```c
tf_status tf_insert_text(tf_field *f, const char *s, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `tf_status`

*Calls:* [`tf_selection`](#tf_selection)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_textfield.c.md#llvmfuzzertestoneinput), [`field_key`](gui.bui_field.c.md#field_key), [`field_paste`](gui.bui_field.c.md#field_paste)

---

<a id="tf_backspace"></a>

### `tf_backspace`

`function` | [src/textfield.c:170](../../src/textfield.c#L170)

```c
void tf_backspace(tf_field *f)
```

Deletes the selection, or the character before / after the caret.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

> **Inherited:** Documentation from [`tf_backspace`](#tf_backspace) (include/textfield.h:53).

---

<a id="tf_delete"></a>

### `tf_delete`

`function` | [src/textfield.c:171](../../src/textfield.c#L171)

```c
void tf_delete(tf_field *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

---

<a id="tf_step"></a>

### `tf_step`

`function` | [src/textfield.c:178](../../src/textfield.c#L178)

```c
void tf_step(tf_field *f, long delta, int extend)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |
| `delta` | `long` |  |  |
| `extend` | `int` |  |  |

*Calls:* [`u8_next`](include.utf8_step.h.md#u8_next), [`u8_prev`](include.utf8_step.h.md#u8_prev), [`tf_selection`](#tf_selection)

*Called by:* [`tf_move`](#tf_move)

---

<a id="tf_move"></a>

### `tf_move`

`function` | [src/textfield.c:190](../../src/textfield.c#L190)

```c
void tf_move(tf_field *f, long delta)
```

The caret.

With extend the anchor stays, which selects. tf_move is tf_step without extend.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |
| `delta` | `long` |  |  |

> **Inherited:** Documentation from [`tf_move`](#tf_move) (include/textfield.h:57).

*Calls:* [`tf_step`](#tf_step)

---

<a id="tf_word"></a>

### `tf_word`

`function` | [src/textfield.c:201](../../src/textfield.c#L201)

```c
void tf_word(tf_field *f, int dir, int extend)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |
| `dir` | `int` |  |  |
| `extend` | `int` |  |  |

*Calls:* [`tf_text`](#tf_text)

---

<a id="tf_edge"></a>

### `tf_edge`

`function` | [src/textfield.c:215](../../src/textfield.c#L215)

```c
void tf_edge(tf_field *f, int dir, int extend)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |
| `dir` | `int` |  |  |
| `extend` | `int` |  |  |

*Calls:* [`tf_text`](#tf_text)

---

<a id="tf_to"></a>

### `tf_to`

`function` | [src/textfield.c:224](../../src/textfield.c#L224)

```c
void tf_to(tf_field *f, size_t pos, int extend)
```

of the line

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |
| `pos` | `size_t` |  |  |
| `extend` | `int` |  |  |

> **Inherited:** Documentation from [`tf_to`](#tf_to) (include/textfield.h:61).

*Called by:* [`tf_end`](#tf_end), [`tf_home`](#tf_home)

---

<a id="tf_home"></a>

### `tf_home`

`function` | [src/textfield.c:231](../../src/textfield.c#L231)

```c
void tf_home(tf_field *f)
```

moved back to a character's start

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

> **Inherited:** Documentation from [`tf_home`](#tf_home) (include/textfield.h:62).

*Calls:* [`tf_to`](#tf_to)

---

<a id="tf_end"></a>

### `tf_end`

`function` | [src/textfield.c:232](../../src/textfield.c#L232)

```c
void tf_end(tf_field *f)
```

of the text

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

> **Inherited:** Documentation from [`tf_end`](#tf_end) (include/textfield.h:63).

*Calls:* [`tf_len`](#tf_len), [`tf_to`](#tf_to)

---

<a id="tf_select_all"></a>

### `tf_select_all`

`function` | [src/textfield.c:234](../../src/textfield.c#L234)

```c
void tf_select_all(tf_field *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

---

<a id="tf_pick_word"></a>

### `tf_pick_word`

`function` | [src/textfield.c:240](../../src/textfield.c#L240)

```c
void tf_pick_word(tf_field *f, size_t pos)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |
| `pos` | `size_t` |  |  |

---

<a id="tf_undo"></a>

### `tf_undo`

`function` | [src/textfield.c:270](../../src/textfield.c#L270)

```c
int tf_undo(tf_field *f)
```

1 when there was a step to take.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`tf_undo`](#tf_undo) (include/textfield.h:71).

---

<a id="tf_redo"></a>

### `tf_redo`

`function` | [src/textfield.c:271](../../src/textfield.c#L271)

```c
int tf_redo(tf_field *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

**Returns:** `int`

---

<a id="tf_text"></a>

### `tf_text`

`function` `const` | [src/textfield.c:273](../../src/textfield.c#L273)

```c
const char *tf_text(const tf_field *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

**Returns:** `char *`

*Called by:* [`tf_edge`](#tf_edge), [`tf_word`](#tf_word)

---

<a id="tf_len"></a>

### `tf_len`

`function` | [src/textfield.c:274](../../src/textfield.c#L274)

```c
size_t tf_len(const tf_field *f)
```

"" when empty

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`tf_len`](#tf_len) (include/textfield.h:75).

*Called by:* [`tf_end`](#tf_end)

---

<a id="tf_cursor"></a>

### `tf_cursor`

`function` | [src/textfield.c:275](../../src/textfield.c#L275)

```c
size_t tf_cursor(const tf_field *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |

**Returns:** `size_t`

---
