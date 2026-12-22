# inner_scroll (`isc_`) — contenedores de desplazamiento dentro de la página

Una caja con `overflow: auto|scroll` más baja que su contenido se desplaza sola (CSS Overflow 3 §3.1).

## 1. Módulo puro (`include/inner_scroll.h`)

Tabla de `ISC_MAX` (64) desplazamientos por nodo, con descarte del menos usado, y su aritmética.
Garantía: todo valor devuelto es finito y está en `[0, max]`; una entrada no finita es 0; `NULL` no hace nada.

- **Dado** un contenedor con máximo 400, **cuando** se pide 1e7, **entonces** queda en 400.
- **Dado** un contenedor en su tope, **cuando** la rueda pide seguir, **entonces** `isc_can_move` es 0 y el gesto
  pasa al contenedor exterior y al final a la página.

## 2. Maquetación (`gui/bui_iscroll.c`)

- El contenido entero se maqueta; `rc_box.scroll_max` es lo que sobra. `iscroll_apply` mueve en sitio, por
  diferencia, las filas y cajas que carga el contenedor: girar la rueda no cuesta una maquetación. El caché
  de maquetación re-aplica los desplazamientos en cada acierto.
- Cada fila y caja lleva `view`, la franja visible que dejan sus contenedores: pintor y hit-test leen la misma.
- Lo desplazado no aumenta el alto del documento.
- `iscroll_settle`: un desplazamiento nunca se guarda más allá del final. Lo que hoy no se desplaza vuelve a 0.
  Pedir el final no deja la caja «pegada» al final cuando el contenido crece después, como en Firefox.
- El pulgar es una superposición (no quita ancho al contenido, a diferencia de la barra clásica de Firefox en
  Linux) y aparece en el contenedor bajo el puntero; se puede arrastrar.
- Los desplazamientos son de UN documento y de UNA pestaña.

## 3. De dónde sale un contenedor más bajo que su contenido (`gui/bui_grow.c`)

| Caso | Regla |
| :-- | :-- |
| caja en flujo con `height`/`max-height` | `close_top_box` |
| columna flex con alto definido | Flexbox 9.7 sobre el alto: base, grow, shrink; mínimo automático 0 si recorta (§4.5) o con `min-height` declarado |
| fila flex de una línea con alto definido | la línea mide el contenedor (§9.4 paso 8); los ítems estirados, eso |
| contenedor que es ítem de otro | recursivo: `fit_container` |
| rejilla con alto definido | una fila `fr` no crece por un ítem que cede (`bt_node.gives`, Grid §6.6) |

Una columna flex que fluye como bloque pasa a ser un contenedor real cuando un hijo cede
(`column_item_gives_way`): el flujo de bloque no sabe encoger.

## 4. JavaScript (solo con geometría instalada: allow ∩ js)

- `scrollTop`, `scrollHeight` reales; cada rect de `js_geom` marcado `JG_SCROLL` lleva desplazamiento y máximo.
  El desbordamiento de un contenedor no cuenta en el `scrollHeight` de sus ancestros.
- `el.scrollTop = v`, `scrollTo`, `scrollBy`: se registran en el worker y se leen de vuelta al instante; viajan como
  pares (nodo, y) en el bloque de `scroll_req`, que el padre valida. Pedir el máximo o más significa «el final que
  tenga entonces»: `list.append(x); list.scrollTop = list.scrollHeight` mide una maquetación anterior.
- `scrollIntoView` y las anclas desplazan cada contenedor, de dentro hacia fuera, y después la página.
- `scroll` se dispara en el contenedor y no burbujea.
- `IntersectionObserver`: `root` elemento, y los contenedores intermedios recortan el objetivo (§3.2.8).
- Sin geometría no hay contenedores: `scrollTop` vale 0 y asignarlo no hace nada.

## 5. Fuera de alcance

Desplazamiento horizontal, teclado dentro de un contenedor, `overflow: hidden`
desplazado por script, `scroll-snap`, `overscroll-behavior`.

## 6. Pruebas

`test_inner_scroll`, `test_js_geom` (`test_scroll_container`), `test_scroll_req`, `test_js_dom`
(`test_inner_scroll_container`), `test_freedom` (`test_scrolling_pane_takes_what_is_left`), `fuzz-isc`, `fuzz-geom`.
Ventana real: `examples/inner-scroll.html`, `examples/inner-scroll-js.html`, `examples/app-shell.html`.
