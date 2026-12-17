# js_adopt — hojas construibles y `adoptedStyleSheets`

CSSOM §6.1 (`new CSSStyleSheet()`, `replace`/`replaceSync`) y DOM/CSSOM
`DocumentOrShadowRoot.adoptedStyleSheets`. Lit (y casi todo componente web moderno) comprueba
`'adoptedStyleSheets' in Document.prototype && 'replace' in CSSStyleSheet.prototype` y, si es así,
estiliza cada shadow root SOLO con hojas adoptadas; uBlock Origin Lite inyecta su filtrado
cosmético con `document.adoptedStyleSheets.push(sheet)`. Sin esto, la primera familia pierde todo
su estilo en cuanto se lo ofrezcamos y la segunda no oculta nada.

## 1. Alcance

- `CSSStyleSheet` construible (hereda de `StyleSheet`, `instanceof` intacto): `replaceSync`,
  `replace` (promesa con la hoja), `cssRules`/`rules`, `insertRule`, `deleteRule`, `media`,
  `disabled`, `ownerNode` `null`, `href` `null`. `@import` en `replace*` se descarta (CSSOM).
- `document.adoptedStyleSheets` (accesor en `Document.prototype`, como Firefox): *observable
  array* — `push`, asignación por índice y `length` se observan; asignar una lista la reemplaza.
  Un elemento que no es una hoja construida ⇒ `TypeError` (`NotAllowedError` en spec; Firefox
  lanza `TypeError` para objetos que no son `CSSStyleSheet`).
- `shadowRoot.adoptedStyleSheets`: lista asignable (Lit asigna un arreglo nuevo).

## 2. Cómo llega al render (sin capacidades nuevas)

El worker no cambia de política: las hojas adoptadas son texto CSS del propio JS de la página.
Antes de derivar la vista se pregunta al shim si cambió la firma (identidad y versión de cada hoja
en cada lista); si cambió, se compone el texto: las del documento tal cual, las de cada shadow root
**reescritas a su ámbito** con el mismo `scopeCss` que sus `<style>` internos y con el mismo id
canónico (las instancias de un componente que comparten hojas comparten id: una copia, no 200 —
`spec/js_dom.md` 7k.1).

**Orden de cascada** (CSSOM §6.1: las adoptadas van después de las del documento): el texto
viaja al final de `extern_css` detrás del separador `PV_ADOPTED_MARK`; `collect_page_css` lo
coloca DESPUÉS de los `<style>` del documento. Solo la página escribe a ambos lados del separador,
así que un separador falso en una hoja de la página solo reordena SU propio CSS.

Topes: `JAD_MAX_BYTES` (1 MiB) de texto adoptado por página; por encima se descarta entero (falla
cerrado, nunca a medias).

## 3. Dado-Cuando-Entonces

| Dado | Cuando | Entonces |
| :-- | :-- | :-- |
| una hoja `.ad{display:none}` | `document.adoptedStyleSheets=[s]` | `.ad` no se pinta |
| la hoja ya adoptada | `s.replaceSync('')` | `.ad` vuelve a pintarse |
| `adoptedStyleSheets.push(s2)` | se deriva la vista | `s2` aplica |
| `<style>.o{display:none}` y adoptada `.o{display:block}` | misma especificidad | gana la adoptada |
| shadow root con `adoptedStyleSheets=[p{display:none}]` | se deriva | el `<p>` de la sombra se oculta, el de fuera no |
| `[{}]` | se asigna | `TypeError`, la lista no cambia |
| `replace('@import url(x); .a{}')` | resuelve | la hoja; el `@import` no está en `cssRules` |
| página sin JS + extensión | el content script adopta | la hoja aplica (uBOL) |

## 4. Fuera de alcance

`CSSStyleSheet` con `baseURL`, `CSSRule` completos (las reglas son objetos con `cssText`,
`selectorText`, `style.getPropertyValue`), `@layer` de hojas adoptadas, `media` como filtro.

## 6. Origen de usuario (`insertCSS({origin:'USER'})`, tanda 132)

Una extensión del usuario puede pedir CSS de **origen usuario** (uBlock Origin Lite lo usa para
su filtrado cosmético): en la cascada (CSS Cascade 5 §6.2) su `!important` gana a **todo**
`!important` de autor —también al de un `style` en línea— y sus declaraciones normales pierden
contra todas las de autor. Sin eso, `#firehose-X{display:block !important}` (slashdot) mantiene
visible un anuncio que el filtro oculta en Firefox.

- **Camino.** El fondo llama `scripting.insertCSS({css, origin:'USER', target})`; el padre
  (`ext_api`) responde y manda a la ventana destino `e\t0\t{"css":2,"code":…}`. El worker lo toma
  **en C** (`child_user_css`), nunca pasa por JS de la página, y solo si esa extensión venía en el
  paquete de ESTA carga (`ext_given`). Se acumula por página (tope `TAB_MAX_USER_CSS`, 4 MiB) y se
  borra al cambiar de documento.
- **Representación.** El compositor lo envuelve en `@<U+FFFF>user{…}` (`CSS_USER_ORIGIN_AT`) y el
  parser, solo en el nivel superior, le da el rango `CAR_LAYER_USER` (`car_effective_spec`:
  importante ⇒ `(CAR_MAX_LAYERS+3)<<16`, por encima de `CAR_INLINE_SPEC`; normal ⇒ rango 0).
- **Infalsificable.** Todo texto de la página o de un paquete —`<style>`, `<link>`, `@import`,
  hojas adoptadas, CSS de content scripts— pasa por `css_defang_origin` (U+FFFF → U+FFFD) antes de
  componerse, así que solo el compositor escribe ese nombre (ni las marcas `PV_ADOPTED_MARK`).
  Anidado dentro de otro bloque (`@media{@<U+FFFF>user{…}}`) no es un origen.

| Dado | Cuando | Entonces |
| :-- | :-- | :-- |
| `#i{display:block !important}` de autor y `style="color:… !important"` | llega CSS de usuario `#i{display:none !important}` | `#i` oculto y con el color de usuario |
| una regla normal de autor `p{color:A}` | el usuario declara `p{color:B}` sin `!important` | `p` queda A |
| la página escribe `@\uFFFFuser{…}` en una hoja adoptada | se compone | es CSS de autor (defanged) |
| la extensión 5 no venía en la carga | el padre manda CSS de usuario de la 5 | se ignora |

