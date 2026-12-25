# spec: css (`css_`)

Pure, I/O-free parser + simple cascade for **author CSS** — the styling the
webmaster wrote, both `<style>` blocks and inline `style=` attributes. Goal: show
the page as intended, with a deliberately **simpler** subset. CSS is hostile
remote content, so this module is the directly auditable surface: it allocates a
bounded model, never fetches anything, and is fuzzed.

It decides nothing about pixels or the network: it parses text into rules and
resolves a *computed presentation* for an element. page_view consults it while
building the display list; render_doc still gates the author presentation behind
`caps.css` (Privacy by Default). Layout structure (flex/grid) is handled elsewhere
and is not gated (doctrine: "Layout != estilo de autor").

## Lengths: one resolver, no private unit tables

Every `<length>` in this module resolves through **`css_length` (`cl_`)** — see
`spec/css_length.md`. That is a hard rule, not a preference: `interp_len`,
`interp_lineheight`, `interp_fontsize_ex`, `media_len_px` and `calc_factor` each used
to carry a private unit table with its own hardcoded `16.0`, and none of them agreed.
`interp_len` — the box-model resolver — dropped `pt` entirely, `rem` and `em` were the
same number, and `vmax`/`vmin` were aliases of `vw`/`vh`. A new unit is added in
`css_length` **once** and every consumer here picks it up.

The same applies to numbers: `parse_num` delegates to `cl_number`, the CSS Syntax
§4.3.12 grammar, so a number means the same thing in a length, a colour channel, an
`opacity` and a `transform` argument. The parser it replaced required a digit before
the decimal point, which rejected the very common `.5` spelling everywhere.

The cascade is element-free, so lengths resolve against `cl_ctx_initial()` (CSS initial
font-size, normalized viewport). The author's ROOT font-size is applied by rewriting
`rem` in the source text (`rem_rebase`), not by threading a context — that is why
at-rule preludes are deliberately left alone: inside a media query `em`/`rem` refer to
the initial font size, never the author's root.

## Security posture (non-negotiable)

- **Never phones home.** Any declaration whose value contains `url(` is dropped, and
  the network/font `@`-rules (`@import`, `@font-face`, ...) are skipped. `@media` is
  **parsed** (a safe subset, see below) but can only gate which *local* rules apply;
  it never fetches. So author CSS can never trigger a network fetch or a tracking beacon.
- **Bounded (anti-DoS).** Rules, selectors and declarations are capped; over-long
  tokens are ignored. A pathological stylesheet cannot exhaust memory or time.
  `CSS_MAX_RULES`/`CSS_MAX_SELS`/`CSS_MAX_DECLS` (css.c) were raised 16x
  (384/512/2048 → 6144/8192/32768) on 2026-07-09 after a real vendored, minified
  Bootstrap 4.5.2 stylesheet (~2100 rules) showed the old `CSS_MAX_RULES` silently
  dropping essentially every utility class past rule #384 — the symptom was "the
  whole page ignores `.bg-dark`/`.text-success`/etc." with no error anywhere,
  since truncation here is deliberate and silent. Still a hard, finite cap (a
  hostile sheet is still bounded), just sized for one real component-library
  stylesheet instead of a toy one. Paired with `pv_style_cache` in page_view.c
  (memoizes `cch_element_style()` per element pointer, since a shared ancestor is
  otherwise re-resolved once per descendant) so the larger cap does not multiply
  page_view's runtime by every text node on the page.
- **Fail closed.** An unparseable selector or declaration is dropped, never
  guessed. Unknown properties and values are ignored.
- **No execution.** `expression()` and JS URLs are not evaluated (treated as
  unknown → ignored). `var()` and `calc()` **are** evaluated (see below), but purely
  as bounded, allocation-light **text substitution and arithmetic** over values this
  module already understands — never code, never a fetch, never unbounded (custom
  properties are a bounded hash table, `calc()`/`var()` recursion is depth-capped).

## Supported subset

**Selectors** (compound + descendant/child combinators). A **compound** is an
optional type, any number of `.class`, an optional `#id`, and any number of
**attribute selectors** `[...]` (below), e.g. `p`, `.note`, `#main`, `a.button`,
`*`, `input[type=text]`, `a[href^="https"].ext`. A **complex** selector chains
compounds with the **descendant** combinator (whitespace, `A B`) or the **child**
combinator (`A > B`), e.g. `div p`, `nav > a`, `#main .card p`. The rightmost
compound is the *subject* (the element a rule styles); the compounds to its left
constrain its ancestors (descendant = any ancestor; child = the immediate parent).
Up to `CSS_MAX_COMPOUNDS` (8) compounds per selector and `CSS_MAX_ATTR_SEL` (4)
attribute selectors per compound; a deeper chain is **dropped** (fail closed). The
bound is 8 because real sheets nest past four (slashdot's `#firehose article header
h2 a` is five, its comment tables reach eight); a bound of 4 silently dropped those
whole rules. It stays bounded to cap the per-selector cost (`sizeof(css_sel)` grows
~1.4 KiB per compound) against a CSS DoS.
Rules may list several comma-separated selectors.

**Attribute selectors** (Hito 23b-4). A compound may carry any number of `[...]`
constraints (up to `CSS_MAX_ATTR_SEL`). The attribute **name** is matched case-
insensitively (HTML); the **value** is case-sensitive unless a trailing `i` flag is
given (`s` forces case-sensitive). Optional single/double quotes around the value
are stripped; a quoted value may contain whitespace (`[title="a b"]`). Supported
operators:

| Syntax | Matches when the attribute… |
| :-- | :-- |
| `[attr]` | is present (any value) |
| `[attr=v]` | equals `v` exactly |
| `[attr~=v]` | is a whitespace-separated list containing the word `v` |
| `[attr\|=v]` | equals `v` or begins with `v-` (e.g. `lang\|=en` ⇒ `en`, `en-US`) |
| `[attr^=v]` | begins with `v` |
| `[attr$=v]` | ends with `v` |
| `[attr*=v]` | contains the substring `v` |

For the word/substring/prefix/suffix operators (`~= ^= $= *=`) an **empty** `v`
never matches (per spec). A malformed `[...]` (missing name, unknown operator,
unbalanced bracket) drops the **whole selector** (fail closed). The host element's
`id`/`class` are also attributes, so `[id=…]`/`[class~=…]` work alongside the
dedicated `#id`/`.class` syntax.

**Sibling combinators (Hito 23b-9).** A complex selector may also join compounds
with the **adjacent-sibling** (`A + B`) and **general-sibling** (`A ~ B`)
combinators: `+` requires B's immediately preceding element sibling to match A;
`~` requires *some* preceding element sibling to match. Matching walks the
`css_element.prev` chain the caller supplies; **an element without `prev` links
simply never matches through a sibling combinator (fail closed)**. page_view
builds the prev chain for the **subject element only**, bounded to
`PV_CSS_SIB_MAX` (16) preceding siblings — a sibling combinator on a non-subject
compound (e.g. the `+` in `h1 + div p`) or a sibling further left than the bound
does not match. Common real-world forms (`li + li`, `h2 + p`,
`input:checked + label`, `h2 ~ p`) are all subject-level.

**Pseudo-classes (Hito 23b-9).** A compound may carry up to `CSS_MAX_PSEUDO_SEL`
(4) pseudo-classes. Each counts **10** toward specificity (like a class).
Supported, with their Zero-Knowledge/static-render semantics:

| Pseudo-class | Matches when… |
| :-- | :-- |
| `:link`, `:any-link` | the element is `a`/`area` **with an `href` attribute`**. Zero Knowledge: Freedom keeps no history, so every link is unvisited and `:link` covers them all. |
| `:visited` | **never** (no history by design — CSS history sniffing is impossible). |
| `:hover`, `:active`, `:focus`, `:focus-within`, `:focus-visible` | **always** (PSEUDO_ALWAYS, 2026-07-11): the cascade is resolved once per load so dynamic pseudos always match — content hidden behind `:hover` (common on Slashdot, dropdown menus) becomes visible instead of invisible. `:visited` stays NEVER for Zero Knowledge. The downside (always-open dropdowns) is cosmetic vs. content being invisible. |
| `:root` | the element's tag is `html`. |
| `:first-child` | `el->nth == 1`. |
| `:last-child` | `el->nth == el->nsib` (both known). |
| `:only-child` | `nth == 1 && nsib == 1`. |
| `:nth-child(An+B)` | the 1-based sibling index `nth` satisfies `nth = A*m + B` for some integer `m >= 0`. Accepts `odd`, `even`, `N`, `An`, `An+B`, `An-B`, `-n+B`, `n` (case-insensitive, spaces around the sign allowed). `\|A\|`/`\|B\|` bounded by `CSS_NTH_MAX` (100000); malformed or out-of-bounds drops the selector. |
| `:nth-last-child(An+B)` | same formula over the index counted **from the end** (`nsib - nth + 1`). |
| `:checked` | the element has a `checked` attribute (static form state). |
| `:disabled` | the element has a `disabled` attribute. |
| `:enabled` | the element is a form control (`input`/`button`/`select`/`textarea`/`option`/`optgroup`/`fieldset`) **without** a `disabled` attribute. |

The structural pseudo-classes read `css_element.nth`/`.nsib` (1-based index among
element siblings / total element siblings). **`0` means unknown, and unknown never
matches** (fail closed): callers that cannot afford the sibling walk simply lose
structural matching, never mis-match. page_view computes both with a bounded walk
(`PV_CSS_NTH_MAX`, 1024): an element beyond 1024 element-siblings reads as unknown.

**Unknown pseudo-classes and unsupported pseudo-elements** (`::selection`,
`::first-line`, `::first-letter`, … and the legacy single-colon spellings of those)
drop the **whole selector** (fail closed); the rest of the comma group still parses.

*Corrected 2026-08-11 — this paragraph used to list `:not()`, `:is()`, `:where()`,
`:has()` and `:first-of-type` as unsupported. They are all implemented in
`src/css_select.c` (`PSEUDO_NOT`/`IS`/`WHERE`/`HAS`, the of-type family, `:empty`,
`:target`, `:lang()`), and `::before`/`::after` parse and match. The spec was simply
stale; a spec that under-reports is as misleading as one that over-reports, because
the next reader adds a feature that already exists.*

### Lista de selectores: coma de NIVEL SUPERIOR (2026-09-28)

Una lista de selectores (Selectors 4 §4.1) se parte **solo en comas de nivel
superior**: una coma dentro de `(...)` o `[...]` pertenece al argumento de una
pseudo-clase funcional (`:not(a, b)`, `:is(a, b)`) o a un valor de atributo, nunca a la
lista. `add_rule` partía en TODA coma, así que

    .negative_1 *:not(div, .link, img, .tags) { opacity: .7 }

se convertía en las reglas sueltas `.link`, `img`, `.tags)`… y **todo enlace de
lobste.rs** salía al 70 % de opacidad (medido: títulos de historia azul pálido donde
Firefox los pinta negros). El mismo splitter de nivel superior lo usa la recolección
de custom properties.

Dado `.n *:not(div, .link){color:#111}`, cuando se resuelve un `<a class=link>` sin
ancestro `.n`, entonces no recibe `#111`; y un `<span>` dentro de `.n` sí.

**`:not()` falla CERRADO ante un argumento que no sabe leer.** La gramática de
sub-selector es un compuesto simple; un argumento con combinador
(`.dropdown_parent > div *`) se descartaba en silencio de la lista, y en `:not()` eso
**ensancha** el match (excluye menos de lo que el autor pidió). Ahora un argumento
ilegible dentro de `:not()` invalida el selector entero (Selectors 4 §4.3: la lista de
`:not()` no es *forgiving*). En `:is()`/`:where()` —que sí son *forgiving* (§4.2)— el
argumento ilegible se omite y el resto sigue matcheando.

### `display` de la familia tabla (2026-08-11)

`interp_display` devolvía **-1** para `table`, `inline-table`, `table-row`,
`table-cell`, `table-row-group`, `table-header-group`, `table-footer-group`,
`table-column`, `table-column-group` y `table-caption`, o sea: se descartaban en
silencio. El efecto medido no es cosmético — una tabla construida con `display` en vez
de con `<table>` (el patrón de todo framework CSS moderno, y lo que usa el
`<figcaption>` de Wikipedia) colapsaba a **una celda por fila**: sonda de 30 filas × 3
celdas, **3592 px contra 960 px de Firefox (3.74×)**.

CSS 2.1 §17.2 define esos valores como los **roles** de la tabla, y la hoja UA de HTML
no hace más que asignarlos: `table{display:table}`, `tr{display:table-row}`,
`td,th{display:table-cell}`, `tbody,thead,tfoot{display:table-row-group}`,
`caption{display:table-caption}`, `col,colgroup{display:table-column(-group)}`. Es
decir: **el motor ya implementaba estos roles, pero solo sabía leerlos de la etiqueta**.
No se agrega un motor de tablas nuevo; se unifica la pregunta.

Los valores entran en `css_display` (`CSS_DISP_TABLE`, `_TABLE_ROW`, `_TABLE_CELL`,
`_TABLE_ROW_GROUP`, `_TABLE_CAPTION`, `_TABLE_COLUMN`; `inline-table` → `CSS_DISP_TABLE`
y los tres `*-group` de fila → `_TABLE_ROW_GROUP`, porque el motor no los distingue),
**apéndice** al enum: los códigos cruzan el códec IPC y no se renumeran.

La resolución del rol vive en **una** función pura y total de `box_style`
—`bx_table_role_of(tag, display)`— porque es exactamente la hoja UA:
el `display` computado manda cuando nombra un rol, y si no, manda el que la hoja UA le
da a la etiqueta. Ese es el único lugar donde se decide.

**Dado** `<div style="display:table"><div style="display:table-row">` con tres
`display:table-cell` **cuando** se maqueta **entonces** la fila es **una** línea de tres
columnas dimensionadas por contenido, igual que un `<tr>` de tres `<td>`; **y dado**
un `<table>` sin `display` de autor **entonces** el resultado es byte-idéntico al
anterior (la etiqueta sigue dando el mismo rol).

**Fail-closed:** un `display` de tabla sobre un elemento cuyo ancestro no forma una
tabla no inventa una: sin ancestro con rol `TABLE` la celda fluye como el bloque que
era. No se sintetizan las cajas anónimas de CSS 2.1 §17.2.1 (queda fuera de alcance,
documentado abajo).

### `::before` / `::after` estilan la caja generada, nunca el elemento (2026-08-10)

`::before` y `::after` **sí** se parsean y machean en la cascada (para eso está
`content`), pero CSS 2.1 §12.1 es tajante: una regla de pseudo-elemento estila la caja
**generada**, no el elemento que la origina.

**Dado** `figure[typeof~='mw:File/Thumb'] > figcaption::before{content:'';width:15px;float:right}`
**cuando** se resuelve el estilo del `<figcaption>`
**entonces** su `content_before_str` queda seteado **y** su `width`/`float`/`margin`/
`background`/`position` siguen **sin declarar**.

- Solo `content` cruza al elemento; es el canal por el que `page_view` materializa el
  texto generado como un run sintético. Todo lo demás se **descarta antes** de reclamar
  el slot de cascada, o una regla de pseudo bloquearía a una regla real posterior de la
  misma propiedad (cambiaría una fuga visible por una pérdida silenciosa).
- **Falla cerrado:** la geometría propia del pseudo no se representa (no tiene caja aún)
  ⇒ no pinta nada, en vez de corromper una caja real.
- **El marcador de pseudo lo produce el compuesto SUBJETO** (el de más a la derecha), y
  el recorrido hacia los ancestros **no debe pisarlo**: un compuesto sin pseudo reporta
  "ninguno". `complex_matches` le pasaba el slot del llamante justamente en el nivel del
  subjeto, así que el ancestro lo sobreescribía con -1 y el marcador **solo sobrevivía en
  selectores de un único compuesto**. Como toda regla real lleva combinadores, en la
  práctica la protección no existía: las declaraciones del pseudo se aplicaban al
  elemento. Ese es el bug que metía los pies de foto de Wikipedia en una columna de
  15 px, 131 líneas de un carácter.

### `content` decodifica escapes CSS (2026-09-18)

CSS Syntax §4.3.7: dentro de un string, `\` + 1–6 dígitos hex + un blanco opcional
vale el codepoint (las icon fonts viven de esto: `.icon:before{content:'\e8f0'}`),
`\` + salto de línea se traga ambos (continuación), `\` + otro carácter vale ese
carácter, `\` final se descarta. Codepoint 0, sustituto o > U+10FFFF ⇒ U+FFFD.
El valor se guarda **decodificado a UTF-8**: sin esto el run generado pinta la
barra invertida literal (5 glifos de ancho por un icono) o el tokenizador lo pierde.

- **Dado** `content:'\e8f0'`, **cuando** se resuelve el estilo, **entonces**
  `content_before_str` es U+E8F0 en UTF-8 (`EE A3 B0`), no la barra literal.
- **Dado** `content:'A\000026B'`, **entonces** es `A&B` (el blanco tras 6 hex se
  consume como terminador, no pinta).
- `:before`/`:after` con un colon son los pseudo-elementos legacy (CSS 2.1
  §5.12.3) y cascad igual que `::before`/`::after`; `:first-line`/
  `:first-letter` siguen descartados (sin modelo de primera línea).
- `content: none|normal` es válido ("sin caja generada") y reclama el slot con
  un vacío explícito: un `none` de mayor prioridad limpia el canal que el
  pseudo-kind ganador posee (`before` limpia `content_before_str` y
  `content_str`, `after` limpia `content_after_str`), o un string de menor
  prioridad se filtraría. Antes se descartaba como `bad-value`.
- El pool de strings de `content` (compartido con las filas de grid) tiene techo
  `CSS_MAX_CONTENT_URLS` (256, igual que `CSS_MAX_BG_URLS`): una icon font trae
  cientos de reglas `content` de un glifo y pasado el techo cada regla posterior
  perdía su string en silencio. Heap de la sheet, se libera con ella.
- `content: attr(name)` (2026-10-09, v1): `attr()` con un solo identificador devuelve
  el valor del atributo del elemento originante (CSS 2.1 §12.2, caso `content`).
  Se almacena en el pool con marcador `\x01attr:NAME` y se resuelve por elemento en
  `apply_decl` (que ya corre por elemento vía `cch_element_style`): atributo presente
  ⇒ su valor (acotado a `CSS_URL_MAX`); ausente ⇒ `""` (o el fallback si hay
  `attr(name, fallback)` con fallback entre comillas). Combinado
  (`"[" attr(x) "]"`) y `type()` de CSS Values 4 fuera de alcance (fail closed).
  **Dado** `<span data-browse="Next">` con `.x::before{content:attr(data-browse)}`
  **cuando** se resuelve el estilo del `span` **entonces** `content_before_str` es
  `"Next"`. **Dado** atributo ausente sin fallback **entonces** `""` (caja generada
  vacía, no `none`). Lookup case-insensitive en el nombre (HTML).

**Specificity** = sum over all compounds of `100*has_id + 10*(nclasses + nattrs +
npseudo) + has_type` (an attribute selector and a pseudo-class each count as a
class, so `input[type=text]` = 11, `a:link` = 11 and `#main .card p` = 100+10+1 =
111). Ties break on document order. Matching is right-to-left: the subject is
tested against the element, then each combinator is checked against the ancestor
(`parent`) or preceding-sibling (`prev`) chain (descendant/`~` backtrack).

The selector engine (types, parser, matcher) lives in the split-out module
**`css_select`** (`include/css_select.h` + `src/css_select.c`, entry points
`csel_parse`/`csel_matches`); see `spec/css_select.md`. The cascade and value
interpretation stay here in `css`.

**`!important` (Hito 23b-4).** A declaration ending in `!important` (optional
whitespace before/inside, case-insensitive) is **honored**, not dropped: the `!important`
suffix is stripped, the value interpreted normally, and the declaration placed in a
**higher cascade tier** that beats every non-important declaration regardless of
specificity. Within the important tier the normal order applies (specificity, then
document order; an **inline** `style=` important beats a `<style>` important because
inline carries the highest specificity). A declaration that is *only* `!important`
(no value) is dropped. This applies to every property, including the box-model
shorthands (`margin: 0 auto !important` stamps all four sides important).

**Properties** (whitelist; everything else ignored):

| Property | Resolved into `css_style` |
| :-- | :-- |
| `color` | `color` (packed 0xRRGGBB via css_color), or -1 |
| `background-color` | `background` (color only; a value with `url(` is dropped) **+ `bg_alpha`** (2026-07-19): the 4th component of an `rgba()`/`hsla()` value, as a percent `0..100` (`CSS_LEN_UNSET` = opaque). Alpha 0 keeps the color channel but paints nothing (the painter multiplies). Applies to the BOX background fill (and its direct rows via the row-bg dedup below); `#RRGGBBAA` hex alpha stays out of scope v1. Given-When-Then: **Dado** `background:rgba(255,255,255,0.25)` en un panel glass **cuando** se pinta la caja **entonces** el fill usa alfa 0.25 y el backdrop (o su blur) se ve a través. |
| `background` | `background` (color) **and** the gradient/image fields below. Shorthand semantics: a `background` value always resets *both* layers — a plain color emits gradient-unset+image-unset, a gradient or `url()` emits color-unset (-1) — so a higher-tier `background: red` clears a lower-tier gradient/image and vice versa. Any color token outside the gradient/url still resolves. |
| `background-image` | `bg_grad_*` (unchanged) **or** `bg_image_url` (2026-07-16): `linear-gradient(...)` resolves to the gradient fields as before; `url(...)` (quoted or bare, 1 layer) captures the **raw, unresolved** URL text into `bg_image_url` (`css_style`, bounded `CSS_URL_MAX` (1024, enough to also hold the resolved absolute URL) — an overlong URL is dropped, fail closed, same as any other overlong token here); `radial-gradient(...)`/`conic-gradient(...)` resolve to the same gradient fields with the kind flag (1/2, 2026-07-19); `none`/`repeating-*`/multi-layer (comma-separated) → both fields unset. `css.c` itself still never fetches anything — it only extracts the literal string between the parens, same as it already does for `href`/`src` attributes elsewhere in the pipeline; resolving the URL against the page origin and deciding whether to actually fetch it happens downstream in `render_doc`/the GUI, under the exact same `caps.images` + `rdp_image_decision` gate as an `<img>` (see "Background image" below). |
| `text-align` | `text_align`: left/center/right/justify |
| `font-size` | `font_scale` (percent) **+ `font_abs`** (2026-07-31): `px`/`pt`/`rem`/`vw`/`vh`/`vmin`/`vmax` and the absolute keywords (`xx-small`=60, `x-small`=75, `small`=85, `medium`=100, `large`=120, `x-large`=150, `xx-large`=200) resolve against the **16px root** and set `font_abs = 1`; `em`/`%` and the relative keywords (`smaller`=85, `larger`=120) keep `font_abs = 0`. See "font-size: absolute vs relative" below. |
| `line-height` | `line_scale` (percent of the natural line box): unitless multiplier (`1.5` → 150) or `%` (`160%` → 1.6 × its font-size, a length), clamped `[CSS_LINE_MIN, CSS_LINE_MAX]`; `normal` → 0 (unset, uses the UA default). An absolute length is `CSS_LINE_ABS_BASE` + tenths of px. An `em` or `%` is a multiple of the DECLARING element's font-size and is folded to that length when its cascade closes (`fold_font_relative`), so descendants inherit px, not the factor (CSS 2.1 §10.8.1). Inherits, like `font-size`. **Line-box rule (2026-07-30, CSS 2.1 §10.8):** when several runs share one flushed line, the line takes the **max** leaded height over its fragments (each fragment leads with its own `line_scale`, unset → UA spacing) — the last run's value must never shrink the line. Regression: Wikipedia's `.mw-editsection{line-height:0}` after every heading collapsed the heading line and the next paragraph painted through the glyphs. Locked by `test_download_png_line_height_zero_does_not_shrink_line`. |
| `font-weight` | `bold`: `bold`/`bolder` or numeric ≥ 600 → 1; `normal`/`lighter`/< 600 → 0 |
| `font-style` | `italic`: `italic`/`oblique` → 1; `normal` → 0 |
| `text-decoration`, `text-decoration-line` | `text_decoration` (OR of `CSS_DECO_UNDERLINE`/`CSS_DECO_LINE_THROUGH`/`CSS_DECO_OVERLINE`): collects the line keywords `underline`/`overline`/`line-through` from the (space-separated) value; `none` → 0 (explicit removal — e.g. `a { text-decoration: none }` drops the link underline); a value with *no* line keyword (only a color/style/thickness token) is dropped → unset (-1). Style/color/thickness tokens (`wavy`, `red`, `2px`, `solid`, …) are **no longer** ignored if they reach the dedicated properties below: the combined shorthand still extracts only line keywords. |
| `text-decoration-color` | `text_decoration_color` (0xRRGGBB or -1 unset): colour of the decoration line. Parsed by `interp_color`. |
| `text-decoration-style` | `text_decoration_style` (`css_text_decoration_style`): `solid`/`double`/`dotted`/`dashed`/`wavy`; unknown → unset. |
| `display` | `display`: `none`/`block`/`inline`/`inline-block`/`flex`/`grid`/other |
| `gap`, `grid-gap`, `column-gap` | `gap`: leading px of the value (`12px 8px` → 12; `normal` → 0), clamped `[0, CSS_GAP_MAX]`, or -1 (unset) |
| `justify-content` | `justify`: `flex-start`/`start`→START, `flex-end`/`end`→END, `center`, `space-between`, `space-around`, `space-evenly`; unknown dropped |
| `grid-template-columns` | `grid_cols`: track **count**, clamped `[1, CSS_GRID_COLS_MAX]`, or 0 (unset). `none` is dropped. `repeat(N, track-list)` expands to `N * tracks-in-pattern` (`repeat(auto-fill\|auto-fit, ...)` needs an available width this pure parser does not have, so it fails the WHOLE value); `minmax(a,b)` counts as ONE track. **Track sizes** (2026-07-11): the first `CSS_GRID_TRACKS_MAX` (8) tracks also resolve a size each into `grid_col_w[]` — `<N>fr` → `-(N×100)` (weight), `px`/`em`/`rem` → fixed px (> 0), `auto`/`%`/unknown → 0 (an equal `1fr` share); `minmax(a,b)` takes its **max** component; tracks past the cap are `auto`. Downstream, fixed-px columns reserve their width first and the remaining space splits by `fr` weight (all-`auto` keeps the historical equal columns byte-identical). |
| `margin`, `margin-top/right/bottom/left` | `margin_top/right/bottom/left` (px). The shorthand expands 1–4 values (CSS order: all / `v h` / `t h b` / `t r b l`). `auto` → `CSS_LEN_AUTO` (meaningful for the horizontal sides: `margin: 0 auto` centers). Negative px allowed. Clamped `[−CSS_LEN_MAX, CSS_LEN_MAX]`. |
| `padding`, `padding-top/right/bottom/left` | `pad_top/right/bottom/left` (px ≥ 0). Same 1–4 shorthand. `auto`/negative → that side dropped (fail closed). Clamped `[0, CSS_LEN_MAX]`. |
| `width` | `width` (px content width, or `CSS_LEN_UNSET`). `auto` → unset. |
| `min-width` | `min_width` (px, or `CSS_LEN_UNSET`). `auto` → unset. Same units as `width`; negative dropped. |
| `max-width` | `max_width` (px, or `CSS_LEN_UNSET`). `none` → unset. |
| `height` | `height` (px, or `CSS_LEN_UNSET`). `auto` → unset. Same units as `width`; negative dropped. |
| `min-height` | `min_height` (px, or `CSS_LEN_UNSET`). `auto`/`none` → unset. Same units; negative dropped. |
| `max-height` | `max_height` (px, or `CSS_LEN_UNSET`). `none` → unset. Same units; negative dropped. |
| `font-family` | `font_family` (`css_font_family`): the first recognised name in the comma stack maps to its **generic bucket** (`serif`/`sans-serif`/`monospace`/`cursive`/`fantasy`); common names (Arial→sans, Times→serif, Courier→mono, …) are mapped; quotes stripped; `url()` dropped; unknown → unset |
| `text-transform` | `text_transform` (`css_text_transform`): `uppercase`/`lowercase`/`capitalize`/`none` (explicit); other values (`full-width`, …) dropped |
| `letter-spacing` | `letter_spacing` (signed px; `normal` → 0; `em` ×16; `CSS_LEN_UNSET` unset), clamped `[−CSS_SPACING_MAX, CSS_SPACING_MAX]`; `%`/`calc`/bare number dropped |
| `word-spacing` | `word_spacing` (same domain/clamp as `letter-spacing`) — extra px added to each inter-word gap |
| `text-shadow` | `shadow_dx`/`shadow_dy` (signed px offsets, clamped `[−CSS_SHADOW_MAX, CSS_SHADOW_MAX]`) + `shadow_color` (0xRRGGBB, or -1 = none/unset). Single layer: collects ≤3 lengths (dx, dy, **blur ignored**) + one color in any order; needs both offsets or the declaration is dropped; missing color → black; `none` → explicit no-shadow; `url()` dropped |
| `opacity` | `opacity` (percent 0..100, or -1 unset): unitless `0..1` ×100 or a `%`, clamped `[0,100]` |
| `vertical-align` | `valign` (`css_valign`): `baseline`/`sub`/`super` only; `top`/`middle`/`bottom`/`<length>` dropped (out of scope) |
| `text-indent` | `text_indent` (signed px first-line indent; `em` ×16; `CSS_LEN_UNSET` unset); `%`/viewport dropped |
| `white-space` | `white_space` (`css_white_space`): `normal`/`nowrap`/`pre`/`pre-wrap`/`pre-line` — the presentation layer consumes only the **wrap/no-wrap** distinction (`nowrap`/`pre` suppress line wrapping) |
| `list-style-type`, `list-style` | `list_style` (`css_list_style`): the first recognised type keyword wins (`disc`/`circle`/`square`/`decimal`/`lower-alpha`\|`lower-latin`/`upper-alpha`\|`upper-latin`/`lower-roman`/`upper-roman`/`none`); changes the `<li>` marker; `url()` (list-style-image) dropped (never fetch) |
| `direction` | `direction` (`css_direction`): `ltr`/`rtl`; unknown → unset. Text-direction hint for the layout engine. |
| `tab-size` | `tab_size` (number of spaces, 0 unset): a bare integer ≥ 1 and ≤ 64; units (`px`, `%`) dropped. |
| `font-variant` | `font_variant` (`css_font_variant`): `normal`/`small-caps`; extended variants (`all-small-caps`, `petite-caps`, …) dropped |
| `hyphens` | `hyphens` (`css_hyphens`): `none`/`manual`/`auto`; unknown dropped |
| `user-select` | `user_select` (`css_user_select`): `none`/`text`/`all`/`auto`; unknown dropped |
| `caret-color` | `caret_color` (0xRRGGBB or `CSS_LEN_AUTO` for `auto`, or -1 unset): color of the text-input caret |
| `appearance` | `appearance` (`css_appearance`): `auto`/`none`; unknown dropped |
| `pointer-events` | `pointer_events` (`css_pointer_events`): `auto`/`none`; unknown dropped |
| *(gradient fields)* | `bg_grad_n` (stop count, 0 = no gradient, 2..`CSS_GRAD_STOPS_MAX` (4)), `bg_grad_angle` (CSS degrees normalized `[0,359]`: 0 = to top, 90 = to right; default 180 = to bottom; for conic it is the `from` angle, default 0), `bg_grad_c[4]` (packed 0xRRGGBB per stop), `bg_grad_pos[4]` (stop positions 0-1000, -1 = evenly spaced), `bg_grad_radial` (**kind**: 0 = linear, 1 = radial, 2 = conic). Grammar: `linear-gradient(<dir>?, <color-stop>{2,})` where `<dir>` is `to <side-or-corner>` or `<int>deg`; `radial-gradient([circle|ellipse|at <pos>]?, ...)` (prelude consumed and ignored — centered circle v1); `conic-gradient([from <int>deg]? [at <pos>]?, ...)`. Stop **positions** (2026-07-19, R5d completed): `%` → 0-1000; conic also accepts `deg` (fraction of the turn); a stop with TWO positions emits its color twice = hard edge (pies, stripes). An unparseable color or fewer than 2 stops drops the whole gradient (fail closed); more than 4 stops keep the first 4 (bounded, anti-DoS). Painted by the GUI as a Cairo linear/radial pattern (conic: 128-sector fan, `bui_paint_conic`) across the border box (rounded by `border-radius`), gated by `caps.css` by construction (rides the box-def tree). Never fetches: there is no URL anywhere in the accepted grammars. |
| `background-repeat` | `bg_repeat` (`css_bg_repeat`): `repeat`/`no-repeat`/`repeat-x`/`repeat-y`/`space`/`round`; unknown dropped |
| `background-size` | `bg_size` (`css_bg_size`): `auto`/`cover`/`contain`; `<length>`/`<percentage>` dropped |
| `background-clip` | `bg_clip` (`css_bg_clip`): `border-box`/`padding-box`/`content-box`/`text`; unknown dropped |
| `background-origin` | `bg_origin` (`css_bg_origin`): `padding-box`/`border-box`/`content-box`; unknown dropped |
| `background-attachment` | `bg_attachment` (`css_bg_attachment`): `scroll`/`fixed`/`local`; unknown dropped |
| `isolation` | `isolation` (`css_isolation`): `auto`/`isolate`; unknown dropped |
| `contain` | `contain` (bitmask `CSS_CONTAIN_*`): `none`/`strict`/`content`/space‑separated `size` `layout` `style` `paint`; unknown tokens ignored |
| `content-visibility` | `content_visibility` (`css_content_visibility`): `visible`/`auto`/`hidden`; unknown dropped |
| `image-rendering` | `image_rendering` (`css_image_rendering`): `auto`/`pixelated`/`crisp-edges`; unknown dropped |
| `color-scheme` | `color_scheme` (`css_color_scheme`): `normal`/`light`/`dark`/ambos (`light dark`: decide la preferencia del usuario); se hereda y `<meta name=color-scheme>` vale para la raíz que no declara. Oscuro ⇒ colores de sistema de Firefox: lienzo `#1c1b22`, texto `#fbfbfe`, enlace `#00ddff`, cara de control `#2b2a33` (`settle_scheme`). `light-dark()` sigue dando el claro |
| `accent-color` | `accent_color` (0xRRGGBB or `CSS_LEN_AUTO` for `auto`, or -1 unset): colour of form‑control accents |
| `print-color-adjust` | `print_color_adjust` (`css_print_color_adjust`): `economy`/`exact`; unknown dropped |
| `forced-color-adjust` | `forced_color_adjust` (`css_forced_color_adjust`): `auto`/`none`; unknown dropped |
| `mix-blend-mode` | `mix_blend_mode` (`css_mix_blend`): `normal`/`multiply`/`screen`/`overlay`/`darken`/`lighten`/`color-dodge`/`color-burn`/`difference`/`exclusion`/`hue`/`saturation`/`color`/`luminosity`; unknown dropped |
| `object-fit` | `object_fit` (`css_object_fit`): `fill`/`contain`/`cover`/`none`/`scale-down`; unknown dropped |
| `list-style-position` | `list_style_pos` (`css_list_pos`): `inside`/`outside`; unknown dropped |
| `font-kerning` | `font_kerning` (`css_font_kerning`): `auto`/`normal`/`none`; unknown dropped |
| `text-rendering` | `text_rendering` (`css_text_rendering`): `auto`/`optimizeSpeed`/`optimizeLegibility`/`geometricPrecision`; unknown dropped |
| `font-stretch` | `font_stretch` (`css_font_stretch`): `normal`/`condensed`/`expanded`/`ultra‑condensed`/`extra‑condensed`/`semi‑condensed`/`semi‑expanded`/`extra‑expanded`/`ultra‑expanded`; unknown dropped |
| `resize` | `resize` (`css_resize`): `none`/`both`/`horizontal`/`vertical`; unknown dropped |
| `scroll-behavior` | `scroll_behavior` (`css_scroll_behavior`): `auto`/`smooth`; unknown dropped |
| `touch-action` | `touch_action` (`css_touch_action`): `auto`/`none`/`manipulation`; unknown dropped |
| `overscroll-behavior` | `overscroll_behavior` (`css_overscroll`): `auto`/`contain`/`none`; unknown dropped |
| `backface-visibility` | `backface_visibility` (`css_backface`): `visible`/`hidden`; unknown dropped |

#### Layout / box decoration (Hito 23b-7)

These resolve into `css_style` like the box model: **not inherited** (read from the
element's own resolved style). The `css` module only resolves the *values*; how far
each is honoured at paint time is the presentation layer's job and is staged across
later milestones. Insets/`z-index`/`order` reuse the `CSS_LEN_*` sentinels.

| Property | css_style field(s) → value/clamp |
| :-- | :-- |
| `position` | `position` (`css_position`): `static`/`relative`/`absolute`/`fixed`/`sticky`; unknown dropped (unset) |
| `top`, `right`, `bottom`, `left`; `inset` shorthand | `inset_top/right/bottom/left` (`CSS_LEN_UNSET`/`CSS_LEN_AUTO`/signed px; `em`×16; `calc()` of same; `%` dropped). `inset` expands 1–4 values (CSS order; a `calc()` value survives the shorthand split — see *`calc()`* below). |
| `z-index` | `z_index` (signed, clamped `[−CSS_LEN_MAX, CSS_LEN_MAX]`; `auto` → unset) |
| `box-sizing` | `box_sizing` (`css_box_sizing`): `content-box`/`border-box`; unknown dropped |
| `border`, `border-top/right/bottom/left` | uniform/per-side shorthand: classifies each token as a width (px/`thin`=1/`medium`=3/`thick`=5), a `style` keyword, or a color, and sets the matching `border_*_{width,style,color}` for the affected side(s). Only the parts present are set (omitted longhands stay unset — no initial-value reset). |
| `border-width`, `border-style`, `border-color` | `border_*_width`/`_style`/`_color` expanded 1–4 values (CSS order all / `v h` / `t h b` / `t r b l`). Widths px ≥ 0 (or keyword); styles `css_border_style`; colors `0xRRGGBB`. |
| `border-top/right/bottom/left-width`/`-style`/`-color` | the single per-side longhand |
| `border-radius` | `border_radius` (first value, px ≥ 0; `%` dropped). Corner-by-corner / elliptical radii out of scope. |
| `box-shadow` | `shadow2_dx`/`_dy`/`_blur`/`_spread` (signed px) + `box_shadow_color` (`0xRRGGBB`/-1) + `box_shadow_inset` (1/0/-1). Single layer: ≤4 lengths in order dx, dy, blur, spread + optional color + optional `inset`; needs ≥2 lengths or dropped; `none` → explicit no-shadow; `url()` dropped |
| `outline` (+`-width`/`-style`/`-color`) | `outline_width`/`outline_style`/`outline_color` (uniform, same token classifier as `border`) |
| `outline-width` | `outline_width` (px ≥ 0, keywords `thin`=1/`medium`=3/`thick`=5, or `CSS_LEN_UNSET`). Longhand alias of the width component in the `outline` shorthand. |
| `outline-style` | `outline_style` (`css_border_style`). Longhand alias of the style component in the `outline` shorthand. |
| `outline-color` | `outline_color` (0xRRGGBB or -1). Longhand alias of the color component in the `outline` shorthand. |
| `outline-offset` | `outline_offset` (signed px, `CSS_LEN_UNSET` unset). Same length parser as box-model (`em`/`rem` ×16, `calc()`). |
| `flex-grow`, `flex-shrink` | `flex_grow`/`flex_shrink` stored ×100 (so `0.5` → 50), clamped `[0, CSS_FLEX_FACTOR_MAX]`, or -1 (unset) |
| `flex-basis` | `flex_basis` (px ≥ 0 / `CSS_LEN_AUTO` for `auto`\|`content` / `CSS_LEN_UNSET`; `%` dropped) |
| `flex` shorthand | sets `flex_grow`/`flex_shrink`/`flex_basis`: `flex: N` → N 1 0; `none` → 0 0 auto; `auto` → 1 1 auto; `initial` → 0 1 auto; up to three explicit values in order grow shrink basis. Per CSS Flexbox §7.1.1 the third component is a `<'flex-basis'>`, and a **unitless zero is a valid `<length>`** there, so `flex: 1 1 0` (a very common idiom) means basis 0 — not a third factor. A unitless NON-zero in that position is not a length and fails the whole declaration closed (no invented unit), matching `flex-basis` itself. |
| `order` | `order` (signed, clamped `[−CSS_LEN_MAX, CSS_LEN_MAX]`, or `CSS_LEN_UNSET`) |
| `align-items`, `align-self`, `align-content`, `justify-items` | `css_align_kw`: `stretch`/`flex-start`\|`start`/`flex-end`\|`end`/`center`/`baseline` (+`space-*` for `align-content`; +`auto` for `align-self`); unknown dropped |
| `flex-direction` | `flex_direction` (`css_flex_direction`): `row`/`row-reverse`/`column`/`column-reverse` |
| `box-orient` (2009 flexbox draft) | Alias of `flex_direction`: `horizontal`/`inline-axis` → `row`, `vertical`/`block-axis` → `column`. Reached via the vendor-prefix rule (`-webkit-box-orient`/`-moz-box-orient` strip to `box-orient`), so the `-webkit-line-clamp` idiom (`display:-webkit-box` + `-webkit-box-orient:vertical`) stacks vertically instead of dropping its axis. Any other value dropped. |
| `flex-wrap` | `flex_wrap` (`css_flex_wrap`): `nowrap`/`wrap`/`wrap-reverse` |
| `grid-template-rows` | `grid_rows` (track count, like `grid-template-columns`) |
| `row-gap` | `row_gap` (px, clamped `[0, CSS_GAP_MAX]`, or -1 unset). `column-gap`/`gap` keep feeding `gap` (first token); two-value `gap` row component is set only via `row-gap`. |
| `grid-auto-flow` | `grid_auto_flow` (`css_grid_flow`): `row`/`column`; `dense` ignored |
| `grid-column`, `grid-row` | `grid_col_span`/`grid_row_span` from a `span N` value, clamped `[1, CSS_GRID_SPAN_MAX]`; line-number / named-line forms out of scope (dropped) |
| `grid-template-areas` (2026-08-14) | `grid_areas`: the raw quoted-row text, kept verbatim (max `CSS_GRID_AREAS_MAX`, longer → **dropped**, never truncated: half a template would place items against a grid the author never wrote). It rides the same string pool `content` uses. `none` resets it to `""`. Parsed into a cell grid by `fx_grid_areas_parse` — see `spec/grid_areas.md`. |
| `grid-area` (2026-08-14) | `grid_area_name`: the single `<custom-ident>` form, reduced on the spot to `fx_grid_area_hash` (0 = unset), so an item's placement crosses the IPC codec as **one int** and the painter never sees a name. `auto`/`none` → 0. A value containing `/` or starting with a digit is the line-placement form and is **dropped** rather than mistaken for a name. |
| `grid-template`, `grid` (2026-08-14) | Shorthand: split on the last **top-level** `/` (top-level because `minmax(0,1fr)` and `repeat(2,1fr)` hold parens and commas but never a bare slash). The right half feeds `grid-template-columns`, the left half `grid-template-rows`, and quoted strings in the left half are **also** the areas template (CSS Grid 1 §7.4). Without a slash the whole value is the rows half. `grid` routes here too: taking its tracks and areas beats dropping the declaration for the implicit-track parts this engine does not model. |
| `border-collapse` | `border_collapse` (`css_border_collapse`): `collapse`/`separate`; unknown dropped |
| `border-spacing` | `border_spacing` (signed px, `CSS_LEN_UNSET` unset): the first length only (two-value h/v → only h honoured in v1); px/em/rem/0, accepts a bare non-zero number as px; clamped `[0, CSS_BORDER_SPACING_MAX]` |
| `empty-cells` | `empty_cells` (`css_empty_cells`): `show`/`hide`; unknown dropped |
| `caption-side` | `caption_side` (`css_caption_side`): `top`/`bottom`; unknown dropped |
| `table-layout` | `table_layout` (`css_table_layout`): `auto`/`fixed`; unknown dropped |

#### Visibility, overflow, cursor, text-overflow, word-break

| Property | Resolved into `css_style` | Painted? |
| :-- | :-- | :-- |
| `visibility` | `visibility` (`css_visibility`): `visible`/`hidden`/`collapse`; `collapse` (meant for table rows) has no real table-row model here, so it collapses to `hidden` | **Yes.** `hidden` skips painting the box/its content but keeps its layout space (unlike `display:none`, which removes it entirely). **It INHERITS (CSS 2.1 §11.2)** and is resolved per-run by `page_view` from the nearest ancestor that sets it, so text with no box of its own (a bare `<span>`) hides too, and a descendant that declares `visibility:visible` re-appears inside a hidden subtree. The pure rule is `pv_content_hidden(box_hidden, run_visibility)`: an explicit value on the run beats the enclosing box stack in both directions. Gating is per-FRAGMENT; a text row short-circuits only when every fragment is hidden. A nested container (flex/grid) inside a hidden box is a known v1 gap — see below. |
| `overflow`, `overflow-x`, `overflow-y` | `overflow_x`/`overflow_y` (`css_overflow`): `visible`/`hidden`/`scroll`/`auto`; `clip` maps to `hidden` (no scroll). The `overflow` shorthand sets both axes to the same value (the two-token per-axis form is out of scope — use the longhands). | **Yes** (2026-07-09). Clipping is painted for in-flow box rows (the main `paint_structured` loop, `ov_reconcile` per row) and for positioned boxes (the two-pass painter applies the same ancestor clip). The clip rect is the box's content area after padding. `text-overflow:ellipsis` with `overflow:hidden+white-space:nowrap` continues to work (pre-existing). |
| `cursor` | `cursor` (`css_cursor`): `auto`/`default`/`pointer`/`text`/`move`/`not-allowed`/`help`/`wait`/`crosshair`/`grab`/`zoom-in`/`none`; unknown dropped | **Partially.** v1 only distinguishes `pointer` (shows the existing hand cursor, on ANY element — not just links) from every other value (shows the default arrow); the rest resolve for completeness/`debug_dom` and a future milestone that loads more cursor theme shapes. Overriding a **link's** default hand cursor away (e.g. `a{cursor:default}`) is not yet honoured. |
| `text-overflow` | `text_overflow` (`css_text_overflow`): `clip`/`ellipsis` | **Yes**, but only where `white-space:nowrap` is also set (the only signal this engine has that a line is meant to stay on one row, since `overflow:hidden` clipping is not painted yet): the line truncates at the character that fits and an ellipsis is appended. Truncating mid-word is at a UTF-8 cluster boundary, not a word boundary (matches real `text-overflow`). Text from a later inline run on the *same* visual line (after the one that triggered truncation) is a known v1 gap. |
| `word-break`, `overflow-wrap`, `word-wrap` | `word_break` (`css_word_break`): `normal`/`break-all`/`keep-all` (word-break) or `normal`/`break-word`/`anywhere` (overflow-wrap/word-wrap). `break-all` → `CSS_WB_BREAK` (greedy); `break-word` → `CSS_WB_BREAK_WORD` (last resort, min-content is still the longest word); `anywhere` and `word-break:break-word` → `CSS_WB_ANYWHERE` (same breaks, but they count for min-content, CSS Text 3 5.5) — see note below | **Yes**, with the two CSS semantics kept distinct. `break-word` (last resort): a word that does not fit the space left on the line wraps *whole* to the next line, and is split at UTF-8 cluster boundaries only when it is wider than the *entire* line. `break-all` (greedy): a word that does not fit the remaining space is split immediately to fill the current line. |

**word-break vs overflow-wrap (two distinct behaviours).** Real CSS gives
`word-break: break-all` (breaks greedily, even where unnecessary) and `overflow-wrap:
break-word`/`anywhere` (breaks only as a last resort) different semantics, and this engine
now models both: `break-all` → `CSS_WB_BREAK`, `break-word`/`anywhere` → `CSS_WB_BREAK_WORD`
(the deprecated `word-break: break-word` is an alias of the latter). Collapsing the two into
one value used to chop the last word on **every** line of any element carrying the near-universal
defensive rule `word-wrap:break-word` (e.g. DuckDuckGo result snippets: "cre|ating", "u|sed");
fixed 2026-08-03. `overflow-wrap:anywhere` and `word-break:break-word` (`CSS_WB_ANYWHERE`)
break like `break-word` but also count in the min-content width (Text 3 §5.5): with `break-word` a
table column keeps its longest word. Under `white-space:nowrap` nothing breaks. `word-break: keep-all` (CJK
line-breaking) is not modeled and falls back to `normal`.

`visibility`/`overflow_x`/`overflow_y`/`cursor` are **not inherited** (read from the
element's own resolved style, like `position`/`border`) and live on `pv_box_def`/the
box-definition tree, gated behind `caps.css` as a whole (like the rest of the box
decoration); a block that sets *only* one of these four (no other box property) still
registers a box-def entry, but box registration itself remains scoped to block-level
tags (the same scope the rest of the box model has — `cursor:pointer` on a bare inline
`<a>` does not register a box; wrap it in a block-level element, or rely on the link's
already-hand-cursor default). `text_overflow`/`word_break` **inherit** like
`white-space` (nearest ancestor wins) and live on the run (`pv_run`/`rd_block`).

### font-size: absolute vs relative (2026-07-31)

Until this milestone `font_scale` was a single percent that the painter **multiplied**
onto the block's user-agent size. That is correct for `em`/`%` and wrong for every
absolute unit: `h1 { font-size: 40px }` became `250% × (16px × 2.0 heading scale) = 80px`,
exactly twice what Firefox paints. Every author-styled heading on the web rendered at
double size, which is the single loudest "this page is broken" signal.

`css_style` therefore carries a companion flag:

```c
int font_scale;  /* percent, or 0 (unset) */
int font_abs;    /* 1: percent is OF THE 16px ROOT (absolute); 0: of the inherited size */
```

**Given** a declaration `font-size: V`
**when** `V` uses an absolute unit (`px`, `pt`, `rem`, `vw`/`vh`/`vmin`/`vmax`) or an
absolute keyword (`xx-small`…`xx-large`, `medium`)
**then** `font_scale = round(V_in_px / 16 × 100)` and `font_abs = 1`, and the painter
uses `16px × font_scale/100` — the user-agent heading scale is **discarded**, exactly as
a real cascade discards it when the author sets the property.

**Given** a declaration using `em`, `%`, `smaller` or `larger`
**when** it is resolved
**then** `font_abs = 0` and the painter keeps multiplying the block's UA size, so
`<h1>big <span style="font-size:.5em">small</span></h1>` still halves the heading.

**Chained relatives.** `resolve_context` walks from the run outward. A relative
declaration does not stop the walk: it accumulates into a multiplier and the walk
continues, so `.card{font-size:14px} .card h3{font-size:1.2em}` resolves to
`14 × 1.2 = 16.8px` (absolute). The walk stops at the first **absolute** declaration, or
at the root — where a leftover pure-relative chain keeps `font_abs = 0` (the pre-existing
behaviour, which is right for an inline inside a heading).

**WHERE the absolute declaration sits decides whether it replaces the heading scale
(2026-08-14).** "The author set the property" means *on this element*. A declaration on
an **ancestor** is the heading's **inherited value**, and the user-agent rule
`h1 { font-size: 2em }` still doubles it. So `resolve_context` records whether the
absolute size was found at-or-inside the heading (`heading_here`) or outside it, and only
the first case sets `font_abs = 1`:

| declaration | h1 renders at | why |
| :-- | :-- | :-- |
| `h1 { font-size: 40px }` | 40px | same element, the author's rule wins |
| `h1 > span { font-size: 20px }` | span at 20px | inside the heading, same reasoning |
| `body { font-size: 16px }` | **32px** | inherited value; the UA `2em` still applies |
| `body { font-size: 20px }` | **40px** | idem, 2 × 20 |
| `body { font: 16px/1.2 sans-serif }` | **32px** | the shorthand is the same declaration |

Treating *every* absolute size as a replacement made `body { font-size: 16px }` — which
is on essentially every real page, and is what the `font` shorthand expands to — render
`h1`, `h2` and `p` **at exactly the same size**: the document lost its heading hierarchy
entirely. Measured against Firefox: `h1` 38.4px line vs our 23px.

The above-heading case is exact rather than approximate, and needs no new arithmetic:
`font_scale` is already a percent **of the same 16px root** the UA base is built from, so
`base(= scale × 16) × font_scale/100(= px/16) == scale × px`. Passing `font_abs = 0`
therefore makes the painter compute the right number with the multiply it already does.

`rem` is absolute by definition (root em). Viewport units resolve through the same
normalized 1920×1080 desktop the `@media` queries use, then become an absolute percent
of 16px.

### rem is rebased on the root font-size (2026-08-10)

The root element's own `font-size` **defines what `rem` means** for the whole sheet. The
`html { font-size: 62.5% }` idiom (so that `1rem` = 10px and authors can think in tens)
is near-universal in real stylesheets, and treating `rem` as a fixed 16px rendered every
such page **1.6× too large** — measured against Firefox on `tests/parity/pages/rem-62.html`.

**Dado** a stylesheet whose root element (`html` or `:root`) resolves a `font-size`
**cuando** the sheet is parsed
**entonces** every `<number>rem` length in it resolves against that root size, not 16px;
`html{font-size:62.5%}` + `font-size:1.6rem` renders at 16px, and `padding:1.6rem` is 16px.

**Dado** a stylesheet whose root element declares no `font-size`
**cuando** the sheet is parsed
**entonces** `rem` stays exactly `px × 16` and the parse is **byte-identical** to before —
the rebase never runs, so the default path pays nothing.

Mechanism (`css_parse_scoped`): the sheet is parsed once, the root font-size is read back
through the **real cascade** (`css_resolve` for tag `html`, which is also what matches
`:root` — so specificity, `!important`, document order and `@media` gating all apply for
free, with no second selector engine to keep in sync). If that size differs from 16px, the
sheet's counters are rewound and the text is re-parsed after `rem_rebase` rewrites every
`<number>rem` token into the equivalent `<number × root>px`. Rewriting the **text** rather
than threading a base through the 22 `interp_len` call sites is what makes one change cover
`font-size`, `line-height`, every box length, `calc()`/`min()`/`max()`/`clamp()`,
shorthands, gradients and `var()`-substituted values at once.

`rem_rebase` is pure (text in, text out) and fails closed — it returns NULL on any
overflow and the caller keeps the unrebased sheet. What it must **not** touch:

- **At-rule preludes.** Inside `@media (min-width: 48rem)` the spec says `rem` means the
  *initial* font-size (16px), never the author's root, so everything from `@` to the
  opening `{` or `;` is copied verbatim. Rebasing it would silently change *which*
  `@media` blocks apply.
- **Quoted strings and `url(...)`.** `content: "5rem"` is text, not a length.
- **Anything not a length token.** `rem` is rewritten only when it directly follows a
  number whose own preceding character is not an identifier character, and is itself not
  followed by one — so `x2rem`, `1.5remx` and a `--grem` custom property are left alone,
  and a leading `-` is preserved (`-1.5rem` → `-15px`).

**Known quantization:** the root size is read back as `font_scale`, an integer percent of
16px, so `62.5%` round-trips as 63% → 10.08px rather than 10px (≤0.5% on any value, ≤0.25px
on a 32px heading). Out of scope: `em` remains approximated as ×16 rather than the parent's
computed size.

### Property inventory (supported vs missing)

**Supported** (resolved into `css_style`, gated downstream as noted):

- *Color / background*: `color`, `background-color`, `background` (color only).
- *Text*: `text-align`, `font-size`, `font-weight`, `font-style`, `line-height`,
   `text-decoration`(`-line`), **`text-decoration-color`**, **`text-decoration-style`**,
   **`font-family`**, **`text-transform`**, **`font-variant`** (`small-caps`,
   **painted** 2026-07-10 as uppercase),
   **`letter-spacing`**, **`word-spacing`**, **`text-shadow`**, **`opacity`**,
   **`vertical-align`**, **`text-indent`**, **`white-space`** (wrap/no-wrap only),
   **`tab-size`** (carried; **painted** 2026-07-10 in pre/pre-wrap blocks for
   tab characters, but `pv_build`'s whitespace collapse still turns raw tabs
   into single spaces before flow sees them — the property is correct, the
   upstream collapse is a separate gap),
   **`direction`** (carried, **painted** 2026-07-10 as a record; the v1
   paint does not actually reorder inline runs RTL, it just carries the
   value downstream),
   **`text-overflow`** (painted with `white-space:nowrap`), **`word-break`**/
   **`overflow-wrap`**/**`word-wrap`** (painted; `break-all` greedy vs
   `break-word`/`anywhere` last-resort kept distinct — 2026-08-03),
   **`list-style-position`** (inside/outside; carried, **painted** 2026-07-10
   as a record — the v1 engine already prepends the marker, so inside/outside
   differ only when the marker layout differs, which a v1 follow-up will
   refine),
   **`hyphens`**, **`user-select`**, **`caret-color`** (**painted** 2026-07-10:
   tints the text caret of a focused form control; `auto`/unset keeps the theme
   caret; gated by `caps.css`).
- *Layout / box*: `display` — `none`/`block`/`inline`/`inline-block`/`list-item`/
   `flex`/`inline-flex`/`grid`/`inline-grid` **and, since 2026-08-11, the whole table
   family** (`table`/`inline-table`, `table-row`, `table-cell`, `table-caption`,
   `table-row-group`/`-header-group`/`-footer-group`, `table-column`/`-column-group`;
   see the dated section above) —, `gap`(`grid-gap`/`column-gap`), `justify-content`,
   `grid-template-columns` (`repeat()`/`minmax()`-aware track **count**), `margin`
   (+longhands), `padding`(+longhands), `width`, `min-width`, `max-width`,
   `height`, `min-height`, `max-height` (**all four painted** 2026-07-10:
   `width`/`max-width` are the existing cap, the new four are `min-width`/`height`/
   `min-height`/`max-height` applied at `open_box`/`close_top_box`),
   `aspect-ratio` (carried on `pv_box_def`, **painted** 2026-07-10: a fixed
   aspect ratio sizes the box's height from its width when no explicit
   height is given) — all length-valued properties among these accept `calc()`
   and the math functions `min()`/`max()`/`clamp()` (see *Math functions* below).
- *Logical properties* (2026-07-10, physical mapping — see *Logical properties*
   below): `margin-inline`(`-start`/`-end`), `margin-block`(`-start`/`-end`),
   `padding-inline`(`-start`/`-end`), `padding-block`(`-start`/`-end`),
   `inset-inline`(`-start`/`-end`), `inset-block`(`-start`/`-end`),
   `inline-size`, `block-size`, `min-inline-size`, `max-inline-size`,
   `min-block-size`, `max-block-size`.
- *Alignment shorthands* (2026-07-10): **`place-items`** (→ `align-items` +
   `justify-items`), **`place-content`** (→ `align-content` + `justify-content`),
   **`place-self`** (→ `align-self`; the justify-self half has no engine slot and
   is ignored — documented simplification, like `list-style`'s ignored tokens).
   **`gap`/`grid-gap`** accept the two-value form `gap: <row> <col>` (row feeds
   `row-gap`, column feeds `gap`; the one-value form keeps its prior semantics).
- *Font shorthand* (2026-07-10): **`font`** — `[style] [variant] [weight]
   size[/line-height] family`, e.g. `font: italic bold 16px/1.5 sans-serif`.
   Emits `font-style`/`font-variant`/`font-weight`/`font-size`/`line-height`/
   `font-family` through the same interpreters as the longhands. `size` and
   `family` are both required (per CSS); system keywords (`caption`/`menu`/…)
   and unparseable sizes drop the whole shorthand (fail closed).
- *Layout / box decoration* (**Hito 23b-7**): **`position`** (+`top`/`right`/
   `bottom`/`left`/`inset`/`z-index`), **`box-sizing`**, **`border`**(/`-width`/
   `-style`/`-color`, per-side + longhands), **`border-radius`**, **`box-shadow`**
   (single-layer, **outset + inset both painted** 2026-07-10 — inset is the
   same painter clipped to inside the border box with the offset translating
   toward the opposite edge),
   **`outline`**(+`-width`/`-style`/`-color` longhands), **`outline-offset`**,
   **`flex`**(/`-grow`/`-shrink`/`-basis`), **`order`**,
   **`align-items`/`align-self`/`align-content`/`justify-items`**, **`flex-direction`**,
   **`flex-wrap`**, **`grid-template-rows`**, **`row-gap`**, **`grid-auto-flow`**,
    **`grid-column`/`grid-row`** (`span N`),
   **`border-collapse`**, **`border-spacing`**, **`empty-cells`**,
   **`caption-side`**, **`table-layout`.
   **Painted** since the CSS layout expansion
   batch: `flex-wrap` (multi-line wrapping), `row-gap` (distinct grid/flex-wrap cross
   gap), `align-items`/`align-self` (flex row cross-axis only). Still value-resolved
   only (not yet painted): `border`/`box-shadow` rendering, `align-content`,
   grid item placement (`grid-column`/`grid-row: span N`), grid cross-axis alignment.
   `position`/`z-index` are **painted** (2026-07-09): positioned boxes are painted in
   a two-pass pass (negative z-index behind in-flow, z-index≥0 above in-flow), each
   with overflow clipping applied from ancestors.
- *Lists*: `list-style-type`, `list-style` (type token only).
- *Float* (**spec/float.md**): **`float`** (`left`/`right`/`none`), **`clear`**
  (`left`/`right`/`both`/`none`). Consumed by the painter as side-by-side float bands
  that nest in the open box stack; see spec/float.md for the v1 scope.
- *Visibility / overflow / cursor / interaction*: **`visibility`** (painted: skip-draw, space
   reserved), **`overflow`**/**`overflow-x`**/**`overflow-y`** (painted: clips
   in-flow rows and positioned boxes to ancestor `overflow:hidden` rects;
   2026-07-09; the `clip` keyword resolves to the same clipping as `hidden`),
   **`cursor`** (painted: `pointer` shows the hand cursor on any
   element, the rest resolve but paint as the default arrow),
   **`appearance`**, **`pointer-events`** (**wired** 2026-07-10: `none` on a
   box or an ancestor box removes the element from hit-testing — links under it
   do not hover/click, `cursor` does not resolve there; rides the box-def tree
   like `cursor`, so it is caps.css-gated by construction),
   **`content-visibility`** (**wired** 2026-07-10: `hidden` folds into the box's
   `visibility` at page_view time — contents skip painting but keep their layout
   space, the same documented simplification as `visibility: collapse`; `auto`/
   `visible` have no effect).
- *At-rules / cascade*: `@media` (subset: `prefers-color-scheme`, `screen`/`print`/
  `all`, `min/max-width`), `!important`.
- *Values*: **`calc()`** (`+`/`-`/`*`/`/`, parens, dimensionally checked) and
  **`var()`**/custom properties (a page-global `--name` table, `CSS_VAR_MAX_DEPTH`
  bounded), composing with each other and every shorthand tokenizer.

(Properties in **bold** are the Hito 23b-7 batch. The `css` module resolves their
values; honouring the rest at paint time — full flex/grid sizing, out-of-flow
positioning beyond Stage 2 — is staged across later milestones.)

### Propiedades ausentes del parser — inventario MEDIDO (2026-08-11)

Esta lista no se escribió de memoria: sale de comparar la tabla de despacho real
(`grep -o 'strcmp(prop, "[a-z-]*"' src/css.c`, 199 entradas) contra las propiedades
que el corpus de paridad usa. Una propiedad ausente de esa tabla se **descarta
entera**, en silencio. Ordenadas por valor visual medido en `make parity`:

1. **Multicolumna** — `column-count`, `column-width`, `columns`, `column-rule`
   (+`-width`/`-style`/`-color`), `column-span`, `column-fill`. Sonda
   `tests/parity/pages/multicol.html`: **35.88**, la brecha abierta más cara.
   `column-gap` sí se parsea, pero como alias de `gap` (flex/grid), no como canal
   de multicolumna. Usos en el corpus: 11 en wikipedia, 6 en jkanime.
2. **Porcentajes en padding/margin** — no es una propiedad ausente sino un *valor*
   ausente: `interp_len` descarta `%`, y `expand_box4` descarta el shorthand
   **entero** ante `padding: 2% 5%`. Sonda `pct-box.html`: **16.10**. 149
   declaraciones entre jkanime, slashdot y wikipedia. Diseño ya decidido: espejar
   el canal por-mille de `width_pct`, resolviendo contra el **ancho** del bloque
   contenedor en las cuatro caras (CSS 2.1 §8.4). El `%` de `height` queda fuera a
   propósito: con altura contenedora `auto`, CSS lo computa a `auto`, que es
   exactamente lo que hoy hace descartarlo.
3. **Colocación de grid por nombre/línea** — `grid-template-areas`, `grid-area`,
   `grid-column-start`/`-end`, `grid-row-start`/`-end`, `grid-auto-rows`,
   `grid-auto-columns`, `justify-self`. Hoy los ítems van round-robin `índice %
   cols`.
4. **Bordes e imagen** — `border-image` (+`-source`/`-slice`/`-width`/`-outset`/
   `-repeat`), radios lógicos (`border-start-start-radius` y familia),
   `object-position`, `clip-path`, `mask` (+familia), `box-decoration-break`.
5. **Transform individuales** — `translate`, `rotate`, `scale` como propiedades
   propias (el shorthand `transform` sí está).
6. **Contadores y comillas** — `counter-reset`, `counter-increment`, `counter()`
   dentro de `content`, `quotes`, `list-style-image`.
7. **Tipografía fina** — `font-feature-settings`, `font-variation-settings`,
   `font-optical-sizing`, `text-wrap`(`-style`), `line-clamp`/
   `-webkit-line-clamp`, `text-underline-offset`, `text-decoration-skip-ink`,
   `text-emphasis`.
8. **Escritura y dirección** — `writing-mode`, `text-orientation`, `unicode-bidi`
   (las propiedades lógicas ya mapean a físicas asumiendo `horizontal-tb` + LTR).
9. **Scroll e interacción** — `scroll-margin*`, `scroll-padding*`,
   `scroll-snap-*`, `overflow-anchor`, `will-change`.
10. **Palabras clave de tamaño intrínseco** — `min-content` / `max-content` /
    `fit-content()` como valores de `width`/`height`/tracks.
11. **`all`** (el reset universal).

**Not yet supported** (dropped / fail closed unless noted), highest cosmetic value
first:

- *Box decoration, finer grain*: corner-by-corner / elliptical `border-radius`,
  multi-layer `box-shadow`, `box-shadow` blur/spread *rendering* (resolved but not
  yet painted), `border-image`. The single-layer outset + inset **is** painted
  since 2026-07-10; multi-layer / per-corner radii / blur quality remain gaps.

**Parsed/resolved, but carried in `css_style` without an active paint effect
(2026-07-10 audit).** These properties are accepted by the parser, cascade
through the same pipeline, and ride the wire to the GUI — but the v1
engine does not act on them yet. Listed here so a reader of `css_style`
does not assume every field is wired; when a later milestone wires one
of them, the field already has the value ready. Grouped by family:

- *Background image / decoration*: `background-clip`/`background-origin`/
  `background-attachment` (parsed, no paint effect yet — v1 always paints
  as if `border-box`/`scroll`). `background-image: linear-gradient(...)`
  left this list 2026-07-11: it resolves to the `bg_grad_*` fields and
  paints as a Cairo linear pattern. `background-image: url(...)`,
  `background-size` and `background-repeat` left this list 2026-07-16
  (Hito M1.2c, see below): the URL is fetched/decoded under the same
  `caps.images` + `rdp_image_decision` gate as an `<img>` (never a bypass
  of policy) and painted scaled per `background-size`
  (`auto`/`cover`/`contain`) and tiled per `background-repeat`
  (`repeat`/`no-repeat`/`repeat-x`/`repeat-y`; `space`/`round` fall back to
  `repeat`, spacing/rounding the tiles is a v2 refinement).
- *Compositing / containment*: `isolation`, `contain` (no stacking-context /
  paint-tree partitioning in the v1 painter). `content-visibility` left this
  list 2026-07-10 (`hidden` folds into `visibility`, see above).
- *Color/meta*: `color-scheme`, `print-color-adjust`, `forced-color-adjust`,
  `object-fit`, `accent-color` (no checkbox/radio widgets to tint yet —
  form controls collapse to text boxes/buttons), `appearance`,
  `mix-blend-mode`. `image-rendering`, `caret-color` and `pointer-events`
  left this list 2026-07-10 (painted/wired, see above). `image-rendering:
  pixelated`/`crisp-edges` selects the nearest-neighbour scaling filter when
  the painter blits a decoded image (needs `caps.images` to matter, gated by
  `caps.css` like the rest of the author presentation). The `image-rendering`
  filter, the `caret-color` tint and the `pointer-events` hit-test skip are
  unit-tested through rd_build and compile-verified in the GUI painter, but not
  yet visually verified in a live session (headless export has no images-on
  flag, no focused caret and no pointer).
- *Interaction*: `hyphens`, `user-select`, `resize`, `scroll-behavior`,
  `touch-action`, `overscroll-behavior`, `backface-visibility`,
  `font-kerning`, `text-rendering`, `font-stretch`.
- *Flex/grid extras (parsed, not yet placed)*: `align-content`,
  `justify-items`, `grid-template-rows`, `grid-auto-flow`,
  `grid-row: span N` (row spans are resolved but not honored — the flat
  row-major placement has no per-item row height accounting). `grid-column:
  span N` left this list 2026-07-11: a column span is honored by the layout
  engine (the item occupies N consecutive columns + the gaps between them,
  clamped to the columns remaining in its row, which is CSS auto-placement
  behaviour).
- *Table properties*: `border-collapse`, `border-spacing`, `empty-cells`,
  `caption-side`, `table-layout` (no proper table layout; the engine
  flattens `<table>` to per-cell block-defs, so these would only
  matter when a real table layout is added).
- *Out of v1 engine scope*: `text-decoration-thickness` (resolved; the
  painter uses the `deco_thick` field but currently collapses it to the
  default 1.0 in v1), `vertical-align` length / `top` / `middle` /
  `bottom` keywords (only `sub`/`super`/`baseline` are painted).
- *Positioning, finer grain*: text **wrapping around** a single float (a float
   followed by non-floated content — v1 float bands are self-contained rows; see
   spec/float.md), line-number / named grid placement (only `span N` is
   resolved). `overflow` clipping and
   `z-index` negative stacking **are** painted since 2026-07-09.
- *Backgrounds beyond a solid color, a linear/radial/conic gradient or a
  single image*: `repeating-*` gradients (fail closed to unset), multi-layer
  `background-image` (comma-separated list — v1 keeps only one layer),
  `background-position` (v1 always paints from the top-left corner, which
  matches the CSS initial value `0% 0%` so this is the common case, not a
  visible regression), `background-size` `<length>`/`<percentage>` (only
  the `auto`/`cover`/`contain` keywords are honored), `background-repeat:
  space`/`round` spacing (falls back to plain tiling).
- *Transitions*: `transition` (hover interpolation). `transform`, `filter`
  (incl. `drop-shadow`), `animation`/`@keyframes` **are** supported — see
  the compositor/interp specs and the dated sections above. The `@keyframes`
  table is bounded (`CSS_MAX_KEYFRAMES` 4): a 5th block is **skipped in place**
  (balanced skip, like `@font-face` past its cap), never aborts the rest of
  the sheet — aborting would silently drop every later rule of the page
  (measured on jkanime: 25 `@keyframes` blocks discarded all
  `position:absolute` overlays, 4x page height).
- *Text, finer grain*: `text-transform: full-width`, `letter-spacing`/`text-indent`
  in `%`/viewport units, `text-decoration-thickness`,
  `vertical-align` length/`top`/`middle`/`bottom`, `white-space` whitespace
  *preservation* (only the wrap distinction is consumed),
  `text-overflow: ellipsis` on a line with more inline
  content after the truncation point (v1 gap), `writing-mode`.
- *Flex/grid, finer grain*: `align-content` (parsed/resolved, not yet painted —
  only `align-items`/`align-self` reach the painter), grid per-item placement
  (`grid-column`/`grid-row: span N` are resolved but not yet honoured — every grid
  item still occupies exactly one cell), `fr` weights/named tracks (every counted
  track — `repeat()`/`minmax()`-aware since this batch — still lays out as an
  equal-width column), `justify-items` (parsed/resolved, not yet painted).
  **Flex-direction `*-reverse`** and **`flex-wrap: wrap-reverse`** were the last
  `*-reverse` reversal gap: `row-reverse` reverses the visual order of items on
  the main axis; `column-reverse` reverses the visual stack of items (first item
  at bottom, last at top); `wrap-reverse` reverses the cross-axis line order
  (first line at bottom, last at top). All three are now painted (Hito 2026-07-09).
- *Selectors* (**inventory corrected 2026-08-11**): what is actually **missing** is
  `::selection` / `::first-line` / `::first-letter` and any other pseudo-element
  beyond `::before`/`::after`; nesting (`&`); `:nth-child(An+B of S)`; and
  combinator-bearing or multi-compound arguments inside `:not()`/`:is()`/`:where()`
  (the sub-selector grammar is one simple compound, `CSS_MAX_SUB_SELS` of them).
  **Supported** — and previously mis-listed here as missing —
  `:not()`/`:is()`/`:where()`/`:has()`, the whole of-type family
  (`:first-of-type`/`:last-of-type`/`:only-of-type`/`:nth-of-type`/
  `:nth-last-of-type`), `:empty`, `:target`, `:lang()`, `::before`/`::after`, the
  sibling combinators `+`/`~`, and the `:nth-child`/`:nth-last-child` An+B family.
  Dynamic pseudos (`:hover`/`:active`/`:focus`/`:focus-within`/`:focus-visible`)
  parse and match **from `css_element.state`**, which is 0 on a freshly loaded page,
  so none of them matches until the engine sets the bit; `:visited` never matches by
  Zero-Knowledge design.
- *Values*: `%`/viewport units anywhere (`calc()`/plain lengths alike), `url()`
  anything, `@import`/`@font-face`. `calc()` and `var()`/custom properties **are**
  supported (see below) — a simplified, bounded, non-executing subset.

**Text-presentation extensions (Hito 23b-6).** `font-family` / `text-transform` /
`letter-spacing` / `word-spacing` / `text-shadow` / `opacity` / `vertical-align` /
`text-indent` / `white-space` resolve through the **same cascade** as the other
properties (a `<style>` rule, a selector, and inline `style=` all feed them, inline
winning, `!important` honored). In CSS they all **inherit**; in this flat model the
caller (page_view) takes the value from the **nearest ancestor** that sets each, exactly
like `color`. They are **presentation**, so render_doc applies them only with `caps.css`
(Privacy/Secure by Default), like the author colors. `font-family` maps a name to a
**generic bucket** (the engine has no font files to match exact families); `text-shadow`
keeps a single layer (blur ignored); `white-space` consumes only the wrap/no-wrap
distinction; `list-style-type` changes the `<li>` marker (structural — page_view bakes it
into the run text, so it is carried by default, not gated). None can ever phone home:
`url()` (a `@font-face`/list-style-image) is dropped on every one of them.

**Box model (Hito 23b-3).** `margin` / `padding` / `width` / `max-width` resolve through the
**same cascade** as the other properties (a `<style>` rule, a selector, and inline `style=`
all feed them, inline winning). **Lengths** accept `px`, a bare `0`, `em`/`rem` (×16 px,
the engine's base font), **viewport units** (`vw`/`vh`/`vmin`/`vmax`, see *Viewport
units* below), and `calc()` of the same (see *`calc()`* above); `%` and other units
are **dropped** (fail closed — they need a containing-block width the
parser does not have). **Exception (Hito 32): `width` and `max-width` accept `%`** —
the parser cannot resolve them either, so they are carried **symbolically** as
per-mille (`css_style.width_pct`/`max_width_pct`, `99.8%` → `998`, clamped to
`(0, 1000%]`, junk fails closed) and resolved at **layout time** against the actual
containing width by the pure `bx_width_cap(px_cap, pct, avail)` (`[[box_style]]`; both
caps set ⇒ the tighter wins). This is what 960.gs-grid sites (Slashdot's
`.grid_24{width:99.8%}`) need to lay out. They are **not inherited** (a box
describes its own element, so page_view reads them from that element's resolved style, not up
the ancestor chain). page_view turns them into a per-block placement (left/right inset, an
optional width cap, a centered flag, and a top/bottom margin override) that the presentation
layer applies; like the author *colors* and `text-align`/`font-size`, the **box is gated behind
`caps.css`** (Privacy/Secure by Default — author box metrics can shrink content to
unreadability, so they stay off until the user opts in). The geometry math (cap + centering +
insets within an available width) lives in the pure, tested `box_style` helper `bx_place`.

**Out of scope of the box model (v1, Hito 23b-3), fail closed / UA fallback — updated
2026-07-11:** `%`/viewport units (except the symbolic `width`/`max-width` per-mille channel,
Hito 32), and **nested** author boxes do not compose for the run-level horizontal placement
(the nearest block ancestor that sets a box wins; an outer wrapper's `max-width`/centering
still reaches its descendants because they all share that ancestor) — the box-def TREE
(Step D) does compose decoration. No longer out of scope: vertical `padding-top/bottom`
(the box engine reserves top/bottom padding+border at open/close, Hito 23b-8), `border`
(painted since Step C), and `box-sizing` (2026-07-11: `border-box` subtracts the horizontal
padding+border from the width cap via the pure `bx_content_cap` before `bx_place`; without a
declared padding/border the two models coincide, so the box-def path — which exists exactly
when padding/border/etc. are declared — is the only place that needs it).

**Container layout params (Hito 23b-2, extended by the CSS layout expansion batch).**
`gap` / `justify-content` / `grid-template-columns` / **`flex-wrap`** / **`row-gap`** /
**`align-items`** resolve through the **same cascade** as the other properties (so a
`<style>` rule, a compound/id selector, and an inline `style=` all feed them, inline
winning). They are **not inherited** (they describe the flex/grid container element
itself, so the caller reads them from that element's resolved style, not up the
ancestor chain); **`align-self`** is the mirror-image ITEM property (like the Stage 3
flex-grow/-shrink/-basis/order), read from the element one step more inner on the walk.
page_view consumes them to parameterize the flex/grid layout, which is **always
applied and not gated by `caps.css`** (doctrine: "Layout != estilo de autor" —
geometry is structure, it opens no socket and leaks nothing). Only author *colors*
stay behind `caps.css`. See `spec/box_tree.md` for how `layout_flex`/`layout_grid`
consume `flex-wrap` (multi-line packing by flex basis), `row-gap` (falls back to
`gap` when unset — `has_row_gap` defaults to 0 under zero-init, so every caller that
predates the property keeps its exact prior geometry), and `align-items`/`align-self`
(cross-axis offset within a flex line; grid cross-axis alignment is still deferred).

**Custom properties + `var()` (CSS layout expansion; scoped collection 2026-07-29).**
`--name: value` declarations feed one flat, **page-global** table. **Sizing (2026-09-29,
measured on github.com):** the table is a heap-allocated, hash-indexed store that grows
on demand up to `CSS_MAX_CUSTOM_PROPS` (65536) entries; a name may be up to
`CSS_VAR_NAME_MAX` (256) bytes and a value up to `CSS_URL_MAX` (1024) bytes, the same
bound as any declaration value. The previous fixed 512-entry table with names and
values capped at `CSS_TOK_MAX` (64) is exactly what a real design system exceeds:
Primer declares 2443 distinct names, and a value such as
`var(--borderWidth-default) solid var(--borderColor-accent-emphasis)` or a
`font-family` stack is longer than 64 bytes, so it was silently dropped and every
declaration referencing it failed. A name or value beyond its bound is still dropped
whole, never truncated (a line in the table is either the author's or absent; a later
*collected* declaration of the same name overwrites an
earlier one). Collection is **structure-aware**, not a raw text scan
(`collect_custom_props_scoped`): a declaration is collected only when **(a)** every
enclosing `@media` block matches the render context (same `media_matches` gate as
rule parsing — a dark-palette block under `@media (prefers-color-scheme: dark)` is
invisible in a light render), and **(b)** its rule's selector group contains at least
one **root-scoped** selector: a single compound (no combinators) made only of
`:root`, `html`, `body`, `*`, and/or `.class` parts whose classes are actually
present on the document's `<html>`/`<body>` elements. The caller passes those classes
via `css_parse_scoped(text, len, media, root_scope, out)` (`root_scope` = space-
separated class list, NULL = none); `css_parse`/`css_parse_media` pass NULL.
**Root matcher (2026-09-29):** when the caller also supplies
`css_media.scope_match` (a callback that answers "does this parsed selector match the
document's `<html>` or `<body>`?"), a selector the hand-rolled check rejects is parsed
with `csel_parse` and asked through it. page_view answers with `cch_element_matches`,
the same matcher the cascade and `querySelector` use, so attribute-scoped palettes
(`[data-color-mode=dark][data-dark-theme=dark]`, which is how github ships its themes)
apply exactly when the real root carries those attributes. Anything
else — `.theme-dark` when the class is absent, `#id`, attribute selectors the root
does not carry, pseudos other than `:root`, any descendant scope — is **skipped,
fail-safe**: a skipped
palette makes the referencing declaration drop to UA defaults (readable dark-on-
light), whereas the old whole-text scan let an *inactive* theme palette (e.g.
Wikipedia's `.skin-theme-clientpref-night` values, `#eaecf0` text) clobber the active
one and paint white-on-white. This remains a deliberate simplification of real CSS's
cascade-scoped custom properties: per-element scoping is still out; the table is
page-global, but only *applicable* rules feed it. An inline `style=` collects its own
`--name` declarations with a plain declaration-span scan (no selector, no media —
`collect_custom_decls`). `var(--name)` / `var(--name, fallback)` is resolved
(`resolve_var`) when a declaration's value is interpreted: a hit substitutes the
custom property's (recursively resolved) value; a miss uses the fallback if given,
else the **whole declaration fails** (matches real CSS: an unresolvable `var()`
with no fallback makes the property invalid, not some improvised value). Lookups
recurse at most `CSS_VAR_MAX_DEPTH` (32) deep, so a self-reference
(`--a: var(--a)`) fails the declaration instead of recursing/expanding unboundedly
(anti-DoS — the bound is per-lookup, not per-document, so a hostile stylesheet
cannot use it to burn CPU; exponential fan-out such as `--a: var(--b) var(--b)` is
bounded by the 1024-byte output, since every leaf appends at least one byte). 4 was
too shallow for a token system: Primer's `--button-danger-fgColor-rest` →
`--fgColor-danger` → `--display-red-5` → literal is already 3 hops, and a component
token over it is the 4th. A custom-property declaration whose own value holds an
unresolvable `var()` is not recorded as a drop: it is not a property, and whether it
resolves is decided where it is used. An inline `style=` sees BOTH its own custom properties
and the stylesheet's (its own win on a name collision, being closer to the use
site). `var()` never phones home: whatever text it substitutes still flows through
the same property interpreter, so e.g. `background: var(--evil)` where
`--evil: url(...) #112233` still extracts the colour (`0x112233`) while the URL is dropped — same as a literal `background: url(...) #112233`.

**`calc()` (CSS layout expansion).** A length value (anything that flows through
`interp_len`: `margin`/`padding`/`width`/`max-width`/`top`/`right`/`bottom`/`left`/
`inset`/`text-indent`, and transitively `flex-basis`/border-width/outline-width/
text-shadow and box-shadow offsets) accepts `calc(...)`: a small recursive-descent
evaluator (`calc_eval`) over `+`, `-`, `*`, `/` and parens, with the same units
`interp_len` already understands (`px`, `em`/`rem` ×16, bare `0`, and — since
2026-07-19 — the viewport units `vw`/`vh`/`vmin`/`vmax`, resolved against the
normalized viewport; see *Viewport units*) — no `%` (this engine has no
containing block to resolve it against, so `calc()` cannot reach further than a
plain length already could). `calc(100vh - 80px)`, the classic sticky-footer /
full-height-hero idiom, therefore resolves.
Dimensionally checked like real `calc()`: `+`/`-` require both sides to be the
same "shape" (both lengths, or both bare numbers — `calc(10px + 5)` is invalid);
`*` requires at least one bare-number side (`calc(10px * 5px)` is invalid); `/`
requires a bare-number, non-zero divisor. A bare-number *result* (`calc(2 * 3)`,
no length anywhere) is not a valid length and fails, like any other unsupported
value. Bounded: the whole expression already lives inside one `CSS_TOK_MAX`
(64-byte) token, and `CSS_CALC_MAX_DEPTH` (8) caps parenthesis nesting.

**Viewport units (2026-07-19).** `vw`/`vh`/`vmin`/`vmax` resolve at parse time
against the **normalized viewport** `CSS_MEDIA_DEFAULT_WIDTH` ×
`CSS_MEDIA_DEFAULT_HEIGHT` (1920×1080) — the same fixed desktop the `@media`
width queries and `fp_bucket_screen`'s top bucket already assume, so a hostile
stylesheet learns nothing about the real window (anti-fingerprinting: the
cascade runs on hostile content and must never see real geometry). Conversion:
`1vw` → 19.2 px, `1vh` → 10.8 px, `1vmin` → 10.8 px, `1vmax` → 19.2 px, rounded
per `round_clamp`. Given-When-Then: **Dado** `min-height:100vh` **cuando** se
resuelve la cascada **entonces** `min_height` = 1080 px, sin consultar la
ventana real. Accepted everywhere `interp_len` flows (box lengths, insets,
gaps, borders, shadows, `flex-basis`) and inside `calc()`/`min()`/`max()`/
`clamp()`. Trade-off (documented, accepted): a `100vw` box paints 1920 px wide
even in a narrower window and is clipped, exactly like the `@media` width
normalization can mismatch the real window — navigability + zero leak beat
pixel-perfect geometry. `font-size` in viewport units (responsive typography,
e.g. `font-size:4vw`) converts through the same normalized pixels into the
percent-of-base channel.

**Enmienda 2026-10-15 (decisión del dueño): el eje de ANCHO va contra el ancho de
render.** Desde la tanda 12 `@media (min/max-width)` ya se evalúa contra el ancho
REAL de render, así que una hoja ya podía conocerlo por CSS: resolver `vw` contra
1920 no ocultaba nada y sí rompía la geometría (ipinfo.io: un slider
`width:calc(100vw * 4)` medía 7680 px en una página pintada a 1000; todo "full-bleed"
`margin-left:calc(50% - 50vw)` desbordaba). Ahora `vw`/`vi` (y sus variantes
`s`/`l`/`d`) valen el ancho de render / 100, y `vmin`/`vmax` toman el menor/mayor
de ese ancho y la altura normalizada. **`vh`/`vb` siguen contra 1080**, igual que el
`@media` de altura. Mecanismo: `len_rebase` reescribe el TEXTO de la hoja una vez
antes de parsear (el mismo choke point que el rebase de `rem`), así que shorthands,
`calc()` y valores de custom properties lo reciben sin hilar un contexto por los
emisores; solo toca VALORES de declaración (nunca preludios de at-rule, selectores
como `.w-100vw`, strings ni `url()`). La hoja recuerda las escalas usadas
(`rw_rem_px`/`rw_vw_px`/`rw_vh_px`) y el `style=""` inline del elemento recibe la
misma reescritura — antes ni siquiera recibía el rebase de `rem`. Con el ancho por
defecto (1920, p. ej. `css_parse` sin contexto) no se reescribe nada: byte-idéntico.
Dado `css_media.width_px = 1000` cuando se parsea `.a{width:100vw;height:10vh}`
entonces `width` = 1000 y `height` = 108 (`test_vw_resolves_against_render_width`).

**Gradient text, conic-gradient, drop-shadow (2026-07-19).** Three
presentation features closing the highest-visual-impact gaps against modern
browsers. All fail closed, none can fetch (no URL anywhere in the accepted
grammars), all gated by `caps.css` downstream like every author color.

1. *Gradient text* — `background-clip: text` (and the ubiquitous
   `-webkit-background-clip: text` alias) plus `-webkit-text-fill-color`
   (new `css_style.text_fill_color`, packed color / `CC_COLOR_TRANSPARENT` /
   -1 unset). **Dado** un elemento con `background: linear-gradient(...)`,
   `-webkit-background-clip: text` y `-webkit-text-fill-color: transparent`
   (el patrón Tailwind/landing) **cuando** se resuelve y pinta **entonces**
   sus runs de texto llevan el gradiente del elemento (`grad_text_*`,
   resuelto del ancestro más cercano con `bg_clip == CSS_BGC_TEXT`, mismo
   patrón "nearest ancestor" que `color`) y el painter rellena los glifos
   con un patrón lineal Cairo que abarca la fila (continuo entre fragmentos
   de la misma fila; multilinea reinicia por fila — aproximación v1
   documentada), y la caja NO pinta ese fondo como banda (el fondo vive solo
   dentro del texto). **Dado** `-webkit-text-fill-color: transparent` SIN
   fuente de recorte (sin `bg_clip:text` con gradiente/color en la cadena)
   **cuando** se pinta **entonces** el color de texto normal se mantiene
   (fail-visible: nunca texto invisible por una feature a medias). Un
   `-webkit-text-fill-color` con color real (no transparent) simplemente
   sobreescribe `color` para los glifos, como en los navegadores.
   `background-clip` con `border-box`/`padding-box`/`content-box` se sigue
   aceptando y se ignora aguas abajo (sin efecto de pintado v1).

2. *`conic-gradient()`* — `background`/`background-image` aceptan
   `conic-gradient([from <int>deg]? [at <pos>]?, <stop>{2,})`. El ángulo
   `from` reutiliza `bg_grad_angle`; `at <pos>` se acepta y se ignora
   (siempre centro, v1). `bg_grad_radial` pasa a ser un *kind*:
   0 = linear, 1 = radial, 2 = conic (mismo campo, mismo cableado IPC).
   Stops: mismos colores/cap que linear (`CSS_GRAD_STOPS_MAX` 4, primeros 4,
   anti-DoS); posiciones en `%` o `deg` se normalizan a fracción de vuelta
   (0-1000); un stop con DOS posiciones (`red 0 25%`) emite el color
   duplicado en ambas posiciones si cabe en el cap — así los pie charts de
   dos colores (`conic-gradient(red 0 25%, #eee 25%)`) tienen borde duro.
   La duplicación de dos-posiciones aplica también a `linear-gradient`
   (rayas duras), mismo parser. **Dado** `background: conic-gradient(red,
   yellow, lime, red)` **cuando** se pinta **entonces** el painter dibuja un
   abanico de sectores (128 slices interpolando los stops por fracción
   angular, pivotado en el centro de la caja, arrancando en `from`,
   recortado por `border-radius`) — Cairo no tiene patrón cónico nativo;
   el abanico es la aproximación documentada. `repeating-*` sigue fuera
   (fail closed a unset).

3. *`filter: drop-shadow(<dx> <dy> [<blur>] [<color>])`* — se une a la
   lista de funciones de `expand_filter` (el tokenizador `next_ws_token` ya
   es paren-aware, el token llega entero). Longitudes en px
   (clamp `CSS_LEN_MAX`; blur clamp 256 como `blur()`); color por
   `parse_color` (defecto: negro; `currentColor` → negro v1). Campos
   `filter_drop_dx/dy/blur/color` (color -1 = sin drop-shadow). **Dado** un
   PNG con transparencia dentro de una caja con `filter: drop-shadow(4px
   4px 8px #000)` **cuando** se compone el grupo del stacking context
   **entonces** el painter pinta primero la silueta alfa del grupo teñida
   del color y desenfocada (reusa `bui_box_blur_surface`), desplazada
   (dx,dy), y encima el grupo intacto — sombra que sigue la forma real del
   contenido, no el rect de la caja (a diferencia de `box-shadow`).
   Malformado (longitudes no parseables) descarta solo esa función de la
   lista, como el resto de funciones de filtro.

**`calc()` composes with `var()`:** `var()` substitution happens first (on the raw
declaration text), so `calc(var(--gap) * 2)` resolves the custom property's text
into the expression before it is evaluated.

A `calc(...)` value commonly contains **internal spaces** (`calc(10px + 5px)`).
Every multi-value shorthand that could otherwise hand a naively-space-split
fragment to a calc-aware interpreter (`margin`/`padding`/`inset`, `flex`,
`border-width`/`border-style`/`border-color`, `border`/`border-<side>`/`outline`,
`text-shadow`, `box-shadow`) tokenizes via **one shared paren-aware splitter**
(`next_ws_token`, which tracks paren depth so it never splits inside a `(...)`
call) instead of each having its own ad-hoc whitespace loop — this was a real bug
caught by `/visual-review` (a `flex: 0 0 calc(100px + 120px)` silently dropped to
the shorthand's fallback share because the old per-shorthand tokenizers split the
value at the space after `100px`) and is now covered by
`test_calc_inside_shorthands`.

**Math functions `min()` / `max()` / `clamp()` (2026-07-10).** Anywhere a length
accepts `calc()` it also accepts `min(a, b, ...)`, `max(a, b, ...)` and
`clamp(lo, mid, hi)` — both as the **whole value** (`width: min(600px, 40em)`)
and **nested inside** `calc()`/each other (`calc(min(10px, 2em) * 2)`,
`clamp(1em, calc(2px + 3px), 10px)`). Each argument is a full calc expression
over the same units (`px`, `em`/`rem` ×16, bare `0`; no `%`/viewport units —
same containing-block limitation as `calc()`). Dimensional rules: every argument
of one call must have the same shape (all lengths or all bare numbers — mixing
fails the declaration); `clamp()` takes exactly three arguments and resolves to
`max(lo, min(mid, hi))` per CSS; `min()`/`max()` take 1..`CSS_MATHFN_MAX_ARGS`
(8) arguments (more fail closed). Bounded like `calc()`: the value lives inside
one `CSS_TOK_MAX` token and shares `CSS_CALC_MAX_DEPTH` for nesting — a hostile
sheet cannot recurse or expand unboundedly.

**Logical properties (2026-07-10, physical v1 mapping).** The inline/block
logical properties map to their **physical** equivalents assuming
`horizontal-tb` + LTR (the engine does not support `writing-mode`, and the
cascade interprets values before it knows the element's resolved `direction` —
a `direction: rtl` page keeps the LTR mapping; documented simplification, fail
closed nowhere): `*-inline-start` → `*-left`, `*-inline-end` → `*-right`,
`*-block-start` → `*-top`, `*-block-end` → `*-bottom`; the two-value shorthands
`margin-inline: A B` / `padding-block: A B` / `inset-inline: A B` set
start/end (one value sets both). `inline-size`/`min-inline-size`/
`max-inline-size` → `width`/`min-width`/`max-width`; `block-size`/
`min-block-size`/`max-block-size` → `height`/`min-height`/`max-height`. All
reuse the physical properties' interpreters, so `auto`, negatives (margins
only), `calc()` and the math functions behave identically; the caps.css gates
downstream are those of the mapped physical property.

**`@media` (Hito 23b).** A `@media <query> { ... }` block is **parsed**, not dropped: its
inner rules are kept **only if the query matches** the render-time `css_media` context
(`css_parse_media`), evaluated at parse time. Supported query features:

- media **types** `screen` / `print` / `all` (and a leading `only`, which is ignored);
- `(prefers-color-scheme: dark|light)` — matches `media.prefers_dark` (auto dark mode);
- `(min-width: Npx)` / `(max-width: Npx)` — compared against `media.width_px` (a fixed,
  normalized desktop width, so it leaks no real viewport size — anti-fingerprinting).

A query list is comma-separated (**OR**); within a query, parts are joined by `and`
(**AND**). **Fail closed:** `not`, unknown media types, and unknown features make that
query (segment) **not match** — Freedom never applies a rule it cannot correctly gate.
Nested `@media` and any other `@`-rule inside a matched block are skipped. The parser still skips
`@import` (it never opens the network); the worker follows imports BEFORE parsing, through the same
gated fetch as a `<link>`, and wraps each imported sheet in its condition — `spec/css_import.md`.


### El VALOR también se descarta — inventario medido por el motor (2026-08-15)

La sección anterior mide qué **nombres** de propiedad faltan. La mitad cara de las
brechas históricas es la otra: un **valor** que la gramática rechaza en una propiedad
que sí está implementada. Eso tira la declaración entera y no aparece en ningún
inventario por nombre.

Por eso el inventario dejó de ser un `grep` y pasó a ser una **medición del motor**:
`spec/css_drops.md` (`--dump-css-drops`), que reporta cada declaración descartada
agrupada por `(propiedad, causa)`, distinguiendo `unknown-prop` de `bad-value`.

Medido sobre el corpus, antes → después de esta tanda:

| Página | descartes antes | después |
| :-- | --: | --: |
| wikipedia | 383 | 265 |
| slashdot | 236 | 52 |
| ddg-results | 155 | 92 |
| jkanime | 527 | 328 |

Lo que se cerró, cada uno con su regla citable:

- **Palabras clave CSS-wide** (`initial`/`inherit`/`unset`/`revert`/`revert-layer`,
  CSS Cascade 5 §7.3). Válidas en TODA propiedad, y ninguna nombra un valor de la
  gramática propia, así que todo intérprete las rechazaba. Se reconocen en los **dos
  puntos de paso compartidos** — la cola del despacho genérico y `emit_len` para la
  familia `<length-percentage>` — nunca en una tabla por propiedad que se
  desactualizaría. La declaración **reclama su slot de cascada y no escribe**: dejar
  el campo en su valor sin-poner es lo que le da su significado (la fusión con el
  ancestro rellena una propiedad heredada; una no heredada se queda en su inicial).
  **Corrección 2026-10-15:** reclamar no basta cuando un PERDEDOR ganó el slot
  antes y ya escribió el campo (la cascada aplica en orden de documento): el
  `column` de `.flex.on-phone--column` sobrevivía al `flex-direction:unset` de su
  `@media`, y la barra lateral de Hugo Stack se apilaba sobre los posts. Si una
  palabra CSS-wide gana un slot que ya tenía ganador, `apply_decl` lo marca
  (`CSS_WIDE_RESET`) y `resolve_core` re-ejecuta la pasada UNA vez desde el estilo
  inicial con esos slots pre-reclamados a la precedencia de la palabra: el perdedor
  ya no escribe y la palabra (misma precedencia, `ord >=`) vuelve a ganar sin
  escribir. Sin marca, una sola pasada (sin costo). Límite conocido: dos
  declaraciones del mismo slot en la MISMA regla comparten `ord`.
- **Nombres de línea en una lista de pistas** (`[callout] 1fr [sidebar] 250px`,
  CSS Grid 1 §7.2): un `[...]` (que puede contener espacios) es un conjunto de
  nombres ENTRE pistas, nunca una pista. Se contaba como pista y duplicaba las
  columnas de toda plantilla con nombres (animate.style: 4 columnas en vez de 2, la
  barra de 250 px en el medio de la página). `[` sin cerrar ⇒ valor inválido.
  Descartarla le regalaba el slot a una regla de MENOR especificidad, así que
  `a{color:#333} a.x{color:inherit}` pintaba `#333`.
- **`transparent` y `currentColor` son VALORES, no fallos.** Los centinelas son
  negativos (`CC_COLOR_TRANSPARENT` −3, `CC_COLOR_CURRENT` −2) y solo −1 significa "no
  es un color", pero cada test de aceptación estaba escrito `>= 0`. Un predicado
  compartido, `color_ok`. 65 declaraciones del corpus, en todas sus páginas.
- **`width:auto` / `height:auto` / `max-*:none`.** El auto-dimensionado por contenido
  ES el comportamiento sin declarar de este motor, así que `auto` reclama el slot y no
  escribe (modo `AUTO_RESET` de `emit_len`). Reclamarlo importa: `.a{width:200px}
  .a.b{width:auto}` debe salir dimensionado por contenido, y descartar la segunda
  dejaba los 200px. 90 declaraciones del corpus.
- **`calc()` con porcentaje.** Un resultado de `calc()` es la combinación afín
  `a·1px + b·1em + c·1%`, y CSS Values 4 §10 deja mezclar las tres. `calc_val` gana la
  componente `pct`, propagada por la aritmética igual que la derivada `em` y por el
  mismo motivo (su base es el bloque contenedor, que la cascada element-free no
  conoce). `min()`/`max()`/`clamp()` **fallan cerrado** ante un porcentaje: son
  lineales a trozos y la comparación no significa nada sin la base — `min(50%,600px)`
  habría comparado una mitad px de 0 contra 600 y colapsado el elemento a ancho cero.
- **El rechazo de negativos es sobre el valor USADO, no sobre cada mitad**
  (`lp_can_be_nonneg`). `calc(100% - 6px)` tiene mitad px negativa y porcentaje
  positivo; CSS Values 4 §10.1 dice que un resultado fuera de rango se **acota** al
  usarlo, no que sea inválido al parsearlo.
- **Números fraccionarios en `rgb()`/`hsl()`** (CSS Color 4). Un canal es
  `<number>`/`<percentage>`, nunca "solo dígitos": `hsl(0,0%,15.83%)` —la forma que
  emite cualquier preprocesador— perdía la paleta entera. Un solo escáner decimal
  (`cc_scan_number`, gramática de CSS Syntax §4.3.12, `.5` incluido) para todos los
  componentes, y la saturación/luminosidad pasan a **centésimas de por ciento** porque
  redondear a entero corría el canal un paso.
- **`background-position` negativo.** Es la forma normal de un sprite sheet
  (`-304px -82px`), y una posición es un DESPLAZAMIENTO, no un tamaño: la regla de
  no-negatividad nunca le aplicó.
- **`content: ""`.** La cadena vacía es válida y es como un autor hace existir un
  pseudo-elemento para que sus propias propiedades de caja tengan a qué aplicarse.
- **`transform: none`** es el valor inicial y, en una página, un RESET: emite la
  identidad para reclamar sus slots en vez de cederlos.
- **Alias de vendor que son la propiedad estándar:** las grafías viejas de esquina de
  Gecko/Presto (`-moz-border-radius-topright`) ponen la esquina AL FINAL, así que
  quitar el prefijo y volver a preguntar no las encuentra; son un renombre, no una
  regla inventada. Las grafías de `display` (`-webkit-flex`, `-ms-flexbox`) nombran el
   mismo contexto de formato. `-webkit-box`/`-moz-box` es el contenedor del borrador de
   2009: otra spec en los ítems, pero el mismo bloque-contenedor en una sola dirección,
   así que mapea a `flex` (es la mitad contenedora del idioma `-webkit-line-clamp`;
   `-webkit-box-orient: vertical` aporta la columna como alias de `flex-direction`).
- **`vertical-align: text-top`/`text-bottom`** caen en el mismo borde que `top`/`bottom`
  (una caja de línea por línea, sin borde de contenido del padre aparte). Descartarlas
  dejaba el elemento en la LÍNEA BASE, un sitio distinto.
- **`list-style-type` desconocido → `decimal`** (CSS Counter Styles 3 §7.1): un estilo
  de contador que no se puede usar **cae a decimal**, no invalida la declaración.

**Y un bug del motor que solo el instrumento podía encontrar:** `width: 70%` y
`margin-left: 20px` aparecían como `bad-value` en slashdot. No lo eran — la regla se
había quedado **sin espacio** en el arreglo de declaraciones de la hoja. `add_rule`
duplicaba el arreglo una sola vez por regla, así que el espacio libre bajaba hasta 1 y
las reglas que caían ahí perdían casi todas sus declaraciones, en silencio. Ahora se
garantiza `CSS_DECL_SLOTS_MIN` de holgura y la regla se re-parsea creciendo hasta que
el resultado es **demostrablemente completo** (termina con holgura de sobra).

## Types

```c
typedef enum css_status { CSS_OK = 0, CSS_ERR_NULL_ARG, CSS_ERR_OOM } css_status;

typedef enum css_align {        /* text-align */
    CSS_ALIGN_UNSET = 0, CSS_ALIGN_LEFT, CSS_ALIGN_CENTER,
    CSS_ALIGN_RIGHT, CSS_ALIGN_JUSTIFY
} css_align;

typedef enum css_display {
    CSS_DISP_UNSET = 0, CSS_DISP_NONE, CSS_DISP_BLOCK, CSS_DISP_INLINE,
    CSS_DISP_INLINE_BLOCK, CSS_DISP_FLEX, CSS_DISP_GRID, CSS_DISP_OTHER
} css_display;

typedef enum css_justify {      /* justify-content (flex/grid main axis) */
    CSS_JUSTIFY_UNSET = 0, CSS_JUSTIFY_START, CSS_JUSTIFY_END, CSS_JUSTIFY_CENTER,
    CSS_JUSTIFY_SPACE_BETWEEN, CSS_JUSTIFY_SPACE_AROUND, CSS_JUSTIFY_SPACE_EVENLY
} css_justify;

/* A resolved presentation. Each field uses a sentinel for "unset" so the caller
 * can layer inheritance (take the first ancestor that sets each inheriting one).
 * The flex/grid container fields (gap/justify/grid_cols) are NOT inherited. */
typedef struct css_style {
    int          color;       /* 0xRRGGBB or -1 (unset) */
    int          background;  /* 0xRRGGBB or -1 (unset) */
    css_align    text_align;  /* CSS_ALIGN_UNSET if absent */
    int          font_scale;  /* percent (e.g. 150), or 0 (unset) */
    int          line_scale;  /* line-height percent of the natural line box, or 0 (unset) */
    int          text_decoration; /* OR of CSS_DECO_*; 0 = none; -1 = unset */
    int          text_decoration_color;  /* 0xRRGGBB or -1 (unset) */
    int          text_decoration_style;  /* css_text_decoration_style, 0 unset */
    int          bold;        /* 1, 0, or -1 (unset) */
    int          italic;      /* 1, 0, or -1 (unset) */
    css_display  display;     /* CSS_DISP_UNSET if absent */
    int          gap;         /* px between flex/grid items, or -1 (unset) */
    css_justify  justify;     /* justify-content; CSS_JUSTIFY_UNSET if absent */
    int          grid_cols;   /* grid-template-columns track count, or 0 (unset) */
    /* Author box model (not inherited; px). margins: CSS_LEN_UNSET / CSS_LEN_AUTO
     * (auto) / signed px. padding: CSS_LEN_UNSET / px >= 0. width/max_width:
     * CSS_LEN_UNSET / px > 0. */
    int          margin_top, margin_right, margin_bottom, margin_left;
    int          pad_top, pad_right, pad_bottom, pad_left;
    int          width, max_width, min_width;
    int          height, min_height, max_height;
    /* Text-presentation extensions (Hito 23b-6; inherit in CSS, gated by caps.css). */
    int          font_family;     /* css_font_family, 0 unset */
    int          text_transform;  /* css_text_transform, 0 unset */
    int          letter_spacing;  /* signed px, 0 = normal, CSS_LEN_UNSET unset */
    int          word_spacing;    /* signed px, 0 = normal, CSS_LEN_UNSET unset */
    int          shadow_dx, shadow_dy; /* text-shadow offsets px (0 if no shadow) */
    int          shadow_color;    /* 0xRRGGBB, or -1 (none/unset) */
    int          opacity;         /* percent 0..100, or -1 unset */
    int          valign;          /* css_valign, 0 unset */
    int          text_indent;     /* signed px, CSS_LEN_UNSET unset */
    int          white_space;     /* css_white_space, 0 unset */
    int          tab_size;        /* number of spaces, 0 unset */
    int          list_style;      /* css_list_style, 0 unset */
    int          direction;       /* css_direction, 0 unset */
    /* Layout / box decoration (Hito 23b-7; not inherited, value-resolution only —
     * not yet threaded through IPC nor painted; honouring staged for later milestones). */
    css_position    position;     /* CSS_POS_UNSET if absent */
    int          inset_top, inset_right, inset_bottom, inset_left; /* CSS_LEN_UNSET/AUTO/signed px */
    int          z_index;         /* signed, [-CSS_LEN_MAX, CSS_LEN_MAX], or CSS_LEN_UNSET */
    css_box_sizing  box_sizing;   /* CSS_BOXS_UNSET if absent */
    int          border_top_width, border_right_width, border_bottom_width, border_left_width; /* px>=0 / CSS_LEN_UNSET */
    css_border_style border_top_style, border_right_style, border_bottom_style, border_left_style;
    int          border_top_color, border_right_color, border_bottom_color, border_left_color; /* 0xRRGGBB / -1 */
    int          border_radius;   /* px>=0, or CSS_LEN_UNSET */
    int          shadow2_dx, shadow2_dy, shadow2_blur, shadow2_spread; /* box-shadow px (signed) */
    int          box_shadow_color;/* 0xRRGGBB, or -1 (none/unset) */
    int          box_shadow_inset;/* 1 inset, 0 outset, -1 unset */
    int          outline_width;   /* px>=0, or CSS_LEN_UNSET */
    css_border_style outline_style;
    int          outline_color;   /* 0xRRGGBB, or -1 */
    int          outline_offset;  /* signed px, CSS_LEN_UNSET (unset) */
    int          flex_grow, flex_shrink; /* stored x100 (0.5 -> 50), [0,CSS_FLEX_FACTOR_MAX], or -1 */
    int          flex_basis;      /* px>=0 / CSS_LEN_AUTO / CSS_LEN_UNSET */
    int          order;           /* signed, [-CSS_LEN_MAX, CSS_LEN_MAX], or CSS_LEN_UNSET */
    css_align_kw    align_items, align_self, align_content, justify_items;
    css_flex_direction flex_direction; /* CSS_FD_UNSET if absent */
    css_flex_wrap   flex_wrap;    /* CSS_FW_UNSET if absent */
    int          grid_rows;       /* grid-template-rows track count, or 0 (unset) */
    int          row_gap;         /* px, [0, CSS_GAP_MAX], or -1 (unset) */
    css_grid_flow   grid_auto_flow; /* CSS_GF_UNSET if absent */
    int          grid_col_span, grid_row_span; /* span N, [1, CSS_GRID_SPAN_MAX], or 0 (unset) */
    css_float    float_side;      /* CSS_FLOAT_UNSET if absent */
    css_clear    clear;           /* CSS_CLEAR_UNSET if absent */
    css_visibility  visibility;   /* CSS_VIS_UNSET if absent */
    css_overflow    overflow_x, overflow_y; /* CSS_OF_UNSET if absent */
    css_cursor      cursor;       /* CSS_CUR_UNSET if absent */
    css_text_overflow text_overflow; /* CSS_TO_UNSET if absent */
    css_word_break  word_break;   /* CSS_WB_UNSET if absent; unifies word-break/overflow-wrap */
    css_border_collapse border_collapse; /* CSS_BCOL_UNSET if absent */
    int             border_spacing;  /* px, CSS_LEN_UNSET if absent */
    css_empty_cells empty_cells;     /* CSS_EC_UNSET if absent */
    css_caption_side caption_side;   /* CSS_CS_UNSET if absent */
    css_table_layout table_layout;   /* CSS_TL_UNSET if absent */
    css_font_variant font_variant;   /* CSS_FV_UNSET if absent */
    css_hyphens      hyphens;        /* CSS_HY_UNSET if absent */
    css_user_select  user_select;    /* CSS_US_UNSET if absent */
    int              caret_color;    /* 0xRRGGBB or -1 if absent */
    css_appearance   appearance;     /* CSS_AP_UNSET if absent */
    css_pointer_events    pointer_events;     /* CSS_PE_UNSET if absent */
    css_bg_repeat         bg_repeat;          /* CSS_BGR_UNSET if absent */
    css_bg_size           bg_size;            /* CSS_BGS_UNSET if absent */
    char                  bg_image_url[CSS_URL_MAX]; /* raw url() text, "" if none (2026-07-16) */
    css_bg_clip           bg_clip;            /* CSS_BGC_UNSET if absent */
    css_bg_origin         bg_origin;          /* CSS_BGO_UNSET if absent */
    css_bg_attachment     bg_attachment;      /* CSS_BGA_UNSET if absent */
    css_isolation         isolation;          /* CSS_ISO_UNSET if absent */
    int                   contain;            /* bitmask CSS_CONTAIN_*; 0 = unset/none */
    css_content_visibility content_visibility; /* CSS_CV_UNSET if absent */
    css_image_rendering   image_rendering;    /* CSS_IR_UNSET if absent */
    css_color_scheme      color_scheme;       /* CSS_CSH_UNSET if absent */
    int                   accent_color;       /* 0xRRGGBB, CSS_LEN_AUTO, or -1 unset */
    css_print_color_adjust print_color_adjust; /* CSS_PCA_UNSET if absent */
    css_forced_color_adjust forced_color_adjust; /* CSS_FCA_UNSET if absent */
    css_mix_blend        mix_blend_mode;          /* CSS_MB_UNSET if absent */
    css_object_fit       object_fit;              /* CSS_OFI_UNSET if absent */
    css_list_pos         list_style_pos;          /* CSS_LP_UNSET if absent */
    css_font_kerning     font_kerning;            /* CSS_FK_UNSET if absent */
    css_text_rendering   text_rendering;          /* CSS_TR_UNSET if absent */
    css_font_stretch     font_stretch;            /* CSS_FS_UNSET if absent */
    css_resize           resize;                  /* CSS_RS_UNSET if absent */
    css_scroll_behavior  scroll_behavior;         /* CSS_SB_UNSET if absent */
    css_touch_action     touch_action;            /* CSS_TA_UNSET if absent */
    css_overscroll       overscroll_behavior;     /* CSS_OS_UNSET if absent */
    css_backface         backface_visibility;     /* CSS_BF_UNSET if absent */
} css_style;

typedef enum css_position {
    CSS_POS_UNSET = 0, CSS_POS_STATIC, CSS_POS_RELATIVE,
    CSS_POS_ABSOLUTE, CSS_POS_FIXED, CSS_POS_STICKY
} css_position;
typedef enum css_box_sizing { CSS_BOXS_UNSET = 0, CSS_BOXS_CONTENT, CSS_BOXS_BORDER } css_box_sizing;
typedef enum css_border_style {
    CSS_BST_UNSET = 0, CSS_BST_NONE, CSS_BST_HIDDEN, CSS_BST_SOLID, CSS_BST_DASHED,
    CSS_BST_DOTTED, CSS_BST_DOUBLE, CSS_BST_GROOVE, CSS_BST_RIDGE, CSS_BST_INSET, CSS_BST_OUTSET
} css_border_style;
typedef enum css_flex_direction {
    CSS_FD_UNSET = 0, CSS_FD_ROW, CSS_FD_ROW_REVERSE, CSS_FD_COLUMN, CSS_FD_COLUMN_REVERSE
} css_flex_direction;
typedef enum css_flex_wrap { CSS_FW_UNSET = 0, CSS_FW_NOWRAP, CSS_FW_WRAP, CSS_FW_WRAP_REVERSE } css_flex_wrap;
typedef enum css_align_kw {
    CSS_AK_UNSET = 0, CSS_AK_AUTO, CSS_AK_STRETCH, CSS_AK_START, CSS_AK_END,
    CSS_AK_CENTER, CSS_AK_BASELINE, CSS_AK_SPACE_BETWEEN, CSS_AK_SPACE_AROUND, CSS_AK_SPACE_EVENLY
} css_align_kw;
typedef enum css_grid_flow { CSS_GF_UNSET = 0, CSS_GF_ROW, CSS_GF_COLUMN } css_grid_flow;

typedef enum css_font_family {    /* font-family generic bucket */
    CSS_FF_UNSET = 0, CSS_FF_SERIF, CSS_FF_SANS, CSS_FF_MONO,
    CSS_FF_CURSIVE, CSS_FF_FANTASY
} css_font_family;
typedef enum css_text_transform {
    CSS_TT_UNSET = 0, CSS_TT_NONE, CSS_TT_UPPERCASE, CSS_TT_LOWERCASE, CSS_TT_CAPITALIZE
} css_text_transform;
typedef enum css_valign { CSS_VA_UNSET = 0, CSS_VA_BASELINE, CSS_VA_SUB, CSS_VA_SUPER } css_valign;
typedef enum css_white_space {
    CSS_WS_UNSET = 0, CSS_WS_NORMAL, CSS_WS_NOWRAP, CSS_WS_PRE, CSS_WS_PRE_WRAP, CSS_WS_PRE_LINE
} css_white_space;
typedef enum css_float {
    CSS_FLOAT_UNSET = 0, CSS_FLOAT_NONE, CSS_FLOAT_LEFT, CSS_FLOAT_RIGHT
} css_float;
typedef enum css_clear {
    CSS_CLEAR_UNSET = 0, CSS_CLEAR_NONE, CSS_CLEAR_LEFT, CSS_CLEAR_RIGHT, CSS_CLEAR_BOTH
} css_clear;
typedef enum css_visibility {
    CSS_VIS_UNSET = 0, CSS_VIS_VISIBLE, CSS_VIS_HIDDEN, CSS_VIS_COLLAPSE
} css_visibility;
typedef enum css_overflow {
    CSS_OF_UNSET = 0, CSS_OF_VISIBLE, CSS_OF_HIDDEN, CSS_OF_SCROLL, CSS_OF_AUTO
} css_overflow;
typedef enum css_cursor {
    CSS_CUR_UNSET = 0, CSS_CUR_AUTO, CSS_CUR_DEFAULT, CSS_CUR_POINTER, CSS_CUR_TEXT,
    CSS_CUR_MOVE, CSS_CUR_NOT_ALLOWED, CSS_CUR_HELP, CSS_CUR_WAIT, CSS_CUR_CROSSHAIR,
    CSS_CUR_GRAB, CSS_CUR_ZOOM_IN, CSS_CUR_NONE
} css_cursor;
typedef enum css_text_overflow { CSS_TO_UNSET = 0, CSS_TO_CLIP, CSS_TO_ELLIPSIS } css_text_overflow;
typedef enum css_word_break { CSS_WB_UNSET = 0, CSS_WB_NORMAL, CSS_WB_BREAK } css_word_break;
typedef enum css_text_decoration_style {
    CSS_TDS_UNSET = 0, CSS_TDS_SOLID, CSS_TDS_DOUBLE, CSS_TDS_DOTTED,
    CSS_TDS_DASHED, CSS_TDS_WAVY
} css_text_decoration_style;
typedef enum css_direction { CSS_DIR_UNSET = 0, CSS_DIR_LTR, CSS_DIR_RTL } css_direction;
typedef enum css_border_collapse { CSS_BCOL_UNSET = 0, CSS_BCOL_COLLAPSE, CSS_BCOL_SEPARATE } css_border_collapse;
typedef enum css_empty_cells { CSS_EC_UNSET = 0, CSS_EC_SHOW, CSS_EC_HIDE } css_empty_cells;
typedef enum css_caption_side { CSS_CS_UNSET = 0, CSS_CS_TOP, CSS_CS_BOTTOM } css_caption_side;
typedef enum css_table_layout { CSS_TL_UNSET = 0, CSS_TL_AUTO, CSS_TL_FIXED } css_table_layout;
typedef enum css_font_variant { CSS_FV_UNSET = 0, CSS_FV_NORMAL, CSS_FV_SMALL_CAPS } css_font_variant;
typedef enum css_hyphens { CSS_HY_UNSET = 0, CSS_HY_NONE, CSS_HY_MANUAL, CSS_HY_AUTO } css_hyphens;
typedef enum css_user_select { CSS_US_UNSET = 0, CSS_US_NONE, CSS_US_TEXT, CSS_US_ALL, CSS_US_AUTO } css_user_select;
typedef enum css_appearance { CSS_AP_UNSET = 0, CSS_AP_AUTO, CSS_AP_NONE } css_appearance;
typedef enum css_pointer_events { CSS_PE_UNSET = 0, CSS_PE_AUTO, CSS_PE_NONE } css_pointer_events;
typedef enum css_bg_repeat { CSS_BGR_UNSET = 0, CSS_BGR_REPEAT, CSS_BGR_NO_REPEAT, CSS_BGR_REPEAT_X, CSS_BGR_REPEAT_Y, CSS_BGR_SPACE, CSS_BGR_ROUND } css_bg_repeat;
typedef enum css_bg_size { CSS_BGS_UNSET = 0, CSS_BGS_AUTO, CSS_BGS_COVER, CSS_BGS_CONTAIN } css_bg_size;
typedef enum css_bg_clip { CSS_BGC_UNSET = 0, CSS_BGC_BORDER_BOX, CSS_BGC_PADDING_BOX, CSS_BGC_CONTENT_BOX, CSS_BGC_TEXT } css_bg_clip;
typedef enum css_bg_origin { CSS_BGO_UNSET = 0, CSS_BGO_PADDING_BOX, CSS_BGO_BORDER_BOX, CSS_BGO_CONTENT_BOX } css_bg_origin;
typedef enum css_bg_attachment { CSS_BGA_UNSET = 0, CSS_BGA_SCROLL, CSS_BGA_FIXED, CSS_BGA_LOCAL } css_bg_attachment;
typedef enum css_isolation { CSS_ISO_UNSET = 0, CSS_ISO_AUTO, CSS_ISO_ISOLATE } css_isolation;
#define CSS_CONTAIN_NONE   0
#define CSS_CONTAIN_SIZE   1
#define CSS_CONTAIN_LAYOUT 2
#define CSS_CONTAIN_STYLE  4
#define CSS_CONTAIN_PAINT  8
typedef enum css_content_visibility { CSS_CV_UNSET = 0, CSS_CV_VISIBLE, CSS_CV_AUTO, CSS_CV_HIDDEN } css_content_visibility;
typedef enum css_image_rendering { CSS_IR_UNSET = 0, CSS_IR_AUTO, CSS_IR_PIXELATED, CSS_IR_CRISP_EDGES } css_image_rendering;
typedef enum css_color_scheme { CSS_CSH_UNSET = 0, CSS_CSH_NORMAL, CSS_CSH_LIGHT, CSS_CSH_DARK } css_color_scheme;
typedef enum css_print_color_adjust { CSS_PCA_UNSET = 0, CSS_PCA_ECONOMY, CSS_PCA_EXACT } css_print_color_adjust;
typedef enum css_forced_color_adjust { CSS_FCA_UNSET = 0, CSS_FCA_AUTO, CSS_FCA_NONE } css_forced_color_adjust;
typedef enum css_mix_blend { CSS_MB_UNSET = 0, CSS_MB_NORMAL, CSS_MB_MULTIPLY, CSS_MB_SCREEN, CSS_MB_OVERLAY, CSS_MB_DARKEN, CSS_MB_LIGHTEN, CSS_MB_COLOR_DODGE, CSS_MB_COLOR_BURN, CSS_MB_DIFFERENCE, CSS_MB_EXCLUSION, CSS_MB_HUE, CSS_MB_SATURATION, CSS_MB_COLOR, CSS_MB_LUMINOSITY } css_mix_blend;
typedef enum css_object_fit { CSS_OFI_UNSET = 0, CSS_OFI_FILL, CSS_OFI_CONTAIN, CSS_OFI_COVER, CSS_OFI_NONE, CSS_OFI_SCALE_DOWN } css_object_fit;
typedef enum css_list_pos { CSS_LP_UNSET = 0, CSS_LP_OUTSIDE, CSS_LP_INSIDE } css_list_pos;
typedef enum css_font_kerning { CSS_FK_UNSET = 0, CSS_FK_AUTO, CSS_FK_NORMAL, CSS_FK_NONE } css_font_kerning;
typedef enum css_text_rendering { CSS_TR_UNSET = 0, CSS_TR_AUTO, CSS_TR_OPTIMIZE_SPEED, CSS_TR_OPTIMIZE_LEGIBILITY, CSS_TR_GEOMETRIC_PRECISION } css_text_rendering;
typedef enum css_font_stretch { CSS_FS_UNSET = 0, CSS_FS_NORMAL, CSS_FS_CONDENSED, CSS_FS_EXPANDED, CSS_FS_ULTRA_CONDENSED, CSS_FS_EXTRA_CONDENSED, CSS_FS_SEMI_CONDENSED, CSS_FS_SEMI_EXPANDED, CSS_FS_EXTRA_EXPANDED, CSS_FS_ULTRA_EXPANDED } css_font_stretch;
typedef enum css_resize { CSS_RS_UNSET = 0, CSS_RS_NONE, CSS_RS_BOTH, CSS_RS_HORIZONTAL, CSS_RS_VERTICAL } css_resize;
typedef enum css_scroll_behavior { CSS_SB_UNSET = 0, CSS_SB_AUTO, CSS_SB_SMOOTH } css_scroll_behavior;
typedef enum css_touch_action { CSS_TA_UNSET = 0, CSS_TA_AUTO, CSS_TA_NONE, CSS_TA_MANIPULATION } css_touch_action;
typedef enum css_overscroll { CSS_OS_UNSET = 0, CSS_OS_AUTO, CSS_OS_CONTAIN, CSS_OS_NONE } css_overscroll;
typedef enum css_backface { CSS_BF_UNSET = 0, CSS_BF_VISIBLE, CSS_BF_HIDDEN } css_backface;
typedef enum css_list_style {
    CSS_LS_UNSET = 0, CSS_LS_NONE, CSS_LS_DISC, CSS_LS_CIRCLE, CSS_LS_SQUARE,
    CSS_LS_DECIMAL, CSS_LS_LOWER_ALPHA, CSS_LS_UPPER_ALPHA, CSS_LS_LOWER_ROMAN, CSS_LS_UPPER_ROMAN
} css_list_style;

#define CSS_SPACING_MAX 200      /* px clamp for letter/word-spacing (anti-DoS) */
#define CSS_SHADOW_MAX  100      /* px clamp for text-shadow offsets (anti-DoS) */
#define CSS_GAP_MAX       4096   /* px cap on gap (anti-DoS) */
#define CSS_GRID_COLS_MAX 64     /* cap on grid-template-columns tracks (anti-DoS) */
#define CSS_MAX_COMPOUNDS 4      /* max compounds in one complex selector */
#define CSS_MAX_ATTR_SEL  4      /* max [attr] selectors in one compound */
#define CSS_LINE_MIN      50     /* line-height clamp floor (percent) */
#define CSS_LINE_MAX      400    /* line-height clamp ceiling (percent, anti-DoS) */
#define CSS_DECO_UNDERLINE    0x1 /* text-decoration line bits (OR-combined) */
#define CSS_DECO_LINE_THROUGH 0x2
#define CSS_DECO_OVERLINE     0x4
#define CSS_LEN_MAX       100000 /* px clamp for box-model lengths (anti-DoS) */
#define CSS_LEN_UNSET     (-2147483647 - 1) /* INT_MIN: box length not set */
#define CSS_LEN_AUTO      (-2147483647)     /* INT_MIN+1: the 'auto' keyword */
#define CSS_BORDER_W_MAX  CSS_LEN_MAX       /* px clamp for border/outline widths */
#define CSS_FLEX_FACTOR_MAX 100000          /* clamp for flex-grow/shrink (stored x100) */
#define CSS_GRID_SPAN_MAX 1000              /* clamp for grid-column/-row span N */
#define CSS_URL_MAX       1024   /* cap on a captured background-image url(), sized to also hold the resolved absolute URL (anti-DoS; longer -> dropped, fail closed) */

typedef struct css_sheet css_sheet;   /* opaque, owns the parsed rules */

/* Render-time media context for evaluating @media at parse time. width_px is a
 * fixed, normalized desktop width (no real viewport size leaks). */
typedef struct css_media {
    int prefers_dark; /* 1: user prefers a dark color scheme */
    int print;        /* 1: rendering for print (PDF); 0: screen */
    int width_px;     /* assumed viewport width for min/max-width (default 1920) */
} css_media;

#define CSS_MEDIA_DEFAULT_WIDTH 1920
```

## API

### `css_status css_parse(const char *text, size_t len, css_sheet **out)`

Parses a `<style>` text (one or many blocks concatenated) into `*out`. Malformed
input never fails: unparseable rules are skipped (`*out` holds what parsed).
`text == NULL` is treated as empty. `out == NULL` => `CSS_ERR_NULL_ARG`; an
allocation failure => `CSS_ERR_OOM`. On `CSS_OK`, `*out` must be freed with
`css_free`. An empty/whitespace text yields a valid empty sheet. Equivalent to
`css_parse_media` with a default **screen / light / 1920px** context (so plain
`@media screen`/`(min-width:…)` blocks apply, `prefers-color-scheme: dark` does not).

### `css_status css_parse_media(const char *text, size_t len, const css_media *media, css_sheet **out)`

As `css_parse`, but `@media` blocks are gated against `media` (see *Supported subset*).
`media == NULL` uses the default screen/light/1920px context. The matched rules are
folded into the sheet as if unconditional, so `css_resolve` is unchanged.

### `void css_free(css_sheet *s)`

Idempotent; NULL-safe.

### `css_style css_resolve(const css_sheet *sheet, const char *tag, const char *id, const char *const *classes, size_t nclasses, const char *inline_style, size_t inline_len)`

Computes the presentation for one element. Considers every `sheet` rule whose
selector matches `(tag, id, classes)`, applied in cascade order (lower specificity
first, ties broken by document order), then the element's own `inline_style`
declarations (which win over any rule). Returns a `css_style` with the winning
value for each property (or its unset sentinel). `sheet`/`tag` may be NULL (an
empty sheet / no tag); `inline_style` may be NULL. Pure, allocates nothing,
re-entrant. Inheritance is the **caller's** job (call per ancestor, merge unset
fields).

This signature carries no ancestor context, so it matches **only single-compound**
selectors (a complex selector with a combinator never matches through it). It is
equivalent to `css_resolve_el` with a parentless element; kept for callers that do
not need combinators.

### `css_style css_resolve_el(const css_sheet *sheet, const css_element *el, const char *inline_style, size_t inline_len)`

As `css_resolve`, but `el` describes the element **and its ancestor chain** (`el`,
`el->parent`, `el->parent->parent`, …, NULL at the root), so **combinator** rules
(`div p`, `nav > a`) can be matched: the subject compound is tested against `el` and
each combinator is checked up the chain. `el == NULL` resolves only the inline
declarations. `css_element` is:

```c
typedef struct css_attr {             /* one element attribute for [attr] selectors */
    const char *name;                 /* lowercased local name */
    const char *value;                /* attribute value ("" if empty) */
} css_attr;

typedef struct css_element {
    const char *tag;                  /* lowercased local name, or NULL */
    const char *id;                   /* id attribute value, or NULL */
    const char *const *classes;       /* class tokens (not NUL-joined) */
    size_t nclasses;
    const css_attr *attrs;            /* element attributes, or NULL (for [attr] selectors) */
    size_t nattrs;
    const struct css_element *parent; /* parent element, or NULL at the root */
    /* Hito 23b-9 (all optional; zero/NULL = unknown = structural/sibling
     * selectors fail closed): */
    int nth;                          /* 1-based index among element siblings, 0 unknown */
    int nsib;                         /* total element siblings incl. self, 0 unknown */
    const struct css_element *prev;   /* previous element sibling, or NULL */
} css_element;
```

The caller supplies as much of the chain as it has (bounded is fine: a missing deep
ancestor only means a descendant selector against it fails to match — fail closed).
`attrs`/`nattrs` may be empty (`NULL`/`0`): an attribute selector against an element
with no attribute list simply does not match. The Hito 23b-9 fields are equally
optional: `nth`/`nsib` = 0 makes `:first-child`/`:nth-child(...)`-style selectors
not match, `prev` = NULL makes `+`/`~` not match — never a mis-match. Pure,
allocates nothing, re-entrant.

**Dado** un `css_element` con `nth=2, nsib=4` y `prev` apuntando a su hermano
anterior — **cuando** se resuelve una hoja con `li:nth-child(even){...}` o
`li + li{...}` — **entonces** ambas reglas aplican al elemento. **Dado** el mismo
elemento con `nth=0`/`prev=NULL` (el llamador no pudo poblarlos) — **cuando** se
resuelve — **entonces** ninguna de las dos aplica (fail closed, jamás un falso
positivo).

### `css_style css_parse_inline(const char *style, size_t len)`

Convenience: `css_resolve(NULL, NULL, NULL, NULL, 0, style, len)` — resolve only
an inline declaration list. (May be expressed as the same call; kept for the
common case.)

## Guarantees

- **Containment of effects.** The output is a small value struct; nothing the
  parser reads can cause a fetch, a write, or unbounded work.
- **Determinism.** Same input → same `css_style`. Cascade order is specificity
  then document order then inline-wins; stable.
- **Pure & reentrant.** No global state, no I/O; the only allocation is the sheet
  (freed by `css_free`).

## Out of scope (v1)

- Selectors, still dropped (fail closed): `:not()`/`:is()`/`:where()`/`:has()`,
  the of-type family, `:empty`/`:target`/`:lang()`, and every pseudo-element
  (`::before`/`::after`/legacy `:before`). Supported: descendant (` `), child
  (`>`), adjacent (`+`) and general (`~`) sibling combinators (Hito 23b-9, up to
  `CSS_MAX_COMPOUNDS` compounds); **attribute** selectors `[attr]`, `[attr=v]`,
  `~=`, `|=`, `^=`, `$=`, `*=` (with the `i`/`s` case flag, Hito 23b-4, up to
  `CSS_MAX_ATTR_SEL` per compound); the **pseudo-class subset** of Hito 23b-9
  (`:link`/`:any-link`/`:visited`/`:hover`-family/`:root`/`:first-child`/
  `:last-child`/`:only-child`/`:nth-child()`/`:nth-last-child()`/`:checked`/
  `:disabled`/`:enabled`, up to `CSS_MAX_PSEUDO_SEL` per compound).
- Inheritance/`initial`/`inherit`/`unset` keywords (caller does inheritance;
  these keywords are ignored).
- The author box model `margin`/`padding`/`width`/`max-width` **is now resolved through the
  cascade** (Hito 23b-3) and applied (gated by `caps.css`): horizontal insets, an optional
  width cap, `margin: 0 auto` centering, and a top/bottom margin override; all four (plus
  `calc()` of them) are supported. 2026-07-11: `border` **is painted** (Step C), vertical
  padding is reserved by the box engine, and `box-sizing: border-box` **is consumed**
  (`bx_content_cap`). Still out of scope: `%`/viewport units (beyond the Hito 32 per-mille
  width channel) and run-level nested box composition (see *Box model* above).
  `display:flex|grid` *parameters* (`gap`/`justify-content`/`grid-template-columns`/
  `flex-wrap`/`row-gap`/`align-items`/`align-self`) are resolved through the cascade (Hito
  23b-2) **and painted** (the CSS layout expansion batch: multi-line flex wrapping, distinct
  grid/flex-wrap row-gap, flex row cross-axis alignment). 2026-07-11: **`fr`-weighted and
  fixed-px grid tracks are honoured** (`fx_grid_columns_weighted`; first `CSS_GRID_TRACKS_MAX`
  tracks) and **`grid-column: span N` is placed** (`fx_grid_place_span`). Still out of scope:
  grid cross-axis alignment, `align-content`, `grid-row: span N` (resolved, not placed), named
  tracks / line-number placement.
- `url()` anything, `@import`/`@font-face`/other `@`-rules. `!important` **is** honored (Hito
  23b-4): the suffix is stripped and the declaration raised to a higher cascade tier (was
  previously dropped). `@media` is supported (subset above); `not`/unknown features fail
  closed. **`calc()`** (`+`/`-`/`*`/`/`, parens, dimensionally checked, composes with `var()`)
  and **`var()`**/custom properties (a page-global `--name` table) **are** supported — see
  the *`calc()`*/*Custom properties* sections above for the exact bounded, non-executing
  subset.
- `position` (relative/absolute/sticky) and other layout/box properties — deferred to
  the layout milestone (Hito 23b-2); `@media print` *rendering* into the PDF is deferred
  (print-only rules are correctly excluded from the screen view today).
- `text-decoration` (and `text-decoration-line`) **is** supported for the line keywords
  `underline`/`overline`/`line-through`/`none` (Hito 23b-5; gated by `caps.css`).
  **`text-decoration-color`** and **`text-decoration-style`** are also supported
  (resolved as separate `css_style` fields). Still out of scope: `text-decoration-thickness`
  (dropped), and text-decoration propagation semantics (our flat model resolves the nearest
  ancestor that set it, like `color`).
- **`font-family`, `text-transform`, `letter-spacing`, `word-spacing`, `text-shadow`,
  `opacity`, `vertical-align`, `text-indent`, `white-space`, `list-style-type`/`list-style`**
  **are** supported (Hito 23b-6; see *Property inventory* and the *Properties* table for the
  exact subset and fail-closed rules). Still out of scope within them: exact font matching
  (only generic buckets), `text-shadow` blur/multi-layer, `%`/viewport `letter-spacing`/
  `text-indent`, `vertical-align` lengths/`top`/`middle`/`bottom`, and `white-space`
  whitespace *preservation* (only the wrap distinction is consumed). The full "Not yet
  supported" list (borders, `position`, transforms, gradients, …) is in *Property inventory*.

---

## Multicolumna (CSS Multi-column Layout Level 1) — 2026-08-12

Brecha abierta más cara del corpus (`tests/parity/pages/multicol.html`: **35.88**).
Wikipedia declara `column-count`/`column-width` en 11 reglas y jkanime en 6; hasta
esta tanda el parser **descartaba las propiedades enteras** y el contenido caía a
una sola columna, multiplicando el alto de la página.

### Propiedades

| Propiedad | Valores aceptados | Campo |
| :-- | :-- | :-- |
| `column-count` | `<integer>` \| `auto` | `column_count` (0 = auto) |
| `column-width` | `<length>` \| `auto` | `column_width` (0 = auto) |
| `columns` | `<'column-width'> \|\| <'column-count'>` (shorthand) | ambos |
| `column-gap` | `<length-percentage>` \| `normal` | `column_gap` (−1 = normal ⇒ 1em) |
| `column-rule-width/-style/-color`, `column-rule` | como `border-*` | `column_rule_*` |
| `column-fill` | `balance` \| `auto` | `column_fill` |
| `column-span` | `none` \| `all` | `column_span` |

`column-gap` ya se parseaba, pero **como alias de `gap`** (el de flex/grid). Son la
misma propiedad en CSS Box Alignment, así que sigue escribiendo el mismo slot; lo
que cambia es que multicolumna ahora **lee** ese slot en vez de ignorarlo.

### Conteo y ancho usados (§3.4) — `fx_multicol_used`, puro

Dado el ancho disponible `W` y el gap `G`:

1. `column-width: auto` **y** `column-count: auto` ⇒ **no es** un contenedor
   multicolumna (N = 1, ancho = W). Fail-closed: sin declaración no hay cambio.
2. `column-width: auto` ⇒ `N = column-count`.
3. `column-count: auto` ⇒ `N = max(1, floor((W + G) / (column-width + G)))`.
4. Ambos declarados ⇒ `N = min(column-count, max(1, floor((W + G) / (column-width + G))))`.

En todos los casos con N ≥ 1: `col_w = (W − (N−1)·G) / N`, acotado a ≥ 1 px.

El paso 3 es lo que hace que `column-width: 30em` produzca **una** columna en un
viewport angosto y tres en uno ancho — sin esa fórmula, `column-width` sería o un
no-op o una división fija, y ambas cosas son inventadas.

### Fragmentación (`column-fill: balance`, el valor inicial)

El contenido se maqueta **una sola vez** al ancho de columna `col_w`, produciendo
las filas y cajas normales del display list. Después se reparte:

- Altura objetivo `H_col = total / N` (balance).
- Se recorren las filas en orden acumulando alto; al superar `H_col` empieza la
  columna siguiente (nunca se parte una fila: la unidad de fragmentación mínima de
  este motor es la línea, que es exactamente lo que CSS llama *class A break point*
  entre líneas).
- Cada fila y cada caja de la columna `k` se traslada `x += k·(col_w + G)` y
  `top -= inicio_de_columna_k`.

La altura final del contenedor es la de la columna más alta, no la suma — que es
justamente la reducción de alto que la sonda mide.

**Fuera de alcance declarado:** `column-span: all` (el elemento que atraviesa
todas las columnas rompe el flujo en dos fragmentos multicolumna), `break-inside:
avoid` como restricción dura del balanceo, y las reglas de solapamiento de
`column-rule` con `column-gap` menor que su ancho.

---

## Inventario de propiedades — actualización 2026-08-12

Reescrito tras la tanda 17. Lo que sigue **ausente** del despacho ya no incluye
ninguna de las brechas que `make parity` medía como abiertas.

**Incorporadas en esta tanda** (antes se descartaban enteras o parcialmente):

| Propiedad | Nota |
| :-- | :-- |
| `column-count`, `column-width`, `columns`, `column-fill`, `column-span`, `column-rule(-width/-style/-color)` | Multicolumna completa; `column-gap` ya existía y ahora se **lee**. |
| `border-top-left-radius` y las otras tres esquinas, más las ocho lógicas (`border-start-start-radius`…) | El shorthand se quedaba con **un** valor y los longhands se tiraban. 158 declaraciones en el corpus. |
| `line-clamp`, `-webkit-line-clamp` | Limita el bloque a N líneas y **recorta el alto**, no solo la pintura. |
| `flex-flow` | Se perdían dirección **y** wrap. |
| `%` en `margin-*`, `padding-*`, `min-width`, `height`/`min-height`/`max-height`, `top/right/bottom/left`, `text-indent`, `border-radius`, `translate()` | Canal `<length-percentage>` canónico, §7 de `spec/css_length.md`. |

**Siguen fuera** (ordenadas por lo que el corpus realmente usa): `mask-*`,
`grid-template-areas` y la colocación por línea/nombre (`grid-area`,
`grid-*-start/-end`, `grid-auto-rows/-columns`, `justify-self`), `counter-reset`/
`counter-increment` + `counter()` en `content`, `quotes`, `list-style-image`,
`border-image-*`, `clip-path`, `background-position-x`/`-y`, `will-change`,
`perspective`, `unicode-bidi`, `writing-mode`, `text-wrap`, `line-break`,
`font-variant-numeric`, `font-feature-settings`, `break-*`/`page-break-*`,
`orphans`/`widows`, `scrollbar-width`/`-color`, `overflow-anchor`,
`scroll-margin*`/`scroll-padding*`, `text-size-adjust`,
`text-decoration-skip-ink`, y las palabras clave de tamaño intrínseco
(`min-content`/`max-content`/`fit-content()`).

### Flotantes: lo que cambió (CSS 2.1 §9.5)

Tres reglas, las tres citables, que juntas hacen que un `<figure float:right>`
se comporte como en Firefox:

1. **`clear` es del ELEMENTO, no de cada run de su subárbol.** `page_view`
   estampa el `clear` del bloque en todos sus runs; la banda de flotantes lo
   leía por run y **partía la banda en cada uno**. Un `figure{float:right;
   clear:right}` (el idioma de toda miniatura de MediaWiki) se rompía en una
   banda de ancho completo por enlace del pie de foto. Ahora el `clear` solo
   corta la banda cuando viene de un flotante **distinto**: §9.5.2 define
   `clear` contra flotantes **anteriores**, nunca contra el propio.
2. **Un flotante solitario con `width:auto` encoge a su contenido** (§10.3.5),
   y un hijo `display:table-caption` **no** entra en esa medición (§17.4/§17.5.2:
   el caption se maqueta *al* ancho de la tabla, no lo decide). Sin la segunda
   mitad, la frase del pie de foto —mucho más ancha que la imagen de 250 px que
   describe— elegía el ancho de la miniatura.
3. **Una exclusión de flotante sobrevive al entrar en una caja anidada.** El
   chequeo era `box_depth != float_depth` (igualdad exacta), así que el párrafo
   siguiente —que abre la caja envolvente del artículo— descartaba la exclusión
   y se apilaba debajo. Un flotante acorta las líneas de todo descendiente del
   mismo contexto de formato de bloque; ahora solo se descarta al **salir**
   (`box_depth < float_depth`), y al entrar más adentro la exclusión se
   **traduce** a las coordenadas de la caja anidada.

3. **Una línea que no entra al lado del flotante se baja, no se pinta encima**
   (CSS 2.1 §9.5: *"if there is not enough horizontal room for the line box
   beside the float, it is shifted downward until either it fits or there are no
   more floats present"*). `line_limit` acotaba el ancho a `FX_FLOAT_MIN_LINE` y
   dibujaba igual, así que un flotante que ocupa todo el contexto —una `<figure>`
   de ancho completo— quedaba con el párrafo siguiente **escrito encima de su pie
   de foto**. `rc_float_fit_line` baja `cur_top` al fondo del flotante más cercano
   que estorba y vuelve a medir; acotado por el número de flotantes vivos, así
   que no puede ciclar. Regresión introducida por la regla (3) anterior y
   detectada en revisión visual, no por el score: `make parity` la premiaba
   (la página era más corta) mientras el render era peor.

---

## Prefijos de vendor: una propiedad prefijada ES la propiedad estándar (2026-08-13)

`-webkit-transform` y `transform` son la misma declaración. El motor las
descartaba **enteras**, y no es un caso raro: en el corpus de paridad hay
**~900 declaraciones** con prefijo.

| Propiedad | Usos en el corpus | Efecto |
| :-- | --: | :-- |
| `-webkit-transform` / `-moz-` / `-o-` / `-ms-` | 176 | pintura |
| `-moz-border-radius` / `-webkit-` / `-o-` | 173 | pintura |
| `-webkit-transition` / `-moz-` / `-o-` / `-ms-` | 126 | — |
| `-webkit-box-shadow` / `-moz-` | 74 | pintura |
| `-webkit-box-sizing` / `-moz-` | 26 | **geometría** |

**La regla, completa:** si el nombre empieza por `-webkit-`/`-moz-`/`-ms-`/`-o-`,
se le saca el prefijo y se vuelve a preguntar **una sola vez**. No hay tabla de
alias: el despacho de propiedades que ya existe *es* la tabla, así que una
propiedad nueva queda prefijada-compatible sola y no hay una segunda lista que se
desincronice.

**Lo que deliberadamente NO hace, y por qué eso es lo correcto:** no mapea la
sintaxis *tweener* de flexbox de IE10 (`-ms-flex-pack`, `-ms-flex-align`,
`-ms-flex-order`, …, 400+ usos en el corpus). Al sacarle el prefijo queda
`flex-pack`, que **no es ninguna propiedad**, así que la declaración se descarta.
Eso es la respuesta correcta y sale gratis: la gramática de valores de
`-ms-flex-pack` (`justify`/`distribute`) **no** es la de `justify-content`
(`space-between`/`space-around`), y mapearlas por parecido del nombre sería
inventar una regla.

**Casos límite cerrados:**

- `--x` es una custom property, **no** un prefijo de vendor: se exige una letra
  después del `-` inicial, así que `--webkit-color` no se convierte en `x`.
- Un nombre doblemente prefijado (`-webkit--moz-color`) falla cerrado en vez de
  recursionar: la profundidad la elegiría el atacante.
- Un prefijo desconocido (`-quux-color`) se descarta, no se desprefija.

**Contrato — Dado / Cuando / Entonces**

- **Dado** `-webkit-box-sizing: border-box`, **entonces** `box_sizing` es
  `CSS_BOXS_BORDER`, idéntico a la forma sin prefijo.
- **Dado** `-moz-border-radius: 8px`, **entonces** el radio es 8 px.
- **Dado** `-ms-flex-pack: justify`, **entonces** `justify` queda
  `CSS_JUSTIFY_UNSET` (descartada, fail-closed).
- **Dado** `--webkit-color: red`, **entonces** no se pinta rojo: es una custom
  property.
- **Dado** `-webkit--moz-color: red`, **entonces** se descarta.

---

## Listas de funciones de `transform`, ángulos, 3D y `box-orient` (2026-09-11)

El shorthand `transform` aceptaba UNA sola función: `translateY(-50%) scale(0)`
(jkanime 18 usos), `scale(1) translateY(0)` (11), `skewx(1deg) skewy(1deg)
translatex(0px)` (slashdot, en minúsculas por el minificador) y
`translate(-50%,-50%) scale(1.1)` (wikipedia) se descartaban enteros, y con
ellos cualquier posicionamiento de badges/dropdowns/centrados.

**Composición (Transforms 1 §3).** Las funciones componen en orden en una
matriz afín (`tr_mul`: `M = M·f`, la de la izquierda aplica última) y el
resultado se QR-descompone a los siete slots con la MISMA matemática que
`matrix()` (`tr_decompose`, compartida para que los dos caminos no puedan
divergir). Solo se emiten los slots que la lista especifica (una lista nunca
inventa un eje fantasma: `translateX` sigue single-axis); las mitades `%` de
translate viajan como siempre, las dos mitades. Más de `TR_LIST_MAX` (8)
funciones, una función desconocida, un argumento inválido o una matriz
singular acoplada rechazan la declaración ENTERA (fail-closed).

**3D se aplana.** `translate3d(x,y,z)` aporta su proyección 2D (el motor 2D
pinta z como nada, que es lo que la proyección dice) con z validado como
longitud; `translateZ` solo valida. Una lista sin efecto 2D (solo
`translateZ`) falla cerrada. `rotateX`, `perspective`, `transform-style` y
`will-change: transform` siguen fuera de alcance (se descartan).

**`<angle>` completo (Values 4 §6.1).** `deg`/`grad`/`rad`/`turn`, fraccionario
permitido, redondeado al grado entero del slot (`rotate(.5turn)` = 180,
`rotate(1rad)` = 57). Sin unidad sigue inválido.

**`transform-origin` acepta el cero sin unidad.** `0` es `0px`, y `0px` de
cualquier borde es `0%`: `transform-origin: 0 100%` mapea a `(0, 100)`.
Cualquier otro número sin unidad sigue fallando (no es una longitud).

**`box-orient` es `flex-direction`.** El borrador 2009 nombra el eje
(`horizontal`/`inline-axis` → `row`, `vertical`/`block-axis` → `column`) y se
alcanza por la regla de prefijos (`-webkit-box-orient` desnuda a
`box-orient`); es la mitad que le faltaba al idioma `-webkit-line-clamp`
(`display:-webkit-box` ya mapeaba a flex). `box-orient: row` no existe y falla.

**`transform: none` emite la identidad real.** Reclama sus slots con
`scale = 100` (1x), no 1000 (10x): antes todo `none` escalaba el elemento diez
veces, sin ningún test que lo atara.

**Contrato — Dado / Cuando / Entonces**

- **Dado** `transform:translateX(10px) scale(2)`, **entonces** `tx=10`,
  `sx=sy=200`, y `ty` queda sin declarar (no hay fantasma).
- **Dado** `transform:SKEWX(4deg) translatex(3px)`, **entonces** `skx=4`,
  `tx=3` (los nombres de función son insensibles a mayúsculas, Syntax 3 §4.2).
- **Dado** `transform:translateY(-50%) scale(0)` (singular), **entonces** pinta
  colapsado (fallback de matriz diagonal), no se descarta.
- **Dado** `transform:perspective(5px)` o `transform:scale(2) bogus(1)`,
  **entonces** la declaración entera se descarta (fail-closed).
- **Dado** más de 8 funciones, **entonces** se descarta (cota anti-DoS).

## Shorthand `animation` y listas con coma (2026-10-09)

Medido en el corpus: `animation` (shorthand) era `unknown-prop` — 18× en jkanime
(`progress-bar-stripes 1s linear infinite`), 1× en slashdot (`spin 2s infinite
linear`) más sus grafías `-webkit-`/`-moz-`/`-o-` (9+1+1) — mientras los longhands
`animation-duration`/`-name`/... ya existían. Las listas con coma de
`transition-delay`/`-duration`/`-timing-function` (`0s, 0s`; `0.125s, 0.125s`;
`ease-out, ease-out`) se descartaban enteras. Todo lo anterior es CSS válido que
Firefox acepta; en cambio **no** se toca lo que Firefox también tira (fail-closed
compartido, verificado caso por caso): `font` sin familia (`font: normal 24px/1.5`
es inválido por CSS Fonts 3 §3.2), `filter: progid:…`, `-webkit-gradient()`,
`overflow: no-display`, typos (`margin-bo..ttom`, `font-weignt`, `-border-radius`
con un guion), `padding-bottom: -50px` (padding negativo es inválido),
`margin: -5px/2 0 0`, `background-position-x/-y` (Firefox no los soporta),
`background: rgb(…/…)` sin `;` (sin punto y coma la declaración entera es el
valor — error del autor, no del parser; la forma con `;` ya parseaba por
`cc_split_args`).

- **`animation` shorthand:** se parte en el primer `,` de nivel superior (parens/
  comillas respetados) y se toma el primer item — un motor sin lista de
  animaciones representa una sola (misma simplificación que `transition` v1).
  Los tokens se parten por blanco **respetando parens** (para no romper
  `cubic-bezier(0, 1, 1, 0)`) y se clasifican: tiempo (`2s`/`500ms`: el primero es
  duration, el segundo delay), easing con nombre (`linear`, `ease`, …),
  `infinite`/número (iterations), dirección (`normal`/`reverse`/`alternate`/
  `alternate-reverse`), fill (`none`/`forwards`/`backwards`/`both`), y el primer
  ident restante es el name (misma codificación primer-char+longitud que
  `animation-name`). Lo no representable se **ignora laxamente** (precedente:
  `filter`): un timing `cubic-bezier()`/`steps()` no tumba el name/duration
  vecinos. `animation: none` reclama el slot con nombre vacío (resetea).
  Las grafías con prefijo (`-webkit-animation`…) llegan por la regla
  strip-prefix-and-ask-again sin código propio.
- **Longhands con coma:** `transition-duration`/`-delay`/`-timing-function` toman
  el primer item de nivel superior antes de interpretar (`0s, 0s` ⇒ `0s`).
  `transition-property: background-color, color` sigue descartándose: el motor
  solo interpola `none`/`all`/`opacity`/`transform` y un nombre que no puede
  correr no debe reclamar el slot (fail-closed de capacidad, no de gramática).
- **`cursor` extendido:** `ew-resize`/`ns-resize`/`nesw-resize`/`nwse-resize`/
  `col-resize`/`row-resize`/`all-scroll`/`cell`/`copy`/`alias`/`context-menu`/
  `progress`/`no-drop`/`vertical-text`/`zoom-in`/`zoom-out`/`grab`/`grabbing`
  parsean a códigos nuevos (apéndice del enum: cruzan el IPC como int). Pintado
  v1 sin cambios: solo `pointer` muestra la mano, el resto la flecha por defecto
  (simplificación documentada, como `appearance`).
- **`touch-action` extendido:** `pan-x`/`pan-y`/`pan-left`/`pan-right`/`pan-up`/
  `pan-down`/`pinch-zoom` mapean a `AUTO` (el motor no tiene física táctil;
  todo valor equivale al comportamiento por defecto — mismo precedente que los
  keywords compat de `appearance`/`pointer-events`).

**Contrato — Dado / Cuando / Entonces**

- **Dado** `animation: spin 2s infinite linear`, **entonces** name=`spin`,
  duration=2000, iters=infinito, timing=`linear`.
- **Dado** `animation: progress-bar-stripes 1s linear infinite`, **entonces** los
  mismos cuatro slots (el orden de los componentes no importa).
- **Dado** `animation: x 1s cubic-bezier(0, 1, 1, 0)`, **entonces** name+duration
  parsean y el timing se ignora (laxo, no tumba la declaración).
- **Dado** `transition-delay: 0s, 0s`, **entonces** delay=0 (primer item).
- **Dado** `cursor: ew-resize`, **entonces** parsea (pinta flecha, no mano).
- **Dado** `font: normal 24px/1.5` (sin familia), **entonces** se descarta
  (inválido en Firefox también — candado de no-regresión).
- **Nota headless:** con `animation` shorthand parseado, el PNG de una página
  animada depende del frame (como en Firefox headless); medido en jkanime, dos
  capturas difieren en ~422px de una barra de progreso con score estructural
  0.00 — ruido bajo el umbral, no regresión.

## Flexbox 2012 (tweener `-ms-*`) y 2009 (`box-pack`/`box-align`) (2026-10-09)

Medido: ~190 declaraciones `unknown-prop` en jkanime (Bootstrap autoprefijado:
`-ms-flex-order` 60×, `-ms-flex-align` 41×, `-ms-flex-pack` 39×,
`-ms-flex-line-pack` 24×, `-ms-flex-item-align` 24×, `-ms-flex-positive` 14×,
`-ms-flex-negative` 11×, `-ms-flex-preferred-size` 10×, más `-webkit-box-align`/
`-webkit-box-pack` 2×). Sin ellas cada `.row`/`.col` de Bootstrap pierde
orden/alineación/reparto y la grilla colapsa. Revierte la decisión documentada
en el comentario de strip-prefix ("tweener stays dropped"): esa cautela era
contra *adivinar* gramáticas, y esto no adivina — es la correspondencia exacta
del borrador Flexbox CR 2012 §8 (y 2009 §7 para `box-*`), la misma que aplica
Firefox al `-ms-` que todavía acepta por compatibilidad.

Alcance por la regla strip-prefix-and-ask-again (sin ramas prefijadas propias,
como `box-orient`): el nombre desnudado cae en el dispatch y reutiliza los
intérpretes modernos; solo el vocabulario `justify`/`distribute` necesita
código propio porque no existe en `justify-content`.

| Nombre desnudado | Slot moderno | Valores (tweener → slot) |
| :-- | :-- | :-- |
| `flex-order` | `order` | entero con signo (`interp_int`) |
| `flex-positive` / `flex-negative` | `flex-grow` / `flex-shrink` | número ×100 (`interp_flex_factor`) |
| `flex-preferred-size` | `flex-basis` | `auto`/`content`/longitud (`interp_flex_basis`) |
| `flex-align` / `box-align` | `align-items` | `start`/`end`/`center`/`baseline`/`stretch` (ya en `interp_align_kw`) |
| `flex-item-align` | `align-self` | `auto` + los 5 anteriores (`interp_align_kw(v,1,0)`) |
| `flex-pack` / `box-pack` | `justify-content` | `start`/`end`/`center` + `justify`→`space-between`, `distribute`→`space-around` |
| `flex-line-pack` | `align-content` | los de `flex-pack` + `stretch` |

## Composición de valores: `background-position` con offset, `repeat(auto-fill)`, 3D inocuo (2026-10-09)

Medido: el motor `calc()` (recursivo con `%` simbólico, `min/max/clamp`, anidado)
ya funciona — las fallas de esta tanda están en la **asignación** de sus
resultados, no en la aritmética. Verificado caso por caso contra spec/Firefox
antes de tocar (varios drops son fail-closed correcto y se blinda con candado,
no se "arreglan").

- **`background-position` de 3–4 valores + `center` por identidad** (Backgrounds 3
  §3.6). `right <len> center` = borde derecho menos offset + eje vertical; con
  la fórmula del pintor (`ox = px + pct·(área−img)`) eso es pct 100% + px −len,
  **sin tocar el pintor**. Reglas: `left/right/top/bottom` reclaman su eje por
  identidad; una longitud tras un borde es SU offset **solo si la sigue otro
  componente** (con lookahead sin consumo) — al final (`right 10px`, `top 10px`)
  conserva la lectura posicional histórica (Backgrounds 4: primero horizontal
  salvo top/bottom); desde el final: pct = 100%−q, px = −p; desde el inicio:
  tal cual. `center` ocupa el eje libre al cierre; un borde explícito que
  colisiona con un `center` lo desplaza al eje libre (`center right` = x:right,
  y:center); cualquier otra colisión (`left right`, `10px left`, tercer valor
  sobrante) descarta todo. `background-position: center right` de wikipedia
  entra por la misma vía.
- **`repeat(auto-fill, <patrón de 1 track>)`** (Grid 1 §7.2.3.2): el conteo
  necesita el ancho del contenedor, que la cascada no conoce — viaja como
  `grid_cols = −min_px` (negativo = marcador + mínimo; sin crecer structs ni
  campos IPC) y `layout_container` (GUI, que sí conoce el ancho) cuenta
  `clamp(floor((ancho+gap)/(min+gap)), 1, 64)` vía la pura `fx_autofill_count`
  y repite el patrón (`col_w[0]`) sobre los slots; pasado `PV_GRID_TRACKS`, auto
  = parte igual (exacto para el patrón dominante `1fr`, documentado para el
  resto). Solo patrón de UN track con mínimo en px ≥ 1 (`minmax(14rem,1fr)` →
  −224); multi-track, mínimo `fr`/`auto`/`%`/`min-content` o `0` fallan cerrado
  como hoy. `auto-fit` ≡ `auto-fill` v1 (solo difieren con tracks vacíos).
  `grid-template-rows` con `auto-fill` sigue inválido (es inválido en CSS).
  `grid-template-areas` + `auto-fill`: ganan las áreas (grilla explícita).
- **3D inocuo = identidad + stacking context.** `translateZ(<longitud válida>)`
  (el cero sin unidad vale: es longitud) y `rotateX(0deg)`/`rotateY(0deg)` son
  proyección identidad en un motor 2D (el propio comentario del expander ya lo
  dice de `translateZ`), y en Firefox SÍ crean stacking context — así que emiten
  `tx = 0` (ambas mitades, como todo emisor) en vez de descartarse: el hack GPU
  ubicuo `translateZ(0)` (jkanime, slashdot) deja de perder su contexto.
  `rotateX(90deg)` (no-cero), `rotateX(0)` sin unidad (un `<angle>` exige unidad,
  igual que `rotate(0)` hoy), `perspective()`, `rotate3d`, `scaleZ` y sintaxis
  rota siguen descartando TODO (fail-closed: un medio-aplicado sería peor).
- **NO se toca (fail-closed correcto, con candado):** `calc()` que mezcla
  longitud con número (`calc((calc(10px*.7)-2)*-1)` es inválido por Values 4
  §8.1 — Firefox también lo tira); `%` dentro de `min/max/clamp`
  (`min(50px,70%)` elegiría ancho CERO sin base — la trampa documentada en
  `calc_mathfn`); `rgb(…/…)` sin `;` (error del autor; con `;` ya parseaba).

**Contrato — Dado / Cuando / Entonces**

- **Dado** `background-position: right 10px center`, **entonces** x = (px −10,
  pct 100 %), y = pct 50 %; **dado** `top 5px right 10px`, **entonces**
  x = (px −10, pct 100 %), y = (px 5, pct 0). Un `right 10px` final sin tercer
  componente conserva la lectura posicional (x = borde, y = 10px).
- **Dado** `background-position: center right`, **entonces** x = pct 100 %,
  y = pct 50 % (sin regresión en `center 10px` = x 50 %, y 10px).
- **Dado** `grid-template-columns: repeat(auto-fill, minmax(14rem, 1fr))`,
  **entonces** `grid_cols == −224` y `col_w[0]` = peso `1fr`.
- **Dado** contenedor de 1000px, `gap` 10 y min 224, **entonces**
  `fx_autofill_count` = 4.
- **Dado** `transform: translateZ(0)`, **entonces** `tx == 0` (contexto creado);
  **dado** `rotateX(0deg)`, **entonces** `tx == 0`; **dado** `rotateX(90deg)`,
  **entonces** `tx` sin declarar (descartado).

Fuera de alcance v1 (se siguen descartando, documentado): `-webkit-box-flex`
(factor 2009, sin medir en el corpus), `ms-box-sizing`/`webkit-box-sizing`/
`moz-box-sizing` **sin guion inicial** (no son propiedades — Firefox las tira
como `unknown` también; aceptarlas sería inventar), y `-ms-flex-direction`/
`-ms-flex-wrap` (cero ocurrencias medidas; cuando aparezcan, misma tabla).

**Contrato — Dado / Cuando / Entonces**

- **Dado** `-ms-flex-order: -1`, **entonces** `order == -1` (mismo slot que
  `order`, misma cascada).
- **Dado** `-ms-flex-pack: justify`, **entonces** `justify == SPACE_BETWEEN`;
  **dado** `distribute`, **entonces** `SPACE_AROUND`.
- **Dado** `-ms-flex-preferred-size: 0`, **entonces** `flex-basis == 0`.
- **Dado** `ms-box-sizing: border-box` (typo sin guion del autor), **entonces** se
  descarta (candado: Firefox tampoco la conoce).

## Tanda 43 (2026-10-16) — valores que se descartaban y familias por nombre

- **`font-size` con `calc()`/`min()`/`max()`/`clamp()`** (CSS Values 4 §10): un
  resultado puramente absoluto (px/rem/vw…) es un tamaño absoluto; uno puramente
  relativo a la fuente (em/%) es un múltiplo del heredado; una mezcla de ambos no es
  representable por el par (escala, absoluto) y se descarta (fail-closed). Bootstrap 5
  escribe sus titulares `calc(1.375rem + 1.5vw)`. Un único evaluador
  (`math_eval_whole`) sirve a `font-size` y a las longitudes.
- **`filter`**: una declaración es dueña de TODOS sus slots (Filter Effects 1 §5): lo
  que la lista no nombra vuelve a su valor inicial, así que `filter:none` RESETEA un
  filtro de una regla anterior; las palabras CSS-wide reclaman todos los slots; una
  función sin argumento toma su default (`grayscale()` = 1, `blur()` = 0).
- **`<angle>` cero sin unidad** en funciones de `transform` (CSS Transforms 1:
  `[ <angle> | <zero> ]`): `rotate(0)`.
- **Bordes lógicos** (CSS Logical 1 §6): `border-{block,inline}[-{start,end}][-{width,
  style,color}]` se RENOMBRAN al lado físico (horizontal-tb LTR, como los márgenes
  lógicos) y se preguntan de nuevo una vez; `border-block`/`border-inline` escriben
  los dos lados, sus longhands aceptan `inicio [fin]`.
- **`::placeholder`** (y `::-webkit-input-placeholder`/`::-moz-placeholder`): sus
  reglas nunca estilan el control; `css_resolve_pseudo(…, CSS_PSEUDO_PLACEHOLDER)` las
  resuelve. `page_view` lo baja a `pv_run.ph_color` (tema / oculto / color).
- **`css_style.font_list`**: la lista `font-family` normalizada viaja hasta el pintor
  (`spec/text_shape.md` §7).

## Tanda 45

- **`line-height` con longitud absoluta** (`px`, `pt`, `rem`, unidades de viewport)
  viaja como `CSS_LINE_ABS_BASE + décimas de px`: es esa longitud, no un múltiplo del
  `font-size` (CSS 2.1 §10.8.1), y se hereda así. Número, `%` y unidades relativas a
  la fuente siguen siendo escala. `bx_line_height_px` es el único lector. Negativo =
  inválido.
- **`color` conserva su alfa** (transparencia en bits 24–30, `cv_text_color`);
  `transparent` = negro totalmente transparente. El pintor lo pliega en la opacidad
  del fragmento (no en texto con degradado).
- **Pools de cadenas** (`url()` de fondos; `content`, familias y áreas de grilla):
  heap, crecen por duplicación desde `CSS_POOL_INIT` hasta 4096 (fondos) y 16384 (`content`: Tabler trae
  6000 iconos y, lleno el pool, toda regla posterior perdía su `font-family`) con
  `CSS_POOL_HEADROOM` libre garantizado antes de cada regla. El tope fijo de 256
  descartaba en silencio el `content` de los íconos de slashdot (~350 reglas) y
  `grid-template-areas` en github/youtube.
- **`justify-self`** y la mitad justify de `place-self` (`P_JUSTIFY_SELF`).

## Tanda 51 — `aspect-ratio` grande y borde redondeado parcial

- `aspect-ratio: 1206/684` (o `1920 / 1080`) conserva su FORMA: antes cada mitad se acotaba a
  `CSS_LEN_MAX` por separado y todo cociente > 100:1000 salía 1:1 (marco cuadrado). Ambas
  mitades comparten una escala; los espacios alrededor de `/` son válidos. Test
  `test_aspect_ratio_large_keeps_shape`.
- `aspect-ratio` dimensiona la altura de una caja `auto` desde su ancho usado (CSS Sizing 4
  §5.1; content-box salvo `box-sizing:border-box`) en `close_top_box`, donde el contenido ya
  no puede decidirla (un marco cuyo único hijo es un `<video>` absoluto). El contenido más alto
  gana (`min-height:auto`).
- Un borde con radio y SOLO algunos lados con ancho (`border-bottom:0`: pestañas, marcos que
  siguen fuera de la sección) es UN anillo entre el borde exterior redondeado y el interior
  (radio exterior menos los anchos adyacentes, CSS Backgrounds 3 §5.2), no cuatro trazos
  rectos: solo estilo `solid` y color común; el resto conserva el camino por lado.

## clip-path: inset() como recorte (tanda 54)

- **Dado** `clip-path: inset(t r b l [round ...])`, **cuando** la caja es absoluta/fija, **entonces** se recorta a ese rectangulo
  (CSS Masking 1 s3). Se representa como los cuatro BORDES del `clip` existente: cada borde es `px + per-mille x caja de borde`
  (alto para arriba/abajo, ancho para izquierda/derecha); un inset derecho/inferior `r` es el borde en `100% - r`
  (`cb_clip_inset`, puro). Las otras formas (`circle/ellipse/polygon/path/url`) siguen formando contexto de apilamiento sin
  recortar; `none` suelta ambos. Fuera de alcance: `round` (radios) y recorte de cajas en flujo.
- Caso medido: `.HeroCarouselControls:before{filter:blur(42px);clip-path:inset(135% 0 -100%)}` de GitHub pintaba su brillo
  entero (100px) sobre el video; ahora solo la franja bajo el borde.

## Tanda 80 (2026-10-29) — alias legacy, propiedades inertes, `translate`/`scale`/`rotate`, `object-position`

Cada punto es Dado-Cuando-Entonces y tiene su test en `tests/test_css_drops.c` o `tests/test_css.c`.

- **Alias legacy de grid (CSS Grid 1 §10.2).** Dado `grid-column-gap` / `grid-row-gap`, cuando se
  parsean, entonces SON `column-gap` / `row-gap` (renombre, se pregunta una vez, mismo choke point que
  el prefijo de vendor y los bordes lógicos). ~1400 declaraciones del corpus se descartaban.
- **Propiedades inertes (`P_INERT`).** Dado una propiedad válida sin efecto en un render estático y no
  interactivo (`will-change`, `scrollbar-*`, `scroll-margin/padding/snap-*`, `font-smoothing`,
  `tap-highlight-color`, `overflow-scrolling`, `text-size-adjust`, `speak`, `contain-intrinsic-*`,
  `view-transition-name`...), cuando se parsea, entonces reclama un slot sin escribir nada:
  `@supports` la acepta y el informe de descartes solo lista brechas reales. La lista (`is_inert_prop`)
  es corta a propósito: una propiedad con efecto visual NO va ahí, se implementa.
- **Palabras CSS-wide en `<time>`, `<easing>` y `<color>`.** Las sondas de `wide_claim` ahora incluyen
  `0s`, `ease` y `currentcolor`, así que `transition-duration:initial` y `border-color:inherit` reclaman
  sus slots (Cascade 5 §7.3). Medido: el `filter: initial initial ...` de Tailwind NO es esto — es un
  `var()` inválido en tiempo de cómputo y descartarlo es correcto.
- **`translate` / `scale` / `rotate` (Transforms 2).** Cada una es la función única de `transform` que
  nombra y escribe SOLO sus slots, así que componen entre sí; `none` resetea solo los suyos. Límite
  conocido: si una de ellas y `transform` escriben el mismo slot gana la última, no se multiplican.
  Un componente z o un eje 3D falla cerrado.
- **`object-position` (Images 3 §5.4).** Palabras clave y porcentajes, uno o dos valores, cualquier
  orden de ejes; una longitud falla cerrado (necesitaría el espacio libre al pintar). Viaja EMPAQUETADA
  en un solo entero (`CSS_OBJPOS_PACK`, por mil con sesgo +1; 0 = sin declarar = centrado) por
  `css_style` → `pv_run` → códec IPC (`TAB_WIRE_A_N` 38→39, validado por rango en `read_view`) →
  `rd_block` → `blit_image_box`, que reparte el espacio libre de `contain`/`cover`/`none`/`scale-down`.
- **`grid-auto-flow: column` (CSS Grid 1 §8.5).** Dado un grid con `grid-auto-flow: column` y sin
  filas explícitas, cuando se maqueta, entonces cada ítem abre una columna implícita (`fx_grid_column_count`,
  pura, tope `FX_GRID_COLS_MAX`): el layout ya recibía `grid_flow` por el IPC pero no lo leía y apilaba todo.
  `grid-auto-columns` lleva una pista de cualquier tamaño a las columnas implícitas (`spec/grid_tracks.md`);
  de `grid-auto-rows` solo se acepta `auto`: cualquier otro tamaño sigue siendo un descarte visible.
  Medido con `make geom` (sonda `tests/parity/pages/grid-auto-flow-col.html`): 193/213/417 px = Firefox.

## Tanda 81 (2026-10-30) — contadores y encabezados en línea

- **Contadores** (contrato completo en `spec/css_counter.md`): `counter-reset`/`counter-increment` viajan
  como índice al pool de cadenas (como `grid-template-areas`), `content` con `counter()`/`counters()` como
  un marcador `\x01seq:` que la cascada NO resuelve (depende de la posición). `page_view` lo resuelve en
  `pv_counters_pass`, un recorrido iterativo en orden de documento que salta `display:none`, aplica las
  operaciones del elemento, de su `::before` (a profundidad+1), recorre los hijos y cierra con el `::after`.
- **Encabezado en línea (CSS 2.1 §9.4.2).** Dado `<h2>A<b>B</b></h2>` o un `::before` en un `<h2>`,
  cuando se maqueta, entonces todo el contenido comparte la línea: una ejecución `RD_HEADING` solo es un
  bloque independiente (flush + márgenes) si abre bloque (`block_break`). El texto generado lleva el mismo
  `heading` que el texto propio (`pv_after_pending.heading` para el `::after`).

## Controles de formulario: casillas y radios (2026-10-30)

- `checked` es un atributo BOOLEANO sin valor: `lxb_dom_element_get_attribute` devuelve `NULL`, así que se pregunta
  presencia con `has_attribute` (HTML §2.4.2). Antes ninguna casilla marcada se pintó nunca como marcada.
- Estado vivo por control (`ui_input_state.checked`, sembrado desde el marcado): un clic alterna una casilla; en un radio
  lo selecciona y limpia los demás del grupo (mismo formulario y mismo `name` no vacío); un radio ya marcado se mantiene.
- Envío: solo los controles marcados son "exitosos" (HTML §4.10.21.4), con su `value` o `on` por defecto. Abierto: eventos
  `click`/`change` hacia el JS de la página y el teclado (espacio) sobre el control enfocado.

## `text-underline-offset` (2026-10-30)

Dado `text-underline-offset: auto | <length>` (negativo permitido; `em` se pliega con el `font-size` del elemento por el
mismo `fold_font_relative` que cualquier longitud), cuando el texto lleva `underline`, entonces la línea se pinta
`offset` px bajo la línea base (borde superior de la línea, como Gecko); `auto` o sin declarar = posición derivada de la
fuente. Cruza `css_style` → `pv_run` → códec IPC (`TAB_WIRE_A_N` 40) → `rd_block` → fragmento (`deco_ul_on`/`deco_ul_px`:
un fragmento cero-inicializado significa "sin declarar"). Sonda `underline-offset` 0.33 contra Firefox. Abierto:
`text-decoration-skip-ink` (Firefox salta los descendentes; Freedom dibuja la línea continua).

## Tanda 84 — valores que se perdían

- `line-height: calc()/min()/max()/clamp()`: absoluto ⇒ px (`CSS_LINE_ABS_BASE`), solo
  em/% ⇒ múltiplo del font-size; mezcla ⇒ falla cerrado (mismo criterio que `font-size`).
- `outline-style: auto` (CSS UI 4 §3.3) se pinta `solid`; solo en outline, nunca en border.
- Colores de sistema (CSS Color 4 §6.2/§6.3): `Canvas`, `ButtonText`, `LinkText`,
  `Highlight`… con valores **fijos** (Firefox claro). Leer la paleta del SO sería una
  superficie de fingerprinting.
- `animation-iteration-count` enorme (fuzz-css: `3e36`) ⇒ `infinite`; antes era UB.
- **Abierto:** un `url(data:…)` de más de `CSS_URL_MAX` (1 KiB) se descarta en silencio y no
  aparece en `--dump-css-drops` (el globo de idioma de telegram, 1 icono por sitio en
  github/discord/huggingface/justpaste). Requiere sacar las URL de los arrays fijos de
  `css_style`/`pv_box_def`/IPC a un pool por documento.

## Tanda 101 (2026-11-23) — alfa de colores modernos, `color-mix()`, UA monoespaciada

- **`color-mix(in <espacio>, c1 [p1], c2 [p2])`** (CSS Color 5 §2) se resuelve en
  `cv_parse_color`: porcentajes normalizados a 100 (ambos ausentes = 50/50; uno ausente = el
  complemento), una suma < 100 escala el alfa, mezcla PREMULTIPLICADA (mezclar con
  `transparent` conserva los canales del otro color). El espacio se acepta y la mezcla se hace
  en sRGB (aproximación documentada). `currentColor` dentro de la mezcla no se puede resolver en
  la cascada: la declaración se descarta (queda el color heredado). Tailwind v4 escribe así toda
  opacidad: `bg-white/10` = `color-mix(in oklab, white 10%, transparent)`.
- **Alfa** de `oklab()`/`oklch()`/`lab()`/`lch()`/`hwb()`/`color()` tras la barra, y de
  `color-mix()`, en `cv_bg_alpha_of` (antes solo hex y `rgb()`/`hsl()`: salían opacos).
- **Color de borde con alfa**: `border*-color` y los shorthands guardan la transparencia en los
  bits 24..30 (`cv_parse_color_t7`, la codificación de `box-shadow`) y el pintor la aplica
  (`set_packed_rgba`). `border-white/5` pintaba un marco blanco opaco.
- **`filter: drop-shadow()`** conserva el alfa de su color (Tailwind `drop-shadow-lg` es
  `#00000026`: opaco era un halo negro).
- **Hoja UA**: `code`/`kbd`/`samp`/`tt` en `monospace` por debajo de la familia que declare el
  propio elemento y por encima de la heredada (`pv_text_ext.family_locked`: ni la familia ni el
  `@font-face` de un ancestro la atraviesan); `var`/`cite`/`dfn` en cursiva (HTML §15.3.4).
  Abierto: Firefox da 13 px a la `monospace` genérica (aquí se hereda el tamaño).

## Tanda 125 (2026-12-12) — `url("…")` en el reescritor de unidades

`len_rebase` saltaba `url(` hasta el primer `)`. Con `url("data:…rotate(45)…")` ese paréntesis está DENTRO de la
cadena: la comilla de cierre abría una cadena falsa y el resto de la hoja quedaba sin reescribir (900 KB de
Google con `vw`/`vh` normalizados). Un `url()` entrecomillado termina en su comilla. Las hojas `data:` se
decodifican en el worker (`du_decode`), sin petición; el tipo sigue teniendo que ser CSS.

## Tanda 126

- **Palabras clave CSS-wide en las propiedades de fuente** (`settle_wide_font`): `inherit`/`unset` en
  `font-size` o `font` es el 100 % del padre, declarado EN el elemento, así que un `h2{font:inherit}` no
  vuelve al 1.5em de la hoja UA (todo encabezado de MediaWiki); `initial` es `medium`/`normal`; `revert`
  deja la regla UA. Test `test_font_wide_keywords_have_a_value`, sonda `heading-inherit`.
- `content` acepta varias cadenas y el texto alternativo tras `/`.

## Tanda 145 — funciones matemáticas que dan un número

`css_number.c`: cuando una propiedad rechaza su valor, `calc()/min()/max()/clamp()` de números sin unidad se
pliega a un número y se pregunta una vez más: `line-height: calc((13 + 4)/13)`. Una unidad, una división por
cero o un paréntesis suelto dejan el texto como estaba, y la declaración se descarta como antes.

- Un valor que salió de un `var()` y que la propiedad no admite (`background-color: var(--x)` con `--x: none`) es
  inválido al calcularse: la propiedad queda `unset`, nunca vuelve la regla más débil (CSS Variables 1 §3).
- `initial`/`unset` en `background-color` es transparente y en `border*` ninguno; `inherit` de un padre sin fondo,
  transparente. No declarar nada es otra cosa: ahí un botón o un campo tiene su cara nativa.
- `@supports` con un nombre prefijado solo es cierto si Firefox lo admite (`prefixed_elsewhere`): las páginas usan
  `(-webkit-touch-callout: none)` para reconocer Safari en iOS y le dan otro tamaño de letra.
- `word-break: keep-all` es `CSS_WB_KEEP_ALL`: impide partir entre ideogramas (`spec/line_break.md`).

## Listas de selectores sin tope (tanda 157)

Una regla con más de 32 selectores perdía los sobrantes: el *reset* clásico de Meyer dejaba `ul`, `li` y
`fieldset` con sus márgenes. La lista crece en el montón; solo la acota el tamaño de la hoja.

## Tokens without white space between them (tanda 160)

A minifier leaves out the space CSS Syntax 3 9.2 does not need: `minmax(140px,2fr)0`, `solid 3px#d33`,
`calc(1em + 5px)0`, `attr(x)"y"`. The value interpreters split on white space, so those declarations
were read wrong or lost. `interpret_prop` puts the space back at the seam (after `)`, before `#`, around
a string) before any of them reads the value; strings and unquoted `url()` are copied as they are, and a
value with no such seam is used in place.

- A grid track of `0` is a length (`CSS_TRACK_ZERO`), not `auto`: its item overflows it.
- `min-width: max-content | min-content` travels as `PV_MINW_*` and is measured by the layout.
- `calc()` in `font-size` and `line-height` may mix px with em or %: the em part travels in
  `css_decl.emil` and is folded in `fold_font_relative` with the parent's font size.

Example compared with Firefox: `examples/css-glued-tokens.html`, `examples/font-calc-caps.html`.
