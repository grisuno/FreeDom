# ext_background — extensiones, hito 4: `background` y mensajería `runtime`

Módulos: `ext_msg` (`xm_`, puro: enrutado y formato de mensajes), `js_ext` (`jx_`, el canal
del worker), `ext_host` (`xh_`, un hilo por extensión con su worker confinado) y el cableado en
`webext`/`webext_store`, el worker (`tab_child*`) y la ventana.

## 1. Alcance

- `background.scripts` (MV2/MV3 de Firefox) y `background.service_worker` (MV3 de Chrome,
  script clásico; `"type": "module"` queda fuera y la extensión corre sin fondo).
- `runtime.sendMessage(msg[, options][, cb])` desde un content script hacia el fondo de SU
  extensión, con respuesta: `sendResponse` síncrono, `return true` + `sendResponse` tardío, o
  una promesa devuelta por el oyente (semántica de Firefox). Sin oyente o sin respuesta: la
  promesa se rechaza con «Could not establish connection. Receiving end does not exist.»
  (sin oyente) o se resuelve con `undefined` (oyente que no responde), como Firefox.
- `runtime.onMessage` en el fondo con `sender = {id, url, origin, tab: {id, url}, frameId}`.
- `tabs.sendMessage(tabId, msg[, cb])` desde el fondo hacia los content scripts de esa pestaña
  (marco superior), con respuesta.
- Temporizadores del fondo (`setTimeout`/`setInterval`/promesas): el hilo del fondo hace los
  ticks del worker según `next_timer_ms`.

**Fuera de alcance (abierto):** `runtime.connect`/puertos largos, `tabs.query`/`create`/etc.,
`scripting.*`, `alarms`, `webRequest`, `storage` persistente, popup/acción, página de opciones,
`runtime.sendMessage` desde el fondo hacia sí mismo, `sendMessage` entre extensiones.

## 2. Modelo de amenazas y garantías

- **El fondo es código del usuario, sin capacidades nuevas.** Corre en SU worker confinado
  (fork+exec, seccomp, Landlock, namespaces, sin red: `wc_input.internal` sin red, sin cookies,
  sin imágenes), con su propio presupuesto de reloj por tarea. Un fondo colgado o caído no
  afecta a la ventana: vive en su hilo; la ventana solo encola.
- **La página no puede hablar con el fondo ni leer lo que se dicen.** El content script recibe
  el canal como una función nativa bajo un nombre global aleatorio de 128 bits
  (`getrandom`), que el propio programa captura y borra antes de ejecutar cualquier otra
  cosa; la página no puede adivinarlo ni preparar una trampa con ese nombre. La extensión que
  envía la fija C por el canal (cada programa recibe un canal etiquetado con su índice), nunca
  el JS. Las respuestas llegan por el mismo canal, nunca por un global.
- **El remitente lo fija el padre.** `sender.url`/`tab.id`/`frameId` salen de lo que el padre
  sabe de la ventana que habló (su URL actual y su uid), nunca de lo que dice el worker.
- **Cada respuesta se acepta una sola vez, solo del fondo de la extensión destinataria, y
  solo para una petición viva** (`xm_` asigna el id; un id ajeno, repetido o caducado se
  descarta). Los mensajes son JSON y entran al JS como VALOR (`JSON.parse`), nunca como
  fuente.
- **Cotas** (anti-DoS): mensaje ≤ `XM_MAX_MSG` (1 MiB), ≤ `XM_MAX_PENDING` (256) peticiones
  vivas por ventana entera, ≤ `JX_MAX_QUEUE` (64) mensajes por operación del worker; el resto
  se descarta (la promesa del remitente se rechaza al cerrarse la petición).

## 3. Formato (`ext_msg`, puro)

Mensaje del worker al padre (`TAB_WS_EXT_MSG`, dato del op): `"<k>\t<n>\t<json>"`:

| k | origen | significado |
| :-- | :-- | :-- |
| `m` | content | `runtime.sendMessage`, `n` = id local del remitente |
| `r` | fondo | respuesta a la petición `n` (id del padre) |
| `x` | fondo | la petición `n` no tendrá respuesta (sin oyentes ⇒ `NOCONN`; `json` = `0`/`1`: 1 = había oyentes; una cadena = el oyente rechazó con ese mensaje y la promesa del remitente se rechaza con él) |
| `t` | fondo | `tabs.sendMessage`: `n` = id local, `json` = `"<tabId>\t<json>"` |
| `R`/`X` | content | respuesta / sin respuesta a una petición `t` del fondo |

Puertos largos (`runtime.connect`/`onConnect`, tanda 135):

| k | origen | significado |
| :-- | :-- | :-- |
| `o` | content | abre un puerto: `n` = id local del content, `json` = nombre (cadena JSON) |
| `p` | content / fondo | `postMessage` por el puerto `n` (content: su id local; fondo: id del padre) |
| `d` | content / fondo | `disconnect` del puerto `n` (`json` = `0`) |

El padre (`xm_`, puro) guarda cada puerto abierto como `(id del padre, id local, ventana, extensión)`
(a lo sumo `XM_MAX_PORTS`). Al fondo le entrega `o\t<id>\t<senderJSON>\t<nombre>`, `p\t<id>\t<json>`
y `d\t<id>\t0`; a la ventana, `p\t<local>\t<json>` y `d\t<local>\t0`. Un `p`/`d` sobre un puerto
que no es de quien habla (otra ventana, otra extensión, id desconocido o ya cerrado) se descarta.
Cuando la ventana se va (navega, se cierra) sus puertos se cierran y el fondo recibe `d`; cuando el
fondo cae, cada ventana con un puerto suyo recibe `d`. Un fondo sin oyentes de `onConnect` cierra
el puerto (el content ve `onDisconnect`). Tabla llena ⇒ `d` inmediato al content.

`tabs.connect(tabId, {name})` (tanda 137): el fondo manda `o\t<clave>\t<tabId>\t<nombre>` con una
clave propia `≥ XM_BG_KEY_BASE` (2^52, así no choca con los ids del padre que recibe en
`onConnect`); el padre abre el puerto y entrega a la pestaña `o\t<local>\t{}\t<nombre>` con
`local = XM_BG_KEY_BASE + id` (el contador del worker nunca llega ahí). Desde entonces cada extremo
usa su propio nombre del puerto y el padre traduce. Clave fuera de rango o repetida ⇒ se descarta;
pestaña inválida o tabla llena ⇒ `d` inmediato al fondo; pestaña que no existe ⇒ `d` al fondo
cuando el padre lo nota. Solo el documento de arriba (no `frameId`). Fuera de alcance:
`connectNative`.

Entrega del padre al worker (`TAB_WSE_EXT_MSG`, `id` = índice de la extensión en el paquete
de esa carga): `"<k>\t<n>\t<json>"` con `k` = `m` (al fondo: `json` = `"<senderJSON>\t<json>"`),
`r`/`x` (al content: respuesta a su id local), `t` (al content: `n` = id del padre), `R`/`X`
(al fondo).

## 4. Dado-Cuando-Entonces

| Dado | Cuando | Entonces |
| :-- | :-- | :-- |
| una extensión con `background.scripts` y un content script | el content llama `sendMessage({a:1})` y el oyente responde `sendResponse({b:2})` | la promesa del content se resuelve con `{b:2}` |
| ídem, oyente `async` que devuelve `7` | — | se resuelve con `7` |
| fondo sin oyentes | `sendMessage` | se rechaza con `NOCONN`; `lastError` en el callback |
| oyente que no responde ni devuelve `true`/promesa | — | se resuelve con `undefined` |
| una página que define `__freedomExtPost` o enumera globales | el content script corre | la página no obtiene el canal ni ve los mensajes |
| una respuesta con id ya contestado, de otra extensión o desconocido | llega al padre | se descarta |
| `background.service_worker` con `"type":"module"` | carga | la extensión corre sin fondo (fail closed), sus content scripts sí |
| un fondo que lanza al cargar | — | el error va a stderr/Freebug; los content scripts siguen; `sendMessage` ⇒ `NOCONN` |
| el fondo llama `tabs.sendMessage(tab.id, x)` con el `sender.tab.id` recibido | — | el oyente del content de esa pestaña lo recibe y su respuesta vuelve al fondo |
| un content llama `runtime.connect({name:'n'})` y el fondo tiene `onConnect` | el content hace `postMessage(1)` y el fondo responde por `port.postMessage` | el fondo ve `port.name === 'n'` y `port.sender.tab.id`; el `onMessage` del content recibe la respuesta |
| ídem | el content llama `disconnect()` | el `onDisconnect` del fondo corre; un `postMessage` posterior del content lanza |
| ídem | la pestaña navega o se cierra | el `onDisconnect` del fondo corre |
| un fondo sin `onConnect` | `connect()` | el `onDisconnect` del content corre |
| otra ventana o extensión | envía `p` con el id de un puerto ajeno | se descarta |
| un fondo y una pestaña con `onConnect` | el fondo llama `tabs.connect(tab.id,{name:'t'})` y envía | el content recibe el puerto con `name` `t` y `sender.id`; las respuestas vuelven al `onMessage` del fondo |
| una pestaña sin `onConnect` | `tabs.connect` | el `onDisconnect` del fondo corre |
| un fondo con `storage.onChanged` y `alarms` | cambia `storage.local` | el oyente del fondo corre (antes `alarms` pisaba el despachador de eventos) |
| el fondo usa `setTimeout(f, 50)` | — | `f` corre ~50 ms después sin que nadie le escriba |

## 4b. Plataforma de API (`ext_api`, puro) — tanda 132

Lo que un fondo y sus content scripts piden al navegador y que **no** puede vivir en un solo
worker (porque lo comparten varios, o porque cambia cargas futuras) vive en el padre, en el
estado puro `xa_state` del grupo de fondos (un mutex). Cable: `a\t<n>\t["método",[args]]` desde
cualquier ventana de la extensión o su fondo; respuesta `b\t<n>\t<json>` o `B\t<n>\t"mensaje"`
**solo** a quien preguntó (el padre no lo enruta a otra ventana). El índice de extensión lo fija
el padre (máscara de la carga / host del fondo): una página nunca toca el estado de otra
extensión.

**Página de fondo (`background.page`).** Los `<script src>` de esa página del paquete se ejecutan en orden, como si
el manifest los listara en `background.scripts`.

**Valores de `storage`.** Cruzan como JSON; lo que el *structured clone* conserva y JSON no (`Map`, `Set`, `Date`,
`BigInt`, `RegExp`, `ArrayBuffer`, *typed arrays*, `DataView`) viaja como `{"$fxc":"<tipo>","v":…}`, y un objeto del autor
con clave `$fxc` se envuelve igual, así que la ida y vuelta es exacta. Sin esto uBlock Origin releía su caché
compilada como `{}` y tardaba 6,75 s en arrancar en vez de 0,41 s. Un mensaje de API admite 16 MiB (`JX_MAX_MSG`); una
entrega al worker, 72 MiB (`JX_MAX_DELIVER`); un mensaje entre ventanas sigue en 1 MiB (`XM_MAX_MSG`).

| Método | Semántica | Topes |
| :-- | :-- | :-- |
| `storage.{local,session,sync}.{get,set,remove,clear,getKeys,getBytesInUse}` | Chrome/Firefox: `get(null|clave|lista|objeto-con-defaults)`; valores = JSON | 64 MiB por área y extensión (`XA_MAX_AREA`), 4096 claves; `local`/`sync` persistentes y cifrados (tanda 134), `session` solo RAM |
| `permissions.getAll/contains/request/remove` | lo que declara el manifest (`permissions` + `host_permissions`); `request` concede solo lo ya declarado (sin diálogo); `remove` ⇒ `false` | — |
| `scripting.registerContentScripts/getRegisteredContentScripts/unregisterContentScripts/updateContentScripts` | ids únicos (error `Duplicate script ID`); los registrados entran en el paquete de cada carga **siguiente** igual que los del manifest (`wxs_set_dynamic`) | 256 por extensión |
| `declarativeNetRequest.getEnabledRulesets/updateEnabledRulesets` | conjunto inicial = `enabled` del manifest; id desconocido ⇒ error | — |
| `declarativeNetRequest.{get,update}{Dynamic,Session}Rules` | id único; tras cada cambio el padre reconstruye el motor (`spec/dnr.md` §1b, tanda 133) | 30 000 |
| `declarativeNetRequest.isRegexSupported` | `{isSupported:false}` en el propio worker (sin viaje: uBOL pregunta cientos de veces por turno): `regexFilter` no está implementado | — |
| `tabs.query(info)` / `tabs.get(id)` (tanda 133) | las pestañas reales que la ventana entrega al padre antes de la llamada (`xa_set_tabs`): `id` (uid estable), `index`, `active`, `windowId` 1, `status` `complete`; filtros `active`, `index`, `url` (patrón o lista), `currentWindow`/`lastFocusedWindow`/`windowId` (una ventana). `url`/`title` **solo** con el permiso `tabs` o un permiso de host que cubra esa URL (Chrome), si no se omiten y el filtro `url` no casa nada | `UI_MAX_TABS` |

**Persistencia de `storage.local`/`sync` (tanda 134, Zero Knowledge).** El estado vive en RAM del
padre y, si el perfil cifrado está abierto (`profile_rw`), se guarda por extensión en
`<perfil>/extdata/<hex(HMAC-SHA256(clave del perfil, "freedom-extdata\0" ‖ id))>.bin`, sellado con
`ds_write` (AEAD, clave del perfil, escritura atómica 0600): ni el contenido ni el nombre del archivo
dicen qué extensiones hay. `session` nunca toca el disco (Chrome: memoria).

- **Cuándo.** Un cambio persistente marca la extensión; el bucle de la ventana escribe a lo sumo una
  vez por segundo por extensión y al cerrar (`ext_bg_stop`). Sin perfil (headless, sin directorio de
  configuración) = solo RAM, como antes.
- **Formato (puro, `xa_storage_dump`/`xa_storage_restore`).** `"FXS1"` y registros
  `[área u8][long. clave u32le][long. valor u32le][clave][valor]`, área 0 = `local`, 2 = `sync`. Al
  restaurar se valida TODO antes de tocar el estado: área conocida, clave sin NUL y no repetida, valor
  JSON válido, topes de `XA_MAX_AREA`/`XA_MAX_KEYS`; cualquier fallo deja el estado como estaba.
- **Primera ejecución (`runtime.onInstalled`, tanda 145).** La imagen lleva además un registro de área 4,
  sin clave, con la versión del manifiesto cuyo fondo arrancó por última vez (caracteres de versión, < 32
  bytes). El fondo pregunta una vez al arrancar (`runtime.started`, solo se responde a un fondo): sin
  registro ⇒ `onInstalled({reason:'install'})`; otra versión ⇒ `{reason:'update', previousVersion}`
  y después `onStartup`; la misma ⇒ solo `onStartup`. Sin esto toda extensión se saltaba su
  configuración inicial (SponsorBlock ahí crea su identificador y compartía el vacío con otros).
- **Fallar cerrado, nunca pisar.** Un archivo que no autentica (otra clave, manipulado) o que no
  restaura deja la extensión **sin persistencia en esta sesión** (no se sobrescribe: se puede
  recuperar con la clave correcta); se avisa por stderr.

| Dado | Cuando | Entonces |
| :-- | :-- | :-- |
| `storage.local.set({a:1})` y se cierra el navegador | se vuelve a abrir | `get('a')` ⇒ `{a:1}` |
| `storage.session.set({b:1})` | se reabre | `b` no existe; nada escrito en disco |
| el archivo de la extensión manipulado | se abre | estado vacío, el archivo intacto, sin escrituras |
| un perfil con otra clave | se abre | el nombre derivado es otro: estado vacío, el archivo original intacto |

**`storage.onChanged` (tanda 133).** Un `set`/`remove`/`clear` que cambia algo produce
`c\t0\t{"area":"local","changes":{"k":{"oldValue":…,"newValue":…}}}` (claves cuyo valor no cambió,
omitidas; `set` valida la cuota de TODO el objeto antes de escribir: o se escribe entero o nada). El
padre lo manda al fondo, a cada pestaña y a cada iframe vivo de cada pestaña (`fh_window_uids`,
tanda 137b; antes los content scripts con `all_frames` dentro de un iframe nunca lo veían); el worker solo lo entrega al canal de ESA extensión (una
pestaña donde no inyecta no tiene canal y lo descarta). El área `session` va solo al fondo (Chrome:
`session` no es accesible a content scripts por defecto). En JS: `storage.onChanged(changes, area)`
y `storage.<area>.onChanged(changes)`.

`scripting.executeScript({files|func,args,target})` e `insertCSS({css|files,origin,target})`: el
fondo convierte `func`+`args` en texto (`(func).apply(null, args)`; el padre nunca ve una función),
el padre valida rutas (`wx_path_ok`) y destinos (`tabId` = uid de la pestaña, `frameIds` = uids de
frames, 0 = la pestaña) y lee los archivos del PAQUETE de la extensión. La entrega a cada ventana, el
mundo (`ISOLATED`/`MAIN`), `allFrames`, `removeCSS` y los resultados que vuelven (tanda 148) son
`spec/ext_inject.md`; los ítems de `contextMenus`/`menus`, `spec/ext_menu.md`.

El padre además comprueba que la extensión inyecta en la URL de la ventana que habla por ella
(`wxs_ext_applies`, manifest + registradas): un worker no habla por una extensión ajena.

Lo que es local al worker (sin estado compartido): `alarms` (temporizadores del propio worker),
`action.*` (sin barra de herramientas: no-op), `commands`, `runtime.reload` (no-op).

## 4c. Eventos de pestañas y navegación (`xa_tab_events`, puro) — 2026-12-22

El padre **observa** su lista de pestañas en cada vuelta del bucle (`xa_set_tabs`: 1 = cambió) y la diferencia con
la anterior produce los eventos; ningún sitio del navegador tiene que acordarse de avisar. Cable:
`n\t0\t[["tabs.onUpdated",[…]],…]`, del padre al fondo y a las páginas abiertas de la extensión, nunca a un content script.

| Cambio observado | Eventos, en orden |
| :-- | :-- |
| pestaña nueva | `tabs.onCreated(tab)` |
| pestaña que ya no está | `tabs.onRemoved(id,{windowId,isWindowClosing})` |
| empieza a cargar | `webNavigation.onBeforeNavigate` (URL pedida), `tabs.onUpdated {status:"loading"}` |
| el documento cambia (`doc`) | `onBeforeNavigate` si no salió, `onCommitted`, `tabs.onUpdated {status:"loading",url}` |
| termina de cargar | `onDOMContentLoaded`, `tabs.onUpdated {status:"complete"}`, `onCompleted` |
| termina sin documento nuevo | `onErrorOccurred`, `tabs.onUpdated {status:"complete"}` |
| cambia la URL sin documento nuevo | `onHistoryStateUpdated`, o `onReferenceFragmentUpdated` si solo cambia el `#`; `tabs.onUpdated {url}` |
| cambia el título | `tabs.onUpdated {title}` |
| iframe nuevo | `onBeforeNavigate`, `onCommitted`, `onDOMContentLoaded`, `onCompleted` con su `frameId` y `parentFrameId` 0 |
| otra pestaña activa | `tabs.onActivated({tabId,windowId,previousTabId})` |

- `url`/`title` en `tabs.*` solo si la extensión ve esa pestaña (misma regla que `tabs.query`); `webNavigation.*` exige
  el permiso `webNavigation`.
- Mientras carga y hasta que el documento llega, `tab.url` es la del documento anterior, como en Firefox.
- `webNavigation.getFrame`/`getAllFrames` responden con la misma lista. `frameId` es el uid de la ventana del iframe,
  igual que `sender.frameId` y `scripting` `frameIds`.
- Aproximación: un iframe anidado informa `parentFrameId` 0; los filtros de `addListener` no se aplican (llegan de más,
  nunca de menos).

## 5. Verificado

- `test_ext_msg` (4) y `test_webext` (15, incluye E2E con dos workers confinados reales: fondo que
  responde tarde con `return true`, `tabs.sendMessage` hacia la pestaña, fondo sordo ⇒ rechazo
  `Could not establish connection…`, y una página sin extensiones que no puede falsificar el canal).
  Rojo comprobado con 7 mutantes (canal no borrado, sin auto-nack, padre que tira los mensajes,
  `return true` ignorado, `x` que siempre resuelve, cualquier respondedor aceptado, máscara sin tipo).
- `fuzz-xm` (oráculo: modelo sombra de peticiones abiertas; comprobado con el mutante «cualquier
  respondedor»): 1,14 M ejecuciones en 900 s, sin fallos.
- Ventana real (Xvfb+weston, también con el binario ASan/UBSan): extensión de demostración cuyo
  `content_script` pregunta al fondo y escribe la respuesta en la página; dos pestañas
  (example.com, example.org) muestran `visit #1 … (tab 1, 1 visits)` y `(tab 2, 2 visits)`: el fondo
  conserva su estado entre pestañas, recibe el `sender` que fija el padre y responde tras un
  `setTimeout`. Cerrar la pestaña y salir sin errores de ASan (las únicas fugas son de fontconfig).
- 144 suites, ASan/UBSan, `drift` y cppcheck limpios.
- Los ids locales de petición continúan entre documentos del mismo worker (`jx_port_seq`): una
  respuesta tardía para el documento anterior nunca resuelve una petición del nuevo.

**Abierto:** service worker de MV3 con `type: module`, `storage` persistente, `alarms`, `tabs.query`/
`tabs.create`, `connect`/puertos largos, popup de acción, `scripting.registerContentScripts`
(filtrado cosmético de uBOL).

**Tanda 132 (2026-12-17).** `test_ext_api` 5/5 (storage, permisos, rulesets, scripts registrados,
cable, inyección con `origin:'USER'`), `test_webext` 17/17 (capa dinámica, `wxs_ext_applies`, CSS de
usuario en un worker real: vence `!important` de autor; falsificado por la página o de una extensión
ajena a la carga, no), `test_css` `test_user_origin` (rojo con mutante). `fuzz-xa` con modelo sombra
de `storage` (mutante «remove no borra» muerto). Ventana real (weston): el fondo de módulo de uBOL
registra sus scripts cosméticos y slashdot.org oculta `#slashdot_deals`, `.deals-wrapper` y los
`article-nel-*` (HEAD: visibles, `display:block`), altura del documento 10 383 → 9 829 px.

**Tanda 133 (2026-12-17).** `test_ext_api` 7/7 (`test_storage_changes`: cambios por clave, valor
igual omitido, `remove`/`clear`, `session` solo al fondo, cuota de todo el objeto — mutante muerto;
`test_tabs`: filtros, visibilidad de `url`/`title` por permiso, `tabs.get`), `test_webext` 18/18
(`test_worker_storage_on_changed`: el `c` llega al content script de esa extensión, no al de otra —
mutante muerto). `fuzz-xa` con oráculo de cambios contra el modelo sombra (mutante «todo `set` cambia»
muerto). Ventana real: dos pestañas (slashdot, lobste.rs) con un content script que cuenta visitas:
la pestaña aparcada recibe el `onChanged` de la otra (`visits=2`) y su fondo lista
`1 slashdot.org | 2* lobste.rs` con `tabs.query`.

**Tanda 134 (2026-12-17).** `test_ext_api` `test_storage_persist` (ida-vuelta local+sync, session
fuera, toda truncación que no cae en un límite de registro rechazada, valor no-JSON y área `session`
rechazados sin cambiar nada), `test_ext_persist` 2/2 (nombre HMAC de 64 hex sin el id, 0600, sin
texto plano en disco, otra clave ⇒ otro nombre, archivo manipulado ⇒ `XP_ERR_AUTH`). `fuzz-xa` con
la imagen (ida-vuelta y recuento de claves por área contra los registros; mutante «no restaura
`sync`» muerto). Ventana real con HOME conservado: `visits=1` en el primer arranque, `visits=2` en el
segundo; el archivo, 72 bytes 0600 en `extdata/` 0700, no contiene `visits` ni `FXS1`.

**Tanda 135 (2026-12-17).** `test_ext_msg` `test_ports` (abrir, enviar en los dos sentidos,
puerto ajeno por ventana/extensión descartado, desconexión por cada lado, `xm_gone`/`xm_bg_gone`
avisan al otro extremo, tabla llena ⇒ `d` inmediato); `test_webext` extremo a extremo con workers
reales (eco por el puerto, `postMessage` tras `disconnect` lanza, `onDisconnect` del fondo, fondo
sin `onConnect`, `storage.onChanged` en un fondo con `alarms`). `fuzz-xm` con modelo sombra de
puertos. Ventana real: tres ida-vuelta y, tras recargar, `opened=2 closed=1`.

**Ráfagas (tanda 136).** Una operación del worker puede encolar hasta `JX_MAX_PENDING` (8192)
mensajes / `JX_MAX_PENDING_BYTES` (128 MiB); cada respuesta lleva a lo sumo `JX_MAX_QUEUE` (1024) /
`JX_MAX_QUEUE_BYTES` (32 MiB) y el resto espera, en orden, a la siguiente. El fondo vuelve a dar un
paso de inmediato cuando su respuesta salió llena, y solo si el buzón de salida
(`XH_MAX_OUTBOX`) tiene sitio para una respuesta entera (nunca se descarta). El padre acepta por
respuesta las operaciones de la página MÁS las de las extensiones (antes un tope compartido de 64
podía dar por muerto al worker). Antes: más de 64 mensajes en una operación ⇒ rechazo.

## 6. Tanda 158

- **Red.** `fetch`/XHR de un fondo o de una página de la extensión salen con `Origin: moz-extension://<id>`
  (`sf_config.origin`). Con permiso de host para la URL, la respuesta se lee sin más. Sin él, solo si el servidor lo admite
  (`ho_cors_admits`: exactamente un `Access-Control-Allow-Origin`, `*` o ese origen, sin credenciales); un método o cabecera
  que pediría *preflight* se rechaza. Una redirección a un host no concedido se juzga igual.
- **Un archivo, un script.** Los archivos del fondo y de una página propia se evalúan por separado, en orden: un `"use strict"`
  vale para su archivo y un error en uno no detiene al siguiente.
- **Presupuesto.** Una tarea del fondo o de una página propia dispone de `FC_TRUSTED_TASK_BUDGET_MS` (10 s).
- **`tabs`.** `create` responde con la pestaña que se va a abrir; `update({active})`, `goBack` y `goForward` actúan de verdad.
- **`contentScripts.register`** (MV2) y **`userScripts`** (MV2 y MV3): `spec/webext.md` §6c.

Abierto: `contextualIdentities`, cookies en las peticiones de la extensión, *workers* de módulo, `offscreen`,
`tabs.captureVisibleTab`.
