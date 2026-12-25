#include "fb_panes.h"

#include <stdio.h>
#include <string.h>

static const char *const TAB_LABEL[FBP_COUNT] = { "Console", "HTML", "CSS", "Script", "Net", "Profile", "Throws", "DOM", "Storage" };

/* Each body runs as `function(q){ BODY }` and returns a string. q is the user's argument.
 * They read the page through the REPL command-line API (rules/styles/box/net), which exists
 * only in the REPL worker, and never write to the page or its console. */
static const char JS_HTML[] =
    "var d=document,e;try{e=q==='$0'?$0:q?d.querySelector(q):d.documentElement;}catch(z){return '(invalid selector '+q+')';}"
    "if(!e)return '(no element matches '+q+')';"
    "var L=[],N=[];"
    "function lb(n){var s='<'+(n.localName||String(n.tagName).toLowerCase()),a=n.attributes,i,v;"
    "for(i=0;a&&i<a.length&&i<8;i++){v=String(a[i].value).replace(/\\s+/g,' ');if(v.length>48)v=v.slice(0,45)+'...';"
    "s+=' '+a[i].name+'=\"'+v+'\"';}return s+'>';}"
    "function w(n,lv){if(L.length>=800)return;var p=new Array(lv+1).join('  ');"
    "if(n.nodeType===3){var t=String(n.data).replace(/\\s+/g,' ').trim();"
    "if(t)L.push(p+'\"'+(t.length>72?t.slice(0,69)+'...':t)+'\"');return;}"
    "if(n.nodeType!==1)return;N[L.length]=n;L.push(p+lb(n));if(lv>=A.length+24)return;"
    "var c=n.childNodes;for(var i=0;i<c.length&&L.length<800;i++)w(c[i],lv+1);}"
    /* The way down to the picked element, then the element with what it holds. */
    "var A=[],a=q==='$0'?e.parentNode:null,k;for(;a&&a.nodeType===1&&A.length<24;a=a.parentNode)A.unshift(a);"
    "for(k=0;k<A.length;k++){N[k]=A[k];L.push(new Array(k+1).join('  ')+lb(A[k]));}"
    "w(e,A.length);try{treeLines(N);}catch(z){}return L.join('\\n')+(L.length>=800?'\\n... (truncated)':'');";

static const char JS_CSS[] =
    "var e;try{e=q==='$0'?$0:document.querySelector(q||'body');}catch(z){return '(invalid selector '+q+')';}"
    "if(!e)return '(no element matches '+q+')';"
    "var o=[],r=[],i,j,k,x;"
    "var M=[],W=function(s){return String(s).replace(/\\s+/g,' ');};"
    "try{r=rules(e,true);}catch(z){}"
    "o.push('== matched rules ('+(r.length-(r[0]&&r[0].source==='inline'&&!r[0].declarations.length?1:0))+') ==');"
    "for(i=0;i<r.length;i++){M[o.length]=r[i];o.push(W(r[i].selector)+'  ['+r[i].source+(r[i].media?' '+W(r[i].media):'')"
    "+']  specificity '+r[i].specificity);"
    "for(j=0;j<r[i].declarations.length;j++){k=r[i].declarations[j];M[o.length]=k;"
    "o.push('  '+(k.disabled?'- ':k.overridden?'~ ':'  ')+k.property+': '+W(k.value)+(k.important?' !important':''));}}"
    "try{cssLines(M);}catch(z){}o.push('== computed ==');"
    "var nc=0;try{x=styles(e);for(k in x){nc++;o.push('  '+k+': '+x[k]);}}catch(z){}"
    "if(!nc)o.push('  (none: computed styles are available on allow.conf + js.conf pages)');"
    "try{var b=box(e),f=function(s){return s.top+' '+s.right+' '+s.bottom+' '+s.left;};"
    "if(b){o.push('== box ==');o.push('  content '+(b.content?b.content.width+' x '+b.content.height:'n/a'));"
    "o.push('  padding '+f(b.padding));o.push('  border  '+f(b.border));o.push('  margin  '+f(b.margin));}}catch(z){}"
    "return o.join('\\n');";

/* "N" shows script N, "N:L" from its line L. With the debugger on, every script the page ran, with its text
 * (spec/debugger.md); without it, what the document holds. Lines are the ones fbp_src_line reads. */
static const char JS_SCRIPT[] =
    "var o=[],i,x,m=/^(\\d+)(?::(\\d+))?/.exec(q||''),n=m?+m[1]:0,from=m&&m[2]?+m[2]:0,S=typeof sources==='function'?sources():null;"
    "function text(name,first,t,C){var ls=t.split('\\n'),k=Math.max(0,from-first);o.push('== source '+name+' ==');"
    "for(i=k;i<ls.length&&i<k+2000;i++){var l=ls[i];o.push(' '+('      '+(i+first)).slice(-6)+(C&&C[i+first]?'| ':'  ')+(l.length>200?l.slice(0,197)+'...':l));}"
    "if(i<ls.length)o.push('','(more: '+n+':'+(i+first)+')');return o.join('\\n');}"
    "if(S){if(n>0){x=S[n-1];if(!x)return '(no script #'+n+')';var t=sources(n-1);"
    "return t===null?'(too large to keep)':text(x.name,x.line,t,sources(n-1,true));}"
    "o.push('debugger on: click a script, then a line to stop there');"
    "for(i=0;i<S.length;i++)o.push((i+1)+'. '+S[i].name+(S[i].line>1?':'+S[i].line:'')+'  ('+S[i].chars+' bytes)');"
    "return o.join('\\n');}"
    "var s=document.scripts;"
    "if(n>0){x=s[n-1];if(!x)return '(no script #'+n+')';"
    "return x.src?'(external script: '+x.src+' -- F5 here reloads the page with the debugger on and keeps its text)':text('inline #'+n,1,String(x.textContent||''));}"
    "o.push('F5 here reloads the page with the debugger on');"
    "for(i=0;i<s.length&&i<256;i++){x=s[i];"
    "o.push((i+1)+'. '+(x.src?x.src:'inline, '+String(x.textContent||'').length+' chars')"
    "+(x.getAttribute('type')?'  type='+x.getAttribute('type'):'')+(x.defer?' defer':'')+(x.async?' async':''));}"
    "return s.length?o.join('\\n'):'(no scripts)';";

static const char JS_NET[] =
    "var r;try{r=net(q||undefined);}catch(z){return '(net() unavailable)';}"
    "var o=[],i,e,tb=0,tm=0;for(i=0;i<r.length;i++){e=r[i];tb+=e.size||0;tm+=(e.ms>0?e.ms:0);"
    "o.push((e.method||'GET')+'  '+e.status+'  '+(e.ms>=0?e.ms+' ms':'-')+'  '+(e.type||'-')+'  '+e.url+(e.size?'  ('+e.size+' B)':''));}"
    "if(!o.length) return '(no requests)';"
    "if(r.length===1){ e=r[0]; o.push('','Request headers:',e.reqHeaders||'(none)','Response headers:',e.respHeaders||'(none)'); }"
    "else o.push('','total: '+r.length+' requests, '+tb+' B, '+tm+' ms (sum of fetch times; they overlap)');"
    "return o.join('\\n');";

static const char JS_PROFILE[] =
    "var r;try{r=profile(q||undefined);}catch(z){return '(profile() unavailable)';}"
    "return r||'(no samples: the profiler runs on allow.conf + js.conf pages)';";

static const char JS_THROWS[] =
    "var r;try{r=throws(q||undefined);}catch(z){return '(throws() unavailable)';}"
    "return r||'(no exceptions thrown)';";

/* Every read below is a plain property read or a getter of a standard host object; nothing writes. */
static const char JS_DOM[] =
    "var e;try{e=q==='$0'?$0:document.querySelector(q||'body');}catch(z){return '(invalid selector '+q+')';}"
    "if(!e)return '(no element matches '+q+')';"
    "var o=[],i,a=e.attributes,k;"
    "o.push('<'+String(e.tagName).toLowerCase()+'>  nodeType '+e.nodeType+'  children '+(e.childElementCount|0));"
    "var p=[],n=e;for(i=0;n&&n.nodeType===1&&i<32;i++,n=n.parentNode){"
    "p.unshift(String(n.tagName).toLowerCase()+(n.id?'#'+n.id:''));}"
    "o.push('path   '+p.join(' > '));"
    "o.push('== attributes ==');"
    "for(i=0;a&&i<a.length&&i<64;i++){var v=String(a[i].value);o.push('  '+a[i].name+' = \"'+(v.length>120?v.slice(0,117)+'...':v)+'\"');}"
    "if(!a||!a.length)o.push('  (none)');"
    "o.push('== state ==');"
    "var fc=/^(input|select|textarea|button|option|form)$/.test(String(e.tagName).toLowerCase());"
    "var st=['id','className','hidden','href','src','textContent'];"
    "if(fc)st.splice(2,0,'value','checked','disabled','type','name');"
    "for(i=0;i<st.length;i++){try{k=e[st[i]];if(k===undefined||k===''||k===false)continue;k=String(k);"
    "o.push('  '+st[i]+': '+(k.length>120?k.slice(0,117)+'...':k));}catch(z){}}"
    "o.push('== geometry ==');"
    "try{var r=e.getBoundingClientRect();o.push('  x '+r.left+'  y '+r.top+'  w '+r.width+'  h '+r.height);}catch(z){}"
    "try{o.push('  offset '+e.offsetWidth+' x '+e.offsetHeight+'  client '+e.clientWidth+' x '+e.clientHeight);}catch(z){}"
    "try{o.push('shadowRoot: '+(e.shadowRoot?e.shadowRoot.mode:'none'));}catch(z){}"
    "return o.join('\\n');";

static const char JS_STORAGE[] =
    "var o=[],i,k,n;"
    "o.push('== cookies (script-visible) ==');"
    "var c=String(document.cookie||'');if(c){var cs=c.split(';');for(i=0;i<cs.length&&i<128;i++)o.push('  '+cs[i].trim().slice(0,160));}"
    "else o.push('  (none)');"
    "var S=['localStorage','sessionStorage'];"
    "for(n=0;n<S.length;n++){o.push('== '+S[n]+' ==');var s;try{s=window[S[n]];}catch(z){s=null;}"
    "if(!s){o.push('  (unavailable on this page)');continue;}"
    "var m=s.length|0;if(!m)o.push('  (empty)');"
    "for(i=0;i<m&&i<256;i++){k=s.key(i);var v=String(s.getItem(k));o.push('  '+k+' = '+(v.length>120?v.slice(0,117)+'...':v));}}"
    "return o.join('\\n');";

static const char *const JS_BODY[FBP_COUNT] = { NULL, JS_HTML, JS_CSS, JS_SCRIPT, JS_NET, JS_PROFILE, JS_THROWS,
                                                JS_DOM, JS_STORAGE };

static int tab_ok(int tab) { return tab >= 0 && tab < FBP_COUNT; }

const char *fbp_tab_label(int tab) { return TAB_LABEL[tab_ok(tab) ? tab : FBP_CONSOLE]; }

static int ieq(const char *a, const char *b) {
    for (; *a != '\0' && *b != '\0'; ++a, ++b) {
        char ca = (*a >= 'A' && *a <= 'Z') ? (char)(*a + ('a' - 'A')) : *a;
        char cb = (*b >= 'A' && *b <= 'Z') ? (char)(*b + ('a' - 'A')) : *b;
        if (ca != cb) return 0;
    }
    return *a == '\0' && *b == '\0';
}

int fbp_tab_from_name(const char *name) {
    if (name == NULL) return -1;
    for (int t = 0; t < FBP_COUNT; ++t)
        if (ieq(name, TAB_LABEL[t])) return t;
    return -1;
}

int fbp_tab_wrap(int tab, int dir) {
    if (!tab_ok(tab)) tab = FBP_CONSOLE;
    int step = (dir > 0) ? 1 : (dir < 0) ? FBP_COUNT - 1 : 0;
    return (tab + step) % FBP_COUNT;
}

void fbp_tab_span(int tab, double cell_w, double pad_cells, double *x, double *w) {
    if (!tab_ok(tab)) tab = FBP_CONSOLE;
    double edge = 0.0;
    for (int t = 0; t < tab; ++t)
        edge += cell_w * ((double)strlen(TAB_LABEL[t]) + 2.0 * pad_cells);
    if (x != NULL) *x = edge;
    if (w != NULL) *w = cell_w * ((double)strlen(TAB_LABEL[tab]) + 2.0 * pad_cells);
}

int fbp_tab_at(double px, double cell_w, double pad_cells) {
    if (!(cell_w > 0.0) || px < 0.0) return -1;
    for (int t = 0; t < FBP_COUNT; ++t) {
        double x, w;
        fbp_tab_span(t, cell_w, pad_cells, &x, &w);
        if (px >= x && px < x + w) return t;
    }
    return -1;
}

int fbp_is_pane(int tab) { return tab_ok(tab) && tab != FBP_CONSOLE; }

static size_t quote(const char *s, size_t n, size_t max, char *out, size_t cap) {
    if (out == NULL || cap == 0 || (s == NULL && n > 0) || n > max) return 0;
    size_t o = 0;
    if (o + 1 >= cap) return 0;
    out[o++] = '"';
    for (size_t i = 0; i < n; ++i) {
        unsigned char c = (unsigned char)s[i];
        if (c == '\0') return 0;
        char esc[8];
        size_t el;
        if (c == '"' || c == '\\') { esc[0] = '\\'; esc[1] = (char)c; el = 2; }
        else if (c == '\n') { esc[0] = '\\'; esc[1] = 'n'; el = 2; }
        else if (c == '\r') { esc[0] = '\\'; esc[1] = 'r'; el = 2; }
        else if (c == '\t') { esc[0] = '\\'; esc[1] = 't'; el = 2; }
        else if (c < 0x20 || c == 0x7f) {
            int r = snprintf(esc, sizeof esc, "\\u%04x", (unsigned)c);
            if (r < 0 || (size_t)r >= sizeof esc) return 0;
            el = (size_t)r;
        } else { esc[0] = (char)c; el = 1; }
        if (o + el + 2 > cap) return 0;       /* room for the closing quote and the NUL */
        memcpy(out + o, esc, el);
        o += el;
    }
    if (o + 2 > cap) return 0;
    out[o++] = '"';
    out[o] = '\0';
    return o;
}

size_t fbp_js_quote(const char *s, size_t n, char *out, size_t cap) {
    return quote(s, n, FBP_SELECTOR_MAX, out, cap);
}

fbp_css_kind fbp_css_line(const char *pane, long line, size_t *at, size_t *len) {
    if (pane == NULL || at == NULL || len == NULL || line < 1) return FBP_CSS_NONE;   /* 0 is the heading */
    const char *p = pane;
    for (long i = 0; i < line; ++i) {
        if (i > 0 && p[0] == '=' && p[1] == '=') return FBP_CSS_NONE;                 /* past the rules */
        if ((p = strchr(p, '\n')) == NULL) return FBP_CSS_NONE;
        ++p;
    }
    size_t n = strcspn(p, "\n");
    if (n == 0 || (p[0] == '=' && p[1] == '=')) return FBP_CSS_NONE;
    *at = (size_t)(p - pane);
    *len = 0;
    if (p[0] != ' ') return FBP_CSS_RULE;
    if (n <= FBP_CSS_MARK_COLS || p[1] != ' ' || strchr(" ~-", p[2]) == NULL || p[3] != ' ') return FBP_CSS_NONE;
    *at += FBP_CSS_MARK_COLS;
    *len = n - FBP_CSS_MARK_COLS;
    return FBP_CSS_DECL;
}

size_t fbp_css_edit_expr(long line, const char *text, size_t n, int toggle, char *out, size_t cap) {
    if (out == NULL || line < 0) return 0;
    int r = snprintf(out, cap, "cssEdit(%ld,", line);
    if (r < 0 || (size_t)r >= cap) return 0;
    size_t o = (size_t)r, q = quote(text, n, FBP_EDIT_MAX, out + o, cap - o);
    if (q == 0) return 0;
    o += q;
    r = snprintf(out + o, cap - o, ",%d)", toggle ? 1 : 0);
    return (r < 0 || (size_t)r >= cap - o) ? 0 : o + (size_t)r;
}

size_t fbp_expr(int tab, const char *sel, size_t n, char *out, size_t cap) {
    if (out == NULL || !fbp_is_pane(tab) || (sel == NULL && n > 0)) return 0;
    char q[2 * FBP_SELECTOR_MAX * 3 + 8];
    size_t ql = fbp_js_quote(sel, n, q, sizeof q);
    if (ql == 0) return 0;
    static const char HEAD[] = "(function(q){";
    static const char MID[] = "})(";
    const char *body = JS_BODY[tab];
    size_t need = (sizeof HEAD - 1) + strlen(body) + (sizeof MID - 1) + ql + 1 /* ')' */ + 1 /* NUL */;
    if (need > cap) return 0;
    size_t o = 0;
    memcpy(out + o, HEAD, sizeof HEAD - 1); o += sizeof HEAD - 1;
    size_t bl = strlen(body);
    memcpy(out + o, body, bl); o += bl;
    memcpy(out + o, MID, sizeof MID - 1); o += sizeof MID - 1;
    memcpy(out + o, q, ql); o += ql;
    out[o++] = ')';
    out[o] = '\0';
    return o;
}

size_t fbp_pick_expr(fbp_pick what, long n, int x, int y, char *out, size_t cap) {
    if (out == NULL || cap == 0 || n < 0) return 0;
    int r;
    switch (what) {
    case FBP_PICK_NODE:  r = snprintf(out, cap, "pickNode(%ld,%d,%d)", n, x, y); break;
    case FBP_PICK_PEEK:  r = snprintf(out, cap, "pickNode(%ld,%d,%d,1)", n, x, y); break;
    case FBP_PICK_LINE:  r = snprintf(out, cap, "pickLine(%ld)", n); break;
    case FBP_PICK_WHERE: r = snprintf(out, cap, "pickedLine()"); break;
    default: return 0;
    }
    return (r < 0 || (size_t)r >= cap) ? 0 : (size_t)r;
}

/* A decimal at *s, then the byte `end`. 0, or -1. */
static int read_int(const char **s, long max, int neg_ok, char end, long *out) {
    const char *p = *s;
    int neg = neg_ok && *p == '-';
    long v = 0;
    if (neg) ++p;
    if (*p < '0' || *p > '9') return -1;
    for (; *p >= '0' && *p <= '9'; ++p) {
        v = v * 10 + (*p - '0');
        if (v > max) return -1;
    }
    if (*p != end) return -1;
    *s = p + 1;
    *out = neg ? -v : v;
    return 0;
}

int fbp_pick_reply(const char *s, long *node, int box[4], char *label, size_t cap) {
    if (s == NULL || node == NULL || box == NULL || label == NULL || cap == 0) return -1;
    if (read_int(&s, 0x7FFFFFFL * 10, 0, '\t', node) != 0) return -1;
    for (int k = 0; k < 4; ++k) {
        long v;
        if (read_int(&s, FBP_COORD_MAX, 1, k == 3 ? '\t' : ' ', &v) != 0) return -1;
        box[k] = (int)v;
    }
    size_t i = *s == '<', n = 0;
    for (; s[i] != '\0' && n + 1 < cap; ++i) {
        unsigned char c = (unsigned char)s[i];
        if (c >= 0x20 && c != 0x7F && !(c == '>' && s[i + 1] == '\0')) label[n++] = s[i];
    }
    if (s[i] != '\0')                          /* cut: never through a character */
        while (n > 0 && ((unsigned char)s[i] & 0xC0u) == 0x80u) { --n; --i; }
    label[n] = '\0';
    return 0;
}

/* pane's line `line`, or NULL past the end. */
static const char *pane_line(const char *pane, long line, size_t *n) {
    if (pane == NULL || line < 0) return NULL;
    for (; line > 0; --line) {
        pane = strchr(pane, '\n');
        if (pane == NULL) return NULL;
        ++pane;
    }
    *n = strcspn(pane, "\n");
    return pane;
}

/* Digits of p[0,n) from *i: a number of 1 to 8 digits, or 0. */
static int digits(const char *p, size_t n, size_t *i) {
    int v = 0, k = 0;
    for (; *i < n && p[*i] >= '0' && p[*i] <= '9'; ++*i, ++k) {
        if (k == 8) return 0;
        v = v * 10 + (p[*i] - '0');
    }
    return v;
}

int fbp_src_line(const char *pane, long line, size_t *name_at, size_t *name_len) {
    static const char HEAD[] = "== source ", TAIL[] = " ==";
    const size_t H = sizeof HEAD - 1, T = sizeof TAIL - 1;
    size_t n = 0, i = 1;
    const char *p = pane_line(pane, line, &n);
    if (p == NULL || n < 9 || (p[0] != ' ' && p[0] != '>')) return 0;
    while (i < n && p[i] == ' ') ++i;
    size_t from = i;
    int num = digits(p, n, &i);
    if (num <= 0 || i < 7 || (from > 1 && i != 7) || i + 2 > n || (p[i] != ' ' && p[i] != '|') || p[i + 1] != ' ') return 0;
    /* The section it is in: only source lines may stand between them. */
    while (p > pane) {
        const char *q = p - 1;
        while (q > pane && q[-1] != '\n') --q;
        n = (size_t)(p - 1 - q);
        p = q;
        if (n >= 2 && p[0] == '=' && p[1] == '=') {
            if (n <= H + T || memcmp(p, HEAD, H) != 0 || memcmp(p + n - T, TAIL, T) != 0) return 0;
            *name_at = (size_t)(p - pane) + H;
            *name_len = n - H - T;
            return num;
        }
    }
    return 0;
}

long fbp_src_code(const char *pane, long line) {
    size_t at = 0, len = 0, n = 0;
    for (; fbp_src_line(pane, line, &at, &len) > 0; ++line) {
        const char *p = pane_line(pane, line, &n), *bar = memchr(p, '|', n < 10 ? n : 10);
        if (bar != NULL && bar > p && bar[-1] >= '0' && bar[-1] <= '9') return line;
    }
    return -1;
}

int fbp_src_pick(const char *pane, long line) {
    size_t n = 0, i = 0;
    const char *p = pane_line(pane, line, &n);
    int num = p != NULL ? digits(p, n, &i) : 0;
    return num > 0 && i + 1 < n && p[i] == '.' && p[i + 1] == ' ' ? num : 0;
}
