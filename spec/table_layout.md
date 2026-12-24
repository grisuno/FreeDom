# table_layout (`tl_`) — anchos de columna de una tabla

Módulo puro: aritmética sobre `double`, sin I/O, sin asignación, sin estado global, reentrante.
Implementa el *automatic table layout* de CSS 2.1 §17.5.2.2 (con el reparto de sobrante de
css-tables-3 §3.9) para el motor de layout del lado confiable. No toca el DOM ni el IPC: el
llamador (`layout_container`) mide las celdas y este módulo decide los anchos.

## Por qué existe

La tabla se maquetaba como un grid sintetizado con dos atajos: columnas = contenido más ancho
**solo** si ninguna celda tenía `colspan`, y la tabla **encogía** siempre a la suma (el atributo
`width` se ignoraba). Hacker News — `<table width="85%">` con una fila de subtexto `colspan=2`
bajo cada titular — caía al reparto en tercios iguales o directamente a flujo.

## Entradas

- `tl_cell { col, span, min_w, max_w, decl_w, pct }` por celda: columna de inicio (0-based),
  columnas que ocupa (≥ 1), ancho mínimo (palabra más larga + bordes), ancho máximo (contenido
  en una línea + bordes), ancho declarado en px del border box (`< 0` = `auto`) y ancho
  declarado en porcentaje de la tabla, en per-mille (`0` = ninguno).
- `ncols` (1..`TL_MAX_COLS`), `gap` (espaciado entre columnas, px), `avail` (ancho del bloque
  contenedor), `table_w` (ancho declarado de la tabla ya resuelto a px, `< 0` = `auto`).

## Salida

`out[ncols]`: ancho usado de cada columna. `tl_columns` devuelve el ancho total de la tabla
(suma de columnas + gaps).

## Reglas (Dado–Cuando–Entonces)

1. **Dado** celdas de una columna (`span == 1`) **entonces** `min[c]`/`max[c]` son el máximo de
   sus `min_w`/`max_w`; un `decl_w ≥ 0` sube `max[c]` a `max(decl_w, min_w)` y marca la columna
   como *dimensionada* (no recibe sobrante mientras exista una columna `auto`).
2. **Dado** una celda con `span > 1` cuyo mínimo (o máximo) supera la suma de las columnas que
   cubre (más los gaps interiores) **entonces** la diferencia se reparte entre esas columnas en
   proporción a su `max` (a partes iguales si todos son 0). Se procesan en orden de `span`
   creciente (§17.5.2.2 paso 3).
3. **Dado** `table_w < 0` (auto) **entonces** el ancho usado es `min(suma max, avail)`, con
   piso en la suma de mínimos: si los mínimos no caben, la tabla **desborda** (regla 6).
4. **Dado** `table_w ≥ 0` **entonces** el ancho usado es `max(table_w, suma min)`.
5. **Reparto** del ancho usado `W` (sin gaps):
   - `W ≥ suma max`: cada columna toma su `max` y el sobrante va a las columnas `auto` en
     proporción a su `max` (a todas, si ninguna es `auto`; a partes iguales si la base es 0).
   - `suma min ≤ W < suma max`: `min[c] + (W − suma min)·(max[c] − min[c])/(suma max − suma min)`.
6. **Dado** una suma de mínimos mayor que el bloque contenedor **entonces** las columnas
   conservan su mínimo y la tabla desborda (CSS 2.1 §17.5.2.2: el min-content es un piso).
   Encogerlas en proporción partía una celda `nowrap` a una letra por línea. El llamador puede
   volver a resolver con mínimos más bajos si los suyos no son fiables.
7. **Columnas en porcentaje** (`width: N%`, el navbox de MediaWiki: etiqueta `1%`, contenido
   `100%`). **Dado** una tabla con ancho declarado **entonces** cada columna con porcentaje
   toma primero `N%` del ancho usado, con piso en su mínimo; los porcentajes se acotan en orden
   de columna para no sumar más de 100 %. El resto va a las demás columnas por la regla 5. Si
   los pisos sobregiran la tabla (o dejan a las demás bajo su mínimo), la diferencia se
   devuelve desde las columnas en porcentaje con holgura sobre su mínimo. Sin columnas `auto`,
   el sobrante se reparte por porcentaje. **Dado** una tabla `auto` **entonces** el porcentaje
   se ignora (no hay ancho del que tomar parte). `tl_intrinsic` lo ignora siempre.

## Altura y alineación vertical (tanda 141)

7. **Contenido de la celda** (CSS 2.1 §17.5.3; `cell_content_align`, lado worker). La celda llena su
   fila; lo que se mueve es su contenido. Orden: `vertical-align` de la celda, su atributo `valign`
   (`ph_parse_valign`, especificidad cero), lo mismo en su fila y su grupo, y `middle` (hoja UA) para
   `<td>`/`<th>`; una celda creada solo por `display:table-cell` empieza arriba. `baseline` se maqueta
   como `top` (límite conocido: no alinea líneas base entre celdas). Viaja en el `align_self` del ítem.
8. **Altura declarada de la tabla** (`tl_fill_rows`, puro). **Dado** una tabla con `height` mayor que
   sus filas **entonces** el sobrante se reparte entre las filas sin altura declarada (entre todas si
   todas la declaran; una celda con `rowspan` no fija ninguna), en proporción a su altura (a partes
   iguales si están vacías), y los espacios no crecen. La `height` de una celda es un mínimo.
9. **Fila anónima** (§17.2.1). Las celdas escritas directamente en una tabla sin ninguna fila
   comparten una sola fila.
10. **Tabla de una celda**: la caja que «comparten» sus celdas es la de la propia celda, así que el
    límite de sus ítems es la caja de la tabla o la primera de más afuera (`box_outside_table`), y la
    medida mínima usa el mismo límite (`cont_bound_box`). Sin eso la etiqueta de reCAPTCHA medía el
    ancho de su contenedor, bajaba de línea y quedaba recortada.

## `table-layout: fixed` y `<col>` (tanda 145c)

- **Dado** `table-layout: fixed` en una tabla de ancho declarado, **entonces** `tl_columns_fixed`
  resuelve las columnas SOLO con la primera fila (CSS 2.1 §17.5.2.1): ancho declarado o porcentaje,
  repartido por igual bajo un `colspan`; las columnas sin declarar se reparten el resto y, si todas
  declaran, el sobrante va en proporción. Ningún contenido se mide ni ensancha. Con `width: auto` es
  la tabla automática, como en Firefox. Viaja en `pv_cont_def.is_table` (`PV_TABLE_FIXED`).
- **Dado** `<col>` con `width` (atributo o CSS, `span` incluido), **entonces** las celdas de la primera
  fila que no declaran ancho toman el de su columna, que es el de su caja de borde (`src/pv_cols.c`).
  El ancho de `<colgroup>` no dimensiona nada, como en Firefox.
- **Dada** una fila (o grupo) con caja propia, **entonces** la caja de cada celda llena igualmente la
  altura de la fila y solo se mueve su contenido (`cell_fills_row`). En GitHub los bordes de las
  celdas cortas quedaban 10 px por debajo de los de la primera.

## Errores / fail-closed

| Entrada | Resultado |
| :-- | :-- |
| `out == NULL`, `ncols == 0`, `ncols > TL_MAX_COLS` | devuelve 0, no escribe |
| `cells == NULL` con `n > 0` | se trata como `n = 0` |
| celda con `col ≥ ncols` | ignorada; `col + span > ncols` se recorta |
| `span < 1` | tratado como 1 |
| ancho no finito o negativo (`NaN`, `±inf`, `< 0` en min/max) | tratado como 0 |
| ancho mayor que `TL_WIDTH_MAX` (1e9 px) | acotado a `TL_WIDTH_MAX` (sumas siempre finitas; hallado por `fuzz-tl`) |
| `max_w < min_w` | `max_w = min_w` |
| `avail` no finito o `< 1` | 1 |
| `gap` no finito o `< 0` | 0 |
| `tl_fill_rows`: puntero nulo, `n = 0`, sin sobrante, número no finito o negativo, `fill_h > TL_WIDTH_MAX` | devuelve `used_h`, no escribe |
| `pct ≤ 0` | sin porcentaje; `pct > 1000` ⇒ 1000 |

Ningún `out[c]` es negativo ni no finito. Coste `O(n · TL_MAX_SPAN_PASSES + n · ncols)`; sin bucles
dependientes de valores (solo de `n` y `ncols`).

## Fuera de alcance

porcentaje en celdas con `colspan`,
`border-collapse`, `height` de `<tr>`, reparto de altura en una
tabla de más filas que una rejilla del motor de cajas, `caption`.

## Sobrante de una celda con `colspan` (tanda 157)

- **Dado** una celda que abarca columnas con `%` declarado, **cuando** pide más de lo que miden, **entonces** el
  sobrante va a las columnas con `%`, en proporción a él; las demás conservan su contenido.
- Pesos que suman menos de `TL_WEIGHT_MIN` px no llevan proporción (reparto igual): uno desnormal la perdía por
  redondeo y las columnas sumaban más que la tabla (`fuzz-tl`).

## Ancho declarado de la tabla (tanda 159)

El ancho que declara una tabla es un **mínimo** (CSS 2.1 §17.5.2): si sus columnas necesitan más, la caja
crece con ellas (`table_grown_w`), en el flujo y en un flotante. `table-layout: fixed` conserva el suyo.
- **DADO** `table{width:100px}` con una celda de 250 px **ENTONCES** la caja mide 252 px con su borde
  (antes se quedaba en 100 y el contenido salía de ella: la ficha de las especies de Wikipedia).
- El min-content de una celda que contiene un flex o una rejilla es el de ese contenedor
  (`box_min_content_w`), no el de su texto a un píxel: dos fotos en fila no se pueden partir.
