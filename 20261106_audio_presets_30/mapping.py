"""Reference parameter evaluator; no audio renderer. Python standard library only."""
import json, math, sys

def evaluate(p, h, s, l, sample_rate=48000):
    if not all(math.isfinite(v) for v in (h,s,l,sample_rate)) or not 0<=s<=1 or not 0<=l<=1 or sample_rate<=0:
        raise ValueError('Finite H; S,L in [0,1]; positive sample rate required')
    h=h%360
    if l in (0,1): s=0
    m=p['hue']['base_midi']+12*p['hue']['octaves']*h/360
    if s<p['saturation']['achromatic_threshold']: m=p['saturation']['achromatic_carrier_midi']
    f=440*2**((m-69)/12)
    b=p['lightness']; a=b['cutoff_min_f0_multiple']; z=b['cutoff_max_f0_multiple']
    return dict(midi=m,f0_hz=f,tone_gain=math.sqrt(s),noise_gain=math.sqrt(1-s),cutoff_hz=min(f*a*(z/a)**l, sample_rate/2*b['max_cutoff_nyquist_fraction']))

if __name__=='__main__':
    if len(sys.argv)!=5:
        raise SystemExit('Usage: python mapping.py presets/P01_flute_1oct_gentle.json H S L')
    with open(sys.argv[1],encoding='utf-8') as f: p=json.load(f)
    print(json.dumps(evaluate(p,*map(float,sys.argv[2:])),indent=2))
