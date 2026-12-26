# csp — ¿puede este documento ejecutar sus manejadores en línea?

Módulo puro `csp` (`csp_`). Freedom no aplica CSP entera; aplica la parte sin la cual dar
`onclick="…"` a una página de confianza sería peor que Firefox: una inyección
`<img src=x onerror=…>` que la política del sitio prohíbe **no corre**.

## Contrato

- `csp_inline_attr_ok(lista, n)`: la lista de políticas de un `Content-Security-Policy` (separadas
  por coma). 1 solo si **todas** admiten manejadores en línea.
- `csp_headers_inline_attr_ok(líneas)`: las cabeceras `nombre: valor\n` de una respuesta. Todas las
  `Content-Security-Policy` cuentan; `-Report-Only` no. `NULL` (no se sabe con qué cabeceras llegó)
  ⇒ 0.

## Regla (CSP 3 §4.2.3, §6.1.11, §6.7.3.2)

- Dado una política, la directiva que manda es `script-src-attr`; si falta, `script-src`; si falta,
  `default-src`; si ninguna está, admite. De una directiva repetida vale la primera.
- Admite si su lista tiene `'unsafe-inline'` y **no** tiene ningún nonce, hash ni `'strict-dynamic'`
  (que lo anulan). Sin distinguir mayúsculas.
- `'unsafe-hashes'` con el hash del manejador: no se calcula ⇒ se deniega (falla cerrado).
- **Un worker no lleva nonce**: si la directiva efectiva (`worker-src`, `child-src`, `script-src` o
  `default-src`) contiene `'strict-dynamic'`, el worker se admite (como Chrome y Firefox: Google
  reCAPTCHA carga `webworker.js` desde un `script-src` con nonce y `'strict-dynamic'`). Una
  `worker-src 'none'` o `child-src 'none'` explícita sigue denegando, porque no cae a `script-src`.
  La lista `'strict-dynamic'` no anula las demás fuentes para workers (`https:` sigue valiendo).

## Quién pregunta

- El padre, con las cabeceras del fetch que entregó **ese** documento: `tab_set_inline_handlers`
  (apagado por defecto) ⇒ bit `TAB_NET_INLINE_BIT` de `OP_LOAD`, que solo existe con red concedida
  (allow∩js).
- El worker, con los `<meta http-equiv=content-security-policy>` del documento analizado
  (`hp_config.strip_event_handlers == 0` ⇒ `hp_parse` los lee y, si alguno lo prohíbe, quita los
  `on*` igual que siempre).
- Todo otro host conserva la regla anterior: los `on*` se quitan al analizar.

Los manejadores en sí: `spec/js_dom.md` «Manejadores en línea».

## Fuera de alcance

`report-uri`/`report-to` y el resto de directivas no citadas. `frame-ancestors`, `sandbox` y `frame-src`: `spec/frame_policy.md`.
