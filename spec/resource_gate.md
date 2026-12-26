# resource_gate — lo que el servidor dice de su propio recurso

Módulo puro `resource_gate` (`rsg_`). El padre lo pregunta en los dos fetchers de subrecursos (ventana y headless) antes
de entregar los bytes al worker, así que cubre también lo que baja el pool de precarga.

`rsg_admits(dest, initiator, url, ctype, headers)`: 1 = el recurso puede usarse para `dest`.

## `X-Content-Type-Options: nosniff` (Fetch 3.6)

- **Dado** que el primer valor de la cabecera es `nosniff` (sin distinguir mayúsculas), **cuando** el destino es un
  script, módulo o worker y el tipo no es un MIME de JavaScript, **entonces** se rechaza; igual con una hoja cuyo tipo
  no es `text/css`. Un tipo ausente también se rechaza.
- El tipo se compara entero y sin parámetros: `text/html; x=javascript` no es JavaScript.
- Los demás destinos no se ven afectados.

## `Cross-Origin-Resource-Policy` (Fetch 3.7)

- Solo en peticiones `no-cors` (`rqm_mode`): hoja, script clásico, imagen, medio.
- `same-origin`: solo la misma procedencia. `same-site`: el mismo sitio. Cualquier otro valor, repetido o desconocido,
  no restringe (Fetch: valor nulo).
- Sin iniciador (navegación del usuario) no aplica. `url` es la dirección final, tras las redirecciones.

## `Cross-Origin-Opener-Policy` (HTML 7.1.3)

- `rsg_coop(headers)`: el valor de la única cabecera, sin parámetros (`; report-to=…`); repetida o desconocida ⇒
  `RSG_COOP_NONE`.
- `rsg_coop_keeps(prev, prev_origin, fresh, next, next_origin)`: si la ventana conserva su vínculo con las otras al pasar
  del documento `prev` al `next`. Los dos sin política: sí. Uno solo con política: no, salvo que la ventana acabe de
  abrirse (`fresh`) desde un `same-origin-allow-popups` y el nuevo no tenga. Los dos iguales: sí, si comparten procedencia.
  `noopener-allow-popups` en el nuevo: nunca.
- Una ventana recién abierta por script hereda política y procedencia del documento de arriba de quien la abrió.
- Una redirección con política cuenta como un documento más de la cadena (`rsg_coop_hop`, `rsg_coop_keeps_via`).
- **Dado** que no se conserva, **cuando** el documento se adopta, **entonces** se cortan sus dos lados
  (`pl_gone`: `popup.closed` es `true`, `window.opener` deja de contestar) y el documento nuevo nace sin `opener`.

## Fuera de alcance

Un 301/308 recordado de antes no trae cabeceras: su política no se ve. COEP solo concede `SharedArrayBuffer` y relojes
finos, que aquí no existen (`crossOriginIsolated` es siempre `false`), y cada marco ya es un proceso aparte.
`Permissions-Policy` delega capacidades a los marcos: aquí ninguno recibe la ubicación ni el portapapeles, y no hay
cámara, micrófono ni sensores que delegar. Los informes (`report-to`, `report-uri`) no se envían: contarían a un
tercero qué visita el usuario.
Los marcos bajo COEP; los medios (`<video src>`), que no pasan por estos fetchers.
