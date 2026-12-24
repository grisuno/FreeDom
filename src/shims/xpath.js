/* XPath 1.0 over the live tree (spec/js_web.md 6): document.evaluate, createExpression, XPathResult. */
(function (g) {
  'use strict';
  const K = g.__kit, d = g.document, MAX_STEPS = 2000000, MAX_DEPTH = 200;
  const bad = m => K.err('SyntaxError', 'The expression is not a legal expression.' + (m ? ' (' + m + ')' : ''));
  const TOK = /\s*(?:(\.\.|::|\/\/|!=|<=|>=|[()[\].@,/|+=<>$*-])|("[^"]*"|'[^']*')|(\d+(?:\.\d*)?|\.\d+)|([A-Za-z_][\w.-]*(?::(?!:)(?:[A-Za-z_][\w.-]*|\*))?))/y;
  const AXES = new Set(['ancestor', 'ancestor-or-self', 'attribute', 'child', 'descendant', 'descendant-or-self', 'following', 'following-sibling', 'parent', 'preceding', 'preceding-sibling', 'self']);
  function lex(s) {
    const out = []; let at = 0; TOK.lastIndex = 0;
    while (at < s.length) { if (!s.slice(at).trim()) break; TOK.lastIndex = at; const m = TOK.exec(s); if (!m) throw bad(s.slice(at, at + 12)); at = TOK.lastIndex;
      const prev = out[out.length - 1], operand = prev && !(prev.t === 'op' || (prev.t === 'p' && /^(::|\/\/|[([@,/|+=<>-]|!=|<=|>=)$/.test(prev.v)));
      if (m[1]) out.push({ t: m[1] === '*' && operand ? 'op' : 'p', v: m[1] }); else if (m[2]) out.push({ t: 's', v: m[2].slice(1, -1) }); else if (m[3]) out.push({ t: 'n', v: +m[3] }); else out.push({ t: operand && /^(and|or|mod|div)$/.test(m[4]) ? 'op' : 'w', v: m[4] }); }
    return out;
  }
  function compile(src) {
    const T = lex(src); let i = 0, depth = 0;
    const is = (v, t) => T[i] && T[i].v === v && T[i].t !== 's' && (!t || T[i].t === t), take = (v, t) => is(v, t) ? (i++, true) : false, need = v => { if (!take(v)) throw bad(); };
    const bin = (next, ops) => () => { let a = next(); while (T[i] && T[i].t !== 's' && T[i].t !== 'w' && ops.includes(T[i].v)) { const o = T[i++].v; a = { k: 'bin', o, a, b: next() }; } return a; };
    function primary() {
      const t = T[i]; if (!t) throw bad();
      if (t.t === 's' || t.t === 'n') { i++; return { k: 'lit', v: t.v }; }
      if (take('(')) { const e = expr(); need(')'); return e; }
      if (t.t === 'w' && T[i + 1] && T[i + 1].v === '(' && !/^(node|text|comment|processing-instruction)$/.test(t.v)) { i += 2; const a = []; if (!is(')')) do a.push(expr()); while (take(',')); need(')'); if (!FN[t.v]) throw bad(t.v); return { k: 'fn', f: t.v, a }; }
      return null;
    }
    function preds() { const p = []; while (take('[')) { p.push(expr()); need(']'); } return p; }
    function step() {
      if (take('.')) return { x: 'self', n: 'node()', p: [] }; if (take('..')) return { x: 'parent', n: 'node()', p: [] };
      let x = 'child'; if (take('@')) x = 'attribute'; else if (T[i] && T[i].t === 'w' && T[i + 1] && T[i + 1].v === '::') { x = T[i].v; if (!AXES.has(x)) throw bad(x); i += 2; }
      const t = T[i++]; if (!t || !(t.t === 'w' || t.v === '*')) throw bad(); let n = t.v;
      if (/^(node|text|comment|processing-instruction)$/.test(n) && take('(')) { n += '()'; if (T[i] && T[i].t === 's') i++; need(')'); }
      return { x, n, p: preds() };
    }
    const starts = () => T[i] && (T[i].t === 'w' || /^(\.|\.\.|@|\*)$/.test(T[i].v)) && T[i].t !== 's' && T[i].t !== 'op';
    const DS = { x: 'descendant-or-self', n: 'node()', p: [] };
    function path() {
      if (++depth > MAX_DEPTH) throw bad('too deep');
      const s = []; let from = null, abs = false;
      if (is('/')) { i++; abs = true; if (starts()) s.push(step()); } else if (is('//')) { i++; abs = true; s.push(DS, step()); }
      else { from = primary(); if (from) { const p = preds(); if (p.length) from = { k: 'filter', e: from, p }; } else s.push(step()); }
      while (is('/') || is('//')) { if (T[i++].v === '//') s.push(DS); s.push(step()); }
      depth--; return from && !s.length ? from : { k: 'path', abs, from, s };
    }
    const union = bin(path, ['|']), unary = () => { let n = false; while (take('-')) n = !n; const e = union(); return n ? { k: 'neg', e } : e; };
    const expr0 = [['*', 'div', 'mod'], ['+', '-'], ['<', '>', '<=', '>='], ['=', '!='], ['and'], ['or']].reduce((f, ops) => bin(f, ops), unary);
    function expr() { if (++depth > MAX_DEPTH) throw bad('too deep'); const e = expr0(); depth--; return e; }
    const e = expr(); if (i < T.length) throw bad(); return e;
  }
  /* ---- evaluation ---- */
  const attrs = new WeakMap();
  function attributes(e) { let m = attrs.get(e); if (!m) attrs.set(e, m = new Map()); return e.getAttributeNames().filter(n => !n.startsWith('data-fz')).map(n => { let a = typeof e.getAttributeNode === 'function' ? e.getAttributeNode(n) : null; if (!a) { a = m.get(n); if (!a) m.set(n, a = { nodeType: 2, name: n, nodeName: n, localName: n, ownerElement: e, get value() { return e.getAttribute(n); }, get nodeValue() { return e.getAttribute(n); }, get textContent() { return e.getAttribute(n); } }); } return a; }); }
  const text = n => n.nodeType === 2 ? String(n.value) : n.nodeType === 9 ? String(n.documentElement ? n.documentElement.textContent : '') : n.nodeType === 1 ? String(n.textContent) : String(n.nodeValue !== null && n.nodeValue !== undefined ? n.nodeValue : n.data || '');
  const up = n => n.nodeType === 2 ? n.ownerElement : n.parentNode || (n.nodeType !== 9 && n === d.documentElement ? d : null);
  const S = v => Array.isArray(v) ? v.length ? text(v[0]) : '' : typeof v === 'number' ? Object.is(v, -0) ? '0' : String(v) : String(v);
  const N = v => { if (Array.isArray(v)) v = text(v[0] || { nodeType: 2, value: 'x' }); if (typeof v === 'string') { v = v.trim(); return /^-?(\d+(\.\d*)?|\.\d+)$/.test(v) ? +v : NaN; } return +v; };
  const B = v => Array.isArray(v) ? v.length > 0 : !!v && v === v;
  const name = n => n.nodeType === 1 || n.nodeType === 2 ? n.nodeType === 1 && n.namespaceURI === 'http://www.w3.org/1999/xhtml' ? n.localName : n.nodeName : '';
  const FN = {
    last: c => c.size, position: c => c.pos, count: (c, a) => a.length, id: (c, a) => (Array.isArray(a) ? a.map(text).join(' ') : S(a)).split(/\s+/).map(i => i && d.getElementById(i)).filter(Boolean),
    'local-name': (c, a) => { const n = a ? a[0] : c.node; return n ? n.localName || '' : ''; }, name: (c, a) => { const n = a ? a[0] : c.node; return n ? name(n) : ''; }, 'namespace-uri': (c, a) => { const n = a ? a[0] : c.node; return n && n.namespaceURI || ''; },
    string: (c, a) => a === undefined ? text(c.node) : S(a), concat: (c, ...a) => a.map(S).join(''), 'starts-with': (c, a, b) => S(a).startsWith(S(b)), contains: (c, a, b) => S(a).includes(S(b)),
    'substring-before': (c, a, b) => { a = S(a); const i = a.indexOf(S(b)); return i < 0 ? '' : a.slice(0, i); }, 'substring-after': (c, a, b) => { a = S(a); b = S(b); const i = a.indexOf(b); return i < 0 ? '' : a.slice(i + b.length); },
    substring: (c, a, b, n) => { a = [...S(a)]; const s = Math.round(N(b)), e = n === undefined ? Infinity : s + Math.round(N(n)); return a.filter((x, i) => i + 1 >= s && i + 1 < e).join(''); },
    'string-length': (c, a) => [...(a === undefined ? text(c.node) : S(a))].length, 'normalize-space': (c, a) => (a === undefined ? text(c.node) : S(a)).replace(/[ \t\r\n]+/g, ' ').replace(/^ | $/g, ''),
    translate: (c, a, b, e) => { b = [...S(b)]; e = [...S(e)]; return [...S(a)].map(x => { const i = b.indexOf(x); return i < 0 ? x : i < e.length ? e[i] : ''; }).join(''); },
    boolean: (c, a) => B(a), not: (c, a) => !B(a), true: () => true, false: () => false, lang: (c, a) => { for (let n = c.node; n; n = up(n)) { const l = n.getAttribute && n.getAttribute('lang'); if (l) return (l.toLowerCase() + '-').startsWith(S(a).toLowerCase() + '-'); } return false; },
    number: (c, a) => a === undefined ? N(text(c.node)) : N(a), sum: (c, a) => a.reduce((s, n) => s + N(text(n)), 0), floor: (c, a) => Math.floor(N(a)), ceiling: (c, a) => Math.ceil(N(a)), round: (c, a) => Math.round(N(a))
  };
  function order(l) { const u = [...new Set(l)]; if (u.length < 2) return u; const own = n => n.nodeType === 2 ? n.ownerElement : n; return u.sort((a, b) => { const x = own(a), y = own(b); if (x === y) return a.nodeType === 2 && b.nodeType === 2 ? x.getAttributeNames().indexOf(a.name) - x.getAttributeNames().indexOf(b.name) : a.nodeType === 2 ? 1 : -1; if (x.nodeType === 9) return -1; if (y.nodeType === 9) return 1; return x.compareDocumentPosition(y) & 4 ? -1 : 1; }); }
  function run(ast, node) {
    let budget = MAX_STEPS; const spend = () => { if (--budget < 0) throw K.err('OperationError', 'The expression is too costly.'); };
    const kids = n => n.nodeType === 9 ? [n.documentElement].filter(Boolean) : n.childNodes ? Array.from(n.childNodes) : [];
    function* below(n) { const st = kids(n).reverse(); while (st.length) { const x = st.pop(); spend(); yield x; if (x.nodeType === 1) { const k = kids(x); for (let i = k.length - 1; i >= 0; i--) st.push(k[i]); } } }
    function* axis(x, n) {
      let p; switch (x) {
        case 'self': yield n; break; case 'child': if (n.nodeType !== 2) yield* kids(n); break; case 'parent': p = up(n); if (p) yield p; break;
        case 'descendant-or-self': yield n; if (n.nodeType !== 2) yield* below(n); break; case 'descendant': if (n.nodeType !== 2) yield* below(n); break;
        case 'attribute': if (n.nodeType === 1) yield* attributes(n); break; case 'ancestor-or-self': yield n; for (p = up(n); p; p = up(p)) yield p; break; case 'ancestor': for (p = up(n); p; p = up(p)) yield p; break;
        case 'following-sibling': if (n.nodeType !== 2) for (p = n.nextSibling; p; p = p.nextSibling) yield p; break; case 'preceding-sibling': if (n.nodeType !== 2) for (p = n.previousSibling; p; p = p.previousSibling) yield p; break;
        case 'following': for (let q = n.nodeType === 2 ? n.ownerElement : n; q; q = up(q)) for (p = q.nextSibling; p; p = p.nextSibling) { yield p; if (p.nodeType === 1) yield* below(p); } break;
        case 'preceding': for (let q = n.nodeType === 2 ? n.ownerElement : n; q; q = up(q)) for (p = q.previousSibling; p; p = p.previousSibling) { if (p.nodeType === 1) yield* [...below(p)].reverse(); yield p; } break;
      }
    }
    function test(t, n, x) {
      if (t === 'node()') return true; if (t === 'text()') return n.nodeType === 3 || n.nodeType === 4; if (t === 'comment()') return n.nodeType === 8; if (t === 'processing-instruction()') return n.nodeType === 7;
      if (n.nodeType !== (x === 'attribute' ? 2 : 1)) return false; if (t === '*') return true; if (t.endsWith(':*')) return true;
      const html = n.nodeType === 1 && n.namespaceURI === 'http://www.w3.org/1999/xhtml'; const w = t.includes(':') ? t.slice(t.indexOf(':') + 1) : t; return html ? n.localName === w.toLowerCase() : (n.nodeType === 2 ? n.name : n.localName) === (n.nodeType === 2 ? t.toLowerCase() : w);
    }
    const filter = (l, p) => { for (const e of p) { const size = l.length; l = l.filter((n, i) => { spend(); const v = ev(e, { node: n, pos: i + 1, size }); return typeof v === 'number' ? v === i + 1 : B(v); }); } return l; };
    function cmp(o, a, b) {
      const A = Array.isArray(a), C = Array.isArray(b), t = o === '=' ? (x, y) => x === y : o === '!=' ? (x, y) => x !== y : o === '<' ? (x, y) => x < y : o === '>' ? (x, y) => x > y : o === '<=' ? (x, y) => x <= y : (x, y) => x >= y, eq = o === '=' || o === '!=';
      if (A && C) return a.some(x => b.some(y => { spend(); return eq ? t(text(x), text(y)) : t(N(text(x)), N(text(y))); }));
      if (A || C) { const l = A ? a : b, v = A ? b : a; if (typeof v === 'boolean') return A ? t(eq ? B(l) : +B(l), eq ? v : +v) : t(eq ? v : +v, eq ? B(l) : +B(l)); return l.some(n => { const s = text(n), x = eq && typeof v === 'string' ? s : N(s), y = eq && typeof v === 'string' ? v : N(v); return A ? t(x, y) : t(y, x); }); }
      if (eq) return typeof a === 'boolean' || typeof b === 'boolean' ? t(B(a), B(b)) : typeof a === 'number' || typeof b === 'number' ? t(N(a), N(b)) : t(a, b); return t(N(a), N(b));
    }
    function ev(e, c) {
      switch (e.k) {
        case 'lit': return e.v; case 'neg': return -N(ev(e.e, c)); case 'fn': return FN[e.f](c, ...e.a.map(a => ev(a, c)));
        case 'filter': { const l = ev(e.e, c); if (!Array.isArray(l)) throw K.err('TypeError', 'The expression cannot be converted to return the specified type.'); return filter(l, e.p); }
        case 'bin': { if (e.o === 'or') return B(ev(e.a, c)) || B(ev(e.b, c)); if (e.o === 'and') return B(ev(e.a, c)) && B(ev(e.b, c)); const a = ev(e.a, c), b = ev(e.b, c); switch (e.o) { case '|': return order(a.concat(b)); case '+': return N(a) + N(b); case '-': return N(a) - N(b); case '*': return N(a) * N(b); case 'div': return N(a) / N(b); case 'mod': return N(a) % N(b); } return cmp(e.o, a, b); }
        case 'path': { let l = e.from ? ev(e.from, c) : e.abs ? [rootOf(c.node)] : [c.node]; for (const s of e.s) { const next = []; for (const n of l) { const m = []; for (const x of axis(s.x, n)) { spend(); if (test(s.n, x, s.x)) m.push(x); } for (const x of filter(m, s.p)) next.push(x); } l = l.length > 1 || /^(anc|prec)/.test(s.x) ? order(next) : next; } return l; }
      }
    }
    return ev(ast, { node, pos: 1, size: 1 });
  }
  const rootOf = n => { if (n.nodeType === 9) return n; if (n.isConnected) return n.ownerDocument || d; let p = n.nodeType === 2 ? n.ownerElement : n; while (up(p)) p = up(p); return p; };
  class XPathResult {
    #t; #v; #i = 0; #l;
    constructor(k, v, t) {
      K.guard(k); const natural = Array.isArray(v) ? 4 : typeof v === 'number' ? 1 : typeof v === 'string' ? 2 : 3; this.#t = t || natural;
      if (this.#t > 3 && !Array.isArray(v)) throw K.err('TypeError', 'The expression cannot be converted to return the specified type.');
      this.#v = this.#t === 1 ? N(v) : this.#t === 2 ? S(v) : this.#t === 3 ? B(v) : null; this.#l = this.#t > 3 ? v : null;
    }
    #want(ok) { if (!ok) throw new TypeError('Result type mismatch'); }
    get resultType() { return this.#t; } get numberValue() { this.#want(this.#t === 1); return this.#v; } get stringValue() { this.#want(this.#t === 2); return this.#v; } get booleanValue() { this.#want(this.#t === 3); return this.#v; }
    get singleNodeValue() { this.#want(this.#t === 8 || this.#t === 9); return this.#l[0] || null; } get snapshotLength() { this.#want(this.#t === 6 || this.#t === 7); return this.#l.length; } get invalidIteratorState() { return false; }
    iterateNext() { this.#want(this.#t === 4 || this.#t === 5); return this.#l[this.#i++] || null; } snapshotItem(i) { this.#want(this.#t === 6 || this.#t === 7); return this.#l[i] || null; }
  }
  K.constants(XPathResult, { ANY_TYPE: 0, NUMBER_TYPE: 1, STRING_TYPE: 2, BOOLEAN_TYPE: 3, UNORDERED_NODE_ITERATOR_TYPE: 4, ORDERED_NODE_ITERATOR_TYPE: 5, UNORDERED_NODE_SNAPSHOT_TYPE: 6, ORDERED_NODE_SNAPSHOT_TYPE: 7, ANY_UNORDERED_NODE_TYPE: 8, FIRST_ORDERED_NODE_TYPE: 9 });
  class XPathExpression { #a; constructor(k, s) { K.guard(k); this.#a = compile(String(s)); } evaluate(n, t) { return new XPathResult(K.KEY, run(this.#a, n), t | 0); } }
  class XPathEvaluator { createExpression(s) { return new XPathExpression(K.KEY, s); } createNSResolver(n) { return n; } evaluate(s, n, r, t) { return new XPathExpression(K.KEY, s).evaluate(n, t); } }
  for (const C of [XPathResult, XPathExpression, XPathEvaluator]) K.expose(C);
  const E = new XPathEvaluator();
  K.mix(d, { evaluate(s, n, r, t) { return E.evaluate(s, n, r, t); }, createExpression(s) { return E.createExpression(s); }, createNSResolver(n) { return n; } });
})(globalThis);
