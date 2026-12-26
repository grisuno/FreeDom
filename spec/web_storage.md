# web_storage — `localStorage` en memoria para hosts de confianza

> Estado: SDD (2026-09-30). Módulo puro `web_storage` (`wst_`), sin I/O. Plan B7.
> Decisión del dueño: **persistencia solo en memoria** — nada llega al disco; se pierde al
> cerrar el navegador.

## 1. Propósito

`localStorage` era un objeto nuevo en cada carga: una app que guarda su estado (preferencias,
borradores, un token de sesión) lo perdía al navegar o recargar. Para un host allow∩js el
padre mantiene, **en RAM y por origen**, el contenido de su `localStorage`, lo siembra en cada
carga y recoge los cambios. Un host no confiable sigue con su almacén efímero por carga (Zero
Knowledge).

## 2. Modelo

- **Base de datos** (`wst_db`): hasta `WST_MAX_ORIGINS` (256) orígenes; cada uno con pares
  clave→valor (cadenas UTF-8) y una **cuota** `WST_QUOTA` de 5 MiB (suma de bytes de claves y
  valores, como Firefox). Al llenarse la tabla de orígenes se descarta el usado hace más
  tiempo (LRU): memoria acotada.
- **Instantánea** (el formato del cable): `[n:u32][klen:u32][key][vlen:u32][val]...` en
  little-endian. `wst_encode` produce la de un origen; `wst_decode` la valida **completa**
  antes de aceptar nada: cuenta ≤ `WST_MAX_KEYS` (65536), longitudes que caben en el buffer,
  total ≤ `WST_QUOTA`, UTF-8 bien formado, sin claves repetidas. Cualquier falla ⇒ -1 y la
  base queda intacta (el worker es hostil).
- `wst_replace(db, origin, blob, len)` reemplaza el contenido del origen por la instantánea
  (así un `removeItem`/`clear` del worker también se refleja).
- Origen = `esquema://host[:puerto]` (lo calcula el llamante; `file://` nunca entra: no es un
  host de confianza).

## 3. API

```c
wst_db *wst_new(void);
void    wst_free(wst_db *db);
int     wst_encode(const wst_db *db, const char *origin, char **out, size_t *len);
int     wst_replace(wst_db *db, const char *origin, const char *blob, size_t len);
int     wst_decode_check(const char *blob, size_t len);          /* validación pura */
size_t  wst_origin_bytes(const wst_db *db, const char *origin);
```

Lado JS (`src/shims/storage.js`, también `sessionStorage`): un elemento es además una propiedad del objeto
(`localStorage.x = 1`, `delete`, `Object.keys`, `JSON.stringify`), salvo donde `Storage` ya tiene un miembro con ese
nombre; igual que Firefox en las 11 sondas comparadas. `sessionStorage` dura lo que la pestaña (§7).
`Clear-Site-Data: "storage"` vacía el origen (`spec/cookie.md`).

`wst_encode` sobre un origen desconocido da una instantánea vacía válida (`n = 0`).

## 4. Garantías

- Nada toca el disco: el módulo no tiene I/O.
- Toda entrada del worker se valida antes de mutar la base; fuzzeado (`make fuzz-wst`).
- Memoria acotada: `WST_MAX_ORIGINS` × `WST_QUOTA`.

## 5. Integración

- Worker (`js_dom`): `jd_enable_storage(ctx, blob, len)` —solo con `net`— instala un
  `localStorage` sembrado desde la instantánea (los pares entran como **valores**, nunca
  interpolados) que marca un bit de "sucio" en cada escritura; `jd_take_storage` devuelve la
  instantánea completa solo si cambió. `setItem` que excede la cuota lanza
  `QuotaExceededError`, como Firefox.
- `tab`: la semilla viaja en `OP_LOAD` (como las cookies) y la instantánea sucia en cada
  respuesta; el padre la acepta solo si la carga fue de confianza.
- GUI: una `wst_db` por ventana (compartida entre pestañas); siembra antes de cada carga de
  confianza y aplica `wst_replace` con cada instantánea.

## 6. Fuera de alcance

`sessionStorage` de un iframe (dura lo que su documento: el padre no lo guarda), el evento `storage` entre
pestañas, IndexedDB (sigue sin implementar).

## 7. `sessionStorage`: un área por pestaña

Vive en la misma base en RAM que `localStorage`, con el origen precedido del id de la pestaña
(`wst_scoped`), nunca en disco. El worker recibe las dos áreas al cargar y devuelve cada una solo si
cambió; el padre valida ambas con el mismo `wst_decode_check`. La clave la pone el padre: un worker no
puede nombrar otra pestaña ni otro origen.

- Dado un sitio de confianza que guarda un dato, cuando la pestaña pasa a otra página del mismo
  origen, entonces la página lo lee (los logins de varios pasos dependen de esto).
- Dada otra pestaña del mismo sitio, entonces no lo ve.
- Dado un popup con `opener`, entonces empieza con una copia (`wst_copy_scope`, HTML §7.3.1).
- Dada una pestaña que se cierra, entonces su área se olvida (`wst_drop_scope`).

`fuzz-wst` comprueba estas cuatro sobre cualquier instantánea.
