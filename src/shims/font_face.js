/* CSS Font Loading 3: FontFace and document.fonts. A face added to the set is an @font-face rule of
 * the page like any other: the cascade sees it through the adopted sheets (js_adopt.c) and the parent
 * downloads it through its own gate (spec/webfont.md). No local font is ever listed. */
(function (g) {
  'use strict';
  const K = g.__kit, d = g.document;
  if (!d) return;
  const V = new WeakMap(), of = f => { const s = V.get(f); if (!s) throw new TypeError('Illegal invocation'); return s; };
  const MAX_BYTES = 1048576, FORMATS = /^(woff2?|truetype|opentype|collection)(-variations)?$/i;
  const DESC = { style: 'font-style', weight: 'font-weight', stretch: 'font-stretch', unicodeRange: 'unicode-range',
    featureSettings: 'font-feature-settings', display: 'font-display' };
  const INIT = { style: 'normal', weight: 'normal', stretch: 'normal', unicodeRange: 'U+0-10FFFF', variant: 'normal',
    featureSettings: 'normal', variationSettings: 'normal', display: 'auto', ascentOverride: 'normal',
    descentOverride: 'normal', lineGapOverride: 'normal', sizeAdjust: '100%' };

  /* One descriptor's value, or a SyntaxError: nothing in it may end the rule it is written into. */
  function clean(v) {
    v = String(v);
    if (/[{};@]|\/\*|[\r\n\f\0]/.test(v)) throw K.err('SyntaxError', 'An invalid or illegal string was specified');
    return v;
  }
  function source(v) {
    let bare = v.replace(/"[^"\\{}\r\n]*"|'[^'\\{}\r\n]*'|url\([^)"'\\{}\s]*\)/g, '""');
    if (/[{};@\\]|\/\*/.test(bare) || !/\b(url|local)\s*\(/i.test(v)) throw K.err('SyntaxError', 'An invalid or illegal string was specified');
    return v;
  }
  function urls(src) {
    const out = [], re = /(url|local)\(\s*(?:"([^"]*)"|'([^']*)'|([^)\s"']*))\s*\)(?:\s*format\(\s*["']?([^"')]*)["']?\s*\))?/gi;
    for (let m; (m = re.exec(src));) if (!m[5] || FORMATS.test(m[5].trim())) out.push({ local: m[1].toLowerCase() === 'local', url: m[2] || m[3] || m[4] || '' });
    return out;
  }
  function embedded(b) {
    const u = b instanceof ArrayBuffer ? new Uint8Array(b) : new Uint8Array(b.buffer, b.byteOffset, b.byteLength);
    const t = u.length > 4 ? String.fromCharCode(u[0], u[1], u[2], u[3]) : '';
    if (u.length > MAX_BYTES || !/^(wOF[F2]|OTTO|true|\0\x01\0\0)$/.test(t)) return null;
    let s = '';
    for (let i = 0; i < u.length; i += 8192) s += String.fromCharCode.apply(null, u.subarray(i, i + 8192));
    const kind = t === 'wOF2' ? 'woff2' : t === 'wOFF' ? 'woff' : t === 'OTTO' ? 'opentype' : 'truetype';
    return 'url("data:font/' + kind + ';base64,' + g.btoa(s) + '") format("' + kind + '")';
  }

  class FontFace {
    constructor(family, src, desc) {
      if (arguments.length < 2) throw new TypeError('FontFace constructor: At least 2 arguments required, but only ' + arguments.length + ' passed');
      const s = { family: String(family), d: Object.assign({}, INIT), status: 'unloaded', src: null, sent: false };
      V.set(this, s);
      s.loaded = new Promise((ok, no) => { s.ok = ok; s.no = no; });
      s.loaded.catch(() => {});
      try {
        for (const k of Object.keys(INIT)) if (desc && desc[k] !== undefined) s.d[k] = clean(desc[k]);
        if (src instanceof ArrayBuffer || ArrayBuffer.isView(src)) {
          s.src = embedded(src);
          s.data = true;
          if (s.src === null) throw K.err('SyntaxError', 'The font data is not valid');
          settle(this, s, true);
        } else s.src = source(String(src));
      } catch (e) { settle(this, s, false, e); }
    }
    get family() { return of(this).family; }
    set family(v) { of(this).family = String(v); touch(); }
    get status() { return of(this).status; }
    get loaded() { return of(this).loaded; }
    load() {
      const s = of(this);
      if (s.status !== 'unloaded') return s.loaded;
      s.status = 'loading';
      SET.loading(this);
      (async () => {
        for (const u of urls(s.src)) {
          if (u.local) return true;
          if (/^data:/i.test(u.url)) return true;
          try { const r = await g.fetch(new g.URL(u.url, d.baseURI).href); if (r.ok) { await r.arrayBuffer(); return true; } } catch (e) { /* the next source */ }
        }
        return false;
      })().then(ok => settle(this, s, ok));
      return s.loaded;
    }
  }
  for (const k of Object.keys(INIT)) K.mix(FontFace.prototype, {
    get [k]() { return of(this).d[k]; },
    set [k](v) { of(this).d[k] = clean(v); touch(); }
  });
  function settle(f, s, ok, e) {
    s.status = ok ? 'loaded' : 'error';
    if (ok) s.ok(f); else s.no(e || K.err('NetworkError', 'A network error occurred.'));
    SET.settled(f, ok);
  }
  function rule(f) {
    const s = of(f);
    if (s.src === null) return '';
    let t = '@font-face{font-family:"' + s.family.trim().replace(/^(["'])(.*)\1$/, '$2').replace(/[\\"\r\n\f\0{}]/g, '') + '";src:' + s.src;
    for (const k of Object.keys(DESC)) if (s.d[k] !== INIT[k]) t += ';' + DESC[k] + ':' + s.d[k];
    return t + '}';
  }

  /* ---- the set ---- */
  const faces = new Set(), busy = new Set();
  let css = '', stale = false, ready, open, bad = [], good = [];
  const reset = () => { ready = new Promise(r => { open = r; }); };
  function touch() { stale = true; }
  reset();
  class FontFaceSet extends g.EventTarget {
    constructor(k) { K.guard(k); super(); }
    add(f) {
      const s = of(f);
      if (faces.has(f)) return this;
      faces.add(f);
      touch();
      /* Its bytes travel once, on their own: the sheet only needs the family (js_adopt.c). */
      if (s.data && s.src !== null && !s.sent && Array.isArray(g.__wsOps)) { s.sent = true; g.__wsOps.push([20, 0, rule(f)]); }
      if (s.status === 'unloaded') f.load().catch(() => {});
      else if (s.status === 'loading') SET.loading(f);
      return this;
    }
    delete(f) { const had = faces.delete(f); if (had) touch(); return had; }
    clear() { if (faces.size) touch(); faces.clear(); }
    has(f) { return faces.has(f); }
    get size() { return faces.size; }
    entries() { return faces.entries(); }
    keys() { return faces.keys(); }
    values() { return faces.values(); }
    forEach(fn, self) { faces.forEach(f => fn.call(self, f, f, this)); }
    [Symbol.iterator]() { return faces.values(); }
    get ready() { return ready; }
    get status() { return busy.size ? 'loading' : 'loaded'; }
    check(font) { return named(font).every(f => f.status === 'loaded'); }
    load(font) { try { return Promise.all(named(font).map(f => f.load())); } catch (e) { return Promise.reject(e); } }
  }
  /* The faces of the set a `font` shorthand names. */
  function named(font) {
    const m = /(?:^|\s)[\d.]+(?:[a-z]+|%)(?:\s*\/\s*\S+)?\s+(\S.*)$/i.exec(String(font));
    if (!m) throw K.err('SyntaxError', 'Invalid font shorthand');
    const want = m[1].split(',').map(x => x.trim().replace(/^["']|["']$/g, '').toLowerCase());
    return [...faces].filter(f => want.includes(f.family.replace(/^["']|["']$/g, '').toLowerCase()));
  }
  const fonts = new FontFaceSet(K.KEY);
  const fire = (type, list) => fonts.dispatchEvent(new g.FontFaceSetLoadEvent(type, { fontfaces: list }));
  const SET = {
    loading(f) {
      if (!faces.has(f) || busy.has(f)) return;
      busy.add(f);
      if (busy.size === 1) { reset(); fire('loading', [f]); }
    },
    settled(f, ok) {
      if (!busy.delete(f)) return;
      (ok ? good : bad).push(f);
      if (busy.size) return;
      const a = good, b = bad;
      good = []; bad = [];
      open(fonts);
      fire('loadingdone', a);
      if (b.length) fire('loadingerror', b);
    }
  };
  open(fonts);
  K.handlers(FontFaceSet.prototype, 'loading loadingdone loadingerror');
  K.expose(FontFace);
  K.expose(FontFaceSet);
  Object.defineProperty(d, 'fonts', { value: fonts, configurable: true, enumerable: true });
  /* The rules of the set as text; a face given as bytes only names its family here. */
  Object.defineProperty(g, '__faceCss', { configurable: true, value() {
    if (stale) {
      stale = false;
      css = [...faces].map(f => (of(f).data && of(f).src ? '@font-face{font-family:"' + of(f).family.replace(/[\\"\r\n\f\0{}]/g, '') + '";src:url(data:,)}' : rule(f))).join('\n');
    }
    return css;
  } });
})(globalThis);
