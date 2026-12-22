# ext_inject (`xj_`) — `scripting.executeScript`/`insertCSS`/`removeCSS` con respuesta

Una inyección pregunta a varias ventanas (la pestaña y sus frames) y se contesta UNA vez, cuando todas
respondieron o dejaron de existir. `ext_msg` enruta pregunta→una respuesta; esta tabla reúne N. Puro, sin I/O.

## Cable

| Sentido | Forma |
| :-- | :-- |
| padre → ventana | `i\t<id>\t{"css":0\|1\|2,"remove":b,"main":b,"code":"…","meta":"…"}` (`id` 0 = no se espera respuesta: CSS) |
| ventana → padre | `I\t<id>\t1<json>` (valor, promesas esperadas) o `I\t<id>\t0<cadena JSON>` (excepción) |

- **`i` es la concesión.** Solo el padre la envía, y solo a una ventana cuya URL cubre un permiso de host de la
  extensión o su `activeTab` (`xa_may_inject`, comprobado al pedir **y otra vez al entregar**: la pestaña pudo
  navegar mientras tanto). Desde ahí, y hasta que el documento muere, la extensión puede hablar desde esa ventana
  (`tab_ws_op.injected`), aunque no declare content scripts: es el caso de casi todo popup.
- `meta` crea el mundo aislado si el documento no lo tenía. `main` (`world:'MAIN'`) corre en el mundo de la página;
  su respuesta es la que la página quiera dar, y por eso el padre la trata como dato.

## Dado-Cuando-Entonces

| Dado | Cuando | Entonces |
| :-- | :-- | :-- |
| `executeScript` a pestaña + 2 frames | contestan los tres | una respuesta `[{frameId,result},…]` en el orden pedido |
| un script que lanza | contesta `0"msg"` | esa entrada es `{"frameId":n,"error":"msg"}` (Firefox) |
| un frame desaparece antes de contestar | contestan los demás | se omite su entrada (Chrome) |
| desaparecen todos | — | rechazo `The tab was closed.` |
| contesta una ventana que no es destino, otra extensión, dos veces, o texto que no es un JSON | — | se descarta; la espera sigue (el JSON inválido cuenta como `error`) |
| el que preguntó desaparece | — | la inyección se olvida |
| tabla llena o resultados > `XJ_MAX_BYTES` | — | rechazo / `error`, nunca espera colgada |
| sin permiso de host ni `activeTab` | — | rechazo `Cannot access contents of the page…`, no se envía nada |
| `allFrames: true` | — | la pestaña y sus frames permitidos; los no permitidos se omiten |
| `removeCSS` con el mismo texto/archivos y origen | — | se retira la última hoja igual que añadió `insertCSS` |

Fuera de alcance: `documentIds`, `USER_SCRIPT`, valores que JSON no conserva.
