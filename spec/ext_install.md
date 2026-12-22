# ext_install (`xi_`) — instalar una extensión desde la interfaz

> Tanda 140. Antes, la página de ajustes decía que Freedom usa paquetes de Firefox/Chrome
> pero la única forma de instalar uno era copiarlo a mano en `<config>/extensions/`.

## Propósito

Decidir, **sin I/O**, si una respuesta de red es un paquete de extensión que se le puede
ofrecer al usuario para instalar, validarlo entero en memoria y describir lo que pide, para
que el orquestador (la ventana) solo tenga que preguntar, escribir el archivo y recargar.

Mismo camino de lectura que `webext_store`: `zr_crx_payload` → `zr_open` → `manifest.json`
(≤ `WX_MAX_MANIFEST`) → `wx_manifest_parse`. Un paquete que `xi_check` acepta es uno que
`webext_store` carga.

## Entradas / salidas

- `int xi_offer(const char *url, const char *content_type)` → 1 si la respuesta es un
  paquete: `Content-Type` `application/x-xpinstall` o `application/x-chrome-extension`
  (parámetros ignorados, sin distinguir mayúsculas), o el **camino** de la URL (sin query ni
  fragmento) termina en `.xpi` o `.crx`. 0 en cualquier otro caso (NULL incluido).
- `xi_status xi_check(const uint8_t *data, size_t len, xi_info *out)`.

`xi_info` (todo NUL-terminado, acotado, ASCII imprimible salvo `name`, que es UTF-8 sin
caracteres de control):

| Campo | Contenido |
| :-- | :-- |
| `id` | id del manifest (gecko) o, sin él, el nombre saneado |
| `name` | nombre visible, con `__MSG_x__` resuelto por `_locales/<default_locale>` |
| `version` | `version` del manifest |
| `file` | nombre de archivo en `extensions/`: `<stem>.xpi` o `<stem>.crx`, `stem` ⊂ `[A-Za-z0-9._@-]`, sin empezar por `.`, ≤ `XI_STEM_MAX` |
| `perms` | `permissions` + `host_permissions` (+ `optional_*` no), separados por `, `, truncado con `…` |
| `manifest_version` | 2 o 3 |

El `stem` es el id cuando el manifest trae uno de gecko, y si no el nombre saneado: así el id
que `webext_store` deriva del nombre de archivo coincide con `xi_info.id`.

## Errores

| Código | Cuándo |
| :-- | :-- |
| `XI_ERR_NULL` | `data`/`out` NULL |
| `XI_ERR_SIZE` | `len` 0 o mayor que `ZR_MAX_ARCHIVE` |
| `XI_ERR_PACKAGE` | cabecera CRX mal formada o no es un ZIP dentro de las cotas |
| `XI_ERR_MANIFEST` | sin `manifest.json`, ilegible, o `wx_manifest_parse` lo rechaza |
| `XI_ERR_NAME` | ningún `stem` seguro posible (id y nombre vacíos tras sanear) |

En error `*out` queda a cero.

## Garantías

- Puro: sin red, sin disco, sin estado global; reentrante.
- Nada del paquete elige un camino: el `stem` sale de un alfabeto cerrado, nunca contiene `/`
  ni empieza por `.`; el orquestador lo une al directorio con `dl_build_path`-like y
  `O_NOFOLLOW|O_EXCL`.
- Fuzzeado (`make fuzz-xi`) con oráculo: todo paquete aceptado lo carga `webext_store` con el
  mismo id.

## Orquestador (GUI)

- Una navegación cuya respuesta cumple `xi_offer` no se guarda como descarga: si `xi_check`
  acepta, se abre `about:preferences` → Extensiones con «Add *name* *version*?» y sus permisos;
  **Add** escribe el paquete atómico 0600 (`O_EXCL`; si ya existe ese archivo se reemplaza
  solo tras confirmar) y **Cancel** lo descarta. Nunca se instala sin el clic.
- Cada extensión instalada tiene **Remove**, que borra su archivo o lo mueve aparte.
- Si `xi_check` rechaza, se guarda como una descarga normal y la barra de estado dice por qué.
- **Sin reiniciar** (`ext_reload`): instalar, quitar o apagar una extensión para los fondos
  (su `storage` se guarda), lee un almacén nuevo y los vuelve a arrancar. El almacén viejo se
  **retira, nunca se libera** hasta cerrar la ventana: un hilo de carga (`p->wx`) o un iframe
  (`fh_set_extensions`) pueden tenerlo todavía. Coste acotado por los clics del usuario.
- La lista muestra el nombre del manifest (`wxs_name` por id = nombre del archivo sin sufijo).

## Dado-Cuando-Entonces

- Dado un `.xpi` con `browser_specific_settings.gecko.id = "a@b"`, nombre `Demo`, versión
  `1.2`, permisos `storage` y host `<all_urls>`, cuando `xi_check`, entonces `XI_OK`,
  `id = a@b`, `file = a@b.xpi`, `perms = "storage, <all_urls>"`.
- Dado un `.crx` v3 sin id de gecko y nombre `__MSG_appName__` con `messages.json`
  `{"appName":{"message":"My Ext"}}`, entonces `name = My Ext` y `file = My_Ext.crx`.
- Dado un ZIP sin `manifest.json`, entonces `XI_ERR_MANIFEST`.
- Dado `"Cr24"` con cabecera truncada, entonces `XI_ERR_PACKAGE`.
- Dado `id = "../../etc"`, entonces el `stem` no contiene `/` ni empieza por `.`.
- Dado `url = https://x/a.xpi?x=.html`, `ctype = application/octet-stream`, entonces
  `xi_offer = 1`; dado `https://x/a.html?f=b.xpi`, entonces 0.

## Fuera de alcance

- Verificar firmas de AMO o de la Chrome Web Store (los paquetes los elige el usuario).
- Actualizaciones automáticas.
- `webRequest`/`webRequestBlocking` (uBlock Origin clásico de AMO se instala y carga, pero no
  bloquea hasta ese hito; uBlock Origin Lite sí, por DNR).
- Recargar las páginas ya abiertas: la extensión se aplica a lo que se abre después.
