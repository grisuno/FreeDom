# Pantalla completa (tanda 160)

Módulos: `src/shims/fullscreen.js` (página), `gui/bui_fullscreen.c` (ventana), `chl_hide` (`chrome_layout`),
`ph_top_layer`/`:fullscreen` (cascada). Estándar: Fullscreen API.

## Tres modos

| Modo | Entra | Sale | Chrome |
| :-- | :-- | :-- | :-- |
| Usuario | `F11` | `F11` | oculto; vuelve con el puntero en el borde superior, `Ctrl+L` o un panel abierto |
| Vídeo de la ventana | `Alt+Enter` con el vídeo propio activo | `Alt+Enter`, `Esc` | oculto; el vídeo llena la ventana |
| Página | `requestFullscreen()` | `Esc`, `F11`, `exitFullscreen()`, otro documento, otra pestaña | oculto siempre |

## Garantías

- **Decide el padre.** El worker solo registra `TAB_WS_FULLSCREEN` (`"1"` entrar, `"0"` salir). Entrar exige página
  allow∩js, ventana en primer plano y un gesto de hace menos de `UI_ACTIVATION_MS`; si no, la promesa se rechaza con el
  `TypeError` de Firefox y se dispara `fullscreenerror`.
- **Anti-phishing.** Al entrar, la ventana escribe qué host ocupa la pantalla y cómo salir. `Esc` nunca llega a la
  página mientras su pantalla completa dura, así que no puede impedir la salida.
- **Una página no retiene la pantalla.** Si el documento cambia, la pestaña se aparca o el compositor la saca, la
  ventana lo observa (uid + generación del documento) y sale; la página recibe `TAB_WSE_FULLSCREEN` `"0"`.
- Si el usuario ya estaba en `F11`, salir de la de la página lo devuelve a `F11`.

## La página

Pila de elementos (§4): el de arriba es `document.fullscreenElement` (reapuntado al host si vive en una sombra). Cada
uno lleva la marca `data-fzt="f"`, con la que la cascada contesta `:fullscreen` y aplica la hoja UA (`position:fixed`,
0 por los cuatro lados, 100 % × 100 %, sin márgenes, sin topes, sin `transform`, telón negro) por encima del autor. La
raíz solo queda marcada. Un `<dialog>`, un popover abierto o un elemento desconectado se rechazan; quitar del árbol el
elemento de arriba sale. `fullscreenchange` se dispara en el elemento, burbujea.

## Fuera de alcance

Pantalla completa desde dentro de un `<iframe>`: su worker no puede agrandar la caja de su padre, así que
`fullscreenEnabled` es `false` ahí. `navigationUI` y `keyboardLock` se ignoran.
