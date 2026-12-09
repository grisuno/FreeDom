# js_canvas — `<canvas>` 2D e imágenes para el script (`jc_`)

## Propósito

El puente entre el JS de la página y `canvas2d` (`spec/canvas2d.md`), más la carga real de
imágenes desde el script. Sin esto el desafío de hCaptcha (medido en la ventana real) creaba
11 `new Image()`, les ponía `src`/`crossOrigin`/`onload` y esperaba un `load` que nunca
llegaba; por eso nunca llamaba a `drawImage` y el panel quedaba vacío.

## 1. Contexto 2D (toda página con JS)

`canvas.getContext('2d')` devuelve un `CanvasRenderingContext2D` real (misma identidad en
cada llamada, `instanceof` correcto, métodos en el prototipo, `[native code]`), respaldado por
un lienzo `c2d` del tamaño del `<canvas>`. Asignar `width`/`height` lo borra y reinicia el
estado. Los getters devuelven lo normalizado (`fillStyle` = `#rrggbb`/`rgba(…)`; un color
inválido no cambia nada). `CanvasGradient` real (`addColorStop` valida, un color inválido
lanza `SyntaxError`), `Path2D` (registro de operaciones reproducido en el lienzo sin tocar
el trazado actual), `roundRect`, `getImageData`/`putImageData`/`createImageData` con
`ImageData`, `drawImage` de `<img>` cargada, de otro `<canvas>` y de `ImageBitmap`,
`createImageBitmap` (imagen, lienzo, `ImageData`, `Blob`), `toDataURL` (PNG del lienzo).

`getImageData`/`toDataURL` pasan por el envenenamiento por origen de siempre
(`__fpCanvas.readback`, `je_install_canvas`); en un host de confianza la clave es exacta.
`measureText` sigue siendo determinista (anchura por longitud: sin métrica de fuente que
filtrar) y `fillText`/`strokeText` no pintan (el worker no tiene fuentes).

**Presupuesto:** un lienzo ≤ `FC_CANVAS_MAX_PIXELS`; todos los vivos de un worker ≤
`FC_CANVAS_TOTAL_BYTES` y ≤ `FC_CANVAS_MAX_LIVE`. Pasado el presupuesto el lienzo es 0×0
(dibujar no hace nada; la página sigue). El recolector libera el lienzo con su contexto.

## 2. Imágenes cargadas por el script (solo allow∩js)

Un `<img>` cuyo `src` asigna el script (propiedad o `setAttribute`), o cuyo estado consulta
(`decode()`, un listener `load`/`error`, `onload`/`onerror`) se pide por el MISMO `fetch`
gateado por el padre que usa la página (toda la política de red se re-aplica allí; el worker
no toca sockets) y se decodifica en el worker (`img_decode`, SVG por `svg_raster`). `data:`
se decodifica en el worker sin red (`du_decode`); `blob:` sale del registro de
`URL.createObjectURL`. Al terminar: `complete`, `naturalWidth`/`naturalHeight`,
`currentSrc`, evento `load` (o `error`) en una tarea, `decode()` se resuelve/rechaza.
Reasignar `src` cancela la carga anterior (generación). Las imágenes que solo pone el parser
no se piden dos veces: el padre ya las pinta; se piden si el script las mira.
Presupuesto: `FC_JS_IMAGE_BYTES` de píxeles decodificados vivos; pasado, `error`.

Fuera de allow∩js no hay `fetch`, así que no hay carga: `complete` es `true` y `naturalWidth`
0, como antes. No hay *taint* de origen cruzado (no hay CORS por construcción: el host de
confianza recibe todo, `spec/js_dom.md`).

## 3. Cambios y repintado

Cada operación que puede cambiar píxeles marca el lienzo. Tras cada tarea (tick, evento,
mensaje), si algún lienzo cambió, el worker mueve la generación del documento
(`dom_note_repaint`) para que un tick perezoso no responda «sin cambios» con píxeles nuevos.

## 4. Pintado en la ventana

Con JS, `<canvas>` es un elemento reemplazado (HTML §4.12.5: con scripting, su contenido de
respaldo no se pinta). `page_view` lo emite como `PV_IMAGE` con `src = freedom-canvas:<id>`
(id = handle vivo del nodo) y tamaño intrínseco `width`×`height` (300×150 por defecto), con
la misma cascada de tamaño que un `<img>`. Tras derivar la vista el worker adjunta los
píxeles de cada lienzo emitido (`pv_view.canvas`, ≤ `FC_CANVAS_VIEW_BYTES` por vista); viajan
en el códec IPC de la vista, `rd_build` los copia al documento y el pintor los usa como la
superficie de ese `PV_IMAGE` (sin red: el esquema interno no se resuelve ni se pide nunca,
como `freedom-frame:`). Un lienzo sin píxeles no pinta nada (ni marcador ni `alt`). Vale
igual dentro de un iframe vivo (su vista lleva sus lienzos).

## Dado-Cuando-Entonces

- Dada una página con JS, cuando dibuja un rectángulo rojo en un `<canvas>`, entonces la vista
  lleva un `PV_IMAGE` `freedom-canvas:` con los píxeles rojos y `getImageData` los devuelve.
- Dado un host de confianza, cuando el script hace `new Image(); i.onload=…; i.src=URL`,
  entonces el padre recibe UN fetch de URL, `onload` corre con `naturalWidth` correcto y
  `drawImage(i,…)` pinta sus píxeles.
- Dado un `data:` PNG, carga sin fetch. Dados bytes que no son imagen, `onerror`.
- Dado un host sin confianza, `new Image` no pide nada.
- Dado un tick que solo dibujó en un lienzo, el padre recibe vista nueva (no «sin cambios»).
- Dado `canvas.width = 10`, el lienzo queda transparente y `fillStyle` vuelve a `#000000`.
