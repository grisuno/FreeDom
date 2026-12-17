# Páginas de extensión: popup y opciones (`ext_pages`, tanda 138)

Una extensión trae páginas propias: el popup de su acción (`action.default_popup`,
`browser_action.default_popup`, `page_action.default_popup`) y su página de opciones
(`options_ui.page`, `options_page`). Son HTML del paquete, con scripts del paquete y la API
completa de la extensión. Hito (a): se abren en una pestaña. Hito (b), abierto: botón en la barra
que las abre como panel anclado.

## 1. Entradas

- Manifest: `popup` y `options`, rutas relativas validadas con `wx_path_ok` (una ruta inválida
  se descarta y la extensión sigue sin esa página).
- URL `moz-extension://<id>/<ruta>[?q][#f]` o `chrome-extension://<id>/…` (mismo significado):
  `wx_ext_url` (puro) separa id y ruta; id con los caracteres de `sanitized_id`, ruta con
  `wx_path_ok`.

## 2. Carga (padre)

Solo el usuario abre una página de extensión: la barra de direcciones. Una dirección con forma
de página de extensión es un nombre interno: se abre (normalizada a `moz-extension://`) o dice que
no existe, y **nunca** sale como búsqueda (antes se mandaba a DuckDuckGo). El historial
(`browser_navigate`) la acepta como acepta `https`. Un
enlace, un formulario, un `location=` o un `window.open` de una página web no la alcanzan:
`ln_resolve` ya rechaza todo esquema que no sea http(s) (no representable).

El padre busca la extensión por id (`wxs_ext_index`); id desconocido o archivo que no existe ⇒
página de error, nada se carga. El HTML sale de `wxs_read` (nunca del disco fuera del paquete).

## 3. Capacidades

`wc_input.ext_page` ⇒ js, css, imágenes y red **del paquete**. Todo subrecurso de una página de
extensión lo sirve el padre en `gui_sub_perform` desde el paquete de ESA extensión; cualquier
otra URL (red, otra extensión, `file:`) se rechaza: una página de extensión no tiene red en
Freedom (Chrome sí con permisos de host; fuera de alcance, falla cerrado). Una página web que
pide `moz-extension://…` se rechaza (`web_accessible_resources` fuera de alcance).

## 4. API

El paquete del worker es META + `window.browser=browser;window.chrome=chrome;` con
`run_at = WX_RUN_PAGE` (corre antes de los scripts de la página). La fábrica en modo página:
mensajería de ventana (como un content script: `runtime.sendMessage` y `runtime.connect`
llegan al fondo) **y** `tabs` (como el fondo). El remitente que ve el fondo tiene la URL
`moz-extension://…` de la página.

## 5. Casos (Dado-Cuando-Entonces)

| Dado | Cuando | Entonces |
| :-- | :-- | :-- |
| manifest con `action.default_popup: "p.html"` | se parsea | `popup = "p.html"` |
| `browser_action.default_popup: "../x"` | se parsea | `popup = NULL`, la extensión carga |
| `options_ui.page` y `options_page` | se parsea | gana `options_ui.page` |
| `moz-extension://a@b/p.html?x` | `wx_ext_url` | id `a@b`, ruta `p.html` |
| `moz-extension://a/../x`, `https://a/p` | `wx_ext_url` | rechazo |
| una página de extensión con `<script src=p.js>` | se carga | `p.js` corre con `chrome` global y `chrome.tabs` |
| esa página | `fetch('https://x.test/')` | rechazado (sin red) |
| esa página | `runtime.sendMessage` | el `onMessage` del fondo lo recibe con `sender.url` `moz-extension://…` |

## 6. Verificado (tanda 138)

`test_webext` (`test_manifest_pages`, `test_ext_url`, `test_ext_page_worker`: el script del paquete
corre con `chrome.tabs`, `runtime.sendMessage` sale como mensaje de ventana, `wxs_page_read` solo
sirve el paquete propio; mutante «sin `tabs` en modo página» muerto), `test_browser` (rojo→verde),
`fuzz-wx` (manifest con páginas + ida y vuelta de `wx_ext_url`). Ventana real (weston): la página
de demostración ve 1 pestaña, recibe la respuesta del fondo (`sender.url` `moz-extension://…`),
cuenta en `storage.local`, carga su CSS del paquete y su `fetch('https://lobste.rs/')` se rechaza;
el popup de uBlock Origin Lite se pinta con su interfaz (23 archivos del paquete), también
tecleado en la barra de una segunda pestaña.

Abierto (hito b): botón de la acción en la barra y popup como panel anclado; mientras el popup vive
en una pestaña, la pestaña activa es él mismo (uBOL dice «not a website», como Firefox al abrir el
popup en una pestaña). `web_accessible_resources`, red de una página de extensión con permisos de
host, CSP de extensión (los scripts en línea de una página de extensión corren).
