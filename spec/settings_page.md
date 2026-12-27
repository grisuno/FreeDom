# settings_page (`stp_`) — `about:preferences`, panel nativo

Módulo puro: modelo, geometría y hit-test del panel de ajustes. **No es una página web**: lo pinta
la ventana con Cairo (`gui/bui_settings.c`), como el menú y el panel del sitio.

- **Dónde se guardan las listas** (Sites, y Privacy junto a la contraseña): `lists_home`/`lists_files` deciden el texto y el
  único botón que cabe, «Encrypt these lists» o «Keep them as text files» (`spec/site_lists.md`). Sin nada donde guardar, ninguno.

## Por qué (decisión del dueño, 2026-12-18)

Los ajustes eran HTML/CSS/JS del propio navegador renderizado por el worker confinado. Al primer
fallo (worker caído, tope del formulario, CSS sin aplicar) se veía una página web rota, no una
aplicación; y las listas de sitios solo se editaban en archivos. Un panel nativo:

- no depende del worker, del parser ni de la red: no tiene forma de «no cargar»;
- no tiene superficie de ataque: desaparecen el formulario, el token por proceso, el decodificador
  de consultas y el perfil de capacidades `internal` de `webcaps`. Una URL
  `about:preferences?js=on` **no tiene forma de cambiar nada**: solo `?cat=` elige la categoría;
- administra lo que antes vivía en archivos o variables de entorno.

## Categorías

`general` (tema, colores, contenido, zoom, desplazamiento suave, buscador), `sites` (allow.conf / js.conf /
block.conf: buscar, añadir, quitar), `privacy` (JavaScript, historial, caché, auto-allow, garantías
fijas), `network` (Tor, I2P, huella TLS de navegador), `identity` (UA, idiomas, ubicación),
`extensions` (activar/desactivar, opciones), `about` (motor y atajos).

## Contrato

```c
void  stp_build(const stp_state *s, double w, double scroll,
                stp_measure m, void *ctx, stp_layout *out);
const stp_item *stp_hit(const stp_layout *l, double x, double y);   /* solo interactivos */
int   stp_step(const stp_layout *l, int from, int dir);             /* foco con Tab */
int   stp_find(const stp_layout *l, stp_act act, int arg);
size_t stp_wrap(const char *s, double w, stp_font f, stp_measure m, void *ctx, size_t *len);
stp_cat stp_cat_from_query(const char *query);
```

- **Una sola geometría** para pintor, puntero y teclado. Coordenadas relativas a la esquina del área
  de contenido. La barra lateral es fija; el resto se desplaza (`item.fixed`, `y` ya sin `scroll`).
- **Dado** un ancho < `STP_COMPACT_W`, **entonces** la barra lateral muestra solo iconos y no hay buscador.
- **Dado** texto en el buscador, **entonces** se muestran los grupos de TODAS las categorías que lo
  contienen (título, ayuda o filas; sin distinguir mayúsculas), cada uno bajo su categoría.
- **Dado** un conjunto de hosts mayor que `STP_MAX_HOSTS`, **entonces** se listan los primeros y se
  dice cuántos faltan: se escribe para filtrar.
- Nunca escribe más de `STP_MAX_ITEMS` elementos; tamaños no finitos o negativos cuentan como 1.
- Dos elementos interactivos nunca se solapan; `stp_hit` devuelve el que contiene el punto o NULL.

## Aplicación

Todo interruptor o radio se aplica al pulsarlo y se guarda en el perfil cifrado. La identidad se
aplica con *Save* o `Enter`; un valor inválido se dice **junto al botón** y el anterior se conserva.
`Tab`/`Mayús+Tab` mueven el foco, `Espacio`/`Enter` activan, `Ctrl+F` va al buscador, `Esc` lo vacía.

## Buscador

Un grupo «Search» en `general` con un radio por motor (`STP_ACT_ENGINE`, arg = `url_search_engine`;
`stp_state.engine`). Se guarda en el perfil como número (`search=`; fuera de rango ⇒ DuckDuckGo).

- **Dado** que el usuario elige un motor cuyo host no está en `allow.conf`/`js.conf`, **entonces** se
  añade a las dos listas del usuario (misma escritura atómica que «Add») y la nota del grupo lo dice;
  sin eso el motor elegido fallaría por la política TLS estricta o no correría su JS.
- **Dado** que la escritura falla, **entonces** el motor NO cambia y la nota dice por qué (fallar
  cerrado: nunca queda elegido un buscador que no puede cargar).

## Listas de sitios

Las listas son acumulativas (`$FREEDOM_HOSTS_DIR`, `~/.config/freedom`, las del paquete). Quitar un
host de una lista de solo lectura exige decir «no»: una línea `!host` en el archivo del usuario lo
anula en esa lista **venga de donde venga** (`spec/hostblock.md`). Añadir un host borra su `!host`;
quitarlo borra sus líneas propias y solo escribe `!host` si sigue estando en otra. La reescritura es
atómica (temporal + `rename`, 0600) y conserva comentarios y las demás líneas (`he_rewrite`, puro).

## Fuera de alcance

Selección de texto con el ratón en los campos, reordenar listas, atajos configurables.

## Veto a Google y versión (tanda 160)

- «Look up site names over an encrypted connection» (`STP_OPT_DOH`, `prefs.doh`, apagado por defecto: nombra a un
  tercero, Quad9): `sf_config.doh` en toda petición sin proxy; si falla, la petición falla.
- «Refuse every Google server» (`STP_OPT_NO_GOOGLE`, `prefs.refuse_google`, apagado por defecto): el
  veto es código (`hb_refuse_google`), se juzga antes que la lista blanca y vale también para páginas de
  confianza. Solo lo aplica la ventana; la línea de comandos no lee preferencias.
- «Version»: el commit con el que se compiló el programa en marcha, para reconocer un binario instalado viejo.

## Contraseña maestra (tanda 169)

- **Dado** `stp_state.lock`, **entonces** Privacy muestra: sin contraseña, los dos campos nuevos y «Set password»; con
  ella, además la actual, «Change password» y «Remove password»; `STP_LOCK_NA` (la sesión no guarda nada), una frase y
  ningún control. El resultado del último cambio (`pw_note`) va encima de los campos, que aparecen y desaparecen.
- **Dado** un campo de contraseña, **entonces** `stp_item.secret`: el pintor dibuja puntos y nunca se copia.
- `stp_build_unlock` es la pantalla que la pide al arrancar (`gui/bui_unlock.c`, `spec/profile.md` §6): una tarjeta
  centrada, sin barra lateral, con Unlock, «Continue without my profile» y Quit.
