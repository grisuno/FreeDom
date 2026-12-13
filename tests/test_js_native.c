/*
 * TDD suite for js_native (spec/js_native.md): the host platform must describe itself the
 * way a native browser does -- no shim source behind toString, interface tags, navigator
 * fields on Navigator.prototype, a Firefox-consistent plugin list and an honest CSS.supports.
 *
 * The fixture mirrors the worker's install order (src/tab.c child_load) and then seals.
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <setjmp.h>
#include <string.h>
#include <cmocka.h>

#include "dom.h"
#include "html_parse.h"
#include "js_dom.h"
#include "js_env.h"
#include "js_native.h"
#include "js_sandbox.h"

static const char HTML[] =
    "<!DOCTYPE html><html><head><title>T</title></head>"
    "<body><div id=\"main\"><p>Hi</p><a href=\"/x\">l</a></div></body></html>";

typedef struct fixture {
    hp_document *doc;
    dom_index *idx;
    js_context *ctx;
    jd_opaque op;
} fixture;

static int setup(void **state) {
    fixture *f = (fixture *)calloc(1, sizeof *f);
    if (f == NULL) return -1;
    if (hp_parse(HTML, sizeof HTML - 1, NULL, &f->doc) != HP_OK) return -1;
    if (dom_build(f->doc, &f->idx) != DOM_OK) return -1;
    if (js_context_new(NULL, &f->ctx) != JS_OK) return -1;
    if (jd_install(f->ctx, f->idx, &f->op) != JD_OK) return -1;
    if (je_install_identity_trusted(f->ctx, 1920, 1080, NULL, NULL, 1) != JE_OK) return -1;
    if (je_install_canvas(f->ctx, 7) != JE_OK) return -1;
    if (jn_seal(f->ctx) != 0) return -1;
    *state = f;
    return 0;
}

static int teardown(void **state) {
    fixture *f = (fixture *)*state;
    if (f != NULL) {
        js_context_free(f->ctx);
        dom_free(f->idx);
        hp_document_free(f->doc);
        free(f);
    }
    return 0;
}

#define EXPECT(f, src, expected)                                              \
    do {                                                                      \
        js_result _r;                                                         \
        assert_int_equal(js_eval((f)->ctx, (src), strlen(src), &_r), JS_OK);  \
        assert_non_null(_r.value);                                            \
        assert_string_equal(_r.value, (expected));                            \
        js_result_free(&_r);                                                  \
    } while (0)

#define NATIVE(n) "function " n "() {\n    [native code]\n}"

/* The engine reports errors the way the claimed browser's engine (SpiderMonkey) does: a probe
 * that reads a stack trace, an error's own keys or a message names the engine otherwise. */
static void test_gecko_errors(void **state) {
    fixture *f = (fixture *)*state;
    /* Stack frames are `name@file:line:col`, one per line, never V8's `    at`. */
    EXPECT(f, "(function probe(){ return new Error('x').stack; })().split('\\n')[0].replace(/@.*:\\d+:\\d+$/,'@L')",
           "probe@L");
    EXPECT(f, "/    at /.test(new Error('x').stack)", "false");
    EXPECT(f, "(function(){ return new Error('x').stack; })().charAt(0)", "@");
    /* stack is an accessor on Error.prototype; the location is own data. */
    EXPECT(f, "Object.getOwnPropertyNames(new Error('x')).join()",
           "fileName,lineNumber,columnNumber,message");
    EXPECT(f, "var d=Object.getOwnPropertyDescriptor(Error.prototype,'stack');"
              " typeof d.get+'|'+typeof d.set+'|'+d.enumerable", "function|function|false");
    EXPECT(f, "var e=new Error('x'); typeof e.lineNumber+'|'+typeof e.columnNumber+'|'+typeof e.fileName",
           "number|number|string");
    EXPECT(f, "var e=new TypeError('x'); e.stack='mine'; e.stack+'|'+Object.prototype.hasOwnProperty.call(e,'stack')",
           "mine|false");
    EXPECT(f, "try{ null.x; }catch(e){ typeof e.stack==='string'&&!Object.prototype.hasOwnProperty.call(e,'stack') }",
           "true");
    /* captureStackTrace keeps its V8/Gecko contract: an own stack on the target. */
    EXPECT(f, "var o={}; Error.captureStackTrace(o); typeof o.stack+'|'+Object.prototype.hasOwnProperty.call(o,'stack')",
           "string|true");
    EXPECT(f, "'prepareStackTrace' in Error", "false");
    /* The platform is native: its frames never appear between page frames. */
    EXPECT(f, "(function pg(){ var s, d=document.createElement('div');"
              " d.addEventListener('x', function cb(){ s=new Error('y').stack; });"
              " d.dispatchEvent(new Event('x'));"
              " return s.split('\\n').slice(0,2).map(function(l){ return l.split('@')[0]; }).join(); })()",
           "cb,pg");
    /* Code made by eval()/Function() is named after its caller, as SpiderMonkey does. */
    EXPECT(f, "/^@.* line 1 > eval:1:\\d+$/.test(eval('new Error(1).stack').split('\\n')[0])", "true");
    EXPECT(f, "/^anonymous@.* line 1 > Function:\\d+:\\d+$/.test(Function('return new Error(1).stack')().split('\\n')[0])",
           "true");
    /* Messages. */
    EXPECT(f, "try{ (function r(){ r(); })(); }catch(e){ e.name+': '+e.message }", "InternalError: too much recursion");
    EXPECT(f, "try{ null.x; }catch(e){ e.message }", "can't access property \"x\" of null");
    EXPECT(f, "try{ var u; u.y; }catch(e){ e.message }", "can't access property \"y\" of undefined");
    /* toString of a host getter and of a bound function carry no prefix. */
    EXPECT(f, "Function.prototype.toString.call(Object.getOwnPropertyDescriptor(Navigator.prototype,'userAgent').get)",
           NATIVE("userAgent"));
    EXPECT(f, "(function(){}).bind(null).toString()", "function() {\n    [native code]\n}");
}

/* Host internals are not own keys a page can list: no `__` globals, no wrapper fields. Page
 * properties stay visible, whatever their name. */
static void test_host_keys_hidden(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "Object.getOwnPropertyNames(window).filter(function(k){return k.slice(0,2)==='__';}).join()", "");
    EXPECT(f, "Object.keys(window).filter(function(k){return k.charAt(0)==='_';}).join()", "");
    EXPECT(f, "Object.getOwnPropertyNames(document.createElement('div')).join()", "");
    EXPECT(f, "Object.getOwnPropertyNames(document.getElementById('main')).join()", "");
    EXPECT(f, "Reflect.ownKeys(document.querySelector('p').firstChild).length", "0");
    EXPECT(f, "Object.getOwnPropertyNames(document.body).join()", "");
    /* Reads by name keep working: the platform is intact. */
    EXPECT(f, "var e=document.createElement('div'); e.nodeType+'|'+e.ELEMENT_NODE+'|'+e.nodeValue", "1|1|null");
    EXPECT(f, "document.querySelector('p').firstChild.data", "Hi");
    /* Page-defined properties are listed, on the window and on elements. */
    EXPECT(f, "window.__mine=1; window._x=2; Object.keys(window).filter(function(k){return k.charAt(0)==='_';}).join()",
           "__mine,_x");
    EXPECT(f, "var e=document.createElement('i'); e._h2=1; e.foo=2; Object.getOwnPropertyNames(e).join()", "_h2,foo");
    /* An object the host never marked keeps every key, even a hidden name. */
    EXPECT(f, "var o={}; Object.defineProperty(o,'_h',{value:1}); Object.defineProperty(o,'nodeType',{value:1});"
              " Object.getOwnPropertyNames(o).join()", "_h,nodeType");
}

/* Small identity fields the claimed browser (Firefox on Linux) reports, measured against
 * Firefox 153 with the fingerprint probe of tanda 120. */
static void test_firefox_small_fields(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "navigator.appVersion", "5.0 (X11)");
    EXPECT(f, "navigator.doNotTrack", "unspecified");
    EXPECT(f, "String(navigator.globalPrivacyControl)", "false");
    EXPECT(f, "[typeof screenX,typeof screenY,typeof screenLeft,typeof screenTop,typeof mozInnerScreenX,"
              " typeof scrollMaxY,typeof fullScreen].join()", "number,number,number,number,number,number,boolean");
    EXPECT(f, "document.designMode", "off");
    EXPECT(f, "[typeof TouchEvent, typeof SharedArrayBuffer, String(crossOriginIsolated)].join()",
           "undefined,undefined,false");
    EXPECT(f, "[EventTarget.prototype.addEventListener.length,EventTarget.prototype.removeEventListener.length,"
              " EventTarget.prototype.dispatchEvent.length].join()", "2,2,1");
}

static void test_null_and_idempotent(void **state) {
    fixture *f = (fixture *)*state;
    assert_int_equal(jn_seal(NULL), -1);
    assert_int_equal(jn_seal(f->ctx), 0);
    EXPECT(f, "String(window)", "[object Window]");
}

/* spec/js_native.md 6: a member lives on the interface that declares it, so a page that patches
 * Node.prototype.insertBefore (YouTube's component lifecycle) sees every call on every element. */
static void test_members_live_on_their_interface(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "(function(){var P=Object.prototype.hasOwnProperty,e=document.createElement('input');"
              "function at(k){for(var o=e;o;o=Object.getPrototypeOf(o))if(P.call(o,k))return o===e?'own':o.constructor.name;return '-'}"
              "return 'insertBefore appendChild parentNode textContent isConnected cloneNode setAttribute innerHTML remove classList"
              " children addEventListener click style value'.split(' ').map(at).join()})()",
           "Node,Node,Node,Node,Node,Node,Element,Element,Element,Element,Element,EventTarget,HTMLElement,HTMLElement,HTMLInputElement");
    EXPECT(f, "(function(){var n=[],a=Node.prototype.appendChild,s=Element.prototype.setAttribute,l=EventTarget.prototype.addEventListener;"
              "Node.prototype.appendChild=function(c){n.push('a');return a.call(this,c)};"
              "Element.prototype.setAttribute=function(k,v){n.push(k);return s.call(this,k,v)};"
              "EventTarget.prototype.addEventListener=function(t,f){n.push(t);return l.call(this,t,f)};"
              "var d=document.createElement('div'),p=document.createElement('p'),hit=0;"
              "d.appendChild(p);d.setAttribute('x','1');p.addEventListener('go',function(){hit++});p.dispatchEvent(new Event('go'));"
              "Node.prototype.appendChild=a;Element.prototype.setAttribute=s;EventTarget.prototype.addEventListener=l;"
              "return [n.join(''),p.parentNode===d,d.getAttribute('x'),hit].join()})()", "axgo,true,1,1");
    /* Text, fragments and documents answer through the same Node members. */
    EXPECT(f, "(function(){var t=document.createTextNode('q'),r=document.createDocumentFragment(),N=Node.prototype,"
              "g=function(k){return Object.getOwnPropertyDescriptor(N,k).get};N.appendChild.call(r,t);"
              "return [g('textContent').call(t),g('firstChild').call(r)===t,g('parentNode').call(document),"
              "N.contains.call(document,document.body),g('previousSibling').call(document.body)===document.head].join()})()",
           "q,true,,true,true");
}

/* A host function never shows shim source, whatever way it was published. */
static void test_host_functions_look_native(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "Function.prototype.toString.call(setTimeout)", NATIVE("setTimeout"));
    EXPECT(f, "Function.prototype.toString.call(document.createElement)", NATIVE("createElement"));
    EXPECT(f, "Function.prototype.toString.call(document.querySelector)", NATIVE("querySelector"));
    EXPECT(f, "Function.prototype.toString.call(requestAnimationFrame)", NATIVE("requestAnimationFrame"));
    EXPECT(f, "Function.prototype.toString.call(Element.prototype.getAttribute)", NATIVE("getAttribute"));
    EXPECT(f, "Function.prototype.toString.call(addEventListener)", NATIVE("addEventListener"));
    EXPECT(f, "Function.prototype.toString.call(MutationObserver)", NATIVE("MutationObserver"));
    /* The classic library test for a native implementation. */
    EXPECT(f, "/\\{\\s*\\[native code\\]\\s*\\}/.test(''+document.getElementById)", "true");
    /* A closure a host function creates later is host code too. */
    EXPECT(f, "var d=document.createElement('div');/native code/.test(''+d.addEventListener)", "true");
}

/* No global function leaks source: the sweep is the property, not a hand-picked list. */
static void test_no_global_leaks_source(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f,
        "(function(){var bad=[];Object.getOwnPropertyNames(window).forEach(function(k){"
        " var v;try{v=window[k];}catch(e){return;}"
        " if(typeof v==='function'&&!/\\[native code\\]/.test(Function.prototype.toString.call(v)))bad.push(k);"
        " if(typeof v==='function'&&v.prototype){Object.getOwnPropertyNames(v.prototype).forEach(function(m){"
        "  var d=Object.getOwnPropertyDescriptor(v.prototype,m);"
        "  [d.value,d.get,d.set].forEach(function(fn){"
        "   if(typeof fn==='function'&&!/\\[native code\\]/.test(Function.prototype.toString.call(fn)))bad.push(k+'.'+m);});});}"
        "});return bad.slice(0,8).join(',');})()", "");
}

/* Page code keeps its exact source: only the host is hidden. */
static void test_page_functions_keep_source(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "function page(a){return a+1}; page.toString()", "function page(a){return a+1}");
    EXPECT(f, "(function(){return 7}).toString()", "function(){return 7}");
    EXPECT(f, "(()=>1).toString()", "()=>1");
    EXPECT(f, "new Function('a','return a').toString().indexOf('return a')>=0", "true");
    EXPECT(f, "class K{m(){return 2}}; K.toString()", "class K{m(){return 2}}");
    /* A page function published on window is NOT renamed or hidden by a later seal. */
    EXPECT(f, "window.mine=function(){return 3}; 0", "0");
    assert_int_equal(jn_seal(f->ctx), 0);
    EXPECT(f, "'['+mine.name+']'+mine.toString()", "[]function(){return 3}");
    /* Nor is an intrinsic that is deliberately published under two keys. */
    EXPECT(f, "[Set.prototype.keys.name,String.prototype.trimLeft.name,Array.prototype.push.name].join()",
           "values,trimStart,push");
}

static void test_names(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "setTimeout.name", "setTimeout");
    EXPECT(f, "document.createElement.name", "createElement");
    EXPECT(f, "Object.getOwnPropertyDescriptor(Navigator.prototype,'userAgent').get.name", "get userAgent");
}

static void test_interface_tags(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "String(window)", "[object Window]");
    EXPECT(f, "String(document)", "[object HTMLDocument]");
    EXPECT(f, "String(navigator)", "[object Navigator]");
    EXPECT(f, "Object.prototype.toString.call(document.body)", "[object HTMLBodyElement]");
    EXPECT(f, "Object.prototype.toString.call(document.createElement('div'))", "[object HTMLDivElement]");
    EXPECT(f, "Object.prototype.toString.call(screen)", "[object Screen]");
    EXPECT(f, "Object.prototype.toString.call(performance)", "[object Performance]");
    EXPECT(f, "Object.prototype.toString.call(history)", "[object History]");
    EXPECT(f, "Object.prototype.toString.call(crypto)", "[object Crypto]");
    /* ECMAScript intrinsics are untouched. */
    EXPECT(f, "[String({}),Object.prototype.toString.call([]),Object.prototype.toString.call(function(){}),"
              "Object.prototype.toString.call(new Date(0)),Object.prototype.toString.call(/a/),"
              "Object.prototype.toString.call(new Error('x'))].join()",
           "[object Object],[object Array],[object Function],[object Date],[object RegExp],[object Error]");
    /* WebIDL shape: not enumerable, so for-in over an element does not list it. */
    EXPECT(f, "Object.getOwnPropertyDescriptor(Navigator.prototype,Symbol.toStringTag).enumerable", "false");
}

static void test_singleton_interfaces(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "[navigator instanceof Navigator, screen instanceof Screen, performance instanceof Performance,"
              " history instanceof History, window instanceof Window, document instanceof HTMLDocument].join()",
           "true,true,true,true,true,true");
}

/* navigator carries nothing itself: every identity field is a Navigator.prototype getter. */
static void test_navigator_shape(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "Object.getOwnPropertyNames(navigator).length", "0");
    EXPECT(f, "['userAgent','webdriver','languages','plugins','platform','hardwareConcurrency']"
              ".every(function(k){return k in Navigator.prototype"
              " && typeof Object.getOwnPropertyDescriptor(Navigator.prototype,k).get==='function'"
              " && Object.getOwnPropertyDescriptor(Navigator.prototype,k).set===undefined;})", "true");
    EXPECT(f, "navigator.userAgent.indexOf('Firefox')>=0 && navigator.webdriver===false", "true");
    /* Assigning does not change the identity (getter without setter). */
    EXPECT(f, "try{navigator.userAgent='x';}catch(e){}; navigator.userAgent.indexOf('Firefox')>=0", "true");
    EXPECT(f, "'use strict';var t=false;try{navigator.webdriver=true;}catch(e){t=true;} t+'|'+navigator.webdriver",
           "true|false");
    EXPECT(f, "navigator.languages===navigator.languages", "true");
}

/* The plugin list is the one the claimed browser reports. */
static void test_firefox_plugins(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "navigator.plugins.length", "5");
    EXPECT(f, "Array.prototype.map.call(navigator.plugins,function(p){return p.name}).join('|')",
           "PDF Viewer|Chrome PDF Viewer|Chromium PDF Viewer|Microsoft Edge PDF Viewer|WebKit built-in PDF");
    EXPECT(f, "navigator.plugins[0].filename+'|'+navigator.plugins[0].description",
           "internal-pdf-viewer|Portable Document Format");
    EXPECT(f, "Array.prototype.map.call(navigator.mimeTypes,function(m){return m.type}).join('|')",
           "application/pdf|text/pdf");
    EXPECT(f, "navigator.pdfViewerEnabled", "true");
    EXPECT(f, "navigator.mimeTypes[0].enabledPlugin===navigator.plugins[0]", "true");
}

static void test_css_supports(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "[CSS.supports('display','grid'),CSS.supports('display','flex'),CSS.supports('color','red'),"
              " CSS.supports('(display: grid)'),CSS.supports('position','sticky'),"
              " CSS.supports('--x','1')].join()", "true,true,true,true,true,true");
    EXPECT(f, "[CSS.supports('frobnicate','1'),CSS.supports('display',''),CSS.supports('(frobnicate: 1)'),"
              " CSS.supports('-webkit-box-reflect','below')].join()", "false,false,false,false");
}

/* document carries only location (spec/js_native.md): members live on Document.prototype and
 * dispatch to the receiver's implementation; a probe may wrap them in a Proxy (hCaptcha). */
static void test_document_shape(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "Object.getOwnPropertyNames(document).filter(function(k){return k.slice(0,2)!=='__'&&k!=='location';}).length",
           "0");
    EXPECT(f, "['getElementById','querySelector','querySelectorAll','getElementsByTagName','getElementsByClassName',"
              "'createElement','addEventListener'].every(function(k){"
              " var d=Object.getOwnPropertyDescriptor(Document.prototype,k);"
              " return d&&typeof d.value==='function'&&d.writable&&d.enumerable&&d.configurable;})", "true");
    EXPECT(f, "typeof Object.getOwnPropertyDescriptor(Document.prototype,'body').get", "function");
    EXPECT(f, "document.getElementById('main').id+'|'+document.querySelector('p').textContent+'|'+document.title"
              "+'|'+document.body.tagName+'|'+document.nodeType", "main|Hi|T|BODY|9");
    EXPECT(f, "document.title='U'; document.title", "U");
    EXPECT(f, "Document.prototype.getElementById.name+'|'+Document.prototype.getElementById.length", "getElementById|1");
    EXPECT(f, "try{ Document.prototype.querySelector.call({},'p'); 'no' }catch(e){ e instanceof TypeError }", "true");
    EXPECT(f, "var o=Document.prototype.querySelector;"
              "Object.defineProperty(Document.prototype,'querySelector',{configurable:true,writable:true,"
              " value:new Proxy(o,{apply:function(t,s,a){ return Reflect.apply(t,s,a); }})});"
              "var r=document.querySelector('a').getAttribute('href');"
              "Object.defineProperty(Document.prototype,'querySelector',{configurable:true,writable:true,value:o}); r", "/x");
    EXPECT(f, "document.foo=1; Object.prototype.hasOwnProperty.call(document,'foo')", "true");
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test_setup_teardown(test_null_and_idempotent, setup, teardown),
        cmocka_unit_test_setup_teardown(test_document_shape, setup, teardown),
        cmocka_unit_test_setup_teardown(test_host_functions_look_native, setup, teardown),
        cmocka_unit_test_setup_teardown(test_members_live_on_their_interface, setup, teardown),
        cmocka_unit_test_setup_teardown(test_no_global_leaks_source, setup, teardown),
        cmocka_unit_test_setup_teardown(test_page_functions_keep_source, setup, teardown),
        cmocka_unit_test_setup_teardown(test_names, setup, teardown),
        cmocka_unit_test_setup_teardown(test_interface_tags, setup, teardown),
        cmocka_unit_test_setup_teardown(test_singleton_interfaces, setup, teardown),
        cmocka_unit_test_setup_teardown(test_navigator_shape, setup, teardown),
        cmocka_unit_test_setup_teardown(test_firefox_plugins, setup, teardown),
        cmocka_unit_test_setup_teardown(test_css_supports, setup, teardown),
        cmocka_unit_test_setup_teardown(test_gecko_errors, setup, teardown),
        cmocka_unit_test_setup_teardown(test_host_keys_hidden, setup, teardown),
        cmocka_unit_test_setup_teardown(test_firefox_small_fields, setup, teardown),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
