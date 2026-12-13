# `media_convert` (`mcv_`) — del cuadro decodificado a los bytes del protocolo

Corre en el **proceso decodificador aislado**, sobre `AVFrame` producidos por un medio **hostil**.
Sin I/O y sin estado global: el llamador es dueño de los búferes.

## Por qué existe

En reddit el decodificador moría al azar (`munmap_chunk(): invalid pointer`): `sws_scale` escribía
píxeles **más allá** del búfer de salida. Las rutinas SIMD de libswscale escriben bloques enteros y
exigen líneas alineadas; el búfer se pedía con alineación 1, así que la última fila de todo vídeo de
ancho no múltiplo del bloque pisaba la cabecera del chunk siguiente. ASan no lo ve: la escritura
ocurre dentro de libswscale (ensamblador sin instrumentar). Se halló validando las cabeceras en `free`.

## Contrato

| Función | Resultado |
| :-- | :-- |
| `mcv_video_bytes(w,h)` | Bytes que debe tener `dst` (filas alineadas + margen); 0 si `w`/`h` no están en 1..`MCV_MAX_DIM`. |
| `mcv_video(&sws, f, dst, w, h)` | BGRA de `w`×`h` **sin relleno** al principio de `dst`. −1 si el cuadro no es convertible. |
| `mcv_pcm_bytes(n, ch)` | Bytes de S16LE entrelazado; 0 si está fuera de rango. |
| `mcv_audio(f, dst, ch)` | Rellena `mcv_pcm_bytes(f->nb_samples, ch)` bytes. |

## Garantías (Dado-Cuando-Entonces)

1. **Dado** cualquier ancho 1..N, **cuando** se convierte un cuadro, **entonces** no se escribe ni un
   byte más allá de `mcv_video_bytes(w,h)`.
2. **Dado** un flujo que cambia de resolución o de formato de píxel a mitad, **cuando** llega el
   cuadro nuevo, **entonces** el conversor se rehace con las medidas **del cuadro** (nunca las del
   inicio del flujo: se leería fuera de sus planos) y se escala a las del flujo.
3. **Dado** un cuadro de audio con menos canales que el flujo, **entonces** los que faltan son
   silencio; con más, se ignoran. Se lee `extended_data` (`data[]` solo tiene 8 planos).
4. Una muestra NaN o infinita da un valor acotado, nunca una conversión indefinida.
5. Un formato de audio no reconocido es silencio de la misma duración (el reloj no salta).

## Fuera de alcance

Aceleración por hardware, HDR, remuestreo de audio.
