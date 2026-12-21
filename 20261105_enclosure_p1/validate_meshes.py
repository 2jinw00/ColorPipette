"""Check exported STL triangle topology, signed volumes and measured extents."""
from pathlib import Path
import numpy as np, json, struct
ROOT=Path(__file__).parent
report={}
for p in sorted((ROOT/'STL').glob('*.stl')):
 raw=p.read_bytes();n=struct.unpack_from('<I',raw,80)[0]
 assert len(raw)==84+50*n, 'Expected binary STL: '+p.name
 dt=np.dtype([('normal','<f4',(3,)),('v','<f4',(3,3)),('attr','<u2')])
 tris=np.frombuffer(raw,dt,offset=84,count=n)['v'].astype(float)
 verts,inv=np.unique(np.round(tris.reshape(-1,3),5),axis=0,return_inverse=True)
 faces=inv.reshape(-1,3)
 edges=np.concatenate([faces[:,[0,1]],faces[:,[1,2]],faces[:,[2,0]]])
 _,counts=np.unique(np.sort(edges,axis=1),axis=0,return_counts=True)
 vol=np.einsum('ij,ij->i',tris[:,0],np.cross(tris[:,1],tris[:,2])).sum()/6
 areas=np.linalg.norm(np.cross(tris[:,1]-tris[:,0],tris[:,2]-tris[:,0]),axis=1)/2
 bad=int((counts!=2).sum());deg=int((areas<1e-10).sum())
 report[p.name]={'triangles':n,'watertight_edges':bad==0,'nonmanifold_or_boundary_edges':bad,
   'degenerate_triangles':deg,'positive_volume':bool(vol>0),'volume_mm3':round(float(vol),2),
   'stl_bbox_mm':np.round(np.ptp(verts,axis=0),3).tolist(),
   'minimum_coordinate_mm':np.round(verts.min(axis=0),3).tolist()}
 assert bad==0 and deg==0 and vol>0,(p.name,report[p.name])
(ROOT/'mesh_validation.json').write_text(json.dumps(report,indent=2))
print(json.dumps(report,indent=2))
