# Spec: `css_gradient`

## 1. Purpose

Single owner of gradient/background-image value expansion, extracted from
`css.c`. Pure, bounded, fail-closed. Second cut of cascade decomposition.

## 2. Contract

```c
int cg_expand_bg_image(const char *val, css_decl *dst, int cap,
                       char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap);
int cg_expand_background(const char *val, css_decl *dst, int cap,
                         char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap);
```

- Accepts `linear-`/`conic-`/`radial-gradient` with >=2 stops, single `url()`,
  `none`, `transparent`.
- Drops whole declaration on unbalanced parens, <2 stops, malformed url,
  multi-layer junk. Never fetches.
- `background` shorthand resets color+image layers per CSS Backgrounds 3 3.10.

## 3. Semantics

- Given `linear-gradient(red, blue)`, when expanded, then gradient group emits
  angle+stops, image reset.
- Given `url(x)` alone, when expanded, then image pool index, gradient reset.
- Given junk gradient, when expanded, then declaration dropped (0).

## 3b. Radial geometry (2026-10-20)

`radial-gradient([<shape> || <size>] [at <position>]?, <stops>)` (CSS Images 3 3.2), parsed by
the pure `cg_parse_radial_prelude`. Until now the prelude was consumed and thrown away (always a
centred circle of radius min(w,h)/2) and a size written as lengths made the WHOLE gradient fail.

- shape: `circle` | `ellipse`. Default ellipse; a circle takes one length, an ellipse two.
- size: `closest-side`, `farthest-side`, `closest-corner`, `farthest-corner` (default), or
  explicit `<length-percentage>{1,2}` (a percentage is of the box width / height).
- position: `at <x> [<y>]` with `left|center|right|top|bottom` and `<length-percentage>`;
  default `50% 50%`. One value centres the other axis.
- Encoding of every length (`cx`,`cy`,`rx`,`ry`): `>= 0` is per-mille of the box width/height
  (so `87.46%` is 875); `< 0` is `-(px) - 1`. `CG_LEN_UNSET` means "not given".
- A prelude that is neither a keyword nor a length list fails closed (the gradient is dropped,
  as before); out-of-range or negative radii fail closed.

Dado `radial-gradient(141.53% 114.68% at 87.46% 55.27%, #9a7cff 36.75%, #0e0aa200)`, entonces
rx = 1415 per-mille of the width, ry = 1147 of the height, centre (875, 553), and the stops parse.

**Centro fuera de la caja (tanda 158).** La posición admite negativos (`at 90% -8%`); un radio no.
Codificación en `css_gradient.h` (`CG_NEG_PM`, `CG_NEG_PX`), validada al cruzar el IPC. El color de
`background` es el de la **última** capa de la lista y se pinta bajo el gradiente de la primera,
que puede ser translúcido (Backgrounds 3 §3.10).

## 3b. Color interpolation method (CSS Images 4 §3.1, CSS Color 4 §12) — 2026-11-23

`<color-interpolation-method>` = `in <rectangular-color-space>` | `in <polar-color-space>
[shorter|longer|increasing|decreasing hue]` may appear in the FIRST argument of a linear,
radial or conic gradient, before or after the direction/shape/`from` prelude:
`linear-gradient(to bottom right in oklab, ...)`, `linear-gradient(in oklch, ...)`.

Why: Tailwind v4 writes EVERY `bg-linear-*`/`bg-gradient-*` utility as `--tw-gradient-position:
to <dir> in oklab`. The parser treated the argument as a broken direction and dropped the whole
gradient: Hugging Face's Spaces cards (purple/indigo) painted as white text on white.

- Accepted spaces: `srgb`, `srgb-linear`, `display-p3`, `a98-rgb`, `prophoto-rgb`, `rec2020`,
  `lab`, `oklab`, `xyz`, `xyz-d50`, `xyz-d65` (rectangular); `hsl`, `hwb`, `lch`, `oklch`
  (polar, optionally followed by a hue method and the word `hue`).
- An unknown space, a hue method on a rectangular space, or `in` with nothing after it drops the
  gradient (fail closed, as Firefox).
- The method is consumed and the stops are interpolated in sRGB, as before. Approximation: an
  `oklab` ramp between two saturated colors is slightly brighter at its midpoint than sRGB.

Dado `linear-gradient(to bottom right in oklab, red, blue)`, entonces ángulo 135 y 2 paradas.
Dado `linear-gradient(in oklch longer hue, red, blue)`, entonces ángulo 180 y 2 paradas.
Dado `linear-gradient(to right in bogus, red, blue)`, entonces se descarta.

## 4. Security guarantees

- No IO. Bounded `CSS_TOK_MAX`, `CSS_URL_MAX`, `CSS_GRAD_STOPS_MAX`.
- Fail closed on truncation, overrun, NULL.

## 5. Out of scope

- Fetch decision (downstream `render_doc`, gated `caps.images`).
- Repeating gradients (dropped, same as before).

## Tanda 160

- Up to `CSS_GRAD_STOPS_MAX` = 8 stops; the ones after are dropped. A gradient text run carries four.
- Positions are settled at parse time (`settle_positions`, CSS Images 3 §3.4.3): first 0, last 100 %, none goes back, the
  missing ones evenly between their neighbours. When every stop lacks one they stay -1 (evenly spaced).
- `conic-gradient(from <angle> at <position>, …)`: `deg`, `grad`, `rad`, `turn` and a bare 0, and its centre in
  `bg_rad_cx/cy`. The painter writes the visible pixels from a table of colours (`bui_paint_conic`): the fan of sectors it
  replaces showed its seams. Compared with Firefox in `examples/conic-and-aspect.html`.
