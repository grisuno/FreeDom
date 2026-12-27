# csp — ¿puede este documento ejecutar sus manejadores en línea?

Módulo puro `csp` (`csp_`): los manejadores en línea. Una inyección `<img src=x onerror=…>` que la
política del sitio prohíbe **no corre**. El resto de la política: «Lo que la política aplica», abajo.

## Contrato

- `csp_inline_attr_ok(lista, n)`: la lista de políticas de un `Content-Security-Policy` (separadas
  por coma). 1 solo si **todas** admiten manejadores en línea.
- `csp_headers_inline_attr_ok(líneas)`: las cabeceras `nombre: valor\n` de una respuesta. Todas las
  `Content-Security-Policy` cuentan; `-Report-Only` no. `NULL` (no se sabe con qué cabeceras llegó)
  ⇒ 0.

## Regla (CSP 3 §4.2.3, §6.1.11, §6.7.3.2)

- Dado una política, la directiva que manda es `script-src-attr`; si falta, `script-src`; si falta,
  `default-src`; si ninguna está, admite. De una directiva repetida vale la primera.
- Admite si su lista tiene `'unsafe-inline'` y **no** tiene ningún nonce, hash ni `'strict-dynamic'`
  (que lo anulan). Sin distinguir mayúsculas.
- `'unsafe-hashes'` con el hash del manejador: no se calcula ⇒ se deniega (falla cerrado).
- **Un worker no lleva nonce**: si la directiva efectiva (`worker-src`, `child-src`, `script-src` o
  `default-src`) contiene `'strict-dynamic'`, el worker se admite (como Chrome y Firefox: Google
  reCAPTCHA carga `webworker.js` desde un `script-src` con nonce y `'strict-dynamic'`). Una
  `worker-src 'none'` o `child-src 'none'` explícita sigue denegando, porque no cae a `script-src`.
  La lista `'strict-dynamic'` no anula las demás fuentes para workers (`https:` sigue valiendo).

## Quién pregunta

- El padre, con las cabeceras del fetch que entregó **ese** documento: `tab_set_inline_handlers`
  (apagado por defecto) ⇒ bit `TAB_NET_INLINE_BIT` de `OP_LOAD`, que solo existe con red concedida
  (allow∩js).
- El worker, con los `<meta http-equiv=content-security-policy>` del documento analizado
  (`hp_config.strip_event_handlers == 0` ⇒ `hp_parse` los lee y, si alguno lo prohíbe, quita los
  `on*` igual que siempre).
- Todo otro host conserva la regla anterior: los `on*` se quitan al analizar.

Los manejadores en sí: `spec/js_dom.md` «Manejadores en línea».

## Lo que la política aplica (`csp_match`, `csp_request`)

`csp_match` (`cspm_`, puro) responde si una lista de políticas admite una dirección, un texto en línea
o `eval`. `csp_request` (`cspr_`, puro) lo pregunta para una petición: de su destino (`rqm_dest`) saca
la directiva, y de `rqm_ask` quién pide, con qué política y con qué elemento (`nonce`, `inserted`).

| Qué | Directiva | Quién juzga |
| :-- | :-- | :-- |
| script, módulo, worker, hoja, `fetch`, medio | la suya | el worker antes de pedir **y** el padre |
| `<img>`, fondo CSS, fuente | `img-src`, `font-src` | el padre (la ventana las pide) |
| **cada salto de una redirección** | la de la petición | el padre, sin mirar la ruta (CSP 3 §7.6) |
| documento de un `<iframe>`, y sus saltos | `frame-src` de quien incrusta, también si el marco se navega a sí mismo (`'self'` es la página: `csp_self`) | worker y padre |
| envío de formulario | `form-action` | el worker (envío por script) y la ventana |
| `<style>` | `style-src-elem` | el worker: sin permiso, esa hoja no cuenta |
| `style="…"` del código recibido | `style-src-attr` | el worker: se quita al analizar |

- **La política es de quien pide, no de la pestaña**: la petición de un iframe lleva la del iframe.
- **`<meta>`**: el worker analiza el documento y entrega al padre sus políticas (`TAG_POLICY`) antes de
  pedir nada. El padre las SUMA a las de las cabeceras: un worker comprometido solo puede cerrar más.
- **El elemento viaja con la petición**: la línea de destino admite `:script+=NONCE` (`+` = lo insertó un
  script; `=` = su nonce). Así un script admitido por su nonce lo sigue siendo tras una redirección, y
  uno admitido por su dirección se vuelve a juzgar en cada salto.
- Una respuesta de la caché que llegó por redirección se juzga por su dirección final.
- La política acompaña al documento en su primera pintura y al volver a pintarse.
- La precarga (`prefetch`) lleva el nonce del elemento; un documento que nombra
  `content-security-policy` en su código no se precarga (su `<meta>` aún no se ha leído). Lo que la
  precarga rechaza por política (`PF_REFUSED`) lo vuelve a pedir el worker, y se juzga con su elemento.

### Dado-Cuando-Entonces

- Dado `script-src 'self'`, cuando `/r.js` redirige a `https://b.test/x.js`, entonces `b.test` no recibe
  ninguna petición y el script no corre. Igual para hoja, imagen, `fetch`, XHR e iframe.
- Dado `script-src 'nonce-N'`, cuando un `<script nonce=N>` redirige a otro host, entonces corre.
- Dado `img-src 'self'`, cuando la página trae `<img>` o un fondo de `b.test`, no salen.
- Dado `form-action 'self'`, cuando se envía un formulario a `b.test`, no sale y la página sigue.
- Dado `style-src 'self'`, un `<style>` sin nonce ni hash no pinta; `el.style.color = …` sí.
- Dado una página sin política, nada cambia.

- Dado `style-src 'self'`, cuando un script escribe `style` con `setAttribute`, un `Attr`, `innerHTML` y similares, entonces no
  se aplica y borra el estilo en línea que hubiera; lo puesto por `el.style`, o copiado con `cloneNode`, sí (tanda 175;
  `dom_set_style_gate`: el único punto por el que pasan).
- Dado un vídeo que se reproduce con un clic, entonces su dirección, cada lista, segmento, espejo y salto se juzgan con la
  política del documento que lo contiene (la del iframe, si es suyo). Rige
  `media-src`; si la dirección la nombra un script del iframe (`video_scan`), vale también lo que admita `connect-src`, que es
  como la pediría él. Si no, no sale nada y se avisa.

## Fuera de alcance

`report-uri`/`report-to` (delatan la visita). La redirección de un formulario ya enviado (los navegadores
no coinciden). Una imagen `data:` (no sale nada a la red).
`frame-ancestors`, `sandbox` y `frame-src`: `spec/frame_policy.md`.
