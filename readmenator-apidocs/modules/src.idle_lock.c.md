# `src/idle_lock.c`

> Source: [src/idle_lock.c:1](../../src/idle_lock.c#L1) | language `c` | coverage 75.0% | [API index](../index.md)

idle_lock -- see include/idle_lock.h.

## Contents

- **Functions:** [`ilk_minutes`](#ilk_minutes), [`ilk_wait_ms`](#ilk_wait_ms)
- **Macros:** [`MS_PER_MIN`](#ms_per_min)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_idle_lock_c__ilk_wait_ms(["ilk_wait_ms"])
    n_src_idle_lock_c__ilk_minutes(["ilk_minutes"])
    n_src_idle_lock_c__ilk_wait_ms --> n_src_idle_lock_c__ilk_minutes
```

## Functions

<a id="ilk_minutes"></a>

### `ilk_minutes`

`function` | [src/idle_lock.c:8](../../src/idle_lock.c#L8)

```c
int ilk_minutes(long asked)
```

The delays the settings offer, in minutes; 0 = never.

Any other value reads as the default.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `asked` | `long` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ilk_minutes`](#ilk_minutes) (include/idle_lock.h:12).

*Called by:* [`ilk_wait_ms`](#ilk_wait_ms)

---

<a id="ilk_wait_ms"></a>

### `ilk_wait_ms`

`function` | [src/idle_lock.c:15](../../src/idle_lock.c#L15)

```c
int ilk_wait_ms(uint64_t now, uint64_t used, int minutes)
```

Milliseconds until the window locks: 0 = now, -1 = never. used: when the user last did something.

A clock that went back counts as just used.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `now` | `uint64_t` |  |  |
| `used` | `uint64_t` |  |  |
| `minutes` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ilk_wait_ms`](#ilk_wait_ms) (include/idle_lock.h:16).

*Calls:* [`ilk_minutes`](#ilk_minutes)

---

## Macros

<a id="ms_per_min"></a>

### `MS_PER_MIN`

`macro` | [src/idle_lock.c:6](../../src/idle_lock.c#L6)

```c
#define MS_PER_MIN
```

---
