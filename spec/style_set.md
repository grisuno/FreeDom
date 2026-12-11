# style_set — qué hojas `<style>` llegan a la cascada (`sts_`)

## 1. Propósito

Una página con componentes (Lit, Stencil) estampa la MISMA hoja en cada shadow root. Con el id
de ámbito canónico (`spec/js_dom.md` 7k.1) esas copias son byte a byte idénticas, y antes la
cascada las parseaba todas: reddit = 200 copias de 316 KB = 17 MB de CSS por derivación; el
worker crecía hasta 20 GB y el kernel lo mataba. `sts_keep_mask` decide, sin I/O, qué textos
entran.

## 2. Contrato

`size_t sts_keep_mask(const char *const *txt, const size_t *len, size_t n, unsigned char *keep)`

- `keep[i] = 1` si el texto `i` entra a la cascada, `0` si se descarta. Devuelve cuántos entran.
- Se descarta un texto si y solo si existe un texto POSTERIOR byte a byte idéntico y el texto no
  contiene `@layer` (ASCII, sin distinguir mayúsculas).
- `txt[i] == NULL` o `len[i] == 0` ⇒ `keep[i] = 1` (no hay nada que comparar).
- `n == 0`, `txt`/`len`/`keep` `NULL` ⇒ devuelve 0 y no escribe. OOM de la tabla ⇒ todos se
  conservan (falla hacia el resultado de siempre, nunca hacia perder CSS).

## 3. Por qué es exacto

Cada declaración de la copia anterior tiene una gemela en la posterior con igual origen,
importancia, capa y especificidad, y orden de aparición MAYOR: gana siempre que la anterior
ganaría. `@font-face`/`@keyframes`/`@property` duplicados: gana el último, idéntico. La única
construcción cuyo efecto depende de la PRIMERA aparición es `@layer` (el rango de una capa es el
de su primera declaración), así que un texto con `@layer` nunca se descarta.

## 4. Dado-Cuando-Entonces

- **Dado** `A, B, A`, **entonces** `keep = {0,1,1}`.
- **Dado** `A, A` con `A` conteniendo `@layer`, **entonces** `keep = {1,1}`.
- **Dado** textos que solo difieren en un byte, **entonces** se conservan los dos.
- **Dado** 10 000 copias, **entonces** el coste es lineal (tabla hash, no comparación cuadrática).

## 5. Seguridad

Pura, sin estado global, reentrante. Toda la entrada es contenido remoto: fuzzeada (`fuzz-sts`)
con oráculo cuadrático ingenuo.

## 6. Fuera de alcance

Deduplicar hojas que difieren solo en el id de ámbito (eso lo resuelve el id canónico) o reglas
sueltas repetidas dentro de una hoja.
