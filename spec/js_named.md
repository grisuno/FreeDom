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

Fuera de alcance: el atributo `name` (iframe, form, img) y la colección cuando un `id` se repite
(se entrega el primero).
