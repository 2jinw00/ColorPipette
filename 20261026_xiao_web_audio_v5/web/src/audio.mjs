import {ANCHORS, mapHSL} from './mapping.mjs';

// Distinctive PROCEDURAL PLACEHOLDER patches. They are NOT actual instruments.
// Replace each voice with licensed multi-sample SoundFonts for perceptual trials.
const PATCHES = {
  trumpet:  [1,.75,.60,.36,.24],
  kalimba:  [1,.14,.72,.08,.38],
  flute:    [1,.04,.02,.01,.005],
  cello:    [1,.57,.31,.17,.06],
  clarinet: [1,.02,.72,.02,.34],
  marimba:  [1,.21,.07,.32,.04],
  oboe:     [1,.75,.14,.60,.31],
};

export class ColorSound {
  constructor() {
    this.ctx=null;
    this.running=false;
    this.hsl=[0,1,.5];
    this.masterVolume=.7;
  }
  async start() {
    if(this.running) {await this.ctx.resume();return;}
    const ctx=this.ctx = new (window.AudioContext||window.webkitAudioContext)();
    const compressor=ctx.createDynamicsCompressor();
    compressor.threshold.value=-18; compressor.knee.value=12;
    compressor.ratio.value=4; compressor.attack.value=.003;compressor.release.value=.18;
    this.master=ctx.createGain();this.master.gain.value=this.masterVolume*.68;
    this.master.connect(compressor);compressor.connect(ctx.destination);
    this.voices=[];
    for (const a of ANCHORS) {
      const g=ctx.createGain(); g.gain.value=0;g.connect(this.master);
      const osc=[];
      const arr=PATCHES[a.patch];
      const total=Math.sqrt(arr.reduce((sum,x)=>sum+x*x,0));
      for (let j=0;j<arr.length;j++) {
        const o=ctx.createOscillator(), pg=ctx.createGain();
        o.type='sine'; pg.gain.value=arr[j]/total;
        o.connect(pg);pg.connect(g);o.start();osc.push({o,partial:j+1});
      }
      this.voices.push({g,osc});
    }
    const neutral=ctx.createOscillator();neutral.type='sine';
    this.neutralGain=ctx.createGain();this.neutralGain.gain.value=0;
    neutral.connect(this.neutralGain);this.neutralGain.connect(this.master);
    neutral.start();this.neutral=neutral;
    const buffer=ctx.createBuffer(1,Math.floor(ctx.sampleRate*2),ctx.sampleRate);
    const d=buffer.getChannelData(0);
    for(let i=0;i<d.length;i++) d[i]=2*Math.random()-1;
    const noise=ctx.createBufferSource();noise.buffer=buffer;noise.loop=true;
    const hp=ctx.createBiquadFilter();hp.type='highpass';hp.frequency.value=800;
    const lp=ctx.createBiquadFilter();lp.type='lowpass';lp.frequency.value=6500;
    this.noiseGain=ctx.createGain();this.noiseGain.gain.value=0;
    noise.connect(hp);hp.connect(lp);lp.connect(this.noiseGain);
    this.noiseGain.connect(this.master);noise.start();this.noise=noise;
    this.running=true;this.update(...this.hsl);
  }
  update(h,s,l) {
    this.hsl=[h,s,l];if(!this.running)return;
    const m=mapHSL(h,s,l), t=this.ctx.currentTime, tau=.035;
    this.master.gain.setTargetAtTime(this.masterVolume*.68,t,tau);
    this.voices.forEach((v,i)=>{
      const gain=(i===m.left?m.wLeft:0)+(i===m.right?m.wRight:0);
      v.g.gain.setTargetAtTime(m.hueLevel*gain,t,tau);
      v.osc.forEach(({o,partial})=>o.frequency.setTargetAtTime(m.pitchHz*partial,t,tau));
    });
    this.neutral.frequency.setTargetAtTime(m.pitchHz,t,tau);
    this.neutralGain.gain.setTargetAtTime(m.neutralLevel,t,tau);
    this.noiseGain.gain.setTargetAtTime(m.noiseLevel,t,tau);
  }
  setVolume(x){this.masterVolume=Math.min(1,Math.max(0,x));this.update(...this.hsl);}
  async stop() {
    if(!this.running)return;
    await this.ctx.close();this.running=false;this.ctx=null;
  }
}
