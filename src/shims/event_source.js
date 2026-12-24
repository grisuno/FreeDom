/* Server-sent events (HTML 9.2, spec/js_web.md 10) over the gated fetch: a connection is one request,
 * and a server that ends it is asked again after its retry time. */
(function (g) {
  'use strict';
  const K = g.__kit, V = new WeakMap();
  if (typeof g.EventSource === 'function') return;
  class EventSource extends g.EventTarget {
    constructor(url, o) { super(); let u; try { u = new g.URL(String(url), g.location.href).href; } catch (e) { throw K.err('SyntaxError', 'An invalid or illegal string was specified'); } const s = { url: u, cred: !!(o && o.withCredentials), state: 0, id: '', retry: 5000 }; V.set(this, s); K.later(() => this.#open()); }
    get url() { return V.get(this).url; } get withCredentials() { return V.get(this).cred; } get readyState() { return V.get(this).state; } close() { V.get(this).state = 2; }
    #fail() { V.get(this).state = 2; this.dispatchEvent(new g.Event('error')); }
    #again() { const s = V.get(this); if (s.state === 2) return; s.state = 0; this.dispatchEvent(new g.Event('error')); g.setTimeout(() => this.#open(), s.retry); }
    async #open() {
      const s = V.get(this); if (s.state === 2) return; let r;
      try { const h = { Accept: 'text/event-stream' }; if (s.id) h['Last-Event-ID'] = s.id; r = await g.fetch(s.url, { headers: h, cache: 'no-store', credentials: s.cred ? 'include' : 'same-origin' }); } catch (e) { this.#again(); return; }
      if (s.state === 2) return; if (r.status !== 200 || !/^text\/event-stream\b/i.test(r.headers.get('content-type') || '')) { this.#fail(); return; }
      s.state = 1; this.dispatchEvent(new g.Event('open')); let text; try { text = await r.text(); } catch (e) { this.#again(); return; } this.#feed(text.replace(/^\uFEFF/, '')); this.#again();
    }
    #feed(text) {
      const s = V.get(this), origin = new g.URL(s.url).origin; let data = [], type = '', id = s.id;
      for (const line of text.split(/\r\n|\r|\n/)) {
        if (line === '') { s.id = id; if (data.length && s.state === 1) this.dispatchEvent(new g.MessageEvent(type || 'message', { data: data.join('\n'), origin, lastEventId: s.id })); data = []; type = ''; continue; }
        const c = line.indexOf(':'); if (c === 0) continue; const f = c < 0 ? line : line.slice(0, c), v = c < 0 ? '' : line.slice(c + 1).replace(/^ /, '');
        if (f === 'data') data.push(v); else if (f === 'event') type = v; else if (f === 'id') { if (!v.includes('\0')) id = v; } else if (f === 'retry' && /^\d+$/.test(v)) s.retry = Math.min(+v, 3600000);
      }
    }
  }
  K.constants(EventSource, { CONNECTING: 0, OPEN: 1, CLOSED: 2 }); K.handlers(EventSource.prototype, 'open message error'); K.expose(EventSource);
})(globalThis);
