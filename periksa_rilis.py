"""Periksa artefak, tautan dan daftar pekerjaan secara lokal tanpa mengunggah apa pun."""
import argparse
from hashlib import sha256
from pathlib import Path
import re
import subprocess
import sys

akar = Path(__file__).resolve().parent
masalah = []


def git(*argumen):
    return subprocess.check_output(["git", *argumen], cwd=akar, text=True).strip()


def periksa_iso(nama):
    citra = akar / nama
    catatan = akar / (nama + ".sha256")
    if not citra.is_file() or not catatan.is_file():
        masalah.append("ISO atau berkas SHA-256 tidak ditemukan untuk " + nama)
        return
    sidik = sha256()
    with citra.open("rb") as sumber:
        for blok in iter(lambda: sumber.read(1024 * 1024), b""):
            sidik.update(blok)
    if catatan.read_text().split() != [sidik.hexdigest(), nama]:
        masalah.append("Sidik tidak cocok untuk " + nama)
    else:
        print("SHA-256 cocok", nama, sidik.hexdigest())


def periksa_dokumen():
    terlacak = set(git("ls-files").splitlines())
    for nama in sorted(terlacak):
        if not nama.endswith(".md"):
            continue
        halaman = akar / nama
        teks = halaman.read_text(encoding="utf-8")
        for sasaran in re.findall(r'\]\(([^)]+)\)|src="([^"]+)"', teks):
            jalur = (sasaran[0] or sasaran[1]).partition("#")[0]
            if not jalur or jalur.startswith(("https://", "http://")):
                continue
            berkas = (halaman.parent / jalur).resolve()
            if not berkas.is_relative_to(akar) or not berkas.is_file() or berkas.relative_to(akar).as_posix() not in terlacak:
                masalah.append(f"Tautan lokal bermasalah di {nama} menuju {jalur}")
    for nama in ("LICENSE.TXT", "am-tcc/COPYING", "icons/vibrion.svg"):
        if nama not in terlacak:
            masalah.append("Berkas wajib tidak terlacak oleh Git " + nama)


def periksa_rencana(alfa):
    teks = (akar / "RENCANA.md").read_text(encoding="utf-8")
    for baris in teks.splitlines():
        if baris.startswith("- [ ] ") and not baris.startswith("- [ ] Terbitkan versi stabil"):
            if alfa:
                print("Batasan alfa.", baris[6:])
            else:
                masalah.append("Belum selesai. " + baris[6:])


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--alfa", action="store_true", help="Tampilkan pekerjaan terbuka sebagai batasan prarilis")
    opsi = parser.parse_args()
    for nama in ("VIBRION-OS-i686.iso", "VIBRION-konsol-x86_64.iso"):
        periksa_iso(nama)
    periksa_dokumen()
    if git("remote", "get-url", "--push", "origin") != "https://github.com/hairift/VIBRION-OS.git":
        masalah.append("Tujuan Git berbeda dari repositori VIBRION OS.")
    if git("status", "--porcelain"):
        masalah.append("Masih ada perubahan lokal di luar commit.")
    periksa_rencana(opsi.alfa)
    for pesan in masalah:
        print(pesan)
    if masalah:
        sys.exit(1)
    print("Pemeriksaan lokal selesai. Tidak ada data yang diunggah.")
