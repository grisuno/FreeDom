# msg_port (`mp_`) -- `MessagePort` transferido entre ventanas (tanda 112, 2026-11-30)

Doctrina: allow∩js recibe todo lo de Firefox (`spec/popup_link.md`). Caso real: el iframe
`accounts.google.com/_/bscframe` crea un `MessageChannel` y le pasa un extremo a su padre con
`parent.postMessage(m, origin, [port])`; el padre habla después por `e.ports[0]`. Sin esto el login de
Google fallaba con "not a function" (`event.ports` siempre vacío).

## 1. Modelo

- Un canal tiene dos extremos (lado 0 y 1). Mientras los dos viven en el mismo worker es el
  `MessageChannel` local de siempre. Al transferir un extremo a otra ventana el worker le da al canal
  un **gid** aleatorio de 53 bits; el extremo que queda se vuelve remoto.
- El padre (confiable) guarda, por gid, **qué ventana (uid) tiene cada extremo**. Ventana = pestaña
  o frame (mismo espacio de uids, `spec/frame_broker.md` §6).
- **Capacidad, no origen:** un puerto se usa sin chequeo de origen (como en HTML); la seguridad es
  que solo la ventana que TIENE el extremo puede usarlo o transferirlo. Un gid falsificado o ajeno se
  descarta en silencio.

## 2. Módulo puro

- `mp_transfer(t, from, to, gid, side)`: el extremo `side` pasa de `from` a `to`. Si el gid no existe
  se registra (`holder[side] = to`, `holder[1-side] = from`: el otro extremo se quedó en el emisor).
  Si existe, exige `holder[side] == from`. 0 / -1 (gid 0 o > 2^53, lado inválido, `from == to`,
  `from` no lo tiene, tabla llena — fail-closed).
- `mp_route(t, from, gid, side, &dest)`: `from` envía por su extremo `side`; `dest = holder[1-side]`.
  -1 si `from` no tiene ese extremo.
- `mp_close(t, from, gid, side)`: el titular cierra su extremo: el canal entero se olvida.
- `mp_gone(t, uid)`: la ventana desapareció: se olvida todo canal con un extremo suyo.
- `mp_parse(s, n, out, cap)`: lista `gid:lado,gid:lado` (≤ `MP_MAX_PER_MSG` = 8). Cualquier byte
  fuera de la gramática => -1 (se descarta la lista entera, no el mensaje).
- Tope `MP_MAX_CHANNELS` (256).

## 3. Canal del worker

- Todo `postMessage` entre ventanas (frames §4 y popups) lleva ahora `targetOrigin\nPUERTOS\nJSON`
  (PUERTOS puede ser vacío); se entrega como `origen\nrel\nPUERTOS\nJSON`, con PUERTOS reescrito por
  el padre: solo los extremos cuya transferencia validó.
- op 12 `PORT_POST`: data `gid:lado\nPUERTOS\nJSON`. ev 9 `PORT_MSG`: data `gid:lado\nPUERTOS\nJSON`,
  `lado` = el extremo que RECIBE. op 13 `PORT_CLOSE`: data `gid:lado`.
- El JSON se parsea como DATO. `event.ports` son proxies `MessagePort` (`postMessage`, `onmessage`,
  `addEventListener`, `start`, `close`). `event.origin` de un mensaje de puerto es `""` (HTML).

## 4. Fuera de alcance

- Puertos anidados dentro de los datos (solo la lista de transferencia).
- `close` no avisa al otro extremo (HTML tampoco lo garantizaba hasta `close` event, 2023).
- Transferibles que no son puertos (`ArrayBuffer`, `OffscreenCanvas`): se copian por JSON.

## 5. Puertos dentro de un mismo proceso (tanda 118, 2026-12-04)

`window.postMessage` a la propia ventana, `Worker.postMessage` (ambos sentidos) y un puerto enviado por
otro puerto transfieren los `MessagePort` de la lista (antes `event.ports` llegaba vacío y el canal
`recaptcha-setup` no se abría nunca).

- Dado un puerto sin arrancar, cuando le llegan mensajes, entonces esperan en su cola hasta `start()` u
  `onmessage=` (`addEventListener` solo no lo arranca). Una tarea por mensaje.
- Dado un puerto transferido, entonces el objeto original queda inerte y un objeto nuevo hereda el par, la
  identidad remota y la cola. Si sale a otra ventana, lo que tenía en cola lo reenvía el extremo que se queda.
- Transferir un puerto ya transferido, repetido o el propio emisor: `DataCloneError`.
- Las tareas del host usan `__later` (el `setTimeout` nativo): una página puede reemplazar `setTimeout`
  (Facebook lo hace) y un mensaje perdido detiene el planificador de React.
