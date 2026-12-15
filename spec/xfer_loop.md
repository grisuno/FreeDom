# `xfer_loop` (`xl_`) — un solo hilo toca las conexiones

Las descargas de una página corren en varios hilos y compartían el *pool* de conexiones de libcurl
con `CURL_LOCK_DATA_CONNECT` y un mutex. libcurl declara que eso **no está soportado** entre hilos
concurrentes: dos hilos multiplexaban sobre la misma conexión HTTP/2 y la ventana moría con SIGSEGV
dentro de `curl_multi_perform` (medido: `coredumpctl`, YouTube, 2026-12-14).

## Contrato
- Dado un *easy handle* ya configurado, cuando un hilo llama a `xl_run`, entonces la transferencia la
  ejecuta el hilo de red y el llamador espera; devuelve el `CURLcode` que habría dado
  `curl_easy_perform`. El handle vuelve a ser del llamador, desconectado del *pool*.
- Las conexiones se reutilizan y multiplexan entre peticiones de cualquier hilo: una petición a un
  host cuya conexión se está abriendo la espera (`CURLOPT_PIPEWAIT`) en vez de abrir otra.
- Los callbacks del handle corren en el hilo de red: no bloquean ni lanzan otra transferencia.
- Sin hilo de red (no se pudo crear), la transferencia corre en el llamador con su propia conexión.

## Seguridad
- Nada cambia en la política: cada handle lleva su `OPENSOCKETFUNCTION`, su `PREREQFUNCTION` y su
  verificación TLS, y una conexión solo se reutiliza con la misma configuración TLS y proxy.
- Sin reanudación de sesión TLS (`SSL_SESSIONID_CACHE` 0): un ticket es un identificador entre
  peticiones.
- El WebSocket no pasa por aquí: su conexión es suya (`CONNECT_ONLY`).
