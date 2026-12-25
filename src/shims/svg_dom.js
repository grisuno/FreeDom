/* SVG 2 DOM (spec/js_web.md 5): interfaces per tag, lengths, transforms, points, path geometry and the
 * matrices between an element and the screen, computed from the attributes. */
(function (g) {
  'use strict';
  const K = g.__kit, d = g.document, SR = g.__svgRootProto;
  if (!SR || typeof g.SVGElement !== 'function') return;
  const NAMES = 'A Animate AnimateMotion AnimateTransform Circle ClipPath Defs Desc Ellipse Filter ForeignObject G Image Line LinearGradient Marker Mask Metadata MPath Path Pattern Polygon Polyline RadialGradient Rect Script Set Stop Style Switch Symbol Text TextPath Title TSpan Use View FEBlend FEColorMatrix FEComponentTransfer FEComposite FEConvolveMatrix FEDiffuseLighting FEDisplacementMap FEDistantLight FEDropShadow FEFlood FEFuncA FEFuncB FEFuncG FEFuncR FEGaussianBlur FEImage FEMerge FEMergeNode FEMorphology FEOffset FEPointLight FESpecularLighting FESpotLight FETile FETurbulence'.split(' ');
  const PLAIN = /^(Desc|Metadata|Title|Script|Style|Stop|Filter|LinearGradient|RadialGradient|Pattern|Marker|Mask|ClipPath|Animate|AnimateMotion|AnimateTransform|Set|MPath|View|Symbol|FE)/;
  const iface = n => { const k = 'SVG' + n + 'Element'; if (typeof g[k] !== 'function' || !g[k].prototype) { const F = { [k]: function () { throw new TypeError('Illegal constructor.'); } }[k]; Object.defineProperty(g, k, { value: F, writable: true, configurable: true }); } return g[k].prototype; };
  const base = g.SVGElement.prototype, gfx = iface('Graphics'), geo = iface('Geometry'), root = iface('SVG');
  const link = (p, q) => { if (Object.getPrototypeOf(p) !== q) Object.setPrototypeOf(p, q); };
  link(gfx, base); link(geo, gfx); link(root, gfx);
  const GEO = { circle: 1, ellipse: 1, line: 1, path: 1, polygon: 1, polyline: 1, rect: 1 }, byTag = { svg: root };
  for (const n of NAMES) { const p = iface(n), t = K.lc(n); link(p, GEO[t] ? geo : PLAIN.test(n) ? base : gfx); byTag[t] = p; }
  for (const k of Object.getOwnPropertyNames(SR)) if (k !== 'constructor' && !(k in root)) Object.defineProperty(root, k, Object.getOwnPropertyDescriptor(SR, k));
  g.__svgProtoFor = t => byTag[K.lc(t || '')] || base;

  /* ---- lengths ---- */
  const UNITS = ['', '', '%', 'em', 'ex', 'px', 'cm', 'mm', 'in', 'pt', 'pc'], PX = { '': 1, px: 1, cm: 96 / 2.54, mm: 9.6 / 2.54, in: 96, pt: 4 / 3, pc: 16, em: 16, ex: 8 };
  const owner = new WeakMap();
  const outer = e => { let p = e.parentNode; while (p && p.nodeType === 1) { if (p.localName === 'svg') return p; p = p.parentNode; } return null; };
  function viewport(e) { const s = e.localName === 'svg' && !outer(e) ? null : outer(e); if (!s) { const r = e.getBoundingClientRect(); return [r.width, r.height]; } const v = box(s); return v ? [v[2], v[3]] : [size(s, 'width'), size(s, 'height')]; }
  const parse = v => /^\s*([-+]?(?:\d+\.?\d*|\.\d+)(?:e[-+]?\d+)?)\s*(%|[a-z]*)\s*$/i.exec(v === null ? '' : v);
  function length(e, attr, dim, dflt) {
    const m = parse(e.getAttribute(attr) || dflt); if (!m) return 0;
    if (m[2] === '%') { const v = viewport(e); return +m[1] / 100 * (dim === 'x' ? v[0] : dim === 'y' ? v[1] : Math.sqrt((v[0] * v[0] + v[1] * v[1]) / 2)); }
    return +m[1] * (PX[m[2].toLowerCase()] || 1);
  }
  const size = (s, k) => { const v = s.getAttribute(k); if (v !== null && !/%/.test(v)) return length(s, k, k === 'width' ? 'x' : 'y', '0'); const r = s.getBoundingClientRect(); return r[k]; };
  class SVGLength {
    constructor(k, e, attr, dim, dflt) { K.guard(k); owner.set(this, { e, attr, dim, dflt }); }
    get unitType() { const o = owner.get(this), m = parse(o.e.getAttribute(o.attr) || o.dflt); return m ? m[2] ? UNITS.lastIndexOf(m[2].toLowerCase()) : 1 : 0; }
    get value() { const o = owner.get(this); return length(o.e, o.attr, o.dim, o.dflt); }
    set value(v) { const o = owner.get(this); o.e.setAttribute(o.attr, String(+v)); }
    get valueInSpecifiedUnits() { const o = owner.get(this), m = parse(o.e.getAttribute(o.attr) || o.dflt); return m ? +m[1] : 0; }
    set valueInSpecifiedUnits(v) { const o = owner.get(this), m = parse(o.e.getAttribute(o.attr) || o.dflt); o.e.setAttribute(o.attr, +v + (m ? m[2] : '')); }
    get valueAsString() { const o = owner.get(this); return o.e.getAttribute(o.attr) || o.dflt; }
    set valueAsString(v) { const o = owner.get(this); o.e.setAttribute(o.attr, String(v)); }
    newValueSpecifiedUnits(u, v) { const o = owner.get(this); o.e.setAttribute(o.attr, +v + (UNITS[u] || '')); }
    convertToSpecifiedUnits(u) { const o = owner.get(this), n = UNITS[u] || '', x = this.value; o.e.setAttribute(o.attr, x / (PX[n] || 1) + n); }
  }
  K.constants(SVGLength, { SVG_LENGTHTYPE_UNKNOWN: 0, SVG_LENGTHTYPE_NUMBER: 1, SVG_LENGTHTYPE_PERCENTAGE: 2, SVG_LENGTHTYPE_EMS: 3, SVG_LENGTHTYPE_EXS: 4, SVG_LENGTHTYPE_PX: 5, SVG_LENGTHTYPE_CM: 6, SVG_LENGTHTYPE_MM: 7, SVG_LENGTHTYPE_IN: 8, SVG_LENGTHTYPE_PT: 9, SVG_LENGTHTYPE_PC: 10 });
  const pair = {};
  for (const n of ['Length', 'String', 'Rect', 'TransformList', 'Number', 'Integer', 'Boolean', 'NumberList', 'Angle', 'Enumeration', 'PreserveAspectRatio', 'LengthList']) {
    const c = 'SVGAnimated' + n, C = { [c]: class { constructor(k, get, set) { K.guard(k); owner.set(this, { get, set }); } get baseVal() { return owner.get(this).get(); } set baseVal(v) { const s = owner.get(this).set; if (s) s(v); } get animVal() { return owner.get(this).get(); } } }[c];
    K.expose(C, c); pair[n] = (get, set) => new C(K.KEY, get, set);
  }
  K.expose(SVGLength);
  const cache = new WeakMap();
  const once = (e, k, make) => { let m = cache.get(e); if (!m) cache.set(e, m = {}); return m[k] || (m[k] = make()); };
  const lengths = (p, spec) => { for (const s of spec.split(' ')) { const [k, dim, dflt] = s.split(':'); K.mix(p, { get [k]() { return once(this, k, () => { const l = new SVGLength(K.KEY, this, k, dim, dflt || '0'); return pair.Length(() => l); }); } }); } };
  lengths(root, 'x:x y:y width:x:100% height:y:100%'); lengths(byTag.rect, 'x:x y:y width:x height:y rx:x ry:y'); lengths(byTag.circle, 'cx:x cy:y r:d');
  lengths(byTag.ellipse, 'cx:x cy:y rx:x ry:y'); lengths(byTag.line, 'x1:x y1:y x2:x y2:y'); for (const t of ['image', 'use', 'foreignobject']) lengths(byTag[t], 'x:x y:y width:x height:y');
  lengths(byTag.lineargradient, 'x1:x y1:y x2:x:100% y2:y'); lengths(byTag.radialgradient, 'cx:x:50% cy:y:50% r:d:50% fx:x:50% fy:y:50%'); lengths(byTag.pattern, 'x:x y:y width:x height:y'); lengths(byTag.mask, 'x:x:-10% y:y:-10% width:x:120% height:y:120%');
  K.svg = { byTag, pair, once, lengths, iface, link };   /* svg_attrs.js */
  const text = (k, a) => ({ get [k]() { return once(this, k, () => pair.String(() => { const v = this.getAttribute(a); return v === null ? a === 'href' ? this.getAttribute('xlink:href') || '' : '' : v; }, v => this.setAttribute(a, String(v)))); } });
  K.mix(base, text('className', 'class'));
  for (const t of ['a', 'use', 'image', 'lineargradient', 'radialgradient', 'pattern', 'textpath', 'script', 'mpath', 'feimage']) K.mix(byTag[t], text('href', 'href'));
  K.mix(base, { get ownerSVGElement() { return outer(this); }, get viewportElement() { return outer(this); } });
  class SVGRect { constructor(k, e) { K.guard(k); owner.set(this, e); } }
  ['x', 'y', 'width', 'height'].forEach((k, i) => K.mix(SVGRect.prototype, { get [k]() { const e = owner.get(this), b = box(e); return b ? b[i] : 0; }, set [k](v) { const e = owner.get(this), b = box(e) || [0, 0, 0, 0]; b[i] = +v; e.setAttribute('viewBox', b.join(' ')); } }));
  K.expose(SVGRect);
  function box(e) { const n = String(e.getAttribute('viewBox') || '').trim().split(/[\s,]+/).map(Number); return n.length === 4 && n.every(isFinite) ? n : null; }
  const ALIGN = ['', 'none', 'xminymin', 'xmidymin', 'xmaxymin', 'xminymid', 'xmidymid', 'xmaxymid', 'xminymax', 'xmidymax', 'xmaxymax'];
  function ratio(e) { const p = K.lc(e.getAttribute('preserveAspectRatio') || 'xMidYMid meet').trim().split(/\s+/); return { align: Math.max(0, ALIGN.indexOf(p[0])), slice: p[1] === 'slice' }; }
  class SVGPreserveAspectRatio { constructor(k, e) { K.guard(k); owner.set(this, e); } get align() { return ratio(owner.get(this)).align; } get meetOrSlice() { return ratio(owner.get(this)).slice ? 2 : 1; } }
  K.expose(SVGPreserveAspectRatio);
  for (const t of ['svg', 'symbol', 'pattern', 'marker', 'view']) K.mix(byTag[t], {
    get viewBox() { return once(this, 'viewBox', () => { const r = new SVGRect(K.KEY, this); return pair.Rect(() => r); }); },
    get preserveAspectRatio() { return once(this, 'par', () => { const r = new SVGPreserveAspectRatio(K.KEY, this); return pair.PreserveAspectRatio(() => r); }); }
  });

  /* ---- transforms ---- */
  const M = (a, b, c, e, f, h) => new g.DOMMatrix([a, b, c, e, f, h]), I = () => new g.DOMMatrix();
  const TYPES = { matrix: 1, translate: 2, scale: 3, rotate: 4, skewx: 5, skewy: 6 };
  const tdata = new WeakMap();
  class SVGTransform {
    constructor(k, t, m, a, list) { if (k !== K.KEY) K.guard(k); tdata.set(this, { t, m, a, list: list || null }); }
    get type() { return tdata.get(this).t; } get matrix() { return tdata.get(this).m; } get angle() { return tdata.get(this).a; }
    setMatrix(m) { set(this, 1, new g.DOMMatrix(m), 0); } setTranslate(x, y) { set(this, 2, I().translate(+x, +y), 0); } setScale(x, y) { set(this, 3, I().scale(+x, +y), 0); }
    setRotate(a, x, y) { set(this, 4, I().translate(+x, +y).rotate(+a).translate(-x, -y), +a); } setSkewX(a) { set(this, 5, I().skewX(+a), +a); } setSkewY(a) { set(this, 6, I().skewY(+a), +a); }
  }
  K.constants(SVGTransform, { SVG_TRANSFORM_UNKNOWN: 0, SVG_TRANSFORM_MATRIX: 1, SVG_TRANSFORM_TRANSLATE: 2, SVG_TRANSFORM_SCALE: 3, SVG_TRANSFORM_ROTATE: 4, SVG_TRANSFORM_SKEWX: 5, SVG_TRANSFORM_SKEWY: 6 });
  function set(o, t, m, a) { const s = tdata.get(o); s.t = t; s.m = m; s.a = a; if (s.list) s.list(); }
  function transforms(v) {
    const out = [], re = /([a-z]+)\s*\(([^)]*)\)/gi; let m;
    while ((m = re.exec(v || ''))) {
      const n = m[2].trim().split(/[\s,]+/).map(parseFloat), t = TYPES[m[1].toLowerCase()]; if (!t || !n.every(isFinite)) return [];
      out.push([t, t === 1 ? M(...n) : t === 2 ? I().translate(n[0], n[1] || 0) : t === 3 ? I().scale(n[0], n.length > 1 ? n[1] : n[0]) : t === 4 ? n.length > 2 ? I().translate(n[1], n[2]).rotate(n[0]).translate(-n[1], -n[2]) : I().rotate(n[0]) : t === 5 ? I().skewX(n[0]) : I().skewY(n[0]), t > 3 ? n[0] : 0]);
    }
    return out;
  }
  const str = o => { const s = tdata.get(o), m = s.m; return 'matrix(' + [m.a, m.b, m.c, m.d, m.e, m.f].join(' ') + ')'; };
  class SVGTransformList {
    #e; #attr; #seen = null; #l = [];
    constructor(k, e, attr) { K.guard(k); this.#e = e; this.#attr = attr; }
    #read() { const v = this.#e.getAttribute(this.#attr) || ''; if (v !== this.#seen) { this.#seen = v; this.#l = transforms(v).map(t => new SVGTransform(K.KEY, t[0], t[1], t[2], () => this.#write())); } return this.#l; }
    #write() { const v = this.#l.map(str).join(' '); this.#seen = v; if (v) this.#e.setAttribute(this.#attr, v); else this.#e.removeAttribute(this.#attr); }
    #own(t) { const s = tdata.get(t); return new SVGTransform(K.KEY, s.t, s.m, s.a, () => this.#write()); }
    get numberOfItems() { return this.#read().length; } get length() { return this.#read().length; }
    clear() { this.#read(); this.#l = []; this.#write(); }
    initialize(t) { this.#read(); this.#l = [this.#own(t)]; this.#write(); return this.#l[0]; }
    getItem(i) { const l = this.#read(); if (!(i >= 0 && i < l.length)) throw K.err('IndexSizeError', 'Index or size is negative or greater than the allowed amount'); return l[i]; }
    insertItemBefore(t, i) { const l = this.#read(), o = this.#own(t); l.splice(Math.min(i, l.length), 0, o); this.#write(); return o; }
    replaceItem(t, i) { this.getItem(i); const o = this.#own(t); this.#l[i] = o; this.#write(); return o; }
    removeItem(i) { const o = this.getItem(i); this.#l.splice(i, 1); this.#write(); return o; }
    appendItem(t) { const l = this.#read(), o = this.#own(t); l.push(o); this.#write(); return o; }
    createSVGTransformFromMatrix(m) { return new SVGTransform(K.KEY, 1, new g.DOMMatrix(m), 0); }
    consolidate() { const l = this.#read(); if (!l.length) return null; let m = I(); for (const t of l) m = m.multiply(tdata.get(t).m); this.#l = [new SVGTransform(K.KEY, 1, m, 0, () => this.#write())]; this.#write(); return this.#l[0]; }
    *[Symbol.iterator]() { yield* this.#read(); }
  }
  K.expose(SVGTransform); K.expose(SVGTransformList);
  const tlist = (p, k, attr) => K.mix(p, { get [k]() { return once(this, k, () => { const l = new SVGTransformList(K.KEY, this, attr); return pair.TransformList(() => l); }); } });
  K.svg.transforms = tlist;
  tlist(gfx, 'transform', 'transform'); tlist(byTag.lineargradient, 'gradientTransform', 'gradientTransform'); tlist(byTag.radialgradient, 'gradientTransform', 'gradientTransform'); tlist(byTag.pattern, 'patternTransform', 'patternTransform');
  function own(e) { let m = I(); for (const t of transforms(e.getAttribute('transform'))) m = m.multiply(t[1]); return m; }
  function fit(e) {
    const b = box(e); if (!b || !(b[2] > 0 && b[3] > 0)) return I();
    const w = size(e, 'width'), h = size(e, 'height'), r = ratio(e); let sx = w / b[2], sy = h / b[3], tx = 0, ty = 0;
    if (r.align !== 1) { sx = sy = (r.slice ? Math.max : Math.min)(sx, sy); const a = r.align || 6, ix = (a - 2) % 3, iy = Math.floor((a - 2) / 3); tx = (w - b[2] * sx) * ix / 2; ty = (h - b[3] * sy) * iy / 2; }
    return M(sx, 0, 0, sy, tx - b[0] * sx, ty - b[1] * sy);
  }
  function ctm(e, screen) {
    let m = e.localName === 'svg' ? I() : own(e), p = e;
    if (e.localName === 'svg') { m = fit(e); if (outer(e)) m = I().translate(length(e, 'x', 'x', '0'), length(e, 'y', 'y', '0')).multiply(m); }
    for (;;) {
      if (p.localName === 'svg' && !outer(p)) { if (screen) { const r = p.getBoundingClientRect(); m = I().translate(r.left, r.top).multiply(m); } return m; }
      p = p.parentNode; if (!p || p.nodeType !== 1) return null;
      if (p.localName === 'svg') { m = fit(p).multiply(m); if (outer(p)) m = I().translate(length(p, 'x', 'x', '0'), length(p, 'y', 'y', '0')).multiply(m); if (!screen) return m; } else m = own(p).multiply(m);
    }
  }

  /* ---- geometry ---- */
  const STEPS = 24, MAX_POINTS = 200000;
  function arc(out, x0, y0, rx, ry, phi, large, sweep, x, y) {
    rx = Math.abs(rx); ry = Math.abs(ry); if (!rx || !ry) { out.push([x, y]); return; } if (x0 === x && y0 === y) return;
    const p = phi * Math.PI / 180, c = Math.cos(p), s = Math.sin(p), dx = (x0 - x) / 2, dy = (y0 - y) / 2, X = c * dx + s * dy, Y = -s * dx + c * dy;
    const L = X * X / (rx * rx) + Y * Y / (ry * ry); if (L > 1) { rx *= Math.sqrt(L); ry *= Math.sqrt(L); }
    const k = (large === sweep ? -1 : 1) * Math.sqrt(Math.max(0, (rx * rx * ry * ry - rx * rx * Y * Y - ry * ry * X * X) / (rx * rx * Y * Y + ry * ry * X * X))), cX = k * rx * Y / ry, cY = -k * ry * X / rx;
    const cx = c * cX - s * cY + (x0 + x) / 2, cy = s * cX + c * cY + (y0 + y) / 2, a0 = Math.atan2((Y - cY) / ry, (X - cX) / rx); let da = Math.atan2((-Y - cY) / ry, (-X - cX) / rx) - a0;
    if (sweep && da < 0) da += 2 * Math.PI; else if (!sweep && da > 0) da -= 2 * Math.PI;
    const n = Math.max(8, Math.ceil(Math.abs(da) * 24)); for (let i = 1; i < n; i++) { const a = a0 + da * i / n, u = rx * Math.cos(a), v = ry * Math.sin(a); out.push([cx + c * u - s * v, cy + s * u + c * v]); } out.push([x, y]);
  }
  /* A path as polylines, one per subpath. */
  function flatten(ds) {
    const subs = [], re = /([a-z])|([-+]?(?:\d+\.?\d*|\.\d+)(?:e[-+]?\d+)?)/gi; let cur = null, x = 0, y = 0, sx = 0, sy = 0, cx = 0, cy = 0, prev = '', total = 0;
    const cmds = []; let m, last = null;
    const flat = String(ds || ''); let at = 0;
    while (at < flat.length) {
      const c = flat[at]; if (/[\s,]/.test(c)) { at++; continue; }
      if (/[a-z]/i.test(c)) { last = { c, n: [] }; cmds.push(last); at++; continue; }
      if (!last) break;
      if (/a/i.test(last.c) && (last.n.length % 7 === 3 || last.n.length % 7 === 4)) { if (c !== '0' && c !== '1') break; last.n.push(+c); at++; continue; }
      re.lastIndex = at; m = re.exec(flat); if (!m || m.index !== at || m[2] === undefined) break; last.n.push(+m[2]); at += m[2].length;
    }
    const NEED = { m: 2, l: 2, h: 1, v: 1, c: 6, s: 4, q: 4, t: 2, a: 7, z: 0 };
    const to = (X, Y) => { if (!cur) { cur = [[x, y]]; subs.push(cur); } cur.push([X, Y]); x = X; y = Y; total++; };
    const cubic = (a, b, c, e, X, Y) => { const x0 = x, y0 = y; for (let i = 1; i <= STEPS; i++) { const t = i / STEPS, u = 1 - t; to(u * u * u * x0 + 3 * u * u * t * a + 3 * u * t * t * c + t * t * t * X, u * u * u * y0 + 3 * u * u * t * b + 3 * u * t * t * e + t * t * t * Y); } x = X; y = Y; };
    const quad = (a, b, X, Y) => { const x0 = x, y0 = y; for (let i = 1; i <= STEPS; i++) { const t = i / STEPS, u = 1 - t; to(u * u * x0 + 2 * u * t * a + t * t * X, u * u * y0 + 2 * u * t * b + t * t * Y); } x = X; y = Y; };
    for (const { c, n } of cmds) {
      const l = c.toLowerCase(), rel = c === l, need = NEED[l]; if (need === undefined || (!subs.length && l !== 'm')) break;
      if (l === 'z') { if (cur) cur.push([sx, sy]); x = sx; y = sy; cur = null; prev = l; continue; }
      for (let i = 0; i + need <= n.length && total < MAX_POINTS; i += need) {
        const a = n.slice(i, i + need), ox = rel ? x : 0, oy = rel ? y : 0;
        if (l === 'm') { if (i === 0) { x = sx = a[0] + ox; y = sy = a[1] + oy; cur = [[x, y]]; subs.push(cur); } else to(a[0] + ox, a[1] + oy); }
        else if (l === 'l') to(a[0] + ox, a[1] + oy); else if (l === 'h') to(a[0] + ox, y); else if (l === 'v') to(x, a[0] + oy);
        else if (l === 'c') { cx = a[2] + ox; cy = a[3] + oy; cubic(a[0] + ox, a[1] + oy, cx, cy, a[4] + ox, a[5] + oy); }
        else if (l === 's') { const p = prev === 'c' || prev === 's', X = p ? 2 * x - cx : x, Y = p ? 2 * y - cy : y; cx = a[0] + ox; cy = a[1] + oy; cubic(X, Y, cx, cy, a[2] + ox, a[3] + oy); }
        else if (l === 'q') { cx = a[0] + ox; cy = a[1] + oy; quad(cx, cy, a[2] + ox, a[3] + oy); }
        else if (l === 't') { const p = prev === 'q' || prev === 't'; cx = p ? 2 * x - cx : x; cy = p ? 2 * y - cy : y; quad(cx, cy, a[0] + ox, a[1] + oy); }
        else if (l === 'a') { const o = []; arc(o, x, y, a[0], a[1], a[2], !!a[3], !!a[4], a[5] + ox, a[6] + oy); for (const p of o) to(p[0], p[1]); }
        prev = l;
      }
    }
    return subs;
  }
  const points = e => { const n = (String(e.getAttribute('points') || '').match(/[-+]?(?:\d+\.?\d*|\.\d+)(?:e[-+]?\d+)?/gi) || []).map(Number), o = []; for (let i = 0; i + 1 < n.length; i += 2) o.push([n[i], n[i + 1]]); return o; };
  const ring = (cx, cy, rx, ry) => { const o = [], N = 256; for (let i = 0; i <= N; i++) { const a = 2 * Math.PI * i / N; o.push([cx + rx * Math.cos(a), cy + ry * Math.sin(a)]); } return [o]; };
  function outline(e) {
    const L = (a, dim, v) => length(e, a, dim, v || '0');
    switch (K.lc(e.localName)) {
      case 'path': return flatten(e.getAttribute('d'));
      case 'line': return [[[L('x1', 'x'), L('y1', 'y')], [L('x2', 'x'), L('y2', 'y')]]];
      case 'polyline': return [points(e)];
      case 'polygon': { const p = points(e); return [p.length ? p.concat([p[0]]) : p]; }
      case 'rect': { const x = L('x', 'x'), y = L('y', 'y'), w = L('width', 'x'), h = L('height', 'y'); return w > 0 && h > 0 ? [[[x, y], [x + w, y], [x + w, y + h], [x, y + h], [x, y]]] : []; }
      case 'circle': { const r = L('r', 'd'); return r > 0 ? ring(L('cx', 'x'), L('cy', 'y'), r, r) : []; }
      case 'ellipse': { const a = L('rx', 'x'), b = L('ry', 'y'); return a > 0 && b > 0 ? ring(L('cx', 'x'), L('cy', 'y'), a, b) : []; }
    }
    return [];
  }
  const join = (r, x, y) => { if (!r) return [x, y, x, y]; if (x < r[0]) r[0] = x; if (y < r[1]) r[1] = y; if (x > r[2]) r[2] = x; if (y > r[3]) r[3] = y; return r; };
  const NOT_RENDERED = { defs: 1, clippath: 1, mask: 1, marker: 1, pattern: 1, symbol: 1, lineargradient: 1, radialgradient: 1, title: 1, desc: 1, metadata: 1, style: 1, script: 1, filter: 1 };
  let pen = null;
  function textBox(e) {
    const s = String(e.textContent || '').replace(/\s+/g, ' ').trim(); if (!s) return null; const cs = g.getComputedStyle(e), fs = parseFloat(cs.fontSize) || 16;
    if (pen === null) { try { pen = d.createElement('canvas').getContext('2d') || false; } catch (x) { pen = false; } }
    let w = s.length * fs / 2; if (pen) { pen.font = (cs.fontWeight || '') + ' ' + fs + 'px ' + (cs.fontFamily || 'sans-serif'); w = pen.measureText(s).width; }
    let x = length(e, 'x', 'x', '0') + length(e, 'dx', 'x', '0'); const y = length(e, 'y', 'y', '0') + length(e, 'dy', 'y', '0'), a = cs.textAnchor || e.getAttribute('text-anchor'); if (a === 'middle') x -= w / 2; else if (a === 'end') x -= w;
    return [x, y - fs * .93, x + w, y + fs * .24];
  }
  function bounds(e, depth) {
    const t = K.lc(e.localName); let r = null;
    if (GEO[t]) { for (const p of outline(e)) for (const q of p) r = join(r, q[0], q[1]); return r; }
    if (t === 'text' || t === 'tspan' || t === 'textpath') return textBox(e);
    if (t === 'image' || t === 'foreignobject') { const x = length(e, 'x', 'x', '0'), y = length(e, 'y', 'y', '0'); return [x, y, x + length(e, 'width', 'x', '0'), y + length(e, 'height', 'y', '0')]; }
    let kids = e.children, shift = null; if (t === 'use') { const h = e.getAttribute('href') || e.getAttribute('xlink:href') || '', u = h[0] === '#' && d.getElementById(h.slice(1)); kids = u ? [u] : []; shift = [length(e, 'x', 'x', '0'), length(e, 'y', 'y', '0')]; }
    if (depth < 32) for (const c of kids) { if (NOT_RENDERED[K.lc(c.localName)] && !shift) continue; const b = bounds(c, depth + 1); if (!b) continue; const m = c.localName === 'svg' ? I() : own(c); for (const [x, y] of [[b[0], b[1]], [b[2], b[1]], [b[2], b[3]], [b[0], b[3]]]) r = join(r, m.a * x + m.c * y + m.e + (shift ? shift[0] : 0), m.b * x + m.d * y + m.f + (shift ? shift[1] : 0)); }
    return r;
  }
  const rect = r => r ? new g.DOMRect(r[0], r[1], r[2] - r[0], r[3] - r[1]) : new g.DOMRect(0, 0, 0, 0);
  /* The box a shape covers on screen: the window only knows the outer <svg>. */
  g.__svgClientRect = e => { if (e.localName === 'svg' && !outer(e)) return null; const b = bounds(e, 0), m = b && ctm(e, true); if (!m) return null; let r = null; for (const [x, y] of [[b[0], b[1]], [b[2], b[1]], [b[2], b[3]], [b[0], b[3]]]) r = join(r, m.a * x + m.c * y + m.e, m.b * x + m.d * y + m.f); return rect(r); };
  K.mix(gfx, { getBBox() { return rect(bounds(this, 0)); }, getCTM() { return ctm(this, false); }, getScreenCTM() { return ctm(this, true); }, get nearestViewportElement() { return outer(this); }, get farthestViewportElement() { let p = null, q = this; while ((q = outer(q))) p = q; return p; } });
  const step = (a, b) => Math.hypot(b[0] - a[0], b[1] - a[1]);
  function measure(e) {
    const t = K.lc(e.localName); if (t === 'circle') return 2 * Math.PI * length(e, 'r', 'd', '0');
    let n = 0; for (const p of outline(e)) for (let i = 1; i < p.length; i++) n += step(p[i - 1], p[i]); return n;
  }
  K.mix(geo, {
    get pathLength() { return once(this, 'pathLength', () => pair.Number(() => +this.getAttribute('pathLength') || 0, v => this.setAttribute('pathLength', String(+v)))); },
    getTotalLength() { return measure(this); },
    getPointAtLength(at) { at = Math.max(0, +at || 0); let last = [0, 0]; for (const p of outline(this)) for (let i = 1; i < p.length; i++) { const n = step(p[i - 1], p[i]); last = p[i]; if (n && at <= n) return new g.DOMPoint(p[i - 1][0] + (p[i][0] - p[i - 1][0]) * at / n, p[i - 1][1] + (p[i][1] - p[i - 1][1]) * at / n); at -= n; } return new g.DOMPoint(last[0], last[1]); },
    isPointInFill(q) { let w = 0; const even = (this.getAttribute('fill-rule') || '') === 'evenodd'; for (const p of outline(this)) for (let i = 0; i < p.length; i++) { const a = p[i], b = p[(i + 1) % p.length]; if ((a[1] <= q.y) !== (b[1] <= q.y) && q.x < a[0] + (q.y - a[1]) * (b[0] - a[0]) / (b[1] - a[1])) w += a[1] < b[1] ? 1 : -1; } return even ? (w & 1) === 1 : w !== 0; },
    isPointInStroke(q) { const w = (parseFloat(g.getComputedStyle(this).strokeWidth) || 1) / 2; for (const p of outline(this)) for (let i = 1; i < p.length; i++) { const a = p[i - 1], b = p[i], l = step(a, b) || 1, t = Math.max(0, Math.min(1, ((q.x - a[0]) * (b[0] - a[0]) + (q.y - a[1]) * (b[1] - a[1])) / (l * l))); if (Math.hypot(q.x - a[0] - t * (b[0] - a[0]), q.y - a[1] - t * (b[1] - a[1])) <= w) return true; } return false; }
  });
  class SVGPointList {
    #e; constructor(k, e) { K.guard(k); this.#e = e; }
    #put(l) { this.#e.setAttribute('points', l.map(p => p.join(',')).join(' ')); }
    get numberOfItems() { return points(this.#e).length; } get length() { return points(this.#e).length; }
    clear() { this.#put([]); } initialize(p) { this.#put([[p.x, p.y]]); return p; }
    getItem(i) { const p = points(this.#e)[i]; if (!p) throw K.err('IndexSizeError', 'Index or size is negative or greater than the allowed amount'); return new g.DOMPoint(p[0], p[1]); }
    appendItem(p) { this.#put(points(this.#e).concat([[p.x, p.y]])); return p; }
    insertItemBefore(p, i) { const l = points(this.#e); l.splice(i, 0, [p.x, p.y]); this.#put(l); return p; }
    replaceItem(p, i) { this.getItem(i); const l = points(this.#e); l[i] = [p.x, p.y]; this.#put(l); return p; }
    removeItem(i) { const o = this.getItem(i), l = points(this.#e); l.splice(i, 1); this.#put(l); return o; }
    *[Symbol.iterator]() { for (const p of points(this.#e)) yield new g.DOMPoint(p[0], p[1]); }
  }
  K.expose(SVGPointList);
  for (const t of ['polygon', 'polyline']) K.mix(byTag[t], { get points() { return once(this, 'points', () => new SVGPointList(K.KEY, this)); }, get animatedPoints() { return this.points; } });
  const content = {
    getNumberOfChars() { return String(this.textContent || '').length; }, getComputedTextLength() { const b = textBox(this); return b ? b[2] - b[0] : 0; },
    getSubStringLength(i, n) { const s = String(this.textContent || ''); return s.length ? this.getComputedTextLength() * s.substr(i, n).length / s.length : 0; }
  };
  const tc = iface('TextContent'), tp = iface('TextPositioning'); link(tc, gfx); link(tp, tc); link(byTag.text, tp); link(byTag.tspan, tp); link(byTag.textpath, tc); K.mix(tc, content);
  K.mix(root, {
    createSVGPoint() { return new g.DOMPoint(0, 0); }, createSVGMatrix() { return I(); }, createSVGRect() { return new g.DOMRect(0, 0, 0, 0); }, createSVGNumber() { return { value: 0 }; },
    createSVGLength() { const e = d.createElementNS('http://www.w3.org/2000/svg', 'rect'); return new SVGLength(K.KEY, e, 'width', 'x', '0'); }, createSVGAngle() { return { unitType: 1, value: 0, valueInSpecifiedUnits: 0, valueAsString: '0' }; },
    createSVGTransform() { return new SVGTransform(K.KEY, 1, I(), 0); }, createSVGTransformFromMatrix(m) { return new SVGTransform(K.KEY, 1, new g.DOMMatrix(m), 0); }, get currentTranslate() { return new g.DOMPoint(0, 0); }
  });
  /* HTMLOrSVGElement, ElementCSSInlineStyle and the event-handler attributes: what an SVG or a MathML
   * element shares with an HTML one (HTML 3.2.8.1, CSSOM 6.6). */
  const HEP = g.HTMLElement.prototype, MATH = iface0('MathMLElement');
  function iface0(n) { if (typeof g[n] !== 'function') { const F = { [n]: function () { throw new TypeError('Illegal constructor.'); } }[n]; Object.defineProperty(g, n, { value: F, writable: true, configurable: true }); } return g[n].prototype; }
  link(MATH, g.Element.prototype);
  const shared = Object.getOwnPropertyNames(HEP).filter(k => /^on[a-z]/.test(k) || /^(style|dataset|tabIndex|focus|blur|autofocus|nonce)$/.test(k));
  for (const p of [base, MATH]) {
    for (const k of shared) if (!Object.prototype.hasOwnProperty.call(p, k)) Object.defineProperty(p, k, Object.getOwnPropertyDescriptor(HEP, k));
    if (!Object.prototype.hasOwnProperty.call(p, Symbol.toStringTag)) Object.defineProperty(p, Symbol.toStringTag, { value: p === MATH ? 'MathMLElement' : 'SVGElement', configurable: true });
  }
  /* A tag HTML does not define is an HTMLUnknownElement, unless its name is a custom element's (HTML 3.2.2). */
  const PLAIN_HTML = new Set('abbr acronym address article aside b basefont bdi bdo big center cite code dd dfn dt em figcaption figure footer header hgroup i kbd main mark nav nobr noembed noframes noscript plaintext rb rp rt rtc ruby s samp search section small strike strong sub summary sup tt u var wbr'.split(' '));
  const UNKNOWN = iface0('HTMLUnknownElement'), known = g.__elProtoFor; link(UNKNOWN, HEP);
  g.__elProtoFor = (t, h) => {
    if (h !== undefined && __dom.nsOf(h) === 2) return MATH;
    const p = known(t, h); if (p) return p;
    const n = K.lc(t || ''); return n && !PLAIN_HTML.has(n) && !n.includes('-') ? UNKNOWN : null;
  };
  class SVGStringList {
    #e; #a; constructor(k, e, a) { K.guard(k); this.#e = e; this.#a = a; }
    #get() { return String(this.#e.getAttribute(this.#a) || '').split(/[\s,]+/).filter(Boolean); }
    get length() { return this.#get().length; } get numberOfItems() { return this.#get().length; }
    getItem(i) { const v = this.#get()[i]; if (v === undefined) throw K.err('IndexSizeError', 'Index or size is negative or greater than the allowed amount'); return v; }
    appendItem(v) { this.#e.setAttribute(this.#a, this.#get().concat(String(v)).join(' ')); return String(v); }
    clear() { this.#e.setAttribute(this.#a, ''); }
  }
  K.expose(SVGStringList);
  K.mix(gfx, { get requiredExtensions() { return once(this, 'rx', () => new SVGStringList(K.KEY, this, 'requiredExtensions')); }, get systemLanguage() { return once(this, 'sl', () => new SVGStringList(K.KEY, this, 'systemLanguage')); } });
})(globalThis);
