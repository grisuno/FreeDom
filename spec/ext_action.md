# `ext_action` (`xc_`): el botón de una extensión en la barra

Lo que `action` / `browserAction` / `pageAction` dicen del botón: icono, texto y colores de la
insignia, título, popup y si está habilitado. Puro (sin E/S ni estado global); el llamador serializa.
Hasta la tanda 156 toda la API contestaba «hecho» sin hacer nada y el botón era una letra.

## 1. Modelo

Cada dato tiene tres niveles, el primero que lo declara gana: el de la **pestaña** (`tabId`), el
**global** (llamada sin `tabId`) y el del **manifest** (`default_icon`, `default_title`,
`default_popup`; sin `default_icon`, `icons`). `null` borra el nivel que nombra la llamada. Los datos de
una pestaña terminan cuando recibe otro documento o se cierra (`xc_tab_reset`), como en Firefox y Chrome;
lo que la extensión puso **durante** esa carga (`xc_tab_load`) es ya del documento nuevo y queda: uBlock
Origin cuenta mientras la página llega, y la ventana conoce el documento al final de la carga.

| Método | Argumento | Efecto |
| :-- | :-- | :-- |
| `setTitle` / `getTitle` | `{title, tabId}` / `{tabId}` | texto del botón; `""` = nombre de la extensión |
| `setPopup` / `getPopup` | `{popup, tabId}` | ruta del paquete (o su URL `moz-extension:`), con consulta; `""` = sin popup |
| `setBadgeText` / `getBadgeText` | `{text, tabId}` | insignia; `""` = ninguna |
| `setBadgeBackgroundColor`, `setBadgeTextColor` y sus `get` | `{color, tabId}` | texto CSS o `[r,g,b,a]`; se leen como `[r,g,b,a]` |
| `setIcon` | (rutas relativas al documento que llama, como Firefox) `{path, tabId}` o `{rgba:{w,h,data}, tabId}` | `path` es una ruta o `{tamaño: ruta}`; `rgba` lo arma el shim desde `imageData` |
| `enable` / `disable` / `isEnabled` (y `show` / `hide`) | `tabId` o nada | un botón inhabilitado no responde al clic |

Sin color de texto declarado se usa blanco o negro, el que más contraste con el fondo (Firefox).
Fondo por defecto `[217,0,0,255]` (Firefox).

## 2. Seguridad

- El icono de `path` es una ruta que pasa `wx_path_ok`: se lee **solo del paquete** y se decodifica en
  un worker confinado, nunca en el padre. `rgba` son píxeles crudos: sin decodificador, con tamaño exacto
  y lado ≤ `XC_ICON_MAX`.
- `setPopup` no puede nombrar otra extensión ni la red: queda la ruta y la abre `ext_panel`, que solo
  sirve el paquete propio.
- Título e insignia son texto de la extensión: controles en blanco, tamaño acotado (`XC_TITLE_MAX`,
  `XC_BADGE_MAX`) sin partir un carácter UTF-8. La insignia vive dentro del botón: no puede tapar
  la identidad del sitio.
- Una llamada mal formada se rechaza entera y no cambia nada. Datos por pestaña: ≤ `XC_MAX_TABS`.
- `tabId` de una pestaña que no existe se rechaza (`ext_api`).

## 3. Dado-Cuando-Entonces

| Dado | Cuando | Entonces |
| :-- | :-- | :-- |
| manifest con `default_icon {19,38}` | se consulta | ruta del 38 (la menor ≥ `XC_ICON_PX`) |
| `setBadgeText({text:"5",tabId:3})` | se mira la pestaña 3 / la 4 | `5` / sin insignia |
| además `setBadgeText({text:"9"})` | se mira la 3 / la 4 | `5` / `9` |
| la pestaña 3 recibe otro documento | se mira | `9` |
| `setPopup({popup:""})` con `default_popup` | clic | `action.onClicked`, no el popup |
| `disable(3)` | clic en la pestaña 3 | nada |
| `setIcon({path:"../x"})` | — | rechazada, icono intacto |

## 4. En la ventana

El icono se dibuja a `XC_ICON_CSS` px centrado en su botón; sin icono todavía (o si no decodifica), la
letra de antes. La insignia va abajo a la derecha. Al pasar el puntero, el título sale en la franja de
estado. Los iconos los decodifica un `il_loader` propio de la ventana.

## 5. Fuera de alcance

`theme_icons`, `openPopup`, `windowId`, arrastrar o esconder botones.
