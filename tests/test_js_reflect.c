/* test_js_reflect -- spec/js_reflect.md: each row is one page expression and the answer Firefox 153
 * gives for it. */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>

#include "dom.h"
#include "html_parse.h"
#include "js_dom.h"
#include "js_native.h"
#include "js_reflect.h"
#include "js_sandbox.h"
#include "url.h"

static const char HTML[] =
    "<!DOCTYPE html><html lang=es><head><style id=st>a{color:red}</style></head><body>"
    "<div id=d>x</div><a id=a href='/p?q#h' target=_blank>l</a>"
    "<table id=t><caption>c</caption><thead><tr><th>h</th></tr></thead>"
    "<tbody><tr id=r1><td>1</td><td id=c2 colspan=2>2</td></tr><tr id=r2><td>3</td></tr></tbody></table>"
    "<dialog id=dg>hi</dialog><label id=l for=i1>L</label>"
    "<form id=f><input id=i1 name=n value=5 type=number step=2 maxlength=7 required>"
    "<input id=cb type=checkbox checked><button id=b>go</button></form><input id=out form=f>"
    "<img id=im width=10 loading=lazy><script id=sc type=x defer></script>"
    "<svg id=s><use id=u></use></svg></body></html>";

typedef struct fixture { hp_document *doc; dom_index *idx; js_context *ctx; jd_opaque op; } fixture;

static int setup(void **state) {
    fixture *f = (fixture *)calloc(1, sizeof *f);
    if (f == NULL) return -1;
    if (hp_parse(HTML, sizeof HTML - 1, NULL, &f->doc) != HP_OK) return -1;
    if (dom_build(f->doc, &f->idx) != DOM_OK) return -1;
    if (js_context_new(NULL, &f->ctx) != JS_OK) return -1;
    if (jd_install(f->ctx, f->idx, &f->op) != JD_OK) return -1;
    static const char nav[] = "globalThis.navigator=Object.create({});";
    js_result r;
    memset(&r, 0, sizeof r);
    if (js_eval(f->ctx, nav, sizeof nav - 1, &r) != JS_OK) return -1;
    js_result_free(&r);
    static const char href[] = "https://h.example/d/p";
    url_parts parts;
    if (url_split(href, &parts) != URL_OK || jd_set_location(f->ctx, href, &parts) != JD_OK) return -1;
    if (jrf_install_navigator(f->ctx) != 0) return -1;
    if (jn_seal(f->ctx) != 0) return -1;
    *state = f;
    return 0;
}

static int teardown(void **state) {
    fixture *f = (fixture *)*state;
    js_context_free(f->ctx);
    dom_free(f->idx);
    hp_document_free(f->doc);
    free(f);
    return 0;
}

typedef struct row { const char *src, *want; } row;

static void check(void **state, const row *rows, size_t n) {
    fixture *f = (fixture *)*state;
    int bad = 0;
    for (size_t i = 0; i < n; ++i) {
        char src[1600];
        int w = snprintf(src, sizeof src,
                         "(function(){var $=function(i){return document.getElementById(i)};"
                         "function T(g){try{g();return 'ok'}catch(e){return e.name}} try{return String(%s)}catch(e){return 'THREW '+e+e.stack}})()", rows[i].src);
        assert_true(w > 0 && (size_t)w < sizeof src);
        js_result r;
        memset(&r, 0, sizeof r);
        assert_int_equal(js_eval(f->ctx, src, (size_t)w, &r), JS_OK);
        const char *got = r.value != NULL ? r.value : "(null)";
        if (strcmp(got, rows[i].want) != 0) {
            print_error("%s\n    got  %s\n    want %s\n", rows[i].src, got, rows[i].want);
            ++bad;
        }
        js_result_free(&r);
    }
    assert_int_equal(bad, 0);
}

/* spec/js_doc_all.md: the one [[IsHTMLDDA]] object. */
/* The host bridge is not a page-visible name: a classic script owns `var dom`. */
static void test_host_bridge_names(void **state) {
    static const row R[] = {
        { "(0,eval)('var dom=5; dom')", "5" },
        { "(0,eval)('var locale_data=7; locale_data')", "7" },
        { "'__NEXT_PRELOADREADY' in window", "false" },
        /* read unguarded at start-up (Violentmonkey: `{getAsFileSystemHandle}=DataTransferItem.prototype`) */
        { "[typeof DataTransferItem.prototype,T(function(){new DataTransferItem()})]", "object,TypeError" },
        { "FileSystemFileEntry.prototype instanceof FileSystemEntry&&RadioNodeList.prototype instanceof NodeList", "true" },
        { "document.getElementsByTagName('p').length>=0&&document.body.tagName", "BODY" },
    };
    check(state, R, sizeof R / sizeof R[0]);
}

/* The event interfaces as Firefox 153 answers them (spec/js_event_model.md). */
static void test_event_model(void **state) {
    static const row R[] = {
        { "['composed','returnValue','cancelBubble','srcElement'].every(function(k){return k in Event.prototype})&&"
          "'getCoalescedEvents' in PointerEvent.prototype&&'inputType' in InputEvent.prototype", "true" },
        { "Object.getOwnPropertyNames(new MouseEvent('x',{clientX:5})).join()", "isTrusted" },
        { "(function(){var e=document.createEvent('MouseEvents');e.initMouseEvent('click',true,true,window,2,1,2,3,4,true,false,false,false,1,null);"
          "return [e instanceof MouseEvent,e.type,e.bubbles,e.detail,e.screenY,e.clientX,e.ctrlKey,e.button,e.which].join()})()",
          "true,click,true,2,2,3,true,1,2" },
        { "(function(){var e=document.createEvent('CustomEvent');e.initCustomEvent('q',false,true,{a:1});return e.type+e.cancelable+e.detail.a})()", "qtrue1" },
        { "T(function(){Event('x')})+T(function(){new Event})+T(function(){Event.prototype.type})+T(function(){document.createEvent('zz')})",
          "TypeErrorTypeErrorTypeErrorNotSupportedError" },
        { "T(function(){document.dispatchEvent(document.createEvent('Event'))})+T(function(){document.dispatchEvent({type:'x'})})",
          "InvalidStateErrorTypeError" },
        { "(function(){var e=new Event('x');e.type='y';return e.type+e.isTrusted})()", "xfalse" },
        { "(function(){var e=new Event('x',{cancelable:true});e.returnValue=false;e.cancelBubble=true;return [e.defaultPrevented,e.returnValue,e.cancelBubble].join()})()",
          "true,false,true" },
        { "(function(){var s=0,p,d=document.createElement('div');d.addEventListener('x',function(e){s=window.event===e;p=e.composedPath().length});"
          "var e=new Event('x');d.dispatchEvent(e);return [s,p,window.event,e.composedPath().length,e.target===d,e.currentTarget].join()})()",
          "true,1,,0,true," },
        { "(function(){class M extends Event{constructor(){super('m',{bubbles:true})}};var e=new M;return [e instanceof M,e.type,e.bubbles].join()})()", "true,m,true" },
        { "(function(){var n,b=document.createElement('button');b.onclick=function(e){n=[e.constructor.name,e.pointerId,e.which,e.composed].join()};b.click();return n})()",
          "PointerEvent,-1,1,true" },
        { "new WheelEvent('w',{deltaY:10}).wheelDelta", "-10" },
        { "[new CloseEvent('c',{code:1000,wasClean:true}).code,new SubmitEvent('s').submitter,new PageTransitionEvent('p').persisted].join()", "1000,,false" },
        { "String(new Event('x'))+Object.getOwnPropertyDescriptor(Event.prototype,'type').get.name", "[object Event]get type" },
    };
    check(state, R, sizeof R / sizeof R[0]);
}

/* What pages look for on prototypes and on the window (spec/js_idl.md). */
static void test_idl_members(void **state) {
    static const row R[] = {
        { "(function(){var t=new DataTransfer();t.setData('Text','a');t.setData('text/HTML','<b>');t.setData('text/plain','b');"
          "return [t.types.join('+'),t.getData('text'),t.getData('zz'),t.items.length,t.items[0].kind,t.items[1].type,t.files.length,"
          "t.effectAllowed,t.dropEffect].join()})()", "text/html+text/plain,b,,2,string,text/plain,0,none,none" },
        { "(function(){var t=new DataTransfer();t.items.add(new File(['x'],'f.txt',{type:'text/plain'}));t.items.add('s','text/plain');"
          "t.clearData('text/plain');var r=[t.types.join('+'),t.files[0].name,t.items[0].getAsFile().size];t.items.clear();"
          "return r.concat(t.items.length,typeof t.items[0]).join()})()", "Files,f.txt,1,0,undefined" },
        { "T(function(){DataTransfer()})+T(function(){DataTransfer.prototype.types})+Object.prototype.toString.call(new DataTransfer)",
          "TypeErrorTypeError[object DataTransfer]" },
        { "'isIntersecting' in IntersectionObserverEntry.prototype&&'intersectionRatio' in IntersectionObserverEntry.prototype&&"
          "'contentBoxSize' in ResizeObserverEntry.prototype", "true" },
        { "T(function(){new IntersectionObserverEntry({})})+T(function(){IntersectionObserverEntry.prototype.time})", "TypeErrorTypeError" },
        { "['size','type'].every(function(k){return k in Blob.prototype})&&'canPlayType' in HTMLMediaElement.prototype&&"
          "'rel' in HTMLAnchorElement.prototype&&'keys' in NodeList.prototype&&'disabled' in HTMLInputElement.prototype", "true" },
        { "Object.getOwnPropertyDescriptor(Blob.prototype,'size').get.call(new Blob(['abc']))", "3" },
        { "T(function(){Object.getOwnPropertyDescriptor(Blob.prototype,'size').get.call({})})", "TypeError" },
        { "(function(){var i=document.createElement('input');Object.getOwnPropertyDescriptor(HTMLInputElement.prototype,'name').set.call(i,'q');"
          "return i.name+i.getAttribute('name')})()", "qq" },
        { "new Blob(['ab'],{type:'text/plain'}).size+new Blob(['ab'],{type:'text/plain'}).type", "2text/plain" },
        { "HTMLMediaElement.HAVE_METADATA+HTMLMediaElement.prototype.HAVE_ENOUGH_DATA", "5" },
        { "(function(){var o=new Option('t','v',true);return [o instanceof HTMLOptionElement,o.value,o.textContent,o.hasAttribute('selected'),Option.prototype===HTMLOptionElement.prototype].join()})()",
          "true,v,t,true,true" },
        { "[typeof isSecureContext,clientInformation===navigator,menubar.visible,status==='',typeof origin,window.onload,'onprogress' in window].join()",
          "boolean,true,true,true,string,,true" },
        { "(0,eval)('var status2=1; var origin=3; origin')", "3" },
    };
    check(state, R, sizeof R / sizeof R[0]);
}

static void test_document_all(void **state) {
    static const row ROWS[] = {
        {"typeof document.all", "undefined"},
        {"document.all===undefined", "false"},
        {"document.all==null", "true"},
        {"!document.all", "true"},
        {"document.all===document.all", "true"},
        {"'all' in document", "true"},
        {"Object.prototype.toString.call(document.all)", "[object HTMLAllCollection]"},
        {"document.all instanceof HTMLAllCollection", "true"},
        {"document.all.length===document.getElementsByTagName('*').length", "true"},
        {"document.all[0].tagName", "HTML"},
        {"document.all.d.id+document.all['d'].id+document.all('d').id", "ddd"},
        {"document.all.n.id", "i1"},
        {"document.all.namedItem('zzz')", "null"},
        {"document.all.zzz", "undefined"},
        {"document.all()", "null"},
        {"[...document.all].length===document.all.length", "true"},
        {"(function(){var v;return v||v===document.all?'bad':'ok'})()", "ok"},
        {"(function(){var n=document.all.length,e=document.createElement('p');document.body.appendChild(e);"
         "var m=document.all.length;e.remove();return m-n})()", "1"},
    };
    check(state, ROWS, sizeof ROWS / sizeof ROWS[0]);
}
#define CHECK(rows) check(state, rows, sizeof rows / sizeof rows[0])

static void test_node_constants(void **state) {
    static const row r[] = {
        { "[Node.DOCUMENT_TYPE_NODE,$('d').TEXT_NODE,document.DOCUMENT_NODE,$('d').firstChild.ELEMENT_NODE]", "10,3,9,1" },
        { "Node.DOCUMENT_POSITION_FOLLOWING&$('d').compareDocumentPosition($('a'))", "4" },
        { "$('d').baseURI===document.baseURI", "true" },
        { "$('d').lookupNamespaceURI(null)", "http://www.w3.org/1999/xhtml" },
    };
    CHECK(r);
}

static void test_namespaced_attributes(void **state) {
    static const row r[] = {
        { "(function(){var u=document.createElementNS('http://www.w3.org/2000/svg','use'),x='http://www.w3.org/1999/xlink';"
          "u.setAttributeNS(x,'href','#i');u.setAttributeNS(x,'xlink:role','r');"
          "return [u.getAttributeNS(x,'href'),u.getAttribute('href'),u.getAttributeNS(x,'role'),u.hasAttributeNS(x,'nope'),"
          "u.getAttributeNS(x,'nope'),(u.removeAttributeNS(x,'role'),u.hasAttributeNS(x,'role'))]})()", "#i,#i,r,false,,false" },
        { "(function(){var n=document.createAttribute('data-k');n.value='7';$('d').setAttributeNode(n);var g=$('d').getAttributeNode('data-k');"
          "var s=[g.name,g.value,g.ownerElement===$('d'),$('d').getAttribute('data-k')];$('d').removeAttributeNode(g);"
          "return s.concat([$('d').hasAttribute('data-k'),$('d').getAttributeNode('zz')])})()", "data-k,7,true,7,false," },
    };
    CHECK(r);
}

static void test_reflection(void **state) {
    static const row r[] = {
        { "[$('d').tabIndex,$('a').tabIndex,$('b').tabIndex]", "-1,0,0" },
        { "($('d').tabIndex=3,[$('d').tabIndex,$('d').getAttribute('tabindex')])", "3,3" },
        { "[$('d').lang,document.documentElement.lang,$('d').dir]", ",es," },
        { "($('d').dir='RTL',$('d').dir)", "rtl" },
        { "[String($('a')).slice(-6),'x'+document.createElement('area'),String($('d'))]", "/p?q#h,x,[object HTMLDivElement]" },
        { "[$('d').title,($('d').title='t',$('d').getAttribute('title')),document.createElement('i').title]", ",t," },
        { "($('d').dir='zz',$('d').dir)", "" },
        { "[$('d').ariaLabel,($('d').ariaLabel='q',$('d').getAttribute('aria-label')),($('d').ariaLabel=null,$('d').hasAttribute('aria-label'))]", ",q,false" },
        { "[$('i1').required,$('i1').maxLength,$('i1').minLength,$('i1').placeholder]", "true,7,-1," },
        { "($('i1').required=false,$('i1').hasAttribute('required'))", "false" },
        { "[$('a').target,$('a').hreflang,$('a').download]", "_blank,," },
        { "[$('im').loading,($('im').loading='x',$('im').loading)]", "lazy,eager" },
        { "(function(){var s=document.createElement('script');s.defer=true;return [s.defer,s.noModule,s.crossOrigin,s.async,(s.async=false,s.async)]})()", "true,false,,true,false" },
        { "[$('d').isContentEditable,$('d').contentEditable,$('d').draggable,$('im').draggable]", "false,inherit,false,true" },
        { "[$('d').inert,($('d').inert=true,$('d').hasAttribute('inert')),($('d').inert=false,$('d').inert)]", "false,true,false" },
        { "(function(){function u(t,k,v){var e=document.createElement(t);e.setAttribute(k,v);return e[k]}"
          "return [u('a','href','/x?y'),u('script','src','https://a.b/c.js'),u('img','src','../i.png'),u('a','href',''),document.createElement('a').href,"
          "'src' in $('d'),'href' in $('d')]})()", "https://h.example/x?y,https://a.b/c.js,https://h.example/i.png,https://h.example/d/p,,false,false" },
        { "(function(){'use strict';var e=document.createElement('p');e.style='color: red';e.classList='a b';return [e.getAttribute('style'),e.classList.length]})()",
          "color: red;,2" },   /* Firefox serializes the declaration block */
        { "(function(){'use strict';var a=document.createElement('a');a.href='/x?y';a.hash='z';a.search='?q=1';a.pathname='/w';return a.href})()",
          "https://h.example/w?q=1#z" },
        { "'required' in $('d')", "false" },
        { "'popover' in $('d')", "true" },
    };
    CHECK(r);
}

static void test_tables(void **state) {
    static const row r[] = {
        { "[$('t').rows.length,$('t').tBodies.length,$('t').tHead.rows.length,$('t').tFoot,$('t').caption.textContent]", "3,1,1,,c" },
        { "[$('r1').cells.length,$('r1').rowIndex,$('r1').sectionRowIndex,$('c2').cellIndex,$('c2').colSpan,$('c2').rowSpan]", "2,1,0,1,2,1" },
        { "(function(){var x=$('t').insertRow(-1),c=x.insertCell(0);c.textContent='n';var s=[$('t').rows.length,x.cells.length,x.parentNode===$('t').tBodies[0]];"
          "$('t').deleteRow(-1);return s.concat($('t').rows.length)})()", "4,1,true,3" },
        { "T(function(){$('t').insertRow(99)})", "IndexSizeError" },
        { "(function(){var f=$('t').createTFoot();var s=f===$('t').tFoot;$('t').deleteTFoot();return [s,$('t').tFoot]})()", "true," },
    };
    CHECK(r);
}

static void test_dialog(void **state) {
    static const row r[] = {
        { "(function(){var g=$('dg'),n=0;g.addEventListener('close',function(){n++});g.showModal();var o=g.open,t=T(function(){g.showModal()});"
          "g.close('v');return [o,t,g.open,g.returnValue]})()", "true,ok,false,v" },
    };
    CHECK(r);
}

static void test_forms(void **state) {
    static const row r[] = {
        { "[$('i1').form===$('f'),$('out').form===$('f'),$('b').form===$('f'),$('l').form===$('f')]", "true,true,true,true" },
        { "[$('l').htmlFor,$('l').control===$('i1'),$('i1').labels.length]", "i1,true,1" },
        { "($('i1').value='9',$('i1').stepUp(),[$('i1').value,$('i1').valueAsNumber])", "11,11" },
        { "($('cb').checked=false,$('f').reset(),[$('i1').value,$('cb').checked,$('cb').defaultChecked])", "5,true,true" },
        { "[$('i1').files,typeof $('b').formAction,$('b').checkValidity()]", ",string,true" },
        { "(function(){var r=new DOMRect(5,6,-2,4);return [r.left,r.right,r.bottom,JSON.parse(JSON.stringify(r)).width]})()", "3,5,10,-2" },
    };
    CHECK(r);
}

static void test_sheet_internals_fragments(void **state) {
    static const row r[] = {
        /* GitLab's Vue 3 mounts its sign-in form through new DocumentFragment(). */
        { "(function(){var h=document.createElement('div');h.innerHTML='<b>1</b><i>2</i>';var f=new DocumentFragment();f.replaceChildren(...h.childNodes);"
          "return [f instanceof DocumentFragment,f.childNodes.length,h.childNodes.length,h.appendChild(f)===f,h.innerHTML]})()", "true,2,0,true,<b>1</b><i>2</i>" },
        { "(function(){var h=document.createElement('div'),t=new Text('a<'),c=new Comment('m');class X extends Text{};var x=new X('z');h.append(t,c,x);"
          "return [t.nodeType,t.data,c.nodeType,x instanceof X,new Text().data==='',Text.prototype.constructor===Text,h.innerHTML,T(function(){Text('q')})]})()",
          "3,a<,8,true,true,true,a&lt;<!--m-->z,TypeError" },
        { "[new Document() instanceof Document,document.implementation.createDocument(null,'r').documentElement.tagName.toLowerCase()]", "true,r" },
        { "[$('st').sheet===document.styleSheets[0],$('st').sheet.cssRules.length]", "true,1" },
        { "(function(){class X extends HTMLElement{};customElements.define('x-i',X);var e=new X(),i=e.attachInternals();i.setFormValue('a');"
          "i.states.add('on');return [i.states.has('on'),i.form,T(function(){e.attachInternals()}),T(function(){$('d').attachInternals()})]})()",
          "true,,NotSupportedError,NotSupportedError" },
        { "(function(){var f=document.createDocumentFragment(),p=document.createElement('p');p.textContent='z';f.append(p);"
          "return [f.contains(p),f.isConnected,f.parentNode,f.textContent,f.lastElementChild===p,f.nodeName,f.ownerDocument===document]})()",
          "true,false,,z,true,#document-fragment,true" },
        { "(function(){var f=document.createDocumentFragment(),a=document.createElement('a'),t=document.createTextNode('q');$('d').appendChild(a);f.append(a,t);"
          "return [f instanceof DocumentFragment,a.parentNode===f,t.parentNode===f,a.parentElement,a.getRootNode()===f,f.children.length,$('d').contains(a),"
          "($('d').appendChild(f),f.childNodes.length),a.parentNode===$('d'),$('d').attachShadow({mode:'open'}) instanceof ShadowRoot]})()",
          "true,true,true,,true,1,false,0,true,true" },
        { "(function(){var t=document.createElement('template');t.innerHTML='<b>1</b><!--m-->';var c=document.importNode(t.content,true);"
          "return [t.content instanceof DocumentFragment,c.lastChild.parentNode===c,c.firstChild.parentNode===c,t.content.firstChild.parentNode===t.content,c.isConnected]})()",
          "true,true,true,true,false" },
        { "(function(){var s=document.createElement('div').attachShadow({mode:'open'}),p=document.createElement('p');s.appendChild(p);"
          "return [s.contains(p),s.contains($('d')),s.nodeType,s.parentNode]})()", "true,false,11," },
    };
    CHECK(r);
}

static void test_document(void **state) {
    static const row r[] = {
        { "document.scrollingElement===document.documentElement", "true" },
        { "[document.doctype.name,document.contentType,document.fullscreenEnabled,document.fullscreenElement]", "html,text/html,false," },
        { "typeof document.getSelection().rangeCount", "number" },
        { "document.getElementsByTagNameNS('*','td').length", "3" },
        { "[typeof HTMLUnknownElement,$('t').tBodies[0] instanceof HTMLTableSectionElement,document.documentElement instanceof HTMLHtmlElement]",
          "function,true,true" },
        { "[$('s').getBBox().width,typeof $('s').createSVGPoint().matrixTransform]", "0,function" },
        { "'getBBox' in $('d')", "false" },
    };
    CHECK(r);
}

/* spec/url_whatwg.md: the page's URL and URLSearchParams. */
static void test_url_classes(void **state) {
    static const row r[] = {
        { "(function(){'use strict';var u=new URL('HTTPS://H.example:443/a?x=1#f');u.search='?q=a b';u.hash='';u.pathname='/c';u.searchParams.append('r','https://b/?c&d');return u.href})()",
          "https://h.example/c?q=a+b&r=https%3A%2F%2Fb%2F%3Fc%26d" },
        { "(function(){var u=new URL('https://h/?a=1'),p=u.searchParams;u.search='b=2';return [p.get('a'),p.get('b'),p===u.searchParams,(p.delete('b'),u.href)]})()",
          ",2,true,https://h/" },
        { "[new URLSearchParams(new URLSearchParams('a=1&a=2')),new URLSearchParams(new Map([['k','v']])),new URLSearchParams('a=%F1&b=%zz')]",
          "a=1&a=2,k=v,a=%EF%BF%BD&b=%25zz" },
        { "[T(function(){new URL('/x')}),URL.canParse('/x'),URL.canParse('/x','https://h'),URL.parse('x:y').href,new URL('/a',location).href]",
          "TypeError,false,true,x:y,https://h.example/a" },
        { "(function(){var p=new URLSearchParams('a=1&b=2&a=3'),o=[];for(var e of p) o.push(e.join(':'));p.delete('a','1');return [o,p,p.size,p.has('a','3')]})()",
          "a:1,b:2,a:3,b=2&a=3,2,true" },
        { "[Object.prototype.toString.call(new URL('x:y')),Object.keys(new URL('x:y')).length,Object.prototype.toString.call(new URLSearchParams().keys())]",
          "[object URL],0,[object URLSearchParams Iterator]" },
    };
    CHECK(r);
}

static void test_navigator(void **state) {
    static const row r[] = {
        { "[typeof navigator.permissions.query,typeof navigator.mediaDevices.enumerateDevices,typeof navigator.locks.request]",
          "function,function,function" },
        { "[navigator.javaEnabled(),navigator.vendorSub,navigator.getGamepads().length]", "false,,0" },
        { "'serviceWorker' in navigator", "false" },
        { "Object.getOwnPropertyNames(navigator).length", "0" },
    };
    CHECK(r);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test_setup_teardown(test_idl_members, setup, teardown),
        cmocka_unit_test_setup_teardown(test_event_model, setup, teardown),
        cmocka_unit_test_setup_teardown(test_host_bridge_names, setup, teardown),
        cmocka_unit_test_setup_teardown(test_document_all, setup, teardown),
        cmocka_unit_test_setup_teardown(test_node_constants, setup, teardown),
        cmocka_unit_test_setup_teardown(test_namespaced_attributes, setup, teardown),
        cmocka_unit_test_setup_teardown(test_reflection, setup, teardown),
        cmocka_unit_test_setup_teardown(test_tables, setup, teardown),
        cmocka_unit_test_setup_teardown(test_dialog, setup, teardown),
        cmocka_unit_test_setup_teardown(test_forms, setup, teardown),
        cmocka_unit_test_setup_teardown(test_sheet_internals_fragments, setup, teardown),
        cmocka_unit_test_setup_teardown(test_document, setup, teardown),
        cmocka_unit_test_setup_teardown(test_url_classes, setup, teardown),
        cmocka_unit_test_setup_teardown(test_navigator, setup, teardown),
    };
    return cmocka_run_group_tests_name("js_reflect", tests, NULL, NULL);
}
