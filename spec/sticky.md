# `position: sticky` (`gui/bui_sticky.c`, `isc_stick`)

Una caja pegajosa ocupa su sitio del flujo. Al desplazarse su *scrollport* se detiene a la distancia que
dicen sus `inset`, sin salir de su bloque contenedor (CSS Positioned 3 §3.4). Los `inset` son límites, no un
desplazamiento: en reposo no la mueven.

## 1. `isc_stick` (pura, `include/inner_scroll.h`)

- **Dado** una caja a la vista, **entonces** 0.
- **Dado** `top: 10px` y una caja que quedaría por encima, **entonces** baja hasta 10 px bajo el borde del
  scrollport, y a lo sumo hasta el final de su bloque contenedor.
- **Dado** `bottom: 0` y una caja que queda por debajo, **entonces** sube, a lo sumo hasta el principio de él.
- Con los dos gana `top`. Sin ninguno, o con una entrada no finita, 0. El resultado es siempre finito.

## 2. `sticky_apply` (por cuadro, en sitio y por diferencia)

- Mueve la caja y TODO lo que contiene (filas, cajas, sub-maquetaciones fuera de flujo); `rc_box.stick` guarda
  lo ya aplicado, así que el layout retenido no se rehace ni hay que deshacer nada al acabar el cuadro.
- Una pegajosa dentro de otra parte de donde la dejó la de fuera.
- El hit-test lee la misma geometría: un enlace de una cabecera pegada recibe clic donde se ve.
- Scrollport: el contenedor de desplazamiento más cercano (`inner_scroll`), si no la ventana. El `overflow` de la
  caja más externa es el de la ventana. Una caja que recorta y no se desplaza, o un panel fijo, no la mueven.
- Pinta en la capa posicionada aunque no haya absolutos (`bt_defer_roots`): lo que viene después pasa por debajo.
- El alto del documento se calcula en reposo.

## 3. Fuera de alcance

`left`/`right` (no hay desplazamiento horizontal); los márgenes de la caja no se restan del límite.

## 4. Pruebas

`test_inner_scroll` (`test_sticky`), `test_box_tree` (`test_positioning_sticky_rests_in_the_flow`,
`test_defer_sticky_alone`), `test_flow_details`, `fuzz-isc`. Ventana real: `examples/sticky.html`, con
`FREEDOM_LAYOUT_CACHE_CHECK=1` (el layout retenido y movido = uno recién hecho).
