# js_blob — archivos y datos binarios (`Blob`, `File`, `FileReader`, `FormData`)

> `src/js_blob.c` (`jbl_`, el worker) y `file_grant` (`fg_`, el padre). Norma: File API; HTML §4.10.21 (envío de formularios). El selector de archivos: `spec/file_picker.md`.

## 1. Regla

**El usuario entrega un archivo a UNA página, y la página nunca ve una ruta.** El padre conserva la ruta (`fg_add`) y da al worker un nombre de 128 bits al azar (`getrandom`), con nombre visible, tamaño, fecha y tipo. El worker no abre archivos.

## 2. Lectura

- **Dado** un `File` elegido por el usuario, **cuando** algo lo lee (`text()`, `arrayBuffer()`, `slice()`, `stream()`, `FileReader`, `FormData` en un `fetch`), **entonces** el worker pide `freedom-file:TOKEN/OFFSET/LENGTH` por el `fetch` gateado, en trozos de `JBL_PIECE` (8 MiB) como mucho.
- `fg_read` entrega **exactamente** esos bytes o nada: rechaza un token que no concedió, un intervalo fuera del archivo y un archivo cuyo tamaño o fecha cambiaron desde que se eligió (`NotReadableError`, como Firefox).
- Solo se conceden archivos regulares; como mucho `FG_MAX_FILES` por página; al irse la página se olvidan todos (`fg_clear`).
- Una dirección `freedom-file:` no sale a la red: el padre la atiende antes de decidir nada sobre hosts, y solo si la página tiene red concedida (allow∩js).

## 3. Superficie

`Blob`, `File`, `FileList`, `FileReader` (un evento por tarea; `abort`), `FormData` (con el `submitter` y los archivos del formulario), `<input type=file>`: `files`, `value` (`C:\fakepath\…`), `accept`, `multiple`. El estado vive en `WeakMap`s: ninguna propiedad que la página pueda leer o falsificar.

`file_grant` usa un cerrojo: un hilo concede mientras otro lee.

## 4. Sin JS

Un formulario `multipart/form-data` de una página sin scripts lo arma la ventana (`form`, tope `FM_MULTIPART_MAX` 64 MiB) con los mismos archivos concedidos.

## 5. Fuera de alcance

Carpetas (`webkitdirectory`), arrastrar y soltar archivos desde el escritorio, File System Access.

## 6. Pruebas

`tests/test_js_blob.c`, `tests/test_file_grant.c`, `tests/test_form.c`; en la ventana real, subir una imagen con vista previa.
