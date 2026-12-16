/*
 * js_webauthn -- WebAuthn as Firefox 153 on Linux answers with no authenticator (spec/js_webauthn.md).
 *
 * Google's sign-in asks whether passkeys are offered and parks a conditional request for autofill.
 * PublicKeyCredential did not exist and navigator.credentials.get() resolved null at once for any
 * request, which no browser does. Freedom has no authenticator: requests are checked, then wait as
 * Firefox waits for a key nobody plugs in. Nothing reaches a device, the system or the network.
 */
#include "js_webauthn.h"

#include "js_native_internal.h"
#include "quickjs.h"

static const char JWA_SHIM[] =
    "(function(){\n"
    "  var g=globalThis, P=g.Promise, def=Object.defineProperty, n=g.navigator; if(!n) return;\n"
    "  function dex(m,k){ return new g.DOMException(m,k); }\n"
    "  function ctor(name,parent){ var F={ [name]:function(){ throw new TypeError('Illegal constructor.'); } }[name];\n"
    "    if(parent) Object.setPrototypeOf(F.prototype,parent.prototype);\n"
    "    def(F.prototype,Symbol.toStringTag,{value:name,configurable:true});\n"
    "    def(g,name,{value:F,writable:true,configurable:true,enumerable:false}); return F; }\n"
    "  function bad(iface,what){ return function(){ throw new TypeError(\"'\"+what+\"' called on an object that does not implement interface \"+iface+'.'); }; }\n"
    /* No instance of these interfaces can exist (there is no authenticator): every member is a brand failure. */
    "  function members(F,iface,getters,methods){ var p=F.prototype;\n"
    "    methods.forEach(function(m){ def(p,m,{value:{[m]:function(){ bad(iface,m)(); }}[m],writable:true,enumerable:true,configurable:true}); });\n"
    "    getters.forEach(function(k){ var f=bad(iface,'get '+k); def(f,'name',{value:'get '+k}); def(p,k,{get:f,enumerable:true,configurable:true}); });\n"
    "    var c=Object.getOwnPropertyDescriptor(p,'constructor'); delete p.constructor; def(p,'constructor',c); }\n"
    "  var Cred=ctor('Credential'); members(Cred,'Credential',['id','type'],[]);\n"
    "  var PKC=ctor('PublicKeyCredential',Cred); members(PKC,'PublicKeyCredential',['rawId','response','authenticatorAttachment'],['getClientExtensionResults','toJSON']);\n"
    "  var AR=ctor('AuthenticatorResponse'); members(AR,'AuthenticatorResponse',['clientDataJSON'],[]);\n"
    "  var AAt=ctor('AuthenticatorAttestationResponse',AR); members(AAt,'AuthenticatorAttestationResponse',['attestationObject'],['getTransports','getAuthenticatorData','getPublicKey','getPublicKeyAlgorithm']);\n"
    "  var AAs=ctor('AuthenticatorAssertionResponse',AR); members(AAs,'AuthenticatorAssertionResponse',['authenticatorData','signature','userHandle'],[]);\n"
    /* Firefox 153 on Linux, no security key plugged and no platform authenticator. */
    "  var CAPS=[['conditionalCreate',false],['conditionalGet',true],['extension:appid',true],['extension:credProps',true],\n"
    "    ['extension:credentialProtectionPolicy',true],['extension:enforceCredentialProtectionPolicy',true],['extension:hmacCreateSecret',true],\n"
    "    ['extension:largeBlob',false],['extension:minPinLength',true],['extension:prf',true],['hybridTransport',false],\n"
    "    ['passkeyPlatformAuthenticator',false],['relatedOrigins',true],['signalAllAcceptedCredentials',false],\n"
    "    ['signalCurrentUserDetails',false],['signalUnknownCredential',false],['userVerifyingPlatformAuthenticator',false]];\n"
    "  function b64u(s,where){ s=String(s); if(!/^[A-Za-z0-9_-]*={0,2}$/.test(s)) throw dex(where+': base64url decoding failed','EncodingError');\n"
    "    var t=s.replace(/=+$/,'').replace(/-/g,'+').replace(/_/g,'/'); while(t.length%4) t+='=';\n"
    "    var bin; try{ bin=g.atob(t); }catch(e){ throw dex(where+': base64url decoding failed','EncodingError'); }\n"
    "    var u=new Uint8Array(bin.length); for(var i=0;i<bin.length;i++) u[i]=bin.charCodeAt(i); return u.buffer; }\n"
    "  function need(o,k,where,dict){ if(o===null||typeof o!=='object'||o[k]===undefined) throw new TypeError(where+\": Missing required '\"+k+\"' member of \"+dict+'.'); return o[k]; }\n"
    "  function descs(a,where){ return (a||[]).map(function(c){ var r={id:b64u(need(c,'id',where,'PublicKeyCredentialDescriptorJSON'),where)};\n"
    "    if(c.transports!==undefined) r.transports=Array.prototype.slice.call(c.transports).map(String);\n"
    "    r.type=String(need(c,'type',where,'PublicKeyCredentialDescriptorJSON')); return r; }); }\n"
    "  function statics(name,f,len){ def(f,'name',{value:name}); def(f,'length',{value:len}); def(PKC,name,{value:f,writable:true,enumerable:true,configurable:true}); }\n"
    "  statics('isConditionalMediationAvailable',function(){ return P.resolve(true); },0);\n"
    "  statics('isUserVerifyingPlatformAuthenticatorAvailable',function(){ return P.resolve(false); },0);\n"
    "  statics('getClientCapabilities',function(){ var o={}; CAPS.forEach(function(c){ o[c[0]]=c[1]; }); return P.resolve(o); },0);\n"
    "  statics('parseCreationOptionsFromJSON',function(j){ var W='PublicKeyCredential.parseCreationOptionsFromJSON', D='PublicKeyCredentialCreationOptionsJSON';\n"
    "    var ch=need(j,'challenge',W,D), pk=need(j,'pubKeyCredParams',W,D), rp=need(j,'rp',W,D), us=need(j,'user',W,D), o={};\n"
    "    o.attestation=j.attestation===undefined?'none':String(j.attestation);\n"
    "    o.attestationFormats=Array.prototype.slice.call(j.attestationFormats||[]).map(String);\n"
    "    if(j.authenticatorSelection!==undefined){ var s=j.authenticatorSelection||{}, a={};\n"
    "      if(s.authenticatorAttachment!==undefined) a.authenticatorAttachment=String(s.authenticatorAttachment);\n"
    "      a.requireResidentKey=!!s.requireResidentKey; if(s.residentKey!==undefined) a.residentKey=String(s.residentKey);\n"
    "      a.userVerification=s.userVerification===undefined?'preferred':String(s.userVerification); o.authenticatorSelection=a; }\n"
    "    o.challenge=b64u(ch,W); o.excludeCredentials=descs(j.excludeCredentials,W); o.extensions=Object.assign({},j.extensions||{});\n"
    "    o.hints=Array.prototype.slice.call(j.hints||[]).map(String);\n"
    "    o.pubKeyCredParams=Array.prototype.slice.call(pk).map(function(p){ return {alg:Number(need(p,'alg',W,'PublicKeyCredentialParameters')),type:String(need(p,'type',W,'PublicKeyCredentialParameters'))}; });\n"
    "    var r={}; if(rp.id!==undefined) r.id=String(rp.id); r.name=String(need(rp,'name',W,'PublicKeyCredentialRpEntity')); o.rp=r;\n"
    "    if(j.timeout!==undefined) o.timeout=Number(j.timeout)>>>0;\n"
    "    o.user={displayName:String(need(us,'displayName',W,'PublicKeyCredentialUserEntityJSON')),id:b64u(need(us,'id',W,'PublicKeyCredentialUserEntityJSON'),W),\n"
    "      name:String(need(us,'name',W,'PublicKeyCredentialUserEntityJSON'))};\n"
    "    return o; },1);\n"
    "  statics('parseRequestOptionsFromJSON',function(j){ var W='PublicKeyCredential.parseRequestOptionsFromJSON', D='PublicKeyCredentialRequestOptionsJSON';\n"
    "    var ch=need(j,'challenge',W,D), o={};\n"
    "    o.allowCredentials=descs(j.allowCredentials,W); o.challenge=b64u(ch,W); o.extensions=Object.assign({},j.extensions||{});\n"
    "    o.hints=Array.prototype.slice.call(j.hints||[]).map(String); if(j.rpId!==undefined) o.rpId=String(j.rpId);\n"
    "    if(j.timeout!==undefined) o.timeout=Number(j.timeout)>>>0;\n"
    "    o.userVerification=j.userVerification===undefined?'preferred':String(j.userVerification); return o; },1);\n"
    /* navigator.credentials: a request is checked as Firefox checks it, then waits as Firefox waits for a key
     * nobody plugs in. Nothing here reaches a device, the system or the network. */
    "  function buf(v){ return v instanceof ArrayBuffer||ArrayBuffer.isView(v); }\n"
    "  function hostOk(rp){ var h=String(g.location&&g.location.hostname||'').toLowerCase(); if(!h) return false; if(rp===undefined) return true;\n"
    "    rp=String(rp).toLowerCase(); return rp===h||(rp.indexOf('.')>0&&h.slice(-rp.length-1)==='.'+rp); }\n"
    "  function secure(){ var p=g.location&&g.location.protocol; return !!g.isSecureContext&&p!=='file:'; }\n"
    "  function request(kind,o){ var W='CredentialsContainer.'+kind, D=kind==='get'?'PublicKeyCredentialRequestOptions':'PublicKeyCredentialCreationOptions';\n"
    "    return new P(function(res,rej){\n"
    "      if(o===null||typeof o!=='object'||o.publicKey===undefined){ rej(dex('CredentialsContainer request is not supported.','NotSupportedError')); return; }\n"
    "      var pk=o.publicKey, sig=o.signal;\n"
    "      try{ if(!buf(need(pk,'challenge',W,D))) throw new TypeError(W+\": 'challenge' member of \"+D+' is not an ArrayBuffer or ArrayBufferView.');\n"
    "        if(kind==='create'){ need(pk,'pubKeyCredParams',W,D); need(pk,'rp',W,D); need(pk,'user',W,D); } }catch(e){ rej(e); return; }\n"
    "      if(sig&&sig.aborted){ rej(sig.reason); return; }\n"
    "      var rp=kind==='get'?pk.rpId:(pk.rp&&pk.rp.id);\n"
    "      if(!secure()||!hostOk(rp)){ rej(dex('The operation is insecure.','SecurityError')); return; }\n"
    "      var t=null, done=false;\n"
    "      function end(e){ if(done) return; done=true; if(t!==null) g.clearTimeout(t); rej(e); }\n"
    "      if(sig&&typeof sig.addEventListener==='function') sig.addEventListener('abort',function(){ end(sig.reason); },{once:true});\n"
    "      if(kind==='get'&&o.mediation==='conditional') return;\n"
    "      var ms=pk.timeout===undefined?120000:Math.min(Math.max(Number(pk.timeout)>>>0,15000),600000);\n"
    "      t=g.setTimeout(function(){ end(dex('The request is not allowed by the user agent or the platform in the current context, possibly because the user denied permission.','NotAllowedError')); },ms); }); }\n"
    "  var CC=g.CredentialsContainer, cp=CC&&CC.prototype; if(!cp) return;\n"
    "  var M={ get:function get(o){ return request('get',o); }, create:function create(o){ return request('create',o); },\n"
    "    store:function store(c){ return P.reject(dex('Operation is not supported','NotSupportedError')); },\n"
    "    preventSilentAccess:function preventSilentAccess(){ return P.resolve(); } };\n"
    "  Object.keys(M).forEach(function(k){ def(M[k],'length',{value:k==='store'?1:0}); def(cp,k,{value:M[k],writable:true,enumerable:true,configurable:true}); });\n"
    "  var c=Object.getOwnPropertyDescriptor(cp,'constructor'); if(c){ delete cp.constructor; def(cp,'constructor',c); }\n"
    "})()\n";

int jwa_install(js_context *jc) {
    JSContext *ctx = jc != NULL ? (JSContext *)js_context_raw(jc) : NULL;
    if (ctx == NULL) return -1;
    JSValue r = jn_host_eval(ctx, JWA_SHIM, sizeof JWA_SHIM - 1, "<webauthn-shim>");
    int ok = !JS_IsException(r);
    if (!ok) JS_FreeValue(ctx, JS_GetException(ctx));
    JS_FreeValue(ctx, r);
    return ok ? 0 : -1;
}
