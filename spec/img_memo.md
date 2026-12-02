# img_memo — imágenes decodificadas que se reutilizan entre repintados (`imc_`)

## Propósito

Un iframe vivo se pinta desde su propio documento cada vez que su vista cambia
(`spec/frame_broker.md` §5). Con un lienzo animado (el desafío de hCaptcha) eso ocurre decenas de
veces por segundo, y cada repintado volvía a pedir al caché HTTP y a decodificar en el worker
TODAS las imágenes del frame. `img_memo` retiene las superficies ya decodificadas de la página,
por URL, con cota de entradas y de bytes (LRU).

## Contrato

- Módulo puro: sin I/O ni Cairo; guarda valores opacos con su liberador (el pintor guarda
  `cairo_surface_t*` con su referencia).
- `imc_get(key)` devuelve el valor prestado y lo marca como reciente, o NULL.
- `imc_put(key, valor, w, h, bytes)` toma la propiedad del valor; una clave repetida sustituye la
  anterior (liberada); pasado `max_entries` o `max_bytes` se expulsa lo menos reciente. Un valor
  que por sí solo excede `max_bytes`, o una clave vacía o más larga que `IMC_KEY_MAX`, se rechaza
  (y se libera).
- `imc_clear` vacía; `imc_free` libera todo. Nunca hay dos dueños: cada valor se libera una vez.
- El dueño (la ventana) la vacía al cambiar de documento: la caché es de UNA página.

## Garantías

Acotado (`FC_FRAME_IMG_MEMO_ENTRIES`, `FC_FRAME_IMG_MEMO_BYTES`), sin estado global, reentrante.
No cambia QUÉ se pide: una imagen solo se reutiliza bajo su URL exacta, ya aprobada por la misma
política que la pidió la primera vez.

## Dado-Cuando-Entonces

- Dado `put("a")`, `get("a")` lo devuelve; `get("b")` es NULL.
- Dado el tope de entradas, el `put` siguiente expulsa la menos reciente (un `get` la refresca).
- Dado el tope de bytes, se expulsa hasta caber; un valor mayor que el tope se rechaza y se libera.
- Dado `put` de una clave existente, el valor viejo se libera una vez.
