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
- **La cabecera `Referrer-Policy`** (tanda 169, `rqm_rp_from_headers`; el `<meta>` del documento gana, `rqm_rp_document`)
  rige lo que piden la pestaña, sus iframes (cada uno la suya, `tab_set_referrer_policy`) y el modo headless. Hasta
  entonces una página que mandaba `no-referrer` por cabecera seguía contando su dirección completa a su propio
  servidor y su origen a los demás.
- **Dado** un enlace abierto en otra pestaña, una ventana de script o el salto de un `POST`, **entonces** vale la
  política del documento que lo pidió (`doc_rpolicy`, `nav_again`); antes se olvidaba.
- **Dado** un enlace `rel=noreferrer` o `referrerpolicy=no-referrer`, **entonces** la navegación no lleva `Referer`
  (`pv_links.quiet`, `rd_link_quiet`); dos enlaces a la misma dirección, uno de ellos así: gana el que calla.
- **Las imágenes de un iframe las pide el iframe**, no la página de arriba: `Referer`, `Sec-Fetch-Site`, `SameSite` y
  CORP se juzgan contra su documento. `image_loader` y el *pool* de `prefetch` heredan el `rqm_ask` del hilo que encarga.
- **La política del elemento** (tanda 174, HTML §2.5.3): `referrerpolicy` de `<img>`, `<script>`, `<link>`, `<iframe>`
  y `<a>`, y `referrerPolicy`/`referrer: ''` de `fetch`, mandan sobre la del documento para ESA petición y sus saltos.
  La doctrina acota igual (`unsafe-url` nunca cruza de origen sin `share` ni baja a http). Viaja en `rqm_ask.own_rp`:
  - lo que pide el worker, en la línea de destino: `:script+~4=NONCE` (`~` y el dígito de `rqm_rpolicy`);
  - `<img>` y `<a>`, en la tabla de enlaces de la vista (`pv_links_policy_add`; dos elementos a la misma dirección:
    `no-referrer` gana, si no el primero); un iframe, en su `FRAME_OPEN` (`url\r4\tSANDBOX`);
  - la precarga lee el atributo (`pf_ref.rp`); una imagen con política propia no va al *pool*.
- **Dado** `<img referrerpolicy=no-referrer>` en una página sin política, **cuando** se carga, **entonces** no lleva
  `Referer`; la imagen de al lado sí. Igual para los demás elementos y para `fetch`.
- **Dado** un valor desconocido o vacío, **entonces** vale la del documento.
- **Dado** `window.open(u, '_blank', 'noreferrer')`, o `el.click()` sobre un enlace `noreferrer` que abre otra ventana,
  **entonces** la petición sale sin `Referer` (token `-1` en el bloque de aperturas, `spec/tab.md`).
- **Dado** un salto cuya respuesta trae `Referrer-Policy`, **entonces** esa política rige los saltos siguientes (Fetch 4.4, «set
  request's referrer policy on redirect»); una vacía o desconocida no cambia nada. Ningún salto
  dice más que el anterior: lo que se calló o se recortó no vuelve (tanda 175).
- **Dado** `el.click()` de un script sobre un enlace `noreferrer` (o `referrerpolicy=no-referrer`) de la misma ventana o marco,
  **entonces** esa navegación sale sin `Referer` (bit 2 de `nav_replace` en el cable, `tab_page.nav_quiet`; tanda 176).
- **Abierto:** otra política que `no-referrer` en ese clic de script (rige la del documento);
  un `referrer` propio en `fetch` (se manda el del documento) y la política de la hoja para sus `url()`.
