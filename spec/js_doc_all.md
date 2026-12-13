# `js_doc_all` (`jda_`) — `document.all`

`document.all` es el único objeto con `[[IsHTMLDDA]]` (ECMA-262 §B.3.6, HTML §2.4.2.1): es un
objeto invocable, pero `typeof` da `"undefined"`, es falsy y `== null`.

**Por qué importa.** Hay código que distingue "no hay valor" de "es `document.all`" con
`v || v === document.all ? sanear(v) : v` (polymer-resin: todo YouTube, parte de Google). Si la
propiedad no existe, `undefined === document.all` es **verdadero** y cada dato ausente se sanea a la
cadena `"zClosurez"`: los resultados de búsqueda quedaban `hidden="zClosurez"` y los títulos vacíos.

- **Dado** un documento, **cuando** la página lee `document.all`, **entonces** recibe siempre el mismo
  objeto, `typeof` = `"undefined"`, `!document.all`, `document.all == null`, `document.all !== undefined`,
  `Object.prototype.toString` = `[object HTMLAllCollection]`.
- **Cuando** lee `length` / un índice / un nombre, **entonces** obtiene la vista **viva** de los
  elementos en orden de documento; el nombre coincide con cualquier `id`, o con `name` en los
  elementos de la lista de HTML (`a`, `button`, `embed`, `form`, `frame`, `frameset`, `iframe`,
  `img`, `input`, `map`, `meta`, `object`, `select`, `textarea`). Varias coincidencias = colección.
- **Cuando** la invoca, `document.all(x)` = `.item(x)`; sin argumentos, `null`.

Sin capacidad nueva: solo lee el árbol por los envoltorios que la página ya tiene. La marca se pone
una vez, sobre el objeto del host, con `JS_SetIsHTMLDDA`; la función nativa que la pone no se expone.
