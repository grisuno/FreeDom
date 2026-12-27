# site_lists (`slt_`) — en qué sitios confías no se lee en el disco

`allow.conf`, `js.conf` y `block.conf` estaban en claro junto a un perfil cifrado: decían en qué sitios confía el
usuario, y la contraseña maestra (`spec/profile.md` §6) no los tapaba. Ahora viven en el perfil, en `sites.bin`, salvo que
el usuario tenga archivos suyos: esos son suyos y no se tocan sin que lo pida.

## Dónde se guarda una edición (`slt_open` lo decide una vez)

| `home` | Cuándo | Una edición |
| :-- | :-- | :-- |
| `SLT_SEALED` | hay `sites.bin`, o no hay ningún archivo propio | se cifra en `sites.bin` (AEAD, atómico, 0600) |
| `SLT_FILES` | hay archivos propios y no hay `sites.bin` | va al archivo, como siempre |
| `SLT_SESSION` | no se puede guardar (perfil cerrado o ajeno, `sites.bin` ilegible) | dura lo que la sesión |

«Archivo propio» es uno del directorio de escritura (`$FREEDOM_HOSTS_DIR` o `~/.config/freedom`). Las listas del paquete se
leen igual en los tres casos, y también los archivos propios que aparezcan después: todo se acumula (`spec/hostblock.md`).

## Reglas

- **Dado** un `sites.bin` que no autentica o no se entiende, **entonces** `SLT_SESSION` y **nunca** se escribe encima.
- **Dado** que la escritura falla, **entonces** la edición no ocurre: memoria y disco dicen lo mismo.
- **`slt_seal`** (botón «Encrypt these lists»): lee los tres archivos, los suma a lo cifrado, escribe, **vuelve a leer lo
  escrito y lo compara**, y solo entonces sobrescribe los archivos con ceros y los borra. Si uno es un enlace simbólico no
  hace nada (`SLT_ERR_LINK`): el original está en otra parte y borrarlo no le toca.
- **`slt_unseal`** («Keep them as text files»): añade cada lista a su archivo y luego borra `sites.bin`.
- Un comentario del usuario viaja con su lista en los dos sentidos.
- El formato es `FSL1` y tres textos con su longitud (little-endian de 32 bits). Se valida entero antes de tocar nada:
  un byte NUL, una longitud imposible o bytes de sobra lo invalidan. `make fuzz-slt`.
- **Sin ventana**, solo `--as-gui` lee las listas cifradas, como el resto del perfil; con contraseña maestra, no.

## Fuera de alcance

Las copias que el usuario hiciera (`allow.conf.bak…`), las copias de seguridad y un SSD, que puede conservar el contenido
viejo. Los nombres de las extensiones instaladas.
