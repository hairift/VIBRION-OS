"""Susun tabel huruf i686 dari Cantarell dan DejaVu Sans Mono."""
from pathlib import Path
from PIL import ImageFont
import os
import shutil

akar = Path(__file__).resolve().parents[1]
sumber = Path(os.getenv("SUMBER_CANTARELL", "/usr/share"))
for paket, direktori in [("cantarell", sumber), ("dejavu-core", Path("/usr/share"))]:
    asal = direktori / "doc" / ("fonts-" + paket) / "copyright"
    shutil.copyfile(asal, akar / "huruf" / ("LISENSI-" + paket + ".txt"))


def tabel(f, nama, font, kolom, tinggi, dasar):
    daftar, ukuran = [], []
    for kode in range(256):
        karakter = bytes([kode]).decode("iso8859_15")
        peta, (x, y) = font.getmask2(karakter, mode="L", anchor="ls")
        lebar, baris = peta.size
        ukuran.append(max(2, round(font.getlength(karakter))))
        sel = [0] * (tinggi * kolom)
        if 32 <= kode < 127 or kode >= 160:
            for b in range(baris):
                for a in range(lebar):
                    i, j = a + x, dasar + b + y
                    if 0 <= i < kolom and 0 <= j < tinggi:
                        sel[j * kolom + i] = peta[b * lebar + a]
        daftar.append("{" + ",".join(map(str, sel)) + "}")
    f.write(f"static const unsigned char lebar_{nama}[256] = {{" + ",".join(map(str, ukuran)) + "};\n")
    f.write(f"static const unsigned char {nama}[256][{tinggi*kolom}] = {{\n" + ",\n".join(daftar) + "\n};\n")


with (akar / "aksara.h").open("w", newline="\n") as f:
    f.write("// Dibuat oleh huruf/buat.py. Lisensi di direktori huruf.\n")
    for nama, bobot in [("aksara", 450), ("tebal", 700)]:
        font = ImageFont.truetype(str(sumber / "fonts/opentype/cantarell/Cantarell-VF.otf"), 15)
        font.set_variation_by_axes([bobot])
        tabel(f, nama, font, 16, 16, 12)
    mono = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf", 13)
    tabel(f, "tetap", mono, 8, 14, 11)
