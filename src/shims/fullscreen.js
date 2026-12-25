/* The Fullscreen API's page half (spec/fullscreen.md). The window decides: a request is recorded with an id and
 * settles with its answer, and it can take the screen back at any time. An element in it carries the host mark
 * data-fzt="f", which the cascade answers :fullscreen from. */
(function (g) {
  'use strict';
  const K = g.__kit, d = g.document, MARK = 'data-fzt', OP = 21;
  if (!d) return;
  const stack = [], asked = new Map(), leaving = [];
  let seq = 0, watch = null;
  const allowed = () => !!g.__wsOps && g.parent === g;
  const ready = e => allowed() && e.isConnected && K.lc(e.localName || '') !== 'dialog' && e.getAttribute(MARK) !== 'p';
  const tell = what => { g.__wsOps.push([OP, ++seq, what]); return seq; };
  const fire = (e, type) => (e.isConnected ? e : d).dispatchEvent(new g.Event(type, { bubbles: true, composed: true }));
  const top = () => stack.length ? stack[stack.length - 1] : null;
  /* What a tree sees of an element: itself, or the host its shadow tree hangs from. */
  const seen = root => { let e = top(); while (e) { const r = e.getRootNode(); if (r === root) return e; e = r.host || null; } return null; };
  const refuse = (e, no) => { fire(e, 'fullscreenerror'); no(new TypeError('Fullscreen request denied')); };
  /* Handlers measure the element: they run once it has been laid out over the screen, or after SETTLE tries. */
  const SETTLE = 12, FRAME_MS = 16;
  function laid(e, then, tries) {
    const w = e.getBoundingClientRect().width;
    if (!w || w >= g.innerWidth || !tries || top() !== e) then(); else g.setTimeout(() => laid(e, then, tries - 1), FRAME_MS);
  }
  function enter(e, ok) {
    if (top() === e) { ok(); return; }
    const i = stack.indexOf(e); if (i >= 0) stack.splice(i, 1);
    stack.push(e); e.setAttribute(MARK, 'f');
    if (!watch) { watch = new g.MutationObserver(() => { if (stack.length && !top().isConnected) tell('0'); }); watch.observe(d, { childList: true, subtree: true }); }
    laid(e, () => { if (top() === e) fire(e, 'fullscreenchange'); ok(); }, SETTLE);
  }
  function left() {
    const e = top(); if (watch) { watch.disconnect(); watch = null; }
    for (const x of stack.splice(0)) x.removeAttribute(MARK);
    if (e) fire(e, 'fullscreenchange');
    for (const f of leaving.splice(0)) f();
  }
  Object.defineProperty(g, '__fsEvent', { configurable: true, value(id, kind, code, text) {
    if (id === 0) { left(); return 1; }
    const a = asked.get(id); if (!a) { if (text === '1' && !stack.length) tell('0'); return 0; }
    asked.delete(id);
    if (text === '1' && ready(a.e)) enter(a.e, a.ok); else { refuse(a.e, a.no); if (text === '1' && !stack.length) tell('0'); }
    return 1;
  } });
  K.mix(K.proto('Element'), {
    requestFullscreen() {
      return new Promise((ok, no) => {
        if (!ready(this)) { g.setTimeout(() => refuse(this, no), 0); return; }
        asked.set(tell('1'), { e: this, ok, no });
      });
    }
  });
  K.mix(d, {
    get fullscreenEnabled() { return allowed(); }, get fullscreenElement() { return seen(d); },
    exitFullscreen() {
      if (!stack.length) return Promise.reject(new TypeError('Not in fullscreen mode'));
      if (stack.length > 1) { const e = stack.pop(); e.removeAttribute(MARK); fire(e, 'fullscreenchange'); return Promise.resolve(); }
      return new Promise(ok => { leaving.push(ok); tell('0'); });
    }
  });
  if (K.proto('ShadowRoot')) K.mix(K.proto('ShadowRoot'), { get fullscreenElement() { return seen(this); }, get mozFullScreenElement() { return seen(this); } });
})(globalThis);
