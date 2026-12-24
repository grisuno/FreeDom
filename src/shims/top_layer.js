/* Popover API, <dialog>'s modal half, invoker commands and CloseWatcher (HTML 6.12, 6.13, 4.11.4).
 * An element in the top layer carries the host mark data-fzt ("p" popover, "m" modal), which the
 * cascade answers :popover-open / :modal from and the UA sheet positions (spec/js_web.md 3). */
(function (g) {
  'use strict';
  const K = g.__kit, d = g.document, HP = K.proto('HTMLElement'), DP = K.proto('HTMLDialogElement');
  if (!HP) return;
  const MARK = 'data-fzt', state = new WeakMap(), autos = [], modals = [], watchers = [];
  const mark = (e, v) => { if (v) e.setAttribute(MARK, v); else e.removeAttribute(MARK); };
  const open = e => e.getAttribute(MARK) === 'p';
  const kind = e => { const v = e.getAttribute('popover'); if (v === null) return null; const l = K.lc(v); return l === '' || l === 'auto' ? 'auto' : l === 'hint' ? 'hint' : 'manual'; };
  const toggled = (e, type, was, is, source, cancelable) => e.dispatchEvent(new g.ToggleEvent(type, { oldState: was, newState: is, cancelable: !!cancelable, source: source || null }));
  const queueToggle = (e, was, is, source) => { const s = state.get(e) || {}; state.set(e, s); if (s.queued) { s.queued.is = is; return; } s.queued = { was, is }; g.setTimeout(() => { const q = s.queued; s.queued = null; toggled(e, 'toggle', q.was, q.is, source); }, 0); };
  function check(e, want) {
    if (kind(e) === null) throw K.err('NotSupportedError', 'Element does not have the popover attribute');
    if (want !== open(e)) return false;
    if (!e.isConnected) throw K.err('InvalidStateError', 'Element is not connected');
    if (K.lc(e.tagName) === 'dialog' && e.getAttribute(MARK) === 'm') throw K.err('InvalidStateError', 'The dialog is already open as modal');
    return true;
  }
  /* The open auto popover an element belongs to: by containment, or through the control that opened it. */
  function owner(n) {
    for (let i = autos.length - 1; i >= 0; i--) { const p = autos[i], s = state.get(p); if (p.contains(n) || (s && s.source && s.source.contains(n))) return i; }
    return -1;
  }
  const hideAbove = i => { while (autos.length - 1 > i) { const p = autos[autos.length - 1]; hide(p, true); if (autos[autos.length - 1] === p) autos.pop(); } };
  function show(e, source) {
    if (!check(e, false)) return;
    if (!toggled(e, 'beforetoggle', 'closed', 'open', source, true) || !check(e, false)) return;
    const k = kind(e), s = state.get(e) || {}; state.set(e, s);
    if (k === 'auto') { hideAbove(Math.max(owner(e.parentNode || e), source ? owner(source) : -1)); if (!check(e, false)) return; }
    s.source = source || null; s.focus = d.activeElement;
    mark(e, 'p'); if (k !== 'manual') autos.push(e);
    const f = e.hasAttribute('autofocus') ? e : e.querySelector('[autofocus]'); if (f) f.focus();
    queueToggle(e, 'closed', 'open', source);
  }
  function hide(e, events, source) {
    if (!check(e, true)) return;
    const at = autos.indexOf(e); if (at >= 0) hideAbove(at);
    if (events) toggled(e, 'beforetoggle', 'open', 'closed', source);
    if (!open(e)) return;
    const i = autos.indexOf(e); if (i >= 0) autos.splice(i, 1);
    mark(e, null); queueToggle(e, 'open', 'closed', source);
    const s = state.get(e); if (s && s.focus && e.contains(d.activeElement) && s.focus.isConnected) s.focus.focus();
  }
  const src = o => (o && typeof o === 'object' && o.source) || null;
  K.mix(HP, {
    get popover() { return kind(this); },
    set popover(v) { if (v === null || v === undefined) this.removeAttribute('popover'); else this.setAttribute('popover', String(v)); },
    showPopover(o) { show(this, src(o)); },
    hidePopover() { hide(this, true); },
    togglePopover(o) { const f = typeof o === 'boolean' ? o : o && o.force; if (open(this) && f !== true) hide(this, true); else if (!open(this) && f !== false) show(this, src(o)); else check(this, open(this)); return open(this); }
  });

  /* ---- dialog ---- */
  const returned = new WeakMap(), before = new WeakMap();
  function closeDialog(e, v, source) {
    if (!e.hasAttribute('open')) return;
    toggled(e, 'beforetoggle', 'open', 'closed', source); if (!e.hasAttribute('open')) return;
    const i = modals.indexOf(e), had = i >= 0; if (had) modals.splice(i, 1);
    if (e.getAttribute(MARK) === 'm') mark(e, null);
    e.removeAttribute('open'); queueToggle(e, 'open', 'closed', source); if (v !== undefined) returned.set(e, String(v));
    const f = before.get(e); before.delete(e); if (f && f.isConnected && f !== d.body) f.focus();
    g.setTimeout(() => e.dispatchEvent(new g.Event('close')), 0);
  }
  function openDialog(e, modal, source) {
    if (e.hasAttribute('open')) { if (!modal && e.getAttribute(MARK) !== 'm') return; if (modal && e.getAttribute(MARK) === 'm') return; throw K.err('InvalidStateError', modal ? 'Dialog element already has an \'open\' attribute' : 'Dialog element is already modal.'); }
    if (modal && !e.isConnected) throw K.err('InvalidStateError', 'Dialog element is not connected');
    if (modal && open(e)) throw K.err('InvalidStateError', 'Dialog element is already an open popover.');
    if (!toggled(e, 'beforetoggle', 'closed', 'open', source, true) || e.hasAttribute('open')) return;
    before.set(e, d.activeElement); if (modal) { mark(e, 'm'); modals.push(e); }
    e.setAttribute('open', ''); queueToggle(e, 'closed', 'open', source); hideAbove(owner(e));
    const f = e.querySelector('[autofocus]') || (modal ? e.querySelector('button:not([disabled]),input:not([disabled]):not([type=hidden]),select:not([disabled]),textarea:not([disabled]),a[href],[tabindex]') : null); if (f) f.focus();
  }
  function requestClose(e, v, source) { if (e.hasAttribute('open') && e.dispatchEvent(new g.Event('cancel', { cancelable: true }))) closeDialog(e, v, source); }
  K.mix(DP, {
    get returnValue() { return returned.get(this) || ''; }, set returnValue(v) { returned.set(this, String(v)); },
    get closedBy() { const v = K.lc(this.getAttribute('closedby') || ''); return v === 'any' || v === 'none' || v === 'closerequest' ? v : this.getAttribute(MARK) === 'm' ? 'closerequest' : 'none'; },
    set closedBy(v) { this.setAttribute('closedby', String(v)); },
    show() { openDialog(this, false); }, showModal() { openDialog(this, true); },
    close(v) { closeDialog(this, v); }, requestClose(v) { requestClose(this, v); }
  });

  /* ---- invokers ---- */
  const byId = (e, a) => { const id = e.getAttribute(a); return id ? (e.getRootNode && e.getRootNode().getElementById ? e.getRootNode() : d).getElementById(id) : null; };
  const explicit = new WeakMap();
  const target = (e, k, a) => { const m = explicit.get(e); return m && m[k] && m[k].isConnected ? m[k] : byId(e, a); };
  const setTarget = (e, k, a, v) => { let m = explicit.get(e); if (!m) explicit.set(e, m = {}); m[k] = v; if (v) e.setAttribute(a, v.id || ''); else e.removeAttribute(a); };
  for (const P of [K.proto('HTMLButtonElement'), K.proto('HTMLInputElement')]) K.mix(P, {
    get popoverTargetElement() { return target(this, 'p', 'popovertarget'); }, set popoverTargetElement(v) { setTarget(this, 'p', 'popovertarget', v); },
    get popoverTargetAction() { const v = K.lc(this.getAttribute('popovertargetaction') || ''); return v === 'show' || v === 'hide' ? v : 'toggle'; },
    set popoverTargetAction(v) { this.setAttribute('popovertargetaction', String(v)); }
  });
  const COMMANDS = ['toggle-popover', 'show-popover', 'hide-popover', 'close', 'request-close', 'show-modal'];
  K.mix(K.proto('HTMLButtonElement'), {
    get commandForElement() { return target(this, 'c', 'commandfor'); }, set commandForElement(v) { setTarget(this, 'c', 'commandfor', v); },
    get command() { const v = this.getAttribute('command') || '', l = K.lc(v); return v.startsWith('--') ? v : COMMANDS.includes(l) ? l : ''; }, set command(v) { this.setAttribute('command', String(v)); }
  });
  const command = (e, t, c) => {
    if (!c || !t.dispatchEvent(new g.CommandEvent('command', { command: c, source: e, cancelable: true })) || c.startsWith('--')) return;
    if (c.endsWith('-popover')) { if (kind(t) === null) return; if (open(t) ? c !== 'show-popover' : false) hide(t, true, e); else if (!open(t) && c !== 'hide-popover') show(t, e); return; }
    if (K.lc(t.tagName) !== 'dialog') return;
    const v = e.hasAttribute('value') ? e.getAttribute('value') : undefined;
    if (c === 'show-modal') { if (!t.hasAttribute('open')) openDialog(t, true, e); } else if (c === 'close') closeDialog(t, v, e); else requestClose(t, v, e);
  };
  g.addEventListener('click', ev => {
    if (ev.defaultPrevented || !ev.target || !ev.target.closest) return;
    const e = ev.target.closest('button,input'); if (!e || e.hasAttribute('disabled')) return;
    const c = e.commandForElement; if (c) { command(e, c, e.command); return; }
    const t = e.popoverTargetElement; if (!t || kind(t) === null) return;
    const a = e.popoverTargetAction; if (open(t)) { if (a !== 'show') hide(t, true, e); } else if (a !== 'hide') show(t, e);
  });
  g.addEventListener('submit', ev => {
    const f = ev.target, s = ev.submitter; if (ev.defaultPrevented || !f || !f.closest) return;
    if (K.lc((s && s.getAttribute('formmethod')) || f.getAttribute('method') || '') !== 'dialog') return;
    const e = f.closest('dialog'); if (e) closeDialog(e, s && s.hasAttribute('value') ? s.getAttribute('value') : undefined, s);
  });
  /* The user's own press outside, and Escape. */
  g.addEventListener('mousedown', ev => {
    if (!ev.isTrusted || !ev.target || ev.target.nodeType !== 1) return;
    if (autos.length) hideAbove(owner(ev.target));
    const m = modals[modals.length - 1] || null, e = m && m.closedBy === 'any' ? m : null;
    if (e && !autos.length) { const r = e.getBoundingClientRect(), out = ev.target === e ? ev.clientX < r.left || ev.clientX > r.right || ev.clientY < r.top || ev.clientY > r.bottom : !e.contains(ev.target); if (out && (r.width || r.height)) requestClose(e); }
  }, true);
  g.addEventListener('keydown', ev => {
    if (!ev.isTrusted || ev.key !== 'Escape' || ev.defaultPrevented) return;
    if (watchers.length) { watchers[watchers.length - 1].requestClose(); return; }
    if (autos.length) { hide(autos[autos.length - 1], true); return; }
    const m = modals[modals.length - 1]; if (m && m.closedBy !== 'none') requestClose(m);
  });
  class CloseWatcher extends g.EventTarget {
    #on = true;
    constructor(o) { super(); watchers.push(this); if (o && o.signal) { if (o.signal.aborted) this.destroy(); else o.signal.addEventListener('abort', () => this.destroy()); } }
    requestClose() { if (this.#on && this.dispatchEvent(new g.Event('cancel', { cancelable: true }))) this.close(); }
    close() { if (!this.#on) return; this.destroy(); this.dispatchEvent(new g.Event('close')); }
    destroy() { this.#on = false; const i = watchers.indexOf(this); if (i >= 0) watchers.splice(i, 1); }
  }
  K.handlers(CloseWatcher.prototype, 'cancel close');
  K.expose(CloseWatcher);
})(globalThis);
