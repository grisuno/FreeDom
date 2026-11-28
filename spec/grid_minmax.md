# grid_minmax — `minmax(min, max)` en las pistas de columna

> Tanda 107 (2026-11-28). Módulos: `css_box` (`cb_`), `flex_layout` (`fx_`), `page_view`,
> `tab` (IPC), `box_tree` (`bt_`). Pura en el solver; sin red, sin estado.

## Problema

Una pista `minmax(240px, 1fr)` se reducía a su máximo (`1fr`): el mínimo se perdía en la
cascada. MDN (`--layout-1-sidebar-left`: `minmax(15rem,1fr) 3rem minmax(0,52rem) minmax(0,1fr)`)
pintaba la barra lateral de 44 px en vez de 240, y la columna de contenido, que es
`minmax(0, 52rem)`, era una pista fija de 832 px que desbordaba. Es el patrón de grilla más
común de la web moderna (`repeat(3, minmax(200px, 1fr))`).

## Contrato

### CSS (`cb_expand_grid_template_cols`)

`grid-template-columns` emite, en bloque, `P_GRIDCOLS` + `P_GRID_TRACK0..7` (tamaño, como
antes) + `P_GRID_TMIN0..7` (mínimo). El mínimo se codifica:

| Valor | Significado |
| :-- | :-- |
| `0` | la pista no es `minmax()` o su mínimo no es una longitud (`auto`, `min-content`, `%`): se dimensiona como antes |
| `N > 0` | `minmax()` con mínimo `N − 1` px (así `minmax(0, …)` = 1) |

`repeat(n, …)` replica los mínimos igual que los tamaños. Las líneas con nombre (`[a b]`) no son
pistas (ya se saltaban en `walk_tracks`).

### Transporte

`css_style.grid_col_min` → `pv_cont_def.col_min` → códec del contenedor en `tab.c` (8 enteros más;
el lado padre acota cada valor a `[0, CSS_LEN_MAX]`) → `bt_node.grid_track_min`.

### Solver (`fx_grid_columns_minmax`, puro)

CSS Grid 1 §12.4–12.7, restringido a lo que el motor representa:

1. Cada pista arranca en su **base**: el mínimo; una pista px que no es `minmax` es fija.
2. **Maximizar:** el espacio libre crece por igual las pistas con límite px hasta su límite.
3. **Expandir flexibles:** lo que queda se reparte por peso `fr`; una pista `fr` cuya base supera
   su cuota queda rígida en su base y la cuota se recalcula entre las demás.
4. Nunca se encoge por debajo de la base: la grilla desborda.

Sin ningún `minmax` (todos los mínimos 0, o `NULL`) la respuesta es **exactamente**
`fx_grid_columns_weighted` (test + oráculo del fuzzer).

## Dado-Cuando-Entonces

- **Dado** `minmax(240px,1fr) 48px minmax(0,832px) minmax(0,1fr)` en 968 px **entonces**
  240 / 48 / 680 / 0 (Firefox: igual, `make geom PAGE=examples/grid-minmax.html`).
- **Dado** lo mismo en 1400 px **entonces** la pista px se detiene en 832 y las `fr` reparten 260/260.
- **Dado** tres `1fr` con la primera `minmax(300px,1fr)` en 600 px **entonces** 300 / 150 / 150.
- **Dado** bases que suman más que el espacio **entonces** cada pista queda en su base.
- **Dado** `repeat(3, minmax(200px, 1fr))` con `gap:10px` en 1000 px **entonces** 3 × 326,7 (= Firefox).

## Fuera de alcance

- Mínimos `auto`/`min-content`/`max-content`/`%` (codificados 0: comportamiento previo).
- `minmax()` en `grid-template-rows` (las filas no cambian).
- `fit-content()` y el dimensionado intrínseco por contenido de las pistas.

## Validación

`test_flex_layout` (3 tests), `test_css_box` (mínimos + `repeat`), `test_tab` (ida y vuelta por el
códec; rojo verificado quitando el campo del cable), `make fuzz-gmm` (10 M ejecuciones; oráculo de
identidad heredada comprobado con un mutante), `make drift`.
