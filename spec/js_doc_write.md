# `js_doc_write` (`jdw_`) — `document.write` / `writeln` / `open` / `close`

HTML §8.4. Eran funciones vacías: `login.live.com` esconde su `<body>` y lo muestra con una hoja escrita así
(anti-*clickjacking*), de modo que el acceso de Microsoft salía en blanco.

El documento ya está parseado cuando corren sus scripts, así que el punto de inserción se emula: lo escrito por
un script del parser entra justo detrás de ese `<script>`, en orden, antes del siguiente script.

| Dado | Entonces |
| :-- | :-- |
| un script del parser escribe marcado completo | se inserta en el acto: la línea siguiente ya lo encuentra |
| lo escrito queda a medias (`'<scr'`, `'<div>'` sin cerrar) | se retiene y se junta con las escrituras siguientes; al acabar el script entra como esté |
| un script de `<head>` escribe contenido de cuerpo | va al principio del `<body>`; los metadatos se quedan en el `<head>` |
| lo escrito trae `<script>` | corre al insertarse; con `src` se trae antes de seguir (bloquea al parser) por la petición de siempre |
| un script escrito escribe a su vez | detrás de sí mismo, antes del resto de lo escrito por el de fuera |
| un script externo `async`/`defer` o insertado por script | se ignora (*ignore-destructive-writes*) |
| sin script en curso y con el documento cargado | sustituye al documento en `close()`, o en la tarea siguiente |

## Cotas
`JDW_MAX` (4 MiB) caracteres por documento y 32 niveles de script que escribe script; más allá se descarta.
Ninguna capacidad nueva: el marcado pasa por el mismo `innerHTML` y los scripts por el mismo cargador.

## Fuera de alcance
Un elemento sin cerrar no envuelve lo que el documento traía después; no se re-tokeniza el resto del documento.
