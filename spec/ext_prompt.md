# ext_prompt (`xpr_`) y addon_api (`aap_`) — instalar una extensión desde su página, como en Firefox

> Tanda 157. «Add to Firefox» sacaba al usuario de la página y lo llevaba a `about:preferences`; al volver,
> la página de Mozilla seguía ofreciendo «Add to Firefox» para una extensión ya instalada.

## Qué se ve

Un panel anclado bajo la barra de direcciones, sobre la página que lo pidió: descarga con avance →
«Add "X"?» con sus permisos en las palabras de Firefox → «"X" was added». En addons.mozilla.org el botón
de la página pasa a «Remove» sin recargar (`navigator.mozAddonManager`).

## `ext_prompt` — puro: contenido, geometría y hit-test

- `xpr_build(in, win_w, win_h, anchor_x, top, measure, ctx, out)`: `in->stage` elige el contenido;
  pintor y puntero leen el MISMO `out`. `xpr_hit(p, x, y)`: acción, `XPR_HIT_PANEL` o `XPR_HIT_OUTSIDE`.
- Permisos: `in->perms` es `xi_info.perms`. Los que Firefox no anuncia (`storage`, `alarms`, `menus`…)
  no se anuncian; `<all_urls>`, `*://*/*` y equivalentes dan UNA fila; una lista truncada (`...`) lo dice.
- **Nada se esconde**: si las filas no caben, la última dice cuántas faltan, y los botones siempre caben.
- El nombre es hostil: sin controles ni marcas bidireccionales (U+200E/F, U+202A–E, U+2066–9), y acotado.
- `xpr_armed(shown_ms, now_ms)`: **Add** no responde hasta `XPR_ARM_MS` después de aparecer (el retardo de
  seguridad de Firefox): una página no puede hacer coincidir un clic del usuario con el botón.

Filas nuevas (tanda 160): `sha256` (hex del paquete, en monoespaciada), `warn` (frase del navegador, nunca del
paquete, antes de los botones) y «+N more» tras los permisos (`perms_more`). `spec/ext_install.md` «Procedencia».

## `addon_api` — puro: quién puede pedir y qué

`navigator.mozAddonManager` existe solo en un documento de nivel superior de `https://addons.mozilla.org`.
El worker lo instala; **el padre vuelve a decidir** con `aap_origin_ok(cur_top)` sobre la URL que él conoce.

| Petición (`TAB_WS_ADDONS`) | Respuesta (`TAB_WSE_ADDONS`, mismo id) |
| :-- | :-- |
| `get\nID` | `addon\nID\nVERSION\n0|1\nNOMBRE` o `none` |
| `install\nURL\nHASH` | `progress\nN\nT`…, `downloaded`, y una de `installed\nID`, `cancelled`, `failed\nCODE` |
| `enable\nID\n0|1`, `uninstall\nID` | `ok` / `no` |

Cambio de estado (también desde Ajustes): id 0, `changed\nonInstalled|onUninstalled|onEnabled|onDisabled\nID`.

`aap_parse` falla cerrado: verbo desconocido, campos de más o de menos, bytes de control, URL que no sea de
`https://addons.mozilla.org/`, hash que no sea vacío o `sha256:` + 64 hex. El paquete cuyo SHA-256 no coincide
no se ofrece.

## Garantías

- Ninguna petición de la página instala nada: siempre hace falta el clic del usuario en **Add**.
- `enable`/`uninstall` tocan solo lo que el usuario instaló; una carpeta de desarrollo no se borra nunca.
- Una petición a la vez: otra mientras hay panel recibe `failed`.

## Dado-Cuando-Entonces

- Dado `perms = "storage, tabs, <all_urls>"`, entonces dos filas: todas las webs y las pestañas.
- Dado `perms = "https://*.example.com/*"`, entonces «Access your data for sites in the example.com domain».
- Dado 40 permisos y una ventana de 300 px de alto, entonces la última fila dice «And N more permissions» y Add cabe.
- Dado un nombre con U+202E, entonces el título no lo contiene.
- Dado `install` desde `https://addons.mozilla.org.evil.example/`, entonces no hay respuesta ni panel.
- Dado un clic a los 100 ms de aparecer, entonces no instala.

## Fuera de alcance

Verificar la firma de AMO; temas y paquetes de idioma (se rechazan al validar el manifest).
