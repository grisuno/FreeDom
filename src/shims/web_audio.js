/* Web Audio (spec/web_audio.md) over the engine in __waN: nodes and contexts are numbers there and WebIDL
 * objects here. Only for a trusted page. */
(function (g) {
  'use strict';
  const K = g.__kit, N = g.__waN, V = new WeakMap(), KEY = K.KEY; delete g.__waN;
  const later = g.setTimeout, clock = Date.now, FMAX = 3.4028234663852886e38;
  const LEAD = 0.18, BUSY_MS = 20, IDLE_MS = 100, OFFLINE_STEP = 512;
  const O = { NODE: 0, CONNECT: 1, CONNECT_P: 2, CUT: 3, SET: 4, PSET: 5, PGET: 6, KRATE: 7, CANCEL: 8, START: 9, STOP: 10, SHARE: 11, TIME: 12, ENDED: 13, REDUCTION: 14, DUE: 15, EVENT: 16 };
  const KIND = { GAIN: 1, OSC: 2, BUFFER: 3, CONST: 4, BIQUAD: 5, DELAY: 6, PAN: 7, ANALYSER: 8, SHAPER: 9, SPLITTER: 10, MERGER: 11, COMPRESSOR: 12, CONVOLVER: 13, PANNER: 14, IIR: 15, SCRIPT: 16 };
  const P = { TYPE: 0, LOOP: 1, LSTART: 2, LEND: 3, COUNT: 4, MODE: 5, DISCRETE: 6, FFT: 7, SMOOTH: 8, MIN_DB: 9, MAX_DB: 10, NORM: 11, MODEL: 12, REF: 13, MAX: 14, ROLL: 15, CIN: 16, COUT: 17, CGAIN: 18, ORPHAN: 19 };
  const MODES = ['max', 'clamped-max', 'explicit'], OSC = ['sine', 'square', 'sawtooth', 'triangle', 'custom'];
  const FILTERS = ['lowpass', 'highpass', 'bandpass', 'lowshelf', 'highshelf', 'peaking', 'notch', 'allpass'], MODELS = ['linear', 'inverse', 'exponential'];

  const S = o => { const s = V.get(o); if (!s) throw new TypeError('Illegal invocation'); return s; };
  const num = (v, what) => { v = +v; if (!isFinite(v)) throw new TypeError(`${what || 'Value'} is not a finite floating-point value.`); return v; };
  const time = (v, what) => { v = num(v, what); if (v < 0) throw new RangeError(`${what} must be a non-negative number`); return v; };
  const bad = (n, m) => { throw K.err(n, m); };
  const C = (c, op, a, b, d, e, f, h) => c.slot < 0 ? -1 : N.call(c.slot, op, a, b, d, e, f, h);
  const gone = new FinalizationRegistry(h => { if (h.id === 0) release(h.c); else if (h.c.slot >= 0) C(h.c, O.SET, h.id, P.ORPHAN, 1); });

  /* ---- samples ---- */
  function plane(b, i) { const s = S(b); i = i >>> 0; if (i >= s.d.length) bad('IndexSizeError', `Channel number (${i}) out of range`); return s.d[i]; }
  class AudioBuffer {
    constructor(o) {
      if (!o || typeof o !== 'object') throw new TypeError('AudioBuffer constructor: Argument 1 is required.');
      const n = o.length >>> 0, ch = o.numberOfChannels === undefined ? 1 : o.numberOfChannels >>> 0, rate = num(o.sampleRate, 'sampleRate');
      if (n < 1 || ch < 1 || ch > 32 || rate < 8000 || rate > 192000) bad('NotSupportedError', 'The number of channels, the length or the sample rate is outside the supported range');
      const d = []; for (let i = 0; i < ch; i++) d.push(new Float32Array(n)); V.set(this, { d, n, rate, seen: false, held: new Map() });
    }
    get sampleRate() { return S(this).rate; } get length() { return S(this).n; } get duration() { const s = S(this); return s.n / s.rate; } get numberOfChannels() { return S(this).d.length; }
    getChannelData(i) { const d = plane(this, i); S(this).seen = true; return d; }
    copyFromChannel(to, i, at) { const d = plane(this, i); at = at >>> 0; if (at < d.length) to.set(d.subarray(at, at + Math.min(to.length, d.length - at))); }
    copyToChannel(from, i, at) { const d = plane(this, i), s = S(this); at = at >>> 0; for (const [c, id] of s.held) C(c, O.SET, id, P.ORPHAN, 1); s.held.clear(); if (at < d.length) d.set(from.subarray(0, d.length - at), at); }
  }
  K.expose(AudioBuffer);
  function makeBuffer(d, rate) { const b = Object.create(AudioBuffer.prototype); V.set(b, { d, n: d[0].length, rate, seen: false, held: new Map() }); return b; }
  /* A buffer the page cannot write to is copied to the engine once and shared by every source that plays it. */
  function load(s, buf) {
    const b = S(buf), c = s.c, put = id => { if (N.data(c.slot, id, b.d, b.rate) !== 0) bad('NotSupportedError', 'The buffer is too large'); };
    if (b.seen) { put(s.id); return; }
    let id = b.held.get(c);
    if (!id) { id = C(c, O.NODE, KIND.BUFFER, 0, 0); if (!(id > 0)) { put(s.id); return; } put(id); b.held.set(c, id); gone.register(buf, { c, id }); }
    if (C(c, O.SHARE, s.id, id) !== 0) put(s.id);
  }

  /* ---- parameters ---- */
  class AudioParam {
    constructor(k, node, id, p, def, lo, hi, fixed) { K.guard(k); V.set(this, { node, c: node ? S(node).c : null, id, p, def, lo, hi, rate: 'a-rate', fixed }); }
    get value() { const s = S(this); return s.last !== undefined && s.c.slot < 0 ? s.last : Math.fround(C(s.c, O.PGET, s.id, s.p)); }
    set value(v) { const s = S(this); v = s.last = Math.fround(num(v)); if (C(s.c, O.PSET, s.id, s.p, v) !== 0 && s.c.slot >= 0) bad('NotSupportedError', 'Can\'t add events during a curve event'); }
    get defaultValue() { return S(this).def; } get minValue() { return S(this).lo; } get maxValue() { return S(this).hi; }
    get automationRate() { return S(this).rate; }
    set automationRate(v) { const s = S(this); if (v !== 'a-rate' && v !== 'k-rate') return; if (s.fixed && v !== s.rate) bad('InvalidStateError', 'The automation rate of this parameter cannot change'); s.rate = v; C(s.c, O.KRATE, s.id, s.p, v === 'k-rate' ? 1 : 0); }
    #ev(type, v, t, x) { const s = S(this); if (C(s.c, O.EVENT, s.id, s.p, type, v, t, x || 0) !== 0 && s.c.slot >= 0) bad('NotSupportedError', 'Can\'t add events during a curve event'); return this; }
    setValueAtTime(v, t) { return this.#ev(0, num(v), time(t, 'startTime')); }
    linearRampToValueAtTime(v, t) { return this.#ev(1, num(v), time(t, 'endTime')); }
    exponentialRampToValueAtTime(v, t) { v = num(v); if (v === 0) throw new RangeError('The value passed to exponentialRampToValueAtTime must be non-zero.'); return this.#ev(2, v, time(t, 'endTime')); }
    setTargetAtTime(v, t, x) { return this.#ev(3, num(v), time(t, 'startTime'), time(x, 'timeConstant')); }
    setValueCurveAtTime(cv, t, x) {
      const s = S(this), a = Float32Array.from(cv); t = time(t, 'startTime'); x = num(x, 'duration'); if (x <= 0) throw new RangeError('duration must be positive');
      if (a.length < 2) bad('InvalidStateError', 'Curve length must be at least 2'); a.forEach(q => num(q));
      if (N.curve(s.c.slot, s.id, s.p, t, x, a) !== 0 && s.c.slot >= 0) bad('NotSupportedError', 'Can\'t add a curve event over other events'); return this;
    }
    cancelScheduledValues(t) { const s = S(this); C(s.c, O.CANCEL, s.id, s.p, time(t, 'startTime'), 0); return this; }
    cancelAndHoldAtTime(t) { const s = S(this); C(s.c, O.CANCEL, s.id, s.p, time(t, 'cancelTime'), 1); return this; }
  }
  K.expose(AudioParam);
  const param = (node, p, def, lo, hi, rate, fixed) => { const s = S(node), q = new AudioParam(KEY, node, s.id, p, Math.fround(def), Math.fround(lo), Math.fround(hi), fixed); if (rate === 'k') S(q).rate = 'k-rate'; return q; };

  /* ---- nodes ---- */
  class AudioNode extends g.EventTarget {
    constructor(k, ctx, kind, n, x, o) {
      if (k !== KEY) throw new TypeError('Illegal constructor.');
      if (!(ctx instanceof BaseAudioContext)) throw new TypeError('Argument 1 does not implement interface BaseAudioContext.');
      super(); const c = S(ctx);
      const id = kind === 0 ? 1 : C(c, O.NODE, kind, n || 0, x || 0);
      if (kind !== 0 && c.slot >= 0 && !(id > 0)) bad('NotSupportedError', 'Too many audio nodes, or a value outside the supported range');
      const free = kind === KIND.OSC || kind === KIND.BUFFER || kind === KIND.CONST;
      V.set(this, { ctx, c, id, kind, ni: free ? 0 : kind === KIND.MERGER ? n : 1, no: kind === 0 ? 0 : kind === KIND.SPLITTER ? n : 1,
        count: kind === 0 || kind === KIND.SPLITTER ? n : kind === KIND.MERGER ? 1 : 2, mode: kind === 0 || kind === KIND.SPLITTER || kind === KIND.MERGER || kind === KIND.SCRIPT ? 2 : [KIND.PAN, KIND.PANNER, KIND.COMPRESSOR, KIND.CONVOLVER].includes(kind) ? 1 : 0, discrete: kind === KIND.SPLITTER });
      if (kind !== 0 && id > 0) gone.register(this, { c, id });
      if (o) for (const f of ['channelCount', 'channelCountMode', 'channelInterpretation']) if (o[f] !== undefined) this[f] = o[f];
    }
    get context() { return S(this).ctx; } get numberOfInputs() { return S(this).ni; } get numberOfOutputs() { return S(this).no; }
    get channelCount() { return S(this).count; }
    set channelCount(v) {
      const s = S(this); v = v >>> 0; if (v < 1 || v > 32) bad('NotSupportedError', `Channel count (${v}) must be in the range [1, 32]`);
      if (v === s.count) return; if (s.kind === KIND.SPLITTER || s.kind === KIND.MERGER) bad('InvalidStateError', 'Cannot change the channel count of this node');
      if ((s.mode === 1 && v > 2) || s.kind === KIND.SCRIPT || (s.kind === 0 && (s.c.offline || v > 2))) bad(s.kind === 0 && !s.c.offline ? 'IndexSizeError' : 'NotSupportedError', 'The channel count is not allowed for this node');
      s.count = v; C(s.c, O.SET, s.id, P.COUNT, v);
    }
    get channelCountMode() { return MODES[S(this).mode]; }
    set channelCountMode(v) {
      const s = S(this), i = MODES.indexOf(v); if (i < 0 || i === s.mode) return;
      if (s.kind === KIND.SPLITTER || s.kind === KIND.MERGER || (s.kind === 0 && s.c.offline)) bad('InvalidStateError', 'Cannot change the channel count mode of this node');
      if (s.kind === KIND.SCRIPT || (i === 0 && [KIND.PAN, KIND.PANNER, KIND.COMPRESSOR, KIND.CONVOLVER].includes(s.kind))) bad('NotSupportedError', 'The channel count mode is not allowed for this node');
      s.mode = i; C(s.c, O.SET, s.id, P.MODE, i);
    }
    get channelInterpretation() { return S(this).discrete ? 'discrete' : 'speakers'; }
    set channelInterpretation(v) { const s = S(this); if (v !== 'discrete' && v !== 'speakers') return; if (s.kind === KIND.SPLITTER) { if (v !== 'discrete') bad('InvalidStateError', 'Cannot change the channel interpretation of this node'); return; } s.discrete = v === 'discrete'; C(s.c, O.SET, s.id, P.DISCRETE, s.discrete ? 1 : 0); }
    connect(to, out, inn) {
      const s = S(this), t = V.get(to); out = out >>> 0; inn = inn >>> 0;
      const isP = to instanceof AudioParam; if (!t || !(isP || to instanceof AudioNode)) throw new TypeError('AudioNode.connect: Argument 1 does not implement interface AudioNode.');
      if (t.c !== s.c) bad(isP ? 'SyntaxError' : 'InvalidAccessError', 'Cannot connect nodes of different contexts');
      if (out >= s.no) bad('IndexSizeError', `Output index ${out} is out of bounds`);
      if (!isP && inn >= t.ni) bad('IndexSizeError', `Input index ${inn} is out of bounds`);
      if (isP) C(s.c, O.CONNECT_P, s.id, out, t.id, t.p); else C(s.c, O.CONNECT, s.id, out, t.id, inn);
      return isP ? undefined : to;
    }
    disconnect(to, out, inn) {
      const s = S(this); let r;
      if (to === undefined) { C(s.c, O.CUT, s.id, -1, 0, -1, -2); return; }
      if (typeof to === 'number') { if (to >>> 0 >= s.no) bad('IndexSizeError', `Output index ${to} is out of bounds`); C(s.c, O.CUT, s.id, to >>> 0, 0, -1, -2); return; }
      const t = S(to), o = out === undefined ? -1 : out >>> 0;
      if (o >= s.no || (inn !== undefined && inn >>> 0 >= t.ni)) bad('IndexSizeError', 'Index is out of bounds');
      if (to instanceof AudioParam) r = C(s.c, O.CUT, s.id, o, t.id, -1, t.p); else r = C(s.c, O.CUT, s.id, o, t.id, inn === undefined ? -1 : inn >>> 0, -1);
      if (!(r > 0) && s.c.slot >= 0) bad('InvalidAccessError', 'The given destination is not connected');
    }
  }
  K.expose(AudioNode);
  class AudioDestinationNode extends AudioNode { constructor(k, ctx, n) { super(k, ctx, 0, n); } get maxChannelCount() { const c = S(this).c; return c.offline ? c.ch : 2; } }
  K.expose(AudioDestinationNode);

  class AudioScheduledSourceNode extends AudioNode {
    start(when) { begin(this, when === undefined ? 0 : time(when, 'when'), 0, -1); }
    stop(when) { const s = S(this); when = when === undefined ? 0 : time(when, 'when'); if (!s.on) bad('InvalidStateError', 'Start has not been called on this node'); C(s.c, O.STOP, s.id, when); }
  }
  K.handlers(AudioScheduledSourceNode.prototype, 'ended'); K.expose(AudioScheduledSourceNode);
  function begin(node, when, offset, dur) {
    const s = S(node); if (s.on) bad('InvalidStateError', 'Start has already been called on this node'); s.on = true;
    if (s.buf) load(s, s.buf);
    C(s.c, O.START, s.id, when, offset, dur); if (s.c.slot >= 0) s.c.live.set(s.id, node); wake(s.c);
  }
  /* Defines the parameters of a node class and applies the options of its constructor. */
  function params(C1, list) { for (const [name] of list) K.mix(C1.prototype, { get [name]() { return S(this).params[name]; } }); C1.__p = list; }
  function setup(node, list, o) { const s = S(node), ny = s.c.rate / 2, m = {}; list.forEach((q, i) => { const lim = q[3] === 'ny' ? ny : q[3]; m[q[0]] = param(node, i, q[1], q[2] === '-ny' ? -ny : q[2], lim, q[4], q[5]); if (o && o[q[0]] !== undefined) m[q[0]].value = o[q[0]]; }); s.params = m; }
  const DET = 153600, G = {
    gain: [['gain', 1, -FMAX, FMAX]], osc: [['frequency', 440, '-ny', 'ny'], ['detune', 0, -DET, DET]], src: [['playbackRate', 1, -FMAX, FMAX, 'k', 1], ['detune', 0, -FMAX, FMAX, 'k', 1]],
    con: [['offset', 1, -FMAX, FMAX]], bq: [['frequency', 350, 0, 'ny'], ['detune', 0, -DET, DET], ['Q', 1, -FMAX, FMAX], ['gain', 0, -FMAX, 1541]], pan: [['pan', 0, -1, 1]],
    cmp: [['threshold', -24, -100, 0, 'k', 1], ['knee', 30, 0, 40, 'k', 1], ['ratio', 12, 1, 20, 'k', 1], ['attack', 0.003, 0, 1, 'k', 1], ['release', 0.25, 0, 1, 'k', 1]],
    pn: ['positionX', 'positionY', 'positionZ', 'orientationX', 'orientationY', 'orientationZ'].map((n, i) => [n, i === 3 ? 1 : 0, -FMAX, FMAX])
  };
  const get = (P1, table) => { for (const k of Object.keys(table)) { const [key, check] = table[k]; K.mix(P1, { get [k]() { const s = S(this); return s[k]; }, set [k](v) { const s = S(this); v = check(v, s); if (v === undefined) return; s[k] = v; C(s.c, O.SET, s.id, key, typeof v === 'boolean' ? +v : v); } }); } };

  class GainNode extends AudioNode { constructor(ctx, o) { super(KEY, ctx, KIND.GAIN, 0, 0, o); setup(this, G.gain, o); } }
  params(GainNode, G.gain); K.expose(GainNode);
  class ConstantSourceNode extends AudioScheduledSourceNode { constructor(ctx, o) { super(KEY, ctx, KIND.CONST, 0, 0, o); setup(this, G.con, o); } }
  params(ConstantSourceNode, G.con); K.expose(ConstantSourceNode);
  class StereoPannerNode extends AudioNode { constructor(ctx, o) { super(KEY, ctx, KIND.PAN, 0, 0, o); setup(this, G.pan, o); } }
  params(StereoPannerNode, G.pan); K.expose(StereoPannerNode);
  class DelayNode extends AudioNode {
    constructor(ctx, o) { const m = o && o.maxDelayTime !== undefined ? num(o.maxDelayTime) : 1; if (m <= 0 || m >= 180) bad('NotSupportedError', '"maxDelayTime" is not in the range (0, 180)'); super(KEY, ctx, KIND.DELAY, 0, m, o); setup(this, [['delayTime', 0, 0, m]], o); }
  }
  params(DelayNode, [['delayTime']]); K.expose(DelayNode);

  class PeriodicWave {
    constructor(ctx, o) {
      if (!(ctx instanceof BaseAudioContext)) throw new TypeError('PeriodicWave constructor: Argument 1 does not implement interface BaseAudioContext.');
      o = o || {}; let re = o.real, im = o.imag; if (re && im && re.length !== im.length) bad('IndexSizeError', '"real" and "imag" are different in length');
      const n = re ? re.length : im ? im.length : 2; if (n < 2) bad('IndexSizeError', 'The length of the coefficient arrays must be at least 2');
      re = re ? Float32Array.from(re) : new Float32Array(n); im = im ? Float32Array.from(im) : new Float32Array(n); if (!o.real && !o.imag) im[1] = 1; re.forEach(v => num(v)); im.forEach(v => num(v));
      V.set(this, { re, im, raw: !!o.disableNormalization });
    }
  }
  K.expose(PeriodicWave);
  class OscillatorNode extends AudioScheduledSourceNode {
    constructor(ctx, o) { super(KEY, ctx, KIND.OSC, 0, 0, o); setup(this, G.osc, o); S(this).type = 'sine'; if (o && o.periodicWave) this.setPeriodicWave(o.periodicWave); else if (o && o.type !== undefined) { if (o.type === 'custom') bad('InvalidStateError', 'A custom oscillator needs a periodicWave'); this.type = o.type; } }
    get type() { return S(this).type; }
    set type(v) { const s = S(this), i = OSC.indexOf(v); if (i < 0) return; if (i === 4) { if (s.type !== 'custom') bad('InvalidStateError', 'Cannot set the type to custom'); return; } s.type = v; C(s.c, O.SET, s.id, P.TYPE, i); }
    setPeriodicWave(w) { const s = S(this), q = S(w); C(s.c, O.SET, s.id, P.NORM, q.raw ? 0 : 1); if (s.c.slot >= 0 && N.data(s.c.slot, s.id, [q.re, q.im], s.c.rate) !== 0) bad('NotSupportedError', 'The wave is too large'); s.type = 'custom'; }
  }
  params(OscillatorNode, G.osc); K.expose(OscillatorNode);
  class AudioBufferSourceNode extends AudioScheduledSourceNode {
    constructor(ctx, o) { super(KEY, ctx, KIND.BUFFER, 0, 0, o); setup(this, G.src, o); Object.assign(S(this), { buf: null, loop: false, loopStart: 0, loopEnd: 0 }); if (o) for (const k of ['buffer', 'loop', 'loopStart', 'loopEnd']) if (o[k] !== undefined) this[k] = o[k]; }
    get buffer() { return S(this).buf; }
    set buffer(b) { const s = S(this); if (b === null || b === undefined) { s.buf = null; if (s.c.slot >= 0) N.data(s.c.slot, s.id, [], s.c.rate); return; } if (!(b instanceof AudioBuffer)) throw new TypeError('AudioBufferSourceNode.buffer setter: Value being assigned does not implement interface AudioBuffer.'); if (s.had) bad('InvalidStateError', 'Cannot set the buffer attribute more than once'); s.had = true; s.buf = b; if (s.on && s.c.slot >= 0) load(s, b); }
    start(when, offset, dur) { begin(this, when === undefined ? 0 : time(when, 'when'), offset === undefined ? 0 : time(offset, 'offset'), dur === undefined ? -1 : time(dur, 'duration')); }
  }
  get(AudioBufferSourceNode.prototype, { loop: [P.LOOP, v => !!v], loopStart: [P.LSTART, v => num(v)], loopEnd: [P.LEND, v => num(v)] }); params(AudioBufferSourceNode, G.src); K.expose(AudioBufferSourceNode);
  /* The element keeps playing through its own path; its samples never reach the page. */
  class MediaElementAudioSourceNode extends AudioNode { constructor(ctx, o) { if (!(o && o.mediaElement instanceof g.HTMLMediaElement)) throw new TypeError('MediaElementAudioSourceNode constructor: Argument 2 needs a mediaElement.'); super(KEY, ctx, KIND.GAIN); S(this).el = o.mediaElement; S(this).ni = 0; } get mediaElement() { return S(this).el; } }
  K.expose(MediaElementAudioSourceNode);

  function response(node, hz, mag, ph) { const s = S(node); if (!(hz instanceof Float32Array && mag instanceof Float32Array && ph instanceof Float32Array)) throw new TypeError('getFrequencyResponse: Arguments must be Float32Array.'); if (hz.length !== mag.length || hz.length !== ph.length) bad('InvalidAccessError', 'The arrays must have the same length'); if (s.c.slot >= 0) N.response(s.c.slot, s.id, hz, mag, ph); }
  class BiquadFilterNode extends AudioNode {
    constructor(ctx, o) { super(KEY, ctx, KIND.BIQUAD, 0, 0, o); setup(this, G.bq, o); S(this).type = 'lowpass'; if (o && o.type !== undefined) this.type = o.type; }
    get type() { return S(this).type; } set type(v) { const s = S(this), i = FILTERS.indexOf(v); if (i < 0) return; s.type = v; C(s.c, O.SET, s.id, P.TYPE, i); }
    getFrequencyResponse(hz, mag, ph) { response(this, hz, mag, ph); }
  }
  params(BiquadFilterNode, G.bq); K.expose(BiquadFilterNode);
  class IIRFilterNode extends AudioNode {
    constructor(ctx, o) {
      if (!o || !o.feedforward || !o.feedback) throw new TypeError('IIRFilterNode constructor: feedforward and feedback are required.');
      const f = Float64Array.from(o.feedforward), b = Float64Array.from(o.feedback); if (!f.length || f.length > 20 || !b.length || b.length > 20) bad('NotSupportedError', 'The number of coefficients must be between 1 and 20');
      f.forEach(v => num(v)); b.forEach(v => num(v)); if (b[0] === 0 || f.every(v => v === 0)) bad('InvalidStateError', 'The first feedback coefficient and some feedforward coefficient must be non-zero');
      super(KEY, ctx, KIND.IIR, 0, 0, o); const s = S(this); if (s.c.slot >= 0) N.iir(s.c.slot, s.id, f, b);
    }
    getFrequencyResponse(hz, mag, ph) { response(this, hz, mag, ph); }
  }
  K.expose(IIRFilterNode);
  class DynamicsCompressorNode extends AudioNode { constructor(ctx, o) { super(KEY, ctx, KIND.COMPRESSOR, 0, 0, o); setup(this, G.cmp, o); } get reduction() { const s = S(this); return Math.fround(s.c.slot < 0 ? 0 : C(s.c, O.REDUCTION, s.id)); } }
  params(DynamicsCompressorNode, G.cmp); K.expose(DynamicsCompressorNode);
  class WaveShaperNode extends AudioNode {
    constructor(ctx, o) { super(KEY, ctx, KIND.SHAPER, 0, 0, o); Object.assign(S(this), { curve: null, over: 'none' }); if (o && o.curve !== undefined) this.curve = o.curve; if (o && o.oversample !== undefined) this.oversample = o.oversample; }
    get curve() { return S(this).curve; }
    set curve(v) { const s = S(this); v = v === null || v === undefined ? null : Float32Array.from(v); if (v && v.length < 2) bad('InvalidStateError', 'The curve must have at least 2 values'); s.curve = v; if (s.c.slot >= 0) N.data(s.c.slot, s.id, v ? [v] : [], s.c.rate); }
    get oversample() { return S(this).over; } set oversample(v) { if (v === 'none' || v === '2x' || v === '4x') S(this).over = v; }
  }
  K.expose(WaveShaperNode);
  class ConvolverNode extends AudioNode {
    constructor(ctx, o) { super(KEY, ctx, KIND.CONVOLVER, 0, 0, o); Object.assign(S(this), { buf: null, norm: !(o && o.disableNormalization) }); if (o && o.buffer) this.buffer = o.buffer; }
    get normalize() { return S(this).norm; } set normalize(v) { S(this).norm = !!v; } get buffer() { return S(this).buf; }
    set buffer(b) {
      const s = S(this); if (b === null || b === undefined) { s.buf = null; if (s.c.slot >= 0) N.data(s.c.slot, s.id, [], s.c.rate); return; }
      const q = S(b); if (![1, 2, 4].includes(q.d.length) || q.rate !== s.c.rate) bad('NotSupportedError', 'The buffer must have 1, 2 or 4 channels and the sample rate of the context');
      C(s.c, O.SET, s.id, P.NORM, s.norm ? 1 : 0); if (s.c.slot >= 0 && N.data(s.c.slot, s.id, q.d, q.rate) !== 0) bad('NotSupportedError', 'The buffer is too large'); s.buf = b;
    }
  }
  K.expose(ConvolverNode);
  class ChannelSplitterNode extends AudioNode { constructor(ctx, o) { const n = o && o.numberOfOutputs !== undefined ? o.numberOfOutputs >>> 0 : 6; if (n < 1 || n > 32) bad('IndexSizeError', `${n} is not a valid number of outputs`); super(KEY, ctx, KIND.SPLITTER, n, 0, o); } }
  K.expose(ChannelSplitterNode);
  class ChannelMergerNode extends AudioNode { constructor(ctx, o) { const n = o && o.numberOfInputs !== undefined ? o.numberOfInputs >>> 0 : 6; if (n < 1 || n > 32) bad('IndexSizeError', `${n} is not a valid number of inputs`); super(KEY, ctx, KIND.MERGER, n, 0, o); } }
  K.expose(ChannelMergerNode);
  class AnalyserNode extends AudioNode {
    constructor(ctx, o) { super(KEY, ctx, KIND.ANALYSER, 0, 0, o); Object.assign(S(this), { fftSize: 2048, minDecibels: -100, maxDecibels: -30, smoothingTimeConstant: 0.8 }); if (o) { if (o.minDecibels !== undefined && o.maxDecibels !== undefined && !(o.minDecibels < o.maxDecibels)) bad('IndexSizeError', 'minDecibels must be less than maxDecibels'); for (const k of ['fftSize', 'maxDecibels', 'minDecibels', 'smoothingTimeConstant']) if (o[k] !== undefined) this[k] = o[k]; } }
    get frequencyBinCount() { return S(this).fftSize / 2; }
    #read(what, a, T) { const s = S(this); if (!(a instanceof T)) throw new TypeError(`Argument 1 does not implement interface ${T.name}.`); if (s.c.slot >= 0) N.analyse(s.c.slot, s.id, what, a); }
    getFloatFrequencyData(a) { this.#read(0, a, Float32Array); } getByteFrequencyData(a) { this.#read(1, a, Uint8Array); }
    getFloatTimeDomainData(a) { this.#read(2, a, Float32Array); } getByteTimeDomainData(a) { this.#read(3, a, Uint8Array); }
  }
  get(AnalyserNode.prototype, {
    fftSize: [P.FFT, v => { v = v >>> 0; if (v < 32 || v > 32768 || (v & (v - 1))) bad('IndexSizeError', `FFT size ${v} is not a power of two in the range 32 to 32768`); return v; }],
    minDecibels: [P.MIN_DB, (v, s) => { v = num(v); if (v >= s.maxDecibels) bad('IndexSizeError', 'minDecibels must be less than maxDecibels'); return v; }],
    maxDecibels: [P.MAX_DB, (v, s) => { v = num(v); if (v <= s.minDecibels) bad('IndexSizeError', 'maxDecibels must be greater than minDecibels'); return v; }],
    smoothingTimeConstant: [P.SMOOTH, v => { v = num(v); if (v < 0 || v > 1) bad('IndexSizeError', 'smoothingTimeConstant must be in the range [0, 1]'); return v; }]
  });
  K.expose(AnalyserNode);
  const pos = v => { v = num(v); if (v < 0) throw new RangeError('The value must not be negative'); return v; };
  class PannerNode extends AudioNode {
    constructor(ctx, o) {
      super(KEY, ctx, KIND.PANNER, 0, 0, o); setup(this, G.pn, o); Object.assign(S(this), { model: 'equalpower', dist: 'inverse', refDistance: 1, maxDistance: 10000, rolloffFactor: 1, coneInnerAngle: 360, coneOuterAngle: 360, coneOuterGain: 0 });
      if (o) for (const k of ['panningModel', 'distanceModel', 'refDistance', 'maxDistance', 'rolloffFactor', 'coneInnerAngle', 'coneOuterAngle', 'coneOuterGain']) if (o[k] !== undefined) this[k] = o[k];
    }
    get panningModel() { return S(this).model; } set panningModel(v) { if (v === 'equalpower' || v === 'HRTF') S(this).model = v; }
    get distanceModel() { return S(this).dist; } set distanceModel(v) { const s = S(this), i = MODELS.indexOf(v); if (i < 0) return; s.dist = v; C(s.c, O.SET, s.id, P.MODEL, i); }
    setPosition(x, y, z) { this.positionX.value = x; this.positionY.value = y; this.positionZ.value = z; }
    setOrientation(x, y, z) { this.orientationX.value = x; this.orientationY.value = y; this.orientationZ.value = z; }
  }
  get(PannerNode.prototype, { refDistance: [P.REF, pos], maxDistance: [P.MAX, v => { v = num(v); if (v <= 0) throw new RangeError('maxDistance must be positive'); return v; }], rolloffFactor: [P.ROLL, pos], coneInnerAngle: [P.CIN, v => num(v)], coneOuterAngle: [P.COUT, v => num(v)], coneOuterGain: [P.CGAIN, v => { v = num(v); if (v < 0 || v > 1) bad('InvalidStateError', 'coneOuterGain must be in the range [0, 1]'); return v; }] });
  params(PannerNode, G.pn); K.expose(PannerNode);
  class AudioListener {
    constructor(k, ctx) { K.guard(k); V.set(this, { c: S(ctx), id: 1, params: {} }); LIS.forEach(([n, d], i) => { S(this).params[n] = param(this, i, d, -FMAX, FMAX); }); }
    setPosition(x, y, z) { this.positionX.value = x; this.positionY.value = y; this.positionZ.value = z; }
    setOrientation(...a) { ['forwardX', 'forwardY', 'forwardZ', 'upX', 'upY', 'upZ'].forEach((n, i) => { this[n].value = a[i]; }); }
  }
  const LIS = [['positionX', 0], ['positionY', 0], ['positionZ', 0], ['forwardX', 0], ['forwardY', 0], ['forwardZ', -1], ['upX', 0], ['upY', 1], ['upZ', 0]];
  params(AudioListener, LIS); K.expose(AudioListener);

  class AudioProcessingEvent extends g.Event { constructor(t, o) { super(t, o); V.set(this, o); } get playbackTime() { return S(this).playbackTime; } get inputBuffer() { return S(this).inputBuffer; } get outputBuffer() { return S(this).outputBuffer; } }
  K.expose(AudioProcessingEvent);
  class ScriptProcessorNode extends AudioNode { constructor(k, ctx, n, i, o) { super(k, ctx, KIND.SCRIPT, n); const s = S(this); s.n = n; s.i = i; s.o = o; s.count = i || 1; if (s.id > 0) s.c.scripts.set(s.id, this); } get bufferSize() { return S(this).n; } }
  K.handlers(ScriptProcessorNode.prototype, 'audioprocess'); K.expose(ScriptProcessorNode);
  function scripts(c) {
    for (const [id, node] of c.scripts) {
      if (C(c, O.DUE, id) !== 1) continue;
      const s = S(node), i = [new Float32Array(s.n), new Float32Array(s.n)], o = [new Float32Array(s.n), new Float32Array(s.n)];
      N.script(c.slot, id, i, null);
      const ib = makeBuffer(s.i > 1 ? i : [i[0]], c.rate), ob = makeBuffer(s.o > 1 ? o : [o[0]], c.rate);
      node.dispatchEvent(new AudioProcessingEvent('audioprocess', { playbackTime: C(c, O.TIME) + s.n / c.rate, inputBuffer: ib, outputBuffer: ob }));
      if (c.slot < 0) return; N.script(c.slot, id, null, s.o > 1 ? o : [o[0], o[0]]);
    }
  }
  function ended(c) { let id; while ((id = C(c, O.ENDED)) > 0) { const n = c.live.get(id); c.live.delete(id); if (n) n.dispatchEvent(new g.Event('ended')); } }
  function release(c) { if (c.slot >= 0) { N.close(c.slot); c.slot = -1; } c.live.clear(); c.scripts.clear(); }

  /* ---- contexts ---- */
  class BaseAudioContext extends g.EventTarget {
    constructor(k, rate, ch, offline) {
      if (k !== KEY) throw new TypeError('Illegal constructor.'); super();
      const slot = N.open(rate, ch); if (slot < 0) bad('NotSupportedError', 'The number of hardware contexts or the format is not supported');
      const c = { slot, rate, ch, offline, state: 'suspended', live: new Map(), scripts: new Map(), timer: 0, t0: 0, c0: 0, want: true, wait: [], end: 0 };
      V.set(this, c); gone.register(this, { c, id: 0 }); c.dest = new AudioDestinationNode(KEY, this, ch); c.ear = new AudioListener(KEY, this);
    }
    get destination() { return S(this).dest; } get sampleRate() { return S(this).rate; } get listener() { return S(this).ear; } get state() { return S(this).state; }
    get currentTime() { const c = S(this); return c.slot < 0 ? c.end : C(c, O.TIME); }
    createBuffer(ch, n, rate) { return new AudioBuffer({ numberOfChannels: ch >>> 0, length: n, sampleRate: rate }); }
    createBufferSource() { return new AudioBufferSourceNode(this); } createConstantSource() { return new ConstantSourceNode(this); } createOscillator() { return new OscillatorNode(this); }
    createGain() { return new GainNode(this); } createDelay(m) { return new DelayNode(this, m === undefined ? undefined : { maxDelayTime: m }); } createStereoPanner() { return new StereoPannerNode(this); } createPanner() { return new PannerNode(this); }
    createBiquadFilter() { return new BiquadFilterNode(this); } createIIRFilter(feedforward, feedback) { return new IIRFilterNode(this, { feedforward, feedback }); } createDynamicsCompressor() { return new DynamicsCompressorNode(this); }
    createWaveShaper() { return new WaveShaperNode(this); } createConvolver() { return new ConvolverNode(this); } createAnalyser() { return new AnalyserNode(this); }
    createChannelSplitter(n) { return new ChannelSplitterNode(this, { numberOfOutputs: n }); } createChannelMerger(n) { return new ChannelMergerNode(this, { numberOfInputs: n }); }
    createPeriodicWave(real, imag, o) { if (!real || !imag) throw new TypeError('BaseAudioContext.createPeriodicWave: At least 2 arguments required.'); return new PeriodicWave(this, { real, imag, disableNormalization: !!(o && o.disableNormalization) }); }
    createScriptProcessor(n, i, o) { n = n === undefined ? 0 : n >>> 0; i = i === undefined ? 2 : i >>> 0; o = o === undefined ? 2 : o >>> 0; if (n === 0) n = 1024; if (n < 256 || n > 16384 || (n & (n - 1)) || (!i && !o) || i > 32 || o > 32) bad('IndexSizeError', 'The buffer size or the number of channels is not valid'); return new ScriptProcessorNode(KEY, this, n, i, o); }
    decodeAudioData(ab, ok, no) {
      const c = S(this), p = new Promise((yes, fail) => {
        if (!(ab instanceof ArrayBuffer)) { fail(new TypeError('BaseAudioContext.decodeAudioData: Argument 1 does not implement interface ArrayBuffer.')); return; }
        if (ab.detached) { fail(K.err('DataCloneError', 'The buffer passed to decodeAudioData is detached')); return; }
        const b = new Uint8Array(ab.transfer());
        later.call(g, () => { const r = N.decode(b, c.rate); if (r) yes(makeBuffer(r, c.rate)); else fail(K.err('EncodingError', 'The given encoding is not supported.')); }, 0);
      });
      if (typeof ok === 'function' || typeof no === 'function') p.then(b => { if (typeof ok === 'function') ok(b); }, e => { if (typeof no === 'function') no(e); });
      return p;
    }
  }
  K.handlers(BaseAudioContext.prototype, 'statechange'); K.expose(BaseAudioContext);
  function turn(ctx, state) { const c = S(ctx); if (c.state === state) return; c.state = state; K.later(() => ctx.dispatchEvent(new g.Event('statechange'))); }

  /* Sound waits for the user, as in Firefox: the first gesture starts what the page asked for. */
  let touched = false; const waiting = new Set();
  for (const t of ['mousedown', 'pointerup', 'keydown', 'click']) g.addEventListener(t, e => { if (!e.isTrusted || touched || (t === 'keydown' && e.key === 'Escape')) return; touched = true; for (const x of waiting) go(x); waiting.clear(); }, true);
  function go(ctx) {
    const c = S(ctx); if (c.slot < 0 || !c.want) return; if (!touched) { waiting.add(ctx); return; }
    if (c.state !== 'running') { c.t0 = clock(); c.c0 = C(c, O.TIME); turn(ctx, 'running'); c.ctx = ctx; if (!c.timer) c.timer = later.call(g, () => pump(c), 0); }
    const w = c.wait; c.wait = []; K.later(() => w.forEach(f => f()));
  }
  function wake(c) { if (c.idle && c.state === 'running' && c.ctx) { c.idle = false; g.clearTimeout(c.timer); c.timer = later.call(g, () => pump(c), 0); } }
  function pump(c) {
    c.timer = 0; if (c.slot < 0 || c.state !== 'running') return;
    let ahead = (clock() - c.t0) / 1000 + LEAD - (C(c, O.TIME) - c.c0);
    if (ahead > 1 || ahead < -1) { c.t0 = clock(); c.c0 = C(c, O.TIME); ahead = LEAD; }     /* the tab slept */
    const q = Math.ceil(ahead * c.rate / 128);
    if (q > 0) { const step = c.scripts.size ? 1 : q; for (let i = 0; i < q && c.slot >= 0; i += step) { N.play(c.slot, step, i + step >= q); if (c.scripts.size) scripts(c); } ended(c); }
    if (c.slot < 0 || c.state !== 'running') return;
    c.idle = !c.live.size && !c.scripts.size; c.timer = later.call(g, () => pump(c), c.idle ? IDLE_MS : BUSY_MS);
  }
  class AudioContext extends BaseAudioContext {
    constructor(o) { let r = o && o.sampleRate !== undefined ? num(o.sampleRate, 'sampleRate') : 44100; if (r < 8000 || r > 192000) bad('NotSupportedError', `Sample rate ${r} is not in the range [8000, 192000]`); super(KEY, r, 2, false); go(this); }
    get baseLatency() { return 0; } get outputLatency() { return S(this).state === 'running' ? 0.025 : 0; }
    getOutputTimestamp() { return { contextTime: Math.max(0, this.currentTime - LEAD), performanceTime: g.performance.now() }; }
    resume() { const c = S(this); if (c.slot < 0) return Promise.reject(K.err('InvalidStateError', 'The AudioContext is closed')); c.want = true; if (c.state === 'running') return Promise.resolve(); return new Promise(f => { c.wait.push(f); go(this); }); }
    suspend() { const c = S(this); if (c.slot < 0) return Promise.reject(K.err('InvalidStateError', 'The AudioContext is closed')); c.want = false; waiting.delete(this); N.hush(c.slot); turn(this, 'suspended'); c.ctx = null; return Promise.resolve(); }
    close() { const c = S(this); if (c.slot < 0) return Promise.reject(K.err('InvalidStateError', 'The AudioContext is closed')); c.end = C(c, O.TIME); waiting.delete(this); release(c); c.ctx = null; turn(this, 'closed'); return Promise.resolve(); }
    createMediaElementSource(mediaElement) { return new MediaElementAudioSourceNode(this, { mediaElement }); }
  }
  K.expose(AudioContext);
  class OfflineAudioCompletionEvent extends g.Event { constructor(t, o) { super(t, o); V.set(this, { b: o.renderedBuffer }); } get renderedBuffer() { return S(this).b; } }
  K.expose(OfflineAudioCompletionEvent);
  class OfflineAudioContext extends BaseAudioContext {
    constructor(ch, n, rate) {
      if (ch && typeof ch === 'object') { const o = ch; n = o.length; rate = o.sampleRate; ch = o.numberOfChannels === undefined ? 1 : o.numberOfChannels; } else if (arguments.length < 3) throw new TypeError('OfflineAudioContext constructor: 3 arguments required.');
      ch = ch >>> 0; n = n >>> 0; rate = num(rate, 'sampleRate'); if (ch < 1 || ch > 32 || n < 1 || n * ch > 67108864 || rate < 8000 || rate > 192000) bad('NotSupportedError', 'The number of channels, the length or the sample rate is outside the supported range');
      super(KEY, rate, ch, true); S(this).n = n; S(this).holds = new Map();
    }
    get length() { return S(this).n; }
    suspend(t) { const c = S(this), q = Math.floor(time(t, 'suspendTime') * c.rate / 128); if (c.slot < 0 || q * 128 < C(c, O.TIME) * c.rate || q * 128 >= c.n || c.holds.has(q)) return Promise.reject(K.err('InvalidStateError', 'Cannot suspend at this time')); return new Promise(f => c.holds.set(q, f)); }
    resume() { const c = S(this); if (!c.next || c.state !== 'suspended') return Promise.reject(K.err('InvalidStateError', 'The context is not suspended while rendering')); turn(this, 'running'); later.call(g, c.next, 0); return Promise.resolve(); }
    startRendering() {
      const c = S(this); if (c.next) return Promise.reject(K.err('InvalidStateError', 'Rendering has already started'));
      const d = []; for (let i = 0; i < c.ch; i++) d.push(new Float32Array(c.n));
      return new Promise(done => {
        let at = 0; const total = Math.ceil(c.n / 128);
        c.next = () => {
          for (let left = OFFLINE_STEP; left > 0 && at < total;) {
            const f = c.holds.get(at); if (f) { c.holds.delete(at); turn(this, 'suspended'); f(); return; }
            let n = c.scripts.size ? 1 : Math.min(left, total - at); for (const q of c.holds.keys()) if (q > at && q - at < n) n = q - at;
            N.render(c.slot, d, at * 128, n); at += n; left -= n; if (c.scripts.size) scripts(c);
          }
          ended(c); if (at < total) { later.call(g, c.next, 0); return; }
          c.end = total * 128 / c.rate; release(c); const b = makeBuffer(d, c.rate); turn(this, 'closed');
          done(b); later.call(g, () => this.dispatchEvent(new OfflineAudioCompletionEvent('complete', { renderedBuffer: b })), 0);
        };
        turn(this, 'running'); later.call(g, c.next, 0);
      });
    }
  }
  K.handlers(OfflineAudioContext.prototype, 'complete'); K.expose(OfflineAudioContext);
})(globalThis);
