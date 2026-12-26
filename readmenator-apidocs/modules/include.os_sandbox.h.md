# `include/os_sandbox.h`

> Source: [include/os_sandbox.h:1](../../include/os_sandbox.h#L1) | language `h` | coverage 52.9% | [API index](../index.md)

## Contents

- **Structs:** [`os_fs_rule`](#os_fs_rule)
- **Enums:** [`os_status`](#os_status), [`os_violation`](#os_violation), [`os_fs_access`](#os_fs_access)
- **Functions:** [`flags`](#flags), [`os_policy_size`](#os_policy_size), [`os_prot_allowed`](#os_prot_allowed), [`denied`](#denied), [`os_decoder_soft_denies`](#os_decoder_soft_denies), [`os_helper_denies`](#os_helper_denies), [`namespace`](#namespace), [`os_namespace_flags`](#os_namespace_flags), [`os_landlock_abi`](#os_landlock_abi), [`rights`](#rights), [`os_cmdline_is_helper`](#os_cmdline_is_helper), [`os_is_helper_image`](#os_is_helper_image)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class os_status
    <<enum>> os_status
    class os_violation
    <<enum>> os_violation
    class os_fs_access
    <<enum>> os_fs_access
    class os_fs_rule
    <<struct>> os_fs_rule
```

## Structs

<a id="os_fs_rule"></a>

### `os_fs_rule`

`struct` | [include/os_sandbox.h:131](../../include/os_sandbox.h#L131)

```c
typedef struct os_fs_rule
```

---

## Enums

<a id="os_status"></a>

### `os_status`

`enum` | [include/os_sandbox.h:21](../../include/os_sandbox.h#L21)

```c
typedef enum os_status
```

---

<a id="os_violation"></a>

### `os_violation`

`enum` | [include/os_sandbox.h:31](../../include/os_sandbox.h#L31)

```c
typedef enum os_violation
```

Action taken when a denied syscall is attempted.

---

<a id="os_fs_access"></a>

### `os_fs_access`

`enum` | [include/os_sandbox.h:125](../../include/os_sandbox.h#L125)

```c
typedef enum os_fs_access
```

What a Landlock rule permits at/below a path.

---

## Functions

<a id="flags"></a>

### `flags`

`function` | [include/os_sandbox.h:40](../../include/os_sandbox.h#L40)

```c
* permission also depends on the protection flags (see os_prot_allowed / W^X). */ int os_policy_allows(long syscall_nr);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `X` | `see os_prot_allowed / W^` |  |  |

**Returns:** `* permission also depends on the protection`

---

<a id="os_policy_size"></a>

### `os_policy_size`

`function` | [include/os_sandbox.h:44](../../include/os_sandbox.h#L44)

```c
size_t os_policy_size(void);
```

Number of syscalls on the allowlist.

**Returns:** `size_t`

---

<a id="os_prot_allowed"></a>

### `os_prot_allowed`

`function` | [include/os_sandbox.h:53](../../include/os_sandbox.h#L53)

```c
int os_prot_allowed(long syscall_nr, unsigned long prot);
```

Pure mirror of the BPF program's EFFECTIVE decision for memory syscalls (W^X).

Nonzero iff a call to syscall_nr with the given memory-protection flags would be permitted. For non-memory syscalls this is just os_policy_allows(syscall_nr); for mmap/mprotect it is additionally false when prot requests PROT_EXEC, because the worker is an interpreter over already-mapped code and never needs to create or flip executable pages. Denying PROT_EXEC removes the last step of native code injection even after a control-flow hijack. No side effects.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `syscall_nr` | `long` |  |  |
| `prot` | `unsigned long` |  |  |

**Returns:** `int`

---

<a id="denied"></a>

### `denied`

`function` | [include/os_sandbox.h:60](../../include/os_sandbox.h#L60)

```c
* request PROT_EXEC are denied (see os_prot_allowed). * Returns OS_ERR_UNSUPPORTED on platforms without seccomp-bpf x86_64. */ os_status os_harden(os_violation action);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `os_prot_allowed` | `see` |  |  |

**Returns:** `* request PROT_EXEC are`

---

<a id="os_decoder_soft_denies"></a>

### `os_decoder_soft_denies`

`function` | [include/os_sandbox.h:69](../../include/os_sandbox.h#L69)

```c
int os_decoder_soft_denies(long syscall_nr);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `syscall_nr` | `long` |  |  |

**Returns:** `int`

---

<a id="os_helper_denies"></a>

### `os_helper_denies`

`function` | [include/os_sandbox.h:92](../../include/os_sandbox.h#L92)

```c
int os_helper_denies(long syscall_nr);
```

--- Helper processes that load a vendor library (the GPU driver; spec/os_sandbox.md). ---
A denylist, not an allowlist: a proprietary driver's syscall set is unknowable. exec and
connect fail with EACCES (the NVIDIA driver tries nvidia-modprobe and the system D-Bus, and
carries on without them). Kills the process on ptrace, cross-process memory, bind/listen/accept, mount and
namespace changes, credential changes, keyrings, bpf, perf, userfaultfd, io_uring, module and
kexec loading; socket(2) only for AF_UNIX (EACCES otherwise). Sets no_new_privs.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `syscall_nr` | `long` |  |  |

**Returns:** `int`

---

<a id="namespace"></a>

### `namespace`

`function` | [include/os_sandbox.h:98](../../include/os_sandbox.h#L98)

```c
* namespace (the unprivileged enabler), network (the worker never needs the * network -- the parent fetches and passes bytes -- so it gets an empty stack), * IPC and UTS namespaces. Pure: returns the
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `enabler` | `the unprivileged` |  |  |

**Returns:** `*`

---

<a id="os_namespace_flags"></a>

### `os_namespace_flags`

`function` | [include/os_sandbox.h:104](../../include/os_sandbox.h#L104)

```c
int os_namespace_flags(void);
```

The set of CLONE_* namespace flags the worker isolates into: a new user namespace (the unprivileged enabler), network (the worker never needs the network -- the parent fetches and passes bytes -- so it gets an empty stack), IPC and UTS namespaces.

Pure: returns the same constant the enforcer requests, the directly testable mirror of what os_isolate_namespaces applies. 0 on platforms without these namespaces. Mount and PID namespaces are out of scope (they need extra plumbing); see spec/os_sandbox.md.

**Returns:** `int`

---

<a id="os_landlock_abi"></a>

### `os_landlock_abi`

`function` | [include/os_sandbox.h:137](../../include/os_sandbox.h#L137)

```c
int os_landlock_abi(void);
```

Kernel Landlock ABI version (>=1), 0 if unsupported, <0 on query error.

**Returns:** `int`

---

<a id="rights"></a>

### `rights`

`function` | [include/os_sandbox.h:142](../../include/os_sandbox.h#L142)

```c
* rights (read/write/execute/truncate/ioctl on a device). Irreversible. Must be called BEFORE os_harden * (it uses Landlock syscalls and, with rules, open(O_PATH), which seccomp would * block). Fail-c
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `device` | `read/write/execute/truncate/ioctl on a` |  |  |

**Returns:** `*`

---

<a id="os_cmdline_is_helper"></a>

### `os_cmdline_is_helper`

`function` | [include/os_sandbox.h:152](../../include/os_sandbox.h#L152)

```c
int os_cmdline_is_helper(const char *cmdline, size_t n);
```

Pure: whether a /proc/<pid>/cmdline image (NUL-separated arguments) was started in a helper role.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cmdline` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`_GNU_SOURCE`](src.os_sandbox.c.md#_gnu_source), [`os_is_helper_image`](src.os_sandbox.c.md#os_is_helper_image)

---

<a id="os_is_helper_image"></a>

### `os_is_helper_image`

`function` | [include/os_sandbox.h:156](../../include/os_sandbox.h#L156)

```c
int os_is_helper_image(void);
```

Whether THIS process was.

Every spawn site asks and refuses: a helper never has helpers. An unreadable command line answers 1 (fail closed).

**Returns:** `int`

*Called by:* [`media_decoder_spawn`](src.media_decoder.c.md#media_decoder_spawn)

---
