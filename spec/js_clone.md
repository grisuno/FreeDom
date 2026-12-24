# js_clone — clonación estructurada (`src/shims/clone.js`)

Un solo algoritmo para `structuredClone`, workers, puertos y ventanas (HTML §2.7), sin recursión.

- **Dado** un valor con ciclos, `Map`/`Set`, vistas, errores, `Blob`/`File` o geometría, **cuando** se clona, **entonces** la copia conserva identidad interna y pertenece al global de destino.
- **Dado** una función, símbolo, `Proxy` o interfaz de plataforma no serializable, **entonces** `DataCloneError`.
- **Dado** una lista de transferencia, los `ArrayBuffer` se desconectan y los puertos se mueven **solo si la copia salió bien**.
- Entre procesos (`__packMsg`/`__unpackMsg`): JSON cuando basta; si no, una tabla de nodos. El receptor la trata como dato: tipo desconocido ⇒ mensaje descartado.
