# Media Source Extensions (`f4_`, `mst_`, `mw_`, `jme_`, `msp_`)

## Por qué
YouTube, Twitch, Vimeo y casi todo reproductor moderno entregan el vídeo a trozos con `MediaSource`.
Sin ella la página dice «Your browser can't play this video». No es un reto contra robots: es una
API que faltaba.

## Reparto (cada módulo, un contrato)
| Módulo | Lado | Qué hace |
| :-- | :-- | :-- |
| `fmp4` (`f4_`) | worker, puro | Corta el flujo ISO BMFF en segmentos de inicialización y de medio, con sus tiempos. |
| `js_mse` (`jme_`) | worker | `MediaSource`, `SourceBuffer`, `SourceBufferList`; enlaza con `<video>` (`js_media`). |
| `mse_wire` (`mw_`) | ambos, puro | Orden y respuesta de `TAG_MSE`, validadas campo a campo. |
| `mse_store` (`mst_`) | padre, puro | Segmentos por pista, ordenados, sin solape, con cupo; rangos `buffered`. |
| `mse_player` (`msp_`) | padre | Reloj, dos decodificadores confinados (vídeo y audio), fotograma debido, PCM. |

## Garantías
- Solo **allow∩js**: en otro host `MediaSource` no existe.
- El worker no decodifica; el padre no interpreta el contenedor: guarda bytes y los entrega al
  decodificador aislado (`spec/media_decoder.md`). Los tiempos que dicta el worker se validan
  (`0 ≤ inicio < fin ≤ MW_MAX_TIME_US`) y solo gobiernan esa página.
- Cupo por pista `MST_MAX_BYTES_*` y `MST_MAX_SEGS`; por encima, `QuotaExceededError` (la página
  libera con `remove`). Un `MediaSource` por elemento, `MSP_MAX_PLAYERS` por página.
- Nada se escribe en disco; al cerrar la página mueren decodificadores y sumidero de audio.
- Sin gesto del usuario en la página, `play()` con sonido se rechaza con `NotAllowedError`
  (política de Firefox); con `muted` se permite.
- `isTypeSupported` dice la verdad: MP4 con `avc1`/`avc3` y `mp4a.40.*`. WebM/VP9/AV1/Opus: `false`.

## Dado-Cuando-Entonces
- Dado `ftyp`+`moov`, cuando se corta, entonces sale UN segmento `F4_INIT` con pistas, escala,
  tamaño y duración. Dado solo parte de él, entonces `F4_MORE` y no se consume nada.
- Dado `moof`+`mdat`, entonces `F4_MEDIA` con inicio = mínimo tiempo de presentación y fin = máximo
  de (presentación + duración), descontada la lista de edición de la pista.
- Dado `styp`/`sidx`/`emsg`/`free`, entonces `F4_SKIP`. Dada una caja con tamaño imposible, un `moof`
  sin `moov` previo o un `mdat` huérfano, entonces `F4_ERROR` y el búfer termina en error.
- Dado un segmento que solapa otro, cuando se guarda, entonces el antiguo desaparece si empieza
  dentro del nuevo (cambio de calidad). Dados segmentos contiguos (hueco ≤ `MST_GAP_US`), entonces
  `buffered` es un solo rango.
- Dado `play()` con datos en la posición, entonces el reloj corre; cuando se agotan, se detiene en
  el borde (`waiting`) y reanuda solo al llegar más.
- Dado `currentTime = t`, entonces `seeking` es cierto hasta que hay un fotograma de `t`.

## Fuera de alcance
DRM (EME), WebM por `MediaSource` (por `src` sí: «Un fichero entero»), `SourceBuffer.mode="sequence"` (se acepta, no reescribe tiempos), audio a velocidad
≠ 1 (se silencia).

## MSE dentro de un iframe
- Dado un frame de confianza, cuando su worker nace, entonces `fh_set_media_engine` le abre un motor
  propio (`mse_for_frame`), cableado antes de su primer script; el pintor lo usa para el `<video>` del
  frame (`render_frame_surface(…, mse)`), no el de la ventana.
- Cada motor abierto se cierra exactamente una vez: frame quitado, host liberado o carga abandonada
  (`test_frame_media_engine_is_balanced`).
- Dado un `<video>` con `src` `blob:`, entonces el clic es de la página (`vpk_own_player`,
  `spec/video_pick.md`), no del reproductor propio.

## Un MP4 corriente por el mismo motor (2026-12-25)

En una página allow∩js, `<video src=clip.mp4>` se descarga por el `fetch` gateado, se reescribe como fMP4
(`spec/mp4_remux.md`) y lo reproduce este motor dentro de la caja del elemento, con `object-fit`/`object-position`
(`contain` por defecto) y `poster`. Un `<video>` que ningún script toca también carga: lo despierta la vista que lo muestra
(`jm_touch`). `preload="none"` no pide nada hasta `play()`. Si el motor rechaza el archivo quedan los eventos y el reloj,
sin imagen.

Mientras el motor de la página lo tiene (`msp_get_state().known`), el clic es de la página; si no, arranca el reproductor de la ventana.
Ese clic vale solo sobre la imagen, no en toda la fila: un botón al lado del vídeo es de la página.

**Dado** `<video autoplay muted src>` sin scripts, **cuando** la página se asienta, **entonces** el motor recibe apertura,
inicio y segmentos desde 0 hasta la duración.

Abierto: descarga por tramos.

## Un fichero entero (`MW_FILE`, 2026-12-25)
Lo que no es un MP4 divisible en segmentos (MP3, AAC, WAV, FLAC, Ogg/Opus/Vorbis, WebM, MP4 con AV1 o HEVC) viaja
entero: `MW_FILE` con `a` = duración (`media_probe`) y como mucho `MW_MAX_FILE` (32 MiB). El almacén guarda UN
segmento `[0, duración)` sin init (`MST_NO_INIT`) y el alimentador manda antes `MD_ONLY` (solo imagen o solo
sonido) al decodificador. `src` puede ser `http(s):`, `blob:` o `data:`; estas dos las responde el worker sin red.
- **Dado** `<audio src=x.wav autoplay muted>` en una página sin scripts, **cuando** termina la carga, **entonces**
  se reproduce (`jm_touch(DOM_NODE_NONE)` despierta los `<audio>` del marcado).
- **Dado** un fichero mayor que la cota o de duración desconocida, **entonces** los eventos y el reloj corren sin sonido.
`msp_get_state` da a la ventana lo que enseña la barra de `controls` (`spec/video_controls.md`).
