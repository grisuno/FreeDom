#ifndef FREEDOM_JS_REFLECT_H
#define FREEDOM_JS_REFLECT_H

/*
 * js_reflect -- the DOM surface every browser has and pages call unguarded: namespaced attributes,
 * reflected attributes, Node constants, tables, dialogs, form association, style.sheet. A shim over
 * the sealed `dom` natives; opens no capability. Contract: spec/js_reflect.md.
 */

#include "js_sandbox.h"

/* Installs the surface. Runs after jdx_install and before the custom elements. 0 or -1. */
int jrf_install(js_context *ctx);

/* navigator's permission-gated APIs, which exist and answer "denied". Trusted pages only, before
 * jn_seal. 0 or -1. */
int jrf_install_navigator(js_context *ctx);

#endif
