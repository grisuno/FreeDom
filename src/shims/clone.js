/* Structured clone (HTML 2.7, spec/js_clone.md): one algorithm for structuredClone, workers, ports and
 * windows. No recursion (a long list is only a long list), and nothing is transferred if the copy fails. */
(function (g) {
  'use strict';
  const K = g.__kit, O = Object, gpo = O.getPrototypeOf, gopd = O.getOwnPropertyDescriptor, isArr = Array.isArray, AB = ArrayBuffer;
  const call = Function.prototype.call.bind(Function.prototype.call), OTS = O.prototype.toString, FTS = Function.prototype.toString;
  const isProxy = g.__isProxy || (() => false), bufLen = gopd(AB.prototype, 'byteLength').get;
  const fail = () => { throw K.err('DataCloneError', 'The object could not be cloned.'); };
  const native = f => typeof f === 'function' && !isProxy(f) && call(FTS, f).includes('[native code]');
  const known = new WeakMap(), ERR = ['Error', 'EvalError', 'RangeError', 'ReferenceError', 'SyntaxError', 'TypeError', 'URIError'];
  /* Whether objects of this prototype are plain ones: a class of the page is, an interface of the platform is not. */
  function plain(p) {
    if (p === null) return true; if (known.has(p)) return known.get(p);
    let r = true;
    for (let q = p, n = 0; q !== null && n < 64; n++) {
      if (isProxy(q)) break; const d = gopd(q, 'constructor'), c = d && d.value;
      if (native(c)) { r = c.name === 'Object'; if (r || c.name !== '') break; }
      q = gpo(q);
    }
    known.set(p, r); return r;
  }
  const G2 = ['DOMRect', 'DOMRectReadOnly', 'DOMPoint', 'DOMPointReadOnly', 'DOMMatrix', 'DOMMatrixReadOnly', 'DOMQuad'];
  /* A platform object that serializes: its copy, or undefined. */
  function platform(v) {
    if (g.Blob && v instanceof g.Blob) return g.__blobClone(v);
    if (g.FileList && v instanceof g.FileList) return g.__fileList(Array.from(v, f => g.__blobClone(f)));
    if (g.ImageData && v instanceof g.ImageData) return new g.ImageData(new Uint8ClampedArray(v.data), v.width, v.height);
    if (g.DOMException && v instanceof g.DOMException) return new g.DOMException(v.message, v.name);
    for (const n of ['CryptoKey', 'ImageBitmap']) if (typeof g[n] === 'function' && v instanceof g[n]) return v;
    for (const n of G2) if (typeof g[n] === 'function' && gpo(v) === g[n].prototype) {
      if (n === 'DOMQuad') return new g.DOMQuad(v.p1, v.p2, v.p3, v.p4);
      if (n.startsWith('DOMMatrix')) return g[n].fromMatrix(v);
      return n.startsWith('DOMRect') ? new g[n](v.x, v.y, v.width, v.height) : new g[n](v.x, v.y, v.z, v.w);
    }
    return undefined;
  }
  /* The kind of a value, with the brand of the builtin behind its tag checked. */
  const BRAND = { Date: v => Date.prototype.getTime.call(v), RegExp: v => gopd(RegExp.prototype, 'source').get.call(v), Map: v => gopd(Map.prototype, 'size').get.call(v), Set: v => gopd(Set.prototype, 'size').get.call(v),
    ArrayBuffer: v => bufLen.call(v), Boolean: v => Boolean.prototype.valueOf.call(v), Number: v => Number.prototype.valueOf.call(v), String: v => String.prototype.valueOf.call(v), BigInt: v => BigInt.prototype.valueOf.call(v) };
  function kind(v) {
    if (isArr(v)) return 'Array'; if (AB.isView(v)) return 'View';
    const p = gpo(v); if (p === O.prototype || p === null) return call(OTS, v) === '[object Error]' ? 'Error' : 'Object';
    const t = call(OTS, v).slice(8, -1); if (BRAND[t]) try { BRAND[t](v); return t; } catch (e) { /* only its tag */ }
    return t === 'Error' ? 'Error' : 'Other';
  }
  const viewName = v => gopd(gpo(Uint8Array.prototype), Symbol.toStringTag).get.call(v) || 'DataView';

  /* The ports and buffers of a transfer list. */
  function transfers(list, self) {
    const ports = [], bufs = [], seen = new Set();
    if (list === undefined || list === null) return { ports, bufs };
    if (typeof list[Symbol.iterator] !== 'function') throw new TypeError('The transfer list is not iterable.');
    for (const t of list) {
      if (typeof t !== 'object' || t === null || seen.has(t)) fail(); seen.add(t);
      if (g.MessagePort && t instanceof g.MessagePort) ports.push(t);
      else if (call(OTS, t) === '[object ArrayBuffer]') { if (t.detached) fail(); bufs.push(t); }
      else if (!['ImageBitmap', 'OffscreenCanvas', 'ReadableStream', 'WritableStream', 'TransformStream'].some(n => typeof g[n] === 'function' && t instanceof g[n])) fail();
      else ports.moved = (ports.moved || []).concat(t);
    }
    return { ports, bufs, moved: ports.moved || [] };
  }
  /* -> {value, ports}: a copy of v whose objects belong to the global `to`. */
  function clone(v, to, list, self) {
    const x = transfers(list, self), seen = new Map(), work = [], late = [];
    for (const b of x.bufs) seen.set(b, b.slice(0));
    for (const m of x.moved || []) seen.set(m, m);
    for (const p of x.ports) seen.set(p, late[late.length] = { port: p });
    const holes = [];                                          /* where a moved port goes, once the copy is known to work */
    const put = (o, k, c) => { if (typeof c === 'object' && c !== null && late.includes(c)) holes.push([o, k, c]); else o[k] = c; };
    function copy(s) {
      if (typeof s !== 'object' || s === null) { if (typeof s === 'function' || typeof s === 'symbol') fail(); return s; }
      if (seen.has(s)) return seen.get(s);
      if (isProxy(s)) fail();
      let r; const t = kind(s);
      switch (t) {
        case 'Array': r = new to.Array(s.length); work.push([s, r]); break;
        case 'Object': if (!plain(gpo(s))) fail(); r = new to.Object(); work.push([s, r]); break;
        case 'Date': r = new to.Date(s.getTime()); break;
        case 'RegExp': r = new to.RegExp(s.source, s.flags); break;
        case 'Map': r = new to.Map(); work.push([s, r, 1]); break;
        case 'Set': r = new to.Set(); work.push([s, r, 2]); break;
        case 'Boolean': case 'Number': case 'String': case 'BigInt': r = to.Object(s.valueOf()); break;
        case 'ArrayBuffer': if (s.detached) fail(); r = s.slice(0); break;
        case 'View': { const n = viewName(s), b = copy(s.buffer), C = n === 'DataView' ? DataView : g[n]; r = new C(b, s.byteOffset, n === 'DataView' ? s.byteLength : s.length); break; }
        case 'Error': {
          const n = String(s.name), m = gopd(s, 'message'), C = to[ERR.includes(n) ? n : 'Error']; r = m && 'value' in m ? new C(String(m.value)) : new C();
          const st = typeof s.stack === 'string' ? s.stack : ''; O.defineProperty(r, 'stack', { value: st, writable: true, configurable: true }); if ('cause' in s) work.push([s, r, 3]); break; }
        default: r = platform(s); if (r === undefined) { if (!plain(gpo(s))) fail(); r = new to.Object(); work.push([s, r]); }
      }
      seen.set(s, r); return r;
    }
    const root = [undefined]; put(root, 0, copy(v));
    while (work.length) {
      const [s, r, how] = work.pop();
      if (how === 1) { for (const [k, c] of Array.from(Map.prototype.entries.call(s))) r.set(copy(k), copy(c)); }
      else if (how === 2) { for (const c of Array.from(Set.prototype.values.call(s))) r.add(copy(c)); }
      else if (how === 3) O.defineProperty(r, 'cause', { value: copy(s.cause), writable: true, configurable: true });
      else for (const k of O.keys(s)) { const c = copy(s[k]); if (k === '__proto__') O.defineProperty(r, k, { value: c, writable: true, enumerable: true, configurable: true }); else put(r, k, c); }
    }
    const ports = x.ports.length || (list && g.__portsMove) ? g.__portsMove(x.ports, self) : [];
    for (const [o, k, c] of holes) o[k] = ports[late.indexOf(c)];
    for (const b of x.bufs) b.transfer(0);
    return { value: root[0], ports };
  }
  g.__cloneTo = clone;
  const own = o => (o === undefined || o === null ? undefined : o.transfer);
  g.structuredClone = { structuredClone(value, options) {
    if (!arguments.length) throw new TypeError('Window.structuredClone: At least 1 argument required, but only 0 passed');
    return clone(value, g, own(options)).value;
  } }.structuredClone;

  /* ---- text form, for another process: JSON where JSON says it all, a table of nodes where it does not ---- */
  const MARK = '__fzc';
  function json(v) {
    const seen = new Set(), work = [v]; let n = 0;
    while (work.length) {
      const s = work.pop(), t = typeof s; if (++n > 200000) return false;
      if (s === null || t === 'string' || t === 'boolean') continue;
      if (t === 'number') { if (!isFinite(s) || O.is(s, -0)) return false; continue; }
      if (t !== 'object' || seen.has(s) || isProxy(s)) return false; seen.add(s);
      const p = gpo(s); if (isArr(s)) { const k = O.keys(s); if (k.length !== s.length || typeof s.toJSON === 'function') return false; for (let i = 0; i < s.length; i++) work.push(s[i]); continue; }
      if ((p !== O.prototype && p !== null) || kind(s) !== 'Object' || typeof s.toJSON === 'function' || O.hasOwn(s, MARK)) return false;
      for (const k of O.keys(s)) work.push(s[k]);
    }
    return true;
  }
  const b64 = u => { let s = ''; for (let i = 0; i < u.length; i += 8192) s += String.fromCharCode.apply(null, u.subarray(i, i + 8192)); return g.btoa(s); };
  const bytes = s => Uint8Array.from(g.atob(s), c => c.charCodeAt(0));
  g.__packMsg = (v, ports) => {
    if (json(v)) return JSON.stringify(v);
    const all = Array.from(ports || []).filter(p => g.MessagePort && p instanceof g.MessagePort); let hold = null;
    if (all.length) hold = new Map(all.map((p, i) => [p, i]));
    const nodes = [], seen = new Map(), work = [];
    const ref = s => {
      const t = typeof s;
      if (s === null || t === 'string' || t === 'boolean') return s; if (t === 'number') return isFinite(s) && !O.is(s, -0) ? s : ['n', O.is(s, -0) ? '-0' : String(s)];
      if (t === 'undefined') return ['u']; if (t === 'bigint') return ['b', String(s)]; if (t !== 'object') fail();
      if (hold && hold.has(s)) return ['p', hold.get(s)]; if (seen.has(s)) return ['r', seen.get(s)]; if (isProxy(s)) fail();
      const i = nodes.length; seen.set(s, i); nodes.push(null); work.push([s, i]); return ['r', i];
    };
    const root = ref(v);
    while (work.length) {
      const [s, i] = work.pop(), t = kind(s); let n;
      if (t === 'Array') n = ['a', s.length, O.keys(s).map(k => [k, ref(s[k])])];
      else if (t === 'Date') n = ['d', s.getTime()]; else if (t === 'RegExp') n = ['x', s.source, s.flags];
      else if (t === 'Map') n = ['m', Array.from(s, e => [ref(e[0]), ref(e[1])])]; else if (t === 'Set') n = ['s', Array.from(s, ref)];
      else if (t === 'ArrayBuffer') n = ['f', b64(new Uint8Array(s))]; else if (t === 'View') n = ['v', viewName(s), ref(s.buffer), s.byteOffset, viewName(s) === 'DataView' ? s.byteLength : s.length];
      else if (t === 'Boolean' || t === 'Number' || t === 'String' || t === 'BigInt') n = ['w', ref(s.valueOf())];
      else if (t === 'Error') n = ['e', String(s.name), String(s.message)];
      else if (g.Blob && s instanceof g.Blob) n = ['l', s.type, s.name === undefined ? null : s.name, b64(s.__b)];
      else if (g.DOMException && s instanceof g.DOMException) n = ['q', s.name, s.message];
      else { if (!plain(gpo(s))) fail(); n = ['o', O.keys(s).map(k => [k, ref(s[k])])]; }
      nodes[i] = n;
    }
    return JSON.stringify({ [MARK]: nodes, v: root });
  };
  g.__unpackMsg = (text, ports) => {
    const m = JSON.parse(text); if (m === null || typeof m !== 'object' || !isArr(m[MARK])) return m;
    const nodes = m[MARK], made = [], bad = () => { throw new SyntaxError('bad message'); };
    const set = (o, k, c) => O.defineProperty(o, k, { value: c, writable: true, enumerable: true, configurable: true });
    const val = r => { if (!isArr(r)) return r; switch (r[0]) { case 'u': return undefined; case 'n': return r[1] === '-0' ? -0 : Number(r[1]); case 'b': return BigInt(r[1]); case 'p': return (ports || [])[r[1]] || null; case 'r': return build(r[1]); default: return bad(); } };
    const fills = [];
    function build(i) {
      if (i in made) return made[i]; const n = nodes[i]; if (!isArr(n)) bad(); let r;
      switch (n[0]) {
        case 'a': if (!(n[1] >= 0 && n[1] <= 4294967295)) bad(); r = new Array(n[1]); fills.push([r, n[2]]); break; case 'o': r = {}; fills.push([r, n[1]]); break;
        case 'd': r = new Date(n[1]); break; case 'x': r = new RegExp(n[1], n[2]); break;
        case 'm': r = new Map(); fills.push([r, n[1], 1]); break; case 's': r = new Set(); fills.push([r, n[1], 2]); break;
        case 'f': r = bytes(n[1]).buffer; break; case 'v': { const C = n[1] === 'DataView' ? DataView : /^(Big)?(Uint|Int|Float)\d+(Clamped)?Array$/.test(n[1]) ? g[n[1]] : null; if (!C) bad(); r = new C(val(n[2]), n[3], n[4]); break; }
        case 'w': r = O(val(n[1])); break; case 'e': r = new (g[ERR.includes(n[1]) ? n[1] : 'Error'])(n[2]); break; case 'q': r = new g.DOMException(n[2], n[1]); break;
        case 'l': r = n[2] === null ? new g.Blob([bytes(n[3])], { type: n[1] }) : new g.File([bytes(n[3])], n[2], { type: n[1] }); break;
        default: bad();
      }
      return (made[i] = r);
    }
    const root = val(m.v);
    while (fills.length) { const [r, e, how] = fills.pop(); for (const c of e) { if (how === 1) r.set(val(c[0]), val(c[1])); else if (how === 2) r.add(val(c)); else set(r, c[0], val(c[1])); } }
    return root;
  };
})(globalThis);
