/* Helpers the other shims of this directory share; __kit is a host name, hidden from the page. */
(function (g) {
  'use strict';
  const def = Object.defineProperty, gopd = Object.getOwnPropertyDescriptor;
  const KEY = Symbol('host');
  const slots = new WeakMap();
  function mix(target, members) {
    if (!target) return;
    for (const k of Reflect.ownKeys(members)) {
      const d = gopd(members, k);
      d.enumerable = typeof k === 'string';
      d.configurable = true;
      if ('value' in d) d.writable = true;
      try { def(target, k, d); } catch (e) { /* a sealed host object keeps its own */ }
    }
  }
  const kit = {
    KEY,
    guard(k) { if (k !== KEY) throw new TypeError('Illegal constructor.'); },
    err(name, message) { return new g.DOMException(message, name); },
    /* The WebIDL shape of an interface: enumerable members, a tag, a non-enumerable global. */
    expose(C, name) {
      name = name || C.name;
      for (const o of [C.prototype, C]) {
        for (const k of Object.getOwnPropertyNames(o)) {
          if (k === 'constructor' || k === 'prototype' || k === 'length' || k === 'name') continue;
          const d = gopd(o, k);
          if (d.configurable) { d.enumerable = true; def(o, k, d); }
        }
      }
      def(C.prototype, Symbol.toStringTag, { value: name, configurable: true });
      def(g, name, { value: C, writable: true, configurable: true, enumerable: false });
      return C;
    },
    mix,
    /* Members only where nothing defines them yet. */
    fill(target, members) {
      if (!target) return;
      for (const k of Reflect.ownKeys(members)) if (k in target) delete members[k];
      mix(target, members);
    },
    constants(C, table) {
      for (const k of Object.keys(table)) for (const o of [C, C.prototype]) def(o, k, { value: table[k], enumerable: true });
    },
    /* on<type> attributes of an EventTarget subclass: one listener slot per object and type. */
    handlers(P, types) {
      for (const t of types.split(' ')) {
        const key = 'on' + t;
        mix(P, {
          get [key]() { const m = slots.get(this); return (m && m[t] && m[t].f) || null; },
          set [key](f) {
            if (typeof f !== 'function') f = null;
            let m = slots.get(this);
            if (!m) slots.set(this, m = Object.create(null));
            if (m[t]) { m[t].f = f; return; }
            if (f === null) return;
            const r = m[t] = { f };
            this.addEventListener(t, function (e) { if (r.f && r.f.call(this, e) === false) e.preventDefault(); });
          }
        });
      }
    },
    proto(name) { const C = g[name]; return typeof C === 'function' ? C.prototype : null; },
    later(f) { Promise.resolve().then(f); },
    lc(s) { return String(s).toLowerCase(); }
  };
  def(g, '__kit', { value: kit, configurable: true });
})(globalThis);
