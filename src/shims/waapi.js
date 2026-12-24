/* Web Animations 1 (spec/js_web.md 2): a running animation writes the interpolated value over the
 * inline style once a frame and puts back what the page had when it stops taking effect. */
(function (g) {
  'use strict';
  const K = g.__kit, d = g.document, EP = g.HTMLElement && g.HTMLElement.prototype;
  if (!EP) return;
  const MAX_FRAMES = 256;
  const now = () => { const p = g.performance; return p && typeof p.now === 'function' ? p.now() : 0; };

  /* ---- easing ---- */
  function bezier(x1, y1, x2, y2) {
    const f = (a, b, t) => ((1 - 3 * b + 3 * a) * t + (3 * b - 6 * a)) * t * t + 3 * a * t;
    return x => {
      if (x <= 0 || x >= 1) return x < 0 ? (x1 > 0 ? x * y1 / x1 : 0) : x > 1 ? (x2 < 1 ? 1 + (x - 1) * (y2 - 1) / (x2 - 1) : 1) : x;
      let lo = 0, hi = 1, t = x;
      for (let i = 0; i < 40; i++) { const v = f(x1, x2, t); if (Math.abs(v - x) < 1e-7) break; if (v < x) lo = t; else hi = t; t = (lo + hi) / 2; }
      return f(y1, y2, t);
    };
  }
  const NAMED = { linear: x => x, ease: bezier(.25, .1, .25, 1), 'ease-in': bezier(.42, 0, 1, 1), 'ease-out': bezier(0, 0, .58, 1), 'ease-in-out': bezier(.42, 0, .58, 1) };
  function steps(n, pos) {
    const start = pos === 'start' || pos === 'jump-start' || pos === 'jump-both', none = pos === 'jump-none';
    const jumps = pos === 'jump-both' ? n + 1 : none ? n - 1 : n;
    return x => { let s = Math.floor(x * n + 1e-9); if (start) s++; if (x >= 1) s = jumps; return Math.min(Math.max(s, 0), jumps) / jumps; };
  }
  function linearFn(args) {
    const pts = args.split(',').map(a => { const n = a.trim().split(/\s+/); return { v: parseFloat(n.find(q => !q.endsWith('%'))), p: n.filter(q => q.endsWith('%')).map(q => parseFloat(q) / 100) }; });
    const list = [];
    for (const q of pts) { if (!q.p.length) list.push([null, q.v]); for (const p of q.p) list.push([p, q.v]); }
    if (list.length < 2 || list.some(q => !isFinite(q[1]))) return null;
    if (list[0][0] === null) list[0][0] = 0;
    if (list[list.length - 1][0] === null) list[list.length - 1][0] = 1;
    for (let i = 1; i < list.length; i++) if (list[i][0] === null) { let j = i; while (list[j][0] === null) j++; const a = list[i - 1][0], b = list[j][0]; for (let k = i; k < j; k++) list[k][0] = a + (b - a) * (k - i + 1) / (j - i + 1); }
    return x => { let i = 1; while (i < list.length - 1 && list[i][0] < x) i++; const a = list[i - 1], b = list[i]; return b[0] === a[0] ? b[1] : a[1] + (b[1] - a[1]) * (x - a[0]) / (b[0] - a[0]); };
  }
  function easing(s) {
    s = String(s).trim().toLowerCase();
    if (Object.prototype.hasOwnProperty.call(NAMED, s)) return NAMED[s];
    if (s === 'step-start') return steps(1, 'start');
    if (s === 'step-end') return steps(1, 'end');
    let m = /^cubic-bezier\(([^)]*)\)$/.exec(s);
    if (m) { const n = m[1].split(',').map(Number); if (n.length === 4 && n.every(isFinite) && n[0] >= 0 && n[0] <= 1 && n[2] >= 0 && n[2] <= 1) return bezier(n[0], n[1], n[2], n[3]); }
    m = /^steps\(\s*(\d+)\s*(?:,\s*(start|end|jump-start|jump-end|jump-none|jump-both)\s*)?\)$/.exec(s);
    if (m && +m[1] > 0 && !(m[2] === 'jump-none' && +m[1] < 2)) return steps(+m[1], m[2] || 'end');
    m = /^linear\((.*)\)$/.exec(s);
    const l = m && linearFn(m[1]);
    if (l) return l;
    throw new TypeError("'" + s + "' is not a valid easing.");
  }

  /* ---- values ---- */
  const TOKEN = /(-?(?:\d+\.?\d*|\.\d+)(?:e[-+]?\d+)?)([a-z%]*)/gi;
  let probe = null;
  function rgba(c) {
    let m = /^#([0-9a-f]{3,8})$/i.exec(c);
    if (m) {
      let h = m[1];
      if (h.length < 5) h = h.replace(/./g, '$&$&');
      if (h.length !== 6 && h.length !== 8) return null;
      return [0, 2, 4].map(i => parseInt(h.slice(i, i + 2), 16)).concat(h.length === 8 ? parseInt(h.slice(6), 16) / 255 : 1);
    }
    m = /^rgba?\(([^)]*)\)$/i.exec(c);
    if (m) { const n = m[1].split(/[\s,/]+/).filter(Boolean).map((v, i) => v.endsWith('%') ? parseFloat(v) * (i < 3 ? 2.55 : .01) : parseFloat(v)); if (n.length >= 3 && n.every(isFinite)) return [n[0], n[1], n[2], n.length > 3 ? n[3] : 1]; return null; }
    if (/^transparent$/i.test(c)) return [0, 0, 0, 0];
    if (!/^(?:[a-z]+|(?:hsla?|hwb|lab|lch|oklab|oklch|color)\([^)]*\))$/i.test(c)) return null;
    if (probe === null) { try { probe = d.createElement('canvas').getContext('2d') || false; } catch (e) { probe = false; } }
    if (!probe) return null;
    probe.fillStyle = '#010203'; probe.fillStyle = c;
    const r = probe.fillStyle;
    return r === '#010203' ? null : rgba(r);
  }
  const COLOR = /#[0-9a-f]{3,8}\b|(?:rgba?|hsla?|hwb|lab|lch|oklab|oklch|color)\([^()]*\)|\b[a-z]{3,}\b(?![-(])/gi;
  function split(v) {
    const lit = [], num = [], unit = [];
    v = v.replace(COLOR, c => { const n = rgba(c); return n ? 'rgba(' + n.map(x => +x.toFixed(4)).join(', ') + ')' : c; });
    let at = 0, m; TOKEN.lastIndex = 0;
    while ((m = TOKEN.exec(v))) {
      if (/[a-z_-]$/i.test(v.slice(0, m.index)) && m[1][0] !== '-') continue;
      lit.push(v.slice(at, m.index)); num.push(+m[1]); unit.push(m[2].toLowerCase()); at = m.index + m[0].length;
    }
    lit.push(v.slice(at));
    return { lit, num, unit };
  }
  const neutral = v => v.replace(/([a-z0-9]+)\(([^()]*)\)/gi, (m, f, a) => f + '(' + a.replace(TOKEN, (n, x, u) => (/^(scale|brightness|contrast|saturate|opacity|matrix)/i.test(f) ? '1' : '0') + u) + ')');
  const fix = x => String(+x.toFixed(5));
  function blend(a, b, t) {
    if (a === b) return a;
    if (/\(/.test(b) && a === 'none') a = neutral(b); else if (/\(/.test(a) && b === 'none') b = neutral(a);
    const p = split(a), q = split(b);
    if (p.num.length && p.num.length === q.num.length && p.lit.every((l, i) => l.trim() === q.lit[i].trim())) {
      let out = '', depth = 0;
      for (let i = 0; i < p.num.length; i++) {
        out += q.lit[i];
        const fn = /rgba\([^)]*$/.exec(out);
        let u = p.unit[i], w = q.unit[i], x = p.num[i], y = q.num[i];
        if (u !== w && x === 0 && u === '') u = w;
        if (u !== w && y === 0 && w === '') w = u;
        if (u === w) { const z = x + (y - x) * t; out += (fn && out.slice(fn.index).split(',').length < 4 ? String(Math.round(Math.min(255, Math.max(0, z)))) : fix(z)) + u; }
        else if (u && w) out += 'calc(' + fix(x * (1 - t)) + u + ' + ' + fix(y * t) + w + ')';
        else return t < .5 ? a : b;
      }
      return out + q.lit[q.lit.length - 1];
    }
    if (/^(matrix|translate|scale|rotate|skew|none)/i.test(a) && /^(matrix|translate|scale|rotate|skew|none)/i.test(b) && g.DOMMatrix) {
      try {
        const m = new g.DOMMatrix(a === 'none' ? '' : a).toFloat64Array(), n = new g.DOMMatrix(b === 'none' ? '' : b).toFloat64Array();
        return 'matrix3d(' + Array.from(m, (x, i) => fix(x + (n[i] - x) * t)).join(', ') + ')';
      } catch (e) { /* percentages need layout: discrete */ }
    }
    return t < .5 ? a : b;
  }
  function add(prop, base, v) {
    if (prop === 'transform' || prop === 'filter') return base === 'none' ? v : v === 'none' ? base : base + ' ' + v;
    const p = split(base), q = split(v);
    if (p.num.length !== q.num.length || p.unit.some((u, i) => u !== q.unit[i])) return v;
    return q.num.map((n, i) => q.lit[i] + fix(n + p.num[i]) + q.unit[i]).join('') + q.lit[q.lit.length - 1];
  }

  /* ---- keyframes ---- */
  const css = k => k.startsWith('--') ? k : k === 'cssFloat' ? 'float' : k === 'cssOffset' ? 'offset' : k.replace(/[A-Z]/g, c => '-' + c.toLowerCase()).replace(/^(webkit|moz|ms)-/, '-$1-');
  const META = { offset: 1, easing: 1, composite: 1, computedOffset: 1 };
  function frames(kf) {
    if (kf === null || kf === undefined) return [];
    if (typeof kf !== 'object') throw new TypeError('Keyframes must be an object or null.');
    let list;
    if (typeof kf[Symbol.iterator] === 'function') {
      list = Array.from(kf, f => { const o = { offset: null, easing: 'linear', composite: 'auto', props: {} }; if (f) for (const k in f) { if (META[k]) { if (k !== 'computedOffset' && f[k] !== undefined && f[k] !== null) o[k] = k === 'offset' ? +f[k] : String(f[k]); } else if (f[k] !== undefined && f[k] !== null) o.props[k] = String(f[k]); } return o; });
    } else {
      const by = new Map(), arr = v => Array.isArray(v) ? v : [v];
      for (const k in kf) { if (META[k]) continue; const v = arr(kf[k]); v.forEach((x, i) => { const at = v.length === 1 ? 1 : i / (v.length - 1); let o = by.get(at); if (!o) by.set(at, o = { offset: null, easing: 'linear', composite: 'auto', props: {}, at }); o.props[k] = String(x); }); }
      list = [...by.values()].sort((a, b) => a.at - b.at);
      if (list.length) {
        const off = kf.offset === undefined ? [] : arr(kf.offset), es = kf.easing === undefined ? [] : arr(kf.easing), co = kf.composite === undefined ? [] : arr(kf.composite);
        list.forEach((o, i) => { if (i < off.length && off[i] !== null) o.offset = +off[i]; else if (!off.length) o.auto = o.at; if (es.length) o.easing = String(es[i % es.length]); if (co.length) o.composite = String(co[i % co.length]); });
      }
    }
    if (list.length > MAX_FRAMES) list.length = MAX_FRAMES;
    let last = -Infinity;
    for (const o of list) {
      if (o.offset !== null) { if (!(o.offset >= 0 && o.offset <= 1) || o.offset < last) throw new TypeError('Keyframe offsets must be in the range [0,1] and in ascending order.'); last = o.offset; }
      o.fn = easing(o.easing);
      o.computed = o.offset !== null ? o.offset : o.auto !== undefined ? o.auto : null;
    }
    const n = list.length;
    if (n) { if (list[n - 1].computed === null) list[n - 1].computed = 1; if (n > 1 && list[0].computed === null) list[0].computed = 0; }
    for (let i = 1; i < n; i++) if (list[i].computed === null) { let j = i; while (list[j].computed === null) j++; const a = list[i - 1].computed, b = list[j].computed; for (let k = i; k < j; k++) list[k].computed = a + (b - a) * (k - i + 1) / (j - i + 1); }
    return list;
  }

  /* ---- timing ---- */
  const FILL = ['none', 'forwards', 'backwards', 'both', 'auto'], DIR = ['normal', 'reverse', 'alternate', 'alternate-reverse'];
  function timing(o, into) {
    if (typeof o === 'number') o = { duration: o };
    const t = into || { delay: 0, endDelay: 0, fill: 'auto', iterationStart: 0, iterations: 1, duration: 'auto', direction: 'normal', easing: 'linear' };
    if (o === null || o === undefined) o = {};
    const n = Object.assign({}, t);
    for (const k in t) if (o[k] !== undefined) n[k] = typeof t[k] === 'number' ? +o[k] : k === 'duration' && o[k] !== 'auto' ? +o[k] : String(o[k]);
    if (!isFinite(n.delay) || !isFinite(n.endDelay) || !(n.iterationStart >= 0) || !(n.iterations >= 0) || (n.duration !== 'auto' && !(n.duration >= 0))) throw new TypeError('Invalid timing value.');
    if (!FILL.includes(n.fill)) throw new TypeError("'" + n.fill + "' (value of 'fill' member) is not a valid value for enumeration FillMode.");
    if (!DIR.includes(n.direction)) throw new TypeError("'" + n.direction + "' (value of 'direction' member) is not a valid value for enumeration PlaybackDirection.");
    n.fn = easing(n.easing);
    return Object.assign(t, n);
  }
  const priv = new WeakMap(), P = o => priv.get(o);
  const plain = t => ({ delay: t.delay, direction: t.direction, duration: t.duration, easing: t.easing, endDelay: t.endDelay, fill: t.fill, iterationStart: t.iterationStart, iterations: t.iterations });
  const dur = t => t.duration === 'auto' ? 0 : t.duration;
  const active = t => t.iterations === 0 || dur(t) === 0 ? 0 : dur(t) * t.iterations;
  const endOf = t => Math.max(0, t.delay + active(t) + t.endDelay);
  function computed(t, local) {
    const r = { progress: null, currentIteration: null };
    if (local === null) return r;
    const D = dur(t), A = active(t), fill = t.fill === 'auto' ? 'none' : t.fill, end = endOf(t);
    const before = local < Math.min(t.delay, end), after = !before && local >= Math.min(t.delay + A, end);
    let at;
    if (before) { if (fill !== 'backwards' && fill !== 'both') return r; at = Math.max(local - t.delay, 0); }
    else if (after) { if (fill !== 'forwards' && fill !== 'both') return r; at = Math.max(Math.min(local - t.delay, A), 0); }
    else at = local - t.delay;
    const overall = (D === 0 ? (before ? 0 : t.iterations) : at / D) + t.iterationStart;
    let simple = overall === Infinity ? t.iterationStart % 1 : overall % 1;
    if (simple === 0 && after && t.iterations !== 0 && (at !== 0 || D === 0)) simple = 1;
    const cur = after && t.iterations === Infinity ? Infinity : simple === 1 ? Math.floor(overall) - 1 : Math.floor(overall);
    const rev = t.direction === 'reverse' || (t.direction !== 'normal' && (cur + (t.direction === 'alternate-reverse' ? 1 : 0)) % 2 === 1);
    r.currentIteration = cur; r.progress = t.fn(rev ? 1 - simple : simple);
    return r;
  }

  class AnimationEffect {
    constructor(k) { K.guard(k); }
    getTiming() { return plain(P(this).timing); }
    getComputedTiming() {
      const s = P(this), t = plain(s.timing), a = s.animation, c = computed(s.timing, a ? a.currentTime : null);
      if (t.duration === 'auto') t.duration = 0; if (t.fill === 'auto') t.fill = 'none';
      return Object.assign(t, { activeDuration: active(s.timing), currentIteration: c.currentIteration, endTime: endOf(s.timing), localTime: a ? a.currentTime : null, progress: c.progress });
    }
    updateTiming(o) { const s = P(this); timing(o, s.timing); if (s.animation) wake(s.animation); }
  }
  class KeyframeEffect extends AnimationEffect {
    constructor(target, kf, o) {
      super(K.KEY);
      if (target instanceof KeyframeEffect) { const f = P(target); priv.set(this, Object.assign({}, f, { timing: Object.assign({}, f.timing), animation: null, base: null })); return; }
      if (target !== null && !(target && target._h !== undefined)) throw new TypeError('KeyframeEffect constructor: Argument 1 does not implement interface Element.');
      priv.set(this, { target, timing: timing(o), frames: frames(kf), animation: null, base: null, pseudo: o && o.pseudoElement ? String(o.pseudoElement) : null, composite: o && o.composite ? String(o.composite) : 'replace', iter: o && o.iterationComposite ? String(o.iterationComposite) : 'replace' });
    }
    get target() { return P(this).target; }
    set target(v) { const s = P(this); if (s.animation) release(s.animation); s.target = v; if (s.animation) wake(s.animation); }
    get pseudoElement() { return P(this).pseudo; }
    set pseudoElement(v) { P(this).pseudo = v === null ? null : String(v); }
    get composite() { return P(this).composite; }
    set composite(v) { P(this).composite = String(v); }
    get iterationComposite() { return P(this).iter; }
    set iterationComposite(v) { P(this).iter = String(v); }
    getKeyframes() { return P(this).frames.map(f => Object.assign({ offset: f.offset, computedOffset: f.computed, easing: f.easing, composite: f.composite }, f.props)); }
    setKeyframes(kf) { const s = P(this), l = frames(kf); if (s.animation) release(s.animation); s.frames = l; s.base = null; if (s.animation) wake(s.animation); }
  }

  /* ---- what each element shows ---- */
  const shown = new Map();                       /* element -> { list: [animation], own: { prop: page's inline value } } */
  function own(el, prop) { return { v: el.style.getPropertyValue(prop), p: el.style.getPropertyPriority(prop), w: null }; }
  function sample(a, under) {
    const e = P(P(a).effect), c = computed(e.timing, a.currentTime), out = {};
    if (c.progress === null) return null;
    const props = new Set(); for (const f of e.frames) for (const k in f.props) props.add(k);
    for (const k of props) {
      const name = css(k), l = e.frames.filter(f => k in f.props);
      const base = () => { if (name in under) return under[name]; if (!e.base) e.base = {}; if (!(name in e.base)) { try { e.base[name] = g.getComputedStyle(e.target).getPropertyValue(name); } catch (x) { e.base[name] = ''; } } return e.base[name]; };
      const val = f => { const co = f.composite === 'auto' ? e.composite : f.composite; return co === 'replace' ? f.props[k] : add(name, base(), f.props[k]); };
      if (!l.length) continue;
      if (l[0].computed !== 0) l.unshift({ computed: 0, fn: NAMED.linear });
      if (l[l.length - 1].computed !== 1) l.push({ computed: 1 });
      let i = 0; for (let j = 0; j < l.length - 1; j++) if (l[j].computed <= c.progress) i = j;
      const A = l[i], B = l[i + 1], w = B.computed - A.computed, t = w ? (c.progress - A.computed) / w : 1;
      out[name] = blend(A.props ? val(A) : base(), B.props ? val(B) : base(), A.fn(t));
    }
    return out;
  }
  function paint(el) {
    const s = shown.get(el); if (!s) return;
    const out = {};
    for (const a of s.list) { const e = P(P(a).effect); if (e.pseudo) continue; const v = sample(a, out); if (v) Object.assign(out, v); }
    for (const k in s.own) if (!(k in out)) { const o = s.own[k]; if (el.style.getPropertyValue(k) === o.w) { if (o.v) el.style.setProperty(k, o.v, o.p); else el.style.removeProperty(k); } delete s.own[k]; }
    for (const k in out) {
      let o = s.own[k]; const cur = el.style.getPropertyValue(k);
      if (!o) o = s.own[k] = own(el, k); else if (cur !== o.w) { o.v = cur; o.p = el.style.getPropertyPriority(k); }
      if (o.last === out[k] && cur === o.w) continue;
      el.style.setProperty(k, out[k]); o.last = out[k]; o.w = el.style.getPropertyValue(k);
    }
    if (!s.list.length) { shown.delete(el); if (el.getAttribute('style') === '') el.removeAttribute('style'); }
  }
  function release(a) {
    const e = P(a).effect && P(P(a).effect), el = e && e.target, s = el && shown.get(el);
    if (s) { s.list = s.list.filter(x => x !== a); paint(el); }
  }
  function attach(a) {
    const e = P(a).effect && P(P(a).effect), el = e && e.target; if (!el) return null;
    let s = shown.get(el); if (!s) shown.set(el, s = { list: [], own: {} });
    if (!s.list.includes(a)) { s.list.push(a); s.list.sort((x, y) => P(x).seq - P(y).seq); }
    return el;
  }

  /* ---- clock ---- */
  const live = new Set(); let queued = false, seq = 0;
  function frame() {
    queued = false;
    const dirty = new Set();
    for (const a of [...live]) { settle(a); const el = P(a).effect && P(P(a).effect).target; if (el) dirty.add(el); if (a.playState !== 'running') live.delete(a); }
    for (const el of dirty) paint(el);
    if (live.size) tick();
  }
  function tick() { if (!queued) { queued = true; g.requestAnimationFrame(frame); } }
  function wake(a) {
    if (a.playState === 'idle') { release(a); return; }
    const el = attach(a); settle(a); if (el) paint(el);
    if (a.playState === 'running') { live.add(a); tick(); }
  }
  function promise(s) { s.done = false; s.finished = new Promise((res, rej) => { s.res = res; s.rej = rej; }); s.finished.catch(() => {}); }
  function fire(a, type, ct) { a.dispatchEvent(new g.AnimationPlaybackEvent(type, { currentTime: ct, timelineTime: now() })); }
  function replaced(a) {
    const e = P(P(a).effect), s = e.target && shown.get(e.target); if (!s) return;
    const mine = new Set(); for (const f of e.frames) for (const k in f.props) mine.add(k);
    for (const b of s.list.slice()) {
      if (b === a || P(b).seq > P(a).seq || b.playState !== 'finished' || P(b).keep || P(P(b).effect).pseudo !== e.pseudo) continue;
      if (P(P(b).effect).frames.every(f => Object.keys(f.props).every(k => mine.has(k)))) { P(b).replace = 'removed'; release(b); fire(b, 'remove', b.currentTime); }
    }
  }
  function settle(a) {
    const s = P(a); if (a.playState !== 'finished' || s.done) return;
    s.hold = a.currentTime; s.start = null; s.done = true;
    const c = s.effect && computed(P(s.effect).timing, s.hold);
    if (!c || c.progress === null) release(a);
    K.later(() => { if (!s.done) return; s.res(a); fire(a, 'finish', s.hold); if (c && c.progress !== null) replaced(a); });
  }

  class Animation extends g.EventTarget {
    constructor(effect, timeline) {
      super();
      if (effect !== undefined && effect !== null && !(effect instanceof AnimationEffect)) throw new TypeError('Animation constructor: Argument 1 does not implement interface AnimationEffect.');
      const s = { effect: null, timeline: timeline === undefined ? d.timeline : timeline, start: null, hold: null, rate: 1, id: '', seq: ++seq, keep: false, replace: 'active' };
      priv.set(this, s); promise(s); s.ready = Promise.resolve(this);
      if (effect) { s.effect = effect; const e = P(effect); if (e.animation) e.animation.effect = null; e.animation = this; }
    }
    get id() { return P(this).id; } set id(v) { P(this).id = String(v); }
    get effect() { return P(this).effect; }
    set effect(v) { release(this); const s = P(this); if (s.effect) P(s.effect).animation = null; s.effect = v; if (v) { const e = P(v); if (e.animation) e.animation.effect = null; e.animation = this; wake(this); } }
    get timeline() { return P(this).timeline; } set timeline(v) { P(this).timeline = v; }
    get startTime() { return P(this).start; }
    set startTime(v) { const s = P(this); if (v === null) { s.hold = this.currentTime; s.start = null; } else { s.start = +v; s.hold = null; } wake(this); }
    get currentTime() { const s = P(this); if (s.hold !== null) return s.hold; if (s.start === null) return null; const t = (now() - s.start) * s.rate, end = s.effect ? endOf(P(s.effect).timing) : 0; return s.rate > 0 ? Math.min(t, end) : Math.max(t, 0); }
    set currentTime(v) {
      const s = P(this);
      if (v === null) { if (this.currentTime !== null) throw new TypeError('Animation.currentTime setter: current time may not be changed from resolved to unresolved'); return; }
      if (s.start === null || s.hold !== null) { const was = s.start === null && s.done; s.hold = +v; if (was && !this.#over()) { s.start = now() - s.hold / s.rate; s.hold = null; } } else s.start = now() - v / s.rate;
      if (s.done && !this.#over()) promise(s);
      wake(this);
    }
    get playbackRate() { return P(this).rate; }
    set playbackRate(v) { const s = P(this), t = this.currentTime; s.rate = +v; if (t !== null && s.start !== null) { s.start = now() - t / s.rate; } wake(this); }
    get playState() { const s = P(this), t = this.currentTime; if (t === null) return 'idle'; if (this.#over() && !s.paused) return 'finished'; return s.start === null ? 'paused' : 'running'; }
    get replaceState() { return P(this).replace; }
    get pending() { return false; }
    get ready() { return P(this).ready; }
    get finished() { return P(this).finished; }
    #over() { const s = P(this), t = this.currentTime, end = s.effect ? endOf(P(s.effect).timing) : 0; return t !== null && (s.rate > 0 ? t >= end : s.rate < 0 && t <= 0); }
    play() {
      const s = P(this), end = s.effect ? endOf(P(s.effect).timing) : 0; let t = this.currentTime;
      if (s.rate < 0 && end === Infinity && (t === null || t <= 0)) throw K.err('InvalidStateError', 'Cannot play a reversed animation of infinite length.');
      if (s.rate >= 0 && (t === null || t < 0 || t >= end)) t = 0; else if (s.rate < 0 && (t === null || t <= 0 || t > end)) t = end;
      s.paused = false; s.hold = null; s.start = now() - (s.rate ? t / s.rate : 0); if (s.done) promise(s);
      wake(this);
    }
    pause() { const s = P(this); let t = this.currentTime; if (t === null) t = s.rate >= 0 ? 0 : endOf(P(s.effect).timing); s.hold = t; s.start = null; s.paused = true; if (s.done) promise(s); wake(this); }
    finish() {
      const s = P(this), end = s.effect ? endOf(P(s.effect).timing) : 0;
      if (s.rate === 0 || (s.rate > 0 && end === Infinity)) throw K.err('InvalidStateError', 'Animation.finish: Cannot finish an animation of infinite length.');
      s.paused = false; s.start = null; s.hold = s.rate > 0 ? end : 0; wake(this);
    }
    cancel() {
      const s = P(this); if (this.playState !== 'idle') { s.rej(K.err('AbortError', 'The animation was aborted')); promise(s); K.later(() => fire(this, 'cancel', null)); }
      s.start = s.hold = null; s.paused = false; live.delete(this); release(this);
    }
    reverse() { const s = P(this); s.rate = -s.rate; const t = this.currentTime; s.hold = t; this.play(); }
    updatePlaybackRate(v) { this.playbackRate = v; }
    persist() { const s = P(this); s.keep = true; if (s.replace === 'removed') { s.replace = 'persisted'; wake(this); } }
    commitStyles() {
      const s = P(this), e = s.effect && P(s.effect); if (!e || !e.target) return; const v = sample(this, {}), sh = shown.get(e.target); if (!v) return;
      for (const k in v) { if (sh && sh.own[k]) { sh.own[k].v = v[k]; sh.own[k].p = ''; } else e.target.style.setProperty(k, v[k]); }
    }
  }
  K.handlers(Animation.prototype, 'finish cancel remove');
  class AnimationTimeline { constructor(k) { K.guard(k); } get currentTime() { return now(); } }
  class DocumentTimeline extends AnimationTimeline { #o; constructor(o) { super(K.KEY); this.#o = o && +o.originTime || 0; } get currentTime() { return now() - this.#o; } }
  for (const C of [AnimationEffect, KeyframeEffect, Animation, AnimationTimeline, DocumentTimeline]) K.expose(C);
  const tl = new DocumentTimeline();
  function relevant(root, sub) {
    const out = [];
    for (const [el, s] of shown) if (root === d || el === root || (sub && root.contains(el))) for (const a of s.list) { const st = a.playState, e = P(P(a).effect); if (st === 'running' || st === 'paused' || (st === 'finished' && computed(e.timing, a.currentTime).progress !== null)) out.push(a); }
    return out.sort((x, y) => P(x).seq - P(y).seq);
  }
  K.mix(d, { get timeline() { return tl; }, getAnimations() { return relevant(d, true); } });
  const Home = (g.Element && Object.getOwnPropertyDescriptor(g.Element.prototype, 'animate')) ? g.Element.prototype : EP;
  K.mix(Home, {
    animate(keyframes, options) { const a = new Animation(new KeyframeEffect(this, keyframes, options)); if (options && typeof options === 'object' && options.id !== undefined) a.id = options.id; a.play(); return a; },
    getAnimations(o) { return relevant(this, !!(o && o.subtree)); }
  });
})(globalThis);
