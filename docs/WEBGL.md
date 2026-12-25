# WebGL 1/2 in an isolated GPU process

[Back to README](../README.md)

This page explains how Freedom runs WebGL without letting page code touch the GPU
driver, and what the page is allowed to see. The module contract is
[spec/webgl.md](../spec/webgl.md); the headers are `include/gl_wire.h`,
`include/gpu_proc.h` and `include/js_webgl.h`.

## Status

WebGL 1 and WebGL 2 work for trusted pages: a host listed in both `allow.conf`
and `js.conf` (the same "allow intersection js" rule as the rest of the JS
surface). The local rotating demo runs at `requestAnimationFrame` rate and
`get.webgl.org` renders the spinning cube, matching Firefox, in the real window.
Pages that are not trusted twice get `null` from
`canvas.getContext('webgl')` exactly as before.

## Why a separate process

Without WebGL, modern sites (maps, 3D viewers, charts, anti-bot challenges)
either fail or notice the missing API. The tab worker cannot open
`/dev/dri` or `/dev/nvidia*` and must not: it runs under seccomp with W^X,
network namespaces and Landlock. A shader compiler inside the driver is a large
attack surface, and the established WebGL libraries (ANGLE, WebGPU
implementations) are C++/Rust, outside the project's pure C11 rule.

The answer is the same pattern the browser already uses for the media decoder:
a small isolated helper process with exactly the device access it needs, driven
over a validated byte protocol.

## Architecture

```
page JS --(records)--> js_webgl (worker) --TAG_GL--> tab (parent) --pipe--> gpu_proc (isolated)
                       validated bytes only          allow intersection js       EGL + GLES 3
                                                     re-validates the stream     robust access
```

1. **Worker (`js_webgl`, `jgl_` prefix).** The page sees real
   `WebGLRenderingContext` / `WebGL2RenderingContext` objects implemented in JS
   over a native recorder. Every call is encoded as a record in a
   `gl_wire` stream. Nothing in the worker touches the GPU. Synchronous queries
   (`getError`, `getShaderParameter`, `getUniformLocation`, `readPixels`, ...)
   flush the stream and wait for the reply.
2. **Parent (`tab`).** A `TAG_GL` message is served only for a load with
   network granted and WebGL enabled (`tab_set_webgl`). The `TAB_NET_WEBGL_BIT`
   of the `OP_LOAD` net byte tells the worker whether to install the WebGL
   classes at all. The parent validates the whole stream (`glw_check`) before
   forwarding it, and checks that the replies are well formed and exactly as
   many as the queries in the stream.
3. **GPU process (`gpu_proc`, internal `--gpu-process` argument).** One per tab,
   spawned lazily, killed at every new load and at close. It decodes the stream
   again with the same pure decoder (it trusts neither the parent nor the
   worker), translates page object ids to its own GL names and executes the
   commands. It uses an EGL surfaceless context, GLES 3.0 and mandatory robust
   access (`EGL_EXT_create_context_robustness`): if the driver cannot provide
   robust access, there is no WebGL (fail closed).

`--gpu-process` is an internal entry point: the browser re-executes itself with
it. It is not a user-facing mode.

## The command stream (`gl_wire`)

A stream is a header plus records:

```
u16 op | u16 nargs | nargs x u32 | u32 blob_len | blob
```

A table of operations fixes the exact arity of each op, whether it accepts a
blob and its maximum size, and the closed list of enumerations each argument may
take. Object ids are `1..GLW_MAX_OBJECTS` per object kind; id 0 means "none"
(the default framebuffer).

| Error | Cause |
| :-- | :-- |
| `GLW_ERR_TRUNC` | truncated record |
| `GLW_ERR_OP` | unknown operation |
| `GLW_ERR_ARITY` | `nargs` does not match the operation |
| `GLW_ERR_BLOB` | blob on an op that does not take one, or larger than its cap |
| `GLW_ERR_ENUM` | enumeration outside the operation's list |
| `GLW_ERR_ID` | object id out of range |
| `GLW_ERR_SIZE` | stream over `GLW_MAX_STREAM`, or dimensions over `GLW_MAX_DIM` |
| `GLW_ERR_NULL` | a required pointer was NULL |

Replies use the same bounded decoder: `u32 seq | i32 value | u32 blob_len | blob`,
in query order.

| Bound | Value | Protects |
| :-- | --: | :-- |
| `GLW_MAX_STREAM` | 96 MiB | bytes of one flush |
| `GLW_MAX_ARGS` | 12 | arguments per record |
| `GLW_MAX_OBJECTS` | 4096 | ids per object kind |
| `GLW_MAX_DIM` | 4096 | texture, renderbuffer and canvas side |
| `GLW_MAX_SHADER` | 1 MiB | shader source |
| `GLW_MAX_NAME` | 256 | attribute and uniform names |
| `GLW_MAX_BUFFER` | 64 MiB | one buffer upload |
| `GLW_MAX_ATTRIBS` | 16 | vertex attributes |
| `GLW_MAX_UNITS` | 32 | texture units |
| `GLW_MAX_UNIFORM` | 64 KiB | one uniform upload |
| `GLW_MAX_DRAW` | 2^25 | vertices x instances of one draw (anti-DoS) |
| `GLW_MAX_REPLY` | 64 MiB | reply payload |
| `GLW_MAX_CONTEXTS` | 16 | WebGL contexts per worker |

## What the page can see

- `VENDOR` and `RENDERER` report `"Mozilla"`. `WEBGL_debug_renderer_info` is not
  exposed (what Firefox does with `resistFingerprinting`): the real GPU is never
  named.
- Readback (`readPixels`, `toDataURL`, presentation) goes through the existing
  per-origin poisoning in `anti_fp`. On a trusted host the key is exact.
- Presentation uses the canvas's hidden 2D surface: the worker sends pixels back
  and the normal canvas path composites them.
- `antialias` is always reported as `false`, and `getParameter` answers from a
  fixed table of identity-safe limits.

## GPU process confinement

Before the driver is loaded, the process:

- sets `PR_SET_DUMPABLE` to 0 and disables core dumps (`os_no_dump`);
- does **not** create a user namespace. Inside one the NVIDIA driver sees its
  device nodes as owned by `nobody`, tries to repair them with
  `nvidia-modprobe` and blocks forever (measured with strace). The network is
  kept out by seccomp instead;
- restricts the filesystem with Landlock, when the kernel has it: read on
  `/usr`, `/lib`, `/lib64`, `/etc`, `/proc`, `/sys`, `/opt`,
  `/run/nvidia-xdriver`, `/var/lib/nvidia`; read/write only on `/dev/dri` and
  `/dev/nvidia*`. Nothing else of the filesystem is reachable;
- installs the helper seccomp denylist (`os_helper_harden`). A denylist, not an
  allowlist: a proprietary driver's syscall set is unknowable.
  - Killed: `ptrace`, cross-process memory, `bind`/`listen`/`accept`, mounts and
    namespace changes, credential changes, keyrings, `bpf`, `perf_event_open`,
    `userfaultfd`, `io_uring`, module loading and `kexec`.
  - `socket(2)` is allowed only for `AF_UNIX`.
  - `execve`, `execveat` and `connect` fail with `EACCES`: the NVIDIA driver
    tries to execute its setuid `nvidia-modprobe` helper and to reach the
    system D-Bus, and carries on without either.
  - `no_new_privs` is set.
- fixes driver environment variables before loading it:
  `__GL_SHADER_DISK_CACHE=0`, `MESA_SHADER_CACHE_DISABLE=true`,
  `__GL_THREADED_OPTIMIZATIONS=0` (no on-disk shader cache, no driver worker
  threads).

If confinement fails, the process serves no GPU. A proprietary driver cannot be
held to a syscall allowlist, which is why it is the browser's weakest boundary
and why it sees nothing but GL commands from one tab.

## Fuzzing

- `make fuzz-glw` (`fuzz/fuzz_gl_wire.c`): oracle is re-encoding. Any stream
  `glw_check` accepts must decode record by record and re-encode to exactly the
  input bytes, with every blob inside the input; the reply decoder must never
  read out of bounds. 16 million runs clean.
- `make fuzz-gpu` (`fuzz/fuzz_gpu_exec.c`): the executor against the real driver,
  with a full lit-triangle seed. It found a draw that pinned the GPU, which is
  now bounded by `GLW_MAX_DRAW`. 12.5 million runs.

## What is not there yet

- WebGPU (the owner's order was WebGL2 first, on the same base).
- Compressed textures, `WEBGL_multi_draw`, and `readPixels` in anything but `RGBA`/`UNSIGNED_BYTE`.
- MSAA: `antialias` is always `false`.
- `getParameter` returns fixed limits rather than the driver's.
- GitHub, once WebGL is available, takes a different branch in its testimonials
  and stacks the photos at full width; with WebGL off it left a blank gap, and
  neither matches Firefox.
- Google's BotGuard still rejects sign-in; that is an engine-identity problem
  tracked in [ENGINE_IDENTITY.md](ENGINE_IDENTITY.md), not a WebGL one.

## Tests

`tests/test_gl_wire.c` (round-trip, hostile records, image bytes, replies) and
`tests/test_gpu_proc.c` (a real triangle's pixels, client-memory paths refused,
draw work bounded; it skips when the driver is unavailable).
