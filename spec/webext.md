# webext — extensiones WebExtension (Firefox / Chrome / Brave), hito 1: `content_scripts`

> Tanda 129. Módulos: `json_lite` (`jsl_`, puro), `webext` (`wx_`, puro), `webext_store`
> (`wxs_`, lado confiable, I/O de disco). Objetivo del dueño: «poder usar los plugins de
> Firefox y Brave o Chrome».

## 1. Alcance

Una extensión WebExtension es un directorio (o un `.xpi`/`.crx`/`.zip`, §8) con un
`manifest.json` (MV2 o MV3). Este hito ejecuta la parte que más extensiones usan y que no
exige un proceso de fondo: **`content_scripts`** — hojas CSS y scripts JS que el navegador
inyecta en las páginas cuya URL coincide con sus patrones.

Hitos posteriores: `declarativeNetRequest` (`spec/dnr.md`) y fondo clásico con
`runtime.sendMessage`/`onMessage`/`tabs.sendMessage` (`spec/ext_background.md`).

Popup y páginas propias: `spec/ext_pages.md`. Inyección con resultados: `spec/ext_inject.md`. Menú
contextual: `spec/ext_menu.md`.

**Fuera de alcance (abierto):** `webRequest` completo (filtros por `frameId`, eventos de cabecera,
`filterResponseData`), `redirect.transform`/`regexSubstitution` de DNR, `browser.menus.onShown`.

## 2. Instalación

`<dir>/extensions/<nombre>/manifest.json` para cada directorio de `host_conf`
(`$FREEDOM_HOSTS_DIR`, `~/.config/freedom`, el de la distribución). Se cargan una vez al
arrancar, en orden alfabético de nombre de directorio. No hay instalación desde la red: el
usuario copia la extensión (Zero Trust: nada se descarga solo).

## 3. Manifest (`wx_manifest_parse`, puro)

| Campo | Uso |
| :-- | :-- |
| `manifest_version` | 2 o 3; otro valor ⇒ `WX_ERR_VERSION` |
| `name`, `version`, `description` | texto; `__MSG_x__` se resuelve con `_locales` |
| `default_locale` | locale de `_locales/<loc>/messages.json` (si falta: `en`) |
| `browser_specific_settings.gecko.id` / `applications.gecko.id` | id; si falta, `nombre-del-directorio` saneado |
| `content_scripts[]` | `matches` (obligatorio), `exclude_matches`, `include_globs`, `exclude_globs`, `css`, `js`, `run_at`, `all_frames` |

JSON con comentarios `//` y `/* */` aceptado (Chrome los tolera). Cotas: manifest
≤ 1 MiB, ≤ 64 entradas `content_scripts`, ≤ 32 patrones y ≤ 32 archivos por entrada,
profundidad JSON ≤ 64, ≤ 65 536 nodos. Una ruta de archivo con `..`, absoluta, con `\`, NUL
o componente vacío se **rechaza la entrada entera** (fail-closed: nunca se lee fuera del
directorio de la extensión).

## 4. Patrones (`wx_match_pattern`, `wx_glob`, puros)

Gramática de *match patterns* (Chrome/Firefox): `<all_urls>`; `scheme://host/path` con
`scheme` ∈ {`*`,`http`,`https`,`file`,`ws`,`wss`} (`*` = http|https|ws|wss), `host` = `*`,
`*.dominio` (incluye el propio dominio) o exacto, sin puerto (un puerto en la URL no
cambia la decisión), `path` con `*` como comodín. Un patrón mal formado no coincide con
nada. Globs (`include_globs`/`exclude_globs`): `*` y `?` sobre la URL entera. Un script
se inyecta si coincide algún `matches` Y (no hay `include_globs` O coincide alguno) Y
ninguno de `exclude_matches`/`exclude_globs`. La URL nunca incluye el `#fragmento`.

## 5. Paquete por carga (`wx_bundle_*`, puro)

Por cada carga, el padre elige (`wxs_bundle_for(url, is_frame)`) y serializa:
`"WXB1"` · `u32 n` · `n ×` { `u8 kind` (1 css, 2 js, 3 meta) · `u8 run_at` (0 start,
1 end, 2 idle) · `u16 ext` · `u32 len` · bytes }. Total ≤ `WX_MAX_BUNDLE` (64 MiB; un archivo ≤ 16 MiB, una lista ≤ 4096 patrones: con 4 MiB y 32 perdían sus scripts en silencio Return YouTube Dislike, ClearURLs y Grammarly); lo
que no cabe se descarta por extensión entera (nunca un script truncado). El worker lo
decodifica completo (`wx_bundle_decode`) antes de usarlo: cualquier inconsistencia
(tamaño, kind, índice, cota) ⇒ el paquete entero se ignora.

| Dado | Cuando | Entonces |
| :-- | :-- | :-- |
| una extensión con `matches: ["*://*.example.org/*"]`, `css: ["a.css"]` | se carga `https://www.example.org/x` | la hoja se aplica |
| la misma | se carga `https://example.com/` | nada se inyecta |
| `all_frames` ausente | se carga un iframe | nada se inyecta en el iframe |
| `js` con `run_at: document_start` | la página tiene JS activo | corre antes del primer script de la página |
| `js` sin `run_at` (= idle) | la página tiene JS activo | corre tras todos los scripts de la página |
| cualquier `js` | la página NO tiene JS activo | **corre igual** (como Firefox con `javascript.enabled=false`); los scripts de la PÁGINA siguen sin correr |
| un paquete corrupto | el worker lo decodifica | se ignora entero, la página carga igual |

Una META con un byte NUL se rechaza: su JSON se empalma en un programa (hallado por `fuzz-wx`, tanda 158).

## 6. Ejecución en el worker

**CSS:** las hojas van al frente del CSS externo (Firefox y Chrome las insertan como hojas
de autor de menor precedencia que las de la página: con igual especificidad gana la
página; `!important` gana). Se aplican aunque `caps.css` esté apagado: son del usuario,
no del autor. El gate de presentación (`render_doc`) es de toda la vista, así que una
extensión con CSS para la página abre su **presentación** (`wc_caps.ext_styles` →
`wc_render_caps().css`), nunca la red: `<link rel=stylesheet>` sigue tras `caps.css`, y el
modo lectura sigue ganando. Abierto: etiquetar cada declaración por origen para abrir solo
la del usuario. Un `url()` de imagen pasa por el gate de imágenes de siempre.

**JS:** corre aunque la página no ejecute JS (Firefox ejecuta los content scripts con
`javascript.enabled=false`): es código que el usuario eligió, en el contexto no confiable
de la página (sin red, lectura de lienzo envenenada). Sin JS de página no hay ticks, así
que un `setTimeout` de la extensión no dispara (abierto). Los archivos de una extensión se
evalúan uno a uno, como scripts clásicos, en SU mundo: comparten ámbito global entre sí y entre fases, un
archivo que lanza no detiene al siguiente. El presupuesto de reloj es el de la página. Sin
capacidades nuevas: el worker sigue confinado, sin socket, sin disco.

API expuesta (`browser` = `chrome`): `runtime.id`, `runtime.getManifest()`,
`runtime.getURL(p)` (`moz-extension://<id>/p`, no servida), `runtime.sendMessage` (rechaza
con «Could not establish connection. Receiving end does not exist.», como Firefox sin
receptor), `runtime.onMessage` (inerte), `i18n.getMessage` (con `$1…$9` y
`placeholders`), `i18n.getUILanguage()` = `en-US`, `storage.local|sync|session`
(`get/set/remove/clear`, promesa y callback; **en RAM por carga**, abierto: persistencia
cifrada en el perfil).

**Mundo aislado (`WX_WORLD`, `wx_js_world`):** cada extensión tiene por documento un realm propio
(`js_world_open`, `spec/js_sandbox.md` §7c.2) con sus propios built-ins: una página que altera
`Array.prototype` o `JSON.parse` no altera los de la extensión, y nada que la extensión defina es visible para la
página.

- El mundo se abre en `document_start`, antes del primer script de la página, y captura ahí los nombres
  de plataforma (`document`, `fetch`, `setTimeout`…). El global de la página se le entrega una vez como `__page`, que
  el preludio toma y borra.
- `browser` y `chrome` son globales del mundo; en la página no existen.
- El DOM es el mismo objeto en los dos mundos (el motor tiene un envoltorio por nodo). Consecuencia: una función
  del mundo entregada a un nodo es alcanzable por la página; `Function.prototype.constructor` del mundo (y los de
  generadores y asíncronas) es el `Function` de la PÁGINA, así que por ahí no se llega a `browser`.
  Diferencia con Firefox: no hay *Xray*; una propiedad que la página ponga en un nodo la ve la extensión.
- `Symbol.hasInstance` de los built-ins comunes acepta objetos del realm de la página.
- Un oyente de `message` recibe `e.source === window` para los mensajes de la propia ventana.
- Un rechazo sin manejar del mundo va a la consola, nunca al `unhandledrejection` de la página.

## 6b. Verificado

- Suites: `test_json_lite` (7), `test_webext` (10, E2E por worker real: CSS, `run_at`,
  i18n, `getManifest()` localizado, sin global `chrome`, paquete corrupto ignorado),
  `test_webcaps` (presentación sin red).
- Ventana real (weston): la extensión oficial de Chrome `tutorial.reading-time`
  (chrome-extensions-samples) pinta «⏱ 14 min read» bajo el `<h1>` de
  developer.chrome.com, igual que en Chrome.
- `fuzz-wx` halló que `*` del patrón se tomaba como literal si la URL tenía `*` (arreglado,
  test de regresión).

## 6c. Mundos de los scripts (tanda 158)

| Mundo | Quién lo pide | API de extensión |
| :-- | :-- | :-- |
| `ISOLATED` | `content_scripts`, `scripting`, `contentScripts.register` | sí |
| `MAIN` | `"world": "MAIN"` en el manifest o al registrar | no: corre en la página |
| `USER_SCRIPT` | `userScripts.register` | no: un mundo **por script** |

- Un script de usuario ve los nombres de plataforma y la página por `wrappedJSObject`/`unsafeWindow`, nunca `browser`.
- En MV2, `user_scripts.api_script` corre antes en el mundo aislado y recibe en `userScripts.onBeforeScript` el global del
  mundo del script (`WX_USER_GLOBAL`, que toma y borra), con lo que `defineGlobals` entrega las `GM_*`.
- Una entrada puede ser texto (`{"code":"…"}`); lo registrado se valida entero (`wx_cscripts_parse`) y una entrada inválida se
  descarta. Tope: `WX_MAX_REGISTERED` por extensión.

Verificado en la ventana real: Violentmonkey y Tampermonkey instalan un script de usuario y lo ejecutan.

## 7. Garantías

- Nada de la extensión toca la red ni el disco desde el worker; el padre lee solo dentro
  del directorio de la extensión, archivos regulares ≤ 4 MiB (`O_NOFOLLOW`).
- Ninguna extensión cambia la política de red, cookies, allowlist ni identidad.
- El manifest, el paquete y los patrones son entrada hostil: puros, acotados, fuzzeados
  (`fuzz-jsl`, `fuzz-wx`).

## 8. Paquetes `.xpi` / `.crx` / `.zip` (hito 2, módulo `zip_read`, `zr_`)

Un archivo `<dir>/extensions/<nombre>.xpi|.crx|.zip` es una extensión empaquetada: el mismo
árbol que un directorio, dentro de un ZIP (`.crx` lleva antes la cabecera `Cr24` v2 o v3,
que se salta; su firma no se verifica: el archivo lo puso el usuario, igual que un
directorio). `zr_` es puro sobre memoria; descomprime con zlib (`inflate` crudo, ya
cargado en el proceso por libpng/curl: ninguna superficie nueva escrita a mano) y solo en
el lado confiable.

| Dado | Cuando | Entonces |
| :-- | :-- | :-- |
| un ZIP válido con entradas *stored* o *deflate* | se abre | cada archivo se lee por su nombre exacto, CRC-32 comprobado |
| una entrada cuyo nombre no pasa `wx_path_ok` (`../x`, `/abs`, `a\\b`) | se abre | la entrada no existe para el lector (nunca se escribe a disco: no hay *zip-slip*) |
| una entrada cifrada, ZIP64, multi-disco o con método ≠ 0/8 | se lee | no se puede leer (el script que la nombra queda desactivado) |
| tamaño declarado ≠ real, CRC distinto, desbordamiento de cota | se lee | rechazo |
| una bomba (ratio absurdo) | se lee | la salida se corta en `WX_MAX_FILE_BYTES` y la entrada se rechaza |
| `.crx` con cabecera truncada o desconocida | se abre | rechazo entero |

Cotas: archivo ≤ 64 MiB, ≤ 4096 entradas, nombre ≤ 255 bytes, archivo extraído ≤
`WX_MAX_FILE_BYTES` (manifest ≤ `WX_MAX_MANIFEST`). Fuzzeado (`fuzz-zr`, 7,6 M en 30 s, con
oráculo: todo nombre listado pasa `wx_path_ok`, lo extraído respeta la cota). `test_zip_read`
(6, rojo comprobado con mutantes: CRC, rutas) y `test_store_loads_packages`. Verificado en la
ventana real: la extensión `reading-time` empaquetada como `.xpi` pinta su insignia.
