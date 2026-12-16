(function(){var o=[];var names=Object.getOwnPropertyNames(window).sort();
function walk(label,obj){var ks;try{ks=Object.getOwnPropertyNames(obj).sort();}catch(e){return;}
 for(var k of ks){var d;try{d=Object.getOwnPropertyDescriptor(obj,k);}catch(e){continue;}
  if(!d)continue; if(typeof d.value==='function'&&k!=='constructor')o.push(label+'.'+k+' '+d.value.length);
  else if(d.get)o.push(label+'.'+k+' get');}}
for(var n of names){if(!/^[A-Z]/.test(n))continue;var c;try{c=window[n];}catch(e){continue;}
 if(typeof c!=='function'||!c.prototype)continue;o.push(n+' ctor '+c.length);walk(n+'#',c.prototype);}
walk('window',window);walk('document',Document.prototype);
return o.join('\n');})()
