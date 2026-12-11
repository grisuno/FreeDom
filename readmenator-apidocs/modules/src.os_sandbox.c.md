# `src/os_sandbox.c`

> Source: [src/os_sandbox.c:1](../../src/os_sandbox.c#L1) | language `c` | coverage 30.2% | [API index](../index.md)

## Contents

- **Functions:** [`os_decoder_soft_denies`](#os_decoder_soft_denies), [`os_policy_allows`](#os_policy_allows), [`os_policy_size`](#os_policy_size), [`os_prot_allowed`](#os_prot_allowed), [`os_no_dump`](#os_no_dump), [`os_cap_memory`](#os_cap_memory), [`excluded`](#excluded), [`os_isolate_namespaces`](#os_isolate_namespaces), [`os_policy_allows`](#os_policy_allows), [`os_policy_size`](#os_policy_size), [`os_prot_allowed`](#os_prot_allowed), [`os_no_dump`](#os_no_dump), [`os_cap_memory`](#os_cap_memory), [`os_harden`](#os_harden), [`os_harden_decoder`](#os_harden_decoder), [`os_namespace_flags`](#os_namespace_flags), [`os_isolate_namespaces`](#os_isolate_namespaces), [`os_helper_denies`](#os_helper_denies), [`os_helper_harden`](#os_helper_harden), [`number`](#number), [`headroom`](#headroom), [`os_harden`](#os_harden), [`os_harden_decoder`](#os_harden_decoder), [`os_helper_denies`](#os_helper_denies), [`os_helper_harden`](#os_helper_harden), [`os_helper_denies`](#os_helper_denies), [`os_helper_harden`](#os_helper_harden), [`os_harden_decoder`](#os_harden_decoder), [`os_landlock_abi`](#os_landlock_abi), [`os_landlock_restrict`](#os_landlock_restrict), [`fields`](#fields), [`os_landlock_abi`](#os_landlock_abi), [`os_landlock_restrict`](#os_landlock_restrict)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`OS_ALLOWED_N`](#os_allowed_n), [`OS_SOFT_OPEN_N`](#os_soft_open_n), [`__has_feature`](#__has_feature), [`OS_UNDER_ASAN`](#os_under_asan), [`OS_SECCOMP_ARCH`](#os_seccomp_arch), [`OS_SECCOMP_ARCH`](#os_seccomp_arch), [`OS_HELPER_DENIED_N`](#os_helper_denied_n), [`LL_FS_BASE`](#ll_fs_base)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_os_sandbox_c__os_prot_allowed(["os_prot_allowed"])
    n_src_os_sandbox_c__os_policy_allows(["os_policy_allows"])
    n_src_os_sandbox_c__excluded(["excluded"])
    n_src_os_sandbox_c__os_namespace_flags(["os_namespace_flags"])
    n_src_os_sandbox_c__os_isolate_namespaces(["os_isolate_namespaces"])
    n_src_os_sandbox_c__os_policy_allows_146(["os_policy_allows"])
    n_src_os_sandbox_c__os_policy_size_147(["os_policy_size"])
    n_src_os_sandbox_c__os_policy_size(["os_policy_size"])
    n_src_os_sandbox_c__os_prot_allowed_148(["os_prot_allowed"])
    n_src_os_sandbox_c__os_no_dump_151(["os_no_dump"])
    n_src_os_sandbox_c__os_no_dump(["os_no_dump"])
    n_src_os_sandbox_c__os_cap_memory_152(["os_cap_memory"])
    n_src_os_sandbox_c__os_cap_memory(["os_cap_memory"])
    n_src_os_sandbox_c__os_isolate_namespaces_158(["os_isolate_namespaces"])
    n_src_os_sandbox_c__os_harden_269(["os_harden"])
    n_src_os_sandbox_c__os_harden(["os_harden"])
    n_src_os_sandbox_c__os_harden_decoder_271(["os_harden_decoder"])
    n_src_os_sandbox_c__os_harden_decoder(["os_harden_decoder"])
    n_src_os_sandbox_c__os_helper_denies_291(["os_helper_denies"])
    n_src_os_sandbox_c__os_helper_denies(["os_helper_denies"])
    n_src_os_sandbox_c__os_helper_harden_297(["os_helper_harden"])
    n_src_os_sandbox_c__os_helper_harden(["os_helper_harden"])
    n_src_os_sandbox_c__os_helper_denies_329(["os_helper_denies"])
    n_src_os_sandbox_c__os_helper_harden_330(["os_helper_harden"])
    n_src_os_sandbox_c__os_harden_decoder_336(["os_harden_decoder"])
    n_src_os_sandbox_c__os_landlock_restrict(["os_landlock_restrict"])
    n_src_os_sandbox_c__os_landlock_abi(["os_landlock_abi"])
    n_src_os_sandbox_c__os_landlock_abi_460(["os_landlock_abi"])
    n_src_os_sandbox_c__os_landlock_restrict_461(["os_landlock_restrict"])
    n_include_chrome_layout_h__close["chrome_layout.close"]
    n_src_text_shape_c__file["text_shape.file"]
    n_src_os_sandbox_c__os_prot_allowed --> n_src_os_sandbox_c__os_policy_allows
    n_src_os_sandbox_c__excluded --> n_src_os_sandbox_c__os_namespace_flags
    n_src_os_sandbox_c__os_isolate_namespaces --> n_src_os_sandbox_c__os_namespace_flags
    n_src_os_sandbox_c__os_policy_allows_146 --> n_src_os_sandbox_c__os_policy_allows
    n_src_os_sandbox_c__os_policy_size_147 --> n_src_os_sandbox_c__os_policy_size
    n_src_os_sandbox_c__os_prot_allowed_148 --> n_src_os_sandbox_c__os_prot_allowed
    n_src_os_sandbox_c__os_no_dump_151 --> n_src_os_sandbox_c__os_no_dump
    n_src_os_sandbox_c__os_cap_memory_152 --> n_src_os_sandbox_c__os_cap_memory
    n_src_os_sandbox_c__os_isolate_namespaces_158 --> n_src_os_sandbox_c__os_isolate_namespaces
    n_src_os_sandbox_c__os_harden_269 --> n_src_os_sandbox_c__os_harden
    n_src_os_sandbox_c__os_harden_decoder_271 --> n_src_os_sandbox_c__os_harden_decoder
    n_src_os_sandbox_c__os_helper_denies_291 --> n_src_os_sandbox_c__os_helper_denies
    n_src_os_sandbox_c__os_helper_harden_297 --> n_src_os_sandbox_c__os_helper_harden
    n_src_os_sandbox_c__os_helper_denies_329 --> n_src_os_sandbox_c__os_helper_denies
    n_src_os_sandbox_c__os_helper_harden_330 --> n_src_os_sandbox_c__os_helper_harden
    n_src_os_sandbox_c__os_harden_decoder_336 --> n_src_os_sandbox_c__os_harden_decoder
    n_src_os_sandbox_c__os_landlock_restrict --> n_src_os_sandbox_c__os_landlock_abi
    n_src_os_sandbox_c__os_landlock_abi_460 --> n_src_os_sandbox_c__os_landlock_abi
    n_src_os_sandbox_c__os_landlock_restrict_461 --> n_src_os_sandbox_c__os_landlock_restrict
    n_src_os_sandbox_c__os_landlock_restrict -.-> n_include_chrome_layout_h__close
    n_src_os_sandbox_c__os_landlock_restrict -.-> n_src_text_shape_c__file
```

## Functions

<a id="os_decoder_soft_denies"></a>

### `os_decoder_soft_denies`

`function` | [src/os_sandbox.c:63](../../src/os_sandbox.c#L63)

```c
int os_decoder_soft_denies(long syscall_nr)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `syscall_nr` | `long` |  |  |

**Returns:** `int`

---

<a id="os_policy_allows"></a>

### `os_policy_allows`

`function` | [src/os_sandbox.c:69](../../src/os_sandbox.c#L69)

```c
int os_policy_allows(long syscall_nr)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `syscall_nr` | `long` |  |  |

**Returns:** `int`

*Called by:* [`os_policy_allows`](#os_policy_allows), [`os_prot_allowed`](#os_prot_allowed)

---

<a id="os_policy_size"></a>

### `os_policy_size`

`function` | [src/os_sandbox.c:76](../../src/os_sandbox.c#L76)

```c
size_t os_policy_size(void)
```

Number of syscalls on the allowlist.

**Returns:** `size_t`

> **Inherited:** Documentation from [`os_policy_size`](#os_policy_size) (include/os_sandbox.h:44).

*Called by:* [`os_policy_size`](#os_policy_size)

---

<a id="os_prot_allowed"></a>

### `os_prot_allowed`

`function` | [src/os_sandbox.c:82](../../src/os_sandbox.c#L82)

```c
int os_prot_allowed(long syscall_nr, unsigned long prot)
```

W^X mirror: mmap/mprotect keep their membership but lose any request that asks for executable memory.

The single source of truth the BPF prot-check replicates.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `syscall_nr` | `long` |  |  |
| `prot` | `unsigned long` |  |  |

**Returns:** `int`

*Calls:* [`os_policy_allows`](#os_policy_allows)

*Called by:* [`os_prot_allowed`](#os_prot_allowed)

---

<a id="os_no_dump"></a>

### `os_no_dump`

`function` | [src/os_sandbox.c:92](../../src/os_sandbox.c#L92)

```c
os_status os_no_dump(void)
```

Anti-dump defense in depth: undumpable + no core file, so neither a crash nor a foreign ptrace can exfiltrate worker secrets.

Best-effort; call before os_harden (prctl is not on the seccomp allowlist).

**Returns:** `os_status`

*Called by:* [`os_no_dump`](#os_no_dump), [`tab_worker_run`](src.tab_child_ev.c.md#tab_worker_run)

---

<a id="os_cap_memory"></a>

### `os_cap_memory`

`function` | [src/os_sandbox.c:110](../../src/os_sandbox.c#L110)

```c
os_status os_cap_memory(size_t bytes)
```

RLIMIT_DATA (Linux >= 4.7: brk + private writable mappings) at bytes, never raised.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bytes` | `size_t` |  |  |

**Returns:** `os_status`

*Called by:* [`os_cap_memory`](#os_cap_memory), [`tab_worker_run`](src.tab_child_ev.c.md#tab_worker_run)

---

<a id="excluded"></a>

### `excluded`

`function` | [src/os_sandbox.c:129](../../src/os_sandbox.c#L129)

```c
* intentionally excluded (they need /proc remounting and a post-unshare fork). */ int os_namespac...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fork` | `they need /proc remounting and a post-unshare` |  |  |

**Returns:** `* intentionally`

*Calls:* [`os_namespace_flags`](#os_namespace_flags)

---

<a id="os_isolate_namespaces"></a>

### `os_isolate_namespaces`

`function` | [src/os_sandbox.c:134](../../src/os_sandbox.c#L134)

```c
os_status os_isolate_namespaces(void)
```

**Returns:** `os_status`

*Calls:* [`os_namespace_flags`](#os_namespace_flags)

*Called by:* [`os_isolate_namespaces`](#os_isolate_namespaces), [`tab_worker_run`](src.tab_child_ev.c.md#tab_worker_run)

---

<a id="os_policy_allows"></a>

### `os_policy_allows`

`function` | [src/os_sandbox.c:146](../../src/os_sandbox.c#L146)

```c
int os_policy_allows(long syscall_nr)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `syscall_nr` | `long` |  |  |

**Returns:** `int`

*Calls:* [`os_policy_allows`](#os_policy_allows)

---

<a id="os_policy_size"></a>

### `os_policy_size`

`function` | [src/os_sandbox.c:147](../../src/os_sandbox.c#L147)

```c
size_t os_policy_size(void)
```

Number of syscalls on the allowlist.

**Returns:** `size_t`

> **Inherited:** Documentation from [`os_policy_size`](#os_policy_size) (include/os_sandbox.h:44).

*Calls:* [`os_policy_size`](#os_policy_size)

---

<a id="os_prot_allowed"></a>

### `os_prot_allowed`

`function` | [src/os_sandbox.c:148](../../src/os_sandbox.c#L148)

```c
int os_prot_allowed(long syscall_nr, unsigned long prot)
```

Pure mirror of the BPF program's EFFECTIVE decision for memory syscalls (W^X).

Nonzero iff a call to syscall_nr with the given memory-protection flags would be permitted. For non-memory syscalls this is just os_policy_allows(syscall_nr); for mmap/mprotect it is additionally false when prot requests PROT_EXEC, because the worker is an interpreter over already-mapped code and never needs to create or flip executable pages. Denying PROT_EXEC removes the last step of native code injection even after a control-flow hijack. No side effects.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `syscall_nr` | `long` |  |  |
| `prot` | `unsigned long` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`os_prot_allowed`](#os_prot_allowed) (include/os_sandbox.h:53).

*Calls:* [`os_prot_allowed`](#os_prot_allowed)

---

<a id="os_no_dump"></a>

### `os_no_dump`

`function` | [src/os_sandbox.c:151](../../src/os_sandbox.c#L151)

```c
os_status os_no_dump(void)
```

**Returns:** `os_status`

*Calls:* [`os_no_dump`](#os_no_dump)

---

<a id="os_cap_memory"></a>

### `os_cap_memory`

`function` | [src/os_sandbox.c:152](../../src/os_sandbox.c#L152)

```c
os_status os_cap_memory(size_t bytes)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bytes` | `size_t` |  |  |

**Returns:** `os_status`

*Calls:* [`os_cap_memory`](#os_cap_memory)

---

<a id="os_harden"></a>

### `os_harden`

`function` | [src/os_sandbox.c:154](../../src/os_sandbox.c#L154)

```c
os_status os_harden(os_violation action)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `action` | `os_violation` |  |  |

**Returns:** `os_status`

*Called by:* [`os_harden`](#os_harden), [`tab_worker_run`](src.tab_child_ev.c.md#tab_worker_run)

---

<a id="os_harden_decoder"></a>

### `os_harden_decoder`

`function` | [src/os_sandbox.c:155](../../src/os_sandbox.c#L155)

```c
os_status os_harden_decoder(void)
```

**Returns:** `os_status`

*Called by:* [`os_harden_decoder`](#os_harden_decoder), [`os_harden_decoder`](#os_harden_decoder)

---

<a id="os_namespace_flags"></a>

### `os_namespace_flags`

`function` | [src/os_sandbox.c:157](../../src/os_sandbox.c#L157)

```c
int os_namespace_flags(void)
```

The set of CLONE_* namespace flags the worker isolates into: a new user namespace (the unprivileged enabler), network (the worker never needs the network -- the parent fetches and passes bytes -- so it gets an empty stack), IPC and UTS namespaces.

Pure: returns the same constant the enforcer requests, the directly testable mirror of what os_isolate_namespaces applies. 0 on platforms without these namespaces. Mount and PID namespaces are out of scope (they need extra plumbing); see spec/os_sandbox.md.

**Returns:** `int`

> **Inherited:** Documentation from [`os_namespace_flags`](#os_namespace_flags) (include/os_sandbox.h:104).

*Called by:* [`excluded`](#excluded), [`os_isolate_namespaces`](#os_isolate_namespaces)

---

<a id="os_isolate_namespaces"></a>

### `os_isolate_namespaces`

`function` | [src/os_sandbox.c:158](../../src/os_sandbox.c#L158)

```c
os_status os_isolate_namespaces(void)
```

**Returns:** `os_status`

*Calls:* [`os_isolate_namespaces`](#os_isolate_namespaces)

---

<a id="os_helper_denies"></a>

### `os_helper_denies`

`function` | [src/os_sandbox.c:159](../../src/os_sandbox.c#L159)

```c
int os_helper_denies(long syscall_nr)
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

> **Inherited:** Documentation from [`os_helper_denies`](#os_helper_denies) (include/os_sandbox.h:92).

*Called by:* [`os_helper_denies`](#os_helper_denies), [`os_helper_denies`](#os_helper_denies)

---

<a id="os_helper_harden"></a>

### `os_helper_harden`

`function` | [src/os_sandbox.c:160](../../src/os_sandbox.c#L160)

```c
os_status os_helper_harden(void)
```

**Returns:** `os_status`

*Called by:* [`os_helper_harden`](#os_helper_harden), [`os_helper_harden`](#os_helper_harden)

---

<a id="number"></a>

### `number`

`function` | [src/os_sandbox.c:201](../../src/os_sandbox.c#L201)

```c
* number (x32/i386 on x86_64, AArch32 on aarch64). */ prog[n++] = (struct sock_filter)BPF_STMT(BPF_LD | BPF_W | BPF_ABS, offsetof(struct seccomp_data, arch));
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x86_64` | `x32/i386 on` |  |  |
| `aarch64` | `AArch32 on` |  |  |

**Returns:** `*`

---

<a id="headroom"></a>

### `headroom`

`function` | [src/os_sandbox.c:256](../../src/os_sandbox.c#L256)

```c
* wide headroom (room for ~125 allowed syscalls). */ prog[at_mmap].jt = (unsigned char)(prot_check - (at_mmap + 1));
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `syscalls` | `room for ~125 allowed` |  |  |

**Returns:** `* wide`

---

<a id="os_harden"></a>

### `os_harden`

`function` | [src/os_sandbox.c:269](../../src/os_sandbox.c#L269)

```c
os_status os_harden(os_violation action)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `action` | `os_violation` |  |  |

**Returns:** `os_status`

*Calls:* [`os_harden`](#os_harden)

---

<a id="os_harden_decoder"></a>

### `os_harden_decoder`

`function` | [src/os_sandbox.c:271](../../src/os_sandbox.c#L271)

```c
os_status os_harden_decoder(void)
```

**Returns:** `os_status`

*Calls:* [`os_harden_decoder`](#os_harden_decoder)

---

<a id="os_helper_denies"></a>

### `os_helper_denies`

`function` | [src/os_sandbox.c:291](../../src/os_sandbox.c#L291)

```c
int os_helper_denies(long syscall_nr)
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

> **Inherited:** Documentation from [`os_helper_denies`](#os_helper_denies) (include/os_sandbox.h:92).

*Calls:* [`os_helper_denies`](#os_helper_denies)

---

<a id="os_helper_harden"></a>

### `os_helper_harden`

`function` | [src/os_sandbox.c:297](../../src/os_sandbox.c#L297)

```c
os_status os_helper_harden(void)
```

**Returns:** `os_status`

*Calls:* [`os_helper_harden`](#os_helper_harden)

---

<a id="os_helper_denies"></a>

### `os_helper_denies`

`function` | [src/os_sandbox.c:329](../../src/os_sandbox.c#L329)

```c
int os_helper_denies(long syscall_nr)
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

> **Inherited:** Documentation from [`os_helper_denies`](#os_helper_denies) (include/os_sandbox.h:92).

*Calls:* [`os_helper_denies`](#os_helper_denies)

---

<a id="os_helper_harden"></a>

### `os_helper_harden`

`function` | [src/os_sandbox.c:330](../../src/os_sandbox.c#L330)

```c
os_status os_helper_harden(void)
```

**Returns:** `os_status`

*Calls:* [`os_helper_harden`](#os_helper_harden)

---

<a id="os_harden_decoder"></a>

### `os_harden_decoder`

`function` | [src/os_sandbox.c:336](../../src/os_sandbox.c#L336)

```c
os_status os_harden_decoder(void)
```

**Returns:** `os_status`

*Calls:* [`os_harden_decoder`](#os_harden_decoder)

---

<a id="os_landlock_abi"></a>

### `os_landlock_abi`

`function` | [src/os_sandbox.c:411](../../src/os_sandbox.c#L411)

```c
int os_landlock_abi(void)
```

Kernel Landlock ABI version (>=1), 0 if unsupported, <0 on query error.

**Returns:** `int`

> **Inherited:** Documentation from [`os_landlock_abi`](#os_landlock_abi) (include/os_sandbox.h:137).

*Called by:* [`os_landlock_abi`](#os_landlock_abi), [`os_landlock_restrict`](#os_landlock_restrict)

---

<a id="os_landlock_restrict"></a>

### `os_landlock_restrict`

`function` | [src/os_sandbox.c:417](../../src/os_sandbox.c#L417)

```c
os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rules` | `os_fs_rule *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `os_status`

*Calls:* [`close`](include.chrome_layout.h.md#close), [`os_landlock_abi`](#os_landlock_abi), [`file`](src.text_shape.c.md#file)

*Called by:* [`os_landlock_restrict`](#os_landlock_restrict), [`tab_worker_run`](src.tab_child_ev.c.md#tab_worker_run)

---

<a id="fields"></a>

### `fields`

`function` | [src/os_sandbox.c:429](../../src/os_sandbox.c#L429)

```c
* long as the unknown trailing fields (net/scoped) are zero, which they are. */ int rfd = (int)ll_create_ruleset(&attr, sizeof attr, 0);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `scoped` | `net/` |  |  |

**Returns:** `* long as the unknown trailing`

---

<a id="os_landlock_abi"></a>

### `os_landlock_abi`

`function` | [src/os_sandbox.c:460](../../src/os_sandbox.c#L460)

```c
int os_landlock_abi(void)
```

Kernel Landlock ABI version (>=1), 0 if unsupported, <0 on query error.

**Returns:** `int`

> **Inherited:** Documentation from [`os_landlock_abi`](#os_landlock_abi) (include/os_sandbox.h:137).

*Calls:* [`os_landlock_abi`](#os_landlock_abi)

---

<a id="os_landlock_restrict"></a>

### `os_landlock_restrict`

`function` | [src/os_sandbox.c:461](../../src/os_sandbox.c#L461)

```c
os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rules` | `os_fs_rule *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `os_status`

*Calls:* [`os_landlock_restrict`](#os_landlock_restrict)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/os_sandbox.c:13](../../src/os_sandbox.c#L13)

```c
#define _GNU_SOURCE
```

---

<a id="os_allowed_n"></a>

### `OS_ALLOWED_N`

`macro` | [src/os_sandbox.c:51](../../src/os_sandbox.c#L51)

```c
#define OS_ALLOWED_N
```

---

<a id="os_soft_open_n"></a>

### `OS_SOFT_OPEN_N`

`macro` | [src/os_sandbox.c:61](../../src/os_sandbox.c#L61)

```c
#define OS_SOFT_OPEN_N
```

---

<a id="__has_feature"></a>

### `__has_feature`

`macro` | [src/os_sandbox.c:103](../../src/os_sandbox.c#L103)

```c
#define __has_feature(x)
```

---

<a id="os_under_asan"></a>

### `OS_UNDER_ASAN`

`macro` | [src/os_sandbox.c:106](../../src/os_sandbox.c#L106)

```c
#define OS_UNDER_ASAN
```

---

<a id="os_seccomp_arch"></a>

### `OS_SECCOMP_ARCH`

`macro` | [src/os_sandbox.c:184](../../src/os_sandbox.c#L184)

```c
# define OS_SECCOMP_ARCH
```

---

<a id="os_seccomp_arch"></a>

### `OS_SECCOMP_ARCH`

`macro` | [src/os_sandbox.c:186](../../src/os_sandbox.c#L186)

```c
# define OS_SECCOMP_ARCH
```

---

<a id="os_helper_denied_n"></a>

### `OS_HELPER_DENIED_N`

`macro` | [src/os_sandbox.c:289](../../src/os_sandbox.c#L289)

```c
#define OS_HELPER_DENIED_N
```

---

<a id="ll_fs_base"></a>

### `LL_FS_BASE`

`macro` | [src/os_sandbox.c:369](../../src/os_sandbox.c#L369)

```c
#define LL_FS_BASE
```

Filesystem rights present since Landlock ABI v1.

---
