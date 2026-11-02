'use strict';
const $ = selector => document.querySelector(selector);
let currentText = '', currentName = '', manifest, requestId = 0;
const formats = ['Offsets.hpp', 'Offsets.cs', 'Offsets.json', 'OffsetsHex.json', 'Offsets.txt'];
const catalogs = ['Types.json', 'Imports.json', 'Functions.json', 'FieldAccesses.json'];
const icons = {hpp:'C++',cs:'C#',json:'{}',txt:'≡'};
const escape = text => text.replace(/[&<>"']/g, c => ({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
function highlight(text, query) {
  const tokens = /\/\*[\s\S]*?\*\/|\/\/[^\n]*|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|^\s*#\w+[^\n]*|\b0x[0-9a-f]+\b|\b\d+(?:\.\d+)?(?:e[+-]?\d+)?\b|\b[A-Za-z_]\w*\b|::|->|[{}()[\];,.<>+*/%=&|!?:~-]/gim;
  const keywords = new Set('namespace inline constexpr public private protected static class struct const return if else for while switch case break continue try catch throw using new delete sizeof static_cast reinterpret_cast const_cast noexcept virtual override template typename auto void true false null nullptr'.split(' '));
  const types = new Set('bool int double float char long short unsigned signed size_t uintptr_t uint32_t uint64_t ulong string Address HWND DWORD Position'.split(' '));
  const fragments=[];let end=0;
  const mark = s => {
    if(!query) return escape(s);
    let out='',from=0,pos;const lower=s.toLowerCase(),needle=query.toLowerCase();
    while((pos=lower.indexOf(needle,from))!==-1){out+=escape(s.slice(from,pos))+'<mark>'+escape(s.slice(pos,pos+query.length))+'</mark>';from=pos+query.length;}
    return out+escape(s.slice(from));
  };
  for(const m of text.matchAll(tokens)) {
    fragments.push(mark(text.slice(end,m.index)));
    const t=m[0], tail=text.slice(m.index+t.length);
    const cls=t.startsWith('/*')||t.startsWith('//')?'comment':/^['"]/.test(t)?(/^\s*:/.test(tail)?'property':'string'):/^\s*#/.test(t)?'directive':/^(0x|\d)/i.test(t)?'number':keywords.has(t)?'keyword':types.has(t)?'type':/^\s*\(/.test(tail)?'function':/^[A-Z][A-Z_0-9]+$/.test(t)?'constant':/^[A-Z]/.test(t)?'type':/^\s*::/.test(tail)?'namespace':/^[A-Za-z_]/.test(t)?'variable':'operator';
    fragments.push(...t.split('\n').flatMap((line,i)=>[i?'\n':'',`<span class="token-${cls}">${mark(line)}</span>`]));end=m.index+t.length;
  }
  fragments.push(mark(text.slice(end)));return fragments.join('');
}
function render() {
  const query=$('#search').value.trim();const lines=currentText.split('\n');
  const indices=[];for(let i=0;i<lines.length;i++)if(!query||lines[i].toLowerCase().includes(query.toLowerCase()))indices.push(i);
  const limit=600;const visible=indices.slice(0,limit);
  const rendered=highlight(visible.map(i=>lines[i]).join('\n'),query).split('\n');
  $('#code').innerHTML=visible.length?visible.map((i,j)=>`<span class="line"><span class="ln" aria-hidden="true">${i+1}</span>${rendered[j]||' '}</span>`).join(''):'<span class="error">No matching lines.</span>';
  $('#matches').textContent=query?`${indices.length.toLocaleString()} lines`:'';
  $('#preview-note').textContent=indices.length>limit?`First ${limit} lines · download for full file`:'Read-only';
  $('#file-info').textContent=`${lines.length.toLocaleString()} lines · UTF-8`;
}
async function select(name) {
  $('#download').hidden=false;$('#copy').hidden=false;
  const id=++requestId;$('#notice').textContent='';currentName=name;
  document.querySelectorAll('.file-button').forEach(b=>b.setAttribute('aria-pressed',String(b.dataset.file===name)));
  $('#filename').textContent=name;$('#download').href=`downloads/${name}`;$('#download').download=name;$('#search').value='';$('#copy').disabled=true;
  $('#code').textContent='Loading file…';$('#matches').textContent='';
  try {
    const response=await fetch(`downloads/${name}`);if(!response.ok)throw Error(`HTTP ${response.status}`);
    const text=await response.text();if(id!==requestId)return;
    currentText=text;$('#copy').disabled=false;render();$('.code-scroll').scrollTop=0;
  }catch(error){if(id!==requestId)return;currentText='';$('#code').textContent='Could not load this file. Please reload.';$('#notice').textContent=`File unavailable: ${name}`;}
}
function buttons(names,target) {
  for(const name of names){const b=document.createElement('button');b.className='file-button';b.dataset.file=name;b.setAttribute('aria-pressed','false');b.title=manifest.files.find(f=>f.name===name)?.description||name;b.innerHTML=`<span class="icon" aria-hidden="true">${icons[name.split('.').pop()]}</span>${escape(name)}`;b.addEventListener('click',()=>select(name));$(target).append(b);}
}
let debounce;$('#search').addEventListener('input',()=>{clearTimeout(debounce);debounce=setTimeout(render,140)});
$('#copy').addEventListener('click',async()=>{const text=currentText;try{await navigator.clipboard.writeText(text);$('#notice').textContent='File copied.';}catch{$('#notice').textContent='Clipboard unavailable. Use Download to save the file.';}});
(async()=>{try{
  const response=await fetch('manifest.json');if(!response.ok)throw Error('Manifest missing');manifest=await response.json();const m=manifest.metadata;
  $('#build').textContent=`Build ${m.steamBuild} · x64`;$('#snapshot-date').textContent=m.dumpedAt.slice(0,10)+' · static snapshot';
  $('#entry-count').textContent=`/ ${m.namedEntries} entries`;$('#coverage').textContent=m.coverage;$('#validation').textContent=m.validation;
  $('#analysis-status').textContent=[m.nativeMetadata?.reason || '',m.nativeAnalysis || ''].filter(Boolean).join(' ');
  $('#catalog-counts').textContent=`${m.counts.unwindEntries.toLocaleString()} PE unwind entries · ${m.counts.imports} imports · ${m.counts.exports} exports. Unwind entries include fragments and runtime code; they are not a count of game methods.`;
  $('#hash').textContent=m.sha256;buttons(formats,'#offset-files');buttons(catalogs,'#catalog-files');await select('Offsets.hpp');
}catch{$('#build').textContent='Snapshot unavailable';$('#code').textContent='Start the local server with start.cmd, then reload this page.';}})();

const autoplayExample = "bool AutoplayController::MoveTo(Position point, HWND window, DWORD pid, Clock::time_point now) {\n    const double x = (point.x - position_.x) * snapshot_.effectiveGainX.value_or(0) + residualX_;\n    const double y = (point.y - position_.y) * snapshot_.effectiveGainY.value_or(0) + residualY_;\n    if (!std::isfinite(x) || !std::isfinite(y) || x < INT_MIN + 1.0 || x > INT_MAX - 1.0 ||\n        y < INT_MIN + 1.0 || y > INT_MAX - 1.0) {\n        Fail(\"Relative movement overflow\");\n        return false;\n    }\n    const int dx = static_cast<int>(std::lround(x)), dy = static_cast<int>(std::lround(y));\n    if (dx || dy) {\n        if (snapshot_.settings.manualKey && input_->KeyDown(snapshot_.settings.manualKey))\n            return false;\n        if (input_->ForegroundFor(pid) != window) {\n            Suspend(\"Waiting for Rhythia\", now);\n            return false;\n        }\n        if (!input_->MoveRelative(dx, dy, window, pid)) {\n            if (input_->ForegroundFor(pid) != window)\n                Suspend(\"Waiting for Rhythia\", now);\n            else\n                Fail(input_->Error());\n            return false;\n        }\n    }\n    residualX_ = x - dx;\n    residualY_ = y - dy;\n    position_ = point;\n    return true;\n}";
$('#autoplay-example').addEventListener('click',()=>{
  ++requestId; currentName='AutoplayController::MoveTo'; currentText=autoplayExample;
  document.querySelectorAll('.file-button').forEach(b=>b.setAttribute('aria-pressed',String(b.id==='autoplay-example')));
  $('#filename').textContent=currentName; $('#search').value=''; $('#notice').textContent='';
  $('#download').hidden=true; $('#copy').hidden=true; render(); $('.code-scroll').scrollTop=0;
});

$('#wrap-code').addEventListener('click',()=>{const active=$('.editor').classList.toggle('wrap-code');$('#wrap-code').setAttribute('aria-pressed',String(active));});
$('#expand-code').addEventListener('click',()=>{const active=$('.editor').classList.toggle('expanded');$('#expand-code').setAttribute('aria-pressed',String(active));$('#expand-code').textContent=active?'Collapse':'Expand';});
