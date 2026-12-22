# data_refs: `url(data:image/...)` largas en CSS

**Problema.** El parser de CSS guarda cada `url()` en un búfer fijo (`CSS_URL_MAX`, 1024 bytes) y descarta la que no
entra: un icono SVG de 3 KB como máscara (crates.io) quedaba en un cuadrado macizo.

**Contrato.** Antes de parsear, `dr_lift` cambia en el TEXTO cada `url()` cuyo contenido empieza por `data:image/` y
mide al menos `DR_MIN_LEN` bytes por `url("freedom-data:<32 hex>-<largo>")`, y guarda el contenido (sin escapes CSS) en
una tabla. El parser, las variables y la cascada solo ven la referencia, que es función del contenido: el mismo texto da
siempre la misma, así que la caché de hojas sigue siendo exacta.

- **Dado** un `url()` corto, no `data:image/`, sin cerrar, dentro de un comentario o de una cadena, **entonces** queda
  byte a byte igual.
- **Dado** el mismo contenido dos veces, **entonces** hay una sola entrada.
- **Dado** que la tabla está llena (`DR_MAX_ENTRIES`, `DR_MAX_BYTES`), **entonces** la `url()` queda como estaba y el
  parser la descarta como siempre.
- La vista lleva SOLO las entradas que alguna caja usa. Cruza el IPC el contenido, nunca la referencia: el padre la
  vuelve a calcular, así que un worker hostil no puede asociar una referencia a otro contenido.
- Una referencia escrita por la página que no está en la tabla no es una imagen (`rd_build` la borra).
- La compuerta de imágenes (`caps.images`) juzga el contenido igual que cualquier `data:`. No abre red.
- Los `style=""` pasan por el mismo camino, con la tabla de la derivación en curso.

`data:font/` no se toca: esa fuente la lee el padre del CSS servido (`spec/webfont.md`).

`dr_expand` deshace la sustitución para lo que lee la página (`getPropertyValue('--x')`): escribe el contenido
con escapes CSS (comillas, `\`, controles y DEL), de modo que volver a pasarlo por `dr_lift` da lo mismo
(oráculo de `fuzz-dr`).
