import {ANCHORS,hslToRgb,rgbToHsl,mapHSL,correctRaw} from './mapping.mjs';
import {ColorSound} from './audio.mjs';
import {SerialSensor} from './serial.mjs';

const el=id=>document.getElementById(id);
const eng=new ColorSound();
const status=msg=>el('status').textContent=msg;
let hsl=[0,1,.5], lastRaw=null,black=null,white=null,source='manual', reference=null;
let rows=[];
try {const saved=JSON.parse(localStorage.getItem('cp5-calibration')||'null');black=saved?.black||null;white=saved?.white||null;}catch(_){/* ignore */}
const setSource=(s)=>{source=s;el('source').textContent=s==='serial'?'USB sensor':'Manual';};
function render(){
  const [H,S,L]=hsl;
  el('h').value=H;el('s').value=Math.round(S*100);el('l').value=Math.round(L*100);
  el('hv').textContent=`${H.toFixed(1)}°`;el('sv').textContent=`${(S*100).toFixed(0)}%`;el('lv').textContent=`${(L*100).toFixed(0)}%`;
  const rgb=hslToRgb(H,S,L), css=`rgb(${rgb.join(',')})`;
  el('swatch').style.background=css;
  const m=mapHSL(H,S,L), a=ANCHORS[m.left],b=ANCHORS[m.right];
  el('timbre').textContent= S<.01 ? '무채색: 기준 음색 (Hue 무효)' : `${a.ko}(${a.patch}) ${(m.wLeft*100).toFixed(0)} : ${b.ko}(${b.patch}) ${(m.wRight*100).toFixed(0)}`;
  el('mapping').textContent=`Pitch ${m.pitchHz.toFixed(1)} Hz · Noise gain ${m.noiseLevel.toFixed(2)} · Neutral gain ${m.neutralLevel.toFixed(2)}`;
  el('hex').textContent='#'+rgb.map(v=>v.toString(16).padStart(2,'0')).join('').toUpperCase();
  eng.update(...hsl);
}
function setHsl(h,s,l,src='manual'){
  if (![h,s,l].every(Number.isFinite))return;
  hsl=[((h%360)+360)%360,Math.min(1,Math.max(0,s)),Math.min(1,Math.max(0,l))];
  setSource(src);render();
}
for(const name of ['h','s','l']){
  el(name).addEventListener('input',()=>setHsl(Number(el('h').value),Number(el('s').value)/100,Number(el('l').value)/100));
}
el('start').onclick=async()=>{try{await eng.start();status('Audio ON — 개발용 합성 음색');}catch(e){status(e.message);}};
el('stop').onclick=async()=>{await eng.stop();status('Audio OFF');};
el('volume').oninput=()=>eng.setVolume(Number(el('volume').value)/100);
el('toggle').onclick=()=>{el('swatch').classList.toggle('hidden-color');el('hex').classList.toggle('hidden-color');};
const presets=[
  {label:'Red',v:[0,1,.5]},{label:'Orange',v:[30,1,.5]},
  {label:'Yellow',v:[60,1,.5]},{label:'Green',v:[120,1,.5]},
  {label:'Cyan',v:[180,1,.5]},{label:'Blue',v:[240,1,.5]},
  {label:'Violet',v:[285,1,.5]},{label:'Black',v:[0,0,0]},
  {label:'Grey',v:[0,0,.5]},{label:'White',v:[0,0,1]},
];
for(const p of presets){const btn=document.createElement('button');btn.textContent=p.label;
  btn.onclick=()=>setHsl(...p.v);el('presets').append(btn);}
el('ref').onclick=()=>{reference=[...hsl];status('기준 색상을 저장했습니다.');};
el('playref').onclick=()=>{if(reference)setHsl(...reference);else status('기준 색상을 먼저 저장하세요.');};
el('record').onclick=()=>{rows.push({time:new Date().toISOString(),source,h:hsl[0],s:hsl[1],l:hsl[2],ref_h:reference?.[0]??'',ref_s:reference?.[1]??'',ref_l:reference?.[2]??''});status(`${rows.length}개 측정 기록`);};
el('export').onclick=()=>{
  const header=['time','source','h','s','l','ref_h','ref_s','ref_l'];
  const csv=[header.join(','),...rows.map(r=>header.map(k=>r[k]).join(','))].join('\n');
  const url=URL.createObjectURL(new Blob([csv],{type:'text/csv;charset=utf-8'}));
  const a=document.createElement('a');a.href=url;a.download='colorpipette_v5_log.csv';a.click();setTimeout(()=>URL.revokeObjectURL(url),500);
};
let rawBuffer=[];
const sensor=new SerialSensor(frame=>{
  lastRaw=frame;rawBuffer.push(frame);if(rawBuffer.length>5)rawBuffer.shift();
  if(!black||!white) {status('센서 연결됨: 검정·흰색 보정이 필요합니다.');return;}
  const med = k => [...rawBuffer].map(x=>x[k]).sort((a,b)=>a-b)[Math.floor(rawBuffer.length/2)];
  const vals=correctRaw({r:med('r'),g:med('g'),b:med('b')},black,white);
  if(vals){setHsl(...rgbToHsl(...vals),'serial');status('실시간 센서 측정 중 (2점 보정, 정밀 색차 보정 아님)');}
},status);
el('connect').onclick=async()=>{try{await sensor.connect();}catch(e){status(e.message);}};
el('disconnect').onclick=async()=>{try{await sensor.disconnect();}catch(e){status(e.message);}};
for(const [id,key] of [['black','black'],['white','white']]) el(id).onclick=()=>{
  if(!lastRaw){status('실시간 센서 프레임이 없습니다.');return;}
  const vals={r:lastRaw.r,g:lastRaw.g,b:lastRaw.b};
  if(key==='black')black=vals;else white=vals;
  localStorage.setItem('cp5-calibration',JSON.stringify({black,white}));
  status(`${key} 기준 프레임 저장됨. 두 점 보정은 색 측정 정확성을 보장하지 않습니다.`);
};
render();
