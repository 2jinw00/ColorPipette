"""Render actual CAD exports. Run: blender -b -t 4 -P render_model.py"""
import bpy, math
from pathlib import Path
from mathutils import Vector
ROOT=Path(__file__).parent
bpy.ops.object.select_all(action='SELECT');bpy.ops.object.delete(use_global=False)
scene=bpy.context.scene
scene.render.engine='CYCLES';scene.cycles.samples=64
scene.cycles.use_denoising=False
scene.render.resolution_x=1000;scene.render.resolution_y=1300
scene.render.resolution_percentage=100
scene.world.color=(.45,.45,.45)
scene.view_settings.view_transform='AgX'
scene.render.image_settings.file_format='PNG'
scene.render.film_transparent=True
def material(name,col,rough=.4):
 m=bpy.data.materials.new(name);m.diffuse_color=(*col,1);m.use_nodes=True
 p=m.node_tree.nodes.get('Principled BSDF');p.inputs['Base Color'].default_value=(*col,1);p.inputs['Roughness'].default_value=rough
 return m
colors={'01':(.82,.86,.83),'02':(.58,.68,.64),'03':(.025,.3,.22),'04':(.025,.3,.22),'05':(.07,.1,.12),'06':(.045,.05,.055),'07':(.14,.17,.17)}
objects={}
for path in sorted((ROOT/'preview_mesh').glob('*.stl')):
 bpy.ops.wm.stl_import(filepath=str(path));o=bpy.context.object;o.name=path.stem
 if path.name[:2] in colors:
  c=colors[path.name[:2]]
 else:c=(.12,.35,.26) if 'battery' not in path.name else (.65,.67,.69)
 o.data.materials.append(material(path.stem,c))
 # Mesh coordinates are millimetres; consistent scale keeps model/data exact.
 o.scale=(.01,.01,.01)
 objects[path.stem]=o
for name,o in objects.items():
 if not name[:2].isdigit():o.hide_render=True
# Colors are paint/decal on the seven CAD index marks, not extra printed geometry.
rainbow=[(.8,.03,.035),(1,.22,.015),(1,.68,.02),(.04,.48,.12),(.015,.28,.82),(.13,.08,.45),(.55,.08,.68)]
marks=[]
for i,c in enumerate(rainbow):
 bpy.ops.mesh.primitive_cube_add(size=1,location=(.105,.1786,(130.5+5*i)*.01))
 o=bpy.context.object;o.name='Applied_color_mark_'+str(i+1);o.dimensions=((.06 if i==3 else .04),.001,.009)
 o.data.materials.append(material(o.name,c));marks.append(o)
def aim(o,target):o.rotation_euler=(Vector(target)-o.location).to_track_quat('-Z','Y').to_euler()
bpy.ops.object.camera_add(location=(3.3,6.6,3.5));camera=bpy.context.object
camera.data.type='ORTHO';camera.data.ortho_scale=2.5;aim(camera,(0,0,1.04));scene.camera=camera
for name,loc,power,size in [('Key',(1,4,5),450,4),('Fill',(-4,1,2),250,3),('Rim',(2,-3,4),500,3)]:
 bpy.ops.object.light_add(type='AREA',location=loc);l=bpy.context.object;l.name=name;l.data.energy=power;l.data.shape='DISK';l.data.size=size;aim(l,(0,0,1))
scene.render.filepath=str(ROOT/'assembled_render.png');bpy.ops.render.render(write_still=True)
# Rear three-quarter view exposes the pipette finger rest and USB opening.
camera.location=(4,-7,3.5);aim(camera,(0,0,1.04))
scene.render.filepath=str(ROOT/'rear_render.png');bpy.ops.render.render(write_still=True)
# Open two shells sideways; module blocks preserve assembly positions.
objects['01_front_shell'].location.x=-.58
objects['02_rear_shell'].location.x=.58
objects['03_measure_plunger'].location.z=.14
objects['04_reference_button'].location.x=-.58
objects['05_slider_knob_fit_only'].location.x=-.58
objects['06_contact_gasket_TPU'].location.z=-.10
objects['07_sensor_retainer'].location.z=.11
for o in marks:o.location.x-=.58
for name,o in objects.items():
 if not name[:2].isdigit():o.hide_render=False
camera.location=(3,7,3.0);camera.data.ortho_scale=2.7;aim(camera,(0,0,1.02))
scene.render.filepath=str(ROOT/'exploded_render.png');bpy.ops.render.render(write_still=True)
