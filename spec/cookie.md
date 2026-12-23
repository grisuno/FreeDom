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

Fuera de alcance: partición por sitio (Total Cookie Protection), `SameSite` en las peticiones, persistencia.
