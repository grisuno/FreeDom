# js_geom — geometría real de layout para el JS de un host de confianza

> Estado: SDD (2026-09-30). Módulo puro `js_geom` (`jg_`), sin I/O, sin estado global.
> Consumidores: `gui/browser_ui.c` (produce), `src/tab.c` (transporta, `OP_GEOM`),
> `src/js_dom.c` (expone a JS). Hito B3 del plan "Firefox para allow∩js".

## 1. Propósito

Hasta ahora `getBoundingClientRect`, `offset*`, `client*` y `scroll*` devolvían **cero** en
toda página: el worker que ejecuta el JS no maqueta (lo hace el padre, que es quien pinta), y
cero era además la respuesta anti-fingerprinting (la geometría revela métricas de fuente y
tamaño de ventana). Un menú desplegable, un carrusel, un scroll infinito, un tooltip o un
editor miden elementos; con ceros, fallan o se dibujan en (0,0).

La geometría es **información de identidad**, así que se entrega **solo a un host
allow∩js** (decisión del dueño 2026-09-30: el usuario acepta la exposición). Todo otro host
sigue viendo ceros: la tabla nunca se le envía.

## 2. Modelo

- El padre, tras cada layout de `paint_structured`, recorre el layout **final** y registra,
  por elemento, el rectángulo en **coordenadas de documento** (px CSS, origen = esquina
  superior izquierda del documento): cada fragmento de texto (su `node_id`) y cada caja
  pintada (su `pv_box_def.node_id`, campo nuevo que cruza el códec IPC).
- `jg_finish` ordena por nodo y **une** los rects de un mismo nodo (caja envolvente).
- En el worker, `jg_aggregate` propaga cada rect a **todos sus ancestros** (vía `dom_parent`),
  porque la caja de un elemento contiene a la de sus descendientes aunque él no genere
  ninguna caja propia (un `<div>` sin decoración). Acotado a `JG_MAX_DEPTH` 4096 niveles.
- La cabecera lleva `scroll_x/scroll_y`, `view_w/view_h` (viewport real) y `doc_w/doc_h`
  (tamaño del documento).

**Temporalidad:** la geometría existe desde el primer pintado; un script de carga que mide antes la pide
(§11). Después de la carga no hay layout síncrono forzado (§7).

**Headless (`--js=on`, confianza del operador):** como un navegador maqueta antes de que
disparen los timers, el export headless maqueta **una vez tras la carga y antes de bombear
los timers** (`ui_page_geometry`, mismo layout que `ui_render_png`: ancho `FC_PNG_PAGE_W`,
viewport `FC_HEADLESS_VIEW_H` 1080, el mismo al que se normaliza `vh`, scroll 0) y entrega la tabla. Un `setTimeout` que mide un
`<div style="width:300px;height:80px">` obtiene 300×80, igual que Firefox.
`tab_set_geometry` no envía nada si la carga no tuvo `net` (sin `--js=on`).

## 3. API (C)

```c
#define JG_MAX_RECTS  65536   /* rects por tabla (cota anti-DoS de memoria/IPC) */
#define JG_MAX_DEPTH   4096   /* ancestros recorridos por rect en jg_aggregate */
#define JG_COORD_MAX  (1<<24) /* |coordenada| y tamaño máximos en px */
#define JG_HEADER_N       6   /* scroll_x, scroll_y, view_w, view_h, doc_w, doc_h */

typedef struct jg_rect  { dom_node_id node; int32_t x, y, w, h, flags;
                          int32_t scroll_top, scroll_max; } jg_rect;   /* JG_RECT_N = 10 en el cable */
typedef struct jg_table { jg_rect *r; size_t n, cap;
                          int32_t scroll_x, scroll_y, view_w, view_h, doc_w, doc_h; } jg_table;

void  jg_init(jg_table *t);
void  jg_free(jg_table *t);                       /* idempotente */
int   jg_add(jg_table *t, dom_node_id node, double x, double y, double w, double h);
void  jg_scroller(jg_table *t, size_t i, double top, double max);  /* JG_SCROLL, spec/inner_scroll.md */
int   jg_finish(jg_table *t);                     /* ordena + une por nodo */
const jg_rect *jg_find(const jg_table *t, dom_node_id node);   /* requiere finish */
int   jg_aggregate(jg_table *t, dom_node_id (*parent)(void *, dom_node_id), void *ctx);
size_t jg_wire_len(const jg_table *t);            /* int32 en el cable */
int   jg_encode(const jg_table *t, int32_t *out, size_t cap);
int   jg_decode(const int32_t *in, size_t n, jg_table *out);
uint64_t jg_hash(const jg_table *t);              /* detección de cambios (FNV-1a) */
```

Todas devuelven 0 en éxito y -1 en error. `jg_add` descarta en silencio (devuelve 0) un
`node == DOM_NODE_NONE` o una coordenada no finita, y **recorta** a `±JG_COORD_MAX`; un
ancho/alto negativo se vuelve 0. Pasado `JG_MAX_RECTS` devuelve -1 (la tabla queda válida
con lo que tenía).

## 4. Tabla de errores

| Condición | Resultado |
| :-- | :-- |
| `t == NULL` / `out == NULL` | -1 |
| nodo `DOM_NODE_NONE`, coordenada NaN/Inf | ignorado, 0 |
| tabla llena (`JG_MAX_RECTS`) | -1, contenido previo intacto |
| `jg_decode` con `n < JG_HEADER_N+1`, cuenta que no cierra con `n`, cuenta > `JG_MAX_RECTS`, o valores fuera de rango | -1, `out` vacío |
| `jg_aggregate` con un ciclo en `parent` | se corta a `JG_MAX_DEPTH`; nunca bucle infinito |

## 5. Contrato de exposición a JS (`js_dom`)

Con tabla instalada (`jd_set_geometry`):
- `el.getBoundingClientRect()` = rect del documento − scroll; `{x,y,left,top,right,bottom,
  width,height}` + `toJSON`. `getClientRects()` = `[ese rect]`.
- `offsetWidth/Height` = la caja de borde **antes** de transformaciones (`lw`/`lh`); `getBoundingClientRect` la da
  transformada. `offsetLeft/Top` según `offsetParent` (CSSOM View §7).
- `clientWidth/Height` = la caja de relleno (sin bordes); 0 en una caja inline.
- `document.documentElement.clientWidth/Height` = viewport; `scrollHeight/Width` y los de
  `body` = tamaño del documento; `scrollTop` = `scroll_y`.
- `window.innerWidth/innerHeight`, `scrollX/scrollY/pageXOffset/pageYOffset` = reales.
- Un elemento que no está en la tabla (oculto, `display:none`) da ceros, como en Firefox.

Sin tabla: todo exactamente como antes (ceros y viewport normalizado 1920×1080).

## 6. Garantías de seguridad

- **Gate doble:** el padre solo envía `OP_GEOM` si el host es allow∩js, y el worker solo lo
  acepta si su última carga tuvo `net` concedido (el mismo bit de confianza). Fallar cerrado.
- El decodificador valida cabecera, cuenta y rangos antes de tocar memoria; la cuenta está
  acotada por `JG_MAX_RECTS` y la longitud del cable por `TAB_MAX_INPUT`.
- `jg_aggregate` no confía en que `parent` sea acíclico.
- Sin nuevas capacidades de red ni de escritura: solo lectura de números.

## 7. Fuera de alcance

- Layout síncrono forzado **después de la carga** (leer `offsetHeight` tras mutar el DOM devuelve el valor
  del último pintado, no el nuevo). Durante la carga, §11.
- La barra de scroll de una caja interior en `client*` (la de la ventana flota sobre la página y no le quita ancho).

## 8. Dado-Cuando-Entonces

- Dado un host allow∩js con un `<div id=a>` de 200×50 en y=100 **cuando** un listener de
  click llama `a.getBoundingClientRect()` con scroll 40 **entonces** obtiene
  `{top:60,height:50,width:200}`.
- Dado un host **no** confiable **cuando** la misma página mide **entonces** obtiene ceros.
- Dado un `<div>` sin caja propia que envuelve dos párrafos **entonces** su rect es la unión
  de ambos.
- Dado un buffer de cable truncado o con cuenta gigante **entonces** `jg_decode` falla
  cerrado.

## 9. Bloques sin caja

El pintor solo registra caja para lo que pinta o mueve algo; un bloque sin decorar llegaba a la tabla como la unión de su texto (9 px donde CSS 2.1 §10.3.3 da el ancho de su contenedor). `src/tab_child_box.c` (`child_rect`) lo resuelve **cuando un script pregunta**, subiendo hasta el ancestro con caja:

- un bloque en flujo mide el ancho de contenido de su contenedor menos sus márgenes, con los bordes de la hoja UA (`ul`/`ol`/`dd`/`blockquote`/`figure`/`body`);
- un bloque vacío está bajo su hermano anterior, con alto 0;
- una tabla incluye el espaciado que rodea sus celdas;
- la raíz mide el documento. Solo `<html>` (o `<body>` en *quirks*) responde con las medidas del viewport.

Un hijo en flujo de un contenedor flex/grid tiene **siempre** caja (`css_style.item_box`): su hueco es su caja, tenga o no decoración.

- **Dado** `<div style="display:flex"><div id=f style="flex:1">x</div></div>` en 1000 px **cuando** se lee `f.offsetWidth` **entonces** es el hueco entero, no el ancho de la «x».

Un contenedor flex/grid contiene los márgenes de sus ítems (Flexbox §4.2: no colapsan a través de él): su caja
se extiende hasta el borde de margen de cada uno (`hold_item_margins`).

## 10. Cajas transformadas (tanda 160)

- Un registro con `JG_MOVED` lleva además la caja sin transformar (`fx,fy,fw,fh`) y la matriz inversa `q[6]`:
  `getBoundingClientRect` lee la envolvente; `jg_local` devuelve el punto en el espacio de la caja para el
  hit-test. Los registros sin mover no crecen: la tabla es de longitud variable y el lector acota cada uno.
- Un ancestro sin caja crece con el rectángulo **en flujo** de su hijo, nunca con el transformado: una
  transformación no cambia la maquetación (CSS Transforms 1 §3).

## 11. Medir durante la carga (`TAG_LAYOUT`)

Una animación, un carrusel o un menú se dimensionan en su script de arranque: con ceros quedaban mal para siempre
(anime.js calculaba un recorrido de 0 px y dejaba su velo negro sobre la página).

- Solo en una carga con `net` (allow∩js). El primer `rect` que pide un script de carga deriva la vista actual, la manda
  al padre y espera la tabla. El hilo de carga la construye y la **ventana** la maqueta (las cachés de fuentes son
  suyas); la espera se abandona si la navegación se cancela o a los `FC_LAYOUT_WAIT_MS`.
- Se vuelve a pedir solo si el árbol cambió y pasaron `FC_LAYOUT_SPACING` veces lo que costó la anterior: un bucle
  que escribe y mide no puede gastar más de una fracción de la carga. Entre medias lee la última tabla.
- Sin quien maquete (`tab_set_layout` sin llamar) todo sigue como antes: ceros. El padre comprueba el permiso de red
  y valida la vista como cualquier otra; el worker valida la tabla (`jg_decode`).
- Las imágenes aún no cargadas miden lo que su marcado declara.

- **Dado** un `<nav style="width:160px">` y un script de carga **cuando** lee `offsetWidth` **entonces** obtiene 160.
- **Dado** que el script lo ensancha a 300 px y vuelve a medir pasado el intervalo **entonces** obtiene 300.
- **Dado** un host sin confianza **entonces** obtiene 0 y no se envía ninguna vista.
