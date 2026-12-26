/* Storage (HTML 12.2): named properties are the stored items, except where the interface has a member of that
 * name (spec/web_storage.md). __mkStorage() = a new area with what the host needs of it. */
(function (g) {
  'use strict';
  const K = g.__kit, areas = new WeakMap(), QUOTA = 5242880, R = Reflect, def = Object.defineProperty;
  const size = s => g.__dom.u8len(s);
  function P(s) { const a = areas.get(s); if (!a) throw new TypeError("'getItem' called on an object that does not implement interface Storage."); return a; }
  function need(n, got, name) { if (got < n) throw new TypeError(`Storage.${name}: At least ${n} argument${n > 1 ? 's' : ''} required, but only ${got} passed`); }
  function put(a, k, v) {
    const now = a.bytes - (a.m.has(k) ? size(k) + size(a.m.get(k)) : 0) + size(k) + size(v);
    if (now > QUOTA) throw K.err('QuotaExceededError', 'The quota has been exceeded.');
    a.m.set(k, v); a.bytes = now; a.dirty = true;
  }
  function drop(a, k) { if (a.m.has(k)) { a.bytes -= size(k) + size(a.m.get(k)); a.m.delete(k); a.dirty = true; } }
  class Storage {
    constructor(k) { K.guard(k); }
    get length() { return P(this).m.size; }
    key(index) { need(1, arguments.length, 'key'); const a = P(this); let i = index >>> 0; if (i >= a.m.size) return null; for (const k of a.m.keys()) if (i-- === 0) return k; return null; }
    getItem(key) { need(1, arguments.length, 'getItem'); const a = P(this); key = String(key); return a.m.has(key) ? a.m.get(key) : null; }
    setItem(key, value) { need(2, arguments.length, 'setItem'); put(P(this), String(key), String(value)); }
    removeItem(key) { need(1, arguments.length, 'removeItem'); drop(P(this), String(key)); }
    clear() { const a = P(this); if (a.m.size) { a.m.clear(); a.bytes = 0; a.dirty = true; } }
  }
  K.expose(Storage);
  def(Storage.prototype, 'length', { enumerable: true });
  function make() {
    const a = { m: new Map(), bytes: 0, dirty: false }, t = new Storage(K.KEY);
    const item = (o, k) => typeof k === 'string' && a.m.has(k) && !(k in o);
    const px = new Proxy(t, {
      get: (o, k, r) => item(o, k) ? a.m.get(k) : R.get(o, k, r),
      set(o, k, v, r) { if (typeof k !== 'string' || r !== px) return R.set(o, k, v, r === px ? o : r); put(a, k, String(v)); return true; },
      has: (o, k) => k in o || item(o, k),
      deleteProperty(o, k) { if (item(o, k)) { drop(a, k); return true; } return R.deleteProperty(o, k); },
      ownKeys: o => { const own = R.ownKeys(o); return [...a.m.keys()].filter(k => item(o, k)).concat(own); },
      getOwnPropertyDescriptor: (o, k) => item(o, k) ? { value: a.m.get(k), writable: true, enumerable: true, configurable: true } : R.getOwnPropertyDescriptor(o, k),
      defineProperty(o, k, d) { if (typeof k !== 'string') return R.defineProperty(o, k, d); if (!('value' in d)) return false; put(a, k, String(d.value)); return true; },
      preventExtensions: () => false
    });
    areas.set(t, a); areas.set(px, a);
    return {
      area: px,
      seed(k, v) { if (!a.m.has(k)) { a.m.set(k, v); a.bytes += size(k) + size(v); } },
      take() { if (!a.dirty) return null; a.dirty = false; const out = []; for (const [k, v] of a.m) out.push(k, v); return out; }
    };
  }
  def(g, '__mkStorage', { value: make, configurable: true });
  for (const n of ['localStorage', 'sessionStorage']) { const s = make().area; def(g, n, { get: () => s, enumerable: true, configurable: true }); }
})(globalThis);
