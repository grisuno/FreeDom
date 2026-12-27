# Especificación: `browser` — navegador GUI mínimo

> Hito 5+ — Navegador funcional con ventana Wayland: barra de URL, botones
> Atrás/Adelante, y renderizado de páginas vía `tab`/`secure_fetch`.

## 1. Propósito

`browser` es la capa pura de estado y navegación del navegador GUI. Mantiene el
historial de URLs, la posición actual, la URL en edición y el último contenido
renderizado (título + texto). No realiza I/O: la orquesta gráfica de Wayland/Cairo
pide una acción y `browser` responde con el nuevo estado y, opcionalmente, una
petición de carga (fichero local o URL `https://`).

## 2. Estado

```c
typedef struct browser_state {
    char **history;      /* URLs visitadas; history[0] es la primera */
    size_t history_len;
    size_t history_cap;
    size_t history_pos;  /* índice de la página actual; < history_len */

    char   url_bar[1024]; /* URL en edición */
    size_t url_bar_len;
    size_t url_bar_cursor; /* posición del cursor en url_bar */

    char  *page_title;   /* último título renderizado; owned */
    char  *page_text;    /* último texto renderizado; owned */
    int    loading_error; /* último error de carga (0 = éxito) */

    char **exceptions;   /* hosts con override de TLS débil (sesión) */
    size_t exceptions_len;
    size_t exceptions_cap;
} browser_state;
```

## 3. Contrato de navegación

- `browser_init(state)` → inicializa el historial vacío y la URL por defecto
  `about:blank`.
- `browser_navigate(state, url)` —
  - Si `url` empieza con `https://`, la GUI debe usar `secure_fetch` para
    obtener el HTML y luego `tab_load` para renderizar.
  - Si no, la GUI debe tratar `url` como ruta local y leer el fichero.
  - Tras una carga exitosa, se añade `url` al historial **después** de
    `history_pos`, descartando las entradas futuras (comportamiento Atrás/Adelante
    estándar). `page_title` y `page_text` se actualizan.
  - Si falla, `loading_error` se establece y `page_text` muestra un mensaje de
    error seguro (sin contenido remoto parcial).
- `browser_back(state)` → retrocede en el historial si es posible.
- `browser_forward(state)` → avanza en el historial si es posible.
- `browser_set_url_bar(state, url)` → copia `url` a `url_bar` para edición.
- `browser_commit_url_bar(state)` → toma el contenido de `url_bar` y llama a
  `browser_navigate`.
- `browser_add_exception(state, host)` / `browser_is_exception(state, host)` →
  lista de hosts para los que la GUI usará `SF_POLICY_PERMISSIVE` (TLS 1.3 y KE
  híbrido obligatorios, certificados débiles permitidos como override explícito).

- `browser_set_page(state, title, text, error)` → almacena título y texto. El
  contenido procede de un documento hostil y puede venir en codificaciones legadas
  (Latin-1) cuyos bytes altos son **UTF-8 inválido**. Como `cairo_show_text` rechaza
  UTF-8 inválido y deja de pintar el resto del fotograma, `browser_set_page`
  **sanea** título y texto a UTF-8 bien formado, sustituyendo por `?` cualquier byte
  que no forme una secuencia válida (salida nunca más larga que la entrada).
  *(Pendiente: transcodificación real según el charset declarado para mostrar los
  acentos en vez de `?`.)*

### 3b. Entradas del mismo documento (`history.pushState`, 2026-09-30)

Cada entrada del historial lleva un **id de documento**. `browser_navigate` abre un documento
nuevo; `browser_push_state(bs, url)` agrega una entrada del **mismo** documento que la actual
(descartando las futuras, como una navegación) y `browser_replace_state(bs, url)` cambia la
URL de la entrada actual sin tocar su documento. Ninguna de las dos borra la página ni pide
una carga. Las entradas de un documento son siempre **contiguas** (toda inserción descarta lo
que hay adelante), así que el índice de una entrada dentro de su documento
(`browser_doc_index`) es su distancia al comienzo de la corrida: es exactamente el índice que
el worker lleva en su propio `history`. `browser_entry_doc(bs, pos)` expone el id para que la
GUI decida, al ir Atrás/Adelante, entre **popstate** (mismo documento: sin recarga) y recarga.
`url_is_allowed` sigue aplicando a toda URL que entra al historial.

### 3b'. Scroll por entrada (tanda 103, 2026-11-23)

`browser_set_entry_scroll(bs, y)` / `browser_entry_scroll(bs)`: cada entrada guarda el
desplazamiento con el que se la dejó (`history_scroll`, paralelo a `history_doc`; viaja al
`stash` y vuelve con él). La GUI lo escribe al salir de una entrada (fragmento, Atrás/Adelante) y
lo lee cuando un Atrás/Adelante del MISMO documento aterriza (`spec/anchor.md` §3). Una entrada
nueva empieza en 0; un valor no finito se ignora y uno negativo se guarda como 0.

### 3c. Navegación provisional y Detener (tanda 97, 2026-11-22)

Una navegación de red tarda; hasta que la respuesta llega la página vieja sigue en pantalla.
La entrada nueva del historial es **provisional** hasta que la carga se confirma (Firefox
confirma la entrada recién cuando llega el documento): detener la carga, una descarga en vez
de un documento o abandonar la pestaña no deja entradas fantasma ni destruye el futuro.

- `browser_navigate` / `browser_back` / `browser_forward` abren una navegación pendiente. Si
  `browser_navigate` descarta entradas futuras, las **guarda** (no las libera) hasta confirmar.
- `browser_commit_pending(bs)` — llegó el documento (o la página de error): la entrada queda,
  las futuras guardadas se liberan. Sin pendiente, no hace nada.
- `browser_abort_pending(bs)` — **Detener**: devuelve el historial exacto de antes (posición,
  entradas futuras restauradas, entrada provisional liberada) y la barra de URL muestra la
  entrada actual. Devuelve 1 si revirtió algo, 0 si no había pendiente.
- `browser_redirect_entry(bs, url)` — una redirección de la ventana (extensión) cambia la dirección de la
  entrada en curso, pendiente o no: un documento nunca queda bajo la dirección de la que fue desviado.
- `browser_has_pending(bs)` — 1 mientras hay una navegación sin confirmar.

Dado-Cuando-Entonces:

- **Dado** A, B confirmadas y Atrás a A (confirmada) **cuando** se navega a C y se detiene
  **entonces** el historial es A, B con posición en A, se puede ir Adelante a B y la barra dice A.
- **Dado** A confirmada **cuando** se navega a B y se confirma **entonces** el historial es A, B.
- **Dado** A confirmada **cuando** se navega a B y, antes de confirmar, a C **entonces** B se
  descarta (la nueva reemplaza a la pendiente): historial A, C; detener deja solo A.
- **Dado** A, B, C confirmadas en C **cuando** Atrás dos veces sin confirmar y se detiene
  **entonces** la posición vuelve a C (varios pasos son UNA navegación pendiente).
- **Dado** una navegación pendiente **cuando** la página vieja llama `pushState`/`replaceState`
  **entonces** `BROWSER_ERR_PENDING` y el historial no cambia (fail-closed: el documento viejo
  no escribe sobre la entrada provisional).
- `browser_free`/`browser_init` liberan también las entradas guardadas (sin fugas).

La GUI llama a confirmar en la entrega de la carga (éxito, error o primera pintura, `spec/page_load.md`) y
en toda carga síncrona (archivo, `about:`), y a detener desde el botón (recarga ⇄ X mientras
carga), `Esc` fuera de la barra de URL, al abandonar la pestaña y cuando la respuesta es una
descarga. Detener también sube la generación de red: el resultado en vuelo se descarta.

## 4. Garantías de seguridad

- Solo se cargan URLs `https://` o ficheros locales; cualquier otro esquema se
  rechaza antes de tocar la red.
- El contenido remoto se parsea/ejecuta solo dentro del worker `tab` confinado.
- Los mensajes de error no incluyen texto plano del contenido remoto.
- El texto a renderizar se normaliza a UTF-8 válido: un documento malformado no
  puede envenenar el renderer ni dejar la ventana en blanco.
- El historial no persiste en disco (Zero Knowledge por defecto).

## 4b. Estado de aviso transitorio (toast)

- `browser_set_status(bs, msg, now_ms)` guarda un aviso breve (p. ej. "blocked: insecure http link"
  cuando se pulsa un enlace inseguro) copiando `msg` (truncado a `BROWSER_STATUS_MAX`) y fijando su
  caducidad en `now_ms + BROWSER_STATUS_DURATION_MS`. `msg` vacío o `NULL` lo limpia.
- `browser_status_text(bs, now_ms)` devuelve el aviso si sigue vigente a `now_ms`, o `NULL`.
- El reloj `now_ms` (milisegundos monótonos) lo aporta el llamante: el módulo no hace llamadas de
  tiempo, así que es puro y testeable. Una navegación real (navigate/back/forward) descarta un aviso
  pendiente para que no sobreviva al cambio de página. El temporizado y la capacidad viven en
  `BROWSER_STATUS_DURATION_MS` / `BROWSER_STATUS_MAX` (sin números mágicos en el código).

## 4b. Pestañas cerradas recientemente (Ctrl+Shift+T)

`browser_closed` es un anillo de las últimas `BROWSER_CLOSED_MAX` (10) URLs de pestañas
cerradas, **solo en RAM** (Zero Knowledge: nunca se persiste ni sobrevive a la ventana).

- **Dado** pestañas cerradas A, B, C **cuando** `browser_closed_pop` tres veces **entonces**
  devuelve C, B, A (la más reciente primero) y luego 0.
- **Dado** el anillo lleno **cuando** se cierra otra **entonces** se descarta la más vieja.
- URL `NULL`, vacía o de `BROWSER_URL_MAX` bytes o más ⇒ `BROWSER_ERR_INVALID_URL`, sin
  tocar el anillo. `pop` con `cap` menor que la URL ⇒ 0 y la URL queda.

## 4c. Historial con la ventana bloqueada (`browser_seal`)

- **Dado** que se bloquea, **entonces** toda entrada que no es del documento abierto (ni del que Detener devolvería), y
  toda pestaña cerrada, se sustituye por su texto cifrado (`browser_recode`, del llamador). Posiciones, ids y scroll no cambian.
- **Dado** que se desbloquea, **entonces** cada entrada cifrada vuelve a su sitio; las que la página añadió mientras tanto se quedan.
- **Dado** una entrada cifrada, **entonces** Atrás/Adelante no van a ella (`NO_BACK`/`NO_FORWARD`): el texto cifrado no es una dirección.
- Si una entrada no se puede cifrar se queda como estaba; si no se puede descifrar, sigue inalcanzable. Una pestaña cerrada
  cuyo texto cifrado no cabe se olvida.

## 5. Qué queda fuera de alcance

- Layout de cajas/CSS/imágenes: el renderizado es texto extraído (igual que
  `freedom-view`).
- Pestañas múltiples: una sola pestaña por ventana.
- Favoritos/historial persistente: se mantiene sólo en memoria.
- Indicadores de carga/progreso: síncrono por ahora.

## 6. Pruebas

- Historial vacío: back/forward no hacen nada.
- Navegar tres páginas, retroceder y avanzar.
- Navegar desde el medio del historial descarta el futuro.
- `browser_commit_url_bar` con URL local vs `https://`.
- Rechazo de esquemas no permitidos.
