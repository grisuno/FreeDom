# `xfer_loop` (`xl_`) — un solo hilo toca las conexiones

Las descargas de una página corren en varios hilos y compartían el *pool* de conexiones de libcurl
con `CURL_LOCK_DATA_CONNECT` y un mutex. libcurl declara que eso **no está soportado** entre hilos
concurrentes: dos hilos multiplexaban sobre la misma conexión HTTP/2 y la ventana moría con SIGSEGV
dentro de `curl_multi_perform` (medido: `coredumpctl`, YouTube, 2026-12-14).

## Contrato
- Dado un *easy handle* ya configurado, cuando un hilo llama a `xl_run`, entonces la transferencia la
  ejecuta el hilo de red y el llamador espera; devuelve el `CURLcode` que habría dado
  `curl_easy_perform`. El handle vuelve a ser del llamador, desconectado del *pool*.
- Las conexiones se reutilizan y multiplexan entre peticiones de cualquier hilo **del mismo sitio**: una petición a un
  host cuya conexión se está abriendo la espera (`CURLOPT_PIPEWAIT`) en vez de abrir otra.
- Los callbacks del handle corren en el hilo de red: no bloquean ni lanzan otra transferencia.
- Sin hilo de red (no se pudo crear), la transferencia corre en el llamador con su propia conexión.

## Un *pool* por sitio de la barra de direcciones (tanda 167)
Una conexión viva identifica al visitante tanto como una cookie: el mismo rastreador incrustado en dos sitios recibía
los dos por el mismo socket. `xl_run(h, site)` elige un `CURLM` por sitio, con la clave del tarro (`cj_site`), todos en
el mismo hilo (`curl_multi_waitfds` + un `eventfd`).
- **Dado** un tercero en los sitios A y B, **entonces** ve una conexión distinta en cada uno.
- **Dado** un sitio sin peticiones, **entonces** sus conexiones se cierran a los dos minutos (se mira al despertar el
  hilo, como mucho uno después) o cuando hay 12 sitios inactivos más recientes.
- **Dado** `xl_forget()` (la ventana se bloquea), **entonces** se cierran ya todas las que no tienen petición: sus búferes guardan lo
  último que trajeron.
- **Dado** un proxy SOCKS5 (Tor), **entonces** cada sitio se identifica con su nombre y un secreto por ejecución: Tor da
  un circuito a cada identificación (`IsolateSOCKSAuth`, activo por defecto), como Tor Browser.

Queda fuera: la IP, que es la misma en todos los sitios sin Tor ni VPN.

## Seguridad
- Nada cambia en la política: cada handle lleva su `OPENSOCKETFUNCTION`, su `PREREQFUNCTION` y su
  verificación TLS, y una conexión solo se reutiliza con la misma configuración TLS y proxy.
- Sin reanudación de sesión TLS (`SSL_SESSIONID_CACHE` 0): un ticket es un identificador entre
  peticiones.
- El WebSocket no pasa por aquí: su conexión es suya (`CONNECT_ONLY`).
