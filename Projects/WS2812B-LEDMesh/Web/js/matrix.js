'use strict';
const $ = selector => document.querySelector(selector);
const matrix = $('#matrix');
const mobileArt = Array.from({length:64},(_,i)=>[9,14,49,54].includes(i)?'#FFCEAA':'#BEFA78');
const original = matchMedia('(max-width:850px)').matches ? mobileArt : ['..cllc..','.o....o.','c.l..l.c','l......l','l.l..l.l','c..ll..c','.o....o.','..cllc..'].join('').split('').map(k => ({c:'#17E8FF',l:'#BEFA78',o:'#FFC35C'}[k] || '#000000'));
const state = {art:original.slice(),effect:11,power:true,brightness:75,speed:50,color:'#BEFA78',playing:false,text:'LIGHTCRAFT'};
let edited, activePointer, pendingPixel;
let step=0, page='Controls', brush='Pen', drawing=false, previous=-1;
const past=[], future=[];
const pixels = Array.from({length:64},(_,i)=>{
  const p=document.createElement('button');
  p.className='pixel'; p.dataset.index=i;
  p.setAttribute('aria-label','Pixel '+i%8+', '+(i>>3));
  p.onclick=e=>{ if(!drawing && e.detail===0) { begin(i); finish(); } };
  matrix.append(p);
  return p;
});
function paintPreview() {
  const colors=renderFrame(state,step);
  matrix.style.setProperty('--intensity',state.power ? Math.sqrt(state.brightness/100) : 0);
  pixels.forEach((p,i)=>{
    p.classList.toggle('lit',state.power && state.brightness>0 && colors[i]!=='#000000');
    p.style.setProperty('--c',colors[i]);
  });
}
function sendArt() {
  radio.send(Uint8Array.of(65,82,84,58,...state.art.flatMap(rgb)),'art');
}
function remember() {
  past.push(state.art.slice());
  if (past.length>60) past.shift();
  future.length=0;
}
function editArt() {
  state.effect=11; state.playing=false;
  radio.send('PAUSE'); sendArt(); refresh();
}
function undo(from,to) {
  if (!from.length) return;
  to.push(state.art.slice()); state.art=from.pop(); editArt();
}
function stroke(i) {
  if(i===previous || !Number.isInteger(i) || i<0 || i>63) return;
  // Crossing into another cell turns a pending tap into a paint stroke.
  if(pendingPixel!==undefined) {
    state.art[pendingPixel]=state.color;
    pendingPixel=undefined;
  }
  previous=i; edited.add(i);
  state.art[i]=brush==='Eraser' ? '#000000' : state.color;
  paintPreview();
}
function begin(i) {
  if(page!=='Pixel Art' || state.effect!==11) openPage('Pixel Art');
  remember(); edited=new Set(); drawing=true; previous=-1;
  if(brush==='Pen' && state.art[i]!=='#000000') {
    pendingPixel=previous=i;
    edited.add(i);
  } else stroke(i);
}
function finish() {
  if(!drawing) return;
  drawing=false;
  activePointer=undefined;
  if(pendingPixel!==undefined) {
    state.art[pendingPixel]='#000000';
    pendingPixel=undefined;
  }
  if(edited.size===1) {
    const [i]=edited;
    radio.send('PIXEL:'+i%8+','+(i>>3)+','+rgb(state.art[i]));
    refresh();
  } else editArt();
}
matrix.onpointerdown=e=>{
  if(drawing || e.button!==0 || !e.target.matches('.pixel')) return;
  matrix.setPointerCapture(e.pointerId); activePointer=e.pointerId; begin(+e.target.dataset.index);
};
matrix.onpointermove=e=>{
  if(e.pointerId!==activePointer) return;
  const p=document.elementFromPoint(e.clientX,e.clientY);
  if(p?.matches('.pixel')) stroke(+p.dataset.index);
};
matrix.onpointerup=matrix.onpointercancel=matrix.onlostpointercapture=e=>{
  if(e.pointerId===activePointer) finish();
};



