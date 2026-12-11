# js_wasm (`jw_`) -- WebAssembly en el worker confinado (tanda 113, 2026-12-01)

Doctrina del dueño (2026-11-30): allow∩js recibe todo lo de Firefox; para WebAssembly, **una
biblioteca madura**, nunca un intérprete a medias. Elegida: **WAMR** (Bytecode Alliance), tag en
`third_party/wamr/VERSION`. Motivo: hCaptcha, Cloudflare Turnstile y desafíos anti-bot compilados de
Rust/Go exigen `WebAssembly`.

## 1. Superficie y confinamiento

- Solo para páginas allow∩js (el mismo bit `net` que XHR/WebSocket). Todo otro host: `typeof
  WebAssembly === 'undefined'`, como hoy.
- WAMR corre **dentro del worker** ya confinado (seccomp W^X, Landlock, namespaces). Build:
  intérprete clásico; sin JIT/AOT (no hay `PROT_EXEC` que pedir), sin WASI/libc (cero I/O del host),
  sin hilos ni memoria compartida, cotas por software (sin manejador de señales ni reserva de 8 GiB),
  sin escribir GS (`arch_prctl` no está en la allowlist), sin señales de despertar.
- **Cotas anti-DoS** (`FC_WASM_*`): bytes de módulo ≤ 32 MiB; memoria lineal ≤ 16384 páginas
  (1 GiB); pila del intérprete 256 KiB; **instrucciones por llamada** ≤ `FC_WASM_INSN_PER_CALL`
  (metering de WAMR): un bucle infinito es un `RuntimeError`, no un worker colgado.

## 2. API (WebAssembly JS API, subconjunto)

`validate`, `Module` (+ `Module.exports/imports/customSections`), `Instance` (`.exports`),
`compile`, `instantiate` (bytes o Module), `compileStreaming`/`instantiateStreaming` (vía
`response.arrayBuffer()`), `Memory` (la exportada, y desde la tanda 124 también `new WebAssembly.Memory({initial, maximum})`: la API C de WAMR no tiene memoria suelta, así que es la única exportación de un módulo generado con una función interna que hace `memory.grow` — sin ella WAMR fija `maximum = initial`; descriptor inválido ⇒ `TypeError`/`RangeError` como el navegador, test `test_standalone_memory`; `buffer`, `grow`), `Global` (exportado:
`value`, `valueOf`), `Table` (exportada: `length`, `get`), `CompileError`/`LinkError`/`RuntimeError`.

- Importaciones: funciones JS (cualquier callable de `importObject[mod][name]`) y globales
  constantes. **Memoria/tabla importadas => `LinkError`** (la C API de WAMR no las soporta; Rust
  wasm-bindgen, Go y Emscripten moderno exportan su memoria).
- Valores: `i32` ↔ Number, `i64` ↔ BigInt, `f32/f64` ↔ Number, `externref/funcref` => `null`.
- Una trampa de wasm (o un throw de una importación) llega como `RuntimeError` con el mensaje de WAMR.

## 3. Memoria: el `ArrayBuffer` aliasea la memoria lineal

- `memory.buffer` es un `ArrayBuffer` SOBRE la memoria lineal (sin copia). La memoria puede moverse al
  crecer, así que el puente compara base y tamaño en **cada transición JS↔wasm** (vuelta de una
  exportada, entrada a una importación, `grow` desde JS) y, si cambió, **desconecta** el buffer
  viejo (`detach`: longitud 0, como en un navegador) antes de que JS vuelva a correr. JS nunca
  observa memoria liberada.
- La instancia vive mientras viva su objeto JS o cualquier buffer que la aliasee (cuenta de refs).

## 4. Dado-Cuando-Entonces

- Dado un módulo con `add(i32,i32)`, cuando se instancia, entonces `exports.add(2,3) === 5`.
- Dado un módulo que importa `env.log(i32)`, cuando su exportada llama, entonces la función JS
  recibe el número; si la JS lanza, la exportada lanza `RuntimeError`.
- Dado `memory.grow(1)` desde JS o desde wasm, entonces el buffer viejo tiene `byteLength === 0` y
  `memory.buffer` nuevo mide una página más.
- Dado `loop br 0`, entonces `RuntimeError` (presupuesto de instrucciones), y el worker sigue vivo.
- Dados bytes basura, `validate` es `false` y `new Module` lanza `CompileError`.
- Dada una página no allow∩js, `typeof WebAssembly === 'undefined'`.
- Fuzz: `make fuzz-wasm` (cargador de WAMR + puente, bytes hostiles).
