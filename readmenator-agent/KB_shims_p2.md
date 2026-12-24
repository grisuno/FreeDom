# Subsystem: shims (page 2 of 2)
Previous: [KB_shims.md](KB_shims.md)

## src/shims/worker.js
- Doc: Dedicated workers (HTML 10, spec/js_worker.md).
- Layer: utility
- Language: js
- Symbols:
  - `text` (function, line 28)
  - `data` (function, line 29)
  - `load` (function, line 35)
  - `workerOf` (function, line 47)
  - `start` (function, line 58)
  - `toOwner` (function, line 65)
  - `emit` (function, line 83)
  - `failed` (function, line 91)
  - `IFACES` (function, line 11)
  - `def` (function, line 20)
  - `mk` (function, line 24)
  - `alive` (function, line 63)
  - `def` (function, line 74)
  - `timed` (function, line 101)
  - `open` (function, line 115)
  - `Worker` (class, line 48)
  - `constructor` (method, line 49)
  - `postMessage` (method, line 53)
  - `terminate` (method, line 54)
  - `get` (method, line 79)
  - `def` (method, line 98)
  - `def` (method, line 99)
  - `def` (method, line 100)
  - `def` (method, line 102)
  - `def` (method, line 104)
- Depends on: `src/shims/clone.js`

## src/shims/xpath.js
- Doc: XPath 1.0 over the live tree (spec/js_web.md 6): document.evaluate, createExpression, XPathResult.
- Layer: utility
- Language: js
- Symbols:
  - `lex` (function, line 8)
  - `compile` (function, line 15)
  - `primary` (function, line 19)
  - `preds` (function, line 26)
  - `step` (function, line 27)
  - `path` (function, line 36)
  - `expr` (function, line 46)
  - `attributes` (function, line 51)
  - `order` (function, line 69)
  - `run` (function, line 70)
  - `test` (function, line 84)
  - `cmp` (function, line 90)
  - `ev` (function, line 96)
  - `is` (function, line 17)
  - `bin` (function, line 18)
  - `starts` (function, line 34)
  - `spend` (function, line 71)
  - `filter` (function, line 89)
  - `XPathResult` (class, line 107)
  - `XPathExpression` (class, line 120)
  - `XPathEvaluator` (class, line 121)
  - `constructor` (method, line 109)
  - `#want` (method, line 114)
  - `resultType` (method, line 115)
  - `singleNodeValue` (method, line 116)
  - `iterateNext` (method, line 117)

