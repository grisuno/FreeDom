# `js_inner_text` (`jit_`) — `innerText` es el texto pintado

`innerText` devolvía `textContent`: una página que lo leyera recibía su propio JavaScript, sus hojas de
estilo y lo oculto. HTML §3.2.7 lo define sobre el resultado del render.

Shim sin fuente sobre los nativos sellados. Define `__innerText(el)` y `__setInnerText(el, texto)`;
`js_dom` los expone como el par get/set. Ninguna capacidad nueva.

## Contrato (Dado-Cuando-Entonces)
- **Dado** un subárbol `display:none` (o `<script>`, `<style>`, `<template>`, `[hidden]`), **entonces** no aporta
  texto. `visibility:hidden` tampoco, pero sus descendientes visibles sí.
- **Dado** un elemento desconectado o no pintado, **entonces** devuelve `textContent`.
- El espacio colapsa según `white-space`; `pre*` lo conserva.
- `<br>` = `\n`; un bloque pide un salto y un `<p>` dos; saltos pedidos consecutivos valen el máximo y
  desaparecen en los extremos; celda = `\t`, fila = `\n`. Los ítems flex/grid son bloques.
- Escribir convierte cada salto de línea en `<br>`.

El estilo sale de `getComputedStyle` cuando existe (host de confianza); sin él decide la hoja UA por
etiqueta. A partir de 4000 elementos solo se consulta la etiqueta: coste lineal acotado.

Verificado idéntico a Firefox 153 sobre una página con bloques, tabla, `pre`, flex y ocultos. Fuera de
alcance: `text-transform`, `<select>`/`<option>`.
