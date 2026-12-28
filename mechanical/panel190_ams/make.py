from pathlib import Path
from zipfile import ZipFile,ZIP_DEFLATED
import json,subprocess,xml.etree.ElementTree as ET,sys
from collections import Counter
import numpy as np
from PIL import Image,ImageDraw
N='AVT5229_CYD_AMS_v9'
names=['Panel - 192x132x3','Napisy - 0.6 mm']
colors=['#242C36','#FFFFFF']
head='<?xml version="1.0" encoding="UTF-8"?>'
core='http://schemas.microsoft.com/3dmanufacturing/core/2015/02'
model=head+f'<model unit="millimeter" xml:lang="en-US" xmlns="{core}" xmlns:BambuStudio="http://schemas.bambulab.com/package/2021"><metadata name="Application">BambuStudio-02.00.00.95</metadata><metadata name="BambuStudio:3mfVersion">1</metadata><metadata name="Title">AVT5229 CYD AMS v9</metadata><metadata name="Designer">SP8RPA</metadata><resources>'
cfg=head+'<config><object id="3"><metadata key="name" value="AVT5229 CYD AMS v9"/><metadata key="extruder" value="1"/>'
im=Image.new('RGB',(2040,1440),'#E3E9F0');draw=ImageDraw.Draw(im)
vol=0
for j in range(10):
 draw.rounded_rectangle((60+j,60+j,1980-j,1380-j),radius=40-j,fill=(57-j*2,66-j*2,76-j*2))
draw.rounded_rectangle((70,70,1970,1370),radius=30,fill="#E3E9F0")
for i in [1,2]:
 p=Path('/tmp/panel%d.3mf'%i)
 if '--reuse' not in sys.argv:subprocess.run(['openscad','-D','part=%s'%i,'-o',str(p),'panel.scad'],check=True)
 z=ZipFile(p);s=z.read('3D/3dmodel.model').decode().split('<mesh>')[1].split('</mesh>')[0].replace('2.399999','2.400000')
 e=ET.fromstring('<mesh>'+s+'</mesh>')
 v=np.array([[float(a.get(k)) for k in 'xyz'] for a in e.iter('vertex')])
 t=np.array([[int(a.get(k)) for k in ['v1','v2','v3']] for a in e.iter('triangle')])
 edges=Counter((a,b) for tri in t for a,b in zip(tri,np.roll(tri,-1)))
 assert all(n==1 and edges[b,a]==1 for (a,b),n in edges.items())
 a,b,c=v[t].transpose(1,0,2)
 volume=(a*np.cross(b,c)).sum()/6
 print(i,v.min(0),v.max(0),volume)
 vol+=volume
 if i==1:
  assert np.allclose(v.max(0),[192,132,3]) and len(v)-len(edges)//2+len(t)==-22
  for x,y,r in [(24+24*j,110.5,6.1) for j in range(7)]+[(x,y,1.7) for x in [46.82,150.93] for y in [19.86,73.14]]:
   assert np.sum(abs(np.hypot(v[:,0]-x,v[:,1]-y)-r)<.001)==256
 else:assert np.allclose(v[:,2].min(),2.4) and v[:,2].max()==3
 for tri in v[t][np.all(v[t][:,:,2]==3,axis=1)]:
  draw.polygon([(round(x*10+60),round(1380-y*10)) for x,y,_ in tri],fill=colors[i-1])
 model+=f'<object id="{i}" type="model" name="{names[i-1]}"><mesh>'+s+'</mesh></object>'
 cfg+=f'<part id="{i}" subtype="normal_part"><metadata key="name" value="{names[i-1]}"/><metadata key="extruder" value="{i}"/><metadata key="matrix" value="1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1"/><mesh_stat face_count="{len(t)}" edges_fixed="0" degenerate_facets="0" facets_removed="0" facets_reversed="0" backwards_edges="0"/></part>'
def area(r):return 184*124+2*(184+124)*r+32*np.sin(np.pi/32)*r*r
profile=[(0.4+0.4*np.sin(a),3.6+0.4*np.cos(a)) for a in np.linspace(-np.pi/2,0,7)]+[(2+np.sin(a),3+np.cos(a)) for a in np.linspace(0,np.pi/2,10)]
blank=sum((h-z)*(area(r)+4*area((r+s)/2)+area(s))/6 for (z,r),(h,s) in zip(profile,profile[1:]))
assert abs(vol-3*(blank/3-85.2*56.8-(4*(85.2+56.8)+32/3)/3-64*np.sin(np.pi/64)*(7*6.1**2+4*1.7**2)))<0.1

for j in range(20):
 draw.rectangle((574+j,611+j,1466-j,1219-j),outline=('#56606b' if j<19 else '#141920'),width=1)
im.resize((1530,1080),Image.Resampling.LANCZOS).save(N+'.png')
model+='<object id="3" type="model" name="AVT5229 CYD AMS"><components><component objectid="1"/><component objectid="2"/></components></object></resources><build><item objectid="3" transform="1 0 0 0 1 0 0 0 1 32 42 0" printable="1"/></build></model>'
cfg+='</object><plate><metadata key="plater_id" value="1"/><metadata key="plater_name" value="AVT5229"/><metadata key="locked" value="false"/><model_instance><metadata key="object_id" value="3"/><metadata key="instance_id" value="0"/><metadata key="identify_id" value="1"/></model_instance></plate></config>'
params={'printer_model':'Bambu Lab P1S','printer_settings_id':'Bambu Lab P1S 0.4 nozzle','printer_variant':'0.4','nozzle_diameter':['0.4'],'print_settings_id':'0.20mm Standard @BBL X1C','printable_area':['0x0','256x0','256x256','0x256'],'printable_height':'256','filament_colour':colors,'default_filament_colour':colors,'filament_type':['PETG']*2,'filament_settings_id':['Generic PETG @BBL X1C']*2,'filament_diameter':['1.75']*2,'layer_height':'0.2','initial_layer_print_height':'0.2','wall_loops':'4','sparse_infill_density':'25%','enable_support':'0','enable_prime_tower':'1','prime_tower_width':'35','wipe_tower_x':['181'],'wipe_tower_y':['201'],'flush_volumes_matrix':['0','750','350','0'],'flush_volumes_vector':['140']*4,'flush_multiplier':'1','from':'project','version':'02.00.00.95'}
with ZipFile(N+'.3mf','w',ZIP_DEFLATED) as z:
 z.writestr('[Content_Types].xml',head+'<Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types"><Default Extension="rels" ContentType="application/vnd.openxmlformats-package.relationships+xml"/><Default Extension="model" ContentType="application/vnd.ms-package.3dmanufacturing-3dmodel+xml"/><Default Extension="png" ContentType="image/png"/><Default Extension="config" ContentType="application/octet-stream"/></Types>')
 z.writestr('_rels/.rels',head+'<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships"><Relationship Target="/3D/3dmodel.model" Id="rel0" Type="http://schemas.microsoft.com/3dmanufacturing/2013/01/3dmodel"/><Relationship Target="/Metadata/thumbnail.png" Id="rel1" Type="http://schemas.openxmlformats.org/package/2006/relationships/metadata/thumbnail"/></Relationships>')
 z.writestr('3D/3dmodel.model',model);z.writestr('Metadata/model_settings.config',cfg);z.writestr('Metadata/project_settings.config',json.dumps(params,indent=2));z.write(N+'.png','Metadata/thumbnail.png')
with ZipFile(N+'.3mf') as z:
 assert z.testzip()==None
 for k in z.namelist():
  if not k.endswith('png') and not k.endswith('project_settings.config'):ET.fromstring(z.read(k))
