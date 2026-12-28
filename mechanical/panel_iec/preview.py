from iec import *
z=ZipFile('Panel_IEC_v3.3mf')
m=ET.fromstring(z.read('3D/3dmodel.model'))
verts=np.array([[float(a.get(k)) for k in 'xyz'] for a in m.iterfind('.//{*}vertex')])
tri=np.array([[int(a.get(k)) for k in ['v1','v2','v3']] for a in m.iterfind('.//{*}triangle')])
c=Canvas('/tmp/IEC.pdf',pagesize=(990,790))
c.setFillColor(C('#e8eff3'));c.rect(0,0,990,790,fill=1,stroke=0)
for back,ht in [(False,574),(True,190)]:
 c.setFillColor(C('#163147'));c.setFont('b',22);c.drawString(55,ht+154,'02    Od wnętrza obudowy' if back else '01    Od strony wtyczki')
 c.setFont('r',18);c.drawRightString(934,ht+154,'Środek 6 mm   /   Krawędź 1,8 mm' if back else '153,4 × 53,3 mm')
 v=verts-[76.9,0,3]
 if not back:v[:,1:]*=-1
 v[:,0]*=1 if not back else -1
 if back:v[:,1]*=-1
 X=v[:,0]+.26*v[:,2];Y=.85*v[:,1]+.5*v[:,2]
 for idx in sorted(tri,key=lambda t:(v[t,2].mean(),-v[t,1].mean())):
  a,b,d=v[idx];n=np.cross(b-a,d-a);n/=np.linalg.norm(n)
  if np.dot(n,[-.26,-.5/.85,1])<1e-6:continue
  color=np.array([65,87,105]) if abs(n[2])>.99 else np.array([34,48,62])+12*n[0]+7*n[1]
  if back and np.min(v[idx,2])>=2.99: color+=18
  c.setFillColorRGB(*(color/255));c.setStrokeColorRGB(*(color/255));c.setLineWidth(.3)
  p=c.beginPath()
  for i,t in enumerate(idx):(p.moveTo if i==0 else p.lineTo)(495+5.66*X[t],ht+5.66*Y[t])
  p.close();c.drawPath(p,fill=1,stroke=1)
c.save()
subprocess.run('pdftoppm -scale-to 1600 -singlefile -png /tmp/IEC.pdf Panel_IEC_v3'.split(),check=True)
