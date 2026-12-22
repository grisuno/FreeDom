# dnr_regex (`drx_`) — `regexFilter` en tiempo lineal

Tanda 136. Módulo puro (sin I/O) que compila y ejecuta el `regexFilter` de una regla
`declarativeNetRequest` (`spec/dnr.md`). Lo usa el **padre** sobre la URL de cada petición: la
URL es contenido hostil, así que el motor **no hace backtracking**. Es una máquina de Pike
(simulación de NFA de Thompson): tiempo `O(|programa| · |URL|)`, memoria `O(|programa|)`, sin
recursión sobre la entrada. Sustituye a RE2 (Chrome) sin una dependencia nueva.

## 1. Sintaxis aceptada (subconjunto de RE2)

| Forma | Significado |
| :-- | :-- |
| `a`, `\.`, `\/`, cualquier puntuación escapada | literal (byte) |
| `.` | cualquier byte salvo `\n` |
| `[abc]`, `[a-z]`, `[^…]`, con escapes y `\d\w\s` dentro | clase de bytes |
| `\d \D \w \W \s \S` | clases ASCII de RE2 |
| `\n \r \t \f \v \xHH` | bytes |
| `^`, `$`, `\A`, `\z` | principio / fin del texto (sin modo multilínea) |
| `\b`, `\B` | frontera de palabra ASCII / no frontera |
| `( )`, `(?: )`, `(?P<n> )`, `(?<n> )` | grupo (las capturas no se usan) |
| `(?i)` al principio | sin distinción de mayúsculas |
| `|` | alternativa |
| `* + ? {n} {n,} {n,m}` y sus formas perezosas `…?` | repetición (`n, m ≤ 1000`) |
| `{` que no forma una repetición | literal (como RE2) |

Todo lo demás —referencias atrás, `\p{…}`, clases POSIX `[:alpha:]`, otras banderas,
cuantificadores posesivos, `\C`, grupos sin cerrar, clases vacías— es **error de compilación**:
la regla se descarta al cargar (las demás siguen) y `isRegexSupported` responde
`{isSupported:false, reason:'syntaxError'}`. Un programa de más de `DRX_MAX_PROG` instrucciones
(repeticiones expandidas) es `memoryLimitExceeded`, igual que el tope de memoria de RE2 en Chrome.

Los bytes son bytes: `.` consume un byte, no un punto de código UTF-8 (una URL ya viene
codificada en porcentaje; la diferencia con RE2 queda documentada, no oculta).

## 2. Semántica

Búsqueda (no anclada salvo `^`/`$`): la regla coincide si **alguna** subcadena de la URL
coincide. Sin `isUrlFilterCaseSensitive: true` (el defecto de Chrome desde la 118), letras ASCII
de patrón y texto se comparan sin distinción de mayúsculas.

## 3. Dado-Cuando-Entonces

| Dado | Cuando | Entonces |
| :-- | :-- | :-- |
| `^https?://([a-z]+\.)?ads\.example/` | URL `https://x.ads.example/a` | coincide |
| ídem | `https://example.com/?u=https://ads.example/` | no coincide (anclado) |
| `(a+)+$` | 30 000 `a` seguidas de `b` | no coincide, en tiempo lineal |
| `a{1001}`, `\1`, `[[:alpha:]]`, `(?s)x`, `(a` | compila | error; la regla se descarta |
| `/track\d{2,4}\.js` sensible a mayúsculas | `/TRACK123.js` | no coincide; sin la bandera, sí |
| una regla `regexFilter` de `block` | petición que coincide | bloqueada por el padre como cualquier regla DNR |

## 4. Garantías

- Sin backtracking: el trabajo por URL está acotado por `DRX_MAX_PROG · |URL|`.
- Sin recursión sobre la entrada; la recursión del compilador está acotada por
  `DRX_MAX_DEPTH` (anidamiento de grupos).
- `fuzz-drx`: oráculo de backtracking sobre el árbol (mismo lenguaje), comprobado con mutante.

## Grupos

`drx_compile_groups` guarda dónde cae cada grupo (hasta 9) y `drx_match` devuelve la coincidencia más a la
izquierda, prefiriendo la primera alternativa, como RE2. Recorre en profundidad con una marca por par
(instrucción, posición), que no se limpia entre comienzos: lineal también con `(a+)+$`. Si su memoria no
alcanza devuelve -1 y la regla no redirige. `fuzz-drx` exige que coincida con `drx_search` y que el comienzo
sea el del oráculo con retroceso.

Fuera de alcance: Unicode.

## 5. Verificado (tanda 136)

`test_dnr_regex` 3/3 (sintaxis, rechazos, `(a+)+$` sobre 30 000 bytes en tiempo lineal),
`test_dnr` `test_regex_filter` (rojo comprobado quitando la coincidencia), `test_ext_api`
(`isRegexSupported`, tope de 1000), `fuzz-drx` con oráculo de backtracking (mutante «una copia
opcional menos en `{n,m}`» muerto). uBOL en la ventana real: ver `spec/dnr.md`.

Para llegar ahí hizo falta arreglar la mensajería del fondo (`spec/ext_background.md`): uBOL
lanza ~600 llamadas a `isRegexSupported` en una sola operación y el worker rechazaba todo lo que
pasaba de 64 («Could not establish connection»).
