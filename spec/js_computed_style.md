# getComputedStyle real (allow∩js)

## Contrato

Dado un host de confianza (allow.conf ∩ js.conf) con JS activo,
Cuando la página (o el REPL de Freebug) llama `getComputedStyle(el)`,
Entonces el valor de cada propiedad sale de la **cascada real** (hojas de la página,
`<style>`, externas, herencia, `!important`, capas), no del atributo `style`.

Para cualquier otro host el objeto sigue devolviendo solo el `style` en línea
(identidad anti-fingerprinting: no se filtran estilos de la maqueta).

## Módulos

| Módulo | Rol |
| :-- | :-- |
| `css_computed` (`ccm_`) | Puro. `css_style` ya resuelto -> texto CSS de una propiedad (`rgb()`, `Npx`, keywords). Sin I/O. |
| `dom_native` / `dom_generation` | Puente de handle JS -> nodo nativo y contador de mutaciones. |
| `pv_computed` (en `page_view`) | Retiene la hoja y la cascada; `pv_computed_get(el)` resuelve un elemento con herencia. |
| `tab.c` | Posee el `pv_computed` del worker; lo reconstruye si `dom_generation` cambió; lo expone a `js_dom` por un callback. |

## Formato (como Firefox)

- Color: `rgb(r, g, b)`; con alfa < 1: `rgba(r, g, b, a)`. Sin fondo: `rgba(0, 0, 0, 0)`.
- Longitudes: `Npx`. `font-size` es el computado (px). `width`/`height` declarados en px o `auto`.
- `line-height`: `normal` o px. `font-weight`: `400`/`700`. `opacity`: `1`, `0.5`.
- No declarado: el valor inicial de la propiedad (`display:inline`, `position:static`, ...).
- `color` e herencia: el valor del ancestro más cercano que lo declara; inicial `rgb(0, 0, 0)`.
- Propiedad desconocida: cadena vacía (nunca se inventa un valor).

## Garantías

- Fail-closed: sin hoja, sin handle válido o sin permiso -> `''`.
- Acotado: salida <= `CCM_VALUE_MAX`; la reconstrucción de la hoja ocurre a lo sumo una vez
  por generación del DOM.
- El worker no ve más que su documento; no hay red ni E/S nueva.

## Fuera de alcance

`clip-path: inset()` en curso, tamaño usado de `grid-template-rows`, desenfoque de `text-shadow`, `will-change`, y el valor del instante
en una animación (se devuelve el de la cascada).

## Propiedades cubiertas

`css_computed.c` responde por las propiedades del modelo de caja y texto; `css_computed_more.c` (`ccm_more`) por el resto de las 383 que enumera
Firefox: palabras clave con su valor inicial, colores, la matriz de `transform`, listas de `box-shadow`/`filter`/fondos, nombres relativos al flujo
(`margin-inline-start`…), pistas de rejilla y listas de animación (`cmo_text`). `width`/`height` devuelven el valor **usado** (`offset*` menos relleno y
borde). `transform` y `transform-origin` con porcentajes necesitan la caja: `ccm_input.box_w/box_h` (< 0 = desconocida ⇒ se escribe sin resolver).

Una propiedad que el motor no conoce sigue dando `''`: nunca se inventa un valor.

## Pseudo-elementos

`getComputedStyle(el, '::before' | '::after')` (`pv_computed_pseudo`): el estilo del pseudo-elemento con lo que hereda del elemento; `content` es `none`
si no se genera. Cualquier otro nombre devuelve el estilo del elemento, como si no se hubiera pasado.

## Coste

La cascada resuelta de hasta `PV_COMPUTED_KEEP` elementos se conserva mientras no cambien el árbol ni el estado (`pv_computed_stamp`): leer 40
propiedades de un elemento resuelve su estilo una vez.

## Propiedades personalizadas

`getComputedStyle(el).getPropertyValue('--x')` devuelve el valor de la cascada del elemento, heredado y con sus
`var()` resueltas (`pv_computed_var` → `css_custom_value`), con los `data:` restituidos (`dr_expand`); `''` si no existe.
