# js_clipboard (`jcb_`) — copiar desde la página

Los botones «Copiar» usan `navigator.clipboard.writeText` o `document.execCommand('copy')`. Solo existe
de verdad en páginas con red concedida (allow∩js, y las páginas propias de una extensión); en las demás
sigue la respuesta de siempre (`NotAllowedError` / `false`). **Leer** el portapapeles sigue negado a todos.

## Quién decide

El worker apunta la operación `TAB_WS_CLIPBOARD` (texto UTF-8) y el **padre** la cumple solo si el usuario
pulsó un botón o una tecla en el contenido hace ≤ `UI_ACTIVATION_MS` (5 s, la *transient activation* de
Firefox), la ventana que lo pide es la visible (la página, un frame suyo o el popup de extensión) y el
texto cabe en `FC_CLIPBOARD_MAX`. El shim comprueba lo mismo antes, para responder a la página como
Firefox; un worker comprometido que se lo salte no gana nada.

## Dado-Cuando-Entonces

| Dado | Cuando | Entonces |
| :-- | :-- | :-- |
| un clic hace menos de 5 s | `writeText('x')` | promesa cumplida, una operación `x` |
| sin gesto | `writeText('x')` | `NotAllowedError`, ninguna operación |
| un clic y un `<textarea>` con selección | `execCommand('copy')` | `true`, el texto seleccionado |
| un clic y una selección del documento | `execCommand('copy')` | `true`, `getSelection().toString()` |
| un oyente de `copy` que hace `setData` + `preventDefault` | `execCommand('copy')` | se copia lo que puso |
| nada seleccionado | `execCommand('copy')` | `false` |
| `execCommand('cut')` en un campo | | copia y borra la selección, con `input` |
| `write([new ClipboardItem({'text/plain': …})])` | | copia su texto; sin `text/plain`, `NotAllowedError` |
