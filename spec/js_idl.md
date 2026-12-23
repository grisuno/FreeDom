# `js_idl` (`jid_`) — lo que declara cada interfaz

Las páginas detectan capacidades en los prototipos (`'intersectionRatio' in
IntersectionObserverEntry.prototype`); el host guardaba esos miembros en las instancias, así que la
respuesta era `false` para algo que sí funciona.

## Contrato
- `jid_install` (antes de los shims) define `__idlNew(interfaz, campos)`: un objeto cuyos campos responde
  el prototipo, no la instancia.
- `jid_finish` (después de todos) declara en cada prototipo los miembros que las instancias ya
  llevan. **Solo se listan miembros que Freedom implementa**: anunciar lo que no existe rompe más páginas
  que callarlo.
- Un miembro ya definido por otro shim nunca se pisa.

Ninguna capacidad nueva: es la misma superficie, dicha donde la plataforma la dice.

## Interfaces con constructor (tanda 158)

`new Text()`, `Comment`, `Document` y `DocumentFragment` construyen el nodo que haría la fábrica del documento, con el prototipo de la clase pedida (`new.target`); los elementos y demás interfaces sin constructor lanzan
`TypeError: Illegal constructor.`.
