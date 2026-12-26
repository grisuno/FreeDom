# src/shims: platform

*Community 24 | 3 files | cohesion 1.00*

## Definition

This community groups 3 file(s) rooted at `src/shims` with dominant language js (cohesion 1.00). Central symbols: `#find`, `#key`, `Cache`, `CacheStorage`, `DOMQuad`, `Geolocation`, `GeolocationCoordinates`, `GeolocationPosition`. Core file: `src/shims/platform.js` (70 symbols). Documented purpose: Structured clone (HTML 2.7, spec/js_clone.md): one algorithm for structuredClone, workers, ports and windows. No recursion (a long list is only a long list), an.

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/shims/clone.js` | js | utility | 12 | yes |
| `src/shims/platform.js` | js | utility | 70 | yes |
| `src/shims/worker.js` | js | utility | 25 | yes |

## Key Symbols

- `fail` (function, `src/shims/clone.js:8`)
- `of` (class, `src/shims/clone.js:11`)
- `plain` (function, `src/shims/clone.js:12`) - Structured clone (HTML 2.7, spec/js_clone.md): one algorithm for structuredClone, workers, ports and
- `platform` (function, `src/shims/clone.js:24`) - const known = new WeakMap(), ERR = ['Error', 'EvalError', 'RangeError', 'ReferenceError', 'SyntaxErr
- `kind` (function, `src/shims/clone.js:40`)
- `transfers` (function, `src/shims/clone.js:49`) - return undefined; } /* The kind of a value, with the brand of the builtin behind its tag checked. co
- `clone` (function, `src/shims/clone.js:63`) - function transfers(list, self) { const ports = [], bufs = [], seen = new Set(); if (list === undefin
- `put` (function, `src/shims/clone.js:69`) - if (g.MessagePort && t instanceof g.MessagePort) ports.push(t); else if (call(OTS, t) === '[object A
- `copy` (function, `src/shims/clone.js:70`)
- `json` (function, `src/shims/clone.js:114`)
- `set` (function, `src/shims/clone.js:160`)
- `build` (function, `src/shims/clone.js:163`)
- `reject` (function, `src/shims/platform.js:6`)
- `DOMQuad` (class, `src/shims/platform.js:8`)
- `constructor` (method, `src/shims/platform.js:9`)
- `fromRect` (method, `src/shims/platform.js:10`)
- `fromQuad` (method, `src/shims/platform.js:11`)
- `p1` (method, `src/shims/platform.js:12`)
- `getBounds` (method, `src/shims/platform.js:13`)
- `toJSON` (method, `src/shims/platform.js:14`)
- `Notification` (class, `src/shims/platform.js:20`)
- `constructor` (method, `src/shims/platform.js:21`)
- `close` (method, `src/shims/platform.js:22`)
- `permission` (method, `src/shims/platform.js:23`)
- `requestPermission` (method, `src/shims/platform.js:24`)
- `PermissionStatus` (class, `src/shims/platform.js:28`)
- `ServiceWorkerContainer` (class, `src/shims/platform.js:33`)
- `constructor` (method, `src/shims/platform.js:34`)
- `controller` (method, `src/shims/platform.js:35`)
- `register` (method, `src/shims/platform.js:36`)

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 6
- Cross-boundary resolved imports (EXTRACTED): 0

## Connections

- No cross-community bridges recorded. This community is self-contained.

## Risks

- [cycle] `src/shims/clone.js` -> `src/shims/platform.js` -> `src/shims/clone.js`
- [cycle] `src/shims/clone.js` -> `src/shims/platform.js` -> `src/shims/clone.js`
- [cycle] `src/shims/clone.js` -> `src/shims/platform.js` -> `src/shims/clone.js`

## Open Questions

- Can the cycle `src/shims/clone.js` -> `src/shims/platform.js` be broken with an interface?
- What would break if the most connected file in src/shims: platform changed?
- Should src/shims: platform be split, given cohesion 1.00?

## Sources

- `src/shims/clone.js`
- `src/shims/platform.js`
- `src/shims/worker.js`
