# js_dynscript — los `<script>` que inserta un script (HTML §4.12.1)

Módulo `jds_` (`src/js_dynscript.c`). Es la base de todo cargador diferido (webpack, Next, analítica).

- **DADO** un script insertado con `const A = 1` **ENTONCES** otro script posterior ve `A`: cada uno es un programa
  propio (`JS_EVAL_TYPE_GLOBAL`), no un `eval` indirecto, que se quedaba sus `let`/`const`/`class`.
- **DADO** `s.onload = f` **ENTONCES** `f` corre **una** vez. La ranura `on<tipo>` es un oyente más de
  `dispatchEvent`; llamarla además aparte ejecutaba dos veces cada `onload` y cada `onerror`.
- **DADO** un script que resuelve una promesa **ENTONCES** su continuación ve `document.currentScript` en ese
  elemento: el punto de control de microtareas ocurre dentro de «execute the script element» (también en los scripts
  del parser). Uno en línea insertado por otro script no tiene punto de control: hay código debajo en la pila.
- Un error lleva la dirección del script; uno en línea, `página line N > scriptElement`, como en Firefox.
- `type=module` con texto se ejecuta como módulo de la página; `import.meta.url` es la dirección de la página.
- La red es la de siempre: el padre aplica la política; solo un tipo MIME de JavaScript se ejecuta.

**Diferencia deliberada:** los errores de un script de otro origen no se ocultan a la página como `Script error.`

## Scripts del parser (tanda 160)

`jds_parser_done(ctx, src, ok)`: el `<script src>` que puso el parser también es un elemento con eventos.
Tras ejecutarse recibe `load`; si no se pudo descargar, `error` (HTML §4.12.1.1). Sin esto un cargador
que espera `onload` de un script del documento no arrancaba nunca.
