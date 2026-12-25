# spec: webfont (`wf_`)

Pure, I/O-free `@font-face` lookahead scanner for the TRUSTED side, plus the
contract its fetch/register/select pipeline obeys. Like `prefetch`'s scanner, it
reads hostile CSS bytes without a full parser on purpose: it is a hint
extractor, never the parser of record (the worker's `css` module already parses
`@font-face` into `font_faces`). Correctness never depends on it — a missed face
falls back to the local-font stack, and every emitted URL is fetched through the
same policy-gated subresource callback as stylesheets/scripts.

## Why this exists (measured)

- jkanime ships 62 `@font-face` rules (Oswald/Mulish body text, tabler-icons);
  huggingface 89 (Charter, KaTeX, IBM Plex Mono); slashdot `sdicon`.
  Today every one renders in the local fallback: body copy sets in the wrong
  metrics (rewrap → height drift) and icon glyphs show fallback tofu.
- The formats that matter ship fallbacks: tabler-icons, sdicon, KaTeX, Charter
  and IBM Plex Mono all list `woff`/`truetype` beside `woff2`. Supporting
  `woff`/`ttf`/`otf` (FreeType-native, zero new deps) unlocks them with NO
  brotli/woff2-container work. `woff2`-only faces (jkanime Oswald/Mulish) stay
  fallback until a woff2 slice; `eot`/`svg` are never fetched (deprecated,
  Firefox can't use SVG fonts either).

## Trust model (non-negotiable)

- Fonts fetch **only for trusted pages** (`allow.conf` AND `js.conf`, the same
  `page_trusted`/`net_allowed` gate as external scripts — never for the
  `caps.images` gate alone). Rationale: a font file is parser input to
  FreeType/HarfBuzz on the TRUSTED side (unlike images, which decode inside the
  confined worker), so it follows scripts, not images. Headless: `--js=on` only.
- The worker NEVER touches font bytes and keeps fallback metrics for layout
  (zero new worker attack surface). Paint may therefore drift from layout where
  advances differ; for icon/single-glyph faces the drift is ~0, for body copy
  it is accepted v1 (documented, same class as the canvas-measure stub).
- Memory only, per-document lifetime: faces are `FT_New_Memory_Face` over owned
  buffers, freed on document teardown. Never `FcConfigAppFontAddFile` (no
  global fontconfig pollution across origins), never disk.
- Bounded: `WF_MAX_REFS` entries per scan, `WF_MAX_FACE_BYTES` per face,
  `WF_MAX_TOTAL_BYTES` per document; over → fail closed (face skipped).
- Validated, never sniffed blindly: magic bytes (`wOFF`, `\0\1\0\0`, `OTTO`,
  `true`, `typ1`) + content-type allowlist (`font/*`, `application/font-*`,
  `application/x-font-*`, `application/octet-stream`, empty like css/js).
  A mismatch fails the face, never the page.
- No `unicode-range` v1 (KaTeX splits files by range; first-face-wins per
  family+style may pick a file missing some glyph — missing glyphs fall back
  per-glyph as today), no `font-display` behavior change (render never blocks
  on a font: fallback paints first, webfont applies when bytes arrive — v1 even
  simpler: faces register before first paint of that document).

## Scope (v1)

- Scan: `@font-face` blocks → `(family, url, format, bold, italic)` per `url()`
  in `src`, in order. `font-family` unquoted or single/double-quoted (first
  name only — stacks are for selection, out of scope); `font-weight:
  bold|700..900` → bold, else regular (numeric 100..900 accepted, `normal` = 400);
  `font-style: italic|oblique` → italic. `format('woff2'|'woff'|'truetype'|
  'opentype'|'embedded-opentype'|'svg')` recorded verbatim (lowercased); no
  format hint = `""` (sniff by magic at fetch). First SUPPORTED format per
  family wins at pick time (`woff`/`truetype`/`opentype` (+ extensionless sniff);
  `woff2`/`embedded-opentype`/`svg` never picked, documented above).
- Out of scope v1: `woff2` container+brotli, `unicode-range`, `font-stretch`/
  `font-variant` descriptors, `size-adjust`, selection stacks (first family
  only), workers touching fonts, disk persistence.

## Contract

```c
#define WF_FAMILY_MAX 64
#define WF_URL_MAX    1024
#define WF_FORMAT_MAX 16
#define WF_MAX_REFS   128
#define WF_MAX_FACE_BYTES ((size_t)1u << 20)
#define WF_MAX_TOTAL_BYTES ((size_t)8u << 20)

typedef struct wf_ref {
    char family[WF_FAMILY_MAX];   /* unquoted, trimmed; "" = unusable */
    char url[WF_URL_MAX];         /* raw, unresolved (resolution is policy) */
    char format[WF_FORMAT_MAX];   /* lowercased, "" when no hint */
    int  bold;                    /* 1: weight >= 600/bold */
    int  italic;                  /* 1: italic/oblique */
    /* data: fonts (a data: URL never fits url[]): decoded at scan time into
     * owned data_bytes (is_data set, url ""); the loader registers them with
     * no fetch. Copies across lists use wf_ref_move (ownership transfer). */
    int            is_data;
    unsigned char *data_bytes;
    size_t         data_len;
} wf_ref;

typedef struct wf_list { wf_ref *refs; size_t count, cap; } wf_list;

/* Scans CSS text for @font-face blocks. Pure, reentrant, allocation only for
 * the list (owned; wf_list_free is the single idempotent NULL-safe releaser).
 * Returns 0 (empty list when nothing usable), -1 on NULL args only. */
int wf_scan(const char *css, size_t len, wf_list *out);
void wf_list_free(wf_list *l); /* idempotent, NULL-safe */

/* 1 when fmt names a fetchable format (woff/truetype/opentype, ci) or carries
 * no hint at all ("" — the picker then sniffs magic at receipt, failing closed
 * on mismatch); 0 for woff2/eot/svg/NULL. Pure. */
int wf_supported_format(const char *fmt);
```

## Fetch-and-register pass (b3a, `webfont_load`)

`wf_load_document(fetch, fctx, page_url, extern_sheets, nextern, html, html_len)`:
extern sheets in order, then inline `<style>` bodies in document order (same
order as the worker sheet, extern-then-inline, so first-wins agrees).

- Per (family, bold, italic) key: first SUPPORTED format wins; unsupported
  hints skip without consuming the key; up to `WF_LOAD_TRIES_PER_KEY` URLs per
  key fall back in src-list order; `WF_LOAD_MAX_FETCHES` fetches per document.
- Resolution: absolute https as-is; relative against the sheet's own URL
  (extern) or page URL (inline), https-only (`url_resolve_https`); anything
  else skipped. `data:` URLs never fit `url[]`: the scanner decodes them at
  scan time into owned `data_bytes` on the ref (`is_data`), capped at
  `WF_DATA_URL_MAX` pre-decode; the loader registers them with no fetch.
  Struct copies across lists use `wf_ref_move` (ownership transfer — a shallow
  copy double-frees under ASan).
- Receipt checks (https only): status 2xx, `ctype_ok` (font/*,
  application/font-*, application/x-font-*, octet-stream, empty), size caps
  (`WF_MAX_FACE_BYTES` each, `WF_MAX_TOTAL_BYTES` total). Registration
  re-validates magic and parseability (`tsh_webfont_register` fails closed).
- `fetch == NULL` (untrusted page: the caller passes no fetcher) ⇒ `-1`,
  zero faces, zero calls. Returns faces registered otherwise.

## Given-When-Then

1. **Dado** `@font-face{font-family:'X';src:url(a.woff2) format('woff2'),url(a.woff) format('woff');}` **cuando** se escanea **entonces** hay 2 refs (`X`, urls en orden, formats `woff2`/`woff`) y el picker posterior elige `a.woff`.
2. **Dado** `font-weight:700` / `font-style:italic` **entonces** `bold`/`italic` = 1; **dado** `400`/`normal` **entonces** 0.
3. **Dado** `@font-face` sin `src` con `url()` (solo `local(...)`) **entonces** cero refs (nunca toca disco local por nombre: mismas razones anti-fp que `document.fonts`).
4. **Dado** bytes hostiles arbitrarios **cuando** se escanean **entonces** sin crash/UB/OOM (fuzzeado), lista acotada a `WF_MAX_REFS`, sin I/O.
5. **Dado** `url()` de más de `WF_URL_MAX` **entonces** esa entrada se descarta (fail closed), el resto sobrevive.
6. **Dado** el mismo texto con y sin escaneo **entonces** el render sin caras registradas es byte-idéntico (el scanner no cambia nada por sí solo).

## `local()` como alias por nombre completo (2c, tanda 44)

`@font-face{font-family:F; src:local("NAME")}` -- el *fallback* de métricas que emite
todo sitio con `next/font` -- no es una descarga: el scanner sigue sin generar refs
(punto 3 arriba, nada viaja a la red). Lo que cambia es la **cascada**: un nombre de la
lista `font-family` que coincide con una cara cuyas fuentes son SOLO `local()` se
reescribe como `=name` en `css_style.font_list` (`font_list_alias`), y el resolvedor del
pintor (`text_shape`) lo busca por **nombre completo o PostScript exacto** de una cara
instalada (CSS Fonts 4 §4.3), nunca por alias de fontconfig.

- **Dado** `pnf{src:local("Arial")}` y `font-family:x,pnf,sans-serif` **entonces**
  `font_list` es `x,=arial,sans-serif`.
- **Dado** un host sin Arial real (solo el alias Liberation Sans) **entonces** `=arial` no
  resuelve y la lista sigue, igual que Firefox (medido en ipinfo.io).
- **Dado** `src:local("W"),url(w.woff2)` **entonces** es una webfont real: la lista no se
  toca y el `src` capturado es `w.woff2` (antes se capturaba el argumento del PRIMER
  paréntesis, o sea `"W"`, como si fuera una URL).
- **Anti-fp:** no abre superficie nueva. Resolver un nombre contra las caras instaladas
  es exactamente lo que ya hace `font-family:Arial` desde la tanda 43; el canal que mide
  el JS (`document.fonts`) sigue sin existir.

## Wiring GUI/headless + hook del pintor (b3b)

- **Acumulación sin cambio de protocolo:** `tab_set_css_sink` observa cada body
  CSS servido (2xx) en el único punto de servicio (`tab_serve_subreq`: cubre
  serial + pool de prefetch + XHR-a-CSS; un wrapper del fetcher perdería lo
  servido desde el pool). El sink retiene (url absoluta + bytes, topes de
  conteo y tamaño) solo en página trusted. El inline `<style>` sale del HTML
  que el padre ya retiene (`cur_html` / `html` headless). El wire worker→padre
  no cambia: el sink es observador opaco, NULL por defecto.
- **Cuándo:** tras `tab_load_full` (vista lista) y antes del layout/paint;
  `tsh_webfont_clear()` solo cuando cambia la URL del documento (las caras son
  por documento; un re-render misma-URL reutiliza el registro y no refetchea).
  Solo si la página es trusted (`page_trusted(w)` en GUI, `--js=on` en
  headless): sin fetch se pasa `fetch == NULL` y el loader es no-op — el
  render queda byte-idéntico al actual.
- **Página local (page_url NULL):** el pase corre igual con fetch válido:
  solo caras `data:` (autocontenidas, sin red) y https absolutas; las
  relativas se omiten (sin base). Untrusted (`fetch == NULL`) sigue no-op.
- **Hook del pintor:** `rd_block.fontface` → `rc_ext.webfont` (construcción por
  bloque, junto a `family`) → `rc_frag.webfont` (en la creación, junto a
  `family`; `rc_add_frag` zero-init + inicializadores designados lo dejan en 0
  donde no aplica) → `content_font(..., wfh)` en los 2 sitios de autor
  (medición `flow_text` y pintado de frags); los ~19 sitios de chrome pasan 0.
  `g_cur_font.wfh` alimenta `tsh_shape/measure/draw` vía `get_entry_ex`:
  cara registrada gana, miss ⇒ bucket (fail-visible, nunca fail-hard).
- **Medición honesta:** el worker maqueta con métricas fallback (cero bytes de
  fuente cruzan el sandbox); el pintor puede diferir donde los advances
  difieran. Para iconos/glifos sueltos la deriva es ~0; para texto corrido es
  la aproximación v1 documentada.

## Tabla de errores

| Condición | Resultado |
| :-- | :-- |
| `css`/`out` NULL | `-1` |
| Bloque sin `font-family` o sin `url()` | sin refs (no es error) |
| Más de `WF_MAX_REFS` entradas | se queda con las primeras, resto ignorado |
| `local()` como única fuente | sin refs |

## Del nombre al píxel: la cadena del hash (b2)

El pintor necesita saber QUÉ familia pide cada run, pero la cascada solo
retenía el bucket genérico. La cadena, toda con el mismo hash:

1. **Parse** (`css.c`): `font-family`/`font` emiten, junto al bucket, un slot
   `P_FONTFACE` con el PRIMER nombre en el pool compartido de strings
   (wide keywords reclaman ambos slots sin escribir; pool lleno degrada a
   `ival=-1`, nunca a drop — misma doctrina que `content`).
2. **Cascade** (`apply_decl`, con `sheet`): el nombre se compara
   case-insensitive con las `font_faces` de la sheet; match ⇒
   `css_style.fontface = wf_name_hash` (0 = ninguna). Sin sheet (inline-only),
   sin pool o sin match ⇒ 0; el bucket sigue mandando.
3. **Runs** (`page_view`): `pv_text_ext.fontface` hereda como `font_family`;
   `pv_run.fontface` viaja en cada run (setter existente, sin IPC nuevo aquí).
4. **Doc** (`render_doc`): `rd_block.fontface` con el mismo gate `caps.css`.
5. **IPC** (`tab.c`): `b[57]`, `TAB_WIRE_B_N` 57→58, `make drift` lo ata.
   Bits intactos (unsigned→int32→unsigned).
6. **Caras** (`text_shape`): `tsh_webfont_register` valida (magic, topes,
   `FT_New_Memory_Face`) y guarda por (hash, bold, italic); `tsh_font.wfh`
   selecciona cara registrada antes que el bucket local; miss ⇒ bucket
   (fail-visible, nunca fail-hard); `tsh_webfont_clear` por documento.

`wf_name_hash` (FNV-1a 32, lowercased, 0 reservado) vive `static inline` en
`webfont.h` para no añadir aristas de link al lado worker.

## Lección del retry (bug latente encontrado por esta tanda)

`add_rule` reintentaba con poco slack restaurando `n`/`total` del drop log
pero NO los `count` de buckets preexistentes (ni los cursores de pools):
una regla reintentada sobre-contaba exactamente esos buckets
(`transition-property` 5→6 con el total intacto). El fix snapshottea ambos en
el path raro (heap, sin VLA) + test determinista que llena el array a
`room=44` (`test_drops_retry_rewinds_buckets`, rojo-sin-fix verificado).

## Seguridad

- Sin I/O, sin estado global, reentrante; el llamante posee la lista.
- Todo copiado acotado con NUL; sin `sscanf`/`strcat` en la ruta hostil.
- La superficie голода: `wf_scan` + `wf_supported_format` + `wf_list_free`.
- El fetch/parse de bytes vive en la fase b2 con su propio threat model
  (policy gate, magic, topes, fuzz de `FT_New_Memory_Face`).

## woff2 slice + variable weight (tanda 90)

Measured: github.com ships Mona Sans **only** as woff2 (`format("woff2 supports
variations")`), and so do most current sites; the v1 "never picked" rule left them in the
fallback face.

- `wf_supported_format` accepts the base token of the hint: `woff2`, `woff`, `truetype`,
  `opentype`, each alone or followed by `-variations` / ` supports variations` (the
  scanner may have truncated the hint to `WF_FORMAT_MAX`). `embedded-opentype`/`svg` stay
  unsupported.
- `wOF2` is an accepted magic. No new dependency: the container is decoded by the
  FreeType already linked (built with brotli on this platform); a FreeType without it
  fails `FT_New_Memory_Face` and the face is skipped (fail closed). The compressed
  size is bounded by `WF_MAX_FACE_BYTES`; the decompressed size by FreeType's own
  woff2 limit.
- **Bug this exposed (WOFF1 too):** HarfBuzz cannot read tables out of a WOFF/WOFF2
  blob, so a registered container shaped every character to `.notdef` while
  reporting success. A container's HarfBuzz face is now built over the tables
  FreeType decoded (`hb_ft_face_create_referenced`); a bare sfnt keeps the blob.
- **Variable weight:** a face with a `wght` axis is instanced at 400 (regular key) or
  700 (bold key), clamped to the axis range, every other axis at its default --
  FreeType coordinates set before the cairo face is created, the same value given
  to HarfBuzz. Without this the face painted at the axis DEFAULT (Mona Sans: 200).
  Registering one key of a variable face also fills the other weight's key when it
  is still empty (a later explicit registration replaces it), so bold text of a
  single-file variable family stays in the family. `TSH_WEB_SLOTS` 16 -> 32.
- Given-When-Then: given the Roboto Slab `[wght]` subset registered once as regular,
  when "ABCD" is shaped regular and bold, then both use that face's glyphs and the
  bold advance is larger.
- **Automatic optical sizing** (CSS Fonts 4 `font-optical-sizing: auto`, the initial
  value): a face with an `opsz` axis is shaped AND painted at `opsz = font-size in px`,
  clamped to the axis range. Measured on github.com: Mona Sans' axis defaults to 0 (its
  text cut), where the 48 px hero heading set ~5 % wider than Firefox and wrapped a line
  early. HarfBuzz gets the coordinate before every shape (only when the size changed);
  cairo gets it as font-options variations for that run, restored after.
- Given-When-Then: given the synthetic `opsz` fixture (advances grow with the axis),
  when "ABCD" is measured at 16 px and at 64 px, then advance/px at 64 is larger; and
  the 16 px advance equals 16/64 of nothing else (the default instance is untouched).
- Still out of scope: numeric weights other than 400/700, `wdth`/`slnt` axes,
  `font-variation-settings`, `font-optical-sizing: none`, `unicode-range`, `size-adjust`.

## 10. Faces a script brings in (tanda 160)

The parent finds faces in the sheets it served and in the original HTML. A `<style>` a script writes,
an adopted sheet and a `FontFace` are in neither.

- `wf_new_faces(css, len, seen, &out)` (pure): the `@font-face` blocks of `css` that `seen` (hashes,
  `WF_SEEN_MAX` 512) does not hold, at most `WF_NEW_MAX_BYTES`. It shares the block finder of `wf_scan`.
- The worker calls it only when the sheet was parsed anew, only for a page with the network, and sends
  the text as `TAB_WS_FACES` beside the page's other operations.
- The parent acts only for a trusted page. `pgl_fonts_more(prev, css, ...)` copies what is already
  downloaded and returns NULL when nothing is missing, so a face is never fetched twice; downloads go
  through the same gated fetcher. The text is data: the parent scans it exactly as a served sheet.
  At most `UI_FACES_MAX` bytes wait while a pass is running.
- `FontFace` / `document.fonts` (`src/shims/font_face.js`): a face in the set is an `@font-face` rule
  added after the page's adopted sheets. Descriptors that could end the rule are a `SyntaxError`. A
  buffer source must carry a font magic and at most 1 MiB; it travels once as a `data:` URL. `local()`
  is never probed, so the set says nothing about installed fonts.
- Limit: relative URLs resolve against the page, not against a constructed sheet's `baseURL`.

Given a page with the network, when a script appends `<style>@font-face{...}</style>`, then the next
response carries that block once and never again. Given a face already downloaded, when the same rule
comes again, then nothing is fetched.

## Caras de hojas grandes (tanda 160)

`wf_only_faces` deja de una hoja solo sus bloques `@font-face`; la carga guarda eso, no la hoja (`PGL_CSS_MAX_SHEETS` 64,
`PGL_CSS_MAX_BYTES` 8 MiB). Dada una página con más de 16 hojas o de 2 MiB, entonces sus fuentes se cargan igual.
- **A static face of a weight of its own** (500, 600, 800…): registered under `wf_weight_face(family, weight)`, the name a run of
  that weight asks for, besides the 400/700 keys (`tsh_webfont_register_weight`). Fetched only when some rule of the document names
  that weight (`wf_weights_used`: `font-weight`, `--*weight*`, `font:`), so a family listed in nine weights costs the ones in use.
