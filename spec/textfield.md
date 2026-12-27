# spec/textfield.md — Campo de texto editable, puro

> Módulo `textfield` (prefijo `tf_`). Lógica **pura, sin I/O, sin estado global**: un buffer de
> texto de una sola línea con cursor, editable byte a byte. No pinta nada ni lee el teclado; solo
> mantiene el estado de edición de forma determinista y acotada. Metodología: SDD + TDD.

## 0. Por qué existe

La GUI necesita varios campos editables: el User-Agent configurable en el menú de opciones y, más
adelante, las cajas de texto de los formularios HTML (`<input>`/`<textarea>`). La barra de URL ya
tiene su propia edición dentro de `browser_state`, pero acoplada a ese struct. `textfield` extrae la
mecánica de edición (insertar, borrar, mover el cursor) a una primitiva pura, reentrante y testeable
sin Cairo ni Wayland, que la GUI reutiliza para cada caja. El orquestador (`browser_ui.c`) solo
cablea el teclado a estas funciones y pinta el contenido.

## 1. Tipo

`tf_field` es dueño de su texto: `{0}` (o `tf_init`) es un campo vacío válido y `tf_free` lo libera
(idempotente). El buffer crece hasta `TF_MAX` (4 MiB); lo que no cabe se rechaza entero. No se copia por
asignación: `tf_take(dst, src)` mueve el contenido, la selección y el historial. `gen` cambia con cada
cambio del texto (clave de cualquier caché de líneas). `multiline` = `<textarea>`.

La selección va de `anchor` a `cursor`; iguales = no hay selección. Un `anchor` nunca queda fuera de `[0, len]`.

## 2. Reglas

| Dado | Cuando | Entonces |
| :-- | :-- | :-- |
| una selección | `tf_insert` / `tf_insert_text` / `tf_backspace` / `tf_delete` | la sustituye / la borra |
| una selección | `tf_move(±1)` | el cursor va al extremo de ese lado, sin selección (Firefox) |
| `extend` | `tf_step`, `tf_word`, `tf_edge`, `tf_to` | el ancla no se mueve |
| el cursor | `tf_step(±n)` | avanza caracteres UTF-8 enteros, saturando |
| el cursor | `tf_word(-1)` / `tf_word(1)` | principio de la palabra anterior / de la siguiente (Firefox en Linux: fin de la palabra) |
| un campo multilínea | `tf_edge(±1)` | principio / fin de SU línea (`\n`); en uno de una línea, del texto |
| una posición | `tf_pick_word` | selecciona la palabra (o el tramo de espacios o signos) que la contiene |
| texto pegado con saltos | `tf_insert_text`, una línea | saltos del principio y del final fuera, los de dentro son un espacio (Firefox) |
| texto pegado con saltos | `tf_insert_text`, multilínea | se conservan; `\r\n` y `\r` son `\n` |
| bytes de control | `tf_insert_text` | se descartan, salvo tabulador |
| ediciones | `tf_undo` / `tf_redo` | un paso por tramo tecleado seguido, uno por borrado seguido, uno por pegado; un cambio nuevo borra lo rehacible |
| `tf_set` | | texto nuevo, cursor al final, historial vacío |

El historial guarda como mucho `TF_UNDO_MAX` pasos y `TF_MAX` bytes; al pasarse se pierde el más viejo.
`f == NULL`: no-op, `TF_ERR_NULL_ARG` o el valor neutro. `tf_backspace`/`tf_delete`/`tf_step` usan
`u8_prev`/`u8_next`; un byte suelto mal formado cuenta como un carácter.

## 3. Garantías

Sin I/O ni estado global. Falla cerrado: sin memoria o sin sitio, `TF_ERR_FULL` y el campo queda como
estaba. Invariantes tras toda operación: `cursor, anchor <= len < TF_MAX` y texto terminado en NUL
(`fuzz-tf`, con un modelo de referencia).

**Un campo `secret`** (lo marca su dueño; contraseña maestra, `spec/profile.md` §6): cabe `TF_SECRET_MAX` bytes en una
reserva que nunca se muda, no guarda historial, y `tf_clear`/`tf_free` y lo que se borra dejan ceros donde había texto.

## 4. En la ventana (`gui/bui_field.c`)

Un clic pone el cursor donde se pulsa, arrastrar selecciona, doble clic toma la palabra y triple la línea
(todo el campo si es de una); `Mayús` extiende. `Ctrl+A/C/X/V/Z`, `Ctrl+Mayús+Z`, `Ctrl+←/→`,
`Ctrl+Retroceso/Supr`, `Inicio/Fin`, `Ctrl+Inicio/Fin`; en un `<textarea>` `Intro` es un salto de línea y
`↑/↓/RePág/AvPág` se mueven por líneas VISUALES. El texto se desplaza para que el cursor se vea y la rueda
desplaza un `<textarea>` que desborda. Un campo `readonly` se selecciona y copia pero no se edita; uno
`disabled` no toma el foco. La página conoce cada edición y cada selección (`spec/js_dom.md` 7d).
Una contraseña nunca se copia ni se corta.
