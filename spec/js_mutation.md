# spec: js_mutation (MutationObserver real)

Vive en `src/js_dom_ext.c` (`JDX_MUTATION_SHIM`) y `src/js_dom.c` (`jd_freeze_mutators`).

## Problema
El `MutationObserver` sintetico nunca observaba nada (llamaba al callback una vez con `[]`).
Frameworks, widgets de consentimiento y cargadores lazy dependen de el.

## Diseno
Todo cambio del documento pasa por 8 nativos sellados de `dom`: `setText`, `appendChild`,
`insertBefore`, `moveChildren`, `removeChild`, `setAttribute`, `removeAttribute`,
`setInnerHtml`. Envolverlos UNA vez es el unico punto de enganche: wrappers, fragmentos,
`innerHTML`, `insertAdjacent*` y custom elements reportan sin tocarse.

**Seguridad:** esos nativos nacen escribibles SOLO durante la instalacion y
`jd_freeze_mutators` los vuelve a sellar (no escribibles, no configurables) incondicionalmente,
incluso si un shim fallo. La pagina nunca puede reemplazar un nativo `dom.*`. Un observer solo
ve mutaciones del propio DOM de la pagina: sin capacidad nueva, sin fuga.

## Contrato
- **Dado** un observer con `childList`/`attributes`/`characterData` (+ `subtree`,
  `attributeFilter`, `attributeOldValue`, `characterDataOldValue`), **cuando** el DOM cambia,
  **entonces** recibe `MutationRecord`s en orden, entregados en UNA microtarea
  (`js_pump_jobs`), con `target`, `addedNodes`, `removedNodes`, `previousSibling`,
  `nextSibling`, `attributeName`, `oldValue` (null salvo que se pida).
- Sin mutaciones no hay callback. `disconnect()` descarta pendientes. `takeRecords()` vacia la cola.
- Mover un nodo entre padres emite el retiro del padre viejo y la insercion en el nuevo.
- `observe` sin `childList`/`attributes`/`characterData` lanza `TypeError`.
- Cotas: 4096 observers vivos, 8192 registros en cola por observer, recorrido de ancestros 100000.
- Sin observers vivos los nativos envueltos son una indireccion (costo ~cero).

## El analizador también inserta nodos (tanda 157)
El documento se analiza entero antes del primer script, así que un observer registrado por un script nunca oía las
inserciones del analizador posteriores a él: `appleid.apple.com` lee así su configuración (página en blanco) y todo
content script de `document_start` depende de ello. `__parserTo(h, n)` (`JDX_MUTATION_SHIM`), que llama
`child_parser_reaches` antes de cada script clásico del documento y al terminar el análisis, anuncia lo que el
analizador habría insertado desde el anterior.
- **Dado** un observer con `childList` registrado por el script *k*, **cuando** va a correr el script *k+1* (o acaban
  los síncronos), **entonces** ya recibió un registro por cada elemento, texto y comentario que hay entre los dos, en
  orden de documento, con `target` = su padre, un solo `addedNodes`, `nextSibling` null.
- Un nodo ya analizado cuando el observer se registró no se anuncia; tampoco lo creado por un script (su handle es
  posterior a los `n` del análisis: llega por la vía normal) ni lo que ya no está en el documento.
- Un content script de `document_start` ve llegar `<head>`, `<body>` y todo lo demás.
- Sin observers con `childList` no se recorre nada. Se entrega por tramos de 4096 registros.

## Fuera de alcance
Lo que el analizador aún no insertó sigue siendo visible para `querySelector`;

`attributeNamespace`, `MutationRecord` como clase instanciable, observar `shadowRoot` aparte.
