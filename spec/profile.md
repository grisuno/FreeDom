# Especificación: `profile`

> Hito 10 — Persistencia de preferencias, marcadores e historial (orquestador de I/O).
> Metodología: SDD + TDD. `tests/test_profile.c` debe fallar (no enlaza) hasta que exista
> `src/profile.c`.

## 1. Propósito

`profile` cablea el estado puro de `prefs` al disco **cifrado**: deriva una clave por
dispositivo, sella el texto de `prefs_format` con `disk_store` (AEAD + escritura atómica
0600) y lo reabre al arrancar. Cierra el pendiente del Hito 10: hoy nada persiste entre
sesiones (tema, zoom, toggles, Tor/I2P se pierden al cerrar) y no existen marcadores.

Cadena de módulos (cada uno ya cerrado y probado):

```
prefs (puro)  ->  profile (este)  ->  disk_store (I/O atomica)  ->  local_store (AEAD+Argon2id)
```

## 2. Decisiones de diseño

- **Clave por dispositivo, sin passphrase (v1).** Un navegador que pide contraseña en cada
  arranque no se usa a diario. Se genera **una vez** un fichero de clave
  `<dir>/profile.key` (0600) con 48 bytes del RNG del SO: 16 de **sal** + 32 de secreto.
  La clave AEAD se deriva con `ls_derive_key(secreto, sal)` — **Argon2id con sal única por
  dispositivo**, como manda la política criptográfica — una sola vez por arranque, y se
  reutiliza en cada load/save (AEAD rápido).
- **Honestidad del modelo de amenaza:** sin contraseña, el fichero de clave vive junto al blob (como el
  perfil de cualquier navegador sin master password): protege ante fugas del `prefs.bin` solo y mantiene
  "**nada legible en disco**", pero NO resiste a quien copie el directorio entero. Con contraseña maestra
  (§6) sí resiste, y el arranque la pide.
- **Fail closed, nunca clobber.** Un `profile.key` de tamaño incorrecto ⇒ error (jamás se
  regenera pisando la clave de un `prefs.bin` existente). Un `prefs.bin` que no autentica
  (clave ajena / manipulación) ⇒ error **y el llamador debe deshabilitar el guardado** para
  no destruir el fichero de otro dispositivo/usuario; la sesión sigue con defaults en
  memoria. Un `prefs.bin` ausente es el primer arranque: OK con defaults.
- **Escrituras atómicas heredadas de `ds_write`** (tmp + fsync + rename, 0600). El texto
  plano intermedio se libera con borrado seguro (`ls_free`).
- Sin estado global; el `profile_ctx` es del llamador. `profile_close` limpia la clave.

## 3. Contrato de la API (C)

Definida en `include/profile.h` (incluye `prefs.h` y `local_store.h`).

```c
#define PROFILE_KEY_FILE   "profile.key"  /* 16B sal + 32B secreto, 0600 */
#define PROFILE_PREFS_FILE "prefs.bin"    /* contenedor local_store sellado */

typedef enum profile_status {
    PROFILE_OK = 0,
    PROFILE_ERR_NULL_ARG,
    PROFILE_ERR_DIR,     /* dir NULL/vacio/demasiado largo o inexistente */
    PROFILE_ERR_KEY,     /* keyfile corrupto (tamano) o KDF/RNG fallo */
    PROFILE_ERR_IO,      /* fallo de lectura/escritura */
    PROFILE_ERR_AUTH,    /* prefs.bin manipulado o de otra clave (no clobber) */
    PROFILE_ERR_FORMAT,  /* contenedor o texto de prefs invalido */
    PROFILE_ERR_OOM
} profile_status;

typedef struct profile_ctx {
    char    dir[1024];
    uint8_t key[LS_KEY_LEN];
    int     ready;
} profile_ctx;

/* Abre el perfil en dir (debe existir; el llamador lo crea 0700). Crea el keyfile
 * si falta (0600, escritura atomica); si existe con tamano incorrecto falla cerrado
 * (PROFILE_ERR_KEY, nunca lo pisa). Deriva la clave (Argon2id) y deja ctx listo. */
profile_status profile_open(profile_ctx *ctx, const char *dir);

/* Cualquier otro archivo sellado del perfil (bookmarks.bin). Leer: ausente => PROFILE_OK con *out
 * NULL; manipulado => PROFILE_ERR_AUTH, y el llamador no vuelve a escribirlo. *out se libera con
 * ls_free. Escribir: sellado, atomico, 0600. */
profile_status profile_read(const profile_ctx *ctx, const char *name, uint8_t **out, size_t *len);
profile_status profile_write(const profile_ctx *ctx, const char *name, const void *data, size_t len);

/* Carga y descifra prefs.bin sobre un out YA inicializado (prefs_init). Ausente =>
 * PROFILE_OK con defaults (primer arranque). Manipulado/clave ajena =>
 * PROFILE_ERR_AUTH y out queda en defaults. */
profile_status profile_load(const profile_ctx *ctx, prefs_state *out);

/* Serializa p y lo escribe sellado y atomico en prefs.bin (0600). */
profile_status profile_save(const profile_ctx *ctx, const prefs_state *p);

/* Limpia la clave del ctx (borrado seguro). Idempotente; NULL-safe. */
void profile_close(profile_ctx *ctx);
```

## 4. Tabla de errores

| Código | Condición |
| :-- | :-- |
| `PROFILE_OK` | Operación correcta (incluye `load` sin fichero: primer arranque). |
| `PROFILE_ERR_NULL_ARG` | `ctx`/`dir`/`out`/`p` requeridos son NULL, o ctx no `ready`. |
| `PROFILE_ERR_DIR` | `dir` vacío/demasiado largo/inexistente. |
| `PROFILE_ERR_KEY` | Keyfile con tamaño ≠ 48, o Argon2id/RNG fallaron. |
| `PROFILE_ERR_IO` | Fallo de open/read/write/rename (vía `DS_ERR_IO`). |
| `PROFILE_ERR_AUTH` | Tag AEAD inválido: manipulación o clave de otro dispositivo. |
| `PROFILE_ERR_FORMAT` | Contenedor no-`local_store` o texto de prefs con magia inválida. |
| `PROFILE_ERR_OOM` | Fallo de asignación. |

## 5. Garantías de seguridad (Dado-Cuando-Entonces)

- **Dado** un perfil recién abierto, **cuando** se guarda, **entonces** en disco solo hay
  el contenedor AEAD (`ds_write`): ni una URL ni un título legibles (`grep` del plaintext
  sobre el fichero falla), permisos 0600, sin temporales huérfanos.
- **Dado** un `prefs.bin` con un byte volteado, **cuando** se carga, **entonces**
  `PROFILE_ERR_AUTH` y el estado del llamador queda en defaults (fail closed, sin texto).
- **Dado** un `profile.key` truncado/crecido, **cuando** se abre el perfil, **entonces**
  `PROFILE_ERR_KEY` y el keyfile **no** se modifica (no clobber).
- **Dado** dos aperturas del mismo dir, **cuando** una guarda y la otra carga, **entonces**
  la clave derivada es la misma y el round-trip reproduce el estado (la sal vive en el
  keyfile, no se regenera).
- **Dado** el primer arranque (sin `prefs.bin`), **cuando** se carga, **entonces**
  `PROFILE_OK` y defaults (jamás error por ausencia).
- La clave en memoria se limpia en `profile_close` (OPENSSL_cleanse) y el texto plano
  intermedio se libera con `ls_free`.

## 6. Matriz de pruebas

`tests/test_profile.c` (CMocka, sobre `mkdtemp` real): open crea keyfile 48B 0600;
load-sin-fichero ⇒ defaults OK; save→load round-trip completo (prefs + marcadores +
historial); segunda apertura re-deriva la misma clave (save con ctx1, load con ctx2);
keyfile corrupto ⇒ `PROFILE_ERR_KEY` sin modificarlo; byte volteado en `prefs.bin` ⇒
`PROFILE_ERR_AUTH`; keyfile ajeno ⇒ `PROFILE_ERR_AUTH`; nada legible en el blob
(memmem del URL guardado falla); dir inexistente ⇒ `PROFILE_ERR_DIR`; args NULL;
`profile_close` idempotente.

## 7. Fuera de alcance

- Passphrase maestra / desbloqueo interactivo (roadmap; mismo contenedor, sin migración).
- Bloqueo entre procesos (`flock`) y merge de perfiles concurrentes (última escritura gana).
- Rotación de clave; sync remoto.
- Decidir *qué* se persiste y *cuándo* (eso es de la GUI: aplica env-overrides, llama
  save en cada cambio y deshabilita el guardado ante `PROFILE_ERR_AUTH`).

## 6. Contraseña maestra (tanda 169)

Optativa, en `about:preferences` → Privacy. Solo cambia `profile.key`: en vez de los 48 bytes en claro guarda esos
mismos 48 bytes sellados con la contraseña (`ls_seal_passphrase`, 100 bytes; Argon2id reforzado, `spec/local_store.md`
§4). Historial, favoritos, caché y datos de extensiones ya iban cifrados con la clave que sale de ahí, así que ninguno
se reescribe y poner, cambiar o quitar la contraseña es una sola escritura atómica.

```c
int            profile_has_password(const char *dir);      /* 1 sí, 0 no (o sin perfil), -1 fichero ilegible */
profile_status profile_unlock(profile_ctx *ctx, const char *dir, const char *pw, size_t n);
profile_status profile_set_password(const char *dir, const char *old, size_t nold, const char *pw, size_t n);
```

- **Dado** un perfil con contraseña, **cuando** se llama a `profile_open`, **entonces** `PROFILE_ERR_LOCKED`, `ctx` sin
  clave y ningún fichero tocado.
- **Dado** ese perfil, **cuando** la contraseña es otra, **entonces** `PROFILE_ERR_AUTH`; cuando es la suya, los datos
  de antes se leen.
- **Dado** un cambio o una baja, **cuando** la contraseña actual no es la correcta, **entonces** `PROFILE_ERR_AUTH` y el
  fichero queda byte a byte igual: una ventana abierta no basta para quitarla.
- **Dado** una contraseña nueva de menos de 8 bytes o más de 255, **entonces** `PROFILE_ERR_PASSWORD`. Longitud 0 = quitarla.
- **Dado** que se pone una contraseña, **entonces** el fichero anterior se sobrescribe con ceros antes de soltarlo. En un
  SSD, una copia de seguridad o un sistema de ficheros con instantáneas puede quedar la clave en claro de antes: la
  contraseña protege desde que se pone, y conviene ponerla en un perfil nuevo.
- **La ventana** pide la contraseña antes de cargar nada: ni la página de inicio, ni extensiones, ni red. «Continue
  without my profile» abre con los valores seguros por defecto y **no** guarda nada. La contraseña se teclea en un campo
  `secret` (`spec/textfield.md`): se ve como puntos, no se copia, no guarda historial y se borra de memoria al usarse.
- **Sin ventana** solo `--as-gui` lee el perfil: no se pide nada, se avisa por `stderr` y rigen los valores por defecto.
- **No hay recuperación.** Una contraseña olvidada es un perfil perdido; el diálogo lo dice antes.
- **Las listas de sitios** van en `sites.bin`, cifradas con la misma clave, salvo que el usuario conserve sus archivos de
  texto (`spec/site_lists.md`): Ajustes lo avisa junto a la contraseña y ofrece cifrarlas.
- **Fuera de alcance:** rotar la clave al poner la contraseña.

## 7. Bloquear la ventana

La contraseña protege el disco; una ventana abierta y sola, no. `idle_lock` (`ilk_`, puro) dice cuándo y `gui/bui_unlock.c`
la tapa.

- **Dado** un perfil con contraseña, **cuando** pasan los minutos de Ajustes → Privacy sin tecla, clic ni movimiento (1, 5,
  15, 60 o nunca; 15 por defecto) o se pulsa `Ctrl+Shift+L`, **entonces** la ventana entera pasa a ser la pantalla de
  contraseña. No hay «seguir sin mi perfil»: o la contraseña, o cerrar.
- El reloj cuenta el tiempo dormido (`CLOCK_BOOTTIME`): al abrir la tapa del portátil, la primera tecla o movimiento ya
  encuentra la ventana bloqueada, y esa entrada no se atiende.
- Las páginas siguen vivas detrás (descargas, música, sesiones) y **no oyen nada**: ni las letras de la contraseña, ni la
  soltura de una tecla que tuvieran pulsada. La consola Freebug, que es otra ventana, se cierra.
- Solo cuenta como uso el vídeo a pantalla completa o el que el usuario puso en marcha con un clic en el reproductor propio:
  un anuncio en bucle no puede mantener la ventana abierta.
- Sin contraseña no hay con qué desbloquear: `Ctrl+Shift+L` lleva a ponerla.
- **La clave no se queda dentro** (tanda 174; `profile_suspend`/`profile_resume`, `hc_suspend`/`hc_resume`). **Dado** una ventana
  bloqueada, **entonces** ni la clave del perfil ni las de la caché están en la memoria del proceso: solo un SHA-256 de la
  clave (256 bits al azar, no se puede invertir) para reconocerla.
- **Dado** una ventana bloqueada, **cuando** la contraseña es la suya, **entonces** vuelve la misma clave y se guarda lo que
  esperaba: historial, ajustes y datos de extensiones. La caché, mientras, contesta «no lo tengo» y no borra nada.
- **Dado** una ventana bloqueada, **cuando** `profile.key` se borró, dejó de estar sellado o es el de otro perfil con otra
  contraseña, **entonces** no se abre y no se escribe ningún fichero. Antes, sin el fichero, `profile_unlock` creaba una
  clave nueva y valía cualquier contraseña.
- **Dado** que se bloquea, **entonces** el historial guardado se borra de memoria (`prefs_history_forget`), pero solo si acaba de
  escribirse en disco; al desbloquear vuelve, con lo visitado entretanto delante (`prefs_history_join`). Si entonces no se
  puede leer, no se pisa el fichero en toda la sesión.
- **Dado** que se bloquea, **entonces** los favoritos también dejan la memoria si el disco ya los tiene (`bookmarks_forget`), y
  mientras tanto no se escribe sobre su fichero; al desbloquear se leen de nuevo.
- **Dado** que se bloquea, **entonces** el Atrás/Adelante de cada pestaña y las pestañas cerradas quedan cifrados con la clave
  (`browser_seal`, `spec/browser.md` §4c), y se borran las sugerencias, los restos de la barra y las páginas de memoria ya liberadas.
- **Una copia de la ventana lleva la clave:** la maquetación de una parte usa `window_view`/`window_view_free`, que la borra. Un
  `malloc` + `memcpy` de `browser_window` dejaba la clave en memoria liberada en cualquier página con flotantes o cajas absolutas.
- Lo que libcurl libera (direcciones, cabeceras, cookies) se borra en el acto (`wiped_free`).
- **Límite:** en memoria ya liberada puede quedar algún resto suelto de una dirección (1 o 2 medidos).
- **Dado** «Close the pages while it is locked» (`prefs.lock_drop`, apagado por defecto), **cuando** se bloquea, **entonces** se
  cierran los procesos, los documentos y las imágenes de todas las pestañas (`tabs_sleep`); cada una conserva título e historial y se
  carga de nuevo al desbloquear, o al volver a ella (`tab_wake`). Se pierde lo escrito sin enviar; las cookies de sesión y el
  `localStorage` siguen en memoria, así que no se cierra ninguna sesión.
- **Dado** que se bloquea, **entonces** se cierran las conexiones sin uso (`xl_forget`) y se borran los textos ya medidos para componer
  (`tsh_forget_text`: hasta 8192 trozos de todo lo leído, de cualquier página, abierta o no). Lo descifrado se borra de los búferes de TLS
  en cuanto se lee (`SSL_OP_CLEANSE_PLAINTEXT`), también sin bloquear.
- **Límite:** sin esa opción, las páginas abiertas siguen en memoria: quien pueda leer la del
  proceso los ve, pero ya no saca de ella la llave del disco. Lo visitado con la ventana bloqueada se pierde si se cierra desde esa pantalla.
