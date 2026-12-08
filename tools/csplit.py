#!/usr/bin/env python3
"""Split one C translation unit into several by contract (CLAUDE.md section 3, anti-monolith).

usage: python3 tools/csplit.py SRC.c HEADER_OUT.h PLAN.json   (or: make csplit SRC= HDR= PLAN=)

PLAN = {"header_guard": "...", "header_doc": "/* ... */",
        "unit_prelude": "#define _GNU_SOURCE\n\n"            (optional),
        "units": [{"file": "src/x.c", "doc": "/* ... */", "ranges": [[from, to), ...]}, ...]}

Line ranges are in SRC as it is now; a top-level function or variable belongs to the unit
whose range holds the line its code starts on (unit 0 takes what no range claims). Types,
macros, includes and _Static_asserts go to the header in their original order. Prototypes
are regenerated: a function or variable another unit uses loses `static` and is declared
in the header; the rest keep `static` and get a forward prototype only when used before
their definition. A layered header (gui/) is requested with "layout_from", "layout" and
"shared" entries.

It refuses a macro defined after its name was already used: hoisting it to the header
would rebind the earlier uses (tab.c's `#define read_full tab_read_full` turned the
buffered reader into self-recursion). The result must still be proved equivalent: build
with -Werror, `make test`, and byte-identical `--download-png`/`--dump-layout` output over
the corpus and examples/ against the binary before the split.
"""
import json, re, sys

if len(sys.argv) != 4:
    sys.exit(__doc__)
src_path, hdr_path, plan_path = sys.argv[1:4]
text = open(src_path).read()
plan = json.load(open(plan_path))

# ---------- top-level scanner ----------
items = []  # dicts: kind, start, end (char offsets), line
i, n = 0, len(text)
line_of = []
ln = 1
for ch in text:
    line_of.append(ln)
    if ch == '\n':
        ln += 1
line_of.append(ln)

def skip_ws_comments(j):
    while j < n:
        if text[j].isspace():
            j += 1
        elif text.startswith('/*', j):
            k = text.find('*/', j + 2)
            j = k + 2
        elif text.startswith('//', j):
            k = text.find('\n', j)
            j = k + 1
        else:
            break
    return j

pos = 0
while True:
    # item begins at pos (includes leading comments/whitespace)
    j = skip_ws_comments(pos)
    if j >= n:
        if pos < n:
            items.append(dict(kind='trail', s=pos, e=n, body_s=j))
        break
    if text[j] == '#':
        k = j
        while True:
            e = text.find('\n', k)
            if e < 0:
                e = n
                break
            if text[e - 1] == '\\':
                k = e + 1
                continue
            break
        items.append(dict(kind='pp', s=pos, e=min(e + 1, n), body_s=j))
        pos = min(e + 1, n)
        continue
    # C declaration / definition
    k = j
    depth_p = depth_b = 0
    saw_body = False
    end = None
    while k < n:
        c = text[k]
        if text.startswith('/*', k):
            k = text.find('*/', k + 2) + 2; continue
        if text.startswith('//', k):
            k = text.find('\n', k) + 1; continue
        if c == '"' or c == "'":
            q = c; k += 1
            while text[k] != q:
                k += 2 if text[k] == '\\' else 1
            k += 1; continue
        if c == '(':
            depth_p += 1
        elif c == ')':
            depth_p -= 1
        elif c == '{':
            if depth_b == 0 and depth_p == 0:
                head = text[j:k]
                # function body: head ends with ')' (possibly attributes) and no '='
                h = re.sub(r'/\*.*?\*/', '', head, flags=re.S).strip()
                if h.endswith(')') and '=' not in h.split('(')[0] and not re.match(r'^(typedef|struct|enum|union)\b', h):
                    saw_body = True
            depth_b += 1
        elif c == '}':
            depth_b -= 1
            if depth_b == 0 and saw_body:
                end = k + 1; break
        elif c == ';' and depth_b == 0 and depth_p == 0:
            end = k + 1; break
        k += 1
    # include the rest of the line (trailing comment)
    e = text.find('\n', end)
    tail = text[end:e] if e >= 0 else ''
    if e >= 0 and tail.strip() == '' or (e >= 0 and tail.strip().startswith(('/*', '//')) and '*/' in tail or tail.strip().startswith('//')):
        end = e + 1
    items.append(dict(kind='fn' if saw_body else 'decl', s=pos, e=end, body_s=j))
    pos = end

assert ''.join(text[it['s']:it['e']] for it in items) == text

def strip_comments(s):
    s = re.sub(r'/\*.*?\*/', ' ', s, flags=re.S)
    s = re.sub(r'//[^\n]*', ' ', s)
    return s

def strip_strings(s):
    return re.sub(r'"(\\.|[^"\\])*"|\'(\\.|[^\'\\])*\'', '""', s)

ident = re.compile(r'[A-Za-z_]\w*')

for it in items:
    body = text[it['body_s']:it['e']]
    it['line'] = line_of[it['body_s']]
    code = strip_strings(strip_comments(body)).strip()
    it['code'] = code
    if it['kind'] == 'fn':
        head = code[:code.index('{')]
        m = re.search(r'([A-Za-z_]\w*)\s*\([^()]*(\([^()]*\)[^()]*)*\)\s*$', head.strip())
        it['name'] = m.group(1)
        it['proto_text'] = body[:body.index('{')].rstrip()
    elif it['kind'] == 'decl':
        if re.match(r'^(_Static_assert\b|typedef\b|(struct|enum|union)\s*\w*\s*\{|(struct|union)\s+\w+\s*;|enum\s*\{)', code):
            it['kind'] = 'type'
        elif re.search(r'\)\s*;$', code) and '=' not in code and re.search(r'\w\s*\(', code) and not re.search(r'\(\s*\*', code.split('(')[0] + '('):
            it['kind'] = 'proto'
            m = re.search(r'([A-Za-z_]\w*)\s*\(', code)
            it['name'] = m.group(1)
        else:
            it['kind'] = 'var'
            lhs = code.split('=')[0]
            lhs = re.sub(r'\[[^\]]*\]', '', lhs).rstrip(' ;')
            it['name'] = ident.findall(lhs)[-1]

seen_ids = set()
for it in items:
    if it['kind'] == 'pp':
        m = re.match(r'#\s*define\s+(\w+)', it['code'])
        if m and m.group(1) in seen_ids:
            sys.exit('late macro %s at line %d: hoisting it would rebind earlier uses' % (m.group(1), it['line']))
    elif it['kind'] in ('fn', 'var', 'type'):
        seen_ids |= set(ident.findall(it['code']))

units = plan['units']
def unit_of(line):
    for k, u in enumerate(units):
        for a, b in u['ranges']:
            if a <= line < b:
                return k
    return 0

for it in items:
    if it['kind'] in ('fn', 'var'):
        it['unit'] = unit_of(it['line'])

defs = {it['name']: it for it in items if it['kind'] in ('fn', 'var')}
# tokens per unit
unit_tokens = [set() for _ in units]
for it in items:
    if it['kind'] in ('fn', 'var'):
        unit_tokens[it['unit']].update(ident.findall(it['code']))
# types/macros in header also may reference names (e.g. sizeof) -- treat header as unit -1
hdr_tokens = set()
for it in items:
    if it['kind'] in ('type', 'pp'):
        hdr_tokens.update(ident.findall(it['code']))

exported = set()
for name, it in defs.items():
    if name in hdr_tokens:
        exported.add(name)
    for k in range(len(units)):
        if k != it['unit'] and name in unit_tokens[k]:
            exported.add(name)

def unstatic(s):
    return re.sub(r'^(\s*(?:/\*.*?\*/\s*)*)static\s+(inline\s+)?', r'\1', s, count=1, flags=re.S)

used_before = {}
seen = [set() for _ in units]
for it in items:
    if it['kind'] in ('fn', 'var'):
        used_before[id(it)] = seen[it['unit']]
        seen[it['unit']] = seen[it['unit']] | set(ident.findall(it['code']))
hdr = []
hdr.append(plan['header_doc'])
hdr.append('#ifndef %s\n#define %s\n\n' % (plan['header_guard'], plan['header_guard']))
protos = []
lay = []
units_out = [[] for _ in units]
unit_fwd = [[] for _ in units]

for it in items:
    chunk = text[it['s']:it['e']]
    k = it['kind']
    if k in ('pp', 'type', 'trail'):
        (lay if it['line'] >= plan.get('layout_from', 10**9) else hdr).append(chunk)
    elif k == 'proto':
        pass  # regenerated
    elif k == 'fn':
        if it['name'] in exported:
            units_out[it['unit']].append(unstatic(chunk))
            protos.append(unstatic(it['proto_text']).strip() + ';\n')
        else:
            units_out[it['unit']].append(chunk)
            if it['name'] in used_before[id(it)]:
                unit_fwd[it['unit']].append(it['proto_text'].strip() + ';\n')
    elif k == 'var':
        if it['name'] in exported:
            c2 = unstatic(chunk)
            units_out[it['unit']].append(c2)
            decl = strip_comments(text[it['body_s']:it['e']]).strip()
            decl = re.sub(r'^static\s+', '', decl)
            decl = decl.split('=')[0].rstrip(' ;')
            protos.append('extern ' + decl + ';\n')
        else:
            units_out[it['unit']].append(chunk)

if 'layout' not in plan:
    hdr.append('\n/* --- functions and data one unit provides to another --- */\n\n')
    hdr.extend(protos)
hdr.append('\n#endif /* %s */\n' % plan['header_guard'])
open(hdr_path, 'w').write(''.join(hdr))
hname = hdr_path.split('/')[-1]
if 'layout' in plan:
  L = plan['layout']
  open(L['file'], 'w').write(L['doc'] + '#ifndef %s\n#define %s\n\n#include "%s"\n\n' % (L['guard'], L['guard'], hdr_path.split('/')[-1]) + ''.join(lay) + '\n#endif /* %s */\n' % L['guard'])
  H = plan['shared']
  open(H['file'], 'w').write(H['doc'] + '#ifndef %s\n#define %s\n\n#include "%s"\n\n' % (H['guard'], H['guard'], L['file'].split('/')[-1]) + ''.join(protos) + '\n#endif /* %s */\n' % H['guard'])
  hname = H['file'].split('/')[-1]
for k, u in enumerate(units):
    pre = plan.get('unit_prelude', '#define _GNU_SOURCE\n\n')
    out = [u['doc'], pre + '#include "%s"\n\n' % hname]
    if unit_fwd[k]:
        out.extend(unit_fwd[k])
        out.append('\n')
    out.extend(units_out[k])
    open(u['file'], 'w').write(''.join(out))

print('items', len(items), 'exported', len(exported))
for k, u in enumerate(units):
    print(u['file'], sum(c.count('\n') for c in units_out[k]))
