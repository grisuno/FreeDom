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
| `perms` | `permissions` + `host_permissions` + los `matches` de `content_scripts` (`optional_*` no), sin repetir, separados por `, `, truncado con `…` |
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

## Orquestador (GUI, `gui/bui_addons.c`)

- Una navegación cuya respuesta cumple `xi_offer` no se guarda como descarga: si `xi_check` acepta, se
  abre el panel de `spec/ext_prompt.md` sobre la página que sigue en pantalla. **Add** escribe el paquete
  atómico 0600 y **Cancel** lo descarta. Nunca se instala sin el clic.
- Cada extensión instalada tiene **Remove**, que borra su archivo o lo mueve aparte.
- Si `xi_check` rechaza, se guarda como una descarga normal y la barra de estado dice por qué.
- **Sin reiniciar** (`ext_reload`): instalar, quitar o apagar una extensión para los fondos
  (su `storage` se guarda), lee un almacén nuevo y los vuelve a arrancar. El almacén viejo se
  **retira, nunca se libera** hasta cerrar la ventana: un hilo de carga (`p->wx`) o un iframe
  (`fh_set_extensions`) pueden tenerlo todavía. Coste acotado por los clics del usuario.
- La lista muestra el nombre del manifest (`wxs_name` por id = nombre del archivo sin sufijo).

Un `.xpi`/`.crx` abierto desde el disco (`file://`, el botón «Install from file») pasa por el mismo panel
que uno descargado (`addons_offer_file`): antes la ventana enseñaba sus bytes. Su procedencia es «a file on
this computer».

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

## Procedencia y texto hostil (tanda 160)

- **Nada invisible en el panel:** nombre, versión, host de origen y patrones pasan por `u8_label`
  (`utf8_step.h`): controles, controles de dirección (U+202A–202E, U+2066–2069, marcas LRM/RLM/ALM) y anchos
  cero se quitan. «Update‮…» no puede leerse al revés.
- **`default_locale`** nombra un directorio de `_locales/`: solo letras, dígitos, `_`, `-` (`wx_locale_ok`);
  `.`, `..`, `/`, `\\` y controles hacen el paquete inválido.
- **Permisos que no caben:** se listan enteros y se cierra con «+N more» (`perms_more`); un patrón de host
  nunca se corta con «...» (cortado, `*://*.bank.com` se lee como otra cosa).
- **Pin** (`ext_pin`, `xpn_`, puro): por id se guarda versión, SHA-256 y procedencia, sellado en el perfil.
  Primer uso = confianza (TOFU). Otro paquete con el mismo id avisa **antes** de Add si viene de otro sitio
  (sin firma que lo pruebe), si dice la misma versión con otro contenido, si es una versión anterior o si
  pide permisos que el instalado no tenía. Quitar la extensión olvida su pin.
- El panel muestra siempre el SHA-256 del paquete y de dónde viene («a file on this computer» si es local).

## Fuera de alcance

- Verificar firmas de AMO o de la Chrome Web Store (los paquetes los elige el usuario).
- Actualizaciones automáticas.
- `webRequest`/`webRequestBlocking` (uBlock Origin clásico de AMO se instala y carga, pero no
  bloquea hasta ese hito; uBlock Origin Lite sí, por DNR).
- Recargar las páginas ya abiertas: la extensión se aplica a lo que se abre después.
