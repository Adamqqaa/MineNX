"""Replace only the four Joy-Con meshes using a Minecraft Java client JAR."""
import io
import json
from pathlib import Path
import re
import struct
import sys
import zipfile

from PIL import Image

home = Path(__file__).resolve().parents[1] / 'home'
vertex = struct.Struct('<13fI')
atlas = Image.frombytes('RGBA', (1024, 64), (home / 'wildtex.bin').read_bytes())


def torch(jar, side, lit):
    name = 'redstone_torch' if lit else 'redstone_torch_off'
    root = 'assets/minecraft/'
    model = json.loads(jar.read(root + 'models/block/' + name + '.json'))
    parent = model['parent'].split(':')[-1]
    template = json.loads(jar.read(root + 'models/' + parent + '.json'))
    texture = model['textures']['torch'].split(':')[-1]
    png = Image.open(io.BytesIO(jar.read(root + 'textures/' + texture + '.png')))
    left = 720 if lit else 704
    if png.convert('RGBA').tobytes() != atlas.crop((left, 0, left+16, 16)).tobytes():
        raise ValueError('Unexpected atlas texture for ' + name)

    mesh = bytearray()
    for element in template['elements']:
        x, y, z = element['from']
        X, Y, Z = element['to']
        corners = {
            'south': [(x,Y,Z),(X,Y,Z),(X,y,Z),(x,y,Z)],
            'north': [(X,Y,z),(x,Y,z),(x,y,z),(X,y,z)],
            'west': [(x,Y,z),(x,Y,Z),(x,y,Z),(x,y,z)],
            'east': [(X,Y,Z),(X,Y,z),(X,y,z),(X,y,Z)],
            'up': [(x,Y,z),(X,Y,z),(X,Y,Z),(x,Y,Z)],
            'down': [(x,y,Z),(X,y,Z),(X,y,z),(x,y,z)],
        }
        for face, material in element['faces'].items():
            u, v, U, V = material['uv']
            shade = dict(south=.94, north=.8, west=.79, east=.85, up=1, down=.65)
            light = round(112 * shade[face]) if element.get('shade', True) else 112
            # CCW preserves the inward-facing red rim around the lit core.
            for i in (0, 2, 1, 0, 3, 2):
                a, b, c = corners[face][i]
                mesh += vertex.pack(side*1.5+(a-8)/16, 1+b/16, -3.5+(c-8)/16,
                                    i in (1,2), i >= 2, left+u, 1984+v, U-u, V-v,
                                    1, 0, 0, 1, light+(12<<8)+(16<<24))
    return mesh


header = home / 'wildmesh.h'
binary = home / 'wildmesh.bin'
data = binary.read_bytes()
chunks = {}
for key, start, count in re.findall(r'#define (\w+) (\d+),(\d+)', header.read_text()):
    chunks[key] = data[int(start)*vertex.size:(int(start)+int(count))*vertex.size]
assert b''.join(chunks.values()) == data
with zipfile.ZipFile(sys.argv[1]) as jar:
    for side, key in [(-1, 'LEFT'), (1, 'RIGHT')]:
        for state in (0, 1):
            chunks[key+str(state)] = torch(jar, side, state)

offset = 0
lines = []
for key, chunk in chunks.items():
    count = len(chunk) // vertex.size
    lines.append(f'#define {key} {offset},{count}\n')
    offset += count
binary.write_bytes(b''.join(chunks.values()))
header.write_text(''.join(lines) + f'#define WILD_COUNT {offset}\n')
