/* Members of the DOM interfaces that have no home of their own (spec/js_web.md 12). Nothing here may touch an
 * element while it installs: the page is not parsed yet, and a wrapper made now would answer for its nodes. */
(function (g) {
  'use strict';
  const K = g.__kit, d = g.document, P = K.proto, V = new WeakMap();
  const num = (v, or) => { v = parseFloat(v); return isFinite(v) ? v : or; };
  const attr = (e, n, or) => num(e.getAttribute(n), or);
  const setNum = (e, n, v) => { v = +v; if (!isFinite(v)) throw new TypeError('Value being assigned is not a finite floating-point value.'); e.setAttribute(n, String(v)); };
  const list = (e, sel) => e.querySelectorAll(sel);

  /* ---- controls ---- */
  const M = {
    get min() { return attr(this, 'min', 0); }, set min(v) { setNum(this, 'min', v); },
    get max() { return Math.max(attr(this, 'max', 1), this.min); }, set max(v) { setNum(this, 'max', v); },
    get value() { return Math.min(Math.max(attr(this, 'value', 0), this.min), this.max); }, set value(v) { setNum(this, 'value', v); },
    get low() { return Math.min(Math.max(attr(this, 'low', this.min), this.min), this.max); }, set low(v) { setNum(this, 'low', v); },
    get high() { return Math.min(Math.max(attr(this, 'high', this.max), this.low), this.max); }, set high(v) { setNum(this, 'high', v); },
    get optimum() { return Math.min(Math.max(attr(this, 'optimum', (this.min + this.max) / 2), this.min), this.max); }, set optimum(v) { setNum(this, 'optimum', v); }
  };
  K.mix(P('HTMLMeterElement'), M);
  K.fill(P('HTMLProgressElement'), { get position() { return this.hasAttribute('value') ? Math.min(Math.max(attr(this, 'value', 0), 0) / this.max, 1) : -1; } });
  K.fill(P('HTMLDataListElement'), { get options() { return list(this, 'option'); } });
  K.fill(P('HTMLMapElement'), { get areas() { return list(this, 'area'); } });
  K.fill(P('HTMLLegendElement'), { get form() { const f = this.parentNode; return f && String(f.localName) === 'fieldset' ? f.closest('form') : null; } });
  for (const n of ['width', 'height']) K.fill(P('HTMLSourceElement'), { get [n]() { return Math.max(parseInt(this.getAttribute(n), 10) || 0, 0); }, set [n](v) { this.setAttribute(n, String(v >>> 0)); } });
  if (g.HTMLScriptElement) K.mix(g.HTMLScriptElement, { supports(t) { return ['classic', 'module', 'importmap'].includes(String(t)); } });
  K.fill(P('HTMLImageElement'), { get x() { return Math.round(this.getBoundingClientRect().left + (g.scrollX || 0)); }, get y() { return Math.round(this.getBoundingClientRect().top + (g.scrollY || 0)); } });
  for (const n of ['HTMLAnchorElement', 'HTMLAreaElement']) for (const k of ['username', 'password'])
    K.fill(P(n), { get [k]() { try { return new g.URL(this.href)[k]; } catch (e) { return ''; } }, set [k](v) { try { const u = new g.URL(this.href); u[k] = v; this.href = u.href; } catch (e) { /* no URL to change */ } } });

  /* ---- media ---- */
  class VideoPlaybackQuality {
    constructor(k, t, n) { K.guard(k); V.set(this, { t, n }); }
    get creationTime() { return V.get(this).t; } get totalVideoFrames() { return V.get(this).n; } get droppedVideoFrames() { return 0; } get corruptedVideoFrames() { return 0; }
  }
  K.expose(VideoPlaybackQuality);
  const FPS = 30;     /* no frame count reaches the page: the played time at a nominal rate */
  K.fill(P('HTMLVideoElement'), { getVideoPlaybackQuality() { return new VideoPlaybackQuality(K.KEY, g.performance.now(), Math.floor((+this.currentTime || 0) * FPS)); } });
  const pitch = new WeakMap();
  K.fill(P('HTMLMediaElement'), {
    fastSeek(t) { if (!arguments.length) throw new TypeError('HTMLMediaElement.fastSeek: At least 1 argument required, but only 0 passed'); this.currentTime = +t; },
    get defaultMuted() { return this.hasAttribute('muted'); }, set defaultMuted(v) { this.toggleAttribute('muted', !!v); },
    get preservesPitch() { return pitch.get(this) !== false; }, set preservesPitch(v) { pitch.set(this, !!v); },
    get mediaKeys() { return null; }
  });

  /* ---- documents ---- */
  if (d && !d.caretRangeFromPoint) K.mix(P('Document'), {
    caretRangeFromPoint(x, y) {
      const e = d.elementFromPoint(+x || 0, +y || 0); if (!e) return null;
      const r = d.createRange(); r.setStart(e, 0); r.collapse(true); return r;
    }
  });
  K.fill(P('Document'), {
    replaceChildren(...n) { const f = d.createDocumentFragment(); f.append(...n); for (const c of Array.from(this.childNodes)) this.removeChild(c); this.appendChild(f); },
    moveBefore(n, r) { this.insertBefore(n, r); }, clear() {}
  });
  for (const [k, a] of Object.entries({ bgColor: 'bgcolor', fgColor: 'text', linkColor: 'link', vlinkColor: 'vlink', alinkColor: 'alink' }))
    K.fill(P('Document'), { get [k]() { return this.body ? this.body.getAttribute(a) || '' : ''; }, set [k](v) { if (this.body) this.body.setAttribute(a, v === null ? '' : String(v)); } });

  /* ---- geometry ---- */
  const at = new WeakMap();
  const point = o => { o = o || {}; return [o.x, o.y, o.z, o.w]; };
  class DOMPointReadOnly {
    constructor(x = 0, y = 0, z = 0, w = 1) { at.set(this, { x: +x, y: +y, z: +z, w: +w }); }
    static fromPoint(o) { return new this(...point(o)); }
    matrixTransform(m) { return g.DOMMatrix.fromMatrix(m).transformPoint(this); }
    toJSON() { const { x, y, z, w } = this; return { x, y, z, w }; }
  }
  class DOMPoint extends DOMPointReadOnly {}
  for (const k of ['x', 'y', 'z', 'w']) {
    K.mix(DOMPointReadOnly.prototype, { get [k]() { return at.get(this)[k]; } });
    K.mix(DOMPoint.prototype, { get [k]() { return at.get(this)[k]; }, set [k](v) { at.get(this)[k] = +v; } });
  }
  K.expose(DOMPointReadOnly); K.expose(DOMPoint);

  const RL = P('DOMRectList');
  if (RL) {
    K.mix(RL, { item(i) { return this[i >>> 0] || null; }, get length() { return V.get(this); }, [Symbol.iterator]: Array.prototype[Symbol.iterator] });
    const make = a => { const l = Object.create(RL); a.forEach((r, i) => Object.defineProperty(l, i, { value: r, enumerable: true, configurable: true })); V.set(l, a.length); return l; };
    Object.defineProperty(g, '__rectList', { value: make, configurable: true });
    const T = P('Range'), rects = T && T.getClientRects;
    if (rects) K.mix(T, { getClientRects() { return make(rects.call(this)); } });
  }

  /* ---- ARIA ---- */
  const ARIA = 'Atomic AutoComplete BrailleLabel BrailleRoleDescription Busy Checked ColCount ColIndex ColIndexText ColSpan Current Description Disabled Expanded HasPopup Hidden Invalid KeyShortcuts Label Level Live Modal MultiLine MultiSelectable Orientation Placeholder PosInSet Pressed ReadOnly Relevant Required RoleDescription RowCount RowIndex RowIndexText RowSpan Selected SetSize Sort ValueMax ValueMin ValueNow ValueText';
  const state = new WeakMap(), of = o => { let s = state.get(o); if (!s) state.set(o, s = Object.create(null)); return s; };
  for (const n of ['role'].concat(ARIA.split(' ').map(a => 'aria' + a)))
    K.fill(P('ElementInternals'), { get [n]() { const v = of(this)[n]; return v === undefined ? null : v; }, set [n](v) { of(this)[n] = v === null ? null : String(v); } });
  /* An element reference beats the ids of the content attribute while that attribute is empty. */
  const REFS = { ActiveDescendant: 0, Controls: 1, DescribedBy: 1, Details: 1, ErrorMessage: 1, FlowTo: 1, LabelledBy: 1, Owns: 1 };
  for (const a of Object.keys(REFS)) {
    const many = REFS[a], prop = 'aria' + a + 'Element' + (many ? 's' : ''), at = 'aria-' + a.toLowerCase();
    K.fill(P('Element'), {
      get [prop]() {
        const v = this.getAttribute(at), kept = of(this)[prop];
        if (v === null) return null;
        if (v === '' && kept) return many ? kept.slice() : kept;
        const found = v.split(/\s+/).filter(Boolean).map(i => d.getElementById(i)).filter(Boolean);
        return many ? found : found[0] || null;
      },
      set [prop](v) {
        if (v === null || v === undefined) { delete of(this)[prop]; this.removeAttribute(at); return; }
        const items = many ? Array.from(v) : [v];
        if (!items.every(e => e instanceof g.Element)) throw new TypeError('Element.' + prop + ' setter: Value being assigned does not implement interface Element.');
        this.setAttribute(at, ''); of(this)[prop] = many ? items : v;
      }
    });
  }

  /* ---- names (js_named): 0 the document's, 1 a form's fields, 2 the window's ---- */
  g.__namedMake = function () {
    const count = __dom.mutations, WIN = 'embed,form,iframe,img,object';
    let at = -1, names = null;
    function read() {
      if (at === count()) return names;
      at = count(); names = new Map();
      for (const e of d.querySelectorAll(WIN)) for (const n of [e.getAttribute('name'), String(e.localName) === 'object' ? e.getAttribute('id') : null])
        if (n) { const l = names.get(n); if (l) l.push(e); else names.set(n, [e]); }
      return names;
    }
    return function (what, o, name) {
      if (what === 1) { const l = o.elements; return l ? l[name] : undefined; }
      const l = name ? read().get(name) : undefined;
      if (!l) return undefined;
      if (l.length > 1) return g.__nodeList(l);
      return String(l[0].localName) === 'iframe' ? l[0].contentWindow : l[0];
    };
  };
})(globalThis);
