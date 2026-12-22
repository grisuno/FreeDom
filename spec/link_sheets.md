# `link_sheets` (`lks_`) y `js_link` (`jl_`) — los `<link>` de la página viva

La página solo recibía las hojas `<link rel=stylesheet>` que venían en su HTML. Un `<link>` insertado
por script ni se descargaba ni disparaba `load`: la SPA que espera ese evento (el reproductor de
YouTube, los *chunks* CSS de Vite y webpack, `loadCSS`) se quedaba esperando para siempre y sin su
estilo.

## Reparto
- `link_sheets` (puro): qué `<link>` hay, cuáles son nuevos, cuáles aportan texto y si el texto
  compuesto cambió. Sin red, sin DOM, sin JS.
- `js_link`: pide la hoja por la vía asíncrona gateada (`__netGet`, destino `style`) y dispara
  `load`/`error` en el elemento, después de aplicada la hoja.
- `tab_child_css`: recorre los `<link>` vivos, expande `@import`, compone `extern_css`.

## Contrato (HTML 4.2.4, 4.6.7.25)
- Dado un `<link>` conectado con `rel` que contiene `stylesheet` (sin `alternate`) y `href`, cuando
  entra al documento o cambia su `href`/`rel`, entonces se pide una vez y al llegar se aplica y dispara
  `load`; si no es 2xx `text/css`, `error`.
- Dado `rel=preload as=style|script`, entonces se pide y dispara `load`/`error` sin aplicar nada;
  pasarlo a `rel=stylesheet` es un enlace nuevo.
- El orden de la cascada es el del árbol, no el de llegada.
- Quitar el `<link>`, poner `disabled` o cambiar `media` recompone sin volver a la red.
- Una respuesta de un `<link>` que ya no está (o cambió de `href`) se descarta: los ids no se reusan.
- Las hojas del HTML inicial se cargan antes de los scripts y no disparan evento (ya pasó).

- Una hoja del mismo origen que la página conserva además el texto del autor (`src`): es lo que lee
  `sheet.cssRules` (`spec/js_cssrule.md`). Editarla sustituye fuente y texto aplicado; el `<link>` no
  se vuelve a pedir. El origen lo compara el C del worker, nunca el shim.

## Seguridad
- Solo páginas allow∩js con ventana de red: el padre re-aplica toda la política a cada petición. En
  las demás, un `<link>` de script sigue sin efecto.
- `LKS_MAX` enlaces; el texto total sigue topado por `TAB_MAX_EXTERN_CSS` y una hoja que no cabe se
  descarta entera.

## Fuera de alcance
`<base href>`, `integrity`, `@import` de un `<style>` insertado por script.
