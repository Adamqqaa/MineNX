from pathlib import Path
import tempfile,subprocess,struct
here=Path.cwd()
n=Path('NXToggle-MineNX.nro').read_bytes()
s=struct.unpack_from('<I',n,24)[0]
assert n[16:20]==b'NRO0' and n[s:s+4]==b'ASET'
i,l,a,b,r,t=struct.unpack_from('<6Q',n,s+8)
assert n[s+a:].startswith(b'NXToggle + MineNX') and s+r+t<=len(n)
fs=n[s+r:s+r+t]
p,length,d=struct.unpack_from('<10Q',fs)[7:]
end=p+length
assets={f.name:f.read_bytes() for f in Path('romfs').rglob('*') if f.is_file()}
while p<end:
 _,_,off,size,_,k=struct.unpack_from('<IIQQII',fs,p)
 assert assets.pop(fs[p+32:p+32+k].decode())==fs[d+off:d+off+size]
 p+=32+((k+3)&~3)
assert not assets
print('RomFS OK')
import zipfile
src=Path('home/main').read_bytes()
assert src[:4]==b'NSO0' and src==Path('romfs/MineNX/main').read_bytes()
import hashlib,ctypes,ctypes.util
lz=ctypes.CDLL(ctypes.util.find_library('lz4') or '/opt/homebrew/opt/lz4/lib/liblz4.dylib')
for j in range(3):
 off,addr,size=struct.unpack_from('<3I',src,16+16*j)
 csize=struct.unpack_from('<I',src,96+4*j)[0]
 out=ctypes.create_string_buffer(size)
 assert lz.LZ4_decompress_safe(src[off:off+csize],out,csize,size)==size
 assert hashlib.sha256(out.raw).digest()==src[160+32*j:192+32*j]
print('NSO hashes OK')
with tempfile.TemporaryDirectory(dir=here) as tmp:
 root=Path(tmp)
 exe=root/'test'
 subprocess.run(['c++','-std=c++20','test.cpp','-o',str(exe),'-lz'],check=True)
 sd=root/'sdmc:'
 menu=sd/'switch/CardsNX/bin/menu/main'
 menu.parent.mkdir(parents=True)
 bak=menu.with_name('main.before-MineNX')
 rom=root/'romfs:'
 rom.symlink_to(here/'romfs')
 old=b'NSO0'+bytes(80000)
 def run(restore=False,ok=True):
  assert subprocess.run([exe]+(['restore'] if restore else []),cwd=root).returncode==int(not ok)
  assert not menu.with_name('main.MineNX-stage').exists()
 run(ok=False)
 menu.write_bytes(old);run()
 assert menu.read_bytes()==src and bak.read_bytes()==old
 run(ok=False)
 menu.write_bytes(src[:-1]);run(True,False)
 assert bak.read_bytes()==old
 menu.write_bytes(src);run(True)
 assert menu.read_bytes()==old and not bak.exists()
 rom.unlink();rom.mkdir();(rom/'MineNX').mkdir();(rom/'MineNX/main').write_bytes(src[:-1])
 run(ok=False);assert menu.read_bytes()==old and not bak.exists()
print('Switch and rollback OK')
with zipfile.ZipFile('MineNX-HOME-0.23.0-preview.zip','w',zipfile.ZIP_DEFLATED) as z:
 z.write('NXToggle-MineNX.nro','NXToggle-MineNX/NXToggle-MineNX.nro')
with zipfile.ZipFile('MineNX-HOME-0.23.0-preview.zip') as z:
 assert z.read(z.namelist()[0])==n
