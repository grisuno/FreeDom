# `include/ext_api.h`

> Source: [include/ext_api.h:1](../../include/ext_api.h#L1) | language `h` | coverage 46.7% | [API index](../index.md)

## Contents

- **Structs:** [`xa_result`](#xa_result), [`xa_tab`](#xa_tab)
- **Enums:** [`xa_tab_op`](#xa_tab_op)
- **Type Aliases:** [`xa_state`](#xa_state), [`id`](#id)
- **Functions:** [`xa_new`](#xa_new), [`xa_free`](#xa_free), [`xa_add_ext`](#xa_add_ext), [`xa_call`](#xa_call), [`xa_result_free`](#xa_result_free), [`res`](#res), [`xa_inject_message`](#xa_inject_message), [`xa_scripts_manifest`](#xa_scripts_manifest), [`rules`](#rules), [`xa_storage_restore`](#xa_storage_restore), [`xa_set_tabs`](#xa_set_tabs), [`xa_grant_active_tab`](#xa_grant_active_tab), [`xa_net_state`](#xa_net_state)
- **Macros:** [`XA_MAX_EXTS`](#xa_max_exts), [`XA_MAX_AREA`](#xa_max_area), [`XA_MAX_KEYS`](#xa_max_keys), [`XA_MAX_SCRIPTS`](#xa_max_scripts), [`XA_MAX_RULES`](#xa_max_rules), [`XA_MAX_REGEX_RULES`](#xa_max_regex_rules), [`XA_MAX_CALL`](#xa_max_call), [`XA_MAX_TARGETS`](#xa_max_targets), [`XA_MAX_FILES`](#xa_max_files), [`XA_MAX_INJECT`](#xa_max_inject), [`XA_MAX_TABS`](#xa_max_tabs)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class xa_state
    <<type_alias>> xa_state
    class xa_result
    <<struct>> xa_result
    class xa_tab_op
    <<enum>> xa_tab_op
    class id
    <<type_alias>> id
    class xa_tab
    <<struct>> xa_tab
```

## Structs

<a id="xa_result"></a>

### `xa_result`

`struct` | [include/ext_api.h:26](../../include/ext_api.h#L26)

```c
typedef struct xa_result
```

---

<a id="xa_tab"></a>

### `xa_tab`

`struct` | [include/ext_api.h:59](../../include/ext_api.h#L59)

```c
typedef struct xa_tab
```

One tab of the window, as tabs.query sees it (the caller's strings are copied).

---

## Enums

<a id="xa_tab_op"></a>

### `xa_tab_op`

`enum` | [include/ext_api.h:54](../../include/ext_api.h#L54)

```c
typedef enum xa_tab_op
```

---

## Type Aliases

<a id="xa_state"></a>

### `xa_state`

`type_alias` | [include/ext_api.h:23](../../include/ext_api.h#L23)

```c
typedef struct xa_state xa_state;
```

code or CSS of one injection

---

<a id="id"></a>

### `id`

`type_alias` | [include/ext_api.h:59](../../include/ext_api.h#L59)

```c
typedef struct xa_tab { uint32_t id;
```

One tab of the window, as tabs.query sees it (the caller's strings are copied).

---

## Functions

<a id="xa_new"></a>

### `xa_new`

`function` | [include/ext_api.h:68](../../include/ext_api.h#L68)

```c
xa_state *xa_new(void);
```

**Returns:** `xa_state *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_api.c.md#llvmfuzzertestoneinput)

---

<a id="xa_free"></a>

### `xa_free`

`function` | [include/ext_api.h:69](../../include/ext_api.h#L69)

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

`function` | [include/ext_api.h:72](../../include/ext_api.h#L72)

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

`function` | [include/ext_api.h:76](../../include/ext_api.h#L76)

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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_api.c.md#llvmfuzzertestoneinput)

---

<a id="xa_result_free"></a>

### `xa_result_free`

`function` | [include/ext_api.h:77](../../include/ext_api.h#L77)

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

`function` | [include/ext_api.h:81](../../include/ext_api.h#L81)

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

`function` | [include/ext_api.h:90](../../include/ext_api.h#L90)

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

`function` | [include/ext_api.h:94](../../include/ext_api.h#L94)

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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_api.c.md#llvmfuzzertestoneinput), [`wxs_apply_api`](src.webext_store.c.md#wxs_apply_api)

---

<a id="rules"></a>

### `rules`

`function` | [include/ext_api.h:97](../../include/ext_api.h#L97)

```c
* and *rules its dynamic then session rules (JSON array), both malloc'd. 0, or -1 (none set). */ /* The persistent areas (local, sync) of ext as one image (spec/ext_background.md 4b, tanda 134): * "FX
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `array` | `JSON` |  |  |

**Returns:** `* and *`

---

<a id="xa_storage_restore"></a>

### `xa_storage_restore`

`function` | [include/ext_api.h:105](../../include/ext_api.h#L105)

```c
int xa_storage_restore(xa_state *s, uint16_t ext, const uint8_t *img, size_t len);
```

Replaces ext's local and sync areas with an image from xa_storage_dump, after checking ALL of it (known area, key without NUL and not repeated, value is JSON, quotas).

0, or -1 with nothing changed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `img` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_api.c.md#llvmfuzzertestoneinput)

---

<a id="xa_set_tabs"></a>

### `xa_set_tabs`

`function` | [include/ext_api.h:109](../../include/ext_api.h#L109)

```c
int xa_set_tabs(xa_state *s, const xa_tab *tabs, size_t n);
```

The window's tabs now, for tabs.query/tabs.get (replaces the previous list).

0, or -1 (OOM, more than XA_MAX_TABS: nothing changed).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `tabs` | `xa_tab *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_api.c.md#llvmfuzzertestoneinput)

---

<a id="xa_grant_active_tab"></a>

### `xa_grant_active_tab`

`function` | [include/ext_api.h:115](../../include/ext_api.h#L115)

```c
int xa_grant_active_tab(xa_state *s, uint16_t ext, uint32_t id);
```

activeTab (spec/ext_pages.md 7): the user invoked ext's action on tab [`id`](#id) (a uid of the last xa_set_tabs).

With the "activeTab" permission, ext sees that tab's url/title while the tab stays on the URL it had then; one grant per extension. 0, or -1 (no such tab, bad args). Without the permission it grants nothing and returns 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `id` | `uint32_t` |  |  |

**Returns:** `int`

---

<a id="xa_net_state"></a>

### `xa_net_state`

`function` | [include/ext_api.h:117](../../include/ext_api.h#L117)

```c
int xa_net_state(const xa_state *s, uint16_t ext, char **ids, size_t *ids_len, char **rules, size_t *rules_len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `ids` | `char **` |  |  |
| `ids_len` | `size_t *` |  |  |
| `rules` | `char **` |  |  |
| `rules_len` | `size_t *` |  |  |

**Returns:** `int`

*Called by:* [`wxs_apply_api`](src.webext_store.c.md#wxs_apply_api)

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

<a id="xa_max_regex_rules"></a>

### `XA_MAX_REGEX_RULES`

`macro` | [include/ext_api.h:18](../../include/ext_api.h#L18)

```c
#define XA_MAX_REGEX_RULES
```

---

<a id="xa_max_call"></a>

### `XA_MAX_CALL`

`macro` | [include/ext_api.h:19](../../include/ext_api.h#L19)

```c
#define XA_MAX_CALL
```

dynamic + session, as Chrome's MAX_NUMBER_OF_REGEX_RULES

---

<a id="xa_max_targets"></a>

### `XA_MAX_TARGETS`

`macro` | [include/ext_api.h:20](../../include/ext_api.h#L20)

```c
#define XA_MAX_TARGETS
```

one call's JSON

---

<a id="xa_max_files"></a>

### `XA_MAX_FILES`

`macro` | [include/ext_api.h:21](../../include/ext_api.h#L21)

```c
#define XA_MAX_FILES
```

windows one executeScript/insertCSS reaches

---

<a id="xa_max_inject"></a>

### `XA_MAX_INJECT`

`macro` | [include/ext_api.h:22](../../include/ext_api.h#L22)

```c
#define XA_MAX_INJECT
```

---

<a id="xa_max_tabs"></a>

### `XA_MAX_TABS`

`macro` | [include/ext_api.h:66](../../include/ext_api.h#L66)

```c
#define XA_MAX_TABS
```

---
