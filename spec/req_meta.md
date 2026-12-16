# req_meta (`rqm_`) — la identidad de cada petición

Un navegador no manda las mismas cabeceras al pedir un documento, una imagen o un `fetch`.
Hasta la tanda 125 Freedom mandaba en TODAS las de una navegación tecleada
(`Accept: text/html`, `Sec-Fetch-Dest: document`, `Mode: navigate`, `Site: none`, `User: ?1`)
y nunca `Origin` ni `Referer`. Efectos medidos: `preview.redd.it` respondía con una página HTML
en lugar de la imagen, y cualquier servidor de login veía un POST que ningún navegador emite.

Módulo puro, sin I/O. Referencia: Firefox 153 contra un servidor TLS local que anota cabeceras.

## Destinos

| `rqm_dest` | Accept | Dest | Mode | Priority |
| :-- | :-- | :-- | :-- | :-- |
| `DOCUMENT` (0) | documento | `document` | `navigate` | `u=0, i` |
| `IFRAME` | documento | `iframe` | `navigate` | `u=4` |
| `STYLE` | `text/css,*/*;q=0.1` | `style` | `no-cors` | `u=2` |
| `SCRIPT` / `MODULE` | `*/*` | `script` | `no-cors` / `cors` | — |
| `IMAGE` | imagen | `image` | `no-cors` | `u=5, i` |
| `FONT` | fuente | `font` | `cors` | — |
| `MEDIA` | vídeo | `video` | `no-cors` | — |
| `WORKER` | `*/*` | `worker` | `same-origin` | — |
| `FETCH` | `*/*` | `empty` | `cors` | `u=4` |
| `XHR` | `*/*` | `empty` | `cors` | — |
| `BEACON` | `*/*` | `empty` | `no-cors` | `u=6` |
| `WEBSOCKET` | `*/*` | `empty` | `websocket` | — |

## Reglas

- **Sitio** (`rqm_site_of`): sin iniciador ⇒ `none`; mismo esquema+host+puerto ⇒ `same-origin`;
  mismo dominio registrable y esquema ⇒ `same-site`; lo demás, incluido lo que no se entiende ⇒
  `cross-site` (fail-closed: nunca se afirma una cercanía que no se puede probar). `wss` cuenta como `https`.
- **`Sec-Fetch-User: ?1`** solo en navegaciones. `Upgrade-Insecure-Requests: 1` en documento e iframe.
- **`Referer`** = `strict-origin-when-cross-origin`: mismo origen, la URL sin fragmento ni
  credenciales; otro origen, solo `origen/`; nunca de `https` a `http`.
- **Privacidad.** Entre orígenes distintos el `Referer` solo sale si el iniciador es una página de
  confianza (allow∩js). Una página que no lo es no cuenta de dónde viene el usuario: ni `Referer` ni
  su origen (el `Origin` obligatorio de un POST viaja como `null`). Un iniciador `.onion`/`.i2p` o local
  nunca se revela a otro origen.
- **`Origin`** (Fetch §3.2): en todo método que no sea GET/HEAD, en WebSocket y en un modo `cors` hacia
  otro origen.
- **El destino lo declara el worker y es solo un dato:** viaja como una primera línea `:token` del bloque
  de cabeceras (un nombre con `:` no es representable por la página) y `rqm_take_dest` la consume. El
  worker no puede declarar `DOCUMENT`, `IFRAME` ni `WEBSOCKET`: caen a `FETCH`.

## Iniciador y red privada

`sf_config.referrer_url` es la página que pide un subrecurso y alimenta también a `net_guard`. La ventana
nunca lo rellenaba, así que una página pública alcanzaba la red privada; ahora lo pone
`gui_sub_prepare`. Una navegación del usuario usa `nav_from`, que solo produce cabeceras.

Fuera de alcance: `Referrer-Policy` de la página, `TE: trailers`, orden de `Cookie` (lo fija libcurl).

## Política de referrer (tanda 127, W3C Referrer Policy)

- **Dado** un documento con `<meta name="referrer" content="origin">` (accounts.google.com), **cuando** pide un
  recurso de su mismo origen, **entonces** el `Referer` es `https://origen/`, como en Firefox. Antes Freedom
  ignoraba la política y mandaba la URL completa: decía de la página **más** de lo que la página permitía.
- `rqm_referer_policy` aplica la tabla de §8.3 (`no-referrer`, `no-referrer-when-downgrade`, `same-origin`, `origin`,
  `strict-origin`, `origin-when-cross-origin`, `strict-origin-when-cross-origin` por defecto, `unsafe-url`) y la
  doctrina la **acota** siempre: entre orígenes solo con `share` (allow∩js), nunca desde `.onion`/`.i2p`, nunca
  https→http. `rqm_referer` = política por defecto (oráculo en `fuzz-rqm`).
- Fuentes: `rqm_rp_from_html` (el último `<meta name=referrer>` válido de los primeros `RQM_RP_SCAN_MAX` bytes,
  comentarios excluidos, palabras legadas `never`/`always`/`default`/`origin-when-crossorigin`) y `rqm_rp_parse`
  (cabecera: último token conocido). La política viaja con quien pide: `rqm_ask.rpolicy` (cada pestaña e iframe la
  suya, `tab.page_rpolicy`), `sf_config.referrer_policy`, `fetch_job` para la navegación que sale de la página.
- **Abierto:** la cabecera `Referrer-Policy` de la respuesta (hoy solo `<meta>`), `referrerpolicy` por elemento y
  `fetch(…, {referrerPolicy})`.
