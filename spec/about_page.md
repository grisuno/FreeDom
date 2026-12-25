# about_page (`ab_`) — páginas internas del navegador

Módulo puro, sin I/O. Una sola respuesta a «¿esta dirección es una página interna, y cuál?».
Antes vivía en cinco `strcmp` dispersos (omnibox, `do_load`, `browser_navigate`, chrome) y
`about:config` tecleado en la barra caía en una **búsqueda web**: la consulta salía a
DuckDuckGo. Un nombre interno nunca debe abandonar la máquina.

## Contrato

```c
ab_page ab_classify(const char *url, const char **query);
const char *ab_canonical(ab_page p);
```

| Entrada | Página | Canónica |
| :-- | :-- | :-- |
| `about:blank` | `AB_BLANK` | `about:blank` |
| `about:preferences`, `about:settings`, `about:config` | `AB_PREFERENCES` | `about:preferences` |
| `about:bookmarks`, `about:history` | `AB_BOOKMARKS` | `about:bookmarks` |
| `about:addons` | `AB_ADDONS` (los ajustes, abiertos en Extensions) | `about:addons` |
| cualquier otra cosa (incluido `about:foo`, `ABOUT:x` sin match, `about:preferencesX`) | `AB_NONE` | — |

- El nombre se compara sin distinguir mayúsculas (`About:Preferences` = Firefox).
- Tras el nombre solo puede venir fin, `?consulta` o `#fragmento`; `*query` apunta al texto
  tras `?` (sin el `#`), o `NULL` si no hay.
- `NULL` ⇒ `AB_NONE`.

## Garantías (Dado-Cuando-Entonces)

- **Dado** `about:config` tecleado en la barra, **cuando** se confirma, **entonces** abre la
  página de ajustes y no se emite ninguna petición de red.
- **Dado** `about:preferencesevil` o `about:prefs`, **entonces** `AB_NONE` (sin prefijos laxos).
- **Dado** `javascript:` o `file:`, **entonces** `AB_NONE` — el omnibox sigue convirtiéndolos
  en búsqueda (`url_omnibox`).
- Una página remota **no** puede navegar a una interna: `ln_resolve` sigue bloqueando el
  esquema `about:`; solo el usuario (barra, menú, atajo) o una página interna llega a ellas.

## Fuera de alcance

`about:downloads`, `about:addons`, `about:about`.
