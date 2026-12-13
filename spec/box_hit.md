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

- Oclusión exacta entre ramas posicionadas (un overlay posicionado sobre una caja en flujo más
  pequeña de OTRA rama: gana la más pequeña). Cajas transformadas
  (se usa su rect sin transformar).
