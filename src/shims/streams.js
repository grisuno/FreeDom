/* Queuing strategies and compression over the engine's streams (spec/js_web.md 8); __zlib is native. */
(function (g) {
  'use strict';
  const K = g.__kit, Z = g.__zlib, V = new WeakMap(); delete g.__zlib;
  const one = () => 1, bytes = c => c.byteLength;
  for (const [n, f] of [['CountQueuingStrategy', one], ['ByteLengthQueuingStrategy', bytes]]) {
    const C = { [n]: class { constructor(o) { if (!o || o.highWaterMark === undefined) throw new TypeError(n + " constructor: Missing required 'highWaterMark' member of QueuingStrategyInit."); V.set(this, +o.highWaterMark); } get highWaterMark() { return V.get(this); } get size() { return f; } } }[n];
    K.expose(C, n);
  }
  if (typeof Z !== 'function' || typeof g.TransformStream !== 'function') return;
  const view = c => { if (c instanceof ArrayBuffer) return new Uint8Array(c); if (ArrayBuffer.isView(c)) return new Uint8Array(c.buffer, c.byteOffset, c.byteLength); throw new TypeError('The chunk is not a BufferSource'); };
  for (const [n, inflate] of [['CompressionStream', false], ['DecompressionStream', true]]) {
    const C = { [n]: class {
      constructor(format) {
        const i = ['gzip', 'deflate', 'deflate-raw'].indexOf(String(format)); if (i < 0) throw new TypeError(n + " constructor: '" + format + "' (value of argument 1) is not a valid value for enumeration CompressionFormat.");
        const z = Z(i, inflate), step = (k, c, end) => { for (const o of z(c, end)) if (o.length) k.enqueue(o); };
        V.set(this, new g.TransformStream({ transform(c, k) { step(k, view(c), false); }, flush(k) { step(k, new Uint8Array(0), true); } }));
      }
      get readable() { return V.get(this).readable; } get writable() { return V.get(this).writable; }
    } }[n];
    K.expose(C, n);
  }
})(globalThis);
