# web_store (`cws_`) — instalar extensiones de Chrome y Brave desde su tienda

> Tanda 158. Brave instala desde la Chrome Web Store. Allí el botón «Add to Chrome» está apagado para todo
> navegador que no sea Chrome, así que el botón lo pone Freedom: una ficha **Add to Freedom** dentro de la
> barra de direcciones cuando la página es la de una extensión.

## Qué se ve

En `https://chromewebstore.google.com/detail/…/<id>` (y en la dirección antigua
`https://chrome.google.com/webstore/detail/…/<id>`) la píldora muestra «Add to Freedom»; con la extensión
ya instalada, «Remove». El clic abre el panel de siempre (`spec/ext_prompt.md`): descarga → permisos → Add.

## Contrato (puro, sin I/O)

- `cws_item_id(url, out)`: el id (32 letras `a`–`p`) de la página de una extensión; 0 si la URL no es
  exactamente de la tienda (host exacto, https, sin puerto ni credenciales).
- `cws_crx_url(id, out, cap)`: la dirección del paquete en el servicio de actualizaciones de Google.
- `cws_crx_id(data, len, out)`: el id que dice llevar un CRX3 (sin verificar). 0 si no es un CRX3 legible.
- `cws_crx_verify(data, len, out)`: `CWS_OK` solo si una prueba RSA o ECDSA de la cabecera firma
  `"CRX3 SignedData\0" + len + signed_header_data + zip` con la clave cuyo SHA-256 (16 bytes) **es** el id.
  Otra firma válida cuya clave no es la del id no basta. Un CRX2 es `CWS_ERR_FORMAT`.

## Garantías

- Un `.crx` versión 3 con firma rota no se ofrece, venga de donde venga. Desde la tienda, además, el id
  firmado tiene que ser el de la página: otro paquete no puede ocupar su sitio.
- La página no participa: ni ve la ficha ni puede pulsarla. Sin el clic en **Add** no se instala nada.
- El paquete se guarda como `<id>.crx`: `runtime.id` y `chrome-extension://<id>` valen lo mismo que en Chrome.
- Cabecera hostil: protobuf con todas las longitudes acotadas; máximo `CWS_MAX_PROOFS` firmas.

## Dado-Cuando-Entonces

- Dado `https://chromewebstore.google.com.evil.example/detail/x/<id>`, entonces no hay ficha.
- Dado un CRX3 bien firmado, cuando se cambia un byte del zip, entonces `CWS_ERR_SIGNATURE`.
- Dado un CRX3 firmado por otra clave pero con el `crx_id` de la víctima, entonces `CWS_ERR_SIGNATURE`.
- Dado un paquete de la tienda cuyo id no es el de la página, entonces el panel dice que no coincide.

## Fuera de alcance

Temas y aplicaciones de la tienda (el manifest los rechaza), actualización automática, tienda de Edge.
