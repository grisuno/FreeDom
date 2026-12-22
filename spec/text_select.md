# text_select (`txs_`) — seleccionar y copiar texto de la página

Módulo puro: `include/text_select.h`, `src/text_select.c`. Sin I/O, sin estado global. La ventana
(`gui/bui_textsel.c`) solo le da los bloques del documento y las piezas pintadas.

## Modelo

- Un **bloque** (`txs_block`) es el texto de un `rd_block` en orden de documento: `brk` (empieza
  línea), `pre` (sus blancos cuentan), `skip` (no se selecciona: `user-select: none`, oculto, control).
- Una **posición** es `(bloque, byte)`; una selección, dos posiciones (`anchor`, `focus`) en cualquier
  orden. El orden es el del documento, no el de la pantalla (Firefox).
- Una **pieza** (`txs_piece`) es un fragmento pintado: rectángulo, línea que lo contiene (`cx0..cx1`),
  capa, y su tramo `(bloque, off, len)`.

## Funciones

| Función | Contrato |
| :-- | :-- |
| `txs_order(sel, *s, *e)` | extremos ordenados; 1 si hay algo entre ellos |
| `txs_nearest(piezas, n, x, y)` | la pieza del clic: menor distancia a la línea (`dcx + dy`), luego la capa más alta, luego la más cercana en x; `(size_t)-1` si no hay |
| `txs_word(b, n, pos, *s, *e)` | la palabra (o el blanco, o el signo) bajo `pos`; no cruza un `brk` ni un `skip` |
| `txs_para(b, n, pos, *s, *e)` | del `brk` anterior al siguiente |
| `txs_all(b, n, *s, *e)` | todo lo seleccionable |
| `txs_text(b, n, s, e, out, cap)` | texto plano; devuelve los bytes que hacen falta (sin NUL) |
| `txs_rebase(b, n, texto, nodo, *s, *e)` | la misma selección en el documento re-derivado, o 0 |

Texto plano: un `brk` entre dos trozos con texto es `\n`; los blancos fuera de `pre` se pliegan a uno
y no abren ni cierran línea; un `skip` no aporta nada. Un final a mitad de un carácter UTF-8 se baja a
su principio.

`txs_rebase`: una página viva re-deriva su vista en cada mutación y los bloques son otros. Se prueba
primero el mismo sitio y luego los bloques del mismo elemento (`node`), como mucho `TXS_REBASE_MAX`;
vale solo si el texto es exactamente el mismo. Si no, la selección se pierde.

## Fallos

Punteros nulos o posiciones fuera de rango: 0 / `(size_t)-1` / posiciones acotadas. Nunca lee fuera de
`text[0..len)`.

## Dado-Cuando-Entonces

- **Dado** `"Hello "`, `"big"`, `"  world"` en una línea **cuando** copio todo **entonces** `Hello big world`.
- **Dado** dos párrafos **cuando** copio de la mitad de uno a la mitad del otro **entonces** `\n` entre ellos.
- **Dado** un `skip` en medio **cuando** copio **entonces** no aparece y no deja dos blancos.
- **Dado** un `<pre>` **cuando** copio **entonces** su sangría se conserva.
- **Dado** `foo-bar, baz` **cuando** hago doble clic en `bar` **entonces** `bar`; `año` entero en `año`;
  y `Hel<b>lo</b>` es una sola palabra.
- **Dado** un clic en el hueco entre dos párrafos junto a una columna lateral **entonces** la pieza es
  la del párrafo, no la de la columna.
- **Dado** un bloque insertado antes **cuando** se re-deriva **entonces** la selección sigue en su texto.

## En la ventana (`gui/bui_textsel.c`)

- Arrastrar selecciona; doble clic, la palabra; triple, el párrafo; `Shift`+clic extiende; `Ctrl+A`
  todo; `Ctrl+C` copia (sin selección ni campo, la dirección de la página, como antes). Arrastrar más
  allá del borde desplaza la página. Un enlace, un control o un `mousedown` cancelado por la página no
  empiezan una selección.
- El resaltado se pinta detrás de los glifos, solo en la ventana, nunca en PNG/PDF.
- Con JS, al soltar, la página la ve por `getSelection()` y `selectionchange` (`hostselection`): viaja
  el texto y hasta 32 caracteres anteriores; el worker busca sus nodos y nunca recibe geometría.

Fuera de alcance: seleccionar dentro de un iframe, texto en cajas con `transform`, `::selection`,
extender con el teclado, portapapeles HTML, la selección primaria de X11, y que un `select()`/`addRange`
de la página se vea pintado.
