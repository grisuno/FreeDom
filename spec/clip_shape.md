# clip_shape (`csh_`): formas básicas de `clip-path`

Puro. CSS Shapes 1 §3.1, CSS Masking 1 §3.5. Halladas por `make hitparity`: un `clip-path: polygon(...)`
se pintaba como su rectángulo entero y recibía clics en las esquinas recortadas.

- **Entrada:** el texto del autor, ya sin `var()`, de hasta 511 bytes. **Salida:** forma sin resolver
  (`csh_parse`), forma usada sobre una caja (`csh_resolve`) y pertenencia de un punto (`csh_holds`).
- `circle()`, `ellipse()` (radio `closest-side`/`farthest-side`/longitud/%, `at <position>` de 1, 2 o 4
  valores) y `polygon()` (`evenodd`/`nonzero`, ≤ 128 vértices).
- `inset()`, `rect()` (con `auto`) y `xywh()`, con `round` y radios como `border-radius` (`h{1,4} / v{1,4}`,
  reducidos juntos si no caben). Un rectángulo de bordes cruzados no contiene nada.
- Un % horizontal mide contra el ancho de la caja de borde, uno vertical contra el alto; el radio de
  `circle()` contra `sqrt((w²+h²)/2)`.
- **Una sola fuente:** pintor (`shape_path` en `gui/bui_stack.c`), clic de la ventana (`shape_misses`) y
  `elementFromPoint` del worker (`tab_child_point`) llaman a este módulo con la misma caja. El recorte
  también vale para los descendientes.
- El texto cruza el IPC en `pv_box_def.clip_shape`; el padre lo vuelve a analizar entero (es dato hostil):
  lo que no es una forma no recorta nada. Coordenadas acotadas a ±10⁶ px.

| Dado | Cuando | Entonces |
| :-- | :-- | :-- |
| `polygon(50% 0, 0 100%, 100% 100%)` en 100×100 | punto (5, 5) | fuera |
| lo mismo | punto (50, 50) | dentro |
| `circle(0)` | cualquier punto | fuera |
| `inset(0 round 20px)` en 100×100 | punto (2, 2) / (20, 1) | fuera / dentro |
| `inset(60%)` | cualquier punto | fuera |
| `ellipse(10px)` (un solo radio), radio negativo, 129 vértices, sin `)` | se analiza | se rechaza |

## Qué recorta (pintor)

`clip_chain` reúne, de fuera adentro, los recortes que rodean a una caja: el `overflow` de sus ancestros, según
su bloque contenedor, y el `clip-path` de **todo** ancestro en el árbol. `ov_reconcile` los aplica a las filas y
`ov_reconcile_box` a la decoración de cada caja, que queda dentro de los recortes de las que la rodean y de su
propio `clip-path`, pero fuera de su propio `overflow`. Antes solo se recortaban las cajas fuera de flujo, y el
fondo de una caja hija salía entero de un padre con `overflow: hidden`. Ejemplo: `examples/clip-boxes.html`.

**Fuera de alcance:** `path()`, `shape()`, `url(#clip)`, la caja de referencia distinta de `border-box`,
`em` con un tamaño de fuente distinto del inicial.
