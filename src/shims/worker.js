/* Dedicated workers (HTML 10, spec/js_worker.md). Each one is a realm of this runtime: its own global and
 * intrinsics, no window and no document, reached only through copies. Delivery is always a task. */
(function (g) {
  'use strict';
  const K = g.__kit, NEW = g.__realmNew, EVAL = g.__realmEval, MOD = g.__realmModule, ADOPT = g.__realmAdopt, clone = g.__cloneTo;
  for (const k of ['__realmNew', '__realmEval', '__realmModule', '__realmAdopt']) delete g[k];
  if (typeof NEW !== 'function' || typeof clone !== 'function') return;
  /* The window's TextEncoder, crypto and fetch serve the worker: the bytes and promises they return are its own types. */
  const AB = new ArrayBuffer(8), SHARED = [AB, new DataView(AB), Promise.resolve()].concat(['Int8', 'Uint8', 'Uint8Clamped', 'Int16', 'Uint16', 'Int32', 'Uint32', 'BigInt64', 'BigUint64', 'Float16', 'Float32', 'Float64'].filter(n => g[n + 'Array']).map(n => new g[n + 'Array'](AB)));
  const VALUES = 'atob btoa caches crypto fetch indexedDB performance structuredClone createImageBitmap Intl WebAssembly reportError isSecureContext origin console scheduler'.split(' ');
  const IFACES = ('AbortController AbortSignal Blob BroadcastChannel ByteLengthQueuingStrategy Cache CacheStorage CanvasGradient CanvasPattern CloseEvent CompressionStream CountQueuingStrategy Crypto CryptoKey CustomEvent DOMException DOMMatrix DOMMatrixReadOnly DOMPoint DOMPointReadOnly DOMQuad DOMRect DOMRectReadOnly DOMStringList ' +
    'DecompressionStream ErrorEvent Event EventSource EventTarget File FileList FileReader FileReaderSync FormData Headers IDBCursor IDBCursorWithValue IDBDatabase IDBFactory IDBIndex IDBKeyRange IDBObjectStore IDBOpenDBRequest IDBRequest IDBTransaction IDBVersionChangeEvent ImageBitmap ImageBitmapRenderingContext ImageData Lock LockManager ' +
    'MediaCapabilities MessageChannel MessageEvent MessagePort NetworkInformation Notification OffscreenCanvas OffscreenCanvasRenderingContext2D Path2D Performance PerformanceEntry PerformanceMark PerformanceMeasure PerformanceObserver PerformanceObserverEntryList PerformanceResourceTiming PerformanceServerTiming PermissionStatus Permissions ' +
    'ProgressEvent PromiseRejectionEvent ReadableByteStreamController ReadableStream ReadableStreamBYOBReader ReadableStreamBYOBRequest ReadableStreamDefaultController ReadableStreamDefaultReader Request Response Scheduler StorageManager SubtleCrypto TaskController TaskPriorityChangeEvent TaskSignal TextDecoder TextDecoderStream TextEncoder TextEncoderStream ' +
    'TextMetrics TransformStream TransformStreamDefaultController URL URLPattern URLSearchParams WebGL2RenderingContext WebGLActiveInfo WebGLBuffer WebGLContextEvent WebGLFramebuffer WebGLProgram WebGLRenderbuffer WebGLRenderingContext WebGLShader WebGLShaderPrecisionFormat WebGLTexture WebGLUniformLocation WebSocket WritableStream WritableStreamDefaultController WritableStreamDefaultWriter ' +
    'XMLHttpRequest XMLHttpRequestEventTarget XMLHttpRequestUpload').split(' ');
  const SCOPE = `(function (G) {
    'use strict';
    const illegal = n => ({ [n]: function () { throw new TypeError('Illegal constructor.'); } })[n];
    const def = (o, k, v, e) => Object.defineProperty(o, k, { value: v, writable: true, configurable: true, enumerable: !!e });
    let up = Object.prototype;
    for (const n of ['EventTarget', 'WorkerGlobalScope', 'DedicatedWorkerGlobalScope']) { const C = illegal(n); Object.setPrototypeOf(C.prototype, up); def(C.prototype, Symbol.toStringTag, n); if (n !== 'EventTarget') def(G, n, C); up = C.prototype; }
    Object.setPrototypeOf(G, up);
    const mk = (n, o) => { const C = illegal(n); def(C.prototype, Symbol.toStringTag, n); def(G, n, C); for (const k of Object.keys(o)) Object.defineProperty(C.prototype, k, { get: typeof o[k] === 'function' ? undefined : function () { return o[k]; }, enumerable: true, configurable: true }); return Object.create(C.prototype); };
    G.__mk = mk; def(G, 'queueMicrotask', { queueMicrotask(f) { Promise.resolve().then(f); } }.queueMicrotask, 1);
  })(this)`;

  function text(u8) { return new g.TextDecoder().decode(u8); }
  function data(u) {
    const i = u.indexOf(','); if (i < 0) throw new TypeError('bad data: URL'); const meta = u.slice(5, i), body = u.slice(i + 1);
    const raw = body.replace(/%([0-9a-f]{2})/gi, (m, h) => String.fromCharCode(parseInt(h, 16)));
    if (/;base64$/i.test(meta)) return text(Uint8Array.from(g.atob(raw.replace(/[ \t\n\f\r]/g, '')), c => c.charCodeAt(0)));
    const out = []; for (let k = 0; k < raw.length; k++) { const c = raw.charCodeAt(k); if (c < 256) out.push(c); else out.push(...new g.TextEncoder().encode(raw.charAt(k))); } return text(new Uint8Array(out));
  }
  function load(url, base, dest) {
    if (g.__cspWorker && /^(?:data|blob):/i.test(url) && !g.__cspWorker(url)) throw K.err('SecurityError', 'The operation is insecure.');
    if (/^data:/i.test(url)) return data(url);
    if (/^blob:/i.test(url)) { const b = g.__objectUrl && g.__objectUrl(url); if (!b || !b.__b) throw K.err('NetworkError', 'A network error occurred.'); return text(b.__b); }
    const abs = new g.URL(url, base).href;
    /* moz-extension: only an extension's own page has such a base; the parent serves its own package alone */
    if (!(/^https:/i.test(abs) || (/^moz-extension:/i.test(abs) && /^moz-extension:/i.test(base))) || typeof g.__netGet !== 'function') throw K.err('SecurityError', 'The worker script cannot be loaded: ' + abs);
    const r = g.__netGet(dest || 'worker', abs), st = r ? r.status | 0 : 0;
    if (st < 200 || st >= 300) throw K.err('NetworkError', 'The worker script failed to load: ' + st + ' ' + abs); return String(r.body || '');
  }
  const priv = new WeakMap(), list = t => (t && typeof t === 'object' && typeof t[Symbol.iterator] !== 'function' ? t.transfer : t);

  /* The Worker of one global: H = {to, base, live(), kids}. */
  function workerOf(H) {
    class Worker extends g.EventTarget {
      constructor(scriptURL, options) {
        if (!arguments.length) throw new TypeError('Worker constructor: At least 1 argument required, but only 0 passed');
        super(); start(this, String(scriptURL), options || {}, H);
      }
      postMessage(message, transfer) { const s = priv.get(this); if (s.dead) return; s.toWorker(clone(message, s.G || H.to, list(transfer))); }
      terminate() { priv.get(this).end(); }
    }
    K.handlers(Worker.prototype, 'message messageerror error'); return Worker;
  }
  function start(w, url, o, H) {
    const s = { dead: false, closed: false, ready: false, box: [], G: null, kids: new Set(), end() { s.dead = true; s.box.length = 0; for (const k of s.kids) k.end(); H.kids.delete(s); } };
    priv.set(w, s);
    const type = o.type === undefined ? 'classic' : String(o.type); if (type !== 'classic' && type !== 'module') throw new TypeError(`Worker constructor: '${type}' (value of 'type' member of WorkerOptions) is not a valid value for enumeration WorkerType.`);
    let abs; try { abs = new g.URL(url, H.base).href; } catch (e) { throw K.err('SyntaxError', `Worker constructor: ${url} is not a valid URL.`); }
    const alive = () => !s.dead && !s.closed && H.live();
    const task = f => g.__later(() => { if (!s.dead && H.live()) f(); }, 0);
    function toOwner(message, at, err) {
      const e = new g.ErrorEvent('error', { message, filename: at[0], lineno: at[1], colno: at[2], error: null, cancelable: true }); g.__evSet(e, { trusted: true });
      if (w.dispatchEvent(e) && g.__conError) g.__conError('Uncaught (in worker) ', err);
    }
    if (/^blob:/i.test(abs)) try { s.source = load(abs, H.base); } catch (e) { s.source = e; }       /* the address may be revoked before it runs */
    const G = NEW(); if (G === null) { task(() => { const e = new Error('too many workers'); toOwner(e.message, ['', 0, 0], e); }); return; }
    s.G = G; H.kids.add(s);

    /* ---- the worker's scope ---- */
    const def = (k, v, e) => Object.defineProperty(G, k, { value: v, writable: true, configurable: true, enumerable: e !== false });
    for (const v of SHARED) { ADOPT(G, v); def(v.constructor.name, v.constructor, false); }
    EVAL(G, SCOPE, '<worker-scope>'); const mk = G.__mk; delete G.__mk;
    const L = Object.create(null), at = t => L[t] || (L[t] = []);
    for (const t of ['message', 'messageerror', 'error', 'unhandledrejection', 'rejectionhandled', 'languagechange', 'online', 'offline']) Object.defineProperty(G, 'on' + t, { configurable: true, enumerable: true,
      get() { const r = at(t).find(x => x.on); return r ? r.f : null; }, set(f) { const a = at(t), i = a.findIndex(x => x.on); if (typeof f !== 'function') { if (i >= 0) a.splice(i, 1); } else if (i >= 0) a[i].f = f; else a.push({ f, on: true }); } });
    def('addEventListener', (t, f, x) => { if (f === null || f === undefined) return; const a = at(String(t)); if (!a.some(r => r.f === f && !r.on) && a.length < 4096) a.push({ f, once: !!(x && x.once) }); });
    def('removeEventListener', (t, f) => { const a = at(String(t)), i = a.findIndex(r => r.f === f && !r.on); if (i >= 0) a.splice(i, 1); });
    def('dispatchEvent', e => { emit(e.type, e); return !e.defaultPrevented; });
    function emit(t, e) {
      g.__evSet(e, { target: G, currentTarget: G });
      for (const r of at(t).slice()) {
        if (r.once) { const a = at(t), i = a.indexOf(r); if (i >= 0) a.splice(i, 1); }
        try { if (r.on && t === 'error') { if (r.f.call(G, e.message, e.filename, e.lineno, e.colno, e.error) === true) e.preventDefault(); } else if (typeof r.f === 'function') { if (r.f.call(G, e) === false && r.on) e.preventDefault(); } else r.f.handleEvent(e); }
        catch (x) { if (t === 'error') { if (g.__conError) g.__conError('Uncaught (in worker) ', x); } else failed(x); }
      }
    }
    function failed(x) {
      const [m, file, line, col] = g.__conWhere ? g.__conWhere(x) : [String(x), '', 0, 0], e = new g.ErrorEvent('error', { message: m, filename: file || abs, lineno: line, colno: col, error: x, cancelable: true });
      emit('error', e); if (!e.defaultPrevented) toOwner(m, [file || abs, line, col], x);
    }
    const run = f => { try { f(); } catch (x) { failed(x); } };
    s.toWorker = c => task(() => { if (s.closed) return; if (!s.ready) { s.box.push(c); return; } emit('message', g.__msgEvent(c.value, '', null, c.ports)); });
    def('self', G); def('name', o.name === undefined ? '' : String(o.name));
    def('postMessage', { postMessage(message, transfer) { if (!alive()) return; const c = clone(message, H.to, list(transfer)); task(() => w.dispatchEvent(g.__msgEvent(c.value, '', null, c.ports))); } }.postMessage);
    def('close', { close() { s.closed = true; } }.close);
    def('importScripts', { importScripts(...urls) { if (type === 'module') throw new G.TypeError('importScripts is not available in a module worker.'); for (const u of urls.map(x => (/^(data|blob):/i.test(x) ? String(x) : new g.URL(String(x), /^(data|blob):/i.test(abs) ? H.base : abs).href))) EVAL(G, load(u, H.base), u); } }.importScripts);
    const timed = (f, a) => () => { if (alive()) run(() => (typeof f === 'function' ? f.apply(G, a) : EVAL(G, String(f), abs))); };
    def('setTimeout', { setTimeout(f, ms, ...a) { return g.__later(timed(f, a), ms); } }.setTimeout); def('setInterval', { setInterval(f, ms, ...a) { return g.setInterval(timed(f, a), ms); } }.setInterval);
    def('clearTimeout', g.clearTimeout); def('clearInterval', g.clearInterval);
    def('requestAnimationFrame', { requestAnimationFrame(f) { return g.requestAnimationFrame(t => { if (alive()) run(() => f.call(G, t)); }); } }.requestAnimationFrame); def('cancelAnimationFrame', g.cancelAnimationFrame);
    for (const n of VALUES) if (g[n] !== undefined) def(n, g[n]);
    for (const n of IFACES) if (typeof g[n] === 'function') def(n, g[n], false);
    def('crossOriginIsolated', false); def('Worker', workerOf({ to: G, base: /^(data|blob):/i.test(abs) ? H.base : abs, live: alive, kids: s.kids }), false);
    const u = new g.URL(abs), n = g.navigator || {}, place = {}; for (const k of ['href', 'origin', 'protocol', 'host', 'hostname', 'port', 'pathname', 'search', 'hash']) place[k] = u[k];
    const loc = mk('WorkerLocation', place); Object.defineProperty(Object.getPrototypeOf(loc), 'toString', { value: { toString() { return place.href; } }.toString, writable: true, enumerable: true, configurable: true }); def('location', loc);
    const nav = {}; for (const k of ['userAgent', 'appVersion', 'platform', 'appName', 'appCodeName', 'product', 'language', 'languages', 'hardwareConcurrency', 'storage', 'locks', 'permissions', 'mediaCapabilities']) if (n[k] !== undefined) nav[k] = n[k]; nav.onLine = true; def('navigator', mk('WorkerNavigator', nav));

    task(() => {
      let src; try { src = s.source === undefined ? load(abs, H.base) : s.source; if (typeof src !== 'string') throw src; } catch (e) { s.closed = true; toOwner('', [abs, 0, 0], e); return; }
      delete s.source;
      const open = () => { s.ready = true; for (const c of s.box.splice(0)) s.toWorker(c); };
      if (type === 'classic') { run(() => EVAL(G, src, abs)); open(); return; }
      let p; try { p = MOD(G, src, abs); } catch (x) { failed(x); open(); return; }
      Promise.resolve(p).then(open, x => { if (alive()) { failed(x); open(); } });
    });
  }
  const W = workerOf({ to: g, base: (g.location && g.location.href) || 'about:blank', live: () => true, kids: new Set() });
  K.expose(W, 'Worker');
})(globalThis);
