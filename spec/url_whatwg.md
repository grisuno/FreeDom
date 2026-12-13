# url_whatwg (`uw_`) y js_url (`ju_`) — la clase `URL` de verdad

La clase `URL` de las páginas era una descomposición RFC 3986 escrita en JS: sin setters
(`url.search = …`, `url.hash = …` no hacían nada, o lanzaban en modo estricto), sin minúsculas en el
host, sin quitar el puerto por defecto, sin codificar nada y sin IDNA. Todo flujo OAuth monta su
redirección con esos setters; toda comprobación de origen compara esos campos.

`uw_` es puro: envuelve el analizador de URL Standard de Lexbor (ya enlazado, C) y entrega los
componentes serializados. `ju_` es el puente JS (`URL`, `URLSearchParams`). **La red no lo usa**: la
decisión de a dónde se conecta el navegador sigue siendo de `url` (`url_resolve`) en el padre; esto es
solo lo que la página ve.

## Contrato

- `uw_parse(in, base, out)`: `UW_OK` y los componentes, o `UW_ERR_INVALID`. Sin base, una relativa falla.
- `uw_set(out, miembro, valor)`: los setters de URL Standard §6.1. Un valor que el estándar ignora deja
  la URL igual y devuelve `UW_OK`; solo `href` puede fallar.
- `origin`: tupla para http/https/ws/wss/ftp; la de la URL interna en `blob:`; `null` en lo demás.
- Entradas de más de `UW_MAX_LEN` fallan (cota anti-DoS; un `data:` grande cabe).
- Idempotencia: `parse(x.href).href == x.href` (oráculo de `fuzz-uw`).
- `URLSearchParams`: cadena, pares, registro, iterable (otro `URLSearchParams`, `Map`, `FormData`);
  `delete`/`has` con valor; orden estable; **viva** con su `URL` en los dos sentidos.
- `URL.canParse`/`URL.parse` no lanzan. `createObjectURL`/`revokeObjectURL` los añade quien tiene blobs.

## Fuera de alcance

Codificaciones heredadas de la consulta (siempre UTF-8).
