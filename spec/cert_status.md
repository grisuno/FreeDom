# cert_status (`cst_`) — un certificado revocado no entra

Freedom pide en cada apretón de manos el estado OCSP grapado (`status_request`, como Firefox:
`spec/wire_identity.md`) y hasta la tanda 169 no leía la respuesta: un servidor que entregaba la prueba de que su
propio certificado estaba **revocado** se cargaba igual.

## Contrato

- `cst_judge(der, n, leaf, chain, store, now)`: qué dice una respuesta OCSP grapada sobre `leaf`.

| Resultado | Cuándo |
| :-- | :-- |
| `CST_NONE` | no hay respuesta |
| `CST_GOOD` | firmada por el emisor (o su delegado OCSP), vigente, sobre este certificado: válido |
| `CST_REVOKED` | firmada igual, sobre este certificado: revocado |
| `CST_INVALID` | ilegible, demasiado grande, sin firma válida, de otro certificado, caducada, del futuro o `unknown` |

- `cst_must_staple(leaf)`: el certificado exige respuesta grapada (RFC 7633, `status_request`).
- `cst_refuses(verdict, must_staple)`: puro. 1 si la conexión se rechaza.
- `cst_install(ssl_ctx, logs, &refused)`: juzga cada apretón de manos completo de ese contexto, primero la prueba y luego
  los registros públicos (`spec/cert_log.md`); al rechazar escribe el motivo en `refused` (`CST_BY_AUTHORITY`,
  `CST_NO_STAPLE`, `CST_NOT_PUBLIC`) y corta **antes** de enviar la petición.

## Reglas

- **Dado** `CST_REVOKED`, **entonces** se rechaza siempre: `SF_ERR_CERT_REVOKED`. Es autenticidad, no fuerza: ni
  `allow.conf` ni la escalera de reintentos ni `Ctrl+Shift+E` lo relajan. Solo `--insecure`, que apaga la verificación.
- **Dado** un certificado *must-staple*, **cuando** la respuesta no es `CST_GOOD`, **entonces** se rechaza: `SF_ERR_CERT_UNPROVEN`.
- **Dado** cualquier otro certificado con `CST_NONE` o `CST_INVALID`, **entonces** se acepta: quien robó una clave
  revocada simplemente no grapa nada, así que rechazar una respuesta rota solo castiga a servidores mal cuidados.
- **Una revocación no caduca**: un `revoked` bien firmado vale aunque su `nextUpdate` haya pasado. Un `good` no.
- **Dado** una sesión TLS reanudada, **entonces** no se juzga: no trae certificado y el apretón original ya se juzgó.
- **Nunca se pregunta a la autoridad** (OCSP en línea): le contaría qué sitio se visita. Por lo mismo no hay CRL.
- La respuesta es contenido hostil: tope `CST_MAX_BYTES`, `make fuzz-cst`.

## Fuera de alcance

Una revocación que el servidor no confiesa (haría falta un filtro local tipo CRLite); los certificados intermedios.
