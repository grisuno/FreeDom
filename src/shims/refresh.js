/* <meta http-equiv=refresh> (HTML 4.2.5.3, spec/js_dom.md 7e.2): once the document has loaded, and after its
 * delay, the page goes where it says, as its own script would. */
(function (g) {
  'use strict';
  const d = g.document;
  if (!d) return;
  const wait = g.setTimeout, MOST = 2147483;
  /* [seconds, address or ''], or null when the text says nothing. */
  function parse(text) {
    const m = /^\s*(\d+|(?=\.))[\d.]*(?:\s*[;,]\s*|\s+|$)([^]*)$/.exec(text);
    if (!m) return null;
    let to = m[2].replace(/^url\s*=\s*/i, '');
    const q = to[0];
    if (q === '"' || q === "'") { const end = to.indexOf(q, 1); to = end < 0 ? to.slice(1) : to.slice(1, end); }
    return [Math.min(Number(m[1]) || 0, MOST), to.trim()];
  }
  g.addEventListener('load', () => {
    for (const e of d.querySelectorAll('meta[http-equiv][content]')) {
      if (e.getAttribute('http-equiv').toLowerCase() !== 'refresh' || e.closest('noscript')) continue;
      const r = parse(e.getAttribute('content'));
      if (!r) continue;
      let to;
      try { to = new g.URL(r[1], d.baseURI); } catch (x) { continue; }
      if (to.protocol === 'javascript:') continue;
      const l = g.location;                                     /* it came after this script */
      wait(() => r[1] === '' || to.href === l.href ? l.reload() : l.replace(to.href), r[0] * 1000);
      return;                                                   /* the first one that says something */
    }
  });
})(globalThis);
