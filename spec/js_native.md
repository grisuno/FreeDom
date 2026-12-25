# spec: js_native (`jn_`) — la superficie del host se ve nativa

## Problema

La plataforma web de Freedom (DOM, `fetch`, timers, `navigator`...) esta escrita en buena parte
como shims de JavaScript evaluados antes de la pagina. Un navegador real implementa todo eso en
codigo nativo, y una pagina lo puede comprobar sin ninguna API especial:

| Pregunta de la pagina | Firefox | Freedom antes |
| :-- | :-- | :-- |
| `Function.prototype.toString.call(setTimeout)` | `function setTimeout() {\n    [native code]\n}` | el fuente del shim |
| `String(window)` / `String(document)` / `String(navigator)` | `[object Window]` / `[object HTMLDocument]` / `[object Navigator]` | `[object global]` / `[object Object]` |
| `navigator instanceof Navigator` | `true` | `false` |
| `Object.getOwnPropertyNames(navigator).length` | `0` (todo vive en `Navigator.prototype`) | `20` |
| `'userAgent' in Navigator.prototype` | `true` | `false` |
| `navigator.plugins[0].name` (UA Firefox) | `PDF Viewer` | `Chrome PDF Plugin` |
| `CSS.supports('display','grid')` | `true` | `false` |

Cada fila es una **inconsistencia de identidad**: el UA dice Firefox y el entorno dice "motor
desconocido con polyfills". Es exactamente la senal que usan los desafios de "navegador valido"
(y, mas mundano, la que rompe librerias que detectan nativos con `/\[native code\]/`).
No es evasion: es que la identidad anti-fingerprinting (§7.2, *identidad de red = identidad
anti-fp*) sea coherente tambien por dentro. No agrega ninguna capacidad (ni red, ni disco, ni
geometria).

## Contrato

`int jn_seal(js_context *ctx)` — se llama UNA vez, despues de instalar todos los shims y antes
del primer script de pagina. Idempotente. Devuelve 0 o -1 (contexto NULL / fallo del motor).

`JSValue jn_host_eval(JSContext *c, const char *src, size_t len, const char *name)` (interno,
`src/js_native_internal.h`) — evalua codigo DEL HOST como script global. Toda funcion compilada
dentro de esa llamada no conserva su fuente.

### Dado-Cuando-Entonces

- **Fuente oculto.** Dado un shim evaluado con `jn_host_eval`, cuando la pagina llama
  `Function.prototype.toString` sobre cualquiera de sus funciones (incluidas las clausuras que
  cree despues), entonces obtiene `function NAME() {\n    [native code]\n}`. Dado codigo de
  PAGINA (`js_eval*`), entonces `toString` devuelve su fuente exacto, como siempre.
  El mecanismo es del motor (parche `JS_SetHideSource`, `third_party/quickjs/VERSION.md`): no se
  reemplaza `Function.prototype.toString`, asi que no hay envoltorio que detectar ni lista de
  funciones que mantener.
- **Nombres.** Dado un global/metodo del host definido como funcion anonima
  (`g.setTimeout=function(){}`), cuando se sella, entonces su `name` es la clave bajo la que
  esta publicado (`setTimeout`); un getter se llama `get <clave>`. Solo se nombra una funcion sin
  fuente (del host) y sin nombre propio: una funcion de pagina nunca se toca.
- **Etiquetas.** Dada una interfaz del host (`Window`, `HTMLDocument`, `Navigator`,
  `HTMLDivElement`, ...), cuando se sella, entonces su `prototype[Symbol.toStringTag]` es el
  nombre de la interfaz (no enumerable, configurable, como WebIDL). Los intrinsecos de
  ECMAScript no se tocan (`String({})` sigue siendo `[object Object]`).
- **Singletons.** Dado `navigator`/`screen`/`performance`/`history`/`location`/`crypto`...,
  cuando se sella, entonces `x instanceof Interfaz` es verdadero y `String(x)` es
  `[object Interfaz]`.
- **`navigator`.** Sus campos de identidad son getters de `Navigator.prototype`; el objeto no
  tiene propiedades propias. Los valores siguen siendo los de `anti_fp`/`identity`, y asignarlos
  no los cambia (getter sin setter). La lista de plugins y tipos MIME es la de Firefox
  (5 visores PDF, `application/pdf` + `text/pdf`) y `pdfViewerEnabled` es `true`.
- **`document` (tanda 114).** Como en Firefox, `document` solo tiene `location` como propiedad
  propia; los métodos y atributos (`getElementById`, `querySelector`, `body`, `title`,
  `readyState`, ...) viven en `Document.prototype` (enumerables, configurables; los métodos
  `writable`). Cada miembro del prototipo despacha a la implementación del documento sobre el que
  se invoca (registro privado por documento, `WeakMap`); invocado sobre un objeto que no es un
  documento sellado lanza `TypeError` (como WebIDL). Las claves internas `__*` del host no se
  mueven. Caso real: el integrity probe de hCaptcha envuelve `Document.prototype.querySelector`
  con un `Proxy`; con el prototipo vacío lanzaba y el widget nunca se construía.
- **`CSS.supports`.** `CSS.supports(prop, valor)` y `CSS.supports('(prop: valor)')` responden
  `true` solo si la propiedad es una que el motor implementa (lista cerrada espejo de la cascada)
  y el valor no esta vacio; lo desconocido es `false` (fail-closed: una pagina que cree que algo
  funciona y no funciona se ve peor que una que usa su fallback).

## Forma de error Gecko y claves del host (2026-12-08)

Dado un contexto sellado (`jn_seal` llama `JS_SetGeckoErrors`), cuando la página lanza o
inspecciona un error, entonces lo que ve es la forma de SpiderMonkey: `stack` es un accessor de
`Error.prototype` (no propiedad propia), marcos `nombre@archivo:línea:col` sin código del host,
`fileName`/`lineNumber`/`columnNumber` propios, `InternalError: too much recursion`,
`can't access property "x" of null`, `eval`/`Function` nombrados `"<archivo> line N > eval"`.
Un `<script>` en línea se nombra con la URL de la página y su línea en el documento
(`hp_line_of`, `js_eval_named_at`), como en Firefox. `js_loc_from_stack` lee los dos formatos.

Dado un objeto del host marcado con `__hostHide(obj[,prefijo])` (envoltorios de elementos,
`window`, `document`), cuando la página enumera sus claves propias, entonces las claves privadas
del host (no enumerables y registradas, o con prefijo `_`) no aparecen. No es una capacidad
nueva: solo deja de delatar el motor. `rAF` entrega `performance.now()` del cuadro y
`Event.timeStamp` es el reloj (ya normalizado) de la página al crear el evento — una constante 0
era señal de bot.

## Garantias de seguridad

- Ninguna capacidad nueva: solo cambia como se DESCRIBE lo que ya existe.
- El flag de ocultar fuente es por runtime y `jn_host_eval` lo restaura siempre (tambien ante
  excepcion): codigo de pagina nunca se compila con el flag puesto, y una pagina no puede
  activarlo (no hay API JS).
- El sellado corre antes que cualquier script remoto; no lee nada que la pagina controle.
- Recorrido acotado (profundidad y numero de objetos) para que el costo de arranque sea fijo.

## Fuera de alcance

- Mensajes de error y formato de `Error.stack` identicos a SpiderMonkey.
- `WebAssembly`, WebGL, `AudioContext`: hitos propios. Un desafio que los exija (hCaptcha,
  reCAPTCHA Enterprise, BotGuard) NO se resuelve con este modulo.
- Funciones que un shim cree en tiempo de ejecucion con `new Function`/`eval` (ninguno lo hace).

## Tanda 125

Los campos de los eventos y de los observadores los responden los prototipos (`spec/js_event_model.md`,
`spec/js_idl.md`), no las instancias.

## Tanda 127 — rasgos de motor que ningún ajuste anti-fp cambia

Firefox con `privacy.resistFingerprinting` pasa los mismos controles que Firefox sin él, así que lo que
delata a Freedom no es la normalización sino el **motor**. Medido con una sonda de 96 rasgos contra
Firefox 153 y Firefox-RFP:

- **Longitudes WebIDL:** `src/js_idl_len.inc` (generado por `make idl-lengths`, `tools/idl_lengths.py` desde un volcado de Firefox 153: 254 diferencias) se aplica en `jn_seal`: `setTimeout.length` 1, `createTreeWalker.length` 1, `Blob.length` 0...
- `childNodes`/`querySelectorAll` son un `NodeList` (no un `Array`), `el.style` es `CSSStyleProperties`, `Error.prototype` con el orden de claves de SpiderMonkey, `InstallTrigger` (sin instalar nada), `screen.availLeft/availTop`, `outer*` = `inner*` (como RFP).
- **Abierto (medido):** `navigator` no extensible (Firefox sí lo es), orden `for-in` de `navigator`, `Math` (fdlibm), profundidad de recursión (~4 300 frente a ~21 000), columnas de las pilas, `getComputedStyle` (57 frente a 383 propiedades) y lectura de lienzo.

## Tanda 128 — lo que BotGuard sondea por dentro

BotGuard evalúa, desde su VM, sondas cuyo resultado entra en la atestación. Cada punto se midió
contra Firefox 153 en el mismo Xvfb+weston (sondas `errs.html`, `chain.html`, `cpt.html`, `fap.html`).

- **`EventTarget` compartido:** `addEventListener`/`removeEventListener`/`dispatchEvent` son UNA
  función en `EventTarget.prototype` (`hoist()` en el sello): ni `window`, ni `document`, ni
  `XMLHttpRequestEventTarget` los tienen propios; la implementación del receptor vive en un `WeakMap`.
- **Herencia de interfaces:** `src/js_idl_parent.inc` (`make idl-parents`, `tools/idl_parents.py`,
  volcado de Firefox) se aplica en `jn_seal` (`relink()`): cadena de prototipos y cadena de los
  objetos interfaz (`Object.getPrototypeOf(HTMLDivElement) === HTMLElement`,
  `HTMLVideoElement.prototype` bajo `HTMLMediaElement.prototype`). Se excluyen los constructores de
  ECMAScript (el motor ya los enlaza: `getPrototypeOf(TypeError) === Error`), los constructores con
  nombre (`Audio`/`Image`/`Option`) y las interfaces sobre un builtin (`DOMException`) quedan como
  funciones planas, y un alias (`DOMMatrix = DOMMatrixReadOnly`) no se enlaza consigo mismo.
- **`canPlayType`** es una sola función en `HTMLMediaElement.prototype` (antes una copia propia por
  elemento: `el.canPlayType !== HTMLMediaElement.prototype.canPlayType`) y responde la tabla de
  Firefox en Linux: un contenedor solo es `maybe`, `probably` solo si todos los códecs listados se
  decodifican; HLS, MPEG-TS y Ogg vídeo son `""` (los reproductores toman la ruta MSE, que existe).
- **Documentos creados:** `createHTMLDocument` (y el documento de un iframe en blanco) heredan de
  `Document.prototype`; lo que no poseen ejecuta la implementación del documento de la página
  (`createEvent`, sondeado por BotGuard a través de la ventana de un iframe en blanco).
- **Llamada entre realms:** un método de interfaz llamado con un objeto de otro realm (la ventana
  de un frame) despacha por el miembro del propio objeto, como el chequeo de marca de Firefox.
- **Mensajes de error SpiderMonkey** (parche de QuickJS, solo en modo gecko): un descompilador
  simbólico del bytecode nombra el operando que falla (`can't access property "y", z9p3 is undefined`,
  `o.f is not a function`, `5 is not a constructor`); y los textos fijos de SpiderMonkey para
  literales sin cerrar, `radix`, `precision N out of range`, `reduce of empty array with no initial
  value`, `repeat count`, `malformed URI sequence`, conversiones de símbolo/BigInt, `expected
  expression, got X`, `function statement requires a name` y `Function.prototype.apply/call/bind/
  toString called on incompatible <tipo o clase>`.
- **Resultado:** las sondas de BotGuard dan lo mismo que en Firefox, la atestación crece (952 →
  2 457 bytes) y lleva su clave ECDH (WebCrypto, `spec/webcrypto.md`), pero Google sigue devolviendo
  `/signin/rejected`; Firefox (también con `resistFingerprinting`) pasa. Sin verificar con una cuenta
  real.
- **Abierto (medido):** mensajes de sintaxis (`unexpected token: identifier`, `redeclaration of let`),
  `JSON.parse`, `Reflect`/`Proxy`, `structuredClone`/`atob`; `querySelector('[')` devuelve `null` en
  vez de lanzar `SyntaxError`; la ventana de un iframe en blanco comparte las interfaces del padre
  (`W.HTMLMediaElement === HTMLMediaElement`, falso en Firefox); `ScreenOrientation` sin padre.

## Estáticas heredadas de `RegExp` (tanda 145c)

`RegExp.$1`…`$9`, `input`/`$_`, `lastMatch`/`$&`, `lastParen`/`$+`, `leftContext`/`` $` `` y
`rightContext`/`$'` reflejan la última coincidencia, como en todo navegador (jQuery Migrate de
MediaWiki lee `RegExp.$1`). Solo las escribe el código de la página: una coincidencia hecha por el
código del host no se registra, o la página vería el interior del navegador.

## `Function()` es una sola función (2026-12-25)

**Dado** un cuerpo que cierra la función (`Function("}); f(); ({")`), **entonces** es `SyntaxError` y `f` no corre
(ECMA-262 §20.2.1.1.1). Parche `JS_EVAL_FLAG_ONE_FUNCTION`, `third_party/quickjs/VERSION.md`.
