# Especificación: `secure_fetch`

> Hito 1 — Núcleo de Red y Criptografía. Estado: **VERDE + INTEGRACIÓN CERRADA**.
> Metodología: SDD + TDD. Esta spec es el contrato; `tests/test_secure_fetch.c` (24 tests,
> ASan/UBSan limpio) cubre los validadores puros y `tests/itest_secure_fetch.c` (`make itest`)
> ejerce la ruta de red real contra un endpoint que negocia `X25519MLKEM768` (Cloudflare).

## 1. Propósito

`secure_fetch` realiza una petición HTTPS GET bajo garantías criptográficas estrictas y
post-cuánticas. Es el único punto de salida a la red del navegador: ningún otro módulo abre
sockets. Implementa el principio *Secure by Default* — la configuración insegura no es
representable en la API.

## 2. Decisión de stack (corrección 2026)

OpenSSL **3.5+** expone PQC de forma **nativa** en el `default` provider. Verificado en este
host (OpenSSL 3.6.2):

- Grupos KE: `X25519MLKEM768`, `MLKEM768`, `SecP256r1MLKEM768`, … (`@ default`).
- Firmas: `ML-DSA-44/65/87`, familia `SLH-DSA` completa (`@ default`).
- `curl 8.19.0` enlaza contra este mismo OpenSSL.

**Consecuencia:** se elimina la dependencia de `liboqs` + `oqsprovider` del plan original.
Menos superficie de ataque, una dependencia menos que auditar. El transporte es
`libcurl` (HTTPS estricto) sobre `OpenSSL 3.6.2`.

## 3. Política de aplicación PQC (por niveles)

| Política | Key Exchange | Firma de la cadena de certificados |
| :-- | :-- | :-- |
| `SF_POLICY_PQ_HYBRID_KE` *(por defecto)* | **Exige** grupo PQ-híbrido | Validación PKI clásica completa; firma PQ no requerida |
| `SF_POLICY_STRICT_PQ` | **Exige** grupo PQ-híbrido | **Exige además** una firma PQ (`ML-DSA`/`SLH-DSA`) en la cadena verificada |
| `SF_POLICY_PERMISSIVE` | **Exige** grupo PQ-híbrido | Permite primitivas débiles (RSA 2048, SHA-1) como **override explícito del usuario** |
| `SF_POLICY_ALLOW_CLASSICAL_KE` | **Acepta** KE clásico (no-PQ) | Validación PKI clásica completa (igual que el defecto; **no** se relaja el cert) |
| `SF_POLICY_ALLOWLISTED_INSECURE` | **Acepta** KE clásico; **mínimo TLS 1.2** | Permite primitivas débiles-pero-válidas (RSA 2048, SHA-1); la cadena se **sigue autenticando** (VERIFYPEER) |

`SF_POLICY_ALLOWLISTED_INSECURE` es el **override de soberanía por host**: el usuario pone un host en
`allow.conf` y el orquestador, si el intento estricto falla, reintenta con esta política. Baja el piso
de TLS a **1.2** (1.3 sigue siendo el techo, así que se prefiere), acepta KE clásico y certs débiles
pero **válidos**. Lo que **no** se relaja es la autenticidad: `CURLOPT_SSL_VERIFYPEER` sigue activo, así
que se llega al sitio real sobre cripto vieja, nunca a un impostor. Por debajo de TLS 1.2 se rechaza
(`SF_ERR_TLS_VERSION`). El orquestador **debe** avisar (toast). Es el caso de sitios solo-TLS-1.2 como
Hacker News: secure by default, pero el usuario es soberano sobre sus propios hosts (no es dictadura).

`SF_POLICY_ALLOW_CLASSICAL_KE` es el **fallback de navegabilidad**: cuando un host no puede negociar
un KE híbrido PQ, el defecto devuelve `SF_ERR_KEM_NOT_PQ` (status 4) y, en vez de detener la
navegación, el orquestador reintenta con esta política, que mantiene TLS 1.3 y la validación completa
del certificado y **solo** relaja la exigencia PQ del intercambio de claves. El orquestador **debe**
avisar al usuario del *downgrade* (toast). Decisión del dueño que se desvía conscientemente del
Principio 5 para que el navegador sea usable en la web no-PQ de 2026; nunca se aplica en silencio.

> Para que un host no-PQ produzca un `SF_ERR_KEM_NOT_PQ` *limpio* (en vez de un fallo opaco de
> handshake), el cliente ofrece grupos clásicos además del híbrido: `SF_DEFAULT_KEX_GROUPS =
> "X25519MLKEM768:X25519:secp256r1:secp384r1"` (PQ preferido; secp384r1 porque hay servidores, p. ej. justpaste.it con la cadena P-384 de 2026, que no aceptan otro grupo clásico). Ofrecer un grupo clásico no debilita las
> políticas estrictas: un grupo *negociado* clásico sigue siendo rechazado por `sf_check_group_is_pq`.

Justificación: el KE híbrido es desplegable hoy y es lo que neutraliza *Harvest-Now,
Decrypt-Later*. Las firmas PQC aún no existen en la Web PKI pública en 2026; exigirlas por
defecto rompería la conectividad. `STRICT_PQ` queda disponible para entornos controlados
(infra propia, redes cerradas) donde el extremo sí presenta certificados PQ.

En **ambas** políticas seguras (`PQ_HYBRID_KE` y `STRICT_PQ`) se rechazan primitivas débiles.
El rechazo **RSA < 3072** se aplica al **certificado de sitio (end-entity / leaf)**: es la
clave que el operador del sitio controla y la que autentica la sesión. Los intermedios de CA
con RSA 2048 son universales en la Web PKI pública de 2026 (Google "WR2", Let's Encrypt
R10/R11, …) y quedan fuera del control del sitio, por lo que **no** se les exige RSA ≥ 3072;
exigirlo bloquearía la práctica totalidad de la web pública sin beneficio real de seguridad
(la confidencialidad frente a *Harvest-Now-Decrypt-Later* la aporta el KE híbrido, no la firma
de la CA). En cambio **SHA-1 es fatal en cualquier posición de la cadena**: una firma SHA-1 es
un riesgo de falsificación real. `SF_POLICY_PERMISSIVE` mantiene los requisitos de TLS 1.3 y KE
híbrido, pero relaja la política de firma para que un usuario informado pueda añadir una
excepción por host (actualmente en sesión; persistencia mediante `local_store` planificada).

## 4. Contrato de la API

Definida en `include/secure_fetch.h`. Resumen:

```c
sf_config   sf_config_default(void);
const char *sf_user_agent_or_default(const char *ua); /* ua/""=>SF_DEFAULT_USER_AGENT, puro */

/* Validadores puros (sin I/O) — superficie principal de pruebas unitarias. */
sf_status sf_validate_url(const char *url);
sf_status sf_check_tls_version(const char *negotiated_version);
sf_status sf_check_group_is_pq(const char *negotiated_group);
sf_status sf_check_chain_policy(const sf_chain_info *chain, sf_policy policy);

/* Redirecciones — lógica pura (sin I/O), también verificable directamente. */
int       sf_is_redirect_code(long http_code);
sf_status sf_parse_location_header(const char *header_line, char *out, size_t outsz);
sf_status sf_resolve_redirect(const char *base_url, const char *location,
                              char *out, size_t outsz);

/* Orquestadores con I/O. GET y POST comparten un único motor (sf_perform) que aplica
 * IDÉNTICA la política TLS/PQ/cadena: el método no cambia cómo se juzga la conexión. */
sf_status sf_get(const char *url, const sf_config *cfg, sf_response *out);
sf_status sf_get_follow(const char *url, const sf_config *cfg, sf_response *out,
                        int max_redirects);
sf_status sf_post(const char *url, const sf_config *cfg,
                  const void *body, size_t body_len, const char *content_type,
                  sf_response *out);
void      sf_response_free(sf_response *resp);
```

**Identidad de red normalizada (anti-fingerprinting).** `SF_DEFAULT_USER_AGENT` **es** la identidad
anti-fingerprinting (`FP_USER_AGENT` de `[[anti_fp]]`): una cadena común de **Firefox/Linux**, no
`"Freedom/0.1"`. El antiguo `"Freedom/0.1"` quedó degradado a mera marca de producto y **nunca** se
envía por la red — una UA con `"Freedom"` es una huella única y dispara la detección de bots (rompe
Google, Cloudflare, etc.). `sf_config.user_agent` (NULL o `""` ⇒ el default) fija la cabecera; lo
resuelve la función pura `sf_user_agent_or_default` (un único sitio probado). El usuario puede
sobrescribirla por sesión en el menú. Como ahora el default de red **coincide** con
`navigator.userAgent`, la identidad on-the-wire y la visible por JS son la misma (la discrepancia
era en sí misma huella). Además, **toda** petición (GET y POST) envía un `Accept-Language`
normalizado (`FP_ACCEPT_LANGUAGE_HEADER`, `"en-US,en;q=0.9"`): omitirlo es señal, y el locale real
del sistema no debe filtrarse.

**Proxy de anonimato (Tor/I2P, a nivel de socket).** `sf_config.proxy_type` +
`sf_config.proxy_address` enrutan la petición por un proxy local (Principio 3). `SF_PROXY_NONE`
(defecto) = conexión directa; `SF_PROXY_SOCKS5H` = SOCKS5 con **DNS remoto** (Tor: sin fuga de DNS,
resuelve `.onion`); `SF_PROXY_HTTP` = proxy HTTP (I2P). `secure_fetch` solo **aplica** el proxy
(`CURLOPT_PROXY`/`CURLOPT_PROXYTYPE`); **quién** lo elige es el módulo puro `[[net_realm]]` en el
orquestador (clasifica el realm, decide la ruta, falla cerrado). Con un proxy fijado, libcurl nunca
lo evita: no hay fallback directo que desanonimice. La política TLS/PQ/cadena es **idéntica** con o
sin proxy (https-only y TLS 1.3 también para `.onion`). Para un request overlay http
(`allow_overlay_http`, p. ej. un eepsite `.i2p`) la política TLS se omite (no hay TLS; el overlay da
la seguridad) y los redirects se resuelven en esquema http (reusando el resolver https mapeando
http↔https); un salto explícito a `https` se rechaza (un eepsite no debe sacarte del overlay a
clearnet: fail-closed).

**POST (`sf_post`).** Envía `body` (`body_len` bytes) con `content_type` (NULL ⇒
`application/x-www-form-urlencoded`). Reusa el mismo `sf_perform` que `sf_get`, así que exige TLS 1.3
+ KE híbrido PQ + política de cadena igual que un GET (Zero Trust: un POST inseguro **no es
representable**; el esquema se valida antes de abrir socket). No sigue redirecciones (el llamante
inspecciona `http_code`/`location` y decide). `body == NULL` con `body_len != 0` ⇒ `SF_ERR_NULL_ARG`.
El plan de envío lo construye el módulo puro `form` (`spec/form.md`).

Diseño orientado a prueba: la lógica de seguridad vive en **funciones puras** sin red,
verificables directamente. `sf_get` solo orquesta: configura el transporte, ejecuta la
petición e invoca a los validadores sobre el estado negociado.

### Entradas

- `url`: cadena NUL-terminada. **Debe** comenzar por `https://`. Se rechaza todo lo demás
  (`http`, `file`, `data`, `javascript`, `ftp`, ausencia de esquema).
- `cfg`: configuración. `NULL` ⇒ se usan los valores de `sf_config_default()`
  (*secure by default*: el caso por defecto es el seguro).
- `out`: estructura de salida propiedad del llamante; el contenido lo asigna la función.

### Salidas

`sf_response`:
- `status`: resultado (ver tabla §5).
- `http_code`: código HTTP si hubo respuesta.
- `tls_version`: p. ej. `"TLSv1.3"` (propiedad de la struct).
- `negotiated_group`: p. ej. `"X25519MLKEM768"` (propiedad de la struct). **Captura
  (2026-07):** el nombre sale de `SSL_get0_group_name` (OpenSSL ≥3.2) con fallback a
  `SSL_get_negotiated_group`+`OBJ_nid2sn`. El camino por NID **no puede nombrar** los
  híbridos PQ del provider (en OpenSSL 3.6 `X25519MLKEM768` no tiene NID en la base
  OBJ): con solo-NID, cada handshake híbrido quedaba sin nombre y la política lo
  rechazaba con `SF_ERR_KEM_NOT_PQ` — exactamente los sitios que hacen TLS bien
  (google.com, example.com). Fail-closed se mantiene: sin nombre ⇒ rechazo.
- `body` / `body_len`: cuerpo acotado por `max_body_bytes`; `body` lleva NUL final por
  conveniencia (`body_len` no lo cuenta).
- `location`: valor crudo de la cabecera `Location` si la respuesta la trae (propiedad de la
  struct); `NULL` si no hubo. Es un **dato con procedencia**, nunca una instrucción: no se
  sigue automáticamente dentro de `sf_get`.
- `content_type`: valor de la cabecera `Content-Type` (p. ej. `"text/html; charset=utf-8"`),
  vía `CURLINFO_CONTENT_TYPE`; `NULL` si el servidor la omitió. Lo consume la decisión pura
  **render-vs-download** (`download`); nunca se confía para ejecutar.
- `content_disposition`: valor crudo de la cabecera `Content-Disposition` (capturado en el
  `header_cb`), o `NULL`. Es **contenido hostil con procedencia**: su `filename` se sanea
  fail-closed antes de cualquier uso en disco (ver `spec/download.md`).

Ambos campos son additivos (solo lectura de cabeceras de respuesta): no cambian ninguna
decisión de TLS/PQ/cadena. En `sf_get_follow`, cada hop intermedio se libera con
`sf_response_free`; el del hop final sobrevive, así que `content_type`/`content_disposition`
reflejan la respuesta que produjo el cuerpo.

`sf_response_free` libera y pone a cero todos los punteros. Es **idempotente** y seguro
sobre una struct inicializada a cero o liberada dos veces.

## 5. Tabla de errores (garantías)

| Código | Condición |
| :-- | :-- |
| `SF_OK` | Petición completada bajo todas las garantías de la política activa. |
| `SF_ERR_NULL_ARG` | `url == NULL` o `out == NULL`. |
| `SF_ERR_INVALID_URL` | URL ausente, malformada, o esquema distinto de `https`. |
| `SF_ERR_TLS_VERSION` | Protocolo negociado por debajo de TLS 1.3. |
| `SF_ERR_KEM_NOT_PQ` | Grupo KE negociado no es PQ-híbrido (clásico puro **o** PQ puro). |
| `SF_ERR_WEAK_ALGO` | Certificado de sitio (leaf) con RSA < 3072, **o** algún certificado de la cadena firmado con SHA-1. |
| `SF_ERR_CERT_INVALID` | La verificación de la cadena de certificados falló: caducado, de otro nombre o de una autoridad desconocida. El mensaje no ofrece `allow.conf`, que no lo relaja. |
| `SF_ERR_HANDSHAKE` | No se llegó a acordar una conexión cifrada (versión o cifrado sin nada en común, o el servidor cortó). No dice nada del certificado. Añadido al final del enum. |
| `SF_ERR_CERT_NOT_PQ` | Política `STRICT_PQ`: ningún certificado de la cadena usa firma PQ. |
| `SF_ERR_TOO_LARGE` | Cuerpo de respuesta superó `max_body_bytes`. |
| `SF_ERR_NETWORK` | Fallo de transporte con el TCP ya establecido (lectura / escritura / timeout tras conectar). |
| `SF_ERR_UNREACHABLE` | No hubo transporte: el nombre no resolvió, la conexión se rehusó o el TCP no llegó a establecerse antes del timeout (§6septies). |
| `SF_ERR_CERT_REVOKED` | El propio servidor grapa la prueba de que su certificado está revocado (`spec/cert_status.md`). Nunca se relaja ni se reintenta, como los dos siguientes. |
| `SF_ERR_CERT_UNPROVEN` | El certificado exige una prueba grapada y no llegó una válida (`spec/cert_status.md`). |
| `SF_ERR_CERT_HIDDEN` | Una autoridad pública firmó el certificado y los registros públicos no lo avalan (`spec/cert_log.md`). |
| `SF_ERR_OOM` | Fallo de asignación de memoria. |
| `SF_ERR_TOO_MANY_REDIRECTS` | `sf_get_follow` superó `max_redirects` saltos. |
| `SF_ERR_INTERNAL` | El transporte devolvió un estado inesperado. |
| `SF_ERR_PRIVATE_NET` | Contenido remoto (página o salto de redirección) pidió una dirección privada/loopback (`spec/net_guard.md`). Añadido al final del enum: los códigos anteriores conservan su valor. |

## 6. Semántica de los validadores puros

- `sf_validate_url`: `NULL` ⇒ `SF_ERR_INVALID_URL`. Solo se acepta el prefijo `https://`
  (case-insensitive) seguido de al menos un carácter de host. Cualquier otro esquema ⇒
  `SF_ERR_INVALID_URL`.
- `sf_check_tls_version`: acepta exactamente `"TLSv1.3"`. `"TLSv1.2"`, versiones inferiores,
  `NULL` o cadena no reconocida ⇒ `SF_ERR_TLS_VERSION`.
- `sf_check_group_is_pq`: acepta solo grupos **híbridos** que combinan KEM clásico + ML-KEM
  (`X25519MLKEM768`, `SecP256r1MLKEM768`, `X448MLKEM1024`, `SecP384r1MLKEM1024`). Rechaza
  clásicos puros (`x25519`, `secp256r1`) **y** PQ puros (`MLKEM768`) ⇒ `SF_ERR_KEM_NOT_PQ`.
  Rechazar el PQ puro es deliberado: si ML-KEM cayera, el componente clásico debe resistir.
- `sf_check_chain_policy`: aplica los rechazos de primitiva débil en toda política — SHA-1
  (en cualquier cert de la cadena) y RSA < 3072 (`chain->rsa_bits`, que `inspect_chain` rellena
  solo con la clave del leaf); en `STRICT_PQ` exige además firma PQ en la cadena.
- `sf_is_redirect_code`: devuelve 1 para 301, 302, 303, 307 y 308; 0 en cualquier otro caso.
- `sf_parse_location_header`: extrae el valor de una línea de cabecera `Location` (nombre
  case-insensitive, espacios iniciales y `CR`/`LF` finales recortados). `SF_OK` solo si la
  línea es una cabecera `Location` con valor no vacío que cabe en `out`; en otro caso
  `SF_ERR_INVALID_URL`.
- `sf_resolve_redirect`: resuelve un destino de redirección contra la URL base y **siempre**
  produce una URL `https://` absoluta o falla (fail-closed). Casos: destino absoluto
  `https://…` (se usa tal cual); `http://…` y cualquier otro esquema (`javascript:`, `data:`,
  `ftp:`) ⇒ `SF_ERR_INVALID_URL` (rechazo de *downgrade* a texto claro y de esquemas
  peligrosos); relativo a esquema `//host/p` ⇒ `https://host/p`; ruta absoluta `/p` ⇒ origen
  de la base + `/p`; ruta relativa ⇒ directorio de la base + destino. El resultado se valida
  con `sf_validate_url` antes de devolverse.

## 6bis. Política de redirecciones (`sf_get_follow`)

Por **Zero Trust**, `sf_get` nunca sigue una redirección por sí mismo: `CURLOPT_FOLLOWLOCATION`
está desactivado. Si curl siguiera los saltos internamente, solo se capturaría el estado TLS
del primer salto y los intermedios escaparían a la política PQ/TLS. En su lugar, `sf_get`
expone el `Location` como dato y `sf_get_follow` orquesta el seguimiento:

1. Llama a `sf_get` sobre la URL actual — esto **re-aplica la política completa** (TLS 1.3,
   KE híbrido, cadena) en *cada* salto.
2. Si el código no es de redirección (`sf_is_redirect_code`) o no hay `Location`, devuelve la
   respuesta tal cual.
3. Si hay redirección, resuelve el destino con `sf_resolve_redirect` (que rechaza el
   *downgrade* a `http://` y los esquemas no `https`), libera la respuesta intermedia y repite.
4. Acota a `max_redirects` saltos (`SF_DEFAULT_MAX_REDIRECTS` = 10); excederlos ⇒
   `SF_ERR_TOO_MANY_REDIRECTS`. Esto neutraliza bucles y cadenas de redirección abusivas.

`sf_get_follow` no comparte estado entre saltos salvo la URL resuelta: cada salto es una
conexión nueva auditada de cero.

## 6ter. Jar de cookies de sesión (en memoria, Zero Knowledge)

`secure_fetch` mantiene un **jar de cookies compartido en memoria** (`CURLSH` con
`CURL_LOCK_DATA_COOKIE`; `sf_global_init`), **nunca persistido a disco** y liberado al terminar el
proceso. Toda petición HTTP (página, XHR gateado, redirecciones) envía/almacena cookies por él
automáticamente. Sobre ese jar hay tres funciones para el **puente `document.cookie`** de un host de
confianza (allow∩js; el llamador gatea):

- `sf_cookie_header_for(url, out, outsz)` — construye la vista `document.cookie` (`name=value; ...`)
  para `url` desde el jar. **Excluye cookies `HttpOnly`** (son network-only, jamás visibles a JS) y las
  expiradas. Devuelve la longitud; 0 si vacío.
- `sf_cookie_put(url, "name=value")` — inyecta una cookie que el JS de la página fijó, con alcance al
  host de `url` (como si llegara por `Set-Cookie`), para que llegue a la siguiente petición.
- `sf_cookie_line_matches(line, host, path, now, out, outsz)` — **puro**: matcher de una línea
  Netscape de `CURLINFO_COOKIELIST` (dominio con/sin punto inicial + flag de subdominios, prefijo de
  path, expiración) usado por `sf_cookie_header_for`. Testeable en aislamiento.

El worker confinado (sin red) recibe el seed vía IPC (`tab_set_cookies`/OP_LOAD) y devuelve el jar
volcado (`tab_page.set_cookies`); el orquestador hace el *foldback* con `sf_cookie_put`. Para un host
no-confiable el jar de JS queda **deshabilitado** (`document.cookie` = `''`, set no-op) — Zero
Knowledge por defecto. Ver `[[freedom-session-cookies-trusted-spa]]`.

## 6quater. WebSocket (`sf_ws_*`, plan B5, 2026-09-30)

El padre confiable abre el WebSocket de una página allow∩js; el worker nunca toca el socket.
La conexión pasa por **exactamente la misma** configuración que una petición https
(`sf_setup_handle`, compartida con `sf_perform`): TLS 1.3 mínimo (1.2 bajo la allowlist),
grupos KE híbridos, `VERIFYPEER`/`VERIFYHOST`, proxy del realm (Tor/I2P), UA e identidad
anti-fp. Tras el handshake de upgrade (`CURLOPT_CONNECT_ONLY` = 2) se toma la misma
instantánea TLS y se aplica `sf_enforce_policy`; si falla, se cierra antes de entregar nada.

```c
sf_status sf_ws_url_check(const char *url);           /* puro */
sf_status sf_ws_open(const char *url, const sf_config *cfg, sf_ws **out);
sf_status sf_ws_send(sf_ws *ws, const void *data, size_t len, int binary);
sf_status sf_ws_recv(sf_ws *ws, void *buf, size_t cap, size_t *got, int *flags); /* no bloquea */
int       sf_ws_fd(const sf_ws *ws);                   /* para poll(); -1 si no hay */
void      sf_ws_close(sf_ws *ws);                      /* idempotente sobre NULL */
```

- `sf_ws_url_check`: solo `wss://` con una autoridad que `sf_validate_url` aceptaría como
  `https://` (mismo validador: se reescribe el esquema y se valida). `ws://` se rechaza
  (`SF_ERR_INVALID_URL`): un WebSocket en claro es un downgrade.
- Un mensaje entrante mayor que `SF_WS_MAX_MESSAGE` (1 MiB) cierra la conexión
  (`SF_ERR_TOO_LARGE`): cota anti-DoS de memoria del padre.
- `sf_ws_recv` devuelve `SF_OK` con `*got == 0` cuando no hay datos todavía.
- **Verificación:** la parte pura se prueba en `test_secure_fetch`; el handshake real necesita un
  servidor `wss://` con certificado válido y KE PQ, así que queda como **prueba de integración
  pendiente** (no se puede montar localmente sin debilitar la política).

## 6quater. Reutilización de conexiones y DNS

El `CURLSH` compartido (6ter) también comparte `CURL_LOCK_DATA_CONNECT` y `CURL_LOCK_DATA_DNS`, con
UN mutex por tipo de dato (libcurl puede tomar el lock de conexiones mientras otro handle toca cookies;
un mutex único no recursivo se bloquearía). Antes cada petición hacía `curl_easy_init`/`cleanup`: un
handshake TLS 1.3 + ML-KEM nuevo y ~10 `connect()` (DNS + happy-eyeballs) por fetch.

- **La política no se relaja:** libcurl solo reutiliza una conexión cuya configuración TLS (versión,
  curvas, cifrados, verificación) coincide, y `sf_enforce_policy` corre sobre el `SSL*` VIVO de CADA
  respuesta (`tls_capture_try` desde `CURLINFO_TLS_SSL_PTR`), así que una conexión reutilizada se juzga
  igual que una nueva.
- **Las sesiones TLS NO se comparten** (`CURL_LOCK_DATA_SSL_SESSION` queda fuera): un ticket es un
  identificador entre peticiones.
- **Hoy las conexiones no van en el `CURLSH`:** hay un *pool* por sitio en `spec/xfer_loop.md`.
- `--as-gui` llama a `sf_global_init` como la GUI (antes el arnés buscaba sin jar ni caché de
  conexiones). Medido: github.com 48 s → 28 s de pared en carga completa.

## 6quinquies. Guarda de red privada (`net_guard`, 2026-11-11)

`sf_setup_handle` instala en **todo** handle (GET, POST, WebSocket) dos callbacks que llaman a
la misma decisión pura `ng_decide` (`spec/net_guard.md`):

- `CURLOPT_OPENSOCKETFUNCTION` — sobre la dirección ya resuelta, antes de crear el socket
  (no sale ni un SYN; el socket permitido se crea con `SOCK_CLOEXEC`, nunca se hereda a un
  worker).
- `CURLOPT_PREREQFUNCTION` — sobre la IP del par de la conexión realmente usada, que cubre
  la **reutilización** del pool compartido (§6quater).

Iniciador = `redirect_from` (lo fija `sf_get_follow` a partir del segundo salto) o, si no,
`referrer_url`; ninguno = navegación del usuario. Mismo sitio = mismo host, o mismo eTLD+1
(`rp_same_site`) cuando ninguno de los dos es un literal IP. `sf_fallback_policy` no reintenta
un `SF_ERR_PRIVATE_NET`: ningún nivel de política cambia a dónde va la petición.

`sf_global_init` es idempotente: una segunda llamada reemplazaba el share (fuga + pérdida del
jar de cookies y del pool de conexiones de la sesión).

La redirección de un POST de formulario la sigue la GUI (`deliver_fetch_result` → `do_load`):
el salto que la envió viaja como `redirect_from` del nuevo fetch (`nav_redirect_from`).

**Abierto:** no hay override por host para permitir público → privado a un destino concreto;
la rama GUI de la redirección de POST está cableada pero **no ejercitada** de punta a punta
(necesita un primer salto público).

## 6sexies. Cancelación (`cancel_cb`, Detener, 2026-11-22)

`sf_config.cancel_cb(cancel_ctx)` se consulta desde el hilo de la transferencia mientras corre
(también durante connect/TLS, vía `CURLOPT_XFERINFOFUNCTION`). Un valor distinto de cero aborta la
transferencia: `SF_ERR_CANCELLED`, ningún salto de redirección más, y **ningún reintento de la
escalera de navegabilidad** (`sf_fallback_policy` devuelve 0 para `SF_ERR_CANCELLED`, también en un
host del allowlist: detener es decisión del usuario, no un fallo criptográfico; sin esto un host
del allowlist reintentaba con la política relajada). `NULL` = nunca se cancela. Se usa para el botón
Detener (`spec/browser.md` §3c): la GUI cancela cuando la generación de navegación del trabajo ya no
es la actual, así que detener corta el tráfico en vez de terminar una descarga que nadie verá.
Verificado: unitario (`sf_fallback_policy`), `make itest` contra red viva (status 14, un solo
intento con allowlist) y E2E con servidor TLS local en la ventana real (el servidor ve el cierre).

## 6septies. Host inalcanzable no se reintenta (2026-11-22)

La escalera de navegabilidad relaja **cripto**; un host al que nunca se llegó por TCP no tiene
cripto que relajar. `SF_ERR_UNREACHABLE` = resolución fallida, conexión rehusada o timeout **sin**
TCP establecido (`CURLINFO_CONNECT_TIME_T == 0`); `sf_fallback_policy` devuelve 0 para él, también
en un host del allowlist o un subrecurso de una página de confianza.

- **Dado** un subrecurso de una página allow∩js cuyo host no responde al `SYN`,
  **cuando** el intento PQ agota `SF_SUBRESOURCE_TIMEOUT_MS`, **entonces** se devuelve
  `SF_ERR_UNREACHABLE` y **no** hay un segundo intento con `SF_POLICY_ALLOWLISTED_INSECURE`.
- **Dado** un servidor que acepta el TCP pero se cuelga en el handshake (p. ej. un middlebox que
  no digiere el `ClientHello` grande de ML-KEM), **cuando** vence el timeout, **entonces** es
  `SF_ERR_NETWORK` y la escalera **sí** reintenta: ese es exactamente el caso que la escalera arregla.

Caso real: jkanime pedía un script de `cvt-s2.agl003.com` (red de anuncios con la IPv4 caída) y
el worker esperaba 8 s + 8 s del reintento, dos veces por carga: 32 de los 37 s de un episodio.

## 6octies. La política se juzga antes de enviar, y un POST enviado no se reenvía (tanda 124, 2026-12-11)

**Dado** una conexión TLS ya establecida (nueva o reutilizada del pool), **cuando** libcurl va a
enviar la petición (`CURLOPT_PREREQFUNCTION`), **entonces** `sf_enforce_policy` se aplica ahí sobre
la instantánea TLS: si falla, la petición **no sale** (`request_sent = 0`) y el fallo es el de la
política (`SF_ERR_KEM_NOT_PQ`, `SF_ERR_WEAK_ALGO`…). Antes se comprobaba al terminar: el cuerpo de
un POST y las cookies ya habían viajado por una conexión que la política rechaza. La comprobación
posterior se conserva (defensa en profundidad; con `insecure` no hay ninguna de las dos).

**Dado** un POST que falló **después** de enviarse (red caída, timeout, respuesta truncada),
**cuando** la escalera de navegabilidad (`sf_post_navigable`) buscaría el siguiente peldaño,
**entonces** no lo reenvía: `sf_may_resend(idempotente, request_sent)` (puro) solo admite un GET o
un POST que nunca salió. Un token de un solo uso (respuesta de reCAPTCHA en `/sorry`, un pago) se
gastaba dos veces. `sf_response.request_sent` lo expone también en los fallos.

Prueba: `test_post_sent_is_not_retried_by_the_ladder` (servidor TLS en proceso que corta tras leer
la petición: el servidor ve un POST, no dos). Verificado en vivo: gnu.org, kernel.org y debian.org
(KE clásico) se rechazan con `request_sent = 0` y la escalera los recupera.

## 7. Garantías de memoria

- Sin estado global mutable; reentrante.
- Toda asignación tiene un dueño único; `sf_response_free` es el único liberador y es
  idempotente.
- Ruta de error no asigna memoria de cuerpo (sin fugas en el camino de fallo).
- El cuerpo está acotado por `max_body_bytes` antes de asignarse — sin crecimiento ilimitado.
- Objetivo de auditoría: `valgrind` y `-fsanitize=address,undefined` limpios.

## 8. Matriz de pruebas (`tests/test_secure_fetch.c`)

Las tres exigencias del Hito 1 mapean así:

- **(a) Rechazo de TLS 1.2** → `sf_check_tls_version("TLSv1.2") == SF_ERR_TLS_VERSION`.
- **(b) Rechazo de cert sin validación PQC** → en `STRICT_PQ`, una cadena clásica devuelve
  `SF_ERR_CERT_NOT_PQ`; primitivas débiles (SHA-1, RSA<3072) rechazadas en toda política.
- **(c) Manejo seguro de memoria** → `sf_response_free` sobre struct a cero y doble llamada
  no fallan; argumentos `NULL` devuelven `SF_ERR_NULL_ARG` sin asignar.

Más cobertura de los validadores puros (URL, grupo KE híbrido vs. clásico/PQ-puro).

**Cierre de integración** (`tests/itest_secure_fetch.c`, `make itest`, dependiente de red):
- `http://` se rechaza antes de cualquier I/O.
- GET real bajo política por defecto ⇒ `SF_OK`, `TLSv1.3`, grupo con `MLKEM`.
- Forzando `kex_groups="x25519"` (clásico puro) ⇒ `SF_ERR_KEM_NOT_PQ`: el navegador
  rehúsa la conexión. El estado TLS negociado se captura **durante** la transferencia
  (callbacks de cabecera/cuerpo), porque `CURLINFO_TLS_SSL_PTR` solo expone el `SSL*`
  mientras la transferencia está viva; tras `curl_easy_perform` el puntero es nulo.

## 9. Fuera de alcance (de momento)

- Cookies y cabeceras de petición arbitrarias (*third-party* se bloquea a nivel de motor de
  red, ver `request_policy`).
- Reescritura de la barra de URL al destino final tras `sf_get_follow` (el orquestador GUI aún
  muestra la URL tecleada; pendiente devolver la URL final resuelta).
- Normalización completa de URL relativas con `.`/`..` y resolución de `query`/`fragment` en
  destinos relativos (se cubren los casos comunes; pendiente RFC 3986 íntegro).
- HTTP/2, HTTP/3 (el transporte los soporta; la política se fija después).
- Prueba de integración del POST en vivo: `sf_post` comparte el motor y la política con `sf_get`
  (verificado en unit tests: rechazo de no-https y de args nulos sin red); el envío real contra un
  endpoint PQ que acepte POST queda **pendiente de itest**, no presentado como verificado.
- Seguimiento de redirecciones en `sf_post` (un `303 See Other` debería re-emitirse como GET): por
  ahora el llamante inspecciona `http_code`/`location`.

## Validadores de caché y memoria persistente de redirecciones (2026-10-24)
- `sf_response` guarda (copia por valor, vacío = ausente) `etag`, `last_modified`, `cache_control`,
  `expires` y `date` de la respuesta final; un valor más largo que `SF_META_MAX` se descarta, nunca se
  trunca. `sf_header_value` es el lector puro (sin distinguir mayúsculas, recorta CR/LF).
- `sf_config.if_none_match` / `if_modified_since` envían un GET condicional (solo GET; un valor con CR o LF
  se ignora: inyección de cabeceras). Los usa `cached_fetch` contra la URL FINAL almacenada.
- `sf_rcache_set_backing(load, save, ctx)`: respaldo persistente de la memoria de 301/308. `save` oye cada
  redirección permanente recordada, `load` se consulta ante un fallo de RAM; devuelve un destino para
  VOLVER A PEDIR bajo la política completa, nada más. Los callbacks corren fuera del cerrojo.

## La URL de un documento redirigido (tanda 118, 2026-12-04)

`out->final_url` es la URL que produjo el cuerpo. `sf_document_url(pedida, final, out, cap)` (pura): 1 =
redirigido, 0 = el pedido, -1 = desconocida o no cabe, y entonces el documento se **rechaza**. Origen, permisos
(`allow.conf`/`js.conf`), cookies, `location` y la entrada del historial son los de la URL final. Antes eran
los de la pedida: una redirección abierta en un sitio de confianza prestaba su identidad a cualquier otro.

## Identidad de la petición (tanda 125, 2026-12-12)

`Accept`, `Accept-Encoding` y las cabeceras `Sec-Fetch-*`, `Origin`, `Referer` y `Priority` dependen del destino y
del iniciador: `spec/req_meta.md`. `sf_config` lleva `dest`, `nav_from`, `nav_scripted` (sin
`Sec-Fetch-User`) y `share_referrer`.
