# `include/ext_api.h`

> Source: [include/ext_api.h:1](../../include/ext_api.h#L1) | language `h` | coverage 40.0% | [API index](../index.md)

## Contents

- **Structs:** [`xa_result`](#xa_result)
- **Type Aliases:** [`xa_state`](#xa_state)
- **Functions:** [`xa_new`](#xa_new), [`xa_free`](#xa_free), [`xa_add_ext`](#xa_add_ext), [`xa_call`](#xa_call), [`xa_result_free`](#xa_result_free), [`res`](#res), [`xa_inject_message`](#xa_inject_message), [`xa_scripts_manifest`](#xa_scripts_manifest)
- **Macros:** [`XA_MAX_EXTS`](#xa_max_exts), [`XA_MAX_AREA`](#xa_max_area), [`XA_MAX_KEYS`](#xa_max_keys), [`XA_MAX_SCRIPTS`](#xa_max_scripts), [`XA_MAX_RULES`](#xa_max_rules), [`XA_MAX_CALL`](#xa_max_call), [`XA_MAX_TARGETS`](#xa_max_targets), [`XA_MAX_FILES`](#xa_max_files), [`XA_MAX_INJECT`](#xa_max_inject)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class xa_state
    <<type_alias>> xa_state
    class xa_result
    <<struct>> xa_result
```

## Structs

<a id="xa_result"></a>

### `xa_result`

`struct` | [include/ext_api.h:25](../../include/ext_api.h#L25)

```c
typedef struct xa_result
```

---

## Type Aliases

<a id="xa_state"></a>

### `xa_state`

`type_alias` | [include/ext_api.h:22](../../include/ext_api.h#L22)

```c
typedef struct xa_state xa_state;
```

code or CSS of one injection

---

## Functions

<a id="xa_new"></a>

### `xa_new`

`function` | [include/ext_api.h:42](../../include/ext_api.h#L42)

```c
xa_state *xa_new(void);
```

**Returns:** `xa_state *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_api.c.md#llvmfuzzertestoneinput)

---

<a id="xa_free"></a>

### `xa_free`

`function` | [include/ext_api.h:43](../../include/ext_api.h#L43)

```c
void xa_free(xa_state *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_api.c.md#llvmfuzzertestoneinput)

---

<a id="xa_add_ext"></a>

### `xa_add_ext`

`function` | [include/ext_api.h:46](../../include/ext_api.h#L46)

```c
int xa_add_ext(xa_state *s, uint16_t ext, const char *manifest, size_t len);
```

Declares extension ext from its manifest JSON.

0, or -1 (bad index, bad JSON, OOM).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `manifest` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_api.c.md#llvmfuzzertestoneinput)

---

<a id="xa_call"></a>

### `xa_call`

`function` | [include/ext_api.h:50](../../include/ext_api.h#L50)

```c
int xa_call(xa_state *s, uint16_t ext, const char *call, size_t len, xa_result *out);
```

Runs one call.

0 with *out filled (answer or error), -1 on OOM / no such extension (out has nothing to free).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `call` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `xa_result *` |  |  |

**Returns:** `int`

---

<a id="xa_result_free"></a>

### `xa_result_free`

`function` | [include/ext_api.h:51](../../include/ext_api.h#L51)

```c
void xa_result_free(xa_result *r);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `xa_result *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_api.c.md#llvmfuzzertestoneinput)

---

<a id="res"></a>

### `res`

`function` | [include/ext_api.h:55](../../include/ext_api.h#L55)

```c
* the flags in *res (its json is moved into the reply: nothing to free in res). Anything that is * not a call returns 0 (route it as a runtime message). A malformed call returns 1 with *reply * NULL:
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `res` | `its json is moved into the reply: nothing to free in` |  |  |

**Returns:** `* the flags in *`

---

<a id="xa_inject_message"></a>

### `xa_inject_message`

`function` | [include/ext_api.h:64](../../include/ext_api.h#L64)

```c
char *xa_inject_message(int css, const char *text, size_t len, size_t *out_len);
```

The wire message that makes a window run an injection: "e\t0\t{"css":0|1|2,"code":"..."}" (2: user origin, taken by the worker itself, never by page-reachable code). malloc'd; NULL on OOM or when text exceeds XA_MAX_INJECT.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `css` | `int` |  |  |
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `char *`

---

<a id="xa_scripts_manifest"></a>

### `xa_scripts_manifest`

`function` | [include/ext_api.h:68](../../include/ext_api.h#L68)

```c
char *xa_scripts_manifest(const xa_state *s, uint16_t ext, size_t *len);
```

ext's registered content scripts in the manifest's own shape (snake_case keys), as a JSON array (owned; "[]" when none).

For the store's dynamic layer. NULL on OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_api.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="xa_max_exts"></a>

### `XA_MAX_EXTS`

`macro` | [include/ext_api.h:13](../../include/ext_api.h#L13)

```c
#define XA_MAX_EXTS
```

---

<a id="xa_max_area"></a>

### `XA_MAX_AREA`

`macro` | [include/ext_api.h:14](../../include/ext_api.h#L14)

```c
#define XA_MAX_AREA
```

---

<a id="xa_max_keys"></a>

### `XA_MAX_KEYS`

`macro` | [include/ext_api.h:15](../../include/ext_api.h#L15)

```c
#define XA_MAX_KEYS
```

bytes per storage area per extension

---

<a id="xa_max_scripts"></a>

### `XA_MAX_SCRIPTS`

`macro` | [include/ext_api.h:16](../../include/ext_api.h#L16)

```c
#define XA_MAX_SCRIPTS
```

---

<a id="xa_max_rules"></a>

### `XA_MAX_RULES`

`macro` | [include/ext_api.h:17](../../include/ext_api.h#L17)

```c
#define XA_MAX_RULES
```

---

<a id="xa_max_call"></a>

### `XA_MAX_CALL`

`macro` | [include/ext_api.h:18](../../include/ext_api.h#L18)

```c
#define XA_MAX_CALL
```

---

<a id="xa_max_targets"></a>

### `XA_MAX_TARGETS`

`macro` | [include/ext_api.h:19](../../include/ext_api.h#L19)

```c
#define XA_MAX_TARGETS
```

one call's JSON

---

<a id="xa_max_files"></a>

### `XA_MAX_FILES`

`macro` | [include/ext_api.h:20](../../include/ext_api.h#L20)

```c
#define XA_MAX_FILES
```

windows one executeScript/insertCSS reaches

---

<a id="xa_max_inject"></a>

### `XA_MAX_INJECT`

`macro` | [include/ext_api.h:21](../../include/ext_api.h#L21)

```c
#define XA_MAX_INJECT
```

---
