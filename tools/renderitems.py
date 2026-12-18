from PIL import Image
import numpy as np,glob,zipfile,io,json
from pathlib import Path
z=zipfile.ZipFile(glob.glob('/Users/mac/Library/Application Support/ModrinthApp/meta/versions/26.1.2-0.19.3/*.jar')[0])
def tex(n):return Image.open(io.BytesIO(z.read('assets/minecraft/textures/'+n+'.png'))).convert('RGBA')
def model(n):
 d=json.loads(z.read('assets/minecraft/models/'+n+'.json'))
 if 'display' in d and 'gui' in d['display']:return d['display']['gui']
 return model(d['parent'].split(':')[-1])
colors='red orange yellow lime green cyan light_blue blue purple magenta pink white light_gray gray black brown'.split()
woods='cherry oak birch spruce dark_oak mangrove'.split()
N=96
class Render:
 def __init__(self,name):
  self.out=np.zeros((N,N,4),'u1');self.depth=np.full((N,N),-999.)
  gui=model(name);p,a,_=np.radians(gui['rotation'])
  c,s=np.cos(a),np.sin(a);C,S=np.cos(p),np.sin(p)
  self.mat=np.array([[c,0,s],[S*s,C,-S*c],[-C*s,S,C*c]])*gui['scale']
  self.shift=np.array(gui['translation'])
 def face(self,points,im,shade):
  verts=np.array(points)@self.mat.T+self.shift
  verts[:,1]*=-1;verts[:,:2]=(verts[:,:2]+8)*N/16
  start=verts[0];vec=verts[1:]-start
  if abs(np.linalg.det(vec[:,:2]))<.001:return
  yy,xx=np.mgrid[:N,:N]
  u,v=np.linalg.inv(vec[:,:2].T)@np.array([xx+.5-start[0],yy+.5-start[1]]).reshape(2,-1)
  u=u.reshape(N,N);v=v.reshape(N,N)
  d=start[2]+u*vec[0,2]+v*vec[1,2]
  a=np.asarray(im);h,w=a.shape[:2]
  samples=a[(v*h).astype(int).clip(0,h-1),(u*w).astype(int).clip(0,w-1)].copy()
  mask=(u>=0)&(u<=1)&(v>=0)&(v<=1)&(d>self.depth)&(samples[:,:,3]>120)
  samples[:,:,:3]=np.clip(samples[:,:,:3].astype(float)*shade,0,255)
  self.out[mask]=samples[mask];self.depth[mask]=d[mask]
 def box(self,b,top,front,side):
  x,y,z,X,Y,Z=b
  self.face([(x,Y,z),(X,Y,z),(x,Y,Z)],top,1)
  if self.mat[2,2]>0:self.face([(x,Y,Z),(X,Y,Z),(x,y,Z)],front,.88)
  else:self.face([(X,Y,z),(x,Y,z),(X,y,z)],front,.88)
  if self.mat[2,0]<0:self.face([(x,Y,z),(x,Y,Z),(x,y,z)],side,.68)
  else:self.face([(X,Y,Z),(X,Y,z),(X,y,Z)],side,.68)
 def result(self):return Image.fromarray(self.out)
def cube(name):
 r=Render('block/'+name)
 if name=='crafting_table':
  d=json.loads(z.read('assets/minecraft/models/block/crafting_table.json'))['textures']
  t,f,s=[tex(d[k].split(':')[-1]) for k in ['up','north','east']]
 else:t=f=s=tex('block/'+name)
 r.box((-8,-8,-8,8,8,8),t,f,s);return r.result()
def chest(name):
 r=Render('item/chest');a=tex('entity/chest/'+name)
 def part(x,y,w,h):return a.crop((x,y,x+w,y+h)).transpose(Image.Transpose.FLIP_TOP_BOTTOM)
 r.box((-7,-8,-7,7,2,7),part(14,19,14,14),part(14,33,14,10),part(0,33,14,10))
 r.box((-7,2,-7,7,6,7),part(28,0,14,14),part(14,14,14,4),part(0,14,14,4))
 r.box((-1,0,7,1,4,8),part(1,0,2,1),part(1,1,2,4),part(0,1,1,4))
 return r.result()
def shulker(color):
 r=Render('item/'+color+'_shulker_box');a=tex('entity/shulker/shulker_'+color)
 # The closed shell interlocks at rows 8..11. Composite the two UV strips.
 def wall(x):
  base=Image.new('RGBA',(16,16))
  base.paste(a.crop((x,44,x+16,52)),(0,8))
  base.alpha_composite(a.crop((x,16,x+16,28)))
  assert base.getchannel('A').getextrema()==(255,255)
  return base
 r.box((-8,-8,-8,8,8,8),a.crop((16,0,32,16)),wall(16),wall(0))
 return r.result()
def bed(color):
 r=Render('item/'+color+'_bed');a=tex('entity/bed/'+color)
 # Fit the full two-block bed, including the feet, inside the inventory cell.
 corners=np.array([[x,y,z] for x in [-8,8] for y in [-8,1] for z in [-24,8]])@r.mat.T
 r.mat*=15/np.ptp(corners[:,:2],axis=0).max()
 r.shift=-r.mat@np.array([0,-3.5,-8])
 for x in [-8,5]:
  for z0 in [-24,5]:
   r.box((x,-8,z0,x+3,-5,z0+3),a.crop((56,0,59,3)),a.crop((56,3,59,6)),a.crop((53,3,56,6)))
 for i in range(2):
  y=6+i*22;z0=-24+i*16
  r.box((-8,-5,z0,8,1,z0+16),a.crop((6,y,22,y+16)),a.crop((6,0,22,6)).transpose(Image.Transpose.ROTATE_180),a.crop((22,y,28,y+16)).transpose(Image.Transpose.TRANSPOSE))
 return r.result()
def head():
 r=Render('item/chest');a=tex('entity/player/wide/steve')
 for off,size in [(0,6),(32,6.45)]:
  r.box((-size,-size,-size,size,size,size),a.crop((8+off,0,16+off,8)),a.crop((8+off,8,16+off,16)),a.crop((off,8,8+off,16)))
 return r.result()
icons=[chest('normal'),chest('ender'),cube('crafting_table'),head()]+[cube(w+'_planks') for w in woods]+[bed(c) for c in colors]+[shulker(c) for c in colors]
small=[tex('item/'+n) for n in ('painting','written_book','emerald','cat_spawn_egg','diamond_sword','ender_pearl')]
(Path(__file__).resolve().parents[1]/'home/itemviews.bin').write_bytes(b''.join(im.tobytes() for im in icons+small))
