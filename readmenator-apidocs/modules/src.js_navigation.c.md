# `src/js_navigation.c`

> Source: [src/js_navigation.c:1](../../src/js_navigation.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

L is js_location's side: list(), at(), href(), target(url), hop(kind,state,url), nav(url,replace), go(delta), ahead() (the deltas asked for and not yet applied) and bind(N), which makes it ask N before it moves and tell it after.

## Contents

- **Classes:** [`NavigationDestination`](#navigationdestination), [`NavigationTransition`](#navigationtransition), [`NavigationPrecommitController`](#navigationprecommitcontroller), [`NavigationActivation`](#navigationactivation)
- **Functions:** [`jnv_install`](#jnv_install)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class NavigationDestination
    class NavigationTransition
    class NavigationPrecommitController
    class NavigationActivation
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_navigation_c__jnv_install(["jnv_install"])
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_navigation_c__jnv_install -.-> n_src_js_native_c__jn_host_eval
    n_src_js_navigation_c__jnv_install -.-> n_src_js_sandbox_c__js_context_raw
```

## Classes

<a id="navigationdestination"></a>

### `NavigationDestination`

`class` | [src/js_navigation.c:39](../../src/js_navigation.c#L39)

```c
" class NavigationDestination { constructor(){ guard(); } getState(){ var s=EP.get(this).state; return s===undefined?undefined:clone(s); } }\n"
```

---

<a id="navigationtransition"></a>

### `NavigationTransition`

`class` | [src/js_navigation.c:41](../../src/js_navigation.c#L41)

```c
" class NavigationTransition { constructor(){ guard(); } }\n"
```

---

<a id="navigationprecommitcontroller"></a>

### `NavigationPrecommitController`

`class` | [src/js_navigation.c:78](../../src/js_navigation.c#L78)

```c
" class NavigationPrecommitController { constructor(){ guard(); }\n"
```

precommitHandler: the address moves when they are done, or never.

---

<a id="navigationactivation"></a>

### `NavigationActivation`

`class` | [src/js_navigation.c:108](../../src/js_navigation.c#L108)

```c
" class NavigationActivation { constructor(){ guard(); } }\n"
```

---

## Functions

<a id="jnv_install"></a>

### `jnv_install`

`function` | [src/js_navigation.c:147](../../src/js_navigation.c#L147)

```c
int jnv_install(js_context *js)
```

After jd_set_location and the event interfaces, before the page's scripts.

0, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `js` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jnv_install`](#jnv_install) (include/js_navigation.h:16).

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---
