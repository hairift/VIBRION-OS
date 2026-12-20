"""Baca teks hijau di terminal dengan bentuk huruf yang dipakai VIBRION."""
from pathlib import Path
import re
import sys
from PIL import Image

akar = Path(__file__).resolve().parent
sumber = (akar / "gfx.c").read_text(encoding="utf-8")
tabel = sumber.split("font8x8_latin9[224][8] = {", 1)[1].split("};", 1)[0]
huruf = {}
for nomor, baris in enumerate(re.findall(r"\{([^{}]+)\}", tabel), 32):
    pola = bytes(int(n, 0) for n in baris.split(",") if n.strip())
    huruf.setdefault(pola, chr(nomor))


def baca(nama):
    with Image.open(akar / "lokal" / (nama + ".ppm")) as foto:
        if foto.size != (1024, 768):
            raise ValueError("Uji terminal memerlukan layar 1024 x 768")
        # Jendela terminal bawaan berada di tengah layar. Satu sel berukuran 8 x 14.
        piksel = foto.load()
        baris = []
        for y in range(192, 464, 14):
            teks = ""
            for x in range(202, 794, 8):
                pola = bytes(sum(128 >> i for i in range(8)
                                 if piksel[x+i, y+j] == (0, 255, 0)) for j in range(8))
                teks += huruf.get(pola, " ")
            baris.append(teks.strip())
        return "\n".join(baris)


def uji():
    # Periksa isi jendela, bukan seluruh layar karena jam dan penunjuk bisa bergerak.
    for nama, wilayah in (("kalkulator", (423, 261, 600, 308)),
                          ("pengaturan", (260, 225, 475, 325))):
        with Image.open(akar / "lokal" / (nama + ".ppm")) as layar, \
             Image.open(akar / "dokumentasi" / (nama + ".png")) as acuan:
            if layar.crop(wilayah).tobytes() != acuan.convert("RGB").crop(wilayah).tobytes():
                raise RuntimeError("Isi jendela tidak sesuai tangkapan acuan " + nama)
        print("Lulus pemeriksaan jendela", nama)
    syarat = {
        "tcc": {"\nlulus\n": 1},
        "berkas": {"sumber dan tujuan sama": 3, "\nint main(){return 0;}\n": 2,
                   "berkas tidak ditemukan": 1},
        "statistik": {"Memori dinamis kernel": 1, "Sistem berkas ext2": 1,
                      "aktif selama": 1},
        "proses": {"prosesor, detik terakhir": 1, "perulangan utama kernel": 1}
    }
    for nama, daftar in syarat.items():
        hasil = "\n" + baca(nama) + "\n"
        for teks, jumlah in daftar.items():
            if hasil.count(teks) < jumlah:
                print(hasil, file=sys.stderr)
                raise RuntimeError(f"{nama} tidak memuat {teks!r} sebanyak {jumlah} kali")
        print("Lulus pemeriksaan teks", nama)


if __name__ == "__main__":
    uji()
