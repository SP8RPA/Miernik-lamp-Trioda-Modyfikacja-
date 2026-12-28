import cadquery as cq
from pathlib import Path
import math,sys,subprocess
from zipfile import ZipFile,ZIP_DEFLATED
import xml.etree.ElementTree as ET
import json
from collections import Counter
import numpy as np
from reportlab.pdfgen.canvas import Canvas
from reportlab.lib.units import mm
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.lib.colors import HexColor as C
for f,s in [('b','-Bold'),('r','')]:
 pdfmetrics.registerFont(TTFont(f,'/usr/share/fonts/truetype/dejavu/DejaVuSans'+s+'.ttf'))
W,H=153.8,53.7
cx=114.8
cutx,cuty=54.4,28.9
hole=4.4
outer=[(0,0),(2.15,-23),(5.15,-26.85),(148.65,-26.85),(152.15,-23),(153.8,0),(152.15,23),(148.65,26.85),(5.15,26.85),(2.15,23)]
inner=[(2.4,0),(4.88,-24.4),(148.9,-24.4),(151.4,0),(148.9,24.4),(4.88,24.4)]
def inset(poly,gap):
 points=np.array(poly,float)
 lines=np.roll(points,-1,axis=0)-points
 normals=lines[:,::-1]*[-1,1]
 normals/=np.linalg.norm(normals,axis=1)[:,None]
 c=(normals*points).sum(axis=1)+gap
 return [tuple(np.linalg.solve(normals[[i-1,i]],c[[i-1,i]])) for i in range(len(points))]
outer=inset(outer,.2)
inner=inset(inner,.2)
cx=max(x for x,y in outer)-39
slots=[(min(x for x,y in outer)+16+i*6,0) for i in range(10)]
def prism(poly,t,z=0):return cq.Workplane('XY',origin=(0,0,z)).polyline(poly).close().extrude(t)
def cut(obj,h,x):
 body=cq.Workplane('XY',origin=(x,0,-1)).rect(cutx,cuty).extrude(h+2).edges('|Z').fillet(.6)
 screws=cq.Workplane('XY',origin=(x,0,-1)).pushPoints([(0,20),(0,-20)]).circle(hole/2).extrude(h+2)
 return obj.cut(body).cut(screws)
def export(obj,name):
 sh=obj.val()
 assert sh.isValid() and len(sh.Solids())==1
 v,t=sh.tessellate(.008,.08)
 xyz=[];idx={};faces=[]
 for q in t:
  f=[]
  for j in q:
   a=tuple(round(k,6) for k in v[j].toTuple())
   if a not in idx:idx[a]=len(xyz);xyz.append(a)
   f.append(idx[a])
  faces.append(f)
 edges=Counter((a,b) for a,b,c in faces for a,b in [(a,b),(b,c),(c,a)])
 assert all(k==1 and edges[b,a]==1 for (a,b),k in edges.items())
 assert len(xyz)-len(edges)//2+len(faces)==(-4 if name.startswith('Przymiar') else -4-2*len(slots))
 print(name,np.ptp(xyz,axis=0),sh.Volume(),len(faces))
 cq.exporters.export(obj,name+'.step')
 sh.exportStl(name+'.stl',tolerance=.008,angularTolerance=.08)
 head='<?xml version="1.0" encoding="UTF-8"?>'
 model=head+'<model unit="millimeter" xml:lang="en-US" xmlns="http://schemas.microsoft.com/3dmanufacturing/core/2015/02"><resources><object id="1" type="model" name="'+name+'"><mesh><vertices>'
 model+=''.join(f'<vertex x="{x}" y="{y}" z="{z}"/>' for x,y,z in xyz)
 model+='</vertices><triangles>'+''.join(f'<triangle v1="{a}" v2="{b}" v3="{c}"/>' for a,b,c in faces)
 model+='</triangles></mesh></object></resources><build><item objectid="1" transform="1 0 0 0 1 0 0 0 1 %s 128 0"/></build></model>'%(128-(max(a[0] for a in xyz)+min(a[0] for a in xyz))/2)
 ET.fromstring(model)
 with ZipFile(name+'.3mf','w',ZIP_DEFLATED) as z:
  z.writestr('[Content_Types].xml',head+'<Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types"><Default Extension="rels" ContentType="application/vnd.openxmlformats-package.relationships+xml"/><Default Extension="model" ContentType="application/vnd.ms-package.3dmanufacturing-3dmodel+xml"/></Types>')
  z.writestr('_rels/.rels',head+'<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships"><Relationship Target="/3D/3dmodel.model" Id="rel0" Type="http://schemas.microsoft.com/3dmanufacturing/2013/01/3dmodel"/></Relationships>')
  z.writestr('3D/3dmodel.model',model)
def template(step):
 c=Canvas("Szablon_IEC_v3.pdf",pagesize=(210*mm,297*mm));c.scale(mm,mm)
 def text(x,y,s,size=3.5,b='b'):
  c.setFont(b,size);c.drawCentredString(x,y,s)
 def contour(poly):
  p=c.beginPath();p.moveTo(*poly[0])
  for x,y in poly[1:]:p.lineTo(x,y)
  p.close();c.drawPath(p)
 c.setLineWidth(.2)
 text(105,276,'Panel IEC v3   /   szablon 1:1',6)
 text(105,264,'Drukuj na A4 w skali 100% bez dopasowania do strony.')
 text(105,253,'Odcinek kontrolny 100 mm')
 c.line(55,248,155,248)
 for x in (55,155):c.line(x,246,x,250)
 text(105,226,'Widok od strony wtyczki    •    wymiary w mm')
 c.saveState();c.translate(28.1,188)
 contour(outer)
 c.setDash(1,1);c.setStrokeColor(C('#427793'));c.setLineWidth(.15)
 contour(step)
 c.setStrokeColor(C('#ab431e'))
 contour([(cx+x,y) for x,y in [(-29,-9),(-26,-15),(0,-24.5),(26,-15),(29,-9),(29,9),(26,15),(0,24.5),(-26,15),(-29,9)]])
 c.setDash();c.setStrokeColor(C('#141414'));c.setLineWidth(.23)
 c.roundRect(cx-cutx/2,-cuty/2,cutx,cuty,.6)
 for y in (20,-20):
  c.circle(cx,y,hole/2);c.line(cx-3,y,cx+3,y);c.line(cx,y-3,cx,y+3)
 text(cx,1,'54,4 × 28,9',4);text(cx,-5,'R0,6',3)
 for x,y in slots:c.roundRect(x-1.5,-15,3,30,1.5)
 text(43,-20,'10 × 3 × 30 mm   /   rozstaw 6 mm',2.8)
 c.restoreState()
 text(105,144,'Niebieski obrys oznacza stopień. Rdzawy obrys pokazuje przybliżony kołnierz.',3.35,'r')
 text(105,129,'Oś gniazda 39 mm od prawej krawędzi, w połowie wysokości panelu.')
 text(105,119,'Dwa otwory Ø4,4 w rozstawie 40 mm. Sprawdź średnicę na gnieździe.')
 text(105,109,'Okno przyjęto z luzem 0,2 mm na stronę względem 54 × 28,5 mm.',3.5,'r')
 text(105,98,'Przyłóż gniazdo bez zasilania i sprawdź położenie kołnierza względem obudowy.',3.4,'r')
 text(105,80,'Rant 1,8 mm   •   Środek 6 mm   •   Stopień wewnętrzny 148,6 × 48,4 mm')
 text(105,70,'Oba obrysy pomniejszone o 0,2 mm na stronę. Wymiary po zaokrągleniu.',3.4,'r')
 text(105,59,'Obrys zewnętrzny 153,4 × 53,3 mm. Pierwsza oś szczeliny 16 mm od lewej.',3.4,'r')
 text(105,24,'SP8RPA    /    AVT5229 PRO    •    IEC',3)
 c.save()
if __name__=='__main__':
 export(cut(cq.Workplane('XY').rect(68,53.3).extrude(1.6),1.6,0),'Przymiar_IEC')
 edge,total=1.8,6
 step=prism(inner,total-edge,edge)
 step=step.edges('|Z').filter(lambda e:abs(e.Center().y)>20).fillet(1.5)
 face=step.faces('>Z').val()
 ring=face.outerWire().sample(0.01)[0]
 template([(p.x,p.y) for p in ring])
 panel=cut(prism(outer,edge).union(step),total,cx)
 base=panel.val().Volume()
 vents=cq.Workplane('XY',origin=(0,0,-1)).pushPoints(slots).slot2D(30,3,90).extrude(total+2)
 panel=panel.cut(vents)
 assert abs(base-panel.val().Volume()-len(slots)*(27*3+math.pi*1.5**2)*total)<1e-4
 export(panel,'Panel_IEC_v3')
 assert np.allclose(np.ptp(outer,axis=0),[153.4,53.3],atol=.003)
 assert np.allclose(np.ptp(inner,axis=0),[148.6,48.4],atol=.003)
 assert abs(cq.importers.importStep("Panel_IEC_v3.step").val().BoundingBox().zlen-6)<1e-5
 print(np.ptp(inner,axis=0),cx)
