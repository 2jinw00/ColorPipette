/** Color Pipette v5 pure model: degrees in [0,360), S and L in [0,1]. */
export const ANCHORS = Object.freeze([
  { name: 'Red',    ko: '빨강',    hue: 0,   patch: 'trumpet' },
  { name: 'Orange', ko: '주황',    hue: 30,  patch: 'kalimba' },
  { name: 'Yellow', ko: '노랑',    hue: 60,  patch: 'flute' },
  { name: 'Green',  ko: '초록',    hue: 120, patch: 'cello' },
  { name: 'Cyan',   ko: '청록',    hue: 180, patch: 'clarinet' },
  { name: 'Blue',   ko: '파랑',    hue: 240, patch: 'marimba' },
  { name: 'Violet', ko: '보라',    hue: 285, patch: 'oboe' },
]);
export const clamp = (x,a=0,b=1) => Math.min(b, Math.max(a, Number(x) || 0));
export const wrapHue = h => ((Number(h)%360)+360)%360;

export function hueBlend(h, anchors = ANCHORS) {
  const hue = wrapHue(h);
  for (let i = 0; i < anchors.length; i++) {
    const next = (i + 1) % anchors.length;
    const left = anchors[i].hue;
    const right = next === 0 ? anchors[0].hue + 360 : anchors[next].hue;
    const hAdj = (next === 0 && hue < left) ? hue + 360 : hue;
    if (hAdj >= left && hAdj < right) {
      const t = (hAdj - left) / (right - left);
      return { left: i, right: next, t, wLeft: Math.cos(Math.PI*t/2), wRight: Math.sin(Math.PI*t/2) };
    }
  }
  throw new Error('Anchor positions must start at 0, increase, and remain < 360.');
}

export function lightnessHz(L) {
  // Continuous equal-semitone pitch from C4 to E5 (16 semitones).
  return 261.625565 * 2 ** (16 * clamp(L) / 12);
}

export function mapHSL(H, S, L) {
  const h=wrapHue(H), s=clamp(S), l=clamp(L);
  const blend=hueBlend(h);
  // Hue gains linearly enter from zero saturation; neutral pitch carrier
  // preserves black/grey/white differences when Hue is undefined (S==0).
  return {
    h,s,l, ...blend,
    pitchHz: lightnessHz(l),
    hueLevel: 0.58 * s ** 0.9,
    noiseLevel: 0.29 * (1-s) ** 0.85,
    neutralLevel: 0.22 * (1-s) ** 1.1 + 0.018,
  };
}

export function hslToRgb(H,S,L) {
  const h=wrapHue(H)/360, s=clamp(S), l=clamp(L);
  if(s===0) { const v=Math.round(l*255); return [v,v,v]; }
  const hue2rgb=(p,q,t)=>{ t=(t+1)%1;
    if(t<1/6) return p+(q-p)*6*t;
    if(t<1/2) return q;
    if(t<2/3) return p+(q-p)*(2/3-t)*6;
    return p; };
  const q=l<0.5 ? l*(1+s) : l+s-l*s, p=2*l-q;
  return [hue2rgb(p,q,h+1/3),hue2rgb(p,q,h),hue2rgb(p,q,h-1/3)].map(x=>Math.round(x*255));
}

export function rgbToHsl(r,g,b) {
  const [R,G,B] = [r,g,b].map(x=>clamp(x,0,255)/255);
  const max=Math.max(R,G,B),min=Math.min(R,G,B),d=max-min;
  let h=0,s=0,l=(min+max)/2;
  if(d>1e-9) {
    s=d/(1-Math.abs(2*l-1));
    switch(max) {
      case R: h=((G-B)/d)%6;break;
      case G: h=(B-R)/d+2;break;
      default: h=(R-G)/d+4;
    }
    h=wrapHue(h*60);
  }
  return [h,s,l];
}

export function correctRaw(raw,black,white) {
  if (!raw || !black || !white) return null;
  const keys=['r','g','b'];
  const v=keys.map(k=>{
    if (![raw[k],black[k],white[k]].every(Number.isFinite)) return NaN;
    const diff=white[k]-black[k];
    if(diff<1) return NaN;
    return 255*clamp((raw[k]-black[k])/diff);
  });
  return v.every(Number.isFinite) ? v : null;
}
