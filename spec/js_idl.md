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

## Objetos únicos (tanda 160)

`crypto`, `screen`, `screen.orientation`, `performance`, `performance.timing` y `navigator` no tienen **ninguna**
propiedad propia: `js_env` los hace con `iface_obj`, un objeto vacío cuyo prototipo privado lleva los miembros y que
`jn_seal` convierte en el de su interfaz. Cada getter reconoce a su objeto; sobre otro lanza el `TypeError` de Firefox.
Antes las propiedades estaban en el objeto y `Crypto.prototype.randomUUID` no existía. Los miembros que un shim puso en
el prototipo viejo pasan al nuevo al sellar.
