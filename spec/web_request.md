# web_request — extensiones, hito 12: `background.page` y `webRequest` bloqueante

Módulos: `web_request` (`wr_`, puro: registro de oyentes, coincidencia, detalles y respuesta),
`ext_host` (`xh_web_request`: la pregunta viaja del hilo de red al fondo, nunca por la ventana) y
el cableado en `webext`/`webext_store` y en el punto único de red del padre
(`gui_sub_perform` / `prepare_fetch`), justo después de `declarativeNetRequest`.

## 1. Alcance

- `background.page` (MV2): el HTML del paquete ES el documento del fondo; sus `<script src>` y
  módulos se sirven desde el paquete. `browser`/`chrome` son globales antes del primer script.
- `webRequest.onBeforeRequest.addListener(f, {urls, types}, ['blocking'])` con `{cancel:true}` y
  `{redirectUrl}`, síncrono o por promesa; sin `'blocking'` el oyente solo observa.
- `onBeforeSendHeaders` (`cancel`, `requestHeaders`) en cada salto y `onHeadersReceived` (`cancel`,
  `redirectUrl`, `responseHeaders`) sobre la respuesta final; `onSendHeaders`, `onResponseStarted`,
  `onCompleted` y `onErrorOccurred`: solo aviso. La lista de cabeceras viaja si el oyente la pide
  (`'requestHeaders'`/`'responseHeaders'`); una lista devuelta por quien no la pidió no cuenta.
- **Cada salto de una redirección HTTP es una petición que se vuelve a juzgar** (`sf_config.hop_cb`, tanda
  157), en el orden de Chrome: `onHeadersReceived` del 3xx (`cancel`, `redirectUrl`), `onBeforeRedirect`
  (aviso, con `redirectUrl`), y para la dirección nueva la lista negra del usuario,
  `declarativeNetRequest` y `onBeforeRequest`, todo con el mismo `requestId`. Un salto rechazado no
  llega a abrir conexión. Una redirección recordada (301/308) no tiene respuesta: pasa a la dirección nueva.
- `ResourceType`, `handlerBehaviorChanged()`; `onAuthRequired` existe y acepta oyentes, pero **no se
  dispara** (abierto).
- `filterResponseData(requestId)` (Firefox): la extensión lee y reescribe el CUERPO de la respuesta (§2b).

## 2. Garantías

- **Solo puede quitar o desviar, nunca abrir.** La pregunta se hace después de toda la política del
  padre (lista negra, realm, DNR). Una redirección a `https:` vuelve a pasar por TODA la política
  como petición nueva (a lo sumo `WR_MAX_REDIRECTS`); a `moz-extension:` solo se sirve un archivo
  del paquete de ESA extensión; cualquier otro esquema se rechaza (la petición se cancela).
- **Permisos del manifest, decididos en el padre:** sin `webRequest` no se registra ningún oyente;
  sin `webRequestBlocking` un oyente `blocking` no se registra; y la URL (y el documento que la
  pide, si lo hay) deben estar cubiertas por los permisos de host.
- **La respuesta solo la da la extensión preguntada**, una vez, por el id que el padre asignó.
- **La ventana nunca espera.** Pregunta el hilo de red; `ext_host` intercepta registro y respuestas
  en el hilo del fondo. Un oyente se registra antes de que la ventana sepa nada.
- **Fallo cerrado mientras el bloqueador vive:** un fondo vivo que no contesta en
  `FC_WEBREQUEST_TIMEOUT_MS` ⇒ la petición se cancela. Un fondo caído o parado ⇒ pasa (Firefox).
- **Presupuesto (tanda 160):** agotar el plazo lo paga una petición, no todas: hasta que ese fondo vuelva a contestar
  algo, las siguientes esperan `FC_WEBREQUEST_LATE_MS` y se cancelan. Con la primera respuesta recupera su plazo.
- **Opt-in informado:** el panel de instalación dice qué significa `webRequestBlocking` antes de *Add*
  (`xi_info.holds_requests`). El camino rápido es `declarativeNetRequest`: reglas en el padre, sin JS por petición
  (~10 µs), y se decide **antes** de preguntar a ningún fondo.
- **Arranque:** con un fondo cuya extensión declara `webRequestBlocking`, las peticiones esperan a
  que su documento haya cargado (Firefox: *startup blocking*), con el mismo tope; vencido, pasan.
- **Una lista de cabeceras es una diferencia, no una petición nueva** (`wr_answer_headers`): lo que falta se
  quita, lo distinto se pone, y todo pasa por `ho_allowed`/`ho_add` como `modifyHeaders`: nunca `Host`,
  `Content-Length` ni las de transporte, un valor no puede abrir otra cabecera, `Cookie` solo se quita (y
  entonces tampoco se guarda la que venga). Un cambio que no cabe cancela la petición. `null` (un
  `binaryValue`) la deja como estaba.
- La extensión ve la `Cookie` que saldría, `HttpOnly` incluidas, como en Firefox, y solo con permiso de
  host; la página sigue sin verlas.
- Entre extensiones, la primera instalada que toca una cabecera se la queda; dentro de una, cada oyente
  ve lo que dejó el anterior. Las reglas `modifyHeaders` ganan a `webRequest`.
- Cotas: `WR_MAX_LISTENERS` por extensión, `WR_MAX_URLS` patrones, URL ≤ `WR_MAX_URL`.

## 2b. `filterResponseData`

- Se pide dentro de un oyente bloqueante; exige `webRequest` + `webRequestBlocking`, y `wr_filter_take` vuelve a
  comprobar los permisos de host contra la URL **final** y el iniciador: una redirección a un host no
  concedido no entrega su cuerpo.
- Corre tras `onHeadersReceived`, en el hilo de red, sobre el cuerpo completo y decodificado; el caché guarda el del
  servidor. `onstart`, un `ondata` con todo el cuerpo (ninguno si está vacío), `onstop`. `write` acumula; `close()` entrega
  lo escrito; `disconnect()` entrega lo escrito más lo que no se había dado a la extensión. `suspend`/`resume`
  aplazan los eventos. Varios filtros de una extensión, y varias extensiones, se encadenan en orden de
  instalación.
- Una petición sin cuerpo que filtrar (falló, se canceló, se redirigió) da `onerror`. Un cuerpo de más de `XH_MAX_FILTER` también,
  y pasa entero. Un filtro que no cierra en `FC_WEBREQUEST_TIMEOUT_MS`, o una salida ilegible o de más de `XH_MAX_FILTER`
  ⇒ la petición se cancela. Fondo caído ⇒ el cuerpo pasa como estaba.
- Abierto: por trozos según llegan de la red (hoy la extensión espera al cuerpo entero).

| Dado | Cuando | Entonces |
| :-- | :-- | :-- |
| filtro que escribe `x` y el dato, y cierra | llega `body` | la página recibe `xbody` |
| `disconnect()` en `onstart` | — | el cuerpo original |
| dos extensiones con filtro | — | la segunda recibe lo que dejó la primera |
| sin `webRequestBlocking` | `filterResponseData` | no recibe nada; el cuerpo pasa |
| la respuesta final es de un host sin permiso | — | no recibe el cuerpo |
| el filtro no cierra | vence el plazo | se cancela |

## 3. Cable (worker del fondo ↔ `ext_host`)

| Mensaje | Sentido | Significado |
| :-- | :-- | :-- |
| `l\t<id>\t{"ev","urls","types","block","headers"}` | fondo → padre | alta del oyente `id` |
| `u\t<id>\t0` | fondo → padre | baja |
| `w\t<n>\t{"ev","ids":[…],"d":{detalles}}` | padre → fondo | pregunta (o aviso, `n` = 0) |
| `W\t<n>\t{"cancel":true}` / `{"redirectUrl":"…"}` / `{"headers":[{name,value}]}` / `{}` | fondo → padre | respuesta |
| `F\t<requestId>\t0` | fondo → padre | quiere el cuerpo de esa petición |
| `f\t<n>\t<requestId>\t<base64>` (o `!`) | padre → fondo | el cuerpo; `!` y `n` = 0: no lo habrá |
| `G\t<n>\t0<base64>`…`1<base64>` | fondo → padre | lo que queda, en trozos; `1` es el último |

Detalles: `requestId`, `url`, `method`, `type`, `tabId`, `frameId`, `parentFrameId`, `timeStamp`,
`originUrl`/`documentUrl`/`initiator` (el documento que pide), `thirdParty`. `tabId` lo pone el padre.

## 4. Dado-Cuando-Entonces

| Dado | Cuando | Entonces |
| :-- | :-- | :-- |
| `background.page` con un script clásico y un módulo | carga el fondo | corren los dos, con `browser` global |
| `background.page` insegura (`../x`) o ausente del paquete | carga | sin fondo; los content scripts siguen |
| oyente bloqueante `*://*.ads.test/*` | se pide `https://a.ads.test/x.js` | `{cancel:true}` ⇒ no sale a la red |
| ídem | se pide `https://ok.test/x.js` | no se pregunta |
| `types:['script']` | se pide una imagen | no se pregunta |
| el oyente devuelve una promesa con `redirectUrl` | — | se aplica al resolverse |
| dos extensiones, una cancela | — | se cancela |
| sin `webRequestBlocking` | alta con `'blocking'` | no se registra |
| URL fuera de los permisos de host | — | no se pregunta |
| el oyente lanza | — | cuenta como sin opinión; el error va a la consola del fondo |
| `redirectUrl` a otro esquema o a otra extensión | — | la petición se cancela |
| `https://ok.test/r` redirige a un host bloqueado (lista, DNR u oyente) | se sigue la redirección | no sale nada hacia él |
| ídem, con un oyente que redirige el salto | — | se pide la dirección del oyente, desde el principio |
| el fondo no contesta | vence el plazo | se cancela; el siguiente sigue preguntando |
| el fondo se cuelga con cinco peticiones en fila | — | una espera entera y cuatro cortas |
| el fondo muere con una pregunta viva | — | la petición pasa |

**Navegación desviada (tanda 158).** `redirectUrl` sobre el documento conserva la causa original
(`job_cause`): una dirección tecleada sigue saliendo con `Sec-Fetch-Site: none` y sin `Referer`
(ClearURLs mandaba la página anterior). `tabs.update` es del navegador, no de la página:
también sin `Referer`. Cancelar el documento de una navegación la aborta sin página de error.

## 5. Fuera de alcance (abierto)

`onAuthRequired`, cambiar las cabeceras de un 3xx, quitar `Set-Cookie` de una respuesta, poner `Cookie`, peticiones
WebSocket, medios y headless; `dns.resolve`.

Aproximaciones: `frameId` es 0 para el documento principal, pero el de un iframe en `webRequest` no coincide aún con el
`sender.frameId` de sus mensajes.

**Verificado (tanda 155, ventana real).** Una extensión de prueba quita `Cookie` y `Accept-Language` y añade
`DNT` (httpbin.org lo confirma) y cancela una página en `onHeadersReceived`. Privacy Badger sin modificar
manda `DNT: 1` y `Sec-GPC: 1`, que antes no salían.
