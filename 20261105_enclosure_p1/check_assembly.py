"""Pairwise checks of the printed parts in original assembly coordinates."""
from pathlib import Path
import cadquery as cq, itertools, json
R=Path(__file__).parent
parts={p.stem:cq.importers.importStep(str(p)) for p in sorted((R/'STEP').glob('0*.step'))}
result=[]
for (an,a),(bn,b) in itertools.combinations(parts.items(),2):
 v=a.intersect(b).val().Volume()
 result.append({'a':an,'b':bn,'overlap_mm3':round(v,5)})
 if v>=.001: print('OVERLAP',an,bn,round(v,5))
# Nominal full depression of the plunger must not penetrate the shell.
p=parts['03_measure_plunger'].translate((0,0,-.6))
for n in ['01_front_shell','02_rear_shell']:
 v=p.intersect(parts[n]).val().Volume()
 result.append({'a':'plunger_at_0.6mm_travel','b':n,'overlap_mm3':round(v,5)})
 if v>=.001: print('OVERLAP',n,'plunger pressed',round(v,5))
# Plunger insertion into the open front guide; then the rear shell slides shut.
for dy in [-20,-15,-10,-5,-2,0]:
 v=parts['03_measure_plunger'].translate((0,dy,0)).intersect(parts['01_front_shell']).val().Volume()
 result.append({'a':'plunger_side_insertion','b':'front_shell','y_offset_mm':dy,'overlap_mm3':round(v,5)})
 v=parts['02_rear_shell'].translate((0,dy,0)).intersect(parts['01_front_shell'].union(parts['03_measure_plunger'])).val().Volume()
 result.append({'a':'rear_shell_closing','b':'front_and_plunger','y_offset_mm':dy,'overlap_mm3':round(v,5)})
(R/'assembly_validation.json').write_text(json.dumps(result,indent=2))
assert all(r['overlap_mm3']<.001 for r in result), 'Assembly overlap; see assembly_validation.json'
print('Checked',len(result),'assembly intersections; no positive-volume overlaps.')
