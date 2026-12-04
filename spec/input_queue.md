# input_queue (`iq_`): los eventos de la página nunca detienen la ventana

**Problema medido (2026-12-03).** Cada `mouseover`, rueda, tecla o clic era una llamada síncrona al worker en el
hilo que dibuja, y antes esperaba al temporizador que estuviera corriendo: 10-20 s sin responder en GitHub/jkanime.

- **Dado** un evento de entrada para la página, **cuando** ocurre, **entonces** se encola y la ventana sigue; el
  trabajo en segundo plano del tab los ejecuta en orden, de a uno, con prioridad sobre los temporizadores.
- **La acción por defecto es una continuación** y espera al veredicto: seguir el enlace, enviar el formulario o
  desplazar con una tecla ocurre cuando el manejador terminó y no canceló (HTML, *activation behavior*).
- **Una tecla no espera para siempre:** si la página no respondió en `FC_KEY_RESPONSE_MS` y no tiene un campo con foco,
  la ventana hace lo suyo (desplazar) y la página recibe la tecla igual, sin segunda acción (Firefox, APZ).
- **Fusión** (lo que un navegador también fusiona): rueda, `scroll` y `mousemove` repetidos sobre el mismo nodo son
  uno (gana el último); un `mouseout` del nodo cuyo `mouseover` aún no salió anula a los dos. Nunca se fusiona ni se
  descarta un clic, una pulsación, una tecla o un texto.
- **Texto tecleado:** el campo es del usuario mientras quede un evento suyo por entregar o la página no haya cambiado
  su valor; una vista que llega tarde no borra lo que se acaba de escribir, ni el foco ni el cursor.
- **Tope:** `IQ_MAX` elementos e `IQ_MAX_BYTES`; lo que no entra se rechaza y quien encola decide (fail-closed).
- Módulo puro: sin hilos, sin red, sin reloj.
