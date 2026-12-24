/* The events of CSS animations and transitions (spec/motion.md 5). The worker tells what will happen
 * to a node and when; a page that listens hears it from its own timers. */
(function (g) {
  'use strict';
  const G = ['opacity', 'transform', 'background-color', 'background-position-x', 'color', 'width', 'height', 'min-width', 'min-height', 'max-width', 'max-height',
    'top', 'right', 'bottom', 'left', 'margin-top', 'margin-right', 'margin-bottom', 'margin-left', 'padding-top', 'padding-right', 'padding-bottom', 'padding-left',
    'visibility', 'box-shadow', 'border-top-color border-right-color border-bottom-color border-left-color',
    'border-top-left-radius border-top-right-radius border-bottom-right-radius border-bottom-left-radius', 'filter'];
  const T = ['transitionrun', 'transitionstart', 'transitionend', 'animationstart', 'animationiteration', 'animationend'];
  const later = g.setTimeout, drop = g.clearTimeout, fire = g.__dispatchEvent, pending = new Map();
  const hash = s => { let h = 2166136261; for (const c of unescape(encodeURIComponent(s))) h = Math.imul(h ^ c.charCodeAt(0), 16777619) >>> 0; return h || 1; };
  function nameOf(n, pseudo, what) {
    const e = g.__wrap(n), list = e ? String(g.getComputedStyle(e, pseudo || null).animationName || '') : '';
    for (const s of list.split(',')) { const t = s.trim().replace(/^(['"])(.*)\1$/, '$2'); if (hash(t) === what) return t; }
    return '';
  }
  g.__hostMotion = function (n, after, ev, anim, what, delay, elapsed) {
    const key = n + (after < 0 ? '' : after ? 'a' : 'b') + (anim ? 'n' : 't') + what, pseudo = after < 0 ? '' : after ? '::after' : '::before';
    let q = pending.get(key);
    if (ev === 6) {
      if (!q) return 0;
      for (const id of q.ids) drop(id);
      pending.delete(key);
      if (q.live) q.say(anim ? 'animationcancel' : 'transitioncancel', (Date.now() - q.live) / 1000);
      return 0;
    }
    if (!q) {
      const say = anim
        ? (type, t) => fire(n, type, { animationName: nameOf(n, pseudo, what), elapsedTime: t, pseudoElement: pseudo })
        : (type, t) => { for (const p of G[31 - Math.clz32(what)].split(' ')) fire(n, type, { propertyName: p, elapsedTime: t, pseudoElement: pseudo }); };
      pending.set(key, q = { ids: [], live: 0, say });
    }
    q.ids.push(later(() => {
      if (ev === 0 || ev === 3) q.live = Date.now();
      if (ev === 2 || ev === 5) pending.delete(key);
      q.say(T[ev], elapsed / 1000);
    }, Math.max(0, delay)));
    return 0;
  };
})(globalThis);
