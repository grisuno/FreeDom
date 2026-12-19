# js_range — `Range`, `StaticRange` y `Selection` (DOM Standard §5, Selection API)

Módulo `js_range` (`jrg_`): shim de host evaluado con `jn_host_eval`. Sin capacidad nueva: todo pasa por los
mutadores ya gateados de `dom.c`. Antes `createRange()` era un objeto suelto con métodos vacíos.

## Contrato

- **Dado** un `Range`, **cuando** se fija un extremo, **entonces** se valida (`IndexSizeError` si el desplazamiento
  excede la longitud, `InvalidNodeTypeError` en un doctype) y el otro extremo se arrastra si quedaría al revés o en
  otro árbol (§5.5 *set the start or end*).
- `cloneContents`/`extractContents`/`deleteContents` siguen §5.5: nodos parcialmente contenidos se clonan en hondo
  por su lado; el rango mutado queda colapsado.
- `createContextualFragment(html)` mueve **todos** los nodos del resultado, texto de primer nivel incluido. La versión
  anterior recorría `firstElementChild` y tiraba el texto: Google, que inserta sus sugerencias así
  (`gato<b>s persa</b>`), mostraba solo la terminación en negrita.
- `Selection` es una por documento, con un solo rango (como todo navegador salvo Firefox con Ctrl); cada cambio
  encola `selectionchange`.
- **Edición** (`__ceKey`): una tecla sobre un `contenteditable` enfocado edita en la selección con
  `beforeinput`/`input`; sin selección dentro del elemento, al final.

## Fuera de alcance

- Los extremos no se reajustan cuando otro código muta el árbol: se acotan al leerlos.
- Geometría: `getBoundingClientRect` es la unión de las cajas de los elementos que toca (el worker no mide glifos).
