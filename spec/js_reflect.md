# `js_reflect` (`jrf_`) — superficie DOM que todo navegador tiene

Un sitio usa estas APIs **sin comprobar que existan**: una sola ausencia lanza `TypeError` y aborta su
arranque. Caso medido: `youtube.com/watch` se quedaba en el esqueleto gris porque el reproductor llama
`use.setAttributeNS(xlink, 'href', …)` y el método no existía; el error abortaba `playerBootstrap`.

La lista sale de una **medida**, no de la memoria: el inventario de cada interfaz en Firefox 153,
comparado con `in` contra los mismos objetos en Freedom (`make jsinv`).

Módulo propio: un shim sin fuente (`jn_host_eval`) sobre los nativos sellados de `dom`, instalado por
`jd_install` tras `jdx_install` y antes de los custom elements. **No abre ninguna capacidad**: ni red, ni
disco, ni geometría nueva. Toda definición está guardada (`in`): un shim anterior siempre gana.

## Contrato (Dado-Cuando-Entonces)

1. **Constantes de `Node`** (`ELEMENT_NODE`…`DOCUMENT_POSITION_*`) en el constructor y en el prototipo.
2. **Atributos con espacio de nombres.** Dado `el.setAttributeNS(ns, 'xlink:href', v)`, entonces
   `getAttribute('xlink:href')` y `getAttributeNS(ns, 'href')` dan `v`. El árbol no guarda el espacio
   de nombres: se busca por nombre local, con o sin prefijo. `getAttributeNode`/`setAttributeNode`/
   `removeAttributeNode`/`document.createAttribute` sobre los mismos atributos.
3. **Atributos reflejados** (HTML §2.6.1) por tabla: cadena, booleano, entero con valor por defecto,
   URL (resuelta contra la página) y enumerado (valor por defecto si falta o no es válido). ARIA refleja
   como cadena o `null`.
4. **`tabIndex`** vale 0 en lo enfocable (enlace con `href`, botón, campo, `iframe`, `summary`) y −1 en
   lo demás, salvo atributo.
5. **Tablas** (HTML §4.9): `rows`/`tBodies`/`tHead`/`tFoot`/`caption`, `insertRow`/`deleteRow`,
   `cells`/`insertCell`/`deleteCell`, `rowIndex`/`sectionRowIndex`/`cellIndex`. Un índice fuera de rango
   lanza `IndexSizeError`.
6. **`<dialog>`**: `show`/`showModal`/`close(valor)`/`requestClose`; `showModal` sobre uno abierto lanza
   `InvalidStateError`; `close` dispara `close` y guarda `returnValue`.
7. **Formularios**: `form` de un control (ancestro o atributo `form`), `labels`, `label.control`,
   `form.reset()` (evento cancelable, y vuelve al valor por defecto), `input.valueAsNumber`,
   `stepUp`/`stepDown`, `defaultChecked`, `list`, `files` (lista vacía).
8. **`<style>.sheet` / `<link>.sheet`**: la entrada de `document.styleSheets` de ese elemento (el
   CSS-in-JS en modo rápido llama `style.sheet.insertRule`).
9. **`attachInternals()`**: `setFormValue`, `setValidity`, `checkValidity`, `states`, `form`,
   `shadowRoot`; dos llamadas sobre el mismo elemento lanzan `NotSupportedError`.
10. **Fragmentos**: `contains`, `isConnected` (falso), `parentNode` (`null`), `textContent`,
    `lastElementChild`, `nodeName`, `ownerDocument`, `replaceChild`, `replaceChildren`.
11. **Documento**: `scrollingElement` (`<html>`), `doctype`, `contentType`, `getSelection`,
    `fullscreenEnabled` (`false`: no se finge), `hasStorageAccess()` → `true` (la página es de primera
    parte), `getElementsByTagNameNS`, colecciones (`anchors`, `embeds`, `plugins`).
12. **`navigator`** (solo allow∩js): las APIs con permiso existen y **contestan que no**, como un Firefox
    cuyo usuario lo rechaza: `permissions.query` → `denied`, `mediaDevices.enumerateDevices` → lista
    vacía, `getUserMedia`/`clipboard.read*`/`credentials.create` → `NotAllowedError`, `storage.persist` →
    `false`. `locks` es real dentro de la página. Nada llega al sistema.

## Fuera de alcance

`popover` (sin soporte de `:popover-open` en la cascada: exponerlo desactivaría el polyfill del sitio),
`adoptedStyleSheets` (Lit usa su camino con `<style>`, que funciona), `serviceWorker` (ausente, como en
un Firefox con ellos desactivados), `AudioContext`, XPath, `setHTML`.

## `DataTransfer`

Objeto real (`setData`/`getData`/`clearData`/`types`/`items`/`files`), con tipos normalizados (`text` →
`text/plain`, `url` → `text/uri-list`). Es el `clipboardData` de los eventos (`spec/js_clipboard.md`).
