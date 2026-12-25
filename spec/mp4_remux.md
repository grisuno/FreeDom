# mp4_remux (`mrx_`) — un MP4 corriente, reproducido por el motor de medios

## Por qué
`<video src="clip.mp4">` (fondos animados, portadas de producto) descargaba el archivo, disparaba los
eventos y **no pintaba nada**: la ventana dejaba una caja gris con un triángulo. El motor de la
página (`spec/mse.md`) ya decodifica aislado, lleva reloj y sonido, y pinta sin re-derivar la vista;
solo entiende flujo fragmentado.

## Contrato
- `mrx_track(bytes, n, pista)` devuelve `[ftyp][moov]{[moof][mdat]}` de la primera pista de vídeo o de
  audio. Puro; corre en el worker confinado. No decodifica: los bytes siguen siendo hostiles y van
  al decodificador aislado de siempre.
- Las tablas de muestras (`stts`, `ctts`, `stsc`, `stsz`, `stco`/`co64`, `stss`) pasan a los
  fragmentos; la lista de edición se resta de los tiempos de presentación.
- Un fragmento se cierra en la primera muestra clave pasado `MRX_FRAG_MS`.
- Fail-closed: tabla corta, muestra fuera del archivo, suma de tamaños mayor que el archivo o más de
  `MRX_MAX_SAMPLES` ⇒ `MRX_ERR_FORMAT` y nada reservado.

## Dado-Cuando-Entonces
- Dado un MP4 H.264 con fotogramas B, cuando se convierte, entonces `fmp4` lee un segmento de inicio y
  uno de medio por GOP, contiguos, de 0 a la duración, y los bytes de las muestras son los del archivo.
- Dado un archivo sin pista de audio, o ya fragmentado, entonces `MRX_NONE`.
- Dada una página de confianza con `<video autoplay muted src>`, entonces el vídeo se ve moverse en su
  caja; con `preload="metadata"` y en pausa se ve su primer fotograma, como en Firefox.
- Dado `preload="none"` sin `autoplay`, entonces nada se descarga hasta `play()`.
- Dado `drawImage(video)`, entonces se decodifica bajo demanda (`spec/media_frames.md`).

## Fuera de alcance
WebM/Matroska, reproducir mientras se descarga (el archivo se pide entero), cifrado.
