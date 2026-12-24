/* Timed text (HTML 4.8.11.11, WebVTT), media metadata, and the collections and event interfaces that hold
 * the pieces together (spec/js_web.md 9). Nothing here shows a cue: a page that draws its own captions does. */
(function (g) {
  'use strict';
  const K = g.__kit, d = g.document, V = new WeakMap(), P = o => V.get(o);
  const media = K.proto('HTMLMediaElement'), track = K.proto('HTMLTrackElement');

  /* ---- cues ---- */
  const time = (n, v) => { v = +v; if (Number.isNaN(v)) throw new TypeError(`${n} setter: Value being assigned is not a finite floating-point value.`); return v; };
  class TextTrackCue extends g.EventTarget {
    constructor(k, s) { K.guard(k); super(); V.set(this, Object.assign({ track: null, id: '', pause: false }, s)); }
    get track() { return P(this).track; } get id() { return P(this).id; } set id(v) { P(this).id = String(v); }
    get startTime() { return P(this).start; } set startTime(v) { P(this).start = time('TextTrackCue.startTime', v); }
    get endTime() { return P(this).end; } set endTime(v) { P(this).end = time('TextTrackCue.endTime', v); }
    get pauseOnExit() { return P(this).pause; } set pauseOnExit(v) { P(this).pause = !!v; }
  }
  K.handlers(TextTrackCue.prototype, 'enter exit'); K.expose(TextTrackCue);
  class VTTCue extends TextTrackCue {
    constructor(start, end, text) {
      if (arguments.length < 3) throw new TypeError(`VTTCue constructor: At least 3 arguments required, but only ${arguments.length} passed`);
      super(K.KEY, { start: time('VTTCue', start), end: time('VTTCue', end), text: String(text), region: null, vertical: '', snap: true, line: 'auto', lineAlign: 'start', position: 'auto', positionAlign: 'auto', size: 100, align: 'center' });
    }
    getCueAsHTML() { const f = d.createDocumentFragment(), t = d.createElement('div'); t.innerHTML = P(this).text.replace(/<(\/?)(b|i|u|ruby|rt)(?:\.[^>\s]*)?>/g, '<$1$2>').replace(/<\/?(?:c|v|lang|\d)[^>]*>/g, ''); while (t.firstChild) f.appendChild(t.firstChild); return f; }
  }
  const FIELDS = { region: 0, vertical: ['', 'rl', 'lr'], line: 0, lineAlign: ['start', 'center', 'end'], position: 0, positionAlign: ['line-left', 'center', 'line-right', 'auto'], size: 0, align: ['start', 'center', 'end', 'left', 'right'], text: 0 };
  for (const k of Object.keys(FIELDS)) K.mix(VTTCue.prototype, { get [k]() { return P(this)[k]; }, set [k](v) { if (FIELDS[k] && !FIELDS[k].includes(String(v))) return; P(this)[k] = k === 'text' ? String(v) : v; } });
  K.mix(VTTCue.prototype, { get snapToLines() { return P(this).snap; }, set snapToLines(v) { P(this).snap = !!v; } }); K.expose(VTTCue);
  class VTTRegion { constructor() { V.set(this, { id: '', width: 100, lines: 3, regionAnchorX: 0, regionAnchorY: 100, viewportAnchorX: 0, viewportAnchorY: 100, scroll: '' }); } }
  for (const k of ['id', 'width', 'lines', 'regionAnchorX', 'regionAnchorY', 'viewportAnchorX', 'viewportAnchorY', 'scroll']) K.mix(VTTRegion.prototype, { get [k]() { return P(this)[k]; }, set [k](v) { P(this)[k] = v; } });
  K.expose(VTTRegion);

  /* ---- lists: own indices over a live source ---- */
  function listClass(name, base, extra) {
    const C = { [name]: class extends base { constructor(k) { K.guard(k); super(); } get length() { return P(this).read().length; } } }[name];
    K.mix(C.prototype, Object.assign(extra || {}, { *[Symbol.iterator]() { yield* P(this).read(); } })); K.expose(C); return C;
  }
  function list(C, read) {
    const o = new C(K.KEY), at = k => typeof k === 'string' && /^(0|[1-9]\d{0,8})$/.test(k); V.set(o, { read });
    const px = new Proxy(o, {
      get: (t, k, r) => at(k) ? read()[k] : Reflect.get(t, k, r === px ? t : r) instanceof Function ? Reflect.get(t, k, t) : Reflect.get(t, k, t),
      has: (t, k) => at(k) ? +k < read().length : k in t,
      ownKeys: t => read().map((_, i) => String(i)).concat(Reflect.ownKeys(t)),
      getOwnPropertyDescriptor: (t, k) => at(k) ? (+k < read().length ? { value: read()[k], enumerable: true, configurable: true, writable: false } : undefined) : Reflect.getOwnPropertyDescriptor(t, k)
    });
    V.set(px, { read }); return px;
  }
  class Empty {}
  const byId = { getCueById(id) { return P(this).read().find(c => c.id === String(id)) || null; } };
  const CueList = listClass('TextTrackCueList', Empty, byId);
  const TrackList = listClass('TextTrackList', g.EventTarget, { getTrackById(id) { return P(this).read().find(t => t.id === String(id)) || null; } });
  K.handlers(TrackList.prototype, 'change addtrack removetrack');

  /* ---- tracks ---- */
  const KINDS = ['subtitles', 'captions', 'descriptions', 'chapters', 'metadata'];
  class TextTrack extends g.EventTarget {
    constructor(k, s) { K.guard(k); super(); V.set(this, Object.assign({ mode: 'disabled', cues: [], owner: null, el: null }, s)); }
    get kind() { const e = P(this).el, v = e ? e.kind : P(this).kind; return v; } get label() { return P(this).el ? P(this).el.label : P(this).label; }
    get language() { return P(this).el ? P(this).el.srclang : P(this).lang; } get id() { return P(this).el ? P(this).el.id : ''; } get inBandMetadataTrackDispatchType() { return ''; }
    get mode() { return P(this).mode; }
    set mode(v) { v = String(v); const s = P(this); if (!['disabled', 'hidden', 'showing'].includes(v) || v === s.mode) return; s.mode = v; if (s.el && v !== 'disabled') load(s.el); const l = s.owner && lists.get(s.owner); if (l) K.later(() => l.dispatchEvent(new g.Event('change'))); }
    get cues() { const s = P(this); return s.mode === 'disabled' ? null : s.list || (s.list = list(CueList, () => s.cues)); }
    get activeCues() { const s = P(this); return s.mode === 'disabled' ? null : s.active || (s.active = list(CueList, () => { const t = s.owner ? s.owner.currentTime : -1; return s.cues.filter(c => c.startTime <= t && t < c.endTime); })); }
    addCue(c) { if (!(c instanceof TextTrackCue)) throw new TypeError('TextTrack.addCue: Argument 1 does not implement interface TextTrackCue.'); const s = P(this); if (c.track) c.track.removeCue(c); P(c).track = this; let i = s.cues.length; while (i > 0 && s.cues[i - 1].startTime > c.startTime) i--; if (s.cues.length < 100000) s.cues.splice(i, 0, c); watch(this); }
    removeCue(c) { const s = P(this), i = s.cues.indexOf(c); if (i < 0) throw K.err('NotFoundError', 'Node was not found'); s.cues.splice(i, 1); P(c).track = null; }
  }
  K.handlers(TextTrack.prototype, 'cuechange'); K.expose(TextTrack);

  /* cuechange, enter and exit follow the media's own timeupdate. */
  function watch(t) {
    const s = P(t); if (s.watched || !s.owner) return; s.watched = true; let on = [];
    s.owner.addEventListener('timeupdate', () => {
      if (s.mode === 'disabled') return; const now = s.owner.currentTime, next = s.cues.filter(c => c.startTime <= now && now < c.endTime);
      if (next.length === on.length && next.every((c, i) => c === on[i])) return;
      const was = on; on = next; for (const c of was) if (!next.includes(c)) c.dispatchEvent(new g.Event('exit')); for (const c of next) if (!was.includes(c)) c.dispatchEvent(new g.Event('enter'));
      t.dispatchEvent(new g.Event('cuechange')); if (s.el) s.el.dispatchEvent(new g.Event('cuechange'));
    });
  }
  const lists = new WeakMap(), added = new WeakMap(), own = new WeakMap();
  const trackOf = e => { let t = own.get(e); if (!t) own.set(e, t = new TextTrack(K.KEY, { el: e })); const p = e.parentNode; P(t).owner = p && /^(video|audio)$/.test(p.localName) ? p : null; return t; };
  const tracksOf = m => Array.from(m.children).filter(c => c.localName === 'track').map(trackOf).concat(added.get(m) || []);
  K.mix(media, {
    get textTracks() { let l = lists.get(this); if (!l) lists.set(this, l = list(TrackList, () => tracksOf(this))); return l; },
    addTextTrack(kind, label, lang) {
      kind = String(kind); if (!KINDS.includes(kind)) throw new TypeError(`HTMLMediaElement.addTextTrack: '${kind}' (value of argument 1) is not a valid value for enumeration TextTrackKind.`);
      const t = new TextTrack(K.KEY, { kind, label: label === undefined ? '' : String(label), lang: lang === undefined ? '' : String(lang), mode: 'hidden', owner: this }), l = this.textTracks;
      added.set(this, (added.get(this) || []).concat(t)); K.later(() => { const e = new g.Event('addtrack'); Object.defineProperty(e, 'track', { value: t, enumerable: true }); l.dispatchEvent(e); }); return t;
    }
  });

  /* ---- <track> and its file ---- */
  const state = new WeakMap(), SEC = /^(?:(\d+):)?(\d\d):(\d\d)[.,](\d{3})$/;
  const secs = v => { const m = SEC.exec(v); return m ? (+m[1] || 0) * 3600 + +m[2] * 60 + +m[3] + +m[4] / 1000 : null; };
  function parse(text) {
    const out = [], blocks = text.replace(/^\ufeff/, '').replace(/\r\n?/g, '\n').split(/\n{2,}/); if (!/^WEBVTT(?:[ \t\n]|$)/.test(blocks[0])) return null;
    for (const b of blocks.slice(1)) {
      const l = b.split('\n').filter((x, i, a) => x !== '' || i < a.length - 1), i = l[0] && l[0].includes('-->') ? 0 : 1, m = /^\s*(\S+)\s+-->\s+(\S+)(.*)$/.exec(l[i] || ''); if (!m) continue;
      const a = secs(m[1]), z = secs(m[2]); if (a === null || z === null || out.length >= 100000) continue;
      const c = new VTTCue(a, z, l.slice(i + 1).join('\n')); if (i === 1) c.id = l[0];
      for (const w of m[3].trim().split(/\s+/)) { const [k, v] = w.split(':'); if (k === 'align') c.align = v; else if (k === 'size') c.size = parseFloat(v) || 100; else if (k === 'position') c.position = parseFloat(v); else if (k === 'vertical') c.vertical = v; else if (k === 'line') { c.snapToLines = !/%/.test(v); c.line = parseFloat(v); } }
      out.push(c);
    }
    return out;
  }
  function load(e) {
    const src = e.src; if (!src || state.get(e) || typeof g.fetch !== 'function') return; state.set(e, 1);
    g.fetch(src).then(r => { if (!r.ok) throw 0; return r.text(); }).then(x => { const c = parse(x); if (!c) throw 0; for (const q of c) trackOf(e).addCue(q); state.set(e, 2); e.dispatchEvent(new g.Event('load')); }).catch(() => { state.set(e, 3); e.dispatchEvent(new g.Event('error')); });
  }
  if (track) {
    for (const k of ['label', 'srclang']) K.fill(track, { get [k]() { return this.getAttribute(k) || ''; }, set [k](v) { this.setAttribute(k, String(v)); } });
    K.mix(track, {
      get track() { return trackOf(this); }, get readyState() { return state.get(this) || 0; },
      get kind() { const v = this.getAttribute('kind'); return v === null ? 'subtitles' : KINDS.includes(K.lc(v)) ? K.lc(v) : 'metadata'; }, set kind(v) { this.setAttribute('kind', String(v)); },
      get src() { const v = this.getAttribute('src'); if (!v) return ''; try { return new g.URL(v, d.baseURI).href; } catch (e) { return v; } }, set src(v) { state.delete(this); this.setAttribute('src', String(v)); },
      get default() { return this.hasAttribute('default'); }, set default(v) { if (v) this.setAttribute('default', ''); else this.removeAttribute('default'); }
    });
    if (g.HTMLTrackElement) K.constants(g.HTMLTrackElement, { NONE: 0, LOADING: 1, LOADED: 2, ERROR: 3 });
  }

  /* ---- Media Session's description of what plays ---- */
  class MediaMetadata {
    constructor(o) { o = o || {}; V.set(this, { title: '', artist: '', album: '', artwork: [] }); for (const k of ['title', 'artist', 'album', 'artwork']) if (o[k] !== undefined) this[k] = o[k]; }
    get artwork() { return P(this).artwork; }
    set artwork(v) { P(this).artwork = Object.freeze(Array.from(v, a => { let src; try { src = new g.URL(a.src, d.baseURI).href; } catch (e) { throw new TypeError(`MediaMetadata: ${a && a.src} is not a valid URL.`); } return Object.freeze({ sizes: String(a.sizes || ''), src, type: String(a.type || '') }); })); }
  }
  for (const k of ['title', 'artist', 'album']) K.mix(MediaMetadata.prototype, { get [k]() { return P(this)[k]; }, set [k](v) { P(this)[k] = String(v); } });
  K.expose(MediaMetadata);

  /* ---- events ---- */
  class AnimationPlaybackEvent extends g.Event {
    constructor(type, o) { super(type, o); o = o || {}; V.set(this, { c: o.currentTime === undefined ? null : o.currentTime, t: o.timelineTime === undefined ? null : o.timelineTime }); }
    get currentTime() { return P(this).c; } get timelineTime() { return P(this).t; }
  }
  if (typeof g.AnimationPlaybackEvent !== 'function') K.expose(AnimationPlaybackEvent);

  /* ---- the collections of form controls ---- */
  const nodes = a => g.__nodeList ? g.__nodeList(a) : a;
  for (const n of ['Input', 'Button', 'Select', 'TextArea', 'Output', 'Meter', 'Progress']) {
    const p = K.proto(`HTML${n}Element`), q = p && Object.getOwnPropertyDescriptor(p, 'labels'); if (!q || !q.get) continue;
    K.mix(p, { get labels() { return n === 'Input' && K.lc(this.type) === 'hidden' ? null : nodes(Array.from(q.get.call(this))); } });
  }
  const sp = K.proto('HTMLSelectElement'), so = sp && Object.getOwnPropertyDescriptor(sp, 'selectedOptions');
  if (so && so.get && typeof g.__liveColl === 'function') { const kept = new WeakMap(); K.mix(sp, { get selectedOptions() { let c = kept.get(this); if (!c) kept.set(this, c = g.__liveColl(() => Array.from(so.get.call(this)))); return c; } }); }

  /* form.elements (HTML 2.4.2.2): a live collection whose names answer one control, or a RadioNodeList of several. */
  const fp = K.proto('HTMLFormElement'), fe = fp && Object.getOwnPropertyDescriptor(fp, 'elements'), RL = K.proto('RadioNodeList');
  if (fe && fe.get && RL && typeof g.__liveColl === 'function') {
    K.mix(RL, {
      get value() { for (const e of Array.from(this)) if (e.type === 'radio' && e.checked) return e.value; return ''; },
      set value(v) { for (const e of Array.from(this)) if (e.type === 'radio' && e.value === String(v)) { e.checked = true; return; } }
    });
    if (typeof g.HTMLFormControlsCollection !== 'function') K.expose({ HTMLFormControlsCollection: class { constructor() { K.guard(); } } }.HTMLFormControlsCollection);
    const CP = g.HTMLFormControlsCollection.prototype, kept = new WeakMap(); if (Object.getPrototypeOf(CP) !== g.HTMLCollection.prototype) Object.setPrototypeOf(CP, g.HTMLCollection.prototype);
    const named = (c, n) => { if (n === '') return null; const l = Array.from(c).filter(e => e.id === n || e.getAttribute('name') === n); if (l.length < 2) return l[0] || null; const r = nodes(l); Object.setPrototypeOf(r, RL); return r; };
    K.mix(CP, { namedItem(n) { return named(this, String(n)); } });
    K.mix(fp, { get elements() {
      let px = kept.get(this); if (px) return px;
      const c = g.__liveColl(() => Array.from(fe.get.call(this)));
      px = new Proxy(c, {
        get: (t, k) => { if (typeof k === 'string' && k !== 'constructor' && !/^\d+$/.test(k)) { if (k === 'namedItem') return CP.namedItem; if (k in CP) return Reflect.get(t, k, t); return named(t, k) || undefined; } return k === Symbol.toStringTag ? 'HTMLFormControlsCollection' : Reflect.get(t, k, t); },
        getPrototypeOf: () => CP
      });
      kept.set(this, px); return px;
    } });
  }
})(globalThis);
