# dnr_redirect (`drd_`) — redirecciones de red de una extensión

Las cuatro formas de `action.redirect` de `declarativeNetRequest` son excluyentes. `extensionPath` la sirve
el padre desde el paquete (`spec/dnr.md`); este módulo puro valida y aplica las otras tres. Nadie abre red
aquí: el resultado es una **dirección nueva**, que el padre juzga desde el principio (`net_guard`, listas,
TLS, otra vez las reglas), como un salto de `webRequest`.

| Forma | Qué hace |
| :-- | :-- |
| `url` | esa dirección, fija |
| `transform` | cambia partes de la URL pedida: `scheme`, `host`, `port`, `path`, `query`, `fragment`, `username`, `password`, `queryTransform` |
| `regexSubstitution` | sustituye la **primera** coincidencia de `regexFilter`; `\0`…`\9` son sus grupos, `\\` una barra |

## Dado-Cuando-Entonces

| Dado | Cuando | Entonces |
| :-- | :-- | :-- |
| `queryTransform.removeParams: ["utm_source"]` | `?a=1&utm_source=x&b=2#f` | `?a=1&b=2#f` |
| ídem | la URL no lo lleva | la regla no redirige (una dirección igual a la pedida nunca es un salto) |
| se quita el único parámetro | `/p?utm_source=x` | `/p` |
| `addOrReplaceParams: [{key:"q",value:"a b"}]` | `?q=1&q=2` | `?q=a+b&q=2`; sin `q`, se añade al final |
| con `replaceOnly: true` | sin `q` | nada |
| `host: "b.test"`, `port: ""` | `https://a.test:8443/x?y` | `https://b.test/x?y` |
| `query: ""` / `fragment: ""` | | se borran con su signo |
| `regexFilter: "^https://a\.test/(\w+)"`, `regexSubstitution: "https://b.test/\1"` | `https://a.test/x/y` | `https://b.test/x/y` |
| `\7` sin ese grupo, `\q`, dos formas a la vez, `query` sin `?`, `query` con `queryTransform`, puerto no numérico, esquema ajeno, `url: "javascript:…"` | carga | la regla se descarta |
| la sustitución no da una URL `https`/de extensión | petición | no redirige |

## Garantías

- Destinos: solo `https`, `http` o una página de extensión; el llamador solo sigue `https` y los archivos
  del **propio** paquete. Un `http` cancela la petición (nunca se degrada).
- Todo byte fuera de ASCII imprimible sale codificado en porcentaje; la salida nunca lleva espacios ni
  controles. Cota `DRD_MAX_URL`; lo que no cabe no redirige.
- Exige permiso de host sobre la petición y su iniciador, como Chrome. `extensionPath` no lo exige.
- Las capturas (`drx_match`) recorren cada par (instrucción, posición) una vez: sin retroceso exponencial.
- Los saltos de una petición están acotados (`WR_MAX_REDIRECTS`, 20 como Chrome: una lista quita un parámetro
  por salto y ninguno toca la red).
- La entrada del historial toma la dirección nueva **antes** de cargar (`browser_redirect_entry`): el
  documento nunca queda bajo la dirección, ni la confianza, de la que fue desviado.

Fuera de alcance: redirigir un formulario `POST` de página completa (sigue sin cambios: seguirlo como `GET`
perdería el cuerpo); si la regla ganadora de una extensión no da un destino válido no se prueba la siguiente.
