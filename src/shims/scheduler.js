/* Prioritized Task Scheduling (spec/js_web.md 11): one task a turn, the most urgent first. */
(function (g) {
  'use strict';
  const K = g.__kit, V = new WeakMap(), RANK = { 'user-blocking': 0, 'user-visible': 1, background: 2 };
  const soon = g.setTimeout, drop = g.clearTimeout, queue = [];
  let seq = 0, armed = false;
  const priority = p => { p = String(p); if (!(p in RANK)) throw new TypeError("'" + p + "' is not a valid value for enumeration TaskPriority."); return p; };
  const rankOf = t => RANK[t.signal && V.has(t.signal) ? V.get(t.signal).p : t.priority];
  function pump() {
    armed = false;
    let k = -1;
    for (let i = 0; i < queue.length; i++) if (k < 0 || rankOf(queue[i]) < rankOf(queue[k]) || (rankOf(queue[i]) === rankOf(queue[k]) && queue[i].n < queue[k].n)) k = i;
    if (k < 0) return;
    const t = queue.splice(k, 1)[0];
    arm(); t.go();
  }
  function arm() { if (!armed && queue.length) { armed = true; soon(pump, 0); } }
  function post(go, p, signal, delay) {
    return new Promise((res, rej) => {
      if (signal && signal.aborted) { rej(signal.reason); return; }
      let timer = 0;
      const t = { priority: p || 'user-visible', signal, n: 0, go() { if (signal) signal.removeEventListener('abort', stop); try { res(go()); } catch (e) { rej(e); } } };
      function stop() { drop(timer); const i = queue.indexOf(t); if (i >= 0) queue.splice(i, 1); rej(signal.reason); }
      if (signal) signal.addEventListener('abort', stop, { once: true });
      const enter = () => { t.n = ++seq; queue.push(t); arm(); };
      if (delay > 0) timer = soon(enter, delay); else enter();
    });
  }
  class Scheduler {
    constructor(k) { K.guard(k); }
    postTask(f, o) {
      if (typeof f !== 'function') return Promise.reject(new TypeError('Scheduler.postTask: Argument 1 is not callable.'));
      try { o = o || {}; return post(f, o.priority === undefined ? undefined : priority(o.priority), o.priority === undefined || !V.has(o.signal) ? o.signal : fixed(o.signal), +o.delay || 0); }
      catch (e) { return Promise.reject(e); }
    }
    yield() { return post(() => undefined, 'user-visible'); }
  }
  /* An explicit priority wins over the signal's, which still aborts. */
  function fixed(s) { return g.AbortSignal.any([s]); }
  K.expose(Scheduler);
  if (typeof g.AbortController === 'function' && typeof g.AbortSignal === 'function') {
    class TaskPriorityChangeEvent extends g.Event {
      constructor(type, o) { if (!o || o.previousPriority === undefined) throw new TypeError("TaskPriorityChangeEvent constructor: Missing required 'previousPriority' member of TaskPriorityChangeEventInit."); super(type, o); V.set(this, priority(o.previousPriority)); }
      get previousPriority() { return V.get(this); }
    }
    K.expose(TaskPriorityChangeEvent);
    const TaskSignal = K.expose(function TaskSignal() { throw new TypeError('Illegal constructor.'); }, 'TaskSignal');
    Object.setPrototypeOf(TaskSignal, g.AbortSignal); Object.setPrototypeOf(TaskSignal.prototype, g.AbortSignal.prototype);
    K.mix(TaskSignal.prototype, { get priority() { return V.get(this).p; } });
    K.handlers(TaskSignal.prototype, 'prioritychange');
    class TaskController extends g.AbortController {
      constructor(o) { super(); const p = o && o.priority !== undefined ? priority(o.priority) : 'user-visible'; Object.setPrototypeOf(this.signal, TaskSignal.prototype); V.set(this.signal, { p }); }
      setPriority(p) {
        p = priority(p); const s = V.get(this.signal), was = s.p; if (was === p) return;
        s.p = p; this.signal.dispatchEvent(new TaskPriorityChangeEvent('prioritychange', { previousPriority: was }));
      }
    }
    K.expose(TaskController);
  }
  Object.defineProperty(g, 'scheduler', { value: new Scheduler(K.KEY), writable: true, configurable: true, enumerable: true });
})(globalThis);
