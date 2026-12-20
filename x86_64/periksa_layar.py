"""Periksa hasil render konsol pada tangkapan layar QEMU."""
from pathlib import Path
import sys
from PIL import Image

with Image.open(Path(sys.argv[1])) as gambar:
    if gambar.size != (1024, 768):
        raise SystemExit("Resolusi konsol tidak sesuai")
    warna = gambar.crop((112, 142, 912, 646)).getcolors(4096)
    if not warna:
        raise SystemExit("Latar konsol tidak tergambar merata")
    jumlah = {rgb: n for n, rgb in warna}
    for nama, rgb, batas in [
        ("teks", (239, 246, 255), 250),
        ("perintah", (98, 223, 183), 100),
        ("kursor", (98, 223, 183), 30),
    ]:
        if jumlah.get(rgb, 0) < batas:
            raise SystemExit("Layar tidak menampilkan " + nama)
print("Teks, perintah dan kursor terlihat pada konsol grafis.")
