/*
 * js_blob -- Blob, File, FileList, FileReader, FormData and the files of <input type=file>
 * (spec/js_blob.md). State lives in WeakMaps: nothing of it is a property a page can see or forge.
 */
#include "js_blob.h"
#include "js_native_internal.h"
#include "quickjs.h"

#define STR_(x) #x
#define STR(x)  STR_(x)

/* File API 3-6. A blob's state is one of: b (its bytes), or tok/off/size (a file the parent keeps;
 * g.__fileBytes, set by js_fetch where the page has a network, reads a piece of it). */
static const char JBL_SHIM[] =
    "(function(g){\n"
    "  var S=new WeakMap(), TE=new g.TextEncoder(), TD=new g.TextDecoder(), AB=ArrayBuffer, U8=Uint8Array, PIECE=" STR(JBL_PIECE_JS) ";\n"
    "  function st(o,k){ var s=(o!==null&&typeof o==='object')?S.get(o):undefined; if(!s) throw new TypeError(\"'\"+k+\"' called on an object that does not implement interface Blob.\"); return s; }\n"
    "  function gone(){ return new g.DOMException('The requested file could not be read, typically due to permission problems that have occurred after a reference to a file was acquired.','NotReadableError'); }\n"
    "  function bytes(s){ if(s.b) return s.b; var out=new U8(s.size), at=0; if(!s.size) return out;\n"
    "    if(typeof g.__fileBytes!=='function') throw gone();\n"
    "    while(at<s.size){ var n=Math.min(PIECE,s.size-at), r=g.__fileBytes(s.tok,s.off+at,n); if(!r||r.byteLength!==n) throw gone(); out.set(new U8(r),at); at+=n; }\n"
    "    return out; }\n"
    "  function type(t){ t=t===undefined?'':String(t); return /^[\\x20-\\x7e]*$/.test(t)?t.toLowerCase():''; }\n"
    "  function part(p){ var s=(p!==null&&typeof p==='object')?S.get(p):undefined; if(s) return bytes(s);\n"
    "    if(p instanceof AB) return new U8(p); if(AB.isView(p)) return new U8(p.buffer,p.byteOffset,p.byteLength); return TE.encode(String(p)); }\n"
    "  function init(o,parts,opt,n){ if(parts!==undefined&&(parts===null||typeof parts!=='object'||typeof parts[Symbol.iterator]!=='function'))\n"
    "      throw new TypeError(n+\" constructor: Argument 1 can't be converted to a sequence.\");\n"
    "    var c=[], len=0, at=0, t=opt?opt.type:undefined; if(parts!==undefined) for(var p of parts){ var x=part(p); c.push(x); len+=x.length; }\n"
    "    var b=new U8(len); c.forEach(function(y){ b.set(y,at); at+=y.length; }); S.set(o,{b:b,size:len,type:type(t)}); }\n"
    "  function made(C,s){ var o=Object.create(C.prototype); S.set(o,s); return o; }\n"
    "  class Blob{ constructor(){ init(this,arguments[0],arguments[1],new.target===File?'File':'Blob'); }\n"
    "    get size(){ return st(this,'get size').size; } get type(){ return st(this,'get type').type; }\n"
    "    slice(){ var s=st(this,'slice'), n=s.size, a=arguments[0], e=arguments[1], t=arguments[2];\n"
    "      function rel(v,d){ if(v===undefined) return d; v=Math.trunc(Number(v))||0; return v<0?Math.max(n+v,0):Math.min(v,n); }\n"
    "      a=rel(a,0); e=Math.max(rel(e,n),a);\n"
    "      return made(Blob,s.b?{b:s.b.subarray(a,e),size:e-a,type:type(t)}:{tok:s.tok,off:s.off+a,size:e-a,type:type(t)}); }\n"
    "    text(){ var s=st(this,'text'); return new Promise(function(ok){ ok(TD.decode(bytes(s))); }); }\n"
    "    arrayBuffer(){ var s=st(this,'arrayBuffer'); return new Promise(function(ok){ ok(copy(s).buffer); }); }\n"
    "    bytes(){ var s=st(this,'bytes'); return new Promise(function(ok){ ok(copy(s)); }); }\n"
    "    stream(){ var s=st(this,'stream'), at=0; return new g.ReadableStream({ type:'bytes', pull:function(c){ if(at>=s.size){ c.close(); return; }\n"
    "      var n=Math.min(65536,s.size-at); c.enqueue(copy(s.b?{b:s.b.subarray(at,at+n)}:{tok:s.tok,off:s.off+at,size:n})); at+=n; } }); } }\n"
    "  function copy(s){ return s.b?new U8(s.b):bytes(s); }\n"
    "  class File extends Blob{ constructor(fileBits,fileName){ if(arguments.length<2) throw new TypeError('File constructor: At least 2 arguments required, but only '+arguments.length+' passed');\n"
    "      super(fileBits,arguments[2]); var s=S.get(this), m=arguments[2]&&arguments[2].lastModified; s.name=String(fileName); s.at=m===undefined?Date.now():Math.trunc(Number(m))||0; }\n"
    "    get name(){ return file(this,'get name').name; } get lastModified(){ return file(this,'get lastModified').at; }\n"
    "    get webkitRelativePath(){ file(this,'get webkitRelativePath'); return ''; } }\n"
    "  function file(o,k){ var s=S.get(o); if(!s||s.name===undefined) throw new TypeError(\"'\"+k+\"' called on an object that does not implement interface File.\"); return s; }\n"
    "  Object.defineProperty(Blob,'length',{value:0,configurable:true});\n"

    "  class FileList{ constructor(){ throw new TypeError('Illegal constructor.'); }\n"
    "    get length(){ var l=FL.get(this); if(!l) throw new TypeError(\"'get length' called on an object that does not implement interface FileList.\"); return l.length; }\n"
    "    item(index){ if(!arguments.length) throw new TypeError('FileList.item: At least 1 argument required, but only 0 passed'); return FL.get(this)[index>>>0]||null; } }\n"
    "  var FL=new WeakMap(); Object.defineProperty(FileList.prototype,Symbol.iterator,{value:Array.prototype[Symbol.iterator],writable:true,configurable:true});\n"
    "  function list(a){ var o=Object.create(FileList.prototype); FL.set(o,a); a.forEach(function(f,i){ Object.defineProperty(o,i,{value:f,enumerable:true,configurable:true}); }); return o; }\n"

    /* FileReader: one read at a time, its events in tasks (File API 6.2). */
    "  var R=new WeakMap(), KINDS=['loadstart','progress','load','abort','error','loadend'];\n"
    "  function rd(o){ var r=R.get(o); if(!r) throw new TypeError('FileReader member called on an object that does not implement interface FileReader.'); return r; }\n"
    "  function tell(o,t,n,total){ o.dispatchEvent(g.__evSet(new g.ProgressEvent(t,{lengthComputable:total>0,loaded:n,total:total}),{trusted:true})); }\n"
    "  function start(o,name,b,make){ var r=rd(o), s=(b!==null&&typeof b==='object')?S.get(b):undefined, my;\n"
    "    if(!s) throw new TypeError('FileReader.'+name+': Argument 1 does not implement interface Blob.');\n"
    "    if(r.state===1) throw new g.DOMException('The object is in an invalid state.','InvalidStateError');\n"
    "    r.state=1; r.result=null; r.error=null; my=++r.run;\n"
    "    g.__later(function(){ if(r.run!==my) return; tell(o,'loadstart',0,s.size); if(r.run!==my) return; var v=null, bad=null;\n"
    "      try{ v=make(bytes(s),s); }catch(e){ bad=(e&&e.name==='NotReadableError')?e:gone(); }\n"
    "      if(bad){ r.state=2; r.error=bad; tell(o,'error',0,0); if(r.run===my) tell(o,'loadend',0,0); return; }\n"
    "      if(s.size) tell(o,'progress',s.size,s.size); if(r.run!==my) return;\n"
    "      r.state=2; r.result=v; tell(o,'load',s.size,s.size); if(r.run===my) tell(o,'loadend',s.size,s.size); },0); }\n"
    "  function binary(b){ var o='', i; for(i=0;i<b.length;i+=8192) o+=String.fromCharCode.apply(null,b.subarray(i,i+8192)); return o; }\n"
    "  var b64=U8.prototype.toBase64;\n"
    "  class FileReader extends g.EventTarget{ constructor(){ super(); R.set(this,{state:0,result:null,error:null,run:0,on:{}}); }\n"
    "    get readyState(){ return rd(this).state; } get result(){ return rd(this).result; } get error(){ return rd(this).error; }\n"
    "    readAsArrayBuffer(blob){ start(this,'readAsArrayBuffer',blob,function(b){ return new U8(b).buffer; }); }\n"
    "    readAsBinaryString(filedata){ start(this,'readAsBinaryString',filedata,binary); }\n"
    "    readAsText(blob){ var l=arguments[1]; start(this,'readAsText',blob,function(b){ if(l!==undefined) try{ return new g.TextDecoder(String(l)).decode(b); }catch(e){} return TD.decode(b); }); }\n"
    "    readAsDataURL(blob){ start(this,'readAsDataURL',blob,function(b,s){ return 'data:'+(s.type||'application/octet-stream')+';base64,'+b64.call(b); }); }\n"
    "    abort(){ var r=rd(this); if(r.state!==1){ r.result=null; return; } r.run++; r.state=2; r.result=null;\n"
    "      r.error=new g.DOMException('The operation was aborted. ','AbortError'); tell(this,'abort',0,0); if(r.state===2) tell(this,'loadend',0,0); } }\n"
    "  KINDS.forEach(function(t){ var o={ get ['on'+t](){ return rd(this).on[t]||null; }, set ['on'+t](f){ var r=rd(this), had=t in r.on; r.on[t]=typeof f==='function'?f:null;\n"
    "      if(!had) this.addEventListener(t,function(e){ if(r.on[t]) r.on[t].call(this,e); }); } };\n"
    "    var a=Object.getOwnPropertyDescriptor(o,'on'+t); a.enumerable=true; Object.defineProperty(FileReader.prototype,'on'+t,a); });\n"
    "  ['EMPTY','LOADING','DONE'].forEach(function(k,i){ [FileReader,FileReader.prototype].forEach(function(t){ Object.defineProperty(t,k,{value:i,enumerable:true}); }); });\n"

    /* FormData (XHR 4.1). _e is what the request serialisers read. */
    "  function entry(k,v,n,has){ if(v!==null&&typeof v==='object'&&S.has(v)){ var s=S.get(v); if(s.name===undefined||has){ var c={}; for(var x in s) c[x]=s[x];\n"
    "        c.name=has?String(n):'blob'; if(c.at===undefined) c.at=Date.now(); v=made(File,c); } return [k,v,S.get(v).name]; } return [k,String(v),'']; }\n"
    "  function need(n,k,a){ if(a.length<n) throw new TypeError('FormData.'+k+': At least '+n+' argument'+(n>1?'s':'')+' required, but only '+a.length+' passed'); }\n"
    "  class FormData{ constructor(){ var f=arguments[0]; Object.defineProperty(this,'_e',{value:[],writable:true,configurable:true}); if(f===undefined||f===null) return;\n"
    "      if(!f.elements) throw new TypeError('FormData constructor: Argument 1 does not implement interface HTMLFormElement.'); fill(this,f,arguments[1]); }\n"
    "    append(name,value){ need(2,'append',arguments); this._e.push(entry(String(name),value,arguments[2],arguments.length>2&&arguments[2]!==undefined)); }\n"
    "    delete(name){ need(1,'delete',arguments); name=String(name); this._e=this._e.filter(function(p){ return p[0]!==name; }); }\n"
    "    get(name){ need(1,'get',arguments); name=String(name); var e=this._e.find(function(p){ return p[0]===name; }); return e?e[1]:null; }\n"
    "    getAll(name){ need(1,'getAll',arguments); name=String(name); return this._e.filter(function(p){ return p[0]===name; }).map(function(p){ return p[1]; }); }\n"
    "    has(name){ need(1,'has',arguments); name=String(name); return this._e.some(function(p){ return p[0]===name; }); }\n"
    "    set(name,value){ need(2,'set',arguments); name=String(name); var e=entry(name,value,arguments[2],arguments.length>2&&arguments[2]!==undefined), i=this._e.findIndex(function(p){ return p[0]===name; });\n"
    "      if(i<0){ this._e.push(e); return; } this._e[i]=e; this._e=this._e.filter(function(p,j){ return j<=i||p[0]!==name; }); }\n"
    "    entries(){ return this._e.map(function(p){ return [p[0],p[1]]; })[Symbol.iterator](); }\n"
    "    keys(){ return this._e.map(function(p){ return p[0]; })[Symbol.iterator](); }\n"
    "    values(){ return this._e.map(function(p){ return p[1]; })[Symbol.iterator](); }\n"
    "    forEach(callback){ need(1,'forEach',arguments); for(var i=0;i<this._e.length;i++) callback.call(arguments[1],this._e[i][1],this._e[i][0],this); } }\n"
    "  Object.defineProperty(FormData.prototype,Symbol.iterator,{value:FormData.prototype.entries,writable:true,configurable:true});\n"
    /* The form's entry list (HTML 4.10.21.4). */
    "  function fill(d,f,sub){ var l=f.elements, i, j; function add(n,v){ d._e.push(entry(n,v)); }\n"
    "    for(i=0;i<l.length;i++){ var e=l[i];\n"
    /* A form-associated custom element submits what ElementInternals.setFormValue() set (HTML 4.10.21.4). */
    "      if(Object.prototype.hasOwnProperty.call(e,'__formValue')){ var v=e.__formValue, n=e.getAttribute('name'); if(e.hasAttribute('disabled')||v==null) continue;\n"
    "        if(v instanceof FormData) v._e.forEach(function(p){ d._e.push(p.slice()); }); else if(n) add(n,v); continue; }\n"
    "      if(!e.name||e.disabled) continue; var t=e.type;\n"
    "      if(t==='checkbox'||t==='radio'){ if(e.checked) add(e.name,e.hasAttribute&&!e.hasAttribute('value')?'on':e.value); }\n"
    "      else if(t==='select-multiple'){ for(j=0;j<e.options.length;j++) if(e.options[j].selected) add(e.name,e.options[j].value); }\n"
    "      else if(t==='file'){ var fs=e.files||[]; for(j=0;j<fs.length;j++) add(e.name,fs[j]); if(!fs.length) add(e.name,made(File,{b:new U8(0),size:0,type:'application/octet-stream',name:'',at:0})); }\n"
    "      else if(e===sub||(t!=='submit'&&t!=='button'&&t!=='reset'&&t!=='image')) add(e.name,e.value); } }\n"

    "  function host(k,v){ Object.defineProperty(g,k,{value:v,writable:true,configurable:true,enumerable:false}); }\n"
    "  [Blob,File,FileList,FileReader,FormData].forEach(function(C){ var P=C.prototype; Object.getOwnPropertyNames(P).forEach(function(k){\n"
    "      if(k!=='constructor'&&Object.getOwnPropertyDescriptor(P,k).configurable) Object.defineProperty(P,k,{enumerable:true}); });\n"
    "    Object.defineProperty(P,Symbol.toStringTag,{value:C.name,configurable:true}); host(C.name,C); });\n"
    /* What the host's own serialisers read; a hidden name, like every __ one. */
    "  Object.defineProperty(Blob.prototype,'__b',{get:function(){ return bytes(st(this,'bytes')); },configurable:true}); if(g.__hostHide) g.__hostHide(Blob.prototype,'__');\n"
    "  host('__blobClone',function(b){ var s=S.get(b), c={}; for(var k in s) c[k]=s[k]; return made(s.name===undefined?Blob:File,c); });\n"
    "  host('__fileList',list);\n"
    /* The parent's "token\\tsize\\tmilliseconds\\ttype\\tname" lines as File objects. */
    "  host('__pickedFiles',function(t){ return String(t).split('\\n').filter(Boolean).map(function(l){ var f=l.split('\\t');\n"
    "    return made(File,{tok:f[0],off:0,size:Number(f[1])||0,at:Number(f[2])||0,type:f[3],name:f.slice(4).join('\\t')}); }); });\n"
    "})(globalThis);";

static const char JBL_INPUT_SHIM[] =
    "(function(g){ var C=g.HTMLInputElement, P=C&&C.prototype, F=new WeakMap(); if(!P) return;\n"
    "  function isFile(e){ return String(e.getAttribute('type')||'').toLowerCase()==='file'; }\n"
    "  function of(e){ var l=F.get(e); if(!l) F.set(e,l=g.__fileList([])); return l; }\n"
    /* The page set them: the window shows the names it is told. */
    "  function put(e,l){ F.set(e,l); if(e._h===undefined||!Array.isArray(g.__wsOps)||g.__wsOps.length>=256) return;\n"
    "    g.__wsOps.push([18,e._h,'='+(l.length===0?'':l.length===1?l[0].name.slice(0,255):l.length+' files selected.')]); }\n"
    "  var fd=Object.getOwnPropertyDescriptor({ get files(){ return isFile(this)?of(this):null; }, set files(v){ if(isFile(this)&&v instanceof g.FileList) put(this,v); } },'files');\n"
    "  fd.enumerable=true; Object.defineProperty(P,'files',fd);\n"
    "  var vd=Object.getOwnPropertyDescriptor(P,'value');\n"
    "  if(vd&&vd.set){ var o={ get value(){ if(!isFile(this)) return vd.get.call(this); var l=of(this); return l.length?'C:\\\\fakepath\\\\'+l[0].name:''; },\n"
    "      set value(v){ if(!isFile(this)){ vd.set.call(this,v); return; } if(String(v===null?'':v)!=='') throw new g.DOMException('The operation is insecure.','InvalidStateError');\n"
    "        put(this,g.__fileList([])); } };\n"
    "    var d=Object.getOwnPropertyDescriptor(o,'value'); d.enumerable=vd.enumerable; Object.defineProperty(P,'value',d); }\n"
    /* Asks the window for its file panel; the window checks the user's gesture. */
    "  g.__pickFiles=function(e){ if(!isFile(e)||e.hasAttribute('disabled')||e._h===undefined||!Array.isArray(g.__wsOps)||g.__wsOps.length>=256) return false;\n"
    "    g.__wsOps.push([18,e._h,'?'+(e.hasAttribute('multiple')?'1':'0')+'\\n'+String(e.getAttribute('accept')||'').slice(0,1024)]); return true; };\n"
    "  Object.defineProperty(P,'showPicker',{writable:true,enumerable:true,configurable:true,value:({ showPicker(){ if(this.hasAttribute('disabled')) throw new g.DOMException('The input element is immutable.','InvalidStateError'); g.__pickFiles(this); } }).showPicker});\n"
    /* What the user accepted; an empty text: the panel was cancelled. */
    "  g.__filesPicked=function(h,kind,code,t){ var e=g.__wrap(h); if(!e||!isFile(e)) return 0; if(t===''){ g.__dispatchEvent(h,'cancel',{}); return 1; }\n"
    "    F.set(e,g.__fileList(g.__pickedFiles(t))); g.__dispatchEvent(h,'input',{}); g.__dispatchEvent(h,'change',{}); return 1; };\n"
    "})(__G);";

static int run(js_context *jc, const char *src, size_t len, const char *name) {
    JSContext *ctx = jc != NULL ? (JSContext *)js_context_raw(jc) : NULL;
    if (ctx == NULL) return -1;
    JSValue r = jn_host_eval(ctx, src, len, name);
    int ok = !JS_IsException(r);
    if (!ok) JS_FreeValue(ctx, JS_GetException(ctx));
    JS_FreeValue(ctx, r);
    return ok ? 0 : -1;
}

int jbl_install(js_context *ctx) { return run(ctx, JBL_SHIM, sizeof JBL_SHIM - 1, "<blob-shim>"); }

int jbl_install_input(js_context *ctx) { return run(ctx, JBL_INPUT_SHIM, sizeof JBL_INPUT_SHIM - 1, "<file-input-shim>"); }
