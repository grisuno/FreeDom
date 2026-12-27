# host_conf (`hcf_`) — la UNICA fuente de las listas de hosts del usuario

> Doctrina (dueño, 2026-10-20): una cosa, una fuente de verdad. La GUI y el modo headless
> cargaban `block.conf`/`allow.conf`/`js.conf` cada uno con su propia función y orden de
> búsqueda; el headless leía solo `allow.conf`. El benchmark medía entonces un perfil que el
> navegador real no tiene.

## Contrato

- `hcf_search_dirs(env, home, exe, out)` — pura. Orden: `$FREEDOM_HOSTS_DIR` (si no vacío),
  `$HOME/.config/freedom` (si `home` no vacío), y el directorio de las listas **que acompañan al
  binario** (`hcf_shipped_dir`). Acumulativa; un directorio repetido se cuenta una vez. Nunca
  desborda `HCF_MAX_DIRS`.
- `hcf_shipped_dir(exe, out, cap)` — pura. `exe` es la ruta absoluta del ejecutable:
  `<prefijo>/bin/freedom` ⇒ `<prefijo>/share/freedom` (donde las pone `make install`); cualquier
  otro `<raíz>/<dir>/freedom` (árbol de compilación) ⇒ `<raíz>/config`. Una ruta relativa, vacía o
  sin directorio padre no da ninguno.
- `hcf_search_dirs_from_env(out)` — el mismo cálculo leyendo el entorno y `/proc/self/exe`.
- **El directorio de trabajo nunca es una fuente de confianza.** Hasta 2026-12-14 se leía
  `./config`, con dos fallos: lanzado fuera del repositorio el navegador perdía las listas (el
  mismo binario y perfil mostraban reddit en el repo y un error TLS desde otra carpeta), y
  lanzado DENTRO de una carpeta ajena con un `config/allow.conf` + `js.conf`, esa carpeta
  decidía qué sitios son de confianza.
- `hcf_load_filter(dirs)` — `hb_set` con `block.conf` (lista BLOCK) y `allow.conf` (lista ALLOW)
  de cada directorio; la blanca gana (`hostblock`).
- Las listas que el perfil guarda cifradas no son archivos: las suma `slt_load` (`spec/site_lists.md`).
- `hcf_load_allowlist(dirs, fname)` — `hb_set` con un solo archivo (`js.conf`, `allow.conf`) como
  lista ALLOW.
- Un archivo ausente o ilegible NO es error: falla ABIERTO (nunca bloquea de más). Un archivo
  mayor que `HCF_MAX_FILE_BYTES` se ignora entero (anti-DoS), no se trunca a media línea.
- Devuelven `NULL` solo ante OOM o argumento nulo.

## Dado-Cuando-Entonces

- Dado `block.conf` con `ads.example` en el directorio del entorno y `allow.conf` con
  `ok.ads.example` en `~/.config/freedom`, cuando se carga el filtro, entonces `ads.example` se
  bloquea y `ok.ads.example` se permite (la blanca gana, aunque venga de otro directorio).
- Dado `js.conf` solo en el directorio del binario, cuando se carga la lista, entonces su host figura en
  `hb_is_allowlisted`.
- Dado ningún archivo, cuando se carga, entonces el conjunto está vacío y todo host se permite.
- Dado `env` vacío y `home` nulo, entonces solo se busca el directorio que acompaña al binario.
- Dado `/usr/local/bin/freedom` lanzado desde cualquier carpeta, entonces las listas son las de
  `/usr/local/share/freedom`; dado un `./config` en la carpeta de trabajo, entonces se ignora.

## Fuera de alcance

Escritura de las listas (`hostedit`), y la decisión de qué capacidades recibe cada página
(`webcaps`).
