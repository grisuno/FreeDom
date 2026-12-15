# `js_event_target` (`jet_`) — `EventTarget`, `AbortSignal` y `AbortController`

`new EventTarget()` era un constructor vacío y los métodos heredados guardaban los listeners bajo el
identificador de un elemento que el objeto no tiene: **todos** los `EventTarget` de una página (y toda
`class X extends EventTarget`) compartían una sola lista. Un evento en uno corría los listeners de
todos los demás. `AbortSignal` entregaba cualquier tipo de evento a todos sus listeners, sin ser un
`EventTarget`, y `addEventListener(…, {signal})` se ignoraba.

## Contrato (DOM 2.7, 3.1, 3.2)
- Dado dos `EventTarget`, cuando se despacha en uno, entonces corren solo los listeners de ese, con
  `this`/`currentTarget`/`target` = ese objeto. Los listeners viven en un `WeakMap` fuera del alcance
  de la página y mueren con el objeto.
- `once`, `capture` (primero los de captura), objeto con `handleEvent`, duplicados ignorados, un
  listener quitado durante el despacho no corre; una excepción se reporta y no corta a los demás.
- `{signal}`: ya abortada ⇒ no se registra; al abortar ⇒ se quita. Vale para cualquier destino
  (elementos, `document`, `window` y objetos).
- `AbortSignal` no se construye (`TypeError`); `abort()` sin razón da `DOMException` `AbortError`;
  abortar dos veces entrega un solo evento; `onabort`; `AbortSignal.abort(razón)`.

Shim sin fuente, instalado tras las interfaces de evento y antes que el DOM.
