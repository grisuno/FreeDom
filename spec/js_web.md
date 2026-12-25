# js_web — interfaces web escritas como scripts del host

`include/js_web.h`, `src/js_web.c`, `src/shims/*.js`, `tests/test_js_web.c`. Prefijo `jwb_`.

## 1. Qué es

Las interfaces que una página moderna espera y que no necesitan código nativo propio viven en
`src/shims/` como JavaScript legible. `tools/gen_shims.c` las embebe al compilar
(`build/js_web_data.c`); `node --check src/shims/x.js` las valida sin el navegador. Se evalúan con
`jn_host_eval` (sin fuente visible) al final de `jd_install`, en el contexto de reserva
(`child_prepare_js`): el coste no cae en la carga de la página.

`kit.js` va primero y deja `__kit` (oculto): constructor ilegal por clave (`KEY`/`guard`), errores
`DOMException`, exposición de clases y miembros con los descriptores de WebIDL.

## 2. Garantías

- **Ninguna capacidad nueva.** Lo que necesita red pasa por el `fetch` gateado de la página
  (`EventSource`, `Cache.add`); sin red concedida, falla igual que ese `fetch`.
- **Lo que pediría un permiso contesta como un usuario que lo rechaza**: `Notification` →
  `denied`, `serviceWorker.register` → `SecurityError`, `wakeLock` → `NotAllowedError`,
  `MediaRecorder` sin códecs, `speechSynthesis` sin voces. No se aleatoriza nada ni se describe la
  máquina.
- **Tiempos**: `performance.*` usa el mismo reloj que `performance.now()` (en milisegundos enteros);
  no añade resolución. `nextHopProtocol` y tamaños de recursos no se informan entre orígenes.
- **Cotas**: XPath, 2·10⁶ pasos y 200 niveles; aplanado de trazados, 200 000 puntos; `URLPattern`,
  4096 caracteres por componente; `Cache`, 1024 entradas; un fragmento comprimido, 64 MiB
  (`JWB_MAX_INFLATE`).

## 3. Capa superior (`top_layer.js`)

Popover API, `<dialog>` modal, `command`/`commandfor`, `popovertarget`, `closedby`, `CloseWatcher`.
El elemento lleva la marca del host `data-fzt` (`p` popover abierto, `m` diálogo modal): de ella
salen `:popover-open` y `:modal` (`css_select`, `css_has`), la regla UA que oculta un popover
cerrado (`hides_itself`) y su caja (`ph_top_layer`). El fondo `::backdrop` se pinta como una capa de
sombra exterior de 8192 px con su color; solo color, sin filtro.

- Dado un `[popover]` cerrado, cuando se pinta, entonces no ocupa sitio.
- Dado un popover `auto` abierto, cuando se pulsa fuera o `Escape`, entonces se cierra y emite
  `beforetoggle` y `toggle`.
- Dado `dialog.showModal()`, entonces queda centrado en la ventana, sobre todo lo demás, con fondo.

Fuera de alcance: un ancestro con contexto de apilamiento propio sigue acotando el orden de pintado.

## 4. Animaciones (`waapi.js`)

`Element.animate`, `KeyframeEffect`, `Animation`, `document.timeline`, `getAnimations`. Interpola
colores, longitudes (con `calc()` si las unidades difieren), números y transformaciones; easings
`cubic-bezier`, `steps`, `linear()`. Escribe sobre el estilo inline y lo restituye al terminar.

## 5. DOM de SVG (`svg_dom.js`)

Interfaz por etiqueta, `SVGAnimatedLength/String/Rect/…`, listas de transformaciones y puntos,
`getBBox`, `getCTM`, `getScreenCTM`, `getTotalLength`, `getPointAtLength`, `isPointInFill/Stroke`.
La geometría sale de los atributos (las curvas se aplanan en 24 tramos: error < 0,1 %).

## 6. XPath (`xpath.js`)

XPath 1.0 completo salvo `namespace::`: `document.evaluate`, `createExpression`, `XPathResult`,
`XPathEvaluator`. Una expresión mal formada es `SyntaxError`; una demasiado cara, `OperationError`.

## 7. Resto (`platform.js`)

`DOMQuad`, `caches` (en memoria), `MediaStream`, `startViewTransition` (sin imagen intermedia),
`trustedTypes`, `setHTML` (lista blanca), `CSS.registerProperty`, `srcObject`,
`requestVideoFrameCallback`, `userActivation`, manejadores de ventana en `<body>`.

## 8. Compresión (`streams.js` + zlib nativo)

`CompressionStream`/`DecompressionStream` (`gzip`, `deflate`, `deflate-raw`) y las dos estrategias de
cola. Dato corrupto, cortado o con bytes de más ⇒ `TypeError`.

## 9. `URLPattern` (`url_pattern.js`)

Sintaxis de grupos (`:n`, `*`, `{}`, `(regex)`, `?*+`) por componente.

## 10. `EventSource` (`event_source.js`)

Una conexión es una petición: los eventos llegan cuando el servidor la cierra, y se reconecta tras
`retry`. Un servidor que nunca cierra no entrega hasta el límite de la petición (abierto: necesita
respuestas por partes en el puente padre-worker).

## 11. `scheduler` (tanda 160)

`postTask(f, {priority, signal, delay})` y `yield()`: una tarea por turno, primero la más urgente y, a igualdad, la más
antigua. `TaskController`/`TaskSignal` cambian la prioridad de lo que espera; `signal` retira la tarea y rechaza con su motivo.

## 12. Miembros sueltos del DOM (`dom_more.js`, tanda 160)

`<meter>` y `<progress>` con sus valores acotados, `HTMLScriptElement.supports`, `<datalist>.options`, `<map>.areas`,
`username`/`password` de un enlace, `getVideoPlaybackQuality` (fotogramas nominales a 30 por segundo: no se expone el
recuento real), ARIA en `ElementInternals` y por referencia a elementos, y `getClientRects()` como `DOMRectList`.
`make api-gaps` compara la superficie entera con la de Firefox.

`Document.replaceChildren`/`moveBefore`, los colores heredados (`bgColor`…), `DOMPointReadOnly` → `DOMPoint` con `toJSON`
y `PermissionStatus` (siempre `denied`). Un documento de `createHTMLDocument` tiene su propio árbol:

- **Dado** ese documento, **cuando** se llama a `appendChild`, `insertBefore`, `removeChild`, `replaceChild`, `append` o
  `replaceChildren`, **entonces** cambia ese documento y nunca el de la página (antes insertaban en la página viva), y un
  segundo elemento raíz es `HierarchyRequestError`.

## 13. Atributos SVG (`svg_attrs.js`, tanda 160)

Una tabla sobre los atributos, sin estado propio: `baseVal`/`animVal` leen y escriben el atributo. Longitudes, números,
enteros, booleanos, listas de números, ángulos y enumerados de filtros, degradados, patrones, máscaras, marcadores,
`stop`, `clipPath` y texto, con sus constantes. `animVal` es siempre `baseVal` (no hay SMIL). Un enumerado fuera de
rango lanza `TypeError`; un índice fuera de una lista, `IndexSizeError`. Las listas `x`/`y`/`dx`/`dy`/`rotate` del texto
y las consultas de carácter (`getStartPositionOfChar`…) no existen: necesitan la fuente, que el worker no tiene.

## 14. Miembros sin motor (`members.js`, tanda 160)

Reflexiones antiguas (`<font>`, `<marquee>`, `<frame>`, tablas), constantes `DOM_VK_*`, alias `moz*` y lo que contesta un
navegador cuando lo que hay detrás no está: `requestPictureInPicture`, `setSinkId`, `ScreenOrientation.lock` rechazan con
el error de Firefox. Nada aquí finge una capacidad: un miembro que no podría cumplir su contrato no se declara.
