# `include/dbg_core.h`

> Source: [include/dbg_core.h:1](../../include/dbg_core.h#L1) | language `h` | coverage 39.1% | [API index](../index.md)

## Contents

- **Structs:** [`dbg_break`](#dbg_break), [`dbg_breaks`](#dbg_breaks), [`dbg_place`](#dbg_place), [`dbg_stepper`](#dbg_stepper)
- **Enums:** [`dbg_why`](#dbg_why)
- **Type Aliases:** [`at`](#at), [`file`](#file), [`breaks`](#breaks)
- **Functions:** [`dbg_breaks_free`](#dbg_breaks_free), [`dbg_breaks_has`](#dbg_breaks_has), [`dbg_breaks_toggle`](#dbg_breaks_toggle), [`dbg_breaks_write`](#dbg_breaks_write), [`dbg_breaks_read`](#dbg_breaks_read), [`dbg_needs_depth`](#dbg_needs_depth), [`task`](#task), [`dbg_go`](#dbg_go)
- **Macros:** [`DBG_MAX_BREAKS`](#dbg_max_breaks), [`DBG_FILE_MAX`](#dbg_file_max), [`DBG_LINE_MAX`](#dbg_line_max), [`DBG_TEXT_MAX`](#dbg_text_max), [`DBG_STATE_MAX`](#dbg_state_max), [`DBG_CMD_MAX`](#dbg_cmd_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class dbg_break
    <<struct>> dbg_break
    class at
    <<type_alias>> at
    class dbg_breaks
    <<struct>> dbg_breaks
    class dbg_why
    <<enum>> dbg_why
    class file
    <<type_alias>> file
    class dbg_place
    <<struct>> dbg_place
    class breaks
    <<type_alias>> breaks
    class dbg_stepper
    <<struct>> dbg_stepper
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_include_dbg_core_h__DBG_CMD_MAX(["DBG_CMD_MAX"])
    n_include_dbg_core_h__file(["file"])
    n_include_dbg_core_h__DBG_CMD_MAX --> n_include_dbg_core_h__file
```

## Structs

<a id="dbg_break"></a>

### `dbg_break`

`struct` | [include/dbg_core.h:23](../../include/dbg_core.h#L23)

```c
typedef struct dbg_break
```

---

<a id="dbg_breaks"></a>

### `dbg_breaks`

`struct` | [include/dbg_core.h:29](../../include/dbg_core.h#L29)

```c
typedef struct dbg_breaks
```

---

<a id="dbg_place"></a>

### `dbg_place`

`struct` | [include/dbg_core.h:50](../../include/dbg_core.h#L50)

```c
typedef struct dbg_place { uint32_t file; int line; int depth; uint32_t task; } dbg_place;
```

---

<a id="dbg_stepper"></a>

### `dbg_stepper`

`struct` | [include/dbg_core.h:52](../../include/dbg_core.h#L52)

```c
typedef struct dbg_stepper
```

---

## Enums

<a id="dbg_why"></a>

### `dbg_why`

`enum` | [include/dbg_core.h:48](../../include/dbg_core.h#L48)

```c
typedef enum dbg_why { DBG_NO = 0, DBG_BREAKPOINT, DBG_STEP, DBG_STATEMENT } dbg_why;
```

---

## Type Aliases

<a id="at"></a>

### `at`

`type_alias` | [include/dbg_core.h:28](../../include/dbg_core.h#L28)

```c
typedef struct dbg_breaks { dbg_break at[DBG_MAX_BREAKS];
```

---

<a id="file"></a>

### `file`

`type_alias` | [include/dbg_core.h:49](../../include/dbg_core.h#L49)

```c
typedef struct dbg_place { uint32_t file;
```

---

<a id="breaks"></a>

### `breaks`

`type_alias` | [include/dbg_core.h:51](../../include/dbg_core.h#L51)

```c
typedef struct dbg_stepper { dbg_breaks breaks;
```

---

## Functions

<a id="dbg_breaks_free"></a>

### `dbg_breaks_free`

`function` | [include/dbg_core.h:34](../../include/dbg_core.h#L34)

```c
void dbg_breaks_free(dbg_breaks *b);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `dbg_breaks *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dbg_core.c.md#llvmfuzzertestoneinput), [`jdbg_free`](src.js_debug.c.md#jdbg_free)

---

<a id="dbg_breaks_has"></a>

### `dbg_breaks_has`

`function` | [include/dbg_core.h:36](../../include/dbg_core.h#L36)

```c
int dbg_breaks_has(const dbg_breaks *b, const char *file, size_t flen, int line);
```

1 = there is one there.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `dbg_breaks *` |  |  |
| `file` | `char *` |  |  |
| `flen` | `size_t` |  |  |
| `line` | `int` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dbg_core.c.md#llvmfuzzertestoneinput), [`debug_has_break`](gui.bui_debug.c.md#debug_has_break)

---

<a id="dbg_breaks_toggle"></a>

### `dbg_breaks_toggle`

`function` | [include/dbg_core.h:38](../../include/dbg_core.h#L38)

```c
int dbg_breaks_toggle(dbg_breaks *b, const char *file, size_t flen, int line);
```

Adds or removes it: 1 = now set, 0 = now not, -1 = refused (full, OOM, a name or line out of range).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `dbg_breaks *` |  |  |
| `file` | `char *` |  |  |
| `flen` | `size_t` |  |  |
| `line` | `int` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dbg_core.c.md#llvmfuzzertestoneinput), [`debug_toggle_break`](gui.bui_debug.c.md#debug_toggle_break)

---

<a id="dbg_breaks_write"></a>

### `dbg_breaks_write`

`function` | [include/dbg_core.h:40](../../include/dbg_core.h#L40)

```c
size_t dbg_breaks_write(const dbg_breaks *b, char *out, size_t cap);
```

One "<line>\t<file>\n" each, NUL-terminated.

The length, or (size_t)-1 when cap is short.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `dbg_breaks *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dbg_core.c.md#llvmfuzzertestoneinput)

---

<a id="dbg_breaks_read"></a>

### `dbg_breaks_read`

`function` | [include/dbg_core.h:42](../../include/dbg_core.h#L42)

```c
int dbg_breaks_read(dbg_breaks *b, const char *text, size_t n);
```

Replaces b with what text[0,n) says.

0, or -1 for anything dbg_breaks_write cannot have written (b untouched).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `dbg_breaks *` |  |  |
| `text` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dbg_core.c.md#llvmfuzzertestoneinput), [`jdbg_set_breaks`](src.js_debug.c.md#jdbg_set_breaks)

---

<a id="dbg_needs_depth"></a>

### `dbg_needs_depth`

`function` | [include/dbg_core.h:60](../../include/dbg_core.h#L60)

```c
int dbg_needs_depth(const dbg_stepper *s);
```

Nonzero when dbg_stmt reads at->depth.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `dbg_stepper *` |  |  |

**Returns:** `int`

---

<a id="task"></a>

### `task`

`function` | [include/dbg_core.h:62](../../include/dbg_core.h#L62)

```c
* another task (an event, a timer) runs. */ dbg_why dbg_stmt(dbg_stepper *s, const dbg_place *at, int is_debugger_statement);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `event` | `an` |  |  |
| `timer` | `a` |  |  |

**Returns:** `* another`

---

<a id="dbg_go"></a>

### `dbg_go`

`function` | [include/dbg_core.h:65](../../include/dbg_core.h#L65)

```c
void dbg_go(dbg_stepper *s, int cmd, const dbg_place *at);
```

The user lets it go on from [`at`](#at).

Any other command byte runs.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `dbg_stepper *` |  |  |
| `cmd` | `int` |  |  |
| `at` | `dbg_place *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dbg_core.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="dbg_max_breaks"></a>

### `DBG_MAX_BREAKS`

`macro` | [include/dbg_core.h:16](../../include/dbg_core.h#L16)

```c
#define DBG_MAX_BREAKS
```

---

<a id="dbg_file_max"></a>

### `DBG_FILE_MAX`

`macro` | [include/dbg_core.h:17](../../include/dbg_core.h#L17)

```c
#define DBG_FILE_MAX
```

---

<a id="dbg_line_max"></a>

### `DBG_LINE_MAX`

`macro` | [include/dbg_core.h:18](../../include/dbg_core.h#L18)

```c
#define DBG_LINE_MAX
```

bytes of a script's name

---

<a id="dbg_text_max"></a>

### `DBG_TEXT_MAX`

`macro` | [include/dbg_core.h:19](../../include/dbg_core.h#L19)

```c
#define DBG_TEXT_MAX
```

---

<a id="dbg_state_max"></a>

### `DBG_STATE_MAX`

`macro` | [include/dbg_core.h:20](../../include/dbg_core.h#L20)

```c
#define DBG_STATE_MAX
```

bytes of a list as text

---

<a id="dbg_cmd_max"></a>

### `DBG_CMD_MAX`

`macro` | [include/dbg_core.h:21](../../include/dbg_core.h#L21)

```c
#define DBG_CMD_MAX
```

bytes of what a stopped script shows

*Calls:* [`file`](#file)

---
