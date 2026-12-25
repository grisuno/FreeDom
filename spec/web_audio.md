# spec: web_audio (`wau_`), js_webaudio (`jau_`), media_pcm (`mpc_`) — Web Audio

## Por qué
Sin `AudioContext` un juego o un sintetizador lanza al arrancar (`new (window.AudioContext||webkitAudioContext)`).

## Reparto
- **Motor** (`src/web_audio.c`, `src/wa_dsp.c`, puro): grafo de nodos, automatización de `AudioParam` y render por
  cuantos de 128 muestras. Corre en el worker confinado; no abre nada.
- **Superficie** (`src/js_webaudio.c`, `src/shims/web_audio.js`): interfaces WebIDL sobre ids enteros. Solo allow∩js.
- **Salida**: el shim adelanta el render `LEAD` segundos sobre el reloj de la página y manda S16 estéreo por
  `MW_PCM` (`spec/mse.md`); el padre lo escribe en su `audio_sink`. Página cerrada = hub parado = silencio.
- **`decodeAudioData`**: `TAG_PCM` lleva los bytes al padre, que los decodifica en el proceso decoder aislado
  (`mpc_decode_media`) y devuelve S16 acotado; el remuestreo a la frecuencia del contexto es del worker.

## Identidad (sin aleatorizar)
- **Dado** el mismo grafo, **cuando** se rinde en dos máquinas, **entonces** las muestras son idénticas bit a bit:
  seno, exponencial, logaritmo y FFT son propios (solo `sqrt`/`floor`, exactos en IEEE 754), nunca los de libm, cuya
  versión se podría leer con `OfflineAudioContext`. No hay ruido: todos los usuarios comparten la misma huella.
- `sampleRate` por defecto 44100, `baseLatency` 0, `outputLatency` constante, 2 canales: nunca los del equipo.

## Contrato
- **Autoplay**: un `AudioContext` nace `suspended` y no suena hasta que el usuario interactúa con la página
  (`navigator.userActivation.hasBeenActive`); después arranca solo o con `resume()`.
- `currentTime` es lo ya rendido: `start(ctx.currentTime)` empieza en la siguiente muestra.
- Un ciclo sin `DelayNode` da silencio, no recursión; con él, el retardo mínimo es un cuanto.
- Cotas: 4096 nodos por contexto, 32 canales, 2048 eventos por parámetro, 256 MiB de muestras por contexto, 6
  contextos sonando a la vez. Pasarse es una excepción de JS, nunca una escritura fuera.
- Un número no finito se rechaza en el shim (`TypeError`) y otra vez en el motor; ninguna muestra NaN sale al padre.
- Un nodo cuyo objeto JS se recolectó y que ya no recibe nada se libera cuando su cola calla.

## Fuera de alcance
`AudioWorklet`, `MediaStream*`, HRTF (se pinta como `equalpower`),
sobremuestreo de `WaveShaper`. `MediaElementAudioSourceNode` existe pero es mudo: el elemento suena por su propio
camino y no pasa por el grafo. Sin ventana (headless) no hay decodificador: `decodeAudioData` rechaza. Con la pestaña aparcada los timers se congelan y el sonido para.
