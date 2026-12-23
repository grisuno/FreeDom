# Especificación: `dom`

> Puente Hito 2 → Hito 3 — Índice DOM consultable. Estado: **VERDE (solo lectura)**.
> Metodología: SDD + TDD. Esta spec es el contrato; `tests/test_dom.c` (11 tests) pasa con
> ASan/UBSan limpio. Backend: capa de índices sobre Lexbor (Hito 2). Pendiente: mutación.

## 1. Propósito

`dom` convierte el árbol inerte de `html_parse` (Hito 2) en un **índice consultable** de nodos
**direccionables por entero**, con búsquedas O(1) por `id`/`tag`/`class` y primitivas de **orden
de documento** aptas para búsqueda binaria. Es el sustrato que el bridge JS del Hito 3 expondrá
a los scripts (DOM bindings de solo lectura) y la base sobre la que motores de UI/frameworks
(React, Astro, Qwik, etc.) operan: el navegador **no** implementa Virtual DOM, hidratación,
resumability ni islas — esos patrones se escriben en JavaScript y corren sobre esta API. Lo que
este módulo garantiza es que esa API sea **rápida**.

> **Actualización Hito 20b/20c:** el índice soporta **mutación y construcción acotadas y memory-safe**
> para JS vivo: texto/título (20b) y `createElement`/`appendChild`/`removeChild`/`setAttribute` (20c).
> Invariante clave: los hijos removidos se **detachan** (`lxb_dom_node_remove`), **nunca** se
> destruyen → ningún handle del índice queda colgando (cero UAF, verificado con stress ASan). El índice
> **crece** para los nodos nuevos (handle consultable; `setAttribute('id'/'class')` re-indexa lookups).
> `append` rechaza ciclos. El setter de `innerHTML` re-parsea el fragmento (detach-nunca-free);
> el **getter** (2026-07-11) serializa los HIJOS del nodo con `lxb_html_serialize_deep_cb` a un
> buffer del llamante, **acotado** a `DOM_INNER_HTML_MAX` (1 MiB — por encima falla cerrado con
> `DOM_ERR_OOM`, nunca una asignación sin tope sobre contenido hostil). Eventos interactivos y
> timers reales siguen fuera de alcance.

La entrega original era **solo lectura**. La mutación (appendChild/removeChild/setAttribute con
mantenimiento incremental de índices) queda para un hito posterior.

## 2. Decisión de estructura

Capa de índices **sobre Lexbor** (no una arena propia): se reusa el parseo HTML5 tolerante ya
auditado (Hito 2: 14 tests + fuzzing) y se le añade una capa de aceleración propia. El árbol
base lo sigue poseyendo `hp_document`; `dom_index` solo guarda referencias y estructuras de
índice. Por eso **`doc` debe sobrevivir al `dom_index`**.

Tras el parseo, en una pasada en **orden de documento**, se construye:

- `nodes[]` — arena `dom_node_id (entero) -> nodo de elemento`. Cache-friendly, sin punteros
  expuestos. Los ids se asignan en orden de documento.
- `by_id` — hash `id -> dom_node_id` (O(1) `getElementById`). Coincidencia **sensible a
  mayúsculas** (HTML5).
- `by_tag` — hash `nombre-de-tag (minúsculas) -> lista de dom_node_id`.
- `by_class` — hash `clase (sensible a mayúsculas) -> lista de dom_node_id`.
- Mapa inverso `puntero-de-nodo -> dom_node_id` para resolver la navegación.

Como la pasada es en orden de documento, **cada lista de `by_tag`/`by_class` queda ordenada
ascendentemente por `dom_node_id`** ⇒ es binary-searchable (p. ej. "primer elemento de la clase
X después de la posición P" es una búsqueda binaria).

### El rol de la búsqueda binaria
Un árbol DOM no está ordenado, así que las búsquedas por clave (`id`/`tag`/`class`) usan **hash
O(1)**, no búsqueda binaria. La búsqueda binaria aplica al **orden de documento**: numerando
cada nodo con un entero monótono, "¿A va antes que B?" es una comparación de enteros y los
conjuntos de resultados (listas ordenadas) admiten búsqueda binaria por posición.

## 3. Garantías de seguridad

1. **Inerte y de solo lectura.** No ejecuta scripts ni muta el árbol; las consultas son puras
   lecturas. El saneo (strip de `<script>`/`on*`) ya lo aplicó `html_parse`.
2. **Recorrido sin recursión.** La construcción y la navegación son iterativas (punteros
   hijo/hermano/padre): el anidamiento profundo de un atacante no desborda la pila.
3. **Acotado.** El índice es lineal en el número de nodos; sin crecimiento ilimitado más allá
   del documento ya acotado por `html_parse` (`max_bytes`).
4. **Memoria.** `dom_index` tiene dueño único; `dom_free` es idempotente / seguro con `NULL`.
   No posee el árbol Lexbor (lo posee `hp_document`). Objetivo: `valgrind` y ASan/UBSan limpios.
5. **Punteros prestados.** `dom_tag_name`/`dom_get_attribute` devuelven memoria **prestada**,
   válida mientras vivan `idx` y `doc`; el llamante no la libera.

## 4. Contrato de la API

Definida en `include/dom.h`. Tipos opacos: `dom_index`. Identificador de nodo: `dom_node_id`
(entero); el centinela de "ninguno" es `DOM_NODE_NONE`.

```c
typedef uint32_t dom_node_id;
#define DOM_NODE_NONE ((dom_node_id)0xFFFFFFFFu)

dom_status dom_build(const hp_document *doc, dom_index **out);
void       dom_free(dom_index *idx);

size_t      dom_node_count(const dom_index *idx);

/* Lookups por clave. */
dom_node_id dom_get_element_by_id(const dom_index *idx, const char *id);
size_t      dom_get_by_tag(const dom_index *idx, const char *tag,
                           dom_node_id *out, size_t cap);
size_t      dom_get_by_class(const dom_index *idx, const char *cls,
                             dom_node_id *out, size_t cap);

/* Orden de documento (binary-search friendly). */
size_t      dom_document_position(const dom_index *idx, dom_node_id node);
int         dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b);
dom_node_id dom_node_at(const dom_index *idx, size_t position);

/* Navegacion (solo elementos; DOM_NODE_NONE en los limites). */
dom_node_id dom_parent(const dom_index *idx, dom_node_id node);
dom_node_id dom_first_child(const dom_index *idx, dom_node_id node);
dom_node_id dom_next_sibling(const dom_index *idx, dom_node_id node);

/* Lecturas (memoria prestada). */
const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len);
const char *dom_get_attribute(const dom_index *idx, dom_node_id node,
                              const char *name, size_t *len);
const char *dom_text_content(const dom_index *idx, dom_node_id node, size_t *len);
const char *dom_document_title(const dom_index *idx, size_t *len);

/* Mutación (Hito 20b — JS vivo). Memory-safe: los hijos removidos se DETACHAN
 * (lxb_dom_node_remove, nunca destroy), así un handle del índice a un nodo removido
 * sigue siendo un puntero válido (sale del árbol renderizado, no se libera). */
dom_status dom_set_text_content(dom_index *idx, dom_node_id node,
                                const char *text, size_t len);
dom_status dom_set_document_title(dom_index *idx, const char *text, size_t len);

/* Construcción (Hito 20c). Agregar nodos es memory-safe (nunca libera). El índice
 * CRECE: un nodo nuevo recibe un handle consultable; precedes/position no se
 * recomputan para él. append rechaza ciclos (child ancestro de parent). */
dom_status dom_create_element(dom_index *idx, const char *tag, dom_node_id *out_id);
dom_status dom_append_child(dom_index *idx, dom_node_id parent, dom_node_id child);
dom_status dom_remove_child(dom_index *idx, dom_node_id parent, dom_node_id child);
dom_status dom_set_attribute(dom_index *idx, dom_node_id node,
                             const char *name, const char *value);
/* Quita el atributo `name` (no-op si ausente). Como set, los índices id/class NO se
 * podan (un id removido puede resolver hasta el siguiente render) — coherente con el
 * indexado dinámico best-effort de set. Handle inválido / name NULL => DOM_ERR_NULL_ARG;
 * fallo del backend => DOM_ERR_INTERNAL. */
dom_status dom_remove_attribute(dom_index *idx, dom_node_id node, const char *name);

/* Consultas por selector CSS (querySelector / matches / closest). Reusan el motor
 * de selectores de autor (css_select vía css_chain): un mismo selector matchea
 * igual desde JS que desde una hoja de estilo (única fuente de verdad). El selector
 * es contenido hostil: el parseo está acotado (DOM_QS_MAX_SELECTORS por lista) y
 * FALLA CERRADO — un selector complejo no soportado/malformado de la lista se
 * descarta y el resto sobrevive; nunca lanza. `root` acota el recorrido:
 * DOM_NODE_NONE = documento entero; un elemento válido = SOLO sus descendientes
 * estrictos (nunca él mismo), como Element.querySelector. Los combinadores igual
 * resuelven contra la cadena de ancestros REAL de cada candidato. */
dom_node_id dom_query_selector(const dom_index *idx, dom_node_id root,
                               const char *selector);
size_t      dom_query_selector_all(const dom_index *idx, dom_node_id root,
                                   const char *selector, dom_node_id *out, size_t cap);
int         dom_matches(const dom_index *idx, dom_node_id node, const char *selector);
dom_node_id dom_closest(const dom_index *idx, dom_node_id node, const char *selector);
```

### Dado-Cuando-Entonces (querySelector)

- **Dado** un árbol `div#main.container > (p.text, p.text.muted, button#go.btn)`,
  **cuando** JS pide `document.querySelector('div#main > button')`, **entonces** devuelve
  el `button` (combinador hijo resuelto contra el ancestro real).
- **Dado** el mismo árbol, **cuando** se consulta `querySelectorAll('p, button')`, **entonces**
  devuelve 3 nodos en orden de documento (lista de selectores).
- **Dado** un selector con pseudo-elemento o `:not()` (`p::before`, `:not(div)`), **cuando** se
  consulta, **entonces** el selector se descarta y no matchea (fail closed, sin excepción); pero
  `p::before, p.text` aún matchea los `p.text` (el hermano válido sobrevive).
- **Dado** `element.querySelector(sel)` sobre `#main`, **cuando** `sel='div'`, **entonces**
  DOM_NODE_NONE (alcance = descendientes estrictos, el propio `#main` no cuenta).

`dom_get_by_tag`/`dom_get_by_class` escriben hasta `cap` ids en `out` (en orden de documento) y
devuelven el **total** de coincidencias (que puede exceder `cap`; permite dimensionar el buffer).

> Nota de contrato: en esta build de solo lectura `dom_document_position(id) == id` (los ids se
> asignan en orden de documento). El llamante **no debe** asumir esa igualdad: una build mutable
> futura podría romperla. Usa siempre `dom_document_position`/`dom_node_at`.

## 5. Tabla de errores

| Código | Condición |
| :-- | :-- |
| `DOM_OK` | Índice construido. |
| `DOM_ERR_NULL_ARG` | `doc == NULL`, `out == NULL`, o el documento no tiene raíz. |
| `DOM_ERR_OOM` | Fallo de asignación. |
| `DOM_ERR_INTERNAL` | Estado inesperado del backend. |

Las consultas no devuelven `dom_status`: ante entrada inválida (`idx==NULL`, id fuera de rango,
clave ausente) devuelven `DOM_NODE_NONE`, `0`, o `NULL` según el tipo.

## 6. Semántica

- `dom_build`: dos pasadas iterativas. (1) cuenta elementos; (2) llena `nodes[]` en orden de
  documento, indexa `id`/`class`/`tag` y el mapa inverso. Las listas quedan ordenadas por id.
- `dom_get_element_by_id`: primera coincidencia en orden de documento (HTML5: el primero gana),
  o `DOM_NODE_NONE`.
- `dom_get_by_tag`: nombre normalizado a minúsculas. `dom_get_by_class`: token exacto
  (sensible a mayúsculas) tras dividir el atributo `class` por espacios.
- Navegación **solo de elementos**: `dom_first_child`/`dom_next_sibling` saltan nodos de texto y
  devuelven el siguiente *elemento*; `dom_parent` devuelve el elemento ancestro o
  `DOM_NODE_NONE` si el padre no es un elemento indexado (p. ej. el nodo documento).
- `dom_tag_name`/`dom_get_attribute`: punteros prestados; `dom_get_attribute` devuelve `NULL`
  si el atributo no existe.

## 7. Matriz de pruebas

`tests/test_dom.c` (cmocka), sobre un documento conocido:
- `dom_build`/`dom_free`: OK, `NULL`-safe, doble `free`.
- `dom_node_count > 0`.
- `getElementById` acierta (tag correcto), ausente ⇒ `DOM_NODE_NONE`.
- `by_class` y `by_tag` con conteos esperados; resultados en orden de documento.
- Navegación: `first_child`→`next_sibling`→… y `parent` sobre una estructura conocida.
- Orden de documento: `dom_precedes`, `dom_node_at(dom_document_position(n)) == n`.
- `dom_get_attribute` (presente/ausente) y `dom_tag_name`.
- Args inválidos ⇒ centinelas, sin crash.

## 8. Fuera de alcance

- **Mutación** del árbol e índices incrementales (hito siguiente).
- Selectores CSS completos (combinadores, pseudoclases); v1 cubre `id`/`tag`/`class`.
- Shadow DOM / encapsulación de subárboles (se define en spec aparte; encaja con Zero Trust).
- Cableado real al motor JS (la spec de las DOM bindings vive en el Hito 3).
- Layout, estilo y render (Hito 4).

## 9. Nodos de texto y comentario como handles (2026-09-30)

**Por qué:** el índice era solo de elementos, así que el JS no veía texto: `childNodes`,
`firstChild` y `nextSibling` lo saltaban y `createTextNode` devolvía un objeto plano que ningún
`appendChild` podía insertar. React hidrata y renderiza con nodos de texto (`#418` en
DuckDuckGo era eso), y cualquier librería que recorra el árbol nodo a nodo veía otro documento.

**Modelo.** Un nodo de texto o comentario recibe un handle **perezoso**: el mismo arreglo del
índice, registrado la primera vez que alguien lo pide (navegación por nodos o creación). Los
elementos siguen indexándose al construir; nada cambia para quien solo usa la API de elementos
(`dom_first_child`/`dom_next_sibling` siguen siendo element-only).

```c
#define DOM_KIND_NONE    0
#define DOM_KIND_ELEMENT 1   /* = nodeType */
#define DOM_KIND_TEXT    3
#define DOM_KIND_COMMENT 8
int         dom_node_kind(const dom_index *idx, dom_node_id node);
dom_node_id dom_child_node(dom_index *idx, dom_node_id node, int last);   /* primero / último */
dom_node_id dom_sibling_node(dom_index *idx, dom_node_id node, int prev); /* siguiente / anterior */
dom_status  dom_create_char_node(dom_index *idx, int kind, const char *text, size_t len,
                                 dom_node_id *out_id);
```

- La navegación por nodos solo ve elementos, texto (CDATA incluido) y comentarios; cualquier otro
  tipo (doctype, instrucción de procesamiento) se salta.
- `dom_set_text_content` sobre un texto/comentario **reemplaza su dato** (DOM: el setter de
  `textContent` de un `CharacterData`); `dom_text_content` devuelve el dato.
- Toda función propia de elementos (`tag_name`, atributos, `matches`, `closest`, `innerHTML`,
  `move_children`, ser padre en `append`/`insert_before`/`remove_child`, raíz de `querySelector`)
  rechaza un handle de texto con su centinela de error: nunca se castea un texto a elemento.
- `dom_clone_node` de un texto devuelve un texto (registrado).
- **Cota:** el arreglo de handles no supera `DOM_MAX_HANDLES` (2^24); pasado eso, crear o
  registrar falla con `DOM_ERR_OOM` (fail-closed: una página hostil no agota la memoria del
  worker registrando nodos).
- `dom_precedes`/`dom_document_position` siguen describiendo solo el orden de construcción; el
  orden real de árbol para nodos creados o perezosos lo calcula `compareDocumentPosition` del
  lado JS recorriendo ancestros.

Dado un `<p>t<b>u</b>v</p>`, cuando el JS pide `p.childNodes`, entonces recibe
`[Text "t", <b>, Text "v"]` y `childNodes[0].data === "t"`. Dado `createTextNode("x")` y
`p.appendChild(t)`, entonces `p.textContent` termina en `"x"` y el texto se pinta.

## 10. Contador de mutaciones (2026-11-11)

`uint64_t dom_mutation_count(const dom_index *idx)` — se mueve en CADA llamada que puede
cambiar el arbol renderizado (`dom_set_text_content`, `dom_set_document_title`,
`dom_append_child`, `dom_insert_before`, `dom_move_children`, `dom_remove_child`,
`dom_set_attribute`, `dom_remove_attribute`, `dom_set_inner_html`) y nunca en una lectura ni al
crear un nodo suelto (`dom_create_element`, `dom_clone_node`: no se pinta hasta insertarse).

- **Dado** dos lecturas con el mismo valor, **entonces** el arbol es el mismo: es una PRUEBA.
- **Dado** valores distintos, **entonces** no se afirma nada: sobrecuenta a proposito (una
  mutacion fallida o sin efecto tambien lo mueve). El unico error posible es re-derivar de mas.
- `NULL` => 0.

Consumidor: el tick perezoso del worker (`spec/tab.md`, "Tick sin cambios"). Toda mutacion del
arbol pasa por `dom.c` (ningun otro modulo llama a los mutadores de Lexbor tras el parseo): un
mutador nuevo fuera de `dom.c` romperia esa garantia.

## 11. Contenido de `<template>` parseado (2026-12-10)

El parser HTML (Lexbor, HTML §13.2.6.4.7) NO pone los hijos de un `<template>` en el arbol: los
deja en el fragmento `content` del elemento. El JS ve `template.content` como un fragmento sobre
un *holder* suelto; sin este puente, todo `<template>` servido por el servidor salia VACIO para
el JS (Reddit transmite su feed como `<template for=…>` y un custom element lo adopta: feed en
blanco).

`dom_status dom_take_template_content(dom_index *idx, dom_node_id tmpl, dom_node_id holder)` mueve
los nodos del fragmento `content` de `tmpl` al final de `holder`, en orden.

- **Dado** un `<template>` parseado con hijos, **cuando** se llama con un `holder` elemento,
  **entonces** el holder recibe esos nodos (texto incluido) y el fragmento queda vacio: una
  segunda llamada no mueve nada y devuelve `DOM_OK`.
- **Dado** `tmpl` que no es un `<template>`, o `holder` invalido / igual a `tmpl`, **entonces**
  `DOM_ERR_NULL_ARG` y nada cambia.
- Mueve el contador de mutaciones (sobrecuenta segura: el holder esta suelto).
- Contenido inerte: el arbol renderizado no cambia (el holder no esta en el documento).

## 12. Leer el texto no hace crecer el documento (2026-12-10)

`lxb_dom_node_text_content` copia el texto al *pool* del documento en CADA llamada y nadie la
liberaba: `dom_text_content` (getter `textContent` del JS, firma de `getComputedStyle` sobre todos
los `<style>`, `@import` en línea) perdía una copia por lectura. Medido en reddit en la ventana
real: 651 MB vivos de estas copias en ~30 s y el worker en 3,6 GB (antes del tope de
`os_sandbox.md` §14, el OOM killer del kernel a ~20 GB).

- Un elemento con UN solo hijo de texto devuelve ese texto prestado, sin copia.
- Si no, la concatenación vive en un único *scratch* por índice: la siguiente lectura lo libera
  (`lxb_dom_document_destroy_text` sobre el documento dueño del nodo). El resultado es válido hasta
  la siguiente llamada a `dom_text_content` o la siguiente mutación; quien lo quiera conservar, lo
  copia. El *scratch* vive en el pool del documento y se va con él.
- **Dado** un `<style>` de 64 KiB y 400 lecturas alternadas con un `<p>` mixto, **entonces** la
  memoria del proceso no crece más que unas pocas copias (`test_text_content_reads_do_not_grow`).
- La misma fuga en `hp_extract_scripts` (texto de cada script en línea) se libera tras duplicarlo.

## 13. Listas largas de selectores (tanda 157)

`querySelector*` acepta hasta 4096 selectores por lista (16 en la pila, el resto en el montón). Antes se leían
16 y los demás se perdían en silencio.
