# `text_codec` (`tcd_`) + `js_text` (`jtx_`) — `TextDecoder` y `TextEncoder`

Eran JS puro, un carácter por concatenación: ~175 ns por byte, así que decodificar 7 MB (un cuerpo filtrado
por una extensión, un `fetch` binario) pasaba del segundo. Además ignoraban la etiqueta (`utf-16le` y
`windows-1252` se leían como UTF-8), `{stream:true}`, el BOM y la ventana de un `DataView`.

## `text_codec` (puro, sin I/O)

- `tcd_label(s, n)`: la codificación de una etiqueta (Encoding Standard 4.2, sin blancos ASCII, sin distinguir
  mayúsculas): UTF-8, UTF-16LE, UTF-16BE, windows-1252 (con sus alias `latin1`, `ascii`…). Otra: `TCD_NONE`.
- `tcd_decode(st, in, n, stream, &out, &out_len)`: añade un trozo; `out` es UTF-8 bien formado, del llamador.
  `st` guarda a lo sumo 3 bytes pendientes. `TCD_ERR_INVALID` solo con `fatal`.
- `tcd_scrub(utf8, n)`: cada sustituto suelto (WTF-8 `ED A0..BF xx`) pasa a U+FFFD, en el sitio.

| Dado | Entonces |
| :-- | :-- |
| secuencia UTF-8 mal formada | un U+FFFD por subparte máxima (Encoding 8.1.1) |
| un carácter partido entre dos trozos con `stream` | se une |
| un carácter partido al final sin `stream` | un U+FFFD |
| BOM de la codificación al principio | se quita, salvo `ignoreBOM` |
| sustituto UTF-16 suelto | U+FFFD |
| `fatal` y un error | `TCD_ERR_INVALID` y el estado vuelve al inicio |
| un estado imposible (`pending > 3`, codificación fuera de rango) | `TCD_ERR_NULL_ARG` |
| `n` que desborda el tamaño de salida | `TCD_ERR_NOMEM` (V-001) |

## `js_text`

`TextDecoder(label, {fatal, ignoreBOM})`: etiqueta desconocida ⇒ `RangeError`; `decode` acepta un búfer o una
vista (su ventana), otro valor ⇒ `TypeError`; `TextEncoder.encode`/`encodeInto` con `read` en unidades UTF-16.
Los nativos son argumentos de cierre del shim: la página no los alcanza. Ninguna capacidad nueva.

## Fuera de alcance

Las codificaciones heredadas restantes (`shift_jis`, `gbk`, `euc-kr`, `iso-8859-2`…): `RangeError`.
