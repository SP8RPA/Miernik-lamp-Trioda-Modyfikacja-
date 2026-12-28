from xml.etree import ElementTree as E
from zipfile import ZipFile
from PIL import Image,ImageDraw
from scipy import ndimage as nd
import numpy as np
def top(sign=False):
 m=E.fromstring(ZipFile('AVT5229_CYD_AMS_v9.3mf').read('3D/3dmodel.model')).find('.//{*}object[@id="2"]')
 v=np.array([[float(e.get(k)) for k in 'xyz'] for e in m.iterfind('.//{*}vertex')])
 ts=np.array([[int(e.get(k)) for k in ['v1','v2','v3']] for e in m.iterfind('.//{*}triangle')])
 a=v[ts]
 if sign=="all":return a[(a[:,:,2]==3).all(1)][:,:,:2]
 if sign:return a[(a[:,:,1]<14).all(1)&(a[:,:,2]==3).all(1)][:,:,:2]
 return a[(a[:,:,1]>119).all(1)&(a[:,:,2]==3).all(1)][:,:,:2]
if __name__=='__main__':
 t=top()
 print(t.min((0,1)),t.max((0,1)))
 im=Image.new('L',(4000,480));draw=ImageDraw.Draw(im)
 for tri in t:draw.polygon([(round((x-45)*40),round((131-y)*40)) for x,y in tri],fill=255)
 a=np.array(im)>0
 for rad in [0,.21,.4]:
  b=nd.distance_transform_edt(a)>40*rad
  print(rad,nd.label(b)[1])
 im.resize((1000,120),Image.Resampling.LANCZOS).save('/tmp/label5.png')
 t=top(True)
 print('SP8RPA',t.min((0,1)),t.max((0,1)))
 im=Image.new('L',(1500,440));draw=ImageDraw.Draw(im)
 for tri in t:draw.polygon([(round((x-150)*40),round((13-y)*40)) for x,y in tri],fill=255)
 a=np.array(im)>0
 for rad in [0,.21]:
  b=nd.distance_transform_edt(a)>40*rad
  print(rad,nd.label(b)[1])
  assert nd.label(b)[1]==6
 im.resize((750,220),Image.Resampling.LANCZOS).save('/tmp/call6.png')
