"""Build the terrain using the existing MineNX atlas. Preserve indoor meshes."""
from pathlib import Path
import math
import struct
import numpy as np

directory = Path(__file__).resolve().parents[1] / "home"
prefix = (directory / "wildmesh.bin").read_bytes()[:888*56]
vs = [prefix[i:i+56] for i in range(0,len(prefix),56)]
hdr = (directory / "wildmesh.h").read_text().split("#define TAIGA")[0].strip().splitlines()
def start(s):global name,first;name=s;first=len(vs)
def end():hdr.append(f'#define {name} {first},{len(vs)-first}')
def face(p,t,shade=1,w=1,h=1):
 r=(368+16*t,0,16,16) if isinstance(t,int) else t
 for i in (0,1,2,0,2,3):
  x,y,z=p[i];u,v=[(0,0),(w,0),(w,h),(0,h)][i]
  l=int(shade*112)
  vs.append(struct.pack('<13fI',x,y,z,u,v,r[0],1984+r[1],r[2],r[3],1,0,0,1,int(l*.68)+(int(l*.53)<<24)))
def box(x,y,z,w,h,d,t,top=None,scale=1):
 X=x+w;Y=y+h;Z=z+d
 for i,(p,sz) in enumerate([([(x,Y,Z),(X,Y,Z),(X,y,Z),(x,y,Z)],w), ([(X,Y,z),(x,Y,z),(x,y,z),(X,y,z)],w), ([(x,Y,z),(x,Y,Z),(x,y,Z),(x,y,z)],d), ([(X,Y,Z),(X,Y,z),(X,y,z),(X,y,Z)],d), ([(x,Y,z),(X,Y,z),(X,Y,Z),(x,Y,Z)],w), ([(x,y,Z),(X,y,Z),(X,y,z),(x,y,z)],w)]):
  if isinstance(t,list):face(p,t[i],[1,.82,.85,.9,1,.72][i])
  elif i not in [1,5]:face(p,top if i==4 and top!=None else t,[.94,.8,.79,.85,1,.65][i],sz*scale,(d if i==4 else h)*scale)

def peaks(snow):
 # Stagger the silhouettes so that the valley stays open above the water.
 for x in range(-42,42):
  height=max(2,round(max(17-abs(x+16)*.96,13-abs(x-11)*.8,
                         19-abs(x-30)*1.12)+1.15*math.sin(x*1.7)))
  cap=max(0,height-11+int(math.sin(x*.9))) if snow else 0
  box(x,0,-51,1,height-cap,6,19 if snow else 13)
  if cap:box(x,height-cap,-51,1,cap,6,8)

def floor_tiles(texture):
 for z in range(-44,-4,2):
  for x in range(-32,32,2):
   face([(x,0,z),(x+2,0,z),(x+2,0,z+2),(x,0,z+2)],texture,1,2,2)

def lamp(x,y,z):
 # Iron frame, amber core and handle, on a 1/16-block grid.
 box(x-.1875,y,z-.1875,.375,.0625,.375,9)
 startLight=len(vs)
 box(x-.1875,y+.0625,z-.1875,.375,.4375,.375,8)
 for i in range(startLight,len(vs)):
  vs[i]=vs[i][:52]+bytes([26,40,163,0])
 box(x-.1875,y+.5,z-.1875,.375,.0625,.375,9)
 box(x-.125,y+.5625,z-.125,.25,.125,.25,9)

def bake(startIndex,lamps):
 # Project elevated surfaces onto a quarter-block light map at build time.
 data=np.frombuffer(b''.join(vs[startIndex:]),dtype='<f4').copy().reshape(-1,6,14)
 shadow=np.zeros((512,512),float)
 for q in data:
  xyz=q[:,:3]
  if np.ptp(xyz[:,1])>.001 or xyz[0,1]<.4:continue
  x,y,z=xyz.min(0);X,_,Z=xyz.max(0)
  a,b,c,d=[int(round((v+64)*4)) for v in (x+y*.6,X+y*.6,z+y*.35,Z+y*.35)]
  shadow[c:d,a:b]=1
 for axis in [0,1]:
  shadow=(np.roll(shadow,1,axis)+2*shadow+np.roll(shadow,-1,axis))*.25
 pts=data[:,:,:3]
 x,y,z=pts.transpose(2,0,1)
 colors=data[:,:,13].copy().view('u1').reshape(-1,6,4)
 floor=y<.15
 shade=shadow[np.rint((z+64)*4).astype(int),np.rint((x+64)*4).astype(int)]
 colors[:,:,3]=(colors[:,:,3]*(1-.86*shade*floor)).astype('u1')
 colors[:,:,0]=(colors[:,:,0]*(1-.15*shade*floor)).astype('u1')
 for u,v,w in lamps:
  glow=110*np.maximum(0,1-np.sqrt((x-u)**2+(y-v)**2+(z-w)**2)/4)**2
  colors[:,:,1]=np.maximum(colors[:,:,1],glow)
 data[:,:,13]=colors.view('<f4')[:,:,0]
 vs[startIndex:]=[v.tobytes() for v in data.reshape(-1,14)]

start("TAIGA")
floor_tiles(8)
peaks(True)
for x,z,h in [(-22,-40,7),(-18,-37,5),(17,-39,7),(21,-41,9),(-13,-43,6),(10,-44,5)]:
 box(x,0,z,1,h,1,9)
 for k in range(3):
  r=2-k
  box(x-r,h-5+k*2,z-r,2*r+1,2,2*r+1,10,8)
for z,x,width in [(-41,-6,5),(-35,-5,5),(-29,-4,5),(-23,-2,5),(-17,0,4),(-11,1,3)]:
 box(x,.006,z,width,.012,6,11)
for x,z,h,r in [(-7,-14,8,2),(8,-17,7,2),(-9,-25,9,2),(-4,-26,5,1),(6,-29,8,2),(10,-32,6,1),(-12,-36,8,2),(1,-39,6,1),(-6,-37,7,2),(15,-40,8,2)]:
 box(x,0,z,1,h,1,9)
 for y,rad in [(h-5,r),(h-3,1),(h-1,0)]:
  box(x-rad,y,z-rad,2*rad+1,1.875,2*rad+1,10)
  box(x-rad,y+1.875,z-rad,2*rad+1,.125,2*rad+1,8)
for x in (-3,3):
 for z in (-19,-17):
  box(x,0,z,1,2,1,9)
box(-3,1,-19,7,.5,3,18)
for x in (-5,-4,4,5):
 height=.5 if x in (-5,5) else 1
 box(x,0,-19,1,height,3,18)
box(-3,2,-19,7,.375,.375,9)
lights=[(-2.5,2,-16.5),(3.5,2,-16.5)]
for pos in lights:lamp(*pos)
# Raised snow banks leave the central stream open.
for x,z,w in [(-14,-33,6),(7,-36,8),(-12,-22,5),(10,-24,7)]:
 box(x,0,z,w,1,4,8)
 box(x+1,1,z,w-2,1,2,8)
bake(first,lights)
end()
start("DESERT")
floor_tiles(12)
peaks(False)
for x,z,w,d,h in [(-20,-32,14,10,2),(5,-35,16,12,3),(-12,-18,7,6,1)]:
 for level in range(h):
  box(x+level,level,z+level,w-2*level,1,d-2*level,12)
for x,z,h in [(-6,-14,2),(5,-19,3),(-14,-25,2),(2,-33,1),(13,-16,2)]:
 box(x,0,z,.875,h,.875,16,17)
# An eroded sandstone arch above the left bank of the dry wash.
for x,width,height in [(-12,3,5),(-9,2,4),(-4,2,4),(-2,2,3)]:
 box(x,0,-23,width,height,3,13,14)
box(-11,4,-23,3,2,3,13,12)
box(-8,5,-23,6,1,3,13,12)
box(-5,4,-23,3,1,3,13,14)
box(-9,6,-23,5,1,2,13,12)
for x,z,w in [(5,-17,4),(8,-19,4),(11,-22,5)]:
 box(x,0,z,w,1,3,13,12)
# Terraced outcrop above the right bank.
for j in range(5):
 box(8+j,3+j,-34+j,11-2*j,1,10-2*j,13,12)
# Wind-carved steps continuing the distant ridge, behind the arch.
for x,w,h in [(-18,10,5),(-8,8,2),(0,9,3),(9,14,6)]:
 for j in range(h):
  width=w-2*j
  if width>0:box(x+j,j,-43+j,width,1,7-j,13,12)
bake(first,[])
end()
start("GROVE")
# Reuse the room atlas cherry leaves for irregular branches over the pond.
atlas=np.fromfile(directory/'wildtex.bin','u1').reshape(64,1024,4)
atlas[16:32,368:384]=np.fromfile(directory/'pixels.bin','u1',count=1024,offset=19*1024).reshape(16,16,4)
atlas.tofile(directory/'wildtex.bin')
for x,y,z in [(-2,4,-10),(-2,4,-11),(-2,3,-11),(2,3,-9),(2,4,-9),(2,3,-10),(2,2,-10),(3,2,-11)]:
 box(x,y,z,1,1,1,(368,16,16,16))
 face([(x,y,z),(x+1,y,z),(x+1,y,z+1),(x,y,z+1)],(368,16,16,16),.64)
for x,z,t in [(-2.5,-7.5,3),(-3.5,-8.5,4),(-4.5,-9.5,3),(-5.5,-10.5,5),(2.5,-7.5,4),(3.5,-8.5,3),(4.5,-9.5,5),(5.5,-10.5,3)]:
 for r in [-.36,.36]:
  face([(x-r,1,z-.36),(x+r,1,z+.36),(x+r,0,z+.36),(x-r,0,z-.36)],t,1.2)
for x,z in [(-1,-8),(1,-9),(-3,-10),(2,-11),(3,-11),(-4,-12),(-3,-13),(4,-14),(-5,-15),(1,-16)]:
 face([(x,-.086,z),(x+1,-.086,z),(x+1,-.086,z+1),(x,-.086,z+1)],7,1.15)
lights=[(-2.5,2,-17.5),(2.5,2,-17.5)]
for x,y,z in lights:
 box(x-.5,y-.5,z-.5,1,.5,1,9)
 lamp(x,y,z)
end()
(directory/"wildmesh.bin").write_bytes(b"".join(vs))
(directory/"wildmesh.h").write_text("\n".join(hdr)+f"\n#define WILD_COUNT {len(vs)}\n")

# Preserve the room's baked light and shade the existing cherry grove independently.
scene=np.fromfile(directory/'scene.bin','<f4').reshape(-1,28)
ids=scene[:,0].view('<i4')
light=np.fromfile(directory/'lighting.bin','u1').reshape(-1,4,4)
mask=(np.arange(len(ids))>=4628)&(ids>=10)&(ids<=19)
xyz=scene[mask,8:].reshape(-1,4,5)[:,:,:3]
x,y,z=xyz.transpose(2,0,1)
kind=ids[mask,None]
canopy=np.zeros((256,256))
for q in xyz[ids[mask]==19]:
 if np.ptp(q[:,1])>.01:continue
 a,h,b=q.min(0);c,_,d=q.max(0)
 u,v,r,t=[round((n+40)*3) for n in (a+.48*h,c+.48*h,b+.3*h,d+.3*h)]
 canopy[r:t,u:v]=1
for axis in (0,1):
 canopy=(np.roll(canopy,1,axis)+2*canopy+np.roll(canopy,-1,axis))*.25
shade=canopy[np.rint((z+40)*3).astype(int),np.rint((x+40)*3).astype(int)]*(y<1.1)
side=np.ptp(x,axis=1,keepdims=True)<.01
top=np.ptp(y,axis=1,keepdims=True)<.01
ambient=np.where(top,85,72)-shade*12
sun=np.where(top,59,np.where(side,15,43))*(1-.83*shade)
# Dappled canopy and a brighter opening down the centre of the pond.
sun=np.where(kind==19,sun*(.83+.22*np.sin(x*2.1+z*1.2+y)),sun)
sun=np.where(kind==17,sun+26*np.exp(-x*x*.42),sun)
warm=np.zeros_like(y)
for u,v,w in lights:
 warm+=135*np.maximum(0,1-np.sqrt((x-u)**2+(y-v)**2+(z-w)**2)/4.5)**2
 warm+= (kind==17)*62*np.exp(-1.3*(x-u)**2-.045*(z-w)**2)
light[mask]=np.stack([ambient,warm,np.zeros_like(y),sun],axis=-1).clip(0,255).astype('u1')
light.tofile(directory/'lighting.bin')
