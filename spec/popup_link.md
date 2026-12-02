# popup_link (`pl_`) -- ventanas abiertas por script: `opener`, `postMessage`, `close` (tanda 110)

**Doctrina del dueño (2026-11-30):** un host en `allow.conf` **y** `js.conf` recibe TODO lo que
recibe en Firefox. Eso incluye `window.open` con referencia viva (`WindowProxy`), `window.opener`,
`postMessage` entre ventanas y `window.close()`. Esto reemplaza la semántica *noopener* de la
enmienda 2026-09-30 **solo para allow∩js**; todo otro host sigue sin `open` (SOP por construcción).

Caso que lo motiva: el login OAuth2 en modo popup (Google Identity Services, Auth0 `web_message`,
"Sign in with GitHub/Apple/Microsoft"): la página abre un popup, el proveedor autentica y devuelve el
resultado con `window.opener.postMessage(...)`; la página cierra el popup o el popup se cierra solo.

## 1. Modelo

- Un popup es una **pestaña** de la ventana (como Firefox con `browser.link.open_newwindow=3`), con su
  propio worker confinado. Nunca comparte memoria con su `opener`: TODO cruce lo media el padre.
- **Cada pestaña conserva su worker vivo al aparcarse** (antes el worker era de la ventana y cambiar
  de pestaña lo destruía: el `opener` estaba muerto cuando llegaba el token). Al aparcarse, sus
  timers se congelan (reloj virtual), sus WebSockets y frames siguen siendo suyos; al volver,
  continúa donde estaba, sin recargar. **Excepción:** una pestaña aparcada que es opener de un popup
  todavía abierto sigue recibiendo sus ticks (`win_background_ticks`): Auth0 cierra el popup desde un
  `setTimeout` y GIS sondea `popup.closed` con `setInterval`.
- Los mensajes a una pestaña aparcada se entregan a SU worker en el acto: el padre la trae al primer
  plano de forma invisible (sin repintar), aplica el resultado completo (DOM, navegación, cierre) y
  devuelve la pestaña activa. Una navegación que dispara queda en SU pestaña.
- Las pestañas se identifican por un **uid** estable (las pestañas se reordenan; nunca por índice).

## 2. Módulo puro `popup_link`

Registro de vínculos `{opener_uid, popup_uid, token}`; tope `PL_MAX_LINKS` (32). El token es local
al opener (1..`PL_MAX_TOKEN`), nunca 0 (0 = "mi opener" en el canal del worker).

- `pl_init(t)`.
- `pl_link(t, opener_uid, popup_uid, token)`: 0 / -1 (uid 0, token fuera de rango, popup que ya
  tiene opener, par (opener, token) repetido, tabla llena => fail-closed).
- `pl_opener_of(t, popup_uid, &opener_uid, &token)`: 1 si el popup tiene opener vivo.
- `pl_popup_of(t, opener_uid, token)`: uid del popup o 0.
- `pl_route(t, from_uid, id, &dest_uid, rel, cap)`: `id == 0` => del popup a su opener, `rel` =
  `"w<token>"`; `id > 0` => del opener a su popup `token`, `rel` = `"o"`. Sin vínculo => -1.
- `pl_gone(t, uid, out, cap)`: la pestaña `uid` se cerró. Quita todos sus vínculos y escribe las
  notificaciones: a cada opener cuyo popup era `uid`, `{dest=opener, id=token}` ("tu popup se
  cerró": `closed = true`); a cada popup cuyo opener era `uid`, `{dest=popup, id=0}` ("tu opener ya no
  existe": `window.opener = null`). Devuelve cuántas.
- Origen: el padre aplica `fbk_target_admits(target, origenEmisor, origenReceptor)` (la MISMA regla de
  `targetOrigin` que los iframes, `spec/frame_broker.md` §2) con los orígenes ACTUALES de las dos
  pestañas (un popup navega: su origen cambia, el vínculo no). `"*"` entrega; `"/"` mismo origen;
  origen exacto o se descarta en silencio. El origen del emisor lo fija el padre.

### Dado-Cuando-Entonces
- Dado un popup P abierto por O con token 3, cuando P envía con id 0, entonces llega a O con
  `rel = "w3"` y `event.source` es el mismo `WindowProxy` que devolvió `open()`.
- Dado O, cuando envía con id 3, entonces llega a P con `rel = "o"` y `event.source === window.opener`.
- Dado un id sin vínculo (token ajeno, pestaña sin opener), entonces -1: nada se entrega.
- Dado que P se cierra (usuario, `window.close()` o `popup.close()`), entonces O recibe
  `WIN_CLOSED(3)` y `popup.closed === true` **después** de los mensajes que P ya había enviado.
- Dado que O se cierra, entonces P recibe `WIN_CLOSED(0)` y `window.opener` pasa a `null`.
- Dado `targetOrigin` que no coincide con el origen actual del receptor, entonces se descarta.

## 3. Canal del worker (cola mediada `__wsOps`, `spec/js_dom.md` 7f)

| kind | dirección | id | data |
| :-- | :-- | :-- | :-- |
| 8 `WIN_POST` | worker→padre | 0 = opener, >0 = token | `targetOrigin\nJSON` |
| 9 `WIN_CLOSE` | worker→padre | 0 = `window.close()`, >0 = `popup.close()` | vacío |
| 10 `WIN_FOCUS` | worker→padre | token | vacío |
| 11 `WIN_NAV` | worker→padre | token | URL cruda (`popup.location = u`) |
| ev 7 `WIN_MSG` | padre→worker | 0 | `origenEmisor\nrel\nJSON` |
| ev 8 `WIN_CLOSED` | padre→worker | token o 0 | vacío |

- `window.open(u, n, f)` devuelve un `WindowProxy` `{postMessage, close, closed, focus, blur,
  location{href(set), assign, replace}, window, self}` y anota `token\turl` (url vacía =
  `about:blank`). Con `noopener`/`noreferrer` en `f` devuelve `null` y anota token 0.
- **Solo en un gesto del usuario** (clic, tecla, evento): una carga o un timer no abren ventanas
  (igual que antes). El padre descarta los `open` fuera de gesto y devuelve sus tokens en
  `tab_page.open_dropped`; la ventana le manda `WIN_CLOSED` a cada uno, así `popup.closed === true`
  como un popup bloqueado.
- El destino lo resuelve el padre con `ln_resolve` contra la URL de la página, como cualquier
  navegación por JS: `javascript:`/esquemas ajenos no son representables.
- `about:blank` abre la pestaña vacía; un `WIN_NAV` posterior la navega (patrón MSAL/Firebase).
- `window.close()` solo cierra una pestaña abierta por script (tiene opener vivo o lo tuvo); en
  cualquier otra es un no-op (HTML §7.2.2.1 "script-closable").
- El JSON llega como DATO (`JSON.parse`), nunca como código; tope `FBK_MAX_MSG` (1 MiB).
- El bit de opener viaja en el byte de frame de `OP_LOAD` (`0x40`); el worker solo define
  `window.opener` si está puesto. Toda nueva carga del popup lo conserva (el opener sobrevive a la
  navegación, HTML §7.3.1.7).

## 4. Garantías

- Cada ventana sigue siendo un worker confinado; ninguno ve la memoria de otro. Cross-origin no hay
  acceso DOM (no existe la vía), solo `postMessage` mediado con origen fijado por el padre.
- Un host no allow∩js no tiene `open`, `opener` ni canal: sin cambio.
- Fuzzeado (`make fuzz-pl`): secuencias arbitrarias de link/route/gone contra un oráculo.

## 5. Fuera de alcance (declarado)

- Leer `popup.location.href` de un popup del MISMO origen (MSAL lo sondea): el getter lanza
  `SecurityError` siempre.
- `window.name` como canal, `opener.frames[...]`, acceso DOM same-origin entre ventanas.
- Ventana Wayland aparte para el popup (se abre como pestaña).
- Timers de una pestaña aparcada sin popup vivo: congelados (Firefox los ralentiza, no los congela).
- `window.open` desde DENTRO de un iframe (el botón "Sign in with Google" renderizado es un iframe de
  `accounts.google.com`): el worker del frame lo anota pero `frame_host` no lo cursa todavía; además
  el clic dentro de un iframe aún no llega a su worker. Hito siguiente.
- Un `postMessage` emitido en la misma operación que una navegación por JS (`location.href=` tras
  `opener.postMessage`) se pierde: la navegación gana (`apply_click_result` vuelve antes de las ops).
