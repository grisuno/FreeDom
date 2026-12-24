# file_picker (`fpk_`) — elegir un archivo del disco desde la ventana

## Propósito

El navegador no tenía forma de que el usuario le diera un archivo: ni instalar un `.xpi`
descargado, ni abrir un HTML local, ni `<input type=file>`. Este módulo decide, **sin I/O**,
qué entradas se muestran, en qué orden, dónde está cada parte del panel y qué toca un punto.
La ventana (`gui/bui_picker.c`) lee el directorio y pinta.

Es un selector propio y no el portal de escritorio: el portal exige D-Bus (una dependencia y
un proceso ajeno que ve cada ruta que el usuario abre).

## Garantías

- **Una página nunca aprende una ruta.** Abrir el selector exige un gesto del usuario; a la
  página le llega nombre base, tamaño, fecha y bytes de lo que el usuario **aceptó**, nada más
  (HTML §4.10.5.1.17). Cancelar no le dice nada salvo el evento `cancel`.
- Puro, reentrante, sin asignaciones. Un nombre de archivo es dato hostil (un archivo
  descargado): `fpk_label` lo deja en UTF-8 válido, sin controles ni marcas bidi (un
  `U+202E` haría que `gpj.exe` se leyera `exe.jpg`).
- `accept` solo **filtra lo que se muestra**; nunca es una comprobación de seguridad.

## API

- `fpk_accepts(accept, name)`: 1 si `name` cumple la lista (`.xpi,.crx`, `image/*`,
  `image/png`); lista NULL o vacía acepta todo; tokens sin sentido no aceptan nada.
- `fpk_mime(name)`: tipo por extensión (`File.type`), `""` si no se conoce.
- `fpk_cmp(a, b)`: carpetas primero; después orden natural (`a2` < `a10`) sin distinguir
  mayúsculas ASCII; desempate por bytes (orden total).
- `fpk_join`/`fpk_parent`: rutas absolutas; -1 si no cabe o si `name` tiene `/`, está vacío o
  es `.`/`..`.
- `fpk_label`, `fpk_size_text`.
- `fpk_build(win_w, win_h, top, n_places, n_rows, *l)`; `fpk_hit(l, first, x, y, *index)`;
  `fpk_scroll`, `fpk_type`.

## Dado-Cuando-Entonces

- Dado `accept=".xpi, .CRX"`, cuando el nombre es `Demo.crx`, entonces se acepta; `a.txt` no.
- Dado `accept="image/*"`, entonces `a.PNG` sí, `a.svg` sí, `a.pdf` no.
- Dado `accept="audio/*,.pdf"`, entonces `a.pdf` sí.
- Dadas las entradas `b.txt`, `a10`, `a2`, carpeta `z`, entonces el orden es `z a2 a10 b.txt`.
- Dado `/`, su padre es `/`; dado `/a/b`, es `/a`; `fpk_join("/a", "../x")` falla.
- Dada una ventana de 1280×800, entonces panel, lista y botones caben y no se solapan.
- Dada una ventana donde no caben tres filas, entonces `fpk_build` devuelve -1.
- Dado un punto en la fila k visible con `first=f`, entonces `fpk_hit` da `FPK_ROW` y `f+k`.
- Dado un nombre con `\n`, `U+202E` o bytes inválidos, la etiqueta no los contiene.

## Fuera de alcance

Guardar como (las descargas tienen su carpeta), vistas previas, arrastrar y soltar desde el escritorio.
