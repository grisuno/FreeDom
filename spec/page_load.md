# page_load (`pgl_`) e image_loader (`il_`): la ventana nunca espera a una página

**Problema medido (2026-12-03, `make gstall`).** La carga entera corría en el hilo que dibuja y lee el
teclado: scripts, red de subrecursos, fuentes e imágenes. Con GitHub y jkanime la ventana no respondió durante
más de 25 s. Además el «render progresivo» pintaba el HTML parcial de la página NUEVA con `cur_top` de la
ANTERIOR: sus scripts corrían con el origen, las cookies y la confianza de otro sitio. Se retira.

## Contrato
- **Dado** un documento descargado, **cuando** llega a la ventana, **entonces** su carga (`pgl_run`) corre en un
  hilo propio con su worker, su política y su origen ya fijados en el hilo de la ventana; la página anterior
  sigue en pantalla, viva y desplazable, hasta que la nueva está lista (Firefox).
- **Dado** Detener, otra navegación o el cierre de la pestaña, **cuando** la carga está en curso, **entonces** el
  worker muere (`tab_set_cancel`) y su resultado se descarta por la identidad de su `nav_token`.
- **Dado** un cambio de pestaña, **entonces** la carga sigue y se muestra al volver.
- **Ningún hilo lee la ventana sin cerrojo:** un contexto de red (`gui_net_ctx`) lleva el origen y la confianza
  de SU página; las listas y la identidad se leen bajo `g_net_mu`, y lo que la petición usa después es copia suya.
- **Fuentes:** la página se muestra con la fuente de reserva y cambia cuando llegan (`font-display: swap`).
  `pgl_fonts_run` descarga en un hilo por la puerta de siempre; `pgl_fonts_apply` registra en el de la ventana y
  **no tiene forma de abrir red** (una cara que no está en el memo se omite).

## `image_loader`
- Un cargador por página, con su propio worker confinado que solo decodifica (bytes hostiles, sin JS ni DOM) y
  `FC_IMG_THREADS` hilos de descarga. `il_request(href)` vuelve al instante; cada resultado se escribe como un
  puntero en la tubería de la ventana con el `uid` del cargador.
- La política por imagen ya la aplicó `rd_build`; el fetch es el mismo con puerta, con el origen de su página.
- `il_close` no espera: lo pendiente se descarta y el último hilo libera.
- Topes: `IL_MAX_PENDING` peticiones en cola (la siguiente se rechaza y la imagen muestra su `alt`).

## Errores
| Causa | Resultado |
| :-- | :-- |
| no hay worker / hilo | la carga se hace en el hilo de la ventana, como antes (nunca se pierde la página) |
| worker muerto o cancelado | `TAB_ERR_*`; «Failed to render page in sandbox.» o descarte |
| imagen que no llega o no decodifica | `il_result.pixels.data == NULL` |

## Primera pintura antes de los scripts (`TAG_PREVIEW`)
**Medido:** github.com tardaba ~17 s en blanco (su JS); Firefox pinta el HTML+CSS y deja los scripts para después.
- **Dado** un documento con scripts externos o ≥ `FC_PREVIEW_SCRIPT_BYTES` de inline, y un padre que lo pidió
  (`tab_set_preview`), **cuando** las hojas están y va a correr el primer script, **entonces** el worker manda
  `[TAG_PREVIEW][título][vista]` una vez. `<noscript>` sigue oculto: los scripts van a correr.
- **Dado** que la página completa no llegó en `FC_PREVIEW_HOLD_MS`, **entonces** la ventana muestra esa vista: se
  desplaza, sus enlaces navegan, sus imágenes cargan; no tiene JS todavía y el indicador de carga sigue.
- **Cuando** llega la página completa, **entonces** la sustituye conservando scroll, foco, texto tecleado e imágenes.
- **Dado** que los scripts mataron al worker, **entonces** queda la vista previa con un aviso, no una página de error.
- La vista es dato del worker como cualquier otra: pasa por el mismo `read_view` y el mismo `rd_build`.
