# Paridad de eventos: `make hitparity`

`make parity` compara lo que se ve. Esto compara **a quién le llega un clic**: pixel idéntico y evento
equivocado es una página rota (tanda 139: el modal de reddit).

- Cada página de `tests/hit/pages/` se abre en la **ventana real** (weston anidado) y recibe 108 pulsaciones
  reales (`xdotool`) en rejilla; la página anota el destino más interno (`composedPath()[0]`). La misma página
  en Firefox, al mismo viewport, responde `elementFromPoint` ahí, a través de shadow roots.
- Además la página responde `elementFromPoint` en una rejilla de 24 px (1 218 puntos), comparada igual.
- Un punto vale si Firefox nombra ese elemento a ≤ 2 px: el borde de una letra no es un fallo.
- Una página pasa con ≥ 99 % en las dos medidas y ≥ 80 % de los clics recibidos (el resto cae fuera de la
  ventana). Falta de `xdotool`/`geckodriver` ⇒ salida 2, nunca un verde falso.
- `make hitparity V=1` nombra cada punto distinto; `PAGES=ruta.html` añade una página cualquiera.

| Página | Qué cubre | Al empezar | Tanda 160 |
| :-- | :-- | :-- | :-- |
| `transforms` | rotación, escala, `skew`, anidadas, en flujo y posicionadas | 60/67 · 1068/1218 | 108/108 · 1218/1218 |
| `shadow` | shadow DOM, slots, huecos vacíos, overlay | 65/84 · 1116/1218 | 108/108 · 1218/1218 |
| `stacking` | z-index, sticky, fixed, radios, `clip-path`, `overflow`, rejilla solapada, texto partido | 76/77 · 1194/1218 | 99/99 · 1218/1218 |

El corpus está en `corpus.test`, un host que solo existe para la prueba (`tests/hit/hosts`).
