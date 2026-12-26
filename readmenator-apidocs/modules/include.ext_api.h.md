# `include/ext_api.h`

> Source: [include/ext_api.h:1](../../include/ext_api.h#L1) | language `h` | coverage 55.8% | [API index](../index.md)

## Contents

- **Structs:** [`xa_result`](#xa_result), [`xa_frame`](#xa_frame), [`xa_tab`](#xa_tab)
- **Enums:** [`xa_tab_op`](#xa_tab_op)
- **Type Aliases:** [`xa_state`](#xa_state), [`id`](#id), [`id`](#id)
- **Functions:** [`xa_new`](#xa_new), [`xa_free`](#xa_free), [`xa_add_ext`](#xa_add_ext), [`xa_call`](#xa_call), [`xa_result_free`](#xa_result_free), [`xa_set_caller`](#xa_set_caller), [`xa_set_next_tab`](#xa_set_next_tab), [`res`](#res), [`xa_may_inject`](#xa_may_inject), [`xa_inject_message`](#xa_inject_message), [`xa_scripts_manifest`](#xa_scripts_manifest), [`rules`](#rules), [`xa_storage_restore`](#xa_storage_restore), [`xa_set_tabs`](#xa_set_tabs), [`xa_tab_events`](#xa_tab_events), [`xa_action_view`](#xa_action_view), [`xa_action_clicked`](#xa_action_clicked), [`xa_menu_rows`](#xa_menu_rows), [`NULL`](#null), [`xa_grant_active_tab`](#xa_grant_active_tab), [`xa_net_state`](#xa_net_state)
- **Macros:** [`XA_MAX_EXTS`](#xa_max_exts), [`XA_MAX_AREA`](#xa_max_area), [`XA_MAX_KEYS`](#xa_max_keys), [`XA_MAX_SCRIPTS`](#xa_max_scripts), [`XA_MAX_RULES`](#xa_max_rules), [`XA_MAX_REGEX_RULES`](#xa_max_regex_rules), [`XA_MAX_CALL`](#xa_max_call), [`XA_MAX_TARGETS`](#xa_max_targets), [`XA_MAX_FILES`](#xa_max_files), [`XA_MAX_INJECT`](#xa_max_inject), [`XA_VERSION_MAX`](#xa_version_max), [`XA_MAX_FRAMES`](#xa_max_frames), [`XA_MAX_TABS`](#xa_max_tabs), [`XA_CALLER_BG`](#xa_caller_bg)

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
    class xa_frame
    <<struct>> xa_frame
    class id
    <<type_alias>> id
    class xa_tab
    <<struct>> xa_tab
```

## Structs

<a id="xa_result"></a>

### `xa_result`

`struct` | [include/ext_api.h:29](../../include/ext_api.h#L29)

```c
typedef struct xa_result
```

---

<a id="xa_frame"></a>

### `xa_frame`

`struct` `const` | [include/ext_api.h:71](../../include/ext_api.h#L71)

```c
typedef struct xa_frame { uint32_t id; const char *url; } xa_frame; /* a live iframe: its window uid */
```

One tab of the window, as tabs.query sees it (the caller's strings are copied).

---

<a id="xa_tab"></a>

### `xa_tab`

`struct` | [include/ext_api.h:72](../../include/ext_api.h#L72)

```c
typedef struct xa_tab
```

a live iframe: its window uid

---

## Enums

<a id="xa_tab_op"></a>

### `xa_tab_op`

`enum` | [include/ext_api.h:65](../../include/ext_api.h#L65)

```c
typedef enum xa_tab_op
```

---

## Type Aliases

<a id="xa_state"></a>

### `xa_state`

`type_alias` | [include/ext_api.h:26](../../include/ext_api.h#L26)

```c
typedef struct xa_state xa_state;
```

code or CSS of one injection

---

<a id="id"></a>

### `id`

`type_alias` `const` | [include/ext_api.h:71](../../include/ext_api.h#L71)

```c
typedef struct xa_frame { uint32_t id;
```

One tab of the window, as tabs.query sees it (the caller's strings are copied).

---

<a id="id"></a>

### `id`

`type_alias` | [include/ext_api.h:72](../../include/ext_api.h#L72)

```c
typedef struct xa_tab { uint32_t id;
```

a live iframe: its window uid

---

## Functions

<a id="xa_new"></a>

### `xa_new`

`function` | [include/ext_api.h:88](../../include/ext_api.h#L88)

```c
xa_state *xa_new(void);
```

**Returns:** `xa_state *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_api.c.md#llvmfuzzertestoneinput)

---

<a id="xa_free"></a>

### `xa_free`

`function` | [include/ext_api.h:89](../../include/ext_api.h#L89)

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

`function` | [include/ext_api.h:92](../../include/ext_api.h#L92)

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

`function` | [include/ext_api.h:96](../../include/ext_api.h#L96)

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

`function` | [include/ext_api.h:97](../../include/ext_api.h#L97)

```c
void xa_result_free(xa_result *r);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `xa_result *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_api.c.md#llvmfuzzertestoneinput)

---

<a id="xa_set_caller"></a>

### `xa_set_caller`

`function` | [include/ext_api.h:102](../../include/ext_api.h#L102)

```c
void xa_set_caller(xa_state *s, uint32_t tab);
```

the extension's background: the only one runtime.started answers

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `tab` | `uint32_t` |  |  |

---

<a id="xa_set_next_tab"></a>

### `xa_set_next_tab`

`function` | [include/ext_api.h:105](../../include/ext_api.h#L105)

```c
void xa_set_next_tab(xa_state *s, uint32_t id);
```

The id the window will give the next tab: what tabs.create answers with.

0 = unknown, the answer is null.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `id` | `uint32_t` |  |  |

---

<a id="res"></a>

### `res`

`function` | [include/ext_api.h:109](../../include/ext_api.h#L109)

```c
* the flags in *res (its json is moved into the reply: nothing to free in res). Anything that is * not a call returns 0 (route it as a runtime message). A malformed call returns 1 with *reply * NULL:
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `res` | `its json is moved into the reply: nothing to free in` |  |  |

**Returns:** `* the flags in *`

*Called by:* [`post`](src.shims.scheduler.js.md#post)

---

<a id="xa_may_inject"></a>

### `xa_may_inject`

`function` | [include/ext_api.h:117](../../include/ext_api.h#L117)

```c
int xa_may_inject(const xa_state *s, uint16_t ext, uint32_t uid);
```

1 when ext may run code in window uid (a tab or frame of the last xa_set_tabs) as it is now: a host permission covers its document, or activeTab does.

Checked again when it is delivered.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `uid` | `uint32_t` |  |  |

**Returns:** `int`

---

<a id="xa_inject_message"></a>

### `xa_inject_message`

`function` | [include/ext_api.h:122](../../include/ext_api.h#L122)

```c
char *xa_inject_message(const xa_result *r, uint64_t id, const char *text, size_t len, const char *meta, size_t mlen, size_t *out_len);
```

The wire message that makes a window run injection r (spec/ext_inject.md): "i\t<id>\t{...}"; id 0 when no answer is awaited; meta: the extension's WX_ITEM_META text, for a page without its world. malloc'd; NULL on OOM or when text or meta exceeds XA_MAX_INJECT.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `xa_result *` |  |  |
| `id` | `uint64_t` |  |  |
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `meta` | `char *` |  |  |
| `mlen` | `size_t` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `char *`

---

<a id="xa_scripts_manifest"></a>

### `xa_scripts_manifest`

`function` | [include/ext_api.h:127](../../include/ext_api.h#L127)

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

`function` | [include/ext_api.h:130](../../include/ext_api.h#L130)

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

`function` | [include/ext_api.h:139](../../include/ext_api.h#L139)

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

`function` | [include/ext_api.h:143](../../include/ext_api.h#L143)

```c
int xa_set_tabs(xa_state *s, const xa_tab *tabs, size_t n);
```

The window's tabs now, for tabs.query/tabs.get.

0: same as the last list. 1: replaced, and xa_tab_events says what happened. -1: OOM or over XA_MAX_TABS/XA_MAX_FRAMES, nothing changed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `tabs` | `xa_tab *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_api.c.md#llvmfuzzertestoneinput)

---

<a id="xa_tab_events"></a>

### `xa_tab_events`

`function` | [include/ext_api.h:147](../../include/ext_api.h#L147)

```c
char *xa_tab_events(const xa_state *s, uint16_t ext, size_t *len);
```

What the last xa_set_tabs that returned 1 changed, as the wire message ext's background gets ("n\t0\t[[event,args],...]", spec/ext_background.md 4c): owned, or NULL (nothing ext may see).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

---

<a id="xa_action_view"></a>

### `xa_action_view`

`function` | [include/ext_api.h:150](../../include/ext_api.h#L150)

```c
void xa_action_view(const xa_state *s, uint16_t ext, uint32_t tab, xc_view *out);
```

ext's toolbar button while tab is in front (spec/ext_action.md); borrowed until the next call.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `tab` | `uint32_t` |  |  |
| `out` | `xc_view *` |  |  |

---

<a id="xa_action_clicked"></a>

### `xa_action_clicked`

`function` | [include/ext_api.h:154](../../include/ext_api.h#L154)

```c
char *xa_action_clicked(const xa_state *s, uint16_t ext, uint32_t id, size_t *len);
```

The user pressed ext's toolbar button, which has no popup: action.onClicked(tab) for tab id, as the same wire message.

Owned, or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `id` | `uint32_t` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

---

<a id="xa_menu_rows"></a>

### `xa_menu_rows`

`function` | [include/ext_api.h:157](../../include/ext_api.h#L157)

```c
size_t xa_menu_rows(const xa_state *s, uint16_t ext, const xu_ctx *c, xu_row *rows, size_t cap);
```

ext's context menu items for a click c (spec/ext_menu.md), as xu_rows.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `c` | `xu_ctx *` |  |  |
| `rows` | `xu_row *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

---

<a id="null"></a>

### `NULL`

`function` | [include/ext_api.h:160](../../include/ext_api.h#L160)

```c
* NULL (gone, disabled). *kept: the change must be stored (xa_storage_dump). */ char *xa_menu_clicked(xa_state *s, uint16_t ext, const char *id, const xu_ctx *c, uint32_t tab, int *kept, size_t *len);
```

**Returns:** `*`

---

<a id="xa_grant_active_tab"></a>

### `xa_grant_active_tab`

`function` | [include/ext_api.h:167](../../include/ext_api.h#L167)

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

`function` | [include/ext_api.h:169](../../include/ext_api.h#L169)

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

`macro` | [include/ext_api.h:16](../../include/ext_api.h#L16)

```c
#define XA_MAX_EXTS
```

---

<a id="xa_max_area"></a>

### `XA_MAX_AREA`

`macro` | [include/ext_api.h:17](../../include/ext_api.h#L17)

```c
#define XA_MAX_AREA
```

---

<a id="xa_max_keys"></a>

### `XA_MAX_KEYS`

`macro` | [include/ext_api.h:18](../../include/ext_api.h#L18)

```c
#define XA_MAX_KEYS
```

bytes per storage area per extension

---

<a id="xa_max_scripts"></a>

### `XA_MAX_SCRIPTS`

`macro` | [include/ext_api.h:19](../../include/ext_api.h#L19)

```c
#define XA_MAX_SCRIPTS
```

---

<a id="xa_max_rules"></a>

### `XA_MAX_RULES`

`macro` | [include/ext_api.h:20](../../include/ext_api.h#L20)

```c
#define XA_MAX_RULES
```

---

<a id="xa_max_regex_rules"></a>

### `XA_MAX_REGEX_RULES`

`macro` | [include/ext_api.h:21](../../include/ext_api.h#L21)

```c
#define XA_MAX_REGEX_RULES
```

---

<a id="xa_max_call"></a>

### `XA_MAX_CALL`

`macro` | [include/ext_api.h:22](../../include/ext_api.h#L22)

```c
#define XA_MAX_CALL
```

dynamic + session, as Chrome's MAX_NUMBER_OF_REGEX_RULES

---

<a id="xa_max_targets"></a>

### `XA_MAX_TARGETS`

`macro` | [include/ext_api.h:23](../../include/ext_api.h#L23)

```c
#define XA_MAX_TARGETS
```

one call's JSON

---

<a id="xa_max_files"></a>

### `XA_MAX_FILES`

`macro` | [include/ext_api.h:24](../../include/ext_api.h#L24)

```c
#define XA_MAX_FILES
```

(a tab and its frames) windows one executeScript/insertCSS reaches

---

<a id="xa_max_inject"></a>

### `XA_MAX_INJECT`

`macro` | [include/ext_api.h:25](../../include/ext_api.h#L25)

```c
#define XA_MAX_INJECT
```

---

<a id="xa_version_max"></a>

### `XA_VERSION_MAX`

`macro` | [include/ext_api.h:84](../../include/ext_api.h#L84)

```c
#define XA_VERSION_MAX
```

---

<a id="xa_max_frames"></a>

### `XA_MAX_FRAMES`

`macro` | [include/ext_api.h:85](../../include/ext_api.h#L85)

```c
#define XA_MAX_FRAMES
```

---

<a id="xa_max_tabs"></a>

### `XA_MAX_TABS`

`macro` | [include/ext_api.h:86](../../include/ext_api.h#L86)

```c
#define XA_MAX_TABS
```

---

<a id="xa_caller_bg"></a>

### `XA_CALLER_BG`

`macro` | [include/ext_api.h:101](../../include/ext_api.h#L101)

```c
#define XA_CALLER_BG
```

The tab the next calls come from, as the trusted parent knows it (tabs.getCurrent); 0 = none (a background, the action's panel).

---
