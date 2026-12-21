import assert from 'node:assert/strict';
import {ANCHORS,hueBlend,lightnessHz,mapHSL,rgbToHsl,hslToRgb,correctRaw} from '../src/mapping.mjs';
assert.equal(ANCHORS.length,7);
assert.deepEqual(ANCHORS.map(x=>x.hue),[0,30,60,120,180,240,285]);
assert.equal(hueBlend(0).left,0);assert.equal(hueBlend(0).t,0);
assert.equal(hueBlend(30).left,1);assert.equal(hueBlend(30).t,0);
assert.equal(hueBlend(360).left,0);
assert.equal(hueBlend(-30).left,6);
assert.equal(hueBlend(330).right,0);
assert.ok(Math.abs(hueBlend(330).t-45/75)<1e-8);
assert.ok(Math.abs(hueBlend(15).t-.5)<1e-8);
assert.ok(lightnessHz(1)>lightnessHz(.5)&&lightnessHz(.5)>lightnessHz(0));
assert.equal(mapHSL(0,0,0).hueLevel,0);
assert.equal(mapHSL(120,0,1).hueLevel,0);
assert.ok(mapHSL(0,0,1).neutralLevel>0);
assert.notEqual(mapHSL(0,0,0).pitchHz,mapHSL(0,0,1).pitchHz);
assert.deepEqual(hslToRgb(0,1,.5),[255,0,0]);
assert.deepEqual(hslToRgb(120,1,.5),[0,255,0]);
assert.deepEqual(hslToRgb(240,1,.5),[0,0,255]);
for(const color of [[255,0,0],[64,128,192],[0,0,0],[255,255,255],[35,200,75]]){
  const newColor=hslToRgb(...rgbToHsl(...color));
  assert.ok(newColor.every((v,i)=>Math.abs(v-color[i])<=1));
}
assert.deepEqual(correctRaw({r:60,g:110,b:160},{r:10,g:10,b:10},{r:110,g:210,b:310}).map(Math.round),[128,128,128]);
assert.equal(correctRaw({r:10,g:10,b:10},{r:10,g:10,b:10},{r:10,g:30,b:40}),null);
console.log('PASS color-pipette v5 mapping tests');
