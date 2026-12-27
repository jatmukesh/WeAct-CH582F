'use strict';
const effects = ['Solid','Rainbow','Breathing','Chase','Color wipe','Rainbow cycle','Sparkle','Fire','Matrix rain','Heartbeat','Scrolling text','Custom art'];
const glyphs = [[14,17,17,31,17,17,17],
  [30,17,17,30,17,17,30],
  [15,16,16,16,16,16,15],
  [30,17,17,17,17,17,30],
  [31,16,16,30,16,16,31],
  [31,16,16,30,16,16,16],
  [15,16,16,19,17,17,15],
  [17,17,17,31,17,17,17],
  [14,4,4,4,4,4,14],
  [7,2,2,2,2,18,12],
  [17,18,20,24,20,18,17],
  [16,16,16,16,16,16,31],
  [17,27,21,21,17,17,17],
  [17,25,21,19,17,17,17],
  [14,17,17,17,17,17,14],
  [30,17,17,30,16,16,16],
  [14,17,17,17,21,18,13],
  [30,17,17,30,20,18,17],
  [15,16,16,14,1,1,30],
  [31,4,4,4,4,4,4],
  [17,17,17,17,17,17,14],
  [17,17,17,17,17,10,4],
  [17,17,17,21,21,21,10],
  [17,17,10,4,10,17,17],
  [17,17,10,4,4,4,4],
  [31,1,2,4,8,16,31],
  [14,17,19,21,25,17,14],
  [4,12,4,4,4,4,14],
  [14,17,1,2,4,8,31],
  [30,1,1,14,1,1,30],
  [2,6,10,18,31,2,2],
  [31,16,16,30,1,1,30],
  [14,16,16,30,17,17,14],
  [31,1,2,4,8,8,8],
  [14,17,17,14,17,17,14],
  [14,17,17,15,1,1,14],
  [4,4,4,4,4,0,4],
  [14,17,1,2,4,0,4],
  [0,0,0,0,0,6,6],
  [0,0,0,31,0,0,0]];
const alphabet = 'ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!?.-';
const rgb = hex => [1,3,5].map(i => parseInt(hex.slice(i,i+2),16));
const hexOf = c => '#' + c.map(v => Math.round(v).toString(16).padStart(2,'0')).join('').toUpperCase();
const scale = (c,k) => hexOf(rgb(c).map(v => v*k/255));
function wheel(h) {
  const pos = (h & 255)*6, up = pos & 255, down = 255-up;
  return hexOf([[255,up,0],[down,255,0],[0,255,up],[0,down,255],[up,0,255],[255,0,down]][pos>>8]);
}
function noise(n) {
  n = Math.imul(n ^ (n >>> 16),0x45d9f3b);
  return (n ^ (n >>> 16)) & 255;
}
function renderFrame(s,step) {
  const c = s.color, a = Array(64).fill('#000000');
  const phase = (step*4)&255;
  if (s.effect === 11) return s.art;
  if (s.effect === 0) return a.fill(c);
  if (s.effect === 2) return a.fill(scale(c,Math.round(Math.min(phase,255-phase)**2*255/16129)));
  if (s.effect === 5) return a.fill(wheel(phase));
  if (s.effect === 9) {
    const beat = step%24;
    return a.fill(scale(c,beat<4 ? 255-60*beat : beat>=6 && beat<10 ? 200-45*(beat-6) : 12));
  }
  for (let i=0;i<64;i++) {
    const x=i%8,y=i>>3,rand=noise(step*64+i);
    switch (s.effect) {
      case 1: a[i]=wheel(phase+24*x+8*y); break;
      case 3: {
        const age=(step-y*8-(y%2 ? 7-x : x))&63;
        if(age<6) a[i]=scale(c,255-age*45);
        break;
      }
      case 4: if(((step-i)&127)<64) a[i]=c; break;
      case 6: if(rand<35) a[i]=c; break;
      case 7: {
        const heat=y*29+rand%117-44;
        if(heat>0) a[i]=hexOf([Math.min(255,heat*2),Math.max(0,Math.floor((heat-90)*1.5)),Math.max(0,heat-225)]);
        break;
      }
      case 8: {
        const age=(step+x*7-y)&15;
        if(age<6) a[i]=scale(c,255-age*46);
        break;
      }
      case 10: {
        const col=x-7+step%(8+6*s.text.length);
        const ch=s.text.toUpperCase()[Math.floor(col/6)];
        if (!ch || ch===' ' || col%6===5 || y===7) break;
        const glyph=glyphs[alphabet.indexOf(ch)] || glyphs[alphabet.indexOf('?')];
        if (glyph[y] & (16>>(col%6))) a[i]=c;
        break;
      }
    }
  }
  return a;
}
