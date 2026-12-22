# `text_shape` (`tsh_`) — HarfBuzz text shaping for the painter

> **Hito 25 — Correct text shaping.** Replaces the Cairo *toy* font API
> (`cairo_select_font_face` + `cairo_show_text`, which lays out one glyph per
> byte with no script awareness) with HarfBuzz shaping + Cairo's glyph API
> (`cairo_show_glyphs`). This brings ligatures, GPOS kerning, contextual forms
> and correct intra-run direction for complex scripts (Arabic/Hebrew cursive
> joining, Indic reordering) to rendered page text.

## 0. Where it runs (zero-trust placement)

This module is a **trusted-side rendering helper**. It is linked into and called
**only** by the painters (`gui/browser_ui.c`, and through it the headless
`--download-pdf` path). It is **never** linked into nor called by the confined
worker (`tab`/`renderer` child): that child re-execs `/proc/self/exe` and runs
`tab_worker_dispatch` as the first statement of `main`, before any Cairo /
fontconfig / HarfBuzz state exists, then drops into seccomp+Landlock. The worker
keeps producing **inert display lists** (`pv_run` → `rd_block`); it never shapes
or touches a font.

The two inputs of shaping have different trust levels, and the split is the
security argument for this placement:

- **Text** — `[text, len)` is **hostile remote content** (page text), already
  sanitised to UTF-8 by `page_view`'s transcoder, but still attacker-influenced.
  HarfBuzz has had CVEs in its shaping path, so this entry is **fuzzed**
  (`make fuzz-tsh`) exactly like every other module that touches remote bytes.
- **Fonts** — resolved from the **local** system via fontconfig and parsed by
  FreeType. These are trusted, exactly the files Cairo's toy API already opened.
  No author `@font-face`/web font is ever fetched or used (Privacy by Default;
  the CSS layer already drops `url(` and `@font-face`). Shaping **never** opens a
  socket, reads navigation state, or persists anything (Zero Knowledge intact).

This placement does **not** weaken any sandbox boundary: the worker boundary is
unchanged, and parsing local fonts on the trusted side is what Cairo already did.

## 1. Public API (`include/text_shape.h`)

```c
typedef struct tsh_font { int family; int bold; int italic; } tsh_font;

#define TSH_MAX_GLYPHS 4096u          /* anti-DoS cap on one shaped slice  */
#define TSH_MAX_TEXT   (1u << 20)     /* 1 MiB cap on one shaped slice     */

typedef enum tsh_status {
    TSH_OK = 0,
    TSH_ERR_UNAVAIL,   /* backend/font unavailable -> caller uses toy fallback */
    TSH_ERR_INPUT,     /* null/oversize args (fail-closed)                     */
    TSH_ERR_OVERFLOW,  /* glyph count would exceed cap (fail-closed)           */
} tsh_status;

int        tsh_ready(void);           /* 1 once a fallback font resolves (lazy) */
tsh_status tsh_shape(const tsh_font *f, double px, const char *text, size_t len,
                     cairo_glyph_t *out, size_t cap, size_t *out_n, double *out_adv);
double     tsh_measure(const tsh_font *f, double px, const char *text, size_t len);
tsh_status tsh_draw(cairo_t *cr, const tsh_font *f, double px,
                    double x, double baseline, const char *text, size_t len);
void       tsh_shutdown(void);        /* release cached faces/library (leak hygiene) */
```

- `family` is a `css_font_family` bucket (`CSS_FF_*`): the engine matches the
  **generic** group only (serif / sans / mono / cursive / fantasy), never an
  exact author family — consistent with `family_face()` in the painter.
- `px` is the pixel size already scaled by the page zoom.
- `tsh_shape` writes glyph positions relative to **origin (0,0)** on the
  baseline; the caller offsets by its pen `(x, baseline)`. `*out_adv` is the
  total pen advance in pixels (subpixel, from HarfBuzz 26.6 positions / 64).
- **Not thread-safe**: a single static scratch buffer and a global face cache
  serve the single-threaded painter. The confined worker never calls it.

## 2. Behaviour — Given/When/Then

### Availability and fallback
- **Given** a host with at least one resolvable system font, **when** any
  `tsh_*` is first called, **then** `tsh_ready()` lazily resolves and caches the
  sans/UNSET face and returns 1.
- **Given** a host where fontconfig resolves no font (or FreeType fails),
  **when** `tsh_ready()` is called, **then** it returns 0 and every `tsh_shape`/
  `tsh_draw` returns `TSH_ERR_UNAVAIL` and `tsh_measure` returns `< 0.0`. The
  painter then uses its existing toy-API path: **byte-identical to the
  pre-Hito-25 renderer**. No regression on font-less hosts.

### Shaping
- **Given** the ASCII string `"Hello"` in sans at 16px, **when** `tsh_shape` is
  called, **then** it returns `TSH_OK`, `*out_n == 5`, every glyph advance is
  `> 0`, the cumulative x positions are non-decreasing, and `*out_adv` equals
  the position past the last glyph.
- **Given** an empty slice (`len == 0`), **when** `tsh_shape` is called, **then**
  it returns `TSH_OK` with `*out_n == 0` and `*out_adv == 0.0` (no write to
  `out`).
- **Given** the same `(font, px, text)` twice, **when** shaped, **then** the
  glyph ids, positions and advance are **identical** (determinism — required so
  the layout-time measure and the paint-time draw never disagree).
- **Given** a font and text that ligate (e.g. `"ﬁ"`-forming `"fi"` in a font
  with the `liga` feature), **then** `*out_n < byte count` is **allowed**
  (ligature collapse); the contract guarantees only the bound/positivity
  invariants, not a specific glyph count for ligating input.

### Caps and fail-closed
| Condition | Result |
| :-- | :-- |
| `f == NULL` / `text == NULL` (with `len>0`) / `out == NULL` (shape) / `out_n`/`out_adv` NULL | `TSH_ERR_INPUT`, no write |
| `len > TSH_MAX_TEXT` | `TSH_ERR_INPUT` |
| `px <= 0.0` or non-finite | `TSH_ERR_INPUT` |
| `cap == 0` | `TSH_ERR_INPUT` |
| shaped glyph count `> cap` or `> TSH_MAX_GLYPHS` | `TSH_ERR_OVERFLOW`, no partial result the caller relies on |
| backend/font unavailable | `TSH_ERR_UNAVAIL` |

On any non-`TSH_OK` status the caller (`tsh_measure` → `< 0`, `tsh_draw` →
status) **falls back to the toy path**, so measure and draw stay consistent for
that slice (both toy).

## 3. Internals

- One shared `FT_Library` and the default `FcConfig`, lazily initialised.
- A small fixed cache of faces keyed by `(family, bold, italic)` — at most
  `5 families × 2 weights × 2 slants = 20` entries. Each entry owns: the font
  file bytes (read once into memory; FreeType's memory face does not copy), an
  `FT_Face`, a `cairo_font_face_t` (via `cairo_ft_font_face_create_for_ft_face`),
  and an independent `hb_face_t`/`hb_font_t` built from the same bytes
  (`hb_blob` → `hb_face` → `hb_font`). Cairo and HarfBuzz parse the **same font
  program**, so glyph ids agree; the two objects share no mutable FreeType state.
- Per shape: `hb_font_set_scale(px*64)`, reset the cached `hb_buffer`,
  `hb_buffer_add_utf8`, `hb_buffer_guess_segment_properties` (auto script /
  direction / language from the run), `hb_shape`, then translate HarfBuzz
  positions (26.6) into `cairo_glyph_t` (px). `tsh_draw` sets the cached cairo
  FT face + size and calls `cairo_show_glyphs` with the current source.
- All allocations live in process globals (the cache); there is **no
  per-call persistent allocation**, so leak detection over the shaping path is
  meaningful (fontconfig's own one-time leaks are already suppressed in
  `tests/asan.supp`).

## 4. Integration in the painter (`gui/browser_ui.c`)

`content_font()` additionally records the current `(family,bold,italic)` and
px into file-static state (the single-threaded painter always selects the font
before measuring/drawing). The two atomic text primitives become
shaping-backed with a toy fallback:

- `measure_slice()` → `tsh_measure(key, px, s, n)`; on `< 0` fall back to
  `cairo_text_extents`.
- `draw_slice()` (now taking the `(x, baseline)` origin) → `tsh_draw(...)`; on
  non-`TSH_OK` fall back to `cairo_move_to` + `cairo_show_text`.

Because `styled_advance`/`styled_draw` both route through these primitives, the
whole-slice fast path gains full word-level shaping, while the per-cluster path
(text-transform / letter-spacing) shapes each cluster individually — which
matches CSS semantics (letter-spacing disables ligatures). Layout measure and
paint draw call the same shaper on the same slice, so positions stay consistent.

## 5. Out of scope (v1)

- **Full bidi** (Unicode Bidirectional Algorithm across runs / mixed-direction
  paragraphs). v1 shapes per word/run with HarfBuzz's per-run direction guess;
  paragraph-level reordering of mixed LTR/RTL is deferred.
- **Font fallback chains** for missing glyphs (one face per generic bucket; a
  codepoint absent from that face renders as `.notdef`/tofu, as today). A
  fontconfig fallback walk is a follow-up.
- ~~Exact author family matching~~ — **hecho (tanda 43, §7)**, solo con fuentes
  LOCALES; las web fonts las cubre `spec/webfont.md` (solo trusted).
- **Shaping in the headless flat renderers** (`gui/ui_render.c`, the
  `renderer.c` confined parser produces no pixels). The box-aware painter
  (`browser_ui.c`) — the one reused by `--download-pdf` and the GUI — is the
  target; the flat freedom-view path keeps the toy API for now.
- **Cross-word shaping / justification.** Word is the shaping granularity, which
  is correct for cursive scripts (joining happens within a word) and matches the
  existing whitespace-split flow.

## 6. Verification

1. Spec (this file).
2. Red test: `tests/test_text_shape.c` (CMocka) before `src/text_shape.c`.
3. Green: `src/text_shape.c`.
4. Refactor (DRY the measure/draw primitives behind the shaper; toy fallback).
5. `make asan` clean (fontconfig leaks suppressed; no per-call leak).
6. `make fuzz-tsh` — arbitrary bytes as the shaped text must never crash/leak/UB
   nor exceed the glyph cap nor write OOB.
7. Visual review: `--download-pdf` of a page with Latin + a ligating pair +
   (if a font is present) an Arabic/Hebrew word, rasterised to PNG and read.
8. Docs: this spec, `CLAUDE.md` hito, `docs/index.html`, `README.md`, memory.

## 7. Familias por nombre, locales (tanda 43, 2026-10-15)

**Por qué:** el motor ignoraba el nombre de `font-family` y pintaba todo con el
cubo genérico (`sans-serif` → Noto Sans aquí). Firefox en Linux pregunta a
fontconfig por cada nombre de la lista, en orden, y acepta el primero que existe:
`Arial` → Liberation Sans (alias **fuerte**, métrica compatible), `Helvetica` →
Nimbus Sans, `Times New Roman` → Liberation Serif, `Courier New` → Liberation
Mono. Toda página con la pila clásica `Helvetica, Arial, sans-serif` salía con otra
fuente y otro ancho de línea.

**Flujo:** la cascada (worker, sin fontconfig) guarda la lista normalizada en
`css_style.font_list` (nombres sin comillas, separados por `,`, en minúsculas,
espacios colapsados, acotada a `CSS_FONT_LIST_MAX`); hereda como `font_family`
(el ancestro más cercano que la declara). Cruza como string por run
(`pv_run.font_list` → códec → `rd_block.font_list`, gate `caps.css` como toda
presentación de autor). El pintor la convierte en un *handle* con
`tsh_local_handle(list)` y el `tsh_font` lleva el handle, nunca un puntero (un
fragmento no puede apuntar a un documento liberado).

**Regla de aceptación (pura, `tsh_pick_family`):** para cada nombre, en orden:
- genérico (`serif`, `sans-serif`, `monospace`, `cursive`, `fantasy`,
  `system-ui`, `ui-*`, `emoji`, `math`, `fangsong`) ⇒ **se detiene**: manda el
  cubo genérico, como hoy.
- el nombre está instalado ⇒ esa familia.
- si no, las sustituciones de fontconfig se recorren mientras sean **fuertes**
  (`FcValueBindingStrong`/`Same`): la primera instalada gana. Una sustitución
  **débil** (la cadena de fallback por defecto) NO cuenta como "existe": se pasa
  al nombre siguiente de la lista, como Firefox.
- ningún nombre resuelve ⇒ cubo genérico.

Un `@font-face` registrado sigue ganando (webfont.md); la familia local es el
siguiente escalón y el cubo el último. Fallo = cubo (fail-visible, nunca
fail-hard).

**Garantías:** solo archivos locales (los mismos que fontconfig ya abría), cero
red, solo lado confiable. Caché acotado: `TSH_LOCAL_LISTS` listas distintas por
proceso y `TSH_LOCAL_FAMILIES` familias × 4 estilos cargados; pasado el tope ⇒
cubo. **Anti-fingerprinting:** la elección depende de las fuentes instaladas
(igual que en Firefox). Solo es observable midiendo geometría, y la geometría
real solo la ve JS en allow∩js (`js_geom`); un host no confiable ve ceros.

**Dado-Cuando-Entonces:**
- Dado `font-family:"Helvetica Neue",Arial,sans-serif` y un sistema sin Helvetica
  Neue pero con alias fuerte Arial→Liberation Sans, entonces se pinta con
  Liberation Sans.
- Dado `font-family:monospace,Arial`, entonces el cubo monospace (genérico primero).
- Dado `font-family:NoExiste`, entonces el cubo (sans por defecto).
- Dado un hijo sin `font-family` bajo un padre `font-family:Arial`, hereda la lista.

## 8. Fallback por glifo (tanda 44)

Medido en pool.ntp.org: los nombres de idioma en hebreo, árabe, hindi, tailandés,
coreano, chino y japonés salían como cajitas `.notdef`, porque una cadena se daba
forma y se pintaba con UNA sola cara. Firefox busca, carácter a carácter, otra fuente
instalada que tenga el glifo (CSS Fonts 4 §5, *system font fallback*).

- `tsh_segment(text, len, cover, ctx, runs, cap)` (puro): parte el texto en tramos
  máximos de la misma cara. `cover(cp, ctx)` devuelve el id de cara de cada punto de
  código (0 = la cara pedida). Los caracteres que no eligen cara propia — controles,
  marcas combinantes (U+0300–036F, U+1AB0–1AFF, U+20D0–20FF, U+FE20–FE2F), selectores
  de variación y ZWJ/ZWNJ — se quedan en el tramo anterior (una marca nunca se separa
  de su base). Devuelve la cantidad de tramos, o -1 si no caben (el llamador pinta
  con la cara pedida, como antes).
- La cara de *fallback* de un carácter que la cara pedida no cubre la elige
  fontconfig (`FcFontMatch` con el `charset` del carácter, misma familia genérica y
  peso), cacheada por bloque de 256 puntos de código. Solo fuentes LOCALES: nunca red.
- `tsh_measure`/`tsh_draw` dan forma y pintan tramo por tramo; `tsh_shape` (API
  pública de una sola cara) no cambia.
- **Dado** `"Hola עברית"` con una cara latina **entonces** dos tramos: `Hola ` en la
  cara pedida y `עברית` en una cara que tenga hebreo.
- **Dado** texto que la cara pedida cubre entero **entonces** un tramo: el camino
  rápido es byte-idéntico al de antes.


### 8b. Presentación emoji (tanda 156)

Una fuente de texto (DejaVu, Noto Sans Symbols) tiene muchos emoji en blanco y negro; Firefox los
pinta en color cuando el carácter pide presentación emoji (UTS #51, CSS Fonts 4 §5.3).

- `tsh_segment` pregunta `cover(cp | TSH_COVER_EMOJI, ctx)` cuando el carácter pide color: tiene
  `Emoji_Presentation` y no lo sigue U+FE0E, o lo sigue U+FE0F. En los demás, `cover(cp, ctx)`.
- Lo que viene tras un ZWJ dentro de un tramo emoji se queda en ese tramo: la secuencia es un glifo.
- `TSH_COVER_EMOJI`: gana la cara pedida si es una fuente en color (Twemoji de autor); si no, la
  fuente de emoji en color instalada; si no hay o no tiene el glifo, el camino normal.
- **Dado** `✅ ⚠️ ⚠ ✅︎` **entonces** los dos primeros en color y los dos últimos como texto.
- La tabla (`src/emoji_pres.inc`) se genera con `make emoji-table`.

### 8c. Qué cara de fallback

La elección es la de `FcFontMatch` entre los patrones completos de las fuentes que tienen el carácter
(prestados de `FcConfigGetFonts`). Un listado por propiedades (`FcFontList`) pierde las que no se
piden y cambiaba la elección: el cingalés y el etíope salían en una cara mala.

## 9. Glifo PUA sin cara (tanda 54)

- **Dado** un code point del Private Use Area (U+E000-F8FF, planos 15/16) que ninguna cara instalada ni registrada cubre (la icon font de la pagina no se cargo: hosts sin confianza, o fallo de fetch),
- **Cuando** se dibuja,
- **Entonces** no se tinta nada (los navegadores dejan el PUA en blanco; el cuadro `.notdef` de Slashdot tapaba "Stories"/"Polls") y el avance del lapiz se conserva (el `width:1em` del autor sigue valiendo).
- Un PUA **nunca** cae al fallback de fontconfig: los codepoints PUA no tienen significado fuera de la fuente de la pagina, y un glifo ajeno (Material Icons, Unifont) pinta un icono equivocado y filtra que fuentes tiene instaladas el usuario. Solo la cara registrada por `@font-face` (primaria) los cubre.
- Fuera de alcance: caracteres NO-PUA sin cara siguen mostrando `.notdef` (como Firefox).

## Estilos sintéticos y cara más cercana (tanda 145c)

- Dada una familia web con una sola cara 400, cuando el texto pide negrita, entonces se usa ESA cara engrosada
  (`font-synthesis:auto`), nunca otra familia; cada glifo suma px/48 de avance, como mide Firefox.
- Dada una cursiva sin cara itálica, entonces se inclina 14° con la matriz de la fuente. La oblicua de Cairo
  recorta el último glifo.
- Una cara ya es negrita con peso ≥ 600: el de su instancia si es variable, si no el de OS/2. En una fuente variable
  del sistema OS/2 describe la instancia por defecto y hay que preguntar a los ejes (`instance_weight`).
- Las fuentes de color no se sintetizan.
- Para un carácter de Asia oriental sin glifo se prueba antes la familia CJK (`cjk_family`).

Abierto: el alto de línea no cuenta la fuente de respaldo (CJK: 23 px, Firefox 24).
