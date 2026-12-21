/* Analytic timbre sketches, not recorded instruments. All assets generated locally. */
(function(root){
'use strict';
// Harmonic amplitudes 1..10. Names identify design anchors, not faithful acoustic emulations.
const spectra=[
 [[1,.65,.48,.32,.25,.17,.12,.09,.06,.04],[1,.52,.32,.26,.17,.10,.07,.04,.03,.02],[1,.10,.58,.08,.28,.04,.14,.02,.08,.01],[1,.25,.56,.18,.35,.12,.18,.08,.08,.05],[1,.8,.6,.42,.3,.2,.12,.08,.05,.03],[1,.45,.25,.15,.08,.04,.02,.01,.005,.002]],
 [[1,.8,.6,.45,.32,.23,.16,.12,.09,.06],[1,.7,.48,.35,.24,.17,.12,.08,.05,.03],[1,.22,.12,.05,.03,.015,.008,.004,.002,.001],[1,.3,.16,.08,.04,.02,.01,.005,.003,.001],[1,.9,.75,.6,.45,.32,.23,.16,.11,.07],[1,.55,.28,.14,.07,.04,.02,.01,.006,.003]]
];
function rms(a){let sum=0;for(const x of a)sum+=x*x;return Math.sqrt(sum/a.length);}
function normalize(a,target){const r=rms(a);if(r>1e-9)for(let n=0;n<a.length;n++)a[n]*=target/r;return a;}
function waveform(spec,f,sr,n){const a=new Float32Array(n);for(let j=0;j<n;j++){let t=j/sr,env=Math.min(1,t/.025,(n/sr-t)/.05);let v=0;for(let k=0;k<spec.length;k++)if(f*(k+1)<sr*.45)v+=spec[k]*Math.sin(2*Math.PI*f*(k+1)*t);a[j]=v*Math.max(0,env);}return normalize(a,1);}
function render(p,sr=44100,master=1){
 const n=Math.round(.5*sr),a=waveform(spectra[p.k][p.i],p.f,sr,n),b=waveform(spectra[p.k][p.j],p.f,sr,n),tone=new Float32Array(n),noise=new Float32Array(n);
 let seed=20261016,prev=0;
 for(let j=0;j<n;j++){tone[j]=(1-p.a)*a[j]+p.a*b[j];seed=(Math.imul(seed,1664525)+1013904223)>>>0;const x=seed/2147483648-1;let t=j/sr;const env=Math.max(0,Math.min(1,t/.008,(.5-t)/.03));noise[j]=(x-.7*prev)*env*(.55+.45*Math.exp(-t*14));prev=x;}
 normalize(tone,1);normalize(noise,1);
 const out=new Float32Array(n);for(let j=0;j<n;j++)out[j]=p.tone*tone[j]+p.noise*noise[j];normalize(out,.35);
 let peak=0;for(let j=0;j<n;j++){out[j]*=p.gain*master;peak=Math.max(peak,Math.abs(out[j]));}
 const peakScale=peak>.95?.95/peak:1;if(peakScale<1)for(let j=0;j<n;j++)out[j]*=peakScale;
 return {samples:out,rms:rms(out),peak:peak*peakScale,peakScale,sampleRate:sr};
}
function wav(samples,sr){let b=new ArrayBuffer(44+samples.length*2),v=new DataView(b);const str=(o,s)=>{for(let j=0;j<s.length;j++)v.setUint8(o+j,s.charCodeAt(j));};str(0,'RIFF');v.setUint32(4,36+samples.length*2,true);str(8,'WAVE');str(12,'fmt ');v.setUint32(16,16,true);v.setUint16(20,1,true);v.setUint16(22,1,true);v.setUint32(24,sr,true);v.setUint32(28,sr*2,true);v.setUint16(32,2,true);v.setUint16(34,16,true);str(36,'data');v.setUint32(40,samples.length*2,true);for(let j=0;j<samples.length;j++)v.setInt16(44+j*2,Math.round(Math.max(-1,Math.min(1,samples[j]))*32767),true);return b;}
root.CPSynth={render,wav,rms};if(typeof module!=='undefined'&&module.exports)module.exports=root.CPSynth;
})(globalThis);
