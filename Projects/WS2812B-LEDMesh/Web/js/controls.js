'use strict';
const validHex = v => typeof v==='string' && /^#[0-9a-f]{6}$/i.test(v);
const validText = v => typeof v==='string' && /^[ -~]{1,64}$/.test(v);
const tools=$('#tools');
let timer;
function notice(message) {
  clearTimeout(timer);
  $('#notice').textContent=message; $('#notice').hidden=false;
  timer=setTimeout(()=>$('#notice').hidden=true,4500);
}
function read(key,fallback) {
  try { return JSON.parse(localStorage.getItem('lc.'+key)) ?? fallback; }
  catch { return fallback; }
}
function storeLocal(key,value) {
  try { localStorage.setItem('lc.'+key,JSON.stringify(value)); return true; }
  catch { notice('Local storage unavailable. Use Export to keep a copy.'); return false; }
}
let saved=read('designs',[]), favorites=read('stars',[]);
if(!Array.isArray(saved)) saved=[];
if(!Array.isArray(favorites)) favorites=[];
function loadDesign(item) {
  if(!item || !Array.isArray(item.art) || item.art.length!==64 || !item.art.every(validHex) ||
    !validHex(item.color) || !validText(item.text) || !Number.isInteger(item.effect) ||
    item.effect<0 || item.effect>11 || typeof item.playing!=='boolean' ||
    ![item.speed,item.brightness].every(n=>Number.isInteger(n)&&n>=0&&n<=100)) {
    notice('Invalid design. Choose a LightCraft JSON export.'); return;
  }
  remember();
  for(const k of ['speed','brightness','effect','color','text','playing']) state[k]=item[k];
  state.art=item.art.slice(); step=0; sync(); openPage('Controls');
}
function saveDesign() {
  const name=prompt('Design name',effects[state.effect]+' '+(saved.length+1))?.trim();
  if(!name) return;
  const next=[{...state,name:name.slice(0,60),art:state.art.slice()},...saved];
  if(storeLocal('designs',next)) { saved=next; notice('Design saved on this device.'); }
}
function exportDesign() {
  const a=document.createElement('a');
  a.href=URL.createObjectURL(new Blob([JSON.stringify(state,null,2)],{type:'application/json'}));
  a.download='LightCraft.json'; a.click(); setTimeout(()=>URL.revokeObjectURL(a.href),1000);
}
function importDesign() {
  const input=document.createElement('input'); input.type='file'; input.accept='.json';
  input.onchange=async()=>{
    const file=input.files[0]; if(!file) return;
    if(file.size>16384) return notice('Choose a JSON design under 16 KB.');
    try { loadDesign(JSON.parse(await file.text())); }
    catch { notice('Could not read this JSON design.'); }
  };
  input.click();
}
function node(tag,parent,content='') {
  const el=document.createElement(tag); el.textContent=content; parent.append(el); return el;
}
function button(label,action,cls='',parent=tools) {
  const b=node('button',parent,label); b.className=cls; b.onclick=action; return b;
}
function choose(id) {
  if(page==='Pixel Art' && id!==11) page='Controls';
  state.effect=id; state.playing=id>0 && id<11; step=0;
  if(id===11) sendArt();
  else if(id===10) radio.send('TEXT:'+state.text);
  else radio.send('EFFECT:'+id);
  radio.send(state.playing?'PLAY':'PAUSE'); refresh();
}
function openPage(name) {
  page=name;
  if(name==='Pixel Art' && state.effect!==11) {
    remember(); state.art=renderFrame(state,step).slice(); editArt();
  }
  expand($('#workspace'),true);
  if(name==='Pixel Art') expand($('#preview'),true);
  refresh();
}
function showTools() {
  tools.replaceChildren();
  $('#title').textContent=page==='Controls'?'Quick Effects':page;
  $('#title').classList.toggle('quick',page==='Controls');
  document.querySelectorAll('nav button').forEach(b=>b.classList.toggle('active',b.dataset.page===page));
  if(page==='Controls') {
    [1,7,3,9].forEach(id=>button(id===9?'Pulse':effects[id],()=>choose(id),'chip'+(state.effect===id?' selected':'')));
  } else if(page==='Pixel Art') {
    for(const tool of ['Pen','Eraser']) button(tool,()=>{brush=tool;showTools();},brush===tool?'selected':'');
    button('Fill',()=>{remember();state.art.fill(state.color);editArt();});
    button('Undo',()=>undo(past,future)).disabled=!past.length;
    button('Redo',()=>undo(future,past)).disabled=!future.length;
    button('Clear',()=>{remember();state.art.fill('#000000');radio.send('CLEAR');refresh();});
    button('Save',saveDesign,'primary'); button('Saved',()=>openPage('Saved'));
    button('Import',importDesign); button('Export',exportDesign);
  } else if(page==='Effects'||page==='Favorites') {
    effects.forEach((name,id)=>{
      const fav=favorites.includes(id);
      if(page==='Favorites'&&!fav) return;
      const row=node('div',tools); row.className='effect';
      button(name,()=>choose(id),id===state.effect?'selected':'',row);
      const star=button(fav?'♥':'♡',()=>{
        favorites=fav?favorites.filter(n=>n!==id):[...favorites,id];
        storeLocal('stars',favorites); showTools();
      },fav?'favorite':'',row);
      star.setAttribute('aria-label',(fav?'Unfavorite ':'Favorite ')+name);
    });
    if(!tools.children.length) node('p',tools,'Tap a heart in Effects to keep a favorite here.');
    button(page==='Effects'?'Favorites':'Effects',()=>openPage(page==='Effects'?'Favorites':'Effects'));
  } else if(page==='Text') {
    const input=node('input',tools);input.type='text'; input.maxLength=64;input.value=state.text;
    input.setAttribute('aria-label','Scrolling message');
    const run=()=>{
      if(!validText(input.value)) return notice('Enter 1–64 printable ASCII characters.');
      state.text=input.value;choose(10);
    };
    input.onkeydown=e=>{if(e.key==='Enter') run();};
    button('Scroll',run,'primary');button('Save current',saveDesign);
    node('p',tools,'5 × 7 font · A–Z, digits, spaces, ! ? . - · Up to 64 characters');
  } else if(page==='Saved') {
    button('Save current',saveDesign,'primary'); button('Import',importDesign);button('Export',exportDesign);
    if(!saved.length) node('p',tools,'Saved designs appear here on this device.');
    saved.forEach((item,i)=>{
      const row=node('div',tools);row.className='flex';
      button(item.name,()=>loadDesign(item),'',row);
      button('Delete',()=>{
        if(!confirm('Remove this saved design?')) return;
        const next=saved.filter((_,j)=>j!==i);
        if(storeLocal('designs',next)){saved=next;showTools();}
      },'',row);
    });
  } else {
    button('Favorites',()=>openPage('Favorites'));button('Saved',()=>openPage('Saved'));
    button('Restore demo',()=>{remember();state.art=original.slice();state.color='#BEFA78';state.speed=50;state.brightness=75;state.effect=11;state.playing=false;sync();openPage('Controls');});
    button('Toggle glow',()=>{const off=document.body.classList.toggle('no-glow');storeLocal('noGlow',off);});
    node('p',tools,'Single BLE device · PA14 · Brightness limited to 30/255 in firmware. Connecting sends the current preview.');
  }
}
function expand(section,yes) {
  section.classList.toggle('collapsed',!yes);
  section.querySelector('.fold').setAttribute('aria-expanded',String(yes));
}
document.querySelectorAll('.fold').forEach(b=>b.onclick=()=>expand(b.closest('section'),b.getAttribute('aria-expanded')!=='true'));
document.querySelectorAll('nav button').forEach(b=>b.onclick=()=>openPage(b.dataset.page));
document.body.classList.toggle('no-glow',read('noGlow',false));

