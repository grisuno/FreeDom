# spec: js_navigation (`jnv_`) — `window.navigation` (tanda 160)

## Por qué

Los enrutadores de las aplicaciones de una página usan la Navigation API donde existe (Firefox 147+). Sin ella, la
página detecta un motor que no es el que dice su `User-Agent` y cae a su camino antiguo.

## Contrato

- `navigation` es un objeto único por página, con `entries()`, `currentEntry`, `canGoBack`, `canGoForward`,
  `transition`, `activation` (la entrada con que se abrió, `from` nulo), `navigate()`, `reload()`, `traverseTo()`, `back()`, `forward()` y
  `updateCurrentEntry()`. Sus entradas son **las del documento** (`js_location`): las de otros documentos no se ven, y
  son la misma lista que `history`.
- **Antes** de moverse, la página recibe `navigate`: por `pushState`/`replaceState`, `location`, `navigate()`,
  `reload()`, Atrás/Adelante dentro del documento y el clic en un enlace que se queda en esta ventana. `preventDefault()`
  lo cancela (Atrás/Adelante solo si lo pidió un script: con el botón, la ventana ya se movió). `intercept({handler})` lo convierte en una navegación del
  mismo documento: la dirección cambia al instante, corren los manejadores y acaba en `navigatesuccess` o
  `navigateerror`. `precommitHandler` retrasa el cambio de dirección hasta que acaba.
- Solo se intercepta lo que `history.pushState` aceptaría: mismo origen. Para otro origen `canIntercept` es `false` e
  `intercept()` lanza `SecurityError`.
- Una navegación nueva aborta la que estaba en curso (`signal`, `AbortError`).
- `currententrychange` tras cada cambio; `dispose` en cada entrada que se pierde.

## Seguridad

No hay capacidad nueva: salir de la página sigue siendo una petición anotada que el padre juzga con `ln_resolve`. Los
estados se clonan; las claves de las entradas son aleatorias por página y no salen de ella.

## Fuera de alcance

Entradas de otros documentos del mismo origen, `downloadRequest`, restaurar foco y desplazamiento al interceptar
(`focusReset`, `scroll`), envíos de formulario (`formData`) y el evento de un `#fragmento` que inicia el propio
navegador (barra de direcciones).
