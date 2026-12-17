"""Build a reproducible ZIP with fixed entries for MineNX Toggle."""
from pathlib import Path
from zipfile import ZipFile, ZipInfo
import hashlib,struct,sys,ctypes,ctypes.util
root=Path(__file__).resolve().parents[1]
version=sys.argv[1]
if len(version.split('.'))!=3 or not all(x.isdecimal() and len(x)<=4 for x in version.split('.')):
    raise ValueError('Expected X.Y.Z')
base=Path(sys.argv[2])
if hashlib.sha256(base.read_bytes()).hexdigest()!='afd623af49297f49cd246e72f76193c8f8cd8c6585f9d4538cd43e79e8c39233':
    raise ValueError('Expected the original PersonaNX v2.0 HOME archive')
def require(ok,msg):
    if not ok: raise ValueError(msg)
def verify(data):
    require(data[:4] == b'NSO0' and len(data) >= 256, 'Invalid NSO')
    require(data[12] & 7 == 7, 'Expected LZ4-compressed sections')
    lib = ctypes.CDLL(ctypes.util.find_library('lz4') or '/opt/homebrew/opt/lz4/lib/liblz4.dylib')
    for i in range(3):
        offset, _, size = struct.unpack_from('<3I', data, 16 + 16*i)
        packed = struct.unpack_from('<I', data, 96 + 4*i)[0]
        require(256 <= offset and offset+packed <= len(data) and 0 < size < 128*1024**2, 'Invalid section bounds')
        buf = ctypes.create_string_buffer(size)
        length = lib.LZ4_decompress_safe(data[offset:offset+packed], buf, packed, size)
        require(length == size, 'LZ4 decompression failed')
        require(hashlib.sha256(buf.raw).digest() == data[160+32*i:192+32*i], 'Section hash mismatch')


m='switch/CardsNX/bin/menu/main'
cfg='config/CardsNX/frontend.txt'
exe='atmosphere/contents/0100000000001000/exefs.nsp'
with ZipFile(base) as z:
    files={m+'.npdm':z.read(m+'.npdm'),m:(root/'home/main').read_bytes(),cfg:z.read(cfg),exe:z.read(exe)}
verify(files[m])
require(files[cfg]==b'cards\n' and files[m+'.npdm'][:4]==b'META','Bad menu descriptors')
p=files[exe]
require(p[:4]==b'PFS0','Bad daemon')
count,strings=struct.unpack_from('<II',p,4)
start=16+24*count+strings
for i in range(count):
    off,n,idx=struct.unpack_from('<QQI',p,16+24*i)
    if p[16+24*count+idx:].split(b'\0')[0]==b'main':
        verify(p[start+off:start+off+n])
        break
else: raise ValueError('Missing daemon')
dest=root/'MineNX-HOME.zip'
with ZipFile(dest,'w') as z:
    for path,data in files.items():z.writestr(ZipInfo(path),data)
with ZipFile(dest) as z:
    require(z.testzip() is None and z.namelist()==list(files),'ZIP mismatch')
manifest=f"{version} {dest.stat().st_size} {hashlib.sha256(dest.read_bytes()).hexdigest()}\n"
(root/'updates/home.txt').write_text(manifest)
print(manifest)
