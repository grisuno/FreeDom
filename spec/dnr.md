# declarativeNetRequest — reglas de red de extensiones (`dnr_`)

> Hito 3 de extensiones (tanda 130). Meta del dueño: «usar los plugins de Firefox y Brave o
> Chrome». El bloqueador de referencia es **uBlock Origin Lite** (MV3): bloquea con las
> reglas estáticas de `declarative_net_request`, sin código en cada petición.

## 1. Alcance

Dentro:

- `manifest.declarative_net_request.rule_resources[]` con `enabled: true` (`id`, `path`),
  si el manifest pide el permiso `declarativeNetRequest` o
  `declarativeNetRequestWithHostAccess`.
- Reglas: `id`, `priority` (defecto 1), `action.type` ∈ {`block`, `allow`,
  `allowAllRequests`, `upgradeScheme`, `redirect` (`extensionPath`, `url`, `transform`, `regexSubstitution`: `spec/dnr_redirect.md`)}.
- Condición: `urlFilter`, `isUrlFilterCaseSensitive`, `requestDomains`,
  `excludedRequestDomains`, `initiatorDomains`, `excludedInitiatorDomains`, `domains` y
  `excludedDomains` (alias MV2-era de los de iniciador), `resourceTypes`,
  `excludedResourceTypes`, `requestMethods`, `excludedRequestMethods`, `domainType`.

`regexFilter` (tanda 136) con el motor lineal propio `dnr_regex` (`spec/dnr_regex.md`: máquina
de Pike, sin backtracking, subconjunto de RE2; lo que RE2 rechaza también se rechaza), excluyente
con `urlFilter`; a lo sumo `DNR_MAX_REGEX_RULES` en el motor y 1000 por extensión en reglas
dinámicas + de sesión, como Chrome. `isRegexSupported` responde con el mismo compilador.

Fuera (la regla se **descarta** al cargar, la extensión sigue): `tabIds`, las
condiciones que Freedom no sabe juzgar (`responseHeaders`, `topDomains`: ignorarlas ampliaría la regla)
y, hasta la tanda 132, las reglas dinámicas/de sesión y los conjuntos activados en tiempo de
ejecución (ahora §1b).

## 1b. Reglas en tiempo de ejecución (tanda 133)

El fondo de la extensión cambia sus reglas con `updateEnabledRulesets`, `updateDynamicRules` y
`updateSessionRules`; el estado lo guarda el padre (`ext_api`, `spec/ext_background.md` §4b) y,
tras cada cambio que responde con éxito, el padre **reconstruye** el motor del almacén
(`wxs_set_net(s, ext, ids, reglas)`): los conjuntos declarados en el manifest cuyo `id` está
activo (leídos otra vez del paquete) más las reglas dinámicas y de sesión, con la misma gramática
y las mismas reglas descartadas que un archivo estático. El motor nuevo se construye fuera del
cerrojo y se intercambia bajo un `rwlock`: una decisión en curso termina con el motor viejo, la
siguiente ve el nuevo; nunca se decide con un motor a medio construir.

- Sin el permiso `declarativeNetRequest*` no se aplica nada (igual que los estáticos).
- Un `id` de conjunto que el manifest no declara rechaza la llamada entera (`ext_api` ya lo hace)
  y `wxs_set_net` devuelve -1 sin tocar el motor; también si falla una asignación.
- Las rutas de `redirect.extensionPath` nuevas se leen del paquete y se **añaden** a la tabla de
  la extensión (nunca se borra un cuerpo: un fetch en vuelo puede estar sirviéndolo), hasta
  `WXS_MAX_REDIRECTS`.
- Las reglas de sesión no sobreviven al cierre (RAM); las dinámicas tampoco por ahora (la
  persistencia de extensiones es otro hito).

| Dado | Cuando | Entonces |
| :-- | :-- | :-- |
| conjunto `a` activo y `b` inactivo | `updateEnabledRulesets({enableRulesetIds:["b"],disableRulesetIds:["a"]})` | bloquea lo de `b`, deja pasar lo de `a` |
| sin reglas dinámicas | `updateDynamicRules({addRules:[{…||dyn.test^…}]})` | `dyn.test` bloqueado en la siguiente petición |
| una regla dinámica redirige a `/war/dyn.js` del paquete | se pide el recurso | se sirve ese archivo |
| extensión sin permiso DNR | cualquier `update*` | no cambia ninguna decisión |

## 2b. `modifyHeaders` (tanda 146)

No compite con el veredicto: se evalúa aparte (`dnr_header_ops`) y da un bloque de operaciones
`header_ops` (`ho_`, puro): `-nombre`, `=nombre: valor`, `+nombre: valor`, una por línea.

- **Prioridad.** Dentro de una extensión manda la regla de mayor prioridad para cada cabecera:
  quitada, ya no se toca; puesta o ampliada, solo admite `append`. Entre extensiones, la primera
  cargada; ninguna añade a una cabecera de otra. Una regla `allow`/`allowAllRequests` que casa con
  prioridad igual o mayor la silencia.
- **Permiso.** Hace falta acceso de host a la petición **y** a quien la inicia, como en Chrome.
- **Cada salto se juzga de nuevo** (`sf_config.hdr_cb`): una cabecera puesta para un host no viaja
  al destino de su redirección.
- **Nunca se tocan** las cabeceras de encuadre y ruta (`Host`, `Content-Length`,
  `Transfer-Encoding`, `Connection`, `TE`, `Upgrade`, `Proxy-*`…) ni un valor con bytes de control:
  esa operación se descarta y las demás de la regla quedan. `append` en la petición solo donde Chrome
  lo permite.
- **Petición `Cookie`:** solo `remove`; esa petición ni envía ni guarda cookies.
- **Respuesta:** cambia lo que la página ve (`XMLHttpRequest`/`fetch` y `Content-Type`); la caché
  guarda lo que mandó el servidor. `Set-Cookie` y `Location` no se tocan.

Abierto: quitar `Set-Cookie`, poner `Cookie`, `append` a `User-Agent`/`Accept-Encoding`, WebSocket
y vídeo nativo. Freedom no aplica CSP, así que quitar esa cabecera no cambia nada.

## 2. Semántica (la de Chrome)

**`urlFilter`.** `*` = cualquier secuencia; `|` al principio = inicio de la URL, al final =
fin; `||` al principio = inicio del host o justo tras un `.` del host; `^` = un carácter
separador (todo salvo letra, dígito, `_ - . %`) o el fin de la URL. Sin `|` es una
subcadena. Insensible a mayúsculas salvo `isUrlFilterCaseSensitive: true`.

**Dominios.** `d` en una lista casa con el host `d` y con todo subdominio suyo. Las listas
`excluded*` ganan. El iniciador es el **documento** que pide (la página o el iframe); una
petición sin iniciador no casa con `initiatorDomains` y sí con `excludedInitiatorDomains`.

**`domainType`.** `firstParty` si el sitio (eTLD+1) del pedido y el del iniciador coinciden;
`thirdParty` si no. Sin iniciador: `firstParty`.

**Tipos.** `rqm_dest` → tipo DNR: documento `main_frame`, iframe `sub_frame`, hoja
`stylesheet`, script/módulo/worker `script`, imagen `image`, fuente `font`, medio `media`,
`fetch`/XHR `xmlhttprequest`, beacon `ping`, WebSocket `websocket`, el resto `other`. Sin
`resourceTypes` la regla NO casa con `main_frame` (Chrome: `excludedResourceTypes`
implícito).

**Decisión de una extensión.** Entre las reglas que casan gana la de mayor `priority`; a
igual prioridad `allow` = `allowAllRequests` > `block` > `upgradeScheme` > `redirect`.
`allowAllRequests` casa con el documento (`main_frame` o `sub_frame`) y deja pasar todo lo
que ese documento pida si su prioridad ≥ la de la regla ganadora del subrecurso.

**Varias extensiones.** Cada una decide sola; si cualquiera bloquea, se bloquea (falla
cerrado hacia la privacidad). Si ninguna bloquea y alguna redirige, gana la primera
extensión en orden de carga.

**Efecto.** `block` ⇒ la petición no sale (igual que `hostblock`). `allow` solo anula las
reglas de su propia extensión: nunca saca a un host de la lista negra del usuario.
`upgradeScheme` no cambia nada (los subrecursos ya son https). `redirect.extensionPath` ⇒
el padre sirve ese archivo del paquete de la extensión (200, `Content-Type` por extensión
de archivo) sin tocar la red; si el archivo no existe, se bloquea.

## 3. Tabla Dado-Cuando-Entonces

| Dado | Cuando | Entonces |
| :-- | :-- | :-- |
| regla `block` con `urlFilter: "||ads.example^"` | subrecurso `https://x.ads.example/a.js` | bloqueado |
| la misma regla | `https://ads.example.org/` | pasa (`^` exige separador) |
| `block` con `requestDomains: ["t.test"]` | `https://a.t.test/p.png` | bloqueado |
| + `allow` prioridad 2 con `initiatorDomains: ["good.test"]` | el mismo pedido desde `good.test` | pasa |
| `block` con `domainType: thirdParty` | `t.test` pedido por `t.test` | pasa |
| `block` sin `resourceTypes` | navegación del usuario (`main_frame`) a ese host | pasa |
| `allowAllRequests` sobre `||safe.test^` (`main_frame`) | subrecurso bloqueado pedido por `safe.test` | pasa |
| `redirect` a `/war/noop.js` | script que casa | el padre sirve el archivo; la red no se toca |
| regla con `regexFilter` | carga | la regla se descarta, las demás siguen |
| conjunto con JSON roto o permiso ausente | carga | ese conjunto se ignora entero |
| URL de más de `DNR_MAX_URL` bytes | decisión | se evalúa sobre la URL entera (sin truncar); el coste está acotado por el algoritmo |

## 4. Cotas y coste

- Archivo de reglas ≤ `WXS_MAX_RULES_FILE` (16 MiB), JSON con `JSL_LARGE`.
- ≤ `DNR_MAX_RULES` (330 000, el tope global estático de Chrome) reglas por motor;
  `urlFilter` ≤ 2048 bytes; ≤ `DNR_MAX_DOMAIN_ENTRIES` (4 M) entradas de dominio en total.
- Índices: por dominio pedido (sufijos del host), por dominio iniciador y por *token* del
  `urlFilter` (la secuencia alfanumérica más larga acotada por separadores o anclas en el
  patrón; se busca contra las secuencias completas de la URL). Lo que no se puede indexar
  va a una lista genérica que se recorre siempre. Las listas de dominios de cada regla se
  ordenan al cargar (búsqueda binaria).
- `urlFilter` se compara con el algoritmo de comodín con retroceso único: O(|url|·|patrón|)
  en el peor caso, nunca exponencial.

## 4b. Verificado

- `test_dnr` (8; rojo comprobado con mutantes: ancla de dominio, `main_frame` implícito,
  `allowAllRequests`, `^` al final, token cortado, iniciador excluido, combinación entre
  extensiones), `test_webext` (`test_store_network_rules`: permiso, conjunto desactivado,
  redirección servida del paquete), `test_json_lite` (`JSL_LARGE`, iteración O(1)).
- uBlock Origin Lite 2026.1214.1444 (`.xpi` firmado oficial): 18 827 de 19 135 reglas de los
  seis conjuntos activos (las 308 fuera son 257 `redirect.transform` y 51 `modifyHeaders`);
  carga 56 ms, **~10 µs por decisión**. Hallazgo: un `|` en medio del filtro es literal
  (EasyList `/addyn|*;adtech;`), no un error.
- slashdot.org (allow∩js, donde la lista negra propia se aparta por doctrina) en la ventana
  real (weston) y en headless: 6 rastreadores/anuncios bloqueados (`j.6sc.co`,
  `io.narrative.io`, `analytics.slashdotmedia.com`, `acdn.adnxs.com`,
  `a.fsdn.com/.../admanager.js`, `asg_embed.js`) y `ga.js` sustituido por el de uBOL; la
  página se pinta igual.

- `main_frame`: una regla que bloquea (o redirige: Freedom aún no sirve páginas de extensión)
  la navegación del usuario la detiene en `prepare_fetch` con una página de error que nombra
  la extensión y la regla (ventana real) y en el fetcher headless (`EXIT_ERROR`).

**Verificado (tanda 154).** Con las cuatro formas de `redirect`, la lista de parámetros de seguimiento de uBOL
(`adguard-spyware-url`) carga entera (2182 de 2182; antes 63) y las 257 `transform` de `ublock-filters` también.
Ventana real, uBOL recién instalado: `httpbin.org/anything?…&fbclid=f&gclid=g&msclkid=h&keep=1` llega al
servidor sin esos tres parámetros.

**Verificado (tanda 136).** uBOL valida sus ~600 expresiones con `isRegexSupported` y las añade
como reglas dinámicas: acepta 591 de 597 (las 3 expresiones rechazadas también las rechaza RE2:
`\i`, `{1300,}`). Ventana real: la regla 116 (`^https?:\/\/.*\/easylist\/[0-9]{5}`) bloquea
`lobste.rs/easylist/12345.png` y deja pasar `…/1234.png`. ~19 µs por decisión con todas las reglas
regex de uBOL (prefiltro por literales obligatorios).

## 5. Garantías

- Puro y sin I/O (`dnr.c`); el padre lo consulta en el único punto donde ya decide
  `hostblock` (`gui_sub_prepare`, el fetcher headless, iframes y WebSocket por el mismo
  camino). El worker no ve las reglas.
- Una extensión no gana capacidades: solo puede quitar peticiones o sustituir su cuerpo por
  un archivo propio. Nunca añade una petición ni cambia su destino de red.
- Fuzzeado (`fuzz-dnr`): parser de reglas + decisión con oráculo de referencia (matcher
  recursivo por programación dinámica sobre `urlFilter`, decisión por fuerza bruta sobre
  todas las reglas sin índices).

**Verificado (tanda 133).** `test_webext` `test_store_network_rules`: id desconocido ⇒ -1 sin cambio;
`b` activo/`a` inactivo, bloqueo y redirección dinámicos, cuerpo viejo conservado, extensión sin
permiso sin reglas, vuelta a cero (rojo con el mutante «no intercambia el motor»). Ventana real
(weston): una extensión cuyo fondo añade `||fsdn.com^` (imágenes) con `updateDynamicRules` quita el
logo de slashdot y el icono del artículo; sin la extensión se ven.
