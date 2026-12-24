# canvas_text — texto de un `<canvas>`

> `src/canvas_text.c` (`cvt_`, lado confiable) y `src/canvas_text_wire.c` (`cvt_req_ok`, `cvt_check`: puros, los usa el worker). Puente JS: `js_canvas`. Norma: HTML §4.12.5.1.10–14.

## 1. Reparto

El worker confinado nunca toca una fuente (`spec/text_shape.md`: el shaping es del lado confiable). `fillText`/`strokeText`/`measureText` mandan al padre fuente y texto (`TAG_TEXT`), y el padre contesta **medidas y contornos**: una lista de segmentos (mover, línea, cuadrática, cúbica, cerrar) que el worker rellena o traza él mismo con su pintura, su recorte y su transformación.

## 2. Contrato

| Función | Hace |
| :-- | :-- |
| `cvt_req_ok(q)` | Tamaño en 0,1–2048 px, familia ≤ 512 bytes, texto ≤ 8192, `letter_spacing` finito y acotado |
| `cvt_layout(q, familia, texto, &m, &path)` | Da forma con las fuentes locales y sus sustitutas; `outline 0` = solo medidas |
| `cvt_check(path, n)` | 1 si es una lista bien formada de `n` flotantes: cada código con sus puntos, todo finito |

- El padre comprueba la petición (viene de un worker) y el worker comprueba la respuesta antes de dibujarla.
- Un contorno se limita a `CVT_MAX_PATH` flotantes; si no cabe, no se dibuja nada.
- Las caras son propias, tras un cerrojo: no las del pintor de la ventana.

## 3. Privacidad

Solo una página allow∩js tiene texto en el lienzo; para las demás `measureText` da el valor fijo de siempre. Los píxeles pasan por el mismo envenenamiento por origen que todo `getImageData`/`toDataURL` (`spec/js_canvas.md`), y la rejilla de los contornos no lleva *hinting* del sistema.

## 4. Fuera de alcance

Webfonts de la página y emoji en color dentro del lienzo (se usa la fuente local que les corresponda).

## 5. Pruebas

`tests/test_canvas_text.c`; `make fuzz-cvt`: `cvt_check` contra un segundo lector escrito aparte, y `cvt_layout` con texto UTF-8 arbitrario, cuyo contorno debe pasar siempre `cvt_check`.
