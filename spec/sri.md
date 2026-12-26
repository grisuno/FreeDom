# sri — un subrecurso con `integrity` corre solo si es el que el autor firmó

Módulo puro `sri` (`sri_`), W3C Subresource Integrity §3. Una página de confianza carga scripts y hojas
de cualquier CDN; `integrity="sha384-…"` es lo que impide que un CDN comprometido ejecute otra cosa.
Antes el atributo se reflejaba en el DOM y **no se comprobaba**.

## Contrato

- `sri_hash_ok(tok, n, data, len)`: `tok` es `sha256-<base64>`, `sha384-…` o `sha512-…` (algoritmo sin
  distinguir mayúsculas, base64 o base64url, relleno opcional). 1 solo si `data` da ese resumen. Lo usa
  también `csp_match` para sus fuentes `'sha256-…'`.
- `sri_ok(integrity, data, len)`: 1 = el contenido puede usarse.

## Regla

- Dado un valor `NULL`, vacío o sin ningún algoritmo conocido, cuando se pregunta, entonces 1
  (SRI §3.3.4: metadatos vacíos = sin restricción).
- Dadas varias entradas, manda **solo el algoritmo más fuerte** presente; basta una coincidencia de él.
- Una entrada `algoritmo-valor?opciones`: las opciones se ignoran.
- Una entrada con algoritmo conocido y valor malformado **cuenta y no coincide** (falla cerrado).

## Quién pregunta (worker, sobre los bytes recibidos, antes de descodificar)

| Recurso | Dónde | Si no coincide |
| :-- | :-- | :-- |
| `<script src>` del documento (clásico, `defer`, módulo) | `tab_child_js` | no corre, `error` |
| `<script async src>` y los insertados por script | `js_dynscript` | no corre, `error` |
| `<link rel=stylesheet>` del documento | `tab_child_css` | no se aplica |
| `<link>` insertado por script | `tab_child_css` (`link_reply`) | no se aplica, `error` |
| `fetch(…, {integrity})` | `js_fetch` | `TypeError` |

Consola: `None of the hashes in the integrity attribute match the content of the subresource at …`.

## Fuera de alcance

`integrity` del import map (los módulos importados por otro), `Integrity-Policy`, y exigir CORS a un
recurso de otro origen con `integrity` (el contenido se verifica igual).
