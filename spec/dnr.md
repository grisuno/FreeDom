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
  `allowAllRequests`, `upgradeScheme`, `redirect` (solo `extensionPath`)}.
- Condición: `urlFilter`, `isUrlFilterCaseSensitive`, `requestDomains`,
  `excludedRequestDomains`, `initiatorDomains`, `excludedInitiatorDomains`, `domains` y
  `excludedDomains` (alias MV2-era de los de iniciador), `resourceTypes`,
  `excludedResourceTypes`, `requestMethods`, `excludedRequestMethods`, `domainType`.

Fuera (la regla se **descarta** al cargar, la extensión sigue): `regexFilter` (RE2 no está;
un intérprete con backtracking en el lado confiable sería un ReDoS a manos de una URL
hostil), `redirect` a `url`/`transform`/`regexSubstitution`, `modifyHeaders`, `tabIds`,
reglas dinámicas/de sesión (`updateDynamicRules`: necesitan `background`), conjuntos
activados en tiempo de ejecución (`updateEnabledRulesets`).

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

Abierto: `modifyHeaders`, `redirect.transform`/`url`, `regexFilter` (necesita un
motor lineal), reglas dinámicas y el filtrado cosmético de uBOL (lo registra su `background`
con `scripting.registerContentScripts`).

## 5. Garantías

- Puro y sin I/O (`dnr.c`); el padre lo consulta en el único punto donde ya decide
  `hostblock` (`gui_sub_prepare`, el fetcher headless, iframes y WebSocket por el mismo
  camino). El worker no ve las reglas.
- Una extensión no gana capacidades: solo puede quitar peticiones o sustituir su cuerpo por
  un archivo propio. Nunca añade una petición ni cambia su destino de red.
- Fuzzeado (`fuzz-dnr`): parser de reglas + decisión con oráculo de referencia (matcher
  recursivo por programación dinámica sobre `urlFilter`, decisión por fuerza bruta sobre
  todas las reglas sin índices).
