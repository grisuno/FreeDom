# `src/host_conf.c`

> Source: [src/host_conf.c:1](../../src/host_conf.c#L1) | language `c` | coverage 41.7% | [API index](../index.md)

## Contents

- **Functions:** [`hcf_shipped_dir`](#hcf_shipped_dir), [`hcf_search_dirs`](#hcf_search_dirs), [`hcf_search_dirs_from_env`](#hcf_search_dirs_from_env), [`hcf_load_filter`](#hcf_load_filter), [`hcf_load_allowlist`](#hcf_load_allowlist)
- **Macros:** [`_DEFAULT_SOURCE`](#_default_source), [`HCF_USER_SUBDIR`](#hcf_user_subdir), [`HCF_BIN_DIR`](#hcf_bin_dir), [`HCF_DATA_SUBDIR`](#hcf_data_subdir), [`HCF_REPO_SUBDIR`](#hcf_repo_subdir), [`HCF_SELF_EXE`](#hcf_self_exe)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_host_conf_c__hcf_search_dirs(["hcf_search_dirs"])
    n_src_host_conf_c__hcf_shipped_dir(["hcf_shipped_dir"])
    n_src_host_conf_c__hcf_search_dirs_from_env(["hcf_search_dirs_from_env"])
    n_src_host_conf_c__HCF_SELF_EXE(["HCF_SELF_EXE"])
    n_gui_bui_tabs_c__strcmp["bui_tabs.strcmp"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_host_conf_c__hcf_search_dirs --> n_src_host_conf_c__hcf_shipped_dir
    n_src_host_conf_c__hcf_search_dirs_from_env --> n_src_host_conf_c__hcf_search_dirs
    n_src_host_conf_c__HCF_SELF_EXE -.-> n_gui_bui_tabs_c__strcmp
    n_src_host_conf_c__HCF_SELF_EXE -.-> n_src_wamr_glue_c__memcpy
    n_src_host_conf_c__hcf_shipped_dir -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="hcf_shipped_dir"></a>

### `hcf_shipped_dir`

`function` | [src/host_conf.c:25](../../src/host_conf.c#L25)

```c
int hcf_shipped_dir(const char *exe, char *out, size_t cap)
```

Pure.

The directory of the lists shipped with the executable at the absolute path exe: PREFIX/bin/NAME gives PREFIX/share/freedom (make install), any other ROOT/DIR/NAME (a build tree) gives ROOT/config. Returns 0, or -1 (out untouched) when exe is NULL, not absolute, has no parent directory, or the result does not fit cap.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `exe` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`hcf_shipped_dir`](#hcf_shipped_dir) (include/host_conf.h:29).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`hcf_search_dirs`](#hcf_search_dirs)

---

<a id="hcf_search_dirs"></a>

### `hcf_search_dirs`

`function` | [src/host_conf.c:41](../../src/host_conf.c#L41)

```c
void hcf_search_dirs(const char *env, const char *home, const char *exe, hcf_dirs *out)
```

Pure.

Fills out with, in order: env (when non-empty), home + "/.config/freedom" (when home is non-empty), and hcf_shipped_dir(exe). The working directory is never a source: it must not decide which sites are trusted. A directory already present is not added twice. out == NULL is a no-op.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `env` | `char *` |  |  |
| `home` | `char *` |  |  |
| `exe` | `char *` |  |  |
| `out` | `hcf_dirs *` |  |  |

> **Inherited:** Documentation from [`hcf_search_dirs`](#hcf_search_dirs) (include/host_conf.h:35).

*Calls:* [`hcf_shipped_dir`](#hcf_shipped_dir)

*Called by:* [`hcf_search_dirs_from_env`](#hcf_search_dirs_from_env)

---

<a id="hcf_search_dirs_from_env"></a>

### `hcf_search_dirs_from_env`

`function` | [src/host_conf.c:54](../../src/host_conf.c#L54)

```c
void hcf_search_dirs_from_env(hcf_dirs *out)
```

hcf_search_dirs over $FREEDOM_HOSTS_DIR, $HOME and /proc/self/exe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `hcf_dirs *` |  |  |

> **Inherited:** Documentation from [`hcf_search_dirs_from_env`](#hcf_search_dirs_from_env) (include/host_conf.h:38).

*Calls:* [`hcf_search_dirs`](#hcf_search_dirs)

---

<a id="hcf_load_filter"></a>

### `hcf_load_filter`

`function` | [src/host_conf.c:91](../../src/host_conf.c#L91)

```c
hb_set *hcf_load_filter(const hcf_dirs *dirs)
```

block.conf (BLOCK) + allow.conf (ALLOW) from every directory, cumulative.

Missing or unreadable files fail open. NULL only on OOM or dirs == NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dirs` | `hcf_dirs *` |  |  |

**Returns:** `hb_set *`

> **Inherited:** Documentation from [`hcf_load_filter`](#hcf_load_filter) (include/host_conf.h:42).

---

<a id="hcf_load_allowlist"></a>

### `hcf_load_allowlist`

`function` | [src/host_conf.c:102](../../src/host_conf.c#L102)

```c
hb_set *hcf_load_allowlist(const hcf_dirs *dirs, const char *fname)
```

One file (js.conf, allow.conf, ...) from every directory as an ALLOW list.

NULL only on OOM or a NULL argument.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dirs` | `hcf_dirs *` |  |  |
| `fname` | `char *` |  |  |

**Returns:** `hb_set *`

> **Inherited:** Documentation from [`hcf_load_allowlist`](#hcf_load_allowlist) (include/host_conf.h:46).

---

## Macros

<a id="_default_source"></a>

### `_DEFAULT_SOURCE`

`macro` | [src/host_conf.c:1](../../src/host_conf.c#L1)

```c
#define _DEFAULT_SOURCE
```

---

<a id="hcf_user_subdir"></a>

### `HCF_USER_SUBDIR`

`macro` | [src/host_conf.c:9](../../src/host_conf.c#L9)

```c
#define HCF_USER_SUBDIR
```

---

<a id="hcf_bin_dir"></a>

### `HCF_BIN_DIR`

`macro` | [src/host_conf.c:10](../../src/host_conf.c#L10)

```c
#define HCF_BIN_DIR
```

---

<a id="hcf_data_subdir"></a>

### `HCF_DATA_SUBDIR`

`macro` | [src/host_conf.c:11](../../src/host_conf.c#L11)

```c
#define HCF_DATA_SUBDIR
```

---

<a id="hcf_repo_subdir"></a>

### `HCF_REPO_SUBDIR`

`macro` | [src/host_conf.c:12](../../src/host_conf.c#L12)

```c
#define HCF_REPO_SUBDIR
```

---

<a id="hcf_self_exe"></a>

### `HCF_SELF_EXE`

`macro` | [src/host_conf.c:13](../../src/host_conf.c#L13)

```c
#define HCF_SELF_EXE
```

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
