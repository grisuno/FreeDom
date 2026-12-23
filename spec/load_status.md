# load_status (`lds_`) — que se note que la página está cargando

> Tanda 157. La única señal de carga era un arco de 11 px en la pestaña: al navegar, la página
> anterior (o un lienzo blanco) seguía quieta y no se sabía si el navegador hacía algo.

## Qué se ve

1. **Barra de avance** de 3 px bajo la barra de direcciones: nunca retrocede dentro de una carga y al
   terminar se llena y se desvanece (`LDS_FADE_MS`).
2. **Texto de estado** abajo a la izquierda (la tira de `link_preview`): «Connecting to HOST...»,
   «Waiting for HOST...», «Transferring data from HOST... 1.2 MB», «Opening HOST...». Un enlace bajo el
   puntero gana a este texto.
3. **Puntero de reloj** (`progress`, animado) donde el cursor sería la flecha.

## Contrato (puro: sin I/O, sin reloj propio, sin Cairo)

`lds_step(st, nav, phase, now, total, t_ms)` avanza el estado explícito `st` y devuelve la fracción
[0, 1]. `nav` es `nt_id` de la navegación a la vista; 0 = ninguna carga.

| Fase | Quién la pone | Tramo |
| :-- | :-- | :-- |
| `LDS_CONNECT` | `sf_config.phase_cb` al empezar cada salto | 0 → 0,20 |
| `LDS_WAIT` | `PREREQFUNCTION`: la petición sale | 0,20 → 0,40 |
| `LDS_RECEIVE` | llegan bytes del cuerpo | 0,40 → 0,75 (proporcional si se conoce el total) |
| `LDS_RENDER` | la página se construye y corre sus scripts | 0,75 → 0,97 |

Dentro de un tramo sin medida real el avance es asintótico en el tiempo: nunca llega al final por sí solo.
La fase viaja en el `nt_token` (atómica): el hilo de red la escribe, la ventana la lee.

`lds_text(phase, url, now, buf, cap)`: el host sale saneado a ASCII imprimible y acotado; sin host, `""`.

## Dado-Cuando-Entonces

- Dado una carga en `RECEIVE` al 60 %, cuando un salto vuelve a `CONNECT`, entonces la fracción no baja.
- Dado otra navegación (`nav` distinto), entonces empieza de 0.
- Dado `nav` 0 tras una carga, entonces fracción 1 y `lds_alpha` baja de 1 a 0 en `LDS_FADE_MS`.
- Dado `total` 0, negativo o menor que `now`, entonces no se divide por él y la fracción sigue en su tramo.
- Dado un host con bytes de control o UTF-8, entonces el texto los lleva como `%XX`.
- Dado un reloj que retrocede, entonces la fracción no baja y nada desborda.
