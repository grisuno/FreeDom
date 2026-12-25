# spec: scaled_picture (`gui/bui_scaled.c`) — imágenes ya escaladas, retenidas entre cuadros

## Por qué existe (medido, tanda 160)

La ventana repinta la página en cada cuadro y Cairo reescalaba cada foto cada vez. En jkanime.net, muestreando la
pila de la ventana, 39 de 45 muestras de pintado estaban ahí. `make gstall`: 47–52 paradas y ~3700 ms al usar la
página; con esto, 0.

## Contrato

- **Dado** una imagen pintada dos veces seguidas en el mismo sitio relativo al píxel, con la misma matriz y el mismo
  filtro, **cuando** se pinta en pantalla **entonces** se guarda ya escalada y se copia sin remuestrear.
- La clave son todas las entradas: fracción de píxel del origen, tamaño de la caja, matriz y filtro. Comparación
  exacta; un NaN nunca acierta.
- La copia es de la superficie de la imagen (`cairo_surface_set_user_data`): muere con ella, así que una imagen
  nueva nunca enseña píxeles de otra. Una por imagen y como mucho `FC_SCALED_MAX_PIXELS`.
- Sin copia: PDF y PNG headless, giros y sesgos, la escala 1:1 en píxeles enteros, y lo que cambia en cada cuadro.
- El scroll animado para en píxeles enteros (como Firefox); con fracciones, cada cuadro era otra clave.

## Verificación

`tests/test_scaled_picture.c` (cada acierto contra un pintado directo, ±1 por el redondeo de la composición).
`FREEDOM_SCALED_CHECK=1` recalcula cada acierto en la ventana real y aborta si un byte difiere.
