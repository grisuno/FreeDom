# media_probe — metadatos de un fichero de vídeo/audio sin decodificarlo (`mpr_`)

## Propósito

El `<video>`/`<audio>` del worker era una fachada: `readyState` 0 para siempre y ningún evento. Las
páginas que esperan `loadedmetadata`/`canplay` (el desafío de hCaptcha con ejemplo en vídeo, todo
reproductor) se quedaban esperando. Decodificar en el worker no está permitido (el decodificador vive en
su proceso aislado), pero los METADATOS de un contenedor son una lectura acotada de cabeceras:
`media_probe` lee duración, tamaño de imagen y si hay pistas de vídeo/audio de MP4/MOV (ISO BMFF) y de
WebM/Matroska.

## Contrato

`mpr_probe(bytes, len, &info)`:
- **MP4/MOV**: recorre cajas (`size`/`type`, `size==1` = 64 bits, `size==0` = hasta el final) hasta
  `moov`; `mvhd` da `timescale`/`duration` (versiones 0 y 1); cada `trak` aporta `hdlr` (`vide`/`soun`)
  y `tkhd` (ancho/alto en 16.16). El tamaño es el de la primera pista de vídeo.
- **WebM/Matroska**: cabecera EBML `1A45DFA3`; `Segment` → `Info` (`TimecodeScale`, por defecto 10⁶ ns;
  `Duration` flotante de 4 u 8 bytes) y `Tracks` → `TrackEntry` (`TrackType` 1 vídeo / 2 audio; `Video`
  → `PixelWidth`/`PixelHeight`). Tamaños desconocidos (todo unos) llegan hasta el final del padre.
- Resultado: `MPR_OK` con `container`, `duration_s` (≥ 0, finita; 0 = desconocida), `width`, `height`
  (0 = sin vídeo), `has_video`, `has_audio`. Lo que no es un contenedor conocido es `MPR_ERR_FORMAT`;
  un contenedor sin `moov`/`Info` legible es `MPR_ERR_TRUNCATED`.

## Garantías

Puro, sin I/O, sin asignaciones, sin estado global. Todo desplazamiento se comprueba contra el padre
antes de leer; profundidad ≤ `MPR_MAX_DEPTH`, ≤ `MPR_MAX_BOXES` cajas visitadas, duración y tamaños
acotados (`MPR_MAX_DIM`, `MPR_MAX_DURATION_S`). Nada se interpreta salvo esos campos.

## Dado-Cuando-Entonces

- Dado un MP4 con `mvhd` (timescale 1000, duration 2500) y una pista `vide` de 320×240, entonces
  duración 2,5 s, 320×240, `has_video`.
- Dado `mvhd` versión 1, entonces lee los campos de 64 bits.
- Dado un WebM con `Duration` 1500,0 y `TimecodeScale` 10⁶, entonces 1,5 s; con su `PixelWidth` 640.
- Dado un texto HTML, `MPR_ERR_FORMAT`. Dado un MP4 cortado antes de `moov`, `MPR_ERR_TRUNCATED`.
- Dado un `size` de caja mayor que su padre, la caja se descarta sin leer fuera.

## Fotogramas (`spec/media_frames.md`)
Los metadatos son de este módulo; los **píxeles** para `drawImage(video)` los decodifica el padre en
el proceso decodificador aislado (`media_frames`, `TAG_MEDIA`). Un `<video>` creado por script y nunca
insertado no tiene caja: ya no genera fila de reproductor (`inject_video_into_view` exige
`dom_is_connected`).


## Audio (`media_probe_audio`, `mpra_`)
`MPR_AUDIO`: WAV (`fmt `/`data`; un tamaño mayor que lo que hay cuenta lo que hay), FLAC (`STREAMINFO`), Ogg (Opus,
Vorbis, FLAC: gránulo de la última página del mismo flujo en los últimos 128 KiB, menos el *pre-skip* de Opus), MP3
(cabecera `Xing`/`Info`/`VBRI`, o tamaño entre tasa) y AAC en ADTS (suma de tramas), tras una etiqueta ID3v2. MP3 y ADTS
exigen dos tramas seguidas coherentes: un texto que empiece por 0xFF no es audio. Cada lectura se acota contra el final.
