/*
 * TDD suite for js_env (anti_fp <-> JS environment bridge).
 *
 * RED state until src/js_env.c exists: this links and fails on purpose.
 *
 * Build: make test   (cmocka + vendored quickjs + lexbor for the coexistence test)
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
#include "js_dom.h"
#include "js_env.h"
#include "js_sandbox.h"

typedef struct fixture {
    js_context *ctx;
} fixture;

static int setup(void **state) {
    fixture *f = (fixture *)calloc(1, sizeof *f);
    if (f == NULL) return -1;
    if (js_context_new(NULL, &f->ctx) != JS_OK) return -1;
    if (je_install(f->ctx, 1680, 1050) != JE_OK) return -1;
    *state = f;
    return 0;
}

static int teardown(void **state) {
    fixture *f = (fixture *)*state;
    if (f != NULL) {
        js_context_free(f->ctx);
        free(f);
    }
    return 0;
}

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
    assert_int_equal(je_install(NULL, 1920, 1080), JE_ERR_NULL_ARG);

    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    assert_int_equal(je_install(ctx, 1920, 1080), JE_OK);
    js_context_free(ctx);
}

/* The user's identity override (spec/identity.md) reaches navigator.userAgent and language(s);
 * appVersion stays the platform token, as in Firefox (general.useragent.override leaves it). */
static void test_install_identity_override(void **state) {
    (void)state;
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    assert_int_equal(je_install_identity(ctx, 1920, 1080, "Mozilla/5.0 Mine", "es-AR,es,en"), JE_OK);
    fixture f = { ctx };
    EXPECT(&f, "[navigator.userAgent,navigator.appVersion,navigator.language,navigator.languages.join('|'),"
               "Object.isFrozen(navigator.languages)||Object.isExtensible(navigator.languages)].join(';')",
           "Mozilla/5.0 Mine;5.0 (X11);es-AR;es-AR|es|en;false");
    js_context_free(ctx);
    /* NULL = the normalized default, byte for byte what je_install gives. */
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    assert_int_equal(je_install_identity(ctx, 1920, 1080, NULL, NULL), JE_OK);
    f.ctx = ctx;
    EXPECT(&f, "navigator.language+'|'+navigator.languages.join()", "en-US|en-US,en");
    js_context_free(ctx);
}

/* --- normalized identity --- */

static void test_navigator_identity(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "navigator.userAgent.indexOf('Firefox') >= 0", "true");
    EXPECT(f, "navigator.userAgent.length > 0", "true");
    EXPECT(f, "navigator.language", "en-US");
    EXPECT(f, "navigator.languages.length", "2");
    EXPECT(f, "navigator.languages[0]", "en-US");
    EXPECT(f, "navigator.languages[1]", "en");
    EXPECT(f, "navigator.platform", "Linux x86_64");
    EXPECT(f, "navigator.vendor === ''", "true");
    EXPECT(f, "navigator.hardwareConcurrency", "2");
    EXPECT(f, "typeof navigator.deviceMemory", "undefined");   /* Firefox has none (Chrome-only) */
    EXPECT(f, "navigator.webdriver", "false");
    EXPECT(f, "navigator.doNotTrack", "unspecified");   /* Firefox with DNT unset */
}

/* --- legacy navigator properties (Hito 30b) --- */

static void test_legacy_nav_props(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "navigator.appCodeName", "Mozilla");
    EXPECT(f, "navigator.appName", "Netscape");
    EXPECT(f, "navigator.product", "Gecko");
    EXPECT(f, "navigator.productSub", "20100101");
    EXPECT(f, "navigator.oscpu", "Linux x86_64");
    EXPECT(f, "navigator.appVersion.length > 0", "true");
    EXPECT(f, "navigator.buildID.length > 0", "true");
}

static void test_bool_nav_props(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "navigator.maxTouchPoints", "0");
    EXPECT(f, "navigator.onLine", "true");
    EXPECT(f, "navigator.cookieEnabled", "true");
}

/* --- plugins and mimeTypes (Hito 30b) --- */

static void test_navigator_plugins(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "navigator.plugins.length > 0", "true");
    EXPECT(f, "navigator.plugins[0].name.length > 0", "true");
    EXPECT(f, "navigator.plugins[0].filename.length > 0", "true");
    EXPECT(f, "typeof navigator.plugins.refresh", "function");
}

static void test_navigator_mime_types(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "navigator.mimeTypes.length >= 2", "true");
    EXPECT(f, "navigator.mimeTypes[0].type === 'application/pdf'", "true");
    EXPECT(f, "navigator.mimeTypes[0].suffixes === 'pdf'", "true");
}

/* --- crypto (Hito 30b) --- */

static void test_crypto_present(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "typeof crypto", "object");
    EXPECT(f, "typeof crypto.getRandomValues", "function");
    EXPECT(f, "typeof crypto.randomUUID", "function");
    EXPECT(f, "typeof crypto.subtle", "object");
}

static void test_crypto_random_uuid(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var u=crypto.randomUUID(); typeof u", "string");
    EXPECT(f, "var u=crypto.randomUUID(); u.split('-').length===5?'ok':'bad'", "ok");
    EXPECT(f, "var u=crypto.randomUUID(); u.charAt(14)==='4'?'v4':'not-v4'", "v4");
    EXPECT(f, "var a=crypto.randomUUID(),b=crypto.randomUUID(); a!==b?'distinct':'equal'",
           "distinct");
}

static void test_crypto_random_values(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var a=new Uint8Array(32); crypto.getRandomValues(a);"
              "var z=0;for(var i=0;i<32;i++)z|=a[i]; z>0?'filled':'empty'", "filled");
    EXPECT(f, "var a=new Uint32Array(4); var b=crypto.getRandomValues(a);"
              "a===b?'returned-same':'different'", "returned-same");
}

/* The view is the contract: only bytes [byteOffset, byteOffset+byteLength) change. The old code
 * filled the whole underlying ArrayBuffer starting at byteOffset (a write past the view, and
 * past the buffer for a nonzero offset) and left a pending "ArrayBuffer object expected". */
static void test_crypto_random_values_respects_view(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var b=new Uint8Array(64); var v=b.subarray(8,16); crypto.getRandomValues(v);"
              "var out=0,in_=0; for(var i=0;i<64;i++){ if(i>=8&&i<16) in_|=b[i]; else out|=b[i]; }"
              "(out===0&&in_>0)?'confined':('leak:'+out+','+in_)", "confined");
    EXPECT(f, "var a=new Uint16Array(new ArrayBuffer(32),8,4); crypto.getRandomValues(a);"
              "var u=new Uint8Array(a.buffer); var o=0; for(var i=0;i<32;i++) if(i<8||i>=16) o|=u[i]; o===0?'ok':'leak'", "ok");
    EXPECT(f, "try{ crypto.getRandomValues(new Float32Array(2)); 'no-throw' }catch(e){ e.name }", "TypeMismatchError");
    EXPECT(f, "try{ crypto.getRandomValues({}); 'no-throw' }catch(e){ e instanceof TypeError ? 'TypeError' : e.name }", "TypeError");
    EXPECT(f, "try{ crypto.getRandomValues(new Uint8Array(65537)); 'no-throw' }catch(e){ e.name }", "QuotaExceededError");
    EXPECT(f, "(function(){ var r=crypto.getRandomValues(new Uint8Array(0)); return r.length; })()", "0");
}

/* --- screen orientation (Hito 30b) --- */

static void test_screen_orientation(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "typeof screen.orientation", "object");
    EXPECT(f, "screen.orientation.type", "landscape-primary");
    EXPECT(f, "screen.orientation.angle", "0");
    EXPECT(f, "typeof screen.orientation.addEventListener", "function");
}

/* --- screen bucketing: real (1680,1050) snaps to 1600x900 --- */

static void test_screen_bucketed(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "screen.width", "1600");
    EXPECT(f, "screen.height", "900");
    EXPECT(f, "screen.availWidth === screen.width", "true");
    EXPECT(f, "screen.availHeight === screen.height", "true");
    EXPECT(f, "screen.colorDepth", "24");
    EXPECT(f, "screen.pixelDepth", "24");
}

/* --- coarse clocks --- */

static void test_clocks_coarse(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "Date.now() % 100", "0");
    EXPECT(f, "Date.now() > 1700000000000", "true");
    EXPECT(f, "typeof performance.now()", "number");
    EXPECT(f, "performance.now() % 100", "0");
    EXPECT(f, "performance.now() >= 0", "true");
}

/* performance.timing / navigation / getEntries*: present (real analytics read them)
 * and identity-safe -- every timing field is the same fixed epoch (deltas are 0),
 * entry lists are empty, so no real navigation timing leaks. */
static void test_performance_timing_identity_safe(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "typeof performance.timing", "object");
    EXPECT(f, "performance.timing.responseStart - performance.timing.navigationStart", "0");
    EXPECT(f, "performance.timing.loadEventEnd - performance.timing.navigationStart", "0");
    EXPECT(f, "typeof performance.timeOrigin", "number");
    EXPECT(f, "performance.navigation.type", "0");
    EXPECT(f, "performance.getEntriesByType('navigation').length", "0");
    EXPECT(f, "typeof performance.mark", "function");
    /* Sealed: a script cannot add or replace fields. */
    EXPECT(f, "try{performance.timing.responseStart=5}catch(e){};"
              "performance.timing.responseStart === performance.timing.navigationStart", "true");
}

/* --- the API cannot be hijacked --- */

static void test_unforgeable(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "try{navigator.userAgent='x'}catch(e){};"
              "navigator.userAgent.indexOf('Firefox') >= 0", "true");
    /* navigator is an ordinary extensible object with NO own identity field, as in a
     * browser (spec/js_native.md): an expando is the page talking to itself, while every
     * identity field is a prototype getter without a setter. */
    EXPECT(f, "navigator.injected=1; Object.getOwnPropertyNames(navigator).join()", "injected");
    EXPECT(f, "'use strict';var t=0;try{navigator.platform='Win32'}catch(e){t=1}; t+navigator.platform",
           "1Linux x86_64");
    EXPECT(f, "try{screen.width=10}catch(e){}; screen.width", "1600");
    /* Date.now cannot be restored to a high-resolution real clock. */
    EXPECT(f, "try{Date.now=function(){return 12345}}catch(e){}; Date.now()%100",
           "0");
}

/* --- screen edge cases never crash, fall to smallest bucket --- */

static void test_screen_edges(void **state) {
    (void)state;
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    assert_int_equal(je_install(ctx, 0, 0), JE_OK);
    js_result r;
    const char *probe = "screen.width > 0";
    assert_int_equal(js_eval(ctx, probe, strlen(probe), &r), JS_OK);
    assert_string_equal(r.value, "true");
    js_result_free(&r);
    js_context_free(ctx);

    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    assert_int_equal(je_install(ctx, -1, -1), JE_OK);
    js_context_free(ctx);
}


/* --- trusted-host fidelity (owner decision 2026-10-26) --- */

static void test_trusted_fidelity_clock_is_millisecond_and_consistent(void **state) {
    (void)state;
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    assert_int_equal(je_install(ctx, 1920, 1080), JE_OK);
    const char *probe =
        "(function(){ var seen={}, n=0, t0=Date.now(), t;"
        "  while((t=Date.now())-t0<150){ if(!seen[t]){ seen[t]=1; n++; } }"
        "  return n; })()";
    js_result r;
    assert_int_equal(js_eval(ctx, probe, strlen(probe), &r), JS_OK);
    assert_true(atoi(r.value) <= 4);                        /* default: a 100 ms grid */
    js_result_free(&r);

    js_context_free(ctx);
    ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    assert_int_equal(je_install_identity_trusted(ctx, 1920, 1080, NULL, NULL, 1), JE_OK);
    assert_int_equal(js_eval(ctx, probe, strlen(probe), &r), JS_OK);
    assert_true(atoi(r.value) > 20);                        /* trusted: 1 ms steps */
    js_result_free(&r);
    const char *cons = "Math.abs((performance.timeOrigin+performance.now())-Date.now())<50";
    assert_int_equal(js_eval(ctx, cons, strlen(cons), &r), JS_OK);
    assert_string_equal(r.value, "true");
    js_result_free(&r);
    assert_int_equal(je_install_identity_trusted(NULL, 1, 1, NULL, NULL, 1), JE_ERR_NULL_ARG);
    js_context_free(ctx);
}

static void test_canvas_readback_exact_for_trusted(void **state) {
    (void)state;
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    assert_int_equal(je_install(ctx, 1920, 1080), JE_OK);
    assert_int_equal(je_install_canvas(ctx, JE_READBACK_EXACT), JE_OK);
    const char *src =
        "(function(){ var a=new Uint8Array(4096), i; for(i=0;i<a.length;i++) a[i]=(i*7)&255;"
        "  var p=__fpCanvas.readback(a), q=__fpAudio.readback(a);"
        "  for(i=0;i<a.length;i++) if(p[i]!==a[i]||q[i]!==a[i]) return 'diff@'+i;"
        "  return 'same'; })()";
    js_result r;
    assert_int_equal(js_eval(ctx, src, strlen(src), &r), JS_OK);
    assert_string_equal(r.value, "same");
    js_result_free(&r);
    js_context_free(ctx);
}


/* --- crypto.subtle.digest (spec/js_env.md) --- */

static void test_subtle_digest_resolves_known_vectors(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var out=[]; function hx(b){ return Array.prototype.map.call(new Uint8Array(b),"
              "function(x){ return ('0'+x.toString(16)).slice(-2); }).join(''); }"
              "var u=new Uint8Array([97,98,99]);"
              "crypto.subtle.digest('SHA-256',u).then(function(b){ out.push(hx(b)); });"
              "crypto.subtle.digest({name:'sha-1'},u.buffer).then(function(b){ out.push(hx(b)); });"
              "crypto.subtle.digest('SHA-512',new DataView(u.buffer,1,1)).then(function(b){ out.push(b.byteLength); });"
              "typeof crypto.subtle.digest('SHA-256',u).then", "function");
    (void)js_pump_jobs(f->ctx, 100);
    EXPECT(f, "out.join('|')",
           "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad|"
           "a9993e364706816aba3e25717850c26c9cd0d89d|64");
}

static void test_subtle_digest_rejects_bad_input(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var r=[]; crypto.subtle.digest('MD5',new Uint8Array(1)).catch(function(e){ r.push(e.name); });"
              "crypto.subtle.digest('SHA-256','text').catch(function(e){ r.push(e.name); });"
              "crypto.subtle.digest('SHA-256').catch(function(e){ r.push(e.name); }); 'queued'", "queued");
    (void)js_pump_jobs(f->ctx, 100);
    EXPECT(f, "r.join(',')", "NotSupportedError,TypeError,TypeError");
}

/* --- crypto.subtle keys (spec/webcrypto.md) --- */

/* accounts.google.com, measured in Firefox: ECDH P-256 pair, raw public, jwk private. */
static void test_subtle_ecdh_pair_like_google(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var g=[]; crypto.subtle.generateKey({name:'ECDH',namedCurve:'P-256'},true,['deriveKey']).then(function(p){"
              " g.push(Object.prototype.toString.call(p.privateKey), p.publicKey.type, p.privateKey.type,"
              "   JSON.stringify(p.publicKey.algorithm), p.publicKey.usages.length, p.privateKey.usages.join());"
              " return crypto.subtle.exportKey('raw',p.publicKey).then(function(r){ var u=new Uint8Array(r); g.push(u.length,u[0]);"
              "   return crypto.subtle.exportKey('jwk',p.privateKey); }).then(function(j){"
              "   g.push(Object.keys(j).join(), j.d.length, j.x.length); }); }).catch(function(e){ g.push('ERR '+e); }); 'q'", "q");
    (void)js_pump_jobs(f->ctx, 100);
    EXPECT(f, "g.join('|')", "[object CryptoKey]|public|private|{\"name\":\"ECDH\",\"namedCurve\":\"P-256\"}|0|deriveKey|"
              "65|4|crv,d,ext,key_ops,kty,x,y|43|43");
}

static void test_subtle_ecdh_agreement_and_aes(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "function A(s){ return new Uint8Array(s.split('').map(function(c){ return c.charCodeAt(0); })); } var h=[], S=crypto.subtle, E={name:'ECDH',namedCurve:'P-384'};"
              "Promise.all([S.generateKey(E,false,['deriveBits','deriveKey']),S.generateKey(E,false,['deriveBits'])]).then(function(k){"
              " return Promise.all([S.deriveBits({name:'ECDH',public:k[1].publicKey},k[0].privateKey,384),"
              "  S.deriveBits({name:'ECDH',public:k[0].publicKey},k[1].privateKey,384),"
              "  S.deriveKey({name:'ECDH',public:k[1].publicKey},k[0].privateKey,{name:'AES-GCM',length:256},false,['encrypt','decrypt'])]); })"
              ".then(function(r){ var a=new Uint8Array(r[0]), b=new Uint8Array(r[1]); h.push(a.length, a.every(function(x,i){ return x===b[i]; }));"
              " var key=r[2], iv=new Uint8Array(12), pt=A('freedom');"
              " return S.encrypt({name:'AES-GCM',iv:iv},key,pt).then(function(ct){ h.push(ct.byteLength);"
              "  var bad=new Uint8Array(ct.slice(0)); bad[0]^=1;"
              "  return S.decrypt({name:'AES-GCM',iv:iv},key,ct).then(function(p){ h.push(String.fromCharCode.apply(null,new Uint8Array(p)));"
              "   return S.decrypt({name:'AES-GCM',iv:iv},key,bad); }).catch(function(e){ h.push(e.name); }); });"
              " }).catch(function(e){ h.push('ERR '+e); }); 'q'", "q");
    (void)js_pump_jobs(f->ctx, 200);
    EXPECT(f, "h.join('|')", "48|true|23|freedom|OperationError");
}

static void test_subtle_sign_verify_and_guards(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "function A(s){ return new Uint8Array(s.split('').map(function(c){ return c.charCodeAt(0); })); } var v=[], S=crypto.subtle, m=A('m');"
              "S.generateKey({name:'ECDSA',namedCurve:'P-256'},false,['sign','verify']).then(function(p){"
              " return S.sign({name:'ECDSA',hash:'SHA-256'},p.privateKey,m).then(function(sig){ v.push(sig.byteLength);"
              "  return Promise.all([S.verify({name:'ECDSA',hash:'SHA-256'},p.publicKey,sig,m),"
              "   S.verify({name:'ECDSA',hash:'SHA-256'},p.publicKey,sig,new Uint8Array([1])),"
              "   S.exportKey('jwk',p.privateKey).catch(function(e){ return e.name; }),"
              "   S.sign({name:'ECDSA',hash:'SHA-256'},p.publicKey,m).catch(function(e){ return e.name; })]); }); })"
              ".then(function(r){ v.push(r.join()); return S.importKey('raw',A('Jefe'),{name:'HMAC',hash:'SHA-256'},false,['sign']); })"
              ".then(function(k){ return S.sign('HMAC',k,A('what do ya want for nothing?')); })"
              ".then(function(b){ v.push(new Uint8Array(b)[0].toString(16)); return S.generateKey({name:'DSA'},true,['encrypt']); })"
              ".catch(function(e){ v.push(e.name); }); 'q'", "q");
    (void)js_pump_jobs(f->ctx, 200);
    EXPECT(f, "v.join('|')", "64|true,false,InvalidAccessError,InvalidAccessError|5b|NotSupportedError");
    EXPECT(f, "[typeof CryptoKey, String(crypto.subtle), Object.keys(crypto.subtle).length, crypto.subtle.importKey.length].join()",
           "function,[object SubtleCrypto],0,5");
}

/* Discord's sign-in by QR code, step by step: an RSA-OAEP pair, its public half as SPKI, a nonce
 * encrypted for it and decrypted here. Then the two signature schemes and the JWK round trip. */
static void test_subtle_rsa(void **state) {
    fixture *f = (fixture *)*state;
    EXPECT(f, "var v=[], S=crypto.subtle, E=new Uint8Array([1,0,1]), O={name:'RSA-OAEP',modulusLength:2048,publicExponent:E,hash:'SHA-256'}, m=new Uint8Array([1,2,3]);"
              "function V(n,x){ return S.generateKey({name:n,modulusLength:2048,publicExponent:E,hash:{name:'SHA-256'}},true,['sign','verify']).then(function(p){"
              " return S.sign(x,p.privateKey,m).then(function(sig){ return Promise.all([sig.byteLength,S.verify(x,p.publicKey,sig,m),S.verify(x,p.publicKey,sig,E),"
              "  S.exportKey('jwk',p.privateKey).then(function(j){ v.push(j.alg+' '+Object.keys(j).join()); return S.importKey('jwk',j,{name:n,hash:'SHA-256'},false,['sign']); })"
              "   .then(function(k){ return S.sign(x,k,m); }).then(function(s2){ return S.verify(x,p.publicKey,s2,m); })]); }); }).then(function(r){ v.push(r.join()); }); }"
              "S.generateKey(O,true,['decrypt','encrypt']).then(function(p){ var a=p.publicKey.algorithm; v.push([a.name,a.modulusLength,a.publicExponent instanceof Uint8Array,a.publicExponent.join(''),a.hash.name,p.publicKey.usages,p.privateKey.usages].join());"
              " return S.exportKey('spki',p.publicKey).then(function(d){ v.push(d.byteLength); return S.importKey('spki',d,{name:'RSA-OAEP',hash:'SHA-256'},true,['encrypt']); })"
              " .then(function(q){ return S.encrypt({name:'RSA-OAEP'},q,m); }).then(function(c){ v.push(c.byteLength); return S.decrypt({name:'RSA-OAEP'},p.privateKey,c); })"
              " .then(function(d){ v.push(new Uint8Array(d).join()); return S.exportKey('pkcs8',p.publicKey).catch(function(e){ v.push(e.name); }); })"
              " .then(function(){ return S.decrypt({name:'RSA-OAEP'},p.privateKey,new Uint8Array(256)).catch(function(e){ v.push(e.name); }); }); })"
              ".then(function(){ return V('RSASSA-PKCS1-v1_5',{name:'RSASSA-PKCS1-v1_5'}); }).then(function(){ return V('RSA-PSS',{name:'RSA-PSS',saltLength:32}); })"
              ".then(function(){ return S.generateKey({name:'RSA-PSS',modulusLength:512,publicExponent:E,hash:'SHA-256'},true,['sign']); }).catch(function(e){ v.push(e.name); }); 'q'", "q");
    (void)js_pump_jobs(f->ctx, 400);
    EXPECT(f, "v.join('|')", "RSA-OAEP,2048,true,101,SHA-256,encrypt,decrypt|294|256|1,2,3|InvalidAccessError|OperationError|"
              "RS256 alg,d,dp,dq,e,ext,key_ops,kty,n,p,q,qi|256,true,false,true|"
              "PS256 alg,d,dp,dq,e,ext,key_ops,kty,n,p,q,qi|256,true,false,true|OperationError");
}

/* --- canvas/audio readback poisoning (fp_perturb) --- */

static void test_canvas_readback(void **state) {
    (void)state;
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    assert_int_equal(je_install_canvas(ctx, 0xABCDEF0123456789ULL), JE_OK);

    /* poisoning is bounded to the LSB, leaves the input intact, and changes
       at least some bytes of a large readback. */
    const char *probe =
        "(function(){var a=new Uint8Array(4096);"
        "for(var i=0;i<a.length;i++)a[i]=128;"
        "var p=__fpCanvas.readback(a);"
        "var bounded=1,changed=0,untouched=1;"
        "for(var i=0;i<a.length;i++){var d=p[i]-128;"
        "if(d!==0&&d!==1)bounded=0; if(p[i]!==128)changed++; if(a[i]!==128)untouched=0;}"
        "return (bounded&&untouched&&changed>0)?'ok':'bad';})()";
    js_result r;
    assert_int_equal(js_eval(ctx, probe, strlen(probe), &r), JS_OK);
    assert_string_equal(r.value, "ok");
    js_result_free(&r);

    /* deterministic within a session: same input => same output. */
    const char *det =
        "(function(){var a=new Uint8Array(256);for(var i=0;i<256;i++)a[i]=i;"
        "var p=__fpCanvas.readback(a),q=__fpCanvas.readback(a),eq=1;"
        "for(var i=0;i<256;i++)if(p[i]!==q[i])eq=0;return eq?'true':'false';})()";
    assert_int_equal(js_eval(ctx, det, strlen(det), &r), JS_OK);
    assert_string_equal(r.value, "true");
    js_result_free(&r);

    /* audio shares the same poisoning seam. */
    const char *au = "typeof __fpAudio.readback";
    assert_int_equal(js_eval(ctx, au, strlen(au), &r), JS_OK);
    assert_string_equal(r.value, "function");
    js_result_free(&r);

    js_context_free(ctx);
}

/* checksum of a fixed perturbed readback, for cross-session comparison. */
static void readback_checksum(uint64_t key, char *out, size_t out_size) {
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    assert_int_equal(je_install_canvas(ctx, key), JE_OK);
    const char *probe =
        "(function(){var a=new Uint8Array(1024);for(var i=0;i<1024;i++)a[i]=0;"
        "var p=__fpCanvas.readback(a),s=0;"
        "for(var i=0;i<1024;i++)s=((s*31)+p[i])>>>0;return ''+s;})()";
    js_result r;
    assert_int_equal(js_eval(ctx, probe, strlen(probe), &r), JS_OK);
    assert_non_null(r.value);
    snprintf(out, out_size, "%s", r.value);
    js_result_free(&r);
    js_context_free(ctx);
}

static void test_canvas_unlinkable(void **state) {
    (void)state;
    char a[64], b[64];
    readback_checksum(1, a, sizeof a);
    readback_checksum(2, b, sizeof b);
    assert_string_not_equal(a, b); /* different session key => different poison */
}

static void test_canvas_unforgeable(void **state) {
    (void)state;
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    assert_int_equal(je_install_canvas(ctx, 7), JE_OK);
    js_result r;
    const char *p1 = "try{__fpCanvas.readback=1}catch(e){}; typeof __fpCanvas.readback";
    assert_int_equal(js_eval(ctx, p1, strlen(p1), &r), JS_OK);
    assert_string_equal(r.value, "function");
    js_result_free(&r);
    const char *p2 = "try{__fpCanvas.injected=1}catch(e){}; typeof __fpCanvas.injected";
    assert_int_equal(js_eval(ctx, p2, strlen(p2), &r), JS_OK);
    assert_string_equal(r.value, "undefined");
    js_result_free(&r);
    js_context_free(ctx);
}

/* --- coexists with js_dom in the same context --- */

static const char HTML[] =
    "<!DOCTYPE html><html><head><title>T</title></head>"
    "<body><div id=\"main\"><p>Hi</p></div></body></html>";

static void test_coexists_with_dom(void **state) {
    (void)state;
    hp_document *doc = NULL;
    dom_index *idx = NULL;
    js_context *ctx = NULL;

    assert_int_equal(hp_parse(HTML, sizeof HTML - 1, NULL, &doc), HP_OK);
    assert_int_equal(dom_build(doc, &idx), DOM_OK);
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    jd_opaque op;
    assert_int_equal(jd_install(ctx, idx, &op), JD_OK);
    assert_int_equal(je_install(ctx, 1920, 1080), JE_OK);

    js_result r;
    const char *q1 = "__dom.nodeCount() > 0";
    assert_int_equal(js_eval(ctx, q1, strlen(q1), &r), JS_OK);
    assert_string_equal(r.value, "true");
    js_result_free(&r);

    const char *q2 = "navigator.language";
    assert_int_equal(js_eval(ctx, q2, strlen(q2), &r), JS_OK);
    assert_string_equal(r.value, "en-US");
    js_result_free(&r);

    js_context_free(ctx);
    dom_free(idx);
    hp_document_free(doc);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_install_null_args),
        cmocka_unit_test(test_install_identity_override),
        cmocka_unit_test_setup_teardown(test_navigator_identity, setup, teardown),
        cmocka_unit_test_setup_teardown(test_legacy_nav_props, setup, teardown),
        cmocka_unit_test_setup_teardown(test_bool_nav_props, setup, teardown),
        cmocka_unit_test_setup_teardown(test_navigator_plugins, setup, teardown),
        cmocka_unit_test_setup_teardown(test_navigator_mime_types, setup, teardown),
        cmocka_unit_test_setup_teardown(test_crypto_present, setup, teardown),
        cmocka_unit_test_setup_teardown(test_crypto_random_uuid, setup, teardown),
        cmocka_unit_test_setup_teardown(test_crypto_random_values_respects_view, setup, teardown),
        cmocka_unit_test_setup_teardown(test_crypto_random_values, setup, teardown),
        cmocka_unit_test_setup_teardown(test_screen_orientation, setup, teardown),
        cmocka_unit_test_setup_teardown(test_screen_bucketed, setup, teardown),
        cmocka_unit_test_setup_teardown(test_clocks_coarse, setup, teardown),
        cmocka_unit_test_setup_teardown(test_performance_timing_identity_safe, setup, teardown),
        cmocka_unit_test_setup_teardown(test_unforgeable, setup, teardown),
        cmocka_unit_test(test_screen_edges),
        cmocka_unit_test(test_canvas_readback),
        cmocka_unit_test(test_trusted_fidelity_clock_is_millisecond_and_consistent),
        cmocka_unit_test(test_canvas_readback_exact_for_trusted),
        cmocka_unit_test_setup_teardown(test_subtle_digest_resolves_known_vectors, setup, teardown),
        cmocka_unit_test_setup_teardown(test_subtle_digest_rejects_bad_input, setup, teardown),
        cmocka_unit_test_setup_teardown(test_subtle_ecdh_pair_like_google, setup, teardown),
        cmocka_unit_test_setup_teardown(test_subtle_ecdh_agreement_and_aes, setup, teardown),
        cmocka_unit_test_setup_teardown(test_subtle_sign_verify_and_guards, setup, teardown),
        cmocka_unit_test_setup_teardown(test_subtle_rsa, setup, teardown),
        cmocka_unit_test(test_canvas_unlinkable),
        cmocka_unit_test(test_canvas_unforgeable),
        cmocka_unit_test(test_coexists_with_dom),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
