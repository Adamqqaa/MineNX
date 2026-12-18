"""Compile the Java Edition bitmap providers into MineNX's fixed HUD cells."""
import io
import json
import sys
import zipfile
from pathlib import Path
from PIL import Image

home = Path(__file__).resolve().parents[1] / "home"
path = home / "glyph.bin"
data = bytearray(path.read_bytes())
assert len(data) == 1008 * (224 + 40) * 4
# The last 40 rows contain widgets, independent of the font.
data[:1008*224*4] = bytes(1008*224*4)
glyph = {}
with zipfile.ZipFile(sys.argv[1]) as jar:
    root = "assets/minecraft/"
    providers = json.loads(jar.read(root + "font/include/default.json"))["providers"]
    for provider in providers:
        if provider["type"] != "bitmap":
            continue
        png = jar.read(root + "textures/" + provider["file"].split(":")[-1])
        src = Image.open(io.BytesIO(png)).convert("RGBA")
        rows = provider["chars"]
        w, h = src.width // len(rows[0]), src.height // len(rows)
        assert h == provider.get("height", 8)
        for row, chars in enumerate(rows):
            for col, char in enumerate(chars):
                if char in glyph or not 32 <= ord(char) < 1152:
                    continue
                glyph[char] = [(x, y-provider["ascent"]) for y in range(h) for x in range(w)
                               if src.getpixel((col*w+x, row*h+y))[3] >= 128]

assert all(glyph.get(chr(i)) for i in [*range(33,127), *range(1040,1104),1025,1105])
widths = []
for i in range(256):
    char = chr(i+32 if i < 95 else 1024+i-95)
    pts = [] if char == " " else glyph.get(char, glyph["?"])
    widths.append(2*(max(x for x,y in pts)+2) if pts else 8)
    # Write the shadow first, then the solid face. Each texel is exactly 2x2.
    for shift, color in [(2,b"\x32\x2b\x35\xff"), (0,b"\xff"*4)]:
        for x, y in pts:
            u, v = x*2+shift, 20+y*2+shift
            assert 0 <= u <= 26 and 0 <= v <= 26
            offset = (i//36*28+v)*1008 + i%36*28+u
            for at in [offset*4, (offset+1008)*4]:
                data[at:at+8] = color*2
path.write_bytes(data)
(home/"width.h").write_text("static const unsigned char widths[]={" + ",".join(map(str,widths)) + "};\n")
