# js_console — la consola de la página (Console Standard)

Módulo `jcn_` (`src/js_console.c`). Todo lo que la página escribe en `console` llega a Freebug con el texto que
daría la consola de Firefox y con **el archivo, la línea y la columna de la llamada**.

## Contrato

- **DADO** `console.log('%s has %d%%', 'A', 3.7)` **ENTONCES** la entrada es `A has 3%` (sustituciones
  `%s %d %i %f %o %O %c %%`; `%c` no escribe nada).
- **DADO** un objeto **ENTONCES** se ve su forma, no su `toString`: `Object { a: 1 }`, `Array(3) [ 1, "x", null ]`,
  `Map(1) { "k" → 1 }`, `function f()`, `class A`, `<div#id.clase>`. Tres niveles de profundidad, con topes; un ciclo
  se marca con `↺`.
- **DADO** un `Error` **ENTONCES** salen su nombre, su mensaje, su pila sin los marcos del navegador y su `cause`.
- `group`/`groupEnd` sangran; `count`, `countReset`, `time`, `timeLog`, `timeEnd`, `assert`, `trace`, `dir`, `dirxml`
  y `table` hacen lo de la norma; `time` usa el reloj normalizado de la página.
- El sitio de una entrada es el primer marco de la pila que no es del navegador (`<…>`); el de un error sin capturar
  es donde se lanzó (`__conError`), y ese mismo sitio reciben `window.onerror` y `ErrorEvent` (`__conWhere`).

## Privacidad

Mostrar un valor **no ejecuta código de la página**: ni getters, ni `toString`/`toJSON`, ni trampas de un `Proxy`.
Una página que pone un getter en un objeto y lo escribe en la consola para saber si alguien la mira no ve nada.
Un getter se muestra como `Getter`.

## Fuera de alcance

Expandir un objeto ya escrito (la entrada es texto: no retiene nada del montón de la página) y los estilos de `%c`.
