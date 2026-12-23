# `js_collection` (`jcl_`) — `HTMLCollection`

`children`, `getElementsByTagName`/`ClassName`, `document.forms`/`images`/`links`/`scripts` devolvían un
`Array`: sin `item()`, sin acceso por nombre (`document.forms.login`), con `Array.isArray` verdadero y
**sin estar vivos**, así que `var c = el.children; while (c.length) c[0].remove()` no terminaba nunca.

## Contrato

- **Dado** cualquiera de esos accesos, **entonces** el valor es un `HTMLCollection` (DOM 4.2.10.2):
  `length`, índices, `item(i)` (o `null`), `namedItem(n)` (por `id` o `name`), iterable; no es un `Array`.
- **Dado** un cambio del árbol, **cuando** se lee la colección ya obtenida, **entonces** lo refleja. Se
  recalcula solo si `dom.mutations()` cambió.
- **Dado** un nombre que no es índice ni miembro, **entonces** `c[nombre]` es `namedItem(nombre)`, o
  `undefined` si no hay ninguno.
- Escribir o borrar un índice no cambia nada. `length` sobre un objeto que no es una colección lanza
  `TypeError`.

Sin capacidades nuevas: lee los mismos nativos validados de `dom`.

## `childNodes` y coste (tanda 158)

- `childNodes` es una `NodeList` viva y siempre el mismo objeto; `length` sale de `dom.childCount` sin construir la lista.
- La colección se reutiliza mientras `dom.mutations()` no cambie: `getElementsByTagName` en un bucle era cuadrático.
