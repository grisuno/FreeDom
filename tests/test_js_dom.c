/*
 * TDD suite for js_dom (DOM <-> JS bridge).
 *
 * RED state until src/js_dom.c exists: this links and fails on purpose.
 *
 * Build: make test   (cmocka + lexbor + vendored quickjs)
 * ASan:  make asan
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
#include "js_cookie.h"
#include "js_dom.h"
#include "js_named.h"
#include "js_location.h"
#include "scroll_req.h"
#include "js_webauthn.h"
#include "js_reflect.h"
#include "js_trusted.h"
#include "js_native.h"
#include "js_geom.h"
#include "web_storage.h"
#include "js_sandbox.h"
#include "fb_panes.h"
#include "fb_cmdline.h"
#include "url.h"

static const char HTML[] =
    "<!DOCTYPE html><html><head><title>T</title></head>"
    "<body>"
    "<div id=\"main\" class=\"container box\">"
    "<p class=\"text\">Hello</p>"
    "<p class=\"text muted\">World</p>"
    "<button id=\"go\" class=\"btn\">Go</button>"
    "<form id=\"frm\" action=\"/submit\" method=\"post\">"
    "<input type=\"text\" name=\"q\">"
    "<input type=\"submit\" id=\"sbm\" value=\"Send\">"
    "</form>"
    "</div>"
    "</body></html>";

typedef struct fixture {
    hp_document *doc;
    dom_index   *idx;
    js_context  *ctx;
    jd_opaque    jd_op;
} fixture;

static int setup(void **state) {
    fixture *f = (fixture *)calloc(1, sizeof *f);
    if (f == NULL) return -1;
    if (hp_parse(HTML, sizeof HTML - 1, NULL, &f->doc) != HP_OK) return -1;
    if (dom_build(f->doc, &f->idx) != DOM_OK) return -1;
    if (js_context_new(NULL, &f->ctx) != JS_OK) return -1;
    if (jd_install(f->ctx, f->idx, &f->jd_op) != JD_OK) return -1;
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

/* Evaluates src in the fixture context and returns the result string (owned by
 * the caller-provided js_result, freed by the caller). */
static js_status run(fixture *f, const char *src, js_result *r) {
    return js_eval(f->ctx, src, strlen(src), r);
}

#define EXPECT(f, src, expected)                                   \
    do {                                                           \
        js_result _r;                                              \
        assert_int_equal(run((f), (src), &_r), JS_OK);             \
        assert_non_null(_r.value);                                 \
        assert_string_equal(_r.value, (expected));                 \
        js_result_free(&_r);                                       \
    } while (0)

/* --- install --- */

static void test_install_null_args(void **state) {
    (void)state;
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    assert_int_equal(jd_install(ctx, NULL, NULL), JD_ERR_NULL_ARG);
    assert_int_equal(jd_install(NULL, NULL, NULL), JD_ERR_NULL_ARG);
    js_context_free(ctx);
}

/* --- queries from JS --- */

static void test_get_element_by_id(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "__dom.getElementById('main') !== null", "true");
    EXPECT(f, "__dom.tagName(__dom.getElementById('main'))", "div");
    EXPECT(f, "__dom.tagName(__dom.getElementById('go'))", "button");
    EXPECT(f, "__dom.getElementById('nope')", "null");
}

static void test_node_count(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "__dom.nodeCount() > 0", "true");
}

static void test_by_class_and_tag(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "__dom.getByClass('text').length", "2");
    EXPECT(f, "__dom.getByClass('btn').length", "1");
    EXPECT(f, "__dom.getByTag('p').length", "2");
    EXPECT(f, "__dom.getByTag('marquee').length", "0");
}

static void test_navigation(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "__dom.tagName(__dom.firstChild(__dom.getElementById('main')))", "p");
    EXPECT(f,
        "var b=__dom.getElementById('go'); __dom.tagName(__dom.parent(b))", "div");
    EXPECT(f,
        "var p=__dom.firstChild(__dom.getElementById('main'));"
        "__dom.tagName(__dom.nextSibling(p))", "p");
}

static void test_attributes(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "__dom.getAttribute(__dom.getElementById('main'),'class')",
           "container box");
    EXPECT(f, "__dom.getAttribute(__dom.getElementById('main'),'data-x')", "null");
}

static void test_document_order(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f,
        "__dom.precedes(__dom.getElementById('main'), __dom.getElementById('go'))",
        "true");
}

/* --- robustness: bogus handles never crash, just yield null --- */

static void test_invalid_handles(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "__dom.tagName(99999)", "null");
    EXPECT(f, "__dom.tagName(-1)", "null");
    EXPECT(f, "__dom.firstChild(99999)", "null");
    EXPECT(f, "__dom.getAttribute(99999,'id')", "null");
}

/* --- the API cannot be hijacked --- */

static void test_methods_are_frozen(void **state) {
    fixture *f = (fixture *)*state;
    /* Reassigning a method must not take effect (non-writable). */
    EXPECT(f, "try{__dom.getElementById=1}catch(e){}; typeof __dom.getElementById",
           "function");
    /* The sealed object rejects new properties. */
    EXPECT(f, "try{__dom.injected=1}catch(e){}; typeof __dom.injected", "undefined");
}

/* --- still no I/O even with dom installed --- */

static void test_no_io_with_dom(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "typeof require + typeof fetch + typeof std",
           "undefinedundefinedundefined");
}

/* --- live DOM (Hito 20b): the `document` shim mutates the tree safely --- */

static void test_document_shim_present(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "typeof document + typeof document.getElementById", "objectfunction");
    EXPECT(f, "document.title", "T");
    EXPECT(f, "document.getElementById('go').textContent", "Go");
}

static void test_query_selector_from_js(void **state) {
    fixture *f = (fixture *)*state;
    /* Real querySelector over the live DOM via the css_select engine. */
    EXPECT(f, "document.querySelector('p.text').textContent", "Hello");
    EXPECT(f, "document.querySelectorAll('p').length", "2");
    EXPECT(f, "document.querySelector('div#main > button').tagName", "BUTTON");
    EXPECT(f, "document.querySelectorAll('p, button').length", "3");
    /* A no-match returns null / empty list, never a throw. */
    EXPECT(f, "document.querySelector('table') === null", "true");
    /* Unsupported constructs fail closed (drop the selector, no throw). */
    EXPECT(f, "document.querySelector('p::before') === null", "true");
    EXPECT(f, "try{ document.querySelectorAll('@#$'); 'no' }catch(e){ e.name }", "SyntaxError");   /* as Firefox */
}

static void test_element_matches_closest_query_from_js(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "document.getElementById('go').matches('button.btn')", "true");
    EXPECT(f, "document.getElementById('go').matches('p')", "false");
    EXPECT(f, "document.getElementById('go').closest('div.container').id", "main");
    /* Element-scoped querySelector is descendants-only. */
    EXPECT(f, "document.getElementById('main').querySelectorAll('p').length", "2");
    EXPECT(f, "document.getElementById('main').querySelector('div') === null", "true");
}

static void test_node_identity_is_cached(void **state) {
    fixture *f = (fixture *)*state;
    /* Same handle -> same wrapper object, so === works (frameworks rely on it). */
    EXPECT(f, "document.getElementById('go') === document.getElementById('go')", "true");
    EXPECT(f, "document.querySelector('#go') === document.getElementById('go')", "true");
}

static void test_element_traversal(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "document.getElementById('go').parentNode.id", "main");
    EXPECT(f, "document.getElementById('main').children.length", "4");
    EXPECT(f, "document.getElementById('main').firstElementChild.tagName", "P");
    EXPECT(f, "document.getElementById('main').childElementCount", "4");
    EXPECT(f, "document.getElementById('main').contains(document.getElementById('go'))", "true");
}

static void test_classlist_backs_class_attr(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "document.getElementById('go').classList.contains('btn')", "true");
    EXPECT(f, "var e=document.getElementById('go'); e.classList.add('big');"
              "e.classList.contains('big') && e.getAttribute('class')", "btn big");
    EXPECT(f, "var e=document.getElementById('go'); e.classList.remove('btn');"
              "e.classList.contains('btn')", "false");
    EXPECT(f, "var e=document.getElementById('go'); e.classList.toggle('on'); e.classList.contains('on')", "true");
}

/* The other reflected DOMTokenLists (HTML 2.6.2.1): iframe.sandbox and relList, with supports()
 * answering from the attribute's supported tokens. accounts.google.com probes
 * iframe.sandbox.supports() and aborted its sign-in flow on "cannot read property 'supports'". */
static void test_sandbox_and_rellist_token_lists(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var i=document.createElement('iframe'); i.sandbox.add('allow-scripts');"
              "[i.getAttribute('sandbox'), i.sandbox.supports('allow-popups'), i.sandbox.supports('bogus'),"
              " i.sandbox.contains('allow-scripts'), i.sandbox.length].join()",
           "allow-scripts,true,false,true,1");
    EXPECT(f, "var l=document.createElement('link'); l.relList.value='preload stylesheet';"
              "[l.rel, l.relList.supports('modulepreload'), l.relList.supports('noopener'), l.relList.length].join()",
           "preload stylesheet,true,false,2");
    EXPECT(f, "var a=document.createElement('a'); [a.relList.supports('noopener'), a.relList.supports('preload')].join()",
           "true,false");
    EXPECT(f, "typeof document.createElement('div').sandbox", "undefined");
    EXPECT(f, "try{ document.createElement('div').classList.supports('x'); 'no-throw' }catch(e){ e.name }",
           "TypeError");
}

/* The document node contains its tree (DOM 4.4): Google's jsmodel cancels every component whose
 * element "is not in document" by asking document.contains(el). */
static void test_document_contains_and_position(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var e=document.getElementById('go');"
              "[document.contains(e), document.contains(document), document.contains(null),"
              " document.contains(document.createElement('p')),"
              " document.compareDocumentPosition(e), e.compareDocumentPosition(document),"
              " document.compareDocumentPosition(document), document.documentElement.contains(document)].join()",
           "true,true,false,false,20,10,0,false");
}

static void test_classlist_is_iterable_like_domtokenlist(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var o=[]; for (var c of document.getElementById('go').classList) o.push(c); o.join()", "btn");
    EXPECT(f, "var d=document.implementation.createHTMLDocument(''), fr=document.createDocumentFragment();"
              "[d.getRootNode()===d, fr.getRootNode()===fr].join()", "true,true");
    EXPECT(f, "var e=document.getElementById('go'); e.classList.add('big');"
              "var o=[]; e.classList.forEach(function(c,i){ o.push(i+c); }); o.join()", "0btn,1big");
    EXPECT(f, "var e=document.getElementById('go'); e.classList.value='a b';"
              "[e.classList.value, e.className, [...e.classList].join('+'), e.classList.length].join('|')",
              "a b|a b|a+b|2");
    EXPECT(f, "var e=document.getElementById('go');"
              "[e.classList.contains('zz'), Array.from(e.classList.entries()).length, e.classList[0]].join()",
              "false,2,a");
}

static void test_canvas_element_inherits_html_element(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var c=document.createElement('canvas'); c.style.display='none';"
              "[c instanceof HTMLElement, c instanceof HTMLCanvasElement, c.style.display,"
              " typeof c.addEventListener, typeof c.getContext, c.width].join()",
              "true,true,none,function,function,300");
}

static void test_document_fragment_reparents(void **state) {
    fixture *f = (fixture *)*state;
    /* Fragment collects children; appending it re-parents them into #main. */
    EXPECT(f, "var frag=document.createDocumentFragment();"
              "frag.appendChild(document.createElement('span'));"
              "frag.appendChild(document.createElement('span'));"
              "var m=document.getElementById('main');"
              "m.appendChild(frag);"
              "m.getElementsByTagName('span').length", "2");
}

/* jQuery 1.x support-detection clones a fragment twice and reads .lastChild
 * (b.checkClone). A minimal fragment without cloneNode/lastChild threw "not a
 * function", which aborted the whole jQuery bundle -> "$ is not defined" on every
 * page that ships jQuery (Slashdot). The fragment must be complete enough that the
 * detection completes without throwing (the detected value need not be accurate). */
static void test_fragment_clone_chain_does_not_throw(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "typeof document.createDocumentFragment().cloneNode", "function");
    EXPECT(f, "typeof document.createDocumentFragment().lastChild", "object"); /* null */
    /* The exact jQuery pattern must not throw. */
    EXPECT(f, "var n=document.createElement('div'); n.appendChild(document.createElement('input'));"
              "var i=document.createDocumentFragment(); i.appendChild(n.lastChild);"
              "var ok='ok'; try{ i.cloneNode(true).cloneNode(true).lastChild; }"
              "catch(e){ ok='threw'; } ok", "ok");
    /* Deep clone reproduces children (each is itself cloneable). */
    EXPECT(f, "var i=document.createDocumentFragment();"
              "i.appendChild(document.createElement('span'));"
              "i.cloneNode(true).lastChild.tagName", "SPAN");
    EXPECT(f, "var n=document.createElement('ul');"
              "n.appendChild(document.createElement('li')); n.lastChild.tagName", "LI");
}

static void test_modern_globals_do_not_throw(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "typeof Element + typeof Node + typeof HTMLElement", "functionfunctionfunction");
    EXPECT(f, "Node.ELEMENT_NODE", "1");
    EXPECT(f, "matchMedia('(prefers-color-scheme: dark)').matches", "false");
    EXPECT(f, "typeof (new MutationObserver(function(){})).observe", "function");
    EXPECT(f, "var seen=false; requestAnimationFrame(function(){seen=true;});"
              "__fireDeferred(); seen", "true");
    EXPECT(f, "getComputedStyle(document.body).getPropertyValue('color')", "rgb(0, 0, 0)");
    EXPECT(f, "new Event('x').type", "x");
    EXPECT(f, "document.createElementNS('http://www.w3.org/2000/svg','svg').tagName", "svg");
    /* SOP by construction: window.open / postMessage stay undefined (no popups). */
    EXPECT(f, "typeof window.open + typeof postMessage", "undefinedundefined");
    /* Normalized viewport (anti-fp): fixed, not the real window size. */
    EXPECT(f, "window.innerWidth", "1920");
}

/* IntersectionObserver fires synthetically (2026-07-19): observe(el) queues ONE
 * delivery with isIntersecting:true / ratio 1 in the deferred phase (setTimeout
 * 0). Every value is a synthetic constant -- zero real geometry or timing leaks
 * -- but scroll-reveal libraries (AOS et al) that keep content at opacity:0
 * until the observer fires now reveal it. disconnect() before the deferred
 * phase suppresses delivery; the other observers stay never-fire. */
static void test_intersection_observer_fires_synthetically(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var hit=0, en=null;"
              "var io=new IntersectionObserver(function(es){hit=es.length; en=es[0];});"
              "io.observe(document.body); __fireDeferred();"
              "'' + hit + ',' + en.isIntersecting + ',' + en.intersectionRatio + ','"
              " + (en.target===document.body)", "1,true,1,true");
    EXPECT(f, "var hit2=0; var io2=new IntersectionObserver(function(){hit2++;});"
              "io2.observe(document.body); io2.disconnect(); __fireDeferred(); hit2", "0");
}

/* 7j slice1 RED: style write-through + getComputedStyle inline + RO/MO synthetic. */
static void test_style_write_through(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var el=document.createElement('div'); el.style.color='red';"
              "el.getAttribute('style')", "color: red;");
    EXPECT(f, "var el=document.createElement('div');"
              "el.setAttribute('style','color: blue'); el.style.color", "blue");
    EXPECT(f, "var el=document.createElement('div'); el.style.backgroundColor='green';"
              "el.style.getPropertyValue('background-color')", "green");
    EXPECT(f, "var el=document.createElement('div');"
              "el.setAttribute('style','display: none'); el.style.display", "none");
    /* CSSOM: assigning the empty string removes the declaration (GSAP's clearProps). */
    EXPECT(f, "var el=document.createElement('div'); el.setAttribute('style','opacity:0; color: red');"
              "el.style.opacity=''; el.getAttribute('style')", "color: red;");
    EXPECT(f, "var el=document.createElement('div'); el.setAttribute('style','opacity:0');"
              "el.style.setProperty('opacity',''); el.getAttribute('style')", "");
}

/* spec/js_dom.md 7j: `prop in el.style` is the parser's verdict; Node.normalize(). */
static void test_style_has_property(void **state) {
    fixture *f = (fixture *)*state;
    assert_int_equal(jn_seal(f->ctx), 0);   /* the real CSS.supports is the seal's */
    EXPECT(f, "var el=document.createElement('div'); String('opacity' in el.style)", "true");
    EXPECT(f, "var el=document.createElement('div'); String('backgroundColor' in el.style)", "true");
    EXPECT(f, "var el=document.createElement('div'); String('background-color' in el.style)", "true");
    EXPECT(f, "var el=document.createElement('div'); String('webkitTransform' in el.style)", "true");
    EXPECT(f, "var el=document.createElement('div'); String('noSuchThing' in el.style)", "false");
    EXPECT(f, "var el=document.createElement('div'); String('cssText' in el.style)", "true");
    EXPECT(f, "var el=document.createElement('div'); String('setProperty' in el.style)", "true");
}

static void test_node_normalize(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var p=document.createElement('p'); p.appendChild(document.createTextNode('a'));"
              "p.appendChild(document.createTextNode('')); p.appendChild(document.createTextNode('b'));"
              "var b=document.createElement('b'); b.appendChild(document.createTextNode('c'));"
              "b.appendChild(document.createTextNode('d')); p.appendChild(b);"
              "p.normalize(); p.childNodes.length+'|'+p.firstChild.nodeValue+'|'+b.childNodes.length+'|'+b.textContent",
              "2|ab|1|cd");
    EXPECT(f, "var e=document.createElement('p'); e.appendChild(document.createTextNode(''));"
              "e.normalize(); String(e.childNodes.length)", "0");
    EXPECT(f, "typeof document.createDocumentFragment().normalize", "function");
}

static void test_get_computed_style_inline(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var el=document.createElement('div');"
              "el.setAttribute('style','color: red; display: none');"
              "getComputedStyle(el).color", "red");
    EXPECT(f, "var el=document.createElement('div');"
              "el.setAttribute('style','color: red');"
              "getComputedStyle(el).getPropertyValue('color')", "red");
    EXPECT(f, "var el=document.createElement('div');"
              "getComputedStyle(el).getPropertyValue('color')", "rgb(0, 0, 0)");   /* Firefox's initial */
}

static void test_resize_observer_fires_synthetically(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var hit=0, en=null;"
              "var ro=new ResizeObserver(function(es){hit=es.length; en=es[0];});"
              "ro.observe(document.body); __fireDeferred();"
              "'' + hit + ',' + (en.target===document.body)", "1,true");
    EXPECT(f, "var hit2=0; var ro2=new ResizeObserver(function(){hit2++;});"
              "ro2.observe(document.body); ro2.disconnect(); __fireDeferred(); hit2", "0");
}

/* MutationObserver is REAL (spec/js_mutation.md): records come only from actual DOM
 * mutations, in order, and are delivered once per microtask checkpoint (js_pump_jobs). */
static void test_mutation_observer_reports_child_list(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "globalThis.recs=[]; var mo=new MutationObserver(function(r){ recs=recs.concat(r); });"
              "mo.observe(document.body,{childList:true});"
              "globalThis.d=document.createElement('div'); document.body.appendChild(d);"
              "document.body.removeChild(d); recs.length", "0");
    js_pump_jobs(f->ctx, 64);
    EXPECT(f, "recs.length+','+recs[0].type+','+recs[0].addedNodes.length+','+(recs[0].addedNodes[0]===d)"
              "+','+recs[1].removedNodes.length+','+(recs[1].target===document.body)",
           "2,childList,1,true,1,true");
    EXPECT(f, "globalThis.quiet=0; var mq=new MutationObserver(function(){quiet++;});"
              "mq.observe(document.body,{childList:true}); 0", "0");
    js_pump_jobs(f->ctx, 64);
    EXPECT(f, "quiet", "0");
    EXPECT(f, "globalThis.gone=0; var mg=new MutationObserver(function(){gone++;});"
              "mg.observe(document.body,{childList:true}); mg.disconnect();"
              "document.body.appendChild(document.createElement('i')); 0", "0");
    js_pump_jobs(f->ctx, 64);
    EXPECT(f, "gone", "0");
}

/* A page may observe the DOCUMENT (the usual lazy-loading / hydration idiom): the
 * observation is rooted at the document element. The window is not a Node and still throws. */
static void test_mutation_observer_accepts_document_target(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "globalThis.recs=[]; var mo=new MutationObserver(function(r){ recs=recs.concat(r); });"
              "mo.observe(document,{childList:true,subtree:true});"
              "document.body.appendChild(document.createElement('div')); 0", "0");
    js_pump_jobs(f->ctx, 64);
    EXPECT(f, "''+recs.length+','+recs[0].type", "1,childList");
    EXPECT(f, "var thrown=false; try{ (new MutationObserver(function(){})).observe(window,{childList:true}); }"
              "catch(e){ thrown=(e instanceof TypeError); } thrown", "true");
}

/* The engine never invents library objects: a page without jQuery has no `jQuery`/`$`, so
 * feature detection (`window.jQuery && jQuery.fn`) takes the no-jQuery path, and the SVG
 * interface family exists for `x instanceof SVGElement`. */
static void test_no_invented_jquery_and_svg_interfaces_exist(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "typeof window.jQuery+','+typeof window.$", "undefined,undefined");
    EXPECT(f, "typeof SVGElement+','+typeof SVGSVGElement+','+(SVGSVGElement.prototype instanceof SVGElement)",
           "function,function,true");
}

/* Uncaught errors are page-visible like in a browser (HTML 8.1.5.5): a throwing timer or
 * listener fires `error` on the window with an ErrorEvent, window.onerror sees it first, and an
 * error thrown by the error handler itself never recurses. */
static void test_uncaught_timer_error_fires_window_error_event(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "globalThis.got=[]; window.addEventListener('error',function(e){"
              "got.push((e instanceof ErrorEvent)+':'+e.message+':'+(e.error instanceof TypeError)); });"
              "window.onerror=function(m){ got.push('onerror:'+m); return true; };"
              "setTimeout(function(){ null.x; },0); __fireDeferred(); got.length", "2");
    EXPECT(f, "got[0].indexOf('onerror:')===0 && got[1].indexOf('true:')===0 && got[1].indexOf(':true')>0",
           "true");
    EXPECT(f, "globalThis.n=0; window.addEventListener('error',function(){ n++; throw new Error('again'); });"
              "setTimeout(function(){ null.y; },0); __fireDeferred(); n", "1");
}

/* A promise rejected with no handler by the end of the job checkpoint fires
 * `unhandledrejection` (PromiseRejectionEvent: promise, reason); one handled in time does not. */
/* An upgraded custom element matches :defined; one never defined does not (spec/css_select.md). */
static void test_custom_element_defined_pseudo(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "globalThis.qa=document.createElement('qd-a'); globalThis.qb=document.createElement('qd-b');"
              "document.body.appendChild(qa); document.body.appendChild(qb);"
              "var r0=[qa.matches(':defined'),document.body.matches(':defined')].join();"
              "customElements.define('qd-a',class extends HTMLElement{});"
              "[r0,qa.matches(':defined'),qb.matches(':not(:defined)')].join()", "false,true,true,true");
}

/* A <template> parsed from markup (server HTML, innerHTML) exposes its parsed children through
 * .content and .innerHTML; adopting the content moves them (reddit streams its feed this way:
 * document.adoptNode(tpl.content) then placeholder.replaceWith(fragment)). */
static void test_parsed_template_content_reaches_js(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "globalThis.pd=document.createElement('div');"
              "pd.innerHTML='<template id=\"pt\"><i>a</i>b</template><em id=\"ph\">load</em>';"
              "var tp=pd.firstChild; [tp.content.childNodes.length, tp.content.firstChild.nodeName,"
              "tp.innerHTML].join()", "2,I,<i>a</i>b");
    EXPECT(f, "var r=document.adoptNode(pd.firstChild.content); var fr=document.createDocumentFragment();"
              "fr.append(r); pd.lastChild.replaceWith(fr); pd.innerHTML",
              "<template id=\"pt\"></template><i>a</i>b");
}

/* <template>.content is a DocumentFragment backed by REAL nodes: innerHTML parses into it,
 * siblings and cloneNode(true) keep their links (Svelte/Lit/Vue walk firstChild/nextSibling
 * over template.content.cloneNode(true)), and appending the fragment moves its children. */
static void test_template_content_is_a_real_fragment(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "globalThis.t=document.createElement('template');"
              "t.innerHTML='<div class=\"a\"><span>s</span></div> <!>x';"
              "var c=t.content; [c.nodeType,c.firstChild.className,c.firstChild.nextSibling.nodeType,"
              "c.childNodes.length].join()", "11,a,3,4");
    EXPECT(f, "globalThis.k=t.content.cloneNode(true);"
              "[k.nodeType,k.firstChild.firstChild.nodeName,k.firstChild.nextSibling.nodeType,"
              "t.content.childNodes.length].join()", "11,SPAN,3,4");
    EXPECT(f, "document.body.appendChild(k); [k.childNodes.length,"
              "document.body.innerHTML.indexOf('<span>s</span>')>=0].join()", "0,true");
    EXPECT(f, "var u=document.createElement('template'); u.innerHTML='<p>q</p>'; u.innerHTML", "<p>q</p>");
}

/* PerformanceObserver.supportedEntryTypes is a static array: web-vitals code (GitHub, reddit) calls
 * .includes on it at boot. Freedom emits no performance entries, so it is honestly empty. */
static void test_performance_observer_supported_entry_types(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "[Array.isArray(PerformanceObserver.supportedEntryTypes),"
              "PerformanceObserver.supportedEntryTypes.includes('soft-navigation')].join()", "true,false");
}

/* Document is a ParentNode: its only element child is the root element (GitHub reads
 * document.firstElementChild.classList at boot). */
static void test_document_parentnode_surface(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "[document.firstElementChild===document.documentElement,"
              "document.lastElementChild===document.documentElement,"
              "document.childElementCount,document.children.length,"
              "document.firstElementChild.classList.contains('x')].join()", "true,true,1,1,false");
}

/* element.attributes is iterable (spread / for-of / Array.from), each entry a name/value Attr. */
static void test_attributes_are_iterable(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var e=document.createElement('div'); e.setAttribute('a','1'); e.setAttribute('b','2');"
              "[[...e.attributes].map(function(x){return x.name+'='+x.value;}).join('&'),"
              "Array.from(e.attributes).length].join()", "a=1&b=2,2");
    /* each entry is THE Attr of the element, so removing what the list gave removes it (React's hydration) */
    EXPECT(f, "var q=document.createElement('p');q.setAttribute('a','1');q.setAttribute('b','2');"
              "var l=q.attributes;[l[0]===q.getAttributeNode('a'),l[0] instanceof Attr,l instanceof NamedNodeMap,"
              "(function(){while(q.attributes.length)q.removeAttributeNode(q.attributes[0]);"
              "return q.attributes.length;})()].join()", "true,true,true,0");
}

/* An element's nodeValue is null (DOM 4.4); only character data carries a string. */
static void test_element_nodevalue_is_null(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "String(document.body.nodeValue)", "null");
    EXPECT(f, "document.createElement('span').nodeName+document.body.nodeName", "SPANBODY");
    EXPECT(f, "document.createTextNode('z').nodeValue", "z");
}

/* localName/namespaceURI/prefix of an element (DOM 4.9): libraries key custom-element and
 * framework lookups on localName; undefined made customElements.whenDefined reject. */
/* element.dataset is a DOMStringMap (HTML 3.2.6.6): Facebook's bootloader feature-tests
 * `el.dataset instanceof window.DOMStringMap`; the missing global made it throw. */
static void test_dataset_is_a_domstringmap(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "typeof DOMStringMap", "function");
    EXPECT(f, "var b=document.getElementById('go'); b.setAttribute('data-foo-bar','1');"
              "[b.dataset instanceof DOMStringMap, b.dataset.fooBar, ({}) instanceof DOMStringMap].join()", "true,1,false");
    EXPECT(f, "try{ new DOMStringMap(); 'no' }catch(e){ e.name }", "TypeError");
}

static void test_element_local_name_namespace(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "document.createElement('span').localName+'|'+document.body.localName", "span|body");
    EXPECT(f, "document.createElement('x-y').localName", "x-y");
    EXPECT(f, "document.createElement('p').namespaceURI", "http://www.w3.org/1999/xhtml");
    EXPECT(f, "String(document.createElement('p').prefix)", "null");
}

static void test_unhandled_rejection_event(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "globalThis.rj=[]; window.addEventListener('unhandledrejection',function(e){"
              "rj.push(String(e.reason)+':'+(e.promise instanceof Promise)+':'+(e instanceof PromiseRejectionEvent)); });"
              "Promise.reject('boom'); var ok=Promise.reject('fine'); ok.catch(function(){}); 0", "0");
    js_pump_jobs(f->ctx, 64);
    EXPECT(f, "rj.join('|')", "boom:true:true");
}

/* A <script> inserted by script runs when it becomes connected (HTML 4.12.1): an inline one
 * synchronously, one with `src` asynchronously with load/error events -- the base of every lazy
 * JS loader. It runs once, only as a JS type, never from innerHTML, and a throw is reported (error
 * event) instead of propagating into the inserting script. */
static void test_dynamic_inline_script_runs_once_on_insert(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "globalThis.n=0; var s=document.createElement('script'); s.text='n++';"
              "document.body.appendChild(s); document.head.appendChild(s); ''+n", "1");
    EXPECT(f, "globalThis.m=0; var t=document.createElement('script');"
              "t.appendChild(document.createTextNode('m=5')); document.body.appendChild(t); ''+m", "5");
    EXPECT(f, "globalThis.u=0; var x=document.createElement('script'); x.text='u=1'; ''+u", "0");
    EXPECT(f, "globalThis.p=0; var y=document.createElement('script'); y.type='text/plain'; y.text='p=1';"
              "document.body.appendChild(y); ''+p", "0");
    EXPECT(f, "globalThis.h=0; document.body.innerHTML='<script>h=1<\\/script>'; ''+h", "0");
    EXPECT(f, "globalThis.got=0; window.addEventListener('error',function(){got++;});"
              "var z=document.createElement('script'); z.text='throw new Error(\"x\")';"
              "document.body.appendChild(z); ''+got", "1");
}

static void test_dynamic_script_src_loads_async_and_reports_load_or_error(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "globalThis.r2=0; globalThis.loaded=0; var d=document.createElement('script');"
              "d.src='data:text/javascript,globalThis.r2=2'; d.onload=function(){ loaded=1; };"
              "document.head.appendChild(d); ''+r2+loaded", "00");
    EXPECT(f, "__fireDeferred(); ''+r2+loaded", "21");
    EXPECT(f, "globalThis.er=0; var e=document.createElement('script'); e.src='https://x.test/a.js';"
              "e.onerror=function(){ er=1; }; document.head.appendChild(e); __fireDeferred(); ''+er", "1");
}


/* HTMLSelectElement / HTMLOptionElement (HTML 4.10.7, 4.10.10): jQuery's val() reads options,
 * selectedIndex and type (jkanime's server picker threw "cannot read property 'length'"). */
/* HTMLScriptElement/HTMLAnchorElement/HTMLTitleElement .text (HTML 4.12.1, 4.6.3, 4.2.2): WebGL
 * libraries read their GLSL from a non-JS <script> by .text (get.webgl.org's tdl). */
static void test_element_text_property(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var sc=document.createElement('script'); sc.type='x-shader/x-vertex'; sc.textContent='void main(){}';"
              "var a=document.createElement('a'); a.innerHTML='go <b>on</b>';"
              "var ti=document.createElement('title'); ti.textContent='  T  x ';"
              "[sc.text, a.text, ti.text].join('|')", "void main(){}|go on|T x");
    EXPECT(f, "sc.text='k=1'; a.text='z'; [sc.textContent, a.innerHTML].join('|')", "k=1|z");
}

static void test_select_options_selected_index_and_value(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var s=document.createElement('select');"
              "s.innerHTML='<option value=\"a\">A</option><option>B b</option><option value=\"c\" selected>C</option>';"
              "document.body.appendChild(s);"
              "[s.type,s.options.length,s.length,s.selectedIndex,s.value,s.options[1].value,s.options[1].text,s.options[2].index].join()",
           "select-one,3,3,2,c,B b,B b,2");
    EXPECT(f, "s.selectedIndex=0; [s.value,s.options[0].selected,s.options[2].selected,s.selectedOptions.length].join()",
           "a,true,false,1");
    EXPECT(f, "s.value='B b'; s.selectedIndex", "1");
    EXPECT(f, "s.value='zz'; [s.selectedIndex,s.value].join()", "-1,");
    EXPECT(f, "var t=document.createElement('select'); t.innerHTML='<option>x</option><option>y</option>';"
              "[t.selectedIndex,t.value,t.options.item(1).text].join()", "0,x,y");
    EXPECT(f, "var m=document.createElement('select'); m.multiple=true;"
              "m.innerHTML='<option selected>p</option><option selected>q</option>';"
              "[m.type,m.selectedIndex,m.selectedOptions.length].join()", "select-multiple,0,2");
    EXPECT(f, "var e=document.createElement('select'); [e.selectedIndex,e.value,e.options.length].join()", "-1,,0");
    EXPECT(f, "typeof $ === 'undefined' ? (function(){ var o=s.options; return o.namedItem===undefined?'none':'ok'; })() : ''", "ok");
}


/* jd_process_iframes (video scan): the same src in several <iframe>s is fetched ONCE and yields
 * one <video> (jkanime opened its player iframe 3 times: 3 serial fetches per URL). */
static int g_ifr_fetches;
static int ifr_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,
                     const char *rh, int *st, char **ob, size_t *ol, char **oct, char **oh) {
    (void)ctx; (void)method; (void)body; (void)bl; (void)rh;
    if (oh != NULL) *oh = NULL;
    g_ifr_fetches++;
    char buf[256];
    int n = snprintf(buf, sizeof buf, "<script>var f='https://v.test/%s/master.m3u8';</script>",
                     strstr(url, "b") != NULL ? "b" : "a");
    *ob = (char *)malloc((size_t)n + 1);
    *oct = (char *)malloc(10);
    if (*ob == NULL || *oct == NULL) { free(*ob); free(*oct); return -1; }
    memcpy(*ob, buf, (size_t)n + 1); memcpy(*oct, "text/html", 10);
    *ol = (size_t)n; *st = 200;
    return 0;
}

static void test_process_iframes_fetches_each_src_once(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "for(var i=0;i<3;i++){ var a=document.createElement('iframe'); a.src='https://p.test/a';"
              "  document.body.appendChild(a); }"
              "var b=document.createElement('iframe'); b.src='https://p.test/b'; document.body.appendChild(b);"
              "document.getElementsByTagName('iframe').length", "4");
    g_ifr_fetches = 0;
    jd_process_iframes(f->ctx, f->idx, ifr_fetch, NULL);
    assert_int_equal(g_ifr_fetches, 2);
    EXPECT(f, "document.getElementsByTagName('video').length", "2");
    jd_process_iframes(f->ctx, f->idx, ifr_fetch, NULL);   /* already processed: nothing again */
    assert_int_equal(g_ifr_fetches, 2);
}

/* The wrapper's members must survive every way a page reaches them: a custom element (its
 * prototype is replaced by the class prototype), Element.prototype.m.call(el) (what shadow-DOM
 * polyfills do), per-element on* handler slots, and per-element state (style, classList). These
 * hold whatever way the members are stored (they were own closures per node; they are shared
 * prototype members now, because wrapping thousands of nodes dominated GitHub's load time). */
static void test_element_members_survive_prototype_swaps_and_detached_calls(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "class XA extends HTMLElement{ connectedCallback(){ this.setAttribute('data-up','1'); } }"
              "customElements.define('x-a',XA); var x=document.createElement('x-a'); document.body.appendChild(x);"
              "x.setAttribute('id','xa'); x.classList.add('c1'); x.style.color='red';"
              "[x.getAttribute('data-up'), x.id, x.className, x.getAttribute('style'), x instanceof HTMLElement,"
              " typeof x.querySelector, typeof x.onclick].join('|')",
           "1|xa|c1|color: red;|true|function|object");
    EXPECT(f, "var d1=document.createElement('div'); d1.setAttribute('title','T');"
              "[Element.prototype.getAttribute.call(d1,'title'),"
              " HTMLElement.prototype.click===undefined, typeof Node.prototype.appendChild,"
              " Object.getOwnPropertyDescriptor(Node.prototype,'textContent')!==undefined].join('|')",
           "T|false|function|true");
    EXPECT(f, "var a=document.createElement('div'), b=document.createElement('div'); var n=0;"
              "a.onclick=function(){ n++; }; b.onclick=function(){ n+=10; };"
              "a.dispatchEvent(new Event('click')); [n, typeof a.onclick, typeof b.onclick, a.onclick===b.onclick].join('|')",
           "1|function|function|false");
    EXPECT(f, "var s1=document.createElement('div'), s2=document.createElement('div');"
              "s1.style.color='red'; s2.style.color='blue';"
              "[s1.style.color, s2.style.color, s1.style===s1.style, s1.style===s2.style].join('|')",
           "red|blue|true|false");
}

/* A DocumentFragment and a ShadowRoot are EventTargets and observable (GitHub's invoker
 * behaviours call addEventListener on every shadow root and observe it). */
static void test_shadow_root_is_event_target_and_observable(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var h=document.createElement('div'); document.body.appendChild(h);"
              "var sr=h.attachShadow({mode:'open'}); var hit=0;"
              "sr.addEventListener('ping',function(){hit++;}); sr.dispatchEvent(new Event('ping'));"
              "var l=function(){hit+=10;}; sr.addEventListener('pong',l); sr.removeEventListener('pong',l);"
              "sr.dispatchEvent(new Event('pong'));"
              "(new MutationObserver(function(){})).observe(sr,{childList:true,subtree:true});"
              "hit+','+typeof document.createDocumentFragment().addEventListener", "1,function");
}

static void test_mutation_observer_reports_attributes(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var el=document.createElement('div'); el.setAttribute('data-a','1'); document.body.appendChild(el);"
              "globalThis.recs=[]; var mo=new MutationObserver(function(r){ recs=recs.concat(r); });"
              "mo.observe(el,{attributes:true,attributeOldValue:true,attributeFilter:['data-a']});"
              "el.setAttribute('data-a','2'); el.setAttribute('data-b','x'); el.removeAttribute('data-a'); 0", "0");
    js_pump_jobs(f->ctx, 64);
    EXPECT(f, "recs.length+','+recs[0].attributeName+','+recs[0].oldValue+','+recs[1].oldValue",
           "2,data-a,1,2");
    EXPECT(f, "var noold=document.createElement('p'); document.body.appendChild(noold);"
              "globalThis.r2=[]; var m2=new MutationObserver(function(r){ r2=r; });"
              "m2.observe(noold,{attributes:true}); noold.className='k'; 0", "0");
    js_pump_jobs(f->ctx, 64);
    EXPECT(f, "r2.length+','+r2[0].oldValue+','+r2[0].attributeName", "1,null,class");
}

static void test_mutation_observer_subtree_character_data_and_take_records(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var host=document.createElement('div'); globalThis.kid=document.createElement('span');"
              "host.appendChild(kid); document.body.appendChild(host);"
              "var t=document.createTextNode('a'); kid.appendChild(t);"
              "globalThis.seen=[]; var mo=new MutationObserver(function(r){ seen=seen.concat(r); });"
              "mo.observe(host,{subtree:true,childList:true,characterData:true,characterDataOldValue:true});"
              "t.data='b'; kid.appendChild(document.createElement('b')); 0", "0");
    js_pump_jobs(f->ctx, 64);
    EXPECT(f, "seen.length+','+seen[0].type+','+seen[0].oldValue+','+seen[1].type+','+(seen[1].target===kid)",
           "2,characterData,a,childList,true");
    EXPECT(f, "var host2=document.createElement('div'); document.body.appendChild(host2);"
              "globalThis.cnt=0; var m3=new MutationObserver(function(){cnt++;});"
              "m3.observe(host2,{childList:true}); host2.appendChild(document.createElement('u'));"
              "var taken=m3.takeRecords(); taken.length", "1");
    js_pump_jobs(f->ctx, 64);
    EXPECT(f, "cnt", "0");
    EXPECT(f, "var sub=document.createElement('div'); document.body.appendChild(sub);"
              "globalThis.c4=0; var m4=new MutationObserver(function(){c4++;});"
              "m4.observe(sub,{childList:true}); globalThis.deep=document.createElement('em');"
              "sub.appendChild(deep); 0", "0");
    js_pump_jobs(f->ctx, 64);
    EXPECT(f, "c4=0; deep.appendChild(document.createElement('s')); 0", "0");
    js_pump_jobs(f->ctx, 64);
    EXPECT(f, "c4", "0");
}

/* The natives MutationObserver wraps are sealed again once the shims ran: page script
 * cannot replace or redefine a `dom` mutator (it could otherwise silence observers or
 * hijack the bridge). */
static void test_dom_mutators_are_sealed_after_install(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "['setText','appendChild','insertBefore','moveChildren','removeChild','setAttribute',"
              "'removeAttribute','setInnerHtml'].map(function(n){ var d=Object.getOwnPropertyDescriptor(__dom,n);"
              "return d.writable||d.configurable?'OPEN:'+n:'ok'; }).join(',')",
           "ok,ok,ok,ok,ok,ok,ok,ok");
    EXPECT(f, "var before=__dom.setText; try{ __dom.setText=function(){}; }catch(e){} __dom.setText===before", "true");
}

/* 7k slice2 RED: attachShadow mirrors into light DOM so pv_build paints it. */
static void test_shadow_mirror_append(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var h=document.createElement('div'); document.body.appendChild(h);"
              "var sr=h.attachShadow({mode:'open'});"
              "var c=document.createElement('span'); c.textContent='hi'; sr.appendChild(c);"
              "[h.firstChild===null, sr.firstChild===c, sr.host===h, h.shadowRoot===sr, JSON.stringify(h.textContent), c.textContent].join(',')",
           "true,true,true,true,\"\",hi");
}

static void test_shadow_mirror_inner_html(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var h=document.createElement('div'); document.body.appendChild(h);"
              "var sr=h.attachShadow({mode:'open'}); sr.innerHTML='<b>bold</b>';"
              "JSON.stringify(h.textContent)+'|'+sr.querySelector('b').textContent", "\"\"|bold");
}

/* Lit renders with shadowRoot.insertBefore(importNode(template.content), marker): a fragment
 * argument must expand into the root's children (and mirror into the host), for insertBefore
 * with and without a reference node, and for appendChild. */
static void test_shadow_insert_fragment(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var h=document.createElement('div'); document.body.appendChild(h);"
              "var sr=h.attachShadow({mode:'open'});"
              "var t=document.createElement('template'); t.innerHTML='<p class=a>x</p><label>y</label>';"
              "sr.insertBefore(document.importNode(t.content,true),null);"
              "sr.querySelector('label')!==null && sr.childNodes.length===2 && sr.textContent", "xy");
    EXPECT(f, "var h=document.createElement('div'); document.body.appendChild(h);"
              "var sr=h.attachShadow({mode:'open'}); var m=document.createComment('m'); sr.appendChild(m);"
              "var t=document.createElement('template'); t.innerHTML='<i>1</i><i>2</i>';"
              "sr.insertBefore(document.importNode(t.content,true),m);"
              "sr.childNodes.length===3 && sr.firstChild.nodeName==='I' && sr.lastChild===m && sr.textContent", "12");
    EXPECT(f, "var h=document.createElement('div'); document.body.appendChild(h);"
              "var sr=h.attachShadow({mode:'open'});"
              "var t=document.createElement('template'); t.innerHTML='<b>z</b>';"
              "sr.appendChild(document.importNode(t.content,true));"
              "sr.querySelector('b')!==null && sr.textContent+'|'+sr.innerHTML", "z|<b>z</b>");
    /* Lit's ChildPart: marker.parentNode is the ROOT, and inserting through it lands in the root */
    EXPECT(f, "var h=document.createElement('div'); document.body.appendChild(h);"
              "var sr=h.attachShadow({mode:'open'}); var m=document.createComment(''); sr.insertBefore(m,null);"
              "var d=document.createElement('div'); sr.appendChild(d);"
              "var t=document.createElement('template'); t.innerHTML='<label>y</label>';"
              "m.parentNode.insertBefore(document.importNode(t.content,true),null);"
              "m.parentNode===sr && d.parentNode===sr && d.parentElement===null && sr.querySelector('label')!==null"
              " && h.parentNode===document.body && d.getRootNode()===sr", "true");
    EXPECT(f, "var fr=document.createDocumentFragment(); var a=document.createElement('p'); fr.appendChild(a);"
              "var g=document.createDocumentFragment(); var b=document.createElement('p'); g.appendChild(b);"
              "g.insertBefore(fr,b); g.childNodes.length===2 && g.firstChild===a && fr.childNodes.length===0", "true");
}

/* CEReactions: a custom element inserted into a shadow root is upgraded (and connected) before
 * the insertion call returns, exactly as in the light tree; Lit reads methods off such children
 * in firstUpdated, right after the render. */
static void test_shadow_insert_upgrades_custom_elements(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "class XH extends HTMLElement{ assoc(){return 1;} connectedCallback(){ window.__cc=(window.__cc||0)+1; } }"
              "customElements.define('x-h',XH);"
              "var h=document.createElement('div'); document.body.appendChild(h);"
              "var sr=h.attachShadow({mode:'open'});"
              "var t=document.createElement('template'); t.innerHTML='<div><x-h></x-h></div>';"
              "sr.appendChild(document.importNode(t.content,true));"
              "var x=sr.querySelector('x-h'); typeof x.assoc+','+window.__cc", "function,1");
}

/* <slot>.assignedNodes/assignedElements: the host's light children (never the shadow's own
 * top-level nodes), by slot name; Lit components read them in firstUpdated. */
static void test_slot_assigned_nodes(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var h=document.createElement('div'); document.body.appendChild(h);"
              "var a=document.createElement('b'); var b=document.createElement('i'); b.setAttribute('slot','x');"
              "h.appendChild(a); h.appendChild(b); h.appendChild(document.createTextNode('t'));"
              "var sr=h.attachShadow({mode:'open'});"
              "var s1=document.createElement('slot'); var s2=document.createElement('slot'); s2.setAttribute('name','x');"
              "sr.appendChild(s1); sr.appendChild(s2);"
              "[s1.assignedNodes().length, s1.assignedElements().length, s1.assignedElements()[0]===a,"
              " s2.assignedNodes()[0]===b, s2.assignedElements().length, document.createElement('slot').assignedNodes().length].join()",
           "2,1,true,true,1,0");
}

/* matchMedia evaluates for real against the normalized 1920x1080 desktop
 * identity (the same one innerWidth and the CSS viewport units use); identity
 * signals are always normalized (light, no-preference, hover, fine). Unknown
 * features and junk are false, never a throw. */
static void test_match_media_normalized_viewport(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "matchMedia('(min-width: 768px)').matches", "true");
    EXPECT(f, "matchMedia('(min-width: 48em)').matches", "true");
    EXPECT(f, "matchMedia('(min-width: 2000px)').matches", "false");
    EXPECT(f, "matchMedia('(max-width: 767px)').matches", "false");
    EXPECT(f, "matchMedia('(max-width: 1920px)').matches", "true");
    EXPECT(f, "matchMedia('(min-height: 1080px)').matches", "true");
    EXPECT(f, "matchMedia('(orientation: landscape)').matches", "true");
    EXPECT(f, "matchMedia('(orientation: portrait)').matches", "false");
    EXPECT(f, "matchMedia('screen').matches", "true");
    EXPECT(f, "matchMedia('print').matches", "false");
    EXPECT(f, "matchMedia('screen and (min-width: 600px)').matches", "true");
    EXPECT(f, "matchMedia('(min-width: 600px) and (max-width: 800px)').matches", "false");
    EXPECT(f, "matchMedia('(max-width: 500px), (min-width: 1000px)').matches", "true");
    EXPECT(f, "matchMedia('not print').matches", "true");
    EXPECT(f, "matchMedia('(prefers-color-scheme: dark)').matches", "false");
    EXPECT(f, "matchMedia('(prefers-color-scheme: light)').matches", "true");
    EXPECT(f, "matchMedia('(prefers-reduced-motion: reduce)').matches", "false");
    EXPECT(f, "matchMedia('(hover: hover)').matches", "true");
    EXPECT(f, "matchMedia('(pointer: fine)').matches", "true");
    EXPECT(f, "matchMedia('(pointer: coarse)').matches", "false");
    EXPECT(f, "matchMedia('(min-width: garbage)').matches", "false");
    EXPECT(f, "matchMedia('garbage !!').matches", "false");
    EXPECT(f, "typeof matchMedia('(min-width: 1px)').addEventListener", "function");
}

/* Document node identity: jQuery/Sizzle's setDocument binds its internal document
 * reference only when 9===doc.nodeType && doc.documentElement; without nodeType:9
 * that reference stayed undefined and doc.createElement() threw, aborting the whole
 * library bundle (DuckDuckGo's l.js "cannot read property createElement of
 * undefined"). This locks the contract that unblocked it. */
static void test_document_node_identity(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "document.nodeType", "9");
    EXPECT(f, "document.DOCUMENT_NODE", "9");
    EXPECT(f, "document.nodeName", "#document");
    EXPECT(f, "document.defaultView === window", "true");
    EXPECT(f, "document.documentElement !== null", "true");
    EXPECT(f, "document.documentElement.nodeType", "1");
}

/* element.attributes as a NamedNodeMap-ish view: jQuery's event-bubbling feature
 * detection reads f.attributes['on'+type].expando on a freshly-built element; a
 * missing 'attributes' threw "cannot read property 'onsubmit' of undefined" and
 * aborted the bundle. Named + indexed access, length and getAttributeNames() are
 * backed by the sealed dom methods (this element's own attributes only). */
static void test_element_attributes_named_node_map(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var e=document.createElement('div'); e.setAttribute('onsubmit','t');"
              "e.attributes['onsubmit'].value", "t");
    EXPECT(f, "var e=document.createElement('div'); e.setAttribute('onsubmit','t');"
              "e.attributes['onsubmit'].expando===undefined", "true");
    EXPECT(f, "var e=document.createElement('div'); e.attributes['nope']===undefined", "true");
    EXPECT(f, "var e=document.createElement('a'); e.setAttribute('href','/x');"
              "e.setAttribute('rel','nofollow'); e.attributes.length", "2");
    EXPECT(f, "var e=document.createElement('a'); e.setAttribute('data-x','1');"
              "e.getAttributeNames().indexOf('data-x')>=0", "true");
    EXPECT(f, "var e=document.createElement('a'); e.setAttribute('id','k');"
              "e.attributes[0].name", "id");
}

/* Intl: QuickJS-ng builds without ICU, so Intl is otherwise undefined and any
 * locale-aware script (DuckDuckGo's wplv.js: "Intl is not defined") dies. jd_install brings
 * js_intl in: identity-neutral (fixed en-US / UTC, no real locale or timezone leak). */
static void test_intl_stub_does_not_throw(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "typeof Intl", "object");
    EXPECT(f, "typeof new Intl.NumberFormat().format", "function");
    EXPECT(f, "typeof new Intl.DateTimeFormat('en-US').format(0)", "string");
    EXPECT(f, "new Intl.Collator().compare('a','b')", "-1");
    EXPECT(f, "new Intl.PluralRules().select(1)", "one");
    /* The real formatter (js_intl, spec/js_intl.md): "a and b", as Firefox prints it. */
    EXPECT(f, "new Intl.ListFormat().format(['a','b'])", "a and b");
    EXPECT(f, "Intl.NumberFormat('en-US').resolvedOptions().locale", "en-US");
}

/* WHATWG URL: identity-safe, pure string parsing (no network/IO). This was
 * Slashdot's first JS error (ReferenceError: URL is not defined). */
static void test_url_constructor_parses_components(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "typeof URL", "function");
    EXPECT(f, "new URL('https://a.b.com:8443/p/q?x=1&y=2#frag').protocol", "https:");
    EXPECT(f, "new URL('https://a.b.com:8443/p/q?x=1&y=2#frag').hostname", "a.b.com");
    EXPECT(f, "new URL('https://a.b.com:8443/p/q?x=1&y=2#frag').host", "a.b.com:8443");
    EXPECT(f, "new URL('https://a.b.com:8443/p/q?x=1&y=2#frag').port", "8443");
    EXPECT(f, "new URL('https://a.b.com/p/q?x=1&y=2#frag').pathname", "/p/q");
    EXPECT(f, "new URL('https://a.b.com/p?x=1&y=2#frag').search", "?x=1&y=2");
    EXPECT(f, "new URL('https://a.b.com/p?x=1#frag').hash", "#frag");
    EXPECT(f, "new URL('https://a.b.com/p').origin", "https://a.b.com");
    /* A bare path (no host) with no default host defaults to root pathname. */
    EXPECT(f, "new URL('/foo/bar', 'https://h.com/x/y').href",
              "https://h.com/foo/bar");
    EXPECT(f, "new URL('sub/page?z=9', 'https://h.com/a/b').pathname", "/a/sub/page");
    /* searchParams is a live view; toString re-serializes. */
    EXPECT(f, "new URL('https://h.com/?a=1&b=2').searchParams.get('b')", "2");
    /* Relative with no base throws TypeError (WHATWG). */
    EXPECT(f, "var t='ok'; try{ new URL('not a url'); t='no-throw'; }"
              "catch(e){ t=e.constructor.name; } t", "TypeError");
}

/* URL.canParse / URL.parse (spec/js_dom.md): the constructor's parser, never throwing. */
static void test_url_static_can_parse(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "typeof URL.canParse", "function");
    EXPECT(f, "String(URL.canParse('https://a.b/c'))", "true");
    EXPECT(f, "String(URL.canParse('/features/copilot'))", "false");
    EXPECT(f, "String(URL.canParse('/features/copilot','https://github.com'))", "true");
    EXPECT(f, "String(URL.canParse('not a url'))", "false");
    EXPECT(f, "String(URL.canParse())", "false");
    EXPECT(f, "URL.parse('/x?y=1','https://h.com/a').href", "https://h.com/x?y=1");
    EXPECT(f, "String(URL.parse('not a url'))", "null");
    EXPECT(f, "String(URL.parse('https://h.com/') instanceof URL)", "true");
}

/* WHATWG URLSearchParams: identity-safe query parsing/encoding. */
static void test_url_search_params(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "typeof URLSearchParams", "function");
    EXPECT(f, "new URLSearchParams('a=1&b=2&a=3').get('a')", "1");
    EXPECT(f, "new URLSearchParams('a=1&b=2&a=3').getAll('a').join(',')", "1,3");
    EXPECT(f, "new URLSearchParams('?a=1&b=2').has('b')", "true");
    EXPECT(f, "new URLSearchParams('a=1').has('z')", "false");
    /* '+' decodes to space; percent-encoding round-trips. */
    EXPECT(f, "new URLSearchParams('q=hello+world').get('q')", "hello world");
    EXPECT(f, "new URLSearchParams('q=a%20b%26c').get('q')", "a b&c");
    /* Mutation + serialization. */
    EXPECT(f, "var p=new URLSearchParams('a=1'); p.append('a','2'); p.toString()",
              "a=1&a=2");
    EXPECT(f, "var p=new URLSearchParams('a=1&b=2'); p.set('a','9'); p.toString()",
              "a=9&b=2");
    EXPECT(f, "var p=new URLSearchParams('a=1&b=2&c=3'); p.delete('b'); p.toString()",
              "a=1&c=3");
    EXPECT(f, "new URLSearchParams('x y=1&z=q r').toString()", "x+y=1&z=q+r");
    /* Object and array-of-pairs init. */
    EXPECT(f, "new URLSearchParams({a:'1',b:'2'}).toString()", "a=1&b=2");
    EXPECT(f, "new URLSearchParams([['a','1'],['b','2']]).toString()", "a=1&b=2");
    /* Iterable. */
    EXPECT(f, "var o=''; for(var k of new URLSearchParams('a=1&b=2').keys()) o+=k; o", "ab");
}

static void test_settimeout_chains_across_rounds(void **state) {
    fixture *f = (fixture *)*state;
    /* A timer that schedules another timer runs in a later pump round. */
    EXPECT(f, "var n=0; setTimeout(function(){ n++; setTimeout(function(){ n++; }); });"
              "__fireDeferred(); n", "2");
}

static void test_document_title_set_reflects_in_tree(void **state) {
    fixture *f = (fixture *)*state;
    js_result r;
    assert_int_equal(run(f, "document.title='Live'; document.title", &r), JS_OK);
    assert_non_null(r.value);
    assert_string_equal(r.value, "Live");
    js_result_free(&r);
    /* The native tree reflects the JS mutation. */
    size_t len = 0;
    const char *t = dom_document_title(f->idx, &len);
    assert_non_null(t);
    assert_string_equal(t, "Live");
}

static void test_set_text_content_reflects_in_tree(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "document.getElementById('go').textContent='Done';"
              "document.getElementById('go').textContent", "Done");
    dom_node_id go = dom_get_element_by_id(f->idx, "go");
    size_t len = 0;
    const char *t = dom_text_content(f->idx, go, &len);
    assert_non_null(t);
    assert_string_equal(t, "Done");
}

static void test_set_text_content_detach_is_memory_safe(void **state) {
    fixture *f = (fixture *)*state;
    /* Replacing #main's content detaches its <p>/<button> children. Reading a
     * detached child via its still-valid handle must not crash (no UAF). */
    js_result r;
    assert_int_equal(run(f,
        "var g=document.getElementById('go');"
        "document.getElementById('main').textContent='X';"
        "g.tagName+','+(document.getElementById('go')===null)", &r), JS_OK);
    assert_non_null(r.value);
    /* 'go' is detached but alive: the reference taken before reads safely, while the document
     * itself no longer finds it (getElementById only answers with attached elements). */
    assert_string_equal(r.value, "BUTTON,true");
    js_result_free(&r);
    EXPECT(f, "document.getElementById('main').textContent", "X");
}

static void test_document_is_not_io(void **state) {
    fixture *f = (fixture *)*state;
    /* The shim adds no I/O surface; console is a no-op, window is the global. */
    EXPECT(f, "typeof window + (window===globalThis)", "objecttrue");
    EXPECT(f, "typeof XMLHttpRequest + typeof fetch", "undefinedundefined");
}

/* --- live DOM construction (Hito 20c) --- */

static void test_create_append_renders_in_tree(void **state) {
    fixture *f = (fixture *)*state;
    /* createElement + appendChild + textContent builds new content the tree shows. */
    js_result r;
    assert_int_equal(run(f,
        "var s=document.createElement('span'); s.textContent='built';"
        "document.getElementById('main').appendChild(s);"
        "document.getElementById('main').textContent.indexOf('built')>=0", &r), JS_OK);
    assert_non_null(r.value);
    assert_string_equal(r.value, "true");
    js_result_free(&r);
    /* C side: a <span> now exists and #main contains "built". */
    dom_node_id span[4];
    assert_true(dom_get_by_tag(f->idx, "span", span, 4) >= 1);
}

static void test_set_attribute_makes_queryable(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f,
        "var d=document.createElement('div'); d.id='made'; d.className='x y';"
        "document.getElementById('main').appendChild(d);"
        "document.getElementById('made')!==null", "true");
    assert_int_not_equal(dom_get_element_by_id(f->idx, "made"), DOM_NODE_NONE);
}

/* Element-wrapper completeness: dataset / hasAttribute / removeAttribute / src /
 * href -- the missing members that made google.com's startup JS throw. Each idiom
 * below is exactly the shape that previously threw (see Hito 24 FB-error fixes). */
static void test_element_dataset_via_proxy(void **state) {
    fixture *f = (fixture *)*state;
    /* el.dataset.fooBar maps to the data-foo-bar attribute; missing => undefined. */
    EXPECT(f,
        "var e=document.getElementById('go'); e.setAttribute('data-foo-bar','hi');"
        "e.dataset.fooBar + '/' + (e.dataset.nope===undefined)", "hi/true");
    /* The google idiom b.dataset.ved on an element without it must not throw. */
    EXPECT(f, "(document.getElementById('main').dataset.ved)||'none'", "none");
    /* writes round-trip back to the attribute */
    EXPECT(f,
        "var e=document.getElementById('main'); e.dataset.testKey='1';"
        "e.getAttribute('data-test-key')", "1");
}

static void test_element_has_attribute(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "''+document.getElementById('main').hasAttribute('class')", "true");
    EXPECT(f, "''+document.getElementById('main').hasAttribute('data-noaft')", "false");
}

static void test_element_remove_attribute(void **state) {
    fixture *f = (fixture *)*state;
    /* removeAttribute is real (native dom_remove_attribute): the attribute is gone. */
    EXPECT(f,
        "var e=document.getElementById('main'); e.removeAttribute('class');"
        "e.getAttribute('class')===null", "true");
    /* and it must not throw on an absent attribute */
    EXPECT(f, "document.getElementById('go').removeAttribute('zzz'); 'ok'", "ok");
}

static void test_element_src_href_are_strings(void **state) {
    fixture *f = (fixture *)*state;
    /* .src/.href read '' when absent so d.src.substring(...) never hits undefined. */
    EXPECT(f, "document.createElement('img').src.substring(0,5)", "");
    EXPECT(f, "var e=document.createElement('img'); e.src='http://x/y'; e.src", "http://x/y");
    EXPECT(f, "document.createElement('a').href", "");
    /* Only the interfaces that declare them have them (spec/js_reflect.md): a <button> has neither. */
    EXPECT(f, "'src' in document.getElementById('go')", "false");
}

static void test_append_cycle_is_rejected(void **state) {
    fixture *f = (fixture *)*state;
    /* Appending an ancestor under its descendant must be a no-op (no crash/loop). */
    EXPECT(f,
        "document.getElementById('go').appendChild(document.getElementById('main'));"
        "__dom.parent(__dom.getElementById('main'))!==__dom.getElementById('go')", "true");
}

static void test_onload_runs_and_mutates(void **state) {
    fixture *f = (fixture *)*state;
    /* A handler registered for load runs only when __fireDeferred() pumps it. */
    js_result r;
    assert_int_equal(run(f,
        "window.onload=function(){ document.title='loaded'; };"
        "var before=document.title; __fireDeferred();"
        "before+'/'+document.title", &r), JS_OK);
    assert_non_null(r.value);
    assert_string_equal(r.value, "T/loaded");
    js_result_free(&r);
}

static void test_settimeout_flushed_by_pump(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f,
        "setTimeout(function(){ document.getElementById('go').textContent='timed'; });"
        "var b=document.getElementById('go').textContent; __fireDeferred();"
        "b+'/'+document.getElementById('go').textContent", "Go/timed");
}

static void test_inner_html_builds_and_queryable(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f,
        "document.getElementById('main').innerHTML='<p id=\"ih\">hi</p>';"
        "document.getElementById('ih').textContent", "hi");
    dom_node_id ih = dom_get_element_by_id(f->idx, "ih");
    assert_int_not_equal(ih, DOM_NODE_NONE);
}

/* innerHTML GETTER (2026-07-11): serializes the node's children back to markup. */
static void test_inner_html_getter_serializes(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f,
        "document.getElementById('main').innerHTML='<p id=\"gh\">hi</p>';"
        "document.getElementById('main').innerHTML", "<p id=\"gh\">hi</p>");
    /* a text-only child serializes as its text */
    EXPECT(f, "document.getElementById('gh').innerHTML", "hi");
}

/* Identity-safe ambient globals: present (no throws) but leak nothing. */
static void test_storage_is_ephemeral(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "localStorage.setItem('k','v'); localStorage.getItem('k')", "v");
    EXPECT(f, "localStorage.getItem('absent')", "null");
    EXPECT(f, "sessionStorage.setItem('a','1'); sessionStorage.length", "1");
}

static void test_cookie_and_referrer_leak_nothing(void **state) {
    fixture *f = (fixture *)*state;
    /* Default (untrusted host, jar disabled): cookie set is a no-op; get is always
     * empty; referrer empty. */
    EXPECT(f, "document.cookie='track=1'; document.cookie", "");
    EXPECT(f, "document.referrer", "");
}

/* A trusted page's cookies live in the host's jar (spec/cookie.md): every write goes there as the
 * page wrote it, every read comes from there. */
typedef struct cookie_host { char jar[128], last[128]; int asked; } cookie_host;
static const char *fake_jar(void *user, const char *set) {
    cookie_host *h = (cookie_host *)user;
    ++h->asked;
    if (set != NULL) {
        snprintf(h->last, sizeof h->last, "%s", set);
        snprintf(h->jar, sizeof h->jar, "%.*s", (int)strcspn(set, ";"), set);
    }
    return h->jar;
}

static void test_cookies_live_in_the_host(void **state) {
    fixture *f = (fixture *)*state;
    static cookie_host h;
    h = (cookie_host){ .jar = "sid=abc; theme=dark" };
    assert_int_equal(jck_install(f->ctx, fake_jar, &h), JD_OK);
    EXPECT(f, "document.cookie", "sid=abc; theme=dark");
    EXPECT(f, "document.cookie='pref=1; path=/; SameSite=Lax'; document.cookie", "pref=1");
    assert_string_equal(h.last, "pref=1; path=/; SameSite=Lax");
    snprintf(h.jar, sizeof h.jar, "late=1; b=x=y");      /* a response set it meanwhile */
    EXPECT(f, "document.cookie", "late=1; b=x=y");
    EXPECT(f, "var out=''; cookieStore.get('b').then(function(c){ out=c.name+'|'+c.value; }); 'z'", "z");
    js_pump_jobs(f->ctx, 64);
    EXPECT(f, "out", "b|x=y");
    EXPECT(f, "cookieStore.set({name:'k',value:'v',path:'/p'}); cookieStore instanceof CookieStore", "true");
    assert_string_equal(h.last, "k=v; path=/p; secure; samesite=strict");
    EXPECT(f, "cookieStore.delete('k'); 1", "1");
    assert_non_null(strstr(h.last, "expires=Thu, 01 Jan 1970"));
}

static void test_ambient_apis_do_not_throw(void **state) {
    fixture *f = (fixture *)*state;
    /* history/location stubs let detection scripts run without ReferenceErrors. */
    EXPECT(f,
        "history.pushState({},'',''); location.assign('x'); location.replace('y');"
        "typeof history.pushState + typeof location.protocol", "functionstring");
}

/* --- real location + JS navigation capture (Hito 20e parte 1) --- */

/* Installs a real https location on the fixture context from url. */
static void set_https_location(fixture *f, const char *url) {
    url_parts parts;
    assert_int_equal(url_split(url, &parts), URL_OK);
    assert_int_equal(jd_set_location(f->ctx, url, &parts), JD_OK);
}

static void test_location_reads_real_components(void **state) {
    fixture *f = (fixture *)*state;
    set_https_location(f, "https://example.com:8443/p/q?x=1#f");
    EXPECT(f, "location.href", "https://example.com:8443/p/q?x=1#f");
    EXPECT(f, "location.protocol", "https:");
    EXPECT(f, "location.host", "example.com:8443");
    EXPECT(f, "location.hostname", "example.com");
    EXPECT(f, "location.port", "8443");
    EXPECT(f, "location.pathname", "/p/q");
    EXPECT(f, "location.search", "?x=1");
    EXPECT(f, "location.hash", "#f");
    EXPECT(f, "location.origin", "https://example.com:8443");
    /* document.location / document.URL mirror it. */
    EXPECT(f, "document.location.hostname", "example.com");
    EXPECT(f, "document.URL", "https://example.com:8443/p/q?x=1#f");
}

static void test_location_pathname_defaults_slash(void **state) {
    fixture *f = (fixture *)*state;
    set_https_location(f, "https://bare.test");
    EXPECT(f, "location.pathname", "/");   /* empty path presented as "/" */
    EXPECT(f, "location.search", "");
    EXPECT(f, "location.port", "");
}

static void test_location_href_set_captures_raw(void **state) {
    fixture *f = (fixture *)*state;
    set_https_location(f, "https://example.com/a/b");
    js_result r;
    assert_int_equal(run(f, "location.href='/next';", &r), JS_OK);
    js_result_free(&r);
    char buf[256]; int replace = 7;
    assert_int_equal(jd_take_nav_request(f->ctx, buf, sizeof buf, &replace), 1);
    assert_string_equal(buf, "/next");   /* RAW, unresolved: the parent gates it */
    assert_int_equal(replace, 0);
    /* taking it clears it: a second take reports none. */
    assert_int_equal(jd_take_nav_request(f->ctx, buf, sizeof buf, &replace), 0);
}

static void test_location_replace_sets_replace_flag(void **state) {
    fixture *f = (fixture *)*state;
    set_https_location(f, "https://example.com/");
    js_result r;
    assert_int_equal(run(f, "location.replace('https://other.test/x');", &r), JS_OK);
    js_result_free(&r);
    char buf[256]; int replace = 0;
    assert_int_equal(jd_take_nav_request(f->ctx, buf, sizeof buf, &replace), 1);
    assert_string_equal(buf, "https://other.test/x");
    assert_int_equal(replace, 1);
}

static void test_location_assign_and_window_last_wins(void **state) {
    fixture *f = (fixture *)*state;
    set_https_location(f, "https://example.com/");
    js_result r;
    assert_int_equal(run(f, "location.assign('first'); window.location='second';", &r), JS_OK);
    js_result_free(&r);
    char buf[256]; int replace = 1;
    assert_int_equal(jd_take_nav_request(f->ctx, buf, sizeof buf, &replace), 1);
    assert_string_equal(buf, "second");  /* last assignment wins */
    assert_int_equal(replace, 0);
}

static void test_no_nav_request_when_idle(void **state) {
    fixture *f = (fixture *)*state;
    set_https_location(f, "https://example.com/");
    char buf[256]; int replace = 9;
    assert_int_equal(jd_take_nav_request(f->ctx, buf, sizeof buf, &replace), 0);
}

/* A local (file) page has no https parts but still captures navigation requests,
 * so the parent can resolve them against the file base. */
static void test_local_page_captures_nav(void **state) {
    fixture *f = (fixture *)*state;
    assert_int_equal(jd_set_location(f->ctx, "file:///docs/index.html", NULL), JD_OK);
    EXPECT(f, "location.href", "file:///docs/index.html");
    js_result r;
    assert_int_equal(run(f, "location.href='sub.html';", &r), JS_OK);
    js_result_free(&r);
    char buf[256]; int replace = 0;
    assert_int_equal(jd_take_nav_request(f->ctx, buf, sizeof buf, &replace), 1);
    assert_string_equal(buf, "sub.html");
}

static void test_set_location_null_ctx(void **state) {
    (void)state;
    char buf[8]; int replace = 0;
    assert_int_equal(jd_set_location(NULL, "https://x", NULL), JD_ERR_NULL_ARG);
    assert_int_equal(jd_take_nav_request(NULL, buf, sizeof buf, &replace), 0);
}

/* --- capturing console (Freebug) --- */

/* Builds a fresh context with dom + capturing console wired to *log. */
static void console_fixture(hp_document **doc, dom_index **idx, js_context **ctx,
                            fb_buffer *log) {
    assert_int_equal(hp_parse(HTML, sizeof HTML - 1, NULL, doc), HP_OK);
    assert_int_equal(dom_build(*doc, idx), DOM_OK);
    assert_int_equal(js_context_new(NULL, ctx), JS_OK);
    /* The opaque must outlive the context (jd_install contract); a stack local here
     * dangled as soon as this helper returned. */
    static jd_opaque op;
    assert_int_equal(jd_install(*ctx, *idx, &op), JD_OK);
    fb_buffer_init(log);
    assert_int_equal(jd_install_console(*ctx, log), JD_OK);
}

static void console_teardown(hp_document *doc, dom_index *idx, js_context *ctx,
                             fb_buffer *log) {
    fb_buffer_free(log);
    js_context_free(ctx);
    dom_free(idx);
    hp_document_free(doc);
}

/* console.error(err) prints the error, not "{}" (JSON of an Error has no own
 * enumerable fields); an element prints as <tag#id>. */
static void test_console_formats_errors_and_elements(void **state) {
    (void)state;
    hp_document *doc; dom_index *idx; js_context *ctx; fb_buffer log;
    console_fixture(&doc, &idx, &ctx, &log);
    const char *src =
        "console.error('Error rendering page: ', new TypeError('boom'));"
        "console.log(document.getElementById('go'), {a:1});";
    js_result r; memset(&r, 0, sizeof r);
    assert_int_equal(js_eval(ctx, src, strlen(src), &r), JS_OK);
    js_result_free(&r);
    assert_int_equal(fb_buffer_count(&log), 2);
    assert_non_null(strstr(fb_buffer_at(&log, 0)->text, "TypeError: boom"));
    assert_string_equal(fb_buffer_at(&log, 1)->text, "<button#go.btn> Object { a: 1 }");
    console_teardown(doc, idx, ctx, &log);
}

static void test_console_captures_levels(void **state) {
    (void)state;
    hp_document *doc; dom_index *idx; js_context *ctx; fb_buffer log;
    console_fixture(&doc, &idx, &ctx, &log);

    const char *src =
        "console.log('a', 1, true);"
        "console.info('i');"
        "console.warn('w');"
        "console.error('e');"
        "console.debug('d');";
    js_result r; memset(&r, 0, sizeof r);
    assert_int_equal(js_eval(ctx, src, strlen(src), &r), JS_OK);
    js_result_free(&r);

    assert_int_equal((int)fb_buffer_count(&log), 5);
    assert_int_equal(fb_buffer_at(&log, 0)->level, FB_LOG);
    assert_string_equal(fb_buffer_at(&log, 0)->text, "a 1 true"); /* space-joined args */
    assert_int_equal(fb_buffer_at(&log, 1)->level, FB_INFO);
    assert_string_equal(fb_buffer_at(&log, 1)->text, "i");
    assert_int_equal(fb_buffer_at(&log, 2)->level, FB_WARN);
    assert_int_equal(fb_buffer_at(&log, 3)->level, FB_ERROR);
    assert_int_equal(fb_buffer_at(&log, 4)->level, FB_DEBUG);

    console_teardown(doc, idx, ctx, &log);
}

static void test_console_object_and_throwing_tostring(void **state) {
    (void)state;
    hp_document *doc; dom_index *idx; js_context *ctx; fb_buffer log;
    console_fixture(&doc, &idx, &ctx, &log);

    const char *src =
        "console.log({});"                                  /* its own shape */
        "console.log({toString:function(){throw 'x';}});";  /* swallowed */
    js_result r; memset(&r, 0, sizeof r);
    /* The throwing toString must NOT propagate as an eval error. */
    assert_int_equal(js_eval(ctx, src, strlen(src), &r), JS_OK);
    js_result_free(&r);

    assert_int_equal((int)fb_buffer_count(&log), 2);
    assert_string_equal(fb_buffer_at(&log, 0)->text, "Object {  }");
    assert_string_equal(fb_buffer_at(&log, 1)->text, "Object { toString: function toString() }");
    console_teardown(doc, idx, ctx, &log);
}

/* spec/js_console.md: the substitutions, groups and counters of the Console Standard, and the place of the call. */
static void test_console_standard_formatting(void **state) {
    (void)state;
    hp_document *doc; dom_index *idx; js_context *ctx; fb_buffer log;
    console_fixture(&doc, &idx, &ctx, &log);
    static const char src[] =
        "console.log('%s has %d%% %c.', 'A', 3.7, 'color:red');\n"
        "  console.group('G'); console.log('in\\nside'); console.groupEnd(); console.log('out');\n"
        "console.count(); console.count(); console.assert(true, 'no'); console.assert(0, 'bad', 1);\n"
        "console.log([1, 'two', , null], new Map([['k', 1]]), -0, 10n, Symbol('s'));";
    js_result r; memset(&r, 0, sizeof r);
    assert_int_equal(js_eval_named(ctx, src, sizeof src - 1, "https://h/p.js", &r), JS_OK);
    js_result_free(&r);
    static const char *const WANT[] = {
        "A has 3% .", "\xe2\x96\xbe G", "  in\n  side", "out", "default: 1", "default: 2",
        "Assertion failed: bad 1", "Array(4) [ 1, \"two\", <empty>, null ] Map(1) { \"k\" \xe2\x86\x92 1 } -0 10n Symbol(s)",
    };
    assert_int_equal(fb_buffer_count(&log), sizeof WANT / sizeof WANT[0]);
    for (size_t i = 0; i < sizeof WANT / sizeof WANT[0]; ++i) assert_string_equal(fb_buffer_at(&log, i)->text, WANT[i]);
    assert_string_equal(fb_buffer_at(&log, 0)->file, "https://h/p.js");
    assert_int_equal(fb_buffer_at(&log, 0)->line, 1);
    assert_int_equal(fb_buffer_at(&log, 3)->line, 2);
    console_teardown(doc, idx, ctx, &log);
}

/* A page tells that its console is read by a getter, a proxy trap or a toString that fires: none does. */
static void test_console_never_runs_page_code(void **state) {
    (void)state;
    hp_document *doc; dom_index *idx; js_context *ctx; fb_buffer log;
    console_fixture(&doc, &idx, &ctx, &log);
    static const char src[] =
        "var hit=0, bump=function(){ hit++; return 'x'; }, e=new Error('m'), d=new Date(0), t={};\n"
        "Object.defineProperty(e,'stack',{get:bump}); Object.defineProperty(e,'message',{get:bump}); Object.defineProperty(t,Symbol.toStringTag,{get:bump});\n"
        "d.toString=bump; var o={toString:bump,toJSON:bump,get a(){ return bump(); }}; Object.defineProperty(o,'constructor',{get:bump});\n"
        "console.log(o,e,d,t,new Proxy({},{get:bump,ownKeys:bump,getPrototypeOf:bump,getOwnPropertyDescriptor:bump}),new Proxy(function(){},{get:bump}));\n"
        "console.table([o]); console.dir(o); hit";
    js_result r; memset(&r, 0, sizeof r);
    assert_int_equal(js_eval(ctx, src, sizeof src - 1, &r), JS_OK);
    assert_string_equal(r.value, "0");
    js_result_free(&r);
    assert_int_equal(fb_buffer_count(&log), 3);
    console_teardown(doc, idx, ctx, &log);
}

/* spec/js_dynscript.md: an inserted script is a program of its own, fires load once, and its promises see it. */
static void test_inserted_script_is_a_program(void **state) {
    (void)state;
    hp_document *doc; dom_index *idx; js_context *ctx; fb_buffer log;
    console_fixture(&doc, &idx, &ctx, &log);
    static const char src[] =
        "var got=[], where=''; window.onerror=function(m,f,l,c){ where=m+'@'+l+':'+c; };\n"
        "function put(src,text){ var s=document.createElement('script'); if(src) s.src='data:text/javascript,'+encodeURIComponent(src); else s.textContent=text;\n"
        "  s.onload=function(){ got.push('load'); }; s.addEventListener('load',function(){ got.push('listener'); }); document.body.appendChild(s); return s; }\n"
        "put(\"const A1=1; let B1=2; Promise.resolve().then(function(){ got.push('cs '+(document.currentScript===S1)); });\");\n"
        "var S1=document.body.lastChild; put('',\"const C1=3;\\n nope.y\"); got.push(typeof C1); 0";
    js_result r; memset(&r, 0, sizeof r);
    assert_int_equal(js_eval(ctx, src, sizeof src - 1, &r), JS_OK);
    js_result_free(&r);
    static const char tick[] = "__tickTimers(1); 0", ask[] = "got.join()+' '+typeof A1+typeof B1+' '+where";
    assert_int_equal(js_eval(ctx, tick, sizeof tick - 1, &r), JS_OK);
    js_result_free(&r);
    assert_int_equal(js_eval(ctx, ask, sizeof ask - 1, &r), JS_OK);
    assert_string_equal(r.value, "number,cs true,load,listener numbernumber ReferenceError: nope is not defined@2:2");
    js_result_free(&r);
    console_teardown(doc, idx, ctx, &log);
}

/* console methods are plain writable properties (WebIDL namespace members): Sentry-style
 * instrumentation wraps console[level] and a read-only slot threw "'debug' is read-only". */
static void test_console_methods_are_writable(void **state) {
    (void)state;
    hp_document *doc; dom_index *idx; js_context *ctx; fb_buffer log;
    console_fixture(&doc, &idx, &ctx, &log);
    const char *src =
        "var o=console.debug; console.debug=function(){ o.apply(console,arguments); };"
        "'use strict'; console.debug('wrapped');";
    js_result r; memset(&r, 0, sizeof r);
    assert_int_equal(js_eval(ctx, src, strlen(src), &r), JS_OK);
    js_result_free(&r);
    assert_int_equal(fb_buffer_count(&log), 1);
    assert_non_null(strstr(fb_buffer_at(&log, 0)->text, "wrapped"));
    const char *st =
        "(function(){ 'use strict'; try{ console.info=function(){}; return 'ok'; }"
        "catch(e){ return e.message; } })()";
    memset(&r, 0, sizeof r);
    assert_int_equal(js_eval(ctx, st, strlen(st), &r), JS_OK);
    assert_string_equal(r.value, "ok");
    js_result_free(&r);
    console_teardown(doc, idx, ctx, &log);
}

/* An unhandled rejection with a DOMException names it ("SyntaxError: ...") in the console:
 * its stack alone has no header, so the cause was invisible in Freebug. */
static void test_unhandled_rejection_report_carries_the_message(void **state) {
    (void)state;
    hp_document *doc; dom_index *idx; js_context *ctx; fb_buffer log;
    console_fixture(&doc, &idx, &ctx, &log);
    const char *src = "Promise.reject(new DOMException('bad name here','SyntaxError')); 0";
    js_result r; memset(&r, 0, sizeof r);
    assert_int_equal(js_eval(ctx, src, strlen(src), &r), JS_OK);
    js_result_free(&r);
    js_pump_jobs(ctx, 64);
    int found = 0;
    for (size_t i = 0; i < fb_buffer_count(&log); i++)
        if (strstr(fb_buffer_at(&log, i)->text, "SyntaxError: bad name here")) found = 1;
    assert_int_equal(found, 1);
    console_teardown(doc, idx, ctx, &log);
}

static void test_console_null_buffer_is_noop(void **state) {
    (void)state;
    hp_document *doc; dom_index *idx; js_context *ctx;
    assert_int_equal(hp_parse(HTML, sizeof HTML - 1, NULL, &doc), HP_OK);
    assert_int_equal(dom_build(doc, &idx), DOM_OK);
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    jd_opaque op;
    assert_int_equal(jd_install(ctx, idx, &op), JD_OK);
    assert_int_equal(jd_install_console(ctx, NULL), JD_OK); /* silent */

    const char *src = "console.log('x'); console.error('y'); 42";
    js_result r; memset(&r, 0, sizeof r);
    assert_int_equal(js_eval(ctx, src, strlen(src), &r), JS_OK);
    assert_string_equal(r.value, "42"); /* runs fine, just captures nothing */
    js_result_free(&r);

    js_context_free(ctx);
    dom_free(idx);
    hp_document_free(doc);
}

static void test_console_null_ctx(void **state) {
    (void)state;
    fb_buffer log; fb_buffer_init(&log);
    assert_int_equal(jd_install_console(NULL, &log), JD_ERR_NULL_ARG);
    fb_buffer_free(&log);
}

/* --- generic events (Phase 1.1 dispatcher) --- */

static void test_event_add_event_listener_fires(void **state) {
    (void)state;
    fixture *f = (fixture *)*state;

    const char *src =
        "var i = document.getElementsByTagName('input')[0];"
        "i.addEventListener('keydown', function(e){ i.value = e.key || 'no-key'; });"
        "i._h;";
    js_result r;
    assert_int_equal(js_eval(f->ctx, src, strlen(src), &r), JS_OK);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_not_equal(h, DOM_NODE_NONE);

    assert_int_equal(jd_fire_event(f->ctx, h, "keydown", "Enter", 13, NULL), 1);
    EXPECT(f, "document.getElementsByTagName('input')[0].value", "Enter");
}

static void test_event_onkeydown_fires(void **state) {
    (void)state;
    fixture *f = (fixture *)*state;

    const char *src =
        "var i = document.getElementsByTagName('input')[0];"
        "i.onkeydown = function(e){ i.value = e.keyCode + ':x'; };"
        "i._h;";
    js_result r;
    assert_int_equal(js_eval(f->ctx, src, strlen(src), &r), JS_OK);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_not_equal(h, DOM_NODE_NONE);

    assert_int_equal(jd_fire_event(f->ctx, h, "keydown", "a", 65, NULL), 1);
    EXPECT(f, "document.getElementsByTagName('input')[0].value", "65:x");
}

static void test_event_input_handler_fires_with_value(void **state) {
    (void)state;
    fixture *f = (fixture *)*state;

    const char *src =
        "var i = document.getElementsByTagName('input')[0];"
        "i.addEventListener('input', function(e){ i.dataset.lastVal = e.target.value || ''; });"
        "i._h;";
    js_result r;
    assert_int_equal(js_eval(f->ctx, src, strlen(src), &r), JS_OK);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_not_equal(h, DOM_NODE_NONE);

    assert_int_equal(jd_fire_event(f->ctx, h, "input", NULL, 0, "hello"), 1);
    EXPECT(f, "document.getElementsByTagName('input')[0].dataset.lastVal", "hello");
}

/* The user's typing is the element's value when its input/change listener runs (HTML
 * 4.10.5.5): a handler that reads `this.value` (search-as-you-type) sees the new text,
 * also when the field was emptied. */
static void test_event_input_updates_element_value(void **state) {
    (void)state;
    fixture *f = (fixture *)*state;

    const char *src =
        "var i = document.getElementsByTagName('input')[0];"
        "i.addEventListener('input', function(){ i.dataset.seen = '[' + i.value + ']'; });"
        "i._h;";
    js_result r;
    assert_int_equal(js_eval(f->ctx, src, strlen(src), &r), JS_OK);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_not_equal(h, DOM_NODE_NONE);

    assert_int_equal(jd_fire_event(f->ctx, h, "input", "r", 82, "tor"), 1);
    EXPECT(f, "document.getElementsByTagName('input')[0].dataset.seen", "[tor]");
    EXPECT(f, "document.getElementsByTagName('input')[0].value", "tor");
    assert_int_equal(jd_fire_event(f->ctx, h, "input", "Backspace", 8, ""), 1);
    EXPECT(f, "document.getElementsByTagName('input')[0].dataset.seen", "[]");
}

/* The user's typing changes the control's value BEHIND any setter a script put on the instance (HTML
 * 4.10.5.4: the user agent sets the value, it never runs page code to do it). React keeps a value
 * tracker as an own `value` accessor and fires onChange only when the node's value differs from what
 * the tracker last saw; a host that typed through `el.value=` updated the tracker too, React saw no
 * change, and its controlled field re-rendered empty (Facebook's login lost every keystroke). */
static void test_event_input_bypasses_instance_value_setter(void **state) {
    fixture *f = (fixture *)*state;
    const char *src =
        "var i = document.getElementsByTagName('input')[0], tracked = '';"
        "var d = Object.getOwnPropertyDescriptor(Object.getPrototypeOf(i), 'value')"
        "     || Object.getOwnPropertyDescriptor(HTMLInputElement.prototype, 'value');"
        "var p = i; while (!d && (p = Object.getPrototypeOf(p))) d = Object.getOwnPropertyDescriptor(p, 'value');"
        "Object.defineProperty(i, 'value', { configurable: true,"
        "  get: function(){ return d.get.call(this); },"
        "  set: function(v){ tracked = '' + v; d.set.call(this, v); } });"
        "i.addEventListener('input', function(){ i.dataset.changed = (i.value !== tracked) ? 'yes' : 'no'; });"
        "i.focus();"
        "i._h;";
    js_result r;
    assert_int_equal(js_eval(f->ctx, src, strlen(src), &r), JS_OK);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_not_equal(h, DOM_NODE_NONE);

    assert_int_equal(jd_fire_event(f->ctx, h, "input", "a", 65, "a"), 1);
    EXPECT(f, "document.getElementsByTagName('input')[0].dataset.changed", "yes");
    EXPECT(f, "document.getElementsByTagName('input')[0].value", "a");
    EXPECT(f, "tracked", "");
    assert_int_equal(jd_fire_event(f->ctx, h, "hostkey", "b", 66, "b"), 2);
    EXPECT(f, "document.getElementsByTagName('input')[0].dataset.changed", "yes");
    EXPECT(f, "document.getElementsByTagName('input')[0].value", "ab");
    EXPECT(f, "tracked", "");
}

/* innerText is the rendered text (HTML 3.2.7): no scripts, styles or hidden subtrees, collapsed
 * white space, block breaks, <br>, rows and cells. Expected strings are Firefox's. It used to be
 * textContent, so a page read its own JavaScript back as text. */
static void test_inner_text_is_rendered_text(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var b=document.body; function it(h){ b.innerHTML='<div id=q>'+h+'</div>';"
              " return document.getElementById('q').innerText.replace(/\\n/g,'|').replace(/\\t/g,'>'); } 'x'", "x");
    EXPECT(f, "it('a  b\\n c<script>var no<\\/script><style>x{}</style>')", "a b c");
    EXPECT(f, "it('<div>one</div><div>two</div> three <b> four </b>five')", "one|two|three four five");
    EXPECT(f, "it('<p>p1</p><p>p2</p>t')", "p1||p2||t");
    EXPECT(f, "it('x<br>y<br>')", "x|y|");
    EXPECT(f, "it('v<span hidden>no</span>w')", "vw");
    EXPECT(f, "it('<table><tr><td>a</td><td>b</td></tr><tr><td>c</td><td>d</td></tr></table>')", "a>b|c>d");
    EXPECT(f, "it('<pre>k  l\\n m</pre>')", "k  l| m");
    EXPECT(f, "var z=document.createElement('p'); z.innerHTML='<i>s</i><script>t<\\/script>'; z.innerText", "st");
    EXPECT(f, "var q=document.getElementById('q'); q.innerText='1\\n2<'; q.innerHTML", "1<br>2&lt;");
}

/* Typing in a control the window edits itself is the same sequence a script sees in Firefox:
 * keydown, keypress, beforeinput, input (with data and inputType), and keyup only when the key is
 * released; a cancelled keydown leaves the value alone. Only `input` used to fire, so key-driven
 * widgets were deaf and the page saw text no key had typed. Text of any length survives. */
static void test_host_edit_is_a_real_key(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "document.body.innerHTML='<textarea id=u></textarea>'; var u=document.getElementById('u'), log=[];"
              "['keydown','keypress','beforeinput','input','keyup'].forEach(function(t){ u.addEventListener(t,function(e){"
              " log.push(t+':'+(e.key||e.data)+':'+(e.code||e.inputType||'')+':'+(e.charCode||0)+':'+u.value.length);"
              " if(e.key==='x'&&t==='keydown') e.preventDefault(); }); }); 'x'", "x");
    js_result r;
    static const char hq[] = "document.getElementById('u')._h";
    assert_int_equal(js_eval(f->ctx, hq, sizeof hq - 1, &r), JS_OK);
    dom_node_id u = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_equal(jd_fire_event(f->ctx, u, "hostedit", "a", 65, "a"), 2);
    assert_int_equal(jd_fire_event(f->ctx, u, "hostkeyup", "a", 65, ""), 1);
    EXPECT(f, "log.join(' ')", "keydown:a:KeyA:0:0 keypress:a:KeyA:97:0 beforeinput:a:insertText:0:0 "
                               "input:a:insertText:0:1 keyup:a:KeyA:0:1");
    EXPECT(f, "log=[]; 'x'", "x");
    assert_int_equal(jd_fire_event(f->ctx, u, "hostedit", "x", 88, "ax"), 0);
    EXPECT(f, "log.length+u.value", "1a");
    assert_int_equal(jd_fire_event(f->ctx, u, "hostcaret", "ArrowLeft", 37, ""), 2);
    EXPECT(f, "log.length+u.value", "2a");
    /* The window's caret is the page's: after a key, and on its own when the pointer selects. */
    assert_int_equal(jd_fire_event(f->ctx, u, "hostedit", "b\t1\t1", 66, "ba"), 2);
    EXPECT(f, "u.value+u.selectionStart+u.selectionEnd", "ba11");
    EXPECT(f, "log=[]; 'x'", "x");
    assert_int_equal(jd_fire_event(f->ctx, u, "hostcaret", "\t0\t2", 0, ""), 2);
    EXPECT(f, "var sc=0; document.addEventListener('selectionchange',function(e){ if(e.target===u) sc++; }); 'x'", "x");
    assert_int_equal(jd_fire_event(f->ctx, u, "hostcaret", "\t0\t1", 0, ""), 2);
    assert_int_equal(jd_fire_event(f->ctx, u, "hostcaret", "\t0\t1", 0, ""), 2);
    EXPECT(f, "String(sc)", "1");
    assert_int_equal(jd_fire_event(f->ctx, u, "hostedit", "Undo\t1\t1", 0, "a"), 2);
    EXPECT(f, "[u.value,u.selectionStart,log.join(' ')].join()", "a,1,beforeinput:null:historyUndo:0:2 input:null:historyUndo:0:1");
    EXPECT(f, "log=[]; u.setSelectionRange(0,1); 'x'", "x");
    char *big = (char *)malloc(5001);
    assert_non_null(big);
    memset(big, '"', 5000);
    big[5000] = '\0';
    assert_int_equal(jd_fire_event(f->ctx, u, "hostedit", "\"", 222, big), 2);
    EXPECT(f, "String(u.value.length)", "5000");
    assert_int_equal(jd_fire_event(f->ctx, u, "change", "Enter", 13, big), 1);
    EXPECT(f, "String(u.value.length)", "5000");
    free(big);
}

/* A click on a <label> clicks and focuses its control (HTML 4.10.4), unless it hit something
 * interactive inside the label or a listener cancelled it; the window's own focus and blur move
 * document.activeElement like a script's (Facebook's login: its field is under a <label>). */
static void test_label_click_and_host_focus(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "document.body.innerHTML='<label id=l for=u><b id=b>Mail</b> <a id=a href=#>x</a></label><input id=u>'"
              "+'<label id=m><i id=n>ok</i><input id=c type=checkbox></label>';"
              "var log=[]; ['focus','blur','click','change'].forEach(function(t){ ['u','c'].forEach(function(k){"
              " document.getElementById(k).addEventListener(t,function(e){ log.push(t+k); }); }); }); 'x'", "x");
#define HANDLE(id) ({ js_result r_; assert_int_equal(js_eval(f->ctx, "document.getElementById('" id "')._h", \
        strlen("document.getElementById('" id "')._h"), &r_), JS_OK); \
        dom_node_id h_ = (dom_node_id)strtoull(r_.value, NULL, 10); js_result_free(&r_); h_; })
    dom_node_id b = HANDLE("b"), u = HANDLE("u"), a = HANDLE("a"), n = HANDLE("n");
#undef HANDLE
    assert_int_equal(jd_focus_node(f->ctx), DOM_NODE_NONE);
    assert_int_equal(jd_fire_click(f->ctx, b), 1);
    EXPECT(f, "document.activeElement.id+' '+log.join(' ')", "u focusu clicku");
    assert_int_equal(jd_focus_node(f->ctx), u);
    assert_int_equal(jd_fire_event(f->ctx, u, "blur", NULL, 0, NULL), 1);
    EXPECT(f, "document.activeElement.tagName", "BODY");
    assert_int_equal(jd_fire_event(f->ctx, u, "focus", NULL, 0, NULL), 1);
    EXPECT(f, "document.activeElement.id", "u");
    EXPECT(f, "document.activeElement.blur(); log=[]; 'x'", "x");
    (void)jd_fire_click(f->ctx, a);                       /* its own activation, not the label's */
    EXPECT(f, "log.join(' ')", "");
    (void)jd_fire_click(f->ctx, n);
    EXPECT(f, "document.getElementById('c').checked+' '+log.join(' ')", "true focusc clickc changec");
    EXPECT(f, "document.getElementById('l').addEventListener('click',function(e){ e.preventDefault(); }); log=[]; 'x'", "x");
    assert_int_equal(jd_fire_click(f->ctx, b), 0);
    EXPECT(f, "log.join(' ')", "");
}

/* GlobalEventHandlers (HTML 8.1.8.2) live on Document and Window too, as in Firefox. React decides
 * whether the browser has an `input` event with `'oninput' in document`; without it React used its
 * old IE polyfill, no onChange ever fired and every controlled field stayed empty (Facebook login).
 * Desktop Firefox exposes no touch handlers: sites read them as "this is a phone". */
static void test_global_event_handlers_on_document_and_window(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "['oninput' in document,'onclick' in document,'onkeydown' in document,'onchange' in document,"
              "'oninput' in window,'onclick' in window,'onresize' in window,'onscroll' in document,"
              "'ontouchstart' in document,'ontouchstart' in window,document.oninput,window.onclick].join(',')",
              "true,true,true,true,true,true,true,true,false,false,,");
    const char *src =
        "var i = document.getElementsByTagName('input')[0]; window.__seen = '';"
        "document.oninput = function(e){ __seen += 'd:' + e.target.name + ';'; };"
        "window.oninput = function(e){ __seen += 'w;'; };"
        "i._h;";
    js_result r;
    assert_int_equal(js_eval(f->ctx, src, strlen(src), &r), JS_OK);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_equal(jd_fire_event(f->ctx, h, "input", NULL, 0, "x"), 1);
    EXPECT(f, "__seen", "d:q;w;");
    EXPECT(f, "document.oninput = null; window.oninput = null; __seen = '';"
              "String(document.oninput)+String(window.oninput)", "nullnull");
}

static void test_event_prevent_default_suppresses(void **state) {
    (void)state;
    fixture *f = (fixture *)*state;

    const char *src =
        "var i = document.getElementsByTagName('input')[0];"
        "i.addEventListener('keydown', function(e){ e.preventDefault(); });"
        "i._h;";
    js_result r;
    assert_int_equal(js_eval(f->ctx, src, strlen(src), &r), JS_OK);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_not_equal(h, DOM_NODE_NONE);

    assert_int_equal(jd_fire_event(f->ctx, h, "keydown", "Enter", 13, NULL), 0);
}

static void test_event_no_handler_allows_default(void **state) {
    (void)state;
    fixture *f = (fixture *)*state;

    assert_int_equal(jd_fire_event(f->ctx, (dom_node_id)1, "keydown", "x", 88, NULL), 1);
}

static void test_event_null_args(void **state) {
    (void)state;
    fixture *f = (fixture *)*state;

    assert_int_equal(jd_fire_event(NULL, (dom_node_id)1, "keydown", "x", 88, NULL), 1);
    assert_int_equal(jd_fire_event(f->ctx, DOM_NODE_NONE, "keydown", "x", 88, NULL), 1);
    assert_int_equal(jd_fire_event(f->ctx, (dom_node_id)1, NULL, "x", 88, NULL), 1);
}

/* --- focus/blur/scroll events (Phase 1.3 dispatcher) --- */

/* Registers a focus listener via addEventListener and fires it. */
static void test_focus_add_event_listener_fires(void **state) {
    fixture *f = (fixture *)*state;
    const char *src =
        "var i = document.getElementsByTagName('input')[0];"
        "i.addEventListener('focus', function(e){"
        "  i.value = 'focused';"
        "}); i._h;";
    js_result r;
    assert_int_equal(js_eval(f->ctx, src, strlen(src), &r), JS_OK);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_not_equal(h, DOM_NODE_NONE);
    assert_int_not_equal(jd_fire_event(f->ctx, h, "focus", NULL, 0, NULL), 0);
    EXPECT(f, "document.getElementsByTagName('input')[0].value", "focused");
}

/* Registers an onblur handler via property setter and fires it. */
static void test_blur_onblur_fires(void **state) {
    fixture *f = (fixture *)*state;
    const char *src =
        "var i = document.getElementsByTagName('input')[0];"
        "i.onblur = function(e){ i.value = 'lost'; };"
        "i._h;";
    js_result r;
    assert_int_equal(js_eval(f->ctx, src, strlen(src), &r), JS_OK);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_not_equal(h, DOM_NODE_NONE);
    /* Only the focused element can lose focus. */
    assert_int_not_equal(jd_fire_event(f->ctx, h, "blur", NULL, 0, NULL), 0);
    EXPECT(f, "document.getElementsByTagName('input')[0].value", "");
    assert_int_not_equal(jd_fire_event(f->ctx, h, "focus", NULL, 0, NULL), 0);
    assert_int_not_equal(jd_fire_event(f->ctx, h, "blur", NULL, 0, NULL), 0);
    EXPECT(f, "document.getElementsByTagName('input')[0].value", "lost");
}

/* Registers a scroll listener via addEventListener and fires it. */
static void test_scroll_add_event_listener_fires(void **state) {
    fixture *f = (fixture *)*state;
    const char *src =
        "var p = document.getElementById('main');"
        "p.addEventListener('scroll', function(e){"
        "  p.textContent = 'scrolled';"
        "}); p._h;";
    js_result r;
    assert_int_equal(js_eval(f->ctx, src, strlen(src), &r), JS_OK);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_not_equal(h, DOM_NODE_NONE);
    assert_int_not_equal(jd_fire_event(f->ctx, h, "scroll", NULL, 0, NULL), 0);
    EXPECT(f, "document.getElementById('main').textContent", "scrolled");
}

/* Registers an onscroll handler via property setter and fires it. */
static void test_scroll_onscroll_fires(void **state) {
    fixture *f = (fixture *)*state;
    const char *src =
        "var p = document.getElementById('main');"
        "p.onscroll = function(e){ p.textContent = 's'; };"
        "p._h;";
    js_result r;
    assert_int_equal(js_eval(f->ctx, src, strlen(src), &r), JS_OK);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_not_equal(h, DOM_NODE_NONE);
    assert_int_not_equal(jd_fire_event(f->ctx, h, "scroll", NULL, 0, NULL), 0);
    EXPECT(f, "document.getElementById('main').textContent", "s");
}

/* preventDefault on focus/blur/scroll. */
static void test_focus_blur_scroll_prevent_default(void **state) {
    fixture *f = (fixture *)*state;
    const char *src =
        "var i = document.getElementsByTagName('input')[0];"
        "i.addEventListener('focus', function(e){ e.preventDefault(); });"
        "i.addEventListener('blur', function(e){ e.preventDefault(); });"
        "i._h;";
    js_result r;
    assert_int_equal(js_eval(f->ctx, src, strlen(src), &r), JS_OK);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_not_equal(h, DOM_NODE_NONE);
    /* Neither focus nor blur is cancelable (UI Events 5.2.1). */
    assert_int_equal(jd_fire_event(f->ctx, h, "focus", NULL, 0, NULL), 1);
    assert_int_equal(jd_fire_event(f->ctx, h, "blur", NULL, 0, NULL), 1);

    /* scroll on a different element that has a scroll handler. */
    const char *src2 =
        "var p = document.getElementById('main');"
        "p.addEventListener('scroll', function(e){ e.preventDefault(); });"
        "p._h;";
    assert_int_equal(js_eval(f->ctx, src2, strlen(src2), &r), JS_OK);
    dom_node_id h2 = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_not_equal(h2, DOM_NODE_NONE);
    assert_int_equal(jd_fire_event(f->ctx, h2, "scroll", NULL, 0, NULL), 0);
}

/* No handler = default action allowed. */
static void test_focus_blur_scroll_no_handler_allows_default(void **state) {
    fixture *f = (fixture *)*state;
    assert_int_equal(jd_fire_event(f->ctx, (dom_node_id)1, "focus", NULL, 0, NULL), 1);
    assert_int_equal(jd_fire_event(f->ctx, (dom_node_id)1, "blur", NULL, 0, NULL), 1);
    assert_int_equal(jd_fire_event(f->ctx, (dom_node_id)1, "scroll", NULL, 0, NULL), 1);
}

/* Null args. */
static void test_focus_blur_scroll_null_args(void **state) {
    fixture *f = (fixture *)*state;
    assert_int_equal(jd_fire_event(NULL, (dom_node_id)1, "focus", NULL, 0, NULL), 1);
    assert_int_equal(jd_fire_event(f->ctx, DOM_NODE_NONE, "focus", NULL, 0, NULL), 1);
    assert_int_equal(jd_fire_event(f->ctx, (dom_node_id)1, NULL, NULL, 0, NULL), 1);
}

/* --- mouse events (Phase 1.2 dispatcher) --- */

/* Registers a mouseover listener via addEventListener and fires it. */
static void test_mouse_add_event_listener_fires(void **state) {
    fixture *f = (fixture *)*state;
    const char *src =
        "var p = document.getElementById('main');"
        "p.addEventListener('mouseover', function(e){"
        "  p.textContent = 'over';"
        "}); p._h;";
    js_result r;
    assert_int_equal(js_eval(f->ctx, src, strlen(src), &r), JS_OK);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_not_equal(h, DOM_NODE_NONE);
    assert_int_not_equal(jd_fire_mouse_event(f->ctx, h, "mouseover", 100, 200, 0), 0);
    EXPECT(f, "document.getElementById('main').textContent", "over");
}

/* Registers an onmouseout handler via property setter and fires it. */
static void test_mouse_onmouseout_fires(void **state) {
    fixture *f = (fixture *)*state;
    const char *src =
        "var p = document.getElementById('main');"
        "p.onmouseout = function(e){ p.textContent = 'out'; };"
        "p._h;";
    js_result r;
    assert_int_equal(js_eval(f->ctx, src, strlen(src), &r), JS_OK);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_not_equal(h, DOM_NODE_NONE);
    assert_int_not_equal(jd_fire_mouse_event(f->ctx, h, "mouseout", 150, 250, -1), 0);
    EXPECT(f, "document.getElementById('main').textContent", "out");
}

/* Fires a mousemove event with coordinates and verifies the handler sees them. */
static void test_mouse_mousemove_sees_coords(void **state) {
    fixture *f = (fixture *)*state;
    const char *src =
        "var p = document.getElementById('main');"
        "p.addEventListener('mousemove', function(e){"
        "  p.textContent = e.clientX + ',' + e.clientY;"
        "}); p._h;";
    js_result r;
    assert_int_equal(js_eval(f->ctx, src, strlen(src), &r), JS_OK);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_not_equal(h, DOM_NODE_NONE);
    assert_int_not_equal(jd_fire_mouse_event(f->ctx, h, "mousemove", 42, 73, 0), 0);
    EXPECT(f, "document.getElementById('main').textContent", "42,73");
}

/* The right button: which one it is, what is down, and no click (UI Events 3.5). */
static void test_mouse_right_button(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var p=document.getElementById('main'), rb='';"
              "['mousedown','contextmenu','mouseup','auxclick','click','dblclick'].forEach(function(t){"
              " p.addEventListener(t,function(e){ rb+=t+e.button+'/'+e.buttons+' '; if(t==='contextmenu') e.preventDefault(); }); }); 1", "1");
    js_result r;
    assert_int_equal(js_eval(f->ctx, "p._h", 4, &r), JS_OK);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_not_equal(jd_fire_mouse_event(f->ctx, h, "pointerdown,mousedown", 1, 1, 2), 0);
    assert_int_equal(jd_fire_mouse_event(f->ctx, h, "contextmenu", 1, 1, 2), 0);
    (void)jd_fire_mouse_event(f->ctx, h, "pointerup,mouseup,auxclick", 1, 1, 2);
    EXPECT(f, "rb", "mousedown2/2 contextmenu2/2 mouseup2/0 auxclick2/0 ");
    (void)jd_fire_mouse_event(f->ctx, h, "dblclick", 1, 1, 0);
    EXPECT(f, "rb.slice(-13)", " dblclick0/0 ");
}

/* Fires on multiple mouse event types and verifies each triggers separately. */
static void test_mouse_multi_event_fires(void **state) {
    fixture *f = (fixture *)*state;
    const char *src =
        "var p = document.getElementById('main');"
        "var n = 0;"
        "p.addEventListener('mouseover', function(e){ n += 1; });"
        "p.addEventListener('mouseout', function(e){ n += 10; });"
        "p.addEventListener('mousemove', function(e){ n += 100; });"
        "p.addEventListener('mouseenter', function(e){ n += 1000; });"
        "p.addEventListener('mouseleave', function(e){ n += 10000; });"
        "p.addEventListener('wheel', function(e){ n += 100000; });"
        "p._h;";
    js_result r;
    assert_int_equal(js_eval(f->ctx, src, strlen(src), &r), JS_OK);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_not_equal(h, DOM_NODE_NONE);

    /* fire events and check n via EXPECT */
    (void)jd_fire_mouse_event(f->ctx, h, "mouseover", 0, 0, 0);
    EXPECT(f, "n", "1");
    (void)jd_fire_mouse_event(f->ctx, h, "mouseout", 0, 0, 0);
    EXPECT(f, "n", "11");
    (void)jd_fire_mouse_event(f->ctx, h, "mousemove", 0, 0, 0);
    EXPECT(f, "n", "111");
    (void)jd_fire_mouse_event(f->ctx, h, "mouseenter", 0, 0, 0);
    EXPECT(f, "n", "1111");
    (void)jd_fire_mouse_event(f->ctx, h, "mouseleave", 0, 0, 0);
    EXPECT(f, "n", "11111");
    (void)jd_fire_mouse_event(f->ctx, h, "wheel", 0, 0, -1);
    EXPECT(f, "n", "111111");
}

/* preventDefault on a mouse event suppresses the default action. */
static void test_mouse_prevent_default_suppresses(void **state) {
    fixture *f = (fixture *)*state;
    const char *src =
        "var p = document.getElementById('main');"
        "p.addEventListener('mousedown', function(e){ e.preventDefault(); });"
        "p._h;";
    js_result r;
    assert_int_equal(js_eval(f->ctx, src, strlen(src), &r), JS_OK);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_not_equal(h, DOM_NODE_NONE);
    int def = jd_fire_mouse_event(f->ctx, h, "mousedown", 10, 20, 0);
    assert_int_equal(def, 0);
}

/* No handler = default action allowed. */
static void test_mouse_no_handler_allows_default(void **state) {
    fixture *f = (fixture *)*state;
    int def = jd_fire_mouse_event(f->ctx, (dom_node_id)1, "mouseover", 5, 10, 0);
    assert_int_equal(def, 1);
}

/* Null arguments are fail-open. */
static void test_mouse_null_args(void **state) {
    fixture *f = (fixture *)*state;
    assert_int_equal(jd_fire_mouse_event(NULL, (dom_node_id)1, "mouseover", 0, 0, 0), 1);
    assert_int_equal(jd_fire_mouse_event(f->ctx, DOM_NODE_NONE, "mouseover", 0, 0, 0), 1);
    assert_int_equal(jd_fire_mouse_event(f->ctx, (dom_node_id)1, NULL, 0, 0, 0), 1);
}

/* --- click events (Stage 4 dispatcher) --- */

static void test_click_install_null_args(void **state) {
    (void)state;
    assert_int_equal(jd_install_events(NULL, NULL), JD_ERR_NULL_ARG);
}

/* Registers a click listener on a paragraph and fires it from native code. */
static void test_click_add_event_listener_fires(void **state) {
    (void)state;
    fixture *f = (fixture *)*state;
    jd_click_state *cs = jd_click_state_new();
    assert_non_null(cs);
    assert_int_equal(jd_install_events(f->ctx, cs), JD_OK);

    const char *src =
        "var p = document.getElementsByTagName('p')[0];"
        "p.addEventListener('click', function(e){ p.textContent = 'clicked'; });"
        "p._h;";
    js_result r;
    assert_int_equal(js_eval(f->ctx, src, strlen(src), &r), JS_OK);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_not_equal(h, DOM_NODE_NONE);

    assert_int_equal(jd_fire_click(f->ctx, h), 1); /* default action allowed */
    EXPECT(f, "document.getElementsByTagName('p')[0].textContent", "clicked");

    jd_click_state_free(cs);
}

/* onclick property also registers a handler. */
static void test_click_onclick_fires(void **state) {
    (void)state;
    fixture *f = (fixture *)*state;
    jd_click_state *cs = jd_click_state_new();
    assert_non_null(cs);
    assert_int_equal(jd_install_events(f->ctx, cs), JD_OK);

    const char *src =
        "var b = document.getElementById('go');"
        "b.onclick = function(e){ b.textContent = 'fired'; };"
        "b._h;";
    js_result r;
    assert_int_equal(js_eval(f->ctx, src, strlen(src), &r), JS_OK);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_not_equal(h, DOM_NODE_NONE);

    assert_int_equal(jd_fire_click(f->ctx, h), 1);
    EXPECT(f, "document.getElementById('go').textContent", "fired");

    jd_click_state_free(cs);
}

/* preventDefault() stops the default action. */
static void test_click_prevent_default(void **state) {
    (void)state;
    fixture *f = (fixture *)*state;
    jd_click_state *cs = jd_click_state_new();
    assert_non_null(cs);
    assert_int_equal(jd_install_events(f->ctx, cs), JD_OK);

    const char *src =
        "var b = document.getElementById('go');"
        "b.onclick = function(e){ e.preventDefault(); b.textContent = 'prevented'; };"
        "b._h;";
    js_result r;
    assert_int_equal(js_eval(f->ctx, src, strlen(src), &r), JS_OK);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);

    assert_int_equal(jd_fire_click(f->ctx, h), 0); /* default action cancelled */
    EXPECT(f, "document.getElementById('go').textContent", "prevented");

    jd_click_state_free(cs);
}

/* No handler registered => default action allowed, no mutation. */
static void test_click_no_handler_allows_default(void **state) {
    (void)state;
    fixture *f = (fixture *)*state;
    jd_click_state *cs = jd_click_state_new();
    assert_non_null(cs);
    assert_int_equal(jd_install_events(f->ctx, cs), JD_OK);

    assert_int_equal(jd_fire_click(f->ctx, 9999), 1);
    jd_click_state_free(cs);
}

/* --- submit events --- */

/* Registers a submit listener via addEventListener and fires it. */
static void test_submit_add_event_listener_fires(void **state) {
    (void)state;
    fixture *f = (fixture *)*state;

    const char *src =
        "var fm = document.getElementById('frm');"
        "fm.addEventListener('submit', function(e){ fm._submitted = true; });"
        "fm._h;";
    js_result r;
    assert_int_equal(js_eval(f->ctx, src, strlen(src), &r), JS_OK);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_not_equal(h, DOM_NODE_NONE);

    assert_int_equal(jd_fire_submit(f->ctx, h), 1); /* default action allowed */
    EXPECT(f, "document.getElementById('frm')._submitted", "true");
}

/* onsubmit property also registers a handler. */
static void test_submit_onsubmit_fires(void **state) {
    (void)state;
    fixture *f = (fixture *)*state;

    const char *src =
        "var fm = document.getElementById('frm');"
        "fm.onsubmit = function(e){ fm._submitted = true; };"
        "fm._h;";
    js_result r;
    assert_int_equal(js_eval(f->ctx, src, strlen(src), &r), JS_OK);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_not_equal(h, DOM_NODE_NONE);

    assert_int_equal(jd_fire_submit(f->ctx, h), 1);
    EXPECT(f, "document.getElementById('frm')._submitted", "true");
}

/* preventDefault() stops the default action. */
static void test_submit_prevent_default(void **state) {
    (void)state;
    fixture *f = (fixture *)*state;

    const char *src =
        "var fm = document.getElementById('frm');"
        "fm.onsubmit = function(e){ e.preventDefault(); fm._prevented = true; };"
        "fm._h;";
    js_result r;
    assert_int_equal(js_eval(f->ctx, src, strlen(src), &r), JS_OK);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_not_equal(h, DOM_NODE_NONE);

    assert_int_equal(jd_fire_submit(f->ctx, h), 0); /* default action cancelled */
    EXPECT(f, "document.getElementById('frm')._prevented", "true");
}

/* No handler registered => default action proceeds. */
static void test_submit_no_handler_allows_default(void **state) {
    (void)state;
    fixture *f = (fixture *)*state;

    assert_int_equal(jd_fire_submit(f->ctx, 9999), 1);
}

/* --- event propagation (spec/js_dom.md §7d) --- */

/* Runs src (which must end with an expression yielding a node handle) and returns it. */
static dom_node_id handle_after(fixture *f, const char *src) {
    js_result r;
    assert_int_equal(run(f, src, &r), JS_OK);
    assert_non_null(r.value);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_not_equal(h, DOM_NODE_NONE);
    return h;
}

/* A click on #go bubbles to its ancestor #main with target/currentTarget set. */
static void test_event_click_bubbles_to_ancestor(void **state) {
    fixture *f = (fixture *)*state;
    dom_node_id h = handle_after(f,
        "var L=[]; var m=document.getElementById('main'), g=document.getElementById('go');"
        "m.addEventListener('click', function(e){"
        "  L.push((e.target===g)+'/'+(e.currentTarget===m)+'/'+e.eventPhase); });"
        "g._h;");
    assert_int_equal(jd_fire_click(f->ctx, h), 1);
    EXPECT(f, "L.join(',')", "true/true/3");
}

/* Capture on document, then target, then bubble on #main, then window bubble. */
static void test_event_capture_target_bubble_order(void **state) {
    fixture *f = (fixture *)*state;
    dom_node_id h = handle_after(f,
        "var L=[]; var m=document.getElementById('main'), g=document.getElementById('go');"
        "window.addEventListener('click', function(){ L.push('wbub'); });"
        "m.addEventListener('click', function(){ L.push('bub'); });"
        "g.addEventListener('click', function(){ L.push('tgt'); });"
        "document.addEventListener('click', function(){ L.push('cap'); }, true);"
        "g._h;");
    assert_int_equal(jd_fire_click(f->ctx, h), 1);
    EXPECT(f, "L.join(',')", "cap,tgt,bub,wbub");
}

/* stopPropagation at the target keeps the ancestor from hearing it. */
static void test_event_stop_propagation(void **state) {
    fixture *f = (fixture *)*state;
    dom_node_id h = handle_after(f,
        "var L=[]; var m=document.getElementById('main'), g=document.getElementById('go');"
        "m.addEventListener('click', function(){ L.push('bub'); });"
        "g.addEventListener('click', function(e){ L.push('a'); e.stopPropagation(); });"
        "g.addEventListener('click', function(){ L.push('b'); });"
        "g._h;");
    assert_int_equal(jd_fire_click(f->ctx, h), 1);
    EXPECT(f, "L.join(',')", "a,b");
}

/* stopImmediatePropagation also skips the remaining listeners on the same node. */
static void test_event_stop_immediate_propagation(void **state) {
    fixture *f = (fixture *)*state;
    dom_node_id h = handle_after(f,
        "var L=[]; var g=document.getElementById('go');"
        "g.addEventListener('click', function(e){ L.push('a'); e.stopImmediatePropagation(); });"
        "g.addEventListener('click', function(){ L.push('b'); });"
        "g._h;");
    assert_int_equal(jd_fire_click(f->ctx, h), 1);
    EXPECT(f, "L.join(',')", "a");
}

/* Several click listeners on one node all run (the old registry kept only the last). */
static void test_event_multiple_click_listeners(void **state) {
    fixture *f = (fixture *)*state;
    dom_node_id h = handle_after(f,
        "var L=[]; var g=document.getElementById('go');"
        "var fa=function(){ L.push('a'); };"
        "g.addEventListener('click', fa); g.addEventListener('click', fa);"
        "g.addEventListener('click', function(){ L.push('b'); });"
        "g._h;");
    assert_int_equal(jd_fire_click(f->ctx, h), 1);
    EXPECT(f, "L.join(',')", "a,b");
}

/* removeEventListener removes exactly the (type, fn, capture) triple. */
static void test_event_remove_listener(void **state) {
    fixture *f = (fixture *)*state;
    dom_node_id h = handle_after(f,
        "var L=[]; var g=document.getElementById('go');"
        "var fa=function(){ L.push('a'); }, fb=function(){ L.push('b'); };"
        "g.addEventListener('click', fa); g.addEventListener('click', fb);"
        "g.addEventListener('click', fb, true);"
        "g.removeEventListener('click', fa); g.removeEventListener('click', fb, true);"
        "g._h;");
    assert_int_equal(jd_fire_click(f->ctx, h), 1);
    EXPECT(f, "L.join(',')", "b");
}

/* {once:true} fires a single time. */
static void test_event_once(void **state) {
    fixture *f = (fixture *)*state;
    dom_node_id h = handle_after(f,
        "var L=[]; var g=document.getElementById('go');"
        "g.addEventListener('click', function(){ L.push('x'); }, {once:true});"
        "g._h;");
    assert_int_equal(jd_fire_click(f->ctx, h), 1);
    assert_int_equal(jd_fire_click(f->ctx, h), 1);
    EXPECT(f, "L.join(',')", "x");
}

/* preventDefault in a DELEGATED listener (document) cancels the default action. */
static void test_event_delegated_prevent_default(void **state) {
    fixture *f = (fixture *)*state;
    dom_node_id h = handle_after(f,
        "document.addEventListener('click', function(e){"
        "  if (e.target.id==='go') e.preventDefault(); });"
        "document.getElementById('go')._h;");
    assert_int_equal(jd_fire_click(f->ctx, h), 0);
}

/* Submit bubbles to document (delegated form handling). */
static void test_event_submit_bubbles_to_document(void **state) {
    fixture *f = (fixture *)*state;
    dom_node_id h = handle_after(f,
        "var L=[]; document.addEventListener('submit', function(e){"
        "  L.push(e.target.id); e.preventDefault(); });"
        "document.getElementById('frm')._h;");
    assert_int_equal(jd_fire_submit(f->ctx, h), 0);
    EXPECT(f, "L.join(',')", "frm");
}

/* keydown from the engine bubbles with its key data; isTrusted; timeStamp is the page clock's
 * time of the event (DOM 2.2), never a constant: keystrokes all stamped 0 read as a bot. */
static void test_event_keydown_bubbles_with_data(void **state) {
    fixture *f = (fixture *)*state;
    dom_node_id h = handle_after(f,
        "var L=[]; Object.defineProperty(window,'performance',{value:{now:function(){ return 1234.5; }},configurable:true});"
        "document.getElementById('main').addEventListener('keydown', function(e){"
        "  L.push(e.key+'/'+e.keyCode+'/'+e.isTrusted+'/'+e.timeStamp); });"
        "document.getElementById('go')._h;");
    assert_int_equal(jd_fire_event(f->ctx, h, "keydown", "Enter", 13, NULL), 1);
    EXPECT(f, "L.join(',')", "Enter/13/true/1234.5");
    EXPECT(f, "new Event('x').timeStamp", "1234.5");
}

/* focus does not bubble, but an ancestor capture listener still sees it. */
static void test_event_focus_does_not_bubble(void **state) {
    fixture *f = (fixture *)*state;
    dom_node_id h = handle_after(f,
        "var L=[]; var m=document.getElementById('main');"
        "m.addEventListener('focus', function(){ L.push('bub'); });"
        "m.addEventListener('focus', function(){ L.push('cap'); }, true);"
        "document.getElementById('go')._h;");
    assert_int_equal(jd_fire_event(f->ctx, h, "focus", NULL, 0, NULL), 1);
    EXPECT(f, "L.join(',')", "cap");
}

/* The onclick slot keeps its position and is replaced (not appended) on re-set. */
static void test_event_handler_property_slot(void **state) {
    fixture *f = (fixture *)*state;
    dom_node_id h = handle_after(f,
        "var L=[]; var g=document.getElementById('go');"
        "g.onclick=function(){ L.push('on1'); };"
        "g.addEventListener('click', function(){ L.push('ael'); });"
        "g.onclick=function(){ L.push('on2'); };"
        "g._h;");
    assert_int_equal(jd_fire_click(f->ctx, h), 1);
    EXPECT(f, "L.join(',')", "on2,ael");
    EXPECT(f, "typeof document.getElementById('go').onclick", "function");
}

/* Script-created events dispatch through the same path; CustomEvent carries detail. */
static void test_event_script_dispatch_custom_event(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f,
        "var L=[]; var m=document.getElementById('main'), g=document.getElementById('go');"
        "m.addEventListener('ping', function(e){ L.push('m'+e.detail+e.isTrusted); });"
        "g.addEventListener('ping', function(e){ L.push('g'+e.detail); e.preventDefault(); });"
        "var r1=g.dispatchEvent(new CustomEvent('ping',{detail:5,bubbles:true,cancelable:true}));"
        "var r2=g.dispatchEvent(new CustomEvent('ping',{detail:6}));"
        "L.join(',')+'|'+r1+'|'+r2;",
        "g5,m5false,g6|false|true");
}

/* A throwing listener does not stop the next one. */
static void test_event_listener_exception_continues(void **state) {
    fixture *f = (fixture *)*state;
    dom_node_id h = handle_after(f,
        "var L=[]; var g=document.getElementById('go');"
        "g.addEventListener('click', function(){ throw new Error('boom'); });"
        "document.addEventListener('click', function(){ L.push('doc'); });"
        "g._h;");
    assert_int_equal(jd_fire_click(f->ctx, h), 1);
    EXPECT(f, "L.join(',')", "doc");
}

/* handleEvent objects are valid listeners. */
static void test_event_handle_event_object(void **state) {
    fixture *f = (fixture *)*state;
    dom_node_id h = handle_after(f,
        "var L=[]; var o={handleEvent:function(e){ L.push(e.type); }};"
        "document.getElementById('main').addEventListener('click', o);"
        "document.getElementById('go')._h;");
    assert_int_equal(jd_fire_click(f->ctx, h), 1);
    EXPECT(f, "L.join(',')", "click");
}

/* --- layout geometry (spec/js_geom.md) --- */

static dom_node_id geom_parent(void *ctx, dom_node_id n) {
    return dom_parent((const dom_index *)ctx, n);
}

static dom_node_id js_handle(fixture *f, const char *expr) {
    js_result r;
    assert_int_equal(run(f, expr, &r), JS_OK);
    assert_non_null(r.value);
    dom_node_id h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    return h;
}

/* Without a geometry table every measurement stays zero and the viewport stays
 * normalized: the anti-fingerprinting default for every untrusted host. */
static void test_geom_absent_is_zero(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var r=document.getElementById('go').getBoundingClientRect();"
              "[r.width,r.height,r.top,document.getElementById('go').offsetHeight,"
              "innerWidth,scrollY].join(',')", "0,0,0,0,1920,0");
}

/* document.compatMode follows the doctype, and with it which element answers for the viewport. */
static void test_compat_mode(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "document.compatMode+(document.doctype?'+':'-')", "CSS1Compat+");
}

static void test_geom_installed_is_real(void **state) {
    fixture *f = (fixture *)*state;
    dom_node_id go = js_handle(f, "document.getElementById('go')._h");
    dom_node_id p1 = js_handle(f, "document.getElementsByTagName('p')[0]._h");
    jg_table t;
    jg_init(&t);
    t.scroll_y = 40; t.view_w = 1000; t.view_h = 700; t.doc_w = 1000; t.doc_h = 3000;
    assert_int_equal(jg_add(&t, go, 10, 100, 200, 50), 0);
    assert_int_equal(jg_add(&t, p1, 0, 20, 300, 20), 0);
    assert_int_equal(jg_aggregate(&t, geom_parent, f->idx), 0);
    assert_int_equal(jd_set_geometry(f->ctx, &t), JD_OK);

    EXPECT(f, "var r=document.getElementById('go').getBoundingClientRect();"
              "[r.left,r.top,r.width,r.height,r.right,r.bottom,r.x,r.y].join(',')",
              "10,60,200,50,210,110,10,60");
    EXPECT(f, "var g=document.getElementById('go');"
              "[g.offsetLeft,g.offsetTop,g.offsetWidth,g.offsetHeight,g.clientWidth,"
              "g.scrollHeight,g.getClientRects().length].join(',')",
              "10,100,200,50,200,50,1");
    /* #main has no rect of its own: it measures the union of its descendants. */
    EXPECT(f, "var m=document.getElementById('main').getBoundingClientRect();"
              "[m.left,m.top,m.width,m.height].join(',')", "0,-20,300,130");
    EXPECT(f, "[innerWidth,innerHeight,scrollX,scrollY,pageYOffset,"
              "document.documentElement.clientWidth,document.documentElement.clientHeight,"
              "document.documentElement.scrollTop,document.body.scrollHeight].join(',')",
              "1000,700,0,40,40,1000,700,40,130");
    /* An element the layout never produced (e.g. display:none) measures zero. */
    EXPECT(f, "document.getElementsByTagName('input')[0].getBoundingClientRect().width", "0");
    EXPECT(f, "JSON.stringify(document.getElementById('go').getBoundingClientRect().toJSON().height)",
              "50");

    /* Removing the table restores the untrusted default. */
    assert_int_equal(jd_set_geometry(f->ctx, NULL), JD_OK);
    EXPECT(f, "document.getElementById('go').getBoundingClientRect().width+','+innerWidth",
              "0,1920");
    jg_free(&t);
}

/* offsetParent (CSSOM View 7): null for <html>, <body>, a position:fixed box and an element with no
 * box; else the nearest positioned ancestor (a static element also stops at td/th/table), else
 * <body>. offsetLeft/offsetTop are relative to the padding edge of that ancestor, document
 * coordinates when it is <body> or null. It used to be <body> for EVERY rendered element, <body>
 * included: a `while (el) el = el.offsetParent` walk never ended, the trusted task deadline cut it,
 * and the cut skipped React's scheduler `finally`, so Facebook's login never rendered again. */
static void test_geom_offset_parent_chain(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var m=document.getElementById('main'), r=document.createElement('div');"
              "r.id='rel'; r.setAttribute('style','position:relative'); var s=document.createElement('span');"
              "s.id='inner'; r.appendChild(s); var x=document.createElement('div'); x.id='fix';"
              "x.setAttribute('style','position:fixed'); m.appendChild(r); m.appendChild(x); 0", "0");
    dom_node_id go = js_handle(f, "document.getElementById('go')._h");
    dom_node_id body = js_handle(f, "document.body._h");
    dom_node_id html = js_handle(f, "document.documentElement._h");
    dom_node_id rel = js_handle(f, "document.getElementById('rel')._h");
    dom_node_id inner = js_handle(f, "document.getElementById('inner')._h");
    dom_node_id fix = js_handle(f, "document.getElementById('fix')._h");
    jg_table t;
    jg_init(&t);
    t.view_w = 1000; t.view_h = 700; t.doc_w = 1000; t.doc_h = 3000;
    assert_int_equal(jg_add(&t, html, 0, 0, 1000, 3000), 0);
    assert_int_equal(jg_add(&t, body, 8, 8, 984, 2984), 0);
    assert_int_equal(jg_add(&t, go, 10, 100, 200, 50), 0);
    assert_int_equal(jg_add(&t, rel, 50, 200, 300, 100), 0);
    assert_int_equal(jg_add(&t, inner, 60, 230, 40, 20), 0);
    assert_int_equal(jg_add(&t, fix, 0, 0, 100, 40), 0);
    assert_int_equal(jg_aggregate(&t, geom_parent, f->idx), 0);
    assert_int_equal(jd_set_geometry(f->ctx, &t), JD_OK);

    EXPECT(f, "String(document.body.offsetParent)+','+String(document.documentElement.offsetParent)", "null,null");
    EXPECT(f, "var e=document.getElementById('inner'), n=0; while(e&&n<64){ e=e.offsetParent; n++; } n", "3");
    EXPECT(f, "document.getElementById('go').offsetParent===document.body", "true");
    EXPECT(f, "var i=document.getElementById('inner');"
              "[i.offsetParent&&i.offsetParent.id,i.offsetLeft,i.offsetTop].join(',')", "rel,10,30");
    EXPECT(f, "var g=document.getElementById('go'); g.offsetLeft+','+g.offsetTop", "10,100");
    EXPECT(f, "String(document.getElementById('fix').offsetParent)", "null");
    EXPECT(f, "String(document.getElementsByTagName('input')[0].offsetParent)", "null");
    jg_free(&t);
}

/* Freebug command-line API (spec/freebug_repl.md): $, $$, inspect, keys, values,
 * getEventListeners, monitorEvents exist ONLY after jd_install_repl_api (the REPL worker);
 * page scripts never see them, and a page's own `$` (jQuery) is never replaced. */
static void test_repl_api_is_repl_only_and_nondestructive(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "typeof $$+','+typeof inspect+','+typeof keys+','+typeof getEventListeners", "undefined,undefined,undefined,undefined");
    EXPECT(f, "globalThis.$=function(){ return 'page'; }; 0", "0");
    assert_int_equal(jd_install_repl_api(f->ctx), JD_OK);
    EXPECT(f, "$('p')", "page");
    EXPECT(f, "$$('p').length>0 && Array.isArray($$('p'))", "true");
    EXPECT(f, "keys({a:1,b:2}).join()+'|'+values({a:1,b:2}).join()", "a,b|1,2");
    EXPECT(f, "Object.keys(globalThis).indexOf('$$')", "-1");
}

/* $0 and the picks behind it (spec/fb_panes.md): one element, named by handle or by line of the tree. */
static void test_repl_picked_element(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "typeof $0+typeof pickNode+typeof pickLine", "undefinedundefinedundefined");
    assert_int_equal(jd_install_repl_api(f->ctx), JD_OK);
    EXPECT(f, "String($0)+pickedLine()", "null-1");
    char expr[FBP_EXPR_MAX], pick[96];
    EXPECT(f, "pickNode(document.getElementById('go')._h,-1,-1); $0.id", "go");
    assert_true(fbp_expr(FBP_HTML, FBP_PICKED, 2, expr, sizeof expr) > 0);
    js_result r;
    assert_int_equal(js_eval(f->ctx, expr, strlen(expr), &r), JS_OK);
    assert_non_null(r.value);
    assert_int_equal(strncmp(r.value, "<html", 5), 0);          /* the way down to it comes first */
    js_result_free(&r);
    assert_true(fbp_pick_expr(FBP_PICK_LINE, 0, 0, 0, pick, sizeof pick) > 0);
    EXPECT(f, "pickLine(0).split('\\t').length+$0.localName+pickedLine()", "3html0");
    EXPECT(f, "pickNode(document.getElementById('go')._h,-1,-1,1).split('\\t')[2]+$0.localName", "<button#go.btn>html");   /* a peek picks nothing */
    EXPECT(f, "pickNode(9999999,-1,-1)+pickLine(9999)+$0.localName", "html");
    EXPECT(f, "Object.keys(globalThis).indexOf('$0')", "-1");
}

/* rules(el) (spec/freebug_repl.md): the rules that match an element, winning first, with
 * source, specificity, media context and which declarations a stronger rule overrides.
 * External sheet text (the parent's fetched <link> bodies) arrives through jd_set_repl_css. */
/* Web-platform surface (spec/js_platform.md): the guarded globals and element methods a modern
 * page calls without feature detection. */
static void test_platform_interfaces_and_events(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var b=document.getElementById('go'), i=document.querySelector('input');"
              "[b instanceof HTMLButtonElement, b instanceof HTMLElement, i instanceof HTMLInputElement,"
              " i instanceof HTMLButtonElement, document.getElementById('main') instanceof HTMLDivElement].join()",
           "true,true,true,false,true");
    EXPECT(f, "var e=new TransitionEvent('transitionend',{propertyName:'opacity',elapsedTime:2});"
              "[e.type,e.propertyName,e.elapsedTime,String(new StorageEvent('storage').key),e instanceof TransitionEvent,e instanceof Event].join()",
           "transitionend,opacity,2,null,true,true");
    EXPECT(f, "var k=new KeyboardEvent('keydown',{key:'Enter',ctrlKey:true,bubbles:true}), m=new MouseEvent('click',{clientX:7});"
              "[k.key,k.code===''?'e':k.code,k.ctrlKey,k.getModifierState('Control'),k.bubbles,k instanceof UIEvent,"
              " m.clientX,m.pageX,m.button,m instanceof MouseEvent,new CustomEvent('c',{detail:3}).detail,Event.AT_TARGET].join()",
           "Enter,e,true,true,true,true,7,7,0,true,3,2");
    EXPECT(f, "var seen=[]; var b=document.getElementById('go');"
              "b.addEventListener('click',function(e){ seen.push((e instanceof Event)+':'+e.type); });"
              "b.dispatchEvent(new MouseEvent('click',{bubbles:true})); b.dispatchEvent(new Event('click')); seen.join()",
           "true:click,true:click");
    EXPECT(f, "var c=new AbortController(); c.abort('why'); var any=AbortSignal.any([new AbortController().signal,c.signal]);"
              "any.aborted+','+any.reason", "true,why");
    EXPECT(f, "typeof AbortSignal.timeout(50)+','+typeof reportError+','+typeof scheduler.postTask+','+visualViewport.scale",
           "object,function,function,1");
}

static void test_platform_points_permissions_document(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var p=new DOMPoint(1,2); p.x=5; [JSON.stringify(p),p instanceof DOMPointReadOnly,Object.keys(p).length,DOMPoint.fromPoint({y:3}).y,new DOMPointReadOnly().w].join()",
              "{\"x\":5,\"y\":2,\"z\":0,\"w\":1},true,0,3,1");
    EXPECT(f, "var q=new DOMPoint(1,2).matrixTransform(new DOMMatrix([2,0,0,2,10,20])); q.x+','+q.y", "12,24");
    EXPECT(f, "document.bgColor='red'; document.body.getAttribute('bgcolor')+typeof document.moveBefore", "redfunction");
    EXPECT(f, "var o=document.implementation.createHTMLDocument('x'); o.replaceChildren(); [o.childNodes.length,document.body!==null].join()", "0,true");
    /* a document of the page's own is a tree of its own: none of this may land in the live one */
    EXPECT(f, "var n=document.documentElement.childNodes.length, h=o.createElement('html'), b=o.createElement('body'); h.appendChild(b); o.appendChild(h); b.id='zz';"
              "var e; try{ o.appendChild(o.createElement('p')); }catch(x){ e=x.name; }"
              "[o.documentElement===h,o.body===b,o.querySelector('#zz')===b,document.querySelector('#zz'),document.documentElement.childNodes.length===n,e].join()",
              "true,true,true,,true,HierarchyRequestError");
    EXPECT(f, "o.removeChild(h)===h&&o.documentElement===null&&document.documentElement!==null", "true");
}

static void test_platform_dommatrix_and_imagedata(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "new DOMMatrix().translate(10,20).scale(2).toString()", "matrix(2, 0, 0, 2, 10, 20)");
    EXPECT(f, "var m=new DOMMatrix('matrix(2,0,0,2,10,20)'), p=m.inverse().transformPoint(new DOMPoint(14,24));"
              "p.x+','+p.y+','+m.is2D+','+new DOMMatrix().isIdentity", "2,2,true,true");
    EXPECT(f, "var im=new ImageData(2,3); im.width+','+im.height+','+im.data.length", "2,3,24");
    EXPECT(f, "var t=0; try{ new ImageData(0,5); }catch(e){ t=e.name; } t", "IndexSizeError");
}

/* el.click() (HTML 6.4.4): a synthetic, untrusted, bubbling, cancelable click plus the
 * activation behaviour of the element -- it used to be an empty function. */
static void test_platform_click_method(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var b=document.createElement('button'); document.body.appendChild(b); var log=[];"
              "document.body.addEventListener('click',function(e){ log.push(e.type,e.target===b,e.isTrusted,e.bubbles,e.cancelable,e instanceof MouseEvent); });"
              "b.click(); log.join()", "click,true,false,true,true,true");
    EXPECT(f, "var n=0; b.onclick=function(){ n++; }; b.click(); b.click(); n", "2");
    /* A disabled control does nothing. */
    EXPECT(f, "b.setAttribute('disabled',''); b.click(); n", "2");
    /* Checkbox: toggles, then input + change; preventDefault undoes the toggle. */
    EXPECT(f, "var c=document.createElement('input'); c.setAttribute('type','checkbox'); document.body.appendChild(c);"
              "var ev=[]; c.addEventListener('input',function(){ ev.push('input:'+c.checked); });"
              "c.addEventListener('change',function(){ ev.push('change:'+c.checked); });"
              "c.click(); ev.join()+'|'+c.checked", "input:true,change:true|true");
    EXPECT(f, "c.addEventListener('click',function(e){ e.preventDefault(); }); c.click(); c.checked", "true");
    /* Radio: checking one clears its group. */
    EXPECT(f, "function radio(){ var r=document.createElement('input'); r.setAttribute('type','radio');"
              " r.setAttribute('name','grp'); document.body.appendChild(r); return r; }"
              "var r1=radio(), r2=radio(); r1.click(); r2.click(); r1.checked+','+r2.checked", "false,true");
    /* A label forwards to its control. */
    EXPECT(f, "var l=document.createElement('label'); var k=document.createElement('input'); k.setAttribute('type','checkbox');"
              "l.appendChild(k); document.body.appendChild(l); l.click(); k.checked", "true");
    /* A submit button submits its form (through the cancelable submit event). */
    EXPECT(f, "var fm=document.createElement('form'); var sb=document.createElement('button'); fm.appendChild(sb);"
              "document.body.appendChild(fm); var s=0; fm.addEventListener('submit',function(e){ s++; e.preventDefault(); });"
              "sb.click(); s", "1");
    EXPECT(f, "Function.prototype.toString.call(HTMLElement.prototype.click).indexOf('click')>=0", "true");
}

/* Cancelling a timer works from anywhere -- including from the timer's own callback and for a
 * timer that is due in the same round (HTML 8.6: clearing removes it from the active list). */
static void test_timers_cancel_while_firing(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var n=0; var iv=setInterval(function(){ n++; if(n===3) clearInterval(iv); },20);"
              "for(var i=0;i<10;i++) __tickTimers(20); n", "3");
    EXPECT(f, "var fr=0; setTimeout(function(){ fr++; },0.4); setTimeout(function(){ fr+=10; },'20'); __tickTimers(0);"
              "var r=fr; __tickTimers(19); r+=','+fr; __tickTimers(1); r+','+fr", "1,1,11");
    EXPECT(f, "var log=[]; var b; var a=setTimeout(function(){ log.push('a'); clearTimeout(b); },10);"
              "b=setTimeout(function(){ log.push('b'); },10); __tickTimers(10); __tickTimers(10); log.join()", "a");
    EXPECT(f, "var m=0; var t=setTimeout(function(){ m++; },10); clearTimeout(t); __tickTimers(50); m", "0");
    /* Extra arguments reach the callback (setTimeout(fn, ms, ...args)). */
    EXPECT(f, "var got=''; setTimeout(function(x,y){ got=x+y; },5,'p','q'); __tickTimers(5); got", "pq");
    EXPECT(f, "var c=0; var i2=setInterval(function(k){ c+=k; if(c>=6) clearInterval(i2); },16,2);"
              "for(var i=0;i<8;i++) __tickTimers(16); c", "6");
}

/* HTML 8.1.7.3: the promise jobs of a task run before the next task, and those of a listener the user's
 * action called before the next listener; a dispatchEvent of the page's own stays synchronous. */
static void test_microtasks_run_between_tasks(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "globalThis.o=[]; setTimeout(function(){ Promise.resolve().then(function(){ o.push('m1'); }); o.push('t1'); },0);"
              "setTimeout(function(){ o.push('t2'); },0); __tickTimers(0); o.join()", "t1,m1,t2");
    EXPECT(f, "o=[]; document.addEventListener('DOMContentLoaded',function(){ Promise.resolve().then(function(){ o.push('m'); }); });"
              "window.addEventListener('load',function(){ o.push('l'); }); __fireDeferred(); o.join()", "m,l");
    EXPECT(f, "o=[]; globalThis.bt=document.createElement('button'); document.body.appendChild(bt);"
              "['a','b'].forEach(function(k){ bt.addEventListener('click',function(){ o.push(k); Promise.resolve().then(function(){ o.push('m'+k); }); }); });"
              "__topEvent(bt._h,'click',{}); o.join()", "a,ma,b,mb");
    EXPECT(f, "o=[]; bt.dispatchEvent(new Event('click')); o.push('end'); o.join()", "a,b,end");
}

static void test_platform_form_controls(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var i=document.querySelector('input'); i.value='hello'; i.setSelectionRange(1,3);"
              "[i.selectionStart,i.selectionEnd,i.selectionDirection].join()", "1,3,none");
    EXPECT(f, "i.select(); i.selectionStart+','+i.selectionEnd", "0,5");
    EXPECT(f, "i.required=true; i.value=''; var n=0; i.addEventListener('invalid',function(){ n++; });"
              "[i.checkValidity(), i.validity.valueMissing, n, document.getElementById('frm').checkValidity()].join()",
           "false,true,1,false");
    EXPECT(f, "i.value='x'; i.setCustomValidity('nope'); [i.validity.customError,i.validationMessage,i.checkValidity()].join()",
           "true,nope,false");
    EXPECT(f, "i.setCustomValidity(''); var s=0; var fm=document.getElementById('frm');"
              "fm.addEventListener('submit',function(e){ s++; e.preventDefault(); }); fm.requestSubmit(); s", "1");
    EXPECT(f, "var e=document.createElement('input'); e.setAttribute('type','email'); e.value='nope';"
              "var a=e.validity.typeMismatch; e.value='a@b.c'; a+','+e.validity.typeMismatch", "true,false");
}

/* HTML 4.10.11: a <textarea>'s value is its child text (the default value) until a script or the
 * user writes .value. reCAPTCHA writes its token as the textarea's TEXT; reading "" lost the
 * token on every submission (the demo answered "Please verify that you are not a robot"). */
static void test_textarea_value_is_child_text_until_set(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var t=document.createElement('textarea'); t.name='g'; t.textContent='T1';"
              "var a=t.value+','+t.defaultValue; t.innerHTML='T2'; a+','+t.value", "T1,T1,T2");
    EXPECT(f, "var t=document.createElement('textarea'); t.textContent='d'; t.value='v';"
              "t.textContent='d2'; [t.value,t.defaultValue].join()", "v,d2");
    EXPECT(f, "var g=document.createElement('form'), t=document.createElement('textarea'); t.name='r';"
              "t.textContent='tok'; g.appendChild(t); new FormData(g).get('r')", "tok");
}

/* HTML 4.10.18.1/4.10.21.4: a form's listed elements are in ITS tree and include form-associated custom
 * elements, whose submission value is what ElementInternals.setFormValue() set. The <input> inside a
 * custom element's shadow root has no form owner. Reddit's login sent username and password twice (the
 * shadow input and the element) and got 400 for every attempt. */
static void test_form_entries_face_not_shadow_input(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "class XI extends HTMLElement{ static get formAssociated(){ return true; }"
              " constructor(){ super(); this._i=this.attachInternals(); }"
              " connectedCallback(){ var sr=this.attachShadow({mode:'open'}); var n=document.createElement('input');"
              "  n.name=this.getAttribute('name'); n.value='inner'; sr.appendChild(n); this._i.setFormValue('outer'); } }"
              "customElements.define('x-face',XI);"
              "var fm=document.createElement('form'); document.body.appendChild(fm);"
              "var x=document.createElement('x-face'); x.setAttribute('name','u'); fm.appendChild(x);"
              "var p=document.createElement('input'); p.name='plain'; p.value='p'; fm.appendChild(p);"
              "var fd=new FormData(fm); [fd.getAll('u').join('|'), fd.get('plain'), fm.elements.length,"
              " fm.elements[0]===x].join()", "outer,p,2,true");
}

/* DOM 4.2.6: querySelector(All) and getElementsBy* stay in their receiver's tree. The engine mirrors
 * shadow content into the host to paint it; page script must still not find it from outside. */
static void test_queries_stay_in_their_tree(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var h=document.createElement('div'); document.body.appendChild(h); var sr=h.attachShadow({mode:'open'});"
              "var i=document.createElement('input'); i.className='zz'; sr.appendChild(i);"
              "[document.querySelectorAll('input.zz').length, h.querySelectorAll('input').length,"
              " sr.querySelectorAll('input').length, document.querySelector('input.zz')===null,"
              " document.getElementsByClassName('zz').length, sr.querySelector('.zz')===i].join()",
           "0,0,1,true,0,true");
}

static void test_form_elements_collection(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var fm=document.forms[0]; [fm.elements.length, fm.length, fm.elements.namedItem('q').name,"
              "fm.elements[0].name, fm.elements.q===fm.elements.namedItem('q'), fm.elements.namedItem('zz')].join()",
           "2,2,q,q,true,");
    EXPECT(f, "document.forms[0].elements.namedItem('q').value='sol'; document.forms[0].elements.q.value", "sol");
    set_https_location(f, "https://example.com/a/b");
    {
        js_result r; char buf[256]; int replace = 0;
        assert_int_equal(run(f, "var g=document.createElement('form'); g.setAttribute('method','GET'); g.setAttribute('action','/s');"
                                "var h=document.createElement('input'); h.name='a b'; h.value='x&y'; g.appendChild(h);"
                                "document.body.appendChild(g); g.submit();", &r), JS_OK);
        js_result_free(&r);
        assert_int_equal(jd_take_nav_request(f->ctx, buf, sizeof buf, &replace), 1);
        assert_string_equal(buf, "/s?a+b=x%26y");
        /* a POST form is never turned into a script-driven navigation */
        assert_int_equal(run(f, "document.forms[0].submit();", &r), JS_OK);
        js_result_free(&r);
        assert_int_equal(jd_take_nav_request(f->ctx, buf, sizeof buf, &replace), 0);
    }
}

/* HTML 4.10.3: action/method/enctype/target/noValidate reflect their attributes, so a page that
 * writes form.action submits there (the reCAPTCHA /sorry flow, every SPA login). */
static void test_form_reflected_attributes(void **state) {
    fixture *f = (fixture *)*state;
    set_https_location(f, "https://example.com/a/b");
    EXPECT(f, "var g=document.createElement('form'); var a=[g.action,g.method,g.enctype,g.target,g.noValidate];"
              "g.action='/t'; g.method='POST'; g.enctype='multipart/form-data'; g.target='_top'; g.noValidate=true;"
              "a.push(g.getAttribute('action'),g.action,g.getAttribute('method'),g.method,g.getAttribute('enctype'),"
              "g.target,g.hasAttribute('novalidate')); g.method='bogus'; g.enctype='x/y'; a.push(g.method,g.enctype); a.join('|')",
           "https://example.com/a/b|get|application/x-www-form-urlencoded||false|"
           "/t|https://example.com/t|POST|post|multipart/form-data|_top|true|get|application/x-www-form-urlencoded");
    {
        js_result r; char buf[256]; int replace = 0;
        assert_int_equal(run(f, "var g=document.createElement('form'); g.action='/u'; g.method='get';"
                                "var h=document.createElement('input'); h.name='k'; h.value='v'; g.appendChild(h);"
                                "document.body.appendChild(g); g.submit();", &r), JS_OK);
        js_result_free(&r);
        assert_int_equal(jd_take_nav_request(f->ctx, buf, sizeof buf, &replace), 1);
        assert_string_equal(buf, "/u?k=v");
    }
}

/* HTML: value/defaultValue/checked/selected belong to the controls' interfaces, not to every
 * element ('value' in document.body is false in every browser: a fingerprint otherwise). */
static void test_control_members_only_on_controls(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "['value' in document.body, 'defaultValue' in document.createElement('div'), 'checked' in document.createElement('span'),"
              "'selected' in document.createElement('p'), 'value' in HTMLElement.prototype].join()",
           "false,false,false,false,false");
    EXPECT(f, "var i=document.createElement('input'), o=document.createElement('option'), b=document.createElement('button'),"
              "l=document.createElement('li'); i.value='a'; i.checked=true; o.selected=true; b.value='bv'; l.setAttribute('value','3');"
              "[i.value, i.checked, o.selected, b.value, l.value, typeof document.createElement('progress').value,"
              "'value' in document.createElement('data'), 'value' in document.createElement('textarea')].join()",
           "a,true,true,bv,3,number,true,true");
}

static void test_shadow_styles_are_scoped(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var host=document.createElement('div'); document.body.appendChild(host);"
              "var sr=host.attachShadow({mode:'open'});"
              "var st=document.createElement('style'); st.textContent=':host{display:none}.a,.b > i{color:red}@media (min-width:1px){:host([open]) p::before{x:y}}';"
              "sr.appendChild(st); var p=document.createElement('p'); p.className='a'; sr.appendChild(p);"
              "__shSync(); [host.getAttribute('data-fzh'), p.getAttribute('data-fzs'), st.textContent].join('|')",
           "1|1|[data-fzh~=\"1\"]{display:none}.a[data-fzs~=\"1\"],.b > i[data-fzs~=\"1\"]{color:red}"
           "@media (min-width:1px){[data-fzh~=\"1\"][open] p[data-fzs~=\"1\"]::before{x:y}}");
}

static void test_fragment_queries(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var fr=document.createDocumentFragment(), a=document.createElement('div'), b=document.createElement('p');"
              "a.id='x'; b.className='k'; a.appendChild(b); fr.appendChild(a);"
              "[fr.querySelector('.k')===b, fr.querySelectorAll('div,p').length, fr.getElementById('x')===a,"
              "fr.firstElementChild===a, fr.childElementCount, fr.querySelector('.none')].join()",
           "true,2,true,true,1,");
}

/* ShadyDOM builds its ShadowRoot as a fragment whose prototype is swapped (frag.__proto__ =
 * ShadyRoot.prototype): the swapped prototype's members must win over the engine's own, or the
 * root keeps reading the physical (empty) child list and Polymer's @query finds nothing. */
static void test_fragment_yields_to_replaced_prototype(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var mk=function(){ var p={};"
              "Object.defineProperty(p,'childNodes',{get:function(){return ['L1','L2'];}});"
              "p.querySelector=function(s){return 'logical:'+s;};"
              "p.appendChild=function(c){return 'logical-append';}; return p; };"
              "var fr=document.createDocumentFragment(); Object.setPrototypeOf(fr,mk());"
              "[fr.childNodes.length, fr.querySelector('#x'), fr.appendChild(document.createElement('i'))].join()",
           "2,logical:#x,logical-append");
    EXPECT(f, "var fr=document.createDocumentFragment(), a=document.createElement('div'); a.id='x'; fr.appendChild(a);"
              "[fr.childNodes.length, fr.querySelector('#x')===a, fr.firstChild===a].join()",
           "1,true,true");
}

/* jQuery's support test does createHTMLDocument("").body.innerHTML=...: it must be a detached
 * document, never the page (it used to wipe the real <body> of every jQuery 3 page). */
static void test_create_html_document_is_detached(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var n0=document.body.children.length; var doc=document.implementation.createHTMLDocument('T');"
              "doc.body.innerHTML='<form></form><form></form>';"
              "[doc.body.childNodes.length, document.body.children.length===n0, doc.body!==document.body, doc.title,"
              " doc.documentElement.tagName, doc.head.tagName, doc.querySelectorAll('form').length,"
              " doc.getElementById('nope')].join()",
           "2,true,true,T,HTML,HEAD,2,");
}

/* A created document is a Document: it inherits createEvent & co. (BotGuard probes them through
 * a blank frame's document). canPlayType answers as Firefox 153 on Linux (measured). */
static void test_created_document_and_can_play_type(void **state) {
    fixture *f = (fixture *)*state;
    assert_int_equal(jn_seal(f->ctx), 0);   /* the page sees the sealed Document.prototype */
    EXPECT(f, "var doc=document.implementation.createHTMLDocument('');"
              "[typeof doc.createEvent, typeof doc.createComment, doc.createEvent('Event').type===''].join()",
           "function,function,true");
    EXPECT(f, "var v=document.createElement('video');"
              "['video/mp4','video/mp4; codecs=\"avc1.42E01E, mp4a.40.2\"','video/webm; codecs=\"vp9\"','video/ogg',"
              "'audio/ogg; codecs=\"opus\"','application/vnd.apple.mpegurl','video/mp2t','video/mp4; codecs=\"zz\"','']"
              ".map(function(t){ return v.canPlayType(t)||'-'; }).join()",
           "maybe,probably,probably,-,probably,-,-,-,-");
    EXPECT(f, "var v=document.createElement('video'), P=HTMLMediaElement.prototype, e='';"
              "try{ P.canPlayType.call({},'video/mp4'); }catch(x){ e=x.constructor.name; }"
              "[v.canPlayType===P.canPlayType, Object.prototype.hasOwnProperty.call(v,'canPlayType'), P.canPlayType.length, e].join()",
           "true,false,1,TypeError");
}

/* getComputedStyle and el.style are CSSStyleDeclaration objects shaped like Firefox's
 * (spec/js_cssom.md): prototype, indices, length, accessors, brand checks. */
static void test_cssom_style_declarations(void **state) {
    fixture *f = (fixture *)*state;
    assert_int_equal(jn_seal(f->ctx), 0);
    EXPECT(f, "var d=document.createElement('div'); document.body.appendChild(d); var c=getComputedStyle(d);"
              "[String(c), Object.getPrototypeOf(c)===CSSStyleProperties.prototype, c instanceof CSSStyleDeclaration,"
              " c.length, Object.keys(c).length, c.item(0), c[0], c.fontFamily, c['font-family'], c.cssFloat,"
              " c.getPropertyValue('fontFamily')==='', typeof c.getPropertyCSSValue, 'color' in c, c.cssText==='',"
              " c.parentRule, c.WebkitTransform, c.margin].join()",
           "[object CSSStyleProperties],true,true,383,383,accent-color,accent-color,serif,serif,none,true,"
           "undefined,true,true,,none,0px");
    EXPECT(f, "var d=document.createElement('div'); var c=getComputedStyle(d), e='';"
              "try{ c.setProperty('color','blue'); }catch(x){ e=x.name+':'+x.message; } e",
           "NoModificationAllowedError:CSSStyleDeclaration.setProperty: Can't set value for property 'color' in computed style");
    EXPECT(f, "var d=document.createElement('div'); d.setAttribute('style','color:red'); var s=d.style;"
              "s.marginTop='3px'; s.setProperty('top','1px','important'); s.foo='x';"
              "[s===d.style, String(s), s.length, s[0], s.item(1), s.cssText, s.getPropertyPriority('top'),"
              " Object.keys(s).join('.'), d.getAttribute('style'), s.color, s.removeProperty('color'), s.length,"
              " Object.prototype.hasOwnProperty.call(s,'foo')].join('|')",
           "true|[object CSSStyleProperties]|3|color|margin-top|color: red; margin-top: 3px; top: 1px !important;|important|"
           "0.1.2.foo|color: red; margin-top: 3px; top: 1px !important;|red|red|2|true");
    EXPECT(f, "var d=document.createElement('div'); d.style.margin='1px 2px'; var s=d.style;"
              "[s.length, s.marginLeft, s.getPropertyValue('margin'), s.cssText].join('|')",
           "4|2px|1px 2px|margin: 1px 2px;");
    EXPECT(f, "function t(fn){ try{ fn(); return 'ok'; }catch(e){ return e.constructor.name; } }"
              "var P=CSSStyleDeclaration.prototype, Q=CSSStyleProperties.prototype;"
              "[t(function(){ P.item.call({},0); }), t(function(){ Object.getOwnPropertyDescriptor(P,'length').get.call({}); }),"
              " t(function(){ Object.getOwnPropertyDescriptor(Q,'color').get.call({}); }),"
              " Object.getOwnPropertyNames(Q).length, Object.getOwnPropertyDescriptor(Q,'color').enumerable,"
              " Object.getOwnPropertyDescriptor(Q,'color').get.name].join()",
           "TypeError,TypeError,TypeError,1152,true,get color");
}

/* Declared shorthands read as their longhands (spec/js_cssom.md); the expected values are Firefox's. */
static void test_cssom_shorthands(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "globalThis.D1=function(c){var e=document.createElement('p');e.setAttribute('style',c);return e;};"
              "globalThis.V=function(c){var s=D1(c).style,o=[];for(var i=0;i<s.length;i++)o.push(s.getPropertyValue(s[i]));return o.join(';');}; 1", "1");
    EXPECT(f, "V('background:#fff')", "rgb(255, 255, 255);0%;0%;repeat;scroll;none;auto;padding-box;border-box");
    EXPECT(f, "V('background:url(\"a b.png\") center/cover fixed, none #123456')",
           "rgb(18, 52, 86);center, 0%;center, 0%;repeat, repeat;fixed, scroll;url(\"a b.png\"), none;cover, auto;"
           "padding-box, padding-box;border-box, border-box");
    EXPECT(f, "V('background:left 10px top 5px / 50% auto repeat-x url(q.png) content-box')",
           "rgba(0, 0, 0, 0);left 10px;top 5px;repeat-x;scroll;url(\"q.png\");50% auto;content-box;content-box");
    EXPECT(f, "V('background:var(--x)')", ";;;;;;;;");
    EXPECT(f, "V('border-top:2px dashed')+'|'+V('outline:0')+'|'+V('border-radius:1px 2px / 3px')",
           "2px;dashed;currentcolor|currentcolor;none;0px|1px 3px;2px 3px;1px 3px;2px 3px");
    EXPECT(f, "V('flex:1 30px')+'|'+V('flex:none')+'|'+V('list-style:none inside')+'|'+V('overflow:hidden auto')+'|'+V('columns:3')",
           "1;1;30px|0;0;auto|inside;none;none|hidden;auto|auto;3");
    EXPECT(f, "V('text-decoration:underline dotted red 2px')+'|'+V('flex-flow:column wrap')+'|'+V('gap:0 1px')",
           "red;underline;dotted;2px|column;wrap|0px;1px");
    /* the later one wins, and what is written back means the same */
    EXPECT(f, "var e=D1('background:red;color:#fff8'); e.style.backgroundColor='blue';"
              "[e.style.backgroundColor,e.style.color,e.getAttribute('style')].join('|')",
           "blue|rgba(255, 255, 255, 0.533)|background: red; color: rgba(255, 255, 255, 0.533); background-color: blue;");
    EXPECT(f, "var e=D1('border:1px solid red;top:0'); e.style.borderLeft=''; [e.style.border,e.style.borderTop,e.style.borderLeftWidth,"
              "/border: /.test(e.getAttribute('style')),e.style.cssText.indexOf('border-top-width: 1px')].join('|')",
           "|1px solid red||false|0");
    EXPECT(f, "var e=D1('border:1px solid red;margin:1px'); e.style.border=''; e.getAttribute('style')", "margin: 1px;");
    /* a value this module does not know is kept whole */
    EXPECT(f, "var e=D1('background:zz(1) q;color:red'); e.style.color='blue'; e.getAttribute('style')+'|'+e.style.background",
           "background: zz(1) q; color: blue;|zz(1) q");
}

/* WebAuthn answers as Firefox on Linux with no authenticator (spec/js_webauthn.md). */
static void test_webauthn_without_authenticator(void **state) {
    fixture *f = (fixture *)*state;
    set_https_location(f, "https://accounts.example.com/signin");
    EXPECT(f, "globalThis.navigator=Object.create({}); 1", "1");   /* js_env's, in a page */
    assert_int_equal(jrf_install_navigator(f->ctx), 0);   /* a trusted host's navigator, as tab_child */
    assert_int_equal(jwa_install(f->ctx), 0);
    assert_int_equal(jn_seal(f->ctx), 0);
    EXPECT(f, "var e=''; try{ new PublicKeyCredential(); }catch(x){ e=x.message; }"
              "[typeof PublicKeyCredential, Object.getPrototypeOf(PublicKeyCredential.prototype)===Credential.prototype,"
              " String(navigator.credentials), e, Object.getOwnPropertyNames(PublicKeyCredential).filter(function(k){"
              "   return /^(is|get|parse)/.test(k); }).join('.')].join('|')",
           "function|true|[object CredentialsContainer]|Illegal constructor.|"
           "isConditionalMediationAvailable.isUserVerifyingPlatformAuthenticatorAvailable.getClientCapabilities."
           "parseCreationOptionsFromJSON.parseRequestOptionsFromJSON");
    EXPECT(f, "var R=[]; PublicKeyCredential.isConditionalMediationAvailable().then(function(v){ R.push('cond='+v); });"
              "PublicKeyCredential.isUserVerifyingPlatformAuthenticatorAvailable().then(function(v){ R.push('uvpa='+v); });"
              "PublicKeyCredential.getClientCapabilities().then(function(c){ R.push(Object.keys(c).length+':'+c.conditionalGet+':'+c.hybridTransport); });"
              "navigator.credentials.get({}).catch(function(x){ R.push(x.name); });"
              "var ac=new AbortController(); navigator.credentials.get({mediation:'conditional',signal:ac.signal,"
              "  publicKey:{challenge:new Uint8Array(16)}}).then(function(){ R.push('resolved'); },function(x){ R.push('cond:'+x.name); });"
              "navigator.credentials.get({publicKey:{challenge:new Uint8Array(1),rpId:'evil.test'}}).catch(function(x){ R.push('rp:'+x.name); });"
              "1", "1");
    (void)js_pump_jobs(f->ctx, 1000);
    EXPECT(f, "R.join()", "cond=true,uvpa=false,17:true:false,NotSupportedError,rp:SecurityError");
    EXPECT(f, "ac.abort(); 1", "1");
    (void)js_pump_jobs(f->ctx, 1000);
    EXPECT(f, "R.slice(5).join()", "cond:AbortError");
    EXPECT(f, "var o=PublicKeyCredential.parseRequestOptionsFromJSON({challenge:'AAEC',allowCredentials:[{type:'public-key',id:'AQID'}]}), m='';"
              "try{ PublicKeyCredential.parseRequestOptionsFromJSON({}); }catch(x){ m=x.message; }"
              "[o.challenge instanceof ArrayBuffer, new Uint8Array(o.challenge).join('.'), new Uint8Array(o.allowCredentials[0].id).join('.'),"
              " Object.keys(o).join(','), m].join('|')",
           "true|0.1.2|1.2.3|allowCredentials,challenge,extensions,hints,userVerification|"
           "PublicKeyCredential.parseRequestOptionsFromJSON: Missing required 'challenge' member of PublicKeyCredentialRequestOptionsJSON.");
}

/* A malformed selector throws SyntaxError with Firefox's text (spec/sel_syntax.md); a valid one
 * the engine does not support still answers null. */
static void test_invalid_selector_throws(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "function t(fn){ try{ fn(); return 'ok'; }catch(e){ return e.name+':'+e.message; } }"
              "var p=document.createElement('p'); document.body.appendChild(p);"
              "[t(function(){ document.querySelector('['); }), t(function(){ p.matches('a,'); }),"
              " t(function(){ p.closest('>a'); }), t(function(){ document.querySelectorAll('#'); }),"
              " t(function(){ document.querySelector(':foo-unknown'); }), String(document.querySelector('p:is('))].join('|')",
           "SyntaxError:Document.querySelector: '[' is not a valid selector|"
           "SyntaxError:Element.matches: 'a,' is not a valid selector|"
           "SyntaxError:Element.closest: '>a' is not a valid selector|"
           "SyntaxError:Document.querySelectorAll: '#' is not a valid selector|ok|null");
}

static void test_url_members_shadowed_on_non_anchor(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "'use strict'; var d=document.createElement('div'); d.search=5; d.host='h'; d.hash='x';"
              "var a=document.createElement('a'); a.href='https://e.test/p?q=1#z';"
              "[d.search,d.host,d.hash,a.search,a.hash].join()",
           "5,h,x,?q=1,#z");
}

static void test_slotted_nodes_unrendered_when_slot_hidden(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var h=document.createElement('div'); document.body.appendChild(h);"
              "var sr=h.attachShadow({mode:'open'}); sr.innerHTML='<div hidden><slot name=a></slot></div><slot name=b></slot>';"
              "h.innerHTML='<i slot=a id=x></i><i slot=b id=y></i><i slot=zz id=z></i>';"
              "__shSync(); var m=function(i){ return h.querySelector('#'+i).hasAttribute('data-fzu'); };"
              "[m('x'),m('y'),m('z')].join()",
           "true,false,true");
}

static void test_slotted_nodes_unrendered_through_nested_shadow(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var tip=document.createElement('div'); document.body.appendChild(tip);"
              "var tsr=tip.attachShadow({mode:'open'});"
              "var pop=document.createElement('div'); tsr.appendChild(pop);"
              "var psr=pop.attachShadow({mode:'open'}); psr.innerHTML='<div hidden><slot></slot></div>';"
              "var inner=document.createElement('slot'); inner.setAttribute('name','content'); pop.appendChild(inner);"
              "tip.innerHTML='<span slot=content id=t>Open</span>';"
              "__shSync(); tip.querySelector('#t').hasAttribute('data-fzu')",
           "true");
}

/* TextDecoder/TextEncoder (spec/text_codec.md). */
static void test_text_codec(void **state) {
    fixture *f = *state;
    EXPECT(f, "var D=TextDecoder, u=function(){ return new Uint8Array([].slice.call(arguments)); }, out=[];"
              "out.push(new D('utf-16le').decode(u(97,0,98,0)), new D('LATIN1').encoding, new D('latin1').decode(u(0x80)));"
              "var s=new D(); out.push(s.decode(u(0xE2,0x82),{stream:true})+s.decode(u(0xAC))); out.join('|')",
           "ab|windows-1252|\xE2\x82\xAC|\xE2\x82\xAC");
    EXPECT(f, "out=[]; try{ new D('klingon'); }catch(e){ out.push(e.name); } try{ new D('utf-8',{fatal:true}).decode(u(0xff)); }catch(e){ out.push(e.name); }"
              "try{ new D().decode({}); }catch(e){ out.push(e.name); }"
              "out.push(new D().decode(u(0xEF,0xBB,0xBF,97)).length, new D().decode(new DataView(u(97,98,99).buffer,1,1)), new D().decode()===''); out.join()",
           "RangeError,TypeError,TypeError,1,b,true");
    EXPECT(f, "var E=new TextEncoder(), b=new Uint8Array(4), r=E.encodeInto('a\\ud83d\\ude00z',b); [r.read,r.written,b.join('.'),"
              "E.encode('\\ud800').join('.'), E.encode().length, E.encode('\\u00e9').join('.'), new D().decode(E.encode('\\ud83d\\ude00'))==='\\ud83d\\ude00'].join()",
           "1,1,97.0.0.0,239.191.189,0,195.169,true");
}

/* What pages do thousands of times costs the same each time: each line took seconds (quadratic, or a
 * whole-document query per read) and ran out of the budget. */
static void test_hot_members_scale(void **state) {
    fixture *f = *state;
    EXPECT(f, "var h=document.createElement('div'), n=0; document.body.appendChild(h); h.innerHTML='<p><a href=\"/x\">l</a></p>'.repeat(3000);"
              "var L=h.querySelectorAll('a'); for(var i=0;i<L.length;i++) if(L[i].href) n++; n", "3000");
    EXPECT(f, "n=0; for(var i=0;i<h.childNodes.length;i++) n+=h.childNodes[i].nodeType; n", "3000");
    EXPECT(f, "n=0; for(var i=0;i<3000;i++) if(document.getElementsByTagName('a')[i]) n++; n", "3000");
    EXPECT(f, "n=0; for(var i=0;i<20000;i++) h.addEventListener('zz',function(){ n++; }); h.dispatchEvent(new Event('zz')); n", "20000");
    EXPECT(f, "while(h.childNodes.length) h.removeChild(h.childNodes[0]); h.childNodes.length", "0");
}

/* childNodes is live and one object; classList too; a long listener list still refuses duplicates. */
static void test_live_same_objects(void **state) {
    fixture *f = *state;
    EXPECT(f, "var h=document.createElement('div'), c=h.childNodes; h.innerHTML='a<b>x</b><!--c-->';"
              "[c===h.childNodes, c.length, c[1].nodeName, c[3]===undefined, c instanceof NodeList, Array.from(c).length, c.item(9), 0 in c, h.childElementCount].join()",
           "true,3,B,true,true,3,,true,1");
    EXPECT(f, "h.removeChild(c[0]); h.append('z'); var k=0; c.forEach(function(){ k++; }); [c.length,k,c[0].nodeName,c[2].data].join()", "3,3,B,z");
    EXPECT(f, "[h.classList===h.classList, h.classList.add('q'), h.className, document.createTextNode('t').childNodes.length].join()", "true,,q,0");
    EXPECT(f, "document.getElementsByTagName('i')===document.getElementsByTagName('i')", "true");
    EXPECT(f, "var g=0, fn=function(){ g++; }; for(var i=0;i<40;i++) h.addEventListener('k',function(){});"
              "h.addEventListener('k',fn); h.addEventListener('k',fn); h.addEventListener('k',fn,true); h.dispatchEvent(new Event('k'));"
              "h.removeEventListener('k',fn); h.dispatchEvent(new Event('k')); h.addEventListener('k',fn); h.dispatchEvent(new Event('k')); g", "5");
    EXPECT(f, "var a=document.createDocumentFragment(), b=document.createDocumentFragment(); a.append('1'); b.append('2','3');"
              "[a.childNodes.length,b.childNodes.length,b.lastChild.data,a.getRootNode()===a,a instanceof DocumentFragment,b.cloneNode(true).childNodes.length,a.firstChild.parentNode===a].join()",
           "1,2,3,true,true,2,true");
}

/* HTMLCollection (spec/js_collection.md): live, item/namedItem, by name, not an Array. */
static void test_html_collections(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var h=document.createElement('div'); document.body.appendChild(h);"
              "h.innerHTML='<p class=\"b a\">1</p><p id=q>2</p><form name=login></form>';"
              "var c=h.children, p=h.getElementsByTagName('p'), k=[c instanceof HTMLCollection, Array.isArray(c), c.length,"
              " c.item(1)===c[1], c.item(9), c.namedItem('q')===c[1], c.login===c[2], c.nope, [...c].length, Object.keys(c).join(''),"
              " document.forms.login===c[2], 'login' in c, h.getElementsByClassName('a b').length, document.getElementsByClassName('a').length];"
              "c[0]=5; k.push(c[0].tagName); while(p.length) p[0].remove(); k.push(p.length, c.length, 0 in p,"
              " document.getElementsByName('login') instanceof NodeList, c===h.children); k.join()",
           "true,false,3,true,,true,true,,3,012,true,true,1,1,P,0,1,false,true,true");
}

/* ::slotted(x) (CSS Scoping 1 3.3) reaches the light nodes assigned to the scope's slots, flattened
 * through a slot that is itself slotted, and only those; what precedes it selects the slot. */
static void test_slotted_selector_matches_assigned_nodes(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "function box(css,html){ var h=document.createElement('div'); var s=h.attachShadow({mode:'open'});"
              "  s.innerHTML='<style>'+css+'</style>'+html; return h; }"
              "var out=box('','<p></p>'); document.body.appendChild(out); var so=out.shadowRoot;"
              "var inn=box('::slotted(:not([slot])){color:red}.w ::slotted(i){top:0}slot[name=n]::slotted(b)::before{left:0}',"
              "            '<div class=w><slot></slot></div><slot name=n></slot>'); so.appendChild(inn);"
              "var ds=document.createElement('slot'); inn.appendChild(ds);"
              "var bn=document.createElement('b'); bn.setAttribute('slot','n'); inn.appendChild(bn);"
              "out.innerHTML='<i id=u><em></em></i>'; __shSync();"
              "var t=inn.shadowRoot.querySelector('style').textContent, sel=t.split(/\\{[^}]*\\}/), u=out.querySelector('#u');"
              "[sel.length, u.matches(sel[0]), u.firstChild.matches(sel[0]), bn.matches(sel[0]), u.matches(sel[1]),"
              " bn.matches(sel[1]), /::before$/.test(sel[2]), bn.matches(sel[2].replace('::before','')), u.matches(sel[2].replace('::before',''))].join()",
           "4,true,false,false,true,false,true,true,false");
}

/* Instances of one component share their shadow scope id (spec/js_dom.md 7k.1): identical
 * <style> sheets get one canonical id, so their rewritten texts are byte-identical and the
 * cascade parses the sheet once; a different sheet keeps its own id. */
static void test_shadow_scope_id_shared_by_identical_sheets(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "function mk(css){ var h=document.createElement('div'); document.body.appendChild(h);"
              "  var s=h.attachShadow({mode:'open'}); s.innerHTML='<style>'+css+'</style><b class=x>t</b>'; return h; }"
              "var a=mk(':host{color:red} .x{color:blue}'), b=mk(':host{color:red} .x{color:blue}'), c=mk('.x{color:green}');"
              "__shSync(); var st=function(h){ return h.shadowRoot.querySelector('style').textContent; };"
              "[a.getAttribute('data-fzh')===b.getAttribute('data-fzh'), st(a)===st(b),"
              " a.getAttribute('data-fzh')!==c.getAttribute('data-fzh'),"
              " b.shadowRoot.querySelector('b').getAttribute('data-fzs')===a.getAttribute('data-fzh')].join()",
           "true,true,true,true");
}

/* reddit's rpl-tooltip: the content slot sits in a HIDDEN div that is itself a light child of an
 * inner host (rpl-popper) and slotted into a visible popup. The hidden div hides it even though
 * its own slot renders. */
static void test_slotted_nodes_unrendered_under_hidden_light_child(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var tip=document.createElement('div'); document.body.appendChild(tip);"
              "var tsr=tip.attachShadow({mode:'open'});"
              "var pop=document.createElement('div'); tsr.appendChild(pop);"
              "var psr=pop.attachShadow({mode:'open'}); psr.innerHTML='<div class=popup><slot></slot></div>';"
              "var hid=document.createElement('div'); hid.setAttribute('hidden',''); pop.appendChild(hid);"
              "var inner=document.createElement('slot'); inner.setAttribute('name','content'); hid.appendChild(inner);"
              "tip.innerHTML='<span slot=content id=t>Open navigation</span>';"
              "__shSync(); tip.querySelector('#t').hasAttribute('data-fzu')",
           "true");
}

/* __shSync is incremental (spec/js_dom.md 7k.1): with no DOM change since the last sync it does
 * nothing, and a change after that is still seen. __dom.mutations() is the DOM's mutation count. */
static void test_shadow_sync_skips_unchanged_dom(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var m0=__dom.mutations(); document.body.getAttribute('x'); var m1=__dom.mutations();"
              "document.body.setAttribute('x','1'); var m2=__dom.mutations();"
              "[typeof m0, m0===m1, m2>m1].join(',')",
           "number,true,true");
    EXPECT(f, "var tip=document.createElement('div'); document.body.appendChild(tip);"
              "var tsr=tip.attachShadow({mode:'open'});"
              "var hid=document.createElement('div'); hid.setAttribute('hidden',''); tsr.appendChild(hid);"
              "var sl=document.createElement('slot'); sl.setAttribute('name','c'); hid.appendChild(sl);"
              "tip.innerHTML='<span slot=c id=t2>x</span>';"
              "__shSync(); var a=tip.querySelector('#t2').hasAttribute('data-fzu');"
              "var k=__dom.mutations(); __shSync(); var same=__dom.mutations()===k;"
              "hid.removeAttribute('hidden'); __shSync(); var b=tip.querySelector('#t2').hasAttribute('data-fzu');"
              "[a,same,b].join(',')",
           "true,true,false");
}

static void test_tree_walker_reverse_navigation(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var r=document.createElement('div'); r.innerHTML='<a id=a><i id=i></i></a><b id=b></b><u id=u></u>';"
              "var w=document.createTreeWalker(r,1); var fw=[]; var n; while((n=w.nextNode())) fw.push(n.id);"
              "var bw=[]; while((n=w.previousNode())) bw.push(n===r?'ROOT':n.id);"
              "w.currentNode=r.querySelector('#u'); var ps=w.previousSibling().id; var lc=document.createTreeWalker(r,1).lastChild().id;"
              "[fw.join(''), bw.join(''), ps, lc].join('|')",
           "aibu|bia|b|u");
}

/* Streams (spec/js_platform.md): ReadableStream/WritableStream/TransformStream and Response.body over
 * the already-received body. Async: the jobs are pumped before the result is read. */
/* navigator.geolocation (spec/identity.md): absent until the host installs it; then it answers
 * with exactly the coordinates the user configured, never a sensor or a lookup. */
/* indexedDB over page memory (spec/js_platform.md): upgrade, stores, indexes, constraint errors,
 * cursors, ranges and rollback. Async: jobs are pumped before the log is read. */
static void test_indexeddb_core(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "typeof indexedDB", "undefined");               /* absent until a trusted host installs it */
    assert_int_equal(jd_install_indexeddb(f->ctx), JD_OK);
    EXPECT(f, "globalThis.L=[]; var r=indexedDB.open('db',1);"
              "r.onupgradeneeded=function(e){ L.push('up:'+e.oldVersion+'>'+e.newVersion); var db=r.result;"
              " var s=db.createObjectStore('p',{keyPath:'id'}); s.createIndex('byName','name');"
              " s.put({id:1,name:'b'}); s.put({id:2,name:'a'}); };"
              "r.onsuccess=function(){ var db=r.result, tx=db.transaction('p','readwrite'), st=tx.objectStore('p');"
              " st.add({id:3,name:'c'});"
              " st.getAll().onsuccess=function(e){ L.push('all:'+e.target.result.map(function(x){return x.id;})); };"
              " st.index('byName').get('a').onsuccess=function(e){ L.push('ix:'+e.target.result.id); };"
              " st.add({id:3}).onerror=function(e){ L.push('dup:'+e.target.error.name); e.preventDefault(); };"
              " st.getAll(IDBKeyRange.bound(2,3)).onsuccess=function(e){ L.push('rng:'+e.target.result.length); };"
              " var n=[]; st.openCursor().onsuccess=function(e){ var c=e.target.result; if(c){ n.push(c.key); c.continue(); } else L.push('cur:'+n); };"
              " tx.oncomplete=function(){ L.push('done'); }; }; 0", "0");
    (void)js_pump_jobs(f->ctx, 4096);
    EXPECT(f, "L.join('|')", "up:0>1|all:1,2,3|ix:2|dup:ConstraintError|rng:2|cur:1,2,3|done");
    /* rollback: an uncaught request error aborts the transaction and undoes its writes */
    EXPECT(f, "globalThis.M=[]; var q=indexedDB.open('db',1); q.onsuccess=function(){ var db=q.result, tx=db.transaction('p','readwrite'), st=tx.objectStore('p');"
              " st.put({id:9,name:'z'}); st.add({id:1,name:'dup'}); tx.onabort=function(){ M.push('abort');"
              "  var t2=db.transaction('p'); t2.objectStore('p').count().onsuccess=function(e){ M.push('count:'+e.target.result); }; }; }; 0", "0");
    (void)js_pump_jobs(f->ctx, 4096);
    EXPECT(f, "M.join('|')", "abort|count:3");
    /* the cursor is one object of a real interface (`idb` reads IDBCursor.prototype unguarded) */
    EXPECT(f, "globalThis.C=[]; var q=indexedDB.open('db',1); q.onsuccess=function(){ var db=q.result, tx=db.transaction('p','readwrite'), st=tx.objectStore('p'), n=0, first;"
              " function E(g){ try{ g(); return 'ok'; }catch(x){ return x.name; } }"
              " var rq=st.openCursor(null,'prev'); rq.onsuccess=function(e){ var c=e.target.result; n++; if(n===1){ first=c;"
              "  C.push(c instanceof IDBCursorWithValue&&c instanceof IDBCursor, c.request===rq, c.direction, c.key, c.value===c.value, E(function(){c.advance(0)}), E(function(){c.continue(9)}));"
              "  c.update({id:3,name:'zz'}); c.continue(1); C.push(E(function(){c.continue()})); return; }"
              "  if(n===2){ C.push(c===first, c.key); c.delete(); c.continue(); return; } C.push(c); };"
              " tx.oncomplete=function(){ var t=db.transaction('p').objectStore('p'); t.getAllKeys().onsuccess=function(e){ C.push('keys:'+e.target.result); };"
              "  t.index('byName').openKeyCursor().onsuccess=function(e){ var c=e.target.result; if(c&&c.key==='a'){ C.push('value' in c); c.continuePrimaryKey('zz',3); } else if(c) C.push(c.key+c.primaryKey); }; }; }; 0", "0");
    (void)js_pump_jobs(f->ctx, 4096);
    EXPECT(f, "C.join('|')", "true|true|prev|3|true|TypeError|DataError|InvalidStateError|true|1||keys:2,3|false|zz3");
    EXPECT(f, "var e1=null; try{ IDBKeyRange.bound(5,1); }catch(x){ e1=x.name; } e1+','+indexedDB.cmp(1,'a')+','+indexedDB.cmp([1,2],[1,3])", "DataError,-1,-1");
}

static void test_platform_streams(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "globalThis.o1=[]; globalThis.o2=[]; globalThis.o3=[]; globalThis.o4=[];"
              "var rs=new ReadableStream({start:function(c){ c.enqueue('a'); c.enqueue('b'); c.close(); }});"
              "(async function(){ var rd=rs.getReader(), r; while(!(r=await rd.read()).done) o1.push(r.value); o1.push('end'); })();"
              "(async function(){ var rd=new Blob(['h\\u00e9llo']).stream().pipeThrough(new TextDecoderStream()).getReader(), r;"
              " while(!(r=await rd.read()).done) o2.push(r.value); o2.push('true'); })();"
              "(async function(){ var t=new ReadableStream({start:function(c){ c.enqueue('x'); c.enqueue('y'); c.close(); }})"
              "  .pipeThrough(new TransformStream({transform:function(ch,k){ k.enqueue(ch.toUpperCase()); }}));"
              " for await (var v of t) o3.push(v); })();"
              "(async function(){ var got=[]; var ws=new WritableStream({write:function(c){ got.push(c); },close:function(){ got.push('closed'); }});"
              " await new ReadableStream({start:function(c){ c.enqueue(1); c.enqueue(2); c.close(); }}).pipeTo(ws); o4.push(got.join('|'));"
              " var two=new ReadableStream({start:function(c){ c.enqueue('z'); c.close(); }}).tee();"
              " var r1=await two[0].getReader().read(), r2=await two[1].getReader().read(); o4.push(r1.value+r2.value);"
              " var b=await new Blob(['blob!']).stream().getReader().read(); o4.push(new TextDecoder().decode(b.value)); })();"
              "0", "0");
    (void)js_pump_jobs(f->ctx, 4096);
    EXPECT(f, "o1.join()", "a,b,end");
    EXPECT(f, "o2.join()", "h\xc3\xa9llo,true");
    EXPECT(f, "o3.join()", "X,Y");
    EXPECT(f, "o4.join(';')", "1|2|closed;zz;blob!");
    EXPECT(f, "var e=null; try{ var q=new ReadableStream(); q.getReader(); q.getReader(); }catch(x){ e=x.constructor===TypeError; } e", "true");
}

static void test_platform_element_surface(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var d=document.getElementById('main'); d.hidden=true; var h1=d.hasAttribute('hidden'); d.hidden=false;"
              "h1+','+d.hasAttribute('hidden')+','+d.hidden", "true,false,false");
    EXPECT(f, "document.getElementById('go').outerHTML", "<button id=\"go\" class=\"btn\">Go</button>");
    EXPECT(f, "var x=document.getElementById('go'); var a=x.animate([{opacity:0},{opacity:0.5}],{duration:0,fill:'forwards'});"
              "a.finish(); a.playState+','+x.style.opacity+','+x.getAnimations().length", "finished,0.5,1");
    EXPECT(f, "var k=document.getElementById('go'); k.scrollTo(5,7); k.scrollTop+','+k.checkVisibility()", "0,true");   /* scroll offsets stay normalised */
    EXPECT(f, "var q=new DOMParser().parseFromString('<p class=x>hi <b>there</b></p>','text/html');"
              "q.querySelector('.x').textContent+','+q.body.querySelectorAll('b').length+','+typeof new XMLSerializer().serializeToString",
           "hi there,1,function");
    /* a real html/head/body document: metadata in the head, the rest in the body, the page untouched */
    EXPECT(f, "var q=new DOMParser().parseFromString('<title>T</title><style>p{}</style><p>a</p><i>b</i>','text/html');"
              "[q.documentElement.tagName, q.head.children.length, q.title, q.body.children.length, q.body.firstChild.tagName,"
              " q.body===document.body, q.getElementsByTagName('p').length, q.body.parentNode===q.documentElement].join()",
           "HTML,2,T,2,P,false,1,true");
    EXPECT(f, "var st=document.createElement('style'); st.textContent='.a{color:red} @media print{.b{margin:0}}';"
              "document.head.appendChild(st); var ss=document.styleSheets[document.styleSheets.length-1];"
              "var i0=ss.insertRule('p{margin:1px}',0);"
              "[document.styleSheets.length,i0,ss.cssRules.length,ss.cssRules[0].selectorText,ss.cssRules[1].style.getPropertyValue('color'),"
              " ss.cssRules[2].type].join()", "1,0,3,p,red,4");
}

static void test_repl_rules_lists_matching_rules_by_cascade(void **state) {
    fixture *f = (fixture *)*state;
    static const char EXT[] = "button{color:black;padding:1px} @media (min-width:99999px){button{color:pink}}";
    assert_int_equal(jd_set_repl_css(f->ctx, EXT, sizeof EXT - 1), JD_OK);
    assert_int_equal(jd_install_repl_api(f->ctx), JD_OK);
    EXPECT(f, "var s=document.createElement('style');"
              "s.textContent='/*c*/ .btn{color:red;margin:0} #go{color:blue} p{color:green} .btn{padding:4px!important}';"
              "document.head.appendChild(s); document.getElementById('go').setAttribute('style','margin:9px');"
              "var R=rules(document.getElementById('go'));"
              "R.map(function(r){ return r.selector+'@'+r.source+'@'+r.specificity; }).join('|')",
           "element.style@inline@0,0,0|#go@style#1@1,0,0|.btn@style#1@0,1,0|.btn@style#1@0,1,0|button@external@0,0,1");
    EXPECT(f, "R[2].declarations.concat(R[3].declarations).map(function(x){"
              "return x.property+':'+x.overridden+(x.important?'!':''); }).join(',')",
           "padding:false!,color:true,margin:true");
    EXPECT(f, "R[0].declarations[0].overridden+','+R[4].declarations[1].overridden", "false,true");
    EXPECT(f, "rules(document.getElementsByTagName('p')[0]).length+','+rules(null).length", "1,0");
    EXPECT(f, "typeof globalThis.__replCss", "undefined");
}

/* The Freebug panels (spec/fb_panes.md) run against the real engine: each tab's expression
 * returns the text its pane shows, from the same REPL command-line API the console uses. */
static void run_pane(fixture *f, int tab, const char *arg, js_result *r) {
    char expr[FBP_EXPR_MAX];
    assert_true(fbp_expr(tab, arg, strlen(arg), expr, sizeof expr) > 0);
    assert_int_equal(run(f, expr, r), JS_OK);
    assert_non_null(r->value);
}

static void test_freebug_html_pane_outlines_the_dom(void **state) {
    fixture *f = (fixture *)*state;
    assert_int_equal(jd_install_repl_api(f->ctx), JD_OK);
    js_result r;
    run_pane(f, FBP_HTML, "#main", &r);
    assert_non_null(strstr(r.value, "<div id=\"main\" class=\"container box\">\n"));
    assert_non_null(strstr(r.value, "\n  <p class=\"text\">\n    \"Hello\"\n"));
    assert_non_null(strstr(r.value, "<button id=\"go\" class=\"btn\">"));
    js_result_free(&r);
    run_pane(f, FBP_HTML, "#absent", &r);
    assert_string_equal(r.value, "(no element matches #absent)");
    js_result_free(&r);
    run_pane(f, FBP_HTML, "", &r);                       /* empty = the whole document */
    assert_true(strncmp(r.value, "<html>", 6) == 0);
    js_result_free(&r);
}

static void test_freebug_css_pane_lists_rules_computed_and_box(void **state) {
    fixture *f = (fixture *)*state;
    assert_int_equal(jd_install_repl_api(f->ctx), JD_OK);
    EXPECT(f, "var s=document.createElement('style');s.textContent='.btn{color:red} #go{color:blue}';"
              "document.head.appendChild(s); 1", "1");
    js_result r;
    run_pane(f, FBP_CSS, "#go", &r);
    assert_non_null(strstr(r.value, "== matched rules (2) =="));
    assert_non_null(strstr(r.value, "#go  [style#1]  specificity 1,0,0\n    color: blue"));
    assert_non_null(strstr(r.value, "~ color: red"));      /* the losing declaration is marked */
    assert_non_null(strstr(r.value, "== computed =="));
    assert_non_null(strstr(r.value, "== box =="));
    js_result_free(&r);
    run_pane(f, FBP_CSS, "#absent", &r);
    assert_string_equal(r.value, "(no element matches #absent)");
    js_result_free(&r);
}

/* cssEdit() over the lines of the CSS panel (spec/fb_panes.md, "Editar CSS en vivo"): the author's text
 * changes in place and nothing else of the sheet moves. */
static void css_edit(fixture *f, const char *starts, const char *text, int toggle, const char *want, const char *sheet) {
    js_result r;
    run_pane(f, FBP_CSS, "#go", &r);
    long line = 0, hit = -1;
    for (const char *p = r.value; p != NULL && hit < 0; ++line) {
        if (strncmp(p, starts, strlen(starts)) == 0) hit = line;
        if ((p = strchr(p, '\n')) != NULL) ++p;
    }
    if (hit < 0) fail_msg("no line \"%s\" in\n%s", starts, r.value);
    js_result_free(&r);
    char expr[FBP_EDIT_EXPR_MAX];
    assert_true(fbp_css_edit_expr(hit, text, strlen(text), toggle, expr, sizeof expr) > 0);
    EXPECT(f, expr, want);
    EXPECT(f, "document.getElementById('S').textContent", sheet);
}

static void test_freebug_css_pane_edits_in_place(void **state) {
    fixture *f = (fixture *)*state;
    assert_int_equal(jd_install_repl_api(f->ctx), JD_OK);
    EXPECT(f, "var s=document.createElement('style');s.id='S';s.textContent='/*{*/#go{color:red;margin:0 /*x*/} p{top:0}';"
              "document.head.appendChild(s); 1", "1");
    css_edit(f, "    color: red", "color: blue", 0, "", "/*{*/#go{color: blue;margin:0 /*x*/} p{top:0}");
    css_edit(f, "    color: blue", "", 1, "", "/*{*/#go{/* color: blue; */margin:0 /*x*/} p{top:0}");
    css_edit(f, "  - color: blue", "", 1, "", "/*{*/#go{color: blue;margin:0 /*x*/} p{top:0}");
    css_edit(f, "    color: blue", "", 0, "", "/*{*/#go{margin:0 /*x*/} p{top:0}");
    css_edit(f, "#go  [style#1]", "left: 2px;", 0, "", "/*{*/#go{margin:0 /*x*/; left: 2px;} p{top:0}");
    css_edit(f, "    margin: 0", "", 1, "", "/*{*/#go{/* margin:0; */ /*x*/; left: 2px;} p{top:0}");
    static const char END[] = "/*{*/#go{/* margin:0; */ /*x*/; left: 2px;} p{top:0}";
    EXPECT(f, "var T=document.getElementById('S'),K=T.textContent;"
              "T.textContent='button{background-color:red;margin-top:1px;border-radius:2px;color:red}#go{background:blue;margin:0;border:0;color:var(--x)}';"
              "var o=rules(document.getElementById('go'))[1].declarations.map(function(d){return +d.overridden}).join('');T.textContent=K;o", "1101");
    static const char *const BAD[] = { "x", "color:", "a:b}c{d:e", "a:url(", "a:'", "a:b;c", "a:/*", "a:b\\", ":b" };
    for (size_t i = 0; i < sizeof BAD / sizeof *BAD; ++i)
        css_edit(f, "    left: 2px", BAD[i], 0, "not a declaration (property: value)", END);
    css_edit(f, "== matched", "a:b", 0, "there is no rule or declaration on that line", END);
    css_edit(f, "element.style", "color: green", 0, "", END);
    EXPECT(f, "document.getElementById('go').getAttribute('style')", "color: green;");
    css_edit(f, "    color: green", "", 0, "", END);
    EXPECT(f, "document.getElementById('go').hasAttribute('style')", "false");
    js_result r;                                            /* the page wrote the sheet meanwhile */
    run_pane(f, FBP_CSS, "#go", &r);
    js_result_free(&r);
    EXPECT(f, "document.getElementById('S').textContent='#go{top:1px}';"
              "cssEdit(2,'a:b',0)+'|'+document.getElementById('S').textContent",
           "the page changed this sheet: press Enter to read it again|#go{top:1px}");
}

static void test_freebug_script_pane_lists_and_numbers_source(void **state) {
    fixture *f = (fixture *)*state;
    assert_int_equal(jd_install_repl_api(f->ctx), JD_OK);
    EXPECT(f, "var a=document.createElement('script');a.textContent='var x=1;\\nvar y=2;';"
              "document.body.appendChild(a); 1", "1");
    js_result r;
    run_pane(f, FBP_SCRIPT, "", &r);
    assert_non_null(strstr(r.value, "1. inline, 17 chars"));
    js_result_free(&r);
    run_pane(f, FBP_SCRIPT, "1", &r);
    assert_non_null(strstr(r.value, "     1  var x=1;\n      2  var y=2;"));
    js_result_free(&r);
    run_pane(f, FBP_SCRIPT, "9", &r);
    assert_string_equal(r.value, "(no script #9)");
    js_result_free(&r);
}

static void test_freebug_dom_and_storage_panes(void **state) {
    fixture *f = (fixture *)*state;
    assert_int_equal(jd_install_repl_api(f->ctx), JD_OK);
    js_result r;
    run_pane(f, FBP_DOM, "#main", &r);
    assert_non_null(strstr(r.value, "<div>  nodeType 1"));
    assert_non_null(strstr(r.value, "class = \"container box\""));
    assert_non_null(strstr(r.value, "path   "));
    assert_non_null(strstr(r.value, "div#main"));
    assert_non_null(strstr(r.value, "== geometry =="));
    js_result_free(&r);
    run_pane(f, FBP_DOM, "#absent", &r);
    assert_string_equal(r.value, "(no element matches #absent)");
    js_result_free(&r);
    run_pane(f, FBP_STORAGE, "", &r);
    assert_non_null(strstr(r.value, "== cookies (script-visible) =="));
    assert_non_null(strstr(r.value, "== localStorage =="));
    js_result_free(&r);
}

/* The completion expression resolves the path the user typed through descriptors: an accessor ON
 * that path is followed (Enter would evaluate it too, and document.body is one), nothing else runs. */
static void test_freebug_completion_follows_typed_accessors_only(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "globalThis.hit=0; globalThis.obj={alpha:1,get trap(){ globalThis.hit=1; return {inner:1}; }}; 0", "0");
    char expr[1024];
    assert_true(fbc_names_expr("obj", expr, sizeof expr) > 0);
    js_result r;
    assert_int_equal(run(f, expr, &r), JS_OK);
    assert_non_null(strstr(r.value, "alpha"));
    assert_non_null(strstr(r.value, "trap"));
    js_result_free(&r);
    assert_true(fbc_names_expr("obj.trap", expr, sizeof expr) > 0);
    assert_int_equal(run(f, expr, &r), JS_OK);
    assert_non_null(strstr(r.value, "inner"));         /* the typed accessor is followed */
    js_result_free(&r);
    EXPECT(f, "String(globalThis.hit)", "1");
    EXPECT(f, "globalThis.hit=0; globalThis.o2={get a(){ globalThis.hit=2; return 1; }, b:2}; 0", "0");
    assert_true(fbc_names_expr("o2", expr, sizeof expr) > 0);
    assert_int_equal(run(f, expr, &r), JS_OK);         /* listing the owner's names runs no getter */
    js_result_free(&r);
    EXPECT(f, "String(globalThis.hit)", "0");
    assert_true(fbc_names_expr("document", expr, sizeof expr) > 0);
    assert_int_equal(run(f, expr, &r), JS_OK);
    assert_non_null(strstr(r.value, "querySelector"));
    js_result_free(&r);
}

static void test_freebug_net_pane_empty_and_selector_is_data(void **state) {
    fixture *f = (fixture *)*state;
    assert_int_equal(jd_install_repl_api(f->ctx), JD_OK);
    js_result r;
    run_pane(f, FBP_NET, "", &r);
    assert_string_equal(r.value, "(no requests)");
    js_result_free(&r);
    /* A selector that tries to break out of its literal is only ever a string. */
    run_pane(f, FBP_HTML, "\"});globalThis.__pwn=1;(\"", &r);
    js_result_free(&r);
    EXPECT(f, "typeof globalThis.__pwn", "undefined");
}

static void test_repl_api_inspect_and_event_listeners(void **state) {
    fixture *f = (fixture *)*state;
    assert_int_equal(jd_install_repl_api(f->ctx), JD_OK);
    EXPECT(f, "var el=document.getElementById('go'); var i=inspect(el);"
              "i.id+','+(typeof i.tag)+','+(typeof i.attributes)+','+(i.rect===null)", "go,string,object,true");
    EXPECT(f, "function onc(){} el.addEventListener('click',onc,true); el.addEventListener('click',function(){});"
              "var L=getEventListeners(el); L.click.length+','+(L.click[0].listener===onc)+','+L.click[0].useCapture",
           "2,true,true");
    EXPECT(f, "getEventListeners(document.createElement('div')).click===undefined", "true");
    EXPECT(f, "var n=0, old=console.log; console.log=function(){ n++; };"
              "monitorEvents(el,'click'); el.dispatchEvent(new Event('click')); unmonitorEvents(el,'click');"
              "el.dispatchEvent(new Event('click')); console.log=old; n", "1");
}

/* Real ResizeObserver (spec/js_observers.md): on a trusted page it reports the laid-out
 * size on the first measurement, stays quiet while the size is unchanged, and fires again
 * when a new layout changes it. A target observed before it was ever laid out read as 0x0, so that
 * size is reported first: code that only acts on a CHANGE (YouTube's home grid) would otherwise
 * wait for ever. Targets that never get a rect never fire. */
static void test_ro_real_reports_size_changes(void **state) {
    fixture *f = (fixture *)*state;
    dom_node_id go = js_handle(f, "document.getElementById('go')._h");
    assert_int_equal(jt_enable_observers(f->ctx), JD_OK);
    EXPECT(f, "globalThis.__ro=[];"
              "var ro=new ResizeObserver(function(es){ es.forEach(function(e){"
              "__ro.push(e.target.id+':'+e.contentRect.width+'x'+e.contentRect.height"
              "+':'+e.borderBoxSize[0].inlineSize); }); });"
              "ro.observe(document.getElementById('go')); ro.observe(document.getElementsByTagName('p')[0]);"
              "__ro.length", "0");
    jg_table t;
    jg_init(&t);
    t.scroll_y = 0; t.view_w = 1000; t.view_h = 700; t.doc_w = 1000; t.doc_h = 3000;
    assert_int_equal(jg_add(&t, go, 10, 100, 200, 50), 0);
    assert_int_equal(jg_aggregate(&t, geom_parent, f->idx), 0);
    assert_int_equal(jd_set_geometry(f->ctx, &t), JD_OK);
    assert_int_equal(jt_geometry_changed(f->ctx), JD_OK);
    EXPECT(f, "__ro.join(',')", "go:0x0:0,go:200x50:200");
    assert_int_equal(jt_geometry_changed(f->ctx), JD_OK);
    EXPECT(f, "__ro.length", "2");
    EXPECT(f, "var r2=[]; new ResizeObserver(function(es){ r2.push(es[0].contentRect.width); })"
              ".observe(document.getElementById('go')); __ioTick(); r2.join()", "200");
    jg_free(&t);
    jg_init(&t);
    t.scroll_y = 0; t.view_w = 1000; t.view_h = 700; t.doc_w = 1000; t.doc_h = 3000;
    assert_int_equal(jg_add(&t, go, 10, 100, 320, 50), 0);
    assert_int_equal(jg_aggregate(&t, geom_parent, f->idx), 0);
    assert_int_equal(jd_set_geometry(f->ctx, &t), JD_OK);
    assert_int_equal(jt_geometry_changed(f->ctx), JD_OK);
    EXPECT(f, "__ro.length+','+__ro[2]", "3,go:320x50:320");
    jg_free(&t);
}

/* CSSOM View 13.1: a viewport that changed size fires `resize` at the window. A frame learns its
 * box after its scripts ran (spec/frame_broker.md section 9) and this is how they notice. */
static void test_viewport_change_fires_resize(void **state) {
    fixture *f = (fixture *)*state;
    assert_int_equal(jt_enable_observers(f->ctx), JD_OK);
    EXPECT(f, "globalThis.__rz=[]; addEventListener('resize',function(){ __rz.push(innerWidth+'x'+innerHeight); });"
              "__rz.length", "0");
    static const int32_t size[4][2] = { { 1920, 1080 }, { 600, 400 }, { 600, 400 }, { 600, 300 } };
    static const char *const want[4] = { "", "600x400", "600x400", "600x400,600x300" };
    for (int i = 0; i < 4; ++i) {
        jg_table t;
        jg_init(&t);
        t.view_w = size[i][0]; t.view_h = size[i][1]; t.doc_w = size[i][0]; t.doc_h = 3000;
        assert_int_equal(jd_set_geometry(f->ctx, &t), JD_OK);
        assert_int_equal(jt_geometry_changed(f->ctx), JD_OK);
        EXPECT(f, "__rz.join()", want[i]);
        assert_int_equal(jd_set_geometry(f->ctx, NULL), JD_OK);
        jg_free(&t);
    }
}

/* Real IntersectionObserver (spec/js_observers.md): on a trusted page the observer reports
 * the element's laid-out rect against the real viewport (+ rootMargin), and re-evaluates
 * when the parent re-installs geometry after a scroll -- lazy loaders fire on scroll. */
static void test_io_real_follows_scroll(void **state) {
    fixture *f = (fixture *)*state;
    dom_node_id go = js_handle(f, "document.getElementById('go')._h");
    dom_node_id p1 = js_handle(f, "document.getElementsByTagName('p')[0]._h");
    assert_int_equal(jt_enable_observers(f->ctx), JD_OK);
    EXPECT(f, "globalThis.__log=[];"
              "var io=new IntersectionObserver(function(es){ es.forEach(function(e){"
              "__log.push(e.target.nodeName.toLowerCase()+':'+(e.isIntersecting?1:0)); }); },"
              " {rootMargin:'100px'});"
              "io.observe(document.getElementById('go')); io.observe(document.getElementsByTagName('p')[0]);"
              "__log.length", "0");
    jg_table t;
    jg_init(&t);
    t.scroll_y = 0; t.view_w = 1000; t.view_h = 700; t.doc_w = 1000; t.doc_h = 3000;
    assert_int_equal(jg_add(&t, go, 10, 100, 200, 50), 0);
    assert_int_equal(jg_add(&t, p1, 0, 2000, 300, 20), 0);
    assert_int_equal(jg_aggregate(&t, geom_parent, f->idx), 0);
    assert_int_equal(jd_set_geometry(f->ctx, &t), JD_OK);
    assert_int_equal(jt_geometry_changed(f->ctx), JD_OK);
    const char *first = NULL;
    js_result r;
    assert_int_equal(run(f, "__log.join(',')", &r), JS_OK);
    first = r.value;
    assert_true(strstr(first, ":1") != NULL && strstr(first, ":0") != NULL);
    js_result_free(&r);
    assert_int_equal(jt_geometry_changed(f->ctx), JD_OK);
    EXPECT(f, "__log.length", "2");
    jg_free(&t);

    jg_init(&t);
    t.scroll_y = 1800; t.view_w = 1000; t.view_h = 700; t.doc_w = 1000; t.doc_h = 3000;
    assert_int_equal(jg_add(&t, go, 10, 100, 200, 50), 0);
    assert_int_equal(jg_add(&t, p1, 0, 2000, 300, 20), 0);
    assert_int_equal(jg_aggregate(&t, geom_parent, f->idx), 0);
    assert_int_equal(jd_set_geometry(f->ctx, &t), JD_OK);
    assert_int_equal(jt_geometry_changed(f->ctx), JD_OK);
    EXPECT(f, "__log.length", "4");
    jg_free(&t);
}

/* A scroll container inside the page (spec/inner_scroll.md): its offset, its 'scroll' event, what it
 * asks the parent for, and what it hides from an IntersectionObserver. */
static void test_inner_scroll_container(void **state) {
    fixture *f = (fixture *)*state;
    assert_int_equal(jt_enable_observers(f->ctx), JD_OK);
    dom_node_id go = js_handle(f, "document.getElementById('go')._h");
    dom_node_id box = js_handle(f, "document.getElementById('main')._h");
    EXPECT(f, "globalThis.__log=[]; var m=document.getElementById('main');"
              "m.addEventListener('scroll',function(e){ __log.push('s'+m.scrollTop+e.bubbles); });"
              "new IntersectionObserver(function(es){ es.forEach(function(e){"
              "  __log.push('v'+(e.isIntersecting?1:0)); }); }).observe(document.getElementById('go'));"
              "new IntersectionObserver(function(es){ es.forEach(function(e){"
              "  __log.push('r'+(e.isIntersecting?1:0)+e.rootBounds.height); }); },{root:m})"
              "  .observe(document.getElementById('go'));"
              "m.scrollTop=9; m.scrollTop", "0");           /* no layout: nothing to scroll */
    for (int step = 0; step < 2; ++step) {
        jg_table t;
        jg_init(&t);
        t.view_w = 1000; t.view_h = 700; t.doc_w = 1000; t.doc_h = 700;
        assert_int_equal(jg_add_box(&t, box, 0, 100, 300, 200, 0), 0);
        jg_scroller(&t, 0, step * 150.0, 400.0);
        assert_int_equal(jg_add_box(&t, go, 10, 400 - step * 150, 200, 50, 0), 0);
        assert_int_equal(jg_aggregate(&t, geom_parent, f->idx), 0);
        assert_int_equal(jd_set_geometry(f->ctx, &t), JD_OK);
        assert_int_equal(jt_geometry_changed(f->ctx), JD_OK);
        if (step == 0) {
            EXPECT(f, "__log.join()", "v0,r0200");
            int32_t q[8];
            EXPECT(f, "[m.scrollTop,m.scrollHeight,m.clientHeight].join()", "0,600,200");
            EXPECT(f, "m.scrollTop=120; m.scrollBy(0,30); m.scrollTop", "150");
            assert_int_equal(jd_take_inner_scroll(f->ctx, q, 8), 2);
            assert_int_equal(q[0], (int32_t)box);
            assert_int_equal(q[1], 150);
            assert_int_equal(jd_take_inner_scroll(f->ctx, q, 8), 0);
            EXPECT(f, "m.scrollTop=m.scrollHeight; m.scrollTop", "400");   /* the end, wherever */
            assert_int_equal(jd_take_inner_scroll(f->ctx, q, 8), 2);
            assert_int_equal(q[1], SRQ_MAX_COORD);
        } else {
            EXPECT(f, "__log.join()", "v0,r0200,s150false,v1,r1200");
        }
        assert_int_equal(jd_set_geometry(f->ctx, NULL), JD_OK);
        jg_free(&t);
    }
}

/* A library that swaps a fragment's prototype (ShadyDOM) owns its accessors, setters included. */
static void test_fragment_setter_yields_to_prototype(void **state) {
    fixture *f = (fixture *)*state;
    js_result r;
    assert_int_equal(run(f,
        "(function(){ var f=document.createDocumentFragment(), log=[]; f.appendChild(document.createElement('b'));"
        " var P=Object.create(DocumentFragment.prototype,{textContent:{get:function(){return 'G';},"
        "   set:function(v){ log.push('S'+v); },configurable:true}});"
        " Object.setPrototypeOf(f,P); f.textContent='a'; log.push(f.textContent,f.childNodes.length);"
        " var g=document.createDocumentFragment(); g.textContent='q'; log.push(g.textContent); return log.join(); })()", &r), JS_OK);
    assert_string_equal(r.value, "Sa,G,1,q");
    js_result_free(&r);
}

/* DOM 4.5 importNode: the custom elements of the copy are upgraded before the call returns, and not
 * connected; template content itself stays inert. Polymer sets properties on them right after. */
static void test_import_node_upgrades_custom_elements(void **state) {
    fixture *f = (fixture *)*state;
    js_result r;
    assert_int_equal(run(f,
        "(function(){ var log=[]; class C extends HTMLElement{ constructor(){ super(); this.up=1; }"
        " set text(v){ log.push('set '+v); } connectedCallback(){ log.push('conn'); } }"
        " customElements.define('x-imp',C);"
        " var t=document.createElement('template'); t.innerHTML='<p><x-imp></x-imp></p>';"
        " var src=t.content.querySelector('x-imp'); var c=document.importNode(t.content,true), e=c.querySelector('x-imp');"
        " log.push(String(src.up),String(e.up)); e.text='a'; document.body.appendChild(c); log.push(String(e.cloneNode().up));"
        " var dv=document.createElement('div'); dv.innerHTML='<x-imp></x-imp>'; log.push(String(dv.firstChild.up));"
        " document.body.appendChild(dv); log.push(String(dv.firstChild.up));"
        " return log.join(); })()", &r), JS_OK);
    assert_string_equal(r.value, "undefined,1,set a,conn,1,undefined,conn,1");
    js_result_free(&r);
}

/* IntersectionObserver 3.2: a target observed on a page whose layout no longer changes still gets
 * its first entry, and a percentage margin is measured against the viewport. */
static void test_io_observe_after_layout_reports(void **state) {
    fixture *f = (fixture *)*state;
    dom_node_id go = js_handle(f, "document.getElementById('go')._h");
    assert_int_equal(jt_enable_observers(f->ctx), JD_OK);
    jg_table t;
    jg_init(&t);
    t.scroll_y = 0; t.view_w = 1000; t.view_h = 700; t.doc_w = 1000; t.doc_h = 3000;
    assert_int_equal(jg_add(&t, go, 10, 750, 200, 50), 0);
    assert_int_equal(jg_aggregate(&t, geom_parent, f->idx), 0);
    assert_int_equal(jd_set_geometry(f->ctx, &t), JD_OK);
    assert_int_equal(jt_geometry_changed(f->ctx), JD_OK);
    EXPECT(f, "globalThis.__log=[]; function mk(m){ new IntersectionObserver(function(es){"
              "__log.push(m+':'+es[0].isIntersecting+':'+es[0].intersectionRect.height); },"
              "{rootMargin:m,threshold:.01}).observe(document.getElementById('go')); }"
              "mk('0px'); mk('10%'); var n=__log.length; __tickTimers(1); n+' '+__log.join(' ')",
              "0 0px:false:0 10%:true:20");
    jg_free(&t);
}

/* An untrusted page never gets the real observer: geometry stays private. */
static void test_io_untrusted_stays_synthetic(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "typeof IntersectionObserver.prototype.observe+','+(typeof __ioTick)",
              "function,undefined");
}

static void test_geom_null_ctx(void **state) {
    (void)state;
    assert_int_equal(jd_set_geometry(NULL, NULL), JD_ERR_NULL_ARG);
}

/* --- history API (spec/js_dom.md 7e) --- */

static void set_loc(fixture *f, const char *href) {
    url_parts parts;
    assert_int_equal(url_split(href, &parts), URL_OK);
    assert_int_equal(jd_set_location(f->ctx, href, &parts), JD_OK);
}

static void test_history_push_replace_update_location(void **state) {
    fixture *f = (fixture *)*state;
    set_loc(f, "https://a.test/x");
    EXPECT(f, "history.pushState({a:1},'','/p1?k=v');"
              "[location.href,location.pathname,location.search,history.state.a,history.length].join('|')",
              "https://a.test/p1?k=v|/p1|?k=v|1|2");
    EXPECT(f, "history.replaceState(null,'','#frag');"
              "[location.href,location.hash,String(history.state),history.length].join('|')",
              "https://a.test/p1?k=v#frag|#frag|null|2");
    int go = 99;
    char *ops = jd_take_history(f->ctx, &go);
    assert_non_null(ops);
    assert_string_equal(ops, "P https://a.test/p1?k=v\nR https://a.test/p1?k=v#frag\n");
    assert_int_equal(go, 0);
    free(ops);
    /* taking clears */
    ops = jd_take_history(f->ctx, &go);
    assert_null(ops);
}

static void test_history_cross_origin_is_security_error(void **state) {
    fixture *f = (fixture *)*state;
    set_loc(f, "https://a.test/x");
    EXPECT(f, "var n='none'; try{ history.pushState(1,'','https://evil.test/'); }"
              "catch(e){ n=e.name; } n+'|'+location.href+'|'+history.length",
              "SecurityError|https://a.test/x|1");
    int go = 0;
    char *ops = jd_take_history(f->ctx, &go);
    assert_null(ops);
}

static void test_history_popstate_restores_entry(void **state) {
    fixture *f = (fixture *)*state;
    set_loc(f, "https://a.test/x");
    EXPECT(f, "var L=[]; window.addEventListener('popstate',function(e){"
              "  L.push(location.pathname+':'+JSON.stringify(e.state)); });"
              "window.onhashchange=function(e){ L.push('hash'); };"
              "history.pushState({n:1},'','/p1'); history.pushState({n:2},'','/p1#h'); 'ok'", "ok");
    free(jd_take_history(f->ctx, NULL));
    assert_int_equal(jd_pop_state(f->ctx, 1), 1);
    assert_int_equal(jd_pop_state(f->ctx, 0), 1);
    assert_int_equal(jd_pop_state(f->ctx, 7), 0);      /* out of range: ignored */
    EXPECT(f, "L.join(',')+'|'+location.href", "/p1:{\"n\":1},hash,/x:null|https://a.test/x");
    EXPECT(f, "history.length+'|'+String(history.state)", "3|null");
}

static void test_history_go_records_delta(void **state) {
    fixture *f = (fixture *)*state;
    set_loc(f, "https://a.test/x");
    EXPECT(f, "history.back(); history.go(-2); history.forward(); 'ok'", "ok");
    int go = 0;
    char *ops = jd_take_history(f->ctx, &go);
    assert_null(ops);
    assert_int_equal(go, -2);
}

static void test_history_is_bounded(void **state) {
    fixture *f = (fixture *)*state;
    set_loc(f, "https://a.test/x");
    EXPECT(f, "for(var i=0;i<400;i++) history.pushState(i,'','/p'+i);"
              "history.length+'|'+history.state+'|'+location.pathname", "256|399|/p399");
    int go = 0;
    char *ops = jd_take_history(f->ctx, &go);
    assert_non_null(ops);
    size_t lines = 0;
    for (const char *p = ops; *p; ++p) if (*p == '\n') lines++;
    assert_true(lines <= 512);
    free(ops);
}

/* --- WebSocket (spec/js_dom.md 7f) --- */

static void test_ws_absent_until_enabled(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "typeof WebSocket", "undefined");
}

static void test_ws_lifecycle_records_ops_and_fires_events(void **state) {
    fixture *f = (fixture *)*state;
    set_loc(f, "https://a.test/x");
    assert_int_equal(jt_enable_ws(f->ctx), JD_OK);
    EXPECT(f, "var L=[]; var s=new WebSocket('/live');"
              "s.onopen=function(){ L.push('open'+s.readyState); };"
              "s.addEventListener('message',function(e){"
              "  L.push(typeof e.data==='string' ? 't:'+e.data : 'b:'+e.data.byteLength+':'+new Uint8Array(e.data)[1]); });"
              "s.onclose=function(e){ L.push('close'+e.code+e.wasClean+s.readyState); };"
              "var err='none'; try{ s.send('early'); }catch(e){ err=e.name; }"
              "[s.url, s.readyState, err, WebSocket.OPEN].join('|')",
              "wss://a.test/live|0|InvalidStateError|1");
    jt_ws_op ops[8];
    size_t n = jt_take_ws(f->ctx, ops, 8);
    assert_int_equal(n, 1);
    assert_int_equal(ops[0].kind, JT_WS_OPEN);
    assert_string_equal(ops[0].data, "wss://a.test/live");
    int id = ops[0].id;
    jt_ws_ops_free(ops, n);

    assert_int_equal(jt_ws_event(f->ctx, id, JT_WSE_OPEN, 0, NULL, 0), 1);
    EXPECT(f, "s.send('hi'); s.send(new Uint8Array([1,255,0])); s.readyState", "1");
    n = jt_take_ws(f->ctx, ops, 8);
    assert_int_equal(n, 2);
    assert_int_equal(ops[0].kind, JT_WS_SEND_TEXT);
    assert_string_equal(ops[0].data, "hi");
    assert_int_equal(ops[1].kind, JT_WS_SEND_BIN);
    assert_int_equal(ops[1].len, 3);
    assert_int_equal((unsigned char)ops[1].data[1], 255);
    assert_int_equal((unsigned char)ops[1].data[2], 0);
    jt_ws_ops_free(ops, n);

    assert_int_equal(jt_ws_event(f->ctx, id, JT_WSE_TEXT, 0, "yo \"q\"", 6), 1);
    assert_int_equal(jt_ws_event(f->ctx, id, JT_WSE_BINARY, 0, "\x00\x07", 2), 1);
    EXPECT(f, "s.close(1000,'bye'); s.readyState", "2");
    n = jt_take_ws(f->ctx, ops, 8);
    assert_int_equal(n, 1);
    assert_int_equal(ops[0].kind, JT_WS_CLOSE);
    jt_ws_ops_free(ops, n);
    assert_int_equal(jt_ws_event(f->ctx, id, JT_WSE_CLOSE, 1000, "bye", 3), 1);
    EXPECT(f, "L.join(',')", "open1,t:yo \"q\",b:2:7,close1000true3");
    assert_int_equal(jt_ws_event(f->ctx, 999, JT_WSE_TEXT, 0, "x", 1), 0);
}

/* --- iframes + cross-window postMessage (spec/frame_broker.md) --- */

static void test_frames_top_document_parent_is_self(void **state) {
    fixture *f = (fixture *)*state;
    set_loc(f, "https://top.test/");
    assert_int_equal(jt_enable_frames(f->ctx, 0), JD_OK);
    EXPECT(f, "[window.parent===window, window.top===window].join()", "true,true");
}

static void test_frames_child_document_posts_to_parent_and_top(void **state) {
    fixture *f = (fixture *)*state;
    set_loc(f, "https://c.test/anchor");
    assert_int_equal(jt_enable_frames(f->ctx, 3), JD_OK);
    EXPECT(f, "[window.parent!==window, window.top!==window].join()", "true,true");
    EXPECT(f, "parent.postMessage({a:1},'https://top.test'); top.postMessage('x','*'); 'ok'", "ok");
    jt_ws_op ops[8];
    size_t n = jt_take_ws(f->ctx, ops, 8);
    assert_int_equal(n, 2);
    assert_int_equal(ops[0].kind, JT_WS_FRAME_POST);
    assert_int_equal(ops[0].id, -1);
    assert_string_equal(ops[0].data, "https://top.test\n\n{\"a\":1}");
    assert_int_equal(ops[1].id, -2);
    assert_string_equal(ops[1].data, "*\n\n\"x\"");
    jt_ws_ops_free(ops, n);
}

static void test_frames_blank_iframe_has_writable_document(void **state) {
    fixture *f = (fixture *)*state;
    set_loc(f, "https://top.test/p/");
    assert_int_equal(jt_enable_frames(f->ctx, 0), JD_OK);
    EXPECT(f, "var i=document.createElement('iframe'); document.body.appendChild(i);"
              "var d=i.contentDocument; d.open(); d.write('<!DOCTYPE html><html><body><p id=\\'q\\'>hi</p></body></html>'); d.close();"
              "[d===i.contentWindow.document, d.getElementById('q')&&d.getElementById('q').textContent,"
              " i.contentWindow.parent===window, d.body&&d.body.tagName].join()",
              "true,hi,true,BODY");
    jt_ws_op ops[4];
    assert_int_equal(jt_take_ws(f->ctx, ops, 4), 0);
}

/* TinyMCE binds its listeners to the frame's document and window: both must be real event targets. */
static void test_frames_blank_iframe_document_and_window_are_event_targets(void **state) {
    fixture *f = (fixture *)*state;
    set_loc(f, "https://top.test/p/");
    assert_int_equal(jt_enable_frames(f->ctx, 0), JD_OK);
    EXPECT(f, "var i=document.createElement('iframe'); document.body.appendChild(i);"
              "var d=i.contentDocument, w=i.contentWindow, n=0, h=function(){ n++; };"
              "d.addEventListener('x',h); w.addEventListener('y',h);"
              "d.dispatchEvent({type:'x'}); w.dispatchEvent({type:'y'}); d.removeEventListener('x',h); d.dispatchEvent({type:'x'});"
              "[typeof d.addEventListener, d.defaultView===w, n].join()",
              "function,true,2");
    jt_ws_op ops[4];
    assert_int_equal(jt_take_ws(f->ctx, ops, 4), 0);
}

static void test_frames_iframe_discovery_and_child_post(void **state) {
    fixture *f = (fixture *)*state;
    set_loc(f, "https://top.test/p/");
    assert_int_equal(jt_enable_frames(f->ctx, 0), JD_OK);
    EXPECT(f, "var i=document.createElement('iframe'); i.setAttribute('src','/anchor?k=1');"
              "document.body.appendChild(i); typeof i.contentWindow.postMessage", "function");
    jt_ws_op ops[8];
    size_t n = jt_take_ws(f->ctx, ops, 8);
    assert_int_equal(n, 1);
    assert_int_equal(ops[0].kind, JT_WS_FRAME_OPEN);
    assert_true(ops[0].id > 0);
    assert_string_equal(ops[0].data, "https://top.test/anchor?k=1");
    int tok = ops[0].id;
    jt_ws_ops_free(ops, n);

    EXPECT(f, "i.contentWindow.postMessage([1,2],'*'); 'sent'", "sent");
    n = jt_take_ws(f->ctx, ops, 8);
    assert_int_equal(n, 1);
    assert_int_equal(ops[0].kind, JT_WS_FRAME_POST);
    assert_int_equal(ops[0].id, tok);
    assert_string_equal(ops[0].data, "*\n\n[1,2]");
    jt_ws_ops_free(ops, n);

    EXPECT(f, "i.parentNode.removeChild(i); 'gone'", "gone");
    n = jt_take_ws(f->ctx, ops, 8);
    assert_int_equal(n, 1);
    assert_int_equal(ops[0].kind, JT_WS_FRAME_CLOSE);
    assert_int_equal(ops[0].id, tok);
    jt_ws_ops_free(ops, n);
}

/* HTML 7.2.5/7.3.3: a named frame travels with its name and is a property of the window. */
static void test_frames_named_access(void **state) {
    fixture *f = (fixture *)*state;
    set_loc(f, "https://top.test/p/");
    assert_int_equal(jt_enable_frames(f->ctx, 0), JD_OK);
    EXPECT(f, "var i=document.createElement('iframe'); i.name='kid'; i.setAttribute('src','/k');"
              "document.body.appendChild(i); i.contentWindow;"
              "[frames['kid']===i.contentWindow, window[0]===i.contentWindow, window.length].join()", "true,true,1");
    jt_ws_op ops[8];
    size_t n = jt_take_ws(f->ctx, ops, 8);
    assert_int_equal(n, 1);
    assert_string_equal(ops[0].data, "https://top.test/k\nkid");
    jt_ws_ops_free(ops, n);
}

static void test_frames_message_delivery_sets_origin_and_source(void **state) {
    fixture *f = (fixture *)*state;
    set_loc(f, "https://c.test/anchor");
    assert_int_equal(jt_enable_frames(f->ctx, 3), JD_OK);
    EXPECT(f, "var got=[]; window.addEventListener('message',function(e){"
              "got.push(e.data.k+'|'+e.origin+'|'+(e.source===window.parent)); }); 'armed'", "armed");
    const char *m = "https://top.test\np\n\n{\"k\":2}";
    assert_int_equal(jt_ws_event(f->ctx, 0, JT_WSE_FRAME_MSG, 0, m, strlen(m)), 1);
    EXPECT(f, "got.join(',')", "2|https://top.test|true");
    /* a hostile payload is parsed as data, never evaluated */
    const char *bad = "https://top.test\np\n\nglobalThis.pwn=1";
    assert_int_equal(jt_ws_event(f->ctx, 0, JT_WSE_FRAME_MSG, 0, bad, strlen(bad)), 0);
    EXPECT(f, "typeof globalThis.pwn", "undefined");
}

static void test_frames_oversize_payload_rejected(void **state) {
    fixture *f = (fixture *)*state;
    set_loc(f, "https://c.test/anchor");
    assert_int_equal(jt_enable_frames(f->ctx, 3), JD_OK);
    EXPECT(f, "var e='none'; try{ parent.postMessage('x'.repeat(2000000),'*'); }catch(x){ e=x.name; } e",
              "DataCloneError");
    jt_ws_op ops[8];
    assert_int_equal(jt_take_ws(f->ctx, ops, 8), 0);
}

static void test_ws_rejects_plaintext_and_caps(void **state) {
    fixture *f = (fixture *)*state;
    set_loc(f, "https://a.test/x");
    assert_int_equal(jt_enable_ws(f->ctx), JD_OK);
    EXPECT(f, "var n='none'; try{ new WebSocket('ws://a.test/s'); }catch(e){ n=e.name; } n",
              "SecurityError");
    EXPECT(f, "var m='none'; try{ for(var i=0;i<9;i++) new WebSocket('wss://c.test/'+i); }"
              "catch(e){ m=e.name+i; } m", "SecurityError8");
    jt_ws_op ops[16];
    size_t n = jt_take_ws(f->ctx, ops, 16);
    assert_int_equal(n, 8);
    jt_ws_ops_free(ops, n);
}

/* --- in-memory localStorage (spec/web_storage.md) --- */

static void test_storage_untrusted_stays_ephemeral(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "localStorage.setItem('a','1'); localStorage.getItem('a')", "1");
    char *out = NULL;
    size_t len = 0;
    assert_int_equal(jt_take_storage(f->ctx, WST_LOCAL, &out, &len), 0);
    assert_null(out);
}

/* Looking a name up on the window asks a host function by its name: a page that removes it gets no recursion. */
static void test_named_access_without_its_helpers(void **state) {
    fixture *f = (fixture *)*state;
    assert_int_equal(jnm_install(f->ctx), 0);
    EXPECT(f, "typeof nothing_by_this_name", "undefined");
    EXPECT(f, "document.body.id = '__wrap'; delete globalThis.__namedOf; delete globalThis.__wrap; typeof nothing_by_this_name + typeof window.__wrap",
           "undefinedundefined");
}

static void test_storage_seeded_and_dirty_snapshot(void **state) {
    fixture *f = (fixture *)*state;
    const char *k[] = { "theme", "n" };
    const char *v[] = { "dark", "5" };
    size_t kl[] = { 5, 1 }, vl[] = { 4, 1 };
    char *seed = NULL;
    size_t sl = 0;
    assert_int_equal(wst_pack(k, kl, v, vl, 2, &seed, &sl), 0);
    assert_int_equal(jt_enable_storage(f->ctx), JD_OK);
    assert_int_equal(jt_seed_storage(f->ctx, WST_LOCAL, seed, sl), JD_OK);
    free(seed);
    EXPECT(f, "[localStorage.getItem('theme'), localStorage.length, localStorage.getItem('zz'),"
              " typeof localStorage.key(0)].join('|')", "dark|2||string");
    char *out = NULL;
    size_t len = 0;
    assert_int_equal(jt_take_storage(f->ctx, WST_LOCAL, &out, &len), 0);      /* untouched: not dirty */
    EXPECT(f, "localStorage.setItem('n', 6); localStorage.removeItem('theme');"
              "localStorage.setItem('draft', 'hola \\u00f1'); localStorage.length", "2");
    assert_int_equal(jt_take_storage(f->ctx, WST_LOCAL, &out, &len), 1);
    assert_int_equal(wst_decode_check(out, len), 0);
    wst_db *db = wst_new();
    assert_int_equal(wst_replace(db, "https://a.test", out, len), 0);
    assert_int_equal(wst_origin_bytes(db, "https://a.test"), 1 + 1 + 5 + 7); /* "hola \\u00f1" = 7 UTF-8 bytes */
    wst_free(db);
    free(out);
    assert_int_equal(jt_take_storage(f->ctx, WST_LOCAL, &out, &len), 0);      /* cleared */
    EXPECT(f, "localStorage.clear(); localStorage.length", "0");
    assert_int_equal(jt_take_storage(f->ctx, WST_LOCAL, &out, &len), 1);
    assert_int_equal(len, 4);
    free(out);
    /* An item set as a property is stored like any other. */
    EXPECT(f, "localStorage.foo = 5; localStorage.getItem('foo') + typeof localStorage.foo", "5string");
    assert_int_equal(jt_take_storage(f->ctx, WST_LOCAL, &out, &len), 1);
    EXPECT(f, "Object.keys(localStorage) + '|' + JSON.stringify(localStorage) + ('foo' in localStorage)", "foo|{\"foo\":\"5\"}true");
    EXPECT(f, "localStorage.setItem('length', 'q'); localStorage.length + localStorage.getItem('length')", "2q");
    EXPECT(f, "delete localStorage.foo; [localStorage.foo, localStorage.length] + ''", ",1");
    free(out);
}

static void test_storage_areas_are_apart(void **state) {
    fixture *f = (fixture *)*state;
    const char *k[] = { "s" }, *v[] = { "tab" };
    size_t kl[] = { 1 }, vl[] = { 3 }, len = 0;
    char *seed = NULL, *out = NULL;
    assert_int_equal(wst_pack(k, kl, v, vl, 1, &seed, &len), 0);
    assert_int_equal(jt_enable_storage(f->ctx), JD_OK);
    assert_int_equal(jt_seed_storage(f->ctx, WST_SESSION, seed, len), JD_OK);
    free(seed);
    EXPECT(f, "sessionStorage.s + localStorage.length + (sessionStorage instanceof Storage)", "tab0true");
    assert_int_equal(jt_take_storage(f->ctx, WST_SESSION, &out, &len), 0);
    EXPECT(f, "sessionStorage.state = 'xyz'; sessionStorage.length", "2");
    assert_int_equal(jt_take_storage(f->ctx, WST_LOCAL, &out, &len), 0);
    assert_int_equal(jt_take_storage(f->ctx, WST_SESSION, &out, &len), 1);
    assert_int_equal(wst_decode_check(out, len), 0);
    free(out);
}

static void test_storage_quota_exceeded(void **state) {
    fixture *f = (fixture *)*state;
    assert_int_equal(jt_enable_storage(f->ctx), JD_OK);
    EXPECT(f, "var e='none'; var big='x'.repeat(5*1024*1024);"
              "try{ localStorage.setItem('k', big); }catch(x){ e=x.name; }"
              "e+'|'+localStorage.length", "QuotaExceededError|0");
}

/* --- ParentNode/ChildNode mixins, interface prototypes, template.content --- */

static void test_dom_ordered_insertion(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var m=document.getElementById('main'), x=document.createElement('i');"
              "m.prepend(x); var r1=(m.firstElementChild===x);"
              "var y=document.createElement('b'), g=document.getElementById('go');"
              "m.insertBefore(y,g); var r2=(y.nextElementSibling===g);"
              "var z=document.createElement('u'); m.insertBefore(z,null); var r3=(m.lastElementChild===z);"
              "[r1,r2,r3].join(',')", "true,true,true");
}

static void test_dom_childnode_mixins(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var g=document.getElementById('go'), a=document.createElement('a'), b=document.createElement('b'),"
              "  c=document.createElement('s');"
              "g.before(a); g.after(b);"
              "var r1=(a.nextElementSibling===g && g.nextElementSibling===b);"
              "b.replaceWith(c); var r2=(g.nextElementSibling===c && b.parentNode===null);"
              "var m=document.getElementById('main'); var k=document.createElement('em');"
              "m.replaceChildren(k); var r3=(m.children.length===1 && m.firstElementChild===k);"
              "[r1,r2,r3].join(',')", "true,true,true");
}

static void test_dom_interface_prototypes(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var e=document.getElementById('go');"
              "[document instanceof Document, document instanceof Node, e instanceof HTMLElement,"
              " e instanceof Element, e instanceof Node, e instanceof EventTarget,"
              " ({}) instanceof Node, typeof document.prepend].join(',')",
              "true,true,true,true,true,true,false,function");
}

static void test_dom_template_content(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var t=document.createElement('template'), s=document.createElement('span');"
              "s.textContent='stamp'; t.content.appendChild(s);"
              "var c1=t.content.cloneNode(true), c2=t.content.cloneNode(true);"
              "var host=document.getElementById('main'); host.appendChild(c1);"
              "[t.content.nodeType, t.content===t.content, c2.firstChild.textContent,"
              " host.lastElementChild.textContent, host.lastElementChild!==s].join(',')",
              "11,true,stamp,stamp,true");
}

/* document.currentScript is built from VALUES (a hostile src round-trips verbatim)
 * and answers hasAttribute; NULL clears it (a module runs with currentScript null). */
static void test_current_script_values_and_methods(void **state) {
    fixture *f = (fixture *)*state;
    js_set_current_script(f->ctx, "https://x.test/a'\n\"b.js", "text/javascript");
    EXPECT(f, "var c=document.currentScript;"
              "[c.getAttribute('src')===\"https://x.test/a'\\n\\\"b.js\", c.hasAttribute('src'),"
              " c.hasAttribute('data-x'), c.getAttribute('type')].join(',')",
              "true,true,false,text/javascript");
    js_set_current_script(f->ctx, NULL, NULL);
    EXPECT(f, "String(document.currentScript)", "null");
}

/* The executing <script> that exists in the document is handed out as the REAL element (remove(),
 * id, parentNode): x.com's router stream ends every chunk with document.currentScript.remove().
 * Each element is claimed once, so two identical inline scripts resolve in document order. */
static void test_current_script_is_the_real_element(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var a=document.createElement('script'); a.id='s1'; a.setAttribute('type','text/javascript'); document.body.appendChild(a);"
              "var b=document.createElement('script'); b.id='s2'; b.setAttribute('type','text/javascript'); document.body.appendChild(b); 1", "1");
    js_set_current_script(f->ctx, "", "text/javascript");
    EXPECT(f, "var c1=document.currentScript; c1.id+','+typeof c1.remove", "s1,function");
    EXPECT(f, "c1.remove(); !document.getElementById('s1')", "true");
    js_set_current_script(f->ctx, "", "text/javascript");
    EXPECT(f, "document.currentScript.id", "s2");
    js_set_current_script(f->ctx, NULL, NULL);
}

/* --- DOM Standard extras (js_dom_ext) --- */

static void test_ext_tree_navigation(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var g=document.getElementById('go'), m=document.getElementById('main');"
              "var d=document.createElement('div');"
              "[g.getRootNode()===document, g.isConnected, d.isConnected, d.getRootNode()===d,"
              " g.previousElementSibling.textContent, m.previousElementSibling===null,"
              " g.toggleAttribute('hidden'), g.hasAttribute('hidden'), g.toggleAttribute('hidden'),"
              " g.toggleAttribute('hidden', false), g.hasAttribute('hidden')].join(',')",
              "true,true,false,true,World,true,true,true,false,false,false");
}

static void test_ext_compare_document_position(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var m=document.getElementById('main'), g=document.getElementById('go'),"
              "    p=document.getElementsByTagName('p')[0], d=document.createElement('div');"
              "[m.compareDocumentPosition(m), m.compareDocumentPosition(g), g.compareDocumentPosition(m),"
              " p.compareDocumentPosition(g), g.compareDocumentPosition(p),"
              " (m.compareDocumentPosition(d) & 1)].join(',')", "0,20,10,4,2,1");
}

static void test_ext_shadow_root(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var h=document.getElementById('main'); var sr=h.attachShadow({mode:'open'});"
              "var s=document.createElement('slot'); sr.appendChild(s);"
              "var e='none'; try{ h.attachShadow({mode:'open'}); }catch(x){ e=x.name; }"
              "[h.shadowRoot===sr, sr.host===h, sr.mode, sr.firstChild===s, e,"
              " document.getElementById('go').attachShadow({mode:'closed'})!==null,"
              " document.getElementById('go').shadowRoot].join(',')",
              "true,true,open,true,NotSupportedError,true,");
}

static void test_ext_tree_walker_terminates(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var w=document.createTreeWalker(document.getElementById('main'), 1);"
              "var n=0, tags=[]; while(w.nextNode() && n++<100) tags.push(w.currentNode.tagName);"
              "var it=document.createNodeIterator(document.body, NodeFilter.SHOW_ELEMENT,"
              "  {acceptNode:function(x){ return x.tagName==='P'?NodeFilter.FILTER_ACCEPT:NodeFilter.FILTER_SKIP; }});"
              "var k=0, c; while((c=it.nextNode()) && k<100) k++;"
              "tags.length+'|'+tags[0]+'|'+k", "6|P|2");
}

static void test_ext_document_helpers(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var g=document.getElementById('go'); var c=document.importNode(g,true);"
              "var r=document.createRange(); r.selectNodeContents(document.body);"
              "var frag=r.createContextualFragment('<b id=\\\"cf\\\">x</b>');"
              "document.body.appendChild(frag);"
              "[c!==g, c.textContent, document.adoptNode(g)===g, document.getElementById('cf').textContent,"
              " document.elementFromPoint(1,1), typeof r.getBoundingClientRect().width].join(',')",
              "true,Go,true,x,,number");
}

/* spec/js_range.md: text at the top of a contextual fragment stays (Google's suggestions lost the
 * typed prefix), and the mutators leave the tree and the range where Firefox does. */
static void test_host_keys_edit_move_and_press(void **state) {
    fixture *f = (fixture *)*state;
#define KEY(k, t) jd_fire_event(f->ctx, DOM_NODE_NONE, "hostkey", k, 0, t)
    EXPECT(f, "document.body.innerHTML='<form id=f><a href=#z id=l>l</a><input id=i><input id=h type=hidden>"
              "<input id=c type=checkbox><button id=b>go</button><textarea id=t></textarea></form><p tabindex=-1 id=p>x</p>';"
              "var log=[], $=function(i){ return document.getElementById(i); };"
              "$('b').addEventListener('click',function(e){ log.push('b'); e.preventDefault(); });"
              "$('i').addEventListener('input',function(e){ log.push(e.inputType); }); $('i').focus(); 'x'", "x");
    assert_int_equal(KEY("a", "a"), 2);
    assert_int_equal(KEY("c", "c"), 2);
    assert_int_equal(KEY("ArrowLeft", ""), 2);
    assert_int_equal(KEY("b", "b"), 2);
    EXPECT(f, "$('i').value+$('i').selectionStart", "abc2");
    assert_int_equal(KEY("Delete", ""), 2);
    assert_int_equal(KEY("Home", ""), 2);
    assert_int_equal(KEY("Backspace", ""), 2);           /* nothing before the caret */
    assert_int_equal(KEY("Paste", "x\ny"), 2);
    EXPECT(f, "$('i').value+$('i').selectionStart+log.pop()+log.length", "x yab3insertFromPaste4");
    /* A paste the window made in its own field: the page sees the pasted text and may refuse it. */
    EXPECT(f, "var got=[]; $('i').addEventListener('paste',function(e){ got.push(e.clipboardData.getData('text'));"
              " if(got.length>1) e.preventDefault(); }); 'x'", "x");
    dom_node_id fld = dom_get_element_by_id(f->idx, "i");
    assert_int_equal(jd_fire_event(f->ctx, fld, "hostedit", "Paste\t5\t5", 0, "x yxyab"), 2);
    assert_int_equal(jd_fire_event(f->ctx, fld, "hostedit", "Paste\t10\t10", 0, "x yxyabzzz"), 0);
    EXPECT(f, "got.join()+$('i').value+log.pop()", "xy,zzzx yxyabinsertFromPaste");
    assert_int_equal(KEY("Enter", ""), 2);               /* the form's default button */
    EXPECT(f, "log.pop()", "b");
    assert_int_equal(KEY("Tab", ""), 0);                 /* hidden inputs are skipped */
    EXPECT(f, "document.activeElement.id", "c");
    assert_int_equal(KEY(" ", " "), 0);
    EXPECT(f, "String($('c').checked)", "true");
    assert_int_equal(KEY("Tab", ""), 0);
    assert_int_equal(KEY(" ", " "), 0);
    EXPECT(f, "document.activeElement.id+log.pop()", "bb");
    assert_int_equal(KEY("Tab", ""), 2);
    assert_int_equal(KEY("Enter", ""), 2);
    EXPECT(f, "JSON.stringify($('t').value)", "\"\\n\"");
    assert_int_equal(KEY("Tab", ""), 0);                 /* past the last one: the first */
    EXPECT(f, "document.activeElement.id", "l");
    assert_int_equal(KEY("Shift+Tab", ""), 2);
    EXPECT(f, "document.activeElement.id", "t");
    EXPECT(f, "$('p').focus(); document.activeElement.id", "p");
    assert_int_equal(KEY("Shift+Tab", ""), 2);           /* not in the order itself, but after t */
    EXPECT(f, "document.activeElement.id", "t");
#undef KEY
}

static void test_range_and_selection(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var rg=document.createRange(); rg.selectNodeContents(document.body);"
              "var bx=document.createElement('div'); bx.appendChild(rg.createContextualFragment('gato<b>s</b> y')); bx.innerHTML",
           "gato<b>s</b> y");
    EXPECT(f, "var p=document.createElement('p'); p.innerHTML='Hello <b>bold</b> world';"
              "var r1=new Range(); r1.setStart(p.firstChild,2); r1.setEnd(p.childNodes[1].firstChild,2);"
              "var h=document.createElement('i'); h.appendChild(r1.extractContents()); h.innerHTML+'|'+p.innerHTML+'|'+r1.startOffset+r1.collapsed",
           "llo <b>bo</b>|He<b>ld</b> world|1true");
    EXPECT(f, "document.body.appendChild(p); var sl=getSelection(); sl.setBaseAndExtent(p.lastChild,3,p.firstChild,1);"
              "[String(sl),sl.direction,sl.type,sl===document.getSelection()].join()", "eld wo,backward,Range,true");
    EXPECT(f, "var ce=document.createElement('div'); ce.setAttribute('contenteditable','true'); ce.textContent='ab';"
              "document.body.appendChild(ce); ce.focus(); document.activeElement===ce", "true");
    assert_int_equal(jd_fire_event(f->ctx, DOM_NODE_NONE, "hostkey", "c", 67, "c"), 2);
    assert_int_equal(jd_fire_event(f->ctx, DOM_NODE_NONE, "hostkey", "Backspace", 8, ""), 2);
    assert_int_equal(jd_fire_event(f->ctx, DOM_NODE_NONE, "hostkey", "d", 68, "d"), 2);
    EXPECT(f, "ce.innerHTML", "abd");
}

/* What the user selects in the window is the page's selection (spec/text_select.md). */
static void test_window_selection_reaches_page(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var w1=document.createElement('p'); w1.innerHTML='one two\\n  <b>one</b> two';"
              "var w2=document.createElement('p'); w2.textContent='three'; document.body.appendChild(w1); document.body.appendChild(w2);"
              "var sc=0; document.addEventListener('selectionchange',function(){ sc++; }); String(w1._h>0)", "true");
    js_result r;
    assert_int_equal(js_eval(f->ctx, "w1._h", 5, &r), JS_OK);
    dom_node_id h = (dom_node_id)atoi(r.value);
    js_result_free(&r);
    assert_int_equal(jd_fire_event(f->ctx, h, "hostselection", NULL, 0, "one two \x1fone two\nthr"), 1);
    (void)js_pump_jobs(f->ctx, 64);
    EXPECT(f, "var gs=getSelection(); [gs.anchorNode===w1.querySelector('b').firstChild,gs.anchorOffset,gs.focusNode===w2.firstChild,gs.focusOffset,gs.type].join()",
           "true,0,true,3,Range");
    EXPECT(f, "sc", "1");
    /* The window's text lacks a word of the page: the ends still are where they are. */
    EXPECT(f, "w2.textContent='three and a rather long line of text that goes on (4) four'; 1", "1");
    assert_int_equal(jd_fire_event(f->ctx, h, "hostselection", NULL, 0,
                                   "\x1fone two one two\nthree and a rather long line of text that goes on four"), 1);
    EXPECT(f, "String(gs).slice(-8)", "(4) four");
    assert_int_equal(jd_fire_event(f->ctx, DOM_NODE_NONE, "hostselection", NULL, 0, NULL), 1);
    EXPECT(f, "gs.rangeCount", "0");
}

/* A page that rebinds the global identifier `globalThis` (core-js style polyfills;
 * measured on openstreetmap.org) must not break the engine's own shims: they resolve
 * the real global through a tamper-proof binding captured at install. */
static void test_shims_survive_globalthis_rebinding(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var globalThis = { fake: true };"
              "var L=[]; document.addEventListener('click', function(){ L.push('doc'); });"
              "var g=document.getElementById('go'); g.addEventListener('click', function(){ L.push('el'); });"
              "localStorage.setItem('k','v');"
              "'ok'", "ok");
    dom_node_id h = (dom_node_id)0;
    js_result r;
    assert_int_equal(js_eval(f->ctx, "document.getElementById('go')._h", 32, &r), JS_OK);
    h = (dom_node_id)strtoull(r.value, NULL, 10);
    js_result_free(&r);
    assert_int_equal(jd_fire_click(f->ctx, h), 1);
    EXPECT(f, "L.join(',')+'|'+localStorage.getItem('k')", "el,doc|v");
    /* the binding itself cannot be replaced or shadowed */
    EXPECT(f, "var __G = 1; typeof __G", "object");
    /* a top-level `let __G` in a page script is rejected outright (non-configurable
     * global property), so it can never shadow the binding for later scripts */
    js_result lr;
    assert_int_not_equal(js_eval(f->ctx, "let __G = 2;", 12, &lr), JS_OK);
    js_result_free(&lr);
    EXPECT(f, "typeof __G + '|' + (__G.document === document)", "object|true");
}

/* Interfaces web code enumerates (webcomponents polyfills, DocumentType checks) exist
 * with their prototype chains, the global is a Window, and a <canvas> from
 * createElement / createElementNS answers getContext ('2d' only; webgl => null). */
static void test_interfaces_window_and_canvas(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "['DocumentType','CDATASection','ProcessingInstruction','Window','NamedNodeMap',"
              " 'Range','Selection','TreeWalker','NodeIterator','MediaQueryList','DOMRect']"
              ".map(function(n){ return typeof __G[n]; }).join(',')",
              "function,function,function,function,function,function,function,function,function,function,function");
    EXPECT(f, "[window instanceof Window, Object.create(CDATASection.prototype) instanceof Text,"
              " Object.create(DocumentType.prototype) instanceof Node, typeof Image].join(',')",
              "true,true,true,undefined");
    EXPECT(f, "var c=document.createElement('canvas'), x=document.createElementNS('http://www.w3.org/1999/xhtml','canvas');"
              "[typeof c.getContext('2d'), c.getContext('webgl'), typeof x.getContext('2d').fillRect,"
              " typeof document.createElement('div').getContext, c.width, c.height].join(',')",
              "object,,function,undefined,300,150");
}

/* Blob / File / FileReader / object URLs / structuredClone / MessageChannel (all
 * in-page: no network, no cross-window channel). */
static void test_ext_blob_family(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var b=new Blob(['ab', new Uint8Array([99,100])], {type:'text/plain'});"
              "var s=b.slice(1,3); var fl=new File(['xyz'],'n.txt',{type:'text/x'});"
              "var u=URL.createObjectURL(b);"
              "[b.size, b.type, s.size, fl.name, fl.size, fl instanceof Blob, u.indexOf('blob:')===0].join(',')",
              "4,text/plain,2,n.txt,3,true,true");
    EXPECT(f, "var out=[]; b.text().then(function(t){ out.push(t); });"
              "var fr=new FileReader(); fr.onload=function(){ out.push(fr.result); }; fr.readAsText(fl);"
              "'queued'", "queued");
    js_pump_jobs(f->ctx, 64);
    EXPECT(f, "__tickTimers(0); out.join('|')", "abcd|xyz");
    EXPECT(f, "var o={a:[1,{b:2}],d:new Date(5),m:new Map([[1,2]])}; var c=structuredClone(o);"
              "[c!==o, c.a[1].b, c.d.getTime(), c.m.get(1), c.a!==o.a].join(',')", "true,2,5,2,true");
    EXPECT(f, "var got=[]; var mc=new MessageChannel(); mc.port2.onmessage=function(e){ got.push(e.data.k); };"
              "mc.port1.postMessage({k:7}); __tickTimers(0); got.join(',')", "7");
}

/* matchMedia answers for the viewport innerWidth reports, and says so when it changes (Facebook picked
 * its wide layout in a 1012px window because the two disagreed). */
static void test_match_media_follows_the_real_viewport(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "[innerWidth, matchMedia('(min-width:1100px)').matches].join()", "1920,true");
    assert_int_equal(jt_viewport_hint(f->ctx, 1012, 0), JD_OK);
    EXPECT(f, "[innerWidth, matchMedia('(min-width:1100px)').matches, matchMedia('(max-width: 1012px)').matches].join()",
              "1012,false,true");
    EXPECT(f, "var ch=[], mq=matchMedia('(max-width: 800px)'); mq.addEventListener('change',function(e){ ch.push(e.matches); });"
              "mq.addListener(function(e){ ch.push(e.media); }); __mqTick(); ch.length", "0");
    assert_int_equal(jt_viewport_hint(f->ctx, 700, 0), JD_OK);
    EXPECT(f, "__mqTick(); __mqTick(); ch.join()+mq.matches", "true,(max-width: 800px)true");
}

/* Live collections hold the document's elements only: a form React replaced stayed document.forms[0]. */
static void test_collections_hold_connected_elements_in_order(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var a=document.createElement('form'), b=document.createElement('form'); a.id='fa'; b.id='fb'; b.className='k z';"
              "var n0=document.forms.length; document.body.appendChild(a); document.body.insertBefore(b,document.body.firstChild);"
              "var o=[n0, document.forms.length, document.forms[0]===b, document.getElementsByClassName('z k')[0]===b];"
              "document.body.removeChild(b); b.className=''; o.push(document.forms.length, document.forms[0]===a,"
              " document.getElementsByClassName('k').length); o.join()", "1,3,true,true,2,false,0");
}

static void pump_ticks(fixture *f, int n);

/* The host's own tasks never go through a timer the page replaced: Facebook swaps window.setTimeout and
 * a MessageChannel post of React's scheduler was lost, which stopped the whole application. */
static void test_host_tasks_survive_a_replaced_timer(void **state) {
    fixture *f = (fixture *)*state;
    assert_int_equal(jt_enable_open(f->ctx), JD_OK);
    EXPECT(f, "var got=[]; window.setTimeout=function(){ return 0; };"
              "var mc=new MessageChannel(); mc.port2.onmessage=function(e){ got.push(e.data); }; mc.port1.postMessage('port');"
              "window.addEventListener('message',function(e){ got.push(e.data); }); window.postMessage('self','*'); 0", "0");
    pump_ticks(f, 3);
    EXPECT(f, "got.sort().join()", "port,self");
}

/* element.attributes is array-like: the generic Array methods ask `0 in attributes` first. */
static void test_attributes_is_array_like(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var d=document.createElement('div'); d.setAttribute('a','1'); d.setAttribute('b','2');"
              "[].map.call(d.attributes,function(x){ return x.name+x.value; }).join()+','+(2 in d.attributes)+','+('length' in d.attributes)",
              "a1,b2,false,true");
}

/* insertAdjacent* at the four positions, text included (was a no-op stub). */
static void test_ext_insert_adjacent(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var g=document.getElementById('go'), m=document.getElementById('main');"
              "var e=document.createElement('em'); e.textContent='E';"
              "g.insertAdjacentElement('afterend', e);"
              "g.insertAdjacentHTML('beforeend', ' tail <b>B</b>');"
              "g.insertAdjacentHTML('afterbegin', '<i>I</i> ');"
              "g.insertAdjacentText('beforebegin', 'pre');"
              "[g.textContent, g.nextElementSibling===e, m.textContent.indexOf('preI Go')>=0,"
              " (function(){ try{ g.insertAdjacentElement('bogus', e); return 'none'; }catch(x){ return x.name; } })()].join('|')",
              "I Go tail B|true|true|SyntaxError");
}

/* Interface prototypes carry real methods/accessors that delegate to the wrapper:
 * what Shadow DOM / instrumentation polyfills capture (youtube webcomponents-sd). */
static void test_ext_prototype_delegation(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var m=document.getElementById('main'), x=document.createElement('u'), L=[];"
              "var nativeAdd=EventTarget.prototype.addEventListener;"
              "nativeAdd.call(window,'ping',function(){ L.push('w'); });"
              "window.dispatchEvent(new Event('ping'));"
              "Node.prototype.appendChild.call(m, x);"
              "var d=Object.getOwnPropertyDescriptor(Node.prototype,'textContent');"
              "var p=Object.getOwnPropertyDescriptor(Node.prototype,'parentNode');"
              "[L.join(), m.lastElementChild===x, typeof d.get, p.get.call(x)===m,"
              " typeof Element.prototype.setAttribute, typeof Element.prototype.querySelectorAll].join(',')",
              "w,true,function,true,function,function");
}

/* Intl surface formatjs/Next.js touch at startup (duckduckgo): supportedLocalesOf
 * on every constructor, Locale, DisplayNames, Segmenter -- identity-neutral (en-US). */
static void test_intl_surface(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "[Intl.NumberFormat.supportedLocalesOf(['en-US','fr']).length,"
              " Intl.DateTimeFormat.supportedLocalesOf('en').join(),"
              " typeof Intl.PluralRules.supportedLocalesOf, new Intl.Locale('en-US').language,"
              " new Intl.DisplayNames(['en'],{type:'region'}).of('US'),"
              " [...new Intl.Segmenter('en',{granularity:'grapheme'}).segment('ab')].length,"
              " Intl.getCanonicalLocales('EN-us').join()].join('|')",
              "2|en|function|en|US|2|en-US");
}

/* Lifecycle listeners get a real event object (Bootstrap's EventHandler does
 * Object.defineProperty(event, ...) -- it threw "not an object" on openstreetmap),
 * fired in lifecycle order: DOMContentLoaded before load, handleEvent objects too. */
static void test_lifecycle_listeners_get_event(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var L=[];"
              "window.addEventListener('load', function(e){ Object.defineProperty(e,'x',{value:1});"
              "  L.push(e.type+':'+(e.target===document)+':'+(e.currentTarget===window)+':'+e.x); });"
              "document.addEventListener('DOMContentLoaded', {handleEvent:function(e){ L.push(e.type+':'+(e.target===document)); }});"
              "window.onload=function(e){ L.push('on:'+(e&&e.type)); };"
              "__fireDeferred(); L.join('|')",
              "DOMContentLoaded:true|load:true:true:1|on:load");
}

/* HTML 8.4.5: readyState is 'loading' while scripts run, 'interactive' at the first
 * readystatechange + DOMContentLoaded, 'complete' at the second readystatechange + load.
 * YouTube/reddit gate their bootstrap on readyState and never started while it stayed 'loading'. */
static void test_ready_state_walks_loading_interactive_complete(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var L=[document.readyState];"
              "document.addEventListener('readystatechange', function(){ L.push('rsc:'+document.readyState); });"
              "document.onreadystatechange=function(){ L.push('on:'+document.readyState); };"
              "document.addEventListener('DOMContentLoaded', function(){ L.push('dcl:'+document.readyState); });"
              "window.addEventListener('load', function(){ L.push('load:'+document.readyState); });"
              "__fireDeferred(); L.join('|')+'|end:'+document.readyState",
              "loading|rsc:interactive|on:interactive|dcl:interactive|rsc:complete|on:complete|load:complete|end:complete");
}

/* CE reactions are processed at the end of EVERY API call, also those made from inside a
 * callback: Polymer stamps its template in connectedCallback and the stamped child's
 * connectedCallback (ytd-page-manager.ready registers PAGE_TOKEN) must have run before the
 * parent's callback goes on. A flush guard that swallowed nested insertions starved YouTube. */
static void test_custom_element_reactions_nest(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var L=[];"
              "class Kid extends HTMLElement{ connectedCallback(){ L.push('kid'); } }"
              "class Par extends HTMLElement{ connectedCallback(){ L.push('par-start');"
              "  var k=document.createElement('x-kid'); this.appendChild(k); L.push('par-end'); } }"
              "customElements.define('x-kid',Kid); customElements.define('x-par',Par);"
              "document.body.appendChild(document.createElement('x-par')); L.join('|')",
              "par-start|kid|par-end");
}

/* Polymer stamps a template: importNode(template.content, true) yields a real fragment that the
 * insertion empties, so the children it carried must be reacted to, not the (now empty) fragment. */
static void test_custom_element_reactions_through_template_fragment(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var L=[];"
              "class Kid extends HTMLElement{ connectedCallback(){ L.push('kid'); } }"
              "class Par extends HTMLElement{ connectedCallback(){ L.push('par-start');"
              "  var t=document.createElement('template'); t.innerHTML='<x-kid></x-kid><b></b>';"
              "  this.appendChild(document.importNode(t.content,true)); L.push('par-end'); } }"
              "customElements.define('x-kid',Kid); customElements.define('x-par',Par);"
              "document.body.appendChild(document.createElement('x-par')); L.join('|')",
              "par-start|kid|par-end");
}

/* ShadyDOM (noPatch) reads a fragment through the NATIVE accessors it captured
 * (__shady_native_firstChild) after swapping the fragment's prototype to its own ShadowRoot.
 * The own member deferred to the new prototype, whose getter called the native accessor, which
 * found the own member again: a stack overflow, and an empty fragment (YouTube lost its masthead
 * because no <slot> was ever found). The nested call must reach the engine's own implementation. */
static void test_fragment_proto_swap_native_reentry(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var t=document.createElement('template'); t.innerHTML='<div id=\"a\"><slot name=\"s\"></slot></div><p id=\"b\"></p>';"
              "var fr=document.importNode(t.content,true);"
              "var nat=Object.getOwnPropertyDescriptor(Node.prototype,'firstChild').get;"
              "var SR=function(){}; SR.prototype=Object.create(Object.getPrototypeOf(fr));"
              "Object.defineProperty(SR.prototype,'firstChild',{configurable:true,get:function(){ return nat.call(this); }});"
              "Object.defineProperty(SR.prototype,'querySelectorAll',{configurable:true,value:function(s){ return Element.prototype.querySelectorAll.call(this,s); }});"
              "fr.__proto__=SR.prototype;"
              "var r; try{ r=[fr.firstChild.id, fr.querySelectorAll('slot').length].join(); }catch(e){ r='ERR '+e.name; } r",
              "a,1");
}

/* A timer tick on an UNCHANGED document must not rescan it: the full custom-element flush ran
 * querySelectorAll('*') plus a reconcile of every live element on every tick (YouTube: ~500
 * scans of ~1200 nodes, a third of the load). A mutation after the quiet ticks still reacts. */
static void test_custom_element_tick_skips_unchanged_document(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "globalThis.scans=0; var oq=document.querySelectorAll;"
              "document.querySelectorAll=function(s){ if(s==='*') scans++; return oq.call(document,s); };"
              "var L=[]; class A extends HTMLElement{ connectedCallback(){ L.push('a'); } }"
              "customElements.define('x-a',A); document.body.appendChild(document.createElement('x-a'));"
              "__tickTimers(0); var base=scans;"
              "for(var i=0;i<50;i++) __tickTimers(0);"
              "[scans-base, L.length].join()", "0,1");
    EXPECT(f, "var d=document.createElement('div'); d.innerHTML='<x-a></x-a>'; document.body.appendChild(d);"
              "__tickTimers(0); L.length", "2");
}

/* With hundreds of definitions (YouTube defines ~900 ytd-* names) a subtree inserted later must
 * still find the custom element deep inside it: the lookup cannot depend on one selector list
 * that names every definition. */
static void test_custom_element_found_in_subtree_with_many_definitions(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var L=[];"
              "for(var i=0;i<400;i++){ (function(i){ customElements.define('x-e'+i, class extends HTMLElement{"
              "  connectedCallback(){ L.push(i); } }); })(i); }"
              "var d=document.createElement('div'); d.innerHTML='<p><x-e399></x-e399><x-e0></x-e0></p>';"
              "document.body.appendChild(d); L.join(',')",
              "399,0");
}

/* HTMLAnchorElement URL decomposition (HTML 4.6.3): YouTube routes on a.pathname and died on
 * "cannot read property 'startsWith' of undefined". Other elements have no such members. */
static void test_anchor_url_decomposition(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var a=document.createElement('a'); a.href='https://ex.test:8080/p/q?x=1#h';"
              "[a.protocol,a.host,a.hostname,a.port,a.pathname,a.search,a.hash,a.origin,"
              " typeof document.createElement('div').pathname].join('|')",
              "https:|ex.test:8080|ex.test|8080|/p/q|?x=1|#h|https://ex.test:8080|undefined");
}

/* Fake host fetch: records what crossed to the parent and answers 200 JSON. */
typedef struct { char method[16]; char url[256]; char body[256]; char headers[256]; int calls; char raw[512]; size_t raw_len; } fake_net;
static int fake_fetch(void *ctx, const char *method, const char *url, const char *body,
                      size_t body_len, const char *req_headers, int *out_status, char **out_body, size_t *out_len,
                      char **out_ctype, char **out_headers) {
    static const char RH[] = "ETag: \"abc\"\nX-Total: 7\nContent-Type: application/json\n";
    if (out_headers != NULL && (*out_headers = (char *)malloc(sizeof RH)) != NULL) memcpy(*out_headers, RH, sizeof RH);
    fake_net *n = (fake_net *)ctx;
    n->calls++;
    n->raw_len = body_len < sizeof n->raw ? body_len : sizeof n->raw;
    if (n->raw_len != 0) memcpy(n->raw, body, n->raw_len);
    snprintf(n->method, sizeof n->method, "%s", method);
    snprintf(n->url, sizeof n->url, "%s", url);
    snprintf(n->headers, sizeof n->headers, "%s", req_headers ? req_headers : "");
    snprintf(n->body, sizeof n->body, "%.*s", (int)(body_len < 255 ? body_len : 255), body ? body : "");
    static const char R[] = "{\"ok\":1}";
    *out_status = 200;
    *out_body = (char *)malloc(sizeof R);
    *out_ctype = (char *)malloc(sizeof "application/json");
    if (*out_body == NULL || *out_ctype == NULL) return -1;
    memcpy(*out_body, R, sizeof R);
    memcpy(*out_ctype, "application/json", sizeof "application/json");
    *out_len = sizeof R - 1;
    return 0;
}

/* Trusted fetch speaks the Fetch Standard's classes: a Request as input (method/body
 * carried), Response instances (blob/clone/headers), Response as a pure container
 * (new Response(blob).text()), an already-aborted signal rejects with AbortError
 * without touching the network. */
static void test_trusted_fetch_request_response(void **state) {
    fixture *f = (fixture *)*state;
    fake_net net; memset(&net, 0, sizeof net);
    assert_int_equal(jd_install_xhr(f->ctx, fake_fetch, &net), JD_OK);
    EXPECT(f, "var out=[]; var rq=new Request('https://a.test/x',{method:'POST',body:'p=1',headers:{'X-A':'1'}});"
              "fetch(rq).then(function(r){ out.push(r instanceof Response, r.status, r.headers.get('content-type'));"
              "  return r.clone().json(); }).then(function(j){ out.push(j.ok); });"
              "new Response(new Blob(['hi'])).text().then(function(t){ out.push(t); });"
              "var ac=new AbortController(); ac.abort();"
              "fetch('https://a.test/y',{signal:ac.signal}).catch(function(e){ out.push(e.name); });"
              "[rq.method, rq.url, rq.headers.get('x-a'), typeof Response.json].join(',')",
              "POST,https://a.test/x,1,function");
    js_pump_jobs(f->ctx, 64);
    EXPECT(f, "out.join(',')", "true,200,application/json,AbortError,hi,1");
    assert_int_equal(net.calls, 1);
    assert_string_equal(net.method, "POST");
    assert_string_equal(net.body, "p=1");
}

/* The browser's own media controls: the button toggles, a press on the track goes there. */
static void test_host_media_controls(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "globalThis.m=document.createElement('audio'); document.body.appendChild(m); m.log=[]; "
              "Object.defineProperty(m,'paused',{value:true,writable:true}); Object.defineProperty(m,'duration',{value:8}); Object.defineProperty(m,'ended',{value:false});"
              "Object.defineProperty(m,'currentTime',{set:function(v){ m.log.push(v); }}); m.play=function(){ m.log.push('play'); m.paused=false; }; m.pause=function(){ m.log.push('pause'); m.paused=true; }; 0", "0");
    js_result r;
    assert_int_equal(run(f, "m._h", &r), JS_OK);
    dom_node_id id = (dom_node_id)atoi(r.value);
    js_result_free(&r);
    (void)jd_fire_event(f->ctx, id, "hostmedia", "", -1, NULL);
    (void)jd_fire_event(f->ctx, id, "hostmedia", "", -1, NULL);
    (void)jd_fire_event(f->ctx, id, "hostmedia", "", 2500, NULL);
    EXPECT(f, "m.log.join()", "play,pause,2");
    EXPECT(f, "m.volume=0.5; m.muted=false; 0", "0");
    (void)jd_fire_event(f->ctx, id, "hostmedia", "", -2, NULL);
    EXPECT(f, "m.muted+','+m.volume", "true,0.5");
    (void)jd_fire_event(f->ctx, id, "hostmedia", "", 27500, NULL);
    EXPECT(f, "m.muted+','+m.volume", "false,0.75");
    EXPECT(f, "m.volume=0; m.muted=true; 0", "0");
    (void)jd_fire_event(f->ctx, id, "hostmedia", "", -2, NULL);
    EXPECT(f, "m.muted+','+m.volume", "false,1");
    EXPECT(f, "m.log.length", "3");
}

/* HTML 4.8.11.13, .8: levels are state, not attributes; a change is told once, later, and a bad one throws. */
static void test_media_levels(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "globalThis.v=document.createElement('video'); v.n=[]; ['volumechange','ratechange'].forEach(function(t){ v.addEventListener(t,function(){ v.n.push(t); }); });"
              "v.muted=true; v.muted=true; v.volume=0.25; v.playbackRate=2; v.n.length+','+v.hasAttribute('muted')+','+v.volume", "0,false,0.25");
    EXPECT(f, "__tickTimers(5); v.n.join()", "volumechange,volumechange,ratechange");
    EXPECT(f, "var o=[]; [function(){ v.volume=2; },function(){ v.volume=NaN; },function(){ v.playbackRate=-1; }].forEach(function(q){ try{ q(); }catch(e){ o.push(e.name); } }); o.join()+v.volume",
           "IndexSizeError,TypeError,NotSupportedError0.25");
    EXPECT(f, "document.body.innerHTML='<video muted></video>'; document.querySelector('video').muted", "true");
}

/* Fetch 4.3: a blob: or data: URL is answered here, never by the network; a revoked one is an error. */
static void test_fetch_of_blob_and_data_urls(void **state) {
    fixture *f = (fixture *)*state;
    fake_net net; memset(&net, 0, sizeof net);
    assert_int_equal(jd_install_xhr(f->ctx, fake_fetch, &net), JD_OK);
    EXPECT(f, "globalThis.o=[]; var u=URL.createObjectURL(new Blob([new Uint8Array([1,0,255])],{type:'a/b'}));"
              "fetch(u).then(function(r){ o.push(r.status+r.headers.get('content-type')); return r.arrayBuffer(); }).then(function(b){ o.push(new Uint8Array(b).join('.')); });"
              "fetch('data:text/html;base64,aMOp').then(function(r){ return r.text(); }).then(function(t){ o.push(t); });"
              "fetch('data:,a%20b%ff').then(function(r){ o.push(r.headers.get('content-type')); return r.arrayBuffer(); }).then(function(b){ o.push(new Uint8Array(b).join('.')); });"
              "var v=URL.createObjectURL(new Blob(['x'])); URL.revokeObjectURL(v); fetch(v).catch(function(e){ o.push(e.name); });"
              "fetch('data:text/plain;base64,*').catch(function(e){ o.push('bad '+e.name); });"
              "fetch(u,{method:'POST',body:'q'}).catch(function(e){ o.push('post '+e.name); }); 0", "0");
    pump_ticks(f, 3);
    EXPECT(f, "o.sort().join('|')", "1.0.255|200a/b|97.32.98.255|TypeError|bad TypeError|h\xc3\xa9|post TypeError|text/plain;charset=US-ASCII");
    EXPECT(f, "var x=new XMLHttpRequest(); x.open('GET',u,false); x.send(); var y=new XMLHttpRequest(); y.open('GET',u); y.responseType='arraybuffer';"
              "y.onload=function(){ o=[y.status,y.response instanceof ArrayBuffer,y.response.byteLength,y.getResponseHeader('content-type')]; }; y.send(); x.status", "200");
    pump_ticks(f, 3);
    EXPECT(f, "o.join()", "200,true,3,a/b");
    assert_int_equal(net.calls, 0);
}

/* Fetch 2.2.5 "extract a body": bytes cross untouched (a protobuf POST was decoded as UTF-8 text and
 * reCAPTCHA answered "Invalid API parameter(s)"), FormData is multipart, and each kind has its type. */
static void test_trusted_request_bodies(void **state) {
    fixture *f = (fixture *)*state;
    fake_net net; memset(&net, 0, sizeof net);
    assert_int_equal(jd_install_xhr(f->ctx, fake_fetch, &net), JD_OK);
    static const char bytes[] = { 1, 0, (char)0xff, (char)0x80, 'z' };
    EXPECT(f, "var x=new XMLHttpRequest(); x.open('POST','https://a.test/p',false);"
              "x.setRequestHeader('Content-Type','application/x-protobuffer');"
              "x.send(new Uint8Array([9,1,0,255,128,122,9]).subarray(1,6)); x.status", "200");
    assert_int_equal(net.raw_len, sizeof bytes);
    assert_memory_equal(net.raw, bytes, sizeof bytes);
    assert_string_equal(net.headers, ":xhr\nContent-Type: application/x-protobuffer\n");
    EXPECT(f, "fetch('https://a.test/p',{method:'POST',body:new Uint8Array([1,0,255,128,122]).buffer}); 0", "0");
    assert_int_equal(net.raw_len, sizeof bytes);
    assert_memory_equal(net.raw, bytes, sizeof bytes);
    EXPECT(f, "fetch('https://a.test/p',{method:'POST',body:new Blob([new Uint8Array([1,0,255,128,122])],{type:'a/b'})}); 0", "0");
    assert_memory_equal(net.raw, bytes, sizeof bytes);
    assert_string_equal(net.headers, ":fetch\ncontent-type: a/b\n");
    EXPECT(f, "fetch('https://a.test/p',{method:'POST',body:'s'}); 0", "0");
    assert_string_equal(net.headers, ":fetch\ncontent-type: text/plain;charset=UTF-8\n");
    EXPECT(f, "fetch('https://a.test/p',{method:'POST',body:new URLSearchParams({a:'b'})}); 0", "0");
    assert_string_equal(net.headers, ":fetch\ncontent-type: application/x-www-form-urlencoded;charset=UTF-8\n");
    EXPECT(f, "var fd=new FormData(); fd.append('k','v'); fd.append('up',new File(['xy'],'n.txt',{type:'text/x'}));"
              "fetch('https://a.test/p',{method:'POST',body:fd}); 0", "0");
    net.raw[net.raw_len < sizeof net.raw ? net.raw_len : sizeof net.raw - 1] = '\0';
    char *b = strstr(net.headers, "boundary=");
    assert_non_null(b);
    assert_non_null(strstr(net.headers, ":fetch\ncontent-type: multipart/form-data; boundary="));
    char want[1024], bd[128];
    snprintf(bd, sizeof bd, "%.*s", (int)strcspn(b + 9, "\n"), b + 9);
    snprintf(want, sizeof want,
             "--%s\r\nContent-Disposition: form-data; name=\"k\"\r\n\r\nv\r\n"
             "--%s\r\nContent-Disposition: form-data; name=\"up\"; filename=\"n.txt\"\r\nContent-Type: text/x\r\n\r\nxy\r\n"
             "--%s--\r\n", bd, bd, bd);
    assert_string_equal(net.raw, want);
}

/* isEqualNode (DOM 4.4): same type, name, attribute SET (order-free) and equal
 * children, recursively; isSameNode is identity. Next.js head reconciliation. */
static void test_ext_is_equal_node(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "function mk(h){ var d=document.createElement('div'); d.innerHTML=h; return d.firstElementChild; }"
              "var a=mk('<meta name=\"x\" content=\"1\">'), b=mk('<meta content=\"1\" name=\"x\">'),"
              "    c=mk('<meta name=\"x\" content=\"2\">'), p=mk('<p>t<b>u</b></p>'), q=mk('<p>t<b>u</b></p>'),"
              "    r=mk('<p>t<b>v</b></p>');"
              "[a.isEqualNode(b), a.isEqualNode(c), p.isEqualNode(q), p.isEqualNode(r), a.isEqualNode(null),"
              " a.isSameNode(a), a.isSameNode(b)].join(',')",
              "true,false,true,false,false,true,false");
}

/* Real Text/Comment nodes (spec/dom.md 9, spec/js_dom.md 7h): childNodes/firstChild/
 * siblings see text, createTextNode inserts and renders, data setters write through,
 * append() accepts strings, splitText, TreeWalker SHOW_TEXT. */
static void test_text_nodes_are_real(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var p=document.createElement('p'); p.innerHTML='t<b>u</b><!--c-->v';"
              "var cn=p.childNodes;"
              "[cn.length, cn[0].nodeType, cn[0].data, cn[0].nodeName, cn[2].nodeType, cn[2].data,"
              " p.firstChild===cn[0], cn[0].nextSibling===cn[1], cn[3].previousSibling===cn[2],"
              " p.lastChild.nodeValue, cn[0].parentNode===p, cn[0] instanceof Text, cn[2] instanceof Comment,"
              " p.children.length].join(',')",
              "4,3,t,#text,8,c,true,true,true,v,true,true,true,1");
    EXPECT(f, "var x=document.createTextNode('X'); p.appendChild(x); x.data='Y';"
              "p.append('Z', document.createComment('k')); p.firstChild.textContent='T';"
              "[p.textContent, p.childNodes.length, x.length, p.lastChild.nodeType].join(',')",
              "TuvYZ,7,1,8");
    EXPECT(f, "var s=document.createElement('span'); s.textContent='hello'; var t=s.firstChild;"
              "var tail=t.splitText(2);"
              "[t.data, tail.data, s.childNodes.length, t.nextSibling===tail].join(',')",
              "he,llo,2,true");
    EXPECT(f, "var w=document.createTreeWalker(p, NodeFilter.SHOW_TEXT), out=[];"
              "while(w.nextNode()) out.push(w.currentNode.data); out.join('|')",
              "T|u|v|Y|Z");
    EXPECT(f, "var m=document.getElementById('main'); var tn=document.createTextNode('tail-text');"
              "m.appendChild(tn); [m.textContent.indexOf('tail-text')>=0, m.contains(tn),"
              " tn.compareDocumentPosition(m)&8?1:0].join(',')", "true,true,1");
}

/* navigator.sendBeacon (trusted only): queued POST through the same gated host
 * call, sent after the current task; true when queued, false for a non-URL. */
static void test_trusted_send_beacon(void **state) {
    fixture *f = (fixture *)*state;
    fake_net net; memset(&net, 0, sizeof net);
    /* this fixture has no js_env, so stand in a bare navigator */
    EXPECT(f, "__G.navigator={}; typeof navigator.sendBeacon", "undefined");   /* untrusted */
    assert_int_equal(jd_install_xhr(f->ctx, fake_fetch, &net), JD_OK);
    EXPECT(f, "[navigator.sendBeacon('https://a.test/b', new URLSearchParams({k:'v'})),"
              " navigator.sendBeacon('')].join(',')", "true,false");
    assert_int_equal(net.calls, 0);                          /* not sent inline */
    EXPECT(f, "__tickTimers(0); 1", "1");
    assert_int_equal(net.calls, 1);
    assert_string_equal(net.method, "POST");
    assert_string_equal(net.url, "https://a.test/b");
    assert_string_equal(net.body, "k=v");
}

/* The real navigator is non-extensible (anti-fp), yet analytics code patches it the way it
 * would a normal object: `navigator.sendBeacon = function(){...}` (old.reddit's bootstrap
 * module). A plain data property on the prototype made that strict-mode write throw
 * "object is not extensible"; an accessor with a setter takes the override without
 * making the navigator extensible. */
static void test_trusted_send_beacon_can_be_patched(void **state) {
    fixture *f = (fixture *)*state;
    fake_net net; memset(&net, 0, sizeof net);
    EXPECT(f, "__G.navigator=Object.preventExtensions(Object.create({})); typeof navigator", "object");
    assert_int_equal(jd_install_xhr(f->ctx, fake_fetch, &net), JD_OK);
    EXPECT(f, "(function(){'use strict'; var o=navigator.sendBeacon;"
              " navigator.sendBeacon=function(){return 'patched';};"
              " return navigator.sendBeacon()+','+typeof o;})()", "patched,function");
    /* the navigator itself stays non-extensible, and no own property appeared */
    EXPECT(f, "[Object.isExtensible(navigator),Object.keys(navigator).length].join(',')", "false,0");
}

/* Request headers the page sets reach the host fetch: XHR.setRequestHeader (repeated names
 * combine) and fetch() init.headers / a Request's headers. Before this setRequestHeader was a
 * no-op, so no Accept/Content-Type/CSRF header ever left the page (reddit's login partial
 * answers 406 to a bare Accept). */
static void test_trusted_request_headers_cross_to_host(void **state) {
    fixture *f = (fixture *)*state;
    fake_net net; memset(&net, 0, sizeof net);
    assert_int_equal(jd_install_xhr(f->ctx, fake_fetch, &net), JD_OK);
    EXPECT(f, "(function(){ var x=new XMLHttpRequest(); x.open('GET','https://a.test/p');"
              " x.setRequestHeader('Accept','text/vnd.reddit.partial+html');"
              " x.setRequestHeader('X-T','1'); x.setRequestHeader('x-t','2'); x.send(); return 'sent'; })()", "sent");
    assert_string_equal(net.headers, ":xhr\nAccept: text/vnd.reddit.partial+html\nX-T: 1, 2\n");
    EXPECT(f, "(function(){ fetch('https://a.test/q',{method:'POST',body:'{}',"
              "headers:{'Content-Type':'application/json','X-Csrf':'tok'}}); return 'sent'; })()", "sent");
    assert_non_null(strstr(net.headers, "content-type: application/json"));
    assert_non_null(strstr(net.headers, "x-csrf: tok"));
    EXPECT(f, "(function(){ fetch('https://a.test/r'); return 'sent'; })()", "sent");
    assert_string_equal(net.headers, ":fetch\n");
}

/* XMLHttpRequest is an EventTarget with the whole lifecycle (YouTube's loader calls
 * d.addEventListener("loadend", ...) and died with "not a function"), exposes the response
 * headers, an upload target, and abort(). Events of an async request arrive after send();
 * the result fields are settled by then. */
static void test_trusted_xhr_event_target_and_response_headers(void **state) {
    fixture *f = (fixture *)*state;
    fake_net net; memset(&net, 0, sizeof net);
    assert_int_equal(jd_install_xhr(f->ctx, fake_fetch, &net), JD_OK);
    EXPECT(f, "(function(){ var x=new XMLHttpRequest(); window.__ev=[];"
              " x.addEventListener('loadstart',function(){__ev.push('ls')});"
              " x.addEventListener('readystatechange',function(){__ev.push('rs'+x.readyState)});"
              " x.addEventListener('progress',function(){__ev.push('pr')});"
              " x.addEventListener('load',function(){__ev.push('ld')});"
              " x.onloadend=function(){__ev.push('le')};"
              " x.open('GET','https://a.test/p'); x.send();"
              " return [typeof x.addEventListener, typeof x.upload.addEventListener, x.status, x.readyState,"
              " x.getResponseHeader('X-Total'), x.getResponseHeader('etag'), x.getAllResponseHeaders().indexOf('x-total: 7')>=0,"
              " x.responseText.length>0, __ev.join('+')].join(','); })()",
           "function,function,200,4,7,\"abc\",true,true,rs1");   /* only open()'s rs1 so far: the rest is deferred */
    EXPECT(f, "(function(){ var x=new XMLHttpRequest(), L=[];"
              " x.addEventListener('abort',function(){L.push('abort')}); x.addEventListener('load',function(){L.push('load')});"
              " x.addEventListener('loadend',function(){L.push('end')}); x.open('GET','https://a.test/p'); x.send(); x.abort();"
              " return L.join(',')+':'+x.readyState+':'+x.status; })()", "abort,end:0:0");
    EXPECT(f, "(function(){ var x=new XMLHttpRequest(), L=[]; x.open('GET','https://a.test/p',false);"
              " x.onload=function(){L.push('load:'+x.readyState)}; x.onreadystatechange=function(){L.push('rs'+x.readyState)};"
              " x.send(); return L.join(','); })()", "rs2,rs3,rs4,load:4");
    EXPECT(f, "(function(){ var x=new XMLHttpRequest(); x.open('POST','https://a.test/p'); x.send('a=1');"
              " try{ x.setRequestHeader('X-A','1'); return 'no-throw'; }catch(e){ return e.name; } })()", "InvalidStateError");
}

static void test_trusted_fetch_exposes_response_headers(void **state) {
    fixture *f = (fixture *)*state;
    fake_net net; memset(&net, 0, sizeof net);
    assert_int_equal(jd_install_xhr(f->ctx, fake_fetch, &net), JD_OK);
    EXPECT(f, "(function(){ window.__r=''; fetch('https://a.test/q').then(function(r){"
              " window.__r=[r.status,r.ok,r.headers.get('x-total'),r.headers.get('ETag'),r.headers.get('content-type')].join('|'); });"
              " return 'started'; })()", "started");
    js_pump_jobs(f->ctx, 64);
    EXPECT(f, "__r", "200|true|7|\"abc\"|application/json");
}

/* XMLSerializer.serializeToString serializes elements, text and DocumentFragments. faceplate-partial
 * (reddit's partial loader) feeds it a fragment and used to get "" back. */
static void test_xml_serializer_covers_fragments_and_text(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "(function(){ var p=document.createElement('p'); p.innerHTML='<i>q</i> &amp; r';"
              " return new XMLSerializer().serializeToString(p); })()", "<p><i>q</i> &amp; r</p>");
    EXPECT(f, "(function(){ var fr=document.createDocumentFragment(), a=document.createElement('a'), b=document.createElement('b');"
              " a.setAttribute('href','/x'); fr.appendChild(a); fr.appendChild(document.createTextNode('1 < 2')); fr.appendChild(b);"
              " return new XMLSerializer().serializeToString(fr); })()", "<a href=\"/x\"></a>1 &lt; 2<b></b>");
    EXPECT(f, "new XMLSerializer().serializeToString(document.createTextNode('a<b'))", "a&lt;b");
    EXPECT(f, "new XMLSerializer().serializeToString(null)", "");
}

/* --- Custom Elements v1 (spec/js_custom_elements.md) --- */

/* The constructor runs when the page creates an element it has defined. */
static void test_ce_create_runs_constructor(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "(function(){ class XBox extends HTMLElement { constructor(){ super(); this.delegate={k:1}; } }"
              " customElements.define('x-box', XBox); var e=document.createElement('x-box');"
              " return [e instanceof XBox, e instanceof HTMLElement, e.delegate&&e.delegate.k,"
              " e.tagName.toLowerCase(), customElements.get('x-box')===XBox, e.constructor===XBox].join(','); })()",
           "true,true,1,x-box,true,true");
}

/* An element already in the document is upgraded when its tag gets defined. */
static void test_ce_define_upgrades_existing(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "(function(){ document.getElementById('main').innerHTML='<x-up id=\"u1\" a=\"1\"></x-up>';"
              " var seen=[]; class XUp extends HTMLElement { constructor(){ super(); this.ran=1; }"
              " static get observedAttributes(){ return ['a']; }"
              " attributeChangedCallback(n,o,v){ seen.push(n+':'+o+'>'+v); } }"
              " customElements.define('x-up', XUp); var u=document.getElementById('u1');"
              " return [u.ran, u instanceof XUp, seen.join('|')].join(','); })()", "1,true,a:null>1");
}

/* connected / disconnected follow the element's presence in the document. */
static void test_ce_connected_callbacks(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "(function(){ var log=[]; class XC extends HTMLElement {"
              " connectedCallback(){ log.push('c'); } disconnectedCallback(){ log.push('d'); } }"
              " customElements.define('x-c', XC); var e=document.createElement('x-c'); __ceFlush();"
              " log.push('made'); var m=document.getElementById('main'); m.appendChild(e); __ceFlush();"
              " m.removeChild(e); __ceFlush(); return log.join(','); })()", "made,c,d");
}

static void test_ce_attribute_changed(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "(function(){ var log=[]; class XA extends HTMLElement {"
              " static get observedAttributes(){ return ['v']; }"
              " attributeChangedCallback(n,o,v){ log.push(n+':'+o+'>'+v); } }"
              " customElements.define('x-a', XA); var e=document.createElement('x-a');"
              " document.getElementById('main').appendChild(e); __ceFlush();"
              " e.setAttribute('v','1'); __ceFlush(); e.setAttribute('v','2'); __ceFlush();"
              " e.setAttribute('other','z'); __ceFlush(); return log.join('|'); })()", "v:null>1|v:1>2");
}

/* attributeChangedCallback is a CE reaction: it runs before setAttribute returns (HTML 4.13.6), on
 * a detached element too, also for the same value, and not for removing an absent attribute. Lit
 * sets `name` on a child and the child's own update reflected its empty property over it before a
 * deferred reconcile ran (reddit's login error text never found its helper). */
static void test_ce_attribute_changed_sync(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "(function(){ var log=[]; class XQ extends HTMLElement {"
              " static get observedAttributes(){ return ['name']; }"
              " attributeChangedCallback(n,o,v){ log.push(o+'>'+v); this.p=v; } }"
              " customElements.define('x-q', XQ); var e=document.createElement('x-q');"
              " e.setAttribute('name','pw'); log.push('p='+e.p);"
              " e.setAttribute('name','pw'); e.removeAttribute('name'); e.removeAttribute('name');"
              " e.setAttribute('other','z');"
              " return log.join('|'); })()", "null>pw|p=pw|pw>pw|pw>null");
}

/* define() upgrades an element already inside a shadow root (page queries stop at the boundary;
 * the upgrade scan must not). Lit defines child elements after rendering its template. */
static void test_ce_define_upgrades_in_shadow(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "(function(){ var host=document.createElement('div'); document.getElementById('main').appendChild(host);"
              " var sr=host.attachShadow({mode:'open'}); sr.innerHTML='<z-late name=\"n\"></z-late>';"
              " var seen=[]; class ZL extends HTMLElement { static get observedAttributes(){ return ['name']; }"
              " attributeChangedCallback(k,o,v){ seen.push(o+'>'+v); } }"
              " customElements.define('z-late', ZL); var e=sr.querySelector('z-late');"
              " return [e instanceof ZL, seen.join('|')].join(','); })()", "true,null>n");
}

/* A host's children are its LIGHT children (DOM 4.2.2): the shadow content painted through the host
 * is not among childNodes/children/firstChild/lastChild, and a shadow node's siblings are those of
 * its own tree. host.replaceChildren() used to wipe the shadow content too. */
static void test_shadow_host_children_are_light(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "(function(){ var h=document.createElement('div'); h.innerHTML='<span id=\"lt\">L</span>';"
              " document.getElementById('main').appendChild(h); var sr=h.attachShadow({mode:'open'});"
              " sr.innerHTML='<input id=\"in\"><slot></slot>'; var i=sr.querySelector('#in'), lt=h.firstChild;"
              " var r=[h.childNodes.length, h.children.length, lt.id, h.lastChild.id, h.childElementCount,"
              " h.firstElementChild.id, h.lastElementChild.id, lt.nextSibling===null, lt.previousSibling===null,"
              " i.nextSibling&&i.nextSibling.tagName, i.previousSibling===null, i.nextElementSibling&&i.nextElementSibling.tagName,"
              " sr.childNodes.length];"
              " h.replaceChildren(); r.push(h.childNodes.length, sr.querySelector('#in')===i);"
              " return r.join(','); })()", "1,1,lt,lt,1,lt,lt,true,true,SLOT,true,SLOT,2,0,true");
}

/* textContent and innerHTML of a host are its light tree's (DOM 4.4, HTML 8.5): the shadow content
 * neither reads through them nor is wiped by writing them. */
static void test_shadow_host_text_and_html_are_light(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "(function(){ var h=document.createElement('div'); h.innerHTML='<i>L</i>t';"
              " document.getElementById('main').appendChild(h); var sr=h.attachShadow({mode:'open'});"
              " sr.innerHTML='<b>S</b><slot></slot>'; var r=[h.textContent, h.innerHTML];"
              " h.textContent='x'; r.push(h.textContent, sr.querySelector('b')&&sr.querySelector('b').parentNode===sr);"
              " h.innerHTML='<u>y</u>'; r.push(h.innerHTML, !!sr.querySelector('b'), document.getElementById('main').textContent.indexOf('S')<0);"
              " return r.join('|'); })()", "Lt|<i>L</i>t|x|true|<u>y</u>|true|true");
}

/* Node.contains is not shadow-including (DOM 4.4), and document.activeElement is retargeted to the
 * host while the shadow root's activeElement is the focused node itself (HTML 6.6.3). A focused
 * <input> inside a component stays the target of the keys the window sends. */
static void test_shadow_contains_and_active_element(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "(function(){ var h=document.createElement('div'); document.getElementById('main').appendChild(h);"
              " var sr=h.attachShadow({mode:'open'}); sr.innerHTML='<input id=\"q\">'; var i=sr.querySelector('#q');"
              " var got=''; i.addEventListener('keydown',function(e){ got+=e.key; }); i.focus();"
              " var r=[h.contains(i), document.contains(i), document.documentElement.contains(i), i.isConnected,"
              " document.activeElement===h, sr.activeElement===i, document.getElementById('q')===null];"
              " __hostKey('key',null,'a',65,'a'); r.push(got, i.value);"
              " return r.join(','); })()", "false,false,false,true,true,true,true,a,a");
}

/* Insertion, removal and innerHTML reconcile at once: a script that appends an element and
 * reads its state on the next line sees the connectedCallback already done. */
static void test_ce_sync_on_mutation(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "(function(){ var log=[]; class XS extends HTMLElement {"
              " connectedCallback(){ log.push('c'); } disconnectedCallback(){ log.push('d'); } }"
              " customElements.define('x-s', XS); var m=document.getElementById('main');"
              " var e=document.createElement('x-s'); m.appendChild(e); log.push('appended');"
              " m.removeChild(e); log.push('removed');"
              " m.innerHTML='<x-s></x-s>'; log.push('html');"
              " return log.join(','); })()", "c,appended,d,removed,c,html");
}

static void test_ce_define_validation(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "(function(){ var r=[];"
              " try{ customElements.define('nohyphen', class extends HTMLElement{}); }catch(e){ r.push(e.name); }"
              " customElements.define('x-d', class extends HTMLElement{});"
              " try{ customElements.define('x-d', class extends HTMLElement{}); }catch(e){ r.push(e.name); }"
              " try{ new HTMLElement(); }catch(e){ r.push(e.name); }"
              " r.push(customElements.whenDefined('x-d') instanceof Promise);"
              " return r.join(','); })()", "SyntaxError,NotSupportedError,TypeError,true");
}

/* Dedicated Worker in its own realm (spec/js_dom.md 7i). */
static void pump_ticks(fixture *f, int n) {
    for (int i = 0; i < n; ++i) {
        js_pump_jobs(f->ctx, 64);
        EXPECT(f, "__tickTimers(0); 1", "1");
    }
}

static void test_trusted_worker(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "typeof Worker", "undefined");                 /* not without trust */
    assert_int_equal(jt_enable_worker(NULL), JD_ERR_NULL_ARG);
    assert_int_equal(jt_enable_worker(f->ctx), JD_OK);
    EXPECT(f, "[typeof Worker, typeof __realmNew, typeof __realmClone].join()", "function,undefined,undefined");
    EXPECT(f, "var log=[];"
              "var src='self.onmessage=function(e){ postMessage({echo:e.data.n*2, arr:e.data.a instanceof Array,"
              " win:typeof window, doc:typeof document, me:self===this}); };"
              " importScripts(\"data:text/javascript,var imp=5\"); setTimeout(function(){ postMessage(\"imp\"+imp); },0);';"
              "var w=new Worker(URL.createObjectURL(new Blob([src])));"
              "w.onmessage=function(e){ log.push(typeof e.data==='string'?e.data:JSON.stringify(e.data)); };"
              "w.postMessage({n:21,a:[1]});"
              "var bad=new Worker(URL.createObjectURL(new Blob(['throw new TypeError(\"bad\")'])));"
              "bad.onerror=function(e){ log.push('err:'+(e.message.indexOf('bad')>=0)); };"
              "var dw=new Worker('data:text/javascript,postMessage(7)');"
              "dw.addEventListener('message',function(e){ log.push('data:'+e.data); });"
              "var tw=new Worker('data:text/javascript,onmessage=function(){ postMessage(1); }');"
              "tw.onmessage=function(){ log.push('terminated-but-got'); }; tw.terminate(); tw.postMessage(0);"
              "var cw=new Worker('data:text/javascript,close(); postMessage(\"after-close\")');"
              "cw.onmessage=function(e){ log.push(e.data); };"
              "var mw=new Worker('data:text/javascript,import.meta.url; postMessage(1)',{type:'module'}); mw.onmessage=function(){ log.push('module-ok'); };"
              "var nw=new Worker('ftp://x/y'); nw.onerror=function(){ log.push('scheme-err'); };"
              "log.length", "0");                                  /* nothing is delivered inline */
    pump_ticks(f, 6);
    EXPECT(f, "log.slice().sort().join('|')",
              "data:7|err:true|imp5|module-ok|scheme-err|"
              "{\"echo\":42,\"arr\":true,\"win\":\"undefined\",\"doc\":\"undefined\",\"me\":true}");
}

/* The bytes the window's TextEncoder, crypto and fetch hand a worker are its own Uint8Array: Apple's sign-in
 * (SRP in a worker) tells bytes from numbers with instanceof. */
static void test_worker_shares_the_binary_types(void **state) {
    fixture *f = (fixture *)*state;
    assert_int_equal(jt_enable_worker(f->ctx), JD_OK);
    EXPECT(f, "var log=[], w=new Worker('data:text/javascript,'+encodeURIComponent('onmessage=function(e){ var b=new TextEncoder().encode(\"ab\");'"
              "+'postMessage([b instanceof Uint8Array,b.buffer instanceof ArrayBuffer,e.data instanceof Uint8Array,'"
              "+'new Uint8Array(2).subarray(1) instanceof Uint8Array,new DataView(b.buffer) instanceof DataView,'"
              "+'(async function(){})() instanceof Promise,new DOMException(\"m\",\"AbortError\").code===20,Object.prototype.toString.call(b)].join()); postMessage(b) }'));"
              "w.onmessage=function(e){ log.push(typeof e.data==='string'?e.data:e.data instanceof Uint8Array); };"
              "w.postMessage(new Uint8Array([1])); 1", "1");
    pump_ticks(f, 6);
    EXPECT(f, "log.join('|')", "true,true,true,true,true,true,true,[object Uint8Array]|true");
}

/* discord.com's emoji pattern has more groups than one byte counts. */
static void test_regexp_with_many_groups(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "function alt(n){ return Array.from({length:n},function(_,i){ return '(x'+i+'y)'; }).join('|'); }"
              "var m=new RegExp(alt(600)).exec('zzx599y'); [m.length,m[600],m[1]===undefined,m.index].join()", "601,x599y,true,2");
    EXPECT(f, "var g=''; for(var i=0;i<299;i++) g+='()'; [new RegExp(g+'(ab)\\\\300').test('abab'),"
              "new RegExp(g+'(ab)\\\\300').test('abac'),new RegExp(g+'(?:(a)|b)?$').exec('b')[300]===undefined,"
              "new RegExp(g+'(?<=(?<k>c))d').exec('cd').groups.k,new RegExp(g+'(?:(a)){0,3}b').exec('ab')[300]].join()",
              "true,false,true,c,a");
    EXPECT(f, "try{ new RegExp(alt(5000)); 'ok' }catch(e){ e.name }", "SyntaxError");
}

/* MessagePorts inside one worker process (spec/msg_port.md 5): a port holds its messages until it
 * is started, and window/Worker/port postMessage all move the ports of the transfer list.
 * reCAPTCHA's whole RPC ("recaptcha-setup" + port) is built on exactly this. */
static void test_port_transfer_in_realm(void **state) {
    fixture *f = (fixture *)*state;
    assert_int_equal(jt_enable_open(f->ctx), JD_OK);
    assert_int_equal(jt_enable_worker(f->ctx), JD_OK);
    EXPECT(f, "var log=[]; var c0=new MessageChannel(); c0.port1.postMessage('a'); c0.port1.postMessage('b'); log.length", "0");
    pump_ticks(f, 3);
    EXPECT(f, "c0.port2.onmessage=function(e){ log.push(e.data+':'+(e.target===c0.port2)+':'+(e instanceof MessageEvent)); }; log.length", "0");
    pump_ticks(f, 3);
    EXPECT(f, "log.splice(0).join('|')", "a:true:true|b:true:true");
    EXPECT(f, "var c1=new MessageChannel(); c1.port2.addEventListener('message',function(e){ log.push(e.data); });"
              "c1.port1.postMessage(1); 0", "0");
    pump_ticks(f, 3);
    EXPECT(f, "log.length", "0");                             /* addEventListener alone does not start it */
    EXPECT(f, "c1.port2.start(); 0", "0");
    pump_ticks(f, 3);
    EXPECT(f, "log.splice(0).join('|')", "1");

    /* window.postMessage to itself: the port arrives, with the message it already held */
    EXPECT(f, "var c2=new MessageChannel(); c2.port1.onmessage=function(e){ log.push('back:'+e.data); };"
              "c2.port1.postMessage('early'); var c2p=c2.port2, self2=0;"
              "window.addEventListener('message',function(e){ if(e.data!=='setup') return; var p=e.ports[0];"
              "  log.push(e.ports.length+':'+(p instanceof MessagePort)+':'+(p!==c2p));"
              "  p.onmessage=function(m){ log.push(m.data); p.postMessage('pong'); }; });"
              "window.postMessage('setup','*',[c2p]); window.postMessage('setup','https://other.test'); 0", "0");
    pump_ticks(f, 6);
    EXPECT(f, "log.splice(0).join('|')", "1:true:true|early|back:pong");
    EXPECT(f, "c2p.postMessage('detached'); var n='none'; try{ window.postMessage(1,'*',[c2p]); }catch(e){ n=e.name; } n",
              "DataCloneError");

    /* page -> worker and worker -> page, and a port sent through a port */
    EXPECT(f, "var c3=new MessageChannel(); c3.port1.onmessage=function(e){ log.push('w:'+e.data); };"
              "var pw=new Worker('data:text/javascript,onmessage=function(e){ var p=e.ports[0]; p.postMessage(\"hi\");"
              " var c=new MessageChannel(); c.port1.onmessage=function(m){ c.port1.postMessage(m.data*2); };"
              " postMessage(\"chan\",[c.port2]); }');"
              "pw.onmessage=function(e){ var p=e.ports[0]; p.onmessage=function(m){ log.push('x2:'+m.data); }; p.postMessage(21); };"
              "pw.postMessage('go',[c3.port2]);"
              "var a=new MessageChannel(), b=new MessageChannel();"
              "a.port2.onmessage=function(e){ e.ports[0].postMessage('via'); }; b.port1.onmessage=function(e){ log.push(e.data); };"
              "a.port1.postMessage(0,[b.port2]); 0", "0");
    pump_ticks(f, 8);
    EXPECT(f, "log.sort().join('|')", "via|w:hi|x2:42");
}

/* --- video shim --- */

/* No `video` variable defined: shim is a no-op, no iframe created. */
static void test_video_shim_no_video(void **state) {
    fixture *f = (fixture *)*state;
    assert_int_equal(jd_inject_video_shim(f->ctx), JD_OK);
    assert_int_equal(dom_get_by_tag(f->idx, "iframe", NULL, 0), 0);
}

/* `video[0..2]` defined with absolute iframe src: shim creates iframe from
 * video[1] (default provider, Magi), ignoring video[0] (Desu). */
static void test_video_shim_uses_index_1(void **state) {
    fixture *f = (fixture *)*state;
    js_result r;
    assert_int_equal(js_eval(f->ctx,
        "var video = [];"
        "video[0] = '<iframe src=\"https://srv0.example/vid\"></iframe>';"
        "video[1] = '<iframe src=\"https://srv1.example/vid\"></iframe>';"
        "video[2] = '<iframe src=\"https://srv2.example/vid\"></iframe>';",
        strlen("var video = [];"
        "video[0] = '<iframe src=\"https://srv0.example/vid\"></iframe>';"
        "video[1] = '<iframe src=\"https://srv1.example/vid\"></iframe>';"
        "video[2] = '<iframe src=\"https://srv2.example/vid\"></iframe>';"), &r), JS_OK);
    js_result_free(&r);
    assert_int_equal(jd_inject_video_shim(f->ctx), JD_OK);
    dom_node_id ids[2];
    assert_int_equal(dom_get_by_tag(f->idx, "iframe", ids, 2), 1);
    size_t slen = 0;
    const char *src = dom_get_attribute(f->idx, ids[0], "src", &slen);
    assert_non_null(src);
    assert_string_equal(src, "https://srv1.example/vid");
}

/* `video_data` (prepared by the page) takes precedence over `video[]`: when
 * both exist, the shim creates an iframe from video_data, not video[1]. */
static void test_video_shim_video_data_wins(void **state) {
    fixture *f = (fixture *)*state;
    js_result r;
    assert_int_equal(js_eval(f->ctx,
        "var video = [];"
        "video[0] = '<iframe src=\"https://srv0.example/vid\"></iframe>';"
        "video[1] = '<iframe src=\"https://srv1.example/vid\"></iframe>';"
        "var video_data = '<iframe src=\"https://data.example/vid\"></iframe>';",
        strlen("var video = [];"
        "video[0] = '<iframe src=\"https://srv0.example/vid\"></iframe>';"
        "video[1] = '<iframe src=\"https://srv1.example/vid\"></iframe>';"
        "var video_data = '<iframe src=\"https://data.example/vid\"></iframe>';"), &r), JS_OK);
    js_result_free(&r);
    assert_int_equal(jd_inject_video_shim(f->ctx), JD_OK);
    dom_node_id ids[2];
    assert_int_equal(dom_get_by_tag(f->idx, "iframe", ids, 2), 1);
    size_t slen = 0;
    const char *src = dom_get_attribute(f->idx, ids[0], "src", &slen);
    assert_non_null(src);
    assert_string_equal(src, "https://data.example/vid");
}

/* `video_data` with relative src gets resolved against location.protocol and
 * location.hostname. Only for relative URLs starting with '/'. */
static void test_video_shim_relative_url_resolved(void **state) {
    fixture *f = (fixture *)*state;
    set_https_location(f, "https://anime.test/dragon-ball/1");
    js_result r;
    assert_int_equal(js_eval(f->ctx,
        "var video_data = '<iframe src=\"/jkplayer/umv?e=abc\"></iframe>';",
        strlen("var video_data = '<iframe src=\"/jkplayer/umv?e=abc\"></iframe>';"), &r), JS_OK);
    js_result_free(&r);
    assert_int_equal(jd_inject_video_shim(f->ctx), JD_OK);
    dom_node_id ids[2];
    assert_int_equal(dom_get_by_tag(f->idx, "iframe", ids, 2), 1);
    size_t slen = 0;
    const char *src = dom_get_attribute(f->idx, ids[0], "src", &slen);
    assert_non_null(src);
    assert_string_equal(src, "https://anime.test/jkplayer/umv?e=abc");
}

/* `video[1]` is empty string: no iframe created. */
static void test_video_shim_empty_html(void **state) {
    fixture *f = (fixture *)*state;
    js_result r;
    assert_int_equal(js_eval(f->ctx,
        "var video = []; video[1] = '';",
        strlen("var video = []; video[1] = '';"), &r), JS_OK);
    js_result_free(&r);
    assert_int_equal(jd_inject_video_shim(f->ctx), JD_OK);
    assert_int_equal(dom_get_by_tag(f->idx, "iframe", NULL, 0), 0);
}

/* NULL context returns JD_ERR_NULL_ARG. */
static void test_video_shim_null_ctx(void **state) {
    (void)state;
    assert_int_equal(jd_inject_video_shim(NULL), JD_ERR_NULL_ARG);
}

/* --- C-level video extraction from scripts --- */

/* jkanime-style: video[0..4] with absolute iframe URLs.
 * jd_video_from_scripts creates ONE <iframe> for the best server (video[1]). */
static void test_video_from_scripts_jkanime_style(void **state) {
    fixture *f = (fixture *)*state;
    const char *script =
        "video[0] = '<iframe class=\"pc\" src=\"https://jk/jkplayer/um?e=A\"></iframe>';"
        "video[1] = '<iframe class=\"pc\" src=\"https://jk/jkplayer/umv?e=B\"></iframe>';"
        "video[2] = '<iframe class=\"pc\" src=\"https://jk/jkplayer/um?e=C\"></iframe>';";
    const char *texts[] = {script};
    size_t lens[] = {strlen(script)};
    size_t n = jd_video_from_scripts(f->idx, texts, lens, 1, "https://jkanime.net/one-piece/1");
    /* Should create 1 iframe (video[1], the best candidate). */
    assert_int_equal(n, 1);
    dom_node_id ids[4];
    size_t niframe = dom_get_by_tag(f->idx, "iframe", ids, 4);
    assert_int_equal(niframe, 1);
    /* Verify the iframe is video[1] (Magi server). */
    size_t sl = 0;
    const char *s0 = dom_get_attribute(f->idx, ids[0], "src", &sl);
    assert_non_null(s0);
    assert_string_equal(s0, "https://jk/jkplayer/umv?e=B");
}

/* video_data with variable-to-variable assignment: video_data = video[N].
 * The C extractor falls back to the video[N] pattern for the URL. */
static void test_video_from_scripts_video_data_is_variable(void **state) {
    fixture *f = (fixture *)*state;
    const char *script =
        "video[0] = '<iframe src=\"https://jk/jkplayer/um?e=X\"></iframe>';"
        "video[1] = '<iframe src=\"https://jk/jkplayer/umv?e=Y\"></iframe>';"
        "if(video[1] !== undefined) { var video_data = video[1]; }";
    const char *texts[] = {script};
    size_t lens[] = {strlen(script)};
    size_t n = jd_video_from_scripts(f->idx, texts, lens, 1, "https://jkanime.net/one-piece/1");
    /* video_data = video[1] is not a string literal, but the video[N] scan
     * finds video[1]. Should create 1 iframe (best candidate). */
    assert_int_equal(n, 1);
}

/* jkanime-style with root-relative URLs that get resolved. */
static void test_video_from_scripts_relative_resolved(void **state) {
    fixture *f = (fixture *)*state;
    const char *script =
        "video[1] = '<iframe src=\"/jkplayer/umv?e=ABC\"></iframe>';";
    const char *texts[] = {script};
    size_t lens[] = {strlen(script)};
    size_t n = jd_video_from_scripts(f->idx, texts, lens, 1,
                                      "https://anime.test/dragon-ball/1");
    assert_int_equal(n, 1);
    dom_node_id ids[2];
    assert_int_equal(dom_get_by_tag(f->idx, "iframe", ids, 2), 1);
    size_t sl = 0;
    const char *src = dom_get_attribute(f->idx, ids[0], "src", &sl);
    assert_non_null(src);
    assert_string_equal(src, "https://anime.test/jkplayer/umv?e=ABC");
}

/* video_data = '<iframe ...>' string literal (jkanime's pattern for some pages). */
static void test_video_from_scripts_video_data_string(void **state) {
    fixture *f = (fixture *)*state;
    const char *script =
        "var video_data = '<iframe src=\"https://data.example/vid\"></iframe>';";
    const char *texts[] = {script};
    size_t lens[] = {strlen(script)};
    size_t n = jd_video_from_scripts(f->idx, texts, lens, 1, NULL);
    assert_int_equal(n, 1);
    dom_node_id ids[2];
    assert_int_equal(dom_get_by_tag(f->idx, "iframe", ids, 2), 1);
    size_t sl = 0;
    const char *src = dom_get_attribute(f->idx, ids[0], "src", &sl);
    assert_non_null(src);
    assert_string_equal(src, "https://data.example/vid");
}

/* No video data at all: should create zero iframes. */
static void test_video_from_scripts_no_video(void **state) {
    fixture *f = (fixture *)*state;
    const char *script = "var x = 42;";
    const char *texts[] = {script};
    size_t lens[] = {strlen(script)};
    size_t n = jd_video_from_scripts(f->idx, texts, lens, 1, NULL);
    assert_int_equal(n, 0);
    assert_int_equal(dom_get_by_tag(f->idx, "iframe", NULL, 0), 0);
}

/* NULL args return 0 gracefully. */
static void test_video_from_scripts_null_args(void **state) {
    (void)state;
    const char *s = "video[0] = '<iframe src=\"x\"></iframe>';";
    size_t l = strlen(s);
    const char *txt[] = {s};
    size_t ln[] = {l};
    assert_int_equal(jd_video_from_scripts(NULL, txt, ln, 1, NULL), 0);
    assert_int_equal(jd_video_from_scripts(NULL, NULL, ln, 1, NULL), 0);
    assert_int_equal(jd_video_from_scripts(NULL, txt, NULL, 1, NULL), 0);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_install_null_args),
        cmocka_unit_test_setup_teardown(test_get_element_by_id, setup, teardown),
        cmocka_unit_test_setup_teardown(test_node_count, setup, teardown),
        cmocka_unit_test_setup_teardown(test_by_class_and_tag, setup, teardown),
        cmocka_unit_test_setup_teardown(test_navigation, setup, teardown),
        cmocka_unit_test_setup_teardown(test_attributes, setup, teardown),
        cmocka_unit_test_setup_teardown(test_document_order, setup, teardown),
        cmocka_unit_test_setup_teardown(test_invalid_handles, setup, teardown),
        cmocka_unit_test_setup_teardown(test_methods_are_frozen, setup, teardown),
        cmocka_unit_test_setup_teardown(test_no_io_with_dom, setup, teardown),
        cmocka_unit_test_setup_teardown(test_document_shim_present, setup, teardown),
        cmocka_unit_test_setup_teardown(test_query_selector_from_js, setup, teardown),
        cmocka_unit_test_setup_teardown(test_element_matches_closest_query_from_js, setup, teardown),
        cmocka_unit_test_setup_teardown(test_node_identity_is_cached, setup, teardown),
        cmocka_unit_test_setup_teardown(test_element_traversal, setup, teardown),
        cmocka_unit_test_setup_teardown(test_classlist_backs_class_attr, setup, teardown),
        cmocka_unit_test_setup_teardown(test_document_fragment_reparents, setup, teardown),
        cmocka_unit_test_setup_teardown(test_fragment_clone_chain_does_not_throw, setup, teardown),
        cmocka_unit_test_setup_teardown(test_modern_globals_do_not_throw, setup, teardown),
        cmocka_unit_test_setup_teardown(test_intersection_observer_fires_synthetically, setup, teardown),
        cmocka_unit_test_setup_teardown(test_style_write_through, setup, teardown),
        cmocka_unit_test_setup_teardown(test_get_computed_style_inline, setup, teardown),
        cmocka_unit_test_setup_teardown(test_resize_observer_fires_synthetically, setup, teardown),
        cmocka_unit_test_setup_teardown(test_dom_mutators_are_sealed_after_install, setup, teardown),
        cmocka_unit_test_setup_teardown(test_mutation_observer_reports_child_list, setup, teardown),
        cmocka_unit_test_setup_teardown(test_mutation_observer_reports_attributes, setup, teardown),
        cmocka_unit_test_setup_teardown(test_mutation_observer_subtree_character_data_and_take_records, setup, teardown),
        cmocka_unit_test_setup_teardown(test_mutation_observer_accepts_document_target, setup, teardown),
        cmocka_unit_test_setup_teardown(test_no_invented_jquery_and_svg_interfaces_exist, setup, teardown),
        cmocka_unit_test_setup_teardown(test_uncaught_timer_error_fires_window_error_event, setup, teardown),
        cmocka_unit_test_setup_teardown(test_unhandled_rejection_event, setup, teardown),
        cmocka_unit_test_setup_teardown(test_template_content_is_a_real_fragment, setup, teardown),
        cmocka_unit_test_setup_teardown(test_parsed_template_content_reaches_js, setup, teardown),
        cmocka_unit_test_setup_teardown(test_custom_element_defined_pseudo, setup, teardown),
        cmocka_unit_test_setup_teardown(test_element_nodevalue_is_null, setup, teardown),
        cmocka_unit_test_setup_teardown(test_element_local_name_namespace, setup, teardown),
        cmocka_unit_test_setup_teardown(test_dataset_is_a_domstringmap, setup, teardown),
        cmocka_unit_test_setup_teardown(test_attributes_are_iterable, setup, teardown),
        cmocka_unit_test_setup_teardown(test_document_parentnode_surface, setup, teardown),
        cmocka_unit_test_setup_teardown(test_performance_observer_supported_entry_types, setup, teardown),
        cmocka_unit_test_setup_teardown(test_shadow_root_is_event_target_and_observable, setup, teardown),
        cmocka_unit_test_setup_teardown(test_element_members_survive_prototype_swaps_and_detached_calls, setup, teardown),
        cmocka_unit_test_setup_teardown(test_dynamic_inline_script_runs_once_on_insert, setup, teardown),
        cmocka_unit_test_setup_teardown(test_dynamic_script_src_loads_async_and_reports_load_or_error, setup, teardown),
        cmocka_unit_test_setup_teardown(test_element_text_property, setup, teardown),
        cmocka_unit_test_setup_teardown(test_select_options_selected_index_and_value, setup, teardown),
        cmocka_unit_test_setup_teardown(test_process_iframes_fetches_each_src_once, setup, teardown),
        cmocka_unit_test_setup_teardown(test_shadow_mirror_append, setup, teardown),
        cmocka_unit_test_setup_teardown(test_shadow_mirror_inner_html, setup, teardown),
        cmocka_unit_test_setup_teardown(test_shadow_insert_fragment, setup, teardown),
        cmocka_unit_test_setup_teardown(test_slot_assigned_nodes, setup, teardown),
        cmocka_unit_test_setup_teardown(test_shadow_insert_upgrades_custom_elements, setup, teardown),
        cmocka_unit_test_setup_teardown(test_match_media_normalized_viewport, setup, teardown),
        cmocka_unit_test_setup_teardown(test_document_node_identity, setup, teardown),
        cmocka_unit_test_setup_teardown(test_element_attributes_named_node_map, setup, teardown),
        cmocka_unit_test_setup_teardown(test_intl_stub_does_not_throw, setup, teardown),
        cmocka_unit_test_setup_teardown(test_url_constructor_parses_components, setup, teardown),
        cmocka_unit_test_setup_teardown(test_url_static_can_parse, setup, teardown),
        cmocka_unit_test_setup_teardown(test_style_has_property, setup, teardown),
        cmocka_unit_test_setup_teardown(test_node_normalize, setup, teardown),
        cmocka_unit_test_setup_teardown(test_url_search_params, setup, teardown),
        cmocka_unit_test_setup_teardown(test_settimeout_chains_across_rounds, setup, teardown),
        cmocka_unit_test_setup_teardown(test_document_title_set_reflects_in_tree, setup, teardown),
        cmocka_unit_test_setup_teardown(test_set_text_content_reflects_in_tree, setup, teardown),
        cmocka_unit_test_setup_teardown(test_set_text_content_detach_is_memory_safe, setup, teardown),
        cmocka_unit_test_setup_teardown(test_document_is_not_io, setup, teardown),
        cmocka_unit_test_setup_teardown(test_create_append_renders_in_tree, setup, teardown),
        cmocka_unit_test_setup_teardown(test_set_attribute_makes_queryable, setup, teardown),
        cmocka_unit_test_setup_teardown(test_element_dataset_via_proxy, setup, teardown),
        cmocka_unit_test_setup_teardown(test_element_has_attribute, setup, teardown),
        cmocka_unit_test_setup_teardown(test_element_remove_attribute, setup, teardown),
        cmocka_unit_test_setup_teardown(test_element_src_href_are_strings, setup, teardown),
        cmocka_unit_test_setup_teardown(test_append_cycle_is_rejected, setup, teardown),
        cmocka_unit_test_setup_teardown(test_onload_runs_and_mutates, setup, teardown),
        cmocka_unit_test_setup_teardown(test_settimeout_flushed_by_pump, setup, teardown),
        cmocka_unit_test_setup_teardown(test_inner_html_builds_and_queryable, setup, teardown),
        cmocka_unit_test_setup_teardown(test_inner_html_getter_serializes, setup, teardown),
        cmocka_unit_test_setup_teardown(test_storage_is_ephemeral, setup, teardown),
        cmocka_unit_test_setup_teardown(test_cookie_and_referrer_leak_nothing, setup, teardown),
        cmocka_unit_test_setup_teardown(test_cookies_live_in_the_host, setup, teardown),
        cmocka_unit_test_setup_teardown(test_ambient_apis_do_not_throw, setup, teardown),
        cmocka_unit_test_setup_teardown(test_location_reads_real_components, setup, teardown),
        cmocka_unit_test_setup_teardown(test_location_pathname_defaults_slash, setup, teardown),
        cmocka_unit_test_setup_teardown(test_location_href_set_captures_raw, setup, teardown),
        cmocka_unit_test_setup_teardown(test_location_replace_sets_replace_flag, setup, teardown),
        cmocka_unit_test_setup_teardown(test_location_assign_and_window_last_wins, setup, teardown),
        cmocka_unit_test_setup_teardown(test_no_nav_request_when_idle, setup, teardown),
        cmocka_unit_test_setup_teardown(test_local_page_captures_nav, setup, teardown),
        cmocka_unit_test(test_set_location_null_ctx),
        cmocka_unit_test(test_console_captures_levels),
        cmocka_unit_test(test_console_formats_errors_and_elements),
        cmocka_unit_test(test_console_object_and_throwing_tostring),
        cmocka_unit_test(test_console_methods_are_writable),
        cmocka_unit_test(test_console_standard_formatting),
        cmocka_unit_test(test_console_never_runs_page_code),
        cmocka_unit_test(test_inserted_script_is_a_program),
        cmocka_unit_test(test_unhandled_rejection_report_carries_the_message),
        cmocka_unit_test(test_console_null_buffer_is_noop),
        cmocka_unit_test(test_console_null_ctx),
        cmocka_unit_test_setup_teardown(test_event_add_event_listener_fires, setup, teardown),
        cmocka_unit_test_setup_teardown(test_event_onkeydown_fires, setup, teardown),
        cmocka_unit_test_setup_teardown(test_inner_text_is_rendered_text, setup, teardown),
        cmocka_unit_test_setup_teardown(test_host_edit_is_a_real_key, setup, teardown),
        cmocka_unit_test_setup_teardown(test_label_click_and_host_focus, setup, teardown),
        cmocka_unit_test_setup_teardown(test_event_input_bypasses_instance_value_setter, setup, teardown),
        cmocka_unit_test_setup_teardown(test_global_event_handlers_on_document_and_window, setup, teardown),
        cmocka_unit_test_setup_teardown(test_event_input_updates_element_value, setup, teardown),
        cmocka_unit_test_setup_teardown(test_event_input_handler_fires_with_value, setup, teardown),
        cmocka_unit_test_setup_teardown(test_event_prevent_default_suppresses, setup, teardown),
        cmocka_unit_test_setup_teardown(test_event_no_handler_allows_default, setup, teardown),
        cmocka_unit_test_setup_teardown(test_event_null_args, setup, teardown),
        cmocka_unit_test_setup_teardown(test_focus_add_event_listener_fires, setup, teardown),
        cmocka_unit_test_setup_teardown(test_blur_onblur_fires, setup, teardown),
        cmocka_unit_test_setup_teardown(test_scroll_add_event_listener_fires, setup, teardown),
        cmocka_unit_test_setup_teardown(test_scroll_onscroll_fires, setup, teardown),
        cmocka_unit_test_setup_teardown(test_focus_blur_scroll_prevent_default, setup, teardown),
        cmocka_unit_test_setup_teardown(test_focus_blur_scroll_no_handler_allows_default, setup, teardown),
        cmocka_unit_test_setup_teardown(test_focus_blur_scroll_null_args, setup, teardown),
        cmocka_unit_test_setup_teardown(test_mouse_add_event_listener_fires, setup, teardown),
        cmocka_unit_test_setup_teardown(test_mouse_onmouseout_fires, setup, teardown),
        cmocka_unit_test_setup_teardown(test_mouse_mousemove_sees_coords, setup, teardown),
        cmocka_unit_test_setup_teardown(test_mouse_multi_event_fires, setup, teardown),
        cmocka_unit_test_setup_teardown(test_mouse_prevent_default_suppresses, setup, teardown),
        cmocka_unit_test_setup_teardown(test_mouse_no_handler_allows_default, setup, teardown),
        cmocka_unit_test_setup_teardown(test_mouse_null_args, setup, teardown),
        cmocka_unit_test(test_click_install_null_args),
        cmocka_unit_test_setup_teardown(test_click_add_event_listener_fires, setup, teardown),
        cmocka_unit_test_setup_teardown(test_click_onclick_fires, setup, teardown),
        cmocka_unit_test_setup_teardown(test_click_prevent_default, setup, teardown),
        cmocka_unit_test_setup_teardown(test_click_no_handler_allows_default, setup, teardown),
        cmocka_unit_test_setup_teardown(test_submit_add_event_listener_fires, setup, teardown),
        cmocka_unit_test_setup_teardown(test_submit_onsubmit_fires, setup, teardown),
        cmocka_unit_test_setup_teardown(test_submit_prevent_default, setup, teardown),
        cmocka_unit_test_setup_teardown(test_submit_no_handler_allows_default, setup, teardown),
        cmocka_unit_test_setup_teardown(test_event_click_bubbles_to_ancestor, setup, teardown),
        cmocka_unit_test_setup_teardown(test_event_capture_target_bubble_order, setup, teardown),
        cmocka_unit_test_setup_teardown(test_event_stop_propagation, setup, teardown),
        cmocka_unit_test_setup_teardown(test_event_stop_immediate_propagation, setup, teardown),
        cmocka_unit_test_setup_teardown(test_event_multiple_click_listeners, setup, teardown),
        cmocka_unit_test_setup_teardown(test_event_remove_listener, setup, teardown),
        cmocka_unit_test_setup_teardown(test_event_once, setup, teardown),
        cmocka_unit_test_setup_teardown(test_event_delegated_prevent_default, setup, teardown),
        cmocka_unit_test_setup_teardown(test_event_submit_bubbles_to_document, setup, teardown),
        cmocka_unit_test_setup_teardown(test_event_keydown_bubbles_with_data, setup, teardown),
        cmocka_unit_test_setup_teardown(test_event_focus_does_not_bubble, setup, teardown),
        cmocka_unit_test_setup_teardown(test_event_handler_property_slot, setup, teardown),
        cmocka_unit_test_setup_teardown(test_event_script_dispatch_custom_event, setup, teardown),
        cmocka_unit_test_setup_teardown(test_event_listener_exception_continues, setup, teardown),
        cmocka_unit_test_setup_teardown(test_event_handle_event_object, setup, teardown),
        cmocka_unit_test_setup_teardown(test_geom_absent_is_zero, setup, teardown),
        cmocka_unit_test_setup_teardown(test_compat_mode, setup, teardown),
        cmocka_unit_test_setup_teardown(test_geom_installed_is_real, setup, teardown),
        cmocka_unit_test_setup_teardown(test_geom_offset_parent_chain, setup, teardown),
        cmocka_unit_test_setup_teardown(test_viewport_change_fires_resize, setup, teardown),
        cmocka_unit_test_setup_teardown(test_io_real_follows_scroll, setup, teardown),
        cmocka_unit_test_setup_teardown(test_ro_real_reports_size_changes, setup, teardown),
        cmocka_unit_test_setup_teardown(test_repl_picked_element, setup, teardown),
        cmocka_unit_test_setup_teardown(test_repl_api_is_repl_only_and_nondestructive, setup, teardown),
        cmocka_unit_test_setup_teardown(test_freebug_html_pane_outlines_the_dom, setup, teardown),
        cmocka_unit_test_setup_teardown(test_freebug_css_pane_lists_rules_computed_and_box, setup, teardown),
        cmocka_unit_test_setup_teardown(test_freebug_css_pane_edits_in_place, setup, teardown),
        cmocka_unit_test_setup_teardown(test_freebug_script_pane_lists_and_numbers_source, setup, teardown),
        cmocka_unit_test_setup_teardown(test_freebug_net_pane_empty_and_selector_is_data, setup, teardown),
        cmocka_unit_test_setup_teardown(test_freebug_dom_and_storage_panes, setup, teardown),
        cmocka_unit_test_setup_teardown(test_freebug_completion_follows_typed_accessors_only, setup, teardown),
        cmocka_unit_test_setup_teardown(test_repl_api_inspect_and_event_listeners, setup, teardown),
        cmocka_unit_test_setup_teardown(test_platform_interfaces_and_events, setup, teardown),
        cmocka_unit_test_setup_teardown(test_platform_points_permissions_document, setup, teardown),
        cmocka_unit_test_setup_teardown(test_platform_dommatrix_and_imagedata, setup, teardown),
        cmocka_unit_test_setup_teardown(test_platform_click_method, setup, teardown),
        cmocka_unit_test_setup_teardown(test_timers_cancel_while_firing, setup, teardown),
        cmocka_unit_test_setup_teardown(test_media_levels, setup, teardown),
        cmocka_unit_test_setup_teardown(test_host_media_controls, setup, teardown),
        cmocka_unit_test_setup_teardown(test_fetch_of_blob_and_data_urls, setup, teardown),
        cmocka_unit_test_setup_teardown(test_microtasks_run_between_tasks, setup, teardown),
        cmocka_unit_test_setup_teardown(test_platform_form_controls, setup, teardown),
        cmocka_unit_test_setup_teardown(test_form_elements_collection, setup, teardown),
        cmocka_unit_test_setup_teardown(test_form_entries_face_not_shadow_input, setup, teardown),
        cmocka_unit_test_setup_teardown(test_queries_stay_in_their_tree, setup, teardown),
        cmocka_unit_test_setup_teardown(test_form_reflected_attributes, setup, teardown),
        cmocka_unit_test_setup_teardown(test_control_members_only_on_controls, setup, teardown),
        cmocka_unit_test_setup_teardown(test_textarea_value_is_child_text_until_set, setup, teardown),
        cmocka_unit_test_setup_teardown(test_shadow_styles_are_scoped, setup, teardown),
        cmocka_unit_test_setup_teardown(test_fragment_queries, setup, teardown),
        cmocka_unit_test_setup_teardown(test_fragment_yields_to_replaced_prototype, setup, teardown),
        cmocka_unit_test_setup_teardown(test_tree_walker_reverse_navigation, setup, teardown),
        cmocka_unit_test_setup_teardown(test_create_html_document_is_detached, setup, teardown),
        cmocka_unit_test_setup_teardown(test_created_document_and_can_play_type, setup, teardown),
        cmocka_unit_test_setup_teardown(test_invalid_selector_throws, setup, teardown),
        cmocka_unit_test_setup_teardown(test_cssom_style_declarations, setup, teardown),
        cmocka_unit_test_setup_teardown(test_cssom_shorthands, setup, teardown),
        cmocka_unit_test_setup_teardown(test_webauthn_without_authenticator, setup, teardown),
        cmocka_unit_test_setup_teardown(test_url_members_shadowed_on_non_anchor, setup, teardown),
        cmocka_unit_test_setup_teardown(test_slotted_nodes_unrendered_when_slot_hidden, setup, teardown),
        cmocka_unit_test_setup_teardown(test_slotted_nodes_unrendered_through_nested_shadow, setup, teardown),
        cmocka_unit_test_setup_teardown(test_html_collections, setup, teardown),
        cmocka_unit_test_setup_teardown(test_slotted_selector_matches_assigned_nodes, setup, teardown),
        cmocka_unit_test_setup_teardown(test_slotted_nodes_unrendered_under_hidden_light_child, setup, teardown),
        cmocka_unit_test_setup_teardown(test_shadow_sync_skips_unchanged_dom, setup, teardown),
        cmocka_unit_test_setup_teardown(test_shadow_scope_id_shared_by_identical_sheets, setup, teardown),
        cmocka_unit_test_setup_teardown(test_indexeddb_core, setup, teardown),
        cmocka_unit_test_setup_teardown(test_platform_streams, setup, teardown),
        cmocka_unit_test_setup_teardown(test_platform_element_surface, setup, teardown),
        cmocka_unit_test_setup_teardown(test_repl_rules_lists_matching_rules_by_cascade, setup, teardown),
        cmocka_unit_test_setup_teardown(test_inner_scroll_container, setup, teardown),
        cmocka_unit_test_setup_teardown(test_fragment_setter_yields_to_prototype, setup, teardown),
        cmocka_unit_test_setup_teardown(test_import_node_upgrades_custom_elements, setup, teardown),
        cmocka_unit_test_setup_teardown(test_io_observe_after_layout_reports, setup, teardown),
        cmocka_unit_test_setup_teardown(test_io_untrusted_stays_synthetic, setup, teardown),
        cmocka_unit_test(test_geom_null_ctx),
        cmocka_unit_test_setup_teardown(test_history_push_replace_update_location, setup, teardown),
        cmocka_unit_test_setup_teardown(test_history_cross_origin_is_security_error, setup, teardown),
        cmocka_unit_test_setup_teardown(test_history_popstate_restores_entry, setup, teardown),
        cmocka_unit_test_setup_teardown(test_history_go_records_delta, setup, teardown),
        cmocka_unit_test_setup_teardown(test_history_is_bounded, setup, teardown),
        cmocka_unit_test_setup_teardown(test_ws_absent_until_enabled, setup, teardown),
        cmocka_unit_test_setup_teardown(test_frames_top_document_parent_is_self, setup, teardown),
        cmocka_unit_test_setup_teardown(test_frames_child_document_posts_to_parent_and_top, setup, teardown),
        cmocka_unit_test_setup_teardown(test_frames_iframe_discovery_and_child_post, setup, teardown),
        cmocka_unit_test_setup_teardown(test_frames_message_delivery_sets_origin_and_source, setup, teardown),
        cmocka_unit_test_setup_teardown(test_frames_named_access, setup, teardown),
        cmocka_unit_test_setup_teardown(test_frames_oversize_payload_rejected, setup, teardown),
        cmocka_unit_test_setup_teardown(test_ws_lifecycle_records_ops_and_fires_events, setup, teardown),
        cmocka_unit_test_setup_teardown(test_ws_rejects_plaintext_and_caps, setup, teardown),
        cmocka_unit_test_setup_teardown(test_storage_untrusted_stays_ephemeral, setup, teardown),
        cmocka_unit_test_setup_teardown(test_named_access_without_its_helpers, setup, teardown),
        cmocka_unit_test_setup_teardown(test_storage_seeded_and_dirty_snapshot, setup, teardown),
        cmocka_unit_test_setup_teardown(test_storage_quota_exceeded, setup, teardown),
        cmocka_unit_test_setup_teardown(test_storage_areas_are_apart, setup, teardown),
        cmocka_unit_test_setup_teardown(test_dom_ordered_insertion, setup, teardown),
        cmocka_unit_test_setup_teardown(test_dom_childnode_mixins, setup, teardown),
        cmocka_unit_test_setup_teardown(test_dom_interface_prototypes, setup, teardown),
        cmocka_unit_test_setup_teardown(test_dom_template_content, setup, teardown),
        cmocka_unit_test_setup_teardown(test_current_script_values_and_methods, setup, teardown),
        cmocka_unit_test_setup_teardown(test_current_script_is_the_real_element, setup, teardown),
        cmocka_unit_test_setup_teardown(test_ext_tree_navigation, setup, teardown),
        cmocka_unit_test_setup_teardown(test_ext_compare_document_position, setup, teardown),
        cmocka_unit_test_setup_teardown(test_ext_shadow_root, setup, teardown),
        cmocka_unit_test_setup_teardown(test_ext_tree_walker_terminates, setup, teardown),
        cmocka_unit_test_setup_teardown(test_host_keys_edit_move_and_press, setup, teardown),
        cmocka_unit_test_setup_teardown(test_mouse_right_button, setup, teardown),
        cmocka_unit_test_setup_teardown(test_window_selection_reaches_page, setup, teardown),
        cmocka_unit_test_setup_teardown(test_range_and_selection, setup, teardown),
        cmocka_unit_test_setup_teardown(test_ext_document_helpers, setup, teardown),
        cmocka_unit_test_setup_teardown(test_shims_survive_globalthis_rebinding, setup, teardown),
        cmocka_unit_test_setup_teardown(test_interfaces_window_and_canvas, setup, teardown),
        cmocka_unit_test_setup_teardown(test_ext_blob_family, setup, teardown),
        cmocka_unit_test_setup_teardown(test_ext_insert_adjacent, setup, teardown),
        cmocka_unit_test_setup_teardown(test_attributes_is_array_like, setup, teardown),
        cmocka_unit_test_setup_teardown(test_collections_hold_connected_elements_in_order, setup, teardown),
        cmocka_unit_test_setup_teardown(test_match_media_follows_the_real_viewport, setup, teardown),
        cmocka_unit_test_setup_teardown(test_host_tasks_survive_a_replaced_timer, setup, teardown),
        cmocka_unit_test_setup_teardown(test_ext_prototype_delegation, setup, teardown),
        cmocka_unit_test_setup_teardown(test_intl_surface, setup, teardown),
        cmocka_unit_test_setup_teardown(test_lifecycle_listeners_get_event, setup, teardown),
        cmocka_unit_test_setup_teardown(test_ready_state_walks_loading_interactive_complete, setup, teardown),
        cmocka_unit_test_setup_teardown(test_custom_element_reactions_nest, setup, teardown),
        cmocka_unit_test_setup_teardown(test_custom_element_reactions_through_template_fragment, setup, teardown),
        cmocka_unit_test_setup_teardown(test_custom_element_found_in_subtree_with_many_definitions, setup, teardown),
        cmocka_unit_test_setup_teardown(test_anchor_url_decomposition, setup, teardown),
        cmocka_unit_test_setup_teardown(test_trusted_fetch_request_response, setup, teardown),
        cmocka_unit_test_setup_teardown(test_trusted_request_bodies, setup, teardown),
        cmocka_unit_test_setup_teardown(test_ext_is_equal_node, setup, teardown),
        cmocka_unit_test_setup_teardown(test_text_nodes_are_real, setup, teardown),
        cmocka_unit_test_setup_teardown(test_xml_serializer_covers_fragments_and_text, setup, teardown),
        cmocka_unit_test_setup_teardown(test_trusted_request_headers_cross_to_host, setup, teardown),
        cmocka_unit_test_setup_teardown(test_trusted_xhr_event_target_and_response_headers, setup, teardown),
        cmocka_unit_test_setup_teardown(test_trusted_fetch_exposes_response_headers, setup, teardown),
        cmocka_unit_test_setup_teardown(test_trusted_send_beacon_can_be_patched, setup, teardown),
        cmocka_unit_test_setup_teardown(test_ce_create_runs_constructor, setup, teardown),
        cmocka_unit_test_setup_teardown(test_ce_define_upgrades_existing, setup, teardown),
        cmocka_unit_test_setup_teardown(test_ce_connected_callbacks, setup, teardown),
        cmocka_unit_test_setup_teardown(test_ce_attribute_changed_sync, setup, teardown),
        cmocka_unit_test_setup_teardown(test_shadow_host_children_are_light, setup, teardown),
        cmocka_unit_test_setup_teardown(test_shadow_host_text_and_html_are_light, setup, teardown),
        cmocka_unit_test_setup_teardown(test_shadow_contains_and_active_element, setup, teardown),
        cmocka_unit_test_setup_teardown(test_ce_define_upgrades_in_shadow, setup, teardown),
        cmocka_unit_test_setup_teardown(test_ce_attribute_changed, setup, teardown),
        cmocka_unit_test_setup_teardown(test_ce_sync_on_mutation, setup, teardown),
        cmocka_unit_test_setup_teardown(test_ce_define_validation, setup, teardown),
        cmocka_unit_test_setup_teardown(test_text_codec, setup, teardown),
        cmocka_unit_test_setup_teardown(test_hot_members_scale, setup, teardown),
        cmocka_unit_test_setup_teardown(test_live_same_objects, setup, teardown),
        cmocka_unit_test_setup_teardown(test_trusted_send_beacon, setup, teardown),
        cmocka_unit_test_setup_teardown(test_trusted_worker, setup, teardown),
        cmocka_unit_test_setup_teardown(test_regexp_with_many_groups, setup, teardown),
        cmocka_unit_test_setup_teardown(test_worker_shares_the_binary_types, setup, teardown),
        cmocka_unit_test_setup_teardown(test_port_transfer_in_realm, setup, teardown),
        cmocka_unit_test_setup_teardown(test_video_shim_no_video, setup, teardown),
        cmocka_unit_test_setup_teardown(test_video_shim_uses_index_1, setup, teardown),
        cmocka_unit_test_setup_teardown(test_video_shim_video_data_wins, setup, teardown),
        cmocka_unit_test_setup_teardown(test_video_shim_relative_url_resolved, setup, teardown),
        cmocka_unit_test_setup_teardown(test_video_shim_empty_html, setup, teardown),
        cmocka_unit_test(test_video_shim_null_ctx),
        cmocka_unit_test_setup_teardown(test_video_from_scripts_jkanime_style, setup, teardown),
        cmocka_unit_test_setup_teardown(test_video_from_scripts_video_data_is_variable, setup, teardown),
        cmocka_unit_test_setup_teardown(test_video_from_scripts_relative_resolved, setup, teardown),
        cmocka_unit_test_setup_teardown(test_sandbox_and_rellist_token_lists, setup, teardown),
        cmocka_unit_test_setup_teardown(test_document_contains_and_position, setup, teardown),
        cmocka_unit_test_setup_teardown(test_classlist_is_iterable_like_domtokenlist, setup, teardown),
        cmocka_unit_test_setup_teardown(test_canvas_element_inherits_html_element, setup, teardown),
        cmocka_unit_test_setup_teardown(test_frames_blank_iframe_has_writable_document, setup, teardown),
        cmocka_unit_test_setup_teardown(test_frames_blank_iframe_document_and_window_are_event_targets, setup, teardown),
        cmocka_unit_test_setup_teardown(test_fragment_proto_swap_native_reentry, setup, teardown),
        cmocka_unit_test_setup_teardown(test_custom_element_tick_skips_unchanged_document, setup, teardown),
        cmocka_unit_test_setup_teardown(test_video_from_scripts_video_data_string, setup, teardown),
        cmocka_unit_test_setup_teardown(test_video_from_scripts_no_video, setup, teardown),
        cmocka_unit_test(test_video_from_scripts_null_args),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
