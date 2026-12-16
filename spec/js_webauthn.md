# js_webauthn — WebAuthn como Firefox en Linux sin autenticador (tanda 129)

## Por qué

La página de inicio de sesión de Google pregunta si el navegador ofrece passkeys
(`PublicKeyCredential.isConditionalMediationAvailable()`) y pide una credencial
con `mediation: 'conditional'` para el autocompletado. En Freedom
`PublicKeyCredential` no existía y `navigator.credentials.get()` resolvía `null`
al instante para **cualquier** petición, algo que ningún navegador hace. Los
campos 13 y 14 de la atestación (`f.req` `/37/1`) valían `0,0` donde Firefox
manda `2,1`.

## Contrato

Ninguna operación alcanza hardware, el sistema ni la red: Freedom **no tiene
autenticador**. Responde como Firefox 153 en Linux sin llave conectada y sin
autenticador de plataforma (valores medidos en Firefox).

- Existen `Credential`, `PublicKeyCredential` (hereda de `Credential`),
  `AuthenticatorResponse`, `AuthenticatorAttestationResponse`,
  `AuthenticatorAssertionResponse` y `CredentialsContainer`, con los miembros
  de Firefox; `new X()` lanza `TypeError: Illegal constructor.`; un miembro de
  instancia llamado sobre otro objeto lanza `TypeError` (no hay instancias).
- `PublicKeyCredential.isConditionalMediationAvailable()` → `true`;
  `isUserVerifyingPlatformAuthenticatorAvailable()` → `false`;
  `getClientCapabilities()` → el registro de Firefox (17 claves).
- `parseRequestOptionsFromJSON`/`parseCreationOptionsFromJSON` convierten los
  campos base64url a `ArrayBuffer` y completan los valores por defecto del
  diccionario. Falta `challenge` ⇒ `TypeError` con el texto de Firefox; base64url
  inválido ⇒ `DOMException` `EncodingError`.
- `navigator.credentials.get(o)` / `create(o)`:
  - sin `publicKey` ⇒ rechazo `NotSupportedError: CredentialsContainer request is not supported.`;
  - `signal` ya abortada ⇒ rechazo con `signal.reason`;
  - contexto no seguro, `file:` o `rpId` que no es el host ni un sufijo de él ⇒
    `SecurityError: The operation is insecure.`;
  - `mediation: 'conditional'` (solo `get`) ⇒ queda pendiente hasta que la
    `signal` aborte (rechazo con su `reason`), como el autocompletado de passkeys
    sin passkeys;
  - modal ⇒ pendiente hasta `timeout` (por defecto 120 s, como Firefox) o el
    aborto, y entonces `NotAllowedError`: el usuario de Firefox sin llave
    termina igual.
- `store()` ⇒ `NotSupportedError`; `preventSilentAccess()` ⇒ resuelve.

## Fuera de alcance

Autenticadores reales (USB/NFC/BLE, CTAP2, híbrido), `[SecureContext]` (las
interfaces existen también en `http:`; Freedom ya navega solo por https salvo
`.i2p`) y la serialización de credenciales (no existe ninguna).
