"""Build the terrain using the existing MineNX atlas. Preserve indoor meshes."""
from pathlib import Path
import math
import struct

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

def ridge(z, depth, base, amplitude, texture, top, phase):
 for x in range(-36,36,3):
  height=base+round(amplitude*(.6*math.sin(x*.12+phase)+.4*math.cos(x*.22+phase)))
  box(x,0,z,3,max(1,height),depth,texture,top)

start("TAIGA")
box(-40,-1,-55,80,1,51,8)
ridge(-53,7,7,4,19,8,0)
ridge(-46,5,4,2,19,8,.8)
for z,x,width in [(-41,-6,5),(-35,-5,5),(-29,-4,5),(-23,-2,5),(-17,0,4),(-11,1,3)]:
 box(x,.006,z,width,.012,6,11)
for x,z,h,r in [(-7,-14,8,2),(8,-17,7,2),(-9,-25,9,2),(-4,-26,5,1),(6,-29,8,2),(10,-32,6,1),(-12,-36,8,2),(1,-39,6,1),(-6,-37,7,2),(15,-40,8,2)]:
 box(x,0,z,1,h,1,9)
 for y,rad in [(h-5,r),(h-3,1),(h-1,0)]:
  box(x-rad,y,z-rad,2*rad+1,1.875,2*rad+1,10,8)
for x in (-3,3):
 for z in (-19,-17):
  box(x,0,z,1,2,1,9)
box(-3,1,-19,7,.5,3,18)
for x in (-5,-4,4,5):
 height=.5 if x in (-5,5) else 1
 box(x,0,-19,1,height,3,18)
box(-3,2,-19,7,.375,.375,9)
end()
start("DESERT")
box(-40,-1,-55,80,1,51,12)
ridge(-53,8,6,4,13,12,.6)
ridge(-45,7,3,2,12,12,1.8)
for x,z,w,d,h in [(-20,-32,14,10,2),(5,-35,16,12,3),(-12,-18,7,6,1)]:
 for level in range(h):
  box(x+level,level,z+level,w-2*level,1,d-2*level,12)
for x,z,h in [(-4,-14,2),(5,-19,3),(-7,-25,2),(2,-33,1),(13,-16,2)]:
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
end()
(directory/"wildmesh.bin").write_bytes(b"".join(vs))
(directory/"wildmesh.h").write_text("\n".join(hdr)+f"\n#define WILD_COUNT {len(vs)}\n")
