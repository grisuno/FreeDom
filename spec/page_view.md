# Especificación: `page_view`

> Puente Hito 5→6 (renderizado de HTML). Estado: **VERDE** (núcleo puro). Metodología: SDD + TDD.
> Esta spec es el contrato; `tests/test_page_view.c` lo cubre parseando HTML real con `html_parse`
> y verificando la display list resultante.

## 1. Propósito

`page_view` convierte el DOM inerte y saneado (`html_parse`) en una **display list** plana: una
lista ordenada de *runs* en línea con la estructura mínima para maquetar y pintar una página
legible — texto, **enlaces**, **imágenes**, nivel de **encabezado** y **saltos de bloque**.

Una imagen es **dato con procedencia, nunca petición**: el `src` se guarda pero **no se descarga
aquí**. La decisión de cargarla (o no) la toma `render_policy`/el orquestador; `page_view` solo la
hace visible y aporta sus dimensiones declaradas para la heurística de píxel de rastreo.

Es el dato que el worker `tab` entrega a la GUI. El renderer **no** recorre el DOM hostil ni el
texto plano sin estructura; consume esta lista. Cada run es **dato con procedencia, nunca
instrucción**: el `href` de un enlace se guarda pero **no se sigue aquí**; la navegación lo
re-valida por `secure_fetch`.

## 2. Modelo de datos

```c
typedef enum { PV_TEXT, PV_LINK, PV_IMAGE } pv_kind;

typedef struct pv_run {
    pv_kind kind;        /* texto, enlace o imagen */
    int     heading;     /* 0 = cuerpo; 1..6 = dentro de h1..h6 */
    int     block_break; /* !=0: un límite de bloque precede a este run */
    char   *text;        /* propio, NUL-terminado, UTF-8 válido (alt en PV_IMAGE) */
    char   *href;        /* propio (PV_LINK), NUL-terminado; si no, NULL */
    char   *src;         /* propio (PV_IMAGE): URL de la imagen; si no, NULL */
    int     img_w;       /* ancho declarado del <img> (px), o -1 si desconocido */
    int     img_h;       /* alto declarado del <img> (px), o -1 si desconocido */
    int     fg_rgb;      /* color del autor empaquetado 0xRRGGBB, o -1 si no hay */
    int     bg_rgb;      /* background-color del autor 0xRRGGBB, o -1 si no hay */
    int     text_align;  /* text-align del autor (css_align), 0 = sin definir */
    int     font_scale;  /* font-size del autor en porcentaje (100=normal), 0 = sin definir */
    int     line_scale;  /* line-height del autor en % de la caja de línea, 0 = sin definir */
    int     text_decoration; /* text-decoration del autor (OR de CSS_DECO_*; 0=none, -1=sin definir) */
    /* Extensiones de presentación de texto del autor (Hito 23b-6), gateadas por caps.css. */
    int     font_family;     /* css_font_family, 0 sin definir */
    int     text_transform;  /* css_text_transform, 0 sin definir */
    int     letter_spacing;  /* px con signo, PV_LEN_UNSET sin definir */
    int     word_spacing;    /* px con signo, PV_LEN_UNSET sin definir */
    int     shadow_dx, shadow_dy; /* offsets de text-shadow px */
    int     shadow_color;    /* 0xRRGGBB, o -1 (sin sombra) */
    int     opacity;         /* 0..100, o -1 (sin definir) */
    int     valign;          /* css_valign, 0 sin definir */
    int     text_indent;     /* px con signo (sangría 1ª línea), PV_LEN_UNSET sin definir */
    int     white_space;     /* css_white_space, 0 sin definir */
    int     cont_id;     /* contenedor flex/grid de autor mas cercano, o -1 */
    int     cont_display;/* bx_display del contenedor (flex/grid), o 0 */
    int     cont_gap;    /* gap del contenedor en px */
    int     cont_justify;/* fx_justify del contenedor */
    int     cont_cols;   /* columnas del grid, o 0 */
    int     cont_item;   /* ordinal del ITEM (hijo directo del contenedor) al que
                          * pertenece el run dentro de su contenedor, o -1. Runs
                          * consecutivos con el mismo (cont_id, cont_item) son
                          * fragmentos del MISMO item (fluyen juntos en una celda). */
    /* Flex por-item (Stage 3): del css_style del ITEM (el hijo directo del contenedor
     * en la cadena de ancestros del run) + la direccion del contenedor. Estructura,
     * como cont_* (render_doc los propaga siempre). */
    int     flex_grow;      /* x100 (1.0 -> 100), o -1 (sin definir -> CSS 0) */
    int     flex_shrink;    /* x100, o -1 (sin definir -> CSS 1.0) */
    int     flex_basis;     /* px >= 0, CSS_LEN_AUTO, o CSS_LEN_UNSET (-> auto) */
    int     flex_order;     /* con signo, o CSS_LEN_UNSET (-> 0) */
    int     flex_direction; /* css_flex_direction del CONTENEDOR, 0 (-> row) */
    /* flex-wrap / row-gap / align-items (CONTENEDOR) + align-self (ITEM). Estructura
     * como el resto de cont_*/flex_* (render_doc los propaga siempre). */
    int     cont_wrap;        /* css_flex_wrap del contenedor, 0 (-> nowrap) */
    int     cont_row_gap;     /* px >= 0, o -1 (sin definir -> cae a cont_gap) */
    int     cont_align_items; /* css_align_kw del contenedor (align-items) */
    int     flex_align_self;  /* css_align_kw del ITEM (align-self); UNSET/AUTO
                               * -> usa cont_align_items */
    /* Box model del autor pre-resuelto a px (Hito 23b-3), gateado por caps.css. */
    int     box_l;       /* inset izquierdo px (padding-left + margin-left no-auto), 0 */
    int     box_r;       /* inset derecho px (padding-right + margin-right no-auto), 0 */
    int     box_w;       /* tope de ancho de contenido px (min width/max-width), 0 = sin tope */
    int     box_center;  /* 1: margin: 0 auto (centrar dentro del ancho disponible) */
    int     box_mt;      /* override de margen superior px, o PV_LEN_UNSET (usa el UA) */
    int     box_mb;      /* override de margen inferior px, o PV_LEN_UNSET (usa el UA) */
} pv_run;

typedef struct pv_view { pv_run *runs; size_t count; size_t cap; } pv_view;
```

En un run que no es imagen, `src == NULL` y `img_w == img_h == -1`. En un `PV_IMAGE`, `text` es el
texto alternativo (`alt`, puede ser cadena vacía) y `href == NULL` (la imagen no es un enlace).

**CSS de autor (Hito 23) — `<style>` + `style=` en línea.** La presentación del autor ya no sale solo
del `style` en línea: `pv_build_full` concatena los bloques `<style>` del documento (head incluido,
acotado a 1 MiB) y los parsea **una vez** con el módulo puro `[[css]]` en una hoja acotada. Por cada
ancestro de un run se calcula su `css_style` (reglas de la hoja + su propio `style=`, ganando el
inline; `[[css]]` hace la cascada por especificidad y orden), y se fusionan los campos heredables
desde el ancestro más cercano.

**El recorrido llega al elemento RAÍZ (2026-08-11).** La herencia CSS empieza en `<html>`, no en el
raíz de *render*. `resolve_context` cortaba en `if (p == base) break;` con `base == <body>`, así que
**toda declaración `html { ... }` se descartaba en silencio** — `font-size`, `color`, `font-family`.
Como `html{font-size:90%|62.5%|...}` es idioma corriente, eso era un **multiplicador de tamaño de
toda la página**: el texto quedaba a 16 px cuando el autor pedía otra cosa, y además envolvía antes,
componiendo en alto. El corte se eliminó: por encima de `<html>` solo está el nodo documento, que no
es elemento, de modo que el bucle termina igual y sigue **acotado por la profundidad del DOM**.
Ojo con la trampa que lo escondía: `rem_rebase` (`[[css]]`) ya leía el `font-size` de la raíz para
reescribir unidades `rem`, así que `rem` funcionaba **mientras el texto heredado no**. El cálculo por elemento usa **`css_resolve_el`**: `cch_element_style` (módulo `css_chain`, extraído de page_view por anti-monolito)
arma la **cadena de ancestros** del elemento (`fill_css_node` extrae tag/id/clases/atributos por
nivel, acotada a 32 → fail-closed) y se la pasa al módulo, de modo que los **combinadores
descendiente (`A B`) e hijo (`A > B`)** resuelven sobre el DOM real. Desde el **Hito 23b-9** la
cadena lleva además el **contexto de hermanos**: `sibling_position` calcula `nth`/`nsib` (índice
1-based entre hermanos-elemento / total, caminata acotada por `CCH_NTH_MAX` (1024) → más allá
lee 0 = desconocido, fail-closed) **para cada nodo de la cadena** (así `tr:nth-child(even) td`
restringe a un ancestro), y el **sujeto** recibe su cadena de hermanos previos (`prev`), acotada a
`CCH_SIB_MAX` (16), cada hermano compartiendo el padre del sujeto y derivando su posición —
con eso los **combinadores hermanos `+`/`~`** y las **pseudo-clases estructurales** resuelven
sobre el DOM real (un `+`/`~` en un compuesto no-sujeto falla cerrado: los ancestros no llevan
`prev`). El subconjunto soportado: selectores simples/compuestos (tipo, `.clase`, `#id`, `*`,
grupos por coma) + combinadores descendiente/hijo/**adyacente `+`/general `~`** + selectores de
atributo + el subconjunto de **pseudo-clases** del Hito 23b-9 (`:link`/`:visited`/`:hover`-familia/
`:root`/`:first-child`/`:last-child`/`:only-child`/`:nth-child()`/`:nth-last-child()`/`:checked`/
`:disabled`/`:enabled`; ver `spec/css.md`) y las propiedades `color`, `background[-color]`,
`text-align`, `font-size`, `font-weight`, `font-style`, `display`. **Seguridad:** `[[css]]` descarta
cualquier valor con `url(` y toda `@`-regla, así que el CSS de autor **nunca telefonea a casa** ni abre
una baliza de rastreo; es contenido hostil, por eso se fuzzea (`make fuzz-css`/`fuzz-pv`).

**Color del autor (`fg_rgb`):** sale del ancestro más cercano cuyo `css_style` fije `color` (regla de
`<style>` o `color:` en línea), con el `<font color>` legacy como respaldo cuando ninguna declaración
CSS ganó; `background-color` nunca se confunde con `color`; valor no parseable → -1. Es dato de
presentación: `render_doc` solo lo propaga con `caps.css`, y nunca implica red. Los `pv_append*`
inicializan `fg_rgb` a -1; `pv_set_color` lo fija en el último run.

**Alineación y tamaño del autor (`text_align`/`font_scale`/`line_scale`):** `text_align` es el `text-align`
heredado (un `css_align`: 0 sin definir, 1 izquierda, 2 centro, 3 derecha, 4 justificado); `font_scale` es el
`font-size` en porcentaje (100 = normal; `px` relativo a 16px, `em`/`rem`/`%` y palabras clave), 0 si
no se define; `line_scale` es el `line-height` en % de la caja de línea natural (unitless×100 o `%`; `normal`
o `px`/`em` absolutos → 0). Los tres del ancestro más cercano que los fije. Mismo gate de presentación que los colores
(`render_doc` los propaga solo con `caps.css`); `pv_set_text_style` los fija en el último run.

**Decoración del autor (`text_decoration`):** OR de `CSS_DECO_UNDERLINE`/`CSS_DECO_LINE_THROUGH`/
`CSS_DECO_OVERLINE` resuelto del ancestro más cercano que fije `text-decoration` (incluido `none` → 0,
que p.ej. quita el subrayado de un `<a>`); -1 = sin definir. Presentación gateada por `caps.css` como los
colores; `pv_set_text_style` lo fija en el último run (4º argumento).

**Extensiones de presentación de texto del autor (Hito 23b-6).** Once campos de run más —
`font_family`, `text_transform`, `letter_spacing`, `word_spacing`, `shadow_dx`/`shadow_dy`/
`shadow_color`, `opacity`, `valign`, `text_indent`, `white_space` — resueltos del **ancestro más
cercano** que fije cada uno (heredan en CSS) por `resolve_context` (vía la struct interna `pv_text_ext`
+ `pv_text_ext_merge`) y fijados con el setter dedicado **`pv_set_text_ext`** (no se amplió de nuevo
`pv_set_text_style`). Presentación gateada por `caps.css` como los colores. Defaults sin autor:
`font_family`/`text_transform`/`valign`/`white_space` = 0, `letter_spacing`/`word_spacing`/`text_indent`
= `PV_LEN_UNSET`, `shadow_color`/`opacity` = -1, `shadow_dx`/`shadow_dy` = 0. El `list-style-type`
también se resuelve en la fusión, pero **no es un campo de run**: `list_marker` lo consume para elegir el
glyph/numeración del marcador del `<li>` (disc/circle/square/decimal/alpha/roman; `none` ⇒ sin marcador),
que se hornea en el texto del run — estructura, no gateada.

**Extensiones 2026-07-10 (`image_rendering`, `caret_color`).** Dos campos heredables más en la misma
fusión `pv_text_ext`: `image_rendering` (`css_image_rendering`; `pixelated`/`crisp-edges` piden filtro
nearest-neighbour al escalar la imagen decodificada) y `caret_color` (0xRRGGBB o -1; tiñe el caret de un
control de formulario enfocado; `auto` ⇒ -1). Mismo gate `caps.css` aguas abajo. `pv_set_text_ext` pasa
a recibir la struct completa (`const pv_text_ext *`, ahora pública en `page_view.h`) en lugar de una
lista posicional de ints — con 20+ campos la firma posicional era deuda técnica.

**`pointer-events` y `content-visibility` (caja, no run).** `pointer-events` viaja en `pv_box_def`
(como `cursor`): la GUI resuelve el valor por la cadena de cajas ancestras y, con `none`, excluye el
elemento del hit-testing (hover/click/cursor). `content-visibility: hidden` **no** añade campo: se
pliega en `pv_box_def.visibility` (⇒ `CSS_VIS_HIDDEN`, si `visibility` no estaba fijada) al construir
la definición — misma simplificación documentada que `visibility: collapse` (se salta el pintado, se
reserva el espacio).

**`display:none` (estructura).** Un run cuyo elemento o algún ancestro tenga `display:none` (de la hoja
o en línea) **no se emite** (`in_hidden_subtree`). Es visibilidad estructural: se aplica siempre,
independiente de `caps.css` (el contenido oculto sigue oculto, como el caso `display:none` con JS off).
`font-weight`/`font-style` del autor, cuando el ancestro más cercano los fija, ganan al énfasis por
etiqueta (`<b>`/`<em>`); si no, sigue el énfasis por etiqueta.

**Modo sin distracciones (reader).** `pv_build_full(doc, js, reader, prefers_dark, out)` con
`reader != 0` descarta los subárboles de chrome (`<nav>`/`<header>`/`<footer>`/`<aside>`,
`in_boilerplate_subtree`) y emite solo el contenido principal. Determinista, no extracción heurística
de artículo. La hoja de autor se sigue resolviendo; el orquestador decide aplicarla o no (en reader
apaga `caps.css`/imágenes).

**Modo oscuro automático (Hito 23b).** `prefers_dark` se pasa a `css_parse_media` como contexto de
medios: con `prefers_dark != 0`, las reglas del autor bajo `@media (prefers-color-scheme: dark)` se
aplican (`screen`, `min/max-width` contra un ancho normalizado de 1920px, `print` excluido en pantalla).
El worker no conoce el ancho real de la ventana (anti-fingerprint); la GUI deriva `prefers_dark` del
tema oscuro y re-renderiza desde caché al cambiar de tema (con `caps.css` activo).

**Background-color del autor (`bg_rgb`):** se extrae solo del longhand `background-color:` del atributo
`style` (el shorthand `background` y el atributo legacy `bgcolor` quedan fuera de alcance), parseado
por `css_color`. En CSS `background-color` **no hereda**; en este modelo plano se toma del ancestro más
cercano que lo fije, de modo que el fondo de un bloque se ve tras su texto. Mismo gate de presentación
que `fg_rgb` (`render_doc` lo propaga solo con `caps.css`); los `pv_append*` lo inicializan a -1 y
`pv_set_bgcolor` lo fija en el último run.

**Contenedor flex/grid del autor (`cont_*`):** por cada run se busca el ancestro más cercano cuyo
`display` computado sea `flex` o `grid`. Desde el **Hito 23b-2** ese `display` y sus parámetros
(`gap`, `justify-content`, `grid-template-columns`) salen de la **cascada de `[[css]]`** — la misma
`css_style` que ya se resuelve por ancestro (hoja `<style>` + `style=` inline, inline gana) — no de un
parser inline propio (que se eliminó). El número de columnas mapea a `css_justify`→`fx_justify`
(`[[flex_layout]]`). Los runs de un mismo contenedor comparten `cont_id` (registro en orden de
documento, -1 = ninguno); se guardan además su `display`, el `gap` (px), `justify-content` y, en grid,
las columnas de `grid-template-columns` (cuenta de tracks, `[1, PV_MAX_GRID_COLS]`; `[[css]]` expande
`repeat(N, ...)` y cuenta `minmax(...)` como un track desde la expansión de layout CSS — los *pesos*
`fr`/tamaños de track siguen sin resolver, cada track maqueta como columna de igual ancho). Junto al
contenedor viajan también, desde esa misma expansión, `flex-wrap`/`row-gap`/`align-items`
(`cont_wrap`/`cont_row_gap`/`cont_align_items`). Es **estructura, no estilo de autor**: `render_doc` lo
propaga **siempre** (desacoplado de `caps.css`, doctrina "Layout != estilo de autor"); solo los
*colores*/`text-align`/`font-size` de autor quedan gateados por `caps.css`. Los `pv_append*`
inicializan `cont_id` a -1 y `cont_wrap`/`cont_align_items` a 0, `cont_row_gap` a -1;
`pv_set_container` fija los ocho campos en el último run. El `background` shorthand y `bgcolor` legacy
siguen fuera de alcance.

**Whitespace entre bloques (no pinta).** Un run de **solo espacios** que **iniciaría un bloque**
(le tocaría `block_break`) **no se emite**, y el break queda **pendiente** para el siguiente run con
contenido (`pending_break`), que abre el bloque normalmente. Es la regla CSS de cajas anónimas: el
whitespace entre cajas de nivel de bloque no genera caja alguna (y el whitespace al inicio de línea
colapsa). Sin esta regla, cada newline del HTML fuente entre `<div>`s/`<p>`s pintaba una **línea vacía
de ~26px** (en Wikipedia: 412 runs así ⇒ ~11.000px de página en blanco). Un run de solo espacios en
**medio** de un bloque (sin `block_break`: el separador entre dos inlines, `<b>a</b> <i>b</i>`) se
sigue emitiendo — ese espacio es contenido. Caso particular ya existente (Stage 3): el de solo
espacios **hijo directo** del elemento contenedor flex/grid tampoco se emite aunque no lleve break
(CSS: el whitespace entre items no crea items anónimos). El separador inter-celda de las tablas
fluidas no se ve afectado (se emite por otro camino y lleva `cont_id == -1`, sin break).
**Whitespace en estructura de tabla (CSS 2.1 §17.2.1).** Un run de solo espacios cuyo **padre
directo** es estructura de tabla que no es celda (`<table>`/`<tbody>`/`<thead>`/`<tfoot>`/`<tr>`/
`<colgroup>`) se emite o no según sus VECINOS: solo se descarta cuando ningún vecino es material
de celda anónima. Vecino material = elemento sin rol de tabla (`<span>`/`<a>`/…, que compartirá
una celda anónima con el espacio) o texto con contenido; se mira a través de texto en blanco
(acotado). Así `<tr> <td>a</td> <td>b</td> </tr>` sigue descartando (vecinos celda/fila ⇒
estructural, el grid no se parte) pero `<div style="display:table"><span>a</span>
<span>b</span></div>` conserva su espacio (`a b`, WPT css-tables/anonymous-table-ws-001).
Sin esta regla ese run partía la corrida contigua de ítems del grid
sintetizado de la tabla (el motor de layout agrupa ítems **contiguos**), tirando cada celda a su
propia fila: una tabla de datos de 2 columnas colapsaba a una lista vertical de 1 columna. Texto
no-whitespace ahí (raro; los navegadores lo foster-parentean) se deja intacto.

**Identidad de ítem del contenedor (`cont_item`).** Cada run de un contenedor lleva el **ordinal del
ítem** al que pertenece: el elemento **hijo directo** del contenedor en la cadena de ancestros del run
(el mismo elemento del que salen los `flex_*` por-item). Runs consecutivos del mismo hijo comparten
ordinal — así los **fragmentos inline de un mismo párrafo** (`texto <a>link</a> texto`) forman UN ítem
que fluye junto en una celda, en vez de N ítems de una línea cada uno (el bug del lead de Wikipedia:
"the / free / encyclopedia that / anyone can edit" uno por línea). Texto directamente dentro del
contenedor (ítem anónimo, sin elemento intermedio) recibe un ordinal propio por run. Las **celdas de
tabla recolectadas** reciben un ordinal por celda (cada celda sigue siendo su propio ítem del grid —
sin regresión de tablas de datos). El ordinal es por-contenedor y crece en orden de documento; la
interrupción por un contenedor anidado no rompe la continuidad del ítem del contenedor externo.
Estructura como `cont_*`: `render_doc` lo propaga siempre, sin gate de `caps.css`; default -1.
`pv_set_cont_item` lo fija en el último run.

**Flex por-item (`flex_*`, Stage 3).** Junto al contenedor se capturan los valores flex del **item**:
el elemento de la cadena de ancestros del run visitado inmediatamente **antes** del contenedor (su
hijo directo en ese camino — el flex item CSS real). De su `css_style` ya resuelta salen
`flex_grow`/`flex_shrink` (x100, -1 sin definir), `flex_basis` (px / `CSS_LEN_AUTO` / `CSS_LEN_UNSET`)
y `flex_order` (`CSS_LEN_UNSET` sin definir); `flex_direction` sale del `css_style` del **contenedor**
(0 = sin definir = `row`). El mismo elemento ITEM aporta también `align-self`
(`flex_align_self`, `css_align_kw`, 0/`CSS_AK_UNSET` si no se fijó — la GUI entonces usa el
`align-items` del contenedor). Dado que el texto directamente dentro del contenedor (item anónimo) no
tiene elemento intermedio, lleva los defaults. Es **estructura** como `cont_*`: `render_doc` lo propaga
siempre, sin gate de `caps.css`. `pv_set_flex` fija los seis campos en el último run. Runs del camino
de celdas de tabla (grid sintetizado) llevan los defaults. Fuera de alcance: `grid-template-rows`/
`grid-column`/`grid-row: span N` (resueltos en `css_style` por el Hito 23b-7, aún no consumidos aquí —
cada item de grid sigue ocupando exactamente una celda), alineación en el eje cruzado de GRID
(`align-items`/`align-self` solo llegan al pintor para contenedores FLEX).

**Box model del autor (`box_*`, Hito 23b-3).** Por cada run se resuelve una caja horizontal del
**ancestro de bloque más cercano que declare alguna propiedad de caja** (`margin`/`padding`/`width`/
`max-width` en la `css_style` ya resuelta por ancestro). Se pre-calculan a px: `box_l`/`box_r` =
`padding` + `margin` no-`auto` de cada lado; `box_w` = `min(width, max-width)` (0 = sin tope);
`box_center` = 1 si `margin-left`/`margin-right` son ambos `auto` con `box_w` (`margin: 0 auto`). El
**override de margen vertical** (`box_mt`/`box_mb`) se toma del **bloque hoja propio** del run (no de
un wrapper externo), por eso un run cuyo bloque hoja no fija márgenes lleva `PV_LEN_UNSET` y la GUI usa
el margen UA. Así el `max-width`/centrado de un wrapper alcanza a todos sus descendientes (comparten el
ancestro), pero su margen vertical no se duplica en cada bloque interno. La geometría horizontal final
(inset/cap/centrado dentro del ancho disponible) la calcula `bx_place` (`[[box_style]]`, puro). Es
**presentación del autor**, gateada por `caps.css` igual que los colores/`text-align`/`font-size`
(`render_doc` la propaga solo con `caps.css`; las cajas de autor pueden encoger el contenido a lo
ilegible, así que Privacy/Secure by Default las mantiene apagadas hasta el opt-in). `pv_set_box` fija
los seis campos en el último run; `pv_append*` los inicializan a 0/`PV_LEN_UNSET`. Fuera de alcance v1:
`padding-top/bottom`, `border`, `box-sizing`, `%`/viewport y la composición de cajas anidadas.

## 3. API

```c
pv_status pv_build(const hp_document *doc, pv_view **out); /* == pv_build_full(doc,0,0,0,out) */
pv_status pv_build_ex(const hp_document *doc, int js_enabled, pv_view **out); /* reader=0, prefers_dark=0 */
pv_status pv_build_full(const hp_document *doc, int js_enabled, int reader,   /* reader: sin distracciones */
                        int prefers_dark, pv_view **out);                     /* prefers_dark: auto dark mode */
pv_view  *pv_new(void);                                    /* vista vacía (deserializador IPC) */
pv_status pv_append(pv_view *v, pv_kind kind, int heading, int block_break,
                    const char *text, const char *href);   /* texto/enlace; copia text/href */
pv_status pv_append_image(pv_view *v, int heading, int block_break,
                          const char *alt, const char *src, int w, int h); /* PV_IMAGE */
void          pv_set_color(pv_view *v, int fg_rgb);        /* color del autor del ultimo run */
void          pv_set_bgcolor(pv_view *v, int bg_rgb);      /* background-color del ultimo run */
void          pv_set_text_style(pv_view *v, int text_align, int font_scale, int line_scale, int text_decoration); /* align/font/line-height/decoration del ultimo run */
void          pv_set_container(pv_view *v, int cont_id, int cont_display,
                               int cont_gap, int cont_justify, int cont_cols,
                               int cont_wrap, int cont_row_gap, int cont_align_items); /* contenedor */
void          pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis,
                          int flex_order, int flex_direction, int flex_align_self); /* flex por-item */
void          pv_set_cont_item(pv_view *v, int cont_item);  /* ordinal de item del ultimo run */
void          pv_set_box(pv_view *v, int box_l, int box_r, int box_w,
                         int box_center, int box_mt, int box_mb); /* box model del ultimo run */
void          pv_free(pv_view *v);
size_t        pv_count(const pv_view *v);
const pv_run *pv_at(const pv_view *v, size_t i);
```

Diseño orientado a prueba: el modelo y `pv_append` son puros y testeables directamente;
`pv_build` se ejercita parseando HTML con `html_parse` y comprobando la lista.

## 4. Semántica de `pv_build`

Recorre el subárbol del `<body>` (si no hay, el documento) de forma **iterativa** (sin recursión:
la profundidad la controla el atacante). Para cada **nodo de texto**:

- **Subárboles invisibles**: se ignora el texto cuyo ancestro sea `script`, `style`, `head`,
  `title`, `noscript` (con JS activo), o `video`/`audio` (2026-07-19: el contenido interno de
  un elemento de media es fallback para motores SIN soporte; este motor pinta el elemento
  mismo como `PV_VIDEO`, así que el fallback no se muestra nunca — igual que todo motor
  moderno. Candado: `test_build_video_fallback_suppressed`).
- **Selección de `<source>` (2026-07-19)**: un `<video>`/`<audio>` sin `src` directo elige
  entre sus `<source>` hijos **por `type`**: gana el primero cuyo type contenga
  `mpegurl`/`mp2t`/`mp4` (lo que el pipeline de media reproduce nativo); si ninguno,
  el primero con `src`. Candado: `test_build_video_source_type_preference`.
- **Colapso de espacios**: las secuencias de espacios ASCII (` \t\n\r\f`) se colapsan a un solo
  espacio. Un run que queda vacío se descarta.
- **Enlace**: si el ancestro más cercano es un `<a>` con `href`, el run es `PV_LINK` y lleva ese
  `href`; si no, `PV_TEXT` con `href == NULL`.
- **`<iframe src>` visible y navegable (2026-09-29, fase captcha)**: un `<iframe>` con `src`
  no vacío se emite como run `PV_LINK` con `href = src` (crudo, como llega del markup; la
  resolución a absoluta la hace la navegación al clicar, `ln_resolve`) y texto
  `Embedded frame: <src>` (truncado a ~1 KiB, display-only). Sin `src` se ignora (nada que
  mostrar, igual que `<video>` sin fuente). Respeta `display:none`, reader-boilerplate y
  subárboles invisibles, igual que `<img>`/`<video>`. No fetchea nada: mostrar el enlace
  no abre sockets (el fetch del contenido del iframe sigue gateado por `net` en
  `jd_process_iframes`, solo allow∩js). Por eso no requiere flag de confianza y no cruza
  nada nuevo por el IPC (reusa `PV_LINK`+`href`, ya cableado en `write_view`/`read_view`).
  Dado un `<iframe src='https://google.com/recaptcha/...'>` cuando se construye la vista
  entonces hay un run `PV_LINK` con ese `href` y el usuario puede navegar al challenge y
  resolverlo; dado un `<iframe>` sin `src` entonces ningún run nuevo. Candados:
  `test_build_iframe_emits_navigable_link`, `test_build_iframe_without_src_ignored`,
  `test_build_iframe_display_none_hidden`.
- **Encabezado**: `heading` = nivel (1..6) del ancestro `h1..h6` más cercano, o 0.
- **Énfasis inline**: `bold` = 1 si algún ancestro es `<b>/<strong>/<th>`; `italic` = 1 si algún
  ancestro es `<i>/<em>`. Es estructura (peso/inclinación del glifo), se transporta por defecto y
  **no** está gateado por `caps.css`.
- **Texto recolectado nunca incluye fuente no renderizada.** Los tres caminos que aplanan un
  subárbol a texto (`collect_text`: valor de `<textarea>`, etiqueta de `<button>`, celda de
  tabla recolectada) **saltan** el texto bajo un `<style>`/`<script>`/`<head>`/`<title>`
  descendiente. Con JS vivo el parser conserva los nodos `<script>` (`strip_scripts=0`), así
  que sin este guard el markup real de google.com (elementos `<style>` dentro de botones,
  `<script>` dentro de celdas) pintaba CSS/JS crudo como contenido. Candado:
  `test_build_collected_text_skips_style_and_script`.
- **Tablas**: cada celda `<td>/<th>` **hoja** se emite como **un** run de texto recolectado (su
  markup interno se aplana a texto plano, no se re-emite), anotado como item de un contenedor
  **grid**: `cont_id` = id de la `<table>` ancestro **más cercano** de la celda, `cont_display` =
  `GRID`, `cont_cols` = la fila más ancha de **esa** tabla (máx. celdas por `<tr>`, en
  `[1, PV_MAX_GRID_COLS]`). `<th>` es negrita. Así la capa de presentación reusa el motor flex/grid
  (`box_tree`) y las celdas se alinean en columnas. `colspan`/`rowspan`: «Cada celda lleva su fila
  y su columna».
  - **Ancho automático de columna (`is_table`, 2026-08-10).** El grid de una tabla se
    **sintetiza** acá, así que hay que poder distinguirlo de un `display:grid` de autor: el
    descriptor lleva `pv_cont_def.is_table = 1` (hilvanado por `write_view`/`read_view` —
    el arreglo de campos pasa de `21` a `22 + PV_GRID_TRACKS`,
    `[[freedom-render-pipeline-ipc]]`).

    **Dado** una tabla sin `grid-template-columns` de autor y sin `colspan`
    **cuando** se maqueta
    **entonces** cada columna mide **el ancho de su celda más ancha** (CSS 2.1 §17.5.2,
    *automatic table layout*) y la tabla **encoge** a la suma, en vez de repartir el ancho
    en partes iguales. Si la suma no cabe, las columnas se escalan proporcionalmente.

    **Dado** un `display:grid` de autor (o una tabla con `colspan`)
    **entonces** el reparto en partes iguales queda **byte-idéntico**: solo `is_table` entra
    en este camino.

    El medidor vive en `layout_container` (necesita métricas de Cairo): `measure_item_content_w`
    por celda **más su propio padding/borde/margen** — medir solo el texto deja cada celda
    desbordando su columna por su padding. El track se toma con **techo, nunca redondeo**: un
    track medio píxel más angosto que su celda más ancha la parte en dos líneas, que es
    exactamente lo que el ancho por contenido viene a evitar.
  - **La caja de ítem de una celda no puede ser la del `<body>` (2026-08-10).** Como el grid es
    sintetizado, `page_view` no estampa `cont_box_id` en los runs de celda; sin ese límite la
    búsqueda de la caja de ítem caminaba hasta la caja **más externa** y cada celda adoptaba la
    del `<body>`, heredando su padding: cada fila reservaba ~78px en vez de ~38px y la tabla
    salía al doble de alto que en Firefox. `layout_container` deriva el límite como **la caja
    que comparten todas las celdas** (`band_common_box`), y el `reconcile` del contenedor usa
    la misma, así la tabla conserva el padding del `<body>` en vez de arrancar en `x = 0`.
  - **La celda recolectada resuelve su presentación de autor (Hito 23b-9).** El run recolectado
    llama `resolve_context` **en el elemento celda** (no solo en nodos de texto): las reglas
    propias del `td`/`th` (`td{color}`) y la herencia de fila/tabla (zebra
    `tr:nth-child(even){background}`, `tr:first-child{font-weight:bold}`) aterrizan en el run
    (fg/bg/negrita/itálica/align/font/line/deco/text-ext), gateadas por `caps.css` como toda
    presentación. `resolve_context` ahora **arranca en el propio elemento** cuando `n` es un
    elemento (celda/input/imagen); para nodos de texto sigue arrancando en el padre. La
    geometría no cambia: la anotación de contenedor sigue siendo la grilla de la tabla y la
    caja/decoración de autor no se aplica a items de grid (v1). Encontrado con `--dump-dom`
    (Principio 6): antes la ruta de celda nunca resolvía estilos y `td{color}` se perdía en
    silencio. Candado: `test_build_table_cell_author_styles`. En el painter, el **fondo de un
    item de contenedor pinta su propia columna** (`rc_row.bg_w`; antes se descartaba con
    "out of scope (basic)").
  - **Celda rica = ítem real de la rejilla (2026-11-12).** Aplanar una celda a un único run
    solo es fiel cuando la celda ES texto. Una celda **rica** — sin tabla anidada, de una tabla
    que no fluye, y cuyo subárbol contiene un `<br>`, un elemento reemplazado o control
    (`img`/`svg`/`picture`/`video`/`canvas`/`input`/`button`/`select`/`textarea`), un elemento de
    bloque, o texto **fuera** de su única ancla — **no se recolecta: se recorre**, y
    `resolve_context` anota cada run de su subárbol con el contenedor de la tabla
    (`GRID`, `cols`, `is_table`) y la **celda como ítem** (`cont_item` = ordinal de la celda;
    `colspan`/`rowspan` de la celda). El contenido conserva así su propia estructura (saltos de
    `<br>`/bloque, enlaces, énfasis, imágenes) dentro de su columna.
    **Dado** `<td><figure><img><figcaption>C</figcaption></figure></td><td><a><b>T</b></a><br>d</td>`
    **cuando** se construye la vista **entonces** la imagen, `C`, `T` y `d` llevan el `cont_id`
    de la tabla; imagen y `C` comparten `cont_item`; `T` (enlace) y `d` (texto, **no** enlace)
    comparten otro; `d` abre línea (`block_break`).
    Antes: la imagen salía **sin** pertenencia y partía el run contiguo del grid (cada celda a su
    propia fila: el bloque «Otros proyectos» de la portada de Wikipedia medía +2000 px), el `<br>`
    se perdía y todo el texto de la celda se volvía enlace. Las celdas no ricas (solo texto, o
    exactamente un ancla que envuelve todo el texto) siguen recolectadas, y una celda vacía
    sigue emitiendo su run `" "` para ocupar la columna. Candado:
    `test_build_table_rich_cell_is_grid_item`.
  - **Una caja de tabla sin celdas no es una tabla anidada (2026-11-12).** `display:table` sobre
    un envoltorio sin descendientes de rol celda (el `<figure class="mw-halign-center">` de
    MediaWiki) es un bloque encogido a su contenido: la celda que lo contiene sigue siendo hoja
    de SU tabla. Candado: `test_build_table_cellless_display_table_is_not_nested`.
  - **La caja de una tabla es la que comparten sus celdas, nunca la del contenedor de autor que
    la rodea (2026-11-12).** La ruta de celda recolectada ya no copia `cu_cont.box_id` (la caja
    del flex/grid de autor más cercano) al descriptor de la tabla: el layout deriva la caja
    común (`band_common_box`) también para una tabla ANIDADA en un ítem
    (`layout_container`, segmento anidado), igual que en el nivel raíz. Antes la tabla
    arrancaba en el borde del ítem y cada celda reabría las cajas intermedias (una copia con
    padding/borde del envoltorio por celda). Candados E2E:
    `test_dump_layout_nested_table_inside_item_box`,
    `test_dump_layout_table_cells_do_not_reopen_wrappers`.
  - **Toda celda con estructura es un ÍTEM de la rejilla de su tabla (2026-11-16, reemplaza
    «multi-link = FLUJO» y «una ancla = run-link»).** Una celda con cualquier `<a href>`,
    control, reemplazado, bloque o tabla anidada se **recorre**: cada run sale con el
    contenedor de la tabla y la celda como ítem, así un link conserva su propio estilo y
    destino. Solo la celda de texto puro se recolecta en un run. Antes una tabla con una
    celda de ≥ 2 enlaces caía entera a flujo (Hacker News: sin columnas, sin ancho, sin
    centrado), y una celda con un enlace perdía el estilo de su `<a>`.
    **Dado** `<tr><td>1.</td><td><a>T</a> (<a>s</a>)</td></tr>` **entonces** los dos enlaces
    son `PV_LINK` con su href, comparten `cont_item`, y la tabla es un contenedor `is_table`.
    Candados: `test_build_multilink_table_flows_links`, `test_build_flow_table_row_is_one_block`.
  - **Cada celda lleva su fila y su columna (`grid_row_start`/`grid_col_start`).** La columna
    es la suma de los `colspan` de las celdas anteriores de su fila; la fila, su ordinal entre
    las filas de la tabla (las vacías cuentan). Sin eso la auto-colocación del grid deslizaba
    las celdas de la fila siguiente al hueco de una fila corta o de un `colspan`. Una celda
    que es contenedor (tabla anidada) lo lleva como líneas de grid en el descriptor
    (`item_row_start`/`item_col_start`/`item_col_span`). Índice por tabla en un `pv_ptrmap`
    (filas numeradas UNA vez, conteo de columnas memoizado: recalcularlo por run costaba 60 ms
    en Hacker News). Un `rowspan` ocupa su columna en las filas siguientes y desplaza sus celdas (HTML §4.9.12).
  - **Atributos de presentación** (`width`, `align`, `bgcolor`, `nowrap`, `<center>`): módulo
    puro `pres_hints`, aplicado en el único punto donde se resuelve el estilo de un elemento
    (`cached_element_style_ref`), solo sobre campos que la cascada dejó sin declarar.
    `spec/pres_hints.md`. Una celda-ítem con fondo genera caja (la barra naranja de HN).
  - **Anchos de columna:** `spec/table_layout.md` (módulo puro `tl_`); el lado confiable mide
    las celdas y maqueta la tabla por tramos de filas (`layout_table`).
  - **Tablas anidadas (celda = contenedor, no hoja).** Una celda que contiene una `<table>`
    descendiente es una **hoja = no**: NO se recolecta como un run (eso aplanaría todo su subárbol).
    Es un **contenedor estructural** que se recorre normalmente, de modo que las celdas de la tabla
    interna se recolectan **cada una por separado** contra **su** tabla (la interna): cada tabla
    aporta su propio `cont_id`/`cont_cols`. La supresión de re-emisión (`in_collected_cell`) solo
    aplica al texto cuya celda `<td>/<th>` ancestro **más cercana es hoja** (la que lo recolectó); el
    texto directo de una celda-contenedor se emite normal. Esto es lo que evita que un sitio legado
    que maqueta con tablas anidadas (p. ej. Hacker News: la lista de historias vive en una `<table>`
    dentro de un `<td>` de la tabla externa) colapse sus 30 filas en **un solo** run gigante: ahora
    cada celda de cada fila es un item de grid propio. Recursivo a cualquier profundidad
    (acotado por el árbol).
  - **Fila = bloque (separación por `<tr>`).** El **bloque** de una celda es su `<tr>` más
    cercano (no la tabla entera): la **primera** celda de cada fila lleva `block_break`, las
    demás de la fila lo comparten. Así, cuando una tabla **excede** el motor de grid
    (`BT_MAX_CHILDREN`=128 celdas — el caso de Hacker News, ~150 celdas), la presentación
    degrada a **una fila por línea** (las celdas de la fila fluyen en línea, salto entre filas)
    en vez de un único bloque de texto continuo. Cuando la tabla **sí** entra en el motor
    (tablas de datos chicas), el grid alinea columnas igual (el `block_break` por fila no afecta
    la geometría del grid, que la calcula `box_tree`).
- **Listas**: `indent` = profundidad de anidamiento (cantidad de ancestros `<ul>/<ol>`), 0 si no hay.
  Al **primer** run de cada `<li>` se le antepone un marcador ASCII: `"* "` (viñeta U+2022) en lista
  no ordenada, `"N. "` (ordinal 1-based entre los `<li>` hermanos) en ordenada. El marcador es texto
  normal (hereda estilo, no requiere pintado especial); el indentado lo aplica la capa de
  presentación (`indent * paso`). Atributos `start`/`value` de `<ol>` quedan fuera de alcance.
- **Salto de bloque**: `block_break != 0` cuando el bloque contenedor más cercano del run difiere
  del bloque del run anterior, o cuando un `<br>`/`<hr>` precede al run. Bloques: `body, div, p,
  h1..h6, ul, ol, li, section, article, header, footer, nav, main, aside, blockquote, pre, table,
  tr, figure, form, fieldset, dl, dt, dd`. **Excepción: un run cuyo propio elemento es
  out-of-flow (`position:absolute|fixed`) nunca lleva `block_break`** (está fuera del flujo:
  CSS 2.1 §9.7; su ruptura partía la banda del flujo y cada ítem flex con un badge
  absoluto caía en su propia línea — medido en jkanime: grilla de 4 en 1 por fila).
- **UTF-8**: `text` se normaliza a UTF-8 bien formado, porque el renderer (cairo) rechaza UTF-8
  inválido y muchas páginas llegan en codificaciones legadas. Las secuencias UTF-8 válidas pasan
  intactas. Un byte que **no** forma una secuencia UTF-8 válida se reinterpreta como **Windows-1252**
  (superóptimo de Latin-1: cubre 0xA0–0xFF idéntico a ISO-8859-1, más comillas tipográficas y guiones
  en 0x80–0x9F) y se reemite como su UTF-8 (p. ej. `0xE9` → `é`). Solo las posiciones **indefinidas**
  de Windows-1252 (`0x81 0x8D 0x8F 0x90 0x9D`) caen a `?`. Esto recupera los acentos de páginas
  Latin-1/Windows-1252 sin declaración de charset, sin dependencia nueva y de forma pura. La salida
  puede ser más larga que la entrada (un byte ≥0x80 → hasta 3 bytes UTF-8).

`href` se guarda **sin** normalizar (no se muestra; la navegación lo valida con `sf_validate_url`).

Además, para cada elemento **`<img>`** (no dentro de un subárbol invisible) se emite un run
`PV_IMAGE`: `text` = atributo `alt` colapsado (o cadena vacía), `src` = atributo `src`, y
`img_w`/`img_h` = el entero inicial de los atributos `width`/`height` (o `-1` si ausente o no
numérico). El `src` se normaliza igual que el `text` para que sea seguro de pintar. El salto de
bloque se calcula como para el texto (bloque contenedor distinto del anterior, o `<br>`/`<hr>`
previo).

**Fallback a `srcset` (sin `src`):** cuando `<img>` no tiene `src` (o está vacío), se usa el
primer candidato de `srcset` (`srcset_first_url`, pura) — el patrón habitual de imágenes
responsivas y de `<img srcset=...>` sin `src` de las librerías de lazy-loading (los hermanos
`<source srcset=...>` de un `<picture>` NO son visitados por este recorrido; solo el `<img>` de
fallback dentro de `<picture>` lo es, y ya funcionaba antes de este cambio). Un candidato
normal termina en el primer espacio o coma (su descriptor `2x`/`800w` opcional va separado por
espacio); un candidato `data:` termina en el primer espacio o el final de la cadena, para no
cortar en la coma interna de `;base64,`. Sin `src` **ni** `srcset` utilizable el
elemento sigue representando una imagen rota (HTML Standard §4.8.3, *the img element*:
un `img` sin origen que resuelva es *broken* y se renderiza su `alt` o su caja
declarada, nunca nada): se emite un run `PV_IMAGE` con `src` vacío (`""`, que
toda decisión posterior bloquea sin red — `rp_evaluate` lo rechaza como inválido)
**solo** cuando hay algo que mostrar — `alt` no vacío **o** `width` y `height`
declarados; un `<img>` sin `src`, sin `alt` y sin dimensiones no pinta nada y se
omite como antes. Dado un `<img alt="logo">` sin `src`, cuando se construye la
vista, entonces hay un run `PV_IMAGE` con `src == ""` y `text == "logo"`. Dado un
`<img width="200" height="280">` sin `src` ni `alt`, cuando se construye la vista,
entonces hay un run `PV_IMAGE` con `img_w == 200` e `img_h == 280`. Dado un
`<img>` sin `src`, sin `alt` y sin dimensiones, cuando se construye la vista,
entonces no hay run de imagen. Ver `[[freedom-data-url-images]]`.

### El registro de cajas vive en el heap y una caja la genera también un margen (2026-08-14)

Dos cambios que se destaparon el uno al otro.

**1. Un margen vertical genera caja.** `css_has_boxdeco` decide si un elemento
merece una entrada en el árbol de cajas. Antes solo miraba decoración *pintable*
(borde, padding, radio, sombra, posición, dimensiones). Pero **un margen es espacio
FUERA del border box**, así que el único sitio donde el pintor puede aplicarlo es
donde empieza la caja de ese elemento — y sin entrada de caja no tenía dónde vivir.
El motor solo llevaba los márgenes del **bloque ancestro más cercano** montados en el
run de texto, de modo que:

- un wrapper sin decoración (`section { margin-bottom: 24px }` alrededor de un par de
  `<div>`, o cualquier clase `.row`/`.stack` cuyo único trabajo es el ritmo vertical)
  perdía sus márgenes **enteros**; y
- una página cuyos bloques son todos cajas decoradas no tenía ningún run que llevara
  nada: tres `<div>` de 20 px con `margin-bottom:30px` salían en 0/20/40 contra
  **0/50/100** de Firefox.

Cero y `auto` **no** cuentan (`margin: 0` es el reset universal y registrar una caja
por él haría que el pintor volcara una línea en cada elemento que lo trae). Un margen
**negativo** sí: solapar bordes con `margin-top:-1px` es un caso que debe sobrevivir.

**2. El registro pasó al heap.** `pv_box_reg` eran dos arreglos fijos dentro de la
struct: **1.5 MiB de `pv_box_def` en el marco de pila de `pv_build`**, y un tope de
**256 cajas por página** que una portada de noticias real satura sin proponérselo
(slashdot registra ~460). Pasado el tope `box_reg_id` devuelve -1 y el elemento pierde
su caja **en silencio**: sin decoración, sin márgenes, y sus descendientes maquetados
contra la página en vez de contra él. *Un límite que una página normal alcanza no es
una cota anti-DoS, es un bug de render.*

Ahora crece por duplicación (`box_reg_grow`, degrada a "sin caja" ante OOM, nunca
falla duro) hasta `PV_MAX_BOXES`, que sí es una cota dura. El tail que devuelve
`realloc` se **zero-inicializa** (V-002): un `pv_box_def` leído antes de que
`boxdef_from_style` lo llene haría que el render dependiera de basura del heap.

`PV_MAX_BOXES` está acoplado por `_Static_assert` a `BT_MAX_POSITIONED`
(`include/box_tree.h`), porque el resolvedor out-of-flow indexa sus arreglos **por id
de caja**: si el registro acepta una caja que el resolvedor no puede direccionar,
`position_doc` se rinde **entera** y nada posicionado se coloca en toda la página.

### La caja lleva sus propios márgenes verticales y su identidad UA (2026-08-14)

`pv_box_def` gana `box_mt`/`box_mb` (+ mitades de porcentaje), `ua_tag` y `font_px`.
Los márgenes **horizontales** se pliegan en `box_l`/`box_r` porque solo desplazan la
caja dentro de su línea; los verticales no se pueden plegar en ningún lado, porque
**colapsan** con los del hermano adyacente (CSS 2.1 §8.3.1) y por eso tienen que
sobrevivir como valor propio hasta que los dos estén uno al lado del otro.
`ua_tag` nombra el elemento para poder pedirle a `bx_block_ua_box` el margen que la
hoja UA le da cuando el autor no declara ninguno, y `font_px` es su `font-size`
computado — los márgenes UA se expresan en `em` (`p { margin: 1em 0 }` **es** la hoja
UA), así que sin él habría que multiplicarlos por una constante, que es justamente lo
que este batch existe para eliminar.

**Quién es el dueño del margen.** Un margen pertenece a un ELEMENTO y se aplica
exactamente una vez. Si el elemento genera caja, lo aplica la caja; si no, lo aplica
el run. Cuando el mismo ancestro es a la vez el bloque más cercano del run y el dueño
de su caja, `resolve_context` **pone a cero la copia del run**: dejarla aplicaría el
mismo margen una segunda vez *dentro* de la caja, que es donde el motor viejo metía
todo el `margin-top` de un bloque — haciéndolo más alto en vez de moverlo hacia abajo.

### `::before` emite aunque el elemento no tenga texto propio (2026-09-18)

El contenido generado se emitía solo al visitar un nodo de texto cuyo padre directo
lleva el estilo con `content`: un elemento cuyo subárbol no tiene texto no-blanco
(`<span class=icon><span></span></span>` con `.icon:before{content:'\e8f0'}` — el
idioma de las icon fonts) no generaba ningún run y el icono colapsaba a 0×0. En
slashdot es la línea del details: sin el glifo, la barra queda en el padding
(10 px) contra 33 px de Firefox.

- **Dado** un elemento con `content_before/after` no vacío cuyo subárbol no tiene
  texto no-blanco (fuera de subárboles ocultos/salteados),
  **cuando** se construye la vista, **entonces** se emite el run sintético con el
  contenido decodificado, una sola vez, con el contexto del elemento.
- **Dado** un elemento CON texto propio, **cuando** se construye la vista,
  **entonces** no cambia nada: el camino por nodo de texto sigue siendo el único
  emisor (cero doble emisión por construcción).
- El caso intermedio (texto solo bajo un nieto cuyo padre directo no lleva el
  estilo) sigue sin emitir: residual documentado, fuera de alcance aquí.

### El contenido de `::before` es contenido INLINE, no un bloque (2026-08-14)

CSS 2.1 §12.1: el contenido generado por `::before` es el primer contenido inline de
su elemento. Se emitía como run con `block_break` propio, así que cada marcador
generado se llevaba una fila entera. En la lista de referencias de Wikipedia —donde
cada entrada lleva un marcador `^` de retroenlace— eso **duplicaba el alto de toda la
sección**.

### Un margen HORIZONTAL genera caja (2026-08-23)

`css_has_boxdeco` ya registraba caja para los márgenes **verticales** (`margin-top`/
`margin-bottom`, Hito 2026-08-14) pero no para los **horizontales**. La regla CSS 2.1
§10.3.3 —el ancho usado de un bloque `width:auto` se encoge por sus márgenes— se
aplica en el pintor solo si hay una caja donde vivan esos márgenes:

- **Dado** un bloque con solo `margin-right: 320px` (sin padding/borde/width/height),
  **cuando** `css_has_boxdeco` decide si registra caja,
  **entonces** debe registrarla y el pintor aplica `box_r` (ancho de contenido = contenedor
  − margin). Sin ella, la columna principal del layout float+margin de slashdot se pintaba
  a ancho completo de página con el rail debajo en vez de al lado.
- `margin-left/right: auto` se excluyen (es el idiom de centrado, ya manejado por
  `box_center`) y `0` es el reset universal, igual que los márgenes verticales.
- Sonda: `make parity` slashdot 16.52 → 15.61, slashdot-cols 13.75 → 13.41,
  `layout-diff` byte-idéntico, 2 tests unitarios red→green verificados.

### Una caja con tope de alto y overflow no visible recorta su contenido (2026-09-06)

Medido en jkanime: `.trending_div { height: fit-content; max-height: 1200px;
overflow-y: scroll }` (sidebar "Animes recientes", ~30 entradas). Firefox: caja de
1200 px con scroll interno, documento de 2680 px. Freedom: página de ~7000 px
(jkanime 49.15, un tercio del TOTAL). Dos brechas sumadas, ambas citables:

1. `height: fit-content` (CSS Sizing 3 §5.1) sobre el eje de bloque colapsaba la caja
   a 0: el sentinela `CSS_LEN_FIT_CONTENT` activaba `box_h_set` y el pintor tomaba
   `box_h = 0` como altura declarada. En un bloque en flujo normal con tamaño
   disponible indefinido, `fit-content` se comporta como `auto`: altura por contenido.
   **Dado** `height: fit-content` (o `min/max-content` en este eje),
   **cuando** se construye el `pv_box_def`,
   **entonces** `box_h = 0` y `box_h_set = 0` (como `auto`); `max-height` y `overflow`
   se aplican con normalidad.
2. Tope con recorte (CSS 2.1 §10.7 + §11.1.1): la altura usada es `min(contenido,
   max-height)` (y el `height` declarado cuando existe); con `overflow` distinto de
   `visible` el contenido que excede NO extiende la página — en una captura estática
   (scrollpos 0) las filas bajo el tope se descartan igual que `line-clamp`, y el
   cursor vuelve al borde inferior de la caja. **Dado** una caja con altura usada con
   tope y algún `overflow-x`/`overflow-y` no `visible` (un eje no-`visible` computa el
   otro a `auto` por CSS Overflow 3 §2.2, así que basta que UNO no sea `visible`),
   **cuando** `close_top_box` comprueba que el contenido excede la caja,
   **entonces** corta las filas con `top >= borde_inferior`, retira las cajas abiertas
   por las filas descartadas, trunca las cajas descendientes que cruzan el tope
   (`h = borde - top`: el canvas se dimensiona a la caja más alta y una caja
   interior de 5773 px re-extendería la página que las filas acaban de dejar) y
   `cur_top = borde_inferior`. Con `overflow: visible`
   (o sin tope) no cambia nada: el desborde visible sigue extendiendo la página.
- Fuera de alcance: contenedores flex/grid con tope+scroll (solo vía plana),
  descendientes posicionados dentro del área recortada (sus rects listados no se
  reescriben; la decoración de pintura existente los recorta), barras de scroll
  pintadas (no se dibujan; el contenido visible es el mismo).



Ahora el run generado toma el salto de bloque (es él quien abre la primera línea del
elemento) y el texto propio del elemento ya no toma otro (`prev_block = block`). Y
tiene que viajar con el **mismo `block_id`, indent, contenedor y estilo de texto** que
el texto del elemento: si no, el pintor reconcilia cajas entre los dos runs y vuelca
la línea igual, separándolos de nuevo.

### Tamaño CSS de elementos reemplazados: `width`/`height` gana al atributo (2026-08-01)

`img_w`/`img_h` de un `<img>` o `<svg>` en línea se toman primero de los atributos
`width`/`height`, y luego se **sobreescriben** con el `width`/`height` **resueltos por CSS** del
propio elemento cuando cada uno es un px positivo (`apply_css_replaced_size`, sobre
`cached_element_style`). Es **maquetación, no color de autor**: se aplica siempre (no tras
`caps.css`), y una regla de autor gana al atributo de presentación como en la cascada real. `auto`,
porcentaje y unset se dejan intactos (el porcentaje no tiene bloque contenedor en este modelo
plano; `img{max-width:100%;height:auto}` no toca el tamaño intrínseco). Regresión que cierra: los
íconos (X, Bluesky, favicons) se pintaban a su tamaño natural de `viewBox` (~100–1792 px) en lugar
de los 20–40 px del CSS, reventando las corridas flex. Tests `test_build_svg_css_size`,
`test_build_image_css_size_overrides_attr`, `test_build_image_auto_size_keeps_attr`.
Ver `[[freedom-replaced-css-sizing-and-flex-spacer]]`.

### Spacer flex vacío: un ítem sin contenido que **crece** reserva su hueco (2026-08-01)

Un ítem flex/grid **vacío y sin decoración** con `flex-grow > 0` (el clásico
`<span style="flex:1"></span>` de una barra de navegación) antes se descartaba —solo los leaves
vacíos **decorados** recibían run placeholder— así que no participaba en la línea del contenedor y
la distribución de espacio libre colapsaba (el botón final "Sign in" quedaba pegado a la izquierda
en vez de empujado al extremo derecho). Ahora `pv_build` emite el placeholder también cuando el
elemento tiene `flex_grow > 0` **y** su padre directo es contenedor `flex`/`grid` (la condición del
padre evita emitir una línea en blanco por un `flex-grow` suelto en flujo de bloque).
Test `test_build_empty_flex_grow_spacer`.

### `<select>` cerrado muestra SOLO su opción seleccionada (2026-08-11)

Un `<select>` colapsado (el estado por defecto) presenta el **label de su opción
seleccionada**, no la concatenación de todas las opciones — la lista completa solo se ve al
abrir el control (HTML *Rendering* §"The select element", que remite al comportamiento del
*option list*). El `value` visible se deriva **del propio HTML**, sin ninguna constante:

  **Dado** un `<select>` de selección simple
  **cuando** `describe_control` recorre sus `<option>` hijos
  **entonces** el label mostrado es el de la **última** opción que lleva el atributo
  `selected` (HTML §"the selectedness": la última en orden de árbol gana), y **si ninguna**
  lo lleva, el de la **primera** opción (el *placeholder label option* / default de un
  `size` 1 no-`multiple`). Sin opciones ⇒ cadena vacía.

El label se colapsa por espacios como todo texto recolectado. El listado completo
`value||label||…` (`select_opts`) sigue construyéndose para cuando el control se abra; solo
cambia **cuál** de esos labels es el `value` del run. Regresión que cierra: `collect_text(node)`
aplanaba el subárbol entero del `<select>`, así que el control pintaba
`"All Regions Argentina Australia …"` —cada opción del filtro de DuckDuckGo— en vez de
`"All Regions"`, reventando su ancho y apilando la barra de filtros. Candados:
`test_build_select_shows_selected_option`, `test_build_select_defaults_to_first_option`.

### Control de formulario dentro de una caja: se sienta en el rect de contenido (2026-08-01)

En el painter, una fila reemplazada de `RD_INPUT` se emitía con `x_off = 0` y `bg_w = content_w`
(ancho de página), por lo que un `<input>` con `width:100%` dentro de un `<form>` con
`padding`/`max-width` se escapaba al borde izquierdo de la página y a ancho completo. Al volver de
`emit_replaced_row`, si hay una caja abierta (`box_depth > 0`) la fila del input se **re-asienta**
sobre el rect de contenido de la caja (`rc_box_context` → `x_off`, `bg_w` acotado), igual que ya
hacen las filas de texto vía `s.indent_px`. Fuera de caja es idéntico byte a byte; imagen/vídeo/svg
quedan intactos para acotar el cambio.

### Cajas vacías: el elemento decorado sin contenido también genera caja (2026-07-26)

El recorrido es **por nodos de texto**: una caja (`pv_box_def`) solo se registraba cuando
`resolve_context` la alcanzaba subiendo desde un texto descendiente. Un elemento **decorado pero
vacío** (una barra `<div style="background:#f00;height:8px"></div>`, un separador con `height`,
un ícono `<div>` circular, una `tile` de grid) **no tiene texto descendiente**, así que su caja
nunca se registraba y **desaparecía del render** — justo lo contrario de un navegador real, donde
un `<div>` vacío con fondo/tamaño **sí** pinta y reserva su espacio.

- **Dado** un elemento que (a) **generaría una caja** (`css_has_boxdeco`: padding/borde/radio/
  sombra/outline **con valor > 0** — un `padding:0`/`border:0` de reset no es decoración, ver
  «Tablas flow» abajo —, posición/`height`/`min-height`/`aspect-ratio`/gradiente/opacity/blend/
  transform)
  y (b) es una **hoja de contenido** — sin elementos hijo y sin texto que no sea espacio en blanco —
  **cuando** el recorrido lo visita, **entonces** `page_view` emite **un run placeholder de texto
  vacío** que lleva el `block_id` de esa caja (más su pertenencia flex/grid `cont_*` e ítem, vía
  `resolve_context` sobre el propio elemento). El painter ya reserva `box_h`/`min-height` y pinta la
  decoración al abrir/cerrar la caja (`open_box`/`close_top_box`), así que el placeholder es el único
  eslabón que faltaba. El predicado de generación de caja es el **mismo** para elementos con y sin
  contenido (semántica CSS: la caja la decide el estilo, no el contenido).
- Las cajas **anidadas vacías** se resuelven solas por el mecanismo de padres existente: un
  `<div bg>` cuyo único hijo es un `<div vacío>` no es hoja (tiene hijo elemento) → no emite
  placeholder, pero el hijo hoja sí, y su `resolve_context` registra ambas cajas con su enlace
  `parent_id`; al abrir/cerrar, el padre reserva la altura del hijo + su padding. Candado:
  `test_build_empty_box_gets_run_and_box`.
- **Byte-identical por defecto:** el placeholder es texto vacío (no emite fila) y su `block_id`
  está gateado por `caps.css` en `render_doc`; con CSS de autor apagado (Privacy by Default) no hay
  caja ni fila → render idéntico al previo.

### Ítems flex/grid: reservan su altura de caja y pintan su decoración (2026-07-26)

Un ítem de contenedor flex/grid se maqueta en `layout_container` (no por el camino de cajas plano),
que antes solo **fluía el texto** del ítem: se perdía la **decoración de la caja raíz del ítem**
(fondo/borde/radio/sombra de una tarjeta) y un ítem **vacío** (una `tile` de grid sin texto)
colapsaba a altura 0 (la grilla entera desaparecía). Ahora, para cada ítem:

- La **caja raíz** del ítem = la caja de menor profundidad (más cercana al contenedor) entre los
  `block_id` de sus runs.
- Su **`box_h`/`min-height`** es un piso de la altura del ítem (una `tile` vacía reserva su alto).
- El contenido del ítem se **inserta por el padding+borde** de esa caja.
- Se crea una `rc_box` con el rect final de la columna del ítem, así la decoración pinta por el
  mismo bucle de cajas del painter.
- **Límite v1:** solo pinta la caja **raíz** del ítem; una caja **anidada dentro** del ítem (un
  `<span>` pill, un ícono circular dentro de una tarjeta) sigue sin pintar su decoración (el camino
  de contenedor aplana el interior a texto). Es el próximo incremento.

### Tablas flow: la fila es la línea; decoración cero no es caja (2026-07-29)

Una tabla **flow** (alguna celda hoja con 2+ anclas — el caso Hacker News) se recorre por el
camino normal para no destruir sus links. La intención de siempre («cada `<tr>` es un bloque: la
primera celda de la fila rompe línea, el resto la comparte») estaba rota por tres vías, y las tres
partían cada fila de HN en 3–4 líneas con huecos de párrafo (5208px de alto contra 1330px de
Firefox para la misma portada):

- **Dado** un elemento decorado **vacío** dentro de una celda walked de una tabla flow (la flecha
  de voto de HN: `<div class="votearrow">`), **cuando** se emite su run placeholder, **entonces**
  su bloque es **la fila** (`nearest_row`), no el propio `<div>` (que como block-tag rompería la
  línea), y **no lleva caja** (`block_id -1`): el painter hace flush de línea en cada transición
  de caja, así que una caja intercalada también partiría la fila. **Límite v1:** la decoración
  propia del ícono (su sprite de fondo) no pinta dentro de una fila flowed; la integridad de la
  fila gana. Helper: `in_flow_table_cell` (celda td/th sin tabla anidada cuya tabla decide flow).
- **Dado** un `<td>`/`<th>` de una tabla flow con decoración propia (el `td.title{padding-right}`
  de HN), **cuando** `resolve_context` registra cajas ancestrales, **entonces** la celda se
  **salta** (mismo helper): la caja por-celda partiría la fila en el painter. Las celdas de tablas
  **grid** (datos) no cambian: sus cajas viven en el camino de contenedor (`layout_container`).
- **Dado** un bloque cuyo elemento es `<tr>` sin margen de autor, **cuando** se resuelven los
  márgenes verticales del bloque, **entonces** default **0** (en CSS real los márgenes no aplican
  a cajas table-row) en vez del margen UA de `<p>` (1em arriba y abajo, que espaciaba cada fila
  una línea entera).

Dos arreglos de soporte en el mismo lote, ambos generales (no solo tablas):

- **`css_has_boxdeco` exige valor > 0:** `padding: 0` / `border: 0` (el reset universal que media
  web declara) y `visibility: visible` **no** son decoración — registraban una caja que no pinta
  ni inseta nada y cuyo único efecto era partir líneas y sumar huecos en el painter.
- **Run de continuación sin caja no cierra cajas (painter):** un run sin `block_break` y con
  `block_id < 0` (los separadores « » entre celdas walked) sigue en la línea abierta, así que
  sigue en el **contexto de caja** abierto; reconciliar a -1 cerraba la caja y hacía flush de la
  línea a mitad de fila.

### Paridad con Firefox: fila inline-block, hoja out-of-flow, caja de celda (2026-07-27)

Tres reglas de generación de estructura que separaban el render de Freedom del de Firefox en
páginas modernas. Verificadas comparando el mismo HTML en **Firefox 140 ESR headless**
(`firefox --headless --screenshot`) contra `--download-png`.

- **Fila anónima de inline-blocks** (`is_inline_block_row`). **Dado** un elemento cuyos hijos
  elemento son **todos** `display:inline-block`, que no tiene texto propio más allá de espacios,
  **cuando** se resuelve su contexto, **entonces** se marca como **contenedor flex anónimo**
  (`BX_DISPLAY_FLEX`, `gap` 0, `justify` derivado del `text-align` del padre: `center`→`CENTER`,
  `right`→`END`). Antes cada hijo `inline-block` abría una caja de bloque a ancho completo y se
  **apilaban verticalmente, uno por línea** — una barra de navegación, una tira de badges o un
  grupo de botones se rompía por completo. Deliberadamente **estrecho**: el contenido **mixto**
  (texto junto a un inline-block) se deja intacto, porque necesita maquetación inline real dentro
  de una línea, no una fila flex — convertirlo reflowaría la frase que lo rodea. Acotado por
  `PV_MAX_INLINE_ROW_ITEMS` (128).
  **Corrección 2026-08-11: esa fila anónima ENVUELVE.** Se sintetizaba con `wrap` sin
  poner, o sea `nowrap`, y una fila flex sin wrap mete **todos** sus ítems en una sola
  línea por definición. Pero lo que la fila anónima modela es un **contexto de formato
  inline**, y CSS 2.1 §9.4.2 dice que cuando una caja inline no entra en la línea actual
  se abre una **línea nueva**. Medido: 60 `inline-block` de 124 px en un lienzo de
  1000 px salían en **una** fila de 40 px de alto (7440 px de ancho, desbordando la
  página) donde Firefox arma ocho líneas. Es el patrón de toda barra de navegación,
  nube de etiquetas, grilla de tarjetas o tira de botones — y es la propiedad más usada
  del corpus (138 usos en slashdot, 115 en jkanime). La fila anónima se registra ahora
  con `CSS_FW_WRAP`. Un `display:flex` **de autor** no cambia: ahí el autor declaró
  `flex-wrap` y su ausencia sí significa `nowrap`.
  **El espacio entre átomos es el espacio colapsado de su línea (2026-11-14).** El blanco
  entre dos `inline-block` hermanos es contenido de la línea: colapsa a UN espacio de
  palabra (CSS Text 3 §4.1.1) y los separa. La fila anónima lo perdía (`gap` 0), así que
  un titular partido en palabras `inline-block` (SplitText de GSAP en la portada de GitHub,
  cualquier nube de etiquetas) salía pegado: «Softwarestillstarts». El worker no mide
  fuentes, así que el conteo viaja como **marcador**: `pv_cont_def.gap = PV_GAP_WORD_SPACE`
  cuando TODOS los pares de ítems en flujo adyacentes están separados por texto en blanco,
  y el lado confiable lo resuelve al avance del espacio en la fuente del primer ítem
  (`anon_row_gap_px`). Sin blanco entre ellos (HTML minificado) el `gap` sigue en 0.
  - Dado `<div><span class=ib>a</span> <span class=ib>b</span></div>`, cuando se construye
    la vista, entonces el contenedor anónimo lleva `gap == PV_GAP_WORD_SPACE`.
  - Dado `<div><span class=ib>a</span><span class=ib>b</span></div>`, entonces `gap == 0`.
  - **Caso mixto (tanda 90):** cuando solo ALGUNOS pares llevan blanco (SplitText deja
    `Software</span>  <span>still</span><span>starts`), el `gap` del contenedor sigue en 0 y
    cada átomo precedido de blanco lleva el bit `PV_BR_ATOM_SPACE` en `br_line` de su primer
    run (campo que ya cruza el IPC). El lado confiable suma el avance de un espacio, en la
    fuente de ese run, al margen izquierdo del ítem (`item_sides_at_level`). Firefox, sonda
    `h1` de 56 px: «still» 14 px a la derecha de «Software», «starts» pegado a «still».
  - Dado `<div><span class=ib>m</span> <span class=ib>n</span><span class=ib>o</span></div>`,
    entonces `gap == 0`, `n` lleva `PV_BR_ATOM_SPACE`, y `m` y `o` no.
  - Límite conocido: un átomo que es a su vez un contenedor anidado no recibe la marca.
- **Hoja de contenido ignora hijos fuera de flujo** (`element_is_content_leaf`). Un hijo
  `display:none` o **fuera de flujo** (`position:absolute`/`fixed`) **no es contenido**: lo pinta
  la pasada de posicionamiento, no el flujo del padre. Contarlo como contenido hacía que un
  wrapper `position:relative` que solo contiene hijos posicionados **no registrara caja alguna**,
  así que no pintaba, no reservaba altura y — lo peor — sus hijos **perdían su bloque contenedor**
  y resolvían sus insets contra un rect degenerado de 0x0, aterrizando fuera de pantalla. Es el
  patrón "hero con overlay" / "tarjeta con badge en la esquina".
- **Las celdas de tabla generan caja** (`generates_box`). `<td>`/`<th>` **no** son block tags (no
  deben cortar línea: una fila de celdas fluye como una línea por el contenedor grid, y hacer
  `<td>` block partiría las celdas de navegación multi-enlace), pero **sí** generan caja:
  `td { border: 1px solid }` es de lo más común en la web y no pintaba **nada** porque nunca se
  registraba caja para la celda. Además el `block_id` resuelto de la celda se **reenvía** con
  `pv_set_block_id` (se calculaba y se descartaba), y un `<th>` centra su texto por defecto de UA.

### Paridad con Firefox, tanda 2026-07-30: la banda, el contenedor y la caja inline

Cinco reglas medidas contra Firefox (`firefox --headless --screenshot` del mismo HTML) sobre
páginas modernas reales. Todas comparten un mismo síntoma: el modelo plano pintaba **algo**
donde el navegador pinta **otra cosa**, no donde no pinta nada.

- **La banda de fondo de una fila muere donde empieza una caja.** El fondo de fila es la
  aproximación del modelo plano a "se ve el fondo del ancestro detrás del texto". Si ese
  ancestro **registra una caja** y pinta un fondo propio (color, gradiente o imagen), la
  búsqueda **termina ahí sin banda**: la caja ya lo pinta, sobre su rect exacto. Antes el
  recorrido seguía hacia afuera, se llevaba el color de un ancestro EXTERNO y lo pintaba a
  ancho completo **encima** de lo que la caja acababa de dibujar — todo hero con gradiente
  perdía su titular bajo una banda del color de la página, y la banda de una caja angosta
  se desbordaba por sus lados.
- **El contenedor flex/grid conoce su propia caja (`cont_box_id`).** Es la caja del elemento
  contenedor cuando registra una, si no la del ancestro con caja más cercano, si no -1. La
  capa de presentación maqueta los ítems **dentro** de ese rect, y la caja raíz de un ítem
  debe ser **descendiente estricta** de ella. Sin ese límite, un contenedor cuyos ítems no
  llevan caja propia hacía que **todos** reclamaran la caja DEL CONTENEDOR como raíz: un
  `header{display:flex;justify-content:space-between}` pintaba su banda **dos veces**, una
  por ítem, con la página asomando por el medio. Campo nuevo ⇒ cruza el códec IPC
  (`spec/tab.md`), o la función queda muerta en silencio.
- **`display:inline-block` encoge al contenido y lo coloca el `text-align` del padre**
  (CSS 2.2 §10.3.9). Un botón centrado se pintaba como una barra del ancho de la página.
  Dos caminos, una regla: en flujo plano la caja mide su contenido máximo
  (`box_shrink_width`, la misma medición que usa el motor flex) y se desplaza con el
  sobrante; y la **fila flex anónima** que se sintetiza para un padre de hijos inline-block
  adopta el `text-align` **heredado** (sólo se conoce al terminar el recorrido de ancestros:
  el elemento casi nunca lo declara, lo hereda de `body`).
- **Una caja anidada dentro de un ítem flex/grid ya pinta** (cerrado el límite v1 de
  "Ítems flex/grid" de arriba): el interior del ítem se maqueta con el MISMO
  `reconcile_boxes`, acotado a la caja raíz del ítem, y las cajas que abre se trasladan a la
  columna igual que sus filas. La caja raíz se **reserva antes** de que fluya el contenido,
  porque el pintor recorre las cajas en orden de array y si no taparía a las de dentro. Es
  la píldora de un badge, el chip de un ícono, el avatar de una tarjeta.
- **Un elemento reemplazado se coloca como la caja inline que es.** El `text-align` heredado
  viaja en los runs `PV_IMAGE`/`PV_SVG` y los centra/alinea; y las dimensiones
  **declaradas** (`<img width height>`) mandan sobre las del bitmap decodificado — un logo
  de 1024px con `width="180"` mide 180, como en Firefox. Además, dentro de una caja el run
  conserva su **propio** tope de ancho y su `margin:0 auto` (antes se descartaban por evitar
  el doble conteo de los insets de la caja, y un `max-width:560px; margin:0 auto` dentro de
  un hero nunca envolvía donde envuelve Firefox).

### SVG en línea: `PV_SVG` (2026-07-30)

Un `<svg>` se emite **entero** como un run `PV_SVG` que lleva su marcado serializado en
`text` y su tamaño intrínseco en `img_w`/`img_h`. Su subárbol queda **suprimido** del
recorrido de texto (`is_skipped_tag`), porque el contenido de un `<text>` es geometría, no
prosa de la página: antes aterrizaba en medio del artículo como palabras sueltas.

No lo gatea `caps.images`: la gramática que acepta `svg_render` **no tiene forma de URL**,
así que un SVG en línea no puede hacer fetch — no hay nada que gatear. Contrato completo
del parser y del pintor en `spec/svg_render.md`.

### Colapso de espacio en el borde entre runs (2026-07-31)

CSS colapsa una **secuencia** de espacios en uno solo; **no inventa** un espacio donde el
documento no tenía ninguno. El flujo de palabras del pintor hacía lo segundo: insertaba
`space_w` antes de cada palabra que no abriera la línea, así que
`<strong>bold</strong>, <em>italic</em>` se pintaba `bold , italic ,` — una coma separada
de su palabra en cada elemento inline de toda página con énfasis, enlaces o `<code>`.

**Dado** dos runs consecutivos en la misma línea
**cuando** el primero **no termina** en espacio y el segundo **no empieza** con espacio
**entonces** entre ellos no se pinta separación (`bold,`).

**Dado** que el primero termina en espacio **o** el segundo empieza con espacio
**cuando** se pinta el primer fragmento del segundo run
**entonces** se pinta **un** espacio, nunca dos (el colapso sigue valiendo).

Dentro de **un mismo** run las palabras siempre estuvieron separadas por espacio en la
fuente (el bucle parte en `' '`), así que ahí la separación se mantiene incondicional.
El estado vive en `rc_state.prev_ended_ws`, que se actualiza al terminar cada run y solo
importa a mitad de línea (al abrir línea no hay fragmento previo y no se separa nada).

`white-space: pre`/`pre-wrap`/`pre-line` no pasa por esta regla: ahí los espacios son
literales y ya se pintan uno a uno.

### `position:absolute|fixed` y `float` vuelven al elemento de bloque (2026-07-31)

CSS 2.2 §9.7: sacar un elemento del flujo (`position: absolute|fixed`, o un `float`
distinto de `none`) hace que su `display` **compute a `block`**. Un `<span>` absoluto es
una caja de bloque, no una caja en línea.

Freedom no aplicaba esa regla: la elegibilidad para registrar caja (`is_block_like`) se
decidía solo con la etiqueta y el `display` **declarado**, así que

```html
<div style="position:relative"><span style="position:absolute;right:10px;bottom:10px">x</span></div>
```

**no registraba ninguna caja** para el `<span>` — y sin caja no hay entrada en el árbol de
posicionados, con lo cual `right`/`bottom` (que `box_tree.c` ya resuelve, reglas R4/R8) no
tenían nada que posicionar. El mismo marcado con un `<div>` funcionaba. El síntoma es que
todo *badge* / *close button* / *tooltip* escrito sobre un `<span>` aterrizaba en el flujo,
a ancho completo, en vez de en su esquina.

**Dado** un elemento cuyo `position` resuelto es `absolute` o `fixed` (o cuyo `float` no es
`none`) **cuando** se decide si genera caja **entonces** se trata como de bloque **sea cual
sea** su etiqueta o su `display` declarado, incluido `display:inline`.

Es solo la regla de **elegibilidad**: no fuerza salto de bloque (`causes_block_break` sigue
mandando en el flujo) ni cambia el gate de `caps.css`.

**Corolario (2026-08-01): un elemento fuera de flujo por `position:absolute|fixed` NO se
une a la columna de un `float` ancestro.** CSS 2.2 §9.7 también computa su `float` a `none`:
lo posiciona el contenedor establecido por el ancestro posicionado, no el band del float.
`resolve_context` marca `oof_seen` al cruzar (o partir de) un elemento absoluto/fijo y con
eso **no** le asigna la membresía de float del ancestro. Sin esto, un
`.comment-bubble{position:absolute;right:12px}` dentro de un `article` flotado heredaba el
float, fluía como una línea más y **triplicaba la altura** del header teal de slashdot (la
caja ya era `pos=absolute`; solo la corrida arrastraba el float). Ver
`[[freedom-slashdot-render-2026-08-01]]`.

### Cajas de nivel inline: `display:inline-block` dentro de una línea (2026-07-31)

Un `inline-block` en medio de una frase — un *badge*, una píldora, un *chip*, un botón
pequeño — **fluye dentro de la línea**. Antes partía la frase en tres: el texto anterior, el
badge en su propia línea a ancho completo, y el resto del texto.

**Causa.** `causes_block_break` ya devolvía 0 para `inline-block`, pero el elemento
**registra caja**, y abrir una caja es una operación de bloque: `open_box` hace `flush_line`
y estrecha el rect de contenido. Eso es exactamente lo que no debe pasarle a algo que fluye
dentro de una oración.

**Modelo.** Una caja de nivel inline **no entra en la pila de cajas** (`box_stack`). Se
sigue aparte en `rc_state` (`inline_box_def`, NULL = ninguna abierta — un centinela NULL, no
un id, para que el `memset(0)` que recibe todo `rc_state` ya signifique "ninguna"):

**Dado** un run cuya caja más profunda es `display:inline-block`
**cuando** la línea ya está abierta y **tiene fragmentos** (hay texto antes en la misma línea)
**entonces** la caja no se abre como bloque: se anota su fragmento inicial y el `pen_x` de
arranque, se reserva su padding/borde izquierdo avanzando el `pen_x`, y el texto sigue en la
**misma** línea.

**Dado** que el flujo abandona esa caja (un run posterior pertenece a otra)
**entonces** se registra su fragmento final y se reserva su padding/borde derecho, para que
el texto que sigue no se le encime.

**Dado** que la línea se vacía (`flush_line`)
**entonces** la caja se materializa como un `rc_box`: `x`/ancho salen de la extensión de
**sus** fragmentos (del inicial al final registrado), `y`/alto de la fila que se está
cerrando — que es el único momento en que se conocen.

**Dado** un `inline-block` que **abre** la línea (no hay texto antes)
**entonces** conserva el tratamiento de bloque de siempre (encoge a su contenido y lo coloca
el `text-align` del padre), que es lo que necesita un botón de llamada a la acción centrado.

**Fuera de alcance (v1):** una caja inline que **cruza un salto de línea** termina en el
salto (no se parte en dos rects), y su rect no sigue el desplazamiento que `text-align`
aplica a la línea al pintar — el caso centrado frecuente (todos los hijos `inline-block`) ya
lo cubre la fila anónima.

### Tabla de datos dentro de un contenedor (2026-10-19)

**Dado** un `div.container{display:grid}` cuyo ítem contiene una `<table>` de datos
(el grid sintetizado de la tabla es un contenedor más), **cuando** se construye la vista,
**entonces** el descriptor de la tabla lleva `parent_id` = el contenedor que la encierra y
`parent_item` = la ranura de ítem del ancestro que la contiene. Sin ese enlace el grid
externo ve a la tabla como un contenedor **hermano**, parte su banda en cada tabla y el
`aside` de la segunda columna cae a la banda final (animate.style: sidebar 15 000 px más
abajo, 564 px de altura de más). Verificado contra Firefox con la sonda `grid-calc-aside`.

### Contenedores flex/grid ANIDADOS (2026-07-31)

Un `header{display:flex}` que contiene `nav > ul{display:flex}` se maqueta como **un**
contenedor con el `ul` dentro, no como dos hermanos apilados. Es el patrón de la barra de
navegación de casi cualquier sitio moderno, y el de una grilla de tarjetas donde cada
tarjeta es flex.

**Por qué no bastaba llevar el padre en el run.** Un run lleva **un solo** contenedor: el
más interno. Maquetar el nivel externo necesita las **propiedades** del contenedor externo,
y hay un caso frecuente en el que **ningún** run las lleva: una grilla cuyos hijos son
*todos* contenedores (`.cards{display:grid}` con tarjetas `display:flex`) no tiene ningún
run con `cont_id == .cards`.

**Diseño implementado** (espeja la tabla `pv_box_def`):

1. `pv_view`/`rd_doc` llevan una **tabla de descriptores** (`pv_cont_def`) indexada por
   `cont_id`: `parent_id`, `parent_item` y los parámetros del contenedor
   (display/gap/justify/cols/rows/direction/col_w/wrap/row_gap/align_*/grid_flow/box_id/
   anon_row). Cruza el IPC como un arreglo propio, después del árbol de cajas.
2. `resolve_context` **no corta** en el primer contenedor: describe **todos** los de la
   cadena y registra `anc_id[]`/`anc_item[]` (de dentro hacia fuera). `pv_build` los enlaza
   con `link_cont_chain`, que pide el ordinal al **mismo** tracker por contenedor que usan
   los runs — así un contenedor anidado ocupa exactamente **una** ranura de ítem de su
   padre, intercalada en orden con los runs directos del padre.
3. El bucle de layout agrupa por el contenedor **raíz** (`root_cont_of`), y
   `layout_container` recibe el `cid` que maqueta y lee sus parámetros de la tabla.
4. El ordinal de ítem se toma **a ese nivel** (`item_at_level`): un run dentro de un
   contenedor anidado reporta la ranura del contenedor anidado, así que todos sus runs
   colapsan en **un** ítem del externo.
5. Un ítem cuyos runs pertenecen a un contenedor más profundo se resuelve por
   **recursión**; su base de flex es el **max-content** del contenedor anidado
   (`nested_cont_basis`: suma de las bases de sus ítems más sus gaps), no el ancho de su
   texto puesto en fila.

**Tres reglas que costaron sangre y son parte del contrato:**

- **La caja raíz de un ítem anidado es la caja del contenedor HIJO**, no la que devuelve
  `item_root_box` (que la deriva del `cont_box_id` del run, o sea del rect del contenedor
  **interno**, y por eso devolvía la caja de un ítem interno suelto). Sigue exigiéndose que
  sea **descendiente estricta** de la caja de este contenedor.
- **Un contenedor sin caja propia hereda la primera caja de más afuera** (la misma regla
  `box_pending` que ya tenía la anotación del run). Sin eso su `box_id` quedaba en -1, el
  pintor no tenía frontera donde parar el walk de cajas del ítem y **reabría la caja del
  envoltorio dentro de cada ítem**.
- **El walk de cajas de un ítem para en la caja del CONTENEDOR** cuando el ítem no tiene
  caja propia (`stop_at = rb >= 0 ? rb : cdv.box_id`). Una caja en el contenedor o por
  encima es del contenedor, no del ítem.

**Contenedores sintetizados.** El contenedor de una tabla no lo descubre el walk de
`display:flex|grid`: lo sintetiza la ruta de celdas. Esa ruta **debe llenar el descriptor
también** — un descriptor sin describir dejaba `display = 0` y toda tabla se maquetaba como
una única fila flex con todas las celdas en línea. Lo mismo vale para la fila anónima de
`inline-block`, cuyo `justify` se resuelve por **herencia** de `text-align` *después* del
walk: ese valor tardío hay que escribirlo en el descriptor, no solo en el run.

**Cotas.** `PV_CONT_DEPTH` (8) acota la cadena; más allá los niveles externos se descartan y
esos contenedores se maquetan como nivel superior — degrada a lo de antes, nunca cicla.
`read_view` rechaza un `parent_id` fuera de rango o que apunte a sí mismo degradándolo a
nivel superior, así que un worker hostil no puede indexar fuera de la tabla.

### Flex en COLUMNA con geometría por defecto = flujo de bloques (2026-09-28)

`body{display:flex;flex-direction:column}` (el idioma del *sticky footer*, y el
`<body>` de lobste.rs) coloca a sus ítems uno debajo del otro, cada uno al ancho
completo del contenedor: exactamente lo que hace el flujo de bloques. La rama columna
de `layout_container` era un sustituto pobre de ese flujo (sin flotantes, sin cajas,
sin márgenes, sin reemplazados), así que **ningún float de la página** funcionaba y
cada `div.voters{float:left}` de lobste.rs salía centrado a ancho completo.

Regla (`flex_column_flows_as_block`, pura): un contenedor `display:flex` con
`flex-direction:column`, sin `wrap`, con `justify-content` inicial/`flex-start` y
`align-items` inicial/`stretch` **no se registra como contenedor**: sus ítems fluyen
por el motor de bloques normal. Cualquier otra combinación (`column-reverse`,
`align-items:center`, `justify-content:space-between`, …) sigue por `layout_container`.
También la columna cuyo hijo cede (recorta, o `min-height:0`, y la columna tiene un alto que
repartir): solo el contenedor real sabe encogerlo (`column_item_gives_way`, `spec/inner_scroll.md` §3).

Dado `div{display:flex;flex-direction:column}` con dos `<p>`, cuando se construye la
vista, entonces sus runs no tienen `cont_id`; y con `align-items:center` sí.

**Aproximaciones conocidas (documentadas, no silenciosas):** el `gap` del contenedor
no se suma entre ítems, los márgenes entre ítems colapsan como en flujo de bloques
(en flex no colapsan) y `flex-grow` no reparte un `min-height` sobrante (solo afecta
a páginas más cortas que su propio `min-height`).


**Excepción (tanda 41):** un hijo con `margin-top:auto` o `margin-bottom:auto` en una
columna con espacio libre en el eje principal (una `height` o `min-height` en px)
sí registra el contenedor: los márgenes `auto` reparten ese espacio, y el flujo de
bloques no sabe hacerlo. Sin espacio libre el margen `auto` vale 0 y el flujo de
bloques sigue siendo la misma maqueta. Las alturas en porcentaje todavía no se
resuelven (se midió: resolverlas contra el viewport normalizado de 1080 px partió
wikipedia, bgp y ddg), así que no cuentan como espacio libre.

### Tanda 32 (2026-09-29): lobste.rs — lo inline-level es un átomo de su línea

Todas medidas contra Firefox con sondas antes de tocar código (`tests/parity/pages/lobsters.html`,
42.60 → 1.44).

- **Sangría de lista = `padding-inline-start` UA (40 px, HTML §15.3.7), no una constante.**
  Un nivel `ul/ol` cuenta en `list_depth` solo si el autor NO declaró su `padding-left`;
  si lo declaró, ese padding lo aplica el box model. Antes: 24 px fijos *más* el padding
  de autor (`ol{padding:0}` sangraba 24; `padding-left:10px` daba 34, Firefox 0 y 10).
- **El marcador lo genera `display:list-item`** (CSS Lists 3 §3.1), no la etiqueta `<li>`:
  `li{display:inline-block}` no pinta "• ".
- **`::before` lleva la anotación de layout COMPLETA del elemento** (contenedor, ítem,
  float, caja) vía `annotate_flow_run`, compartida con el run de texto. Un marcador
  dentro de `div.voters{float:left}` salía como fila de ancho completo.
- **Solo un padre de nivel bloque se convierte en fila anónima de inline-blocks.** Un
  `inline-block` en una línea mixta es un átomo de esa línea (CSS 2.1 §9.2.2): su
  `ul.tags` partía el título de la historia en tres líneas.
- **Un bloque DENTRO de un inline-block en línea mixta no rompe la línea exterior**:
  la búsqueda del bloque del run se reinicia por encima del inline-block (el `<summary>`
  de `details.caches{display:inline-block}`). v1: un inline-block de varios bloques dentro
  de una oración se aplana en la línea.
- **Márgenes `auto` de un ítem flex** (`flex_mauto`/`item_mauto`, bits `PV_MAUTO_*`) cruzan
  el códec IPC y `box_tree` los aplica con `fx_auto_margins` (Flexbox §8.1).

## 5. Tabla de errores

| Código | Condición |
| :-- | :-- |
| `PV_OK` | Lista construida (puede tener `count == 0`). |
| `PV_ERR_NULL_ARG` | `doc`/`out`/`v`/`text` requerido era `NULL`. |
| `PV_ERR_OOM` | Fallo de asignación. |
| `PV_ERR_INTERNAL` | El backend devolvió un estado inesperado. |

## 6. Garantías de memoria

- Sin estado global mutable; reentrante.
- Cada `pv_view` tiene un dueño único; `pv_free` es el único liberador, idempotente y `NULL`-safe.
- La vista referencia copias propias de texto/href: **no** depende de que el `hp_document` siga vivo
  tras `pv_build` (a diferencia de `dom`).
- Objetivo de auditoría: `-fsanitize=address,undefined` limpio.

## 7. Fuera de alcance (de momento)

- Maquetación (posiciones, líneas): la hace el orquestador de UI a partir de esta lista.
- Descarga/decodificado/pintado de la imagen: lo decide `render_policy` y lo ejecuta el
  orquestador. `page_view` solo emite el run con `src` y dimensiones declaradas.
- Estilos CSS, formularios funcionales, tablas con celdas, listas con viñetas/numeración.
- Normalización de espacios entre runs adyacentes (colapso entre nodos), `white-space: pre`.

## 8. CSS externo pre-fetcheado: `pv_build_styled` (Hito 27)

`page_view` es puro y **jamás fetchea**; las hojas externas (`<link rel=stylesheet>`) las obtiene
el worker por el padre confiable (`spec/tab.md` §8) y entran aquí como **texto ya en memoria**:

```c
/* Como pv_build_full, más una hoja de CSS externa pre-fetcheada (extern_css/extern_len;
 * NULL/0 = ninguna: byte-idéntico a pv_build_full). El texto externo se antepone al de los
 * <style> del documento (aproximación v1 del orden de documento: a igual especificidad el
 * <style> de la página gana) y el TOTAL alimentado al parser css queda acotado por
 * PV_MAX_STYLE_BYTES (anti-DoS; el módulo css además se auto-acota). El contenido es HOSTIL:
 * pasa por css_parse_media, que descarta url()/@import (cero red) y falla cerrado. */
pv_status pv_build_styled(const hp_document *doc, int js_enabled, int reader,
                          int prefers_dark, const char *extern_css, size_t extern_len,
                          pv_view **out);
```

- **Dado** `extern_css == NULL`, **cuando** se construye la vista, **entonces** el resultado es
  byte-idéntico a `pv_build_full` (candado de no-regresión).
- **Dado** un `extern_css` con `p{text-align:center}` y un documento sin `<style>`, **cuando** se
  construye, **entonces** los runs de `<p>` llevan `text_align == CSS_ALIGN_CENTER` (la hoja
  externa alimenta la misma cascada que las internas).
- **Dado** un `extern_css` y un `<style>` del documento que declaran la misma propiedad con la
  misma especificidad, **cuando** se resuelve, **entonces** gana el `<style>` del documento
  (viene después en el texto concatenado — orden de cascada).
- El gate de presentación **no cambia**: los colores/estilos de autor (externos o internos)
  siguen gateados por `caps.css` en `render_doc`; `display:none`/flex/grid siguen siendo
  estructurales.

## Contenedores flex/grid generan caja siempre (2026-09-29, tanda 34)

`is_block_like` decidía solo por `display:block|inline-block|list-item` o por la etiqueta, así
que `<a style="display:flex;height:62px;background:…">` —la tarjeta de toda grilla moderna,
p. ej. los "Spaces" de huggingface— no registraba caja y perdía alto, fondo y radio (el mismo
CSS en un `<div>` sí funcionaba). Un contenedor flex o grid es una caja de nivel bloque o
inline (CSS Display 3 §2): `display:flex|grid` ahora es block-like para el registro de cajas.
Dado `<a class=c>` con `.c{display:flex;height:62px}`, entonces hay una caja de 62 px.

## Caché de estilos: índice hash y cadena de custom properties (tanda 34)

`pv_style_cache` indexa nodos con direccionamiento abierto (la búsqueda lineal hacía la
resolución cuadrática en el número de elementos) y guarda por nodo su cadena de custom
properties (`cvr_chain`), que se pasa al hijo como `css_element.vars` en el mismo recorrido
raíz→abajo que el `font-size` (spec/css_vars.md, "Alcance por elemento"). Los nodos de la
cadena se crean solo para elementos que declaran algo distinto de lo heredado y los libera
`pv_style_cache_free`.

## `<button>` es una caja con contenido, no un control con etiqueta (tanda 40)

HTML *Rendering* §15.5.3: un `<button>` es un elemento `inline-block` cuyo contenido
(texto, `<svg>`, `<span>`, imágenes) se maqueta como el de cualquier otra caja. Antes se
aplanaba a un `PV_INPUT` con `collect_text` y, si no había texto (el botón-ícono
universal: `<button><svg>…</svg></button>`), se **inventaba** la etiqueta `"Button"` o
`"Submit"` — una cadena que no viene del HTML/CSS/JS, pintada con el cromo del tema por
encima de todo el estilo del autor (medido en github.com e ipinfo.io).

**Hoja UA.** Las reglas de presentación de la hoja UA de Firefox para `button` viajan
como CSS real en una capa `@layer` declarada ANTES que cualquier hoja del autor
(`PV_UA_CSS`): por CSS Cascade 5 §6.4 una capa anterior pierde contra toda capa
posterior y contra todo lo no estratificado, que es exactamente la precedencia del
origen UA para declaraciones normales. Ninguna regla UA es `!important`.

| Propiedad | Valor UA (Firefox) |
| :-- | :-- |
| `padding` | `1px 6px` |
| `border` | `1px solid #8f8f9d` |
| `border-radius` | `4px` |
| `background-color` | `#e9e9ed` |
| `color` | `#000` |
| `font-size` | `13.3333px` |
| `text-align` | `center` |

**Envío del formulario.** Un `<button>` de tipo submit (el tipo por defecto) dentro de un
`<form>` emite, al visitarse el elemento, un run `PV_INPUT` de tipo `PV_IN_SUBMIT_BOX`:
invisible (no se maqueta ni pinta, como `PV_IN_HIDDEN`), sin etiqueta, con el
`node_id` del botón y los datos del formulario. Un clic sobre contenido cuya cadena de
cajas contiene la caja del botón envía ese formulario por el MISMO `submit_form`
(evento `submit` para JS incluido). Un `<button type=button|reset>` no emite proxy: es
inerte sin JS y con JS el clic llega por `dispatch_click` como en cualquier elemento.

Dado-Cuando-Entonces:
- Dado `<button><svg/></button>`, cuando se construye la vista, entonces no aparece
  ningún run con el texto `Button` ni `Submit`, y aparece el `PV_SVG`.
- Dado `<button>Go <b>now</b></button>`, entonces el texto sale como runs de flujo
  (`Go `, `now` en negrita), no como la etiqueta de un control.
- Dado `<form><button name=a value=1>Send</button></form>`, entonces hay exactamente un
  `PV_INPUT` `PV_IN_SUBMIT_BOX` con nombre `a`, valor `1` y el `node_id` del botón.
- Dado `<button type=button>X</button>`, entonces no hay ningún `PV_INPUT`.
- Dado `button{background:red}` del autor, entonces el fondo de la caja del botón es
  rojo (la capa UA pierde); sin regla del autor es `#e9e9ed`.

Fuera de alcance: `<input type=submit|button|reset>` sigue siendo un control pintado
(no tiene hijos); el aspecto nativo `appearance:auto` más allá de la tabla de arriba.

**Etiqueta de `<input type=submit|reset|button|image>`** (HTML §4.10.5.1.18–21): la etiqueta
es el atributo `value` **si existe, aunque esté vacío**; solo sin atributo se usa la etiqueta
por defecto, `Submit` (submit/image) o `Reset` (reset). `type=button` no tiene etiqueta por
defecto. Inventar `Submit` sobre `value=""` pintaba la palabra con la fuente de iconos del
autor (DuckDuckGo: `font-family:"ddg-serp-icons"`, lupa por `::before`) y salía un garabato
encima de la lupa en cada página de resultados.
- Dado `<input type=submit value="">`, entonces el texto del run es `""`.
- Dado `<input type=submit>`, entonces `Submit`; `<input type=reset>`, `Reset`.
- Dado `<input type=button>`, entonces `""`; con `value=Go`, `Go`.

## Cajas generadas: `::before` / `::after` con estilo propio (tanda 40)

CSS 2.1 §12.1: el pseudo-elemento es una CAJA con su propio estilo, no solo un texto.
`css_resolve_pseudo` resuelve ese estilo (solo las reglas cuyo sujeto lleva el pseudo,
todas sus declaraciones, sin estilo inline) y `content_before_on`/`content_after_on`
distinguen `content:""` (genera caja) de `none`. `page_view` registra la caja generada
con una clave etiquetada (dirección del elemento | 1/2, nunca desreferenciada) cuyo
padre es la caja del elemento, y el run del pseudo lleva ese `block_id`.

- Solo genera caja un pseudo que NO es inline (`display` de bloque/inline-block/flex/
  grid, posicionado o flotante) y que decora o dimensiona algo. Uno inline sigue siendo
  texto de su línea: una caja ahí parte la línea (los `[`/`]` de cada referencia de
  Wikipedia multiplicaban su número de líneas).
- `display:none` en el pseudo no emite nada, tampoco su texto.
- El veredicto se memoriza por elemento (`pseudo_memo`): la cascada del pseudo corre una
  vez aunque cada nodo de texto del elemento pregunte.
- Un `::before` en flujo toma el run del elemento vacío; uno posicionado añade su propio
  run fuera del flujo y el elemento conserva el suyo.

- **Un elemento cuyos hijos son solo elementos** (`<a><span>Leer</span></a>`) no tiene nodo de texto que
  lleve sus pseudos (`src/pv_generated.c`, `pv_gen_*`): el `::before` sale al entrar en él y el `::after` al
  salir, una vez, con el contexto (contenedor, caja, estilo) de un nodo de texto suyo en ese sitio. En un
  contenedor flex/grid es un ítem propio con sus `flex-*`/`align-self`. Un clearfix sin caja no emite nada.
  Página `examples/pseudo-element-only-host.html` (= Firefox); antes se perdían todos.

Dado `.thumb::before{content:"";display:block;padding-top:56.25%}`, entonces la caja
generada existe con el padding porcentual y la miniatura reserva el alto 16:9
(youtube.com: 43.30 → 7.31 en `make parity`).

## Ítems flex/grid: blockificación, `min-width:0` y la imagen sin fuente (2026-10-15, tanda 42)

- **Un ítem flex/grid es BLOCKIFICADO** (CSS Display 3 §2.7, Flexbox §4): su
  `display:inline` no le quita la caja. `is_layout_item` (el padre es contenedor)
  entra en la decisión de registrar caja, y un **margen horizontal** basta para que
  un ítem la tenga — es el único lugar donde puede vivir ese margen. Medido en el pie
  Bootstrap de justpaste.it (`.nav{display:flex} li{display:inline!important;
  margin-right:10px}`): "AccountTermsPrivacy" salía pegado. Un inline que NO es ítem
  sigue sin caja (no rompe su línea). `test_flex_item_inline_is_blockified`.
- **`min-width:0` es un mínimo DECLARADO**, no el `0 = sin poner` de `box_min_w`:
  apaga el mínimo automático (Flexbox §4.5), que es lo que deja encoger una columna
  `flex:1` junto a una barra lateral fija. Viaja como `pv_box_def.box_min_w_set`
  (códec: `TAB_WIRE_BOX_F_N` 222 → 223). `test_box_min_width_zero_is_declared`.
- **Colocación por línea de un ítem que ES contenedor**: la del envoltorio viaja en
  `pv_cont_def.item_{col,row}_{start,span}`, resueltos contra las pistas del PADRE
  en `link_cont_chain` (`spec/grid_areas.md` §6), igual que sus props flex.
- **Una `<img>` sin fuente cruza el IPC como imagen.** La tanda 30 la emitía como
  `PV_IMAGE` con `src ""`, pero `read_view` la degradaba a `PV_TEXT` cuando `src`
  venía vacío: en el navegador real (que siempre cruza el pipe) la tarjeta perdía su
  caja de 200×280 y el `alt` fluía como párrafo, mientras los tests de `page_view`
  (que no cruzan el pipe) seguían verdes. `test_load_srcless_image_stays_image` en
  `test_tab` es el candado del lado del códec.

## Tanda 43 (2026-10-16)

- **Margen UA del `<body>` (HTML Rendering §15.3.1) como insets raíz:**
  `pv_root_insets` da `PV_UA_BODY_MARGIN` (8 px) en cada lado cuyo margen el autor no
  declaró; un lado declarado (incl. 0) es del autor (su margen no-cero genera la caja
  del body). Viajan en `pv_view.root_m` (cabecera de vista 4 → 8 enteros) y el pintor
  maqueta la página dentro de ellos: el inset superior es `prev_bottom` inicial, así
  que colapsa con el margen del primer bloque (el raíz no colapsa con el lienzo). Se
  borró el atajo que tomaba `html_margin_top` como margen en los cuatro lados.
- **Clases**: el atributo `class` de ≥ 256 bytes ya no pierde TODAS sus clases, ni las
  posteriores a la 16ª: el nodo de selector derrama a un bloque propio en el heap
  (`split_classes`, tope anti-DoS 64 KiB), liberado al terminar cada resolución.
- **Fila anónima de inline-blocks**: un hijo `position:absolute|fixed` o
  `display:none` no la descalifica; su `justify` sale del `text-align` que hereda el
  propio contenedor, nunca de uno declarado dentro de un ítem (el `center` UA de un
  `<button>`). La caja de un inline-level guarda `line_align` (BOX 223 → 224).
- **`<svg>` fuera de flujo**: como `<img>`: sin corte de línea, su propia caja como
  ancla, `oof`.
- **Controles**: el `<input>` registra su caja propia en `own_box_id`; con fondo o
  borde de autor el pintor no dibuja el chrome nativo. `button` lleva
  `box-sizing:border-box` en la hoja UA (como Firefox).
- **`width:max-content|fit-content`** → `pv_box_def.box_w_intrinsic` (BOX 224 → 225):
  la caja se encoge a su contenido de texto (falta: contenido solo de cajas).
- **SVG `stroke`/`stroke-width`/`fill:none` de CSS** (heredan, SVG 2 §13.2): se
  escriben como atributos al FINAL de la etiqueta raíz del `<svg>`
  (`pv_svg_append_root_attrs`, pura): el parser aplica en orden, así que el valor de
  la cascada gana al atributo del autor. Nada nuevo cruza el IPC.
- **`text-wrap(-style): balance`** → `pv_run.text_balance` (hereda; BOX B 59 → 60).
- **Imagen en flujo**: lleva como `block_id` su caja ANCESTRA más cercana (antes -1):
  la caja de una tarjeta abre antes que su portada. La caja PROPIA sigue en
  `own_box_id`. `img_h_css` / `img_inline` (B 60 → 61, bits) dicen si su alto es CSS
  px y si es de nivel inline.
- La UA identity (`ua_tag`) del bloque viaja también en los runs de controles.

## Tanda 44 (2026-10-17): alturas `%`, espacio libre de columnas, grid de filas, caras UA

- **Altura porcentual** (`spec/box_style.md` §4z): se resuelve en la MISMA cadena
  raíz→abajo memoizada que el `font-size` (`pv_style_cache.def_h`): cada elemento
  guarda su altura de contenido definida (-1 = indefinida) y su hijo resuelve
  `height`/`min-height`/`max-height` en `%` contra ella. La raíz tiene el ICB
  (`CSS_MEDIA_DEFAULT_HEIGHT`, el mismo de `vh`); `fixed` también; un `absolute` con
  padre indefinido no se reescribe. Contra un bloque indefinido `height:%` queda
  **sin declarar** (no `auto` armado a 0). Medido: sticky footer de justpaste/bgp/osm.
- **Espacio libre de una columna flex que fluye como bloque**: con alto definido
  (`height` o `min-height`), cada hijo con `flex-grow` o `margin-top/bottom:auto`
  recibe `pv_box_def.col_grow/col_mauto` (y caja propia); el pintor reparte
  `fx_col_free_split` al cerrar la caja de la columna. La columna ya NO se vuelve
  contenedor real por eso: conserva todo el motor de bloques.
- **Contenedor sin caja propia**: `pv_cont_def.box_own` (cruza el códec); solo la
  caja propia aporta el alto definido de un contenedor (una caja prestada es de
  un ancestro: el `<form>` de bgp heredaba 1080 px).
- **Ítem de layout con solo fondo** genera caja (para poder estirarse).
- **Grid**: `grid-template-rows` lleva tamaños (`css_style.grid_row_h`,
  `pv_cont_def.row_h`); ver `spec/box_tree.md`/`box_tree.c` `grid_size_rows` y
  alineación de bloque en el área (stretch por defecto: tarjetas de igual alto).
- **Flotante dentro de un ítem flex/grid** (no el ítem mismo): se maqueta como
  banda en el flujo del ítem (`float_inside_item`, `root_cont_in`); las filas de
  la banda llevan `rc_row.x_local`. `pv_run.float_w/float_w_pct/float_box`: el
  ancho y la caja PROPIOS del fundador (un `width` de descendiente no es el del
  flotante: un flotante `auto` encoge a su contenido + padding/borde, acotado por
  su `max-width` contra el bloque contenedor).
- **Caras UA de contenido de frase** en `PV_UA_CSS`: `u, ins` subrayado,
  `s, strike, del` tachado, `mark` resaltado, `abbr[title]` punteado.

## Tanda 45 — saltos de línea, `hidden`, flotantes e identidad de bloque

- **Saltos de línea** (`pv_run.br_line`, flags `PV_BR_*`). Un `<br>` que ABRE una
  línea (primer contenido de su bloque, tras un bloque, o tras otro `<br>`) deja una
  línea vacía del alto de su strut (CSS 2.1 §9.4.2): un run vacío con
  `PV_BR_EMPTY`. El run que consume la ruptura de un `<br>` dentro del MISMO bloque
  lleva `PV_BR_CONT`: el pintor abre línea sin volver a colapsar los márgenes del
  bloque (antes cada `<br>` en un `<p>` metía 16 px fantasma). Un `<br>` con
  `display:block` sigue siendo un salto, no un bloque vacío. Un `<br>` oculto
  (`display:none`, `hidden`) no rompe nada.
- **Atributo `hidden`** = `display:none` de la hoja UA (HTML Rendering §15.3.1):
  estructura, vale con CSS de autor apagado, y un `display` de autor en el elemento
  lo anula.
- **Dentro de un flotante no se suprime ningún `block_break`**: `float_id` nombra UN
  elemento, y la supresión aplanaba todos sus párrafos en una línea.
- **`pv_run.block_node`** (y `pv_cont_def.node_id`): id DOM del elemento de BLOQUE del
  run y del contenedor. `block_id` responde por la caja decorada más cercana; esto
  responde "¿el bloque de este run ES el contenedor/ítem?", que decide de quién son
  los márgenes (Flexbox 3/4: ítems y contenedores no colapsan márgenes entre sí).
  Cruza el códec (B[65], cf[]). `pv_node_map_id` pasa a O(1) (índice hash).
- **Caja propia de `<img>`**: solo la de su propia decoración (borde, margen, ancho);
  nunca la del ancestro. Un `<img>` hijo directo de un contenedor flex/grid está
  blockificado (`img_inline = 0`).
- **`pv_run.justify_self`** / `pv_cont_def.item_justify_self`: `justify-self` del
  ítem (B[66]).

### Un `inline-block` o una caja `inline` que ABRE la línea (2026-11-23)

**Dado** un `inline-block` con texto propio (solo runs de su caja, sin bloques internos) que
abre una línea, **cuando** el siguiente run en flujo tras sus runs no lleva `block_break`,
**entonces** es un átomo de esa línea igual que a mitad de frase (`text_atom_continues_line`):
el badge y su etiqueta (`<span class=badge>972</span> likes`) comparten línea, como en Firefox
(CSS 2.1 9.2.2). Antes se abría como bloque y la etiqueta bajaba a la línea siguiente. Un
`inline-block` estructurado o solo en su línea conserva el tratamiento de bloque (botón
centrado por `text-align`).

**Dado** una caja `display:inline` con borde/fondo que abre la línea de un párrafo
(`<p><kbd>Esc</kbd> closes`), **entonces** la línea anterior se cierra ANTES de abrirla
(`atom_first`): abierta primero, su caja se materializaba en la línea previa (un guion arriba
de la página, una cajita tras la última palabra del párrafo anterior). Su borde derecho cae en
píxel entero, como en Firefox.

**Dado** una línea que se cierra porque un `<code>` con fondo pasa a la siguiente, **entonces**
la banda de la fila es el fondo que comparten SUS fragmentos (`line_bg`), no el del run actual:
antes el color del `<code>` pintaba toda la línea anterior.

### Cajas de nivel inline: elementos `display:inline` con modelo de caja (2026-10-18)

Padding, borde y margen horizontales **sí aplican** a un elemento en línea (CSS 2.1 8.1,
10.3.1): un `<a style="padding:0 15px">` empuja el texto vecino 15 px a cada lado, y un
`<span>` con fondo, borde y radio es una píldora. `display:inline` no registraba caja
(`generates_box`), así que el padding se perdía y el fondo pintaba pegado al texto.

**Dado** un elemento en línea (`display` sin declarar o `inline`, no flotante ni
posicionado, no ítem flex/grid) con padding/borde/margen horizontal, o con fondo y además
radio, borde o padding vertical (`css_inline_boxdeco`)
**entonces** `page_view` registra su caja y estampa `pv_box_def.display = CSS_DISP_INLINE_BOX`
(valor interno, nunca producido por el parser; cruza el IPC como entero crudo).

**Dado** un run cuya caja más profunda es `CSS_DISP_INLINE_BOX`
**entonces** el pintor la trata siempre como caja de nivel inline (abre la línea si hace
falta; nunca `open_box`), con el modelo de `rc_ibox`: arreglo `rc_state.ibx[]` (varias cajas
inline por línea; antes una sola y la segunda partía la línea), margen izquierdo + padding +
borde delante del texto, padding + borde + margen derecho al salir de la caja.

**Dado** que el espacio entre palabras que separa la caja del texto anterior llega al abrirla
**entonces** el espacio queda **fuera** de la caja (`ibx_advance` mueve `pen0` con el pen).

**Dado** `flush_line` con cajas inline abiertas
**entonces** una `INLINE_BOX` cubre el **área de contenido** (ascent + descent de la fuente,
más padding y borde verticales, CSS 2.1 10.6.1) centrada en la línea base; un `inline-block`
conserva el alto de la fila completa.

**Fuera de alcance:** una caja inline que cruza un salto de línea termina en el salto; cajas
inline anidadas dentro de otra caja inline abierta no abren la interior.

### Interlineado: el *leading* se parte en dos (2026-10-18)

CSS 2.1 10.8.1: el espacio que un `line-height` agrega sobre ascent + descent se reparte
mitad arriba y mitad abajo, así que el texto queda en el **medio** de su línea. El pintor
ponía la línea base en `top + ascent` y dejaba todo el leading debajo (texto "pegado arriba"
con `line-height:1.5`). `flush_line` fija `row.ascent = line_asc + (h - (line_asc+line_desc))/2`
(negativo si la línea es más baja que la fuente).

### Un run fuera de flujo no es ítem ni suma ancho (2026-10-18)

`nested_cont_basis` (max-content de un contenedor anidado) agrupaba cada run por ítem y un
run fuera de flujo (`sr-only` de 1 px con texto "1 of 9", insignia de esquina) quedaba como
ítem propio, sumando su texto: el menú de Discord medía ~150 px de más y apretaba a su
vecino ("Log in" en dos líneas). Un run con `item_at_level < 0` y `block_leaves_flow` se salta.

### La caja raíz del ítem encierra TODO su contenido (2026-10-18)

`item_root_box_pass` elegía como caja del ítem la caja más cercana al contenedor entre los
runs que **tenían** caja, ignorando los que no. Un ítem con `<p>Hola</p><pre decorado>` tomaba
la caja del `<pre>` como suya y la abría al inicio del ítem, **encima** del párrafo. Un run con
contenido real (texto no blanco, o reemplazado) que ninguna caja candidata encierra ahora hace
que el ítem **no tenga** caja raíz (`run_is_content`: el placeholder vacío de una caja
decorada no cuenta). Las filas de un ítem plano **suman** su origen de columna en vez de
asignarlo (`x_off +=`), y el run dentro de una caja anidada fluye en su rect de contenido
(`indent_px`, `bg_w`): el texto de un bloque con padding dentro de una tarjeta pegaba al borde.

### `white-space:pre` conserva la sangría inicial (2026-10-18)

`flow_text` avanzaba `pen_x` por los espacios iniciales de una línea de `<pre>` **antes** de
`open_line`, que resetea el pen: cada línea de código perdía su sangría (y, con el clip, sus
primeros caracteres). Ahora se abre la línea antes de avanzar.

### `width:fit-content` en una grilla de pistas fijas (2026-10-18)

El max-content de una grilla es la suma de sus pistas más los huecos (CSS Sizing 3 5.1);
`box_shrink_width` medía solo la línea de texto más ancha. Y los márgenes `auto` centran un
ancho intrínseco (`css_hbox_resolve`: `center` también con `fit-content`/`max-content`).

### `background-color: currentColor` (2026-10-18)

El fondo `currentColor` es el `color` computado del elemento, heredado si no declara uno
(cada barra de hamburguesa y cada divisor). `box_reg_id_ex` lo resuelve con
`inherited_text_color` al registrar la caja; antes caía a "sin fondo".

## Tanda 51 — cajas sin contenido en flujo, `<video>` sin fuente, icono inline-block vacío

- **Una caja existe aunque todo su contenido esté fuera de flujo** (CSS 2.1 §9.3.1). Un
  elemento es «hoja sin contenido» también cuando sus hijos son contenedores simples
  (`div/span/section/…` sin decoración, sin tamaño, sin `aspect-ratio`) que a su vez no
  tienen contenido en flujo (`is_plain_wrapper`, `element_is_content_leaf_d`, profundidad
  acotada por `PV_TEXTLESS_DEPTH_MAX`). Sin esto el marco del hero de github.com (un `<video>`
  absoluto dentro de un `div`) no abría su caja y toda la sección colapsaba. Test
  `test_build_frame_with_only_oof_content_keeps_box`.
- **Un `<video>`/`<audio>` sin `src` ni `<source>` no emite run pero conserva su caja CSS**
  (`media_has_source`): el cuadro oscuro de `background-color` que se ve antes de cargar el
  reproductor. Cae a la rama de caja vacía como cualquier elemento decorado. Test
  `test_build_sourceless_video_keeps_its_box`.
- **Un margen declarado en un encabezado cuyo hijo en bloque es un enlace** (`h2{margin:0}`
  con `a{display:block}`) viaja con el run (el modelo plano pliega la caja del encabezado en
  el run); si el encabezado es un átomo `inline-block` el margen es del átomo y no se filtra
  al bloque de arriba (`heading_in_atom`). Antes el margen UA del `h2` empujaba 26 px cada
  ítem de la barra de slashdot. Test `test_dump_layout_inline_block_heading_keeps_author_margin`.

## Tanda 62 — el margen horizontal negativo es real (CSS 2.1 §10.3.3, Flexbox §9.7)

- **`pv_box_info.l/r` (y sus mitades `%`) son margen + padding y pueden ser negativos.** El padding es
  >= 0, así que el signo lo da un margen negativo. `css_hbox_resolve` los recortaba a 0: se
  perdían `margin:0 -15px` de `.row` de Bootstrap, `margin-right:-10%` de la fila hero de GitHub y
  todo el idioma de "sangrar" una caja hacia afuera. Ahora viajan con su signo.
- **Un ítem flex mide por su caja EXTERIOR** (`size + ml + mr`): con `margin-right:-100px` el
  ítem libera 100 px al espacio libre y el hermano `flex:1` los toma. `item_sides_from_box` solo
  fuerza 0 en un borde que la cascada nunca escribió (`PV_LEN_UNSET` y sin `%`).
- Sonda `flex-pct-visual` (corpus de `parity`) y test
  `test_dump_layout_flex_item_negative_margin_widens_sibling` (rojo verificado: sin el fix el
  texto medía 500 px, Firefox y ahora Freedom 600).

## Tanda 62 — `loading="lazy"` en `<img>` (2026-10-24)

- **`pv_run.img_lazy`** (`loading` = `lazy`, sin distinguir mayúsculas) cruza el IPC en el bit 2 de
  `b[60]` (sin ensanchar el cable) y llega a `rd_block.img_lazy`. `eager`/ausente = como siempre.
- **La ventana difiere la descarga** de una imagen lazy de red (no `file:`/`data:`): `load_images(..., defer=1)`
  deja su slot `deferred`. Tras cada layout, `load_lazy_images` carga las que están a menos de
  `FC_LAZY_IMAGE_MARGIN_PX` (1000) del viewport por el mismo fetch gateado + decodificación en el
  worker; cada tanda re-maqueta (máx. 4 pasadas, 16 imágenes por pasada). Una imagen diferida que
  el layout nunca colocó en una fila (subárbol fuera de flujo) se carga de inmediato: fail-open, el
  contenido nunca queda ausente.
- **Un render de una pasada (PNG/PDF) carga todo** (`defer=0`): no hay scroll. `FREEDOM_TRACE_FETCH=1`
  imprime `fetch[image]` por cada imagen, eager o diferida (medido en lobste.rs con margen 150: 13 al
  cargar, 21 tras el primer scroll, 25 al final).

## Tanda 63 — el ítem flex es el WRAPPER, no el contenedor anidado (2026-10-24)

- **Un ítem cuyo único contenido es un contenedor flex/grid anidado** (`item_sides_at_level`) tomaba
  la caja del contenedor anidado como la del ítem, saltándose el wrapper intermedio. Ahora se
  asciende hasta el hijo directo de la caja del contenedor: el `width:65%; margin-right:-10%` de
  `.visual` (GitHub) deja de perderse a favor del `width:120%` del marco que contiene. Sin wrapper,
  la caja del contenedor anidado ya es ese hijo y el ascenso no se mueve.
- Test `test_dump_layout_flex_item_is_wrapper_around_nested_container` (rojo: texto 155 px, Firefox
  y ahora Freedom 368). Aislado con ddmin automático de las reglas CSS de la página real (de ~5000 a 5).

## Tanda 65 — la cascada ya no copia 7 KB por consulta (2026-10-24)
- **`css_style` mide 7104 bytes** y `cached_element_style` lo devolvia por valor: los recorridos de
  ancestros/subarbol (`resolve_context`, `subtree_is_oof`, `subtree_has_own_text`, `cell_has_nested_table`,
  `flow_table`, ...) lo llamaban ~100 veces por elemento (2.6 M llamadas en Wikipedia = ~3 GB de `memcpy`
  por construccion). `cached_element_style_ref` devuelve un puntero a la entrada memoizada; la copia por
  valor queda para quien necesita modificarla (`resolve_context` copia solo los niveles que ajusta: un
  hueco de columna o los valores UA de un `<fieldset>`).
- **El puntero es estable mientras viva la cache:** al crecer, los bloques `style[]` viejos se RETIRAN (no se
  liberan) hasta `pv_style_cache_free` (las entradas se escriben una vez y no cambian). Los caminos
  degenerados (sin cache, OOM) usan un anillo de 8 estilos para que dos referencias vivas no se pisen.
- **No se construye el snapshot "pre-script" cuando ningun script va a correr** (JS apagado o pagina sin
  scripts): era una segunda cascada completa (170 ms en Wikipedia) sin utilidad.
- Medido (`pv_build_styled`, mejor de 8): Wikipedia 165 -> 108 ms, Hacker News 13.3 -> 8.7 ms; `parity`,
  `layout-diff` y `drops` sin cambios. Sigue: `fill_css_node` por cada nodo de la cadena de ancestros de cada
  elemento y `cch_pseudo_style` por elemento.

## Tanda 67 — generados e ítems de columna (2026-10-25)

- **Un `::after` de un elemento con hijos lleva el contexto de su elemento** (`pv_after_pending`): se
  captura al armarlo (contenedor, ítem, caja, estilo de texto, color) y UN emisor lo aplica al salir del
  elemento y en el volcado final. Antes solo lo recibía si el pseudo tenía caja propia; sin él, el run
  quedaba fuera del ítem flex y partía su banda (`[ ETIQUETA ]` de las tarjetas de GitLab).
  Test `test_after_content_stays_in_flex_item`.
- **El contenido generado hereda el color del elemento** (CSS 2.1 §12.1), no su `color` propio:
  `pv_inherited_color` (marcha acotada por los ancestros). `test_pseudo_content_inherits_color`.
- **Los hijos de una columna flex que fluye como bloque se blockifican** (CSS Display 3 §2.7):
  `is_flow_column_item` en `resolve_context`. `<p class=stat>` flex columna con dos `<span>` apila los dos.
  `test_flex_column_blockifies_inline_items`.

### Contenedores flex/grid de nivel inline: `display:inline-flex` / `inline-grid` (tanda 88, 2026-11-13)

**Causa.** `inline-flex` e `inline-grid` se plegaban a `flex`/`grid` en el parser
(`cb_interp_display`), es decir, a una caja de nivel **bloque**: ancho completo y una por
línea. Es el `display` de casi todo botón de design system (Codex de MediaWiki, Primer,
Bootstrap `.btn` moderno): fuera de un contenedor flex salían a lo ancho y apilados. En la
portada de es.wikipedia el botón-icono de búsqueda tomaba su `max-width:28em` (448 px) como
ancho y partía la cabecera en dos filas.

**Modelo.** El `display` exterior viaja aparte del interior (CSS Display 3 §2):
`cb_interp_display` devuelve `CSS_DISP_FLEX|GRID` con el bit `CSS_DISP_INLINE_OUTER`;
`apply()` lo separa en `css_style.display` (interior, sin cambios para todo consumidor) y
`css_style.display_inline` (0/1). Ningún `display == CSS_DISP_FLEX` existente cambia.

- **Dado** un elemento `inline-flex`/`inline-grid` en flujo, sin `width` declarado y que NO
  es ítem de un contenedor flex/grid, **cuando** se registra su caja, **entonces**
  `box_w_intrinsic = 1`: encoge al contenido (CSS 2.1 §10.3.9, igual que `inline-block`),
  acotado por `min-width`/`max-width`.
- **Dado** el mismo elemento **como ítem** de un contenedor flex/grid, **entonces** nada
  cambia: el ítem está *blockificado* (Display 3 §2.7) y lo dimensiona su contenedor.
- **Dado** un padre de nivel bloque cuyos hijos elemento son todos `inline-block` **o**
  flex/grid de nivel inline (sin texto propio), **entonces** forman la misma fila anónima
  con wrap que ya forman los `inline-block` (`children_all_inline_block`).
- **Dado** un contenedor flex/grid **flotante** que es el **único** hijo en flujo de su
  padre (sin texto propio), **entonces** es el único ítem de la fila anónima del padre,
  con `justify` = lado del flotante (`right`→`END`), y **no** funda banda de flotantes
  (`float_id < 0`): encoge al contenido (CSS 2.1 §10.3.5), queda en el borde de su lado y
  el padre lo contiene (un ítem flex con un botón-icono flotante). Junto a texto u otros
  hermanos sigue siendo un flotante (`float_id >= 0`) y su caja viaja con
  `box_w_intrinsic = 1` y `line_align` = su lado.
- **Registro de contenedores:** `PV_MAX_CONTAINERS` = 1024 (antes 256), en heap
  (`cont_reg_init`/`cont_reg_free`) y compartido con el códec IPC. Una portada de design
  system registra ~450; pasado el tope el contenedor perdía su layout en silencio (el
  grid del pie de GitHub caía a flujo). `PV_MAX_FLOATS` sigue en 256.
- **Fuera de alcance (abierto):** un `inline-flex` en una línea **mixta** con texto encoge
  pero abre su propia línea (no es todavía un átomo de la línea del texto); `vertical-align`
  de la caja flex.

### Los ids de la vista son handles del DOM vivo (tanda 90)

`pv_run.node_id`, `pv_box_def.node_id`, `pv_cont_def.node_id` y `block_node` identifican el
elemento ante el worker: con ellos el padre despacha clics/eventos y entrega la geometría
(`spec/js_geom.md`). `pv_build` los numeraba por **orden de documento**, que coincide con
los handles de `dom_build` solo mientras nadie muta el árbol: `dom_create_element` **añade**
handles al final. Tras un `insertBefore` todo elemento posterior quedaba con el id de su
vecino — `getBoundingClientRect` devolvía el rect del elemento anterior, el nodo nuevo
ceros, y un clic se despachaba al vecino. Medido: sonda con un `<div>` insertado por script
antes de dos hermanos (Firefox `b` top=60 200x60; Freedom top=40 150x23), y en github.com
las palabras del titular (creadas por SplitText) con rect 0x0.

- `pv_build_live(..., const pv_node_ids *ids, ...)`: cuando el llamador entrega un
  resolvedor (`id_of(ctx, nodo nativo)`), el id de cada elemento es **el que el resolvedor
  devuelve** — en el worker, `dom_handle_of_native`, que registra el nodo en el índice la
  primera vez que lo ve (un subárbol de `innerHTML` aún sin handle) sin mover
  `dom_mutation_count`. `DOM_NODE_NONE` del resolvedor se respeta (el elemento queda sin
  id, nunca con uno ajeno).
- Sin resolvedor (`ids == NULL`: headless sin JS, tests, fuzz) el id sigue siendo el
  ordinal de documento, byte-idéntico.
- Dado un resolvedor que devuelve `ordinal + 100`, cuando se construye la vista, entonces
  el `node_id` de cada run es el de su elemento más 100.

### Cajas inline anidadas (2026-11-20, tanda 92)

Las cajas de nivel inline de una línea forman una **cadena**: `rc_ibox.parent` es el índice (1-based)
de la caja inline que la contiene. Una píldora `display:inline` con borde dentro de un `inline-block`
(`.tags` de lobste.rs, con `margin-right` para tener caja propia) es caja HIJA del átomo, no su fin.
`leave_inline_box` cierra desde la más interna mientras el run no pertenezca a ella ni a un
descendiente; la reconciliación salta las cajas ya abiertas de la cadena, abre dentro solo cajas
de nivel inline (un bloque dentro de un átomo sigue siendo interno) y, tras abrir una, sigue con la
siguiente del camino. Ascenso/descenso y el avance del espacio inicial se propagan a toda la cadena.

Dado `<span style="display:inline-block;margin-right:4px"><a style="border:1px solid">x</a></span>`
entonces se pintan las dos cajas, como en Firefox (sonda `nested-inline-pills`).

**Bloque con ancho en la medida max-content:** un run que abre la caja de un bloque (o `display`
UA de bloque) con `width` px declarado aporta ese ancho de contenido a la medida del ítem que lo
contiene (Sizing 3 §5.1), haya texto o no; el padding lo suma `item_inner_inset`. Un `%` es cíclico
(= auto). Sonda `flex-sized-block-item`.

### `float` no se aplica a un ítem flex/grid (tanda 100, 2026-11-23)

Flexbox 1 §4 / Grid 1 §6.1: un hijo de un contenedor flex o grid es un ítem y su `float` no tiene
efecto. El paseo de contexto fundaba una banda de flotante igual: el interruptor de modo oscuro de
jkanime (`.switchBtn{float:left}` dentro de un `.row` de Bootstrap) abría una banda y el buscador
bajaba a la línea siguiente, con la píldora pintada como una franja negra de 530 px. Ahora el
fundador se descarta si el padre del elemento es un contenedor de autor
(`parent_is_author_container`). `test_build_float_ignored_in_flex_item`.

### Un campo de texto conserva el fondo UA `Field` (tanda 100)

Un `<input>`/`<textarea>` de texto cuyo marco de autor reemplaza el nativo (marco anulado, un
borde o un radio: el pintor deja de dibujar el campo propio) sigue teniendo el
`background-color: Field` del UA salvo que el autor declare uno (HTML Rendering §15.5.15). Se
pinta blanco (`PV_UA_FIELD_BG`) en la caja propia; `transparent` (−3) y un color de autor se
respetan; botones, casillas y `<select>` no se tocan. Antes el buscador redondeado de jkanime
(`border:0;border-radius:25px`) era transparente. `test_build_input_keeps_ua_field_background`.

### Ancho encogido de una caja fuera de flujo (tanda 100)

Una caja `absolute`/`fixed` con `width:auto` mide su max-content (CSS 2.2 §10.3.7) con la misma
función que todo shrink-to-fit (`box_shrink_width`), que suma el padding/borde de las cajas entre
el texto y la caja. Y en la medida (`measure_item_w_at`) dos runs bajo **distintos** contenedores
flex/grid de nivel bloque (el más externo, no una fila anónima) van en líneas distintas: cada
contenedor es una caja de bloque. La barra lateral fija de jkanime (un `<a display:flex>` por
entrada) medía «Inicio Directorio Comunidad» como una línea sin padding: 272 px contra 96 en
Firefox, y tapaba el reproductor. Mismo efecto en la píldora «Log in» de Discord (46 → 80 px) y
en la cabecera de Wikipedia (66 px con el logo a +14, = Firefox).

### `monospace` genérica a su propio tamaño (tanda 102, 2026-11-23)

Firefox (y Chrome) dan a la familia genérica `monospace` su propio tamaño por defecto en vez de
16 px. La preferencia de Firefox dice 13 (`font.size.monospace.x-western`) pero en Linux
`getComputedStyle` devuelve **12 px** (medido en el host de paridad): `FC_MONO_DEFAULT_PX` = 12. Se aplica solo cuando el tamaño **deriva del `medium`
inicial** (ningún ancestro ni el propio elemento fija un tamaño absoluto: px/pt/rem/keyword) y la
familia efectiva es **solo** la genérica: la UA de `code`/`kbd`/`samp`/`tt`/`pre` o un
`font-family: monospace` declarado. Un tamaño relativo (`em`/`%`, escala UA de encabezado) se
multiplica sobre esa base: `<h1><code>` = 2 × 12.

- **Dado** `<p>t <code>x</code></p>` sin CSS de tamaño, **cuando** se construye la vista,
  **entonces** el run de `x` lleva `font_scale` 75 (12/16) y el de `t` 0.
- **Dado** `body{font-size:16px}`, **entonces** `code` queda en 16 px (no deriva de `medium`).
- **Dado** `code{font-family:Menlo,monospace}`, **entonces** no se ajusta (la lista no es solo la
  genérica).
- **Dado** `<pre>` sin CSS, **entonces** 75; **dado** `<h1><code>`, el run es relativo (75 %) al
  tamaño UA del encabezado.

Fuera de alcance: los `em` de caja (padding de `code`) siguen midiendo contra la base de 16 px.


## Estilo propio del texto generado (tanda 106)
- El run de un `::before`/`::after` toma el color, peso e itálica DECLARADOS en el pseudo y, si no,
  los HEREDADOS del contexto de su elemento (`pseudo_text_style`). Antes tomaba lo declarado en el
  elemento: el número de sección de MediaWiki salía negro y recto, y sin la negrita del `h2`.
- Un `::before` inline con texto y margen/padding/borde (`css_inline_boxdeco`) recibe la caja
  `CSS_DISP_INLINE_BOX` que recibiría un `<span>` con ese estilo (`pseudo_inline_box`). El texto
  viaja en el run; se borra de la def de la caja generada Y de la caja propia del elemento, o el
  pintor lo dibujaba dos veces. Un pseudo con solo fondo sigue sin caja (`[`/`]` de Wikipedia).
- Un `display:inline` que ABRE la línea de un encabezado (`atom_first`) se abre como en un párrafo:
  antes la caja del primer hijo inline de un `<h2>` se perdía entera.
- El `width:%` de un flotante viaja como `float_w_pct` (ancho de la COLUMNA, resuelto una vez por
  la banda), nunca como `box_w_pct` de los runs de adentro: allí el pintor lo resolvía otra vez
  contra la columna (25 % de 225 px: la lista de «Related articles» envolvía a 56 px).

## Tanda 107 (2026-11-28): `display: contents`, `display: inherit`, `dialog`, `pre`, `font-family`

### `display: contents` (Display 3 §2.5)
El elemento **no genera caja**; sus hijos se maquetan como hijos de su padre. Antes se reducía a
`block` y el menú de Apple (`.globalnav-menu{display:contents}` bajo un `ul{display:flex}`) salía en
columna. Ahora es `CSS_DISP_CONTENTS` (`getComputedStyle` dice `contents`) y `page_view` lo trata
como **transparente**: no es bloque ni ruptura de bloque (`is_block_like`/`causes_block_break`), no
sale de flujo, no registra caja (su fondo, padding y márgenes no pintan ni desplazan nada), y en el
recorrido de ancestros **no es el ítem** del contenedor de arriba: el ítem es su hijo, con las
propiedades flex/grid de ese hijo. `is_layout_item` mira a través de padres `contents`. Sigue en la
cadena de herencia (su `color`, fuente y enlace llegan a los descendientes).
- **Dado** `div{flex} > a + span{contents} > a + a` **entonces** las tres `a` son ítems distintos
  del mismo contenedor y no hay caja con el fondo del `span`.
- Abierto: los recorridos de hijos de un contenedor (`column_gap_candidate`, fila anónima de
  `inline-block`) todavía ven al elemento `contents` como un hijo más.

### `display: inherit`
La cascada no ve al padre, así que `inherit` en `display` se marca (`CSS_DISP_INHERIT`, nunca un
valor computado) y la memo de estilo por elemento lo reemplaza por el `display` computado del padre
antes de que nadie lo lea. Apple encadena `display:inherit` dos niveles bajo el ítem `contents`.

### `dialog:not([open]){display:none}` (HTML Rendering §15.3.1)
Junto a `[hidden]` en `in_hidden_subtree`; un `display` de autor gana. El modal de búsqueda de MDN
pintaba «Exit search» sobre la cabecera.

### Un salto de línea que TERMINA un nodo de texto de `<pre>` sigue siendo un salto
`<pre>A1\n<span>B2</span>` pintaba «A1B2»: el `\n` final cerraba la última línea del nodo pero el
siguiente run (el `span`) la continuaba. Ahora deja una ruptura pendiente como un `<br>` y el primer
run siguiente del mismo `<pre>` es `PV_BR_CONT` (línea nueva, sin márgenes de bloque). Todo
resaltado de código (`<span class=gp>...</span>` tras cada salto) dependía de esto.

### `font-family` es UNA propiedad
El ancestro más cercano que la declara decide a la vez el cubo genérico, la cara `@font-face` y la
lista de nombres (`family_locked`). Antes cada parte se heredaba por separado: un
`pre{font-family:Consolas,monospace}` sin cara propia tomaba la webfont sans del `body` (python.org).

## Tanda 108 — espacio preservado, flotantes que no abren línea, procedencia del fondo

- **`white-space` se hereda dentro de `<pre>`** (`pre_ancestor`): un `<div class=line>` por
  línea de código (React, CodeMirror, Shiki) conserva la sangría. Bajo `pre`/`pre-wrap` el
  espacio no es colapsable (CSS Text 3 §4.1.1): un run solo de espacios que ABRE la línea es
  contenido; directo en un contenedor flex/grid sigue sin generar ítem. Todo bloque pre-like
  parte sus `\n` en líneas, no solo el `<pre>` mismo.
- **Un `<img>` flotante no abre su línea** (CSS 2.1 §9.5): el salto que consumió sigue
  pendiente, así el `\n` que lo sigue es blanco al inicio de línea y no genera caja (sqlite.org:
  el `.tagline{float:right}` caía debajo del logo).
- **`pv_run.bg_inline`**: el fondo del run es de un elemento INLINE entre el texto y su bloque
  (`bg_from_inline`); el pintor lo pinta tras sus glifos, nunca como banda de ancho completo
  (gnu.org: `<a style=background>` centrado pintaba una barra de 1000 px). Viaja en el bit 2 de
  `b[59]` del códec.
- **`pv_box_def.oof_inline`**: una caja absoluta/fija cuyo display ORIGINAL era inline-level;
  su posición estática queda en la línea, en la pluma. Una de nivel bloque empieza bajo la
  línea abierta, en el borde de contenido de su PADRE (CSS 2.1 §10.3.7). Campo 278 del códec
  de cajas.
- **`width:auto`/`height:auto` del autor ganan a los atributos** (`css_style.width_auto`/
  `height_auto`; HTML §15.4.3: los atributos son pistas de especificidad cero). Un eje `auto`
  con el otro declarado conserva la proporción de los atributos; los dos `auto` = tamaño
  natural. `width="30%"` nunca es 30 px.

## Alto del viewport (tanda 125, 2026-12-12)

`viewport_w` transporta un viewport: un ancho simple (alto normalizado 1080) o `PV_VIEWPORT(w, h)`. El alto
real lo reciben **solo** las páginas allow∩js (el worker lo descarta en cualquier otra carga: es identidad) y
gobierna `vh`/`vb`/`vmin`/`vmax`, los `%` de alto desde la raíz y de cajas `fixed`, las media queries de alto y
el `innerHeight` durante la carga. Es parte de la clave de `sheet_cache`. La ventana usa el alto del área de
página (`gui_viewport_h`); el headless conserva 1080. Abierto: redimensionar no re-evalúa `vh` hasta recargar
(igual que `vw`); el alto del viewport de un iframe.

## Tanda 126

- `vertical-align` de texto (longitud, %, `middle`, `top`, `bottom`, `sub`, `super`) se resuelve por línea
  (`gui/bui_valign.c`); `position:relative` mueve también una caja inline y un ítem.
- `line-height: normal` es un valor (`CSS_LINE_NORMAL`) y detiene la herencia.
- Un campo nativo mide por `size`/`cols`/`rows` (`ctl_cols`/`ctl_rows`).
- Padding en % resuelve contra el ancho del bloque contenedor también en ítems y átomos; un margen negativo
  es real (`bx_place`).
- `::before`/`::after` con caja propia es una caja inline como la de un `<span>`.
- `holds_floats` cruza el IPC (`TAB_WIRE_BOX_F_N` 281). `spec/float.md` §9.

### Celda suelta con estructura (tanda 139, 2026-12-20)

**Dado** un `display: table-cell` sin tabla alrededor (CSS 2.1 §17.2.1 lo envuelve en una tabla anónima)
con texto y un enlace, **cuando** se construye la vista, **entonces** su contenido se recorre una sola vez
como contenido normal: una celda rica (`cell_is_walked`) nunca se recolecta además en un run.
Antes se emitía dos veces (banner de cookies de GitHub). Test: `test_build_lone_rich_table_cell_once`.

## Tanda 140 — texto generado: una sola copia, con su propia fuente (2026-12-21)

Medido en la barra de slashdot.org en la ventana real contra Firefox.

- **Dado** un `::before`/`::after` con texto, **cuando** se construye la vista, **entonces** su
  texto es UN run con el estilo del pseudo: color, peso, itálica **y `font-family`**
  (familia, `@font-face` y lista juntas, `pseudo_text_ext`). Antes la familia era la del
  anfitrión, así que una fuente de iconos declarada en el pseudo
  (`[class^="icon-"]:before{font-family:sdicon}`) pintaba sus glifos de uso privado con la
  fuente del texto: flecha, lupa e iconos sociales vacíos.
- **Ninguna caja guarda el texto generado** (`pseudo_text_to_run`, también en
  `pseudo_box_reg`), y el pintor de cajas ya no lo dibuja (pintor R8 retirado): pintaba cada
  `content` por segunda vez, arriba a la izquierda de la caja, con la fuente y el color del
  tema (los botones del anuncio de slashdot y la flecha del menú).
- **Un `::after` emitido al entrar en su elemento no se vuelve a emitir al salir**
  (`after_emitted`): si el primer hijo del elemento era un blanco (`<li>\n<ul>`), ese blanco
  lo dejaba pendiente otra vez. Con dos runs, el sub-layout del separador absoluto abarcaba
  todo el ítem y pintaba «Firehose» una segunda vez a su lado.
- **Un `inline-block` con `width`/`height`/`min-width` en px es una caja** aunque no tenga
  decoración: es un átomo de su línea (CSS 2.1 §10.3.9). Sin caja, su ancho viajaba en el run
  como ancho de línea y `Fire <b style="display:inline-block;width:1em">&gt;</b> end` salía
  en tres líneas.

## Tanda 142 — el espacio entre dos elementos `nowrap` (2026-12-22)

Un espacio colapsable que sigue a otro mide cero pero conserva su oportunidad de salto (CSS Text 3
§4.1.1). En `<li>a</li> <li>b</li>` con `li{white-space:nowrap}` y `li::after{content:" · "}` (los
navbox de Wikipedia) el espacio de la `<ul>` colapsa contra el del generado y aun así ahí se parte.

- `rc_state.prev_ws_wraps`: el espacio que termina el run anterior viene de texto que sí se parte.
- `rc_state.break_frag`: primer fragmento tras la última oportunidad; una palabra `nowrap` que no
  cabe baja con todo lo que hay desde ahí (hasta `RC_GLUE_TAIL_MAX` fragmentos). Sin oportunidad en
  la línea, desborda.

Un pseudo absoluto al principio de un segmento no aporta ancho a su ítem flex
(`item_segments_basis`).

## Tanda 143 — celdas sueltas y campo de color (2026-12-22)

- Un `display:table-cell` sin tabla alrededor se recorre como contenido de su ítem flex/grid.
- Una celda CSS dentro de un `<td>` no pertenece a la tabla de fuera (`nearest_table` se detiene en
  la celda que la contiene), y cuenta como contenido estructurado de ese `<td>`.
- `<input type=color>` es `PV_IN_COLOR`: una muestra del color de su valor, 64×32 de borde a borde.
  **Abierto:** al pulsarlo no se abre ningún selector de color.
- Una caja fuera de flujo cuyo bloque contenedor quedó más allá del recorte de un ancestro
  (`rc_layout.cut_off`) no se pinta.

## Tanda 145 — ítems generados, `<legend>`, márgenes de la hoja UA y viñetas (2026-12-22)

- **Dado** un host flex/grid, su `::before`/`::after` es un ítem propio (Flexbox §4), blockificado, aunque esté
  vacío: `space-between` cuenta el hueco de un `::after{content:""}` como en Firefox. En un host de bloque un
  clearfix vacío sigue sin generar nada. Límite: una caja generada vacía mide 1 px, no 0.
- `height:0` y `max-height:0` terminan la caja (`pv_box_def.box_max_h_zero`): lo que sigue no baja.
- `<legend>` es el primer bloque de su `<fieldset>`, encogido a su contenido y centrado sobre el borde
  superior, que se interrumpe detrás de él (HTML §15.3.13).
- Márgenes UA (`ua_flow_box`): `ul/ol/menu/dir/dl` 1em arriba y abajo, 0 si están dentro de otra lista;
  `padding-left` 40 px salvo `dl`; `blockquote`/`figure` 1em 40px; `dd` 40 px a la izquierda.
- La viñeta cuelga fuera de la línea: `pv_run.marker_len` bytes del principio del texto, con `marker_rgb`;
  `b[74]`, `b[75]` en el códec, validados por el padre. • / ◦ / ▪ según la profundidad.
- Un `inline-flex` que solo tiene texto, fuera de un contenedor flex/grid, es un `inline-block` centrado en
  vertical si `align-items:center` (`flatten_text_flex`).
- `width: calc(100% - Npx)` de un flotante conserva las dos mitades (`float_width_px`).
- Un botón de nivel bloque con `width:auto` mide su contenido (HTML §15.5.3), salvo que lo estire un contenedor.
- Un `<p>` que empieza por un elemento lleva sus márgenes UA en su propia caja: antes iban dentro del primer átomo.

## `color-scheme` (tanda 145b)

- Dado `html{color-scheme:dark}` sin colores de autor, cuando se construye la vista, entonces el lienzo es
  `#1c1b22`, el texto `#fbfbfe` y un enlace `#00ddff`.
- Dado un `<button>`/`<input>` sin color bajo `color-scheme:dark`, entonces su texto es `#fbfbfe` (no negro), su
  cara `#2b2a33`, y `pv_run.ctl_dark` cruza el códec (bit 3 de `b[59]`) para las casillas, que pinta la ventana.
- Dado un subárbol `color-scheme:light` dentro, entonces sus controles vuelven a la cara clara.
- Dado `light dark`, entonces decide `prefers_dark`. Un color declarado por el autor gana siempre.

## Tanda 145c

- `<wbr>` antepone U+200B al texto siguiente (`after_wbr`). `pv_run.img_strut` cruza el códec en el bit 3 de `b[60]`.
- `border-collapse` se resuelve antes de registrar cajas (`pv_collapse_pass`, `spec/border_collapse.md`).

### Leyendas de tabla, `vertical-align` de cajas y anchos

- `<caption>` es una caja `table-caption` centrada y FUERA del marco de su tabla (CSS 2.1 §17.4):
  `pv_box_def.legend` vale `PV_CAPTION_TOP` o `PV_CAPTION_BOTTOM` según el `caption-side` heredado, y
  `gui/bui_caption.c` la aparta del borde; el alto declarado de la tabla no la incluye.
- `pv_box_def.valign` (palabra clave o `PV_VALIGN_LEN(px)`) es la alineación de la CAJA en su línea. La del
  texto de dentro es otra: leerla de ahí movía cada icono. Un `middle` en una línea sin texto propio usa la
  media altura de la x de la fuente inicial.
- El `width` de una celda crea caja aunque la celda no tenga relleno ni borde: es lo que mide su columna.
- Un `<svg>` con ancho en px desborda una columna más estrecha; solo `max-width` lo encoge.

## Código sin CSS de autor (tanda 146)

`<pre>` (y `listing`/`xmp`/`plaintext`) es monoespaciado por la hoja UA aunque el autor declare su
`white-space`: antes las dos cosas iban unidas y `<pre style="white-space:pre-wrap">` salía en serif.
Con `caps.css` apagado, `rd_build` conserva `white-space` (salvo `nowrap`, que va con el recorte del
autor) y la familia genérica monoespaciada: son estructura, y sin ellas todo código de un sitio
fuera de `allow.conf` perdía su sangría.

### Controles sin CSS de autor

La caja de un control (campo, lista, botón) es de la hoja del navegador, no del autor: con `caps.css`
apagado `rd_build` crea una por control con `pv_ua_control_def`, que no lee ningún valor de la página,
y `block_id`/`own_box_id`/`cont_box_id`/`float_box` pasan a apuntar a esa tabla o a ninguna caja.
- **DADO** `Nombre <input> <button>Ir</button>` en un sitio fuera de `allow.conf` **ENTONCES** es una
  sola línea con sus caras nativas (antes cada control abría un renglón y el botón era texto suelto).
- El relleno, color o caja envolvente del autor no aparece. `size`/`cols`/`rows` sí: son marcado.
- La caja del fundador de un flotante que contiene controles se conserva, desnuda: el flotante se
  maqueta dentro de ella y mide la suma de los controles de su línea.
- Una lista, `blockquote`, `figure` o `dd` conserva la sangría y los márgenes que le da la hoja del navegador
  (`pv_box_def.ua_flow`, `pv_ua_flow_def`): sin ella las viñetas caían fuera de la página. Si el autor declaró
  esa sangría (`ul{padding:0}`), no hay caja: el valor suyo no se lee, tampoco se inventa el del navegador.
- El margen del cuerpo es siempre el del navegador (8 px) y el fondo de la página, el del tema.

## Tandas 151–153: controles y color

- `ctl_lock`: 1 = `readonly`, 2 = `disabled` (propio o de un `<fieldset disabled>` que lo contiene; tampoco
  recibe el foco). Cruza el IPC, y la ventana no deja editar ese campo.
- Un control con `display:block` del autor abre su línea y conserva su caja nativa.
- `currentColor` en fondo o borde es el `color` computado del elemento, heredado incluido.

## Tanda 157

- Un inline **absoluto o fijo** es un bloque (CSS 2.1 §9.7): los márgenes verticales de su texto son los suyos,
  no los del bloque del que sale (una etiqueta flotante medía 48 px en lugar de 17).
- Una celda de tabla sin decorar que solo contiene una caja tiene caja propia: es ella la que se estira con la
  fila y centra su contenido.

## Tanda 158

- **Celda rica.** Toda celda con al menos un elemento dentro se recorre como ítem; solo la de texto puro se recolecta.
- **Fondo de fila.** El `background` de un `<tr>`/`<tbody>` se pinta en cada celda que lo deja ver (CSS 2.1 §17.5.1).
  `css_style.bg_over_row` separa lo que se pinta de lo que la celda declara: `getComputedStyle` da `own_bg`.
- `<th>` centra su contenido salvo que el autor (o `align`) diga otra cosa. `table{display:block}` es un bloque que
  contiene una tabla anónima, no una rejilla.
- **Strut.** Cada línea mide al menos el renglón del bloque que la abre (CSS 2.1 §10.8.1). Si la fuente del run es menor
  que la del bloque, el run lleva `strut_fs`/`strut_lh`/`strut_family`/`strut_face` (`src/pv_strut.c`; cruza el IPC). **Dado**
  `<p><code>x</code></p>` con `code` más pequeño, **entonces** la línea mide lo mismo que las demás del párrafo.
- **`clear` de un elemento vacío.** `<div style="clear:both"></div>` no imprime nada: el run siguiente lleva sus lados en
  `clear_before`, y los flotantes de esos lados acaban por encima de él.
- **Enlaces que no dicen de dónde vienen** (tanda 169). `pv_links.quiet` marca los `href` con `rel=noreferrer` o
  `referrerpolicy=no-referrer`; cruza el IPC junto a `blank` (`spec/req_meta.md`).
- **Enlaces a ventana nueva.** `pv_links.blank` marca los `href` cuyo `target` es `_blank` o un nombre sin frame; el clic
  abre una pestaña (`rd_link_blank`).

## Tanda 160

- **Strut de un reemplazado.** En modo estándar, un `<img>`/`<svg>` en línea comparte su línea con el strut de su bloque
  (`img_strut`): bajo la imagen queda el descendente de la fuente.
- **`PV_BR_FLOAT`.** Un `<br>` justo después de un flotante es una línea vacía de su bloque, no un final de línea.
- **`min-height` en %** de una caja absoluta viaja en `box_min_h_pct` (por mil) hasta la maquetación, que es la que conoce
  el alto de su bloque contenedor.
- `object-fit` y `object-position` valen igual para `<img>`, `<video>` y su `poster` (`place_object`).

## Tanda 160

- `background-color: currentColor` en `::before`/`::after` es el color del propio pseudo-elemento (iconos con `mask`):
  `cached_pseudo_style`. `examples/pseudo-mask-icons.html`.
- `pv_box_def.bg2_geo`: geometría de la segunda capa de fondo (`spec/css_bg_layers.md`).
- **Replaced elements** (`img`, `svg`, …; not `<button>`): `display: flex|grid` says only their outer side, they open no
  container (Display 3 §2.4); `getComputedStyle` still answers what was written (`css_style.replaced_items`). `<svg width="1.33em">`
  is a CSS length (`parse_svg_dim`, SVG 2 §8.2). `pv_run.img_strut` = `PV_STRUT_BLOCK` marks a block-level one: its vertical
  margins collapse with its neighbours' and its parent's (`emit_replaced_row`). Seen in `examples/replaced-display-margins.html`.
