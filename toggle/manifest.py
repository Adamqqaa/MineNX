"""Create the standalone Toggle update index from the compiled release NRO."""
import hashlib,struct
from pathlib import Path
root=Path(__file__).resolve().parents[1]
data=(root/'MineNX-Toggle.nro').read_bytes()
version=(root/'toggle/version.h').read_text().split('"')[1]
aset=struct.unpack_from('<I',data,24)[0]
nacp=aset+struct.unpack_from('<Q',data,aset+24)[0]
def field(at):
    return data[nacp+at:nacp+at+64].split(b'\0')[0].decode()
if (data[16:20]!=b'NRO0' or data[aset:aset+4]!=b'ASET' or field(0)!='MineNX Toggle'
    or field(512)!='Adamqqaa' or field(0x3060)!=version):
    raise ValueError('Build and metadata mismatch')
manifest=f"{version} {len(data)} {hashlib.sha256(data).hexdigest()}\n"
(root/'updates/toggle.txt').write_text(manifest)
print(manifest)
