/* Smaller interfaces a page expects from a current browser (spec/js_web.md 7). What would need a
 * permission answers as when the user refuses it. */
(function (g) {
  'use strict';
  const K = g.__kit, d = g.document, EP = K.proto('HTMLElement'), V = new WeakMap();
  const reject = (n, m) => Promise.reject(K.err(n, m));

  class DOMQuad {
    constructor(...p) { V.set(this, [0, 1, 2, 3].map(i => { const o = p[i] || {}; return new g.DOMPoint(o.x, o.y, o.z, o.w); })); }
    static fromRect(r) { r = r || {}; const x = +r.x || 0, y = +r.y || 0, w = +r.width || 0, h = +r.height || 0; return new DOMQuad({ x, y }, { x: x + w, y }, { x: x + w, y: y + h }, { x, y: y + h }); }
    static fromQuad(q) { q = q || {}; return new DOMQuad(q.p1, q.p2, q.p3, q.p4); }
    get p1() { return V.get(this)[0]; } get p2() { return V.get(this)[1]; } get p3() { return V.get(this)[2]; } get p4() { return V.get(this)[3]; }
    getBounds() { const p = V.get(this), x = p.map(q => q.x), y = p.map(q => q.y), l = Math.min(...x), t = Math.min(...y); return new g.DOMRect(l, t, Math.max(...x) - l, Math.max(...y) - t); }
    toJSON() { return { p1: this.p1, p2: this.p2, p3: this.p3, p4: this.p4 }; }
  }
  K.expose(DOMQuad);

  /* ---- permissions refused ---- */
  let asked = false;
  class Notification extends g.EventTarget {
    constructor(title, o) { if (!arguments.length) throw new TypeError('Notification constructor: At least 1 argument required, but only 0 passed'); super(); o = o || {}; V.set(this, Object.assign({ title: String(title) }, { body: '', dir: 'auto', icon: '', lang: '', tag: '', data: null, silent: null, requireInteraction: false }, o)); g.setTimeout(() => this.dispatchEvent(new g.Event('error')), 0); }
    close() {}
    static get permission() { return asked ? 'denied' : 'default'; }
    static requestPermission(cb) { asked = true; const p = Promise.resolve('denied'); if (typeof cb === 'function') p.then(cb); return p; }
  }
  for (const k of ['title', 'body', 'dir', 'icon', 'lang', 'tag', 'data', 'silent', 'requireInteraction']) K.mix(Notification.prototype, { get [k]() { return V.get(this)[k]; } });
  K.handlers(Notification.prototype, 'click show error close'); K.expose(Notification);
  class PermissionStatus extends g.EventTarget { constructor(k, n) { K.guard(k); super(); V.set(this, n); } get name() { return V.get(this); } get state() { return 'denied'; } }
  K.handlers(PermissionStatus.prototype, 'change'); K.expose(PermissionStatus);
  if (g.Permissions) K.mix(g.Permissions.prototype, { query(q) {
    return !q || q.name === undefined ? Promise.reject(new TypeError("Missing required 'name' member of PermissionDescriptor.")) : Promise.resolve(new PermissionStatus(K.KEY, String(q.name)));
  } });
  class ServiceWorkerContainer extends g.EventTarget {
    constructor(k) { K.guard(k); super(); }
    get controller() { return null; } get ready() { return new Promise(() => {}); } startMessages() {}
    register() { return reject('SecurityError', 'The operation is insecure.'); } getRegistration() { return Promise.resolve(undefined); } getRegistrations() { return Promise.resolve([]); }
  }
  K.handlers(ServiceWorkerContainer.prototype, 'controllerchange message messageerror'); K.expose(ServiceWorkerContainer);
  class WakeLock { constructor(k) { K.guard(k); } request() { return reject('NotAllowedError', 'The request is not allowed by the user agent or the platform in the current context.'); } }
  K.expose(WakeLock);
  let last = -Infinity, ever = false; const clock = () => g.performance ? g.performance.now() : 0;
  for (const t of ['mousedown', 'pointerup', 'keydown', 'click']) g.addEventListener(t, e => { if (e.isTrusted && !(t === 'keydown' && e.key === 'Escape')) { last = clock(); ever = true; } }, true);
  class UserActivation { constructor(k) { K.guard(k); } get isActive() { return ever && clock() - last < 5000; } get hasBeenActive() { return ever; } }
  K.expose(UserActivation);
  class GeolocationPositionError { constructor(k, m) { K.guard(k); V.set(this, m); } get code() { return 1; } get message() { return V.get(this); } }
  K.constants(GeolocationPositionError, { PERMISSION_DENIED: 1, POSITION_UNAVAILABLE: 2, TIMEOUT: 3 }); K.expose(GeolocationPositionError);
  /* The place the user fixed in the settings, as [latitude, longitude, accuracy]; without one every request is refused. */
  let place = null, watch = 0; const gone = new Set();
  class GeolocationCoordinates { constructor(k) { K.guard(k); }
    get latitude() { return place[0]; } get longitude() { return place[1]; } get altitude() { return null; } get accuracy() { return place[2]; }
    get altitudeAccuracy() { return null; } get heading() { return null; } get speed() { return null; }
    toJSON() { return { accuracy: place[2], latitude: place[0], longitude: place[1], altitude: null, altitudeAccuracy: null, heading: null, speed: null }; } }
  class GeolocationPosition { constructor(k, c) { K.guard(k); V.set(this, { c, t: Date.now() }); } get coords() { return V.get(this).c; } get timestamp() { return V.get(this).t; }
    toJSON() { return { coords: this.coords.toJSON(), timestamp: this.timestamp }; } }
  K.expose(GeolocationCoordinates); K.expose(GeolocationPosition);
  function ask(name, ok, bad, id) {
    if (typeof ok !== 'function') throw new TypeError(`Geolocation.${name}: Argument 1 is not callable.`);
    K.later(() => {
      if (gone.delete(id)) return;
      if (place) ok(new GeolocationPosition(K.KEY, new GeolocationCoordinates(K.KEY)));
      else if (typeof bad === 'function') bad(new GeolocationPositionError(K.KEY, 'User denied geolocation prompt'));
    });
  }
  class Geolocation { constructor(k) { K.guard(k); } getCurrentPosition(ok, bad) { ask('getCurrentPosition', ok, bad); }
    watchPosition(ok, bad) { ask('watchPosition', ok, bad, ++watch); return watch; } clearWatch(id) { if (id > 0 && id <= watch) gone.add(id); } }
  Object.defineProperty(g, '__hostPlace', { configurable: true, value(lat, lon, acc) { place = [lat, lon, acc]; } });
  K.expose(Geolocation);
  Object.defineProperty(g, '__navInstall', { configurable: true, value() {
    const n = g.navigator; if (!n) return; const p = Object.getPrototypeOf(n), sw = new ServiceWorkerContainer(K.KEY), wl = new WakeLock(K.KEY), ua = new UserActivation(K.KEY), geo = new Geolocation(K.KEY);
    if (!('geolocation' in n)) K.mix(p, { get geolocation() { return geo; } });
    K.fill(p, { get serviceWorker() { return sw; }, get wakeLock() { return wl; }, get userActivation() { return ua; } });
  } });

  /* ---- caches, in memory ---- */
  class Cache {
    #m = new Map(); constructor(k) { K.guard(k); }
    #key(r, o) { const u = new g.URL(typeof r === 'string' || r instanceof g.URL ? String(r) : r.url, g.location.href); u.hash = ''; if (o && o.ignoreSearch) u.search = ''; return u.href; }
    #find(r, o) { if (typeof r === 'object' && r.method && r.method !== 'GET' && !(o && o.ignoreMethod)) return []; const k = this.#key(r, o); return o && o.ignoreSearch ? [...this.#m.values()].filter(e => this.#key(e.req, o) === k) : this.#m.has(k) ? [this.#m.get(k)] : []; }
    async match(r, o) { const e = this.#find(r, o)[0]; return e && e.res.clone(); }
    async matchAll(r, o) { return (r === undefined ? [...this.#m.values()] : this.#find(r, o)).map(e => e.res.clone()); }
    async put(r, res) { const req = r instanceof g.Request ? r : new g.Request(r); if (req.method !== 'GET' || !/^https?:/.test(this.#key(req))) throw new TypeError('Cache.put: Invalid request'); if (this.#m.size >= 1024) this.#m.delete(this.#m.keys().next().value); this.#m.set(this.#key(req), { req, res }); }
    async add(r) { return this.addAll([r]); }
    async addAll(l) { const got = await Promise.all(Array.from(l, async r => { const res = await g.fetch(r); if (!res.ok) throw new TypeError('Cache got ' + res.status + ' response with bad status'); return [r, res]; })); for (const [r, res] of got) await this.put(r, res); }
    async delete(r, o) { const l = this.#find(r, o); for (const e of l) this.#m.delete(this.#key(e.req)); return l.length > 0; }
    async keys(r, o) { return (r === undefined ? [...this.#m.values()] : this.#find(r, o)).map(e => e.req); }
  }
  K.expose(Cache);
  class CacheStorage {
    #m = new Map(); constructor(k) { K.guard(k); }
    async open(n) { n = String(n); if (!this.#m.has(n)) this.#m.set(n, new Cache(K.KEY)); return this.#m.get(n); } async has(n) { return this.#m.has(String(n)); } async delete(n) { return this.#m.delete(String(n)); } async keys() { return [...this.#m.keys()]; }
    async match(r, o) { for (const [n, c] of this.#m) { if (o && o.cacheName !== undefined && o.cacheName !== n) continue; const x = await c.match(r, o); if (x) return x; } return undefined; }
  }
  K.expose(CacheStorage); const caches = new CacheStorage(K.KEY); if (!('caches' in g)) K.mix(g, { get caches() { return caches; } });

  /* ---- media objects without a device ---- */
  class MediaStreamTrack extends g.EventTarget { constructor(k, kind) { K.guard(k); super(); V.set(this, { kind, id: g.crypto && g.crypto.randomUUID ? g.crypto.randomUUID() : String(Math.random()), on: true, live: true }); }
    get kind() { return V.get(this).kind; } get id() { return V.get(this).id; } get label() { return ''; } get enabled() { return V.get(this).on; } set enabled(v) { V.get(this).on = !!v; } get muted() { return false; } get readyState() { return V.get(this).live ? 'live' : 'ended'; } stop() { V.get(this).live = false; } clone() { return new MediaStreamTrack(K.KEY, this.kind); } getSettings() { return {}; } getConstraints() { return {}; } getCapabilities() { return {}; } applyConstraints() { return Promise.resolve(); } }
  K.handlers(MediaStreamTrack.prototype, 'mute unmute ended'); K.expose(MediaStreamTrack);
  class MediaStream extends g.EventTarget {
    constructor(x) { super(); V.set(this, { id: g.crypto && g.crypto.randomUUID ? '{' + g.crypto.randomUUID() + '}' : 'stream', t: new Set(x instanceof MediaStream ? x.getTracks() : x || []) }); }
    get id() { return V.get(this).id; } get active() { return [...V.get(this).t].some(t => t.readyState === 'live'); } getTracks() { return [...V.get(this).t]; } getAudioTracks() { return this.getTracks().filter(t => t.kind === 'audio'); } getVideoTracks() { return this.getTracks().filter(t => t.kind === 'video'); }
    getTrackById(i) { return this.getTracks().find(t => t.id === String(i)) || null; } addTrack(t) { V.get(this).t.add(t); } removeTrack(t) { V.get(this).t.delete(t); } clone() { return new MediaStream(this.getTracks().map(t => t.clone())); }
  }
  K.handlers(MediaStream.prototype, 'addtrack removetrack'); K.expose(MediaStream);
  class MediaRecorder extends g.EventTarget { constructor() { super(); throw K.err('NotSupportedError', 'MediaRecorder constructor: no encoder is available'); } static isTypeSupported() { return false; } }
  K.expose(MediaRecorder);
  class SpeechSynthesisUtterance extends g.EventTarget { constructor(t) { super(); Object.assign(this, { text: t === undefined ? '' : String(t), lang: '', voice: null, volume: 1, rate: 1, pitch: 1 }); } }
  K.handlers(SpeechSynthesisUtterance.prototype, 'start end error pause resume mark boundary'); K.expose(SpeechSynthesisUtterance);
  class SpeechSynthesis extends g.EventTarget { constructor(k) { K.guard(k); super(); } get pending() { return false; } get speaking() { return false; } get paused() { return false; } getVoices() { return []; } cancel() {} pause() {} resume() {} speak(u) { g.setTimeout(() => { const e = new g.Event('error'); Object.defineProperty(e, 'error', { value: 'synthesis-unavailable' }); u.dispatchEvent(e); }, 0); } }
  K.handlers(SpeechSynthesis.prototype, 'voiceschanged'); K.expose(SpeechSynthesis); const speech = new SpeechSynthesis(K.KEY); if (!('speechSynthesis' in g)) K.mix(g, { get speechSynthesis() { return speech; } });

  /* ---- view transitions: the update, without the picture in between ---- */
  class ViewTransition { constructor(k, f) { K.guard(k); const u = Promise.resolve().then(() => typeof f === 'function' ? f() : undefined).then(() => {}); V.set(this, u); u.catch(() => {}); } get updateCallbackDone() { return V.get(this); } get ready() { return V.get(this); } get finished() { return V.get(this); } skipTransition() {} get types() { return new Set(); } }
  K.expose(ViewTransition);
  if (!('startViewTransition' in d)) K.mix(d, { startViewTransition(o) { return new ViewTransition(K.KEY, typeof o === 'function' ? o : o && o.update); } });
  class ReportingObserver { constructor(cb) { if (typeof cb !== 'function') throw new TypeError('ReportingObserver constructor: Argument 1 is not callable.'); } observe() {} disconnect() {} takeRecords() { return []; } }
  K.expose(ReportingObserver);

  /* ---- Trusted Types ---- */
  const KINDS = { HTML: 'createHTML', Script: 'createScript', ScriptURL: 'createScriptURL' }, T = {};
  for (const n in KINDS) { const c = 'Trusted' + n; T[n] = { [c]: class { constructor(k, s) { K.guard(k); V.set(this, s); } toString() { return V.get(this); } toJSON() { return V.get(this); } } }[c]; K.expose(T[n], c); }
  class TrustedTypePolicy { constructor(k, name, r) { K.guard(k); V.set(this, { name, r }); } get name() { return V.get(this).name; } }
  for (const n in KINDS) { const f = KINDS[n]; K.mix(TrustedTypePolicy.prototype, { [f](s, ...a) { const r = V.get(this).r[f]; if (typeof r !== 'function') throw new TypeError(f + ' is not implemented by the policy'); const v = r(String(s), ...a); return new T[n](K.KEY, v === null || v === undefined ? '' : String(v)); } }); }
  K.expose(TrustedTypePolicy);
  class TrustedTypePolicyFactory {
    #d = null; constructor(k) { K.guard(k); }
    createPolicy(name, rules) { name = String(name); if (name === 'default' && this.#d) throw new TypeError('Policy with name "default" already exists'); const p = new TrustedTypePolicy(K.KEY, name, rules || {}); if (name === 'default') this.#d = p; return p; }
    isHTML(v) { return v instanceof T.HTML; } isScript(v) { return v instanceof T.Script; } isScriptURL(v) { return v instanceof T.ScriptURL; }
    get emptyHTML() { return new T.HTML(K.KEY, ''); } get emptyScript() { return new T.Script(K.KEY, ''); } get defaultPolicy() { return this.#d; } getAttributeType() { return null; } getPropertyType() { return null; }
  }
  K.expose(TrustedTypePolicyFactory); const tt = new TrustedTypePolicyFactory(K.KEY); if (!('trustedTypes' in g)) K.mix(g, { get trustedTypes() { return tt; } });

  /* ---- setHTML: an allow list, over an inert tree ---- */
  const SAFE = new Set('a abbr address article aside b bdi bdo blockquote br caption cite code col colgroup data dd del details dfn div dl dt em figcaption figure footer h1 h2 h3 h4 h5 h6 header hgroup hr i ins kbd li main mark menu nav ol p pre q rp rt ruby s samp search section small span strong sub summary sup table tbody td tfoot th thead time tr u ul var wbr'.split(' '));
  const ATTRS = new Set('dir lang title class id href hreflang type cite datetime start reversed value open colspan rowspan headers scope abbr span name'.split(' ')), DROP = new Set('script style iframe frame object embed noscript template svg math title textarea select option input button form link meta base'.split(' '));
  function clean(n) { for (const c of Array.from(n.childNodes)) { if (c.nodeType === 8) { c.remove(); continue; } if (c.nodeType !== 1) continue; const t = K.lc(c.localName); if (DROP.has(t)) { c.remove(); continue; } clean(c); if (!SAFE.has(t)) { while (c.firstChild) c.parentNode.insertBefore(c.firstChild, c); c.remove(); continue; } for (const a of c.getAttributeNames()) if (!ATTRS.has(a) || (/^(href|cite)$/.test(a) && !/^\s*(https?:|mailto:|tel:|[^:]*$|[^:]*[/?#])/i.test(c.getAttribute(a)))) c.removeAttribute(a); } }
  const Home = K.proto('Element') || EP;
  K.fill(Home, {
    setHTML(html) { const t = d.createElement('template'); t.innerHTML = String(html); clean(t.content); this.replaceChildren(t.content); },
    setHTMLUnsafe(html) { this.innerHTML = html; }, getHTML() { return this.innerHTML; },
    get scrollLeftMax() { return Math.max(0, this.scrollWidth - this.clientWidth); }, get scrollTopMax() { return Math.max(0, this.scrollHeight - this.clientHeight); }
  });

  /* ---- document ---- */
  class ProcessingInstruction { constructor(k, t, v) { K.guard(k); V.set(this, t); this.data = v; } get target() { return V.get(this); } get nodeType() { return 7; } get nodeName() { return V.get(this); } get nodeValue() { return this.data; } get textContent() { return this.data; } get parentNode() { return null; } get ownerDocument() { return d; } }
  K.expose(ProcessingInstruction);
  if (!('createProcessingInstruction' in d)) K.mix(d, { createProcessingInstruction(t, v) { v = String(v); if (v.includes('?>')) throw K.err('InvalidCharacterError', 'String contains an invalid character'); return new ProcessingInstruction(K.KEY, String(t), v); } });
  /* The window's handlers, reachable through <body> (HTML 8.1.8.2). */
  for (const P of [K.proto('HTMLBodyElement'), K.proto('HTMLFrameSetElement')]) if (P) for (const t of 'afterprint beforeprint beforeunload hashchange languagechange message messageerror offline online pagehide pageshow popstate rejectionhandled storage unhandledrejection unload blur error focus load resize scroll'.split(' ')) { const k = 'on' + t; K.mix(P, { get [k]() { return g[k]; }, set [k](f) { g[k] = f; } }); }

  /* ---- media elements ---- */
  const MP = K.proto('HTMLMediaElement'), VP = K.proto('HTMLVideoElement');
  if (MP) K.fill(MP, {
    get srcObject() { return V.get(this) || null; },
    set srcObject(v) { if (v !== null && typeof v !== 'object') throw new TypeError('HTMLMediaElement.srcObject setter: Value being assigned does not implement interface MediaStream.'); V.set(this, v); if (v === null) this.removeAttribute('src'); else if (!(v instanceof MediaStream) && g.URL && g.URL.createObjectURL) this.src = g.URL.createObjectURL(v); }
  });
  if (VP) { const live = new Set(); let id = 0; K.fill(VP, {
    requestVideoFrameCallback(cb) { const me = ++id, from = this.currentTime; let n = 0; live.add(me); const wait = t => { if (!live.has(me)) return; if (this.currentTime !== from && this.readyState >= 2) { live.delete(me); cb(t, { presentationTime: t, expectedDisplayTime: t + 16, width: this.videoWidth, height: this.videoHeight, mediaTime: this.currentTime, presentedFrames: ++n, processingDuration: 0 }); } else g.requestAnimationFrame(wait); }; g.requestAnimationFrame(wait); return me; },
    cancelVideoFrameCallback(i) { live.delete(i); }
  }); }

  /* ---- custom properties ---- */
  const props = new Map();
  if (g.CSS && !g.CSS.registerProperty) K.mix(g.CSS, { registerProperty(o) {
    if (!o || o.name === undefined || o.inherits === undefined) throw new TypeError("CSS.registerProperty: Missing required 'name' or 'inherits' member of PropertyDefinition."); const n = String(o.name), s = o.syntax === undefined ? '*' : String(o.syntax);
    if (!n.startsWith('--')) throw K.err('SyntaxError', n + ' is not a custom property name'); if (props.has(n)) throw K.err('InvalidModificationError', n + ' is already registered'); if (s !== '*' && o.initialValue === undefined) throw K.err('SyntaxError', 'Initial value is required when syntax is not universal');
    props.set(n, o); if (o.initialValue !== undefined && typeof g.CSSStyleSheet === 'function') try { const sh = new g.CSSStyleSheet(); sh.replaceSync('@property ' + n + '{syntax:"' + s.replace(/["{}\\]/g, '') + '";inherits:' + !!o.inherits + ';initial-value:' + String(o.initialValue).replace(/[{};]/g, '') + '}'); d.adoptedStyleSheets = [sh].concat(Array.from(d.adoptedStyleSheets || [])); } catch (e) { /* the initial value is then unset */ }
  } });
})(globalThis);
