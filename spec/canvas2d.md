# canvas2d — el lienzo 2D de `<canvas>` con Cairo, dentro del worker (`c2d_`)

## Propósito

Hasta la tanda 114 `getContext('2d')` devolvía un objeto con casi todo inerte: solo
`fillRect`/`clearRect` tocaban un búfer en JS y **nada se pintaba nunca** en la página. El
desafío de hCaptcha (medido en la ventana real: 8 lienzos, `arc`/`bezierCurveTo`/`fill`/
`stroke`/`getImageData`, e imágenes que espera con `onload` para `drawImage`) salía como un
panel vacío.

`canvas2d` es el motor de un lienzo: una superficie Cairo ARGB32 premultiplicada más el
estado del contexto 2D de HTML §4.12.5. Corre **dentro del worker confinado** (Cairo ya está
ahí para `svg_raster`); no hace I/O, no abre fuentes ni archivos, no conoce JS. El puente JS
es `js_canvas` (`spec/js_canvas.md`); el pintado en la ventana viaja con la vista
(`pv_view.canvas`, `spec/js_canvas.md` §4).

## Contrato

- `c2d_new(w, h)` crea un lienzo transparente. `w·h ≤ C2D_MAX_PIXELS` (`FC_CANVAS_MAX_PIXELS`)
  y cada lado ≤ `C2D_MAX_SIDE`; un lado 0 es un lienzo vacío válido (todas las operaciones de
  dibujo son no-ops, `getImageData` devuelve transparente).
- `c2d_resize` = asignar `width`/`height` (HTML: el lienzo se borra y el estado vuelve al
  inicial, también con el mismo tamaño).
- **Estado:** `save`/`restore` (pila ≤ `C2D_MAX_STATE`, un `restore` sin `save` no hace nada),
  transformación afín, `globalAlpha` ∈ [0,1], `globalCompositeOperation` (los 26 valores de
  Compositing 1 → operador Cairo), `lineWidth`/`lineCap`/`lineJoin`/`miterLimit`, `setLineDash`
  (≤ `C2D_MAX_DASH`, negativos o no finitos ⇒ se ignora la llamada), estilo de relleno y de
  trazo (color, degradado lineal/radial con ≤ `C2D_MAX_STOPS` paradas), `imageSmoothingEnabled`.
- **Trazado:** `beginPath`, `moveTo`, `lineTo`, `closePath`, `quadraticCurveTo`,
  `bezierCurveTo`, `arc`, `arcTo`, `ellipse`, `rect`; los puntos se transforman con la matriz
  vigente AL añadirlos (como Cairo y como HTML). `fill(evenodd)`, `stroke`, `clip(evenodd)`
  conservan el trazado. `isPointInPath`.
- **Rectángulos:** `fillRect`, `strokeRect`, `clearRect` (no tocan el trazado actual).
- **Imágenes:** `drawImage` de un mapa ARGB32 premultiplicado (imagen decodificada u otro
  lienzo) con rectángulo de origen y destino; `getImageData` (RGBA **no** premultiplicado, lo
  que cae fuera del lienzo es transparente), `putImageData` (ignora transformación, alfa y
  composición, como HTML).
- **Texto:** fuera de alcance. El worker no tiene fuentes; `fillText`/`strokeText` no pintan.
- **Argumentos no finitos** (NaN/±Inf) ⇒ la operación se ignora (HTML lo exige para casi
  todas). Ningún argumento remoto puede producir una asignación sin cota: los tamaños se
  validan antes de crear superficies y los rectángulos se recortan al lienzo.
- `c2d_pixels` expone la superficie (premultiplicada) para la instantánea que viaja al padre.

## Colores

`c2d_parse_color` acepta lo que el parser de la cascada (`cv_parse_color_t7`) entiende y
recupera el alfa EXACTO de `rgba()`/`hsla()`/`#rgba`/`#rrggbbaa`/sintaxis con `/` (la cascada
lo guarda en 7 bits). `transparent` es negro transparente; `currentColor` es negro (el color
del elemento `<canvas>` sin estilo). Un color inválido deja el estilo anterior (HTML).
`c2d_serialize_color` da la forma de HTML §4.12.5.1.3: `#rrggbb` si es opaco, si no
`rgba(r, g, b, a)`.

## Garantías de seguridad

- Sin I/O, sin estado global, reentrante; cada lienzo tiene un único dueño (`c2d_free`).
- Toda superficie tiene cota de píxeles; el llamador (`js_canvas`) lleva además un
  presupuesto TOTAL por worker.
- Readback: `getImageData` devuelve los bytes tal cual; el envenenamiento anti-fp por origen
  lo aplica el puente JS con la misma clave que siempre (`je_install_canvas`).

## Dado-Cuando-Entonces

- Dado un lienzo 10×10, cuando `fillStyle='#ff0000'; fillRect(0,0,5,5)`, entonces
  `getImageData(0,0,1,1)` es `[255,0,0,255]` y `(7,7)` es `[0,0,0,0]`.
- Dado `globalAlpha=0.5`, cuando se rellena de azul, entonces el píxel no premultiplicado es
  `[0,0,255,128]` (±1).
- Dado `beginPath(); arc(5,5,4,0,2π); fill()`, entonces el centro está pintado y la esquina no.
- Dado `translate(5,5)` y `fillRect(0,0,1,1)`, entonces se pinta `(5,5)`.
- Dado `save(); fillStyle='red'; restore()`, entonces `fillStyle` vuelve a `#000000`.
- Dado `clip()` a un rectángulo, cuando se rellena todo, solo cambia el rectángulo.
- Dado un mapa 2×2 rojo, cuando `drawImage(img, 0,0, 4,4)`, entonces `(3,3)` es rojo.
- Dado `putImageData` con alfa 0, entonces sustituye (no compone) los píxeles.
- Dado un tamaño `w·h > C2D_MAX_PIXELS`, `c2d_new` falla (`C2D_ERR_TOO_BIG`).
- Dado `fillRect(NaN, …)`, nada cambia.
- Dado `resize` al mismo tamaño, el lienzo queda transparente y el estado inicial.

## Fuera de alcance

Texto, `createPattern` (se acepta y pinta como transparente), sombras (`shadow*` se guardan
para el getter y no se pintan), `filter`, `Path2D` con trazados SVG, `ImageBitmap` con
opciones de recorte/redimensionado, `OffscreenCanvas`, WebGL.

## Recortes acotados (tanda 116)
Cairo guarda cada `clip()` no rectangular y los interseca todos en cada pintado: 43 recortes de
elipses enormes hacían correr el teselador minutos (hallado por `fuzz-c2d`). Un estado acumula como
mucho `C2D_MAX_CLIPS` (16) recortes y `C2D_MAX_CLIP_DATA` (65536 entradas de trazado); pasado
cualquiera, el recorte queda **vacío** hasta `restore()` (falla cerrado: no se pinta más) y el
trazado actual se conserva. Test: `test_path_work_is_bounded` (la secuencia exacta del hallazgo,
con `alarm`).
