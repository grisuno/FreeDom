# spec: debugger (`dbg_`, `jdbg_`) — puntos de ruptura y paso a paso en Freebug (tanda 160)

## Por qué

Freebug decía qué error lanzó una página, no por qué. Sin parar un script, mirar sus variables y avanzar línea a
línea, unas herramientas de desarrollo no lo son.

## Quién hace qué

- `dbg_core` (puro, sin motor ni E/S): la lista de puntos de ruptura, su texto, y la decisión «¿parar en esta
  sentencia?». La usan la ventana (guarda la lista) y el worker (decide).
- Motor (parche de QuickJS-ng, `third_party/quickjs/VERSION.md`): con un manejador instalado, cada sentencia de la
  página compila un `OP_debug` con su línea. Sin él no se emite nada: cero coste para quien no depura. El código del
  host (`hide_source`) nunca se instrumenta: no se puede entrar en un shim.
- `js_debug` (worker): escribe lo que ve el usuario (fuente alrededor, variables, pila) y espera.
- La pausa es una petición más del worker al padre (`TAG_PAUSE`): `[len][estado]` → `[len][orden]`. El worker queda
  **bloqueado en su tubería**, sin capacidad nueva; el padre acota las dos longitudes (`DBG_STATE_MAX`,
  `DBG_CMD_MAX`) y trata el texto como dato que solo se pinta.

## Contrato

- **Dado** Freebug abierto, **cuando** se pulsa `F5` en su ventana, **entonces** la página se recarga con el depurador
  puesto: Script lista cada script con su fuente (externos y módulos incluidos) y se puede parar en ellos. Recargar
  desde la ventana lo mantiene; con Freebug cerrado nada se para, y lo que se cargue así no lleva depurador.
- **Cuando** se pulsa una línea de la fuente en Script, se pone o quita ahí un punto de ruptura (marca roja). Una línea donde no empieza ninguna sentencia (sin `|` tras su número) lo pone en la siguiente que sí. Vale
  desde la siguiente sentencia, y al recargar. Máximo `DBG_MAX_BREAKS`, solo en RAM.
- **Cuando** la página llega a esa línea (al cargar, en un evento o en un temporizador), se para **antes** de
  ejecutarla; Freebug muestra dónde, por qué, las variables de la función (y las exteriores que usa) y la pila.
  También se para en `debugger;`.
- `F8` sigue; `F10` pasa a la siguiente línea sin entrar en llamadas; `F11` entra; `Mayús+F11` sale de la función. Si
  la función parada devolvió al navegador, un paso equivale a seguir: no salta a otro evento.
- `Enter` evalúa la expresión del editor con las variables de la función parada: se leen, no se asignan.
- Una línea para una vez, aunque tenga varias sentencias, hasta que corra otra línea u otra tarea.
- El tiempo parado no es de la página: su plazo de ejecución se alarga lo mismo.

## La ventana nunca espera

El worker se para dentro de una operación que corre en un hilo; la ventana sigue viva. Todo lo que obligaría a la
ventana a esperar a ese hilo (cerrar o cambiar de pestaña, navegar, Detener) **suelta** la
pausa antes: el script sigue. Solo se para la página que está en pantalla. Con un script parado, los otros paneles
esperan a que siga. Un script evaluado desde la consola corre en el hilo de la ventana y no se para.

## Mirar no ejecuta

Una variable se muestra leyendo sus propiedades propias de datos por descriptor: un *getter* aparece como `(getter)`
y no corre. Una expresión del usuario sí puede ejecutar código de la página, y durante ella no se para nada.

## Privacidad

Con el depurador puesto la página puede notar que sus sentencias tardan más, como en cualquier navegador; sin él el
código compilado es idéntico al de antes.

## Fuera de alcance

El script inicial de un archivo local (`file://` se carga en el hilo de la ventana; sus eventos y temporizadores sí se
paran), iframes, workers de la página y extensiones (no se paran), puntos condicionales, asignar variables, ver el código
minificado formateado y los *source maps*.
