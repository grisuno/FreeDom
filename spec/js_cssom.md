# js_cssom — `CSSStyleDeclaration` como en Firefox (tanda 129)

## Por qué

`getComputedStyle(el)` devolvía un `Proxy` sobre un objeto plano: `String(c)` era
`[object Object]`, `Object.keys(c)` daba 5 nombres internos, `c.length` 57,
`c.fontFamily` vacío y **cualquier** nombre (`c.getPropertyCSSValue`) devolvía `""`.
`el.style.length` era `undefined`. Firefox devuelve un `CSSStyleProperties` con
383 índices propios y 1152 accesores en su prototipo. Una página (o una VM de
atestación) lo ve con una línea; las bibliotecas que recorren `style.length` no
veían nada.

## Contrato

Tablas generadas de Firefox 153 (`make css-props FF=dump`, `tools/css_props.py`,
`src/js_css_props.inc`): las 383 longhands en orden con su valor computado en un
`<div>`, y los 1152 nombres del prototipo con su propiedad canónica (los alias
`-webkit-*`/`page-break-*` resuelven), su valor inicial y, si es shorthand, sus
longhands.

Dado un elemento `el`:

- **Cuando** se llama `getComputedStyle(el[, pseudo])`, **entonces** el resultado
  tiene `CSSStyleProperties.prototype` como prototipo, `String()` es
  `[object CSSStyleProperties]`, sus claves propias son los índices `0..382`,
  `length` es 383, `item(i)` y `c[i]` son la i-ésima longhand de Firefox,
  `cssText` es `""` y `parentRule` es `null`.
- `getPropertyValue(k)` acepta solo kebab-case (como Firefox: `'fontFamily'` da
  `""`). Para una longhand devuelve, en orden: el valor de la cascada real
  (`__dom.computed`, solo allow∩js), la declaración inline, el valor inicial de
  Firefox. Un shorthand de cuatro lados (`margin`, `padding`, `inset`,
  `border-width/style/color`) se serializa desde sus longhands; los demás, el
  valor de la cascada si lo hay, si no el inicial. Un nombre desconocido da `""`.
- Un accesor del prototipo (`c.fontFamily`, `c.WebkitTransform`, `c.cssFloat`)
  lee su propiedad canónica. Un nombre que no está en la tabla es `undefined`.
- `setProperty`/`removeProperty`/`cssText=` sobre el computado lanzan
  `NoModificationAllowedError` con el texto de Firefox.
- **Cuando** se lee `el.style`, **entonces** es el mismo objeto cada vez, con el
  mismo prototipo; sus índices propios son las longhands declaradas en el
  atributo `style` (un shorthand de cuatro lados cuenta sus cuatro longhands),
  `cssText` se serializa como `k: v;` separados por un espacio, y
  `getPropertyPriority` devuelve `important` para `!important`. Escribir un
  accesor o llamar a `setProperty` reescribe el atributo (escritura que la
  vista vuelve a derivar, `spec/js_dom.md` §7j). Un nombre fuera de la tabla
  queda como propiedad expando del objeto, como en Firefox.
- Llamar a un método o accesor sobre un objeto que no es una declaración lanza
  `TypeError` (comprobación de marca).

## Shorthands declarados (tanda 156)

Un shorthand en `el.style` o en `CSSStyleRule.style` se descompone en sus longhands, cada una con su valor
inicial si no se nombra (`background`, `border` y sus lados, `outline`, `border-radius`, `list-style`,
`flex`, `flex-flow`, `overflow`, `gap`, `place-*`, `columns`, `text-decoration`). Dark Reader recorre
`rule.style` y pide cada valor: con `""` en `background-color`, `background: #fff` se quedaba blanco bajo
texto ya aclarado. Contrato, comprobado contra Firefox 153 en 45 declaraciones:

- valor CSS-wide: el mismo en todas; con `var()`: todas `""` (Firefox igual).
- una longhand puesta después gana; un shorthand puesto después reemplaza las suyas.
- lo que no se entiende **queda entero, como se escribió**: el atributo `style` se reescribe desde esta
  lista y nada del autor puede perderse por un valor que este módulo no conoce.
- al escribir, el shorthand vuelve a salir como shorthand (con las longhands posteriores detrás), salvo que
  se haya quitado una de las suyas: entonces salen las que quedan.
- `#rgb[a]`/`#rrggbb[aa]` en una propiedad de color se lee `rgb()`/`rgba()`, como en Firefox.
- la declaración se analiza una vez por texto: recorrer `style` no la vuelve a analizar en cada lectura.

## Fuera de alcance

Valores usados de `width`/`height` (Firefox da px de la maquetación), la forma exacta en que Firefox
normaliza los demás valores (espacios tras las comas, `rgb(1 2 3 / 50%)`), y la expansión de `font`,
`transition`, `animation`, `mask` y los shorthands de grid.
