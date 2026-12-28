'use strict';
function connection(connected,message) {
  $('#status').textContent=connected?'Connected':'Disconnected';
  $('#status').classList.toggle('online',connected);
  $('#connect').textContent=connected?'Disconnect':'Connect';
  notice(message);
}
function sync() {
  radio.send('OFF');
  radio.send('BRIGHTNESS:'+state.brightness);
  radio.send('SPEED:'+state.speed);
  radio.send('COLOR:'+rgb(state.color));
  if(state.effect!==11) sendArt();
  chooseCurrent();
  radio.send(state.playing?'PLAY':'PAUSE');
  if(state.power) radio.send('ON');
  step=0;
}
function chooseCurrent() {
  if(state.effect===11) sendArt();
  else radio.send(state.effect===10?'TEXT:'+state.text:'EFFECT:'+state.effect);
}
function updateRanges() {
  for(const [key,out] of [['brightness','level'],['speed','pace']]) {
    const v=state[key]+'%'; $('#'+key).value=state[key];
    $('#'+out).textContent=v; $('#'+key).style.setProperty('--p',v);
  }
}
function colorUI() {
  $('#swatch').value=state.color; $('#hex').value=state.color.toUpperCase();
  const [r,g,b]=rgb(state.color), max=Math.max(r,g,b),diff=max-Math.min(r,g,b);
  const h=!diff?0:max===r?(g-b)/diff:max===g?(b-r)/diff+2:(r-g)/diff+4;
  $('#hue').value=Math.round(h*60+360)%360;
  $('#hue').style.setProperty('--h',state.color);
}
function color(value) {
  state.color=value.toUpperCase(); colorUI();
  radio.send('COLOR:'+rgb(value),'color');
  if(page!=='Pixel Art' && [1,5,7,11].includes(state.effect)) choose(0);
  paintPreview();
}
function refresh() {
  $('#power').checked=state.power;
  $('#play').setAttribute('aria-label',state.playing?'Pause':'Play');
  updateRanges();colorUI();showTools();paintPreview();
}
$('#connect').onclick=radio.connect;
$('#power').onchange=e=>{
  state.power=e.target.checked;radio.send(state.power?'ON':'OFF');paintPreview();
};
for(const k of ['brightness','speed']) $('#'+k).oninput=e=>{
  state[k]=+e.target.value;updateRanges();paintPreview();radio.send(k.toUpperCase()+':'+state[k],k);
};
$('#swatch').oninput=e=>color(e.target.value);
$('#hex').onchange=e=>{
  const v=e.target.value.trim().replace(/^#?/,'#');
  if(validHex(v)) color(v);else {notice('Enter six hexadecimal digits.');colorUI();}
};
$('#hex').onkeydown=e=>{if(e.key==='Enter') e.target.blur();};
$('#restore').onclick=()=>color('#BEFA78');
$('#hue').oninput=e=>color(wheel(Math.round(+e.target.value*256/360)));
const canvas=$('#palette'), ctx=canvas.getContext('2d',{willReadFrequently:true});
const rainbow=ctx.createLinearGradient(0,0,canvas.width,0);
for(let i=0;i<=6;i++) rainbow.addColorStop(i/6,'hsl('+i*60+' 100% 50%)');
ctx.fillStyle=rainbow;ctx.fillRect(0,0,canvas.width,canvas.height);
const shade=ctx.createLinearGradient(0,0,0,canvas.height);
shade.addColorStop(0,'white');shade.addColorStop(.5,'#ffffff00');shade.addColorStop(.51,'#00000000');shade.addColorStop(1,'black');
ctx.fillStyle=shade;ctx.fillRect(0,0,canvas.width,canvas.height);
function pick(e) {
  const rect=canvas.getBoundingClientRect();
  const x=Math.max(0,Math.min(canvas.width-1,(e.clientX-rect.left)*canvas.width/rect.width));
  const y=Math.max(0,Math.min(canvas.height-1,(e.clientY-rect.top)*canvas.height/rect.height));
  color(hexOf([...ctx.getImageData(x,y,1,1).data].slice(0,3)));
}
canvas.onpointerdown=e=>{canvas.setPointerCapture(e.pointerId);pick(e);};
canvas.onpointermove=e=>{if(canvas.hasPointerCapture(e.pointerId)) pick(e);};
$('#prev').onclick=()=>choose((state.effect+11)%12);
$('#next').onclick=()=>choose((state.effect+1)%12);
$('#play').onclick=()=>{
  if([0,11].includes(state.effect)) return choose(1);
  state.playing=!state.playing;radio.send(state.playing?'PLAY':'PAUSE');refresh();
};
let last=0;
function loop(now) {
  if(state.power && state.playing && now-last>=220-2*state.speed) {
    last=now; step++; paintPreview();
  }
  requestAnimationFrame(loop);
}
refresh();requestAnimationFrame(loop);

// Register LightCraft Studio service worker
if ("serviceWorker" in navigator) {
  window.addEventListener("load", async () => {
    try {
      const registration =
        await navigator.serviceWorker.register("./sw.js");

      console.log(
        "LightCraft Studio PWA registered:",
        registration.scope
      );
    } catch (error) {
      console.error("Service worker registration failed:", error);
    }
  });
}

