# grid_tracks — columnas de grilla dimensionadas por su contenido

> Módulo puro `gtk_` (`include/grid_tracks.h`, `src/grid_tracks.c`), CSS Grid 1 §11.3–11.8. Lo
> alimenta `gui/bui_minsize.c` (`grid_solve_columns`, `grid_intrinsic_w`), que mide los ítems.

## Problema

El login de lobste.rs (`grid-template-columns: minmax(10rem, min-content) 1fr`) no mostraba sus
campos: `min-content` viaja como un centinela por encima de `CSS_LEN_MAX` y el solver lo leía como
100 001 px, así que la segunda columna medía cero. El módulo ya existía y nadie lo llamaba.

## Entradas

- `track[i]`: máximo de la pista. `0` auto, `> 0` px, `< 0` fr × 100, `CSS_TRACK_MIN_CONTENT`,
  `CSS_TRACK_MAX_CONTENT`, `CSS_TRACK_PCT + por mil`.
- `minv[i]`: mínimo de `minmax()`. `0` ninguno, `N > 0` = N−1 px, `CSS_TMIN_*`; o, junto a una
  pista en `%`, `CSS_TMIN_CALC + N`: la mitad en px de `calc(P% + Npx)`.
- Por ítem: pista, `span`, contribución min-content y max-content (px exteriores) y si su mínimo
  automático es cero (`scrolls`: contenedor de scroll o `min-width:0`).
- Modo: ancho definido (`GTK_FIT`) o el tamaño intrínseco de la propia grilla.

`gtk_needs` dice qué contribuciones se van a leer: medir es lo caro.

## Pistas implícitas

`grid-auto-columns` (una sola pista) se codifica igual y viaja en `pv_cont_def.auto_col`/`auto_col_min`;
la usan las columnas que ninguna plantilla nombra. Una lista de varias sigue siendo una baja visible.
Con `grid-auto-flow: column` hay `ceil(ítems / filas)` columnas y se llena de arriba abajo
(`grid_flow_columns`), salvo que algún ítem se coloque o abarque.
El descriptor lleva `PV_GRID_TRACKS` pistas: una plantilla más larga sigue con la última.

## Dado-Cuando-Entonces

- **Dado** `minmax(160px, min-content) 1fr`, gap 16, en 914 px **entonces** 160 / 738.
- **Dado** `auto auto` con contenidos de 100 y 200 en 1000 px **entonces** 450 / 550; con
  `justify-content:center`, 100 / 200 centradas.
- **Dado** `calc(100% - 316px) 300px` en 1000 px **entonces** 684 / 300; en 200 px, 0 / 300.
- **Dado** `1fr 1fr` con una palabra de 700 px **entonces** 700 / 300; con `minmax(0,1fr)`, 500 / 500.
- **Dado** un ítem que abarca varias pistas, una de ellas flexible, **entonces** su mínimo automático es
  cero (Grid 1 §6.6): no ensancha las `fr` (portada de MDN, `grid-column: content / full-end`).
- **Dado** un argumento fuera de rango **entonces** devuelve negativo y el llamador conserva
  `fx_grid_columns_minmax`.

## Filas (`src/box_tree.c`)

Las que abarcan varias filas van al final, primero las más cortas (§11.5): lo que falta se reparte por
igual entre las filas de contenido abarcadas; en una **tabla**, entre todas según su alto (la última si
todas están vacías: la regla de Gecko). Antes el alto de una celda `rowspan` se sumaba entero a su primera
fila. Sin alto definido, `1fr` es lo que pide la fila o el ítem más exigente y cada `fr` toma su parte
(§11.7.1). Un ítem estirado en filas en px mide sus filas aunque su contenido las desborde.

**Dado** `grid-template-rows: 0fr` (el acordeón animado `0fr` → `1fr`) **cuando** el ítem tiene
`overflow:hidden; min-height:0` **entonces** la fila mide 0 y con `1fr` mide su contenido. `0fr` viaja como
pista `-1`. Candado: `test_grid_zero_fr_row`; `examples/grid-zero-fr.html`.

## Fuera de alcance

Filas por contenido (`minmax`/`%` en filas), `fit-content()`, `subgrid`, `inline-grid` sin caja propia
(ocupa la línea entera), colocación `column` con ítems que abarcan.

## Verificación

`tests/test_grid_tracks.c`, `tests/test_flow_details.c` (geometría medida en Firefox), `make fuzz-gtk`.
