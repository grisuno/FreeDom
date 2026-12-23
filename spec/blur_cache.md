# spec: blur_cache (`bbc_`) — desenfoques ARGB retenidos entre cuadros

`filter: blur()` y `backdrop-filter` desenfocan en cada cuadro los mismos píxeles: en la portada de
Reddit (cada foto lleva detrás una copia desenfocada) eran el 60 % del pintado con la página quieta.

**Módulo puro** (`src/blur_cache.c`): sin Cairo, sin E/S, sin estado global. Un dueño (la ventana).

- `bbc_blur(c, px, w, h, stride, sigma)` — DADO un rectángulo ARGB premultiplicado, CUANDO los mismos
  `w*h` píxeles se desenfocaron antes con la misma sigma, ENTONCES escribe el resultado retenido; si no,
  desenfoca (`bb_blur_a8`, canal a canal) y lo retiene. El acierto compara **todos** los píxeles de
  entrada: no hay hash, así que no hay acierto falso. `c == NULL`: desenfoca sin retener.
- Devuelve 1 si `px` quedó desenfocado, 0 si no había nada que hacer (sigma ≤ 0), −1 con argumentos
  inválidos, sin memoria o sobre `BB_MAX_PIXELS` (`px` intacto).
- Presupuesto en bytes (entrada + salida) y en entradas; se desaloja la menos usada. Lo que no cabe en el
  presupuesto se desenfoca sin retenerse.
- El relleno de cada fila (`stride > 4*w`) no se lee ni se escribe.

**Oráculo:** `fuzz-bbc` compara cada llamada con un desenfoque directo, con entradas que se repiten y
que difieren en un solo byte.
