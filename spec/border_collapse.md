# border_collapse (`bcl_`) — bordes compartidos de una tabla

CSS 2.1 §17.6.2. Módulo puro más un pase sobre la vista (`src/pv_collapse.c`), que corre una vez, antes de
registrar cajas: escribe el borde ganador en el estilo memoizado de cada celda y quita los de fila, grupo y
tabla, y el `padding` de la tabla. Una rejilla sin espaciado pinta entonces cada línea una sola vez.

**Conflicto** (`bcl_winner`): `hidden` gana a todo; después el más ancho; después el estilo (`double` > `solid` >
`dashed` > `dotted` > `ridge` > `outset` > `groove` > `inset`); a igualdad, el de la izquierda o arriba.

**Reparto:** una línea `solid` compartida se corta en dos: la mitad menor para la celda izquierda o de arriba. Otro
estilo no se puede cortar y va entero a la segunda. En el borde exterior la celda pinta la línea completa.

- Dado `td{border:1px solid}` en 2×2, entonces la tabla mide 1 px por línea, no 2.
- Dado `tr{border-bottom:2px solid}`, entonces la línea se ve bajo cada fila. En el modelo separado, no.
- Dado `inset`/`outset`, entonces se pintan como `ridge`/`groove`, y con 1 px como `solid`.
- Dada una celda con `rowspan` que excede su grupo, entonces se acorta al grupo.

**Falla cerrado:** más de `BCL_MAX_SLOTS` huecos, más columnas que `PV_MAX_GRID_COLS`, una fila o celda con otro
`display`, o sin memoria ⇒ la tabla conserva sus bordes como estaban.

Fuera de alcance: bordes de `<col>`/`<colgroup>`, tablas hechas solo con `display:table-*`, media línea de
desbordamiento de la tabla sobre su margen. Pruebas: `test_border_collapse`, `make fuzz-bcl`.
