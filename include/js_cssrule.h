/*
 * js_cssrule -- the CSSOM rule tree behind every sheet script can read (spec/js_cssrule.md).
 *
 * A sheet or a grouping rule keeps its rules as the author's text plus, once asked for, the CSSRule
 * object of each: the text reaches the cascade untouched until the page edits that rule. Installs the
 * rule interfaces, document.styleSheets and the `sheet` of <style>/<link>. No capability: the input
 * and the output are the page's own CSS text.
 */
#ifndef FREEDOM_JS_CSSRULE_H
#define FREEDOM_JS_CSSRULE_H

#include "js_sandbox.h"

/* Before js_adopt (which builds its sheets on the stores) and after the interface stubs. 0 or -1. */
int jcu_install(js_context *ctx);

#endif
