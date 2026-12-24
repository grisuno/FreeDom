/* User Timing, the performance timeline and PerformanceObserver (spec/js_web.md 4). Entries are what
 * the page itself marked, its own navigation and its own first paint, on the page's clock. */
(function (g) {
  'use strict';
  const K = g.__kit, d = g.document, MAX = 10000, V = new WeakMap(), log = [], obs = new Set();
  const perf = () => g.performance;
  const now = () => { const p = perf(); return p && typeof p.now === 'function' ? p.now() : 0; };
  class PerformanceEntry {
    constructor(k, v) { K.guard(k); V.set(this, v); }
    get name() { return V.get(this).name; } get entryType() { return V.get(this).entryType; }
    get startTime() { return V.get(this).startTime; } get duration() { return V.get(this).duration; }
    toJSON() { const o = {}; for (const k in this) if (typeof this[k] !== 'function') o[k] = this[k]; return o; }
  }
  class PerformanceMark extends PerformanceEntry {
    constructor(name, o) {
      if (!arguments.length) throw new TypeError('PerformanceMark constructor: At least 1 argument required, but only 0 passed');
      o = o || {}; const t = o.startTime === undefined ? now() : +o.startTime;
      if (t < 0) throw new TypeError('startTime cannot be negative');
      super(K.KEY, { name: String(name), entryType: 'mark', startTime: t, duration: 0, detail: o.detail === undefined ? null : g.structuredClone(o.detail) });
    }
    get detail() { return V.get(this).detail; }
  }
  class PerformanceMeasure extends PerformanceEntry { get detail() { return V.get(this).detail; } }
  class PerformancePaintTiming extends PerformanceEntry {}
  class PerformanceResourceTiming extends PerformanceEntry {}
  class PerformanceNavigationTiming extends PerformanceResourceTiming {}
  const RES = 'initiatorType nextHopProtocol workerStart redirectStart redirectEnd fetchStart domainLookupStart domainLookupEnd connectStart connectEnd secureConnectionStart requestStart responseStart responseEnd transferSize encodedBodySize decodedBodySize serverTiming renderBlockingStatus contentType responseStatus';
  const NAV = 'unloadEventStart unloadEventEnd domInteractive domContentLoadedEventStart domContentLoadedEventEnd domComplete loadEventStart loadEventEnd type redirectCount';
  for (const [C, l] of [[PerformanceResourceTiming, RES], [PerformanceNavigationTiming, NAV]]) for (const k of l.split(' ')) K.mix(C.prototype, { get [k]() { const v = V.get(this)[k]; return v === undefined ? (k === 'serverTiming' ? [] : 0) : v; } });
  for (const C of [PerformanceEntry, PerformanceMark, PerformanceMeasure, PerformancePaintTiming, PerformanceResourceTiming, PerformanceNavigationTiming]) K.expose(C);

  const byTime = (a, b) => a.startTime - b.startTime;
  class PerformanceObserverEntryList {
    #l; constructor(k, l) { K.guard(k); this.#l = l.slice().sort(byTime); }
    getEntries() { return this.#l.slice(); }
    getEntriesByType(t) { return this.#l.filter(e => e.entryType === String(t)); }
    getEntriesByName(n, t) { return this.#l.filter(e => e.name === String(n) && (t === undefined || e.entryType === String(t))); }
  }
  const TYPES = Object.freeze(['event', 'first-input', 'largest-contentful-paint', 'mark', 'measure', 'navigation', 'paint', 'resource']);
  let sched = false;
  function flush() { sched = false; for (const o of [...obs]) { const s = V.get(o); if (!s.q.length) continue; const l = new PerformanceObserverEntryList(K.KEY, s.q); s.q = []; try { s.cb.call(o, l, o, { droppedEntriesCount: 0 }); } catch (e) { g.reportError(e); } } }
  function wake() { if (!sched) { sched = true; g.setTimeout(flush, 0); } }
  class PerformanceObserver {
    constructor(cb) { if (typeof cb !== 'function') throw new TypeError('PerformanceObserver constructor: Argument 1 is not callable.'); V.set(this, { cb, types: new Set(), q: [], mode: null }); }
    observe(o) {
      const s = V.get(this); o = o || {};
      if (o.entryTypes === undefined && o.type === undefined) throw new TypeError('PerformanceObserver.observe: Must provide either entryTypes or type');
      if (o.entryTypes !== undefined && o.type !== undefined) throw new TypeError("PerformanceObserver.observe: Can't call observe() with both `type` and `entryTypes`");
      const m = o.type !== undefined ? 'one' : 'many';
      if (s.mode && s.mode !== m) throw K.err('InvalidModificationError', "PerformanceObserver.observe: Can't change observer type");
      s.mode = m; const l = m === 'one' ? [String(o.type)] : Array.from(o.entryTypes, String); const ok = l.filter(t => TYPES.includes(t)); if (!ok.length) return;
      if (m === 'many') s.types = new Set(ok); else { s.types.add(ok[0]); if (o.buffered) { s.q.push(...log.filter(e => e.entryType === ok[0])); if (s.q.length) wake(); } }
      obs.add(this);
    }
    disconnect() { const s = V.get(this); s.q = []; s.types.clear(); s.mode = null; obs.delete(this); }
    takeRecords() { const s = V.get(this), q = s.q; s.q = []; return q; }
    static get supportedEntryTypes() { return TYPES; }
  }
  K.expose(PerformanceObserverEntryList); K.expose(PerformanceObserver);
  function push(e) { if (log.length < MAX) log.push(e); let any = false; for (const o of obs) { const s = V.get(o); if (s.types.has(e.entryType) && s.q.length < MAX) { s.q.push(e); any = true; } } if (any) wake(); return e; }

  const nav = { name: '', entryType: 'navigation', startTime: 0, duration: 0, initiatorType: 'navigation', nextHopProtocol: 'h2', renderBlockingStatus: 'non-blocking', contentType: 'text/html', responseStatus: 200, type: 'navigate', redirectCount: 0 };
  let navEntry = null;
  function navigation() { if (!navEntry) { nav.name = String(g.location && g.location.href || ''); navEntry = new PerformanceNavigationTiming(K.KEY, nav); log.unshift(navEntry); } return navEntry; }
  d.addEventListener('DOMContentLoaded', () => { nav.domInteractive = nav.domContentLoadedEventStart = nav.domContentLoadedEventEnd = now(); });
  g.addEventListener('load', () => {
    nav.domComplete = nav.loadEventStart = now();
    g.setTimeout(() => { nav.loadEventEnd = nav.duration = now(); const e = navigation(); for (const o of obs) if (V.get(o).types.has('navigation')) { V.get(o).q.push(e); wake(); } }, 0);
    g.requestAnimationFrame(t => { push(new PerformancePaintTiming(K.KEY, { name: 'first-contentful-paint', entryType: 'paint', startTime: t, duration: 0 })); });
  });

  function at(v, fallback) {
    if (v === undefined) return fallback;
    if (typeof v === 'number') { if (v < 0) throw new TypeError('Performance.measure: Given attribute cannot be negative'); return v; }
    v = String(v); for (let i = log.length - 1; i >= 0; i--) if (log[i].entryType === 'mark' && log[i].name === v) return log[i].startTime;
    if (v in nav && typeof nav[v] === 'number') return nav[v];
    const t = perf().timing; if (t && typeof t[v] === 'number') return t[v] ? t[v] - t.navigationStart : 0;
    throw K.err('SyntaxError', "Performance.measure: Given mark name, " + v + ", is unknown");
  }
  const clear = (type, name) => { for (let i = log.length - 1; i >= 0; i--) if (log[i].entryType === type && (name === undefined || log[i].name === String(name))) log.splice(i, 1); };
  const members = {
    getEntries() { navigation(); return log.slice().sort(byTime); },
    getEntriesByType(t) { navigation(); return log.filter(e => e.entryType === String(t)).sort(byTime); },
    getEntriesByName(n, t) { navigation(); return log.filter(e => e.name === String(n) && (t === undefined || e.entryType === String(t))).sort(byTime); },
    mark(name, o) { return push(new PerformanceMark(name, o)); },
    measure(name, a, b) {
      if (!arguments.length) throw new TypeError('Performance.measure: At least 1 argument required, but only 0 passed');
      let s, e, detail = null;
      if (a !== null && typeof a === 'object') { if (a.detail !== undefined) detail = g.structuredClone(a.detail); const D = a.duration; e = a.end !== undefined ? at(a.end) : a.start !== undefined && D !== undefined ? at(a.start) + +D : b !== undefined ? at(b) : now(); s = a.start !== undefined ? at(a.start) : D !== undefined ? e - D : 0; } else { e = at(b, now()); s = a === null ? 0 : at(a, 0); }
      return push(new PerformanceMeasure(K.KEY, { name: String(name), entryType: 'measure', startTime: s, duration: e - s, detail }));
    },
    clearMarks(n) { clear('mark', n); }, clearMeasures(n) { clear('measure', n); }, clearResourceTimings() { clear('resource'); }, setResourceTimingBufferSize() {},
    get eventCounts() { return counts; }, get interactionCount() { return 0; },
    toJSON() { return { timeOrigin: this.timeOrigin, timing: this.timing, navigation: this.navigation }; }
  };
  class EventCounts { #m = new Map(); constructor(k) { K.guard(k); } get size() { return this.#m.size; } get(k) { return this.#m.get(String(k)); } has(k) { return this.#m.has(String(k)); } keys() { return this.#m.keys(); } values() { return this.#m.values(); } entries() { return this.#m.entries(); } forEach(f, t) { this.#m.forEach(f, t); } [Symbol.iterator]() { return this.#m.entries(); } }
  K.expose(EventCounts); const counts = new EventCounts(K.KEY);
  /* `performance` belongs to the page's identity and is made later: the host calls this then. */
  Object.defineProperty(g, '__perfInstall', { configurable: true, value() { const p = perf(); if (p) K.mix(Object.getPrototypeOf(p), members); } });
})(globalThis);
