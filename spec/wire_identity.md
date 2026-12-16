# wire_identity — la conexión dice lo mismo que el `User-Agent` (`wid_`, `wtl_`)

## 1. Problema

El `User-Agent` y `navigator.userAgent` dicen **Firefox 153** (`FP_USER_AGENT`, doctrina «identidad
de red = identidad anti-fingerprinting»). Hasta la tanda 127 la conexión decía otra cosa:

| Capa | Freedom (antes) | Firefox 153.5 (medido en este host, `tls.peet.ws`) |
| :-- | :-- | :-- |
| Suites TLS | 90 (OpenSSL por defecto: DH_anon, ARIA, CAMELLIA, CCM…) | 16 |
| Extensiones | `…22,49,21` (EtM, post-handshake auth, padding); sin 5/18/28/34/35/65037 | 17 |
| Grupos | `4588,29,23,24` | `4588,29,23,24,25,256,257` (key shares 4588+29+23) |
| `signature_algorithms` | 29 (ML-DSA, ed25519, brainpool, pss_pss…) | 11 |
| HTTP/2 Akamai | `3:100;4:65536;2:0\|1048510465\|0\|m,s,a,p` (nghttp2/curl) | `1:65536;2:0;4:131072;5:16384\|12517377\|0\|m,p,a,s` |
| Cabeceras h2 | `ua, accept-encoding, accept, …` sin `te` | `ua, accept, accept-language, accept-encoding, …, priority, te: trailers` |

Un `User-Agent` de navegador sobre un `ClientHello` de biblioteca es la señal de bot más barata que
existe (JA4/Akamai), y además una huella **única** (Zero Knowledge: Freedom debe confundirse con la
multitud de Firefox, no destacar). Firefox 153 **ya** ofrece `X25519MLKEM768`: imitarlo no cuesta PQ.

## 2. Contrato

### 2.1 TLS (`wtl_apply`, `src/wire_tls.c`; lado confiable, `CURLOPT_SSL_CTX_FUNCTION`)

Toda conexión que configura `sf_setup_handle` (GET, POST, WebSocket) recibe el perfil Firefox:

- Suites TLS 1.3 `WID_TLS13_CIPHERS`; TLS 1.2 `WID_TLS12_CIPHERS` (las 13 de Firefox, en su orden).
- Grupos `WID_GROUPS` = `*X25519MLKEM768:*X25519:*P-256:P-384:P-521:ffdhe2048:ffdhe3072` (`*` = key
  share). **El híbrido PQ sigue primero y con key share.**
- `signature_algorithms` `WID_SIGALGS` (las 11 de Firefox). Bajo `SF_POLICY_STRICT_PQ` se anteponen
  `WID_SIGALGS_PQ` (ML-DSA), porque esa política exige firma PQ y sin anunciarla nunca llegaría.
- `supported_versions` 1.3 **y** 1.2 siempre (como Firefox). La versión negociada se sigue juzgando en
  `PREREQFUNCTION` **antes** de enviar la petición (también en WebSocket, que antes no lo hacía):
  ofrecer 1.2 no envía un solo byte de petición por una conexión 1.2 bajo una política que exige 1.3.
  TLS 1.3 protege contra la degradación (centinela en `ServerHello.random`).
- Sin `padding`(21), `encrypt_then_mac`(22), `post_handshake_auth`(49). Con `session_ticket`(35)
  vacío (no se guarda ninguna sesión: la caché de sesiones de curl sigue apagada, sin reanudación =
  sin enlace entre conexiones), `status_request`(5), `signed_certificate_timestamp`(18, modo
  permisivo: se piden los SCT, no se exige nada nuevo), `record_size_limit`(28) = 16385,
  `delegated_credentials`(34) y GREASE de ECH (65037).
- `record_size_limit` del servidor (EncryptedExtensions): se respeta (`SSL_set_max_send_fragment`
  a `limite − 1`). Un límite < 513 o > 16385, o mal formado ⇒ alerta (falla cerrado).
- ECH GREASE: `outer`, HKDF-SHA256/AES-128-GCM, `config_id` y `enc` (32) aleatorios, carga de
  `WID_ECH_PAYLOAD` bytes aleatorios. Los `retry_configs` del servidor se ignoran (RFC 9849 §6.2:
  un cliente GREASE no los usa).
- **Credencial delegada servida** (el servidor la mete en la entrada del certificado hoja): OpenSSL
  no sabe verificarla, así que el handshake se aborta (alerta) y `sf_perform` **reintenta una vez
  sin anunciar la extensión 34**. Es seguro: un handshake abortado no envió petición. La
  autenticidad nunca se relaja: o se verifica la cadena entera, o no hay conexión.

### 2.2 HTTP/2 (`src/wire_h2.c`; interposición de tres símbolos de nghttp2)

libcurl no expone SETTINGS ni el orden de pseudo-cabeceras. El ejecutable define con visibilidad
por defecto tres símbolos que libcurl importa de nghttp2 y llama al real con `dlsym(RTLD_NEXT)`:

| Símbolo | Cambio |
| :-- | :-- |
| `nghttp2_submit_settings` | se envía `wid_h2_settings()`: HEADER_TABLE_SIZE 65536, ENABLE_PUSH 0, INITIAL_WINDOW_SIZE 131072, MAX_FRAME_SIZE 16384 (push sigue apagado) |
| `nghttp2_session_set_local_window_size` | ventana de la **conexión** (stream 0) = `WID_H2_CONN_WINDOW` (WINDOW_UPDATE 12517377); las de stream no cambian |
| `nghttp2_submit_request` | `wid_h2_order` reordena las cabeceras al orden de Firefox y añade `te: trailers` |

nghttp2 lleva la cuenta de las ventanas con lo que realmente se envió, así que el control de flujo
sigue consistente. Si `dlsym` no encuentra el real ⇒ error de nghttp2 (falla cerrado, no envía).

### 2.3 Funciones puras (`include/wire_identity.h`)

- `size_t wid_h2_settings(wid_h2_setting *out, size_t cap)` → 4, o 0 si `cap < 4` / `out == NULL`.
- `int wid_h2_rank(const uint8_t *name, size_t len)` → rango del orden de Firefox; desconocida =
  `WID_RANK_OTHER` (entre `content-length` y `origin`, estable).
- `size_t wid_h2_order(const wid_h2_hdr *in, size_t n, wid_h2_hdr *out, size_t cap)` → permutación
  estable por rango; quita todo `te` de entrada y añade `te: trailers` al final. 0 si no cabe
  (`cap < n + 1`), `in`/`out` NULL con `n > 0`, o desbordamiento. Nunca copia bytes de nombre/valor:
  solo punteros.
- `int wid_rsl_parse(const uint8_t *in, size_t len, unsigned *fragment)` → 1 y el tamaño máximo de
  fragmento a enviar si `len == 2` y `513 ≤ valor ≤ 16385`; si no, 0.
- `size_t wid_ech_grease(const uint8_t *rnd, size_t rnd_len, uint8_t *out, size_t cap)` → extensión
  ECH GREASE construida con `rnd` (≥ `WID_ECH_RANDOM` bytes); 0 si no alcanza.

## 3. Errores

| Entrada | Resultado |
| :-- | :-- |
| `wid_h2_order` con `cap < n+1` o `n > WID_H2_MAX_HDRS` | 0 ⇒ el interpositor devuelve `NGHTTP2_ERR_NOMEM` |
| `record_size_limit` del servidor inválido | alerta `illegal_parameter`, handshake abortado |
| credencial delegada servida | alerta; un único reintento sin ext 34 |
| `dlsym` del real NULL | `NGHTTP2_ERR_INVALID_STATE` (no se envía nada) |

## 4. Garantías de seguridad

- PQ intacto: `X25519MLKEM768` primero y con key share; `sf_check_group_is_pq` decide igual.
- Ninguna garantía de autenticidad cambia (VERIFYPEER, `sf_enforce_policy`, SHA-1 en la cadena fatal).
- Las suites TLS 1.2 estáticas/CBC de Firefox solo se pueden negociar donde TLS 1.2 ya se acepta
  (`SF_POLICY_ALLOWLISTED_INSECURE`), cuya lista antes era la de OpenSSL (más larga y peor).
- La interposición es sobre la salida propia (lo que curl va a enviar), no sobre contenido remoto.

## 5. Fuera de alcance (medido, abierto)

- **Orden de extensiones (JA3):** OpenSSL lo fija; JA4 lo ordena y coincide salvo el hash de
  extensiones si falta alguna. `compress_certificate` sin `brotli` (OpenSSL de Debian sin brotli).
- `HEADERS` con bandera de prioridad (peso 42): nghttp2 ≥ 1.61 ya no envía prioridades RFC 7540.
- Huella HTTP/1.1 (orden de cabeceras): no se toca.
- Validación real de SCT (CT): hoy permisiva.

## 6. Dado-Cuando-Entonces

- **Dado** una petición cualquiera **cuando** sale **entonces** `tls.peet.ws` ve JA4
  `t13d1617h2_86a278354501_…` y Akamai `1:65536;2:0;4:131072;5:16384|12517377|0|m,p,a,s`.
- **Dado** un servidor solo TLS 1.2 fuera del allowlist **cuando** se navega **entonces**
  `SF_ERR_TLS_VERSION` y `request_sent == 0`.
- **Dado** cabeceras `[:method,:scheme,:authority,:path,user-agent,accept-encoding,accept,x-a]`
  **cuando** `wid_h2_order` **entonces** `[:method,:path,:authority,:scheme,user-agent,accept,
  accept-encoding,x-a,te]`.
