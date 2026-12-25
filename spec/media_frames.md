# media_frames (`mf_`) — fotogramas de vídeo para `drawImage(video)`

## Por qué
Un desafío de hCaptcha («Click on the place where the dots are coming from») carga un MP4 de
4 s y lo dibuja en un `<canvas>` con `drawImage(video, …)` en cada cuadro. El worker confinado
**no decodifica** (sin FFmpeg, sin procesos): la tanda 115 cargaba los metadatos (`media_probe`)
pero el lienzo quedaba gris. Firefox pinta el fotograma de `currentTime`.

## Contrato
- Solo **allow∩js** (el worker ya tiene red por el padre). El worker manda los bytes del medio
  que ya descargó por el fetch gateado; el padre los entrega al **proceso decodificador aislado
  de siempre** (`media_decoder_spawn`, confinado: `spec/media_decoder.md` §Confinamiento) y devuelve fotogramas ARGB32.
  Ni el worker ni la GUI tocan FFmpeg; el decodificador no tiene red ni escribe disco.
- Topes (fail-closed, `include/media_frames.h`): entrada ≤ `MF_MAX_INPUT` (16 MiB); ≤
  `MF_MAX_FRAMES` (64) fotogramas; uno cada `MF_STEP_US` (100 ms) como mucho; lado ≤
  `MF_MAX_SIDE` (1920); total ≤ `MF_MAX_TOTAL_BYTES` (32 MiB); reloj ≤ `MF_DEADLINE_MS`
  (4 s, el decodificador se mata con `SIGKILL` al vencer). Un fotograma que no cumple se omite.
- `mf_admit` (puro) decide; `mf_push` añade; `mf_at(t)` = último fotograma con `pts ≤ t`
  (el primero si `t` es anterior a todos); `-1` vacío.
- Cable (respuesta del padre): `[u32 n]` y `n × [i64 pts_us][u32 w][u32 h][w·h·4 bytes]`.
  `mf_read` valida CADA fotograma con `mf_admit` contra lo ya leído: un cable que no
  podría haber producido `mf_push` se descarta entero (-1).
- Worker: `TAG_MEDIA` (5) `[size_t len][bytes]`, servido solo si el padre concedió red y tiene
  decodificador (`tab_set_media_decoder`); si no, `n = 0`. Cuenta en el cupo de subpeticiones y en
  el presupuesto de red de la operación.
- Los fotogramas se piden la primera vez que la página dibuja el vídeo, no al cargarlo.
- JS: `drawImage(video)` dibuja `mf_at(currentTime)`; sin fotogramas no dibuja nada (como antes).

## Dado-Cuando-Entonces
- Dado un MP4 H.264 de 2 s, cuando el padre lo decodifica, entonces hay fotogramas con el
  tamaño del vídeo, separados ≥ 100 ms, y `mf_at(1.5 s)` es posterior a `mf_at(0)`.
- Dado un cable con `n > 64`, un lado 0, un `pts` que retrocede o bytes de más, entonces
  `mf_read` devuelve -1 y no queda memoria asignada.
- Dado un host no confiable, cuando el worker pide fotogramas, entonces la respuesta es vacía.
- Dada una página allow∩js con `<video src=clip.mp4>`, cuando tras `loadeddata` dibuja el vídeo en un
  lienzo, entonces el lienzo tiene los píxeles del fotograma.

## Fuera de alcance
Audio, `requestVideoFrameCallback`, `captureStream`, MSE, escalado de fotogramas grandes
(se omiten), vídeos de más de 6,4 s a 10 fps (el resto muestra el último fotograma retenido).
