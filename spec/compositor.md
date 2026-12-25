# Especificación: `compositor` (`cx_`)

> Fase 1 / Hito M1.1 (primer incremento) — Fundación del compositor de capas.
> Estado: **SPEC + TEST (rojo)** → verde. Metodología: SDD + TDD (ATDD Dado-Cuando-Entonces).
> Módulo **puro** (sin I/O, sin Cairo, sin GPU, sin asignación de surfaces): la lógica
> verificable directamente del backbone de compositing. La orquestación Cairo (surfaces
> offscreen, blend) vive en el lado confiable (GUI) y consumirá este módulo en incrementos
> posteriores (opacity de grupo, transform, animation, filter).

## 1. Propósito

Hoy el painter (`gui/browser_ui.c`) pinta una display list **plana, fila por fila**, y ordena
las cajas *out-of-flow* por `z_index` de forma **ad-hoc** en el paso Stage 2. No existe una
**fuente única** de "qué se pinta encima de qué" (el orden de pintado de CSS), lo que bloquea
`opacity` de grupo, `transform`, `animation`, `filter` y `mix-blend-mode` reales — todos exigen
un **árbol de capas** con contextos de apilamiento resueltos.

`compositor` es esa fuente única, **pura**: dada la tabla de estilo ya resuelta de una caja
(`position`, `z-index`, `opacity`, `mix-blend-mode`, `isolation`, float, inline), decide

1. si la caja **establece un contexto de apilamiento** (`cx_forms_stacking_context`), y
2. en cuál de las **siete capas de orden de pintado** de CSS 2.1 Apéndice E cae
   (`cx_box_layer`),

y ofrece un **orden total determinista** para pintar un conjunto de cajas (`cx_item_compare`,
`cx_sort`). No abre sockets, no lee ficheros, no toca Cairo ni la GPU, no asigna surfaces: es
matemática de orden sobre escalares ya validados por el parser CSS y el motor de cajas. Como
`js_policy`/`webcaps`, es lógica de decisión pura y por eso **directamente testeable** y sin
necesidad de fuzz (no parsea contenido remoto).

## 2. Contexto de apilamiento (stacking context)

Una caja establece un contexto de apilamiento (subconjunto soportado hoy; `transform`/`filter`/
`will-change` se añaden en M1.2/M1.4 sin cambiar el contrato) cuando:

- `opacity < 1` (opacidad fijada y menor que 100%), **o**
- `mix-blend-mode` distinto de `normal`, **o**
- `isolation: isolate`, **o**
- `position: relative | absolute` **con** `z-index` fijado (no `auto`), **o**
- `position: fixed | sticky` (siempre, en CSS moderno).

La raíz del documento establece el contexto raíz; eso lo decide el llamador (esta unidad
clasifica cajas no-raíz). `static` sin ninguna de las condiciones anteriores **no** establece
contexto.

## 3. Capas de orden de pintado (CSS 2.1 Apéndice E)

Dentro de un contexto de apilamiento, los descendientes se pintan en este orden (de atrás a
adelante). El enum `cx_layer` las numera 0..6:

| # | `cx_layer` | Contenido |
| :-- | :-- | :-- |
| 0 | `CX_LAYER_ROOT_BG` | fondo y bordes del elemento que forma el contexto |
| 1 | `CX_LAYER_NEG_Z` | contextos de apilamiento hijos con `z-index < 0` (más negativo primero) |
| 2 | `CX_LAYER_BLOCK` | descendientes in-flow, nivel-bloque, no posicionados |
| 3 | `CX_LAYER_FLOAT` | floats no posicionados |
| 4 | `CX_LAYER_INLINE` | descendientes in-flow, nivel-inline, no posicionados |
| 5 | `CX_LAYER_ZERO_Z` | contextos `z-index:0` + posicionados con `z-index:auto` |
| 6 | `CX_LAYER_POS_Z` | contextos de apilamiento hijos con `z-index > 0` (menos positivo primero) |

`cx_box_layer` mapea una caja a **una** de estas capas:

- forma contexto con `z<0` → `CX_LAYER_NEG_Z`;
- forma contexto con `z>0` → `CX_LAYER_POS_Z`;
- forma contexto con `z==0`/`auto`, o está posicionada con `z:auto` → `CX_LAYER_ZERO_Z`;
- float (no posicionado) → `CX_LAYER_FLOAT`;
- inline in-flow → `CX_LAYER_INLINE`;
- resto (bloque in-flow) → `CX_LAYER_BLOCK`.

## 4. Contrato de la API (`include/compositor.h`)

```c
typedef enum cx_layer { CX_LAYER_ROOT_BG=0, CX_LAYER_NEG_Z, CX_LAYER_BLOCK,
    CX_LAYER_FLOAT, CX_LAYER_INLINE, CX_LAYER_ZERO_Z, CX_LAYER_POS_Z } cx_layer;

/* Estilo resuelto de una caja, en los mismos value-spaces que css.h (position =
 * css_position, mix_blend = css_mix_blend, isolation = css_isolation). z_auto == 1
 * significa z-index auto/unset (z_index se ignora). opacity: 0..100, o -1 (opaco). */
typedef struct cx_style { int position; int z_index; int z_auto; int opacity;
    int mix_blend; int isolation; int is_float; int is_inline; } cx_style;

int      cx_forms_stacking_context(const cx_style *s);   /* 1 si establece contexto */
cx_layer cx_box_layer(const cx_style *s);                /* capa de pintado */

/* Una caja a ordenar: su capa, z-index (auto=>0 en ZERO_Z), orden de documento
 * (desempate estable) y un handle opaco del llamador (p. ej. el box_index). */
typedef struct cx_item { cx_layer layer; int z_index; int z_auto;
    size_t doc_order; size_t ref; } cx_item;

int  cx_item_compare(const cx_item *a, const cx_item *b); /* <0/0/>0 estilo qsort */
void cx_sort(cx_item *items, size_t n);                   /* orden de pintado, estable */
```

### Errores / defensa
- Punteros `NULL`: `cx_forms_stacking_context(NULL)` y `cx_box_layer(NULL)` → `0`/`CX_LAYER_BLOCK`
  (fail-safe, nunca desreferencia). `cx_sort(NULL, n)` y `n==0` son no-op.
- Sin asignación dinámica: `cx_sort` ordena in-place. Sin límites artificiales (el llamador acota
  `n` por `BT_MAX_POSITIONED`); sin overflow (comparación de enteros con signo bien definida).

## 5. Semántica (Dado-Cuando-Entonces)

- **Dado** una caja `opacity:0.5`, **cuando** se clasifica, **entonces** forma contexto de
  apilamiento y cae en `CX_LAYER_ZERO_Z` (opacidad sin z-index).
- **Dado** `position:absolute; z-index:-1`, **cuando** se clasifica, **entonces** forma contexto y
  cae en `CX_LAYER_NEG_Z`.
- **Dado** `position:absolute; z-index:5`, **entonces** `CX_LAYER_POS_Z`.
- **Dado** `position:absolute` sin z-index (`z:auto`), **entonces** NO forma contexto por sí solo
  pero, al estar posicionada, cae en `CX_LAYER_ZERO_Z`.
- **Dado** `position:static; float:left`, **entonces** no forma contexto y cae en `CX_LAYER_FLOAT`.
- **Dado** `mix-blend-mode:multiply` sobre una caja estática, **entonces** forma contexto
  (`CX_LAYER_ZERO_Z`).
- **Dado** un conjunto de cajas, **cuando** `cx_sort` las ordena, **entonces** quedan por capa
  ascendente, luego z-index ascendente (auto=0), luego orden de documento ascendente — un orden
  **total y determinista** (dos cajas con la misma clave conservan el orden de documento).
- **Byte-idéntico:** para el subconjunto de cajas *out-of-flow* que el painter ya ordena por
  `z-index`, `cx_sort` produce **el mismo orden** (mismo z-index, mismo desempate por documento),
  así el cableado posterior no cambia ningún pixel donde no haya contexto de apilamiento nuevo.

## 6. Matriz de pruebas (`tests/test_compositor.c`)

- `cx_forms_stacking_context`: opacity<1 sí / opacity==100 no / opacity==-1 no; mix-blend
  multiply sí / normal no / unset no; isolation isolate sí / auto no; relative+z sí /
  relative sin z no; absolute+z sí; fixed siempre sí; sticky siempre sí; static puro no; `NULL` → 0.
- `cx_box_layer`: cada capa (NEG_Z, POS_Z, ZERO_Z por contexto z0, ZERO_Z por posicionado z:auto,
  FLOAT, INLINE, BLOCK); `NULL` → BLOCK.
- `cx_item_compare`: orden por capa; dentro de capa por z-index; auto tratado como 0; desempate por
  documento; reflexividad (`cmp(a,a)==0`) y antisimetría de signo.
- `cx_sort`: mezcla de las 7 capas + z-index mixtos → orden esperado exacto; estabilidad (claves
  iguales conservan documento); `n==0`/`NULL` no-op; equivalencia con el orden z-index del painter
  para un conjunto solo-posicionado.

## 7. Fuera de alcance (este incremento)

- ~~Cableado al painter (usar `cx_sort` como el comparador del array `positioned`)~~ **CERRADO**
  incremento 2 (`box_tree.c` `bt_resolve_positioning`).
- ~~Surfaces offscreen / compose Cairo (`opacity` de grupo real)~~ **CERRADO** incremento 3 (cajas
  Stage 2 / out-of-flow) **+ incremento 4** (cajas in-flow): `pv_box_def.opacity`/`.mix_blend`/
  `.isolation` cableados CSS→IPC→painter para AMBOS tipos de caja. `gui/browser_ui.c` usa un único
  predicado (`box_forms_stacking_context`, delgado sobre `cx_forms_stacking_context`) tanto en
  `paint_positioned_one` (Stage 2) como en `paint_box_and_direct_rows` (in-flow: agrupa la
  decoración de la caja **y sus filas de texto directas**, no solo la decoración — agrupar solo la
  decoración deja el fondo de la fila, un draw call separado que cascadea el mismo color, pintado
  opaco encima). `bui_blend_operator` mapea los 12 valores de `mix-blend-mode` a operadores Cairo
  nativos.
- ~~`transform` como disparador de contexto~~ **CERRADO** M1.2 (`translate`) **+ M1.2b**
  (`scale`/`rotate`): `cx_style.has_transform` dispara `cx_forms_stacking_context` para las seis
  funciones soportadas: `translate()`/`translateX()`/`translateY()` en px, `scale()`/`scaleX()`/
  `scaleY()` como ratio unitless (`css.c` `parse_scale_pct`, percent-of-identity, 100=`scale(1)`) y
  `rotate()` en grados enteros (`parse_rotate_deg`, sufijo `deg` obligatorio, misma convención que
  el ángulo de `linear-gradient`; `rad`/`turn`/`grad`/grados fraccionarios fallan cerrado).
  `skew()`/`matrix()` siguen sin parsear (fallan cerrado a "unset", nunca una transformación a
  medias); tampoco hay ENCADENADO de múltiples funciones en una sola declaración (`v1 allows one
  function only`, sin cambios) — dos funciones SÍ pueden combinarse si vienen de DOS reglas CSS
  distintas que matchean el mismo elemento, porque cada función es un slot de cascada independiente
  (`P_TRANSFORM_TX`/`_TY`/`_SX`/`_SY`/`_ROTATE`), igual que ya hacía `translateX`/`translateY`. La
  aplicación real ahora es una matriz afín Cairo genuina (`gui/browser_ui.c`
  `box_transform_matrix`: `cairo_matrix_translate`+`_rotate`+`_scale`, pivotada en el CENTRO de la
  caja — el `transform-origin` inicial de CSS, `50% 50%`, el único pivote soportado; la propiedad
  `transform-origin` en sí no se parsea) aplicada con `cairo_save`/`cairo_transform`/`cairo_restore`
  alrededor de cada llamada de pintado en los 3 sitios (reemplaza el offset aditivo tx/ty de M1.2,
  que era un caso particular de esta misma matriz); el hit-testing (clic, `cursor_at_point`,
  resolución de ancestros `overflow:hidden`) sigue resolviendo contra el rect ORIGINAL sin
  transformar — transformar el hit-test sigue siendo trabajo futuro explícito, no cubierto por
  "M1.2b transform" tampoco.
- ~~`skew()`/`matrix()`/`transform-origin`~~ **CERRADO** M1.2c (2026-07-19):
  - `skew(ax[, ay])`/`skewX()`/`skewY()` parsean con `parse_rotate_deg` (grados ENTEROS, sufijo
    `deg` obligatorio, igual que `rotate()`; otro formato falla cerrado la declaración completa).
    Slots de cascada independientes `P_TRANSFORM_SKX`/`P_TRANSFORM_SKY`; `skew(a)` emite ambos
    (`skx=a`, `sky=0`, como `translate(x)`→`(x,0)`), `skewX`/`skewY` emiten solo su eje. El painter
    aplica la cizalla como matriz `K = [[1, tan(skx)], [tan(sky), 1]]` DESPUÉS de la escala en el
    pipeline pivotado (`T·P·R·S·K·P⁻¹`). **Guarda anti-degenerado en paint:** si `tan()` no es
    finito o `|tan| > 1e3` (ángulos ≅ 90° mod 180°), esa cizalla se trata como 0 (identidad) — un
    skew degenerado colapsa la caja a una línea en navegadores reales; aquí degrada a identidad,
    nunca a coordenadas no finitas dentro de Cairo.
  - `matrix(a,b,c,d,e,f)`: 6 números unitless separados por comas. Se DESCOMPONE en parse (QR) a
    los slots existentes: `tx=e`, `ty=f`, `rotate=atan2(b,a)`, `sx=hypot(a,b)`, `sy=det/hypot`,
    `skx=atan((a·c+b·d)/(a²+b²))`, `sky=0` — todos redondeados a la resolución de su slot (grados
    enteros / percent entero / px entero; pérdida de precisión documentada, coherente con la
    convención de grados enteros de `rotate()`). `hypot(a,b)==0` o `det==0` (matriz singular) falla
    cerrado. Emite los 7 slots (una `matrix()` es una transformación completa, no compone con
    funciones sueltas de otra regla — los slots que "pisa" son exactamente la semántica de cascada).
  - `transform-origin`: 1–2 valores; keywords (`left`/`center`/`right` eje X, `top`/`center`/
    `bottom` eje Y, orden intercambiable cuando ambos son keywords) y porcentajes (clamp
    `[-1000,1000]`). Longitudes `px` fallan cerrado (v1: el parser no conoce el tamaño de la caja).
    Un valor: fija X, Y=50%. Slots `P_TRANSFORM_OX`/`_OY` (percent; `CSS_LEN_UNSET` = 50% centro,
    el default de CSS). El pivote del painter pasa de "centro fijo" a
    `(x + w·ox/100, y + h·oy/100)`. `transform-origin` SOLO (sin función de transform) es inerte:
    no dispara contexto de apilamiento ni registro de caja (un origin sin transform no pinta nada
    distinto, exactamente como en CSS).
  - `cx_style.has_transform` y el predicado de registro de caja de `page_view` incluyen
    `skx`/`sky` (no `ox`/`oy`). IPC: 4 campos int32 nuevos al final del array de caja
    (`tab.c` `f[146..149]`, write/read simétricos). `pv_box_def` crece 4 ints (ABI: `make clean`).
  - Sigue fuera de alcance: encadenado de múltiples funciones en UNA declaración (`v1 allows one
    function only`; `matrix()` cubre el caso compuesto), keyframes de skew en `@keyframes`, y el
    hit-testing transformado (sin cambios: clic/cursor resuelven contra el rect sin transformar).
- **`backdrop-filter: blur(Npx)` (2026-07-19, glassmorphism v1):** la propiedad (y su alias
  `-webkit-backdrop-filter`, ubicuo por herencia Safari) parsea su lista de funciones con la misma
  gramática laxa de `filter` (tokens separados por espacio; funciones no soportadas se ignoran;
  `url()` ⇒ nada) pero v1 consume **solo `blur(Npx)`** → `css_style.backdrop_blur`
  **Enmienda 2026-12-08 (cascada):** como `filter`, UN valor de `backdrop-filter` es dueño de su
  slot. `none` y una lista sin `blur()` (`saturate(1.8)`) escriben `backdrop_blur = 0`; una palabra
  CSS-wide reclama el slot sin escribir. **Dado** `p{backdrop-filter:blur(8px)} p{backdrop-filter:none}`
  **cuando** se resuelve `p` **entonces** `backdrop_blur == 0` (antes `none` no emitía nada y el
  blur de la regla anterior sobrevivía: un modal que anula el vidrio seguía desenfocando)
  (px, 0 = sin efecto, clamp 256 en paint como `filter: blur`). **Dado** un header translúcido con
  `backdrop-filter: blur(8px)` sobre contenido ya pintado **cuando** se pinta la caja **entonces**
  el painter (a) fuerza contexto de apilamiento (como `filter`), y (b) ANTES del
  `cairo_push_group` de ese contexto captura del target actual el rect de la caja (bounding box en
  device, expandido por el radio), lo desenfoca con `bui_box_blur_surface` (el MISMO blur de
  `filter`) y lo repinta recortado al rect de la caja (respetando `border-radius`); el fondo
  translúcido de la caja compone encima ⇒ vidrio esmerilado real. Fallback documentado: si el
  target no es una surface de imagen (export PDF vectorial), el backdrop se omite (la caja pinta
  normal, sin blur detrás — degradación, nunca error). El backdrop muestreado es el contenido del
  grupo/surface actual (para una caja dentro de un SC anidado, su backdrop es ese grupo — mismo
  espíritu que el scope de backdrop del spec CSS). IPC: 1 int32 nuevo (`f[150]`), `pv_box_def`
  crece 1 int (ABI: `make clean`). Funciones de color (`brightness`/`saturate`/…) sobre el
  backdrop quedan para un incremento posterior. Tres cierres boy-scout que el vidrio necesitaba
  (2026-07-19): (a) **alfa de fondo** — `rgba()`/`hsla()` conservan su 4º componente en
  `bg_alpha` (percent, `CSS_LEN_UNSET` = opaco; ver spec/css.md) y el fill de fondo de caja lo
  multiplica; (b) **dedup del fondo de fila** — una fila cuyo `bg_rgb` cascadea el MISMO color que
  el fondo de su caja dueña no repinta su banda (la caja ya cubrió el área; antes esa banda opaca
  de ancho completo tapaba paneles translúcidos y cajas estrechas por igual); (c) **altura de
  autor out-of-flow** — `position_doc` honra `box_h`/`box_min_h` del box def para cajas
  absolute/fixed antes de caer a la altura medida de una línea.
- `filter`/`will-change` como disparadores de contexto: se añaden a `cx_style` en M1.4 (campos
  nuevos, el contrato no cambia).
- Contención (`contain`) y `perspective` como disparadores: futuros.
- Ordenar la geometría o decidir clipping/overflow (eso sigue en `box_tree`/painter).
- **Árbol de capas anidado real** (contextos de apilamiento DENTRO de otros contextos,
  recursivamente): los incrementos 3-4 tratan cada caja (Stage 2 o in-flow) como una unidad plana
  de composición — una caja in-flow agrupa sus filas DIRECTAS pero no recursa dentro de cajas hijas
  anidadas (esas se agrupan, si corresponde, en su propia iteración independiente del loop de
  cajas, no como parte del subárbol de su padre). No hay todavía un árbol recursivo real de
  sub-contextos.

## Recorte por viewport con alcance de tinta (tanda 95)

**Medido:** los hijos de un contexto de apilamiento (`paint_nested_children`) se pintaban
TODOS en cada cuadro, estuvieran o no en pantalla: GitHub tiene `isolation: isolate` en
`<html>` y en la sección hero, así que cada cuadro de scroll pintaba decoración de cajas a
miles de px del viewport (60 ms de 94 por cuadro). Y el recorte del pase normal miraba solo el
border box: una caja justo por encima del viewport cuya sombra o `outline` sí entra perdía ese
borde.

```c
double cx_ink_reach(const int (*layers)[6], int n, int outline_w, int outline_offset);
int    cx_span_visible(double top, double h, double reach, double view_top, double view_h);
```

- `cx_ink_reach`: cuánto (px, ≥ 0) puede salirse del border box lo que pinta la caja. Cada capa
  `{dx, dy, blur, spread, color, inset}` de `box-shadow` con `color != -1` e `inset == 0` llega
  a `max(|dx|,|dy|) + max(spread,0) + ceil(1,5·blur) + 1` (el mismo `ext` de 3σ que usa el
  pintor); una sombra `inset` queda dentro (0). El `outline` llega a `outline_w + max(offset,0)`
  si `outline_w > 0`. Devuelve el máximo. `layers` NULL o `n <= 0` ⇒ solo el outline.
- `cx_span_visible`: 1 si el intervalo vertical `[top − reach, top + h + reach]` toca
  `[view_top, view_top + view_h]` (bordes incluidos), 0 si no. Un valor no finito ⇒ 1
  (fail-open: nunca desaparece contenido por un número raro).

**Dado-Cuando-Entonces**
- **Dado** una caja sin sombra ni outline **entonces** `reach = 0` y el recorte es el de antes.
- **Dado** `0 4px 8px` **entonces** `reach = 4 + 0 + 12 + 1 = 17`.
- **Dado** una sombra `inset` grande **entonces** no aporta alcance.
- **Dado** una caja que termina 10 px por encima del viewport con `reach = 17` **entonces**
  es visible; con `reach = 0`, no.
- **Dado** `top = NaN` **entonces** visible.

En el pintor, un hijo de contexto fuera de pantalla no pinta su decoración ni sus filas
directas, pero se marca hecho igual que antes y su subárbol se sigue recorriendo con las mismas
reglas (un nieto puede estar en pantalla aunque su padre no).

## Anidado de contextos en el orden posicionado (tanda 100)

`bt_resolve_positioning_ex` ordenaba la lista posicionada en plano por (capa, z, orden de
árbol). Una caja `z-index:auto` dentro de un `position:fixed; z-index:101` (la píldora del modo
oscuro de jkanime, dentro de su cabecera) quedaba con z 0 **debajo** de la cabecera que la
contiene, y la cabecera la tapaba. CSS 2.1 App. E pinta a un descendiente dentro del contexto de
su ancestro.

- **Dado** una caja posicionada con ancestros **fuera de flujo** (absolute/fixed) que forman
  contexto, **cuando** se ordena, **entonces** su clave es la cadena de claves de esos ancestros
  (el más externo primero) más la suya; se comparan nivel a nivel y un prefijo va antes. Así el
  subárbol de un contexto queda junto, justo después del contexto, y en su propio
  (capa, z, orden) dentro de él.
- Un ancestro `relative` (en flujo) **no** captura: su subárbol lo pinta la pasada diferida
  (`bt_defer_roots`) o la sub-maquetación del ancestro fuera de flujo.
- Una caja con z negativo conserva su lugar plano: el prefijo inicial z<0 es lo que el pintor
  dibuja detrás del flujo (con su dueño, `negz_owner_box`). El subárbol de un contexto negativo se
  enraíza en él (no en los ancestros de ese contexto), o un hijo se ordenaría antes que su propio
  contexto (hallado por `fuzz-bt`).
- Lo que un contexto negativo contiene se pinta **con él**, detrás del flujo, sea cual sea su propio z
  (`bt_behind_count`, `bt_behind_root`; tanda 160: el lienzo de anime.js tapaba el titular). Pintor, hit-test y
  exportación usan el mismo prefijo.
- El pintor salta solo ese **prefijo** en la pasada posicionada; un hijo negativo que quedó
  dentro de un contexto positivo se pinta en su lugar.
- Profundidad de la cadena acotada (`BT_SC_DEPTH` 16, se conservan los niveles externos);
  sin memoria, queda el orden plano (falla abierto: el comportamiento anterior).

Pruebas: `test_positioned_nests_in_ancestor_context`, `test_nested_context_orders_its_children`,
`test_relative_context_does_not_capture`, `test_child_of_negative_context_follows_it`
(`tests/test_box_tree.c`); `make fuzz-bt` (árboles hostiles con ciclos: la salida es una
permutación y toda caja sigue a sus contextos fuera de flujo).

## Apilamiento dentro de sub-layouts fuera de flujo (`sub_defer`, tanda 116)
Dentro del sub-layout de una caja absoluta/fija, un subárbol `relative`/`sticky` con `z-index`
positivo se difiere y se pinta en el orden posicionado del contexto, no en el flujo: el fondo
`opacity:.05` de hCaptcha (z 0) quedaba encima del desafío (z 1). La diferición se desactiva solo
si el grupo altera la composición (opacity < 100, blend, blur, transform). `examples/stacking-oof-sub.html`
= Firefox.

## Transformaciones de los ancestros en el flujo (tanda 141)

Una transformación mueve la caja **y todo lo que contiene** (CSS Transforms 1 §3). El pintor de
flujo aplicaba a cada caja solo la suya: un hijo con caja propia dentro de un padre transformado
se quedaba en su sitio, y el par padre+hijo invertidos (el truco habitual para poner una barra de
desplazamiento arriba, o un acordeón que se despliega hacia arriba) pintaba el texto **cabeza
abajo**, porque solo llegaba una de las dos inversiones.

- **Dado** una caja en flujo, **cuando** se pinta, **entonces** su matriz es
  `propia ∘ padre ∘ … ∘ más externo` (`flow_matrix`, `gui/bui_xform.c`), hasta el ancla exclusiva
  de la sub-maquetación que ya abrió la suya.
- Una fila que no pertenece a un contexto usa la matriz de su caja dueña.
- El recorte `overflow` de un ancestro va donde lo ponen las transformaciones que lo rodean.
- El descarte por fuera de pantalla se decide **después** de transformar.
- Clic, cursor y `getBoundingClientRect` leen la misma matriz que el pintor.
- Una matriz singular en la cadena: ni la caja ni su contenido se pintan.

Pruebas: `test_nested_flips_paint_upright` (`tests/test_freedom.c`), `examples/nested-transform.html`.

## Descendientes posicionados de un subárbol diferido (tanda 157)

- **Dado** una caja `relative; z-index>0` dentro de la sub-maquetación de una caja fuera de flujo, **cuando** el
  orden posicionado llega antes a un descendiente suyo (una etiqueta flotante, z 0), **entonces** este espera
  (`held_sub`) y se pinta justo después del subárbol, dentro de su contexto. Antes la tarjeta lo tapaba.
- Prueba: `test_png_label_paints_over_its_card`.

## Grupos abiertos (`gui/bui_fade.c`, tanda 158)

Las cajas, las filas y las cajas posicionadas se pintan desde listas planas, así que el grupo de un ancestro puede estar o
no abierto cuando se pinta algo suyo. `browser_window.fade_open` (hasta `UI_FADE_MAX`) lista las cajas cuyo grupo lo está.

- **Dado** un elemento con `opacity`, **entonces** su subárbol recibe esa opacidad **una vez** (CSS Color 4 §3.2): lo que se
  pinta toma la de los ancestros que no están abiertos, y de ninguno dos veces. Antes el texto la recibía hasta tres.
- **Dado** un contexto de apilamiento que se compone opaco, sin filtro, máscara ni mezcla, **y** un documento sin
  `mix-blend-mode`, **entonces** no se abre grupo: el resultado es el mismo píxel a píxel. Cada grupo es una superficie del
  tamaño de la ventana; los innecesarios eran un tercio de cada cuadro en GitHub.
- Los desenfoques de `filter`/`backdrop-filter` se retienen entre cuadros: `spec/blur_cache.md`.

Una caja en flujo con `opacity` y cajas dentro es además una raíz diferida (`bt_fades`, `spec/box_engine.md`): su subárbol
entero se compone en UN grupo. Abierto: una caja atenuada anidada dentro de otra raíz atenuada.

## Líneas compartidas entre pasadas (tanda 160)

Una caja posicionada en línea tiene su texto en la misma línea que el texto de su padre, y cada uno se pinta en
una pasada distinta. `rc_layout.mixed` lista esas líneas; cada pasada (`w->frag_pass`) pinta solo sus fragmentos.
**Dado** `a <span style="position:relative">b</span> c`, **entonces** los tres se ven (antes `b` desaparecía).

Las filas de una caja se pintan junto a ella solo si abre un grupo (opacidad, mezcla, filtro) y la línea no tiene
texto de una caja interior: el rótulo de un botón quedaba debajo de su botón en todo contexto de apilamiento.

## z negativo (tanda 160)

`bt_behind_root`/`bt_behind_count` separan los contextos con z negativo del nivel raíz: se pintan tras el fondo del
lienzo y antes del flujo. `bt_defer_roots` aplaza además un subárbol en flujo cuando contiene uno que debe ir
después. Ejemplo: `examples/stack-behind.html`.
