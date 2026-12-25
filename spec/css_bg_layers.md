# css_bg_layers — the layers of a background

`src/css_bg_layers.c` (`cbl_`), on `css_gradient` (one image) and `css.c` (one layer's geometry).

Two layers are painted (CSS Backgrounds 3 section 2.4): the first that names an image the engine draws and
the next one that can share the slots with it. There is one set of gradient slots, so two gradients keep the
first. Everything else is dropped, never guessed.

| First, second | Painted, back to front |
| :-- | :-- |
| url, url | colour, second, first |
| gradient, url | colour, url, gradient |
| url, gradient | colour, gradient, url |
| none, url | colour, url, with the second geometry |

- **Geometry**: `background-size`, `-position` and `-repeat` give each layer its own item. One item is for
  every layer, so `P_BG2_SIZE_N`/`P_BG2_POS_N` tell how many the winning declaration has; `cbl_resolve` settles
  it and `pv_box_def.bg2_geo` carries it over the wire.
- **The shorthand** sets both layers. The colour is the final item's.
- **A single layer clears the second one** (`P_BG_IMAGE_URL2` = none), also over a lower rule's.
- **An unquoted url** ends at the first `)` that is not escaped, and an escaped character is that character.

Out of scope: a third layer, two gradients, the size of a gradient that is not tiled.

Given `background-image: url(a), url(b); background-size: 67px, contain`, when it is painted, then `a` is 67px
wide and `b` is contained. Example compared with Firefox: `examples/bg-layers.html`.
