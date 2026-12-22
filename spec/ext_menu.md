# ext_menu (`xu_`) — `contextMenus` / `menus` de una extensión

Módulo puro: `include/ext_menu.h`, `src/ext_menu.c`. Guarda los elementos que cada extensión añade al
menú contextual, decide cuáles se ven en un clic y qué recibe `onClicked`. Lo llama `ext_api` (el
estado vive en el padre) y lo pinta el menú de la página (`spec/page_menu.md`).

## Llamadas (`ext_api`, espacio `menus`)

`menus.create(props)`, `menus.update(id, props)`, `menus.remove(id)`, `menus.removeAll()`. Exigen el
permiso `contextMenus` o `menus`. `id` es texto o número entero, y el de `create` lo pone siempre el
worker (la API lo devuelve en el acto). Cambiarlos marca la imagen de almacenamiento (`persist`).

| `props` | Contrato |
| :-- | :-- |
| `title` | obligatorio salvo `separator`; `%s` = lo seleccionado; `&x` pierde el `&`, `&&` es `&` |
| `type` | `normal` (defecto), `checkbox`, `radio`, `separator` |
| `contexts` | lista; defecto `["page"]`. Desconocido ⇒ error |
| `documentUrlPatterns`, `targetUrlPatterns` | *match patterns*; el segundo mira el enlace o la imagen |
| `parentId` | un elemento existente que no sea separador ni descendiente propio |
| `checked`, `enabled`, `visible` | booleanos |

Errores (el mensaje llega a `lastError`/la promesa): id repetido, padre inexistente, id que no existe,
título ausente, contexto o tipo desconocido, más de `XU_MAX_ITEMS`. Un error no cambia nada.

## Qué se ve

Un elemento se ve si `visible`, uno de sus contextos está en el clic, `documentUrlPatterns` casa con
la página y `targetUrlPatterns` con el enlace o la imagen, y su padre se ve. `page` solo cuenta
cuando el clic no cae en enlace, imagen, medio, selección ni campo; `all` casa siempre salvo en el
botón de la barra. Las filas salen en orden de creación, cada hijo detrás de su padre con `depth`+1.
Separadores al principio, al final o repetidos se quitan.

## El clic (`xu_click`)

Se vuelve a comprobar que se ve y está habilitado (la extensión pudo cambiarlo con el menú abierto).
`checkbox` cambia; `radio` se marca y desmarca a sus vecinos contiguos. La respuesta es el `info` de
la API: `menuItemId`, `parentMenuItemId`, `editable`, `pageUrl`, `linkUrl`, `linkText`, `srcUrl`,
`mediaType`, `selectionText`, `checked`, `wasChecked`, `frameId`. El padre concede `activeTab`, como
con el botón, y manda `contextMenus.onClicked(info, tab)` al fondo.

## Persistencia

Con un fondo que no es persistente (MV3, o `persistent:false`) los elementos sobreviven al reinicio,
como en Chrome: registro de área 5 en la imagen de `xa_storage_dump`. Uno persistente los crea en cada
arranque y encontrarlos ya puestos sería un «id repetido». Una versión nueva empieza sin ellos.

## Dado-Cuando-Entonces

- **Dado** un elemento de `link` y otro sin `contexts` **cuando** el clic es en un enlace **entonces**
  solo sale el primero; en el texto de la página, solo el segundo.
- **Dado** `title:"Buscar %s"` y `contexts:["selection"]` **cuando** hay `gato` seleccionado
  **entonces** la fila dice `Buscar gato`.
- **Dado** un `radio` entre tres **cuando** lo elijo **entonces** queda marcado solo ese.
- **Dado** un padre y dos hijos **cuando** borro el padre **entonces** se van los tres.
- **Dado** `targetUrlPatterns:["*://*.example.com/*"]` **cuando** el enlace es de otro sitio
  **entonces** no sale.

Fuera de alcance: `onShown`/`refresh`, iconos por elemento, contextos `tab`, `bookmark`, `tools_menu`.
