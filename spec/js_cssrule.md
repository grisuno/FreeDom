# js_cssrule — el árbol de reglas de CSSOM

CSSOM §6.4: `sheet.cssRules` es una lista VIVA de objetos `CSSRule` con identidad. Las bibliotecas
CSS-in-JS en modo rápido (emotion, styled-components) y la búsqueda de Google escriben por aquí:
`style.sheet.insertRule(...)`, `sheet.cssRules[0] instanceof CSSStyleRule`, `rule.style.color = …`.
Antes cada lectura devolvía objetos sueltos sin interfaz, una regla no se podía modificar y la hoja
de un `<style>` de otro documento (`createHTMLDocument`) era `null`, lo que abortaba el script de
la portada de Google.

## 1. Contrato

- Entrada: el texto CSS de la propia página. Ninguna capacidad nueva: no abre red ni disco.
- Un **almacén** (`__cssStore`) guarda las reglas de una hoja o de un grupo: texto original por
  regla y, solo cuando la página la pide, su objeto. El texto original llega intacto a la cascada
  mientras la página no modifique esa regla.
- Interfaces (`Illegal constructor`, cadena de prototipos de Firefox): `CSSRule`, `CSSGroupingRule`,
  `CSSConditionRule`, `CSSStyleRule`, `CSSMediaRule`, `CSSSupportsRule`, `CSSContainerRule`,
  `CSSLayerBlockRule`, `CSSLayerStatementRule`, `CSSKeyframesRule`, `CSSKeyframeRule`,
  `CSSFontFaceRule`, `CSSImportRule`, `CSSNamespaceRule`, `CSSPageRule`, `CSSPropertyRule`,
  `CSSCounterStyleRule`, `CSSRuleList`, `StyleSheetList`, `MediaList`.
- `rule.style` es el MISMO `CSSStyleProperties` que el de un elemento (`js_cssom`), con otro origen.
- Una modificación (`style`, `selectorText`, `insertRule`, `deleteRule`, en cualquier nivel) rehace
  el texto de esa regla y de sus ancestros, y la hoja lo entrega al motor: un `<style>` por su texto,
  una hoja construida por su versión (`js_adopt`).

## 2. Dado-Cuando-Entonces

| Dado | Cuando | Entonces |
| :-- | :-- | :-- |
| `<style>` vacío en el documento | `sheet.insertRule('p{display:none}')` | `<p>` no se pinta; devuelve 0 |
| un `<style>` de `createHTMLDocument` | `.sheet` | una hoja, no `null` |
| un `<style>` sin conectar | `.sheet` | `null` |
| `a{}@media print{b{}}` | `cssRules` | `CSSStyleRule`, `CSSMediaRule` con su `cssRules` |
| `cssRules[0]` leído dos veces | comparar | el mismo objeto |
| `rule.style.display='none'` | se deriva la vista | el motor lo aplica |
| una regla dentro de `@media` | se modifica | el texto de la hoja cambia |
| `insertRule('a{}',9)` en hoja vacía | — | `IndexSizeError` |
| `insertRule('')`, dos reglas, sin bloque | — | `SyntaxError`, hoja intacta |
| `<link>` del mismo origen, ya cargado | `cssRules` | sus reglas tal como las escribió el autor; editarlas cambia el render |
| `<link>` de otro origen (o que falló) | `cssRules` | `SecurityError` |
| `<link>` que aún no llegó | `.sheet` | `null` (CSSOM §6.6.1) |
| `<style>`/`<link>` cargado | `sheet.disabled=true` y luego `false` | sus reglas salen de la cascada (también para `getComputedStyle`) y vuelven; no toca el DOM |
| `@media screen, (min-width:1px)` | `rule.media[1]`, `[...rule.media]` | cada consulta: `MediaList` es indexada e iterable |
| `style.textContent` cambia | `.sheet` | hoja nueva, la vieja queda suelta |

## 3. Cotas

Profundidad de grupos 32 (por encima, el texto se conserva y `cssRules` sale vacío).

## 4. Fuera de alcance

Normalizar valores al serializar, `@import` con su `styleSheet`, `crossorigin` (CORS) en una hoja de otro origen.
