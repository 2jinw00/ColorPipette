const assert=require('assert'),fs=require('fs'),cp=require('child_process');
const C=require('../reference_code/core.js'),S=require('../reference_code/synth.js');
let checks=0;function near(a,b,e=1e-8){assert(Math.abs(a-b)<e,`${a} != ${b}`);checks++;}
for(const [rgb,h] of [[[1,0,0],0],[[1,.5,0],30],[[1,1,0],60],[[0,1,0],120],[[0,1,1],180],[[0,0,1],240],[[.5,0,1],270],[[1,0,1],300]]){near(C.rgb2hsl(rgb).h,h);const r=C.hsl2rgb(h,1,.5);r.forEach((x,i)=>near(x,rgb[i]));}
near(C.delta(2,358),4);near(C.delta(358,2),-4);
for(let s=0;s<=1;s+=.01){let w=C.mixWeights(s);near(w.tone*w.tone+w.noise*w.noise,1);}
let m=new C.Mapper();let a=m.map({h:358,s:1,l:.5},'auto',0),b=m.map({h:2,s:1,l:.5},'auto',750);near(b.m-a.m,4/30);assert(a.k===0&&b.k===1);checks++;
m=new C.Mapper();a=m.map({h:2,s:1,l:.5},'auto',0);b=m.map({h:358,s:1,l:.5},'auto',750);near(b.m-a.m,-4/30);
m=new C.Mapper();a=m.map({h:358,s:1,l:.5},'auto',0);m.save(a);b=m.map({h:2,s:1,l:.5},'reference',750);let saved=JSON.stringify(m.ref);m.map({h:180,s:1,l:.5},'reference',1500);let d=m.map({h:2,s:1,l:.5},'reference',2250);near(b.m,d.m);assert(saved===JSON.stringify(m.ref));checks++;
assert(!m.map({h:100,s:0,l:.5},'auto',3000).valid);checks++;assert(!m.map({h:100,s:1,l:.001},'auto',3750).valid);checks++;
// Audio endpoint, finite signal, headroom and L gain ratio checks.
for(let k=0;k<2;k++)for(let h=0;h<360;h+=15)for(let s of [0,.2,.5,1]){const p=new C.Mapper().map({h,s,l:.5},k?'high':'low',0),r=S.render(p,22050);assert(r.samples.every(Number.isFinite));assert(r.peak<.95&&r.rms>0);checks+=2;}
let r1=S.render(new C.Mapper().map({h:30,s:1,l:.3},'low',0),44100),r2=S.render(new C.Mapper().map({h:30,s:1,l:.7},'low',0),44100);near(r2.rms/r1.rms,10**(18*.4/20),1e-5);
// Cross-language parity on sequences incl. extremes, immutable reference, range limits.
let cases=[],seed=42,clock=0;function rand(){seed=(Math.imul(seed,1664525)+1013904223)>>>0;return seed/2**32;}
for(let i=0;i<1200;i++){clock+=750;cases.push([rand()*360,rand(),rand(),i%4,clock,i%71===0?1:0,i%29===0?1:0]);}
const native=cp.execFileSync('./build/core_test',{input:cases.map(a=>a.join(' ')).join('\n')+'\n',encoding:'utf8'}).trim().split('\n').map(l=>l.split(',').map(Number));m=new C.Mapper();const modes=['auto','low','high','reference'];cases.forEach(([h,s,l,mo,t,re,ref],i)=>{if(re)m.reset();const p=m.map({h,s,l},modes[mo],t);if(ref)m.save(p);const arr=[p.h,p.k,p.m,p.f,p.a,p.tone,p.noise,p.gain,+p.valid,+p.rangeLimit];arr.forEach((x,j)=>near(x,native[i][j],j===3?.002:.0001));});
const report={date:'2026-10-16',checks,parityCases:cases.length,audioCases:192,passed:true,limits:['Browser webcam permissions and physical audio require user device testing','No sensor/VS1053 or PCB electrical measurements']};fs.writeFileSync('docs/validation_core.json',JSON.stringify(report,null,2));console.log(report);
