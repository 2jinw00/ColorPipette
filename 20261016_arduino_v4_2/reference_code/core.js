/* Color Pipette v4.2: independent numerical core, MIT, 2026-10-16. */
(function(root){
'use strict';
const clamp=(x,a=0,b=1)=>Math.max(a,Math.min(b,x));
const wrap=h=>((h%360)+360)%360;
const delta=(a,b)=>wrap(a-b+180)-180;
const anchors=[0,30,60,120,240,270,360];
const names=[['Cello','Double bass','Clarinet','Bassoon','Trombone','Tuba'],['Violin','Viola','Piccolo','Flute','Trumpet','Horn']];
const gm=[[42,43,71,70,57,58],[40,41,72,73,56,60]];
function rgb2hsl(rgb){
 const [r,g,b]=rgb.map(v=>clamp(v)), hi=Math.max(r,g,b), lo=Math.min(r,g,b), c=hi-lo,l=(hi+lo)/2;
 let h=0,s=0;
 if(c>1e-9){s=c/(1-Math.abs(2*l-1));h=60*(hi===r?((g-b)/c)%6:hi===g?(b-r)/c+2:(r-g)/c+4);}
 return {h:wrap(h),s:clamp(s),l,c};
}
function hsl2rgb(h,s,l){h=wrap(h)/60;s=clamp(s);l=clamp(l);let c=(1-Math.abs(2*l-1))*s,x=c*(1-Math.abs(h%2-1)),m=l-c/2;
 let r=h<1?[c,x,0]:h<2?[x,c,0]:h<3?[0,c,x]:h<4?[0,x,c]:h<5?[x,0,c]:[c,0,x];return r.map(v=>v+m);}
function pair(h){h=wrap(h);let i=0;while(i<5&&h>=anchors[i+1])i++;return {i,j:(i+1)%6,a:(h-anchors[i])/(anchors[i+1]-anchors[i])};}
function mixWeights(s){s=clamp(s);let d=Math.hypot(s,1-s);return {tone:s/d,noise:(1-s)/d};}
class Mapper{
 constructor(){this.reset();this.ref=null;}
 reset(){this.prev=null;this.lastHue=0;}
 map(hsl,mode='auto',now=0){
  const {s,l}=hsl, c=hsl.c===undefined?(1-Math.abs(2*l-1))*s:hsl.c;
  const valid=s>=.05&&c>=.03;
  const h=valid?wrap(hsl.h):this.lastHue;
  const candidates=[57+h/30,69+h/30];
  let k=candidates[0]>=63?0:1, reason='centered-start', predicted=candidates[k], reset=false, scoreGap=null;
  if(mode==='low'||mode==='high'){k=mode==='high'?1:0;reason='fixed';}
  else{
   const base=mode==='reference'&&this.ref?.valid?this.ref:(mode==='auto'&&this.prev&&now-this.prev.time<=2500?this.prev:null);
   if(base){
    const d=delta(h,base.h);
    if(Math.abs(d)>120){k=base.k;reason='large-jump-hold';}
    else{
     predicted=base.m+d/30;
     const J=candidates.map((m,i)=>Math.abs(m-predicted)+(i!==base.k?.35:0));
     k=J[0]<J[1]?0:1;scoreGap=Math.abs(J[0]-J[1]);
     if(J[base.k]<=J[k]+.25)k=base.k;
     reason=mode==='reference'?'reference':'trace';
     reset=Math.abs(candidates[k]-predicted)>2;
     if(reset)reason+='-range-limit';
    }
   }else if(mode==='reference')reason='reference-missing';
  }
  if(!valid){if(this.prev&&mode!=='low'&&mode!=='high'){k=this.prev.k;}reason='hue-held-low-chroma';}
  const m=candidates[k], p=pair(h), q=clamp((c-.01)/.04), effectiveS=s*q;
  const w=mixWeights(effectiveS), db=-30+18*clamp(l);
  const out={h,s,l,c,valid,effectiveS,m,k,f:440*2**((m-69)/12),lowHz:220*2**(h/360),highHz:440*2**(h/360),db,gain:10**(db/20),...p,...w,reason,rangeLimit:reset,scoreGap,time:now};
  if(valid){this.lastHue=h;this.prev={h,m,k,time:now};}
  return out;
 }
 save(p){this.ref={...p};}
}
function calibrate(raw,black,white,matrix=null){
 let rgb=raw.slice(),clipped=false;
 if(black&&white){rgb=rgb.map((v,i)=>{if(white[i]-black[i]<.08)throw Error('Calibration span < 0.08');return (v-black[i])/(white[i]-black[i]);});}
 if(matrix){rgb=matrix.map(row=>row[0]*rgb[0]+row[1]*rgb[1]+row[2]*rgb[2]+row[3]);}
 clipped=rgb.some(v=>v<0||v>1);return {rgb:rgb.map(v=>clamp(v)),clipped};
}
const API={clamp,wrap,delta,anchors,names,gm,rgb2hsl,hsl2rgb,pair,mixWeights,Mapper,calibrate};
root.CP=API;if(typeof module!=='undefined'&&module.exports)module.exports=API;
})(typeof globalThis!=='undefined'?globalThis:this);
