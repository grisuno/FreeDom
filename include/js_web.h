/*
 * js_web -- the web platform interfaces written as host scripts in src/shims (spec/js_web.md): Web
 * Animations, popovers and modal dialogs, the performance timeline, the SVG DOM, XPath, compression
 * streams, URLPattern, EventSource and smaller ones.
 *
 * Nothing here opens a capability: what needs the network goes through the page's own gated fetch, and
 * what would need a permission answers as when the user refuses it.
 */
#ifndef FREEDOM_JS_WEB_H
#define FREEDOM_JS_WEB_H

#ifdef __cplusplus
#error "C only"
#endif

#include "js_sandbox.h"

/* Most bytes one chunk may inflate to before the stream errors. */
#define JWB_MAX_INFLATE ((size_t)64u * 1024u * 1024u)

/* The page-independent part, after every other shim of the document. 0 or -1. */
int jwb_install(js_context *ctx);
/* The members of `performance` and `navigator`, once the page's identity made them. 0 or -1. */
int jwb_install_page(js_context *ctx);
/* Worker, for a trusted page, over the realm natives js_install_realms just made. 0 or -1. */
int jwb_install_workers(js_context *ctx);
/* A page without a network: the interfaces whose only use is one are not there. 0 or -1. */
int jwb_no_network(js_context *ctx);

/* Compiles the page's on<type>="..." attributes (spec/js_dom.md). Only for a trusted page whose policy admits them;
 * elsewhere they were removed at parsing. 0, or -1. */
int jwb_install_inline(js_context *jc);

/* Web Audio over the natives jau_install just made (spec/web_audio.md). 0 or -1. */
int jwb_install_audio(js_context *jc);

#endif
