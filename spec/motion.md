# motion — animaciones y transiciones CSS

> Módulos puros `css_motion` (`cmo_`: los datos) y `motion` (`mo_`: qué se ve en un instante), con `src/css_keyframes.c` (lectura de `@keyframes`), `src/tab_child_motion.c` (los eventos de la página) y `gui/bui_motion.c` (el reloj de la ventana). Norma: CSS Animations 1, CSS Transitions 1, CSS Easing 1.

## 1. Reparto

El worker deriva el documento y dice **qué se mueve y cómo** (longhands, fotogramas, valor base); la ventana dice **qué se ve ahora**. Un cuadro de animación no pregunta nada al worker ni re-deriva la página: solo cambia los valores que el pintor lee de cada caja.

- El mismo módulo `motion` corre en los dos lados: en la ventana para pintar, en el worker para saber cuándo disparar los eventos.
- El reloj es siempre un argumento. Ninguna función lee la hora.

## 2. Datos (`css_motion`)

- **Dado** un longhand `animation-*` o `transition-*`, **cuando** toda su lista es válida, **entonces** se guarda entera; si un solo ítem no lo es, la declaración no escribe nada (CSS Syntax: inválida entera).
- Se guardan 4 animaciones y 8 transiciones por elemento; los ítems de más se validan y se descartan.
- Los shorthands se expanden a sus longhands; cada palabra va al primer longhand que la acepta y el nombre es lo último (Animations 1 §4.10).
- Una duración o retardo se acota a ±2·10⁹ ms; un número de iteraciones por encima de 10⁷ es infinito.
- Funciones de tiempo: palabras clave, `cubic-bezier()`, `steps()` con sus seis saltos. `linear(…)` se acepta y se trata como la recta.
- `cmo_text` escribe el valor computado como Firefox (`getComputedStyle`).
- `@keyframes`: hasta 32 paradas por regla y 512 reglas; una misma posición se funde y gana la última; `!important` se ignora dentro.

### Qué se mueve

| Grupo | Se pinta interpolado | Dispara eventos |
| :-- | :-- | :-- |
| `opacity`, `transform`/`translate`/`scale`/`rotate`, `background-color`, `background-position` | sí | sí |
| `color`, tamaños, insets, márgenes, relleno, `visibility`, `box-shadow`, bordes, `filter` | no: salta al valor final | sí (`transitionend` llega a su hora) |

El fondo se interpola premultiplicado; `transform`, componente a componente.

## 3. Transporte

`pv_view.motion` cruza el códec como tres arreglos (conjuntos de longhands compartidos, fotogramas, elementos) sin punteros. **Lo que llega de un worker no se usa hasta que `cmo_table_ok` lo aprueba**: índices, enumerados, números finitos y dentro de rango, paradas ascendentes, nombres terminados en NUL. Si falla, se rechaza la vista entera.

Cada caja lleva `animated` (qué grupos puede mover: decide el contexto de apilamiento) y `motion_key` (el elemento, o su `::before`/`::after` con claves negativas).

## 4. Qué se ve (`motion`)

- **Dado** un elemento ya conocido, **cuando** su valor base cambia y hay una transición para ese grupo, **entonces** parte de lo que se veía; un elemento que aparece por primera vez solo muestra su valor.
- **Dado** un cambio de vuelta a mitad de camino, **entonces** la vuelta dura la parte recorrida (Transitions 1 §3.1).
- **Dado** que la página se deriva de nuevo, **entonces** una animación con el mismo nombre sigue donde estaba; pausada, conserva su posición; quitada y puesta otra vez, empieza de cero.
- Las animaciones van sobre las transiciones y, entre ellas, gana la última de la lista. Un extremo que falta en los fotogramas es el valor propio del elemento.
- La ventana pide cuadros solo mientras `mo_frame` diga que algo cambia con el tiempo.

## 5. Eventos de la página

`transitionrun/start/end/cancel` y `animationstart/iteration/end/cancel`, con `propertyName`/`animationName`, `elapsedTime` y `pseudoElement`. Solo se calculan si la página escucha alguno. Los dispara un temporizador del propio documento (`src/shims/motion.js`): no hay reloj nuevo ni de más resolución.

`offset*` y `getBoundingClientRect` ven el valor final, no el del cuadro.

## 6. Pruebas

`tests/test_css_motion.c`, `tests/test_motion.c`, los casos de `@keyframes` de `tests/test_css.c`, `examples/css-motion.html`. `make fuzz-mo`: ida y vuelta del texto computado; todo longhand que da un shorthand es válido; una tabla aprobada nunca da un cuadro no finito ni una opacidad fuera de sus fotogramas.

## 7. Fuera de alcance

Pintar interpolados `color`, tamaños, `filter`, `clip-path` y `box-shadow`; movimiento dentro de iframes; transición de un `color` heredado; `@property`; líneas de tiempo de scroll. `element.animate` es otra vía: `src/shims/waapi.js`.
