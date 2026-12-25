# WebGL por un proceso GPU aislado (`gl_wire`, `gpu_proc`, `js_webgl`)

> Decisión del dueño (2026-12-08): GPU real, primero WebGL2, después WebGPU sobre la misma base.
> La identidad sube a la ESR vigente para que las APIs expuestas sean coherentes con el UA.

## Problema

Sin WebGL, un sitio moderno (mapas, visores 3D, gráficos, desafíos anti-bot) falla o se delata:
`getContext('webgl')` era siempre `null`. El worker confinado (seccomp W^X, netns, Landlock) no
puede abrir `/dev/dri` ni `/dev/nvidia*`, y no debe: un compilador de shaders del driver es una
superficie de ataque enorme. Las bibliotecas WebGPU/ANGLE son C++/Rust (fuera de la regla §2).

## Arquitectura

```
página JS ─(registra)─> js_webgl (worker) ──TAG_GL──> tab (padre) ──pipe──> gpu_proc (aislado)
                         solo bytes validados          gate allow∩js         EGL+GLES3, robust access
```

1. **Worker** (`js_webgl`, `jgl_`): `WebGLRenderingContext`/`WebGL2RenderingContext` reales en
   JS sobre un *grabador* nativo. Cada llamada se codifica en un flujo de comandos (`gl_wire`).
   Nada toca la GPU. Las consultas síncronas (`getError`, `getShaderParameter`,
   `getUniformLocation`, `readPixels`…) vacían el flujo y esperan la respuesta.
2. **Padre** (`tab`): `TAG_GL` solo se sirve en una carga con red concedida (allow∩js) y con
   WebGL habilitado (`tab_set_webgl`); si no, responde "sin GPU" y el protocolo sigue en paso.
   El bit `TAB_NET_WEBGL_BIT` del byte `net` de `OP_LOAD` le dice al worker si debe instalar
   `jgl_install`: sin él, `getContext('webgl')` es `null` y las clases `WebGL*` no existen.
   El padre valida el flujo entero (`glw_check`) antes de reenviarlo.
3. **Proceso GPU** (`gpu_proc`, `--gpu-process`): uno por pestaña, perezoso, muere con la carga.
   Decodifica de nuevo con el mismo decodificador puro (nunca confía en el padre ni en el
   worker), traduce ids de la página a nombres GL propios y ejecuta. Contexto EGL *surfaceless*,
   GLES 3.0, **acceso robusto obligatorio** (`EGL_EXT_create_context_robustness`): si el driver no
   lo ofrece, no hay WebGL (falla cerrado).

## `gl_wire` (puro, sin I/O)

Registro: `u16 op | u16 nargs | nargs × u32 | u32 blob_len | blob`. Tabla de ops con aridad
exacta, si admite blob y su tope. Enumeraciones validadas por op contra listas cerradas.
Ids de objeto `1..GLW_MAX_OBJECTS` por tipo; el id 0 es "ninguno" (framebuffer por defecto).

| Error | Causa |
| :-- | :-- |
| `GLW_ERR_TRUNC` | registro cortado |
| `GLW_ERR_OP` | op desconocida |
| `GLW_ERR_ARITY` | `nargs` ≠ aridad de la op |
| `GLW_ERR_BLOB` | blob en op que no lo admite, o mayor que su tope |
| `GLW_ERR_ENUM` | enumeración fuera de la lista de la op |
| `GLW_ERR_ID` | id de objeto fuera de rango |
| `GLW_ERR_SIZE` | flujo > `GLW_MAX_STREAM`, dimensiones > `GLW_MAX_DIM` |

Respuestas: `u32 seq | i32 valor | u32 blob_len | blob`, mismo decodificador acotado.

## Garantías

- **Dado** un host no allow∩js, **cuando** la página pide `getContext('webgl'|'webgl2')`,
  **entonces** recibe `null` (como antes).
- **Dado** un flujo con cualquier byte hostil, **cuando** el padre o el proceso GPU lo leen,
  **entonces** o es un flujo válido por la tabla, o se descarta entero (fuzzeado: `fuzz-glw`).
- **Dado** un shader, **entonces** viaja como texto acotado (`GLW_MAX_SHADER`) sin NUL; el
  compilador del driver solo corre en el proceso GPU confinado.
- **Dado** un dibujado fuera de rango, **entonces** el acceso robusto devuelve ceros, no memoria.
- **Dado** `readPixels` o la presentación, **entonces** los píxeles vuelven al worker y el
  readback de la página pasa por el envenenamiento por origen de siempre (`anti_fp`).
- `VENDOR`/`RENDERER` = `"Mozilla"`; sin `WEBGL_debug_renderer_info` (lo que hace Firefox con
  `resistFingerprinting`): la GPU real no se nombra.
- El proceso GPU: `fork+exec` (`/proc/self/exe --gpu-process`; si el exec falla, muere: nunca
  corre sin confinar), anti-volcado, Landlock (lectura de bibliotecas y configuración,
  lectura/escritura solo de `/dev/dri` y `/dev/nvidia*`), `no_new_privs` y seccomp de denegación
  (`os_helper_harden`): `ptrace`, memoria entre procesos, `bind`/`listen`/`accept`, montajes,
  `setns`/`unshare`, `io_uring`, `bpf`, módulos, `kexec` matan el proceso; `socket` solo
  `AF_UNIX`; `execve`/`execveat`/`connect` fallan con `EACCES` (el driver NVIDIA intenta ejecutar
  `nvidia-modprobe` y hablar con el D-Bus del sistema, y sigue sin ellos). **Sin espacio de nombres
  de usuario:** dentro de uno el driver ve sus nodos como de `nobody`, intenta repararlos con
  `nvidia-modprobe` y se bloquea para siempre (medido con strace). La red queda fuera por el
  seccomp (ningún socket que no sea `AF_UNIX`, ningún `connect`). Variables del driver fijadas
  antes de cargarlo: sin caché de shaders en disco, sin hilos de optimización. Un driver
  propietario no admite una lista blanca de syscalls: es la frontera más débil del navegador y
  por eso no ve nada más que comandos GL de UNA pestaña.
- **Dado** un flujo que usaría memoria del cliente (puntero de atributo sin `ARRAY_BUFFER`,
  atributo habilitado sin búfer al dibujar, `drawElements` sin búfer de índices), **entonces**
  `INVALID_OPERATION` y nada se ejecuta (un mutante sin esta comprobación tumba el proceso GPU:
  `test_gpu_proc`).

## Presentación

Cada contexto tiene un framebuffer por defecto propio (FBO RGBA8 + profundidad/stencil) del
tamaño del lienzo. Tras un `clear`/`draw*`, una microtarea pide `PRESENT`; el proceso GPU lee el
FBO (filas invertidas, sin premultiplicar) y el worker lo vuelca con `putImageData` en una
superficie 2D **oculta** del mismo lienzo (`__c2dGLPut`). Pintado, PNG, `toDataURL` y
`drawImage(lienzoWebGL)` leen esa superficie como la de cualquier lienzo 2D. Un lienzo es WebGL
**o** 2D: `getContext('2d')` sobre uno WebGL (y al revés) es `null`; `webgl` y
`experimental-webgl` comparten contexto, `webgl2` es otro y excluye al primero.

Verificado en la ventana real (weston): un triángulo con color por vértice rota a ritmo de rAF;
headless (`--download-png`) da el mismo cuadro.

## WebGL 2 (tanda 160)

`webgl2` ofrece VAO, samplers, instanciado, `drawBuffers`/`readBuffer`/`blitFramebuffer`, renderbuffers con
multimuestra, bloques uniformes (`uniformBlockBinding`, `bindBufferRange`), `clearBuffer*`, `copyBufferSubData`,
`invalidateFramebuffer`, `fenceSync` y texturas 3D y de arrays (`texImage3D`, `texStorage3D`). Cada comando nuevo
tiene su fila en la tabla de `gl_wire` (aridad, enumeraciones, topes) y lo vuelve a validar el proceso GPU.

**Transform feedback y consultas.** Objetos `WebGLTransformFeedback` y `WebGLQuery`, `transformFeedbackVaryings`
(≤ 64 nombres), pausa y reanudación, `getBufferSubData`, `getIndexedParameter`, `getSamplerParameter`, `vertexAttribI4*`.

- **Dado** un buffer que transform feedback está escribiendo, **cuando** el mismo dibujo lo lee (atributo, índices o
  bloque uniforme) o la página lo redefine, lo copia o lo lee, **entonces** `INVALID_OPERATION`: GL lo deja indefinido.
- **Dada** una consulta, **entonces** solo puede ser de oclusión o de primitivas escritas: `TIME_ELAPSED` no está en la
  tabla (sería un reloj de la GPU). La respuesta es exacta y la de oclusión es 0 o 1.
- **Superficie conocida:** lo que vuelve por `getBufferSubData` es la aritmética de coma flotante de la GPU real, sin
  alterar; solo lo ven los hosts allow∩js.

Demostración: `examples/webgl2-feedback.html` (2000 partículas, comparadas con el mismo movimiento en JavaScript).

## Fuera de alcance

WebGPU, texturas comprimidas (la lista de formatos está vacía), `WEBGL_multi_draw`, `readPixels` en formatos que no sean `RGBA`/`UNSIGNED_BYTE`;
`getUniform` y `getVertexAttrib` devuelven `null`.
