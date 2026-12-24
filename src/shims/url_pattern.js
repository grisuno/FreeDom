/* URL Pattern (spec/js_web.md 9): pathname-to-regexp syntax per URL component. */
(function (g) {
  'use strict';
  const K = g.__kit, V = new WeakMap(), PARTS = ['protocol', 'username', 'password', 'hostname', 'port', 'pathname', 'search', 'hash'], MAX = 4096;
  const esc = s => s.replace(/[.+*?^${}()[\]|/\\]/g, '\\$&'), bad = m => new TypeError('URLPattern constructor: ' + m);
  function compile(p, part, ic) {
    if (p.length > MAX) throw bad('the pattern is too long');
    const seg = part === 'hostname' ? '[^\\.]+?' : part === 'pathname' ? '[^\\/]+?' : '.+?', lead = part === 'pathname' ? '/' : part === 'hostname' ? '.' : ''; const names = []; let re = '', i = 0, n = 0, groups = false;
    const token = close => {
      let out = '', lit = '';
      const flush = keep => { const s = keep ? lit.slice(0, -1) : lit, c = keep ? lit.slice(-1) : ''; out += esc(s); lit = ''; return c; };
      while (i < p.length) {
        const c = p[i];
        if (c === '\\') { if (i + 1 >= p.length) throw bad('trailing escape'); lit += p[i + 1]; i += 2; continue; }
        if (c === '}' && close) { i++; flush(); return out; }
        if (c === '{') { flush(); i++; const b = token(true), m = mod(); out += m ? '(?:' + b + ')' + m : b; continue; }
        if (c === '}') throw bad('unbalanced group');
        if (c === ':' || c === '(' || c === '*') {
          let name = null, body = null; groups = groups || c === '(';
          if (c === ':') { const m = /^:([\p{ID_Start}_$][\p{ID_Continue}$]*)/u.exec(p.slice(i)); if (!m) { if (part === 'protocol' || part === 'port' || part === 'hostname') throw bad('missing group name'); lit += c; i++; continue; } name = m[1]; i += m[0].length; body = seg; }
          if (p[i] === '(') { let q = i + 1, dep = 1; while (q < p.length && dep) { if (p[q] === '\\') q++; else if (p[q] === '(') { if (p[q + 1] !== '?') throw bad('capturing groups are not allowed'); dep++; } else if (p[q] === ')') dep--; q++; } if (dep) throw bad('unbalanced pattern'); body = p.slice(i + 1, q - 1); if (!body) throw bad('empty pattern'); i = q; }
          else if (c === '*') { body = '.*'; i++; }
          if (name === null) name = String(n++); if (names.includes(name)) throw bad('duplicate group name ' + name); names.push(name);
          const m = mod(), pre = lead && lit.endsWith(lead) && c !== '*' ? flush(true) : (flush(), '');
          out += !m ? esc(pre) + '(' + body + ')' : m === '?' ? '(?:' + esc(pre) + '(' + body + '))?' : '(?:' + esc(pre) + '((?:' + body + ')(?:' + esc(pre) + '(?:' + body + '))*))' + (m === '*' ? '?' : ''); continue;
        }
        lit += c; i++;
      }
      if (close) throw bad('unbalanced group'); flush(); return out;
    };
    const mod = () => /[?*+]/.test(p[i] || '') ? p[i++] : '';
    re = token(false); let rx; try { rx = new RegExp('^' + re + '$', ic ? 'ui' : 'u'); } catch (e) { throw bad('invalid regular expression'); }
    return { p, rx, names, groups };
  }
  /* A pattern written as one string, cut at the component borders outside groups. */
  function split(s) {
    const o = {}; let i = 0, dep = 0; const until = stop => { const st = i; while (i < s.length) { const c = s[i]; if (c === '\\') { i += 2; continue; } if (c === '{' || c === '(') dep++; else if (c === '}' || c === ')') dep--; else if (!dep && stop(i)) break; i++; } return s.slice(st, i); };
    const m = /^((?:[a-z][a-z0-9+.-]*|\{?[^/{}]*\}?|\*|\([^)]*\)|:\w+)[?*+]?):\/\//i.exec(s);
    if (m) { o.protocol = m[1]; i = m[0].length; const h = until(k => '/?#'.includes(s[k]) && !(s[k] === '?' && /[})\w*]/.test(s[k - 1] || '') && /^(\/|$|\?|#|:)/.test(s.slice(k + 1)) && /[})*]/.test(s[k - 1]))); const at = h.lastIndexOf('@'), hp = at >= 0 ? h.slice(at + 1) : h; if (at >= 0) { const [u, p] = h.slice(0, at).split(':'); o.username = u; if (p !== undefined) o.password = p; } const q = /:(\d+|\*|\([^)]*\)|)$/.exec(hp); o.hostname = q ? hp.slice(0, q.index) : hp; o.port = q ? q[1] : ''; }
    const path = until(k => s[k] === '#' || (s[k] === '?' && !/[})*\w]/.test(s[k - 1] || '/')) || (s[k] === '?' && s[k - 1] !== '}' && s[k - 1] !== ')' && s[k - 1] !== '*' && !/:\w+$/.test(s.slice(0, k)))); if (path || !m) o.pathname = path; else if (m) o.pathname = '/';
    if (s[i] === '?') { i++; o.search = until(k => s[k] === '#'); } if (s[i] === '#') { o.hash = s.slice(i + 1); } if (m && o.hash !== undefined && o.search === undefined) o.search = ''; return o;
  }
  const PORT = { http: '80', https: '443', ws: '80', wss: '443', ftp: '21' };
  const strip = u => ({ protocol: u.protocol.replace(/:$/, ''), username: u.username, password: u.password, hostname: u.hostname, port: u.port, pathname: u.pathname, search: u.search.replace(/^\?/, ''), hash: u.hash.replace(/^#/, '') });
  class URLPattern {
    constructor(input, base, opts) {
      if (typeof base === 'object' && base !== null) { opts = base; base = undefined; } if (input === undefined) input = {};
      let o; const str = typeof input !== 'object'; if (str) { o = split(String(input)); if (o.protocol === undefined && base === undefined) throw bad('A relative pattern needs a base URL'); } else { o = {}; for (const k of PARTS) if (input[k] !== undefined) o[k] = String(input[k]); if (input.baseURL !== undefined) base = String(input.baseURL); }
      if (base !== undefined) { let b; try { b = strip(new g.URL(base)); } catch (e) { throw bad('Invalid base URL'); } const at = PARTS.findIndex(k => o[k] !== undefined), limit = at < 0 ? 8 : at; ['protocol', 'hostname', 'port', 'pathname', 'search', 'hash'].forEach(k => { const i = PARTS.indexOf(k); if (o[k] === undefined && (i < limit) && k !== 'hash') o[k] = b[k].replace(/[.+*?^${}()[\]|\\:]/g, '\\$&'); }); if (o.pathname !== undefined && !/^[/{(*:\\]/.test(o.pathname)) o.pathname = b.pathname.replace(/[^/]*$/, '') + o.pathname; if (at >= 0) for (const k of ['search', 'hash']) if (o[k] === undefined && PARTS.indexOf(k) > at && str) o[k] = ''; }
      if (o.protocol) o.protocol = o.protocol.replace(/:$/, ''); if (o.search) o.search = o.search.replace(/^\?/, ''); if (o.hash) o.hash = o.hash.replace(/^#/, ''); if (o.port && PORT[o.protocol] === o.port) o.port = '';
      const c = {}; for (const k of PARTS) c[k] = compile(o[k] === undefined ? '*' : k === 'hostname' ? o[k].toLowerCase() === o[k] || /[:(]/.test(o[k]) ? o[k] : o[k].toLowerCase() : o[k], k, !!(opts && opts.ignoreCase)); V.set(this, c);
    }
    #match(input, base) {
      let u; if (input !== undefined && typeof input === 'object' && !(input instanceof g.URL)) { u = { protocol: '', username: '', password: '', hostname: '', port: '', pathname: '', search: '', hash: '' }; try { if (input.baseURL !== undefined) Object.assign(u, strip(new g.URL(input.baseURL)), { search: '', hash: '' }); } catch (e) { return null; } for (const k of PARTS) if (input[k] !== undefined) u[k] = String(input[k]).replace(k === 'protocol' ? /:$/ : k === 'search' ? /^\?/ : k === 'hash' ? /^#/ : /$^/, ''); }
      else { try { u = strip(base === undefined ? new g.URL(String(input)) : new g.URL(String(input), String(base))); } catch (e) { return null; } }
      const c = V.get(this), r = { inputs: base === undefined ? [input] : [input, base] }; for (const k of PARTS) { const m = c[k].rx.exec(u[k]); if (!m) return null; const gr = {}; c[k].names.forEach((n, i) => { gr[n] = m[i + 1]; }); r[k] = { input: u[k], groups: gr }; } return r;
    }
    test(i, b) { return this.#match(i === undefined ? {} : i, b) !== null; } exec(i, b) { return this.#match(i === undefined ? {} : i, b); }
    get hasRegExpGroups() { const c = V.get(this); return PARTS.some(k => c[k].groups); }
  }
  for (const k of PARTS) K.mix(URLPattern.prototype, { get [k]() { return V.get(this)[k].p; } });
  if (typeof g.URLPattern !== 'function') K.expose(URLPattern);
})(globalThis);
