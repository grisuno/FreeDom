# line_break (`lbk_`) — dónde puede partirse una palabra

Puro, sin memoria ni I/O. UAX 14 con las elecciones de Firefox para lo que queda DENTRO de una palabra; el
espacio lo sigue partiendo `flow_text`. El oráculo es `tests/data/line_breaks.txt`, medido en Firefox con
`tools/ffbreaks.py` (`make line-breaks` lo regenera).

| Función | Entrada | Salida |
| :-- | :-- | :-- |
| `lbk_init` / `lbk_next` | palabra UTF-8 sin espacios, `keep_all` | desplazamiento de la próxima oportunidad: crece siempre, cae en límite de carácter, y vale `n` al final |
| `lbk_between` | dos trozos de una palabra en elementos inline distintos | 1 si la línea puede partirse entre ellos; un trozo vacío nunca |
| `lbk_last` | trozo que cabe | última oportunidad interior, 0 si no hay |
| `lbk_soft_hyphen` | corte | 1 si acaba en U+00AD, que entonces se pinta como «-» |

- Dado `well-known`, cuando no cabe, entonces parte tras el guion. Dado `2020-10`, entonces no.
- Dado texto chino o japonés, entonces parte entre ideogramas, pero nunca antes de `。` ni después de `「`.
- Dado `word-break: keep-all`, entonces no parte entre ideogramas ni sílabas.
- Dado `a<wbr>b`, entonces `page_view` antepone U+200B a `b` y ahí se puede partir.
- Dado `<b>foo</b>bar` sin espacio, entonces los dos trozos van juntos a la línea siguiente.
- Dado UTF-8 mal formado, entonces cada byte es una letra: ni se detiene ni lee fuera de `n`.

Fuera de alcance: `hyphens: auto`, `line-break`, tailandés/lao/jemer (piden diccionario).
Pruebas: `test_line_break`, `make fuzz-lbk`.
