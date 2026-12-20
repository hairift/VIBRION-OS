"""Bangun tabel cakupan piksel dari font sistem Debian untuk perender C."""
from pathlib import Path
from PIL import ImageFont
import shutil

akar = Path(__file__).resolve().parents[1]
sumber = Path("/usr/share/fonts/truetype")
for paket in ["lato", "liberation"]:
    shutil.copyfile(f"/usr/share/doc/fonts-{paket}/copyright", akar / "huruf" / f"LISENSI-{paket}.txt")


def tabel(nama, berkas, tinggi, tetap):
    font = ImageFont.truetype(str(sumber / berkas), 13)
    hasil = []
    for kode in range(256):
        karakter = bytes([kode]).decode("iso8859_15")
        peta, (x,y) = font.getmask2(karakter, mode="L", anchor="ls")
        lebar, baris = peta.size
        y += tinggi-3
        sel = [0]*(tinggi*8)
        if 32 <= kode < 127 or kode >= 160:
            for b in range(baris):
                if not 0 <= y+b < tinggi:
                    continue
                for a in range(lebar):
                    kolom = a+x if tetap else a*8//max(8,lebar)
                    if 0 <= kolom < 8:
                        i = (b+y)*8+kolom
                        sel[i] = max(sel[i], peta[b*lebar+a])
        hasil.append("{" + ",".join(map(str,sel)) + "}")
    return f"static const unsigned char {nama}[256][{tinggi*8}] = {{\n" + ",\n".join(hasil) + "\n};\n"


with (akar/"aksara.h").open("w") as f:
    f.write("// Dibuat oleh huruf/buat.py. Lisensi OFL di direktori huruf.\n")
    font = ImageFont.truetype(str(sumber/"lato/Lato-Medium.ttf"), 13)
    lebar = [min(8, max(2, round(font.getlength(bytes([i]).decode("iso8859_15")))-1)) for i in range(256)]
    f.write("static const unsigned char lebar_aksara[256] = {" + ",".join(map(str, lebar)) + "};\n")
    f.write(tabel("aksara", "lato/Lato-Medium.ttf", 16, False))
    f.write(tabel("tebal", "lato/Lato-Bold.ttf", 16, False))
    f.write(tabel("tetap", "liberation/LiberationMono-Regular.ttf", 14, True))
