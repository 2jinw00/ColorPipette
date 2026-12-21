"""Color Pipette P1: handheld micropipette enclosure, mm. CadQuery 2.7.
Engineering fit prototype; electronics envelopes are not board CAD models.
Run: python build_model.py. STL files are individually oriented for printing.
"""
from pathlib import Path
import cadquery as cq
import json, math

OUT=Path(__file__).parent
for folder in ['STL','STEP','preview_mesh']: (OUT/folder).mkdir(exist_ok=True)
P=dict(body_height=190,grip_width=38,grip_depth=34,wall=2.4,
       sensor_width=27,sensor_depth=20,sensor_clearance=.6,
       slider_travel=30,slider_center=145,slider_slot_width=5.8,
       seam_gap=.2,bolt_diameter=2.8,nut_af=5.25)
(OUT/'parameters.json').write_text(json.dumps(P,indent=2))

def box(w,d,h,x=0,y=0,z=0):
    return cq.Workplane('XY').box(w,d,h,centered=(True,True,False)).translate((x,y,z))
def rr(w,d,h,r=3,z=0):
    return cq.Workplane('XY').rect(w,d).extrude(h).edges('|Z').fillet(r).translate((0,0,z))
def wire(w,d,z,r=3):
    return cq.Workplane('XY').workplane(offset=z).sketch().rect(w,d).vertices().fillet(r).finalize().val()
def loft(sections,r=3):
    wires=[]
    for z,w,d in sections:
        # A thin rounded extrusion provides a consistently ordered closed profile.
        face=rr(w,d,.1,r,z).faces('<Z').val()
        wires.append(face.outerWire())
    return cq.Workplane(obj=cq.Solid.makeLoft(wires,ruled=True))
def cyl_y(r,length,x,y,z):
    return cq.Workplane('XZ',origin=(x,y,z)).circle(r).extrude(length) # toward -Y
def normalize(shape):
    b=shape.val().BoundingBox();return shape.translate((-b.xmin,-b.ymin,-b.zmin))

outer=loft([(0,32,26),(42,32,26),(72,38,34),(180,38,34),(190,34,30)],3.5)
cavity=loft([(3.8,28.2,21.2),(40,28.2,21.2),(72,33.2,29.2),(180,33.2,29.2),(187.6,29.2,25.2)],1.5)
housing=outer.cut(cavity)
# Contact window and sensor board locating ledge. The chip/LED point downwards.
housing=housing.cut(rr(24,17,5,1.2,-.5))
# Rear pipette finger rest, a smooth horizontal lip rather than a wearable loop.
rest=rr(30,18,7,4,168).translate((0,-19,0))
housing=housing.union(rest).cut(cavity)
# Plunger guide, USB at the upper rear, slider slot, reference replay button.
housing=housing.cut(cq.Workplane('XY').center(0,7).circle(4.3).extrude(20).translate((0,0,183)))
housing=housing.cut(rr(13,9,14,1.6,183).translate((0,-8,0)))
housing=housing.cut(box(P['slider_slot_width'],12,35.8,0,17,127.1))
housing=housing.cut(cyl_y(3.3,12,0,24,116))
# Power switch aperture on left side. Bare switch, fitted to rear half.
housing=housing.cut(box(8,4.5,10,-18,-5,120))
# Speaker grille on front, seven straight slits with no loose islands.
for z in range(83,109,4):housing=housing.cut(box(16,10,1.6,0,17,z))

# Through-bolts and captive M2.5 nuts. Bosses avoid the battery compartment.
bolts=[(-15,72),(15,72),(-15,126),(15,126),(-15,179),(15,179),(-12,30),(12,30)]
for x,z in bolts:
    depth=34 if z>=72 else 26
    boss=cyl_y(3.3,depth-1,x,depth/2-.5,z).intersect(outer)
    housing=housing.union(boss)
    housing=housing.cut(cyl_y(1.4,48,x,24,z))
    housing=housing.cut(cyl_y(2.7,4,x,depth/2+.2,z))
    hexnut=cq.Workplane('XZ',origin=(x,-depth/2+2.5,z)).polygon(6,P['nut_af']/math.cos(math.pi/6)).extrude(3)
    housing=housing.cut(hexnut)

# Universal seating ledges: foam and reusable ties hold modules; no invented PCB hole pattern.
# Feather rear bed, body y=-14.6, board envelope y=-12.4..-5.2.
for x in [-12.3,12.3]:
    housing=housing.union(box(1.5,3.2,53,x,-13.5,134.3))
housing=housing.union(box(25,3.2,1.5,0,-13.5,133))
# Battery tray 30.6 x 39 with clearance for a 29 x 36 x 4.75 cell.
for x in [-15.4,15.4]:housing=housing.union(box(1.2,5,39,x,-12.1,81))
for z in [80,120]:housing=housing.union(box(31.8,4.5,1.3,0,-12.35,z))
# Tie slots on rear for insulated straps (not over battery edges).
for x in [-12,12]:
    for z in [89,110,145,174]:housing=housing.cut(box(4,7,1.8,x,-15,z))
# Front slide-pot cradle, open for a 45 x 9.5 mm component; trim pads to measured depth.
for x in [-6.6,6.6]:housing=housing.union(box(2,6,47,x,11.8,121.5))
for z in [120,169.5]:housing=housing.union(box(15.2,5.8,1.6,0,11.9,z))
# Speaker frame lip and mount space: 30 x 20 x 5 mm at z=80..110.
for x in [-10.8,10.8]:housing=housing.union(box(1.6,3,32,x,13.6,79))
for z in [78,110.5]:housing=housing.union(box(23,3,1.5,0,13.6,z))
# Reference button cradle, 6x6 tact switch on a small carrier.
for x in [-5.5,5.5]:housing=housing.union(box(1.6,5,8,x,12.5,112))
# Top tact-switch shelf, relieved for two wires; adjust stack with thin shims.
housing=housing.union(box(15,12,2,0,9,177.5))
housing=housing.cut(box(3,4,3,0,3,177))

# Positive plunger travel stop: 0.6 mm nominal travel, adjust after switch measurement.
stop_ring=cq.Workplane('XY').center(0,7).circle(7).circle(4.4).extrude(1.5).translate((0,0,183.8))
housing=housing.union(stop_ring).union(box(14,5,1.5,0,13,183.8))
housing=housing.cut(cq.Workplane('XY').center(0,7).circle(4.4).extrude(1.7).translate((0,0,183.7)))
# Open rear of travel stop also admits the shaft during lateral assembly.
housing=housing.cut(box(8.8,7.2,1.7,0,3.5,183.7))
front=housing.intersect(box(100,50,230,0,25.1,-2))
rear=housing.intersect(box(100,50,230,0,-25.1,-2))
# Rear roof tongue closes an open guide slot after the captive plunger is inserted sideways.
# This avoids trapping the one-piece thumb pad/flange in an unassemblable closed guide.
front=front.cut(box(14.4,8.2,3.0,0,4.0,187.4))
guide_tongue=box(14.0,9.5,2.4,0,3.25,187.6)
guide_tongue=guide_tongue.cut(cq.Workplane('XY').center(0,7).circle(4.3).extrude(4).translate((0,0,187)))
rear=rear.union(guide_tongue)
# Seven raised tactile index ticks beside the slide, no claim of mechanical detents.
for i in range(7):
    front=front.union(box(4 if i!=3 else 6,1.1,1,10.5,17.3,130+5*i))

# Captive plunger: flange below roof, guide shaft above, thumb pad at the top.
plunger=cq.Workplane('XY').center(0,7).circle(4).extrude(17.9).translate((0,0,184.1))
plunger=plunger.union(cq.Workplane('XY').center(0,7).circle(5.4).extrude(1.4).translate((0,0,185.9)))
plunger=plunger.union(rr(22,18,5,5,202).translate((0,7,0)))
# Reference button cap, retained by inner flange.
ref=cyl_y(3,7,0,20,116).union(cyl_y(3.8,1.2,0,14.5,116))
# Slide knob is a visual/fit prototype using a 2.4 x 5.4 socket; use OEM knob until measured.
knob=box(12,6.5,10,0,21.25,140).edges('|Y').fillet(2)
knob=knob.cut(box(2.4,6,5.4,0,18,142.3))
for z in [142,145,148]:knob=knob.union(box(9,.7,.8,0,24.75,z))
# Soft contact shoe sticks to the flat nose with thin double-sided adhesive.
shoe=rr(32,26,1,3.5,-1).cut(rr(24,17,2,1.2,-1.5))
# Sensor retaining frame sits above module, held with two small adhesive foam pads.
retainer=rr(27.1,20.1,1.2,1.3,6.0).cut(rr(22,15,2,1,5.7))
# Solid grip model for a cheap first ergonomics print, deliberately not used for electronics.
mock=outer.union(rest).union(plunger).union(box(12,4,10,0,18,140)).union(knob)

parts={'01_front_shell':front,'02_rear_shell':rear,'03_measure_plunger':plunger,
       '04_reference_button':ref,'05_slider_knob_fit_only':knob,'06_contact_gasket_TPU':shoe,
       '07_sensor_retainer':retainer}
orient={
 '01_front_shell':lambda q:q.rotate((0,0,0),(1,0,0),90),
 '02_rear_shell':lambda q:q.rotate((0,0,0),(1,0,0),-90),
 '03_measure_plunger':lambda q:q.rotate((0,0,0),(1,0,0),180),
 '04_reference_button':lambda q:q.rotate((0,0,0),(1,0,0),90),
 '05_slider_knob_fit_only':lambda q:q.rotate((0,0,0),(1,0,0),90)}
assert len(mock.solids().vals())==1, 'Grip mock must be one connected solid'
report={}
assembly=cq.Assembly(name='Color_Pipette_P1')
colors={'01_front_shell':(0.86,.89,.88),'02_rear_shell':(.68,.74,.72),'03_measure_plunger':(.08,.36,.30),
 '04_reference_button':(.08,.36,.30),'05_slider_knob_fit_only':(.16,.20,.23),'06_contact_gasket_TPU':(.08,.09,.10),'07_sensor_retainer':(.2,.2,.2)}
for name,q in parts.items():
    q=q.clean();shape=q.val();b=shape.BoundingBox()
    assert shape.isValid(),name+' invalid'
    assert len(q.solids().vals())==1,(name,'disconnected solids',len(q.solids().vals()))
    assert all(sh.Closed() for sh in shape.Shells()),name+' open shell'
    printed=normalize(orient.get(name,lambda q:q)(q))
    cq.exporters.export(printed,str(OUT/'STL'/f'{name}.stl'),tolerance=.05,angularTolerance=.1)
    cq.exporters.export(q,str(OUT/'STEP'/f'{name}.step'))
    cq.exporters.export(q,str(OUT/'preview_mesh'/f'{name}.stl'),tolerance=.08,angularTolerance=.15)
    assembly.add(q,name=name,color=cq.Color(*colors[name]))
    mesh_vertices,_=printed.val().tessellate(.05,.1)
    mesh_extent=[round(max(getattr(v,k) for v in mesh_vertices)-min(getattr(v,k) for v in mesh_vertices),3) for k in ['x','y','z']]
    report[name]={'valid':True,'solid_count':1,'closed':True,'volume_mm3':round(shape.Volume(),1),
       'bbox_mm':[round(b.xlen,2),round(b.ylen,2),round(b.zlen,2)],'print_bbox_mm':mesh_extent}
# Lightweight electronics fit envelopes, named and visually distinct from manufactured parts.
envelopes={
 'sensor_TCS34725_27x20':box(27,20,1.6,0,0,3.8),
 'feather_52p3x22p7x7p2':box(22.7,7.2,52.3,0,-8.8,135.3),
 'battery_29x36x4p75':box(29,4.75,36,0,-10.7,82.5),
 'speaker_30x20x5':box(20,5,30,0,11,80),
 'amplifier_bare_board':box(19.4,3,17.8,0,-1.5,91),
 'slide_pot_keepout':box(9.5,14,45,0,4,122.5),
 'top_tact_switch_6x6':box(6,6,4.3,0,7,179.5)}
for name,q in envelopes.items():
    cq.exporters.export(q,str(OUT/'preview_mesh'/f'{name}.stl'))
    # Envelope collision checks inform fit adjustments; full connectors/wires are not included.
    report[name]={'shell_overlap_mm3':round(q.intersect(front.union(rear)).val().Volume(),4)}
assembly.save(str(OUT/'STEP'/'ColorPipette_P1_assembly.step'))
cq.exporters.export(normalize(mock.rotate((0,0,0),(1,0,0),90)),str(OUT/'STL'/'00_SOLID_grip_check_NOT_enclosure.stl'),tolerance=.08)
(OUT/'validation.json').write_text(json.dumps(report,indent=2))
print(json.dumps(report,indent=2),flush=True)
