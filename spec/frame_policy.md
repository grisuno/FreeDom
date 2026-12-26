# frame_policy — quién puede enmarcar un documento y qué puede hacer un marco

Módulo puro `frame_policy` (`frp_`). Sin él, cualquier página de confianza podía enmarcar la banca o el
correo de otro sitio y poner encima un botón falso (*clickjacking*), y `<iframe sandbox>` no quitaba nada.

## 1. `frp_embed_ok(cabeceras, csp, origen, ancestros, n)`

`cabeceras`: líneas `nombre: valor\n` de la respuesta que entregó el documento. `csp`: sus políticas
(`cspm_from_headers`). `ancestros`: los orígenes serializados de todos los marcos por encima, hasta la pestaña.

- **Dada** una política con `frame-ancestors`, **entonces** cada ancestro debe coincidir con alguna fuente de
  **cada** política que la declare; `'none'` o una lista vacía no admiten a nadie; la ruta de una fuente no
  cuenta; `X-Frame-Options` se ignora (CSP 3 §6.4.2.1). `frame-ancestors` no cae a `default-src`.
- **Dada** ninguna, manda `X-Frame-Options` (HTML §7.4.3), con todas sus cabeceras y comas como un conjunto sin
  distinguir mayúsculas: `DENY` nunca; `SAMEORIGIN` si todos los ancestros tienen el origen del documento;
  varios valores distintos con uno conocido, nunca; un valor desconocido solo no restringe.
- Un ancestro opaco (`"null"`) no coincide con nada.
- Cabeceras desconocidas (`NULL`) = sin restricción, como el resto de CSP.
- Un documento rechazado no llega a un worker; el `<iframe>` recibe `load` (como en un navegador, que muestra
  su página de error) y la consola lo explica.

## 2. `frp_sandbox(tokens, n)` — `<iframe sandbox>` y la directiva `sandbox` de CSP

Devuelve lo que el marco **conserva**. Sin atributo (`NULL`) todo; atributo vacío, nada; un token desconocido no
da nada. Un marco nunca tiene más que el que lo contiene: el padre cruza los conjuntos.

| Falta | Efecto (padre) |
| :-- | :-- |
| `allow-scripts` | se carga con JS apagado y sin manejadores en línea |
| `allow-same-origin` | origen `"null"` para mensajes y ancestros; sin `document.cookie` |
| `allow-popups` | sus `window.open` se descartan |
| `allow-forms` | sus envíos `POST` se descartan |
| `allow-top-navigation` (o `-by-user-activation`) | no navega la pestaña |

El worker que incrusta escribe el atributo en la operación `FRAME_OPEN` (`url\tTOKENS`); una URL serializada no
contiene tabuladores.

## 3. `frame-src` de quien incrusta

El worker de la página pregunta a su propia política (`__cspFrame`: `frame-src` → `child-src` → `default-src`)
antes de abrir el marco.

## Fuera de alcance

El `GET` de un formulario sin `allow-forms`; las cookies que la red adjunta a las peticiones de un marco sin
`allow-same-origin`; `location.origin` leído dentro de él; `allow-modals`, `allow-downloads`; `sandbox` de la CSP
de la pestaña.
