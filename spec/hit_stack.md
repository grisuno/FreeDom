# `hit_stack` (`hs_`) — `document.elementFromPoint` / `elementsFromPoint`

CSSOM View §5: el elemento que un clic en ese punto alcanzaría. Era un stub que devolvía `null`:
Dark Reader concluía que toda página ya era oscura, y los menús, arrastres y *tooltips* que buscan
qué hay debajo del puntero no encontraban nada.

## Contrato
- Entrada: elementos en orden de árbol con su caja colocada (la de `js_geom`) y lo que decide su apilado
  (`position`, `z-index`, contexto, `overflow`, `pointer-events`, `visibility`). Salida: los que contienen
  el punto, de arriba abajo. Pura, sin DOM ni red.
- Coordenadas del viewport; fuera de él, o sin geometría (host que no es allow∩js) ⇒ `null` / `[]`.
- Antes de la primera maquetación ⇒ `body` y la raíz (un navegador maquetaría en ese momento; decir
  «nada» hacía concluir a Dark Reader que la página ya era oscura).
- Un punto dentro del viewport sobre ninguna caja ⇒ el elemento raíz.
- Un nodo de un árbol de sombra se entrega como su anfitrión.

| Dado | Entonces |
| :-- | :-- |
| un hijo dentro de su padre | primero el hijo |
| dos hermanos en flujo solapados | primero el posterior |
| un hermano anterior con `position:relative` | gana al posterior en flujo |
| `z-index:-1` | bajo el contenido en flujo de su contexto, sobre el fondo de éste |
| `z:auto` posicionado con un descendiente `z:5` | ese descendiente compite en el contexto de fuera |
| `z:9` dentro de un contexto `z:1` | bajo un `z:2` de fuera |
| `pointer-events:none` / `visibility:hidden` | se salta; un hijo que lo restaura cuenta |
| caja que sale del `overflow` de un ancestro | no cuenta donde está recortada; una `fixed` sí |

## Cotas
`HS_MAX_ELEMS` elementos por consulta, `HS_MAX_CHAIN` contextos anidados y resultados.

## Fuera de alcance
Recorte por `border-radius`/`clip-path`, `transform` (la geometría ya trae la caja transformada) y
`z-index` de ítems flex/grid sin posicionar.
