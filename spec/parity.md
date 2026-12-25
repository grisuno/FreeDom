# Spec: `parity` — Firefox render parity measurement harness

> Status: DONE — measurement harness operational. See [[freedom-parity-harness]].

## 1. Purpose

Structural divergence measurement of Freedom's PNG output against Firefox 140 ESR
headless. The metric is not pixel-parity (rasterizer and fonts differ), but
structural: does the page have the same content in the same order at the same
approximate positions.

`make parity` renders a corpus of 5 real-page HTML snapshots with both engines
at `--window-size=1000,<freedom_height>`, then runs `pngdiff` to compute three
orthogonal signals composited into a single score.

## 2. Corpus

`tests/parity/pages/` — real-page snapshots plus purpose-built probes, all
self-contained (stylesheets inlined):

| Page | Source | What it exercises |
| :-- | :-- | :-- |
| `slashdot.html` | slashdot.org | Float columns, nested flex/grid in floats, multi-band layout |
| `hackernews.html` | news.ycombinator.com | Simple table-based grid, tight typography |
| `ddg-results.html` | duckduckgo.com | Overflow clipping, flex results, word-wrap |
| `wikipedia.html` | en.wikipedia.org | Long-form article, images, infobox float |
| `jkanime.html` | jkanime.tv | Bootstrap grid, CSS heavy, flex nesting |
| `rem-62.html` | probe | `html{font-size:62.5%}` rebasing `rem` |
| `float-beside.html` | probe | Text flowing BESIDE a float, `float:right` box side |
| `table-fit.html` | probe | Table columns sized by content |
| `ua-metrics.html` | probe | User-agent margins per tag + `line-height: normal` |

**Los probes son deliberadamente más altos que 768 px.** Firefox headless reporta la
altura del *viewport* en páginas cortas, y ahí `h_ratio` —el término dominante del
score— no mide nada.

Un probe aísla **una** divergencia y la vuelve un número. `ua-metrics.html` es el
ejemplo canónico: secciones separadas para divs sin margen, `<p>` **con** margen (la
guarda contra sobre-corregir), listas, filas de tabla, `blockquote` y cajas de línea a
varios tamaños. Entró en 18.94 y quedó en 0.98.

Each page is saved with its stylesheets inlined — the harness never touches the
network (deterministic, Zero Trust).

## 3. pngdiff metrics

`tools/pngdiff.c` (257 lines, pure C, libpng only) computes three signals:

| Metric | What it measures | Why |
| :-- | :-- | :-- |
| `h_ratio` | Freedom height / Firefox height | Single highest-signal scalar: a 4x ratio means collapsed layout |
| `col_mae` | Mean absolute error of column-ink profiles (200-bucket projection) | Detects column collapses, width mis-distribution, giant icons |
| `row_mae` | Mean absolute error of cumulative vertical ink distributions | Detects extra/missing bands, reordered content |

Algorithm: two-pass libpng stream (O(width) memory, never holds a full bitmap).
Pass 1 finds background luminance (modal pixel). Pass 2 accumulates ink profiles
against that background (ink threshold: 24.0 luminance delta).

Composite score: `h_ratio + 10 × col_mae + 10 × row_mae`.

Exit 0 on success, 1 on read/decode failure.

Run directly: `./build/pngdiff freedom.png firefox.png` prints a TSV line:
`h_fd h_ff h_ratio col_mae row_mae score`.

## 4. Make targets

### `make parity`

For each page in the corpus:
1. `./build/freedom --author-css --images --download-png=<out>` — Freedom PNG
2. Extracts `Saved PNG (N px)` height from Freedom output
3. `firefox --headless -profile <tmp> --screenshot <out> --window-size=1000,N` — Firefox PNG (same canvas height)
4. `./build/pngdiff` — compare, emit per-page row
5. Print table sorted by divergence, total composite score
6. Diff against `tests/parity/baseline.tsv` if present

### Viewport truth (2026-09-07): the headless canvas IS the viewport

Both engines render "a 1000px window", but Freedom's headless PNG laid out at
`1000 - 2×24` (image padding) while Firefox headless lays out at the full 1000
(no scrollbar gutter, no window margins in screenshot mode — measured: a 974
container for 26px of body padding). The 48px systematic gap propagated
ABSOLUTELY down every inset chain (slashdot story text 50px too narrow at every
level), exactly the class of harness-lies-about-the-document taught by the
wikipedia-JS lesson (§7.4): never debug the engine against a reference that
renders a different document — or a different WIDTH. `PNG_MARGIN` is now 0:
headless lays out edge to edge at viewport 1000, 1:1 with the reference canvas
(the interactive window keeps its own margins + scrollbar gutter). This already
matches `@media`'s viewport (`ui_render_viewport_w` = 1000), so the change also
removes an internal inconsistency. Re-freezing `layout/` (20 pages, structure
verified identical modulo reflow), `baseline.tsv`, and `wpt/expected.tsv` (28
WPT deltas verified float-free) is part of the change, not an afterthought.

### `make parity-update`

Depends on `parity`. Copies `build/parity/current.tsv` → `tests/parity/baseline.tsv`.

### `make layout-diff`

For each of 20 `examples/*.html`:
1. `./build/freedom --dump-layout --author-css` → `build/layout/<name>.txt`
2. `diff -u` against frozen `tests/parity/layout/<name>.txt`
3. Any diff ⇒ FAIL.

`ui_dump_layout` prints total_h, row geometry (top/h/x_off/bg_w), box rects (bid/x/top/w/h),
positioned boxes, and container table. Deterministic, textual, headless, no Wayland.

### `make layout-update`

Re-freezes `tests/parity/layout/*.txt` from current `examples/*.html`.

## 5. Current baseline (2026-08-08)

| Page | Score |
| :-- | --: |
| ddg-results | 33.62 |
| hackernews | 20.25 |
| jkanime | 54.21 |
| slashdot | 27.64 |
| wikipedia | 47.45 |
| **Total** | **183.17** |

## 6. Verification flow per sub-step (four gates)

1. `make layout-diff` — diff zero on 20 `examples/*.html`
2. `make test` + `make clean && make asan` — clean
3. `make parity` — divergence does not increase for any page
4. `/visual-review` — `--download-png` + Read of a representative page

## 7. Limitations & contract

- Score is relative, not absolute. A lower score means less structural divergence;
  zero is impossible (different rasterizers / font stacks). The measure is useful
  for ranking and for detecting regressions, not for declaring "done."
- Firefox headless requires `-profile` with a writable directory. The harness
  creates a clean temp profile per run in `build/parity/ffprof/`.
- The corpus is static HTML — it tests layout, not fetch/JS/network behaviour.
- `col_mae` and `row_mae` are sensitive to background colour differences (white
  in Freedom vs off-white in Firefox). The modal-luminance background detection
  in pngdiff compensates for this.

## `make geom` — la geometría de los dos motores, lado a lado (2026-08-14)

`make parity` dice **cuánto** difiere una página; no dice **qué** caja se movió.
`make geom PAGE=archivo.html [SEL=selector]` responde eso:

```
make geom PAGE=tests/parity/pages/margin-collapse.html
make geom PAGE=probe.html SEL="section,div,p"
```

Imprime el `--dump-layout` de Freedom y deja en `build/geom/firefox.png` la geometría
que Firefox resuelve para la MISMA página — como texto, no como render: la página se
**copia** (nunca se modifica en el sitio) con un script que reemplaza el `<body>` por el
`getBoundingClientRect()` de cada elemento que matchea `SEL` (por defecto, todo elemento
con clase). Así una diferencia de layout se lee como dos columnas de números en vez de
adivinarse comparando dos capturas.

Es el bucle que cada tanda de paridad corre de verdad: **aislar el caso en una página
chica, medir LOS DOS motores, y recién entonces tocar código.** Las trampas de Firefox
headless documentadas en `parity` valen igual acá (ruta absoluta para `--screenshot`,
`-profile` fresco y `--no-remote` en cada invocación). Todo contra `file://`: sin red,

## `make wpt` — benchmark axis #2: esquinas de la spec (2026-09-06)

`make parity` mide páginas REALES (la función objetivo del trabajo de render);
`make wpt` mide esquinas de la SPEC (el backlog de conformidad): un subconjunto
vendorizado de reftests CSS del WPT (`tests/wpt/`, con su `-ref.html` como fixture
de procedencia), filtrado por doctrina — estáticos o inertes-con-JS-apagado (el
arnés corre Firefox con `javascript.enabled=false`, igual que `parity`) y
autocontenidos (sin URLs remotas, sin Ahem/fuentes custom: `@font-face` se
descarta fail-closed, así que un test con fuentes mediría política, la lección de
wikipedia). Detalle del filtro y procedimiento de actualización en
`tests/wpt/README.md`.

Dos reglas de viewport hacen comparables a las páginas cortas (casi todo WPT,
donde un ratio de alturas mediría la ventana, no el documento):

- Firefox captura a `--window-size=1000,H_FD`: los dos bitmaps comparten canvas.
- `pngdiff` corre SIN su 4.º argumento (scrollHeight): `h_ratio` es 1.0 por
  construcción y el score es divergencia pura de perfiles; `H_FD` vs `FF_REAL`
  viajan como columnas informativas para que un faltante bajo el pliegue siga
  visible.

**Dado** un test WPT estático, **cuando** `make wpt` lo renderiza en los dos
motores, **entonces** PASS es score <= 5.0 y el target falla solo ante divergencia
NUEVA (score > 1.0 sobre `expected.tsv`, o test sin expectativa): un score alto
es un TODO medido, no un gate de release. `make wpt-update` congela
`build/wpt/current.tsv` → `tests/wpt/expected.tsv`.
sin estado que quede atrás.

## `make drops` — gate de descartes del parser (2026-09-11)

`--dump-css-drops` (`spec/css_drops.md`) es la otra mitad del diagnóstico: `parity`
dice cuánto difiere una página, `drops` dice qué declaraciones el parser tiró para
llegar ahí. Un `bad-value` nuevo en una página del corpus es la clase cara de bug
(la propiedad existe en todo inventario por nombre y la declaración se pierde
igual), así que es un gate, no un reporte:

- `make drops` vuelca `--dump-css-drops` de cada página de `PARITY_PAGES` y hace
  `diff -u` contra `tests/parity/drops/<page>.txt`. Cualquier diff ⇒ FAIL.
- `make drops-update` re-congela (solo con descarte justificado, igual que
  `layout-update`).

## Perfil trusted (contraste contra allowed hosts)

El corpus ya renderiza con `--author-css --images`, que es exactamente lo que la
doctrina trusted-host (`allow ∩ js ⇒ CSS de autor e imágenes efectivos`) enciende
para un host de `config/allow.conf`. Corpus cubierto por la allowlist:
`slashdot.org`, `news.ycombinator.com` (hackernews), `duckduckgo.com`,
`wikipedia.org`, `jkanime.net`. JS sigue apagado en ambos lados aunque el host
sea trusted: con JS los dos motores miden documentos distintos (lección
wikipedia-navbox, §7.4 de CLAUDE.md) y el número dejaría de calificar el layout.

## Snapshots de sitios reales: `make parity-snapshot URL=… NAME=…` (2026-09-29)

`tools/snapshot.py` congela una página viva en `tests/parity/pages/NAME.html`: inlinea
las hojas `<link rel=stylesheet>` **y su cadena de `@import`** (resuelta contra la URL de
cada hoja; una condición de medios del import se vuelve `@media`), y quita los
`<script>`. Sin los `@import` el snapshot mide un documento distinto al real: la paleta
entera de lobste.rs vive en un `@import`. Primer sitio del allow∩js congelado:
`lobsters` (42.60 → 1.44 en la tanda 32).


## Alto del documento de referencia: ventana de 1080 y contenido corto (2026-10-15)

Dos correcciones del ARNÉS, ninguna del motor (misma lección que la tanda 20):

- **El probe de alto corre a 1000×1080.** Freedom resuelve `vh` contra el 1080
  normalizado (doctrina anti-fp); Firefox, con `--window-size=1000`, usa ~768. Todo
  `height:100vh` puntuaba la política: old.reddit pasó de 16.90 a **0.70** sin tocar
  el motor. SOLO el probe toma la altura (`PARITY_WINDOW`): con alto, `--screenshot`
  se recorta al viewport (verificado: 1000×1080 para una página de 1835 px), así que
  la captura de perfiles y `make geom` siguen solo-ancho. Residual: los perfiles de
  una página con `vh` se comparan a ~768.
- **Un documento más corto que la ventana mide su contenido, no la ventana.**
  `scrollHeight` nunca baja del viewport; cuando no lo excede, el probe toma la
  extensión real (el `bottom` más bajo de los elementos), que es lo que hace Freedom
  al dimensionar el lienzo por la caja más baja.
- **Corpus del allowlist (`site-*`)**: los sitios de `allow.conf` congelados con
  `make parity-snapshot` entran al corpus (antes vivían en un scratchpad y se
  perdieron). `exploit.in` se excluye (sirve un captcha), y `antjs.org` es un SPA vacío
  sin JS.

## Tanda 45 — probe de altura fijo

El lienzo de bits del probe (`tools/ffgeom.py`) se fija con `position:fixed` en
(0,0): en páginas cuyo `<body>` es flex/alto 100 % (justpaste, lobsters) quedaba
desplazado, el decodificador fallaba y el arnés caía en silencio a la captura de
1000×768. La captura sigue sin alto explícito (con alto, Firefox captura solo el
viewport).

## Tanda 51 — una sola fuente de verdad para lo que muestra el README

- **Problema medido:** el snapshot de Slashdot del corpus era del 8 de agosto; el sitio se
  rediseñó y el GUI cargaba otra página. Las imágenes del README (y su puntaje 5.61) mostraban
  un documento más simple que el que el usuario ve. El benchmark y el GUI usan el MISMO motor y
  las mismas capacidades (`--as-gui`, verificado: el PNG headless de slashdot coincide con la
  captura del GUI bajo weston); lo que divergía era el DOCUMENTO.
- Todo snapshot lleva su origen: `<!-- freedom-snapshot url=… date=YYYY-MM-DD -->`
  (`tools/snapshot.py`). `tests/parity/live.tsv` lista (nombre, URL) de las páginas que el
  README muestra; `make parity-refresh` las vuelve a congelar y `make parity-age` avisa de las
  de más de `SNAP_MAX_DAYS` (30) días. Los snapshots anteriores a la marca figuran `unstamped`
  y se re-congelan cuando importan.
- Límites que siguen siendo política y no se esconden: el benchmark corre sin JS y sin
  terceros en los dos motores; el GUI ejecuta JS para hosts de `js.conf`.

## Timing: render hasta idle, en la GUI real (`make fbench`, 2026-10-24)

`make fbench` mide tambien CUANTO TARDA cada navegador desde "navegar" hasta "pintado y quieto", para las
paginas del README (o las que se nombren). No es la medicion headless: la que importa es la que siente el
usuario, asi que Freedom se mide en su ventana.

- **Freedom** (`tools/guitime.py`): el binario de la GUI dentro de un weston anidado (Xvfb + weston, render
  `pixman`), cargando la pagina por el MISMO `do_load`/render/pintado que una sesion de usuario. Lo unico
  anadido es `FREEDOM_GUI_TIMING=<archivo>`: cuando la pagina esta cargada, sin trabajo en segundo plano ni
  tick de JS pendiente, y no se pinto ningun cuadro nuevo en 150 ms, la ventana escribe
  `{"ms": ultimo pintado - peticion de navegacion}` y sale (`FREEDOM_GUI_EXIT_AT_IDLE`). Los despertares del
  propio medidor no repintan (alterarian lo medido). Politica de corpus: `FREEDOM_AS_HOST=corpus.test` con
  `tests/parity/hosts` (confianza de presentacion, JS apagado) y un perfil temporal, para que las
  preferencias del usuario no entren en la medida. Sin Xvfb/weston la herramienta lo dice y sale con 2:
  jamas sustituye por una medicion headless.
- **Firefox** (`tools/fftime.py`): por geckodriver con la misma politica (JS fuera, red muerta) y el mismo
  viewport; la mediana de `max(loadEventEnd, first-contentful-paint)` de su propia Performance Timeline. Con el
  JS de pagina apagado WebDriver no puede ejecutar scripts asincronos, solo sincronos, por eso se lee la linea
  de tiempo del navegador. Es una COTA INFERIOR del idle real de Firefox (no ve repintados posteriores como
  la decodificacion de imagenes), asi que la comparacion nunca favorece a Freedom.
- Mediana de 3 por pagina; una pasada previa sin cronometrar (cache de fuentes y configuracion, como un
  usuario que vuelve). `make timing-update` congela `tests/parity/timing-baseline.tsv`; `fbench` imprime la
  diferencia contra esa base y reescribe la tabla del README entre `<!-- fbench-timing:begin/end -->`.
- `FREEDOM_JS_PROFILE=1` imprime ademas, por etapa, el tiempo del worker (`tab-profile ...`) y de la GUI
  (`gui-profile layout_doc/position_doc/paint(total)`), para saber que optimizar.

Primera medicion (mediana de 3, ms, Freedom GUI / Firefox): Hacker News 113 / 26, Wikipedia 539 / 90, GitHub
1473 / 127. Tras las optimizaciones de esta tanda (ver `spec/page_view.md`): Wikipedia 539 -> ~360.

## Published score and gate (tanda 160)

- `make parity-publish` writes `docs/PARITY.md`: version, **number of pages**, total, mean, median, worst page and the
  Firefox it was measured with, then every page. A total without its corpus size says nothing: the corpus grows.
- `make parity-ab BASE=<commit>` builds BASE in a scratch worktree and scores both builds on the same machine. A page
  that got worse by more than 0.50, a page that no longer renders, or a total 2 % worse ⇒ exit 1. CI runs this one:
  scores move between machines (fonts, Firefox version), the difference between two builds on one machine does not.
- `make parity-gate` does the same against the frozen `tests/parity/baseline.tsv`.
- A page that got worse because it became more correct (measured with `make geom`) goes to
  `tests/parity/accepted.tsv` with its score and the reason; the gate itself is not loosened.
- `make hitparity` (`spec/hit_parity.md`) is the other half: same pixels, same event target.

### Cambio de métrica (tanda 160)

`pngdiff` compara los perfiles de tinta solo hasta el alto real de cada imagen; antes contaba también el relleno
bajo la más corta. Los totales anteriores a `docs/PARITY.md` no son comparables con los nuevos.
