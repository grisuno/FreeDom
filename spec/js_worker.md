# js_worker — workers dedicados (`src/shims/worker.js`)

Solo allow∩js. Cada worker es un realm del mismo runtime: sin `window` ni `document`, sin capacidad que la página no tenga.

- Clásicos y `type: 'module'` (`https:`, `data:`, `blob:`), anidados, `importScripts`; tope `JS_REALM_MAX`.
- **Dado** un `blob:` revocado justo tras `new Worker`, **entonces** arranca igual: sus bytes se leen en el constructor.
- Los mensajes esperan a que el script termine de evaluarse; un error va a `self.onerror`, luego a `worker.onerror`, luego a la consola.
- Los datos se copian con `spec/js_clone.md`; los puertos se transfieren.
