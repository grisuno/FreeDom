# webcrypto (`wcr_`) + `js_crypto` (`jcr_`) — Web Cryptography API

## Problema (medido, 2026-12-15)

`crypto.subtle` solo tenía `digest`; el resto devolvía `null`. accounts.google.com llama
`generateKey({name:'ECDH', namedCurve:'P-256'}, true, ['deriveKey'])`, `exportKey('raw', publicKey)` y
`exportKey('jwk', privateKey)` y manda la clave pública (65 bytes, base64) dentro de la atestación del paso
«Next». En Freedom ese campo faltaba (medido campo a campo contra Firefox 153): el login terminaba en
`/signin/rejected`. WebCrypto es además base de la web moderna (PKCE, E2EE, firmas de clientes).

## Contrato

- `webcrypto.c` (puro sobre bytes, OpenSSL 3.5+ nativo; sin estado global, sin I/O salvo `RAND_bytes`):
  curvas P-256/P-384/P-521 (escalar `d` big-endian de `wcr_scalar_len`, punto sin comprimir `0x04‖X‖Y`),
  `wcr_ec_generate`, `wcr_ec_check`, `wcr_ec_pair_check`, `wcr_ecdh`, `wcr_ecdsa_sign`/`verify` (firma P1363
  `r‖s`), `wcr_hmac`, `wcr_aes_gcm`, `wcr_aes_cbc` (PKCS#7), `wcr_aes_ctr` (rechaza si el contador de
  `ctr_bits` daría la vuelta), `wcr_hkdf`, `wcr_pbkdf2`, SPKI/PKCS#8 de claves EC, `wcr_random`.
  0 = hecho, −1 = error (entrada inválida o fallo de OpenSSL). Nada se escribe a medias que se use.
- `js_crypto.c`: `crypto.subtle` (`SubtleCrypto`) y `CryptoKey` con la forma de Firefox. `generateKey`,
  `importKey`/`exportKey` (`raw`, `jwk`, `spki`, `pkcs8`), `sign`/`verify` (ECDSA, HMAC), `encrypt`/`decrypt`
  (AES-GCM/CBC/CTR), `deriveBits`/`deriveKey` (ECDH, HKDF, PBKDF2), `wrapKey`/`unwrapKey` (export+encrypt),
  `digest`. Error = promesa rechazada con `DOMException` del nombre de la spec (`NotSupportedError`,
  `InvalidAccessError`, `DataError`, `OperationError`, `SyntaxError`).

## Garantías

- **El material de una clave no es alcanzable por la página:** vive en un `WeakMap` del cierre del shim
  (código del host sin fuente, `jn_host_eval`); una clave `extractable:false` nunca sale por `exportKey`.
- El worker sigue sin abrir archivos: `wcr_prime` inicializa libcrypto (sin `openssl.cnf`) y ejercita cada
  primitiva **antes** de seccomp.
- `usages` se comprueban como en la spec (una clave sin `sign` no firma: `InvalidAccessError`).

## Dado-Cuando-Entonces

- **Dado** una página de Google, **cuando** genera un par ECDH P-256 y exporta la pública en `raw`, **entonces**
  recibe 65 bytes que empiezan por `0x04`, y la privada en `jwk` lleva `kty:"EC"`, `crv`, `x`, `y`, `d`.
- **Dado** dos pares ECDH, **cuando** cada uno deriva con la pública del otro, **entonces** los secretos coinciden.
- **Dado** una firma ECDSA, **cuando** se altera un byte del mensaje, **entonces** `verify` es `false`.
- **Dado** AES-GCM, **cuando** se altera el texto cifrado, **entonces** `decrypt` rechaza con `OperationError`.

## Fuera de alcance (abierto)

Ed25519/X25519, AES-KW, claves EC comprimidas en `raw`.

## RSA (`webcrypto_rsa`, `wrs_`, tanda 158)

`RSA-OAEP`, `RSA-PSS` y `RSASSA-PKCS1-v1_5`: `generateKey`, `importKey`/`exportKey` (`spki`, `pkcs8`, `jwk`), `encrypt`/`decrypt`,
`sign`/`verify`, `wrapKey`/`unwrapKey`. Lo usan los gestores de contraseñas y el acceso por QR de Discord.

- Una clave es su DER, siempre como lo escribe este módulo: lo importado se comprueba y se vuelve a codificar.
- Módulo entre 1024 y 8192 bits; se genera desde 2048, con exponente 3 o 65537. Fuera de eso, error.
- El hash pertenece a la clave, no a la llamada. Un texto que no descifra da `OperationError` sin decir por qué.
- `wrs_prime` ejercita el código una vez antes de seccomp, como `wcr_prime`.
