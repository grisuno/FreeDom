# Vendored dependency: QuickJS-ng

- **Project:** quickjs-ng (actively maintained fork of Bellard's QuickJS)
- **Version:** v0.15.1 (pinned)
- **Source:** https://github.com/quickjs-ng/quickjs/archive/refs/tags/v0.15.1.tar.gz
- **Tarball SHA-256:** `c4e813951b7c46845096a948e978c620b11ab4cf5fd622ca09c727ec31f42623`
- **License:** MIT (see `LICENSE`)

## Why vendored

Zero Trust toward dependencies: pinning the exact sources fixes the attack surface we audit,
instead of tracking a moving system package. The header `quickjs.h` is encapsulated behind
`include/js_sandbox.h` (no `JS*` / `JSValue` type leaks into the project API).

## What is included (and what is deliberately NOT)

Only the **core engine** translation units are vendored:

- `quickjs.c` — the engine
- `libregexp.c` — regular expressions
- `libunicode.c` — Unicode tables/algorithms
- `dtoa.c` — number <-> string conversion

plus the headers they include (`cutils.h` is header-only in quickjs-ng, `list.h`, `quickjs.h`,
`libregexp*.h`, `libunicode*.h`, `dtoa.h`, `quickjs-atom.h`, `quickjs-opcode.h`,
`quickjs-c-atomics.h`, `builtin-*.h`).

**`quickjs-libc.c` / `quickjs-libc.h` are intentionally NOT vendored.** That module is the
entire host I/O surface of QuickJS (`std`, `os`: filesystem, network, process). Excluding it,
and never calling `js_init_module_std`/`js_init_module_os`, is what makes the sandbox have no
I/O. The context is created with `JS_NewContext`, which adds only compute intrinsics.

## Build

Compiled with relaxed flags (`-D_GNU_SOURCE -w`, no `-Werror`) and isolated from the project's
hardened build. quickjs-ng requires `_GNU_SOURCE` for `alloca`, `localtime_r`, `tm_gmtoff` and
`CLOCK_MONOTONIC`. See the `quickjs` object rules in the top-level `Makefile`.

## Updating

1. Download the new tag tarball, record its SHA-256 here.
2. Copy the core `.c`/`.h` above (never `quickjs-libc.*`).
3. Re-run `make test` and `make asan`; re-run the JS fuzzer.

## Freedom patches

- **2026-09-30 — module def use-after-free at context teardown.** `js_free_module_def`
  freed a `JSModuleDef` regardless of its reference count, while a `JS_TAG_MODULE` value
  could still be held by the resolving functions of a never-settled dynamic `import()` (a
  module doing `await import('./self.js')`). The runtime's final GC then decremented freed
  memory. Patch: release the internals, keep the header until the last value is freed; the
  `JS_TAG_MODULE` case of `js_free_value_rt` (previously `abort()`) frees it. Reproducer
  kept as a `fuzz-js` seed and as `test_module_self_await_teardown` in `test_js_sandbox`.
- **2026-11-11 — `JS_SetHideSource` (host code keeps no source).** The web platform is
  largely JavaScript evaluated before the page; `Function.prototype.toString` returned that
  shim source where a browser returns `[native code]`. The parser keeps a function's source
  in three places (arrow/expression bodies, block bodies, class constructors); each is now
  skipped while `rt->hide_source` is set, and `js_function_toString` already renders a
  source-less function in the native form. No behaviour changes when the flag is never set.
  Contract in `spec/js_native.md`; covered by `tests/test_js_native.c`.
- **2026-12-08 — Gecko error shape (`JS_SetGeckoErrors`, `JS_GeckoHideOwn`).** The UA says
  Firefox, so an error must look like SpiderMonkey's from the inside: `stack` is an
  `Error.prototype` accessor over a private slot (not an own data property), frames are
  `name@file:line:col` with host code and native frames skipped, errors carry own
  `fileName`/`lineNumber`/`columnNumber` before `message`, stack overflow is
  `InternalError: too much recursion`, null access reads `can't access property "x" of null`,
  a write to an accessor without setter reads `setting getter-only property "x"`,
  `eval`/`Function` code is named `"<file> line N > eval"`, and a native/bound function prints
  as `function name() {\n    [native code]\n}` without `get `/`set `. `JS_GeckoHideOwn` marks a
  host object so `getOwnPropertyNames` skips its registered (or `_`-prefixed) non-enumerable
  host keys. Inert unless `JS_SetGeckoErrors` is called on the context. Contract in
  `spec/js_native.md`; covered by `tests/test_js_native.c` and `fuzz-js` (gecko pass).
- **2026-12-22 — Xray vision (`JS_XrayCapture`, `JS_XrayLookAt`).** An extension's isolated world
  shares the page's DOM objects, so a page (or the extension's own page-side script) that redefined
  `Document.prototype.styleSheets` or `querySelector` changed what the extension saw. The property
  paths (get, set, define, delete, has, own keys, and the three inline field loops) replace an object
  of the captured set by its pristine copy when the running realm has `xray_from`; every other realm
  pays one NULL test. Contract in `spec/js_sandbox.md` 7c.2; covered by `tests/test_webext.c`.
- **2026-12-22 — RegExp legacy statics (`RegExp.$1`..`$9`, `input`, `lastMatch`, `lastParen`,
  `leftContext`, `rightContext` and their `$` aliases).** QuickJS-ng has none; every browser does and
  old code relies on them (jQuery plugins on Wikipedia threw on `RegExp.$1.length`). The realm keeps
  the subject and the spans of its last match; a `replace` callback sees its own match. A match made
  by host code (`host_code`) is not recorded. Names, attributes and values measured in Firefox;
  covered by `tests/test_js_native.c`.
- **2026-12-23 — regular expressions with more than 254 groups.** The capture index was one byte of the
  regexp bytecode and a longer pattern was a `SyntaxError: too many captures`: Discord's emoji pattern has
  more, so its main bundle never ran. `save_start`, `save_end`, `save_reset`, both back references and the
  header's capture count are 16 bits wide; `CAPTURE_COUNT_MAX` is 4096. Covered by
  `test_regexp_with_many_groups` in `tests/test_js_dom.c`.
- **2026-12-25 — `Function()` compiles one function and nothing else (`JS_EVAL_FLAG_ONE_FUNCTION`).** The
  constructor pastes its arguments into `(function anonymous(...) {...})` and evaluated the result, so
  `Function("}); code(); ({")` ran `code()` instead of throwing (ECMA-262 20.2.1.1.1 parses parameters and
  body on their own). The parser now refuses a source whose first function ends before its last byte.
  Covered by `tests/test_js_native.c`.
- **2026-12-25 — stopping a script (`JS_SetDebugHandler`, `JS_GetDebugFrame`, `JS_DebugVars`).** The engine
  had no debugger. With a handler set, `js_parse_statement_or_decl` emits `OP_debug` (line, is-`debugger`)
  before each statement of page code and the interpreter calls the handler there; the handler may read the
  frames and their variables. It takes the number of `OP_invalid` (never emitted): the precompiled
  `builtin-*.h` hold opcode numbers, so none may move. Without a handler the bytecode is the same as before. Contract in `spec/debugger.md`;
  covered by `tests/test_js_debug.c`.
- **2026-12-25 — a realm that may not compile strings (`JS_SetCodeGeneration`, `JS_GetCodeGeneration`).** A page whose
  Content-Security-Policy lacks `'unsafe-eval'` must get an `EvalError` from `eval("...")`, `Function()` and the
  generator/async constructors, however they are reached. One test in `JS_EvalObject2`, which all of them cross; code the
  host compiles with `JS_Eval` does not. Everything is allowed until the host says otherwise. Contract in `spec/csp.md`;
  covered by `tests/test_js_csp.c`.

- **2026-12-26 — `js_dbuf_realloc_rt` / `js_dbuf_realloc_ctx`.** `String.prototype.normalize` handed
  `js_realloc` and `js_realloc_rt` to the Unicode code through a cast, so they were called as a type they
  do not have (UBSan `function`, found by `make fuzz-jsdom`). Two wrappers with the right type replace the casts.

- **2026-12-26 — array-like loops poll the interrupt handler.** `JS_TryGetPropertyInt64`, `JS_GetPropertyInt64`
  and `JS_SetPropertyInt64` call `js_poll_interrupts` off their fast path: `Array.prototype.push.call({length:
  2**53-3})` ran in C for ever, past any deadline (found by `make fuzz-jsdom`; `test_array_functions_time_out`).
