/* Event handler content attributes (spec/js_dom.md "Manejadores en línea"): on<type>="..." compiled when it is
 * first needed. Only a page of an allow and js host whose CSP admits them gets this script. */
(function (g) {
  'use strict';
  const F = g.Function, d = g.document, D = __dom, seen = new Map();
  /* A handler written on <body> that belongs to the window (HTML 8.1.8.2). */
  const WINDOW = new Set(('afterprint beforeprint beforeunload hashchange languagechange message messageerror offline online pagehide pageshow popstate ' +
    'rejectionhandled storage unhandledrejection unload blur error focus load resize scroll').split(' '));
  const bodyOf = () => { const b = d.body; return b && String(b.localName).toLowerCase() === 'body' ? b : null; };

  /* The body sees the element, its form and the document before the globals. */
  function compile(raw, type, el, win) {
    try {
      F('event', raw);                       /* on its own first: it may not close the scopes below */
      const args = win && type === 'error' ? 'event,source,lineno,colno,error' : 'event', form = win ? null : el.form;
      const src = 'return function on' + type + '(' + args + ') {\n' + raw + '\n}';
      return win ? F(src)() : F('with(arguments[0])with(arguments[1])with(arguments[2]){' + src + '}')(d, form || {}, el);
    } catch (e) { g.__reportError(e); return null; }
  }

  g.__attrSync = function (key, type) {
    const win = key === 'w';
    if (!win && key.charAt(0) !== 'n') return;
    let el = null, h;
    if (win) { if (!WINDOW.has(type) || !(el = bodyOf())) return; h = el._h; } else h = Number(key.slice(1));
    const id = key + ' ' + type, raw = D.getAttribute(h, 'on' + type), was = seen.has(id) ? seen.get(id) : null;
    if (raw === was) return;
    if (!win && WINDOW.has(type) && String(D.tagName(h)).toLowerCase() === 'body') return;
    seen.set(id, raw);
    g.__evSlot(key, type, raw === null ? null : compile(raw, type, el || g.__wrap(h), win));
  };

  /* Before DOMContentLoaded: what the parsed page wrote for loads the parser itself did. */
  g.__inlineBegin = function () {
    const b = bodyOf();
    for (const t of ['load', 'error']) if (b && typeof g['on' + t] !== 'function') {
      const raw = b.getAttribute('on' + t);
      if (raw !== null) g['on' + t] = compile(raw, t, b, true);
    }
    for (const l of d.querySelectorAll('link[onload][href]')) if (/(^|\s)(stylesheet|preload|modulepreload)(\s|$)/i.test(l.getAttribute('rel') || '')) l.dispatchEvent(g.__evSet(new g.Event('load'), { trusted: true }));
    for (const i of d.querySelectorAll('img[onload],img[onerror]')) void i.complete;      /* asking starts it */
  };
})(globalThis);
