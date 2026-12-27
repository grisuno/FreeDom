# `include/idle_lock.h`

> Source: [include/idle_lock.h:1](../../include/idle_lock.h#L1) | language `h` | coverage 75.0% | [API index](../index.md)

idle_lock (ilk_) -- when an unused window locks itself (spec/profile.md 7).

Pure.

## Contents

- **Functions:** [`ilk_minutes`](#ilk_minutes), [`ilk_wait_ms`](#ilk_wait_ms)
- **Macros:** [`ILK_DEFAULT_MIN`](#ilk_default_min)

## Functions

<a id="ilk_minutes"></a>

### `ilk_minutes`

`function` | [include/idle_lock.h:12](../../include/idle_lock.h#L12)

```c
int ilk_minutes(long asked);
```

The delays the settings offer, in minutes; 0 = never.

Any other value reads as the default.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `asked` | `long` |  |  |

**Returns:** `int`

---

<a id="ilk_wait_ms"></a>

### `ilk_wait_ms`

`function` | [include/idle_lock.h:16](../../include/idle_lock.h#L16)

```c
int ilk_wait_ms(uint64_t now, uint64_t used, int minutes);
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

*Called by:* [`lock_step`](gui.bui_unlock.c.md#lock_step), [`lock_used`](gui.bui_unlock.c.md#lock_used)

---

## Macros

<a id="ilk_default_min"></a>

### `ILK_DEFAULT_MIN`

`macro` | [include/idle_lock.h:9](../../include/idle_lock.h#L9)

```c
#define ILK_DEFAULT_MIN
```

---
