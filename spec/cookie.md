# `cookie` (`ck_`) — cookies de sesión como las de un navegador (tanda 159)

El tarro es el de `libcurl` en la memoria del padre (cero disco). Este módulo es puro: interpreta lo que
escribe una página o una extensión y lo que el tarro contiene. El worker nunca tiene el tarro.

## 1. Qué estaba mal

`document.cookie` era una copia hecha al cargar. (a) Lo escrito después de la carga (el token que una SPA
guarda al pulsar «entrar») se perdía. (b) Tras cada carga se reescribían TODAS las cookies como cookies
nuevas de dominio y `path=/`: quedaban duplicadas y la copia vieja tapaba la que el servidor rotaba (CSRF).
(c) Un valor de más de 700 bytes (JWT) se descartaba. (d) Los atributos se ignoraban y un iframe no tenía
cookies.

## 2. Contrato

- `ck_from_script(set, host, path, now, &c)`: RFC 6265bis §5.6/§5.7 desde `document.cookie`. `-1` si se
  ignora: sin nombre, más de 4096 bytes, byte de control, `HttpOnly` (un script no puede), `Domain` ajeno o
  sufijo público distinto del propio host, `__Secure-` sin `Secure`, `__Host-` sin `Secure`+`Path=/`+host-only.
  `Max-Age` gana a `Expires`; un `Path` que no empieza por `/` es el del documento por defecto (§5.1.4).
- `ck_parse_line`/`ck_line`: ida y vuelta con la línea Netscape del tarro.
- `ck_applies(c, host, path)`: dominio (host-only o subdominio con frontera de punto) y ruta con frontera
  de `/` (`/foo` no casa `/foobar`).
- `ck_date`: el algoritmo tolerante de §5.1.1; -1 si no es fecha.
- `ck_shadowed`: un script no reemplaza ni borra una cookie `HttpOnly` (§5.7 paso 24).
- `ck_document`: la cadena de `document.cookie`, sin `HttpOnly`, sin caducadas, rutas largas primero.

## 3. Cableado

`TAG_COOKIE`: el worker pregunta al padre dentro de una operación; una respuesta sirve para toda la
operación hasta que algo puede cambiarla (una respuesta de red o una escritura propia). El padre solo
contesta en una carga allow∩js y con la URL que ÉL guarda del documento, nunca una del worker.
Toda otra página ve `''` y sus escrituras no hacen nada.

- **Dado** `sid=a` del servidor (host-only) **cuando** el script escribe `sid=b; path=/` **entonces** hay
  una sola `sid`, con valor `b`.
- **Dado** un clic que ejecuta `document.cookie='t=…2 KB…'; location='/home'` **entonces** `/home` se pide con `t`.
- **Dado** un `fetch` cuya respuesta trae `Set-Cookie: x=1` **entonces** al resolver, `document.cookie` tiene `x=1`.
- **Dado** una cookie `HttpOnly` **cuando** el script la escribe o borra **entonces** no cambia.

### `Clear-Site-Data`

Un servidor pide borrar lo que guardó (típico al cerrar sesión). `ck_clears(cabeceras)` lee la lista de cadenas entre
comillas: `"cookies"`, `"storage"`, `"*"`; lo demás, o sin comillas, se ignora.

- **Dado** una respuesta con `"cookies"`, también la de una redirección, **entonces** desaparecen las cookies de todo su
  sitio (dominio registrable), incluidas las `HttpOnly` y las que traiga esa misma respuesta, y ninguna de otro sitio.
- **Dado** una petición sin cookies (`no_cookies`) **entonces** su respuesta no borra nada.
- **Dado** un documento, o una redirección hacia él, con `"storage"` **entonces** el `localStorage` de ese origen queda
  vacío antes de que cargue la página.

`"cache"` no se aplica: la caché guarda nombres irreversibles y vaciarla entera dejaría que un sitio borrase la de los
demás. `"storage"` en un subrecurso tampoco: la página viva volvería a escribir su copia.

## 4. Un tarro por sitio de la barra de direcciones

Como *Total Cookie Protection* de Firefox. Un tercero incrustado en dos sitios recibía la misma cookie en los dos y
sabía que eras la misma persona. Ahora el tarro lo elige el sitio (dominio registrable) de la página de la pestaña:
`sf_config.top_url`, si no `referrer_url`, si no la propia URL. Lo fija el padre; el worker no puede nombrarlo. Con el
tarro va la caché DNS. `document.cookie` de un iframe usa el de la pestaña.

- **Dado** un tercero que puso `id=42` bajo el sitio A, **entonces** la recibe en A, también desde un iframe, y no bajo
  B ni cuando se visita directamente.
- **Dado** una navegación que redirige entre sitios (un login), **entonces** cada salto usa el tarro de su sitio.
- **Dado** `Clear-Site-Data` de un tercero, **entonces** borra solo lo que guardó bajo ese sitio.
- **Dado** más de 512 sitios en una sesión, **entonces** se olvida el que lleva más tiempo sin usarse.

La memoria de redirecciones permanentes (`spec/http_cache.md`) lleva la misma clave: `301 → /visitante-42` es una
cookie con otro nombre, y duraba 30 días en disco.

Las conexiones también se separan por sitio (`spec/xfer_loop.md`). Fuera de alcance: persistencia.

## 5. `SameSite`: otra página no actúa con tu sesión

libcurl descarta el atributo, así que todas las cookies salían siempre: un formulario de `evil` hacia `bank` llevaba la
sesión del usuario (CSRF). `cookie_jar` (`cj_`) guarda el modo junto al tarro y `cj_may_send` (pura) dice lo máximo que
puede llevar una petición:

| Petición | `Strict` | `Lax` | `None` o sin atributo |
|---|---|---|---|
| La escribe el usuario, o viene del mismo sitio | sí | sí | sí |
| Enlace desde otro sitio (`GET`/`HEAD`) | no | sí | sí |
| Formulario `POST` desde otro sitio | no | no | sí |
| Subrecurso, marco o WebSocket en que la URL, quien pide y la barra no son del mismo sitio | no | no | sí |

- **Dado** una cookie sin `SameSite`, **entonces** es `None`, como en Firefox (Chrome la trata como `Lax`).
- **Dado** que alguna no puede salir, **entonces** la petición lleva una copia con las demás y lo que ponga la
  respuesta vuelve al tarro.
- **Dado** `https://evil` que abre `bank` en una ventana y luego la navega (`popup.location=…`), o cuyo `POST` se
  redirige allí, **entonces** quien pide es `evil`: cada acción entre ventanas lleva su origen (`win_act.from`,
  `nav_by`). Un origen desconocido es `about:blank`, nunca el usuario.
- **Dado** un iframe de `evil` que se navega a sí mismo hacia la página que lo contiene (`location`, enlace o `POST`),
  **entonces** quien pide es el iframe (`load_frame`; tanda 176): antes salía con las cookies `Strict` y el `Origin` de la
  víctima. Uno con `sandbox` sin `allow-same-origin` pide como un
  desconocido. `frame-src` sigue siendo el de quien incrusta.
- **Dado** un documento que no es del sitio de la barra (un anuncio en un iframe), o uno opaco (`sandbox` sin
  `allow-same-origin`, `rqm_ask.opaque`), **cuando** pide algo a ese sitio, **entonces** va sin ninguna cookie, ni las guarda, y no
  comparte su caché (`cj_foreign`; tanda 177): Freedom no aplica CORS, así que con ellas leía las páginas con sesión del sitio
  que lo contiene. El documento de un marco sí lleva las que no tienen `SameSite`, como en Firefox.
- **Dado** un marco con un extraño entre él y la barra (`a` dentro de `b` dentro de `a`), **entonces** ni su documento, ni lo que
  pide, ni `document.cookie` usan la sesión de `a` (`rqm_ask.apart`, `frame_apart`), como en Firefox.
- **Dado** un documento opaco, **entonces** sus peticiones dicen `Sec-Fetch-Site: cross-site`, `Origin: null` y ningún
  `Referer`; la guarda de red privada sigue mirando su dirección real.
- **Dado** más de 2048 cookies con `SameSite` en un tarro, **entonces** se olvida el modo de la más antigua.

Pruebas: `test_same_site` (`test_request_flow.c`), `make fuzz-ck`.
