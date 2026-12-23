# `src/js_native.c`

> Source: [src/js_native.c:1](../../src/js_native.c#L1) | language `c` | coverage 16.7% | [API index](../index.md)

## Contents

- **Functions:** [`jn_class_id`](#jn_class_id), [`jn_host_eval`](#jn_host_eval), [`IMPL`](#impl), [`jn_seal`](#jn_seal)
- **Macros:** [`JN_SUPPORTS_MAX`](#jn_supports_max)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_native_c__jn_seal(["jn_seal"])
    n_src_js_native_c__jn_host_eval(["jn_host_eval"])
    n_include_js_idl_h__jid_finish["js_idl.jid_finish"]
    n_src_js_native_internal_h__js_host_slot["js_native_internal.js_host_slot"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_native_c__jn_seal --> n_src_js_native_c__jn_host_eval
    n_src_js_native_c__jn_seal -.-> n_include_js_idl_h__jid_finish
    n_src_js_native_c__jn_seal -.-> n_src_js_native_internal_h__js_host_slot
    n_src_js_native_c__jn_seal -.-> n_src_js_sandbox_c__js_context_raw
```

## Functions

<a id="jn_class_id"></a>

### `jn_class_id`

`function` | [src/js_native.c:16](../../src/js_native.c#L16)

```c
JSClassID jn_class_id(JSRuntime *rt, JSClassID *id)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rt` | `JSRuntime *` |  |  |
| `id` | `JSClassID *` |  |  |

**Returns:** `JSClassID`

*Called by:* [`jc_install`](src.js_canvas.c.md#jc_install), [`jck_install`](src.js_cookie.c.md#jck_install), [`jnm_install`](src.js_named.c.md#jnm_install), [`jw_install`](src.js_wasm.c.md#jw_install), [`jgl_install`](src.js_webgl.c.md#jgl_install)

---

<a id="jn_host_eval"></a>

### `jn_host_eval`

`function` | [src/js_native.c:26](../../src/js_native.c#L26)

```c
JSValue jn_host_eval(JSContext *c, const char *src, size_t len, const char *name)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `JSContext *` |  |  |
| `src` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `name` | `char *` |  |  |

**Returns:** `JSValue`

*Called by:* [`jam_install`](src.js_addons.c.md#jam_install), [`jad_install`](src.js_adopt.c.md#jad_install), [`jc_install`](src.js_canvas.c.md#jc_install), [`jcb_install`](src.js_clipboard.c.md#jcb_install), [`jcl_install`](src.js_collection.c.md#jcl_install), [`jck_install`](src.js_cookie.c.md#jck_install), [`jcr_install`](src.js_crypto.c.md#jcr_install), [`jcso_install`](src.js_cssom.c.md#jcso_install), [`jcu_install`](src.js_cssrule.c.md#jcu_install), [`jdce_install`](src.js_custom_elements.c.md#jdce_install), [`jda_install`](src.js_doc_all.c.md#jda_install), [`jdw_install`](src.js_doc_write.c.md#jdw_install) and 34 more

---

<a id="impl"></a>

### `IMPL`

`function` | [src/js_native.c:144](../../src/js_native.c#L144)

```c
* implementations move to IMPL (reached by the receiver's prototype chain), never seen by the page. * A page patching EventTarget.prototype.addEventListener then sees window/document listeners, as in
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `chain` | `reached by the receiver's prototype` |  |  |

**Returns:** `* implementations move to`

---

<a id="jn_seal"></a>

### `jn_seal`

`function` | [src/js_native.c:287](../../src/js_native.c#L287)

```c
int jn_seal(js_context *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

*Calls:* [`jid_finish`](include.js_idl.h.md#jid_finish), [`jn_host_eval`](#jn_host_eval), [`js_host_slot`](src.js_native_internal.h.md#js_host_slot), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_js_dom.c.md#llvmfuzzertestoneinput), [`child_load`](src.tab_child.c.md#child_load), [`run_js`](src.tab_child.c.md#run_js), [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

## Macros

<a id="jn_supports_max"></a>

### `JN_SUPPORTS_MAX`

`macro` | [src/js_native.c:14](../../src/js_native.c#L14)

```c
#define JN_SUPPORTS_MAX
```

Longest `property: value` CSS.supports() answers for; anything longer is unsupported.

---
