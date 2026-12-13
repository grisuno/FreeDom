# `js_event_model` (`jev_`) — las interfaces de evento

Los eventos del host llevaban sus campos como propiedades propias: cualquier página los veía
(`Object.keys(ev)`) y podía reescribirlos. En un navegador un evento posee **una** propiedad,
`isTrusted`, y lo demás lo responden los prototipos.

Shim sin fuente, instalado antes que cualquier otro del DOM.

## Contrato
- Los campos viven en un `WeakMap` que la página no alcanza; `Event` y sus subclases los responden con
  accesores de solo lectura. Asignar `ev.target` no cambia nada.
- `isTrusted` es `true` solo en eventos creados por el host (`__hostEvent`); `new Event()` y
  `el.click()` dan `false`.
- El host escribe por `__evSet` y lee por `__evState`; ninguno es visible para la página.
- `document.createEvent` + `init*Event` siguen el mismo camino (`__mkLegacyEvent`).

Fuera de alcance: tipos de evento que Freedom no emite (gamepad, MIDI, VR).
