# app_menu (`am_`) — el menú de la aplicación (hamburguesa)

Módulo puro: modelo, geometría y hit-test del menú principal. El pintor
(`gui/bui_menu.c`) y el puntero leen la MISMA geometría (`am_layout`); un hit-test escrito a
mano es un bug (doctrina de `chrome_layout`).

## Por qué

El menú anterior era una lista plana de 19 casillas (tema, imágenes, Tor, «bloquear este
sitio»…) más una caja de User-Agent: ajustes persistentes mezclados con acciones, sin
atajos alineados, sin zoom. En Firefox «la hamburguesa lo es todo»: acciones frecuentes
arriba, una fila de zoom, y **Ajustes** abre una página. Los ajustes persistentes viven
ahora en `about:preferences` (`spec/settings_page.md`).

## Modelo

Filas en orden (separadores incluidos):

| Fila | Acción | Atajo |
| :-- | :-- | :-- |
| New tab | `AM_NEW_TAB` | Ctrl+T |
| Reopen closed tab | `AM_REOPEN_TAB` | Ctrl+Shift+T |
| — | | |
| Bookmark this page / Edit bookmark | `AM_BOOKMARK_PAGE` (marcable) | Ctrl+B |
| Bookmarks and history | `AM_BOOKMARKS` | Ctrl+Shift+O |
| — | | |
| Zoom  [−] 100% [+] | `AM_ZOOM` (fila compuesta) | |
| — | | |
| Find in page… | `AM_FIND` | Ctrl+F |
| Distraction-free view | `AM_READER` (marcable) | Ctrl+D |
| Save page as PDF… | `AM_SAVE_PDF` | Ctrl+P |
| Save page as PNG… | `AM_SAVE_PNG` | Ctrl+Shift+P |
| — | | |
| Site information | `AM_SITE_INFO` | |
| Freebug console | `AM_FREEBUG` (marcable) | F12 |
| — | | |
| Extensions (`about:addons`) | `AM_EXTENSIONS` | |
| Settings | `AM_SETTINGS` | |
| Lock Freedom | `AM_LOCK` | Ctrl+Shift+L |
| Quit | `AM_QUIT` | Ctrl+Q |

La fila de zoom tiene tres partes: `AM_PART_ZOOM_OUT`, `AM_PART_ZOOM_RESET` (la etiqueta del
porcentaje: vuelve a 100 %) y `AM_PART_ZOOM_IN`.

## Contrato

```c
void   am_compute(double right, double top, double max_h, am_layout *out);
int    am_hit(const am_layout *l, double x, double y, am_part *part);  /* fila o -1 */
int    am_step(int row, int dir);        /* teclado: siguiente fila accionable */
const am_item *am_item_at(int row);
```

- `right` es el borde derecho del botón de menú; el panel se alinea a la derecha bajo él.
- Todas las coordenadas salen finitas. Si `max_h` es menor que el alto natural, las filas se
  comprimen hasta un mínimo y nunca salen del panel.
- `am_step` salta los separadores. La fila de zoom sí es destino del teclado: allí `←`/`→`
  alejan/acercan y `Enter` no hace nada.
- Un punto fuera del panel ⇒ `-1` (el llamador cierra el menú); sobre un separador ⇒ su fila
  con `AM_PART_NONE` (el clic no hace nada y el menú sigue abierto).

## Garantías (Dado-Cuando-Entonces)

- **Dado** el panel abierto, **cuando** el puntero pasa por una fila, **entonces** el pintor la
  resalta con la geometría de `am_layout` y el clic dispara exactamente esa fila.
- **Dado** `Up`/`Down`, **entonces** el foco recorre las filas accionables cíclicamente;
  `Enter` activa la fila enfocada; `Escape` cierra.
- **Dado** la fila de zoom, **cuando** se pulsa `+`, **entonces** el zoom sube y el menú queda
  abierto (como Firefox) mostrando el porcentaje nuevo.

## Fuera de alcance

Submenús, personalización del menú, ventana nueva / privada (no hay ventanas múltiples).
