# box_hit (`bh_`) — el elemento bajo el puntero cuando no hay texto (tanda 114, 2026-12-01)

## Problema

El hit-test de la ventana (`hit_text_frags`) solo encuentra FRAGMENTOS DE TEXTO. Un elemento sin
texto —la casilla de hCaptcha (`<div id=checkbox role=checkbox>` con borde), un interruptor, un
botón-icono hecho con `background-image`, el hueco de una tarjeta— no recibía el clic: no había
nodo y no se despachaba nada. Firefox despacha al elemento más interno cuya caja contiene el punto.

## Contrato

```c
typedef struct bh_rect { double x, y, w, h; dom_node_id node; int layer; } bh_rect;
dom_node_id bh_pick(const bh_rect *r, size_t n, double px, double py);
```

Puro, sin I/O. `r[i]` es la caja (border box) ya colocada de un elemento, en las coordenadas del
punto; `layer` es su orden de pintado relativo (-1 posicionada con `z-index` negativo, 0 en flujo,
1 posicionada). El orden del arreglo es el orden de pintado dentro de la misma capa.

### Dado-Cuando-Entonces

- **Dado** cajas anidadas que contienen el punto **entonces** gana la de MENOR área (la más
  interna). Un contenedor nunca le roba el clic a su hijo.
- **Dado** el árbol de cajas (`bh_pick_tree`), **cuando** un hijo desborda a un padre más estrecho
  **entonces** gana el hijo aunque su área sea mayor: una caja nunca pierde contra su ancestro.
- **Dado** dos cajas de igual área **entonces** gana la de capa mayor y, a igual capa, la que
  aparece después (pinta encima).
- **Dado** el punto sobre el borde izquierdo/superior **entonces** está dentro; sobre el
  derecho/inferior, fuera (intervalo semiabierto, como el pintor).
- **Dado** una caja de ancho o alto ≤ 0, no finita, o con `node == DOM_NODE_NONE` **entonces** se
  ignora. Sin candidatos ⇒ `DOM_NODE_NONE`. `r == NULL` ⇒ `DOM_NODE_NONE`.

## Uso

`frag_at_point` (ventana) y `frame_node_at` (dentro de un iframe) llaman a `bh_pick` solo cuando
el hit-test de texto no encontró nada; las cajas salen del MISMO layout que se pintó (las que lee
`geom_from_layout`), sin las ocultas (`bt_box_hidden`) ni las de `pointer-events: none`.

## Garantías

- Ninguna capacidad nueva: el clic ya se despachaba a nodos con texto; ahora también a nodos sin
  texto. Lo que la página recibe es el mismo evento sintético de siempre.
- Recorrido lineal acotado por `n`; sin asignación.

## Fuera de alcance

- Un descendiente con `z-index` negativo que pinta bajo el fondo de su ancestro sin contexto propio.

## Cajas transformadas (2026-12-20)

Medido en reddit: el modal de login es `position:fixed; top:50%; transform:translateY(-50%)`; el
pintor lo dibujaba subido 240 px y el hit-test usaba el rect sin transformar, así que un clic en el
campo de usuario caía en el botón «Continue with Phone Number».

- **Una sola matriz:** `positioned_matrix` (`gui/bui_xform.c`) compone las transformaciones que
  `paint_positioned_one` aplica a una caja posicionada (las de sus ancestros, luego la suya si forma
  grupo). El pintor, el hit-test y la geometría la leen.
- **Hit-test:** el punto se lleva al espacio sin transformar de la caja (`positioned_unproject`,
  matriz inversa) antes de probar su sub-maquetación, su oclusión y la caja misma. Una caja con
  matriz no invertible no recibe clics (no se pinta).
- **Cajas sin texto (`bh_rect`):** se proyectan hacia delante y se usa su caja envolvente.
- **Geometría (`getBoundingClientRect`, `spec/js_geom.md`):** cada rect que añade una caja
  posicionada transformada (la caja y su contenido) se lleva por la misma matriz (CSSOM View 6.1).
  La página dirige su propio hit-testing con esos números.

## Una imagen tapada no recibe la pulsación (tanda 157)

- **Dado** una `<img>` de fondo y una caja pintada por encima (otra capa, o una caja con fondo dentro de la
  sub-maquetación de una caja posicionada), **cuando** se pulsa sobre la segunda, **entonces** la imagen no es
  el destino: lo es lo que está encima (`surface_at`, `sublayout_occludes`, `guard_picture` en `gui/bui_hit.c`).
- Una caja con `pointer-events:none` no tapa ni recibe.
- Causa medida: en login.live.com y discord.com/login el campo no tomaba el foco porque lo ganaba el fondo.
- Ejemplo: `examples/login-card.html`.

## Gana la caja pintada encima (tanda 160)

`make hitparity` halló que un ítem de rejilla con margen negativo pintado sobre su vecino perdía el clic
porque el vecino era más estrecho. Con el nivel de cada caja (`level`: 0 en flujo; su `z-index`, uno más
desde 0, si está posicionada), `bh_pick_rect` ya no mira áreas:

- un descendiente gana a su ancestro;
- dos ramas comparan el nivel que alcanza cada una bajo su ancestro común; a igual nivel, la posterior.

Sin `level` se conserva la regla del área (no hay árbol que consultar).

## La forma pintada (tanda 160)

- `shape_misses`: el punto se lleva al espacio de la caja (`flow_unproject`) y se prueba contra su
  rectángulo, sus radios (`hs_holds`) y su `clip-path` (`csh_text_holds`).
- `clipped_away`: también las de cada ancestro que recorta (`overflow` o `clip-path`). Vale para cajas, texto
  e imágenes: un texto recortado no se pulsa.
- **Fondo vacío:** un clic donde no hay ninguna caja va a la página (`DOM_NODE_PAGE`); el worker responde con
  `body`/`html` o el bloque sin caja que esté ahí. Antes la página no recibía el evento.

## Un botón se pulsa en toda su cara (tanda 166)

`frag_at_point` devolvía la caja solo cuando había texto debajo: pulsar el relleno de un `<button>` con estilo no
enviaba el formulario. Sin texto, la caja es la de `box_rect_at`. Fuera del botón y con `type=button` no se envía nada.
