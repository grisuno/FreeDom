#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <string.h>
#include <cmocka.h>

#include "tab.h"

/* What the interfaces declare (spec/js_idl.md, spec/js_web.md 13-14), through a real worker. Expected values are Firefox's. */

static const char H[] =
    "<svg id=s><filter id=f><feGaussianBlur stdDeviation='3 4'/><feColorMatrix type=saturate values='1 2 3'/><feFuncR type=table tableValues='0 1'/></filter>"
    "<linearGradient id=l gradientUnits=userSpaceOnUse spreadMethod=reflect><stop offset='50%'/></linearGradient><marker id=m orient=auto refX=3 />"
    "<text id=t textLength=30>aa</text></svg><marquee id=q>a</marquee><table><caption id=c align=top></caption></table>"
    "<script>var $=function(i){ return document.getElementById(i); };</script>";

static tab *g_tab;

static void eval(const char *js, const char *expected) {
    tab_eval_result r;
    assert_int_equal(tab_eval(g_tab, js, strlen(js), &r), TAB_OK);
    assert_non_null(r.value);
    if (strcmp(r.value, expected) != 0) print_error("%s\n", js);
    assert_string_equal(r.value, expected);
    tab_eval_result_free(&r);
}

static int setup(void **state) {
    (void)state;
    tab_page p;
    if (tab_open(&g_tab) != TAB_OK || tab_load_full(g_tab, H, sizeof H - 1, "https://site.test/", 1, 0, 0, &p) != TAB_OK) return -1;
    tab_page_free(&p);
    return 0;
}

static int teardown(void **state) { (void)state; tab_close(g_tab); return 0; }

static void test_singletons_own_nothing(void **state) {
    (void)state;
    eval("[crypto,screen,performance,performance.timing,screen.orientation,navigator].map(function(o){ return Object.getOwnPropertyNames(o).length; }).join()", "0,0,0,0,0,0");
    eval("[crypto instanceof Crypto,screen instanceof Screen,performance instanceof Performance,performance instanceof EventTarget].join()", "true,true,true,true");
    eval("try{ Screen.prototype.width }catch(e){ e.name+': '+e.message }", "TypeError: 'get width' called on an object that does not implement interface Screen.");
    eval("try{ Navigator.prototype.userAgent }catch(e){ e.name }", "TypeError");
    eval("var w=screen.width; screen.width=1; Object.getOwnPropertyDescriptor(Screen.prototype,'width').get.name+(screen.width===w)", "get widthtrue");
    eval("[crypto.randomUUID().length,performance.now()>=0,performance.timing.domLoading>0].join()", "36,true,true");
    eval("typeof Screen.prototype.mozLockOrientation+screen.left", "function0");       /* a shim's own survives the seal */
}

static void test_declared_on_the_prototype(void **state) {
    (void)state;
    eval("['text','stream','arrayBuffer','size'].every(function(k){ return Object.keys(Blob.prototype).indexOf(k)>=0; })", "true");
    eval("Object.getOwnPropertyNames(Blob.prototype).some(function(k){ return k.charAt(0)==='_'; })", "false");
    eval("['querySelector' in DocumentFragment.prototype,'host' in ShadowRoot.prototype,'has' in CustomStateSet.prototype,'item' in DOMStringList.prototype].join()", "true,true,true,true");
    eval("[KeyboardEvent.DOM_VK_RETURN,KeyboardEvent.DOM_VK_F12,new KeyboardEvent('a').DOM_VK_A].join()", "13,123,65");
    eval("var e=new GamepadEvent('g'); [e instanceof Event,e.gamepad].join()", "true,");
}

static void test_svg_attributes(void **state) {
    (void)state;
    eval("var B=$('f').children[0]; [B.stdDeviationX.baseVal,B.stdDeviationY.baseVal,(B.setStdDeviation(1,2),B.getAttribute('stdDeviation')),(B.stdDeviationY.baseVal=5,B.getAttribute('stdDeviation')),B.x.baseVal.valueAsString].join('|')", "3|4|1 2|1 5|0%");
    eval("var C=$('f').children[1], L=C.values.baseVal; [C.type.baseVal,SVGFEColorMatrixElement.SVG_FECOLORMATRIX_TYPE_SATURATE,L.length,L.getItem(1).value,(L.removeItem(0),C.getAttribute('values'))].join('|')", "2|2|3|2|2 3");
    eval("try{ L.getItem(9) }catch(e){ e.name }", "IndexSizeError");
    eval("try{ C.type.baseVal=99 }catch(e){ e.name }", "TypeError");
    eval("var G=$('l'); [G.gradientUnits.baseVal,G.spreadMethod.baseVal,G.firstChild.offset.baseVal,G instanceof SVGGradientElement].join()", "1,2,0.5,true");
    eval("var M=$('m'); [M.orientType.baseVal,M.refX.baseVal.value,(M.setOrientToAngle({value:30}),M.orientAngle.baseVal.value),M.orientType.baseVal].join()", "1,3,30,2");
    eval("[$('t') instanceof SVGTextContentElement,$('t') instanceof SVGTextPositioningElement,$('t') instanceof SVGGraphicsElement,$('t').textLength.baseVal.value].join()", "true,true,true,30");
    eval("[SVGMaskElement.SVG_MASKTYPE_ALPHA,SVGUnitTypes.SVG_UNIT_TYPE_OBJECTBOUNDINGBOX,$('f').children[2].tableValues.baseVal.length].join()", "1,2,2");
}

static void test_legacy_members(void **state) {
    (void)state;
    eval("[$('q').scrollAmount,$('q').loop,$('c').align,'align' in document.createElement('span')].join()", "6,-1,top,false");
    eval("var O=document.createElement('object'); [O.validity.valid,O.willValidate,O.contentDocument].join()", "true,false,");
    eval("Document.parseHTMLUnsafe('<b>x</b>').body.innerHTML", "<b>x</b>");
    eval("document.body.mozMatchesSelector('body')", "true");
    eval("[typeof scrollByLines,typeof scrollByPages,String(external)].join()", "function,function,[object External]");
}

int main(int argc, char **argv) {
    tab_worker_dispatch(argc, argv);
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_singletons_own_nothing),
        cmocka_unit_test(test_declared_on_the_prototype),
        cmocka_unit_test(test_svg_attributes),
        cmocka_unit_test(test_legacy_members),
    };
    return cmocka_run_group_tests(tests, setup, teardown);
}
