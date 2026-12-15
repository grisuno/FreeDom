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
DRM (EME), WebM, `SourceBuffer.mode="sequence"` (se acepta, no reescribe tiempos), audio a velocidad
≠ 1 (se silencia).

## MSE dentro de un iframe
- Dado un frame de confianza, cuando su worker nace, entonces `fh_set_media_engine` le abre un motor
  propio (`mse_for_frame`), cableado antes de su primer script; el pintor lo usa para el `<video>` del
  frame (`render_frame_surface(…, mse)`), no el de la ventana.
- Cada motor abierto se cierra exactamente una vez: frame quitado, host liberado o carga abandonada
  (`test_frame_media_engine_is_balanced`).
- Dado un `<video>` con `src` `blob:`, entonces el clic es de la página (`vpk_own_player`,
  `spec/video_pick.md`), no del reproductor propio.
