# page_menu (`pm_`) — el menú del botón derecho

Módulo puro (`include/page_menu.h`, `src/page_menu.c`): qué filas salen según lo que hay bajo el
puntero, dónde se pinta cada una y qué fila toca el puntero o el teclado. La ventana
(`gui/bui_pagemenu.c`) lo pinta y ejecuta. Pintor, puntero y teclado leen la misma geometría.

## Filas (`pm_build`)

| Bajo el puntero | Filas |
| :-- | :-- |
| enlace | Open Link in New Tab, Save Link As…, Copy Link |
| imagen | Open Image in New Tab (https), Save Image As…, Copy Image (si está decodificada), Copy Image Link |
| `<canvas>` | Save Image As…, Copy Image |
| selección | Copy, Search *buscador* for “…” |
| campo de texto o barra de direcciones | Cut (si se puede), Copy, Paste, Select All (barra) |
| nada de lo anterior | Back, Forward, Reload, Bookmark Page, Save Page As…, Save Page as PDF, Select All |
| botón de una extensión | los elementos `action` de esa extensión y Manage Extensions |

Los grupos presentes se suman, separados por una línea. Después van las filas de las extensiones
(`spec/ext_menu.md`) y, en la página, Inspect Element (`Ctrl+Shift+C`; Developer Console si no hay elemento bajo el puntero). Una extensión con más de un elemento de
primer nivel lleva una cabecera con su nombre y los suyos con sangría (no hay submenús). Guardar
un enlace pide una dirección https: un `mailto:` solo se copia. Copiar una imagen, o guardar una que no
tiene dirección https (`data:`, local, lienzo), usa los píxeles que ya decodificó el worker confinado,
vueltos a codificar en PNG (≤ `FC_IMAGE_PNG_MAX`): el lado confiable no decodifica nada y los metadatos
del archivo (EXIF, posición de la cámara) no viajan. El portapapeles ofrece `image/png`; un hilo escribe
en la tubería del programa que pega, así que uno que no lee no detiene la ventana.
Si no caben todas las filas, las que faltan son las últimas de las extensiones.

## Geometría y teclado

`pm_place`: la esquina en el puntero; si no cabe, el menú crece hacia el otro lado y queda dentro de
los límites. `pm_row_at`: la fila bajo un punto, `-1` fuera, en una línea o en una cabecera.
`pm_step`: siguiente fila elegible en una dirección, con vuelta.

## La página primero

El botón derecho manda `pointerdown`,`mousedown` (`button` 2) y luego `contextmenu` al elemento, y al
soltarlo `pointerup`,`mouseup`,`auxclick`. El menú es la acción por defecto de `contextmenu`: con
`preventDefault()` no sale. `Shift` + botón derecho lo abre sin preguntar a la página, como en
Firefox; una página que no responde en `FC_KEY_RESPONSE_MS` tampoco puede impedirlo.

Guardar un enlace o una imagen es una petición aparte con la política completa de `prepare_fetch`,
con la página como iniciador (`net_guard`: no alcanza la red privada), y no toca la carga en curso.

## Dado-Cuando-Entonces

- **Dado** una imagen dentro de un enlace **cuando** pulso el botón derecho **entonces** salen los dos
  grupos, el del enlace primero.
- **Dado** una página sin historial **entonces** Back está inhabilitado y el teclado lo salta.
- **Dado** el puntero junto al borde inferior derecho **entonces** el menú entero queda en la ventana.
- **Dado** `oncontextmenu` que cancela **entonces** no sale nada; con `Shift`, sí.

Fuera de alcance: submenús, el menú de las pestañas, los elementos dentro de un iframe.
