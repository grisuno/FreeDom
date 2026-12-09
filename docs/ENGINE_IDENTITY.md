# Engine identity from the inside

[Back to README](../README.md)

Freedom tells the web it is Firefox. That has to hold not only on the wire
(User-Agent, TLS) but from inside the page: a script that inspects an error
object, enumerates the keys of `window` or creates an iframe and compares its
`Array` with the parent's must not conclude "unknown engine with polyfills".
This page describes the identity work done for that, the values chosen, and
what remains open.

The contracts are [spec/js_native.md](../spec/js_native.md),
[spec/js_env.md](../spec/js_env.md) and
[spec/js_sandbox.md](../spec/js_sandbox.md). The vendored-engine changes are
listed in `third_party/quickjs/VERSION.md`.

## The identity values

All values are fixed and shared by every Freedom user: they blend in, they do
not identify anyone.

| Surface | Value |
| :-- | :-- |
| `navigator.userAgent` | `Mozilla/5.0 (X11; Linux x86_64; rv:153.0) Gecko/20100101 Firefox/153.0` |
| `navigator.appVersion` | `5.0 (X11)` (Firefox on Linux reports the platform token, not the UA) |
| `navigator.doNotTrack` | `"unspecified"` |
| `navigator.globalPrivacyControl` | `false` |

The UA moved from Firefox 128 to Firefox 153 ESR. The old value contradicted
the TLS ClientHello: Freedom offers the hybrid post-quantum group
`X25519MLKEM768`, which Firefox 128 did not, so a server could pair "says
Firefox 128" with "sends MLKEM" and flag the mismatch. The ESR identity removes
the key-exchange contradiction; the ClientHello still differs in extension
order from Firefox (see [spec/tls_impersonate.md](../spec/tls_impersonate.md)).

## Gecko-shaped errors

When a context is sealed (`jn_seal` calls `JS_SetGeckoErrors`), errors thrown or
inspected by the page look like SpiderMonkey's:

- `stack` is an accessor on `Error.prototype` over a private slot, not an own
  data property;
- frames are `name@file:line:col`, with host code and native frames skipped;
- errors carry own `fileName`, `lineNumber` and `columnNumber` before `message`;
- stack overflow is `InternalError: too much recursion`;
- null access reads `can't access property "x" of null`;
- `eval` and `Function` code is named `"<file> line N > eval"`;
- a native or bound function prints as `function name() {\n    [native code]\n}`
  without `get ` / `set `.

`js_loc_from_stack` parses both the QuickJS form
(`at name (file:line:col)`) and the Gecko form (`name@file:line:col`).

An inline `<script>` is named after the page URL and its line in the document,
as Firefox reports it. `hp_line_of` (pure, in `html_parse`) finds the line of
each script's text in document order, and `js_eval_named_at` compiles the script
with that starting line (`JS_Eval2` and its options struct).

## Hidden host keys

The host marks its own objects (element wrappers, `window`, `document`) with
`__hostHide(obj[, prefix])`, backed by the QuickJS patch `JS_GeckoHideOwn`. When
the page enumerates an object's own keys, the host's private keys do not appear:
either registered non-enumerable keys, or keys with the given prefix (the
window uses `__`).

This is not a new capability. It only stops the engine from giving itself away:
the page can already delete or ignore what it can see, and hiding opens nothing.

## Realms

`JS_REALM_MAX` is 16. The ceiling is shared by `Worker`s and same-origin iframe
windows.

A same-origin (or blank) iframe window is its own realm, as HTML 7.3.1 says.
`jt_enable_frames` captures `__realmNew` and deletes it from the global, so:

- `frame.contentWindow.Array !== parent.Array`, and code created by
  `frame.contentWindow.eval` belongs to the frame's realm
  (`instanceof frame.contentWindow.Array`);
- the frame's window members (`document`, `location`, `parent`, `top`,
  `postMessage`, `window`/`self`/`frames`) are own properties;
- every other global of the page reaches the frame through an accessor, so the
  frame sees nothing the page cannot already see;
- `SharedArrayBuffer` does not exist there;
- the realm inherits the creator's Gecko error shape
  (`JS_GeckoErrorsOn` / `JS_SetGeckoErrors`);
- past the cap, the window falls back to the single-realm proxy.

The anti-fingerprinting readback globals are host seams, not page names:
`__fpCanvas` and `__fpAudio`, non-enumerable. The page globals `canvas` and
`audio` stay free for page code.

## Timers and event stamps

`requestAnimationFrame` delivers `performance.now()` for the frame, and
`Event.timeStamp` is the page's (already normalized) clock when the event was
created. A constant 0 was a bot signal.

## What was measured

The engine surface was bisected against a real Firefox under Xvfb with
`xdotool`, using an extension that trims Firefox's surface down to what Freedom
exposes. Neither the exact surface of `window`, `Element`, `Document` and
`navigator`, nor the absence of a JIT, is what causes a rejection. Google's
sign-in still ends at `/signin/rejected` (BotGuard) and the cause has not been
found.

## Tests

`tests/test_js_native.c` (error shape, hidden keys), `tests/test_js_sandbox.c`
(realms, stack parsing), `tests/test_js_env.c` (navigator values),
`tests/test_html_parse.c` (`hp_line_of`) and `fuzz-js`, which runs a Gecko-shape
pass besides the default one.

## Open gaps

- `navigator` and `document` of a frame's realm are still the parent's objects.
- `Math` is fdlibm, not the platform's.
- The UA names 153 ESR while some exposed APIs are older or newer than that
  release.
- Facebook has not been re-tested since the identity change.
- WebGPU is not implemented.
- Google BotGuard still rejects the sign-in flow.
