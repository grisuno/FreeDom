# Modelo de amenazas — Freedom

> Hito 5 — Auditoría y doctrina anti-vigilancia. Documento vivo: se actualiza con cada módulo.
> Es el mapa entre *qué tememos* y *qué lo mitiga* en el código real.

## 1. Activos a proteger

1. **Confidencialidad del usuario:** qué navega, su IP, su identidad, su huella (fingerprint).
2. **Integridad del cliente:** que contenido remoto hostil no logre ejecución fuera del sandbox,
   exfiltración ni persistencia.
3. **Disponibilidad:** que una página no pueda colgar ni agotar la memoria del navegador.
4. **Estado local:** caché, marcadores, credenciales (cifrados en reposo — `local_store` + `disk_store`).

## 2. Adversarios considerados

- **A1 — Sitio/contenido remoto hostil:** HTML/CSS/JS malicioso (la entrada por defecto).
- **A2 — Red activa (MITM):** intercepta/modifica tráfico; cosecha hoy para descifrar mañana
  (*Harvest-Now, Decrypt-Later*).
- **A3 — Ecosistema de vigilancia corporativa:** rastreadores de terceros, fingerprinting,
  telemetría (el adversario que motiva el proyecto).
- **A4 — Atacante local entre ventanas:** otra app intentando keylogging/captura (vector clásico
  de X11).
- **Fuera de alcance:** atacante con root en la máquina del usuario; cadena de suministro del
  compilador/kernel; ataques físicos.

## 3. Fronteras de confianza y mitigaciones (mapa a módulos)

| Frontera | Amenaza | Mitigación | Módulo |
| :-- | :-- | :-- | :-- |
| Red ↔ navegador | A2 (MITM, HNDL) | TLS 1.3 mínimo; **KE híbrido PQ** obligatorio (`X25519MLKEM768`); rechazo de RSA<3072/SHA-1; fail-closed | `secure_fetch` |
| Disco ↔ quien copia el perfil | Copia de seguridad ajena, disco perdido | Todo lo guardado va cifrado; con contraseña maestra también la clave que lo abre (Argon2id 64 MiB). Sin ella, quien copie la carpeta entera lo lee; `allow.conf`/`js.conf`/`block.conf` van en claro | `profile`, `local_store` |
| Red ↔ navegador | A2 (autoridad engañada o comprometida que emite un certificado ajeno) | El certificado de una autoridad pública debe traer recibos firmados de registros públicos, con la política de Firefox; sin ellos la conexión se corta antes de la petición y ningún ajuste lo relaja. No se consulta a los registros | `cert_log` |
| Red ↔ navegador | A2 (clave robada de un certificado ya revocado) | La prueba de revocación que grapa el servidor se verifica y manda; un certificado que exige prueba y no la trae se rechaza; ningún ajuste lo relaja. Nunca se pregunta a la autoridad (sabría qué se visita) | `cert_status` |
| Red pública ↔ red privada | A1/A3 (CSRF a la LAN, escaneo de puertos, lectura de intranet sin CORS) | Una página o redirección remota **no alcanza** direcciones privadas/loopback/link-local: decisión sobre la IP resuelta antes de abrir el socket y sobre conexiones reutilizadas; el usuario sí puede navegar a ellas | `net_guard`, `secure_fetch` |
| Red ↔ navegador | A3 (terceros) | **Bloqueo de terceros por defecto** (no representable permitirlos); eTLD+1 vía PSL completa (ICANN+PRIVATE) | `request_policy`, `psl_data` |
| Tercero ↔ tercero | A3 (el mismo rastreador incrustado en varios sitios) | un tarro de cookies, caché, memoria de redirecciones, conexiones y circuito Tor por sitio de la barra (`spec/cookie.md` §4, `spec/xfer_loop.md`) | `cookie_jar`, `xfer_loop`, `http_cache` |
| Página ajena ↔ sesión del usuario | A3 (CSRF: un formulario, marco o ventana de otro sitio) | `SameSite` por petición y origen fijado por el padre en cada navegación (`spec/cookie.md` §5) | `cookie_jar`, `gui/bui_nav.c` |
| CDN ↔ página | A1 (script o hoja sustituidos en el servidor de un tercero) | **Subresource Integrity**: lo que no coincide con el hash del autor no se ejecuta ni se aplica | `sri` |
| Documento ↔ quien lo incrusta | A1 (clickjacking; marco que ataca a su página) | `X-Frame-Options`, `frame-ancestors`, `frame-src` y `<iframe sandbox>` los aplica el padre antes de cargar el worker del marco | `frame_policy`, `frame_host` |
| Recurso ↔ quien lo pide | A1 (tipo confundido, lectura lateral, `opener` hostil) | `nosniff`, CORP y COOP: el padre rechaza el recurso o corta el vínculo entre ventanas | `resource_gate`, `popup_link` |
| Nombres ↔ proveedor de internet | A2/A3 (historial por DNS) | DNS sobre HTTPS opcional, sin caída al resolutor del sistema; con Tor/I2P resuelve el proxy | `secure_fetch` |
| Página ↔ destino de sus enlaces | A3 (de dónde viene el usuario) | `Referrer-Policy` por cabecera, `<meta>` o elemento, `rel=noreferrer`; entre orígenes, como mucho el origen y solo desde un sitio de confianza | `req_meta` |
| Navegación ↔ red de anuncios | A3 (identidad por enlace decorado) | Los identificadores de clic se quitan de la dirección y de cada salto a otro sitio | `url_clean`, `secure_fetch` |
| JS ↔ otro origen | A1/A3 (exfiltración cross-origin / CORS) | **No hay lectura cross-origin para JS por construcción:** sin `fetch`/`XMLHttpRequest`/`WebSocket`/`sendBeacon`/`Image`, sin `iframe`/contexto anidado, sin `window.open`/`postMessage`/`opener`; readback de canvas/audio **envenenado** (nunca píxeles reales); el worker no tiene red (`CLONE_NEWNET`+seccomp). `document.cookie` presente pero **vacío** (Zero Knowledge). Por eso la SOP **clásica** (leer la respuesta de otro origen) es **estructuralmente imposible** y CORS (cabeceras ACAO) es **irrelevante** (no hay petición cross-origin de JS que negociar). Los subrecursos de imagen (opt-in) sí pueden ser cross-origin ("cargar todo menos trackers", `rp_evaluate`→píxel 1×1 bloqueado): es un faro de salida deliberado, no una fuga de confidencialidad (no hay dato sensible accesible). Test de regresión: `typeof fetch === 'undefined'` (etc.) — si alguien añade una API de red, falla y obliga a añadir CORS con ella. | `js_env`, `js_dom`, `request_policy`, `render_policy`, `tab` |
| Lectura JS ↔ identidad | A3 (fingerprint) | Identidad normalizada (UA/locale/TZ/cores/mem), coarsening de relojes, bucketing de pantalla, perturbación de canvas/audio por sesión | `anti_fp` |
| Bindings JS ↔ identidad | A3 (fingerprint) | Cableado de `anti_fp` a `navigator`/`screen`/`performance` (sellados, infalsificables) + `Date.now` engrosado + `canvas`/`audio` con readback envenenado por sesión | `js_env` |
| Pestaña ↔ pestaña / UI | A1 (post-explotación / fuga cross-pestaña) | Worker por pestaña **fork + exec** (re-ejecuta `/proc/self/exe`): **sin herencia COW** del padre → un worker comprometido no ve el contenido de las otras pestañas (`tab_slots[]`), ASLR fresca, higiene de fds (`close_range`, solo los 2 pipes sobreviven); parseo + DOM + JS hostil en hijo confinado; IPC framed; el padre nunca toca los bytes y sobrevive a un hijo caído (`TAB_ERR_DEAD`), ignora `SIGPIPE`, valida longitudes | `tab` |
| Contenido → DOM | A1 (scripts/handlers) | Árbol **inerte**: strip de `<script>` y `on*`; recorrido iterativo (anti stack-overflow); fuzzing | `html_parse`, `dom` |
| DOM → motor JS | A1 (escape de sandbox) | Motor **sin I/O** (sin `std`/`os`/`require`); límites de memoria/pila/tiempo; superficie nativa mínima y **handles validados** (sin objetos vivos) | `js_sandbox`, `js_dom` |
| Proceso ↔ kernel | A1 (post-explotación) | **seccomp-bpf** fail-closed: lista blanca de syscalls; sin `open`/`socket`/`execve`/`ptrace`. **`io_uring` prohibido** (`io_uring_setup`/`enter`/`register` fuera del allowlist → `SIGSYS`): es una **primitiva de bypass de seccomp** (sus `IORING_OP_*` no atraviesan el syscall entry que el BPF filtra), por eso —como Docker/ChromeOS/Android— jamás entra, ni "para E/S asíncrona"; la doctrina io_uring (§3) es **solo del lado confiable**. **W^X** (inspección de argumento: `mmap`/`mprotect` con `PROT_EXEC` denegados → sin shellcode nativo aun tras secuestro de control) + **anti-volcado** (`PR_SET_DUMPABLE`=0 + `RLIMIT_CORE`=0 → sin core ni ptrace ajeno que exfiltre secretos). x86_64 y **aarch64 LE** (BE excluido, fail-closed). Test de regresión: `io_uring_setup` ⇒ `SIGSYS` y `os_policy_allows(__NR_io_uring_*)`=0 — candadea la invariante deny-by-default | `os_sandbox` |
| Proceso ↔ filesystem | A1 (post-explotación) | **Landlock** (niega todo el FS) como defensa en profundidad, antes de seccomp; *best-effort* (seccomp ya excluye `open`) | `os_sandbox`, `tab` |
| Estado local ↔ disco | A3 / robo del dispositivo | Cifrado en reposo **AES-256-GCM/ChaCha20-Poly1305 + Argon2id**, fail-closed; escritura atómica con permisos 0600 | `local_store`, `disk_store` |
| Navegador ↔ escritorio | A4 (keylogging) | **Solo Wayland, nunca X11** (aislamiento de clientes por el compositor) | `ui` |
| Disponibilidad | A1 (DoS) | Cuerpo HTTP acotado; entrada HTML acotada; presupuesto de tiempo/memoria en JS | `secure_fetch`, `html_parse`, `js_sandbox` |

## 4. Doctrina aplicada

- **Zero Trust:** cada componente desconfía del anterior; el contenido remoto es hostil por
  defecto.
- **Zero Knowledge:** el navegador no registra al usuario más de lo imprescindible; sin
  telemetría (ni "anónima").
- **Secure/Privacy/PQ by Default:** las configuraciones inseguras **no son representables** en la
  API; el camino por defecto es el seguro; PQ híbrido siempre.
- **Fail-closed:** ante cualquier garantía no verificable, se rechaza la operación.

## 5. Riesgo residual / trabajo pendiente

**Cerrado desde la última revisión:**

- **Fingerprinting (cableado):** las primitivas de `anti_fp` están cableadas a las bindings JS en
  `js_env` (`navigator`/`screen`/`performance` sellados, `Date.now` engrosado, readback de
  `canvas`/`audio` envenenado por sesión).
- **Aislamiento de pestañas / multiproceso:** `tab` es el proceso hijo de larga vida por pestaña;
  ejecuta `js_sandbox` (+ `js_dom`/`js_env`) dentro del hijo confinado con IPC bidireccional framed.
  El `renderer` one-shot queda como base histórica.
- **PSL completa:** `request_policy` usa la Public Suffix List completa de Mozilla
  (ICANN + PRIVATE, ~10 200 reglas) generada en build (`tools/gen_psl` → `psl_data`).
- **Estado local cifrado:** `local_store` (AEAD + Argon2id, fail-closed) + `disk_store`
  (persistencia atómica 0600).
- **`landlock`:** confina el filesystem del worker de pestaña (niega todo el FS) además de seccomp.
- **Same-Origin / CORS (auditoría de gaps #2):** la SOP clásica (leer la respuesta de otro origen
  desde JS) es **estructuralmente imposible** — el sandbox JS no expone ninguna API de red ni de
  contexto cruzado, no hay `iframe`, el readback de canvas está envenenado, el worker no tiene red y
  `document.cookie` está vacío. CORS (cabeceras) es irrelevante porque no hay petición cross-origin de
  JS que negociar. Regresión bloqueada por `test_eval_no_network_or_cross_origin_api` (si se añade una
  API de red, falla y obliga a añadir CORS). Ver fila "JS ↔ otro origen" en §3.
- **Aislamiento real de proceso por pestaña (auditoría de gaps #4):** el worker pasa de `fork`-solo a
  **fork + exec** → sin herencia COW de la memoria del padre (ni el contenido de las otras pestañas),
  ASLR fresca, higiene de fds. Cierra el lavado cross-pestaña.
- **W^X + anti-volcado (auditoría de gaps #5):** seccomp inspecciona argumentos (deniega `PROT_EXEC`)
  y el worker es undumpable; secretos del worker no exfiltrables por core/ptrace.
- **seccomp aarch64 (auditoría de gaps #3):** el filtro ya no es x86_64-only (aarch64 LE soportado en
  fuente; pendiente de itest en hardware ARM64).

**Pendiente:**

- **Revocación que el servidor calla** (haría falta un filtro local tipo CRLite).
- **La lista de registros caduca** (`clg_list.expires`, hoy 4 mar 2027): una versión sin renovar deja de exigir recibos.
- **La memoria de una ventana bloqueada** conserva páginas y clave (`spec/profile.md` §7), y las listas de sitios de quien
  conserve sus archivos de texto siguen en claro (`site_lists`).
- **Dos iframes con la misma URL** comparten la imagen pintada. De CSP quedan fuera los casos listados en `spec/csp.md`.
- **`pledge`/`unveil`:** equivalentes de confinamiento en OpenBSD (hoy Linux: seccomp + Landlock).

## 6. Cómo se verifica

Cada mitigación tiene pruebas: `make test` (199 suites), `make asan`
(ASan+UBSan limpio), fuzzing (`make fuzz`, `make fuzz-js`), e integración de red (`make itest`,
negocia `X25519MLKEM768` real). El aislamiento de `tab` ejercita QuickJS + Lexbor **bajo seccomp**
en el hijo confinado. Ninguna garantía se declara "verificada" sin una prueba que la ejercite.
