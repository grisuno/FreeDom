/* Members of the platform's interfaces that need no engine (spec/js_web.md 14): legacy reflections, constants,
 * prefixed aliases and what a browser answers when the thing behind them is not there. */
(function (g) {
  'use strict';
  const K = g.__kit, d = g.document, P = K.proto, H = n => P('HTML' + n + 'Element');
  const own = (o, k) => Object.prototype.hasOwnProperty.call(o, k);

  /* ---- reflections: s string, b boolean, n number[:default], u address ---- */
  const REF = {
    Area: 's hreflang;b noHref', DList: 'b compact', Directory: 'b compact', Menu: 'b compact', Legend: 's align', Font: 's color face size', Pre: 'n width',
    Frame: 's name frameBorder marginHeight marginWidth scrolling;b noResize;u src longDesc', FrameSet: 's cols rows', TableCaption: 's align',
    TableCol: 's ch=char chOff=charoff', TableSection: 's align ch=char chOff=charoff vAlign', Param: 's name type value valueType', Source: 's type',
    Marquee: 's behavior bgColor direction height width;n hspace vspace loop:-1 scrollAmount:6 scrollDelay:85;b trueSpeed',
    Object: 's archive code codeType;n hspace vspace;b declare;u codeBase',
    Template: 'b shadowRootDelegatesFocus shadowRootClonable shadowRootSerializable'
  };
  function member(kind, k, a, dflt) {
    if (kind === 'b') return { get [k]() { return this.hasAttribute(a); }, set [k](v) { if (v) this.setAttribute(a, ''); else this.removeAttribute(a); } };
    if (kind === 'n') return { get [k]() { const v = parseInt(this.getAttribute(a), 10); return isFinite(v) ? v : +dflt || 0; }, set [k](v) { this.setAttribute(a, String(v | 0)); } };
    if (kind === 'u') return { get [k]() { const v = this.getAttribute(a); if (!v) return ''; try { return new g.URL(v, this.baseURI).href; } catch (e) { return v; } }, set [k](v) { this.setAttribute(a, String(v)); } };
    return { get [k]() { return this.getAttribute(a) || ''; }, set [k](v) { this.setAttribute(a, String(v)); } };
  }
  /* Where the member is only inherited (every element once had it) the interface declares its own. */
  const declare = (p, k, m) => { if (p && p !== P('HTMLElement') && !own(p, k)) K.mix(p, m); };
  for (const n of Object.keys(REF)) for (const row of REF[n].split(';')) {
    const l = row.split(' ');
    for (const s of l.slice(1)) { const [name, dflt] = s.split(':'), [k, a] = name.split('='); declare(H(n), k, member(l[0], k, a || K.lc(k), dflt)); }
  }
  const word = (p, k, l, bad) => { const a = K.lc(k); declare(p, k, { get [k]() { const v = K.lc(this.getAttribute(a) || ''); return l.includes(v) ? v : bad; }, set [k](v) { this.setAttribute(a, String(v)); } }); };
  word(H('Template'), 'shadowRootMode', ['open', 'closed'], ''); word(H('Template'), 'shadowRootSlotAssignment', ['named', 'manual'], 'named');
  word(H('Input'), 'colorSpace', ['limited-srgb', 'display-p3'], 'limited-srgb');
  K.fill(P('HTMLElement'), { get autocorrect() { return K.lc(this.getAttribute('autocorrect') || 'on') !== 'off'; }, set autocorrect(v) { this.setAttribute('autocorrect', v ? 'on' : 'off'); } });
  K.fill(H('Input'), { get textLength() { return String(this.value).length; }, get webkitEntries() { return []; } });
  K.fill(H('Marquee'), { start() {}, stop() {} });
  const VALID = 'valueMissing typeMismatch patternMismatch tooLong tooShort rangeUnderflow rangeOverflow stepMismatch badInput customError'.split(' ');
  const said = new WeakMap();
  K.fill(H('Object'), {
    get willValidate() { return false; }, get validationMessage() { return ''; }, checkValidity() { return true; }, reportValidity() { return true; }, setCustomValidity(error) { said.set(this, String(error)); },
    get validity() { const v = g.ValidityState ? Object.create(g.ValidityState.prototype) : {}, c = !!said.get(this); for (const k of VALID) Object.defineProperty(v, k, { value: k === 'customError' && c }); return Object.defineProperty(v, 'valid', { value: !c }); },
    get contentDocument() { return null; }, get contentWindow() { return null; }, getSVGDocument() { return null; }
  });
  for (const n of ['Embed', 'IFrame']) K.fill(H(n), { getSVGDocument() { return null; } });
  K.fill(H('Frame'), { get contentDocument() { return null; }, get contentWindow() { return null; } });

  /* ---- elements, documents, shadow roots ---- */
  K.fill(P('Element'), { mozMatchesSelector(selectors) { return this.matches(selectors); }, mozRequestFullScreen() { return this.requestFullscreen(); }, setCapture() {}, releaseCapture() {}, ariaNotify() {} });
  K.fill(d, {
    get mozFullScreen() { return d.fullscreenElement !== null; }, get fullscreen() { return d.fullscreenElement !== null; }, get mozFullScreenElement() { return d.fullscreenElement; }, get mozFullScreenEnabled() { return d.fullscreenEnabled; },
    mozCancelFullScreen() { return d.exitFullscreen(); }, get rootElement() { const e = d.documentElement; return e && e.localName === 'svg' ? e : null; }, get applets() { return d.createElement('p').getElementsByTagName('applet'); },
    releaseCapture() {}, ariaNotify() {}, exitPictureInPicture() { return Promise.reject(K.err('InvalidStateError', 'There is no picture-in-picture window')); },
    get activeViewTransition() { return null; }, get preferredStyleSheetSet() { return ''; }, get lastStyleSheetSet() { return null; }, get selectedStyleSheetSet() { return ''; }, enableStyleSheetsForSet() {}
  });
  if (g.Document && !g.Document.parseHTMLUnsafe) K.mix(g.Document, { parseHTMLUnsafe(html) { return new g.DOMParser().parseFromString(String(html), 'text/html'); } });
  K.fill(P('ShadowRoot'), {
    get clonable() { return false; }, get delegatesFocus() { return false; }, get serializable() { return false; }, get slotAssignment() { return 'named'; }, get pointerLockElement() { return null; },
    get pictureInPictureElement() { return null; }, getAnimations() { const all = d.getAnimations ? d.getAnimations() : []; return all.filter(a => a.effect && a.effect.target && a.effect.target.getRootNode() === this); }, getHTML() { return this.innerHTML; }, setHTMLUnsafe(html) { this.innerHTML = String(html); },
    get styleSheets() { return Array.from(this.querySelectorAll('style')).map(s => s.sheet).filter(Boolean); },
    elementsFromPoint(x, y) { return d.elementsFromPoint(x, y).filter(e => e.getRootNode() === this); }, elementFromPoint(x, y) { return this.elementsFromPoint(x, y)[0] || null; }
  });
  K.fill(P('Selection'), { getComposedRanges() { if (!this.rangeCount || !g.StaticRange) return []; const r = this.getRangeAt(0); return [new g.StaticRange({ startContainer: r.startContainer, startOffset: r.startOffset, endContainer: r.endContainer, endOffset: r.endOffset })]; }, get caretBidiLevel() { return null; }, set caretBidiLevel(v) {} });

  /* ---- media, screen, storage, geometry ---- */
  const M = P('HTMLMediaElement');
  if (M) {
    K.handlers(M, 'encrypted waitingforkey');
    K.fill(M, { get sinkId() { return ''; }, setSinkId(sinkId) { return String(sinkId) === '' ? Promise.resolve() : Promise.reject(K.err('NotFoundError', 'The object can not be found here.')); }, setMediaKeys(mediaKeys) { return mediaKeys === null ? Promise.resolve() : Promise.reject(new TypeError('Not a MediaKeys object')); } });
  }
  if (H('Video')) { K.handlers(H('Video'), 'enterpictureinpicture leavepictureinpicture'); K.fill(H('Video'), { requestPictureInPicture() { return Promise.reject(K.err('NotSupportedError', 'Picture-in-Picture is not available')); } }); }
  K.fill(P('ScreenOrientation'), { lock(orientation) { return Promise.reject(K.err('NotSupportedError', 'Operation is not supported')); }, unlock() {} });
  K.fill(P('Screen'), { get left() { return 0; }, get top() { return 0; }, get mozOrientation() { return this.orientation ? this.orientation.type : 'landscape-primary'; }, mozLockOrientation() { return false; }, mozUnlockOrientation() {} });
  K.fill(P('IDBTransaction'), { get durability() { return 'default'; } });
  for (const n of ['IDBObjectStore', 'IDBIndex']) K.fill(P(n), { mozGetAll(key, limit) { return this.getAll(key, limit); } });
  K.fill(P('IDBIndex'), { mozGetAllKeys(key, limit) { return this.getAllKeys(key, limit); } });
  K.fill(P('PerformanceTiming'), { toJSON() { const o = {}; for (const k in this) if (typeof this[k] === 'number') o[k] = this[k]; return o; } });
  K.fill(P('IntersectionObserver'), { get scrollMargin() { return '0px 0px 0px 0px'; } });
  for (const n of ['DOMMatrixReadOnly', 'DOMMatrix']) K.fill(P(n), { scale3d(scale, originX, originY, originZ) { return this.scale(scale, scale, scale, originX, originY, originZ); }, scaleNonUniform(scaleX, scaleY) { return this.scale(scaleX === undefined ? 1 : scaleX, scaleY === undefined ? 1 : scaleY); } });
  K.fill(P('DOMMatrix'), { scale3dSelf(scale, originX, originY, originZ) { return this.scaleSelf(scale, scale, scale, originX, originY, originZ); } });
  K.fill(P('DataTransfer'), { get mozCursor() { return 'auto'; }, set mozCursor(v) {}, get mozUserCancelled() { return false; }, get mozSourceNode() { return null; }, addElement() {} });
  K.fill(P('ClipboardItem'), { get presentationStyle() { return 'unspecified'; } });

  /* ---- KeyboardEvent.DOM_VK_*: "first code, names in a row" ---- */
  const VK = '3 CANCEL;6 HELP;8 BACK_SPACE TAB;12 CLEAR RETURN;16 SHIFT CONTROL ALT PAUSE CAPS_LOCK KANA;21 HANGUL EISU JUNJA FINAL HANJA;25 KANJI;27 ESCAPE CONVERT ' +
    'NONCONVERT ACCEPT MODECHANGE SPACE PAGE_UP PAGE_DOWN END HOME LEFT UP RIGHT DOWN SELECT PRINT EXECUTE PRINTSCREEN INSERT DELETE;48 0 1 2 3 4 5 6 7 8 9 ' +
    'COLON SEMICOLON LESS_THAN EQUALS GREATER_THAN QUESTION_MARK AT A B C D E F G H I J K L M N O P Q R S T U V W X Y Z WIN;93 CONTEXT_MENU;95 SLEEP ' +
    'NUMPAD0 NUMPAD1 NUMPAD2 NUMPAD3 NUMPAD4 NUMPAD5 NUMPAD6 NUMPAD7 NUMPAD8 NUMPAD9 MULTIPLY ADD SEPARATOR SUBTRACT DECIMAL DIVIDE F1 F2 F3 F4 F5 F6 F7 F8 ' +
    'F9 F10 F11 F12 F13 F14 F15 F16 F17 F18 F19 F20 F21 F22 F23 F24;144 NUM_LOCK SCROLL_LOCK WIN_OEM_FJ_JISHO WIN_OEM_FJ_MASSHOU WIN_OEM_FJ_TOUROKU ' +
    'WIN_OEM_FJ_LOYA WIN_OEM_FJ_ROYA;160 CIRCUMFLEX EXCLAMATION DOUBLE_QUOTE HASH DOLLAR PERCENT AMPERSAND UNDERSCORE OPEN_PAREN CLOSE_PAREN ASTERISK PLUS ' +
    'PIPE HYPHEN_MINUS OPEN_CURLY_BRACKET CLOSE_CURLY_BRACKET TILDE;181 VOLUME_MUTE VOLUME_DOWN VOLUME_UP;188 COMMA;190 PERIOD SLASH BACK_QUOTE;219 ' +
    'OPEN_BRACKET BACK_SLASH CLOSE_BRACKET QUOTE;224 META ALTGR;227 WIN_ICO_HELP WIN_ICO_00 PROCESSKEY WIN_ICO_CLEAR;233 WIN_OEM_RESET WIN_OEM_JUMP ' +
    'WIN_OEM_PA1 WIN_OEM_PA2 WIN_OEM_PA3 WIN_OEM_WSCTRL WIN_OEM_CUSEL WIN_OEM_ATTN WIN_OEM_FINISH WIN_OEM_COPY WIN_OEM_AUTO WIN_OEM_ENLW WIN_OEM_BACKTAB ' +
    'ATTN CRSEL EXSEL EREOF PLAY ZOOM;253 PA1 WIN_OEM_CLEAR';
  if (typeof g.KeyboardEvent === 'function') { const o = {}; for (const r of VK.split(';')) r.split(' ').forEach((w, i, l) => { if (i) o['DOM_VK_' + w] = +l[0] + i - 1; }); K.constants(g.KeyboardEvent, o); }

  /* ---- window ---- */
  const LINE = 19, PAGE = 0.9;
  const W = {
    scrollByLines(numLines) { g.scrollBy(0, LINE * (numLines | 0)); }, scrollByPages(numPages) { g.scrollBy(0, Math.round(PAGE * g.innerHeight) * (numPages | 0)); },
    dump() {}, updateCommands() {}, setResizable() {}
  };
  K.fill(g, W);
  if (typeof g.External !== 'function') {
    class External { constructor(k) { K.guard(k); } AddSearchProvider() {} IsSearchProviderInstalled() {} }
    K.expose(External); const e = new External(K.KEY);
    if (!('external' in g)) Object.defineProperty(g, 'external', { get() { return e; }, enumerable: true, configurable: true });
  }
})(globalThis);
