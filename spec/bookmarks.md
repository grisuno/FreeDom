# bookmarks — favoritos: modelo, intercambio, gestor y panel de la estrella

> Estado: SDD (2026-12-26). Tres módulos puros, sin I/O: `bookmarks` (`bm_`, el árbol), `bookmark_io`
> (`bio_`, leer y escribir los formatos de otros navegadores) y `bookmark_page` (`bkp_`, geometría del
> gestor y del panel de la estrella). La ventana (`gui/bui_bookmarks.c`) lee y escribe archivos.

## 1. Modelo (`bookmarks`)

- Un árbol de carpetas y enlaces, con orden. `BM_ROOT` siempre existe; un id es estable hasta que se borra el nodo.
- Cotas: `BM_MAX_NODES` 50 000, `BM_MAX_DEPTH` 32, URL < 8 KiB, título < 512 bytes. Pasarse es un error, nunca un
  recorte silencioso; el título sí se corta, en un límite de carácter.
- **Solo `https:`, `http:` y `file:`** (`bm_url_ok`). Un `javascript:` o `data:` guardado sería código que se ejecuta
  al pulsarlo: no es representable, tampoco importándolo.
- El título nació en contenido remoto: pierde caracteres de control y marcas bidi al entrar.
- `bm_move` rechaza meter una carpeta dentro de sí misma y pasarse de profundidad.
- `bm_merge` añade un árbol a otro: carpetas del mismo nombre se funden y un enlace que ya está en esa carpeta no se
  repite, así que importar dos veces el mismo archivo no cambia nada. Todo o nada si no cabe.
- Códec propio (`bm_format`/`bm_parse`): texto versionado; una línea desconocida o inválida se salta.

## 2. Persistencia

`bookmarks.bin`, sellado con la clave del perfil (AEAD, 0600, atómico), igual que `prefs.bin`. Un archivo que no
autentica no se pisa: la sesión queda en memoria. Los favoritos que vivían en `prefs.bin` (líneas `b`) se migran la
primera vez y solo se quitan de allí cuando `bookmarks.bin` ya está escrito.

## 3. Intercambio (`bookmark_io`)

| Formato | Lo escriben | Leer | Escribir |
| :-- | :-- | :-- | :-- |
| HTML Netscape | «Exportar» de Firefox, Chrome, Brave, Edge, Opera, Vivaldi, Safari | sí | sí |
| JSON de Firefox | copia de seguridad `.json` | sí | no |
| JSON de Firefox comprimido (`mozLz4`) | copias automáticas `bookmarkbackups/*.jsonlz4` | sí | no |
| JSON de Chromium | archivo `Bookmarks` del perfil (Chrome, Brave, Edge, Vivaldi, Opera) | sí | no |

Se escribe solo HTML porque es el único que **todos** importan sin borrar lo que ya hay (el JSON de Firefox es una
«restauración»: reemplaza). El formato se reconoce por el contenido, no por el nombre. El archivo es entrada hostil:
tiempo lineal, cotas antes de reservar, fuzzeado (`make fuzz-bio`).

Se conservan carpetas, orden, títulos, direcciones y fecha de alta. **No** se conservan etiquetas, palabras clave,
iconos, separadores ni favoritos con otro esquema (`javascript:`, `place:`, `about:`); estos últimos se cuentan y se
dice cuántos. Fuera de alcance: `places.sqlite` y el `Bookmarks.plist` de Safari (que exporta HTML).

La ventana ofrece directamente los navegadores instalados (perfil de Chromium o la última copia de Firefox) solo al
pulsar **Import**; no mira esas carpetas en ningún otro momento.

## 4. Gestor (`about:bookmarks`)

Panel nativo, como `about:preferences`: sin página, worker ni red. Pestañas Bookmarks / History, búsqueda, migas de
carpeta, carpeta nueva, importar, exportar, ordenar por nombre y **Undo** del último cambio. Cada fila abre, edita
(nombre, dirección, mover, subir, bajar) o borra. Solo se maquetan las filas visibles.

- Dado un favorito, cuando se pulsa Move, entonces se navega a la carpeta destino y **Move here** lo deja ahí.
- Dado un borrado, una importación o un orden, cuando se pulsa Undo, entonces vuelve el árbol exacto de antes. Lo que se
  guarda después desde la estrella olvida ese Undo: deshacer no puede llevarse una página recién guardada.

## 5. Panel de la estrella

La estrella y Ctrl+B guardan la página y abren un panel bajo la estrella: nombre, carpeta, **Trust this site**,
Remove, Done. Volver a pulsar lo abre sin duplicar. Si la página cambia, el panel se cierra: lo que se pulse nunca
recae en otro sitio.

**Guardar no es confiar.** El interruptor es aparte y nace apagado: pone el host en `allow.conf` **y** `js.conf` (y
recarga), y al apagarlo lo quita de los dos. Si la segunda lista no se puede escribir, la primera se deshace. Que cada
favorito diera JavaScript y terceros a un sitio sin decirlo rompería *Secure by Default*. El panel de la insignia
ofrece lo mismo sin guardar nada (`spec/site_panel.md`).
