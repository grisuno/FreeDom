# spec: sel_syntax (`sx_`) — ¿es un selector sintácticamente válido?

## Problema

`document.querySelector('[')` devolvía `null`: el parser de selectores (`csel_parse`) falla cerrado
ante lo que no soporta y no distingue un selector **mal formado** de uno **válido pero no
soportado**. Firefox lanza `SyntaxError: Document.querySelector: '[' is not a valid selector`
(Selectors API §6, DOM §4.2.6 "scope-match a selectors string"): un bucle de reintentos o una
sonda de identidad (BotGuard) lo observa.

## Contrato

`int sx_valid(const char *s, size_t n)` — función pura, sin I/O ni asignación. 1 si `s[0,n)` es una
lista de selectores sintácticamente válida, 0 si no. **Conservadora:** solo devuelve 0 ante un error
de estructura que Firefox 153 también rechaza (medido); un nombre de pseudoclase o pseudoelemento
desconocido NO es un error aquí (lanzar ante un selector válido que el motor no conoce rompería
páginas; seguir devolviendo `null` es el comportamiento de siempre).

Los llamadores (`querySelector`, `querySelectorAll`, `matches`, `closest`) lanzan un `DOMException`
`SyntaxError` con el texto de Firefox: `"<Interfaz>.<método>: '<sel>' is not a valid selector"`.

### Dado-Cuando-Entonces

- Dado `""`, `" "`, `"a,"`, `",a"`, `"a,,b"` → 0 (lista con un elemento vacío).
- Dado `">a"`, `"p >"`, `"p ~ "`, `"p + + q"` → 0 (combinador al principio, al final o doble).
- Dado `"#"`, `"."`, `"p..b"`, `"#1"` → 0 (`#`/`.` sin identificador).
- Dado `"["`, `"p["`, `"[=a]"`, `"[a=b c]"`, `"[a=]"` → 0; `[id="a]` (cadena sin cerrar al final) → 1.
- Dado `"p("`, `"p)"`, `"p!"`, `"@"` → 0 (carácter fuera de la gramática).
- Dado `"p:nth-child("` → 0 (argumento vacío); `"p:is("`, `"p:where()"` → 1 (lista indulgente).
- Dado `"*|p"`, `"|p"`, `"p:not(.c)"`, `"p:has(> b)"`, `"p::before"`, `":foo"`, `"a\\:b"`, `"ñ"` → 1.
- Dado un comentario `/* */` entre compuestos → es blanco.

## Garantías

- Lee solo `s[0,n)`; no depende de NUL. Lineal en `n`; profundidad de paréntesis acotada
  (`SX_MAX_DEPTH`): más profundo ⇒ 0.
- `fuzz-sx`: nunca lee fuera del rango; para todo selector que `sx_valid` acepta, añadir `,*`
  sigue siendo válido y anteponer `,` lo invalida (oráculo estructural).

## Fuera de alcance

- Nombres de pseudoclases/pseudoelementos (`:foo`, `::foo`, `:webkit-any()` lanzan en Firefox).
- Validar el contenido de los argumentos funcionales más allá de «no vacío».
