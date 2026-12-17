"""Validate the three NSO sections and build the SD overlay, without NXToggle."""
import ctypes
import ctypes.util
import hashlib
from pathlib import Path
import struct
import tempfile
from zipfile import ZipFile, ZipInfo

root = Path(__file__).resolve().parent
payload = (root / 'home/main').read_bytes()
archive = root / 'MineNX-HOME-direct.zip'
target = 'CardsNX/bin/menu/main'


def require(condition, message):
    if not condition:
        raise ValueError(message)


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


verify(payload)
with ZipFile(archive, 'w') as z:
    z.writestr(ZipInfo(target), payload)
with ZipFile(archive) as z, tempfile.TemporaryDirectory() as tmp:
    require(z.namelist() == [target], 'Unexpected ZIP contents')
    switch = Path(tmp) / 'switch'
    menu = switch / target
    menu.parent.mkdir(parents=True)
    backup = menu.with_name('main.before-MineNX')
    npdm = menu.with_name('main.npdm')
    backup.write_bytes(b'original')
    npdm.write_bytes(b'metadata')
    for _ in range(2):
        z.extractall(switch)
        require(menu.read_bytes() == payload, 'Wrong menu file')
        require(backup.read_bytes() == b'original' and npdm.read_bytes() == b'metadata', 'Existing file changed')
    menu.unlink()
    backup.rename(menu)
    require(menu.read_bytes() == b'original', 'Restore failed')
print(archive.name, hashlib.sha256(archive.read_bytes()).hexdigest())
