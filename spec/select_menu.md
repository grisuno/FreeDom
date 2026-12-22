# select_menu — la lista de un `<select>` (`sm_`)

Un `<select>` se pintaba cerrado y nada más: el clic no abría nada, sus `<optgroup>` se perdían y el
formulario se enviaba sin su valor. Módulo puro: el formato de las opciones, la geometría de la lista
y el teclado. La ventana (`gui/bui_select.c`) lo pinta y lleva la elección a la página.

## Opciones

Viajan del worker a la ventana en una cadena: por opción, `'0' + banderas`, valor, `0x1F`, etiqueta,
`0x1E`. Todo byte de control del autor se vuelve espacio, así que ninguna etiqueta abre otra opción
(el formato anterior, `valor||etiqueta||`, se rompía con un `|`). Banderas: elegida, inhabilitada,
título de grupo, dentro de un grupo, oculta. El padre valida cada registro al leerlo: lo mal formado
se salta.

- **DADO** un select sin opción marcada **ENTONCES** vale la primera no inhabilitada; con varias
  marcadas, la última (HTML 4.10.7).
- `value=""` es un valor vacío, no la etiqueta.
- Las ocultas (`hidden`) cuentan para el índice y para el valor, no salen en la lista.

## Lista

- Debajo del control si cabe; si no, en el lado con más sitio, acotada a lo visible y con
  desplazamiento. Nunca más estrecha que el control ni fuera de la ventana.
- Flechas, Inicio/Fin y teclear letras saltan grupos e inhabilitadas; no dan la vuelta (Firefox).
- `Enter` o clic eligen; `Escape`, `Tab` o un clic fuera cierran sin elegir.
- Sin ninguna opción elegible (o con el control `disabled`) no se abre.

## Elección

Con JS de página, el worker cambia `selectedIndex` y lanza `input` y `change` de confianza
(`hostselect`); sin él, la ventana guarda la elección y el envío del formulario la lee. Elegir la que
ya estaba no lanza nada. Vale igual en el panel de una extensión.

Abierto: `multiple` y `size` > 1 (se ven cerrados), `<select>` dentro de un iframe.
