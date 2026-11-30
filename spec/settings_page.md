# settings_page (`stp_`) — `about:preferences`

Módulo puro: construye la página de ajustes (HTML + CSS + JS propios, todo escapado) desde
una instantánea del estado, y decodifica lo que esa página envía. Sustituye al formulario
plano de `about:config` (`idn_render_page`), que sigue como alias.

## Por qué

Los ajustes persistentes vivían como casillas en el menú hamburguesa y la identidad en una
página sin estilo. Firefox: los ajustes son una página HTML/JS con categorías a la izquierda,
aplicación instantánea y buscador. Freedom hace lo mismo **sin** abrir capacidades nuevas.

## Categorías

`general` (apariencia, contenido), `privacy` (JavaScript, historial, sitios, auto-allow de
CDN, garantías fijas), `network` (Tor, I2P), `identity` (User-Agent, idiomas, geolocalización
fija), `about` (motor y versión). Una sola visible; la barra lateral cambia de categoría.

## Contrato

```c
size_t   stp_render(const stp_state *s, char *out, size_t cap);   /* 0 = no cabe / error */
void     stp_parse(const char *query, const char *token, stp_changes *out);
stp_cat  stp_cat_from_name(const char *name, size_t n);
int      stp_token_ok(const char *a, const char *b);              /* tiempo constante */
```

- `stp_render` escapa TODO texto que no sea literal del módulo (UA, idiomas, nombres de host):
  `& < > " '`. Nunca escribe más de `cap` bytes; si no cabe devuelve 0 y `out[0] = '\0'`.
- Cada categoría con casillas es su propio formulario y lleva `f=<categoría>` («formulario
  completo de esa categoría»: una casilla ausente de ESA categoría significa APAGADA; las de
  otras categorías no se tocan). Hay además dos formularios de acción (borrar historial,
  restablecer identidad). Todos llevan `tok`.
- `stp_parse` es fail-closed: sin `tok` correcto (`STP_TOKEN_LEN` hex, comparado en tiempo
  constante) **no aplica nada**; solo devuelve la categoría a mostrar. Un valor desconocido de
  un campo enumerado (`theme`, `js`) lo deja sin cambiar. Las claves de identidad (`ua`,
  `lang`, `lat`, `lon`, `acc`, `aa*`) se marcan para que el llamador las pase a
  `idn_apply_query` (dueño de su validación).

## Aplicación

- El llamador (ventana) aplica `stp_changes` sobre su estado real y persiste el perfil.
- Un clic en una casilla o radio de la página interna envía su formulario en el acto
  (aplicación instantánea); un campo de texto se aplica con `Enter` o con *Save*.
- El envío **no** crea entrada de historial: la entrada sigue siendo `about:preferences`
  (con la categoría), así Atrás/Recargar nunca re-aplican un envío viejo.

## Seguridad (Dado-Cuando-Entonces)

- **Dado** una página remota, **cuando** enlaza o redirige a `about:preferences?tok=…&js=on`,
  **entonces** nada cambia: `ln_resolve` bloquea `about:` y, además, el token es por proceso
  (aleatorio, `getrandom`) y solo vive en el DOM de la página interna.
- **Dado** `about:preferences?js=on` tecleado por el usuario sin token, **entonces** se muestra
  la página y no se aplica nada.
- **Dado** la página interna, **entonces** su JS corre en el worker confinado como cualquier
  otro, **sin red** (`wc_derive` con `internal`: js + css, nunca net/cookies/imágenes).
- **Dado** un host con `<script>` en `allow.conf` (texto controlado por el usuario o por el
  auto-allow), **entonces** se muestra escapado, nunca como marcado.

## JS de la página

Mejora progresiva: sin JS la página funciona (enlaces de categoría recargan la página,
casillas aplican al clic). Con JS: cambio de categoría sin recarga (actualiza el campo oculto
`cat`) y «Find in Settings», que filtra las filas por texto en todas las categorías.

## Fuera de alcance

Editar/quitar hosts de las listas (se ven; se añaden desde el panel del sitio y los atajos),
`<select>` desplegable, ajustes de la consola Freebug.
