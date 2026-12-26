# spec/svg_render.md — SVG en línea (`sv_`)

> **Estado:** Hito SVG-1 (2026-07-30). Módulo puro `svg_render` (`sv_`) + pintor Cairo
> `svg_paint` (`svp_`). Cubre `<svg>` **en línea** dentro del HTML.
> **Fuera de alcance v1:** `<image>`, `<use>`, `<foreignObject>`, `<script>`,
> animación (`<animate>`), gradientes/patrones (`<defs>`), filtros, máscaras, `.svg` como
> `<img src>` (recurso externo), `preserveAspectRatio` distinto de "meet" centrado.
> (Since 2026-12-08 a `<style>` body is read as bounded simple rules: section 4b.)

---

## 1. Por qué existe

La web moderna dibuja sus íconos, logos y gráficos con `<svg>` en línea. Sin soporte, cada
uno de ellos desaparece: Freedom pintaba la página **sin** los íconos y, peor, dejaba
escapar el texto de `<text>` al flujo del documento como si fuera prosa.

**El SVG es contenido, no un recurso de red.** La gramática aceptada aquí **no tiene forma
de URL**: no hay `<image href>`, no hay `<use xlink:href>`, no hay `url()`. Un `<svg>` no
puede, estructuralmente, abrir un socket ni filtrar nada — por eso se renderiza **siempre**,
sin depender del toggle de imágenes (que existe porque una `<img>` **sí** hace fetch).

---

## 2. Frontera de confianza

El marcado SVG es **contenido remoto hostil**. Se procesa igual que el CSS de autor:

- **`svg_render` es puro**: sin I/O, sin red, sin FS, sin estado global mutable. Entra un
  buffer de bytes, sale una lista **acotada** de figuras geométricas. Se fuzzea
  (`make fuzz-svg`).
- **`svg_paint`** solo traduce esa lista a llamadas Cairo, del lado confiable, igual que el
  pintor ya dibuja cajas y gradientes de autor.
- Todo tope es fijo y se **falla cerrado**: pasado el límite, la figura se descarta; nunca
  se asigna memoria proporcional a lo que pida el atacante.

| Tope | Valor | Qué protege |
| :-- | :-- | :-- |
| `SV_MAX_SHAPES` | 512 | figuras por imagen |
| `SV_MAX_POINTS` | 4096 | pool de puntos (polígonos/polilíneas) |
| `SV_MAX_SEGS` | 131072 | pool de segmentos de `<path>` |
| `SV_MAX_DEPTH` | 32 | anidamiento de `<g>` |
| `SV_TEXT_MAX` | 128 | bytes de un `<text>` |
| `SV_MAX_INPUT` | 1 MiB | marcado de entrada |

---

## 3. Contrato (Dado-Cuando-Entonces)

**Dado** un buffer con marcado `<svg>…</svg>`, **cuando** se llama `sv_parse(markup, len, out)`,
**entonces** `out` queda con las figuras reconocidas en orden de documento y se devuelve
`SV_OK`; si no hay ninguna figura reconocible se devuelve `SV_ERR_PARSE` y `out` queda
vacío (nunca a medio llenar).

- **Dado** `viewBox="0 0 24 24"` y `width="64"`, **cuando** se pinta en un rect de 64×64,
  **entonces** las coordenadas del usuario se escalan por 64/24 y se centran (`meet`).
- **Dado** un atributo malformado (`width="abc"`, `d="M Q"`, color inválido),
  **cuando** se parsea, **entonces** ese atributo se ignora con su valor por defecto y el
  resto de la figura sigue siendo válida (**fail-open a lo geométrico, nunca a lo remoto**).
- **Dado** un elemento desconocido (`<image>`, `<use>`, `<script>`, `<foreignObject>`),
  **cuando** se parsea, **entonces** se **descarta junto con su contenido**: cero figuras,
  cero red.
- **Dado** `fill="currentColor"`, **cuando** se pinta, **entonces** se usa el color de texto
  heredado que el llamador pasa a `svp_draw` (así un ícono monocromo toma el color del texto).
- **Dado** un `fill:` de CSS resuelto sobre el elemento `<svg>` (p. ej. `.social svg{fill:#fff}`),
  **cuando** se parsea con `sv_parse_ex(markup, len, out, root_fill)`, **entonces** ese color
  siembra el **fill raíz**: toda figura que no declara `fill` propio ni lo hereda de un `<g>`
  lo toma. `sv_parse` es exactamente `sv_parse_ex(..., negro)`. El pipeline coloca el `fill`
  de CSS (si el autor lo puso) o el `color` del elemento en el color del run, y el pintor lo usa
  a la vez como fill raíz y como `currentColor`. Un ícono sin color de autor sigue en negro.
- **Dado** un `<svg>` sin `width`/`height` pero con `viewBox`, **entonces** las dimensiones
  intrínsecas son las del `viewBox`; sin ninguno de los dos, `SV_DEFAULT_SIZE` (300×150,
  el default de CSS). **Un solo eje declarado** (CSS o atributo `width`/`height`) deriva el otro
  por la razón de aspecto del `viewBox` — igual que un `<img>` — en vez de tomar el ancho crudo
  del `viewBox` (un ícono de 1792 unidades ya no se infla al contenedor si solo se le dio `height`).

### Elementos soportados

`<svg>` (width/height/viewBox), `<g>` (transform + herencia de presentación), `<rect>`
(x/y/width/height/rx/ry), `<circle>` (cx/cy/r), `<ellipse>` (cx/cy/rx/ry), `<line>`
(x1/y1/x2/y2), `<polyline>`/`<polygon>` (points), `<path>` (d), `<text>` (x/y/font-size,
contenido literal acotado).

### Atributos de presentación

`fill`, `stroke`, `stroke-width`, `stroke-linecap`, `stroke-linejoin`, `opacity`,
`fill-opacity`, `stroke-opacity`, `fill-rule`, `transform`, y los mismos vía `style="…"`.
Los colores se resuelven con `css_color` (`cc_parse`) — una sola fuente de verdad de
"qué es un color" en todo el proyecto. `fill` por defecto es negro; `stroke` por defecto
es `none` (regla SVG).

### `transform`

`translate(tx[,ty])`, `scale(sx[,sy])`, `rotate(deg[,cx,cy])`, `skewX(deg)`, `skewY(deg)`,
`matrix(a,b,c,d,e,f)`. Se componen a lo largo de la cadena de `<g>` y se aplanan a una
matriz afín por figura, igual que hace `compositor` con `transform` de CSS.

### Comandos de `<path>`

`M m L l H h V v C c S s Q q T t A a Z z`. Q/T se convierten a cúbicas; los arcos `A/a` se
aproximan con cúbicas (parametrización por centro). Un comando desconocido **termina** el
path con lo acumulado hasta ahí (fail-closed, sin adivinar).

---

## 4. Integración en el pipeline

```
DOM (<svg> inerte)
  └─ page_view: serializa el subárbol → run PV_SVG (marcado en `text`, dims en img_w/img_h)
       y SALTA el subárbol en el recorrido de texto (su <text> no es prosa de la página)
  └─ tab.c: el marcado viaja por el campo `text` que ya existe (cero campos IPC nuevos)
  └─ render_doc: PV_SVG → RD_SVG, sin gate (no hay red que gatear)
  └─ browser_ui: fila RC_SVG; sv_parse (puro) + svp_draw (Cairo)
```

El parseo ocurre del **lado confiable**, igual que `css_parse`: es una función pura,
acotada y fuzzeada sobre bytes hostiles. La alternativa (parsear en el worker y serializar
las figuras) exigiría un array de longitud variable nuevo en el códec IPC sin ganar ninguna
garantía: el marcado ya cruza el pipe como dato inerte.

---

## 4b. The SVG's own `<style>` (2026-12-08)

A `<style>` body is read, bounded and allocation-free, into simple rules and
its declarations go through the same presentation-property path as `style=""`.
It adds no capability: the accepted grammar has no way to name a resource, so
no `url()` can fetch here, and the same paint grammar applies to an attribute,
to `style=""` and to the sheet.

- At most `SV_MAX_RULES` (128) rules; the rest is ignored.
- A selector must be one compound: optional type or `*`, at most one class and
  at most one id. Comma lists are split. A selector with a combinator, a
  pseudo-class or an attribute test is skipped.
- Every at-rule is skipped whole (`@media`, `@import`, ...).
- Specificity is the id/class/type count (100/10/1); a rule whose declarations
  are applied later wins ties, as in CSS.
- A malformed declaration is skipped, like a malformed presentation attribute.

## 4c. Author CSS on descendants

`pv_svg_markup` (`src/pv_svg_markup.c`) serializes an inline `<svg>` subtree for
`svg_render`. Author CSS reaches every element of the subtree, but `svg_render`
only sees the markup, so the serializer writes each descendant's own resolved
paint (`fill`, `stroke`, `stroke-width`) as attributes after its existing ones.
A presentation attribute loses to any CSS rule, and `svg_render` folds
attributes in order and applies `style=""` last, so an inline style still wins.
A descendant whose computed `display` is `none` is not written at all.

The root element keeps its own attribute path (`svg_css_paint_attrs`), because
it also carries what the HTML ancestors inherit.

Bounds, fail closed (NULL, and the page renders without that graphic): output
over `SV_MAX_INPUT`, nesting deeper than `PV_SVG_MARKUP_DEPTH` (256), or OOM.

## 4d. Percentage `width`/`height` of the outer `<svg>` (2026-12-20)

The outer `<svg>`'s `width`/`height` attributes are presentation hints (SVG 2 §8.2), so a percentage
is one of the containing block:

- `width="N%"` (no CSS width) rides the run's `box_w_pct`, like a CSS percentage.
- `height="N%"` (or a CSS `%` height) resolves against the nearest DEFINITE height: an ancestor with a
  px height (content box), scaled by every `%`-height box in between; an absolutely positioned
  `height:%` box measures against the padding box of its positioned ancestor
  (`nearest_ancestor_definite_height`, worker). When that height is only known after layout (an
  absolutely positioned wrapper of an `auto`-height box, Reddit's Apple sign-in overlay), the run
  carries `PV_SVG_H_PCT_BASE - per-mille` in `img_h` and the window resolves it against the box it lays
  out in (`svg_pct_height`, `gui/bui_flow.c`): Stage 2f already gave that box its height.
- An `auto`-height box in the chain makes the height `auto` (CSS 2.1 §10.5): the viewBox ratio, or
  without one the default 150 px. Firefox, same markup: 315×64 and 373×150; Freedom matches both.

Measured on reddit: the overlay `<svg>` was laid out 315×315, invisible, over the login field, and took
every click meant for it. Open: `svg_render` reads `width="100%"` on a `<rect>` as 100 user units.

## 4e. `preserveAspectRatio` (tanda 143, 2026-12-22)

The root's `preserveAspectRatio` (SVG 2 §8.11) says how the viewBox maps to the box: `none` scales each
axis on its own, `meet` (default) fits it whole, `slice` covers the box and is clipped to it;
`xMin|xMid|xMax` and `YMin|YMid|YMax` place it in the free or cut axis. An invalid value is the
default, `xMidYMid meet`. `sv_fit` returns the two scales and the offset.

Given `viewBox="0 0 10 10"` in 200×100: `meet` scales by 10 with x offset 50, `slice` by 20 with y
offset −50, `none` by 20 and 10.

## 4f. Viewport sin `viewBox` (tanda 149)

`sv_parse_box(markup, len, out, root_fill, box_w, box_h)`: sin `viewBox`, el viewport contra el que miden
un porcentaje o un `<symbol width="100%">` es la caja donde se pinta (SVG 2 §8.9), que solo conoce el
layout. **Dado** `<svg><use href="#logo"></svg>` con un símbolo de 400×400 **cuando** se pinta en 128×128
**entonces** la escala es 0,32 y no hay desplazamiento (con el 300×150 por defecto salía corrido y
cortado). Un tamaño no finito, ≤ 0 o > `SV_MAX_BOX` deja el resultado de `sv_parse_ex`.

## 4g. Imágenes incrustadas y `clip-path: path()` en línea (tanda 168)

- **Dado** un `<svg>` en línea con `<image href="data:image/…">`, **entonces** cada imagen (hasta `SVG_EMBEDDED_MAX`)
  ocupa una ranura de la tabla de fondos y la decodifica el worker; el padre solo pinta la superficie resultante. Ninguna
  otra dirección es representable: sigue sin haber red.
- **Dado** que las imágenes están apagadas, **entonces** no se decodifica ni se pinta; el resto del dibujo sí.
- **Dado** `clip-path: path([evenodd,] '…')` en un elemento, **entonces** recorta en su espacio de usuario; una cadena sin
  cerrar no recorta. Fuera de alcance: las comillas dobles dentro de un atributo del SVG en línea (llegan como `&quot;`).
- Pruebas: `test_clip_path_function`; el logo de Google, en la ventana real.

## 5. Errores

| Código | Cuándo |
| :-- | :-- |
| `SV_OK` | se reconoció al menos una figura |
| `SV_ERR_NULL_ARG` | puntero requerido nulo |
| `SV_ERR_PARSE` | no hay `<svg>` o no hay ninguna figura reconocible |
| `SV_ERR_LIMIT` | la entrada supera `SV_MAX_INPUT` |

`sv_image` es una estructura **grande** (pools fijos): se asigna en heap (`calloc`), nunca
en la pila. `sv_parse` la deja completamente inicializada antes de escribir.

## Dashes (tanda 160)

`stroke-dasharray` (`none`, or up to `SV_MAX_DASHES` lengths) and `stroke-dashoffset`, as attributes, in
`style=""` or in the SVG's own `<style>`; both inherit. A negative length, a percentage, a longer list or
one that adds up to zero draws a solid line. The painter also draws solid when the path would need more
than `SVP_MAX_DASHES` dashes. Out of scope: `pathLength`, and both properties in the page's CSS.
Example compared with Firefox: `examples/svg-dashes.html`.

## Filtro de capa de color (2026-12-25)
`feFlood` + `feComposite operator=in` (y `feBlend normal` opcional), que es como los editores exportan una capa de color,
se reduce a un tinte (`sv_overlay_of`): el dibujo se pinta con ese color y su propia cobertura. Cualquier otro filtro
sigue sin aplicarse.
