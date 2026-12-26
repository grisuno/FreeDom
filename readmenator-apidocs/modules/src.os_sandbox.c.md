# `src/os_sandbox.c`

> Source: [src/os_sandbox.c:1](../../src/os_sandbox.c#L1) | language `c` | coverage 32.6% | [API index](../index.md)

## Contents

- **Functions:** [`x86_64`](#x86_64), [`os_decoder_soft_denies`](#os_decoder_soft_denies), [`os_policy_allows`](#os_policy_allows), [`os_policy_size`](#os_policy_size), [`os_prot_allowed`](#os_prot_allowed), [`os_no_dump`](#os_no_dump), [`os_cap_memory`](#os_cap_memory), [`excluded`](#excluded), [`os_isolate_namespaces`](#os_isolate_namespaces), [`os_policy_allows`](#os_policy_allows), [`os_policy_size`](#os_policy_size), [`os_prot_allowed`](#os_prot_allowed), [`os_no_dump`](#os_no_dump), [`os_cap_memory`](#os_cap_memory), [`os_harden`](#os_harden), [`os_harden_decoder`](#os_harden_decoder), [`os_namespace_flags`](#os_namespace_flags), [`os_isolate_namespaces`](#os_isolate_namespaces), [`os_helper_denies`](#os_helper_denies), [`os_helper_harden`](#os_helper_harden), [`number`](#number), [`headroom`](#headroom), [`os_harden`](#os_harden), [`os_harden_decoder`](#os_harden_decoder), [`os_helper_denies`](#os_helper_denies), [`os_helper_harden`](#os_helper_harden), [`os_helper_denies`](#os_helper_denies), [`os_helper_harden`](#os_helper_harden), [`os_harden_decoder`](#os_harden_decoder), [`os_landlock_abi`](#os_landlock_abi), [`os_landlock_restrict`](#os_landlock_restrict), [`fields`](#fields), [`os_landlock_abi`](#os_landlock_abi), [`os_landlock_restrict`](#os_landlock_restrict), [`os_is_helper_image`](#os_is_helper_image), [`os_is_helper_image`](#os_is_helper_image)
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
    n_src_os_sandbox_c__os_policy_allows_161(["os_policy_allows"])
    n_src_os_sandbox_c__os_policy_size_162(["os_policy_size"])
    n_src_os_sandbox_c__os_policy_size(["os_policy_size"])
    n_src_os_sandbox_c__os_prot_allowed_163(["os_prot_allowed"])
    n_src_os_sandbox_c__os_no_dump_166(["os_no_dump"])
    n_src_os_sandbox_c__os_no_dump(["os_no_dump"])
    n_src_os_sandbox_c__os_cap_memory_167(["os_cap_memory"])
    n_src_os_sandbox_c__os_cap_memory(["os_cap_memory"])
    n_src_os_sandbox_c__os_isolate_namespaces_173(["os_isolate_namespaces"])
    n_src_os_sandbox_c__os_harden_284(["os_harden"])
    n_src_os_sandbox_c__os_harden(["os_harden"])
    n_src_os_sandbox_c__os_harden_decoder_286(["os_harden_decoder"])
    n_src_os_sandbox_c__os_harden_decoder(["os_harden_decoder"])
    n_src_os_sandbox_c__os_helper_denies_306(["os_helper_denies"])
    n_src_os_sandbox_c__os_helper_denies(["os_helper_denies"])
    n_src_os_sandbox_c__os_helper_harden_312(["os_helper_harden"])
    n_src_os_sandbox_c__os_helper_harden(["os_helper_harden"])
    n_src_os_sandbox_c__os_helper_denies_344(["os_helper_denies"])
    n_src_os_sandbox_c__os_helper_harden_345(["os_helper_harden"])
    n_src_os_sandbox_c__os_harden_decoder_351(["os_harden_decoder"])
    n_src_os_sandbox_c__os_landlock_restrict(["os_landlock_restrict"])
    n_src_os_sandbox_c__os_landlock_abi(["os_landlock_abi"])
    n_src_os_sandbox_c__os_landlock_abi_475(["os_landlock_abi"])
    n_src_os_sandbox_c__os_landlock_restrict_476(["os_landlock_restrict"])
    n_src_os_sandbox_c__os_is_helper_image_495(["os_is_helper_image"])
    n_src_os_sandbox_c__os_is_helper_image(["os_is_helper_image"])
    n_src_os_sandbox_c___GNU_SOURCE(["_GNU_SOURCE"])
    n_include_os_sandbox_h__os_cmdline_is_helper["os_sandbox.os_cmdline_is_helper"]
    n_src_shims_dom_more_js__read["dom_more.read"]
    n_src_os_sandbox_c__os_prot_allowed --> n_src_os_sandbox_c__os_policy_allows
    n_src_os_sandbox_c__excluded --> n_src_os_sandbox_c__os_namespace_flags
    n_src_os_sandbox_c__os_isolate_namespaces --> n_src_os_sandbox_c__os_namespace_flags
    n_src_os_sandbox_c__os_policy_allows_161 --> n_src_os_sandbox_c__os_policy_allows
    n_src_os_sandbox_c__os_policy_size_162 --> n_src_os_sandbox_c__os_policy_size
    n_src_os_sandbox_c__os_prot_allowed_163 --> n_src_os_sandbox_c__os_prot_allowed
    n_src_os_sandbox_c__os_no_dump_166 --> n_src_os_sandbox_c__os_no_dump
    n_src_os_sandbox_c__os_cap_memory_167 --> n_src_os_sandbox_c__os_cap_memory
    n_src_os_sandbox_c__os_isolate_namespaces_173 --> n_src_os_sandbox_c__os_isolate_namespaces
    n_src_os_sandbox_c__os_harden_284 --> n_src_os_sandbox_c__os_harden
    n_src_os_sandbox_c__os_harden_decoder_286 --> n_src_os_sandbox_c__os_harden_decoder
    n_src_os_sandbox_c__os_helper_denies_306 --> n_src_os_sandbox_c__os_helper_denies
    n_src_os_sandbox_c__os_helper_harden_312 --> n_src_os_sandbox_c__os_helper_harden
    n_src_os_sandbox_c__os_helper_denies_344 --> n_src_os_sandbox_c__os_helper_denies
    n_src_os_sandbox_c__os_helper_harden_345 --> n_src_os_sandbox_c__os_helper_harden
    n_src_os_sandbox_c__os_harden_decoder_351 --> n_src_os_sandbox_c__os_harden_decoder
    n_src_os_sandbox_c__os_landlock_restrict --> n_src_os_sandbox_c__os_landlock_abi
    n_src_os_sandbox_c__os_landlock_abi_475 --> n_src_os_sandbox_c__os_landlock_abi
    n_src_os_sandbox_c__os_landlock_restrict_476 --> n_src_os_sandbox_c__os_landlock_restrict
    n_src_os_sandbox_c__os_is_helper_image_495 --> n_src_os_sandbox_c__os_is_helper_image
    n_src_os_sandbox_c___GNU_SOURCE -.-> n_include_os_sandbox_h__os_cmdline_is_helper
    n_src_os_sandbox_c__os_is_helper_image -.-> n_include_os_sandbox_h__os_cmdline_is_helper
    n_src_os_sandbox_c__os_is_helper_image -.-> n_src_shims_dom_more_js__read
```

## Functions

<a id="x86_64"></a>

### `x86_64`

`function` | [src/os_sandbox.c:8](../../src/os_sandbox.c#L8)

```c
* * The filter rejects any architecture other than x86_64 (ABI-confusion * defence), allows the...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `defence` | `ABI-confusion *` |  |  |

**Returns:** `* * The filter rejects any architecture other than`

---

<a id="os_decoder_soft_denies"></a>

### `os_decoder_soft_denies`

`function` | [src/os_sandbox.c:78](../../src/os_sandbox.c#L78)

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

`function` | [src/os_sandbox.c:84](../../src/os_sandbox.c#L84)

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

`function` | [src/os_sandbox.c:91](../../src/os_sandbox.c#L91)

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

`function` | [src/os_sandbox.c:97](../../src/os_sandbox.c#L97)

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

`function` | [src/os_sandbox.c:107](../../src/os_sandbox.c#L107)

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

`function` | [src/os_sandbox.c:125](../../src/os_sandbox.c#L125)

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

`function` | [src/os_sandbox.c:144](../../src/os_sandbox.c#L144)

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

`function` | [src/os_sandbox.c:149](../../src/os_sandbox.c#L149)

```c
os_status os_isolate_namespaces(void)
```

**Returns:** `os_status`

*Calls:* [`os_namespace_flags`](#os_namespace_flags)

*Called by:* [`os_isolate_namespaces`](#os_isolate_namespaces), [`tab_worker_run`](src.tab_child_ev.c.md#tab_worker_run)

---

<a id="os_policy_allows"></a>

### `os_policy_allows`

`function` | [src/os_sandbox.c:161](../../src/os_sandbox.c#L161)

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

`function` | [src/os_sandbox.c:162](../../src/os_sandbox.c#L162)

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

`function` | [src/os_sandbox.c:163](../../src/os_sandbox.c#L163)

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

`function` | [src/os_sandbox.c:166](../../src/os_sandbox.c#L166)

```c
os_status os_no_dump(void)
```

**Returns:** `os_status`

*Calls:* [`os_no_dump`](#os_no_dump)

---

<a id="os_cap_memory"></a>

### `os_cap_memory`

`function` | [src/os_sandbox.c:167](../../src/os_sandbox.c#L167)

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

`function` | [src/os_sandbox.c:169](../../src/os_sandbox.c#L169)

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

`function` | [src/os_sandbox.c:170](../../src/os_sandbox.c#L170)

```c
os_status os_harden_decoder(void)
```

**Returns:** `os_status`

*Called by:* [`os_harden_decoder`](#os_harden_decoder), [`os_harden_decoder`](#os_harden_decoder)

---

<a id="os_namespace_flags"></a>

### `os_namespace_flags`

`function` | [src/os_sandbox.c:172](../../src/os_sandbox.c#L172)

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

`function` | [src/os_sandbox.c:173](../../src/os_sandbox.c#L173)

```c
os_status os_isolate_namespaces(void)
```

**Returns:** `os_status`

*Calls:* [`os_isolate_namespaces`](#os_isolate_namespaces)

---

<a id="os_helper_denies"></a>

### `os_helper_denies`

`function` | [src/os_sandbox.c:174](../../src/os_sandbox.c#L174)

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

`function` | [src/os_sandbox.c:175](../../src/os_sandbox.c#L175)

```c
os_status os_helper_harden(void)
```

**Returns:** `os_status`

*Called by:* [`os_helper_harden`](#os_helper_harden), [`os_helper_harden`](#os_helper_harden)

---

<a id="number"></a>

### `number`

`function` | [src/os_sandbox.c:216](../../src/os_sandbox.c#L216)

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

`function` | [src/os_sandbox.c:271](../../src/os_sandbox.c#L271)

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

`function` | [src/os_sandbox.c:284](../../src/os_sandbox.c#L284)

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

`function` | [src/os_sandbox.c:286](../../src/os_sandbox.c#L286)

```c
os_status os_harden_decoder(void)
```

**Returns:** `os_status`

*Calls:* [`os_harden_decoder`](#os_harden_decoder)

---

<a id="os_helper_denies"></a>

### `os_helper_denies`

`function` | [src/os_sandbox.c:306](../../src/os_sandbox.c#L306)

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

`function` | [src/os_sandbox.c:312](../../src/os_sandbox.c#L312)

```c
os_status os_helper_harden(void)
```

**Returns:** `os_status`

*Calls:* [`os_helper_harden`](#os_helper_harden)

---

<a id="os_helper_denies"></a>

### `os_helper_denies`

`function` | [src/os_sandbox.c:344](../../src/os_sandbox.c#L344)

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

`function` | [src/os_sandbox.c:345](../../src/os_sandbox.c#L345)

```c
os_status os_helper_harden(void)
```

**Returns:** `os_status`

*Calls:* [`os_helper_harden`](#os_helper_harden)

---

<a id="os_harden_decoder"></a>

### `os_harden_decoder`

`function` | [src/os_sandbox.c:351](../../src/os_sandbox.c#L351)

```c
os_status os_harden_decoder(void)
```

**Returns:** `os_status`

*Calls:* [`os_harden_decoder`](#os_harden_decoder)

---

<a id="os_landlock_abi"></a>

### `os_landlock_abi`

`function` | [src/os_sandbox.c:426](../../src/os_sandbox.c#L426)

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

`function` | [src/os_sandbox.c:432](../../src/os_sandbox.c#L432)

```c
os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rules` | `os_fs_rule *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `os_status`

*Calls:* [`os_landlock_abi`](#os_landlock_abi)

*Called by:* [`os_landlock_restrict`](#os_landlock_restrict), [`tab_worker_run`](src.tab_child_ev.c.md#tab_worker_run)

---

<a id="fields"></a>

### `fields`

`function` | [src/os_sandbox.c:444](../../src/os_sandbox.c#L444)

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

`function` | [src/os_sandbox.c:475](../../src/os_sandbox.c#L475)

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

`function` | [src/os_sandbox.c:476](../../src/os_sandbox.c#L476)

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

<a id="os_is_helper_image"></a>

### `os_is_helper_image`

`function` | [src/os_sandbox.c:486](../../src/os_sandbox.c#L486)

```c
int os_is_helper_image(void)
```

Whether THIS process was.

Every spawn site asks and refuses: a helper never has helpers. An unreadable command line answers 1 (fail closed).

**Returns:** `int`

> **Inherited:** Documentation from [`os_is_helper_image`](#os_is_helper_image) (include/os_sandbox.h:156).

*Calls:* [`os_cmdline_is_helper`](include.os_sandbox.h.md#os_cmdline_is_helper), [`read`](src.shims.dom_more.js.md#read)

*Called by:* [`os_is_helper_image`](#os_is_helper_image)

---

<a id="os_is_helper_image"></a>

### `os_is_helper_image`

`function` | [src/os_sandbox.c:495](../../src/os_sandbox.c#L495)

```c
int os_is_helper_image(void)
```

else

**Returns:** `int`

*Calls:* [`os_is_helper_image`](#os_is_helper_image)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/os_sandbox.c:13](../../src/os_sandbox.c#L13)

```c
#define _GNU_SOURCE
```

*Calls:* [`os_cmdline_is_helper`](include.os_sandbox.h.md#os_cmdline_is_helper)

---

<a id="os_allowed_n"></a>

### `OS_ALLOWED_N`

`macro` | [src/os_sandbox.c:66](../../src/os_sandbox.c#L66)

```c
#define OS_ALLOWED_N
```

---

<a id="os_soft_open_n"></a>

### `OS_SOFT_OPEN_N`

`macro` | [src/os_sandbox.c:76](../../src/os_sandbox.c#L76)

```c
#define OS_SOFT_OPEN_N
```

---

<a id="__has_feature"></a>

### `__has_feature`

`macro` | [src/os_sandbox.c:118](../../src/os_sandbox.c#L118)

```c
#define __has_feature(x)
```

---

<a id="os_under_asan"></a>

### `OS_UNDER_ASAN`

`macro` | [src/os_sandbox.c:121](../../src/os_sandbox.c#L121)

```c
#define OS_UNDER_ASAN
```

---

<a id="os_seccomp_arch"></a>

### `OS_SECCOMP_ARCH`

`macro` | [src/os_sandbox.c:199](../../src/os_sandbox.c#L199)

```c
# define OS_SECCOMP_ARCH
```

---

<a id="os_seccomp_arch"></a>

### `OS_SECCOMP_ARCH`

`macro` | [src/os_sandbox.c:201](../../src/os_sandbox.c#L201)

```c
# define OS_SECCOMP_ARCH
```

---

<a id="os_helper_denied_n"></a>

### `OS_HELPER_DENIED_N`

`macro` | [src/os_sandbox.c:304](../../src/os_sandbox.c#L304)

```c
#define OS_HELPER_DENIED_N
```

---

<a id="ll_fs_base"></a>

### `LL_FS_BASE`

`macro` | [src/os_sandbox.c:384](../../src/os_sandbox.c#L384)

```c
#define LL_FS_BASE
```

Filesystem rights present since Landlock ABI v1.

---
