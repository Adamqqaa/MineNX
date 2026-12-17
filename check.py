"""Check the standalone NRO before distribution."""
from pathlib import Path
from struct import unpack_from
from hashlib import sha256

data = Path('MineNX.nro').read_bytes()
offset, = unpack_from('<I', data, 24)
if data[16:20] != b'NRO0' or data[offset:offset+4] != b'ASET':
    raise ValueError('Invalid NRO header')
icon, size, nacp, length, _, romfs = unpack_from('<6Q', data, offset+8)
if data[offset+icon:offset+icon+size] != Path('standalone/icon.jpg').read_bytes():
    raise ValueError('Missing application icon')
meta = data[offset+nacp:offset+nacp+length]
if len(meta) != 0x4000 or not meta.startswith(b'MineNX\0') or romfs:
    raise ValueError('Unexpected metadata or embedded filesystem')
for path in (b'cardsnx', b'switchu/', b'homenx', b'nxtoggle', b'sdmc:/atmosphere/'):
    if path in data.lower():
        raise ValueError('Unexpected dependency: ' + repr(path))
print('MineNX', meta[0x3060:0x3070].split(b'\0')[0].decode(), sha256(data).hexdigest())
