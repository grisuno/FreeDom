/* SVG attributes as their interfaces show them (spec/js_web.md 13): one table over the attributes, no state. */
(function (g) {
  'use strict';
  const K = g.__kit, V = K.svg;
  if (!V) return;
  const { byTag, pair, once, lengths, iface, link, transforms } = V;

  class SVGNumber { #get; #set; constructor(k, get, set) { K.guard(k); this.#get = get; this.#set = set; } get value() { return this.#get(); } set value(v) { this.#set(+v); } }
  class SVGNumberList {
    #e; #a;
    constructor(k, e, a) { K.guard(k); this.#e = e; this.#a = a; }
    #read() { return String(this.#e.getAttribute(this.#a) || '').trim().split(/[\s,]+/).map(parseFloat).filter(isFinite); }
    #write(l) { this.#e.setAttribute(this.#a, l.join(' ')); }
    #at(i, n) { if (i >= n) throw K.err('IndexSizeError', 'Index or size is negative or greater than the allowed amount'); return i; }
    get length() { return this.#read().length; }
    get numberOfItems() { return this.length; }
    clear() { this.#write([]); }
    getItem(index) { const i = this.#at(index >>> 0, this.length); return new SVGNumber(K.KEY, () => this.#read()[i] || 0, v => { const l = this.#read(); l[i] = v; this.#write(l); }); }
    initialize(newItem) { this.#write([newItem.value]); return this.getItem(0); }
    appendItem(newItem) { const l = this.#read(); l.push(newItem.value); this.#write(l); return this.getItem(l.length - 1); }
    insertItemBefore(newItem, index) { const l = this.#read(), i = Math.min(index >>> 0, l.length); l.splice(i, 0, newItem.value); this.#write(l); return this.getItem(i); }
    replaceItem(newItem, index) { const l = this.#read(); l[this.#at(index >>> 0, l.length)] = newItem.value; this.#write(l); return this.getItem(index); }
    removeItem(index) { const l = this.#read(), v = l.splice(this.#at(index >>> 0, l.length), 1)[0]; this.#write(l); return new SVGNumber(K.KEY, () => v, () => {}); }
  }
  class SVGAngle {
    #e; #a;
    constructor(k, e, a) { K.guard(k); this.#e = e; this.#a = a; }
    #read() { const m = /^\s*([-+]?[\d.]+(?:e[-+]?\d+)?)(deg|grad|rad)?\s*$/i.exec(this.#e.getAttribute(this.#a) || ''); return m ? [+m[1], K.lc(m[2] || '')] : [0, '']; }
    get unitType() { return { '': 1, deg: 2, rad: 3, grad: 4 }[this.#read()[1]]; }
    get value() { const [v, u] = this.#read(); return u === 'rad' ? v * 180 / Math.PI : u === 'grad' ? v * 0.9 : v; }
    set value(v) { this.#e.setAttribute(this.#a, String(+v)); }
    get valueInSpecifiedUnits() { return this.#read()[0]; }
    set valueInSpecifiedUnits(v) { this.#e.setAttribute(this.#a, +v + this.#read()[1]); }
    get valueAsString() { return this.#read().join(''); }
    set valueAsString(v) { this.#e.setAttribute(this.#a, String(v)); }
    newValueSpecifiedUnits(unitType, valueInSpecifiedUnits) { this.#e.setAttribute(this.#a, +valueInSpecifiedUnits + (['', '', 'deg', 'rad', 'grad'][unitType] || '')); }
    convertToSpecifiedUnits(unitType) { const v = this.value; this.newValueSpecifiedUnits(unitType, unitType === 3 ? v * Math.PI / 180 : unitType === 4 ? v / 0.9 : v); }
  }
  [SVGNumber, SVGNumberList, SVGAngle].forEach(C => K.expose(C));
  K.constants(SVGAngle, { SVG_ANGLETYPE_UNKNOWN: 0, SVG_ANGLETYPE_UNSPECIFIED: 1, SVG_ANGLETYPE_DEG: 2, SVG_ANGLETYPE_RAD: 3, SVG_ANGLETYPE_GRAD: 4 });

  const animated = (p, k, make) => K.fill(p, { get [k]() { return once(this, '@' + k, () => make(this)); } });
  /* n number, i integer, b boolean, l number list, s string. part: which of the "x y" pair the attribute holds. */
  function scalar(p, kind, spec) {
    const [name, dflt = '0'] = spec.split(':'), [k, at = k, part] = name.split('=');
    const get = e => { const v = String(e.getAttribute(at) || '').trim().split(/[\s,]+/), x = parseFloat(v[part | 0] === undefined ? v[0] : v[part | 0]); return isFinite(x) ? x : +dflt; };
    const set = (e, v) => { if (part === undefined) { e.setAttribute(at, String(v)); return; } const l = [get2(e, 0), get2(e, 1)]; l[part] = v; e.setAttribute(at, l.join(' ')); };
    const get2 = (e, i) => { const v = String(e.getAttribute(at) || dflt).trim().split(/[\s,]+/); return +(v[i] === undefined ? v[0] : v[i]) || 0; };
    animated(p, k, e => kind === 'n' ? pair.Number(() => Math.fround(get(e)), v => set(e, +v)) : kind === 'i' ? pair.Integer(() => Math.trunc(get(e)), v => set(e, v | 0))
      : kind === 'b' ? pair.Boolean(() => e.getAttribute(at) === null ? dflt === 'true' : e.getAttribute(at) === 'true', v => e.setAttribute(at, String(!!v)))
      : kind === 'l' ? (l => pair.NumberList(() => l))(new SVGNumberList(K.KEY, e, at)) : pair.String(() => e.getAttribute(at) || '', v => e.setAttribute(at, String(v))));
  }
  /* An enumerated attribute answers its position (1-based) in the list of keywords; 0 is "unknown". */
  function choice(p, spec) {
    const [name, words, dflt] = spec.split(':'), [k, at = k] = name.split('='), l = words.split('/');
    animated(p, k, e => pair.Enumeration(() => { const v = e.getAttribute(at); return l.indexOf(v === null || l.indexOf(v) < 0 ? dflt || l[0] : v) + 1; },
      v => { if (!(v >= 1 && v <= l.length)) throw new TypeError('The value is not a valid enumeration value.'); e.setAttribute(at, l[v - 1]); }));
  }
  const names = (o, prefix, words) => ('UNKNOWN ' + words).split(' ').forEach((w, i) => { o[prefix + w] = i; });
  const at = (tags, f) => tags.split(' ').forEach(t => { if (byTag[t]) f(byTag[t], t); });
  const consts = (iface, prefix, words) => { const C = g['SVG' + iface + 'Element'], o = {}; if (typeof C !== 'function') return; names(o, prefix, words); K.constants(C, o); };

  /* ---- filters ---- */
  const PRIMS = 'feblend fecolormatrix fecomponenttransfer fecomposite feconvolvematrix fediffuselighting fedisplacementmap fedropshadow feflood fegaussianblur feimage femerge femorphology feoffset fespecularlighting fetile feturbulence';
  at(PRIMS, (p, t) => { lengths(p, 'x:x:0% y:y:0% width:x:100% height:y:100%'); scalar(p, 's', 'result'); if (!/flood|image|merge$|turbulence/.test(t)) scalar(p, 's', 'in1=in'); });
  at('feblend fecomposite fedisplacementmap', p => scalar(p, 's', 'in2'));
  at('femergenode', p => scalar(p, 's', 'in1=in'));
  const BLEND = 'normal/multiply/screen/darken/lighten/overlay/color-dodge/color-burn/hard-light/soft-light/difference/exclusion/hue/saturation/color/luminosity';
  at('feblend', p => choice(p, 'mode:' + BLEND)); consts('FEBlend', 'SVG_FEBLEND_MODE_', BLEND.toUpperCase().replace(/-/g, '_').split('/').join(' '));
  at('fecolormatrix', p => { choice(p, 'type:matrix/saturate/hueRotate/luminanceToAlpha'); scalar(p, 'l', 'values'); }); consts('FEColorMatrix', 'SVG_FECOLORMATRIX_TYPE_', 'MATRIX SATURATE HUEROTATE LUMINANCETOALPHA');
  at('fecomposite', p => { choice(p, 'operator:over/in/out/atop/xor/arithmetic/lighter'); for (const k of ['k1', 'k2', 'k3', 'k4']) scalar(p, 'n', k); }); consts('FEComposite', 'SVG_FECOMPOSITE_OPERATOR_', 'OVER IN OUT ATOP XOR ARITHMETIC LIGHTER');
  at('feconvolvematrix', p => { for (const s of ['orderX=order=0:3', 'orderY=order=1:3', 'targetX:1', 'targetY:1']) scalar(p, 'i', s); for (const s of ['divisor:1', 'bias', 'kernelUnitLengthX=kernelUnitLength=0', 'kernelUnitLengthY=kernelUnitLength=1']) scalar(p, 'n', s); scalar(p, 'l', 'kernelMatrix'); scalar(p, 'b', 'preserveAlpha'); choice(p, 'edgeMode:duplicate/wrap/none'); });
  consts('FEConvolveMatrix', 'SVG_EDGEMODE_', 'DUPLICATE WRAP NONE');
  at('fediffuselighting fespecularlighting', p => ['surfaceScale:1', 'kernelUnitLengthX=kernelUnitLength=0', 'kernelUnitLengthY=kernelUnitLength=1'].forEach(s => scalar(p, 'n', s)));
  at('fediffuselighting', p => scalar(p, 'n', 'diffuseConstant:1')); at('fespecularlighting', p => ['specularConstant:1', 'specularExponent:1'].forEach(s => scalar(p, 'n', s)));
  at('fedisplacementmap', p => { scalar(p, 'n', 'scale'); choice(p, 'xChannelSelector:R/G/B/A:A'); choice(p, 'yChannelSelector:R/G/B/A:A'); }); consts('FEDisplacementMap', 'SVG_CHANNEL_', 'R G B A');
  at('fedistantlight', p => ['azimuth', 'elevation'].forEach(s => scalar(p, 'n', s)));
  at('fepointlight fespotlight', p => ['x', 'y', 'z'].forEach(s => scalar(p, 'n', s))); at('fespotlight', p => ['pointsAtX', 'pointsAtY', 'pointsAtZ', 'specularExponent:1', 'limitingConeAngle'].forEach(s => scalar(p, 'n', s)));
  at('feoffset', p => ['dx', 'dy'].forEach(s => scalar(p, 'n', s))); at('fedropshadow', p => ['dx:2', 'dy:2'].forEach(s => scalar(p, 'n', s)));
  at('fegaussianblur', p => ['stdDeviationX=stdDeviation=0', 'stdDeviationY=stdDeviation=1'].forEach(s => scalar(p, 'n', s))); at('fedropshadow', p => ['stdDeviationX=stdDeviation=0:2', 'stdDeviationY=stdDeviation=1:2'].forEach(s => scalar(p, 'n', s)));
  at('fegaussianblur fedropshadow', p => K.fill(p, { setStdDeviation(stdDeviationX, stdDeviationY) { this.setAttribute('stdDeviation', +stdDeviationX + ' ' + +stdDeviationY); } }));
  at('femorphology', p => { choice(p, 'operator:erode/dilate'); scalar(p, 'n', 'radiusX=radius=0'); scalar(p, 'n', 'radiusY=radius=1'); }); consts('FEMorphology', 'SVG_MORPHOLOGY_OPERATOR_', 'ERODE DILATE');
  at('feturbulence', p => { scalar(p, 'n', 'baseFrequencyX=baseFrequency=0'); scalar(p, 'n', 'baseFrequencyY=baseFrequency=1'); scalar(p, 'i', 'numOctaves:1'); scalar(p, 'n', 'seed'); choice(p, 'stitchTiles:stitch/noStitch:noStitch'); choice(p, 'type:fractalNoise/turbulence:turbulence'); });
  consts('FETurbulence', 'SVG_TURBULENCE_TYPE_', 'FRACTALNOISE TURBULENCE'); consts('FETurbulence', 'SVG_STITCHTYPE_', 'STITCH NOSTITCH');
  const shared = (n, up, tags) => { const p = iface(n); link(p, up); at(tags, q => link(q, p)); return p; };
  { const p = shared('ComponentTransferFunction', g.SVGElement.prototype, 'fefuncr fefuncg fefuncb fefunca'); choice(p, 'type:identity/table/discrete/linear/gamma'); scalar(p, 'l', 'tableValues'); ['slope:1', 'intercept', 'amplitude:1', 'exponent:1', 'offset'].forEach(s => scalar(p, 'n', s)); consts('ComponentTransferFunction', 'SVG_FECOMPONENTTRANSFER_TYPE_', 'IDENTITY TABLE DISCRETE LINEAR GAMMA'); }
  const HREF = { get href() { return once(this, 'href', () => pair.String(() => this.getAttribute('href') || this.getAttribute('xlink:href') || '', v => this.setAttribute('href', String(v)))); } };
  const UNITS = 'userSpaceOnUse/objectBoundingBox';
  at('filter', p => { lengths(p, 'x:x:-10% y:y:-10% width:x:120% height:y:120%'); choice(p, 'filterUnits:' + UNITS + ':objectBoundingBox'); choice(p, 'primitiveUnits:' + UNITS); K.fill(p, Object.defineProperties({}, Object.getOwnPropertyDescriptors(HREF))); });

  /* ---- paint servers, masks, markers ---- */
  {
    const p = shared('Gradient', g.SVGElement.prototype, 'lineargradient radialgradient');
    choice(p, 'gradientUnits:' + UNITS + ':objectBoundingBox'); choice(p, 'spreadMethod:pad/reflect/repeat'); K.fill(p, Object.defineProperties({}, Object.getOwnPropertyDescriptors(HREF)));
    transforms(p, 'gradientTransform', 'gradientTransform');
    consts('Gradient', 'SVG_SPREADMETHOD_', 'PAD REFLECT REPEAT');
  }
  at('radialgradient', p => lengths(p, 'fr:d:0%'));
  at('pattern', p => { choice(p, 'patternUnits:' + UNITS + ':objectBoundingBox'); choice(p, 'patternContentUnits:' + UNITS); });
  at('mask', p => { choice(p, 'maskUnits:' + UNITS + ':objectBoundingBox'); choice(p, 'maskContentUnits:' + UNITS); }); K.constants(g.SVGMaskElement, { SVG_MASKTYPE_LUMINANCE: 0, SVG_MASKTYPE_ALPHA: 1 });
  at('clippath', p => { choice(p, 'clipPathUnits:' + UNITS); transforms(p, 'transform', 'transform'); });
  at('stop', p => animated(p, 'offset', e => pair.Number(() => { const v = String(e.getAttribute('offset') || ''), x = parseFloat(v); return isFinite(x) ? Math.fround(/%\s*$/.test(v) ? x / 100 : x) : 0; }, v => e.setAttribute('offset', String(+v)))));
  at('marker', p => {
    lengths(p, 'refX:x refY:y markerWidth:x:3 markerHeight:y:3'); choice(p, 'markerUnits:userSpaceOnUse/strokeWidth:strokeWidth');
    animated(p, 'orientType', e => pair.Enumeration(() => { const v = e.getAttribute('orient'); return v === 'auto' ? 1 : v === 'auto-start-reverse' ? 3 : 2; }, v => e.setAttribute('orient', v === 1 ? 'auto' : v === 3 ? 'auto-start-reverse' : '0')));
    animated(p, 'orientAngle', e => (a => pair.Angle(() => a))(new SVGAngle(K.KEY, e, 'orient')));
    K.fill(p, { setOrientToAuto() { this.setAttribute('orient', 'auto'); }, setOrientToAngle(angle) { this.setAttribute('orient', String(angle.value)); } });
  });
  consts('Marker', 'SVG_MARKERUNITS_', 'USERSPACEONUSE STROKEWIDTH'); consts('Marker', 'SVG_MARKER_ORIENT_', 'AUTO ANGLE AUTO_START_REVERSE');
  if (typeof g.SVGUnitTypes !== 'function') { class SVGUnitTypes { constructor(k) { K.guard(k); } } K.expose(SVGUnitTypes); K.constants(SVGUnitTypes, { SVG_UNIT_TYPE_UNKNOWN: 0, SVG_UNIT_TYPE_USERSPACEONUSE: 1, SVG_UNIT_TYPE_OBJECTBOUNDINGBOX: 2 }); }

  /* ---- text ---- */
  { const TC = shared('TextContent', g.SVGGraphicsElement.prototype, 'textpath'); shared('TextPositioning', TC, 'text tspan'); choice(TC, 'lengthAdjust:spacing/spacingAndGlyphs'); animated(TC, 'textLength', e => { const l = {}; lengths(l, 'textLength:x'); return Object.getOwnPropertyDescriptor(l, 'textLength').get.call(e); }); consts('TextContent', 'LENGTHADJUST_', 'SPACING SPACINGANDGLYPHS'); }
  at('textpath', p => { lengths(p, 'startOffset:x'); choice(p, 'method:align/stretch'); choice(p, 'spacing:auto/exact:exact'); choice(p, 'side:left/right'); });
  consts('TextPath', 'TEXTPATH_METHODTYPE_', 'ALIGN STRETCH'); consts('TextPath', 'TEXTPATH_SPACINGTYPE_', 'AUTO EXACT'); consts('TextPath', 'TEXTPATH_SIDETYPE_', 'LEFT RIGHT');

  /* ---- plain reflections ---- */
  const REF = { a: 's download hreflang ping referrerPolicy rel type;', script: 's type;b async defer', style: 's type media title;b disabled', image: 's decoding;' };
  const plain = (kind, k) => { const a = K.lc(k); return kind === 'b' ? { get [k]() { return this.hasAttribute(a); }, set [k](v) { this.toggleAttribute(a, !!v); } } : { get [k]() { return this.getAttribute(a) || ''; }, set [k](v) { this.setAttribute(a, String(v)); } }; };
  for (const t of Object.keys(REF)) if (byTag[t]) for (const row of REF[t].split(';')) { const l = row.split(' '); for (const k of l.slice(1)) K.fill(byTag[t], plain(l[0], k)); }
  if (byTag.a) scalar(byTag.a, 's', 'target');
  for (const t of ['image', 'script', 'feimage']) K.fill(byTag[t], {
    get crossOrigin() { const v = this.getAttribute('crossorigin'); return v === null ? null : K.lc(v) === 'use-credentials' ? 'use-credentials' : 'anonymous'; }, set crossOrigin(v) { if (v === null) this.removeAttribute('crossorigin'); else this.setAttribute('crossorigin', String(v)); },
    get fetchPriority() { const v = K.lc(this.getAttribute('fetchpriority') || ''); return v === 'high' || v === 'low' ? v : 'auto'; }, set fetchPriority(v) { this.setAttribute('fetchpriority', String(v)); }
  });
  for (const t of ['image', 'feimage']) if (byTag[t]) K.fill(byTag[t], Object.defineProperties({}, { preserveAspectRatio: Object.getOwnPropertyDescriptor(byTag.svg, 'preserveAspectRatio') }));
  at('svg view', p => K.fill(p, { get zoomAndPan() { return this.getAttribute('zoomAndPan') === 'disable' ? 1 : 2; }, set zoomAndPan(v) { this.setAttribute('zoomAndPan', v === 1 ? 'disable' : 'magnify'); } }));
  consts('SVG', 'SVG_ZOOMANDPAN_', 'DISABLE MAGNIFY'); consts('View', 'SVG_ZOOMANDPAN_', 'DISABLE MAGNIFY');
  if (byTag.svg) K.fill(byTag.svg, { unsuspendRedraw() {} });
})(globalThis);
