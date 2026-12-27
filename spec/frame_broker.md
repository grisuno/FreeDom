# frame_broker (`fbk_`) -- corredor de iframes y `postMessage` del lado confiable

Enmienda del dueno 2026-10-26: un host en allow.conf Y js.conf recibe iframes vivos y `postMessage`.
Cada iframe es **su propio documento en su propio worker confinado** (un proceso por documento, como
una pestana); el worker nunca ve a otro. El padre (confiable) lleva el arbol de frames y **media**
todo mensaje. Este modulo es la parte pura: registro del arbol y decision de enrutado.

## 1. Entradas / salidas
- `fbk_origin_of(url, out, cap)`: origen serializado `https://host[:puerto]` en minusculas; `"null"`
  (opaco) para `data:`, `about:`, `file:`, no-https o ilegible. Devuelve 0 / -1 (buffer chico).
- `fbk_table`: registro con tope `FBK_MAX_FRAMES` (16) y profundidad `FBK_MAX_DEPTH` (4). El frame 0 es
  el documento top.
- `fbk_add(t, parent, url, &id)`, `fbk_remove(t, id)` (quita el subarbol), `fbk_origin(t, id)`.
- `fbk_route(t, from, rel, child, target_origin, size, &dest)`: decide a quien llega un mensaje.

## 2. Dado-Cuando-Entonces
- Dado un frame `from`, cuando envia a `FBK_REL_PARENT` / `FBK_REL_TOP` / `FBK_REL_CHILD(child)`,
  entonces `dest` es ese frame; **hermanos y descendientes lejanos no son direccionables**.
- Dado `target_origin`: `"*"` entrega; `"/"` entrega solo si el destino tiene el origen del emisor;
  cualquier otro texto se PARSEA como URL y entrega solo si su origen coincide con el del destino
  (HTML §9.4.3: `https://a.com:443` y `https://a.com/x` son `https://a.com`; reCAPTCHA manda el
  puerto y sin esto su canal nunca se abria); lo no parseable => `FBK_DROP_ORIGIN`. Un origen opaco (`"null"`) nunca coincide con un exacto.
- Dado `size > FBK_MAX_MSG` (1 MiB) => `FBK_ERR_SIZE`. Frame inexistente/muerto => `FBK_ERR_FRAME`.
- Dado un mensaje entregado, `out->sender_origin` es el origen real del emisor (lo fija el padre; el
  worker no puede falsearlo).
- Dado `fbk_add` con padre inexistente, profundidad > 4, o tabla llena => error (fail-closed).

## 3. Garantias
Puro, sin I/O ni estado global, reentrante, entradas hostiles (todo texto es dato). Fuzzeado
(`make fuzz-fbk`). Fuera de alcance: serializacion del payload (structuredClone lo hace el worker),
la carga/pintado del iframe y el acceso DOM directo (cross-origin siempre denegado: no existe).

## 4. `frame_host` (`fh_`) -- el lado padre que conecta workers y corredor
Un `fh_host` por documento top trusted. Mantiene un `fbk_table` y **una pestana-worker por frame**
(`tab_open`, confinada como cualquier otra). Entradas: las ops que el worker anota
(`tab_ws_op` kinds `FRAME_OPEN` / `FRAME_CLOSE` / `FRAME_POST`). `FRAME_OPEN` lleva `url` o
`url<TAB>valor-de-sandbox`; qué se le permite al marco: `spec/frame_policy.md`.
- Dado `FRAME_OPEN` (token, url): `fbk_add`, baja el HTML por el **mismo fetcher con politica** de la
  pagina (`tab_fetch_fn`), carga el worker con `tab_set_frame_id(id)` y procesa las ops de su carga.
  Falla (fetch, fbk, worker) => el frame no existe (fail-closed, sin huecos en el arbol).
- Dado `FRAME_CLOSE`: cierra el subarbol (`fbk_remove` + `tab_close` de cada worker).
- Dado `FRAME_POST`: `fbk_route`; `FBK_DELIVER` => mensaje `origenEmisor\nrelacion\nJSON`
  (relacion: `p` si el emisor es el padre del receptor, `c<token>` si es su hijo; para el top que
  recibe de un nieto se usa el token del hijo del top que lo contiene). Al top se entrega por el
  callback `top_msg`; a un frame por `tab_ws_event(TAB_WSE_FRAME_MSG)`, y sus ops se procesan en
  seguida con un tope de profundidad (`FH_MAX_DEPTH`) contra ping-pong; lo que sobre espera al tick.
- `fh_tick` avanza el reloj virtual de cada frame y procesa sus ops; devuelve el proximo timer.
- **Carga en segundo plano (`fh_set_async`, 2026-11-22; solo la ventana).** Un `FRAME_OPEN` no
  carga el frame en el hilo de la GUI: un hilo propio baja el HTML y hace `tab_load_full`, y
  `fh_tick` **integra** los terminados (vista, URL, ops de su carga) en el hilo del dueño. Mientras
  haya cargas en curso `fh_tick` devuelve `<= FH_POLL_MS`. Un frame cerrado (o el host liberado)
  antes de terminar se **abandona**: el hilo cierra su propia pestaña al acabar; nada espera.
  Caso real: el episodio de jkanime abría 3 iframes del reproductor y la página quedaba en blanco
  hasta cargarlos en serie (6,8 → 14,3 s en la ventana). El headless no lo activa: su PNG sigue
  siendo la página con todos sus frames (determinista).
- Un frame no se pinta (documento oculto): reCAPTCHA v3 / BotGuard de fondo; el pintado visible es
  un hito aparte.

## 5. Pintado del frame (tanda 75, 2026-10-27)

- Dado un `<iframe src>` que el worker de un host allow∩js marco como vivo (`data-fzf`), cuando se arma
  la vista, entonces es un run `PV_IMAGE` de **elemento reemplazado** con `src = "freedom-frame:" + token + ":" + src` (§14)
  y tamano `width`/`height`/CSS (por defecto 300x150). Sin la marca sigue siendo el enlace
  "Embedded frame: ..." de siempre.
- Dado ese esquema interno, `render_doc` lo permite solo con imagenes activas (trusted ya las tiene) y
  **jamas lo resuelve ni lo pide a la red**; el pool de imagenes y `fetch_decode_image` lo excluyen.
- `frame_host` conserva la vista y la URL de cada frame (`fh_frame_view`) y un contador
  (`fh_generation`) que cambia cuando un frame carga, corre un timer o se cierra.
- El pintor (`paint_doc_surface`, extraido de `write_doc_png`, parametrizado por ancho) renderiza el
  documento del frame al ancho de su caja, recortado a su alto, y esa superficie ocupa la ranura de
  imagen del bloque. GUI: `refresh_frame_images` repinta cuando cambia la generacion. Headless
  (`--as-gui --download-png`): mismo `frame_host` via `ui_render_png_frames`.
- Garantias: el frame sigue siendo su propio worker confinado; el padre solo lee su vista. Un
  `<img src="freedom-frame:...">` de autor no abre red (esquema no resoluble) y solo muestra la
  superficie de un frame que el propio padre abrio.
- Limites declarados: el tamano de la superficie es el declarado (px) -- un `width:%` escala; el frame se
  pinta como instantanea (se refresca por generacion, no por cuadro); sin scroll interno ni frames
  anidados pintados; los iframes en blanco de JS (TinyMCE/JustPaste) aun no se pintan; **la ventana real
  no se ha visto con un frame visible** (perfil con JS apagado en este host): solo headless verificado.

### 5.1 Ventana real

Verificado en la GUI (Xvfb+weston, `FREEDOM_AS_HOST`, `FREEDOM_JS=allowlist`): el frame se pinta dentro de su caja.
El `<iframe>` se marca tras construir la primera vista, asi que la GUI registra la ranura de imagen del frame al
llegar sus operaciones (`ensure_frame_slots`), y todo re-render de la pagina usa las mismas capacidades que la
primera carga (`page_render_caps`), no las del toggle del usuario.

## 6. El frame como ventana: clic, `window.open` y popups (tanda 111, 2026-11-30)

Caso: el botón "Sign in with Google" es un `<iframe>` de `accounts.google.com`; el clic ocurre
DENTRO del frame y es el frame quien llama `window.open`. El popup habla con su `opener` (el frame),
y el frame con su padre por `postMessage` (§4). Doctrina: allow∩js recibe todo (`spec/popup_link.md`).

- **Uid de ventana por frame.** `fh_set_window_hooks(h, uid_fn, sink_fn, ctx)`: cada frame que se
  integra recibe un uid de `uid_fn` (el mismo espacio de uids que las pestañas: `popup_link` no
  distingue pestaña de frame). 0 = sin uid (headless, tests sin hooks).
- **Sumidero.** Tras CADA operación de un frame (carga, tick, mensaje, clic, evento) el host llama
  `sink_fn(ctx, uid, url, page)` con el `tab_page` del frame: el dueño lee de ahí las ops `WIN_*`
  (8..11), los `open_urls`/`open_tokens` (solo en gesto) y `open_dropped`. Con `page == NULL` el frame
  dejó de existir (el dueño hace `pl_gone`). El sumidero solo ENCOLA: nunca re-entra al host.
- **Vista viva.** Toda respuesta con vista (no solo el tick) reemplaza la vista del frame y sube la
  generación (antes un `postMessage` que mutaba el frame no se repintaba).
- `fh_window_click(h, uid, node)`: `tab_click` en el worker del frame (es un gesto: `open` válido),
  procesa sus ops. `fh_window_event(h, uid, kind, id, data, len)`: `tab_ws_event` (mensajes
  `WIN_MSG`/`WIN_CLOSED` del popup al frame). `fh_window_url(h, uid)`: URL actual del frame.
  `fh_frame_uid(h, url)`: el uid del frame cargado desde `url` (el pintor nombra frames por URL).
  Uid desconocido => -1, nada se ejecuta.
- **GUI.** Un clic dentro de la caja pintada de un frame se traduce a coordenadas del frame (escala
  caja/superficie), se hace el hit-test sobre el MISMO layout con que se pintó (`paint_doc_surface`:
  ancho de la caja, margen 0) y va a `fh_window_click`. El frame no recibe hover ni teclado todavía.

## 7. Consola del frame (tanda 114, 2026-12-01)

Firefox muestra en la misma consola los `console.*` y las excepciones de cada iframe; antes Freedom
los descartaba (el `tab_page.console` del frame se liberaba sin leer) y un widget como hCaptcha
fallaba en silencio.

- `const fb_buffer *fh_console(const fh_host *h)`: transcripción de TODOS los frames de este host,
  en orden de llegada, solo-anexar. NULL si `h` es NULL.
- **Dado** un frame cuyo worker escribe `console.log('x')` **cuando** el host procesa ese resultado
  **entonces** `fh_console` tiene una entrada más con ese texto; las entradas sin ubicación llevan
  como `file` la URL del frame (para saber DE QUÉ ventana vino).
- **Dado** el mismo resultado procesado otra vez (el worker devuelve su transcripción acumulada en
  cada respuesta) **entonces** no se duplica: cada slot recuerda cuántas entradas ya copió.
- **Dado** un frame que se cierra **entonces** sus líneas permanecen (como en Firefox) hasta que el
  host se libera (navegación del padre).
- Topes: los de `fb_buffer` (8192 entradas, 4 MiB); al llenarse marca `overflow`, nunca crece.
- GUI: Freebug lista la consola de la página y, a continuación, la de sus frames.

## 8. Ticks de frame fuera del hilo de la ventana (tanda 114, 2026-12-01)

Antes `fh_tick` hacía `tab_tick` SÍNCRONO de cada frame: un widget que calcula (la prueba de trabajo
de hCaptcha en su frame de desafío) congelaba la ventana entera mientras duraba.

- **Dado** un host asíncrono (`fh_set_async(h, 1)`, la GUI) **cuando** `fh_tick` encuentra un frame
  libre **entonces** lanza su tick con `tab_tick_async` y vuelve sin esperar; un tick en curso no
  se toca (los ms transcurridos se acumulan y van en el siguiente).
- **Dado** un tick terminado (`tab_async_done`: el evento de fin ya está señalado, sin bloquear)
  **cuando** llega el siguiente `fh_tick` **entonces** su resultado se procesa como cualquier otro
  (`frame_result`: vista, ops, consola, sumidero).
- Mientras haya un tick en vuelo, `fh_tick` devuelve a lo sumo `FH_POLL_MS` (sigue sondeando).
- Una operación síncrona sobre ese frame (mensaje, clic) espera el tick y descarta su resultado
  viejo (`tab_async_sync`, contrato de `tab`), como ya ocurre en la pestaña.
- Host síncrono (tests, headless): sin cambios.

## 9. Geometría y puntero del frame (tanda 115, 2026-12-01)

- **Geometría.** El pintor maqueta el documento del frame para pintarlo; de ESA maquetación sale su tabla
  de geometría (`paint_doc_surface` con `paint_geom`) y `fh_set_geometry` la entrega al worker del frame
  antes de su siguiente tick (job asíncrono, como el documento principal), solo cuando cambió (hash). Sin
  ella todo `offsetWidth`/`getBoundingClientRect` del frame era 0 y hCaptcha calculaba `drawImage(icono,
  NaN, …)`. Mismo doble gate que la página: el worker solo la acepta con red concedida.
- **Puntero.** Una pulsación dentro de la caja pintada de un frame CAPTURA el puntero en ese frame hasta
  soltar (Firefox): `pointerdown,mousedown` al nodo bajo el puntero, cada movimiento `pointermove,mousemove`
  al mismo nodo (burbujea a los listeners de `document`/`window` que usa un arrastre) aunque el puntero salga
  de la caja, y al soltar `pointerup,mouseup` y un `click` solo si no hubo desplazamiento (> 3 px). Las
  coordenadas son locales al frame. El documento de arriba no ve nada de esa pulsación (`fh_window_mouse`).
- **Frames posicionados.** El hit-test recorre la capa posicionada de arriba abajo antes del flujo (como el
  de texto); un frame dentro de una caja `absolute` se encuentra en su sub-maquetación. Si una caja
  posicionada lo cubre, decide el `z-index` del ancestro del frame que es hermano del oclusor en su
  contexto común (el envoltorio `relative; z-index:1` del desafío de hCaptcha sobre su fondo `fixed;
  z-index:0; opacity:.05`).
- **Imágenes del frame.** Se cargan también sus `background-image` CSS, y las superficies decodificadas se
  reutilizan entre repintados por URL (`img_memo`, `spec/img_memo.md`), vaciadas al cambiar de página.


## 10. Teclado, hover, `load` y ventanas de frames (tanda 116, 2026-12-02)
- **Hover:** mover el puntero sobre la caja pintada de un frame entrega `pointerover,mouseover,
  pointermove,mousemove` al nodo bajo el puntero (cada 30 ms como mucho) y `pointerout,mouseout`
  al salir (`frame_hover` en la ventana, `fh_window_mouse`).
- **Teclado:** un clic en un frame le da el teclado (`fkey_uid`, quita el foco de los controles de la
  ventana); cada tecla va a `fh_window_key` → `document.activeElement` del frame: `keydown`,
  `keypress` si es carácter, la edición del control de texto con su `input` (salvo
  `preventDefault`), `keyup`. La página principal recibe lo mismo (`hostkey`) si ningún control de la
  GUI tiene el foco; `default_prevented` 2 = lo tomó un control de texto (la ventana no desplaza
  ni ejecuta atajos).
- **Foco:** `activeElement`/`hasFocus()` reales: `mousedown` no cancelado enfoca el elemento
  enfocable más cercano (o `body`), `focus()`/`blur()` lo mueven y disparan `focus`/`blur`/
  `focusin`/`focusout`.
- **`load` del iframe:** el padre avisa al documento padre cuando el frame termina de cargar (o
  falla): `origin\nl<token>\n\nnull`, y el shim dispara `load` en el `<iframe>` con ese token. Un
  iframe en blanco dispara `load` en una tarea al conectarse (HTML 7.3.1).
- **`contentWindow`:** `null` si el iframe no está conectado. Mismo origen = una **Window entera**
  (Proxy): `eval`, constructores y temporizadores de este reino, su `document`, `location` del frame,
  `parent`/`top`, `window===self`. BotGuard de Google evalúa su programa con
  `iframe.contentWindow.eval(...)` sobre `/_/bscframe`; sin eso devolvía `not a function` y
  `MI613e` llevaba ese diagnóstico. Otro origen = solo `postMessage`/`location` (cuyos getters
  lanzan `SecurityError`). Tests: `test_blank_iframe_window_has_location`,
  `test_frame_load_event_reaches_parent`, `test_frame_keyboard`.
- **Vídeo en frames:** cada worker de frame recibe el decodificador del padre
  (`fh_set_media_decoder`, spec/media_frames.md). Test: `test_frame_draws_its_video`.

## 11. Ventanas con nombre y origen tras una redirección (tanda 118, 2026-12-04)

Caso: el desafío de reCAPTCHA (`bframe`, `name="c-x"`) hace `parent.frames["a-x"].postMessage(m, o, [port])`.

- `FRAME_OPEN` lleva `url` o `url\nname`; el frame nace con ese `window.name`.
- El padre dice a cada frame qué ventanas alcanza (`tab_set_frame_names`, antes de sus scripts): su
  `serial nombre`, y `p|t serial nombre` por cada frame de su padre / del documento top. Si el conjunto
  cambia, se le repite antes de su próximo mensaje o tick (mensaje de relación `n`).
- `parent.frames[nombre]`, `parent[i]`, `parent.length`, `top...`: proxies. `window[nombre]`, `window[i]` y
  `window.length` en el documento que los contiene.
- `FBK_REL_SERIAL`: cualquier frame vivo del árbol por su **serial** (nunca reutilizado). En HTML toda
  ventana del árbol es alcanzable navegando; lo que protege es `targetOrigin` y el origen del emisor, que
  fija el padre. El receptor ve `e.source` con relación `s<serial>`.
- **Origen real:** un frame cuya URL redirige es el documento del destino: `tab_report_final_url` lo
  informa el fetcher y `fbk_set_url` corrige el origen antes de procesar ningún mensaje suyo. El pintor
  sigue nombrándolo por el `src` que pidió la página.

## 12. Viewport del frame = caja pintada (tanda 126)

- **Dado** un iframe, **entonces** su viewport es el tamaño con que se pinta (`frame_view_size`, la misma
  función para pintor y puntero), nunca 300×150 escalado; sin tamaño declarado valen `PV_FRAME_DEF_W/H`
  o su `aspect-ratio` (`frame_auto_height`).
- **Dado** que ese tamaño cambia, **entonces** la página recibe `resize` en su ventana
  (`test_viewport_change_fires_resize`); un reproductor que se coloca con `innerHeight` lo necesita.
- Su motor MSE: `spec/mse.md`.

### 12a. La caja se conoce desde el primer script (tanda 168)

- **Dado** un frame que carga, **entonces** su hilo pregunta a la ventana por su caja antes de ejecutar nada
  (`fh_set_layout`, `view` NULL): `innerWidth`, `vh` y `@media` son los suyos desde la primera línea (eran 1920×1080).
- **Dado** un script de carga que mide, **entonces** la ventana maqueta el documento del frame en esa caja
  (`TAG_LAYOUT`, `spec/js_geom.md` §11); antes todo medía 0. Sin caja en la página actual nadie contesta y sigue como antes.
- **Dado** un iframe añadido por el autor o por un script, **entonces** la vista que viaja con su apertura ya lo trae
  marcado (`jt_scan_frames` antes de derivarla).
- **Dado** `width:0; height:0` (o los atributos a 0), **entonces** mide 1×1, lo mínimo que se pinta, no 300×150
  (`frame_zero_size`).
- Un frame dentro de otro también (§14). Fuera de alcance: el modo headless sigue sin medida durante la carga.
- Prueba: `test_loading_frame_knows_its_box`.

### 12b. `vh` y `@media` del frame (tanda 149)

El frame se carga antes de conocer su caja. Cuando llega la geometría (`OP_GEOM`), el worker de un frame
(`frame_id > 0`) adopta `view_w × view_h` como viewport de la cascada (`child_frame_viewport`): descarta
los estilos computados y el siguiente tick re-deriva la vista; `tick_frame` pide ese tick aunque el frame
no tenga timers. **Dado** un iframe de 500×200 con `padding: 25vh` **entonces** son 50 px (eran 270: el
texto quedaba fuera de la caja). La página de una ventana conserva el viewport con que se cargó. El fondo
del `<html>` cubre toda la caja del frame aunque el documento sea más corto.

## 13. El fragmento pedido se conserva (tanda 157)

El documento de un frame es la URL final **con el `#fragmento` que se pidió** (`url_document`, puro; el de la
redirección gana si lo trae). hCaptcha pasa su configuración en el fragmento: sin él sus frames salían vacíos.

## 14. `target` y navegación desde un frame (tanda 158)

`target` de un enlace o formulario nombra la ventana que lo recibe (HTML §7.3.1.7; `__toTarget`, `__followTarget`):

| `target` | Destino |
| :-- | :-- |
| vacío, `_self` | la propia ventana |
| `_top`, `_parent` desde un frame | la pestaña, por el corredor del padre, que aplica su política de navegación |
| un nombre con frame | ese frame |
| `_blank`, o un nombre sin frame | pestaña nueva; `noopener` salvo `rel=opener` |

## 15. Un mensaje no hace esperar a la ventana (tanda 158)

`win_drain` entrega los eventos entre ventanas desde el bucle.

- **Dado** un frame que está ejecutando un script (`fh_window_busy`), **cuando** le llega un evento, **entonces** la acción
  espera en la cola y se mira de nuevo a los 8 ms; las posteriores para la **misma** ventana esperan detrás (conservan el
  orden) y las de otras ventanas pasan.
- **Dado** un evento para la página de delante o uno de sus frames, **entonces** no se recoge el trabajo en curso de la página.
- **Dado** una cola a más de la mitad, **entonces** se entrega aunque haya que esperar: un mensaje no se pierde.

Reddit al cargar: de 2,5–3,8 s de ventana bloqueada a 0 en tres cargas (`make gstall`).

## 14. Cada frame tiene su nombre, y los frames se anidan (tanda 169)

- El pintor nombra un frame por los tokens de sus `<iframe>` (`data-fzf`) desde la página hacia abajo, y su dirección:
  `3.1:https://…` (`fh_name_url`, `slot_named`). Por dirección sola, dos iframes de la misma eran uno.
- **Dado** dos `<iframe>` con el mismo `src`, **entonces** cada uno pinta su documento, mide su caja y recibe sus clics.
- **Dado** un `<iframe>` dentro del documento de un frame, **entonces** se pinta en su caja (`frame_window_in`; su imagen se
  dibuja al conocer la caja, en `blit_frame_box`), conoce su tamaño desde el primer script (`frame_box`) y recibe el
  puntero con las coordenadas de las dos cajas compuestas (`frame_node_at`). Antes no se pintaba ni se podía pulsar.
- **Dado** un `<iframe>` más estrecho que su fila, centrado o dentro de una línea de texto, **entonces** el clic usa el
  rectángulo que pintó el pintor (`frame_in_row`). Antes la coordenada x se escalaba con el ancho de la fila, y el que iba en
  una línea no recibía ninguno.
- Un token falsificado por la página solo puede nombrar otro frame de esa misma página: no abre nada.
- Prueba: `test_same_address_frames_are_told_apart`. Pintado, medida y clic, solo en la ventana real.

## 16. `<iframe srcdoc>`

El worker pide `about:srcdoc` con el texto del atributo (≤ 1 MiB); **el padre pone la dirección**, que es la de quien incrusta: el
worker no puede elegirla. Gana a `src`, que ni se pide.

- **Dado** un `srcdoc`, **entonces** no se descarga nada: el texto se carga en su propio worker confinado, con el origen, la base,
  la CSP entera, la política de `Referer` y el `sandbox` (cruzado con el suyo) de quien lo incrusta (`job_written`).
- **Dada** una CSP que prohíbe scripts en línea, **entonces** tampoco corren dentro: escribir un marco no es una salida.
- **Dado** `sandbox` sin `allow-same-origin`, **entonces** su origen es opaco: sin cookies, y la página no puede leerlo.
- **Dado** un marco así que navega a la dirección de quien lo incrusta (`location.reload()`, `<form>` sin `action`), **entonces** no
  pasa nada: esa dirección no es la suya y cargaría la página dentro de sí misma. A cualquier otra, navega como un marco más.
- Diferencias con Firefox: dentro, `location.href` es la dirección de quien incrusta y no `about:srcdoc`; `contentDocument` es una copia
  de lo escrito, no el documento vivo; `reload()` no recarga; los content scripts de extensiones no entran.
