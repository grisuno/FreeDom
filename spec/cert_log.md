# cert_log (`clg_`) — un certificado que nadie puede ver no entra

Una autoridad engañada o comprometida puede emitir un certificado válido de cualquier sitio. Certificate Transparency
obliga a publicarlo: cada registro público que lo apunta firma un recibo (SCT). Freedom ya pedía los recibos en el
apretón de manos (`spec/wire_identity.md`) pero no los miraba. Ahora los exige, con la política de Firefox.

Los recibos vienen con el certificado, la conexión o la prueba OCSP grapada: **no se consulta a nadie**.

## Contrato

- `clg_check(sct, leaf, issuer, list, now, &r)`: verifica la firma de un recibo contra la clave del registro.
- `clg_policy(receipts, n, lifetime_s)`: puro. 1 si los recibos verificados bastan.
- `clg_judge(leaf, issuer, root, scts, list, now)`: `CLG_EXEMPT`, `CLG_PUBLIC` o `CLG_HIDDEN`.
- `clg_known()`: la lista compilada (`src/cert_log_known.c`, generada por `make cert-logs`).

## Política (la de Firefox, `CTPolicyEnforcer.cpp`)

Un recibo **cuenta** si su firma es válida, su fecha no es futura, su registro está en la lista y, si el registro es de
tipo *tiled*, trae el índice de hoja. **Entonces** el certificado es público si se cumple una de las dos:

1. **Recibos de la conexión u OCSP:** dos o más registros admitidos distintos, de dos o más operadores.
2. **Recibos dentro del certificado:** dos registros distintos (tres si el certificado dura más de 180 días), de dos o
   más operadores y al menos uno admitido hoy. Un registro **retirado** cuenta solo si el recibo, y el más antiguo de
   los recibos admitidos, son anteriores a su retirada.

El mismo registro repetido cuenta una vez.

## Reglas

- **Dado** `CLG_HIDDEN`, **entonces** la conexión se corta antes de enviar la petición: `SF_ERR_CERT_HIDDEN`. Es
  autenticidad, no fuerza: ni `allow.conf` ni `Ctrl+Shift+E` lo relajan. Solo `--insecure`.
- **Dado** que la cadena acaba en una raíz que **no** es pública (una autoridad que instaló el usuario o su empresa),
  **entonces** `CLG_EXEMPT`: no publica en registros. La lista de raíces públicas va por SHA-256 de la clave.
- **Dado** que la lista compilada ha caducado (`expires`), **entonces** `CLG_EXEMPT`: los registros nuevos serían
  desconocidos y se rechazarían sitios legítimos. Firefox hace lo mismo. Hay que renovarla con cada versión.
- **Dado** que caducó, **entonces** no se apaga en silencio: aviso al arrancar, y en Ajustes → Privacy y → About. Desde
  `CLG_WARN_DAYS` antes, Ajustes lo anuncia y `make drift` se lo recuerda a quien publica (`clg_days_left`).
- **Dado** una sesión TLS reanudada, **entonces** no se juzga: el apretón original ya se juzgó.
- **OpenSSL 3.6 pierde los recibos** cuando la prueba grapada no trae ninguno (`SSL_get0_peer_scts` da `NULL`): la prueba,
  ya juzgada, se retira y se vuelven a pedir. Sin eso se rechazaban reddit, Apple o Microsoft.
- Se miran como mucho `CLG_MAX_RECEIPTS` recibos.

## Renovar la lista

`make cert-logs LOGS=<CTKnownLogs.h de Firefox> [ROOTS=<directorio de raíces .crt>]`. La cabecera está en el código de
Firefox, `security/ct/CTKnownLogs.h` (MPL 2.0). Los registros de prueba de sus compilaciones DEBUG no entran.

## Medido (2026-12-26)

De 138 sitios (`config/allow.conf` y bancos, gobiernos y autoridades de varios países), 123 completaron el apretón y
ninguno fue rechazado por este motivo.

## Fuera de alcance

Comprobar que el registro cumplió su promesa (pedir la prueba de inclusión le diría qué sitio se visita).
