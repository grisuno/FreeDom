# js_named — elementos por su `id` como nombres globales

HTML §7.2.2.3. Un objeto `WindowProperties` cuelga entre `Window.prototype` y su padre y responde
por los `id` de los elementos CONECTADOS. No es una capacidad: es `getElementById` con otra sintaxis.

| Dado | Cuando | Entonces |
| :-- | :-- | :-- |
| `<p id=x>` | `x`, `window.x`, `'x' in window` | el elemento, el elemento, `true` |
| `<p id=x>` y `var x=1` | `x` | `1` |
| `<p id=name>` o `<p id=document>` | `document` | el de la plataforma |
| ningún elemento | `nada` | `ReferenceError` |
| `x` borrado del documento | `x` | `ReferenceError` |
| `x = 5` | `x` | `5` (propiedad nueva de la ventana) |

Un `id` repetido entrega el primero.

## Nombres del documento y de los formularios (2026-12-25)

| Dado | Cuando | Entonces |
| :-- | :-- | :-- |
| `<form name=login><input name=user>` | `document.login.user`, `login.user` | el campo |
| dos campos con el mismo `name` | `form.r` | una `RadioNodeList` viva |
| `<iframe name=f>` | `f`, `document.f` | su ventana |
| `<img name=pic>`, `<embed>`, `<object id>` | `document.pic` | el elemento |
| un campo `name=action` | `form.action` | **la dirección, no el campo** |

La última fila se aparta del estándar a propósito (`[LegacyOverrideBuiltIns]`): el marcado nunca sustituye un miembro
de la plataforma, así que no hay *DOM clobbering* de `form.action` ni de `document.cookie`.

`document` y cada `<form>` son objetos de una clase nativa con propiedades exóticas (`jnm_prepare`, antes del shim del
documento): la cadena de prototipos es la de Firefox. Los nombres resuelven desde `jnm_install`, con el árbol de la
página ya puesto, y el mapa se relee solo cuando el DOM mutó.

**Dado** una página que borra las funciones internas (`__namedOf`, `__wrap`) **cuando** se busca un nombre que no existe
**entonces** es `undefined`, sin recursión: se leen como propiedades propias de la ventana, nunca por sus prototipos.
